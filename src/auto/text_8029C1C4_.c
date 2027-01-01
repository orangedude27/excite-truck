__declspec(section ".data") extern float s_floatEpsilon;
extern void *DrawList_getCurrentMatrix(void);
extern void DrawList_ResetAndBeginMode2(int);
extern int beginDrawListPass(int);
extern void updateDrawListActiveFlag(int, unsigned int, float, float, float, float, float);
extern void DrawList_endMeshPass(void);
extern void DrawList_RestoreNormalMode(void);
extern void buildWaterGridVertex(void *, void *, int, int);
typedef struct GridRecord_8029D644 {
    float f0;
    float f4;
    float f8;
    int fieldC;
    float f10;
    float f14;
} GridRecord_8029D644;
typedef struct Vec_8029D148 {
    float x, y, z;
} Vec_8029D148;
static __inline void vecAddScaled2_8029D148(Vec_8029D148 *dst, const Vec_8029D148 *a, const Vec_8029D148 *b, const Vec_8029D148 *c, float s) {
    dst->x = a->x + b->x * s + c->x * s;
    dst->y = a->y + b->y * s + c->y * s;
    dst->z = a->z + b->z * s + c->z * s;
}
extern float PSQUATMultiply(float *, float *);
extern void *RegisterTextureByName(int, int);
extern float waterHalf;
extern float waterZero;
extern int shallowWaterAreas[];
extern void renderShallowWaterArea(float *, int);
extern void DrawModelInstance(int);
extern void WaterPool_DrawSurface(void *);
extern float DrawList_distanceToCamera(void *);
extern void getObjectBoundingSphere(void *, float *, float *);
extern int isWaterPoolNearCamera(void *);
extern int isShallowWaterAreaNearCamera(void *);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void destroyWaterSplashEmitter(void);
extern void destroyShallowWaterAreas(void);
extern void destroyWaterPools(void);
extern void releaseWaterModelHandle(void);
extern void noopWaterTeardownHook(void);
extern void *destroyWaterPool(void *, int);
extern int waterSplashEmitter;
extern int numWaterPools;
extern int waterPools[];
extern int waterModelHandle;
extern void destroyEffect(void);
extern void MRModel_ReleaseModel(void);
extern void releaseTextureRef(int);
extern void freeNewArrayBlock(int);
extern void fn_80128668(void *);
extern unsigned char effectVtable[];
extern float kWaterPoolMinSeparation;
extern float readFrameTime(void);
extern void WaterPool_Step(int);
extern float s_floatEpsilon;
extern void loadWaterConfig(void);
extern void buildWaterPools(void);
extern void loadShallowWaterAreas(void);
extern void createWaterSplashEmitter(void);
extern void checkWaterPoolSeparation(void);
extern int isSplashSystemActive(void);
extern int numShallowWaterAreas;
extern int lbl_8055F7FC;
extern void registerCarCallback(void *);
extern void waterSplashCallback(void *, int);
extern float lbl_8056469C;
extern double lbl_80564680;
extern float GetPlayerSpeed(int);
extern float DrawList_squaredDistanceToCamera(void *);
extern int isPointInViewVolumeNoStatus(void *);

/* Water subsystem init: reset per-frame state, load flat-water config, build 3D pools and shallow areas, then register waterSplashCallback if splashes or any pool/shallow entry is active. */ void initWaterSubsystems(void) {
    /* Reset per-frame water state, run water subsystem updates, and register the
       water callback if splashes or any pool/shallow-water entries are active. */
    lbl_8055F7FC = 0;
    loadWaterConfig(); buildWaterPools(); loadShallowWaterAreas(); createWaterSplashEmitter(); checkWaterPoolSeparation();
    if (isSplashSystemActive() == 0 && numWaterPools <= 0 && numShallowWaterAreas <= 0) return;
    registerCarCallback(waterSplashCallback);
}

/* Subsystem teardown step during game shutdown: release the cached water effect
 * (destroyWaterSplashEmitter), the texture-pattern animation pointers (destroyShallowWaterAreas), the 3D
 * water pools (destroyWaterPools), then the remaining resource (releaseWaterModelHandle).
 * noopWaterTeardownHook is an empty placeholder. */
/* Water subsystem teardown during game shutdown: free the splash emitter, shallow-water texture-pattern objects, 3D water pools, then the remaining water model resource. */ void destroyWaterSubsystems(void) {
    destroyWaterSplashEmitter();
    destroyShallowWaterAreas();
    destroyWaterPools();
    releaseWaterModelHandle();
    noopWaterTeardownHook();
}

#pragma push
#pragma scheduling invalid_target
/* Step every registered 3D water pool when the frame delta time is non-negligible (|dt| > epsilon). */ void WaterPool_StepAll(void) {
    int *poolSlot;
    int index;
    float frameTime = readFrameTime();
    if (!((float)__fabs((double)frameTime) <= s_floatEpsilon)) {
        poolSlot = (int *)&waterPools;
        for (index = 0; index < numWaterPools; index++) {
            WaterPool_Step(*poolSlot);
            poolSlot++;
        }
    }
}
#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Selects the nearest valid candidate from the first object list (based on distance minus spread)
 * and notifies it, then runs an update callback on each active object in the second list. */
/* Draws the water model instance, then the surface grid of the water pool nearest the camera (distance minus spread) among visible pools, then splash quads for each shallow water area near the camera. */ void renderWater(void) {
    float position[3];
    float spread;
    float poolDistance;
    float closestDistance;
    int *slot;
    void *bestObject;
    int index;

    if (waterModelHandle != -1)
        DrawModelInstance(waterModelHandle);

    closestDistance = waterZero;
    slot = waterPools;
    bestObject = 0;
    index = 0;
    while (index < *(volatile int *)&numWaterPools) {
        void *object;
        object = (void *)*slot;
        if (isWaterPoolNearCamera(object)) {
            getObjectBoundingSphere(object, position, &spread);
            poolDistance = DrawList_distanceToCamera(position) - spread;
            if (bestObject == 0 || poolDistance < closestDistance) {
                bestObject = object;
                closestDistance = poolDistance;
            }
        }
        slot++;
        index++;
    }

    if (bestObject != 0)
        WaterPool_DrawSurface(bestObject);

    {
        int j;
        slot = shallowWaterAreas;
        j = 0;
        while (j < *(volatile int *)&numShallowWaterAreas) {
            if (isShallowWaterAreaNearCamera((void *)*slot))
                ((void (*)(void *))renderShallowWaterArea)((void *)*slot);
            slot++;
            j++;
        }
    }
}
#pragma pop
/* Empty teardown placeholder: called last by the game-shutdown routine
 * destroyWaterSubsystems after the remaining effects resources are released; does nothing. */
/* No-op teardown placeholder called last by destroyWaterSubsystems after the water model resource is released; does nothing in this build. */ void noopWaterTeardownHook(void) {
}

extern void noopEffectCleanupHook();
/* nw4r::ef::Effect destructor: restore this class's vtable (effectVtable), run base cleanup, and optionally free the object. */
void *__dt__Q34nw4r2ef6EffectFv_8029C3F0(void *effect, int deleteFlags) {
    if (effect) {
        *(void **)effect = (void *)effectVtable;
        noopEffectCleanupHook(effect);
        if (deleteFlags > 0) fn_80128668(effect);
    }
    return effect;
}

/* One entry of the list of objects near the players: fn_8028874C fills these
   (object, its index in the object list, its scaled squared distance to the
   nearest player and whether it is still flagged), sorts them by distance and
   runCarCallbacks hands the array and its count to every callback registered with
   registerCarCallback. */
typedef struct NearObject {
    void *object;          /* the object itself (4 0x3C-byte wheel entries at +0x70...) */
    int objectIndex;       /* its index in the object list */
    float distance;        /* squared distance to the nearest player, scaled */
    unsigned char flag;    /* set while the object counts as a player's vehicle */
} NearObject;

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Per-frame water callback: initWaterSubsystems registers it with registerCarCallback and
   runCarCallbacks runs it over the sorted list of objects near the players
       (records = the NearObject array, recordCount = its count).  Every object that is
   close enough (distance < 2500.0), moving fast enough (speed at +0x50 > 2.5)
   and still flagged is reported to each 3D water pool (waterPools,
   numWaterPools of them) and to each shallow water area (shallowWaterAreas,
   numShallowWaterAreas of them); when the splash effect system is up (isSplashSystemActive)
   splash particles are also emitted from the object (emitWaterSplashes).
   Nothing happens while the frame time is zero (game standing still). */
void waterSplashCallback(void *records, int recordCount) {
    extern float readFrameTime(void);
    extern void WaterPool_VehicleSplash(int, void **);
    extern void spawnWaterContactSplashesIfNear(void *, void **);
    extern void emitWaterSplashes(void *);
    extern int isSplashSystemActive(void);
    extern int numWaterPools, numShallowWaterAreas;
    extern int waterPools[], shallowWaterAreas[];
    extern float s_floatEpsilon, maxSplashDistance, minSplashSpeed;
    float minSpeed;    /* minSplashSpeed = 2.5 */
    float frameTime;
    float maxDistance; /* maxSplashDistance = 2500.0 */
    NearObject *record;
    int numObjects;
    int pool;
    int shallow;

    maxDistance = maxSplashDistance;
    frameTime = readFrameTime();
    if (!((float)__fabs((double)frameTime) <= s_floatEpsilon)) {  /* 1.19e-7 */
        minSpeed = minSplashSpeed;
        numObjects = 0;
        record = (NearObject *)records;
        while (numObjects < recordCount) {
            if (record->distance < maxDistance &&
                *(float *)((char *)record->object + 0x50) > minSpeed &&
                record->flag != 0) {
                pool = 0;
                while (pool < numWaterPools) {
                    WaterPool_VehicleSplash(waterPools[pool], (void **)record);
                    pool++;
                }
                shallow = 0;
                while (shallow < numShallowWaterAreas) {
                    spawnWaterContactSplashesIfNear((void *)shallowWaterAreas[shallow], (void **)record);
                    shallow++;
                }
                if (isSplashSystemActive() != 0) {
                    emitWaterSplashes(record->object);
                }
            }
            record++;
            numObjects++;
        }
    }
}
#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void loadWaterConfig(void) {
    /* Load the flat-water config: open the "flatwtr.mod" resource model (its handle
     * is cached in waterModelHandle, -1 when absent), then read the "flat_water"
     * interface's "period" and "amplitude" parameters (defaults 2.0 / 0.025) and
     * hand them to the water-surface setters mrModelHookNoopThunk / setWaterAmplitude. */
    extern char lbl_80349560[];   /* water string pool: +0x18 "amplitude", +0x70 "flat_water", +0x7C "flatwtr.mod" */
    extern int lbl_8055CAAC;      /* "period" */
    extern int isResourceRegistered(void *);
    extern int mrModelCreateFromPath(void *, int, int);
    extern void **findParamObject(void *);
    extern void mrModelHookNoopThunk(float), setWaterAmplitude(float);
    struct WaterInterface {
        virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
        virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
        virtual void p8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16();
        virtual float get(void *);   /* +0x44: read a named float parameter */
    };
    register float period = 2.0f;
    register float amplitude = 0.025f;
    char *base = lbl_80349560;
    char *ifaceName = base + 0x70;      /* "flat_water" */
    char *resourcePath = base + 0x7C;   /* "flatwtr.mod" */
    int result;
    void *obj;
    if (isResourceRegistered(resourcePath)) result = mrModelCreateFromPath(resourcePath, 0, 0); else result = -1;
    waterModelHandle = result;
    obj = findParamObject(ifaceName);
    if (obj) {
        period = ((WaterInterface *)obj)->get(&lbl_8055CAAC);
        amplitude = ((WaterInterface *)obj)->get(base + 0x18);   /* "amplitude" */
    }
    mrModelHookNoopThunk(period); setWaterAmplitude(amplitude);
}
#pragma pop

