// homebutton2 — home button channel 2 resources ("homeButton2/%s").
// Recovered TU window 0x802EC4BC..0x802ECCDC (see docs/attribution_analysis.md).
// Static-init thunk registerStaticDtorRecord805600D8 (+ .ctors slot 0x802ED628) remains in
// auto/text_802ECCDC_.c pending a promotion pass.
#include "types.h"
#include "revolution/OS/OSFastCast.h"
#include "revolution/SC/scapi.h"
#include "revolution/GX/GXTypes.h"
#include "revolution/MTX/mtxtypes.h"

extern char HomeMenu_active;
extern u8 gHomeMenuMode;
extern s8 HomeMenu_requestPending;
extern u8 gHandoverRequested;
extern u8 gHandoverRunning;
/* The renderer of src/game/gx.c and src/game/drgc_surf.c, used by the handover
 * loop below to keep the screen covered while the Home Menu starts up. */
s32 soundRunPendingRequest(void);                      /* runs a pending sound request; 1 when it did work */
void HomeMenu_beginFrame(void);                     /* opens a frame: resets the GX state, sets the FIFO break point */
void HomeMenu_setFade(s32 color, s32 on);        /* fade colour (aRGB) and whether to fade with it */
void drawFifoTriangles(s32, s32, s32, s32);       /* indexed triangles straight into the GX FIFO */
void HomeMenu_drawUIAndFlush(void);                     /* draws the home-button UI, flushes the FIFO and waits for the GPU */
void HomeMenu_endFrame(void);                     /* closes the frame: clears the FIFO state */
void PumpSystemTasks(void);
  extern s32 ConfigGetAspectRatio(void);
  extern char gHomeBtn2Resources[];
  extern char gHomeBtn2Strings[];
  extern void *jumptable_8034EA80[];
  void boundedSprintf(void *, s32, void *, s32);
  s32 FileLookup(void *);
  void Abend_Panic(void *, void *);
  s32 getFileSize(s32);
  void setHeapPendingSize(s32);
  s32 operatorNewArray(s32, void *);
  void readFileOrPanic(s32, s32, s32);
  void closeFileHandle(s32 *);
/* Return true when the console's configured aspect ratio is 16:9 (widescreen). */
s32 HomeMenu_isWidescreen(void) {
    return ConfigGetAspectRatio() == SC_ASPECT_WIDE;
}
  
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/* Load the archive file "homeButton2/&lt;name&gt;" into a fresh 0x20-tagged heap block and return it, panicking when it cannot be opened or read. */ s32 loadHomeBtn2File(s32 name) {
    char pathBuf[0x40];
    s32 fileId;
    s32 fileSize;
    s32 buffer;
    ((void (*)(void *, s32, void *, ...))boundedSprintf)(pathBuf, 0x40, "homeButton2/%s", name);
    fileId = FileLookup(pathBuf);
    if (fileId == -1)
        ((void (*)(void *, ...))Abend_Panic)("homebtn: can't open %s", pathBuf);
    fileSize = getFileSize(fileId);
    setHeapPendingSize(0x20);
    buffer = operatorNewArray(fileSize, "homeFile");
    readFileOrPanic(fileId, buffer, fileSize);
    closeFileHandle(&fileId);
    return buffer;
}
#pragma pop
#pragma dont_inline reset
extern s32 gWpadInfo[];
extern s32 gHomeBtn2UiBuffer, gHomeBtn2UiRes;
extern u8 gHomeBtn2Ready;
extern u8 lbl_8055D2F0;
extern f32 lbl_805651E0, lbl_805651E4, lbl_805651E8, lbl_805651EC;
extern u8 SCGetLanguage(void);
extern void selectHeapRing(void);
extern void initHomeButton(void *);
extern void *memset(void *, int, unsigned int);
#pragma scheduling on
  extern char gHomeBtn2Resources[];
  extern char gHomeBtn2Strings[];
  extern void *jumptable_8034EA80[];
