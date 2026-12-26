extern int gChunkTypes[];
extern char strChunkInvalidType[];
extern int strcmp(const char *, const char *);
extern int Abend_Panic(const char *, ...);
extern unsigned char lbl_80349294[];
extern unsigned char lbl_8034925C[];
extern void loadWoodChunkModels(void *, int, int, int);
extern char sGravFKey;
extern float lbl_805644D4;
extern void loadCarChunkModels(void *, void *);
extern void *initEffectCarColors(void *);
extern int isResourceRegistered(void *);
extern void boundedSprintf(void *, int, const char *, int, int);
extern int mrModelCreateFromPath(void *, int, int);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef int s32;
extern char lbl_80349224[];
extern unsigned char lbl_80349278[];
extern float lbl_8056450C;
extern void loadTerrainChunkModels(void*, int, int, int);
extern void releaseTerEffectModels(void*);
extern unsigned char gChunkCache[];
extern void resetChunkCacheCount(void *);
extern void emptyChunkCache(void *);
extern int releaseChunkCacheRef(unsigned char *, void *);
extern unsigned char rotationAxisTable[];
extern float lbl_805644D8;
extern int randomIntBelow(int, void *, float, float, float);
extern int randomInt(int, int);
extern unsigned int gCarEffectIdTable[];
extern float lbl_805644EC;
extern double lbl_805644F0;
#pragma cplusplus on
class VTableCall_802929F8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const char *);
    virtual int v6(const char *);
    virtual int v7(const char *, int);
    virtual int v8(const char *, int);
};
#pragma cplusplus off
// Clear the global chunk cache (gChunkCache) by resetting its in-use entry count to zero.
/* Clear the global chunk cache (gChunkCache) by resetting its in-use entry count to zero. */ void clearChunkCache(void) {
    resetChunkCacheCount(gChunkCache);
}

extern double mslSqrt(double);
extern float randFloatInRange(int, float, float);
extern float lbl_805644D0, lbl_805644D4, lbl_805644D8, lbl_805644DC, lbl_805644E0;
#pragma processor 750
#pragma push
#pragma scheduling 603
#pragma cplusplus on
extern "C" void randomizeRotationAxes(void) {
    /* One rotationAxisTable row's unit axis (stride 0x34 per row). */
    struct Vec {
        float x, y, z;
        /* Unit length left after removing a*a and b*b. */
        static float rem(float a, float b) {
            return (float)mslSqrt((1.0f - a * a) - b * b);
        }
    };
    unsigned char *row = rotationAxisTable;
    int i;
    /* Randomize the 6 rotation axes: each gets a random unit axis (z's sign
       random) and a random spin speed in [3, 10) from RNG slot 0. */
    for (i = 0; i < 6; i++, row += 0x34) {
        Vec axis;
        float x = randFloatInRange(0, -1.0f, 1.0f);
        float y = randFloatInRange(0, -Vec::rem(x, 0.0f), Vec::rem(x, 0.0f));
        float y2 = y * y;
        float z = (float)mslSqrt((1.0f - x * x) - y2);
        float sign = (randFloatInRange(0, -1.0f, 1.0f) > 0.0f) ? 1.0f : -1.0f;
        axis.x = x;
        axis.y = y;
        axis.z = z * sign;
        *(Vec *)row = axis;
        *(float *)(row + 0xC) = randFloatInRange(0, 3.0f, 10.0f);
    }
}
#pragma pop
/* Teardown counterpart to randomizeRotationAxes in the subsystem shutdown sequence
 * (shutdownGameSubsystems). The 6-entry rotation data at rotationAxisTable needs no cleanup,
 * so this intentionally does nothing. */
/* Empty shutdown counterpart to randomizeRotationAxes; the rotation data needs no cleanup. */ void noopRotationAxesShutdown(void) {
}

/* Empty the global chunk cache. */
/* Empty the global chunk cache by resetting its in-use count to zero. */ void emptyGlobalChunkCache(void) {
    emptyChunkCache(gChunkCache);
}

#pragma cplusplus on
#pragma scheduling invalid_target
/* Calls virtual method 1 on the object stored in each 0x18-byte entry of the global object list. */
extern "C" void resetAllChunkSystems(void) {
    /* Each cached ChunkCacheEntry holds a chunk system whose vtable slot 0xC clears
     * its chunk records (clearCarChunkRecords zeroes the record count); call it for every
     * system in gChunkCache. Part of the game reset sequence (resetAllEffectSystems). */
    class ChunkSystem {
    public:
        virtual void dtor();         /* vtable +0x08 */
        virtual void clearRecords(); /* vtable +0x0C */
    };
    register unsigned char *entry;
    register s32 index;
    entry = gChunkCache;
    index = 0;
    for (; index < *(s32 *)(gChunkCache + 0x180); entry += 0x18, index++) {
        ChunkSystem *system = *(ChunkSystem **)(entry + 0x10);
        system->clearRecords();
    }
}

extern "C" float getGameTimeSeconds(void);
extern "C" float PSVECMag(float *);
extern "C" double sin(float);
extern "C" double cos(float);
extern float lbl_805644E4;
#pragma push
#pragma scheduling 603
extern "C" void fn_80292698(void) {
    class Dummy_80292698 {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
    };
    register int i;
    register unsigned char *p;
    float angle;

    angle = getGameTimeSeconds();
    p = rotationAxisTable;
    i = 0;
    for (; i < 6; ++i, p += 0x34) {
        float axis[3];
        float y, magnitude, z, x, s, c, t, tx, ty, xx, yy, zz;
        float scale = angle * *(float *)(p + 0xC);
        axis[0] = *(float *)(p + 0x0) * scale;
        axis[1] = *(float *)(p + 0x4) * scale;
        axis[2] = *(float *)(p + 0x8) * scale;
        magnitude = PSVECMag(axis);
        if (magnitude > 0.0001f) {
            float inverse = 1.0f / magnitude;
            x = inverse * axis[0];
            y = inverse * axis[1];
            z = inverse * axis[2];
            s = (float)sin(magnitude);
            c = (float)cos(magnitude);
            xx = x * x;
            t = 1.0f - c;
            tx = t * x;
            ty = t * y;
            yy = y * y;
            *(float *)(p + 0x10) = c + t * xx;
            *(float *)(p + 0x14) = (y * tx) + (s * z);
            *(float *)(p + 0x18) = (z * tx) - (s * y);
            *(float *)(p + 0x1C) = (y * tx) - (s * z);
            *(float *)(p + 0x20) = c + t * yy;
            *(float *)(p + 0x24) = (z * ty) + (s * x);
            *(float *)(p + 0x28) = (z * tx) + (s * y);
            *(float *)(p + 0x2C) = (z * ty) - (s * x);
            zz = z * z;
            *(float *)(p + 0x30) = c + t * zz;
        } else {
            *(float *)(p + 0x10) = 1.0f;
            *(float *)(p + 0x14) = 0.0f;
            *(float *)(p + 0x18) = 0.0f;
            *(float *)(p + 0x1C) = 0.0f;
            *(float *)(p + 0x20) = 1.0f;
            *(float *)(p + 0x24) = 0.0f;
            *(float *)(p + 0x28) = 0.0f;
            *(float *)(p + 0x2C) = 0.0f;
            *(float *)(p + 0x30) = 1.0f;
        }
    }
    {
        register unsigned char *entry = gChunkCache;
        register s32 j = 0;
        for (; j < *(s32 *)(gChunkCache + 0x180); entry += 0x18, ++j) {
            Dummy_80292698 *obj = *(Dummy_80292698 **)(entry + 0x10);
            obj->v2();
        }
    }
}
extern "C" void drawAllChunkSystems(void) {
    /* Each cached ChunkCacheEntry holds a chunk effect (nw4r::ef::Effect) whose vtable
     * slot 0x14 draws its chunk records (drawCarChunks for the car system, with the
     * matching draw method in the ter/wood vtables); call it for every system in
     * gChunkCache. Paired with drawEffectSystems in the frame's draw pass (drawChunkAndEffectSystems). */
    class ChunkEffect {
    public:
        virtual void dtor();         /* vtable +0x08 */
        virtual void clearRecords(); /* vtable +0x0C */
        virtual void update();       /* vtable +0x10 */
        virtual void draw();         /* vtable +0x14 */
    };
    register unsigned char *entry;
    register s32 index;
    entry = gChunkCache;
    index = 0;
    for (; index < *(s32 *)(gChunkCache + 0x180); entry += 0x18, index++) {
        ChunkEffect *effect = *(ChunkEffect **)(entry + 0x10);
        effect->draw();
    }
}
#pragma scheduling on
#pragma cplusplus reset

