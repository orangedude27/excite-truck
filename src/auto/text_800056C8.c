#include <types.h>
extern void drawScaledText(s32, s32, void *, f32, f32, f32, ...);
extern void *getSceneState(void);
extern s32 sendUiEventToArenaMaster(s32, s32);
extern s32 getActivePhysicsCommandFlags(void);
extern s32 isPlayerOutOfRace(s32);
extern s32 isClosureOverlayDone(void);
extern s32 isRaceNotGreen(void);

extern u8 gArenaPreRaceOverlayName[];
extern u8 sArenaPostRaceOverlayName[];
extern s32 queryArenaMasterVirtual84(void);
extern s32 handleAwardsScreenMessage();
extern s32 areAwardStatsReady(void);
extern void playNextDashSound(void);
extern void activateDashSoundSlot(void);
extern void isAlternateModeEnabled(void);
extern void updateUiAnimationClock(s32);
extern void sendPlayerToArenaMaster(void *);
extern s32 getActivePhysicsMode(void);
extern s32 queuePlayerGameOverride(s32, s32);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern s32 fn_80128668(void);
extern s32 hasArenaOverlay(void); /* nonzero while the arena overlay is active */
extern void *getArenaMaster(void); /* the global arena-event master object */
extern void *sRaceState; /* session state: [7] player index, +0x10 time window, +0x30 HUD object */
extern f32 constFloatZero; /* zero, pooled as a read-only float constant */
extern s32 GetPlayerCarIndex(void);
extern void *getCarRecord(void);
extern s32 queryArenaPlayerFlags(s32, s32);
extern s32 isArenaSlotAvailable(s32);
extern u8 lbl_8034EEB8_arr[]; /* arena overlay object table, indexed by player */
extern u8 carImpairedMessage[]; /* "Your car is impaired." */
extern s32 setupSplitScreenLayouts(s32);
extern s32 notifyArenaMasterOfPlayer(s32);
extern s32 uiFrameNoopHook(void);
extern void releaseArtSet(s32);
extern u8 resultsOverlayVTable[];
extern u8 sSessionModeBlock[0x100];
extern u8 sUiFrameHookFlag;

extern s32 gOverlayManager[0x100];
extern void resetHudOverlays(void);
extern s32 KERNEL_GetTimeMs(void);
extern s32 hudFrameTickMs;
extern f32 hudFrameDeltaSeconds;
extern void updateHudFrameDelta(void);
extern void initDefaultViewMatrix(void *);
extern void DrawList_loadMatrix(void *);
extern void setCameraProjection(f32, f32, f32);
extern f32 constFloatOne;
extern f32 constFloat1000;
extern f32 sessionUiFov;
extern void getGameTimeSeconds(void *, void *);
extern void flushQueuedDrawing(void);
extern void DrawList_resetAlpha(void);
extern void drawSelectionMenu(void *);
extern s32 isSceneActive(void);
extern u8 gDspModeConfig[4];
extern s32 tickAwardsScreenWaiting(void);
extern s32 drawAwardsStep(void);
extern void drawAwardsList(void *);
extern s32 drawShadowedText(s32, s32, void *, void *, f32, f32, f32);
extern int sprintf(char *, const char *, ...);
extern u8 pressToResetText[];
extern s32 resetButtonName;
extern s32 percentSStr;
extern f32 resetTextSize;
extern f32 resetTextY;
extern u8 overlayNameTable[];
extern s32 dashboardVolumeHandle;
extern s32 dispatchPlayerOverlayHandler(s32, s32, s32);

/* --- HUD overlay manager -------------------------------------------------
 * gOverlayManager is the game's one static HUD overlay manager.  buildHudOverlays
 * fills it with the overlay objects it builds by name (the names are the
 * strings in the table at overlayNameTable: "IntroOverlay", "RacingOverlay",
 * ...), selectPlayerHudOverlays picks each frame which overlay every player's HUD shows
 * and drawAllPlayerHuds updates the ones it picked.  Every overlay answers slot
 * 0x38 of its vtable with a "this overlay is finished" byte, which is what
 * selectPlayerHudOverlays asks the scene overlays before letting go of them.
 * sRaceState points at the per-session state block at sSessionModeBlock.
 * The overlays' own vtables (postRaceOverlayVtable .. closureOverlayVtable, one per class) answer
 * slot 0x14 with "take the screen", 0x18 with "give it back", 0x1C with the init
 * buildHudOverlays runs right after storing the vtable (and resetHudOverlays runs again to
 * reset them), 0x20/0x24/0x2C with their per-frame update calls (0x2C also gets
 * the player index), 0x28 with a state byte and 0x38 with a "finished" byte. */
typedef struct OverlayEntry { /* manager + 0x10, one per player */
    void *active;     /* 0x00: the overlay this player's HUD shows now */
    void *lastActive; /* 0x04: the overlay it showed last frame */
    void *racing;     /* 0x08: this player's own "RacingOverlay" */
    void *fallback;   /* 0x0C: "ArenaOverlay" in arena mode, else racing */
} OverlayEntry;

/* selectPlayerHudOverlays walks the players by advancing the manager's own address 0x10
 * bytes at a time, so the player it is looking at has its entry at +0x1C. */
typedef struct OverlayCursor {
    u8 pad[0x1C];
    void *fallback; /* 0x1C: the player being looked at's own overlay */
} OverlayCursor;

typedef struct OverlayManager {
    void *interlude; /* 0x00: "InterludeOverlay" */
    void *preRace;   /* 0x04: "PreRaceOverlay", only while the race is ahead */
    void *postRace;  /* 0x08: "PostRaceOverlay" */
    void *intro;     /* 0x0C: "IntroOverlay", "ArenaIntroOverlay" in arenas */
    OverlayEntry entries[4]; /* 0x10: one slot per player */
    void *arena;     /* 0x50: "ArenaOverlay", shared by all players */
    void *replay;    /* 0x54: "ReplayOverlay" */
    void *closure;   /* 0x58: "ClosureOverlay", the race's end sequence */
    void *results;   /* 0x5C: existingResultsOverlay, else a "ResultsOverlay" */
    s32 field60;     /* 0x60 */
} OverlayManager;

typedef struct SessionState { /* sSessionModeBlock, what sRaceState points at */
    u8 pad0[0x08];
    void *field08;   /* 0x08: the object getSceneState hands out at startup; the
                      * word at its +4 holds flags the HUD code tests (0x80000) */
    u8 pad0C[0x08];
    s32 playerCount; /* 0x14: how many of the four slots are in use */
    u8 pad18[0x04];
    s32 currentPlayer; /* 0x1C: the player selectPlayerSession bound the session to; the HUD
                        * display lists are drawn for this one */
} SessionState;

#define OVERLAY_MGR ((OverlayManager *)gOverlayManager)
#define SESSION     ((SessionState *)sRaceState)
#define gSessionState sSessionModeBlock
#define Player_getCarSlot GetPlayerCarIndex
#define Car_getEntry getCarRecord
#define Hud_queryPlayerFlags queryArenaPlayerFlags
#define OverlayMgr_hasArenaOverlay hasArenaOverlay
#define Hud_checkArenaCar isArenaSlotAvailable

enum {
    SESSION_GAME_STATE_WORD   = 0x0C / 4,  /* getGameStateSub() result, updated each frame */
    SESSION_GAME_TIME_WORD    = 0x10 / 4,  /* getGameTimeSeconds() result (f32), updated each frame */
    SESSION_RACER_COUNT_WORD  = 0x18 / 4,  /* GetRacerCount() result, updated each frame */
    SESSION_CUR_PLAYER_WORD   = 0x1C / 4,
    SESSION_PLAYER_FLAGS_WORD = 0x20 / 4,
    SESSION_CAR_SLOT_WORD     = 0x24 / 4,
    SESSION_CAR_ENTRY_WORD    = 0x28 / 4,
    SESSION_CAR_ID_WORD       = 0x2C / 4,
    SESSION_CAR_DATA_WORD     = 0x30 / 4,
    CAR_ENTRY_DATA_OFFSET     = 0x0C
};

#pragma scheduling invalid_target
#pragma push
#pragma dont_inline on
/* Set the active HUD overlay pointer for one player slot in the session table. */
/* Set the active HUD overlay pointer for one player slot in the per-player HUD table. */ void setPlayerHudOverlay(s32 playerIndex, s32 overlay) {
    gOverlayManager[playerIndex * 4 + 4] = overlay;
}
#pragma pop
#pragma scheduling on

#pragma push
#pragma dont_inline on
/* Set the active HUD overlay to `overlay` for every player slot in use. */
/* Set the active HUD overlay for every in-use player slot via setPlayerHudOverlay. */ void setAllPlayerHudOverlays(s32 overlay) {
    s32 playerCount = SESSION->playerCount;
    s32 playerIndex = 0;
    for (; playerIndex < playerCount; playerIndex++) {
        setPlayerHudOverlay(playerIndex, overlay);
    }
}
#pragma pop
/* Session_selectPlayer: bind the active player index, car slot, car entry pointers, and HUD flags in gSessionState, and update the arena car state when the arena overlay is active. */
/* Bind the active player index, car slot/entry/id pointers and HUD flags in gSessionState; update arena car state when the arena overlay is active. */ void selectPlayerSession(s32 playerIdx) {
    u32 *sessionWords;
    void *carEntry;
    s32 carId;

    sessionWords = (u32 *)gSessionState;
    sessionWords[SESSION_CUR_PLAYER_WORD] = playerIdx;
    sessionWords[SESSION_CAR_SLOT_WORD] = (u32)Player_getCarSlot();
    carEntry = Car_getEntry();
    sessionWords[SESSION_CAR_ENTRY_WORD] = (u32)carEntry;
    carId = ((s32 *)carEntry)[2];
    sessionWords[SESSION_CAR_ID_WORD] = carId;
    sessionWords[SESSION_CAR_DATA_WORD] = (u32)((u8 *)carEntry + CAR_ENTRY_DATA_OFFSET);
    sessionWords[SESSION_PLAYER_FLAGS_WORD] = (u32)Hud_queryPlayerFlags(playerIdx, carId);
    if (OverlayMgr_hasArenaOverlay() != 0) {
        Hud_checkArenaCar((s32)sessionWords[SESSION_CAR_SLOT_WORD]);
    }
}
#pragma push
#pragma dont_inline on
/* Calls uiFrameNoopHook() only while the flag byte sUiFrameHookFlag is nonzero. */
/* Call uiFrameNoopHook() only while the per-frame UI hook gate flag sUiFrameHookFlag is set. */ void callUiFrameHookIfEnabled(void) {
    if (sUiFrameHookFlag == 0) {
        return;
    }
    uiFrameNoopHook();
}
#pragma pop

#pragma cplusplus on
#pragma push
#pragma scheduling invalid_target
/* Chooses the HUD overlay every player sees this frame: one of the scene's own
 * overlays for all of them while that overlay is not finished yet (vtable slot
 * 0x38 answers its "I'm done" byte), otherwise each player's own overlay -
 * or the race's ClosureOverlay for the players already out of it.  drawAllPlayerHuds
 * then updates the overlays picked here. */
extern "C" void selectPlayerHudOverlays(void) {
    struct Overlay {
        virtual s32 v0() = 0;
        virtual s32 v1() = 0;
        virtual s32 v2() = 0;
        virtual s32 v3() = 0;
        virtual s32 v4() = 0;
        virtual s32 v5() = 0;
        virtual s32 v6() = 0;
        virtual s32 v7() = 0;
        virtual s32 v8() = 0;
        virtual s32 v9() = 0;
        virtual s32 v10() = 0;
        virtual s32 v11() = 0;
        virtual s32 isDone() = 0; /* the overlays' finished byte */
    };
    OverlayManager *overlayManager;
    OverlayCursor *entryCursor;
    s32 playerCount, player;
    if (getActivePhysicsCommandFlags() & 0x4000) { /* physics asks for an interlude */
        setAllPlayerHudOverlays((s32)OVERLAY_MGR->interlude);
        return;
    }
    if (OVERLAY_MGR->preRace != 0 &&
        ((Overlay *)OVERLAY_MGR->preRace)->isDone() == 0) {
        setAllPlayerHudOverlays((s32)OVERLAY_MGR->preRace);
        return;
    }
    if (isRaceNotGreen() != 0) { /* the race has not gone green yet */
        setAllPlayerHudOverlays((s32)OVERLAY_MGR->intro);
        return;
    }
    if (isClosureOverlayDone() != 0) { /* ClosureOverlay->isDone() */
        if (OVERLAY_MGR->postRace != 0 &&
            ((Overlay *)OVERLAY_MGR->postRace)->isDone() == 0) {
            setAllPlayerHudOverlays((s32)OVERLAY_MGR->postRace);
            return;
        }
        setAllPlayerHudOverlays((s32)OVERLAY_MGR->results);
        return;
    }
    playerCount = SESSION->playerCount;
    entryCursor = (OverlayCursor *)OVERLAY_MGR;
    overlayManager = (OverlayManager *)entryCursor;
    for (player = 0; player < playerCount;
         entryCursor = (OverlayCursor *)((u8 *)entryCursor + sizeof(OverlayEntry)), player++) {
        if (isPlayerOutOfRace(player) != 0) { /* this player is out of the race */
            setPlayerHudOverlay(player, (s32)overlayManager->closure);
        } else {
            setPlayerHudOverlay(player, (s32)entryCursor->fallback);
        }
    }
}
#pragma cplusplus off

