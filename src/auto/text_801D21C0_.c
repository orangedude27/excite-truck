// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <revolution/MTX/mtxtypes.h> /* Vec */

extern u8 soeventClassTable[];
extern s32 soeventClassCount;
extern s32 compareSoeventClassIds(s32 *, s32 *);
extern void MRModel_ReleaseModel(s32);
extern s32 binarySearchTable(s32 *, u8 *, s32, s32, s32 (*)(s32 *, s32 *));
extern void qsort(void *, s32, s32, void *);
extern void *getQuietValueFile(void);
extern void releaseValueFile(void *);
extern void readSpawnEffects(void *, void *);
extern void readSpawnObject(void *, void *);
extern void addSoeventFromSceneObj(void *);
extern s32 strncmp(char *, char *, s32);
extern s32 sSoeventPrefix;
extern u8 lbl_80338300[];
extern u32 sConfigKeyID;
extern u32 lbl_8055AC18;
extern u32 lbl_8055AC20;
extern f32 kZeroF32;
extern f32 lbl_80562A94;
extern u8 lbl_803382A8[];
__declspec(section ".sdata") extern u8 lbl_8055ABE8[];
__declspec(section ".sdata") extern u8 lbl_8055ABF8[];
__declspec(section ".sdata") extern u8 lbl_8055AC00[];
__declspec(section ".sdata") extern u8 lbl_8055AC08[];
__declspec(section ".sdata") extern u8 lbl_8055AC10[];
__declspec(section ".sdata") extern u8 lbl_8055ABF0[];
extern void readPhobConfig(void *, void *);
extern void loadPhobConfigByName(void *, void *);
extern s32 mrModelCreateFromPath(void *, s32, s32);
extern s32 parseHexString(void *);

typedef struct UnkObj UnkObj;
typedef struct {
    char pad0[8];
    char *(*fn8)(void *);
    void *(*child)(void *, s32);
    char pad2[0x0C];
    s32 (*fn1C)(void *, u32);
    char pad3[8];
    f32 (*fn28)(void *, void *, f32);
    char pad4[0x30];
    void *(*fn5C)(void *, u32);
} Vt801D;
struct UnkObj { const Vt801D *vt; };
typedef struct { void *pad[0x12]; void (*fn48)(void *, f32 *, void *, s32, s32); } Vt801E;

#pragma dont_inline on
/* Finalizes the soevent classes: releases each class's loaded model handle (+0x6C) unless it is MODEL_INVALID (-1). */ void releaseSoeventClassModels(void) {
    /* Finalize each soevent class: release its loaded resource handle if one was acquired. */
    u8 *entry = soeventClassTable;
    s32 index = 0;
    s32 resourceHandle;
    while (index < soeventClassCount) {
        resourceHandle = *(s32 *)(entry + 0x6C);
        if (resourceHandle != -1) {
            MRModel_ReleaseModel(resourceHandle);
        }
        entry += 0x4C4;
        index += 1;
    }
}
#pragma dont_inline off

/* qsort/bsearch comparator: order soevent class entries by their id field. */
/* Comparator for sortSoeventClassTable/searchSoeventClassById: orders soevent class entries by id. */ s32 compareSoeventClassIds(s32 *lhsId, s32 *rhsId) {
    return *lhsId - *rhsId;
}

#pragma scheduling invalid_target
/* Sort the soevent class table by id so id lookups can binary-search it. */ void sortSoeventClassTable(void) {
    /* Sort the soevent class table by id so id lookups can binary-search it. */
#define sSoeventClassTable soeventClassTable
#define sSoeventClassCount soeventClassCount
#define SoeventClassCompare compareSoeventClassIds
    qsort(sSoeventClassTable, sSoeventClassCount, 0x4C4, SoeventClassCompare);
#undef sSoeventClassTable
#undef sSoeventClassCount
#undef SoeventClassCompare
}
#pragma dont_inline on
s32 searchSoeventClassById(s32 classId) {
    /* Look up a soevent class entry by id in the sorted class table; returns 0 if the id is non-positive or not found. */
    s32 key;
    key = classId;
    if (classId <= 0) {
        return 0;
    }
    return binarySearchTable(&key, soeventClassTable, soeventClassCount, 0x4C4, compareSoeventClassIds);
}
#pragma dont_inline off

