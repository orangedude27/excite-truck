// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
extern u8 sActivePhysicsCommand[12];
extern char physicsReadyFlag;
extern void *lbl_8055A2F0;
extern s32 lbl_8055E3D8;
extern f32 lbl_8055A3A0;
extern f32 lbl_80561B18;
extern char *strcpy(char *, const char *);
extern s32 MemStream_create(s32);
extern s32 MemStreamPtr_create(void);
extern void MemStreamPtr_rewind(void);
extern void invalidateWeatherParameters(void);
extern void resetTerrainWeightsAlias(void);
extern void initDriverSystem(void);
extern void noopPhysicsInitHook(void);
extern void registerWorldEventDebugDrawHandler(void);
extern void resetEntryRegistry(void);
extern void notifyAllPhysicsListeners(void);
extern void *sRequestedPhysicsMode;
extern void __AXDSPInitCallback_801769E0(void);
extern u8 lbl_8055E3E4;
extern char lbl_803316B4[];
extern char msgUnregisterNotRegistered[];
int isPhysicsFadeActive(void);
void applyPhysicsCommandNow(void);
void startPhysicsFadeOut(void);
void completePhysicsFade(void);
void armPhysicsFadeOut(void);

extern void bumpRaceStepCount(void);
extern u8 sPhysicsFadeState[];
extern s32 lbl_804303D4[];
extern void disableArenaEvent(void);
extern void setArenaEventReplayFlag(void);
extern s32 isReplayModeActive(void);
extern void setGameFrameCount(s32);
extern void applyPendingPhysicsCommand(void);
extern s32 KERNEL_GetTimeMs();
extern void completePhysicsFadeOut(void);
extern void completeSceneChangeFade(void);
extern f32 gGlobalTimeScale;
extern s32 gFrameCount;
extern f32 sCurrentGameTime;
extern f32 lbl_80561B20;
extern f32 animLerpFraction;
extern f32 lbl_80561B1C;
extern s32 gSoundInitState;
void soundStartResetNoopHook(void);
extern s32 physicsDebugStreamOffset;
extern u32 lbl_8055E3F8;
extern s32 sPhysicsDebugStream;
extern s32 sPhysicsState;
extern u8 sPostRacePhysicsPending;
extern char sPhysFaderRestartMsg[];
extern void Abend_Log(const char *, ...);
extern char lbl_803316EC[];
extern char lbl_8033170C[];
extern f32 sPrevPhysFrameTime;
extern f32 kMaxPhysFrameDelta;
extern f32 kMinPhysFrameDelta;
s32 MemStreamPtr_writeWord(s32, s32);
s32 MemStreamPtr_write(s32, void *, s32);
s32 getMessageDataSize(s32);
__declspec(section ".data") extern u8 lbl_80430418;
extern u32 jumptable_8033182C[];
extern const char lbl_80331810[];
extern char sSceneChangePending;
extern void notifyVmemTickStart(s32);
extern void swapCarStatePairTmp(u32, u32);
extern void fn_80178DD4(void);
extern void runCatchUpFrameUpdates(void);
extern void startRaceStepSequence(void);
extern void globalShutdown(void);
extern void runPostRaceObjectUpdates(void);
extern void enterRaceFinishingPhase(void);
void stepPhysicsStateMachine(void);
void Abend_Panic(const char *, ...);
s32 updateDriverControls(f32);
void startRaceRestartFadeOut(void);
extern void completeRaceRestartFadeOut(void);
extern s32 MemStreamPtr_tell(s32);
extern s32 MemStream_destroy(s32);
extern s32 MemStreamPtr_destroy(s32);
extern void noopPhysicsShutdownHook(void);
extern void unregisterWorldEventHandler(void);
extern void emptyPhysicsTeardownHandler(void);
extern void shutdownDriverInterfaces(void);
extern void markWeatherParametersStale(void);
extern void shutdownPhysicsListeners(void);
extern void notifyPhysicsListeners(void);
extern void armPhysicsFadeIn(void);
extern s32 allocMixerVolumeHandle(s32);
extern s32 sPhysicsWorkStream;
extern s32 sPhysicsMixerHandle;
extern s32 lbl_8055A2F8;
extern char sPhysicsDebugStrings[];
extern char lbl_803315C8[];
extern u8 sPhysicsModuleActive;
extern u64 KERNEL_GetTimeUs(void);
extern void KERNEL_WaitMilliseconds(s32);
extern f32 getScaledFrameCountdown(void);
extern f32 int64ToFloat(u32, u32);
extern void *updateRaceStateBuffer(void);
extern s32 stepFaderAndApplyVolume(void);
extern void fadeValueTowardMax(s32 *);
extern f32 lbl_8055E3D0;
extern f32 lbl_80561B30;
extern f32 lbl_80561B34;
extern f32 lbl_80561B40;
/* The phys-fader.  A physics mode change that is not applied at once first
 * fades the game out: the request arms this block, stepPhysFade and stepFaderAndApplyVolume
 * move `alpha` towards 0xFF every tick, and once it has sat there for `hold`
 * ticks the mode goes to FADE_MODE_DONE (or FADE_MODE_IDLE when fading back
 * in) and `onDone` runs -- that is where the pending command is applied. */
typedef struct FadeState {
    s32 lastTime;         /* 0x00: gFrameCount of the last step of the ramp */
    s32 lastTick;         /* 0x04: KERNEL_GetTimeMs() the ramp last moved on */
    s32 hold;             /* 0x08: ticks to sit at the end of the ramp */
    s32 mode;             /* 0x0C: FADE_MODE_* state of the ramp */
    void (*onDone)(void); /* 0x10: run when the ramp reaches its end */
    u8 alpha;             /* 0x14: 0..0xFF position in the ramp */
} FadeState;

