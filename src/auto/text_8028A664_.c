// Code of main that had no source file yet: decomp.wtf gave it this one.
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
extern void shardNoOpConstructor(void);

struct Vec3i { s32 a, b, c; };
extern f32 readFrameTime(void);
extern s32 randomIntBelow(s32);
extern f32 randFloatBetween(f32, f32);
extern void PSVECNormalize(f32 *, f32 *);
extern f64 fabs(f64);
extern f32 s_floatEpsilon[];
extern f32 kScalarHalf, kScalarOne, lbl_80564334, lbl_80564338, lbl_8056433C;
extern f32 lbl_80564340, lbl_80564344, lbl_80564348, lbl_80564350, lbl_80564354;
extern f32 lbl_80564358, lbl_8056435C, lbl_80564360;
extern f32 kScalarFive, lbl_805643BC, lbl_805643C0, lbl_805643C4;
extern f32 dotProduct3(f32, f32, f32, f32, f32, f32);
extern s32 beginDrawListPass(s32);
extern void updateDrawListActiveFlag();
extern void DrawList_endMeshPass(void);
#define FLD(p, off) (*(f32 *)((u8 *)(p) + (off)))

struct V3 { f32 x, y, z; };
static inline void XfmV3(f32 *m, struct V3 *src, struct V3 *dst) {
    if (src == dst) {
        f32 x = src->x, y = src->y, z = src->z;
        f32 o0 = z * m[6] + (x * m[0] + y * m[3]);
        f32 o1 = z * m[7] + (x * m[1] + y * m[4]);
        f32 o2 = z * m[8] + (x * m[2] + y * m[5]);
        dst->x = o0;
        dst->y = o1;
        dst->z = o2;
    } else {
        dst->x = src->z * m[6] + (src->x * m[0] + src->y * m[3]);
        dst->y = src->z * m[7] + (dst->x * m[1] + src->y * m[4]);
        dst->z = src->z * m[8] + (dst->x * m[2] + dst->y * m[5]);
    }
}
static inline void XfmVec(f32 *m, f32 *src, f32 *dst) {
    if (src == dst) {
        f32 x = src[0], y = src[1], z = src[2];
        dst[0] = z * m[6] + (x * m[0] + y * m[3]);
        dst[1] = z * m[7] + (x * m[1] + y * m[4]);
        dst[2] = z * m[8] + (x * m[2] + y * m[5]);
    } else {
        dst[0] = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
        dst[1] = src[2] * m[7] + (src[0] * m[1] + src[1] * m[4]);
        dst[2] = src[2] * m[8] + (src[0] * m[2] + src[1] * m[5]);
    }
}
static inline void ConcatMtx(f32 *dst, f32 *m1, f32 *m2) {
    if (dst == m2 || dst == m1) {
        dst[0] = dotProduct3(m1[0], m2[0], m1[3], m2[1], m1[6], m2[2]);
        dst[3] = dotProduct3(m1[0], m2[3], m1[3], m2[4], m1[6], m2[5]);
        dst[6] = dotProduct3(m1[0], m2[6], m1[3], m2[7], m1[6], m2[8]);
        dst[1] = dotProduct3(m1[1], m2[0], m1[4], m2[1], m1[7], m2[2]);
        dst[4] = dotProduct3(m1[1], m2[3], m1[4], m2[4], m1[7], m2[5]);
        dst[7] = dotProduct3(m1[1], m2[6], m1[4], m2[7], m1[7], m2[8]);
        dst[2] = dotProduct3(m1[2], m2[0], m1[5], m2[1], m1[8], m2[2]);
        dst[5] = dotProduct3(m1[2], m2[3], m1[5], m2[4], m1[8], m2[5]);
        dst[8] = dotProduct3(m1[2], m2[6], m1[5], m2[7], m1[8], m2[8]);
    } else {
        f32 t0 = dotProduct3(m1[0], m2[0], m1[3], m2[1], m1[6], m2[2]);
        f32 t3 = dotProduct3(m1[0], m2[3], m1[3], m2[4], m1[6], m2[5]);
        f32 t6 = dotProduct3(m1[0], m2[6], m1[3], m2[7], m1[6], m2[8]);
        f32 t1 = dotProduct3(m1[1], m2[0], m1[4], m2[1], m1[7], m2[2]);
        f32 t4 = dotProduct3(m1[1], m2[3], m1[4], m2[4], m1[7], m2[5]);
        f32 t7 = dotProduct3(m1[1], m2[6], m1[4], m2[7], m1[7], m2[8]);
        f32 t2 = dotProduct3(m1[2], m2[0], m1[5], m2[1], m1[8], m2[2]);
        f32 t5 = dotProduct3(m1[2], m2[3], m1[5], m2[4], m1[8], m2[5]);
        f32 t8 = dotProduct3(m1[2], m2[6], m1[5], m2[7], m1[8], m2[8]);
        dst[0] = t0; dst[3] = t3; dst[6] = t6;
        dst[1] = t1; dst[4] = t4; dst[7] = t7;
        dst[2] = t2; dst[5] = t5; dst[8] = t8;
    }
}

extern s32 operatorNewArray(s32, void *, s32);
extern s32 constructNewArray(void *, s32, s32, s32);
extern s32 RegisterTextureByName(void *, s32);
extern f64 mslLog2(f64);
extern char shardTabAllocTag[], shardTexName[];
extern f64 shardScaleLogBase;

extern f32 getGameTimeSeconds(void);
extern s32 fxSpawnQueue[];

/* Queue of live explosion-effect instances, at fxSpawnQueue. queueExplosionSpawn
   appends one per explosion (fn_8028BA44's callback), updateExplosionSpawns plays and
   retires them; all 16 slots plus the count are cleared on init. */
struct FxSpawn {
    f32 spawnTime;                  /* +0x00 game time the effect started */
    struct { s32 x, y, z; } pos;    /* +0x04 world position, as 3 f32 */
    void *sequence;                 /* +0x10 FXSequence to play (explosionSequence) */
};
struct FxSpawnQueue {
    struct FxSpawn spawn[0x10];     /* +0x000 instances, packed from the front */
    s32 count;                      /* +0x140 live instances */
};
/* the live instance count: word 0x50 of the queue, right after the 16 slots */
#define FX_SPAWN_COUNT (fxSpawnQueue[0x50])

/* One spark in a spark emitter's pool: fn_8028BED4 spawns them, updateSparkSystem
   ages them (dropping the ones older than the emitter's life) and fn_8028C11C
   draws each as a short streak from its position along its velocity. */
struct Spark {
    f32 x, y, z;    /* +0x00 world position */
    f32 vx, vy, vz; /* +0x0C velocity */
    f32 born;       /* +0x18 game time the spark was spawned at */
};

/* Front of a spark emitter object ("short sparks" / "long sparks", both made
   by initEffectResources through createSparkSystem; 0xDC bytes in all).  What follows these
   fields is the per-viewpoint transform snapshot resetSparkSystem clears and
   refreshSplatEmitterTransform refreshes every frame. */
struct SparkSystem {
    struct Spark *spark; /* +0x00 pool of sparks, from the "sparks" heap tag */
    s32 spawned;         /* +0x04 sparks written so far; bound of the draw loop */
    s32 live;            /* +0x08 sparks the update pass scans (capacity at first) */
    f32 life;            /* +0x0C seconds a spark lives */
    f32 invLife;         /* +0x10 1.0/life: turns a spark's age into 0..1 */
    s32 texture;         /* +0x14 texture handle registered for "spark.tex" */
    f32 log2Value;       /* +0x18 log2(40/3) */
};

/* One glass shard in a shard table's pool (0x28 bytes): fn_8028CD80 spawns it at
   a hit position with a jittered velocity and a random spin per axis,
   updateGlassShards integrates the ones spawned within the shard lifetime. */
struct Vec3 { f32 x, y, z; };
struct Shard {
    struct Vec3 pos;         /* +0x00 world position */
    struct Vec3 vel;         /* +0x0C velocity */
    f32 spinX, spinY, spinZ; /* +0x18 spin per axis, +-4pi radians */
    f32 spawnTime;           /* +0x24 game time the shard was spawned at */
};

/* Glass-shard table created by createShardSystem ("glass shards", 0x60 shards).
   fn_8028CD80 appends new shards at `live`, updateGlassShards then packs the
   shards still alive down to the front and lowers `live` to their number. */
struct ShardSystem {
    struct Shard *shard; /* +0x00 shard pool, from the "glass shards" heap tag */
    s32 live;            /* +0x04 shards spawned so far, i.e. the update's loop bound */
    s32 capacity;        /* +0x08 pool size, fixed at 0x60 by initEffectResources */
    s32 texture;         /* +0x0C texture handle registered for "shard.tex" */
    f32 scale;           /* +0x10 float scale derived from 2.5625 */
};

/* Settings handed to the particle emitter factory createParticleEffect; clearEffectArgs
   clears the first 0x8C bytes and initEffectFromArgs copies them into the new
   emitter, which keeps them at the same offsets.  fn_8028E654 reads the same
   fields from an emitter's parameter file (the key names are quoted below);
   createPaintSplatEffect fills them by hand for the built-in paint splats. */
