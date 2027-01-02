// gx — gx draw core ("gx: unhandled draw sync token", screenshots, visibility).
// Recovered TU window 0x802CE9FC..0x802D3ED4+thunk (see docs/attribution_analysis.md).
// Static-init thunk staticInitRenderState (+ .ctors slot 0x802ED5C0) remains in
// auto/text_802D3ED4_.c pending a promotion pass.
#include <revolution/GX/GXTypes.h>
#include "revolution/GX/GXHardware.h"
typedef int M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((char *)(expr) + (offset)))
extern void GXLoadTexObj(void *, int);

#pragma dont_inline gxApplyPendingViewport
#pragma dont_inline gxMarkAllStateDirty
#pragma dont_inline gxEnablePerformanceMetrics
#pragma dont_inline gxResetAlphaCompare
extern char sGxDiskPoweredDownMsg[];
extern void DCInvalidateRange(void *, unsigned long);
extern void *memcpy(void *, const void *, unsigned long);
extern unsigned long lbl_8055FD44;
extern int gViFrameCount;
extern unsigned char gFadeMode;
#pragma dont_inline gxLoadLightPosMtx
#pragma dont_inline GXReinit
#pragma dont_inline gxLoadTexMtx1
extern int gXfbBlock[];
#pragma small_data off
extern __declspec(section ".data") unsigned int gGxScreenTexBuffer;
#pragma small_data on
extern void OSReport(const char *, ...);
extern int DCFlushRange(void *, unsigned long);
extern void GXDisableBreakPt(void);
extern void gxReportGPStatus(void);
extern void drRunDeferredSurfTransforms(void);
extern unsigned char gScreenCaptureBuf[];
extern unsigned char sXfbMemTag;
extern void *gCurrentRenderMode;
extern void *operatorNewArray(void *, void *);
extern void *memset(void *, int, unsigned long);
extern int lbl_804C5650[];
extern int lbl_804CA2D8[];
extern int transformPoint(void *, void *, void *);
extern int mat33Mul(void *, void *, void *);
extern int transformToGXPosMtx(void *, void *);
  extern char gXformDirty;
  extern float lbl_80564F8C, lbl_80564F94, lbl_80564FCC, lbl_80564FDC;
  extern void *gGxRecordTable;
extern int gBoundTexObj;
extern unsigned char gGxParams[];
extern double lbl_80564FB0;
extern double __ieee754_tan(double);
extern unsigned long tileCaptureIndex;
extern int gTileGridWidth;
extern int gTileGridHeight;
extern float lbl_80564F94, lbl_80564F9C, lbl_80564FC8, lbl_80564FD0;
extern float lbl_80564FB8, lbl_80564FBC;
extern int GXLoadPosMtxImm(void *, int);
extern int GXSetDstAlpha(int, int);
extern void C_MTXOrtho(void *, float, float, float, float, float, float);
extern void GXSetProjection(void *, int);
extern void GXSetAlphaUpdate(unsigned char);
extern void GXSetFog(int, unsigned char *, unsigned char, unsigned char, void *, float, float, float, float);
extern void GXSetNumTevStages(int);
extern void GXSetTevOrder(int, int, int, int);
extern void GXSetTevOp(int, int);
extern void GXSetTevAlphaIn(int, int, int, int, int);
extern void GXSetTevAlphaOp(int, int, int, int, int, int);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(int, int);
extern void GXSetVtxAttrFmt(int, int, int, int, int);
extern void GXBegin(int, int, int);
extern void gxApplyPendingViewport();
extern unsigned long VIGetNextField(void);
extern void GXSetViewportJitter(unsigned short, float, float, float, float, float, float);
extern void GXSetViewport(unsigned short, float, float, float, float, float, float);
extern void GXSetScissor(unsigned int, unsigned int, unsigned int, unsigned int);
extern void gxRebuildProjection(void);
extern unsigned char gAlphaCompareAppliedRef;
extern unsigned char sGxResetRegisterPending;
extern char sGxResetCallbackName;
  extern int gxBlankOnShutdown(int);
  extern void KERNEL_AddResetCallback(void (*)(void), void *);
  extern void drInvalidateVertexFormatCache();
  extern void StackAlloc_reset(void);
  extern void GXSetDrawSync(void);
  extern void GXGetVtxDesc(void);
  extern void GXGetCPUFifo(void *);
  extern void GXGetFifoPtrs(void *, int *, int *);
  extern void GXEnableBreakPt(int);
  extern void GXInvalidateVtxCache(void);
  extern void GXMiscInit(int);
  extern unsigned long gGxDynamicOffset;
extern unsigned long gGxDynamicData;
    extern unsigned char sGxFrameActive;
  extern int gLastAppliedRecordHandle;
  extern int lbl_8055FD9C;
  extern int lbl_8055FDA4;
  extern unsigned int gGxDrawSyncCount;
      extern float fabsf(float);
    extern unsigned char gGxFogState[];
    extern unsigned short gRequestedBlendMode;
extern unsigned char lbl_8055FD60;
extern float lbl_80564F94;
extern unsigned char gViewMtx[];
extern unsigned char gBiasTexMtx[];
extern unsigned char gAlphaCompareRef;
extern void GXSetAlphaCompare(int, unsigned char, int, int, int);
extern void GXSetZMode(int, int, int);
extern int lbl_802FACB0[6];
extern void *gEnvMapTexRecord;
extern unsigned char gZQueryPool[];
extern char sVisQueryStillInUseMsg[];
extern void gxLoadLightPosMtx(int, int);
// Render request block (0x804C5700, 16 bytes). The scene sets a field and marks
// the request pending; gxApplyRenderRequest compares it with the applied copy at
// 0x804C9930 and rebuilds the GX pipeline for the new mode.
//   +0x00 u8  request pending (cleared once applied)
//   +0x04 s32 pipeline mode (0 = scene default, see gxApplyRenderRequest)
//   +0x08 u8  add a second, modulated texture stage (GX_TEXMAP1)
//   +0x09 u8  detail pass: base texture * texture 3, raster color ignored
//   +0x0A u8  add the indirect (bump) texture stage
//   +0x0C u8  texcoord0 through GX_TEXMTX0 instead of GX_IDENTITY
//   +0x0D u8  alpha blend + indirect stage (buildDefaultTevPipeline's bump pass)
extern unsigned char gRenderRequest[16];
extern int Abend_Panic(const char *, ...);
extern int GXInitLightDir(unsigned short, unsigned short, unsigned long *);
extern float lbl_80564FAC, lbl_80564FA8, lbl_80564F88;
#pragma small_data off
extern char gPendingTevState[0x60];
extern char lbl_804C97D1;
extern char lbl_804C97D2;
extern char lbl_804C97D3;
extern char lbl_804C97D4;
extern char lbl_804C97D5;
extern char lbl_804C97D6;
extern char lbl_804C97D7;
extern char lbl_804C97D8;
#pragma small_data on
extern void GXSetTevColor(int, ...);
extern unsigned long gxPackRGBA(int, int, int, int);
/* GX transform helpers and types shared by gxApplyViewXform and its neighbours;
 * the decompiler generated them with an _802D1C04 suffix, now renamed readably. */
