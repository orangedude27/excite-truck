// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern float lbl_80562B38;
extern float sMinTimeSpan;
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
extern void *getResourceData(void *, int, int *, int, int, u8 *);
extern void Abend_Panic(const char *, ...);
extern char lbl_80339200[];
extern char lbl_80339218[];
#define SWAP2(q, a, b) do { u8 t = (q)[a]; (q)[a] = (q)[b]; (q)[b] = t; } while (0)
#define SWAP4(q, o) do { SWAP2(q, (o), (o) + 3); SWAP2(q, (o) + 1, (o) + 2); } while (0)
#define SWAP2T(q, a, b, t) do { (t) = (q)[a]; (q)[a] = (q)[b]; (q)[b] = (t); } while (0)
#define SWAP4T(q, o, t) do { SWAP2T(q, (o), (o) + 3, t); SWAP2T(q, (o) + 1, (o) + 2, t); } while (0)

#pragma opt_propagation off
#pragma scheduling invalid_target
void *fn_801D9CC4(void *arg0)
{
  int type = 0;
  u8 flag = 0;
  volatile u8 *base;
  u8 t;
  int i;
  int j;
  u32 off;
  volatile u8 *e;
  volatile u8 *r;
  base = (volatile u8 *) getResourceData(arg0, 0x50507468, &type, 0, 0, &flag);
  if (base == 0)
  {
    Abend_Panic(lbl_80339200, arg0);
    return 0;
  }
  if (type != 0)
  {
    Abend_Panic(lbl_80339218, arg0, type, 0);
    return 0;
  }
  if (flag != 0)
  {
    SWAP4T(base, 0, t);
    e = base + 4;
    for (i = 0; i < *((s32 *) base); e += 0x18, i++)
    {
      SWAP4T(e, 0x10, t);
      SWAP4T(e, 0x14, t);
      *((u32 *) (e + 0x14)) = (u32) (base + (*((u32 *) (e + 0x14))));
      for (j = 0, off = 0; j < (*((s32 *) (e + 0x10))); j++, off += 0x20)
      {
        r = ((volatile u8 *) (*((u32 *) (e + 0x14)))) + off;
        SWAP4T(r, 0, t);
        SWAP4T(r, 4, t);
        SWAP4T(r, 8, t);
        SWAP4T(r, 0xC, t);
        SWAP4T(r, 0x10, t);
        SWAP4T(r, 0x14, t);
        SWAP4T(r, 0x18, t);
        SWAP4T(r, 0x1C, t);
      }
    }
  }
  return (void *) base;
}
#pragma opt_propagation reset
/* Tail-call wrapper so pathman code can drop a resource reference. */
void releaseResourceThunk(void *resource) {
    releaseResource(resource);
}

void initPathCursor(void* cursor) {
    /* Initialize a path-follower cursor: clear its three header words (padding,
     * curve pointer at +4, segment index at +8) and set its current time (+0xC) to 0.0. */
    volatile int *header = (volatile int *)cursor;
    float initialTime = lbl_80562B38;
    header[0] = 0;
    header[1] = 0;
    header[2] = 0;
    *(volatile float *)((char *)cursor + 0xC) = initialTime;
}

extern int fn_80128668(void);
extern float lbl_80562B38;
extern int strcmp(const char *, const char *);
/* Deleting-destructor helper: frees the object with MemFree when deleting (shouldDelete > 0), then returns it. */ int freeObjectIfDeleting(int self, int shouldDelete) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (self != 0 && shouldDelete > 0) {
        fn_80128668();
    }
    return self;
}