struct EfSettings {
    s32 type;             /* +0x00  "Type": 0 simple, 1 animated, 2 rotating */
    s32 maxEntries;       /* +0x04  splats held at once, 0x28 bytes each */
    f32 life;             /* +0x08  seconds a splat lives; 1.0/this is its rate */
    f32 phaseStep;        /* +0x0C  advance of the emitter's phase per update */
    f32 spawnRadiusX;     /* +0x10  spawn box: the loader sets x and z together */
    f32 spawnHeight;      /* +0x14 */
    f32 spawnRadiusZ;     /* +0x18 */
    f32 spreadX;          /* +0x1C  how far a splat may drift from that point */
    f32 spreadY;          /* +0x20 */
    f32 spreadZ;          /* +0x24 */
    f32 spawnScale;       /* +0x28  scales the spawn box (computeEmitPosition) */
    f32 f2C;              /* +0x2C */
    f32 gravity;          /* +0x30  "Gravity" */
    f32 drag;             /* +0x34  "Drag", kept inside 0.0..1.0 */
    u8 randomColor;       /* +0x38  give each splat a random colour index */
    u8 pad38[3];
    f32 f3C;              /* +0x3C */
    f32 f40;              /* +0x40 */
    s32 priority;         /* +0x44  draw priority 1..9, default 5 */
    f32 shading;          /* +0x48  "Shading" */
    f32 sizeAccel;        /* +0x4C  size over the splat's life: quadratic term */
    f32 sizeSpeed;        /* +0x50                      : linear term */
    f32 size;             /* +0x54                      : start */
    f32 alphaFade;        /* +0x58  colour over its life: change ... */
    f32 alpha;            /* +0x5C                        ... and start */
    f32 blueFade;         /* +0x60 */
    f32 blue;             /* +0x64 */
    f32 greenFade;        /* +0x68 */
    f32 green;            /* +0x6C */
    f32 redFade;          /* +0x70 */
    f32 red;              /* +0x74 */
    f32 f78;              /* +0x78 */
    f32 f7C;              /* +0x7C */
    f32 f80;              /* +0x80 */
    s32 frameCount;       /* +0x84  "#Frames": frames of an animated splat */
    u8 randomFrame;       /* +0x88  start an animated splat on a random frame */
    u8 pad88[3];
    u8 tail[4];           /* +0x8C  past the 0x8C bytes the emitter copies */
};

extern void resetSparkSystem(s32);
extern f32 lbl_805643A0;
extern f32 lbl_80564394;
extern s32 randomIntBetween(s32, s32, f32, f32, f32);

extern s32 shortSparkSystem;
extern s32 longSparkSystem;
extern s32 glassShardSystem;
extern void *effectEmitter;
extern struct Obj8028 { void **vtable; } *sEffectGroupTable[];
extern void refreshSplatEmitterTransform(s32);
extern void fn_8028CA70(s32);
extern void updateExplosionSpawns(void);

/* Effect-subsystem draw objects created in initEffectResources: f6f0/f6f4 are the two
   paint-splat emitters, f6f8 is the rotating 3-D trail emitter. The three draw
   passes below advance them and retire finished explosion spawns. */
#define gPaintEmitterA   shortSparkSystem
#define gPaintEmitterB   longSparkSystem
#define gTrailEmitter    glassShardSystem
#define drawSplatEmitter refreshSplatEmitterTransform
#define drawTrailEmitter fn_8028CA70
#define updateSpawnQueue updateExplosionSpawns
extern void updateSparkSystemThunk(s32);
extern void updateSparkSystem(s32);
extern void updateGlassShards(s32);

extern void noopExplosionVectorHook(void *, f32 *, f32);
extern void queueExplosionSpawn(void *, s32, f32);
extern s32 explosionSequence;
extern f32 kScalarZero;

extern s32 fn_80128668(void);
#pragma cplusplus on
#pragma cplusplus off
#pragma push
#pragma pool_strings off
#pragma optimize_for_size on
#pragma scheduling invalid_target
/* Create the effect pools (short/long spark systems, glass shards, debris chunk, explosion sequence) and register the effect event handlers. */ void initEffectResources(void) {
    /* Initialize effect pools/resources (short sparks, long sparks, glass shards, debris,
       explosion sequence) and register effect callbacks. */
    extern char lbl_8055C8A0;
    extern s32 fxSpawnQueue[];
    extern s32 shortSparkSystem, longSparkSystem, glassShardSystem, explosionSequence;
    extern f32 kScalarHalf, kScalarOne;
    extern void *operatorNew(s32, void *);
    extern void *createSparkSystem(void *, s32, f32);
    extern void *createShardSystem(void *, s32);
    extern void *createChunk(s32, void *, s32, s32);
    extern void *createFXSequence(void *);
    extern void initTerrainChunks(void *);
    extern void createPaintSplatEffect(void);
    extern void Event_RegisterHandler(s32, s32);
    extern s32 fn_8028B93C(const f32 *);
    extern s32 fn_8028B500(void *);
    extern s32 fn_8028BA44(void *);
    extern s32 fn_8028BA9C(void *);
    extern s32 evtHdlSplat(s32);
    void *handle;
    handle = operatorNew(0xDC, "short sparks\0\0\0");
    if (handle != 0) handle = createSparkSystem(handle, 0x80, kScalarHalf);
    shortSparkSystem = (s32)handle;
    handle = operatorNew(0xDC, "long sparks");
    if (handle != 0) handle = createSparkSystem(handle, 0x60, kScalarOne);
    longSparkSystem = (s32)handle;
    handle = operatorNew(0x14, "glass shards\0\0\0");
    if (handle != 0) handle = createShardSystem(handle, 0x60);
    glassShardSystem = (s32)handle;
    effectEmitter = createChunk(1, &lbl_8055C8A0, 0, 0);
    handle = createFXSequence("expseq.val");
    *(volatile s32 *)&explosionSequence = (s32)handle;
    *(volatile s32 *)&fxSpawnQueue[0x50] = 0;
    initTerrainChunks(handle);
    createPaintSplatEffect();
    Event_RegisterHandler((s32)fn_8028B93C, 0);
    Event_RegisterHandler((s32)fn_8028B500, 1);
    Event_RegisterHandler((s32)fn_8028BA44, 2);
    Event_RegisterHandler((s32)fn_8028BA9C, 7);
    Event_RegisterHandler((s32)evtHdlSplat, 8);
}
#pragma pop
#pragma cplusplus on

extern "C" void shutdownEffectResources(void) {
    /* Shutdown (inverse of initEffectResources): unregister the event handlers,
     * destroy the paint-splat emitter, effect groups, explosion sequence, chunk
     * emitter, glass-shard and spark systems, and clear the global handles. */
    class FxChunk {
    public:
        virtual void deletingDtor(s32 deleteFlag); /* vtable+0x08: the deleting destructor */
    };
    extern void EventUnInstallHandler(void *);
    extern s32 evtHdlSplat(s32);
    extern s32 fn_8028BA9C(void *);
    extern s32 fn_8028BA44(void *);
    extern s32 fn_8028B500(void *);
    extern s32 fn_8028B93C(const f32 *);
    extern void destroyPaintSplatEmitter(void), destroyEffectGroups(void);
    extern void destroyFlipBookHolder(s32);
    extern void *destroyEffectObject(void *, s32);
    extern s32 destroyTextureObject(s32, s32);
    void *object;

    EventUnInstallHandler((void *)evtHdlSplat);
    EventUnInstallHandler((void *)fn_8028BA9C);
    EventUnInstallHandler((void *)fn_8028BA44);
    EventUnInstallHandler((void *)fn_8028B500);
    EventUnInstallHandler((void *)fn_8028B93C);
    destroyPaintSplatEmitter();
    destroyEffectGroups();
    if (explosionSequence) destroyFlipBookHolder(explosionSequence);
    explosionSequence = 0;
    object = effectEmitter;
    if (object) ((FxChunk *)object)->deletingDtor(1);
    effectEmitter = 0;
    destroyEffectObject((void *)glassShardSystem, 1);
    glassShardSystem = 0;
    destroyTextureObject(shortSparkSystem, 1);
    shortSparkSystem = 0;
    destroyTextureObject(longSparkSystem, 1);
    longSparkSystem = 0;
}
#pragma cplusplus off
/* Deleting-destructor helper: free the object through C++ operator delete
 * (fn_80128668, MemFreeRing mode 3) when count is positive, then return it. */
#define freeCppObject fn_80128668 /* C++ "new" deallocator: MemFreeRing(object, 3) */
/* Free the object through C++ operator delete when count is positive, then return it. */ s32 freeObjectWhenDeleting9(s32 object, s32 count) {
    if (object != 0 && count > 0) {
        freeCppObject();
    }
    return object;
}
#undef freeCppObject

extern void clearGlassShards(void *);
#pragma cplusplus on
#pragma scheduling invalid_target
/* Reset the effect subsystems: reset both spark systems, drop all glass shards, then reset the global effect emitter and each live one of the 8 effect groups (virtual slot v1). */ extern "C" void resetEffectSystems(void) {
    class Dummy { public: virtual void v0(); virtual void v1(); };
    resetSparkSystem(shortSparkSystem);
    resetSparkSystem(longSparkSystem);
    clearGlassShards((void *)glassShardSystem);
    ((Dummy *)effectEmitter)->v1();
    void **groupSlot = (void **)sEffectGroupTable;
    s32 groupIndex = 0;
    do {
        void *group = *groupSlot;
        if (group) ((Dummy *)group)->v1();
        groupIndex++;
        groupSlot = (void **)((u8 *)groupSlot + 0x10);
    } while (groupIndex < 8);
}

#pragma cplusplus on
#pragma scheduling invalid_target
/* Per-frame update pass for the effect subsystem: age the short/long spark
   particle lists and the glass shards, advance the chunk emitter, then tick
   every active terrain-chunk effect through virtual slot 2. */
extern "C" void updateEffectSystems(void) {
    class Dummy { public: virtual void v0(); virtual void v1(); virtual void v2(); };
    updateSparkSystemThunk(shortSparkSystem);
    updateSparkSystemThunk(longSparkSystem);
    updateGlassShards(glassShardSystem);
    ((Dummy *)effectEmitter)->v2();
    void **slotPointer = (void **)sEffectGroupTable;
    s32 slotIndex = 0;
    do {
        void *chunkEffect = *slotPointer;
        if (chunkEffect) ((Dummy *)chunkEffect)->v2();
        slotIndex++;
        slotPointer = (void **)((u8 *)slotPointer + 0x10);
    } while (slotIndex < 8);
}
#pragma scheduling on
#pragma cplusplus off
/* Effect-subsystem draw pass: advances the two spark/splat emitters and the trail emitter, then plays and retires finished explosion spawns. */ void drawEffectPass(void) {
    /* Effect-subsystem draw pass: advance the two paint-splat emitters and the
       rotating trail emitter, then play and retire finished explosion spawns. */
    drawSplatEmitter(gPaintEmitterA);
    drawSplatEmitter(gPaintEmitterB);
    drawTrailEmitter(gTrailEmitter);
    updateSpawnQueue();
}

