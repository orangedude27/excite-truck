#include "math.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma cplusplus on
/* A loaded value file ("trk_sobj.val" / "race.res/sobj.val"): named phob configs
   it can report (isAvailable) and fetch (getValue) by config-name id. */
class PhobConfigStore {
public:
    virtual void *getValue(int);
    virtual void unused1();
    virtual int isAvailable(int);
};


/* Config object that supplies the named values of a mut_phob physics object. */
class PhobConfigSource {
public:
    virtual void dummy08();
    virtual int hasKey(const char *);
    virtual void dummy10();
    virtual const char *getString(const char *);
    virtual void dummy18();
    virtual void dummy1C();
    virtual int getInt(const char *, int);
    virtual float getFloat(const char *);
    virtual float getFloatDef(const char *, float);
    virtual void dummy2C();
    virtual char getByte(const char *, int);
};

/* The "mut_phob" keys, one block of 12-byte strings. */
struct Table80338340 {
    char max_life[12];
    char friction[12];
    char surf_type[12];
    char ground_test[12];
    char effect_id[12];
    char error[20];
};

/* Physics object configuration read by readPhobConfig from a config object. */
struct PhobConfig {
    float max_life;
    float mass;
    float mx;
    float my;
    float mz;
    float spring;
    float friction;
    int surf_type;
    char ground_test;
    char pad[3];
    int effect_id;
    int mode;            /* collision shape: 0 sphere, 1 tube, 2 hinged, 3 cube */
    float primarySize;   /* 0x2C: "rad" shape size, or "len" for a cube */
    float secondarySize; /* 0x30: "len" of a tube, "hit" length of a hinged shape */
};
#pragma cplusplus reset

extern const char lbl_80338340[]; /* block of mut_phob config keys */
extern unsigned int lbl_8055AC30; /* "mass" */
extern unsigned int lbl_8055AC38; /* "mx" */
extern unsigned int lbl_8055AC3C; /* "my" */
extern unsigned int lbl_8055AC40; /* "mz" */
extern unsigned int lbl_8055AC44; /* "spring" */
extern unsigned int lbl_8055AC4C; /* "type" */
extern unsigned int lbl_8055AC54; /* "rad" */
extern unsigned int lbl_8055AC58; /* "len" */
extern unsigned int lbl_8055AC5C; /* "hit" */
extern float lbl_80562AA0;
extern float lbl_80562AA4;
extern float lbl_80562AA8;
extern int surfaceTypeFromName(const char *);
extern int phobTypeFromName(const char *);

#pragma cplusplus on
extern "C" void Abend_Panic(const char *, ...);
#pragma cplusplus reset

extern int fn_80128668(void *);
extern int fn_80179EE8(int);
extern char mutablePhobVtable[16];
extern float lbl_80562AAC;
extern float lbl_80562AB8;
extern float lbl_80562ABC;
extern void fn_8017A57C(void *);
extern void updateNodeTransform(void *);
extern void resetObjectFully(void *);

/* No-op stub. */
void fn_801D32C8(void) {
}

/* Empty stub / no-op placeholder. */
void fn_801D32CC(void) {

}

extern void *lbl_8055E940;
/* AX DSP init callback: clear the DSP init flag so the next init pass starts fresh. */
void __AXDSPInitCallback_801D32D0(void) {
#define sAXDspInitFlag lbl_8055E940
    sAXDspInitFlag = 0;
#undef sAXDspInitFlag
}

/* Empty stub / no-op placeholder. */
void fn_801D32DC(void) {

}

int acquirePhobObject(void);
void fn_801D3FA4();
#pragma use_lmw_stmw off
/* Take a free phob object from the global pool and initialize it from the spawn data (configName, typeId, position matrix, orientation, spawnParams, initData); return the object. */ int spawnPhobObject(int configName, int typeId, int position, int orientation, int spawnParams, int initData) {
    int object;

    object = acquirePhobObject();
    fn_801D3FA4(object, configName, typeId, position, orientation, spawnParams, initData);
    return object;
}
#pragma cplusplus on
#pragma scheduling invalid_target
#pragma pool_strings off
/* Reads a mut_phob physics object's configuration (mass, size, spring,
   friction, surface, effect and collision shape) from a config object. */
extern "C" void readPhobConfig(void *outConfig, void *configSource) {
    PhobConfigSource *source = (PhobConfigSource *)configSource;
    struct PhobConfig *config = (struct PhobConfig *)outConfig;
    f32 mzValue;
    f32 weight;
    int shapeType;
    config->max_life = source->getFloat("max_life");
    config->mass = source->getFloat((const char *)&lbl_8055AC30);
    config->mx = source->getFloat((const char *)&lbl_8055AC38);
    config->my = source->getFloat((const char *)&lbl_8055AC3C);
    mzValue = source->getFloat((const char *)&lbl_8055AC40);
    weight = 9.81f;
    weight *= config->mass;
    config->mz = mzValue;
    config->spring = source->getFloatDef((const char *)&lbl_8055AC44, 1.5f * (weight / 0.03f));
    config->friction = source->getFloatDef("friction", 1.0f);
    if (source->hasKey("surf_type") != 0) {
        config->surf_type = surfaceTypeFromName(source->getString("surf_type"));
    } else {
        config->surf_type = 100;
    }
    config->ground_test = source->getByte("ground_test", 1);
    config->effect_id = source->getInt("effect_id", -1);
    shapeType = phobTypeFromName(source->getString((const char *)&lbl_8055AC4C));
    config->mode = shapeType;
    switch (shapeType) {
    case 0:
        config->primarySize = source->getFloat((const char *)&lbl_8055AC54);
        break;
    case 1:
        config->primarySize = source->getFloat((const char *)&lbl_8055AC54);
        config->secondarySize = source->getFloat((const char *)&lbl_8055AC58);
        break;
    case 2:
        config->primarySize = source->getFloat((const char *)&lbl_8055AC54);
        config->secondarySize = source->getFloat((const char *)&lbl_8055AC5C);
        break;
    case 3:
        config->primarySize = source->getFloat((const char *)&lbl_8055AC58);
        break;
    default:
        Abend_Panic("mut_phob: invalid type %d", shapeType);
        break;
    }
}
#pragma scheduling on
#pragma cplusplus reset

