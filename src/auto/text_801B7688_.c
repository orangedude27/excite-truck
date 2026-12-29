// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern float lbl_80562708;
extern float sUnitScale;
extern float sMinDirLength;
#pragma dont_inline applyPathSample
void applyPathSample(int, int, int, float, float, float);
double mslSqrt(float);
void setupGroundCameraFrame(int, float *, float *);
extern void *getRaceStateBlock(void);
extern int getActivePhysicsCommandFlags(void);
extern int getActivePhysicsMode(void);
extern int getGlobalModeFlagPrevFrame(void);
/* Determine a control/result state for a physics command request.
 * Returns 1 by default, 2 when the command flags bit 0x100 is clear, and can
 * return 0, 3, or 4 depending on the active command mode, command flags, and
 * the cached per-frame mode flag. Requests 0x50/0x51 are forced to 0 while
 * that cached flag is set. */
/* Derive the start-placement mode (0-4) from a start type (0x50-0x53) using the physics-command flags, active command mode and the cached per-frame mode flag. */ int deriveStartMode(int startType) {
    int mode;
    int activeMode;
    int isIdleMode;
    int physicsCommandFlags;

    physicsCommandFlags = *((int *)getRaceStateBlock() + 1);
    mode = 1;
    if (physicsCommandFlags & 0x100) {
        activeMode = getActivePhysicsMode();
        isIdleMode = (activeMode == 0);
        switch (startType) {
        case 0x51:
            if (isIdleMode != 0 || activeMode == 1) mode = 0;
            break;
        case 0x50:
        case 0x52:
            if (isIdleMode != 0) mode = 0;
            if (activeMode == 1) mode = 3;
            if (getActivePhysicsCommandFlags() & 0x400) mode = 4;
            break;
        case 0x53:
            break;
        }
    } else {
        mode = 2;
    }

    if (getGlobalModeFlagPrevFrame() != 0 && (unsigned)(startType - 0x50) <= 1) mode = 0;
    return mode;
}

double cos(double);
double sin(double);
 #pragma scheduling invalid_target
 #pragma push
  #pragma processor 750
void fn_801B7760(int arg0, const void *arg1, float farg0, float farg1)
{
  struct Vector
  {
    float x;
    float y;
    float z;
    float w;
    int pad;
    struct Vector * volatile next;
  };
  struct Args
  {
    struct Vector *value;
    float t;
  };
  struct Vector *p = ((const struct Args *) arg1)->value;
  float t = ((const struct Args *) arg1)->t;
  float angle = farg1;
  float offset = farg0;
  volatile double temp;
  float value[4];
  value[2] = p->x + (t * (p->next->x - p->x));
  value[3] = p->y + (t * (p->next->y - p->y));
  value[0] = p->z + (t * (p->next->z - p->z));
  value[1] = p->w + (t * (p->next->w - p->w));
  {
    float length = mslSqrt((value[0] * value[0]) + (value[1] * value[1]));
    float scale = sUnitScale / length;
    float z;
    value[0] *= scale;
    value[1] *= scale;
    temp = *((double *) (&value[0]));
    z = value[0];
    {
      float normW = ((float *) (&temp))[1];
      float normZ = ((float *) (&temp))[0];
      double negZ = -((double) normZ);
      value[2] += normW * offset;
      value[3] += (float)negZ * offset;
      ((float *) (&temp))[0] = normW;
      ((float *) (&temp))[1] = negZ;
    }
    offset = (float) cos(angle);
    {
      float w;
      float zz;
      float sine = (float) sin(angle);
      w = value[1];
      zz = value[0];
      value[0] = (zz * offset) - (w * sine);
      value[1] = (z * sine) + (w * offset);
    }
  }
  setupGroundCameraFrame(arg0, &value[2], value);
  *((int *) (((char *) arg0) + 0x3C)) = 0;
}
#pragma pop
#pragma scheduling on
extern void samplePathAhead(void *, float);
extern void samplePathAtDistance(void *, float);
#pragma push
#pragma processor 750
void applyPathSample(int placement, int pathFollower, int startType, float heightOffset, float distance, float angle) {
    /* Sample the path follower at `distance` - the wrapping sampler when startType is 0,
       the raw follower sampler otherwise - then apply the resulting {node, fraction, tag}
       sample to `placement` with heightOffset and angle via fn_801B7760. */
    struct PathSample {
        void *node;
        float fraction;
        int tag;
    };
    struct PathSample samples[3];
    (void)pathFollower;
    samples[2].node = 0;
    samples[2].tag = 0x2710;
    samples[2].fraction = 0.0f;
    if (startType != 0) {
        ((void (*)(void *, void *, float))samplePathAhead)(&samples[1], (void *)pathFollower, distance);
        samples[2].node = samples[1].node;
        samples[2].fraction = samples[1].fraction;
        samples[2].tag = samples[1].tag;
    } else {
        ((void (*)(void *, void *, float))samplePathAtDistance)(&samples[0], (void *)pathFollower, distance);
        samples[2].node = samples[0].node;
        samples[2].fraction = samples[0].fraction;
        samples[2].tag = samples[0].tag;
    }
    ((void (*)(int, const void *, float, float))fn_801B7760)(placement, &samples[2], heightOffset, angle);
}
#pragma pop