#pragma cplusplus on
#pragma scheduling invalid_target
/* Effect draw pass: run virtual slot 3 on the global effect emitter and on each live entry of the 8-slot effect-group table. */ extern "C" void drawEffectSystems(void) {
    /* Invoke virtual method v3 on the global effect object and on each active entry in the 8-slot table. */
    class Dummy {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
    };

    ((Dummy *)effectEmitter)->v3();

    void **slot = (void **)sEffectGroupTable;
    s32 slotIndex = 0;
    do {
        void *entry = *slot;
        if (entry) {
            ((Dummy *)entry)->v3();
        }
        slotIndex++;
        slot = (void **)((u8 *)slot + 0x10);
    } while (slotIndex < 8);
}
/* Queue an explosion: append (start time, position, FXSequence) to the FX spawn queue when a sequence is given and a slot is free. */ void queueExplosionSpawn(void *pos, s32 sequence, f32 unusedTime) {
    /* Append an explosion spawn entry (time, world position, sequence) to the FX spawn queue at fxSpawnQueue if there is space. */
    if (sequence != 0 && (u32)fxSpawnQueue[0x50] < 0x10U) {
        f32 spawnTime = getGameTimeSeconds();
        f32 z;
        f32 y;
        f32 x;
        s32 count;
        x = ((f32 *)pos)[0];
        y = ((f32 *)pos)[1];
        z = ((f32 *)pos)[2];
        count = *(volatile s32 *)&fxSpawnQueue[0x50];
        ((f32 *)fxSpawnQueue)[count * 5] = spawnTime;
        count = *(volatile s32 *)&fxSpawnQueue[0x50];
        ((f32 *)fxSpawnQueue)[count * 5 + 1] = x;
        ((f32 *)fxSpawnQueue)[count * 5 + 2] = y;
        ((f32 *)fxSpawnQueue)[count * 5 + 3] = z;
        count = *(volatile s32 *)&fxSpawnQueue[0x50];
        fxSpawnQueue[count * 5 + 4] = sequence;
        fxSpawnQueue[0x50]++;
    }
}

#pragma scheduling on
#pragma cplusplus off

#pragma push
#pragma processor 750
extern s32 updateFXSequence(void *, void *, f32);
#pragma push
#pragma processor 750
extern s32 updateFXSequence(void *sequence, void *pos, f32 elapsed);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Advances every live explosion in the spawn queue: each instance's FXSequence is
   played at its spawn position for the time since it started, and instances whose
   sequence has finished are dropped, the last queued one moving into their slot. */
/* Advances every live explosion effect for the elapsed time since its spawn, retiring finished ones by swapping in the last queued entry. */ void updateExplosionSpawns(void) {
    f32 now = getGameTimeSeconds();
    struct FxSpawn *spawn = (struct FxSpawn *)fxSpawnQueue;
    s32 slot = 0;
    while (slot < FX_SPAWN_COUNT) {
        if (!updateFXSequence(spawn->sequence, &spawn->pos, now - spawn->spawnTime)) {
            struct FxSpawn *last = (struct FxSpawn *)fxSpawnQueue + --FX_SPAWN_COUNT;
            spawn->spawnTime = last->spawnTime;
            spawn->pos = last->pos;
            spawn->sequence = last->sequence;
        } else {
            spawn++;
            slot++;
        }
    }
}
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void initTerrainChunks(void *arg0) {
    /* Initialize the eight terrain chunk slots: for each "terrain_%d" object,
       resolve its "chunk" child and create a "terchunk" effect chunk with the
       texture and skid settings it reports, clamping skid and random chances
       to [0,100]; then register the per-frame update callback. */
    class TerrainChunkQuery {
    public:
        virtual void dummy0();
        virtual void dummy1();
        virtual void dummy2();
        virtual void dummy3();
        virtual s32 v4(void *, void *);
        virtual void dummy5();
        virtual s32 v6(void *, s32);
        virtual void dummy7();
        virtual f32 v8(void *, f32);
        virtual void dummy9();
        virtual void dummy10();
        virtual void dummy11();
        virtual void dummy12();
        virtual void dummy13();
        virtual void dummy14();
        virtual void dummy15();
        virtual void dummy16();
        virtual void dummy17();
        virtual void dummy18();
        virtual void dummy19();
        virtual void dummy20();
        virtual TerrainChunkQuery *v21(void *);
    };
    extern char terrainEffectConfig[];
    extern char chunkParamName, textureParamName, lbl_8055C8B8;
    extern f32 kScalarTwoPointFive;
    extern void boundedSprintf(void *, s32, void *, ...);
    extern void *findParamObject(void *);
    extern void *createChunk(s32, void *, s32, s32);
    extern void registerCarCallback(void (*)(void));
    extern void fn_8028ADF4(void *, s32);
    u8 nameBuffer[0x20];
    char *terrainData = terrainEffectConfig;
    s32 *chunkEntry = (s32 *)sEffectGroupTable;
    s32 foundCount = 0;
    s32 i = 0;
    do {
        void *terrainObj;
        boundedSprintf(nameBuffer, 0x20, terrainData + 0x38, i);
        terrainObj = findParamObject(nameBuffer);
        if (terrainObj != 0) {
            terrainObj = ((TerrainChunkQuery *)terrainObj)->v21(&chunkParamName);
        }
        if (terrainObj != 0) {
            chunkEntry[0] = (s32)createChunk(2, terrainData + 0x44, foundCount,
                                             ((TerrainChunkQuery *)terrainObj)->v4(&textureParamName, &lbl_8055C8B8));
            *(f32 *)&chunkEntry[1] = ((TerrainChunkQuery *)terrainObj)->v8(terrainData + 0x50, kScalarTwoPointFive);
            {
                s32 value = ((TerrainChunkQuery *)terrainObj)->v6(terrainData + 0x5C, 0x14);
                value = value & ((-value & ~value) >> 31);
                chunkEntry[2] = value < 0x64 ? value : 0x64;
            }
            {
                s32 value = ((TerrainChunkQuery *)terrainObj)->v6(terrainData + 0x68, 2);
                value = value & ((-value & ~value) >> 31);
                chunkEntry[3] = value < 0x64 ? value : 0x64;
            }
            foundCount++;
        } else {
            chunkEntry[0] = 0;
        }
        i++;
        chunkEntry += 4;
    } while (i < 8);
    registerCarCallback((void (*)(void))fn_8028ADF4);
}
#pragma cplusplus off
#pragma pop

#pragma scheduling on
#pragma pop

#pragma cplusplus on
/* Shutdown: walks the 8 effect-spawn groups kept at sEffectGroupTable (one 0x10-byte slot
 * per group type: the object pointer at +0x00, then its parameters), deletes each live
 * object through its virtual destructor and clears the slot, so the update and spawn
 * passes (resetEffectSystems, fn_8028ADF4, ...) stop seeing them. */