/* The names the chunk system code hands the allocator, and the error it prints
 * for an unknown type (gChunkSysNames; buildChunkSys picks one per chunk type). */
typedef struct ChunkSysNames {
    char car[0x10];      /* "car chunk sys" */
    char ter[0x10];      /* "ter chunk sys" */
    char wood[0x10];     /* "wood chunk sys" */
    char invalid[0x20];  /* "chunk: invalid chunk type %d" */
} ChunkSysNames;

/* A chunk effect object, an nw4r::ef::Effect: the "car", "ter" and "wood" chunk
 * systems buildChunkSys allocates.  Its chunk models -- "<model_base>1.mod" ..
 * "<model_base>8.mod" -- are loaded by loadCarChunkModels (car), loadTerrainChunkModels (ter) and
 * loadWoodChunkModels (wood); the chunk records start just after, at +0x2C, and their
 * count is the s32 at the end of the object (+0x2FAC car, +0x4C2C ter,
 * +0x222C wood). */
typedef struct ChunkSys {
    void *vtable;     /* +0x00 the effect's vtable (lbl_80349294/78/5C) */
    float gravity_f;  /* +0x04 gravity scale, the "grav_f" effect argument */
    s32 models[8];    /* +0x08 handle of model i, -1 when the game has none */
    s32 modelCount;   /* +0x28 how many of the eight models were found */
} ChunkSys;

/* One row of the chunk-system cache (gChunkCache), as chunkCacheFind walks it,
 * chunkCacheInsert fills it and releaseChunkCacheRef releases it. */
typedef struct ChunkCacheEntry {
    char name[0x10];  /* +0x00 the name it was requested under (getChunkSys) */
    void *system;     /* +0x10 the ChunkSys buildChunkSys built for it */
    s32 refCount;     /* +0x14 how many hold it; 0 frees it (releaseCachedChunk) */
} ChunkCacheEntry;

/* The cache: CHUNK_CACHE_SLOTS rows, then the number in use at +0x180
 * (resetChunkCacheCount/emptyChunkCache clear it, clearChunkCache/emptyGlobalChunkCache build and drop it). */
#define CHUNK_CACHE_SLOTS 16
typedef struct ChunkCache {
    ChunkCacheEntry entry[CHUNK_CACHE_SLOTS];  /* +0x00 */
    s32 count;                                 /* +0x180 */
} ChunkCache;

extern char gChunkSysNames[];
extern void *operatorNew(int, const void *);
extern void *createCarChunkSys(void *, void *, int);
extern void *initTerChunkSys(void *, void *, int, int, int);
extern void *initWoodChunkSys(void *, void *, int, int, int);
/* Allocates and initializes the chunk system for the given chunk type:
 * type 1/2/3 = car/ter/wood (new + its init fn); anything else panics.
 * Returns the initialized system (or 0 after the panic path is unreachable). */
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/* Allocate and initialize a chunk system by chunk type: 1 = car, 2 = ter (terrain), 3 = wood. */
int buildChunkSys(int effectArg, int chunkType, int modelBase, int instance, int remapTexture, int spare) {
    void *object;

    switch (chunkType) {
    case 1:
        object = operatorNew(0x2FF0, "car chunk sys");
        if (object != 0) {
            return (int)createCarChunkSys(object, (void *)effectArg, modelBase);
        }
        break;
    case 2:
        object = operatorNew(0x4C30, "ter chunk sys");
        if (object != 0) {
            return (int)initTerChunkSys(object, (void *)effectArg, modelBase, instance, remapTexture);
        }
        break;
    case 3:
        object = operatorNew(0x2230, "wood chunk sys");
        if (object != 0) {
            return (int)initWoodChunkSys(object, (void *)effectArg, modelBase, instance, remapTexture);
        }
        break;
    default:
        Abend_Panic("chunk: invalid chunk type %d", chunkType);
        return 0;
    }
    return (int)object;
}
#pragma pop
extern int buildChunkSys(int, int, int, int, int, int);
/* Creates a fresh chunk (no parent) of the requested type via the subsystem
 * dispatcher buildChunkSys, forwarding the data pointer and init parameters. */
/* Create a parentless chunk of the given type via buildChunkSys with the model base, instance and remap-texture init args. */ void createChunk(int chunkType, int modelBase, int instance, int remapTexture) {
    buildChunkSys(0, chunkType, modelBase, instance, remapTexture, modelBase);
}

#pragma cplusplus on
extern "C" int chunkCacheFind(void *, const char *, int *, int);
extern "C" int chunkTypeFromName(const char *);
extern "C" void *findParamObject(void *);
extern "C" void chunkCacheInsert(void *, void *, const char *);
extern char KEY_TYPE;
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" int getChunkSys(const char *name, int unused) {
    /* A named resource table: the keys "type", "model_base", "instance" and
     * "remap_texture" select the fields the chunk system needs. */
    class ResourceTable {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual const char *getKeyString(const char *key);  /* vtable +0x14 */
        virtual int getKeyValue(const char *key, int);      /* vtable +0x18 */
        virtual void v5();
        virtual int getKeySize(const char *key, int);       /* vtable +0x20 */
    };
    register char *keys = gChunkSysNames;
    volatile int cacheIndex = -1;
    /* Already cached: bump the row's refcount and return its chunk system. */
    if (((int (*)(void *, const char *, int *))chunkCacheFind)(gChunkCache, name, (int *)&cacheIndex) != 0) {
        ChunkCacheEntry *entry = (ChunkCacheEntry *)(gChunkCache + cacheIndex * 0x18);
        int refCount = entry->refCount;
        entry->refCount = refCount + 1;
        return (int)entry->system;
    }
    /* Not cached: resolve the table by name (panics if missing), then build. */
    ResourceTable *resource = (ResourceTable *)findParamObject((void *)name);
    if (resource == 0) {
        Abend_Panic(keys + 0x50, name); /* "chunk: could not find table %s" */
    }
    const char *typeName = resource->getKeyString(&KEY_TYPE);
    int typeId = chunkTypeFromName(typeName);
    int modelBase = (int)resource->getKeyString(keys + 0x70);
    int instanceSize = resource->getKeySize(keys + 0x7C, 0);
    int remapFlags = resource->getKeyValue(keys + 0x88, 0);
    int result = ((int (*)(int, int, int, int, int))buildChunkSys)((int)resource, typeId, modelBase, instanceSize, remapFlags);
    chunkCacheInsert(gChunkCache, (void *)result, name);
    return result;
}
#pragma cplusplus off
#pragma pop

#pragma cplusplus on
/* Drop one reference to a chunk system cached in gChunkCache; on the last
 * reference run its deleting destructor (vtable +0x08) with the "delete" flag. */
extern "C" void releaseCachedChunk(void *resource) {
    class CachedChunkSystem {
    public:
        virtual void destroy(int deleting);
    };

    if (releaseChunkCacheRef(gChunkCache, resource) != 0 && resource != 0) {
        ((CachedChunkSystem *)resource)->destroy(1);
    }
}
#pragma cplusplus off
extern float PSVECDotProduct(void *, void *);
extern float lbl_805644D8, lbl_805644E8;
extern double fabs(double);
extern double __fabs(double);
#pragma push
#pragma scheduling 603
#pragma processor 750
#pragma opt_lifetimes off
int bounceOffPlane(float *arg0, float *arg1, float *__restrict arg2, float *arg3) {
    float delta[3];
    float y = arg2[1];
    float x = arg2[0];
    float a0 = arg0[0];
    float t0 = a0 - x;
    float z = arg2[2];
    float t2;
    float t1;
    double absd;
    register float firstDot, secondDot;
    register float ay, az, nx, s1, k, abs2, s2;
    delta[0] = t0;
    t1 = arg0[1] - y;
    delta[1] = t1;
    t2 = arg0[2] - z;
    delta[2] = t2;
    firstDot = PSVECDotProduct(delta, arg3);
    if (firstDot < lbl_805644D8) {
        secondDot = PSVECDotProduct(arg1, arg3);
        absd = __fabs((double)secondDot);
        nx = arg3[0];
        s1 = -firstDot;
        ay = arg3[1];
        az = arg3[2];
        abs2 = (float)absd;
        k = lbl_805644E8;
        arg0[0] += nx * s1;
        arg0[1] += ay * s1;
        arg0[2] += az * s1;
        s2 = k * abs2 - secondDot;
        arg1[0] += nx * s2;
        arg1[1] += ay * s2;
        arg1[2] += az * s2;
        return 1;
    }
    return 0;
}
#pragma pop
extern void *MRModel_LoadModel(void);
extern void MRModel_ReleaseResource(void *);
extern int mrModelRegisterNameOverrides(void *, int);
extern char *ResourceEntry_GetName(int);
extern void *memset(void *, int, unsigned int);
#pragma scheduling invalid_target
/* Tell the model system how to rename the groups of one model, e.g. for a chunk
 * whose profile remaps its textures.  The model resource named by modelName is
 * loaded (its path is still in r3, so the loader needs no argument here) and one
 * record is submitted per group of its resource list: an all-zero 0x2C-byte
 * record holding the group name at +0, the instance id at +0x10 (0 for the later
 * groups, which are numbered 0, 1, 2, ...) and the remap texture name, copied in
 * at most 16 bytes with the last one forced to NUL, at +0x14. */
