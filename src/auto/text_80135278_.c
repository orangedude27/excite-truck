// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed long s32;
typedef unsigned char u8;

void clearPathUpdateFlag(void *);
void updatePathFollower(int, s32, s32, s32, s32);
extern float sCurrentGameTime;
extern float lbl_8056133C;
void setPathRightPerpendicular(void *);
extern float lbl_80561320;
extern float lbl_80561324;
#define FLOAT_ZERO lbl_80561320 /* 0.0f */
#define FLOAT_ONE lbl_80561324  /* 1.0f */
#define FLOAT_ZERO lbl_80561320 /* 0.0f */
#define FLOAT_ONE lbl_80561324  /* 1.0f */
extern s32 lbl_8032BE80[];
#define sPathFollowerVTable lbl_8032BE80

typedef struct {
    s32 unk_0;
    s32 unk_4;
    float unk_8;
    s32 unk_c;
    float unk_10;
    float unk_14;
    float unk_18;
    float unk_1c;
    float unk_20;
    float unk_24;
    u8 unk_28;
    s32 unk_2c;
    s32 unk_30;
    s32 unk_34;
    float unk_38, unk_3c, unk_40, unk_44, unk_48, unk_4c;
    float *unk_50;
    s32 unk_54, unk_58, unk_5c, unk_60;
} Unk_80135278;

// One stretch of a path: where it starts, the direction it runs in, the next
// stretch and how far along the path it begins.
typedef struct PathNode {
    /* 0x00 */ float x;                // start of the stretch
    /* 0x04 */ float y;
    /* 0x08 */ float dirX;             // direction of the stretch (not unit length)
    /* 0x0C */ float dirY;
    /* 0x10 */ float unk_10;
    /* 0x14 */ struct PathNode *next;
    /* 0x18 */ float length;           // length of this stretch
    /* 0x1C */ float pathDistance;     // distance along the path at the start
    /* 0x20 */ float value;            // per-node value the samplers interpolate
    /* 0x24 */ float unk_24;
} PathNode;

// The next stretch, read straight from memory every time: the path code reads it
// through a volatile pointer, so the compiler reloads it at each use.
#define PATH_NEXT(node) ((struct PathNode *)(*(volatile struct PathNode **)&(node)->next))

// A place along a path: the stretch it is on, how far along that stretch it is
// (0..1) and a tag saying how it was found - samplePathAhead leaves 0x2710 when it
// cannot place the sample and writes 0 when it can.
typedef struct PathSample {
    /* 0x00 */ PathNode *node;
    /* 0x04 */ float fraction;
    /* 0x08 */ s32 tag;
} PathSample;
#define PATH_SAMPLE_NOT_FOUND 0x2710

// The path follower object (Unk_80135278) as the samplers see it: its vtable
// and then the sample it has reached.
typedef struct PathCursor {
    /* 0x00 */ void *vtable;
    /* 0x04 */ PathSample sample;
} PathCursor;

// A 2D point or direction, as handed to and from the path samplers.
typedef struct PathVec {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
} PathVec;

// A world-space vector as the path code tests it: the path is flat, so only
// its x and z take part in the 2D maths, the height between them is skipped.
typedef struct WorldVec {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
} WorldVec;

s32 setPathFollowerResource(Unk_80135278 *, s32);
void resetPathFollower(Unk_80135278 *);
void fn_801355C0(void *, s32, s32, void *, s32);
s32 pathFollowerStep();

extern void *getSceneCallbackSingleton(void);

typedef struct {
    float unk_0;
    float unk_4;
} Diffs2_80135278;

static float fn_80135278_dot(float *a, Diffs2_80135278 d) {
    return a[0] * d.unk_0 + a[1] * d.unk_4;
}

static Diffs2_80135278 fn_80135278_diff(float *b, float *c) {
    Diffs2_80135278 r;
    r.unk_0 = b[0] - c[0];
    r.unk_4 = b[1] - c[1];
    return r;
}

#pragma scheduling 603
/* Signed distance of `point` from `origin` along the 2-D direction `dir`: the dot
 * product dir . (point - origin). The path code uses it as "how far along the
 * node's direction the point is". */
float nodeAlongDistance(float * __restrict dir, float * __restrict point, void * __restrict origin) {
    volatile float d[2];
    float yTerm;
    float xTerm;
    float offsetY;
    float offsetX;
    float dirY;
    float dirX;
    offsetX = point[0] - ((float *)origin)[0];
    offsetY = point[1] - ((float *)origin)[1];
    dirX = dir[0];
    dirY = dir[1];
    xTerm = dirX * offsetX;
    d[0] = offsetX;
    yTerm = dirY * offsetY;
    d[1] = offsetY;
    return xTerm + yTerm;
}
#pragma scheduling invalid_target
/* Constructs a PathFollower: installs its vtable, zeroes the embedded sample fields, then PathFollower_Reset via resetPathFollower. */ void *constructPathFollower(Unk_80135278 *follower) {
    /* Construct a path follower: install the PathFollower vtable, initialise its
     * embedded sample (no node, zero fraction, "not found" tag), then reset state. */
    Unk_80135278 *obj;
    float zero = 0.0f;

    follower->unk_0 = (s32)&sPathFollowerVTable;
    obj = follower;
    obj->unk_4 = 0;
    obj->unk_c = PATH_SAMPLE_NOT_FOUND;
    obj->unk_8 = zero;
    resetPathFollower(obj);
    return obj;
}
#pragma scheduling on
#pragma dont_inline on
/* Destroy/teardown helper for an object: clear its field at +0x2C and optionally delete it when deleteFlag > 0. */
/* Clear a subobject's link field at +0x2C and delete it when deleteFlag > 0; returns the pointer either way. */ void *destroySubobject(void *subobject, s32 deleteFlag) {
    if (subobject != (void*)0) {
        *(s32 *)((u8 *)subobject + 0x2C) = 0;
        if (deleteFlag > 0) {
            fn_80128668();
        }
    }
    return subobject;
}
#pragma dont_inline off

