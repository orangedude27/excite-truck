// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int getEventContestEntry();
extern float getMusicVolumeSetting(void);
extern void runDescriptorUiFlow(int *, int, int, int, int, int, int, int);

extern char lbl_80342DC8[];
extern int sDescriptorStateWords[];
#pragma scheduling 603
#pragma opt_propagation off
#pragma opt_dead_assignments on
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" char lbl_80342DB8[];
extern "C" void showContestEntryScreen(int arg0, int arg1, int arg2) {
#define kskLayoutName lbl_80342DB8   /* "loadksk_gc.lyt" */
#define textElementVtable lbl_80342DC8
#define gStateWords sDescriptorStateWords
    /* Show the contest-entry screen: build a type-5 text element (vtable at 0,
     * contest entry at +0x18, arg2 at +0x1C, 1000 ms duration at +0x24, current
     * music volume at +0x28), append the five gStateWords, and run the
     * "loadksk_gc.lyt" descriptor UI flow with it. */
    struct TextObj {
        void *vt;
        int pad[4];
        int pad14;
        int contestEntry;
        int param;
        int pad20;
        int durationMs;
        float musicVolume;
    };
    struct MenuEntry {
        void *label;
        int type;
        void *value;
        int flags;
        int id;
    };
    struct MenuHeader {
        void *layout;
        struct MenuEntry *entries;
        int a;
        int b;
        int c;
    };
    struct TextObj text;
    void *tp;
    text.contestEntry = getEventContestEntry();
    text.pad14 = 0;
    text.vt = textElementVtable;
    tp = &text;
    text.param = arg2;
    text.pad20 = 0;
    text.durationMs = 1000;
    text.musicVolume = getMusicVolumeSetting();

    struct MenuEntry items[2];
    items[0].type = 5;
    items[0].label = 0;
    items[0].value = tp;
    items[0].flags = 0;
    items[0].id = 0;
    items[1] = *(struct MenuEntry *)gStateWords;

    struct MenuHeader menu = { kskLayoutName, items, 0, 0, 0 };
    ((void (*)(void *, int, int, int))runDescriptorUiFlow)(&menu, -999, -999, 1);
#undef gStateWords
#undef textElementVtable
#undef kskLayoutName
}
#pragma cplusplus off

/* Deleting-destructor helper: free obj via the ring allocator when it is non-null and deleteIt is set, then return it. */ int safeDeleteObject6(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Sets up a display-list context, initializes and draws it with opaque black, then tears it down. */
/* Build a display-list context with the default view matrix, draw an opaque black fullscreen quad on it, then finalize and tear it down. */ void drawBlackScreenContext(void) {
    char displayListBuffer[56];

    __AXDSPInitCallback_800216B8();
    initDefaultViewMatrix(displayListBuffer);
    beginUIFrame(displayListBuffer);
    drawFullscreenQuad(0xFF000000);
    redrawLoadingTextOverlay();
    finalizeRenderShutdown();
    noopTipsOverlayDspCleanup();
}

/* Load race.res and cache timing/state on the arg object. */
/* Wait for race.res to finish loading, set up the tips overlay from the text object's contest entry (+0x18) and difficulty param (+0x1C), then record the overlay start time (ms) at +0x20. */ void loadRaceResAndStartTipsOverlay(void *textObj) {
    extern int sRaceResName[];
#define raceResName sRaceResName
    WaitForNamedResource(&raceResName);
    setupTipsOverlay(*(int *)((char *)textObj + 0x18), *(int *)((char *)textObj + 0x1C));
    *(int *)((char *)textObj + 0x20) = KERNEL_GetTimeMs();
#undef raceResName
}

extern int sRaceResName[];
__declspec(section ".sdata") extern float sFadeOne;
__declspec(section ".sdata") extern float sFadeZero;
__declspec(section ".sdata") extern double lbl_805637F8;

/* Start a race music fade: hide the tips/results overlay, clear the music-play flag and set player music volume to the state's start value. */ void startRaceMusicFade(void *state) {
#define HideOverlay hideTipsResultsOverlay
#define ClearMusicPlayFlag stopMusic
#define SetPlayerMusicVolume setMusicVolumeSetting
    /* Start a race music fade: hide the tips/results overlay, clear the
     * "music: play!" flag and set player music volume to the state's start value. */
    HideOverlay();
    ClearMusicPlayFlag();
    SetPlayerMusicVolume(*(float *)((char *)state + 0x28));
#undef SetPlayerMusicVolume
#undef ClearMusicPlayFlag
#undef HideOverlay
}

#pragma scheduling invalid_target
/* Advance the race music fade-out: scale the start volume (+0x28) by a linear factor falling from 1 to 0 over the duration (+0x24, started at +0x20), set the player music volume, and request the finished fade once time is up unless the Home menu is open. */ void updateRaceMusicFade(void *fade) {
    /* Advance a race music fade-out: +0x20 is the fade start time (ms), +0x24
     * its duration, +0x28 the starting volume. Scale that volume by a linear
     * factor falling from 1 to 0 over the duration, set the player music volume,
     * and mark the fade finished (result 0) once time is up, unless the Home menu
     * is open. */
    float fadeFactor;
    int elapsedMs;
    float blend;
    elapsedMs = KERNEL_GetTimeMs() - *(int *)((char *)fade + 0x20);
    blend = sFadeZero;
    fadeFactor = sFadeOne - ((float)elapsedMs / (float)*(int *)((char *)fade + 0x24));
    blend = blend > fadeFactor ? blend : fadeFactor;
    setMusicVolumeSetting(*(float *)((char *)fade + 0x28) * blend);
    if (elapsedMs > *(int *)((char *)fade + 0x24) && HomeMenu_isActive() == 0) {
        requestFadeResult(fade, 0);
    }
}
/* Redraw the tips overlay, then draw a black full-screen quad whose alpha ramps from opaque down to clear over (duration - 50) ms, revealing the scene. +0x20 is the fade start time and +0x24 the duration, both in ms. */ void drawFadeInOverlay(void *fade) {
    /* Redraw the tips overlay, then draw a black full-screen quad whose alpha
     * ramps from opaque down to clear over (duration - 50) ms, revealing the
     * scene. +0x20 is the fade start time and +0x24 the duration, both in ms. */
    int elapsedMs;
    int scaled;
    int alpha;
    unsigned char result;
    redrawTipsLoadingOverlay();
    elapsedMs = KERNEL_GetTimeMs() - *(int *)((char *)fade + 0x20);
    scaled = (elapsedMs << 8) - elapsedMs;
    alpha = 0xFF - scaled / (*(int *)((char *)fade + 0x24) - 0x32);
    result = alpha & ((-alpha & ~alpha) >> 31);
    if (result != 0) drawFullscreenQuad(result << 24);
}