typedef struct { float x, y, z; } GXVec3;
// 3x3 matrix times vector (MTXMultVecSR shape); src/dst may alias.
static inline void gxMulVecSR(const float *m, const float *src, float *dst) {
    if (dst == src) {
        float x = src[2] * m[2] + (src[0] * m[0] + src[1] * m[1]);
        float y = src[2] * m[5] + (src[0] * m[3] + src[1] * m[4]);
        float z = src[2] * m[8] + (src[0] * m[6] + src[1] * m[7]);
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    } else {
        float x = src[2] * m[2] + (src[0] * m[0] + src[1] * m[1]);
        float y = src[2] * m[5] + (src[0] * m[3] + src[1] * m[4]);
        float z = src[2] * m[8] + (src[0] * m[6] + src[1] * m[7]);
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    }
}
extern float lbl_80564F90;
// 3x3 rotation followed by a translation.
typedef struct { float m[9]; } GXMtx33;
typedef struct { GXMtx33 r; GXVec3 t; } GXXform;
typedef struct { float m[2][4]; } GXMtx24;
static inline void gxMtx33Transpose(float *m) {
    float t;
    t = m[1]; m[1] = m[3]; m[3] = t;
    t = m[2]; m[2] = m[6]; m[6] = t;
    t = m[5]; m[5] = m[7]; m[7] = t;
}
// Inverse of a rigid transform: transposed rotation, negated rotated translation.
static inline void gxXformInverse(GXXform *dst, const GXXform *src) {
    dst->r = src->r;
    gxMtx33Transpose(dst->r.m);
    if (&dst->t == &src->t) {
        float x = src->t.z * src->r.m[2] + (src->t.x * src->r.m[0] + src->t.y * src->r.m[1]);
        float y = src->t.z * src->r.m[5] + (src->t.x * src->r.m[3] + src->t.y * src->r.m[4]);
        float z = src->t.z * src->r.m[8] + (src->t.x * src->r.m[6] + src->t.y * src->r.m[7]);
        dst->t.x = x;
        dst->t.y = y;
        dst->t.z = z;
    } else {
        float x = src->t.z * src->r.m[2] + (src->t.x * src->r.m[0] + src->t.y * src->r.m[1]);
        float y = src->t.z * src->r.m[5] + (src->t.x * src->r.m[3] + src->t.y * src->r.m[4]);
        float z = src->t.z * src->r.m[8] + (src->t.x * src->r.m[6] + src->t.y * src->r.m[7]);
        dst->t.x = x;
        dst->t.y = y;
        dst->t.z = z;
    }
    dst->t.x *= lbl_80564F90;
    dst->t.y *= lbl_80564F90;
    dst->t.z *= lbl_80564F90;
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char gGxSyncDone;
#pragma dont_inline on
/* Pack four byte color components (r, g, b, a) into one 32-bit RGBA word, r in the high byte (GXColor memory order). */ unsigned long gxPackRGBA(int r, int g, int b, int a) {
    /* Pack four byte color components into a 32-bit GXColor word (r in the high byte). */
    unsigned char rgba[4];
    rgba[0] = (unsigned char)r;
    rgba[1] = (unsigned char)g;
    rgba[2] = (unsigned char)b;
    rgba[3] = (unsigned char)a;
    return *(unsigned long *)rgba;
}

/* Reorder a packed ARGB color word (0xAARRGGBB) into GXColor RGBA byte order (0xRRGGBBAA, red byte first) by splitting its four bytes and tail-calling gxPackRGBA; callers read back the full 32-bit packed word. */ unsigned char gxArgbToRgba(unsigned int argbColor) {
    /* Convert a packed ARGB color word to GX's RGBA byte order: split out its four
       bytes and repack them (rotated by one byte) through gxPackRGBA. */
    return ((unsigned char (*)(unsigned char, unsigned char, unsigned char, unsigned char))gxPackRGBA)(
        (unsigned char)(argbColor >> 16),
        (unsigned char)(argbColor >> 8),
        (unsigned char)argbColor,
        (unsigned char)(argbColor >> 24));
}

/* Allocate and clear the EFB copy (XFB) buffer for the current render mode.
 * gXfbBlock holds [0] base of the buffer, [1] buffer drawn into and shown,
 * [2] width in pixels, [3] height in rows and [4] bytes per pixel: the size is
 * the mode's width with 16-byte-aligned rows times its EFB height, and twice
 * that is allocated and zeroed so both buffer slots start on the new memory. */
void createXfbCopyBuffer(void) {
    unsigned char *renderMode = (unsigned char *)gCurrentRenderMode;
    unsigned short fbWidth = *(unsigned short *)(renderMode + 4);
    unsigned short efbHeight = *(unsigned short *)(renderMode + 8);
    int rowBytes = (fbWidth + 0xF) & 0xFFF0;
    int bufferSize = rowBytes * efbHeight;
    void *copyBuffer;

    gXfbBlock[2] = fbWidth;
    gXfbBlock[3] = *(unsigned short *)(renderMode + 8);
    gXfbBlock[4] = 2;
    /* The five-argument cast is what keeps size, width and the display pointer in
     * r5/r6/r7 for MWCC's allocator call. */
    copyBuffer = ((void *(*)(int, void *, int, unsigned short, void *))operatorNewArray)(
        bufferSize * 2, &sXfbMemTag, bufferSize, fbWidth, renderMode);
    gXfbBlock[0] = (int)copyBuffer;
    memset(copyBuffer, 0, bufferSize * 2);
    gXfbBlock[1] = gXfbBlock[0];
}

#pragma dont_inline reset

/* Select the render-mode preset for the current TV format (NTSC additionally
 * picks the progressive mode when it is enabled and a component cable is
 * attached), log the choice, then copy it into the working mode record with a
 * 16-line border inset and scroll the picture by nudging two of its
 * screen-rectangle offsets. */
void gxInitRenderMode(void) {
    extern int VIGetTvFormat(void), ConfigGetProgressiveMode(void), getComponentCableStatus(void);
    extern void Abend_Log(const char *, ...);
    extern void GXDrawCylinder(void *, void *, int, int);
    extern char gxMessageStrings[], lbl_803038D8[], gxRenderModeNtsc480Prog[], lbl_80303950[], lbl_8030398C[], lbl_803039C8[];
    extern void *gCurrentRenderMode;
    extern unsigned char lbl_804C9724[];
    /* The remaining presets still carry generated names because dead duplicate
       units reference them; these aliases name them for the reader. */
#define kRenderModeNtsc480Int   lbl_803038D8
#define kRenderModeMpal480Int   lbl_80303950
#define kRenderModePal528Int    lbl_8030398C
#define kRenderModeEurgb60Int   lbl_803039C8
#define sWorkingRenderMode      lbl_804C9724
    char *messages = gxMessageStrings;
    int tvFormat = VIGetTvFormat();
    switch (tvFormat) {
    case 0:
        if (ConfigGetProgressiveMode() == 0 || getComponentCableStatus() == 0) {
            Abend_Log(messages + 0xA0);
            gCurrentRenderMode = kRenderModeNtsc480Int;
        } else {
            Abend_Log(messages + 0xB0);
            gCurrentRenderMode = gxRenderModeNtsc480Prog;
        }
        break;
    case 1:
        Abend_Log(messages + 0xC0);
        gCurrentRenderMode = kRenderModePal528Int;
        break;
    case 5:
        Abend_Log(messages + 0xCC);
        gCurrentRenderMode = kRenderModeEurgb60Int;
        break;
    case 2:
        Abend_Log(messages + 0xE0);
        gCurrentRenderMode = kRenderModeMpal480Int;
        break;
    default:
        Abend_Panic(messages + 0xF0);
        break;
    }
    GXDrawCylinder(gCurrentRenderMode, sWorkingRenderMode, 0, 0x10);
    gCurrentRenderMode = sWorkingRenderMode;
    *(unsigned short *)(sWorkingRenderMode + 0xE) += 0xA;
    *(unsigned short *)(sWorkingRenderMode + 0xA) -= 5;
#undef kRenderModeNtsc480Int
#undef kRenderModeMpal480Int
#undef kRenderModePal528Int
#undef kRenderModeEurgb60Int
#undef sWorkingRenderMode
}

extern void unregisterAIDmaCallback(void);
/* GX draw-sync callback (RealName: GX_BlankOnShutdown): when reason is 1,
   unregister the audio DMA and draw-sync callbacks, blank the screen and wait
   for the retrace, then return 0. */
/* GX_BlankOnShutdown draw-sync callback: on reason 1, unregister the audio DMA and draw-sync callbacks, blank the screen and wait for retrace. */ int gxBlankOnShutdown(int reason) {
    if (reason == 1) {
        unregisterAIDmaCallback();
        GXSetDrawSyncCallback();
        VISetBlack(1);
        VIFlush();
        VIWaitForRetrace();
    }
    return 0;
}

/* GX draw-complete callback: publish that the frame's drawing finished by setting
   gGxSyncDone, the flag HomeMenu_drawUIAndFlush busy-waits on (cleared again by
   gxHandleDrawSyncToken when the next draw-sync token arrives). */
void gxDrawDoneCallback(void) {
    gGxSyncDone = 1;
}

#pragma scheduling invalid_target
/* GX draw-sync callback: token 1 records the start tick, token 2 computes and smooths elapsed milliseconds then processes depth queries. */
/* GX draw-sync callback: token 1 snapshots the start tick and clears the sync-done flag; token 2 smooths the elapsed frame time and processes queued depth queries. */ void gxHandleDrawSyncToken(int syncToken) {
    /* Handle a GX draw-sync token: case 1 snapshots the start tick and clears the
       sync-done flag, case 2 computes the elapsed time (with smoothing) and
       processes queued depth queries, any other token is reported as unhandled. */
    extern unsigned long long KERNEL_GetTimeUs(void);
    extern float int64ToFloat(unsigned int, unsigned int);
    extern void resolveZQueries(void);
    extern char sUnhandledDrawSyncTokenMsg[];
    extern float lbl_8055D0B0, sNinetyNineFloat;
    extern unsigned int lbl_8055FD10, lbl_8055FD14;
    extern char gGxSyncDone;
    extern float lbl_80564F80, lbl_80564F84;
    unsigned long long currentTick;
    unsigned long long elapsedTicks;
    float elapsedMs, previousSmoothedMs;
    switch (syncToken) {
    case 1:
        currentTick = KERNEL_GetTimeUs();
        lbl_8055FD14 = (unsigned int)currentTick;
        lbl_8055FD10 = (unsigned int)(currentTick >> 32);
        gGxSyncDone = 0;
        break;
    case 2:
        currentTick = KERNEL_GetTimeUs();
        elapsedTicks = currentTick - (lbl_8055FD14 | ((unsigned long long)lbl_8055FD10 << 32));
        elapsedMs = lbl_80564F80 * int64ToFloat((unsigned int)(elapsedTicks >> 32), (unsigned int)elapsedTicks);
        previousSmoothedMs = sNinetyNineFloat;
        lbl_8055D0B0 = elapsedMs;
        sNinetyNineFloat = elapsedMs + lbl_80564F84 * (previousSmoothedMs - elapsedMs);
        resolveZQueries();
        break;
    default:
        Abend_Panic(sUnhandledDrawSyncTokenMsg, syncToken);
        break;
    }
}

/* Cycles gDrawSyncToken through values 1..2 until it equals targetIndex, calling
 * gxHandleDrawSyncToken for each step. */
/* Advance the GX draw-sync token counter (1..2) and process each token until it reaches targetToken. */ void gxAdvanceDrawSyncToken(unsigned int targetToken) {
    extern unsigned short gDrawSyncToken;
    extern void gxHandleDrawSyncToken(int);
    unsigned int token;
    do {
        token = gDrawSyncToken + 1;
        gDrawSyncToken = token;
        if ((unsigned short)token > 2) {
            token = 1;
            gDrawSyncToken = 1;
        }
        gxHandleDrawSyncToken((unsigned short)token);
    } while ((unsigned short)gDrawSyncToken != targetToken);
}

#pragma push
#pragma processor 750
#pragma scheduling 750
#pragma push
#pragma scheduling generic
/* Store the XFB capture region (x, y, width, height) in gScreenCaptureBuf and mark capture/blit dirty for the screen compositor. */ void setScreenCaptureRect(int x, int y, int width, int height) {
    unsigned char *state = gScreenCaptureBuf;
    *(int *)(state + 4) = x;
    *(int *)(state + 8) = y;
    *(int *)(state + 0xC) = width;
    *(int *)(state + 0x10) = height;
    state[0] = 1;
    state[1] = 1;
}
#pragma pop
#pragma pop
extern void KPADSetBtnRepeat(int *, int *, int *, int *);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Reports GP status flags and changes between two CP performance-counter
 * reads via OSReport, then prints a follow-up diagnostic chosen by which
 * counters moved; invoked before a GX-hang panic. KPADSetBtnRepeat here is
 * the misnamed four-counter CP read. */
void gxReportGPStatus(void) {
    extern char gxMessageStrings[];
    extern void GXGetGPStatus(char *, char *, char *, char *, char *);
    int metric1a, metric0a, metric3a, metric2a, metric1b, metric0b, metric3b, metric2b;
    unsigned char readIdle, cmdIdle, overrunHi, underrunLo, brkpt;
    char *msgTable = gxMessageStrings;
    int metric2Moved, metric3Moved, metric1Held, metric0Held;
    int overrunFlag, underrunFlag, readFlag, cmdFlag, brkptFlag;
    KPADSetBtnRepeat(&metric0a, &metric1a, &metric2a, &metric3a);
    KPADSetBtnRepeat(&metric0b, &metric1b, &metric2b, &metric3b);
    metric1Held = metric1a == metric1b;
    metric0Held = metric0a == metric0b;
    metric3Moved = (metric3b - metric3a) != 0;
    metric2Moved = (metric2b - metric2a) != 0;
    GXGetGPStatus((char *)&overrunHi, (char *)&underrunLo, (char *)&readIdle, (char *)&cmdIdle, (char *)&brkpt);
    brkptFlag = brkpt ? 'B' : '-';
    cmdFlag = cmdIdle ? '-' : 'C';
    readFlag = readIdle ? '-' : 'R';
    underrunFlag = underrunLo ? 'U' : '-';
    overrunFlag = overrunHi ? 'O' : '-';
    OSReport(msgTable + 0x12C, overrunFlag, underrunFlag, readFlag, cmdFlag, brkptFlag, metric1Held, metric0Held, metric3Moved, metric2Moved);
    if (!metric0Held && metric3Moved) {
        OSReport(msgTable + 0x15C);
    } else if (!metric1Held && metric0Held && metric3Moved) {
        OSReport(msgTable + 0x180);
    } else if (!cmdIdle && metric1Held && metric0Held && metric3Moved) {
        OSReport(msgTable + 0x1A8);
    } else if (readIdle && cmdIdle && metric1Held && metric0Held && metric3Moved && metric2Moved) {
        OSReport(msgTable + 0x1D0);
    } else {
        OSReport(msgTable + 0x200);
    }
}
#pragma scheduling invalid_target
/* Per-frame GX hang watchdog: if the GP stays busy on the same GX thread for 10 consecutive checks, report GP status and panic with the high-watermark hang warning. */ /* Per-frame GX hang watchdog; calls gxReportGPStatus and OSPanic if the GP stalls. */ void gxWatchForHang(void) {
    /* GX hang watchdog: when the GP stays busy on the same GX thread for ten
     * consecutive checks, dump GP status and panic with a hang warning. */
    extern void GXGetGPStatus(char *, char *, char *, char *, char *);
    extern void *GXGetCurrentGXThread(void);
    extern void OSReport(const char *, ...);
    extern void OSPanic(const char *, int, const char *, ...);
    extern void gxReportGPStatus(void);
    #define sGxBusy lbl_8055FD34
    #define sGxTimeout lbl_8055FD38
    #define sHangCheckCount lbl_8055FDB8
    #define sHangThread lbl_8055FDBC
    #define sHangWarningMsg lbl_8034BF34
    #define sHaltingMsg lbl_8034BF70
    #define sCppFileName lbl_8055D0F8
    extern char sHangWarningMsg[];
    extern char sHaltingMsg[];
    extern char sCppFileName[7];
    extern unsigned char sGxBusy;
    extern int sGxTimeout;
    extern unsigned int sHangCheckCount;
    extern unsigned int sHangThread;
    unsigned char gpStatus;
    unsigned char dummy;
    unsigned int currentThread;

    if (sGxBusy != 0) {
        sGxTimeout++;
    }
    GXGetGPStatus((char *)&gpStatus, (char *)&dummy, (char *)&dummy, (char *)&dummy, (char *)&dummy);
    currentThread = (unsigned int)GXGetCurrentGXThread();
    if (gpStatus != 0 && currentThread == sHangThread) {
        sHangCheckCount++;
        if (sHangCheckCount >= 10) {
            OSReport(sHangWarningMsg);
            gxReportGPStatus();
            OSPanic(sCppFileName, 0x201, sHaltingMsg);
        }
    } else {
        sHangThread = currentThread;
        sHangCheckCount = 0;
    }
    #undef sGxBusy
    #undef sGxTimeout
    #undef sHangCheckCount
    #undef sHangThread
    #undef sHangWarningMsg
    #undef sHaltingMsg
    #undef sCppFileName
}
/* Emit GX FIFO commands that set up performance-metric state: when enable is
 * set, program GP metrics and load nonzero BP/XF register values; otherwise
 * load the same registers with their zero (idle) values. */
void gxSetPerformanceMetrics(int enableMetrics) {
    /* Program the GX performance-counter state over the FIFO: when enabled, set the GP
       metrics (0x23/0x16) and load the active BP/XF register values; otherwise load the
       same registers with their zero (idle) values. */
    if (enableMetrics != 0) {
        GXSetGPMetric(0x23, 0x16);
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.i = 0x2402C004;
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.i = 0x23000020;
        WGPIPE.c = GX_FIFO_CMD_LOAD_XF_REG;
        WGPIPE.us = 0;
        WGPIPE.us = 0x1006;
        WGPIPE.i = 0x84400;
        return;
    }
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.i = 0x24000000;
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.i = 0x23000000;
    WGPIPE.c = GX_FIFO_CMD_LOAD_XF_REG;
    WGPIPE.us = 0;
    WGPIPE.us = 0x1006;
    WGPIPE.i = 0;
}

#pragma dont_inline on
/* Enable GX performance metrics and emit their FIFO setup commands by calling gxSetPerformanceMetrics with its enable flag set. */
/* Enable GX performance metrics: call gxSetPerformanceMetrics(1) to program the GP metrics and load the active BP/XF register values over the FIFO. */ void gxEnablePerformanceMetrics(void) {
    gxSetPerformanceMetrics(1);
}

void viPreRetraceCallback(void)
{
  typedef struct {
    unsigned char flag0;
    unsigned char flag1;
    unsigned char pad[2];
    int x;
    int y;
    int w;
    int h;
    unsigned short data[1];
  } ScreenCapture;
  int fb1;
  int i;
  ScreenCapture *st;
  unsigned short *dst;
  int *fb;

  gxWatchForHang();
  if (((int) lbl_8055FD44) == 0xFA0)
  {
    OSReport(sGxDiskPoweredDownMsg);
  }
  st = (ScreenCapture *) gScreenCaptureBuf;
  lbl_8055FD44++;
  gViFrameCount++;
  if (gViFrameCount < 5)
  {
    return;
  }
  if (gFadeMode == 0 && st->flag1 == 0)
  {
    return;
  }
  if (st->flag0 != 0)
  {
    fb = gXfbBlock;

    st->flag0 = 0;
    DCInvalidateRange((void *) fb[1], (fb[2] * fb[3]) * 2);
    fb1 = fb[1];
    for (i = 0; i < st->h; i++)
    {
      memcpy(&st->data[i * st->w], (((unsigned char *) fb1) + (st->x * 2)) + ((fb[2] * (i + st->y)) * 2), st->w * 2);
    }
  }
  if (st->flag1 != 0)
  {
    if (((gViFrameCount % 60) != 0) && ((gViFrameCount % 60) != 45))
    {
      return;
    }
  }
  else if ((gViFrameCount % 2) != 0)
  {
    return;
  }
  {
    unsigned char *fbBase;
    fb = gXfbBlock;
    fbBase = (unsigned char *) fb[1];
    DCInvalidateRange((void *) fbBase, (fb[2] * fb[3]) * 2);
    {
      int r5 = (((unsigned) gViFrameCount) >> 2) & 1;
      if (gFadeMode != 0)
      {
        for (; r5 < fb[3]; r5 += 2)
        {
          for (fb1 = 0; fb1 < fb[2]; fb1++)
          {
            unsigned short *ptr = (unsigned short *) (fbBase + ((fb1 + (r5 * fb[2])) * 2));
            unsigned short v = *ptr;
            int t = v - 0x400;
            if (((u8)v) > t)
            {
              t = v & 0xFF;
            }
            *ptr = (unsigned short) t;
          }
        }
      }
    }
    if (st->flag1 != 0)
    {
      int *fb2 = gXfbBlock;
      unsigned char *fbBase2 = (unsigned char *) fb2[1];
      if ((gViFrameCount % 60) < 30)
      {
        int count = st->w;
        int j;
        for (j = 0; j < st->h; j++)
        {
          int k;
          dst = (unsigned short *) (fbBase2 + ((st->x + (fb2[2] * (st->y + j))) * 2));
          {
            unsigned short *src = &st->data[j * count];
            for (k = 0; k < count; k++)
            {
              dst[k] = src[k];
            }
          }
        }
      }
      else
      {
        unsigned short fill = st->data[0];
        int m;
        int count = st->w;
        for (m = 0; m < st->h; m++)
        {
          int k;
          dst = (unsigned short *) (fbBase2 + ((st->x + (fb2[2] * (st->y + m))) * 2));
          for (k = 0; k < count; k++)
          {
            dst[k] = fill;
          }
        }
      }
    }
    {
      int *fbFlush = gXfbBlock;
      DCFlushRange((void *) fbFlush[1], fbFlush[4] * (fbFlush[2] * fbFlush[3]));
    }
  }
}

#pragma dont_inline reset

/* Register the GX shutdown callback under its "GX" log tag, once at init. */
void gxRegisterResetCallback(void) {
    if (sGxResetRegisterPending == 0) return;
    sGxResetRegisterPending = 0;
    KERNEL_AddResetCallback((void (*)(void))gxBlankOnShutdown, &sGxResetCallbackName);
}

#pragma push
#pragma dont_inline on
/* No-op hook in the GX state-reset path (HomeMenu_endFrame / ResetGxState); nothing to undo. */ void gxStateResetNoopHook(void) {
    /* No-op hook in the GX state-reset path (HomeMenu_endFrame / ResetGxState); nothing to undo. */
}
#pragma pop

#pragma scheduling invalid_target
#pragma dont_inline on
void gxResetAlphaCompare(void) {
    /* Reset alpha comparison to the default "alpha > 0" test, clearing the cached and last-applied alpha reference bytes. */
    gAlphaCompareRef = 0;
    gAlphaCompareAppliedRef = 0;
    GXSetAlphaCompare(4, 0, 1, 0, 0);
}
#pragma dont_inline reset
#pragma scheduling on

/* No-op SetVideoParam hook called during menu video-mode setup; video parameters are not programmed on this platform. */
void setVideoParam(void) {
}

/* No-op hook in the global teardown path (shutdownDrawAndTextureState); nothing to release. */
void gxShutdownNoop(void) {
}

#pragma opt_lifetimes on
#pragma dont_inline reset
#pragma push
#pragma opt_propagation off
void initGraphicsSubsystem(void) {
    extern char gxMessageStrings[], lbl_8055D104;
    extern int lbl_8055FD7C, gBlackFrameCountdown, gViFrameCount, gGxPrevDrawSyncCount, gGxInitResult, gGxTimeoutTimeMs;
    extern unsigned char gFadeMode;
    extern unsigned short gDefaultRequestedBlendMode;
    extern void *gGxWorkMemory, *gGxDirtyStateMask;
    extern unsigned long gGxRecordIndex;
    extern void gxBufferManagerNoopCallback(void), viPreRetraceCallback(void), monitorDvdDriveAndPower(void), gxDrawDoneCallback(void);
    extern void serviceBackgroundTasks(void), initializeVI(void), setHeapPendingSize(int), selectHeapRing(void);
    extern void drTexRecordPoolInit(void), drVertexFormatCacheInit(void), gxInitDefaultRenderState(void), gxSetViewportFromRenderTarget(void);
    extern void HomeMenu_endFrame(void), initDebugFont(void), registerAIDmaAndPowerCallbacks(void), BoneHandleAlloc_init(void);
    extern void setGxRenderStateFlags(void *), setRequestedBlendMode(unsigned short), clearZQueryPool(void), createBlurTexture(void), drawLoadingScreen(void);
    extern void *constructNewArray(void *, void (*)(void), void *, int, int);
    extern int GXInit(int, int), GXGetTexBufferSize(int, int, int, int, int);
    extern void GXInitTexObj(void *, void *, int, int, int, int, int, int);
    extern void viSetPreRetraceCallback(int), addBgCallback(void (*)(void), void *);
    extern void GXGetLightDir(void (*)(unsigned int)), GXLoadLightObjIndx(void (*)(void));
    extern int VIConfigure(void *), VISetBlack(int), VIFlush(void);
    extern void Abend_Log(const char *, ...);
    int minusOne;
    int zero = 0;
    char *msgBase = gxMessageStrings;
    void *buffer;
    int texSize;
    /* Bring up the graphics subsystem once at kernel init: clear the GX frame/texture
     * state words, configure VI and the render mode, allocate the dynamic-data,
     * record-table and work-memory buffers, initialize GX and the screen texture,
     * install the reset/pre-retrace/DVD callbacks, then show the loading screen. */
    lbl_8055FD7C = zero;
    gBlackFrameCountdown = 3;
    gViFrameCount = zero;
    gFadeMode = zero;
    gGxPrevDrawSyncCount = -0x259;
    gGxDrawSyncCount = -0x258;
    gCurrentRenderMode = (void *)zero;
    gBoundTexObj = zero;
    serviceBackgroundTasks();
    initializeVI();
    gxInitRenderMode();
    serviceBackgroundTasks();
    VIConfigure(gCurrentRenderMode);
    createXfbCopyBuffer();
    serviceBackgroundTasks();
    setHeapPendingSize(0x20);
    selectHeapRing();
    gGxDynamicData = (unsigned long)operatorNewArray((void *)0x177000, msgBase + 0x2A4);
    gGxDynamicOffset = zero;
    buffer = operatorNewArray((void *)0x26010, msgBase + 0x2B0);
    gGxRecordTable = constructNewArray(buffer, gxBufferManagerNoopCallback, 0, 0x4C, 0x800);
    gGxRecordIndex = zero;
    drTexRecordPoolInit();
    serviceBackgroundTasks();
    buffer = operatorNewArray((void *)0x300000, msgBase + 0x2BC);
    gGxWorkMemory = buffer;
    gGxInitResult = GXInit((int)buffer, 0x300000);
    drVertexFormatCacheInit();
    gxInitDefaultRenderState();
    serviceBackgroundTasks();
    Abend_Log(msgBase + 0x2C8);
    gxSetViewportFromRenderTarget();
    Abend_Log(msgBase + 0x2E0);
    serviceBackgroundTasks();
    HomeMenu_endFrame();
    Abend_Log(msgBase + 0x2FC);
    serviceBackgroundTasks();
    ((void (*)(void))gxRegisterResetCallback)();
    initDebugFont();
    registerAIDmaAndPowerCallbacks();
    viSetPreRetraceCallback((int)viPreRetraceCallback);
    serviceBackgroundTasks();
    BoneHandleAlloc_init();
    setGxRenderStateFlags((void *)0x17);
    setRequestedBlendMode(gDefaultRequestedBlendMode);
    minusOne = -1;
    gGxDirtyStateMask = (void *)minusOne;
    texSize = GXGetTexBufferSize(0x280, 0x1C0, 1, 0, 0);
    setHeapPendingSize(0x20);
    buffer = operatorNewArray((void *)texSize, msgBase + 0x30C);
#pragma small_data off
    gGxScreenTexBuffer = (unsigned long)buffer;
    GXInitTexObj(&gGxScreenTexBuffer + 1, buffer, 0x280, 0x1C0, 1, 0, 0, 0);
#pragma small_data on
    GXGetLightDir(gxAdvanceDrawSyncToken);
    GXLoadLightObjIndx(gxDrawDoneCallback);
    clearZQueryPool();
    createBlurTexture();
    gGxTimeoutTimeMs = minusOne;
    serviceBackgroundTasks();
    addBgCallback(monitorDvdDriveAndPower, &lbl_8055D104);
    drawLoadingScreen();
    gBlackFrameCountdown = zero;
    VISetBlack(0);
    VIFlush();
}
#pragma pop
#pragma dont_inline on
/* No-op callback passed to the GX buffer manager during startup when it
 * creates gGxRecordTable over the display-list buffer; only a placeholder
 * callback is needed here, so this does nothing. */
/* No-op callback passed to the GX buffer manager at startup when it creates gGxRecordTable over the display-list buffer; only a placeholder is needed. */ void gxBufferManagerNoopCallback(void) {
}

int GX_IsXFBSet(void) {
    /* True while an external frame buffer is set: gXfbBlock[1] is the buffer currently drawn into and shown. */
    return gXfbBlock[1] != 0;
}

extern void GXSetCopyClear(unsigned char *, int);
extern void GXSetScissor(unsigned int, unsigned int, unsigned int, unsigned int);
extern void GXSetPixelFmt(int, int);
extern void GXSetDispCopyGamma(int);
extern void GXSetDither(int);
extern void GXSetNumChans(int);
extern void GXSetNumTexGens(int);
extern void GXSetBlendMode(int, int, int, int);
extern void GXSetTevColorIn(int, int, int, int, int);
extern void GXSetTevColorOp(int, int, int, int, int, int);
extern void GXSetZCompLoc(int);
extern void gxSetViewportRect(int, int, int, int);
extern void applyViewMatrixRecord(float *, float);
extern void gxApplyTransformRecord(int);
extern void setEnvMapTexture(void);
extern void setLightmapTexture(void);
extern unsigned int sScreenWidth;
extern unsigned int sScreenHeight;
extern unsigned short gDefaultRequestedBlendMode;
extern char gLightingEnabled;
extern unsigned char lbl_8055FD85;
extern char sSkipRenderStateSync;
extern int gLightmapTexRecord;
extern float lbl_80564F90;
extern float lbl_80564F98;
extern float lbl_80564F9C;
#pragma dont_inline gxResetAlphaCompare
#pragma dont_inline gxEnablePerformanceMetrics
/* Fills a 3x4 matrix with the unit diagonal (one on the diagonal, zero
 * everywhere else); the caller's two constant floats are the only values. */
static inline void mtxIdentity_802CF850(register float *m, register float one, register float zero) {
    m[0] = one; m[1] = zero; m[2] = zero; m[3] = zero;
    m[4] = one; m[5] = zero; m[6] = zero; m[7] = zero;
    m[8] = one; m[9] = zero; m[10] = zero; m[11] = zero;
}

static unsigned char sBssHead_802D18E8[0x40];
static float sViewFrom_802D18E8[12];
static float sViewTo_802D18E8[12];
static float sBssA0_802CF850[3];
static unsigned char sBssGap_AC_802CF850[4];
static unsigned char sBssGap_B0_802CF850[0x4110 - 0xB0];
static void *sXfbBlock_802CF850[5];
static unsigned char sBssGap_4124_802CF850[4];

static void BssOrder_802CF850(void) {
    sBssHead_802D18E8[0] = 0;
    sViewFrom_802D18E8[0] = 0.0f;
    sViewTo_802D18E8[0] = 0.0f;
    sBssA0_802CF850[0] = 0.0f;
    sBssGap_AC_802CF850[0] = 0;
    sBssGap_B0_802CF850[0] = 0;
    sXfbBlock_802CF850[0] = 0;
    sBssGap_4124_802CF850[0] = 0;
}

/* Reset all GX render state to defaults: viewport/scissor from the current render mode, copy
   clear and pixel format, dither, TEV stages and blend mode, identity view and transform
   matrices, lighting direction and projection parameters, then re-apply the env/lightmap
   texture records and mark all state dirty. */
void gxInitDefaultRenderState(void) {
    extern void gxSetPendingTevColor0(unsigned char, unsigned char, unsigned char);
    extern void gxSetPendingTevColor1(unsigned char, unsigned char, unsigned char);
    extern void gxSetGlobalAlpha(float);
    extern void gxSetDefaultLightDirection(float *, float);
    extern void gxSetProjectionParams(float, float, float, float);
    extern void setGxRenderStateFlags(void *);
    extern void gxMarkAllStateDirty(void);
    extern void setRequestedBlendMode(unsigned short);
    extern int VISetNextFrameBuffer(void *);
    extern int VIFlush(void);
    extern int VIWaitForRetrace(void);
    extern unsigned char lbl_8055FD84;
    float lightDir[3];
    float xformRecord[12];
    unsigned char clear[4];
    unsigned int clearWord;
    unsigned short width, height;

    gxEnablePerformanceMetrics();
    width = *(unsigned short *)((unsigned char *)gCurrentRenderMode + 4);
    height = *(unsigned short *)((unsigned char *)gCurrentRenderMode + 6);
    ((void (*)(float, float, float, float, float, float))GXSetViewport)(
        lbl_80564F88, lbl_80564F88, (float)width, (float)height, lbl_80564F88, lbl_80564F8C);
    GXSetScissor(0, 0, *(unsigned short *)((unsigned char *)gCurrentRenderMode + 4), *(unsigned short *)((unsigned char *)gCurrentRenderMode + 6));
    GXSetPixelFmt(1, 0);
    GXSetDispCopyGamma(0);
    ((void (*)(GXColor, int))GXSetCopyClear)(((GXColor (*)(int, int, int, int))gxPackRGBA)(0, 0, 0, 0), 0xFFFFFF);
    GXSetDither(1);
    VIWaitForRetrace();
    VISetNextFrameBuffer(sXfbBlock_802CF850[0]);
    sXfbBlock_802CF850[1] = sXfbBlock_802CF850[0];
    VIFlush();

    if ((*(unsigned int *)gCurrentRenderMode & 1) != 0) {
        VIWaitForRetrace();
    }
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetBlendMode(1, 4, 5, 5);
    GXSetTevOrder(1, 0, 1, 4);
    GXSetTevOp(1, 2);
    GXSetTevColorIn(1, 0, 0, 0xF, 0xF);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    gxResetAlphaCompare();
    GXSetZCompLoc(0);

    {
        float *viewTo = sViewTo_802D18E8;
        float *viewFrom = sViewFrom_802D18E8;
        *viewTo++ = lbl_80564F8C; *viewTo++ = lbl_80564F88; *viewTo++ = lbl_80564F88; *viewTo++ = lbl_80564F88;
        *viewTo++ = lbl_80564F8C; *viewTo++ = lbl_80564F88; *viewTo++ = lbl_80564F88; *viewTo++ = lbl_80564F88;
        *viewTo++ = lbl_80564F8C; *viewTo++ = lbl_80564F88; *viewTo++ = lbl_80564F88; *viewTo++ = lbl_80564F88;
        *viewFrom++ = lbl_80564F8C; *viewFrom++ = lbl_80564F88; *viewFrom++ = lbl_80564F88; *viewFrom++ = lbl_80564F88;
        *viewFrom++ = lbl_80564F8C; *viewFrom++ = lbl_80564F88; *viewFrom++ = lbl_80564F88; *viewFrom++ = lbl_80564F88;
        *viewFrom++ = lbl_80564F8C; *viewFrom++ = lbl_80564F88; *viewFrom++ = lbl_80564F88; *viewFrom++ = lbl_80564F88;
    }
    sBssA0_802CF850[0] = lbl_80564F8C; sBssA0_802CF850[1] = lbl_80564F88; sBssA0_802CF850[2] = lbl_80564F88;
    gXformDirty = 1;
    sBssGap_B0_802CF850[0] = 1;
    ((void (*)(unsigned char, unsigned char, unsigned char, void *, void *, void *, float))gxSetPendingTevColor0)(
        0xFF, 0xFF, 0xFF, (void *)sBssA0_802CF850, (void *)sViewTo_802D18E8, (void *)sViewFrom_802D18E8, lbl_80564F8C);

    gxSetPendingTevColor1(0x20, 0x20, 0x20);
    gxSetGlobalAlpha(lbl_80564F8C);
    lightDir[0] = lbl_80564F88;
    lightDir[1] = lbl_80564F90;
    lightDir[2] = lbl_80564F88;
    gxSetDefaultLightDirection(lightDir, lbl_80564F8C);
    gxSetViewportRect(0, 0, sScreenWidth, sScreenHeight);
    gxSetProjectionParams(lbl_80564F94, lbl_80564F98, lbl_80564F9C, lbl_80564F8C);

    xformRecord[0] = lbl_80564F8C; xformRecord[1] = lbl_80564F88; xformRecord[2] = lbl_80564F88; xformRecord[3] = lbl_80564F88;
    xformRecord[4] = lbl_80564F8C; xformRecord[5] = lbl_80564F88; xformRecord[6] = lbl_80564F88; xformRecord[7] = lbl_80564F88;
    xformRecord[8] = lbl_80564F8C; xformRecord[9] = lbl_80564F88; xformRecord[10] = lbl_80564F88; xformRecord[11] = lbl_80564F88;
    applyViewMatrixRecord(xformRecord, lbl_80564F8C);
    gxApplyTransformRecord(0);
    lbl_8055FD85 = 1;
    gLightingEnabled = 0;
    lbl_8055FD84 = 1;
    setGxRenderStateFlags((void *)0x17);
    gxMarkAllStateDirty();
    setRequestedBlendMode(gDefaultRequestedBlendMode);
    if (gEnvMapTexRecord != 0) ((void (*)(void *))setEnvMapTexture)(gEnvMapTexRecord);
    if (gLightmapTexRecord != 0) ((void (*)(int))setLightmapTexture)(gLightmapTexRecord);
    sSkipRenderStateSync = 0;
}

/* Reading names for the buffers the graphics shutdown below releases; every
 * one of them is allocated by initGraphicsSubsystem (graphics init).
 *   GX_XFB_BLOCK          frame-buffer block: [0] XFB base, [1] the buffer
 *                         currently being displayed (flipped on copy),
 *                         [2] width, [3] height, [4] buffers per frame (2)
 *   GX_SCREEN_TEX_BUFFER  640x440 copy of the EFB used as a texture
 *                         (GXCopyTex/GXLoadTexObj); its GXTexObj sits at +4
 *   GX_WORK_MEMORY        3 MiB of work memory handed to GXInit
 *   GX_RECORD_TABLE       0x800 records of 0x4C bytes; the allocator's
 *                         0x10-byte header sits before the table, so that is
 *                         the address that gets freed
 *   GX_DYNAMIC_DATA       0x177000-byte GX dynamic-data (display list) buffer
 *                         the frame is flushed out of, see HomeMenu_drawUIAndFlush
 *   GX_DYNAMIC_HIGH_WATER high-water mark of GX_DYNAMIC_DATA, reported here */
#define GX_XFB_BLOCK gXfbBlock
#define GX_SCREEN_TEX_BUFFER gGxScreenTexBuffer
#define GX_WORK_MEMORY gGxWorkMemory
#define GX_RECORD_TABLE gGxRecordTable
#define GX_DYNAMIC_DATA gGxDynamicData
#define GX_DYNAMIC_OFFSET gGxDynamicOffset /* current bump offset into GX_DYNAMIC_DATA */
#define GX_DYNAMIC_HIGH_WATER gGxDynamicHighWater

/* Shuts the graphics subsystem down.  Called from the engine's exit sequence
 * (KERNEL_Shutdown) after that sequence has dropped its own alarm: drops the
 * draw-sync alarm monitorDvdDriveAndPower, the AI DMA callback and the VI retrace callback,
 * reports the GX dynamic-data high-water mark and any visibility tests still in
 * use, blanks the screen over two retraces while waiting for GX to catch up,
 * then frees every buffer initGraphicsSubsystem allocated and empties the frame-buffer
 * block. */
void gxShutdown(void) {
    extern void monitorDvdDriveAndPower(void);
    extern void removeBgCallback(void (*)(void));
    extern void viSetPreRetraceCallback(int);
    extern void Abend_Log(const char *, ...);
    extern void freeCachedBlurTexture(void);
    extern void ZQueryPool_AssertAllReleased(void);
    extern void drVertexFormatCacheShutdown(void);
    extern void *gGxWorkMemory;
    extern unsigned int gGxDynamicHighWater;
    extern void freeNewArrayBlock();
    extern void StackAlloc_destroyGlobal(void);
    extern void copyEfbToFramebuffer(void);
    extern void freeDebugFontResources(void);
    extern void drTexCacheShutdown(void);
    extern char sGxDynamicDataUsedMsg[];
    removeBgCallback(monitorDvdDriveAndPower);          /* remove the draw-sync alarm */
    unregisterAIDmaCallback();                     /* AIRegisterDMACallback(0) */
    viSetPreRetraceCallback(0);                    /* drop the pre-retrace callback */
    Abend_Log(sGxDynamicDataUsedMsg, GX_DYNAMIC_HIGH_WATER);   /* "gx: max dynamic data used = %d" */
    freeCachedBlurTexture();                     /* free the cached texture object */
    ZQueryPool_AssertAllReleased();                     /* report visibility tests still in use */
    drVertexFormatCacheShutdown();                     /* free the vertex-format display list; log the ymorph total */
    freeNewArrayBlock(GX_SCREEN_TEX_BUFFER); /* the full-screen texture */
    GX_SCREEN_TEX_BUFFER = 0;
    StackAlloc_destroyGlobal();                     /* destroy the BoneHandleAlloc stack allocator */
    copyEfbToFramebuffer();                     /* copy the EFB to the frame buffer and present it */
    VISetBlack(1);                     /* blank the screen and wait for it */
    VIFlush();
    VIWaitForRetrace();
    GXGetVtxDesc();                    /* GXFlush(): push the FIFO and sync */
    GXSetDrawSyncCallback();           /* GXDrawSync(): wait for GX; r3 is the retrace count */
    VIFlush();
    VIWaitForRetrace();
    freeDebugFontResources();                     /* free the debug font resources */
    freeNewArrayBlock(GX_WORK_MEMORY);       /* the 3 MiB GXInit work memory */
    GX_WORK_MEMORY = 0;
    freeNewArrayBlock(GX_XFB_BLOCK[0]);      /* the frame buffers */
    GX_XFB_BLOCK[0] = 0;
    drTexCacheShutdown();                     /* free the drgc texture-cache pool */
    if (GX_RECORD_TABLE != 0) {
        freeNewArrayBlock((char *)GX_RECORD_TABLE - 0x10);  /* free from the header */
    }
    GX_RECORD_TABLE = 0;
    GX_XFB_BLOCK[1] = 0;
    freeNewArrayBlock(GX_DYNAMIC_DATA, GX_XFB_BLOCK);       /* 2nd arg: r4 left over */
    GX_DYNAMIC_DATA = 0;
}

extern double __fabs(double);
#pragma scheduling invalid_target
void HomeMenu_beginFrame(void *alarm) {
    /* GX draw-sync callback: reset per-frame state, arm the FIFO break point,
     * and flag a sensor-threshold exceed once per enabled frame. */
    extern char s_floatEpsilon[];
    char fifoBuffer[0x80];
    int fifoReadPtr;
    int fifoWritePtr;
    float sampleValue;
#define sGxFifoFlushStart lbl_8055FDA4
#define sGxPendingBytes   lbl_8055FD9C
#define sGxDrawSyncCount  gGxDrawSyncCount
#define sRenderRequest    gRenderRequest
#define sSensorStatus     gGxFogState
#define sJitterThreshold  s_floatEpsilon
    drInvalidateVertexFormatCache();
    *(volatile unsigned char *)&sGxFrameActive = 1;
    sGxFifoFlushStart = gGxDynamicOffset;
    sGxPendingBytes = 0;
    sRenderRequest[0] = 1;
    gLastAppliedRecordHandle = -1;
    StackAlloc_reset();
    GXSetDrawSync();
    GXGetVtxDesc();
    GXGetCPUFifo(fifoBuffer);
    GXGetFifoPtrs(fifoBuffer, &fifoReadPtr, &fifoWritePtr);
    GXEnableBreakPt(fifoWritePtr);
    GXGetVtxDesc();
    GXInvalidateVtxCache();
    GXMiscInit(1);
    sGxDrawSyncCount += 1;
    if (sSensorStatus[0] == 0) {
        sampleValue = *(volatile float *)((unsigned char *)sSensorStatus + 0x10);
        if (!((float)__fabs((double)sampleValue) <= *(volatile float *)sJitterThreshold)) {
            sSensorStatus[0] = 1;
            sSensorStatus[0x1C] = 1;
        }
    }
#undef sGxFifoFlushStart
#undef sGxPendingBytes
#undef sGxDrawSyncCount
#undef sRenderRequest
#undef sSensorStatus
#undef sJitterThreshold
}
#pragma scheduling on
extern int GXGetFifoBase(void *);
extern int GXGetFifoSize(void *);
extern void GXGetVtxAttrFmtv(void);
extern int GXInit(int, int);
extern int VIConfigure(void *);
extern void gxInitDefaultRenderState(void);
#pragma push
#pragma dont_inline on
void GXReinit(void) {
    /* Rebuild GX after a draw-sync timeout or video change: reuse the current CPU
     * FIFO's base and size, reinitialize GX and the default render state, then
     * reapply the active video mode. */
    extern int gGxInitResult;
    extern void *gCurrentRenderMode;
    char fifoInfo[0x80];
    int fifoBase;
    int fifoSize;
    GXGetCPUFifo(fifoInfo);
    fifoBase = GXGetFifoBase(fifoInfo);
    fifoSize = GXGetFifoSize(fifoInfo);
    GXGetVtxAttrFmtv();
    gGxInitResult = GXInit(fifoBase, fifoSize);
    gxInitDefaultRenderState();
    VIConfigure(gCurrentRenderMode);
}

#pragma scheduling invalid_target
int HomeMenu_drawUIAndFlush(void) {
    /* Finish a GX frame: update the dynamic-data high-water mark, reset GX state,
     * flush the just-finished span of the display-list buffer (wrapping at
     * 0x177000), then busy-wait on the draw-sync done flag. If the timeout
     * counter exceeds 10, report an aborted frame and reinitialize GX before
     * disarming the break point. */
    extern unsigned int GX_DYNAMIC_HIGH_WATER;
    extern unsigned int lbl_8055FDA8;
    extern int gGxPrevDrawSyncCount;
    extern int lbl_8055FD38;
    extern unsigned char lbl_8055FD34;
    extern int gGxTimeoutTimeMs;
    extern char sAbortFrameWarningMsg[];
    extern void HomeMenu_setupGXForOverlay(void);
    extern int KERNEL_GetTimeMs(void);
    #define sGxSyncDone gGxSyncDone
    #define sGxTimeout lbl_8055FD38
    #define sGxBusy lbl_8055FD34
    #define sGxPendingBytes lbl_8055FD9C
    #define sGxFifoFlushStart lbl_8055FDA4
    #define sGxFifoFlushEnd lbl_8055FDA8
    int highWaterCandidate;
    int highWater;
    int flushEnd;
    int flushStart;
    HomeMenu_setupGXForOverlay();
    highWaterCandidate = (int)GX_DYNAMIC_OFFSET + (int)sGxPendingBytes;
    highWater = (int)GX_DYNAMIC_HIGH_WATER;
    GX_DYNAMIC_HIGH_WATER = highWaterCandidate > highWater ? (unsigned int)highWaterCandidate : (unsigned int)highWater;
    drRunDeferredSurfTransforms();
    GXGetVtxDesc();
    GXMiscInit(2);
    flushEnd = (int)GX_DYNAMIC_OFFSET;
    flushStart = sGxFifoFlushStart;
    sGxFifoFlushEnd = (unsigned int)flushEnd;
    if (flushStart < flushEnd) {
        DCFlushRange((void *)(GX_DYNAMIC_DATA + flushStart), (unsigned long)(flushEnd - flushStart));
    } else {
        DCFlushRange((void *)(GX_DYNAMIC_DATA + flushStart), (unsigned long)(0x177000 - flushStart));
        DCFlushRange((void *)GX_DYNAMIC_DATA, (unsigned long)sGxFifoFlushEnd);
    }
    sGxTimeout = 0;
    sGxBusy = 1;
    while (*(volatile unsigned char *)&sGxSyncDone == 0) {
        if (*(volatile int *)&sGxTimeout > 10) {
            OSReport(sAbortFrameWarningMsg);
            gxReportGPStatus();
            GXReinit();
            gxSetPerformanceMetrics(1);
            gGxTimeoutTimeMs = KERNEL_GetTimeMs();
            break;
        }
    }
    sGxBusy = 0;
    gGxPrevDrawSyncCount = (int)gGxDrawSyncCount - 1;
    GXDisableBreakPt();
}
#pragma scheduling on

#pragma pop

extern void HomeMenu_beginFrame(void*);
/* GX draw-sync alarm callback: begin a fresh frame by resetting per-frame state
   and arming the FIFO break point (HomeMenu_beginFrame), then flush the just-finished
   frame's dynamic-data buffer and disarm the break point (HomeMenu_drawUIAndFlush). */
/* GX draw-sync alarm callback: begin a fresh frame (reset GX state, arm the FIFO break point), then flush the finished frame and disarm the break point. */ /* GX draw-sync alarm callback: begin a fresh frame (reset GX state, arm the FIFO break point), then flush the finished frame and disarm the break point. */ void gxDrawSyncAlarm(void *alarm) {
    HomeMenu_beginFrame(alarm);
    HomeMenu_drawUIAndFlush();
}

extern unsigned long lbl_8055FD44;
extern unsigned long gGxRecordIndex;
extern void copyEfbToFramebuffer(void);
extern void gxSetViewportFromRenderTarget(void);
#pragma peephole off
/* Reset per-frame GX state at the end of a home-menu frame: clear the draw-sync
 * frame counter, run the display-copy/frame-swap and viewport setup, then clear
 * the dynamic-data ring index and the FIFO threshold-exceeded flag. */
void HomeMenu_endFrame(void) {
#define sFrameCounter  lbl_8055FD44
#define sDynDataIndex  gGxRecordIndex
#define sThresholdFlag sGxFrameActive
    int zero = 0;
    sFrameCounter = zero;
    gxStateResetNoopHook();
    copyEfbToFramebuffer();
    gxSetViewportFromRenderTarget();
    sDynDataIndex = zero;
    sThresholdFlag = zero;
#undef sFrameCounter
#undef sDynDataIndex
#undef sThresholdFlag
}
#pragma peephole reset
extern void *gGxDirtyStateMask;
#pragma push
#pragma dont_inline on
/* Force a full GX render-state rebuild by marking every state bit dirty. */
void gxMarkAllStateDirty(void) {
    gGxDirtyStateMask = (void *)-1;
}
#pragma pop

extern void *gxRenderStateFlags;
/* Set the cached GX render-state flags bitmask (depth test, colour/alpha
   updates, etc.); the dirty-state code compares it with lbl_8055FD74. */
/* Set the cached GX render-state flags bitmask (depth test, colour/alpha updates). */ void setGxRenderStateFlags(void* flags) {
    gxRenderStateFlags = flags;
}

/* Bump-allocate size bytes (rounded up to 32) from the GX dynamic-data display-list buffer; return the previous offset and advance it, wrapping back to the buffer start when the 0x177000-byte capacity would be exceeded. */ int gxAllocDisplayListBuffer(int size) {
    int newOffset;
    int oldOffset = GX_DYNAMIC_OFFSET;
    int alignedSize = (size + 0x1F) & ~0x1F;
    newOffset = oldOffset + alignedSize;
    if (newOffset <= 0x177000) {
        GX_DYNAMIC_OFFSET = newOffset;
        return GX_DYNAMIC_DATA + oldOffset;
    }
    GX_DYNAMIC_OFFSET = alignedSize;
    return GX_DYNAMIC_DATA;
}

#pragma dont_inline on
/* Out-of-line tail-branch thunk: allocate `size` bytes from the GX dynamic-data display-list buffer via gxAllocDisplayListBuffer. */
int gxAllocDisplayListBufferThunk(int size) {
    return gxAllocDisplayListBuffer(size);
}
#pragma dont_inline reset

/* Store the requested 16-bit GX blend mode (high byte = src factor, low byte = dst factor); gxApplyRequestedBlendMode compares it with the applied copy gAppliedBlendMode to rebuild the pipeline when they differ. */ void setRequestedBlendMode(unsigned short blendMode) {
    /* Store the requested 16-bit GX blend mode (high byte = src factor, low byte = dst factor).
       The pipeline rebuild (gxApplyRequestedBlendMode) compares this with the applied copy gAppliedBlendMode. */
    gRequestedBlendMode = blendMode;
}

#pragma scheduling on
/* Set the global fog color from its red, green and blue components (alpha 0 byte) and mark the fog state dirty. */
void gxSetFogColor(int red, int green, int blue)
{
    typedef struct { unsigned char r, g, b, a; } Color4;
    extern unsigned char gGxFogState[];
    Color4 color;
    color = ((Color4 (*)(int, int, int, int))gxPackRGBA)(red, green, blue, 0);
    gGxFogState[1] = color.r;
    gGxFogState[2] = color.g;
    gGxFogState[3] = color.b;
    gGxFogState[4] = color.a;
    gGxFogState[0x1C] = 1;
}
/* Set up a float interpolation in the GX state block (start +8, step +0x10, per-step increment +0xC), active only when |delta| exceeds the jitter threshold. */
/* Set up the view-range float interpolation in the GX state block (start +0x08, per-step increment +0x0C, delta +0x10); interpolate only when |delta| exceeds the float-epsilon threshold, otherwise snap to the end value. */ void setupViewRangeInterpolation(float startValue, float endValue, float delta) {
    extern unsigned char gGxFogState[];
    extern char s_floatEpsilon[];
    float absDelta = (float)__fabs((double)delta);
    ((float *)gGxFogState)[2] = startValue;
    if (!(absDelta <= *(float *)s_floatEpsilon)) {
        gGxFogState[0] = 1;
        ((float *)gGxFogState)[3] = startValue + ((endValue - startValue) / delta);
    } else {
        ((float *)gGxFogState)[3] = endValue;
        gGxFogState[0] = 0;
    }
    ((float *)gGxFogState)[4] = delta;
    gGxFogState[0x1C] = 1;
}
#pragma push
#pragma small_data off
extern __declspec(section ".data") char gPendingTevState[0x60];
#pragma opt_deadstores off
/* Sets the global TEV K1 alpha (opaque white) from a 0..1 float, clamped to 0..255, and marks the render state dirty. */ void gxSetGlobalAlpha(float alpha) {
    extern float lbl_80564FA8;
    extern float lbl_80564F88;
    extern char gPendingTevState[0x60];
    extern unsigned char gRenderRequest[];
    unsigned char *tev;
    float temp_f0;
    float var_f3;
    unsigned char temp_r6;
    GXColor color;

    temp_f0 = 255.5f * alpha;
    var_f3 = 255.0f;
    var_f3 = (var_f3 < (float)(int)temp_f0) ? var_f3 : (float)(int)temp_f0;
    var_f3 = (var_f3 > lbl_80564F88) ? var_f3 : lbl_80564F88;
    color.b = 0xFF;
    color.g = 0xFF;
    color.r = 0xFF;
    temp_r6 = (unsigned char)var_f3;
    color.a = temp_r6;
    tev = (unsigned char *)&gPendingTevState;
    tev[8] = temp_r6;
    tev[0x5C] = 1;
    ((void (*)(int, GXColor))GXSetTevColor)(1, color);
    gRenderRequest[0] = 1;
}
#pragma push
#pragma cplusplus on
#pragma push
#pragma cplusplus off
#pragma scheduling generic
/* Pending TEV color state block (gPendingTevState): two RGBA colors, then a
 * dirty flag at +0x5C that marks it for re-application. */
typedef struct GxPendingTevState {
    unsigned char color0[4];
    unsigned char color1[4];
    unsigned char pad[0x54];
    unsigned char dirty;
} GxPendingTevState;
/* Store the opaque RGB color into the pending TEV state's color1 slot (+4) and mark the block dirty. */ void gxSetPendingTevColor1(unsigned char r, unsigned char g, unsigned char b) {
    extern char gPendingTevState[0x60];
    GxPendingTevState *p = (GxPendingTevState *)&gPendingTevState;
    p->color1[0] = r;
    p->color1[1] = g;
    p->color1[2] = b;
    p->color1[3] = 0xFF;
    p->dirty = 1;
}
/* Counterpart of gxSetPendingTevColor1: stores RGB into the pending TEV state's color0 slot with alpha 0 and marks it dirty (setLightAmbientColor forwards here) */ void gxSetPendingTevColor0(unsigned char r, unsigned char g, unsigned char b) {
    extern char gPendingTevState[0x60];
    gPendingTevState[0] = r;
    gPendingTevState[1] = g;
    gPendingTevState[2] = b;
    gPendingTevState[3] = 0;
    gPendingTevState[0x5C] = 1;
}
#pragma scheduling generic
void gxSetDefaultLightDirection(float *p, float v) {
    extern char gPendingTevState[0x60];
    float z, y, x;
    float *out;
    do {
    x = p[0];
    out = (float *)gPendingTevState;
    y = p[1];
    z = p[2];
    out[3] = x;
    out[4] = y;
    out[5] = z;
    out[6] = v;
    gPendingTevState[0x5C] = 1;
    } while (0);
}
void gxApplyPendingClear(void);
#pragma push
#pragma paired off
#pragma paired_single off
#pragma scheduling invalid_target
/* Set the GX viewport rectangle (x, y, width, height) in the gGxParams block
 * (+0x1C..0x28).  When no texture-copy object is bound (gBoundTexObj == 0) the
 * vertical position and height are rescaled from the 480-line EFB into the
 * 448-line area (0.5 + 448*v/480; lbl_80564F94 = 0.5f, lbl_80564FB8 = 448.0f,
 * lbl_80564FBC = 480.0f).  Any pending full-screen clear is flushed first, then
 * the rectangle, the projection-update flag (+0x00), the pending-viewport flag
 * (+0x01) and the viewport aspect (width/height at +0x18) are stored. */
void gxSetViewportRect(int viewportX, int viewportY, int viewportWidth, int viewportHeight) {
    if (gBoundTexObj == 0) {
        viewportY = (int)(lbl_80564F94 + ((lbl_80564FB8 * (float)viewportY) / lbl_80564FBC));
        viewportHeight = (int)(lbl_80564F94 + ((lbl_80564FB8 * (float)viewportHeight) / lbl_80564FBC));
    }
    gxApplyPendingClear();
    *(int *)(gGxParams + 0x1C) = viewportX;
    *(int *)(gGxParams + 0x20) = viewportY;
    *(int *)(gGxParams + 0x24) = viewportWidth;
    *(int *)(gGxParams + 0x28) = viewportHeight;
    gGxParams[1] = 1;  /* pending-viewport flag, applied by gxApplyPendingViewport */
    gGxParams[0] = 1;  /* projection-needs-update flag, consumed by gxRebuildProjection */
    *(float *)(gGxParams + 0x18) = (float)viewportWidth / (float)viewportHeight;
}
#pragma scheduling on
#pragma paired_single reset
#pragma paired reset
#pragma pop

#pragma scheduling on
/* Set the home menu's screen fade: store the enable flag at gGxParams+0x2C/+0x2D and the ARGB color converted to RGBA bytes at +0x2E..+0x31. */ void HomeMenu_setFade(int argbColor, signed char fadeEnabled) {
    typedef struct { unsigned char r, g, b, a; } Color4;
    extern unsigned char gGxParams[];
    Color4 c;
    gGxParams[0x2d] = fadeEnabled;
    gGxParams[0x2c] = 1;
    c = ((Color4 (*)(unsigned int))gxArgbToRgba)((unsigned int)argbColor);
    gGxParams[0x31] = c.a;
    gGxParams[0x2e] = c.r;
    gGxParams[0x2f] = c.g;
    gGxParams[0x30] = c.b;
}

#pragma push
#pragma processor 750
#pragma scheduling on
/* Set the camera near/far planes, vertical FOV and aspect width in the graphics
 * parameter block; cache tan(fovY/2) and mirror near/far into the depth record. */
/* Store the camera near/far planes, vertical FOV and aspect width in the gGxParams projection block (plus cached tan(fov/2)) and mirror near/far into the fog/depth record. */ void gxSetProjectionParams(float nearZ, float farZ, float fovY, float aspectWidth)
{
  register unsigned char *params = gGxParams;
  register int one = 1;
  float tanHalfFov;
  float half = 0.5f;
  gGxParams[0] = one;
  *((float *) (params + 8)) = farZ;
  *((float *) (params + 0xc)) = fovY;
  *((float *) (params + 0x14)) = aspectWidth;
  *((float *) (params + 4)) = nearZ;
  tanHalfFov = __ieee754_tan(fovY * half);
  *((float *) (gGxFogState + 0x14)) = nearZ;
  *((float *) (params + 0x10)) = tanHalfFov;
  *((float *) (gGxFogState + 0x18)) = farZ;
  gGxFogState[0x1c] = one;
}

extern unsigned long lbl_804C56C0[];
extern float lbl_804C56F0[3];
extern float lbl_80564FC0;
extern void PSVECCrossProduct(float *, float *, float *);
extern float PSVECMag();
#pragma use_lmw_stmw off
void applyViewMatrixRecord(register float *matrix, float arg1)
{
  unsigned long *src = (unsigned long *) matrix;
  
  long t9;
  unsigned long t8;
  unsigned long t7;
  unsigned long t6;
  unsigned long t5;
  unsigned long t4;
  unsigned long t3;
  unsigned long t2;
  unsigned long t1;
  unsigned long t0;
  float sp[3];
  float mag;
  float scale;
  unsigned long t11;
  do { drRunDeferredSurfTransforms(); } while (0);
  t0 = src[0];
  if (1)
  {
    t1 = src[1];
    lbl_804C56C0[0] = t0;
    t2 = src[2]; t3 = src[3]; t4 = src[4]; t5 = src[5];
    t6 = src[6]; t7 = src[7]; t8 = src[8]; t9 = src[9];
    t0 = src[10]; t11 = src[11];
    lbl_804C56C0[1] = t1; lbl_804C56C0[2] = t2; lbl_804C56C0[3] = t3;
  }
  lbl_804C56C0[4] = t4; lbl_804C56C0[5] = t5; lbl_804C56C0[6] = t6; lbl_804C56C0[7] = t7;
  lbl_804C56C0[8] = t8; lbl_804C56C0[9] = t9; lbl_804C56C0[11] = t11; lbl_804C56C0[10] = t0;
  sp[0] = 0.0f; sp[1] = 1.0f; sp[2] = 0.0f;
  PSVECCrossProduct(sp, matrix + 6, lbl_804C56F0);
  mag = PSVECMag(lbl_804C56F0);
  mag = (mag > 0.05f) ? (mag) : (0.05f);
  scale = 1.0f / mag;
  gXformDirty = 1;
  lbl_804C56F0[0] = lbl_804C56F0[0] * scale;
  lbl_804C56F0[1] = lbl_804C56F0[1] * scale;
  lbl_804C56F0[2] = lbl_804C56F0[2] * scale;
}
#pragma use_lmw_stmw reset

#pragma pop
extern void *gGxStateBlock;
extern void* gxStateTexObj(void);
extern void gxLoadDefaultIndTexMtx(void);
/* Set the global GX state block pointer (holds a GXTexObj at +0x24, read by gxGetIndirectTexObj); 0 clears it. */
void gxSetDrawState(void* stateBlock) {
    gGxStateBlock = stateBlock;
}

#pragma push
#pragma opt_lifetimes on
  /** Allocates the next transform record (0x4C bytes) from gGxRecordTable: copies the
   * 12-float view matrix from `matrix`, snapshots the pending TEV-color/default-light
   * block (gPendingTevState: colors at +0..8, light direction at +0xC..0x18), and
   * returns the 1-based handle, or 0 when the 0x800-entry table is full;
   * gxApplyTransformRecord later writes the record back into gViewMtx and that block.
   * The matrix copy is interleaved even/odd through word0/word6, oddWord and slot so
   * the compiler keeps two load registers live, as the original did. */
int gxAllocTransformRecord(const void *matrix)
{
  struct GxVec3 { float v[3]; };
  unsigned int oddWord;
  extern unsigned long gGxRecordIndex;
  extern void *gGxRecordTable;
  register unsigned int *src;
  register unsigned char *out;
  unsigned int word0;
  unsigned int word2;
  unsigned int word4;
  unsigned int word6;
  register unsigned char *lightState;
  int slot;
  int nextSlot;
  unsigned char *record;
  unsigned int firstWord;
  
  slot = (int) gGxRecordIndex;
  if (slot >= 0x800)
  {
    return 0;
  }
  record = ((unsigned char *) gGxRecordTable) + (slot * 0x4C);
  src = (unsigned int *) matrix;
  firstWord = src[0];
  oddWord = src[1];
  out = record;
  word0 = firstWord;firstWord=0;
  nextSlot = slot + 1;
  gGxRecordIndex = nextSlot;
  *((unsigned int *) (out + 0)) = word0;
  slot = src[2];
  *((unsigned int *) (out + 4)) = oddWord;
  word2 = src[3];
  *((unsigned int *) (out + 8)) = slot;
  oddWord = src[4];
  *((unsigned int *) (out + 12)) = word2;
  slot = src[5];
  *((unsigned int *) (out + 16)) = oddWord;
  word4 = src[6];
  *((unsigned int *) (out + 20)) = slot;
  oddWord = src[7];
  *((unsigned int *) (out + 24)) = word4;
  slot = src[8];
  *((unsigned int *) (out + 28)) = oddWord;
  word6 = src[9];
  *((unsigned int *) (out + 32)) = slot;
  oddWord = src[10];
  *((unsigned int *) (out + 36)) = word6;
  slot = src[11];
  *((unsigned int *) (out + 40)) = oddWord;
  *((unsigned int *) (out + 44)) = slot;
  lightState = ((unsigned char *) (&gPendingTevState)) - 1;
  out[0x30] = *(++lightState);
  out[0x31] = lightState[1];
  out[0x32] = lightState[2];
  out[0x33] = lightState[3];
  out[0x34] = lightState[4];
  out[0x35] = lightState[5];
  out[0x36] = lightState[6];
  out[0x37] = lightState[7];
  out[0x38] = lightState[8];
  *((struct GxVec3 *) (out + 0x3C)) = *((struct GxVec3 *) (lightState + 12));
  *((float *) (out + 0x48)) = *((float *) (lightState + 24));
  return nextSlot;
}
#pragma pop
  /** Applies a transform record allocated by gxAllocTransformRecord: writes the record's
   *  rotation/translation into gViewMtx and copies the record's TEV-color/light-state
   *  block back into gPendingTevState (setting its dirty flags). Handle 0 restores the
   *  identity matrix instead; the last applied handle is remembered so repeat calls are
   *  no-ops. Both paths mark gXformDirty so the renderer reloads the view matrix.
   *  (lbl_80564F8C is 1.0f and lbl_80564F88 is 0.0f in .sdata2.) */
  void gxApplyTransformRecord(int handle)
  {
    float identity[12];
    if (((unsigned) handle) == ((unsigned) gLastAppliedRecordHandle))
    {
      return;
    }
    if (handle != 0)
    {
      struct GxMat33 { float m[9]; };
      struct GxVec3 { float v[3]; };
      struct GxXform { struct GxMat33 rot; struct GxVec3 pos; };
      struct GxRec {
        struct GxMat33 rot;
        struct GxVec3 pos;
        unsigned char b[9];
        unsigned char pad[3];
        struct GxVec3 vec;
        float f48;
      };
      struct GxLightState {
        unsigned char b[9];
        unsigned char pad[3];
        struct GxVec3 vec;
        float f18;
        unsigned char pad2[0x40];
        unsigned char dirty;
      };
      struct GxRec *rec = ((struct GxRec *) gGxRecordTable) + (handle - 1);
      struct GxXform *dst = (struct GxXform *) gViewMtx;
      struct GxLightState *ls = (struct GxLightState *) (&gPendingTevState);
      unsigned char *temp;
      dst->rot = rec->rot;
      dst->pos = rec->pos;
      gXformDirty = 1;
      temp = ls->b;
      temp[0] = rec->b[0];
      ls->b[1] = rec->b[1];
      ls->b[2] = rec->b[2];
      ls->b[3] = rec->b[3];
      ls->b[4] = rec->b[4];
      ls->b[5] = rec->b[5];
      ls->b[6] = rec->b[6];
      ls->b[7] = rec->b[7];
      ls->b[8] = rec->b[8];
      ls->vec = rec->vec;
      ls->f18 = rec->f48;
      ls->dirty = 1;
    }
    else
    {
      float *srcWords = identity;
      int *dstWords = (int *) gViewMtx;
      identity[0] = lbl_80564F8C; identity[1] = lbl_80564F88;
      identity[2] = lbl_80564F88; identity[3] = lbl_80564F88;
      identity[4] = lbl_80564F8C; identity[5] = lbl_80564F88;
      identity[6] = lbl_80564F88; identity[7] = lbl_80564F88;
      identity[8] = lbl_80564F8C; identity[9] = lbl_80564F88;
      identity[10] = lbl_80564F88; identity[11] = lbl_80564F88;
      *(dstWords++) = ((int *) srcWords)[0];
      *(dstWords++) = ((int *) srcWords)[1];
      *(dstWords++) = ((int *) srcWords)[2];
      *(dstWords++) = ((int *) srcWords)[3];
      *(dstWords++) = ((int *) srcWords)[4];
      *(dstWords++) = ((int *) srcWords)[5];
      *(dstWords++) = ((int *) srcWords)[6];
      *(dstWords++) = ((int *) srcWords)[7];
      *(dstWords++) = ((int *) srcWords)[8];
      *(dstWords++) = ((int *) srcWords)[9];
      *(dstWords++) = ((int *) srcWords)[10];
      *dstWords = ((int *) srcWords)[11];
      gXformDirty = 1;
    }
    gLastAppliedRecordHandle = handle;
  }
/* Screenshot hotkey handler: aborts an in-progress capture, otherwise stores the output filename, flags the capture pending, and optionally starts the tile-capture sweep immediately. */ void requestScreenshot(char *filename, int immediate)
{
  extern unsigned long tileCaptureIndex;
  extern int gTileGridWidth;
  extern int gTileGridHeight;
  extern signed char tileCaptureActive;
  extern unsigned char tileCaptureFilename[];
  extern int gXfbBlock[];
  extern char msgAbortingScreenshot[];
  extern char msgTakingScreenshot[];
  extern void Abend_Log(const char *, ...);
  unsigned char *src = (unsigned char *) filename;
  register unsigned char c;
  register int count;
  register unsigned char *dst;
  if (((int) tileCaptureIndex) >= 0)
  {
    Abend_Log(msgAbortingScreenshot);
    tileCaptureIndex = gTileGridWidth * gTileGridHeight;
    return;
  }
  tileCaptureActive = 1;
  dst = tileCaptureFilename;
  count = 0x100;
  goto copy;
  dec:
  count -= 1;

  if (count > 0)
  {
    goto copy;
  }
  dst[-1] = 0;
  goto done;
  copy:
  c = *src;

  src += 1;
  *dst = c;
  dst += 1;
  if (((signed char) c) != 0)
  {
    goto dec;
  }
  done:
  if (immediate != 0)
  {
    Abend_Log(msgTakingScreenshot, gTileGridWidth * gXfbBlock[2], gTileGridHeight * gXfbBlock[3]);
    tileCaptureIndex = 0;
  }

}
extern unsigned char gRenderEnabled;
extern int GXSetCullMode(int);
extern void GXLoadTexMtxImm(void *, unsigned int, unsigned char);
extern int gTileGridWidth;
extern int gTileGridHeight;
extern signed char tileCaptureActive;
extern unsigned char gTileGridMode;
extern int lbl_8055D10C;
extern int lbl_8055FDC0;
extern int lbl_8055FDC4;
extern float lbl_80564F80;
extern char gxMessageStrings[];
extern int gXfbBlock[];
extern unsigned char tileCaptureFilename[];
void writeCaptureHeader(int, short, short);
void movieRenderNoopHook(void);
int KERNEL_GetTimeMs(void);
void Abend_Log(const char *, ...);
void closeFileHandle(int *);
int FileOpenSecondary(unsigned char *);
/* Configure the tiled offscreen-render grid: set its column count, row count and mode flag. */
/* Set the tiled movie-render grid: number of columns, rows and the mode byte that controls whether a header is written before the tiles. */ void gxSetTileGrid(int columns, int rows, unsigned char mode) {
#define tileGridWidth gTileGridWidth
#define tileGridHeight gTileGridHeight
#define tileModeFlag gTileGridMode
    tileModeFlag = mode;
    tileGridWidth = (unsigned long)columns;
    tileGridHeight = (unsigned long)rows;
#undef tileGridWidth
#undef tileGridHeight
#undef tileModeFlag
}

/* Sets the GX render-enable flag that renderGameFrame clears just before the end-of-frame flush and restores after. */
void setRenderEnabled(unsigned char enabled) {
    gRenderEnabled = enabled;
}

/* Map the app's cull-mode selector (1 front, 2 back, 0 or other none) to a GX cull mode and apply it via GXSetCullMode. */
void gxApplyCullMode(int cullMode) {
    int gxCullMode;
    switch (cullMode) {
    case 1:
        gxCullMode = GX_CULL_FRONT;
        break;
    case 2:
        gxCullMode = GX_CULL_BACK;
        break;
    case 0:
        gxCullMode = GX_CULL_NONE;
        break;
    default:
        gxCullMode = GX_CULL_NONE;
        break;
    }
    GXSetCullMode(gxCullMode);
}

/* No-op draw callback (compiles to a bare return).  The tile-capture stepper
   calls it with a texture id, a tile's x/y offset and the frame/tile extents
   while writing tiles; the arguments are unused in this build. */
/* No-op draw callback the tile-capture stepper invokes per tile; its texture id, offset and extent arguments are unused in this build. */ void tileCaptureNoopDraw(int tex, int x, int y, int width, int height, int tileSize) {
}

#pragma use_lmw_stmw on
/* Write the 18-byte header for the tile-capture file opened by processTileCapture:
   format byte 2, then big-endian 16-bit width and height (the per-word byte
   swaps turn the little-endian stores into big-endian), and a 0x18 tag at
   offset 16. */
void writeCaptureHeader(int fileHandle, short width, short height) {
    extern int File_writeExact(int, unsigned char *, int);
    unsigned char header[0x12];
    memset(header, 0, sizeof(header));
    *(unsigned short *)(header + 8) = 0;
    *(unsigned short *)(header + 10) = 0;
    *(unsigned short *)(header + 12) = width;
    *(unsigned short *)(header + 14) = height;
    header[0] = 0;
    header[1] = 0;
    header[2] = 2;
    header[16] = 0x18;
    header[17] = 0;
    { unsigned char t = header[8]; header[8] = header[9]; header[9] = t; }
    { unsigned char t = header[10]; header[10] = header[11]; header[11] = t; }
    { unsigned char t = header[12]; header[12] = header[13]; header[13] = t; }
    { unsigned char t = header[14]; header[14] = header[15]; header[15] = t; }
    File_writeExact(fileHandle, header, sizeof(header));
}
/* No-op hook in the tiled movie renderer (processTileCapture): called when its tile
   counter has been reset to -1 (movie playback stopped); nothing to clean up. */
/* No-op hook in the tiled movie renderer: called when its tile counter has been reset to -1 (movie playback stopped); nothing to clean up. */ void movieRenderNoopHook(void) {
}

void processTileCapture(void) {
    char *base = gxMessageStrings;
    int temp_r0, div, rem, val;
    union { double d; unsigned int w[2]; } cvt;
    if ((unsigned char)tileCaptureActive == 0) return;
    if ((long)tileCaptureIndex < 0) {
        tileCaptureActive = 0;
        ((void (*)(void))movieRenderNoopHook)();
        return;
    }
    temp_r0 = lbl_8055FDC0 + 1;
    lbl_8055FDC0 = temp_r0;
    if (temp_r0 > 2) {
        lbl_8055FDC0 = 0;
        if (tileCaptureIndex == 0) {
            int r = FileOpenSecondary(tileCaptureFilename);
            lbl_8055D10C = r;
            if (r == -1) {
                Abend_Log(base + 0x428, tileCaptureFilename);
                tileCaptureActive = 0;
                tileCaptureIndex = -1;
                return;
            }
            lbl_8055FDC4 = KERNEL_GetTimeMs();
            Abend_Log(base + 0x43C, tileCaptureFilename);
            if (gTileGridMode == 0) {
                ((void (*)(int, int, int))writeCaptureHeader)(lbl_8055D10C,
                    gXfbBlock[2] * gTileGridWidth, gXfbBlock[3] * gTileGridHeight);
            }
        }
        if ((int)tileCaptureIndex < gTileGridWidth * gTileGridHeight) {
            rem = (int)tileCaptureIndex % gTileGridWidth;
            div = (int)tileCaptureIndex / gTileGridWidth;
            Abend_Log(base + 0x458, (char *)(tileCaptureIndex + 1));
            ((void (*)(int,int,int,int,int,int))tileCaptureNoopDraw)(lbl_8055D10C, gXfbBlock[2] * rem, gXfbBlock[3] * div,
                        gXfbBlock[2] * gTileGridWidth, gXfbBlock[3] * gTileGridHeight,
                        gXfbBlock[2]);
            tileCaptureIndex++;
        }
        if ((long)tileCaptureIndex >= (long)(gTileGridWidth * gTileGridHeight)) {
            tileCaptureActive = 0;
            tileCaptureIndex = -1;
            closeFileHandle(&lbl_8055D10C);
            lbl_8055D10C = -1;
            {
                float sec;
                val = KERNEL_GetTimeMs();
                sec = lbl_80564F80 * (float)(val - lbl_8055FDC4);
                Abend_Log(base + 0x468, tileCaptureFilename, lbl_8055FDC4, sec);
            }
        }
    }
}

/* Set the GX viewport to the current render target's full extent (jittered per VI field when the target enables jitter), then invalidate the vertex and texture caches. */ void gxSetViewportFromRenderTarget(void) {
    /* Set the GX viewport from the current render target: jittered by the next
     * field when the target enables it, otherwise plain; then invalidate the
     * vertex and texture caches. */
    extern void GXInvalidateTexAll(void);
    unsigned char *renderTarget = (unsigned char *)gCurrentRenderMode;
    unsigned short width;
    unsigned short height;
    unsigned long viField;

    if (renderTarget[0x18]) {
        viField = VIGetNextField();
        width = *(unsigned short *)(renderTarget + 4);
        height = *(unsigned short *)(renderTarget + 6);
        ((void (*)(unsigned long, float, float, float, float, float, float))GXSetViewportJitter)(viField, lbl_80564F88, lbl_80564F88, (float)width, (float)height, lbl_80564F88, lbl_80564F8C);
    } else {
        width = *(unsigned short *)(renderTarget + 4);
        height = *(unsigned short *)(renderTarget + 6);
        ((void (*)(float, float, float, float, float, float))GXSetViewport)(lbl_80564F88, lbl_80564F88, (float)width, (float)height, lbl_80564F88, lbl_80564F8C);
    }
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}

extern void GXSetColorUpdate(unsigned char);
extern float GXGetYScaleFactor(unsigned short, unsigned short);
extern unsigned int GXSetDispCopyYScale(float);
extern void GXSetDispCopySrc(int, int, int, int);
extern void GXSetDispCopyDst(unsigned short, unsigned short);
extern void GXSetCopyFilter(unsigned char, unsigned char *, unsigned char, unsigned char *);
extern void GXCopyDisp(void *, int);
extern void processTileCapture(void);
extern void gxMarkAllStateDirty(void);
void copyEfbToFramebuffer(void) {
    extern int gBlackFrameCountdown, gViFrameCount;
    extern unsigned int lbl_8055FD74;
    extern unsigned char lbl_8055D0C4;
    extern void *gCurrentRenderMode;
    extern int gXfbBlock[];
    unsigned short temp_r31;
    int temp_r30 = 0;
    unsigned char *display;

    gViFrameCount = temp_r30;
    GXSetZMode(1, 3, 1);
    GXSetColorUpdate(1);
    processTileCapture();
    GXSetColorUpdate(lbl_8055D0C4);
    lbl_8055FD74 |= 1;
    GXSetZMode(1, 7, 1);
    lbl_8055FD74 = (lbl_8055FD74 | 2) & ~4U;
    temp_r31 = (unsigned short)GXSetDispCopyYScale(
        GXGetYScaleFactor(*(unsigned short *)((unsigned char *)gCurrentRenderMode + 6),
                          *(unsigned short *)((unsigned char *)gCurrentRenderMode + 8)));
    GXSetDispCopySrc(0, 0, *(unsigned short *)((display = (unsigned char *)gCurrentRenderMode) + 4), *(unsigned short *)(display + 6));
    GXSetDispCopyDst(*(unsigned short *)((unsigned char *)gCurrentRenderMode + 4), temp_r31);
    GXSetCopyFilter(*((unsigned char *)gCurrentRenderMode + 0x19),
                    (unsigned char *)gCurrentRenderMode + 0x1A, 1,
                    (unsigned char *)gCurrentRenderMode + 0x32);
    GXCopyDisp((void *)gXfbBlock[1], 1);
    VISetNextFrameBuffer((void *)gXfbBlock[1]);
    if (gBlackFrameCountdown > 0) {
        gBlackFrameCountdown -= 1;
        VISetBlack(1);
    } else {
        gBlackFrameCountdown = temp_r30;
        VISetBlack(0);
    }
    VIFlush();
    gXfbBlock[1] = gXfbBlock[0];
    gxMarkAllStateDirty();
}

#pragma scheduling off
/* Transpose a 4x3 transform matrix (four (x,y,z) rows) into a GX 3x4 position
 * matrix, negating the z row for the GX coordinate convention. */
/* Transpose a 4x3 transform matrix (four (x,y,z) rows) into a GX 3x4 position matrix, negating the z row for the GX coordinate convention. */ int transformToGXPosMtx(void *posMtx, void *transform) {
    float negZ3, y3, x3, negZ2, y2, x2, negZ1, y1, x1, negZ0, y0, x0;
    float z0, z3, z2, z1;
    z0 = *(float *)((unsigned char *)transform + 8);
    z1 = *(float *)((unsigned char *)transform + 0x14);
    negZ0 = -z0;
    z2 = *(float *)((unsigned char *)transform + 0x20);
    z3 = *(float *)((unsigned char *)transform + 0x2c);
    negZ1 = -z1;
    negZ2 = -z2;
    negZ3 = -z3;
    x0 = *(float *)((unsigned char *)transform + 0);
    y0 = *(float *)((unsigned char *)transform + 4);
    x1 = *(float *)((unsigned char *)transform + 0xc);
    y1 = *(float *)((unsigned char *)transform + 0x10);
    x2 = *(float *)((unsigned char *)transform + 0x18);
    y2 = *(float *)((unsigned char *)transform + 0x1c);
    x3 = *(float *)((unsigned char *)transform + 0x24);
    y3 = *(float *)((unsigned char *)transform + 0x28);
    *(float *)((unsigned char *)posMtx + 0) = x0;
    *(float *)((unsigned char *)posMtx + 0x10) = y0;
    *(float *)((unsigned char *)posMtx + 0x20) = negZ0;
    *(float *)((unsigned char *)posMtx + 4) = x1;
    *(float *)((unsigned char *)posMtx + 0x14) = y1;
    *(float *)((unsigned char *)posMtx + 0x24) = negZ1;
    *(float *)((unsigned char *)posMtx + 8) = x2;
    *(float *)((unsigned char *)posMtx + 0x18) = y2;
    *(float *)((unsigned char *)posMtx + 0x28) = negZ2;
    *(float *)((unsigned char *)posMtx + 0xc) = x3;
    *(float *)((unsigned char *)posMtx + 0x1c) = y3;
    *(float *)((unsigned char *)posMtx + 0x2c) = negZ3;
}
#pragma scheduling on

extern float lbl_80564F94;
extern unsigned char gViewMtx[];
extern unsigned char gBiasTexMtx[];
extern void GXSetAlphaCompare(int, unsigned char, int, int, int);
extern void GXSetZMode(int, int, int);
extern unsigned char gAlphaCompareRef;
/* Configure alpha compare and Z-write state for a transparent (mode 0) or
 * opaque (mode 1) drawing pass; the compare reference is the cached per-texture
 * alpha-ref value (gAlphaCompareRef). */
void drSetPassAlphaZState(int mode) {
    if (mode == 0) {
        GXSetAlphaCompare(3, gAlphaCompareRef, 1, 0, 0);
        GXSetZMode(1, 3, 0);
    } else if (mode == 1) {
        GXSetAlphaCompare(4, gAlphaCompareRef, 1, 0, 0);
        GXSetZMode(1, 3, 1);
    }
}

#pragma dont_inline gxRemapBlendFactor
int gxRemapBlendFactor(int factor) {
    /* Map an engine packed blend-mode factor to a GX blend factor: DSTCLR/INVDSTCLR (8/9) are not valid GX factors, so use SRCCLR/INVSRCCLR (2/3); other factors pass through. */
    switch (factor) {
    case 8:
        return GX_BL_SRCCLR;
    case 9:
        return GX_BL_INVSRCCLR;
    default:
        return factor;
    }
}

#pragma push
#pragma dont_inline on
typedef struct {
    unsigned char c0, c1, c2, c3;
    unsigned char c4, c5, c6, c7, c8;
    unsigned char pad09[3];
    float p0, p1, p2, scale;
    unsigned char obj[0x40];
    unsigned char enabled;
} LightRec802D0EEC;
typedef struct {
    unsigned char c0, c1, c2, c3, c4;
    unsigned char pad05[3];
    float p0, p1, pad10, p2, p3;
    unsigned char enabled;
    unsigned char pad1D[3];
} FogRec802D0EEC;
#define GX_BSS_STRUCTS_DEFINED
typedef struct {
    unsigned char r, g, b, a;
} GXColor802D0EEC;
typedef struct DefaultLight_802D18E8 {
    /* 0x00 */ unsigned char c[4];
    /* 0x04 */ unsigned char pad[8];
    /* 0x0C */ float pos[3];
    /* 0x18 */ float strength;
} DefaultLight_802D18E8;
typedef struct ClearState_802D2218 {
    /* 0x00 */ unsigned char dirty;
    /* 0x01 */ unsigned char pad01[0x23];
    /* 0x24 */ int width;
    /* 0x28 */ int height;
    /* 0x2C */ unsigned char clearZ;
    /* 0x2D */ unsigned char clearColor;
    /* 0x2E */ unsigned char color[4];
    /* 0x32 */ unsigned char pad32[6];
} ClearState_802D2218;
static ClearState_802D2218 sClearState_802D2218;
static unsigned char sFogState_802D2218[0x20];
static DefaultLight_802D18E8 sDefaultLight_802D18E8;
static void BssOrder_802D0EEC(void) {
    sClearState_802D2218.dirty = 0;
    sFogState_802D2218[0] = 0;
    sDefaultLight_802D18E8.c[0] = 0;
}
typedef struct {
    unsigned char raw[0x4160];
    FogRec802D0EEC fog;
    LightRec802D0EEC light;
} GXState802D0EEC;

void gxSyncRenderState(void) {
    unsigned char __repair_narrow_0;
    unsigned char __repair_narrow_1;
    unsigned char __repair_narrow_2;
    extern unsigned int lbl_8055FD74;
    extern unsigned int gTevColor2;
    extern unsigned char gGxIntParamsPending;
    extern int gGxIntParams[];
    extern float lbl_80564FC4;
    extern unsigned short gNoBlendMode;
    extern unsigned short gAppliedBlendMode;
    extern unsigned char lbl_8055FD84;
    extern void GXInitLightPos(void *, float, float, float);
    extern void GXInitLightColor(void *, unsigned char *);
    extern void GXInitLightDistAttn_Internal(void *, float, float, int);
    extern void GXLoadLightObjImm(void *, unsigned int);
    extern void GXSetChanMatColor_Internal(int, void *);
    extern void GXSetChanAmbColor_Internal(int, void *);
    extern void GXSetChanCtrl(int, int, int, int, unsigned int, int, int);

    float lightPos[3];
    GXColor whiteColor;
    GXColor blackColor;
    unsigned int diff;
    int lo, hi;
    float scale;

    if ((unsigned char)sSkipRenderStateSync != 0)
        return;

    diff = (unsigned int)gGxDirtyStateMask | ((unsigned int)gxRenderStateFlags ^ lbl_8055FD74);
    gGxDirtyStateMask = 0;
    if (diff != 0) {
        if (diff & 6) {
            if ((unsigned int)gxRenderStateFlags & 6) {
                int zsrc = ((unsigned int)gxRenderStateFlags >> 1) & 1;
                GXSetZMode(1, ((unsigned int)gxRenderStateFlags & 4) ? 3 : 7, zsrc);
            } else {
                GXSetZMode(0, 7, 0);
            }
        }
        if (diff & 1)
            GXSetColorUpdate((unsigned char)((unsigned int)gxRenderStateFlags & 1));
        if (diff & 0x10)
            GXSetAlphaUpdate((unsigned char)(((unsigned int)gxRenderStateFlags >> 4) & 1));
        if (diff & 0x20) {
            ((void (*)(int, GXColor))GXSetTevColor)(2, *(GXColor *)&gTevColor2);
        }
        if (diff & 0x40) {
            if ((unsigned int)gxRenderStateFlags & 0x40) {
                GXSetDstAlpha(0, 0);
                GXSetAlphaCompare(7, 0, 1, 0, 0);
            } else {
                GXSetDstAlpha(1, lbl_8055FD60);
                gxResetAlphaCompare();
            }
            sBssGap_B0_802CF850[0] = 1;
        }
        if (diff & 0x80) {
            if (gRequestedBlendMode == gNoBlendMode) {
                GXSetBlendMode(0, 0, 0, 5);
            } else {
                hi = (int)gRequestedBlendMode >> 8;
                lo = gxRemapBlendFactor((int)gRequestedBlendMode & 0xFF);
                GXSetBlendMode(1, gxRemapBlendFactor(hi), lo, 5);
            }
            gAppliedBlendMode = gRequestedBlendMode;
            sBssGap_B0_802CF850[0] = 1;
        }
        if (diff & 0x100)
            sBssGap_B0_802CF850[0] = 1;
        lbl_8055FD74 = (unsigned int)gxRenderStateFlags;
    }

    if (gAlphaCompareRef != gAlphaCompareAppliedRef) {
        GXSetAlphaCompare(4, gAlphaCompareRef, 1, 0, 0);
        gAlphaCompareAppliedRef = gAlphaCompareRef;
    }

    if (gRequestedBlendMode != gAppliedBlendMode) {
        if (gRequestedBlendMode == gNoBlendMode) {
            GXSetBlendMode(0, 0, 0, 5);
        } else {
            int hi2 = (int)gRequestedBlendMode >> 8;
            int lo2 = gxRemapBlendFactor((int)gRequestedBlendMode & 0xFF);
            GXSetBlendMode(1, gxRemapBlendFactor(hi2), lo2, 5);
        }
        gAppliedBlendMode = gRequestedBlendMode;
        sBssGap_B0_802CF850[0] = 1;
    }

    if (gGxIntParamsPending != 0) {
        ((void (*)(int, GXColor))GXSetTevColor)(
            3, ((GXColor (*)(unsigned int))gxArgbToRgba)(gGxIntParams[1]));
        gGxIntParamsPending = 0;
    }

    if (((FogRec802D0EEC *)sFogState_802D2218)->enabled != 0) {
        ((FogRec802D0EEC *)sFogState_802D2218)->enabled = 0;
        ((void (*)(int, GXColor, float, float, float, float))GXSetFog)(
            ((FogRec802D0EEC *)sFogState_802D2218)->c0 ? 2 : 0,
            *(GXColor *)&((FogRec802D0EEC *)sFogState_802D2218)->c1,
            ((FogRec802D0EEC *)sFogState_802D2218)->p0,
            ((FogRec802D0EEC *)sFogState_802D2218)->p1,
            ((FogRec802D0EEC *)sFogState_802D2218)->p2,
            ((FogRec802D0EEC *)sFogState_802D2218)->p3);
    }

    if (((LightRec802D0EEC *)&sDefaultLight_802D18E8)->enabled != 0) {
        GXColor lightColor;
        ((LightRec802D0EEC *)&sDefaultLight_802D18E8)->enabled = 0;
        whiteColor = ((GXColor (*)(int, int, int, int))gxPackRGBA)(0xFF, 0xFF, 0xFF, 0xFF);
        blackColor = ((GXColor (*)(int, int, int, int))gxPackRGBA)(0, 0, 0, 0xFF);
        lightPos[0] = ((LightRec802D0EEC *)&sDefaultLight_802D18E8)->p0 * lbl_80564FC4;
        lightPos[1] = ((LightRec802D0EEC *)&sDefaultLight_802D18E8)->p1 * lbl_80564FC4;
        lightPos[2] = ((LightRec802D0EEC *)&sDefaultLight_802D18E8)->p2 * lbl_80564FC4;
        GXInitLightPos(((LightRec802D0EEC *)&sDefaultLight_802D18E8)->obj,
            lightPos[0], lightPos[1], -lightPos[2]);
        scale = ((LightRec802D0EEC *)&sDefaultLight_802D18E8)->scale;
        __repair_narrow_0 = (unsigned char)(int)(scale * (float)((LightRec802D0EEC *)&sDefaultLight_802D18E8)->c0);
        __repair_narrow_1 = (unsigned char)(int)(scale * (float)((LightRec802D0EEC *)&sDefaultLight_802D18E8)->c1);
        __repair_narrow_2 = (unsigned char)(int)(scale * (float)((LightRec802D0EEC *)&sDefaultLight_802D18E8)->c2);
        lightColor.a = ((LightRec802D0EEC *)&sDefaultLight_802D18E8)->c3;
        lightColor.r = __repair_narrow_0;
        lightColor.g = __repair_narrow_1;
        lightColor.b = __repair_narrow_2;
        ((void (*)(void *, GXColor))GXInitLightColor)(
            ((LightRec802D0EEC *)&sDefaultLight_802D18E8)->obj, lightColor);
        ((void (*)(void *, float, float, int))GXInitLightDistAttn_Internal)(
            ((LightRec802D0EEC *)&sDefaultLight_802D18E8)->obj, lbl_80564F8C, lbl_80564F8C, 0);
        GXLoadLightObjImm(((LightRec802D0EEC *)&sDefaultLight_802D18E8)->obj, 1);
        ((void (*)(int, GXColor))GXSetChanMatColor_Internal)(0, whiteColor);
        ((void (*)(int, GXColor))GXSetChanMatColor_Internal)(
            2, ((GXColor (*)(int, int, int, int))gxPackRGBA)(
                   0, 0, 0, ((LightRec802D0EEC *)&sDefaultLight_802D18E8)->c8));
        ((void (*)(int, GXColor))GXSetChanAmbColor_Internal)(
            0, *(GXColor *)&((LightRec802D0EEC *)&sDefaultLight_802D18E8)->c4);
        ((void (*)(int, GXColor))GXSetChanAmbColor_Internal)(2, blackColor);
    }

    if ((unsigned int)(unsigned char)gLightingEnabled != (unsigned int)lbl_8055FD85 ||
        lbl_8055FD84 != 0) {
        lbl_8055FD84 = 0;
        lbl_8055FD85 = gLightingEnabled;
        if (*(int *)(sBssGap_B0_802CF850 + 4) == 0)
            sBssGap_B0_802CF850[0] = 1;
        GXSetNumChans(1);
        if ((unsigned char)gLightingEnabled != 0) {
            GXSetChanCtrl(0, 1, 0, 0, 1, 2, 2);
            GXSetChanCtrl(2, 0, 0, 0, 0, 0, 2);
        } else {
            GXSetChanCtrl(0, 0, 1, 1, 0, 0, 2);
            GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
        }
    }
}
#pragma pop
extern unsigned short gNoBlendMode;
extern unsigned short gAppliedBlendMode;

#pragma push
#pragma processor 750
extern void C_MTXPerspective(void *, float, float, float, float);
extern double atan(double);
#pragma push
#pragma processor 750
/* Rebuild and upload the GX perspective projection from the camera settings in
 * the graphics parameter block gGxParams (+0x00 is the one-shot "the
 * projection needs updating" flag that gxSetProjectionParams and gxSetViewportRect set).  The
 * vertical FOV in radians at +0x0C is halved, taken through tan, divided by the
 * aspect (pixel aspect * the viewport aspect at +0x18 / the caller's aspect
 * width at +0x14) and brought back to full degrees for C_MTXPerspective with
 * the near/far planes at +0x04/+0x08.  When drawing to the framebuffer rather
 * than to the current texture object (gBoundTexObj) and a viewport tile is
 * selected, the matrix is squeezed and shifted to that tile of the
 * gTileGridWidth by gTileGridHeight grid before GXSetProjection(GX_PERSPECTIVE). */
void gxRebuildProjection(void) {
    float mtx[4][4];
    float pixelAspect;
    float halfAngle;
    float aspect;
    float halfFovRad;
    double tanHalfAngle;
    register unsigned char *params;
    float fovDegrees;
    float aspectArg;

    if (gGxParams[0] == 0) {
        return;
    }
    gGxParams[0] = 0;
    if (gBoundTexObj != 0) {
        pixelAspect = lbl_80564F8C; /* 1.0f: square pixels when a texture object is current */
    } else {
        pixelAspect = lbl_80564FC8; /* 0.933333f: the framebuffer's pixel aspect */
    }
    params = gGxParams;
    aspect = pixelAspect / *(float *)(params + 0x14);
    aspect = *(float *)(params + 0x18) * aspect;
    halfAngle = lbl_80564F94 * *(float *)(params + 0x0C); /* half the vertical FOV, in radians */
    tanHalfAngle = __ieee754_tan((double)halfAngle);        /* tan() */
    halfFovRad = (float)atan((float)tanHalfAngle / aspect);
    fovDegrees = (lbl_80564FCC * halfFovRad) / lbl_80564FD0; /* 2 * rad / (pi/180): full FOV in degrees */
    aspectArg = aspect;
    C_MTXPerspective(mtx, fovDegrees, aspectArg, *(float *)(params + 4), *(float *)(params + 8));
    if ((gBoundTexObj == 0) && ((int)tileCaptureIndex >= 0) && ((int)tileCaptureIndex < gTileGridWidth * gTileGridHeight)) {
        int gridHeight = gTileGridHeight;
        int gridWidth = gTileGridWidth;
        int tileIndex = (int)tileCaptureIndex;
        float tileScaleX = lbl_80564F8C / (float)gridWidth;
        float tileScaleY = lbl_80564F8C / (float)gridHeight;
        mtx[0][0] /= tileScaleX;
        mtx[1][1] /= tileScaleY;
        mtx[0][2] += (float)(((tileIndex % gridWidth) * 2 - gridWidth) + 1);
        mtx[1][2] -= (float)(((tileIndex / gridWidth) * 2 - gridHeight) + 1);
    }
    GXSetProjection(mtx, GX_PERSPECTIVE);
}
#pragma pop
extern void GXInitLightColor(void *, unsigned char *);
extern void GXGetLightDir_Internal(void *, float, float, float, float, float, float);
extern void GXInitLightAttn(void *, float, float, float, float, float, float);
extern float PSVECMag(float *);
    extern float lbl_80564F80, lbl_80564F88, lbl_80564F8C, lbl_80564F90, lbl_80564F94; /* 0.001f, 0.0f, 1.0f, -1.0f, 0.5f */
    extern double lbl_80564FA0;
#pragma push
#pragma processor 750
/** Build one GX point light: copy the RGBA colour, aim it along the negated
 * normalised sum of the view direction and the light position (GX flips Z), and set
 * the attenuation constant/cone falloff from `scale` times 0.5. */
void gxInitPointLight(void *light, const float *viewDir, const float *pos, const unsigned char *color, float scale) {
#pragma opt_lifetimes on
/* Aliases for the shared GX .sdata2 float constants (0x80564F80..0x80564F94). */
#define gxLightMagMin lbl_80564F80 /* 0.001f: minimum vector length */
#define gxAttenZero lbl_80564F88 /* 0.0f */
#define gxAttenOne lbl_80564F8C /* 1.0f */
#define gxNegOne lbl_80564F90 /* -1.0f */
#define gxHalf lbl_80564F94 /* 0.5f */
    unsigned char rgba[4];
    float dir[3];
    float x, y, z, mag, invMag;
    rgba[0] = color[0];
    rgba[1] = color[1];
    rgba[2] = color[2];
    rgba[3] = color[3];
    GXInitLightColor(light, rgba);
    x = viewDir[0] + pos[0];
    y = viewDir[1] + pos[1];
    z = viewDir[2] + pos[2];
    dir[0] = x;
    dir[1] = y;
    dir[2] = z;
    mag = PSVECMag(dir);
    mag = mag > gxLightMagMin ? mag : gxLightMagMin; /* clamp length to 0.001f */
    invMag = gxNegOne / mag; /* -1.0f / length */
    dir[0] *= invMag;
    dir[1] *= invMag;
    dir[2] *= invMag;
    GXGetLightDir_Internal(light, pos[0], pos[1], -pos[2], dir[0], dir[1], -dir[2]);
    {
        float v = scale * gxHalf; /* scale * 0.5f */
        GXInitLightAttn(light, gxAttenZero, gxAttenZero, gxAttenOne, v, gxAttenZero, gxAttenOne - v); /* 0, 0, 1, v, 0, 1-v */
    }
}
#undef gxLightMagMin
#undef gxAttenZero
#undef gxAttenOne
#undef gxNegOne
#undef gxHalf

/* One entry of the scene light table (0x14 bytes): where the light sits, its
 * colour and how wide its cone is; gxInitPointLight turns it into a GX light object. */
typedef struct SceneLight_802D18E8 {
    /* 0x00 */ float pos[3];
    /* 0x0C */ unsigned char color[4];
    /* 0x10 */ float scale;
} SceneLight_802D18E8;
/* The fallback light used when the scene table is empty: colour first, then the
 * position and the strength the colour is scaled by. */
#ifndef GX_BSS_STRUCTS_DEFINED
typedef struct DefaultLight_802D18E8 {
    /* 0x00 */ unsigned char c[4];
    /* 0x04 */ unsigned char pad[8];
    /* 0x0C */ float pos[3];
    /* 0x18 */ float strength;
} DefaultLight_802D18E8;
#endif
extern int gSceneLightCount;   /* scene light table: entries in it */
extern int gLightObjCount;   /* light objects loaded into GX light channels */
extern float lbl_80564FD4; /* 64.0f: cone scale of the fallback light */
extern void GXLoadLightObjImm(void *, unsigned int);
extern void GXSetChanCtrl(int, int, int, int, unsigned int, int, int);
#pragma pop

/* Experiment: the TU's own .bss laid out as separate variables (lbl_804C5650 + offset). */
static unsigned char sBssHead_802D18E8[0x40];    /* lbl_804C5650 */
static float sViewFrom_802D18E8[12];             /* gViewMtx: view matrix; [9..11] is its translation */
static float sViewTo_802D18E8[12];               /* lbl_804C56C0: the point looked at, same shape */
static float sBssA0_802CF850[3];                 /* lbl_804C56F0 */
static unsigned char sBssGap_AC_802CF850[4];     /* 0xAC..0xB0 */
static unsigned char sBssGap_B0_802CF850[0x4110 - 0xB0]; /* 0xB0..0x4110 */
static void *sXfbBlock_802CF850[5];              /* 0x4110..0x4124: gXfbBlock */
static unsigned char sBssGap_4124_802CF850[4];   /* 0x4124..0x4128 */
/* Full-screen clear state (gGxParams). */
#ifndef GX_BSS_STRUCTS_DEFINED
typedef struct ClearState_802D2218 {
    /* 0x00 */ unsigned char dirty;
    /* 0x01 */ unsigned char pad01[0x23];
    /* 0x24 */ int width;
    /* 0x28 */ int height;
    /* 0x2C */ unsigned char clearZ;
    /* 0x2D */ unsigned char clearColor;
    /* 0x2E */ unsigned char color[4];
    /* 0x32 */ unsigned char pad32[6];
} ClearState_802D2218;
#endif
static ClearState_802D2218 sClearState_802D2218;  /* gGxParams */
static unsigned char sFogState_802D2218[0x20];    /* gGxFogState */
static DefaultLight_802D18E8 sDefaultLight_802D18E8; /* gPendingTevState */
static unsigned char sBssGap_802D18E8[0x4A38 - 0x4180 - sizeof(DefaultLight_802D18E8)];
static unsigned char sLightEntries_802D18E8[0x90];  /* gSceneLightEntries: SceneLight_802D18E8[], 0x14 each */
static unsigned char sLightObjs_802D18E8[8][0x40];  /* lbl_804CA118: GXLightObj[8] */
/* mwcc lays the pooled .bss out in order of first use by generated code; until the
   earlier functions of this file use these variables, this unused function fixes the order. */
static void BssOrder_802D18E8(void) {
    sBssHead_802D18E8[0] = 0;
    sViewFrom_802D18E8[0] = 0.0f;
    sViewTo_802D18E8[0] = 0.0f;
    sBssA0_802CF850[0] = 0.0f;
    sBssGap_AC_802CF850[0] = 0;
    sBssGap_B0_802CF850[0] = 0;
    sXfbBlock_802CF850[0] = 0;
    sBssGap_4124_802CF850[0] = 0;
    sClearState_802D2218.dirty = 0;
    sFogState_802D2218[0] = 0;
    sDefaultLight_802D18E8.c[0] = 0;
    sBssGap_802D18E8[0] = 0;
    sLightEntries_802D18E8[0] = 0;
    sLightObjs_802D18E8[0][0] = 0;
}
#pragma push
#pragma use_lmw_stmw off
/* Sets up this frame's lighting: the light direction is the view direction
 * (sViewFrom_802D18E8's translation column minus sViewTo_802D18E8's) normalised to
 * length 1.0; every entry of the scene light table is turned into a GX light
 * object - or the fallback light is, when the table is empty - those objects are
 * loaded into the GX light channels starting at GX_LIGHT1, and GX_COLOR1 is lit
 * by the channels they went into. */
void gxSetupSceneLights(void) {
    unsigned char entryColor[4];
    float direction[3];
    float length;
    float invLength;
    SceneLight_802D18E8 *light;
    unsigned char *lightObj;
    int entryCount;
    int lightBit;
    int lightMask;
    int lightIndex;

    direction[0] = sViewFrom_802D18E8[9] - sViewTo_802D18E8[9];
    direction[1] = sViewFrom_802D18E8[10] - sViewTo_802D18E8[10];
    direction[2] = sViewFrom_802D18E8[11] - sViewTo_802D18E8[11];
    length = PSVECMag(direction);
    length = length > lbl_80564F80 ? length : lbl_80564F80; /* lbl_80564F80 = 0.001f */
    invLength = lbl_80564F8C / length;                      /* lbl_80564F8C = 1.0f */
    gLightObjCount = 0;
    direction[0] *= invLength;
    direction[1] *= invLength;
    direction[2] *= invLength;

    if (gSceneLightCount > 0) {
        light = (SceneLight_802D18E8 *)sLightEntries_802D18E8;
        lightObj = sLightObjs_802D18E8[0];
        entryCount = 0;
        goto loop_test;
    loop_body:
        entryColor[0] = light->color[0];
        entryColor[1] = light->color[1];
        entryColor[2] = light->color[2];
        entryColor[3] = light->color[3];
        gxInitPointLight(lightObj, direction, light->pos, entryColor, light->scale);
        light++;
        lightObj += 0x40;
        entryCount++;
    loop_test:
        if (entryCount < gSceneLightCount) goto loop_body;
        gLightObjCount = gSceneLightCount;
    } else {
        /* Nothing to light the scene: one light from the fallback entry, whose
         * colour is scaled by its strength and whose cone is 64.0 wide. */
        unsigned int packedColor;
        unsigned char rgba[4];
        float strength = sDefaultLight_802D18E8.strength;
        rgba[0] = (unsigned char)(int)(strength * (float)sDefaultLight_802D18E8.c[0]);
        rgba[1] = (unsigned char)(int)(strength * (float)sDefaultLight_802D18E8.c[1]);
        rgba[2] = (unsigned char)(int)(strength * (float)sDefaultLight_802D18E8.c[2]);
        rgba[3] = sDefaultLight_802D18E8.c[3];
        packedColor = *(unsigned int *)rgba;
        gxInitPointLight(sLightObjs_802D18E8[0], direction, sDefaultLight_802D18E8.pos, (unsigned char *)&packedColor, lbl_80564FD4);
        gLightObjCount++;
    }

    lightObj = sLightObjs_802D18E8[0];
    lightMask = 0;
    lightIndex = 0;
    lightBit = GX_LIGHT1;
    goto light_test;
light_body:
    {
        int channelBit = lightBit << lightIndex;
        GXLoadLightObjImm(lightObj, channelBit);
        lightMask |= channelBit;
        lightObj += 0x40;
        lightIndex++;
    }
light_test:
    if (lightIndex < gLightObjCount) goto light_body;
    GXSetNumChans(2);
    GXSetChanCtrl(GX_COLOR1, GX_ENABLE, GX_SRC_REG, GX_SRC_REG, lightMask, GX_DF_NONE, GX_AF_SPEC);
    GXSetChanCtrl(GX_ALPHA1, GX_DISABLE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Load a 2x4 texture matrix into GX_TEXMTX1: start from the constant half-and-half
 * bias matrix and replace the U row with the negated Y column of the view matrix. */
/* Load a 2x4 texture matrix into GX_TEXMTX1: the constant half-and-half bias matrix with the view matrix's negated Y column as the U row. */ void gxLoadTexMtx1(void) {
    int texMtx[8];
    float *viewMtx = (float *)gViewMtx;
    int *biasMtx = (int *)gBiasTexMtx;
    texMtx[0] = biasMtx[0];
    texMtx[1] = biasMtx[1];
    texMtx[2] = biasMtx[2];
    texMtx[3] = biasMtx[3];
    texMtx[4] = biasMtx[4];
    texMtx[5] = biasMtx[5];
    texMtx[6] = biasMtx[6];
    texMtx[7] = biasMtx[7];
    *(float *)&texMtx[0] = 0.5f * -viewMtx[1];
    *(float *)&texMtx[1] = 0.5f * -viewMtx[4];
    *(float *)&texMtx[2] = 0.5f * -viewMtx[7];
    GXLoadTexMtxImm((float *)texMtx, GX_TEXMTX1, GX_MTX_2x4);
}

extern int PSMTXTranspose(void *, void *);
extern int PSMTXScale(void *, float, float, float);
extern int PSMTXRotRad(void *, float, float, float);
extern int PSMTXConcat(void *, void *, void *);
extern int GXSetCurrentMtx(int);
extern int GXLoadNrmMtxImm(void *, int);
extern int buildLookAtFrame(void *, void *, void *);
extern float lbl_80564F90, lbl_80564FD8;
extern unsigned char sSurfaceMtxActive;
extern GXMtx24 lbl_802FAC90;
extern float lbl_80564F90, lbl_80564FD8, lbl_80564F88;
#pragma push
#pragma scheduling on
#pragma dont_inline off
/* Rebuild this frame's GX transform matrices while the XF state is dirty.
 *
 * The look-at transform (sViewTo) is inverted into inv - transposed rotation
 * plus the negated rotated translation, with the two identical branches
 * mirroring the original's source-level alias check - and composed with the
 * camera transform sViewFrom into comb, which becomes GX position matrix 0.
 * A surface draw that left its own matrix selected is undone first (see
 * sSurfaceMtxActive, set by the surface renderer in drgc_surf.c).
 *
 * The active pipeline mode (the mode word at the start of gRenderRequest) then
 * picks the texture-matrix setup: 2/3 build the water/reflection 2x4 matrix
 * from the eye-to-target frame plus a scaled/rotated second matrix, 1/5 rebuild
 * the 2x4 bias matrix from the transposed camera rotation scaled by 0.5, and 4
 * sets up the scene lights. Finally the normal matrix is rebuilt from the
 * camera rotation with a zero fourth column.
 *
 * Shared sdata2 constants used below: lbl_80564F88 = 0.0f, lbl_80564F8C = 1.0f,
 * lbl_80564F90 = -1.0f, lbl_80564F94 = 0.5f, lbl_80564FD8 = -0.5f. */
void gxApplyViewXform(void)
{
  if ((unsigned char)gXformDirty != 0)
  {
          GXXform inv;
      GXXform comb;
      float texMtx[12];
      GXXform rel;
      GXXform relInv;
      GXXform view;
      float viewMtx[12];
      float trans[12];
      float scale[12];
      float proj[12];
      GXMtx33 rot;
      float nrm[12];
      GXMtx24 tex;
      GXXform *lookAt;
      GXXform *cam;

    gXformDirty = 0;
          inv.r = ((GXXform *)sViewTo_802D18E8)->r;
      gxMtx33Transpose(inv.r.m);
      lookAt = (GXXform *)sViewTo_802D18E8;
    if (&inv.t == &lookAt->t) {
      float tx, ty, tz;
      float m00, m10, m20, m01, m11, m21, m02, m12, m22;
      m10 = lookAt->r.m[1]; m11 = lookAt->r.m[4]; m12 = lookAt->r.m[7];
      m00 = lookAt->r.m[0]; m01 = lookAt->r.m[3]; m02 = lookAt->r.m[6];
      m20 = lookAt->r.m[2]; m21 = lookAt->r.m[5]; m22 = lookAt->r.m[8];
      tx = lookAt->t.x; ty = lookAt->t.y; tz = lookAt->t.z;
      inv.t.x = tz * m20 + (tx * m00 + ty * m10);
      inv.t.y = tz * m21 + (tx * m01 + ty * m11);
      inv.t.z = tz * m22 + (tx * m02 + ty * m12);
    } else {
      float tx, ty, tz;
      float m00, m10, m20, m01, m11, m21, m02, m12, m22;
      m10 = lookAt->r.m[1]; m11 = lookAt->r.m[4]; m12 = lookAt->r.m[7];
      m00 = lookAt->r.m[0]; m01 = lookAt->r.m[3]; m02 = lookAt->r.m[6];
      m20 = lookAt->r.m[2]; m21 = lookAt->r.m[5]; m22 = lookAt->r.m[8];
      tx = lookAt->t.x; ty = lookAt->t.y; tz = lookAt->t.z;
      inv.t.x = tz * m20 + (tx * m00 + ty * m10);
      inv.t.y = tz * m21 + (tx * m01 + ty * m11);
      inv.t.z = tz * m22 + (tx * m02 + ty * m12);
    }
    inv.t.x *= lbl_80564F90;
    inv.t.y *= lbl_80564F90;
    inv.t.z *= lbl_80564F90;
          cam = (GXXform *)sViewFrom_802D18E8;
      transformPoint(&comb.t, &cam->t, &inv);
    mat33Mul(&comb, cam, &inv);
    transformToGXPosMtx(sBssHead_802D18E8, &comb);
    GXLoadPosMtxImm(sBssHead_802D18E8, 0);
    if (sSurfaceMtxActive != 0)
    {
      sSurfaceMtxActive = 0;
      GXSetCurrentMtx(0);
    }
    switch (*(int *)(sBssGap_B0_802CF850 + 4))
    {
      case 2:
      case 3:
        buildLookAtFrame(&rel, &((GXXform *)sViewTo_802D18E8)->t, &((GXXform *)sViewFrom_802D18E8)->t);
        *(double *)&relInv.r.m[0] = *(double *)&rel.r.m[0];
        *(int *)&relInv.r.m[2] = *(int *)&rel.r.m[2];
        *(double *)&relInv.r.m[3] = *(double *)&rel.r.m[3];
        *(int *)&relInv.r.m[5] = *(int *)&rel.r.m[5];
        *(double *)&relInv.r.m[6] = *(double *)&rel.r.m[6];
        *(int *)&relInv.r.m[8] = *(int *)&rel.r.m[8];
        gxMtx33Transpose(relInv.r.m);
        if (&relInv.t == &rel.t) {
          float tx, ty, tz;
          float m00, m10, m20, m01, m11, m21, m02, m12, m22;
          m10 = rel.r.m[1]; m11 = rel.r.m[4]; m12 = rel.r.m[7];
          m00 = rel.r.m[0]; m01 = rel.r.m[3]; m02 = rel.r.m[6];
          m20 = rel.r.m[2]; m21 = rel.r.m[5]; m22 = rel.r.m[8];
          tx = rel.t.x; ty = rel.t.y; tz = rel.t.z;
          relInv.t.x = tz * m20 + (tx * m00 + ty * m10);
          relInv.t.y = tz * m21 + (tx * m01 + ty * m11);
          relInv.t.z = tz * m22 + (tx * m02 + ty * m12);
        } else {
          float tx, ty, tz;
          float m00, m10, m20, m01, m11, m21, m02, m12, m22;
          m10 = rel.r.m[1]; m11 = rel.r.m[4]; m12 = rel.r.m[7];
          m00 = rel.r.m[0]; m01 = rel.r.m[3]; m02 = rel.r.m[6];
          m20 = rel.r.m[2]; m21 = rel.r.m[5]; m22 = rel.r.m[8];
          tx = rel.t.x; ty = rel.t.y; tz = rel.t.z;
          relInv.t.x = tz * m20 + (tx * m00 + ty * m10);
          relInv.t.y = tz * m21 + (tx * m01 + ty * m11);
          relInv.t.z = tz * m22 + (tx * m02 + ty * m12);
        }
        relInv.t.x *= lbl_80564F90;
        relInv.t.y *= lbl_80564F90;
        relInv.t.z *= lbl_80564F90;
                  cam = (GXXform *)sViewFrom_802D18E8;
          transformPoint(&view.t, &cam->t, &relInv);
        mat33Mul(&view, cam, &relInv);
        transformToGXPosMtx(viewMtx, &view);
        PSMTXTranspose(viewMtx, texMtx);
        PSMTXScale(scale, lbl_80564F94, lbl_80564FD8, lbl_80564F88);
        PSMTXRotRad(trans, lbl_80564F94, lbl_80564F94, lbl_80564F8C);
        PSMTXConcat(trans, scale, proj);
        GXLoadTexMtxImm(texMtx, 0x2A, 0);
        GXLoadTexMtxImm(proj, 0x4C, 0);
        break;

      case 1:
      case 5:
                  cam = (GXXform *)sViewFrom_802D18E8;
          rot = cam->r;
          gxMtx33Transpose(rot.m);
        tex = lbl_802FAC90;
        tex.m[0][0] = 0.5f * rot.m[0];
        tex.m[0][1] = 0.5f * rot.m[1];
        tex.m[0][2] = 0.5f * rot.m[2];
        tex.m[1][0] = 0.5f * rot.m[3];
        tex.m[1][1] = 0.5f * rot.m[4];
        tex.m[1][2] = 0.5f * rot.m[5];
        GXLoadTexMtxImm(&tex, 0x2A, 1);
        break;

      case 4:
        gxSetupSceneLights();
        break;
    }

          transformToGXPosMtx(nrm, (GXXform *)sViewFrom_802D18E8);
    nrm[3] = nrm[7] = nrm[11] = lbl_80564F88;
    GXLoadNrmMtxImm(nrm, 0);
    if (*(int *)(sBssGap_B0_802CF850 + 4) == 2)
    {
      gxLoadTexMtx1();
    }
  }
}
#pragma pop
extern float lbl_80564FCC;
extern float lbl_80564FDC;
#pragma push
#pragma processor 750
#pragma opt_propagation off
void gxApplyPendingClear(void)
{
  typedef struct 
  {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
  } Color802D2218;
  float sp90[12];
  float sp60[12];
  float sp20[16];
  volatile float sp18;
  volatile float sp14;
  volatile float sp10;
  Color802D2218 fogColor;
  Color802D2218 tevColor;
  float temp_f1;
  float temp_f1_2;
  float vertexZ;
  register volatile float *fifo;
  float temp_f30;
  float temp_f31;
  int var_ctr;
  int var_r0;
  int var_r0_2;
  int var_r0_3;
  int var_r0_4;
  int var_r4;
  float temp;
  if ((sClearState_802D2218.clearColor != 0) || (sClearState_802D2218.clearZ != 0))
  {
    gxApplyPendingViewport();
    sp90[0] = lbl_80564F8C;
    sp90[1] = lbl_80564F88;
    sp90[2] = lbl_80564F88;
    sp90[3] = lbl_80564F88;
    sp90[4] = lbl_80564F8C;
    sp90[5] = lbl_80564F88;
    sp90[6] = lbl_80564F88;
    sp90[7] = lbl_80564F88;
    sp90[8] = lbl_80564F8C;
    sp90[9] = lbl_80564F88;
    sp90[10] = lbl_80564F88;
    sp90[11] = lbl_80564F88;
    transformToGXPosMtx(sp60, sp90);
    GXLoadPosMtxImm(sp60, 0);
    temp_f31 = lbl_80564F94 * ((float) sClearState_802D2218.width);
    temp_f30 = lbl_80564F94 * ((float) sClearState_802D2218.height);
    C_MTXOrtho(sp20, temp_f30, -temp_f30, -temp_f31, temp_f31, lbl_80564F8C, lbl_80564FCC);
    GXSetProjection(sp20, 1);
    GXSetDstAlpha(0, 0);
    GXSetBlendMode(0, 1, 0, 5);
    GXSetColorUpdate(sClearState_802D2218.clearColor);
    GXSetAlphaUpdate(sClearState_802D2218.clearColor);
    GXSetZMode(1, 7, sClearState_802D2218.clearZ);
    ((void (*)(int, Color802D2218, float, float, float, float)) GXSetFog)(0, (fogColor = *((Color802D2218 *) (&sFogState_802D2218[1]))), lbl_80564F88, lbl_80564F88, lbl_80564F88, lbl_80564F88);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    ((void (*)(int, Color802D2218)) GXSetTevColor)(1, *((Color802D2218 *) sClearState_802D2218.color));
    GXSetTevOrder(0, 0xFF, 0xFF, 0xFF);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 2);
    GXSetTevColorOp(0, 0, 0, 0, 0, 0);
    GXSetTevAlphaIn(0, 7, 7, 7, 1);
    GXSetTevAlphaOp(0, 0, 0, 0, 0, 0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXBegin(0x98, 0, 4);
    vertexZ = lbl_80564FDC;
    var_r4 = 0;
    fifo = (volatile float *) 0xCC010000;
    
    for (var_ctr = 0; var_ctr != 2; var_ctr++)
    {
      var_r0 = 1;
      if (var_r4 & 1)
      {
        var_r0 = -1;
      }
      var_r0_2 = 1;
      sp10 = temp_f31 * ((float) var_r0);
      if (var_r4 & 2)
      {
        var_r0_2 = -1;
      }
      temp = temp_f30 * ((float) var_r0_2);
      fifo[-0x2000] = sp10;
      sp18 = vertexZ;
      temp_f1 = temp;
      fifo[-0x2000] = temp_f1;
      sp14 = temp_f1;
      fifo[-0x2000] = vertexZ;
      var_r4++;
      var_r0_3 = 1;
      if (var_r4 & 1)
      {
        var_r0_3 = -1;
      }
      var_r0_4 = 1;
      sp10 = temp_f31 * ((float) var_r0_3);
      if (var_r4 & 2)
      {
        var_r0_4 = -1;
      }
      fifo[-0x2000] = sp10;
      sp18 = vertexZ;
      temp_f1_2 = temp_f30 * ((float) var_r0_4);
      fifo[-0x2000] = temp_f1_2;
      sp14 = temp_f1_2;
      fifo[-0x2000] = vertexZ;
      var_r4++;
    }

    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetDstAlpha(1, lbl_8055FD60);
    sClearState_802D2218.clearZ = 0;
    sClearState_802D2218.clearColor = 0;
    gxMarkAllStateDirty();
    sClearState_802D2218.dirty = 1;
    gxRebuildProjection();
    sBssGap_B0_802CF850[0] = 1;
    gXformDirty = 1;
    ((unsigned char *) (&sDefaultLight_802D18E8))[0x5C] = 1;
    sFogState_802D2218[0x1C] = 1;
    drInvalidateVertexFormatCache();
  }
}
#pragma pop
/* Refresh the GX pipeline for the frame: rebuild the perspective projection,
 * set the viewport/scissor, set up the 2D overlay pass, and flush pending
 * render-state changes (blend mode, fog, lights, TEV colors). */
/* Prepares the GX pipeline for a frame: rebuild projection, apply viewport, set up the 2D overlay, and flush pending render-state changes. */ void gxPrepareFrame(void) {
    gxRebuildProjection();
    gxApplyPendingViewport();
    gxApplyPendingClear();
    gxSyncRenderState();
}

/* Disable indirect texturing and set TEV stages 0-3 to sample their textures directly. */
void gxDisableIndirectTexturing(void) {
    GXTevStageID stage;

    GXSetNumIndStages(0);
    stage = GX_TEVSTAGE0;
    do {
        GXSetTevDirect(stage);
        stage++;
    } while (stage < GX_TEVSTAGE4);
}

extern void (*gPipelineResetCallback)(void);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
// Builds the GX TEV pipeline for the scene's default draw mode (mode 0 of the
// render request block gRenderRequest, applied by gxApplyRenderRequest): a base texture
// pass, plus optional detail, second-texture and indirect (bump) stages.
/* Builds the GX TEV/texture pipeline for the scene's default material (request mode 0): a base texture pass, plus optional detail, second-texture and indirect bump stages. */ /* Builds the GX TEV/texture pipeline for the scene's default material (request mode 0): a base texture pass plus optional detail, second-texture and indirect bump stages. */ void buildDefaultTevPipeline(void) {
    unsigned int passThroughFlag; // GX state flag 0x40: TEV0 passes the texture through
    unsigned char secondTexFlag;  // request +0x08: extra modulated texture stage
    unsigned char detailTexFlag;  // request +0x09: base * detail pass
    unsigned char indirectFlag;   // request +0x0A: indirect (bump) texture stage
    int tevStage;
    int texGen;
    int alphaCount;
    int alphaSrc[4];
    int utcLod;
    int alphaSel;

    detailTexFlag = (unsigned char)gRenderRequest[9];
    passThroughFlag = ((unsigned long)gxRenderStateFlags >> 6) & 1;
    tevStage = 0;
    secondTexFlag = (unsigned char)gRenderRequest[8];
    texGen = 0;
    indirectFlag = (unsigned char)gRenderRequest[10];

    // Texcoord 0 from texture 0, either through the texture matrix or untouched.
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0,
                      gRenderRequest[12] != 0 ? GX_TEXMTX0 : GX_IDENTITY, FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    if (passThroughFlag != 0) {
        GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    } else if (detailTexFlag != 0) {
        GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
        texGen = 1;
        GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, FALSE, GX_PTIDENTITY);
        tevStage = 1;
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP3, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE1, GX_MODULATE);
    } else {
        // Color = raster color, alpha = the two sources the material asks for.
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
        alphaCount = 0;
        if (((unsigned long)gxRenderStateFlags & 0x100) != 0) {
            alphaSrc[0] = GX_CA_TEXA;
            alphaCount = 1;
        }
        if (((unsigned char *)&gPendingTevState)[8] < 0xFF) {
            alphaSrc[alphaCount] = GX_CA_A0;
            alphaCount++;
        }
        if (((unsigned char *)&gLightingEnabled)[0] == 0 && alphaCount < 2) {
            alphaSrc[alphaCount] = GX_CA_RASA;
            alphaCount++;
        }
        while (alphaCount < 2)
            alphaSrc[alphaCount++] = GX_CA_KONST;
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_AOP_AND, GX_AOP_AND, GX_AOP_AND, TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, alphaSrc[0], alphaSrc[1], GX_CA_ZERO);
    }

    if (secondTexFlag != 0) {
        tevStage++;
        GXSetTevOrder(tevStage, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
        GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, TRUE, GX_TEVPREV);
        GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        GXSetTevAlphaOp(tevStage, GX_AOP_AND, GX_AOP_AND, GX_AOP_AND, TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
    }
    if (indirectFlag != 0) {
        texGen++;
        GXSetTexCoordGen2(texGen, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX5, FALSE, GX_PTIDENTITY);
        tevStage++;
        GXSetTevOrder(tevStage, texGen, GX_TEXMAP5, GX_COLOR_NULL);
        GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ZERO);
        GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(tevStage, GX_CA_APREV, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GXSetTevAlphaOp(tevStage, GX_AOP_AND, GX_AOP_AND, GX_AOP_AND, TRUE, GX_TEVPREV);
    }
    GXSetNumTevStages((unsigned char)(tevStage + 1));
    GXSetNumTexGens((unsigned char)(texGen + 1));
    if (gRenderRequest[13] != 0) {
        // Alpha blend the bump-modulated result and read the bump map through
        // indirect stage 0; the stages are reset again before the next pass.
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_BL_INVSRCALPHA);
        GXSetNumIndStages(1);
        utcLod = 0;
        alphaSel = 0;
        GXSetTevIndirect(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_ITF_8, GX_ITB_ST, GX_ITM_0, GX_ITW_OFF,
                         GX_ITW_OFF, FALSE, utcLod, alphaSel);
        GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP2);
        GXSetNumTexGens(2);
        GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX1, FALSE, GX_PTIDENTITY);
        gPipelineResetCallback = gxDisableIndirectTexturing;
    }
}
#pragma pop
#pragma scheduling on
void GXResetSceneLightsPipeline(void) {
#define ResetTevSwapModes GXResetTevSwapSelectorStages0And1
    /* Restore callback for the scene-lights pipeline: fall back to one unlit color channel and clear the TEV swap selectors. */
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR1, GX_DISABLE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    ResetTevSwapModes();
#undef ResetTevSwapModes
}