/* Return the carLength field (+0x04) of the currently selected AI driver league. */ float getCurrentLeagueCarLength(void) {
#define getCurrentLeague getLeagueData
    /* Return the carLength field (+0x04) of the currently selected AI driver
     * league; passing -1 to getCurrentLeague selects the active league. */
    return *(float *)((char *)getCurrentLeague(-1) + 4);
#undef getCurrentLeague
}

#pragma dont_inline getCurrentLeagueCarLength
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma ppc_psq_save off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma cplusplus on
extern "C" float lbl_80562700, lbl_80562708, lbl_8056270C, lbl_80562710, lbl_80562714;
extern "C" double lbl_80562718;
extern "C" void *getDeitySlotThunk(unsigned int);
extern "C" unsigned int getDeitySlotPlacement(unsigned int);
extern "C" float getAIGapDistance(void);
extern "C" void *getSceneCallbackSingleton(float);
extern "C" float getCurrentLeagueCarLength(void);
extern "C" float getAiRateScale(void);
extern "C" void applyPathSample(int, int, int, float, float, float);
extern "C" void *getRaceStateBlock(void);
/* Set up an audio placement for start modes 1/2: derive the interpolation from
   the slot and active league, apply it through applyPathSample, then set the
   placement's three output coefficients. */
