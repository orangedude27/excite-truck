// drawlist — draw lists (DrawListWrapper::pool, mrDrawList).
// Recovered TU window 0x802C82C0..0x802CA0A4+thunk (see docs/attribution_analysis.md).
// Static-init thunk initDrawlistState (+ .ctors slot 0x802ED5A8) remains in
// auto/text_802CA0A4_.c pending a promotion pass.
#include <revolution/MTX/mtxtypes.h>
extern char lbl_8055FC34;
extern int sDrawlistCallbackId;
extern int lbl_8055D02C;
extern float lbl_80564F04;
extern float lbl_80564F08;
extern void MRModel_initEntryPools();
extern void LoadIntOptionValue(int, void *, int *);
extern int registerReloadCallback(int, int);
extern int setCachedCullMode(int);
extern void setCameraProjection(float, float, float);
extern float lbl_8055FC6C;
extern void gxCompositeAlphaOverlay(int);
extern void gxResetDefaultState(void);
extern void *lbl_8055FC5C, *lbl_8055FC60, *sViewportWidth, *lbl_8055FC68;
extern void DrawList_setViewport(int, int, int, int);
/* Fixed-size object pool (constructed by objectPoolConstruct/objectPoolInit, popped by
 * objectPoolAlloc, pushed back by objectPoolFree): `count` elements of `stride`
 * bytes carved out of one block and threaded into a free list at +0x10. */
struct ObjectPool {
    void *vtbl;           /* 0x00 */
    char warnWhenEmpty;   /* 0x04 warn when the pool runs dry */
    char ownsBlock;       /* 0x05 */
    const char *name;     /* 0x08 pool name, used by the out-of-memory message */
    void *block;          /* 0x0C */
    void *free;           /* 0x10 free list head */
    int stride;           /* 0x14 element size */
    int count;            /* 0x18 capacity */
    int live;             /* 0x1C elements handed out */
};                        /* 0x20 bytes */

#define DRAWLIST_POOL_CAPACITY  0x10 /* DrawListWrappers the pool holds */
#define DRAWLIST_WRAPPER_SIZE   0x18 /* bytes per DrawListWrapper */

/* DrawListWrapper: the pooled ("mrDrawList") object.  It owns the GenericDrawList
 * built by createGenericDrawList and carries the orientation blendVertexOrientation blends in from
 * frame to frame plus the number of frames blended so far. */
struct DrawListWrapper {
    void *drawList;  /* 0x00 GenericDrawList this wrapper draws through */
    float x;         /* 0x04 accumulated orientation */
    float y;         /* 0x08 */
    float z;         /* 0x0C */
    float w;         /* 0x10 */
    int count;       /* 0x14 frames blended into the orientation */
};                 /* 0x18 bytes */

#define STR_DRAWLIST_POOL   lbl_8034B514 /* "DrawListWrapper::pool" */
#define STR_MR_DRAWLIST     lbl_8034B52C /* "mrDrawList" */
#define sDrawListPool       lbl_8055FC9C /* the ObjectPool of DrawListWrappers */
#define sDrawListLiveCount  lbl_8055FC98 /* DrawListWrappers handed out */

#define NamedAlloc  operatorNew /* void *(int size, const char *name) */
#define Pool_Init   objectPoolConstruct /* (void *pool, const char *name, int count, int stride) */
#define Pool_Alloc  objectPoolAlloc /* void *(void *pool): pop one element */
#define Pool_Free   objectPoolFree /* (void *pool, void *element): push one back */

/* Which GX render state the draw lists are drawing in.  Only 0 is read back
 * (DrawList_isOutsideScene asks whether the module is shut down); the other values record
 * the state the function that set them left GX in: 1 the game's normal one
 * (DrawList_RestoreNormalMode puts it back), 2 the one texSelectSlot/endMeshPass set up,
 * 3 DrawList_BeginProjection's with the world matrix saved, 4 the alpha-only overlay pass
 * DrawList_BeginAlphaOverlay begins, 6 the pass beginDrawListPass begins. */
#define sRenderMode  lbl_8055FC70
#define sOverlayTint lbl_8055FC84 /* colour DrawList_EndAlphaOverlay blends the screen back with */
extern void DrawList_beginOrthoProjection(int);

#define RENDER_MODE_ALPHA_OVERLAY 4 /* GX writes alpha only, see DrawList_BeginAlphaOverlay */
#define RENDER_MODE_NORMAL 1        /* the game's normal GX state */

extern int lbl_8055FC98;
extern void *lbl_8055FC9C;
extern char lbl_8034B514[];
extern void *operatorNew(int, const char *);
extern void *objectPoolConstruct(void *, const char *, int, int);
extern void *objectPoolAlloc(void *);
extern int sScreenHeight;
extern float lbl_80564F18;
extern double lbl_80564F10;
extern void gxSetViewportRect(int, int, int);
extern float lbl_8055FC4C;
extern float gCameraFov;
extern float sDisplayAspectScale;
extern int cachedCullMode;
extern int lbl_8055FC84;
extern void gxApplyCullMode(void);
extern void Texture_InvalidateLastBoundSlot(void);
extern int gxSetupAlphaOverlayState(int);
extern void deleteGenericDrawListThunk(int);
extern unsigned int lbl_804C1410[];
extern unsigned int sSavedDrawListMatrix[];
extern char sDrawListMatrixSaved;
struct DlMtx34 { unsigned int w[12]; };
extern float gOneConst, lbl_80564F00;
extern void applyNullTransformRecord(int);
extern void buildOrthoProjection(float *);
extern void DrawList_loadMatrix(unsigned int *);
extern void PSVECNormalize(void *, void *);
extern void PSVECCrossProduct(void *, void *, void *);

extern char lbl_8055FC94;
__declspec(section ".sdata") extern char lbl_8055D030[];
extern char lbl_8034B4E0[];
extern void Abend_Log(const char *, ...);
extern float lbl_8055FC44;
extern float lbl_8055FC48;

extern int lbl_8055FC70;
extern void HomeMenu_drawUIAndFlush(void);
extern void evictUnusedTextures(void);
extern void resetTextureSlots(void);
extern void HomeMenu_beginFrame(void);
extern int gCurrentModelColor;
extern void gxSetFogColor(unsigned char, unsigned char, unsigned char);
extern float gCameraNearClip;
extern float gCameraFarClip;
extern float gCameraFov;
extern float gViewBackupState[3];
extern unsigned char gDrawListActive;
extern int addMeshVertex(void);
extern int beginMeshPass(void);
extern void drawFifoTriangles(void *, int, unsigned short *, int);

extern int lbl_8055FC70;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055FC74;
extern char lbl_8055FC75;
extern char sWidescreenFlag;
extern char lbl_8055FC8D;
extern float lbl_8055D024;
extern float lbl_80564EFC;
char lbl_8034B498[] = "display_type";
static char lbl_8034B4A8[] = "mr: normal mode";
static char lbl_8034B4B8[] = "mr: widescreen mode";
static char lbl_8034B4CC[] = "mr: letterbox mode";
extern int isWidescreenOptionSet(void);
extern int ConfigGetAspectRatio(void);
extern void setIntOption(int, const char *, int);
extern void *gDisplayType;
/* No-op callback registered under the name "mr" in the drawlist callback table;
 * it does nothing when invoked and is only present to occupy that slot. */
/* No-op callback registered under the name "mr" in the drawlist callback table; present only to occupy that slot. */ void drawListMrNoopCallback(void) {
}

#pragma cplusplus on
extern "C" int optionsTableAllocated(void);
/* Set the mr renderer display mode (normal/widescreen/letterbox), forcing widescreen when the locale or console aspect ratio requires it; update mode flags, screen scale and log. */ extern "C" void setDisplayMode(int requestedMode) {
#define DISPLAY_TYPE_KEY lbl_8034B498
#define LOG_NORMAL_MODE  lbl_8034B4A8
#define LOG_WIDESCREEN_MODE lbl_8034B4B8
#define LOG_LETTERBOX_MODE  lbl_8034B4CC
#define sDisplayType    gDisplayType
#define sWidescreenMode sWidescreenFlag
#define sLetterboxMode  lbl_8055FC8D
#define sScaleX         sDisplayAspectScale
#define sScaleY         lbl_8055D024
#define SCALE_NORMAL    gOneConst
#define SCALE_WIDE      lbl_80564EFC
#define DISPLAY_MODE_NORMAL     0
#define DISPLAY_MODE_WIDESCREEN 1
#define DISPLAY_MODE_LETTERBOX  2
    /* Set the mr renderer display mode (0 normal, 1 widescreen, 2 letterbox),
     * forcing widescreen when the locale requires it or the console is set to
     * 16:9, store it in the "display_type" option, and update the mode flags,
     * the screen scale factors and the log message. */
    int mode = requestedMode;
    if (isWidescreenOptionSet() != 0 || ConfigGetAspectRatio() == DISPLAY_MODE_WIDESCREEN) mode = DISPLAY_MODE_WIDESCREEN;
    sDisplayType = (void *)mode;
    if (optionsTableAllocated() != 0) setIntOption(1, DISPLAY_TYPE_KEY, (int)sDisplayType);
    sWidescreenMode = 0;
    sScaleX = SCALE_NORMAL;
    sScaleY = SCALE_NORMAL;
    sLetterboxMode = 0;
    switch (mode) {
    case DISPLAY_MODE_NORMAL:
        Abend_Log(LOG_NORMAL_MODE);
        break;
    case DISPLAY_MODE_WIDESCREEN:
        Abend_Log(LOG_WIDESCREEN_MODE);
        sWidescreenMode = 1;
        sScaleX = SCALE_WIDE;
        break;
    case DISPLAY_MODE_LETTERBOX:
        Abend_Log(LOG_LETTERBOX_MODE);
        sLetterboxMode = 1;
        sScaleX = SCALE_WIDE;
        sScaleY = SCALE_WIDE;
        break;
    }
#undef DISPLAY_MODE_LETTERBOX
#undef DISPLAY_MODE_WIDESCREEN
#undef DISPLAY_MODE_NORMAL
#undef SCALE_WIDE
#undef SCALE_NORMAL
#undef sScaleY
#undef sScaleX
#undef sLetterboxMode
#undef sWidescreenMode
#undef sDisplayType
#undef LOG_LETTERBOX_MODE
#undef LOG_WIDESCREEN_MODE
#undef LOG_NORMAL_MODE
#undef DISPLAY_TYPE_KEY
}
#pragma cplusplus reset
/* Get the "display_type" setting (0 normal, 1 widescreen, 2 letterbox). */
/* Read the active "display_type" option (0 normal, 1 widescreen, 2 letterbox) cached by setDisplayMode. */ void* getDisplayType(void) {
    return gDisplayType;
}

