struct Rec78 { long tag; unsigned char b04, b05, b06, b07, b08, b09, b0a, b0b, b0c, b0d, b0e, b0f, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b1a, b1b, b1c, b1d, b1e, b1f, b20, b21, b22, b23, b24, b25, b26, b27, b28, b29, b2a, b2b, b2c, b2d, b2e, b2f, b30, b31, b32, b33, b34, b35, b36, b37, b38, b39, b3a, b3b, b3c, b3d, b3e, b3f, b40, b41, b42, b43, b44, b45, b46, b47, b48, b49, b4a, b4b, b4c, b4d, b4e, b4f, b50, b51, b52, b53, b54, b55, b56, b57, b58, b59, b5a, b5b, b5c, b5d, b5e, b5f, b60, b61, b62, b63; long a64, a68, a6c; unsigned char c70; long a74; };
struct Loc78 { struct Rec78 r; long idx; };
struct Ctx68 { long w0, w1; unsigned char pad[0x60]; };
extern char lbl_80339BA0[], lbl_8055AF14[4], lbl_8055AF18[4];
extern unsigned long sSlotConfigIdCache[];
extern char lbl_8055EB08, lbl_8055EB10, lbl_8055EB12, lbl_8055EB20;
extern float *playerFrameData;
extern long lbl_8055EB0C;
extern void *sSceneEntryCount;
extern float lbl_80562DA4;
extern void *memcpy(void *, const void *, unsigned long);
extern int getContestSlotEntry(long);
extern long KERNEL_GetTimeMs(void);
extern long *operatorNewArray(long, void *);
extern void updateProgressMessage(const char *, float);
extern void noopSceneLifecycleCallback(void);
extern void Abend_Log(const char *, ...);
extern void WaitForNamedResource(const char *);
extern void HomeMenu_setMode(long);
extern void randomizeWindDirection(void);
extern void buildScenePhysicsObjects(long);
extern void KERNEL_GetTimeUs(void);
extern void applyWeatherFog(void);
extern void renderSwlMapFallback(void);
extern long GetPlayerCarIndex(long);
extern void setupCarPreviewScreen(void *, long, long);
extern void noopFrameStepHook(void);
extern void setFadeColorByViewMode(void);
extern void DrawList_setViewport(long, long, long, long);
extern void setTextureUpdateEnabled(int);
extern void updateWaterReflectionDuringIntroOrPlayer0(void);
extern void drawPlayerScene(void);
extern int modeTimerPastIntro(void);
extern void getPlayerViewportRect(long *, long *, long *, long *, long);
extern void drawSplitScreenOverlay(void);
extern void drawLensFlares(void);
extern void drawWeatherEffects(void);
extern int isPaHintOptionSet(void);
extern void noopBlurEffectPreHook(void);
extern void fn_802DD754(void);
extern void disableViewRange(void);
extern void endParticleUpdatePassThunk(void);
extern long lbl_8055EB1C;
extern void *sRacerCount;
extern long sScreenWidth, sScreenHeight;
extern unsigned char sPlayerDrawListBase[];
extern void *gCarEffectIdTable[];
extern float lbl_80562DB4, lbl_80562DD0;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern long getRecordEntryCount(void);
extern void fn_801E96D8(long);
extern float randFloatInRange(long, float, float);
extern void PSVECNormalize(float *, float *);
extern float lbl_80562DBC, lbl_80562DC0, lbl_80562DD4, lbl_80562DD8;
extern float lbl_80562DDC, lbl_80562DE0;
extern float lbl_802F99F8[4];
struct FourLongs { long w0, w1, w2, w3; };
extern long sCourseModelHandle;
extern void MRModel_ReleaseModel(long);
extern void PumpSystemTasks(void);
extern void buildWheelObject(void);
extern void buildPanelObject(void);
extern void buildMutablePartObject(void);
extern void fn_801E8F10(long);
extern int Abend_Panic(const char *, ...);
extern unsigned char sCarTypeMap[];
extern char msgCantMapCarType[];
extern void *memset(void *, int, unsigned long);
extern float windDirection[];
extern void staticShadowFrameTeardown(void);
extern void resetSmokeEffectManagers(void);
extern void resetAllEffectSystems(void);
extern void activateStageAnimations(void);
extern void treeHitResetHook(void);
extern void *sShutdownHook;
extern float lbl_80562DBC;
extern float sLastFrameTime;
extern float sDeltaTimeSeconds;
/* Object allocator: allocate `size` bytes of the pool named by `name`. */
extern void *operatorNew(int size, void *name);
/* Constructor of a wheel object ("wheel" pool, 0x84 bytes): base init, install
 * the vtable, record its creation block (writePhysicsDebugChunk) and clear its fields. */
extern void *initWorldObject(void *object, void *initRecord);
extern float lbl_80562DA0, lbl_80562DF4, lbl_80562DF8, lbl_80562DFC;
extern float lbl_80562DA8, lbl_80562DB0;
extern char lbl_80339CB4[];
extern float lbl_80562E00, lbl_80562E04, lbl_80562E08;
extern unsigned char lbl_8055AF24;
extern void setSoundGroupCount();
extern void setSoundGroupTableEntry(long, long);
extern void beginWorldCommon();
extern char gSceneOwnedElsewhere;
extern long playerSlotStates[];
extern unsigned char sEventContext[];
extern long lbl_8055EB34;
extern long *lbl_8055EB3C;
extern long lbl_8055EB38;
extern long *lbl_8055EB40;
/* Rebuild the scene's sound-group table: clear every slot to -1, then map each
 * scene object tagged 0x50 from its group id (+0x70 & 3) to its record index. */
void buildSceneSoundGroupTable(long scene) {
    #pragma scheduling invalid_target
    long entryCount;
    long slot;
    unsigned char *records;
    unsigned char *record;
    long recordIndex;
    entryCount = getRecordEntryCount();
    setSoundGroupCount();
    for (slot = 0; slot < entryCount; slot++) setSoundGroupTableEntry(slot, -1);
    records = (unsigned char *)scene + 0x20;
    record = records;
    for (recordIndex = 0; recordIndex < *(long *)(records + 0x3C0); record += 0x78, recordIndex++) {
        if (((struct Rec78 *)record)->tag == 0x50) setSoundGroupTableEntry(((struct Rec78 *)record)->c70 & 3, recordIndex);
    }
}

#pragma dont_inline on
/* Scene init: reset the global sound-group count to zero, clearing all
 * registered sound groups (see setSoundGroupCount). */
void resetSoundGroupCount(void) {
    setSoundGroupCount(0);
}

#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/* "WorldBeginCommon": build the world for a race scene - wait for race.res, reset the world globals and object tables, then bring up the track, physics, sound groups, cloth, arena and rendering subsystems in the original call order, logging the total time. */ void beginWorldCommon(long scene) {
    /* Initialize the scene and its subsystems in the original call order. */
    static unsigned long sBss0[4];
    static long sBss1[4];
    static unsigned char sBssPad[0xE0];
    static unsigned char sBss100[0x3F8];
    long startTime;
    unsigned viewFlags;
    buildSceneSoundGroupTable(scene);
    startTime = KERNEL_GetTimeMs();
    WaitForNamedResource("race.res");
    memcpy(sBss100, (void *)scene, 0x3f8);
    lbl_8055EB12 = 1;
    sSceneEntryCount = (void *)getRecordEntryCount();
    sRacerCount = (void *)-1;
    updateProgressMessage(lbl_8055AF14, lbl_80562DA0);
    initTuneDashGui(); PumpSystemTasks();
    lbl_8055EB0C = -1; playerFrameData = 0; lbl_8055EB1C = 0; lbl_8055EB20 = 0;
    memset(sBss0, 0, 0x10);
    sBss1[0] = 0; sBss1[1] = 0; sBss1[2] = 0; sBss1[3] = 0;
    randomizeWindDirection(); lbl_8055EB10 = 1;
    PumpSystemTasks(); setupSceneCameraProjection();
    lbl_8055EB3C = operatorNewArray(0xb40, "world:objects[]");
    lbl_8055EB40 = operatorNewArray(0xb40, "world:wobjects[]");
    lbl_8055EB38 = 0; lbl_8055EB34 = 0; lbl_8055EB08 = 1;
    updateProgressMessage(lbl_8055AF18, lbl_80562DA4);
    Event_ClearAllHandlers(); memset(&viewFlags, 0, 4); viewFlags = *(long *)(scene + 0x3e0);
    PumpSystemTasks(); buildDifficultyInfo(); loadShadowMapTextures(2); resetWheelSubsystem(); initCarInfo();
    createRaceResultTables(scene); PumpSystemTasks(); startPhysicsModule(scene + 0x3e4, scene, &viewFlags);
    if ((unsigned char)gSceneOwnedElsewhere == 0) noopWorldBeginHook(scene);
    resetPendingEntryCountThunk(); initTransientWorldSystems(scene); initClothSystems(); resetViewToDefaults(scene + 0x3e4);
    setFadeColorByViewMode(); noopWorldStartHook(); waitForTrackEffectResources(); initArenaEvent(scene);
    createSceneCallbackSingleton(); fn_8013477C(scene); initStaticGobSubsystem(scene); worldSceneInitStub(scene);
    updateProgressMessage("load track", lbl_80562DA0); initGroundFromTrackFile(0);
    initializeTrackGrf(scene); getContestSlotEntry(*(long *)(scene + 0x3e4)); openZoneResourceTable(); PumpSystemTasks();
    initObjectResourcesIfIdle(scene); fn_801E96D8(scene); ensureEBSceneContextLoaded(); buildScenePhysicsObjects(scene);
    PumpSystemTasks(); initGameSubsystems(scene); PumpSystemTasks(); initPhysicsModule(); PumpSystemTasks();
    notifyClosestScoringEntries(); applyTrackSol(); PumpSystemTasks(); setupAllVehicleDashboards(); mrModelWorldInitNoop(); PumpSystemTasks();
    updateProgressMessage("Textures", lbl_80562DA8); initSceneMaterialsThunk(); PumpSystemTasks();
    fn_802023D4(); PumpSystemTasks(); dropProgressMessage("-WorldBeginCommon", 1);
    noopSceneLifecycleCallback(); initSplitScreenViewRegions(1); MRModel_SetMode(0); noopTerrainResetHook(); PumpSystemTasks();
    Abend_Log("WorldBeginCommon: %d msec", KERNEL_GetTimeMs() - startTime);
    HomeMenu_setMode(1); PumpSystemTasks();
}
#pragma pop