#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Draws one frame of every player's HUD.
 *
 * First pass, per player: bind the session to that player (selectPlayerSession), and if the
 * overlay selectPlayerHudOverlays picked for it this frame is not the one its HUD showed last frame,
 * have the old one give the screen back (slot 0x18) and the new one take it (slot 0x14).
 * The overlay is then run inside its own rectangle -- the whole screen while it owns the
 * screen (its state byte, slot 0x28), the player's own split-screen viewport otherwise --
 * clearing the three HUD display lists, running the overlay's update (slot 0x20, plus
 * slot 0x24 unless the race is finishing, and for a full-screen overlay only for the
 * first player), drawing the lists and putting the viewport back.
 *
 * Second pass, per player: the same on the full screen, but with the update that is
 * given the player index (slot 0x2C). */
extern "C" s32 drawAllPlayerHuds(void) {
    extern s32 GetRacerCount(void);                            /* viewports on screen */
    extern void getPlayerViewportRect(s32 *, s32 *, s32 *, s32 *, s32); /* one player's viewport rect */
    extern s32 getRacePhase(void);          /* race phase: 0 before start, 1 racing, 3 finishing */
    extern s32 DrawList_saveViewport(void *, s32, s32, s32, s32);  /* save the viewport, set a new one */
    extern s32 DrawList_restoreViewport(void *, s32);                 /* put a saved viewport back */
    extern s32 Sound_isActive(void);          /* audio-active flag; result unused here */
    extern s32 clearAllHudLists(void);          /* clear the three HUD display lists */
    extern s32 drawAllHudLists(s32);           /* draw them for one player */
    extern s32 sScreenWidth, sScreenHeight; /* screen width (640) and height (480) */
    struct Overlay {
        virtual void v0() = 0;                 /* 0x08 */
        virtual void v1() = 0;                 /* 0x0C */
        virtual void v2() = 0;                 /* 0x10 */
        virtual void takeScreen() = 0;         /* 0x14: this overlay now owns the screen */
        virtual void releaseScreen() = 0;      /* 0x18: give the screen back again */
        virtual void v5() = 0;                 /* 0x1C: init */
        virtual void update() = 0;             /* 0x20: per-frame update */
        virtual void updateOnce() = 0;         /* 0x24: per-frame update, once per screen */
        virtual s32 ownsScreen() = 0;          /* 0x28: state byte, set while it is full-screen */
        virtual void updateForPlayer(s32) = 0; /* 0x2C: per-frame update of one player */
    };
    s32 savedViewportRect[4], savedFullScreenRect[4], viewportRect[4], playerCount = GetRacerCount();
    /* The overlay manager; its per-player entry starts at overlayEntry[4], so overlayEntry[4]
       is the overlay that player's HUD shows and overlayEntry[5] the one it showed last frame. */
    s32 *overlayEntry = gOverlayManager;
    for (s32 playerIndex = 0; playerIndex < playerCount; overlayEntry += 4, playerIndex++) {
        Overlay *overlay, *lastOverlay;

        selectPlayerSession(playerIndex);
        overlay = *(Overlay **)(overlayEntry + 4);
        lastOverlay = *(Overlay **)(overlayEntry + 5);
        if (lastOverlay != overlay) {
            if (lastOverlay) lastOverlay->releaseScreen();
            overlay->takeScreen();
            *(Overlay **)(overlayEntry + 5) = overlay;
        }
        clearAllHudLists();
        if (overlay->ownsScreen()) {
            viewportRect[3] = 0; viewportRect[2] = 0; viewportRect[1] = sScreenWidth; viewportRect[0] = sScreenHeight;
        } else {
            getPlayerViewportRect(&viewportRect[3], &viewportRect[2], &viewportRect[1], &viewportRect[0], playerIndex);
        }
        DrawList_saveViewport(savedViewportRect, viewportRect[3], viewportRect[2], viewportRect[1], viewportRect[0]);
        overlay->update();
        if (getRacePhase() != 3) {
            Sound_isActive();
            if (overlay->ownsScreen() == 0 || playerIndex == 0)
                overlay->updateOnce();
        }
        drawAllHudLists(SESSION->currentPlayer);
        flushQueuedDrawing();
        DrawList_restoreViewport(savedViewportRect, -1);
    }
    overlayEntry = gOverlayManager;
    for (s32 playerIndex = 0; playerIndex < playerCount; overlayEntry += 4, playerIndex++) {
        Overlay *overlay;

        selectPlayerSession(playerIndex);
        overlay = *(Overlay **)(overlayEntry + 4);
        clearAllHudLists();
        DrawList_saveViewport(savedFullScreenRect, 0, 0, sScreenWidth, sScreenHeight);
        overlay->update();
        if (getRacePhase() != 3) {
            Sound_isActive();
            overlay->updateForPlayer(playerIndex);
        }
        drawAllHudLists(SESSION->currentPlayer);
        flushQueuedDrawing();
        DrawList_restoreViewport(savedFullScreenRect, -1);
    }
}
#pragma cplusplus off
#pragma dont_inline reset
#pragma pop
// Empty no-op stub: one of a run of default callback slots that do nothing in this build.
void noopDefaultCallback(void) { return; }

/* Empty no-op stub: one of a run of default callback slots that do nothing in this build. */ void noopDefaultCallback3(void) {
    /* Empty no-op stub: one of a run of default callback slots that do nothing. */
    return;
}

// Empty no-op stub: one of a run of default callback slots that do nothing in this build.
void noopDefaultCallback2(void) { return; }

// Empty no-op stub: one of a run of default callback slots that do nothing in this build.
void noopDefaultCallback4(void) { return; }

#pragma push
#pragma dont_inline on
// Empty no-op hook run near the end of the frame update dispatch (runSceneUpdate).
void noopFrameEndHook(void) { return; }
#pragma pop

// Empty no-op stub called from runSceneUpdate; one of a run of default callback slots.
void noopSceneHook(void) { return; }

#pragma cplusplus on
#pragma push
#pragma dont_inline on
/* Draw the PA-timing hint when the option bit is set: read the 'pa_sample_request_t' deadline from the contest sample object and show 'Please trigger PA' or '%.1f seconds til grab' against the session clock. */
extern "C" void drawPaTimingHint(void) {
    class PaSampleValue {
    public:
        virtual void method0() = 0;
        virtual void method1() = 0;
        virtual void method2() = 0;
        virtual void method3() = 0;
        virtual void method4() = 0;
        virtual void method5() = 0;
        virtual void method6() = 0;
        virtual f32 getValue(const char *) = 0;
    };
    extern s32 isPaHintOptionSet(void);
    extern s32 *getRaceStateBlock(void);
    extern void *getContestSlotEntry(s32);
    extern void drawUiLabel(const char *, s32);
    extern f32 kPaHintWindowSeconds;
    char message[0x20];
    f32 deadlineTime, sessionTime;
    void *sampleObject;
    u8 *strings = overlayNameTable;
    if (isPaHintOptionSet() != 0) {
        sampleObject = *(void **)((u8 *)getContestSlotEntry(*getRaceStateBlock()) + 0x20);
        deadlineTime = ((PaSampleValue *)sampleObject)->getValue((char *)strings + 0x24);
        sessionTime = *(f32 *)((u8 *)sRaceState + 0x10);
        if (sessionTime > deadlineTime) {
            if (sessionTime - deadlineTime < kPaHintWindowSeconds)
                drawUiLabel((char *)strings + 0x38, 0);
        } else {
            sprintf(message, (char *)strings + 0x4C, deadlineTime - sessionTime);
            drawUiLabel(message, 0);
        }
    }
}
/* Hud_UpdateFrameDelta: sample the frame timer, compute delta seconds since the
 * last HUD tick (clamped to >= 0), store it in hudFrameDeltaSeconds, and save the
 * current tick in hudFrameTickMs. constFloat1000 is 1000.0f (ticks-per-second). */
/* Sample the frame timer, store the clamped delta seconds since the last HUD tick, and save the current tick. */ void updateHudFrameDelta(void) {
    f32 deltaSeconds;
    f32 clampedDeltaSeconds;
    s32 currentTickMs;

    currentTickMs = KERNEL_GetTimeMs();
    clampedDeltaSeconds = constFloatZero;
    deltaSeconds = (f32)(currentTickMs - hudFrameTickMs) / constFloat1000;
    clampedDeltaSeconds = (clampedDeltaSeconds > deltaSeconds) ? clampedDeltaSeconds : deltaSeconds;
    hudFrameDeltaSeconds = clampedDeltaSeconds;
    hudFrameTickMs = currentTickMs;
}