/* Shutdown: delete each live effect-spawn group object in the 8-slot sEffectGroupTable through its virtual destructor and clear the slot. */ extern "C" void destroyEffectGroups(void) {
    struct Slot {
        void *object;   /* +0x00 the group's object, 0 when the slot is free */
        u8 params[0xC]; /* +0x04 its parameters (spawn scale, chance, flag) */
    };
    class Dummy {
        public:
            virtual void dtor(s32 deleteFlag); /* vtable+0x08: the deleting destructor */
    };
    register struct Slot *slot;
    register s32 index;
    register s32 nullPtr = 0;
    slot = (struct Slot *)sEffectGroupTable;
    index = 0;
    goto loop;
loop:
    {
        void *object = slot->object;
        if (object == 0) goto next;
        if (object == 0) goto clear; /* delete's own null check */
        ((Dummy *)object)->dtor(1);
clear:
        slot->object = (void *)nullPtr;
next:
        index++;
        slot++;
        if (index < 8) goto loop;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" void fn_8028ADF4(void *arg0, s32 arg1) {
    class VCall {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void call(f32 *, f32 *, s16, s32);
    };
    register u8 *e;
    s32 i;
    u8 *m;
    register s32 j;
    register u8 *ent;
    struct V3 *pv;
    u8 *t;
    s32 n;
    f32 a1[3], b1[3], c1[3];
    struct V3 a2;
    f32 b2[3];
    f32 k31, k30, k29, k28, k27, k26, k25, k24, k23;
    ent = (u8 *)arg0;
    n = arg1;
    if ((f32)__fabs(readFrameTime()) <= s_floatEpsilon[0]) return;
    pv = &a2;
    k23 = lbl_80564334;
    k24 = lbl_80564344;
    k25 = lbl_80564348;
    k26 = kScalarZero;
    k27 = lbl_80564350;
    k29 = lbl_80564338;
    k30 = lbl_80564340;
    k31 = lbl_80564360;
    k28 = lbl_80564354;
    for (i = 0; i < n; ent += 0x10, i++) {
        m = *(u8 **)ent;
        if (ent[0xC] != 0 && !(FLD(ent, 8) > k23)) {
            e = m + 0x70;
            for (j = 0; j < 4; j++, e += 0x3C) {
                int type;
                s32 roll;
                f32 f4;
                f32 f22;
                if (e[0x30] == 0) continue;
                type = *(s32 *)(e + 0x38);
                if (type < 0 || type >= 8) continue;
                t = (u8 *)sEffectGroupTable + type * 16;
                if (*(s32 *)t == 0) continue;
                if (*(s32 *)(e + 0x2C) & 8) continue;
                roll = randomIntBelow(0x64);
                if (FLD(e, 0x28) > FLD(t, 4) && roll < *(s32 *)(t + 8)) {
                    f32 r;
                    *(struct Vec3i *)a1 = *(struct Vec3i *)(e + 0xC);
                    r = randFloatBetween(lbl_80564338, kScalarOne);
                    b1[0] = FLD(m, 0xC) * r;
                    b1[1] = FLD(m, 0x10) * r;
                    b1[2] = FLD(m, 0x14) * r;
                    r = randFloatBetween(lbl_8056433C, lbl_80564340);
                    b1[0] += FLD(m, 0x18) * r;
                    b1[1] += FLD(m, 0x1C) * r;
                    b1[2] += FLD(m, 0x20) * r;
                    PSVECNormalize(b1, b1);
                    r = FLD(e, 0x34);
                    b1[0] *= r;
                    b1[1] *= r;
                    b1[2] *= r;
                    a1[0] += b1[0];
                    a1[1] += b1[1];
                    a1[2] += b1[2];
                    c1[0] = FLD(m, 0x34) * k24;
                    c1[1] = FLD(m, 0x38) * k24;
                    c1[2] = FLD(m, 0x3C) * k24;
                    c1[1] += k25;
                    f4 = (FLD(e, 0) > k26) ? kScalarOne : lbl_80564340;
                    c1[0] += FLD(m, 0) * f4;
                    c1[1] += FLD(m, 4) * f4;
                    c1[2] += FLD(m, 8) * f4;
                    f22 = k27 * FLD(e, 0x24);
                    c1[0] += randFloatBetween(-f22, f22);
                    c1[2] += randFloatBetween(-f22, f22);
                    ((VCall *)*(void **)t)->call(a1, c1, *(s16 *)(m + 0x30), i);
                } else if (FLD(e, 0x24) > k28 && roll < *(s32 *)(t + 0xC)) {
                    f32 r;
                    a2.x = FLD(e, 0);
                    a2.y = FLD(e, 4);
                    a2.z = FLD(e, 8) - k29;
                    {
                        f32 *mf = (f32 *)m;
                        struct V3 *src = pv;
                        struct V3 *dst = (struct V3 *)&a2.x;
                        if (src == dst) {
                            f32 x = src->x, y = src->y, z = src->z;
                            f32 t0 = y * mf[3];
                            f32 o0 = x * mf[0] + t0;
                            f32 o1 = x * mf[1] + y * mf[4];
                            f32 o2 = x * mf[2] + y * mf[5];
                            o0 = z * mf[6] + o0;
                            o1 = z * mf[7] + o1;
                            o2 = z * mf[8] + o2;
                            dst->x = o0;
                            dst->y = o1;
                            dst->z = o2;
                        } else {
                            f32 t0 = src->y * mf[3];
                            dst->x = src->z * mf[6] + (src->x * mf[0] + t0);
                            f32 t1 = src->y * mf[4];
                            dst->y = src->z * mf[7] + (dst->x * mf[1] + t1);
                            f32 t2 = dst->y * mf[5];
                            dst->z = src->z * mf[8] + (dst->x * mf[2] + t2);
                        }
                    }
                    a2.x += FLD(m, 0x24);
                    a2.y += FLD(m, 0x28);
                    a2.z += FLD(m, 0x2C);
                    b2[0] = FLD(m, 0x18) * k30;
                    b2[1] = FLD(m, 0x1C) * k30;
                    b2[2] = FLD(m, 0x20) * k30;
                    r = randFloatBetween(kScalarHalf, kScalarOne);
                    b2[0] += FLD(m, 0xC) * r;
                    b2[1] += FLD(m, 0x10) * r;
                    b2[2] += FLD(m, 0x14) * r;
                    r = FLD(e, 0x24) * randFloatBetween(lbl_80564358, lbl_8056435C);
                    b2[0] *= r;
                    b2[1] *= r;
                    b2[2] *= r;
                    b2[0] += FLD(m, 0x34) * k31;
                    b2[1] += FLD(m, 0x38) * k31;
                    b2[2] += FLD(m, 0x3C) * k31;
                    f4 = (FLD(e, 0) > k26) ? kScalarOne : lbl_80564340;
                    b2[0] += FLD(m, 0) * f4;
                    b2[1] += FLD(m, 4) * f4;
                    b2[2] += FLD(m, 8) * f4;
                    f22 = k27 * FLD(e, 0x24);
                    b2[0] += randFloatBetween(-f22, f22);
                    b2[2] += randFloatBetween(-f22, f22);
                    ((VCall *)*(void **)t)->call((f32 *)&a2, b2, *(s16 *)(m + 0x30), i);
                }
            }
        }
    }
}
#pragma cplusplus reset

#pragma push
#pragma processor gekko
/* Create the built-in paint-splat emitter ("paint splat", drawn with
 * splash.tex) and keep its handle in gPaintSplatHandle, or clear that handle when
 * the particle subsystem is switched off (bit 0 and bit 3 of the subsystem
 * flags s_optionFlags).  Unlike the other emitters, whose settings come from a
 * parameter file (fn_8028E654), the splats get fixed defaults written here:
 * 128 splats of 0.5 s, spawning in a 5.0 box and fading out from an opaque
 * cyan. */
/* Create the built-in paint-splat emitter ("paint splat", drawn with splash.tex) and keep its handle in gPaintSplatHandle, or clear it when the particle subsystem is off (bits 0 and 3 of s_optionFlags). Fixed defaults: 128 splats of 0.5 s, spawning in a 5.0 box, fading from opaque cyan. */ void createPaintSplatEffect(void) {
    extern s32 s_optionFlags, gPaintSplatHandle;
    extern char sSplashTextureName[], sPaintSplatName[];
    extern f32 kScalarOne, kScalarHalf, kScalarTwoPointFive, kScalarFive, kScalarPoint35, kScalarNegOnePointFive, kScalarOnePointFive, kScalarZero;
    extern void clearEffectArgs(void *);
    extern s32 createParticleEffect(void *, void *, void *);
    struct EfSettings cfg;
    char *texture = sSplashTextureName;
    s32 enabled = ((s_optionFlags & 1) && (s_optionFlags & 8)) ? 1 : 0;
    if (enabled) {
        clearEffectArgs(&cfg);
        cfg.maxEntries = 0x80;
        cfg.life = kScalarHalf;
        cfg.phaseStep = kScalarOne;
        cfg.type = 0;
        cfg.spawnRadiusX = kScalarFive;
        cfg.spawnHeight = kScalarFive;
        cfg.spawnRadiusZ = kScalarFive;
        cfg.spreadX = kScalarPoint35;
        cfg.spreadY = kScalarPoint35;
        cfg.spreadZ = kScalarPoint35;
        cfg.gravity = kScalarHalf;
        cfg.priority = 5;
        cfg.sizeSpeed = kScalarTwoPointFive;
        cfg.size = kScalarOne;
        cfg.alphaFade = kScalarNegOnePointFive;
        cfg.alpha = kScalarOnePointFive;
        cfg.redFade = kScalarZero;
        cfg.greenFade = kScalarZero;
        cfg.blueFade = kScalarZero;
        cfg.green = kScalarOne;
        cfg.blue = kScalarOne;
        cfg.red = kScalarZero;
        gPaintSplatHandle = createParticleEffect(&cfg, sPaintSplatName, texture);
    } else {
        gPaintSplatHandle = 0;
    }
}
#pragma pop
extern s32 gPaintSplatHandle;
extern void destroyEffect();
/* Destroy the built-in paint-splat emitter if it exists and clear its handle. */ void destroyPaintSplatEmitter(void) {
    /* Destroy the built-in paint-splat emitter if present, then clear its handle. */
#define gPaintSplatEmitter gPaintSplatHandle
#define destroyEmitter destroyEffect
    if (gPaintSplatEmitter != 0) {
        destroyEmitter(gPaintSplatEmitter);
        gPaintSplatEmitter = 0;
    }
#undef destroyEmitter
#undef gPaintSplatEmitter
}

#pragma cplusplus on
extern "C" f32 kScalarOne, kScalarTwoPointFive, lbl_80564348, kScalarZero, kScalarFive, kScalarNegOnePointFive, kScalarOnePointFive, lbl_80564374, lbl_80564378, lbl_8056437C, lbl_80564380, lbl_80564384, lbl_80564388, lbl_8056438C, lbl_80564390, lbl_80564394, lbl_80564398;
extern "C" s32 shortSparkSystem, longSparkSystem;
extern "C" void *effectEmitter;
extern "C" f32 PSVECMag(f32 *);
extern "C" f32 PSVECDotProduct(f32 *, f32 *);
extern "C" void *GetCarSnapshot(s32);
extern "C" f32 randFloatBetween(f32, f32);
extern "C" void fn_8028BED4(void *, s32, void *, void *, f32);
extern void *GetCarSnapshot(s32);
extern f32 kScalarOne, kScalarTwoPointFive, lbl_80564348, kScalarZero, kScalarFive, kScalarNegOnePointFive, kScalarOnePointFive, lbl_80564374, lbl_80564378, lbl_8056437C, lbl_80564380, lbl_80564384, lbl_80564388, lbl_8056438C, lbl_80564390, lbl_80564394, lbl_80564398;
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" s32 fn_8028B500(void *arg0) {
    class Emitter {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual void emit(void *, f32 *, s32, s32);
    };
    register f32 *a = (f32 *)arg0;
    s32 kind;
    f32 magnitude = PSVECMag(a + 6);
    f32 raw = lbl_80564374 * magnitude;
    register s32 count;
    s32 clipped;
    s16 param;
        f32 up, amount, spread, limit, dot, factor, scale, zero, x, y, z, p, q, r;
    f32 v[3], dir[3], w[3];
    Emitter *emitter;
    clipped = (s32)raw;
    if (clipped < 0) clipped = 0;
    count = clipped < 0x60 ? clipped : 0x60;
    param = *(s16 *)((u8 *)GetCarSnapshot(*(s32 *)((u8 *)arg0 + 0x30)) + 0x30);
    if (count > 0) {
        s32 i, n;
        amount = lbl_80564378 * magnitude;
        up = lbl_8056437C;
        up = up < amount ? up : amount;
        up = up > lbl_80564348 ? up : lbl_80564348;
        spread = kScalarFive;
        if (amount < spread) spread = amount;
        kind = *(s32 *)((u8 *)arg0 + 0x34);
        limit = kScalarZero;
        if (kind == 0x6e || kind < 8) limit = lbl_80564380;
        zero = kScalarZero;
        for (i = 0; i < count; i++) {
            scale = randFloatBetween(lbl_80564384, kScalarOne);
            x = a[0] * scale; y = a[1] * scale; z = a[2] * scale;
            v[0] = x; v[1] = y; v[2] = z;
            v[0] += randFloatBetween(-spread, spread);
            v[1] += up + randFloatBetween(lbl_80564388, kScalarTwoPointFive);
            v[2] += randFloatBetween(-spread, spread);
            dot = PSVECDotProduct(a + 9, v);
            factor = -dot + randFloatBetween(kScalarNegOnePointFive, lbl_80564348);
            if (limit < factor) factor = limit;
            factor = factor > zero ? factor : zero;
            p = a[9] * factor; x = v[0]; q = a[10] * factor; r = a[11] * factor; y = v[1]; z = v[2];
            x += p; y += q; z += r;
            v[0] = x; v[1] = y; v[2] = z;
            ((Emitter *)effectEmitter)->emit(a + 3, v, param, *(s32 *)((u8 *)arg0 + 0x30));
        }
        n = (s32)(kScalarOnePointFive * (f32)count);
        amount = amount < lbl_8056438C ? amount : lbl_8056438C;
        x = a[0] * lbl_80564390;
        y = a[1] * lbl_80564390;
        z = a[2] * lbl_80564390;
        dir[0] = x;
        dir[2] = z;
        dir[1] = y + lbl_80564390 * amount;
        fn_8028BED4((void *)shortSparkSystem, n, a + 3, dir, amount);
        fn_8028BED4((void *)longSparkSystem, n, a + 3, dir, amount);
    }
    kind = *(s32 *)((u8 *)arg0 + 0x34);
    if (kind >= 0 && kind < 8) {
        emitter = *(Emitter **)((u8 *)sEffectGroupTable + kind * 0x10);
        if (emitter) {
            s32 i, n;
            register f32 zero2, spread2;
            spread2 = lbl_80564378 * magnitude;
            n = count / 3;
            spread2 = spread2 < lbl_80564394 ? spread2 : lbl_80564394;
            zero2 = kScalarZero;
            for (i = 0; i < n; i++) {
                scale = randFloatBetween(lbl_80564384, kScalarOne);
                x = a[0] * scale; y = a[1] * scale; z = a[2] * scale;
                w[0] = x; w[1] = y; w[2] = z;
                w[0] += randFloatBetween(-spread2, spread2);
                w[1] += randFloatBetween(lbl_80564388, kScalarTwoPointFive);
                w[2] += randFloatBetween(-spread2, spread2);
                factor = -PSVECDotProduct(a + 9, w);
                if (zero2 > factor) factor = zero2;
                p = a[9] * factor; x = w[0]; q = a[10] * factor; r = a[11] * factor; y = w[1]; z = w[2];
                x += p; y += q; z += r;
                w[0] = x; w[1] = y; w[2] = z;
                emitter->emit(a + 3, w, param, *(s32 *)((u8 *)arg0 + 0x30));
            }
        }
    }
    return 0x38;
}
#pragma pop

