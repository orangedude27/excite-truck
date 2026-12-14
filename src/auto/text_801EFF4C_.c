#include "revolution/MTX/mtxtypes.h"
#pragma push
#pragma cplusplus on
extern "C" void boundedSprintf(void *, int, const char *, ...);
extern "C" int mrModelCreateFromPath(char *, int, int);
#pragma pop
extern int lbl_8055B0C8;
extern int lbl_8055B0B8;
extern int wheelmod_key_model;
extern int lbl_8055B0F8;
extern float lbl_80562F28;
extern float lbl_80562F1C;
extern float lbl_80562F18;
extern int __cntlzw(unsigned int);
// Code of main that had no source file yet: decomp.wtf gave it this one.
extern int gWheelEntryTable[64];
extern unsigned char lbl_80488798_u8[];
extern char sWheelModNotDeallocatedMsg[];
extern void Abend_Panic(const char *, ...);
extern char sWheelEntryNotFoundMsg[];
int wheelSlotOffset(int, int);
extern void drawWheelInstance(void *, int, float);
// split_file divides it into the game's real files (file_status shows its range).

typedef struct {
    unsigned int field_00;
    unsigned int field_04;
    unsigned int field_08;
    unsigned int field_0C;
    unsigned int field_10;
    unsigned int field_14;
    unsigned int field_18;
    unsigned int field_1C;
    unsigned int field_20;
    unsigned int field_24;
    unsigned int field_28;
    unsigned int field_2C;
    short field_30;
    short padding_32;
    unsigned int field_34;
    unsigned int field_38;
    float field_3C;
    unsigned char flag;
    unsigned char padding_41[3];
} Fn801F1B1CSource;

extern void fn_801F17C8(int);
/* Reset callback: reinitialize the record pool, then clear the fixed state buffer. */
void fn_801EFF4C(void *alarm) {
    fn_801F17C8(fn_801F0AA0(alarm));
}

/* Shutdown alarm: reports any leftover entries (assertWheelModsReleased), then frees
 * resources and clears the global pools (freeWheelMods). */
void fn_801EFF70(void* alarm) {
    freeWheelMods(assertWheelModsReleased(alarm));
}

#pragma scheduling invalid_target
/* Allocate a 0x4C-byte WheelInstance from the "wheel" pool and construct it for a wheel class, its car and its wheel slot (0..3). */ void createWheelObject(int wheelClass, int carIndex, int wheelIndex) {
    /* Allocate a 0x4C-byte "wheel" object and initialize it if allocation succeeds. */
    int result = operatorNew(0x4C, &lbl_8055B0B8);
    if (result != 0) {
        constructWheelInstance(result, wheelClass, carIndex, wheelIndex);
    }
}
/* WheelInstance deleting destructor: unregister the wheel and free the object
 * via the destructor with doDelete = 1 (see destroyWheelInstanceKeepAllocated for the keep-allocated form). */
void fn_801EFFF8(int wheel) {
    destroyWheelInstance(wheel, 1);
}

int destroyWheelInstance(int, int);
int initDetachedWheelInstance(int, int);
int operatorNew(int, void *);
int constructWheelInstance(int, int, int, int);
float GetPlayerSpeed(int);
float DrawList_squaredDistanceToCamera(int);
extern int lbl_8055B0B8;
void destroyWheelInstanceKeepAllocated(int wheel) {
#define KEEP_ALLOCATED -1
    /* Unregister a WheelInstance via its destructor while keeping the object allocated (doDelete = -1 is not > 0). */
    destroyWheelInstance(wheel, KEEP_ALLOCATED);
}

/* Returns the fixed 0x4C-byte size of a wheel/buffer object, used when allocating the front/rear wheel buffers ("fwheelbuf"/"rwheelbuf"). */
int fn_801F0008(void) {
    return 0x4C;
}

int fn_801F0010(int modName, int wheel) {
#define InitWheelInstance initDetachedWheelInstance
    /* Initialize a wheel instance with its mod name when one is supplied; return the instance. */
    int result = wheel;
    if (result != 0) {
        result = InitWheelInstance(result, modName);
    }
    return result;
#undef InitWheelInstance
}

extern float inchesToMeters;
extern float diameterToRadius;
extern float lbl_80562F18;
extern char sKeyTireDiameter[];
extern char sKeyRimDiameter[];
extern int sKeyWidth;
extern void *MRModel_LoadModel(void);
extern int MRModel_ReleaseResource(void *);
extern int mrModelRegisterNameOverrides(void *, int);
extern int ResourceEntry_GetName(int);
extern int memset(void *, int, unsigned int);
extern char *strncpy(char *, const char *, unsigned int);
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Enumerate entries in a model/resource list and submit a 0x2C-byte name record
 * (primary name, associated id, secondary name) for each entry accepted by the
 * provider's vtable checks. */
extern "C" void registerEntryNameOverrides(int modelName, int recordId, void *provider) {
    /* For each entry of the model resource that the provider accepts, register a
       0x2C-byte name-override record: entry name at +0x00, remap group id at +0x10,
       mapped name at +0x14. */
    class ProviderVTable {
    public:
        virtual void v0();
        virtual int acceptsEntry(int entryName);
        virtual void v4();
        virtual void *getEntryObject(int entryName);
    };
    int entryOffset;
    void *modelList;
    int index;
    int nul;
    char record[0x2c];

    modelList = MRModel_LoadModel();
    nul = 0;
    index = 0;
    entryOffset = 0;
    while (index < *(int *)modelList) {
        int entryName = ResourceEntry_GetName(*(int *)((char *)modelList + 4) + entryOffset);
        if (((ProviderVTable *)provider)->acceptsEntry(entryName)) {
            void *entryObject = ((ProviderVTable *)provider)->getEntryObject(entryName);
            memset(record, 0, 0x2c);
            strncpy(record, (char *)entryName, 0x10);
            record[0xf] = nul;
            strncpy(record + 0x14, (char *)entryObject, 0x10);
            record[0x23] = nul;
            *(int *)(record + 0x10) = recordId;
            mrModelRegisterNameOverrides(record, 1);
        }
        entryOffset += 0x10;
        index++;
    }
    MRModel_ReleaseResource(modelList);
}
extern "C" int sprintf(char *, const char *, ...);
extern "C" int sscanf(const char *, const char *, ...);
extern "C" char *strchr(const char *, int);
extern int lbl_8055B0D0;
extern float lbl_80562F1C;
extern char lbl_8033A420[];

#pragma scheduling invalid_target
extern "C" void readWheelModDimensions(void *wheel, void *dimensionsSource) {
    /* The "dimensions" sub-resource of a wheel class's .val file: getFloat reads
     * one float value by key name. */
    class WheelDimensions {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual float getFloat(int key);
    };
    float value;
    WheelDimensions *dimensions = (WheelDimensions *)dimensionsSource;

    /* Read tire_diameter, rim_diameter and width (inches) via getFloat, convert to
     * metres and store into the wheel record: tire radius at 0x18, rim radius at
     * 0x1C, width at 0x20, and 1.0 at 0x24. */
    value = dimensions->getFloat((int)&sKeyTireDiameter) * inchesToMeters;
    *(float *)((char *)wheel + 0x18) = value * diameterToRadius;
    value = dimensions->getFloat((int)&sKeyRimDiameter) * inchesToMeters;
    *(float *)((char *)wheel + 0x1C) = value * diameterToRadius;
    value = dimensions->getFloat((int)&sKeyWidth) * inchesToMeters;
    *(float *)((char *)wheel + 0x24) = lbl_80562F18;
    *(float *)((char *)wheel + 0x20) = value;
}