#define FADE_MODE_IDLE  0 /* nothing fading */
#define FADE_MODE_IN    1 /* fading back in */
#define FADE_MODE_OUT   2 /* fading out; the request is not applied yet */
#define FADE_MODE_DONE  3 /* faded out, request applied */
#define sFadeState      sPhysicsFadeState /* the module's one FadeState */
#define fader           (*(FadeState *)sFadeState) /* ... reached by field name */
#define sPhysicsFlag    physicsReadyFlag /* physics module is up (isPhysicsReady); picks the fader's time base */
#define sFrameCount     gFrameCount /* global frame/tick counter */
#define FADE_FULL       0xFF         /* alpha at the end of the ramp == fully faded */
#define FADE_FROZEN     0xFA         /* alpha an outgoing fade is held at while the Home menu is open */
#define HOME_MENU_HOLD  7            /* steps to sit at the end of the ramp before its callback may fire */
#define RAMP_MS         750          /* ms the whole ramp takes once the physics module is up */
#define RAMP_MS_MAX     0x21         /* ... counting at most 33 ms per step */
#define RAMP_FRAMES_MAX 2            /* ... and at most 2 frames per step while it is down */
#define TIME_SCALE_NONE lbl_80561B1C /* 1.0f: no time scaling outside gameplay */
#define TIME_SCALE_MIN  lbl_80561B30 /* 0.001f: floor for the time scale */
#define sSmoothedInitMs lbl_8055E3D0 /* EMA-smoothed init duration in ms (waitForPhysicsInit) */
#define SMOOTH_KEEP     lbl_80561B34 /* 0.95f: EMA retention factor of sSmoothedInitMs */
#define RAMP_PER_FRAME  lbl_80561B40 /* 45.0f: ramp units a frame adds at time scale 1 */
#define FADE_TO_VOLUME  lbl_80561B44 /* 255.0f: divides a fade level into a mixer volume */
#define sFaderVolume    sPhysicsMixerHandle /* mixer volume handle the fader drives (allocMixerVolumeHandle/setSoundGroupVolume) */
extern void *getGameFlowState(void);
extern f32 getGlobalTimeScale(void);
extern f32 lbl_80561B44;
extern void setSoundGroupVolume(s32, f32);
extern s32 HomeMenu_isActive(void);

/* Physics module command: lbl_804303D4 is the request requestPhysicsMode files,
 * sActivePhysicsCommand the one in effect that applyPendingPhysicsCommand copies it over on the next
 * tick.  The mode to switch to travels in the low byte of the first argument
 * of requestPhysicsMode, the flags in its bits 0x1FF00. */
typedef struct PhysicsCommand {
    s32 mode;  /* 0x00: mode to switch to, PHYS_MODE_NONE when there is none */
    s32 flags; /* 0x04: PHYS_FLAG_* bits of the request */
    u8 extra;  /* 0x08: argument that goes with the mode */
} PhysicsCommand;

#define PHYS_MODE_NONE      4       /* no command pending */
#define PHYS_FLAG_100       0x100   /* dropped while lbl_8055E3E4 is set */
#define PHYS_FLAG_200       0x200   /* commitPendingPhysicsCommand also calls setArenaEventReplayFlag */
#define PHYS_FLAG_APPLY_NOW 0x1000  /* take the command through at once */
#define PHYS_FLAG_FADE      0x8000  /* fade, unless one is already running */
#define PHYS_FLAG_REFADE    0x10000 /* mark the fade done, then fade again */
#define PHYS_FLAG_MASK      0x1FF00 /* the flag bits of a requestPhysicsMode request */
#define sPendingCommand     lbl_804303D4 /* the PhysicsCommand waiting its turn */
#define STR_PHYS_FADER_ACTIVE lbl_803316B4 /* "physics: hey, phys-fader was active! (new race mode)" */

void startPhysicsModule(void *arg0, const char *arg1, s32 *arg2)
{
  s32 v0 = arg2[0];
  s32 p2 = ((s32 *) arg0)[2];
  unsigned char p1 = ((s32 *) arg0)[1];
  s32 p3 = ((s32 *) arg0)[3];
  volatile short p4 = ((s32 *) arg0)[4] & 0xFFu;
  u8 *base = (u8 *) (&sActivePhysicsCommand);
  u32 *f = (u32 *) (base + 0x18);
  unsigned short p0 = ((s32 *) arg0)[0 & 0xFFFFFFFF];
  u32 one = 1;
  long long zero = 0;
  u32 *blk;
  u32 *part;
  sPhysicsModuleActive = one;
  lbl_8055E3F8 = v0;
  *((u32 *) (base + 0x18)) = p0;
  f[1] = (float) p1;
  ((u32 *) (base + 0x18))[2] = p2;
  ((u32 *) (base + 0x18))[3] = p3;
  ((u32 *) (base + 0x18))[4] = p4;
  strcpy(((char *) base) + 0x30, arg1);
  sPhysicsState = zero;
  physicsReadyFlag = one;
  gSoundInitState = zero;
  sSceneChangePending = zero;
  sPostRacePhysicsPending = zero;
  sRequestedPhysicsMode = 0;
  lbl_8055E3D8 = one;
  lbl_8055A2F0 = (void *) one;
  gGlobalTimeScale = lbl_80561B18;
  setGameFrameCount(0);
  invalidateWeatherParameters();
  resetTerrainWeightsAlias();
  blk = (u32 *) base;
  part = blk;
  blk[1] = zero;
  blk[0] = 4;
  memset(base + 8, zero, (float) 1);
  part = (u32 *) (base + 0xC);
  part[0] = 4;
  ((u32 *) (base + 0xC))[1] = 0;
  memset(((u8 *) ((u32 *) (base + 0xC))) + 8, 0, 1);
  blk[0] = 0;
  blk[1] = 0x2800;
  if (!(p4 & 1))
  {
    blk[1] |= 0x400;
  }
  lbl_8055E3E4 = 1;
  lbl_8055A3A0 = lbl_80561B1C;
  physicsDebugStreamOffset = zero;
  sPhysicsWorkStream = MemStream_create(0x10000);
  sPhysicsDebugStream = MemStreamPtr_create();
  MemStreamPtr_rewind();
  initDriverSystem();
  noopPhysicsInitHook();
  registerWorldEventDebugDrawHandler();
  resetEntryRegistry();
  notifyAllPhysicsListeners();
}
/* Shuts down the physics module: unregisters its update callback, clears state, runs subsystem shutdown steps, frees the physics heap/work buffers, resets scene timing, and marks the module inactive. */
/* Physics module teardown: runs listener shutdown, clears state, shuts subsystems down, frees the debug/work streams, marks weather stale and clears the active flag. */ void shutdownPhysicsModule(void) {
    shutdownPhysicsListeners();
    sPhysicsState = 0;
    noopPhysicsShutdownHook();
    unregisterWorldEventHandler();
    emptyPhysicsTeardownHandler();
    shutdownDriverInterfaces();
    MemStreamPtr_destroy(sPhysicsDebugStream);
    MemStream_destroy(sPhysicsWorkStream);
    markWeatherParametersStale();
    sPhysicsModuleActive = 0;
}

#pragma dont_inline on
/* Step the physics state machine once. */
/* Step the physics state machine once by tail-calling stepPhysicsStateMachine. */ void stepPhysicsState(void) {
    stepPhysicsStateMachine();
}
#pragma dont_inline reset

