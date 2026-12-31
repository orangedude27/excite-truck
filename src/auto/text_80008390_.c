// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef float f32;
extern void *getSceneState(void);
extern s32 getCameraFlags(void);
extern void setCameraFlags(s32);
#pragma small_data off
typedef struct { s32 *data; s32 count; char pad[0x40]; } IdList;
extern IdList gSoundTestCommandIds;
extern char gReplayStrings[];
extern char lbl_8034F3B0[];
#pragma small_data on
extern void *gReplayOverlay;
extern s32 gReplayClock[2];
extern u8 s_camerasMsgInited;
extern u8 s_changeCarMsgInited;
extern u8 s_pauseMsgInited;
extern u8 s_restartMsgInited;
extern u8 s_exitMsgInited;
extern u8 s_basicOverlayMsgInited;
extern u8 s_advancedOverlayMsgInited;
extern u8 s_pauseTitleMsgInited;
extern u8 s_playTitleMsgInited;
extern u8 s_promptLabelsResolved;
extern u32 cacheGeneration;
extern s32 sLabelFormat;
extern s32 sStringFormat;
extern s32 sTitleKey;
extern f32 sSixHundredFloatConst;
extern f32 sFourHundredFloatConst;
extern double lbl_805601C8;
extern void flushQueuedDrawing(void);
extern s32 getLocalizedText(void *);
extern void initLocalizedMessage(void *, void *);
extern void resolveLocalizedMessage(void *);
extern void boundedSprintf(void *, s32, void *, ...);
extern void setUiText(void *, void *, void *, ...);
extern void pushScreenOffset(void *, f32, f32);
extern void popScreenOffset(void *, s32);
extern s32 isPhysicsReady(void);
static inline void check_entry(void *ptr) {
    if (*(u32 *)((char *)ptr + 8) != cacheGeneration) {
        resolveLocalizedMessage(ptr);
    }
}
static inline s32 get_diff_4(void *ptr) {
    return gReplayClock[1] - *(s32 *)((char *)ptr + 4);
}
static inline s32 get_diff_8(void *ptr) {
    return gReplayClock[1] - *(s32 *)((char *)ptr + 8);
}
extern s32 getRecordEntryCount(void);
extern void setReplayModeEnabled(s32);
extern void getPlayerEntryCount(void);
extern s32 __AXGetStackHead_80137CFC(s32);
extern void setActiveController(void);
extern void *getPlayerConfigLong(s32);
extern void *createSaveObject(void *);
extern s32 KERNEL_GetTimeMs(void);
extern void setGameFlowState(s32);
extern void startCutsceneReplayPlayback(void);
extern void restartPhysicsFade(void);
extern s32 getActiveCameraMode(void);
extern s32 canAccessStatsThunk(void);
extern void resetHudState(void);
extern void setPlayerSlotState(s32, s32);
extern s32 isFrameLimitReached(void);
extern void __AXDSPInitCallback_801769E0(void);
extern void resumeSoundManager(void);
extern void pauseSoundManager(void);
extern void Sound_start(void);
extern s32 isInputPending(void);
extern s32 readLatestKey(void);
extern void getInputNibble(void);
extern s32 findContextLeagueIndex(void);
extern s32 Abend_Log(void *, ...);
extern void updateDebugReplay(void);
extern void updateUiAnimationClock(s32);
extern void startDspIfIdle(void);
extern s32 getOverlayFadeValue(void);
extern s32 SoundTest_keyToCommand(s32);
extern s32 isSoundTestModeCommand(s32);
extern void setCameraMode(s32);
extern void selectNextFreeCarSlot(s32);
extern void setGameInitialized(void);
extern s32 Abend_Panic(void *, s32, ...);
extern void activateDashSoundSlot(void);
extern void DrawList_beginFrame(void);
extern void DrawList_setViewport(s32, s32, s32, s32);
extern void updateFrameData(void);
extern void requestCameraMode(s32, s32, s32);
extern void updateGameFrame(s32, s32);
extern void initDefaultViewMatrix(void *);
extern void DrawList_loadMatrix(void *);
extern void setCameraProjection(float, float, float);
extern void callDrawScreenFade(float);
extern void DrawList_drawLetterboxBars(s32);
extern s32 isCscriptMoviePlayingBack(void);
extern void updateSelectionOverlay(s32);
extern void updateSessionCarInfo(s32);
extern void drawFullscreenQuad(s32);
extern void DrawList_shutdown(void);
extern void updateFrameDeltaTime(void);
extern void initPadStates(void);
extern void endFrameFlush(void);
extern void stopReplayPlayback(void);
extern void setCameraWantedSubjectForPlayer(void *, s32);
extern u8 gRestartRequestFlags[2];
extern char gSceneActive;
extern char lbl_8055D36C;
extern char lbl_805589B0;
extern char gOverlayFadeTimer[];
extern u8 sPrevHomeMenuActive;
extern u8 sSoundResumePending;
extern s32 sScreenWidth;
extern s32 sScreenHeight;
extern f32 sThousandFloatConst;
extern f32 sFovConst;
extern f32 lbl_805601E8;
extern s32 sSoundTestCommandIdTable[];
extern s32 g_soundTestVariant;
extern s32 sSoundTestMultiRecordCommandId;
extern char sTimeFormat[8];
extern char sRecordingString[4];
extern char sMovieNameFormat[8];
extern int sMoviePlayCount;
extern float sOneFloatConst;
extern float sUiZeroFloat;
extern float lbl_805601DC;
extern float lbl_805601E0;
extern float lbl_805601E4;
extern void beginCscriptMovieRecording(void);
extern void endCscriptMovieRecording(void);
extern int isCscriptRecordingActive(void);
extern void queueMoviePlayback(char *);
extern void resetMoviePlaybackState(void);
extern void setMoviePlayFlag(int);
extern void setCscriptDemoActive(int);
extern void setMoviePlayStartTick(float);
extern void setCscriptMovieEndTick(float);
extern int getPlaybackRangeSeconds(float *, float *);
extern float getGameTimeSeconds(void);
extern void queueTrackDeltaBackwardForPlayer(int);
extern void queueTrackDeltaForwardForPlayer(int);
extern void drawUITextf(int, int, const char *, ...);
extern int sprintf(char *, const char *, ...);
#define ID_LIST (&gSoundTestCommandIds)
static inline void IdList_Add(s32 *src) {
    s32 *data = gSoundTestCommandIds.data;
    s32 n = gSoundTestCommandIds.count;
    gSoundTestCommandIds.count = n + 1;
    data[n] = *src;
}
#define ID_PUSH(v) { s32 n_ = ID_LIST->count; ID_LIST->count = n_ + 1; ID_LIST->data[n_] = (v); }
void buildSoundTestCommandIds(void) {
    s32 *base = sSoundTestCommandIdTable;
    s32 i;
    s32 *p;
    ID_LIST->count = 0;
    if (getRecordEntryCount() > 1) IdList_Add(&sSoundTestMultiRecordCommandId);
    if (g_soundTestVariant == 0) {
        p = base;
        IdList_Add(p); IdList_Add(p + 1); IdList_Add(p + 2); IdList_Add(p + 3);
    } else {
        p = base + 4;
        IdList_Add(p); IdList_Add(p + 1); IdList_Add(p + 2); IdList_Add(p + 3); IdList_Add(p + 4);
    }
    for (i = 0; i < ID_LIST->count; i++) {
        if (ID_LIST->data[i] == 1) {
            p = base + 10;
            IdList_Add(p); IdList_Add(p + 1); IdList_Add(p + 2); IdList_Add(p + 3);
            break;
        }
    }
}
/* IdList_Contains: true if an ID is in the enabled-command list buildSoundTestCommandIds builds. */
#define IdList_Contains isSoundTestCommand
#pragma dont_inline on
#pragma scheduling invalid_target
/* Returns nonzero when commandId is one of the sound-test commands enabled by
   the ID list built in buildSoundTestCommandIds. */
