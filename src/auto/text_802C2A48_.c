// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned int sScreenWidth, sScreenHeight, gFrameBufferStride, screenWidthPx, screenHeightPx, gSelectedVideoModeId;
extern unsigned char gDefaultPixelFormat;
extern float sViewRangeZero;
extern float sViewRangeOne;
extern unsigned char lbl_8055FBA8;
void *Vid_GetVideoModeInfo(int);
void selectVideoMode(int);
void setVideoParam(int);
void initTextureState(void);
void initJointPool(void);
void DrawList_init(void);
void setModelColor(int);
unsigned char setViewRangeEnabled(int);
void initAnimBufferPool(void);

/* View scale range state block: +0 start (f32), +4 end (f32), +8 steps/rate (f32), +0xC scroll enabled (u8). */
extern unsigned char gViewScaleRange[];
void setViewScaleRange(float, float, float);
#pragma dont_inline on
/* Select a video mode: cache its id, copy the mode's width/height/pixel format into the screen globals and its scanline stride into gFrameBufferStride, then set the default viewport to 640x480. */ void selectVideoMode(int modeId) {
    /* Cache the selected video mode's dimensions/format and set the default viewport size. */
    unsigned int *modeInfo;
    gSelectedVideoModeId = modeId;
    modeInfo = Vid_GetVideoModeInfo(modeId);
    sScreenWidth = modeInfo[0];
    sScreenHeight = modeInfo[1];
    gDefaultPixelFormat = *(unsigned char *)(modeInfo + 3);
    gFrameBufferStride = (modeInfo[2] >> 3) * modeInfo[0];
    screenWidthPx = 0x280;
    screenHeightPx = 0x1E0;
}
#pragma dont_inline reset

/* Menu video-mode setup: select mode 2, apply its pixel format, reset texture state, draw color and view-range flags, and initialize the joint/drawlist subsystems. */ void InitMenuVideoMode(void) {
#define MenuVideoSelectMode selectVideoMode
#define GetVideoModeInfo Vid_GetVideoModeInfo
#define SetVideoParam setVideoParam
#define InitTextureState initTextureState
#define gMenuSceneFlag lbl_8055FBA8
#define InitSomeStateA initJointPool
#define InitSomeStateB DrawList_init
#define SetDrawColor setModelColor
#define SetViewFloats setViewScaleRange
#define gOneFloat sViewRangeOne
#define SetViewEnable setViewRangeEnabled
#define FinalizeSceneInit initAnimBufferPool
    /* Initialize menu/scene video mode 2 and reset related render/state flags. */
    MenuVideoSelectMode(2);
    SetVideoParam(*(int *)((char *)GetVideoModeInfo(2) + 0x10));
    InitTextureState();
    gMenuSceneFlag = 0;
    InitSomeStateA();
    InitSomeStateB();
    SetDrawColor(0xFF00FF00);
    SetViewFloats(sViewRangeZero, gOneFloat, sViewRangeZero);
    SetViewEnable(1);
    FinalizeSceneInit();
#undef MenuVideoSelectMode
#undef GetVideoModeInfo
#undef SetVideoParam
#undef InitTextureState
#undef gMenuSceneFlag
#undef InitSomeStateA
#undef InitSomeStateB
#undef SetDrawColor
#undef SetViewFloats
#undef gOneFloat
#undef SetViewEnable
#undef FinalizeSceneInit
}

/* Tears down the animation streaming buffers, drawlists, joint pool and texture
 * system during global shutdown (paired with the init sequence in InitMenuVideoMode). */
void shutdownDrawAndTextureState(void) {
    freeAnimBufferPool();
    DrawList_UnregisterCallbackAndShutdown();
    destroyJointPool();
    shutdownTextureState();
    gxShutdownNoop();
}