#pragma dont_inline off
extern unsigned char gAppliedRenderRequest[16];
extern unsigned short gDefaultPipelineBlendMode;
extern int memcmp(const void *, const void *, unsigned long);
extern void GXSetupTevPipelineMode1(void);
extern void GXResetTevSwapMode0(void);
extern void GXSetupTevPipelineMode5(void);
extern void GXResetTevSwapModes0To1Mode5(void);
extern void GXSetupTevPipelineMode2(void);
extern void GXResetTevSwapModes0To1(void);
extern void GXSetupIndirectTevPipeline(void);
extern void GXResetIndirectTevPipeline(void);
extern void GXSetupTwoStageTexModulateTevPipeline(void);
extern void GXSetupWaterBumpTevPipelineB(void);
extern void GXResetWaterBumpTevPipelineB(void);
extern void GXSetupWaterBumpTevPipelineA(void);
extern void GXResetWaterBumpTevPipelineA(void);
#pragma cplusplus on
extern "C" void gxApplyRenderRequest(void) {
    /* Layout of the 16-byte gRenderRequest block (see its header comment). */
    struct RenderReq {
        bool pending;       /* +0x00: request pending, cleared once applied */
        int mode;           /* +0x04: pipeline mode (0 = scene default) */
        bool texStage1;     /* +0x08: add a second, modulated texture stage (GX_TEXMAP1) */
        bool detailPass;    /* +0x09: detail pass, base texture * texture 3 */
        bool indirectStage; /* +0x0A: add the indirect (bump) texture stage */
        bool unkB;          /* +0x0B: undocumented request byte */
        bool texMtx0;       /* +0x0C: texcoord0 through GX_TEXMTX0 instead of GX_IDENTITY */
        bool alphaBlendIndirect; /* +0x0D: alpha blend + indirect stage (default pipeline bump pass) */
    };
    int diff;
    /* Apply the pending render request: if it differs from the applied copy, run the
     * previous pipeline's reset callback, rebuild the GX TEV pipeline for the new
     * mode, record the request as applied, then refresh the view transform. */
    if (*(unsigned char *)&sSkipRenderStateSync == 0) {
        diff = memcmp(gAppliedRenderRequest, gRenderRequest, 0x10);
        if ((((unsigned int)((0 - diff) | diff)) >> 31) != 0) {
            if (gPipelineResetCallback != 0) {
                gPipelineResetCallback();
                gPipelineResetCallback = 0;
            }
            switch (*(int *)(gRenderRequest + 4)) {
            case 1:
                gXformDirty = 1;
                GXSetupTevPipelineMode1();
                gPipelineResetCallback = GXResetTevSwapMode0;
                break;
            case 5:
                gXformDirty = 1;
                GXSetupTevPipelineMode5();
                gPipelineResetCallback = GXResetTevSwapModes0To1Mode5;
                break;
            case 2:
                gXformDirty = 1;
                if (gRenderRequest[0xA] != 0) {
                    GXSetupTevPipelineMode2();
                    gPipelineResetCallback = GXResetTevSwapModes0To1;
                } else {
                    GXSetupIndirectTevPipeline();
                    gPipelineResetCallback = GXResetIndirectTevPipeline;
                }
                break;
            case 4:
                gxSetupSceneLights();
                GXSetupTwoStageTexModulateTevPipeline();
                gPipelineResetCallback = GXResetSceneLightsPipeline;
                gXformDirty = 1;
                break;
            case 3:
                if (gRequestedBlendMode == gDefaultPipelineBlendMode) {
                    buildDefaultTevPipeline();
                } else {
                    if (gRenderRequest[8] != 0) {
                        GXSetupWaterBumpTevPipelineB();
                        gPipelineResetCallback = GXResetWaterBumpTevPipelineB;
                    } else {
                        GXSetupWaterBumpTevPipelineA();
                        gPipelineResetCallback = GXResetWaterBumpTevPipelineA;
                    }
                    gXformDirty = 1;
                }
                break;
            case 0:
                buildDefaultTevPipeline();
                break;
            default:
                break;
            }
            ((RenderReq *)gRenderRequest)->pending = false;
            *(RenderReq *)gAppliedRenderRequest = *(RenderReq *)gRenderRequest;
        }
    }
    gxApplyViewXform();
}
#pragma cplusplus reset
extern char gPendingTevState[0x60];
#pragma small_data off
__declspec(section ".rodata") extern char gPendingTevState[0x60];
/* Return the default light's direction vector (its float pos field at +0xC). */ void *gxGetDefaultLightDirection(void) {
#define sDefaultLight gPendingTevState
    /* Return the default light's direction vector (its float pos field at +0xC). */
    return sDefaultLight + 0xC;
#undef sDefaultLight
}
#pragma small_data on
extern void *gCurrentRenderMode;
/* Get the current video render mode (the active VI/render config block). */
void* getCurrentRenderMode(void) {
    return gCurrentRenderMode;
}

