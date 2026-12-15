/* Bitmap-font text drawing helpers: font object lifetime, string measurement,
 * line metrics and the formatted/counted text drawers used by the UI widgets. */

#include <types.h>

/* Alignment flags, shared with the UI text style's horizontal/vertical flags. */
#define HALIGN_RIGHT   2
#define HALIGN_CENTER  4
#define VALIGN_TOP     8
#define VALIGN_MIDDLE  0x10
#define VALIGN_BOTTOM  0x40

extern s32 fn_80128668(s32 *);
extern s32 releaseStamp(s32);
extern s32 gxCanvasStringWidth(const char *);
extern s32 stampGetOffsets(s32, s32 *, s32 *);
extern s32 defaultCanvasCharWidth(void);
extern s32 stampGetHeight(s32);
extern void drawFormattedText(s32, s32, s32, s32, s32, const char *, ...);
/* "%s" in .sdata, the only format the counted-string drawer drawCountedTextLine needs.
 * Declared scalar so its address folds into a single sda21 load. */
extern s32 lbl_8055AEF0;
#define STR_PERCENT_S lbl_8055AEF0
extern char *strncpy(char *, const char *, unsigned long);
void destroyBitmapFont(s32 *fontObject) {
    /* Destroy a bitmap font: release the STMP stamp resource held at +0x0,
     * then free the font object itself (original name BitmapFont_Destroy). */
    if (fontObject != 0) {
        releaseStamp(*fontObject);
        fn_80128668(fontObject);
    }
}

#pragma scheduling invalid_target
/* Returns the total width of the whole null-terminated text string. If fontTable
 * is non-null, sums per-character widths from the 16-bit table at offset 0x204
 * indexed by each text byte; if null, falls back to the canvas string width. */
s32 fontStringWidth(s32 *fontTable, const u8 *text) {
    s32 charIndex;
    if (fontTable) {
        s32 totalWidth = 0;
        for (; *text != 0; text++) {
            charIndex = *text;
            totalWidth += *(s16 *)((u8 *)fontTable + (charIndex << 1) + 0x204);
        }
        return totalWidth;
    }
    return gxCanvasStringWidth((const char *)text);
}
/* Returns the total width of up to count characters from text. If fontTable
 * is non-null, sums per-character widths from the 16-bit table at
 * fontTable[byte + 0x102]; if null, falls back to canvas string width.
 * (Original name Font_MeasureStringN.) */
/* Returns the total width of up to count characters from text, using per-character widths from the font's 16-bit table when fontTable is non-null, else canvas string width. */ s32 fontStringWidthN(s32 *fontTable, const u8 *text, s32 count) {
    if (fontTable != 0) {
        s32 sum = 0;
        const s16 *widthTable = (const s16 *)fontTable;
        while (*text && count > 0) {
            s16 charWidth = widthTable[*text + 0x102];
            --count;
            ++text;
            sum += charWidth;
        }
        return sum;
    }
    return gxCanvasStringWidth((const char *)text);
}
#pragma scheduling invalid_target
/* Return the glyph/advance width for a font object, or the default canvas char width when no object is provided. */
/* Return the font's y-offset (ascent) via stampGetOffsets, or the default canvas char width when no font object is given. */ s32 fontAscent(s32 *fontObject) {
    s32 xOffset;
    s32 yOffset;
    if (fontObject != 0) {
        yOffset = 0;
        stampGetOffsets(*fontObject, &xOffset, &yOffset);
        return yOffset;
    }
    return defaultCanvasCharWidth();
}
#pragma scheduling on
/* Returns the baseline offset of a bitmap font: its image height minus the
 * glyph advance reported by stampGetOffsets, or 0 when no font is supplied. */
