// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

struct Fn8029Pair { float x, y; } __attribute__((aligned(8)));
struct Fn8029Vec { float x, y, z; };
extern float lbl_805646B8;
extern float oneConstantFloat;
extern float colorComponentScale;
extern int strlen(const char *);
__declspec(section ".sdata") extern char lbl_8055CAF0[];
__declspec(section ".sdata") extern char lbl_8055CAF4[];
__declspec(section ".sdata") extern char lbl_8055CAFC[];
__declspec(section ".sdata") extern char lbl_8055CB04[];
__declspec(section ".sdata") extern char lbl_8055CB0C[];
__declspec(section ".sdata") extern char lbl_8055CB14[];
__declspec(section ".sdata") extern char lbl_8055CB18[];
__declspec(section ".sdata") extern char lbl_8055CB1C[];
__declspec(section ".sdata") extern char lbl_8055CB28[];
__declspec(section ".sdata") extern char lbl_8055CB30[];
__declspec(section ".sdata") extern char lbl_8055CB38[];
__declspec(section ".sdata") extern char lbl_8055CB40[];
__declspec(section ".sdata") extern char lbl_8055CB48[];
struct Vec3_8029FB00 { float x, y, z; };
extern void invalidateIndex(void *);
extern char lbl_80349890[];
__declspec(section ".sdata") extern char lbl_8055CB50[];
__declspec(section ".sdata") extern char lbl_8055CB58[];
__declspec(section ".sdata") extern char lbl_8055CB5C[];
extern int strcmp(const char *, const char *);
extern int findTrackEffectIdByName(const char *);
/* Script property names read by registerTrackEffect/registerNamedObject; the lbl_ symbols
   are the real .sdata/.data strings, the defines give them readable local names. */
#define kPropIdName           lbl_8055CAF0    /* "id" */
#define kPropSpewKName        lbl_8055CAF4    /* "spew_k" */
#define kPropSpewMName        lbl_8055CAFC    /* "spew_m" */
#define kPropPtKName          lbl_8055CB04    /* "pt_k" */
#define kPropPtMName          lbl_8055CB0C    /* "pt_m" */
#define kPropVKName           lbl_8055CB14    /* "v_k" */
#define kPropVMName           lbl_8055CB18    /* "v_m" */
#define kPropOffsetName       lbl_8055CB1C    /* "offset" */
#define kPropVScaleName       lbl_8055CB28    /* "v_scale" */
#define kPropRadiusName       lbl_8055CB30    /* "radius" */
#define kPropRepeatName       lbl_8055CB38    /* "repeat" */
#define kPropDposName         lbl_8055CB40    /* "dpos" */
#define kPropChunkName        lbl_8055CB48    /* "chunk" */
#define kPropScriptName       lbl_8055CB50    /* "name" */
#define kPropPtName           lbl_8055CB58    /* "pt" */
#define kPropVName            lbl_8055CB5C    /* "v" */
#define kAlwaysOnPropName     lbl_80349890    /* "always_on" */
#define kUnknownEffectWarning lbl_803498AC    /* "Hey DUDE!  I can't find an effect..." */
#define kZeroFloat            lbl_805646B4    /* 0.0f */
#define kTinyPositiveFloat    lbl_805646B8    /* 0.001f */
/* Params an effect event carries: emitter position (values[0..2]) and
 * direction (values[3..5]), the kind of object to spawn at spawnKind (+0x18)
 * and the id of the track effect record to emit at effectId (+0x1C)
 * (handleEffectEvent looks that id up in gTrackEffectTable). */
typedef struct EffectEventParams {
    float values[6];
    short spawnKind;
    int effectId;
} EffectEventParams;
extern void dispatchEffectRecord(void *);
extern void addEffectGlowToScreenFlash(void *, EffectEventParams *);
extern void emitEffectParticles(void *, EffectEventParams *);
extern void spawnEffectObject(void *, EffectEventParams *);
extern void Abend_Log(const char *, ...);
extern char lbl_803498AC[];
extern void *getQuietValueFile(void *);
extern void releaseValueFile(void *);
extern void registerNamedObject(void *);
extern char kPartEmitValName[];
__declspec(section ".sdata") extern char kEmitterChildName[];
extern unsigned char gTrackEffectTable[];
extern int gTrackEffectCount;
extern unsigned char gEffectNameTable[];
extern int binarySearchTable(int *, void *, int, int, void *);
extern int stricmp(const char *, const char *);
  extern int compareEffectRecordId(int *, int *);
  extern void destroyCachedEmitter(void);
  extern void releaseCachedChunk(void);
  extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));

                                                                                           