extern void boundedSprintf(void *, s32, void *, s32);
extern s32 FileLookup(void *);
extern void Abend_Panic(void *, void *);
extern s32 getFileSize(s32);
extern void setHeapPendingSize(s32);
extern s32 operatorNewArray(s32, void *);
extern void readFileOrPanic(s32, s32, s32);
extern void closeFileHandle(s32 *);
#pragma scheduling invalid_target
#pragma dont_inline on
/* Return the localized homeBtn_*.arc filename for the console language, resetting out-of-range values to Japanese. */
void *getHomeBtnArchiveName(void) {
    s32 language = *(s32 *)(gHomeBtn2Resources + 0x1c);
    char *strBase = gHomeBtn2Strings;
    switch (language) {
    default:
        *(s32 *)(gHomeBtn2Resources + 0x1c) = 0;
    case 0: return strBase + 0x34; /* "homeBtn.arc" */
    case 1: return strBase + 0x40; /* "homeBtn_ENG.arc" */
    case 2: return strBase + 0x50; /* "homeBtn_GER.arc" */
    case 3: return strBase + 0x60; /* "homeBtn_FRA.arc" */
    case 4: return strBase + 0x70; /* "homeBtn_SPA.arc" */
    case 5: return strBase + 0x80; /* "homeBtn_ITA.arc" */
    case 6: return strBase + 0x90; /* "homeBtn_NED.arc" */
    }
}
#pragma dont_inline off

#pragma scheduling invalid_target
/* Initializes home-button channel 2: clears the menu flags, sets up fast casts and WPAD info, loads the language archive and UI resources, then marks the module ready. */
void initHomeButtonChannel2(void) {
    char *const strBase = gHomeBtn2Strings;
    s32 zero = 0;
    s32 *wpadConfig;
    char *resources;
    void *buffer;
    char *file04Path = strBase + 0x100;
    char *file08Path = strBase + 0x110;
    char *file0CPath = strBase + 0x11C;
    char *uiBufferName = strBase + 0x128;
    char *uiResPath = strBase + 0x134;

    gHomeMenuMode = zero;
    HomeMenu_requestPending = zero;
    OSInitFastCast();

    wpadConfig = gWpadInfo;
    wpadConfig[3] = zero;
    ((f32 *)wpadConfig)[1] = lbl_805651E0;
    ((f32 *)wpadConfig)[2] = lbl_805651E0;
    ((f32 *)wpadConfig)[5] = lbl_805651E0;
    ((f32 *)wpadConfig)[6] = lbl_805651E0;
    wpadConfig[7] = zero;
    ((f32 *)wpadConfig)[9] = lbl_805651E0;
    ((f32 *)wpadConfig)[10] = lbl_805651E0;
    wpadConfig[11] = zero;
    ((f32 *)wpadConfig)[13] = lbl_805651E0;
    ((f32 *)wpadConfig)[14] = lbl_805651E0;
    wpadConfig[15] = zero;
    setHeapPendingSize(0x20);

    resources = gHomeBtn2Resources;
    buffer = (void *)operatorNewArray(0x80000, (void *)&lbl_8055D2F0);
    *(void **)(resources + 0x10) = buffer;
    memset(buffer, 0, 0x80000);
    *(s32 *)(resources + 0x24) = 0x80000;
    *(s32 *)(resources + 0x1C) = SCGetLanguage();
    *(s32 *)(resources + 0x00) = loadHomeBtn2File((s32)getHomeBtnArchiveName());
    *(s32 *)(resources + 0x04) = loadHomeBtn2File((s32)file04Path);
    *(s32 *)(resources + 0x08) = loadHomeBtn2File((s32)file08Path);
    *(s32 *)(resources + 0x0C) = loadHomeBtn2File((s32)file0CPath);
    *(s32 *)(resources + 0x14) = zero;
    *(s32 *)(resources + 0x18) = zero;
    *(s32 *)(resources + 0x20) = zero;
    ((f32 *)resources)[0x2C / 4] = lbl_805651E4;
    ((f32 *)resources)[0x30 / 4] = lbl_805651E8;
    ((f32 *)resources)[0x28 / 4] = lbl_805651EC;
    setHeapPendingSize(0x20);
    selectHeapRing();

    buffer = (void *)operatorNewArray(0x19000, uiBufferName);
    gHomeBtn2UiBuffer = (s32)buffer;
    memset(buffer, zero, 0x19000);
    gHomeBtn2UiRes = loadHomeBtn2File((s32)uiResPath);
    initHomeButton(resources);
    gHomeBtn2Ready = 1;
}
#pragma scheduling on
extern void shutdownHomeButtonController(void);
extern void freeNewArrayBlock(s32);
extern char gHomeBtn2UnremovedMsg[];
extern char gHomeBtn2Callbacks[];
extern s32 gHomeBtn2UiBuffer;
extern s32 gHomeBtn2UiRes;
extern u8 gHomeBtn2Ready;
extern s32 gWpadInfo[];
extern f32 lbl_805651E0, lbl_805651E4, lbl_805651E8, lbl_805651EC;
extern u8 SCGetLanguage(void);
extern void selectHeapRing(void);
extern void initHomeButton(void *);
extern void *memset(void *, int, unsigned int);