void DrawList_init(void) {
#pragma push
#pragma scheduling 603
    /* Drawlist module init: reset the view matrix to identity, clear the camera
     * state (aspect 10/10 = 1), allocate the model display entry pools, apply
     * the default projection/fog/transform/display/cull state, and load the
     * "display_type" option with its reload callback when options are active. */
    int ten = 10;
    float *viewMatrix = (float *)lbl_804C1410;
    *viewMatrix++ = 1.0f;
    *viewMatrix++ = 0.0f;
    *viewMatrix++ = 0.0f;
    *viewMatrix++ = 0.0f;
    *viewMatrix++ = 1.0f;
    *viewMatrix++ = 0.0f;
    *viewMatrix++ = 0.0f;
    *viewMatrix++ = 0.0f;
    *viewMatrix++ = 1.0f;
    *viewMatrix++ = 0.0f;
    *viewMatrix++ = 0.0f;
    *viewMatrix++ = 0.0f;
    lbl_8055FC5C = 0;
    lbl_8055FC60 = 0;
    sViewportWidth = (void *)ten;
    lbl_8055FC68 = (void *)ten;
    lbl_8055FC6C = (float)ten / (float)ten;
    MRModel_initEntryPools();
    lbl_8055FC34 = 0;
    setCameraProjection(1.0f, 100.0f, lbl_80564F08);
    lbl_8055FC70 = 0;
    gxSetFogColor(0xC9, 0xC9, 0xEB);
    ((void (*)(void))applyNullTransformRecord)();
    setDisplayMode(0);
    setCachedCullMode(0);
    if (optionsTableAllocated() != 0) {
        LoadIntOptionValue(1, lbl_8034B498, (int *)&gDisplayType);
        sDrawlistCallbackId = registerReloadCallback((int)&lbl_8055D02C, (int)drawListMrNoopCallback);
    }
}
#pragma pop
extern int optionsTableAllocated(void);
extern void releaseCallbackSlot(int, void (*)(void));
extern void mrModelEnd(void);
extern int sDrawlistCallbackId;
extern int blendVertexOrientation(void *, int, int, float, float, float, float, float);
extern int drawGenericDrawListThunk(int);
void DrawList_UnregisterCallbackAndShutdown(void) {
    /* Unregister the "mr" drawlist callback (drawListMrNoopCallback) while the options table is active, invalidate its id, then shut down drawlists via mrModelEnd. */
    if (optionsTableAllocated() != 0) {
        releaseCallbackSlot(sDrawlistCallbackId, drawListMrNoopCallback);
        sDrawlistCallbackId = -1;
    }
    mrModelEnd();
}

/* Prepare draw lists for a render frame: enter normal GX render mode, reset the 0x40 texture draw slots (resetTextureSlots) and register the GX draw-sync callback (HomeMenu_beginFrame); paired with the DrawList_shutdown teardown. */
/* Begins a draw-list frame: set the normal GX render mode, reset the texture draw slots, and register the GX draw-sync callback. */ void DrawList_beginFrame(void) {
    sRenderMode = RENDER_MODE_NORMAL;
    resetTextureSlots();
    HomeMenu_beginFrame();
}

/* Shuts down the draw-list module: flush the UI, release the texture list, and mark rendering stopped. */
void DrawList_shutdown(void) {
#define RENDER_MODE_SHUTDOWN 0
    HomeMenu_drawUIAndFlush();
    evictUnusedTextures();
    sRenderMode = RENDER_MODE_SHUTDOWN;
#undef RENDER_MODE_SHUTDOWN
}