/* --- wheel mod LOD table -------------------------------------------------
 * A "detached wheel" record (0x138 bytes, looked up by name in getOrCreateWheelMod)
 * keeps up to 8 level-of-detail entries at 0x28 and how many it found at 0xE8.
 * initWheelMod loads a record out of a .mod resource; readWheelModLods below reads
 * its lod0..lod7 parameters, each written "<distance> <flag>" ("12.5 y").
 * loadWheelModels then loads the two remap models of every entry and selectWheelLodIndex
 * picks the entry whose squared distance the camera has not reached yet.
 * Names and formats the game keeps in .sdata/.data:
 */
#define wheelmod_lod_name_fmt lbl_8055B0C8  /* .sdata: "lod%d" */
#define wheelmod_lod_value_fmt lbl_8055B0D0 /* .sdata: "%f %s" */
#define wheelmod_bad_lod_msg lbl_8033A420   /* .data: "wheelmod: bad lod entry in %s: %s" */
#define WHEELMOD_MAX_LODS 8                 /* lod0 .. lod7 */

#define WHEELMOD_SIDES 2 /* a wheel has one model per side, "L" and "R" */

typedef struct WheelModLod {
    /* 0x00 */ int slowRemap[WHEELMOD_SIDES]; /* slow_remap models, "<base><lod>L/R.mod" */
    /* 0x08 */ int fastRemap[WHEELMOD_SIDES]; /* fast_remap models, same names, fast group */
    /* 0x10 */ float distSq;          /* distance^2 at which this LOD takes over */
    /* 0x14 */ unsigned char yesFlag; /* the entry's flag word held a 'y' */
    /* 0x15 */ unsigned char pad15[3];
} WheelModLod;

typedef struct WheelMod {
    /* 0x00 */ char name[0x10];       /* the wheel's name, getOrCreateWheelMod's key */
    /* 0x10 */ int slowRemapGroup;    /* model group of the slow_remap models */
    /* 0x14 */ int fastRemapGroup;    /* model group of the fast_remap models */
    /* 0x18 */ float tireRadius;      /* "tire_diameter" in inches, halved into metres */
    /* 0x1C */ float rimRadius;       /* "rim_diameter", likewise */
    /* 0x20 */ float width;           /* "width" in metres; 0 leaves the model unscaled */
    /* 0x24 */ float modelScale;      /* width over the first model's X extent, else 1.0 */
    /* 0x28 */ WheelModLod lods[WHEELMOD_MAX_LODS];
    /* 0xE8 */ int lodCount;          /* how many lod%d entries were found */
} WheelMod;

/* The shadow LOD model table at 0xEC of a detached-wheel record: the models
 * loadWheelLodTable loads, each with its squared switch distance. */
typedef struct WheelModLodEntry {
    /* 0x00 */ int model;   /* the loaded "<value><lod>.mod" */
    /* 0x04 */ float distSq; /* squared distance at which this LOD takes over */
} WheelModLodEntry;

typedef struct WheelLodTable {
    /* 0x00 */ WheelModLodEntry lods[WHEELMOD_MAX_LODS];
    /* 0x40 */ int count;    /* how many lods were found */
    /* 0x44 */ float dist;   /* the resource's "dist" value */
    /* 0x48 */ float rangeSq; /* the resource's "range" value (default 500) squared */
} WheelLodTable;

/* A whole detached-wheel record (0x138 bytes); wheelModTable is an array of these. */
typedef struct WheelModRecord {
    /* 0x00 */ WheelMod mod;
    /* 0xEC */ WheelLodTable shadowLods;
} WheelModRecord;

/* One wheel of a car, as the module above attaches it (0x4C bytes, createWheelObject
 * allocates them).  constructWheelInstance and initDetachedWheelInstance fill one in for a car's wheel
 * slot, registerWheelEntry registers it in the (car, wheel) table gWheelEntryTable, and
 * fn_801F0F78 writes its world matrix and spin angle every frame; drawWheelInstance
 * below hands the model to the model manager. */
typedef struct WheelInstance {
    /* 0x00 */ WheelMod *mod;            /* the wheel record, looked up by name */
    /* 0x04 */ unsigned int state;       /* draw state 0..2 (3 hides the wheel), |0x10 once the wheel turns fast enough for the fast_remap models */
    /* 0x08 */ int carIndex;             /* the car this wheel hangs off */
    /* 0x0C */ int wheelIndex;           /* its wheel slot 0..3; 1 and 3 are mirrored, so their roll runs backwards */
    /* 0x10 */ int side;                 /* which side's model to draw, a WHEELMOD_SIDES index */
    /* 0x14 */ unsigned char notRegistered; /* initDetachedWheelInstance leaves the wheel out of the table */
    /* 0x15 */ unsigned char pad15[3];
    /* 0x18 */ float matrix[12];         /* 3x3 rotation then the translation, as the model manager takes them */
    /* 0x48 */ float spinAngle;          /* radians to roll the model by */
} WheelInstance;

#define WHEEL_STATE_HIDDEN 3 /* WheelInstance::state value that hides the wheel entirely */

#define WHEEL_STATE_HIDDEN 3 /* WheelInstance::state value that hides the wheel entirely */

/* Two matrix words copied at a time; the wheel matrix is copied in these pairs. */
typedef struct MatrixPair {
    int lo;
    int hi;
} MatrixPair;

#pragma push
#pragma processor 750
/* Read a wheel mod's level-of-detail table: lod0..lod7 of the .mod resource each
 * hold "<distance> <flag>", stored as the squared switch distance and whether the
 * flag word said 'y'.  The record gets the number of entries it found; a malformed
 * entry is fatal (Abend_Panic reports it and exits), and the first missing lod ends
 * the table. */
/* Parse the wheel mod's lod0..lod7 entries into the WheelMod LOD table, recording each squared switch distance and flag, stopping at the first missing entry. */ extern "C" void readWheelModLods(void *arg0, void *arg1, char *modName) {
    class ModResource {
    public:
        virtual void v0();
        virtual int has(const char *name);
        virtual void v2();
        virtual const char *find(const char *name);
    };

    WheelMod *mod = (WheelMod *)arg0;
    WheelModLod *lod = mod->lods;
    int count;
    ModResource *res = (ModResource *)arg1;
    float zero = lbl_80562F1C;

    for (count = 0; count < WHEELMOD_MAX_LODS; count++, lod++) {
        char lodName[32];
        sprintf(lodName, (const char *)&wheelmod_lod_name_fmt, count);

        if (!res->has(lodName)) {
            break;
        }

        float dist = zero;
        char flagWord[32] = "n";

        if (sscanf(res->find(lodName), (const char *)&wheelmod_lod_value_fmt, &dist, flagWord) != 2) {
            Abend_Panic(wheelmod_bad_lod_msg, modName, res->find(lodName));
        }

        lod->distSq = dist * dist;
        lod->yesFlag = (strchr(flagWord, 'y') != 0);
    }

    mod->lodCount = count;
}
#pragma pop

extern "C" int sprintf(char *, const char *, ...);
extern "C" int sscanf(const char *, const char *, ...);
extern "C" char *strchr(const char *, int);
extern int lbl_8055B0D0;
extern float lbl_80562F1C;
extern char lbl_8033A420[];