/* Set up an audio placement for race start modes 1/2: derive an interpolation from the slot and active AI league, apply it through applyPathSample, then write the placement's three output coefficients. */ extern "C" void setupStartAudioPlacement(void *placement, unsigned int slot, int startType) {
    struct V1 {
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void v3(); virtual void v4(); virtual int v5();
    };
    struct V2 {
        virtual void w0(); virtual void *w1(int); virtual void w2();
        virtual void *w3();
    };
    struct Node {
        char pad[0x10];
        unsigned int key;
        Node *next;
        char pad2[4];
        float value;
    };
    unsigned int slotIndex = slot;
    unsigned voiceSource = ((V1 *)getDeitySlotThunk(slotIndex))->v5();
    float interp = getAIGapDistance();
    float carLength = getCurrentLeagueCarLength();
    interp = lbl_8056270C + (carLength + interp);
    if (startType != 0x53 && startType != 0x54) slotIndex = getDeitySlotPlacement((unsigned)slotIndex);
    float side = (slotIndex & 1) ? lbl_80562700 : -lbl_80562700;
    float negLength = -getCurrentLeagueCarLength();
    float phase = negLength * lbl_80562710;
    float baseOffset = lbl_80562714;
    unsigned long signBit = slotIndex >> 31;
    register int half = (int)(signBit + slotIndex) >> 1;
    interp = phase - (float)half * interp;
    V2 *listHolder = (V2 *)((V2 *)getSceneCallbackSingleton(phase))->w1(0);
    Node *head = *(Node **)((char *)listHolder + 0x1C);
    Node *node = head;
    Node *best = head;
    do {
        if (node->key > best->key) best = node;
        node = node->next;
    } while (node != head);
    float delta = best->value - baseOffset;
    interp = ((int *)((char *)getRaceStateBlock() + 0x10))[0] & 1 ? interp : delta + interp;
    applyPathSample((int)placement, voiceSource, 0, side, interp, lbl_80562708);
    if (*(int *)((char *)placement + 0x44) == 1) {
        float scale = getAiRateScale();
        *(float *)((char *)placement + 0x30) = *(float *)((char *)placement + 0x18) * scale;
        *(float *)((char *)placement + 0x34) = *(float *)((char *)placement + 0x1C) * scale;
        *(float *)((char *)placement + 0x38) = *(float *)((char *)placement + 0x20) * scale;
    } else {
        float fixedValue = lbl_80562708;
        *(float *)((char *)placement + (int)0x30) = fixedValue;
        *(float *)((char *)placement + 0x34) = fixedValue;
        *(float *)((char *)placement + 0x38) = fixedValue;
    }
}
#pragma cplusplus reset
#pragma pop
#pragma cplusplus reset

