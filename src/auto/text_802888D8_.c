__declspec(section ".data") extern int sLightEngineSmokeName;
extern int clearEffectArgs(int *);
extern int createParticleEffect(int *, int *, int, int, float, float, float, float, float, float, float);
extern float readFrameTime(void);
__declspec(section ".data") extern int lbl_80348B24;
extern float f_0_0, f_0_2, f_0_5, f_0_9, f_1_0, f_neg_0_1;
extern float f_0_4, lbl_805642B0, lbl_805642C8, lbl_805642F4, lbl_805642F8;
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct {
    float sp8, spC, sp10, sp14, sp18, sp1C;
    int sp20, sp24;
    float sp28, sp2C, sp30, sp34, sp38, sp3C, sp40, sp44;
    float sp48, sp4C;
    float sp50, sp54;
    char pad50[0xC];
    int sp64;
    float sp68;
    char pad64[4];
          float sp70, sp74, sp78, sp7C, sp80, sp84, sp88, sp8C, sp90, sp94;
      float sp98, sp9C;
      char tail[0x18];
} SmokeEffectArgs;

/* Stack block the smoke-effect creators (createLightEngineSmoke .. createRadiatorSmoke) fill in.
 * The nw4r::ef create-args start at sp20: clearEffectArgs clears the 0x8C bytes
 * there and createParticleEffect hands them to the new effect, which copies them field
 * by field into itself in initEffectFromArgs.  Offsets into that block:
 *   +0x00 (sp20) int   effect type; initEffectFromArgs switches on it (type 1 looks up
 *                      the resource given at +0x84 and caches 1.0f/it at +0xAC)
 *   +0x04 (sp24) int   emitter count; fn_8028F7AC allocates count*0x28+0x10
 *                      bytes of 0x28-byte emitters and keeps the count at +0x98
 *   +0x08 (sp28) float value the effect caches 1.0f/it at effect+0xA0
 *   +0x10 (sp30) .. +0x24 (sp44) two triples (copied as words by initEffectFromArgs),
 *   which the creators fill with one repeated float each and also store again
 *   at sp14 and sp8 - below the block, where nothing reads them
 *   +0x34 (sp54) float clamped to [1.0f, lbl_80564420] by initEffectFromArgs
 *   +0x44 (sp64) an int (1, 5 or 6) and +0x48 (sp68) a float, then +0x50 (sp70)
 *   .. +0x7C (sp9C) the effect's motion and colour parameters.
 * The game's own names for these fields are not known yet.
 */
typedef struct {
    float sp8, spC, sp10, sp14, sp18, sp1C;
    int sp20, sp24;
    float sp28, sp2C, sp30, sp34, sp38, sp3C, sp40, sp44;
    float sp48, sp4C;
    float sp50, sp54;
    char pad50[0xC];
    int sp64;
    float sp68;
    char pad64[4];
    float sp70, sp74, sp78, sp7C, sp80, sp84, sp88, sp8C, sp90, sp94;
    float sp98, sp9C;
    char tail[8];
} fn_80289394Frame;

extern int sExhaustSmokeMgr;
extern int smokeTexName;
extern float f_0_2, f_1_0, f_neg_0_1, f_0_4, lbl_805642BC, lbl_805642C0, lbl_805642C4, lbl_805642C8, lbl_805642D4, lbl_805642D8, lbl_805642DC, lbl_805642E0, lbl_805642E4, lbl_805642E8, lbl_805642EC;
extern char sEngineFireSmokeName[];
extern char sRadiatorSmokeName[];
extern char sHeavyEngineSmokeName[];
extern float f_1_5, f_neg_0_15, lbl_805642B4, lbl_805642B8, lbl_805642CC, lbl_805642D0;
extern float f_0_8, f_0_5, f_neg_0_5, lbl_805642B0, lbl_80564300, lbl_80564314, lbl_80564318, lbl_8056431C, lbl_80564320, lbl_80564324;
extern void *sMiscSmokeMgr;
extern int sRadiatorSmokeMgr;
extern int resetPercussionTable(int);
extern int resetSmokeObjects(int);
extern int randomIntBelow(void);
extern int getTrackCount(void);
extern int emitRadiatorSmokeTrack(int *, int);
extern int destroyEffect(int);
extern int fn_80128668(void *);
extern void *destroyEngineSmokeMgr(void *, int);
extern void *destroySmokeEffectObject(void *, int);
extern void *__dt__12PhysicsWorldFv_80289C20(void *, int);
extern void *__dt__Q210JASDrumSet5TPercFv_802894F4(void *, int);
extern void buildEngineSmokeTracks();
extern int createLightEngineSmoke(int);
extern int createHeavyEngineSmoke(int);
extern int createEngineFireSmoke(int);
extern void *operatorNew(int, void *);
extern int registerCarCallback(void *);
extern int sEngineSmokeMgr;
extern char lbl_80348A90[];
extern void updateCarSmokeEffects(void **, int);
/* Initializes global smoke/effect subsystems (alloc+construct four managers) and registers the update callback. */
/* Allocate and construct the four global smoke managers (engine, misc, exhaust, radiator), then register the per-car smoke update callback. */ void initSmokeSystems(void) {
    int manager;
    int radiatorMgr;
    char *smokeNames = lbl_80348A90;
    manager = (int)operatorNew(0x6c, smokeNames + 0xc);
    if (manager) manager = initEngineSmokeMgr(manager);
    sEngineSmokeMgr = manager;
    manager = (int)operatorNew(8, smokeNames + 0x20);
    if (manager) manager = initMiscSmokeMgr(manager);
    sMiscSmokeMgr = (void *)manager;
    manager = (int)operatorNew(0xa8, smokeNames + 0x30);
    if (manager) manager = initExhaustSmokeMgr(manager);
    sExhaustSmokeMgr = manager;
    manager = (int)operatorNew(8, smokeNames + 0x44);
    radiatorMgr = manager;
    if (manager) radiatorMgr = initRadiatorSmokeMgr(manager);
    sRadiatorSmokeMgr = radiatorMgr;
    registerCarCallback(updateCarSmokeEffects);
}

/* Destroy the four global smoke/effect subsystem managers (radiator, misc, exhaust, engine) and clear their pointers. */ void shutdownSmokeSystems(void) {
    /* Destroy the global smoke/effect subsystem managers and clear their pointers. */
    destroySmokeEffectObject((void *)sRadiatorSmokeMgr, 1);
    sRadiatorSmokeMgr = 0;
    __dt__12PhysicsWorldFv_80289C20(sMiscSmokeMgr, 1);
    sMiscSmokeMgr = 0;
    __dt__Q210JASDrumSet5TPercFv_802894F4((void *)sExhaustSmokeMgr, 1);
    sExhaustSmokeMgr = 0;
    destroyEngineSmokeMgr((void *)sEngineSmokeMgr, 1);
    sEngineSmokeMgr = 0;
}

/* Reset smoke subsystem managers: rebuild the exhaust percussion table and clear each radiator smoke object's state field. */ void resetSmokeEffectManagers(void) {
    // Reset the global smoke/effect subsystem managers: rebuild the percussion
    // table (resetPercussionTable/sExhaustSmokeMgr) and clear field 0x64 of each effect-table
    // entry (resetSmokeObjects/sRadiatorSmokeMgr).
    resetPercussionTable(sExhaustSmokeMgr);
    resetSmokeObjects(sRadiatorSmokeMgr);
}

/* No-op per-mode reset hook: drawPlayerEffects calls this among the other subsystem
 * mode resets, but this build needs no action here. */
/* Empty per-mode reset hook called from drawPlayerEffects; needs no action. */ void noopPlayerEffectResetHook(void) {}

#pragma push
#pragma optimize_tail_call off
/* Init callback: reads the global level float through its getter (value discarded). */
/* Startup init callback: calls the frame-time getter once (value discarded) to prime the frame-time cache. */ void initFrameTime(void) {
    readFrameTime();
}
#pragma pop
extern void *sMiscSmokeMgr;
extern int emitEffectEntryFullSpread(int, int, int);
/* Spawn a full-spread misc effect through the misc manager's secondary handle (+0x4), forwarding the two caller values. */
void spawnMiscEffectSecondary(int source, int target) {
    emitEffectEntryFullSpread(*(int *)((char *)sMiscSmokeMgr + 4), source, target);
}