#pragma scheduling invalid_target
/* Initializes a parsed-table catalog: raw table at +0, pointer to its first 0x18-byte entry at +4 when the table is non-null and has entries, zero at +8, default float at +0xC. */ void initTableCatalog(void *self, int *entries) {
    /* Initialize a parsed-table catalog object: +0 raw table, +4 pointer to its first 0x18-byte entry (when count > 0), +8 zero, +0xC default float. */
    float defaultWeight = lbl_80562B38;
    int entriesMissing = (entries == 0);
    *(int **)self = entries;
    *(int *)((char *)self + 8) = 0;
    *(float *)((char *)self + 0xC) = defaultWeight;
    if (!entriesMissing && *entries > 0)
        *(int *)((char *)self + 4) = (int)(entries + 1);
    else
        *(int *)((char *)self + 4) = 0;
}
#pragma scheduling on
#pragma use_lmw_stmw off
/* Return 1 if any 0x18-byte entry (name at +4) in the table pointed to by *arg0 matches arg1. */
int catalogContainsName(char **catalog, const char *name) {
    register int offset;
    register int count;
    register char *base;
    register int index;

    base = *catalog;
    count = *(int *)base;
    index = 0;
    offset = 0;
    while (index < count) {
        if (strcmp(base + offset + 4, name) == 0)
            return 1;
        offset += 0x18;
        index++;
    }
    return 0;
}
#pragma use_lmw_stmw reset

/* Return a pointer to the name field (offset 4) of the 0x18-byte table entry at index, or NULL if index is out of range. */
/* Return a pointer to the name field (offset 4) of the 0x18-byte catalog entry at index, or NULL if index is out of range. */ void *catalogEntryName(int **catalog, int index) {
    int *table = *catalog;
    if (index < *table) {
        return (char *)table + index * 0x18 + 4;
    }
    return 0;
}

#pragma use_lmw_stmw off
/* Look up an entry by name in the catalog's 0x18-byte entry table (names at +4), store the entry pointer in the catalog's selected-entry slot (+4) and return 1, or return 0 if absent. */ int catalogSelectEntry(void *catalog, const char *name, int unused) {
    /* Find a named entry (0x18-byte stride) in a table at lookup[0] and store its address in lookup[1]. */
    register int entryOffset;
    register int entryCount;
    register char *entryNames;
    register int entryIndex;
    char *rawTable;

    rawTable = *(char **)catalog;
    entryCount = *(int *)rawTable;
    entryNames = rawTable + 4;
    entryIndex = 0;
    entryOffset = 0;
    while (entryIndex < entryCount) {
        if (strcmp(entryNames + entryOffset, name) == 0) {
            *(char **)((char *)catalog + 4) = entryNames + entryIndex * 0x18;
            return 1;
        }
        entryOffset += 0x18;
        entryIndex++;
    }
    return 0;
}

#pragma push
#pragma scheduling invalid_target
/* Advance a path-follower cursor's time (+0xC) by `delta`, then re-resolve its segment
 * index (+8) against the curve's keyframes: the curve at cursor+4 holds its segment count
 * at +0x10 and an array of 0x20-byte keyframes at +0x14 (each keyframe's entry time at
 * +0 and its next keyframe's time at +8).  A non-negative delta walks the index forward
 * while the next keyframe's time is below the new time; a negative one walks it back
 * while the current keyframe's time is above it.  The index stays within [0, count-1]. */
void advancePathCursor(void *cursor, float delta) {
    struct PathCursor { int pad0; void *curve; int index; float time; };
    volatile struct PathCursor *vs = (volatile struct PathCursor *)cursor;
    float zero;
    float oldTime;
    float *keyframes;
    void *curve;
    int index;
    if (vs->curve == 0) {
        return;
    }
    zero = lbl_80562B38;
    oldTime = vs->time;
    vs->time = oldTime + delta;
    if (delta >= zero) goto forward;
    goto backward_check;
forward:
    goto fwd_body;
fwd_inc:
    ++vs->index;
fwd_body:
    curve = (void *)vs->curve;
    index = vs->index;
    if (index + 1 >= *(int *)((char *)curve + 0x10)) {
        return;
    }
    keyframes = *(float **)((char *)curve + 0x14);
    if (*(float *)((char *)cursor + 0xC) > keyframes[index * 8 + 8]) {
        goto fwd_inc;
    } else {
        return;
    }
    goto backward_check;
backward:
    --vs->index;
backward_check:
    index = vs->index;
    if (index <= 0) {
        return;
    }
    curve = (void *)vs->curve;
    keyframes = *(float **)((char *)curve + 0x14);
    if (keyframes[index * 8] > *(float *)((char *)cursor + 0xC)) goto backward;
}
#pragma scheduling on
#pragma pop