/* Releases the currently loaded water model, if any (-1 means none). */ void releaseWaterModelHandle(void) {
    /* Release the current model's handle; -1 means no model is loaded. */
    int handle = waterModelHandle;
    if (handle == -1) return;
    ((void (*)(int))MRModel_ReleaseModel)(handle);
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
#pragma inline_depth(0)
/* Validate water pool config: panic "water: pools are too close" if any two pool bounding spheres are closer than kWaterPoolMinSeparation (250) apart. */ void checkWaterPoolSeparation(void) {
    extern void getObjectBoundingSphere(void *, float *, float *);
    extern float PSQUATMultiply(float *, float *);
    extern char kWaterPoolsTooCloseMsg[];
    extern void Abend_Panic(const char *, ...);
    float positionA[3], positionB[3], radiusA, radiusB;
    float minDistance;
    int *poolBase, *poolA, *poolB;
    int i, j;
    /* Warn if any two 3D water pools are closer together than the minimum
     * separation (250 units) based on their positions and radii. */
    minDistance = kWaterPoolMinSeparation;
    poolA = waterPools;
    poolBase = poolA;
    for (i = 0; i < numWaterPools; ++poolA, ++i) {
        getObjectBoundingSphere((void *)*poolA, positionA, &radiusA);
        j = i + 1;
        poolB = poolBase + j;
        for (; j < numWaterPools; ++poolB, ++j) {
            getObjectBoundingSphere((void *)*poolB, positionB, &radiusB);
            if (PSQUATMultiply(positionA, positionB) < radiusB + (minDistance + radiusA))
                Abend_Panic(kWaterPoolsTooCloseMsg);
        }
    }
}

#pragma cplusplus on
extern "C" void *getQuietValueFile(void *);
extern "C" void releaseValueFile(void *);
extern "C" void *operatorNew(int, void *);
extern "C" void *initWaterPool(void *, void *, float *, int);
extern "C" void *initShallowWaterArea(void *, void *, int);
extern "C" void Abend_Panic(const char *, ...);
extern "C" void *memset(void *, int, unsigned int);
#pragma cplusplus off

#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* Builds the 3D water pools ("water iface"): opens the "water3d.val" parameter
   file and makes one 0x78-byte water pool per entry -- up to the eight the
   waterPools list holds -- from the entry's origin/right/up rectangle, its
   texture index and the default simulation values below. */
/* Build the 3D water pools from water3d.val, one per value-file entry, using each entry's rectangle and texture and the shared default simulation values. */ void buildWaterPools(void) {
    typedef struct { float x, y, z; } Vec;
    typedef struct { float x, y; } Vec2;
    /* the pool's rectangle: one corner and its two edge vectors */
    typedef struct { Vec origin; Vec2 right; Vec2 up; } PoolParams;
    /* a VALT parameter file: getQuietValueFile opens one by name and releaseValueFile
       closes it again; its entries are asked for until one comes back NULL */
    struct ValtFile { virtual void m08(); virtual void *getEntry(int i); };
    /* one entry of it, whose values are looked up by the key they are named with */
    struct ValtEntry {
        virtual void m08(); virtual void m0C(); virtual void m10(); virtual int getInt(void *key);
        virtual void m18(); virtual void m1C(); virtual void m20(); virtual void m24();
        virtual void m28(); virtual void m2C(); virtual void m30(); virtual Vec getVec3(void *key);
        virtual void m38(); virtual Vec2 getVec2(void *key);
    };
    /* the values every new pool starts with; initWaterPool copies them into it */
    struct PoolDefaults {
        float f00;                    /* +0x00  0.25 */
        float f04;                    /* +0x04  0 */
        float f08;                    /* +0x08  0 */
        float f0C;                    /* +0x0C  0.9875 */
        float f10;                    /* +0x10  0.05 */
        float f14;                    /* +0x14  0.05 */
        int texture;                  /* +0x18  -1: the entry's texture_name is used */
        unsigned char byte1C;         /* +0x1C  0x20 */
        unsigned char byte1D;         /* +0x1D  0xE4 */
        unsigned char pad1E[2];
    };
    extern char lbl_80349560[];       /* the module's strings, by the offsets below */
    extern int waterPools[];        /* the water pools */
    extern int numWaterPools;          /* how many pools there are */
    extern int lbl_8055CAB4, lbl_8055CABC, lbl_8055CAC4;   /* "origin", "right", "up" */
    extern float waterZero, lbl_80564630, lbl_8056464C, lbl_80564650;
    PoolDefaults init;
    PoolParams params;
    char *base;
    ValtFile *valt;
    int i;

    base = lbl_80349560;
    numWaterPools = 0;
    valt = (ValtFile *)getQuietValueFile(base + 0xA4);   /* "water3d.val" */
    if (valt != 0) {
        memset(&init, 0, 0x20);
        init.f00 = lbl_8056464C;
        init.f04 = waterZero;
        init.f08 = waterZero;
        init.f0C = lbl_80564650;
        init.f10 = lbl_80564630;
        init.f14 = lbl_80564630;
        init.texture = -1;
        init.byte1C = 0x20;
        init.byte1D = 0xE4;
        for (i = 0; valt->getEntry(i) != 0; i++) {
            ValtEntry *entry;
            int texture;
            void *pool;
            int idx;
            if (numWaterPools >= 8)
                Abend_Panic(base + 0xB0, 8);      /* "water: exceeded pool limit (%d)" */
            entry = (ValtEntry *)valt->getEntry(i);
            texture = entry->getInt(base + 0xD0); /* "texture_name" */
            params.origin = entry->getVec3(&lbl_8055CAB4);
            params.right = entry->getVec2(&lbl_8055CABC);
            params.up = entry->getVec2(&lbl_8055CAC4);
            pool = operatorNew(0x78, base + 0xE0);    /* "water pool" */
            if (pool != 0)
                pool = initWaterPool(pool, &init, (float *)&params, texture);
            idx = numWaterPools;
            waterPools[idx] = (int)pool;
            numWaterPools = idx + 1;
        }
        releaseValueFile(valt);
    }
}
#pragma pop

#pragma pop

/* Tear down all water pools: destroy each live pool object (deleting it too), then reset the pool count to zero. */ void destroyWaterPools(void) {
    /* Destroy and free every active 3D water pool object, then reset the pool count. */
    int *poolSlot = (int *)waterPools;
    int index = 0;
    while (index < numWaterPools) {
        destroyWaterPool((void *)*poolSlot, 1);
        ++poolSlot;
        ++index;
    }
    numWaterPools = 0;
}

#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* Loads shallow-water areas from the VALT parameter file, allocating each area's quad from its origin/edge vectors and registering its texture. */ void loadShallowWaterAreas(void) {
    typedef struct { float x, y, z; } Vec;
    typedef struct { float x, y; } Vec2;
    /* the area's rectangle: one corner and its two edge vectors */
    typedef struct { Vec pos; Vec2 v1; Vec2 v2; } Params;
    /* a VALT parameter file: getQuietValueFile opens one by name and releaseValueFile
       closes it again; its entries are asked for until one comes back NULL */
    struct ValtFile { virtual void m08(); virtual void *getEntry(int i); };
    /* one entry of it, whose values are looked up by the key they are named with */
    struct ValtEntry {
        virtual void m08(); virtual void m0C(); virtual void m10(); virtual int getInt(void *key);
        virtual void m18(); virtual void m1C(); virtual void m20(); virtual void m24();
        virtual void m28(); virtual void m2C(); virtual void m30(); virtual Vec getVec3(void *key);
        virtual void m38(); virtual Vec2 getVec2(void *key);
    };
    extern char lbl_80349560[];       /* the module's strings, by the offsets below */
    extern int shallowWaterAreas[];        /* the shallow water areas */
    extern int numShallowWaterAreas;          /* how many shallow water areas there are */
    extern int lbl_8055CAB4, lbl_8055CABC, lbl_8055CAC4;   /* "origin", "right", "up" */
    extern void *getQuietValueFile(void *); extern void releaseValueFile(void *);
    extern void *initShallowWaterArea(void *, void *, int);
    extern void Abend_Panic(const char *, ...);
    Params params; int *dest; char *base; ValtFile *valt; int i; int idx;

    base = lbl_80349560; numShallowWaterAreas = 0; valt = (ValtFile *)getQuietValueFile(base + 0xEC);
    if (valt != 0) {
        dest = shallowWaterAreas;
        for (i = 0; valt->getEntry(i) != 0; i++) {
            ValtEntry *entry; int texture; void *area;
            if (numShallowWaterAreas >= 16)
                Abend_Panic(base + 0xF8, 16);
            entry = (ValtEntry *)valt->getEntry(i); texture = entry->getInt(base + 0xD0);
            params.pos = entry->getVec3(&lbl_8055CAB4);
            params.v1 = entry->getVec2(&lbl_8055CABC);
            params.v2 = entry->getVec2(&lbl_8055CAC4);
            area = (void *)operatorNew(0x44, base + 0x11C);
            if (area != 0) area = initShallowWaterArea(area, &params, texture);
            idx = numShallowWaterAreas; dest[idx] = (int)area; numShallowWaterAreas = idx + 1;
        }
        releaseValueFile(valt);
    }
}
#pragma pop
extern void *__dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv_8029E888(void *, int);
extern int shallowWaterAreas[];
/* Tear down the shallow water areas: destroy (and delete) each stored texture-pattern animation object, then reset the area count to zero. */ void destroyShallowWaterAreas(void) {
    /* Destroy all stored texture-pattern animation pointer objects and clear the count. */
    int *objectSlot = (int *)shallowWaterAreas;
    int index = 0;
    while (index < numShallowWaterAreas) {
        __dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv_8029E888((void *)*objectSlot, 1);
        ++objectSlot;
        ++index;
    }
    numShallowWaterAreas = 0;
}