s32 isSoundTestCommand(s32 commandId) {
    s32 i;
    s32 *ids = gSoundTestCommandIds.data;
    s32 count = gSoundTestCommandIds.count;
    for (i = 0; i < count; i++) {
        if (commandId == ids[i])
            return 1;
    }
    return 0;
}
#pragma scheduling on
#pragma dont_inline reset
#pragma dont_inline on
/* Toggle the given bits in the global flag state. */
/* Toggles the given bits of the cameraFlags mask: set bits clear, clear bits set. */ void toggleCameraFlags(s32 mask) {
    s32 flags = getCameraFlags();
    s32 newFlags = flags | mask;
    if (flags & mask)
        newFlags = flags & ~mask;
    setCameraFlags(newFlags);
}
#pragma dont_inline reset

extern s32 getSceneMirrorFlag(void);
extern s32 copyPadStateRecord(void *, s32);
extern s32 HomeMenu_isActive(void);
extern s32 g_uiMode;
extern u8 g_soundTestInputMode;
extern f32 g_uiIdleTimer;
extern f32 sOneFloatConst;
extern f32 sUiZeroFloat;
extern f32 sUiIdleSecondsPerFrame;
#pragma dont_inline on
#pragma optimization_level 2
s32 updateUiModeFromPad(void) {
    unsigned char sp[0x68];
    s32 old = *(volatile s32 *)&g_uiMode;
    u32 input;
    u32 bit;
    s32 allowed;
    /* Per-frame UI mode poller. When input is enabled (g_soundTestInputMode clear) and
     * the home-button flag is clear, read controller 0's pad state into sp and
     * map its button word at +0x40 to a new mode: 8/2 toggle 0xC/0xD by the
     * scene's mirror flag (getSceneMirrorFlag), 4 -> 7, 1 -> 0xE. Only bits in the
            * 0x8B mask count as activity; with none and an idle timer past its
       * threshold, fall back to mode 4 (attract). A mode change resets the timer
       * to 0 (sUiZeroFloat) unless it reverts from 4; otherwise the old mode is
       * kept. The timer always advances by one frame of seconds
       * (sUiIdleSecondsPerFrame = 0.0166834, the same value as sFrameSeconds).
       * Returns the current mode. */
    if (*(volatile u8 *)&g_soundTestInputMode == 0 && HomeMenu_isActive() == 0 && copyPadStateRecord(sp, 0) != 0) {
        input = *(u32 *)(sp + 0x40);
        if (input == 8) {
            s32 flag = getSceneMirrorFlag();
            s32 mode = 0xC;
            if (flag != 0)
                mode = 0xD;
            g_uiMode = mode;
        } else if (input == 2) {
            s32 flag = getSceneMirrorFlag();
            s32 mode = 0xD;
            if (flag != 0)
                mode = 0xC;
            g_uiMode = mode;
        } else if (input == 4) {
            g_uiMode = 7;
        } else if (input == 1) {
            g_uiMode = 0xE;
        }
        allowed = 0;
        bit = *(volatile u32 *)(sp + 0x40) - 1;
        if (bit <= 7 && ((1 << bit) & 0x8B))
            allowed = 1;
        if (allowed == 0 && g_uiIdleTimer > sOneFloatConst && g_uiMode != 4)
            g_uiMode = 4;
        if (g_uiMode != old) {
            if (g_uiIdleTimer > sOneFloatConst)
                goto set_timer;
            if (old != 4)
                goto restore_old;
        set_timer:
            g_uiIdleTimer = sUiZeroFloat;
            goto state_done;
        }
    restore_old:
        g_uiMode = old;
    state_done:
        g_uiIdleTimer += sUiIdleSecondsPerFrame;
    }
    return g_uiMode;
}
#pragma optimization_level reset
#pragma dont_inline off