/* Spawns an effect through the global misc/smoke effect manager's primary handle, forwarding the caller's two values to the common effect creator. */ void spawnMiscEffect(int emitter, int param) {
    /* Spawn an effect through the global effect manager's primary handle,
     * forwarding the two caller values to the common effect creator. */
    emitEffectEntryFullSpread(*(int *)sMiscSmokeMgr, emitter, param);
}

/* Empty hook the explosion-sequence handler (fn_8028BA44) calls with the effect
   object, an output vector and the object's scale value; no-op in this build. */
void noopExplosionVectorHook(void) {}

extern float readFrameTime(void);
extern int sEngineSmokeMgr, sExhaustSmokeMgr, sRadiatorSmokeMgr;
extern float s_floatEpsilon, f_10000_0;
extern int fn_80288BF0(int, int, int);
extern int updateExhaustSmokeEffects(int, int);
extern void updateRadiatorSmokeTrack(int **, int, int);
__declspec(section ".data") extern float s_floatEpsilon;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Per-car effects callback: for each car with the effect flag set and value below 10000, update engine smoke, exhaust smoke and radiator-smoke tracks (skipped when frame time is ~0). */ void updateCarSmokeEffects(void **cars, int count) {
    void **car;
    int index;
    void **carBase;
    int carState;
    int *carObject;
    float threshold;
    float magnitude;

    /* For each entry whose flag is set and value is below the threshold, notify subsystems. */
    magnitude = __fabs(readFrameTime());
    if (!(magnitude <= s_floatEpsilon)) {
        threshold = f_10000_0;
        carBase = cars;
        car = cars;
        for (index = 0; index < count; index++) {
            if (*((unsigned char *)car + 0xC) && *((float *)car + 2) < threshold) {
                carObject = (int *)*car;
                carState = carObject[23];
                fn_80288BF0(sEngineSmokeMgr, *(int *)((char *)carBase + 4), carState);
                updateExhaustSmokeEffects(sExhaustSmokeMgr, *(int *)((char *)carBase + 4));
                updateRadiatorSmokeTrack((int **)sRadiatorSmokeMgr, *(int *)((char *)carBase + 4), carState);
            }
            carBase = (void **)((char *)carBase + 0x10);
            car = (void **)((char *)car + 0x10);
        }
    }
}
#pragma pop
/* initEngineSmokeMgr: initializes this object's sub-components by invoking their
 * setup routines in order, then returns the object pointer. */
/* Initializes the engine-smoke manager: builds the track emitter table, then creates the light/heavy/fire smoke effects. */ int initEngineSmokeMgr(int engineSmoke) {
    buildEngineSmokeTracks();
    createLightEngineSmoke(engineSmoke);
    createHeavyEngineSmoke(engineSmoke);
    createEngineFireSmoke(engineSmoke);
    return engineSmoke;
}

int randomIntBelow(void);
int emitRadiatorSmokeTrack(int *, int);
int getTrackCount(void);
int destroyEffect(int);
int fn_80128668(void *);
/* Releases the three owned objects at +0x60/+0x64/+0x68 and optionally frees this object (arg1 > 0). */
/* Destroy the engine smoke manager: release its three owned effects (+0x60/+0x64/+0x68) and free it when shouldFree > 0. */ void *destroyEngineSmokeMgr(void *object, int shouldFree) {
    if (object != 0) {
        destroyEffect(*(int *)((char *)object + 0x68));
        destroyEffect(*(int *)((char *)object + 0x64));
        destroyEffect(*(int *)((char *)object + 0x60));
        if (shouldFree > 0) fn_80128668(object);
    }
    return object;
}

#pragma push
#pragma processor 750
#pragma scheduling on
#pragma use_lmw_stmw off
int fn_80288BF0(int arg0, int arg1, int arg2) {
    extern void *GetCarSnapshot(int);
    extern int emitEffectEntryFullSpread(int, int, int);
    float frame[9];
    float *matrix;
    float *vector;
    float t2, t1;
    float *temp;
    float temp2;

    if (arg2 == 2) {
        matrix = (float *)GetCarSnapshot(arg1);
        temp = (float *)((char *)arg0 + (arg1 * 0xC));
        vector = temp;
        if (&frame[6] == vector) {
            const float *m = matrix;
            const float *v = vector;
            float y = v[1];
            float m3 = m[3];
            float m0 = m[0];
            float x = v[0];
            float m4 = m[4];
            float z = v[2];
            float m1 = m[1];
            float m6 = m[6];
            float m7 = m[7];
            {
                float m2, m5;
                m5 = m[5];
                temp2 = m[2];
                m2 = temp2;
                {
                    float m8 = m[8];
                    frame[6] = (z * m6) + ((x * m0) + (m3 * y));
                    frame[7] = (z * m7) + ((x * m1) + (y * m4));
                    frame[8] = (z * m8) + ((x * m2) + (y * m5));
                }
            }
        } else {
            float nv6, nv7, nv8;
            nv6 = matrix[6];
            {
                float m6, m0, m3;
                m3 = matrix[3];
                m0 = matrix[0];
                m6 = nv6;
                frame[6] = (vector[2] * m6) + ((vector[0] * m0) + (vector[1] * m3));
            }
            nv7 = matrix[7];
            {
                float m7, m1, m4;
                m4 = matrix[4];
                m1 = matrix[1];
                m7 = nv7;
                frame[7] = (vector[2] * m7) + ((vector[0] * m1) + (vector[1] * m4));
            }
            nv8 = matrix[8];
            {
                float m8, m2, m5;
                m5 = matrix[5];
                m2 = matrix[2];
                m8 = nv8;
                frame[8] = (vector[2] * m8) + ((vector[0] * m2) + (vector[1] * m5));
            }
        }
        t2 = frame[7];
        t1 = frame[8];
        frame[6] += matrix[9];
        frame[7] = t2 + matrix[10];
        frame[8] = t1 + matrix[11];
        return ((int (*)(int, float *, void *, float, float))emitEffectEntryFullSpread)(*(int *)((char *)arg0 + 0x60), &frame[6], (char *)matrix + 0x34, t1, t2);
    } else if ((unsigned)(arg2 - 6) <= 1U) {
        matrix = (float *)GetCarSnapshot(arg1);
        vector = (float *)((char *)arg0 + (arg1 * 0xC));
        if (&frame[3] == vector) {
            float y = vector[1];
            float m3 = matrix[3];
            float m0 = matrix[0];
            float m4 = matrix[4];
            float m1 = matrix[1];
            float m6 = matrix[6];
            float x = vector[0];
            float z = vector[2];
            float m7 = matrix[7];
            {
                float m2, m5;
                m5 = matrix[5];
                m2 = matrix[2];
                {
                    float m8 = matrix[8];
                    frame[3] = (z * m6) + ((x * m0) + (y * m3));
                    frame[4] = (z * m7) + ((x * m1) + (y * m4));
                    frame[5] = (z * m8) + ((x * m2) + (y * m5));
                }
            }
        } else {
            float nv6, nv7, nv8;
            nv6 = matrix[6];
            {
                float m6, m0, m3;
                m3 = matrix[3];
                m0 = matrix[0];
                m6 = nv6;
                frame[3] = (vector[2] * m6) + ((vector[0] * m0) + (vector[1] * m3));
            }
            nv7 = matrix[7];
            {
                float m7, m1, m4;
                m4 = matrix[4];
                m1 = matrix[1];
                m7 = nv7;
                frame[4] = (vector[2] * m7) + ((vector[0] * m1) + (vector[1] * m4));
            }
            nv8 = matrix[8];
            {
                float m8, m2, m5;
                m5 = matrix[5];
                m2 = matrix[2];
                m8 = nv8;
                frame[5] = (vector[2] * m8) + ((vector[0] * m2) + (vector[1] * m5));
            }
        }
        t2 = frame[4];
        t1 = frame[5];
        frame[3] += matrix[9];
        frame[4] = t2 + matrix[10];
        frame[5] = t1 + matrix[11];
        return ((int (*)(int, float *, void *, float, float))emitEffectEntryFullSpread)(*(int *)((char *)arg0 + 0x64), &frame[3], (char *)matrix + 0x34, t1, t2);
    } else if ((unsigned)(arg2 - 10) <= 1U) {
        matrix = (float *)GetCarSnapshot(arg1);
        vector = (float *)((char *)arg0 + (arg1 * 0xC));
        if (&frame[0] == vector) {
            float y = vector[1];
            float m3 = matrix[3];
            float m0 = matrix[0];
            float m4 = matrix[4];
            float m1 = matrix[1];
            float m6 = matrix[6];
            float x = vector[0];
            float z = vector[2];
            float m7 = matrix[7];
            {
                float m2, m5;
                m5 = matrix[5];
                m2 = matrix[2];
                {
                    float m8 = matrix[8];
                    frame[0] = (z * m6) + ((x * m0) + (y * m3));
                    frame[1] = (z * m7) + ((x * m1) + (y * m4));
                    frame[2] = (z * m8) + ((x * m2) + (y * m5));
                }
            }
        } else {
            float nv6, nv7, nv8;
            nv6 = matrix[6];
            {
                float m6, m0, m3;
                m3 = matrix[3];
                m0 = matrix[0];
                m6 = nv6;
                frame[0] = (vector[2] * m6) + ((vector[0] * m0) + (vector[1] * m3));
            }
            nv7 = matrix[7];
            {
                float m7, m1, m4;
                m4 = matrix[4];
                m1 = matrix[1];
                m7 = nv7;
                frame[1] = (vector[2] * m7) + ((vector[0] * m1) + (vector[1] * m4));
            }
            nv8 = matrix[8];
            {
                float m8, m2, m5;
                m5 = matrix[5];
                m2 = matrix[2];
                m8 = nv8;
                frame[2] = (vector[2] * m8) + ((vector[0] * m2) + (vector[1] * m5));
            }
        }
        t2 = frame[1];
        t1 = frame[2];
        frame[0] += matrix[9];
        frame[1] = t2 + matrix[10];
        frame[2] = t1 + matrix[11];
        return ((int (*)(int, float *, void *, float, float))emitEffectEntryFullSpread)(*(int *)((char *)arg0 + 0x68), &frame[0], (char *)matrix + 0x34, t1, t2);
    }
}
#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling on
#pragma use_lmw_stmw off