/* Lighting transform state used by gxLoadLightPosMtx (driven by the CPU-light pass in
 * cpulight.c).  A light record is a 3x3 rotation matrix at +0x00 followed by its
 * world position at +0x24; records are 0x34 bytes apart.
 *   GX_LIGHT_XF_MTX   3x4 matrix lights are transformed by (the current view
 *                     transform, rebuilt by buildViewXform from the camera at
 *                     lbl_804C56C0); the light rotation and position are
 *                     multiplied by it.
 *   GX_POSMTX_SCRATCH scratch 3x4 matrix: the transformed light, transposed with
 *                     its third row negated, is written here and handed to
 *                     GXLoadPosMtxImm.
 *   GX_XF_DIRTY       set whenever the XF/transform state changes; cleared when
 *                     gxApplyViewXform next recomputes it.
 *   GX_XF_INDEX       transform preset currently applied (-1 = none). */
#define GX_LIGHT_XF_MTX   lbl_804CA2D8
#define GX_POSMTX_SCRATCH lbl_804C5650
#define GX_XF_DIRTY       gXformDirty
#define GX_XF_INDEX       gLastAppliedRecordHandle

#pragma dont_inline on
/* Transform one point light into the current view space (position via GX_LIGHT_XF_MTX, rotation via mat33Mul), transpose into GX_POSMTX_SCRATCH and load it as GX position-matrix slot index; light 0 also marks the XF state dirty. */ void gxLoadLightPosMtx(int light, int index) {
    /* Transform one point light into the current view space and load it into GX
     * position-matrix slot index*3.  `light` points at a light record (3x3
     * rotation at +0x00, world position at +0x24).  Its position is transformed
     * by GX_LIGHT_XF_MTX into lightMtx+0x24, its rotation multiplied by the same
     * matrix into lightMtx, the result transposed (third row negated) into
     * GX_POSMTX_SCRATCH, and that loaded as the light's position matrix.  Light 0
     * also marks the XF state dirty and drops the applied-preset cache. */
    float lightMtx[12];
    int *viewMtx;

    if (index == 0) {
        GX_XF_DIRTY = 1;
        GX_XF_INDEX = -1;
    }
    viewMtx = GX_LIGHT_XF_MTX;
    transformPoint((unsigned char *)lightMtx + 0x24, (unsigned char *)light + 0x24, viewMtx);
    mat33Mul(lightMtx, (void *)light, viewMtx);
    transformToGXPosMtx(GX_POSMTX_SCRATCH, lightMtx);
    GXLoadPosMtxImm(GX_POSMTX_SCRATCH, (index * 4) - index);
}
#pragma dont_inline off

