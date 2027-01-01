#include <types.h>
#include <math.h>

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern f32 sCurrentGameTime;
extern f32 overlayOne;
extern f32 overlayZero;
extern f32 gOverheatNotStartedTime;

/* fn_80128668 is the project-wide C++ deallocator "freeCppObject" (frees a C++
 * "new" object via MemFreeRing(obj, 3)). A global rename to freeCppObject is
 * blocked because many files alias the name with #define, so alias it locally. */
#define freeCppObject fn_80128668
extern "C" s32 freeCppObject(void);
extern void* hudOverlays[];

/* Indices into the HUD overlay table hudOverlays (allocated in createHudOverlayWidgets). */
enum {
    OVERLAY_SCORE = 0,
    OVERLAY_OVERHEAT = 1,
    OVERLAY_GRADE = 2,
    OVERLAY_LAP_TITLE = 3,
    OVERLAY_CONTINUE = 4,
    OVERLAY_OUT_OF_TIME = 5,
    OVERLAY_COUNT = 6
};

class HudOverlayPane {
public:
    virtual void unk0();
    virtual void apply(s32, s32);
};
extern s32 gFrameCount;
extern "C" void** betaresLayout;
extern "C" void** betares2Layout;
extern "C" void** laptitleLayout;
extern "C" void** betalytLayout;
extern "C" void** betalyt2Layout;

class CleanupEntry {
public:
    virtual void cleanup(s32);
};

class PaneContainer {
public:
    virtual void dummy0();
    virtual void* getPane(const char* name);
    virtual void* select(const char* name);
};

struct PaneData {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    f32 f10;
    u32 w14;
    u32 w18;
    u32 w1c;
};

extern "C" const char* getLocalizedText(const char*);
extern "C" void hudSetEntryText(void*, const char*, ...);
extern "C" void drawEntryText(...);
extern "C" s32 lerpPackedColor(u32, u32, f32);
extern "C" void interpolateHudEntry(void*, void*, void*, f32);
extern "C" void* getRegisteredObject(s32);
extern "C" s32 GetRacerCount(void);
extern "C" void setFontTemplateWord(s32);
extern "C" void resetFontTemplateWord(void);

extern char hudOverlayStrings[], overheatOverlayVTable[];
extern f32 sGradePanelInitialScale;
extern char lbl_802FDC84[], lbl_802FDC5C[], lbl_802FDC48[], lbl_802FDC34[];
extern "C" int lbl_802FDC98[];
extern "C" void* createSaveObject(void*);
extern "C" void* operatorNew(u32, void*);
extern "C" void* RegisterTextureByName(void*, s32);
extern "C" void* createSoundObject(void*, s32);
extern char sHudPercentSFormat[4];
__declspec(section ".data") extern f32 s_floatEpsilon;
extern f32 lbl_8056047C;
extern f32 lbl_80560480;
extern f32 lbl_80560484;
extern f32 lbl_80560488;
extern f32 lbl_8056048C;
extern f32 lbl_80560460;
extern f32 sFloatHalf;
extern f64 lbl_80560468;

/* ---- the overheat overlay (updateOverheatOverlay) ----
 * One slot per player in the array handed to it, three floats at playerIndex *
 * 3 (resetOverheatOverlaySlots clears them): [1] the time the truck started overheating, [2]
 * the 0..1 level of its OVERHEAT text and [3] the truck's own warning level.
 */
#define OVERLAY_ONE       overlayOne  /* 1.0f: a full overheat, and the top of every clamp */
#define OVERLAY_ZERO      overlayZero  /* 0.0f: no overheat, and the bottom of every clamp */
#define OVERLAY_COOL_RATE lbl_8056047C  /* 0.0333667: what a level loses per frame */
#define OVERLAY_SHOW_MIN  lbl_80560480  /* 0.01: below this the OVERHEAT text is dropped */
#define OVERLAY_ALPHA_MAX lbl_80560484  /* 255.0f: the text's alpha at a full level */
#define OVERLAY_FADE_TIME lbl_80560488  /* 0.4: seconds the text takes to fade in */
#define OVERLAY_WARN_MIN  lbl_8056048C  /* 0.66: above this the warn pane shows */
#define FLOAT_EPS         s_floatEpsilon  /* 2^-23: "has this float moved at all" */
#define sOverlayTime      sCurrentGameTime  /* the overlay module's clock, getGameElapsedSeconds() */
#define STR_PERCENT_S     sHudPercentSFormat  /* "%s" */
#define overlayPulse      overlaySinePulse   /* the 0..1 sine pulse getSinePulse(0x40) */
/* Offsets into the hudOverlayStrings table: the lap banner's message keys (drawLapTitle),
 * the texts the locale table supplies for the left and right name panes. */
#define STR_LAP_LABEL_KEY 0x278   /* "Lap" label, left pane while the race is in progress */
#define STR_LAP_COUNT_FMT 0x28C   /* lap-number message format ("%d"), right pane */
#define STR_FINAL_LAP_KEY 0x2A4   /* text of the left pane on the final lap */
#define STR_GOAL_KEY      0x2B8   /* text of the right pane on the final lap */
#pragma push
#pragma scheduling invalid_target
/* 0..1 sine pulse over `period` frames: 0.5 + 0.5 * sin(2*pi*(frameCount % period)/period). */
extern "C" f32 getSinePulse(s32 period) {
    return sFloatHalf + (sFloatHalf * ((f32)sin((f64)((6.2831855f * ((f32)(gFrameCount % period))) / ((f32)period)))));
}
#pragma pop
extern "C" f32 overlaySinePulse(void) {
    /* Return the overlay's 0..1 sine pulse (period 64 frames) from the global clock. */
    extern f32 getSinePulse(int period);
    return getSinePulse(0x40);
}