extern u8 gSoeventRecords[];
extern f32 sCurrentGameTime;
extern void appendEventRecord(s32, f32 *, s32);
#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma use_lmw_stmw off
void fn_801D2C70(void *arg0, s32 arg1, void *arg2, s32 arg3)
{
  struct Temp
  {
    f32 position[3];
    f32 velocity[3];
    s16 type;
    s16 pad;
    s32 id;
  } temp;
  register u8 *entry = (u8 *) arg0;
  register f32 * __restrict vec = (f32 *) arg1;
  register s32 i = 0;
  register u8 *object = (u8 *) arg2;
  register s32 id = arg3;
  register s32 active;
  register s32 index;
  register f32 z;
  register f32 y;
  register f32 x;
  f32 p2;
  f32 p1;
  f32 p0;
  p0 = vec[0];
  p1 = vec[1];
  p2 = vec[2];
  temp.position[0] = p0;
  temp.position[1] = p1;
  temp.position[2] = p2;
  temp.velocity[0] = *((f32 *) (object + 0x118));
  temp.velocity[1] = *((f32 *) (object + 0x11C));
  temp.velocity[2] = *((f32 *) (object + 0x120));
  temp.type = *((s16 *) (object + 0x6C));
  active = 1;
  for (; i < (*((s32 *) (((u8 *) arg0) + 0x28))); entry += 8, i++)
  {
    s32 itemId = *((s32 *) (entry + 8));
    if (itemId < 0)
    {
      itemId = id;
    }
    temp.id = itemId;
    appendEventRecord(10, (f32 *) (&temp), 0x20);
    {
      s32 isType = 0;
      u32 type = *((u32 *) (object + 0x10));
      if (type == 0x43415220)
      {
        goto valid_type;
      }
      if (type == 0x50434152)
      {
        goto valid_type;
      }
      if (type == 0x41434152)
      {
        goto valid_type;
      }
      if (type == 0x4E434152)
      {
        goto valid_type;
      }
      goto done_type;
      valid_type:
      isType = 1;

      done_type:
      if (isType != 0)
      {
        u8 *record;
        f32 f8val;
        f32 curTime = sCurrentGameTime;
        f8val = (*((f32 *) (entry + 0xC))) + curTime;
        index = (*((s32 *) (object + 0x1EC))) * 0x18;
        record = (u8 *) (gSoeventRecords + index);
        *(record++) = (u8) active;
        *((s32 *) (record + 3)) = temp.id;
        *((f32 *) ((gSoeventRecords + index) + 8)) = f8val;
        {
          f32 vz;
          f32 vy;
          f32 vx;
          vx = vec[0];
          vy = vec[1];
          vz = vec[2];
          x = vx - (*((f32 *) (object + 0x60)));
          *((f32 *) (record + 0xB)) = x;
          y = vy - (*((f32 *) (object + 0x64)));
          *((f32 *) (record + 0xF)) = y;
          z = vz - (*((f32 *) (object + 0x68)));
          *((f32 *) (record + 0x13)) = z;
        }
        {
          f32 m40 = *((f32 *) (object + 0x40));
          f32 m3c = *((f32 *) (object + 0x3C));
          f32 m48 = *((f32 *) (object + 0x48));
          f32 m44 = *((f32 *) (object + 0x44));
          f32 m4c = *((f32 *) (object + 0x4C));
          f32 m50 = *((f32 *) (object + 0x50));
          f32 m54 = *((f32 *) (object + 0x54));
          f32 m58 = *((f32 *) (object + 0x58));
          f32 m5c = *((f32 *) (object + 0x5C));
          *((f32 *) (record + 0xB)) = (z * m44) + ((x * m3c) + (y * m40));
          *((f32 *) (record + 0xF)) = (z * m50) + ((x * m48) + (y * m4c));
          *((f32 *) (record + 0x13)) = (z * m5c) + ((x * m54) + (y * m58));
        }
      }
    }
  }
}
#pragma pop
extern f32 lbl_80562A98;
extern f32 lbl_80562A9C;
extern f32 s_floatEpsilon[];
extern f32 randFloatInRange(s32, f32, f32);
extern void *spawnPhobObject(s32, s32, f32 *, f32 *, void *, void *);
extern f32 PSVECDotProduct(f32 *, f32 *);
extern void PSVECNormalize(f32 *, f32 *);
extern f32 fabs(f32);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern float __fabsf(float);
#pragma push
#pragma cplusplus on
extern "C" void fn_801D2E38(void *a0, void *a1, s32 a2, void *a3, f32 scale) {
    struct PhobObj {
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
        virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
        virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
        virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
        virtual void fn48(f32 *, void *, s32, s32);
    };
    struct Mtx33 { Vec r0, r1, r2; };
    struct Tail { Mtx33 m; f32 v[3]; } tail;
    u8 *arg0 = (u8 *)a0;
    f32 *arg1 = (f32 *)a1;
    Vec *arg2 = (Vec *)a2;
    f32 *arg3 = (f32 *)a3;
    f32 sp2C[3];
    f32 sp20[3];
    f32 sp14[3];
    Vec sp8;
    f32 inv, a, b, c, d;
    f32 c9C, c98;
    u8 *e;
    void *r7;
    s32 r24;
    u8 *obj;
    f32 g1, g2, g3;
    s32 i;
    #define sp38 tail.m
    #define sp5C tail.v
    c98 = lbl_80562A98;
    sp38.r0 = *(Vec *)(arg1 + 1);
    sp2C[0] = arg3[0]; sp2C[1] = arg3[1]; sp2C[2] = arg3[2];
    inv = scale / c98;
    sp2C[0] *= inv; sp2C[1] *= inv; sp2C[2] *= inv;
    sp38.r1 = *(Vec *)(arg1 + 4);
    sp38.r2 = *(Vec *)(arg1 + 7);
    i = 0;
    if (*(s32 *)(arg0 + 0x490) > 0) {
        c9C = lbl_80562A9C;
        e = arg0 + 0x40;
        for (; i < *(s32 *)(arg0 + 0x490); e += 0x5C, i++) {
            sp20[0] = *(f32 *)(e + 0x38) * c9C;
            sp20[1] = *(f32 *)(e + 0x3C) * c9C;
            sp20[2] = *(f32 *)(e + 0x40) * c9C;
            if (sp5C == (f32 *)(e + 0x38)) {
                f32 x, y, z;
                f32 m00, m10, m20, m01, m11, m21, m02, m12, m22;
                m10 = arg1[4]; m11 = arg1[5]; m12 = arg1[6]; m00 = arg1[1]; m01 = arg1[2]; m02 = arg1[3]; m20 = arg1[7]; m21 = arg1[8]; m22 = arg1[9];
                x = *(f32 *)(e + 0x38); y = *(f32 *)(e + 0x3C); z = *(f32 *)(e + 0x40);
                sp5C[0] = z * m20 + (x * m00 + y * m10);
                sp5C[1] = z * m21 + (x * m01 + y * m11);
                sp5C[2] = z * m22 + (x * m02 + y * m12);
            } else {
                f32 m00, m10, m20, m01, m11, m21, m02, m12, m22;
                m10 = arg1[4]; m00 = arg1[1]; m20 = arg1[7];
                sp5C[0] = *(f32 *)(e + 0x40) * m20 + (*(f32 *)(e + 0x38) * m00 + *(f32 *)(e + 0x3C) * m10);
                m11 = arg1[5]; m01 = arg1[2]; m21 = arg1[8];
                sp5C[1] = *(f32 *)(e + 0x40) * m21 + (*(f32 *)(e + 0x38) * m01 + *(f32 *)(e + 0x3C) * m11);
                m12 = arg1[6]; m02 = arg1[3]; m22 = arg1[9];
                sp5C[2] = *(f32 *)(e + 0x40) * m22 + (*(f32 *)(e + 0x38) * m02 + *(f32 *)(e + 0x3C) * m12);
            }
            sp5C[0] += arg1[10];
            sp5C[1] += arg1[11];
            sp5C[2] += arg1[12];
            if (*e != 0) { r7 = e + 4; } else { r7 = arg0 + 8; }
            if (*e != 0) { r24 = *(s32 *)(e + 0x20); } else { r24 = *(s32 *)(arg0 + 0x24); }
            obj = (u8 *)spawnPhobObject(*(s32 *)(arg0 + 0x3C), *(s32 *)(e + 0x58), (f32 *)&sp38, sp20, r7, arg1);
            d = *(f32 *)(e + 0x50);
            {
                s32 t0 = ((s32 *)arg2)[0];
                s32 t1 = ((s32 *)arg2)[1];
                s32 t2 = ((s32 *)arg2)[2];
                sp14[0] = sp2C[0] * d; sp14[1] = sp2C[1] * d; sp14[2] = sp2C[2] * d;
                ((s32 *)&sp8)[0] = t0;
                ((s32 *)&sp8)[1] = t1;
                ((s32 *)&sp8)[2] = t2;
            }
            ((PhobObj *)obj)->fn48(sp14, &sp8, r24, 0);
            d = *(f32 *)(obj + 0xD4) / c98;
            sp14[0] = *(f32 *)(e + 0x44) * d;
            sp14[1] = *(f32 *)(e + 0x48) * d;
            sp14[2] = *(f32 *)(e + 0x4C) * d;
            ((PhobObj *)obj)->fn48(sp14, sp5C, r24, 0);
            g3 = randFloatInRange(4, kZeroF32, lbl_80562A94);
            g2 = randFloatInRange(4, kZeroF32, lbl_80562A94);
            g1 = randFloatInRange(4, kZeroF32, lbl_80562A94);
            sp14[0] = g1; sp14[1] = g2; sp14[2] = g3;
            if (!((f32)__fabs(PSVECDotProduct(sp14, sp14)) <= s_floatEpsilon[0])) {
                PSVECNormalize(sp14, sp14);
                d = randFloatInRange(4, kZeroF32, *(f32 *)(e + 0x54));
                sp14[0] *= d; sp14[1] *= d; sp14[2] *= d;
                ((PhobObj *)obj)->fn48(sp14, sp5C, r24, 0);
            }
        }
    }
    #undef sp38
    #undef sp5C
}
#pragma cplusplus off
#pragma pop
extern void readSoeventValueFile(void *);
extern void sortSoeventClassTable(void);
/* The three static buffers initialized here live back to back in one block. */
typedef struct { u8 first[0x14]; u8 second[0x10]; u8 third[4]; } Blk801D21C0;
#pragma push
#pragma dont_inline on
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/* Reset the soevent class count and load the scene-object value files (race, track, track-wobble), then sort the class table for id lookups. */ void loadSoeventValueFiles(void) {
    soeventClassCount = 0;
    readSoeventValueFile("race.res/sobj.val");
    readSoeventValueFile("trk_sobj.val");
    readSoeventValueFile("trackwob.val");
    sortSoeventClassTable();
}
#pragma pop
/* Finalize the soevent system. */
/* Finalize the soevent system at global shutdown by tail-calling releaseSoeventClassModels. */ void finalizeSoeventSystem(void) {
    releaseSoeventClassModels();
}