extern int sceneObjectMatchesName();
extern void getModelEffectVector(float *, void *, int, int);
extern int lbl_8055C884, lbl_8055C88C;
extern float f_0_0, lbl_80564278;
#pragma push
#pragma scheduling invalid_target
/* Build the per-track emitter position table for engine smoke: for each note track with an "engine" feature, store its "arm" vector, else the (0,2,0) default. */ void buildEngineSmokeTracks(void *positions) {
    /* Fills per-entry position triples from the "engine"/"arm" data, using (0,2,0) when unavailable. */
    float armVec[3];
    volatile float fallback[3];
    float two = 2.0f;
    float zero = 0.0f;
    float *out = (float *)positions;
    int trackIndex = 0;
    while (trackIndex < getTrackCount()) {
        void *track = (void *)getNoteTrack(trackIndex);
        if (sceneObjectMatchesName(track, &lbl_8055C884)) {
            getModelEffectVector(armVec, track, (int)&lbl_8055C884, (int)&lbl_8055C88C);
            out[0] = armVec[0];
            out[1] = armVec[1];
            out[2] = armVec[2];
        } else {
            out[0] = zero;
            out[1] = two;
            fallback[0] = zero;
            fallback[1] = two;
            fallback[2] = zero;
            out[2] = zero;
        }
        out += 3;
        trackIndex++;
    }
}

extern float f_0_0, f_1_5, f_0_2, f_0_5, f_0_9;
extern float f_1_0, f_3_0, f_neg_0_15, f_0_8, f_neg_0_1;
extern float f_neg_0_4, f_0_4, f_1_9, f_neg_0_5;
/* Create the "light engine smoke" effect and store its handle at offset 0x60 of the smoke-effect slot object. */
int createLightEngineSmoke(int smokeSlots) {
    SmokeEffectArgs frame;
    register float negHalf;
    register float onePointNine;
    register float pointFour;
    register float negPointFour;
    register float negPointOne;
    register float pointEight;
    register float negPointFifteen;
    register float three;
    register float zero;
    register float one;
    register float pointNine;
    register float half;
    register float pointTwo;
    register float onePointFive;
    register int argsSize;
    register int effectType;

    clearEffectArgs((int *)&frame.sp20);
    one = *(volatile float *)&f_1_0;
    argsSize = 0x60;
    pointNine = *(volatile float *)&f_0_9;
    effectType = 2;
    pointEight = *(volatile float *)&f_0_8;
    negPointOne = *(volatile float *)&f_neg_0_1;
    onePointFive = *(volatile float *)&f_1_5;
    pointTwo = *(volatile float *)&f_0_2;
    half = *(volatile float *)&f_0_5;
    zero = *(volatile float *)&f_0_0;
    three = *(volatile float *)&f_3_0;
    negPointFifteen = *(volatile float *)&f_neg_0_15;
    negPointFour = *(volatile float *)&f_neg_0_4;
    pointFour = *(volatile float *)&f_0_4;
    onePointNine = *(volatile float *)&f_1_9;
    negHalf = *(volatile float *)&f_neg_0_5;

    frame.sp24 = argsSize;
    frame.sp28 = onePointFive;
    frame.sp2C = pointTwo;
    frame.sp20 = effectType;
    frame.sp68 = half;
    frame.sp64 = 5;
    frame.sp14 = pointNine;
    frame.sp18 = pointNine;
    frame.sp1C = pointNine;
    frame.sp30 = pointNine;
    frame.sp34 = pointNine;
    frame.sp38 = pointNine;
    frame.sp8 = one;
    frame.spC = one;
    frame.sp10 = one;
    frame.sp3C = one;
    frame.sp40 = one;
    frame.sp44 = one;
    frame.sp48 = zero;
    frame.sp4C = three;
    frame.sp50 = negPointFifteen;
    frame.sp54 = one;
    frame.sp90 = pointEight;
    frame.sp88 = pointEight;
    frame.sp80 = pointEight;
    frame.sp94 = negPointOne;
    frame.sp8C = negPointOne;
    frame.sp84 = negPointOne;
    frame.sp78 = negPointFour;
    frame.sp7C = pointFour;
    frame.sp70 = onePointNine;
    frame.sp74 = pointEight;
    frame.sp98 = negHalf;
    frame.sp9C = one;

    return *(int *)((char *)smokeSlots + 0x60) =
        ((int (*)(int *, const char *, int))createParticleEffect)(
            (int *)&frame.sp20, (const char *)&sLightEngineSmokeName, smokeTexName);
}

/* Initialize a parameter frame from global constants and create/store a sub-object
 * handle for arg0 at offset 0x64 via createParticleEffect. */
/* Fill nw4r::ef smoke-effect creation args (stack frame from sp20) with fixed sdata2 constants, create the 'heavy engine smoke' effect via createParticleEffect (template sHeavyEngineSmokeName, smoke.tex smokeTexName) and store the handle at effectOwner+0x64. */ int createHeavyEngineSmoke(int effectOwner) {
    SmokeEffectArgs frame;
    register float f0;
    register float f1;
    register float f2;
    register float f3;
    register float f4;
    register float f5;
    register float f6;
    register float f7;
    register float f8;
    register float f9;
    register float f10;
    register float f11;
    register float f12;
    register float f13;
    register float f30;
    register float f31;
    register int size;
    register int five;

    clearEffectArgs((int *)&frame.sp20);
    f12 = *(volatile float *)&lbl_805642B8;
    size = 0xA0;
    f11 = *(volatile float *)&lbl_805642BC;
    f7 = *(volatile float *)&lbl_805642C8;
    f6 = *(volatile float *)&f_0_2;
    five = 5;
    f31 = *(volatile float *)&f_1_5;
    f30 = *(volatile float *)&lbl_805642B0;
    f13 = *(volatile float *)&lbl_805642B4;
    f10 = *(volatile float *)&lbl_805642C0;
    f9 = *(volatile float *)&lbl_805642C4;
    f8 = *(volatile float *)&f_neg_0_15;
    f5 = *(volatile float *)&lbl_805642CC;
    f4 = *(volatile float *)&f_0_9;
    f3 = *(volatile float *)&lbl_805642D0;
    f2 = *(volatile float *)&lbl_805642D4;
    f1 = *(volatile float *)&lbl_805642D8;
    f0 = *(volatile float *)&f_1_0;
    frame.sp24 = size;
    frame.sp28 = f31;
    frame.sp2C = f30;
    frame.sp20 = 2;
    frame.sp68 = f13;
    frame.sp64 = five;
    frame.sp14 = f12;
    frame.sp18 = f12;
    frame.sp1C = f12;
    frame.sp30 = f12;
    frame.sp34 = f12;
    frame.sp38 = f12;
    frame.sp8 = f11;
    frame.spC = f11;
    frame.sp10 = f11;
    frame.sp3C = f11;
    frame.sp40 = f11;
    frame.sp44 = f11;
    frame.sp48 = f10;
    frame.sp4C = f9;
    frame.sp50 = f8;
    frame.sp54 = f7;
    frame.sp90 = f7;
    frame.sp88 = f7;
    frame.sp80 = f7;
    frame.sp94 = f6;
    frame.sp8C = f6;
    frame.sp84 = f6;
    frame.sp78 = f5;
    frame.sp7C = f4;
    frame.sp70 = f3;
    frame.sp74 = f2;
    frame.sp98 = f1;
    frame.sp9C = f0;
    *(int *)((char *)effectOwner + 0x64) =
        ((int (*)(int *, int *, int, float, float, float, float, float, float, float))createParticleEffect)(
            (int *)&frame.sp20, (int *)(void *)sHeavyEngineSmokeName, smokeTexName,
            f1, f2, f3, f4, f5, f6, f7);
}

