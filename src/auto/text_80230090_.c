#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct { f32 a, b, c; s32 d; f32 e, f; } Pack6;

extern u8 sUiAnimEnabled;
extern f32 lbl_8055F02C;
extern f32 lbl_8055F030;
extern f32 lbl_80563610;
extern f64 lbl_80563638;
extern f32 sMillisPerSecond;
extern f32 sPhasePeriod;
extern u32 screenWidthPx;
extern u32 screenHeightPx;
extern f32 lbl_80563614;
extern f32 lbl_8056365C;
extern f32 lbl_80563660;
f64 fn_8002EFB4();
extern f32 getActiveTimeSeconds();
extern void unpackColor(u32, u8 *, u8 *, u8 *, u8 *);
extern void *getCurrentUIContext(void);
extern f64 lbl_80563650;
extern s32 sScreenWidth, sScreenHeight;
extern f32 sMillisPerSecond, lbl_80563644;
extern void DrawList_setViewport(s32, s32, s32, s32);
extern void HomeMenu_applySavedFade(s32);
extern void DrawList_beginFrame(void);
extern void DrawList_loadMatrix(s32);
extern void setCameraProjection(f32, f32, f32);
/* Initialize the rendering/UI subsystem: seed RNG slot 2, create the global
 * list record, build the identity transform (lbl_80563610 = 1.0f on the
 * diagonal, lbl_80563614 = 0.0f elsewhere) and turn it into the UI context,
 * push that context, then start the font tracker, background quad, art list,
 * UI timer and uiAnime subsystems. */
void initUIRenderer(void) {
    extern s32 sUIContext;
    extern f32 lbl_80563610, lbl_80563614;
    extern s32 initRngSlot(s32);
    extern void initUIListRecord(void);
    extern s32 uiContextNewFromTransform(f32 *, f32);
    extern void pushUIContext(void);
    extern void initTextFontTracker(void);
    extern void initBackgroundQuad(void);
    extern void checkArtListNotStarted(void);
    extern void initTimer(void);
    extern void initUiAnime(void);
    f32 matrix[12];
    initRngSlot(2);
    initUIListRecord();
    matrix[0]=lbl_80563610; matrix[1]=lbl_80563614; matrix[2]=lbl_80563614;
    matrix[3]=lbl_80563614; matrix[4]=lbl_80563610; matrix[5]=lbl_80563614;
    matrix[6]=lbl_80563614; matrix[7]=lbl_80563614; matrix[8]=lbl_80563610;
    matrix[9]=lbl_80563614; matrix[10]=lbl_80563614; matrix[11]=lbl_80563614;
    sUIContext=uiContextNewFromTransform(matrix,lbl_80563610);
    pushUIContext(); initTextFontTracker(); initBackgroundQuad(); checkArtListNotStarted();
    initTimer(); initUiAnime();
}

void shutdownUIRenderer(void) {
    /* Shut down the rendering/UI subsystem built by initUIRenderer: drop the
       current UI node, return the UIContext to its pool, clear the uiAnime
       started flag, then flush the art, background-quad and font caches. */
#define FreeCurrentUINode   popUIContext
#define ReleaseUIContext    releaseUIContext
#define gUIContext          sUIContext
#define ClearUiAnimeStarted fn_80236774
#define FlushArtList        releaseAllArt
#define FreeBackgroundQuads deallocateRemainingBackgrounds
#define FreeFontCache       freeFontCache
#define FreeUINodeList      shutdownUIContexts
    extern s32 gUIContext;
    extern void FreeCurrentUINode(void);
    extern void ReleaseUIContext(s32);
    extern void ClearUiAnimeStarted(void);
    extern void FlushArtList(void);
    extern void FreeBackgroundQuads(void);
    extern void FreeFontCache(void);
    extern void FreeUINodeList(void);
    FreeCurrentUINode();
    ReleaseUIContext(gUIContext);
    ClearUiAnimeStarted(); FlushArtList(); FreeBackgroundQuads();
    FreeFontCache(); FreeUINodeList();
#undef FreeCurrentUINode
#undef ReleaseUIContext
#undef gUIContext
#undef ClearUiAnimeStarted
#undef FlushArtList
#undef FreeBackgroundQuads
#undef FreeFontCache
#undef FreeUINodeList
}