/* Scene object tags (object+0x10) of the vehicles that carry soevents. */
#define FOURCC_CAR  0x43415220 /* 'CAR ' */
#define FOURCC_PCAR 0x50434152 /* 'PCAR' player truck */
#define FOURCC_ACAR 0x41434152 /* 'ACAR' AI truck */
#define FOURCC_NCAR 0x4E434152 /* 'NCAR' */

/* A scene object as the soevent code sees it. */
typedef struct VehicleObject {
    /* 0x00 */ void *vt;
    /* 0x04 */ u8 pad04[0x0C];
    /* 0x10 */ u32 fourcc;      /* FOURCC_* above */
    /* 0x14 */ u8 pad14[0x28];
    /* 0x3C */ f32 rotation[9]; /* object space -> world */
    /* 0x60 */ Vec position;
    /* 0x6C */ s16 type;
    /* 0x6E */ u8 pad6E[0x66];
    /* 0xD4 */ f32 scale;       /* size of the body, scales what the event emits */
    /* 0xD8 */ u8 padD8[0x40];
    /* 0x118 */ Vec velocity;
    /* 0x124 */ u8 pad124[0xC8];
    /* 0x1EC */ s32 recordIndex; /* its slot in the per-object table gSoeventRecords */
} VehicleObject;

