#include "types.h"
#include <string.h>

#pragma ppc_psq_save off

/* One 0x20-byte group entry of the pickup manager behind gPickupManager
 * (0x1E15C bytes, allocated by initPickupManager, freed by teardownPickupManager).  The manager keeps a pool of
 * 0x18-byte object records (pool pointer at +0x00, count at +0x04, capacity
 * 0x1388 records at +0x08) and an array of these group entries (array pointer
 * at +0x1D4CC, count at +0x1D4D0, capacity 0x64 entries at +0x1D4D4); each
 * group covers the records [recordStart, recordStart + recordCount) of the
 * pool.  fn_80168104 skips a group while `active` is clear. */
struct GroupEntry {
    s32 id;          /* +0x00: group id, matched by enablePickupGroup / disablePickupGroup */
    u8 active;       /* +0x04: group takes part in the update */
    u8 pad_05[3];
    f32 x;           /* +0x08: group centre, used for the distance test */
    f32 z;           /* +0x0C */
    f32 radius;      /* +0x10 */
    s32 recordStart; /* +0x14: first record of the group in the manager's pool */
    s32 recordCount; /* +0x18: number of records in the group */
    u8 hasRadius;    /* +0x1C: radius above is set (fn_80168104) */
    u8 flag_1D;      /* +0x1D: per-frame flag, cleared by updatePickups */
    u8 pad_1E[2];
};

/* One entry of the static pickup-type table at sPickupTypeInfoTable: the five types
 * 0..4 followed by a terminator whose type is 6.  getPickupTypeInfo looks a type up
 * in it, initPickupManager loads every type's model and measures it, and the
 * placement code counts the pickups it spawns of each type in placedCount. */
struct PickupTypeInfo {
    s32 type;          /* +0x00: pickup type id; 6 ends the table */
    const char *model; /* +0x04: model file name, e.g. "growcoin.mod" */
    u8 settings[8];    /* +0x08: per-type byte settings (+0x0C is 0x5f) */
    s32 modelHandle;   /* +0x10: model instance from mrModelCreateFromPath, -1 when none */
    f32 modelRadius;   /* +0x14: widest model extent, scaled */
    f32 modelHeight;   /* +0x18: model bottom negated; the lift given to a pickup */
    s32 placedCount;   /* +0x1C: pickups of this type placed in the track */
};

#pragma cplusplus on

struct DummyVec2 {
    f32 x;
    f32 y;
};

extern "C" double mslSqrt(f32);

struct PickupVec2 {
    f32 x;
    f32 y;
    PickupVec2() {}
    PickupVec2(f32 x_, f32 y_) : x(x_), y(y_) {}
    PickupVec2 &operator=(const PickupVec2 &o) {
        *(f64 *)this = *(const f64 *)&o;
        return *this;
    }
    PickupVec2 operator-(const PickupVec2 &o) const {
        return PickupVec2(x - o.x, y - o.y);
    }
    f32 LengthSq() const {
        return x * x + y * y;
    }
    f32 Length() const {
        return (f32)mslSqrt(LengthSq());
    }
    static f32 DistSq(const PickupVec2 &a, const PickupVec2 &b) {
        PickupVec2 d(a.x - b.x, a.y - b.y);
        return d.LengthSq();
    }
    static f32 Dist(const PickupVec2 &a, const PickupVec2 &b) {
        PickupVec2 d(a.x - b.x, a.y - b.y);
        return d.Length();
    }
    static PickupVec2 Lerp(const PickupVec2 &a, const PickupVec2 &b, f32 t) {
        return PickupVec2(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y));
    }
};

struct PickupPoly2D {
    s32 count;
    s32 pad4;
    PickupVec2 pts[1];
};

class DummyItem {
public:
    virtual void v0();
    virtual s32 v1(const char *name);
    virtual void v2();
    virtual void v3(const char *name);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual f32 getHit(const char *name);
    virtual f32 v8(const char *name, f32 value);
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual DummyVec2 getLoc(const char *name);
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void *getObject(const char *name, s32 x, s32 y, void *arg);
};

class DummyArg1 {
public:
    virtual const char *getName();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual DummyItem *getItem(s32 index);
};

struct DummyRecordObj {
    u8 pad[0x18];
    f32 f18;
};

struct DummyRecord {
    DummyRecordObj *obj;
    f32 x;
    f32 y;
    f32 z;
    f32 hit;
    u8 flag;
    u8 pad[3];
};

struct DummyEntry {
    s32 id;
    u8 active;
    u8 pad5[3];
    f32 f8;
    f32 fC;
    f32 f10;
    s32 recordStart;
    s32 recordCount;
    u8 byte1C;
    u8 byte1D;
    u8 pad1E[2];
};

struct DummyManager {
    DummyRecord *records;   /* +0x00: pickup records, the 0x18-byte pool inlined at +0x0C */
    s32 recordCount;        /* +0x04: records in use */
    s32 recordCapacity;     /* +0x08: pool size, 0x1388 records */
    u8 pad0C[0x1D4CC - 0xC];
    DummyEntry *entries;    /* +0x1D4CC: the pickup groups */
    s32 entryCount;         /* +0x1D4D0: groups in use */
    s32 entryCapacity;      /* +0x1D4D4: group array size, 0x64 groups */
    u8 pad1D4D8[0x1E158 - 0x1D4D8];
    u8 flag1E158;           /* +0x1E158: keep adding records to the last group */
};

/* One entry of the 16-entry spin-matrix table at gSpinMatrixTable (48 bytes each).
   rebuildSpinMatrixTable fills rot[] with a Y-axis rotation; the consumer (updatePickups)
   picks an entry by (record/12)&0xF and writes translate[] per object. */
struct SpinMatrix {
    f32 rot[9];      /* 3x3 rotation about the Y axis */
    f32 translate[3]; /* object position, filled in by the consumer */
};

extern "C" {
extern char poopGroupNameFormat[8];
extern char hitParamName[4];
extern char locParamName[4];
extern f32 lbl_80561924;
extern f32 lbl_80561938;
extern f32 lbl_80561950;
extern double lbl_80561930;
extern char lbl_80330000[];
extern s32 *readNumberedIntPairs(DummyArg1 *);
extern s32 freeRingAllocBlock(s32 *);
extern void Abend_Log(const char *, ...);
extern int stricmp(const char *, const char *);
extern unsigned long long fn_80139C5C(s32 *);
extern s32 getEdgePlacementTier(s32, s32, s32, s32);
extern s32 getPlacementTier(s32, s32, s32, s32);
extern double mslSqrt(f32);

int sscanf(const char *, const char *, ...);
void probeGroundSurface(void *, f32 *);
void queueGroundInfluenceBool(f32 *, s32, f32, f32);
}

#pragma cplusplus reset

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern s32 sStarName;
extern s32 sCoinName;
extern s32 gPickupManager;
extern s32 gObjectPrevPositions[];
extern s32 fn_80128668(void);
extern char sPickupTypeInfoTable[];
extern char STR_INVALID_PICKUP_TYPE[];
extern void Abend_Panic(const char *, ...);
#pragma optimization_level 2
#pragma scheduling invalid_target
#pragma dont_inline on
/* Look up the pickup type info entry for the given type id and return it.
   Logs an error and returns the first entry if the type is not found. */