#pragma pop
#pragma cplusplus off
extern void *operatorNew(s32, const char *);
extern void *initLapInfoHud(void *, s32);
extern void requestPhysicsMode(s32, s32);
extern s32 shouldShowPreRaceOverlay(void);
extern s32 queryArenaMasterPostRaceOverlay(void);
extern void *createSaveObject(void *);
extern void *ArtSetGet(void *);
extern void *existingResultsOverlay;
extern void *arenaIntroOverlayVtable[];
extern void *introOverlayVtable[];
extern void *interludeOverlayVtable[];
extern void *preRaceOverlayVtable[];
extern void *arenaOverlayVtable[];
extern void *replayOverlayVtable[];
extern void *closureOverlayVtable[];
extern void *postRaceOverlayVtable[];
extern u8 lbl_802FB640[], lbl_802FB650[], lbl_802FB65C[];
#pragma cplusplus on
#pragma push
#pragma optimize_for_size on
#pragma use_lmw_stmw off
#pragma scheduling 603
extern "C" void buildHudOverlays(void) {
    struct Dummy {
        virtual void v0() = 0; virtual void v1() = 0;
        virtual void v2() = 0; virtual void v3() = 0;
        virtual void v4() = 0; virtual void v5() = 0;
        virtual void v6() = 0; virtual void v7() = 0;
    };
    u32 *manager = (u32 *)sRaceState;
    u8 *strings = overlayNameTable;
    u32 *config = (u32 *)manager[2];
    s32 flag = (config[1] >> 9) & 1;
    u8 *state;
    s32 zero = 0;
    void *object_1;
    void *object_2;
    void *object_3;
    void *object_4;
    void *object_5;
    void *object_6;
    void *object_7;
    void *object_8;
    u8 *entry;
    s32 count;
    s32 i;
    if (flag != 0) {
        object_1 = operatorNew(4, (const char *)(strings + 0xB0));
        if (object_1 != 0) {
            *(void **)object_1 = arenaIntroOverlayVtable;
            ((Dummy *)object_1)->v5();
        }
        *(void **)((u8 *)gOverlayManager + 0xC) = object_1;
    } else {
        object_2 = operatorNew(4, (const char *)(strings + 0xC4));
        if (object_2 != 0) *(void **)object_2 = introOverlayVtable;
        *(void **)((u8 *)gOverlayManager + 0xC) = object_2;
    }
    object_3 = operatorNew(4, (const char *)(strings + 0xD4));
    if (object_3 != 0) *(void **)object_3 = interludeOverlayVtable;
    *(void **)gOverlayManager = object_3;
    if (shouldShowPreRaceOverlay() != 0) {
        object_3 = operatorNew(8, (const char *)(strings + 0xE8));
        if (object_3 != 0) {
            *(void **)object_3 = preRaceOverlayVtable;
            ((u8 *)object_3)[4] = 0;
            ((u8 *)object_3)[5] = 0;
            requestPhysicsMode(0x1000, 0);
        }
        *(void **)((u8 *)gOverlayManager + 4) = object_3;
    } else {
        *(void **)((u8 *)gOverlayManager + 4) = (void *)0;
    }
    if (flag != 0) {
        object_3 = operatorNew(4, (const char *)(strings + 0xF8));
        if (object_3 != 0) *(void **)object_3 = arenaOverlayVtable;
    } else {
        object_3 = 0;
    }
    *(void **)((u8 *)gOverlayManager + 0x50) = object_3;
    object_4 = operatorNew(4, (const char *)(strings + 0x108));
    if (object_4 != 0) *(void **)object_4 = replayOverlayVtable;
    state = (u8 *)gOverlayManager;
    *(void **)(state + 0x54) = object_4;
    manager = (u32 *)sRaceState;
    count = manager[5];
    entry = state;
    for (i = zero; (u32)i < 4U; i++, entry += 0x10) {
        *(s32 *)(entry + 0x10) = zero;
        *(s32 *)(entry + 0x14) = zero;
        if (i < count) {
            object_4 = operatorNew(0x54, (const char *)(strings + 0x118));
            if (object_4 != 0) object_4 = initLapInfoHud(object_4, i);
            *(void **)(entry + 0x18) = object_4;
        } else {
            *(void **)(entry + 0x18) = (void *)zero;
        }
        if (flag != 0) object_4 = *(void **)(state + 0x50);
        else object_4 = *(void **)(entry + 0x18);
        *(void **)(entry + 0x1C) = object_4;
    }
    object_5 = operatorNew(0x1C, (const char *)(strings + 0x128));
    if (object_5 != 0) {
        *(void **)object_5 = closureOverlayVtable;
        ((Dummy *)object_5)->v5();
    }
    *(void **)((u8 *)gOverlayManager + 0x58) = object_5;
    if (queryArenaMasterPostRaceOverlay() != 0) {
        object_6 = operatorNew(8, (const char *)(strings + 0x138));
        if (object_6 != 0) {
            *(void **)object_6 = postRaceOverlayVtable;
            ((u8 *)object_6)[4] = 0;
        }
        *(void **)((u8 *)gOverlayManager + 8) = object_6;
    } else {
        *(void **)((u8 *)gOverlayManager + 8) = 0;
    }
    object_7 = existingResultsOverlay;
    if (object_7 != 0) {
        ((Dummy *)object_7)->v1();
        *(void **)((u8 *)gOverlayManager + 0x5C) = existingResultsOverlay;
    } else {
        object_8 = operatorNew(0x20, (const char *)(strings + 0x148));
        if (object_8 != 0) {
            *(void **)object_8 = resultsOverlayVTable;
            *(void **)((u8 *)object_8 + 0x14) = ArtSetGet(lbl_802FB65C);
            *(void **)((u8 *)object_8 + 0x18) = ArtSetGet(lbl_802FB650);
            *(void **)((u8 *)object_8 + 0x1C) = createSaveObject(lbl_802FB640);
            ((Dummy *)object_8)->v5();
        }
        *(void **)((u8 *)gOverlayManager + 0x5C) = object_8;
    }
    *(s32 *)((u8 *)gOverlayManager + 0x60) = zero;
}
#pragma pop
#pragma scheduling on
#pragma cplusplus reset
/* Returns the object untouched; when it is non-null and shouldDestroy is positive it releases it through MemFreeRing(object, 3) (the free call takes the object implicitly in r3). */ s32 freeObjectWhenFlagged(s32 object, s32 shouldDestroy) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && shouldDestroy > 0) {
        fn_80128668();
    }
    return object;
}

/* CodeWarrior delete-destructor helper: when the object is non-null and deleteFlag is positive, free it via fn_80128668 (operator delete, MemFreeRing mode 3), then return it. */ s32 deleteObjectWhenFlagged(s32 object, s32 deleteFlag) {
    /* If object is non-null and shouldDestroy > 0, signal it for destruction
     * via fn_80128668 (calls MemFreeRing with mode 3). Returns the object. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Returns the object untouched; when it is non-null and shouldDestroy is positive it releases it through MemFreeRing(object, 3) (the free call takes the object implicitly in r3). */ s32 destroyObjectIfFlagged(s32 object, s32 shouldDestroy) {
    /* If object is non-null and shouldDestroy > 0, signal it for destruction
     * via fn_80128668 (calls MemFreeRing with mode 3). Returns the object. */
    if (object != 0 && shouldDestroy > 0) {
        fn_80128668();
    }
    return object;
}

/* ResultsOverlay reset callback (vtable slot 0x1C): clear the init flag and the overlay's state word at +0x8. */ void resetResultsOverlayState(void *overlay) {
    /* Clear the DSP-initialized flag (gDspModeConfig[1]) and reset the object's field at +0x8. */
    gDspModeConfig[1] = 0;
    ((s32 *)overlay)[2] = 0;
}

// Empty no-op default callback in the audio/HUD dispatch-table run (called from initResultsOverlay).
void noopAudioHudCallback(void) { return; }

extern f32 constFloatMinusOne;
/* Reset a sound parameter block: clear the byte flag at +0x14 and default the five float fields at +4..+0x18 to -1.0. */ void resetSoundParams(void *params) {
    // Reset a parameter block: clear the byte flag at +0x14 and default the five float fields at +4..+0x18 to -1.0 (constFloatMinusOne).
    float defaultValue = constFloatMinusOne;
    *(u8 *)((u8 *)params + 0x14) = 0;
    *(float *)((u8 *)params + 4) = defaultValue;
    *(float *)((u8 *)params + 8) = defaultValue;
    *(float *)((u8 *)params + 0xC) = defaultValue;
    *(float *)((u8 *)params + 0x10) = defaultValue;
    *(float *)((u8 *)params + 0x18) = defaultValue;
}

/* No-op companion hook to setDspSoundMode (sound-mode DSP init); reserved callback
 * slot kept for ABI compatibility, with no work to do in this build. */
/* No-op companion hook to setDspSoundMode: reserved callback slot with no work in this build. */ void noopDspSoundModeHook(void) {
}

/* Set the sound-mode flags in the DSP init config, then signal DSP init and start the DSP. */ void setDspSoundMode(u8 mode2, u8 mode1) {
#define gDspInitConfig gDspModeConfig
#define SignalDspInit __AXDSPInitCallback_801769E0
#define StartDsp startDspIfIdle
    /* Store the chosen sound-mode flags into the DSP init config bytes, then
     * signal DSP init and start the DSP. */
    register u8 *dspConfig = gDspInitConfig;
    dspConfig[0] = mode2;
    dspConfig[2] = mode1;
    SignalDspInit();
    StartDsp();
#undef StartDsp
#undef SignalDspInit
#undef gDspInitConfig
}

#pragma push
#pragma processor 750
#pragma cplusplus on
/* Car-impaired status of the current player: while the player's per-player
 * value sits inside the session's [0, time window) range the game master
 * decides the impaired flag (arena/crush rules) and, when the player's car data
 * allows it, the "Your car is impaired." text is queued; outside that range the
 * player's own overlay simply gets its per-frame update (v7). */
extern "C" void updateCarImpairedStatus(void *playerState) {
    class VTable {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20();
        virtual s32 v21(s32);
        virtual void v22();
        virtual s32 v23();
    };
    extern void registerImpairedText(void *, s32);
    extern u8 carImpairedMessage[];
    f32 zero;
    bool inWindow;
    s32 *session;
    s32 playerIndex;
    f32 playerValue;
    zero = 0.0f;
    session = (s32 *)sRaceState;
    playerIndex = session[7];
    playerValue = *(f32 *)((s8 *)playerState + playerIndex * 4 + 4);
    inWindow = playerValue >= zero && (*(f32 *)(session + 4) - playerValue) > zero;
    if (!inWindow) {
        if (hasArenaOverlay() == 0) {
            void **overlayManager = (void **)gOverlayManager;
            s32 index = ((s32 *)sRaceState)[7];
            void *overlay = overlayManager[index * 4 + 7];
            ((VTable *)overlay)->v7();
        }
    } else {
        if (hasArenaOverlay() != 0) {
            VTable *master = (VTable *)getArenaMaster();
            s32 answer = master->v23();
            if (answer != 0) {
                VTable *master2 = (VTable *)getArenaMaster();
                answer = master2->v21(((s32 *)sRaceState)[7]);
                s32 impaired = (answer == 0);
                *(s8 *)((s8 *)playerState + 0x14) = impaired;
                return;
            }
        }
        *(u8 *)((u8 *)playerState + 0x14) = 1;
        s32 *session2 = (s32 *)sRaceState;
        void *carData = *(void **)((u8 *)session2 + 0x30);
        s32 index2 = session2[7];
        u8 *message = 0;
        if (*(u8 *)((u8 *)carData + 0x28) != 0)
            message = carImpairedMessage;
        if (message != 0)
            registerImpairedText(message, index2);
    }
}
#pragma cplusplus reset
#pragma pop
/* No-op stub that always reports success (zero). */
s32 ARCClose(void) {
    return 0;
}

/* "null_amaster" vtable slot +0x5C (virtual v23): status query for events without a
 * real master; the null master has no event data, so it reports false (zero). */
/* No-op handler stub: always reports success (zero), like the adjacent ARCClose stub. */ s32 nullMasterReportsFalse(void) {
    return 0;
}

/* No-op handler stub: always reports success (zero), like the adjacent ARCClose stub. */
s32 noopSuccessStub(void) {
    return 0;
}

#pragma cplusplus on
/* When the current player's value is within the session time window and the arena overlay is active, notify the global master (v22). */
/* If the current player's value is inside the session time window and the arena overlay is active, forwards the event id to the arena master. */ extern "C" void notifyArenaMasterOfEvent(s32 playerValues, s32 eventId) {
    bool inWindow;
    f32 zero = 0.0f;
    f32 playerValue = *(f32 *)((s8 *)playerValues + ((s32 *)sRaceState)[7] * 4 + 4);
    inWindow = playerValue >= zero && ((f32 *)sRaceState)[4] - playerValue > zero;
    if (inWindow && hasArenaOverlay()) {
        struct MasterVTable {
            virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
            virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
            virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
            virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
            virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
            virtual void f20(); virtual void f21(); virtual void f22(s32);
        };
        void *arenaMaster = getArenaMaster();
        ((MasterVTable *)arenaMaster)->f22(eventId);
    }
}
#pragma cplusplus reset
// No-op stub in the HUD/race-timer callback cluster (beside checkCountdownTimerTrigger).
void noopHudTimerCallback(void) { return; }

/* checkCountdownTimerTrigger: when the current track/timer state is idle (forwardTimerStateToArenaMaster returns 0
 * for state[+0x1C]) and the counters at +0x18 and +0x14 are equal, trigger the
 * transition handled by drawCountdownTimer. */
/* If the arena master's timer state is idle (forwardTimerStateToArenaMaster returns 0 for state[7]) and the counters at state[6]/state[5] match, invoke the countdown-timer renderer (drawCountdownTimer). */ void checkCountdownTimerTrigger(void) {
#define s_gameState sRaceState
    if (forwardTimerStateToArenaMaster(((s32 *)s_gameState)[7]) == 0 &&
        ((s32 *)s_gameState)[6] == ((s32 *)s_gameState)[5]) {
        drawCountdownTimer();
    }
#undef s_gameState
}

#pragma cplusplus on
/* Clear HUD session flag bits 0x80|0x07 and 0x600 in the flag word at sSessionModeBlock+0x20, then invoke vfunc 7 on the current player's HUD overlay (entry in gOverlayManager, indexed by sessionState[7]). */ extern "C" void clearHudFlagsAndRefreshOverlay(void) {
    /* Clear session flag bits 0x80|0x07 and 0x600, then dispatch vfunc 7 on the current player's overlay. */
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
    };
    u32 *sessionState = (u32 *)sSessionModeBlock;
    s32 *session;
    sessionState[8] &= 0xFFFFFF78;
    sessionState[8] &= 0xFFFFF9FF;
    session = (s32 *)sRaceState;
    ((Dummy *)((gOverlayManager + (session[7] << 2))[7]))->v7();
}
#pragma cplusplus off
extern s32 setupSplitScreenLayouts(s32);
extern s32 notifyArenaMasterOfPlayer(s32);
#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void dispatchPlayerHudOverlay(s32 unused, s32 playerIndex) {
    struct Dummy {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void dispatch(); virtual void v11(); virtual void v12();
    };
    /* Call the slot-0x30 hook on this player's HUD overlay: the fallback pointer
     * at +0x1C of its entry in the overlay manager's per-player table. */
    s32 *entry = (s32 *)&gOverlayManager;
    entry += playerIndex * 4;
    ((Dummy *)entry[7])->dispatch();
}
#pragma scheduling on
#pragma cplusplus off
/* No-op handler stub: always reports success (zero), like the adjacent ARCClose stub. */ s32 isInterludeOverlayMessageConsumer(void) {
    /* InterludeOverlay's message-consumer hook (vtable slot 0x30): it never consumes a HUD message. */
    return 0;
}