/* Seek a path-follower cursor to time `value` (cursor +0xC) and reset its keyframe segment index (+8) to 0, then walk the index forward while the next keyframe's entry time is at or below the value, stopping at the curve's last segment. */ void seekPathCursor(void *cursor, float time) {
    /* Seek a path-follower cursor to `value`: store it as the current value (+0xC), reset the
       segment index (+8) to 0, then advance that index while the next keyframe's time (the
       second float, +8, of each 0x20-byte keyframe in the curve's array at curve+0x14) is
       at or below the value. */
    float *keyframeTimes;
    int segmentIndex;
    *(float *)((char *)cursor + 0xC) = time;
    *(int *)((char *)cursor + 8) = 0;
    if (*(void **)((char *)cursor + 4) == 0) return;
    while (*(int *)((char *)cursor + 8) + 1 < *(int *)((char *)*(void **)((char *)cursor + 4) + 0x10)) {
        segmentIndex = *(int *)((char *)cursor + 8);
        keyframeTimes = *(float **)((char *)*(void **)((char *)cursor + 4) + 0x14);
        if (keyframeTimes[segmentIndex * 8 + 8] > *(float *)((char *)cursor + 0xC)) return;
        *(int *)((char *)cursor + 8) = *(int *)((char *)cursor + 8) + 1;
    }
}

/* Finds the two path keyframes surrounding the cursor's time (clamped to the last segment) and returns them with the interpolation factor t; returns 0 if the cursor has no curve. */ int findPathSegment(void *pathCursor, void **outCurrent, void **outNext, float *outT) {
    /* Find the two 0x20-byte path keyframes surrounding the cursor's time and
     * return them with the interpolation factor, clamped to the last segment. */
    register int segment;
    register void *curve;
    register int maxSegment;
    register float *keyframes;
    register float *nextKeyframe;
    register float *currentKeyframe;
    register float time;
    register float timeSpan;
    register float elapsed;

    curve = *(void **)((char *)pathCursor + 4);
    if (curve != 0) {
        maxSegment = *(int *)((char *)curve + 0x10) - 2;
        segment = *(int *)((char *)pathCursor + 8);
        if (maxSegment >= segment) {
        } else {
            segment = maxSegment;
        }

        keyframes = *(float **)((char *)curve + 0x14);
        nextKeyframe = keyframes + (segment + 1) * 8;
        currentKeyframe = keyframes + segment * 8;
        time = *(float *)((char *)pathCursor + 0xC);
        time = (time < *nextKeyframe) ? time : *nextKeyframe;
        timeSpan = *nextKeyframe - *currentKeyframe;
        timeSpan = (timeSpan > sMinTimeSpan) ? timeSpan : sMinTimeSpan;
        elapsed = time - *currentKeyframe;

        *(float **)outCurrent = currentKeyframe;
        *(float **)outNext = nextKeyframe;
        *outT = elapsed / timeSpan;
        return 1;
    }
    return 0;
}