#pragma push
#pragma scheduling invalid_target
int createEngineFireSmoke(int smokeOwner) {
    /* Initialize nw4r::ef smoke-effect creation args in a stack frame (starting at
     * sp20), fill this effect's parameters from fixed sdata2 constants, then create
     * the effect via createParticleEffect (smoke.tex/smokeTexName, template sEngineFireSmokeName)
     * and store the returned handle at effectOwner+0x68. */
    fn_80289394Frame args;
    register float f1;
    register float f2;
    register float f3;
    register float f4;
    register float f5;
    register float f6;
    register float f7;
    register float f8;
    register float f9;
    register float f10;
    register float f11;
    register float f12;
    register float f13;
    register float f31;
    register int emitterCount;
    register int variantId;

    clearEffectArgs((int *)&args.sp20);
    f9 = *(volatile float *)&lbl_805642BC;
    emitterCount = 0x100;
    f5 = *(volatile float *)&lbl_805642C8;
    f11 = *(volatile float *)&lbl_805642E0;
    f10 = *(volatile float *)&lbl_805642C0;
    variantId = 5;
    f31 = *(volatile float *)&lbl_805642D4;
    f13 = *(volatile float *)&f_0_4;
    f12 = *(volatile float *)&lbl_805642DC;
    f8 = *(volatile float *)&lbl_805642C4;
    f7 = *(volatile float *)&f_neg_0_1;
    f6 = *(volatile float *)&f_0_2;
    f4 = *(volatile float *)&lbl_805642E4;
    f3 = *(volatile float *)&lbl_805642E8;
    f2 = *(volatile float *)&lbl_805642EC;
    f1 = *(volatile float *)&lbl_805642D8;
    args.sp24 = emitterCount;
    args.sp28 = f31;
    args.sp2C = f13;
    args.sp20 = 2;
    args.sp68 = f12;
    args.sp64 = variantId;
    args.sp14 = f11;
    args.sp18 = f10;
    args.sp1C = f11;
    args.sp30 = f11;
    args.sp34 = f10;
    args.sp38 = f11;
    args.sp8 = f9;
    args.spC = f9;
    args.sp10 = f9;
    args.sp3C = f9;
    args.sp40 = f9;
    args.sp44 = f9;
    args.sp48 = f10;
    args.sp4C = f8;
    args.sp50 = f7;
    args.sp54 = f6;
    args.sp90 = f5;
    args.sp88 = f5;
    args.sp80 = f5;
    args.sp94 = f5;
    args.sp8C = f5;
    args.sp84 = f5;
    args.sp78 = f4;
    args.sp7C = f11;
    args.sp70 = f3;
    args.sp74 = f2;
    args.sp98 = f1;
    args.sp9C = *(volatile float *)&f_1_0;
    *(int *)((char *)smokeOwner + 0x68) =
        ((int (*)(int *, int *, int, float, float, float, float, float, float, float))createParticleEffect)(
            (int *)&args.sp20, (int *)(void *)&sEngineFireSmokeName, smokeTexName,
            f1, f2, f3, f4, f5, f6, f7);
}
#pragma pop
void createLightExhaustSmoke(void *);
/* Construct the exhaust smoke manager: create the light and dark exhaust smoke effects and initialize the percussion/emitter table; returns the manager. */ int initExhaustSmokeMgr(int manager) {
    /* Construct the "exhaust smoke man" manager (name at lbl_80348A90+0x30).
     * createLightExhaustSmoke and createDarkExhaustSmoke create its "light exhaust" and "dark exhaust"
     * effects, storing their handles at +0xA0/+0xA4; resetPercussionTable (-> initPercussionTable)
     * clears and fills the 0xA0-byte emitter table. Returns the manager. */
    createLightExhaustSmoke((void *)manager);
    createDarkExhaustSmoke(manager);
    resetPercussionTable(manager);
    return manager;
}

void *__dt__Q210JASDrumSet5TPercFv_802894F4(void *self, int shouldDelete) {
    /* Destroy the owned objects at offsets 0xA4 and 0xA0, then optionally free this object. */
    if (self != 0) {
        destroyEffect(*(int *)((char *)self + 0xA4));
        destroyEffect(*(int *)((char *)self + 0xA0));
        if (shouldDelete > 0)
            fn_80128668(self);
    }
    return self;
}

/* Forwarding thunk (bare tail call) to initPercussionTable: clears the 0xA0-byte emitter/percussion
   table and seeds each entry from its note track; used by the exhaust-smoke manager setup. */
int resetPercussionTable(int table) {
    return initPercussionTable(table);
}

extern float f_0_5, f_1_0, lbl_805642B0, lbl_805642C0, lbl_805642F0;
extern int sExhaustPipeOrder[];
extern void emitExhaustSmoke(void *, int, int, int);
/* Update one car's exhaust-smoke record (a 0x14-byte entry in the exhaust smoke manager, indexed by carIndex):
 * once the accumulator reaches 1.0, emit smoke each pass — during a burst (burst > 0.05) at the burst rate with
 * a decaying burst, otherwise cycling the pipe order table sExhaustPipeOrder to pick the track. */
int updateExhaustSmokeEffects(int exhaustSmokeMgr, int carIndex)
{
    struct ExhaustSmokeRecord {
        float accum;
        int index;
        int count;
        float burst;
        int lastPipe;
    };
    struct ExhaustSmokeRecord *record = (struct ExhaustSmokeRecord *)(exhaustSmokeMgr + carIndex * 0x14);

    if (record->count >= 1) {
        if (record->burst > 0.05f) {
            if (record->accum >= 1.0f) {
                emitExhaustSmoke((void *)exhaustSmokeMgr, *(int *)(exhaustSmokeMgr + 0xA4), carIndex, record->lastPipe);
                record->accum -= 1.0f;
            }
            record->accum += 0.25f * record->burst;
            record->burst *= 0.75f;
        } else {
            if (record->accum >= 1.0f) {
                record->index++;
                if ((unsigned int)record->index >= 8) {
                    record->index = 0;
                }
                emitExhaustSmoke((void *)exhaustSmokeMgr, *(int *)(exhaustSmokeMgr + 0xA0), carIndex, sExhaustPipeOrder[record->index] % record->count);
                record->accum -= 1.0f;
            }
            record->accum += 0.5f;
        }
    }
}

/* Initialize an 0xA0-byte table of 0x14-byte entries by clearing it and copying field 0x24 from each item returned by getNoteTrack() for getTrackCount() items. */
/* Clear the 0xA0-byte percussion table of 0x14-byte entries and seed each entry's count field from the note track at that index. */ int initPercussionTable(int table) {
    int index;
    int *entry = (int *)table;
    memset(entry, 0, 0xA0);
    for (index = 0; index < getTrackCount(); index++) {
        entry[2] = *(int *)((char *)getNoteTrack(index) + 0x24);
        entry += 5;
    }
}

#pragma push
#pragma scheduling invalid_target
/* Creates the truck's "light exhaust" smoke effect: fills a particle parameter
 * frame (0x80 particles, scale 0.2) with the bright smoke defaults and creates
 * the effect from the resource at lbl_80348B24, storing its handle in the
 * manager's first smoke slot (+0xA0). */