extern int loadParticleEmitter(void);
extern int getChunkSys(void);
extern int findEmitterIdByName(unsigned char *);
extern char kSysName[];
extern char kRotating[];
extern int gEmitterRecordAllocator[];
extern float lbl_805646B4;
extern int kUpwards;
extern int gScreenRectTab;
extern int freeNewArrayBlock(void);
extern int EventUnInstallHandler(void *);
extern void resetEmitterRecordCount(void);
extern void destroyTrackEffectObjects(void);
extern int triggerEmittersById(int *, int);
extern int handleEffectEvent(EffectEventParams *);
extern void updateTrackEffects(void);
extern int GetRacerCount(void);
extern void registerTrackEffectObjects(void);
extern void sortTrackEffectRecords(void);
extern void registerPartEmitters(void);
extern int getSceneEntryCount(void);
extern int operatorNewArray(int, void *);
extern int Event_RegisterHandler(void *, int);
extern char kFsRectTabName[];
extern unsigned char gEmitterNameTable[];
extern int gEmitterNameCount;
extern void *memset(void *, int, unsigned int);
extern void drawModPoolWaveModels(void);
extern void DrawList_beginOrthoDefault(void);
extern void DrawList_endOrtho(void);
extern void getPlayerViewportRect(int *, int *, int *, int *, int);
extern void drawSolidScreenQuad(int, int, int, int, int);
extern float lbl_805646B0;
extern int lbl_8055F824;
extern unsigned char gAllowParticleAdds;
extern char lbl_8034981C[];
extern int isPhysicsReady(void);
#pragma push
#pragma scheduling invalid_target
void initEffectSystem(void) {
    /* Initialize the particle / track-effect system: clear the record counts and name tables,
     * build, sort and register the track-effect records, register the part emitters, install
     * the two effect event handlers (types 10 and 11), and allocate the per-view screen-rect
     * table ("fsrecttab"). Counterpart of the shutdown shutdownEffectSystem. */
    gTrackEffectCount = 0;
    gEmitterNameCount = 0;
    memset(gEmitterNameTable, 0, 0x2400);
    memset(gEffectNameTable, 0, 0x900);
    registerTrackEffectObjects();
    sortTrackEffectRecords();
    registerPartEmitters();
    Event_RegisterHandler(&handleEffectEvent, 10);
    Event_RegisterHandler(&triggerEmittersById, 11);
    gScreenRectTab = operatorNewArray(getSceneEntryCount() * 4, &kFsRectTabName);
}
#pragma pop
void shutdownEffectSystem(void) {
    /* Shuts the particle / track-effect system down (counterpart of the init initEffectSystem):
     * releases the per-view screen-rect table, unregisters the two effect event handlers
     * from the world/event registry, empties the emitter-record table and destroys the
     * objects every active track-effect record owns. */
#define screenRectTab gScreenRectTab /* heap block "fsrecttab": one u32 per view */
#define freeHeapBlock freeNewArrayBlock
#define unregisterEventHandler EventUnInstallHandler
#define triggerEmitters triggerEmittersById    /* event type 11: fire emitters by id */
#define emitEffectBurst handleEffectEvent    /* event type 10: emit an effect record */
#define resetEmitterTable resetEmitterRecordCount

    if (screenRectTab) {
        ((int (*)(int))freeHeapBlock)(screenRectTab);
    }
    screenRectTab = 0;
    unregisterEventHandler((void *)triggerEmitters);
    unregisterEventHandler((void *)emitEffectBurst);
    resetEmitterTable();
    destroyTrackEffectObjects();
#undef screenRectTab
#undef freeHeapBlock
#undef unregisterEventHandler
#undef triggerEmitters
#undef emitEffectBurst
#undef resetEmitterTable
}

#pragma push
#pragma scheduling invalid_target
/* Update track effects, then clear the per-view screen-rect table (one u32 per racer). */ void updateTrackEffectsAndClearScreenRects(void) {
    /* Update track effects and clear all per-entry track-effect states. */
    int zero;
    int offset;
    int i;

    updateTrackEffects();
    i = 0;
    offset = 0;
    zero = 0;
    while (i < GetRacerCount()) {
        i++;
        *(int *)((char *)gScreenRectTab + offset) = zero;
        offset += 4;
    }
}
#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Effect entry layout (0x34 bytes) and globals used by updateEffectRecords. */
#define EFFECT_POS_X 0x4
#define EFFECT_POS_Y 0x8
#define EFFECT_POS_Z 0xc
#define EFFECT_VEL_X 0x10
#define EFFECT_VEL_Y 0x14
#define EFFECT_VEL_Z 0x18
#define EFFECT_BASE_X 0x1c
#define EFFECT_BASE_Y 0x20
#define EFFECT_BASE_Z 0x24
#define EFFECT_SPAWN_FLAG 0x2e
#define EFFECT_OBJECT 0x30
#define EFFECT_STRIDE 0x34
#define gAllowParticleAdd gAllowParticleAdds
#define gWarnCounter lbl_8055F824
#define gWarnParticleAddFalse lbl_8034981C
#define gTimeStep lbl_805646B0
#define gEffectAllocator gEmitterRecordAllocator