// ---------------------------------------------------------------------------
// Textured overlay quads (the scrolling 2D banners drawn over the race).
// A quad is four vertices of six words - x, y, z, packed colour, s, t - filled
// in by fillVertex and submitted with the two-triangle index list below.
#define QUAD_TEX_FULL   lbl_80563610  // .sdata2: 1.0f, texture coordinate at the right/bottom edge
#define QUAD_TEX_EMPTY  lbl_80563614  // .sdata2: 0.0f, texture coordinate at the left/top edge
#define QUAD_SCREEN_L   lbl_80563618  // .sdata2: -320.0f, left edge of the 640x480 screen box
#define QUAD_SCREEN_R   lbl_8056361C  // .sdata2: 320.0f
#define QUAD_SCREEN_T   lbl_80563620  // .sdata2: -240.0f
#define QUAD_SCREEN_B   lbl_80563624  // .sdata2: 240.0f
#define QUAD_UNSET_EDGE lbl_80563628  // .sdata2: -1.0f, "this edge of the wrapped copy is unused"
#define QUAD_INDICES    lbl_802F9FCC  // .rodata: {0,3,1,0,2,3}, the quad as two triangles
#define QUAD_INDICES_WRAPPED lbl_802F9FC0  // .rodata: the same list for the wrapped copy
#define QUAD_INDICES_SOLID lbl_802F9FD8  // .rodata: {0,1,3,0,3,2}, the untextured quad as two triangles

struct QuadIndices {
    u16 index[6];
};