/* Look up the pickup type info entry for the given type id and return it; log an error and return the first entry if the type is not found. */ s32 *getPickupTypeInfo(s32 typeId) {
    s32 *entry;
    s32 entryType;
    for (entry = (s32 *)sPickupTypeInfoTable; (entryType = *entry) != 6; entry += 8) {
        if (entryType == typeId)
            return entry;
    }
    Abend_Panic(STR_INVALID_PICKUP_TYPE, typeId);
    return (s32 *)sPickupTypeInfoTable;
}
#pragma scheduling on
#pragma optimization_level reset
#pragma dont_inline reset
extern double cos(float);
extern double sin(float);
extern int gFrameCount;
extern float animLerpFraction;
extern float lbl_80561918, lbl_8056191C, lbl_80561920, lbl_80561924, lbl_80561928;
extern double lbl_80561930;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma optimize_for_size off
/* Rebuilds the 16-entry spin-matrix table at gSpinMatrixTable. Entry i holds a
   Y-axis rotation by 2*pi*(phase + i/16) -- 22.5 degrees apart -- where phase
   advances with the frame timer (gFrameCount + animLerpFraction). The trailing
   translate[] of each entry is left for updatePickups to fill per object. */
/* Rebuilds the 16-entry Y-axis spin-matrix table at gSpinMatrixTable, one 22.5-degree step apart, with the phase advancing with the frame timer. */ void rebuildSpinMatrixTable(void) {
    extern unsigned char gSpinMatrixTable[];
    struct SpinMatrix *mtx;
    float s;
    float c;
    float phase;
    float one;
    float zero;
    float twoPi;
    float step;
    float whole;
    float frac;
    int i;
    mtx = (struct SpinMatrix *)gSpinMatrixTable;
    i = 0;
    frac = animLerpFraction;
    whole = (float)gFrameCount;
    step = lbl_80561920;
    twoPi = lbl_8056191C;
    zero = lbl_80561924;
    one = lbl_80561928;
    phase = lbl_80561918 * (whole + frac);
    do {
        c = (float)cos(twoPi * (phase + ((float)i * step)));
        s = (float)sin(twoPi * (phase + ((float)i * step)));
        mtx->rot[0] = c;
        i += 1;
        mtx->rot[1] = zero;
        mtx->rot[2] = -s;
        mtx->rot[3] = zero;
        mtx->rot[4] = one;
        mtx->rot[5] = zero;
        mtx->rot[6] = s;
        mtx->rot[7] = zero;
        mtx->rot[8] = c;
        mtx += 1;
    } while (i < 0x10);
}
#pragma pop
extern s32 *getRaceStateBlock(void);
extern void *getContestSlotEntry(s32);
extern void *operatorNew(s32, void *, void *, void *);
extern void fn_8002F53C(void *, void *, void *, s32, s32);
extern s32 mrModelCreateFromPath(s32, s32, s32);
extern void MRModel_GetBoundingBoxArray();
extern void *getQuietValueFile(void);
extern void releaseValueFile(void *);
extern void updatePickups(void);
extern void initPickupRecord(s32 *);
extern int *destroyPickupRecord(int *, int);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void initPickupManager(void) {
    class DummyShortItem {
    public:
        virtual s32 v1(const char *name);
        virtual void v0();
        virtual void v2();
        virtual void v3(const char *name);
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual f32 v7(const char *name);
        virtual f32 v8(const char *name, f32 value);
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual DummyVec2 v13(const char *name);
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void *getObject(const char *name);
    };
    class DummyContainerLocal {
    public:
        virtual void v0();
        virtual DummyArg1 *getItem(s32 index);
    };
    class DummyParamLocal {
    public:
        virtual void v0();
        virtual s32 check(s32 value);
        virtual void apply(DummyArg1 *item, void *manager, s32 *coords);
    };
    extern char lbl_80330000[];
    extern char lbl_80330234[], lbl_80330248[], lbl_8033025C[], lbl_80330270[];
    extern f32 lbl_802F9514[3];
    extern s32 gPickupManager;
    extern f32 lbl_80561938;
    struct Local {
        DummyParamLocal *sp8;
        DummyParamLocal *spC;
        DummyParamLocal *sp14;
        DummyParamLocal *sp10;
        s32 sp18[3];
        s32 pad24;
        f32 sp28[6];
        DummyParamLocal **sp40[5];
    } local;
    register u8 *base;
    register void *manager;
    register s32 zero;
    s32 i;
    u8 *entry;
    DummyItem *object;
    DummyArg1 *item;
    DummyContainerLocal *container;
    void *child;
    DummyParamLocal ***slot;
    s32 value;
    s32 result;
    f32 f2;
    f32 f3;
    f32 f0;
    f32 f1;
    f32 scale;

    base = (u8 *)lbl_80330000;
    object = (DummyItem *)*(void **)((u8 *)getContestSlotEntry(*getRaceStateBlock()) + 0x20);
    local.sp10 = (DummyParamLocal *)lbl_8033025C;
    local.sp14 = (DummyParamLocal *)lbl_80330270;
    local.sp40[0] = &local.sp8;
    local.spC = (DummyParamLocal *)lbl_80330248;
    local.sp8 = (DummyParamLocal *)lbl_80330234;
    zero = 0;
    local.sp40[4] = (DummyParamLocal **)zero;
    local.sp40[1] = &local.sp14;
    local.sp40[2] = &local.sp10;
    local.sp40[3] = &local.spC;

    manager = operatorNew(0x1E15C, base + 0x1D8, &local.sp10, &local.sp14);
    if (manager) {
        *(void **)manager = (u8 *)manager + 0xC;
        *(s32 *)((u8 *)manager + 8) = 0x1388;
        *(s32 *)((u8 *)manager + 4) = zero;
        fn_8002F53C((u8 *)manager + 0xC, initPickupRecord, destroyPickupRecord, 0x18, 0x1388);
        scale = lbl_80561938;
        *(u8 **)((u8 *)manager + 0x1D4CC) = (u8 *)manager + 0x1D4D8;
        *(s32 *)((u8 *)manager + 0x1D4D4) = 0x64;
        *(s32 *)((u8 *)manager + 0x1D4D0) = zero;
        entry = base + 0x20;
        i = zero;
        do {
            value = mrModelCreateFromPath(*(s32 *)(entry + 4), zero, zero);
            *(s32 *)(entry + 0x10) = value;
            *(s32 *)(entry + 0x1C) = zero;
            if (value != -1) {
                MRModel_GetBoundingBoxArray((void *)value, local.sp28);
                f2 = local.sp28[5] - local.sp28[4];
                f3 = local.sp28[3] - local.sp28[2];
                if (f3 > f2) {
                    f3 = f3;
                } else {
                    f3 = f2;
                }
                f0 = local.sp28[1] - local.sp28[0];
                if (f0 > f3) {
                    f0 = f0;
                } else {
                    f0 = f3;
                }
                *(f32 *)(entry + 0x14) = scale * f0;
                *(f32 *)(entry + 0x18) = -local.sp28[2];
            }
            i++;
            entry += 0x20;
        } while (5 > i);
        *((u8 *)manager + 0x1E158) = zero;
    }
    gPickupManager = (s32)manager;
    if (object->v1((const char *)base + 0x1E8) != 0) {
        local.sp18[0] = ((s32 *)lbl_802F9514)[0];
        local.sp18[1] = ((s32 *)lbl_802F9514)[1];
        local.sp18[2] = ((s32 *)lbl_802F9514)[2];
        result = (s32)object->getObject((const char *)base + 0x1F4, local.sp18[1], local.sp18[0], lbl_802F9514);
        if (((u32)(-result | result) >> 31) != 0) {
            child = ((DummyShortItem *)object)->getObject((const char *)base + 0x1F4);
            f1 = ((DummyItem *)child)->v8((const char *)base + 0x200, *(f32 *)&local.sp18[0]);
            *(f32 *)&local.sp18[0] = f1;
            f1 = ((DummyItem *)child)->v8((const char *)base + 0x210, *(f32 *)&local.sp18[1]);
            *(f32 *)&local.sp18[1] = f1;
            f1 = ((DummyItem *)child)->v8((const char *)base + 0x220, *(f32 *)&local.sp18[2]);
            *(f32 *)&local.sp18[2] = f1;
        }
        ((void (*)(void *, void *))(*(void ***)object)[5])(object, base + 0x1E8);
        container = (DummyContainerLocal *)getQuietValueFile();
        if (container) {
            i = 0;
            goto item_check;
        item_body:
            for (slot = local.sp40; *slot != 0; slot++) {
                register value = (s32)((DummyArg1 *)item)->getName();
                if (((DummyParamLocal *)*slot)->check(value) != 0) {
                    ((DummyParamLocal *)*slot)->apply(
                        item, (void *)gPickupManager, local.sp18);
                    break;
                }
            }
            i += 1;
        item_check:
            item = container->getItem(i);
            if (item)
                goto item_body;
            releaseValueFile(container);
        }
    }
    updatePickups();
}
#pragma cplusplus reset
#pragma pop