extern int createParticleEffect(void *, void *, void *, float, float, float, float);
extern void clearEffectArgs(int *);
extern int numWaterPools, numShallowWaterAreas, waterSplashEmitter;
extern int waterParamName, shadingParamName, splashEffectName;
extern float lbl_8056464C, lbl_80564654, waterOne, waterHalf, waterMinusOne;
#pragma push
#pragma small_data off
extern unsigned char splashTexDefaultPath[], splashTextureParamName[];
#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma cplusplus on
/* Create the water-splash particle effect: look up the "splash_texture" and "shading"
 * params on the "water" param object (defaults "splash.tex" and 0.75), and if the
 * splash system is active or any water pools / shallow areas exist, fill an effect
 * descriptor and spawn the "splash" effect, caching its handle in waterSplashEmitter
 * (cleared otherwise). Paired with destroyWaterSplashEmitter. */
extern "C" void createWaterSplashEmitter(void) {
    extern void **findParamObject(void *);
    struct WaterParams {
        virtual void pad0(); virtual void pad1(); virtual void pad2(); virtual void pad3();
        virtual int *getTexturePath(void *, int *);
        virtual void pad5(); virtual void pad6(); virtual void pad7();
        virtual float getShading(void *, float);
    };
    struct EffectDesc {
        float f00, f04, f08;
        float f0c, f10, f14;
        int mode;
        int emitterCount;
        float emitRate;
        float phaseStep;
        float f28, f2c, f30, f34, f38, f3c;
        float f40, f44, f48, f4c, f50, f54, f58;
        int f5c;
        float f60, f64, f68, f6c, f70, f74, f78, f7c;
        float f80, f84, f88, f8c, f90, f94, f98, f9c;
    };
    EffectDesc effectDesc;
    float shadingValue = 0.75f;
    int *texturePathPtr = (int *)&splashTexDefaultPath;
    WaterParams *waterParams = (WaterParams *)findParamObject(&waterParamName);
    if (waterParams != 0) {
        texturePathPtr = waterParams->getTexturePath((void *)&splashTextureParamName, texturePathPtr);
        shadingValue = waterParams->getShading(&shadingParamName, shadingValue);
    }
    if (isSplashSystemActive() != 0 || numWaterPools > 0 || numShallowWaterAreas > 0) {
        clearEffectArgs(&effectDesc.mode);
        effectDesc.mode = 2;
        effectDesc.emitterCount = 0x200;
        effectDesc.emitRate = 0.75f;
        effectDesc.phaseStep = 0.75f;
        effectDesc.f0c = 1.0f;
        effectDesc.f10 = 1.0f;
        effectDesc.f14 = 1.0f;
        effectDesc.f28 = 1.0f;
        effectDesc.f2c = 1.0f;
        effectDesc.f30 = 1.0f;
        effectDesc.f00 = 1.0f;
        effectDesc.f04 = 1.0f;
        effectDesc.f08 = 1.0f;
        effectDesc.f34 = 1.0f;
        effectDesc.f38 = 1.0f;
        effectDesc.f3c = 1.0f;
        effectDesc.f40 = 0.5f;
        effectDesc.f48 = 0.75f;
        effectDesc.f4c = 0.5f;
        effectDesc.f5c = 5;
        effectDesc.f60 = shadingValue;
        effectDesc.f6c = 0.75f;
        effectDesc.f68 = 0.25f;
        effectDesc.f74 = 1.0f;
        effectDesc.f70 = -1.0f;
        effectDesc.f8c = 1.0f;
        effectDesc.f84 = 1.0f;
        effectDesc.f7c = 1.0f;
        effectDesc.f94 = 1.0f;
        waterSplashEmitter = ((int (*)(void *, void *, int *))createParticleEffect)(&effectDesc.mode, &splashEffectName, texturePathPtr);
        return;
    }
    waterSplashEmitter = 0;
}
#pragma cplusplus reset
#pragma pop
/* Destroy the cached water-splash emitter via destroyEffect and clear the handle, if one is allocated. */ void destroyWaterSplashEmitter(void) {
    /* Water subsystem shutdown: if the cached water effect is still allocated,
       destroy its emitter (destroyEffect) and clear the handle. */
    if (waterSplashEmitter != 0) {
        ((void (*)(int))destroyEffect)(waterSplashEmitter);
        waterSplashEmitter = 0;
    }
}

#pragma processor 750
#pragma scheduling 603
#pragma ppc_psq_save off
#pragma use_lmw_stmw off
/* Emit splash particles from a nearby object's four water-contact points.  Each
 * local point is transformed into world space; points above the water surface
 * are skipped, and a jittered line of particles is emitted toward an offset
 * target, with the count scaling with horizontal distance from the origin. */
extern double mslSqrt(float);                   /* sqrt */
extern float randFloatBetween(float, float);    /* random float in [min, max] */
extern float getWaterSurfaceY(void);            /* current water surface height */
extern void emitSplashParticle(int, float *, float *, float); /* one emitter particle */
extern int waterSplashEmitter;                  /* splash emitter handle */
void emitWaterSplashes(void *source) {
    struct Vec3 { float x, y, z; } worldPos, aimPos, sprayStart, sprayEnd;
    struct { float x, z; } originXZ;
    int spawnCount;
    float *pose = (float *)source;              /* 3x3 rotation at 0..8, origin at 9..11 */
    unsigned char *contactRecord = (unsigned char *)source;
    float *contactPoint = (float *)((unsigned char *)source + 0x70);
    int pointIndex, particleIndex;
    for (pointIndex = 0; pointIndex < 4; pointIndex++,
         contactRecord += 0x3c, contactPoint = (float *)((unsigned char *)contactPoint + 0x3c)) {
        float sideSign;
        if ((*(unsigned int *)(contactRecord + 0x9c) & 8) != 0)
            continue;
        if (&worldPos.x == contactPoint) {
            float x, y, z;
            float m00, m10, m20, m01, m11, m21, m02, m12, m22;
            m10 = pose[3]; m11 = pose[4]; m12 = pose[5];
            m00 = pose[0]; m01 = pose[1]; m02 = pose[2];
            m20 = pose[6]; m21 = pose[7]; m22 = pose[8];
            x = contactPoint[0]; y = contactPoint[1]; z = contactPoint[2];
            worldPos.x = z * m20 + (x * m00 + y * m10);
            worldPos.y = z * m21 + (x * m01 + y * m11);
            worldPos.z = z * m22 + (x * m02 + y * m12);
        } else {
            float m00, m01, m02, m10, m11, m12, m20, m21, m22;
            m10 = pose[3]; m00 = pose[0]; m20 = pose[6];
            worldPos.x = contactPoint[2] * m20 + (contactPoint[0] * m00 + contactPoint[1] * m10);
            m11 = pose[4]; m01 = pose[1]; m21 = pose[7];
            worldPos.y = contactPoint[2] * m21 + (contactPoint[0] * m01 + contactPoint[1] * m11);
            m12 = pose[5]; m02 = pose[2]; m22 = pose[8];
            worldPos.z = contactPoint[2] * m22 + (contactPoint[0] * m02 + contactPoint[1] * m12);
        }
        worldPos.x += pose[9];
        worldPos.y += pose[10];
        worldPos.z += pose[11];
        if (worldPos.y > getWaterSurfaceY())
            continue;
        worldPos.y += 0.5f;
        if (contactPoint[0] > 0.0f)
            sideSign = 1.0f;
        else
            sideSign = -1.0f;
        {
            float lateralReach;
            float planarDistSq;
            float originZ;
            float sideReach = 0.2f + 0.1f * (pose[20] * sideSign);
            lateralReach = 0.2f + 0.1f * pose[20];
            aimPos.x = pose[13] + pose[0] * sideReach;
            aimPos.y = pose[14] + pose[1] * sideReach;
            aimPos.z = pose[15] + pose[2] * sideReach;
            if (5.0f < lateralReach)
                lateralReach = 5.0f;
            originZ = pose[15];
            originXZ.x = pose[13];
            aimPos.x += pose[3] * lateralReach;
            aimPos.y += pose[4] * lateralReach;
            planarDistSq = originXZ.x * originXZ.x + originZ * originZ;
            aimPos.z += pose[5] * lateralReach;
            originXZ.z = originZ;
            {
                float distance = mslSqrt(planarDistSq);
                if ((int)(0.25f * distance) < 6)
                    spawnCount = 0.25f * distance;
                else
                    spawnCount = 6;
                for (particleIndex = 0; particleIndex < spawnCount; particleIndex++) {
                    float jitterSpread;
                    sprayStart = worldPos;
                    sprayStart.x += randFloatBetween(-0.5f, 0.5f);
                    sprayStart.z += randFloatBetween(-0.5f, 0.5f);
                    sprayStart.y = getWaterSurfaceY();
                    jitterSpread = 2.0f < 0.125f * distance ? 2.0f : 0.125f * distance;
                    sprayEnd = aimPos;
                    sprayEnd.x += randFloatBetween(-jitterSpread, jitterSpread);
                    sprayEnd.y = 2.0f * randFloatBetween(0.0f, jitterSpread);
                    sprayEnd.z += randFloatBetween(-jitterSpread, jitterSpread);
                    if (contactPoint[0] > 0.0f)
                        sideSign = 1.0f;
                    else
                        sideSign = -1.0f;
                    emitSplashParticle(waterSplashEmitter, &sprayStart.x, &sprayEnd.x,
                        -sideSign * randFloatBetween(0.0f, 3.1415927f));
                }
            }
        }
    }
}
/* Emit splash particles from a nearby object's four water-contact points.  Each
 * local point is transformed into world space; points above the water surface
 * are skipped, and a jittered line of particles is emitted toward an offset
 * target, with the count scaling with horizontal distance from the origin. */