/* Begin a race scene: take ownership of the scene (clearing gSceneOwnedElsewhere so
   beginWorldCommon frees it when the race ends) and set the world up. */
void beginRaceScene(long sceneData) {
    gSceneOwnedElsewhere = 0;
    beginWorldCommon(sceneData);
}

#pragma cplusplus on
#pragma scheduling invalid_target
#pragma push
#pragma opt_propagation off
/* WorldEndCommon: end the race by logging progress, stopping physics and effects, finalizing and freeing every world object, clearing world state, then shutting subsystems down in reverse start order and optionally freeing the scene. */ extern "C" void endWorldCommon(void *sceneData) {
    /* WorldEndCommon: the counterpart of beginWorldCommon (WorldBeginCommon).  Ends the
     * race.  Opens a "WorldEndCommon" progress record, stops the physics and the
     * effects, lets every object in the world object table run its first virtual
     * method before the object and wobject tables are freed, clears the world's
     * own state, then shuts the remaining race subsystems down in the reverse
     * order beginWorldCommon started them. */
    #define stageStrings        lbl_80339BA0  /* this stage's progress strings */
    #define MSG_WORLD_END       0x7C          /*   "WorldEndCommon" */
    #define MSG_PHYSICS_STOP    0x8C          /*   "PhysicsStop" */
    #define MSG_DEL_WOBJECT     0x98          /*   "del wobject" */
    #define MSG_GHOST_SAVE      0xA4          /*   "ghost save" */
    #define MSG_PHYSICS_END_AGAIN 0xB0        /*   "+physics end" */
    #define MSG_PHYSICS_END     0xC0          /*   "PhysicsEnd" */
    #define MSG_EFX_END         lbl_8055AF1C  /*   "EfxEnd" */
    #define objectTable         lbl_8055EB3C  /* world:objects[], appended by appendSceneObject */
    #define objectCount         lbl_8055EB34  /*   entries in use */
    #define wobjectTable        lbl_8055EB40  /* world:wobjects[], appended by registerWorldObject */
    #define wobjectCount        lbl_8055EB38  /*   entries in use */
    #define frameData           playerFrameData  /* current frame's per-player array */
    #define worldReady          lbl_8055EB10  /* the world is usable */
        #define worldStarted        lbl_8055EB12
    #define frameStepped        lbl_8055EB20  /* at least one frame was stepped */
    #define sceneEntryCount     sSceneEntryCount  /* getRecordEntryCount() as taken at world start */
    #define PROGRESS_STEP       lbl_80562DB0  /* 100.0f added per stage */
    #define WORLD_END_TARGET    lbl_80562DAC  /* 8500.0f */
    #define PHYSICS_END_TARGET  lbl_80562DA0  /* 500.0f */
    class WorldObject {
    public:
        virtual void finalizeObject(long); /* first virtual method, vtable+8 */
    };
    extern void HomeMenu_setMode(long);
    extern void noopTerrainWorldEndHook(void);
    extern void shutdownModPool(void);
    extern void clearSplitScreenViewRegions(void);
    extern void PostProgressMessage(const char *, long, long, float);
    extern void clearSceneMaterialsThunk(void);
    extern void updateProgressMessage(const char *, float);
    extern void stopPhysicsModule(void);
    extern void shutdownGameSubsystems(void);
    extern void shutdownAiCarInfo(void);
    extern void worldEndEmptyTeardownHook(void);
    extern void destroyClothSystems(void);
    extern void releaseCourseModel(void);
    extern void shutdownStaticGobSubsystem(void);
    extern void shutdownArenaMaster(void);
    extern void freeNewArrayBlock(void *);
    extern void noopWobjectTableCleanupStub(void);
    extern void destroyRaceResultTables(void);
    extern void destroyCarInfo(void);
    extern void deactivateView(void);
    extern void noopWorldEndTeardownHook(void);
    extern void shutdownWheelMods(void);
    extern void releaseCachedResources(void);
    extern void mrModelClearNameOverrides(void);
    extern void releaseTrackGrf(void);
    extern void teardownTransientWorldSystems(void);
    extern void noopStartupHookSecond(void *);
    extern void destroySceneCallbackSingleton(void);
    extern void shutdownPhysicsModule(void);
    extern void releaseDifficultyInfo(void);
    extern void noopEventUnitStub(void);
    extern void noopWorldEndHook(void);
    extern void clearPendingGroundEntriesThunk(void);
    extern void closeResourceTable(void);
    extern void shutdownTuneDashGui(void);
    extern void fileNoopSceneTransitionHook(void);
    extern void noopSceneLifecycleCallback(void);
    extern char lbl_80339BA0[];
    extern char lbl_8055AF1C;
    extern float lbl_80562DA0;
    extern float lbl_80562DAC;
    extern float lbl_80562DB0;
    extern float *playerFrameData;
    extern char lbl_8055EB10;
    extern char gSceneOwnedElsewhere;
    extern char lbl_8055EB12;
    extern char lbl_8055EB20;
    extern void *sSceneEntryCount;
    char *strings = stageStrings;
    long byteOffset;
    long index;
    WorldObject *obj;

    HomeMenu_setMode(0);
    resetSoundGroupCount();
    noopTerrainWorldEndHook();
    shutdownModPool();
    clearSplitScreenViewRegions();
    PostProgressMessage(strings + MSG_WORLD_END, 1, 1, WORLD_END_TARGET);
    clearSceneMaterialsThunk();
    updateProgressMessage(strings + MSG_PHYSICS_STOP, PROGRESS_STEP);
    stopPhysicsModule();
    updateProgressMessage(&MSG_EFX_END, PROGRESS_STEP);
    shutdownGameSubsystems();
    shutdownAiCarInfo();
    worldEndEmptyTeardownHook();
    destroyClothSystems();
    releaseCourseModel();
    shutdownStaticGobSubsystem();
    shutdownArenaMaster();
    for (index = 0, byteOffset = 0; index < objectCount; byteOffset += 4, index++) {
        obj = (WorldObject *)*(long *)((char *)objectTable + byteOffset);
        if (obj != 0)
            obj->finalizeObject(1);
    }
    freeNewArrayBlock(objectTable);
    objectTable = 0;
    updateProgressMessage(strings + MSG_DEL_WOBJECT, PROGRESS_STEP);
    freeNewArrayBlock(wobjectTable);
    wobjectTable = 0;
    noopWobjectTableCleanupStub();
    wobjectCount = 0;
    objectCount = 0;
    frameStepped = 0;
    frameData = 0;
    worldStarted = 0;
    sceneEntryCount = 0;
    updateProgressMessage(strings + MSG_GHOST_SAVE, PROGRESS_STEP);
    destroyRaceResultTables();
    destroyCarInfo();
    deactivateView();
    noopWorldEndTeardownHook();
    shutdownWheelMods();
    releaseCachedResources();
    mrModelClearNameOverrides();
    releaseTrackGrf();
    teardownTransientWorldSystems();
    if ((unsigned char)gSceneOwnedElsewhere == 0) {
        noopStartupHookSecond(sceneData);
    }
    destroySceneCallbackSingleton();
    updateProgressMessage(strings + MSG_PHYSICS_END_AGAIN, PROGRESS_STEP);
    shutdownPhysicsModule();
    releaseDifficultyInfo();
    updateProgressMessage(strings + MSG_PHYSICS_END, PHYSICS_END_TARGET);
    noopEventUnitStub();
    noopWorldEndHook();
    clearPendingGroundEntriesThunk();
    { int notReady = 0; worldReady = (char)notReady; }
    closeResourceTable();
    shutdownTuneDashGui();
    fileNoopSceneTransitionHook();
    noopSceneLifecycleCallback();
    #undef stageStrings
    #undef MSG_WORLD_END
    #undef MSG_PHYSICS_STOP
    #undef MSG_DEL_WOBJECT
    #undef MSG_GHOST_SAVE
    #undef MSG_PHYSICS_END_AGAIN
    #undef MSG_PHYSICS_END
    #undef MSG_EFX_END
    #undef objectTable
    #undef objectCount
    #undef wobjectTable
    #undef wobjectCount
    #undef frameData
    #undef worldReady
        #undef worldStarted
    #undef frameStepped
    #undef sceneEntryCount
    #undef PROGRESS_STEP
    #undef WORLD_END_TARGET
    #undef PHYSICS_END_TARGET
}
#pragma pop
#pragma scheduling on
#pragma cplusplus off

extern void endWorldCommon(void *);
/* Entry point that ends the race: tail-calls the game's own "WorldEndCommon"
 * shutdown (its progress name, lbl_80339BA0 + 0x7C) for the scene described by
 * sceneData.  Counterpart of beginRaceScene, which clears the "scene is owned
 * elsewhere" flag and calls WorldBeginCommon (beginWorldCommon). */
/* Ends the race: tail-calls endWorldCommon (WorldEndCommon shutdown) for the given scene. */ void endRaceEntry(void *sceneData) {
    endWorldCommon(sceneData);
}

/* Return the per-player-slot state stored in playerSlotStates[slot]. */ long getPlayerSlotState(long slot) {
    /* Return the per-player-slot state stored at playerSlotStates[slot]. */
    return playerSlotStates[slot];
}

/* Set the per-player-slot state at playerSlotStates[slot] (e.g. 0 or 3). */
/* Stores a per-player-slot state value (e.g. 0 or 3) into playerSlotStates[slot]. */ void setPlayerSlotState(long slot, long value) {
    playerSlotStates[slot] = value;
}

/* Returns the current game time in seconds (first float of the frame data). */ float getGameTimeSeconds(void) {
    extern float *playerFrameData;
    /* Return the current game time in seconds, stored as the first float of the frame data. */
    return *playerFrameData;
}

/* Returns the current frame's delta time in seconds (fw::Frame::getFrameTime / getDeltaTime),
   held in sDeltaTimeSeconds and refreshed each frame by updateFrameData. */
/* Return the current frame's delta time in seconds (sDeltaTimeSeconds, refreshed by updateFrameData). */ float readFrameTime(void) { extern float sDeltaTimeSeconds; return sDeltaTimeSeconds; }

/* Constant getter in the frame/player code: always returns -1 (the "none" sentinel). */
/* Constant getter: always returns -1, the "no slot" sentinel callers compare against. */ long getNoSlotSentinel(void) {
    return -1;
}

extern float *playerFrameData;
/* Get the base of the current frame's per-player data array (frameData). */
void *getPlayerFrameData(void) {
    return playerFrameData;
}