/* One armed soevent spawn: slot N of the 8-record table gSoeventRecords, which
 * runs beside the car table gCarTable (the vehicle it follows).  fn_801D2C70
 * arms a record when a class' spawn group fires; reportSoeventSpawns reports it every
 * frame until the game clock passes its due time. */
typedef struct SoeventRecord {
    /* 0x00 */ u8 active;    /* record in use */
    /* 0x01 */ u8 pad01[3];
    /* 0x04 */ s32 classId;  /* SoeventClass this spawn is for */
    /* 0x08 */ f32 dueTime;  /* game time the record stops reporting at */
    /* 0x0C */ Vec position; /* spawn point, relative to the vehicle */
} SoeventRecord; /* size 0x18 */

/* Payload of event 10 (appendEventRecord): a soevent spawn in world space. */
typedef struct SoeventSpawnInfo {
    /* 0x00 */ Vec position; /* where to spawn */
    /* 0x0C */ Vec velocity; /* the vehicle's velocity */
    /* 0x18 */ s16 type;     /* vehicle type field (object+0x6C) */
    /* 0x1A */ s16 pad1A;
    /* 0x1C */ s32 classId;  /* SoeventClass being spawned */
} SoeventSpawnInfo; /* size 0x20, which is what the event carries */

extern s32 getDeitySlotCount(void);
extern void *gCarTable[];
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
/* Report each armed soevent spawn once per frame until its due time passes,
 * transforming its vehicle-relative point into world space for event 10. */