#pragma use_lmw_stmw off
/* Per-frame update of each 0x34-byte effect record: derive its velocity from the attached object's movement plus a base velocity and snap the record's position onto that object, then dispatch a spawn (dispatchEffectRecord) for flagged records while physics is off. Warns at most once every five frames when particle adds are disabled. */ void updateEffectRecords(void) {
    /* Refreshes each effect's velocity from its attached object and advances its position,
       then dispatches spawn requests for flagged effects when particle adds are enabled. */
    unsigned char *effect;
    float dt;
    void *table;
    int byteOffset;
    int entryIndex;

    if (gAllowParticleAdd != 1) {
        if (gWarnCounter == 0) {
            Abend_Log(gWarnParticleAddFalse);
        }
        gWarnCounter = (gWarnCounter + 1) % 5;
    }
    dt = gTimeStep;
    table = gEffectAllocator;
    entryIndex = 0;
    byteOffset = 0;
    for (; entryIndex < *(int *)((char *)table + 4); byteOffset += EFFECT_STRIDE, entryIndex++) {
        unsigned char *object;
        effect = *(unsigned char **)gEffectAllocator + byteOffset;
        object = *(unsigned char **)(effect + EFFECT_OBJECT);
        if (object != 0) {
            float deltaX = *(float *)(object + 0x60) - *(float *)(effect + EFFECT_POS_X);
            float deltaY;
            float deltaZ;
            *(float *)(effect + EFFECT_VEL_X) = deltaX;
            deltaY = *(float *)(object + 0x64) - *(float *)(effect + EFFECT_POS_Y);
            *(float *)(effect + EFFECT_VEL_Y) = deltaY;
            deltaZ = *(float *)(object + 0x68) - *(float *)(effect + EFFECT_POS_Z);
            *(float *)(effect + EFFECT_VEL_X) = deltaX * dt;
            *(float *)(effect + EFFECT_VEL_X) += *(float *)(effect + EFFECT_BASE_X);
            *(float *)(effect + EFFECT_VEL_Y) = deltaY * dt;
            *(float *)(effect + EFFECT_VEL_Y) += *(float *)(effect + EFFECT_BASE_Y);
            *(float *)(effect + EFFECT_VEL_Z) = deltaZ * dt;
            *(float *)(effect + EFFECT_VEL_Z) += *(float *)(effect + EFFECT_BASE_Z);
            *(float *)(effect + EFFECT_POS_X) = *(float *)(object + 0x60);
            *(float *)(effect + EFFECT_POS_Y) = *(float *)(object + 0x64);
            *(float *)(effect + EFFECT_POS_Z) = *(float *)(object + 0x68);
        } else {
            *(float *)(effect + EFFECT_VEL_X) = *(float *)(effect + EFFECT_BASE_X);
            *(float *)(effect + EFFECT_VEL_Y) = *(float *)(effect + EFFECT_BASE_Y);
            *(float *)(effect + EFFECT_VEL_Z) = *(float *)(effect + EFFECT_BASE_Z);
        }
        if (effect[EFFECT_SPAWN_FLAG] != 0 && isPhysicsReady() == 0) {
            dispatchEffectRecord(effect);
        }
    }
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Per-frame: refresh HUD/effect state, then for each active view (when count is 1) draw a
   screen quad if the entry at gScreenRectTab has a nonzero high byte; clears each entry. */
void drawScreenFlashQuads(void) {
    /* Per-frame screen-flash pass: draws the mod-pool wave models, then (only while exactly one
       racer is active) for every view whose fsrecttab entry has a nonzero alpha byte, reads that
       view's viewport rect and draws a solid screen quad in the stored packed color; afterwards
       every fsrecttab entry is cleared. */
#define screenRectTab gScreenRectTab /* heap block "fsrecttab": one packed-color u32 per view */
    int byteOffset, entryIndex, clearValue;
    int left, top, right, bottom;
    drawModPoolWaveModels();
    entryIndex = 0;
    byteOffset = 0;
    clearValue = 0;
    goto check;
loop:
    if (GetRacerCount() == 1) {
        DrawList_beginOrthoDefault();
        if (((unsigned int)*(int *)((char *)screenRectTab + byteOffset) >> 24) != 0) {
            getPlayerViewportRect(&left, &top, &right, &bottom, entryIndex);
            drawSolidScreenQuad(left, top, right, bottom, *(int *)((char *)screenRectTab + byteOffset));
        }
        DrawList_endOrtho();
    }
    entryIndex++;
    *(int *)((char *)screenRectTab + byteOffset) = clearValue;
    byteOffset += 4;
check:
    if (entryIndex < GetRacerCount()) goto loop;
#undef screenRectTab
}
#pragma scheduling on
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Look up a 0x24-byte name table entry by case-insensitive string and return its id at +0x20, or -1 if not found. */
/* Find a name-table entry (gEmitterNameTable, 0x24-byte records) by case-insensitive name; return its id at +0x20 or -1. */ int findEmitterIdByName(unsigned char *name) {
    unsigned char *entry = gEmitterNameTable;
    int index = 0;
    while (index < gEmitterRecordAllocator[1]) {
        if (stricmp((const char *)entry, (const char *)name) == 0)
            return *(int *)(gEmitterNameTable + index * 0x24 + 0x20);
        entry += 0x24;
        index++;
    }
    return -1;
}
#pragma scheduling on
#pragma pop

#pragma scheduling invalid_target
#pragma dont_inline on
/* Attach an object to every emitter sharing this name: strip an optional leading '$', look up the emitter's id, then store the object in the +0x30 attached-object field of each matching 0x34-byte emitter record. */ void attachObjectToNamedEmitters(const char *name, int object) {
    unsigned char nameBuf[0x20];
    unsigned char c;
    int remaining;
    unsigned char *dst;
    int id;
    unsigned char *record;
    int offset;
    int *table;
    int i;
    if (*name == '$')
        name++;
    dst = nameBuf;
    remaining = 0x20;
    goto copy;
decrement:
    remaining--;
    if (remaining > 0)
        goto copy;
    dst[-1] = 0;
    goto lookup;
copy:
    c = *name++;
    *dst++ = c;
    if ((signed char)c != 0)
        goto decrement;
lookup:
    id = findEmitterIdByName(nameBuf);
    table = gEmitterRecordAllocator;
    i = 0;
    offset = 0;
    for (; i < ((volatile int *)table)[1]; i++) {
        record = (unsigned char *)*(volatile int *)&gEmitterRecordAllocator[0] + offset;
        if (*(int *)record == id)
            *(int *)(record + 0x30) = object;
        offset += 0x34;
    }
}
#pragma dont_inline reset
#pragma scheduling on
/* Set the byte at `flag` to 1 when `value` is nonzero (0 otherwise) and
 * return the stored value — a validity gate used by config initializers. */
/* Store 1 in *flag when value is nonzero, else 0, and return the stored byte. */ unsigned char setPresenceFlag(unsigned char *flag, int value) {
    if (value != 0) {
        *flag = 1;
    } else {
        *flag = 0;
    }
    return *flag;
}

#pragma push
#pragma cplusplus on
#pragma scheduling invalid_target
#pragma optimization_level 2
extern "C" void initTrackEffectEmitter(void *out, unsigned char *config) {
    /* Initialize a track effect's emitter sub-record from a config sub-object: set the
       present flag at +0, select "sys_name", cache the loaded particle-emitter id at +4,
       and read the "rotating" flag at +8. A null config clears the present flag and id. */
    class Obj {
    public:
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void set(const char *) = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual unsigned char getBool(const char *, int) = 0;
    };
    Obj *configObj = (Obj *)config;

    if (((int (*)(unsigned char *, int))setPresenceFlag)((unsigned char *)out, (int)config) != 0) {
        configObj->set((const char *)&kSysName);
        *(int *)((char *)out + 4) = loadParticleEmitter();
        *(unsigned char *)((char *)out + 8) = configObj->getBool((const char *)&kRotating, 0);
    } else {
        *(int *)((char *)out + 4) = 0;
    }
}
#pragma scheduling on
#pragma cplusplus off
#pragma pop


#pragma push
#pragma cplusplus on
#pragma scheduling invalid_target
#pragma optimization_level 2
/* Initialize the track effect's "chunk" sub-record from a config sub-object: set the present flag at +0, select "sys_name", cache the loaded chunk system id at +4 and read the "upwards" float at +8 (default 0.0); a null config clears the id. */ extern "C" void initTrackEffectChunk(void *chunk, unsigned char *configData) {
    /* Initialize output from config object: select "sys_name", cache the loaded
       resource id at +4, and read the "upwards" float at +8 (default 0.0) if valid. */
    class Obj {
    public:
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void set(const char *) = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual float getFloat(float, const char *) = 0;
    };
    Obj *configObj = (Obj *)configData;
    if (((int (*)(unsigned char *, int))setPresenceFlag)((unsigned char *)chunk, (int)configData) != 0) {
        configObj->set((const char *)&kSysName);
        *(int *)((char *)chunk + 4) = getChunkSys();
        *(float *)((char *)chunk + 8) = configObj->getFloat(0.0f, (const char *)&kUpwards);
    } else {
        *(int *)((char *)chunk + 4) = 0;
    }
}

#pragma push
#pragma cplusplus on
#pragma dont_inline on
#pragma scheduling invalid_target
extern "C" void registerTrackEffect(void *scriptObject) {
    class Obj {
    public:
        virtual const char *name();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual int getId(const char *);
        virtual int getProp(const char *, int);
        virtual void v7();
        virtual float getFloat(float, const char *);
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual Fn8029Vec getVec(const char *, const Fn8029Vec &);
        virtual void v13();
        virtual Fn8029Pair getPair(const char *, const Fn8029Pair &);
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual int getSub(const char *);
    };
    char *table;
    unsigned char *record;
    Obj *obj;
    unsigned char c;
    int n;
    unsigned char *dst;
    char *src;
    const char *str;
    Fn8029Vec defaultVec;
    Fn8029Vec v2copy;
    Fn8029Vec v1;
    Fn8029Vec vecArg1;
    Fn8029Vec v2;
    Fn8029Vec vecArg2;
    Fn8029Vec defaultVec2;
    Fn8029Vec v3;
    Fn8029Vec vecArg3;
    union PairStorage {
        Fn8029Pair pair;
        double bits;
    };
    PairStorage pairDefault;
    Fn8029Pair out1;
    PairStorage pairArg1;
    Fn8029Pair out2;
    PairStorage pairArg2;
    Fn8029Pair out3;
    PairStorage pairArg3;
    Fn8029Pair out4;
    PairStorage pairArg4;
    Fn8029Pair out5;
    PairStorage pairArg5;
    int packed;
    int rPart;
    int gPart;
    int bPart;
    int hi;
    int lo;

    table = kFsRectTabName;
    record = gTrackEffectTable + gTrackEffectCount * 0x78;
    obj = (Obj *)scriptObject;
    defaultVec.x = 0.0f;
    defaultVec.y = 0.0f;
    defaultVec.z = 0.0f;
    pairDefault.pair.x = 0.0f;
    pairDefault.pair.y = 0.0f;
    *(int *)record = obj->getId(kPropIdName);
    str = obj->name();
    src = (char *)str + strlen(&table[0x44]);
    if (*src == '_')
        src++;
    dst = gEffectNameTable + gTrackEffectCount * 0x24;
    *(int *)(dst + 0x20) = *(int *)record;
    n = 0x20;
    goto copy_start;
dec:
    n--;
    if (n > 0) goto copy;
    dst[-1] = 0;
    goto done;
copy_start:
copy:
    c = *(unsigned char *)src++;
    *dst++ = c;
    if ((signed char)c != 0) goto dec;
done:
    *(float *)(record + 4) = obj->getFloat(kZeroFloat, &table[0x50]);
    *(float *)(record + 8) = obj->getFloat(kZeroFloat, kPropSpewKName);
    *(float *)(record + 0xC) = obj->getFloat(kZeroFloat, kPropSpewMName);
    pairArg1.bits = pairDefault.bits;
    out1 = obj->getPair(kPropPtKName, pairArg1.pair);
    *(float *)(record + 0x10) = out1.x;
    *(float *)(record + 0x14) = out1.y;
    pairArg2.bits = pairDefault.bits;
    out2 = obj->getPair(kPropPtMName, pairArg2.pair);
    *(float *)(record + 0x18) = out2.x;
    *(float *)(record + 0x1C) = out2.y;
    pairArg3.bits = pairDefault.bits;
    out3 = obj->getPair(kPropVKName, pairArg3.pair);
    *(float *)(record + 0x20) = out3.x;
    *(float *)(record + 0x24) = out3.y;
    pairArg4.bits = pairDefault.bits;
    out4 = obj->getPair(kPropVMName, pairArg4.pair);
    *(float *)(record + 0x28) = out4.x;
    *(float *)(record + 0x2C) = out4.y;
    vecArg1 = defaultVec;
    v1 = obj->getVec(kPropOffsetName, vecArg1);
    *(float *)(record + 0x30) = v1.x;
    *(float *)(record + 0x34) = v1.y;
    *(float *)(record + 0x38) = v1.z;
    pairArg5.bits = pairDefault.bits;
    out5 = obj->getPair(kPropVScaleName, pairArg5.pair);
    *(float *)(record + 0x3C) = out5.x;
    *(float *)(record + 0x40) = out5.y;
    *(float *)(record + 0x44) = obj->getFloat(kTinyPositiveFloat, kPropRadiusName);
    *(float *)(record + 0x48) = obj->getFloat(kZeroFloat, &table[0x5C]);
    defaultVec2.x = oneConstantFloat;
    defaultVec2.y = oneConstantFloat;
    defaultVec2.z = oneConstantFloat;
    vecArg2 = defaultVec2;
    v2 = obj->getVec(&table[0x68], vecArg2);
    v2copy = v2;
    {
        float r = v2copy.x;
        float g = v2copy.y;
        float b = v2copy.z;
        float s = colorComponentScale;
        r = s * r;
        g = s * g;
        b = s * b;
        bPart = (int)b;
        gPart = (int)g;
        rPart = (int)r;
    }
    hi = 0xFF000000 | ((rPart & 0xFF) << 16);
    lo = (bPart & 0xFF) | ((gPart & 0xFF) << 8);
    packed = lo | hi;
    *(int *)(record + 0x4C) = packed;
    *(int *)(record + 0x50) = obj->getProp(kPropRepeatName, 1);
    vecArg3 = defaultVec;
    v3 = obj->getVec(kPropDposName, vecArg3);
    *(float *)(record + 0x54) = v3.x;
    *(float *)(record + 0x58) = v3.y;
    *(float *)(record + 0x5C) = v3.z;
    initTrackEffectEmitter(record + 0x60, (unsigned char *)obj->getSub(&table[0x74]));
    initTrackEffectChunk(record + 0x6C, (unsigned char *)obj->getSub(kPropChunkName));
    gTrackEffectCount++;
}
#pragma dont_inline reset
#pragma cplusplus off
#pragma pop

#pragma cplusplus on
/* Look up an object's name in the 0x24-byte name table (adding it if new), then allocate and fill a 0x34-byte instance entry with its id, a bool flag, type id, position and direction vectors, and initialize the trailing subfield. */ extern "C" void registerNamedObject(void *scriptObject) {
    class Obj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual const char *name(const char *);
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual unsigned char getBool(const char *, int);
        virtual Vec3_8029FB00 getVec(const char *);
    };
    /* Looks up an object by name in a table (or registers it if new), allocates/fills a 0x34-byte entry
       with its id, a bool flag, type id, position and direction vectors, and initializes a subfield. */
    Vec3_8029FB00 pos;
    Vec3_8029FB00 dir;
    unsigned char *entry;
    char *tableCursor;
    char *idCursor;
    int foundId;
    int i;
    int *allocator;
    Obj *obj = (Obj *)scriptObject;

    foundId = gEmitterNameCount;
    tableCursor = (char *)gEmitterNameTable;
    allocator = gEmitterRecordAllocator;
    entry = *(unsigned char **)allocator + allocator[1]++ * 0x34;
    idCursor = tableCursor;
    for (i = 0; i < gEmitterNameCount; i++) {
        if (strcmp(tableCursor, obj->name(kPropScriptName)) == 0)
            foundId = *(int *)(idCursor + 0x20);
        tableCursor += 0x24;
        idCursor += 0x24;
    }

    *(int *)entry = foundId;
    *(unsigned char *)(entry + 0x2e) = obj->getBool(kAlwaysOnPropName, 0);
    *(int *)(entry + 0x28) = findTrackEffectIdByName(obj->name(kSysName));

    pos = obj->getVec(kPropPtName);
    *(float *)(entry + 4) = pos.x;
    *(float *)(entry + 8) = pos.y;
    *(float *)(entry + 0xc) = pos.z;

    dir = obj->getVec(kPropVName);
    {
        float z, y, x;
        x = dir.x;
        *(float *)(entry + 0x1c) = x;
        y = dir.y;
        *(float *)(entry + 0x20) = y;
        z = dir.z;
        *(float *)(entry + 0x24) = z;
        *(int *)(entry + 0x30) = 0;
        *(float *)(entry + 0x10) = x;
        *(float *)(entry + 0x14) = y;
        *(float *)(entry + 0x18) = z;
    }

    invalidateIndex(entry + 0x2c);

    if (foundId == gEmitterNameCount) {
        const char *src;
        int n;
        char *dst;
        unsigned char c;
        *(int *)(gEmitterNameTable + gEmitterNameCount * 0x24 + 0x20) = foundId;
        src = obj->name(kPropScriptName);
        dst = (char *)gEmitterNameTable + gEmitterNameCount * 0x24;
        n = 0x20;
        goto copy;
    dec:
        n--;
        if (n > 0) goto copy;
        dst[-1] = 0;
        goto done;
    copy:
        c = *src++;
        *dst++ = c;
        if ((signed char)c != 0) goto dec;
    done:
        gEmitterNameCount++;
    }
}
#pragma cplusplus off