/* Load the primary (slot 0) point light: forwards the light record to
 * gxLoadLightPosMtx with index 0, which also marks the XF state dirty. */
/* Load this light record's position matrix into GX slot 0 (index 0 also marks the XF state dirty). */ void gxLoadPrimaryLightPosMtx(int light) {
    gxLoadLightPosMtx(light, 0);
}

int GX_GetXFB(int *outWidth, int *outHeight) {
    /* Hand out the current external framebuffer for the caller to draw into: wait for
     * draw sync, flush VI, mark the buffer in use, and report its size and pointer. */
    int *xfb;
    int width;
    GXSetDrawSyncCallback();
    VIFlush();
    xfb = GX_XFB_BLOCK;
    width = xfb[2];
    *((unsigned char *)xfb + 0x14) = 1;
    *outWidth = width;
    *outHeight = xfb[3];
    return xfb[1];
}

/* Show the frame the game just drew into the EFB copy buffer: mark the buffer
 * free again, push it out of the cache, hand it to the video interface and
 * wait one retrace for it to appear.  Pairs with GX_GetXFB, which hands out
 * that buffer (and sets the in-use flag this clears) so the on-screen message
 * box can be drawn straight into it.
 *
 * The block GX_XFB_BLOCK (gXfbBlock) holds:
 *   [0] base of the allocated buffer   [3] height in rows
 *   [1] buffer drawn into and shown    [4] bytes per pixel (2)
 *   [2] width in pixels                [0x14] in-use flag, as a byte */