#pragma scheduling invalid_target
/* Physics module init: enter state INIT, seal the debug stream with a -1 sentinel and log how much it used, pump the state machine until it leaves init (panic after 10 spins), then state 3, arm the fade-in, open the "physics" mixer volume and notify listeners. */ /* Initialize physics: seal the init stream with a sentinel and log how much of it was used, pump the state machine until it leaves the init state (abort after 10 ticks), then enter state 3, arm the fade-in and notify listeners. */ void initPhysicsModule(void) {
    s32 spinCount;
    sPhysicsState = 1;
    MemStreamPtr_writeWord(sPhysicsDebugStream, -1);
    Abend_Log(sPhysicsDebugStrings, MemStreamPtr_tell(sPhysicsDebugStream), 0x10000);
    spinCount = 0;
    goto loop_test;
loop_body:
    stepPhysicsStateMachine();
    spinCount++;
    if (spinCount >= 10) Abend_Panic(lbl_803315C8);
loop_test:
    if (sPhysicsState == 1) goto loop_body;
    sPhysicsState = 3;
    armPhysicsFadeIn();
    sPhysicsMixerHandle = allocMixerVolumeHandle((s32)&lbl_8055A2F8);
    notifyPhysicsListeners();
}
#pragma scheduling on
extern char lbl_803315E8[];
extern s32 releaseMixerVolumeHandle(s32 *);
/* Stop physics: request state 7, pump the state machine until it reaches the stopped state 8 (panic after 10 spins), then release the physics mixer volume handle. */ void stopPhysicsModule(void) {
    /* Pump the physics/scene state machine until it reaches state 8, then release sPhysicsMixerHandle. */
    s32 spinCount = 0;
    sPhysicsState = 7;
    goto check_state;
loop:
    stepPhysicsStateMachine();
    spinCount += 1;
    if (spinCount >= 10)
        Abend_Panic(lbl_803315E8);
check_state:
    if (sPhysicsState != 8)
        goto loop;
    releaseMixerVolumeHandle(&sPhysicsMixerHandle);
}

#pragma scheduling invalid_target
/* Restart the physics fade: log that the fader was still active, clear the pending
 * command to PHYS_MODE_NONE, and re-arm the fade-out. */
void restartPhysicsFade(void) {
    if (isPhysicsFadeActive() != 0) {
        Abend_Log(sPhysFaderRestartMsg);
    }
    sPendingCommand[0] = PHYS_MODE_NONE;
    armPhysicsFadeOut();
}
#pragma scheduling on
/* Empty stub; called as a no-op hook from requestPhysicsMode. */
/* No-op physics mode-change hook; requestPhysicsMode calls it with (mode, flags, lbl_8055E3E4, masked) before filing the pending command. */ void noopPhysicsModeChangeHook(void) {
}

#pragma push
#pragma scheduling invalid_target
/* requestPhysicsMode - files a physics mode change and starts it.  The low byte of
 * `mode` is the mode to switch to and its PHYS_FLAG_MASK bits the flags for
 * the request (PHYS_FLAG_100 is dropped while lbl_8055E3E4 is set).  The
 * request goes into sPendingCommand, which applyPendingPhysicsCommand takes over on the next
 * tick, and the switch is started: straight through with
 * PHYS_FLAG_APPLY_NOW, otherwise behind a fade - warning first if a fade of
 * the previous mode is still running. */
/* File a physics mode-change request and start the switch (apply now, fade, or refade). */ void requestPhysicsMode(int mode, u8 *extraByte) {
    s32 flags;
    s32 masked;
    masked = mode & PHYS_FLAG_MASK;
    mode = (u8)mode;
    flags = masked & ~(((s32)(-(s32)lbl_8055E3E4 | (s32)lbl_8055E3E4) >> 31) & PHYS_FLAG_100);
    ((void (*)(int, int, int, int))noopPhysicsModeChangeHook)(mode, flags, lbl_8055E3E4, masked);
    if (isPhysicsFadeActive()) Abend_Log(STR_PHYS_FADER_ACTIVE);
    ((PhysicsCommand *)sPendingCommand)->mode = mode;
    ((PhysicsCommand *)sPendingCommand)->flags = flags;
    if (extraByte) ((PhysicsCommand *)sPendingCommand)->extra = *extraByte;
    if (flags & PHYS_FLAG_APPLY_NOW) applyPhysicsCommandNow();
    else if (flags & PHYS_FLAG_FADE) startPhysicsFadeOut();
    else if (flags & PHYS_FLAG_REFADE) { completePhysicsFade(); armPhysicsFadeOut(); }
    else armPhysicsFadeOut();
}
#pragma scheduling on
#pragma pop
/* Public entry point for the physics fade-in: tail-call the shared fade setup
 * that arms the fade-in callback (completeRaceRestartFadeOut). */
/* Public entry point for the race-restart fade: tail-call startRaceRestartFadeOut (arms the fade-out with completeRaceRestartFadeOut as done handler). */ void triggerRaceRestartFade(void) {
    startRaceRestartFadeOut();
}

#pragma push
#pragma scheduling invalid_target
void restartPhysicsPostRace(s32 mode) {
    /* Restart physics for the post-race transition: unless mode==3, force the
     * state machine into its shutdown state and spin until it leaves, then
     * record the requested mode and spin until the postrace physics step ran. */
    s32 spinCount;
    #define STR_PHYS_NO_RESTART lbl_803316EC    /* "can't get physics to restart" */
    #define STR_PHYS_NO_POSTRACE lbl_8033170C   /* "can't get physics to postrace phobs" */

    if (mode != 3) {
        __AXDSPInitCallback_801769E0();
        sPhysicsState = 5; /* shutdown state */
        spinCount = 0;
        goto first_test;
    first_body:
        stepPhysicsStateMachine();
        spinCount += 1;
        if (spinCount >= 10) {
            Abend_Panic(STR_PHYS_NO_RESTART);
        }
    first_test:
        if (sPhysicsState == 5) {
            goto first_body;
        }
    }
    sRequestedPhysicsMode = (void *)mode;
    sPostRacePhysicsPending = 1;
    spinCount = 0;
    goto second_test;
second_body:
    stepPhysicsStateMachine();
    spinCount += 1;
    if (spinCount >= 10) {
        Abend_Panic(STR_PHYS_NO_POSTRACE);
    }
second_test:
    if (sPostRacePhysicsPending != 0) {
        goto second_body;
    }
    #undef STR_PHYS_NO_RESTART
    #undef STR_PHYS_NO_POSTRACE
}
#pragma scheduling on
#pragma pop
int isPhysicsFadeActive(void);
void startSceneChangeFadeOut(void);
void armPhysicsFadeOut(void);
/* Starts the DSP scene-change fade-out only when no physics fade is already in progress. */ void startDspIfIdle(void) {
    // Start the DSP physics fader (startSceneChangeFadeOut) only when no fader is active.
    if (isPhysicsFadeActive() == 0) {
        startSceneChangeFadeOut();
    }
}