void PSVECCrossProduct(float *, float *, float *);
void PSVECNormalize(float *, float *);
#pragma push
#pragma scheduling gekko
void fn_801B7BA8(float *arg0, float *arg1, float *arg2) {
    float a[3];
    float b[3];
    float c[3];
    const float *p1 = arg1;
    const float *p2 = arg2;
    float v, w, u, z, y, x;

    y = p1[1];
    u = p2[0];
    w = 0.0f;
    x = p1[0];
    z = p1[2];
    v = p2[1];
    a[0] = x;
    a[1] = y;
    a[2] = z;
    b[0] = u;
    b[1] = w;
    b[2] = v;
    PSVECCrossProduct(a, b, c);
    PSVECCrossProduct(c, a, b);
    PSVECNormalize(c, c);
    PSVECNormalize(a, a);
    PSVECNormalize(b, b);
    arg0[0] = c[0]; arg0[1] = c[1]; arg0[2] = c[2];
    arg0[3] = a[0]; arg0[4] = a[1]; arg0[5] = a[2];
    arg0[6] = b[0]; arg0[7] = b[1]; arg0[8] = b[2];
}
#pragma scheduling 603
void invalidateIndex(void *, float *, float *);
int probeGroundSurface(void *, float *);
void queryGroundFromPoint(void *, float *, float *, int *);
void fn_801B7BA8(float *, float *, float *);
extern float lbl_80562710, lbl_80562724, lbl_80562728, lbl_8056272C;
#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma use_lmw_stmw off
#pragma ppc_psq_save off
void setupGroundCameraFrame(int arg0, float *arg1, float *arg2)
{
#pragma opt_common_subs off
#pragma opt_loop_invariants off
  struct M3
  {
    float m[9];
  };
  struct V3
  {
    float x;
    float y;
    float z;
  };
  struct XF
  {
    struct M3 m;
    struct V3 p;
  } xf;
  struct V2
  {
    float x;
    float y;
  };
  float pts[9];
  float normal[3];
  float delta1[3];
  float delta2[3];
  struct V2 d;
  struct V2 v;
  float *p;
  int sp8;
  int failed;
  register int i;
  float a;
  float b;
  float z;

  float p0x;
  float p0z;
  float p1x;
  float p1z;
  float zero = lbl_80562708;

  d = *((struct V2 *) arg2);
  z = -d.x;
  a = arg1[0];
  b = arg1[1];
  p1x = (a + (arg2[0] * 0.5f)) + (d.y * 0.5f);
  p1z = (b + (arg2[1] * 0.5f)) + (z * 0.5f);
  p0x = a + (arg2[0] * -0.5f);
  p0z = b + (arg2[1] * -0.5f);
  xf.p.x = a;
  xf.p.y = zero;
  xf.p.z = b;
  normal[0] = zero;
  normal[1] = 1.0f;
  normal[2] = zero;
  d.x = d.y;
  d.y = z;
  pts[0] = p0x;
  pts[1] = zero;
  pts[2] = p0z;
  pts[3] = p1x;
  pts[4] = zero;
  pts[5] = p1z;
  v.x = p1x + (d.x * -1.0f);
  v.y = p1z + (d.y * -1.0f);
  pts[6] = v.x;
  pts[7] = zero;
  pts[8] = v.y;
  ((void (*)(void *)) invalidateIndex)(((char *) arg0) + 0x40);
  failed = 0;
  for (i = 0, p = pts; i < 3; i++, p += 3)
  {
    if (probeGroundSurface(((char *) arg0) + 0x40, p) == 0)
    {
      failed = 1;
      break;
    }
  }

  if (failed == 0)
  {
    queryGroundFromPoint(((char *) arg0) + 0x40, &xf.p.x, normal, &sp8);
    delta1[0] = pts[3] - pts[0];
    delta1[1] = pts[4] - pts[1];
    delta1[2] = pts[5] - pts[2];
    delta2[0] = pts[6] - pts[0];
    delta2[1] = pts[7] - pts[1];
    delta2[2] = pts[8] - pts[2];
    PSVECCrossProduct(delta2, delta1, normal);
    PSVECNormalize(normal, normal);
  }
  else
  {
    ((void (*)(void *)) invalidateIndex)(((char *) arg0) + 0x40);
    queryGroundFromPoint(((char *) arg0) + 0x40, &xf.p.x, normal, &sp8);
  }
  fn_801B7BA8(xf.m.m, normal, arg2);
  xf.p.x += xf.m.m[3] * lbl_8056272C;
  xf.p.y += xf.m.m[4] * lbl_8056272C;
  xf.p.z += xf.m.m[5] * lbl_8056272C;
  *((struct M3 *) arg0) = xf.m;
  *((struct V3 *) (((char *) arg0) + 0x24)) = xf.p;
  ((int *) arg0)[0xF] = 0;
  ((float *) arg0)[0xC] = 0.0f;
  ((float *) arg0)[0xD] = 0.0f;
  ((float *) arg0)[0xE] = 0.0f;
}
#pragma pop
extern void *getSessionOwner(void);
extern void applyPathSample(int, int, int, float, float, float);
extern void applyPathSampleMode1(int, int, float, float);
extern float lbl_80562720;
extern const float lbl_80562730;
extern float lbl_80562734;
#pragma push
#pragma processor 750
/* Place a car at its start slot: distance along the track is slot*20, plus a base height when the scene has a height source object. Modes 0/3/4 of the start-placement dispatcher. */ void setupStartPlacement(void *placement, int startSlot, int startType) {
    void *owner;
    void *sceneData;
    void *heightSource;
    float slotDistance;
    float baseHeight;

    /* Position arg0 relative to the current root: offset from a subobject if present, else use a scaled delta. */
    (void)startType;
    slotDistance = lbl_80562730;
    if (*(void **)((char *)*(void **)((char *)getSessionOwner() + 0x2C) + 0x20) != 0) {
        sceneData = *(void **)((char *)getSessionOwner() + 0x2C);
        heightSource = *(void **)((char *)sceneData + 0x20);
        baseHeight = lbl_80562734 + *(float *)((char *)heightSource + 0x1C);
        owner = getSessionOwner();
        applyPathSampleMode1((int)placement, (int)owner, lbl_80562708, (lbl_80562720 + baseHeight) + (float)startSlot * slotDistance);
    } else {
        owner = getSessionOwner();
        applyPathSample((int)placement, (int)owner, 0, lbl_80562708, (float)startSlot * slotDistance, lbl_80562708);
    }
}
#pragma pop
/* Place an object from an interpolated path sample through the core position path, with no final rotation (angle 0.0f). */ void applyPathSampleNoRotation(int placement, int sample, float offset) {
    /* Position `obj` from `source` (a value/t descriptor) via the core
     * interpolation/normalization path, with no final rotation (angle 0.0f). */
    ((void (*)(int, const void *, float, float))fn_801B7760)(placement, (const void *)sample, offset, lbl_80562708);
}