/* Show the frame just drawn into the EFB copy buffer: clear its in-use flag, flush it from the cache, hand it to the VI, wait one retrace, and reset the buffer pointer for reuse. GX_XFB_BLOCK holds [0] base buffer, [1] shown buffer, [2] width, [3] height, [4] bytes per pixel, and [0x14] the in-use byte. */ void GX_ShowXFB(void) {
    ((unsigned char *)GX_XFB_BLOCK)[0x14] = 0;
    DCFlushRange((void *)GX_XFB_BLOCK[1],
        (unsigned long)(GX_XFB_BLOCK[4] * (GX_XFB_BLOCK[2] * GX_XFB_BLOCK[3])));
    VISetNextFrameBuffer((void *)GX_XFB_BLOCK[1]);
    VIFlush();
    VIWaitForRetrace();
    VISetBlack(0);
    GX_XFB_BLOCK[1] = GX_XFB_BLOCK[0];
}

/* Enable or disable alpha updates by toggling bit 4 (0x10) of the global render-state word. */
/* Set or clear the alpha-update bit (0x10) of the cached GX render-state flags. */ /* Enable or disable alpha updates by setting or clearing bit 4 (0x10) of the cached GX render-state flags. */ void gxSetAlphaUpdateEnable(int enable) {
    unsigned long flags;

    flags = (unsigned long)gxRenderStateFlags & 0xFFFFFFEF;
    if (enable != 0) {
        flags = (unsigned long)gxRenderStateFlags | 0x10;
    }
    gxRenderStateFlags = (void *)flags;
}