extern void *getQuietValueFile(int);
extern void releaseValueFile(void *);
extern void readPhobConfig(void *, void *);
extern int lbl_80562AB0;
extern int lbl_80562AB4;
extern char lbl_803383BC[];
#define sTrkSobjValId  lbl_80562AB0 /* value-file id of "trk_sobj.val" (track objects) */
#define sRaceSobjValId lbl_80562AB4 /* value-file id of "race.res/sobj.val" (race objects) */
#define STR_PHOB_CONFIG_NOT_FOUND lbl_803383BC /* "mut_phob: could not find config '%s'" */
#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void loadPhobConfigByName(void *outConfig, int configName) {
    /* Find configName in the track and race object stores; copy its phob config into outConfig, or panic. */
    int storeIds[2];
    int *storeIdPtr;
    unsigned int storeIndex;
    PhobConfigStore *store;
    void *storedConfig;

    storeIds[0] = sTrkSobjValId;
    storeIdPtr = &storeIds[0];
    storeIds[1] = sRaceSobjValId;
    storeIndex = 0;
    do {
        store = (PhobConfigStore *)getQuietValueFile(*storeIdPtr);
        if (store != 0) {
            if (store->isAvailable(configName) != 0) {
                storedConfig = store->getValue(configName);
                readPhobConfig(outConfig, storedConfig);
                releaseValueFile(store);
                return;
            }
            releaseValueFile(store);
        }
        storeIndex++;
        storeIdPtr++;
    } while (storeIndex < 2U);
    Abend_Panic(STR_PHOB_CONFIG_NOT_FOUND, configName);
}
#pragma scheduling on
#pragma cplusplus reset
extern void resetPhobMotionState(void *);
extern void *sPhobPool[];
#pragma push
#pragma processor 750
#pragma cplusplus on
#pragma scheduling invalid_target
/* Select a phob object from the global pool: return the first slot whose vtable check reports free, otherwise reset and reuse the slot with the smallest timestamp at +0x224. */
/* Return a free phob object from the global pool, or the least-recently-used one (smallest +0x224 timestamp) after resetting its motion state. */ extern "C" int acquirePhobObject(void) {
    struct PhobPoolObject {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
        virtual void f12();
        virtual void f13();
        virtual void f14();
        virtual int isAvailable();
    };
    float bestTimestamp;
    void **entry;
    void *best;
    int index;

    bestTimestamp = 0.0f;
    entry = sPhobPool;
    best = 0;
    index = 0;
    goto check_loop;
loop:
    if (((struct PhobPoolObject *)*entry)->isAvailable() == 0)
        return (int)sPhobPool[index];
    if (best == 0 || *(float *)((char *)*entry + 0x224) < bestTimestamp) {
        best = *entry;
        bestTimestamp = *(float *)((char *)best + 0x224);
    }
    entry++;
    index++;
check_loop:
    if (index < *(int *)&lbl_8055E940)
        goto loop;
    resetPhobMotionState(best);
    return (int)best;
}
#pragma pop
/* Tests a mut_phob physics object's +0x1EC field: returns 1 unless it is
 * -1 (the "unset" sentinel), i.e. whether that field holds a valid value. */
unsigned int fn_801D37AC(void *phob) {
    int fieldValue;
    fieldValue = *(int *)((char *)phob + 0x1EC);
    return (unsigned int)((-1 - fieldValue) | (fieldValue + 1)) >> 31;
}

extern int sPhobTypeTable[];
extern char sMutPhobInvalidTypeMsg[];
extern int stricmp(const char *, const char *);
/* Look up a physics object ("phob") type id by name in sPhobTypeTable (pairs of
 * name string and type id: sphere=1, tube=2, hinged=3, cube=4).  The table is
 * copied to the stack first so the scan can index it; returns 0 and panics with
 * sMutPhobInvalidTypeMsg ("mut_phob: invalid type '%s'") if the name is unknown. */
int phobTypeFromName(const char *typeName) {
    int pairTable[8];
    int *src = sPhobTypeTable;
    int *dst = pairTable;
    int *entry = pairTable;
    unsigned int i = 0;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst = *src;
    do {
        if (stricmp(typeName, (const char *)entry[0]) == 0) {
            return *(int *)((char *)pairTable + 4 + (i << 3));
        }
        ++i;
        entry += 2;
    } while (i < 4);
    Abend_Panic(sMutPhobInvalidTypeMsg, typeName);
    return 0;
}

#pragma scheduling invalid_target
/* Destructor for a mut_phob physics object (vtable mutablePhobVtable): resets its
   child count (+0x28) and fields at +0x24/+0x2C, invokes the base destructor
   fn_80179EE8, and optionally frees the object. */