extern f32 PSVECMag(f32 *);
extern f32 randFloatBetween(f32, f32);
extern f32 kScalarHalf, lbl_805643A4, lbl_805643A8;
static inline f32 fn_8028B93C_half(f32 v) { return v * 0.5f; }
extern void fn_8028BED4(void *, s32, void *, void *, f32);
extern s32 shortSparkSystem, longSparkSystem;
#pragma scheduling on
s32 fn_8028B93C(const f32 *arg0)
{
  f32 dir[3];
  f32 pos[3];
  f32 temp_y;
  f32 temp_z;
  f32 temp_x;
  f32 radius;
  s32 i;
  f32 x = fn_8028B93C_half((0, arg0[0]));
  f32 y = fn_8028B93C_half(arg0[1]);
  f32 z = fn_8028B93C_half((0, arg0[2]));
  dir[1] = y;
  dir[0] = x;
  dir[2] = z;
  radius = lbl_805643A0 * PSVECMag((f32 *) arg0);
  for (i = 0; i < 2; i++)
  {
    temp_z = randFloatBetween(lbl_805643A4, lbl_805643A8) + arg0[5];
    temp_y = randFloatBetween(lbl_805643A4, lbl_805643A8) + arg0[4];
    temp_x = randFloatBetween(lbl_805643A4, lbl_805643A8) + arg0[3];
    pos[1] = temp_y;
    pos[2] = temp_z;
    pos[0] = temp_x;
    fn_8028BED4((void *) (*((volatile s32 *) (&shortSparkSystem))), 1, pos, dir, radius);
    fn_8028BED4((void *) (*((volatile s32 *) (&longSparkSystem))), 1, pos, dir, radius);
  }

  return 0x20;
}
#pragma scheduling invalid_target
s32 fn_8028BA44(void *arg0) {
    struct {
        f32 sp8;
        f32 spC;
        f32 sp10;
    } locals;
    f32 val;
    s32 gval;
    locals.sp8 = 0.0f;
    locals.spC = 0.0f;
    locals.sp10 = 0.0f;
    ((void (*)(void *, f32 *, f32))noopExplosionVectorHook)(arg0, &locals.sp8, *(f32 *)((u8 *)arg0 + 0xC));
    val = *(f32 *)((u8 *)arg0 + 0xC);
    gval = explosionSequence;
    queueExplosionSpawn(arg0, gval, val);
    return 0x14;
}
#pragma pop
extern f32 getGameTimeSeconds(void);
extern s32 fxSpawnQueue[];
extern f32 lbl_805643A0;
extern f32 lbl_80564394;
extern s32 randomIntBetween(s32, s32, f32, f32, f32);
extern s32 fn_8028CD80(s32, s32, void *, f32 *, f32);
s32 fn_8028BA9C(void *arg0) {
char *__repair_addr;

    f32 c, b, a, scale;
    f32 values[3];
    s32 temp;
__repair_addr = (char *)((u8 *)arg0 + 0xC);

    a = *(f32 *)(__repair_addr);
    scale = 0.05f;
    b = *(f32 *)((u8 *)arg0 + 0x10);
    c = *(f32 *)((u8 *)arg0 + 0x14);
    a *= scale;
    b *= scale;
    c *= scale;
    values[0] = a;
    values[1] = b;
    values[2] = c;
    temp = ((s32 (*)(s32, s32))randomIntBetween)(0x18, 0x30);
    fn_8028CD80(glassShardSystem, temp, arg0, values, lbl_80564394);
    return 0x1C;
}
s32 evtHdlSplat(s32 payload) {
    /* Event-handler for event type 8 (registered by initEffectResources, run by the
     * event-script dispatcher in world/event.c).  Its 0x18-byte payload holds
     * the world position a splat lands at and the direction it is thrown in;
     * 20 paint splats are dropped into the built-in splat emitter
     * gPaintSplatHandle (created by createPaintSplatEffect) at that spot, each one getting its
     * own random jitter from the emitter's spawn box.  Returns the number of
     * payload bytes the dispatcher steps over. */
    struct SplatEvent {
        f32 position[3]; /* +0x00 splat start position */
        f32 velocity[3]; /* +0x0C throw direction, jittered per splat */
    };
    extern void emitEffectEntryFullSpread(void *emitter, s32 position, f32 *velocity);
    struct SplatEvent *event = (struct SplatEvent *)payload;
    s32 i = 0;
    do {
        emitEffectEntryFullSpread((void *)gPaintSplatHandle, (s32)event, event->velocity);
        i++;
    } while (i < 0x14);
    return 0x18;
}

__declspec(section ".sdata") extern char sSparkPoolTag[];
#pragma cplusplus on
extern "C" void sparkElementCtor(void);
/* Build one of the two spark emitters initEffectResources creates: take the
 * 0xDC-byte emitter object the caller allocated, carve a pool of `count`
 * sparks from the heap under the "sparks" tag, run the element constructor
 * over it, and fill in the emitter's header -- pool pointer, empty spawn
 * count, pool size, spark lifetime and its reciprocal, the texture handle
 * for "spark.tex" and a fixed log2 scale.  Returns the emitter. */
void *createSparkSystem(void *emitter, s32 count, f32 life) {
    extern char sSparkTexName[];   /* "spark.tex" */
    extern f64 sFortyThirds;       /* 40/3 */
    struct SparkSystem *sys = (struct SparkSystem *)emitter;
    s32 poolSize = count;
    s32 bytes = count * sizeof(struct Spark);
    s32 memory = operatorNewArray(bytes + 0x10, sSparkPoolTag, bytes);
    void *array = ((void *(*)(s32, void *, s32, s32, s32))constructNewArray)(
        memory, (void *)sparkElementCtor, 0, sizeof(struct Spark), poolSize);
    sys->spark = (struct Spark *)array;
    sys->spawned = 0;
    sys->live = poolSize;
    sys->life = life;
    sys->invLife = 1.0f / life;
    sys->texture = RegisterTextureByName((void *)sSparkTexName, 0);
    sys->log2Value = (f32)mslLog2(sFortyThirds);
    return emitter;
}
#pragma cplusplus off
/* Per-element constructor for the spark pool built by createSparkSystem; sparks need no construction, so it does nothing. */ void sparkElementCtor(void) {
    /* Per-element constructor used by createSparkSystem when it builds a spark pool;
     * sparks need no per-object construction, so this does nothing. */
}

/* Destructor for the 0x1C-byte texture/pool object: releases its texture handle,
 * frees the backing pool block, and optionally frees the object itself. */
/* Destructor for the effect texture/pool object: release its texture handle at +0x14, free the backing pool block (header at +0), and free the object itself when deleting; returns self. */ s32 destroyTextureObject(s32 self, s32 deleting) {
#define TextureRelease releaseTextureRef
#define MemFreeArray  freeNewArrayBlock
#define MemFreeObject fn_80128668
    extern void TextureRelease(s32);
    extern void MemFreeArray(s32);
    s32 pool;

    if (self != 0) {
        TextureRelease(((s32 *)self)[5]);
        pool = *(s32 *)self;
        if (pool != 0) MemFreeArray(pool - 0x10);
        if (deleting > 0) ((s32 (*)(void *))MemFreeObject)((void *)self);
    }
#undef TextureRelease
#undef MemFreeArray
#undef MemFreeObject
    return self;
}

extern f32 kScalarOne;
#pragma push
#pragma scheduling on
/* Reset a spark emitter's per-frame state: clear the spawn count at +4 and
 * re-initialize the 48-float transform snapshot at +0x1C to twelve
 * (1,0,0,0) rows; refreshSplatEmitterTransform refreshes that snapshot
 * every frame. */