/* Record current stream offset, write chunk bytes, then advance the offset by the chunk's padded size. */
/* Appends one debug record: writes the current stream offset word, then the chunk's bytes, and advances the offset by the chunk type's padded data size. */ void writePhysicsDebugChunk(void *chunk, s32 *outOffset) {
    s32 offset = physicsDebugStreamOffset;
    *outOffset = offset;
    MemStreamPtr_writeWord(sPhysicsDebugStream, offset);
    MemStreamPtr_write(sPhysicsDebugStream, chunk, *(s32 *)((char *)chunk + 4));
    physicsDebugStreamOffset += getMessageDataSize(*(s32 *)chunk);
}

s32 getActivePhysicsCommandFlags(void);
extern u8 sActivePhysicsCommand[12];
/* Return the PHYS_FLAG_* bits of the physics command currently in effect. */ s32 getActivePhysicsCommandFlags(void) {
    // Return the flags of the currently active physics command.
    return ((PhysicsCommand*)sActivePhysicsCommand)->flags;
}

/* Returns the mode word of the active physics command; callers read it as the current s32 physics mode. */ void *getActivePhysicsMode(void) {
    /* Return the mode word of the active physics command (callers read it as an s32 mode). */
    return (void *)((PhysicsCommand *)sActivePhysicsCommand)->mode;
}

extern void *sRequestedPhysicsMode;
/* Return the requested post-race physics mode global (set by restartPhysicsPostRace, tested by callers for mode 2). */ void* getRequestedPhysicsMode(void) {
    /* sRequestedPhysicsMode is the requested post-race physics mode: startPhysicsModule clears
     * it on init, restartPhysicsPostRace sets it, and callers such as syncCarStateEntry test it
     * for mode 2. */
    return sRequestedPhysicsMode;
}

extern u8 lbl_804303E0[];
/* Get the shared AXFX LFO sine-table object. */
void *getRaceStateBlock(void) {
    #define s_lfoSinTable lbl_804303E0
    return s_lfoSinTable;
    #undef s_lfoSinTable
}

/* Return a pointer to the configured car/vehicle count (saved from startPhysicsModule's
 * arg2[0] and copied into activeCarCount when the race arrays are built). */
/* Return a pointer to the configured car count (saved from startPhysicsModule's arg2[0], copied into activeCarCount). */ u32 *getConfiguredCarCount(void) {
    #define sCarCount lbl_8055E3F8
    return &sCarCount;
    #undef sCarCount
}

extern void __AXDSPInitCallback_801769E0(void);
extern void Sound_start(void);

#pragma scheduling invalid_target
/* Return true while a physics fade is in progress (fading in or out). */
/* True while a physics fade ramp is mid-flight (not FADE_MODE_IDLE and not FADE_MODE_DONE). */ int isPhysicsFadeActive(void) {
    s32 mode = ((FadeState *)sFadeState)->mode;
    return mode != FADE_MODE_IDLE && mode != FADE_MODE_DONE;
}
#pragma scheduling on
/* Start the physics fade-out: if the fader has already finished, apply the
 * pending command at once; otherwise arm it with completePhysicsFadeOut as its done
 * handler, ramp alpha up from 0 with 7 ticks held at the end, and ask the AX
 * DSP for its init callback.  Then tell the sound driver the transition has
 * started. */
void startPhysicsFadeOut(void) {
    if (((FadeState *)sFadeState)->mode == FADE_MODE_DONE) {
        completePhysicsFadeOut();
    } else {
        *(volatile void **)(sFadeState + 0x10) = (void *)completePhysicsFadeOut;
        *(volatile s32 *)(sFadeState + 0xC) = FADE_MODE_OUT;
        *(s32 *)(sFadeState + 4) = KERNEL_GetTimeMs((void *)completePhysicsFadeOut);
        *(s32 *)sFadeState = gFrameCount;
        *(s32 *)(sFadeState + 8) = 7;
        *(u8 *)(sFadeState + 0x14) = 0;
        __AXDSPInitCallback_801769E0();
    }
    Sound_start();
}
#pragma push
#pragma opt_common_subs off
/* Start the fade a physics mode change waits behind: arm the fader with
 * completePhysicsFadeOut as its done handler (that one applies the pending command and
 * fades back in), ramp `alpha` up from 0 with 7 ticks held at the end, and
 * ask the AX DSP for its init callback.  Already faded out there is nothing
 * to wait for, so the command is applied at once.  startPhysicsFadeOut is the same
 * request with a step of the ramp run right after it. */
/* Arm the fader for a physics mode change: fade out, then completePhysicsFadeOut applies the pending command and fades back in. If already faded out, apply the command now. */ void armPhysicsFadeOut(void) {
    if (*(s32 *)(sFadeState + 0xC) == FADE_MODE_DONE) {
        completePhysicsFadeOut();
        return;
    }
    *(void **)(sFadeState + 0x10) = (void *)completePhysicsFadeOut;
    *(s32 *)(sFadeState + 0xC) = FADE_MODE_OUT;
    *(s32 *)(sFadeState + 4) = KERNEL_GetTimeMs();
    *(s32 *)sFadeState = gFrameCount;
    *(s32 *)(sFadeState + 8) = 7;
    *(u8 *)(sFadeState + 0x14) = 0;
    __AXDSPInitCallback_801769E0();
}
#pragma pop
/* Arms the module's FadeState (sFadeState) for a fade-out that runs completeSceneChangeFade
 * on completion: sets onDone/mode/timing fields, clears alpha, then runs the DSP init hook
 * and Sound_start. */
void startSceneChangeFadeOut(void) {
    *(void **)(sFadeState + 0x10) = completeSceneChangeFade;
    *(s32 *)(sFadeState + 0xC) = FADE_MODE_OUT;
    *(s32 *)(sFadeState + 4) = KERNEL_GetTimeMs((void *)completeSceneChangeFade);
    *(s32 *)sFadeState = gFrameCount;
    *(s32 *)(sFadeState + 8) = 7;
    *(u8 *)(sFadeState + 0x14) = 0;
    __AXDSPInitCallback_801769E0();
    Sound_start();
}

/* Fade out before a race (re)start: arm the fader with completeRaceRestartFadeOut as its done handler, ramp alpha from 0 holding 7 ticks, then kick the DSP/sound init. */ void startRaceRestartFadeOut(void) {
    /* Configure fade state for callback completeRaceRestartFadeOut (mode 2, type 7, timing from gFrameCount). */
    *(void **)(sPhysicsFadeState + 0x10) = completeRaceRestartFadeOut;
    *(s32 *)(sPhysicsFadeState + 0xC) = 2;
    *(s32 *)(sPhysicsFadeState + 4) = KERNEL_GetTimeMs((void *)completeRaceRestartFadeOut);
    *(s32 *)sPhysicsFadeState = gFrameCount;
    *(s32 *)(sPhysicsFadeState + 8) = 7;
    *(u8 *)(sPhysicsFadeState + 0x14) = 0;
    __AXDSPInitCallback_801769E0();
    Sound_start();
}