/* Baseline offset of a bitmap font: stamp height (stampGetHeight) minus the glyph advance stampGetOffsets reports; 0 when no font is supplied */ s32 getFontBaseline(s32 *fontObject) {
    s32 scratch;
    s32 advance;
    s32 baseline;
    if (fontObject != 0) {
        advance = 0;
        stampGetOffsets(*fontObject, &scratch, &advance);
        baseline = stampGetHeight(*fontObject) - advance;
    } else {
        baseline = 0;
    }
    return baseline;
}
#pragma dont_inline on
/* Returns the full line height of a bitmap font: baseline offset plus the
 * glyph/advance width (original name BitmapFont_GetLineHeight). */
s32 fontLineHeight(s32 *fontObject) {
    s32 baseline = getFontBaseline(fontObject);
    s32 lineHeight = fontAscent(fontObject);
    lineHeight += baseline;
    return lineHeight;
}
extern s32 gxCanvasDrawStamp(s32, s32, s32, s32, s32);
extern void drawCanvasText(s32, s32, const char *, s32);
extern int vsprintf(char *, const char *, va_list);
/* Default text colours from the UI palette (see fn_802C5028): an offset black
 * shadow and the near-white foreground used when no bitmap font is supplied. */
extern s32 gTextColorShadow;
#define COLOR_TEXT_SHADOW gTextColorShadow
extern s32 lbl_8055FBFC;
#define COLOR_TEXT        lbl_8055FBFC
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Draws formatted text using a bitmap font, applying alignment flags to position it;
 * falls back to a plain shadowed string draw when no font is provided. */
void drawFormattedText(s32 font, s32 drawFlags, s32 align, s32 x, s32 y, const char *format, ...) {
    char text[0x1000];
    va_list args;
    s32 value;
    long half;
    u8 *p;

    va_start(args, format);
    vsprintf(text, format, args);
    va_end(args);

    value = fontStringWidth((s32 *)font, (u8 *)text);
    if (align & HALIGN_RIGHT) {
        x -= value;
    } else if (align & HALIGN_CENTER) {
        half = (unsigned int)value >> 31;
        half += value;
        half >>= 1;
        x -= half;
    }
    if (align & VALIGN_TOP) {
        y += fontAscent((s32 *)font);
    } else if (align & VALIGN_MIDDLE) {
        value = fontAscent((s32 *)font);
        half = getFontBaseline((s32 *)font);
        half = value - half;
        half = ((unsigned int)half >> 31) + half;
        half >>= 1;
        y += half;
    } else if (align & VALIGN_BOTTOM) {
        y -= getFontBaseline((s32 *)font);
    }
    if (font) {
        p = (u8 *)text;
        while (*p != 0) {
            register u8 *glyph;
            glyph = (u8 *)font + ((unsigned int)*p << 1);
            if (*(s16 *)(glyph + 4) >= 0) {
                gxCanvasDrawStamp(*(s32 *)font,
                    x + *(s16 *)(glyph + 0x404),
                    y,
                    *(s16 *)(glyph + 4),
                    drawFlags);
            }
            x += *(s16 *)((u8 *)font + ((unsigned int)*p << 1) + 0x204);
            ++p;
        }
    } else {
        drawCanvasText(x + 1, y + 1, text, COLOR_TEXT_SHADOW);
        drawCanvasText(x, y, text, COLOR_TEXT);
    }
}
/* Draw one line of a counted string -- text is not NUL-terminated, length bytes
 * of it are copied into a local buffer and closed with a NUL -- through the
 * formatted bitmap-font drawer drawFormattedText, which takes it as the argument of
 * its only format, "%s".  font 0 makes that drawer fall back to drawing the
 * plain string twice (shadow and foreground) instead of with glyphs. */
/* Draw one line of a counted string: copy at most byteCount bytes into a local buffer, NUL-terminate it, and pass it as the %s argument of drawFormattedText. */ void drawCountedTextLine(s32 font, s32 drawFlags, s32 align, s32 x, s32 y, const char *string, unsigned long byteCount) {
    char lineBuffer[0x100];
    strncpy(lineBuffer, string, byteCount);
    lineBuffer[byteCount] = 0;
    ((void (*)(s32, s32, s32, s32, s32, const char *, ...))drawFormattedText)(font, drawFlags, align, x, y, (char *)&STR_PERCENT_S, lineBuffer);
}