extern void applyNullTransformRecord(int);
extern unsigned int sSavedDrawListMatrix[];
extern char sDrawListMatrixSaved;
extern void buildOrthoProjection(float *);
extern void DrawList_loadMatrix(unsigned int *);
extern float gOneConst, lbl_80564F00;
extern void PSVECNormalize(void *, void *);
extern void PSVECCrossProduct(void *, void *, void *);
#pragma push
#pragma scheduling 603
/* Builds an orthonormal look-at frame into `frame` (row-major 3x4): translation = target, forward row = eye - target, right/up derived from the world up axis. */
void buildLookAtFrame(float *frame, const float *target, const float *eye) {
    float worldUp[3];
    worldUp[0] = 0.0f;
    worldUp[1] = 1.0f;
    worldUp[2] = 0.0f;
    frame[9] = target[0];
    frame[10] = target[1];
    frame[11] = target[2];
    frame[6] = eye[0] - target[0];
    frame[7] = eye[1] - target[1];
    frame[8] = eye[2] - target[2];
    PSVECNormalize(frame + 6, frame + 6);
    PSVECCrossProduct(worldUp, frame + 6, frame);
    PSVECNormalize(frame, frame);
    PSVECCrossProduct(frame + 6, frame, frame + 3);
}
#pragma pop
extern void applyViewMatrixRecord(unsigned int *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
#pragma push
#pragma scheduling full
#pragma dont_inline on
/* Copy the 12-word matrix at src into the current draw-list matrix buffer, then hand words 10..4 to applyViewMatrixRecord. */
void DrawList_loadMatrix(unsigned int *src) {
    register unsigned int v3 = src[3];
    register unsigned int v2 = src[2];
    register unsigned int v1 = src[1];
    unsigned int v11 = src[11];
    unsigned int v4 = src[4];
    unsigned int v5 = src[5];
    unsigned int v6 = src[6];
    unsigned int v7 = src[7];
    unsigned int v8 = src[8];
    unsigned int v9 = src[9];
    unsigned int v10 = src[10];
    register unsigned int v0 = src[0];
    volatile unsigned int *dst = (volatile unsigned int *)lbl_804C1410;
    dst[0] = v0; dst[1] = v1; dst[2] = v2; dst[3] = v3;
    dst[4] = v4; dst[5] = v5; dst[6] = v6; dst[7] = v7;
    dst[8] = v8; dst[9] = v9; dst[10] = v10; dst[11] = v11;
    applyViewMatrixRecord((unsigned int *)dst, v10, v9, v8, v7, v6, v5, v4);
}
#pragma pop
#pragma scheduling invalid_target
#pragma scheduling on
/* Return the buffer holding the current camera/view matrix (a 3x4 float matrix). */
/* Return a pointer to the current draw-list/view matrix buffer (12-word 3x4 at lbl_804C1410). */ void *DrawList_getCurrentMatrix(void) {
#define sCurrentMatrix lbl_804C1410
    return sCurrentMatrix;
#undef sCurrentMatrix
}

extern void *gSavedFadeColor;
/* Store the packed ARGB color (default 0xFF7F7F7F gray) later applied to GX state by HomeMenu_applySavedFade. */
/* Store the packed ARGB fade color (default 0xFF7F7F7F gray) that HomeMenu_applySavedFade later passes to HomeMenu_setFade. */ void setSavedFadeColor(void* fadeColor) {
    gSavedFadeColor = fadeColor;
}

void *DrawList_saveViewport(void *savedViewport, int x, int y, int width, int height) {
    /* Save the current viewport rectangle, then set a new one. */
    #define gViewportX      lbl_8055FC5C
    #define gViewportY      lbl_8055FC60
    #define gViewportWidth  sViewportWidth
    #define gViewportHeight lbl_8055FC68
    *(int *)((unsigned char *)savedViewport) = (int)gViewportX;
    *(int *)((unsigned char *)savedViewport + 4) = (int)gViewportY;
    *(int *)((unsigned char *)savedViewport + 8) = (int)gViewportWidth;
    *(int *)((unsigned char *)savedViewport + 0xC) = (int)gViewportHeight;
    DrawList_setViewport(x, y, width, height);
    #undef gViewportHeight
    #undef gViewportWidth
    #undef gViewportY
    #undef gViewportX
    return savedViewport;
}

extern void DrawList_setViewport(int, int, int, int);
extern void fn_80128668(void *);
/* Restore the viewport rectangle saved by DrawList_saveViewport (x, y, width, height at +0,+4,+8,+0xC); when freeBuffer is positive, also free the saved buffer. */
void *DrawList_restoreViewport(void *savedViewport, int freeBuffer) {
    if (savedViewport != 0) {
        DrawList_setViewport(*(int *)((unsigned char *)savedViewport), *(int *)((unsigned char *)savedViewport + 4), *(int *)((unsigned char *)savedViewport + 8), *(int *)((unsigned char *)savedViewport + 0xC));
        if (freeBuffer > 0) {
            fn_80128668(savedViewport);
        }
    }
    return savedViewport;
}

#pragma push
#pragma scheduling invalid_target
/* Sets the current viewport rectangle (and aspect), applying a vertical scale/offset adjustment when the relevant flags are set, then updates the projection and scissor state. */
void DrawList_setViewport(int x, int y, int width, int height) {
    /* Sets the current viewport rectangle (and aspect), applying a vertical scale/offset adjustment when the relevant flags are set, then updates the projection and scissor state. */
    #define gViewMode lbl_8055FC74
    #define sLetterboxMode lbl_8055FC8D
    #define sScaleY lbl_8055D024
    #define gRadPerDeg lbl_80564F18
    #define sReferenceHeight sScreenHeight
    #define gViewportWidth sViewportWidth
    #define gViewportX lbl_8055FC5C
    #define gViewportY lbl_8055FC60
    #define gViewportHeight lbl_8055FC68
    #define gAspect lbl_8055FC6C
    #define gRightSlope lbl_8055FC44
    int half;
    int deltaY;
    unsigned int rounding;
    if ((unsigned char)gViewMode == 0 && (unsigned char)sLetterboxMode != 0) {
        rounding = (unsigned int)sReferenceHeight >> 31;
        rounding += (unsigned int)sReferenceHeight;
        half = (int)rounding >> 1;
        deltaY = y - half;
        y = half + (int)(gRadPerDeg + sScaleY * (float)deltaY);
        height = (int)(gRadPerDeg + (float)height * sScaleY);
    }
    gViewportWidth = (void *)width;
    gViewportX = (void *)x;
    gViewportY = (void *)y;
    gViewportHeight = (void *)height;
    gAspect = (float)width / (float)height;
    gxSetViewportRect(x, y, width);
    setTexelScale(width, gRightSlope);
}
#pragma pop

/* Apply the stored value (set by setSavedFadeColor) via HomeMenu_setFade, passing flags' low bit as its byte argument. */
/* Apply the saved home-menu fade colour through HomeMenu_setFade, enabling the fade when the low bit of flags is set and disabling it otherwise. */
void HomeMenu_applySavedFade(int flags) {
    HomeMenu_setFade(gSavedFadeColor, flags & 1);
}

extern void *lbl_8055FC5C, *lbl_8055FC60, *sViewportWidth, *lbl_8055FC68;
/* Turn the screen fade on with the given packed aRGB color (HomeMenu_setFade with on=1); bakeTrackMarkerTexture uses it to fade in white. */
void enableFadeWithColor(unsigned int color) {
    HomeMenu_setFade(color, 1);
}

extern unsigned int lbl_804C1410[];
extern void PSQUATMultiply(void *, unsigned int, void *);
extern void MRModelSetTransform(unsigned int);
extern void DrawList_setupMode2(void);
#pragma scheduling invalid_target
/* Return the distance from the camera position (the view-matrix translation at lbl_804C1410+0x24) to the packed point passed in `point`. */
void DrawList_distanceToCamera(unsigned int point) {
    PSQUATMultiply((void *)&lbl_804C1410[9], point, lbl_804C1410);
}

extern void PSVECSquareDistance(void *, unsigned int, void *);
/* Tail-call PSVECSquareDistance for the squared distance from the camera position (view matrix at lbl_804C1410+0x24) to point. */ void DrawList_squaredDistanceToCamera(unsigned int point) {
    /* Tail-call PSVECSquareDistance to measure squared distance from the cached Vec at lbl_804C1410+0x24 to *point (raw bit pointer). */
    PSVECSquareDistance((void *)&lbl_804C1410[9], point, lbl_804C1410);
}

#pragma scheduling reset
extern void *lbl_8055FC5C, *lbl_8055FC60, *sViewportWidth, *lbl_8055FC68;
extern double lbl_80564F10;
extern float lbl_80564F18, lbl_80564F1C;
#pragma scheduling on
/* Builds an orthographic projection matrix for the current viewport (gViewportX/Y/Width/Height) into orthoMtx. */ void buildOrthoProjectionMatrix(float *orthoMtx) {
#define gViewportX      lbl_8055FC5C
#define gViewportY      lbl_8055FC60
#define gViewportWidth  sViewportWidth
#define gViewportHeight lbl_8055FC68
#define gRightSlope     lbl_8055FC44
#define gFarValue       sDisplayAspectScale
    float halfExtent;
    float ty;
    float tx;

    halfExtent = (0.5f * (float)(int)gViewportWidth) / gRightSlope;
    halfExtent *= 1.0f / gFarValue;

    orthoMtx[0] = 1.0f;
    orthoMtx[1] = 0.0f;
    orthoMtx[2] = 0.0f;
    orthoMtx[3] = 0.0f;
    orthoMtx[4] = -1.0f;
    orthoMtx[5] = 0.0f;
    orthoMtx[6] = 0.0f;
    orthoMtx[7] = 0.0f;
    orthoMtx[8] = 1.0f;
    ty = (float)(int)gViewportY + 0.5f * (float)(int)gViewportHeight;
    tx = (float)(int)gViewportX + 0.5f * (float)(int)gViewportWidth;
    orthoMtx[11] = -halfExtent;
    orthoMtx[10] = ty;
    orthoMtx[9] = tx;
#undef gViewportX
#undef gViewportY
#undef gViewportWidth
#undef gViewportHeight
#undef gRightSlope
#undef gFarValue
}
/* Builds the 12-float ortho projection matrix into orthoMtx: scale rows from the
 * viewport size (gViewportX/Y/Width/Height), the right-slope (gRightSlope) and the
 * far value (gFarValue); the gViewMode flag picks between full and letterboxed scale. */
void buildOrthoProjection(float *orthoMtx) {
#define gViewportX      lbl_8055FC5C
#define gViewportY      lbl_8055FC60
#define gViewportWidth  sViewportWidth
#define gViewportHeight lbl_8055FC68
#define gViewMode       lbl_8055FC74
#define gRightSlope     lbl_8055FC44
#define gFarValue       sDisplayAspectScale
    float halfExtent;
    float orthoScale;
    float ty;
    float tx;

    halfExtent = (0.5f * (float)(int)gViewportWidth) / gRightSlope;
    if ((unsigned char)gViewMode == 0) {
        halfExtent *= 1.0f / gFarValue;
    }
    if ((unsigned char)gViewMode != 0) {
        orthoScale = 1.0f;
    } else {
        orthoScale = 1.0f / gFarValue;
    }

    orthoMtx[0] = orthoScale;
    orthoMtx[1] = 0.0f;
    orthoMtx[2] = 0.0f;
    orthoMtx[3] = 0.0f;
    orthoMtx[4] = -1.0f;
    orthoMtx[5] = 0.0f;
    orthoMtx[6] = 0.0f;
    orthoMtx[7] = 0.0f;
    orthoMtx[8] = 1.0f;
    ty = (float)(int)gViewportY + 0.5f * (float)(int)gViewportHeight;
    tx = (float)(int)gViewportX + 0.5f * (float)(int)gViewportWidth;
    orthoMtx[11] = -halfExtent;
    orthoMtx[10] = ty;
    orthoMtx[9] = tx;
#undef gViewportX
#undef gViewportY
#undef gViewportWidth
#undef gViewportHeight
#undef gViewMode
#undef gRightSlope
#undef gFarValue
}
/* Copy the current draw-list matrix (the 12-word 3x4 at lbl_804C1410) into dst.
 * The four word-pairs plus a trailing scalar/pair/scalar split reproduces the
 * compiler's paired load/store schedule for the copy. */
void DrawList_copyCurrentMatrix(unsigned int *dst) {
#define sCurrentMatrix lbl_804C1410
    struct MtxPair { unsigned int first; unsigned int second; };
    struct MtxTail { unsigned int first; struct MtxPair pair; unsigned int last; };
    struct MtxPair *outPairs = (struct MtxPair *)dst;
    struct MtxPair *curPairs = (struct MtxPair *)sCurrentMatrix;
    struct MtxTail *outTail = (struct MtxTail *)((char *)dst + 0x20);
    struct MtxTail *curTail = (struct MtxTail *)((char *)sCurrentMatrix + 0x20);
    outPairs[0] = curPairs[0];
    outPairs[1] = curPairs[1];
    outPairs[2] = curPairs[2];
    outPairs[3] = curPairs[3];
    outTail->first = curTail->first;
    outTail->pair = curTail->pair;
    outTail->last = curTail->last;
#undef sCurrentMatrix
}

extern void texSelectSlot(void);
/* Mode-2 draw-list setup: bind the incoming texture slot (r3) through texSelectSlot, then record render mode 2. */
void DrawList_setupMode2(void) {
    texSelectSlot();
    sRenderMode = 2;
}

#pragma dont_inline on
/* RealName: DrawList_QueueApplyAndBeginMode2 */
/* Apply the draw record at source as GX state, then run handle's mode-2 draw-list setup. */ /* Queue and apply the draw record at source as the current GX state, then run handle's mode-2 draw-list setup (select texture slot, set render mode 2). */ void DrawList_beginMode2Draw(int handle, int source) {
    /* Queue the draw record at `source`, apply it as the current GX state, then run `handle`'s mode-2 draw-list setup. */
    MRModelSetTransform(source);
    ((void (*)(int))DrawList_setupMode2)(handle);
}
#pragma dont_inline reset
/* Reset the current GX material/vertex state to its default (applyNullTransformRecord),
 * then run the mode-2 draw-list setup: select texture slot `texSlot` and set
 * the draw mode to 2. Like DrawList_beginMode2Draw, but resets to the default instead of
 * applying a queued draw record first. */
/* Resets GX material/vertex state to its default via applyNullTransformRecord, then runs mode-2 draw-list setup on texSlot. Like DrawList_beginMode2Draw, but resets to the default instead of applying a queued draw record first. */ /* Resets GX material/vertex state to its default (applyNullTransformRecord), then runs mode-2 draw-list setup on texSlot. Like DrawList_beginMode2Draw, but resets to the default instead of applying a queued draw record first. */ void DrawList_ResetAndBeginMode2(int texSlot) {
    applyNullTransformRecord(texSlot);
    ((void (*)(int))DrawList_setupMode2)(texSlot);
}
#pragma dont_inline off

#pragma use_lmw_stmw off
/* Begin a 2D draw-list pass: back up the current draw-list matrix (lbl_804C1410)
 * into sSavedDrawListMatrix and flag the save as active, build an orthographic projection
 * matrix, load it as the current GX matrix, then reset material/vertex state while
 * selecting texture slot `texSlot`. */
/* Begin an orthographic draw-list pass: save the current world matrix, build and load the ortho projection (buildOrthoProjection), then reset GX state on texSlot via mode-2 setup. */ void DrawList_beginOrthoProjection(int texSlot) {
    struct DlMtx34 *currentMtx = (struct DlMtx34 *)lbl_804C1410;
    struct DlMtx34 *savedMtx = (struct DlMtx34 *)sSavedDrawListMatrix;
    float orthoMtx[12];

    *savedMtx = *currentMtx;
    sDrawListMatrixSaved = 1;
    buildOrthoProjection(orthoMtx);
    DrawList_loadMatrix((unsigned int *)orthoMtx);
    ((void (*)(int))DrawList_ResetAndBeginMode2)(texSlot);
}

#pragma use_lmw_stmw off
/* Save the current draw-list matrix (lbl_804C1410) into the backup slot (sSavedDrawListMatrix) and flag that a save is active, then build a perspective projection matrix with buildOrthoProjectionMatrix, load it as the current GX matrix, and reset material/vertex state while selecting texture slot `texSlot`. */
/* Begin a draw-list projection pass: save the current world matrix, build the projection matrix (buildOrthoProjectionMatrix), load it, then reset GX state on texSlot via mode-2 setup. Twin of DrawList_beginOrthoProjection. */ /* Save the current draw-list matrix into its backup slot and flag the save, then build a perspective projection matrix, load it as the current GX matrix, and reset material/vertex state while selecting the given texture slot. */ void DrawList_beginProjection(int texSlot) {
    struct DlMtx34 *currentMtx = (struct DlMtx34 *)lbl_804C1410;
    struct DlMtx34 *savedMtx = (struct DlMtx34 *)sSavedDrawListMatrix;
    float projMtx[12];

    *savedMtx = *currentMtx;
    sDrawListMatrixSaved = 1;
    buildOrthoProjectionMatrix(projMtx);
    DrawList_loadMatrix((unsigned int *)projMtx);
    ((void (*)(int))DrawList_ResetAndBeginMode2)(texSlot);
}

#pragma dont_inline on
/* Return the draw lists to the game's normal GX state: if a matrix was saved
 * before an overlay pass, reload it, then clear the saved-matrix flag. */
void DrawList_RestoreNormalMode(void) {
    sRenderMode = RENDER_MODE_NORMAL;
    if ((unsigned char)sDrawListMatrixSaved != 0) {
        DrawList_loadMatrix(sSavedDrawListMatrix);
    }
    sDrawListMatrixSaved = 0;
}
#pragma dont_inline reset

/* Tail-forward the caller's indexed-triangle batch (vertices, vertex count, indices, index count — still in registers) to drawFifoTriangles. */
void DrawList_SubmitTriangles(void *vertices, int vertexCount, unsigned short *indices, int indexCount) {
    drawFifoTriangles(vertices, vertexCount, indices, indexCount);
}

/* Begin a deferred draw-list pass when the mesh pass is available: mark lists active, enter render mode 6, and report success. */
int beginDrawListPass(void) {
    if (beginMeshPass() != 0) {
        gDrawListActive = 1;
        sRenderMode = 6;
        return 1;
    }
    return 0;
}

/* Keeps the drawlist-active flag set only if it is already set and addMeshVertex reports no pending work; otherwise clears it. */
void updateDrawListActiveFlag(void) {
    unsigned char keepFlag = 0;
    if (gDrawListActive != 0 && addMeshVertex() == 0) {
        keepFlag = 1;
    }
    gDrawListActive = keepFlag;
}

extern void endMeshPass(void);
/* End the pending mesh pass -- endMeshPass flushes the mesh vertex/index buffers
 * and drops the mesh mode to idle -- and put the draw lists in render mode 2,
 * the GX state that mesh pass leaves behind. */
/* End the pending mesh pass (flush buffers, set mesh mode idle) and record render mode 2, the GX state the pass leaves behind. */ void DrawList_endMeshPass(void) {
    endMeshPass();
    sRenderMode = 2;
}

#pragma scheduling on
/* Project a world-space point to screen space: subtract the camera position from the
 * camera matrix at lbl_804C1410, multiply by its rotation rows, perspective-divide by
 * gRightSlope * max(view depth, near clip), and map through the viewport origin/size.
 * screenPos receives screen x, y and the view depth (needed by isScreenPosVisible). */
void projectWorldToScreen(const float *worldPos, float *screenPos)
{
    float *m = (float *)lbl_804C1410;
    float dx = worldPos[0] - m[9];
    float dy;
    float dz;
    float rx;
    float ry;
    float rz;
    float limit;
    float scale;
    float sx;
    float sy;
    float temp;

    screenPos[0] = dx;
    temp = worldPos[1] - m[10];
    dy = temp;
    screenPos[1] = dy;
    dz = worldPos[2] - m[11];
    screenPos[2] = dz;

    rx = m[2] * dz + (dy * m[1] + dx * m[0]);
    ry = m[5] * dz + (dy * m[4] + dx * m[3]);
    rz = m[8] * dz + (dy * m[7] + dx * m[6]);

    screenPos[0] = rx;
    screenPos[1] = ry;
    screenPos[2] = rz;

    limit = (gCameraNearClip > rz) ? gCameraNearClip : rz;
    scale = 1.0f / (lbl_8055FC44 * limit);
    sx = scale * screenPos[0];
    sy = lbl_8055FC6C * (scale * -screenPos[1]);
    screenPos[0] = (float)(int)lbl_8055FC5C + (0.5f * (float)(int)sViewportWidth) * (1.0f + sx);
    screenPos[1] = (float)(int)lbl_8055FC60 + (0.5f * (float)(int)lbl_8055FC68) * (1.0f + sy);
}
/* Returns the current viewport aspect ratio (width / height), cached in lbl_8055FC6C
   by viewport setup and used to scale projected vertical coordinates. */
/* Return the cached viewport aspect ratio (width/height), used to scale projected vertical coordinates. */ float getViewportAspect(void) { return lbl_8055FC6C; }

extern float s_floatEpsilon[];
extern float gCameraNearClip, gCameraFarClip;
#pragma scheduling on
/* Return 1 when a projected screen position is on screen: view depth z strictly between
 * the near/far clips (with float epsilon slack) and x/y inside the viewport rect grown
 * by the margin in margin (callers pass a per-effect margin, e.g. for sun flares/markers). */
int isScreenPosVisible(float *pos, float margin) {
    float x;
    float y;
    float z;
    int result = 0;

    z = pos[2];
    if (z > gCameraNearClip + (*(float *)&s_floatEpsilon) &&
        z < gCameraFarClip - (*(float *)&s_floatEpsilon)) {
        x = pos[0];
        if (x >= (float)(int)lbl_8055FC5C - margin &&
            x < margin + (float)((int)lbl_8055FC5C + (int)sViewportWidth)) {
            y = pos[1];
            if (y >= (float)(int)lbl_8055FC60 - margin &&
                y < margin + (float)((int)lbl_8055FC60 + (int)lbl_8055FC68)) {
                result = 1;
            }
        }
    }
    return result;
}
#pragma scheduling on
int DrawList_isOutsideScene(void) {
    /* True when no draw-list render pass is active (the render-mode flag is 0). */
    return sRenderMode == 0;
}

/* Begin a 2D draw-list pass through DrawList_beginOrthoProjection (saving the world matrix) and record render mode 3. */
void DrawList_setupMode3(void) {
    ((void (*)(void))DrawList_beginOrthoProjection)();
    sRenderMode = 3;
}

#pragma scheduling invalid_target
/* For a valid texture index (not -1/-2) raise the draw guard and record whether mode is 1 in the FOV flag; for an invalid index clear both. Then select the texture through selectTexture. */
/* Select a texture and set view flags: a valid slot (not -1/-2) marks the view active and forces recalc when mode is 1; an invalid slot clears both. */ void selectViewTexture(int textureIndex, int mode) {
#define gViewMode    lbl_8055FC74
#define gForceRecalc lbl_8055FC75
    /* Select a texture and set the view flags: a valid slot marks the view active
     * and forces a recalculation when mode is 1; an invalid slot clears both. */
    int forceRecalc;
    if (textureIndex != -1 && textureIndex != -2) {
        forceRecalc = mode == 1;
        gForceRecalc = forceRecalc;
        gViewMode = 1;
    } else {
        gViewMode = 0;
        gForceRecalc = 0;
    }
    selectTexture(textureIndex);
}
#pragma scheduling on
extern void DrawList_beginOrthoProjection(int);
extern void DrawList_RestoreNormalMode(void);
extern int lbl_8055FC70;
extern int selectTexture(void);
extern char lbl_8055FC74;
extern char lbl_8055FC75;
extern int sScreenWidth;
extern int sScreenHeight;
extern void drawSolidScreenQuad(int, int, int, int, int);
#pragma dont_inline on
/* Begin an ortho draw-list pass with texture slot -1 (DrawList_beginOrthoProjection(-1));
 * the dont_inline pragma keeps this wrapper a real tail call. */
void DrawList_beginOrthoDefault(void) {
#pragma dont_inline off
    DrawList_beginOrthoProjection(-1);
}

/* Tail-call wrapper for DrawList_RestoreNormalMode: restores the
 * normal GX render mode and reapplies the saved matrix state if pending. */
/* Ends an ortho pass: tail-call DrawList_RestoreNormalMode to return to the normal GX render mode and reload a saved matrix if pending. */ void DrawList_endOrtho(void) {
    DrawList_RestoreNormalMode();
}

/* Draw a solid-color axis-aligned rectangle from (left,top) to (right,bottom) inside a temporary mode-1 mesh pass: begin the pass, append the four triangle-strip corners, then flush. */
void drawSolidScreenQuad(int left, int top, int right, int bottom, int color) {
    if (((int (*)(int))beginMeshPass)(4) != 0) {
        ((int (*)(int, int, float, float, float, float, float))addMeshVertex)(color, 0, (float)right, (float)top, 0.0f, 0.0f, 0.0f);
        ((int (*)(int, int, float, float, float, float, float))addMeshVertex)(color, 0, (float)left, (float)top, 0.0f, 0.0f, 0.0f);
        ((int (*)(int, int, float, float, float, float, float))addMeshVertex)(color, 1, (float)right, (float)bottom, 0.0f, 0.0f, 0.0f);
        ((int (*)(int, int, float, float, float, float, float))addMeshVertex)(color, 1, (float)left, (float)bottom, 0.0f, 0.0f, 0.0f);
        endMeshPass();
    }
}

/* Finish a mode-3 overlay pass: record render mode 2 (the GX state the mesh draw leaves behind), then restore the normal draw-list mode and any saved matrix. */
void DrawList_endOverlayPass(void) {
    sRenderMode = 2;
    DrawList_RestoreNormalMode();
}

#pragma processor 750
/* Draw a screen-space textured quad: when the mesh pass can start, emit the four
 * corners as two triangles with the given UVs and packed RGBA color, then end it. */
void drawTexturedScreenQuad(float u0, float v0, float u1, float v1, int left, int top, int right, int bottom, int color) {
    if (((int (*)(int))beginMeshPass)(4) != 0) {
        ((int (*)(int, int, float, float, float, float, float))addMeshVertex)(color, 0, (float)right, (float)top, 0.0f, u1, v0);
        ((int (*)(int, int, float, float, float, float, float))addMeshVertex)(color, 0, (float)left, (float)top, 0.0f, u0, v0);
        ((int (*)(int, int, float, float, float, float, float))addMeshVertex)(color, 1, (float)right, (float)bottom, 0.0f, u1, v1);
        ((int (*)(int, int, float, float, float, float, float))addMeshVertex)(color, 1, (float)left, (float)bottom, 0.0f, u0, v1);
        endMeshPass();
    }
}
#pragma processor reset

#pragma dont_inline on
/* Draw a full-screen quad from (0,0) to the current screen width/height in the given color. */
/* Begin a default ortho draw pass, draw a solid quad over the whole screen in fillColor, then end the pass. */ void drawFullscreenQuad(int fillColor) {
#define screenWidth sScreenWidth
#define screenHeight sScreenHeight
    DrawList_beginOrthoDefault();
    drawSolidScreenQuad(0, 0, screenWidth, screenHeight, fillColor);
    DrawList_endOrtho();
#undef screenHeight
#undef screenWidth
}
#pragma dont_inline reset
/* Log a one-shot warning through the abend logger that mrFullscreenAdd is not supported; the flag suppresses repeats. */ void DrawList_warnFullscreenAddUnsupported(void) {
#define sFullscreenWarned lbl_8055FC94
#define sFormatString lbl_8055D030
#define sUnsupportedMessage lbl_8034B4E0
#define ReportOnce Abend_Log
    /* Report once that mrFullscreenAdd is unavailable; the one-shot flag keeps
       the message from being printed on every call. */
    if ((unsigned char)sFullscreenWarned != 0) return;
    sFullscreenWarned = 1;
    ReportOnce((const char *)sFormatString, sUnsupportedMessage);
#undef sFullscreenWarned
#undef sFormatString
#undef sUnsupportedMessage
#undef ReportOnce
}

extern float PSVECDotProduct(const Vec *, const Vec *);
extern float __fabsf(float);
extern float lbl_80564F20, lbl_8055FC50, lbl_8055FC54, lbl_8055FC58;
#pragma scheduling invalid_target
/* Test whether a 3D point lies inside the current view volume, optionally reporting a status byte and the point's view-space depth. */
/* Test whether a 3D point lies inside the current view volume, optionally reporting a status byte and the point's view-space depth. */ int isPointInViewVolume(const float *position, unsigned char *status, float *depth, float tolerance) {
#define gViewMatrix        lbl_804C1410
#define gNearClip          gCameraNearClip
#define gFarClip           gCameraFarClip
#define gRightSlope        lbl_8055FC44
#define gUpSlope           lbl_8055FC50
#define gRightSlack        lbl_8055FC54
#define gUpSlack           lbl_8055FC58
#define gFarMarginFactor   lbl_80564F20
#define gZeroFloat         lbl_80564F00
    float *matrix;
    Vec delta;
    float dx;
    float dy;
    float dz;
    float viewDepth;
    float absRight;
    float absUp;
    float scaledLimit;
    float rightLimit;
    float upLimit;

    if (status != 0) {
        *status = 1;
    }

    matrix = (float *)gViewMatrix;
    dx = position[0] - matrix[9];
    dy = position[1] - matrix[10];
    dz = position[2] - matrix[11];
    delta.x = dx;
    delta.y = dy;
    delta.z = dz;

    viewDepth = PSVECDotProduct(&delta, (Vec *)(matrix + 6));
    if ((viewDepth < gNearClip - tolerance) || (viewDepth > gFarClip + tolerance)) {
        return 0;
    }
    if (viewDepth - tolerance > gFarClip - gFarMarginFactor * gFarClip) {
        return 0;
    }

    absRight = (float)__fabs((double)PSVECDotProduct(&delta, (Vec *)matrix));
    scaledLimit = viewDepth * gRightSlope;
    rightLimit = gZeroFloat;
    rightLimit = (rightLimit > scaledLimit) ? rightLimit : scaledLimit;
    if (absRight > rightLimit + tolerance * gRightSlack) {
        return 0;
    }

    absUp = (float)__fabs((double)PSVECDotProduct(&delta, (Vec *)((float *)gViewMatrix + 3)));
    scaledLimit = viewDepth * gUpSlope;
    upLimit = gZeroFloat;
    upLimit = (upLimit > scaledLimit) ? upLimit : scaledLimit;
    if (absUp > upLimit + tolerance * gUpSlack) {
        return 0;
    }

    if (depth != 0) {
        *depth = viewDepth - tolerance;
    }
    return 1;
#undef gZeroFloat
#undef gFarMarginFactor
#undef gUpSlack
#undef gRightSlack
#undef gUpSlope
#undef gRightSlope
#undef gFarClip
#undef gNearClip
#undef gViewMatrix
}
#pragma scheduling on
/* View-volume containment test for a position: calls the full checker without
 * a distance output, still updating the caller's status byte. */
/* View-volume containment test that discards the depth output but still updates the caller's status byte. */ int isPointInViewVolumeNoDepth(void *position, unsigned char *status, float tolerance) {
    return isPointInViewVolume(position, status, 0, tolerance);
}

#pragma dont_inline on
/* View-volume containment test for a position with no status or depth output: both are discarded (status 0, depth 0). */
int isPointInViewVolumeNoStatus(void *position, float tolerance) {
    return isPointInViewVolumeNoDepth(position, 0, tolerance);
}
#pragma dont_inline off
extern int isPointInViewVolumeNoDepth(void *, unsigned char *, float);
extern void setCameraProjection(float, float, float);
extern float gCameraNearClip;
extern float gCameraFarClip;
extern float gCameraFov;
extern float gViewBackupState[];
extern float lbl_80564F24, lbl_80564F28, lbl_8055FC88;
extern float lbl_8055FC50, lbl_8055FC54, lbl_8055FC58;
extern double __ieee754_tan(double);
extern double atan(double);
extern double sin(double);
extern double cos(double);
extern void gxSetProjectionParams(float, float, float, float);
#pragma scheduling invalid_target
/* Scale near/far clip planes by a factor, keeping the originals in gViewBackupState. */ void scaleClipPlanes(float factor) {
#define gViewBackup gViewBackupState
#define gNearClip   gCameraNearClip
#define gFarClip    gCameraFarClip
    /* Scale the current near/far clip planes by a factor, back up the originals
       in the view backup triple, then reapply the projection. */
    float newNear;
    float newFar;
    float oldNear;
    float oldFar;
    oldNear = gNearClip;
    oldFar = gFarClip;
    newNear = oldNear * factor;
    newFar = oldFar * factor;
    gViewBackup[0] = oldNear;
    gViewBackup[1] = oldFar;
    gNearClip = newNear;
    gFarClip = newFar;
    setCameraProjection(newNear, newFar, gViewBackup[2]);
#undef gFarClip
#undef gNearClip
#undef gViewBackup
}
#pragma scheduling on
/* Restores the backed-up view/projection parameters by reapplying the saved
 * triple in gViewBackupState[0..2] through setCameraProjection. */
void DrawList_reapplyProjection(void) {
    /* Reapply the backed-up near/far/FOV triple to refresh the derived view/projection values. */
    setCameraProjection(gViewBackupState[0], gViewBackupState[1], gViewBackupState[2]);
}

/* Save the current near/far planes and field of view into the 3-float vector
 * at out, then apply the caller's new values through setCameraProjection. */
void *DrawList_saveProjection(void *out) {
#define gNearClip gCameraNearClip
#define gFarClip  gCameraFarClip
#define gFov      gCameraFov
    ((float *)out)[0] = gNearClip;
    ((float *)out)[1] = gFarClip;
    ((float *)out)[2] = gFov;
    ((void (*)())setCameraProjection)(out);
    return out;
#undef gNearClip
#undef gFarClip
#undef gFov
}

/* Reapplies the saved near/far/FOV triple and returns the buffer; frees it when freeBuffer is positive. */ void *DrawList_restoreProjection(void *savedParams, int freeBuffer) {
    /* Destructor helper: apply stored projection parameters, then optionally free the object. */
    if (savedParams != 0) {
        setCameraProjection(((float *)savedParams)[0], ((float *)savedParams)[1], ((float *)savedParams)[2]);
        if (freeBuffer > 0) {
            fn_80128668(savedParams);
        }
    }
    return savedParams;
}

/* Effective view/projection angle recomputed by setCameraProjection. */
#define sViewAngle lbl_8055FC4C
/* Return the current effective view/projection angle maintained by setCameraProjection. */
/* Return the effective view angle maintained by setCameraProjection (differs from raw fov when the far/near aspect correction is applied). */ float getViewAngle(void) { return sViewAngle; }

/* Raw field-of-view input last applied through setCameraProjection. */
#define sFov gCameraFov
/* Return the current camera field of view (sFov), last applied through setCameraProjection. */
float getFov(void) { return sFov; }

extern float __fabsf(float);
extern double __fabs(double);
extern int setTexelScale();
#pragma push
#pragma processor 750
/* Apply near/far/FOV inputs and recompute derived camera projection angles and slopes. */ void setCameraProjection(float nearClip, float farClip, float fov) {
#define gViewBackup  gViewBackupState
#define gNearClip    gCameraNearClip
#define gFarClip     gCameraFarClip
#define gFov         gCameraFov
#define gViewAngle   lbl_8055FC4C
#define gRightSlope  lbl_8055FC44
#define gViewSin     lbl_8055FC48
#define gUpSlope     lbl_8055FC50
#define gRightSlack  lbl_8055FC54
#define gUpSlack     lbl_8055FC58
#define gTangentDup  lbl_8055FC88
#define gViewMode    lbl_8055FC74
#define gForceRecalc lbl_8055FC75
#define gOne         gOneConst
#define gHalfPi      lbl_80564F28
#define gRadPerDeg   lbl_80564F18
#define gRadInv      lbl_80564F24
#define gEpsilon     s_floatEpsilon
#define gFarValue    sDisplayAspectScale
#define gNearValue   lbl_8055D024
#define gTanDivisor  lbl_8055FC6C
#define gDisplayObj  sViewportWidth
    float *view = gViewBackup;
    register float angle = fov;
    float aspectWidth;
    register float sine, theta, tangent;
    float cosine;
    float denom_angle, denom_sine, atan_value, ratio, depth;
    unsigned char mode = gViewMode;

    /* Applies the near/far/FOV inputs and recomputes the derived projection angles, slopes and depth values. */
    gNearClip = nearClip;
    gFarClip = farClip;
    gFov = fov;
    view[2] = fov;
    if (mode == 0 || (unsigned char)gForceRecalc != 0) {
        float diff = gFarValue - gOne;
        float abs = (float)__fabs((double)diff);
        if (!(abs <= (*(float *)&gEpsilon))) {
            atan_value = (float)atan((float)__ieee754_tan(gRadPerDeg * fov) / gFarValue);
            angle = gRadInv * atan_value;
        }
    }
    gViewAngle = angle;
    theta = gRadPerDeg * angle;
    sine = (float)sin(theta);
    cosine = (float)cos(theta);
    denom_angle = gHalfPi - angle * gRadPerDeg;
    gViewSin = sine;
    tangent = sine / cosine;
    gRightSlope = tangent;
    gTangentDup = tangent;
    denom_sine = (float)sin(denom_angle);
    depth = gOne / denom_sine;
    ratio = gRightSlope / gTanDivisor;
    gRightSlack = depth;
    gUpSlope = ratio;
    atan_value = (float)atan(ratio);
    theta = gRadInv * atan_value;
    sine = (float)sin(gHalfPi - theta * gRadPerDeg);
    aspectWidth = gOne;
    gUpSlack = aspectWidth / sine;
    switch (mode) {
    case 0: aspectWidth = gFarValue / gNearValue; break;
    }
    gxSetProjectionParams(gNearClip, gFarClip, angle, aspectWidth);
    setTexelScale((int)gDisplayObj, gRightSlope);
#undef gDisplayObj
#undef gTanDivisor
#undef gNearValue
#undef gFarValue
#undef gEpsilon
#undef gRadInv
#undef gRadPerDeg
#undef gHalfPi
#undef gOne
#undef gForceRecalc
#undef gViewMode
#undef gTangentDup
#undef gUpSlack
#undef gRightSlack
#undef gUpSlope
#undef gViewSin
#undef gRightSlope
#undef gViewAngle
#undef gFov
#undef gFarClip
#undef gNearClip
#undef gViewBackup
}
#pragma pop
/* Aliases for the view/projection parameters maintained by setCameraProjection. */
#define sTangent lbl_8055FC44
#define sViewX   gCameraNearClip
#define sViewY   gCameraFarClip
#define sSine    lbl_8055FC48
/* DrawList: copy the current projection tangent, view X/Y and view-angle sine into the output floats. */ void DrawList_getViewParams(float *outTan, float *outViewX, float *outViewY, float *outSin) {
    /* Snapshot the current view/projection parameters: projection tangent, view X/Y and the view-angle sine. */
    *outTan = sTangent;
    *outViewX = sViewX;
    *outViewY = sViewY;
    *outSin = sSine;
}

void gxSetGlobalAlpha(float);
/* Tail-call wrapper: forward the alpha/brightness value to gxSetGlobalAlpha, which sets the TEV color. */
/* Tail-call wrapper: pass the 0..1 material alpha (or brightness/scale factor) through to gxSetGlobalAlpha, which derives the TEV K1 alpha and marks the render state dirty. */ void DrawList_setAlpha(float alpha) {
    gxSetGlobalAlpha(alpha);
}

#pragma dont_inline off
extern float gOneConst;
extern void gxSetGlobalAlpha(float);
/* Reset the TEV color to full strength: call gxSetGlobalAlpha with gOneConst (1.0f). */
/* Reset the global TEV alpha to full strength (gOneConst, 1.0f) via gxSetGlobalAlpha. */ void DrawList_resetAlpha(void) {
    gxSetGlobalAlpha(gOneConst);
}

/* Set the current packed model color, forward its RGB components to the GX color setter, and return the previous packed color. */ int setModelColor(int packedColor) {
    /* Set the current packed model color, forward its RGB components to the
     * GX color setter, and return the previous packed color. */
    int previousColor = gCurrentModelColor;
    gCurrentModelColor = packedColor;
    gxSetFogColor((packedColor >> 16) & 0xFF, (packedColor >> 8) & 0xFF, packedColor & 0xFF);
    return previousColor;
}

extern int gCurrentDrawListColor;
extern void gxSetPendingTevColor1(unsigned char, unsigned char, unsigned char);
/* Set the current packed drawlist color, forward its RGB components to
 * gxSetPendingTevColor1, and return the previous packed color. */
int setDrawListColor(int packedColor)
{
    int previousColor = gCurrentDrawListColor;
    gCurrentDrawListColor = packedColor;
    gxSetPendingTevColor1((packedColor >> 16) & 0xFF, (packedColor >> 8) & 0xFF, packedColor & 0xFF);
    return previousColor;
}

extern int gLightAmbientColor;
extern void gxSetPendingTevColor0(unsigned char, unsigned char, unsigned char);
/* Set the current packed light-ambient RGB color, forward its R/G/B components to the GX color setter, and return the previous packed color. */
int setLightAmbientColor(int packedColor) {
    int previousColor = gLightAmbientColor;
    gLightAmbientColor = packedColor;
    gxSetPendingTevColor0((packedColor >> 16) & 0xFF, (packedColor >> 8) & 0xFF, packedColor & 0xFF);
    return previousColor;
}

extern char gGlobalDrawDirection[];
extern float gGlobalDrawScalar;
void DrawList_applyGlobalDirection(void) {
    /* Reapply the global draw direction and scalar to the fallback (default) light. */
    gxSetDefaultLightDirection(gGlobalDrawDirection, gGlobalDrawScalar);
}

#pragma dont_inline on
/* Set the global draw scalar to value, reapply the draw direction, and return the previous scalar. */
float setGlobalDrawScalar(float value) {
    float previous = gGlobalDrawScalar;
    gGlobalDrawScalar = value;
    DrawList_applyGlobalDirection();
    return previous;
}
#define globalDirection gGlobalDrawDirection /* global 3-component direction vector */
#pragma dont_inline on
/* Copy the 3-component direction into the global direction vector and reapply it to the draw state with DrawList_applyGlobalDirection. */ void DrawList_setGlobalDirection(float *direction) {
    /* Store a 3-component direction in the global and reapply it to the draw list. */
    float z, y, x;
    x = direction[0];
    y = direction[1];
    z = direction[2];
    ((float *)globalDirection)[0] = x;
    ((float *)globalDirection)[1] = y;
    ((float *)globalDirection)[2] = z;
    DrawList_applyGlobalDirection();
}
#pragma dont_inline reset
#undef globalDirection
/* Return a pointer to the global 3-component draw direction vector (gGlobalDrawDirection). */
/* Return a pointer to the global 3-component draw-direction vector (gGlobalDrawDirection). */ void *DrawList_getGlobalDrawDirection(void) {
    #define globalDirection gGlobalDrawDirection
    return globalDirection;
    #undef globalDirection
}

/* Floating-point state save/restore stub: callers pass a new value and expect the
 * old one back, but this build ignores the argument and tail-calls getZeroFloatStub,
 * which simply returns a constant 0.0f. */
/* Stub used as a save/restore float-state setter; ignores the argument and tail-calls getZeroFloatStub (constant 0.0f). */ void setFloatStateStub(void) {
    getZeroFloatStub();
}

/* Get the horizontal display/UI scale factor (1.0 normal, 0.75 widescreen/letterbox). */
/* Return the horizontal display/UI scale factor (1.0 normal, 0.75 widescreen/letterbox). */ float getDisplayAspectScale(void) { return sDisplayAspectScale; }

#pragma dont_inline off
/* Return the widescreen flag set by setDisplayMode from the aspect-ratio setting; callers use it to pick widescreen layouts and scissor regions. */ char isWidescreenMode(void) {
    /* Returns sWidescreenFlag, the widescreen flag set by setDisplayMode from the
     * aspect-ratio setting; callers use it to pick widescreen layouts and
     * scissor regions instead of the standard ones. */
    return sWidescreenFlag;
}

extern char lbl_8055FC8D;
/* Return sLetterboxMode (lbl_8055FC8D), the display/viewport mode flag set by setDisplayMode when mode 2 is selected; callers use it to apply the letterbox viewport and draw the top/bottom black bars. */
char isLetterboxMode(void) {
    return sLetterboxMode;
}

extern char sDisplayScaleFlag;
/* Returns the display-scaling flag next to the widescreen/letterbox flags; callers use it to pick the viewport margin factor (0.9 instead of 0.85). */ char isDisplayScaledMode(void) {
    /* Returns sDisplayScaleFlag, a display-scaling flag sitting next to the
     * widescreen/linedouble flags; computeLayoutRegionInsets tests it to choose the viewport
     * margin factor (0.9 instead of 0.85) for its scissor rectangle. */
    return sDisplayScaleFlag;
}

extern int sScreenWidth, sScreenHeight;
extern float lbl_80564F18, lbl_80564F28;
#pragma dont_inline on
/* Draw letterbox/pillarbox bars when viewport scaling flags are set.
 * Sets a draw-guard flag, updates viewport/projection if needed, then draws
 * left/right and/or top/bottom black bars based on scaled view dimensions.
 */
void DrawList_drawLetterboxBars(int drawBars) {
    #define gViewMode lbl_8055FC74
    #define sWidescreenMode sWidescreenFlag
    #define sLetterboxMode lbl_8055FC8D
    #define screenWidth sScreenWidth
    #define screenHeight sScreenHeight
    #define gRoundBias lbl_80564F18
    #define sScaleX sDisplayAspectScale
    #define sScaleY lbl_8055D024
    #define gNearClip gCameraNearClip
    #define gFarClip gCameraFarClip
    #define gHalfPi lbl_80564F28
    int sideBarWidth;
    int topBarHeight;
    int horizontalDelta;
    int verticalDelta;

    /* Draw letterbox/pillarbox bars for scaled viewports: refresh the viewport and
     * projection in letterbox mode, then draw black side and/or top-bottom bars. */
    gViewMode = 1;
    if ((unsigned char)sLetterboxMode != 0) {
        DrawList_setViewport(0, 0, screenWidth, screenHeight);
        HomeMenu_applySavedFade(2);
        setCameraProjection(gNearClip, gFarClip, gHalfPi);
    }
    if (((unsigned char)sWidescreenMode != 0 || (unsigned char)sLetterboxMode != 0) && drawBars != 0) {
        horizontalDelta = screenWidth - (int)(gRoundBias + ((float)screenWidth * sScaleX));
        sideBarWidth = horizontalDelta / 2;
        if (sideBarWidth > 1) {
            DrawList_beginOrthoDefault();
            drawSolidScreenQuad(0, 0, sideBarWidth, screenHeight, 0xFF000000);
            drawSolidScreenQuad(screenWidth - sideBarWidth, 0, screenWidth, screenHeight, 0xFF000000);
            DrawList_endOrtho();
        }
    }
    if ((unsigned char)sLetterboxMode != 0) {
        verticalDelta = screenHeight - (int)(gRoundBias + ((float)screenHeight * sScaleY));
        topBarHeight = verticalDelta / 2;
        if (topBarHeight > 1) {
            DrawList_beginOrthoDefault();
            drawSolidScreenQuad(0, 0, screenWidth, topBarHeight, 0xFF000000);
            drawSolidScreenQuad(0, screenHeight - topBarHeight, screenWidth, screenHeight, 0xFF000000);
            DrawList_endOrtho();
        }
    }
    gViewMode = 0;
    #undef gViewMode
    #undef sWidescreenMode
    #undef sLetterboxMode
    #undef screenWidth
    #undef screenHeight
    #undef gRoundBias
    #undef sScaleX
    #undef sScaleY
    #undef gNearClip
    #undef gFarClip
    #undef gHalfPi
}
#pragma dont_inline reset
/* Return the name string of a resource-list entry: follow entry->node (+8), then node->nameHolder (+4), and return the string pointer at nameHolder+4. */
int ResourceEntry_GetName(void *entry) {
    void *node = *(void **)((char *)entry + 8);
    void *nameHolder = *(void **)((char *)node + 4);
    return *(int *)nameHolder + 4;
}

extern void *lbl_8055FC68;
/* Return the current viewport height (viewport word at lbl_8055FC68). */ void* getViewportHeight(void) {
    return lbl_8055FC68;
}

extern void *lbl_8055FC60;
/* Return the current viewport's top-left y coordinate. */ void* getViewportY(void) {
    return lbl_8055FC60;
}

extern void *sViewportWidth;
/* Get the current viewport width (sViewportWidth). */
/* Return the current viewport width (sViewportWidth). */ void* getViewportWidth(void) {
    return sViewportWidth;
}

extern void *lbl_8055FC5C;
/* Get the current viewport's top-left x coordinate (lbl_8055FC5C). */
/* Return the current viewport's top-left x coordinate. */ void* getViewportX(void) {
    return lbl_8055FC5C;
}

/* Sets the cached cull mode (cachedCullMode), reapplies it through gxApplyCullMode, and returns the mode it replaced so callers can restore it afterwards. */ /* setCullMode: set the cached cull mode (cachedCullMode), reapply it through gxApplyCullMode, and return the mode it replaced; callers save the return and restore it afterwards. */ /* setCullMode: set the cached cull mode (cachedCullMode), reapply it through gxApplyCullMode, and return the mode it replaced; callers save the return and restore it afterwards. */ int setCachedCullMode(int cullMode) {
    /* Set the cached cull mode, apply it to GX, and return the previous value. */
    int previousCullMode = cachedCullMode;
    cachedCullMode = cullMode;
    gxApplyCullMode();
    return previousCullMode;
}

/* Begin an alpha-only overlay pass: invalidate the texture cache, set up GX to
 * write only alpha, save the tint and overlay render mode, and report whether
 * setup succeeded. */
int DrawList_BeginAlphaOverlay(unsigned int tintColor) {
    Texture_InvalidateLastBoundSlot();
    if (gxSetupAlphaOverlayState(1) != 0) {
        sOverlayTint = tintColor;
        sRenderMode = RENDER_MODE_ALPHA_OVERLAY;
        return 1;
    }
    return 0;
}

/* Finish an alpha-only overlay pass: blend the saved-tint alpha mask back over
   the screen, reset GX to its default state and resume normal rendering. */
/* Finish the alpha-only overlay pass: blend the saved tint colour back over the screen, reset GX to its default state and return to normal rendering. */ void DrawList_EndAlphaOverlay(void) {
    gxCompositeAlphaOverlay(sOverlayTint);
    gxResetDefaultState();
    sRenderMode = RENDER_MODE_NORMAL;
}

/* DrawListWrapper::alloc(size, name): hand out one DrawListWrapper from the
 * class's static pool, building that pool (DRAWLIST_POOL_CAPACITY elements of
 * DRAWLIST_WRAPPER_SIZE bytes, named "DrawListWrapper::pool") the first time
 * one is wanted.  The requested size and name (DrawListWrapper_create passes 0x18 and
 * "mrDrawList") go unused: every element of this pool is the same.  Returns 0
 * when the pool is empty; DrawListWrapper_free hands elements back and tears the pool
 * down once no DrawListWrapper is live any more. */
/* Allocate a DrawListWrapper from the lazily built static pool, ignoring size/name, and bump the live count. */ void *DrawListWrapper_alloc(int size, const char *name) {
    struct ObjectPool *pool;
    void *element;

    (void)size;
    (void)name;
    if (sDrawListLiveCount == 0) {
        pool = NamedAlloc(sizeof(struct ObjectPool), STR_DRAWLIST_POOL);
        if (pool != 0) {
            pool = Pool_Init(pool, STR_DRAWLIST_POOL, DRAWLIST_POOL_CAPACITY, DRAWLIST_WRAPPER_SIZE);
        }
        sDrawListPool = pool;
    }
    element = Pool_Alloc(sDrawListPool);
    if (element != 0) {
        sDrawListLiveCount += 1;
    }
    return element;
}

extern int objectPoolFree(void *, int);
extern void *createGenericDrawList(int);
#pragma dont_inline on
#pragma push
#pragma cplusplus on
/* DrawListWrapper::free: return a wrapper to the static pool, and when no wrapper is live any more destroy the pool object through its vtable and clear the pool pointer. */ extern "C" void DrawListWrapper_free(int wrapper) {
    /* Return a DrawListWrapper to its pool and, once none remain live, destroy
     * the pool through its vtable and clear the static pool pointer. */
    class ObjectPoolView {
    public:
        virtual void release(int);
    };
    Pool_Free(sDrawListPool, wrapper);
    if (--sDrawListLiveCount == 0) {
        if (sDrawListPool != 0)
            ((ObjectPoolView *)sDrawListPool)->release(1);
        sDrawListPool = 0;
    }
}
#pragma cplusplus reset
#pragma pop

/* Construct a DrawListWrapper: allocate its GenericDrawList, then zero the accumulated orientation and frame count. */ void *DrawListWrapper_init(void *obj, int listCount) {
#define NewGenericDrawList createGenericDrawList
    /* DrawListWrapper constructor: creates the GenericDrawList of `listCount` entries
     * this wrapper draws through, then clears the orientation (x, y, z, w) that
     * blendVertexOrientation blends in frame to frame and the number of frames blended. */
    struct DrawListWrapper *list = (struct DrawListWrapper *)obj;
    void *drawList = NewGenericDrawList(listCount);
    float zero = lbl_80564F00;

    list->drawList = drawList;
    list->x = zero;
    list->y = zero;
    list->z = zero;
    list->w = zero;
    list->count = 0;
    return obj;
}

int *__dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv_802C9E3C(int *self, int shouldDelete) {
    /* Deleting destructor for J2DAnmTexPatternTIMGPointer: release owned data, optionally free storage. */
    if (self != 0) {
        deleteGenericDrawListThunk(*self);
        if (shouldDelete > 0) DrawListWrapper_free((int)self);
    }
    return self;
}

extern void addDrawListVertexThunk(void);
#pragma scheduling invalid_target
/* Blend the vertex's orientation quaternion into the wrapper's accumulated one, forward the vertex (id, emit, x, y, z, u, v) to the draw list, and return the frame count before this one. */
int blendVertexOrientation(void *wrapper, int id, int emit, float qx, float qy, float qz, float u, float v)
{
  struct State
  {
    void *callback;
    float x;
    float y;
    float z;
    float w;
    int count;
  };
  struct State *state = (struct State *) wrapper;
  float q[3];
  float diff[3];
  float dot;
  float step;
  int oldCount;
  if (state->count == 0)
  {
    float zero = lbl_80564F00;
    state->x = qx;
    state->y = qy;
    state->z = qz;
    state->w = zero;
  }
  else
  {
    q[0] = qx;
    q[1] = qy;
    q[2] = qz;
    dot = ((float (*)(void *, float *)) PSQUATMultiply)(&state->x, q);
    if (dot > state->w)
    {
      float temp;
      diff[0] = q[0] - state->x;
      diff[1] = q[1] - state->y;
      diff[2] = q[2] - state->z;
      PSVECNormalize(diff, diff);
      step = 0.5f * (dot - state->w);
      state->x += diff[0] * step;
      state->y += diff[1] * step;
      state->z += diff[2] * step;
      state->w = 0.5f * (state->w + dot);
    }
  }
  ((void (*)(void *, int, int, float, float, float, float, float)) addDrawListVertexThunk)(state->callback, id, emit, qx, qy, qz, u, v);
  oldCount = state->count;
  state->count = oldCount + 1;
  return oldCount;
}
/* Submit the object's draw handle at +0 only when its position at +4 is inside
 * the view volume (tolerance at +0x10). */
/* Submit the object's draw handle at +0 only when its position at +4 is inside the view volume (tolerance at +0x10). */ void drawIfVisible(void *object) {
    if (((int (*)(int, float))isPointInViewVolumeNoStatus)((int)((char *)object + 4), *(float *)((char *)object + 0x10)) != 0) {
        drawGenericDrawListThunk(*(int *)object);
    }
}

extern void *DrawListWrapper_init(void *, int);
extern char lbl_8034B52C[];
/* DrawListWrapper constructor: allocate one (0x18 bytes, "mrDrawList") from the pool and initialize it. */
void DrawListWrapper_create(int listCount) {
    void *obj;
    obj = DrawListWrapper_alloc(0x18, lbl_8034B52C);
    if (obj != 0) {
        DrawListWrapper_init(obj, listCount);
    }
}

/* Deleting-destructor thunk for J2DAnmTexPatternTIMGPointer: destroy `self`
 * and pass shouldDelete = 1 so the storage is freed too. */
/* Deleting-destructor thunk: run the deleting destructor with shouldDelete = 1 so the wrapper's storage is freed too. */ void DrawListWrapper_delete(int *wrapper) {
    __dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv_802C9E3C(wrapper, 1);
}

/* Tail-call thunk: forward to blendVertexOrientation, the quaternion-interpolating draw-list callback. */
/* Tail-call thunk: forward to blendVertexOrientation, the quaternion-interpolating draw-list callback. */ void blendVertexOrientationThunk(void) {
    ((int (*)(void))blendVertexOrientation)();
}

/* Tail-call thunk: forward `owner` to drawIfVisible, the view-visibility draw callback. */
/* Tail-call thunk: forward `owner` to drawIfVisible, the view-visibility draw callback. */ void drawIfVisibleThunk(void *owner) { drawIfVisible(owner); }

extern char lbl_8055FC94;
extern char lbl_8055D030[];
extern char lbl_8034B4E0[];
extern void Abend_Log(const char *, ...);
extern float lbl_8055FC44;
extern float lbl_8055FC48;