/* CodeWarrior scalar deleting-destructor helper: free `object` via operator delete when `deleteFlag` is positive, then return the pointer. */
s32 deleteScalarIfFlagged(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator (MemFreeRing source 3) when the delete flag is positive, then return it. */ s32 deleteObjectIfDeleting29(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Free the object through the C++ deallocator when deleteFlag is positive, then return it. */ s32 deleteObjectIfDeleting30(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* CodeWarrior scalar deleting-destructor helper: free `object` via operator delete when `deleteFlag` is positive, then return the pointer. */
s32 deleteScalarObject(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Deleting destructor of a pickup object with nothing to release: hands the object to the C++ deallocator (fn_80128668, MemFreeRing source 3) when the delete flag is positive, then returns it. */ s32 deleteObjectIfDeleting32(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* destroyPickupRecord: scalar deleting-destructor style helper — clears the object's
 * first field, optionally deletes it, and returns the object pointer. */
/* Scalar deleting destructor for a 0x18-byte pickup record: clears the record's first field and, when the delete flag is set, frees the record's memory (via the C++ operator delete helper). */ int *destroyPickupRecord(int *record, int deleteFlag) {
    if (record != 0) {
        *record = 0;
        if (deleteFlag > 0)
            fn_80128668();
    }
    return record;
}

/* Array-element constructor (passed to fn_8002F53C): zero a newly constructed record's first field. */
/* Pickup-record element ctor (with destroyPickupRecord in fn_8002F53C): zero the record's first field. */ void initPickupRecord(s32 *record) {
    *record = 0;
}

extern void __array_delete(void *, void *, s32, s32);
extern void MRModel_ReleaseModel(s32);
#pragma cplusplus on
void __array_delete(void *, void *, s32, s32);
void MRModel_ReleaseModel(s32);
extern "C" void teardownPickupManager(void) {
    /* Tear down the pickup manager (gPickupManager, the block initPickupManager made):
     * forget every placed pickup, reset the placed count of the five pickup
     * types (sPickupTypeInfoTable), release their models, destroy the record array the
     * manager holds inline at +0xC and free the manager itself. */
    PickupTypeInfo *typeInfo;
    PickupTypeInfo *typeTable;
    s32 index;
    DummyManager *manager = (DummyManager *)(u32)gPickupManager;
    if (manager != 0) {
        typeTable = (PickupTypeInfo *)sPickupTypeInfoTable;
        typeTable[0].placedCount = 0;
        typeTable[1].placedCount = 0;
        typeTable[2].placedCount = 0;
        typeTable[3].placedCount = 0;
        typeTable[4].placedCount = 0;
        index = manager->recordCount;
        while (index-- > 0) {
            manager->records[index].obj = 0;
        }
        manager->recordCount = 0;
        manager->entryCount = 0;
        manager->flag1E158 = 0;
        typeInfo = (PickupTypeInfo *)sPickupTypeInfoTable;
        index = 0;
        for (; index < 5; index++, typeInfo++) {
            if (typeInfo->modelHandle != -1) {
                MRModel_ReleaseModel(typeInfo->modelHandle);
                typeInfo->modelHandle = -1;
            }
        }
        if (&manager->entries != 0 && &manager->entries != 0) {
            manager->entries = 0;
            manager->entryCount = 0;
            manager->entryCapacity = 0;
        }
        if (manager != 0) {
            __array_delete((u8 *)manager + 0xC, (void *)destroyPickupRecord, 0x18, 0x1388);
            if (manager != 0) {
                manager->records = 0;
                manager->recordCount = 0;
                manager->recordCapacity = 0;
            }
        }
        ((s32 (*)(void *))fn_80128668)(manager);
    }
}
#pragma cplusplus reset
/* Per-frame pickup refresh: lift each placed pickup by its model height, record its hit offset, clear the pickup and group per-frame flags, and reset the spin-matrix translation sentinels to -1. */ void updatePickups(void) {
    /* Per-frame pickup refresh: lift each placed pickup by its model height and
       record hit offset then clear its per-frame flag, clear each group's flag,
       and reset the spin-matrix translation sentinels to -1. */
    register u8 *manager;
    register s32 recordIndex;
    register u8 *pickup;
    register s32 recordOffset;
    register s32 zero;

    manager = (u8 *)(u32)gPickupManager;
    recordIndex = 0;
    recordOffset = 0;
    zero = 0;
    goto record_check;
record_body:
    {
        register u8 *object;
        register f32 y;
        register f32 sum;

        pickup = (u8 *)(u32)*(u32 *)manager + recordOffset;
        probeGroundSurface(0, (f32 *)(pickup + 4));
        object = (u8 *)(u32)*(u32 *)pickup;
        recordIndex += 1;
        y = *(f32 *)(pickup + 8);
        recordOffset += 0x18;
        sum = y + *(f32 *)(object + 0x18);
        *(f32 *)(pickup + 8) = sum + *(volatile f32 *)(pickup + 0x10);
        *(u8 *)(pickup + 0x14) = zero;
    }
record_check:
    if (recordIndex < *(s32 *)(manager + 4))
        goto record_body;

    {
        register s32 groupCount = 0;
        register s32 groupOffset = 0;
        register s32 clearByte = 0;
        goto group_check;
group_body:
        {
            register u8 *group = (u8 *)(u32)*(u32 *)(manager + 0x1D4CC) + groupOffset;
            groupCount += 1;
            *(u8 *)(group + 0x1D) = clearByte;
            groupOffset += 0x20;
        }
group_check:
        if (groupCount < *(s32 *)(manager + 0x1D4D0))
            goto group_body;
    }

    {
        register s32 sentinel = -1;
        register s32 *spinTable = gObjectPrevPositions + 1;
        *--spinTable = sentinel;
        spinTable[4] = sentinel;
        spinTable[8] = sentinel;
        spinTable[12] = sentinel;
        spinTable[16] = sentinel;
        spinTable[20] = sentinel;
        spinTable[24] = sentinel;
        spinTable[28] = sentinel;
    }
}

#pragma processor 750
#pragma use_lmw_stmw off
#pragma push
#pragma opt_common_subs off
#pragma scheduling invalid_target
void fn_80168104(void)
{
  extern void *DrawList_getCurrentMatrix();
  extern double mslSqrt(float);
  extern unsigned int setLightAmbientColor(unsigned int);
  extern unsigned int setDrawListColor(unsigned int);
  extern void DrawList_setAlpha(float);
  extern void DrawList_resetAlpha();
  extern void MRModel_SetInstanceTransform(void *, void *);
  extern unsigned char gSpinMatrixTable[];
  extern float lbl_8056193C;
  extern float lbl_80561940;
  extern double lbl_80561948;
  struct _PermuterAnon1
  {
    float x;
    float y;
  } pos;
  struct _PermuterAnon1 d;
  unsigned char *data = (unsigned char *) DrawList_getCurrentMatrix();
  int i = 0;
  unsigned int offset;
  pos.x = *((float *) (data + 0x24));
  pos.y = *((float *) (data + 0x2C));
  offset = 0;
  for (; i < (*((int *) (((unsigned char *) gPickupManager) + 0x1D4D0))); offset += 0x20, i++)
  {
    unsigned char *entry = (*((unsigned char **) (((unsigned char *) gPickupManager) + 0x1D4CC))) + offset;
    int j;
    unsigned char temp2;
    temp2 = entry[4];
    if (temp2 == 0)
    {
      continue;
    }
    if ((entry[0x1C] == 0) || ((d.y = pos.y - (*((float *) (entry + 0xC))), d.x = pos.x - (*((float *) (entry + 8))), (((float) mslSqrt((d.x * d.x) + (d.y * d.y))) - (*((float *) (entry + 0x10)))) < 600.0f)))
    {
      for (j = 0; j < (*((int *) ((*((unsigned char **) (((unsigned char *) gPickupManager) + 0x1D4CC))) + (offset + 0x18)))); j++)
      {
        unsigned char *record = (*((unsigned char **) gPickupManager)) + (((*((int *) ((*((unsigned char **) (((unsigned char *) gPickupManager) + 0x1D4CC))) + (offset + 0x14)))) + j) * 0x18);
        unsigned char *obj = *((unsigned char **) record);
        if (((obj != 0) && ((*((int *) (obj + 0x10))) != 0)) && (record[0x14] == 0))
        {
          unsigned int token = (obj) ? (*((unsigned int *) (obj + 8))) : ((unsigned int) (-1));
          unsigned int a = (0, setLightAmbientColor(token));
          unsigned int b = setDrawListColor((((((token >> 25) & 0x7F) << 24) | (((token >> 17) & 0x7F) << 16)) | (((token >> 9) & 0x7F) << 8)) | ((token >> 1) & 0x7F));
          DrawList_setAlpha(((float) (token >> 24)) / 255.0f);
          {
            unsigned char *out = gSpinMatrixTable + ((((*((int *) record)) / 12) & 0xF) * 0x30);
            float temp;
            temp = *((float *) (record + 4));
            *((float *) (out + 0x24)) = temp;
            *((float *) (out + 0x28)) = *((float *) (record + 8));
            *((float *) (out + 0x2C)) = *((float *) (record + 0xC));
            MRModel_SetInstanceTransform(*((void **) ((*((unsigned int *) record)) + 0x10)), out);
          }
          setLightAmbientColor(a);
          setDrawListColor(b);
          DrawList_resetAlpha();
        }
      }

    }
  }

}
#pragma pop
void updatePickupGroups(void)
{
  extern s32 gPickupManager;
  extern void rebuildSpinMatrixTable();
  s32 *manager;
  s32 hasCollectible;
  s32 *pool;
  s32 one;
  s32 **groupTable;
  s32 recordIndex;
  s32 groupIndex;
  u8 *group;
  s32 groupOffset;
  s32 recordCount;
  s32 *record;
  /* Rebuild the Y-axis spin-matrix table, then recompute each pickup group's
     +0x1D flag: mark it 1 ("nothing to collect") and clear it again as soon as
     the group holds a live, uncollected 0x18-byte pool record (record[0] != 0
     and record[0x14] == 0), the condition fn_801683F4 uses to skip groups. */
  manager = (s32 *) gPickupManager;
  do { rebuildSpinMatrixTable(); } while (0);
  one = 1;
  groupTable = (s32 **)((u8 *)manager + 0x1D4CC);
  groupIndex = 0;
  groupOffset = 0;
  while (groupIndex < *((s32 *)((u8 *)groupTable + 4)))
  {
    group = (u8 *)*groupTable + groupOffset;
    if (group[0x1D] == 0)
    {
      group[0x1D] = one;
      recordCount = *((s32 *) (group + 0x18));
      for (recordIndex = 0; recordIndex < recordCount; recordIndex++)
      {
        pool = *(s32 **)manager;
        record = (s32 *) ((u8 *)pool + (((*((s32 *) (group + 0x14))) + recordIndex) * 0x18));
        hasCollectible = 0;
        if (((*record) != 0) && ((*(((u8 *) record) + 0x14)) == 0))
        {
          hasCollectible = 1;
        }
        if (hasCollectible != 0)
        {
          group[0x1D] = 0;
          break;
        }
      }
    }
    groupOffset += 0x20;
    groupIndex++;
  }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_801683F4(void *arg0, s32 arg1) {
    extern s32 gObjectPrevPositions[];
    extern s32 gPickupManager;
    extern f32 lbl_80561924;
    extern f32 lbl_80561950;
    extern f64 mslSqrt(f32);
    extern void *getRegisteredObject(s32);
    struct Result {
        s32 counts[5];
        s32 num;
    } result;
    struct Vec3 {
        f32 x, y, z;
    };
    struct Vec2 {
        f32 x, z;
    };
    struct Vec3 delta;
    struct Vec3 local;
    struct Vec2 pos;
    struct Vec2 min;
    struct Vec2 max;
    struct Vec2 d;
    s32 tableIndex;
    u32 offset;
    s32 num;
    s32 i;
    s32 j;
    void *object;
    void *bounds;
    void *resource;
    u8 *entry;
    u8 *record;
    void *recordObject;
    f32 radius;
    f32 dx, dy, dz;
    f32 tx, ty, tz;
    f32 r;
    s32 count;
    s32 canCollect;

    memset(&result, 0, sizeof(result));
    object = getRegisteredObject(arg1);
    tableIndex = arg1 * 4;
    if (gObjectPrevPositions[tableIndex] == gFrameCount - 1) {
        pos.x = *(f32 *)((u8 *)object + 0x60);
        num = 0;
        pos.z = *(f32 *)((u8 *)object + 0x68);
        min.x = lbl_80561924;
        min.z = lbl_80561924;
        max.x = lbl_80561924;
        max.z = lbl_80561924;
        radius = lbl_80561924;
        bounds = *(s32 *)((u8 *)object + 0x24) > 0 ? *(void **)((u8 *)object + 0x14) : 0;
        if (bounds != 0) {
            delta.x = *(f32 *)((u8 *)gObjectPrevPositions + tableIndex * 4 + 4) - *(f32 *)((u8 *)object + 0x60);
            delta.y = *(f32 *)((u8 *)gObjectPrevPositions + tableIndex * 4 + 8) - *(f32 *)((u8 *)object + 0x64);
            delta.z = *(f32 *)((u8 *)gObjectPrevPositions + tableIndex * 4 + 0xC) - *(f32 *)((u8 *)object + 0x68);
            tx = (delta.y * *(f32 *)((u8 *)object + 0x40) + delta.z * *(f32 *)((u8 *)object + 0x44)) + (delta.x * *(f32 *)((u8 *)object + 0x3C));
            ty = delta.x * *(f32 *)((u8 *)object + 0x48) + delta.y * *(f32 *)((u8 *)object + 0x4C) + delta.z * *(f32 *)((u8 *)object + 0x50);
            tz = delta.x * *(f32 *)((u8 *)object + 0x54) + delta.y * *(f32 *)((u8 *)object + 0x58) + delta.z * *(f32 *)((u8 *)object + 0x5C);
            delta.x = tx + delta.z * *(f32 *)((u8 *)object + 0x44);
            delta.y = ty + delta.z * *(f32 *)((u8 *)object + 0x50);
            delta.z = tz + delta.z * *(f32 *)((u8 *)object + 0x5C);
            resource = *(void **)((u8 *)bounds + 0x17C);
            min.x = (delta.x < lbl_80561924 ? delta.x : lbl_80561924) - lbl_80561950 * *(f32 *)((u8 *)resource + 0x24);
            min.z = (delta.z < lbl_80561924 ? delta.z : lbl_80561924) - lbl_80561950 * *(f32 *)((u8 *)resource + 0x2C);
            max.x = (delta.x > lbl_80561924 ? delta.x : lbl_80561924) + lbl_80561950 * *(f32 *)((u8 *)resource + 0x24);
            max.z = (delta.z > lbl_80561924 ? delta.z : lbl_80561924) + lbl_80561950 * *(f32 *)((u8 *)resource + 0x2C);
            radius = (f32)mslSqrt(
                *(f32 *)((u8 *)resource + 0x24) * *(f32 *)((u8 *)resource + 0x24)
              + *(f32 *)((u8 *)resource + 0x2C) * *(f32 *)((u8 *)resource + 0x2C));
        }
        i = 0;
        offset = 0;
        while (i < *(s32 *)((u8 *)gPickupManager + 0x1D4D0)) {
            entry = *(u8 **)((u8 *)gPickupManager + 0x1D4CC) + offset;
            if (entry[0x1D] != 0) {
                num++;
            } else if (entry[4] != 0 &&
                (entry[0x1C] == 0 ||
                 (d.z = pos.z - *(f32 *)(entry + 0xC),
                  d.x = pos.x - *(f32 *)(entry + 8),
                  (f32)mslSqrt(d.x * d.x + d.z * d.z) < radius + *(f32 *)(entry + 0x10)))) {
                count = *(s32 *)(entry + 0x18);
                for (j = 0; j < count; j++) {
                    record = *(u8 **)gPickupManager + (*(s32 *)(*(u8 **)((u8 *)gPickupManager + 0x1D4CC) + offset + 0x14) + j) * 0x18;
                    recordObject = *(void **)record;
                    canCollect = (recordObject != 0 && record[0x14] == 0);
                    if (canCollect) {
                        dx = *(f32 *)(record + 4) - *(f32 *)((u8 *)object + 0x60);
                        dy = *(f32 *)(record + 8) - *(f32 *)((u8 *)object + 0x64);
                        dz = *(f32 *)(record + 0xC) - *(f32 *)((u8 *)object + 0x68);
                        tx = dx * *(f32 *)((u8 *)object + 0x3C) + dy * *(f32 *)((u8 *)object + 0x40);
                        ty = dx * *(f32 *)((u8 *)object + 0x48) + dy * *(f32 *)((u8 *)object + 0x4C);
                        tz = dx * *(f32 *)((u8 *)object + 0x54) + dy * *(f32 *)((u8 *)object + 0x58);
                        local.y = ty + dz * *(f32 *)((u8 *)object + 0x50);
                        local.x = tx + dz * *(f32 *)((u8 *)object + 0x44);
                        local.z = tz + dz * *(f32 *)((u8 *)object + 0x5C);
                        r = recordObject != 0 ? *(f32 *)((u8 *)recordObject + 0x14) : lbl_80561924;
                        if (local.x + r > min.x && local.x - r < max.x &&
                            local.z + r > min.z && local.z - r < max.z) {
                            record[0x14] = 1;
                            result.counts[*(void **)record != 0 ? *(s32 *)(*(void **)record) : 6]++;
                            break;
                        }
                    }
                }
            }
            offset += 0x20;
            i++;
        }
        result.num = num;
    }
    *(f32 *)((u8 *)gObjectPrevPositions + tableIndex * 4 + 4) = *(f32 *)((u8 *)object + 0x60);
    *(f32 *)((u8 *)gObjectPrevPositions + tableIndex * 4 + 8) = *(f32 *)((u8 *)object + 0x64);
    *(f32 *)((u8 *)gObjectPrevPositions + tableIndex * 4 + 0xC) = *(f32 *)((u8 *)object + 0x68);
    gObjectPrevPositions[tableIndex] = gFrameCount;
    *(struct Result *)arg0 = result;
}
#pragma use_lmw_stmw reset
#pragma processor reset
#pragma pop
extern s32 strcollThunk(s32, s32 *, s32);
extern char coinStripPrefix[];
extern s32 gPickupManager;
extern s32 gObjectPrevPositions[];
/* Set the active flag of every pickup-manager group whose id matches, re-enabling it for updatePickupGroups (disablePickupGroup turns groups off). */ void enablePickupGroup(s32 groupId) {
    /* Switch on every group of the scene object manager (gPickupManager) whose
     * id matches groupId: set the active byte (+4) of each matching 0x20-byte
     * GroupEntry, which lets fn_80168104 update its records again.
     * disablePickupGroup(1) is the counterpart that switches them off. */
    u8 *base = (u8 *)gPickupManager + 0x20000; /* manager + 0x20000 */
    s32 i = 0;
    s32 offset = 0;
    while (i < *(s32 *)(base - 0x2B30)) { /* manager group count, +0x1D4D0 */
        struct GroupEntry *entry =
            (struct GroupEntry *)(*(s32 *)(base - 0x2B34) + offset); /* +0x1D4CC */
        if (groupId == entry->id) {
            entry->active = 1;
        }
        offset += 0x20;
        i++;
    }
}

void disablePickupGroup(s32 groupId) {
    /* Switch off every group of the scene object manager (gPickupManager) whose
     * id matches groupId: clear the active byte (+4) of each matching 0x20-byte
     * GroupEntry, so fn_80168104 stops updating its records. Counterpart of
     * enablePickupGroup. */
    u8 *base = (u8 *)gPickupManager + 0x20000; /* manager + 0x20000 */
    s32 i = 0;
    s32 offset = 0;
    while (i < *(s32 *)(base - 0x2B30)) { /* manager group count, +0x1D4D0 */
        struct GroupEntry *entry =
            (struct GroupEntry *)(*(s32 *)(base - 0x2B34) + offset); /* +0x1D4CC */
        if (groupId == entry->id) {
            entry->active = 0;
        }
        offset += 0x20;
        i++;
    }
}

/* Nonzero if the object name starts with the "coin_strip" prefix; the name check for coin-strip path objects. */ s32 isCoinStripName(s32 unused, s32 name) {
    /* Returns nonzero if the given name starts with the "coin_strip" prefix. */
    s32 prefix = (s32)coinStripPrefix;
    s32 len = strlen((char *)prefix);
    s32 cmp = strcollThunk(name, (s32 *)prefix, len);
    return (u32)__cntlzw(cmp) >> 5;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Name patterns for path objects: name prefix, sscanf format for lane count/id, object type (6 ends the table). */
struct DummyPattern {
    const char *prefix;
    const char *fmt;
    s32 type;
};
struct DummyPatternTable {
    DummyPattern p[6];
};
/* Per-lane object types used for the 5 lanes of a road path. */
struct DummyLaneTypes {
    s32 t[5];
};
extern DummyPatternTable lbl_802F94B8;
extern DummyLaneTypes lbl_802F9500;
extern "C" f32 lbl_80561928;
extern "C" s32 fn_8016899C(void *arg0, DummyArg1 *arg1, DummyManager *arg2, f32 *arg3) {
    class DummyCheck {
    public:
        virtual void v0();
        virtual s32 check(const char *name);
    };
    char *strBase = lbl_80330000;
    DummyPatternTable pats;
    DummyLaneTypes laneTypes;
    DummyVec2 dir;
    DummyVec2 normal;
    DummyVec2 base;
    DummyVec2 p;
    DummyVec2 d0;
    union { unsigned long long u; f32 f[2]; } center;
    DummyVec2 d;
    DummyVec2 d1;
    DummyVec2 dc;
    s32 *values;
    s32 segCount;
    s32 isRoad;
    s32 laneCount;
    s32 laneId;
    s32 type;
    DummyPattern *pat;
    DummyVec2 *pts;
    f32 total;
    f32 pos;
    f32 step;
    s32 i;
    s32 n;
    s32 id;
    DummyEntry *entry;
    s32 seg;
    s32 last;
    f32 t;
    f32 len;
    s32 j;
    s32 sel;

    if (((DummyCheck *)arg0)->check(arg1->getName()) == 0) {
        Abend_Log(strBase + 0x298, arg1->getName());
        return 0;
    }
    values = readNumberedIntPairs(arg1);
    if (*values < 2) {
        Abend_Log(strBase + 0x2D0, arg1->getName());
        freeRingAllocBlock(values);
        return 0;
    }
    isRoad = stricmp(arg1->getName(), strBase + 0x314) == 0;
    laneCount = 1;
    laneId = -1;
    type = 6;
    if (isRoad) {
        laneCount = 5;
    } else {
        pats = lbl_802F94B8;
        pat = pats.p;
        while (pat->type != 6) {
            if (strcollThunk((s32)arg1->getName(), (s32 *)pat->prefix, strlen(pat->prefix)) == 0)
                break;
            pat++;
        }
        if (pat == 0) {
            Abend_Log(strBase + 0x328, arg1->getName());
            type = 1;
        } else {
            sscanf(arg1->getName(), pat->fmt, &laneCount, &laneId);
            type = pat->type;
        }
    }

    total = 0.0f;
    pts = (DummyVec2 *)(values + 2);
    n = *values;
    for (i = 1; i < n; i++) {
        d0.y = pts[1].y - pts[0].y;
        d0.x = pts[1].x - pts[0].x;
        total += (f32)mslSqrt(d0.x * d0.x + d0.y * d0.y);
        pts++;
    }
    segCount = 1;
    {
        s32 tmp = (s32)(total / arg3[1]);
        if (tmp > 1)
            segCount = tmp;
    }
    id = laneId;
    step = total / (f32)segCount;

    entry = &arg2->entries[arg2->entryCount++];
    if (values != 0) {
        s32 k;
        f32 *cur;
        entry->byte1C = 1;
        center.u = fn_80139C5C(values);
        entry->f8 = center.f[0];
        entry->fC = center.f[1];
        entry->f10 = 0.0f;
        cur = (f32 *)values;
        for (k = 0; k < *values; k++) {
            f32 d2;
            dc.y = entry->fC - cur[3];
            dc.x = entry->f8 - cur[2];
            d2 = dc.x * dc.x + dc.y * dc.y;
            entry->f10 = entry->f10 > d2 ? entry->f10 : d2;
            cur += 2;
        }
        entry->f10 = 1.1f * (f32)mslSqrt(entry->f10);
    } else {
        entry->byte1C = 0;
        entry->f8 = 0.0f;
        entry->fC = 0.0f;
        entry->f10 = 0.0f;
    }
    entry->recordStart = arg2->recordCount;
    entry->recordCount = 0;
    entry->byte1D = 0;
    entry->id = id;
    entry->active = 1;
    arg2->flag1E158 = 1;

    laneTypes = lbl_802F9500;
    f32 zero = 0.0f;
    pos = 0.0f;
    seg = 1;
    pts = (DummyVec2 *)(values + 2);
    for (j = 0; j <= segCount; j++) {
        last = *values - 1;
        while (seg < last && (d.y = pts[1].y - pts[0].y, d.x = pts[1].x - pts[0].x,
                              len = (f32)mslSqrt(d.x * d.x + d.y * d.y), len < pos)) {
            pos -= len;
            pts++;
            seg++;
        }
        d1.y = pts[1].y - pts[0].y;
        d1.x = pts[1].x - pts[0].x;
        t = pos / (f32)mslSqrt(d1.x * d1.x + d1.y * d1.y);
        if (1.0f < t)
            t = 1.0f;
        dir.x = pts[1].x - pts[0].x;
        dir.y = pts[1].y - pts[0].y;
        *(f64 *)&normal = *(f64 *)&dir;
        {
            f32 tmp = normal.y;
            f32 inv;
            normal.y = -normal.x;
            normal.x = tmp;
            inv = 1.0f / (f32)mslSqrt(normal.x * normal.x + normal.y * normal.y);
            normal.x *= inv;
            normal.y *= inv;
        }
        base.x = pts[0].x + dir.x * t;
        base.y = pts[0].y + dir.y * t;
        for (i = 0; i < laneCount; i++) {
            DummyRecord *rec;
            f32 off = arg3[2] * (0.5f + ((f32)i - 0.5f * (f32)laneCount));
            p.x = base.x + normal.x * off;
            p.y = base.y + normal.y * off;
            if (isRoad)
                sel = laneTypes.t[i];
            else
                sel = type;
            rec = &arg2->records[arg2->recordCount++];
            rec->obj = 0;
            rec->obj = (DummyRecordObj *)getPickupTypeInfo(sel);
            rec->x = p.x;
            rec->y = zero;
            rec->z = p.y;
            rec->hit = zero;
            probeGroundSurface(0, &rec->x);
            {
                f32 tmp = rec->y + rec->obj->f18;
                rec->y = tmp + rec->hit;
            }
            rec->flag = 0;
            queueGroundInfluenceBool(&rec->y, 1, rec->x, rec->z);
            (*(s32 *)((u8 *)getPickupTypeInfo(sel) + 0x1C))++;
            if (arg2->flag1E158 != 0) {
                entry = &arg2->entries[arg2->entryCount - 1];
                entry->recordCount += 1;
            } else {
                if (arg2->entryCount == 0 || (entry = &arg2->entries[arg2->entryCount - 1], entry->byte1C != 0)) {
                    entry = &arg2->entries[arg2->entryCount++];
                    entry->byte1C = 0;
                    entry->recordStart = arg2->recordCount - 1;
                    entry->recordCount = 0;
                    entry->byte1D = 0;
                }
                entry = &arg2->entries[arg2->entryCount - 1];
                entry->recordCount += 1;
            }
        }
        pos += step;
    }
    arg2->flag1E158 = 0;
    freeRingAllocBlock(values);
    return 1;
}
#pragma cplusplus reset
#pragma pop

extern char kCoinBoxPrefix[];
/* Returns nonzero if name starts with "coin_box" (kCoinBoxPrefix). */
/* Returns nonzero if name starts with the "coin_box" prefix. */ s32 isCoinBoxName(s32 unused, s32 name) {
    s32 prefix = (s32)kCoinBoxPrefix;
    s32 len = strlen((char *)prefix);
    s32 cmp = strcollThunk(name, (s32 *)prefix, len);
    return (u32)__cntlzw(cmp) >> 5;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" s32 fn_80169160(void *arg0, DummyArg1 *arg1, DummyManager *arg2, f32 *arg3) {
    f32 __repair_pin_0 = 0.5f;
    class DummyCheck {
    public:
        virtual void v0();
        virtual s32 check(const char *name);
    };

    char *strBase = lbl_80330000;
    s32 outerCount;
    PickupPoly2D *values;
    f32 dist[4];
    s32 off;
    s32 idx0;
    s32 idx2;
    f32 total;
    s32 (*selector)(s32, s32, s32, s32);
    f32 outerRem;
    f32 outerRem_1;
    DummyEntry *entry;
    PickupVec2 a;
    PickupVec2 b;
    PickupVec2 p;
    s32 i;
    s32 j;
    s32 temp;
    s32 temp2;

    if (((DummyCheck *)arg0)->check(arg1->getName()) == 0) {
        Abend_Log(strBase + 0x370, arg1->getName());
        return 0;
    }
    values = (PickupPoly2D *)readNumberedIntPairs(arg1);
    if (values->count < 4 || values->count > 4) {
        Abend_Log(strBase + 0x3A4, arg1->getName(), values->count);
        freeRingAllocBlock((s32 *)values);
        return 0;
    }
    dist[0] = PickupVec2(values->pts[0].x - values->pts[1].x, values->pts[0].y - values->pts[1].y).Length();
    dist[1] = PickupVec2(values->pts[2].x - values->pts[1].x, values->pts[2].y - values->pts[1].y).Length();
    dist[2] = PickupVec2(values->pts[2].x - values->pts[3].x, values->pts[2].y - values->pts[3].y).Length();
    dist[3] = PickupVec2(values->pts[0].x - values->pts[3].x, values->pts[0].y - values->pts[3].y).Length();

    off = !(dist[0] + dist[2] > dist[1] + dist[3]);
    temp = (off + 2) % 4;
    idx2 = temp;
    temp2 = off % 4;
    idx0 = temp2;
    total = 0.5f * (dist[idx0] + dist[idx2]);
    outerCount = 1;
    {
        s32 tmp = (s32)(total / *arg3);
        if (tmp > 1)
            outerCount = tmp;
    }
    outerRem_1 = total - (f32)outerCount * *arg3;
    selector = getPlacementTier;
    if (stricmp(arg1->getName(), strBase + 0x3E0) == 0)
        selector = getEdgePlacementTier;

    entry = &arg2->entries[arg2->entryCount++];
    if (values) {
        entry->byte1C = 1;
        *(DummyVec2 *)&entry->f8 = ((DummyVec2 (*)(s32 *))fn_80139C5C)((s32 *)values);
        entry->f10 = 0.0f;
        for (s32 k = 0; k < values->count; k++) {
            f32 d2 = PickupVec2::DistSq(*(PickupVec2 *)&entry->f8, values->pts[k]);
            entry->f10 = (entry->f10 > d2) ? entry->f10 : d2;
        }
        entry->f10 = 1.1f * (f32)mslSqrt(entry->f10);
    } else {
        entry->byte1C = 0;
        entry->f8 = 0.0f;
        entry->fC = 0.0f;
        entry->f10 = 0.0f;
    }
    entry->recordStart = arg2->recordCount;
    entry->recordCount = 0;
    entry->byte1D = 0;
    entry->id = -1;
    entry->active = 1;
    arg2->flag1E158 = 1;
    outerRem = 0.5f * outerRem_1;
    {
        s32 idx1 = (off + 1) % 4;
        s32 idx3 = (off + 3) % 4;
        for (i = 0; i <= outerCount; i++) {
            f32 u = (outerRem + (f32)i * *arg3) / total;
            a = PickupVec2(
                values->pts[idx0].x + u * (values->pts[idx1].x - values->pts[idx0].x),
                values->pts[idx0].y + u * (values->pts[idx1].y - values->pts[idx0].y));
            b = PickupVec2(
                values->pts[idx3].x + u * (values->pts[idx2].x - values->pts[idx3].x),
                values->pts[idx3].y + u * (values->pts[idx2].y - values->pts[idx3].y));
            f32 segLen = PickupVec2(a.x - b.x, a.y - b.y).Length();
            s32 innerCount = 1;
            {
                s32 tmp = (s32)(segLen / *arg3);
                if (tmp > 1)
                    innerCount = tmp;
            }
            f32 innerStart = (__repair_pin_0 = 0.5f) * (segLen - (f32)innerCount * *arg3);
            for (j = 0; j <= innerCount; j++) {
                f32 v = (innerStart + (f32)j * *arg3) / segLen;
                p = PickupVec2(a.x + v * (b.x - a.x), a.y + v * (b.y - a.y));
                s32 selVal = selector(j, i, innerCount, outerCount);
                DummyRecord *rec = &arg2->records[arg2->recordCount++];
                rec->obj = 0;
                rec->obj = (DummyRecordObj *)getPickupTypeInfo(selVal);
                rec->x = p.x;
                rec->y = 0.0f;
                rec->z = p.y;
                rec->hit = 0.0f;
                probeGroundSurface(0, &rec->x);
                {
                    f32 liftedY = rec->y + rec->obj->f18;
                    rec->y = liftedY + rec->hit;
                }
                rec->flag = 0;
                queueGroundInfluenceBool(&rec->y, 1, rec->x, rec->z);
                (*(s32 *)((u8 *)getPickupTypeInfo(selVal) + 0x1C))++;
                if (arg2->flag1E158 != 0) {
                    s32 lastIdx = arg2->entryCount - 1;
                    (*(s32 *)((u8 *)arg2->entries + lastIdx * 0x20 + 0x18))++;
                } else {
                    s32 count = arg2->entryCount;
                    if (count == 0) {
                        goto mkEntry;
                    } else {
                        s32 lastIndex = count - 1;
                        volatile u8 *lastFlag = (u8 *)arg2->entries + lastIndex * 0x20 + 0x1C;
                        if (*lastFlag == 0) {
                            goto incEntry;
                        }
                    }
mkEntry:;
                    {
                        DummyEntry *newEntry = &arg2->entries[arg2->entryCount++];
                        newEntry->byte1C = 0;
                        newEntry->recordStart = arg2->recordCount - 1;
                        newEntry->recordCount = 0;
                        newEntry->byte1D = 0;
                    }
incEntry:;
                    {
                        s32 lastIdx = arg2->entryCount - 1;
                        (*(s32 *)((u8 *)arg2->entries + lastIdx * 0x20 + 0x18))++;
                    }
                }
            }
        }
    }
    arg2->flag1E158 = 0;
    freeRingAllocBlock((s32 *)values);
    return 1;
}
#pragma cplusplus reset
#pragma pop

/* Returns a placement tier for a grid cell based on its distance from the grid edges:
 * 3 near the edge or corner, 2 for a middle ring, 1 for the interior. */
/* Returns a placement tier for a grid cell based on distance from the grid edges: 3 near the edge or corner, 2 for a middle ring, 1 for the interior. */ s32 getEdgePlacementTier(s32 xIndex, s32 yIndex, s32 xCount, s32 yCount) {
    s32 xDist, yDist, minDist;
    s32 edgeScore;
    s32 tier;
    xDist = xIndex;
    yDist = yIndex;
    if (xDist > xCount - xDist)
        xDist = xCount - xDist;
    if (yDist > yCount - yDist)
        yDist = yCount - yDist;
    minDist = xDist;
    if (yDist < xDist)
        minDist = yDist;
    if (yDist > xDist)
        xDist = yDist;
    edgeScore = xDist + minDist / 2;
    if (edgeScore < 3) return 3;
    tier = 1;
    if (edgeScore < 5) tier = 2;
    return tier;
}

/* Returns a placement tier (1-3) for a cell based on its minimum distance to the
 * edges of an xSize by ySize area: 3 if farther than 2 from the edges, 2 if exactly
 * 2, otherwise 1. */ s32 getPlacementTier(s32 xIndex, s32 yIndex, s32 xCount, s32 yCount) {
    s32 tier;

    if (yIndex > yCount - yIndex)
        yIndex = yCount - yIndex;
    if (xIndex > xCount - xIndex)
        xIndex = xCount - xIndex;
    if (yIndex < xIndex)
        xIndex = yIndex;
    if (xIndex > 2)
        return 3;
    tier = 1;
    if (xIndex > 1)
        tier = 2;
    return tier;
}

extern s32 sStarName;
extern s32 sCoinName;
/* Returns 1 if the given name matches "star" or "coin", 0 otherwise. */
/* Returns 1 if the given name matches "star" or "coin", 0 otherwise. */ s32 isStarOrCoinName(s32 unused, s32 name) {
    s32 matches = 0;
    if (strcollThunk(name, &sStarName, 4) == 0 || strcollThunk(name, &sCoinName, 4) == 0) {
        matches = 1;
    }
    return matches;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" s32 *readNumberedIntPairs(DummyArg1 *);
extern "C" s32 freeRingAllocBlock(s32 *);
extern "C" void Abend_Log(const char *, ...);
extern "C" char lbl_8055A1A8, lbl_8055A1B0;
extern "C" char lbl_803303EC[], lbl_80330420[];
/* Read a SinglesPickupMaker table ("coin%d"/"star%d") and add its pickups to
   the manager: one group entry for the table plus one record per placement. */
/* Read a SinglesPickupMaker coin/star table and add one group plus one pickup record per placement to the manager. */ extern "C" s32 addSinglesPickupsFromTable(void *checker, DummyArg1 *table, DummyManager *manager) {
    class NameChecker {
    public:
        virtual void v0();
        virtual s32 matchesName(const char *name);
    };

    f32 *placement;
    s32 pickupType;
    s32 *placements;
    s32 placementIndex;
    s32 tableIndex;
    s32 groupId;
    f32 zero;
    DummyEntry *group;

    if (((NameChecker *)checker)->matchesName(table->getName()) == 0) {
        Abend_Log(lbl_803303EC, table->getName());
        return 0;
    }

    if (strcollThunk((s32)&sStarName, (s32 *)table->getName(), 4) == 0) {
        pickupType = 4;
    } else if (strcollThunk((s32)&sCoinName, (s32 *)table->getName(), 4) == 0) {
        pickupType = 1;
    } else {
        Abend_Log(lbl_80330420, table->getName());
        return 0;
    }

    tableIndex = -1;
    if (pickupType == 1) {
        sscanf(table->getName(), (const char *)&lbl_8055A1A8, &tableIndex);
    } else if (pickupType == 4) {
        sscanf(table->getName(), (const char *)&lbl_8055A1B0, &tableIndex);
    }

    placements = readNumberedIntPairs(table);
    groupId = tableIndex;
    group = &manager->entries[manager->entryCount++];
    zero = 0.0f;
    group->byte1C = 0;
    group->f8 = zero;
    group->fC = zero;
    group->f10 = zero;
    group->recordStart = manager->recordCount;
    group->recordCount = 0;
    group->byte1D = 0;
    group->id = groupId;
    group->active = 1;
    manager->flag1E158 = 1;

    placement = (f32 *)placements;
    placementIndex = 0;
    for (; placementIndex < *placements; placementIndex++) {
        register DummyRecord *pickup = &manager->records[manager->recordCount++];
        pickup->obj = 0;
        pickup->obj = (DummyRecordObj *)getPickupTypeInfo(pickupType);
        pickup->x = placement[2];
        pickup->y = zero;
        pickup->z = placement[3];
        pickup->hit = zero;
        probeGroundSurface(0, &pickup->x);
        {
            f32 liftedY = pickup->y + pickup->obj->f18;
            pickup->y = liftedY + pickup->hit;
        }
        pickup->flag = 0;
        queueGroundInfluenceBool(&pickup->y, 1, pickup->x, pickup->z);
        (*(s32 *)((u8 *)getPickupTypeInfo(pickupType) + 0x1C))++;

        if (manager->flag1E158 != 0) {
            group = &manager->entries[manager->entryCount - 1];
            group->recordCount += 1;
        } else {
            s32 count = manager->entryCount;
            if (count == 0) {
                goto mkEntry;
            } else {
                s32 lastIndex = count - 1;
                volatile u8 *lastFlag = (u8 *)manager->entries + lastIndex * 0x20 + 0x1C;
                if (*lastFlag == 0) {
                    goto incEntry;
                }
            }
mkEntry:;
            {
                DummyEntry *newGroup = &manager->entries[manager->entryCount++];
                newGroup->byte1C = 0;
                newGroup->recordStart = manager->recordCount - 1;
                newGroup->recordCount = 0;
                newGroup->byte1D = 0;
            }
incEntry:;
            {
                s32 lastGroupIndex = manager->entryCount - 1;
                u8 *groupsBase = (u8 *)manager->entries;
                u8 *lastGroup = groupsBase + lastGroupIndex * 0x20;
                (*(s32 *)(lastGroup + 0x18))++;
            }
            group = &manager->entries[manager->entryCount - 1];
        }
        placement += 2;
    }

    manager->flag1E158 = 0;
    freeRingAllocBlock(placements);
    return 1;
}
#pragma cplusplus reset
#pragma pop

extern char lbl_8055A1B8;
/* Return nonzero if the object name starts with the "poop" prefix used by placePoopGroup. */ s32 isPoopObjectName(s32 unused, s32 name) {
    /* Returns nonzero if the given object name starts with the "poop" prefix,
     * the names of the "poop_%d" objects placePoopGroup places. */
    s32 prefix = (s32)&lbl_8055A1B8; /* "poop" */
    s32 len = strlen((char *)prefix);
    s32 cmp = strcollThunk(name, (s32 *)prefix, len); /* strncmp */
    return (u32)__cntlzw(cmp) >> 5;
}
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Place one "poop_<id>" object group: parse the id from the table's name, open one group entry, and add one coin-type pickup per item at ground height plus its hit radius; isPoopObjectName is the name check that selects this handler. */
extern "C" s32 placePoopGroup(void *unused, DummyArg1 *table, DummyManager *manager) {
    s32 parsedId = -1;
    DummyItem *item = 0;
    s32 groupId = 0;
    s32 i;
    f32 zero;

    /* "poop_<id>" - the number in the table's name is the group's id */
    sscanf(table->getName(), poopGroupNameFormat, &parsedId);
    groupId = parsedId;
    {
        /* One group entry up front; flag1E158 keeps every item below in it */
        DummyEntry *entry = &manager->entries[manager->entryCount++];
        entry->byte1C = 0;
        zero = 0.0f;
        entry->f8 = zero;
        entry->fC = zero;
        entry->f10 = zero;
        entry->recordStart = manager->recordCount;
        entry->recordCount = 0;
        entry->byte1D = 0;
        entry->id = groupId;
        entry->active = 1;
        manager->flag1E158 = 1;
    }

    for (i = 0; (item = table->getItem(i)) != 0; i++) {
        f32 hit = item->getHit(hitParamName);   /* "hit" */
        DummyVec2 loc = item->getLoc(locParamName); /* "loc" */
        DummyRecord *pickup = &manager->records[manager->recordCount++];
        f32 sum;
        pickup->obj = 0;
        pickup->obj = (DummyRecordObj *)getPickupTypeInfo(1); /* the coin pickup type */
        pickup->x = loc.x;
        pickup->y = zero;
        pickup->z = loc.y;
        pickup->hit = hit;
        probeGroundSurface(0, &pickup->x);  /* drop y onto the ground under (x, z) */
        sum = pickup->y + pickup->obj->f18; /* the type's standing height */
        pickup->y = sum + pickup->hit;      /* plus this item's own lift */
        pickup->flag = 0;
        queueGroundInfluenceBool(&pickup->y, 1, pickup->x, pickup->z);
        /* count the placed pickup on the type info */
        *(s32 *)((u8 *)getPickupTypeInfo(1) + 0x1C) += 1;

        if (manager->flag1E158 != 0) {
            /* still the group opened above: one more record in it */
            s32 lastGroupIndex = manager->entryCount - 1;
            u8 *groupsBase = (u8 *)manager->entries;
            u8 *lastGroup = groupsBase + lastGroupIndex * 0x20;
            (*(s32 *)(lastGroup + 0x18))++;
        } else {
            s32 count = manager->entryCount;
            if (count == 0) {
                goto mkEntry;
            } else {
                s32 lastIndex = count - 1;
                volatile u8 *lastFlag = (u8 *)manager->entries + lastIndex * 0x20 + 0x1C;
                if (*lastFlag == 0) {
                    goto incEntry;
                }
            }
        mkEntry:;
            {
                /* the last group is closed, so open one for this record */
                DummyEntry *newGroup = &manager->entries[manager->entryCount++];
                newGroup->byte1C = 0;
                newGroup->recordStart = manager->recordCount - 1;
                newGroup->recordCount = 0;
                newGroup->byte1D = 0;
            }
        incEntry:;
            {
                s32 lastAddedIndex = manager->entryCount - 1;
                u8 *addedBase = (u8 *)manager->entries;
                u8 *addedGroup = addedBase + lastAddedIndex * 0x20;
                (*(s32 *)(addedGroup + 0x18))++;
            }
        }
    }

    manager->flag1E158 = 0;
    return 1;
}
#pragma pop

