// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_80128668(void *);
/* Clear the object's three header words, then free it when deleteFlag > 0 (deleting-destructor helper); returns the object pointer. */ void *cleanupGlobalObject(void *obj, int deleteFlag) {
    /* Clears a 3-word object and optionally deletes it. */
    if (obj != 0) {
        if (obj != 0) {
            *(int *)obj = 0;
            *((int *)obj + 1) = 0;
            *((int *)obj + 2) = 0;
        }
        if (deleteFlag > 0)
            fn_80128668(obj);
    }
    return obj;
}

/* No-op reset hook called from resetTruckFromSetup with the object and its +0x1EC
 * subobject pointer; this build leaves it empty. */
/* No-op reset hook called from resetTruckFromSetup with the object and its +0x1EC subobject pointer. */ void truckEmptyResetHook(void) {}

/* No-op teardown hook called with the object from its destructor in
 * text_801A520C_ (just after the vtable is reinstalled); this build leaves it empty. */
/* No-op teardown hook called with the object from its destructor, just after the vtable is reinstalled. */ void truckEmptyTeardownHook(void) {}

/* No-op hook called at the end of the camera/vehicle state reset (initCameraState)
 * with the object, its tracked-object slot (+0x1EC) and a scalar value (1.0);
 * this build leaves it empty. */
/* No-op hook called at the end of initCameraState with the object, its tracked-object slot (+0x1EC) and a scalar value. */ void truckEmptyCameraStateHook(void *object, int objectSlot, float scalarValue) {}

/* No-op teardown hook called from the destructor destroyNetCar (text_801A6370_.c)
 * just after the vtable is reinstalled and before the owned buffer at +0x2700
 * is released; this build leaves it empty. */
/* No-op teardown hook called from destroyNetCar just after the vtable is reinstalled and before the owned buffer at +0x2700 is released. */ void netCarEmptyTeardownHook(void) {}

/* No-op per-frame loop-start subsystem hook: called first in the main-loop
 * iteration AppMain, paired with endFrameHook at its end; this build leaves
 * it empty. */
/* No-op per-frame loop-start subsystem hook: called first in the main-loop iteration AppMain, paired with endFrameHook at its end; this build leaves it empty. */ void beginFrameHook(void) {}

/* No-op per-frame loop-end subsystem hook: paired with beginFrameHook at the
 * start of each main-loop iteration (AppMain); this build leaves it empty. */
/* No-op per-frame loop-end subsystem hook: paired with beginFrameHook at the start of each main-loop iteration (AppMain). */ void endFrameHook(void) {}

/* No-op MP-client stub: called from the restart menu's "stop" path (handleGameLoopMenuConfirm)
   when the client wants a restart but is not running; this build has no MP client. */
/* No-op MP-client stub: called from the restart menu's "stop" path (handleGameLoopMenuConfirm) when the client wants a restart but is not running; this build has no MP client. */ void mpClientRestartStub(void) {}

/* No-op MP-client stub taking a mode/flags argument (called with 2 from the
   game-loop restart menu in handleGameLoopMenuConfirm); this build has no MP client. */
/* No-op MP-client stub taking a mode/flags argument (called with 2 from handleGameLoopMenuConfirm); this build has no MP client. */ void mpClientEmptyModeStub(int mode) {
}

/* Stub getter, always 0: the third memory figure of the debug "info" blocks,
 * filled in next to the two heap "bytes used" counters read by getHeapRingAllocBytes
 * (callers: the "msingle:do_event()" report and the track-editor screen). */
/* Stub getter, always 0: third memory figure of the debug info blocks, next to the two getHeapRingAllocBytes counters. */ int getHeapRingThirdFigureStub(void) { return 0; }

/* No-op MP-client session-reset stub: called from the game init/reset pass
 * (resetRaceScene) with a pointer to the session block at gGameState+0x32F0.
 * Other builds clear per-player session state here; this build has no MP client. */
/* No-op MP-client session-reset stub: called from the game init/reset pass with a pointer to the session block at gGameState+0x32F0; this build has no MP client. */ void mpClientEmptySessionResetStub(int *sessionState) {
}

/* MP-client query stub: always answers 0 ("wants restart" is false). */
/* Stubbed query used by game-loop/menu handlers: always answers 0, so "wants restart" is false. */ int gameLoopWantsRestart(void) {
    return 0;
}

/* MP-client query stub: always answers 0 (false / nothing to report). */
/* MP-client stub query: always reports the mp client as not running (0), so callers take their offline branch. */ int mpClientIsRunning(void) { return 0; }

/* No-op stub: invoked in the state-0xD setup sequence of startupGameSession, alongside
   the other subsystem hooks; this build leaves it empty. */
/* No-op setup-sequence hook called during game init (after setActiveGameState, alongside setHeapVerboseFlag/resumeSoundManager/resetSoundSystem); part of the MP-client/subsystem hook cluster, empty in this build. */ void mpClientSetupStub(void) {}

/* No-op stub: called during startup subsystem initialization in shutdownGameSession;
   this build leaves it empty. */
/* No-op MP-client stub: shutdown-side counterpart of mpClientSetupStub, called from shutdownGameSession among the subsystem hooks; this build leaves it empty. */ void mpClientEmptyShutdownStub(void) {}

/* CarMgr query stub: always answers 0 (false), so CAR_TYPE_R ('R') cars are never in play in this build. */
/* Stubbed query used by game-loop/menu handlers: always answers 0, so "wants restart" is false. */ int isRCarInPlay(void) { return 0; }

/* No-op per-step subsystem hook: called from the main game step (fn_80177F40)
 * alongside the other subsystem update hooks, after clearing gGameState+0x2E0.
 * This build leaves it empty. */
/* No-op per-step subsystem hook called from the main game step alongside the other update hooks; empty in this build. */ void stepEmptySubsystemHook(void) {}

/* No-op stub: called near the end of fn_80177F40's state transition; this build
   leaves it empty. */
/* No-op per-step subsystem hook: the main game step fn_80177F40 calls it right after applyPendingDeityUpdates, before the physics-listener update and frame-count advance. */ void noopPostDeityUpdateHook(void) {}

/* No-op scene-init subsystem hook: called from the scene setup sequence
 * (beginWorldCommon) with the scene-data pointer; this build leaves it empty. */
/* No-op scene-init subsystem hook: called from the scene setup sequence (beginWorldCommon) with the scene-data pointer; this build leaves it empty. */ void worldSceneInitStub(void *sceneData) {}

/* No-op subsystem-shutdown stub: called from WorldEndCommon (endWorldCommon)
 * among the race-subsystem teardown hooks; this build leaves it empty. */
/* No-op race-subsystem teardown hook: called from endWorldCommon (WorldEndCommon) among the race teardown hooks; this build leaves it empty. */ void worldEndEmptyTeardownHook(void) {}

/* No-op stub in the MP-client/subsystem hook cluster; unreferenced in this build. */
/* No-op stub in the MP-client/subsystem hook cluster; unreferenced in this build (named by address suffix). */ void noopStub80265D94(void) {}

/* Camera move-follow blend-parameter query stub: returns null in this build,
 * so callers fall back to fully blending the camera with 1.0 factors. */
/* Stubbed camera blend-parameter query: returns null, so callers fully blend the camera with 1.0 factors. */ float *getMoveBlendParams(void) {
    return 0;
}