void reportSoeventSpawns(void) {
#define sSoeventRecords gSoeventRecords /* the 8 spawn records, one per car slot */
#define sCarTable gCarTable /* this race's vehicles; getDeitySlotCount() of them */
#define sGameTime sCurrentGameTime /* current game time, in seconds */
    SoeventSpawnInfo event;
    f32 now;
    s32 carCount;
    SoeventRecord *record;
    void **carSlot;
    s32 i;
    s32 zero;
    /* Once the clock passes a record's due time it is done; until then the
     * spawn is reported again every frame, tracking the vehicle it follows. */
    carCount = getDeitySlotCount();
    now = sGameTime;
    record = (SoeventRecord *)sSoeventRecords;
    carSlot = sCarTable;
    i = 0;
    zero = 0;
    for (; i < carCount; record++, carSlot++, i++) {
        if (record->active != 0) {
            if (now > record->dueTime) {
                record->active = (u8)zero;
            } else {
                VehicleObject *vehicle = (VehicleObject *)*carSlot;
                if (&event.position == &record->position) {
                    /* In place: every product of a row has to be formed from
                     * the saved vector before that row is written back. */
                    const f32 *rotation = vehicle->rotation;
                    f32 x, y, z;
                    f32 m00, m10, m20, m01, m11, m21, m02, m12, m22;
                    m10 = rotation[3]; m11 = rotation[4]; m12 = rotation[5];
                    m00 = rotation[0]; m01 = rotation[1]; m02 = rotation[2];
                    m20 = rotation[6]; m21 = rotation[7]; m22 = rotation[8];
                    x = record->position.x; y = record->position.y; z = record->position.z;
                    event.position.x = z * m20 + (x * m00 + y * m10);
                    event.position.y = z * m21 + (x * m01 + y * m11);
                    event.position.z = z * m22 + (x * m02 + y * m12);
                } else {
                    /* Vehicle space -> world: v * rotation, row by row.  The
                     * volatile reads are what keeps the loads in this order. */
                    const volatile f32 *rotation = (const volatile f32 *)vehicle->rotation;
                    f32 m10, x, m00, y, m20, z, m11, m01, m21, m12, m02, m22;
                    m10 = rotation[3];
                    y = *(volatile f32 *)&record->position.y;
                    m00 = rotation[0];
                    x = *(volatile f32 *)&record->position.x;
                    m20 = rotation[6];
                    z = *(volatile f32 *)&record->position.z;
                    event.position.x = x * m00 + y * m10 + z * m20;
                    m11 = rotation[4];
                    m01 = rotation[1];
                    m21 = rotation[7];
                    event.position.y = x * m01 + y * m11 + z * m21;
                    m12 = rotation[5];
                    m02 = rotation[2];
                    m22 = rotation[8];
                    event.position.z = x * m02 + y * m12 + z * m22;
                }
                event.position.x += vehicle->position.x;
                event.position.y += vehicle->position.y;
                event.position.z += vehicle->position.z;
                event.velocity.x = vehicle->velocity.x;
                event.velocity.y = vehicle->velocity.y;
                event.velocity.z = vehicle->velocity.z;
                event.type = vehicle->type;
                event.classId = record->classId;
                appendEventRecord(10, (f32 *)&event, 0x20); /* EFX: spawn this soevent */
            }
        }
    }
#undef sSoeventRecords
#undef sCarTable
#undef sGameTime
}
#pragma pop
extern f32 PSVECMag(void*);
extern void setSoeventInstanceActive(void*, int);
extern void fn_801D2C70(void*, s32, void*, s32);
extern void fn_801D2E38(void*, void*, s32, void*, f32);
extern void Abend_Panic(const char*, ...);
extern const char lbl_803382DC[];

/* A live soevent instance; initSoeventNode builds one from a class id and a matrix. */
typedef struct SoeventInstance {
    /* 0x00 */ void *vt;
    /* 0x04 */ f32 matrix[12];  /* instance space -> world */
    /* 0x34 */ s32 classId;     /* SoeventClass to run, -1 when unbound */
    /* 0x38 */ s32 instanceId;  /* reported when the state below changes */
    /* 0x3C */ void *owner;
    /* 0x40 */ u8 active;       /* setSoeventInstanceActive clears it and posts the change */
    /* 0x41 */ u8 pad41[7];
    /* 0x48 */ s32 extra;       /* second handler, run by notifySoeventListeners */
} SoeventInstance;

/* One spawn slot of a class' first group (fn_801D2C70 takes a free one). */
typedef struct SoeventSpawn {
    /* 0x00 */ s32 itemId;      /* item class index, -1 while free */
    /* 0x04 */ f32 bonus;       /* added to the time the spawn is due */
} SoeventSpawn;

/* One record of the soevent class table soeventClassTable (soeventClassCount of them,
 * sorted by id; addSoeventFromSceneObj fills one from a 'soevent' scene object). */