/* Returns the game-state sub-object pointer at playerFrameData + 0x560. */ long getGameStateSub(void) {
    /* Return (as a long) a pointer to the game-state sub-object stored at
     * offset 0x560 of the global base playerFrameData. */
    return (long)playerFrameData + 0x560;
}

extern void *waitForPhysicsInit(void);
extern void noopPhysicsStub(void);
extern void beginParticleUpdatePassThunk(void);
extern void startupGameSubsystems(void);
extern void frameCachedSubsystemsThunk(void);
extern void EventRunScript(void *);
extern void updateStageDistanceAnims(void);
extern void simulateClothSystems(void);
extern void refreshModPoolAroundRequestedPos(void);
extern void updateAiFrameHook(void);
extern void noopStartupHookLast(void);
extern void setRequestedPos(long);
extern void updateWorldObject(long, void *);
extern long getRealCarRecordCount(void);
extern void updateCarRecordLiveState(long, void *);
extern void *getSceneState(void);
extern void resetFrameSubsystems(void);
extern void updateWind(void);
#pragma processor 750
#pragma paired_single off
#pragma use_lmw_stmw off
void updateFrameData(void) {
    extern float lbl_80562DB8;
    extern double lbl_80562DC8;
    extern float lbl_8055EB28;
    float *temp2;
    typedef struct { long a[8]; } Copy32;
    typedef struct { long a[2]; } Copy8;
    char *obj;
    long long t0, t1;
    float g, h;
    long i, j;
    char *dst;
    char *src;
    float scale;
    unsigned long idx;
    t0 = ((long long (*)())KERNEL_GetTimeUs)();
    obj = (char *)waitForPhysicsInit();
    if (!(lbl_80562DB4 < ((*(float *)obj) - sLastFrameTime))) g = lbl_80562DB4; else g = ((*(float *)obj) - sLastFrameTime);
    if (!(g > lbl_80562DB8)) g = g; else g = lbl_80562DB8;
    h = (float)(double)g;
    if (!(h > lbl_80562DBC)) h = h; else h = lbl_80562DBC;
    sDeltaTimeSeconds = h;
    temp2 = (float *)obj;
    sLastFrameTime = *temp2;
    playerFrameData = temp2;
    if (*(long *)(obj + 0x394) != (long)sRacerCount) {
        initSplitScreenViewRegions();
        sRacerCount = (void *)*(long *)(obj + 0x394);
    }
    lbl_8055EB20 = 1;
    dst = (char *)sPlayerDrawListBase;
    scale = lbl_80562DC0;
    i = 0; j = 0;
    while (i < (long)sRacerCount) {
        src = (char *)playerFrameData + j;
        if (*(long *)((char *)getSceneState() + 0x10) & 2) {
            *(float *)(src + 4) *= scale;
            *(float *)(src + 8) *= scale;
            *(float *)(src + 12) *= scale;
        }
        j += 0xE0; i++;
        *(Copy32 *)(dst + 0) = *(Copy32 *)(src + 4);
        *(long *)(dst + 32) = *(long *)(src + 36);
        *(Copy8 *)(dst + 36) = *(Copy8 *)(src + 40);
        *(long *)(dst + 44) = *(long *)(src + 48);
        *(long *)(dst + 52) = *(long *)(dst + 48);
        *(long *)(dst + 48) = *(long *)(src + 108);
        dst += 0x38;
    }
    if (lbl_8055EB0C != *(long *)((char *)playerFrameData + 0x398)) {
        lbl_8055EB0C = *(long *)((char *)playerFrameData + 0x398);
        resetFrameSubsystems();
    }
    for (i = 0; i < lbl_8055EB38; i++)
        updateWorldObject(((long *)lbl_8055EB40)[i], (char *)playerFrameData + 0x2ee8);
    for (i = 0; i < (long)getRealCarRecordCount(); i++)
        updateCarRecordLiveState(i, (char *)playerFrameData + i * 0x38 + 0x3a0);
    noopPhysicsStub();
    beginParticleUpdatePassThunk();
    startupGameSubsystems();
    frameCachedSubsystemsThunk();
    EventRunScript((char *)obj + 0xee0);
    EventRunScript((char *)obj + 0x1ee4);
    updateWind();
    updateStageDistanceAnims();
    simulateClothSystems();
    for (i = 0; i < lbl_8055EB34; i++) {
        void *v = ((void **)lbl_8055EB3C)[i];
        ((void (*)(void *))(*(void ***)v)[3])(v);
    }
    if ((long)sRacerCount == 1) {
        idx = GetPlayerCarIndex(0);
        setRequestedPos((idx < 8 ? (long)gCarEffectIdTable[idx] : 0) + 0x28);
    }
    refreshModPoolAroundRequestedPos();
    updateAiFrameHook();
    noopStartupHookLast();
    t1 = ((long long (*)())KERNEL_GetTimeUs)();
    lbl_8055EB28 = (float)(long)(t1 - t0) / lbl_80562DA8;
}
/* No-op stub. */
/* Empty no-op stub in the world-frame unit; no callers found. */ void noopUpdateFrameStub(void) {

}

extern void drawChunkAndEffectSystems(void *);
extern void drawModelNodes(void);
#pragma cplusplus on
extern "C" void drawSceneObjects(void) {
    /* Draw hook pass: call every registered scene object's slot-0x10 method, then draw the effect systems and the model nodes. */
    class SceneObject {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
    };
    long byteOffset;
    long objectIndex;
    SceneObject *object;

    byteOffset = 0;
    objectIndex = 0;
    while (objectIndex < lbl_8055EB34) {
        object = (SceneObject *)*(long *)((char *)lbl_8055EB3C + byteOffset);
        object->m2();
        byteOffset += 4;
        objectIndex++;
    }
    drawChunkAndEffectSystems(0);
    drawModelNodes();
}

#pragma push
#pragma scheduling invalid_target
/* Core per-frame game step: advances frame state, runs two update passes over all players, handles single/multi-player viewports, then invokes the optional per-frame callback. */ extern "C" void updateGameFrame(int unused, void (*callback)(void)) {
    extern void *sCurrentPlayerIndex;
    extern float *playerFrameData;
    unsigned long carSlot;
    void *carEntry;
    long playerIndex;
    long values[4];
    float value;

    /* Per-frame/step update: advances frame state, runs per-player update passes, and
     * performs single/multi-player follow-up logic before invoking an optional callback. */
    (void)unused;
    KERNEL_GetTimeUs();
    lbl_8055EB1C = lbl_8055EB1C + 1;
    applyWeatherFog();
    renderSwlMapFallback();
    carSlot = (unsigned long)GetPlayerCarIndex(0);
    if (carSlot < 8)
        carEntry = gCarEffectIdTable[carSlot];
    else
        carEntry = 0;
    setupCarPreviewScreen(sPlayerDrawListBase, (long)((unsigned char *)carEntry + 0x28),
                ((long)sRacerCount - 1) == 0);
    noopFrameStepHook();
    setFadeColorByViewMode();
    DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
    setTextureUpdateEnabled((int)((long)sRacerCount <= 2));
    playerIndex = 0;
    goto first_check;
first_loop:
    sCurrentPlayerIndex = (void *)playerIndex;
    updateWaterReflectionDuringIntroOrPlayer0();
    playerIndex++;
first_check:
    if (playerIndex < (long)sRacerCount) goto first_loop;
    playerIndex = 0;
    goto second_check;
second_loop:
    sCurrentPlayerIndex = (void *)playerIndex;
    drawPlayerScene();
    playerIndex++;
second_check:
    if (playerIndex < (long)sRacerCount) goto second_loop;
    setTextureUpdateEnabled(1);
    sCurrentPlayerIndex = (void *)-1;
    if (modeTimerPastIntro() == 0 && (long)sRacerCount > 1) {
        DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
        getPlayerViewportRect(&values[3], &values[2], &values[1], &values[0], 1);
        drawSplitScreenOverlay();
    }
    if ((long)sRacerCount == 1) {
        drawLensFlares();
        drawWeatherEffects();
        if (isPaHintOptionSet() != 0)
            value = lbl_80562DB4;
        else
            value = *(float *)((char *)playerFrameData + 0x58);
        if (value > lbl_80562DD0)
            noopBlurEffectPreHook();
        fn_802DD754();
    }
    disableViewRange();
    endParticleUpdatePassThunk();
    if (callback != 0)
        callback();
}
#pragma scheduling invalid_target
/* Fill surface-angle LUT entries 0..0x4A from the per-entry values at +0xDB4 of the global frame data. */ extern "C" void applySurfaceAngleTable(void) {
    /* Applies per-entry DB4 values from the global table to entries 0..0x4A via drSetSurfAngleTableEntry. */
    extern void drSetSurfAngleTableEntry(long, void *, float);
    long byteOffset = 0;
    long index = 0;
    do {
        drSetSurfAngleTableEntry(index, (char *)playerFrameData + byteOffset,
                    *(float *)((char *)playerFrameData + byteOffset + 0xDB4));
        index++;
        byteOffset += 4;
    } while (index < 0x4B);
}
#pragma scheduling on
/* Per-frame hook from updateGameFrame: while the mode timer is still inside the
   intro, or when the current player is slot 0, refresh the water-surface
   reflection for the current player's race slot.  (updatePlayerWaterReflection
   itself only acts in multiplayer.) */
void updateWaterReflectionDuringIntroOrPlayer0(void) {
    extern int modeTimerPastIntro(void);
    extern void *sCurrentPlayerIndex; /* current player index, set each frame by the game update */
    extern void updatePlayerWaterReflection(void *);
    if (modeTimerPastIntro() == 0 || sCurrentPlayerIndex == 0) updatePlayerWaterReflection(sCurrentPlayerIndex);
}

