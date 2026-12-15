#include <stdarg.h>
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void drawTextCentered(int, int, const char *, int, int);
extern int fontGlyphHeight(int); /* fontHeight: a font's height byte (u8 at font+4) */
extern int textQueueIsAllocated(void);
extern int flushTextQueue(void);
extern int setTextQueueEnabled(int);
extern int DrawList_ResetAndBeginMode2(int);
extern int DrawList_RestoreNormalMode(void);
extern int drawSolidScreenQuad(int, int, int, int, int);
extern int uiFontHandle;   /* uiFont: UI font loadUiFont loaded, 0 until then */
extern float lbl_805636F0; /* uiTextScale: 0.4f, the scale overlay text is drawn at */
extern float lbl_805636F4;
extern unsigned char gTextPassActive;
__declspec(section ".sdata") extern unsigned int sScreenWidth;
__declspec(section ".sdata") extern unsigned int sScreenHeight;
extern int releaseFontBlock(void);
extern int initDefaultViewMatrix(void *);
extern int setCameraProjection(float, float, float);
extern int DrawList_loadMatrix(void *, unsigned int, float);
extern int fn_8012C33C(int);
extern int loadFontTexture(int);
extern unsigned char sUiFontLoaded;
extern float lbl_8055FC88;
extern float lbl_805636F8;
extern float sOverlayFarClip;
extern float sOverlayFov;
extern double lbl_80563700;
extern int uiFontTextureFileName;
extern int uiFontTextureAltName;
extern int drawTextLine(int, int, int, int, int, float, float, float, float, float);
extern int queueTextDraw(int, int, int, int, float, float, float);
#pragma scheduling invalid_target
/* Draw text centered at (x, y) with the given font set and color: strings
   shorter than 64 bytes are queued via queueTextDraw when the text queue is
   ready, longer ones are drawn directly with the UI font via drawTextLine. */
void drawTextCentered(int x, int y, const char *text, int fontSet, int color)
{
  int halfWidth;
  int halfHeight;
  if (textQueueIsAllocated() == 0)
  {
    goto long_text;
  }
  if (((unsigned int) (strlen(text) + 1)) >= 0x40U)
  {
    goto long_text;
  }
  halfWidth = ((int) sScreenWidth) / 2;
  halfHeight = ((int) sScreenHeight) / 2;
  queueTextDraw((int) text, fontSet & 0xFFFFFFFF, color, 0, (float) (x - halfWidth), (float) (halfHeight - y), lbl_805636F0);
  return;
  long_text:
  halfWidth = (int) (((unsigned int) sScreenWidth >> 31) + sScreenWidth);
  halfWidth >>= 1;
  halfHeight = ((int) sScreenHeight) / 2;
  drawTextLine((int) text, uiFontHandle, fontSet, color, halfWidth, (float) (x - halfWidth), (float) (halfHeight - y), lbl_805636F0, lbl_805636F4, lbl_805636F8);
}
/* Tries candidate UI font texture names in order and loads the first one that exists. */
/* Load the UI font: mark the font as loaded and try the primary then the alternate texture name, loading the first one that exists in the archive into uiFontHandle. */ void loadUiFont(void) {
    int candidates[2];
    int *cursor;
    unsigned int index;
    cursor = candidates;
    index = 0U;
    sUiFontLoaded = 1;
    candidates[0] = uiFontTextureFileName;
    candidates[1] = uiFontTextureAltName;
    do {
        if (fn_8012C33C(*cursor) != 0) {
            uiFontHandle = loadFontTexture(candidates[index]);
            return;
        }
        index += 1;
        cursor++;
    } while (index < 2U);
}
#pragma scheduling on
/* Release the UI font loaded by loadUiFont: clear the loaded flag, free the font's texture block if one was loaded, then clear the font handle. */
void unloadUiFont(void) {
#define uiFont uiFontHandle
#define uiFontLoaded sUiFontLoaded
#define releaseFontTexture releaseFontBlock
    int value = *(volatile int *)&uiFont;
    uiFontLoaded = 0;
    if (value != 0)
        releaseFontTexture();
    uiFont = 0;
#undef releaseFontTexture
#undef uiFontLoaded
#undef uiFont
}
#pragma scheduling dynamic
/* Open the overlay/debug text pass: set the 2D projection (far clip + FOV), load a view matrix shifted by half the screen width, mark the pass active and enable text queuing. Closed by endOverlayTextPass. */ void beginOverlayTextPass(void) {
    /* Open the overlay/debug text pass: set up the 2D view matrix and depth
     * range, mark the pass active and enable text queuing. The matching closer
     * is endOverlayTextPass. */
#define text_pass_active gTextPassActive
#define text_queue_enable setTextQueueEnabled
    float viewMatrix[12];

    setCameraProjection(1.0f, sOverlayFarClip, sOverlayFov);
    initDefaultViewMatrix(&viewMatrix[0]);
    viewMatrix[11] = (float)(-((int)sScreenWidth / 2)) / lbl_8055FC88;
    ((void (*)(void *))DrawList_loadMatrix)(&viewMatrix[0]);
    text_pass_active = 1;
    text_queue_enable(1);
#undef text_pass_active
#undef text_queue_enable
}
/* Close the overlay/debug text pass: if any lines are still queued, render
 * (flush) them now, then clear the pass-active flag and disable queuing.
 * The matching opener is beginOverlayTextPass. */