/* Destroy a mut_phob physics object: reset its child count and fields, run the base (stream-object) destructor, and free it via the ring heap when shouldFree > 0. */ void *destroyPhobObject(void *thisPtr, int shouldFree) {
    if (thisPtr != 0) {
        float zero = lbl_80562AB8;
        *(int *)((char *)thisPtr + 0x28) = 0;
        *(char **)thisPtr = (char *)mutablePhobVtable;
        *(int *)((char *)thisPtr + 0x24) = 0;
        *(float *)((char *)thisPtr + 0x2C) = zero;
        if (thisPtr != 0)
            ((void (*)(void *, int))fn_80179EE8)(thisPtr, 0);
        if (shouldFree > 0)
            fn_80128668(thisPtr);
    }
    return thisPtr;
}
#pragma scheduling on
extern void initPhobBody(void);
extern void fn_8019EECC(void *, void *);
extern void appendMeasuredChild(void *, void *);
extern char sBaseShapeVtable[];
extern int sSphrShapeVtable[];
extern float lbl_80562AAC, lbl_80562AB8;
struct Obj3910 {
    void *vtable;
    void *unk4;
    int unk8;
    void *unkC;
    float unk10;
    float unk14;
    int unk18;
    int unk1C;
    int unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    char unk4C;
    char pad[3];
    float unk50;
};
#pragma scheduling invalid_target
/* Creates a mut_phob physics object: initializes its base state, attaches the embedded SPHR sphere shape at +0x248 (base vtable then sSphrShapeVtable, tag "SPHR"), links it into the object's child list and registers it in the global phob pool. */ void createPhobObject(void *phob) {
    char *sphere;
    int poolIndex;

    initPhobBody();
    sphere = (char *)phob + 0x248;
    *(void **)((char *)phob + 0x244) = sphere;
    if (sphere != 0) {
        float one = 1.0f;
        float zero = 0.0f;
        volatile float temp[3];
        void *baseVtable = sBaseShapeVtable;

        *(volatile void **)sphere = baseVtable;
        temp[0] = zero;
        temp[1] = zero;
        temp[2] = zero;
        *(void **)(sphere + 0xC) = (char *)phob + 0x3C;
        *(void **)(sphere + 4) = phob;
        *(int *)(sphere + 8) = 0;
        *(int *)(sphere + 0x18) = 0x53504852;
        *(float *)(sphere + 0x10) = one;
        *(float *)(sphere + 0x14) = one;
        *(int *)(sphere + 0x20) = 100;
        *(int *)(sphere + 0x1C) = 0;
        *(void **)sphere = sSphrShapeVtable;
        *(float *)(sphere + 0x24) = one;
        *(float *)(sphere + 0x34) = zero;
        *(float *)(sphere + 0x38) = zero;
        *(float *)(sphere + 0x3C) = zero;
        *(float *)(sphere + 0x40) = zero;
        *(float *)(sphere + 0x44) = zero;
        *(float *)(sphere + 0x48) = zero;
        *(char *)(sphere + 0x4C) = 0;
        *(float *)(sphere + 0x50) = zero;
        *(float *)(sphere + 0x28) = zero;
        *(float *)(sphere + 0x2C) = zero;
        *(float *)(sphere + 0x30) = zero;
        if (phob != 0)
            fn_8019EECC(phob, sphere + 0x28);
    }
    appendMeasuredChild(phob, *(void **)((char *)phob + 0x244));
    *(char *)((char *)phob + 0x1E8) = 1;
    poolIndex = *(int *)&lbl_8055E940;
    sPhobPool[poolIndex] = phob;
    *(int *)&lbl_8055E940 = poolIndex + 1;
}