/* Enable destination alpha and cache the value for later GXSetDstAlpha calls. */
/* Cache the destination alpha value and enable destination alpha via GXSetDstAlpha. */ /* Cache the destination alpha value and enable destination alpha via GXSetDstAlpha. */ void gxEnableDstAlpha(unsigned char alpha) {
#define gDstAlpha lbl_8055FD60
    gDstAlpha = alpha;
    GXSetDstAlpha(1, alpha);
#undef gDstAlpha
}

extern void GXSetIndTexMtx(int, void *, int);
/* Loads the default indirect-texture scale matrix into indirect texture matrix 1. */
void gxLoadDefaultIndTexMtx(void) {
    int indTexMtx[6];
    int *defaultMtx = (int *)lbl_802FACB0;

    indTexMtx[0] = defaultMtx[0];
    indTexMtx[1] = defaultMtx[1];
    indTexMtx[2] = defaultMtx[2];
    indTexMtx[3] = defaultMtx[3];
    indTexMtx[4] = defaultMtx[4];
    indTexMtx[5] = defaultMtx[5];
    GXSetIndTexMtx(1, indTexMtx, 1);
}

extern void *gBumpMapGfxState;
/* Set the global graphics-state object pointer (read by gxGetBumpMapTexObjImpl et al.
   for the GXTexObj/indirect-texture state at +0x24). */
/* Store the graphics-state pointer used by the bump-map texture getters. */ void gxSetBumpMapGfxState(void* state) {
    gBumpMapGfxState = state;
}

/* Return the GXTexObj at +0x24 of the global GX state block; the caller loads it
 * as the indirect texture (GXLoadTexObj, map 7). */
void *gxGetIndirectTexObj(void) {
    /* Return the GXTexObj at +0x24 of the global GX state block; the caller
     * loads it as the indirect texture (GX_TEXMAP7). */
    struct { char pad[0x24]; char texObj; } *state;
    state = gGxStateBlock;
    return &state->texObj;
}

#pragma dont_inline on
/* GXTexObj at +0x24 of the global GX state block (gEnvMapTexRecord);
 * callers load it as the indirect texture via GXLoadTexObj (map 6). */
void* gxStateTexObj(void) {
    struct { char pad[0x24]; char texObj; } *state;
    state = gEnvMapTexRecord;
    return &state->texObj;
}
#pragma dont_inline off

/* Return the indirect texture object the renderer loads into GX_TEXMAP6 for the bump/distort pass. */ void *getDistortTexture(void) {
    #define GetDistortTexture gxStateTexObj
    /* GetDistortTexture: return the indirect texture object the renderer loads
     * into GX_TEXMAP6 for the bump/distort pass. */
    return GetDistortTexture();
    #undef GetDistortTexture
}

/* Return the indirect texture object the renderer loads into GX_TEXMAP6 for the bump/distort pass. */ void *gxGetDistortTexObj(void) {
    #define GetDistortTexture gxStateTexObj
    /* GetDistortTexture: return the indirect texture object loaded into GX_TEXMAP6
     * by GXSetupWaterBumpTevPipelineA's bump/distort pass. */
    return GetDistortTexture();
    #undef GetDistortTexture
}

extern void gxLoadDefaultIndTexMtx(void);
#pragma dont_inline on
/* Load the default indirect-texture matrix, then return the bump-map GXTexObj
   at +0x24 of the global state block held in gBumpMapGfxState. */
/* Load the default indirect-texture matrix, then return the bump-map GXTexObj at +0x24 of the global gBumpMapGfxState block. */ void* gxGetBumpMapTexObjImpl(void) {
    struct { char pad[0x24]; char texObj; } *state;
    gxLoadDefaultIndTexMtx();
    state = gBumpMapGfxState;
    return &state->texObj;
}
#pragma dont_inline off

/* Out-of-line tail-call thunk: load the default indirect-texture matrix and return the bump-map GXTexObj at +0x24 of the global gBumpMapGfxState block via gxGetBumpMapTexObjImpl. */
void *gxGetBumpMapTexObjThunk(void) {
    return gxGetBumpMapTexObjImpl();
}

/* Tail-call: load the default indirect-texture matrix (gxGetBumpMapTexObjImpl) and return
 * the indirect-texture GXTexObj at +0x24 of the global GX state block. */
/* Public alias of gxGetBumpMapTexObjImpl: load the default indirect-texture matrix and return the bump-map GXTexObj; video.c binds it to GX_TEXMAP5. */ void* gxGetBumpMapTexObj(void) {
    return gxGetBumpMapTexObjImpl();
}

/* Tail-call: load the default indirect-texture matrix (gxGetBumpMapTexObjImpl) and return the bump-map GXTexObj at +0x24 of the global GX state block (GX_TEXMAP5). */ void *getBumpMapTexObj(void) {
    /* Tail-call: load the default indirect-texture matrix (gxGetBumpMapTexObjImpl) and return
       the bump-map GXTexObj at +0x24 of the global GX state block (GX_TEXMAP5). */
    return gxGetBumpMapTexObjImpl();
}

extern void *gGXState;
/* Return the GXTexObj at +0x24 of the global GX state block (gGXState);
   the caller loads it as the indirect texture (GXLoadTexObj, map 7). */
void *gxGetSceneTexObj(void) {
    struct { char pad[0x24]; char texObj; } *state = gGXState;
    return &state->texObj;
}

#pragma scheduling on
#pragma dont_inline on
void gxApplyRequestedBlendMode(void) {
    unsigned short none = gNoBlendMode;
    unsigned int req = gRequestedBlendMode;
    if (req == none) {
        GXSetBlendMode(0, 0, 0, 5);
    } else {
        unsigned int lowMapped;
        int high;
        int low;
        int temp;
        temp = gRequestedBlendMode >> 8;
        high = temp;
        low = gRequestedBlendMode & 0xFF;
        lowMapped = gxRemapBlendFactor(low);
        GXSetBlendMode(1, gxRemapBlendFactor(high), lowMapped, 5);
    }
    gAppliedBlendMode = gRequestedBlendMode;
    gRenderRequest[0] = 1;
}
/* Set up GX for the alpha-only overlay pass: skip state sync, disable color writes and enable alpha writes (dst alpha 0), reset the alpha compare, clear the CPU-lighting flag, then use one TEV stage with constant inputs and a constant color (a=4); always returns 1. */ int gxSetupAlphaOverlayState(void)
{
    typedef struct { unsigned char r, g, b, a; } Color4;
    sSkipRenderStateSync = 1;
    GXSetColorUpdate(0);
    GXSetAlphaUpdate(1);
    GXSetDstAlpha(0, 0);
    gxResetAlphaCompare();
    gxRenderStateFlags = (void *)(((unsigned long)gxRenderStateFlags) & 0xFFFFFFF7);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetZMode(1, 6, 0);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevAlphaIn(0, 7, 7, 7, 1);
    GXSetTevAlphaOp(0, 0, 0, 0, 0, 0);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xF);
    ((void (*)(int, Color4))GXSetTevColor)(1, ((Color4 (*)(int, int, int, int))gxPackRGBA)(0, 0, 0, 4));
    return 1;
}

#pragma dont_inline reset

/* Mark a render request pending, force a full GX state refresh and leave any
 * manually controlled pass, then select the simple default pipeline: no
 * culling and TEV stage 0 using the default modulate op on its base inputs. */