/* Dispatch hook: runs pending timer-name actions queued in sPendingBannerState via runPendingBannerMessages. */ void dispatchPendingBannerMessages(void) {
    /* Dispatch hook: run any pending timer-name actions queued in sPendingBannerState,
     * via runPendingBannerMessages (reset the timer or invoke its two stored name callbacks). */
    runPendingBannerMessages();
}

#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void updateHudForCurrentPlayer(void) {
    /* Per-frame HUD tick for the session's bound player: re-queue the player-count HUD
     * quad layout, run the per-frame update (vtable slot 0x24) of this player's racing
     * overlay from the overlay manager's per-player table, then tell the arena master
     * (its slot 0x4c) about the player. */
    struct HudOverlay {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void update(); /* vtable slot 0x24: this overlay's per-frame update */
    };
    s32 *session = (s32 *)sRaceState;
    s32 playerIndex = session[7]; /* SessionState.currentPlayer */
    s32 *overlayEntry;
    void *overlayObject;

    setupSplitScreenLayouts(session[5]); /* SessionState.playerCount: queue the HUD quads */
    overlayEntry = (s32 *)&gOverlayManager;
    overlayEntry += playerIndex * 4; /* this player's entry in the overlay manager */
    overlayObject = (void *)overlayEntry[6]; /* the entry's racing overlay */
    ((HudOverlay *)overlayObject)->update();
    notifyArenaMasterOfPlayer(playerIndex);
}

extern "C" s32 handlePlayerHudMessage(void *unusedSelf, s32 playerIndex, u32 message, u32 param) {
    /* HUD message callback: when the session's HUD flag is set, ask this player's overlay
     * whether it consumes the message (vtable slot 0x30); otherwise forward UI message
     * 0x3E8 to the arena master. */
    class PlayerHudOverlay {
    public:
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
        virtual s32 isMessageConsumer();
    };
    void *overlayObject;
    if ((((s32 *)sRaceState)[8] & 4) != 0) {
        u8 *overlayEntryBase = (u8 *)gOverlayManager;
        overlayEntryBase += (playerIndex << 4);
        overlayObject = *(void **)(overlayEntryBase + 0x18);
        if (((PlayerHudOverlay *)overlayObject)->isMessageConsumer() != 0) {
            return 1;
        }
    }
    if (message == 0x3E8) {
        return sendUiEventToArenaMaster(playerIndex, (s32)(u16)param);
    }
    return 0;
}

#pragma cplusplus reset
/* Awards-screen frame step: timestamp the screen when its step field (+4) changes, flush queued drawing, then run the step: 1 awards list (unless the arena manager consumes it), 2 stats refresh, 3 interactive menu. */ void drawAwardsScreen(void *screen) {
    s32 *state = (s32 *)screen;
    if (state[2] != state[1]) {
        *((s32 *)screen + 2) = *((s32 *)screen + 1);
        state[3] = isSceneActive() != 0 ? hudFrameTickMs : KERNEL_GetTimeMs();
    }
    flushQueuedDrawing();
    switch (state[1]) {
    case 3: drawSelectionMenu(screen); return;
    case 2: tickAwardsScreenWaiting(); return;
    case 1: if (drawAwardsStep() == 0) drawAwardsList(screen); return;
    }
}
/* Move a menu's selection index (at +0x10) by delta, clamped to the 0..2 range. */ void stepMenuSelection(void *menu, s32 delta) {
    /* Move the menu's selection index (+0x10) by delta, clamping it to [0, 2]. */
    s32 selection;
    selection = *(s32 *)((u8 *)menu + 0x10) + delta;
    *(s32 *)((u8 *)menu + 0x10) = selection;
    if (selection < 0) *(s32 *)((u8 *)menu + 0x10) = 0;
    if (*(s32 *)((u8 *)menu + 0x10) >= 3) *(s32 *)((u8 *)menu + 0x10) = 2;
}

#pragma push
#pragma dont_inline on
/* Awards/results screen message handler (message 0x3E8): the step at +4 goes 1 (drawing the awards list) -> 2 (waiting for the stat manager, gated by areAwardStatsReady) -> 3 (interactive), where the confirm key 0x58 applies the highlighted row (+0x10) and the dash keys 0x126/0x128 step it. */ s32 handleAwardsScreenMessage(void *screen, u32 unused, u32 message, u32 payload) {
    s32 step;
    s32 key;
    s32 handled = 0;
    s32 delta;
    s32 i;

    if (message == 0x3E8) {
        step = *(s32 *)((u8 *)screen + 4);
        key = (u32)payload & 0xFFFF;
        switch (step) {
        case 3:
            if (key == 0x58) {
                s32 selection = *(s32 *)((u8 *)screen + 0x10);
                ((void (*)(s32, s32))setDspSoundMode)((selection - 2) == 0, (selection - 1) == 0);
                playNextDashSound();
                handled = 1;
            } else if ((u32)key == 0x126 || (u32)key == 0x128) {
                delta = (u32)key == 0x126 ? -1 : 1;
                stepMenuSelection(screen, delta);
                for (i = 0; i < 3; i++) {
                    if (*(s32 *)((u8 *)screen + 0x10) == 2)
                        isAlternateModeEnabled();
                }
                updateUiAnimationClock(1);
                activateDashSoundSlot();
            }
            break;
        case 2:
            if (key == 0x58 && areAwardStatsReady() != 0) {
                *(s32 *)((u8 *)screen + 4) = 3;
                handled = 1;
            }
            break;
        case 1:
            if (key == 0x58) {
                *(s32 *)((u8 *)screen + 4) = 2;
                handled = 1;
            }
            break;
        }
    }
    return handled;
}
#pragma pop

extern void isAlternateModeEnabled(void);
extern void getHudScreenCenterX(void);
extern void getScreenLayoutVerticalCentre(void);
extern void drawSolidQuad(s32, f32, f32, f32, f32);
extern void hudDrawWidgetPair(void *, void *, s32);
extern f32 sin(f32);
extern f64 lbl_80560128;
extern f32 constFloatZero, constFloatOne, constFloatHalf;
extern f32 dimQuadLeft, dimQuadTop, dimQuadWidth, dimQuadHeight;
extern f32 pulseFrequency, msToSeconds, menuAnimFadeSeconds, menuAnimClockWindow;
extern f32 menuSlideStartY, menuSlideDeltaY, menuSlideDelay2, menuSlideDelay3;
extern u32 lbl_802ED6A8[];
extern void updateUiAnimationClock(s32);
extern void computeHighlightPulse(u8 *, f32 *, u32 *, s32);
extern void hudDrawWidgetArt(void *, void *, void *, s32, ...);
extern void drawEntryText(void *);
extern void showContinueMenu(void);
#pragma push
#pragma cplusplus on
#pragma processor 750
#pragma use_lmw_stmw off
/* Draw the selection-menu overlay: dim the screen with a quad, slide the three menu
   entries in with staggered fade/slide animation driven by the menu's start time
   (+0xC) and selection index (+0x10), pulse-highlight the selected entry, then
   show the continue prompt. menu is the overlay object (entries via its
   virtual get/get2). */
extern "C" void drawSelectionMenu(void *menu) {
    class Menu {
    public:
        virtual void d0();
        virtual void *get(int);
        virtual void d2();
        virtual void *get2(int);
    };
    struct Table { u32 words[12]; };
    struct Pos { u32 x, y; };
    struct Item { u32 a; struct Pos pos; u32 d; f32 e; u32 f, g, h; };
    struct Out { u32 a; struct Pos pos; u32 d; f32 e, f; u32 color; };
    u8 *base = overlayNameTable;
    void *obj;
    f32 f;
    u32 table[12];
    f32 t0, t1, t2;
    s32 now;
    u32 i;
    u8 alpha;
    f32 temp;
    f32 temp2;
    f32 temp3;
    s32 two;
    if (((s32 (*)(void))isAlternateModeEnabled)()) {
        two = 2;
    } else {
        two = 2;
    }
    getHudScreenCenterX();
    getScreenLayoutVerticalCentre();
    drawSolidQuad(0x7F000000, dimQuadLeft, dimQuadTop, dimQuadWidth, dimQuadHeight + (f32)(two - 2));
    obj = *(void **)((u8 *)menu + 0x1C);
    if (obj) ((void (*)(void *, void *, void *, s32))hudDrawWidgetPair)(obj, base + 0x1B4, base + 0x1C0, 0);
    f = (f32)KERNEL_GetTimeMs();
    sin(pulseFrequency * (msToSeconds * f));
    if (*(void **)((u8 *)menu + 0x1C) == 0) return;
    if (isSceneActive()) now = hudFrameTickMs;
    else now = KERNEL_GetTimeMs();
    temp = msToSeconds * (f32)(now - *(s32 *)((u8 *)menu + 0xC));
    f = temp;
    if (f < menuAnimClockWindow) updateUiAnimationClock(1);
    t0 = (f - constFloatZero) / menuAnimFadeSeconds;
    *(struct Table *)table = *(struct Table *)lbl_802ED6A8;
    t0 = constFloatOne < t0 ? constFloatOne : t0;
    t0 = t0 > constFloatZero ? t0 : constFloatZero;
    temp2 = menuSlideStartY + t0 * menuSlideDeltaY;
    *(f32 *)&table[1] = temp2;
    t1 = (f - menuSlideDelay2) / menuAnimFadeSeconds;
    t1 = constFloatOne < t1 ? constFloatOne : t1;
    t1 = t1 > constFloatZero ? t1 : constFloatZero;
    temp3 = menuSlideStartY + t1 * menuSlideDeltaY;
    *(f32 *)&table[5] = temp3;
    t2 = (f - menuSlideDelay3) / menuAnimFadeSeconds;
    t2 = constFloatOne < t2 ? constFloatOne : t2;
    t2 = t2 > constFloatZero ? t2 : constFloatZero;
    *(f32 *)&table[9] = menuSlideStartY + t2 * menuSlideDeltaY;
    { f32 zero = constFloatZero, half = constFloatHalf, one = constFloatOne;
    for (i = 0; i < 3; i++) {
        s32 *entry = (s32 *)(table + i * 4);
        struct Item item;
        if (entry[0] == 2) isAlternateModeEnabled();
        obj = *(void **)((u8 *)menu + 0x1C);
        obj = ((Menu *)obj)->get(entry[2]);
        item = *(struct Item *)obj;
        *(f32 *)&item.pos.x += *(f32 *)&entry[1];
        {
            s32 selected = *(s32 *)((u8 *)menu + 0x10) == entry[0];
            alpha = 0xFF;
            f32 val = zero;
            if (selected) computeHighlightPulse(&alpha, &val, &item.g, 1);
            obj = *(void **)((u8 *)menu + 0x1C);
            s32 mode = selected ? 1 : 2;
            obj = ((Menu *)obj)->get2(entry[3]);
            {
                struct Out out;
                out = *(struct Out *)obj;
                *(f32 *)&out.pos.x += *(f32 *)&entry[1];
                ((void (*)(void *, void *, void *, s32))hudDrawWidgetArt)(*(void **)((u8 *)menu + 0x1C), &out, base + 0x1CC, mode);
                if (selected) {
                    f32 h = out.e;
                    f32 w = out.f;
                    f32 scale = one + val;
                    u32 c = out.color;
                    *(f32 *)&out.pos.x -= half * h * val;
                    *(f32 *)&out.pos.y -= half * w * val;
                    out.e = h * scale;
                    out.f = w * scale;
                    out.color = (c & 0x00FF0000) | ((u32)alpha << 24) | (c & 0xFFFF);
                    ((void (*)(void *, void *, void *, s32))hudDrawWidgetArt)(*(void **)((u8 *)menu + 0x1C), &out, base + 0x1CC, 1);
                }
            }
        }
        drawEntryText(&item);
    }
    }
    showContinueMenu();
}
#pragma pop
/* Draw helpers for the awards list below. */
extern s32 drawPictureAt(s32 artSet, s32 pictureIndex, f32 x, f32 y, f32 scaleX, f32 scaleY); /* queue a picture draw */
extern f32 getScreenLayoutLeft(void); /* left edge of the whole-screen layout box */
extern f32 getScreenLayoutTop(void); /* top edge of the whole-screen layout box */
extern void *formatOrdinalString(s32 number, void *buffer); /* write number as decimal text */
extern void boundedSprintf(void *buffer, s32 size, const char *fmt, ...); /* snprintf-style formatting */
extern s32 getRealCarRecordCount(void); /* number of real car records in the CarMgr table */
extern void *getCarMgrEntryForSlot(s32 slot); /* CarMgr slot table -> car record, rank order */
extern f32 rowBarWidth, listTopDrop, rowBarLift, rowBarHeight;
extern f32 listTextScale, centisFactor;
extern const f32 rowSpacing, countColumnStep, timeColumnStep;
extern const char awardCountFormat[4], awardDashTime[6], awardTimeFormat[8];