#pragma push
#pragma opt_common_subs off
/* Step the phys-fader ramp once, every frame (stepPhysicsFade).  While a fade
 * runs (mode FADE_MODE_IN/OUT) `alpha` climbs towards 0xFF: by frame at
 * lbl_80561B40/timeScale units per frame while the physics module is down
 * (at most 2 frames per step), or by real time at 255 units per 750 ms once
 * it is up (at most 33 ms per step).  With the Wii Home menu open an
 * outgoing fade is instead frozen just short of the end (alpha clamped to
 * 0xFA, hold re-armed) so its callback cannot fire.  Once alpha has sat at
 * 0xFF for `hold` steps, the mode becomes FADE_MODE_IDLE (faded in) or
 * FADE_MODE_DONE (faded out) and the armed onDone callback runs once. */
/* Advances the physics fade's alpha ramp for one frame and runs the completion callback once the ramp has held at full alpha. */ void stepPhysFade(void) {
    f32 speed;
    s32 elapsed, ramp, value;
    if ((u32)fader.mode - 1 <= 1U) {
        if (HomeMenu_isActive() != 0) {
            if (fader.mode == FADE_MODE_OUT) {
                s32 alpha = fader.alpha;
                fader.hold = 7;
                alpha = alpha < 0xFA ? alpha : 0xFA;
                fader.alpha = alpha;
            }
        } else if ((u8)sPhysicsFlag == 0) {
            s32 n, cur, step, frame, last;
            if ((s32)getGameFlowState() == 2) {
                speed = getGlobalTimeScale();
            } else {
                speed = lbl_80561B1C; /* 1.0: no time scaling outside gameplay */
            }
            speed = (speed > lbl_80561B30) ? speed : lbl_80561B30; /* >= 0.001 */
            step = (s32)(lbl_80561B40 / speed); /* 45.0: ramp units per frame */
            last = fader.lastTime;
            frame = sFrameCount;
            cur = fader.alpha;
            elapsed = frame - last;
            n = (elapsed > 2) ? 2 : elapsed;
            ramp = cur + ((n << 8) - n) / step; /* + n * 255 / step */
            ramp = ramp & ((-ramp & ~ramp) >> 31);
            value = 0xFF;
            if (ramp < 0xFF) {
                value = ramp;
            }
            fader.lastTime = frame;
            fader.alpha = value;
        } else {
            s32 now = KERNEL_GetTimeMs(); /* milliseconds */
            s32 n = 0x21;
            s32 cur;
            elapsed = now - fader.lastTick;
            cur = fader.alpha;
            if (elapsed <= 0x21) {
                n = elapsed;
            }
            ramp = cur + ((n << 8) - n) / 750; /* 750 ms for the full ramp */
            ramp = ramp & ((-ramp & ~ramp) >> 31);
            value = 0xFF;
            if (ramp < 0xFF) {
                value = ramp;
            }
            fader.alpha = value;
            fader.lastTick = now;
        }
    }
    if (fader.alpha == 0xFF && fader.hold > 0) {
        fader.hold = fader.hold - 1;
    }
    if (fader.alpha == 0xFF && fader.hold <= 0 &&
        (u32)fader.mode - 1 <= 1U) {
        s32 st = FADE_MODE_DONE;
        void (*cb)(void);
        if (fader.mode == FADE_MODE_IN) {
            st = FADE_MODE_IDLE;
        }
        fader.mode = st;
        cb = fader.onDone;
        if (cb != 0) {
            cb();
            fader.onDone = 0;
        }
    }
}
#pragma pop
#pragma push
#pragma opt_common_subs off
/* Step the phys-fader ramp once -- like stepPhysFade, but without finishing the
 * fade or running its callback -- and return where the fade stands: `alpha`
 * while fading out, its inverse while idle or fading back in, so 0 is fully
 * shown and 0xFF fully faded.  The mixer volume handle the physics module
 * opened is set to the inverse of that level. */
s32 stepFaderAndApplyVolume(void) {
    f32 speed;
    s32 elapsed, ramp, value;
    u8 fade;
    if ((u32)fader.mode - 1 <= 1U) {
        if (HomeMenu_isActive() != 0) {
            /* Wii Home menu open: hold an outgoing fade just short of its end. */
            if (fader.mode == FADE_MODE_OUT) {
                s32 alpha = fader.alpha;
                fader.hold = HOME_MENU_HOLD;
                alpha = alpha < FADE_FROZEN ? alpha : FADE_FROZEN;
                fader.alpha = alpha;
            }
        } else if ((u8)sPhysicsFlag == 0) {
            /* Physics not up yet: ramp by frames, scaled by the game's time scale. */
            s32 n, cur, step, frame, last;
            if ((s32)getGameFlowState() == 2) {
                speed = getGlobalTimeScale();
            } else {
                speed = TIME_SCALE_NONE;
            }
            speed = (speed > TIME_SCALE_MIN) ? speed : TIME_SCALE_MIN;
            step = (s32)(RAMP_PER_FRAME / speed);
            last = fader.lastTime;
            frame = sFrameCount;
            cur = fader.alpha;
            elapsed = frame - last;
            n = (elapsed > RAMP_FRAMES_MAX) ? RAMP_FRAMES_MAX : elapsed;
            ramp = cur + ((n << 8) - n) / step; /* + n * 255 / step */
            ramp = ramp & ((-ramp & ~ramp) >> 31); /* 0 once the ramp overflowed */
            value = FADE_FULL;
            if (ramp < FADE_FULL) {
                value = ramp;
            }
            fader.lastTime = frame;
            fader.alpha = value;
        } else {
            /* Physics up: ramp by real time, RAMP_MS for the full ramp. */
            s32 now = KERNEL_GetTimeMs(); /* milliseconds */
            s32 n = RAMP_MS_MAX;
            s32 cur;
            elapsed = now - fader.lastTick;
            cur = fader.alpha;
            if (elapsed <= RAMP_MS_MAX) {
                n = elapsed;
            }
            ramp = cur + ((n << 8) - n) / RAMP_MS;
            ramp = ramp & ((-ramp & ~ramp) >> 31);
            value = FADE_FULL;
            if (ramp < FADE_FULL) {
                value = ramp;
            }
            fader.alpha = value;
            fader.lastTick = now;
        }
    }
    if ((u32)fader.mode <= 1U) {
        fade = FADE_FULL - fader.alpha;
    } else {
        fade = fader.alpha;
    }
    setSoundGroupVolume(sFaderVolume, (f32)(FADE_FULL - fade) / FADE_TO_VOLUME);
    return fade;
}
#pragma pop