/* Registers name overrides for every group of a model resource: an all-zero 0x2C-byte record per group holding the group name, the instance id (first group only) and the remap texture name. */ void registerModelNameOverrides(void *modelName, int instanceId, unsigned char *remapTexture) {
    void *modelResource;
    char record[0x2C];
    char *entryName;
    char copiedChar;
    int remapLimit;
    register char *remapCursor;
    register int nameLimit;
    char *nameDst;
    int entryIndex = instanceId;
    int entryOffset = (int)remapTexture;
    modelResource = MRModel_LoadModel();
    memset(record, 0, 0x2C);
    remapCursor = record + 0x14;
    remapLimit = 0x10;
    goto copy_secondary;
count_secondary:
    remapLimit -= 1;
    if (remapLimit > 0) goto copy_secondary;
    remapCursor[-1] = 0;
    goto copied_secondary;
copy_secondary:
    copiedChar = *(char *)entryOffset++;
    *remapCursor++ = copiedChar;
    if ((signed char)copiedChar != 0) goto count_secondary;
copied_secondary:
    *(int *)(record + 0x10) = entryIndex;
    entryIndex = 0;
    entryOffset = 0;
    goto check_list;
copy_first:
    entryName = ResourceEntry_GetName(*(int *)((char *)modelResource + 4) + entryOffset);
    nameDst = record;
    nameLimit = 0x10;
    goto copy_entry;
count_entry:
    nameLimit--;
    if (nameLimit > 0) goto copy_entry;
    nameDst[-1] = 0;
    goto copied_entry;
copy_entry:
    copiedChar = *entryName++;
    *nameDst++ = copiedChar;
    if ((signed char)copiedChar != 0) goto count_entry;
copied_entry:
    mrModelRegisterNameOverrides(record, 1);
    entryOffset += 0x10;
    entryIndex++;
check_list:
    if (entryIndex < *(int *)modelResource) goto copy_first;
    MRModel_ReleaseResource(modelResource);
}
#pragma scheduling on
/* One row of gChunkTypes: a chunk type's name and the id the chunk system uses
 * for it (buildChunkSys allocates the matching "car/ter/wood chunk sys" for it). */
struct ChunkType {
    const char *name;
    int id;
};

/* Look up a chunk type's id by name in gChunkTypes; panic if unknown. */ int chunkTypeFromName(const char *typeName) {
    /* The three ChunkType rows of gChunkTypes, copied off to our own frame. */
    int typeRows[6];
    int *types = gChunkTypes;
    int *row = typeRows;
    struct ChunkType *entry = (struct ChunkType *)typeRows;
    unsigned int i = 0;

    *row++ = *types++;
    *row++ = *types++;
    *row++ = *types++;
    *row++ = *types++;
    *row++ = *types++;
    *row = *types;
    do {
        if (strcmp(typeName, entry->name) == 0) {
            return *(int *)((char *)typeRows + 4 + (i << 3)); /* table[i]'s id */
        }
        ++i;
        entry++;
    } while (i < 3);
    Abend_Panic(strChunkInvalidType, typeName); /* "chunk: invalid type '%s'" */
    return 0;
}

typedef unsigned char u8;
typedef signed char s8;
extern int strcollThunk(const char *, const char *, int);
extern int strcmp(const char *, const char *);
extern int Abend_Panic(const char *, ...);
extern int gChunkTypes[];
extern char strChunkInvalidType[];
void resetChunkCacheCount(void *cache) {
    /* Empty the chunk cache by zeroing its in-use entry count at +0x180 (ChunkCache.count). */
    ((ChunkCache *)cache)->count = 0;
}

/* Empty a chunk cache by resetting its in-use count to zero (see ChunkCache.count). */ void emptyChunkCache(void *cache) {
    /* Empty the chunk cache by resetting its in-use count to zero (see ChunkCache.count). */
    ((ChunkCache *)cache)->count = 0;
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling off
/* Finds the cache row whose name matches `name` (case-insensitive, at most the
 * 15 characters a row holds), stores its index in *outIndex and returns 1;
 * returns 0 when the cache holds no such system. */
/* chunkCacheFind - find the chunk-system cache row whose name matches (strnicmp, the 15 characters a row holds), store its index and return 1; return 0 when no row matches. The fourth parameter is not read: callers reach this entry through a three-argument function-pointer cast, so it only captures the leftover register. */ int chunkCacheFind(void *cache, const char *name, s32 *outIndex, s32 unused) {
    ChunkCacheEntry *row;
    int index;
    row = ((ChunkCache *)cache)->entry;
    index = 0;
    while (index < ((ChunkCache *)cache)->count) {
        if (strcollThunk(name, row->name, 15) == 0) { /* strnicmp */
            *outIndex = index;
            return 1;
        }
        row++;
        index++;
    }
    return 0;
}
#pragma pop
/* Adds a named entry to a table: copies up to 16 bytes of the name into the
 * next 0x18-byte slot (count at offset 0x180), stores the associated pointer
 * and sets the slot flag to 1, then increments the count. */
/* Insert a named chunk into the cache table: copy up to 16 name bytes into the next 0x18-byte slot, store the object pointer, flag the slot used, and bump the count at 0x180. */ void chunkCacheInsert(void *table, void *object, const char *name) {
    volatile s32 *countPtr = (volatile s32 *)((u8 *)table + 0x180);
    s32 slotIndex;
    s32 charsLeft;
    char *dst;
    unsigned char c;
    slotIndex = *countPtr;
    charsLeft = 0x10;
    dst = (char *)table + slotIndex * 0x18;
    goto copy_byte;
check_limit:
    if (--charsLeft > 0) {
        goto copy_byte;
    }
    dst[-1] = 0;
    goto after_copy;
copy_byte:
    c = (unsigned char)*name++;
    *dst++ = (char)c;
    if ((signed char)c != 0) {
        goto check_limit;
    }
after_copy:
    slotIndex = *countPtr;
    *(void **)((char *)table + slotIndex * 0x18 + 0x10) = object;
    slotIndex = *countPtr;
    *(s32 *)((char *)table + slotIndex * 0x18 + 0x14) = 1;
    slotIndex = *countPtr;
    *countPtr = slotIndex + 1;
}

/* Release one reference to the chunk system `system` in the chunk cache (ChunkCache);
 * returns 1 when its refcount reaches 0, panics when the system is not in the cache. */
int releaseChunkCacheRef(unsigned char *bucket, void *system) {
    register unsigned char *entry;
    register int i;
    int count;
    int refCount;
    entry = bucket;
    i = 0;
    count = *(int *)(bucket + 0x180); /* cache->count: slots in use */
    for (; i < count; entry += 0x18, i++) {
        if (*(void **)(entry + 0x10) == system) { /* entry->system */
            refCount = *(int *)(bucket + i * 0x18 + 0x14) - 1; /* entry->refCount */
            *(int *)(bucket + i * 0x18 + 0x14) = refCount;
            return refCount == 0;
        }
    }
    Abend_Panic(lbl_80349224);
    return 0;
}

#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void *createCarChunkSys(void *effect, void *effectArg, int modelBase) {
    class EffectArg {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual float value(const char *, float);
    };
    /* Construct a car chunk effect (nw4r::ef::Effect): set its vtable, load the
     * chunk models and the per-car colors, take gravity from the "grav_f" effect
     * argument (default 1.0), and start with no chunk records. */
    ChunkSys *chunkSys = (ChunkSys *)effect;
    chunkSys->vtable = lbl_80349294;
    loadCarChunkModels(effect, (void *)modelBase);
    initEffectCarColors(effect);
    float defaultGravity = lbl_805644D4;
    chunkSys->gravity_f = defaultGravity;
    if (effectArg != 0) {
        chunkSys->gravity_f = ((EffectArg *)effectArg)->value((const char *)&sGravFKey, defaultGravity);
    }
    *(int *)((char *)effect + 0x2FAC) = 0;
    return effect;
}
#pragma cplusplus off
#pragma scheduling on
#pragma pop
extern float readFrameTime(void*);
extern void updateCarChunks(void*);
extern float s_floatEpsilon;
extern int setDrawListColor(int);
extern int setLightAmbientColor(int);
extern int MRModel_SetInstanceTransform(void*, void*);
extern int fn_80128668(void*);
extern void releaseEffectModels(void*);
extern void loadCarChunkModels(void*, void*);
extern char lbl_80349250[];
extern void* initEffectCarColors(void*);
extern float lbl_805644D4;
extern char lbl_80349224[];
extern int MRModel_ReleaseModel(int);
extern u8 lbl_80349294[];
void *__dt__Q34nw4r2ef6EffectFv_802930BC(void *this, int shouldDelete) {
    /* Destructor for nw4r::ef::Effect: restore vtable, release owned resources, and optionally delete. */
    if (this) {
        *(void **)this = lbl_80349294;
        releaseEffectModels(this);
        if (shouldDelete > 0) fn_80128668(this);
    }
    return this;
}