/* Awards-list layout constants (.sdata2): the row bar is 200.0 x 27.0
 * (rowBarWidth, rowBarHeight), the list starts 24.0 below the screen top
 * (listTopDrop), rows step 54.0 (rowSpacing), the bar sits 21.6 above the
 * row line (rowBarLift) and the text 27.0 above it (rowBarHeight again),
 * list text scales by 1.5 (listTextScale), 100.0 turns seconds into
 * centiseconds (centisFactor), and the name column starts 85.0 or 135.0
 * right of the left column (countColumnStep, timeColumnStep). */

/* The fields of a CarMgr car record (the 0xBC-byte CarMgrEntry described in
 * src/auto/text_801EA4C4_.c) that the awards list reads. */
struct AwardCar {
    u8 pad00[0x0C];
    s32 displayFlags; /* 0x0C: bit0 show displayValue, bit1 show bestTime,
                       * neither: show the row number */
    s32 rank;         /* 0x10: rank the CarMgr slot table is sorted by */
    s32 displayValue; /* 0x14: a count, drawn with "%d" */
    f32 bestTime;     /* 0x18: best time in seconds; negative shows "--:--" */
    u8 pad1C[0x48 - 0x1C];
    char name[0x74];  /* 0x48: car name, first field of the copied definition */
};                    /* 0xBC */
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void drawAwardsList(void *screen) {
    /* Draw the awards list (drawAwardsScreen's state 1): one row per real car
     * record, in the order of the CarMgr slot table (rank order).  Each row
     * is a background bar plus two text columns: the left column shows the
     * record's count (flag bit 0), its best time as "s:cc" (flag bit 1,
     * "--:--" when there is none) or else the row number, and the right
     * column shows the car's name. */
    char rankText[16];
    char timeText[8];
    f32 rowX;        /* left edge of the screen box */
    f32 listTop;     /* screen top, raised by 24.0 */
    f32 nameAdvance; /* 85.0: x step after a count or a row number */
    f32 timeAdvance; /* 135.0: x step after a time */
    f32 hundred;     /* 100.0: seconds -> centiseconds */
    f32 zero;        /* 0.0 */
    f32 textLift;    /* 27.0: text above the row line */
    f32 rowGap;      /* 21.6: bar above the row line */
    f32 rowStep;     /* 54.0: distance between rows */
    f32 rowY;
    f32 textX;
    f32 bestTime;
    s32 carSlot;
    s32 flags;
    s32 seconds;
    s32 centis;
    struct AwardCar *awardCar;
    rowX = getScreenLayoutLeft();
    listTop = getScreenLayoutTop() - listTopDrop;
    carSlot = 0;
    rowGap = rowBarLift;
    textLift = rowBarHeight;
    zero = constFloatZero;
    hundred = centisFactor;
    for (; carSlot < getRealCarRecordCount(); carSlot++) {
        awardCar = getCarMgrEntryForSlot(carSlot);
        rowY = (f32)carSlot;
        rowStep = rowSpacing;
        nameAdvance = countColumnStep;
        timeAdvance = timeColumnStep;
        rowY = listTop - rowStep * rowY;
        drawPictureAt(*(s32 *)((u8 *)screen + 0x14), 0, rowX,
                    rowY - rowGap, rowBarWidth, rowBarHeight);
        flags = awardCar->displayFlags;
        textX = rowX + rowStep;
        if (flags & 1) {
            drawScaledText(-0x100, 0x41, (void *)awardCountFormat,
                        listTextScale, textX, (rowY - rowGap) - textLift,
                        (void *)awardCar->displayValue);
            textX += nameAdvance;
        } else if (flags & 2) {
            bestTime = awardCar->bestTime;
            if (bestTime < zero) {
                boundedSprintf(timeText, 8, awardDashTime);
            } else {
                seconds = (s32)bestTime;
                centis = (s32)(hundred * bestTime) - seconds * 100;
                boundedSprintf(timeText, 8, awardTimeFormat, seconds, centis);
            }
            drawScaledText(-0x100, 0x41, (void *)&percentSStr,
                        listTextScale, textX, (rowY - rowGap) - textLift, timeText);
            textX += timeAdvance;
        } else {
            drawScaledText(-0x100, 0x41, (void *)&percentSStr,
                        listTextScale, textX, (rowY - rowGap) - textLift,
                        formatOrdinalString(carSlot + 1, rankText));
            textX += nameAdvance;
        }
        drawScaledText(-0x100, 0x21, (void *)&percentSStr,
                    constFloatOne, textX, (rowY - rowGap) - textLift,
                    awardCar->name);
    }
}
#pragma pop

#pragma scheduling invalid_target
/* If the "reset" input flag is set, draw "Press <button> to RESET" on screen. */
/* If the session's reset-request flag (input object word +0x2C0, bit 0x10) is set, format "Press <button> to RESET" with the button-name string and draw it shadowed at (0, 125), size 1.2. */ void drawResetPrompt(void) {
    char message[0x48];
    if (((s32 *)((u8 *)*(void **)((u8 *)sRaceState + 0x2C) + 0x2C0))[0] & 0x10) {
        sprintf(message, (const char *)pressToResetText, resetButtonName);
        ((void (*)(s32, s32, const char *, char *, f32, f32, f32, ...))drawShadowedText)(-1, 0x14, (const char *)&percentSStr, message, resetTextSize, constFloatZero, resetTextY);
    }
}
#pragma scheduling on

extern void Tips_LoadCameraSequence(void);
extern void reenableKeyboardInput(void);
extern void resetFrameTimeStats(void);
extern void initUiFontHandles(void *);
extern void initUiModule(void);
extern void InitDashSoundPlayer(void);
extern s32 getPlayerEntryCount(void);
extern s32 allocMixerVolumeHandle(void *);
extern void LoadFloatOption(s32 kind, void *name, f32 *value); /* the saved float setting `name`, or *value as its default */
extern void resetSessionModeFlags(void);
extern void createHudOverlayWidgets(void);
extern f32 effectsVolumeSetting; /* the "effects_volume" setting; startup reads it with 1.0 as the default */
#pragma push
#pragma cplusplus on
#pragma dont_inline on
/* startupGameManagers - start the game's managers up; shutdownGameManagers is its reverse.
 *
 * It opens the subsystems shutdownGameManagers closes again at its end - Tips_LoadCameraSequence
 * (shut by tipsHideOverlay), the HUD font read from "uifnt_o.gtx" (freed by
 * shutdownUiFontHandles), initUiModule (shutdownUiModule) and InitDashSoundPlayer (shutdownDashSoundPlayer) -
 * fills the session's state block with the object getSceneState hands out and the
 * number of players this session has, registers the "dashboard" sound group by
 * name (its handle is dashboardVolumeHandle, which resetHudOverlays brings back to full
 * volume), reads the saved "effects_volume" with 1.0 as its default, clears the
 * mode flags (resetSessionModeFlags) and builds the HUD overlay managers (buildHudOverlays)
 * that resetHudOverlays then resets to their starting state.  The current mode's
 * master object gets its slot-0xF8 hook, the same one shutdownGameManagers calls on the
 * way out.
 */
/* Starts every subsystem the game needs at boot (the mirror of shutdownGameManagers). */ extern "C" void startupGameManagers(void) {
    /* The game's own strings, the block the overlay names live in.  The
     * volatile is what makes the compiler materialise the base in r30 before
     * the first calls, as the original does - do not drop it. */
    volatile u8 *names = (volatile u8 *)overlayNameTable;
    /* the session's state block (SessionState); declaring this pointer as a
     * SessionState * instead moves it to r30 and the strings to r31, which is
     * not what the original does. */
    u8 *session;
    /* The current mode's master object: getArenaMaster returns the instance
     * createArenaMaster created for the running mode.  Only its slot-0xF8 hook is
     * called here, so the 60 slots before it are placeholders. */
    struct ModeMaster {
        virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
        virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
        virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
        virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
        virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
        virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
        virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
        virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
        virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
        virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
        virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
        virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
        virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
        virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
        virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
        virtual void hook() = 0; /* +0xF8 */
    };
    Tips_LoadCameraSequence();
    reenableKeyboardInput();
    resetFrameTimeStats();
    initUiFontHandles((u8 *)names + 0x1EC);   /* "uifnt_o.gtx": the HUD's font texture */
    initUiModule();
    InitDashSoundPlayer();
    session = sSessionModeBlock;
    ((SessionState *)session)->field08 = getSceneState();
    ((SessionState *)session)->playerCount = getPlayerEntryCount();
    dashboardVolumeHandle = allocMixerVolumeHandle((u8 *)names + 0x1F8);     /* the "dashboard" sound group */
    LoadFloatOption(4, (u8 *)names + 0x204, &effectsVolumeSetting);  /* saved "effects_volume", else 1.0 */
    resetSessionModeFlags();                        /* the session's mode flags off */
    buildHudOverlays();                        /* build the HUD overlay managers */
    setupSplitScreenLayouts(SESSION->playerCount);    /* the count shutdownGameManagers walks later */
    createHudOverlayWidgets();
    ((ModeMaster *)getArenaMaster())->hook();
    resetHudOverlays();                        /* the overlays to their starting state */
}
#pragma pop

/* Empty no-op hook between manager startup (startupGameManagers) and teardown
 * (shutdownGameManagers); a reserved slot with no work to do in this build. */
void noopManagerStartupHook(void) {
}

extern void cleanupRaceOverlays(void);
extern void shutdownUiModule(void);
extern void shutdownDashSoundPlayer(void);
extern void shutdownUiFontHandles(void);
extern void tipsHideOverlay(void);
extern void releaseMixerVolumeHandle(void *);
extern void *memset(void *, int, unsigned int);
#pragma cplusplus on
/* shutdownGameManagers - tear the game's managers down (the reverse of startupGameManagers).
 *
 * The managers sit in the table at gOverlayManager that buildHudOverlays builds and
 * resetHudOverlays walks every frame: one object per entry at +0x18, +0x28 ...
 * (((s32 *)sRaceState)[5] of them - the count setupSplitScreenLayouts was handed at
 * startup) plus the singletons at +0x0, +0x4, +0x8, +0xC and +0x50 .. +0x60.
 * Each is dropped through the shared base class's release(1), and the table is
 * zeroed afterwards.  A manager installed over the +0x5C entry (existingResultsOverlay,
 * set before buildHudOverlays runs) gets its own slot-0x10 hook instead of being
 * released.  The calls at the end shut down the subsystems startupGameManagers
 * started up, the last of them the mode master's own teardown.
 */