#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void drawPlayerScene(void) {
#define ModeTimerPastIntro modeTimerPastIntro       /* nonzero once the intro timer has expired */
#define CurrentPlayerIndex sCurrentPlayerIndex      /* player this pass draws, set by updateGameFrame */
#define ReadPlayerViewportRect getPlayerViewportRect  /* per-player viewport rect out of the camera configs */
#define GetPlayerCameraFloat54 getPlayerCameraFloat54 /* float field 0x54 of a player's camera config */
#define ApplySurfaceAngleTable applySurfaceAngleTable /* per-entry surface-angle table setup */
#define DrawSceneObjects drawSceneObjects       /* virtual method 2 on every scene object */
#define sDrawListBase sPlayerDrawListBase         /* 0x38-byte draw-list block, one per player slot */
#define sCarEntries gCarEffectIdTable          /* 8 car-manager slots */
#define sSceneObjectCount lbl_8055EB34    /* registered scene objects */
#define sSceneObjectTable lbl_8055EB3C    /* pointers to the registered scene objects */
    extern int ModeTimerPastIntro(void);
    extern float GetPlayerCameraFloat54(long);
    extern void ReadPlayerViewportRect(long *, long *, long *, long *, long);
    extern void ApplySurfaceAngleTable(void);
    extern void DrawSceneObjects(void);
    extern void drawCourseModel(void);
    extern void stepSceneFrame(void *, long);
    extern void DrawList_setViewport(long, long, long, long);
    extern void DrawList_loadMatrix(void *);
    extern void setSplitScreenRegionCopyValue(long);
    extern void noopSceneDrawHook(void);
    extern void beginModelBatch(void);
    extern void submitModelBatch(void);
    extern void mrModelFlushDisplayEntries(void);
    extern void drawBatchedGobs(void);
    extern void updateWaterEffect(void);
    extern void animateBoatModels(void);
    extern void drawEffectDebugOverlay(void);
    extern void drawDebugOverlayPass(void);
    extern void drawShadowMapIfEnabled(void);
    extern void bindShadowMapTexture(void);
    extern void drawPlayerEffects(long);
    extern void *CurrentPlayerIndex;
    extern long sScreenWidth, sScreenHeight;
    extern unsigned char sDrawListBase[];
    extern void *sCarEntries[];
    extern long sSceneObjectCount;
    extern long *sSceneObjectTable;
    struct Dispatch24 {
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    };
    struct Dispatch14 {
        virtual void n0(); virtual void n1(); virtual void n2(); virtual void n3();
    };
    long viewportLeft, viewportTop, viewportRight, viewportBottom;
    register long zero;
    register long drawListOffset;
    unsigned char *drawList;
    /* Per-player scene pass: set up this player's viewport and draw-list matrix,
       draw the scene's model batch, then run the draw managers and callbacks. */
    ((void (*)(void))ApplySurfaceAngleTable)();
    if (ModeTimerPastIntro() != 0 && *(void * volatile *)&CurrentPlayerIndex != 0) {
        return;
    }
    drawListOffset = (long)(*(void * volatile *)&CurrentPlayerIndex);
    drawListOffset *= 0x38;
    drawList = sDrawListBase + drawListOffset;
    zero = 0;
    viewportLeft = zero;
    viewportTop = zero;
    viewportRight = sScreenWidth;
    viewportBottom = sScreenHeight;
    if (ModeTimerPastIntro() == 0) {
        ReadPlayerViewportRect(&viewportLeft, &viewportTop, &viewportRight, &viewportBottom,
                    (long)(*(void * volatile *)&CurrentPlayerIndex));
    }
    DrawList_setViewport(viewportLeft, viewportTop, viewportRight, viewportBottom);
    DrawList_loadMatrix(drawList);
    GetPlayerCameraFloat54(-1);
    setSplitScreenRegionCopyValue((long)(*(void * volatile *)&CurrentPlayerIndex));
    stepSceneFrame(drawList, 0);
    noopSceneDrawHook();
    beginModelBatch();
    ((void (*)(void))DrawSceneObjects)();
    submitModelBatch();
    mrModelFlushDisplayEntries();
    drawBatchedGobs();
    {
        long index;
        long i;
        Dispatch24 *carEntry;
        index = (long)sCarEntries;
        i = 0;
        do {
            carEntry = (unsigned long)i < 8 ? *(Dispatch24 **)index : 0;
            if (carEntry != 0) carEntry->m7();
            i++;
            index += 4;
        } while (i < 8);
    }
    updateWaterEffect();
    animateBoatModels();
    drawEffectDebugOverlay();
    drawDebugOverlayPass();
    drawShadowMapIfEnabled();
    bindShadowMapTexture();
    drawPlayerEffects(0);
    drawCourseModel();
    {
        long i;
        long index;
        Dispatch14 *sceneObj;
        i = 0;
        index = 0;
        while (i < sSceneObjectCount) {
            sceneObj = (Dispatch14 *)*(long *)((char *)sSceneObjectTable + index);
            sceneObj->n3();
            index += 4;
            i++;
        }
    }
#undef ModeTimerPastIntro
#undef CurrentPlayerIndex
#undef ReadPlayerViewportRect
#undef GetPlayerCameraFloat54
#undef ApplySurfaceAngleTable
#undef DrawSceneObjects
#undef sDrawListBase
#undef sCarEntries
#undef sSceneObjectCount
#undef sSceneObjectTable
}
#pragma cplusplus off
#pragma scheduling on
/* No-op stub. */
/* Unreferenced empty stub (blr only) between drawPlayerScene and GetRacerCount. */ void noopStub801E85A0(void) {

}

extern void *sRacerCount;
/* Return the cached racer count captured from the active race object at +0x394. */
int GetRacerCount(void) {
    return (int)sRacerCount;
}

extern void *sSceneEntryCount;
/* Return sSceneEntryCount: the registered-entry count snapshotted from
 * getRecordEntryCount() at world start. */
void *getSceneEntryCount(void) {
    return sSceneEntryCount;
}

extern void *sCurrentPlayerIndex;
/* Return CurrentPlayerIndex (sCurrentPlayerIndex), the index of the active player (-1 as the "use current" sentinel). */
/* Return sCurrentPlayerIndex, the index of the active player. */ void* getCurrentPlayerIndex(void) {
    return sCurrentPlayerIndex;
}

extern long queueTrackDeltaBackward(long);
extern long GetPlayerCarIndex(long);
extern unsigned char *getCarRecord(long);
extern long cameraSetWantedSubject(long, long);
extern long getRealCarRecordCountAlias(void);
extern unsigned long sSlotConfigIdCache[];
/* Queue a backward (-1) track-selection delta for a player, using the current player when the index is negative. */
void queueTrackDeltaBackwardForPlayer(long playerIndex) {
#define CurrentPlayerIndex sCurrentPlayerIndex
    if (playerIndex < 0) playerIndex = (long)CurrentPlayerIndex;
    queueTrackDeltaBackward(playerIndex);
#undef CurrentPlayerIndex
}

extern long queueTrackDelta(long);
/* Queue a forward (+1) track-selection delta for a player, using the current player when the index is negative. */
/* Queue a forward (+1) track-selection delta for a player, using the current player when the index is negative. */ void queueTrackDeltaForwardForPlayer(long playerIndex) {
#define CurrentPlayerIndex sCurrentPlayerIndex
    if (playerIndex < 0) playerIndex = (long)CurrentPlayerIndex;
    queueTrackDelta(playerIndex);
#undef CurrentPlayerIndex
}

/* Walk the car-manager entries forward from the player's current slot (wrapping) to the next free one and make it the camera subject. */ void selectNextFreeCarSlot(long playerSlot) {
    /* Select the next active car-manager entry from the given player's slot (defaulting to sCurrentPlayerIndex) and apply it. */
    long carIndex;
    long startCarIndex;
    long playerIndex;
    long carCount;
    playerIndex = playerSlot;
    if (playerSlot < 0) playerIndex = (long)sCurrentPlayerIndex;
    carIndex = GetPlayerCarIndex(playerIndex);
    startCarIndex = carIndex;
loop:
    carIndex = carIndex + 1;
    carCount = getRealCarRecordCountAlias();
    carIndex = carIndex % carCount;
    if (*getCarRecord(carIndex) == 0 && carIndex != startCarIndex) goto loop;
    cameraSetWantedSubject(carIndex, playerIndex);
}

#define CurrentPlayerIndex sCurrentPlayerIndex /* -1 sentinel: use the current player */
#define sPlayerConfigs playerFrameData /* array of 0xE0-byte per-player camera/viewport configs */
/* Return the car-manager entry index at +0x64 of a player config; negative index selects the current player. */ long GetPlayerCarIndex(long player) {
    /* Return the car-manager entry index at +0x64 of the given player's config (negative index means current player). */
    if (player < 0) player = (long)CurrentPlayerIndex;
    return *(long *)((char *)sPlayerConfigs + player * 0xE0 + 0x64);
}
#undef CurrentPlayerIndex
#undef sPlayerConfigs

#pragma scheduling invalid_target
/* If this 0xE0-byte entry's id at +0x70 changed since last seen, cache it and
 * return the packed value at +0x74 split into high/low 16-bit parts. */
/* If this player slot's config id (+0x70 of its 0xE0-byte frame-data entry) changed since last seen, cache it and return the packed config word (+0x74) split into high/low 16-bit parts. */ long pollSlotConfigChange(long index, unsigned long *outHi, unsigned long *outLo) {
    volatile unsigned long *entry;
    volatile unsigned long *cache;
    unsigned long id;

    entry = (volatile unsigned long *)((char *)playerFrameData + index * 0xE0);
    cache = (volatile unsigned long *)sSlotConfigIdCache;
    id = entry[0x70 / 4];
    if (id != cache[index]) {
        cache[index] = id;
        *outHi = entry[0x74 / 4] >> 16;
        if (outLo != 0) {
            *outLo = entry[0x74 / 4] & 0xFFFF;
        }
        return 1;
    }
    return 0;
}
/* Set the camera's wanted subject for a player, using the current player when the index is negative. */
/* Set the camera's wanted subject for a player; a negative playerIndex selects the current player. */ void setCameraWantedSubjectForPlayer(long subjectIndex, long playerIndex) {
#define CurrentPlayerIndex sCurrentPlayerIndex
    if (playerIndex < 0) playerIndex = (long)CurrentPlayerIndex;
    cameraSetWantedSubject(subjectIndex, playerIndex);
#undef CurrentPlayerIndex
}

/* Return the per-player long at +0x384 of the config block; negative index selects the current player. */ long getPlayerConfigLong(long player) {
#define CurrentPlayerIndex sCurrentPlayerIndex /* -1 sentinel: use the current player */
#define sPlayerConfigs playerFrameData /* array of 0xE0-byte per-player camera/viewport configs */
    /* Return the per-player long at +0x384 of the config block (negative index means current player). */
    if (player < 0) player = (long)CurrentPlayerIndex;
    return *(long *)((char *)sPlayerConfigs + player * 4 + 0x384);
#undef sPlayerConfigs
#undef CurrentPlayerIndex
}

extern unsigned char sPlayerDrawListBase[];
/* Return the player's 0x38-byte draw-list slot; a negative index selects the current player. */ void *getPlayerDrawListSlot(long playerIndex) {
    /* Return a pointer to the player's 0x38-byte entry (negative selects the current player). */
    if (playerIndex < 0) playerIndex = (long)sCurrentPlayerIndex;
    return sPlayerDrawListBase + playerIndex * 0x38;
}