void fn_8029CD48(void *object) {
    extern double mslSqrt(float); /* sqrt */
    extern float randFloatBetween(float, float); /* random float in [min, max] */
    extern float getWaterSurfaceY(void); /* water surface Y */
    extern void emitEffectEntryJittered(int, float *, float *, float); /* emit a splash particle */
    extern int waterSplashEmitter; /* splash particle emitter handle */
    struct Vec3 { float x, y, z; } emitWorld, target, startJitter, endJitter;
    struct { float x, z; } originXZ;
    int particleCount;
    float *pose = (float *)object;
    unsigned char *obj = (unsigned char *)object;
    float *localPoint = (float *)((unsigned char *)object + 0x70);
    int pointIndex, particleIndex;
    for (pointIndex = 0; pointIndex < 4; pointIndex++, obj += 0x3c, localPoint = (float *)((unsigned char *)localPoint + 0x3c)) {
        float sideSign;
        if ((*(unsigned int *)(obj + 0x9c) & 8) != 0)
            continue;
        if (&emitWorld.x == localPoint) {
            float x, y, z;
            float m00, m10, m20, m01, m11, m21, m02, m12, m22;
            m10 = pose[3]; m11 = pose[4]; m12 = pose[5];
            m00 = pose[0]; m01 = pose[1]; m02 = pose[2];
            m20 = pose[6]; m21 = pose[7]; m22 = pose[8];
            x = localPoint[0]; y = localPoint[1]; z = localPoint[2];
            emitWorld.x = z * m20 + (x * m00 + y * m10);
            emitWorld.y = z * m21 + (x * m01 + y * m11);
            emitWorld.z = z * m22 + (x * m02 + y * m12);
        } else {
            float m00, m01, m02, m10, m11, m12, m20, m21, m22;
            m10 = pose[3]; m00 = pose[0]; m20 = pose[6];
            emitWorld.x = localPoint[2] * m20 + (localPoint[0] * m00 + localPoint[1] * m10);
            m11 = pose[4]; m01 = pose[1]; m21 = pose[7];
            emitWorld.y = localPoint[2] * m21 + (localPoint[0] * m01 + localPoint[1] * m11);
            m12 = pose[5]; m02 = pose[2]; m22 = pose[8];
            emitWorld.z = localPoint[2] * m22 + (localPoint[0] * m02 + localPoint[1] * m12);
        }
        emitWorld.x += pose[9];
        emitWorld.y += pose[10];
        emitWorld.z += pose[11];
        if (emitWorld.y > getWaterSurfaceY())
            continue;
        emitWorld.y += 0.5f;
        if (localPoint[0] > 0.0f)
            sideSign = 1.0f;
        else
            sideSign = -1.0f;
        {
            float forwardOffset;
            float distSq;
            float originZ;
            float sideOffset = 0.2f + 0.1f * (pose[20] * sideSign);
            forwardOffset = 0.2f + 0.1f * pose[20];
            target.x = pose[13] + pose[0] * sideOffset;
            target.y = pose[14] + pose[1] * sideOffset;
            target.z = pose[15] + pose[2] * sideOffset;
            if (5.0f < forwardOffset)
                forwardOffset = 5.0f;
            originZ = pose[15];
            originXZ.x = pose[13];
            target.x += pose[3] * forwardOffset;
            target.y += pose[4] * forwardOffset;
            distSq = originXZ.x * originXZ.x + originZ * originZ;
            target.z += pose[5] * forwardOffset;
            originXZ.z = originZ;
            {
                float distance = mslSqrt(distSq);
                if ((int)(0.25f * distance) < 6)
                    particleCount = 0.25f * distance;
                else
                    particleCount = 6;
                for (particleIndex = 0; particleIndex < particleCount; particleIndex++) {
                    float jitterStep;
                    startJitter = emitWorld;
                    startJitter.x += randFloatBetween(-0.5f, 0.5f);
                    startJitter.z += randFloatBetween(-0.5f, 0.5f);
                    startJitter.y = getWaterSurfaceY();
                    jitterStep = 2.0f < 0.125f * distance ? 2.0f : 0.125f * distance;
                    endJitter = target;
                    endJitter.x += randFloatBetween(-jitterStep, jitterStep);
                    endJitter.y = 2.0f * randFloatBetween(0.0f, jitterStep);
                    endJitter.z += randFloatBetween(-jitterStep, jitterStep);
                    if (localPoint[0] > 0.0f)
                        sideSign = 1.0f;
                    else
                        sideSign = -1.0f;
                    emitEffectEntryJittered(waterSplashEmitter, &startJitter.x, &endJitter.x,
                        -sideSign * randFloatBetween(0.0f, 3.1415927f));
                }
            }
        }
    }
}
void *initWaterPool(void *arg0, void *arg1, float *arg2, int arg3) {
#pragma opt_common_subs off
#pragma use_lmw_stmw off
    extern double mslSqrt(float);
    extern void *operatorNewArray(int, const char *);
    extern void *memset(void *, int, unsigned int);
    extern void fn_802E317C(const char *, ...);
    extern float PSQUATMultiply(float *, float *);
    extern char lbl_80349560[];
    extern void *fn_802CAC28(int, int);
    extern void createPuddleEntry(float *, float, float, float, float, float, float, float, float, float, float, float, float, float, float);
    extern float waterZero, waterOne, waterHalf, lbl_80564678;
    int dimX, dimY, twice, initId, data, end;
    float sqX0, sqX1, sqY0, sqY1, rootX, rootY, ySquared;
    unsigned char flag0, flag1;
    float stepX, stepY;
    float init0, init1, rx;
    float f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12;
    float scratch[3];
    float a08, a0c, a10, a14, c28;
    char *base = lbl_80349560;

    memset((char *)arg0 + 0x14, 0, 0x20);
    sqX0 = arg2[4];
    sqX1 = arg2[3];
    rootX = (float)mslSqrt(sqX1 * sqX1 + sqX0 * sqX0);
    sqY1 = arg2[6];
    sqY0 = arg2[5];
    dimX = (int)(lbl_80564678 * rootX);
    ySquared = sqY0 * sqY0 + sqY1 * sqY1;
    *(int *)((char *)arg0 + 0xC) = dimX;
    rootY = (float)mslSqrt(ySquared);
    dimY = (int)(lbl_80564678 * rootY);
    *(int *)((char *)arg0 + 0x10) = dimY;
    if (*(int *)((char *)arg0 + 0xC) < 3 ||
        *(int *)((char *)arg0 + 0x10) < 3 ||
        *(int *)((char *)arg0 + 0xC) * *(int *)((char *)arg0 + 0x10) > 0x200)
        fn_802E317C(base + 0x148, *(int *)((char *)arg0 + 0x10));
    *(void **)arg0 = operatorNewArray(*(int *)((char *)arg0 + 0x10) * (*(int *)((char *)arg0 + 0xC) * 2) * 2, base + 0x16C);
    memset(*(void **)arg0, 0, *(int *)((char *)arg0 + 0x10) * (*(int *)((char *)arg0 + 0xC) * 4));

    stepX = waterOne / (float)(*(int *)((char *)arg0 + 0xC) - 1);
    stepY = waterOne / (float)(*(int *)((char *)arg0 + 0x10) - 1);
    data = *(int *)arg0;
    end = data + *(int *)((char *)arg0 + 0xC) * *(int *)((char *)arg0 + 0x10) * 2;
    initId = *(int *)((char *)arg1 + 0x18);
    f11 = *(float *)arg2;
    f10 = *(float *)((char *)arg2 + 4);
    f8 = *(float *)((char *)arg2 + 8);
    rx = *(float *)((char *)arg2 + 0xC);
    f7 = rx;
    f2 = *(float *)((char *)arg2 + 0x10);
    f9 = *(float *)((char *)arg2 + 8);
    f5 = *(float *)((char *)arg2 + 0x14);
    f0 = *(float *)((char *)arg2 + 0x18);
    f6 = f7 * stepX;
    f7 = f2 * stepX;
    f4 = f5 * stepY;
    f3 = f0 * stepY;
    f1 = f2 + f0;
    f1 = waterHalf * f1;
    f0 = f11 + (waterHalf * (rx + f5));
    f8 = f9 + f1;
    init0 = *(float *)arg1;
    a08 = *(float *)((char *)arg1 + 8);
    init1 = *(float *)((char *)arg1 + 4);
    a10 = *(float *)((char *)arg1 + 0x10);
    a0c = *(float *)((char *)arg1 + 0xC);
    c28 = waterZero;
    a14 = *(float *)((char *)arg1 + 0x14);
    flag0 = *((unsigned char *)arg1 + 0x1C);
    flag1 = *((unsigned char *)arg1 + 0x1D);
    *(int *)((char *)arg0 + 4) = data;
    *(int *)((char *)arg0 + 8) = end;
    *(float *)((char *)arg0 + 0x14) = init0;
    *(int *)((char *)arg0 + 0x2C) = initId;
    *(float *)((char *)arg0 + 0x1C) = a08;
    *(float *)((char *)arg0 + 0x18) = init1;
    *(float *)((char *)arg0 + 0x20) = a0c;
    *(float *)((char *)arg0 + 0x24) = a10;
    *(float *)((char *)arg0 + 0x28) = a14;
    *(unsigned char *)((char *)arg0 + 0x30) = (unsigned)flag0;
    *(unsigned char *)((char *)arg0 + 0x31) = flag1;
    *(int *)((char *)arg0 + 0x2C) = initId & 0xFFFFFF;
    *(float *)((char *)arg0 + 0x34) = c28;
    *(float *)((char *)arg0 + 0x38) = f11;
    *(float *)((char *)arg0 + 0x3C) = f10;
    *(float *)((char *)arg0 + 0x40) = f9;
    *(float *)((char *)arg0 + 0x44) = f6;
    *(float *)((char *)arg0 + 0x48) = f7;
    *(float *)((char *)arg0 + 0x50) = f3;
    *(float *)((char *)arg0 + 0x4C) = f4;
    *(float *)((char *)arg0 + 0x54) = f0;
    *(float *)((char *)arg0 + 0x58) = f10;
    *(float *)((char *)arg0 + 0x5C) = f8;
    *(float *)((char *)arg0 + 0x60) = PSQUATMultiply((float *)((char *)arg0 + 0x54), (float *)((char *)arg0 + 0x38));

    twice = *(int *)((char *)arg0 + 0xC) << 1;
    *(void **)((char *)arg0 + 0x70) = operatorNewArray(twice * 0x18, base + 0x178);
    *(void **)((char *)arg0 + 0x74) = fn_802CAC28(arg3, 0);

    f12 = *(float *)((char *)arg2 + 0xC);
    f7 = waterHalf;
    f11 = waterZero;
    f10 = *(float *)((char *)arg2 + 0x10);
    f2 = f12 * f7;
    f1 = *(float *)arg2;
    f9 = *(float *)((char *)arg2 + 0x14);
    f8 = *(float *)((char *)arg2 + 0x18);
    f6 = f1 + f2;
    f3 = f10 * f7;
    f5 = f11 * f7;
    f0 = *(float *)((char *)arg2 + 4);
    f1 = f6 + f9 * f7;
    f4 = *(float *)((char *)arg2 + 8) + f3;
    f0 = f0 + f5;
    scratch[0] = f1;
    scratch[2] = f4 + f8 * f7;
    scratch[1] = f0 + f5;
    createPuddleEntry(scratch, *(float *)((char *)arg0 + 0x60), f1, f4, f0, f5, f6, f7, f8, f9, f10, f11, f12, f11, f12);
    return arg0;
}
void *destroyWaterPool(void *pool, int deleteSelf) {
    /* Release the texture ref and owned buffers of one water pool; when deleteSelf > 0 also free the pool object itself. */
#define freeCppObject fn_80128668  /* C++ "new" deallocator: MemFreeRing(obj, 3) */
    if (pool) {
        releaseTextureRef(*(int *)((char *)pool + 0x74));
        freeNewArrayBlock(*(int *)((char *)pool + 0x70));
        freeNewArrayBlock(*(int *)pool);
        if (deleteSelf > 0) freeCppObject(pool);
    }
#undef freeCppObject
    return pool;
}