/* Tear down the game's managers: call the mode master's teardown hook, release every object in the manager table and its singletons, clear the table, then shut down the subsystems the startup routine opened. */ extern "C" void shutdownGameManagers(void) {
    /* What the table's objects have in common: the game's usual release call,
     * the first virtual of their base class, with the "delete too" flag set. */
    struct Releasable {
        virtual void release(s32) = 0;
    };
    /* the manager existingResultsOverlay can install over the table's +0x5C entry;
     * buildHudOverlays calls its slot 0xC when it takes it over */
    struct InstalledManager {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
    };
    /* The current mode's master object: getArenaMaster returns the instance
     * createArenaMaster created for the running mode (a ZoneMaster in zone mode).
     * Only its slot-0xF8 hook is called here, so the slots before it are
     * placeholders. */
    struct ModeMaster {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11() = 0;
        virtual void v12() = 0;
        virtual void v13() = 0;
        virtual void v14() = 0;
        virtual void v15() = 0;
        virtual void v16() = 0;
        virtual void v17() = 0;
        virtual void v18() = 0;
        virtual void v19() = 0;
        virtual void v20() = 0;
        virtual void v21() = 0;
        virtual void v22() = 0;
        virtual void v23() = 0;
        virtual void v24() = 0;
        virtual void v25() = 0;
        virtual void v26() = 0;
        virtual void v27() = 0;
        virtual void v28() = 0;
        virtual void v29() = 0;
        virtual void v30() = 0;
        virtual void v31() = 0;
        virtual void v32() = 0;
        virtual void v33() = 0;
        virtual void v34() = 0;
        virtual void v35() = 0;
        virtual void v36() = 0;
        virtual void v37() = 0;
        virtual void v38() = 0;
        virtual void v39() = 0;
        virtual void v40() = 0;
        virtual void v41() = 0;
        virtual void v42() = 0;
        virtual void v43() = 0;
        virtual void v44() = 0;
        virtual void v45() = 0;
        virtual void v46() = 0;
        virtual void v47() = 0;
        virtual void v48() = 0;
        virtual void v49() = 0;
        virtual void v50() = 0;
        virtual void v51() = 0;
        virtual void v52() = 0;
        virtual void v53() = 0;
        virtual void v54() = 0;
        virtual void v55() = 0;
        virtual void v56() = 0;
        virtual void v57() = 0;
        virtual void v58() = 0;
        virtual void v59() = 0;
        virtual void v60() = 0;
        virtual void hook() = 0;
    };
    void *manager;

    ((ModeMaster *)getArenaMaster())->hook();
    cleanupRaceOverlays();

    {
        u8 *entry = (u8 *)gOverlayManager;   /* the per-entry objects, +0x18 apart */
        s32 i = 0;
        goto loop_test;
loop_body:
        manager = *(void **)(entry + 0x18);
        if (manager != 0) {
            ((Releasable *)manager)->release(1);
        }
        entry += 0x10;
        i += 1;
loop_test:
        if (i < ((s32 *)sRaceState)[5]) {
            goto loop_body;
        }
    }

    manager = *(void **)((u8 *)gOverlayManager + 0xC);
    if (manager != 0) {
        ((Releasable *)manager)->release(1);
    }

    manager = *(void **)gOverlayManager;     /* table+0x00 */
    if (manager != 0) {
        if (manager != 0) {
            ((Releasable *)manager)->release(1);
        }
        *(void **)gOverlayManager = 0;
    }

    if (gOverlayManager[1] != 0) {           /* table+0x04 */
        if (gOverlayManager[1] != 0) {
            ((Releasable *)gOverlayManager[1])->release(1);
        }
        gOverlayManager[1] = 0;
    }

    manager = existingResultsOverlay;               /* manager installed over table+0x5C */
    if (manager != 0) {
        ((InstalledManager *)manager)->v2();
    } else {
        manager = *(void **)((u8 *)gOverlayManager + 0x5C);
        if (manager != 0) {
            ((Releasable *)manager)->release(1);
        }
    }

    manager = *(void **)((u8 *)gOverlayManager + 0x54);
    if (manager != 0) {
        ((Releasable *)manager)->release(1);
    }

    manager = *(void **)((u8 *)gOverlayManager + 0x50);
    if (manager != 0 && manager != 0) {
        ((Releasable *)manager)->release(1);
    }

    manager = *(void **)((u8 *)gOverlayManager + 0x58);
    if (manager != 0) {
        ((Releasable *)manager)->release(1);
    }

    if (gOverlayManager[2] != 0) {           /* table+0x08 */
        if (gOverlayManager[2] != 0) {
            ((Releasable *)gOverlayManager[2])->release(1);
        }
        gOverlayManager[2] = 0;
    }

    manager = *(void **)((u8 *)gOverlayManager + 0x60);
    if (manager != 0 && manager != 0) {
        ((Releasable *)manager)->release(1);
    }

    memset(gOverlayManager, 0, 0x64);        /* the whole table is empty now */
    releaseMixerVolumeHandle(&dashboardVolumeHandle);           /* the subsystems startupGameManagers started */
    shutdownUiModule();
    shutdownDashSoundPlayer();
    shutdownUiFontHandles();
    reenableKeyboardInput();
    tipsHideOverlay();
}
#pragma cplusplus off

// No-op stub beside the HUD-overlay teardown/rebuild code (resetHudOverlays).
void noopHudOverlayTeardownCallback(void) { return; }

// No-op stub beside the HUD-overlay rebuild code (resetHudOverlays), after noopHudOverlayTeardownCallback.
void noopHudOverlayRebuildCallback(void) { return; }

#pragma cplusplus on
extern "C" void setSoundGroupVolume(s32, f32);
extern "C" void resetHudPaneStates(void);
extern "C" void resetMessageState(void);
extern "C" void resetSessionModeFlags(void);
/* Puts the HUD overlays back the way buildHudOverlays built them.
 *
 * Runs every overlay's init - vtable slot 0x1C, the one buildHudOverlays calls right after it
 * hands a freshly built overlay its vtable - on the intro overlay, the race's Results- and
 * ClosureOverlay, and on the Arena-, PreRace- and PostRaceOverlay when this mode has them.
 * It then does the same for every player's own RacingOverlay and, as it goes, forgets which
 * overlay that player was showing (its OverlayEntry::active), so selectPlayerHudOverlays picks a fresh
 * one next frame.  The "dashboard" sound group (dashboardVolumeHandle, registered by name from
 * overlayNameTable + 0x1F8) is brought back to full volume first; resetHudPaneStates resets the six
 * screen managers, resetMessageState the message/text state and resetSessionModeFlags the session's mode
 * flags.  Called once startup finishes (startupGameManagers), on a mode change (callResetHudOverlaysHook) and
 * from resetHudState.
 */
extern "C" void resetHudOverlays(void) {
    class Overlay {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void show();  /* +0x14: take the screen */
        virtual void hide();  /* +0x18: give the screen back */
        virtual void init();  /* +0x1C: the ctor buildHudOverlays runs on a built overlay */
    };
    OverlayManager *overlayMgr;
    Overlay *hudOverlay;
    void *hudOverlayObj;
    u8 *entryCursor;   /* walks the manager's OverlayEntry slots, 0x10 bytes each */
    s32 playerIndex;
    s32 noActiveOverlay;
    setSoundGroupVolume(dashboardVolumeHandle, 1.0f); /* the "dashboard" sound group back to full volume */
    overlayMgr = OVERLAY_MGR;
    ((Overlay *)overlayMgr->intro)->init();
    ((Overlay *)overlayMgr->results)->init();
    ((Overlay *)overlayMgr->closure)->init();
    if (overlayMgr->arena != 0) {
        ((Overlay *)overlayMgr->arena)->init();
    }
    if (OVERLAY_MGR->postRace != 0) {
        ((Overlay *)OVERLAY_MGR->postRace)->init();
    }
    if (OVERLAY_MGR->preRace != 0) {
        ((Overlay *)OVERLAY_MGR->preRace)->init();
    }
    entryCursor = (u8 *)gOverlayManager;
    playerIndex = 0;
    noActiveOverlay = 0;
    while (playerIndex < SESSION->playerCount) {
        hudOverlayObj = *(void **)(entryCursor + 0x18); /* OverlayEntry::racing */
        hudOverlay = (Overlay *)hudOverlayObj;
        hudOverlay->init();
        *(s32 *)(entryCursor + 0x10) = noActiveOverlay;    /* OverlayEntry::active: none shown */
        entryCursor += sizeof(OverlayEntry);
        playerIndex++;
    }
    resetHudPaneStates();
    resetMessageState();
    resetSessionModeFlags();
}
#pragma cplusplus reset
/* Reset the HUD: rebuild every overlay's initial state, then rebase the HUD
 * frame timer to the current millisecond tick so the next frame delta is small. */
void resetHudState(void) {
    resetHudOverlays();
    hudFrameTickMs = KERNEL_GetTimeMs();
}

extern s32 getGameStateSub(void);
extern s32 GetRacerCount(void);
extern f32 cameraFovBase;
extern f32 cameraFovManyRacers;
extern s32 updateContestSubTaskTipsCamera(void);
extern s32 updateResultsOverlay(void);
extern s32 drawPopup(void);
extern s32 drawCurrentContestSubTask(void);
extern s32 drawAllPlayerHuds(void);
extern s32 reservedNoOp0(void);
extern s32 reservedNoOp1(void);
extern s32 getControlScheme(void);
extern s32 drawPadDebugMarker(void);
extern s32 updateTipsOverlayFade(void);
#pragma dont_inline callUiFrameHookIfEnabled
/* Scene update for frames with no active UI screen: caches the game state,
 * elapsed time and racer count in the session block, reloads the draw matrix,
 * picks the camera FOV by racer count (0.826 with 3 or more racers, else
 * 1.4396), updates the HUD overlays and flushes the queued drawing. */
void runSceneUpdate(void) {
    char matrix[0x28];
    f32 fov;
    f32 fovManyRacers;
    s32 racerCount;

    ((s32 *)gSessionState)[SESSION_GAME_STATE_WORD] = ((s32 (*)(void))getGameStateSub)();
    ((f32 *)gSessionState)[SESSION_GAME_TIME_WORD] = ((f32 (*)(void))getGameTimeSeconds)();
    ((s32 *)gSessionState)[SESSION_RACER_COUNT_WORD] = ((s32 (*)(void))GetRacerCount)();

    initDefaultViewMatrix(matrix);
    DrawList_loadMatrix(matrix);

    racerCount = ((s32 *)gSessionState)[SESSION_RACER_COUNT_WORD];
    fov = cameraFovBase;
    fovManyRacers = cameraFovManyRacers;
    fov = (racerCount > 2) ? fovManyRacers : fov;
    setCameraProjection(constFloatOne, constFloat1000, fov);

    selectPlayerHudOverlays();
    updateContestSubTaskTipsCamera();
    if (updateResultsOverlay() != 0) goto done;
    if (drawPopup() != 0) goto done;
    if (drawCurrentContestSubTask() != 0) goto done;
    drawAllPlayerHuds();

done:
    noopFrameEndHook();
    ((void (*)(s32))noopSceneHook)(0);
    reservedNoOp0();
    reservedNoOp1();
    if (getControlScheme() == 3) {
        drawPadDebugMarker();
    }
    drawPaTimingHint();
    flushQueuedDrawing();
    callUiFrameHookIfEnabled();
    updateTipsOverlayFade();
}
#pragma cplusplus on
/* Per-frame session refresh: caches player 0's car slot, CarMgr entry, car id and
 * car-data pointers plus the game clock into the session block (what sRaceState
 * points at), runs the ReplayOverlay's slot-0x1C call (OVERLAY_MGR+0x54), then
 * flushes the queued drawing and resets the draw-list alpha. */
extern "C" void updateSessionCarInfo(void) {
    class Dummy {
    public:
        virtual void v0(void);
        virtual void v1(void);
        virtual void v2(void);
        virtual void v3(void);
        virtual void v4(void);
        virtual void v5(void);
        virtual void v6(void);
        virtual void v7(void);
    };
    char viewMatrix[0x28];
    u32 *session;
    u32 **sessionPtr;
    updateHudFrameDelta();
    initDefaultViewMatrix(viewMatrix);
    DrawList_loadMatrix(viewMatrix);
    setCameraProjection(constFloatOne, constFloat1000, sessionUiFov);
    session = (u32 *)gSessionState;
    session[SESSION_CUR_PLAYER_WORD] = 0;
    session[SESSION_CAR_SLOT_WORD] = ((s32 (*)(s32))GetPlayerCarIndex)(0);
    ((u32 *)gSessionState)[SESSION_CAR_ENTRY_WORD] = (u32)((void *(*)(void *))getCarRecord)(*(void **)((u8 *)sRaceState + 0x24));
    sessionPtr = (u32 **)sRaceState;
    session[SESSION_CAR_ID_WORD] = *(u32 *)((u8 *)sessionPtr[SESSION_CAR_ENTRY_WORD] + 8);
    session[SESSION_CAR_DATA_WORD] = (u32)((u8 *)sessionPtr[SESSION_CAR_ENTRY_WORD] + CAR_ENTRY_DATA_OFFSET);
    *(f32 *)&session[SESSION_GAME_TIME_WORD] = ((f32 (*)(void))getGameTimeSeconds)();
    ((Dummy *)*(void **)((u8 *)OVERLAY_MGR + 0x54))->v7();
    callUiFrameHookIfEnabled();
    flushQueuedDrawing();
    DrawList_resetAlpha();
}
#pragma cplusplus reset
/* Ensures the object at gOverlayManager+0x5C is in state 3 with an associated value, sets its mode (p[4]) from mode (0..2), then dispatches and updates. */
/* Per-frame selection-menu overlay: activates the HUD overlay object at gOverlayManager+0x5C (state 3, recording its start tick), stores the selected mode (0..2), then draws and flushes it. */ void updateSelectionOverlay(s32 mode) {
    s32 *overlay;
    s32 startTick;
    updateHudFrameDelta();
    overlay = (s32 *)*(u32 *)((u8 *)gOverlayManager + 0x5C);
    if (overlay[2] != 3) {
        overlay[2] = 3;
        if (isSceneActive() != 0) {
            startTick = hudFrameTickMs;
        } else {
            startTick = KERNEL_GetTimeMs();
        }
        overlay[3] = startTick;
    }
    switch (mode) {
    case 0: overlay[4] = 0; break;
    case 1: overlay[4] = 1; break;
    case 2: overlay[4] = 2; break;
    }
    drawSelectionMenu(overlay);
    flushQueuedDrawing();
}