/* Returns the float at +0x34 of a player's 0xE0-byte config record; a negative
 * index selects the current player. */
/* Return the float at +0x34 of a player's config record; negative index selects the current player. */ float getPlayerProgress(long player) {
#define CurrentPlayerIndex sCurrentPlayerIndex /* -1 sentinel: use the current player */
#define sPlayerConfigs playerFrameData /* array of 0xE0-byte per-player camera/viewport configs */
    if (player < 0) player = (long)CurrentPlayerIndex;
    return *(float *)((char *)sPlayerConfigs + player * 0xE0 + 0x34);
#undef sPlayerConfigs
#undef CurrentPlayerIndex
}

#pragma scheduling off
/* Returns 1 when a flag bit is set or the compared bits differ for the indexed player entry (negative uses current player). */
/* Return 1 when the player entry's flag bit 0x10 is set or its +0x30/+0x34 bit-0x20 values differ (negative index selects the current player). */ long checkPlayerEntryFlags(long slot) {
    long stateFlags;
    unsigned char *playerEntry;
    long result;

    if (slot < 0) slot = (long)sCurrentPlayerIndex;
    playerEntry = (unsigned char *)sPlayerDrawListBase + slot * 0x38;
    stateFlags = *(long *)(playerEntry + 0x30);
    result = 1;
    if ((stateFlags & 0x10) == 0) {
        if (((stateFlags ^ *(long *)(playerEntry + 0x34)) & 0x20) == 0) result = 0;
    }
    return result;
}
#pragma scheduling on
// Returns the global 0x3F8-byte ghost/event state block cleared at startup by resetEventContext
// (holds the ghost name and related ranking data; see getSceneState for the +0x3E4 sub-object).
void *getGhostState(void) {
    return sEventContext;
}

/* Returns a pointer to the sub-object at offset 0x3E4 of the global 0x3F8-byte state block (sEventContext). */
/* Returns a pointer to the sub-object at offset 0x3E4 of the global 0x3F8-byte event-context block. */ void *getSceneState(void) {
    return sEventContext + 0x3E4;
}

#pragma dont_inline on
/* Appends a scene-object handle to the global scene-object list, advancing its count. */ void appendSceneObject(long handle) {
    /* Append a world object handle to the global object table (lbl_8055EB3C), advancing its count (lbl_8055EB34). */
    lbl_8055EB3C[lbl_8055EB34++] = handle;
}
void registerWorldObject(long element) {
    /* Add an element to both global registries: the scene-object list (appendSceneObject)
     * and the world-object table, advancing its count. */
#define wobjectTable lbl_8055EB40 /* world:wobjects[], appended here */
#define wobjectCount lbl_8055EB38 /*   entries in use */
    appendSceneObject(element);
    wobjectTable[wobjectCount++] = element;
#undef wobjectTable
#undef wobjectCount
}

extern void *sShutdownHook;
/* Register the per-frame shutdown/reset hook (a void(void) function pointer)
   called by resetFrameSubsystems; clearShutdownHook clears it. */
/* Register the per-frame shutdown/reset hook (a void(void) function pointer) called by resetFrameSubsystems; clearShutdownHook clears it. */ void setShutdownHook(void* shutdownHook) {
    sShutdownHook = shutdownHook;
}

/* Unregister the per-frame shutdown/reset hook installed by setShutdownHook. */
/* Unregister the per-frame shutdown/reset hook (sShutdownHook) installed by setShutdownHook. */ void clearShutdownHook(void) {
    sShutdownHook = 0;
}

extern char lbl_8055EB08;
/* Mark the game subsystem as initialized (the flag set by the main init). */
/* Sets the game-initialized flag (lbl_8055EB08) to 1. */ void setGameInitialized(void) {
#define sGameInitialized lbl_8055EB08
    sGameInitialized = 1;
#undef sGameInitialized
}

#define sPlayerConfigs playerFrameData

/* Returns the 0..255 overlay fade value stored at +0xDB0 of the player-config
   block, or 255 when that block is not allocated. */
/* Return the 0..255 overlay fade value at +0xDB0 of the player-config block, or 255 when unallocated. */ int getOverlayFadeValue(void) {
    if (sPlayerConfigs != 0) {
        return *(int *)((char *)sPlayerConfigs + 0xDB0);
    }
    return 0xFF;
}

#undef sPlayerConfigs

/* Return the float at +0x54 of a player's camera/viewport config; negative index selects the current player. */ float getPlayerCameraFloat54(long player) {
    /* Return the float field at offset 0x54 of the indexed player's camera/viewport config; a negative index selects the current player. */
    #define CurrentPlayerIndex sCurrentPlayerIndex /* -1 sentinel: use the current player */
    #define sPlayerConfigs playerFrameData /* array of 0xE0-byte per-player camera/viewport configs */
    if (player < 0) player = (long)CurrentPlayerIndex;
    return *(float *)((char *)sPlayerConfigs + player * 0xE0 + 0x54);
    #undef sPlayerConfigs
    #undef CurrentPlayerIndex
}

#define CurrentPlayerIndex sCurrentPlayerIndex /* -1 sentinel: use the current player */
#define sPlayerConfigs playerFrameData /* array of 0xE0-byte per-player camera/viewport configs */
/* Return the near-plane float at +0x4C of a player's 0xE0-byte config entry; a negative index selects the current player. */ float getPlayerNearPlane(long playerIndex) {
    /* Return the float at +0x4C of the given player's config entry (negative index means current player). */
    if (playerIndex < 0) playerIndex = (long)CurrentPlayerIndex;
    return *(float *)((char *)sPlayerConfigs + playerIndex * 0xE0 + 0x4C);
}
#undef CurrentPlayerIndex
#undef sPlayerConfigs

/* Returns the float at +0x50 of a player's 0xE0-byte config record; a negative
 * index selects the current player. */
/* Return the float at +0x50 of a player's config record (camera far plane); negative index selects the current player. */ float getPlayerFarPlane(long player) {
#define CurrentPlayerIndex sCurrentPlayerIndex /* -1 sentinel: use the current player */
#define sPlayerConfigs playerFrameData /* array of 0xE0-byte per-player camera/viewport configs */
    if (player < 0) player = (long)CurrentPlayerIndex;
    return *(float *)((char *)sPlayerConfigs + player * 0xE0 + 0x50);
#undef CurrentPlayerIndex
#undef sPlayerConfigs
}

/* Read a player's viewport rectangle (left/top/right/bottom) out of the
   0xE0-byte per-player frame configs; a negative index means the current player. */
void getPlayerViewportRect(long *outLeft, long *outTop, long *outRight, long *outBottom, long playerIndex) {
    long index = playerIndex;
    char *playerBase;
    if (index < 0) index = (long)sCurrentPlayerIndex;
    playerBase = (char *)playerFrameData + index * 0xE0;
    *outLeft = *(long *)(playerBase + 0x3C);
    *outTop = *(long *)(playerBase + 0x40);
    *outRight = *(long *)(playerBase + 0x44);
    *outBottom = *(long *)(playerBase + 0x48);
}

#pragma push
#pragma scheduling 603
float GetPlayerSpeed(long playerIndex) {
    /* Multiply the player's speed field (+0x38 of the 0xE0-byte config entry, negative
       index selects the current player) by a scale factor from {1,1,2,2} chosen by
       racer count - 1. */
#define CurrentPlayerIndex sCurrentPlayerIndex
#define sPlayerConfigs playerFrameData /* array of 0xE0-byte per-player camera/viewport configs */
#define sSpeedScaleTable lbl_802F99F8 /* per-racer-count speed scales: 1, 1, 2, 2 */
    long index = playerIndex;
    long scaleWords[4]; /* copy of sSpeedScaleTable, indexed below */
    long scaleIndex;
    char *playerBase;
    if (index < 0) index = (long)CurrentPlayerIndex;
    *(struct FourLongs *)scaleWords = *(struct FourLongs *)sSpeedScaleTable;
    scaleIndex = (long)sRacerCount - 1;
    playerBase = (char *)sPlayerConfigs + index * 0xE0;
    return *(float *)(playerBase + 0x38) * ((float *)scaleWords)[scaleIndex];
#undef CurrentPlayerIndex
#undef sPlayerConfigs

#undef sSpeedScaleTable
}
#pragma scheduling on
/* Return flag bit 0 of the player's 0x38-byte draw-list entry (negative index selects the current player). */ long GetPlayerEntryFlag(long playerIndex) {
    /* Return flag bit 0 of the player's 0x38-byte entry (negative selects the current player). */
    if (playerIndex < 0) playerIndex = (long)sCurrentPlayerIndex;
    return (*(unsigned long *)(sPlayerDrawListBase + playerIndex * 0x38 + 0x30)) & 1;
}

/* Return bit 1 of the player entry's flag word (+0x30 of its 0x38-byte draw-list entry; negative index selects the current player): the shown-only player mode flag read by drawPlayerVehicle. */ long GetPlayerEntryFlag1(long playerIndex) {
    /* Return flag bit 1 of the player's 0x38-byte entry (negative selects the current player). */
    if (playerIndex < 0) playerIndex = (long)sCurrentPlayerIndex;
    return (*(unsigned long *)(sPlayerDrawListBase + playerIndex * 0x38 + 0x30) >> 1) & 1;
}

/* Return flag bit 2 of the player's 0xE0-byte config entry at +0x6C (a negative index selects the current player). */
long GetPlayerConfigFlag2(long playerIndex) {
    if (playerIndex < 0) playerIndex = (long)sCurrentPlayerIndex;
    return (*(unsigned long *)((char *)playerFrameData + playerIndex * 0xE0 + 0x6C) >> 2) & 1;
}

/* Return flag bit 3 (interior-view enabled) of the player's 0xE0-byte config
   entry at +0x6C (a negative index selects the current player). */
/* Return flag bit 3 (interior-view enabled) of the player's 0xE0-byte config entry at +0x6C; a negative index selects the current player. */ long isInteriorViewEnabled(long playerIndex) {
#define CurrentPlayerIndex sCurrentPlayerIndex
#define sPlayerConfigs     playerFrameData
    if (playerIndex < 0) playerIndex = (long)CurrentPlayerIndex;
    return (*(unsigned long *)((char *)sPlayerConfigs + playerIndex * 0xE0 + 0x6C) >> 3) & 1;
#undef CurrentPlayerIndex
#undef sPlayerConfigs
}