#pragma dont_inline on
/* Return the active scene's mirror/reverse flag: bit 1 of the flags word at
 * +0x10 of the scene context returned by getSceneState. */
s32 getSceneMirrorFlag(void) {
    return (*(u32 *)((char *)getSceneState() + 0x10) >> 1) & 1;
}
#pragma dont_inline reset

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void updateReplayOverlay(s32 inputAction) {
    /* A localized label cached from the message table: key, resolved text, and the
       message-table generation it was resolved against. */
    typedef struct { const char *key; const char *text; u32 gen; } Msg;
    /* Overlay fade timing in replay milliseconds. */
    typedef struct { s32 pad; s32 fadeInStartMs; s32 fadeOutStartMs; } Timer;
    /* One replay action the HUD can show: its id plus the keys of its button
       prompt and of its label. */
    typedef struct { s32 id; const char *btn; const char *lbl; } Entry;
    /* Ids of the replay actions that are currently available (filled elsewhere). */
    typedef struct { s32 *data; s32 count; char pad[0x74]; } ReplayIdList;
    static char s_bssPad[0x20];
    static ReplayIdList s_availableActionIds;
    static Timer s_fadeTimer;
    static Msg s_camerasMsg, s_changeCarMsg, s_pauseMsg, s_restartMsg, s_exitMsg;
    static Msg s_basicOverlayMsg, s_advancedOverlayMsg, s_pauseTitleMsg, s_playTitleMsg;
    static Entry s_promptTable[7] = { { 1, 0, 0 } };
    static char s_camerasKey[] = "Replay:CAMERAS";
    static char s_changeCarKey[] = "Replay:CHANGE_CAR";
    static char s_pauseKey[] = "Replay:PAUSE";
    static char s_restartKey[] = "Replay:RESTART";
    static char s_exitKey[] = "Replay:EXIT";
    static char s_basicOverlayKey[] = "Replay:BASIC_OVERLAY";
    static char s_advancedOverlayKey[] = "Replay:ADVANCED_OVERLAY";
    static char s_pauseTitleKey[] = "Replay:PAUSE_TITLE";
    static char s_playTitleKey[] = "Replay:PLAY_TITLE";
    static char s_promptFormat[] = "prompt%d";
    static char s_cameraTypeKey[] = "camera_type";
    static char s_cameraRightKey[] = "Replay:CAMERA_RIGHT";
    static char s_cameraLeftKey[] = "Replay:CAMERA_LEFT";
    static char s_cameraUpKey[] = "Replay:CAMERA_UP";
    static char s_cameraDownKey[] = "Replay:CAMERA_DOWN";
    static char s_cameraDefaultKey[] = "Replay:CAMERA_DEFAULT";
    char promptKey[0x40];
    char labelKey[0x40];
    char savedOrigin[8];
    s32 entryId;
    Entry *entry;
    s32 idOffset;
    s32 promptIndex;
    u32 tableIndex;
    s32 idIndex;
    s32 action;
    s32 fadeElapsedMs;
    f32 fadeRatio;
    f32 slideX;
    f32 slideY;
    f32 fade;

    action = inputAction;
    if (gReplayOverlay != 0) {
        (void)s_bssPad;

        /* Fade in over the first 600 ms, then fade back out during the last 3 s. */
        fadeElapsedMs = gReplayClock[1] - s_fadeTimer.fadeInStartMs;
        if (fadeElapsedMs < 0x258) {
            fade = sOneFloatConst;
            fadeRatio = (f32)fadeElapsedMs / sSixHundredFloatConst;
            fade = (fade < fadeRatio) ? fade : fadeRatio;
            fade = (fade > sUiZeroFloat) ? fade : sUiZeroFloat;
        } else {
            fade = sOneFloatConst;
        }
        if (gReplayClock[1] - s_fadeTimer.fadeOutStartMs < 0xBB8) {
            fade = sOneFloatConst - fade;
        }
        slideY = sUiZeroFloat;
        slideX = sFourHundredFloatConst * fade;

        /* Lazily register the localized Replay:* labels; one flag byte each. */
        if ((s8)s_camerasMsgInited == 0) {
            initLocalizedMessage(&s_camerasMsg, s_camerasKey);
            s_camerasMsgInited = 1;
        }
        if ((s8)s_changeCarMsgInited == 0) {
            initLocalizedMessage(&s_changeCarMsg, s_changeCarKey);
            s_changeCarMsgInited = 1;
        }
        if ((s8)s_pauseMsgInited == 0) {
            initLocalizedMessage(&s_pauseMsg, s_pauseKey);
            s_pauseMsgInited = 1;
        }
        if ((s8)s_restartMsgInited == 0) {
            initLocalizedMessage(&s_restartMsg, s_restartKey);
            s_restartMsgInited = 1;
        }
        if ((s8)s_exitMsgInited == 0) {
            initLocalizedMessage(&s_exitMsg, s_exitKey);
            s_exitMsgInited = 1;
        }
        if ((s8)s_basicOverlayMsgInited == 0) {
            initLocalizedMessage(&s_basicOverlayMsg, s_basicOverlayKey);
            s_basicOverlayMsgInited = 1;
        }
        if ((s8)s_advancedOverlayMsgInited == 0) {
            initLocalizedMessage(&s_advancedOverlayMsg, s_advancedOverlayKey);
            s_advancedOverlayMsgInited = 1;
        }
        if ((s8)s_pauseTitleMsgInited == 0) {
            initLocalizedMessage(&s_pauseTitleMsg, s_pauseTitleKey);
            s_pauseTitleMsgInited = 1;
        }
        if ((s8)s_playTitleMsgInited == 0) {
            initLocalizedMessage(&s_playTitleMsg, s_playTitleKey);
            s_playTitleMsgInited = 1;
        }
        /* The prompt table's labels are the resolved texts; refresh them whenever the
           message table has been reloaded. */
        if ((s8)s_promptLabelsResolved == 0) {
            check_entry(&s_camerasMsg);
            s_promptTable[0].lbl = s_camerasMsg.text;
            check_entry(&s_changeCarMsg);
            s_promptTable[1].lbl = s_changeCarMsg.text;
            check_entry(&s_pauseMsg);
            s_promptTable[2].lbl = s_pauseMsg.text;
            check_entry(&s_restartMsg);
            s_promptTable[3].lbl = s_restartMsg.text;
            check_entry(&s_exitMsg);
            s_promptTable[4].lbl = s_exitMsg.text;
            check_entry(&s_basicOverlayMsg);
            s_promptTable[5].lbl = s_basicOverlayMsg.text;
            check_entry(&s_advancedOverlayMsg);
            s_promptTable[6].lbl = s_advancedOverlayMsg.text;
            s_promptLabelsResolved = 1;
        }

        /* Slide the whole HUD by (slideX, slideY) while it is drawing. */
        pushScreenOffset(savedOrigin, slideX, slideY);
        promptIndex = 0;
        for (tableIndex = 0, entry = s_promptTable; tableIndex < 7; tableIndex++, entry++) {
            entryId = entry->id;
            for (idIndex = 0, idOffset = 0; idIndex < s_availableActionIds.count; idOffset += 4, idIndex++) {
                if (entryId == *(s32 *)((char *)s_availableActionIds.data + idOffset)) {
                    boundedSprintf(promptKey, 0x40, s_promptFormat, promptIndex);
                    boundedSprintf(labelKey, 0x40, &sLabelFormat, promptIndex);
                    if (gReplayOverlay != 0) {
                        setUiText(gReplayOverlay, promptKey, &sStringFormat, entry->btn);
                        setUiText(gReplayOverlay, labelKey, &sStringFormat, entry->lbl);
                    }
                    promptIndex++;
                }
            }
        }
        popScreenOffset(savedOrigin, -1);

        /* Pause title blinks while the game is paused, play title while it runs. */
        if (isPhysicsReady() != 0) {
            if (gReplayClock[1] % 1000 < 500) {
                check_entry(&s_pauseTitleMsg);
                setUiText(gReplayOverlay, &sTitleKey, &sStringFormat, s_pauseTitleMsg.text);
            }
        } else {
            check_entry(&s_playTitleMsg);
            setUiText(gReplayOverlay, &sTitleKey, &sStringFormat, s_playTitleMsg.text);
        }

        /* Show the camera action the pad is currently mapped to (left/right swap in a
           mirrored scene). */
        if (action != 4) {
            if (action == 13 && getSceneMirrorFlag() != 0) {
                action = 12;
            } else if (action == 12 && getSceneMirrorFlag() != 0) {
                action = 13;
            }
            switch (action) {
            case 13:
                setUiText(gReplayOverlay, s_cameraTypeKey, &sStringFormat, getLocalizedText(s_cameraRightKey));
                break;
            case 12:
                setUiText(gReplayOverlay, s_cameraTypeKey, &sStringFormat, getLocalizedText(s_cameraLeftKey));
                break;
            case 14:
                setUiText(gReplayOverlay, s_cameraTypeKey, &sStringFormat, getLocalizedText(s_cameraUpKey));
                break;
            case 7:
                setUiText(gReplayOverlay, s_cameraTypeKey, &sStringFormat, getLocalizedText(s_cameraDownKey));
                break;
            default:
                setUiText(gReplayOverlay, s_cameraTypeKey, &sStringFormat, getLocalizedText(s_cameraDefaultKey));
                break;
            }
        }
        flushQueuedDrawing();
    }
}
#pragma pop