void resetSparkSystem(s32 sparkSystem) {
    f32 zero, one;
    *(s32 *)(sparkSystem + 4) = 0;
    one = 1.0f;
    zero = 0.0f;
    *(f32 *)(sparkSystem + 0x1c) = one;
    *(f32 *)(sparkSystem + 0x20) = zero;
    *(f32 *)(sparkSystem + 0x24) = zero;
    *(f32 *)(sparkSystem + 0x28) = zero;
    *(f32 *)(sparkSystem + 0x2c) = one;
    *(f32 *)(sparkSystem + 0x30) = zero;
    *(f32 *)(sparkSystem + 0x34) = zero;
    *(f32 *)(sparkSystem + 0x38) = zero;
    *(f32 *)(sparkSystem + 0x3c) = one;
    *(f32 *)(sparkSystem + 0x40) = zero;
    *(f32 *)(sparkSystem + 0x44) = zero;
    *(f32 *)(sparkSystem + 0x48) = zero;
    *(f32 *)(sparkSystem + 0x4c) = one;
    *(f32 *)(sparkSystem + 0x50) = zero;
    *(f32 *)(sparkSystem + 0x54) = zero;
    *(f32 *)(sparkSystem + 0x58) = zero;
    *(f32 *)(sparkSystem + 0x5c) = one;
    *(f32 *)(sparkSystem + 0x60) = zero;
    *(f32 *)(sparkSystem + 0x64) = zero;
    *(f32 *)(sparkSystem + 0x68) = zero;
    *(f32 *)(sparkSystem + 0x6c) = one;
    *(f32 *)(sparkSystem + 0x70) = zero;
    *(f32 *)(sparkSystem + 0x74) = zero;
    *(f32 *)(sparkSystem + 0x78) = zero;
    *(f32 *)(sparkSystem + 0x7c) = one;
    *(f32 *)(sparkSystem + 0x80) = zero;
    *(f32 *)(sparkSystem + 0x84) = zero;
    *(f32 *)(sparkSystem + 0x88) = zero;
    *(f32 *)(sparkSystem + 0x8c) = one;
    *(f32 *)(sparkSystem + 0x90) = zero;
    *(f32 *)(sparkSystem + 0x94) = zero;
    *(f32 *)(sparkSystem + 0x98) = zero;
    *(f32 *)(sparkSystem + 0x9c) = one;
    *(f32 *)(sparkSystem + 0xa0) = zero;
    *(f32 *)(sparkSystem + 0xa4) = zero;
    *(f32 *)(sparkSystem + 0xa8) = zero;
    *(f32 *)(sparkSystem + 0xac) = one;
    *(f32 *)(sparkSystem + 0xb0) = zero;
    *(f32 *)(sparkSystem + 0xb4) = zero;
    *(f32 *)(sparkSystem + 0xb8) = zero;
    *(f32 *)(sparkSystem + 0xbc) = one;
    *(f32 *)(sparkSystem + 0xc0) = zero;
    *(f32 *)(sparkSystem + 0xc4) = zero;
    *(f32 *)(sparkSystem + 0xc8) = zero;
    *(f32 *)(sparkSystem + 0xcc) = one;
    *(f32 *)(sparkSystem + 0xd0) = zero;
    *(f32 *)(sparkSystem + 0xd4) = zero;
    *(f32 *)(sparkSystem + 0xd8) = zero;
}

/* Thin tail-call wrapper: forward the effect-list handle to updateSparkSystem, which ages/filters its spark entries. */
/* Tail-call thunk: age one spark emitter's pool via updateSparkSystem. */ void updateSparkSystemThunk(s32 effectList) {
    updateSparkSystem(effectList);
}

extern s32 getCurrentPlayerIndex(void);
extern void *getPlayerDrawListSlot(void);
extern s32 checkPlayerEntryFlags(s32);
extern void fn_8028C11C(void *, s32 *, s32 *);
extern void DrawList_ResetAndBeginMode2(s32);
extern void DrawList_RestoreNormalMode(void);
extern f32 setFloatStateStub(f32);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Refresh the emitter's per-player 0x30-byte transform snapshot: copy the active player's transform, optionally run the spark transform pass under swapped render state, and store the result into this player's slot. */ void refreshSplatEmitterTransform(s32 emitter) {
    /* Copies the current 0x30-byte transform snapshot into the caller's slot for
     * the active index, optionally running fn_8028C11C against the saved or
     * current snapshot while temporarily swapping render state. */
    struct Pair { s32 first, second; };
    struct State {
        struct Pair p0, p1, p2, p3;
        s32 p4;
        struct Pair p5;
        s32 p6;
    };
    s32 playerIndex = getCurrentPlayerIndex();
    struct State *player = (struct State *)getPlayerDrawListSlot();
    struct State transform;
    struct Pair *slot;

    transform.p0 = player->p0;
    transform.p1 = player->p1;
    transform.p2 = player->p2;
    transform.p3 = player->p3;
    transform.p4 = player->p4;
    transform.p5 = player->p5;
    transform.p6 = player->p6;

    if (*(s32 *)(emitter + 4) > 0) {
        f32 saved = setFloatStateStub(*(f32 *)(emitter + 0x18));
        DrawList_ResetAndBeginMode2(*(s32 *)(emitter + 0x14));
        if (checkPlayerEntryFlags(playerIndex) == 0)
            fn_8028C11C((void *)emitter, (s32 *)&transform, (s32 *)(emitter + playerIndex * 0x30 + 0x1C));
        else
            fn_8028C11C((void *)emitter, (s32 *)&transform, (s32 *)&transform);
        DrawList_RestoreNormalMode();
        setFloatStateStub(saved);
    }

    slot = (struct Pair *)(emitter + playerIndex * 0x30 + 0x1C);
    slot[0] = transform.p0;
    slot[1] = transform.p1;
    slot[2] = transform.p2;
    slot[3] = transform.p3;
    ((s32 *)slot)[8] = transform.p4;
    *(struct Pair *)((s32 *)slot + 9) = transform.p5;
    ((s32 *)slot)[11] = transform.p6;
}
#pragma pop

#pragma pop
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void fn_8028BED4(void *arg0, s32 arg1, void *arg2, void *arg3, f32 farg0)
{
  struct Ring
  {
    void *data;
    u32 head;
    s32 tail;
  } *ring = (struct Ring *) arg0;
  f32 *src = (f32 *) arg2;
  f32 *vel = (f32 *) arg3;
  s32 count;
  s32 limit;
  s32 i;
  s32 j;
  f32 now;
  f32 temp_y;
  f32 temp_z;
  f32 temp_x;
  f32 *dst;
  now = getGameTimeSeconds();
  count = ring->tail - ring->head;
  limit = arg1 & (((-arg1) & (~arg1)) >> 31);
  if (limit < count)
  {
    count = limit;
  }
  for (i = 0; i < count; i++)
  {
    dst = (f32 *) (((u8 *) ring->data) + (((ring->head + i) * ((0, 0x1C))) & 0xFF));
    {
        f32 s0 = src[0];
        f32 s1 = src[1];
        f32 s2;
        dst[0] = s0;
        s2 = src[2];
        dst[1] = s1;
        dst[2] = s2;
    }

    temp_z = vel[2] + randFloatBetween(-farg0, farg0);
    temp_y = vel[1] + randFloatBetween(-farg0, farg0);
    temp_x = vel[0] + randFloatBetween(-farg0, farg0);
    dst[3] = temp_x;
    dst[4] = temp_y;
    dst[5] = temp_z;
    dst[6] = now;
  }

  ring->head += count;
}
#pragma pop

extern f32 readFrameTime(void);
extern f32 kScalarHalf, kScalarOne, lbl_80564338, gravityAccel;
#pragma scheduling on
/* Ages and integrates one spark emitter's particle pool in place: drops the sparks
 * spawned longer than the emitter's life ago, applies velocity damping and a gravity
 * step, advances positions by the frame delta, and compacts the survivors to the front. */
