// Code of main that had no source file yet: decomp.wtf gave it this one.
extern char lbl_80348CF8[];
extern char lbl_80348D28[];
extern int stricmp(const char *, const char *);
extern int Abend_Panic(const char *, ...);

/* The particle types a table entry can name, in the order their codes go:
 * 0 "Simple", 1 "Animated", 2 "Rotating".  A name outside the table is logged
 * with particleTypeNotFound and comes back as PARTICLE_TYPE_UNKNOWN. */
#define particleTypeNames     ((char **)&lbl_80348CF8)
#define particleTypeNotFound  lbl_80348D28 /* "particle: could not find type '%s'" */
#define PARTICLE_TYPE_COUNT   3
#define PARTICLE_TYPE_UNKNOWN 3
extern float setFloatStateStub(float);
extern void DrawList_ResetAndBeginMode2(int);
extern void DrawList_RestoreNormalMode(void);
extern int drawEmitterParticles(int);
extern char gParticleDrawTable[];
extern int arrayVirtualDispatchThunk(void *, int, int);
// split_file divides it into the game's real files (file_status shows its range).
typedef struct { float v[7]; unsigned char c[3]; float f0; float f1; } EfEntry;
typedef struct { float x, y, z; } EfVec;
typedef struct { EfVec a; EfVec b; } EfPair;
typedef struct { int mode; char pad4[0x34]; unsigned char en38; char pad39[0x4B]; int v84; unsigned char en88; char pad89[3]; void *buf; int head; int tail; int cap; } EfObj;
typedef struct { EfPair p; float v6; unsigned char c0, c1, c2; float f0; float f1; } EfEntry2;

/* One effect object, seen as the 0x8C-byte create-args block the effect
 * creators (createSmallFireSmoke, createLargeFireSmoke, ... in text_802888D8) fill in on the
 * stack: clearEffectArgs clears it, createParticleEffect/fn_8028F7AC build the effect from
 * it and initEffectFromArgs copies it field by field into the new object and fills in
 * the derived fields at +0xA0, +0xA8 and +0xAC.  The game's own names for the
 * parameters are not known; the fields are named for how the effect code uses
 * them (the emitter half is the EfObj above). */
typedef struct EfEffect {
    int mode;                /* 0x00: effect type; initEffectFromArgs switches on it */
    int emitterCount;        /* 0x04: emitters to allocate (fn_8028F7AC) */
    float period;            /* 0x08: 1.0f/it is cached at +0xA0 */
    float fc;                /* 0x0C */
    int f10, f14, f18;       /* 0x10: one triple, copied as words */
    int f1c, f20, f24;       /* 0x1C: the second triple */
    float f28, f2c, f30;     /* 0x28 */
    float blend;             /* 0x34: clamped to [0.0f, 1.0f] by initEffectFromArgs */
    unsigned char en38;      /* 0x38: enables the mode 0 / 2 colour byte */
    unsigned char pad39[3];
    float f3c, f40;          /* 0x3C */
    int f44;                 /* 0x44: 1, 5 or 6 */
    float f48, f4c;          /* 0x48 */
    float f50, f54, f58, f5c; /* 0x50: motion and colour parameters */
    float f60, f64, f68, f6c;
    float f70, f74, f78, f7c;
    float f80;               /* 0x80 */
    int powerOf4;            /* 0x84: a count as a power of 4 (EfObj's v84) */
    unsigned char en88;      /* 0x88: enables the mode 1 colour byte */
    unsigned char f89;       /* 0x89 */
    unsigned char pad8a[2];
    void *particles;         /* 0x8C: the 0x28-byte particle entries (EfObj's buf) */
    int playIndex;           /* 0x90: timed playback cursor (-1 = stopped) */
    int playCount;           /* 0x94 */
    int poolCount;           /* 0x98 */
    unsigned char pad9c[4];
    float invPeriod;         /* 0xA0: 1.0f / period */
    int texHandle;           /* 0xA4: texture slot, RegisterTextureByName / releaseTextureRef */
    int sqrtCount;           /* 0xA8: sqrt of powerOf4, for effect type 1 */
    float invSqrtCount;      /* 0xAC: 1.0f / sqrtCount */
} EfEffect;

/* One of the nine emitter lists the effect sorter keeps at gPrimaryEmitterList
 * (0x104 bytes each): up to 64 emitter pointers with the number held at
 * +0x100.  appendToList appends an emitter, clearEmitterList empties the list and
 * removeParticleSystemFromBucket drops one by identity. */
typedef struct EfList {
    void *item[64]; /* at 0x00 */
    int count;      /* at 0x100 */
} EfList;

/* The two emitter fields the sorter below reads.  +0x44 is the emitter's
 * priority (1..9, read from its parameter block with default 5) and picks the
 * list it is filed in; +0xA4 is the texture it draws with, a handle into the
 * 512 0x4C-byte texture slots (RegisterTextureByName takes it, releaseTextureRef releases it). */
typedef struct EfEmitter {
    char pad_0[0x44];
    int priority;   /* at 0x44 */
    char pad_48[0x5C];
    int texHandle;  /* at 0xA4 */
} EfEmitter;

/* Cache of loaded effect tables: up to 40 0x18-byte entries keyed by resource
 * name, with the number of live entries held at +0x600.  findCacheEntryByName looks an
 * entry up, addCacheEntry adds one and releaseTableCacheRef releases one; clearEffectTableCache and
 * resetEffectTableCacheCount reset the count to empty the whole cache. */
typedef struct EfTableCache {
    char entries[0x600];
    int count; /* at 0x600 */
} EfTableCache;

/* One entry of the effect-table cache (0x18 bytes, see addCacheEntry). */
typedef struct EfTableCacheEntry {
    char name[0x10]; /* 0x00 resource name; the lookup compares its first 15 bytes */
    int instance;    /* 0x10 loaded data-table instance */
    int refCount;    /* 0x14 live references to that instance */
} EfTableCacheEntry;

/* findSharedEmitterTexture's "the two lists share no texture", which groupEmittersByTexture also takes
 * as "no group to pin to the front / back of this run". */
#define EF_NO_TEXTURE (-2)

extern char lbl_803490D4[];
extern int fn_80128668(void *);
extern int partmanAllocTag;
extern int gCreatedEffectList[];
extern int operatorNew(int, void *);
extern int fn_8028F7AC(void *, void *, int);
extern void appendToList(void *, int);
extern void noopPostCreateHook(int, int);
extern float sEmitFullSpread;
extern void emitEffectEntryOnPhaseWrap(void *, int, float *, float);
extern float gParticleFrameTime;
extern unsigned char gAllowParticleAdds;
extern int gPrimaryEmitterList;
extern void advanceEmitterPlayback(int, float);
extern void noopEmitterCacheResetHook(void);
extern void resetEffectTableCacheCount(void *);
extern void resetEmitterListCount(void *);
extern void regroupEmittersByTexture(int *);
extern int findNextSharedEmitterTexture(int *, int, int);
extern void groupEmittersByTexture(int *, int, int);
extern void *memcpy(void *, const void *, unsigned int);
extern int gCurrentEmitter;
extern unsigned char gEmitterCommitPending;
extern int lbl_8055F748;
extern int lbl_804B34B0_arr[];
struct EmitterListPool {
    char list0[0x104];
    char list1[0x104];
    char list2[0x104];
};
#pragma push
#pragma small_data off
typedef int lbl_804B34B0_t;
#pragma push
#pragma small_data off
/* Commits the pending primary emitter list: if the first of the nine EfList groups (gPrimaryEmitterList) has emitters, run the sorter/compactor regroupEmittersByTexture and make its first emitter current (gCurrentEmitter); always clears gEmitterCommitPending. */ void commitPrimaryEmitterList(void) {
    /* Commit the current emitter from the primary sort list (lbl_804B34B0_arr):
       if it has entries, finalize/sort the list and record its first item as
       the current one (gCurrentEmitter), then clear the pending flag (gEmitterCommitPending). */
    if (*((int *)((char *)&lbl_804B34B0_arr[0] + 0x100)) > 0) {
        regroupEmittersByTexture(lbl_804B34B0_arr);
        gCurrentEmitter = lbl_804B34B0_arr[0];
    }
    gEmitterCommitPending = 0;
}
#pragma pop
extern unsigned char sEffectsReady;
extern float lbl_80564420;
extern int lbl_8055F748;
void initEffectEmitterLists(void);
void clearEmitterList(void *);
void clearEffectTableCache(void *);
void resetEffectPlayback(int);
float getGameTimeSeconds(void);
void initEffectsSystem(void) {
    /* Initialise the effect emitter lists, then flag the effect system as ready. */
    initEffectEmitterLists();
    sEffectsReady = 1;
}

/* RealName: commitPrimaryEmitter (commit current item from primary list) */
/* Commit the pending primary emitter list: if it holds emitters, run the effect sorter/compactor and make its first emitter current; always clear the pending flag (identical twin of commitPrimaryEmitterList). */ void commitPrimaryEmitter(void) {
#define primaryList lbl_804B34B0_arr
#define currentItem gCurrentEmitter
#define hasPendingItem gEmitterCommitPending
    /* If the primary list has items, finalize/sort it and remember its first item; clear pending flag. */
    if (*((int *)((char *)&primaryList[0] + 0x100)) > 0) {
        regroupEmittersByTexture(primaryList);
        currentItem = primaryList[0];
    }
    hasPendingItem = 0;
#undef primaryList
#undef currentItem
#undef hasPendingItem
}

/* Store the given frame time in gParticleFrameTime and allow particle adds until the pass ends. */
void setParticleFrameTimeAndAllowAdds(float time) {
    gParticleFrameTime = time;
    gAllowParticleAdds = 1;
}

#pragma push
#pragma small_data off
__declspec(section ".data") extern int gPrimaryEmitterList;
#pragma scheduling invalid_target
/* End a particle update pass: advance every effect in the primary emitter list by
 * the frame time, then disallow further particle adds. */
/* End the particle update pass: advance every effect in the primary emitter list by the frame time, then disallow further particle adds. */ void endParticleUpdatePass(void) {
#define gParticleTime gParticleFrameTime
#define gAllowParticleAdd gAllowParticleAdds
    EfList *list;
    int *emitter;
    int i;
    emitter = (int *)&gPrimaryEmitterList;
    list = (EfList *)emitter;
    gAllowParticleAdd = 0;
    i = 0;
    goto test;
body:
    advanceEmitterPlayback(*emitter, gParticleTime);
    emitter++;
    i++;
test:
    if (i < list->count) goto body;
#undef gAllowParticleAdd
#undef gParticleTime
}
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
static char sEmitterList0[0x104];
static char sEmitterList1[0x104];
static char sEmitterList2[0x104];
/* Resets the effect emitter state at init: empties the three emitter lists and the table cache, clears the current-emitter index, marks a commit pending and zeroes the shared emitter word. */ void initEffectEmitterLists(void) {
    clearEmitterList(sEmitterList0);
    clearEmitterList(sEmitterList1);
    clearEffectTableCache(sEmitterList2);
    gCurrentEmitter = 0;
    gEmitterCommitPending = 1;
    lbl_8055F748 = 0;
}
/* Empty the effect system's per-frame caches: the effect-table cache and the three static emitter lists (after the reset hook). */ void resetEmitterListCaches(void) {
    noopEmitterCacheResetHook();
    resetEffectTableCacheCount(sEmitterList2);
    resetEmitterListCount(sEmitterList1);
    resetEmitterListCount(sEmitterList0);
}
#pragma pop
#pragma pop
extern void clearEmitterList(void *);
extern void clearEffectTableCache(void *);
extern void resetEffectPlayback(int);
#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
/* Reset the playback cursor of every emitter in the primary emitter list and
 * clear the particle frame time (gParticleTime). */