/* Home-button channel 2's resource block at gHomeBtn2Resources: initHomeButtonChannel2() fills it
 * in at start-up and shutdownHomeButtonChannel2() releases it at shutdown.  The handles are
 * what loadHomeBtn2File() returns for the names after this file's string block. */
struct HomeBtn2Resources {
    s32 homeBtnArc;   /* 0x00: the per-language homeBtn_*.arc file */
    s32 file04;       /* 0x04: file opened from base + 0x100 */
    s32 file08;       /* 0x08: file opened from base + 0x110 */
    s32 file0C;       /* 0x0C: file opened from base + 0x11C */
    void *archive;    /* 0x10: 0x80000-byte buffer the archive loads into */
    s32 field14;      /* 0x14 */
    s32 field18;      /* 0x18 */
    s32 language;     /* 0x1C: SCGetLanguage() */
    s32 field20;      /* 0x20 */
    s32 archiveSize;  /* 0x24: 0x80000 */
};

/* The home-button callbacks registered by the game (gHomeBtn2Callbacks); a slot still
 * set when the kernel shuts the module down is fatal. */
#define HOMEBTN2_CALLBACK_COUNT 8
#define HOMEBTN2_UNREMOVED_MSG (gHomeBtn2UnremovedMsg) /* "homebtn: callback %p never removed" */

#pragma scheduling invalid_target
/* Home-button channel 2 shutdown, the mirror of initHomeButtonChannel2(): clears the
 * "ready" flag, tears down the home-button driver's heap, panics on every
 * callback the game left registered, then frees the archive buffer, the four
 * opened files and the two home-button UI resources. */
/* Frees home-button channel 2's resources at shutdown, panicking on any callback the game left registered. */ void shutdownHomeButtonChannel2(void) {
    s32 *callback;
    s32 i;
    struct HomeBtn2Resources *res;

    gHomeBtn2Ready = 0;
    shutdownHomeButtonController();

    callback = (s32 *)gHomeBtn2Callbacks;
    i = 0;
    do {
        if (*callback != 0)
            ((void (*)(void *, ...))Abend_Panic)(HOMEBTN2_UNREMOVED_MSG, (void *)*callback);
        ++i;
        ++callback;
    } while (i < HOMEBTN2_CALLBACK_COUNT);

    res = (struct HomeBtn2Resources *)&gHomeBtn2Resources;
    freeNewArrayBlock((s32)res->archive);
    freeNewArrayBlock(*(s32 *)gHomeBtn2Resources);
    if (*(s32 *)(gHomeBtn2Resources + 4) != 0)
        freeNewArrayBlock(*(s32 *)(gHomeBtn2Resources + 4));
    freeNewArrayBlock(*(s32 *)(gHomeBtn2Resources + 8));
    freeNewArrayBlock(*(s32 *)(gHomeBtn2Resources + 12));
    if (gHomeBtn2UiBuffer != 0)
        freeNewArrayBlock(gHomeBtn2UiBuffer);
    if (gHomeBtn2UiRes != 0)
        freeNewArrayBlock(gHomeBtn2UiRes);
}
#pragma scheduling on
#pragma small_data on
extern char gStatusNormal;
#pragma small_data off
extern void WPADControlMotor(s32, s32);
extern void setupHomeButtonManager(void);
extern s32 updateHomeButtonManager(void *);
extern s32 HomeButton_getResult(void);
extern s32 homeButtonGetStatusByte(void);
extern void homeButtonApplyLayoutScale(void);
extern void HBMBase_setupMemorySoundArchive(s32, s32, s32);
extern void homeButtonShutdownAndFreeHeap(void);
extern void HomeButton_updateSound(void);
extern s32 isDvdDriveActive(void);
extern void KERNEL_GetTimeMs(void);
extern void KERNEL_Reset(s32);
extern void Abend_Log(const char *, ...);
extern void spuSpeakerApplyConfiguredVolumes(void);
extern void RjoyUpdateMotorEnabled(void);
extern s32 RjoyGetKpadStatus(s32);
extern void ConfigCacheWpadSettings(void);
extern s32 gWpadInfo[];
/* Process a pending Home-button menu request. Before the menu can open, silence
 * every Wiimote's rumble and back up the UI buffer; then snapshot the four
 * controllers' KPAD status, report the result, and hand the console back to the
 * kernel reset path once the menu is done. */