extern int lbl_8055B0E0;
extern int lbl_8055B0E8;
extern int lbl_80562F20;
extern int lbl_80562F24;
__declspec(section ".data") extern float s_floatEpsilon;
extern char lbl_8033A3F0[];
/* Names loadWheelModels reads.  The pool behind `strings` is the "detached wheel." block in
 * .data; the formats and keys below are fixed offsets into it, so they expand to exactly
 * the address arithmetic the function does (rename_symbol cannot name game symbols). */
#define wheelmod_string_pool lbl_8033A3F0
#define wheelmod_fmt_lod_side (strings + 0x54) /* "%s%d%s.mod" -> "wheel0L.mod" */
#define wheelmod_fmt_lod (strings + 0x60)      /* "%s%d.mod"   -> "wheel0.mod"  */
#define wheelmod_fmt_one_side (strings + 0x6C) /* "%s1%s.mod"  -> "wheel1L.mod" */
#define wheelmod_key_slow_remap (strings + 0x78) /* "slow_remap": list of models to remap */
#define wheelmod_key_fast_remap (strings + 0x84) /* "fast_remap" */
#define wheelmod_base_key lbl_8055B0E0    /* .sdata: "base", the resource's name-stem value */
#define wheelmod_fmt_one lbl_8055B0E8     /* .sdata: "%s1.mod"   -> "wheel1.mod"  */
#define wheelmod_label_left ((const char *)lbl_80562F20)  /* .sdata2: pointer to "L" */
#define wheelmod_label_right ((const char *)lbl_80562F24) /* .sdata2: pointer to "R" */
#define wheelmod_zero s_floatEpsilon        /* 0.0f */
#define WHEELMOD_LOD_SLOW_SLOT 0x28       /* &((WheelMod *)0)->lods[side].slowRemap[0] */
#define WHEELMOD_LOD_FAST_SLOT 0x30       /* ... .fastRemap[0]; the LOD table starts at 0x28 */
extern "C" int sprintf(char *, const char *, ...);
extern "C" int fn_8012C33C(char *);
extern "C" int mrModelCreateFromPath(char *, int, int);
extern "C" void MRModel_GetBoundingBoxArray(int, float *);
extern double fabs(double);
extern "C" double __fabs(double);
/* Load each LOD's left/right slow and fast remap models for a wheel, with LOD-0 fallbacks, then scale the models to the wheel width. */ extern "C" void loadWheelModels(void *arg0, void *arg1) {
    class WheelModResource {
    public:
        virtual void unused0();
        virtual void unused1();
        virtual void unused2();
        virtual const char *find(const char *name); /* 0x14: a string value of the resource */
        virtual void unused4();
        virtual void unused5();
        virtual void unused6();
        virtual void unused7();
        virtual void unused8();
        virtual void unused9();
        virtual void unused10();
        virtual void unused11();
        virtual void unused12();
        virtual void unused13();
        virtual void unused14();
        virtual void unused15();
        virtual void unused16();
        virtual void unused17();
        virtual void unused18();
        virtual void unused19();
        virtual void unused20();
        virtual void *lookup(const char *name); /* 0x5C: a sub-resource, or 0 when absent */
    };

    const char *strings = wheelmod_string_pool;
    char *record;
    const char **pLabel;
    char *slot;
    const char *baseName;
    int borrowed;
    int lodIndex;
    int side;
    char name[0x40];
    float bbox[6]; /* the model's bounding box: min xyz, then max xyz */
    const char *labels[WHEELMOD_SIDES];

    /* every model of this wheel is named after the resource's "base" value */
    baseName = ((WheelModResource *)arg1)->find((const char *)&wheelmod_base_key);
    record = (char *)arg0;
    borrowed = 0;

    for (lodIndex = 0; lodIndex < ((WheelMod *)arg0)->lodCount; record += 0x18, lodIndex++) {
        slot = record;
        pLabel = labels;

        for (side = 0; side < WHEELMOD_SIDES; side++, pLabel++, slot += 4) {
            labels[0] = wheelmod_label_left;
            labels[1] = wheelmod_label_right;
            sprintf(name, wheelmod_fmt_lod_side, baseName, lodIndex, *pLabel);

            if (!fn_8012C33C(name)) {
                sprintf(name, wheelmod_fmt_lod, baseName, lodIndex);
            }

            /* the first LOD may fall back to the second one's models, "<base>1<L|R>.mod" */
            if (!fn_8012C33C(name) && lodIndex == 0) {
                sprintf(name, wheelmod_fmt_one_side, baseName, *pLabel);
                if (!fn_8012C33C(name)) {
                    sprintf(name, (const char *)&wheelmod_fmt_one, baseName);
                }
                borrowed = 1;
            }

            /* remap the name in place; LOD 1 must not remap what LOD 0 already remapped */
            if (lodIndex != 1 || !borrowed) {
                if (((WheelModResource *)arg1)->lookup(wheelmod_key_slow_remap)) {
                    registerEntryNameOverrides((int)name, ((WheelMod *)arg0)->slowRemapGroup, ((WheelModResource *)arg1)->lookup(wheelmod_key_slow_remap));
                }
                if (((WheelModResource *)arg1)->lookup(wheelmod_key_fast_remap)) {
                    registerEntryNameOverrides((int)name, ((WheelMod *)arg0)->fastRemapGroup, ((WheelModResource *)arg1)->lookup(wheelmod_key_fast_remap));
                }
            }

            /* slot walks this LOD's handles: the LOD table starts at 0x28 in the record,
             * its fast_remap models 8 bytes behind the slow_remap ones. */
            *(int *)(slot + WHEELMOD_LOD_SLOW_SLOT) = mrModelCreateFromPath(name, ((WheelMod *)arg0)->slowRemapGroup, 0);
            *(int *)(slot + WHEELMOD_LOD_FAST_SLOT) = mrModelCreateFromPath(name, ((WheelMod *)arg0)->fastRemapGroup, 0);
        }
    }

    /* scale the models so that the first one is as wide as the wheel's "width" */
    if (!((float)__fabs(((WheelMod *)arg0)->width) <= wheelmod_zero)) {
        MRModel_GetBoundingBoxArray(((WheelMod *)arg0)->lods[0].slowRemap[0], bbox);
        ((WheelMod *)arg0)->modelScale = ((WheelMod *)arg0)->width / (bbox[1] - bbox[0]);
    }
}

extern void boundedSprintf(void *, int, const char *, ...);
extern "C" void boundedSprintf(void *, int, const char *, ...);
#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
#pragma cplusplus on
/* Reads the wheel's optional level-of-detail model table from the resource found
 * under the "detached wheel" key.  When that key has a value, up to eight models
 * named "<value><lod>.mod" are loaded in order (the first missing one ends the
 * table); each LOD's switch distance is read from the "lod%d" value and stored as
 * its square.  value44 is the resource's "dist" and value48 the "range" value
 * (default 500) squared.  Without the key, a single entry loads the "<value>.mod"
 * model at distance zero.  The table is stored at WheelMod+0xEC. */