#pragma dont_inline on
/* Turns a key from the Shot dev-box keyboard (readLatestKey) into the sound-test
 * command RunSceneLoop runs; 0 means the key does nothing here.  Printable keys
 * arrive as their ASCII code (Enter, Esc, space, '+', ',', '-', '0'..'2', 'o')
 * and the special keys as 0x100+n; 0x170-0x176 are muted on purpose.  Whether a
 * command is honoured at all is decided by the enabled-command list buildSoundTestCommandIds
 * builds, which isSoundTestCommand looks the result up in. */
/* Maps a Shot dev-box keyboard code to a sound-test command id (0 = no command): printable keys arrive as ASCII, special keys as 0x100+n, and 0x170-0x176 are muted. */ s32 SoundTest_keyToCommand(s32 keyCode) {
    switch (keyCode) {
    case 0x125: return 2;      /* audio mode 0 (setCameraMode(0)) */
    case 0x126: return 4;      /* audio mode 1 (setCameraMode(1)) */
    case 0x128: return 5;      /* toggle sound flag bit 1 (toggleCameraFlags(1)) */
    case 0x127: return 3;      /* audio mode 2 (setCameraMode(2)) */
    case 0xD: return 0x13;     /* Enter */
    case 0x20: return 0xF;     /* space */
    case 0x6F: return 0xE;     /* 'o' */
    case 0x113: return 0x15;
    case 0x121: return 0x14;
    case 0x1B: return 0x12;    /* Esc: the caller turns this into 0x10 or 0x11 */
    case 0x122: return 0x15;
    case 0x170: return 0;
    case 0x171: return 0;
    case 0x172: return 0;
    case 0x173: return 0;
    case 0x174: return 0;
    case 0x175: return 0;
    case 0x176: return 0;
    case 0x31: return 0x17;    /* '1' */
    case 0x32: return 0x18;    /* '2' */
    case 0x30: return 0x19;    /* '0' */
    case 0x2D: return 0x1A;    /* '-' */
    case 0x2B: return 0x1B;    /* '+' */
    case 0x2C:                 /* ',' */
    default: return 0;
    }
}
#pragma dont_inline reset

