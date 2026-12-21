#include "types.h"
void moveObjectToward(s32, s32);
static inline void transform_802A8A4C(f32 *m, f32 *src, f32 *dst) {
    if (src == dst) {
        f32 x=dst[0], y=dst[1], z=dst[2];
        dst[0]=z*m[6]+(x*m[0]+y*m[3]);
        dst[1]=z*m[7]+(x*m[1]+y*m[4]);
        dst[2]=z*m[8]+(x*m[2]+y*m[5]);
    } else {
        dst[0]=src[2]*m[6]+(src[0]*m[0]+src[1]*m[3]);
        dst[1]=src[2]*m[7]+(src[0]*m[1]+src[1]*m[4]);
        dst[2]=src[2]*m[8]+(src[0]*m[2]+src[1]*m[5]);
    }
}
extern f32 PSVECDotProduct(const void *, const void *);
extern void PSVECNormalize(const void *, void *);
__declspec(section ".data") extern f32 s_floatEpsilon;
extern f32 lbl_80564928, lbl_8056494C;
extern void *memset(void *, int, unsigned long);
extern void *memcpy(void *, const void *, unsigned long);
extern f32 randFloatBetween(f32, f32);
extern f32 lbl_80564944, lbl_80564948, lbl_80564950;
extern void *getQuietValueFile(void *);
extern void *operatorNew(int, void *);
extern int boundedSprintf(char *, int, const char *, ...);
extern int mrModelCreateFromPath(int, int, int);
extern void invalidateIndex(void *);
extern void probeGroundSurface(void *, void *);
extern int Abend_Log(const char *, ...);
extern void releaseValueFile(void *);
extern int stricmp(const char *, const char *);
extern char lbl_80349D08[];
extern char lbl_8055CC38[8], lbl_8055CC40[8], lbl_8055CC48[8], lbl_8055CC50[4], lbl_8055CC54[4];
extern f32 lbl_8056492C, lbl_80564930, lbl_80564934, lbl_80564938, lbl_8056493C, lbl_80564940;


extern f32 sCurrentGameTime;

extern s32 gModelGroupRegistry[];
extern f32 sFrameDelta;
extern f32 sLastGameTime;
extern f32 sDefaultFrameDelta;

s32 getRecordArrayCount(void* ptr);
s32 getRecordArrayElement(s32 *arg0, s32 arg1);
void updateModelGroupMovement(void);
void emptyPoolEntryCtor(void);

/* No-op constructor callback passed to the array-construction helper for each 0x1C-byte
   pool entry in sPoolEntries (see initPoolState); the entries need no initialization. */