/* Load the wheel's LOD model table from the "detached wheel" resource: up to eight models "<value><lod>.mod", each with its squared switch distance. */ extern "C" void loadWheelLodTable(void *arg0, void *arg1) {
    class WheelLodResource {
    public:
        virtual void unused0();
        virtual int has(const char *name);
        virtual void unused2();
        virtual char *find(const char *name);
        virtual void unused4();
        virtual void unused5();
        virtual void unused6();
        virtual float getValue(const char *name);
        virtual float getValueWithDefault(const char *name, float def);
    };
    WheelLodTable *table = (WheelLodTable *)arg0;
    char *strings = lbl_8033A3F0;
    char model[0x40];
    char lodValue[0x20];
    float value;
    const char *key;

    if (((WheelLodResource *)arg1)->has(strings + 0x90)) {
        char *valueName = ((WheelLodResource *)arg1)->find(strings + 0x90);
        for (table->count = 0; table->count < WHEELMOD_MAX_LODS; table->count++) {
            boundedSprintf(model, 0x40, strings + 0x60, valueName, table->count + 1);
            boundedSprintf(lodValue, 0x20, (char *)&lbl_8055B0C8, table->count);
            if (!fn_8012C33C(model)) break;
            table->lods[table->count].model = mrModelCreateFromPath(model, 0, 0);
            value = ((WheelLodResource *)arg1)->getValue(lodValue);
            table->lods[table->count].distSq = value * value;
        }
        table->dist = ((WheelLodResource *)arg1)->getValue(strings + 0x9C);
        value = ((WheelLodResource *)arg1)->getValueWithDefault(strings + 0xA8, 500.0f);
        table->rangeSq = value * value;
    } else {
        int model;
        float distSq;
        int count;
        model = mrModelCreateFromPath(((WheelLodResource *)arg1)->find((char *)&wheelmod_key_model), 0, 0);
        distSq = 0.0f;
        count = 1;
        table->lods[0].model = model;
        table->lods[0].distSq = distSq;
        table->count = count;
        key = (const char *)&lbl_8055B0F8;
        table->dist = ((WheelLodResource *)arg1)->getValue(key);
    }
}
#pragma pop