/* RealName: PathFollower_ResetState. Restore a path follower's sample/tuning fields to defaults: 0.0f throughout and 1.0f at +0x10. */
/* Restore a path follower's sample and tuning fields to their defaults: 0.0f throughout and 1.0f at +0x10. */ void resetPathFollowerState(Unk_80135278 *follower) {
    float one, zero;
    zero = lbl_80561320;
    one = lbl_80561324;
    follower->unk_8 = zero;
    follower->unk_4 = 0;
    follower->unk_c = 0;
    follower->unk_20 = zero;
    follower->unk_24 = zero;
    follower->unk_10 = one;
    follower->unk_14 = zero;
    follower->unk_18 = zero;
    follower->unk_1c = zero;
    follower->unk_28 = 0;
    follower->unk_2c = 0;
}

#pragma dont_inline on
/* RealName: PathFollower_Reset. Reinitialize a path follower: reset its sample
 * and tuning fields via resetPathFollowerState, then clear the field at +0x30. */
/* Reinitialize a path follower: restore its sample and tuning defaults, then clear its target field at +0x30. */ void resetPathFollower(Unk_80135278 *follower) {
    resetPathFollowerState(follower);
    follower->unk_30 = 0;
}
#pragma dont_inline off

#pragma dont_inline on
#pragma scheduling invalid_target
/* InitPathFollower: start the follower at startNode with fraction 0, resolve the
 * initial sample through the point/hint, then sample the follower once. */
/* Start the path follower at startNode with fraction 0, resolve the initial sample, then sample the follower once. */ void initPathFollower(Unk_80135278 *follower, s32 point, s32 hint, s32 startNode) {
    float fraction = 0.0f;
    follower->unk_4 = startNode;
    follower->unk_8 = fraction;
    fn_801355C0(follower, point, hint, &follower->unk_4, 0);
    pathFollowerStep(follower, point);
}
// The circular list of stretches the samplers search: only its first stretch
// is read here.  (The searches below walk it with findPathStretch's own loads.)
#define PATH_FIRST(list) (*(PathNode **)((char *)(list) + 0x1C))

#define PATH_ZERO lbl_80561320        /* 0.0f: the side of a stretch's start */
#define PAIR_ACROSS_LIMIT lbl_80561328 /* 1000.0f: how far off a straddling stretch a point may sit */
#define NEAREST_LIMIT lbl_8056132C    /* 4e6: squared reach of the fallback search */
#define MSG_NO_PAIR lbl_8032BDB8      /* "ideal: Can't find a good pair for %.2f,%.2f" */
#define MSG_UPSET lbl_8032BDE4        /* "ideal: Someone is probably going to be upset about this." */

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Find the stretch of the path a point lies beside, or 0 if none qualifies.
 *
 * The stretches form a circular list whose first entry sits at list + 0x1C;
 * one runs from its own (x, y) in its (dirX, dirY) direction, so
 * nodeAlongDistance(&node->dirX, point, (float *)node) says how far ahead of the
 * stretch's start the point lies along it.  The first pass looks for the pair
 * of stretches that straddle the point - ahead of this one, behind the next -
 * and keeps the node of the pair whose line the point sits closest to,
 * |dir x (point - node)|, up to 1000 away.  No straddling pair means the point
 * is past one end of the path, so a second pass takes the stretch with the
 * least along^2 + across^2 within 4e6 of it; if even that finds nothing the
 * two "ideal:" warnings are printed and 0 comes back. */
void *findPathStretch(float *point, void *unused, void *list) {
    extern double __fabs(double);
    extern void Abend_Log(const char *, ...);
    extern const char lbl_8032BDB8[], lbl_8032BDE4[];
    extern float lbl_80561328, lbl_8056132C;
    float startSide;
    float bestAcross = PAIR_ACROSS_LIMIT;
    PathNode *bestNode;
    PathNode *node = PATH_FIRST(list);
    startSide = PATH_ZERO;
    bestNode = 0;
    do {
        if (nodeAlongDistance(&node->dirX, point, (float *)node) > startSide) {
            PathNode *next = node->next;
            if (nodeAlongDistance(&next->dirX, point, (float *)next) < startSide) {
                float dy;
                float dx;
                float normalY;
                float normalX;
                float negativeNormalY;
                float across;
                volatile float pointOffset[2];
                dx = point[0] - node->x;
                dy = point[1] - node->y;
                pointOffset[0] = dx;
                pointOffset[1] = dy;
                normalY = node->dirX;
                normalX = node->dirY;
                negativeNormalY = -normalY;
                across = (float)__fabs((double)(normalX * dx + negativeNormalY * dy));
                if (across < bestAcross) {
                    bestNode = node;
                    bestAcross = across;
                }
            }
        }
        node = node->next;
    } while (node != PATH_FIRST(list));
    if (bestNode == 0) {
        float nearestLimit = NEAREST_LIMIT;
        node = PATH_FIRST(list);
        do {
            float dy;
            float dx;
            float normalX;
            float normalY;
            float across;
            float acrossSquared;
            float along;
            float dist;
            volatile float pointOffset[2];
            dx = point[0] - node->x;
            dy = point[1] - node->y;
            pointOffset[0] = dx;
            pointOffset[1] = dy;
            normalX = node->dirY;
            normalY = -node->dirX;
            across = normalX * dx + normalY * dy;
            acrossSquared = across * across;
            along = nodeAlongDistance(&node->dirX, point, (float *)node);
            dist = along * along;
            dist += acrossSquared;
            if (dist < nearestLimit) {
                bestNode = node;
                nearestLimit = dist;
            }
            node = node->next;
        } while (node != PATH_FIRST(list));
    }
    if (bestNode == 0) {
        Abend_Log(MSG_NO_PAIR, point[0], point[1]);
        Abend_Log(MSG_UPSET);
    }
    return bestNode;
}
#pragma pop
/* Thin alias for pathFollowerStep: tail-calls the path-follower step routine that advances a path
 * tracker toward a target point (callers pass r3=tracker, r4=point straight through). */