extern void *gRacePhase;
/* Return the global race/game phase state gRacePhase (set via setRacePhase): 0 before start, 1 racing, 3 finishing. */
/* Return gRacePhase: 0 before start, 1 racing, 3 finishing (see setRacePhase). */ void* getRacePhase(void) {
    return gRacePhase;
}

/* Set the global race/game phase state gRacePhase (paired with the getRacePhase getter):
 * 0 before start, 1 racing, 3 finishing. */
/* Set the global race/game phase state gRacePhase (paired with the getRacePhase getter): 0 before start, 1 racing, 3 finishing. */ void setRacePhase(void *phase) {
    gRacePhase = phase;
}

#pragma opt_propagation off
  /* Randomize the global wind vector: XYZ within bounded ranges around 0 (normalized afterwards), then W (strength) in [0, 3). */ void randomizeWindDirection(void) {
    extern float randFloatInRange(long, float, float);
    extern float windDirection[];
    extern void PSVECNormalize(float *, float *);
    windDirection[0] = randFloatInRange(0, -1.0f, 1.0f);
    windDirection[1] = randFloatInRange(0, -0.33f, 0.33f);
    windDirection[2] = randFloatInRange(0, -1.0f, 1.0f);
    PSVECNormalize(windDirection, windDirection);
    windDirection[3] = randFloatInRange(0, 0.0f, 3.0f);
}
#pragma opt_propagation reset
/* Advances the global wind one step of its random walk.  gWind holds the unit
 * wind direction in [0..2] and its strength in [3] (getWindVector and getWindDirection
 * hand them to the cloth/wind users).  Every axis takes a random offset of
 * +/-0.05; when the vertical component leaves +/-WIND_MAX_SLOPE the two
 * horizontal axes are pushed outward, along the way they already point, by
 * OVERSHOOT_PUSH times the overshoot, and the vertical is clamped back.  The
 * direction is then renormalized and the strength takes a random step of
 * +/-0.2 kept inside [0,3].
 * The zComponent index assignment and the "push + 0" at the end produce no
 * instructions; they are what the original build keeps live, and dropping them
 * rotates the float registers the two correction paths use. */
/* Random-walks the global wind direction and strength each step, capping the vertical slope and renormalizing the unit direction. */ void updateWind(void)
{
  #define gWind          windDirection /* unit direction [0..2], strength [3] */
  #define WIND_MAX_SLOPE 0.33f        /* steepest vertical the wind may point */
  #define OVERSHOOT_PUSH lbl_80562DB4 /* 0.5f: push per unit of overshoot */
  float overshoot;
  unsigned short zComponent;
  float zAxis;
  float push;
  float xAxis;
  float amount; /* the +/-1 push factor, then the new wind strength */
  gWind[0] += randFloatInRange(0, -0.05f, 0.05f);
  gWind[1] += randFloatInRange(0, -0.05f, 0.05f);
  gWind[2] += randFloatInRange(0, -0.05f, 0.05f);
  if (gWind[1] > WIND_MAX_SLOPE)
  {
    overshoot = gWind[1] - WIND_MAX_SLOPE;
    push = overshoot * OVERSHOOT_PUSH;
    xAxis = gWind[0];
    if (xAxis > 0.0f)
    {
      amount = 1.0f;
    }
    else
    {
      amount = -1.0f;
    }
    gWind[0] = gWind[0] + (push * amount);
    zAxis = gWind[2];
    gWind[1] = WIND_MAX_SLOPE;
    if (zAxis > 0.0f)
    {
      amount = 1.0f;
    }
    else
    {
      amount = -1.0f;
    }
    gWind[zComponent = 2] = gWind[2] + (push * amount);
  }
  else
    if (gWind[1] < -WIND_MAX_SLOPE)
  {
    overshoot = -WIND_MAX_SLOPE - gWind[1];
    push = overshoot * OVERSHOOT_PUSH;
    xAxis = gWind[0];
    if (xAxis > 0.0f)
    {
      amount = 1.0f;
    }
    else
    {
      amount = -1.0f;
    }
    gWind[0] = gWind[0] + (push * amount);
    zAxis = gWind[2];
    gWind[1] = -WIND_MAX_SLOPE;
    if (zAxis > 0.0f)
    {
      amount = 1.0f;
    }
    else
    {
      amount = -1.0f;
    }
    gWind[2] = gWind[2] + (push * amount);
  }
  PSVECNormalize(gWind, gWind);
  amount = gWind[3] + randFloatInRange(0, -0.2f, 0.2f);
  amount = (3.0f < amount) ? 3.0f : amount;
  amount = (amount > 0.0f) ? amount : 0.0f;
  gWind[3] = amount;
  push = push + 0;
  #undef OVERSHOOT_PUSH
  #undef WIND_MAX_SLOPE
  #undef gWind
}
/* Scale the global unit direction (windDirection[0..2]) by its stored magnitude
 * (windDirection[3]) and write the resulting 3D vector to outVec. */
/* Scale the global unit wind direction by its stored magnitude and write the 3D vector to outVec. */ void getWindVector(float *outVec) {
    float magnitude = windDirection[3];
    outVec[0] = windDirection[0] * magnitude;
    outVec[1] = windDirection[1] * magnitude;
    outVec[2] = windDirection[2] * magnitude;
}

/* Copies the global wind direction vector into outDir and its magnitude into outMagnitude. */ void getWindDirection(float *outDir, float *outMagnitude) {
    // Copies the global unit direction (windDirection[0..2]) into outDir and its magnitude (windDirection[3]) into outMagnitude.
    outDir[0] = windDirection[0];
    outDir[1] = windDirection[1];
    outDir[2] = windDirection[2];
    outMagnitude[0] = windDirection[3];
}

#pragma scheduling off
/* Run per-frame shutdown/reset steps for several subsystems and clear related
 * state. */
/* Reset subsystems between scenes: shadow/smoke/effect resets, optional shutdown hook, stage-animation and tree-hit hooks, clear slot-config id cache and zero frame timing. */ void resetFrameSubsystems(void) {
    staticShadowFrameTeardown(); resetSmokeEffectManagers();
    if (sShutdownHook != 0) ((void (*)(void))sShutdownHook)();
    resetAllEffectSystems(); activateStageAnimations(); treeHitResetHook();
    memset(sSlotConfigIdCache, 0, 0x10);
    sLastFrameTime = lbl_80562DBC;
    sDeltaTimeSeconds = lbl_80562DBC;
}
/* Creation record of a wheel object ('WHLP'): header plus eight wheel
 * parameters. initWorldObject has writePhysicsDebugChunk copy `size` bytes of it into the
 * scene's object stream and keeps that stream offset in the object at +0x34. */
struct WheelInitRec {
    /* 0x00 */ long tag;  /* 'WHLP' */
    /* 0x04 */ long size; /* sizeof record = 0x28 */
    /* 0x08 */ float p08; /* 60.0 */
    /* 0x0C */ float p0C; /* 90.0 */
    /* 0x10 */ float p10; /* 15.0 */
    /* 0x14 */ float p14; /* 15.0 */
    /* 0x18 */ float p18; /* 18.0 */
    /* 0x1C */ float p1C; /* 500.0 */
    /* 0x20 */ float p20; /* 0.6 */
    /* 0x24 */ float p24; /* 0.8 */
};

#pragma scheduling on
/* Builds one of the truck's five wheel objects: fills its 'WHLP' creation
 * record, allocates the 0x84-byte object from the "wheel" pool and has
 * initWorldObject construct it from that record; the object then goes onto the
 * world object list (registerWorldObject, which takes it in r3, where the constructor
 * call above leaves it). */
void buildWheelObject(void) {
    struct WheelInitRec initRecord;
    void *wheelObject;

    initRecord.tag = 0x57484C50; /* 'WHLP' */
    initRecord.size = sizeof(initRecord);
    initRecord.p08 = 60.0f;
    initRecord.p0C = 90.0f;
    initRecord.p10 = 15.0f;
    initRecord.p14 = 15.0f;
    initRecord.p18 = 18.0f;
    initRecord.p1C = 500.0f;
    initRecord.p20 = 0.6f;
    initRecord.p24 = 0.8f;
    wheelObject = operatorNew(0x84, &lbl_8055AF24);
    if (wheelObject != 0) {
        initWorldObject(wheelObject, &initRecord);
    }
    ((void (*)(void))registerWorldObject)();
}

#pragma scheduling invalid_target
/* Build the race's panel object: fill its 'Panl' creation record (tag 'Panl', record size 8), allocate 0x7C bytes from the "MutableWob" pool, construct the object from that record and put it on the world object list. */ void buildPanelObject(void) {
    /* Allocate and initialize a panel object ("Panl") in the MutableWob pool. */
    long panelRecord[2];
    void *panelObject;
    memset(panelRecord, 0, 8);
    panelRecord[0] = 0x50616E6C;
    panelRecord[1] = 8;
    panelObject = ((void *(*)(int, void *))operatorNew)(0x7C, &lbl_80339CB4);
    if (panelObject != 0) initModelInstanceObject(panelObject, (long)panelRecord);
    ((void (*)(void))registerWorldObject)();
}
#pragma scheduling on
void buildMutablePartObject(void) {
    /* Builds one of the track's 0x40 mutable parts: fills its 'MUTP' creation
     * record (tag, record size and four float parameters), allocates the
     * 0x7C-byte object from the "MutableWob" pool and has initModelInstanceObject construct
     * it from that record (which appends the record to the object's parameter
     * stream); the object then goes onto the world object list (registerWorldObject,
     * which takes it in r3, where the constructor call above leaves it). */
    struct MutableWobInitRec {
        long tag;   /* 'MUTP' */
        long size;  /* byte size of this record */
        float p08;
        float p0C;
        float p10;
        float p14;
    } initRecord;
    void *partObject;

    initRecord.tag = 0x4D555450; /* 'MUTP' */
    initRecord.size = 0x18;
    initRecord.p08 = 100.0f;
    initRecord.p14 = 1000.0f;
    initRecord.p10 = 1000.0f;
    initRecord.p0C = 1000.0f;
    partObject = ((void *(*)(int, void *))operatorNew)(0x7C, &lbl_80339CB4 /* "MutableWob" pool */);
    if (partObject != 0) initModelInstanceObject(partObject, (long)&initRecord);
    ((void (*)(void))registerWorldObject)();
}
/* Find the mapping-table row whose CarType field matches carType; on a miss, log "world: Can't map CarType %d" and return the terminating (zero) row. */
/* Return the CarType mapping-table row (tag, carType, value) whose carType key matches; panic with "world: Can't map CarType %d" if the table ends first. */ void *getCarTypeMapEntry(long carType) {
    unsigned char *entry;
    long sentinel;
    entry = sCarTypeMap;
    goto load_sentinel;
check_key:
    if (*(long *)(entry + 4) == carType) goto done;
    entry = (unsigned char *)((long)entry + 0xC);
load_sentinel:
    sentinel = *(long *)entry;
    if (sentinel != 0) goto check_key;
done:
    if (sentinel == 0) {
        Abend_Panic(msgCantMapCarType, carType);
    }
    return entry;
}

