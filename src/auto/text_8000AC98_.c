extern void __AXDSPInitCallback_801769E0(void);
#pragma dont_inline setAudioHooksEnabled
#pragma dont_inline setActiveGameState
extern void applyGameLoopMenuState(void *, void *, int);
extern void AXFXSetHooks_80210950(void *, int);
extern float sFarPlaneFloat, sZeroValueFloat;
extern unsigned char gAudioHooksEnabled;
extern int handleVolumeMenuEvent(int, int);
extern void AXFXSetHooks_8020DE10(void (*)(void), int, unsigned char);
extern int initDefaultViewMatrix(int *);
extern int DrawList_loadMatrix(int *);
extern int setCameraProjection(float, float, float);
extern int drawShadowedText(int, int, int *, float, float, float);
extern int flushQueuedDrawing(void);
extern int DrawList_resetAlpha(void);
extern int sDemoString;
extern float sDemoNearFloat, sDemoFovFloat, sDemoTextXFloat, sDemoTextYFloat;
#pragma push
#pragma small_data off
extern char lbl_8034F5F8[], lbl_8034F604[];
#pragma pop
extern char gGameModeTable[];
extern void *sActiveGameState;
extern int stateLabelOff, stateLabelSpecial, stateLabelGarage, stateLabelUnknown;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

// No-op stub: first of a run of empty default callback slots in this module (alwaysFalseDefaultCallback, noopDefaultCallbackThird, ...).
void noopDefaultCallbackFirst(void) { return; }

/* Default game-mode callback slot that always reports false (0) in this build. */
int alwaysFalseDefaultCallback(void) { return 0; }

/* No-op callback stub: another empty default slot in this module's run-callback table; does nothing in this build. */ void noopDefaultCallbackThird(void) {
    /* No-op callback stub: another empty default slot in this module's run
       (noopDefaultCallbackFirst, alwaysFalseDefaultCallback, noopDefaultCallbackThird, ...); does nothing in this build. */
    return;
}

/* Empty default callback slot at 0x8000ACA8 in this module's run of stub
   callbacks (noopDefaultCallbackFirst, alwaysFalseDefaultCallback,
   noopDefaultCallbackThird, noopDefaultCallbackFifth); does nothing in this build. */
void noopRunCallbackSlot(void) {
    return;
}

/* Fifth empty no-op default callback slot in this module's run of stub callbacks; does nothing in this build. */ void noopDefaultCallbackFifth(void) {
    /* No-op callback stub: another empty default slot in this module's run
       (noopDefaultCallbackFirst, alwaysFalseDefaultCallback, noopDefaultCallbackThird, noopDefaultCallbackFifth); does nothing here. */
    return;
}

/* Run the normal per-frame scene update only when the Tune Dash GUI screen is not open. */
void runSceneUpdateUnlessGuiActive(void) {
    if (drawTuneDashGui() == 0) {
        runSceneUpdate();
    }
}

int drawTuneDashGui(void);
int runSceneUpdate();
int handleTuneDashKey(void);
int dispatchInputEvent(int);
/* Try the tunable-parameter screen's key handling first; dispatch the input code if it wasn't consumed. */
int handleTuneDashOrInput(int inputCode) {
    if (handleTuneDashKey() != 0) {
        return 1;
    }
    return dispatchInputEvent(inputCode);
}

/* No-op callback stub: an empty default slot in this module's run of stub callbacks; does nothing in this build. */ void noopDefaultCallbackFourth(void) {
    /* No-op callback stub: an empty default slot in this module's run of stubs
       (noopDefaultCallbackFirst, alwaysFalseDefaultCallback, noopDefaultCallbackThird, noopDefaultCallbackFifth, noopDefaultCallbackFourth);
       does nothing in this build. */
}

/* Constant-false callback stub in this module's run of default mode callbacks: always reports 0 in this build. */
int alwaysFalseStubCallback(void) {
    return 0;
}

/* Returns 0 for game modes that should not save/restore state on dispatch
 * (entries 0, 1, and 0x12 in the 0x14-byte mode table at gGameModeTable), 1 otherwise. */
/* Return 0 for game modes that skip state save/restore on dispatch (entries 0, 1, 0x12), else 1. */ int activeModeNeedsStateSave(void) {
    int modeIndex = ((char *)sActiveGameState - gGameModeTable) / 0x14;
    switch (modeIndex) {
    case 0:
    case 1:
    case 0x12:
        return 0;
    default:
        return 1;
    }
}

/* True for the game modes that only react to a changed input nibble (repeat
 * suppression): mode-table entries 1, 0x12 and 0x18 of the 0x14-byte table at gGameModeTable. */
int modeIgnoresRepeatedInput(void) {
    int stateIndex = ((char *)sActiveGameState - gGameModeTable) / 0x14;
    switch (stateIndex) {
    case 0x12:
    case 1:
    case 0x18:
        return 1;
    default:
        return 0;
    }
}

/* sPlayerRecords: one record per player (4).  startupGameSession fills `value` from the
 * race config and sets `override` to NO_OVERRIDE; queuePlayerGameOverride queues a one-shot
 * `override` for a player (-1 = all of them) and runGameLoopPass hands the record's
 * value to that player's object (requestCameraMode) every frame. */
struct PlayerRecord {
    int value;    /* 0x00 current game value */
    int override; /* 0x04 value to use once, or NO_OVERRIDE when none is queued */
};
#define NO_OVERRIDE 0x22

extern int sPlayerRecords[];
extern int lbl_8034F5D8[];
extern int gLastInputTick, gGameStateIndex, sPostRaceFrameCount;
extern unsigned char sGameLoopRunning, lbl_8055D3D5;
extern int lbl_8055D3E0;
#define ALLOWED_VALUES lbl_8034F5D8 /* ring buffer of legal values for this setting */
#define ALLOWED_COUNT  lbl_8055D3E0 /* number of legal values in the ring */
extern int getInputNibble(void);
extern void *sActiveGameState;
extern int gGameStateIndex;
extern int gLastInputNibble;
extern char gGameModeTable[];
void setActiveGameState(int gameState) {
    /* Switch active game mode: run the previous mode's exit callback, point sActiveGameState at the
     * 0x14-byte mode descriptor, run its enter callback, and cache the current input nibble. */
    void (*callback)(void);
    if (gameState != 1 && gameState != 0x12 && gameState != 0x18)
        gGameStateIndex = gameState;
    if (sActiveGameState != 0) {
        callback = *(void (**)(void))((char *)sActiveGameState + 0x10);
        if (callback != 0) callback();
    }
    sActiveGameState = gGameModeTable + gameState * 0x14;
    if (sActiveGameState != 0) {
        callback = *(void (**)(void))((char *)sActiveGameState + 0xC);
        if (callback != 0) callback();
    }
    gLastInputNibble = getInputNibble();
}