void __AXDSPInitCallback_801769E0(void) {
    /* DSP init callback: advance the sound-init state to 1. */
#define sSoundInitState gSoundInitState
    sSoundInitState = 1;
#undef sSoundInitState
}

void Sound_start(void) {
    /* Request sound-init state 2 (reset the one-shot flag), then run the DSP init hook. */
    gSoundInitState = 2;
    soundStartResetNoopHook();
}

extern char physicsReadyFlag;
/* Return the global physics-ready flag, set once physics has been initialised. */
char isPhysicsReady(void) {
    return physicsReadyFlag;
}

extern void* lbl_8055A2F0;
void setGameFlowState(s32 state) {
    /* Set the global game-flow state (1 while setting up, 2 during active
       gameplay); when entering the setup state, reset the animation
       interpolation factor to 1.0 (TIME_SCALE_NONE). */
    #define sGameFlowState lbl_8055A2F0
    *(volatile s32*)&sGameFlowState = state;
    if (*(volatile s32*)&sGameFlowState == 1) {
        animLerpFraction = TIME_SCALE_NONE;
    }
    #undef sGameFlowState
}

extern void *lbl_8055A2F0;
#pragma dont_inline on
/* Return the global game-flow state: 1 while setting up, 2 during active gameplay. */
void* getGameFlowState(void) {
    return lbl_8055A2F0;
}
#pragma dont_inline reset

/* Assign the global time-scale factor that getGlobalTimeScale reports (default 3.0f); scales timer deltas. */
void setGlobalTimeScale(f32 scale) {
    gGlobalTimeScale = scale;
}

extern f32 getGlobalTimeScale(void);
f32 getGlobalTimeScale(void) {
    /* Return the global time-scale factor (default 3.0f) used to scale timer deltas. */
    return gGlobalTimeScale;
}

#define sFrameTime    sCurrentGameTime /* that count expressed in seconds */
#define FRAME_SECONDS lbl_80561B20 /* ~1/59.94 s: one NTSC frame in seconds */
/* Set the global frame counter and update its equivalent elapsed time in seconds. */
/* Set the global frame counter and update its equivalent elapsed time in seconds. */ void setGameFrameCount(s32 frameCount) {
    sFrameCount = frameCount;
    sFrameTime = FRAME_SECONDS * (f32)frameCount;
}

/* Step the physics fade ramp once for the current frame. */
/* Per-frame wrapper that steps the physics fade ramp once (tail-call to stepPhysFade). */ void stepPhysicsFade(void) {
    stepPhysFade();
}

void *waitForPhysicsInit(void) {
    /* Pump the physics module's init one step per iteration until gameplay starts
     * (flow state 2), the module reports ready (sPhysicsFlag), the global frame
     * counter moves on (sFrameCount), or tile capture activates. Init gets 10 s:
     * past that it logs a progress line and panics, and every 65536 spins it logs
     * a wrap notice too. Afterwards it folds the measured init time into the
     * EMA-smoothed sSmoothedInitMs (ms), builds the physics world object, seeds
     * its fader value at +0xDB0 and fades that value toward max. */
    char *base;
    s32 frameAtEntry;
    s32 startTimeMs;
    s32 spinCount;
    u64 startTicks;
    u64 nowTicks;
    u64 elapsedTicks;
    f32 elapsedMs;
    void *physicsObj;

    base = sPhysicsDebugStrings;
    frameAtEntry = sFrameCount;
    startTimeMs = KERNEL_GetTimeMs();
    spinCount = 0;
    startTicks = KERNEL_GetTimeUs();
    nowTicks = startTicks;

loop:
    stepPhysicsState();
    if ((s32)getGameFlowState() == 2 || (u8)sPhysicsFlag != 0 ||
        frameAtEntry != sFrameCount || isTileCaptureActive() != 0) {
        goto done;
    }
    KERNEL_WaitMilliseconds(0);
    if (KERNEL_GetTimeMs() - startTimeMs > 0x2710) {
        Abend_Log(base + 0x190, getScaledFrameCountdown());
        Abend_Panic(base + 0x1C8, 10);
    }
    spinCount++;
    if ((u16)spinCount == 0) {
        Abend_Log(base + 0x204, spinCount);
    }
    nowTicks = KERNEL_GetTimeUs();
    goto loop;

done:
    elapsedTicks = nowTicks - startTicks;
    elapsedMs = TIME_SCALE_MIN * int64ToFloat((u32)(elapsedTicks >> 32), (u32)elapsedTicks);
    sSmoothedInitMs = elapsedMs + SMOOTH_KEEP * (sSmoothedInitMs - elapsedMs);
    physicsObj = updateRaceStateBuffer();
    ((s32 *)physicsObj)[0x36C] = stepFaderAndApplyVolume();
    fadeValueTowardMax(&((s32 *)physicsObj)[0x36C]);
    return physicsObj;
}

/* Empty stub. */
/* Empty stub in the physics module; body is a single blr and nothing calls it. */ void noopPhysicsStub(void) {

}

#pragma push
#pragma processor 750
/* Clamp this frame's elapsed time to [0.01, 0.25] seconds and feed it to the
 * driver-control update. */
void updatePhysDriver(void) {
    f32 now = sCurrentGameTime;
    f32 frameDelta = now - sPrevPhysFrameTime;
    f32 clamped = kMaxPhysFrameDelta;
    f32 dt;
    clamped = clamped < frameDelta ? clamped : frameDelta;
    dt = kMinPhysFrameDelta;
    dt = dt > clamped ? dt : clamped;
    updateDriverControls(dt);
    sPrevPhysFrameTime = now;
}
#pragma pop
/* Copy a length-prefixed byte vector (src[0] = payload byte count, payload follows) to dst and return dst. */
s32 *copyLengthPrefixedVector(register s32 *dst, const s32 *src) {
    s32 byteCount = src[0];
    dst[0] = byteCount;
    memcpy(dst + 1, src + 1, byteCount);
    return dst;
}
#pragma scheduling on
#pragma dont_inline on
/* Promote the pending PhysicsCommand (sPendingCommand) into the active command slot
 * (sActivePhysicsCommand), reset the pending command to PHYS_MODE_NONE, run the
 * physics world reset (resetRaceScene) and advance sPhysicsState to 3. */