#pragma scheduling on
#pragma cplusplus off
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
#pragma scheduling invalid_target
#pragma cplusplus on
// Loads the "partemit.val" resource group (kPartEmitValName) and registers every child named
// "emitter" (kEmitterChildName) into the emitter table via registerNamedObject. The emitter-record bump
// allocator (gEmitterRecordAllocator: base pointer at [0], count at [1]) is reset first; the group
// handle is released again at the end.
/* Load the "partemit.val" group and register each "emitter" child into the emitter record table (bump allocator reset first, group released after). */ extern "C" void registerPartEmitters(void) {
    /* Dummy interface for a "partemit.val" resource group: name() returns a child's
       resource name, child(i) returns the i-th child (NULL past the end). */
    class PartemitGroup {
    public:
        virtual const char *name();
        virtual PartemitGroup *child(int);
    };
    PartemitGroup *group;
    int childIndex;
    PartemitGroup *child;
    gEmitterRecordAllocator[1] = 0;
    group = (PartemitGroup *)getQuietValueFile(kPartEmitValName);
    if (group != 0) {
        childIndex = 0;
        child = group->child(childIndex++);
        while (child != 0) {
            if (stricmp(child->name(), kEmitterChildName) == 0)
                registerNamedObject(child);
            child = group->child(childIndex++);
        }
        releaseValueFile(group);
    }
}
#pragma cplusplus off
#pragma scheduling invalid_target
/* Resets the emitter record allocator's live count to zero (base pointer at [0], count at [1]). */ void resetEmitterRecordCount(void) {
    /* Reset the effect-record allocator's live count (base ptr at [0], count at [1]) to zero. */
    gEffectAllocator[1] = 0;
}
#pragma scheduling on