typedef struct SoeventClass {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 spawnActive;    /* first group armed */
    /* 0x08 */ f32 spawnMinSpeed; /* vehicle speed it needs */
    /* 0x0C */ SoeventSpawn spawns[4];
    /* 0x2C */ s32 spawnCount;
    /* 0x30 */ u8 emitActive;     /* particle group armed */
    /* 0x34 */ f32 emitMinSpeed;
    /* 0x38 */ u8 pad38[0x34];
    /* 0x6C */ s32 resHandle;     /* archive holding the emitted models */
    /* 0x70 */ u8 emitters[0x450]; /* 0x5C-byte emitters, fn_801D2E38 runs them */
    /* 0x4C0 */ s32 emitCount;
} SoeventClass; /* size 0x4C4 */

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Run one vehicle's soevent instance against its class record: once the truck's
 * speed passes a group's threshold, take a free spawn slot for it (fn_801D2C70)
 * or run the class' particle emitters around the vehicle and switch the instance
 * off (setSoeventInstanceActive). A class id with no record is fatal. */
/* Run one vehicle's soevent instance against its class record: once the truck's speed passes a group's threshold, take a free spawn slot for it (fn_801D2C70) or run the class' particle emitters around the vehicle and switch the instance off (setSoeventInstanceActive). A class id with no record is fatal. */ void runVehicleSoeventInstance(SoeventInstance *instance, Vec *position, VehicleObject *object) {
    u32 fourcc = object->fourcc;
    s32 isVehicle = 0; /* reused below as the class id of the error message */
    SoeventClass *classEntry;

    if (fourcc == FOURCC_CAR || fourcc == FOURCC_PCAR ||
        fourcc == FOURCC_ACAR || fourcc == FOURCC_NCAR) {
        isVehicle = 1;
    }
    if (isVehicle != 0) {
        classEntry = (SoeventClass *)searchSoeventClassById(instance->classId);
        if (classEntry != 0) {
            register f32 speed = PSVECMag(&object->velocity);
            if (classEntry->spawnActive != 0 &&
                speed > classEntry->spawnMinSpeed) {
                fn_801D2C70(&classEntry->spawnActive, (s32)position, object,
                            instance->classId);
            }
            if (classEntry->emitActive != 0) {
                if (speed > classEntry->emitMinSpeed) {
                    fn_801D2E38(&classEntry->emitActive, instance, (s32)position,
                                &object->velocity, object->scale);
                    setSoeventInstanceActive(instance, 0);
                }
            }
        } else {
            isVehicle = instance->classId;
            if (isVehicle > 0) {
                Abend_Panic(lbl_803382DC, isVehicle); /* soevent: no such event class */
            }
        }
    }
}
#pragma pop

#pragma cplusplus on
#pragma scheduling invalid_target
/* Read the scene object's "min_speed" config: set out->present and out->minSpeed (default 0.0f) when configured, and return the present flag. */ extern "C" u8 readSpawnMinSpeed(void *out, void *sceneObj) {
    struct Dummy {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual f32 fn28(void *, f32);
    };
    if (sceneObj != NULL) {
        *(u8 *)out = 1;
        *(f32 *)((u8 *)out + 4) = ((Dummy *)sceneObj)->fn28(lbl_80338300, 0.0f);
    } else {
        *(u8 *)out = 0;
    }
    return *(u8 *)out;
}
#pragma scheduling on
#pragma cplusplus reset
extern void boundedSprintf(char*, int, const char*, ...);
extern const char sEffectNameFormat[];
extern u32 sConfigKeyDur;
#pragma dont_inline on
#pragma cplusplus on
void readSpawnEffects(void *listArg, void *sceneObjArg) {
    /* Read up to four "effect%d" children of the scene object into the event
       entry's effect list, recording each child's "id" and "dur" (default
       0.0f).  readSpawnMinSpeed -- called here with the same two arguments
       already in r3/r4 -- fills the entry's enabled/minSpeed words and gates
       the whole list; the first entry is always id -1. */
    struct SoeventChild {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual s32 getConfigInt(u32);   /* slot 0x1C: the "id" key */
        virtual void f6();
        virtual void f7();
        virtual f32 getFloat(void *, f32);  /* slot 0x28: the "dur" key */
        virtual void f9();
        virtual void f10();
        virtual void f11();
        virtual void f12();
        virtual void f13();
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void *findChild(u32);   /* slot 0x5C */
    };
    struct EffectList {
        u8 enabled;
        f32 minSpeed;
        struct { s32 id; f32 delay; } effects[4];
        s32 count;
    };
    char childName[0x20];
    struct SoeventChild *child;
    s32 effectId;
    f32 delay;
    struct EffectList *list = (struct EffectList *)listArg;
    if (((s32 (*)(void))readSpawnMinSpeed)() != 0) {
        list->count = 0;
        list->effects[list->count].id = -1;
        list->count++;
        while (list->count < 4) {
            boundedSprintf(childName, 0x20, sEffectNameFormat, list->count);
            child = (struct SoeventChild *)((struct SoeventChild *)sceneObjArg)->findChild((u32)childName);
            if (child == 0) {
                break;
            }
            effectId = child->getConfigInt((u32)&sConfigKeyID);
            delay = kZeroF32;
            list->effects[list->count].id = effectId;
            delay = child->getFloat((void *)&sConfigKeyDur, delay);
            list->effects[list->count].delay = delay;
            list->count++;
        }
    }
}