int setStreamBankChannelLevel(int, int);
/* Apply the given setting to both channels 0 and 1 via setStreamBankChannelLevel. */
/* Sets the mix level for both stream-bank channels (0 and 1) to the given enable flag's level. */ void applyToBothChannels(int enabled) {
    int channel = 0;
    do {
        setStreamBankChannelLevel(channel, enabled);
        channel++;
    } while (channel < 2);
}

int resetHudOverlays(void);
/* Tail-call thunk registered as the startup/mode-change callback: forwards to
 * resetHudOverlays, which resets every HUD overlay to its initial state. */
/* Tail-call thunk registered as the startup/mode-change callback: forwards to resetHudOverlays, which resets every HUD overlay. */ void callResetHudOverlaysHook(void) {
    resetHudOverlays();
}

#pragma push
#pragma scheduling invalid_target
/* Returns 1 when value is one of the allowed setting values in the ring buffer, else 0. */
/* Returns 1 when value appears in the allowed-value ring buffer, else 0. */ int isAllowedSettingValue(int value) {
    int remaining;
    int *slot;
    remaining = ALLOWED_COUNT;
    slot = ALLOWED_VALUES;
    for (; remaining > 0; remaining--) {
        if (value == *slot) return 1;
        slot++;
    }
    return 0;
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Initialize the setting's allowed-value ring: a single legal value, 4. */
/* Set the allowed-value ring to one legal value (4), count 1. */ void initAllowedSettingValues(void) {
    ALLOWED_VALUES[0] = 4;
    ALLOWED_COUNT = 1;
}
#pragma pop
extern int isGameActive(void);
extern int beginRaceScene(void *);
extern void setShutdownHook(void (*)(void), void *);
extern void WaitForNamedResource(void *);
extern void verifyWeatherMatchesTrack(void), loadUiFont(void), initStatManagerAtStartup(void);
extern void setupUiResources(void), loadSplitScreenCarTexture(void), startupGameManagers(void);
extern void initPauseMenuUiResources(void), initVolumeOptionsMenu(void), initTrackMusicResources(void);
extern void initDebugResources(void), Sound_start(void);
extern void *memset(void *, int, unsigned int);
extern void LoadIntOptionValue(int, void *, int *);
extern int isAllowedSettingValue(int);
extern void mpClientSetupStub(void), setHeapVerboseFlag(void), resumeSoundManager(void), resetSoundSystem(void);
extern void gxResetFrameCopyState(int);
extern void callResetHudOverlaysHook(void);
extern int Abend_Log();
#pragma push
#pragma small_data off
#pragma use_lmw_stmw off
#pragma dont_inline on
/**
 * Starts a game session: begins the race scene from the session config block
 * (gGameModeTable-relative strings for the shutdown hook and resource waits),
 * loads all UI/sound/managers resources, seeds the per-player record option
 * slots (clamped by isAllowedSettingValue), then flags the game loop running
 * and restores the sound system. sessionConfig points at the active game-mode
 * config block; its +0x3E8 word feeds initAllowedSettingValues.
 */
void startupGameSession(void *sessionConfig)
{
  int zero = 0;
  char *config = gGameModeTable;
  int active;
  int *entry;
  register int i;
  int val;
  int limit = 0x22;
  void (*callback)(void);
  void *startupMessage;
  gLastInputTick = zero;
  sPostRaceFrameCount = zero;
  active = isGameActive();
  gGameStateIndex = zero;
  beginRaceScene(sessionConfig);
  callback = callResetHudOverlaysHook;
  startupMessage = config + 0x21C;
  setShutdownHook(callback, startupMessage);
  WaitForNamedResource(config + 0x228);
  verifyWeatherMatchesTrack();
  loadUiFont();
  initStatManagerAtStartup();
  setupUiResources();
  loadSplitScreenCarTexture();
  startupGameManagers();
  initPauseMenuUiResources();
  initVolumeOptionsMenu();
  initTrackMusicResources();
  initDebugResources();
  Sound_start();
  ((void (*)(int)) initAllowedSettingValues)(*((int *) (((char *) sessionConfig) + 0x3E8)));
  entry = sPlayerRecords;
  i = 0;
  do
  {
    memset(entry, 0, 8);
    val = *((int *) (&lbl_8034F5D8));
    LoadIntOptionValue(i + 0xC, config + 0x238, &val);
    if (val >= limit || val < 0)
    {
      ((int (*)(const char *, ...)) Abend_Log)(config + 0x248, i);
      val = *((int *) (&lbl_8034F5D8));
    }
    else if (isAllowedSettingValue(val) == 0)
    {
      val = *((int *) (&lbl_8034F5D8));
    }
    i++;
    entry[0] = val;
    entry[1] = limit;
    entry += 2;
  }
  while (i < 4);
  {
    int state = 0;
    lbl_8055D3D5 = 0;
    sGameLoopRunning = 1;
    sActiveGameState = 0;
    if (active != 0)
    {
      state = 0xD;
    }
    setActiveGameState(state);
  }
  mpClientSetupStub();
  setHeapVerboseFlag();
  resumeSoundManager();
  resetSoundSystem();
  gxResetFrameCopyState(0);
}
#pragma dont_inline reset
  #pragma pop
  
  extern void refreshProfilerTime(void);
extern void clearHeapVerboseFlag(void);
extern void mpClientEmptyShutdownStub(void);
extern int setIntOption(int, int, int);
extern void destroyDebugResources(void);
extern void destroyTrackMusicResource(void);
extern void destroyVolumeOptionsPanel(void);
extern void releasePauseMenuUiResources(void);
extern void shutdownGameManagers(void);
extern void releaseCarTextureCache(void);
extern void teardownUiResources(void);
extern void releaseStatsIfIdle(void);
extern void unloadUiFont(void);
extern void clearShutdownHook(void (*)(void));
extern void endRaceEntry(int);
extern char sLastRaceCamKey[];
#pragma scheduling invalid_target
/* Initialize subsystems and register per-slot callbacks/handlers during startup. */
/* Shutdown counterpart of startupGameSession: saves each player's last_race_cam setting back to its option slot, tears down audio/UI/manager subsystems, unregisters the HUD-reset hook and ends the race. */ void shutdownGameSession(int sceneData) {
    int *record;
    int slot;

    refreshProfilerTime();
    clearHeapVerboseFlag();
    mpClientEmptyShutdownStub();
    record = sPlayerRecords;
    slot = 0;
    do {
        setIntOption(slot + 0xC, (int)sLastRaceCamKey, *record);
        slot++;
        record += 2;
    } while (slot < 4);
    destroyDebugResources();
    destroyTrackMusicResource();
    destroyVolumeOptionsPanel();
    releasePauseMenuUiResources();
    shutdownGameManagers();
    releaseCarTextureCache();
    teardownUiResources();
    releaseStatsIfIdle();
    unloadUiFont();
    clearShutdownHook(callResetHudOverlaysHook);
    endRaceEntry(sceneData);
}

extern void restartPhysicsPostRace(int);
extern void runEndOfRaceProcessing(void);
extern void buildCompetitorSummary(void *);
extern void *getCarRecord();
extern int Abend_Log();
extern unsigned char lbl_8055D3D5;
extern int sPostRaceFrameCount;
extern char sPlayerRanLogFormat[];
/* Post-race frame result prep: restart post-race physics, run end-of-race processing, build the competitor summary into resultBuf (count at +0, 0x14-byte entries from +0x10) and copy each car record's +0xAC field into its entry; logs the finish count when lbl_8055D3D5 is 0. */ void prepareFrameResult(void *resultBuf) {
    char *entry;
    int i;
    int value;

    restartPhysicsPostRace(1);
    runEndOfRaceProcessing();
    if (resultBuf == 0)
        return;
    buildCompetitorSummary(resultBuf);
    *(unsigned char *)((char *)resultBuf + 0xE) = lbl_8055D3D5;
    if (lbl_8055D3D5 == 0) {
        *(int *)((char *)resultBuf + 8) = ++(*(volatile int *)&sPostRaceFrameCount);
        Abend_Log(sPlayerRanLogFormat, *(volatile int *)&sPostRaceFrameCount);
    }
    i = 0;
    entry = (char *)resultBuf;
    while (i < *(int *)resultBuf) {
        value = *(int *)((char *)((void *(*)(int))getCarRecord)(i) + 0xAC);
        i++;
        *(int *)(entry + 0x10) = value;
        entry += 0x14;
    }
}
/* Call the current handler at sActiveGameState, saving and restoring state via saveOrRestoreGameState when activeModeNeedsStateSave indicates it is needed. */
/* Call the active game mode's handler; snapshot/restore state via saveOrRestoreGameState when activeModeNeedsStateSave says so. */ int dispatchActiveGameState(void *unused) {
    extern int saveOrRestoreGameState(int);
    if (*(void **)sActiveGameState != 0) {
        if (((int (*)(void))activeModeNeedsStateSave)() != 0) {
            int savedState = saveOrRestoreGameState(0);
            ((int (*)())*(void **)sActiveGameState)(savedState, sActiveGameState);
            return saveOrRestoreGameState(savedState);
        }
        return ((int (*)())*(void **)sActiveGameState)(sActiveGameState);
    }
    return (int)sActiveGameState;
}

extern int dispatchActiveGameState(void *);
/* Frame callback installed while a popup is showing: run the active handler
   (dispatchActiveGameState) and then draw the current popup (drawPopup).  Passing the
   handler's result on is a trampoline that keeps it live in r3. */
void dispatchAndDrawPopup(void *unused) {
    drawPopup(((int (*)(void *))dispatchActiveGameState)(unused));
}

extern void DrawList_beginFrame(void);
extern int isPopupActive(void);
extern void updateGameFrame(int, void (*)(void *));
extern void drawWhiteoutFlash(void);
extern void DrawList_drawLetterboxBars(int);
extern int getOverlayFadeValue(void);
extern int isReadyForNextTip(void);
extern void drawFullscreenQuad(int);
extern void DrawList_shutdown(void);
extern void setRenderEnabled(int);
extern void endFrameFlush(void);
/* Render and advance one game frame: begin the draw list, update the game with the popup callback (dispatchAndDrawPopup) when a popup is open or the normal state callback (dispatchActiveGameState), draw the whiteout flash, letterbox bars and fade overlay, end the draw list, then run the post-frame hooks. */ void renderGameFrame(void) {
    /* Main per-frame render/update step: prepares draw state, runs player updates with mode-specific callback, then finalizes rendering. */
    DrawList_beginFrame();
    updateGameFrame(1, isPopupActive() != 0
        ? (void (*)(void *))dispatchAndDrawPopup
        : (void (*)(void *))dispatchActiveGameState);
    drawWhiteoutFlash();
    DrawList_drawLetterboxBars(0);
    if (getOverlayFadeValue() != 0 && isReadyForNextTip() != 0) {
        drawFullscreenQuad(getOverlayFadeValue() << 24);
    }
    DrawList_shutdown();
    GetRacerCount();
    setRenderEnabled(0);
    endFrameFlush();
    setRenderEnabled(1);
}

#pragma cplusplus on
extern "C" int getVirtualValueOrDefault(void *object, int argument, int fallback) {
    /* Return the object's virtual queryValue result when canQuery passes, else the fallback. */
    struct VirtualQuery {
        virtual int reserved0();
        virtual int canQuery();
        virtual int reserved2();
        virtual int reserved3();
        virtual int reserved4();
        virtual int reserved5();
        virtual int reserved6();
        virtual int reserved7();
        virtual int reserved8();
        virtual int queryValue(int);
    };
    int result;
    if (((VirtualQuery *)object)->canQuery()) {
        result = ((VirtualQuery *)object)->queryValue(argument);
    } else {
        result = fallback;
    }
    return result;
}
#pragma cplusplus reset
void callGameStateHandler(void) {
    /* Call the state handler registered in the current game-loop state's
     * 0x14-byte table entry (gGameModeTable indexed by gGameStateIndex), if any. */
    void (*handler)(void);
    handler = *(void (**)(void))(gGameModeTable + gGameStateIndex * 0x14);
    if (handler != 0)
        handler();
}

/* Store the enable flag in gAudioHooksEnabled, switch to audio game state 0x12, then install (or remove) the AXFX volume-menu hooks. */ void setAudioHooksEnabled(unsigned char enabled) {
    extern unsigned char gAudioHooksEnabled;
    extern void callGameStateHandler(void);
    extern void AXFXSetHooks_8020DE10(void (*)(void), int, unsigned char);

    /* Enable/disable AXFX hooks for the audio state, storing the flag and applying state 0x12. */
    gAudioHooksEnabled = enabled;
    ((void (*)(int))setActiveGameState)(0x12);
    AXFXSetHooks_8020DE10((void (*)(void))handleVolumeMenuEvent, gAudioHooksEnabled ? (int)callGameStateHandler : 0, gAudioHooksEnabled);
}

extern int challengeSystemEventAlias(void), gameLoopWantsRestart(void), mpClientIsRunning(void), mpClientRestartStub(void);
extern int mpClientEmptyModeStub(int), restartPhysicsFade(void), refreshAllParticipantFlags(void), clearSessionPendingAchievementsThunk(void);
extern int Abend_Log(void *);
extern void setAudioHooksEnabled(unsigned char);
extern void setActiveGameState(int);
extern unsigned char sGameLoopRunning, lbl_8055D3D5;
extern char lbl_802FBF80[];
#pragma push
#pragma dont_inline on
/* Confirm callback of the four-entry game-loop menu (registered with the menu by
 * applyGameLoopMenuState(handleGameLoopMenuConfirm, callGameStateHandler, entry); handleMenuInput/handleMenuInputAlternate call it
 * with the highlighted entry, or with 0 when the menu is cancelled).
 *
 * Entry 1 restarts the run -- physics first, then the participant flags and the
 * race reset -- and entry 3 stops the game loop and marks the frame result as
 * final.  Entry 2 only switches the AXFX audio hooks on and deliberately skips
 * re-entering the current state.  The mp-client queries gameLoopWantsRestart/mpClientIsRunning
 * are stubs that answer 0, so the restart path always takes its first branch and
 * the "ignoring mp client 'restart' request" log is dead code.
 * Always answers 1, which keeps the menu's "still selecting" flag cleared. */
/* Confirm callback of the game-loop menu: restart the run (entry 1), install the AXFX audio hooks (entry 2) or stop the loop (entry 3), then reapply the current game state; always reports "selection done". */ int handleGameLoopMenuConfirm(int menuEntry) {
#define MENU_NONE        0
#define MENU_RESTART     1
#define MENU_AUDIO_HOOKS 2
#define MENU_STOP        3
#define MpClientWantsRestart gameLoopWantsRestart /* stub: always 0 */
#define MpClientIsRunning    mpClientIsRunning /* stub: always 0 */
#define kIgnoreRestartMsg lbl_802FBF80    /* "gameloop: ignoring mp client 'restart' request" */
#define sLoopRunning  sGameLoopRunning        /* game loop keeps polling while set */
#define sNoRestart    lbl_8055D3D5        /* frame result: this was the last run */
#define sCurrentState gGameStateIndex        /* game-loop state table index */

    int reapplyState = 1;
    if (challengeSystemEventAlias() == 0) {
        switch (menuEntry) {
        case MENU_NONE: break;
        case MENU_RESTART:
            if (MpClientWantsRestart() == 0) restartPhysicsFade();
            else if (MpClientIsRunning() != 0) mpClientEmptyModeStub(2);
            else ((int (*)(char *, ...))Abend_Log)(kIgnoreRestartMsg);
            refreshAllParticipantFlags();
            clearSessionPendingAchievementsThunk();
            break;
        case MENU_STOP:
            if (MpClientWantsRestart() == 0) {
                sLoopRunning = 0;
                sNoRestart = 1;
            } else if (MpClientIsRunning() != 0) sLoopRunning = 0;
            else mpClientRestartStub();
            break;
        case MENU_AUDIO_HOOKS:
            reapplyState = 0;
            setAudioHooksEnabled(1);
            break;
        }
    }
    if (reapplyState != 0) setActiveGameState(sCurrentState);
    return 1;

#undef MENU_NONE
#undef MENU_RESTART
#undef MENU_AUDIO_HOOKS
#undef MENU_STOP
#undef MpClientWantsRestart
#undef MpClientIsRunning
#undef kIgnoreRestartMsg
#undef sLoopRunning
#undef sNoRestart
#undef sCurrentState
}
#pragma pop
/* AXFX back-key hook: enter game state 0x12 and install the volume-menu callbacks (state handler only while gAudioHooksEnabled); returns whether the back key (0x58) was pressed. */ int applyAudioHookState(int backPressed) {
    /* Set audio state to 0x12 and install/update AXFX hooks based on gAudioHooksEnabled;
               returns 1 if backPressed is 1, else 0. */
    ((void (*)(int))setActiveGameState)(0x12);
    AXFXSetHooks_8020DE10((void (*)(void))handleVolumeMenuEvent, gAudioHooksEnabled ? (int)callGameStateHandler : 0, gAudioHooksEnabled);
    if (backPressed == 1) return 1;
    return 0;
}

/* Volume-menu callback: on back/exit (0x58/0xD) with selection 2, enter game state 0x18 and install the applyAudioHookState AXFX hook; otherwise re-enter state 1 with the game-loop menu params when audio hooks are enabled, or re-apply the current state. */ int handleVolumeMenuEvent(int menuSelection, int msg) {
    /* Handle a UI/menu event: for event 2 with param 0x58 or 0x0D, switch to
     * state 0x18 and install AXFX hook applyAudioHookState, returning 1; otherwise
     * apply state 1 with callbacks handleGameLoopMenuConfirm/callGameStateHandler when gAudioHooksEnabled
     * is set, or restore gGameStateIndex, and return whether event is 5. */
    if (menuSelection == 2 && (msg == 0x58 || msg == 0xd)) {
        ((void (*)(int))setActiveGameState)(0x18);
        AXFXSetHooks_80210950((void *)applyAudioHookState, 0);
        return 1;
    }
    if (gAudioHooksEnabled != 0) {
        ((void (*)(int))setActiveGameState)(1);
        applyGameLoopMenuState((void *)handleGameLoopMenuConfirm, (void *)callGameStateHandler, 2);
    } else {
        ((void (*)(int))setActiveGameState)(gGameStateIndex);
    }
    return menuSelection == 5;
}

extern int findContextLeagueIndex(int);
extern int handlePopupEvent(int);
extern int isGameplayOverlayActive(int);
extern int gameLoopWantsRestart(void);
extern int isPhysicsReady(void);
extern int setCameraWantedSubjectForPlayer(int, int);
extern void applyGameLoopMenuState(void *, void *, int);
extern void Sound_start(void);
extern void resumeSoundManager(void);
extern void pauseSoundManager(void);
extern void dispatchSettingCommandSlot0(int, int);
extern char sDmaTestPausedLog[];
#pragma push
#pragma dont_inline on
/* Dispatch a UI/menu event for a context, gating by current screen state and invoking event-specific handlers. */
void dispatchGameLoopKey(int key, int inputNibble) {
    int playerIndex;
    int (*eventFilter)(int);
    int selection;

    playerIndex = findContextLeagueIndex(inputNibble);
    if (playerIndex < 0) goto done;
    if (handlePopupEvent(key) != 0) goto done;
    if (modeIgnoresRepeatedInput() != 0 && inputNibble != gLastInputNibble) goto done;

    eventFilter = *(int (**)(int))((char *)sActiveGameState + 4);
    if (eventFilter != 0 && eventFilter(key) != 0) goto done;
    if (key == 0x60) goto done;

    if (key >= 0x60) goto high_event;
    if (key == 0x50) goto event_50;
    if (key >= 0x50) goto check_5c;
    if (key == 0x1B) goto event_1b;
    if (key >= 0x1B) goto default_event;
    if (key != 0x0A) goto default_event;
    goto done;

check_5c:
    if (key != 0x5C) goto default_event;
    goto event_5c;

high_event:
    if (key >= 0x121) goto check_124;
    if (key == 0x7E) goto done;
    if (key >= 0x7E) goto default_event;
    if (key != 0x70) goto default_event;
    goto event_50;

check_124:
    if (key == 0x124) goto event_124;
    if (key >= 0x124) goto default_event;
    if (key < 0x123) goto done;
    goto default_event;

event_1b:
    if (Sound_isActive() == 0 &&
        getOverlayFadeValue() == 0 &&
        isGameplayOverlayActive(playerIndex) != 0) {
        applyGameLoopMenuState((void *)handleGameLoopMenuConfirm, (void *)callGameStateHandler, 0);
        setActiveGameState(1);
    }
    goto done;

event_50:
    if (gameLoopWantsRestart() == 0 && Sound_isActive() == 0) {
        if (isPhysicsReady() != 0) {
            Sound_start();
            resumeSoundManager();
        } else {
            __AXDSPInitCallback_801769E0();
            pauseSoundManager();
        }
    }
    goto done;

event_124:
    selection = getPlayerConfigLong(playerIndex);
    if (selection != -1) {
        selection = getPlayerConfigLong(playerIndex);
        setCameraWantedSubjectForPlayer(selection, playerIndex);
    }
    goto done;

event_5c:
    if (isPhysicsReady() == 0) {
        ((int (*)(char *, ...))Abend_Log)(sDmaTestPausedLog);
    }
    goto done;

default_event:
    dispatchSettingCommandSlot0(key, (int)sPlayerRecords);

done:
    return;
}
#pragma pop

#pragma scheduling on
extern int dispatchPlayerOverlayHandler(int, int);
extern int handleSettingCommand(int, int, int);
extern int getPlayerSlotState(int);
extern int setPlayerSlotState(int, int);
extern int GetRacerCount(void);
extern int pollSlotConfigChange(int, int *, int *);
extern int getPlayerConfigLong(int);
extern void *getCarRecord(void);
/* Polls per-slot controller/input events and dispatches them: acknowledges type 0/3
 * changes (updating slot state or cycling a config entry in sPlayerRecords when the
 * global at getCarRecord()+0x30 is not 3), and forwards other event types to
 * dispatchPlayerOverlayHandler. */
/* Poll per-slot controller/config change events for all players and dispatch them: update slot state, cycle a setting value, or forward to the player's overlay handler. */ void pollPlayerInputEvents(void) {
    int eventType;
    int eventParam;
    char *slotData = (char *)&sPlayerRecords;
    int slot = 0;

    goto check;

loop:
    eventType = 0;
    eventParam = 0;
    if (pollSlotConfigChange(slot, &eventType, &eventParam) != 0) {
        switch (eventType) {
        case 3:
            getPlayerConfigLong(slot);
            if (*(int *)((char *)getCarRecord() + 0x30) != 3) {
                if (getPlayerSlotState(slot) != 0)
                    setPlayerSlotState(slot, 0);
                else
                    setPlayerSlotState(slot, 3);
            }
            break;
        case 0:
            getPlayerConfigLong(slot);
            if (*(int *)((char *)getCarRecord() + 0x30) != 3)
                handleSettingCommand(slot, 0, (int)slotData);
            break;
        default:
            ((int (*)(int, int, int))dispatchPlayerOverlayHandler)(slot, eventType, eventParam);
            break;
        }
    }
    slotData += 8;
    slot++;
check:
    if (slot < GetRacerCount())
        goto loop;
}

extern int HomeMenu_isActive(void);
extern int Sound_isActive(void);
extern int findGameLoopMenuPlayerIndex(void);
extern int isTipsOverlayShown(void);
extern int isChallengeMenuAllowed(void);
extern void enableAudioGameLoopMenu(void *, void *, int);
extern void setActiveController(int);
extern void updateAllPadStates(void);
extern int getActivePhysicsCommandFlags(void);
extern int isInputPending(void);
extern int readLatestKey(void);
extern int isVolumeMenuOpen(void);
extern void requestPhysicsMode(int, int);
extern void dispatchGameLoopKey(int, int);
extern unsigned char lbl_8055D3ED;
#pragma push
#pragma dont_inline on
/* Per-frame game-loop step: mirror the Home-menu flag into the sound state,
 * open the game-loop menu when play is idle, run input/audio updates, then
 * dispatch key events (suppressed while the Home menu is open). */
void GameLoop_handleHomeAndKeys(void) {
#define gLastHomeState  lbl_8055D3ED
#define gGameStateTable gGameModeTable
#define gCurrentState   sActiveGameState
#define gLastStateTick  gLastInputNibble
    int homeState;
    int value;
    int key;
    int keyCode;

    homeState = HomeMenu_isActive();
    if ((unsigned int)homeState != (unsigned int)gLastHomeState) {
        gLastHomeState = homeState;
        if (Sound_isActive() == 0 &&
            isPopupActive() == 0 &&
            gCurrentState == (void *)gGameStateTable) {
            if (homeState == 0) {
                Sound_start();
                resumeSoundManager();
            } else {
                __AXDSPInitCallback_801769E0();
                pauseSoundManager();
            }
        }
    }

    if (HomeMenu_isActive() == 0 &&
        isPopupActive() == 0 &&
        isTipsOverlayShown() == 0 &&
        isChallengeMenuAllowed() != 0 &&
        getOverlayFadeValue() == 0 &&
        gCurrentState == (void *)gGameStateTable) {
        value = findGameLoopMenuPlayerIndex();
        if (value != -1) {
            enableAudioGameLoopMenu((void *)handleGameLoopMenuConfirm, (void *)callGameStateHandler, 0);
            setActiveGameState(1);
            gLastStateTick = value;
        }
    }

    setActiveController(-1);
    updateAllPadStates();
    if ((getActivePhysicsCommandFlags() & 0x4000) == 0) {
        pollPlayerInputEvents();
    }

    if (isInputPending() == 0)
        return;
    key = readLatestKey();
    value = HomeMenu_isActive();
    key &= ~((-value | value) >> 31);
    if ((unsigned short)key == 0)
        return;
    if ((getActivePhysicsCommandFlags() & 0x4000) != 0) {
        keyCode = key & 0xFFFF;
        if (keyCode != 0x58 && keyCode != 0xD)
            goto call_key;
        if (Sound_isActive() != 0 ||
            isVolumeMenuOpen() != 0 ||
            getOverlayFadeValue() != 0)
            goto call_key;
        requestPhysicsMode(2, 0);
        return;
    }
call_key:
    dispatchGameLoopKey((unsigned short)key, getInputNibble());
#undef gLastStateTick
#undef gCurrentState
#undef gGameStateTable
#undef gLastHomeState
}
#pragma pop
extern int isE3DemoOptionSet(void);
extern int copyPadStateRecord(void *, int);
extern int KERNEL_GetTimeMs(void);
extern int gLastInputTick;
int checkPlayerSnooze(void) {
    /* With boot option 0x400 set: scan all four pads' button flags; when no input
       was seen and the last-input tick (gLastInputTick, 0 = unset) is more than
       0xEA60 (60000) ms in the past, return 1 ("snoozing"); otherwise stamp the
       current time and return 0. */
    unsigned char padState[0x68];
    int nowMs, inputSeen, padIndex, lastTick;
    if (isE3DemoOptionSet() != 0) {
        nowMs = KERNEL_GetTimeMs();
        inputSeen = 0;
        padIndex = 0;
        do {
            if (copyPadStateRecord(padState, padIndex) != 0) {
                if (padState[0x20]) inputSeen = 1;
                if (padState[0x21]) inputSeen = 1;
                if (padState[0x22]) inputSeen = 1;
                if (padState[0x23]) inputSeen = 1;
                if (padState[0x24]) inputSeen = 1;
                if (padState[0x25]) inputSeen = 1;
                if (padState[0x26]) inputSeen = 1;
                if (padState[0x27]) inputSeen = 1;
            }
            padIndex++;
        } while (padIndex < 4);
        if (inputSeen != 0) goto update;
        lastTick = gLastInputTick;
        if (lastTick == 0) goto update;
        if (lastTick == 0) goto update_end;
        if (nowMs <= lastTick) goto update_end;
        if (nowMs - lastTick <= 0xEA60) goto update_end;
        return 1;
    }
    goto exit;
update:
    gLastInputTick = nowMs;
update_end:
    return 0;
exit:
    return 0;
}

/* One pass of the game loop (fn_8000C000 calls it while sGameLoopRunning stays
 * set): gives every player the game value in its record -- the one-shot override
 * queued by queuePlayerGameOverride when there is one, otherwise the record's own value,
 * which the override is then cleared back to -- runs the per-frame subsystems,
 * the current game mode's frame callback and the menu/pause and key handling,
 * and finally clears the running flag when the race is over, when it has been
 * finished off or when the player has been idle for a minute. */
void runGameLoopPass(void) {
    extern char sRaceOverMsg[], sSnoozeMsg[];
    struct PlayerRecord *playerRecord = (struct PlayerRecord *)&sPlayerRecords;
    int playerIndex = 0;

    goto check;
loop:
    if (playerRecord->override == NO_OVERRIDE) {
        requestCameraMode(playerRecord->value, playerIndex, 0);
    } else {
        requestCameraMode(playerRecord->override, playerIndex, 0);
        playerRecord->override = NO_OVERRIDE;
    }
    playerRecord++;
    playerIndex++;
check:
    if (playerIndex < getSceneEntryCount())
        goto loop;

    updateTimedOverlayState();
    updateFrameData();
    updatePhysDriver();
    ((void (*)(int))applyToBothChannels)(Sound_isActive() == 0);
    /* the current game mode's (sActiveGameState) per-frame callback */
    if (*(void (**)(void))((char *)sActiveGameState + 8))
        (*(void (**)(void))((char *)sActiveGameState + 8))();
    GameLoop_handleHomeAndKeys();
    if (getRacePhase() == 3) {
        ((void (*)(char *, ...))Abend_Log)(sRaceOverMsg);
        sGameLoopRunning = 0;
    } else if (getModeExitRequest() != 0) {
        sGameLoopRunning = 0;
    }
    if (checkPlayerSnooze() != 0) {
        ((void (*)(char *, ...))Abend_Log)(sSnoozeMsg);
        startDspIfIdle();
    }
}

/* Game-loop startup: reset the two module-level 3-float vectors to (1000.0, 0.0, 0.0). */ void resetGameLoopVectors(void) {
    /* Game-loop startup: reset the two module-level 3-float vectors to (1000.0, 0.0, 0.0). */
    float zeroValue = sZeroValueFloat;
    float highValue = sFarPlaneFloat;
    *(volatile float *)lbl_8034F5F8 = highValue;
    ((volatile float *)lbl_8034F5F8)[2] = zeroValue;
    ((volatile float *)lbl_8034F5F8)[1] = zeroValue;
    *(volatile float *)lbl_8034F604 = highValue;
    ((volatile float *)lbl_8034F604)[2] = zeroValue;
    ((volatile float *)lbl_8034F604)[1] = zeroValue;
}

/* No-op callback stub: another empty default slot in this module's run-callback table; does nothing in this build. */ void noopFramePollEndHook(void) {
    /* No-op end-of-game-loop hook: invoked with the final frame count once frame
     * polling ends, just before the run's result is reported. Does nothing here. */
    return;
}

/* Handles a command/value lookup for this module. For command 0, it treats *outValue as an element in a ring buffer (lbl_8034F5D8, count lbl_8055D3E0) and replaces it with the next element; specific command IDs map to fixed output values and report handled. */
/* Resolve a setting command into a value written through outPtr: command 0 cycles the allowed-value ring, other commands return fixed values. slot is unused (callers pass 0). */ int handleSettingCommand(int slot, int command, int outPtr) {
    int *entry;
    int count, found, i;
    int *outValue = (int *)outPtr;

    switch (command) {
    case 0:
        entry = lbl_8034F5D8;
        count = lbl_8055D3E0;
        found = 0;
        for (i = 0; i < count; i++) {
            if (*outValue == *entry) {
                *outValue = lbl_8034F5D8[(i + 1) % count];
                found = 1;
                break;
            }
            entry++;
        }
        if (found == 0) *outValue = lbl_8034F5D8[0];
        break;
    case 0x170: *outValue = 0; return 1;
    case 0x171: *outValue = 1; return 1;
    case 0x172: *outValue = 2; return 1;
    case 0x173: *outValue = 4; return 1;
    case 0x373: *outValue = 7; return 1;
    case 0x174: *outValue = 5; return 1;
    case 0x175: *outValue = 6; return 1;
    case 0x176: *outValue = 10; return 1;
    case 0x376: *outValue = 16; return 1;
    default: break;
    }
    return 0;
}

/* Forward a command to the dispatcher handleSettingCommand with slot 0, writing its result through outPtr. */
/* Forward a setting command to handleSettingCommand with slot 0, writing the result through outPtr. */ void dispatchSettingCommandSlot0(int command, int outPtr) { handleSettingCommand(0, command, outPtr); }

extern char sDmaDrawTimeLogFormat[];
extern float sNinetyNineFloat;
extern int isDirectToTrackOptionSet(void);
extern int isProfileOptionSet(void);
extern int isDspMode1Selected(void);
extern int isDspMode2Selected(void);
extern int enterSceneLoop(void);
extern int consumeRestartRequest(void);
extern int consumeGameRestartRequest(void);
extern void finalizePendingAwardsIfIdle(void);
extern void commitPendingAchievementsThunk(void);
#pragma push
#pragma dont_inline on
#pragma cplusplus on
extern "C" void runGameLoop(void *context, int callback) {
    struct Interface {
        virtual void begin(void);
        virtual void submit(void *);
        virtual void finish(void);
    };
    unsigned char frameResult[0xA8];
    int isActive;
    int frameLimit;
    int frameCount;
    int sampleValue;

    /* Runs the main game-loop sequence: initializes state, polls/updates frames
     * until the running flag clears (or a frame limit expires), submits the
     * frame result through the optional callback interface, handles post-frame
     * transitions, and may restart; finally tears down via context. */
    isActive = isGameActive();
    startupGameSession(context);
    requestPhysicsMode(0x1200, 0);
    if (callback != 0) {
        ((Interface *)callback)->begin();
    }

restart:
    resumeSoundManager();
    sGameLoopRunning = 1;
    if (isActive == 0) {
        isDirectToTrackOptionSet();
    }
    requestPhysicsMode(0x10002, 0);

    sampleValue = isProfileOptionSet();
    frameLimit = ((-sampleValue | sampleValue) >> 31) & 0x1F4;
    frameCount = 0;
    resetGameLoopVectors();
    goto state_check;

poll:
    runGameLoopPass();
    if (*(volatile unsigned char *)&sGameLoopRunning != 0) {
        renderGameFrame();
    }
    frameCount++;
    if (frameLimit == 0 || frameCount < frameLimit) {
        goto state_check;
    }
    *(volatile unsigned char *)&sGameLoopRunning = 0;
state_check:
    if (*(volatile unsigned char *)&sGameLoopRunning != 0) {
        goto poll;
    }

    ((void (*)(int))noopFramePollEndHook)(frameCount);
    ((void (*)(char *, ...))Abend_Log)(sDmaDrawTimeLogFormat, sNinetyNineFloat);
    prepareFrameResult(frameResult);
    if (callback != 0) {
        ((Interface *)callback)->submit(frameResult);
    }

    if (frameResult[0xD] != 0 && frameResult[0xE] == 0) {
        finalizePendingAwardsIfIdle();
        commitPendingAchievementsThunk();
    } else {
        clearSessionPendingAchievementsThunk();
    }

    if (isDspMode1Selected() != 0) {
        goto restart;
    }
    if (isDspMode2Selected() != 0) {
        clearHeapVerboseFlag();
        do {
            enterSceneLoop();
        } while (consumeRestartRequest() != 0);
        setHeapVerboseFlag();
    }
    requestPhysicsMode(0x1200, 0);
    if (consumeGameRestartRequest() != 0) {
        goto restart;
    }

    if (callback != 0) {
        ((Interface *)callback)->finish();
    }
    shutdownGameSession((int)context);
}
#pragma cplusplus reset
#pragma pop
extern void *memcpy(void *, const void *, unsigned int);
extern void runGameLoop(void *, int);
#pragma scheduling invalid_target
/* Copies the game context into a local scratch copy, forces one record with the last-frame flag, refreshes any 0x50-tagged records in place, and runs the frame-sequence engine on that copy. */ void restartGameFromContext(void *context) {
    /* Copies a game context buffer (32-byte header, a run of 0x78-byte records,
     * and the 4-word tail) into a local buffer, resets the record count to 1 and
     * sets the "last" flag, then runs the frame-sequence engine (runGameLoop)
     * on the local copy.  Records whose +0x20 tag equals 0x50 are re-copied at
     * the local header's offsets while the rest of the buffer is carried over
     * verbatim by the initial bulk copy. */
    struct Header { unsigned char h0, h1, h2, h3, h4, h5, h6, h7, h8, h9, h10, h11, h12, h13, h14, h15, h16, h17, h18, h19, h20, h21, h22, h23, h24, h25, h26, h27, h28, h29, h30, h31; };
    struct Payload { unsigned int words[0xF0]; int count; };
    struct Tail { int a, b, c, d; };
    struct Context { struct Header header; struct Payload payload; struct Tail tail; int last; } local;
    unsigned char *srcBytes = (unsigned char *)context;
    unsigned char *record;
    unsigned char *dst;
    int recordIndex;

    local.header = *(struct Header *)srcBytes;
    local.payload = *(struct Payload *)(srcBytes + 0x20);
    local.tail = *(struct Tail *)(srcBytes + 0x3E4);
    local.payload.count = 0;
    local.last = local.payload.count | 1;
    local.payload.count = 1;
    dst = (unsigned char *)&local;
    record = srcBytes;
    recordIndex = 0;
    while (recordIndex < *(int *)(srcBytes + 0x3E0)) {
        if (*(volatile int *)(record + 0x20) == 0x50) {
            *(unsigned int *)(dst + 0x20) = *(unsigned int *)(record + 0x20);
            *(struct Header *)(dst + 0x24) = *(struct Header *)(record + 0x24);
            *(struct Header *)(dst + 0x44) = *(struct Header *)(record + 0x44);
            *(struct Header *)(dst + 0x64) = *(struct Header *)(record + 0x64);
            *(unsigned int *)(dst + 0x84) = *(unsigned int *)(record + 0x84);
            *(unsigned int *)(dst + 0x88) = *(unsigned int *)(record + 0x88);
            *(unsigned int *)(dst + 0x8C) = *(unsigned int *)(record + 0x8C);
            dst[0x90] = record[0x90];
            *(unsigned int *)(dst + 0x94) = *(unsigned int *)(record + 0x94);
        }
        record += 0x78;
        recordIndex++;
    }
    runGameLoop(&local, 0);
}

/* Builds the camera/view matrices, applies the current camera position to the
 * renderer, draws the "DEMO" overlay text, updates UI state, and finalizes. */
/* Draw the "DEMO" overlay: default view matrix, load it, apply the demo camera projection, shadowed text, then flush queued drawing and reset alpha. */ void drawDemoOverlayScreen(void) {
    char viewMatrix[0x38];

    initDefaultViewMatrix((int *)viewMatrix);
    DrawList_loadMatrix((int *)viewMatrix);
    setCameraProjection(sDemoNearFloat, sFarPlaneFloat, sDemoFovFloat);
    ((int (*)(int, int, const char *, ...))drawShadowedText)(-0x100, 9, (const char *)&sDemoString,
        sDemoNearFloat, sDemoTextXFloat, sDemoTextYFloat);
    flushQueuedDrawing();
    DrawList_resetAlpha();
}

#pragma scheduling on
int handleSettingCommand(int, int, int);
extern float sFarPlaneFloat, sZeroValueFloat;
int initDefaultViewMatrix(int *);
int DrawList_loadMatrix(int *);
int setCameraProjection(float, float, float);
int drawShadowedText(int, int, int *, float, float, float);
int flushQueuedDrawing(void);
int DrawList_resetAlpha(void);
extern int sDemoString;
extern float sDemoNearFloat, sDemoFovFloat, sDemoTextXFloat, sDemoTextYFloat;
/* Set the queued one-shot player override for one player, or for all four players when playerIndex is -1. */ void queuePlayerGameOverride(int value, int playerIndex) {
    /* Set the queued one-shot override for one player, or for all four when index is -1. */
    int i;
    if (playerIndex == -1) {
        i = 0;
        do {
            ((int (*)(int, int))queuePlayerGameOverride)(value, i);
            i++;
        } while (i < 4);
        return;
    }
    *(int *)((char *)&sPlayerRecords + playerIndex * 8 + 4) = value;
}

/* Return the label string for the current menu state (gGameStateIndex: 0=Off, 19=Special, 20=Garage). */
int *getMenuStateLabel(void) {
    switch (gGameStateIndex) {
    case 0: return &stateLabelOff;
    case 19: return &stateLabelSpecial;
    case 20: return &stateLabelGarage;
    default: return &stateLabelUnknown;
    }
}

/* Advances the global UI/menu state (gGameStateIndex) through states 0 -> 20 -> 19 -> 0. */
/* Cycles the global game state index through 0 -> 20 -> 19 -> 0. */ void advanceGameState(void) {
    switch ((int)gGameStateIndex) {
    case 0: gGameStateIndex = 0x14; return;
    case 20: gGameStateIndex = 0x13; return;
    default:
    case 19: gGameStateIndex = 0; return;
    }
}

/* Cycle the UI/menu state (gGameStateIndex: 0=Off, 19=Special, 20=Garage) in the reverse of advanceGameState's order: 0 -> 19 -> 20 -> 0. */ void advanceGameStateReverse(void) {
    /* Cycles global UI/menu state gGameStateIndex: 0 -> 0x13, 19 -> 0x14, 20/default -> 0. */
    switch ((int)gGameStateIndex) {
    case 0: gGameStateIndex = 0x13; return;
    case 19: gGameStateIndex = 0x14; return;
    default:
    case 20: gGameStateIndex = 0; return;
    }
}