#pragma pop

/* Ascending numeric comparator for qsort/bsearch over int-keyed tables. */
/* Ascending comparator on the int record id used by sortTrackEffectRecords/findTrackEffectRecord. */ int compareEffectRecordId(int *aId, int *bId) {
    return *aId - *bId;
}

/* Sort the track effect-record table (gTrackEffectTable, 0x78-byte entries, gTrackEffectCount of them) in place by id via qsort. */ void sortTrackEffectRecords(void) {
    /* Sort the effect-record table (0x78-byte entries) in place by id, using compareEffectRecordId as the comparator. */
    int count;
    int (*compare)(const void *, const void *);
    count = gTrackEffectCount;
    compare = (int (*)(const void *, const void *))compareEffectRecordId;
    qsort(gTrackEffectTable, count, 0x78, compare);
}

#pragma push
#pragma dont_inline on
/* Look up the track effect record with the given id in gTrackEffectTable (0x78-byte
 * entries, gTrackEffectCount of them, sorted by id) and return a pointer to it.
 * Non-positive ids and unknown ids yield 0. */
int findTrackEffectRecord(int effectId) {
    int key = effectId;
    if (effectId <= 0)
        return 0;
    return binarySearchTable(&key, gTrackEffectTable, gTrackEffectCount, 0x78, compareEffectRecordId);
}