/* No-op constructor callback for each 0x1C-byte entry of sPoolEntries in initPoolState; entries need no initialization. */ void emptyPoolEntryCtor(void) {

}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma scheduling 603
extern "C" void fn_802A81F0(void) {
    struct Mgr {
        virtual void m0(); virtual void *child(int);
    };
    struct Obj {
        virtual char *name(); virtual int has(const char *); virtual void m2(); virtual void *get(const char *);
        virtual void m4(); virtual int count(const char *); virtual void m6(); virtual float getf(const char *);
        virtual float getd(const char *, float); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void m12(); virtual long long get2(const char *);
    };
    struct Cfg { char unk0[0x68]; char unk68[4]; };
    int off;
    int *tbl;
    Cfg *cfg = (Cfg *)lbl_80349D08;
    char *entry; /* cfg pooled */
    int i;
    Mgr *mgr;
    int index;
    Obj *obj;
    int found;
    int j, k;
    float base, ofs;
    union { long long ll; double d; } ra;
    union { double d; float f[2]; } rb;
    char name[0x40];
    char tmp[8];
    gModelGroupRegistry[1] = 0;
    mgr = (Mgr *)getQuietValueFile(cfg->unk0);
    if (!mgr) return;
    index = 1;
    obj = (Obj *)mgr->child(0);
    base = 0.0f;
    found = 0;
    while (obj) {
        if (stricmp(obj->name(), lbl_8055CC38) == 0) {
            tbl = (int *)gModelGroupRegistry[0];
            off = gModelGroupRegistry[1]++ << 2;
            entry = (char *)operatorNew(0x578, lbl_8055CC38);
            if (entry) {
                *(char **)(entry + 0x28) = entry + 0x34;
                *(int *)(entry + 0x30) = 4;
                *(char **)(entry + 0x6c) = entry + 0x78;
                *(int *)(entry + 0x74) = 0x20;
                *(int *)(entry + 0x70) = 0;
                *(int *)(entry + 0x2c) = 0;
                for (i = 0; i < *(int *)(entry + 0x30); i++) {
                    boundedSprintf(name, 0x40, lbl_8055CC40, i);
                    if (obj->has(name)) {
                        j = mrModelCreateFromPath((int)obj->get(name), 0, 0);
                        {
                            int idx = *(int *)(entry + 0x2c);
                            int *arr = *(int **)(entry + 0x28);
                            *(int *)(entry + 0x2c) = idx + 1;
                            arr[idx] = j;
                        }
                    }
                }
                *(int *)(entry + 0x70) = 0;
                k = obj->count(lbl_8055CC48);
                for (i = 0; i < k; i++)
                    *(int *)(entry + 0x70) += 1;
                ra.ll = obj->get2(lbl_8055CC50);
                rb.d = ra.d;
                *(float *)(entry + 0x60) = rb.f[0];
                *(float *)(entry + 0x64) = base;
                *(float *)(entry + 0x68) = rb.f[1];
                ofs = obj->getf(lbl_8055CC54);
                invalidateIndex(tmp);
                probeGroundSurface(tmp, entry + 0x60);
                *(float *)(entry + 0x64) += ofs;
                *(float *)(entry + 0x44) = obj->getd(cfg->unk0 + 0xc, 100.0f);
                *(float *)(entry + 0x48) = obj->getd(cfg->unk0 + 0x18, 30.0f);
                *(float *)(entry + 0x4c) = obj->getd(cfg->unk0 + 0x24, 20.0f);
                *(float *)(entry + 0x50) = obj->getd(cfg->unk0 + 0x30, 30.0f);
                *(float *)(entry + 0x54) = obj->getd(cfg->unk0 + 0x40, 70.0f);
                *(float *)(entry + 0x58) = obj->getd(cfg->unk0 + 0x50, 45.0f);
                *(float *)(entry + 0x5c) = obj->getd(cfg->unk0 + 0x5c, 180.0f);
            }
            *(int *)((char *)tbl + off) = (int)entry;
            found++;
        }
        obj = (Obj *)mgr->child(index);
        index++;
    }
    Abend_Log(cfg->unk68, found);
    releaseValueFile(mgr);
}
#pragma cplusplus reset
#pragma pop

extern void fn_80128668(void *);
extern void MRModel_ReleaseModel(s32);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Release every model group tracked by the global registry: delete each group's
   model handles, clear its counters/lists and free the group object itself. */