#pragma push
#pragma dont_inline on
#pragma cplusplus on
extern int wheelmod_val_file_fmt;
extern int wheelmod_key_lod;
extern int wheelmod_key_model;
extern int wheelmod_key_shadow;
extern char wheelmod_invalid_class_msg[];
extern char wheelmod_key_dimensions[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" int fn_8012C33C(char *);
extern "C" void *getValueFile(void *);
extern "C" void releaseValueFile(void *);
extern "C" void readWheelModLods(void *, void *, char *);
extern "C" void loadWheelLodTable(void *, void *);
extern "C" void initWheelMod(int, const char *);
extern "C" void initWheelMod(int wheel, const char *className) {
    /* The parsed "<class>.val" file: sub-resource lookup and key tests. */
    class WheelClassResource {
    public:
        virtual void *lookup(const char *name); /* 0x08: a sub-resource, or 0 when absent */
        virtual void unused();
        virtual int has(const char *name);      /* 0x10: whether the file holds the key */
    };

    char nameBuffer[0x20];
    WheelClassResource *resource;
    /* Initialize a detached-wheel record from a wheel class: copy the name, require
     * "<class>.val", then fill in dimensions, the lod table, the models and the
     * optional "shadow" LOD table (its entry count is zeroed when the key is absent). */
    strncpy((char *)wheel, className, 0x10);
    *(char *)(wheel + 0xF) = 0;
    sprintf(nameBuffer, (const char *)&wheelmod_val_file_fmt, className);
    if (fn_8012C33C(nameBuffer) == 0) {
        Abend_Panic(wheelmod_invalid_class_msg, className);
    }
    resource = (WheelClassResource *)getValueFile(nameBuffer);
    readWheelModDimensions((void *)wheel, resource->lookup(wheelmod_key_dimensions));
    readWheelModLods((void *)wheel, resource->lookup((const char *)&wheelmod_key_lod), nameBuffer);
    ((void (*)(void *, void *))loadWheelModels)((void *)wheel, resource->lookup((const char *)&wheelmod_key_model));
    if (resource->has((const char *)&wheelmod_key_shadow) != 0) {
        loadWheelLodTable((char *)wheel + 0xEC, resource->lookup((const char *)&wheelmod_key_shadow));
    } else {
        *(int *)(wheel + 0x12C) = 0; /* the shadow table's count, at 0xEC + 0x40 */
    }
    releaseValueFile(resource);
}
#pragma pop

#pragma pop
extern float inchesToMeters;
extern float diameterToRadius;
extern float lbl_80562F18;
extern int sKeyWidth;
extern int wheelModTable;
extern int wheelModCount;
int stricmp(const char *, const char *);
void initWheelMod(int, const char *);
#pragma scheduling invalid_target
/* Find a detached wheel mod by name in wheelModTable; append and initWheelMod a new record if none matches. */ int getOrCreateWheelMod(const char *name) {
    int entryOffset = 0;
    int foundIndex = 0;
    /* Look up a wheel mod by name in the detached wheel table; create and initialize if missing. */
    while (foundIndex < wheelModCount) {
        if (stricmp((const char *)(wheelModTable + entryOffset), name) == 0) {
            return wheelModTable + foundIndex * 0x138;
        }
        entryOffset += 0x138;
        foundIndex++;
    }
    {
        int newIndex = wheelModCount;
        int record = wheelModTable + newIndex * 0x138;
        wheelModCount = newIndex + 1;
        initWheelMod(record, name);
        return record;
    }
}
#pragma scheduling on
extern int operatorNewArray(int, void *);
extern char lbl_8033A4D4[];
extern float lbl_80562F2C;
#pragma scheduling on
int fn_801F0AA0(void)
{
  int *p;
  int off1;
  int off2;
  int count;
  int i;
  float value;
  wheelModTable = fn_8012850C(0x9C0, lbl_8033A4D4);
  wheelModCount = 0;
  value = lbl_80562F2C;
  off1 = 0;
  for (i = 0; i < 4; i++)
  {
    count = i * 2;
    if (1)
    {
      p = (int *) (wheelModTable + off1);
      *((char *) p) = 0;
      off2 = off1; off2 += 0x138;
      p[5] = count + 1;
      p[4] = count;
      p[10] = -1;
      p[12] = -1;
      p[11] = -1;
      p[13] = -1;
      *((float *) (((char *) p) + 0x38)) = value;
      *((char *) (((char *) p) + 0x3C)) = 0;
      p[16] = -1;
      p[18] = -1;
      p[17] = -1;
      p[19] = -1;
      *((float *) (((char *) p) + 0x50)) = value;
      *((char *) (((char *) p) + 0x54)) = 0;
      p[22] = -1;
      p[24] = -1;
      p[23] = -1;
      p[25] = -1;
      *((float *) (((char *) p) + 0x68)) = value;
      if (1)
      {
        *((char *) (((char *) p) + 0x6C)) = 0;
        p[28] = -1;
        p[30] = -1;
        p[29] = -1;
        p[31] = -1;
        *((float *) (((char *) p) + 0x80)) = value;
        *((char *) (((char *) p) + 0x84)) = 0;
        p[34] = -1;
        p[36] = -1;
        p[35] = -1;
        p[37] = -1;
        *((float *) (((char *) p) + 0x98)) = value;
        *((char *) (((char *) p) + 0x9C)) = 0;
        p[40] = -1;
        p[42] = -1;
        p[41] = -1;
        p[43] = -1;
        *((float *) (((char *) p) + 0xB0)) = value;
        *((char *) (((char *) p) + 0xB4)) = 0;
        p[46] = -1;
        p[48] = -1;
        p[47] = -1;
        p[49] = -1;
        *((float *) (((char *) p) + 0xC8)) = value;
        *((char *) (((char *) p) + 0xCC)) = 0;
        p[52] = -1;
        p[54] = -1;
        p[53] = -1;
        p[55] = -1;
        *((float *) (((char *) p) + 0xE0)) = value;
        *((char *) (((char *) p) + 0xE4)) = 0;
        p[58] = 0;
        p[75] = 0;
        *((char *) (p = (int *) (wheelModTable + off2))) = 0;
        off1 = off2 + 0x138;
        p[4] = count + 2;
        p[12] = -1;
        p[11] = -1;
        p[13] = -1;
        p[5] = count + 3;
        p[10] = -1;
        *((float *) (((char *) p) + 0x38)) = value;
        *((char *) (((char *) p) + 0x3C)) = 0;
        p[16] = -1;
        p[18] = -1;
        p[17] = -1;
        p[19] = (-1) & 0xFFu;
        *((float *) (((char *) p) + 0x50)) = value;
        *((char *) (((char *) p) + 0x54)) = 0;
        p[22] = -1;
        p[24] = (-1) & 0xFF;
        p[23] = -1;
        p[25] = -1;
        *((float *) (((char *) p) + 0x68)) = value;
        *((char *) (((char *) p) + 0x6C)) = 0;
        p[28] = -1;
        p[30] = (-1) & 0xFFu;
        p[29] = -1;
        p[31] = -1;
        *((float *) (((char *) p) + 0x80)) = value;
        *((char *) (((char *) p) + 0x84)) = 0;
        p[34] = -1;
        p[36] = -1;
        p[35] = -1;
        p[37] = -1;
        *((float *) (((char *) p) + 0x98)) = value;
        *((char *) (((char *) p) + 0x9C)) = 0;
        p[40] = -1;
        p[42] = -1;
        p[41] = -1;
        p[43] = -1;
        *((float *) (((char *) p) + 0xB0)) = value;
        *((char *) (((char *) p) + 0xB4)) = 0;
        p[46] = -1;
        p[48] = (-1) & 0xFF;
      }
      p[47] = -1;
      p[49] = -1;
      *((float *) (((char *) p) + 0xC8)) = value;
      *((char *) (((char *) p) + 0xCC)) = 0;
      p[52] = -1;
      p[54] = -1;
    }
    p[53] = -1;
    p[55] = -1;
    *((float *) (((char *) p) + 0xE0)) = value;
    *((char *) (((char *) p) + 0xE4)) = 0;
    p[58] = 0;
    p[75] = 0;
  }

  return (int) p;
}
int freeNewArrayBlock(int);
void MRModel_ReleaseModel(int);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Release every model held by the detached-wheel records and free the record table. */
int freeWheelMods(int unused) {
    int i, j, k, l;
    for (i = 0; i < wheelModCount; i++) {
        WheelModLod *lod = ((WheelModRecord *)wheelModTable)[i].mod.lods;
        for (j = 0; j < ((WheelModRecord *)wheelModTable)[i].mod.lodCount; j++) {
            for (k = 0; k < WHEELMOD_SIDES; k++) {
                if (lod[j].slowRemap[k] != -1) {
                    MRModel_ReleaseModel(lod[j].slowRemap[k]);
                }
                if (lod[j].fastRemap[k] != -1) {
                    MRModel_ReleaseModel(lod[j].fastRemap[k]);
                }
            }
        }
        for (l = 0; l < ((WheelModRecord *)wheelModTable)[i].shadowLods.count; l++) {
            MRModel_ReleaseModel(((WheelModRecord *)wheelModTable)[i].shadowLods.lods[l].model);
        }
    }
    freeNewArrayBlock(wheelModTable);
    wheelModTable = 0;
    wheelModCount = 0;
}
#pragma pop
int getOrCreateWheelMod(const char *);
void registerWheelEntry(void *);
#pragma dont_inline on
int constructWheelInstance(int arg0, int arg1, int arg2, int arg3) {
    int result = getOrCreateWheelMod((const char *)arg1);
    *(int *)(arg0 + 4) = 0;
    *(int *)(arg0 + 0) = result;
    *(int *)(arg0 + 8) = arg2;
    *(int *)(arg0 + 0xC) = arg3;
    if ((arg3 == 0) || (arg3 == 2)) {
        float z = lbl_80562F1C;
        float one = lbl_80562F18;
        *(int *)(arg0 + 0x10) = (unsigned int)__cntlzw(1) >> 5;
        *(unsigned char *)(arg0 + 0x14) = 0;
        *(float *)(arg0 + 0x18) = one;
        *(float *)(arg0 + 0x1C) = z;
        *(float *)(arg0 + 0x20) = z;
        *(float *)(arg0 + 0x24) = z;
        *(float *)(arg0 + 0x28) = one;
        *(float *)(arg0 + 0x2C) = z;
        *(float *)(arg0 + 0x30) = z;
        *(float *)(arg0 + 0x34) = z;
        *(float *)(arg0 + 0x38) = one;
        *(float *)(arg0 + 0x3C) = z;
        *(float *)(arg0 + 0x40) = z;
        *(float *)(arg0 + 0x44) = z;
        registerWheelEntry((void *)arg0);
    }
    return arg0;
}
extern float lbl_80562F1C;
#pragma dont_inline on
int initDetachedWheelInstance(int arg0, int arg1) {
    /* Fill in a wheel that belongs to no car slot (the front/rear wheel buffers):
     * look its mod up by name, mark the instance unregistered so it never enters
     * the (car, wheel) table, and give it an identity matrix. */
    WheelInstance *wheel = (WheelInstance *)arg0;
    int mod = getOrCreateWheelMod((const char *)arg1);
    float zero = lbl_80562F1C;
    float one = lbl_80562F18;

    wheel->mod = (WheelMod *)mod;
    wheel->state = 0;
    wheel->carIndex = -1;
    wheel->wheelIndex = -1;
    wheel->side = 0;
    wheel->notRegistered = 1;
    wheel->matrix[0] = one;
    wheel->matrix[1] = zero;
    wheel->matrix[2] = zero;
    wheel->matrix[3] = zero;
    wheel->matrix[4] = one;
    wheel->matrix[5] = zero;
    wheel->matrix[6] = zero;
    wheel->matrix[7] = zero;
    wheel->matrix[8] = one;
    wheel->matrix[9] = zero;
    wheel->matrix[10] = zero;
    wheel->matrix[11] = zero;
    return arg0;
}
/* Destroy a WheelInstance: unregister it from the wheel slot table if still registered, then free it when doDelete > 0; returns the instance pointer. */ int destroyWheelInstance(int wheelInstance, int doDelete) {
    /* Destroy a WheelInstance: unregister it from the wheel slot table if
     * still registered (notRegistered == 0), then free the object when
     * doDelete > 0 (mode 3 via fn_80128668). Returns the instance pointer. */
    WheelInstance *wheel = (WheelInstance *)wheelInstance;

    if (wheel != 0) {
        if (wheel->notRegistered == 0) unregisterWheelEntry();
        if (doDelete > 0) fn_80128668(wheelInstance);
    }
    return wheelInstance;
}

extern float lbl_80562F30;
extern float lbl_80562F34;
float GetWheelTireRadius(void **);
void buildEulerRotationMatrix();
void mat33Mul(void *, void *, void *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_common_subs off
void fn_801F0F78(const void *arg0, const void *arg1, const void *arg2, float scale)
{
  int flags = *((int *) (((char *) arg1) + 0x60));
  float matrix[9];
  float matrix2[9];
  union 
  {
    Vec v;
    unsigned int w[3];
  } point;
  Vec angles;
  Vec angles2;
  float *m = (float *) arg2;
  float x;
  float __repair_phase_x;
  float y;
  float z;
  float a;
  float b;
  float c;
  float d;
  float e;
  float f;
  float h;
  float g;
  float i;
  unsigned int w8;
  unsigned int w7;
  unsigned int w6;
  unsigned int w5;
  unsigned int w4;
  unsigned int w3;
  unsigned int w2;
  unsigned int w1;
  unsigned int w0;
  int mode;
  if (flags & 8)
  {
    *((int *) (((char *) ((0, arg0))) + 4)) = 3;
    return;
  }
  if (flags & 2)
  {
    *((int *) (((char *) arg0) + 4)) = 2;
  }
  else
    if (flags & 4)
  {
    *((int *) (((char *) arg0) + 4)) = 1;
  }
  else
  {
    *((int *) (((char *) arg0) + 4)) = 0;
  }
  if ((*((float *) (0x30 + ((char *) arg1)))) > lbl_80562F30)
  {
    *((int *) (((char *) arg0) + 4)) |= 0x10;
  }
  point.v = *((Vec *) arg1);
  x = GetWheelTireRadius((void **) arg0);
  y = point.v.y;
  z = *((float *) (((char *) arg1) + 0x34));
  point.v.y = y + x;
  *((float *) (((char *) arg0) + 0x48)) = z;
  mode = *((int *) (((char *) arg0) + 0xc));
  mode = (mode == 0) || (mode == 2);
  if ((((char *) arg0) + 0x3c) == ((char *) (&point)))
  {
    float temp;
    temp = m[3];
    y = point.v.y;
    x = point.v.x;
    z = point.v.z;
    d = y * temp;
    e = y * m[4];
    a = x * m[0];
    b = x * m[1];
    c = x * m[2];
    f = y * m[5];
    g = z * m[6];
    h = z * m[7];
    i = z * m[8];
    ((Vec *) (((char *) arg0) + 0x3c))->y = h + (b + e);
    ((Vec *) (((char *) arg0) + 0x3c))->x = g + (a + d);
    ((Vec *) (((char *) arg0) + 0x3c))->z = i + (c + f);
  }
  else
  {
    ((Vec *) (((char *) arg0) + 0x3c))->x = (point.v.z * m[6]) + ((point.v.y * m[3]) + (point.v.x * m[0]));
    ((Vec *) (((char *) arg0) + 0x3c))->y = (point.v.z * m[7]) + ((point.v.y * m[4]) + (m[1] * point.v.x));
    ((Vec *) (((char *) arg0) + 0x3c))->z = (m[8] * point.v.z) + ((point.v.y * m[5]) + (point.v.x * m[2]));
  }
  __repair_phase_x = ((Vec *) (((char *) arg0) + 0x3c))->x + m[9];
  y = ((Vec *) (((char *) arg0) + 0x3c))->y + m[10];
  w0 = ((unsigned int *) m)[0];
  w1 = ((unsigned int *) m)[1];
  w2 = ((unsigned int *) m)[2];
  w3 = ((unsigned int *) m)[3];
  w4 = ((unsigned int *) m)[4];
  w5 = ((unsigned int *) m)[5];
  w6 = ((unsigned int *) m)[6];
  w7 = ((unsigned int *) m)[7];
  w8 = ((unsigned int *) m)[8];
  ((Vec *) (((char *) arg0) + 0x3c))->x = __repair_phase_x;
  z = ((Vec *) (((char *) arg0) + 0x3c))->z + m[11];
  ((Vec *) (((char *) arg0) + 0x3c))->y = y;
  ((Vec *) (((char *) arg0) + 0x3c))->z = z;
  ((unsigned int *) (((char *) arg0) + 0x18))[0] = w0;
  ((unsigned int *) (((char *) arg0) + 0x18))[1] = w1;
  ((unsigned int *) (((char *) arg0) + 0x18))[2] = w2;
  ((unsigned int *) (((char *) arg0) + 0x18))[3] = w3;
  ((unsigned int *) (((char *) arg0) + 0x18))[4] = w4;
  ((unsigned int *) (((char *) arg0) + 0x18))[5] = w5;
  ((unsigned int *) (((char *) arg0) + 0x18))[6] = w6;
  ((unsigned int *) (((char *) arg0) + 0x18))[7] = w7;
  ((unsigned int *) (((char *) arg0) + 0x18))[8] = w8;
  angles.y = lbl_80562F1C;
  angles.x = lbl_80562F1C;
  angles.z = *((float *) (((char *) arg1) + 0x2c));
  buildEulerRotationMatrix(matrix, (float *) (&angles));
  mat33Mul(((char *) arg0) + 0x18, matrix, ((char *) arg0) + 0x18);
  y = (*((float *) (((char *) arg1) + 0x28))) + ((mode) ? (lbl_80562F1C) : (lbl_80562F34));
  angles2.x = lbl_80562F1C;
  angles2.y = y;
  angles2.z = lbl_80562F1C;
  buildEulerRotationMatrix(matrix2, (float *) (&angles2));
  mat33Mul(((char *) arg0) + 0x18, matrix2, ((char *) arg0) + 0x18);
  if (!(((float) __fabs(scale - lbl_80562F18)) <= s_floatEpsilon))
  {
    c = (*((float *) (((char *) arg0) + 32))) * scale;
    b = (*((float *) (((char *) arg0) + 28))) * scale;
    a = (*((float *) (((char *) arg0) + 24))) * scale;
    d = (*((float *) (((char *) arg0) + 36))) * scale;
    e = (*((float *) (((char *) arg0) + 40))) * scale;
    f = (*((float *) (((char *) arg0) + 44))) * scale;
    g = (*((float *) (((char *) arg0) + 48))) * scale;
    h = (*((float *) (((char *) arg0) + 52))) * scale;
    i = (*((float *) (((char *) arg0) + 56))) * scale;
    *((float *) (((char *) arg0) + 24)) = a;
    *((float *) (((char *) arg0) + 28)) = b;
    *((float *) (((char *) arg0) + 32)) = c;
    *((float *) (((char *) arg0) + 36)) = d;
    *((float *) (((char *) arg0) + 40)) = e;
    *((float *) (((char *) arg0) + 44)) = f;
    *((float *) (((char *) arg0) + 48)) = g;
    *((float *) (((char *) arg0) + 52)) = h;
    *((float *) (((char *) arg0) + 56)) = i;
  }
}
#pragma pop
/* Draw one detached wheel instance: pick its LOD (nearest by default, or LOD 0
 * when forced) and submit it to the model manager, unless its draw state is 3. */
/* Draw one wheel instance unless its draw state hides it (3): pick its LOD (nearest by speed-scaled distance, or LOD 0 when forced) and submit it via drawWheelInstance. */ void drawWheelInstanceIfVisible(int instance, int forceNearestLod) {
    if (*(unsigned int *)(instance + 4) != 3) {
        int lodIndex;
        if (forceNearestLod != 0) lodIndex = 0;
        else lodIndex = selectWheelLodIndex(instance, instance + 0x3C);
        drawWheelInstance((void *)instance, lodIndex, *(float *)(instance + 0x48));
    }
}

/* Draw a detached wheel with its nearest (lod0) model, unless state 3 hides the wheel. */
void fn_801F1378(WheelInstance *wheel) {
    if (wheel->state != 3)
        drawWheelInstance(wheel, 0, wheel->spinAngle);
}

#pragma push
#pragma scheduling invalid_target
/* Submit the selected wheel element's model (element index at +0x10, model handle at +0x28) with the given transform and default frame flags. */ int submitSelectedWheelModel(int *object, int transform) {
    /* Submit the selected element's model with the given transform and default frame flags. */
    int frameFlags = wheelStateToModelMask(0);
    int elementIndex = *(int *)((char *)object + 0x10);
    int *elementBase = *(int **)object;
    int *element = elementBase + elementIndex;

    MRModel_SubmitInstanceAt(*(int *)((char *)element + 0x28), transform, 0, frameFlags);
}
#pragma optimization_level 3
void fn_801F13F4(int *arg0, float arg1, float arg2) {
    char *base = (char *)*(int *)arg0 + 0xEC;
    char *entry;
    int count;
    if (arg1 > *(float *)(base + 0x48)) return;
    if (*(unsigned int *)(arg0 + 1) == 3) {
        return;
    } else {
        count = *(int *)(base + 0x40) - 1;
        entry = base + count * 8;
        while (count >= 0 && arg1 < *(float *)(entry + 4)) {
            entry -= 8;
            count--;
        }
        if (count < 0) return;
        mrModelDrawIfVisible(*(int *)(base + count * 8), (char *)arg0 + 0x18, -1, *(float *)(base + 0x44) + arg2);
    }
}
void drawPartModelIfVisible(int *objectHandle, void *param) {
    /* If the object has active entries (count at +0x12C > 0), apply its model transform:
       call mrModelDrawIfVisible with the model handle at +0xEC, the given param and a -1 mask. */
    int object = *objectHandle;
    if (*(int *)(object + 0x12C) <= 0) return;
    mrModelDrawIfVisible(*(int *)(object + 0xEC), param, -1);
}

#pragma push
#pragma processor 750
void fn_801F1494(int arg0, void *arg1, short arg2) {
    short saved = arg2;
    char *table = (char *)(*(int *)arg0 + 0xEC);
    float speed = GetPlayerSpeed(-1);
    float squared = speed * speed;
    float value = DrawList_squaredDistanceToCamera((int)((char *)arg0 + 0x3C));
    char *cursor;
    int index;
    int vz, vy, vx;
    Vec vec;
    value = value * squared;
    index = *(int *)(table + 0x40) - 1;
    cursor = table + index * 8;
    while (index >= 0 && value < *(float *)(cursor + 4)) {
        cursor -= 8;
        index--;
    }
    if (value < *(float *)(table + 0x48) && index >= 0) {
        vx = *(int *)((char *)arg1 + 0x24);
        vy = *(int *)((char *)arg1 + 0x28);
        vz = *(int *)((char *)arg1 + 0x2C);
        *(int *)&vec.z = vz;
        *(int *)&vec.y = vy;
        *(int *)&vec.x = vx;
        if (fn_801EA03C(&saved, &vec)) {
            float second = *(float *)((char *)arg1 + 0x28);
            if (second > vec.y) {
                float f = *(float *)(table + 0x44) + second - vec.y;
                mrModelDrawIfVisible(*(int *)(table + index * 8), arg1, -1, f);
            }
        }
    }
}
#pragma pop
float GetWheelTireRadius(void **objHandle) {
    /* Returns the tire radius (WheelMod +0x18) of the wheel instance referenced by the handle. */
    return *(float *)((char *)*objHandle + 0x18);
}

#pragma push
#pragma processor 750
int selectWheelLodIndex(void **tablePtr, int point) {
    float speedSquared;
    float threshold;
    int entryOffset;
    unsigned long modBase;
    int lodCount;
    int index;

    /* Scale the camera's squared distance to the point by the player speed squared. */
    speedSquared = GetPlayerSpeed(-1);
    speedSquared = speedSquared * speedSquared;
    threshold = DrawList_squaredDistanceToCamera(point);
    threshold = threshold * speedSquared;

    /* Walk the wheel record's LOD table (WheelMod.lods, 0x18 bytes each, count at +0xE8)
       and return the first entry whose distSq (+0x38) the scaled distance has not reached. */
    modBase = (unsigned long)*tablePtr;
    index = 0;
    lodCount = *(int *)(modBase + 0xE8);
    entryOffset = 0;
    while (index < lodCount) {
        if (threshold < *(volatile float *)(modBase + entryOffset + 0x38))
            return index;
        entryOffset += 0x18;
        index++;
    }
    return lodCount - 1;
}

#define wheelmod_spin_forward lbl_80562F18  /* .sdata2: 1.0f, the wheels that are not mirrored */
#define wheelmod_spin_reversed lbl_80562F2C /* .sdata2: -1.0f, mirrored wheels roll the other way */
#define wheelmod_angle_zero lbl_80562F1C    /* .sdata2: 0.0f, the Euler components left alone */
#define WHEELMOD_LOD_TABLE 0x28             /* offsetof(WheelMod, lods) */
#define WHEELMOD_LOD_SPIN_FLAG 0x3C         /* WHEELMOD_LOD_TABLE + offsetof(WheelModLod, yesFlag) */

/* Draw one wheel instance: copy its world matrix, roll the model about X when
 * the LOD entry asks for it (backwards on mirrored wheels), scale to the wheel's
 * width, and submit the slow- or fast-spinning model of this side. */
void drawWheelInstance(void *instance, int lodIndex, float spinAngle) {
    WheelInstance *wheel = (WheelInstance *)instance;
    int wheelSlot = wheel->wheelIndex;
    char *lodEntry;
    WheelModLod *lod;
    int fastRemap;
    int worldMatrix[12];
    float rollMatrix[9];
    Vec rollAngles;
    unsigned int drawState;
    int forwardSpin = 1;

    if (wheelSlot != 0 && wheelSlot != 2)
        forwardSpin = 0;
    drawState = wheel->state;
    /* the record's LOD table starts 0x28 into it, so the index is scaled first */
    lodEntry = (char *)wheel->mod + lodIndex * sizeof(WheelModLod);
    lod = (WheelModLod *)(lodEntry + WHEELMOD_LOD_TABLE);
    *(MatrixPair *)&worldMatrix[0] = *(MatrixPair *)&wheel->matrix[0];
    fastRemap = (drawState >> 4) & 1;
    *(MatrixPair *)&worldMatrix[2] = *(MatrixPair *)&wheel->matrix[2];
    *(MatrixPair *)&worldMatrix[4] = *(MatrixPair *)&wheel->matrix[4];
    *(MatrixPair *)&worldMatrix[6] = *(MatrixPair *)&wheel->matrix[6];
    worldMatrix[8] = *(int *)&wheel->matrix[8];
    *(MatrixPair *)&worldMatrix[9] = *(MatrixPair *)&wheel->matrix[9];
    worldMatrix[11] = *(int *)&wheel->matrix[11];
    if (*(unsigned char *)(lodEntry + WHEELMOD_LOD_SPIN_FLAG) != 0) {
        /* the lod entry's 'y' flag: roll the model by the wheel's angle */
        float spinDirection = (forwardSpin != 0) ? wheelmod_spin_forward : wheelmod_spin_reversed;
        float rollAngle = spinAngle * spinDirection;
        float zeroAngle = wheelmod_angle_zero;
        rollAngles.x = rollAngle; rollAngles.y = zeroAngle; rollAngles.z = zeroAngle;
        buildEulerRotationMatrix(rollMatrix, &rollAngles, rollAngle);
        mat33Mul(worldMatrix, rollMatrix, worldMatrix);
    }
    {
        float wheelWidth = wheel->mod->modelScale;
        *(float *)&worldMatrix[0] *= wheelWidth; *(float *)&worldMatrix[1] *= wheelWidth; *(float *)&worldMatrix[2] *= wheelWidth;
    }
    {
        int modelIndex;
        if (fastRemap != 0) {
            int sideIndex = wheel->side;
            modelIndex = lod->fastRemap[sideIndex];
        } else {
            int sideIndex = wheel->side;
            modelIndex = lod->slowRemap[sideIndex];
        }
        MRModel_SubmitInstanceAt(modelIndex, worldMatrix, 0, wheelStateToModelMask(wheel->state));
    }
}

#pragma pop
/* Reset callback: clear all 64 wheel-module slots in the (car, wheel) entry
 * table. The alarm-derived argument passed by the caller is not used. */
void fn_801F17C8(int unused) {
    memset(gWheelEntryTable, 0, sizeof(gWheelEntryTable));
}

#pragma push
#pragma scheduling invalid_target
/* Panic if any of the 64 wheel-module slots in gWheelEntryTable are still allocated. */
/* Shutdown assertion: panic if any of the 64 wheel-entry slots is still allocated. */ int assertWheelModsReleased(void *caller) {
    int *slot = gWheelEntryTable;
    int index = 0;
    do {
        if (*slot != 0)
            Abend_Panic(sWheelModNotDeallocatedMsg);
        index++;
        slot++;
    } while (index < 0x40);
}
#pragma pop
extern int gWheelEntryTable[64];
extern char sWheelEntryDuplicateMsg[];
void Abend_Panic(const char *, ...);
int wheelSlotOffset(int, int);
#pragma push
#pragma small_data off
#pragma pop
int wheelSlotOffset();
/* Return the wheel-entry pointer held in the (car, wheel) slot table gWheelEntryTable for the current car/wheel indices. */
#pragma push
#pragma dont_inline on
int getWheelEntry(void) {
    return gWheelEntryTable[wheelSlotOffset()];
}
#pragma pop
#pragma push
#pragma use_lmw_stmw off
#pragma small_data off
/* Register a wheel entry in the (car, wheel) slot table gWheelEntryTable, panicking if the slot is already occupied. */ void registerWheelEntry(void *entry) {
    /* Register a wheel entry in the (car, wheel) slot table, warning if the slot is already occupied. */
    int slotIndex = wheelSlotOffset(*(int *)((char *)entry + 8), *(int *)((char *)entry + 0xC));

    if (gWheelEntryTable[slotIndex] != 0) {
        Abend_Panic(
            sWheelEntryDuplicateMsg,
            *(int *)((char *)entry + 8),
            *(int *)((char *)entry + 0xC));
    }

    gWheelEntryTable[slotIndex] = (int)entry;
}

#pragma push
#pragma use_lmw_stmw off
/* Unregister a wheel entry from the (car, wheel) slot table, panicking if its
 * slot is already empty, then clear the slot. */
/* Clears a wheel entry's slot table entry, panicking if the slot is already empty. */ int unregisterWheelEntry(void *entry) {
    int slotIndex = wheelSlotOffset(*(int *)((char *)entry + 8),
                                *(int *)((char *)entry + 0xC));
    if (gWheelEntryTable[slotIndex] == 0) {
        Abend_Panic(sWheelEntryNotFoundMsg,
                    *(int *)((char *)entry + 8),
                    *(int *)((char *)entry + 0xC));
    }
    gWheelEntryTable[slotIndex] = 0;
}
#pragma pop
int wheelSlotOffset(int index, int base) {
    /* Compute the address offset for an element at index in a 4-byte stride table. */
    return base + index * 4;
}

extern char sWheelModInvalidStatePanic[];
#pragma push
#pragma scheduling invalid_target
/* RealName: WheelMod_StateToModelMask. Convert a wheel's draw state into the mask
   passed to the model manager: strip the 0x10 fast-remap flag, then map states
   0/1/2 to 0x101/0x102/0x200; an unknown state is reported and yields -1. */
/* Convert a wheel's draw state into the model manager mask: strip the 0x10 fast-remap flag, then map states 0/1/2 to 0x101/0x102/0x200; an unknown state panics and yields -1. */ int wheelStateToModelMask(int wheelState) {
    int modelMask = -1;
    int state = wheelState & ~0x10;
    switch (state) {
    case 0:
        modelMask = 1;
        modelMask |= 0x100;
        break;
    case 1:
        modelMask = 2;
        modelMask |= 0x100;
        break;
    case 2:
        modelMask = 0x200;
        break;
    default:
        Abend_Panic(sWheelModInvalidStatePanic, state);
        break;
    }
    return modelMask;
}
#pragma pop
short fn_801EAC3C(void);
int initBaseObject(void);
int appendInitRecord(void *, int);
int fn_80297988(void *);
int memset(void *, int, unsigned int);
extern char gWorldObjectVTable[];
/* Construct a world object: set up base state, install the world-object vtable,
 * copy the creation record into the object stream (offset kept at +0x34),
 * clear its data block, and register it as a listener. */
void *initWorldObject(void *object, int initRecord) {
    initBaseObject();
    *(int **)object = (int *)gWorldObjectVTable;
    appendInitRecord(object, initRecord);
    memset((char *)object + 0x3C, 0, 0x44);
    *(int *)((char *)object + 0x80) = 0;
    fn_80297988(object);
    return object;
}
#pragma scheduling on
int fn_801F1A70(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668(object);
    }
    return object;
}

#pragma dont_inline on
void fn_801F1AB0(void *object) {
    /* If this object holds a model handle at +0x80, submit it for rendering
     * using the object's embedded transform at +4. */
    int *model = *(int **)((char *)object + 0x80);
    if (model != 0) {
        submitSelectedWheelModel(model, (int)((char *)object + 4));
    }
}

/* RealName: fn_801F1AD0 (update object's subobject using its stored handle and current id) */
void fn_801F1AD0(void *arg0) {
#define obj arg0
    /* If this object has a handle at offset 0x80, update it against object data at +4 using fn_801EAC3C(). */
    if (*(int *)((char *)obj + 0x80) != 0) {
        fn_801F1494(*(int *)((char *)obj + 0x80), (char *)obj + 4, fn_801EAC3C());
    }
#undef obj
}

#pragma dont_inline off
void copyTransformFields(void);
int getWheelEntry(void);
#pragma push
#pragma cplusplus on
struct WheelMtx {
    float m[3][4];
};
struct WheelDesc {
    WheelMtx mtx;
    short s30;
    int carId;
    int wheelId;
    float f3C;
    unsigned char hasEntry;
};
struct WheelObject {
    int pad[15];
    WheelDesc desc;
    int handle;
};
#pragma pop

#pragma push
#pragma cplusplus on
/* Initialize a wheel object from a descriptor: copy the transform fields and the
 * descriptor, then resolve the wheel-entry handle from the (car, wheel) slot
 * table when the descriptor's hasEntry flag is set. */
extern "C" void initWheelObject(WheelObject *wheel, const WheelDesc *desc) {
    ((void (*)(void *, const void *))copyTransformFields)(wheel, desc);
    wheel->desc = *desc;
    if (desc->hasEntry != 0) {
        wheel->handle = ((int (*)(int, int))getWheelEntry)(desc->carId, desc->wheelId);
    } else {
        wheel->handle = 0;
    }
}
#pragma pop