#pragma pop
/* Case-insensitive lookup of a track effect id by name: walks gEffectNameTable's gTrackEffectCount 0x24-byte entries and returns the id at +0x20, or -1 when the name is not registered. */ int findTrackEffectIdByName(const char *name) {
    /* Look up a 0x24-byte named entry in gEffectNameTable (count gTrackEffectCount) by case-insensitive name; return its field at +0x20, or -1 if not found. */
    unsigned char *entryName = gEffectNameTable;
    int index = 0;
    goto check;
loop:
    if (stricmp((const char *)entryName, name) == 0)
        return *(int *)(gEffectNameTable + index * 0x24 + 0x20);
    entryName += 0x24;
    index++;
check:
    if (index < gTrackEffectCount) goto loop;
    return -1;
}

  extern void *getSceneObjectByIndex(int);
  extern void registerTrackEffect(void *);
  extern char gTrackEffectNamePrefix[];
  extern int strncmp(const char *, const char *, unsigned int);
  #pragma cplusplus on
          /* Scene object: virtual slot at vtable+0x8 returns its name, slot+0xC its i'th child (NULL past the end). */
    class SceneObject {
public:
    virtual const char *name();
    virtual void *child(int);
};
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Scan every scene object's children and register each one whose name starts with "trkeffect" as a track-effect entry. */
extern "C" void registerTrackEffectObjects(void) {
    SceneObject *sceneObj;
    int objIndex = 0;
    int childIndex;
    SceneObject *childObj;

    while ((sceneObj = (SceneObject *)getSceneObjectByIndex(objIndex)) != 0) {
        childIndex = 0;
        while (sceneObj->child(childIndex) != 0) {
            childObj = (SceneObject *)sceneObj->child(childIndex);
            if (strncmp(childObj->name(), gTrackEffectNamePrefix, 9) == 0) {
                registerTrackEffect(childObj);
            }
            childIndex++;
        }
        objIndex++;
    }
}
#pragma cplusplus off
#pragma pop
/* Destroy the objects owned by every active track-effect record: the emitter at +0x64 and the chunk resource at +0x70 (entries are 0x78 bytes). */ void destroyTrackEffectObjects(void) {
    unsigned char *entry = gTrackEffectTable;
    int entryIndex = 0;
    int object;
    goto check;
loop:
    object = *(int *)(entry + 0x64);
    if (object != 0) ((void (*)(int))destroyCachedEmitter)(object);
    object = *(int *)(entry + 0x70);
    if (object != 0) ((void (*)(void *))releaseCachedChunk)((void *)object);
    entry += 0x78;
    entryIndex++;
check:
    if (entryIndex < gTrackEffectCount) goto loop;
}

#pragma cplusplus on
/* Update every active track-effect entry in gTrackEffectTable. */ extern "C" void updateTrackEffects(void) {
    /* Update each active track-effect entry by invoking virtual method 1 on the
     * object stored at offset 0x70 in the 0x78-byte entry table. */
#define trackEffectTable gTrackEffectTable
#define trackEffectCount gTrackEffectCount
    struct TrackEffectObject {
        virtual void m0();
        virtual void Update();
        virtual void m2();
        virtual void m3();
    };
    unsigned char *entry = (unsigned char *)trackEffectTable;
    int index = 0;
    goto check;
loop:
    {
        TrackEffectObject *object = (TrackEffectObject *)*(void **)(entry + 0x70);
        if (object != 0) {
            object->Update();
        }
    }
    entry += 0x78;
    index++;
check:
    if (index < trackEffectCount) {
        goto loop;
    }
#undef trackEffectTable
#undef trackEffectCount
}
#pragma cplusplus reset
typedef struct EffectEmitParams {
    int count;
    float data[10];
} EffectEmitParams;
extern "C" float PSVECMag(const void *);
extern float oneConstantFloat;
#pragma opt_lifetimes off
/* Build the particle-emission parameters for one effect: the count is the entry's
   base plus a per-width amount, the spawn point is the event's emitter position
   plus an entry offset, the direction is scaled by the entry's direction factors,
   and data[6..9] hold four jitter ranges.  width = min(1.0, tableEntry[1] *
   |direction|) scales the count and jitter.  Consumed by emitEffectParticles
   and spawnEffectObject.

   Track-effect table entry (gTrackEffectTable row, floats):
     [1] width scale   [2] base particle count   [3] extra count at full width
     [4..5] spawn jitter base   [6..7] spawn jitter per width
     [8..9] end jitter base   [10..11] end jitter per width
     [12..14] spawn offset   [15..16] direction scale */