void HomeMenu_processRequest(void) {
    register char *menuStrings = gHomeBtn2Strings;
    const char *statusText;
    char *logFormat;
    register s32 *wpadInfoOut;
    register u32 isNormalBoot;
    s32 channel;
    s32 i;

    if ((u8)gHomeBtn2Ready == 0) return;
    if ((u8)HomeMenu_requestPending != 0) {
        HomeMenu_requestPending = 0;
        if (isDvdDriveActive() == 0) {
            logFormat = menuStrings + 0x16C;
            statusText = &gStatusNormal;
            isNormalBoot = (u32)__cntlzw((u32)gHomeMenuMode);
            isNormalBoot >>= 5;
            gHandoverRequested = isNormalBoot;
            if (isNormalBoot != 0) statusText = menuStrings + 0x198;
            Abend_Log(logFormat, statusText);
            HomeMenu_active = 1;
            for (channel = 0; channel < 4; channel++) WPADControlMotor(channel, 0);
            HBMBase_setupMemorySoundArchive(gHomeBtn2UiRes, gHomeBtn2UiBuffer, 0x19000);
            setupHomeButtonManager();
            HomeMenu_isWidescreen();
            homeButtonApplyLayoutScale();
        }
    }
    KERNEL_GetTimeMs();
    if ((u8)HomeMenu_active == 0) return;
    wpadInfoOut = gWpadInfo;
    for (i = 0; i < 4; i++) {
        *wpadInfoOut = RjoyGetKpadStatus(i);
        wpadInfoOut += 4;
    }
    if (updateHomeButtonManager(gWpadInfo) >= 0) {
        ConfigCacheWpadSettings();
        RjoyUpdateMotorEnabled();
        spuSpeakerApplyConfiguredVolumes();
        Abend_Log(menuStrings + 0x1A4);
        Abend_Log(menuStrings + 0x1C0, HomeButton_getResult());
        Abend_Log(menuStrings + 0x1D0, homeButtonGetStatusByte());
        switch (HomeButton_getResult()) {
        case 1:
            Abend_Log(menuStrings + 0x1E0);
            KERNEL_Reset(1);
            break;
        case 2:
            Abend_Log(menuStrings + 0x200);
            KERNEL_Reset(0);
            break;
        }
        homeButtonShutdownAndFreeHeap();
        *(volatile u8 *)&HomeMenu_active = 0;
    }
    if (*(volatile u8 *)&HomeMenu_active != 0) HomeButton_updateSound();
}

extern void *getCurrentRenderMode(void);
extern void GXClearVtxDesc(void);
extern void GXSetVtxAttrFmt(int, int, int, int, int);
extern void GXSetVtxDesc(int, int);
extern void GXSetViewport(float, float, float, float, float, float);
extern void GXSetScissor(unsigned int, unsigned int, unsigned int, unsigned int);
extern void GXSetNumChans(int);
extern void GXSetNumTexGens(int);
extern void GXSetNumTevStages(int);
extern void GXSetTevOrder(int, int, int, int);
extern void GXSetTevOp(int, int);
extern void GXSetBlendMode(int, int, int, int);
extern void GXSetZMode(int, int, int);
extern void GXSetCurrentMtx(int);
extern void C_MTXOrtho(void *, float, float, float, float, float, float);
extern void GXSetProjection(void *, int);
extern void drawHomeButtonOverlay(void);
extern void gxInitRenderState(void);
extern s32 HomeMenu_isWidescreen(void);
extern float lbl_805651E0, lbl_805651E8, lbl_805651F0, lbl_805651F4;
extern float lbl_805651F8, lbl_805651FC, lbl_80565200, lbl_80565204, lbl_80565208;
#pragma dont_inline on
/* Set up GX for the Home menu's 2D overlay while the menu is active: viewport
 * and scissor from the current render dimensions, simple TEV/Z/blend state, and
 * an orthographic projection whose horizontal extent follows the console aspect
 * ratio.  Draw the home-button UI quad and reinitialize the render state. */