/* Empty a car chunk effect's record list by zeroing the record count at +0x2FAC
 * (the records themselves live at +0x2C, stride 0x4C, at most 0xA0 of them). */
void clearCarChunkRecords(void *effect) {
    *(s32 *)((u8 *)effect + 0x2fac) = 0;
}

#pragma push
#pragma small_data off
#pragma pop
__declspec(section ".data") extern float s_floatEpsilon;
/* Car chunk effect's calc virtual: advance the effect by this frame's delta time, skipping
 * frames whose delta is zero (at or below s_floatEpsilon). */
void calcCarChunkEffect(void *effect) {
    float frameDelta = readFrameTime(effect);
    float absDelta = (float)__fabs((double)frameDelta);
    if (!(absDelta <= s_floatEpsilon))
        updateCarChunks(effect);
}

#pragma use_lmw_stmw off
/* Car chunk effect's draw virtual: submit each chunk record as a model instance with per-record colour state, restoring the prior colours. */ void drawCarChunks(void *effect, int unused) {
    /* Draw each entry using per-entry state/color parameters, restoring prior state. */
    register unsigned char *record;
    int savedColor;
    int savedAmbient;
    register int index;

    savedColor = setDrawListColor(0);
    savedAmbient = setLightAmbientColor(0);
    record = (unsigned char *)effect + 0x2C;
    index = 0;
    for (; index < *(int *)((char *)effect + 0x2FAC); record += 0x4C, index++) {
        setDrawListColor(*(int *)((char *)effect + (*(unsigned char *)(record + 0x4A) << 3) + 0x2FB0));
        setLightAmbientColor(*(int *)((char *)effect + (*(unsigned char *)(record + 0x4A) << 3) + 0x2FB4));
        MRModel_SetInstanceTransform(*(void **)((char *)effect + (*(unsigned char *)(record + 0x48) << 2) + 8), record);
    }
    setLightAmbientColor(savedAmbient);
    setDrawListColor(savedColor);
}

#pragma optimize_for_size on
#pragma use_lmw_stmw off
/* Spawn a car-debris chunk in the "car" ChunkSys effect: pick one of the six
 * rotation-axis rows at rotationAxisTable at random, copy its 3x3 rotation matrix
 * into the next free chunk record (stride 0x4C), then fill in the position,
 * velocity, age, mode and kind from the arguments and advance the record count at
 * +0x2FAC.  Returns without spawning when all 0xA0 records are in use or the
 * effect found no models. */
void spawnCarChunk(void *effect, const float *position, const float *velocity, short entry, signed char kind) {
    typedef struct { unsigned int first, second; } Pair_80293230;
    int chunkCount;
    int templateIndex;
    int templateOffset;
    int modeRange;
    u8 *effectBytes;
    u8 *chunk;
    u8 *tpl;
    float px, py, pz, vz, vy, vx;
    unsigned int secondWord, firstWord;
    effectBytes = (u8 *)effect;
    chunkCount = *(s32 *)(effectBytes + 0x2FAC);
    if (chunkCount >= 0xA0 || *(s32 *)(effectBytes + 0x28) == 0) return;
    chunk = effectBytes + chunkCount * 0x4C;
    templateIndex = randomInt(0, 6);
    templateOffset = templateIndex * 0x34;
    px = position[0];
    py = position[1];
    pz = position[2];
    *(float *)(chunk + 0x50) = px;
    *(float *)(chunk + 0x54) = py;
    position = (const float *)templateIndex; /* the parameter slot carries the template index on */
    vz = velocity[2];
    vy = velocity[1];
    vx = velocity[0];
    *(float *)(chunk + 0x58) = pz;
    tpl = rotationAxisTable + templateOffset;
    firstWord = *(unsigned int *)(tpl + 0x10);
    modeRange = 3;
    secondWord = *(unsigned int *)(tpl + 0x14);
    /* the template's 3x3 rotation matrix (RotationAxis +0x10) into chunk +0x2C */
    *(Pair_80293230 *)(chunk + 0x2C) = *(Pair_80293230 *)(tpl + 0x10);
    *(unsigned int *)(chunk + 0x34) = *(unsigned int *)(tpl + 0x18);
    *(Pair_80293230 *)(chunk + 0x38) = *(Pair_80293230 *)(tpl + 0x1C);
    *(unsigned int *)(chunk + 0x40) = *(unsigned int *)(tpl + 0x24);
    *(Pair_80293230 *)(chunk + 0x44) = *(Pair_80293230 *)(tpl + 0x28);
    *(unsigned int *)(chunk + 0x4C) = *(unsigned int *)(tpl + 0x30);
    *(float *)(chunk + 0x5C) = vx;
    *(float *)(chunk + 0x60) = vy;
    *(float *)(chunk + 0x64) = vz;
    *(float *)(chunk + 0x68) = 0.0f;
    *(short *)(chunk + 0x6C) = entry;
    {
        int roll = ((int (*)(int))randomIntBelow)(modeRange); /* 0..2 */
        int mode = 3;
        if (roll != 0) mode = 2;
        *(int *)(chunk + 0x70) = mode;
    }
    *(unsigned char *)(chunk + 0x74) = ((int (*)(int))randomIntBelow)(*(int *)(effectBytes + 0x28)); /* random model slot */
    *(unsigned char *)(chunk + 0x75) = (unsigned char)position; /* the template index */
    *(unsigned char *)(chunk + 0x76) = (unsigned char)kind;
    chunkCount = *(int *)(effectBytes + 0x2FAC);
    *(int *)(effectBytes + 0x2FAC) = chunkCount + 1;
}
#pragma use_lmw_stmw reset
#pragma optimize_for_size reset
/* Loads the car chunk effect's chunk models: the MODL resources
 * "<base>1.mod" .. "<base>8.mod" (lbl_80349250 is "%s%d.mod"), stopping at the
 * first name the resource system does not have, and leaving the slots no model
 * was found for at -1.  The car one takes no instance and remaps no texture;
 * loadTerrainChunkModels and loadWoodChunkModels do the "ter" and "wood" ones. */
/* Load the car chunk effect's MODL models from "<base>1.mod" to "<base>8.mod", stopping at the first missing resource. */ void loadCarChunkModels(void *object, void *modelBase) {
    char name[0x20];
    int count;
    ChunkSys *chunkSys = (ChunkSys *)object;
    chunkSys->modelCount = 0;
    goto check;
loop:
    ((void (*)(void *, int, const char *, ...))boundedSprintf)(name, 0x20, lbl_80349250, (int)modelBase, chunkSys->modelCount + 1);
    if (isResourceRegistered(name) == 0)  /* no such resource: the list of models ends here */
        goto padding;
    chunkSys->models[chunkSys->modelCount] = mrModelCreateFromPath(name, 0, 0);
    count = chunkSys->modelCount;
    count++;
    chunkSys->modelCount = count;
check:
    if (chunkSys->modelCount < 8)
        goto loop;
padding:
    {
        s32 *models = (s32 *)chunkSys;  /* models[2 + i] is model handle i */
        count = chunkSys->modelCount;
        for (; count < 8; count++)
            models[count + 2] = -1;
    }
}

