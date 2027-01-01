# GX canvas: drawing surfaces, pixel formats and blit dispatch

# GX canvas: drawing surfaces, pixel formats and blit dispatch

The `main/game/gxcanvas` unit implements small CPU drawing surfaces ("canvases") used by the HUD/menu 2D drawing: plotting, fills, rectangle blits, line drawing and built-in text. A canvas is a `GxCanvas` block (0x24 bytes) documented in [gxCanvasInit](../src/game/gxcanvas.c "[[gxCanvasInit]]"):

| offset | field | meaning |
|---|---|---|
| 0x00 | `format` (s8) | pixel format, see below |
| 0x01 | `flags` | 0x82 after [gxCanvasInit](../src/game/gxcanvas.c "[[gxCanvasInit]]"); bit 0x04 = NO_DRAW (plotters return without writing) |
| 0x04 | `pixels` | first pixel of the first row (tagged ring alloc) |
| 0x08/0x0C | `width`, `height` | pixels |
| 0x10 | `rowBytes` | bytes per row (`width * 4` for format 5, else `width * 2`) |
| 0x14..0x20 | clip rect | `minX, minY, maxX, maxY`, tested by [gxCanvasPointInClipRect](../src/game/gxcanvas.c "[[gxCanvasPointInClipRect]]") / [gxCanvasClipRect](../src/game/gxcanvas.c "[[gxCanvasClipRect]]") |

The canvas everything draws on is the global `gxCurrentCanvas`; [gxCanvasSwitch](../src/game/gxcanvas.c "[[gxCanvasSwitch]]") swaps in a new one and returns the old.

## Pixel formats

The drawing code sign-extends the format byte before comparing (`(s8)format`), so formats 1, 3 and 4 are "16-bit" (2 bytes/pixel) and 5 is 4 bytes/pixel:

- **1 — RGBA4444**: 4-bit components; [gxCanvasFillRectRGBA4444](../src/game/gxcanvas.c "[[gxCanvasFillRectRGBA4444]]") keeps the destination's alpha nibble (`*p & 0xF000`).
- **3 — RGB1555** (X1R5G5B5): plotters/fills use the *low* half of the colour word ([gxPlotPixel16](../src/game/gxcanvas.c "[[gxPlotPixel16]]"), [gxCanvasFillRect16](../src/game/gxcanvas.c "[[gxCanvasFillRect16]]")).
- **4 — RGB565** (R5G6B5): uses the *high* half of the colour word.
- **5 — RGBA**: 4-byte pixels, colour widened from RGB565 with alpha forced to 0xFF ([gxCanvasPlotPixel565](../src/game/gxcanvas.c "[[gxCanvasPlotPixel565]]"), [gxCanvasFillRectRGBA](../src/game/gxcanvas.c "[[gxCanvasFillRectRGBA]]")).
- **6 — NONE**: 4-byte sized, never drawn; every dispatcher panics on it.

Conversion helpers: [gxCanvasConvert1555ToRGBA](../src/game/gxcanvas.c "[[gxCanvasConvert1555ToRGBA]]") and [gxCanvasConvert565ToRGBA](../src/game/gxcanvas.c "[[gxCanvasConvert565ToRGBA]]") expand one 16-bit pixel to a 32-bit GX RGBA word.

## Loading

[gxCanvasLoad](../src/game/gxcanvas.c "[[gxCanvasLoad]]") reads a `CANV` resource (magic 0x43414E56) via `getResourceData`; only version 1 is accepted (otherwise "gxCanvasGet(%s): wrong ver" panic). Big-endian data gets its 0x24-byte header byte-swapped in place and every pixel rotated 8 bits (`(pixel << 24) | (pixel >> 8)`) into GX order.

## Dispatchers

- [gxPoint](../src/game/gxcanvas.c "[[gxPoint]]") plots one pixel on the current canvas: NO_DRAW canvases are ignored; 16-bit formats go to [gxPlotPixel16](../src/game/gxcanvas.c "[[gxPlotPixel16]]"), format 5 to [gxCanvasPlotPixel565](../src/game/gxcanvas.c "[[gxCanvasPlotPixel565]]"), format 6 panics.
- [gxCanvasFillRect](../src/game/gxcanvas.c "[[gxCanvasFillRect]]") fills a clipped rectangle, dispatching by format to `gxCanvasFillRect16`, `gxCanvasFillRectRGBA4444` or `gxCanvasFillRectRGBA`.
- [gxCanvasBlitRect](../src/game/gxcanvas.c "[[gxCanvasBlitRect]]") copies a source rectangle between two canvases, picking the routine for the format pair: 16→16 ([gxCanvasCopy16to16](../src/game/gxcanvas.c "[[gxCanvasCopy16to16]]"), which converts between RGB565/RGB1555/RGBA4444 on the fly), 32→32, 16→32, 32→16; any other pair panics "unsupported copy".
- [gxCanvasAlphaBlit](../src/game/gxcanvas.c "[[gxCanvasAlphaBlit]]") alpha-blits a rectangle instead, picking one of three unmatched routines: `fn_802C4108` (16→16 alpha), `fn_802C4610` (32→32 alpha), `fn_802C4388` (32→16 alpha); the source pixel's alpha is its top nibble (16-bit) or top byte (32-bit), blended as `inv*dst + a*src` over 15 or 255. Other pairs panic "unsupported alpha blit (%d -> %d)".

Every blit family first runs [gxCanvasClipBlitRect](../src/game/gxcanvas.c "[[gxCanvasClipBlitRect]]") against the *destination's* clip rectangle; the cut-off part moves the source origin along with it, and the routines step rows by the source/destination `rowBytes` skips.

## Lines and text

[gxDrawLine](../src/game/gxcanvas.c "[[gxDrawLine]]") draws from (x0,y0) to (x1,y1) through [gxPoint](../src/game/gxcanvas.c "[[gxPoint]]"): axis-aligned lines step single pixels, any other line walks the major axis by a whole pixel per step while the minor coordinate accumulates the slope as a float (DDA). The built-in font is a fixed 8-pixel cell per character (unknown printable-ASCII characters draw as `#`), used by `drawCanvasText`/`drawCanvasChar`.
