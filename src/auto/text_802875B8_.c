// Code of main that had no source file yet: decomp.wtf gave it this one.
extern void loadCarEffectItems(void *, int, int);
extern int isResourceRegistered(const char *);
extern int getValueFile(const char *);
extern int sprintf(char *, const char *, ...);
extern const char kCarEffectPathFormat[];
extern const char sExhaustNameFormatAlt[];
extern const char sExhaustNameFormat[];
// split_file divides it into the game's real files (file_status shows its range).

extern void setRandomSeed(void *);
extern signed char gTwoPlayerMode;
extern unsigned int nextRandom(void);
extern void shutdownStuntCarEffects(void);
extern void shutdownEffectSystem(void);
extern void shutdownCarMarkerText(void);
extern void releaseLensFlareSystem(void);
extern void shutdownWeatherResources(void);
extern void releaseDecalDisplay(void);
extern void shutdownChainLinkFence(void);
extern void noopRotationAxesShutdown(void);
extern void releaseLineTexture(void);
extern void destroyWaterSubsystems(void);
extern void emptySubsystemShutdown(void);
extern void destroyRaceEffects(void);
extern void shutdownTruckEffectTextures(void);
extern void shutdownSkidSystem(void);
extern void shutdownEffectResources(void);
extern void shutdownTerrainTrailHandlers(void);
extern void shutdownSmokeSystems(void);
extern void releaseAllModelGroups(void);
extern void destroyCarEffectTable(void);
extern void destroyCarSnapshotPool(void);
extern void fn_802A86A4(void);
extern void resetPrimaryEmitterPlayback(void);
extern void updateEffectSubsystems(void);
extern void resetEffectSystems(void);
extern void resetSkidSystemIfActive(void);
extern void deactivateAllFlareEffects(void);
extern void noopTruckEffectsInitHook(void);
extern void noopTrackEffectsResetHook(void);
extern void updateTrackEffectsAndClearScreenRects(void);
extern void resetAllChunkSystems(void);
extern void resetTerrainTrailHandlers(void);
extern void resetWeatherSystems(void);
extern void noopEffectSystemInitHook(void);
extern void initCarEffectEntries(void);
extern void resetZoneLiteDisplay(void);
extern void CarSnapshotPool_rebuild(void);
extern void *randomState;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned char u8;
typedef float f32;
extern void emptySubsystemInitStub(void);
extern void sortCarsByPlayerDistance(void);
extern void runCarCallbacks(void);
extern const f32 sDistanceSortScale;
extern f32 sUiGroupTimeoutSecondsCopy;
extern f32 randomMaxFloat;
#define RNG_SCALE randomMaxFloat /* 0x1FFFF: normalises a 17-bit RNG sample to [0,1] */
#define RNG_SCALE randomMaxFloat /* 0x1FFFF: normalises a 17-bit RNG sample to [0,1] */
extern double lbl_80564258;
extern u8 sCarSnapshotPool[12];
extern s32 lbl_804B31E0[];
extern s32 gCarCallbackCount;
extern f32 getActiveTimeSeconds(void);
extern s32 showActiveWindowGroup(s32);
extern s32 gCarEffectTable;
extern s32 gCarEffectIdTable[];
extern s32 getRenderObjectModel(s32);
extern s32 findMRJTItemValue(void *archiveCtx, const char *name, void **outValue);
/* One 0x28-byte per-car effect table entry: value-file handle, the 8 cached
 * effect item values, and how many of them were found. */