extern int sprintf(char *, const char *, ...);
extern char lbl_804881E8[];
extern void invalidateIndex(void *);
extern void constructHeapVehicleRenderObject(void *, void *);
extern void constructVehicleRenderObject(void *, void *);
void fn_801E8F10(long arg0) {
    struct FullCtx {
        long w0, w1;
        unsigned char u08[0x10];
        unsigned char pad[0x50];
        struct Rec78 r;
        long idx;
        unsigned char tail[0x38];
    };
    long *e;
    struct FullCtx ctx;
    char *strBase;
    char *base;
    struct Rec78 * __restrict p;
    long i;
    unsigned long res;
    strBase = lbl_80339BA0;
    WaitForNamedResource(strBase + 0x178);
    WaitForNamedResource(strBase + 0x188);
    base = (char *)arg0 + 0x20;
    Abend_Log(strBase + 0x194, *(long *)(base + 0x3C0));
    p = (struct Rec78 *)base;
    for (i = 0; i < *(long *)(base + 0x3C0); p++, i++) {
        sprintf(lbl_804881E8, strBase + 0x1B0, i);
        PumpSystemTasks();
        updateProgressMessage(lbl_804881E8, lbl_80562DA0);
        {
            long t00 = p->tag;
            unsigned int t04 = p->b04, t05 = p->b05, t06 = p->b06, t07 = p->b07;
            unsigned int t08 = p->b08, t09 = p->b09, t0a = p->b0a, t0b = p->b0b;
            unsigned int t0c = p->b0c, t0d = p->b0d, t0e = p->b0e, t0f = p->b0f;
            unsigned int t10 = p->b10, t11 = p->b11, t12 = p->b12, t13 = p->b13;
            unsigned int t14 = p->b14, t15 = p->b15, t16 = p->b16, t17 = p->b17;
            unsigned int t18 = p->b18, t19 = p->b19, t1a = p->b1a, t1b = p->b1b;
            unsigned int t1c = p->b1c, t1d = p->b1d, t1e = p->b1e, t1f = p->b1f;
            unsigned int t20 = p->b20, t21 = p->b21, t22 = p->b22, t23 = p->b23;
            unsigned int t24 = p->b24, t25 = p->b25, t26 = p->b26, t27 = p->b27;
            unsigned int t28 = p->b28, t29 = p->b29, t2a = p->b2a, t2b = p->b2b;
            unsigned int t2c = p->b2c, t2d = p->b2d, t2e = p->b2e, t2f = p->b2f;
            unsigned int t30 = p->b30, t31 = p->b31, t32 = p->b32, t33 = p->b33;
            unsigned int t34 = p->b34, t35 = p->b35, t36 = p->b36, t37 = p->b37;
            unsigned int t38 = p->b38, t39 = p->b39, t3a = p->b3a, t3b = p->b3b;
            unsigned int t3c = p->b3c, t3d = p->b3d, t3e = p->b3e, t3f = p->b3f;
            unsigned int t40 = p->b40, t41 = p->b41, t42 = p->b42, t43 = p->b43;
            ctx.r.tag = t00;
            ctx.r.b04 = t04; ctx.r.b05 = t05; ctx.r.b06 = t06; ctx.r.b07 = t07;
            ctx.r.b08 = t08; ctx.r.b09 = t09; ctx.r.b0a = t0a; ctx.r.b0b = t0b;
            ctx.r.b0c = t0c; ctx.r.b0d = t0d; ctx.r.b0e = t0e; ctx.r.b0f = t0f;
            ctx.r.b10 = t10; ctx.r.b11 = t11; ctx.r.b12 = t12; ctx.r.b13 = t13;
            ctx.r.b14 = t14; ctx.r.b15 = t15; ctx.r.b16 = t16; ctx.r.b17 = t17;
            ctx.r.b18 = t18; ctx.r.b19 = t19; ctx.r.b1a = t1a; ctx.r.b1b = t1b;
            ctx.r.b1c = t1c; ctx.r.b1d = t1d; ctx.r.b1e = t1e; ctx.r.b1f = t1f;
            ctx.r.b20 = t20; ctx.r.b21 = t21; ctx.r.b22 = t22; ctx.r.b23 = t23;
            ctx.r.b24 = t24; ctx.r.b25 = t25; ctx.r.b26 = t26; ctx.r.b27 = t27;
            ctx.r.b28 = t28; ctx.r.b29 = t29; ctx.r.b2a = t2a; ctx.r.b2b = t2b;
            ctx.r.b2c = t2c; ctx.r.b2d = t2d; ctx.r.b2e = t2e; ctx.r.b2f = t2f;
            ctx.r.b30 = t30; ctx.r.b31 = t31; ctx.r.b32 = t32; ctx.r.b33 = t33;
            ctx.r.b34 = t34; ctx.r.b35 = t35; ctx.r.b36 = t36; ctx.r.b37 = t37;
            ctx.r.b38 = t38; ctx.r.b39 = t39; ctx.r.b3a = t3a; ctx.r.b3b = t3b;
            ctx.r.b3c = t3c; ctx.r.b3d = t3d; ctx.r.b3e = t3e; ctx.r.b3f = t3f;
            ctx.r.b40 = t40; ctx.r.b41 = t41; ctx.r.b42 = t42; ctx.r.b43 = t43;
        }
        {
            unsigned int t44 = p->b44, t45 = p->b45, t46 = p->b46, t47 = p->b47;
            unsigned int t48 = p->b48, t49 = p->b49, t4a = p->b4a, t4b = p->b4b;
            unsigned int t4c = p->b4c, t4d = p->b4d, t4e = p->b4e, t4f = p->b4f;
            unsigned int t50 = p->b50, t51 = p->b51, t52 = p->b52, t53 = p->b53;
            unsigned int t54 = p->b54, t55 = p->b55, t56 = p->b56, t57 = p->b57;
            unsigned int t58 = p->b58, t59 = p->b59, t5a = p->b5a, t5b = p->b5b;
            unsigned int t5c = p->b5c, t5d = p->b5d, t5e = p->b5e, t5f = p->b5f;
            unsigned int t60 = p->b60, t61 = p->b61, t62 = p->b62, t63 = p->b63;
            long t64 = p->a64, t68 = p->a68, t6c = p->a6c;
            unsigned int t70 = p->c70;
            long t74 = p->a74;
            ctx.r.b44 = t44; ctx.r.b45 = t45; ctx.r.b46 = t46; ctx.r.b47 = t47;
            ctx.r.b48 = t48; ctx.r.b49 = t49; ctx.r.b4a = t4a; ctx.r.b4b = t4b;
            ctx.r.b4c = t4c; ctx.r.b4d = t4d; ctx.r.b4e = t4e; ctx.r.b4f = t4f;
            ctx.r.b50 = t50; ctx.r.b51 = t51; ctx.r.b52 = t52; ctx.r.b53 = t53;
            ctx.r.b54 = t54; ctx.r.b55 = t55; ctx.r.b56 = t56; ctx.r.b57 = t57;
            ctx.r.b58 = t58; ctx.r.b59 = t59; ctx.r.b5a = t5a; ctx.r.b5b = t5b;
            ctx.r.b5c = t5c; ctx.r.b5d = t5d; ctx.r.b5e = t5e; ctx.r.b5f = t5f;
            ctx.r.b60 = t60; ctx.r.b61 = t61; ctx.r.b62 = t62; ctx.r.b63 = t63;
            ctx.r.a64 = t64; ctx.r.a68 = t68; ctx.r.a6c = t6c;
            ctx.r.c70 = t70;
            ctx.r.a74 = t74;
        }
        ctx.idx = (int)i;
        e = (long *)getCarTypeMapEntry(ctx.r.tag);
        ctx.w1 = e[2];
        ctx.w0 = e[0];
        memset((void *)ctx.pad, 0, 0x50);
        invalidateIndex((char *)&ctx + 0x58);
        switch (p->tag) {
        case 0x53:
            res = ((int (*)(int, void *))operatorNew)(0x4E4, strBase + 0x1C0);
            if (res) ((void (*)(int, void *, void *))constructHeapVehicleRenderObject)(res, (void *)&ctx, p);
            break;
        default:
            res = ((int (*)(int, void *))operatorNew)(0x4E4, strBase + 0x1D0);
            if (res) ((void (*)(int, void *, void *))constructVehicleRenderObject)(res, (void *)&ctx, p);
            break;
        }
        ((void (*)(void))registerWorldObject)();
    }
}