// One quad: its box plus the two vertex arrays.  The box fields are in this
// order in memory (bottom first), which the original code relies on when it
// passes &left and &right to the wrap helper.
struct Quad {
    f32 bottom, right, top, left;
    struct QuadIndices indices, wrappedIndices;
    u8 pad[8];
    f32 vertex[4][6];        // the quad itself
    f32 wrappedVertex[4][6]; // the copy drawn when the quad leaves the screen box
} __attribute__((aligned(16)));

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma opt_common_subs off
// Draws one textured quad of the scrolling 2D overlay into the current display
// list.  The quad sits at (x,y), is w*h big, at depth z with colour colorId;
// flags 1/2 scroll it down/right and 4 sinks it, all by speed*time.  Flag 8
// grows the screen box it is wrapped in by `margin`, and flags 8/0x10 also
// draw a copy one box-width/height away whenever the quad has left that box,
// so the scroll tiles seamlessly.
/* Draw one textured, scroll-wrapped quad of the 2D overlay into the current display list. */ void drawScrollingOverlayQuad(s32 colorId, u32 flags, f32 x, f32 y, f32 z, f32 w, f32 h, f32 speed, f32 time, f32 margin) {
    extern void DrawList_beginMode2Draw(s32, s32);                            // start a draw: colour, display list
    extern s32 applyGlobalBrightness(u32);                                  // colour id -> packed RGBA
    extern void wrapSpanIntoRange(f32 *, f32 *, f32, f32, f32);         // wrap a span into the screen box
    extern void fillVertex(void *, s32, f32, f32, f32, f32, f32);// fill one vertex
    extern void DrawList_SubmitTriangles(void *, s32, u16 *, s32);             // draw indexed quads
    extern void DrawList_RestoreNormalMode(void);                                // flush the draw
    extern f32 lbl_80563618, lbl_8056361C, lbl_80563620, lbl_80563624, lbl_80563628;
    extern struct QuadIndices lbl_802F9FC0, lbl_802F9FCC;
    struct Quad quad;
    f32 screenLeft, screenRight, screenTop, screenBottom;
    f32 copyLeft, copyRight, copyTop, copyBottom;

    quad.left=x; quad.top=y; quad.right=(f32)(double)x+w; quad.bottom=(f32)(double)y+h;

    if (flags & 1) { quad.top=y+time*speed; quad.bottom=quad.top+h; }         // scroll down
    if (flags & 2) { quad.left=x+time*speed; quad.right=quad.left+w; }        // scroll right
    if (flags & 4) z=z+time*speed;                                            // sink away from the screen
    screenLeft=QUAD_SCREEN_L; screenRight=QUAD_SCREEN_R; screenTop=QUAD_SCREEN_T; screenBottom=QUAD_SCREEN_B;
    DrawList_beginMode2Draw(-1,(s32)getCurrentUIContext());
    colorId=applyGlobalBrightness(colorId);
    if (flags & 8) { screenLeft-=margin; screenRight+=margin; screenTop-=margin; screenBottom+=margin; }
    if ((flags & 8) || (flags & 0x10)) {
        wrapSpanIntoRange(&quad.left,&quad.right,screenLeft,screenRight,-screenLeft+screenRight);
        wrapSpanIntoRange(&quad.top,&quad.bottom,screenTop,screenBottom,-screenTop+screenBottom);
        copyBottom=copyTop=copyRight=copyLeft=QUAD_UNSET_EDGE;
        if (quad.left<screenLeft) { copyTop=quad.top; copyRight=screenRight; copyBottom=quad.bottom; copyLeft=quad.left+(-screenLeft+screenRight); }
        if (quad.right>screenRight) { copyTop=quad.top; copyLeft=screenLeft; copyBottom=quad.bottom; copyRight=quad.right-(-screenLeft+screenRight); }
        if (quad.top<screenTop) { copyBottom=screenBottom; copyTop=quad.top+(-screenTop+screenBottom); if (QUAD_UNSET_EDGE==copyLeft) { copyLeft=quad.left; copyRight=quad.right; } }
        if (quad.bottom>screenBottom) { copyTop=screenTop; copyBottom=quad.bottom-(-screenTop+screenBottom); if (QUAD_UNSET_EDGE==copyLeft) { copyLeft=quad.left; copyRight=quad.right; } }
        fillVertex(quad.wrappedVertex[0],colorId,copyLeft,copyTop,z,QUAD_TEX_EMPTY,QUAD_TEX_EMPTY);
        fillVertex(quad.wrappedVertex[1],colorId,copyRight,copyTop,z,QUAD_TEX_FULL,QUAD_TEX_EMPTY);
        fillVertex(quad.wrappedVertex[2],colorId,copyLeft,copyBottom,z,QUAD_TEX_EMPTY,QUAD_TEX_FULL);
        fillVertex(quad.wrappedVertex[3],colorId,copyRight,copyBottom,z,QUAD_TEX_FULL,QUAD_TEX_FULL);
        quad.wrappedIndices=QUAD_INDICES_WRAPPED;
        DrawList_SubmitTriangles(quad.wrappedVertex,4,quad.wrappedIndices.index,6);
    }
    fillVertex(quad.vertex[0],colorId,quad.left,quad.top,z,QUAD_TEX_EMPTY,QUAD_TEX_EMPTY);
    fillVertex(quad.vertex[1],colorId,quad.right,quad.top,z,QUAD_TEX_FULL,QUAD_TEX_EMPTY);
    fillVertex(quad.vertex[2],colorId,quad.left,quad.bottom,z,QUAD_TEX_EMPTY,QUAD_TEX_FULL);
    fillVertex(quad.vertex[3],colorId,quad.right,quad.bottom,z,QUAD_TEX_FULL,QUAD_TEX_FULL);
    quad.indices=QUAD_INDICES;
    DrawList_SubmitTriangles(quad.vertex,4,quad.indices.index,6);
    DrawList_RestoreNormalMode();
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma paired off
#pragma paired_single off
/* Draw text with horizontal scroll/wrap: measure its width, wrap the drawn X
 * range into the margin-expanded screen bounds, and draw an overflow copy on
 * the opposite side when the text is clipped.
 */
void drawTextWithXWrap(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                 f32 farg0, f32 farg1, f32 farg2, f32 farg3,
                 f32 farg4, f32 farg5, f32 farg6, s32 arg_sp0) {
    extern f32 getTextWidth(s32, s32, f32);
    extern void wrapSpanIntoRange(f32 *, f32 *, f32, f32, f32);
    extern void drawTextLine(s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern f32 lbl_80563610, lbl_80563618, lbl_8056361C;
    f32 clampedX, wrappedBaseX;
    f32 temp, charOffsetX, wrappedOffset;
    f32 widthScale, widthOffset, minX, maxX;
    f32 wrappedX;
    s32 needsWrap;

    (void)arg_sp0;
    widthScale = farg3;
    temp = getTextWidth(arg1, arg0, lbl_80563610);
    charOffsetX = farg5 * farg4;
    widthOffset = widthScale * temp;
    minX = lbl_80563618 - farg6;
    temp = farg0 + charOffsetX;
    maxX = lbl_8056361C + farg6;
    wrappedOffset = temp + widthOffset;
    clampedX = temp;
    wrappedBaseX = wrappedOffset;
    wrapSpanIntoRange(&clampedX, &wrappedBaseX, minX, maxX, -minX + maxX);
    needsWrap = 0;
    wrappedX = lbl_80563618;
    if (clampedX < minX) {
        needsWrap = 1;
        wrappedX = clampedX + (-minX + maxX);
    }
    if (wrappedBaseX > maxX) {
        needsWrap = 1;
        wrappedX = (wrappedBaseX - (-minX + maxX)) - widthOffset;
    }
    if (needsWrap != 0) {
        drawTextLine(arg0, arg1, arg2, arg3, wrappedX, farg1, farg3, farg2, lbl_80563610);
    }
    drawTextLine(arg0, arg1, arg2, arg3, clampedX, farg1, farg3, farg2, lbl_80563610);
}
#pragma pop

extern f32 lbl_8056362C;
extern f32 lbl_80563630;
extern f32 getTextWidth(s32, s32, f32);
extern void wrapSpanIntoRange(f32 *, f32 *, f32, f32, f32);
extern void fn_80233354(s32, s32, s32, s32, f32, f32, f32, f32);
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma paired off
#pragma paired_single off
// Computes a wrapped/clamped Y range for drawing: derives base/extents with getTextWidth,
// adjusts via wrapSpanIntoRange, issues an extra fn_80233354 draw when wrapped, then the final draw.
void fn_80230650(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                 f32 farg0, f32 farg1, f32 farg2, f32 farg3,
                 f32 farg4, f32 farg5, f32 farg6, s32 arg_sp0) {
    f32 spC, sp8;
    f32 temp_f1, temp_f3, temp_f4;
    f32 temp_f31, temp_f28, temp_f27, temp_f26;
    f32 var_f2;
    s32 var_r0;

    (void)arg_sp0;
    temp_f31 = farg3;
    temp_f1 = getTextWidth(arg1, arg0, lbl_80563610);
    temp_f3 = farg5 * farg4;
    temp_f28 = temp_f31 * temp_f1;
    temp_f27 = lbl_8056362C - farg6;
    temp_f1 = farg1 + temp_f3;
    temp_f26 = lbl_80563630 + farg6;
    temp_f4 = temp_f1 - temp_f28;
    spC = temp_f1;
    sp8 = temp_f4;
    wrapSpanIntoRange(&sp8, &spC, temp_f27, temp_f26, -temp_f27 + temp_f26);
    var_r0 = 0;
    var_f2 = lbl_8056362C;
    if (sp8 < temp_f27) {
        var_r0 = 1;
        temp_f4 = sp8 + (-temp_f27 + temp_f26);
        var_f2 = temp_f4 + temp_f28;
    }
    if (spC > temp_f26) {
        var_r0 = 1;
        var_f2 = spC - (-temp_f27 + temp_f26);
    }
    if (var_r0 != 0) {
        fn_80233354(arg0, arg1, arg2, arg3, farg0, var_f2, farg3, farg2);
    }
    fn_80233354(arg0, arg1, arg2, arg3, farg0, spC, farg3, farg2);
}

#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma paired off
#pragma paired_single off
/* Draws text with Y-axis wrapping/clamping, re-drawing at wrapped position when it crosses bounds. */
void drawTextWithYWrap(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                 f32 farg0, f32 farg1, f32 farg2, f32 farg3,
                 f32 farg4, f32 farg5, f32 farg6, s32 arg_sp0) {
    extern s32 fontGlyphHeight(s32);
    extern void drawTextLine(s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern f32 lbl_80563620, lbl_80563624;
    f32 clampedY, wrappedBaseY;
    f32 temp_f1, textOffsetY, wrappedOffset;
    f32 heightScale, heightOffset, minY, maxY;
    f32 wrappedY;
    s32 needsWrap;
    (void)arg_sp0;
    heightScale = farg3;
    temp_f1 = (f32)fontGlyphHeight(arg1);
    textOffsetY = farg5 * farg4;
    heightOffset = heightScale * temp_f1;
    minY = lbl_80563620 - farg6;
    temp_f1 = farg1 + textOffsetY;
    maxY = lbl_80563624 + farg6;
    wrappedOffset = temp_f1 - heightOffset;
    clampedY = temp_f1;
    wrappedBaseY = wrappedOffset;
    wrapSpanIntoRange(&wrappedBaseY, &clampedY, minY, maxY, -minY + maxY);
    needsWrap = 0;
    wrappedY = lbl_80563620;
    if (wrappedBaseY < minY) {
        needsWrap = 1;
        wrappedOffset = wrappedBaseY + (-minY + maxY);
        wrappedY = wrappedOffset + heightOffset;
    }
    if (clampedY > maxY) {
        needsWrap = 1;
        wrappedY = clampedY - (-minY + maxY);
    }
    if (needsWrap != 0) {
        drawTextLine(arg0, arg1, arg2, arg3, farg0, wrappedY, farg3, farg2, lbl_80563610);
    }
    drawTextLine(arg0, arg1, arg2, arg3, farg0, clampedY, farg3, farg2, lbl_80563610);
}
#pragma processor gekko
#pragma use_lmw_stmw on
#pragma scheduling on
#pragma paired on
#pragma paired_single on

#pragma processor 750
#pragma use_lmw_stmw on
#pragma scheduling invalid_target
#pragma paired_single off
#pragma paired off
#pragma ppc_psq_save off
#pragma cplusplus on
extern "C" void drawSolidRect(u32 color, f32 left, f32 top, f32 right, f32 bottom, f32 depth);
extern "C" void DrawList_beginMode2Draw(s32, s32);      // begin a draw into a display list
extern "C" void DrawList_RestoreNormalMode(void);          // end the draw
extern "C" void DrawList_SubmitTriangles(void *, s32, u16 *, s32); // submit verts: verts, count, indices, index count
extern "C" void fillVertex(void *, s32, f32, f32, f32, f32, f32); // fill one vertex: colour, x, y, z, s, t
extern "C" s32 applyGlobalBrightness(u32);            // RGBA colour -> packed, RGB scaled by the global brightness
extern "C" f32 lbl_80563614;                // .sdata2: 0.0f
extern "C" u16 lbl_802F9FD8[6];             // QUAD_INDICES_SOLID
// Draws one untextured quad of the 2D overlay: the box (left,top)-(right,bottom)
// at `depth`, filled with `color` (RGBA, dimmed by the current global brightness)
// and texture coordinate 0 at every vertex.
void drawSolidRect(u32 color, f32 left, f32 top, f32 right, f32 bottom, f32 depth) {
    s32 packedColor;
    struct SolidQuad {
        u16 indices[6];   // the two triangles the four vertices make
        u8 pad[4];
        f32 vertex[4][6]; // x, y, z, packed colour, s, t
    } __attribute__((aligned(16))) quad;
    DrawList_beginMode2Draw(-1, (s32)getCurrentUIContext()); /* begin a mode-2 draw in the overlay's display list */
    packedColor = applyGlobalBrightness(color);
    /* the corners in index order: top-left, top-right, bottom-left, bottom-right */
    fillVertex(quad.vertex[0], packedColor, left, top, depth, QUAD_TEX_EMPTY, QUAD_TEX_EMPTY);
    fillVertex(quad.vertex[1], packedColor, right, top, depth, QUAD_TEX_EMPTY, QUAD_TEX_EMPTY);
    fillVertex(quad.vertex[2], packedColor, left, bottom, depth, QUAD_TEX_EMPTY, QUAD_TEX_EMPTY);
    fillVertex(quad.vertex[3], packedColor, right, bottom, depth, QUAD_TEX_EMPTY, QUAD_TEX_EMPTY);
    {
        u16 *indexList = QUAD_INDICES_SOLID;
        quad.indices[0] = *indexList++;
        quad.indices[1] = *indexList++;
        quad.indices[2] = *indexList++;
        quad.indices[3] = *indexList++;
        quad.indices[4] = *indexList++;
        quad.indices[5] = *indexList++;
    }
    DrawList_SubmitTriangles(quad.vertex, 4, quad.indices, 6);
    DrawList_RestoreNormalMode(); /* hand the draw lists back to the game's normal GX state */
}
#pragma scheduling on
#pragma ppc_psq_save reset
#pragma cplusplus reset

void packVertexXYZColorST(void *dst, s32 color, f32 x, f32 y, f32 z, f32 s, f32 t) {
    /* Pack position, color, and texture coordinates into a 24-byte vertex record. */
    typedef struct { f32 x, y, z; s32 color; f32 s, t; } Vertex24; /* same layout as the file's Pack6 */
    Vertex24 vtx;
    vtx.x = x;
    vtx.y = y;
    vtx.z = z;
    vtx.color = color;
    vtx.s = s;
    vtx.t = t;
    *(Vertex24 *)dst = vtx;
}

#pragma dont_inline on
void unpackColor(u32 packedColor, u8 *outRed, u8 *outGreen, u8 *outBlue, u8 *outAlpha) {
    /* Unpack a 32-bit RGBA color into its four component bytes (R in the high byte). */
    *outRed = (u8)(packedColor >> 24);
    *outGreen = (u8)(packedColor >> 16);
    *outBlue = (u8)(packedColor >> 8);
    *outAlpha = (u8)packedColor;
}
#pragma dont_inline reset

/* Configure the 2D UI/camera state for the given display list index. */
/* Start a UI draw pass on display list `displayListIndex`: full-screen viewport, restore the saved UI fade, begin the draw list frame, load that display list's matrix and set the camera projection. */ void beginUIFrame(s32 drawListIndex) {
    DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
    HomeMenu_applySavedFade(3);
    DrawList_beginFrame();
    DrawList_loadMatrix(drawListIndex);
    setCameraProjection(lbl_80563610, sMillisPerSecond, lbl_80563644);
}

void fn_80230B38(void* alarm) {
#define ShutdownRenderMode DrawList_shutdown
#define FlushFrame         endFrameFlush
    /* Finalize callback: shut down the current render mode, then flush the
       pending frame. The alarm argument is unused. */
    FlushFrame(ShutdownRenderMode(alarm));
#undef ShutdownRenderMode
#undef FlushFrame
}

/* RealName: InitDefaultViewMatrix
 * Fill a 12-float (3x4) camera/view matrix with identity rotation and the
 * default Z translation: out[0,4,8] = 1.0, out[11] = -365.0, the rest 0.0. */
void fn_80230B5C(void *out) {
    extern f32 lbl_8056364C;              /* .sdata2: -365.0f, default view Z translation */
    f32 *matrix = (f32 *)out;
    f32 zTranslation;
    f32 zero = lbl_80563614;             /* .sdata2: 0.0f */
    f32 one  = lbl_80563610;             /* .sdata2: 1.0f */
    zTranslation = lbl_8056364C;
    matrix[0]=one; matrix[3]=zero; matrix[2]=zero; matrix[1]=zero;
    matrix[4]=one; matrix[7]=zero; matrix[6]=zero; matrix[5]=zero;
    matrix[8]=one; matrix[9]=zero; matrix[10]=zero; matrix[11]=zTranslation;
}

#pragma scheduling invalid_target
#pragma dont_inline on
s32 applyGlobalBrightness(u32 packedColor) {
    /* Scale the top (red) byte of a packed RGBA color by the UI brightness and repack it. */
    u8 red, green, blue, alpha;
    void *context;
    f32 brightness;
    s32 scaledRed;
    red = 0;
    green = 0;
    blue = 0;
    alpha = 0;
    unpackColor(packedColor, &red, &green, &blue, &alpha);
    context = getCurrentUIContext();
    brightness = *(f32 *)((u8 *)context + 0x30);
    scaledRed = (s32)((f32)red * brightness);
    return (s32)(((u32)scaledRed << 24) | ((u32)green << 16) | ((u32)blue << 8) | alpha);
}
#pragma dont_inline reset
#pragma scheduling on
/* Convert screen-space coordinates to coordinates centered on the screen middle (Y flipped). */ void screenToCentered(float *outX, float *outY, s32 screenX, s32 screenY) {
    /* Convert screen-space coordinates to coordinates centered at the screen middle. */
    *outX = (float)(screenX - (s32)screenWidthPx / 2);
    *outY = (float)((s32)screenHeightPx / 2 - screenY);
}

/* Shift both values by whole multiples of step so they lie within [min, max]:
 * when both are below min (or both above max) move them together by the number
 * of steps needed to bring the nearer extreme into range. */
void wrapSpanIntoRange(float *valueA, float *valueB, float min, float max, float step) {
    float upperValue, lowerValue, value0, value1;
    int stepsIn, stepsOut;
    value0 = *valueA;
    value1 = *valueB;
    if ((value0 < min) && (value1 < min)) {
        if (value0 > value1) upperValue = value0;
        else upperValue = value1;
        stepsIn = (int)((min - upperValue) / step) + 1;
        value0 += (float)stepsIn * step;
        value1 += (float)stepsIn * step;
    } else if ((value0 > max) && (value1 > max)) {
        if (value0 < value1) lowerValue = value0;
        else lowerValue = value1;
        stepsOut = (int)((lowerValue - max) / step) + 1;
        value0 -= (float)stepsOut * step;
        value1 -= (float)stepsOut * step;
    }
    *valueA = value0;
    *valueB = value1;
}

/* No-op UI hook: called once per UI-render frame (via fn_800057BC and renderUiFrame)
   while the gate flag sUiFrameHookFlag is set; empty in this build. */
void uiFrameNoopHook(void) {}

#pragma push
#pragma processor 750
/* RealName: UpdateTimePhase */
float updateTimePhase(float currentTime, float period) {
    /* Store the current time base and compute the remaining time offset within the period. */
#define sTimeBase   lbl_8055F030
#define sTimeOffset lbl_8055F02C
#define kZero       lbl_80563614
    float value;
    sTimeBase = currentTime;
    value = (float)fn_8002EFB4();
    if (value < kZero) value += period;
    return sTimeOffset = period - (float)(double)value;
#undef sTimeBase
#undef sTimeOffset
#undef kZero
}
#pragma pop

#pragma dont_inline on
#pragma push
#pragma processor 750
/* Wrapped, mirrored phase in [0,1] for time `time` on `period`: take fmod of the time
 * plus the global phase base, bias a negative remainder up into [0,period), normalize
 * by the period and mirror around 0.5 (the first half returns 1 - value). */
float computeWrappedMirroredPhase(float time, float period) {
    float value = (float)fn_8002EFB4(time + lbl_8055F02C);
    if (value < lbl_80563614) value += period;
    value /= period;
    if (value < lbl_8056365C) value = lbl_80563610 - value;
    return value;
}
#pragma pop
#pragma dont_inline reset

/* Compute a mirrored [0,1] time phase: clamp the period to a small minimum,
 * return the elapsed-period count directly for the first half, and delegate to
 * the wrap-around calculation for the second half. */
float computeMirroredPhase(float currentTime, float period) {
#define kMinPeriod lbl_80563660
#define kHalf lbl_8056365C
#define sTimeBase lbl_8055F030
#define computeWrappedPhase computeWrappedMirroredPhase
    float phase;

    period = (period > kMinPeriod) ? period : kMinPeriod;
    phase = (currentTime - sTimeBase) / period;
    if (phase < kHalf) {
        return phase;
    }
    return computeWrappedPhase(currentTime, period);
#undef computeWrappedPhase
#undef sTimeBase
#undef kHalf
#undef kMinPeriod
}

#pragma dont_inline on
/* Refresh the shared animation-clock time base, using kernel tick milliseconds when requested, else the active-window time. */ void updateUiAnimationClock(s32 useTickTime) {
    /* Update timing state using the tick counter when requested, otherwise the frame timer. */
    if (useTickTime == 1) {
        s32 ticks = KERNEL_GetTimeMs();
        f32 tickSeconds = ticks;
        updateTimePhase(tickSeconds / sMillisPerSecond, sPhasePeriod);
    } else {
        updateTimePhase(getActiveTimeSeconds(), sPhasePeriod);
    }
}
#pragma dont_inline on
float getUiAnimPhase(long useTickTime) {
#define kDisabledPhase lbl_80563610    /* 1.0f returned while the animation clock is off */
#define kMillisPerSecond sMillisPerSecond  /* 1000.0f */
#define kAnimPeriod sPhasePeriod       /* 2.0f period passed to computeMirroredPhase */
    /* Sample the UI animation clock: 1.0 while disabled, otherwise the mirrored
     * [0,1] phase of a 2-second period, taken from tick time (mode 1) or the
     * accumulated frame timer. */
    if (!sUiAnimEnabled) {
        return kDisabledPhase;
    }

    if (useTickTime == 1) {
        s32 ticks = KERNEL_GetTimeMs();
        f32 tickValue = ticks;
        return computeMirroredPhase(tickValue / kMillisPerSecond, kAnimPeriod);
    }

    return computeMirroredPhase(getActiveTimeSeconds(), kAnimPeriod);
#undef kDisabledPhase
#undef kMillisPerSecond
#undef kAnimPeriod
}
#pragma dont_inline reset
extern f32 lbl_80563610, sMillisPerSecond, sPhasePeriod;
extern u32 screenWidthPx, screenHeightPx;
float computeMirroredPhase(float, float);
/* Reset a selected-item color field to the default highlight color 0xFFFFCA44
   (called by computeHighlightPulse). */
void fn_80230F6C(s32 *color) { *color = -0x35BC; }

extern float getUiAnimPhase(long);
extern float lbl_80563610, lbl_80563614, lbl_80563658, lbl_80563664, lbl_80563668, lbl_8056366C;
#pragma dont_inline on
/* Compute the selected-item highlight pulse: a fading alpha byte (255→0) and a 0..0.4 scale float from the time phase getUiAnimPhase(mode), then reset the color field at colorOut. */ void computeHighlightPulse(signed char *outByte, float *outFloat, long colorOut, long mode) {
    float inputValue;
    float clamped;
    float normalized;
    long scaled;
    long nonNegative;
    int byteValue;

    inputValue = getUiAnimPhase(mode);

    clamped = lbl_80563610;
    normalized = (inputValue - lbl_80563614) / lbl_80563658;
    clamped = (clamped < normalized) ? clamped : normalized;
    clamped = (clamped > lbl_80563614) ? clamped : lbl_80563614;

    scaled = (long)(lbl_80563664 + clamped * lbl_80563668);
    nonNegative = scaled & ((-scaled & ~scaled) >> 31);
    byteValue = (nonNegative >= 0xFF) ? 0xFF : nonNegative;

    clamped = lbl_80563610;
    normalized = (inputValue - lbl_80563614) / lbl_80563658;
    *outByte = byteValue;

    clamped = (clamped < normalized) ? clamped : normalized;
    clamped = (clamped > lbl_80563614) ? clamped : lbl_80563614;

    *outFloat = lbl_80563614 + clamped * lbl_8056366C;
    fn_80230F6C((s32 *)colorOut);
}
#pragma dont_inline reset
/* Set the global flag that enables time-based value computation in getUiAnimPhase. */
void fn_8023108C(u8 enabled) {
    sUiAnimEnabled = enabled;
}

extern s32 isWidescreenMode(void);
extern s32 isLetterboxMode(void);
extern s32 fn_802C9A68(void);
extern f32 lbl_8055D020, lbl_80563610, lbl_80563614, lbl_8056365C;
extern f32 lbl_80563670, lbl_80563674, lbl_80563678, lbl_8056367C;
void fn_80231094(s32 *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    s32 temp;
    #pragma scheduling invalid_target
    f32 f2, f0, f1, f3, f4;
    s32 r5, r6;
    f32 mode = fn_802C9A68() ? 0.9f : 0.85f;
    f0 = 1.0f;
    f3 = f0 - mode;
    f2 = 640.0f;
    f0 = 480.0f;
    f1 = 0.5f;
    f2 = f2 * f3;
    f0 = f0 * f3;
    f2 = f1 * f2;
    f0 = f1 * f0;
    f2 = f1 + f2;
    f0 = f1 + f0;
    temp = (s32)f2;
    r5 = temp;
    r6 = (s32)f0;
    *arg2 = r5;
    *arg3 = r5;
    *arg0 = r6;
    *arg1 = r6;
    *arg2 = 0xF;
    *arg3 = 0xF;
    *arg0 = 0x18;
    *arg1 = 4;
    if (!isLetterboxMode() && isWidescreenMode()) {
        f4 = 1.0f;
        f0 = lbl_8055D020;
        f2 = 640.0f;
        f3 = f4 / f0;
        f1 = 0.5f;
        f0 = 0.0f;
        f3 = f3 - f4;
        f2 = f2 * f3;
        f2 = f1 * f2;
        if (f2 < f0) f0 = f2 - f1;
        else f0 = f1 + f2;
        *arg2 -= (s32)f0;
        f4 = 1.0f;
        f2 = 640.0f;
        f1 = 0.5f;
        f0 = 0.0f;
        f3 = f4 / lbl_8055D020;
        f3 = f3 - f4;
        f2 = f2 * f3;
        f2 = f1 * f2;
        if (f2 < f0) f0 = f2 - f1;
        else f0 = f1 + f2;
        *arg3 -= (s32)f0;
    }
}

#pragma push
#pragma processor 750
// Draws a textured axis-aligned quad: builds four UV-colored vertices, copies the
// standard quad index list, submits them, then restores the normal draw mode.
void drawTexturedQuad(void *drawList, s32 packedColor, f32 x, f32 y, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1) {
    extern void DrawList_beginMode2Draw(s32, s32);
    extern void DrawList_RestoreNormalMode(void);
    extern void fn_802C8DB8(void *, s32, u16 *, s32);
    extern void fillVertex(void *, s32, f32, f32, f32, f32, f32);
    extern s32 applyGlobalBrightness(u32);
    extern f32 lbl_80563614;
    struct IndexList {
        u16 idx[6];
    };
    extern struct IndexList lbl_802F9FE4;
    struct Frame {
        struct IndexList indices;
        u8 pad1[4];
        f32 sp20[6];
        f32 sp38[6];
        f32 sp50[6];
        f32 sp68[6];
    } __attribute__((aligned(16))) frame;
    s32 vertexColor;
    f32 z;

    DrawList_beginMode2Draw((s32)drawList, (s32)getCurrentUIContext());
    vertexColor = applyGlobalBrightness((u32)packedColor);
    z = lbl_80563614;
    fillVertex(frame.sp20, vertexColor, x, y, z, u0, v0);
    fillVertex(frame.sp38, vertexColor, x + w, y, z, u1, v0);
    fillVertex(frame.sp50, vertexColor, x, y - h, z, u0, v1);
    fillVertex(frame.sp68, vertexColor, x + w, y - h, z, u1, v1);
    frame.indices = lbl_802F9FE4;
    fn_802C8DB8(frame.sp20, 4, frame.indices.idx, 6);
    DrawList_RestoreNormalMode();
}
#pragma pop

/* Fill one textured quad vertex: x, y, z, packed colour, then texture s and t. */
void fillVertex(void *arg0, s32 color, f32 x, f32 y, f32 z, f32 s, f32 t) {
    Pack6 *v = (Pack6 *)arg0;
    v->a = x; v->b = y; v->c = z;
    v->d = color;
    v->e = s; v->f = t;
}

#pragma push
#pragma ctrloop on
/* Writes score into text as a right-aligned comma-separated decimal string (capacity bytes, NUL-terminated, clamped to maxDigits) and returns a pointer to the first digit. */ void *formatScoreWithCommas(void *text, int capacity, u32 score)
{
  int usableChars = capacity - 1;
  int maxDigits = usableChars - ((usableChars - 1) / 3);
  int digitLimit;
  int i;
  u32 maxValue;
  char *dst;
  int digitCountdown;

  digitLimit = 1;
  for (i = 0; i < maxDigits; i++) {
    digitLimit *= 10;
  }
  maxValue = digitLimit - 1;
  if (score < maxValue) {
    maxValue = score;
  }
  (dst = ((char *) text) + capacity)[-1] = '\0';
  score = maxValue;
  digitCountdown = 4;
  dst -= 2;
  do {
    if ((--digitCountdown) == 0) {
      *dst = ',';
      digitCountdown = 3;
      dst--;
    }
    *dst = (score % 10) + '0';
    score /= 10;
    dst--;
  } while (score != 0);
  return dst + 1;
}
#pragma pop