#pragma opt_propagation off
/* Reset a mut_phob physics object to defaults: clear state, reinitialize its attached SPHR sphere, set the local transform to identity with a -1000 z offset, copy it to the world matrix, then refresh per-frame/child state. */ /* Reset a mut_phob physics object to its defaults: clear state fields, reinitialize its attached SPHR sphere shape, reset the local transform to identity with a -1000 z offset, copy it to the world matrix, and refresh per-frame/child state. */ void resetPhobObject(void *object) {
    struct Mtx48Copy { int w[12]; };
    register char *self = (char *)object;
    char *sphere = *(char **)(self + 0x244);
    register float one;
    register float zero;
    volatile float sp8, spC, sp10, sp14, sp18, sp1C;

    zero = 0.0f;
    *(int *)(self + 0x1EC) = -1;
    *(int *)(self + 0x1F0) = -1;
    *(volatile float *)(self + 0x224) = zero;
    *(int *)(self + 0x228) = 0;
    *(int *)(self + 0x22C) = 0;
    *(int *)(self + 0x23C) = 0;
    *(int *)(self + 0x24) = *(int *)(self + 0x28);
    if (sphere != 0) {
        *(void **)(sphere + 0xC) = self + 0x3C;
        one = 1.0f;
        *(void **)(sphere + 4) = object;
        *(int *)(sphere + 8) = 0;
        *(int *)(sphere + 0x18) = 0x53504852;
        *(volatile float *)(sphere + 0x10) = one;
        *(volatile float *)(sphere + 0x14) = one;
        *(int *)(sphere + 0x20) = 100;
        *(int *)(sphere + 0x1C) = 0;
        *(void **)sphere = sSphrShapeVtable;
        *(volatile float *)(sphere + 0x24) = one;
        *(volatile float *)(sphere + 0x34) = zero;
        *(volatile float *)(sphere + 0x38) = zero;
        *(volatile float *)(sphere + 0x3C) = zero;
        *(volatile float *)(sphere + 0x40) = zero;
        *(volatile float *)(sphere + 0x44) = zero;
        *(volatile float *)(sphere + 0x48) = zero;
        *(char *)(sphere + 0x4C) = 0;
        *(volatile float *)(sphere + 0x50) = zero;
        *(volatile float *)(sphere + 0x28) = zero;
        *(volatile float *)(sphere + 0x2C) = zero;
        sp10 = zero;
        spC = zero;
        sp8 = zero;
        *(volatile float *)(sphere + 0x30) = zero;
        if (object != 0)
            fn_8019EECC(object, sphere + 0x28);
    }
    {
        register float defaultZ;
        register float zero2;
        register float one2;
        zero2 = 0.0f;
        one2 = 1.0f;
        *(volatile float *)(self + 0x220) = zero2;
        defaultZ = lbl_80562ABC;
        *(volatile int *)(self + 0x24) = 0;
        *(volatile float *)(self + 0x1F4) = one2;
        *(volatile float *)(self + 0x1F8) = zero2;
        *(volatile float *)(self + 0x1FC) = zero2;
        *(volatile float *)(self + 0x200) = zero2;
        *(volatile float *)(self + 0x204) = one2;
        *(volatile float *)(self + 0x208) = zero2;
        *(volatile float *)(self + 0x20C) = zero2;
        *(volatile float *)(self + 0x210) = zero2;
        *(volatile float *)(self + 0x214) = one2;
        *(volatile float *)(self + 0x218) = zero2;
        *(volatile float *)(self + 0x21C) = defaultZ;
        *(volatile float *)(self + 0x220) = zero2;
        sp1C = zero2;
        sp18 = zero2;
        sp14 = zero2;
        *(volatile float *)(self + 0x30) = zero2;
        *(volatile float *)(self + 0x34) = zero2;
        *(volatile float *)(self + 0x38) = zero2;
    }
    fn_8017A57C(object);
    *(struct Mtx48Copy *)(self + 0x3C) = *(struct Mtx48Copy *)(self + 0x1F4);
    updateNodeTransform(object);
    resetObjectFully(object);
}
#pragma opt_propagation reset
extern void fn_8017A57C(void *);
extern void updateNodeTransform();
extern void resetObjectFully(void *);
extern void fn_8017B81C(void);
extern void fn_801D4598(void *, float);
extern float sCurrentGameTime;
extern float sPhobScaleDamping;
#pragma push
#pragma processor 750
#pragma cplusplus on
/* Per-frame phob motion-state handler: in mode 2 (car-follow, +0x230 == 2) update the
 * motion (fn_8017B81C) then the follow/spin state via fn_801D4598; otherwise damp the
 * scale vector at +0x118 by sPhobScaleDamping while game time is below spawn time
 * (+0x224) + lifetime (+0x234); once expired, reset the motion state. */