extern float GetPlayerSpeed(int);
extern float DrawList_squaredDistanceToCamera(void *);
extern int isPointInViewVolumeNoStatus(void *);
extern float kWaterPoolMinSeparation;
extern unsigned char effectVtable[];
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* True when a water pool is closer than (kWaterPoolMinSeparation + the pool's radius) given the player's speed and its position is inside the view volume. */ int isWaterPoolNearCamera(void *pool) {
    register void *object = pool;
    register float temp_f31;
    register float temp_f2;
    register float temp_f0;
    register float temp_f1;
    register int visible;
    float distanceSquared;
    temp_f31 = GetPlayerSpeed(-1);
    temp_f31 = temp_f31 * temp_f31;
    temp_f2 = DrawList_squaredDistanceToCamera((char *)object + 0x54);
    distanceSquared = temp_f2 * temp_f31;
    temp_f2 = distanceSquared;
    temp_f0 = kWaterPoolMinSeparation;
    temp_f1 = *(float *)((char *)object + 0x60);
    visible = 0;
    temp_f0 = temp_f0 + temp_f1;
    temp_f0 = temp_f0 * temp_f0;
    if (temp_f2 < temp_f0 &&
        isPointInViewVolumeNoStatus((void *)((unsigned int)object + 0x54)) != 0) {
        visible = 1;
    }
    return visible;
}
#pragma pop
/* Read an object's bounding sphere: its center (x/y/z at +0x54/+0x58/+0x5C)
 * into center and its radius (+0x60) into radius. */
/* Read an object's bounding sphere: center (+0x54/+0x58/+0x5C) and radius (+0x60) into the out parameters. */ void getObjectBoundingSphere(void *obj, float *centerOut, float *radiusOut) {
    centerOut[0] = *(float *)((char *)obj + 0x54);
    centerOut[1] = *(float *)((char *)obj + 0x58);
    centerOut[2] = *(float *)((char *)obj + 0x5C);
    *radiusOut = *(float *)((char *)obj + 0x60);
}

extern int randomIntBetween(int, int);
extern void addWaterRippleAt(void *, int, int, float);
extern void WaterPool_StepSurface(void *);
#pragma push
#pragma processor 750
/* Step one water pool: advance its disturbance timer, spawn a random ripple when it crosses 1.0, then run the wave simulation. */ void WaterPool_Step(int waterPool) {
    extern float randFloatBetween(float, float);
    extern void addWaterRippleAt(void *, int, int, float);
    float rippleStrength;
    int rippleRow;
    char *pool = (char *)waterPool;
    /* Advance the water pool's disturbance timer and, when it crosses 1.0,
     * spawn a random ripple within the grid and step the simulation. */
    if (*(float *)(pool + 0x34) >= 1.0f - s_floatEpsilon) {
        float range = *(float *)(pool + 0x28);
        rippleStrength = randFloatBetween(-range, range);
        rippleRow = randomIntBetween(1, *(int *)(pool + 0x10) - 2);
        addWaterRippleAt(pool, randomIntBetween(1, *(int *)(pool + 0xC) - 2), rippleRow, rippleStrength);
        *(float *)(pool + 0x34) += *(float *)(pool + 0x24) - 1.0f;
    } else {
        *(float *)(pool + 0x34) += *(float *)(pool + 0x24);
    }
    WaterPool_StepSurface(pool);
}
#pragma pop
void WaterPool_DrawSurface(void *arg0);
void WaterPool_DrawSurface(void *arg0)
{
int __repair_literal;

  int offset;
  char *source;
  int i;
  int count;
  char *other;
  char *buffers[2];
  char **bufferTable;
  int mode;
  GridRecord_8029D644 *row;
__repair_literal = 2;

  count = ((*((int *) (((char *) arg0) + 0x10))) - 1) * ((*((int *) (((char *) arg0) + 0xC))) * __repair_literal);
  {
    char *result = (char *) ((void *(*)(int, int)) DrawList_getCurrentMatrix)((*((int *) (((char *) arg0) + 0x10))) - 1, *((int *) (((char *) arg0) + 0x10)));
    *((float *) (((char *) arg0) + 0x64)) = *((float *) (result + 0x24));
    *((float *) (((char *) arg0) + 0x68)) = *((float *) (result + 0x28));
    *((float *) (((char *) arg0) + 0x6C)) = *((float *) (result + 0x2C));
  }
  DrawList_ResetAndBeginMode2(*((int *) (((char *) arg0) + 0x74)));
  if (beginDrawListPass(count) != 0)
  {
    other = *((char **) (((char *) arg0) + 0x70));
    buffers[0] = other;
    buffers[1] = other + ((*((int *) (((char *) arg0) + 0xC))) * 0x18);
    for (i = 0, offset = 0; i < (*((int *) (0xC + ((char *) arg0)))); offset += 0x18, i++)
    {
      buildWaterGridVertex(arg0, other + offset, i, 0);
    }

    bufferTable = buffers;
    for (mode = 1; mode < (*((int *) (((char *) arg0) + 0x10))); mode++)
    {
      source = bufferTable[mode & 1];
      other = bufferTable[1 - (mode & 1)];
      for (i = 0, offset = 0; i < (*((int *) (((char *) arg0) + 0xC))); offset += 0x18, i++)
      {
        buildWaterGridVertex(arg0, (void *) (((unsigned long) source) + offset), i, mode);
        row = (GridRecord_8029D644 *) (other + offset);
        {
          float f1 = *((float *) (other + offset));
          unsigned int flag = (unsigned int) (i > 0);
          float f5 = row->f14;
          float f4 = row->f10;
          float f2 = row->f4;
          float f3 = row->f8;
          int field = row->fieldC;
          updateDrawListActiveFlag(field, flag, f1, f2, f3, f4, f5);
        }
        row = (GridRecord_8029D644 *) (source + offset);
        {
          float f1 = row->f0;
          unsigned int flag = (unsigned int) (i > 0);
          float f5 = row->f14;
          float f4 = row->f10;
          float f2 = row->f4;
          float f3 = row->f8;
          int field = row->fieldC;
          updateDrawListActiveFlag(field, flag, f1, f2, f3, f4, f5);
        }
      }

    }

    DrawList_endMeshPass();
  }
  DrawList_RestoreNormalMode();
}

extern void emitWheelSplash(int, void *, int);
extern void emitVehicleSpray(void *, float *, float *, float);
/* For a vehicle inside a 3D water pool, emit wheel splashes and place an effect at its transformed position when it is within the pool radius. */ void WaterPool_VehicleSplash(int pool, void **__restrict nearRecord) {
    extern void getRenderObjectModel(int);
    extern void *mrModelGetInstanceGroupList(void);
    extern int gCarEffectIdTable[];
    extern float waterSprayRadiusScale;
    /* For a vehicle inside this 3D water pool, emit wheel splashes and place an
       effect at its transformed position. */
    char *poolObj = (char *)pool;
    char **near = (char **)nearRecord;
    char *vehicle = near[0];
    float sp[3];
    float radius = *(float *)(poolObj + 0x60);
    float offsetZ = *(float *)(vehicle + 0x2C) - *(float *)(poolObj + 0x5C);
    float offsetX = *(float *)(vehicle + 0x24) - *(float *)(poolObj + 0x54);
    float radiusSq = radius * radius;
    float offsetZSq = offsetZ * offsetZ;
    float offsetXSq = offsetX * offsetX;
    float distSq = offsetXSq + offsetZSq;
    int wheelOffset, wheelIndex;
    unsigned objectIndex;
    float *pose;
    float *matrix;
    if (distSq > radiusSq)
        return;
    for (wheelIndex = 0, wheelOffset = 0; wheelIndex < 4; wheelIndex++, wheelOffset += 0x3C) {
        if ((*(int *)(near[0] + wheelOffset + 0x9C) & 8) == 0)
            emitWheelSplash(pool, near[0], wheelIndex);
    }
    objectIndex = *(unsigned *)(near + 1);
    getRenderObjectModel(objectIndex < 8 ? gCarEffectIdTable[objectIndex] : 0);
    pose = (float *)mrModelGetInstanceGroupList();
    matrix = (float *)near[0];
    if (sp == pose + 8) {
        float x, y, z;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = matrix[3]; m11 = matrix[4]; m12 = matrix[5];
        m00 = matrix[0]; m01 = matrix[1]; m02 = matrix[2];
        m20 = matrix[6]; m21 = matrix[7]; m22 = matrix[8];
        x = pose[8]; y = pose[9]; z = pose[10];
        sp[0] = z * m20 + (x * m00 + y * m10);
        sp[1] = z * m21 + (x * m01 + y * m11);
        sp[2] = z * m22 + (x * m02 + y * m12);
    } else {
        float m00, m01, m02, m10, m11, m12, m20, m21, m22;
        m10 = matrix[3]; m00 = matrix[0]; m20 = matrix[6];
        sp[0] = pose[10] * m20 + (pose[8] * m00 + pose[9] * m10);
        m11 = matrix[4]; m01 = matrix[1]; m21 = matrix[7];
        sp[1] = pose[10] * m21 + (pose[8] * m01 + pose[9] * m11);
        m12 = matrix[5]; m02 = matrix[2]; m22 = matrix[8];
        sp[2] = pose[10] * m22 + (pose[8] * m02 + pose[9] * m12);
    }
    sp[0] += matrix[9];
    sp[1] += matrix[10];
    sp[2] += matrix[11];
    emitVehicleSpray((void *)pool, sp, (float *)(near[0] + 0x34), waterSprayRadiusScale * pose[7]);
}

#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
void WaterPool_SurfaceNormalAt(void *arg0, float *arg1, int x, int z) {
    const float one = 1.0f;
    extern float waterZero, waterOne, waterHalf, waterNormalScale;
    extern void PSVECNormalize(float *, float *);
    int width;

    if (x == 0)
        goto border;
    width = *(int *)((char *)arg0 + 0xC);
    if (x == width - 1)
        goto border;
    if (!z)
        goto border;
    if (z != *(int *)((char *)arg0 + 0x10) - 1)
        goto calculate;

border:
    {
        float y;
        float x0;
        x0 = waterZero;
        y = waterOne;
        arg1[0] = x0;
        arg1[1] = y;
        arg1[2] = x0;
    }
    goto done;

calculate:
    {
        int row;
        int base;
        volatile short *heights;
        int north, east, south, west;
        float dx, dz, nx, nz;

        row = z * width;
        heights = *(short **) ((char *)arg0 + 4);
        base = x + row;
        north = ((short *) heights)[x + (z - 1) * width];
        east = ((short *) heights)[base + 1];
        south = ((short *) heights)[x + (z + 1) * width];
        west = ((short *) heights)[base - 1];
        dz = waterHalf * (float)(west - east);
        dx = waterHalf * (float)(north - south);
        nx = waterNormalScale * dz;
        nz = waterNormalScale * dx;
        arg1[0] = nx * *(float *)((char *)arg0 + 0x44) + nz * *(float *)((char *)arg0 + 0x4C);
        arg1[1] = (waterOne - nx * nx) + (waterOne - nz * nz);
        arg1[2] = nx * *(float *)((char *)arg0 + 0x48) + nz * *(float *)((char *)arg0 + 0x50);
        PSVECNormalize(arg1, arg1);
    }
done:
    ;
}

extern float PSVECDotProduct(float *, float *);
extern float lbl_80564690;
#pragma push
#pragma scheduling on
void buildWaterGridVertex(void *arg0, void *arg1, int x, int z) {
    extern double mslSqrt(float);
    extern float waterNormalScale;
    extern void PSVECNormalize(float *, float *);
    char *p = (char *)arg0;
    float *out = (float *)arg1;
    float normal[3];
    float diff[3];
    float proj[3];
    short *heights = *(short **)(p + 4);
    float len, scale, ysq;
    int lo, hi;
    float vx, vy, vz;

    vz = *(float *)(p + 0x40) + (float)x * *(float *)(p + 0x48) + (float)z * *(float *)(p + 0x50);
    vy = *(float *)(p + 0x3C) + (1.0f / 65535.0f) * (*(float *)(p + 0x14) * (float)heights[x + z * *(int *)(p + 0xC)]);
    vx = *(float *)(p + 0x38) + (float)x * *(float *)(p + 0x44) + (float)z * *(float *)(p + 0x4C);
    out[2] = vz;
    out[1] = vy;
    out[0] = vx;
    WaterPool_SurfaceNormalAt(arg0, normal, x, z);
    diff[0] = out[0] - *(float *)(p + 0x64);
    diff[1] = out[1] - *(float *)(p + 0x68);
    diff[2] = out[2] - *(float *)(p + 0x6C);
    scale = -2.0f * PSVECDotProduct(normal, diff);
    proj[0] = diff[0] + normal[0] * scale;
    proj[1] = diff[1] + normal[1] * scale;
    proj[2] = diff[2] + normal[2] * scale;
    PSVECNormalize(proj, proj);
    {
        float xz = proj[0] * proj[0] + proj[2] * proj[2];
        ysq = 1.0f + proj[1];
        len = (float)mslSqrt(ysq * ysq + xz);
    }
    scale = 0.5f / len;
    out[4] = 0.5f + proj[0] * scale;
    out[5] = 0.5f + proj[2] * scale;
    lo = *(unsigned char *)(p + 0x30);
    hi = *(unsigned char *)(p + 0x31);
    *(int *)(out + 3) = *(int *)(p + 0x2C) |
        ((lo + (int)((float)(hi - lo) * (1.0f - proj[1] * proj[1]))) << 24);
}
#pragma pop
extern float lbl_8056462C, waterTenth, lbl_80564640, waterOne, lbl_80564694, lbl_80564698;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
void WaterPool_StepSurface(void *arg0)
{
  unsigned char *base = (unsigned char *) arg0;
  int rowPlus;
  int rowMinus;
  short *cell;
  short *dst;
  int width;
  int y;
  int x;
  int index;
  int indexPlus;
  int indexMinus;
  int neighbors;
  int lowClamp;
  int clamped;
  float scale;
  float coeff;
  float amp;
  float waveSquared;
  float wave;
  float center;
  float result;
  scale = waterTenth * (*((float *) (base + 0x20)));
  center = lbl_8056462C + scale;
  amp = ((float (*)(float, float)) readFrameTime)(scale, waterTenth);
  x = 1;
  coeff = lbl_80564694 * (waterOne - (*((float *) (base + 0x1C))));
  amp = coeff * amp;
  waveSquared = amp * amp;
  wave = lbl_80564640 - (lbl_80564698 * waveSquared);
  while (x < ((*((int *) (base + 0x10))) - 1))
  {
    rowPlus = x + 1;
    rowMinus = x - 1;
    y = 1;
    while (y < ((width = *((int *) (base + 0xC))) - 1))
    {
      index = y + (x * width);
      indexPlus = y + (rowPlus * width);
      indexMinus = y + (rowMinus * width);
      dst = *((short **) (base + 8));
      result = wave * ((float) (*((short **) (base + 4)))[index]);
      cell = (*((short **) (base + 4))) + index;
      neighbors = ((cell[1] + cell[-1]) + (*((short **) (base + 4)))[indexPlus]) + (*((short **) (base + 4)))[indexMinus];
      result = result + (waveSquared * ((float) neighbors));
      result = result - ((float) dst[index]);
      result = center * result;
      lowClamp = -32768;
      if (((int) result) > (-32768))
      {
        lowClamp = (int) result;
      }
      clamped = 32767;
      if (lowClamp < 32767)
      {
        clamped = lowClamp;
      }
      dst[index] = (short) clamped;
      ++y;
    }

    ++x;
  }

  dst = *((short **) (base + 8));
  *((short **) (base + 8)) = (*((short **) (base + 4)));
  *((short **) (base + 4)) = dst;
}
#pragma pop

extern float readFrameTime(void);
extern void WaterPool_Step(int);
extern float s_floatEpsilon;
extern void loadWaterConfig(void);
extern void buildWaterPools(void);
extern void loadShallowWaterAreas(void);
extern void createWaterSplashEmitter(void);
extern void checkWaterPoolSeparation(void);
extern int isSplashSystemActive(void);
extern int numShallowWaterAreas;
extern int lbl_8055F7FC;
extern void registerCarCallback(void *);
extern void waterSplashCallback(void *, int);
extern float lbl_8056469C;
#pragma push
#pragma scheduling 603
/* Add a ripple disturbance to the water surface heightmap at (col, row): shift sample +0x4's 16-bit value by strength*32767 and clamp to short range. */ void addWaterRippleAt(void *pool, int col, int row, float strength)
{
    int stride = *(int *)((char *)pool + 0xC);
    short *data = *(short **)((char *)pool + 0x4);
    int index = col + row * stride;
    int value = (int)(data[index] + strength * 32767.0f);
    int low = (value > -32768) ? value : -32768;
    data[index] = (short)((low < 32767) ? low : 32767);
}
int WaterPool_ContainsPoint(void *arg0, void *arg1)
{
  extern float lbl_805646A0;
  extern float waterHalf;
  extern float waterTenth;
  float delta[2];
  float x = (*((float *) arg1)) - (*((float *) (((char *) arg0) + 0x38)));
  float z = (*((float *) (((char *) arg1) + 8))) - (*((float *) (((char *) arg0) + 0x40)));
  float v = (x * (*((float *) (((char *) arg0) + 0x4C)))) + (z * (*((float *) (((char *) arg0) + 0x50))));
  float upper = ((float) (*((int *) (((char *) arg0) + 0xC)))) - lbl_805646A0;
  int result;
  int inside = 0;
  float u = (x * (*((float *) (((char *) arg0) + 0x44)))) + (z * (*((float *) (((char *) arg0) + 0x48))));
  int test = 0;
  result = 0;
  delta[0] = x;
  delta[1] = z;
  if ((u >= (waterHalf - s_floatEpsilon)) && (u <= (upper + s_floatEpsilon)))
  {
    test = 1;
  }
  if (test)
  {
    float upper2 = ((float) (*((int *) (((char *) arg0) + 0x10)))) - lbl_805646A0;
    test = 0;
    if ((v >= (waterHalf - s_floatEpsilon)) && (v <= (upper2 + s_floatEpsilon)))
    {
      test = 1;
    }
    if (test)
    {
      inside = 1;
    }
  }
  if (inside && ((*((float *) (((char *) arg1) + 4))) < ((*((float *) (((char *) arg0) + 0x3C))) - waterTenth)))
  {
    result = 1;
  }
  return result;
}
void emitVehicleSpray(void *arg0, float *pos, float *vel, float radius) {
 extern double mslSqrt(float);
 extern float randFloatBetween(float,float);
 extern void emitEffectEntryFullSpread(int,float *,float *);
 float origin[3], outpos[3], outvel[3], delta[2], direction[2], hit[2], perpendicular[2];
 extern float waterZero,waterTenth,lbl_80564640,lbl_8056464C,waterOne,waterHalf,lbl_8056466C,lbl_80564670,lbl_80564698,lbl_805646A4;
 float cap, lift;
 float height, reach, length, inv, scale, x, z, vertical;
 int iz, count, ix, i;
 register char *obj = arg0;
 float posY = pos[1];
 height = *(float *)(obj+0x3c);
 if (posY-radius > height-0.1f) return;
 {
   float vx = vel[0];
   float vz = vel[2];
   register float magnitude = vx * vx + vz * vz;
   delta[1] = pos[2] - *(float *)(obj + 0x40);
   delta[0] = pos[0] - *(float *)(obj + 0x38);
   direction[0] = vx;
   direction[1] = vz;
   if ((float)__fabs(magnitude) <= s_floatEpsilon) return;
 }
 x=pos[1]-height;
 reach=mslSqrt(radius*radius-x*x);
 length=mslSqrt(direction[0]*direction[0]+direction[1]*direction[1]);
 inv=1.0f/length;
 scale=reach*inv;
 { __typeof__(direction[0]) t0 = direction[0], t1 = delta[0]; hit[0] = t1+t0*scale; }
 { __typeof__(direction[1]) t0 = direction[1], t1 = delta[1]; hit[1] = t1+t0*scale; }
 x=hit[0]**(float *)(obj+0x44)+hit[1]**(float *)(obj+0x48);
 ix=(int)(x<0.0f ? x-0.5f : 0.5f+x);
 z=hit[0]**(float *)(obj+0x4c)+hit[1]**(float *)(obj+0x50);
 iz=(int)(z<0.0f ? z-0.5f : 0.5f+z);
 if (1 > ix || ix >= *(int *)(obj+0xc)-1 || 1 > iz || iz >= *(int *)(obj+0x10)-1) return;
 {
 float spread;
 x=direction[1]*inv;
 (*(short **)(obj+4))[ix+iz**(int *)(obj+0xc)]=-32768;
 { __typeof__(hit[1]) __load_first = hit[1]; origin[2] = *(float *)(obj+0x40) + __load_first; }
 origin[1]=0.25f+*(float *)(obj+0x3c);
 origin[0]=*(float *)(obj+0x38)+hit[0];
 perpendicular[0]=x;
 perpendicular[1]=direction[0]*inv;
 spread=2.0f < 0.125f*length ? 2.0f : 0.125f*length;
 count=(int)(0.25f*length)<10 ? (int)(0.25f*length):10;
 for(i=0;i<count;i++) {
   x=origin[2]+perpendicular[1]*randFloatBetween(-0.5f,0.5f);
   cap=origin[1];
   lift=perpendicular[0]*randFloatBetween(-0.5f,0.5f);
   outpos[1]=cap; outpos[2]=x; outpos[0]=origin[0]+lift;
   z=direction[1]+perpendicular[1]*(4.0f*randFloatBetween(-spread,spread));
   x=3.0f<0.1f*length?3.0f:0.1f*length;
   x=x+2.0f*randFloatBetween(0.0f,spread);
   scale=4.0f*randFloatBetween(-spread,spread);
   outvel[1]=x; outvel[2]=z; outvel[0]=direction[0]+perpendicular[0]*scale;
   emitEffectEntryFullSpread(waterSplashEmitter,outpos,outvel);
 }
 }
}
extern float randFloatBetween(float, float);
extern void emitEffectEntryJittered(int, float *, float *, float);
extern int WaterPool_ContainsPoint();
extern float waterZero;
extern float waterTenth;
extern float waterOne;
extern float waterHalf;
extern float waterMinusOne;
extern float waterFifth;
extern float waterFive;
extern float waterPi;
/* Transform wheel `wheelIndex`'s local position by the vehicle pose matrix and, when the wheel is inside the pool (WaterPool_ContainsPoint), emit a jittered water splash at that point. */
void emitWheelSplash(int pool, void *vehicle, int wheelIndex)
{
  struct Splash
  {
    float velX;
    float velY;
    float velZ;
    float posX;
    float posY;
    float posZ;
  } s;
  float *pose = (float *) vehicle;
  float *wheel = (float *) (((char *) vehicle + 0x70) + (wheelIndex * 0x3C));
  float savedZ;
  float savedY;
  float spreadScale;
  float speedScale;
  float sideSign;
  float jitterSign;
  float spinScale;
  if (((unsigned char *) (&s.posX)) == ((unsigned char *) wheel))
  {
    float x;
    float y;
    float z;
    float m00;
    float m10;
    float m20;
    float m01;
    float m11;
    float m21;
    float m02;
    float m12;
    float m22;
    m10 = pose[3]; m11 = pose[4]; m12 = pose[5];
    m00 = pose[0]; m01 = pose[1]; m02 = pose[2];
    m20 = pose[6]; m21 = pose[7]; m22 = pose[8];
    x = wheel[0]; y = wheel[1]; z = wheel[2];
    s.posX = (z * m20) + ((x * m00) + (y * m10));
    s.posY = (z * m21) + ((x * m01) + (y * m11));
    s.posZ = (z * m22) + ((x * m02) + (y * m12));
  }
  else
  {
    float m00;
    float m10;
    float m20;
    float m01;
    float m11;
    float m21;
    float m02;
    float m12;
    float m22;
    m10 = pose[3]; m00 = pose[0]; m20 = pose[6];
    s.posX = (wheel[2] * m20) + ((wheel[0] * m00) + (wheel[1] * m10));
    m11 = pose[4]; m01 = pose[1]; m21 = pose[7];
    s.posY = (wheel[2] * m21) + ((wheel[0] * m01) + (wheel[1] * m11));
    m12 = pose[5]; m02 = pose[2]; m22 = pose[8];
    s.posZ = (wheel[2] * m22) + ((wheel[0] * m02) + (wheel[1] * m12));
  }
  savedY = s.posY; savedZ = s.posZ;
  s.posX += pose[9];
  s.posY = savedY + pose[10];
  s.posZ = savedZ + pose[11];
  if (WaterPool_ContainsPoint((void *) pool, &s.posX))
  {
    s.posY += waterHalf;
    if ((*((float *) wheel)) > waterZero)
    {
      sideSign = waterOne;
    }
    else
    {
      sideSign = waterMinusOne;
    }
    spinScale = waterFive;
    spreadScale = waterFifth + (waterTenth * (pose[20] * sideSign));
    s.velX = pose[13] + (pose[0] * spreadScale);
    s.velY = pose[14] + (pose[1] * spreadScale);
    s.velZ = pose[15] + (pose[2] * spreadScale);
    speedScale = waterFifth + (waterTenth * pose[20]);
    spinScale = (spinScale < speedScale) ? (spinScale) : (speedScale);
    s.velX += pose[3] * spinScale;
    s.velY += pose[4] * spinScale;
    s.velZ += pose[5] * spinScale;
    if ((*((float *) wheel)) > waterZero)
    {
      jitterSign = waterOne;
    }
    else
    {
      jitterSign = waterMinusOne;
    }
    emitEffectEntryJittered(waterSplashEmitter, &s.posX, &s.velX, (-jitterSign) * randFloatBetween(waterZero, waterPi));
  }
}

#pragma push
#pragma scheduling on
void *initShallowWaterArea(void *arg0, void *arg1, int arg2) {
    float *in;
    float *out;
    float u[3];
    float v[3];
    float q[3];
    float x, y, z;
    float b, c, d, e, f;
    float qx, qy, qz;
    float half;
    float scale;
    out = (float *)arg0;
    in = (float *)arg1;
    x = in[0];
    y = in[1];
    z = in[2];
    half = waterZero;
    scale = waterHalf;
    u[0] = in[3];
    u[1] = waterZero;
    u[2] = in[4];
    v[0] = in[5];
    v[1] = waterZero;
    v[2] = in[6];
    half = x + u[0];
    b = y + u[1];
    c = z + u[2];
    d = v[1] + b;
    e = half + v[0];
    f = c + v[2];
    qx = scale * (d - y);
    qy = scale * (e - x);
    qz = scale * (f - z);
    out[0] = x;
    out[2] = z;
    out[1] = y;
    out[4] = b;
    out[3] = half;
    out[5] = c;
    out[6] = x + v[0];
    out[7] = y + v[1];
    out[8] = z + v[2];
    out[9] = e;
    out[10] = d;
    out[11] = f;
    q[0] = x + qy;
    q[1] = y + qx;
    q[2] = z + qz;
    out[12] = q[0];
    out[14] = q[2];
    out[13] = q[1];
    out[15] = PSQUATMultiply(out, out + 12);
    ((int *)arg0)[16] = (int)RegisterTextureByName(arg2, 0);
    return arg0;
}
void *__dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv_8029E888(void *self, int shouldDelete) {
    /* Destroys a J2DAnmTexPatternTIMGPointer instance and optionally deletes it. */
    if (self != 0) {
        releaseTextureRef(*(int *)((char *)self + 0x40));
        if (shouldDelete > 0)
            fn_80128668(self);
    }
    return self;
}

extern void *DrawList_getCurrentMatrix(void);
extern void DrawList_ResetAndBeginMode2(int);
extern int beginDrawListPass(int);
extern void DrawList_endMeshPass(void);
extern void DrawList_RestoreNormalMode(void);
extern void updateDrawListActiveFlag(int, unsigned int, float, float, float, float, float);
extern float waterOne, waterHalf;
#pragma push
#pragma scheduling 603
void renderShallowWaterArea(float *arg0, int arg1) {
int __repair_literal;

    extern void PSVECNormalize(float *, float *);
    extern double mslSqrt(float);
    struct Vec3 { float x, y, z; };
    struct ReverseVec3 { float z, y, x; };
    struct ReverseVec3 center;
    struct Vec3 diff;
    struct Vec3 sp8;
    float f31, f30, radius, norm;
    float cx, cy, cz;
    int i;
    int a, b;
    DrawList_ResetAndBeginMode2(*(int *)((char *)arg0 + 0x40));
    if (beginDrawListPass(4) != 0) {
        struct ReverseVec3 *view;
        view = (struct ReverseVec3 *)((char *)DrawList_getCurrentMatrix() + 0x24);
        center = *view;
        f30 = waterOne;
        i = 0;
        cz = center.z;
        cy = center.y;
        cx = center.x;
        f31 = waterHalf;
        do {
            diff.y = arg0[1] - cy;
            diff.x = arg0[0] - cz;
            diff.z = arg0[2] - cx;
            sp8.x = diff.x;
            sp8.z = diff.z;
            sp8.y = -diff.y;
            PSVECNormalize((float *)&sp8, (float *)&sp8);
            {
                float z2 = sp8.z * sp8.z;
                float x2 = sp8.x * sp8.x;
                float y = f30 + sp8.y;
                radius = y * y + ((float) (x2 + z2));
                norm = (float)mslSqrt(radius);
                norm = f31 / norm;
__repair_literal = 1;

                a = (i > __repair_literal);
                {
                    float az = f31 + sp8.z * norm;
                    float ax = f31 + sp8.x * norm;
                    updateDrawListActiveFlag(-1, a, arg0[0], arg0[1], arg0[2], ax, az);
                }
            }
            i++;
            arg0 += 3;
        } while ((unsigned int)i < 4);
        DrawList_endMeshPass();
    }
    DrawList_RestoreNormalMode();
}
extern void spawnWaterContactSplash(void *, void *, int);
extern float lbl_805646A8;
#pragma scheduling on
/* If the target's XZ position is within the water area's radius (+0x30/+0x38 center, +0x3C radius), spawn a water contact splash at each of the target's 4 water-contact points whose flag at +0x9C (bit 3) is clear. */ void spawnWaterContactSplashesIfNear(void *area, void **__restrict targetRef) {
    /* If target (*targetRef) is within area's XZ radius, test each of its 4
     * 0x3C-byte entries (flag at +0x9C, bit 3 clear) against area via spawnWaterContactSplash. */
    void *target = *targetRef;
    float radius, areaX, targetX, areaZ, targetZ, radiusSq, dz, dx, dzSq, dxSq, distSq;
    int offset, index;

    radius = *(float *)((char *)area + 0x3C);
    targetZ = *(float *)((char *)target + 0x2C);
    areaZ = *(float *)((char *)area + 0x38);
    radiusSq = radius * radius;
    targetX = *(float *)((char *)target + 0x24);
    areaX = *(float *)((char *)area + 0x30);
    dz = targetZ - areaZ;
    dx = targetX - areaX;
    dzSq = dz * dz;
    dxSq = dx * dx;
    distSq = dxSq + dzSq;
    if (!(distSq > radiusSq)) {
        index = 0;
        offset = 0;
        do {
            void *base = *targetRef;
            if (!(*(unsigned int *)((char *)base + offset + 0x9C) & 8))
                ((void (*)(void *, void *, int))spawnWaterContactSplash)(area, base, index);
            index++;
            offset += 0x3C;
        } while (index < 4);
    }
}
#pragma scheduling on
/* Returns nonzero when this object's world position is within 150 units of the
 * reference point and passes the view-volume test at its stored tolerance. */
/* True when a shallow water area's world point (x/y/z at +0x30) is within 150 units of the camera and that point passes the view-volume test at the area's tolerance (+0x3C); renderWater uses it to pick areas that spawn splashes. */ int isShallowWaterAreaNearCamera(void *object) {
    register float maxDistanceSq = 22500.0f;
    int inView = 0;

    if (DrawList_squaredDistanceToCamera((char *)object + 0x30) < maxDistanceSq) {
        void *position = (char *)object + 0x18;
        float tolerance = *(float *)((char *)object + 0x3C);
        position = (char *)position + 0x18;
        if (((int (*)(void *, float))isPointInViewVolumeNoStatus)(position, tolerance) != 0) {
            inView = 1;
        }
    }
    return inView;
}
/* Whether point (x,y,z) is inside water area's XZ footprint and below its surface.
 * The footprint is the box spanned by the corners area[0..2] and area[9..11] (x,z
 * ranges taken in either order), widened by the float epsilon s_floatEpsilon
 * (2^-23); the surface is area[1] - 0.1f (waterTenth). Callers use it to decide
 * whether a water splash should be emitted at the point. */

/* True when pos (world x,y,z) lies inside water area's XZ footprint (widened by FLT_EPSILON) and below its surface (area[1] - 0.1f). */ int isPointInWaterArea(void *area, void *pos)
{
  float *region = (float *) area;
  float *point = (float *) pos;
  float testCoord;
  float maxX;
  float minX;
  float maxZ;
  float minZ;
  int inXRange;
  int result = 0;
  int inXZBounds = 0;
  float bound = region[9];
  if (region[0] > bound)
  {
    maxX = region[0];
  }
  else
  {
    maxX = bound;
  }
  bound = region[9];
  if (region[0] < bound)
  {
    minX = region[0];
  }
  else
  {
    minX = bound;
  }
  testCoord = point[0];
  inXRange = 0;
  if ((testCoord >= (minX - s_floatEpsilon)) && (testCoord <= (maxX + s_floatEpsilon)))
  {
    inXRange = 1;
  }
  if (inXRange)
  {
    int inZRange;
    bound = region[11];
    if (region[2] > bound)
    {
      maxZ = region[2];
    }
    else
    {
      maxZ = bound;
    }
    bound = region[11];
    if (region[2] < bound)
    {
      minZ = region[2];
    }
    else
    {
      minZ = bound;
    }
    testCoord = point[2];
    inZRange = 0;
    if ((testCoord >= (minZ - s_floatEpsilon)) && (testCoord <= (maxZ + s_floatEpsilon)))
    {
      inZRange = 1;
    }
    if (inZRange)
    {
      inXZBounds = 1;
    }
  }
  if (inXZBounds && (point[1] < (region[1] - waterTenth)))
  {
    result = 1;
  }
  return result;
}

/* Emit a water splash at one of an object's four water-contact points.
 * "object" is a pose: a 3x3 basis at [0..8] plus its world position at [9..11];
 * the contact point for "pointIndex" is the float triple at +0x70 + pointIndex*0x3C.
 * The point is rotated into world space and translated by the pose position, then
 * tested against the water area. When it lies inside the water, a jittered line of
 * splash particles is emitted from the point toward a target offset sideways and
 * forward by pose[20]-scaled distances, the side sign coming from the point's own X.
 * contactPointAlias/matrixElement/pointBase repeat the point address and a matrix
 * element only to keep MWCC's register allocation identical to the original. */
void spawnWaterContactSplash(void *area, void *object, int pointIndex)
{
  struct Locals
  {
    float startX;
    float startY;
    float startZ;
    float worldX;
    float worldY;
    float worldZ;
  } splash;
  float *pose = (float *) object;
  float *contactPoint = (float *) ((((char *) object) + (pointIndex * 0x3C)) + 0x70);
  float worldZCopy;
  float worldYCopy;
  float sideDistance;
  float maxForwardDistance;
  float sideSign;
  float emitSideSign;
  float *contactPointAlias;
  float forwardDistance;
  float matrixElement;
  char *pointBase;
  contactPointAlias = &((float *) ((((char *) object) + (pointIndex * 0x3C)) + 0x70))[0];
  if (((unsigned char *) (&splash.worldX)) == ((unsigned char *) ((float *) ((((char *) object) + (pointIndex * 0x3C)) + 0x70))))
  {
    float pointX;
    float pointY;
    float pointZ;
    float m00;
    float m10;
    float m20;
    float m01;
    float m11;
    float m21;
    float m02;
    float m12;
    float m22;
    m10 = pose[3];
    m11 = pose[4];
    m12 = pose[5];
    m00 = pose[0];
    m01 = pose[1];
    m02 = pose[2];
    m20 = pose[6];
    m21 = pose[7];
    m22 = pose[8];
    pointX = contactPoint[0];
    pointY = contactPoint[1];
    pointZ = contactPoint[2];
    splash.worldX = (pointZ * m20) + ((pointX * m00) + (pointY * m10));
    splash.worldY = (pointZ * m21) + ((pointX * m01) + (pointY * m11));
    splash.worldZ = (pointZ * m22) + ((pointX * m02) + (pointY * m12));
  }
  else
  {
    float m00;
    float m01;
    float m02;
    float m10;
    float m11;
    float m12;
    float m20;
    float m21;
    float m22;
    m10 = pose[3];
    m00 = pose[0];
    m20 = pose[6];
    splash.worldX = (contactPoint[2] * m20) + (((*contactPointAlias) * m00) + (((float *) ((((char *) object) + (pointIndex * 0x3C)) + 0x70))[1] * (matrixElement = m10)));
    m11 = pose[4];
    m01 = pose[1];
    m21 = pose[7];
    splash.worldY = (contactPoint[2] * m21) + (((*contactPointAlias) * m01) + (((float *) ((((char *) object) + (pointIndex * 0x3C)) + 0x70))[1] * (matrixElement = m11)));
    m12 = pose[5];
    m02 = pose[2];
    m22 = pose[8];
    pointBase = ((char *) object) + (pointIndex * 0x3C);
    splash.worldZ = (contactPoint[2] * m22) + (((*contactPointAlias) * m02) + (contactPoint[1] * m12));
  }
  worldYCopy = splash.worldY;
  worldZCopy = splash.worldZ;
  splash.worldX += pose[9];
  splash.worldY = worldYCopy + pose[10];
  splash.worldZ = worldZCopy + pose[11];
  if (isPointInWaterArea(area, &splash.worldX))
  {
    splash.worldY += waterHalf;
    if ((*((float *) contactPoint)) > waterZero)
    {
      sideSign = waterOne;
    }
    else
    {
      sideSign = waterMinusOne;
    }
    forwardDistance = waterFive;
    sideDistance = waterFifth + (waterTenth * (pose[20] * sideSign));
    splash.startX = pose[13] + (pose[0] * sideDistance);
    splash.startY = pose[14] + (pose[1] * sideDistance);
    splash.startZ = pose[15] + (pose[2] * sideDistance);
    maxForwardDistance = waterFifth + (waterTenth * pose[20]);
    forwardDistance = (forwardDistance < maxForwardDistance) ? (forwardDistance) : (maxForwardDistance);
    splash.startX += pose[3] * forwardDistance;
    splash.startY += pose[4] * forwardDistance;
    splash.startZ += pose[5] * forwardDistance;
    if ((*((float *) ((float *) ((((char *) object) + (pointIndex * 0x3C)) + 0x70)))) > waterZero)
    {
      emitSideSign = waterOne;
    }
    else
    {
      emitSideSign = waterMinusOne;
    }
    emitEffectEntryJittered(waterSplashEmitter, &splash.worldX, &splash.startX, (-emitSideSign) * randFloatBetween(waterZero, waterPi));
  }
}

/* Default virtual-method stub in the nw4r::ef effect vtable: returns 0 (false). */
/* Default virtual-method stub in the nw4r::ef effect vtable: returns 0 (false). */ int effectQueryFalseStub(void) {
    return 0;
}

/* No-op nw4r::ef::Effect virtual cleanup hook: invoked from the Effect
 * destructor (__dt__Q34nw4r2ef6EffectFv_8029C3F0) after restoring the vtable; this build leaves it empty. */
/* Empty nw4r::ef::Effect virtual cleanup hook invoked from the Effect destructor after restoring the vtable; does nothing in this build. */ void noopEffectCleanupHook(void *effect) {
}

/* Empty nw4r::ef::Effect virtual hook; reached through the noopEffectVirtualHookThunk wrapper
 * and left as a no-op in this build. */
/* Empty nw4r::ef::Effect virtual hook reached through the wrapper thunk; no-op in this build. */ void noopEffectVirtualHook(void) {
}

/* Empty nw4r::ef::Effect virtual hook; reached through the noopEffectVirtualThunk1C wrapper
 * and left as a no-op in this build. */
/* Empty nw4r::ef::Effect virtual hook at vtable slot 0x80349780+0x1C; no-op in this build. */ /* Empty nw4r::ef::Effect virtual hook at vtable slot 0x80349780+0x1C; no-op in this build. */ void noopEffectVirtualHook1C(void) {
}

/* nw4r::ef::Effect virtual getter (vtable slot effectVtable+0xC): returns this
   effect's 32-bit field at offset 0x10. */
/* nw4r::ef::Effect virtual getter (vtable effectVtable slot +0xC): return the int field at offset 0x10. */ int getEffectField0x10(void *effect) {
    return ((int *)effect)[4];
}

/* nw4r::ef::Effect virtual getter: returns this effect's 32-bit field at offset 0x64. */
/* nw4r::ef::Effect virtual getter: return the int field at offset 0x64. */ int getEffectField0x64(void *effect) {
    return *(int *)((char *)effect + 0x64);
}

#pragma dont_inline on
/* Thunk in the nw4r::ef::Effect vtable (slot effectVtable+0x18): forwards to the
 * empty virtual hook noopEffectVirtualHook, a no-op in this build. */
/* Thunk in the nw4r::ef::Effect vtable that forwards to the empty virtual hook noopEffectVirtualHook; a no-op in this build. */ void noopEffectVirtualHookThunk(void) {
    noopEffectVirtualHook();
}
/* Thunk in the nw4r::ef::Effect vtable (slot effectVtable+0x1C): forwards to the
 * empty virtual hook noopEffectVirtualHook1C, a no-op in this build. */
/* Vtable thunk for nw4r::ef::Effect slot effectVtable+0x1C; forwards to the no-op hook noopEffectVirtualHook1C. */ void noopEffectVirtualThunk1C(void) {
    noopEffectVirtualHook1C();
}
#pragma dont_inline reset
/* Set the nw4r::ef::Effect boolean flag at +0x68 (paired with clearEffectFlag68/getEffectFlag68, which clear and read it). */
void setEffectFlag68(void *effect) {
    *((unsigned char *)effect + 0x68) = 1;
}

/* Clear the nw4r::ef effect's boolean flag at +0x68 (paired with setEffectFlag68 and getEffectFlag68). */
void clearEffectFlag68(void *effect) {
    *((unsigned char *)effect + 0x68) = 0;
}

/* nw4r::ef::Effect virtual getter: returns this effect's boolean flag at +0x68
   (paired with setEffectFlag68/clearEffectFlag68, which set and clear it). */
/* nw4r::ef::Effect virtual getter: return the effect's boolean flag byte at +0x68 (setEffectFlag68/clearEffectFlag68 write it). */ int getEffectFlag68(void *effect) {
    return *(unsigned char *)((char *)effect + 0x68);
}
extern float readFrameTime(void);
extern void WaterPool_Step(int);
extern float s_floatEpsilon;
extern void loadWaterConfig(void);
extern void buildWaterPools(void);
extern void loadShallowWaterAreas(void);
extern void createWaterSplashEmitter(void);
extern void checkWaterPoolSeparation(void);
extern int isSplashSystemActive(void);
extern int numShallowWaterAreas;
extern int lbl_8055F7FC;
extern void registerCarCallback(void *);
extern void waterSplashCallback(void *, int);
extern float lbl_8056469C;