#pragma scheduling on
/* Zero a 0x3F8-byte state/context block and return the same pointer. */
/* Zero the 0x3F8-byte MSingle event-frame context block and return the same pointer. */ void *resetEventContext(void *context) {
    memset(context, 0, 0x3F8);
    return context;
}
#pragma scheduling on
// Builds the scene's physics objects and registers each one (registerWorldObject): the truck's
// five wheels, one object per record in the track data, then the track's panels and
// mutable parts, all created through the game's tagged MemAlloc pools.
/* Builds the scene's physics objects: the truck's five wheels, one object per track record, the track's panels and mutable parts, each registered via registerWorldObject. */ void buildScenePhysicsObjects(long sceneData) {
    long i;

    for (i = 0; i < 5; i++) buildWheelObject();    // 'WHLP' wheel objects, "wheel" pool
    PumpSystemTasks();                            // finish pending work, run queued callbacks
    fn_801E8F10(sceneData);                   // the objects placed by the track's records
    for (i = 0; i < 0xC; i++) buildPanelObject();  // 'Panl' objects, "MutableWob" pool
    for (i = 0; i < 0x40; i++) buildMutablePartObject(); // 'MUTP' objects, "MutableWob" pool
}
#pragma push
#pragma processor 750
void drawCourseModel(void) {
    extern double fmodThunk(double, double);
    extern float getWorldScaleFactor(void);
    extern void MRModel_SubmitInstanceWithBoneCull(long, float *, long, float, float, float);
    extern double lbl_80562E10;
    extern float lbl_80562E18;
#define sCarEntries gCarEffectIdTable        /* 8 car-manager slots */
#define sCurrentPlayer sCurrentPlayerIndex     /* player this pass draws */
#define sOne lbl_80562DD4               /* 1.0f */
#define sZero lbl_80562DBC              /* 0.0f */
#define sScrollPeriod lbl_80562E10      /* 1.0: fmod period of the X scroll offset */
#define sDrawMargin lbl_80562E18        /* 50.0f: draw-distance margin for the model submit */
    /* Draw the course model created at track setup (sCourseModelHandle): an
     * identity 3x4 matrix whose Y translation is the current player's car height,
     * an X offset scrolled by the game time and a Y offset of -height/16,
     * submitted with a draw type chosen from the scene flags. */
    float transformMtx[12];
    double offsetX, offsetY, baseY;
    float gameTime;
    long sceneFlags;
    unsigned long carIndex;
    char *carEntry;
    long drawType;
    if (sCourseModelHandle != -1) {
        transformMtx[1] = sZero;
        transformMtx[0] = sOne;
        transformMtx[2] = sZero;
        transformMtx[3] = sZero;
        transformMtx[4] = sOne;
        transformMtx[5] = sZero;
        transformMtx[6] = sZero;
        transformMtx[7] = sZero;
        transformMtx[8] = sOne;
        transformMtx[9] = sZero;
        transformMtx[10] = sZero;
        transformMtx[11] = sZero;
        gameTime = ((float (*)(float))getGameTimeSeconds)(sOne);
        offsetX = sOne - (float)fmodThunk(gameTime, sScrollPeriod);
        baseY = sZero;
        carIndex = GetPlayerCarIndex((long)sCurrentPlayer);
        if (carIndex < 8) carEntry = sCarEntries[carIndex];
        else carEntry = 0;
        transformMtx[10] = *(float *)(carEntry + 0x2c);
        offsetY = (float)baseY - transformMtx[10] / getWorldScaleFactor();
        sceneFlags = *(long *)((char *)getSceneState() + 0x10);
        drawType = 2;
        if (sceneFlags & 2) drawType = 1;
        MRModel_SubmitInstanceWithBoneCull(sCourseModelHandle, transformMtx, drawType, offsetX, offsetY, sDrawMargin);
    }
#undef sCarEntries
#undef sCurrentPlayer
#undef sOne
#undef sZero
#undef sScrollPeriod
#undef sDrawMargin
}
#pragma pop
extern void *getValueFile(void);
extern void releaseValueFile(void *);
extern int strcollThunk(const char *, const char *, int);
extern float getGroundHeightAndNormal(long, float, float);
extern double mslSqrt(float);
extern void createStaticObjectInstance(void *, void *, long);
extern long mrModelCreateFromPath(void *, long, long);
extern int strcmp(const char *, const char *);
extern char *strstr(const char *, const char *);
extern float PSVECMag(float *);
extern void PSVECCrossProduct(float *, float *, float *);
extern void boundedSprintf(void *, long, const char *, ...);
extern char sBoxShapeVtable[];
extern char lbl_8055AF2C[6];
extern char lbl_8055AF34[5];
extern char lbl_8055AF3C[5];
extern char lbl_8055AF44[7];
extern char lbl_8055AF4C[7];
extern char lbl_8055AF58[8];
extern char lbl_8055AF60[8];
extern float lbl_80562DB4;
extern const float lbl_80562DF0;
extern float lbl_80562E1C;
extern const float lbl_80562E20;
#pragma push
#pragma dont_inline off
#pragma cplusplus on
struct WallVec2 {
    float x, y;
    inline WallVec2& operator=(const WallVec2& o) { x = o.x; y = o.y; return *this; }
};
struct WallVec3 {
    float x, y, z;
    inline WallVec3& operator=(const WallVec3& o) { x = o.x; y = o.y; z = o.z; return *this; }
    inline WallVec3 lerp(const WallVec3& o, float t) const {
        WallVec3 r;
        r.x = x + t * (o.x - x);
        r.y = y + t * (o.y - y);
        r.z = z + t * (o.z - z);
        return r;
    }
};
struct WallMtx { WallVec3 right, up, dir, pos; };
#pragma push
#pragma dont_inline off
#pragma cplusplus on
extern "C" void fn_801E96D8(long arg0)
{
    struct SlotObj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual long getString(const char *, long);
    };
    struct ValueNode {
        virtual const char *getName();
        virtual long hasKey(const char *);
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
        virtual WallVec2 getVec2(const char *);
    };
    struct ValueFile {
        virtual void v0();
        virtual ValueNode *getNode(long);
    };
    struct BoxShape {
        virtual void v0();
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
        virtual void setType(long);
    };
    struct PosHelper {
        static inline void initFrom2DVal(WallVec3 &dst, WallVec2 src) {
            dst.y = 0.0f;
            dst.x = src.x;
            dst.z = src.y;
            dst.y = getGroundHeightAndNormal(0, src.x, src.y);
        }
        static inline void initFrom2DRef(WallVec3 &dst, const WallVec2 &src) {
            dst.x = src.x;
            dst.y = 0.0f;
            dst.z = src.y;
            dst.y = getGroundHeightAndNormal(0, src.x, src.y);
        }
    };

    void *contestSlot;
    char *sbase;
    ValueFile *valueFile;
    ValueNode *node;
    long idx;
    long hasLine;
    long done;
    long pointIdx;
    long count;
    long hasPoint;
    long isReverse;
    float halfLen;
    void *vol;
    WallMtx mtx;
    WallVec3 prevPos;
    char keyBuf[16];
    WallVec3 curPos;
    WallVec3 mid;

    sbase = lbl_80339BA0;
    contestSlot = (void *)getContestSlotEntry(*(long *)(arg0 + 0x3E4));
    if ((*(SlotObj **)((char *)contestSlot + 0x20))->getString(sbase + 0x1DC, 0) != 0)
    {
        valueFile = (ValueFile *)getValueFile();
        idx = 0;
        node = valueFile->getNode(0);
        while (node != 0)
        {
            isReverse = strcollThunk(node->getName(), lbl_8055AF2C, 5) == 0;
            strcollThunk(node->getName(), lbl_8055AF34, 4);
            hasLine = strstr(node->getName(), lbl_8055AF3C) != 0;
            if (strcmp(node->getName(), lbl_8055AF44) != 0 &&
                node->hasKey(lbl_8055AF4C) != 0)
            {
                done = 0;
                pointIdx = 1;
                count = 0;
                PosHelper::initFrom2DVal(prevPos, node->getVec2(lbl_8055AF4C));
                do
                {
                    WallVec2 next2d;
                    boundedSprintf(keyBuf, 16, lbl_8055AF58, pointIdx);
                    hasPoint = 1;
                    if (node->hasKey(keyBuf) != 0)
                    {
                        next2d = node->getVec2(keyBuf);
                    }
                    else
                    {
                        if (!hasLine)
                        {
                            next2d = node->getVec2(lbl_8055AF4C);
                        }
                        else
                        {
                            hasPoint = 0;
                        }
                        done = 1;
                    }
                    if (hasPoint)
                    {
                        PosHelper::initFrom2DRef(curPos, next2d);

                        mid.z = curPos.z + 0.5f * (prevPos.z - curPos.z);
                        mid.y = curPos.y + 0.5f * (prevPos.y - curPos.y);
                        mid.x = curPos.x + 0.5f * (prevPos.x - curPos.x);
                        mtx.pos = mid;
                        mtx.dir.z = curPos.z - prevPos.z;
                        mtx.dir.y = 0.0f;
                        mtx.dir.x = curPos.x - prevPos.x;
                        halfLen = PSVECMag((float *)&mtx.dir) / 2.0f;
                        PSVECNormalize((float *)&mtx.dir, (float *)&mtx.dir);
                        mtx.up.x = 0.0f;
                        mtx.up.y = 1.0f;
                        mtx.up.z = 0.0f;
                        PSVECCrossProduct((float *)&mtx.up, (float *)&mtx.dir, (float *)&mtx.right);
                        mtx.pos.y += 125.0f;
                        if (isReverse)
                        {
                            mtx.right.x *= -1.0f;
                            mtx.right.y *= -1.0f;
                            mtx.right.z *= -1.0f;
                            mtx.dir.x *= -1.0f;
                            mtx.dir.y *= -1.0f;
                            mtx.dir.z *= -1.0f;
                        }
                        vol = operatorNew(0x38, lbl_8055AF60);
                        if (vol != 0)
                        {
                            *(long *)((char *)vol + 0xC) = 0;
                            *(long *)((char *)vol + 0x4) = 0;
                            *(long *)((char *)vol + 0x8) = 0;
                            *(long *)((char *)vol + 0x18) = 0x424F5820;
                            *(float *)((char *)vol + 0x10) = 0.0f;
                            *(float *)((char *)vol + 0x14) = 0.0f;
                            *(long *)((char *)vol + 0x20) = 100;
                            *(long *)((char *)vol + 0x1C) = 0;
                            *(void **)vol = sBoxShapeVtable;
                            *(float *)((char *)vol + 0x24) = lbl_80562DF0;
                            *(float *)((char *)vol + 0x28) = lbl_80562E20;
                            *(float *)((char *)vol + 0x2C) = halfLen;
                            *(long *)((char *)vol + 0x34) = 0;
                            *(float *)((char *)vol + 0x30) = lbl_80562DF0 + (float)mslSqrt(lbl_80562DF0 * lbl_80562DF0 + lbl_80562E20 * lbl_80562E20 + halfLen * halfLen);
                        }
                        ((BoxShape *)vol)->setType(0x3EA);
                        createStaticObjectInstance(vol, &mtx, -1);
                        pointIdx += 1;
                        count += 1;
                        prevPos = curPos;
                    }
                    PumpSystemTasks();
                } while (!done);
                Abend_Log(sbase + 0x1E8, count, node->getName());
            }
            idx += 1;
            node = valueFile->getNode(idx);
        }
        releaseValueFile(valueFile);
    }
    {
        long modelPath = (*(SlotObj **)((char *)contestSlot + 0x20))->getString(sbase + 0x204, 0);
        if (modelPath != 0)
        {
            sCourseModelHandle = mrModelCreateFromPath((void *)modelPath, 0, 0);
        }
    }
}
#pragma pop
/* Release the loaded course model, if one is loaded, then clear its handle. */ void releaseCourseModel(void) {
    /* Release the current model, if one is loaded, then clear its handle. */
    long modelHandle = sCourseModelHandle;
    if (modelHandle != -1) MRModel_ReleaseModel(modelHandle);
    sCourseModelHandle = -1;
}

extern unsigned char sPlayerDrawListBase[];