extern "C" void updatePhobMotionState(void *phob) {
    float currentValue;
    float dampingFactor;
    float firstScale;
    float *scaleValues;
    currentValue = sCurrentGameTime;
    if (*(int *)((char *)phob + 0x230) == 2) {
        fn_8017B81C();
        fn_801D4598(phob, currentValue);
        return;
    }
    if (currentValue < *(float *)((char *)phob + 0x224) + *(float *)((char *)phob + 0x234)) {
        fn_8017B81C();
        scaleValues = (float *)((char *)phob + 0x118);
        firstScale = scaleValues[0];
        dampingFactor = sPhobScaleDamping;
        scaleValues[0] = firstScale * dampingFactor;
        scaleValues[1] *= dampingFactor;
        scaleValues[2] *= dampingFactor;
        scaleValues[3] *= dampingFactor;
        scaleValues[4] *= dampingFactor;
        scaleValues[5] *= dampingFactor;
        return;
    }
    resetPhobMotionState(phob);
    *(int *)((char *)phob + 0x1E4) = 0;
}
#pragma cplusplus reset
#pragma pop
extern float animLerpFraction;
extern char s_floatEpsilon[];
#pragma processor 750
#pragma scheduling on
void fn_801D3CB8(void *arg0, char *arg1) {
    struct E8 { float f[8]; };
    struct F2 { float a, blend; } g;
    int off = *(int *)((char *)arg0 + 8);
    char *out = arg1 + off;
    unsigned int w8, w9a, w9b, w11;
    g.a = lbl_80562AAC;
    g.blend = animLerpFraction;
    if ((float)fabs((double)(g.blend - g.a)) <= *(float *)s_floatEpsilon) {
        *(struct E8 *)out = *(struct E8 *)((char *)arg0 + 0x70);
        w8 = *(unsigned int *)((char *)arg0 + 0x90);
        *(unsigned int *)(out + 0x20) = w8;
        w9b = *(volatile unsigned int *)((char *)arg0 + 0x94);
        w9a = *(volatile unsigned int *)((char *)arg0 + 0x98);
        *(unsigned int *)(out + 0x24) = w9b;
        *(unsigned int *)(out + 0x28) = w9a;
        w11 = *(unsigned int *)((char *)arg0 + 0x9C);
        *(unsigned int *)(out + 0x2C) = w11;
    } else {
        float temp[12];
        float *a, *b, *p;
        int i;
        p = temp;
        b = (float *)((char *)arg0 + 0xA0);
        a = (float *)((char *)arg0 + 0x70);
        for (i = 0; i < 2; i++) {
            p[0] = b[0] + g.blend * (a[0] - b[0]);
            p[1] = b[1] + g.blend * (a[1] - b[1]);
            p[2] = b[2] + g.blend * (a[2] - b[2]);
            p[3] = b[3] + g.blend * (a[3] - b[3]);
            p[4] = b[4] + g.blend * (a[4] - b[4]);
            p[5] = b[5] + g.blend * (a[5] - b[5]);
            a += 6;
            b += 6;
            p += 6;
        }
        *(struct E8 *)out = *(struct E8 *)temp;
        w8 = *(unsigned int *)((char *)temp + 0x20);
        *(unsigned int *)(out + 0x20) = w8;
        w9a = *(volatile unsigned int *)((char *)temp + 0x24);
        w9b = *(volatile unsigned int *)((char *)temp + 0x28);
        *(unsigned int *)(out + 0x24) = w9a;
        *(unsigned int *)(out + 0x28) = w9b;
        w11 = *(unsigned int *)((char *)temp + 0x2C);
        *(unsigned int *)(out + 0x2C) = w11;
    }
    *(short *)(out + 0x30) = *(short *)((char *)arg0 + 0x6C);
    *(int *)(out + 0x34) = *(int *)((char *)arg0 + 0x1EC);
    *(int *)(out + 0x38) = *(int *)((char *)arg0 + 0x1F0);
    *(int *)(out + 0x3C) = 0;
}
struct Vec3 {
    float x, y, z;
};
struct Mtx48 {
    int w[12];
};
extern void setSoeventInstanceActive(void *, int);
extern void fn_8017A57C(void *);
extern void updateNodeTransform();
extern void fn_8017B2D0(void *, float, float, float, float);
extern void fn_801D4294(void *, void *);
extern void fn_8017D2C8();
extern void appendEventRecord();
#pragma processor 750
void fn_801D3E8C(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    fn_8017D2C8(arg0, arg1, arg2);
    if (*(int *)((char *)arg0 + 0x238) > 0 && arg4 != 0) {
        float tmp[8];
        float z_val;
        float y_val;
        float x_val;

        x_val = *(float *)arg2;
        y_val = *(float *)((char *)arg2 + 4);
        z_val = *(float *)((char *)arg2 + 8);
        tmp[0] = x_val;
        tmp[1] = y_val;
        tmp[2] = z_val;
        tmp[3] = *(float *)((char *)arg4 + 0x118);
        tmp[4] = *(float *)((char *)arg4 + 0x11C);
        tmp[5] = *(float *)((char *)arg4 + 0x120);
        *(short *)((char *)tmp + 0x18) = *(short *)((char *)arg4 + 0x6C);
        *(int *)((char *)tmp + 0x1C) = *(int *)((char *)arg0 + 0x238);
        appendEventRecord(10, tmp, (char *)&tmp[8] - (char *)tmp);
    }
    if (*(int *)((char *)arg0 + 0x230) == 2 && *(void **)((char *)arg0 + 0x22C) != arg4 && arg4 != 0) {
        int is_car = 0;
        unsigned int tag = *(unsigned int *)((char *)arg4 + 0x10);

        if (tag == 0x43415220 || tag == 0x50434152 || tag == 0x41434152 || tag == 0x4E434152) {
            is_car = 1;
        }
        if (is_car != 0) {
            *(void **)((char *)arg0 + 0x22C) = arg4;
            *(int *)((char *)arg0 + 0x24) = 0;
        }
    }
}
void fn_801D3FA4(void *arg0, int arg1, int arg2, void *arg3, void *arg4, void *arg5, int arg6)
{
  float fa;
  float fb;
  float fc;
  float fd;
  float fe;
  int temp_r21;
  int temp_r22;
  int temp_r23;
  int temp_r24;
  int temp_r25;
  int temp_r26;
  int temp_r27;
  int temp_r12;
  int temp_r11;
  int temp_r7;
  volatile unsigned short temp_r6;
  int temp_r4;
  int temp_r4_2;
  int temp_r5;
  int temp_r6_2;
  int r0;
  int zero;
  int t0;
  int t1;
  int t2;
  int t3;
  temp_r27 = ((int *) arg3)[1];
  temp_r7 = 0;
  temp_r26 = ((int *) arg3)[2];
  temp_r25 = ((int *) arg3)[3];
  temp_r24 = ((int *) arg3)[4];
  temp_r11 = ((int *) arg3)[0];
  temp_r22 = ((int *) arg3)[6];
  temp_r21 = ((int *) arg3)[7];
  zero = ((int *) arg3)[8];
  r0 = ((int *) arg3)[9];
  temp_r23 = ((int *) arg3)[5];
  temp_r12 = ((int *) arg3)[10];
  temp_r6 = ((int *) arg3)[11];
  *((int *) (((char *) arg0) + 0x1EC)) = arg1;
  temp_r4 = *((int *) (((char *) arg5) + 0x28));
  *((int *) (((char *) arg0) + 0x1F4)) = temp_r11;
  fc = *((float *) (((char *) arg5) + 0));
  *((int *) (((char *) arg0) + 0x1F0)) = arg2;
  t0 = *((int *) (((char *) arg5) + 0x24));
  *((int *) (((char *) arg0) + 0x1F8)) = temp_r27;
  fb = *((float *) (((char *) arg5) + 4));
  *((int *) (((char *) arg0) + 0x1FC)) = temp_r26;
  fa = *((float *) (((char *) arg5) + 8));
  *((int *) (((char *) arg0) + 0x200)) = temp_r25;
  fd = *((float *) (((char *) arg5) + 0xC));
  *((int *) (((char *) arg0) + 0x204)) = temp_r24;
  fe = *((float *) (((char *) arg5) + 0x10));
  *((int *) (((char *) arg0) + 0x208)) = temp_r23;
  *((int *) (((char *) arg0) + 0x20C)) = temp_r22;
  *((int *) (((char *) arg0) + 0x210)) = temp_r21;
  *((int *) (((char *) arg0) + 0x214)) = zero;
  *((int *) (((char *) arg0) + 0x218)) = r0;
  *((int *) (((char *) arg0) + 0x220)) = temp_r6;
  *((int *) (((char *) arg0) + 0x21C)) = temp_r12;
  *((float *) (((char *) arg0) + 0x224)) = sCurrentGameTime;
  *((int *) (((char *) arg0) + 0x228)) = arg6;
  *((int *) (((char *) arg0) + 0x230)) = temp_r4;
  *((int *) (((char *) arg0) + 0x22C)) = temp_r7;
  *((float *) (((char *) arg0) + 0x234)) = fc;
  *((int *) (((char *) arg0) + 0x238)) = t0;
  fn_8017B2D0(arg0, fb, fa, fd, fe);
  fn_801D4294(arg0, arg5);
  fa = *((float *) (((char *) arg4) + 0));
  fb = *((float *) (((char *) arg4) + 4));
  fc = *((float *) (((char *) arg4) + 8));
  *((float *) (((char *) arg0) + 0x30)) = fa;
  *((float *) (((char *) arg0) + 0x34)) = fb;
  *((float *) (((char *) arg0) + 0x38)) = fc;
  fn_8017A57C(arg0);
  t0 = ((int *) arg3)[0];
  t1 = temp_r27;
  temp_r4_2 = ((int *) arg3)[10];
  temp_r6_2 = ((int *) arg3)[8];
  temp_r5 = ((int *) arg3)[9];
  t2 = temp_r26;
  t3 = temp_r25;
  zero = ((int *) arg3)[11];
  temp_r24 = temp_r24;
  t1 = t1;
  temp_r4 = temp_r4;
  *((int *) (((char *) arg0) + 0x40)) = t1;
  *((int *) (((char *) arg0) + 0x3C)) = t0;
  *((int *) (((char *) arg0) + 0x44)) = t2;
  *((int *) (((char *) arg0) + 0x48)) = t3;
  *((int *) (((char *) arg0) + 0x4C)) = temp_r24;
  *((int *) (((char *) arg0) + 0x50)) = temp_r23;
  *((int *) (((char *) arg0) + 0x54)) = temp_r22;
  *((int *) (((char *) arg0) + 0x58)) = temp_r21;
  *((int *) (((char *) arg0) + 0x5C)) = temp_r6_2;
  *((int *) (((char *) arg0) + 0x60)) = temp_r5;
  *((int *) (((char *) arg0) + 0x64)) = temp_r4_2;
  *((int *) (((char *) arg0) + 0x68)) = zero;
  updateNodeTransform(arg0, temp_r4_2, temp_r5, temp_r6_2 & 0xFF, temp_r21, temp_r22, temp_r23, temp_r24);
}