/* Tail-call thunk: pass through to pathFollowerStep (tracker and point in r3/r4). */ s32 pathFollowerStepThunk(void) {
    return pathFollowerStep();
}

/* Default point/state hook: allow the operation to continue by always returning 0. */
/* Default path-follower point-on-path hook: always returns 0, letting the caller resolve the sample normally. */ s32 projectPointOnPathDefault(void *object, void *point, void *stateOut, void *fracOut) {
    return 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void fn_801355C0(void *arg0, s32 arg1, s32 arg2, void *arg3, s32 arg4) {
    extern double mslSqrt(float);
    extern double __fabs(double);
    extern float lbl_80561330;
    typedef struct { void *node; float frac; s32 unk8; } State;
    void *node;
    void *next;
    float fraction;
    float length;
    float dot;
    float scratch[6];
    float zero;
    float epsilon;
    float one;
    float dx1, dy1, dx2, dy2;
    State *st = (State *)arg3;
    int i;
    st->unk8 = *(s32 *)((char *)arg0 + 0xC);
    if (((s32 (*)(void *, void *, void *, void *))projectPointOnPathDefault)(arg0, (void *)arg1, arg3, &st->frac) != 0) return;
    if (st->node == 0) {
        st->node = findPathStretch((float *)arg1, (void *)arg2, *(void **)((char *)arg0 + 0x2C));
        st->frac = 0.0f;
    }
    if (st->node == 0) return;

    one = 1.0f;
    epsilon = 0.0005f;
    zero = 0.0f;
    for (i = 0; i < 10; i++) {
        node = st->node;
        fraction = st->frac;
        next = *(void **)((char *)node + 0x14);
        scratch[2] = *(float *)((char *)node + 8) + fraction * (*(float *)((char *)next + 8) - *(float *)((char *)node + 8));
        scratch[3] = *(float *)((char *)node + 0xC) + fraction * (*(float *)((char *)next + 0xC) - *(float *)((char *)node + 0xC));
        scratch[4] = *(float *)node + fraction * (*(float *)next - *(float *)node);
        scratch[5] = *(float *)((char *)node + 4) + fraction * (*(float *)((char *)next + 4) - *(float *)((char *)node + 4));
        length = (float)mslSqrt(scratch[2] * scratch[2] + scratch[3] * scratch[3]);
        length = one / length;
        scratch[2] *= length;
        scratch[3] *= length;
        scratch[0] = ((float *)arg1)[0] - scratch[4];
        scratch[1] = ((float *)arg1)[1] - scratch[5];
        dot = scratch[2] * scratch[0] + scratch[3] * scratch[1];
        if ((float)__fabs((double)dot) < epsilon) break;
        if (dot < zero) {
            st->frac = zero;
            break;
        }
        while (dot > *(float *)((char *)st->node + 0x18)) {
            dot -= *(float *)((char *)st->node + 0x18);
            st->node = *(void **)((char *)st->node + 0x14);
        }
        st->frac = dot / *(float *)((char *)st->node + 0x18);
    }
}

#pragma ctrloop on
s32 pathFollowerStep(Unk_80135278 *self, const float *point)
{
  extern double mslSqrt(float);
  s32 result;
  s32 count;
  s32 count2;
  register char *node;
  float inv;
  float d;
  float t;
  if (projectPointOnPathDefault((void *) self, (void *) point, (void *) (&self->unk_4), (void *) (&self->unk_8)) == 0)
  {
    node = (char *) self->unk_4;
    result = 2;
    t = self->unk_8;
    self->unk_20 = (*((float *) node)) + (t * ((*((float *) (*((char **) (node + 0x14))))) - (*((float *) node))));
    self->unk_24 = (*((float *) (node + 4))) + (t * ((*((float *) ((*((char **) (node + 0x14))) + 4))) - (*((float *) (node + 4)))));
    self->unk_10 = (*((float *) (node + 8))) + (t * ((*((float *) ((*((char **) (node + 0x14))) + 8))) - (*((float *) (node + 8)))));
    self->unk_14 = (*((float *) (node + 12))) + (t * ((*((float *) ((*((char **) (node + 0x14))) + 12))) - (*((float *) (node + 12)))));
    inv = 1.0f / ((float) mslSqrt((self->unk_10 * self->unk_10) + (self->unk_14 * self->unk_14)));
    self->unk_10 *= inv;
    self->unk_14 *= inv;
    self->unk_18 = point[0] - self->unk_20;
    self->unk_1c = point[1] - self->unk_24;
    {
      float limit = 4.575f + ((*((float *) (((char *) self->unk_4) + 0x28))) * 0.5f);
      self->unk_28 = ((float) __fabs((self->unk_1c * self->unk_10) + ((-self->unk_18) * self->unk_14))) > limit;
    }
    d = ((self->unk_10 * self->unk_18) + (self->unk_14 * self->unk_1c)) / (*((float *) (node + 0x18)));
    if ((t + d) > 1.0f)
    {
      t = 0.0f;
      count = 1000;
      result = 2;
      while (count--)
      {
        node = *((char **) (node + 0x14));
        if ((*((s32 *) (node + 0x10))) == 0)
        {
          result = 0;
        }
        self->unk_20 = *((float *) node);
        self->unk_24 = *((float *) (node + 4));
        self->unk_10 = *((float *) (node + 8));
        self->unk_14 = *((float *) (node + 12));
        self->unk_18 = point[0] - self->unk_20;
        self->unk_1c = point[1] - self->unk_24;
        d = ((self->unk_10 * self->unk_18) + (self->unk_14 * self->unk_1c)) / (*((float *) (node + 0x18)));
        if (d < 1.0f)
        {
          t = (t > d) ? (t) : (d);
          break;
        }
      }
    }
    else
    {
      t += d;
      if (t < 0.0f)
      {
        result = 3;
        count2 = 10;
        if ((*((u8 *) (node + 0x34))) == 0)
        {
          while (t < 0.0f)
          {
            char *data = (char *) self->unk_2c;
            t += 1.0f;
            if (node != (*((char **) (((char *) self->unk_2c) + 0x1c))))
            {
              node -= 0x3c;
            }
            else
            {
              result = 1;
              node = ((*((char **) (data + 0x1c))) + (((*((unsigned long *) (data + 0x18))) >> 16) * 0x3c)) - 0x3c;
            }
            if ((--count2) == 0)
            {
              t = 0.0f;
              break;
            }
          }
        }
        else
        {
          t = 0.0f;
        }
      }
    }
    self->unk_4 = (s32) node;
    self->unk_8 = t;
    return result;
  }
  else
  {
    float t2;
    node = (char *) self->unk_4;
    t2 = self->unk_8;
    self->unk_20 = (*((float *) node)) + (t2 * ((*((float *) (*((char **) (node + 0x14))))) - (*((float *) node))));
    self->unk_24 = (*((float *) (node + 4))) + (t2 * ((*((float *) ((*((char **) (node + 0x14))) + 4))) - (*((float *) (node + 4)))));
    self->unk_10 = (*((float *) (node + 8))) + (t2 * ((*((float *) ((*((char **) (node + 0x14))) + 8))) - (*((float *) (node + 8)))));
    self->unk_14 = (t2 * ((*((float *) ((*((char **) (node + 0x14))) + 12))) - (*((float *) (node + 12))))) + (*((float *) (node + 12)));
    inv = 1.0f / ((float) mslSqrt((self->unk_10 * self->unk_10) + (self->unk_14 * self->unk_14)));
    self->unk_10 *= inv;
    self->unk_14 *= inv;
    self->unk_18 = point[0] - self->unk_20;
    self->unk_1c = point[1] - self->unk_24;
    return 2;
  }
}
/* Place a path sample: start from the stretch the follower's path begins with and walk
   the circular stretch list until the next stretch starts at or beyond `distance` (or the
   stretches stop continuing, tag +0x34), then set the sample's stretch, the 0..1 fraction
   along it and tag 0 -- with no stretch at all the tag stays PATH_SAMPLE_NOT_FOUND. */
void samplePathAhead(PathSample *sample, void *follower, float distance) {
    PathNode *node;
    PathNode *next;
    float initial = lbl_80561320;
    sample->node = 0;
    next = *(PathNode **)((char *)follower + 0x2C);  /* the follower's path resource */
    sample->tag = PATH_SAMPLE_NOT_FOUND;
    sample->fraction = initial;
    node = *(PathNode **)((char *)next + 0x20);      /* the stretch the path starts with */
    sample->node = node;
    if (node != 0) {
        for (;;) {
            node = sample->node;
            next = *(PathNode **)((char *)node + 0x14);
            if (next->pathDistance >= distance) break;
            if (*(u8 *)((char *)next + 0x34) != 3) break;
            sample->node = next;
        }
        sample->fraction = (distance - node->pathDistance) / node->length;
    }
    sample->tag = 0;
}
#pragma scheduling on
/* Advance a path follower by `amount` world units, carrying leftover distance across stretch boundaries, and sample the resulting position, unit direction, interpolated node value and new place into whichever outputs are non-null; with no start node, outputs fall back to (0,0)/(0,1). */ void advancePathFollower(PathCursor *cursor, PathVec *posOut, PathVec *dirOut, float *valueOut, PathSample *sampleOut, float amount) {
    /* Move the follower's place along its path by `amount` world units and read
     * the path there.  Every output is optional: posOut gets the position,
     * dirOut the path direction scaled to unit length, valueOut the node value
     * interpolated across the stretch and sampleOut the new place (stretch,
     * fraction and tag).  Distance left over at the end of one stretch carries
     * into the next nodes; with no node to work from the outputs fall back to
     * position (0, 0) and direction (0, 1). */
    extern double mslSqrt(float);  // sqrt
    float stretchLength;
    register float fraction;
    float remaining;
    float dirLenSq;
    float dx;
    float dy;
    float scale;
    float distancePastEnd;
    int sampleTag;
    PathNode *node;

    node = cursor->sample.node;
    if (node == 0) {
        if (dirOut != 0) {
            float second;
            float first;
            first = lbl_80561320;   // 0.0f
            second = lbl_80561324;  // 1.0f
            dirOut->x = first;
            dirOut->y = second;
        }
        if (posOut != 0) {
            float zero = lbl_80561320;
            posOut->x = zero;
            posOut->y = zero;
        }
        return;
    }
    stretchLength = node->length;
    fraction = cursor->sample.fraction;
    remaining = amount / stretchLength;
    if (fraction + remaining > lbl_80561324) {  // past the end of this stretch
        distancePastEnd = lbl_80561324 - fraction;
        node = PATH_NEXT(node);
        remaining = amount - distancePastEnd * stretchLength;
        while (remaining > node->length) {  // walk whole stretches off
            stretchLength = node->length;
            node = PATH_NEXT(node);
            remaining -= stretchLength;
        }
        fraction = remaining / node->length;
    } else {
        fraction += remaining;
    }
    if (posOut != 0) {  // the position between this node and the next
        dx = PATH_NEXT(node)->x - node->x;
        posOut->x = node->x + fraction * dx;
        dy = PATH_NEXT(node)->y - node->y;
        posOut->y = node->y + fraction * dy;
    }
    if (dirOut != 0) {  // the direction there, scaled to unit length
        dx = PATH_NEXT(node)->dirX - node->dirX;
        dirOut->x = node->dirX + fraction * dx;
        dy = PATH_NEXT(node)->dirY - node->dirY;
        dirOut->y = node->dirY + fraction * dy;
        dirLenSq = (dirOut->x * dirOut->x) + (dirOut->y * dirOut->y);
        scale = lbl_80561324 / (float)mslSqrt(dirLenSq);
        dirOut->x *= scale;
        dirOut->y *= scale;
    }
    if (sampleOut != 0) {
        sampleTag = cursor->sample.tag;
        sampleOut->node = node;
        sampleOut->fraction = fraction;
        sampleOut->tag = sampleTag;
    }
    if (valueOut != 0) {  // the node value across the same stretch
        float endValue;
        float startValue;
        endValue = PATH_NEXT(node)->value;
        startValue = node->value;
        *valueOut = startValue + fraction * (endValue - startValue);
    }
}
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Set the path follower's active resource. If the requested resource differs from the
 * current one, reset the follower state, store the new resource, and report whether
 * a resource was selected (0 -> cleared/success, nonzero -> selected). If unchanged,
 * return 2 to indicate no update was needed. */
/* Set the path follower's active resource; on change, reset follower state, store the resource, and return 0/1 (cleared/selected), or 2 when unchanged. */ s32 setPathFollowerResource(Unk_80135278 *follower, s32 resource) {
    if ((unsigned long)resource != (unsigned long)follower->unk_2c) {
        resetPathFollowerState(follower);
        follower->unk_2c = resource;
        switch (resource) {
        default:
            return 1;
        case 0:
            return 0;
        }
    }
    return 2;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
extern void initLineTimesBuffer(void *, s32, s32);
extern void updatePathFollowerRange(void *);
extern s32 sLineSamplerVTable[];
#pragma cplusplus on
extern "C" void *initLineSampler(void *self, s32 hasData, s32 resource) {
    /* Construct the line sampler embedded in `self`: run the path-follower base
       init, install the line-sampler vtable and clear its sample fields, then
       resolve the line resource (query the PSSystem singleton's slot when the
       caller passed 0).  If the resource's set-res succeeds, either build the
       per-node sample buffer from the resource's node count (data at self+0x2C,
       count = *(s32*)(data+0x18) >> 16, plus 2 slack) when `hasData` is set, or
       clear the buffer fields; then run the follower's start-of-range update. */
    struct LineSampler {
        virtual s32 getRes(s32);
        virtual s32 setRes(s32);
        char pad[0x4C];
        s32 sampleBuf;      /* +0x50 */
        s32 sampleCount;    /* +0x54 */
        volatile s32 sampleState; /* +0x58 */
    };
    LineSampler *s = (LineSampler *)self;
    ((void (*)(void *))constructPathFollower)(self);
    s->sampleState = 0;
    *(s32 **)s = sLineSamplerVTable;
    s->sampleCount = 0;
    s->sampleBuf = 0;
    if (resource == 0) {
        LineSampler *sys = (LineSampler *)getSceneCallbackSingleton();
        resource = sys->getRes(0);
    }
    if (s->setRes(resource) != 0) {
        if (hasData != 0) {
            void *data = *(void **)((char *)s + 0x2C);
            initLineTimesBuffer(&s->sampleBuf, *(s32 *)((char *)data + 0x18) >> 16, 2);
        } else {
            s->sampleState = 0;
            s->sampleCount = 0;
            s->sampleBuf = 0;
        }
        ((void (*)(void *))updatePathFollowerRange)(self);
    }
    return self;
}
#pragma cplusplus reset
extern s32 operatorNewArray(s32, void *);
extern s32 sDlatLongTimesTag[];
/* Initialize an entry buffer: store base/count, compute total capacity, and
 * allocate a 4-byte-per-entry array tagged "dlatlong:times". */
/* Build a line-sampler times buffer at `entry`: store the node count at +4, node count + slack as the capacity at +8, and a 4-bytes-per-node array tagged "dlatlong:times" at +0. */ void initLineTimesBuffer(void *entry, s32 nodeCount, s32 slackCount) {
    s32 capacity = nodeCount + slackCount;
    *(s32 *)((char *)entry + 4) = nodeCount;
    *(s32 *)((char *)entry + 8) = capacity;
    *(s32 *)entry = operatorNewArray(capacity * 4, sDlatLongTimesTag);
}

#pragma scheduling invalid_target
/* Applies a resource to the follower; on success (res == 1) resets progress/counter fields and, if a path table is set, loads the initial step count from the resource (+0x18 >> 16). */
/* Give the path follower a new resource: when it actually changed (setPathFollowerResource answers 1), clear the elapsed distance and step counters and, if a sample table is already allocated, set its count from the path resource's node count at data+0x18. */ s32 applyPathFollowerResource(void *self, s32 resource) {
    Unk_80135278 *follower = (Unk_80135278 *)self;
    s32 res = setPathFollowerResource(follower, resource);
    if (res == 1) {
        follower->unk_34 = 0;
        follower->unk_5c = 0;
        if (follower->unk_50 != 0) {
            follower->unk_54 = *(s32 *)((u8 *)follower->unk_2c + 0x18) >> 16;
        }
    }
    return res;
}
#pragma scheduling reset
/* Read the path offset from the follower's resource and run updatePathFollower over the 8-unit range starting there. */ void updatePathFollowerRange(void *follower) {
    /* Read the path offset from the follower's resource and run the update over the 8-unit range starting there. */
    int start = *(int *)(*(char **)((char *)follower + 0x2C) + 0x1C);
    updatePathFollower((int)follower, start, start + 8, 1, 0);
}

#pragma scheduling on
void updatePathFollower(int arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
  s32 offset;
  s32 i;
  initPathFollower((void *) arg0, arg1, arg2, arg4);
  setPathRightPerpendicular((void *) arg0);
  if ((arg3 != 0) && ((*((s32 *) (((char *) arg0) + 0x50))) != 0))
  {
    float a = sCurrentGameTime;
    float f = lbl_8056133C + a;
    for (i = 0, offset = 0; i < (*((s32 *) (((char *) arg0) + 0x54))); i++, offset += 4)
    {
      *((float *) ((*((char **) (((char *) arg0) + 0x50))) + offset)) = f;
    }

    clearPathUpdateFlag((void *) arg0);
  }
  else
  {
    clearPathUpdateFlag((void *) arg0);
  }
  {
    Unk_80135278 *obj = (Unk_80135278 *) arg0;
    volatile float *v = (volatile float *) obj;
    Unk_80135278 *p;
    float a;
    float z;
    float c;
    float e;
    float d;
    float f;
    float g;
    float h;
    float b;
    a = -v[4]; z = lbl_80561320;
    obj->unk_44 = z;
    b = v[6];
    obj->unk_4c = z;
    c = v[7]; d = *((volatile float *) (((char *) p) + 0x18)); e = *((volatile float *) (((char *) p) + 0x1c));
    a *= c;
    f = v[2]; g = v[5];
    d *= f;
    obj->unk_5c = 0;
    h = g * b;
    obj->unk_60 = 0;
    e += d;
    a = h + a;
    obj->unk_48 = e;
    obj->unk_40 = a;
  }
}
/* Clear the path follower's path-update flag byte at +0x64 (just past the
   Unk_80135278 struct's last field); updatePathFollower calls it after sampling
   and the placement code calls it when resetting a follower. */
void clearPathUpdateFlag(void *follower) {
    *(signed char *)((char *)follower + 0x64) = 0;
}

#pragma push
#pragma scheduling 603
volatile int fn_80136068(void *arg0, void *arg1, int arg2)
{
  extern float sCurrentGameTime;
  extern float lbl_80561324;
  extern const float lbl_80561338;
  extern const float lbl_80561340;
  extern const float lbl_80561348;
  char *self = (char *) arg0;
  struct 
  {
    char *node;
    float fraction;
    int saved;
  } locals;
  int changed;
  int status;
  int base;
  unsigned int start;
  extern float lbl_80561344;
  unsigned int end;
  int base2;
  int keep;
  char *head;
  float length;
  float old48;
  float old40;
  float value;
  float edge;
  float delta;
  if ((*((void **) (self + 0x2C))) == 0)
  {
    return 2;
  }
  locals.node = *((char **) (self + 4));
  locals.fraction = *((float *) (self + 8));
  changed = locals.node != (*((char **) (self + 0x60)));
  locals.saved = *((int *) (self + 0xC));
  status = ((int (*)(void *, void *)) pathFollowerStepThunk)(arg0, arg1);
  base = *((int *) (self + 0x34));
  start = *((unsigned int *) (locals.node + 0x10));
  if (base != 0)
  {
    end = *((unsigned int *) (((char *) (*((void **) (self + 0x2C)))) + 0x18));
    start = (end + (start - base)) % end;
  }
  head = *((char **) (self + 4));
  if (status == 0)
  {
    if (arg2 != 0)
    {
      char *walk = locals.node;
      float total = lbl_80561324 - locals.fraction;
      unsigned int index;
      base2 = *((volatile int *) (self + 0x34));
      goto kpad_cond;
      kpad_body:
      total += lbl_80561324;

      kpad_cond:
      walk = *((char **) (walk + 0x14));

      index = *((unsigned int *) (walk + 0x10));
      if (base2 != 0)
      {
        unsigned int size = *((unsigned int *) (((char *) (*((void **) (self + 0x2C)))) + 0x18));
        index = (size + (index - base2)) % size;
      }
      if (index > start)
      {
        goto kpad_body;
      }
      walk = locals.node;
      length = lbl_80561324 - locals.fraction;
      goto len_cond;
      len_body:
      length += lbl_80561324;

      len_cond:
      walk = *((char **) (walk + 0x14));

      if (walk != head)
      {
        goto len_body;
      }
      *((float *) arg2) = lbl_80561340 * (lbl_80561324 - (total / (length + (*((float *) (self + 8))))));
    }
  }
  {
    char *saved = *((char **) (self + 0x5C));
    if ((saved != 0) && ((status == 2) || (status == 0)))
    {
      int cleanupBase = *((volatile int *) (self + 0x34));
      float fill = sCurrentGameTime;
      unsigned int a = *((unsigned int *) (saved + 0x10));
      if (cleanupBase != 0)
      {
        unsigned int size = *((unsigned int *) (((char *) (*((void **) (self + 0x2C)))) + 0x18));
        a = (size + (a - cleanupBase)) % size;
      }
      start = ((int) a) >> 16;
      {
        unsigned int b = *((unsigned int *) ((*((char **) (self + 4))) + 0x10));
        do
        {
          if (cleanupBase != 0)
          {
            unsigned int size = *((unsigned int *) (((char *) (*((void **) (self + 0x2C)))) + 0x18));
            b = (size + (b - cleanupBase)) % size;
          }
          end = ((int) b) >> 16;
        }
        while (0);
      }
      while (((unsigned int) start) != ((unsigned int) end))
      {
        *((float *) ((*((char **) (self + 0x50))) + (start * 4))) = fill;
        start = (start + 1) % (*((unsigned int *) (self + 0x54)));
      }

    }
  }
  *((char **) (self + 0x5C)) = *((char **) (self + 4));
  setPathRightPerpendicular(arg0);
  {
    old48 = *((float *) (self + 0x48));
    old40 = *((float *) (self + 0x40));
    *((float *) (self + 0x48)) = (*((float *) ((*((char **) (self + 4))) + 0x1C))) + ((*((float *) ((*((char **) (self + 4))) + 0x18))) * (*((float *) (self + 8))));
    *((float *) (self + 0x40)) = ((*((float *) (self + 0x18))) * (*((float *) (self + 0x14)))) + ((-(*((float *) (self + 0x10)))) * (*((float *) (self + 0x1C))));
    keep = 1;
    if (!changed)
    {
      char *cur = *((char * volatile *) (self + 4));
      int diff = 1;
      if ((*((unsigned char *) (locals.node + 0x35))) == (*((unsigned char *) (cur + 0x35))))
      {
        if ((*((unsigned char *) (locals.node + 0x34))) == (*((unsigned char *) (cur + 0x34))))
        {
          diff = 0;
        }
      }
      if (!diff)
      {
        keep = 0;
      }
    }
    if (!keep)
    {
      value = (*((float *) (self + 0x48))) - old48;
      *((float *) (self + 0x4C)) = value;
      edge = *((float *) (((*((char **) (self + 0x2C))) + ((*((unsigned char *) ((*((char **) (self + 4))) + 0x34))) * 4)) + 8));
      if (value < ((-edge) * lbl_80561338))
      {
        *((float *) (self + 0x4C)) = value + edge;
      }
      delta = ((float) lbl_80561344) * ((*((float *) (self + 0x40))) - old40);
      *((float *) (self + 0x4C)) *= lbl_80561344;
      *((float *) (self + 0x44)) = delta + (lbl_80561348 * ((*((float *) (self + 0x44))) - delta));
    }
  }
  *((char **) (self + 0x60)) = *((char **) (self + 4));
  return status;
}
#pragma pop
int samplePathNodeValue(void *follower, PathSample *__restrict sample) {
    /* Interpolate the integer value of the path node at sample's position toward
     * the next node's value (PathSample/PathNode), using the follower's default
     * end value when the next node has none. */
    volatile void *node = sample->node;
    int startValue = *(int *)((char *)node + 0x10);
    int endValue = *(int *)((char *)*(void **)((char *)node + 0x14) + 0x10);
    if (endValue == 0) {
        endValue = *(int *)((char *)*(void **)((char *)follower + 0x2C) + 0x18);
    }
    return startValue + (unsigned int)(sample->fraction * (float)(endValue - startValue));
}
#pragma pop
extern float lbl_80561358;
extern double lbl_80561360;
/* Turn a packed spline position (node index << 16 | fraction of the segment in
 * 0..65535) into a path sample: the node record at that index of the follower's
 * node array, the fraction as 0..1, and tag 0 because the sample is valid. */
void samplePathAtPackedPosition(PathSample *hit, const void *self, s32 packedPosition) {
    char *path = *(char **)((char *)self + 0x2C);
    unsigned long index = ((unsigned long)packedPosition) >> 16;
    float fraction = (float)(unsigned short)packedPosition / 65535.0f;
    hit->node = (PathNode *)(*(char **)(path + 0x1C) + index * 0x3C);
    hit->fraction = fraction;
    hit->tag = 0;
}

extern double fmodThunk(double, double);
extern void Abend_Log(const char *, ...);
extern const char lbl_8032BE30[];
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void samplePathAtDistance(PathSample *out, Unk_80135278 *self, float distance) {
    /* Sample a path at a (possibly negative) distance: wrap it into one path
     * period, walk the node list to find the stretch that contains it, and output
     * that node, the 0..1 fraction along it and the follower's tag.  Leaves tag
     * 0x2710 and a null node when the follower has no path. */
    char *path = (char *)*(void **)((char *)self + 0x2c);
    char *node;
    char *nextNode;
    char *firstNode;
    float *pathLength;
    float wrappedDistance;
    s32 tag;
    s32 guard;
    if (path == 0) {
        float zero = lbl_80561320;
        out->node = 0;
        out->tag = 0x2710;
        out->fraction = zero;
        return;
    }
    tag = *(s32 *)((char *)self + 0xc);
    if (distance > lbl_80561320) {
        pathLength = (float *)(path + 8);
        wrappedDistance = (float)fmodThunk(distance, *pathLength);
    } else {
        pathLength = (float *)(path + 8);
        wrappedDistance = *pathLength - (float)fmodThunk(-distance, *pathLength);
    }
    guard = 0x2710;
    node = *(char **)(path + 0x1c);
    firstNode = *(char **)((char *)*(void * volatile *)((char *)self + 0x2c) + 0x1c);
    for (;;) {
        nextNode = *(char **)(node + 0x14);
        if (nextNode == firstNode)
            break;
        if (*(float *)(nextNode + 0x1c) >= wrappedDistance)
            break;
        guard--;
        node = nextNode;
        if (guard <= 0) {
            Abend_Log(lbl_8032BE30, tag, (double)wrappedDistance, (double)*pathLength);
            wrappedDistance = lbl_80561320;
            node = *(char **)((char *)*(void * volatile *)((char *)self + 0x2c) + 0x1c);
            break;
        }
    }
    if (*(u8 *)(node + 0x34) != *(u8 *)(nextNode + 0x34)) {
        wrappedDistance = lbl_80561320;
    } else {
        wrappedDistance = (wrappedDistance - *(float *)(node + 0x1c)) / *(float *)(node + 0x18);
    }
    out->node = (PathNode *)node;
    out->fraction = wrappedDistance;
    out->tag = tag;
}
#pragma cplusplus reset

#pragma scheduling invalid_target
/* Fill `sample` with the place a world point projects onto: start from "not
 * found" (no stretch, fraction 0, tag PATH_SAMPLE_NOT_FOUND), then let
 * fn_801355C0 search the follower's path for the stretch the point sits
 * beside and overwrite the sample with it. */
void samplePathAtPoint(PathSample *sample, void *path, void *point) {
    float zero = lbl_80561320;
    sample->node = 0;
    sample->tag = PATH_SAMPLE_NOT_FOUND;
    sample->fraction = zero;
    fn_801355C0(path, (s32)point, 0, sample, 0);
}
float fn_801365C4(Unk_80135278 *a, Unk_80135278 *b)
{
  register s32 pos;
  register s32 offset;
  register void *data;
  register s32 unk34;
  register s32 same;
  s32 i;
  s32 j;
  unsigned long length;
  Unk_80135278 *p;
  float value;
  float result;
  data = (void *) a->unk_2c;
  if ((((data == 0) || (b->unk_4 == 0)) || (a->unk_4 == 0)) || (b->unk_54 != a->unk_54))
  {
    return lbl_80561320;
  }
  p = (Unk_80135278 *) a->unk_4;
  unk34 = a->unk_34;
  pos = *((s32 *) (((char *) p) + 0x10));
  same = p == ((Unk_80135278 *) (*b).unk_4);
  offset = (0, (((-same) | same) >> 31) - 1);
  if (unk34 != 0)
  {
    length = *((unsigned long *) (((char *) data) + 0x18));
    pos = (length + (pos - unk34)) % length;
  }
  i = ((pos >> 16) + (a->unk_54 + offset)) % a->unk_54;
  j = (i + 1) % a->unk_54;
  value = (a->unk_8 * (b->unk_50[j] - b->unk_50[((pos >> 16) + (a->unk_54 + offset)) % a->unk_54])) + b->unk_50[i];
  if (same)
  {
    result = (a->unk_8 * (a->unk_50[j] - a->unk_50[i])) + a->unk_50[i];
  }
  else
  {
    result = sCurrentGameTime;
  }
  return result - value;
}
#pragma pop
/* Whether the world vector `vec` points backwards along a path follower's
 * direction by more than `backThreshold`: dot(dir, vec) < -backThreshold, over the
 * vector's x and z (the path is flat).  The direction is the follower's
 * normalized one along the path (unk_10/unk_14, kept unit length by the
 * samplers).  Returns 0 when the follower has no current path (unk_4) or that
 * path has no node array (+0x1C).  updateWrongWayFlag calls it every frame with a
 * vehicle's vector and 4.44444 to count how long it is driven the wrong way. */
s32 vecPointsBackwardsAlongPath(Unk_80135278 *follower, WorldVec *vec, float backThreshold) {
    if (follower->unk_4 == 0 || *(s32 *)(follower->unk_2c + 0x1C) == 0)
        return 0;
    return (vec->x * follower->unk_10 + vec->z * follower->unk_14) < -backThreshold;
}

/* Compute the right-hand perpendicular of the 2D direction stored at +0x10/+0x14
 * and save it at +0x38/+0x3c: (x, y) becomes (y, -x). */
/* Compute the right-hand perpendicular (y, -x) of the path direction at +0x10/+0x14 and store it at +0x38/+0x3c. */ void setPathRightPerpendicular(void *path) {
    float x = *(float *)((char *)path + 0x10);
    float y = *(float *)((char *)path + 0x14);
    *(float *)((char *)path + 0x38) = y;
    *(float *)((char *)path + 0x3C) = -x;
}

extern void *getSceneCallbackSingleton(void);

typedef struct {
    void *unk_0;
    void *unk_4;
    void *(*unk_8)(void *, s32);
} Vt_8013672C;

typedef struct {
    Vt_8013672C *vtbl;
} Unk_8013672C_vt;

#pragma cplusplus on
/* Return the current course-progress value held by the active course path tracker (entry 0, field +8). */ extern "C" float getPathProgress(void) {
    /* Return the current course-progress value held by the active course path tracker (entry 0, field +8). */
    class CourseTracker {
    public:
        virtual void *getEntry(s32 index);
    };
    CourseTracker *tracker = (CourseTracker *)getSceneCallbackSingleton();
    void *entry = tracker->getEntry(0);
    return *(float *)((char *)entry + 8);
}
#pragma cplusplus reset
/* Scene-init wrapper: forwards to installSceneCallbackSingleton, which loads the PSSystem setup data and installs
 * the global callback singleton (sSceneCallbackSingleton). Called just before AI car setup (fn_8013477C). */
/* Scene-init wrapper: forwards to installSceneCallbackSingleton, which loads the PSSystem setup data and installs sSceneCallbackSingleton; called from beginWorldCommon just before AI car setup. */ void createSceneCallbackSingleton(void) {
    installSceneCallbackSingleton();
}

/* Scene-teardown wrapper: forwards to deleteSceneCallbackSingleton, which destroys the global PSSystem callback singleton and clears its pointer. */ void destroySceneCallbackSingleton(void) {
    deleteSceneCallbackSingleton();
}

/* Destructor for a dlatlong CenterLine tracker: frees the per-segment times array at +0x50, runs the base CenterLine destructor, and frees the object when deleteFlag > 0. */
/* Deleting destructor for the dlatlong CenterLine tracker: free the per-segment times array at +0x50, run the base CenterLine destructor, operator-delete self when deleteFlag > 0. */ void *destroyDlatLongCenterLineTracker(void *self, s32 deleteFlag) {
#define Mem_Free freeNewArrayBlock
#define CenterLine_Destroy destroySubobject
#define OperatorDelete fn_80128668
    struct DLatLongTracker { char pad[0x50]; void *times; } *tracker = self;
    if (self != 0) {
        if (&tracker->times != 0) {
            if (tracker->times != 0) {
                Mem_Free((s32)tracker->times);
            }
            tracker->times = 0;
        }
        CenterLine_Destroy(self, 0);
        if (deleteFlag > 0) {
            OperatorDelete(self);
        }
    }
    return self;
#undef OperatorDelete
#undef CenterLine_Destroy
#undef Mem_Free
}

#pragma cplusplus on
/* For objects whose virtual kind (vtable +0xC) reports 1: initialize the object's path follower at point/hint with start node 0, like restartPathFollower but without the restart flag. */ extern "C" void startPathFollower(void *object, s32 unused, s32 point, s32 hint, s32 unused2) {
    struct Dummy {
        virtual s32 f0();
        virtual s32 f1();
    };
#define GetObjectType f1
#define InitPathFollower initPathFollower
    /* Calls a virtual type/getter on arg0; if it reports type 1, initializes the path follower state. */
    s32 objectType = ((Dummy *)object)->GetObjectType();
    if (objectType == 1) {
        InitPathFollower((Unk_80135278 *)object, point, hint, 0);
    }
#undef GetObjectType
#undef InitPathFollower
}
#pragma cplusplus on
extern "C" void restartPathFollower(void *object, s32 unused, s32 point, s32 hint, s32 unused2) {
    /* Redirect hook for objects whose virtual kind is 1: (re)start the object's path follower
     * at `point`/`hint` with the restart flag set, leaving any existing state alone otherwise. */
    struct Dummy {
        virtual s32 f0();
        virtual s32 f1();
    };
    s32 objectType = ((Dummy *)object)->f1();
    if (objectType == 1) {
        updatePathFollower((int)object, point, hint, 1, 0);
    }
}