void updateSparkSystem(s32 listArg) {
    struct SparkSystem *sys = (struct SparkSystem *)listArg;
    struct Spark *out;
    s32 liveCount;
    struct Vec3 newVel;
    f32 ageCutoff;
    f32 deltaTime;
    f32 gravityStep;
    f32 damping;
    ageCutoff = getGameTimeSeconds() - sys->life;
    deltaTime = readFrameTime();
    gravityStep = lbl_80564338 * (gravityAccel * deltaTime);
    damping = kScalarOne - (kScalarHalf * deltaTime);
    out = sys->spark;
    for (liveCount = 0; liveCount < sys->spawned; liveCount++) {
        struct Spark *in = &sys->spark[liveCount];
        if (in->born > ageCutoff) {
            newVel.x = in->vx * damping;
            newVel.y = in->vy * damping;
            newVel.z = in->vz * damping;
            newVel.y -= gravityStep;
            out->x = in->x + newVel.x * deltaTime;
            out->y = in->y + newVel.y * deltaTime;
            out->z = in->z + newVel.z * deltaTime;
            out->vx = newVel.x;
            out->vy = newVel.y;
            out->vz = newVel.z;
            out->born = in->born;
            out++;
        }
    }
    sys->spawned = out - sys->spark;
}
void fn_8028C11C(void *arg0, s32 *arg1, s32 *arg2)
{
  struct Stack
  {
    f32 a0;
    f32 a1;
    f32 a2;
    f32 d0;
    f32 d1;
    f32 d2;
    f32 v0;
    f32 v1;
    f32 v2;
    f32 o[12];
    f32 m[9];
    f32 pad84;
    f64 col;
  } s;
  f32 *a1 = (f32 *) arg1;
  f32 t;
  f32 now;
  f32 ageFactor;
  f32 dot;
  f32 factor;
  f32 k0;
  f32 *a2 = (f32 *) arg2;
  f32 k1;
  f32 one;
  f32 thresh;
  s32 color;
  f32 *ent;
  s32 i;
  unsigned short off;
  if (beginDrawListPass((*((s32 *) (((u8 *) arg0) + 4))) * 4) == 0)
  {
    return;
  }
  t = getGameTimeSeconds();
  now = readFrameTime();
  for (i = 0; i < 9; i++)
  {
    ((s32 *) s.m)[i] = ((s32 *) a2)[i];
  }

  {
    f32 a = s.m[1];
    s.m[3] = a;
    s.m[1] = s.m[3];
    a = s.m[2];
    s.m[2] = s.m[6];
    s.m[6] = a;
    a = s.m[5];
    s.m[5] = s.m[7];
    s.m[7] = a;
  }
  if (((&s.m[0]) == a1) || ((double) ((&s.m[0]) == (&s.m[0]))))
  {
    f32 scale_a1;
    s.m[0] = dotProduct3(s.m[0], a1[0], s.m[3], a1[1], s.m[6], a1[2]);
    s.m[3] = dotProduct3(s.m[0], a1[3], s.m[3], a1[4], s.m[6], a1[5]);
    s.m[6] = dotProduct3(s.m[0], a1[6], s.m[3], a1[7], s.m[6], a1[8]);
    s.m[1] = dotProduct3(s.m[1], a1[0], s.m[4], a1[1], s.m[7], a1[2]);
    s.m[4] = dotProduct3(s.m[1], a1[3], s.m[4], a1[4], s.m[7], a1[5]);
    if (1)
    {
      s.m[7] = dotProduct3(s.m[1], a1[6], s.m[4], a1[7], s.m[7], a1[8]);
      s.m[2] = dotProduct3(s.m[2], a1[0], s.m[5], a1[1], s.m[8], a1[2]);
      s.m[5] = dotProduct3(s.m[2], a1[3], s.m[5], a1[4], s.m[8], a1[5]);
      s.m[8] = dotProduct3(s.m[2], a1[6], s.m[5], a1[7], s.m[8], a1[8]);
    }
    scale_a1 = kScalarFive * (-now);
  }
  else
  {
    f32 scale_a2;
    s.m[0] = (double) dotProduct3(s.m[0], a1[0], s.m[3], a1[1], s.m[6], a1[2]);
    s.m[3] = dotProduct3(s.m[0], a1[3], s.m[3], a1[4], s.m[6], a1[5]);
    s.m[6] = dotProduct3(s.m[0], a1[6], s.m[3], a1[7], s.m[6], a1[8]);
    s.m[1] = dotProduct3(s.m[1], a1[0], s.m[4], a1[1], s.m[7], a1[2]);
    s.m[4] = dotProduct3(s.m[1], a1[3], s.m[4], a1[4], s.m[7], a1[5]);
    s.m[7] = dotProduct3(s.m[1], a1[6], s.m[4], a1[7], s.m[7], a1[8]);
    s.m[2] = dotProduct3(s.m[2], a1[0], s.m[5], a1[1], s.m[8], a1[2]);
    s.m[5] = dotProduct3(s.m[2], a1[3], s.m[5], a1[4], s.m[8], a1[5]);
    s.m[8] = dotProduct3(s.m[2], a1[6], s.m[5], a1[7], s.m[8], a1[8]);
    scale_a2 = kScalarFive * (-now);
  }
  if ((*((s32 *) (((u8 *) arg0) + 4))) > 0)
  {
    
    s32 color;
    k0 = lbl_805643C0;
    thresh = kScalarZero;
    one = kScalarOne;
    k1 = lbl_805643C4;
    for (i = 0, off = 0; i < (*((s32 *) (((u8 *) arg0) + 4))); i++, off += 0x1C)
    {
      ent = (f32 *) ((*((u8 **) arg0)) - (-off));
      color = (ent[3] * (kScalarFive * (-now))); s.v0 = ent[0] + color;
      color = (ent[4] * (kScalarFive * (-now))); s.v1 = (color) + (ent[1]);
      s.v2 = ent[2] + (((double) ent[5]) * ((short) (kScalarFive * (-now))));
      s.d0 = s.v0 - a2[9];
      s.d1 = s.v1 - a2[10];
      s.d2 = s.v2 - a2[11];
      color = (t - ent[6]); t = color * (*((f32 *) (((u8 *) arg0) + 0x10)));
      i = (((((((((((((color = (s32) (lbl_805643BC * (one - (t * t)))) << 24) | 0xFFFFFF) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu); color = i & 0xFFu;
      XfmVec(s.m, &s.d0, &s.d0);
      s.d0 += a1[9];
      s.d1 += a1[10];
      s.d2 += a1[11];
      s.a0 = s.d0 - ent[0];
      s.a1 = s.d1 - ent[1];
      s.a2 = s.d2 - ent[2];
      dot = PSVECDotProduct(a1 + 3, &s.a0);
      if (dot > thresh)
      {
        factor = kScalarOne;
      }
      else
      {
        factor = lbl_80564340;
      }
      s.o[0] = (ent[0] + ((factor * a1[3]) * k0)) + (a1[0] * k0);
      s.o[1] = (ent[1] + ((a1[4] * factor) * k0)) + (a1[1] * k0);
      s.o[2] = (ent[2] + ((a1[5] * factor) * k0)) + (((0, a1[2])) * k0);
      s.o[3] = s.o[0] + (a1[0] * k1);
      s.o[4] = s.o[1] + (a1[1] * k1);
      s.o[5] = s.o[2] + (a1[2] * k1);
      s.o[6] = (s.o[0] + s.a0) + ((a1[3] * factor) * k1);
      s.o[7] = (s.o[1] + s.a1) + ((a1[4] * factor) * k1);
      s.o[8] = (s.o[2] + s.a2) + ((a1[5] * factor) * k1);
      s.o[9] = s.o[6] + (a1[0] * k1);
      s.o[10] = s.o[7] + (a1[1] * k1);
      s.o[11] = s.o[8] + (a1[2] * k1);
      updateDrawListActiveFlag(color, 0, s.o[0], s.o[1], s.o[2], kScalarZero, kScalarOne, s.o[7], s.o[6], s.o[2] + s.a2, s.o[5], a1[2] * k1, s.o[4], a1[1] * k1, s.o[3]);
      updateDrawListActiveFlag(color, 0, s.o[3], s.o[4], s.o[5], kScalarZero, kScalarZero);
      updateDrawListActiveFlag(color, 1, s.o[6], s.o[7], s.o[8], kScalarZero, kScalarZero);
      updateDrawListActiveFlag(color, 1, s.o[9], s.o[10], s.o[11], kScalarOne, kScalarZero);
    }
  }
  DrawList_endMeshPass();
}
#pragma pop

#pragma opt_propagation off
/* Allocate and initialize a shard-table object: allocate backing storage for 'count'
 * 0x28-byte entries, construct the array with shardNoOpConstructor, then store the array pointer,
 * current count (0), capacity, a "shard.tex" texture handle, and a derived float scale. */
void *createShardSystem(void *shardSystem, s32 entryCount) {
    s32 numEntries = entryCount;
    s32 entryBytes = entryCount * 0x28;
    s32 storage = operatorNewArray(entryBytes + 0x10, shardTabAllocTag, entryBytes);
    void *shardArray = ((void *(*)(s32, void *, s32, s32, s32))constructNewArray)(storage, (void *)&shardNoOpConstructor, 0, 0x28, numEntries);
    ((void **)shardSystem)[0] = shardArray;
    ((s32 *)shardSystem)[1] = 0;
    ((s32 *)shardSystem)[2] = numEntries;
    ((s32 *)shardSystem)[3] = RegisterTextureByName((void *)&shardTexName, 0);
    ((f32 *)shardSystem)[4] = (f32)mslLog2(shardScaleLogBase);
    return shardSystem;
}
/* No-op constructor callback passed to the array builder constructNewArray when it allocates
 * the glass-shard array (0x28-byte entries): shards need no per-element initialization. */
/* Per-element constructor for the spark pool built by createSparkSystem; sparks need no construction, so it does nothing. */ void shardNoOpConstructor(void) {}

extern void releaseTextureRef(s32);
extern void freeNewArrayBlock(s32);
extern s32 operatorNewArray(s32, void *, s32);
extern s32 constructNewArray(void *, s32, s32, s32);
extern s32 RegisterTextureByName(void *, s32);
extern f64 mslLog2(f64);
extern char shardTabAllocTag[];
extern char shardTexName[];
extern f64 shardScaleLogBase;
extern void shardNoOpConstructor(void);
/* Destroys an owned effect object: releases its texture handle at +0xC, frees its owned buffer stored at +0 (allocated with a 0x10-byte header, so freed at pointer-0x10), and deletes the object itself when shouldDelete > 0. */
/* Destroying-destructor for an effect object: release its texture ref, free its owned buffer, and optionally delete the object */ void *destroyEffectObject(void *self, s32 shouldDelete) {
    s32 ownedBuffer;
    if (self != 0) {
        releaseTextureRef(((s32 *)self)[3]);
        ownedBuffer = *(s32 *)self;
        if (ownedBuffer != 0) freeNewArrayBlock(ownedBuffer - 0x10);
        if (shouldDelete > 0) ((s32 (*)(void *))fn_80128668)(self);
    }
    return self;
}

/* Discard all live glass shards by zeroing the shard list's entry count (+0x04),
   so the next updateGlassShards pass begins with an empty list. */
void clearGlassShards(void *shardSystem) {
    struct ShardList { void *data; s32 count; } *list = shardSystem;
    list->count = 0;
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma paired off
#pragma paired_single off
#pragma cplusplus on
/* Ages and integrates the glass-shard particle list in place: drops entries
 * older than shardLifetime, applies velocity damping and gravity, advances
 * positions by the frame delta, and compacts the survivors to the front. */
extern "C" void updateGlassShards(s32 listArg) {
  extern f32 readFrameTime(void);
  extern f32 kScalarOne, gravityAccel, shardLifetime, gravityDrag;
  struct Vec3 { f32 x, y, z; };
  struct Entry { struct Vec3 pos; struct Vec3 vel; struct Vec3 spin; f32 spawnTime; };
  struct List { struct Entry *data; s32 count; };
  struct List *list = (struct List *)listArg;
  register struct Entry *outEntry;
  register u8 *srcOffset;
  register s32 liveCount;
  register struct Entry *inEntry;
  struct Vec3 newVel;
  f32 ageCutoff;
  f32 deltaTime;
  f32 gravityScale;
  f32 damping;
  f32 gravityStep;
  ageCutoff = getGameTimeSeconds() - shardLifetime;
  deltaTime = readFrameTime();
  gravityScale = gravityAccel * deltaTime;
  gravityStep = gravityDrag * gravityScale;
  outEntry = list->data;
  damping = kScalarOne;
  liveCount = 0;
  srcOffset = 0;
  while (liveCount < list->count)
  {
    inEntry = (struct Entry *)((u32)list->data + (u32)srcOffset);
    if (inEntry->spawnTime > ageCutoff)
    {
      newVel.x = inEntry->vel.x * damping;
      newVel.y = inEntry->vel.y * damping;
      newVel.z = inEntry->vel.z * damping;
      newVel.y -= gravityStep;
      outEntry->pos.x = inEntry->pos.x + newVel.x * deltaTime;
      outEntry->pos.y = inEntry->pos.y + newVel.y * deltaTime;
      outEntry->pos.z = inEntry->pos.z + newVel.z * deltaTime;
      outEntry->vel = newVel;
      outEntry->spin.x = inEntry->spin.x;
      outEntry->spin.y = inEntry->spin.y;
      outEntry->spin.z = inEntry->spin.z;
      outEntry->spawnTime = inEntry->spawnTime;
      outEntry = (struct Entry *)((u8 *)outEntry + 0x28);
    }
    srcOffset += 0x28;
    liveCount++;
  }
  list->count = ((s32)outEntry - (s32)list->data) / 40;
}
#pragma cplusplus off
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void fn_8028CA70(s32 arg0) {
    extern f32 PSVECDotProduct(f32 *, f32 *);
    extern f32 PSVECMag(f32 *);
    extern f64 cos(f32);
    extern f32 getGameTimeSeconds(void);
    extern void DrawList_ResetAndBeginMode2(s32);
    extern void DrawList_RestoreNormalMode(void);
    extern s32 beginDrawListPass(s32);
    extern void updateDrawListActiveFlag();
    extern void DrawList_endMeshPass(void);
    extern void *DrawList_getGlobalDrawDirection(void);
    extern f32 setFloatStateStub(f32);
    extern f64 sin(f32);
    extern f32 kScalarOne, kScalarZero, lbl_80564358, lbl_805643D8, lbl_805643DC;
    struct Stack { f32 out[3]; f32 diff[3]; s32 axisX, axisY, axisZ; f32 sp2C, sp30, sp34, sp38, sp3C, sp40, sp44, sp48, sp4C; } stack;
    struct Axis { s32 x, y, z; };
    struct Entry { f32 f[10]; };
    f32 alphaScale, zero, one, threshold, time, saved, drawScale;
    f32 temp_f0, temp_f0_2, temp_f1, temp_f1_2, temp_f1_3, temp_f1_4, temp_f1_5;
    f32 temp_f22, temp_f23, temp_f24, temp_f25, temp_f2, temp_f2_2, temp_f2_3;
    f32 temp_f3, temp_f3_2, temp_f3_3, temp_f3_4, temp_f4, temp_f4_2, temp_f6, temp_f6_2, temp_f6_3, temp_f6_4, temp_f9;
    s32 temp_r30, temp_r3, temp_r3_3, temp_r4_2, var_r0, var_r28, var_r29;
    register s32 *temp_r27;
    long firstCount = *(s32 *)(arg0 + 4);
    if (firstCount >= 1) {
        saved = setFloatStateStub(*(f32 *)(arg0 + 0x10));
        DrawList_ResetAndBeginMode2(*(s32 *)(arg0 + 0xC));
        temp_r3 = *(s32 *)(arg0 + 4);
        if (beginDrawListPass((temp_r3 * 4) - temp_r3) != 0) {
            *(struct Axis *)&stack.axisX = *(struct Axis *)DrawList_getGlobalDrawDirection();
            time = getGameTimeSeconds();
            one = kScalarOne;
            threshold = lbl_805643D8;
            zero = kScalarZero;
            alphaScale = lbl_805643DC;
            drawScale = lbl_80564358;
            var_r29 = 0;
            var_r28 = 0;
            goto check;
        body:
            temp_r27 = (s32 *)((u8 *)*(s32 *)arg0 + var_r28);
            temp_f1 = time - *(f32 *)((u8 *)temp_r27 + 0x24);
            stack.diff[0] = *(f32 *)((u8 *)temp_r27 + 0x18) * temp_f1;
            stack.diff[1] = *(f32 *)((u8 *)temp_r27 + 0x1C) * temp_f1;
            stack.diff[2] = *(f32 *)((u8 *)temp_r27 + 0x20) * temp_f1;
            temp_f1_2 = PSVECMag(stack.diff);
            if (temp_f1_2 > threshold) {
                temp_f4 = one / temp_f1_2;
                temp_f23 = temp_f4 * stack.diff[0];
                temp_f22 = temp_f4 * stack.diff[1];
                temp_f25 = temp_f4 * stack.diff[2];
                temp_f24 = (f32)sin(temp_f1_2);
                temp_f9 = (f32)cos(temp_f1_2);
                temp_f0 = one - temp_f9;
                temp_f2 = temp_f23 * temp_f23;
                temp_f3 = temp_f22 * temp_f22;
                temp_f4_2 = temp_f25 * temp_f25;
                temp_f6 = temp_f0 * temp_f23;
                temp_f3_2 = temp_f22 * temp_f6;
                temp_f2_2 = temp_f0 * temp_f2;
                temp_f6_2 = temp_f0 * temp_f3;
                stack.sp2C = temp_f9 + temp_f2_2;
                temp_f3_3 = temp_f24 * temp_f25;
                temp_f6_3 = temp_f25 * temp_f6;
                temp_f2_3 = temp_f24 * temp_f22;
                temp_f0_2 = temp_f24 * temp_f23;
                stack.sp38 = temp_f3_2 - temp_f3_3;
                stack.sp30 = temp_f3_2 + temp_f3_3;
                temp_f4_2 = temp_f0 * temp_f4_2;
                temp_f3_4 = temp_f0 * temp_f22;
                stack.sp34 = temp_f6_3 - temp_f2_3;
                temp_f3_2 = temp_f25 * temp_f3_4;
                stack.sp3C = temp_f9 + temp_f6_2;
                stack.sp40 = temp_f3_2 + temp_f0_2;
                stack.sp48 = temp_f3_2 - temp_f0_2;
                stack.sp44 = temp_f6_3 + temp_f2_3;
                stack.sp4C = temp_f9 + temp_f4_2;
            } else {
                stack.sp2C = one;
                stack.sp30 = zero;
                stack.sp34 = zero;
                stack.sp38 = zero;
                stack.sp3C = one;
                stack.sp40 = zero;
                stack.sp44 = zero;
                stack.sp48 = zero;
                stack.sp4C = one;
            }
            temp_f1_3 = PSVECDotProduct(&stack.sp38, (f32 *)&stack.axisX);
            temp_r4_2 = (s32)(alphaScale * (temp_f1_3 * temp_f1_3));
            temp_r3_3 = temp_r4_2 & ((-temp_r4_2 & ~temp_r4_2) >> 31);
            var_r0 = (temp_r3_3 < 0xFF) ? temp_r3_3 : 0xFF;
            temp_r30 = (var_r0 << 24) | 0x00FFFFFF;
            updateDrawListActiveFlag(temp_r30, 0, *(f32 *)temp_r27, *(f32 *)((u8 *)temp_r27 + 4), *(f32 *)((u8 *)temp_r27 + 8), kScalarZero, kScalarOne);
            temp_f6_3 = stack.sp2C * drawScale;
            temp_f1_4 = *(f32 *)temp_r27 + temp_f6_3;
            temp_f2_2 = *(f32 *)((u8 *)temp_r27 + 4) + (stack.sp30 * drawScale);
            temp_f3_3 = *(f32 *)((u8 *)temp_r27 + 8) + (stack.sp34 * drawScale);
            stack.out[0] = temp_f1_4;
            stack.out[1] = temp_f2_2;
            stack.out[2] = temp_f3_3;
            updateDrawListActiveFlag(temp_r30, 0, temp_f1_4, temp_f2_2, temp_f3_3, kScalarOne, kScalarOne, temp_f6_3);
            temp_f6_4 = stack.sp44 * drawScale;
            temp_f1_5 = *(f32 *)temp_r27 + temp_f6_4;
            temp_f2_3 = *(f32 *)((u8 *)temp_r27 + 4) + (stack.sp48 * drawScale);
            temp_f3_4 = *(f32 *)((u8 *)temp_r27 + 8) + (stack.sp4C * drawScale);
            stack.out[0] = temp_f1_5;
            stack.out[1] = temp_f2_3;
            stack.out[2] = temp_f3_4;
            updateDrawListActiveFlag(temp_r30, 1, temp_f1_5, temp_f2_3, temp_f3_4, kScalarZero, kScalarZero, temp_f6_4);
        skip_render:
            var_r28 += 0x28;
            ++var_r29;
        check:
            if (var_r29 < *(s32 *)(arg0 + 4)) goto body;
            DrawList_endMeshPass();
        }
        DrawList_RestoreNormalMode();
        setFloatStateStub(saved);
    }
}
#pragma scheduling on
#pragma pop
extern f32 lbl_805643E0;
extern f32 lbl_805643E4;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
s32 fn_8028CD80(s32 arg0, s32 arg1, void *arg2, f32 *arg3, f32 farg0)
{
  struct Ring
  {
    void *data;
    u32 head;
    s32 tail;
  } *ring = (struct Ring *) arg0;
  f32 *src = (f32 *) arg2;
  f32 *vel = arg3;
  register s32 count;
  register s32 limit;
  register s32 i;
  f32 now;
  f32 src0;
  f32 src1;
  f32 src2;
  f32 temp_y;
  f32 temp_z;
  f32 temp_x;
  f32 rand0;
  f32 rand1;
  f32 rand2;
  f32 *dst;
  now = getGameTimeSeconds();
  count = ring->tail;
  count -= ring->head;
  limit = arg1 & (((-arg1) & (~arg1)) >> 31);
  if (limit < count)
  {
    count = limit;
  }
  for (i = 0; i < count;)
  {
    dst = (f32 *) (((u8 *) ring->data) + (((ring->head & 0xFFFF) + i) * 0x28));
    src0 = src[0];
    src1 = src[1];
    dst[0] = src0;
    src2 = src[2];
    dst[1] = src1;
    dst[2] = src2;
    temp_z = vel[2] + randFloatBetween(-farg0, farg0);
    temp_y = vel[1] + randFloatBetween(-farg0, farg0);
    temp_x = vel[0] + randFloatBetween(-farg0, farg0);
    dst[3] = temp_x;
    dst[4] = temp_y;
    dst[5] = temp_z;
    rand0 = randFloatBetween(-12.5664f, 12.5664f);
    rand1 = randFloatBetween(-12.5664f, 12.5664f);
    rand2 = randFloatBetween(-12.5664f, 12.5664f);
    dst[6] = rand2;
    i++;
    dst[7] = rand1;
    dst[8] = rand0;
    dst[9] = now;
  }

  ring->head += count;
}
#pragma pop