void applyPendingPhysicsCommand(void) {
    if (*(volatile s32 *)sPendingCommand != PHYS_MODE_NONE) {
        ((s32 *)sActivePhysicsCommand)[0] = *(s32 *)sPendingCommand;
        ((s32 *)sActivePhysicsCommand)[1] = ((s32 *)sPendingCommand)[1];
        ((u8 *)sActivePhysicsCommand)[8] = ((u8 *)sPendingCommand)[8];
        *(s32 *)sPendingCommand = PHYS_MODE_NONE;
        ((s32 *)sPendingCommand)[1] = 0;
        memset(sPendingCommand + 2, 0, 1);
    }
    resetRaceScene();
    sPhysicsState = 3;
}
/* Updates the physics/system state each tick: consumes a pending command (if set), dispatches the current state (sPhysicsState) to its handler(s), logs unknown states, and applies deferred flags. */
/* One tick of the physics state machine: runs the pending car-state pair swap, dispatches the current state (sPhysicsState) to its handler, panics on an unknown state, then applies the deferred scene-change flags. */ void stepPhysicsStateMachine(void) {
    notifyVmemTickStart(1);
    if (lbl_80430418 != 0) {
        u8 *pending = (u8 *)&lbl_80430418;
        swapCarStatePairTmp(*(u32 *)(pending + 4), *(u32 *)(pending + 8));
        lbl_80430418 = 0;
    }
    switch ((u32)sPhysicsState) {
        case 0:
            ((void (*)(s32))fn_80178DD4)(sPhysicsWorkStream);
            sPhysicsState = 2;
            break;
        case 1:
            runCatchUpFrameUpdates();
            break;
        case 2:
            applyPendingPhysicsCommand();
            break;
        case 3:
            startRaceStepSequence();
            runCatchUpFrameUpdates();
            sPhysicsState = 6;
            break;
        case 4:
            runCatchUpFrameUpdates();
            break;
        case 5:
            globalShutdown();
            sPhysicsState = 8;
            break;
        case 6:
        case 7:
        case 8:
        default:
            goto log_state;
    }
    goto check_flags;
log_state:
    Abend_Panic(lbl_80331810, *(volatile s32 *)&sPhysicsState);
check_flags:
    if (*(u8 *)&sSceneChangePending != 0) {
        enterRaceFinishingPhase();
        sSceneChangePending = 0;
    }
    if (sPostRacePhysicsPending != 0) {
        runPostRaceObjectUpdates();
        sPostRacePhysicsPending = 0;
    }
}
extern char sSceneChangePending;
void completeSceneChangeFade(void) {
    /* Scene-change fade-out done callback: raise the pending flag the physics state machine checks to run setRacePhase(3). */
    sSceneChangePending = 1;
}

/* Arms a fade-in without applying a pending physics command, starting the ramp from black on the next step. */
void armPhysicsFadeIn(void) {
    fader.mode = FADE_MODE_IN;
    fader.onDone = 0;
    fader.lastTick = KERNEL_GetTimeMs() + 0x32;
    fader.lastTime = gFrameCount + 3;
    fader.hold = 0;
    fader.alpha = 0;
}

#pragma dont_inline on
#pragma scheduling invalid_target
/* Rearm the fade state after applying the pending physics command:
 * bump the transition counter, tell the DSP the transition is through,
 * then start fading back in from black with a short hold (next step 50 ms /
 * 3 frames out) and no completion callback. */
/* Fade-out done callback for a race (re)start: bump the race step counter, restart sound, then fade back in from black (no done handler, nothing held). */ void completeRaceRestartFadeOut(void) {
    bumpRaceStepCount();
    Sound_start();
    *(s32 *)(sFadeState + 0xC) = FADE_MODE_IN;
    *(s32 *)(sFadeState + 0x10) = 0;
    *(s32 *)(sFadeState + 4) = ((s32 (*)(void))KERNEL_GetTimeMs)() + 0x32;
    *(s32 *)sFadeState = gFrameCount + 3;
    *(s32 *)(sFadeState + 8) = 0;
    *(u8 *)(sFadeState + 0x14) = 0;
}

/* Commit the pending PhysicsCommand at once: stop the arena event (restart it
 * when the request carries PHYS_FLAG_200), reset the frame clock unless a
 * replay is running, then promote the command into the active slot. */
void commitPendingPhysicsCommand(void) {
    if (sPendingCommand[0] != PHYS_MODE_NONE) {
        disableArenaEvent();
        if (sPendingCommand[1] & PHYS_FLAG_200) {
            setArenaEventReplayFlag();
        }
    }
    if (isReplayModeActive() == 0) {
        setGameFrameCount(0);
    }
    applyPendingPhysicsCommand();
}

#pragma scheduling on
/* Apply the pending physics command immediately. */
/* Apply the pending physics command immediately: the shortcut requestPhysicsMode takes when a request carries PHYS_FLAG_APPLY_NOW instead of starting a fade; it just tail-calls commitPendingPhysicsCommand. */ void applyPhysicsCommandNow(void) {
    commitPendingPhysicsCommand();
}

/* Fade-out done handler (armed by armPhysicsFadeOut / startPhysicsFadeOut as the fader's
 * onDone): takes the pending PhysicsCommand over into the active slot and
 * starts the physics tick it was waiting for (commitPendingPhysicsCommand), tells the AX DSP
 * the transition is through (Sound_start), and re-arms the fader to fade back
 * in -- FADE_MODE_IN with the ramp restarted at 0, no done handler and nothing
 * held at the end, its next step 50 ms / 3 frames out so the screen stays
 * black for a moment.  armPhysicsFadeIn arms the same fade-in without applying a
 * command first. */
/* Physics fade-out done handler: apply the pending physics tick, then re-arm the fader for fade-in. */ void completePhysicsFadeOut(void) {
    commitPendingPhysicsCommand();
    Sound_start();
    *(s32 *)(sFadeState + 0xC) = FADE_MODE_IN;
    *(s32 *)(sFadeState + 0x10) = 0;
    *(s32 *)(sFadeState + 4) = ((s32 (*)(void))KERNEL_GetTimeMs)() + 0x32;
    *(s32 *)sFadeState = gFrameCount + 3;
    *(s32 *)(sFadeState + 8) = 0;
    *(u8 *)(sFadeState + 0x14) = 0;
}

/* Mark the physics fader done (alpha 0xFF, mode 3) so the pending mode-change command applies before the next fade. */ void completePhysicsFade(void) {
    /* Mark the physics fader done (alpha 0xFF, mode 3 = FADE_MODE_DONE) so the
     * pending mode-change command is applied before the next fade starts. */
    u8 *fadeState = sPhysicsFadeState;
    fadeState[0x14] = 0xFF;
    *(s32 *)(fadeState + 0xC) = 3;
}