void createLightExhaustSmoke(void *smokeManager) {
    SmokeEffectArgs frame;
    clearEffectArgs((int *)&frame.sp20);
    frame.sp24 = 0x80;
    frame.sp28 = f_0_2;
    frame.sp2C = f_1_0;
    frame.sp20 = 0;
    frame.sp68 = f_0_5;
    frame.sp64 = 6;
    frame.sp14 = lbl_805642B0;
    frame.sp18 = lbl_805642B0;
    frame.sp1C = lbl_805642B0;
    frame.sp30 = lbl_805642B0;
    frame.sp34 = lbl_805642B0;
    frame.sp38 = lbl_805642B0;
    frame.sp8 = f_1_0;
    frame.spC = f_1_0;
    frame.sp10 = f_1_0;
    frame.sp3C = f_1_0;
    frame.sp40 = f_1_0;
    frame.sp44 = f_1_0;
    frame.sp48 = f_0_0;
    frame.sp50 = f_neg_0_1;
    frame.sp54 = f_1_0;
    frame.sp90 = lbl_805642F4;
    frame.sp88 = lbl_805642F4;
    frame.sp80 = lbl_805642F4;
    frame.sp94 = f_0_9;
    frame.sp8C = f_0_9;
    frame.sp84 = f_0_9;
    frame.sp78 = lbl_805642F8;
    frame.sp7C = lbl_805642B0;
    frame.sp70 = f_0_4;
    frame.sp74 = lbl_805642C8;
    *(int *)((char *)smokeManager + 0xa0) =
        ((int (*)(void *, void *, int))createParticleEffect)(
            &frame.sp20, (void *)&lbl_80348B24, smokeTexName);
}
#pragma pop
extern int clearEffectArgs(int *);
extern int createParticleEffect(int *, int *, int, int, float, float, float, float, float, float, float);
__declspec(section ".data") extern int lbl_80348B34;
extern int smokeTexName;
extern float f_1_5, f_0_5, f_1_0, f_neg_0_1;
extern float f_0_0, f_0_2, f_0_9, f_3_0, f_neg_0_15, f_0_8, f_neg_0_4, f_0_4, f_1_9, f_neg_0_5;
extern int sLightEngineSmokeName;
extern float lbl_805642B0, lbl_805642F8, lbl_805642FC, lbl_80564300;
#pragma scheduling invalid_target
int createDarkExhaustSmoke(int smokeManager) {
    /* Creates the truck's "dark exhaust" smoke effect: fills a particle parameter
     * frame (0x60 particles) with the dark smoke defaults, creates the effect from
     * the resource at lbl_80348B34, and stores its handle in the manager's second
     * smoke slot (+0xA4). */
    SmokeEffectArgs frame;
    clearEffectArgs((int *)&frame.sp20);
    frame.sp24 = 0x60;
    frame.sp28 = lbl_805642FC;
    frame.sp2C = f_1_0;
    frame.sp20 = 0;
    frame.sp68 = f_0_5;
    frame.sp64 = 6;
    frame.sp14 = lbl_805642B0;
    frame.sp18 = lbl_805642B0;
    frame.sp1C = lbl_805642B0;
    frame.sp30 = lbl_805642B0;
    frame.sp34 = lbl_805642B0;
    frame.sp38 = lbl_805642B0;
    frame.sp8 = f_1_0;
    frame.spC = f_1_0;
    frame.sp10 = f_1_0;
    frame.sp3C = f_1_0;
    frame.sp40 = f_1_0;
    frame.sp44 = f_1_0;
    frame.sp50 = f_neg_0_1;
    frame.sp54 = f_1_5;
    frame.sp8C = lbl_80564300;
    frame.sp94 = lbl_80564300;
    frame.sp84 = lbl_80564300;
    frame.sp90 = lbl_80564300;
    frame.sp88 = lbl_80564300;
    frame.sp80 = lbl_80564300;
    frame.sp78 = lbl_805642F8;
    frame.sp7C = lbl_805642B0;
    frame.sp70 = f_1_5;
    frame.sp74 = lbl_80564300;
    return *(int *)((char *)smokeManager + 0xa4) =
        ((int (*)(void *, void *, int))createParticleEffect)(
            &frame.sp20, (void *)&lbl_80348B34, smokeTexName);
}
#pragma push
#pragma scheduling reset
/* Emit exhaust smoke from `smokeEffect` for car `carIndex`, note `noteIndex`: combine the car
 * snapshot's vectors with the note's vectors (note[9..11] and note[3..5]) to form the spawn
 * position and the spread center (scaled by 1.75 = lbl_805642FC), then forward to the
 * particle emitter emitEffectEntryFullSpread. The declaration/statement order below is load-bearing for
 * the byte-for-byte match (see function notes); rename locals only, never reorder.
 * Called from updateExhaustSmokeEffects with the car's smoke effect ids. */
void emitExhaustSmoke(void *truck, int smokeEffect, int carIndex, int noteIndex) {
    extern void *GetCarSnapshot(int);
    extern int getNoteTrack(int);
    extern int getTrackNote(int, int);
    extern float lbl_805642FC;
    float pos[3];
    float basePos[3];
    float *snapshot;
    float *note;
    float basis6, basis7, basis8, spreadBasis6, spreadBasis7, spreadBasis8;

    snapshot = (float *)GetCarSnapshot(carIndex);
    note = (float *)getTrackNote(getNoteTrack(carIndex), noteIndex);
    if (pos == (float *)((char *)note + 0x24)) {
        float m3, x, m0, y, m4, m1, z, m6, m7, m2, m5, m8;
        m3 = snapshot[3];
        y = note[10];
        m4 = snapshot[4];
        m5 = snapshot[5];
        m0 = snapshot[0];
        x = note[9];
        m1 = snapshot[1];
        m2 = snapshot[2];
        m6 = snapshot[6];
        z = note[11];
        m7 = snapshot[7];
        m8 = snapshot[8];
        pos[0] = (z * m6) + ((x * m0) + (y * m3));
        pos[1] = (z * m7) + ((x * m1) + (y * m4));
        pos[2] = (z * m8) + ((x * m2) + (y * m5));
    } else {
        basis6 = snapshot[6];
        {
            float m6, m0, m3;
            m3 = snapshot[3];
            m0 = snapshot[0];
            m6 = basis6;
            pos[0] = (note[11] * m6) + ((note[9] * m0) + (note[10] * m3));
        }
        basis7 = snapshot[7];
        {
            float m7, m1, m4;
            m4 = snapshot[4];
            m1 = snapshot[1];
            m7 = basis7;
            pos[1] = (note[11] * m7) + ((note[9] * m1) + (note[10] * m4));
            if (1) {}
        }
        basis8 = snapshot[8];
        {
            float m8, m2, m5;
            m5 = snapshot[5];
            m2 = snapshot[2];
            m8 = basis8;
            pos[2] = (note[11] * m8) + ((note[9] * m2) + (note[10] * m5));
        }
    }
    pos[0] = pos[0] + snapshot[9];
    pos[1] = pos[1] + snapshot[10];
    pos[2] = pos[2] + snapshot[11];
    if (basePos == (float *)((char *)note + 0xC)) {
        float m3, x, m0, y, m4, m1, z, m6, m7, m2, m5, m8;
        m3 = snapshot[3];
        y = note[4];
        m4 = snapshot[4];
        m5 = snapshot[5];
        m0 = snapshot[0];
        x = note[3];
        m1 = snapshot[1];
        m2 = snapshot[2];
        m6 = snapshot[6];
        z = note[5];
        m7 = snapshot[7];
        m8 = snapshot[8];
        basePos[0] = (z * m6) + ((x * m0) + (y * m3));
        basePos[1] = (z * m7) + ((x * m1) + (y * m4));
        basePos[2] = (z * m8) + ((x * m2) + (y * m5));
    } else {
        spreadBasis6 = snapshot[6];
        {
            float m6, m0, m3;
            m3 = snapshot[3];
            m0 = snapshot[0];
            m6 = spreadBasis6;
            basePos[0] = (note[5] * m6) + ((note[3] * m0) + (note[4] * m3));
        }
        spreadBasis7 = snapshot[7];
        {
            float m7, m1, m4;
            m4 = snapshot[4];
            m1 = snapshot[1];
            m7 = spreadBasis7;
            basePos[1] = (note[5] * m7) + ((note[3] * m1) + (note[4] * m4));
            if (1) {}
        }
        spreadBasis8 = snapshot[8];
        {
            float m8, m2, m5;
            m5 = snapshot[5];
            m2 = snapshot[2];
            m8 = spreadBasis8;
            basePos[2] = (note[5] * m8) + ((note[3] * m2) + (note[4] * m5));
        }
    }
    basePos[0] = snapshot[13] + basePos[0] * lbl_805642FC;
    basePos[1] = snapshot[14] + basePos[1] * lbl_805642FC;
    basePos[2] = snapshot[15] + basePos[2] * lbl_805642FC;
    emitEffectEntryFullSpread(smokeEffect, (int)pos, (int)basePos);
}
#pragma pop
void createSmallFireSmoke(int *);
/* Constructs the "misc smoke man" object: creates its two smoke effects —
 * "small fire smoke" in the first slot (createSmallFireSmoke) and "large fire smoke" in
 * the second (createLargeFireSmoke) — then returns the object. */