/* Dispatch hook: forwards to resetMessageState, which zeroes the buffered quad count and flushes the text draw queue. */ void callResetMessageStateHook(void) {
    /* Dispatch hook: forward to resetMessageState, which zero s_quadCount (no quads
     * buffered) and flushes the buffered quads through resetTextDrawQueue. */
    resetMessageState();
}

/* DSP init config bytes: [0] mode-2 flag, [1] DSP-initialized flag, [2] mode-1 flag. */
#define gDspInitFlags gDspModeConfig

enum {
    DSP_MODE2_FLAG = 0,  /* gDspModeConfig[0]: mode-2 selected */
    DSP_INIT_FLAG = 1,   /* gDspModeConfig[1]: DSP initialized */
    DSP_MODE1_FLAG = 2   /* gDspModeConfig[2]: mode-1 selected */
};

/* Return nonzero when the DSP is initialized (DSP_INIT_FLAG) and mode 2 (DSP_MODE2_FLAG) is selected. */
s32 isDspMode2Selected(void) {
    s32 enabled = 0;
    if (gDspInitFlags[DSP_INIT_FLAG] != 0) {
        if (gDspInitFlags[DSP_MODE2_FLAG] != 0) enabled = 1;
    }
    return enabled;
}

/* Return nonzero when the DSP is initialized (flag 1) and mode 1 (flag 2) is selected. */
/* Return nonzero when the DSP is initialized (flag 1) and mode 1 (flag 2) is selected. */ s32 isDspMode1Selected(void) {
    s32 selected = 0;
    if (gDspInitFlags[1] != 0) {
        if (gDspInitFlags[2] != 0) {
            selected = 1;
        }
    }
    return selected;
}

extern s32 handleGlobalKeyInput(void);
/* Dispatch an input/event code: handled (1) via handleGlobalKeyInput/handlePopupEvent, else look up findContextLeagueIndex and send msg 0x3E8 to the player's HUD overlay handler. */ s32 dispatchInputEvent(s32 eventCode) {
    s32 result;
    /* Dispatch an input/event code: report it handled (1) when the global key
     * handler (handleGlobalKeyInput) or the UI popup handler (handlePopupEvent) consumes it;
     * otherwise find its index in the table at sContextLeagueMap (findContextLeagueIndex) and
     * send message 0x3E8 with that index to the current player's HUD overlay
     * handler (dispatchPlayerOverlayHandler). */
    if (handleGlobalKeyInput() != 0) {
        result = 1;
    } else if (handlePopupEvent(eventCode) != 0) {
        result = 1;
    } else {
        getInputNibble();
        result = findContextLeagueIndex();
        return dispatchPlayerOverlayHandler(result, 0x3e8, eventCode);
    }
    return result;
}

#pragma cplusplus on
#pragma scheduling invalid_target
/* Calls the per-player HUD overlay handler (vtable slot 0x30) for playerIndex, if one is registered; returns 0 when none is set. */ extern "C" s32 dispatchPlayerOverlayHandler(s32 playerIndex, s32 param, s32 context) {
    /* Dispatch a per-player overlay handler (vtable slot 0x30) from the HUD overlay manager, if present. */
    struct OverlayHandler {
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
        virtual s32 Handle(s32 playerIndex, s32 param, s32 context);
    };
    s32 *entry = (s32 *)&gOverlayManager;
    entry += playerIndex * 4;
    OverlayHandler *handler = (OverlayHandler *)entry[4];

    if (handler != 0) {
        return handler->Handle(playerIndex, param, context);
    }
    return 0;
}
#pragma scheduling on
#pragma cplusplus off
/* Returns 1 if the active overlay for the given player is not the closure, post-race, or results overlay. */
/* Returns 1 if the player's active HUD overlay is neither the closure, post-race, nor results overlay. */ s32 isGameplayOverlayActive(s32 playerIndex) {
    u32 activeOverlay = *(u32 *)((u8 *)&gOverlayManager + playerIndex * 0x10 + 0x10);
    s32 result = 0;
    if (activeOverlay != *(u32 *)((u8 *)&gOverlayManager + 0x58)) {
        if (activeOverlay != *(u32 *)((u8 *)&gOverlayManager + 8)) {
            if (activeOverlay != *(u32 *)((u8 *)&gOverlayManager + 0x5c)) {
                result = 1;
            }
        }
    }
    return result;
}

/* Returns ptr untouched; when ptr is non-null and count is positive it releases the object through MemFreeRing(object, 3) (free call takes the object implicitly in r3). One of several identical guarded-release thunks in this unit. */ s32 destroyObjectIfRequested(s32 ptr, s32 count) {
    /* Return ptr unchanged; if it is non-null and count is positive, free it
     * through fn_80128668 as a side effect (the pointer is still returned). */
    if (ptr != 0 && count > 0) {
        fn_80128668();
    }
    return ptr;
}

/* Returns ptr untouched; when ptr is non-null and count is positive it frees the object through fn_80128668 (MemFreeRing(ptr, 3)). */ s32 destroyObjectIfCounted(s32 ptr, s32 count) {
    /* Return value unchanged; if non-zero and count is positive, call fn_80128668 as a side effect. */
    if (ptr != 0 && count > 0) {
        fn_80128668();
    }
    return ptr;
}

/* Returns ptr untouched; when ptr is non-null and shouldDelete is positive it releases the object through MemFreeRing(object, 3) (free call takes the object implicitly in r3). */ s32 destroyObjectOnDeleteRequest(s32 ptr, s32 shouldDelete) {
    /* Frees the pointer via fn_80128668 when non-null and deletion is requested. */
    if (ptr != 0 && shouldDelete > 0) {
        fn_80128668();
    }
    return ptr;
}

/* Free the object through the ring-buffer free routine when the flag asks for it, then return the object either way. */ s32 freeObjectWhenFlaggedReturn(s32 object, s32 shouldDestroy) {
    /* If object is non-null and shouldDestroy > 0, signal it for destruction
     * via fn_80128668 (calls MemFreeRing with mode 3). Returns the object. */
    if (object != 0 && shouldDestroy > 0) {
        fn_80128668();
    }
    return object;
}

/* Returns object untouched; when object is non-null and shouldDelete is positive, releases it via MemFreeRing(object, 3) (C++ delete-style free). */ s32 freeObjectOnDeleteRequest(s32 object, s32 shouldDelete) {
    /* Frees the pointer via fn_80128668 when non-null and deletion is requested. */
    if (object != 0 && shouldDelete > 0) {
        fn_80128668();
    }
    return object;
}