#define text_queue_has_lines textQueueIsAllocated
#define text_queue_flush     flushTextQueue
#define text_pass_active     gTextPassActive
#define text_queue_enable    setTextQueueEnabled
/* Close the overlay/debug text pass opened by beginOverlayTextPass: flush any
 * text still queued, then clear the pass-active flag and disable queuing. */
void endOverlayTextPass(void) {
    if (textQueueIsAllocated())
        flushTextQueue();
    gTextPassActive = 0;
    setTextQueueEnabled(0);
}
#undef text_queue_has_lines
#undef text_queue_flush
#undef text_pass_active
#undef text_queue_enable
#pragma scheduling on
/* TextLineHeight - how far down one line of overlay text steps.
 *
 * The overlay/debug text is always drawn at the same uiTextScale (0.4f), so a
 * line is that fraction of the UI font's height.  Callers add the result to a
 * y to draw the line under another (see the debug overlay's text blocks).
 * It comes out 0 while no UI font is loaded: loadUiFont picks the font at
 * start-up and unloadUiFont hands it back.
 */
/* Return the overlay text line height (uiTextScale * UI font glyph height); 0 while no UI font is loaded. */ int getTextLineHeight(void) {
    #define uiFont      uiFontHandle /* the UI font handle, 0 until loaded */
    #define uiTextScale lbl_805636F0 /* 0.4f */
    #define fontHeight  fontGlyphHeight  /* a font's height byte */

    return (int)(uiTextScale * (float)fontHeight(uiFont));

    #undef uiFont
    #undef uiTextScale
    #undef fontHeight
}

typedef int (*DrawCenteredTextFn)(int, int, int, int, int);
void fn_80238A74(int x, int y, int text, int color) {
    /* Draw text centered at (x, y) shifted up 3 pixels; drawTextCentered does the rendering. */
    ((DrawCenteredTextFn)drawTextCentered)(x, y - 3, text, color, 9);
}

/* Format a printf-style string into a 256-byte buffer and draw it centered at (x, y) in the given color via fn_80238A74. */ void drawOverlayText(int x, int y, int color, const char *fmt, ...) {
    /* Format a printf-style string into a local buffer and pass it to fn_80238A74. */
    char buffer[256];
    va_list args;
    va_start(args, fmt);
    vsprintf(buffer, fmt, args);
    ((void (*)(int, int, int, int))fn_80238A74)(x, y, (int)buffer, color);
}

#pragma use_lmw_stmw off
/* Draw a filled screen-space rectangle between (left,top) and (right,bottom) in the given color: convert the top-left screen coordinates to the centered coordinates the quad drawer expects, then restore the normal draw mode. */ void drawScreenRect(int left, int top, int right, int bottom, int color) {
    /* Draw a filled screen-space rectangle between (x0,y0) and (x1,y1): convert
     * top-left screen coordinates to the centered coordinates the quad drawer
     * expects, then flush the draw list. */
    int halfHeight;
    int halfWidth;
    DrawList_ResetAndBeginMode2(-1);
    halfHeight = (int)sScreenHeight / 2;
    halfWidth = (int)sScreenWidth / 2;
    drawSolidScreenQuad(left - halfWidth, halfHeight - top, right - halfWidth, halfHeight - bottom, color);
    DrawList_RestoreNormalMode();
}
#pragma use_lmw_stmw on