#pragma cplusplus on
/* Physics-listener fan-out invoker: call `listener`'s first virtual method
 * (vtable slot 0). notifyAllPhysicsListeners passes this to forEachPhysicsListener to run that slot on
 * every registered listener. */
/* Call one physics listener's slot-0 virtual method; notifyAllPhysicsListeners runs it on every registered listener via forEachPhysicsListener. */ extern "C" void notifyPhysicsListener(void* listener) {
    struct Dummy {
        virtual void f0();
    };
    ((Dummy*)listener)->f0();
}

/* Call the listener's 2nd virtual method (vtable +0xC); notifyPhysicsListeners runs this on every registered listener. */ extern "C" void callPhysicsListenerUpdate(int* listener) {
    /* Physics-listener fan-out invoker: call the listener's 2nd virtual method
       (vtable +0xC). notifyPhysicsListeners passes this to forEachPhysicsListener to run that slot
       on every registered listener. */
    struct Dummy {
        virtual void f0();
        virtual void f1();
    };
    ((Dummy*)listener)->f1();
}

/* Physics-listener fan-out invoker: call a listener's 3rd virtual method
   (vtable +0x10). invokeAllPhysicsListenersSlot2 hands this to forEachPhysicsListener to run that
   slot on every registered listener. */
extern "C" void callPhysicsListenerSlot2(void* listener) {
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
    };
    ((Dummy*)listener)->f2();
}
#pragma cplusplus on
/* Call the listener's 4th virtual method (vtable +0x14); updateAllPhysicsListeners runs this on every registered physics listener. */ extern "C" void callPhysicsListenerSlot14(int* obj) {
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
    };
    /* Physics-listener fan-out invoker: call the listener's 4th virtual method
     * (vtable +0x14). updateAllPhysicsListeners passes this to forEachPhysicsListener to run that slot
     * on every registered listener. */
    ((Dummy*)obj)->f3();
}
#pragma cplusplus on
/* Call one physics listener's 5th virtual method (vtable +0x18); shutdownPhysicsListeners runs it on every registered listener via forEachPhysicsListener. */ extern "C" void shutdownPhysicsListener(int* listener) {
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
    };
    /* Physics-listener fan-out invoker: call the listener's 5th virtual method
     * (vtable +0x18). shutdownPhysicsListeners passes this to forEachPhysicsListener to run that slot
     * on every registered listener. */
    ((Dummy*)listener)->f4();
}
#pragma cplusplus off
extern s32 physicsListenerCount;
extern s32 physicsListenerTable[];
/* Fan a per-listener call out to every registered physics listener: invoke the callback on each handle in physicsListenerTable[0..physicsListenerCount). */ void forEachPhysicsListener(void *callback) {
    s32 i;
    /* Invoke the given callback for each registered handle in the list. */
    for (i = 0; i < physicsListenerCount; i++) {
        ((void (*)(s32))callback)(physicsListenerTable[i]);
    }
}

extern char sDuplicatePhysicsListenerMsg[];
/* Register a physics state listener, panicking if it is already registered. */
/* Register a physics state listener handle at the end of physicsListenerTable; a duplicate registration is fatal (Abend_Panic with sDuplicatePhysicsListenerMsg). */ void registerPhysicsStateListener(u32 listener) {
    s32 registeredCount = physicsListenerCount;
    u32 *slot = (u32 *)physicsListenerTable;
    s32 remaining;
    for (remaining = registeredCount; remaining > 0; --remaining) {
        if (listener == *slot) {
            Abend_Panic(sDuplicatePhysicsListenerMsg);
            return;
        }
        slot++;
    }
    physicsListenerTable[physicsListenerCount] = listener;
    physicsListenerCount++;
}

/* Remove a physics state listener handle from the listener table, compacting the remaining entries; panics if it was never registered. */ void removePhysicsListener(u32 listener) {
    /* Unregister a physics state listener: drop its handle from the registered array and shift the rest down, or abort if it was never registered. */
    s32 index;
    u32 *scan = (u32 *)physicsListenerTable;
    u32 *slot;
    for (index = 0; index < physicsListenerCount; scan++, index++) {
        if (listener == *scan) {
            physicsListenerCount--;
            slot = (u32 *)physicsListenerTable + index;
            memmove(slot, slot + 1, (physicsListenerCount - index) * 4);
            return;
        }
    }
    Abend_Panic(msgUnregisterNotRegistered);
}

extern void forEachPhysicsListener(void *);
extern void notifyPhysicsListener(void *);
extern void callPhysicsListenerUpdate(int *);
extern void callPhysicsListenerSlot14(int *);
/* Run every registered physics listener's slot-0 virtual method via forEachPhysicsListener. */
void notifyAllPhysicsListeners(void) { forEachPhysicsListener((void *)notifyPhysicsListener); }

#pragma push
#pragma small_data off
/* Fan out to every registered physics listener: run the fan-out callback callPhysicsListenerUpdate on each listener slot via forEachPhysicsListener. */
void notifyPhysicsListeners(void) { forEachPhysicsListener((void *)callPhysicsListenerUpdate); }
/* Run every registered physics listener's slot-2 virtual method via forEachPhysicsListener. */
void invokeAllPhysicsListenersSlot2(void) { forEachPhysicsListener(&callPhysicsListenerSlot2); }

/* Runs the slot-3 virtual method on every registered listener by handing the
   fan-out callback callPhysicsListenerSlot14 to the per-listener iteration helper. */
/* Per-frame physics fan-out: runs the 4th virtual method (vtable +0x14) of every registered physics listener via forEachPhysicsListener(callPhysicsListenerSlot14). */ void updateAllPhysicsListeners(void) { forEachPhysicsListener(&callPhysicsListenerSlot14); }

extern void shutdownPhysicsListener(int *);
/* Tear down every registered physics listener: run the per-listener callback shutdownPhysicsListener on each slot via forEachPhysicsListener. */
void shutdownPhysicsListeners(void) {
    forEachPhysicsListener(shutdownPhysicsListener);
}

/* Register a physics state listener. */
/* Thin entry used by the constructors (createBetamaster, the interlude manager, the boost manager) to put a sub-object on the physics tick list: forwards the listener handle to registerPhysicsStateListener, which rejects duplicates fatally. */ void registerPhysicsStateListenerThunk(u32 listener) {
    registerPhysicsStateListener(listener);
}

extern char msgUnregisterNotRegistered[];
/* Unregister a physics state listener handle by forwarding to removePhysicsListener (tail call). */ void unregisterPhysicsListener(u32 listenerHandle) {
    /* Unregister a physics state listener (tail-call into the removal routine). */
    removePhysicsListener(listenerHandle);
}