#pragma cplusplus on
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
/* Fill in the spawn configuration of one event entry (addSoeventFromSceneObj passes the entry's
 * "spawn" sub-object) from the scene object that carries it: the entry's physics block,
 * effect id and model handle, then up to 12 "chunkN" child nodes, each with its
 * offset/throw vectors, spawn mask, optional per-chunk physics block and scale factors. */
extern "C" void readSpawnObject(void *spawnCfgArg, void *sceneObjArg) {
#define sChunkCount 0x490 /* entry: number of chunks configured */
#define sEffectId 0x2C /* entry: "effect_id" of the scene object */
#define sEffectHandle 0x3C /* entry: loaded effect resource */
#define sChunkStride 0x5C /* entry: bytes per configured chunk */
#define sHasPhob 0x40 /* chunk: 1 when it owns a physics block */
#define sPhobConfig 0x44 /* chunk: its physics block, as readPhobConfig fills it */
#define sOffsetVec 0x78 /* chunk: "offset" vector */
#define sThrowVec 0x84 /* chunk: "throw" velocity vector */
#define sFScale 0x90 /* chunk: "f_scale" */
#define sRandFScale 0x94 /* chunk: "rand_f_scale" */
#define sMask 0x98 /* chunk: "mask", a hex string */
    /* The config-node API of a scene object, by vtable slot. */
    class SceneObject {
    public:
        virtual void v0();
        virtual s32 hasConfig(const char *);
        virtual void v2();
        virtual void *getConfig(const char *);
        virtual void v4();
        virtual void v5();
        virtual s32 getConfigInt(const char *, s32);
        virtual void v7();
        virtual f32 getConfigFloat(const char *, f32);
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual Vec getConfigVec(const char *, const Vec &);
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void *findChild(const char *);
    };
    char chunkName[32];
    Vec offsetValue;
    Vec offsetDefault;
    Vec offsetInit;
    Vec throwValue;
    Vec throwDefault;
    Vec throwInit;
    unsigned char *nameBase = lbl_803382A8; /* "phob_config", "effect_id", "rand_f_scale" live here */
    Vec *offsetDefaultPtr;
    Vec *throwDefaultPtr;
    float zero;
    unsigned char *self = (unsigned char *)spawnCfgArg;
    SceneObject *child;
    unsigned char *chunk;
    if (((s32 (*)(void *, void *))readSpawnMinSpeed)(spawnCfgArg, sceneObjArg)) {
        SceneObject *obj = (SceneObject *)sceneObjArg;
        /* The entry takes the scene's physics block, or a copy of the whole scene config. */
        if (obj->hasConfig((const char *)(nameBase + 0x70)))
            loadPhobConfigByName(self + 8, obj->getConfig((const char *)(nameBase + 0x70)));
        else
            readPhobConfig(self + 8, sceneObjArg);
        *(int *)(self + sEffectId) = obj->getConfigInt((const char *)(nameBase + 0x7C), -1);
        *(int *)(self + sEffectHandle) = mrModelCreateFromPath(obj->getConfig((const char *)lbl_8055ABE8) /* "model" */, 0, 0);
        *(int *)(self + sChunkCount) = 0;
        zero = 0.0f;
        offsetDefaultPtr = &offsetDefault;
        throwDefaultPtr = &throwDefault;
        while (*(int *)(self + sChunkCount) < 12) {
            boundedSprintf(chunkName, 32, (const char *)lbl_8055ABF0 /* "chunk%d" */, *(int *)(self + sChunkCount) + 1);
            if (!obj->findChild(chunkName))
                break;
            child = (SceneObject *)obj->findChild(chunkName);
            chunk = self + *(int *)(self + sChunkCount) * sChunkStride;
            offsetInit.x = zero;
            offsetInit.y = zero;
            offsetInit.z = zero;
            offsetDefault = offsetInit;
            offsetValue = child->getConfigVec((const char *)lbl_8055ABF8 /* "offset" */, *offsetDefaultPtr);
            *(float *)(chunk + sOffsetVec) = offsetValue.x;
            *(float *)(chunk + sOffsetVec + 4) = offsetValue.y;
            *(float *)(chunk + sOffsetVec + 8) = offsetValue.z;
            throwInit.x = zero;
            throwInit.y = zero;
            throwInit.z = zero;
            throwDefault = throwInit;
            throwValue = child->getConfigVec((const char *)lbl_8055AC00 /* "throw" */, *throwDefaultPtr);
            *(float *)(chunk + sThrowVec) = throwValue.x;
            *(float *)(chunk + sThrowVec + 4) = throwValue.y;
            *(float *)(chunk + sThrowVec + 8) = throwValue.z;
            if (child->hasConfig((const char *)lbl_8055AC08 /* "mask" */))
                *(int *)(chunk + sMask) = parseHexString(child->getConfig((const char *)lbl_8055AC08));
            else
                *(int *)(chunk + sMask) = -1;
            bool hasPhobConfig = child->findChild((const char *)(nameBase + 0x70)) != 0;
            if (hasPhobConfig) {
                readPhobConfig(chunk + sPhobConfig, child->findChild((const char *)(nameBase + 0x70)));
                chunk[sHasPhob] = 1;
            } else
                chunk[sHasPhob] = 0;
            *(float *)(chunk + sFScale) = child->getConfigFloat((const char *)lbl_8055AC10 /* "f_scale" */, 1.0f);
            *(float *)(chunk + sRandFScale) = child->getConfigFloat((const char *)(nameBase + 0x88), 0.0f);
            ++*(int *)(self + sChunkCount);
        }
        /* A scene object without chunk children still gets one default chunk. */
        if (*(int *)(self + sChunkCount) < 1) {
            float z = kZeroF32;
            *(int *)(self + sMask) = -1;
            *(float *)(self + sOffsetVec) = z;
            *(float *)(self + sOffsetVec + 4) = z;
            *(float *)(self + sOffsetVec + 8) = z;
            *(int *)(self + sChunkCount) = 1;
        }
    } else {
        *(int *)(self + sEffectHandle) = -1;
        *(int *)(self + sChunkCount) = 0;
    }
}
#pragma scheduling on
#pragma cplusplus reset
/* Appends one soevent record (stride 0x4C4 in soeventClassTable, next slot soeventClassCount)
 * from a scene object: its "id", plus its "effect" and "spawn" sub-objects. */