#pragma dont_inline on
/* Sound-test command filter: true for the audio-mode commands 2..5 and command 0x15, which the sound-test input handler must not gate on the repeat-rate filter. */ s32 isSoundTestModeCommand(s32 command) {
    /* Sound-test command filter: true for 0x15 and the 2..5 audio-mode/flag commands. */
    switch (command) {
    case 0x15:
    case 2:
    case 3:
    case 4:
    case 5:
        return 1;
    default:
        return 0;
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Debug replay loop: shows the "debug replay!" overlay with the movie A/B ticks and the current
   time, and handles pad keys that set A/B points, reset, queue playback, toggle recording/demo
   and camera modes until ESC quits. */
void updateDebugReplay(void)
{
  char movieName[0x50];
  char viewMatrix[0x30];
  float playbackStart;
  float playbackEnd;
  char *replayStrings;
  int quitRequested;
  unsigned int lastPhysicsReady;
  int audioRestartPending;
  int inPlaybackRange;
  float gameTime;
  float textX;
  float textY;
  extern char gReplayStrings[];
  extern int sScreenWidth;
  extern int sScreenHeight;
  extern float sOneFloatConst;
  extern float sThousandFloatConst;
  extern float sFovConst;
  replayStrings = gReplayStrings;
  Abend_Log((void *) (0x1B0 + replayStrings));
  setGameFlowState(1);
  setCscriptDemoActive(1);
  quitRequested = 0;
  __AXDSPInitCallback_801769E0();
  restartPhysicsFade();
  beginCscriptMovieRecording();
  lastPhysicsReady = isPhysicsReady() == 0;
  audioRestartPending = 0;
  while (quitRequested == 0)
  {
    unsigned int physicsReady = (unsigned int) isPhysicsReady();
    if (physicsReady != lastPhysicsReady)
    {
      lastPhysicsReady = physicsReady;
      if (physicsReady == 0)
      {
        resumeSoundManager();
      }
      else
      {
        pauseSoundManager();
      }
    }
    updateFrameData();
    DrawList_beginFrame();
    DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
    updateGameFrame(1, 0);
    DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
    initDefaultViewMatrix((void *) viewMatrix);
    DrawList_loadMatrix((void *) viewMatrix);
    setCameraProjection(sOneFloatConst, sThousandFloatConst, sFovConst);
    playbackStart = 0.0f;
    playbackEnd = 0.0f;
    getPlaybackRangeSeconds(&playbackStart, &playbackEnd);
    gameTime = getGameTimeSeconds();
    inPlaybackRange = 0;
    if ((gameTime >= playbackStart) && (gameTime <= playbackEnd))
    {
      inPlaybackRange = 1;
    }
    if ((isCscriptMoviePlayingBack() == 0) || (inPlaybackRange == 0))
    {
      textX = (0.5f * ((float) sScreenWidth)) - 20.0f;
      textY = (0.5f * ((float) sScreenHeight)) - 20.0f;
      drawUITextf(-1, 10, sTimeFormat, sOneFloatConst, textX, textY, gameTime);
      textY += -25.0f;
      if (isCscriptRecordingActive() != 0)
      {
        drawUITextf((int) 0xFFFF0000, 10, sRecordingString, sOneFloatConst, textX, textY);
      }
      textY += -25.0f;
      if (isCscriptRecordingActive() == 0)
      {
        drawUITextf((int) 0xFF8040FF, 10, replayStrings + 0x1C0, sOneFloatConst, textX, textY, playbackStart);
      }
      textY += -25.0f;
      if (isCscriptRecordingActive() == 0)
      {
        drawUITextf((int) 0xFF4080FF, 10, replayStrings + 0x1CC, sOneFloatConst, textX, textY, playbackEnd);
      }
    }
    DrawList_shutdown();
    updateFrameDeltaTime();
    initPadStates();
    endFrameFlush();
    if (audioRestartPending != 0)
    {
      audioRestartPending = 0;
      __AXDSPInitCallback_801769E0();
    }
    if (isInputPending() != 0)
    {
      int key = readLatestKey();
      switch ((unsigned short) key)
      {
        case 0x1B:
          quitRequested = 1;
          break;

        case 0x2C:
          break;

        case 0x31:
          setMoviePlayStartTick(gameTime);
          Abend_Log((void *) (replayStrings + 0x1D8));
          break;

        case 0x32:
          setCscriptMovieEndTick(gameTime);
          Abend_Log((void *) (replayStrings + 0x1EC));
          break;

        case 0x2B:
          Abend_Log((void *) (replayStrings + 0x200));
          resetMoviePlaybackState();
          break;

        case 0x2D:
        case 0x30:
          endCscriptMovieRecording();
          __AXDSPInitCallback_801769E0();
          restartPhysicsFade();
          if ((key & 0xFFFF) == 0x30)
          {
            int movieIndex = sMoviePlayCount;
            sMoviePlayCount = movieIndex + 1;
            sprintf(movieName, sMovieNameFormat, movieIndex);
            queueMoviePlayback(movieName);
            Abend_Log((void *) (replayStrings + 0x218), movieName);
          }
          else
          {
            Abend_Log((void *) (replayStrings + 0x23C));
          }
          requestCameraMode(0x19, 0, 1);
          break;

        case 0x72:
          __AXDSPInitCallback_801769E0();
          restartPhysicsFade();
          beginCscriptMovieRecording();
          break;

        case 0x70:

        case 0x113:
          if (isPhysicsReady() != 0)
          {
            Sound_start();
          }
          else
          {
            __AXDSPInitCallback_801769E0();
          }
          setMoviePlayFlag(0);
          break;

        case 0x73:
          audioRestartPending = 1;
          setMoviePlayFlag(0);
          Sound_start();
          break;

        case 0x46:
          setMoviePlayFlag(1);
          break;

        case 0x66:
          setMoviePlayFlag(0);
          break;

        case 0x74:
          setCscriptDemoActive(0);
          break;

        case 0x54:
          setCscriptDemoActive(1);
          break;

        case 0x121:
          queueTrackDeltaForwardForPlayer(0);
          break;

        case 0x122:
          queueTrackDeltaBackwardForPlayer(0);
          break;

        case 0x170:
          requestCameraMode(4, 0, 0);
          break;

        case 0x171:
          requestCameraMode(0x11, 0, 0);
          setCameraMode(0);
          break;

        case 0x172:
          requestCameraMode(0x11, 0, 0);
          setCameraMode(1);
          break;

        case 0x173:
          requestCameraMode(0x11, 0, 0);
          setCameraMode(2);
          break;

        case 0x174:
          requestCameraMode(0x11, 0, 0);
          setCameraMode(3);
          break;

        case 0x175:
          requestCameraMode(0x11, 0, 0);
          setCameraMode(4);
          break;

        default:
          break;

      }

    }
  }

  setCscriptDemoActive(0);
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void RunSceneLoop(void) {
    register void *p14;
    register s32 var15;
    register s32 var16;
    register s32 var17;
    register s32 var18;
    register s32 var19;
    register s32 var20;
    register s32 var21;
    register s32 var22;
    register u32 var23;
    register char *p24;
    register s32 var25;
    register s32 var26;
    register s32 *p27;
    register char *p28;
    register s32 flag31;
    f32 view[3][4];
    u32 vv;
    var16 = 0;
    ((u8 *)&gRestartRequestFlags)[0] = var16;

    p24 = gReplayStrings;
    ((u8 *)&gRestartRequestFlags)[1] = var16;
    setReplayModeEnabled(0);
    getPlayerEntryCount();
    __AXGetStackHead_80137CFC(0);
    setActiveController();
    p14 = getPlayerConfigLong(0);
    gReplayOverlay = createSaveObject(p24 + 0x258);
    var15 = 1;
    gSceneActive = var15;
    lbl_8055D36C = var16;
    lbl_805589B0 = var15;
    gReplayClock[0] = KERNEL_GetTimeMs();
    gReplayClock[1] = var16;
    *(s32 *)(gOverlayFadeTimer + 4) = -0x258;
    *(s32 *)(gOverlayFadeTimer + 8) = var16;
    gOverlayFadeTimer[0] = var15;
    g_soundTestVariant = var16;
    setGameFlowState(1);
    startCutsceneReplayPlayback();
    restartPhysicsFade();
    var23 = 1;
    var22 = 0;
    var21 = 0;
    var20 = 0;
    var19 = KERNEL_GetTimeMs() - 0x7D0;
    var18 = getActiveCameraMode();
    var17 = 0;
    g_soundTestInputMode = var17;
    var16 = 0;
    if (canAccessStatsThunk() != 0)
        goto skip16;
    var16 = 1;
skip16:
    resetHudState();
    setPlayerSlotState(0, 0);
    KERNEL_GetTimeMs();
    p28 = gOverlayFadeTimer;
    var25 = 1;
    var26 = 0;
    p27 = gReplayClock;
    while (var22 == 0 || var21 < 0x3C) {
        buildSoundTestCommandIds();
        if (var22 != 0)
            var21++;
        else if (isFrameLimitReached() != 0 && KERNEL_GetTimeMs() > var19 + 0x7D0) {
            __AXDSPInitCallback_801769E0();
            restartPhysicsFade();
            var19 = KERNEL_GetTimeMs();
        }
        vv = isPhysicsReady();
        if (vv != var23) {
            var23 = vv;
            if (vv == 0)
                resumeSoundManager();
            else
                pauseSoundManager();
        }
        vv = HomeMenu_isActive();
        if (vv != sPrevHomeMenuActive) {
            sPrevHomeMenuActive = vv;
            if (vv != 0) {
                if (isPhysicsReady() == 0) {
                    sSoundResumePending = var25;
                    __AXDSPInitCallback_801769E0();
                } else {
                    sSoundResumePending = var26;
                }
            } else if (sSoundResumePending != 0) {
                Sound_start();
            }
        }
        if (isInputPending() != 0) {
            var15 = readLatestKey();
            if (HomeMenu_isActive() != 0)
                goto do_print;
            getInputNibble();
            if (findContextLeagueIndex() >= 0)
                goto check54;
        do_print:
            Abend_Log(p24 + 0x268);
            var15 = 0;
        check54:
            if ((s32)(unsigned short)var15 == 0x54)
                updateDebugReplay();
            if (var22 == 0 && g_soundTestInputMode != 0) {
                if ((unsigned short)var15 != 0) {
                    s32 cur = p27[1];
                    if (cur - *(s32 *)(p28 + 8) >= 0xBB8) {
                        if (cur - *(s32 *)(p28 + 4) >= 0x258)
                            *(s32 *)(p28 + 4) = cur;
                        else
                            *(s32 *)(p28 + 4) = 2 * cur - *(s32 *)(p28 + 4) - 0x258;
                    }
                    *(s32 *)(p28 + 8) = cur;
                }
                switch ((unsigned short)var15) {
                case 0x126:
                    if (var16 > 0)
                        var16--;
                    updateUiAnimationClock(1);
                    break;
                case 0x128:
                    if (var16 < 2)
                        var16++;
                    updateUiAnimationClock(1);
                    break;
                case 0x1B:
                    g_soundTestInputMode = var26;
                    break;
                case 0xD:
                    if (var16 == 2)
                        g_soundTestInputMode = var26;
                    else {
                        startDspIfIdle();
                        var22 = 1;
                    }
                    break;
                default:
                    break;
                }
                goto after_first;
            }
            if (getOverlayFadeValue() != 0) {
                var15 = 0;
                var15 = SoundTest_keyToCommand((unsigned short)var15);
                if (var15 != 0 && isSoundTestModeCommand(var15) == 0) {
                    s32 cur = p27[1];
                    if (cur - *(s32 *)(p28 + 8) >= 0xBB8) {
                        if (cur - *(s32 *)(p28 + 4) >= 0x258)
                            *(s32 *)(p28 + 4) = cur;
                        else
                            *(s32 *)(p28 + 4) = 2 * cur - *(s32 *)(p28 + 4) - 0x258;
                    }
                    *(s32 *)(p28 + 8) = cur;
                    {
                        s32 valid = 0;
                        if (cur - *(s32 *)(p28 + 8) < 0xBB8 && cur - *(s32 *)(p28 + 4) >= 0x258)
                            valid = 1;
                        if (!valid)
                            var15 = 0;
                    }
                }
            }
            if (var17 != 0 && (u32)(var15 - 2) <= 3)
                var15 = 0;
            if (var15 == 0x12)
                {
                    var15 = 0x10;
                    if (g_soundTestVariant == 0)
                        var15 = 0x11;
                }
            if (isSoundTestCommand(var15) == 0)
                var15 = 0;
            flag31 = var15 != 0;
            switch (var15) {
                case 0:
                    flag31 = 0;
                    break;
                case 1:
                    var17 = var17 == 0;
                    var20 = 0;
                    break;
                case 2:
                    var20 = 1;
                    var17 = 1;
                    setCameraMode(0);
                    break;
                case 3:
                    var20 = 1;
                    var17 = 1;
                    setCameraMode(2);
                    break;
                case 4:
                    var20 = 1;
                    var17 = 1;
                    setCameraMode(1);
                    break;
                case 5:
                    toggleCameraFlags(1);
                    break;
                case 6:
                    toggleCameraFlags(2);
                    break;
                case 7:
                    toggleCameraFlags(4);
                    break;
                case 8:
                    if (getRecordEntryCount() > 1)
                        selectNextFreeCarSlot(0);
                    break;
                case 9:
                    g_soundTestInputMode = var25;
                    break;
                case 10:
                    lbl_8055D36C = var26;
                    var19 = KERNEL_GetTimeMs();
                    __AXDSPInitCallback_801769E0();
                    restartPhysicsFade();
                    break;
                case 11:
                    if (isPhysicsReady() != 0) {
                        setGameInitialized();
                        Sound_start();
                    } else {
                        __AXDSPInitCallback_801769E0();
                    }
                    break;
                case 12:
                    lbl_805589B0 = (u8)lbl_805589B0 == 0;
                    break;
                case 13:
                    g_soundTestVariant = var26;
                    break;
                case 14:
                    g_soundTestVariant = var25;
                    break;
                case 15:
                case 16:
                case 17:
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                case 23:
                case 24:
                case 25:
                case 26:
                case 27:
                    break;
                default:
                    Abend_Panic(p24 + 0x274, var15);
                    break;
            }
            if (flag31 != 0)
                activateDashSoundSlot();
        }
    after_first:
        var15 = updateUiModeFromPad();
        DrawList_beginFrame();
        DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
        updateFrameData();
        requestCameraMode(var15, 0, var20);
        var20 = 0;
        updateGameFrame(1, 0);
        KERNEL_GetTimeMs();
        DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
        initDefaultViewMatrix(view);
        DrawList_loadMatrix(view);
        setCameraProjection(sOneFloatConst, sThousandFloatConst, sFovConst);
        if (var22 != 0) {
            callDrawScreenFade((float)var21 / 59.0f);
            pauseSoundManager();
        }
        DrawList_drawLetterboxBars(0);
        flag31 = KERNEL_GetTimeMs();
        if (HomeMenu_isActive() == 0) {
            p27[1] += flag31 - gReplayClock[0];
        }
        {
            s32 cur = p27[1];
            gReplayClock[0] = flag31;
            if (cur - *(s32 *)(p28 + 4) >= 0x258 && cur - *(s32 *)(p28 + 8) > 0xBB8 && cur - *(s32 *)(p28 + 8) < 0xE10)
                *(s32 *)(p28 + 4) = cur;
        }
        if (isCscriptMoviePlayingBack() == 0) {
            if (g_soundTestInputMode != 0)
                updateSelectionOverlay(var16);
            else
                updateReplayOverlay(var15);
        }
        if (g_soundTestInputMode == 0)
            updateSessionCarInfo(0);
        if (getOverlayFadeValue() != 0) {
            drawFullscreenQuad(getOverlayFadeValue() << 24);
        }
        DrawList_shutdown();
        updateFrameDeltaTime();
        initPadStates();
        endFrameFlush();
    }
    pauseSoundManager();
    stopReplayPlayback();
    setCameraWantedSubjectForPlayer(p14, 0);
    setCameraMode(var18);
    if (gReplayOverlay != 0) {
        void (**vt)(void *, int) = (void (**)(void *, int))*(void ***)gReplayOverlay;
        vt[2](gReplayOverlay, 1);
        gReplayOverlay = 0;
    }
    gSceneActive = 0;
    setReplayModeEnabled(1);
    ((u8 *)&gRestartRequestFlags)[0] = var16 == 1;
    ((u8 *)&gRestartRequestFlags)[1] = var16 == 2;
}
/* Main-loop entry thunk: tail-calls the scene loop, which initializes the subsystems, runs the per-frame update/dispatch cycle and tears down on exit. */ void enterSceneLoop(void) {
/* Main-loop entry thunk: tail-call the scene loop, which initializes the
       subsystems, runs the per-frame update/dispatch cycle and tears down on exit. */
    RunSceneLoop();
}

extern char gSceneActive;
char isSceneActive(void) {
    /* The scene-active flag byte: 1 while a scene is running, 0 during teardown. */
    return gSceneActive;
}

/* Consume the full-game restart request (byte 0 of gRestartRequestFlags): report 1 only
   while the game is not tearing down (gSceneActive == 0) and the flag is set, then clear it. */
s32 consumeGameRestartRequest(void) {
    s32 restartRequested = 0;

    if ((u8)gSceneActive == 0 && ((u8 *)&gRestartRequestFlags)[0] != 0)
        restartRequested = 1;
    ((u8 *)&gRestartRequestFlags)[0] = 0;
    return restartRequested;
}

#pragma optimization_level 2
/* Consume the second restart-request flag: report 1 only while the game is not tearing
   down (gSceneActive == 0) and byte 1 of the restart flags is set, then clear that byte. */
/* Consume the scene-restart request (gRestartRequestFlags byte 1): report 1 if it was set while no teardown is in progress (gSceneActive == 0), then clear it so the caller runs the scene loop once more. */ s32 consumeRestartRequest(void) {
    s32 sceneRestartRequested = 0;

    if ((u8)gSceneActive == 0 && ((u8 *)&gRestartRequestFlags)[1] != 0)
        sceneRestartRequested = 1;
    ((u8 *)&gRestartRequestFlags)[1] = 0;
    return sceneRestartRequested;
}
#pragma optimization_level reset