/* Constructs the "misc smoke man" object: creates the "small fire smoke" effect into the first slot (createSmallFireSmoke) and "large fire smoke" into the second (createLargeFireSmoke), then returns the object. */ int initMiscSmokeMgr(int object) {
    createSmallFireSmoke((int *)object);
    createLargeFireSmoke(object);
    return object;
}

/* Destroy a PhysicsWorld-like object by releasing the two owned resources at
 * offsets 0x4 and 0x0, then optionally freeing the object storage. */
void *__dt__12PhysicsWorldFv_80289C20(void *object, int shouldDelete) {
    if (object != 0) {
        destroyEffect(*(int *)((char *)object + 4));
        destroyEffect(*(int *)object);
        if (shouldDelete > 0)
            fn_80128668(object);
    }
    return object;
}

extern char lbl_80348B44[];
extern float f_1_5;
extern float f_3_0;
extern float f_neg_0_15;
extern float lbl_805642B8;
extern float lbl_80564300;
extern float lbl_80564304;
extern float lbl_80564308;
/* Build the "small fire smoke" particle effect from a fixed argument block and store its handle at *arg0 (the first effect slot of a smoke-man object). */ void createSmallFireSmoke(int *effectSlot) {
    /* Create the "small fire smoke" effect and store its handle at *arg0.
     * The 0x8C-byte create-args block at frame.sp20 is cleared by clearEffectArgs
     * and filled here from fixed sdata2 constants (read through volatile so the
     * lfs order below is kept); createParticleEffect builds the effect from it, naming it
     * lbl_80348B44 and taking its texture from smokeTexName ("smoke.tex").
     * arg0 is the first of the two effect slots of the "misc smoke man" object
     * initMiscSmokeMgr creates (createLargeFireSmoke puts "large fire smoke" in the second). */
    SmokeEffectArgs frame;
    register float negPoint75;
    register float point75;
    register float two;
    register float point65;
    register float negPoint65;
    register float point1;
    register float zero;
    register float negPoint15;
    register float three;
    register float one;
    register float point35;
    register float half;
    register float point15;
    register float onePoint5;
    register int emitterCount;
    register int effectType;
    clearEffectArgs((int *)&frame.sp20);
    one = *(volatile float *)&f_1_0;         /* 1.0f */
    emitterCount = 0x60;
    point35 = *(volatile float *)&lbl_80564304;     /* 0.35f */
    effectType = 0;
    zero = *(volatile float *)&f_0_0;        /* 0.0f */
    point1 = *(volatile float *)&lbl_805642C8;      /* 0.1f */
    half = *(volatile float *)&f_0_5;        /* 0.5f */
    onePoint5 = *(volatile float *)&f_1_5;   /* 1.5f */
    point15 = *(volatile float *)&lbl_80564300;     /* 0.15f */
    three = *(volatile float *)&f_3_0;       /* 3.0f */
    negPoint15 = *(volatile float *)&f_neg_0_15;  /* -0.15f */
    negPoint65 = *(volatile float *)&lbl_80564308;  /* -0.65f */
    point65 = *(volatile float *)&lbl_805642B8;     /* 0.65f */
    two = *(volatile float *)&lbl_80564278;         /* 2.0f */
    point75 = *(volatile float *)&lbl_805642C0;     /* 0.75f */
    negPoint75 = *(volatile float *)&lbl_805642D8;  /* -0.75f */
    frame.sp24 = emitterCount;                      /* args+0x04: emitters */
    frame.sp28 = onePoint5;                         /* args+0x08: 1.0f/it -> effect+0xA0 */
    frame.sp2C = point15;
    frame.sp20 = effectType;                        /* args+0x00: effect type */
    frame.sp68 = half;
    frame.sp64 = 1;
    frame.sp14 = point35;
    frame.sp18 = point35;
    frame.sp1C = point35;
    frame.sp30 = point35;
    frame.sp34 = point35;
    frame.sp38 = point35;
    frame.sp8 = one;
    frame.spC = one;
    frame.sp10 = one;
    frame.sp3C = one;
    frame.sp40 = one;
    frame.sp44 = one;
    frame.sp48 = one;
    frame.sp4C = three;
    frame.sp50 = negPoint15;
    frame.sp54 = half;
    frame.sp90 = zero;
    frame.sp88 = zero;
    frame.sp80 = zero;
    frame.sp94 = point1;
    frame.sp8C = point1;
    frame.sp84 = point1;
    frame.sp78 = negPoint65;
    frame.sp7C = point65;
    frame.sp70 = two;
    frame.sp74 = point75;
    frame.sp98 = negPoint75;
    frame.sp9C = one;
    *effectSlot = ((int (*)(int *, const char *, int))createParticleEffect)(
        (int *)&frame.sp20, lbl_80348B44 /* "small fire smoke" */, smokeTexName /* "smoke.tex" */);
}

extern char lbl_80348B58[];
extern float f_3_0, f_neg_0_15, lbl_805642B8, lbl_805642D8;
extern float lbl_80564308, lbl_8056430C, lbl_80564310;
int createLargeFireSmoke(void *effectSlot) {
    /* Create the "large fire smoke" effect (name lbl_80348B58) and store its handle in the
     * second slot (+4) of the "misc smoke man" object built by initMiscSmokeMgr. The 0x8C-byte
     * nw4r::ef create-args block at frame.sp20 is cleared by clearEffectArgs, then filled here
     * from fixed sdata2 constants (read through volatile to keep the lfs order); createParticleEffect
     * builds the effect from it using the "smoke.tex" texture named by smokeTexName.
     * The sibling createSmallFireSmoke fills the first slot with the small fire smoke effect. */
    SmokeEffectArgs frame;
    register float negPoint75;
    register float four;
    register float point65;
    register float negPoint65;
    register float zero;
    register float point25;
    register float negPoint15;
    register float three;
    register float one;
    register float half;
    register float point1;
    register float twoPoint75;
    register int emitterCount;
    register int effectType;
    clearEffectArgs((int *)&frame.sp20);
    one = *(volatile float *)&f_1_0;       /* 1.0f */
    emitterCount = 0x80;
    half = *(volatile float *)&f_0_5;      /* 0.5f */
    effectType = 0;
    point1 = *(volatile float *)&lbl_805642C8;    /* 0.1f */
    zero = *(volatile float *)&f_0_0;      /* 0.0f */
    three = *(volatile float *)&f_3_0;     /* 3.0f */
    twoPoint75 = *(volatile float *)&lbl_8056430C;/* 2.75f */
    negPoint15 = *(volatile float *)&f_neg_0_15;/* -0.15f */
    point25 = *(volatile float *)&lbl_805642B0;   /* 0.25f */
    negPoint65 = *(volatile float *)&lbl_80564308;/* -0.65f */
    point65 = *(volatile float *)&lbl_805642B8;   /* 0.65f */
    four = *(volatile float *)&lbl_80564310;      /* 4.0f */
    negPoint75 = *(volatile float *)&lbl_805642D8;/* -0.75f */
    frame.sp24 = emitterCount;
    frame.sp28 = twoPoint75;
    frame.sp2C = point1;
    frame.sp20 = effectType;
    frame.sp68 = half;
    frame.sp64 = 1;
    frame.sp14 = half;
    frame.sp18 = half;
    frame.sp1C = half;
    frame.sp30 = half;
    frame.sp34 = half;
    frame.sp38 = half;
    frame.sp8 = one;
    frame.spC = one;
    frame.sp10 = one;
    frame.sp3C = one;
    frame.sp40 = one;
    frame.sp44 = one;
    frame.sp48 = one;
    frame.sp4C = three;
    frame.sp50 = negPoint15;
    frame.sp54 = point25;
    frame.sp90 = zero;
    frame.sp88 = zero;
    frame.sp80 = zero;
    frame.sp94 = point1;
    frame.sp8C = point1;
    frame.sp84 = point1;
    frame.sp78 = negPoint65;
    frame.sp7C = point65;
    frame.sp70 = four;
    frame.sp74 = three;
    frame.sp98 = negPoint75;
    frame.sp9C = one;
    *(int *)((char *)effectSlot + 4) = ((int (*)(int *, const char *, int))createParticleEffect)(
        (int *)&frame.sp20, lbl_80348B58 /* "large fire smoke" */, smokeTexName /* "smoke.tex" */);
}