void gxResetDefaultState(void) {
    gRenderRequest[0] = 1;
    gxMarkAllStateDirty();
    sSkipRenderStateSync = 0;
    GXSetCullMode(GX_CULL_NONE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
}

extern unsigned char lbl_8055FD84;
extern void gxResetAlphaCompare(void);
extern void gxDisableIndirectTexturing(void);
extern void reapplyEnvMapTexture(void);

extern void GXSetTevOrder(int, int, int, int);
extern void GXSetTevOp(int, int);
#pragma dont_inline on
/* Initialize GX/TEV state: reset alpha/state masks, set four texcoord generators, configure stages, and select matrix 0. */ /* Initialize GX/TEV state: reset alpha/state masks, set four texcoord generators, configure stages, and select matrix 0. */ /* InitRenderState: initialize GX/TEV state for this render path: reset alpha and state masks, set texcoord generators for all four channels, configure TEV stages and select matrix 0. */ void gxInitRenderState(void) {
    /* Initialize GX/TEV state for this render path: reset helpers, enable pending render flags, set texcoord generators, configure stages, and select matrix 0. */
    int texCoord;

    gxResetAlphaCompare();
    lbl_8055FD84 = 1;
    gRenderRequest[0] = 1;
    gxMarkAllStateDirty();
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    texCoord = 0;
    do {
        GXSetTexCoordGen2(texCoord, 1, 4, 0x3C, 0, 0x7D);
        texCoord += 1;
    } while (texCoord < 4);
    gxDisableIndirectTexturing();
    if (gEnvMapTexRecord != 0) reapplyEnvMapTexture();
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetCurrentMtx(0);
}

extern float lbl_80564FE0, lbl_80564FE4;
#pragma push
#pragma opt_common_subs off
void gxDrawFullscreenQuad(void) {
    /* Draw the fullscreen UI quad: identity position matrix, an ortho projection over
     * x 0..640, y 480..0, z 1..2, culling off, then one quad at z=1.5 spanning that
     * range whose texture coords are scaled by the viewport size (w/640, h/448). */
    register float zero = 0.0f;
    register float one = 1.0f;
    float ident[3][4], mtx[3][4], proj[4][4];
    float width, height;
    volatile float *fifo = (volatile float *)0xCC008000;
    {
        float *p = (float *)ident;
        p[1] = zero;
        p[0] = one;
        p[2] = zero;
        p[3] = zero;
        p[4] = one;
        p[5] = zero;
        p[6] = zero;
        p[7] = zero;
        p[8] = one;
        p[9] = zero;
        p[10] = zero;
        p[11] = zero;
        transformToGXPosMtx(mtx, p);
    }
    GXLoadPosMtxImm(mtx, 0);
    C_MTXOrtho(proj, lbl_80564F88, lbl_80564FBC, lbl_80564F88, lbl_80564FE0, lbl_80564F8C, lbl_80564FCC); /* 0, 480, 0, 640, near 1, far 2 */
    GXSetProjection(proj, 1);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    width = (float)*(int *)(gGxParams + 0x24) / lbl_80564FE0;   /* viewport width / 640 */
    height = width * (float)*(int *)(gGxParams + 0x28) / lbl_80564FB8; /* scaled viewport height / 448 */
    GXBegin(0x80, 0, 4);
    /* quad corners (x, y, z=1.5, u, v) pushed straight to the video interface FIFO */
    *fifo = lbl_80564F88; *fifo = lbl_80564F88; *fifo = lbl_80564FE4; *fifo = lbl_80564F88; *fifo = lbl_80564F88;
    *fifo = lbl_80564FE0; *fifo = lbl_80564F88; *fifo = lbl_80564FE4; *fifo = width; *fifo = lbl_80564F88;
    *fifo = lbl_80564FE0; *fifo = lbl_80564FBC; *fifo = lbl_80564FE4; *fifo = width; *fifo = height;
    *fifo = lbl_80564F88; *fifo = lbl_80564FBC; *fifo = lbl_80564FE4; *fifo = lbl_80564F88; *fifo = height;
    drInvalidateVertexFormatCache();
    gGxParams[0] = 1;
    gXformDirty = 1;
}
/* Finish the alpha-overlay pass: copy the framebuffer's viewport region into the
   screen texture, set TEV/blend state to tint it with the overlay color, and
   draw it back over the screen as a fullscreen quad. */
void gxCompositeAlphaOverlay(s32 tintColor) {
    /* GXColor-sized byte struct, used only for the GXSetTevColor call below. */
    typedef struct { unsigned char r, g, b, a; } Color4;

    /* gGxParams +0x1C/+0x20/+0x24/+0x28 hold the viewport x, y, width, height. */
    GXSetTexCopySrc((u16)*(int *)(gGxParams + 0x1C), (u16)*(int *)(gGxParams + 0x20), (u16)*(int *)(gGxParams + 0x24), (u16)*(int *)(gGxParams + 0x28));
    GXSetTexCopyDst((u16)*(int *)(gGxParams + 0x24), (u16)*(int *)(gGxParams + 0x28), 0x27, 0);
    GXCopyTex((void *)gGxScreenTexBuffer, 0);
    __GXSetGenMode();
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    GXSetDstAlpha(0, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXLoadTexObj((char *)&gGxScreenTexBuffer + 4, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 2);
    GXSetTevAlphaOp(0, 0xE, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 4, 7, 1, 7);
    GXSetBlendMode(1, 4, 5, 3);
    GXSetZMode(0, 3, 0);
    GXSetTexCoordGen2(0, 1, 0xC, 0x3C, 0, 0x7D);
    /* gxArgbToRgba returns the tint as a word; pass it to GXSetTevColor as a GXColor. */
    ((void (*)(int, Color4))GXSetTevColor)(1, ((Color4 (*)(unsigned int))gxArgbToRgba)((unsigned int)tintColor));
    gxDrawFullscreenQuad();
}

// Depth queries, pool at 0x804C9984 (gZQueryPool). ZQueryPool_Allocate takes a free
// query, updateSunFlareProjection projects a world point into it (pixel x/y + its 24-bit
// fixed point depth) and queues it for a depth read, and resolveZQueries reads the
// depth back for every queued query. clearZQueryPool releases them all.
typedef struct {
    int x;                 // +0x00 screen pixel column of the point
    int y;                 // +0x04 screen pixel row of the point
    unsigned int z;        // +0x08 point depth, 24-bit fixed point
    unsigned char used;    // +0x0C query is taken from the pool
    unsigned char visible; // +0x0D point is nearer than the depth at its pixel
    float step;            // +0x10 fade step toward the read visibility
    float fade;            // +0x14 faded visibility, 0..1
} ZQuery;

typedef struct {
    ZQuery query[64];      // +0x000 the pool
    ZQuery *pending[64];   // +0x600 queries waiting for their depth read
    int pendingCount;      // +0x700 entries in pending
} ZQueryPool;

#pragma dont_inline reset
/* Release every depth query in the pool: mark all 64 unused/invisible and reset the pending count. */
void clearZQueryPool(void) {
    ZQueryPool *pool = (ZQueryPool *)gZQueryPool;
    int queryIndex;
    for (queryIndex = 0; queryIndex < 64; queryIndex++) {
        pool->query[queryIndex].used = 0;
        pool->query[queryIndex].visible = 0;
    }
    *(int *)((char *)gZQueryPool + 0x700) = 0;
}

/* Shutdown assertion: panic if any of the 64 visibility-test depth queries in the pool is still checked out. */ void ZQueryPool_AssertAllReleased(void) {
    ZQuery *query = (ZQuery *)gZQueryPool;
    int queryIndex;
    /* Panic with "visibility test still in use." if any of the 64 depth queries is still checked out. */
    for (queryIndex = 0; queryIndex < 0x40; queryIndex++, query++) {
        if (query->used != 0) {
            Abend_Panic((const char *)sVisQueryStillInUseMsg);
        }
    }
}

/* Peeks one depth word out of the GX read window at pixel (col,row). The helper
 * lives in an auto-split unit under the misnamed symbol GXInitLightDir, which
 * cannot be renamed because include/revolution/GX/GXLight.h owns that name. */
#define gxReadDepthWord GXInitLightDir

/* Resolve every depth query queued this frame: read back the depth at the
 * query's pixel and mark the query visible when its own depth is nearer than
 * that, then empty the pending queue. */
void resolveZQueries(void) {
    ZQueryPool *pool;
    ZQuery **slot;
    int count = 0;
    ZQuery *query;
    unsigned long depth;
    slot = (ZQuery **)gZQueryPool;
    pool = (ZQueryPool *)slot;
    while (count < pool->pendingCount) {
        query = slot[0x600 / sizeof(ZQuery *)];
        gxReadDepthWord(query->x, query->y, &depth);
        query->visible = query->z < depth;
        slot++;
        count++;
    }
    pool->pendingCount = 0;
}

extern char sVisibilityLimitMessage[];
extern float lbl_80564F88;
#pragma processor 7400
/* Allocate the first unused depth query from the pool, initialize its fade step and state, and return it; panic if all 64 are taken. */ /* Allocate the first unused depth query from the pool, initialize its fade step and state, and return it; panic if all 64 are taken. */ void *ZQueryPool_Allocate(float step) {
    ZQuery *cursor = (ZQuery *)gZQueryPool;
    ZQuery *firstFree = 0;
    int slotIndex = 0;
    int count;

    for (count = 0; count < 0x40; ++count) {
        if (cursor->used == 0) {
            firstFree = (ZQuery *)((char *)gZQueryPool + slotIndex * 0x18);
            break;
        }
        cursor++;
        slotIndex++;
    }
    if (firstFree == 0)
        Abend_Panic(sVisibilityLimitMessage);
    firstFree->used = 1;
    firstFree->visible = 0;
    firstFree->step = step;
    firstFree->fade = 0.0f;
    return firstFree;
}
#pragma processor gekko
/* Free a GX effect/light pool entry: clear its in-use flag at offset 0xC
   (entries come from ZQueryPool_Allocate; flag 0xC is the busy marker). */
void ZQueryPool_Free(void *effect) { ((unsigned char *)effect)[0xC] = 0; }

extern float lbl_80564F88, lbl_80564F8C, lbl_80564FB8, lbl_80564FBC, lbl_80564FE8, lbl_80564FEC;
extern float lbl_80564F88, lbl_80564F8C, lbl_80564FE8, lbl_80564FEC;
#pragma processor 750
/* Projects the sun-flare point to screen, queues it for a depth query when it lands inside
   the 640x448 viewport, and fades the flare's visibility toward 1.0 (0.0 when off screen). */
int updateSunFlareProjection(void *flare, const float *point)
{
  extern unsigned char gGxParams[];
  extern unsigned char gZQueryPool[];
  int screenX = (int) point[0];
  int screenY = (int) (448.0f * point[1] / 480.0f);
  float target;
  if (*(((unsigned char *) flare) + 0xD))
  {
    target = lbl_80564F8C; /* 1.0f */
  }
  else
  {
    target = lbl_80564F88; /* 0.0f */
  }
  if ((((screenX >= 0) && (screenX < 640)) && (screenY >= 0)) && (448 > screenY))
  {
    float farZ;
    float z;
    float delta;
    float nearZ;
    float a;
    float b;
    *((int *) flare) = screenX;
    z = -point[2];
    *(((int *) flare) + 1) = screenY;
    farZ = *((float *) (gGxParams + 8));
    nearZ = *((float *) (gGxParams + 4));
    delta = farZ - nearZ;
    a = (-nearZ) / delta;
    b = (farZ * nearZ) / delta;
    *(((unsigned int *) flare) + 2) = (unsigned int) (16777215.0f + (16777215.0f * (((z * a) - ((farZ * nearZ) / delta)) / (-z))));
    if ((*((int *) (gZQueryPool + 0x700))) < 64)
    {
      *((void **) ((gZQueryPool + 0x600) + ((*((int *) (gZQueryPool + 0x700))) * 4))) = flare;
      ++(*((int *) (gZQueryPool + 0x700)));
    }
  }
  else
  {
    *(((unsigned char *) flare) + 0xD) = 0;
  }
  {
    float old = *((float *) (((char *) flare) + 0x14));
    float step = *((float *) (((char *) flare) + 0x10));
    float value = (step * (target - old)) + old;
    *((float *) (((char *) flare) + 0x14)) = value;
    return value >= 0.00784314f;
  }
}
/* Empty no-op: called during mode/fade transitions with a state value from
 * gSunFlareEffect+0x10, but this build performs no action here. */
/* No-op in the lens-flare path: called from drawLensFlares with the sun-flare state word (gSunFlareEffect+0x10) before drawSunFlare, but this build performs no action here. */ void lensFlareStateNoopHook(void) {}

extern float lbl_80564F88, lbl_80564F8C;
extern unsigned short lbl_802FACC8[];
typedef struct { float x, y, z; } FifoVec3;
typedef struct { FifoVec3 pos; unsigned int color; float u, v; } FifoVtx;
extern void drawFifoTriangles(FifoVtx *, int, unsigned short *, int);
#pragma push
#pragma processor 750
void drawBillboardQuad(float *light, float *pos, float *axisA, float *axisB, unsigned int color, float scale, unsigned int unused)
{
  float p0 = pos[0];
  FifoVtx verts[4];
  unsigned short indices[6];
  float p2 = pos[2];
  float p1 = pos[1];
  float b2 = axisB[2];
  float a1 = axisA[1];
  float a2 = axisA[2];
  float b0 = axisB[0];
  float b1 = axisB[1];
  unsigned int alpha = (((short) color) & 0xFFFFFF) | (((unsigned int) ((int) (light[5] * ((float) ((color >> 9) >> 15))))) << 24);
  float neg;
  float a0 = axisA[0];
  indices[0] = lbl_802FACC8[0];
  if (1)
  {
    indices[1] = lbl_802FACC8[1];
    indices[2] = lbl_802FACC8[2];
    indices[3] = lbl_802FACC8[3];
    indices[4] = lbl_802FACC8[4];
    indices[5] = lbl_802FACC8[5];
    verts[0].pos.x = p0 + (a0 * scale);
    verts[0].pos.y = p1 + (a1 * scale);
    verts[0].pos.z = p2 + (a2 * scale);
    if (1)
    {
      verts[1].pos.x = p0 + (b0 * scale);
      verts[1].pos.y = p1 + (b1 * scale);
      verts[1].pos.z = p2 + (b2 * scale);
      verts[2].pos.x = p0 + (b0 * (-scale));
      verts[2].pos.y = p1 + ((0, b1 * (-scale)));
      verts[2].pos.z = p2 + (b2 * (-scale));
      verts[3].pos.x = p0 + (a0 * (-scale));
      verts[3].pos.y = p1 + ((-scale) * a1);
      verts[3].pos.z = p2 + ((0, a2 * (-scale)));
      verts[3].color = (unsigned long long) alpha;
      verts[2].color = alpha;
      verts[1].color = alpha;
      verts[0].color = alpha;
      verts[2].u = lbl_80564F88;
      verts[0].u = lbl_80564F88;
      verts[3].u = lbl_80564F8C;
      verts[1].u = lbl_80564F8C;
      verts[1].v = lbl_80564F88;
      verts[0].v = lbl_80564F88;
    }
    verts[3].v = lbl_80564F8C;
    verts[2].v = lbl_80564F8C;
  }
  fn_802D68C4(verts, 4, indices);
}
#pragma pop

void gxDisableFog(void) {
    /* Turn fog off by clearing its active flag and mark the state dirty for the next upload. */
    gGxFogState[0] = 0;
    gGxFogState[0x1C] = 1;
}

extern void OSReport(const char *, ...);
extern void GXInitVtxDescList(int);
extern void GXDisableBreakPt(void);
extern void GXLoadTexObj(void *, int);
extern int lbl_8055FDD0;
extern char lbl_8034C204[];
/* Set the render-request +0xC flag so texcoord0 is transformed by GX_TEXMTX0. */ /* Enable texture-matrix 0 for texcoord 0 in the shared render request block
   (request +0xC selects GX_TEXMTX0 instead of GX_IDENTITY in buildDefaultTevPipeline). */
void gxSetTexCoordMtxFlag(void) {
#define texCoordMtxFlag gRenderRequest[12]
    texCoordMtxFlag = 1;
#undef texCoordMtxFlag
}

/* Clear the texcoord0 texture-matrix flag in the render request block (+0xC). */ void gxClearTexCoordMtxFlag(void) {
    /* Clear the render-request texcoord0 matrix flag (+0xC): default TEV uses GX_IDENTITY. */
    gRenderRequest[12] = 0;
}

extern void GXLoadTexMtxImm(void *, unsigned int, unsigned char);
/* Load a 2x4 texture matrix into the indexed GX texture-matrix slot (GX_TEXMTX0 + 3*index). */
/* Load a 2x4 texture matrix into the indexed GX texture-matrix slot (GX_TEXMTX0 + 3*index). */ void gxLoadTexMtx(int texMtxIndex, void *mtx) {
    /* Load a 2x4 texture matrix into the indexed GX texture-matrix slot (GX_TEXMTX0 + 3*index). */
    GXLoadTexMtxImm(mtx, texMtxIndex * 3 + GX_TEXMTX0, GX_MTX_2x4);
}

#pragma push
#pragma scheduling 603
void reinitGXVertexState(void) {
    unsigned int id;

    if (((id = lbl_8055FDD0) & 0x3F) == 0) {
        OSReport(lbl_8034C204, id);
    }
    GXInitVtxDescList(lbl_8055FDD0++);
    GXDisableBreakPt();
}
#pragma pop
/* Start the indirect (bump) texture pass: flag it in the shared render request block
   (+0x0D), bind the texture at (texObj + 0x24) to GX_TEXMAP2, and load indirect texture
   matrix 1 as a diagonal S/T scale with the given exponent. Pairs with
   gxClearIndTexMtxFlag; called by CpuLight_BeginIndirectPass. */
void gxSetIndirectTexture(int texObj, signed char exponent, float scaleS, float scaleT) {
    float indTexMtx[2][3];

    gRenderRequest[13] = 1;
    ((void (*)(void *, int, void *))GXLoadTexObj)((char *)texObj + 0x24, 2, gRenderRequest);
    *(int *)&indTexMtx[0][0] = 0;
    *(int *)&indTexMtx[1][1] = 0;
    *(int *)&indTexMtx[0][1] = 0;
    *(int *)&indTexMtx[0][2] = 0;
    *(int *)&indTexMtx[1][0] = 0;
    *(int *)&indTexMtx[1][2] = 0;
    indTexMtx[0][0] = scaleS;
    indTexMtx[1][1] = scaleT;
    GXSetIndTexMtx(1, indTexMtx, exponent);
}

extern unsigned long tileCaptureIndex;
__declspec(section ".data") extern unsigned char gScreenCaptureBuf[4];
extern int gViFrameCount;
extern unsigned char gFadeMode;
extern float lbl_80564F90;
/* Clear the indirect-texture / bump-pass request flag (render request +0x0D) so
   buildDefaultTevPipeline leaves that stage disabled; pairs with gxSetIndirectTexture. */
void gxClearIndTexMtxFlag(void) {
    unsigned char *indTexMtxFlag = &gRenderRequest[0xD];
    *indTexMtxFlag = 0;
}

extern int lbl_804C5710_int;
/* Reset the GX framebuffer copy/fade state: set the fade mode (arg0), zero the
   frame counter, and clear both pending-copy flags in the state block. */
/* Reset the framebuffer copy/fade state: set the fade mode, zero the frame counter, and clear both pending-copy flags. */ void gxResetFrameCopyState(unsigned char fadeMode) {
    unsigned char *copyState;
    copyState = gScreenCaptureBuf;
    gFadeMode = fadeMode;
    gViFrameCount = 0;
    copyState[1] = 0;
    copyState[0] = 0;
}

/* Nonzero while tileCaptureIndex is >= 0 (a tile-capture grid sweep is in
   progress), 0 when it has been reset to -1. */
int isTileCaptureActive(void) {
    return (tileCaptureIndex >> 0x1FU) ^ 1;
}

extern unsigned short gRequestedBlendMode;
/* Store the requested 16-bit GX blend mode (high byte = src factor, low byte = dst factor).
   The pipeline rebuild (gxApplyRequestedBlendMode) compares this with the applied copy gAppliedBlendMode. */
/* Store the requested 16-bit GX blend mode; gxApplyRequestedBlendMode rebuilds the pipeline when it differs from gAppliedBlendMode. */ void setRequestedBlendMode802D3ECC(unsigned short blendMode) {
    gRequestedBlendMode = blendMode;
}

extern unsigned long gGxDynamicOffset;
extern unsigned long gGxDynamicData;
extern unsigned char gGxFogState[];
extern unsigned long gxPackRGBA();
extern int gxAllocDisplayListBuffer(int);
extern unsigned char gRenderEnabled;
extern int gTileGridWidth;
extern int gTileGridHeight;
extern unsigned char gTileGridMode;
extern int GXSetCullMode(int);
extern int GXSetDrawSyncCallback(void);
extern int VIFlush(void);
extern int gXfbBlock[];
extern int DCFlushRange(void *, unsigned long);
extern int VISetNextFrameBuffer(void *);
extern int VIWaitForRetrace(void);
extern int VISetBlack(int);
extern char gXformDirty;
extern int gLastAppliedRecordHandle;
extern int lbl_804CA2D8[];
extern int lbl_804C5650[];
extern int transformPoint(void *, void *, void *);
extern int mat33Mul(void *, void *, void *);
extern int transformToGXPosMtx(void *, void *);
extern int GXLoadPosMtxImm(void *, int);
extern void gxLoadLightPosMtx(int, int);
extern unsigned long tileCaptureIndex;
extern unsigned char gScreenCaptureBuf[4];
extern int gViFrameCount;
extern unsigned char gFadeMode;
extern unsigned char lbl_8055FD60;
extern float lbl_80564F90;
extern int GXSetDstAlpha(int, int);
extern unsigned long tileCaptureIndex;
extern unsigned char gScreenCaptureBuf[4];
extern int gViFrameCount;
extern unsigned char gFadeMode;
extern unsigned char gAlphaCompareAppliedRef;
extern unsigned char sGxResetRegisterPending;
extern char sGxResetCallbackName;
      extern void KERNEL_AddResetCallback(void (*)(void), void *);
    extern int gXfbBlock[];

/* Compute the view transform as the inverse of the camera transform: copy and
   transpose the camera rotation, rotate and negate its translation, then make
   GX matrix 0 current. The two identical branches mirror the original's
   source-level alias check. */
/* Compute the view transform as the inverse of the camera transform: copy and transpose the camera rotation, rotate and negate its translation, then make GX matrix 0 current. The two identical branches mirror the original's source-level alias check. */ void buildViewXform(void) {
#define gCamera lbl_804C56C0
#define gViewXform lbl_804CA2D8
#define gNegOne lbl_80564F90
    GXXform *camera = (GXXform *)gCamera;
    GXXform *view = (GXXform *)gViewXform;
    view->r = camera->r;
    gxMtx33Transpose(view->r.m);
    if (&view->t == &camera->t) {
        float camX, camY, camZ;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = camera->r.m[1]; m11 = camera->r.m[4]; m12 = camera->r.m[7];
        m00 = camera->r.m[0]; m01 = camera->r.m[3]; m02 = camera->r.m[6];
        m20 = camera->r.m[2]; m21 = camera->r.m[5]; m22 = camera->r.m[8];
        camX = camera->t.x; camY = camera->t.y; camZ = camera->t.z;
        view->t.x = camZ * m20 + (camX * m00 + camY * m10);
        view->t.y = camZ * m21 + (camX * m01 + camY * m11);
        view->t.z = camZ * m22 + (camX * m02 + camY * m12);
    } else {
        float camX, camY, camZ;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = camera->r.m[1]; m11 = camera->r.m[4]; m12 = camera->r.m[7];
        m00 = camera->r.m[0]; m01 = camera->r.m[3]; m02 = camera->r.m[6];
        m20 = camera->r.m[2]; m21 = camera->r.m[5]; m22 = camera->r.m[8];
        camX = camera->t.x; camY = camera->t.y; camZ = camera->t.z;
        view->t.x = camZ * m20 + (camX * m00 + camY * m10);
        view->t.y = camZ * m21 + (camX * m01 + camY * m11);
        view->t.z = camZ * m22 + (camX * m02 + camY * m12);
    }
    view->t.x *= gNegOne;
    view->t.y *= gNegOne;
    view->t.z *= gNegOne;
    GXSetCurrentMtx(0);
}
/* Apply the pending viewport change held in the sViewport settings block (+1 is
   the dirty flag): clear it, set the GX viewport (jittered by field when field
   rendering is enabled), set the matching scissor box, then invalidate the
   cached vertex format. */
void gxApplyPendingViewport() {
    /* If a viewport change is pending in the sViewport settings block, apply it to
     * the GX viewport (jittered by field when field rendering is enabled) and its
     * scissor box, then invalidate the cached vertex format so the next draw
     * reconfigures it. */
#define sViewport           gGxParams
#define gRenderMode         gCurrentRenderMode
#define gNearPlane          lbl_80564F88
#define gFarPlane           lbl_80564F8C
#define invalidateVtxFormat drInvalidateVertexFormatCache
    if (sViewport[1] != 0) {
        sViewport[1] = 0;
        if (*(unsigned char *)((unsigned char *)gRenderMode + 0x18) != 0) {
            /* Field rendering: jitter the viewport's vertical position by field. */
            ((void (*)(unsigned int, float, float, float, float, float, float))GXSetViewportJitter)(
                VIGetNextField(),
                (float)*(int *)(sViewport + 0x1C),
                (float)*(int *)(sViewport + 0x20),
                (float)*(int *)(sViewport + 0x24),
                (float)*(int *)(sViewport + 0x28),
                gNearPlane, gFarPlane);
        } else {
            ((void (*)(float, float, float, float, float, float))GXSetViewport)(
                (float)*(int *)(sViewport + 0x1C),
                (float)*(int *)(sViewport + 0x20),
                (float)*(int *)(sViewport + 0x24),
                (float)*(int *)(sViewport + 0x28),
                gNearPlane, gFarPlane);
        }
        /* The scissor box matches the viewport rectangle. */
        GXSetScissor(*(unsigned int *)(sViewport + 0x1C),
                     *(unsigned int *)(sViewport + 0x20),
                     *(unsigned int *)(sViewport + 0x24),
                     *(unsigned int *)(sViewport + 0x28));
        invalidateVtxFormat();
    }
#undef invalidateVtxFormat
#undef gFarPlane
#undef gNearPlane
#undef gRenderMode
#undef sViewport
}