void HomeMenu_endFrame(void);
void serviceBackgroundTasks(void);
void tickFrameCounter(void);
void setVmemTrackingEnabled(int);
void endFrameFlush(void) {
#define ResetGxState HomeMenu_endFrame
#define ResumeWaitingThread serviceBackgroundTasks
#define TickFrameCounter tickFrameCounter
#define VmemHook setVmemTrackingEnabled
    /* End-of-frame flush: reset GX globals, wake a waiting thread, tick the
     * wraparound counter, then run the vmem hook. */
    ResetGxState();
    ResumeWaitingThread();
    TickFrameCounter();
    VmemHook(0);
#undef ResetGxState
#undef ResumeWaitingThread
#undef TickFrameCounter
#undef VmemHook
}

void setViewScaleRange(float startValue, float endValue, float steps) {
#define SetupFloatInterpolation setupViewRangeInterpolation
    /* Stores the view scale range (start, end, steps) and starts interpolating from start to end over that many steps when range scrolling is enabled, otherwise snapping straight to end. */
    float delta;
    double stepsDouble;
    *(float *)gViewScaleRange = startValue;
    *(float *)(gViewScaleRange + 4) = endValue;
    *(float *)(gViewScaleRange + 8) = steps;
    if (gViewScaleRange[0xC] != 0) {
        stepsDouble = steps;
        delta = stepsDouble;
    } else {
        delta = sViewRangeZero;
    }
    SetupFloatInterpolation(*(float *)gViewScaleRange, *(float *)(gViewScaleRange + 4), delta);
#undef SetupFloatInterpolation
}

/* Gets the stored view scale range values (start, end, rate). */
/* Copies the view scale range start/end/rate floats into the given outputs (NULL outputs skipped). */ void getViewScaleRange(float *outStart, float *outEnd, float *outRate) {
    if (outStart != 0) {
        *outStart = *(float *)gViewScaleRange;
    }
    if (outEnd != 0) {
        *outEnd = *(float *)(gViewScaleRange + 4);
    }
    if (outRate != 0) {
        *outRate = *(float *)(gViewScaleRange + 8);
    }
}

/* Sets the stored view-range enabled flag and reapplies the current range values, returning the previous flag. */
/* Enable or disable the view-scale range scrolling and reapply the current range: while enabled the interpolation advances at the stored step count, otherwise it snaps straight to the end value. Returns the previous enabled flag. */ unsigned char setViewRangeEnabled(int enabled) {
    unsigned char previousFlag = gViewScaleRange[0xC];
    float rangeRate;
    gViewScaleRange[0xC] = enabled;
    if ((enabled & 0xFF) != 0) {
        rangeRate = *(float *)(gViewScaleRange + 8);
    } else {
        rangeRate = sViewRangeZero;
    }
    setupViewRangeInterpolation(*(float *)gViewScaleRange, *(float *)(gViewScaleRange + 4), rangeRate);
    return previousFlag;
}

void initSplitScreenRegions(void);
void setSplitRegionCopyValue(void);
void splitRegionNoop(void);
void resetSplitRegionTable(void);
/* Thunk: initialize the split-screen view-region coefficient table for the
 * given region/player count (initSplitScreenRegions). */
/* Thunk: forwards to initSplitScreenRegions, initializing the split-screen view-region coefficient table. */ void initSplitScreenViewRegions(void) { initSplitScreenRegions(); }

/* Tail-call wrapper: forwards the region index (r3) and float value (f1) left
   by the caller to setSplitRegionCopyValue, which stores it in the texture-copy cache
   table at splitRegionTable. */
/* Tail-call wrapper forwarding the caller's region index and float value to setSplitRegionCopyValue (texture-copy cache store). */ void setSplitScreenRegionCopyValue(void) { setSplitRegionCopyValue(); }

/* No-op tail-call wrapper: forwards to the empty splitRegionNoop, so the arguments
   callers pass are ignored and nothing is changed. */
/* No-op tail-call wrapper for the split-screen view-region reset: the jump-cam transitions call it (with arguments that are ignored) but this build's splitRegionNoop does nothing. */ void splitScreenNoop(void) { splitRegionNoop(); }

/* Thunk: reset the split-screen view-region table by clearing its entry count
 * (resetSplitRegionTable). */
/* Thunk: clear the split-screen view-region table (resetSplitRegionTable zeroes the region count). */ void clearSplitScreenViewRegions(void) { resetSplitRegionTable(); }