extern float lbl_80562B40, lbl_80562B44, lbl_80562B48, lbl_80562B4C;
__declspec(section ".data") extern float s_floatEpsilon;
extern double mslSqrt(float);
extern double acosThunk(double);
extern double sin(double);
extern double __fabs(double);
extern int findPathSegment(void *, void **, void **, float *);
extern float __fabsf(float);
#pragma push
#pragma cplusplus on
struct PathVec3 {
    float x, y, z;
    PathVec3 operator-(const PathVec3 &o) const {
        PathVec3 r;
        r.x = x - o.x; r.y = y - o.y; r.z = z - o.z;
        return r;
    }
    PathVec3 operator*(float s) const {
        PathVec3 r;
        r.x = x * s; r.y = y * s; r.z = z * s;
        return r;
    }
    static PathVec3 lerp(const PathVec3 &a, const PathVec3 &b, float t) {
        PathVec3 r;
        r.z = a.z + t * (b.z - a.z);
        r.y = a.y + t * (b.y - a.y);
        r.x = a.x + t * (b.x - a.x);
        return r;
    }
};
struct PathQuat {
    float x, y, z, w;
    PathQuat operator+(const PathQuat &o) const {
        PathQuat r;
        r.x = x + o.x; r.y = y + o.y; r.z = z + o.z; r.w = w + o.w;
        return r;
    }
    PathQuat operator*(float s) const {
        PathQuat r;
        r.x = x * s; r.y = y * s; r.z = z * s; r.w = w * s;
        return r;
    }
    void nlerp(const PathQuat &a, const PathQuat &b, float t) {
        float omt = 1.0f - t;
        w = a.w * omt + b.w * t;
        z = a.z * omt + b.z * t;
        y = a.y * omt + b.y * t;
        x = a.x * omt + b.x * t;
        float inv = 1.0f / (float)mslSqrt(x * x + (y * y + (w * w + z * z)));
        y *= inv;
        z *= inv;
        x *= inv;
        w *= inv;
    }
    void toMatrix(float *m) const {
        float x2 = x + x;
        float y2 = y + y;
        float z2 = z + z;
        float xx = x * x2;
        float yy = y * y2;
        float zz = z * z2;
        float xy = x * y2;
        float xz = x * z2;
        float yz = y * z2;
        float wx = w * x2;
        float wy = w * y2;
        float wz = w * z2;
        m[0] = 1.0f - (yy + zz);
        m[4] = 1.0f - (xx + zz);
        m[6] = xz + wy;
        m[3] = xy - wz;
        m[1] = xy + wz;
        m[7] = yz - wx;
        m[2] = xz - wy;
        m[5] = yz + wx;
        m[8] = 1.0f - (xx + yy);
    }
    PathVec3 toAxisAngle() const {
        PathVec3 r;
        float angle = (float)acosThunk(w);
        float s = (float)sin(angle);
        if ((float)__fabs(s) > s_floatEpsilon) {
            float k = 2.0f * angle / s;
            r.x = x * k; r.y = y * k; r.z = z * k;
        } else {
            r.x = 0.0f; r.y = 0.0f; r.z = 0.0f;
        }
        return r;
    }
};
struct PathKeyframe {
    float time;
    PathVec3 pos;
    PathQuat rot;
};
struct PathMatrix34 {
    float m[9];
    PathVec3 pos;
};
#pragma cplusplus off
#pragma pop
#pragma push
#pragma scheduling 603
#pragma processor 750
int fn_801DA294(void *arg0, void *arg1, void *arg2, void *arg3) {
    float *a = 0, *b = 0;
    float t = 0.0f;
    float q[4], dl[3], qa[4], qb[4], ax[3], tr[3];
    float inv, sc, len, w, omt;
    float *m = (float *)arg1, *d = (float *)arg2, *r = (float *)arg3;
    if (findPathSegment(arg0, (void **)&a, (void **)&b, &t) != 0) {
        {
            float *pa = a;
            float *pb = b;
            tr[2] = pa[3] + t * (pb[3] - pa[3]);
            tr[1] = pa[2] + t * (pb[2] - pa[2]);
            tr[0] = pa[1] + t * (pb[1] - pa[1]);
        }
        m[11] = tr[2];
        m[10] = tr[1];
        m[9] = tr[0];
        omt = 1.0f - t;
        q[3] = a[7] * omt + b[7] * t;
        q[2] = a[6] * omt + b[6] * t;
        q[1] = a[5] * omt + b[5] * t;
        q[0] = a[4] * omt + b[4] * t;
        inv = 1.0f / (float)mslSqrt(q[0] * q[0] + (q[1] * q[1] + (q[3] * q[3] + q[2] * q[2])));
        q[1] *= inv;
        q[2] *= inv;
        q[0] *= inv;
        q[3] *= inv;
        {
            float x2 = q[0] + q[0];
            float y2 = q[1] + q[1];
            float z2 = q[2] + q[2];
            float xx = q[0] * x2;
            float yy = q[1] * y2;
            float zz = q[2] * z2;
            float xy = q[0] * y2;
            float xz = q[0] * z2;
            float yz = q[1] * z2;
            float wx = q[3] * x2;
            float wy = q[3] * y2;
            float wz = q[3] * z2;
            m[0] = 1.0f - (yy + zz);
            m[4] = 1.0f - (xx + zz);
            m[6] = xz + wy;
            m[3] = xy - wz;
            m[1] = xy + wz;
            m[7] = yz - wx;
            m[2] = xz - wy;
            m[5] = yz + wx;
            m[8] = 1.0f - (xx + yy);
        }
        {
            float *pa = a;
            float *pb = b;
            len = pb[0] - pa[0];
            w = 1e-5f;
            sc = 1.0f / (w > len ? w : len);
            dl[0] = pb[1] - pa[1];
            dl[1] = pb[2] - pa[2];
            dl[2] = pb[3] - pa[3];
        }
        d[0] = dl[0] * sc;
        d[1] = dl[1] * sc;
        d[2] = dl[2] * sc;
        qa[0] = a[4] * -1.0f;
        qa[1] = a[5] * -1.0f;
        qa[2] = a[6] * -1.0f;
        qa[3] = a[7] * -1.0f;
        qb[0] = b[4] + qa[0];
        qb[1] = b[5] + qa[1];
        qb[2] = b[6] + qa[2];
        qb[3] = b[7] + qa[3];
        len = acosThunk(qb[3]);
        w = sin(len);
        if ((float)__fabs(w) > s_floatEpsilon) {
            inv = 2.0f * len / w;
            ax[0] = qb[0] * inv;
            ax[1] = qb[1] * inv;
            ax[2] = qb[2] * inv;
        } else {
            ax[0] = 0.0f;
            ax[1] = 0.0f;
            ax[2] = 0.0f;
        }
        r[0] = ax[0] * sc;
        r[1] = ax[1] * sc;
        r[2] = ax[2] * sc;
        return 1;
    }
    return 0;
}
/* Path-cursor query: nonzero when the cursor's current time (+0xC) is at or past the time of the last keyframe of its path (+4), so the follower has finished the path. */ int hasReachedPathEnd(void *cursor) {
    void *path;
    int keyframeCount;
    float *keyframes;
    /* Return nonzero when the player's current time has reached the final keyframe of its path. */
    path = *(void **)((char *)cursor + 4);
    if (path != 0) {
        keyframeCount = *(int *)((char *)path + 0x10);
        keyframes = *(float **)((char *)path + 0x14);
        return *(float *)((char *)cursor + 0xC) >= keyframes[(keyframeCount - 1) * 8];
    }
    return 0;
}

/* Return nonzero when the path follower has a path (+4) and its current time (+0xC)
 * is still at or before zero, i.e. it sits at the start of the path. */
int isAtPathStart(void *player) {
    if (*(void **)((char *)player + 4) != 0)
        return *(float *)((char *)player + 0xC) <= lbl_80562B38;
    return 0;
}

extern float sMinTimeSpan;
float getPathEndTime(void *player) {
    /* Return the time held in the final keyframe (8 floats per keyframe) of the
     * player's path, or 0.0 when it has no path. */
    void *path = *(void **)((char *)player + 4);
    if (path != 0) {
        int keyCount = *(int *)((char *)path + 0x10);
        float *keys = *(float **)((char *)path + 0x14);
        return keys[(keyCount - 1) * 8];
    }
    return 0.0f;
}