#pragma push
#pragma scheduling invalid_target
/* Releases each loaded model handle in the object's model array (count at +0x28, handles starting at +0x08, stepped by 4) and marks each slot as -1. */
/* Effect destructor helper: release every model handle in the effect's model array (count at +0x28) and reset each slot to -1. */ void releaseEffectModels(void* effect) {
    u8 *entry = (u8*)effect;
    s32 index = 0;
    while (index < *(s32*)((u8*)effect + 0x28)) {
        MRModel_ReleaseModel(*(s32*)(entry + 8));
        *(s32*)(entry + 8) = -1;
        entry += 4;
        index++;
    }
}

#pragma cplusplus on
void *initEffectCarColors(void *effect) {
    /* Build the effect's per-car color table: for each live car in gCarEffectIdTable,
     * store a half-brightness packed color (from car+0x3EC) and the full car color
     * as 8-byte pairs at effect+0x2FB0. */
    int greenScaled, blueScaled;
    unsigned int redClamped;
    unsigned int carColor;
    unsigned int *carTable;
    unsigned int carIndex;
    int redScaled;
    u8 *dst = (u8 *)effect;
    carTable = gCarEffectIdTable;
    for (carIndex = 0; (carIndex < 8U ? (void *)*carTable : 0) != 0; carTable++, carIndex++) {
        u8 *car = (u8 *)(carIndex < 8U ? (void *)*carTable : 0);
        carColor = *(unsigned int *)(car + 0x3EC);
        redScaled = (int)(0.5f * (float)(u8)carColor);
        redClamped = (redScaled > 0xFF ? 0xFF : redScaled) & 0xFF;
        greenScaled = (int)(0.5f * (float)(u8)(carColor >> 8));
        greenScaled = ((greenScaled > 0xFF ? 0xFF : greenScaled) & 0xFF) << 8;
        blueScaled = (int)(0.5f * (float)(u8)(carColor >> 16));
        *(unsigned int *)(dst + 0x2FB0) = redClamped | (greenScaled | ((((blueScaled > 0xFF ? 0xFF : blueScaled) & 0xFF) << 16) | 0xFF000000));
        *(unsigned int *)(dst + 0x2FB4) = carColor;
        dst += 8;
    }
    return dst;
}
/* One chunk record of a car chunk system: the records start at +0x2C of the
 * effect, stride 0x4C, at most 0xA0 of them, and the count follows at +0x2FAC. */
typedef struct ChunkVec {
    float x;
    float y;
    float z;
} ChunkVec;

/* A chunk's orientation: the three rows of its 3x3 rotation matrix. */
typedef struct ChunkRot {
    ChunkVec axis0;
    ChunkVec axis1;
    ChunkVec axis2;
} ChunkRot;

/* A single chunk record. */
typedef struct ChunkRecord {
    ChunkRot rot;            /* +0x00 orientation */
    ChunkVec pos;            /* +0x24 position */
    ChunkVec vel;            /* +0x30 velocity */
    float age;               /* +0x3C seconds since spawn; 5.0 or more drops it */
    short idx;               /* +0x40 ground entry handed to queryGroundFromPoint */
    unsigned char pad0[2];
    int mode;                /* +0x44 0/1 fade down in place, 2 flying (probes the ground), 3 falling */
    unsigned char modelSlot; /* +0x48 which of the eight chunk models draws it */
    unsigned char type;      /* +0x49 rotation-axis row picked on the last bounce */
    unsigned char b4a;       /* +0x4A */
    unsigned char pad1;
} ChunkRecord;

/* One row of the car-chunk rotation-axis table (stride 0x34): the 3x3 basis a
 * chunk that just bounced copies, at +0x10. */
typedef struct ChunkRotAxis {
    unsigned char pad[0x10];
    ChunkRot rot;
} ChunkRotAxis;