extern "C" void addSoeventFromSceneObj(void *sceneObjArg) {
    /* Scene-object config interface, by vtable slot. */
    class SoeventSceneObject {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual s32 getConfigInt(u32);
        virtual void v20();
        virtual void v24();
        virtual void v28();
        virtual void v2C();
        virtual void v30();
        virtual void v34();
        virtual void v38();
        virtual void v3C();
        virtual void v40();
        virtual void v44();
        virtual void v48();
        virtual void v4C();
        virtual void v50();
        virtual void v54();
        virtual void v58();
        virtual void *findChild(u32);
    };
    s32 *eventEntry = (s32 *)(soeventClassTable + soeventClassCount * 0x4C4);
    SoeventSceneObject *sceneObj = (SoeventSceneObject *)sceneObjArg;
    eventEntry[0] = sceneObj->getConfigInt((u32)&sConfigKeyID); /* "id" */
    readSpawnEffects(&eventEntry[1], sceneObj->findChild((u32)&lbl_8055AC18)); /* "effect" */
    readSpawnObject(&eventEntry[12], sceneObj->findChild((u32)&lbl_8055AC20)); /* "spawn" */
    soeventClassCount += 1;
}
#pragma scheduling on
#pragma cplusplus reset

#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void readSoeventValueFile(void *valueFilePath) {
    /* Open the scene-object value file at valueFilePath and, for each top-level
     * child whose name starts with "soevent", initialize its event entry
     * (addSoeventFromSceneObj); release the value file afterwards. */
    struct ValueNode {
        virtual char *getName();
        virtual ValueNode *getChild(s32 index);
    };
    struct ValueNode *list = (struct ValueNode *)
        ((struct ValueNode *(*)(void *))getQuietValueFile)(valueFilePath);
    s32 index;

    if (list == NULL) {
        return;
    }
    index = 0;
    while (list->getChild(index) != NULL) {
        struct ValueNode *child = list->getChild(index);
        if (strncmp(child->getName(), (char *)&sSoeventPrefix, 7) == 0) {
            addSoeventFromSceneObj(child);
        }
        index++;
    }
    releaseValueFile(list);
}
#pragma scheduling on
#pragma cplusplus reset

