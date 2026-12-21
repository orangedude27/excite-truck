// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void shutdownEBSceneContext(void);
extern void stepEBWithoutScene(void);
extern void stepEBScene(void);
extern void setRenderScaleXSquared(float);
extern void loadEBResource(void *);
extern const float sTrackGrfDefaultScale;
extern char sTrackGrfResourceName[];
#pragma scheduling on
/* Initialize the track.grf resource by setting its default EB scale to 2.0 and loading "track.grf". */
void initTrackGrfResource(void) {
    setRenderScaleXSquared(sTrackGrfDefaultScale);
    loadEBResource(sTrackGrfResourceName);
}

/* Shut the "track.grf" EB resource down: tail-call the shared EB teardown
 * (shutdownEBSceneContext), which releases the two resource handles gSoundModelHandle and
 * gParamModelHandle, then destroys the gEBContext singleton gEBSceneContext and
 * frees its block -- or, when no context is loaded, brings down the whole
 * list of engine subsystems (runUIFallbackCleanup) instead. */
/* Shut down the "track.grf" EB resource by tail-calling the shared EB teardown. */ void shutdownTrackGrf(void) {
    shutdownEBSceneContext();
}

#pragma dont_inline on
/* Initialize the track.grf EB resource (default parameter value and resource load), then report success. */
/* Initialize the track.grf EB resource (default scale + load) and report success. */ int initializeTrackGrf(void) {
#define InitTrackGrf initTrackGrfResource
    InitTrackGrf();
    return 1;
#undef InitTrackGrf
}

/* Release the "track.grf" EB resource: the shutdown half of the pair whose init
 * is initTrackGrfResource / initializeTrackGrf.  Tail-calls shutdownTrackGrf (-> shutdownEBSceneContext), which
 * releases the two resource handles gSoundModelHandle / gParamModelHandle, clears the
 * 24-entry cached subsystem table gEBCachedValues and frees the EB context
 * gEBSceneContext (or resets the UI subsystems when there is none).  The race's
 * WorldEndCommon (endWorldCommon) calls this while tearing the world down. */
/* Release the "track.grf" EB resource: tail-calls shutdownTrackGrf (the shutdown half of initializeTrackGrf). */ void releaseTrackGrf(void) {
#define ReleaseTrackGrf shutdownTrackGrf
    ReleaseTrackGrf();
#undef ReleaseTrackGrf
}

/* Scene step for the case where no EB scene context (gEBContext,
 * gEBSceneContext) is loaded: tail-call stepEBWithoutScene, which ticks the UI
 * (refreshWaveGridFromActiveEntry) and, when the UI flag sRacerCount is 1, hands the current
 * player's progress (player config +0x34, getPlayerProgress) to the active screen
 * object (renderWaterReflection).  The per-frame scene step stepSceneFrame calls it
 * before stepSceneWithEBContext, which does the same for the loaded-context case. */
/* No-EB-context scene step: tail-call stepEBWithoutScene (UI tick + single-player progress apply). */ void stepSceneWithoutEBContext(void) {
#define StepEBWithoutScene stepEBWithoutScene
    StepEBWithoutScene();
#undef StepEBWithoutScene
}

/* Per-frame scene step for the loaded-context case: tail-call stepEBScene,
 * which runs the engine update sequence while the EB scene context
 * (gEBContext, gEBSceneContext) exists -- subsystem refresh, the projection
 * setup picked by the camera-mode flag (isFixedViewMode) and the scene object
 * tick -- or, with no context loaded, the menu-side update drawFallbackScene.
 * stepSceneFrame calls it after its sibling step for the empty case,
 * stepSceneWithoutEBContext. */
/* Per-frame scene step with a loaded context: tail-call stepEBScene. */ void stepSceneWithEBContext(void) {
#define StepEBScene stepEBScene
    StepEBScene();
#undef StepEBScene
}