/* Release every model group in gModelGroupRegistry: drop each group's model-instance handles, clear its lists and free the group object. */ void releaseAllModelGroups(void) {
    typedef struct {
        u8 unk_0x0[0x28];
        s32 *modelHandles;
        s32 modelHandleCount;
        s32 modelHandleCapacity;
        u8 unk_0x34[0x38];
        s32 *extraList;
        s32 extraCount;
        s32 extraCapacity;
    } ModelGroup;
    ModelGroup *group;
    s32 handleIndex;
    s32 byteOffset;
    s32 handleByteOffset;
    s32 groupIndex;
    byteOffset = groupIndex = 0;
    while (groupIndex < gModelGroupRegistry[1]) {
        group = *(ModelGroup **)((u32)gModelGroupRegistry[0] + byteOffset);
        if (group != 0) {
            handleIndex = 0;
            handleByteOffset = 0;
            while (handleIndex < group->modelHandleCount) {
                MRModel_ReleaseModel(*(s32 *)((u32)group->modelHandles + handleByteOffset));
                handleByteOffset += 4;
                handleIndex++;
            }
            group->modelHandleCount = 0;
            group->extraCount = 0;
            if ((u32)group + 0x6C != 0) {
                if ((u32)group + 0x6C != 0) {
                    group->extraList = 0;
                    group->extraCount = 0;
                    group->extraCapacity = 0;
                }
            }
            if ((u32)group + 0x28 != 0) {
                if ((u32)group + 0x28 != 0) {
                    group->modelHandles = 0;
                    group->modelHandleCount = 0;
                    group->modelHandleCapacity = 0;
                }
            }
            fn_80128668(group);
        }
        byteOffset += 4;
        groupIndex++;
    }
    *(s32 *)((u8 *)gModelGroupRegistry + 4) = 0;
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_802A86A4(void)
{
  f32 v_arr[3];
  f32 p_arr[3];
  struct 
  {
    f32 a[4];
  } sp;
  u8 *entry;
  s32 j;
  f32 *v;
  s32 offset;
  s32 suboffset;
  s32 i;
  f64 a1;
  f64 z;
  f64 y;
  f64 x;
  f32 speed;
  f32 z0;
  f32 half;
  f32 __repair_entry_scale;
  f32 scale;
  f32 one;
  f32 zero;
  one = lbl_8056494C;
  zero = lbl_80564928;
  half = lbl_80564950;
  i = 0; offset = 0;
  while (i < gModelGroupRegistry[1])
  {
    __repair_entry_scale = scale;
    entry = *((u8 **) (((u32) gModelGroupRegistry[0]) + offset));
    memset(&sp, 0, 0);
    x = *((f32 *) (entry + 0x60));
    y = *((f32 *) (entry + 0x64));
    z = *((f32 *) (entry + 0x68));
    a1 = *((f32 *) (entry + 0x58));
    p_arr[0] = x;
    sp.a[1] = a1;
    sp.a[0] = *((f32 *) (entry + 0x44));
    p_arr[1] = y;
    sp.a[3] = *((f32 *) (entry + 0x4c));
    p_arr[2] = z;
    sp.a[2] = *((f32 *) (entry + 0x4c));
    memcpy(entry + 0x18, &sp, 0x10);
    ((f32 *) entry)[0] = p_arr[0];
    ((f32 *) entry)[1] = p_arr[1];
    ((f32 *) entry)[2] = p_arr[2];
    z0 = randFloatBetween(lbl_80564944, lbl_80564948);
    ((f32 *) entry)[3] = randFloatBetween(lbl_80564944, lbl_80564948);
    ((f32 *) entry)[4] = zero;
    ((f32 *) entry)[5] = z0;
    if (((f32) __fabs(PSVECDotProduct(entry + 0xc, entry + 0xc))) <= s_floatEpsilon)
    {
      ((f32 *) entry)[3] = one;
    }
    PSVECNormalize(entry + 0xc, entry + 0xc);
    speed = ((f32 *) entry)[8];
    ((f32 *) entry)[3] *= speed;
    ((f32 *) entry)[4] *= speed;
    ((f32 *) entry)[5] *= speed;
    j = 0; suboffset = 0;
    sp.a[1] = *((f32 *) (entry + 0x5c));
    sp.a[0] = *((f32 *) (entry + 0x48));
    sp.a[3] = *((f32 *) (entry + 0x54));
    sp.a[2] = *((f32 *) (entry + 0x50));
    scale = (*((f32 *) (entry + 0x48))) * half;
    while (j < (*((s32 *) (entry + 0x70))))
    {
      f32 p0;
      f32 p1;
      f32 p2;
      v = (f32 *) ((*((u32 *) (entry + 0x6c))) + suboffset);
      z = randFloatBetween(-__repair_entry_scale, __repair_entry_scale);
      y = randFloatBetween(-__repair_entry_scale, __repair_entry_scale);
      x = randFloatBetween(-__repair_entry_scale, __repair_entry_scale);
      p0 = ((f32 *) entry)[0] + ((f32) x);
      p1 = ((f32 *) entry)[1] + ((f32) y);
      p2 = ((f32) z) + ((f32 *) entry)[2];
      v_arr[0] = x; v_arr[1] = y; v_arr[2] = z;
      p_arr[0] = p0; p_arr[1] = p1; p_arr[2] = p2;
      memcpy(v + 6, &sp, 0x10);
      v[0] = p_arr[0]; v[1] = p_arr[1]; v[2] = p_arr[2];
      z0 = randFloatBetween(lbl_80564944, lbl_80564948);
      v[3] = randFloatBetween(lbl_80564944, lbl_80564948);
      v[5] = z0; v[4] = zero;
      if (((f32) __fabs(PSVECDotProduct(v + 3, v + 3))) <= s_floatEpsilon)
      {
        v[3] = one;
      }
      PSVECNormalize(v + 3, v + 3);
      speed = v[8];
      v[3] *= speed; v[4] *= speed; v[5] *= speed;
      suboffset += 0x28;
      j++;
    }

    offset += 4;
    i++;
  }

}
#pragma pop

/* Updates the global frame delta from the current time and runs per-object and child updates for all entries in gModelGroupRegistry. */
/* Updates the frame delta from the game clock, then moves each model-group object toward its target and each child toward its parent. */ void updateModelGroupMovement(void) {
    u8 *model;
    s32 childIndex;
    s32 byteOffset;
    s32 modelIndex;
    f32 currentTime;

    currentTime = sCurrentGameTime;
    sFrameDelta = currentTime - sLastGameTime;
    if (currentTime < sLastGameTime) {
        sFrameDelta = sDefaultFrameDelta;
    }
    sLastGameTime = currentTime;
    for (modelIndex = 0, byteOffset = 0; modelIndex < ((s32 *)&gModelGroupRegistry)[1]; byteOffset += 4, modelIndex++) {
        model = *(u8 **)((u32)gModelGroupRegistry[0] + byteOffset);
        moveObjectToward((s32)model, (s32)(model + 0x60));
        for (childIndex = 0; childIndex < getRecordArrayCount((void *)(model + 0x6c)); childIndex++) {
            moveObjectToward(getRecordArrayElement((s32 *)(model + 0x6c), childIndex), (s32)model);
        }
    }
}

/* Return the element count (field at +4) of the array descriptor whose base pointer is at arrayDesc. */
/* Return the element count (field at +4) of the array descriptor whose base pointer is at arrayDesc. */ s32 getRecordArrayCount(void* arrayDesc) {
    return ((s32*)arrayDesc)[1];
}

/* Return the address of element index in the 0x28-byte record array whose base address is held in *basePtr. */
/* Address of element `index` in the 0x28-byte model-group record array based at *basePtr. */ s32 getRecordArrayElement(s32 *basePtr, s32 index) {
    return *basePtr + index * 0x28;
}

extern f64 mslSqrt(f32), cos(f64), sin(f64);
extern f32 lbl_80564958, lbl_80564968, lbl_8056496C;
extern f64 lbl_80564960;
#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma opt_common_subs off
void moveObjectToward(s32 arg0, s32 arg1)
{
  f32 m[9];
  f32 v[2];
  f32 d[2];
  f32 p[2];
  f32 q[2];
  f32 *a = (f32 *) arg0;
  f32 *b = (f32 *) arg1;
  f32 length;
  f32 angle;
  f32 dot;
  f32 scale;
  f32 t;
  f32 c;
  f32 s;
  f32 x;
  f32 y;
  f32 z;
  f32 dt;
  f32 px, py, pz;
  f32 r2;
  v[0] = a[3]; v[1] = a[5];
  scale = lbl_8056494C / ((f32) mslSqrt((v[0] * v[0]) + (v[1] * v[1])));
  v[0] *= scale; v[1] *= scale;
  p[0] = a[0]; p[1] = a[2];
  q[0] = b[0]; q[1] = b[2];
  d[0] = q[0] - p[0]; d[1] = q[1] - p[1];
  length = (d[0] * d[0]) + (d[1] * d[1]);
  if (!(((f32) __fabs(length)) <= s_floatEpsilon))
  {
    scale = lbl_8056494C / ((f32) mslSqrt(length));
    d[0] *= scale; d[1] *= scale;
  }
  dot = (v[1] * d[1]) + (v[0] * d[0]);
  angle = randFloatBetween(lbl_80564928, lbl_8056494C);
  t = a[6] * lbl_80564958;
  if ((length > (t * t)) && (dot > ((f32) cos(lbl_80564960))))
  {
    angle = lbl_80564928;
  }
  r2 = a[6] * a[6];
  t = a[6] / lbl_80564968;
  t = t * t;
  scale = (length - t) / (r2 - t);
  scale = (lbl_8056494C < scale) ? (lbl_8056494C) : (scale);
  scale = (scale > lbl_80564928) ? (scale) : (lbl_80564928);
  {
    f32 turn = a[7];
    f32 s1 = lbl_80564928 + (scale * (angle - lbl_80564928));
    f32 s0 = lbl_8056496C * turn;
    angle = sFrameDelta * (s1 * s0);
  }
  c = (f32) cos(angle); s = (f32) sin(angle);
  {
    f32 ns = -s;
    m[0] = c; m[1] = lbl_80564928; m[2] = ns;
    m[3] = lbl_80564928; m[4] = lbl_8056494C; m[5] = lbl_80564928;
    m[6] = s; m[7] = lbl_80564928; m[8] = c;
  }
  transform_802A8A4C(m, (f32 *) (((u8 *) a) + 0xC), a + 3);
  PSVECNormalize(a + 3, a + 3);
  {
    f32 maxSpd = a[9];
    f32 minSpd = a[8];
    scale = (length - lbl_80564928) / ((a[6] * a[6]) - lbl_80564928);
    scale = (lbl_8056494C < scale) ? (lbl_8056494C) : (scale);
    scale = (scale > lbl_80564928) ? (scale) : (lbl_80564928);
    t = minSpd + (scale * (maxSpd - minSpd));
  }
  x = a[3] * t; y = a[4] * t; z = a[5] * t;
  px = a[0]; py = a[1]; pz = a[2];
  a[3] = x;
  a[4] = y;
  a[5] = z;
  dt = sFrameDelta;
  a[0] = px + x * dt;
  a[1] = py + y * dt;
  a[2] = pz + z * dt;
}
#pragma pop
extern f32 PSVECDotProduct(const void *, const void *);
extern void PSVECNormalize(const void *, void *);
extern void PSVECCrossProduct(const void *, const void *, void *);
extern void MRModel_SetInstanceTransform(s32 arg0, void *arg1);
extern f32 s_floatEpsilon;
extern f32 lbl_80564928;
extern f32 lbl_8056494C;
__declspec(section ".data") extern f32 s_floatEpsilon;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma paired off
#pragma paired_single off
#pragma use_lmw_stmw off
void updateModelGroupInstanceTransforms(void) {
    f32 vecData[6];
    f32 crossIn[3];
    f32 crossOut[3];
    f32 fx;
    f32 fy;
    s32 i;
    s32 *table;
    u32 offset;
    u32 vec;
    void *entry;
    s32 j;

    fy = lbl_80564928;
    fx = lbl_8056494C;
    table = (s32 *)&gModelGroupRegistry;
    i = 0;
    offset = 0;
    while (i < table[1]) {
        entry = *(void **)((u32)gModelGroupRegistry[0] + offset);
        j = 0;
        vec = 0;
        while (j < *(s32 *)((u8 *)entry + 0x70)) {
            f32 *src = (f32 *)(*(u32 *)((u8 *)entry + 0x6C) + vec);
            vecData[3] = src[0];
            vecData[4] = src[1];
            vecData[5] = src[2];
            vecData[0] = src[3];
            vecData[1] = src[4];
            vecData[2] = src[5];
            if ((f32)__fabs((f64)PSVECDotProduct(&vecData[0], &vecData[0])) <= s_floatEpsilon) {
                vecData[0] = fy;
                vecData[1] = fy;
                vecData[2] = fx;
            }
            PSVECNormalize(&vecData[0], &vecData[0]);
            crossIn[0] = fy;
            crossIn[1] = fx;
            crossIn[2] = fy;
            PSVECCrossProduct(crossIn, &vecData[0], crossOut);
            MRModel_SetInstanceTransform(*(s32 *)(*(u32 *)((u8 *)entry + 0x28) + ((j % *(s32 *)((u8 *)entry + 0x2C)) * 4)), crossOut);
            vec += 0x28;
            j++;
        }
        offset += 4;
        i++;
    }
}
#pragma pop