#pragma push
/* Lighter reset of a mut_phob object's motion state: signal its attached object, clear motion and scratch floats, rebuild the identity transform (z = -1000) at +0x1F4, copy it to +0x3C, and refresh per-frame/child state. The full resetPhobObject additionally reinitializes the SPHR sphere. */ void resetPhobMotionState(void *actor) {
    /* Reset an actor's motion state: signal its associated object, clear the motion and
       scratch floats, build the default matrix at +0x1F4 and copy it to +0x3C, then reset
       the state/flags. */
    register char *self = (char *)actor;
    float sp8;
    float sp10;
    float spc;
    if (*(int *)(self + 0x230) == 2 && *(void **)(self + 0x228) != 0) {
        setSoeventInstanceActive(*(void **)(self + 0x228), 1);
    }
    {
        register float defaultZ;
        register float one;
        register float zero;
        zero = lbl_80562AB8;
        one = lbl_80562AAC;
        *(volatile float *)(self + 0x220) = zero;
        defaultZ = lbl_80562ABC;
        *(volatile float *)(self + 0x118) = zero;
        *(volatile float *)(self + 0x11C) = zero;
        *(volatile float *)(self + 0x120) = zero;
        *(volatile float *)(self + 0x124) = zero;
        *(volatile float *)(self + 0x128) = zero;
        *(volatile float *)(self + 0x12C) = zero;
        *(volatile float *)(self + 0x130) = zero;
        *(volatile float *)(self + 0x134) = zero;
        *(volatile float *)(self + 0x138) = zero;
        *(volatile float *)(self + 0x13C) = zero;
        *(volatile float *)(self + 0x140) = zero;
        *(volatile float *)(self + 0x144) = zero;
        *(volatile float *)(self + 0x16C) = zero;
        *(volatile float *)(self + 0x170) = zero;
        *(volatile float *)(self + 0x174) = zero;
        *(volatile float *)(self + 0x178) = zero;
        *(volatile float *)(self + 0x17C) = zero;
        *(volatile float *)(self + 0x180) = zero;
        *(volatile float *)(self + 0x1F4) = one;
        *(volatile float *)(self + 0x1F8) = zero;
        *(volatile float *)(self + 0x1FC) = zero;
        *(volatile float *)(self + 0x200) = zero;
        *(volatile float *)(self + 0x204) = one;
        *(volatile float *)(self + 0x208) = zero;
        *(volatile float *)(self + 0x20C) = zero;
        *(volatile float *)(self + 0x210) = zero;
        *(volatile float *)(self + 0x214) = one;
        *(volatile float *)(self + 0x218) = zero;
        *(volatile float *)(self + 0x21C) = defaultZ;
        *(volatile float *)(self + 0x220) = zero;
        *(volatile float *)&spc = zero;
        *(volatile float *)&sp10 = zero;
        *(volatile float *)&sp8 = zero;
        *(volatile float *)(self + 0x30) = zero;
        *(volatile float *)(self + 0x34) = zero;
        *(volatile float *)(self + 0x38) = zero;
        fn_8017A57C(actor);
        *(struct Mtx48 *)(self + 0x3C) = *(struct Mtx48 *)(self + 0x1F4);
        updateNodeTransform(actor);
        *(int *)(self + 0x24) = 0;
        *(int *)(self + 0x1EC) = -1;
    }
}
#pragma pop