#pragma dont_inline applyPathSample
/* Position `obj` from `source` through the mode-0 (wrapping) path sampler; final angle 0.0f. */
void applyPathSampleMode0(int obj, int source, float offset, float interp) {
    applyPathSample(obj, source, 0, offset, interp, lbl_80562708);
}

#pragma dont_inline applyPathSample
/* Place `target` at the point `distance` along `pathFollower`, using the
   forward (mode 1) sampler and a height offset; the final rotation is zero. */
void applyPathSampleMode1(int target, int pathFollower, float heightOffset, float distance) {
    applyPathSample(target, pathFollower, 1, heightOffset, distance, lbl_80562708);
}
/* Build a ground camera frame on target from a waypoint record's horizontal position (+0x24/+0x2C) and facing direction (+0x18/+0x20) normalized to unit length (floored at sMinDirLength). */
void setupWaypointCameraFrame(int target, const void *record) {
    float position[2];
    float direction[2];
    float dirX;
    float dirZ;
    float dirLenSq;
    float posX;
    float posZ;
    float dirLen;
    float invDirLen;

    dirX = *(float *)((char *)record + 0x18);
    dirZ = *(float *)((char *)record + 0x20);
    dirLenSq = dirX * dirX + dirZ * dirZ;
    posX = *(float *)((char *)record + 0x24);
    posZ = *(float *)((char *)record + 0x2C);
    position[0] = posX;
    position[1] = posZ;
    direction[0] = dirX;
    direction[1] = dirZ;
    dirLen = (float)((double (*)(float, float, float, float, float))mslSqrt)(
        dirLenSq, dirZ, dirX, posZ, posX);
    invDirLen = (sMinDirLength > dirLen) ? sMinDirLength : dirLen;
    invDirLen = sUnitScale / invDirLen;
    direction[0] *= invDirLen;
    direction[1] *= invDirLen;
    setupGroundCameraFrame(target, position, direction);
}
extern char lbl_80336718[];
extern int Abend_Panic(char *, ...);
#pragma dont_inline on
/* Clear the placement, let the UI fill it, else derive the start mode and dispatch to the matching placement routine. */ void dispatchStartPlacement(void *placement, int slot, int startType) {
    #define sUnknownStartModeFmt lbl_80336718
    #define sPanic Abend_Panic
    /* Clears a car-placement result, lets the UI try to fill it first, otherwise
     * derives a start mode from startType, records it at +0x44 and dispatches to
     * the matching placement routine (panicking on an unrecognised mode). */
    int mode;
    memset(placement, 0, 80);
    if (getGlobalModeFlagPrevFrame() == 0) {
        if (amasterQueryPlacement(placement, slot, startType) != 0)
            return;
    }
    mode = deriveStartMode(startType);
    *(int *)((char *)placement + 0x44) = mode;
    switch (mode) {
        case 3:
        case 4:
        case 0:
            setupStartPlacement(placement, slot, startType);
            return;
        case 1:
        case 2:
            setupStartAudioPlacement(placement, slot, startType);
            return;
        default:
            sPanic(sUnknownStartModeFmt, mode);
    }
    #undef sPanic
    #undef sUnknownStartModeFmt
}
#pragma dont_inline reset
