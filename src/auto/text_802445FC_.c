// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int getEventContestEntry();
extern float getMusicVolumeSetting(void);
extern void runDescriptorUiFlow(int *, int, int, int, int, int, int, int);
extern int lbl_802FA320[];
extern char lbl_80342DC8[];
extern int lbl_80498860[];
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
void fn_802445FC(int arg0, int arg1, int arg2) {
    int text[11];
    int item[10];
    int menu[6];
    int *ctx;
    register int *vp;
    int v0, v1, v2, v3, v4;
    register int five;
    register int s0, s1, s2;
    int s3, s4;

    text[6] = getEventContestEntry();
    text[0] = (int)lbl_80342DC8;
    ctx = text;
    text[5] = 0;
    text[7] = arg2;
    text[8] = 0;
    text[9] = 1000;
    *(float *)&text[10] = getMusicVolumeSetting();

    vp = lbl_802FA320;
    v1 = vp[1];
    v0 = vp[0];
    v2 = vp[2];
    v3 = vp[3];
    v4 = vp[4];

    s0 = lbl_80498860[0];
    s1 = lbl_80498860[1];
    s2 = lbl_80498860[2];
    s3 = lbl_80498860[3];
    s4 = lbl_80498860[4];

    *(volatile int *)&menu[1] = v1;
    five = 5;
    item[1] = five;
    item[0] = 0;
    item[2] = (int)ctx;
    item[3] = 0;
    item[4] = 0;
    item[5] = s0;
    item[6] = s1;
    item[7] = s2;
    item[8] = s3;
    item[9] = s4;
    menu[0] = v0;
    menu[2] = v2;
    menu[3] = v3;
    menu[4] = v4;
    menu[1] = (int)item;
    ((void (*)(int *, int, int, int))runDescriptorUiFlow)(menu, -999, -999, 1);
}
#pragma pop
#pragma scheduling on
#pragma opt_propagation reset
#pragma opt_dead_assignments reset

int fn_802446F8(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Sets up a display-list context, initializes and draws it with opaque black, then tears it down. */
void fn_80244738(void) {
    char displayListBuffer[56];

    __AXDSPInitCallback_800216B8();
    fn_80230B5C(displayListBuffer);
    beginUIFrame(displayListBuffer);
    drawFullscreenQuad(0xFF000000);
    fn_800216C8();
    fn_80230B38();
    fn_800216C4();
}

/* Load race.res and cache timing/state on the arg object. */
void fn_8024477C(void *arg0) {
    extern int lbl_80342E28[];
#define raceResName lbl_80342E28
    WaitForNamedResource(&raceResName);
    setupTipsOverlay(*(int *)((char *)arg0 + 0x18), *(int *)((char *)arg0 + 0x1C));
    *(int *)((char *)arg0 + 0x20) = KERNEL_GetTimeMs();
#undef raceResName
}

extern int lbl_80342E28[];
__declspec(section ".sdata") extern float sFadeOne;
__declspec(section ".sdata") extern float sFadeZero;
__declspec(section ".sdata") extern double lbl_805637F8;

void fn_802447C4(void *fadeState) {
#define HideOverlay fn_8002167C
#define ClearMusicPlayFlag stopMusic
#define SetPlayerMusicVolume setMusicVolumeSetting
    /* Start a race music fade: hide the tips/results overlay, clear the
     * "music: play!" flag and set player music volume to the state's start value. */
    HideOverlay();
    ClearMusicPlayFlag();
    SetPlayerMusicVolume(*(float *)((char *)fadeState + 0x28));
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
    fn_80021680();
    elapsedMs = KERNEL_GetTimeMs() - *(int *)((char *)fade + 0x20);
    scaled = (elapsedMs << 8) - elapsedMs;
    alpha = 0xFF - scaled / (*(int *)((char *)fade + 0x24) - 0x32);
    result = alpha & ((-alpha & ~alpha) >> 31);
    if (result != 0) drawFullscreenQuad(result << 24);
}