extern double mslSqrt(float);
extern void fn_8019F564(void *, void *, float *, void *, float, float, float, float, float, float);
extern void Abend_Panic(const char *, ...);
extern float lbl_80562AAC, lbl_80562AB8, lbl_80562ABC, lbl_80562AC4;
extern char lbl_8033837C[];
extern int sTubeShapeVtable[];
#pragma cplusplus on
extern "C" double mslSqrt(float);
extern "C" void fn_8019EECC(void *, void *);
extern "C" void fn_8019F564(void *, void *, float *, void *, float, float, float, float, float, float);
extern "C" void Abend_Panic(const char *, ...);
extern "C" float lbl_80562AAC, lbl_80562AB8, lbl_80562AC4;
extern "C" char lbl_8033837C[];
extern "C" int sTubeShapeVtable[];
#pragma push
#pragma processor 750
extern "C" void fn_801D4294(void *arg0, void *arg1) {
    unsigned char *self = (unsigned char *)arg0;
    const unsigned char *src = (const unsigned char *)arg1;
    float size;
    register float zero = lbl_80562AB8;
    unsigned int mode = *(int *)(src + 0x28);
    volatile float sp10;
    volatile float spc;
    volatile float sp8;
    void *resource;
    register float posy;
    void *vtable;

    sp8 = zero;
    spc = zero;
    sp10 = zero;
    switch (mode) {
    case 0: {
        size = *(float *)(src + 0x2C);
        unsigned char *p;
        register float posx;
        register unsigned z = 0;
        *(unsigned int *)(self + 0x23C) = 0x53504852;
        *(float *)(self + 0x240) = size;
        resource = *(void **)(self + 0x244);
        if (!resource) break;
        p = (unsigned char *)resource;
        *(void **)(p + 0x0C) = self + 0x3C;
        posx = *(float *)(src + 0x14);
        *(void **)(p + 0x04) = self;
        *(unsigned int *)(p + 0x08) = z;
        posy = *(float *)(src + 0x18);
        *(unsigned int *)(p + 0x18) = 0x53504852;
        *(float *)(p + 0x10) = posx;
        *(float *)(p + 0x14) = posy;
        *(unsigned int *)(p + 0x20) = 0x64;
        *(unsigned int *)(p + 0x1C) = z;
        *(void **)p = (void *)&sSphrShapeVtable;
        *(volatile float *)(p + 0x28) = sp8;
        *(volatile float *)(p + 0x2C) = spc;
        *(volatile float *)(p + 0x30) = sp10;
        *(float *)(p + 0x24) = size;
        *(float *)(p + 0x34) = zero;
        *(float *)(p + 0x38) = zero;
        *(float *)(p + 0x3C) = zero;
        *(float *)(p + 0x40) = zero;
        *(float *)(p + 0x44) = zero;
        *(float *)(p + 0x48) = zero;
        *(unsigned char *)(p + 0x4C) = z;
        *(float *)(p + 0x50) = zero;
        *(volatile float *)(p + 0x28) = sp8;
        *(volatile float *)(p + 0x2C) = spc;
        *(volatile float *)(p + 0x30) = sp10;
        if (arg0) fn_8019EECC(arg0, p + 0x28);
        break;
    }
    case 1: {
        float x = lbl_80562AC4 * *(float *)(src + 0x30);
        float y = *(float *)(src + 0x2C);
        float xx = x * x;
        float yy = y * y;
        *(unsigned int *)(self + 0x23C) = 0x54554245;
        *(float *)(self + 0x240) = (float)mslSqrt(yy + xx);
        resource = *(void **)(self + 0x244);
        if (resource) {
            unsigned char *p = (unsigned char *)resource;
            unsigned char *subObj;
            float posx, posy, f, h;
            subObj = self + 0x3C;
            *(void **)(p + 0x0C) = subObj;
            posy = *(float *)(src + 0x18);
            posx = *(float *)(src + 0x14);
            *(void **)(p + 0x04) = self;
            *(unsigned int *)(p + 0x08) = 0;
            *(unsigned int *)(p + 0x18) = 0x54554245;
            f = lbl_80562AC4 * *(float *)(src + 0x30);
            *(float *)(p + 0x10) = posx;
            h = *(float *)(src + 0x2C);
            *(float *)(p + 0x14) = posy;
            *(unsigned int *)(p + 0x20) = 0x64;
            *(unsigned int *)(p + 0x1C) = 0;
            *(float *)(p + 0x28) = f - h;
            *(float *)(p + 0x24) = h;
            *(void **)p = sTubeShapeVtable;
        }
        break;
    }
    case 2: {
        float x = *(float *)(src + 0x30);
        register float y = *(float *)(src + 0x2C);
        float yy = y * y;
        register float xx = x * x;
        *(unsigned int *)(self + 0x23C) = 0x54554245;
        *(float *)(self + 0x240) = (float)mslSqrt(yy + xx);
        resource = *(void **)(self + 0x244);
        if (resource) {
            register unsigned char *p = (unsigned char *)resource;
            unsigned char *subObj;
            float posx, posy, h, f;
            subObj = self + 0x3C;
            *(void **)(p + 0x0C) = subObj;
            vtable = sTubeShapeVtable;
            posx = *(float *)(src + 0x14);
            *(unsigned int *)(p + 0x08) = 0;
            posy = *(float *)(src + 0x18);
            *(void **)(p + 0x04) = self;
            *(unsigned int *)(p + 0x18) = 0x54554245;
            h = *(float *)(src + 0x2C);
            *(unsigned int *)(p + 0x20) = 0x64;
            *(float *)(p + 0x10) = posx;
            *(float *)(p + 0x14) = posy;
            f = *(float *)(src + 0x30);
            *(unsigned int *)(p + 0x1C) = 0;
            *(float *)(p + 0x24) = h;
            *(float *)(p + 0x28) = f;
            *(void **)p = vtable;
        }
        break;
    }
    case 3: {
        float radius = lbl_80562AC4 * *(float *)(src + 0x2C);
        *(float *)(self + 0x240) = radius;
        *(unsigned int *)(self + 0x23C) = 0x53504852;
        resource = *(void **)(self + 0x244);
        if (resource) {
            fn_8019F564(resource, self + 0x3C, (float *)&sp8, self,
                        *(float *)(src + 0x14), *(float *)(src + 0x18),
                        lbl_80562AAC, radius, radius, radius);
        }
        break;
    }
    default:
        Abend_Panic(lbl_8033837C, mode);
        break;
    }

    resource = *(void **)(self + 0x244);
    {
        struct Resource {
            virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
            virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
            virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
            virtual void m12(); virtual void m13();
            virtual void update(int);
            virtual void m14(); virtual void m15();
        };
        ((Resource *)resource)->update(*(int *)(src + 0x1C));
    }
    self[0x1E9] = src[0x20];
    *(int *)(self + 0x24) = *(int *)(self + 0x28);
}
#pragma pop
#pragma cplusplus reset
extern float PSVECDotProduct(const void *, const void *);
extern void PSVECCrossProduct(const void *, const void *, float *);
extern float PSVECSquareDistance(const void *, const void *);
extern void updateNodeTransform(void *);
extern void fn_8017A57C(void *);
extern void setSoeventInstanceActive(void *, int);
extern float lbl_80562AAC, lbl_80562AB8, lbl_80562ABC, lbl_80562AC8, lbl_80562ACC, lbl_80562AD0, lbl_80562AD4;
#pragma push
#pragma processor 750
#pragma opt_common_subs off
void fn_801D4598(void *arg0, float farg0)
{
  char *p = (char *) arg0;
  float sp8[3];
  float dot;
  float scale;
  void *other;
  dot = PSVECDotProduct(p + 0x54, p + 0x20C);
  if (((farg0 < ((*((float *) (p + 0x224))) + (*((float *) (p + 0x234))))) || (dot < lbl_80562AC8)) || (((other = *((void **) (p + 0x22C))) != 0) && (PSVECSquareDistance(((char *) other) + 0x60, p + 0x218) < ((lbl_80562AAC + (*((float *) (p + 0x240)))) * (lbl_80562AAC + (*((float *) (p + 0x240))))))))
  {
    float f5;
    float f6;
    float step;
    float f7;
    PSVECCrossProduct(p + 0x54, p + 0x20C, sp8);
    scale = dot - lbl_80562ACC;
    {
      float zero = lbl_80562AB8;
      *((float *) (p + 0x118)) = zero;
      *((float *) (p + 0x11C)) = zero;
      *((float *) (p + 0x120)) = zero;
      zero = (zero < scale) ? (zero) : (scale);
      scale = lbl_80562AD0 + zero;
    }
    scale = (lbl_80562AB8 > scale) ? (lbl_80562AB8) : (scale);
    f7 = (*((float *) (p + 0x124))) * scale;
    f6 = (*((float *) (p + 0x128))) * scale;
    f5 = (*((float *) (p + 0x12C))) * scale;
 do { step = lbl_80562AD4; *((float *) (p + 0x124)) = f7; *((float *) (p + 0x128)) = f6; *((float *) (p + 0x12C)) = f5; } while (0);
    {
      float py = *((float *) (p + 0x21C));
      float px = *((float *) (p + 0x218));
      float pz = *((float *) (p + 0x220));
      *((float *) (p + 0x124)) = f7 + (sp8[0] * step);
      *((float *) (p + 0x128)) = f6 + (sp8[1] * step);
      f5 += sp8[2] * step;
      *((float *) (p + 0x64)) = py;
      *((float *) (p + 0x60)) = px;
      *((float *) (p + 0x68)) = pz;
      *((float *) (p + 0x12C)) = f5;
    }
    updateNodeTransform(arg0);
  }
  else
  {
    resetPhobMotionState(arg0);
  }
}
#pragma pop

/* Default no-op handler: takes no inputs and reports 0 (nothing handled / failure). */
int fn_801D470C(void) { return 0; }

/* No-op/default handler: simply clears the two output values. */
void fn_801D4714(void *unused0, void *unused1, void *unused2, int *out0, int *out1) { *out1 = 0; *out0 = 0; }

/* Default handler: reports failure/unavailable by returning 0. */
int fn_801D4724(void) { return 0; }