#pragma cplusplus off
void updateCarChunks(void *effect)
{
    struct Vec3
    {
        float x;
        float y;
        float z;
    };
    struct RotMat
    {
        struct Vec3 a;
        struct Vec3 b;
        struct Vec3 c;
    };
    struct Chunk
    {
        struct RotMat rot;
        struct Vec3 pos;
        struct Vec3 vel;
        float age;
        short idx;
        unsigned char pad0[2];
        int mode;
        unsigned char modelSlot;
        unsigned char type;
        unsigned char b4a;
        unsigned char pad1;
    };
    extern void noopTerrainChunkScaleHook(void *, void *, float, float);
    extern void noopTerrainChunkHook(void);
    extern int bounceOffPlane(float *, float *, float *, float *);
    extern void *lbl_8055C958;
    extern void *lbl_8055C964;
    extern unsigned char rotationAxisTable[];

    float dt;
    float scale;
    float ageDt;
    float scale2;
    struct Chunk *cur;
    struct Chunk *out;
    int kept;
    int iter;

    dt = readFrameTime(effect);
    scale2 = 0.2f * dt;
    scale = 1.0f - scale2;
    noopTerrainChunkScaleHook(lbl_8055C958, lbl_8055C964, scale2, 0.2f);
    cur = (struct Chunk *) (((unsigned char *) effect) + 0x2C);
    kept = 0;
    iter = 0;
    out = cur;
    for (; iter < *((int *) (((unsigned char *) effect) + 0x2FAC)); iter++, cur++)
    {
        float age = cur->age;
        unsigned char type;
        int mode;
        struct Vec3 vel;
        struct Vec3 pos;
        struct Vec3 nextPos;
        float par[3];
        int zeroI;
        short entry;
        int r0;
        struct RotMat *src;

        if (age < 0.0f || age >= 5.0f)
        {
            continue;
        }

        ageDt = age + dt;
        mode = cur->mode;
        type = cur->type;
        vel.x = cur->vel.x * scale;
        vel.y = cur->vel.y * scale;
        vel.z = cur->vel.z * scale;
        vel.y -= (9.81f * dt) * (*((float *) (((unsigned char *) effect) + 4)));
        pos = cur->pos;
        entry = cur->idx;

        if (mode == 2)
        {
            pos.x += vel.x * dt;
            pos.y += vel.y * dt;
            pos.z += vel.z * dt;
            nextPos = pos;
            par[0] = 0.0f;
            par[1] = 1.0f;
            par[2] = 0.0f;
            zeroI = 0;
            if (queryGroundFromPoint(&entry, &nextPos, par, &zeroI) != 0)
            {
                if (bounceOffPlane((float *) &pos, (float *) &vel, (float *) &nextPos, par) != 0)
                {
                    type = (unsigned char) ((int (*)(int)) randomIntBelow)(6);
                    if (vel.y < 0.2f)
                    {
                        ageDt = 0.0f;
                        mode = 1;
                    }
                }
            }
            else
            {
                mode = 3;
            }
        }
        else if (mode == 3)
        {
            pos.x += vel.x * dt;
            pos.y += vel.y * dt;
            pos.z += vel.z * dt;
        }
        else
        {
            if (ageDt < 2.0f)
            {
                if (ageDt > 0.0f)
                {
                    pos.y -= dt * 0.0762f;
                }
                vel.x = 0.0f;
                vel.y = 0.0f;
                vel.z = 0.0f;
            }
            else
            {
                continue;
            }
        }

        out->pos.x = pos.x;
        out->pos.y = pos.y;
        out->pos.z = pos.z;
        r0 = 0;
        if (mode == 2)
        {
            goto set_r0;
        }
        if (mode == 3)
        {
            set_r0:
            r0 = 1;
        }
        if (r0)
        {
            src = (struct RotMat *) ((((unsigned char *) rotationAxisTable) + (type * 0x34)) + 0x10);
        }
        else
        {
            src = &cur->rot;
        }
        kept++;
        out->rot.a = src->a;
        out->rot.b = src->b;
        out->rot.c = src->c;
        out->vel.x = vel.x;
        out->vel.y = vel.y;
        out->vel.z = vel.z;
        out->age = ageDt;
        out->idx = entry;
        out->mode = mode;
        out->modelSlot = cur->modelSlot;
        out->type = type;
        out->b4a = cur->b4a;
        out++;
    }

    *((int *) (((unsigned char *) effect) + 0x2FAC)) = kept;
    noopTerrainChunkHook();
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* Construct the "ter" (terrain) chunk effect system: install its vtable, load its chunk models, and set gravity_f from the "grav_f" effect argument (default 2.1). */ extern "C" void *initTerChunkSys(void *object, void *effectArg, int modelBase, int instance, int remapTexture) {
    class EffectArg {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual float value(const char *, float);
    };
    /* Construct the "ter" chunk sys: install its vtable, load its models, then set
     * its gravity_f (+0x4) to the default lbl_8056450C (2.1f), overridden by
     * effectArg->value("grav_f", default). +0x4C2C is cleared. */
    *(void **)object = lbl_80349278;
    loadTerrainChunkModels(object, modelBase, instance, remapTexture);
    float gravity = lbl_8056450C;
    *(float *)((char *)object + 4) = gravity;
    if (effectArg != 0) {
        *(float *)((char *)object + 4) =
            ((EffectArg *)effectArg)->value((const char *)&sGravFKey, gravity);
    }
    *(int *)((char *)object + 0x4C2C) = 0;
    return object;
}
#pragma cplusplus off
#pragma scheduling on
#pragma pop
extern unsigned char lbl_80349278[];
extern float lbl_8056450C;
extern void loadTerrainChunkModels(void*, int, int, int);
extern void releaseTerEffectModels(void*);
void *__dt__Q34nw4r2ef6EffectFv_80293A88(void *this, int shouldDelete) {
    /* Destructor for nw4r::ef::Effect: restore vtable, release owned resources, and optionally delete. */
    if (this) {
        *(void **)this = lbl_80349278;
        releaseTerEffectModels(this);
        if (shouldDelete > 0) fn_80128668(this);
    }
    return this;
}

/* Empty a "ter" chunk effect's records by zeroing its count at +0x4C2C (see ChunkSys). */ void clearTerChunkRecords(void *effect) {
    /* Empty a "ter" chunk effect's records by zeroing its count at +0x4C2C (see ChunkSys). */
    *(s32 *)((u8 *)effect + 0x4c2c) = 0;
}

extern void updateTerrainChunks(void*);
/* calc virtual of the "ter" chunk effect: advances the terrain-debris chunks one
 * frame, but only when time actually passed -- with the frame time at zero the
 * update would just rewrite every record in place. */
void calcTerrainChunks(ChunkSys *effect) {
    float frameTime = readFrameTime((void *)effect);
    float absTime = (float)__fabs((double)frameTime);
    if (!(absTime <= s_floatEpsilon)) updateTerrainChunks((void *)effect);
}

/* Ter chunk effect's draw virtual: submit each terrain chunk record as a model instance via MRModel_SetInstanceTransform, picking the model handle by the record's slot byte. */ void drawTerrainChunks(void *effect) {
    /* For each active terrain-effect record, dispatch it with MRModel_SetInstanceTransform
     * using the per-record slot byte to select the base object pointer. */
    u8 *record = (u8 *)effect + 0x2C;
    s32 i = 0;
    goto check;
body:
    MRModel_SetInstanceTransform(*(void **)((u8 *)effect + (*(u8 *)(record + 0x48) * 4) + 8), record);
    record += 0x4C;
    i++;
check:
    if (i < *(s32 *)((u8 *)effect + 0x4C2C)) goto body;
}

typedef struct { unsigned int first, second; } WordPair;
#pragma optimize_for_size on
#pragma use_lmw_stmw off
/* Spawn a terrain-debris chunk in the "ter" ChunkSys effect: pick one of the six
 * rotation-axis rows at rotationAxisTable at random, copy its 3x3 rotation matrix into
 * the next free chunk record (stride 0x4C), then fill in the position, velocity,
 * age, mode and metadata from the arguments and advance the record count at
 * +0x4C2C.  Returns without spawning when all 0x100 records are in use. */
void spawnTerrainChunk(void *effect, const float *position, const float *velocity, short entry) {
    int chunkCount;
    int templateIndex;
    int templateOffset;
    int initialMode, rngSlot;
    u8 *effectBytes;
    u8 *chunk;
    u8 *tpl;
    float px, py, pz, vz, vy, vx;
    unsigned int secondWord, firstWord;
    effectBytes = (u8 *)effect;
    chunkCount = *(s32 *)(effectBytes + 0x4C2C);
    if (chunkCount >= 0x100) return;
    chunk = effectBytes + chunkCount * 0x4C;
    templateIndex = randomInt(0, 6);
    templateOffset = templateIndex * 0x34;
    px = position[0];
    py = position[1];
    pz = position[2];
    *(float *)(chunk + 0x50) = px;
    *(float *)(chunk + 0x54) = py;
    tpl = (u8 *)rotationAxisTable + templateOffset;
    vz = velocity[2];
    vy = velocity[1];
    vx = velocity[0];
    *(float *)(chunk + 0x58) = pz;
    position = (const float *)templateIndex; /* the parameter slot carries the template index on */
    firstWord = *(unsigned int *)(tpl + 0x10);
    initialMode = 2;
    secondWord = *(unsigned int *)(tpl + 0x14);
    rngSlot = 0;
    /* the template's 3x3 rotation matrix (RotationAxis +0x10) into chunk +0x2C */
    *(WordPair *)(chunk + 0x2C) = *(WordPair *)(tpl + 0x10);
    *(unsigned int *)(chunk + 0x34) = *(unsigned int *)(tpl + 0x18);
    *(WordPair *)(chunk + 0x38) = *(WordPair *)(tpl + 0x1C);
    *(unsigned int *)(chunk + 0x40) = *(unsigned int *)(tpl + 0x24);
    *(WordPair *)(chunk + 0x44) = *(WordPair *)(tpl + 0x28);
    *(unsigned int *)(chunk + 0x4C) = *(unsigned int *)(tpl + 0x30);
    *(float *)(chunk + 0x5C) = vx;
    *(float *)(chunk + 0x60) = vy;
    *(float *)(chunk + 0x64) = vz;
    *(float *)(chunk + 0x68) = 0.0f;
    *(short *)(chunk + 0x6C) = entry;
    *(unsigned int *)(chunk + 0x70) = initialMode;
    *(u8 *)(chunk + 0x74) = randomInt(rngSlot, *(s32 *)(effectBytes + 0x28)); /* random model slot; +0x28 is modelCount */
    *(u8 *)(chunk + 0x75) = (u8)position; /* the template index */
    chunkCount = *(s32 *)(effectBytes + 0x4C2C);
    *(s32 *)(effectBytes + 0x4C2C) = chunkCount + 1;
}
#pragma use_lmw_stmw reset
#pragma optimize_for_size reset
extern int isResourceRegistered(void *);
extern void boundedSprintf(void *, int, const char *, int, int);
extern void registerModelNameOverrides(void *, int, u8 *);
extern int mrModelCreateFromPath(void *, int, int);
extern char lbl_80349250[];
/* Loads the terrain chunk effect's chunk models.  The profile gives a base name
 * and its models are the MODL resources "<base>1.mod" .. "<base>8.mod"
 * (lbl_80349250 is "%s%d.mod"): every one the resource system has is
 * instantiated for `instance` -- its textures remapped first when the profile
 * names a texture to remap -- and the handle is stored in the object's model
 * table, the slots no model was found for left at -1.  loadCarChunkModels and
 * loadWoodChunkModels do the same for the "car" and "wood" chunk systems.
 * modelBase and remapTexture are the profile's "model_base" and
 * "remap_texture" strings, handed over as ints by the file's prototype. */
/* Load the terrain chunk effect's chunk models, remapping textures when the profile requests it and leaving missing slots at -1. */ void loadTerrainChunkModels(void *object, int modelBase, int instance, int remapTexture) {
    char name[0x20];
    int count;
    ChunkSys *chunkSys = (ChunkSys *)object;
    chunkSys->modelCount = 0;
    goto check;
loop:
    ((void (*)(void *, int, const char *, ...))boundedSprintf)(name, 0x20, lbl_80349250, modelBase, chunkSys->modelCount + 1);
    if (isResourceRegistered(name) == 0)  /* no such resource: the list of models ends here */
        goto padding;
    if (remapTexture != 0 && *(s8 *)remapTexture != 0)
        registerModelNameOverrides(name, instance, (u8 *)remapTexture);
    chunkSys->models[chunkSys->modelCount] = mrModelCreateFromPath(name, instance, 0);
    count = chunkSys->modelCount;
    count++;
    chunkSys->modelCount = count;
check:
    if (chunkSys->modelCount < 8)
        goto loop;
padding:
    {
        s32 *models = (s32 *)chunkSys;  /* models[2 + i] is model handle i */
        count = chunkSys->modelCount;
        for (; count < 8; count++)
            models[count + 2] = -1;
    }
}

#pragma push
#pragma scheduling invalid_target
/* Ter chunk Effect destructor helper: release every model handle (count at +0x28) and reset each slot to -1. */ void releaseTerEffectModels(void* effect) {
    /* Releases every loaded model handle in the object's model table,
       setting each slot back to -1. */
    u8 *cursor = (u8*)effect;
    s32 i = 0;
    while (i < *(s32*)((u8*)effect + 0x28)) {
        MRModel_ReleaseModel(*(s32*)(cursor + 8));
        *(s32*)(cursor + 8) = -1;
        cursor += 4;
        i++;
    }
}

/* Advances every chunk record of the "ter" chunk system one frame (called by
 * calcTerrainChunks, the "ter" effect's calc virtual): drag scales velocities by
 * 1 - 0.2*dt and the effect's grav_f (+0x04) pulls vy down.  Chunks aged in
 * [0,5) are integrated and compacted to the front of the record list; the new
 * count lands at +0x4C2C.  Mode-2 chunks fly and probe the ground
 * (queryGroundFromPoint), get pushed back by the hit plane (bounceOffPlane), pick a new
 * template at random, and land (mode 1, age reset) when barely moving; mode-3
 * chunks fly straight; anything else (landed) sinks slowly for two seconds and
 * then expires. */
void updateTerrainChunks(void *effect)
{
    struct Vec3
    {
        float x;
        float y;
        float z;
    };
    /* A chunk's 3x3 rotation matrix, stored as three row vectors. */
    struct RotMat
    {
        struct Vec3 a;
        struct Vec3 b;
        struct Vec3 c;
    };
    /* One terrain-debris chunk: records start at effect+0x2C, stride 0x4C,
     * live count is the s32 at effect+0x4C2C. */
    struct Chunk
    {
        struct RotMat rot;         /* +0x00 rotation matrix */
        struct Vec3 pos;           /* +0x24 position */
        struct Vec3 vel;           /* +0x30 velocity */
        float age;                 /* +0x3C seconds alive */
        short idx;                 /* +0x40 entry passed through the collision query */
        unsigned char pad0[2];
        int mode;                  /* +0x44 1=landed, 2=flying with collision, 3=flying straight */
        unsigned char modelSlot;   /* +0x48 which of the effect's chunk models to draw */
        unsigned char type;        /* +0x49 template index into rotationAxisTable */
        unsigned char b4a;
        unsigned char pad1;
    };
    extern void noopTerrainChunkScaleHook(void *, void *, float, float); /* empty stub in the ROM */
    extern void noopTerrainChunkHook(void);                         /* empty stub in the ROM */
    extern int bounceOffPlane(float *, float *, float *, float *); /* pushes pos/vel off the plane (arg2 point, arg3 normal) */
    extern void *lbl_8055C958;
    extern void *lbl_8055C964;
    extern unsigned char rotationAxisTable[]; /* template table: 6 entries, stride 0x34, rotation matrix at +0x10 */

    float dt;
    float scale;
    float ageDt;
    float scale2;
    struct Chunk *cur;
    struct Chunk *out;
    int kept;
    int iter;

    dt = readFrameTime(effect);
    scale2 = 0.2f * dt;
    scale = 1.0f - scale2;
    noopTerrainChunkScaleHook(lbl_8055C958, lbl_8055C964, scale2, 0.2f);
    cur = (struct Chunk *) (((unsigned char *) effect) + 0x2C);
    kept = 0;
    iter = 0;
    out = cur;
    for (; iter < *((int *) (((unsigned char *) effect) + 0x4C2C)); iter++, cur++)
    {
        float age = cur->age;
        unsigned char type;
        int mode;
        struct Vec3 vel;
        struct Vec3 pos;
        struct Vec3 nextPos;
        float par[3];
        int zeroI;
        short entry;
        int r0;
        struct RotMat *src;

        if (age < 0.0f || age >= 5.0f)
        {
            continue;   /* never spawned or fully expired */
        }

        ageDt = age + dt;
        mode = cur->mode;
        type = cur->type;
        vel.x = cur->vel.x * scale;
        vel.y = cur->vel.y * scale;
        vel.z = cur->vel.z * scale;
        vel.y -= (9.81f * dt) * (*((float *) (((unsigned char *) effect) + 4)));
        pos = cur->pos;
        entry = cur->idx;

        if (mode == 2)
        {
            pos.x += vel.x * dt;
            pos.y += vel.y * dt;
            pos.z += vel.z * dt;
            nextPos = pos;
            par[0] = 0.0f;
            par[1] = 1.0f;
            par[2] = 0.0f;
            zeroI = 0;
            if (queryGroundFromPoint(&entry, &nextPos, par, &zeroI) != 0)
            {
                if (bounceOffPlane((float *) &pos, (float *) &vel, (float *) &nextPos, par) != 0)
                {
                    type = (unsigned char) ((int (*)(int)) randomIntBelow)(6); /* new template, drawn at random */
                    if (vel.y < 0.2f)
                    {
                        ageDt = 0.0f;
                        mode = 1;   /* settled on the ground */
                    }
                }
            }
            else
            {
                mode = 3;   /* left the ground: fly straight, no more collision probes */
            }
        }
        else if (mode == 3)
        {
            pos.x += vel.x * dt;
            pos.y += vel.y * dt;
            pos.z += vel.z * dt;
        }
        else
        {
            if (ageDt < 2.0f)
            {
                if (ageDt > 0.0f)
                {
                    pos.y -= dt * 0.0762f;   /* a landed chunk sinks slowly */
                }
                vel.x = 0.0f;
                vel.y = 0.0f;
                vel.z = 0.0f;
            }
            else
            {
                continue;   /* two seconds after landing: remove */
            }
        }

        out->pos.x = pos.x;
        out->pos.y = pos.y;
        out->pos.z = pos.z;
        r0 = 0;
        if (mode == 2)
        {
            goto set_r0;
        }
        if (mode == 3)
        {
            set_r0:
            r0 = 1;
        }
        if (r0)
        {
            src = (struct RotMat *) ((((unsigned char *) rotationAxisTable) + (type * 0x34)) + 0x10);
        }
        else
        {
            src = &cur->rot;
        }
        kept++;
        out->rot.a = src->a;
        out->rot.b = src->b;
        out->rot.c = src->c;
        out->vel.x = vel.x;
        out->vel.y = vel.y;
        out->vel.z = vel.z;
        out->age = ageDt;
        out->idx = entry;
        out->mode = mode;
        out->modelSlot = cur->modelSlot;
        out->type = type;
        out++;
    }

    *((int *) (((unsigned char *) effect) + 0x4C2C)) = kept;
    noopTerrainChunkHook();
}

#pragma cplusplus on
extern "C" void *initWoodChunkSys(void *object, void *effectArg, int modelBase, int instance, int remapTexture) {
    class EffectArg {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual float value(const char *, float);
    };
    /* Construct the "wood" chunk sys: install its vtable, load its chunk models,
     * then set its gravity_f (+0x4) to the default lbl_805644D4 (1.0f), overridden
     * by effectArg->value("grav_f", default).  It starts out with no chunk records
     * (the count at +0x222C is cleared). */
    ChunkSys *chunkSys = (ChunkSys *)object;
    register float defaultGravity;
    chunkSys->vtable = lbl_8034925C;
    loadWoodChunkModels(object, modelBase, instance, remapTexture);
    defaultGravity = lbl_805644D4;
    chunkSys->gravity_f = defaultGravity;
    if (effectArg != 0) {
        chunkSys->gravity_f = ((EffectArg *)effectArg)->value((const char *)&sGravFKey, defaultGravity);
    }
    *(int *)((char *)object + 0x222C) = 0;
    return object;
}
#pragma cplusplus off

#pragma pop

extern unsigned char lbl_8034925C[];
extern void releaseWoodEffectModels(void *);
/* Destructor for nw4r::ef::Effect: resets vtable, tears down resources, and conditionally frees memory. */
void *__dt__Q34nw4r2ef6EffectFv_802942DC(void *arg0, int arg1) {
    if (arg0) {
        *(void **)arg0 = lbl_8034925C;
        releaseWoodEffectModels(arg0);
        if (arg1 > 0) fn_80128668(arg0);
    }
    return arg0;
}

/* Clear the wood chunk system's active-record count (field at +0x222C); spawnWoodChunk fills records from index 0. */
void clearWoodChunkRecordCount(void *chunkSys) {
    *(s32 *)((u8 *)chunkSys + 0x222C) = 0;
}

extern void stepEmitterParticles(void*);
/* nw4r::ef::Effect::calc(): advance this effect's particles one frame.
 * Every particle is moved by the frame time, so when no time has passed -- the
 * frame time within the game's float epsilon s_floatEpsilon (0x34000000, 2^-23)
 * of zero -- the update is skipped and the effect keeps its place. */
void calcEmitterParticles(void *effect) {
    float frameTime = readFrameTime(effect);
    float absTime = (float)__fabs((double)frameTime);
    if (!(absTime <= s_floatEpsilon)) stepEmitterParticles(effect);
}

#pragma scheduling invalid_target
void drawWoodChunks(void *effect) {
    /* Wood chunk Effect's slot +0x14 virtual (the draw slot, as drawCarChunks is for
     * the car vtable): for every active record, point the model instance at the
     * record's transform -- the slot byte at record +0x40 picks which of the model
     * handles at effect +0x08 it uses. */
    u8 *record = (u8 *)effect + 0x2C;
    s32 index = 0;
    goto check;
body:
    MRModel_SetInstanceTransform(*(void **)((u8 *)effect + (*(u8 *)(record + 0x40) * 4) + 8), record);
    record += 0x44;
    index++;
check:
    if (index < *(s32 *)((u8 *)effect + 0x222C)) goto body;
}
#pragma scheduling on
extern int randomIntBelow(int, void *, float, float, float);
/* Spawn one wood chunk: position, a random rotationAxisTable template's rotation, velocity and a random model index into the next free record slot. */
void spawnWoodChunk(void *chunkSys, const float *position, const float *velocity) {
    int count;
    int offset;
    int index;
    u8 *object;
    const float *first;
    const float *second;
    u8 *record;
    u8 *template;
    float x, y, z;
    float c, b, a;

    object = (u8 *)chunkSys;
    first = position;
    second = velocity;
    count = *(s32 *)(object + 0x222C);
    if (count >= 0x80 || *(s32 *)(object + 0x28) == 0) {
        return;
    }
    {
        record = object + count * 0x44;
        index = randomInt(0, 6);
        offset = index * 0x34;
        x = first[0];
        y = first[1];
        z = first[2];
        *(float *)(record + 0x50) = x;
        *(float *)(record + 0x54) = y;
        template = rotationAxisTable + offset;
        a = second[0];
        b = second[1];
        c = second[2];
        *(float *)(record + 0x58) = z;
        *(WordPair *)(record + 0x2C) = *(WordPair *)(template + 0x10);
        *(unsigned int *)(record + 0x34) = *(unsigned int *)(template + 0x18);
        *(WordPair *)(record + 0x38) = *(WordPair *)(template + 0x1C);
        *(unsigned int *)(record + 0x40) = *(unsigned int *)(template + 0x24);
        *(WordPair *)(record + 0x44) = *(WordPair *)(template + 0x28);
        *(unsigned int *)(record + 0x4C) = *(unsigned int *)(template + 0x30);
        *(float *)(record + 0x5C) = a;
        *(float *)(record + 0x60) = b;
        *(float *)(record + 0x64) = c;
        *(float *)(record + 0x68) = 0.0f;
        *(unsigned char *)(record + 0x6C) = ((int (*)(int))randomIntBelow)(*(int *)(object + 0x28));
        *(unsigned char *)(record + 0x6D) = (unsigned char)index;
        count = *(s32 *)(object + 0x222C);
        *(s32 *)(object + 0x222C) = count + 1;
    }
}
#pragma scheduling on

/* Loads the chunk system's chunk models.  The profile gives a base name, and
 * its models are the MODL resources "<base>1.mod" .. "<base>8.mod": every one
 * the resource system has is instantiated for `instance` -- its textures
 * remapped first when the profile names a texture to remap -- and the handle
 * is stored in the object's model table.  The slots no model was found for are
 * left at -1.
 *
 * The "wood chunk sys"; loadCarChunkModels and loadTerrainChunkModels do the same for the "car"
 * and "ter" ones.  modelBase and remapTexture are the strings the profile's
 * "model_base" and "remap_texture" entries give, handed over as ints by the
 * file's prototype. */
/* Load the wood chunk system's chunk models "<model_base>1.mod".."<base>8.mod", remapping textures when named, and leave unfound slots at -1. */ void loadWoodChunkModels(void *chunkSys, int modelBase, int instance, int remapTexture) {
    char name[0x20];
    int count;
    ChunkSys *sys = (ChunkSys *)chunkSys;
    sys->modelCount = 0;
    goto check;
loop:
    ((void (*)(void *, int, const char *, ...))boundedSprintf)(name, 0x20, lbl_80349250, modelBase, sys->modelCount + 1);
    if (isResourceRegistered(name) == 0)  /* no such resource: the list of models ends here */
        goto padding;
    if (remapTexture != 0 && *(s8 *)remapTexture != 0)
        registerModelNameOverrides(name, instance, (u8 *)remapTexture);
    sys->models[sys->modelCount] = mrModelCreateFromPath(name, instance, 0);
    count = sys->modelCount;
    count++;
    sys->modelCount = count;
check:
    if (sys->modelCount < 8)
        goto loop;
padding:
    {
        s32 *models = (s32 *)sys;  /* models[2 + i] is model handle i */
        count = sys->modelCount;
        for (; count < 8; count++)
            models[count + 2] = -1;
    }
}

#pragma push
#pragma scheduling invalid_target
/* Release every loaded model handle in the wood-chunk effect's model table (count at +0x28) and set each slot back to -1. */ void releaseWoodEffectModels(void *effect) {
#define ModelTable_releaseHandle MRModel_ReleaseModel
    u8 *cursor = (u8 *)effect;
    s32 i = 0;

    while (i < *(s32 *)((u8 *)effect + 0x28)) {
        ModelTable_releaseHandle(*(s32 *)(cursor + 8));
        *(s32 *)(cursor + 8) = -1;
        cursor += 4;
        i++;
    }
#undef ModelTable_releaseHandle
}
#pragma pop
extern float lbl_80564510, lbl_805644D4, lbl_80564500, lbl_805644FC, lbl_805644D8;
extern unsigned char rotationAxisTable[];
#pragma scheduling on
/* Steps active particles in an emitter: integrate velocity with drag and gravity, copy template data, age, and compact the live list. */
/* Steps live particles in an emitter: applies drag and gravity, refreshes template data, ages each particle, and compacts the live list. */ void stepEmitterParticles(void *emitter)
{
  struct WordTriple
  {
    unsigned int x;
    unsigned int y;
    unsigned int z;
  };
  struct Particle
  {
    struct WordTriple copy[3];
    float x;
    float y;
    float z;
    float vx;
    float vy;
    float vz;
    float age;
    unsigned char flag;
    unsigned char type;
    unsigned char pad[2];
  };
  struct ParticleTemplate
  {
    unsigned int pad[4];
    struct WordTriple copy[3];
  };
  struct 
  {
    float x;
    float y;
    float z;
  } velocity;
  register struct ParticleTemplate *templateData;
  register struct Particle *particle;
  register struct Particle *write;
  register int i;
  float dt = readFrameTime(emitter);
  float drag = 1.0f - (1.5f * dt);
  particle = (struct Particle *) (((unsigned char *) emitter) + 0x2C);
  write = particle;
  for (i = 0; i < (*((int *) (((unsigned char *) emitter) + 0x222C))); ++i, ++particle)
  {
    if (particle->age < 0.0f)
    {
      continue;
    }
    if (particle->age >= 5.0f)
    {
      continue;
    }
    velocity.x = particle->vx * drag;
    velocity.y = particle->vy * drag;
    velocity.z = particle->vz * drag;
    velocity.y -= (9.81f * dt) * (*((float *) (((unsigned char *) emitter) + 4)));
    write->x = particle->x + (velocity.x * dt);
    write->y = particle->y + (velocity.y * dt);
    write->z = particle->z + (velocity.z * dt);
    templateData = (struct ParticleTemplate *) (rotationAxisTable + (particle->type * 0x34));
    write->copy[0] = templateData->copy[0];
    write->copy[1] = templateData->copy[1];
    write->copy[2] = templateData->copy[2];
    write->vx = velocity.x;
    write->vy = velocity.y;
    write->vz = velocity.z;
    write->age = particle->age + dt;
    write->flag = particle->flag;
    write->type = particle->type;
    ++write;
  }

  *((int *) (((unsigned char *) emitter) + 0x222C)) = (((int) write) - (((int) emitter) + 0x2C)) / 0x44;
}