typedef struct {
    s32 handle;
    s32 items[8];
    s32 count;
} CarEffectItems;
extern s32 freeArrayWithCallback(s32, void *(*)(void *, s32));
extern void *destroyCarEffectEntry(void *, s32);
extern void Abend_Panic(const char *, ...);
extern const char sModelNoFeatureMsg[];
#pragma cplusplus on
/* Integer 3D vector handed back by a model's effect features. */
struct Vec3i {
    s32 x, y, z;
    Vec3i() {}
};
#pragma cplusplus reset
extern s32 getPlayerSlotState(s32);
extern void emptyGameInitStub(void);
extern void initCarSnapshotPool(s32);
extern void initCarEffectTable(void);
extern void fn_802A81F0(void);
extern void initSmokeSystems(void);
extern void initTerrainTrailHandlers(void);
extern void initEffectResources(void);
extern void initSkidSystem(void);
extern void initTruckLights(void);
extern void createRaceEffects(void);
extern void initWaterSubsystems(void);
extern void loadLineTexture(void);
extern void randomizeRotationAxes(void);
extern void initChainLinkFence(void);
extern void fn_802A1290(void);
extern void initWeatherResources(void);
extern void initLensFlareSystem(void);
extern void loadCarMarkerResources(void);
extern void initEffectSystem(void);
extern void initStuntCarEffects(void);
extern void commitPrimaryEmitterList(void);
typedef struct Obj { void **vtable; } Obj;
/* Zero the 3-word object header and free the object (MemFreeRing id 3) when shouldDelete is set. */ void* resetAndFreeObject(void* object, s32 shouldDelete) {
    /* Clears a 3-word object header and frees it when requested (global destructor). */
    if (object != 0) {
        if (object != 0) {
            *(s32 *)object = 0;
            *((s32 *)object + 1) = 0;
            *((s32 *)object + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(object);
    }
    return object;
}

/* Resets the three 32-bit fields of a container to zero and, when shouldFree
 * is positive, frees the container itself. */
/* Zero the 3-word object header and free the object (MemFreeRing id 3) when shouldDelete is set (global destructor, second copy). */ void *resetAndFreeObjectCopy(void *object, s32 shouldDelete) {
    if (object != 0) {
        if (object != 0) {
            *(s32 *)object = 0;
            *((s32 *)object + 1) = 0;
            *((s32 *)object + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(object);
    }
    return object;
}

/* Deleting-destructor helper: free the object with operator delete when deleteFlag is set, then return it. */
s32 safeDeleteObject20(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668((void *)object);
    }
    return object;
}

/* Restart a timed UI group (copy): store the current time as its start time (+0x18), clear the expired flag (+0x1C) and hide window group 0x1D. */ void resetTimedUiGroupCopy(void *controller) {
    /* Store the current timer/progress value at +0x18, clear the byte flag at +0x1C, and hide UI group 0x1D. */
    *(f32 *)((u8 *)controller + 0x18) = getActiveTimeSeconds();
    *((u8 *)controller + 0x1C) = 0;
    hideActiveWindowGroup(0x1D);
}

/* Expiry tick of the timed UI-group controller (second copy): mark the group expired (+0x1C) once the start time at +0x18 is older than the 1.5 s limit, then show window group 0x1D while it is expired. */ void tickTimedUiGroupCopy(void *controller) {
#define startTime field_18
#define expired field_1C
    /* Mark this timer expired once the elapsed time exceeds the 1.5s threshold, then stop the associated sound. */
    typedef struct {
        u8 _pad[0x18];
        f32 field_18;
        u8 field_1C;
    } TimerObj;
    f32 beginTime;
    f32 now;
    now = getActiveTimeSeconds();
    beginTime = ((TimerObj *)controller)->startTime;
    if ((now < beginTime) || ((now - beginTime) > sUiGroupTimeoutSecondsCopy)) {
        ((TimerObj *)controller)->expired = 1;
    }
    if (((TimerObj *)controller)->expired != 0) {
        showActiveWindowGroup(0x1D);
    }
#undef startTime
#undef expired
}

/* Return nonzero while this timed UI group's expired flag (+0x1C) is clear (it has not expired); tickTimedUiGroupCopy sets that flag when the start time at +0x18 runs out. */ s32 isTimedUiGroupRunningCopy(void *group) {
#define expired field_1C
    /* Returns nonzero while this timer's expired flag at +0x1C is clear (timer still running). */
    typedef struct {
        u8 _pad[0x18];
        f32 field_18;
        u8 field_1C;
    } TimerObj;
    return ((TimerObj *)group)->expired == 0;
#undef expired
}

/* Callback wrapper: forward to handleTallyPanelControl with the pointer backed up to its enclosing structure (userData - 4). */
/* Callback wrapper: forward to handleTallyPanelControl with the pointer backed up to its enclosing structure (userData - 4). */ void tallyPanelControlThunk(int panelPtr) { handleTallyPanelControl(panelPtr - 4); }

/* Callback wrapper: forward to updateEbiEntryPanel with the pointer backed up to its enclosing structure (userData - 4). */
/* Callback thunk: call updateEbiEntryPanel on the enclosing panel (userData points 4 bytes into it). */ void updateEbiEntryPanelThunk(int panelPtr) { updateEbiEntryPanel(panelPtr - 4); }

/* Callback wrapper: forward to startScoreUpTally with the pointer backed up to its enclosing structure (userData - 4). */
/* Callback wrapper: forward to startScoreUpTally with the pointer backed up to its enclosing structure (userData - 4). */ void startScoreUpTallyThunk(int panelPtr) { startScoreUpTally(panelPtr - 4); }

/* Callback wrapper: forward to destroyUiListState with the pointer backed up to its enclosing structure (userData - 4). */
/* Callback wrapper: forward to destroyUiListState with the pointer backed up to its enclosing structure (userData - 4). */ void destroyUiListStateThunk(int panelPtr) { destroyUiListState(panelPtr - 4); }

/* Empty placeholder step: called first in initGameSubsystems, it has no work to do in this build. */
void emptyGameInitStub(void) {
}

/* Scene setup: (re)initialize the per-world transient subsystems - the counterpart of
 * teardownTransientWorldSystems. Clears the car callback list, resets the value-file
 * object list and the emitter slots, empties the chunk cache, sets up the static
 * shadows for this scene and resets the animation state. */
void initTransientWorldSystems(s32 scene) {
    gCarCallbackCount = 0;
    resetValueFileObjectList();  /* value-file object list back to "uninitialized" */
    initEffectEmitterLists();           /* clear the current emitter and its slot state */
    clearChunkCache();
    initStaticShadows(scene);
    emptyInitStub();         /* placeholder steps: no work in this build */
    emptySubsystemInit();
    initAnimationState();
}

/* Clears the transient per-world state of the effect, shadow, render and object-list
 * subsystems (counterpart to the setup in initTransientWorldSystems); called during teardown. */
/* Clears the transient per-world state of the anim-viewer, static-shadow, chunk-cache, effect-list and value-file subsystems; teardown counterpart of initTransientWorldSystems. */ void teardownTransientWorldSystems(void) {
    clearAnimViewerTable();
    teardownStaticShadows();
    emptyGlobalChunkCache();
    resetEmitterListCaches();
    releaseTrackedValueFiles();
}

#pragma push
#pragma scheduling invalid_target
void initGameSubsystems(s32 initOptions) {
#pragma scheduling invalid_target
    /* Bring up every game subsystem in order, cache whether this is a
     * two-player session (more than one player slot), then reset the RNG seed. */
    s32 slotState;
    ((void (*)(void))emptyGameInitStub)();
    initCarSnapshotPool(initOptions);
    initCarEffectTable();
    fn_802A81F0();
    initSmokeSystems();
    initTerrainTrailHandlers();
    initEffectResources();
    initSkidSystem();
    initTruckLights();
    createRaceEffects();
    initWaterSubsystems();
    loadLineTexture();
    randomizeRotationAxes();
    initChainLinkFence();
    fn_802A1290();
    initWeatherResources();
    initLensFlareSystem();
    loadCarMarkerResources();
    initEffectSystem();
    initStuntCarEffects();
    commitPrimaryEmitterList();
    slotState = getPlayerSlotState(0);
    gTwoPlayerMode = (slotState > 1);
    setRandomSeed(0);
}
#pragma pop
/* Shut down all game subsystems in order during world teardown. */ void shutdownGameSubsystems(void) {
    /* Shut down all game subsystems in order during teardown (counterpart to the init sequences
       in resetAllEffectSystems/startupGameSubsystems). */
    shutdownStuntCarEffects();
    shutdownEffectSystem();
    shutdownCarMarkerText();
    releaseLensFlareSystem();
    shutdownWeatherResources();
    releaseDecalDisplay();
    shutdownChainLinkFence();
    noopRotationAxesShutdown();
    releaseLineTexture();
    destroyWaterSubsystems();
    emptySubsystemShutdown();
    destroyRaceEffects();
    shutdownTruckEffectTextures();
    shutdownSkidSystem();
    shutdownEffectResources();
    shutdownTerrainTrailHandlers();
    shutdownSmokeSystems();
    releaseAllModelGroups();
    destroyCarEffectTable();
    destroyCarSnapshotPool();
}

// Initializes game subsystems in sequence (counterpart to shutdown in shutdownGameSubsystems),
// then passes 0 to setRandomSeed.
/* Reset every effect/track subsystem in the order initGameSubsystems brought them up (the reverse of shutdownGameSubsystems), then reseed the RNG; called from the per-frame subsystem reset. */ void resetAllEffectSystems(void) {
    fn_802A86A4();
    resetPrimaryEmitterPlayback();
    updateEffectSubsystems();
    resetEffectSystems();
    resetSkidSystemIfActive();
    deactivateAllFlareEffects();
    noopTruckEffectsInitHook();
    noopTrackEffectsResetHook();
    updateTrackEffectsAndClearScreenRects();
    resetAllChunkSystems();
    resetTerrainTrailHandlers();
    resetWeatherSystems();
    noopEffectSystemInitHook();
    initCarEffectEntries();
    resetZoneLiteDisplay();
    setRandomSeed(0);
}

extern s32 getPlayerSlotState(s32);
extern void emptyGameInitStub(void);
extern void initCarSnapshotPool(s32);
extern void initCarEffectTable(void);
extern void fn_802A81F0(void);
extern void initSmokeSystems(void);
extern void initTerrainTrailHandlers(void);
extern void initEffectResources(void);
extern void initSkidSystem(void);
extern void initTruckLights(void);
extern void createRaceEffects(void);
extern void initWaterSubsystems(void);
extern void loadLineTexture(void);
extern void randomizeRotationAxes(void);
extern void initChainLinkFence(void);
extern void fn_802A1290(void);
extern void initWeatherResources(void);
extern void initLensFlareSystem(void);
extern void loadCarMarkerResources(void);
extern void initEffectSystem(void);
extern void initStuntCarEffects(void);
extern void commitPrimaryEmitterList(void);
extern void setRandomSeed(void *);
extern signed char gTwoPlayerMode;
extern void shutdownStuntCarEffects(void);
extern void shutdownEffectSystem(void);
extern void shutdownCarMarkerText(void);
extern void releaseLensFlareSystem(void);
extern void shutdownWeatherResources(void);
extern void releaseDecalDisplay(void);
extern void shutdownChainLinkFence(void);
extern void noopRotationAxesShutdown(void);
extern void releaseLineTexture(void);
extern void destroyWaterSubsystems(void);
extern void emptySubsystemShutdown(void);
extern void destroyRaceEffects(void);
extern void shutdownTruckEffectTextures(void);
extern void shutdownSkidSystem(void);
extern void shutdownEffectResources(void);
extern void shutdownTerrainTrailHandlers(void);
extern void shutdownSmokeSystems(void);
extern void releaseAllModelGroups(void);
extern void destroyCarEffectTable(void);
extern void destroyCarSnapshotPool(void);
extern void fn_802A86A4(void);
extern void resetPrimaryEmitterPlayback(void);
extern void updateEffectSubsystems(void);
extern void resetEffectSystems(void);
extern void resetSkidSystemIfActive(void);
extern void deactivateAllFlareEffects(void);
extern void noopTruckEffectsInitHook(void);
extern void noopTrackEffectsResetHook(void);
extern void updateTrackEffectsAndClearScreenRects(void);
extern void resetAllChunkSystems(void);
extern void resetTerrainTrailHandlers(void);
extern void resetWeatherSystems(void);
extern void noopEffectSystemInitHook(void);
extern void initCarEffectEntries(void);
extern void resetZoneLiteDisplay(void);
extern void setRandomSeed(void *);
extern void beginParticleUpdatePass(void);
void beginParticleUpdatePassThunk(void) {
    /* Tail-call thunk over beginParticleUpdatePass (stamps this frame's game time, re-enables particle adds). */
    beginParticleUpdatePass();
}

/* Thunk ending the particle update pass; forwards to finishParticleUpdatePass. */ void endParticleUpdatePassThunk(void) {
#define endParticlePass finishParticleUpdatePass
    /* End a particle update pass: advance every emitter by the frame time and disallow further adds. */
    endParticlePass();
#undef endParticlePass
}

/* Secondary startup sequence: initialize the game's subsystems in order (car
 * snapshot pool, model movement, race effects, effect systems, water pools,
 * stunt-car effects, car distance sort, ...); counterpart to the teardown
 * order in shutdownGameSubsystems. */
void startupGameSubsystems(void) {
    CarSnapshotPool_rebuild();
    updateModelGroupMovement();
    updateRaceEffectSubsystems();
    initFrameTime();
    updateTerrainTrailHandlers();
    updateEffectSystems();
    updateSkidSystem();
    noopStaticShadowInit();
    noopSubsystemInitHook();
    WaterPool_StepAll();
    updateEffectRecords();
    fn_80292698();
    noopSubsystemInitStep();
    updateWeatherEffects();
    readFrameTime();
    updateStuntCarEffects();
    sortCarsByPlayerDistance();
    runCarCallbacks();
    emptySubsystemInitStub();
}

/* Draw the race-world geometry that sits between the race-subsystem reset and the model-batch
 * submit: skid marks, chain-link fence, arena master, challenge sub-tasks and model-group
 * instances. Mode 1 is the reduced pass, which only redraws skid marks in two-player mode. */
void drawWorldGeometryPass(s32 mode) {
    if (mode == 1) {
        if ((u8)gTwoPlayerMode != 0)
            drawSkidMarks();
    } else {
        drawSkidMarks();
        drawChainLinkFence();
        drawArenaMaster();
        drawChallengeSubtasks();
        updateModelGroupInstanceTransforms();
        stuntCarEffectResetStub();
    }
}

#pragma cplusplus on
/* Arena-master object returned by getArenaMaster(); slot 0x48 (the 17th
   virtual) resets the race subsystems after a race. */
struct ArenaMaster {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void postRaceReset();
};
extern void redrawBoostAreas(void);
extern void drawDecalList(void);
extern ArenaMaster *getArenaMaster(void);
extern "C" void resetRaceSubsystems(void) {
    /* Reset gameplay subsystems after a race: refresh the boost manager's color
       lists, clear the decal draw list, then ping the arena master (+0x48 slot). */
    redrawBoostAreas();
    drawDecalList();
    getArenaMaster()->postRaceReset();
}
#pragma cplusplus off
/* Per-view effects pass: update and draw every effect subsystem for one player view (mode 1 is the second split-screen view, skipped in single player). */ void drawPlayerEffects(s32 mode) {
    /* Dispatch a per-mode update/reset across subsystems; mode 1 is gated by gTwoPlayerMode. */
    if (mode == 1 && (u8)gTwoPlayerMode == 0) return;
    updateTruckEffectsModeThunk(mode); drawTorchEffects(); updateZoneLiteThunk(); renderWater();
    drawEffectPass(mode); drawEmittersByTexture(mode); noopPlayerEffectResetHook(mode); drawTerrainTrailHandlers(mode);
    tickRaceEffects(mode); drawScreenFlashQuads(); CarMarkers_DrawIfAllowed(); drawCarEffects();
}

/* Runs the virtual method 3 update pass over both global object collections:
   drawAllChunkSystems walks the main object list, drawEffectSystems handles the effect object
   and the 8-slot table. The forwarded argument is unused by both callees. */
/* Draw pass for the scene: run the chunk-system draw pass, then the effect-system draw pass; the forwarded argument is unused by both. */ void drawChunkAndEffectSystems(void* sceneContext) {
    drawEffectSystems(drawAllChunkSystems(sceneContext));
}

/* Return the active object count stored at +0x04 of the global car snapshot pool descriptor (sCarSnapshotPool). */ s32 getTrackCount(void) {
    /* Return the active object count from the global object-pool descriptor (the word at +0x04). */
    return ((s32 *)sCarSnapshotPool)[1];
}

#pragma dont_inline on
/* Address of the car record at objectIndex in the 0x160-byte-per-car snapshot pool (sCarSnapshotPool). */ s32 GetCarSnapshot(s32 objectIndex) {
    // Address of the object at objectIndex in the global pool of 0x160-byte records (base at sCarSnapshotPool).
    return ((s32*)sCarSnapshotPool)[0] + objectIndex * 0x160;
}
#pragma dont_inline reset

#define gCallbackList  lbl_804B31E0 /* array of registered callback pointers */
/* Register a per-car callback: append its pointer to the global callback list. */
/* Append a per-car callback function pointer to the global callback list and advance the count. */ void registerCarCallback(s32 callbackFn) {
    s32 index = gCarCallbackCount;
    ((s32 *)gCallbackList)[index] = callbackFn;
    gCarCallbackCount = index + 1;
}

extern u8 sCarSnapshotPool[12];
extern s32 gCarCallbackCount;
extern s32 lbl_804B31E0[];
/* Typed alias of the module's RNG step nextRandom: returns the next 31-bit random value
   (compiles to a bare tail branch, so the caller sources still see it as an indirection). */
unsigned int randomUInt(void) {
    return nextRandom();
}

#pragma dont_inline on
/* Returns a pseudo-random integer in [0, range) from the game's global LCG (nextRandom). */ s32 randomIntBelow(s32 range) {
    /* Returns a pseudo-random integer in [0, range) from the game's global LCG. */
    unsigned int value = ((unsigned int (*)(void))randomUInt)();
    return value % (unsigned int)range;
}
#pragma dont_inline reset

/* Return a pseudo-random integer in [min, max) via randomIntBelow. */ s32 randomIntBetween(s32 min, s32 max) {
    /* Return a pseudo-random integer in [min, max). */
    return min + randomIntBelow(max - min);
}

#pragma push
#pragma processor 750
#pragma scheduling 603
/* Pseudo-random float in [min, max]: 17 bits of nextRandom scaled by randomMaxFloat (131071.0f), then lerped between the bounds. */ f32 randFloatBetween(f32 min, f32 max) {
    /* Return a pseudo-random float in [min, max]: take a 17-bit sample of the
     * global RNG, scale it to [0,1] with randomMaxFloat (131071.0f), and
     * interpolate between the two bounds. */
    unsigned int random;
    f32 span;
    f32 fraction;
    random = ((unsigned int (*)(void))nextRandom)() & 0x1FFFF;
    span = max - min;
    fraction = (f32)random / randomMaxFloat;
    return min + span * fraction;
}
#pragma pop
extern void *memset(void *, int, unsigned int);
#pragma scheduling invalid_target
/* Car-effect-table entry constructor: zero the entry's 0x28-byte record and return it. */
void *constructCarEffectEntry(void *entryBuf) {
    typedef struct { s32 handle; u8 values[0x20]; s32 tail; } CarEffectEntry;
    CarEffectEntry *entry = (CarEffectEntry *)entryBuf;
    entry->handle = 0;
    memset(entry->values, 0, sizeof(entry->values));
    entry->tail = 0;
    return entryBuf;
}
/* If the object is non-null, release its owned resource handle at offset 0, clear it, and optionally free the object when arg1 > 0. */
/* Car-effect-table entry destructor: release the entry's parsed effect-file table (offset 0), clear it, and delete the entry when freeEntry > 0. */ void *destroyCarEffectEntry(void *entry, s32 freeEntry) {
    if (entry != 0) {
        if (*(s32 *)entry != 0) {
            releaseValueFile(*(s32 *)entry);
            *(s32 *)entry = 0;
        }
        if (freeEntry > 0) {
            fn_80128668(entry);
        }
    }
    return entry;
}

#pragma dont_inline on
void loadCarEffectEntry(int effectEntry, void *carName, int effectId, int flags) {
    char path[0x40];
    /* Load a car's "<name>.car/efx.val" effect value file into its 0x28-byte
     * effect-table slot when the path resolves, then fill the slot's effect ids
     * from the MRJT value table. */
    sprintf(path, kCarEffectPathFormat, carName);
    if (isResourceRegistered(path) != 0) {
        *(void **)effectEntry = (void *)getValueFile(path);
    }
    loadCarEffectItems((void *)effectEntry, effectId, flags);
}
#pragma dont_inline reset
  
/* Cache a car-effect entry's 8 MRJT item values: look up "exhaust1".."exhaust8"
 * (or the "_20" variants when the car's flags carry 0x100000) and store each in
 * items[0..7], keeping the found count in entry->count; stop at the first miss. */
void loadCarEffectItems(void *entryBuffer, s32 archiveCtx, s32 flags) {
    CarEffectItems *entry = (CarEffectItems *)entryBuffer;
    char name[0x20];
    const char *format;

    format = (flags & 0x100000) ? sExhaustNameFormatAlt : sExhaustNameFormat;
    entry->count = 0;
    while (entry->count < 8) {
        sprintf(name, format, entry->count + 1);
        if (findMRJTItemValue((void *)archiveCtx, name,
                              (void **)&entry->items[entry->count]) == 0) {
            return;
        }
        entry->count++;
    }
}
#pragma scheduling on

#pragma scheduling on
extern void copyLookupName(void *, s32, s32);
extern s32 isResourceRegistered(const char *);
extern s32 getValueFile(const char *);
extern void loadCarEffectItems(void *, s32, s32);
extern int sprintf(char *, const char *, ...);
extern const char sExhaustNameFormat[];
extern const char sExhaustNameFormatAlt[];
extern const char kCarEffectPathFormat[];
#pragma push
#pragma cplusplus on
/* Look up a named scene object in a car-effect slot: copyLookupName sanitizes the
 * name (' ' -> '_') into a 64-byte buffer, then the slot's first virtual returns
 * the object that answers to it. */
extern "C" void *getSceneObjectByName(void **slot, s32 name) {
    class Slot {
    public:
        virtual void *byName(const char *);
    };
    char nameBuffer[0x40];
    Slot *obj;
    copyLookupName(nameBuffer, 0x40, name);
    obj = (Slot *)*slot;
    return obj->byName(nameBuffer);
}
#pragma cplusplus reset
#pragma pop

#pragma cplusplus on
extern "C" Vec3i getModelEffectVector(void **__restrict modelOwner, s32 featureId, const char *name) {
    struct ModelInterface {
        virtual void *getFeature(s32);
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
        virtual Vec3i getNamedVector(const char *);
    };
#define kUnsupportedModel sModelNoFeatureMsg /* "efx: this model doesn't support '%s'" */
    /* RealName: GetModelEffectVector. Fetch the requested feature of the model
       interface behind modelOwner and return that feature's named vector; panic
       if the model or the feature does not exist. */
    ModelInterface *model = *(ModelInterface **)modelOwner;
    if (model == 0 || model->getFeature(featureId) == 0) {
        Abend_Panic(kUnsupportedModel, featureId);
    }
    model = *(ModelInterface **)modelOwner;
    return ((ModelInterface *)model->getFeature(featureId))->getNamedVector(name);
#undef kUnsupportedModel
}
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" Vec3i getModelFeatureVector(void **__restrict modelOwner, const char *featureName, const char *vectorName, const Vec3i &base) {
    /* RealName: GetModelFeatureVector.  Query the model's effect feature by name
       (panic "efx: this model doesn't support '%s'" when the model or the feature
       is missing), then ask that feature for the vector keyed by `vectorName`,
       offset by `base`, and return it.  Sibling of getModelEffectVector. */
    struct ModelFeatureInterface {
        virtual void *getFeature(const char *);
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
        virtual Vec3i getVector(const char *, Vec3i);
    };
    ModelFeatureInterface *model = *(ModelFeatureInterface **)modelOwner;
    if (model == 0 || model->getFeature(featureName) == 0) {
        Abend_Panic(sModelNoFeatureMsg, featureName);
    }
    model = *(ModelFeatureInterface **)modelOwner;
    return ((ModelFeatureInterface *)model->getFeature(featureName))->getVector(vectorName, base);
}
#pragma cplusplus off
#pragma use_lmw_stmw reset
/* Return element `index` from the 4-byte-entry table whose data starts at table+4. */ s32 getTrackNote(s32 table, s32 index) {
    /* Return element `index` from the 4-byte-entry table whose data starts at table+4. */
    return *(s32 *)(table + (index << 2) + 4);
}

/* Look up the per-car effect object for an entry of the per-car effect table and
 * forward a sound-archive item query to it: the entry pointer gives the car slot
 * ((entry - table base) / 0x28), the slot gives the live render object (0 beyond the
 * first 8 cars), the render object gives its model, and findMRJTItemValue is asked
 * for `name`'s value, stored through `outValue`. */
void queryCarEffectItemValue(s32 effectEntry, s32 name, s32 outValue) {
    s32 carSlot = (effectEntry - gCarEffectTable) / 40;
    s32 renderObject;
    if ((unsigned int)carSlot < 8U)
        renderObject = gCarEffectIdTable[carSlot];
    else
        renderObject = 0;
    renderObject = getRenderObjectModel(renderObject);
    ((s32 (*)(s32, s32, s32))findMRJTItemValue)(renderObject, name, outValue);
}

void initCarEffectTable(void) {
    /* Build the global per-car effect table ("efx car tab"): one 0x28-byte slot per
       active car (CarMgrTail.realCount).  Each slot loads that car's effect file
       (loadCarEffectEntry parses it) using the effect-group pointer at +0x48 of the car's
       slot object in gCarEffectIdTable (0 beyond the first 8 cars) and the flags at
       +0xB8 of the car record. */
    extern int getRealCarRecordCount(void);
    extern int operatorNewArray(int, const char *, int);
    extern int constructNewArray(int, void *, void *, int, int);
    extern int getCarRecord(int);
    extern int getRenderObjectModel(int);
    extern int gCarEffectIdTable[];
    extern int gCarEffectTable;
    extern char lbl_80348A74[]; /* "efx car tab": the array's name for the allocator */
    int entryCount = getRealCarRecordCount();
    int tableBuffer = operatorNewArray(entryCount * 0x28 + 0x10, lbl_80348A74, entryCount * 0x28);
    gCarEffectTable = constructNewArray(tableBuffer, constructCarEffectEntry, destroyCarEffectEntry, 0x28, entryCount);
    {
        int *slotCursor = gCarEffectIdTable;
        int entryOffset;
        int index;
        index = 0;
        entryOffset = 0;
        goto test;
    loop:
        {
            int carEntry = getCarRecord(index);
            int slotId;
            int effectId;
            if ((unsigned)index < 8)
                slotId = *slotCursor;
            else
                slotId = 0;
            effectId = getRenderObjectModel(slotId);
            loadCarEffectEntry(gCarEffectTable + entryOffset,
                        (void *)(carEntry + 0x88), effectId,
                        *(int *)(carEntry + 0xB8));
        }
        slotCursor++;
        entryOffset += 0x28;
        index++;
    test:
        entryCount = getRealCarRecordCount();
        if (index < entryCount)
            goto loop;
    }
}

/* Free every entry of the global car-effect table via destroyCarEffectEntry, free the array, clear the global. */ void destroyCarEffectTable(void) {
    /* Tear down the global per-car effect table: run the entry destructor
       (destroyCarEffectEntry) over every element and free the array, then clear it. */
    freeArrayWithCallback(gCarEffectTable, destroyCarEffectEntry);
    gCarEffectTable = 0;
}

/* Return the address of the 0x28-byte per-car effect table entry at index, from the gCarEffectTable base. */ s32 getNoteTrack(s32 index) {
    /* Return the address of the 0x28-byte per-car effect table entry at index. */
    return gCarEffectTable+index*0x28;
}

extern char carInfoAllocTag[];
extern void carSnapshotNoOpConstructor(void);
extern void initCarSnapshotPool(int);
/* Allocates and initializes the global object pool at sCarSnapshotPool for getRealCarRecordCount() entries of 0x160 bytes each, constructing elements with carSnapshotNoOpConstructor and zeroing the storage. */
/* Allocates the global car snapshot pool (base at sCarSnapshotPool) for getRealCarRecordCount() 0x160-byte records, then stores the record count, clears the dirty flag byte and zeroes the storage. */ void initCarSnapshotPool(int initOptions) {
    int carCount = getRealCarRecordCount();
    int poolBytes = carCount * 0x160;
    int storage = operatorNewArray(poolBytes + 0x10, carInfoAllocTag, poolBytes);
    *(void **)sCarSnapshotPool = (void *)constructNewArray(storage, carSnapshotNoOpConstructor, 0, 0x160, carCount);
    carCount = getRealCarRecordCount();
    *(int *)(sCarSnapshotPool + 4) = carCount;
    sCarSnapshotPool[8] = 0;
    memset(*(void **)sCarSnapshotPool, 0, carCount * 0x160);
}

/* No-op element-constructor callback for constructNewArray: initCarSnapshotPool passes it
 * when allocating the 0x160-byte car snapshot records at sCarSnapshotPool, which
 * are zeroed by memset afterwards and need no per-element initialization. */
/* Empty placeholder step: called first in initGameSubsystems, it has no work to do in this build. */ void carSnapshotNoOpConstructor(void) {}

/* Tear down the global car snapshot pool built by initCarSnapshotPool: free the
   allocation (its storage block starts 0x10 bytes before the record base), then clear
   the pool pointer (+0), the record count (+4) and the dirty flag (+8). */
void destroyCarSnapshotPool(void) {
    if (*(s32 *)sCarSnapshotPool)
        freeNewArrayBlock(*(s32 *)sCarSnapshotPool - 0x10);
    *(s32 *)sCarSnapshotPool = 0;
    *(s32 *)(sCarSnapshotPool + 4) = 0;
    sCarSnapshotPool[8] = 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Rebuild the global per-car snapshot pool: copy each car's physics state, normalized velocity, flags and four wheel records into its 0x160-byte snapshot slot. */ void CarSnapshotPool_rebuild(void) {
    extern u8 *getCarMgrEntry(s32);
    extern f32 PSVECDotProduct(void *, void *);
    extern double mslSqrt(double); /* sqrt */
    extern f32 getRenderObjectWheelTireRadius(void *, s32);
    extern f32 lbl_80564264, lbl_80564260;
    extern f32 s_floatEpsilon[];
    /* Rebuilds the global pool of per-car snapshot records (gCarSnapshotPool:
     * record base at +0, record count at +4, update flag at +8, 0x160-byte
     * records).  For every CarMgr car it takes the car's live physics state
     * (CarMgrEntry+8) and its render object (gCarRenderObjects, by slot) and
     * writes one record:
     *   0x00  the render object's 9-word identity block (its +0x04)
     *   0x24  the render object's world position (its +0x28), as three words
     *   0x30  a flag short of the physics state (+0x30)
     *   0x34  velocity (state +0x70), and its normalized copy at 0x40 - zero
     *         when the squared length is under the float epsilon
     *   0x4C  physics scalars: state +0x2D4, +0x64, +0x38, +0x28C, +0x298,
     *         +0x29C and +0x2D8
     *   0x68  flags: 1 car in play, 2 all four wheels in contact, 4 and 8 from
     *         bits 6 and 5 of the state's flag word at +0x6E
     *   0x6C  a word of the render object (+0x3EC)
     *   0x70  four 0x3C-byte wheel records: the wheel's 3x3 orientation and
     *         position, its contact byte and word, and the elevation of the
     *         ground object the render object keeps for that wheel (+0x4D4)
     * The pool's update flag is cleared while the records are rewritten. */
    #define ZERO_F        lbl_80564264 /* 0.0f */
    #define ONE_F         lbl_80564260 /* 1.0f */
    #define FLOAT_EPSILON s_floatEpsilon[0] /* "too small to divide by" */
    #define gCarSnapshotPool  sCarSnapshotPool
    #define gCarRenderObjects gCarEffectIdTable
    typedef struct { s32 words[9]; } IdentityBlock; /* render object +0x04 */
    typedef struct { s32 words[3]; } PositionBlock; /* render object +0x28 */
    u8 **renderObjectSlot;
    u8 *wheelSrc;
    u8 *wheelDst;
    u8 *snapshot;
    s32 carIndex;
    u8 *physics;
    u8 *renderObject;
    s32 allWheelsGrounded, wheel;
    f32 one;
    f32 zero;
    zero = ZERO_F;
    snapshot = *(u8 **)gCarSnapshotPool;
    one = ONE_F;
    gCarSnapshotPool[8] = 0;
    renderObjectSlot = (u8 **)gCarRenderObjects;
    carIndex = 0;
    while (carIndex < *(s32 *)(gCarSnapshotPool + 4)) {
        u8 *carRecord = getCarMgrEntry(carIndex);
        s32 flags;
        physics = *(u8 **)(carRecord + 8);
        if ((unsigned)carIndex < 8) renderObject = *renderObjectSlot;
        else renderObject = 0;
        *(IdentityBlock *)snapshot = *(IdentityBlock *)(renderObject + 4);
        *(PositionBlock *)(snapshot + 0x24) = *(PositionBlock *)(renderObject + 0x28);
        *(short *)(snapshot + 0x30) = *(short *)(physics + 0x30);
        *(f32 *)(snapshot + 0x34) = *(f32 *)(physics + 0x70);
        *(f32 *)(snapshot + 0x38) = *(f32 *)(physics + 0x74);
        *(f32 *)(snapshot + 0x3C) = *(f32 *)(physics + 0x78);
        if (!((f32)__fabs(PSVECDotProduct(physics + 0x70, physics + 0x70)) <= FLOAT_EPSILON)) {
            f32 invLength = one / (f32)mslSqrt(PSVECDotProduct(physics + 0x70, physics + 0x70));
            *(f32 *)(snapshot + 0x40) = *(f32 *)(physics + 0x70) * invLength;
            *(f32 *)(snapshot + 0x44) = *(f32 *)(physics + 0x74) * invLength;
            *(f32 *)(snapshot + 0x48) = *(f32 *)(physics + 0x78) * invLength;
        } else {
            *(f32 *)(snapshot + 0x40) = zero;
            *(f32 *)(snapshot + 0x44) = zero;
            *(f32 *)(snapshot + 0x48) = zero;
        }
        *(f32 *)(snapshot + 0x4C) = *(f32 *)(physics + 0x2D4);
        *(f32 *)(snapshot + 0x50) = *(f32 *)(physics + 0x64);
        *(f32 *)(snapshot + 0x54) = *(f32 *)(physics + 0x38);
        *(f32 *)(snapshot + 0x58) = *(f32 *)(physics + 0x28C);
        *(s32 *)(snapshot + 0x5C) = *(s32 *)(physics + 0x298);
        *(s32 *)(snapshot + 0x60) = *(s32 *)(physics + 0x29C);
        *(s32 *)(snapshot + 0x64) = *(s32 *)(physics + 0x2D8);
        *(s32 *)(snapshot + 0x6C) = *(s32 *)(renderObject + 0x3EC);
        flags = carRecord[0] != 0;
        wheelSrc = physics; wheelDst = snapshot; allWheelsGrounded = 1; wheel = 0;
        do {
            *(f32 *)(wheelDst + 0x70) = *(f32 *)(wheelSrc + 0x7C);
            *(f32 *)(wheelDst + 0x74) = *(f32 *)(wheelSrc + 0x80);
            *(f32 *)(wheelDst + 0x78) = *(f32 *)(wheelSrc + 0x84);
            *(f32 *)(wheelDst + 0x7C) = *(f32 *)(wheelSrc + 0x88);
            *(f32 *)(wheelDst + 0x80) = *(f32 *)(wheelSrc + 0x8C);
            *(f32 *)(wheelDst + 0x84) = *(f32 *)(wheelSrc + 0x90);
            *(f32 *)(wheelDst + 0x88) = *(f32 *)(wheelSrc + 0x94);
            *(f32 *)(wheelDst + 0x8C) = *(f32 *)(wheelSrc + 0x98);
            *(f32 *)(wheelDst + 0x90) = *(f32 *)(wheelSrc + 0x9C);
            *(f32 *)(wheelDst + 0x94) = *(f32 *)(wheelSrc + 0xAC);
            *(f32 *)(wheelDst + 0x98) = *(f32 *)(wheelSrc + 0xB4);
            *(s32 *)(wheelDst + 0x9C) = *(s32 *)(wheelSrc + 0xDC);
            *(u8 *)(wheelDst + 0xA0) = *(u8 *)(wheelSrc + 0xE0);
            *(s32 *)(wheelDst + 0xA8) = *(s32 *)(wheelSrc + 0xE4);
            *(f32 *)(wheelDst + 0xA4) = getRenderObjectWheelTireRadius(renderObject, wheel);
            allWheelsGrounded = allWheelsGrounded && wheelSrc[0xE0];
            wheel++; wheelSrc += 0x6c; wheelDst += 0x3c;
        } while (wheel < 4);
        if (allWheelsGrounded) flags |= 2;
        { unsigned short stateBits = *(unsigned short *)(physics + 0x6e);
          if (stateBits & 0x40) flags |= 4;
          if (stateBits & 0x20) flags |= 8;
        }
        *(s32 *)(snapshot + 0x68) = flags;
        snapshot += 0x160; renderObjectSlot++; carIndex++;
    }
    #undef gCarRenderObjects
    #undef gCarSnapshotPool
    #undef FLOAT_EPSILON
    #undef ONE_F
    #undef ZERO_F
}
#pragma pop

/* No-op subsystem initializer: called last in the global init sequence
 * (startupGameSubsystems); this build leaves it empty. */
/* Empty no-op step; last call in startupGameSubsystems' init sequence (this build leaves it empty). */ void emptySubsystemInitStub(void) {}

/* qsort comparator for the 16-byte car-distance records of sCarDistanceRecords:
 * orders records by the speed-scaled squared distance stored at +8 (the record's
 * "best" field), scaled by sDistanceSortScale and truncated to s32. */
s32 CompareCarDistanceRecords(const void *recordA, const void *recordB) {
    return (s32)((*(const f32 *)((const u8 *)recordA + 8) - *(const f32 *)((const u8 *)recordB + 8)) * sDistanceSortScale);
}

extern s32 GetRacerCount(void);
extern void *getPlayerDrawListSlot(s32);
extern s32 GetPlayerCarIndex(s32);
extern f32 GetPlayerSpeed(s32);
extern s32 GetPlayerEntryFlag(s32);
extern f32 PSVECSquareDistance(void *, void *);
extern u8 sCarDistanceRecords[];
extern s32 CompareCarDistanceRecords(const void *, const void *);
extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma ppc_psq_save off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma scheduling invalid_target
/* For each car snapshot, find the minimum speed-scaled squared distance to any racer's entry position, record {snapshot, index, best, flag} in sCarDistanceRecords, and sort the records by that distance. */ void sortCarsByPlayerDistance(void)
{
  struct Pair
  {
    s32 a;
    s32 b;
  };
  struct Entry
  {
    struct Pair first[4];
    s32 word8;
    struct Pair vecpair;
    s32 last;
  } local[4];
  struct Entry *source;
  s32 ids[4];
  u8 *snapshot;
  s32 count;
  u8 *record;
  struct Entry *racer;
  s32 *racerId;
  struct Entry *entry;
  s32 *id;
  s32 i;
  s32 playerIdx;
  u8 *snapshotPos;
  s32 flag;
  s32 j;
  f32 scale;
  f32 scaleSquared;
  f32 best;
  f32 distance;
  f32 candidate;
  count = GetRacerCount();
  entry = local;
  id = ids;
  for (playerIdx = 0; playerIdx < count; playerIdx++)
  {
    source = (struct Entry *) getPlayerDrawListSlot(playerIdx);
    entry->first[0] = source->first[0];
    entry->first[1] = source->first[1];
    entry->first[2] = source->first[2];
    entry->first[3] = source->first[3];
    entry->word8 = source->word8;
    entry->vecpair = source->vecpair;
    entry->last = source->last;
    *id = GetPlayerCarIndex(playerIdx);
    entry++;
    id++;
  }

  record = sCarDistanceRecords;
  for (i = 0; i < (*((s32 *) (sCarSnapshotPool + 4))); i++)
  {
    snapshot = (u8 *) GetCarSnapshot(i);
    snapshotPos = snapshot + 0x24;
    scale = GetPlayerSpeed(0);
    scaleSquared = scale * scale;
    distance = PSVECSquareDistance(snapshotPos, &local[0].vecpair);
    best = distance * scaleSquared;
    flag = (i != ids[0]) || (GetPlayerEntryFlag(0) != 0);
    racer = &local[1];
    racerId = ids + 1;
    j = 1;
    while ((flag != 0) && (j < count))
    {
      scale = GetPlayerSpeed(j);
      scaleSquared = scale * scale;
      distance = PSVECSquareDistance(snapshotPos, &racer->vecpair);
      candidate = distance * scaleSquared;
      best = (best < candidate) ? (best) : (candidate);
      flag = (i != (*racerId)) || (GetPlayerEntryFlag(j) != 0);
      racer++;
      racerId++;
      j++;
    }
    *((s32 *) record) = (s32) snapshot;
    *((s32 *) (record + 4)) = i;
    *((f32 *) (record + 8)) = best;
    record[0xC] = flag;
    record += 0x10;
  }

  if (source->first || count)
  {
    qsort(sCarDistanceRecords, *((s32 *) (sCarSnapshotPool + 4)), 0x10, (int (*)(const void *, const void *)) CompareCarDistanceRecords);
  }
  else
  {
    qsort(sCarDistanceRecords, *((s32 *) (sCarSnapshotPool + 4)), 0x10, (int (*)(const void *, const void *)) CompareCarDistanceRecords);
  }
}
#pragma scheduling on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma ppc_psq_save on
#pragma pop
/* Local views of the module's per-car data: the snapshot-pool descriptor (record base at
 * +0, active count at +4), the 0x10-byte near-object distance records, and the callback
 * list registered through registerCarCallback. */
static u8 carSnapshotPoolDesc[0x10] = {0};
static u8 carDistanceRecords[0x80] = {0};
static void (*carCallbacks[8])(void *, s32) = {0};
/* Run every per-car callback registered with registerCarCallback over the frame's sorted
 * near-object list (carDistanceRecords) and its active count (carSnapshotPoolDesc + 4).
 * startupGameSubsystems calls this once per frame after sortCarsByPlayerDistance; the
 * registered callbacks include waterSplashCallback, updateCarSmokeEffects and the
 * wheel-trail and race-effect updaters. */
#pragma scheduling on
void runCarCallbacks(void) {
    s32 i;
    for (i = 0; i < gCarCallbackCount; i++) {
        void *records = carDistanceRecords;
        s32 count = ((s32 *)carSnapshotPoolDesc)[1];
        carCallbacks[i](records, count);
    }
}
/* Set the seed of the module's 31-bit LCG random generator (state randomState, advanced by nextRandom). */
/* Set the seed of the module's 31-bit LCG random generator (state randomState, advanced by nextRandom). */ void setRandomSeed(void* seed) {
    randomState = seed;
}

/* Constants of the module's random generator: a 31-bit linear congruential
 * generator whose state is randomState. */
#define RNG_MULTIPLIER 0x12B9B0A1u
#define RNG_INCREMENT 0x1CCE8AC1u
#define RNG_MASK 0x7FFFFFFFu

/* One step of the module's random generator: advance the 31-bit linear
 * congruential state (randomState) by state * RNG_MULTIPLIER + RNG_INCREMENT,
 * keep the low 31 bits as the new state and return it; callers mask the bits
 * they need (e.g. & 0x1FFFF for a random fraction). */
/* Advance the module's 31-bit LCG random state (state * RNG_MULTIPLIER + RNG_INCREMENT, low 31 bits) and return it. */ unsigned int nextRandom(void) {
    unsigned int next = (unsigned int)randomState * RNG_MULTIPLIER + RNG_INCREMENT;
    unsigned int value = next & RNG_MASK;
    randomState = (void *)value;
    return value;
}

#pragma push
#pragma cplusplus on
extern "C" s32 sceneObjectMatchesName(void ***slotPtr, s32 name) {
    /* True when the scene object held in the car-effect slot answers to name
     * (its virtual at vtable +0x10); the name is copied into a 64-byte buffer
     * with spaces turned into '_' first. Returns 0 when the slot is empty. */
    class SceneObject {
    public:
        virtual void f0(void *);
        virtual void f1(void *);
        virtual s32 matchesName(void *);
    };
    char lookupName[0x40];
    SceneObject *obj;

    copyLookupName(lookupName, 0x40, name);
    obj = (SceneObject *)*slotPtr;
    if (obj != 0) return obj->matchesName(lookupName);
    return 0;
}
#pragma cplusplus reset
#pragma pop