/* Return the object, freeing it via operator delete (fn_80128668) only when deleteFlag is positive. */ /* CodeWarrior delete-destructor helper: when the object is non-null and deleteFlag is positive, free it via fn_80128668 (operator delete, MemFreeRing mode 3), then return it. */ s32 freeObjectIfFlagged(s32 object, s32 deleteFlag) {
    /* Return value unchanged; if non-zero and count is positive, call fn_80128668 as a side effect. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Frees object via the C++ deallocator (fn_80128668, MemFreeRing mode 3) when non-null and shouldDestroy is positive, then returns it */ s32 freeCppObjectIfFlaggedReturnObject(s32 object, s32 shouldDestroy) {
    /* If object is non-null and shouldDestroy > 0, signal it for destruction
     * via fn_80128668 (calls MemFreeRing with mode 3). Returns the object. */
    if (object != 0 && shouldDestroy > 0) {
        fn_80128668();
    }
    return object;
}

/* Returns ptr untouched; when ptr is non-null and count is positive it frees the object through fn_80128668 (MemFreeRing(ptr, 3)). */ s32 destroyObjectIfCountPositive(s32 ptr, s32 count) {
    /* Return value unchanged; if non-zero and count is positive, call fn_80128668 as a side effect. */
    if (ptr != 0 && count > 0) {
        fn_80128668();
    }
    return ptr;
}

extern s32 allPlayersPassGate(void *, void *);
extern void copyCameraSourceState(s32);
extern void *getSceneState(void);
extern s32 canAccessStatsThunk(void);
#pragma scheduling on
/* Record the current race time (sRaceState float at +0x10) into the current
   player's 4-byte-stride record at playerRecords + sRaceState[7] * 4 + 4. When
   every player is out of the race, also store the time into the summary record
   at playerRecords + 0x18 and copy that player's camera source state. */
void recordRaceTimeForPlayer(void *playerRecords) {
    void *base = sRaceState;
    void *p = (u8 *)playerRecords + ((s32 *)base)[7] * 4;
    *(f32 *)((u8 *)p + 4) = ((f32 *)base)[4];
    if (allPlayersPassGate(p, base)) {
        *(f32 *)((u8 *)playerRecords + 0x18) = ((f32 *)sRaceState)[4];
        copyCameraSourceState(((s32 *)sRaceState)[7]);
    }
}
/* If the input object's 0x20 flag is clear, queue a value-0x20 one-shot override
 * for the current player (session + 0x1C). */
/* Queue the keep-hidden tips override (0x20) for the current player unless input flag 0x20 is already set. */ void queueKeepHiddenOverrideForPlayer(void) {
    void *session = sRaceState;
    void *input = *(void **)((u8 *)session + 0x2C);
    if ((*(u32 *)((u8 *)input + 0x2C0) & 0x20) != 0) {
        return;
    }
    queuePlayerGameOverride(0x20, *(s32 *)((u8 *)session + 0x1C));
}

/* UI message callback: only handle message 0x3E8 when the context is null, forwarding the low 16 bits of param to sendUiEventToArenaMaster; otherwise return 0. */
s32 onArenaUiMessage(void *obj, void *context, s32 message, void *param) {
    if (context != 0) {
        return 0;
    }
    if ((u32)message == 0x3E8) {
        return sendUiEventToArenaMaster((s32)context, (s32)((u32)param & 0xFFFF));
    }
    return 0;
}

extern f32 getScreenLayoutBoxRight(void);
extern f32 getScreenLayoutBottom(void);
extern void drawContinuePromptBacking(f32, f32, f32);

extern f32 continuePromptRightInset, continuePromptBottomOffset, continuePromptBackingWidth, continuePromptTextScale;
extern u8 continuePromptText[];
#pragma cplusplus on
#pragma processor 750
extern "C" void drawContinuePrompt(void *object) {
    /* The arena-event master's UI-query vtable; only the slots at byte
     * offsets 0x64/0x68 are read here, the rest are layout filler. */
    struct ArenaEventMasterUi {
        virtual s32 f0(); virtual s32 f1(); virtual s32 f2(); virtual s32 f3();
        virtual s32 f4(); virtual s32 f5(); virtual s32 f6(); virtual s32 f7();
        virtual s32 f8(); virtual s32 f9(); virtual s32 f10(); virtual s32 f11();
        virtual s32 f12(); virtual s32 f13(); virtual s32 f14(); virtual s32 f15();
        virtual s32 f16(); virtual s32 f17(); virtual s32 f18(); virtual s32 f19();
        virtual s32 f20(); virtual s32 f21(); virtual s32 f22(); virtual s32 slot64();
        virtual s32 slot68();
    };
    f32 xPos;
    f32 yPos;
    /* When the master's two UI queries (slots 0x64/0x68) allow it and the
     * prompt owner's own flag (slot 0x38) is clear, draw the "Continue"
     * prompt near the bottom-right of the screen: 132 left of the layout
     * box's right edge, 95 below its bottom edge -- a small backing first
     * (drawContinuePromptBacking), then the text at 0.6 scale. */
    if (((ArenaEventMasterUi *)getArenaMaster())->slot64() == 0) return;
    if (((ArenaEventMasterUi *)getArenaMaster())->slot68() == 0) return;
    if (((ArenaEventMasterUi *)object)->f12() != 0) return;
    xPos = getScreenLayoutBoxRight() - continuePromptRightInset;
    yPos = continuePromptBottomOffset + getScreenLayoutBottom();
    drawContinuePromptBacking(xPos - continuePromptBackingWidth, yPos, constFloatOne);
    drawScaledText(-1, 0x11, continuePromptText, continuePromptTextScale, xPos, yPos);
}
#pragma cplusplus reset
/* Virtual method of the ClosureOverlay UI class (alongside getClosureOverlayFlag/getOverlayClassName/deletePointerIfFlagged): reports a constant enabled value (1). */
/* Constant predicate callback used by the game-setting code: always true (1). */ u32 getOverlayEnabledFlag(void) { return 1; }

/* ClosureOverlay UI object: return its flag byte stored at offset 0x14. */
u8 getClosureOverlayFlag(void *object) {
    return *((u8 *)object + 0x14);
}

extern u8 lbl_802FB6C0[];
/* Virtual method of the ClosureOverlay UI class: returns its class-name string, "ClosureOverlay". */
void *getOverlayClassName(void) {
    #define s_overlayName lbl_802FB6C0
    return s_overlayName;
    #undef s_overlayName
}

/* CodeWarrior delete-destructor helper: when the object is non-null and deleteFlag is positive, free it via fn_80128668 (operator delete, MemFreeRing mode 3), then return it. */ s32 deletePointerIfFlagged(s32 object, s32 deleteFlag) {
    /* Frees the pointer via fn_80128668 when non-null and deletion is requested. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* ArenaIntroOverlay vtable slot 0x28 (ownsScreen): the arena intro overlay always
 * covers the full screen, so its state byte is unconditionally 1. */
u32 arenaIntroOverlayOwnsScreen(void) { return 1; }

extern u8 sArenaIntroOverlayName[];
/* Return this overlay's class-name string, "ArenaIntroOverlay". */ void *getArenaIntroOverlayClassName(void) {
    /* Return this overlay's class-name string, "ArenaIntroOverlay". */
    return sArenaIntroOverlayName;
}

extern u8 gIntroOverlayName[];
/* Return the "IntroOverlay" name string stored in .data. */
void *getIntroOverlayName(void) {
    return gIntroOverlayName;
}

#pragma cplusplus on
/* Destructor: install vtable, destroy owned child object, release two ref-counted resources, and optionally free this object. */
/* ResultsOverlay destructor (vtable resultsOverlayVTable, slot +0x08): restore the vtable, delete the owned child at +0x1C with deleting flag 1, release the art sets at +0x18 and +0x14, and free this object when deletingFlag > 0. */ extern "C" void *destroyResultsOverlay(void *self, s32 deletingFlag) {
    class Entry {
    public:
        virtual void destroy(s32);
    };
    void *ownedChild;
    if (self != 0) {
        ownedChild = *(void **)((u8 *)self + 0x1C);
        *(void **)self = (void *)resultsOverlayVTable;
        if (ownedChild != 0) {
            if (ownedChild != 0) {
                ((Entry *)ownedChild)->destroy(1);
            }
        }
        releaseArtSet(*(s32 *)((u8 *)self + 0x18));
        releaseArtSet(*(s32 *)((u8 *)self + 0x14));
        if (deletingFlag > 0) {
            ((s32 (*)(void *))fn_80128668)(self);
        }
    }
    return self;
}
#pragma cplusplus reset
/* Returns object untouched; when object is non-null and shouldDestroy is positive, releases it via MemFreeRing(object, 3). */ s32 freeObjectIfDestroyRequested(s32 object, s32 shouldDestroy) {
    /* If object is non-null and shouldDestroy > 0, signal it for destruction
     * via fn_80128668 (calls MemFreeRing with mode 3). Returns the object. */
    if (object != 0 && shouldDestroy > 0) {
        fn_80128668();
    }
    return object;
}

#pragma cplusplus on
/* ResultsOverlay init (vtable slot 0x1C of resultsOverlayVTable): calls v5 (resetResultsOverlayState) to
 * clear the DSP-init flag and the overlay's state word, picks a display mode from the
 * session's player count (3 with more than one player) or the scene-state word (2 for
 * scenes 0x180201/0x180302/0x180303/0x180304, else 1), clears the field at +0x8, sets
 * the field at +0x10 when stats are not accessible (canAccessStatsThunk), and marks the DSP
 * initialized again. */
extern "C" void initResultsOverlay(void *self) {
    class OverlayVTable {
    public:
        virtual void destroy(s32);      /* +0x08: destroyResultsOverlay */
        virtual void noop();            /* +0x0C: noopAudioHudCallback */
        virtual void v2();              /* +0x10 */
        virtual void v3();              /* +0x14 */
        virtual void v4();              /* +0x18 */
        virtual void resetDspInit();    /* +0x1C: resetResultsOverlayState */
    };
    s32 sceneWord;
    u32 sceneDelta;

    ((OverlayVTable *)self)->resetDspInit();
    sceneWord = ((s32 *)getSceneState())[1];
    if (((s32 *)sRaceState)[5] > 1) ((s32 *)self)[1] = 3;
    else {
        sceneDelta = sceneWord + 0xFFE80000;
        if (sceneDelta == 0x302 || sceneDelta == 0x303 || sceneDelta == 0x304 || sceneDelta == 0x201) ((s32 *)self)[1] = 2;
        else ((s32 *)self)[1] = 1;
    }
    ((s32 *)self)[2] = 0;
    ((s32 *)self)[4] = 0;
    if (canAccessStatsThunk() == 0) ((s32 *)self)[4] = 1;
    gDspModeConfig[1] = 1;
}
#pragma cplusplus off
/* Constant predicate callback used by the game-setting code: always true (1). */
u32 alwaysTrueCallback(void) {
    return 1;
}

/* Queue the one-shot camera-mode 0x20 override for all four players. */
s32 queueCameraMode32(void) {
    return queuePlayerGameOverride(0x20, -1);
}

/* UI message callback: forward to the menu handler handleAwardsScreenMessage only when the
 * normally-unused second argument is zero; otherwise fail with 0. */
/* Callback wrapper: forward to handleAwardsScreenMessage when the unused second arg is 0, else 0. */ s32 forwardAwardsScreenMessage(s32 obj, s32 unused, u32 msg, u32 param) {
    if (unused != 0)
        return 0;
    return ((s32 (*)(void *, u32, u32, u32))handleAwardsScreenMessage)((void *)obj, unused, msg, param);
}

extern u8 resultsOverlayNameStr[];
/* Returns the "ResultsOverlay" scene name string. */
void *getResultsOverlaySceneName(void) {
    return resultsOverlayNameStr;
}

/* If the scene-state object's flag 0x200 is set, hand the session's current
 * player index to the arena event master (via sendPlayerToArenaMaster's f18 vtable slot). */
void sendArenaEventForCurrentPlayer(void) {
    SessionState *session = SESSION;

    if ((*(u32 *)((u8 *)session->field08 + 4) & 0x200) == 0) return;
    sendPlayerToArenaMaster((void *)(u32)session->currentPlayer);
}

extern u8 lbl_802FB630[];
/* Overlay-class name getter: returns the "ArenaOverlay" class-name string (vtable slot, like getOverlayClassName). */
void *getArenaOverlayName(void) {
    #define s_arenaOverlayName lbl_802FB630
    return s_arenaOverlayName;
    #undef s_arenaOverlayName
}

/* Reserved no-op callback slot between the overlay name getters. */ void noopArenaOverlayHook(void) {
    /* No-op hook among the arena/HUD overlay name getters (getArenaOverlayName,
     * getKioskDeadDriverOverlayName, ...); a reserved callback slot with no work in this build. */
    return;
}

extern u8 gKioskDeadDriverOverlayName[];
/* Return the "KioskDeadDriverOverlay" name string stored in .data. */
void *getKioskDeadDriverOverlayName(void) {
    return gKioskDeadDriverOverlayName;
}

extern u8 lbl_802FB6D0[];
/* Overlay-class name getter: returns the "<unknown>" fallback name string (vtable slot, like getArenaOverlayName). */
void *getUnknownObjectName(void) {
    #define s_unknownName lbl_802FB6D0
    return s_unknownName;
    #undef s_unknownName
}

extern u8 sInterludeOverlayName[];
/* Return this overlay's class-name string, "InterludeOverlay". */
/* Return this overlay's class-name string, "InterludeOverlay". */ void *getInterludeOverlayClassName(void) {
    return sInterludeOverlayName;
}

extern int __cntlzw(unsigned int);
/* Normalize the active physics command's mode word (getActivePhysicsMode) to a 0/1 boolean via two count-leading-zeros, cache it in this overlay's flag byte at +4 (read by isPreRaceOverlayDone), and clear byte +5. */ void refreshPhysicsModeFlag(void *overlay) {
    /* Normalize the mode query getActivePhysicsMode to a 0/1 boolean (two count-leading-
     * zeros) into this overlay object's flag byte at +4, and clear byte +5. */
    s32 modeWord = getActivePhysicsMode();
    s32 isNonZero = (u32)__cntlzw(modeWord) >> 5;
    isNonZero = (u32)__cntlzw(isNonZero) >> 5;
    ((s8 *)overlay)[4] = (s8)isNonZero;
    ((s8 *)overlay)[5] = 0;
}

extern s32 queryArenaMasterVirtual34(void);
extern s32 sendUiEventToArenaMaster(s32, s32);
/* Queue the one-shot JumpCam override (camera mode 0xb) for all four players via queuePlayerGameOverride. */
s32 queueJumpCamOverrideForAllPlayers(void) {
    return queuePlayerGameOverride(0xb, -1);
}

/* PreRaceOverlay vtable slot 0x38: the overlay's "finished" byte — the flag at +4
 * cached by refreshPhysicsModeFlag and cleared by clearOverlayFlag4. */
u8 isPreRaceOverlayDone(void *obj) {
    return ((u8 *)obj)[4];
}

/* Raises the overlay's flag byte 5 when the arena-master f11 query (queryArenaMasterVirtual34) reports zero. */ void setOverlayFlag5IfArenaQueryZero(void *overlay) {
    // Raise the flag at byte 5 of the object when the mode query reports zero.
    if (queryArenaMasterVirtual34() == 0) {
        ((u8 *)overlay)[5] = 1;
    }
}

/* Handles arena pre-race overlay UI command 1000 by forwarding eventValue and the low 16 bits of packedParam to sendUiEventToArenaMaster. */ s32 sendArenaPreRaceUiCommand(void *overlay, void *eventValue, s32 command, void *packedParam) {
    /* For command 1000, forward `value` and the low 16 bits of the packed
     * parameter to the UI object's method; otherwise do nothing. */
    if ((u32)command == 0x3e8) {
        u32 bits = (u32)packedParam;
        s32 lowParam = bits & 0xFFFF;
        return sendUiEventToArenaMaster((s32)eventValue, lowParam);
    }
    return 0;
}

/* Return the "ArenaPreRaceOverlay" scene name string stored in .data. */
void *getArenaPreRaceOverlayName(void) {
    return gArenaPreRaceOverlayName;
}

/* Clear the arena overlay's flag byte at +4 (inverse of setOverlayFlag4IfArenaQueryZero). */
void clearOverlayFlag4(void *overlay) {
    ((u8 *)overlay)[4] = 0;
}

/* Return the boolean flag at byte 4 of an arena overlay object. */
/* Return the arena post-race overlay's done flag (byte +4), the getter matching clearOverlayFlag4/setOverlayFlag4IfArenaQueryZero. */ u8 isArenaPostRaceOverlayDone(void *overlay) {
    return ((u8 *)overlay)[4];
}

/* Queue one-shot override value 0x0b for all four players (playerIndex -1). */
s32 queueCameraModeOverride0B(void) {
    return queuePlayerGameOverride(0xb, -1);
}

/* Raise the arena overlay's flag byte at +4 when the arena master's query (queryArenaMasterVirtual84) reports zero. */ void setOverlayFlag4IfArenaQueryZero(void *overlay) {
    if (queryArenaMasterVirtual84() == 0) {
        ((u8 *)overlay)[4] = 1;
    }
}

/* Handles arena post-race overlay UI command 1000 by forwarding eventValue and the low 16 bits of packedParam to sendUiEventToArenaMaster. */ s32 sendArenaPostRaceUiCommand(void *overlay, void *eventValue, s32 command, void *packedParam) {
    /* For command 1000, forward `value` and the low 16 bits of the packed
     * parameter to the UI object's method; otherwise do nothing. */
    if ((u32)command == 0x3e8) {
        u32 bits = (u32)packedParam;
        s32 lowParam = bits & 0xFFFF;
        return sendUiEventToArenaMaster((s32)eventValue, lowParam);
    }
    return 0;
}

void *getArenaPostRaceOverlayClassName(void) {
    /* Return the "ArenaPostRaceOverlay" name string. */
    return sArenaPostRaceOverlayName;
}