extern "C" void computeEffectEmitParams(EffectEmitParams *result, const float *tableEntry, const EffectEventParams *event)
{
  /* Three-float store helper: writes one Vec3 (position/direction triple) in
     the order the match requires. */
  struct Vec3Helper {
    static inline void set(float *dst, float x, float y, float z) {
      dst[0] = x;
      dst[1] = y;
      dst[2] = z;
    }
  };
  float widthSpan = tableEntry[1] * PSVECMag(&event->values[3]);
  float width = oneConstantFloat;
  width = (width < widthSpan) ? (width) : (widthSpan);
  result->count = (int) (tableEntry[2] + (tableEntry[3] * width));
  result->data[0] = event->values[0] + tableEntry[12];
  result->data[1] = event->values[1] + tableEntry[13];
  result->data[2] = event->values[2] + tableEntry[14];
  Vec3Helper::set(&result->data[3], event->values[3] * tableEntry[15], event->values[4] * tableEntry[16], event->values[5] * tableEntry[15]);
  result->data[6] = tableEntry[4] + (tableEntry[6] * width);
  result->data[7] = tableEntry[5] + (tableEntry[7] * width);
  result->data[8] = tableEntry[8] + (tableEntry[10] * width);
  result->data[9] = tableEntry[9] + (tableEntry[11] * width);
}
#pragma opt_lifetimes reset
extern "C" float randFloatBetween(float, float);
extern int emitEffectEntryFullSpread(int, float *, float *);
extern int emitEffectEntryJittered(int, float *, float *, float);
extern float effectJitterSpread;
#pragma push
#pragma cplusplus off
extern float randFloatBetween(float, float);
#pragma push
#pragma cplusplus on
extern "C" int emitEffectEntryFullSpread(int, float *, float *);
extern "C" int emitEffectEntryJittered(int, float *, float *, float);
extern "C" float effectJitterSpread;
/* Emit one track effect's particles: compute the emission parameters, then for each
   particle pick jittered start and end positions around them (jittered or full spread
   depending on the entry's flag at +0x68) and hand them to the effect object's emit
   method found at +0x70 (spawned object handle at +0x64). */
extern "C" void emitEffectParticles(void *tableEntry, EffectEventParams *params) {
    EffectEmitParams out;
    float start[3];
    float end[3];
    float startX, startY, startZ;
    float endX, endY, endZ;
    int i;

    ((void (*)(EffectEmitParams *, const float *, EffectEventParams *))computeEffectEmitParams)(&out, (const float *)tableEntry, params);
    for (i = 0; i < out.count; i++) {
        startZ = out.data[2] + randFloatBetween(-out.data[6], out.data[6]);
        startY = out.data[1] + randFloatBetween(-out.data[7], out.data[7]);
        startX = out.data[0] + randFloatBetween(-out.data[6], out.data[6]);
        start[0] = startX;
        start[1] = startY;
        start[2] = startZ;

        endZ = out.data[5] + randFloatBetween(-out.data[8], out.data[8]);
        endY = out.data[4] + randFloatBetween(-out.data[9], out.data[9]);
        endX = out.data[3] + randFloatBetween(-out.data[8], out.data[8]);
        {
            unsigned char jittered;
            end[1] = endY;
            jittered = *(unsigned char *)((char *)tableEntry + 0x68);
            end[2] = endZ;
            end[0] = endX;

            if (jittered != 0) {
                emitEffectEntryJittered(*(int *)((char *)tableEntry + 0x64), start, end, effectJitterSpread);
            } else {
                emitEffectEntryFullSpread(*(int *)((char *)tableEntry + 0x64), start, end);
            }
        }
    }
}

#pragma push
#pragma cplusplus on
#pragma processor 750
#pragma scheduling 603
/* Spawn one track effect's objects: like emitEffectParticles, but each particle's
   jittered start/end pair is handed to the effect object's spawn method (vcall 4)
   instead of a particle emitter; the end point also gets the entry's +0x74 offset. */
extern "C" void spawnEffectObject(void *tableEntry, EffectEventParams *params) {
    class TargetObj {
    public:
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void call(float *, float *, short, int) = 0;
    };
    EffectEmitParams out;
    float start[3];
    float end[3];
    float startX, startY, startZ;
    float endX, endY, endZ;
    int i;

    computeEffectEmitParams(&out, (const float *)tableEntry, params);
    out.data[4] += *(float *)((char *)tableEntry + 0x74);

    for (i = 0; i < out.count; i++) {
        startZ = out.data[2] + randFloatBetween(-out.data[6], out.data[6]);
        startY = out.data[1] + randFloatBetween(-out.data[7], out.data[7]);
        startX = out.data[0] + randFloatBetween(-out.data[6], out.data[6]);
        start[1] = startY;
        start[2] = startZ;
        start[0] = startX;

        endZ = out.data[5] + randFloatBetween(-out.data[8], out.data[8]);
        endY = out.data[4] + randFloatBetween(-out.data[9], out.data[9]);
        endX = out.data[3] + randFloatBetween(-out.data[8], out.data[8]);
        end[1] = endY;
        end[2] = endZ;
        TargetObj *obj = *(TargetObj **)((char *)tableEntry + 0x70);
        int spreadKind = params->spawnKind;
        end[0] = endX;
        obj->call(start, end, spreadKind, -1);
    }
}
#pragma pop

#pragma pop
#pragma push
#pragma cplusplus on
#pragma processor 750
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
extern float oneConstantFloat, colorComponentScale, roundBiasFloat;
extern "C" void *getPlayerDrawListSlot(int);
extern "C" float PSVECDotProduct(const float *, const float *);
extern "C" int GetRacerCount(void);
#pragma push
#pragma scheduling invalid_target
/* Add a track effect's glow to the per-view screen-flash colour: for every racer,
   measure how close it is to the effect point (params position + record position) and,
   inside the effect radius, blend the effect's alpha scale into the racer's flash colour. */