extern int buildRadiatorSmokeTracks(int);
/* Initialize the radiator-smoke manager: create the effect, build the track table, reset smoke states, return the manager. */ int initRadiatorSmokeMgr(int smokeMgr) {
    /* Construct the "radiator smoke man" initSmokeSystems allocates 8 bytes for (its
     * name is the string at lbl_80348A90+0x44).  createRadiatorSmoke creates the
     * radiator smoke effect and keeps its handle at +4 - it is written to take
     * no argument but still builds it for the manager left in r3; buildRadiatorSmokeTracks
     * allocates the per-track table of emitter positions kept at +0; and
     * resetSmokeObjects clears the +0x64 field of every entry of that table.
     * destroySmokeEffectObject is the matching destructor. */
    createRadiatorSmoke();
    buildRadiatorSmokeTracks(smokeMgr);
    resetSmokeObjects(smokeMgr);
    return smokeMgr;
}

/* Destroy a two-field object: free its buffer (stored as ptr+0x10), tear down the sub-object at +4, and optionally delete self. */
/* Destroy the smoke-effect object: free its buffer, tear down its effect, optionally delete self. */ void *destroySmokeEffectObject(void *obj, int deleteFlag) {
    if (obj != 0) {
        int temp = *(int *)obj;
        if (temp != 0)
            freeNewArrayBlock(temp - 0x10);
        *(int *)obj = 0;
        destroyEffect(*(int *)((char *)obj + 4));
        if (deleteFlag > 0)
            fn_80128668(obj);
    }
    return obj;
}

#pragma push
#pragma scheduling invalid_target
/* Clears the smoke-state field at +0x64 of every 0x68-byte object in the object pool (count from getTrackCount), used by the smoke systems at init. */ int resetSmokeObjects(int arg0) {
    /* Clears field 0x64 in each 0x68-byte entry of the table pointed to by
     * arg0, for the number of entries returned by getTrackCount(). */
    int offset = 0;
    int i = 0;
    while (i < getTrackCount()) {
        i++;
        *(int *)((char *)*(int *)arg0 + offset + 0x64) = 0;
        offset += 0x68;
    }
}
#pragma scheduling invalid_target
/* For one radiator-smoke track: while state 3 and no slot is active, pick a random 0x18-byte work slot and emit smoke from it (transformed by the car snapshot); leaving state 3 releases the active slot. */ void updateRadiatorSmokeTrack(int **smokeMan, int trackIndex, int state) {
    /* For one radiator-smoke track: state 3 picks/reuses a 0x18-byte work slot and transforms it to emit smoke; other states release the slot. */
    char *track = (char *)*smokeMan + trackIndex * 0x68;
    int slotCount;
    if (state == 3 && *(void **)(track + 0x64) == 0 &&
        (slotCount = *(int *)(track + 0x60)) > 0) {
        int slotIndex = ((int (*)(int))randomIntBelow)(slotCount);
        *(void **)(track + 0x64) = track + slotIndex * 0x18;
        emitRadiatorSmokeTrack((int *)smokeMan, trackIndex);
    } else if (state != 3 && *(void **)(track + 0x64) != 0) {
        *(void **)(track + 0x64) = 0;
    } else if (*(void **)(track + 0x64) != 0) {
        emitRadiatorSmokeTrack((int *)smokeMan, trackIndex);
    }
}
#pragma scheduling on
/* Creates the "radiator smoke" effect: fills a cleared nw4r::ef create-arg
 * block (frame.sp20, 0x8C bytes; see initEffectFromArgs, which copies it into the new
 * effect) with this effect's parameters and lets createParticleEffect allocate the
 * effect from smoke.tex (smokeTexName) and link it; the handle goes in slot+4.
 */
int createRadiatorSmoke(int smokeSlot) {
    fn_80289394Frame args;
    register float point25;
    register float twoPoint5;
    register float negHalf;
    register float point85;
    register float point15;
    register float onePoint05;
    register float negPoint05;
    register float five;
    register float zero;
    register float one;
    register float point6;
    register float point8;
    register float half;
    register float point4;
    register float onePoint7;
    register int emitterCount;
    register int variantId;

    clearEffectArgs((int *)&args.sp20);
    one = *(volatile float *)&f_1_0;
    emitterCount = 0x80;
    point8 = *(volatile float *)&f_0_8;
    point15 = *(volatile float *)&lbl_80564300;
    point85 = *(volatile float *)&lbl_80564324;
    variantId = 6;
    half = *(volatile float *)&f_0_5;
    point6 = *(volatile float *)&lbl_80564314;
    negHalf = *(volatile float *)&f_neg_0_5;
    onePoint7 = *(volatile float *)&lbl_805642D4;
    point4 = *(volatile float *)&f_0_4;
    zero = *(volatile float *)&f_0_0;
    five = *(volatile float *)&lbl_80564318;
    negPoint05 = *(volatile float *)&lbl_8056431C;
    onePoint05 = *(volatile float *)&lbl_80564320;
    twoPoint5 = *(volatile float *)&lbl_805642C4;
    point25 = *(volatile float *)&lbl_805642B0;
    args.sp24 = emitterCount;
    args.sp28 = onePoint7;
    args.sp2C = point4;
    args.sp20 = 2;
    args.sp68 = half;
    args.sp64 = variantId;
    args.sp14 = point8;
    args.sp18 = point6;
    args.sp1C = point8;
    args.sp30 = point8;
    args.sp34 = point6;
    args.sp38 = point8;
    args.sp8 = one;
    args.spC = one;
    args.sp10 = one;
    args.sp3C = one;
    args.sp40 = one;
    args.sp44 = one;
    args.sp48 = zero;
    args.sp4C = five;
    args.sp50 = negPoint05;
    args.sp54 = onePoint05;
    args.sp90 = point15;
    args.sp88 = point15;
    args.sp80 = point15;
    args.sp94 = point85;
    args.sp8C = point85;
    args.sp84 = point85;
    args.sp78 = negHalf;
    args.sp7C = half;
    args.sp70 = twoPoint5;
    args.sp74 = point25;
    args.sp98 = negHalf;
    args.sp9C = one;
    *(int *)((char *)smokeSlot + 4) =
        ((int (*)(int *, const char *, int))createParticleEffect)(
            (int *)&args.sp20, sRadiatorSmokeName, smokeTexName);
}

#pragma scheduling on
#pragma pop
extern int getNoteTrack(int);
extern int sceneObjectMatchesName(void *slot, const char *name);
extern void *getSceneObjectByName(int slot, const char *name);
extern void *operatorNewArray(int, void *, int);
extern void *constructNewArray(int, void (*)(void), int, int, int);
extern void noopSmokeCarTabRowCtor(void);
extern char lbl_80348B7C[] /* "smoke car tab" */, lbl_80348B8C[] /* "radiator" */;
extern int lbl_8055C88C /* "arm" */, lbl_8055C890 /* "count" */, lbl_8055C898 /* "dir" */;
/* The table's rows are allocated as one block with a header (element size at +0
 * and count at +4 of it) and an empty element constructor, that is as C++
 * `new("smoke car tab") RadiatorSmokeTrack[count]`: operatorNewArray takes the raw
 * bytes (0x10 header + count rows) and constructNewArray (runtime/array) runs the
 * constructor over the rows and returns the first one. */
static inline void *fn_8028A1A4_newArray(int count) {
    return constructNewArray((int)operatorNewArray(count * 0x68 + 0x10, lbl_80348B7C, count * 0x68),
                       noopSmokeCarTabRowCtor, 0, 0x68, count);
}
#pragma cplusplus on
typedef struct Vec3 { float x, y, z; } Vec3;

/* One of the track's named scene objects.  sceneObjectMatchesName asks the object in a
 * car-effect slot whether it answers to a name (its second virtual) and
 * getSceneObjectByName fetches it through the first; the object also answers for its
 * attributes by name.  The first virtual sits at vtable +0x08, so the two
 * methods used here are the 6th declared (+0x1C) and the 23rd (+0x60). */