extern "C" void setFloatField(f32* dest, f32 value) {
    /* Tiny setter that stores a float value into an f32 member field. */
    *dest = value;
}

/* Returns the game-wide elapsed-time clock in seconds; timer callers subtract the
   value they saved last frame to derive the time step. */
extern "C" f32 getGameElapsedSeconds(void) {
    return sCurrentGameTime;
}

#pragma dont_inline on
/* Normalized progress: (elapsed seconds - timer.start) / timer.duration, clamped to [0, 1]. */ extern "C" f32 getTimerFraction(void *timer) {
    f32 rawProgress = (getGameElapsedSeconds() - *(f32 *)((u8 *)timer + 4)) / *(f32 *)timer;
    f32 result = overlayOne;
    result = result < rawProgress ? result : rawProgress;
    result = result > overlayZero ? result : overlayZero;
    return result;
}

#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
#pragma scheduling invalid_target
extern "C" void createHudOverlayWidgets(void) {
    betalytLayout = (void**)createSaveObject((char*)"betalyt.val");
    betalyt2Layout = (void**)createSaveObject((char*)"betalyt_2.val");
    betaresLayout = (void**)createSaveObject((char*)"betares.val");
    betares2Layout = (void**)createSaveObject((char*)"betares_2.val");
    laptitleLayout = (void**)createSaveObject((char*)"laptitle.val");

    {
        void* o0 = operatorNew(0xC, (char*)"ScoreOverlay");
        if (o0 != 0) {
            *(void**)o0 = lbl_802FDC98;
            *(void**)((u8*)o0 + 4) = RegisterTextureByName((char*)"betatex2.tex", 0);
        }
        hudOverlays[0] = o0;
    }

    {
        void* o1 = operatorNew(0x64, (char*)"OverheatOverlay");
        if (o1 != 0) *(void**)o1 = lbl_802FDC84;
        hudOverlays[1] = o1;
    }

    {
        void* o2 = operatorNew(0x38, (char*)"GradeOverlay");
        if (o2 != 0) {
            f32 initial_value = sGradePanelInitialScale;
            *(void**)o2 = overheatOverlayVTable;
            setFloatField((f32*)((u8*)o2 + 0x28), initial_value);
            setFloatField((f32*)((u8*)o2 + 0x30), sFloatHalf);
            *(void**)((u8*)o2 + 0x24) = createSoundObject((char*)"gradeup.sfx", 1);
            for (s32 i = 0; i < 8; i++) {
                *(s32*)((u8*)o2 + 4 + i * 4) = -1;
            }
        }
        hudOverlays[2] = o2;
    }

    {
        void* o3 = operatorNew(0x44, (char*)"LapTitleOverlay");
        if (o3 != 0) *(void**)o3 = lbl_802FDC5C;
        hudOverlays[3] = o3;
    }

    {
        void* o4 = operatorNew(4, (char*)"ContinueOverlay");
        if (o4 != 0) *(void**)o4 = lbl_802FDC48;
        hudOverlays[4] = o4;
    }

    {
        void* o5 = operatorNew(4, (char*)"OutOfTimeOverlay");
        if (o5 != 0) *(void**)o5 = lbl_802FDC34;
        hudOverlays[5] = o5;
    }
}
#pragma pop
#pragma scheduling invalid_target