void addEffectGlowToScreenFlash(void *effectRecord, EffectEventParams *eventParams) {
    /* First 0x30 bytes of a player's 0x38-byte draw-list slot; world position at +0x24. */
    struct PlayerSlot {
        unsigned int words[9];
        struct Fn8029Vec position;
    };
    /* Part of a 0x78-byte track-effect record: position, radius, alpha scale and colour. */
    struct TrackEffect {
        unsigned char pad0[0x30];
        struct Fn8029Vec position;
        unsigned char pad1[0x8];
        float radius;
        float alphaScale;
        unsigned int color;
    };
    struct PlayerSlot slot;
    struct TrackEffect *effect;
    float roundBias, alphaScale, minAmount, maxAmount;
    struct Fn8029Vec point;
    struct Fn8029Vec delta;
    int racerIndex;
    float radiusSq;
    EffectEventParams *params;

    maxAmount = oneConstantFloat;
    effect = (struct TrackEffect *)effectRecord;
    minAmount = kZeroFloat;
    params = eventParams;
    alphaScale = colorComponentScale;
    roundBias = roundBiasFloat;
    racerIndex = 0;

    goto test;
body:
    {
        float dot;
        struct PlayerSlot *slotSrc = (struct PlayerSlot *)getPlayerDrawListSlot(racerIndex);
        float radius;
        slot = *slotSrc;
        point.x = params->values[0] + effect->position.x;
        point.y = params->values[1] + effect->position.y;
        point.z = params->values[2] + effect->position.z;
        radius = effect->radius;
        radiusSq = radius * radius;
        delta.x = point.x - slot.position.x;
        delta.y = point.y - slot.position.y;
        delta.z = point.z - slot.position.z;
        dot = PSVECDotProduct((const float *)&delta, (const float *)&delta);
        if (dot < radiusSq) {
            float base;
            float amount = dot / radiusSq;
            register float next;
            int finalAlpha;
            int alpha;
            unsigned int *flashColors;
            unsigned int scratch;
            unsigned int effectColor;
            long output;
            if (maxAmount < amount) amount = maxAmount;
            amount = (amount > minAmount) ? amount : minAmount;
            base = alphaScale * effect->alphaScale;
            next = base + amount * (minAmount - base);
            if (next < minAmount) next = next - roundBias;
            else next = roundBias + next;
            flashColors = (unsigned int *)gScreenRectTab;
            scratch = flashColors[racerIndex];
            alpha = (int)next;
            alpha += (int)(scratch >> 24);
            scratch = ((-alpha & ~alpha) >> 31); alpha = alpha & scratch;
            if (255 <= alpha) { finalAlpha = 255; } else { finalAlpha = alpha; }
            effectColor = effect->color;
            output = (effectColor & 0x00FF0000) | ((unsigned int)finalAlpha << 24) | (effectColor & 0x0000FFFF);
            flashColors[racerIndex] = output;
        }
        racerIndex++;
    }
test:
    if (racerIndex < GetRacerCount())
        goto body;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
int handleEffectEvent(EffectEventParams *request) {
    /* Emit an effect record's bursts: copy the request params, look up the 0x78-byte
       effect record by id (request+0x1C), then for count (record+0x50) iterations optionally
       emit a particle burst (flag 0x60 -> emitEffectParticles) and/or a spawned object
       (flag 0x6C -> spawnEffectObject), advancing the copied position by the record's
       step vector (0x54..5C). Returns 0x20. */
    int effectId;
    unsigned char *effectDef;
    int burstIndex;
    short spawnKind;
    EffectEventParams params;
    int w5, w4, w3, w2, w1, w0;
    effectDef = (unsigned char *)findTrackEffectRecord(request->effectId);
    w0 = ((volatile int *)request)[0];
    w1 = ((volatile int *)request)[1];
    w2 = ((volatile int *)request)[2];
    w3 = ((volatile int *)request)[3];
    w4 = ((volatile int *)request)[4];
    w5 = ((volatile int *)request)[5];
    spawnKind = *(volatile short *)&request->spawnKind;
    effectId = *(volatile int *)&request->effectId;
    ((int *)&params)[0] = w0;
    ((int *)&params)[1] = w1;
    ((int *)&params)[2] = w2;
    ((int *)&params)[3] = w3;
    ((int *)&params)[4] = w4;
    ((int *)&params)[5] = w5;
    params.spawnKind = (unsigned)spawnKind;
    params.effectId = effectId;
    if (effectDef) {
        for (burstIndex = 0; burstIndex < *(int *)(effectDef + 0x50); burstIndex++) {
            if (effectDef[0x60] != 0) emitEffectParticles(effectDef, &params);
            if (effectDef[0x6C] != 0) spawnEffectObject(effectDef, &params);
            params.values[0] += *(float *)(effectDef + 0x54);
            params.values[1] += *(float *)(effectDef + 0x58);
            params.values[2] += *(float *)(effectDef + 0x5C);
        }
    }
    return 0x20;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
/* Effect-system event handler (event 11): for every registered 0x34-byte effect record whose id equals *requestId, build its parameters and run its effect; returns 4 to say the event was handled. */ int triggerEmittersById(int *requestId, int eventValue) {
    int byteOffset;
    int entryIndex;
    entryIndex = 0;
    byteOffset = 0;
    goto check;
loop:
    {
        int *base = (int *)gEmitterRecordAllocator[0];
        unsigned char *entry = (unsigned char *)base + byteOffset;
        if (*(int *)entry == *requestId)
            dispatchEffectRecord(entry);
    }
    byteOffset += 0x34;
    entryIndex++;
check:
    if (entryIndex < gEmitterRecordAllocator[1])
        goto loop;
    return 4;
}
#pragma pop

#pragma push
#pragma inline off
/* Dispatch an effect request: read its id and parameters, look up the effect record, run its base update plus any enabled handlers, and log a warning if the id is unknown. */
/* Dispatch an effect request: read its id and parameters, look up the track-effect record, run its base update plus the particle/object handlers when enabled, and log a warning for unknown ids. */ void dispatchEffectRecord(void *request) {
    EffectEventParams params;
    unsigned char *pEffect;
    params.spawnKind = *(short *)((char *)request + 0x2C);
    params.values[0] = *(float *)((char *)request + 4);
    params.values[1] = *(float *)((char *)request + 8);
    params.values[2] = *(float *)((char *)request + 12);
    params.values[3] = *(float *)((char *)request + 16);
    params.values[4] = *(float *)((char *)request + 20);
    params.values[5] = *(float *)((char *)request + 24);
    params.effectId = *(int *)((char *)request + 0x28);
    pEffect = (unsigned char *)findTrackEffectRecord(params.effectId);
    if (pEffect != 0) {
        addEffectGlowToScreenFlash(pEffect, &params);
        if (pEffect[0x60] != 0)
            emitEffectParticles(pEffect, &params);
        if (pEffect[0x6C] != 0)
            spawnEffectObject(pEffect, &params);
    } else {
        Abend_Log(kUnknownEffectWarning, params.effectId);
    }
    *(short *)((char *)request + 0x2C) = params.spawnKind;
}
#pragma pop