void resetPrimaryEmitterPlayback(void) {
    EfList *list;
    int *emitter;
    int i;
    emitter = (int *)&gPrimaryEmitterList;
    list = (EfList *)emitter;
    gParticleFrameTime = 0.0f;
    i = 0;
    goto test;
body:
    resetEffectPlayback(*emitter);
    emitter++;
    i++;
test:
    if (i < list->count) goto body;
}
#pragma pop

/* The particle system's frame time (seconds; getGameTimeSeconds returns the time
 * float at the head of the frame data block) and the flag the game's own
 * error strings call allow_particle_add: it is set for the duration of a
 * particle update pass, so adds made outside it can be reported
 * ("particle: added particle outside of ParticlePreUpdate() and
 * ParticlePostUpdate()"). */
#define gParticleTime     gParticleFrameTime
#define gAllowParticleAdd gAllowParticleAdds

/* Start a particle update pass: stamp this frame's game time and allow particle adds. */ void beginParticleUpdatePass(void) {
    /* Start a particle update pass: take this frame's time from the frame data
     * block (getGameTimeSeconds) and allow particle adds until the pass ends. */
    gParticleTime = getGameTimeSeconds();
    gAllowParticleAdd = 1;
}

#pragma scheduling invalid_target
/* End a particle update pass: block further adds, then advance every emitter in the primary list by the frame time. */ void finishParticleUpdatePass(void) {
    /* End a particle update pass: advance every effect in the primary list by the frame time, then disallow further adds. */
    struct Table { int entries[64]; int count; } *list;
    int *emitter;
    int i;
    emitter = (int *)&gPrimaryEmitterList;
    list = (struct Table *)emitter;
    gAllowParticleAdd = 0;
    i = 0;
    goto test;
body:
    advanceEmitterPlayback(*emitter, gParticleTime);
    emitter++;
    i++;
test:
    if (i < list->count) goto body;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Draw all emitters in the primary list, batching by texture slot (+0xa4):
 * switch the material only when the slot changes, wrapped in a save/restore
 * of the graphics state. */
void drawEmittersByTexture(void) {
    register float savedState;
    int *list;
    int textureSlot;
    int *item;
    int currentSlot;
    int index;
    if (gCurrentEmitter == 0) {
        return;
    }
    savedState = setFloatStateStub(lbl_80564420);
    currentSlot = *(int *)((char *)gCurrentEmitter + 0xa4);
    DrawList_ResetAndBeginMode2(currentSlot);
    item = &gPrimaryEmitterList;
    list = item;
    index = (int)(list - list);
    goto test;
loop:
    textureSlot = *(int *)((char *)*item + 0xa4);
    if (textureSlot != currentSlot) {
        DrawList_RestoreNormalMode();
        DrawList_ResetAndBeginMode2(textureSlot);
        currentSlot = textureSlot;
    }
    drawEmitterParticles(*item);
    item++;
    index++;
test:
    if (index < list[64]) goto loop;
    DrawList_RestoreNormalMode();
    setFloatStateStub(savedState);
}
#pragma pop
/* Create a particle effect: allocate the 0xB0-byte "partman" object, initialize it from effectArgs with textureId, register it in the created-effect list and the primary emitter list, then run the post-create hook with the effect's name. */ int createParticleEffect(int effectArgs, int effectName, int textureId) {
    /* Allocate a 0xB0-byte "partman" object, initialize it, register it in both lists, then run the post hook. */
    int object;

    object = operatorNew(0xB0, &partmanAllocTag);
    if (object != 0) {
        object = ((int (*)(int, int, int))fn_8028F7AC)(object, effectArgs, textureId);
    }
    appendToList(&gCreatedEffectList[0], object);
    appendToList(&gPrimaryEmitterList, object);
    noopPostCreateHook(effectName, object);
    return object;
}

extern float setFloatStateStub(float);
extern void DrawList_ResetAndBeginMode2(int);
extern void DrawList_RestoreNormalMode(void);
extern int drawEmitterParticles(int);
extern int operatorNew(int, void *);
extern int fn_8028F7AC(void *, void *, int);
extern void *operatorNewArray(int, void *);
extern void *constructNewArray(void *, void *, int, int, int);
extern int RegisterTextureByName(int, int);
extern void initEffectFromArgs(void *, void *, int);
extern void noopEmitterElementCtor(void);
extern char lbl_80348FC4[];
extern void appendToList(void *, int);
extern void noopPostCreateHook(int, int);
extern int partmanAllocTag;
extern int gCreatedEffectList[];
extern int destroyParticleSystem(int, int);
#pragma push
#pragma small_data off
/* Destroys a particle emitter: removes it from its created-list bucket, then from the secondary bucket and destroys the system. */ void destroyEffect(int emitter) {
    /* Remove arg0 from the list at gCreatedEffectList (removeParticleSystemFromBucket); if found, also remove it
     * from lbl_804B34B0_arr and destroy it via destroyParticleSystem(arg0, 1). */
    if (removeParticleSystemFromBucket(&gCreatedEffectList[0], emitter) != 0) {
        removeParticleSystemFromBucket((unsigned int *)lbl_804B34B0_arr, emitter);
        destroyParticleSystem(emitter, 1);
    }
}

#pragma push
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" int emitterCache[];
extern "C" int gPrimaryEmitterList;
extern "C" char particleTableNotFound[];
extern "C" int partmanAllocTag;
extern "C" int textureResourceName;
extern "C" int findCacheEntryByName(void *, int, int *);
extern "C" int clearEffectArgs(void *);
extern "C" void *findParamObject(const char *);
extern "C" void fn_8028E654(void *, void *);
extern "C" int Abend_Panic(const char *, ...);
extern "C" int operatorNew(int, void *);
extern "C" int fn_8028F7AC(void *, void *, int);
extern "C" void addCacheEntry(void *, int, const char *);
extern "C" void appendToList(void *, int);
extern "C" void noopPostCreateHook(int, int);
extern "C" int loadParticleEmitter(const char *tableName) {
    /* Resolve a particle table name to its emitter.  A cache hit bumps the entry's
     * refcount and returns the cached emitter; a miss resolves the table resource
     * (findParamObject), parses it into 0x8C bytes of effect args, builds a new 0xB0-byte
     * "partman" emitter from them, then caches it by name and files it in the main
     * emitter list. */
    class TableObject {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual int GetResourceId(const char *name);
    };
    int emitter;
    TableObject *table;
    volatile int cachedIndex = -1;
    if (findCacheEntryByName(emitterCache, (int)tableName, (int *)&cachedIndex) != 0) {
        char *entry = (char *)&emitterCache[0] + cachedIndex * 0x18;
        *(int *)(entry + 0x14) += 1;
        return *(int *)(entry + 0x10);
    }
    int effectArgs[35];
    clearEffectArgs(effectArgs);
    table = (TableObject *)findParamObject(tableName);
    if (table == 0) {
        Abend_Panic(particleTableNotFound, tableName);
    }
    fn_8028E654(effectArgs, table);
    emitter = operatorNew(0xB0, &partmanAllocTag);
    if (emitter != 0) {
        int resourceId = table->GetResourceId((const char *)&textureResourceName);
        emitter = fn_8028F7AC((void *)emitter, effectArgs, resourceId);
    }
    addCacheEntry(emitterCache, emitter, tableName);
    appendToList(&gPrimaryEmitterList, emitter);
    noopPostCreateHook((int)tableName, emitter);
    return emitter;
}
#pragma cplusplus off
#pragma pop

extern int releaseTableCacheRef(void *, unsigned int);
extern int emitterCache[];
/* Destroys a cached emitter: when its effect-table cache reference drops to zero, removes it from the primary emitter list and destroys the particle system. */ void destroyCachedEmitter(int emitterId) {
    /* If the emitter is in the emitterCache pool, remove it from the global emitter list and destroy it. */
    if (releaseTableCacheRef(&emitterCache[0], (unsigned int)emitterId) != 0) {
        releaseTableCacheRef(&gPrimaryEmitterList, (unsigned int)emitterId);
        destroyParticleSystem(emitterId, 1);
    }
}

#pragma pop
/* Emit particles from `emitter` at position `pos` around `basePos`, using the
 * full spread of 1.0 (sEmitFullSpread). A fixed-argument wrapper for emitEffectEntryOnPhaseWrap. */
/* Emit particles from `emitter` at `pos` around `basePos` with full spread (sEmitFullSpread); thin wrapper over emitEffectEntryOnPhaseWrap. */ void emitEffectEntryFullSpread(void *emitter, int pos, float *basePos) {
    emitEffectEntryOnPhaseWrap(emitter, pos, basePos, sEmitFullSpread);
}

extern void emitFixedRotationEffectEntry(void *, int, float *, float);
/* Forward an emit request to emitFixedRotationEffectEntry. */ void emitFixedRotationEffectThunk(void *emitter, int posA, float *basePos, float angle) {
    /* Forward to the effect emitter (emitFixedRotationEffectEntry). */
    emitFixedRotationEffectEntry(emitter, posA, basePos, angle);
}

extern void emitJitteredEffectEntry(void *, int, float *, float);
/* Forwarder: emit a particle from the emitter when its index range and probability
   allow it, applying the given angle offset (emitJitteredEffectEntry). */
/* Forwarder: emit one jittered particle from the emitter via emitJitteredEffectEntry with the given angle offset. */ void emitEffectEntryJittered(void *emitter, int param, float *basePos, float angleOffset) {
    emitJitteredEffectEntry(emitter, param, basePos, angleOffset);
}

#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
/* Map a particle type name read out of a table resource onto its code: the
 * table at particleTypeNames holds "Simple", "Animated" and "Rotating", whose
 * indexes are the codes.  A name none of them matches is logged with
 * particleTypeNotFound and comes back as PARTICLE_TYPE_UNKNOWN.  fn_8028E654
 * stores the result as the type of the particle entry it is parsing. */
/* Map a particle type name from the table resource onto its code (index in particleTypeNames); an unknown name panics and yields PARTICLE_TYPE_UNKNOWN. */ int particleTypeCodeFromName(const char *typeName) {
    char **names;
    int code;

    names = particleTypeNames;
    code = 0;
    do {
        if (stricmp(typeName, *names) == 0) {
            return code;
        }
        code++;
        names++;
    } while (code < PARTICLE_TYPE_COUNT);
    Abend_Panic(particleTypeNotFound, typeName);
    return PARTICLE_TYPE_UNKNOWN;
}
#pragma pop
void *memset(void *, int, unsigned int);
#pragma push
#pragma small_data off
/* Zeroes the 0x8C-byte nw4r::ef effect-creation descriptor before its fields are filled, and returns it. */ int clearEffectArgs(void *effectArgs) {
    /* Zero the 0x8C-byte nw4r::ef effect creation descriptor before its fields are filled. */
    memset(effectArgs, 0, 0x8Cu);
    return (int)effectArgs;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void fn_8028E654(void *arg0, void *arg1) {
    class Obj {
    public:
        virtual void v0();
        virtual int vC(const char *);
        virtual void v10();
        virtual int v14(const char *);
        virtual void v18();
        virtual int v1c(const char *);
        virtual int v20(const char *, int);
        virtual float v24(const char *);
        virtual double v28(const char *, float);
        virtual void v2c();
        virtual int v30(const char *, int);
        virtual void v34();
        virtual void v38(void *, void *, const char *, void *);
    };
    extern int particleTypeCodeFromName(void);
    extern char lbl_80348CE0[];
    extern float lbl_80564420, sEmitFullSpread;
    extern int lbl_8055C8F0, lbl_8055C8F8, lbl_8055C900, lbl_8055C908, lbl_8055C910;
    register char *base = lbl_80348CE0;
    register Obj *obj = (Obj *)arg1;
    register unsigned char *out = (unsigned char *)arg0;
    float buf[9];
    float inA[9];
    float buf2[9];
    float inB[9];
    float extra[8];
    memset(arg0, 0, 0x8C);
    obj->v14((const char *)&lbl_8055C8F0);
    *(int *)out = particleTypeCodeFromName();
    *(float *)(out + 8) = obj->v24(base + 0x7C);
    *(int *)(out + 4) = obj->v1c(base + 0x6C);
    *(float *)(out + 12) = obj->v24(base + 0x88);
    {
        double d1 = obj->v28(base + 0x94, lbl_80564420);
        double d2 = obj->v28(base + 0xA8, lbl_80564420);
        *(float *)(out + 0x10) = (float)d1;
        *(float *)(out + 0x18) = (float)d1;
        *(float *)(out + 0x14) = (float)d2;
    }
    {
        double d1 = obj->v28(base + 0xBC, lbl_80564420);
        double d2 = obj->v28(base + 0xD0, lbl_80564420);
        *(float *)(out + 0x1C) = (float)d1;
        *(float *)(out + 0x20) = (float)d2;
        *(float *)(out + 0x24) = (float)d1;
    }
    *(float *)(out + 0x28) = (float)obj->v28(base + 0xE4, lbl_80564420);
    *(int *)(out + 0x44) = obj->v20(base + 0x104, 5);
    *(float *)(out + 0x2C) = (float)obj->v28(base + 0xF4, lbl_80564420);
    *(float *)(out + 0x48) = (float)obj->v28((const char *)&lbl_8055C8F8, lbl_80564420);
    *(float *)(out + 0x30) = (float)obj->v28((const char *)&lbl_8055C900, lbl_80564420);
    *(float *)(out + 0x34) = (float)obj->v28((const char *)&lbl_8055C908, lbl_80564420);
    *(unsigned char *)(out + 0x38) = (unsigned char)obj->v30(base + 0x110, 1);
    *(float *)(out + 0x4C) = (float)obj->v28(base + 0x120, lbl_80564420);
    *(float *)(out + 0x50) = (float)obj->v28(base + 0x134, lbl_80564420);
    *(float *)(out + 0x54) = (float)obj->v28(base + 0x140, lbl_80564420);
    *(float *)(out + 0x58) = (float)obj->v28(base + 0x150, lbl_80564420);
    *(float *)(out + 0x5C) = (float)obj->v28(base + 0x15C, lbl_80564420);
    *(float *)(out + 0x78) = (float)obj->v28(base + 0x16C, lbl_80564420);
    *(float *)(out + 0x7C) = (float)obj->v28(base + 0x17C, lbl_80564420);
    *(float *)(out + 0x3C) = (float)obj->v28(base + 0x190, sEmitFullSpread);
    *(float *)(out + 0x40) = (float)obj->v28(base + 0x1A0, lbl_80564420);
    if (obj->vC(base + 0x1AC) != 0 || obj->vC(base + 0x1B8) != 0) {
        float v = (float)obj->v28(base + 0x1AC, lbl_80564420);
        *(float *)(out + 0x70) = v; *(float *)(out + 0x68) = v; *(float *)(out + 0x60) = v;
        v = (float)obj->v28(base + 0x1B8, lbl_80564420);
        *(float *)(out + 0x74) = v; *(float *)(out + 0x6C) = v; *(float *)(out + 0x64) = v;
    } else if (obj->vC(base + 0x1C8) != 0 || obj->vC(base + 0x1D4) != 0) {
        inA[0] = lbl_80564420; inA[1] = lbl_80564420; inA[2] = lbl_80564420;
        obj->v38(buf, obj, base + 0x1C8, inA);
        inB[0] = lbl_80564420; inB[1] = lbl_80564420; inB[2] = lbl_80564420;
        obj->v38(buf2, obj, base + 0x1D4, inB);
        { __typeof__(buf[0]) __load_first = buf[0]; *(float *)(out + 0x60) = buf2[0] - __load_first; } *(float *)(out + 0x64) = buf[0];
        *(float *)(out + 0x68) = buf2[1] - buf[1]; *(float *)(out + 0x6C) = buf[1];
        *(float *)(out + 0x70) = buf2[2] - buf[2]; *(float *)(out + 0x74) = buf[2];
    } else {
        *(float *)(out + 0x60) = (float)obj->v28(base + 0x1E0, lbl_80564420);
        *(float *)(out + 0x64) = (float)obj->v28(base + 0x1EC, lbl_80564420);
        *(float *)(out + 0x68) = (float)obj->v28(base + 0x1FC, lbl_80564420);
        *(float *)(out + 0x6C) = (float)obj->v28(base + 0x208, lbl_80564420);
        *(float *)(out + 0x70) = (float)obj->v28(base + 0x218, lbl_80564420);
        *(float *)(out + 0x74) = (float)obj->v28(base + 0x224, lbl_80564420);
    }
    if (obj->vC(base + 0x234) != 0) {
        extra[0] = lbl_80564420; extra[1] = lbl_80564420; extra[2] = lbl_80564420;
        obj->v38(extra, obj, base + 0x234, extra+4);
        *(float *)(out + 0x60) = lbl_80564420; *(float *)(out + 0x64) = extra[0];
        *(float *)(out + 0x68) = lbl_80564420; *(float *)(out + 0x6C) = extra[1];
        *(float *)(out + 0x70) = lbl_80564420; *(float *)(out + 0x74) = extra[2];
    }
    *(float *)(out + 0x80) = (float)obj->v28(base + 0x244, lbl_80564420);
    *(int *)(out + 0x84) = obj->v20((const char *)&lbl_8055C910, 1);
    *(unsigned char *)(out + 0x88) = (unsigned char)obj->v30(base + 0x254, 0);
}
#pragma cplusplus reset
#pragma pop

extern char lbl_80348CF8[];
extern char lbl_80348D28[];
extern int stricmp(const char *, const char *);

void clearEmitterList(void *list) {
    /* Reset the emitter list's item count to zero, emptying it. */
    ((EfList *)list)->count = 0;
}

void resetEmitterListCount(void *list) {
    /* Zero the effect-emitter list's item count at +0x100 to empty it (see EfList.count). */
    ((EfList *)list)->count = 0;
}

/* Append an emitter to an effect-emitter list: store it at item[count], then advance the count at +0x100. */ void appendToList(void *list, int emitter) {
    /* Append an emitter to this effect-emitter list: store it at item[count], then advance the count at +0x100. */
    *(int *)((char *)list + (*(int *)((char *)list + 0x100) << 2)) = emitter;
    *(int *)((char *)list + 0x100) = *(int *)((char *)list + 0x100) + 1;
}

extern int Abend_Panic(const char *, ...);
extern char lbl_80348CF8[];
extern char lbl_80348D28[];
extern int stricmp(const char *, const char *);
extern char couldNotFindSystemInBucketMsg[];
  #pragma push
  #pragma scheduling invalid_target
  #pragma scheduling on
/* Drop this emitter from an emitter bucket (EfList): clear its slot and return 1;
 * panic and return 0 when the emitter is not in the list. */
int removeParticleSystemFromBucket(unsigned int *list, unsigned int emitter) {
    unsigned int *entry = list;
    int count = ((EfList *)list)->count;
    int index = 0;
    for (; index < count; entry++, index++) {
        if (*entry == emitter) {
            list[index] = 0;
            return 1;
        }
    }
    Abend_Panic(couldNotFindSystemInBucketMsg);
    return 0;
}
#pragma pop
void clearEffectTableCache(void *table) {
    /* Reset the effect-table cache's live entry count to zero, emptying the cache. */
    ((EfTableCache *)table)->count = 0;
}

// Reset the entry count (at +0x600) of this 0x18-byte-entry cache table to zero.
void resetEffectTableCacheCount(void *table) {
    /* Empty the effect-table cache by resetting its live entry count at +0x600 (see EfTableCache.count); twin of clearEffectTableCache. */
    ((EfTableCache *)table)->count = 0;
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling off
/* findCacheEntryByName - look one resource name up in the effect-table cache: compare
 * it (strnicmp, first 15 bytes) with each live 0x18-byte entry and, on a hit, store
 * the entry index and return 1; return 0 when no entry matches. */
int findCacheEntryByName(void *table, int name, int *outIndex) {
    EfTableCacheEntry *entry;
    int index;
    entry = (EfTableCacheEntry *)table;
    index = 0;
    while (index < ((EfTableCache *)table)->count) {
        if (strcollThunk(name, entry, 15) == 0) {
            *outIndex = index;
            return 1;
        }
        entry++;
        index++;
    }
    return 0;
}
#pragma pop
extern int strcollThunk(int, void *, int);
extern char *strncpy(char *, const char *, unsigned int);
#pragma scheduling invalid_target
/* Append a 0x18-byte cache entry to the table: name (16 bytes), instance value at +0x10, refcount 1 at +0x14, then advance the entry count at +0x600. */
void addCacheEntry(void *cache, int instance, const char *name) {
    strncpy((char *)cache + *(int *)((char *)cache + 0x600) * 0x18, name, 0x10);
    *(char *)((char *)cache + *(int *)((char *)cache + 0x600) * 0x18 + 0xF) = 0;
    *(int *)((char *)cache + *(int *)((char *)cache + 0x600) * 0x18 + 0x10) = instance;
    *(int *)((char *)cache + *(int *)((char *)cache + 0x600) * 0x18 + 0x14) = 1;
    ++*(int *)((char *)cache + 0x600);
}
#pragma scheduling on
/* Release one reference to the effect-table instance systemId in the effect-table
 * cache (EfTableCache); returns 1 when its refcount reaches 0, panics when absent. */
int releaseTableCacheRef(void *cache, unsigned int systemId) {
    char *base = (char *)cache;
    char *entry = base;
    int entryIndex = 0;
    int entryCount = *(int *)(base + 0x600); /* cache->count: live entries */
    while (entryCount > 0) {
        if (*(unsigned int *)(entry + 0x10) == systemId) { /* entry->instance */
            int *refCount = (int *)(base + entryIndex * 0x18 + 0x14); /* entry->refCount */
            *refCount -= 1;
            return *refCount == 0;
        }
        entry += 0x18;
        entryIndex++;
        entryCount--;
    }
    Abend_Panic(couldNotFindSystemInBucketMsg);
    return 0;
}

#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
#pragma dont_inline on
/* Split an emitter list into its priority buckets: every emitter of `srcList`
 * is appended to the EfList at buckets + (priority - 1) * 0x104, the emitter's
 * priority (+0x44) being 1..9.  The priority sort runs before each bucket is
 * grouped by texture, so emitters sharing a texture end up drawn together. */
void sortEmittersByPriority(int buckets, int *srcList) {
    int *base;
    int *cursor;
    int i;
    EfEmitter *item;
    int priority;
    base = srcList;
    cursor = base;
    i = 0;
    goto test;
body:
    item = (EfEmitter *)*cursor;
    priority = item->priority;
    appendToList((char *)buckets + (priority - 1) * sizeof(EfList), (int)item);
    cursor++;
    i++;
test:
    if (i < ((EfList *)base)->count) goto body;
}
#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
/* The first texture the two emitter lists have in common: for every emitter of
 * `listA` whose texture is not `excludeTexId` (the one the previous list
 * already carried over), look for an emitter of `listB` drawn with the same
 * texture.  findNextSharedEmitterTexture calls it on a list and the next non-empty one, and
 * regroupEmittersByTexture uses the handle it returns to keep that texture together across
 * the two runs; EF_NO_TEXTURE means the lists share no texture. */
/* First texture the two priority-group emitter lists have in common: for every emitter of listA whose texture is not excludeTexId (the one the previous group already carried over), look for an emitter of listB drawn with the same texture and return that handle; EF_NO_TEXTURE means they share none. */ int findSharedEmitterTexture(int *listA, int *listB, int excludeTexId) {
    int outerListCount;
    int outerIndex;
    EfEmitter *emitter;
    int innerListCount;
    int innerIndex;
    int textureId;
    EfEmitter **innerCursor;
    int foundSameTexture;
    int otherTextureId;
    outerListCount = ((EfList *)listA)->count;
    for (outerIndex = 0; outerIndex < outerListCount; outerIndex++) {
        textureId = ((EfEmitter *)*listA)->texHandle;
        if (textureId != excludeTexId) {
            innerListCount = ((EfList *)listB)->count;
            innerCursor = (EfEmitter **)listB;
            foundSameTexture = 0;
            innerIndex = 0;
            goto inner_check;
inner_body:
            emitter = *innerCursor;
            innerCursor++;
            innerIndex++;
            otherTextureId = emitter->texHandle;
            foundSameTexture = (textureId == otherTextureId);
inner_check:
            if (foundSameTexture == 0 && innerIndex < innerListCount) goto inner_body;
            if (foundSameTexture != 0) return textureId;
        }
        listA++;
    }
    return EF_NO_TEXTURE;
}
#pragma pop
/* First texture the priority group `index` shares with the next non-empty group:
 * scans groups index+1..8 for the first that holds any emitter and asks
 * findSharedEmitterTexture for a texture common to group `index` and that group, excluding
 * `excludeTexId` (the texture the previous group already carried over).  Returns
 * EF_NO_TEXTURE when no later group holds an emitter.  `lists` is the base of the
 * nine EfList groups (0x104 bytes each); nextList walks them for the count test
 * while the call recomputes each group's address from `lists`. */
/* First texture shared with the next non-empty priority group's emitter list. */ int findNextSharedEmitterTexture(int *lists, int index, int excludeTexId) {
    int next;
    int *nextList;
    next = index + 1;
    nextList = (int *)((char *)lists + next * 0x104);
    for (; next < 9; nextList = (int *)((char *)nextList + 0x104), next++) {
        if (((EfList *)nextList)->count > 0)
            return findSharedEmitterTexture((int *)((char *)lists + index * 0x104), (int *)((char *)lists + next * 0x104), excludeTexId);
    }
    return EF_NO_TEXTURE;
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling 603
#pragma cplusplus on
extern "C" void groupEmittersByTexture(int *list, int prevTex, int nextTex)
{
    /* Reorder one effect emitter list for texture-run efficiency: emitters drawn
       with prevTex are pinned to the front (the run before this list still has
       that texture bound), emitters with nextTex are pinned to the end (the next
       list reuses that texture), and every other emitter is followed by the
       later emitters sharing its texture. prevTex/nextTex of EF_NO_TEXTURE mean
       that end has no pinned group. */
    int n1 = 0;
    int n3 = 0;
    int n2 = 0;
    EfEmitter *tmp[64];
    EfEmitter **dst;
    EfEmitter *item;
    int i;

    memset(tmp, 0, sizeof(tmp));

    if (prevTex != EF_NO_TEXTURE) {
        dst = tmp;
        for (i = 0; i < ((EfList *)list)->count; i++) {
            item = (EfEmitter *)((EfList *)list)->item[i];
            if (item->texHandle == prevTex) {
                *dst++ = item;
                n1++;
            }
        }
    }

    if (nextTex != EF_NO_TEXTURE) {
        for (i = 0; i < ((EfList *)list)->count; i++) {
            int texId = ((EfEmitter *)((EfList *)list)->item[i])->texHandle;
            if (texId == nextTex) {
                tmp[((EfList *)list)->count - n2 - 1] = (EfEmitter *)((EfList *)list)->item[i];
                n2++;
            }
        }
    }

    {
        EfEmitter *grouped;
        int j;
        int texId;
        EfEmitter **cursor;
        EfEmitter **others;
        EfEmitter **scan;
        EfEmitter *emitter;
        int index;

        others = tmp + n1;
        cursor = (EfEmitter **)list;
        for (index = 0; index < ((EfList *)list)->count; cursor++, index++) {
            emitter = *cursor;
            texId = emitter->texHandle;
            if (texId != prevTex && texId != nextTex) {
                bool equal = false;
                scan = others;
                j = 0;
                while (!equal && j < n3) {
                    grouped = *scan++;
                    j++;
                    equal = (texId == grouped->texHandle);
                }
                if (!equal) {
                    EfEmitter **rest;
                    EfEmitter **slot;
                    EfEmitter *sibling;
                    int k;
                    others[n3] = emitter;
                    n3++;
                    k = index + 1;
                    rest = (EfEmitter **)list + k;
                    slot = others + n3;
                    for (; k < ((EfList *)list)->count; rest++, k++) {
                        sibling = *rest;
                        if (sibling->texHandle == texId) {
                            *slot++ = sibling;
                            n3++;
                        }
                    }
                }
            }
        }
    }

    memcpy(list, tmp, ((EfList *)list)->count * 4);
}
#pragma cplusplus reset
#pragma pop
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void regroupEmittersByTexture(int *emitterList)
{
    struct EfListCtor {
        void *item[64];
        int count;
        EfListCtor() : count(0) {}
    };
    EfListCtor lists[9];
    int lastTex;
    int outIndex;
    int group;

    /* Sorts emitterList into nine priority buckets, then regroups each bucket by
     * the texture it shares with a later bucket (EF_NO_TEXTURE when none) and
     * copies the reordered emitters back over emitterList in place. */
    sortEmittersByPriority((int)lists, emitterList);
    lastTex = EF_NO_TEXTURE;
    outIndex = 0;
    for (group = 0; group < 9; group++) {
        int result = findNextSharedEmitterTexture((int *)lists, group, lastTex);
        groupEmittersByTexture((int *)&lists[group], lastTex, result);
        memcpy((char *)emitterList + outIndex * 4, &lists[group], lists[group].count * 4);
        lastTex = result;
        outIndex += lists[group].count;
    }
}
#pragma cplusplus reset
#pragma pop
extern float randFloatInRange(int, float, float);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Build a 3D emit position: basePos scaled per axis, plus a random offset in [-jitter, +jitter] scaled by spread, with spread*yBias added to Y. */ void computeEmitPosition(float *out, const float *basePos, const float *jitter, const float *scale, float yBias, float spread) {
    out[0] = basePos[0] * scale[0] + spread * randFloatInRange(0, -jitter[0], jitter[0]);
    out[1] = basePos[1] * scale[1] + spread * randFloatInRange(0, -jitter[1], jitter[1]);
    out[2] = basePos[2] * scale[2] + spread * randFloatInRange(0, -jitter[2], jitter[2]);
    out[1] += spread * yBias;
}
#pragma scheduling on
#pragma pop
extern char lbl_80348F9C[];
#pragma scheduling invalid_target
/* Return sqrt of a power-of-4 mask (1,4,16,64 -> 1,2,4,8); panic on bad input. */ int powerOf4Sqrt(int powerOf4) {
    /* Map a single-bit mask at position 0,2,4,6 to the corresponding 1,2,4,8 bit. */
    int shift;
    int result;
    result = 0;
    shift = 0;
    for (; result < 4; shift += 2, result++) {
        if (powerOf4 == (1 << shift)) {
            return 1 << result;
        }
    }
    Abend_Panic(lbl_80348F9C, powerOf4);
    return 0;
}
/* No-op post-creation hook: called with the caller's name/argument and the
 * newly created partman object, but its body is empty. */
/* Empty post-creation hook called after a partman object is created. */ void noopPostCreateHook(int nameOrArg, int newObject) {
}

#pragma pop
/* Empty hook at the start of resetEmitterListCaches; the effect table cache and
   emitter lists are reset by the caller, so there is nothing extra to clear. */
void noopEmitterCacheResetHook(void) {
}

extern void effectBaseDestructor(void);
/* Destructor for nw4r::ef::Effect: installs this class's vtable, runs the base
 * destructor, and frees the object when shouldDelete is positive. */
void *__dt__Q34nw4r2ef6EffectFv_8028F5A8(void *effect, int shouldDelete) {
    if (effect) {
        *(void **)effect = lbl_803490D4; /* nw4r::ef::Effect vtable */
        effectBaseDestructor();
        if (shouldDelete > 0) fn_80128668(effect);
    }
    return effect;
}

extern double fmodThunk(double, double);
extern float sEmitFullSpread, lbl_80564430, lbl_80564434, lbl_80564438;
extern double lbl_80564428;
#pragma push
#pragma processor 750
void fn_8028F608(float *out0, float *out1, float (*matrix)[3], float angle)
{
  extern double fmodThunk(double, double);
  extern float sEmitFullSpread;
  extern float lbl_80564430;
  extern float lbl_80564434;
  extern float lbl_80564438;
  float x;
  float d;
  float d2;
  float a;
  float b;
  float g;
  float e;
  float c;
  float y;
  float h;
  union 
  {
    float f;
    unsigned int u;
  } bits;
  d = (bits.f = ((float) fmodThunk(angle, 6.283185307179586)) - lbl_80564430);
  if (!(bits.u & 0x80000000))
  {
    if (1)
    {
      if (1)
      {
      }
      x = sEmitFullSpread - ((((lbl_80564434 * d) / lbl_80564430) - sEmitFullSpread) * (((lbl_80564434 * d) / lbl_80564430) - sEmitFullSpread));
    }
  }
  else
  {
    d = -d;
    x = -(sEmitFullSpread - ((((lbl_80564434 * d) / lbl_80564430) - sEmitFullSpread) * (((lbl_80564434 * d) / lbl_80564430) - sEmitFullSpread)));
  }
  d2 = (bits.f = ((float) fmodThunk(lbl_80564438 + angle, 6.283185307179586)) - lbl_80564430);
  if (!((bits.u & 0xFFFFFFFFFFFFFFFFu) & 0x80000000))
  {
    y = sEmitFullSpread - ((((lbl_80564434 * d2) / lbl_80564430) - sEmitFullSpread) * (((lbl_80564434 * d2) / lbl_80564430) - sEmitFullSpread));
  }
  else
  {
    d2 = -d2;
    y = -(sEmitFullSpread - ((((lbl_80564434 * d2) / lbl_80564430) - sEmitFullSpread) * (((lbl_80564434 * d2) / lbl_80564430) - sEmitFullSpread)));
  }
  a = matrix[0][0];
  b = matrix[1][0];
  c = matrix[0][1];
  e = matrix[1][1];
  g = matrix[0][2];
  h = matrix[1][2];
  out0[0] = (y * a) + (x * b);
  out0[1] = (y * c) + (x * e);
  out0[2] = (y * g) + (x * h);
  out1[0] = (y * b) - (x * a);
  out1[1] = (y * e) - (x * c);
  out1[2] = (y * h) - (x * g);
}
#pragma pop
int fn_8028F7AC(void *arg0, void *arg1, int arg2) {
    int count;
    int poolCount;
    void *buffer;
    void *result;

    ((int (*)(void *))clearEffectArgs)(arg0);
    ((void (*)(void *, void *))initEffectFromArgs)(arg0, arg1);
    count = *(int *)((char *)arg1 + 4);
    poolCount = count;
    buffer = operatorNewArray(count * 0x28 + 0x10, lbl_80348FC4);
    result = constructNewArray(buffer, (void *)noopEmitterElementCtor, 0, 0x28, count);
    *(int *)((char *)arg0 + 0x98) = *(int *)((char *)arg1 + 4);
    *(void **)((char *)arg0 + 0x8c) = result;
    *(void **)((char *)arg0 + 0xa4) = (void *)RegisterTextureByName(arg2, 0);
    return (int)arg0;
}
#pragma pop
/* No-op element-constructor callback for constructNewArray: passed when fn_8028F7AC
 * builds its 0x28-byte-per-element array; elements need no initialization. */
/* No-op element ctor for the 0x28-byte emitter element array; elements need no init. */ void noopEmitterElementCtor(void) {}

/* Destroys an object: releases its subobject, frees its buffer, and optionally deletes it. */
/* Destroys a particle system: releases its texture ref (+0xA4), frees its buffer (+0x8C), and optionally frees the object. */ int destroyParticleSystem(int object, int shouldDelete) {
    int particleBuffer;
    if (object != 0) {
        releaseTextureRef(*(int *)(object + 0xA4));
        particleBuffer = *(int *)(object + 0x8C);
        if (particleBuffer != 0) freeNewArrayBlock(particleBuffer - 0x10);
        if (shouldDelete > 0) fn_80128668((void *)object);
    }
    return object;
}

/* Reset an effect's timed playback cursor: index (-1) and count (0) at +0x90/+0x94, phase (0.0) at +0x9C. */
void resetEffectPlayback(int effect) {
    volatile int *fields = (volatile int *)effect;
    float initialPhase = lbl_80564420;
    fields[36] = -1;
    fields[37] = 0;
    *(volatile float *)((char *)effect + 0x9C) = initialPhase;
}

extern float s_floatEpsilon;
__declspec(section ".data") extern float s_floatEpsilon;
/* Advance one emitter's timed playback cursor by the frame time: wrap the 0..1 phase at
 * +0x9C (with s_floatEpsilon as the wrap tolerance) and add its per-frame step (+0xC), then
 * move the cursor (+0x90) to the first path entry whose time (entry+0x18, stride 0x28 from
 * the array at +0x8C) has been reached, i.e. is not below (timeNow - start time at +8).
 * Entries [0, +0x94) emit this frame, [+0x94, +0x98) are path-only samples, so running past
 * +0x94 wraps the search back to the head, and an exhausted path deactivates the effect
 * (cursor -1, emission count 0). */
void advanceEmitterPlayback(int playbackState, float timeNow) {
    char *p = (char *)playbackState;
    float *phase = (float *)(p + 0x9C);
    float threshold;
    int cursor, activeCount, totalCount, i, j;

    if (*phase >= sEmitFullSpread - s_floatEpsilon) {
        *phase = *phase - sEmitFullSpread;
    }
    cursor = *(int *)(p + 0x90);
    *phase = *phase + *(float *)(p + 0xC);
    if (cursor < 0) return;

    threshold = timeNow - *(float *)(p + 8);
    activeCount = *(int *)(p + 0x94);
    i = cursor;
    if (i < activeCount) {
        while (i < activeCount && *(float *)(*(char **)(p + 0x8C) + i * 0x28 + 0x18) < threshold) {
            i++;
        }
        if (i != activeCount) {
            *(int *)(p + 0x90) = i;
            return;
        }
        *(int *)(p + 0x90) = -1;
        *(int *)(p + 0x94) = 0;
        return;
    }

    totalCount = *(int *)(p + 0x98);
    while (i < totalCount && *(float *)(*(char **)(p + 0x8C) + i * 0x28 + 0x18) < threshold) {
        i++;
    }
    if (i == totalCount) {
        j = 0;
        while (j < activeCount && *(float *)(*(char **)(p + 0x8C) + j * 0x28 + 0x18) < threshold) {
            j++;
        }
        if (j != activeCount) {
            *(int *)(p + 0x90) = j;
            return;
        }
        *(int *)(p + 0x90) = -1;
        *(int *)(p + 0x94) = 0;
        return;
    }
    *(int *)(p + 0x90) = i;
}

#pragma cplusplus on
#pragma push
#pragma scheduling invalid_target
extern "C" int drawEmitterParticles(int emitter) {
    /* Draw an emitter's pending particle entries through its type's draw function
     * in gParticleDrawTable, splitting the range when the playback index at +0x90
     * has wrapped past the fill count at +0x94 (capacity at +0x98). */
    class ParticleEmitter {
    public:
        virtual void draw(int entries, int count) = 0;
    };
    typedef void (ParticleEmitter::*DrawMethod)(int, int);
    ParticleEmitter *emitterObj;
    int fillCount;
    int playbackIndex;
    int capacity;
    int entriesPtr;

    emitterObj = (ParticleEmitter *)emitter;
    playbackIndex = *(int *)((char *)emitter + 0x90);
    if (playbackIndex < 0) goto done;
    fillCount = *(int *)((char *)emitter + 0x94);
    if (playbackIndex < fillCount) {
        entriesPtr = *(int *)((char *)emitter + 0x8c) + playbackIndex * 0x28;
        (emitterObj->*(((DrawMethod *)gParticleDrawTable)[*(int *)emitter]))(entriesPtr, fillCount - playbackIndex);
        goto done;
    }
    capacity = *(int *)((char *)emitter + 0x98);
    entriesPtr = *(int *)((char *)emitter + 0x8c) + playbackIndex * 0x28;
    (emitterObj->*(((DrawMethod *)gParticleDrawTable)[*(int *)emitter]))(entriesPtr, capacity - playbackIndex);
    (emitterObj->*(((DrawMethod *)gParticleDrawTable)[*(int *)emitter]))(*(int *)((char *)emitter + 0x8c), *(int *)((char *)emitter + 0x94));
done:
    ;
}
#pragma pop
#pragma cplusplus reset
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma dont_inline on
/* Emit one effect entry when the emitter's wrapped phase at +0x9C has reached
 * 1.0 (1.0 - s_floatEpsilon) and its playback index at +0x90 differs from the entry
 * count at +0x94: build a random 3D value from the +0x10/+0x1C/+0x28 fields and
 * forward it with appendParticleEntry. */
/* Emit one effect entry when the emitter's wrapped phase (+0x9C) reached 1.0 and its playback index (+0x90) differs from the entry count (+0x94): build a randomized position with computeEmitPosition and append it with the fixed rotation lbl_80564420 and the caller's scale. */ void emitFixedRotationEffectEntry(void *emitter, int entryParam, float *basePos, float scale) {
    extern void appendParticleEntry(void *, int, float *, float, float);
    float generatedPos[3];
    int shouldEmit = 0;

    if (*(float *)((char *)emitter + 0x9C) >=
            1.0f - s_floatEpsilon &&
        *(int *)((char *)emitter + 0x90) != *(int *)((char *)emitter + 0x94))
        shouldEmit = 1;
    if (shouldEmit != 0) {
        computeEmitPosition(generatedPos, basePos,
                    (float *)((char *)emitter + 0x10),
                    (float *)((char *)emitter + 0x1C),
                    *(float *)((char *)emitter + 0x28), sEmitFullSpread);
        appendParticleEntry(emitter, entryParam, generatedPos, lbl_80564420, scale);
    }
}
#pragma scheduling on
#pragma pop

#pragma push
#pragma dont_inline on
/* Emit one effect entry when the emitter's wrapped phase at +0x9C has reached
 * 1.0 (1.0 - s_floatEpsilon) and its playback index at +0x90 differs from the
 * entry count at +0x94: build a random 3D value from the +0x10/+0x1C/+0x28
 * fields, scaled by `spread`, and forward it with appendParticleEntry. */
/* Emit one effect entry when the emitter's wrapped phase reached 1.0 and its playback index lags the entry count; position comes from computeEmitPosition scaled by spread. */ void emitEffectEntryOnPhaseWrap(void *emitter, int posParam, float *basePos, float spread) {
    extern void appendParticleEntry(void *, int, float *, float, float);
    extern float sEmitFullSpread;
    extern float s_floatEpsilon;
    extern float lbl_80564420;
    float emitPos[2];
    int shouldEmit = 0;

    if (*(float *)((char *)emitter + 0x9C) >=
            1.0f - s_floatEpsilon &&
        *(int *)((char *)emitter + 0x90) != *(int *)((char *)emitter + 0x94))
        shouldEmit = 1;
    if (shouldEmit != 0) {
        computeEmitPosition(emitPos, basePos,
                    (float *)((char *)emitter + 0x10),
                    (float *)((char *)emitter + 0x1C),
                    *(float *)((char *)emitter + 0x28), spread);
        appendParticleEntry(emitter, posParam, emitPos, lbl_80564420, sEmitFullSpread);
    }
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma dont_inline on
extern float randFloatBetween(float, float);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma dont_inline on
/* Emits an effect at a computed position when the emitter is active and its index has changed. */
/* Emit one effect entry with a random angle jitter: when the emitter's wrapped phase (+0x9C) reached 1.0 and its playback index (+0x90) differs from the entry count (+0x94), build a randomized position with computeEmitPosition and append it with rotation = angleOffset + randFloatBetween(-angleRange, angleRange). */ void emitJitteredEffectEntry(void *emitter, int entryParam, float *basePos, float angleOffset) {
    extern void appendParticleEntry(void *, int, float *, float, float);
    float emitPos[3];
    float angleRange;
    int shouldEmit = 0;
    if (*(float *)((char *)emitter + 0x9C) >= 1.0f - s_floatEpsilon &&
        *(int *)((char *)emitter + 0x90) != *(int *)((char *)emitter + 0x94)) {
        shouldEmit = 1;
    }
    if (shouldEmit != 0) {
        computeEmitPosition(emitPos, basePos, (float *)((char *)emitter + 0x10),
                    (float *)((char *)emitter + 0x1C),
                    *(float *)((char *)emitter + 0x28), sEmitFullSpread);
        angleRange = *(float *)((char *)emitter + 0x2C);
        appendParticleEntry(emitter, entryParam, emitPos,
                    angleOffset + randFloatBetween(-angleRange, angleRange),
                    sEmitFullSpread);
    }
}
#pragma scheduling on
#pragma pop

#pragma pop
extern int powerOf4Sqrt(int);
extern double lbl_80564440;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Start an effect up from its create-args block: copy the 0x8C bytes of
 * parameters the effect creators filled in (clearEffectArgs cleared them) into the
 * fresh effect object field by field, cache 1.0f / period at +0xA0, clamp the
 * blend float at +0x34 to [0.0f, 1.0f], and for effect type 1 turn the
 * power-of-4 count at +0x84 into its square root at +0xA8 with 1.0f/it at
 * +0xAC.  The timed playback cursor is reset last (resetEffectPlayback).  Called by
 * fn_8028F7AC, which allocates the particle array right afterwards. */
void initEffectFromArgs(void *effectOut, void *createArgs, int unused) {
    volatile EfEffect *args = (volatile EfEffect *)createArgs;
    EfEffect *effect = (EfEffect *)effectOut;
    unsigned char f89;
    unsigned char en88;
    int powerOf4;
    float f80;
    float f7c;
    float f78;
    float f74;
    float f70;
    float f6c;
    float f68;
    float f64;
    float f60;
    float f5c;
    float f58;
    float f54;
    float f50;
    float f4c;
    float f48;
    int f44;
    float f40;
    float f3c;
    int en38;
    float blend;
    float f30;
    float f2c;
    float f28;
    int f24;
    int f20;
    int f1c;
    int f18;
    int f14;
    int f10;
    float fc;
    float period;
    int emitterCount;
    int mode;
    float invPeriod;
    int sqrtCount;

    period = args->period;
    effect = (EfEffect *)effectOut;
    invPeriod = sEmitFullSpread;
    mode = args->mode;
    invPeriod = invPeriod / period;
    emitterCount = args->emitterCount;
    fc = args->fc;
    f10 = args->f10;
    f14 = args->f14;
    f18 = args->f18;
    f1c = args->f1c;
    f20 = args->f20;
    f24 = args->f24;
    f28 = args->f28;
    f2c = args->f2c;
    f30 = args->f30;
    blend = args->blend;
    en38 = args->en38;
    f3c = args->f3c;
    f40 = args->f40;
    f44 = args->f44;
    f48 = args->f48;
    f4c = args->f4c;
    f50 = args->f50;
    f54 = args->f54;
    f58 = args->f58;
    f5c = args->f5c;
    f60 = args->f60;
    f64 = args->f64;
    f68 = args->f68;
    f6c = args->f6c;
    f70 = args->f70;
    f74 = args->f74;
    f78 = args->f78;
    f7c = args->f7c;
    f80 = args->f80;
    powerOf4 = args->powerOf4;
    en88 = args->en88;
    f89 = args->f89;
    effect->mode = mode;
    effect->emitterCount = emitterCount;
    effect->period = period;
    effect->fc = fc;
    effect->f10 = f10;
    effect->f14 = f14;
    effect->f18 = f18;
    effect->f1c = f1c;
    effect->f20 = f20;
    effect->f24 = f24;
    effect->f28 = f28;
    effect->f2c = f2c;
    effect->f30 = f30;
    effect->blend = blend;
    effect->en38 = en38;
    effect->f3c = f3c;
    effect->f40 = f40;
    effect->f44 = f44;
    effect->f48 = f48;
    effect->f4c = f4c;
    effect->f50 = f50;
    effect->f54 = f54;
    effect->f58 = f58;
    effect->f5c = f5c;
    effect->f60 = f60;
    effect->f64 = f64;
    effect->f68 = f68;
    effect->f6c = f6c;
    effect->f70 = f70;
    effect->f74 = f74;
    effect->f78 = f78;
    effect->f7c = f7c;
    effect->f80 = f80;
    effect->powerOf4 = powerOf4;
    effect->en88 = en88;
    effect->f89 = f89;
    effect->invPeriod = invPeriod;
    switch (mode) {
    case 1:
        sqrtCount = powerOf4Sqrt(powerOf4);
        effect->invSqrtCount = 1.0f / (float)sqrtCount;
        effect->sqrtCount = sqrtCount;
        break;
    default:
        break;
    }
    {
        float temp = effect->blend;
        float clamped = (sEmitFullSpread < temp) ? sEmitFullSpread : temp;
        clamped = (clamped > lbl_80564420) ? clamped : lbl_80564420;
        effect->blend = clamped;
    }
    resetEffectPlayback((int)effectOut);
}

extern int randomIntBelow(int);
extern int Abend_Log(void *, const char *, ...);
extern char lbl_8055C918[4];
extern char lbl_80349024[];
extern char lbl_80349078[];
extern unsigned char lbl_8055F74C;
#pragma cplusplus on
void appendParticleEntry(void *emitterPtr, int basePosAddr, float *generatedPos, float rotation, float scale) {
    /* Append one particle entry to the emitter's ring buffer: pack the base/generated position pair and the mode-dependent color/rotation byte, warn once if called outside the particle update window. */
    EfEntry2 entry;
    EfEntry2 *dst;
    EfObj *emitter = (EfObj *)emitterPtr;
    float *basePos = (float *)basePosAddr;
    if (gAllowParticleAdds == 0 && lbl_8055F74C == 0) {
        lbl_8055F74C = 1;
        Abend_Log(lbl_8055C918, lbl_80349024);
    }
    entry.p.a.x = basePos[0];
    entry.p.a.y = basePos[1];
    entry.p.a.z = basePos[2];
    entry.p.b.x = generatedPos[0];
    entry.p.b.y = generatedPos[1];
    entry.p.b.z = generatedPos[2];
    entry.v6 = gParticleFrameTime;
    entry.f1 = scale;
    switch (emitter->mode) {
    case 0:
        entry.c0 = emitter->en38 ? randomIntBelow(4) : 0;
        break;
    case 1:
        entry.c1 = emitter->en88 ? randomIntBelow(emitter->v84) : 0;
        break;
    case 2:
        entry.c2 = emitter->en38 ? randomIntBelow(0xff) : 0;
        entry.f0 = rotation;
        break;
    default:
        Abend_Panic(lbl_80349078, emitter->mode);
        break;
    }
    if (emitter->head < 0) {
        dst = (EfEntry2 *)emitter->buf;
        dst->p = entry.p;
        dst->v6 = entry.v6;
        dst->c0 = entry.c0;
        dst->c1 = entry.c1;
        dst->c2 = entry.c2;
        dst->f0 = entry.f0;
        dst->f1 = entry.f1;
        emitter->head = 0;
        emitter->tail = 1;
        return;
    }
    dst = (EfEntry2 *)emitter->buf + emitter->tail;
    dst->p = entry.p;
    dst->v6 = entry.v6;
    dst->c0 = entry.c0;
    dst->c1 = entry.c1;
    dst->c2 = entry.c2;
    dst->f0 = entry.f0;
    dst->f1 = entry.f1;
    emitter->tail = (emitter->tail + 1) % emitter->cap;
}
#pragma cplusplus reset
extern float sEmitFullSpread, lbl_80564448, lbl_8056444C, lbl_80564450, lbl_80564454, lbl_80564458;
extern float lbl_8056445C;
typedef struct { float x, y, z; unsigned int color; float u, v; } EfVtx;
typedef struct { float m[9]; } EfMtx3;
#pragma scheduling off
void fn_80290160(void *arg0, void *arg1, void *arg2, float farg0)
{
  float a;
  float h;
  float n;
  float w;
  float ac;
  float al;
  float b;
  float i;
  float p;
  float v;
  float f;
  float m;
  float r;
  float aa;
  float e;
  float o;
  float t;
  float z;
  float ak;
  float new_var;
  float g;
  float l;
  float x;
  float ah;
  float j;
  float s;
  float ag;
  float aj;
  float am;
  float an;
  float d;
  float q;
  float u;
  float af;
  float ai;
  float c;
  float ad;
  float k;
  float ae;
  float ab;
  float y;
  volatile float spill10;
  volatile float spillC;
  volatile float spill8;
  a = *((volatile float *) (&lbl_8056444C));
  b = *((volatile float *) (((char *) arg0) + 0xa0));
  c = a * farg0;
  e = *((volatile float *) (&lbl_80564448));
  d = farg0 * b;
  f = *((volatile float *) (((char *) arg0) + 0x34));
  g = *((volatile float *) (&lbl_80564454));
  h = g * f;
  i = *((volatile float *) (&lbl_80564450));
  j = e * d;
  k = *((volatile float *) (&sEmitFullSpread));
  l = f * d;
  m = h * d;
  n = *((volatile float *) (((char *) arg0) + 0x30));
  o = j - i;
  p = *((volatile float *) (&lbl_80564458));
  q = j - k;
  r = o * m;
  s = *((volatile float *) (((char *) arg2) + 0x10));
  t = q * l;
  u = *((volatile float *) (((char *) arg2) + 0xc));
  v = p * n;
  w = k + r;
  x = *((volatile float *) (((char *) arg2) + 0x14));
  y = k + t;
  z = *((volatile float *) arg2);
  aa = *((volatile float *) (((char *) arg2) + 4));
  ab = c * w;
  ac = *((volatile float *) (((char *) arg2) + 8));
  ad = s * y;
  ae = u * y;
  af = (new_var = x * y);
  ag = v * ab;
  ah = ae * farg0;
  spill8 = ae;
  ai = af * farg0;
  aj = ad - ag;
  ak = z + ah;
  al = ac + ai;
  spill10 = af;
  am = aj * farg0;
  spillC = aj;
  an = aa + am;
  *((float *) arg1) = ak;
  *((float *) (((char *) arg1) + 8)) = al;
  *((float *) (((char *) arg1) + 4)) = an;
}
extern void *DrawList_getCurrentMatrix(void);
extern void DrawList_SubmitTriangles(void *, int, void *, int);
extern float PSVECDotProduct(float *, float *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
void fn_80290224(void *arg0, void *arg1, int arg2) {
    typedef struct {
        EfMtx3 m;
        EfVec p;
    } EfCam;
    typedef struct {
        float x, y, z;
        unsigned int color;
    } BufVtxHead;
    typedef struct {
        BufVtxHead h;
        float u, v;
    } BufVtx;
    struct {
        BufVtx v[32];
        short idx[48];
        int count;
    } buf;
    EfVtx q[4];
    EfCam cam;
    EfVec dsub;
    EfVec dadd;
    EfVec pos;
    EfVec dir;
    int i;
    char *p;
    float t, tm, k, alpha, nh, one, h;
    int r, g, b, a;

    {
        float *bb = (float *)DrawList_getCurrentMatrix();
        dsub.x = bb[3] - bb[0];
        dsub.y = bb[4] - bb[1];
        dsub.z = bb[5] - bb[2];
        one = gParticleFrameTime;
        dadd.x = bb[3] + bb[0];
        dadd.y = bb[4] + bb[1];
        dadd.z = bb[5] + bb[2];
    }
    for (i = 0; i < 8; i++) {
        buf.idx[i * 6 + 0] = i * 4;
        buf.idx[i * 6 + 1] = i * 4 + 1;
        buf.idx[i * 6 + 2] = i * 4 + 2;
        buf.idx[i * 6 + 3] = i * 4;
        buf.idx[i * 6 + 4] = i * 4 + 2;
        buf.idx[i * 6 + 5] = i * 4 + 3;
    }
    buf.count = 0;
    p = (char *)arg1;
    for (i = 0; i < arg2; i++, p += 0x28) {
        float *bb;
        float fa, fb, fc, fd;
        unsigned int col;
        unsigned char cr, cg, cb;
        t = one - *(float *)(p + 0x18);
        h = 0.5f * (*(float *)((char *)arg0 + 0x54) + *(float *)((char *)arg0 + 0x50) * t
              + 0.5f * *(float *)((char *)arg0 + 0x4c) * (t * t));
        k = t * *(float *)((char *)arg0 + 0xa0);
        fn_80290160(arg0, &pos, p, t);
        bb = (float *)DrawList_getCurrentMatrix();
        cam = *(EfCam *)bb;
        dir.x = cam.p.x - pos.x;
        dir.y = cam.p.y - pos.y;
        dir.z = cam.p.z - pos.z;
        tm = *(float *)((char *)arg0 + 0x40)
             + (PSVECDotProduct((float *)&dir, (float *)&dir)
                / (1.0f + *(float *)((char *)arg0 + 0x3c) * *(float *)((char *)arg0 + 0x3c)))
               * (1.0f - *(float *)((char *)arg0 + 0x40));
        if (1.0f < tm) tm = 1.0f;
        tm = tm > 0.0f ? tm : 0.0f;
        r = (int)(255.0f * (*(float *)((char *)arg0 + 0x74) + *(float *)((char *)arg0 + 0x70) * k));
        r = r > 0 ? r : 0; r = r < 255 ? r : 255;
        cr = r;
        g = (int)(255.0f * (*(float *)((char *)arg0 + 0x6c) + *(float *)((char *)arg0 + 0x68) * k));
        g = g > 0 ? g : 0; g = g < 255 ? g : 255;
        cg = g;
        b = (int)(255.0f * (*(float *)((char *)arg0 + 0x64) + *(float *)((char *)arg0 + 0x60) * k));
        b = b > 0 ? b : 0; b = b < 255 ? b : 255;
        cb = b;
        alpha = 255.0f * (*(float *)((char *)arg0 + 0x5c) + *(float *)((char *)arg0 + 0x58) * k);
        a = (int)(*(float *)(p + 0x24) * (tm * alpha));
        a = a > 0 ? a : 0; a = a < 255 ? a : 255;
        col = (a << 24) | (cb << 16) | (cg << 8) | cr;
        nh = -h;
        q[0].x = pos.x + dsub.x * h; q[0].y = pos.y + dsub.y * h; q[0].z = pos.z + dsub.z * h;
        q[1].x = pos.x + dadd.x * h; q[1].y = pos.y + dadd.y * h; q[1].z = pos.z + dadd.z * h;
        q[2].x = pos.x + dsub.x * nh; q[2].y = pos.y + dsub.y * nh; q[2].z = pos.z + dsub.z * nh;
        q[3].x = pos.x + dadd.x * nh; q[3].y = pos.y + dadd.y * nh; q[3].z = pos.z + dadd.z * nh;
        q[0].color = q[1].color = q[2].color = q[3].color = col;
        {
            unsigned char fl = *(unsigned char *)(p + 0x1c);
            int ia = ((fl + 1) & 2) >> 1;
            int ib = (fl >> 1) & 1;
            q[0].u = q[1].v = (float)ia;
            q[0].v = q[3].u = (float)ib;
            q[1].u = q[2].v = (float)(1 - ib);
            q[2].u = q[3].v = (float)(1 - ia);
        }
        if (buf.count >= 8) {
            DrawList_SubmitTriangles(buf.v, buf.count * 4, buf.idx, buf.count * 6);
            buf.count = 0;
        }
        {
            BufVtx *dst = &buf.v[buf.count * 4 + 0];
            dst->h = *(BufVtxHead *)&q[0];
            dst->u = q[0].u;
            dst->v = q[0].v;
        }
        {
            BufVtx *dst = &buf.v[buf.count * 4 + 1];
            dst->h = *(BufVtxHead *)&q[1];
            dst->u = q[1].u;
            dst->v = q[1].v;
        }
        {
            BufVtx *dst = &buf.v[buf.count * 4 + 2];
            dst->h = *(BufVtxHead *)&q[2];
            dst->u = q[2].u;
            dst->v = q[2].v;
        }
        {
            BufVtx *dst = &buf.v[buf.count * 4 + 3];
            dst->h = *(BufVtxHead *)&q[3];
            dst->u = q[3].u;
            dst->v = q[3].v;
        }
        buf.count++;
    }
    if (buf.count > 0) {
        DrawList_SubmitTriangles(buf.v, buf.count * 4, buf.idx, buf.count * 6);
        buf.count = 0;
    }
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
void fn_802908CC(void *arg0, void *arg1, int arg2)
{
  typedef struct 
  {
    EfMtx3 m;
    EfVec p;
  } EfCam;
  typedef struct { unsigned int x, y, z, color; float u, v; } BufVtx;
  struct 
  {
    BufVtx v[32];
    short idx[48];
    int count;
  } buf;
  EfVtx q[4];
  EfCam cam;
  EfVec dsub;
  EfVec dadd;
  EfVec pos;
  float nh;
  float c1;
  EfVec dir;
  unsigned char n;
  int i;
  char *p;
  float one;
  float half;
  float c0;
  float c255;
  float t;
  float tm;
  float k;
  float alpha;
  float h;
  float u0;
  float u1;
  float v0;
  float v1;
  float cs;
  int r;
  int g;
int __repair_phase_g;
  int b;
  int a;
  int frames;
  int fr;
  
  
  int col;
  {
    float *bb = (float *) DrawList_getCurrentMatrix();
    dsub.x = bb[3] - bb[0];
    dsub.y = bb[4] - bb[1];
    dsub.z = bb[5] - bb[2];
    one = gParticleFrameTime;
    dadd.x = bb[3] + bb[0];
    dadd.y = bb[4] + bb[1];
    dadd.z = bb[5] + bb[2];
  }
  for (i = 0; i < 8; i++)
  {
    buf.idx[(i * 6) + 0] = i * 4;
    buf.idx[(i * 6) + 1] = (i * 4) + 1;
    buf.idx[(i * 6) + 2] = (i * 4) + 2;
    buf.idx[(i * 6) + 3] = i * 4;
    buf.idx[(i * 6) + 4] = (i * 4) + 2;
    buf.idx[(i * 6) + 5] = (i * 4) + 3;
  }

  buf.count = 0;
  half = lbl_8056444C;
  c1 = sEmitFullSpread;
  c0 = lbl_80564420;
  c255 = lbl_8056445C;
  p = (char *) arg1;
  n = 0;
  while (0 < arg2) {
      float *bb;
      unsigned int col32;
      float f0 = *((float *) (((char *) arg0) + 0x3c));
      frames = *((int *) (((char *) arg0) + 0x84));
      t = one - (*((float *) (p + 0x18)));
      k = t * (*((float *) (((char *) arg0) + 0xa0)));
      h = ((double) half) * (((*((float *) (((char *) arg0) + 0x54))) + ((*((float *) (((char *) arg0) + 0x50))) * t)) + ((half * (*((float *) (((char *) arg0) + 0x4c)))) * (t * t)));
      col32 = ((*((unsigned char *) (p + 0x1d))) + ((int) ((unsigned char) (k * (((float) frames) * (*((float *) (((char *) arg0) + 0x80)))))))); fr = col32 % frames;
      fn_80290160(arg0, &pos, p, t);
      bb = (float *) DrawList_getCurrentMatrix();
      cam = *((EfCam *) bb);
      dir.x = cam.p.x - pos.x;
      dir.y = cam.p.y - pos.y;
      dir.z = cam.p.z - pos.z;
      {
        float f1 = *((float *) (((char *) arg0) + 0x40));
        tm = f1 + ((PSVECDotProduct((float *) (&dir), (float *) (&dir)) / (c1 + (f0 * f0))) * (c1 - f1));
      }
      if ((c1 + 1) <= tm)
      {
        tm = c1;
      }
      if (!(tm > c0))
      {
        tm = c0;
        c0 = tm;
      }
      r = (int) (c255 * ((*((float *) (((char *) arg0) + 0x74))) + ((*((float *) (((char *) arg0) + 0x70))) * k)));
      r = (r > 0) ? (r) : (0);
      r = (r < 255) ? r : 255;
      g = (int) (c255 * ((*((float *) (((char *) arg0) + 0x6c))) + ((*((float *) (((char *) arg0) + 0x68))) * k)));
      g = (g > 0) ? (g) : (0);
      if (g > 255)
      {
        g = 255;
      }
      b = (int) (c255 * ((*((float *) (((char *) arg0) + 0x64))) + ((*((float *) (((char *) arg0) + 0x60))) * k)));
      b = (b > 0) ? (b) : (0);
      if (b > 255)
      {
        b = 255;
      }
      alpha = c255 * ((*((float *) (((char *) arg0) + 0x5c))) + ((*((float *) (((char *) arg0) + 0x58))) * k));
      a = (int) ((*((float *) (p + 0x24))) * (tm * alpha));
      a = (a > 0) ? (a) : (0);
      if (a > 255)
      {
        a = 255;
      }
      i = r & 0xff;
    col32 = ((((a & 0xff) << 24) | ((b & 0xff) << 16)) | ((g & 0xff) << 8)) | (i);
      __repair_phase_g = *((int *) (((char *) arg0) + 0xa8));
      i = fr / __repair_phase_g;
      col = fr % __repair_phase_g;
      cs = *((float *) (((char *) arg0) + 0xac));
      u0 = ((float) col) * cs;
      u1 = ((float) (col + 1)) * cs;
      v0 = ((float) i) * cs;
      v1 = ((float) (i + 1)) * cs;
      nh = -h;
      q[0].z = pos.z + (dsub.z * h); q[0].x = pos.x + (dsub.x * h); q[0].y = pos.y + (dsub.y * h);
      q[1].x = pos.x + (dadd.x * h); q[1].y = pos.y + (dadd.y * h); q[1].z = pos.z + (dadd.z * h);
      q[2].x = pos.x + (dsub.x * nh); q[2].y = pos.y + (dsub.y * nh); q[2].z = pos.z + (dsub.z * nh);
      q[3].x = pos.x + (dadd.x * nh); q[3].y = pos.y + (dadd.y * nh); q[3].z = pos.z + (dadd.z * nh);
      q[0].color = (q[1].color = (q[2].color = (q[3].color = col32)));
      q[0].v = v0; q[0].u = u0;
      q[1].v = v0; q[1].u = u1;
      q[2].u = u1; q[2].v = v1;
      q[3].v = v1; q[3].u = u0;
      if (buf.count >= 8)
      {
        DrawList_SubmitTriangles(buf.v, buf.count * 4, buf.idx, buf.count * 6);
        buf.count = 0;
      }
      *(BufVtx *) &buf.v[(buf.count * 4) + 0] = *(BufVtx *) &q[0];
      *(BufVtx *) &buf.v[(buf.count * 4) + 1] = *(BufVtx *) &q[1];
      *(BufVtx *) &buf.v[(buf.count * 4) + 2] = *(BufVtx *) &q[2];
      *(BufVtx *) &buf.v[(buf.count * 4) + 3] = *(BufVtx *) &q[3];
      buf.count++;
        n++, p += 0x28;
  }

  if (buf.count > 0)
  {
    DrawList_SubmitTriangles(buf.v, buf.count * 4, buf.idx, buf.count * 6);
    buf.count = 0;
  }
}
#pragma pop
extern float lbl_80564460, lbl_80564464, lbl_80564468, lbl_8056446C, lbl_80564470;
extern double lbl_80564478;
#pragma scheduling on
void fn_80290FC4(void *arg0, void *arg1, int arg2)
{
  typedef struct
  {
    EfMtx3 m;
    EfVec p;
  } EfCam;
  typedef struct
  {
    float x, y, z;
    unsigned int color;
  } BufVtxHead;
  typedef struct
  {
    BufVtxHead h;
    float u, v;
  } BufVtx;
  struct
  {
    BufVtx v[32];
    short idx[48];
    int count;
  } buf;
  EfVtx q[4];
  EfCam cam2;
  EfVec pos;
  EfVec axA;
  EfVec axB;
  EfVec dir;
  int n;
  int i;
  int j;
  char *p;
  float *cam;
  float k0;
  float one;
  float t;
  float tm;
  float k;
  float h;
  float nh;
  float ang;
  float inv;
  float m;
  float e10;
  float e9;
  int r;
  int g;
  int b;
  int a;
  float *bb;

  cam = (float *) DrawList_getCurrentMatrix();
  k0 = 0.5f * (*((float *) (((char *) arg0) + 0x48)));
  one = gParticleFrameTime;
  for (i = 0; i < 8; i++)
  {
    buf.idx[(i * 6) + 0] = i * 4;
    buf.idx[(i * 6) + 1] = (i * 4) + 1;
    buf.idx[(i * 6) + 2] = (i * 4) + 2;
    buf.idx[(i * 6) + 3] = i * 4;
    buf.idx[(i * 6) + 4] = (i * 4) + 2;
    buf.idx[(i * 6) + 5] = (i * 4) + 3;
  }

  buf.count = 0;
  p = (char *) arg1;
  for (n = 0; n < arg2; p += 0x28, n++)
  {
    t = one - (*((float *) (p + 0x18)));
    h = 0.5f * (((*((float *) (((char *) arg0) + 0x54))) + ((*((float *) (((char *) arg0) + 0x50))) * t)) + ((0.5f * (*((float *) (((char *) arg0) + 0x4c)))) * (t * t)));
    k = t * (*((float *) (((char *) arg0) + 0xa0)));
    h = (h > 0.001f) ? (h) : (0.001f);
    inv = 1.0f / (1.414f * h);
    ang = 6.2831855f + ((float) fmodThunk(((6.2831855f * ((float) (*((unsigned char *) (p + 0x1e))))) * 0.00390625f) + (((*((float *) (p + 0x20))) * t) * ((*((float *) (((char *) arg0) + 0x7c))) + ((*((float *) (((char *) arg0) + 0x78))) * k))), 6.2831855f));
    fn_80290160(arg0, (float *) (&pos), p, t);
    fn_8028F608((float *) (&axA), (float *) (&axB), (float (*)[3]) cam, ang);
    bb = (float *) DrawList_getCurrentMatrix();
    cam2 = *((EfCam *) bb);
    dir.x = cam2.p.x - pos.x;
    dir.y = cam2.p.y - pos.y;
    dir.z = cam2.p.z - pos.z;
    tm = *((float *) (((char *) arg0) + 0x40)) + ((PSVECDotProduct((float *) (&dir), (float *) (&dir)) / (1.0f + (*((float *) (((char *) arg0) + 0x3c)) * *((float *) (((char *) arg0) + 0x3c))))) * (1.0f - *((float *) (((char *) arg0) + 0x40))));
    if (1.0f < tm)
    {
      tm = 1.0f;
    }
    tm = (tm > 0.0f) ? (tm) : (0.0f);
    nh = -h;
    e10 = 2.0f * h;
    e9 = -2.0f * h;
    q[0].x = (pos.x + (axA.x * nh)) + (axB.x * h);
    q[0].y = (pos.y + (axA.y * nh)) + (axB.y * h);
    q[0].z = (pos.z + (axA.z * nh)) + (axB.z * h);
    q[1].x = q[0].x + (axA.x * e10);
    q[1].y = q[0].y + (axA.y * e10);
    q[1].z = q[0].z + (axA.z * e10);
    q[2].x = q[1].x + (axB.x * e9);
    q[2].y = q[1].y + (axB.y * e9);
    q[2].z = q[1].z + (axB.z * e9);
    q[3].x = q[0].x + (axB.x * e9);
    q[3].y = q[0].y + (axB.y * e9);
    q[3].z = q[0].z + (axB.z * e9);
    q[0].u = q[3].u = 0.0f;
    q[1].u = q[2].u = 1.0f;
    q[0].v = q[1].v = 0.0f;
    q[2].v = q[3].v = 1.0f;
    for (j = 0; j < 4; j++)
    {
      unsigned char ca, cb, cg, cr;
      m = 255.0f * (1.0f - (k0 * (1.0f - (inv * (q[j].y - pos.y)))));
      a = (int) ((*((float *) (p + 0x24))) * (tm * (255.0f * ((*((float *) (((char *) arg0) + 0x5c))) + ((*((float *) (((char *) arg0) + 0x58))) * k)))));
      a = (a > 0) ? (a) : (0);
      a = (a < 255) ? (a) : (255);
      ca = a;
      b = (int) (m * ((*((float *) (((char *) arg0) + 0x64))) + ((*((float *) (((char *) arg0) + 0x60))) * k)));
      b = (b > 0) ? (b) : (0);
      b = (b < 255) ? (b) : (255);
      cb = b;
      g = (int) (m * ((*((float *) (((char *) arg0) + 0x6c))) + ((*((float *) (((char *) arg0) + 0x68))) * k)));
      g = (g > 0) ? (g) : (0);
      g = (g < 255) ? (g) : (255);
      cg = g;
      r = (int) (m * ((*((float *) (((char *) arg0) + 0x74))) + ((*((float *) (((char *) arg0) + 0x70))) * k)));
      r = (r > 0) ? (r) : (0);
      r = (r < 255) ? (r) : (255);
      cr = r;
      q[j].color = (ca << 24) | (cb << 16) | (cg << 8) | cr;
    }

    if (buf.count >= 8)
    {
      DrawList_SubmitTriangles(buf.v, buf.count * 4, buf.idx, buf.count * 6);
      buf.count = 0;
    }
    {
      BufVtx *dst = &buf.v[(buf.count * 4) + 0];
      dst->h = *((BufVtxHead *) (&q[0]));
      dst->u = q[0].u;
      dst->v = q[0].v;
    }
    {
      BufVtx *dst = &buf.v[(buf.count * 4) + 1];
      dst->h = *((BufVtxHead *) (&q[1]));
      dst->u = q[1].u;
      dst->v = q[1].v;
    }
    {
      BufVtx *dst = &buf.v[(buf.count * 4) + 2];
      dst->h = *((BufVtxHead *) (&q[2]));
      dst->u = q[2].u;
      dst->v = q[2].v;
    }
    {
      BufVtx *dst = &buf.v[(buf.count * 4) + 3];
      dst->h = *((BufVtxHead *) (&q[3]));
      dst->u = q[3].u;
      dst->v = q[3].v;
    }
    buf.count++;
  }

  if (buf.count > 0)
  {
    DrawList_SubmitTriangles(buf.v, buf.count * 4, buf.idx, buf.count * 6);
    buf.count = 0;
  }
}
extern int fn_80128668(void *);
/* CodeWarrior deleting-destructor helper: free the object through the ring
 * allocator when deleteFlag is set, then return it. */
int freeObjectWhenDeleting10(int object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668((void *)object);
    }
    return object;
}

/* Constant predicate (returns 0 / false); a no-op virtual getter reached through a dispatch table. */
/* Constant-false no-op virtual getter in the nw4r::ef dispatch table; always returns 0. */ int returnZeroVirtualGetter(void) { return 0; }

/* nw4r::ef::Effect base destructor: it has nothing to release in this build, so the derived
   deleting destructor calls it and then frees the object itself. */
void effectBaseDestructor(void) {}

/* No-op virtual method in the nw4r::ef dispatch table (compiles to a bare
   return); noopEfDerivedOverride is the thin derived override that forwards to it. */
/* Empty virtual method in the nw4r::ef dispatch table; the derived override just forwards here. */ void noopEfVirtualMethod(void) {}

/* No-op nw4r::ef virtual method; forwarded to by the thin wrapper noopEfDerivedOverride2. */
/* No-op nw4r::ef virtual method slot; the thin override noopEfDerivedOverride2 tail-calls it. */ void noopEfVirtualMethod2(void) {}

/* Return the 32-bit field at offset 0x4 of the given object (a virtual getter). */
/* Return the int field at offset 0x4 of the nw4r::ef effect object (virtual getter in the ef dispatch table). */ int getEffectField4(void *effect) { return ((int *)effect)[1]; }

/* Return the effect object's 32-bit field at offset 0x118 (paired with the +0x11C flag accessor getEffectStateFlag). */ int getEffectField0x118(void *effect) {
    /* Return the object's 32-bit field at offset 0x118 (paired with the +0x11C flag accessors). */
    return *(int *)((char *)effect + 0x118);
}

#pragma dont_inline on
/* Thin derived nw4r::ef virtual override: tail-calls the no-op base method
   noopEfVirtualMethod. */
/* Derived override that tail-calls the empty base method noopEfVirtualMethod. */ void noopEfDerivedOverride(void) { noopEfVirtualMethod(); }
/* Derived virtual override that simply forwards to the no-op base method
   noopEfVirtualMethod2 (a tail call in the generated code). */
/* Derived override that tail-calls the empty base method noopEfVirtualMethod2. */ void noopEfDerivedOverride2(void) { noopEfVirtualMethod2(); }

/* Set the object's boolean flag at offset 0x11C to true (paired with the clear clearEffectStateFlag and getter getEffectStateFlag). */
/* Set the effect object's state flag at +0x11C; clearEffectStateFlag clears it, getEffectStateFlag reads it. */ void setEffectStateFlag(void *object) {
    *((unsigned char *)object + 0x11C) = 1;
}

/* Clear the effect object's boolean state flag at +0x11C (paired with setEffectStateFlag and getEffectStateFlag). */
void clearEffectStateFlag(void *object) {
    *((unsigned char *)object + 0x11C) = 0;
}

/* Read the object's boolean flag at offset 0x11C (set by setEffectStateFlag, cleared by
 * clearEffectStateFlag; the value next to it at +0x118 is read by getEffectField0x118). */
/* Read the object's boolean state flag at offset 0x11C (set by setEffectStateFlag, cleared by clearEffectStateFlag). */ unsigned char getEffectStateFlag(void *object) {
    return *((unsigned char *)object + 0x11C);
}

#pragma dont_inline reset
extern int lbl_8055F748;
extern float gParticleFrameTime;
extern unsigned char gAllowParticleAdds;
extern int gPrimaryEmitterList;
extern void advanceEmitterPlayback(int, float);
extern void noopEmitterCacheResetHook(void);
extern void regroupEmittersByTexture();
extern int gCurrentEmitter;
extern unsigned char gEmitterCommitPending;