/* CodeWarrior deleting-destructor helper: free the object when deleting, then return it. */
extern "C" s32 deleteCppObjectIfFlaggedReturnObject(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma scheduling on
/* The five layout pane containers and the six HUD overlay widgets below are the
 * globals createHudOverlayWidgets builds, named after the layout resources they hold
 * ("betalyt.val", "betares.val", etc.). */

/* HUD/race-overlay teardown: destroy the five layout pane containers and the six
 * HUD overlay widgets that createHudOverlayWidgets built, then clear their global slots. */
extern "C" void cleanupRaceOverlays(void) {
    if (laptitleLayout != 0) ((CleanupEntry*)laptitleLayout)->cleanup(1);
    laptitleLayout = 0;
    if (betaresLayout != 0) ((CleanupEntry*)betaresLayout)->cleanup(1);
    betaresLayout = 0;
    if (betares2Layout != 0) ((CleanupEntry*)betares2Layout)->cleanup(1);
    betares2Layout = 0;
    if (betalytLayout != 0) ((CleanupEntry*)betalytLayout)->cleanup(1);
    betalytLayout = 0;
    if (betalyt2Layout != 0) ((CleanupEntry*)betalyt2Layout)->cleanup(1);
    betalyt2Layout = 0;
    for (s32 i = 0; i < OVERLAY_COUNT; i++) {
        if (hudOverlays[i] != 0) ((CleanupEntry*)hudOverlays[i])->cleanup(1);
        hudOverlays[i] = 0;
    }
}
#pragma scheduling invalid_target
/* Calls virtual method 2 on each of the 6 HUD overlay objects. */
/* Fire the update (virtual slot 2) on each of the six HUD overlay widgets. */ extern "C" void resetHudPaneStates(void) {
    class HudOverlay {
    public:
        virtual void v0();
        virtual void v1();
        virtual void update();
    };
    void ***slotPtr;
    u32 panelIndex;
    slotPtr = (void ***)hudOverlays;
    panelIndex = 0;
    do {
        HudOverlay *overlay = (HudOverlay *)slotPtr[0];
        overlay->update();
        panelIndex++;
        slotPtr++;
    } while (panelIndex < 6);
}
#pragma scheduling on
/* Empty HUD-overlay hook sitting between resetHudPaneStates and
   notifyScoreOverlayUpdate; it has no callers in this build and does nothing. */
extern "C" void noopHudOverlayHook(void) {
}

/* Notifies the ScoreOverlay and GradeOverlay HUD widgets of a score/star update
   for the given player. */
/* Forward a player's score/star count to the score and grade HUD overlays so both start their update animations. */ extern "C" void notifyScoreOverlayUpdate(s32 playerIndex, s32 stars) {
    ((HudOverlayPane*)hudOverlays[OVERLAY_SCORE])->apply(playerIndex, stars);
    ((HudOverlayPane*)hudOverlays[OVERLAY_GRADE])->apply(playerIndex, stars);
}

// Invalid-target scheduling reuses r5 for the object base before passing the zero argument.
#pragma scheduling invalid_target
/* Refresh the overheat HUD overlay for the given racer (its virtual apply method). */
/* Virtual apply: refresh the overheat HUD overlay for one racer (no fade-in). */ extern "C" void applyOverheatHudOverlay(s32 playerIndex) {
    void *overlay = hudOverlays[OVERLAY_OVERHEAT];
    ((HudOverlayPane *)overlay)->apply(playerIndex, 0);
}
#pragma scheduling invalid_target
/* Refresh the lap-title HUD overlay for the given racer via its virtual apply. */
/* Virtual apply: refresh the lap-title HUD overlay for one racer (no fade-in). */ extern "C" void applyLapTitleHudOverlay(s32 playerIndex) {
    ((HudOverlayPane*)hudOverlays[OVERLAY_LAP_TITLE])->apply(playerIndex, 0);
}
#pragma scheduling on
// Invalid-target scheduling keeps the table load ahead of the literal arguments.
#pragma scheduling invalid_target
/* Show the continue-prompt HUD overlay via its virtual apply; the two arguments
 * are placeholders and are ignored by the overlay. */
/* Show the continue-prompt HUD overlay pane via its virtual apply; the two arguments are placeholders the overlay ignores. */ extern "C" void showContinueMenu(void) {
    ((HudOverlayPane *)hudOverlays[OVERLAY_CONTINUE])->apply(9, 17);
}
#pragma scheduling on
/* Update the out-of-time HUD overlay with zeroed arguments (hide/reset it). */
/* Hide/reset the out-of-time HUD overlay by applying zeroed arguments to it. */ extern "C" void hideOutOfTimeOverlay(void) {
    ((HudOverlayPane*)hudOverlays[OVERLAY_OUT_OF_TIME])->apply(0, 0);
}

extern "C" void releaseTextureRef(void*);
extern "C" int lbl_802FDC98[];
/* Destructor for CollisionSpace: restore vtable, release owned collision resource, and conditionally free storage. */
extern "C" void* __dt__14CollisionSpaceFv(void* collisionSpace, s32 shouldDelete) {
    if (collisionSpace != 0) {
        *(void**)collisionSpace = lbl_802FDC98;
        releaseTextureRef(((void**)collisionSpace)[1]);
        if (shouldDelete > 0) {
            ((s32 (*)(void*))fn_80128668)(collisionSpace);
        }
    }
    return collisionSpace;
}

extern "C" void formatGroupedInt(void *, s32, s32);
extern "C" void formatScoreText(char *, s32, s32);
extern "C" void setUiText(void *, const char *, ...);
extern "C" void drawArtPanel(void *, s32, s32);
extern "C" void hudDrawWidgetPair(void *, const char *, const char *, s32);
extern "C" s32 getGradeRank(s32);
extern "C" s32 getRankStatValue(void);
extern "C" s32 getRecordEntryCount(s32);
extern "C" s32 getDifficultySceneType(void);
extern "C" void Abend_Log(const char *, ...);
extern "C" u32 sPaneScoreName;
#pragma scheduling invalid_target
/*
 * ScoreOverlay's score update - virtual slot +0xC of the vtable lbl_802FDC98
 * that createHudOverlayWidgets builds the "ScoreOverlay" HUD widget with.  It picks the
 * betalyt layout variant GetRacerCount() asks for, selects the score art of the
 * current difficulty from the "excite_artset" set, points the star art at the
 * row the "star_color_1" pane carries, and writes value into the "score"
 * pane - together with the "score_denominator" pane while getRecordEntryCount()
 * reports one of the two plain score modes.
 */
/* Update the ScoreOverlay HUD: pick the difficulty's score art, set the star row and write the score (and denominator where shown) into the layout's panes. */ extern "C" void updateScoreOverlay(void* overlay, s32 arg1, s32 score) {
    register char *strings = hudOverlayStrings;
    register s32 colorRow;
    register s32 texHandle;
    register PaneContainer *layout;
    s32 scoreArtIdx;
    s32 difficulty;
    s32 status;
    s32 flipped;
    s32 shifted;
    s32 cleared;
    PaneData *pane;
    PaneData paneData;
    char denomText[0x14];
    char scoreText[0x14];

    if (GetRacerCount() == 2)
        layout = (PaneContainer*)betalyt2Layout;   // "betalyt_2.val"
    else
        layout = (PaneContainer*)betalytLayout;   // "betalyt.val"

    if (layout != 0) {
        difficulty = getDifficultySceneType();
        switch (difficulty) {
        case 0:
            scoreArtIdx = 0;
            break;
        case 1:
            scoreArtIdx = 2;
            break;
        case 2:
            scoreArtIdx = 4;
            break;
        default:
            Abend_Log(strings + 0x158 /* "stdoverlay: Couldn't find score art idx ..." */,
                        difficulty);
            scoreArtIdx = 0;
            break;
        }
        hudDrawWidgetPair(layout, strings + 0x1A0 /* "score_art" */,
                    strings + 0x1AC /* "excite_artset" */, scoreArtIdx);
        texHandle = *(s32 *)((u8 *)overlay + 4);
        pane = (PaneData *)layout->getPane(strings + 0x1BC /* "star_color_1" */);
        colorRow = *(volatile s32 *)((u8 *)pane + 0x18);
        drawArtPanel(layout->select(strings + 0x1CC /* "score_star_art" */),
                    colorRow, texHandle);
        getGradeRank(score);
        pane = (PaneData *)layout->getPane((const char *)&sPaneScoreName /* "score" */);
        if (pane != 0) {
            s32 tempW8;
            s32 tempW4;
            paneData.w0 = pane->w0;
            tempW4 = ((volatile PaneData *)pane)->w4;
            tempW8 = ((volatile PaneData *)pane)->w8;
            paneData.w4 = tempW4;
            paneData.w8 = tempW8;
            paneData.wc = pane->wc;
            paneData.f10 = pane->f10;
            paneData.w14 = pane->w14;
            paneData.w18 = pane->w18;
            paneData.w1c = pane->w1c;
            status = ((s32 (*)(void))getRecordEntryCount)();
            flipped = status ^ 1;
            shifted = flipped >> 1;
            flipped &= status;
            cleared = flipped;
            if (((u32)(shifted - cleared) >> 31) == 0) { /* status is 0 or 1 */
                layout->getPane(strings + 0x1DC /* "score_slash" */);
                ((void (*)(void))drawEntryText)();
                formatGroupedInt(denomText, 0x14, getRankStatValue());
                setUiText(layout, strings + 0x1E8 /* "score_denominator" */,
                             sHudPercentSFormat /* "%s" */, denomText);
            }
            formatScoreText(scoreText, 0x14, score);
            hudSetEntryText(&paneData, sHudPercentSFormat /* "%s" */, scoreText);
        }
    }
}
#pragma scheduling on

/* Frees the object via the C++ deallocator (fn_80128668, MemFreeRing mode 3) when non-null and deleteFlag is positive, then returns it */ extern "C" s32 deleteCppObjectWhenSetReturnObject(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma push
#pragma opt_propagation off
/* The overheat overlay of one player.  Its slot keeps a 0..1 level that is
   held at full while the truck is overheating (truck +0x2588) and otherwise
   falls by OVERLAY_COOL_RATE a frame, plus the truck's own warning level
   (truck +0x25A0).  While the level is above OVERLAY_SHOW_MIN the "OVERHEAT"
   text is drawn on the pane line interpolated between the "overheat_text" and
   "overheat_text_end" panes, fading in over OVERLAY_FADE_TIME seconds and
   pulsing its colour between the two panes' colours with an alpha of
   level * OVERLAY_ALPHA_MAX; otherwise a warning level above OVERLAY_WARN_MIN
   shows the "overheat_warn" pane, its colour pulsed between 0xC0FFFFFF and
   0xFFFF2020. */
/* Refresh the overheat HUD overlay for one racer: hold/cool the 0..1 level, then draw the OVERHEAT pane (or the warn pane, when warn level exceeds OVERLAY_WARN_MIN). */ extern "C" void updateOverheatOverlay(void* slots, s32 playerIndex) {
    PaneData warnData;
    PaneData textData;
    f32* slot;
    const char* strings = hudOverlayStrings;
    void* truck = getRegisteredObject(playerIndex);
    slot = (f32*)slots + playerIndex * 3;
    f32 zero;
    f32 heat;
    f32 cooled;
    heat = *(f32*)((u8*)truck + 0x2588);
    zero = OVERLAY_ZERO;
    bool active = heat > zero;
    if (active) {
        if (!((f32)fabs(slot[2] - OVERLAY_ONE) <= FLOAT_EPS)) {
            slot[1] = sOverlayTime;
        }
        slot[2] = OVERLAY_ONE;
    } else {
        f32 level = *(volatile f32 *)&slot[2];
        cooled = level - OVERLAY_COOL_RATE;
        slot[2] = cooled;
    }
    slot[3] = *(f32*)((u8*)truck + 0x25A0);
    PaneContainer* layout;
    if (GetRacerCount() == 2) {
        layout = (PaneContainer*)betalyt2Layout;   /* "betalyt_2.val" */
    } else {
        layout = (PaneContainer*)betalytLayout;   /* "betalyt.val" */
    }
    if (layout == NULL) {
        return;
    }
    if (slot[2] > OVERLAY_SHOW_MIN) {
        playerIndex = (s32)(OVERLAY_ALPHA_MAX * slot[2]);   /* the text's alpha */
        void* textPane = layout->getPane(strings + 0x1FC);      /* "overheat_text" */
        void* endPane = layout->getPane(strings + 0x20C);       /* "overheat_text_end" */
        if (textPane != NULL && endPane != NULL) {
            f32 blend = OVERLAY_ONE;
            f32 elapsed = ((sOverlayTime - slot[1]) - blend) / OVERLAY_FADE_TIME;
            blend = (blend < elapsed) ? blend : elapsed;
            blend = (blend > OVERLAY_ZERO) ? blend : OVERLAY_ZERO;
            interpolateHudEntry(&textData, textPane, endPane, OVERLAY_ZERO + blend * OVERLAY_ONE);
            f32 pulse1 = ((f32(*)(void))overlayPulse)();
            u32 textColor = (u32)lerpPackedColor(*(u32*)((u8*)textPane + 0x18), *(u32*)((u8*)endPane + 0x18), pulse1) & 0x00FFFFFF;
            textData.w18 = __rlwimi((int)textColor, playerIndex, 24, 0, 7);
            playerIndex <<= 24;
            f32 pulse2 = ((f32(*)(void))overlayPulse)();
            u32 endColor = (u32)lerpPackedColor(*(u32*)((u8*)endPane + 0x18), *(u32*)((u8*)textPane + 0x18), pulse2);
            u32 endColorRgb = __rlwinm(endColor, 0, 8, 31);
            setFontTemplateWord((int)(endColorRgb | (u32)playerIndex));
            hudSetEntryText(&textData, STR_PERCENT_S, getLocalizedText(strings + 0x220));   /* "RaceOverlay:OVERHEAT" */
            resetFontTemplateWord();
        }
    } else if (slot[3] > OVERLAY_WARN_MIN) {
        void* warnPane = layout->getPane(strings + 0x238);    /* "overheat_warn" */
        if (warnPane != NULL) {
            PaneData* src = (PaneData*)warnPane;
            warnData.w0 = src->w0;
            u32 a2;
            u32 a1;
            a1 = ((volatile PaneData *)src)->w4;
            a2 = ((volatile PaneData *)src)->w8;
            warnData.w4 = a1;
            warnData.w8 = a2;
            warnData.wc = src->wc;
            warnData.f10 = src->f10;
            warnData.w14 = src->w14;
            warnData.w18 = src->w18;
            warnData.w1c = src->w1c;
            f32 pulse = ((f32(*)(void))overlayPulse)();
            warnData.w18 = lerpPackedColor(0xC0FFFFFFU, 0xFFFF2020U, pulse);
            ((void(*)(void*))drawEntryText)(&warnData);
        }
    }
}
#pragma pop
extern "C" f32 getSinePulse(s32);
extern f32 gOverheatNotStartedTime;
#pragma scheduling off
/* Initializes eight 3-float overlay slots (indices 1-24) to (sentinel, zero, zero). */
/* Reset the eight players' overheat overlay slots (start time, level, warn level) to (-999 not-started, 0, 0). */ extern "C" void resetOverheatOverlaySlots(void* overlays) {
    f32 zeroValue;
    f32 sentinelValue;
    sentinelValue = gOverheatNotStartedTime;
    zeroValue = overlayZero;
    ((f32*)overlays)[1] = sentinelValue;
    ((f32*)overlays)[2] = zeroValue;
    ((f32*)overlays)[3] = zeroValue;
    ((f32*)overlays)[4] = sentinelValue;
    ((f32*)overlays)[5] = zeroValue;
    ((f32*)overlays)[6] = zeroValue;
    ((f32*)overlays)[7] = sentinelValue;
    ((f32*)overlays)[8] = zeroValue;
    ((f32*)overlays)[9] = zeroValue;
    ((f32*)overlays)[10] = sentinelValue;
    ((f32*)overlays)[11] = zeroValue;
    ((f32*)overlays)[12] = zeroValue;
    ((f32*)overlays)[13] = sentinelValue;
    ((f32*)overlays)[14] = zeroValue;
    ((f32*)overlays)[15] = zeroValue;
    ((f32*)overlays)[16] = sentinelValue;
    ((f32*)overlays)[17] = zeroValue;
    ((f32*)overlays)[18] = zeroValue;
    ((f32*)overlays)[19] = sentinelValue;
    ((f32*)overlays)[20] = zeroValue;
    ((f32*)overlays)[21] = zeroValue;
    ((f32*)overlays)[22] = sentinelValue;
    ((f32*)overlays)[23] = zeroValue;
    ((f32*)overlays)[24] = zeroValue;
}
#pragma scheduling on
extern char overheatOverlayVTable[];
#pragma push
#pragma scheduling invalid_target
/* Deleting destructor of the OVERHEAT HUD overlay (vtable slot +0x08): re-installs
   the base vtable overheatOverlayVTable, destroys the owned sound object at +0x24
   with delete flag 1, and frees the overlay itself when deletingFlag > 0. */ extern "C" void* destroyOverheatOverlay(void* overlay, s32 deletingFlag) {
    class Entry {
    public:
        virtual void destroy(s32);
    };
    void* soundObject;

    if (overlay != 0) {
        soundObject = *(void**)((u8*)overlay + 0x24);
        *(void**)overlay = (void*)overheatOverlayVTable;
        if (soundObject != 0) {
            if (soundObject != 0)
                ((Entry*)soundObject)->destroy(1);
        }
        if (deletingFlag > 0)
            ((s32 (*)(void*))fn_80128668)(overlay);
    }
    return overlay;
}

extern "C" s32 __AXGetStackHead(s32, s32);
extern f32 sBarScaleBase;
extern f32 sFadeHalfSpan;
extern f32 sFadeGainUpper;
extern f32 sFadeGainBase;
extern f32 sFadeGainLower;
extern u32 sPaneGradeName;
#pragma use_lmw_stmw off
#pragma processor 603
extern "C" void updatePlayerHudSlot(void *slots, s32 playerIndex, s32 slotId) {
    /* Per-player HUD slot update.  `slots` is the overlay's slot array,
     * `playerIndex` the player index (each slot is 4 floats: [0]=start time,
     * [1]=last level, [2]=progress, [3]=last warn level) and `slotId` the
     * slot's id.  Picks the betalyt layout variant, scales a "bar" pane by the
     * player's shared progress (getTimerFraction), then renders the slot's text
     * line - fading it in over the first second after the player's level
     * rose - and stores the resolved id back into the slot. */
    struct Slot { u8 pad[0x28]; f32 startTime; f32 lastLevel; f32 progress; f32 lastWarn; };
    Slot *slot = (Slot *)slots;
    PaneData barPane;
    PaneData textPane;
    register char *stringTable = hudOverlayStrings;
    register PaneContainer *layout;
    register s32 value;
    s32 pick;
    s32 fadingIn;
    PaneData *src;
    u32 a8;
    u32 a4;
    f32 base;
    f32 scaled;
    f32 scaled2;
    u32 color;
    f32 t;

    value = getGradeRank(slotId);
    if (GetRacerCount() == 2) {
        layout = (PaneContainer *)betalyt2Layout;
    } else {
        layout = (PaneContainer *)betalytLayout;
    }
    if (layout != 0) {
        hudDrawWidgetPair(layout, stringTable + 0x248, stringTable + 0x258, 0);
        if (value > 4) goto done;
        if (value < 0) goto done;
        pick = *(s32 *)((u8 *)slot + playerIndex * 4 + 4);
        if (value != pick) {
            if (value == 4) {
                slot->lastWarn = ((f32 (*)(void *))getGameElapsedSeconds)(&slot->progress);
            } else {
                slot->lastLevel = ((f32 (*)(void *))getGameElapsedSeconds)(&slot->startTime);
            }
        }
        scaled = sBarScaleBase - getTimerFraction(&slot->progress);
        src = (PaneData *)layout->getPane(stringTable + 0x26C);
        if (src != 0) {
            barPane.w0 = src->w0;
            a4 = ((volatile PaneData *)src)->w4;
            a8 = ((volatile PaneData *)src)->w8;
            barPane.w4 = a4;
            barPane.w8 = a8;
            barPane.wc = src->wc;
            base = src->f10;
            barPane.f10 = base;
            scaled2 = base * scaled;
            barPane.w14 = src->w14;
            color = src->w18;
            barPane.w18 = color;
            barPane.w1c = src->w1c;
            barPane.f10 = scaled2;
            barPane.w18 = lerpPackedColor(color & 0xFFFFFF, color, getTimerFraction(&slot->progress));
            ((void (*)(void *))drawEntryText)(&barPane);
        }
        if (value >= 0) {
            src = (PaneData *)layout->getPane((const char *)&sPaneGradeName);
            if (src != 0) {
                textPane.w0 = src->w0;
                a4 = ((volatile PaneData *)src)->w4;
                a8 = ((volatile PaneData *)src)->w8;
                textPane.w4 = a4;
                textPane.w8 = a8;
                textPane.wc = src->wc;
                textPane.f10 = src->f10;
                textPane.w14 = src->w14;
                textPane.w18 = src->w18;
                textPane.w1c = src->w1c;
                stringTable = (char *)__AXGetStackHead(value, a4);
                t = ((f32 (*)(void *))getGameElapsedSeconds)(&slot->startTime) - slot->lastLevel;
                fadingIn = 0;
                if ((t >= overlayZero) && (t < slot->startTime)) {
                    fadingIn = 1;
                }
                if (fadingIn != 0) {
                    stringTable = (char *)((s32 (*)(s32))__AXGetStackHead)(value);
                    if (getTimerFraction(&slot->startTime) > sFloatHalf) {
                        t = (getTimerFraction(&slot->startTime) - overlayOne) / sFadeHalfSpan;
                        t = (overlayOne < t) ? overlayOne : t;
                        t = (t > overlayZero) ? t : overlayZero;
                        textPane.f10 *= overlayOne + t * sFadeGainUpper;
                    } else {
                        t = (getTimerFraction(&slot->startTime) - sFloatHalf) / sFadeHalfSpan;
                        t = (overlayOne < t) ? overlayOne : t;
                        t = (t > overlayZero) ? t : overlayZero;
                        textPane.f10 *= sFadeGainBase + t * sFadeGainLower;
                    }
                } else {
                    textPane.f10 *= scaled;
                    {
                        register u32 color2 = textPane.w18;
                        textPane.w18 = lerpPackedColor(color2 & 0xFFFFFF, color2, getTimerFraction(&slot->progress));
                    }
                }
                hudSetEntryText(&textPane, stringTable);
            }
        }
    }
done:
    *(s32 *)((u8 *)slot + playerIndex * 4 + 4) = value;
}
/* Reset a HUD slot's last-level and last-warning timestamps to the not-started sentinel. */ extern "C" void resetHudSlotTimes(void* slot) {
    #define INVALID_VALUE gOverheatNotStartedTime /* -999.0f */
    /* Reset the two float fields at +0x2C and +0x34 to the invalid sentinel. */
    f32 value = INVALID_VALUE;
    *(f32*)((u8*)slot + 0x34) = value;
    *(f32*)((u8*)slot + 0x2C) = value;
    #undef INVALID_VALUE
}

/* Frees the object via the C++ deallocator (fn_80128668, MemFreeRing mode 3) when non-null and deleteFlag is positive, then returns it */ extern "C" s32 deleteCppObjectWhenFlaggedReturnObject(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

extern "C" void* getCarRecord(s32);
extern "C" f32 getGameTimeSeconds(void);
extern "C" void* getGameStateSub(void);
extern "C" void boundedSprintf(char*, s32, const char*, ...);
extern "C" s32 hudDrawFormatted(s32, s32, const char*, f64, ...);
extern "C" f32 sLapTitleFadeSeconds[]; /* the four fade thresholds in seconds: 0, 0.15, 0.65, 0.8 */
__declspec(section ".sdata") extern char sPaneNameFormat[];
__declspec(section ".sdata") extern char sPaneSideLeft[];
__declspec(section ".sdata") extern char sPaneSideRight[];
#pragma push
#pragma dont_inline off
/* The four lap-title fade thresholds (seconds) at sLapTitleFadeSeconds: the banner fades each
   band of two panes in over the interval between consecutive entries (0, 0.15, 0.65, 0.8). */
struct LapTitleThresholds {
    f32 time[4];
};
/* Copy src into a dst buffer of size bytes, truncating (and terminating) when it doesn't fit. */
static inline void copyBoundedString(char* dst, const char* src, s32 size) {
    while ((*dst++ = *src++) != 0) {
        if (--size <= 0) {
            dst[-1] = 0;
            break;
        }
    }
}
static inline f32 minFloat(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 maxFloat(f32 a, f32 b) { return a > b ? a : b; }
#pragma push
#pragma dont_inline off
/* Draws the laptitle.val lap banner: records the player's current lap and the time it was
   reached, then, while that lap's elapsed time is still under the last fade threshold,
   crossfades the widget's left and right name/time panes between the two thresholds that
   surround the elapsed time. */
extern "C" void drawLapTitle(s32 lapRecordTable, s32 player) {
    /* The per-player lap log (indexed by player): which lap was reached and when it began. */
    struct LapRecord {
        s32 pad0;
        struct Entry {
            s32 lap;   /* the lap number the player has reached */
            f32 time;  /* game time in seconds at which that lap began */
        } entries[8];
    };
    /* The banner widget: pane lookup by name (behind one virtual slot). */
    struct LapWidget {
        virtual void v0();
        virtual s32 findPane(const char* name);  /* id of the named pane, -1 if absent */
    };
    char* msgTable = hudOverlayStrings;
    void* carRecord = getCarRecord(player);
    f32 nowSeconds = getGameTimeSeconds();
    LapRecord* lapRecord = (LapRecord*)lapRecordTable;
    /* The car record's lap counter (offset 0x1C) above the logged one means a new lap just
     * began: restart this player's lap clock at the current game time. */
    if (*(s32*)((u8*)carRecord + 0x1C) > lapRecord->entries[player].lap) {
        lapRecord->entries[player].time = nowSeconds;
        lapRecord->entries[player].lap = *(s32*)((u8*)carRecord + 0x1C);
    }
    f32 elapsed = nowSeconds - lapRecord->entries[player].time;  /* how long this lap has run */
    /* Stack frame: the eight pane ids looked up by name, the fade thresholds, and the
     * scratch strings the panes get drawn with. */
    struct PaneState {
        s32 rightPaneIds[4];            /* right-hand pane id for each fade band */
        s32 leftPaneIds[4];             /* left-hand pane id for each fade band */
        LapTitleThresholds thresholds;  /* the four fade times, copied from sLapTitleFadeSeconds */
        char lapText[30];               /* the lap number, formatted for the right pane */
        u16 pad;
        char rightLabel[32];            /* localized text drawn in the right pane */
        char leftLabel[32];             /* localized text drawn in the left pane */
        char paneName[32];              /* "Left01".."Right04": the name a pane is looked up by */
    } paneState;
    LapWidget* widget = (LapWidget*)laptitleLayout;
    paneState.thresholds = *(LapTitleThresholds*)sLapTitleFadeSeconds;
    if (widget != 0 && elapsed < paneState.thresholds.time[3]) {
        /* Resolve the four panes of the left side, then the four of the right side. */
        for (s32 side = 0; side < 2; side++) {
            s32* paneIds = (side == 0) ? paneState.leftPaneIds : paneState.rightPaneIds;
            for (s32 slot = 0; slot < 4; slot++) {
                boundedSprintf(paneState.paneName, 0x20, sPaneNameFormat, (side == 0) ? sPaneSideLeft : sPaneSideRight, slot);
                paneIds[slot] = widget->findPane(paneState.paneName);
            }
        }
        void* raceState = getGameStateSub();
        s32 lap = lapRecord->entries[player].lap;
        /* The banner names the lap being driven: "Lap" plus the number while laps are left,
         * the final-lap / goal wording on the last lap, nothing on the first lap or after
         * the finish. */
        if (lap != 1 && lap <= 3) {
            s32 lapTotal = *(s32*)((u8*)raceState + 8);  /* the race's total number of laps */
            if (lap < lapTotal) {
                const char* srcText = getLocalizedText(msgTable + STR_LAP_LABEL_KEY);
                /* Bounded copies: truncate (and terminate) at the pane's 32-byte buffer. */
                {
                    s32 room = 0x20;
                    char* dstText = paneState.leftLabel;
                    while ((*dstText++ = *srcText++) != 0) {
                        if (--room <= 0) {
                            dstText[-1] = 0;
                            break;
                        }
                    }
                }
                boundedSprintf(paneState.lapText, 0x1E, msgTable + STR_LAP_COUNT_FMT, lapRecord->entries[player].lap);
                srcText = getLocalizedText(paneState.lapText);
                {
                    s32 room = 0x20;
                    char* dstText = paneState.rightLabel;
                    while ((*dstText++ = *srcText++) != 0) {
                        if (--room <= 0) {
                            dstText[-1] = 0;
                            break;
                        }
                    }
                }
            } else if (lapTotal == lap) {
                const char* srcText = getLocalizedText(msgTable + STR_FINAL_LAP_KEY);
                {
                    s32 room = 0x20;
                    char* dstText = paneState.leftLabel;
                    while ((*dstText++ = *srcText++) != 0) {
                        if (--room <= 0) {
                            dstText[-1] = 0;
                            break;
                        }
                    }
                }
                srcText = getLocalizedText(msgTable + STR_GOAL_KEY);
                {
                    s32 room = 0x20;
                    char* dstText = paneState.rightLabel;
                    while ((*dstText++ = *srcText++) != 0) {
                        if (--room <= 0) {
                            dstText[-1] = 0;
                            break;
                        }
                    }
                }
            } else if (lapTotal + 1 == lap) {
                return;
            } else {
                return;
            }
            /* Crossfade band: the threshold pair [time[band], time[band+1]] that the
             * elapsed time falls into; the two panes crossfade between those widgets. */
            s32 fadeBand = 0;
            if (elapsed < paneState.thresholds.time[1]) {
                fadeBand = 0;
            } else if (elapsed < paneState.thresholds.time[2]) {
                fadeBand = 1;
            } else if (elapsed < paneState.thresholds.time[3]) {
                fadeBand = 2;
            }
            s32 nextFadeBand = fadeBand + 1;
            f32 fadeEnd = paneState.thresholds.time[nextFadeBand];
            /* Fade position inside the band, clamped to 0..1. */
            f32 fadeFrac = (elapsed - paneState.thresholds.time[fadeBand]) / (fadeEnd - paneState.thresholds.time[fadeBand]);
            f32 one = overlayOne;
            f32 fadeT = (one < fadeFrac) ? one : fadeFrac;
            fadeT = (fadeT > overlayZero) ? fadeT : overlayZero;
            f32 fade = overlayZero + fadeT * overlayOne;
            /* Invert the font template while both panes draw their faded text. */
            setFontTemplateWord(-1);
            hudDrawFormatted(paneState.leftPaneIds[fadeBand], paneState.leftPaneIds[nextFadeBand], sHudPercentSFormat, fade, paneState.leftLabel);
            hudDrawFormatted(paneState.rightPaneIds[fadeBand], paneState.rightPaneIds[nextFadeBand], sHudPercentSFormat, fade, paneState.rightLabel);
            resetFontTemplateWord();
        }
    }
}
#pragma pop
/* Resets eight per-player overheat records (offsets 0x04..0x40) to (0, -999.0f not-started). */ extern "C" void resetOverheatRecords(void* records) {
#define INVALID_VALUE gOverheatNotStartedTime /* -999.0f */
    /* Initialize eight (int, float) pairs at offsets 0x04..0x40 to (0, -999.0f). */
    f32 notStartedTime = INVALID_VALUE;
    *(s32*)((u8*)records + 0x04) = 0;
    *(f32*)((u8*)records + 0x08) = notStartedTime;
    *(s32*)((u8*)records + 0x0C) = 0;
    *(f32*)((u8*)records + 0x10) = notStartedTime;
    *(s32*)((u8*)records + 0x14) = 0;
    *(f32*)((u8*)records + 0x18) = notStartedTime;
    *(s32*)((u8*)records + 0x1C) = 0;
    *(f32*)((u8*)records + 0x20) = notStartedTime;
    *(s32*)((u8*)records + 0x24) = 0;
    *(f32*)((u8*)records + 0x28) = notStartedTime;
    *(s32*)((u8*)records + 0x2C) = 0;
    *(f32*)((u8*)records + 0x30) = notStartedTime;
    *(s32*)((u8*)records + 0x34) = 0;
    *(f32*)((u8*)records + 0x38) = notStartedTime;
    *(s32*)((u8*)records + 0x3C) = 0;
    *(f32*)((u8*)records + 0x40) = notStartedTime;
#undef INVALID_VALUE
}

/* CodeWarrior deleting-destructor helper: free the object with MemFree when
 * deleting (flag > 0), then return the object pointer. */
/* CodeWarrior deleting-destructor helper: free the object with MemFree when the delete flag is set, then return the object pointer. */ extern "C" s32 deleteCppObjectIfFlagged(s32 object, s32 deleteFlag) {
    /* Free the object through operator delete only when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        freeCppObject();
    }
    return object;
}

extern "C" s32 GetRacerCount(void);
extern "C" char sContinuePromptKey[];
extern "C" char sTimedOutText[];
extern "C" char sDisqualifiedText[];
extern "C" void** betaresLayout;
extern "C" void** betares2Layout;
// The array label, typed virtual call, and fixed-arity cleanup call preserve the target instructions.
extern "C" void showContinuePrompt(void) {
    /* Show the race continue prompt: set the "continue_prompt" text key on the betares
     * overlay layout (the 2-player variant when two racers are active), then redraw it. */
    struct Obj { virtual void v0(); virtual void v1(void *); };
    void *promptKey = sContinuePromptKey;
    void *promptLayout;
    if (GetRacerCount() == 2) {
        promptLayout = betares2Layout;
    } else {
        promptLayout = betaresLayout;
    }
    ((Obj *)promptLayout)->v1(promptKey);
    ((void (*)(void))drawEntryText)();
}

/* Frees the object via the C++ deallocator (fn_80128668, MemFreeRing mode 3) when non-null and deleteFlag is positive, then returns it */ extern "C" s32 deleteCppObjectOnDeleteFlagReturnObject(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Show the "timed_out" and "disqualified" result panes on the active UI layout (2-player layout when two racers), redrawing the entry text after each. */
extern "C" void showTimeoutAndDisqualifiedPanes(void) {
    class ResultPane {
    public:
        virtual void v0();
        virtual void setText(void*);
    };
    void* entryText = sTimedOutText;
    void* layout;

    if (GetRacerCount() == 2)
        layout = betares2Layout;
    else
        layout = betaresLayout;
    ((ResultPane*)layout)->setText(entryText);
    ((void (*)(void))drawEntryText)();

    entryText = sDisqualifiedText;
    if (GetRacerCount() == 2)
        layout = betares2Layout;
    else
        layout = betaresLayout;
    ((ResultPane*)layout)->setText(entryText);
    ((void (*)(void))drawEntryText)();
}