struct SceneObject {
    virtual void v0() = 0; /* +0x08: getSceneObjectByName's lookup by name */
    virtual void v1() = 0;
    virtual void v2() = 0; /* +0x10: sceneObjectMatchesName's name check */
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual int intAttribute(const char *name) = 0; /* +0x1C */
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0;
    virtual struct SceneItem *child(int index) = 0; /* +0x60 */
};

/* One of a scene object's children (here: one radiator smoke nozzle); value()
 * reads one of its vectors by name.  First virtual at +0x08 again, so value()
 * is the 12th declared (+0x34) and returns its Vec3 through a hidden pointer. */
struct SceneItem {
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0;
    virtual Vec3 vec3Attribute(const char *name) = 0; /* +0x34 */
};

/* One radiator smoke nozzle: where its arm sits and which way it points. */
typedef struct RadiatorArm {
    Vec3 arm; /* read from the child's "arm" attribute */
    Vec3 dir; /* read from the child's "dir" attribute */
} RadiatorArm;

/* One row of the "smoke car tab" table, per car-effect slot: the truck's
 * radiator nozzles, how many there are, and the nozzle currently emitting
 * (resetSmokeObjects clears that field, updateRadiatorSmokeTrack hands out one of the arms). */
typedef struct RadiatorSmokeTrack {
    RadiatorArm arms[4];    /* +0x00 */
    int armCount;           /* +0x60 */
    RadiatorArm *activeArm; /* +0x64 */
} RadiatorSmokeTrack;

/* Object and attribute names the table is read with (strings in .data/.sdata). */
#define kNameRadiator ((const char *)lbl_80348B8C)
#define kAttrCount    ((const char *)&lbl_8055C890)
#define kAttrArm      ((const char *)&lbl_8055C88C)
#define kAttrDir      ((const char *)&lbl_8055C898)
#pragma push
#pragma scheduling invalid_target
/* Build the radiator smoke-track table: for each car-effect slot, copy the radiator object's nozzle count and each nozzle's "arm" position and "dir" direction into a row; non-radiator slots get an empty row. */
int buildRadiatorSmokeTracks(int smokeMan) {
    RadiatorArm *cursor;
    int i;
    RadiatorSmokeTrack *track;
    SceneObject *radiator;
    int j;
    SceneItem *nozzle;

    *(void **)smokeMan = fn_8028A1A4_newArray(getTrackCount());
    for (i = 0; i < getTrackCount(); i++) {
        cursor = (RadiatorArm *)getNoteTrack(i); /* the i-th car-effect slot */
        track = (RadiatorSmokeTrack *)((char *)*(void **)smokeMan + i * 0x68);
        if (sceneObjectMatchesName(cursor, kNameRadiator)) {
            radiator = (SceneObject *)getSceneObjectByName((int)cursor, kNameRadiator);
            track->armCount = radiator->intAttribute(kAttrCount);
            cursor = (RadiatorArm *)track; /* same register: now the arm cursor */
            for (j = 0; j < track->armCount; j++, cursor++) {
                nozzle = radiator->child(j);
                const Vec3 &armPos = nozzle->vec3Attribute(kAttrArm);
                cursor->arm.x = armPos.x;
                cursor->arm.y = armPos.y;
                cursor->arm.z = armPos.z;
                const Vec3 &armDir = nozzle->vec3Attribute(kAttrDir);
                cursor->dir.x = armDir.x;
                cursor->dir.y = armDir.y;
                cursor->dir.z = armDir.z;
            }
        } else {
            track->armCount = 0;
        }
    }
}
#pragma scheduling on
#pragma pop
#pragma cplusplus off
#undef kNameRadiator
#undef kAttrCount
#undef kAttrArm
#undef kAttrDir

/* Empty element constructor for the array of 0x68-byte "smoke car tab" rows
 * built by fn_8028A1A4_newArray (constructNewArray); the rows need no setup. */
/* Empty element constructor for the array of smoke car tab rows built by buildRadiatorSmokeTracks. */ void noopSmokeCarTabRowCtor(void) {}

extern float lbl_805642B4;
extern void *GetCarSnapshot(int);
#pragma push
#pragma opt_common_subs off
int emitRadiatorSmokeTrack(int *arg0, int arg1)
{
  float sp14[3];
  float sp8[3];
  float *mat = (float *) GetCarSnapshot(arg1);
  float *vec = *((float **) (((*((char **) arg0)) + (arg1 * 0x68)) + 0x64));
  if (sp14 == vec)
  {
    float m3;
    float x;
    float m0;
    float y;
    float m4;
    float m1;
    float z;
    float m6;
    float m7;
    float m2;
    float m5;
    float m8;
    m3 = mat[3];
    y = vec[1];
    m4 = mat[4];
    m0 = mat[0];
    m5 = mat[5];
    x = vec[0];
    m1 = mat[1];
    m2 = mat[2];
    m6 = mat[6];
    z = vec[2];
    m7 = mat[7];
    m8 = mat[8];
    sp14[0] = (z * m6) + ((x * m0) + (y * m3));
    sp14[1] = (z * m7) + ((x * m1) + (y * m4));
    sp14[2] = (z * m8) + ((x * m2) + (y * m5));
  }
  else
  {
    {
      float nv6 = mat[6];
      float m6;
      float m0;
      float m3;
      m3 = mat[3];
      m0 = mat[0];
      m6 = nv6;
      sp14[0] = (vec[2] * m6) + ((vec[0] * m0) + (vec[1] * m3));
    }
    {
      float nv7 = mat[7];
      float m7;
      float m1;
      float m4;
      m4 = mat[4];
      m1 = mat[1];
      m7 = nv7;
      sp14[1] = (vec[2] * m7) + ((vec[0] * m1) + (vec[1] * m4));
    }
    {
      float nv8 = mat[8];
      float m8;
      float m2;
      float m5;
      m5 = mat[5];
      m2 = mat[2];
      m8 = nv8;
      sp14[2] = (vec[2] * m8) + ((vec[0] * m2) + (vec[1] * m5));
    }
  }
  {
    float s2;
    float s1;
    float s0;
    float t2;
    float t1;
    float t0;
    float o2;
    float o1;
    float o0;
    o0 = sp14[0];
    t0 = mat[9];
    s0 = o0 + t0;
    sp14[0] = s0;
    o1 = sp14[1];
    t1 = mat[10];
    s1 = o1 + t1;
    sp14[1] = s1;
    o2 = sp14[2];
    t2 = mat[11];
    s2 = o2 + t2;
    sp14[2] = s2;
  }
  sp8[0] = vec[3] * lbl_805642B4;
  sp8[2] = vec[5] * lbl_805642B4;
  sp8[1] = vec[4] * lbl_805642B4;
  {
    volatile float *p = sp8;
    if (p == ((volatile float *) sp8))
    {
      float m3;
      float y;
      float m4;
      float m0;
      float m5;
      float x;
      float m1;
      float m2;
      float m6;
      float z;
      float m7;
      float m8;
      m3 = mat[3];
      y = sp8[1];
      m4 = mat[4];
      m0 = mat[0];
      m5 = mat[5];
      x = sp8[0];
      m1 = mat[1];
      m2 = mat[2];
      m6 = mat[6];
      z = sp8[2];
      m7 = mat[7];
      m8 = mat[8];
      sp8[0] = (z * m6) + ((x * m0) + (y * m3));
      sp8[1] = (z * m7) + ((x * m1) + (y * m4));
      sp8[2] = (z * m8) + ((x * m2) + (y * m5));
    }
    else
    {
      sp8[0] = (sp8[2] * mat[6]) + ((sp8[1] * mat[3]) + (sp8[0] * mat[0]));
      sp8[1] = (sp8[2] * mat[7]) + ((sp8[0] * mat[1]) + (sp8[1] * mat[4]));
      sp8[2] = (sp8[2] * mat[8]) + ((sp8[1] * mat[5]) + (sp8[0] * mat[2]));
    }
  }
  {
    float s2;
    float s1;
    float s0;
    float t2;
    float t1;
    float t0;
    float o2;
    float o1;
    float o0;
    o0 = sp8[0];
    t0 = mat[13];
    s0 = o0 + t0;
    sp8[0] = s0;
    o1 = sp8[1];
    t1 = mat[14];
    s1 = o1 + t1;
    sp8[1] = s1;
    o2 = sp8[2];
    t2 = mat[15];
    s2 = o2 + t2;
    sp8[2] = s2;
  }
  emitEffectEntryFullSpread(arg0[1], (int) sp14, (int) sp8);
}
#pragma pop