void HomeMenu_setupGXForOverlay(void) {
#define gHomeMenuActive HomeMenu_active
#define gViewportOrigin lbl_805651E0
#define gViewportFar lbl_805651E8
#define gOrthoTop lbl_805651F0
#define gOrthoBottom lbl_805651F4
#define gOrthoLeftWide lbl_805651F8
#define gOrthoRightWide lbl_805651FC
#define gOrthoLeft4x3 lbl_80565204
#define gOrthoRight4x3 lbl_80565208
#define gOrthoNear lbl_805651E0
#define gOrthoFar lbl_80565200
    u8 projection[0x40];
    u16 *renderDims;
    float viewportOrigin;
    if ((u8)gHomeMenuActive != 0) {
        GXClearVtxDesc();
        GXSetVtxAttrFmt(4, 9, 0, 4, 0);
        GXSetVtxAttrFmt(4, 0xB, 0, 1, 0);
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        renderDims = getCurrentRenderMode();
        viewportOrigin = gViewportOrigin;
        GXSetViewport(viewportOrigin, viewportOrigin, (float)renderDims[2], (float)renderDims[3], viewportOrigin, gViewportFar);
        GXSetScissor(0, 0, renderDims[2], renderDims[3]);
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
        GXSetBlendMode(0, 0, 0, 0);
        GXSetZMode(1, 3, 1);
        GXSetCurrentMtx(3);
        if (HomeMenu_isWidescreen() != 0)
            C_MTXOrtho(projection, gOrthoTop, gOrthoBottom, gOrthoLeftWide, gOrthoRightWide, gOrthoNear, gOrthoFar);
        else
            C_MTXOrtho(projection, gOrthoTop, gOrthoBottom, gOrthoLeft4x3, gOrthoRight4x3, gOrthoNear, gOrthoFar);
        GXSetProjection(projection, 1);
        if ((u8)gHomeMenuActive != 0) drawHomeButtonOverlay();
        gxInitRenderState();
    }
#undef gOrthoFar
#undef gOrthoNear
#undef gOrthoRight4x3
#undef gOrthoLeft4x3
#undef gOrthoRightWide
#undef gOrthoLeftWide
#undef gOrthoBottom
#undef gOrthoTop
#undef gViewportFar
#undef gViewportOrigin
#undef gHomeMenuActive
}
#pragma dont_inline off
void HomeMenu_request(void) {
    /* Request the home-button menu: raise the pending-request flag only when the
     * menu isn't already active (the per-frame process loop honours it later). */
    if ((u8)HomeMenu_active == 0) {
        HomeMenu_requestPending = 1;
    }
}

/* Return HomeMenu_active, the flag raised by HomeMenu_processRequest while the Wii Home menu is open; callers use it to suppress gameplay and input handling. */ char HomeMenu_isActive(void) {
    /* Returns HomeMenu_active (gHomeMenuActive), the flag raised by HomeMenu_processRequest
     * while the Wii Home menu is open; callers use it to suppress gameplay and
     * input handling. */
    return HomeMenu_active;
}

/* Set the home-menu mode flag; zero selects the normal shutdown message. */ void HomeMenu_setMode(u8 mode) {
    /* Set the home-menu mode flag; zero selects the normal shutdown message. */
    gHomeMenuMode = mode;
}

#pragma dont_inline on
/* Paint one frame of the black screen shown while the Home Menu handover runs
 * (HomeMenu_drainHandover repeats it), skipping frames spent on a pending sound
 * request: open the frame, fade the screen to opaque black, submit no triangles,
 * draw the home-button UI and flush the FIFO, then close the frame. */
void HomeMenu_drawBlackFrame(void) {
#define FADE_BLACK 0xFF000000 /* aRGB: opaque black */
    if (soundRunPendingRequest() == 0) {
        HomeMenu_beginFrame();
        HomeMenu_setFade(FADE_BLACK, 1);
        drawFifoTriangles(0, 0, 0, 0);
        HomeMenu_drawUIAndFlush();
        HomeMenu_endFrame();
    }
#undef FADE_BLACK
}
/* Drain the Home-button handover: when one was requested, paint a black frame
 * and service the periodic callback each frame while the Home Menu is active,
 * then paint one final frame and clear the request. A guard prevents reentry. */
void HomeMenu_drainHandover(void) {
    u8 wasRequested;

    if (gHandoverRunning != 0) {
        return;
    }
    wasRequested = gHandoverRequested;
    gHandoverRunning = 1;
    if (wasRequested != 0) {
        while ((u8)HomeMenu_active != 0) {
            HomeMenu_drawBlackFrame();
            PumpSystemTasks();
        }
        HomeMenu_drawBlackFrame();
        gHandoverRequested = 0;
    }
    gHandoverRunning = 0;
}

#pragma dont_inline off
