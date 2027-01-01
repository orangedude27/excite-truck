__declspec(section ".sdata") extern char sArtExtension[];
__declspec(section ".sdata") extern char lbl_8055B918[], lbl_8055B920[];

typedef struct { unsigned int w[22]; } Cfg58;
extern Cfg58 lbl_802F9F58;
extern char lbl_8033FBE8[];
__declspec(section ".sdata2") extern char lbl_8055B8C4[];
__declspec(section ".sdata2") extern char lbl_8055B8CC[];
__declspec(section ".sdata2") extern char lbl_8055B8D4[];
__declspec(section ".sdata2") extern char lbl_8055B8DC[];
__declspec(section ".sdata2") extern char lbl_8055B8E4[];
__declspec(section ".sdata2") extern char lbl_8055B8E8[];
__declspec(section ".sdata2") extern char lbl_8055B8F0[];
__declspec(section ".sdata2") extern char lbl_8055B8F8[];
__declspec(section ".sdata2") extern char lbl_8055B8FC[];
__declspec(section ".sdata2") extern char lbl_8055B900[];
__declspec(section ".sdata2") extern char lbl_8055B908[];
__declspec(section ".sdata2") extern char lbl_8055B910[];
extern int findStyleId(const char*);
extern void readTextEffectProps(int*, void*);
extern int stricmp(const char*, const char*);
extern void* getQuietValueFile(const char*, int, int);
extern void* releaseValueFile(void*);
extern void fn_80131820(void*);
extern void Abend_Log(void*, ...);
extern void UIStyle_initRecord(int);
typedef struct CfgObj CfgObj;
typedef struct CfgVTab {
    void* v0;
    void* v4;
    char* (*getName)(CfgObj*);
    int   (*hasProp)(CfgObj*, const char*);
    char* (*getStr)(CfgObj*, const char*);
    int   (*getIntDef)(CfgObj*, const char*, int);
    int   (*getInt)(CfgObj*, const char*);
    int   (*v20)(CfgObj*, const char*, int);
    void* v24;
    float (*getFloat)(CfgObj*, const char*, float);
    void* v2c;
    void* v30;
    void* v34;
    void* v38;
    void* v3c;
    void* v40;
    void* v44;
    void* v48;
    void* v4c;
    void* v50;
    void* v54;
    void* v58;
    int   (*v5c)(CfgObj*, const char*);
} CfgVTab;
struct CfgObj { CfgVTab* vt; };
typedef struct XmlObj2 XmlObj2;
typedef struct {
    void *v0;
    void *v4;
    void *v8;
    int (*has)(XmlObj2 *, const char *);
    void *v10;
    char *(*get)(XmlObj2 *, const char *);
} XmlVTab2;
struct XmlObj2 { XmlVTab2 *vt; };


// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
// UIStyle_getTextBounds (0x8022ACFC) lives below; fn_8022CA2C is UIStyle_get.

__declspec(section ".sdata") extern char sImgExtension[];
extern char gUIStyleRecords[];
/* One 0x74-byte UI text style record (slot in the gUIStyleRecords table).
 * b0: active flag; +4: bitmap font handle; +8: font block handle;
 * +0x64: stamp; +0x68: image art; +0x6C and +0x70: art sets;
 * w38 defaults to 9; f34/f5C/f60 are float style values. */
struct UIStyleRecord {
    unsigned char b0;
    unsigned char pad[3];
    unsigned int w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30;
    float f34;
    unsigned int w38, w3C, w40, w44, w48, w4C, w50, w54, w58;
    float f5C, f60;
    unsigned int w64, w68, w6C, w70;
};
extern char *strstr(const char *, const char *);
extern void UIStyle_releaseAll(void);
extern int fontGlyphHeight(int);
extern void UIStyle_release(int);
extern unsigned char gUIStyleDefaultRecord[];
extern void destroyBitmapFont(void *);
extern void releaseFontBlock(void *);
extern void releaseStamp(void *);
extern void releaseImageArt(void *);
extern void releaseArtSet(void *);
extern double lbl_80563590;
extern float lbl_80563598;
extern int stampGetHeight(int);
extern int gxGetImageHeight(int);
#define I2F(x) ((float)((double)((x) ^ 0x80000000) - lbl_80563590))
extern int stampGetWidth(int);
extern int gxGetImageWidth();
extern unsigned long strlen(const char *);
extern void stampGetOffsets(int, int *, int *);
extern int fontStringWidthN(int, char *, int);
extern char *strchr(const char *, int);
__declspec(section ".sdata") extern char sSampleCharX[];
extern int fontAscent(int *);
extern int getFontBaseline(int *);
extern int fontDescent(int);
extern char styleNameTable[];
extern int stricmp(const char *, const char *);
extern void initTextRecordFromDescriptor();
extern float lbl_80563588;
extern char *strncpy(char *, const char *, unsigned int);
extern void getTextWidth(void *, char *, float);
extern int getAbs(int);
/**
 * Start the UI style subsystem: build the default 0x74-byte style record in
 * gUIStyleDefaultRecord (zeroed, then field 0x38 set to 9), copy it into all
 * 0x100 records of the gUIStyleRecords table, then apply any text style
 * overrides with loadTextStyleOverrides. Counterpart of
 * shutdownUiStyleSubsystem; called during text subsystem startup.
 */
void startUiStyleSubsystem(void) {
    extern unsigned char gUIStyleDefaultRecord[];
    extern void *memset(void *, int, unsigned int);
    extern void loadTextStyleOverrides(void);
    struct UIStyleRecord *out;
    unsigned char b0;
    volatile int s1C, s18, s14, s10, sC, s30, s2C, s28, s24, s20;
    int v4, v8, vC, v10, v14, v18, v1C, v20, v24, v28, v2C, v30;
    int v3C, v40, v44, v48, v4C, v50, v54, v58;
    int v64, v68, v6C, v70;
    float v60, v5C, v34;
    int i;

    memset(gUIStyleDefaultRecord, 0, 0x74);
    b0 = gUIStyleDefaultRecord[0];
    sC = *(int *)(gUIStyleDefaultRecord + 0xC); s10 = *(int *)(gUIStyleDefaultRecord + 0x10);
    s14 = *(int *)(gUIStyleDefaultRecord + 0x14); s18 = *(int *)(gUIStyleDefaultRecord + 0x18);
    s1C = *(int *)(gUIStyleDefaultRecord + 0x1C); s20 = *(int *)(gUIStyleDefaultRecord + 0x20);
    s24 = *(int *)(gUIStyleDefaultRecord + 0x24); s28 = *(int *)(gUIStyleDefaultRecord + 0x28);
    s2C = *(int *)(gUIStyleDefaultRecord + 0x2C); s30 = *(int *)(gUIStyleDefaultRecord + 0x30);
    *(int *)(gUIStyleDefaultRecord + 0x38) = 9;
    vC = *(int *)(gUIStyleDefaultRecord + 0xC); v10 = *(int *)(gUIStyleDefaultRecord + 0x10);
    v14 = *(int *)(gUIStyleDefaultRecord + 0x14); v18 = *(int *)(gUIStyleDefaultRecord + 0x18);
    v1C = *(int *)(gUIStyleDefaultRecord + 0x1C); v20 = *(int *)(gUIStyleDefaultRecord + 0x20);
    v24 = *(int *)(gUIStyleDefaultRecord + 0x24); v28 = *(int *)(gUIStyleDefaultRecord + 0x28);
    v2C = *(int *)(gUIStyleDefaultRecord + 0x2C); v30 = *(int *)(gUIStyleDefaultRecord + 0x30);
    v4 = *(int *)(gUIStyleDefaultRecord + 4); v8 = *(int *)(gUIStyleDefaultRecord + 8);
    v3C = *(int *)(gUIStyleDefaultRecord + 0x3C); v40 = *(int *)(gUIStyleDefaultRecord + 0x40);
    v44 = *(int *)(gUIStyleDefaultRecord + 0x44); v48 = *(int *)(gUIStyleDefaultRecord + 0x48);
    v4C = *(int *)(gUIStyleDefaultRecord + 0x4C); v50 = *(int *)(gUIStyleDefaultRecord + 0x50);
    v54 = *(int *)(gUIStyleDefaultRecord + 0x54); v58 = *(int *)(gUIStyleDefaultRecord + 0x58);
    v64 = *(int *)(gUIStyleDefaultRecord + 0x64); v68 = *(int *)(gUIStyleDefaultRecord + 0x68);
    v6C = *(int *)(gUIStyleDefaultRecord + 0x6C); v70 = *(int *)(gUIStyleDefaultRecord + 0x70);
    v34 = *(float *)(gUIStyleDefaultRecord + 0x34); v5C = *(float *)(gUIStyleDefaultRecord + 0x5C);
    v60 = *(float *)(gUIStyleDefaultRecord + 0x60);
    out = (struct UIStyleRecord *)gUIStyleRecords;
    for (i = 0; i < 0x80; i++) {
        out[0].b0 = b0;
        out[0].w4 = v4; out[0].w8 = v8; out[0].wC = vC; out[0].w10 = v10;
        out[0].w14 = v14; out[0].w18 = v18; out[0].w1C = v1C; out[0].w20 = v20;
        out[0].w24 = v24; out[0].w28 = v28; out[0].w2C = v2C; out[0].w30 = v30;
        out[0].f34 = v34; out[0].w38 = 9;
        out[0].w3C = v3C; out[0].w40 = v40; out[0].w44 = v44; out[0].w48 = v48;
        out[0].w4C = v4C; out[0].w50 = v50; out[0].w54 = v54; out[0].w58 = v58;
        out[0].f5C = v5C; out[0].f60 = v60;
        out[0].w64 = v64; out[0].w68 = v68; out[0].w6C = v6C; out[0].w70 = v70;
        out[1].b0 = b0;
        out[1].w4 = v4; out[1].w8 = v8; out[1].wC = vC; out[1].w10 = v10;
        out[1].w14 = v14; out[1].w18 = v18; out[1].w1C = v1C; out[1].w20 = v20;
        out[1].w24 = v24; out[1].w28 = v28; out[1].w2C = v2C; out[1].w30 = v30;
        out[1].f34 = v34; out[1].w38 = 9;
        out[1].w3C = v3C; out[1].w40 = v40; out[1].w44 = v44; out[1].w48 = v48;
        out[1].w4C = v4C; out[1].w50 = v50; out[1].w54 = v54; out[1].w58 = v58;
        out[1].f5C = v5C; out[1].f60 = v60;
        out[1].w64 = v64; out[1].w68 = v68; out[1].w6C = v6C; out[1].w70 = v70;
        out += 2;
    }
    loadTextStyleOverrides();
}

/* Shut down the UI style subsystem: tail-call UIStyle_releaseAll, which destroys and
   resets every active style record in the gUIStyleRecords table. */
void shutdownUiStyleSubsystem(void) {
    UIStyle_releaseAll();
}

#pragma push
#pragma dont_inline on
/* Nonzero if the resource name carries the ".img" extension, selecting the image loader at the resource-dispatch site. */ int isImageResourceName(const char *resourceName) {
    /* Nonzero if the resource name contains the ".img" extension (sImgExtension),
       selecting the image loader at the resource-dispatch site. */
    return strstr(resourceName, sImgExtension) != 0;
}

/* Nonzero if the resource name carries the ".art" extension, selecting the archive loader at the resource-dispatch site. */ int isArchiveResourceName(const char *resourceName) {
    /* Nonzero if the resource name contains the ".art" extension (sArtExtension),
       selecting the archive loader at the resource-dispatch site. */
    return strstr(resourceName, sArtExtension) != 0;
}
#pragma pop

#pragma push
#pragma dont_inline on
extern int __rlwimi(int, int, int, int, int);
/* Normalize a packed text color: a nonzero top byte below 0x20 is a palette index and becomes 0xFF (opaque); the low 24 bits are kept. */ unsigned int normalizeTextColorAlpha(unsigned int color) {
    /* Normalize a packed 32-bit color: a nonzero top byte below 0x20 is a palette index and becomes 0xFF (opaque); low 24 bits are kept. */
    unsigned int highByte = color >> 24;
    if (highByte < 0x20 && (int)highByte != 0) {
        highByte = 0xFF;
    }
    return __rlwimi(color & 0xFFFFFF, highByte, 24, 0, 7);
}
#pragma pop

/* Initialize the UI text style at styleIndex in the style table; the caller's
 * descriptor block (arriving in r4) is forwarded to initTextRecordFromDescriptor unchanged. */
/* Initializes the UI text style at styleIndex in gUIStyleRecords (0x74-byte entries); the caller's descriptor block in r4 is forwarded to initTextRecordFromDescriptor unchanged. */ void UIStyle_initRecord(int styleIndex) {
#define StyleTable gUIStyleRecords
    initTextRecordFromDescriptor(StyleTable + styleIndex * 0x74);
#undef StyleTable
}

#pragma dont_inline on
#pragma scheduling invalid_target
/* Allocate a UI text style.
 *
 * Walks the 0x100 style records of the style table (0x74 bytes each, see
 * struct UIStyle below; UIStyle_get(n) is the address of the n-th) and takes
 * the first free one -- a record whose inUse byte at +0x00 is 0 -- fills it
 * from the caller's 0x58-byte parameter block through UIStyle_initRecord ->
 * initTextRecordFromDescriptor (the block travels in r4) and returns its index.  With every
 * slot taken it reports "UIStyle: too many styles" and returns -1. */
/* Allocate a UI text style: take the first free 0x74-byte record of the 0x100-entry style table, initialize it from the caller's descriptor block and return its index, or panic with "UIStyle: too many styles" and return -1. */ int UIStyle_allocate(void *params) {
    extern int Abend_Panic(const char *, ...);
    #define StyleTable      gUIStyleRecords /* the 0x100 UI text styles */
    #define UI_STYLE_COUNT  0x100
    #define TooManyStyles   lbl_8033FBE8 /* "UIStyle: too many styles" */

    unsigned char *entry = (unsigned char *)StyleTable;
    int index = 0;
    int count;

    for (count = UI_STYLE_COUNT; count != 0; count--) {
        if (*entry == 0) { /* this style is free */
            ((void (*)(int, void *))UIStyle_initRecord)(index, params);
            return index;
        }
        entry += 0x74;
        index++;
    }
    Abend_Panic(TooManyStyles, params);
    #undef StyleTable
    #undef UI_STYLE_COUNT
    #undef TooManyStyles
    return -1;
}
#pragma scheduling invalid_target
/**
 * Release the UI text style record at styleIndex: drop the resources it owns
 * (bitmap font, font block, stamp, image art and two art sets), then reset the
 * record's fields to the default style template (gUIStyleDefaultRecord) and
 * clear the active flag. Counterpart of UIStyle_allocate/UIStyle_initRecord.
 */
void UIStyle_release(int styleIndex) {
    unsigned long byteOffset;
    unsigned char *record;
    struct UIStyleRecord *dst;
    const struct UIStyleRecord *src;

    byteOffset = styleIndex * 0x74;
    record = (unsigned char *)gUIStyleRecords + byteOffset;
    if (*(void **)(record + 4) != 0) destroyBitmapFont(*(void **)(record + 4));
    if (*(void **)(record + 8) != 0) releaseFontBlock(*(void **)(record + 8));
    if (*(void **)(record + 0x64) != 0) releaseStamp(*(void **)(record + 0x64));
    if (*(void **)(record + 0x68) != 0) releaseImageArt(*(void **)(record + 0x68));
    if (*(void **)(record + 0x6c) != 0) releaseArtSet(*(void **)(record + 0x6c));
    if (*(void **)(record + 0x70) != 0) releaseArtSet(*(void **)(record + 0x70));

    record[0] = gUIStyleDefaultRecord[0];
    dst = (struct UIStyleRecord *)(gUIStyleRecords + styleIndex * 0x74);
    src = (const struct UIStyleRecord *)gUIStyleDefaultRecord;
    dst->w4 = src->w4;
    dst->w8 = src->w8;
    dst->wC = src->wC;
    dst->w10 = src->w10;
    dst->w14 = src->w14;
    dst->w18 = src->w18;
    dst->w1C = src->w1C;
    dst->w20 = src->w20;
    dst->w24 = src->w24;
    dst->w28 = src->w28;
    dst->w2C = src->w2C;
    dst->w30 = src->w30;
    dst->f34 = src->f34;
    dst->w38 = src->w38;
    dst->w3C = src->w3C;
    dst->w40 = src->w40;
    dst->w44 = src->w44;
    dst->w48 = src->w48;
    dst->w4C = src->w4C;
    dst->w50 = src->w50;
    dst->w54 = src->w54;
    dst->w58 = src->w58;
    dst->f5C = src->f5C;
    dst->f60 = src->f60;
    dst->w64 = src->w64;
    dst->w68 = src->w68;
    dst->w6C = src->w6C;
    dst->w70 = src->w70;
    record[0] = 0;
}
#pragma scheduling reset
extern void *UIStyle_get();   /* the 0x74-byte style record for the given index (gUIStyleRecords + index * 0x74) */
#define UI_STYLE_ALIGN 0x38 /* byte offset of the align field in a UIStyle record */

/* Return the alignment flags (UI_HALIGN_* | UI_VALIGN_*) of the UI text style at styleIndex */ int getUIStyleAlign(int styleIndex) {
    /* Return the alignment flags (UI_HALIGN_* | UI_VALIGN_*) of the UI text style at styleIndex. */
    return *(int *)((char *)UIStyle_get(styleIndex) + UI_STYLE_ALIGN);
}

#ifndef UI_STYLE_TYPES_MOVED_UP
#define UI_STYLE_TYPES_MOVED_UP
/* One of the 0x100 UI text styles of gUIStyleRecords, read from styles.val;
 * UIStyle_get(index) is the address of one.  Only the fields the text
 * measuring code uses are named here. */
struct UIStyle {
    unsigned char inUse;              /* 0x00 the style is loaded */
    unsigned char pad1[3];
    int *bitmapFont;                  /* 0x04 bitmap font, or 0 */
    int vectorFont;                   /* 0x08 outline font, or 0 */
    unsigned char padC[0x34 - 0xC];
    float fontSize;                   /* 0x34 font_size; under 1.0 the font's own height */
    int align;                        /* 0x38 UI_HALIGN_* | UI_VALIGN_* */
    unsigned char pad3C[0x44 - 0x3C];
    int padLeft;                      /* 0x44 text box padding, */
    int padTop;                       /* 0x48  the text is drawn inside */
    int padRight;                     /* 0x4C */
    int padBottom;                    /* 0x50 */
    unsigned char pad54[0x64 - 0x54];
    int picture;                      /* 0x64 texture drawn with the text, or 0 */
    int picture2;                     /* 0x68 animation drawn with it, or 0 */
};

/* UIStyle.align: the horizontal_alignment and vertical_alignment properties
 * of styles.val ("left", "right", "center" and "top", "middle", "baseline",
 * "bottom"). */
#define UI_HALIGN_LEFT     1
#define UI_HALIGN_RIGHT    2
#define UI_HALIGN_CENTER   4
#define UI_VALIGN_TOP      8
#define UI_VALIGN_MIDDLE   0x10
#define UI_VALIGN_BASELINE 0x20
#define UI_VALIGN_BOTTOM   0x40

#define UI_ZERO            lbl_8056358C /* 0.0f */
#define UI_FONT_SIZE_MIN   lbl_80563588 /* 1.0f: under it the font's own height is used */
#define UI_HALF            lbl_80563598 /* 0.5f */
#endif

extern float UIStyle_getFontScale(void *);
extern float lbl_8056358C;
#pragma push
#pragma processor 750
/* Return the width of `text` drawn with UI style styleIndex, scaled by the
 * style's font-size factor (UIStyle_getFontScale), or 0 if the style has no
 * outline font. */
float UIStyle_getTextWidth(int styleIndex, char *text) {
    struct UIStyle *style;
    float scale;
    float width;
    style = UIStyle_get(styleIndex);
    if (style->vectorFont != 0) {
        scale = UIStyle_getFontScale(style);
        width = ((float (*)(int, char *, float))getTextWidth)(style->vectorFont, text, UI_FONT_SIZE_MIN);
        return width * scale;
    }
    return UI_ZERO;
}
#pragma pop
/* Return the UIStyle text-box padding (UIStyle_get) for the given axis (0 = horizontal: +0x44 padLeft / +0x4c padRight; 1 = vertical: +0x48 padTop / +0x50 padBottom) and side (2 = leading, other = trailing). */
int UIStyle_getPadding(int styleIndex, int axis, int side) {
    void *style = UIStyle_get(styleIndex);
    if (axis == 0) {
        if (side == 2) return *(int *)((char *)style + 0x44);
        return *(int *)((char *)style + 0x4c);
    }
    if (axis == 1) {
        if (side == 2) return *(int *)((char *)style + 0x48);
        return *(int *)((char *)style + 0x50);
    }
    return 0;
}

#pragma push
#pragma dont_inline on
/* Counts occurrences of ch in the NUL-terminated str (callers pass '\n' to count lines). */
/* Counts occurrences of ch in the NUL-terminated str, e.g. newline characters to count lines. */ int textCountChar(const char *text, char character) {
    int count = 0;
    while (*text != 0) {
        if (*text == character) count++;
        text++;
    }
    return count;
}
#pragma pop

#pragma scheduling invalid_target
float measureTextWidthN(void *vectorFont, const char *text, int length) {
    /* Measure the width of the first `length` bytes of `text` with a UI
     * style's outline font (UIStyle.vectorFont, UIStyle+8).
     *
     * The measurer getTextWidth only takes a NUL-terminated string, so the run
     * is copied into a 2 KiB stack buffer and closed with a NUL before it is
     * measured with no extra line spacing.  The width is left in f1, which is
     * how the callers read it back -- they reach this function through a
     * float (*)(void *, char *, int) cast. */
    #define NO_EXTRA_SPACING lbl_80563588 /* 1.0f: the font's own line height */

    char line[0x800];

    strncpy(line, text, length);
    line[length] = 0;
    getTextWidth(vectorFont, line, NO_EXTRA_SPACING);
    #undef NO_EXTRA_SPACING
}
#pragma scheduling on
extern void UIStyle_getTextBounds(int, char *, float *, float *, float *, float *, float, float);
__declspec(section ".sdata2") extern double lbl_80563590;
/* Convert screen coordinates (screenX, screenY) to the viewport rectangle
 * (left, top, right, bottom) that UI style styleIndex's text occupies there,
 * measured via UIStyle_getTextBounds at (x0, y0) = (screenX, screenY). */
void screenToViewportRect(int styleIndex, char *text, int screenX, int screenY, int *outLeft, int *outTop, int *outRight, int *outBottom) {
    float left, top, right, bottom;
    float fx = (float)screenX;
    float fy = (float)screenY;
    UIStyle_getTextBounds(styleIndex, text, &left, &top, &right, &bottom, fx, fy);
    *outLeft = (int)left;
    *outTop = (int)top;
    *outRight = (int)right;
    *outBottom = (int)bottom;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void UIStyle_getTextBounds(int styleIndex, char *text, float *outMinX, float *outMinY, float *outMaxX, float *outMaxY, float x0, float y0) {
    /* Bounding box (left, top, right, bottom) of the area UI style styleIndex's
     * text occupies at (x0, y0): the stamp or animation image drawn with the
     * text, plus the measured per-line text extents laid out by the style's
     * alignment and text-box padding. */
    int n;
    float textWidth, textHeight;
    struct UIStyle *style = UIStyle_get(styleIndex);
    float minX = x0, minY = y0, maxX = x0, maxY = y0;
    int picId = style->picture;
    if (picId) {
        int offX, offY, picHeight;
        float edge;
        stampGetOffsets(picId, &offX, &offY);
        n = stampGetWidth(style->picture);
        picHeight = stampGetHeight(style->picture);
        minX = x0 - (float)offX;
        if (x0 < minX) minX = x0;
        edge = (float)n + (x0 - (float)offX);
        maxX = (x0 > edge) ? maxX : edge;
        edge = y0 - (float)offY;
        minY = (y0 < edge) ? minY : edge;
        edge = (float)picHeight + (y0 - (float)offY);
        maxY = (y0 > edge) ? maxY : edge;
    } else if (style->picture2 != 0) {
        float edge;
        maxX = x0 + (float)gxGetImageWidth(style->picture2);
        if (x0 > maxX) maxX = x0;
        edge = y0 + (float)gxGetImageHeight(style->picture2);
        maxY = (y0 > edge) ? maxY : edge;
    }
    if (text != 0) {
        int lineCount;
        float totalHeight = UI_ZERO, ax, ay, glyphHeight;
        int line;
        lineCount = textCountChar(text, 10) + 1;   /* number of lines in text */
        if (style->bitmapFont != 0) {
            totalHeight = (float)lineCount * (float)fontLineHeight(style->bitmapFont);
        }
        n = style->vectorFont;
        if (n != 0) {
            if (style->fontSize < UI_FONT_SIZE_MIN) {
                totalHeight = (float)lineCount * (float)fontGlyphHeight(n);
            } else {
                glyphHeight = (float)fontGlyphHeight(n);
                totalHeight = (style->fontSize * (float)(lineCount * fontGlyphHeight(n))) / glyphHeight;
            }
        }
        textHeight = totalHeight;
        textWidth = UI_ZERO;
        for (line = 0; line < lineCount; line++) {
            char *nl = strchr(text, 10);
            int len;
            float lineWidth;
            if (nl != 0) len = nl - text; else len = strlen(text);
            if (style->bitmapFont != 0) {
                lineWidth = (float)fontStringWidthN((int)style->bitmapFont, text, len);
                textWidth = (textWidth > lineWidth) ? textWidth : lineWidth;
            }
            if (style->vectorFont != 0) {
                if (style->fontSize < 1.0f) {
                    lineWidth = ((float (*)(void *, char *, int))measureTextWidthN)((void *)style->vectorFont, text, len);
                    textWidth = (textWidth > lineWidth) ? textWidth : lineWidth;
                } else {
                    lineWidth = (style->fontSize * ((float (*)(void *, char *, int))measureTextWidthN)((void *)style->vectorFont, text, len)) / (float)fontGlyphHeight(style->vectorFont);
                    textWidth = (textWidth > lineWidth) ? textWidth : lineWidth;
                }
            }
            text = strchr(text, 10);
            if (text) text = text + 1;
        }
        {
            int alignFlags = style->align;
            ax = UI_ZERO;
            ay = ax;
            if (alignFlags & UI_HALIGN_RIGHT) ax = -textWidth;
            else if (alignFlags & UI_HALIGN_CENTER) ax = -textWidth * UI_HALF;
            if (alignFlags & UI_VALIGN_BOTTOM) ay = -textHeight;
            else if (alignFlags & UI_VALIGN_MIDDLE) ay = -textHeight * UI_HALF;
            else if (alignFlags & UI_VALIGN_BASELINE) {
                ay = UI_ZERO;
                if (style->bitmapFont != 0) ay = -(float)fontAscent(style->bitmapFont);
                if (style->vectorFont != 0) ay = -(float)fontDescent(style->vectorFont);
            }
        }
        textWidth += UI_HALF * (float)(fontStringWidth(style->bitmapFont, sSampleCharX) + 1);
        {
            int padRight, padLeft;
            float edge;
            padLeft = style->padLeft;
            padRight = style->padRight;
            edge = x0 + ax + (float)(padRight < padLeft ? padRight : padLeft);
            minX = (minX < edge) ? minX : edge;
            edge = textWidth + (x0 + ax) + (float)(padRight > padLeft ? padRight : padLeft);
            maxX = (maxX > edge) ? maxX : edge;
        }
        {
            int padBottom, padTop;
            float edge;
            padTop = style->padTop;
            padBottom = style->padBottom;
            edge = y0 + ay + (float)(padBottom < padTop ? padBottom : padTop);
            minY = (minY < edge) ? minY : edge;
            edge = textHeight + (y0 + ay) + (float)(padBottom > padTop ? padBottom : padTop);
            maxY = (maxY > edge) ? maxY : edge;
        }
    }
    *outMinX = minX;
    *outMaxX = maxX;
    *outMinY = minY;
    *outMaxY = maxY;
}
#pragma pop
extern float lbl_80563588;
extern char *strncpy(char *, const char *, unsigned int);
extern void getTextWidth(void *, char *, float);
extern int getAbs(int);
extern void measureTextEndPosition(int, const char *, int, int *, int *);
#pragma push
#pragma use_lmw_stmw off
/* Scan every prefix of `text`: measure the cursor position after charCount characters,
 * and return the char count whose end position is closest to (targetX, targetY)
 * in Manhattan distance. */
int findClosestCharIndex(int styleIndex, const char *text, int targetX, int targetY) {
    int bestIndex = 0, bestDistance = -1, charCount = 0;
    goto check;
body: {
        int cursorX, cursorY;
        int manhattanDistance;
        measureTextEndPosition(styleIndex, text, charCount, &cursorX, &cursorY);
        manhattanDistance = getAbs(cursorX - targetX) + getAbs(cursorY - targetY);
        if (bestDistance < 0 || manhattanDistance < bestDistance) {
            bestIndex = charCount;
            bestDistance = manhattanDistance;
        }
        charCount = charCount + 1;
    }
check:
    if (charCount == 0) goto body;
    if ((signed char)text[charCount - 1] != 0) goto body;
    return bestIndex;
}
extern int fontStringWidth(int *, const char *);
extern int fontLineHeight(int *);
/* Advance a cursor over up to maxChars characters of the text in UI style styleIndex,
 * measuring each glyph's advance and each newline's line height with the style's
 * vector or bitmap font, and write the final cursor position to *outX / *outY.
 * The cursor starts at the style's text-box padding (padLeft, padTop). */
/* Advance a text-measuring cursor over up to maxChars characters of a UI style's text and return the final cursor position. */ void measureTextEndPosition(int styleIndex, const char *text, int maxChars, int *outX, int *outY) {
    union LocalChar {
        short half;
        char byte;
    } ch;
    struct UIStyle *style = UIStyle_get(styleIndex);
    int cursorX;
    int cursorY;
    int charCount;
    ch.half = 0;
    charCount = 0;
    cursorX = style->padLeft;
    cursorY = style->padTop;
    while (*text != 0 && charCount < maxChars) {
        if (*text != '\n') {
            ch.byte = *text;
            if (style->vectorFont != 0) {
                cursorX += (int)((float (*)(void *, char *, float))getTextWidth)((void *)style->vectorFont, &ch.byte, UI_FONT_SIZE_MIN);
            } else if (style->bitmapFont != 0) {
                cursorX += fontStringWidth(style->bitmapFont, &ch.byte);
            }
        } else {
            if (style->vectorFont != 0) {
                cursorY += fontGlyphHeight(style->vectorFont);
            } else if (style->bitmapFont != 0) {
                cursorY += fontLineHeight(style->bitmapFont);
            }
            cursorX = style->padLeft;
        }
        charCount++;
        text++;
    }
    *outX = cursorX;
    *outY = cursorY;
}

#pragma push
#pragma processor 750
/* Compute the X draw offset for a styled string: measure its width, apply the style's horizontal alignment inside the canvas, and fall back to the canvas width when no string is given. */
int UIStyle_getTextOffsetX(int unused, const char *text)
{
    struct Holder { int m; } h;
    int *maxWidth = &h.m;
    register void *style;
    int value;

    style = UIStyle_get();
    value = *(int *)((char *)style + 0x64);
    *maxWidth = 0;
    if (value != 0) {
        *maxWidth = stampGetWidth(value);
    } else {
        int image = *(int *)((char *)style + 0x68);
        if (image != 0) {
            *maxWidth = gxGetImageWidth(image);
        }
    }

    if (text != 0) {
        int xOffset = 0;
        int alignFlags;
        int yOffset = 0;
        int textWidth = 0;
        void *font = *(void **)((char *)style + 4);

        if (font != 0) {
            textWidth = fontStringWidth(font, text);
        }
        if (*(void **)((char *)style + 8) != 0) {
            float scale;
            if (*(float *)((char *)style + 0x34) < lbl_80563588) {
                scale = lbl_80563588;
            } else {
                scale = *(float *)((char *)style + 0x34) / (float)fontGlyphHeight(*(int *)((char *)style + 8));
            }
            textWidth = (int)(scale * ((float (*)(void *, const char *, float))getTextWidth)(*(void **)((char *)style + 8), text, lbl_80563588));
        }

        alignFlags = *(int *)((char *)style + 0x38);
        if (alignFlags & 2) {
            xOffset = -textWidth;
        } else if (alignFlags & 4) {
            xOffset = (-textWidth) / 2;
        }

        if (alignFlags & 1) {
            yOffset = textWidth;
        } else if (alignFlags & 4) {
            yOffset = textWidth / 2;
        }

        value = *(int *)((char *)style + 0x4C);
        if (*(int *)((char *)style + 0x44) > value) {
            value = *(int *)((char *)style + 0x44);
        }

        value = (yOffset + value) - xOffset;
        if (*maxWidth > value) {
            value = *maxWidth;
        }
        return value;
    }

    return *maxWidth;
}
#pragma pop

#pragma push
#pragma processor 750
/* Height the text of a UI style takes up, for the style index and the text.
 *
 * The style (UIStyle_get) draws with a bitmap font, an outline font, or a
 * picture instead.  The height of one line is split by the style's vertical
 * alignment into the part above the baseline (top: the whole line, middle:
 * half of it, baseline: the ascent, bottom: nothing) and the part below it
 * (middle: half, baseline: the descent, bottom: the whole line); an outline
 * font of font_size under 1.0 keeps its own height, and is scaled by
 * font_size / that height otherwise.  The two parts, added to the larger of
 * the style's top and bottom padding, are the height of the text; the picture
 * the style draws is the floor of the result, and is all there is for a text
 * of 0.
 */
/* Return the pixel height of `text` drawn with UI style `styleIndex`: the larger of the style's picture height and the line height (font ascent/descent by vertical alignment plus the larger of top/bottom padding), or just the picture height when text is null. */ int UIStyle_getTextHeight(int styleIndex, const char *text) {
    struct UIStyle *style;
    int max;
    int above;
    int below;
    int value;
    int align;
    float scale;
    float size;
    float prod;

    style = UIStyle_get(styleIndex);
    max = 0;
    value = style->picture;
    if (value != 0) {
        max = stampGetHeight(value);
    } else if ((value = style->picture2) != 0) {
        max = ((int (*)(int))gxGetImageHeight)(value);
    }
    if (text != 0) {
        above = 0;
        if (style->bitmapFont != 0) {
            align = style->align;
            if (align & UI_VALIGN_TOP) {
                above = fontLineHeight(style->bitmapFont);
            } else if (align & UI_VALIGN_MIDDLE) {
                int t = fontLineHeight(style->bitmapFont);
                above = ((int)((unsigned int)t >> 31) + t) >> 1;
            } else {
                int t;
                if (align & UI_VALIGN_BASELINE) {
                    t = getFontBaseline(style->bitmapFont);
                } else {
                    t = 0;
                }
                above = t;
            }
        }
        if (style->vectorFont != 0) {
            align = style->align;
            if (align & UI_VALIGN_TOP) {
                float f = style->fontSize;
                if (f < UI_FONT_SIZE_MIN) {
                    above = fontGlyphHeight(style->vectorFont);
                } else {
                    above = (int)f;
                }
            } else if (align & UI_VALIGN_MIDDLE) {
                float f = style->fontSize;
                if (f < UI_FONT_SIZE_MIN) {
                    int t = fontGlyphHeight(style->vectorFont);
                    above = ((int)((unsigned int)t >> 31) + t) >> 1;
                } else {
                    above = (int)(UI_HALF * f);
                }
            } else {
                above = 0;
            }
        }
        below = 0;
        if (style->bitmapFont != 0) {
            align = style->align;
            if (align & UI_VALIGN_MIDDLE) {
                int t = fontLineHeight(style->bitmapFont);
                below = ((int)((unsigned int)t >> 31) + t) >> 1;
            } else if (align & UI_VALIGN_BASELINE) {
                below = fontAscent(style->bitmapFont);
            } else {
                int t;
                if (align & UI_VALIGN_BOTTOM) {
                    t = fontLineHeight(style->bitmapFont);
                } else {
                    t = 0;
                }
                below = t;
            }
        }
        if (style->vectorFont != 0) {
            size = style->fontSize;
            scale = UI_FONT_SIZE_MIN;
            if (size < scale) {
                scale = UI_FONT_SIZE_MIN;
            } else {
                scale = style->fontSize /
                    (float)fontGlyphHeight(style->vectorFont);
            }
            align = style->align;
            if (align & UI_VALIGN_MIDDLE) {
                prod = scale * (float)fontGlyphHeight(style->vectorFont);
                below = (int)(prod * UI_HALF);
            } else if (align & UI_VALIGN_BASELINE) {
                below = (int)(scale * (float)fontDescent(style->vectorFont));
            } else if (align & UI_VALIGN_BOTTOM) {
                below = (int)(scale * (float)fontGlyphHeight(style->vectorFont));
            } else {
                below = 0;
            }
        }
        value = style->padBottom;
        if (style->padTop > value) {
            value = style->padTop;
        }
        value = below + (value + above);
        return max > value ? max : value;
    }
    return max;
}
#pragma pop
/* Draw a UI style's picture (or animation) and then its bitmap-font text lines
 * at (x, y), using the style's alignment, padding and per-side offsets. */
void UIStyle_drawText(void *styleIndex, int x, int y, char *text, unsigned int flags) {
    extern int stampGetFrameCount(int);
    extern int gxCanvasDrawStamp(int, int, int, int, int);
    extern int gxGetImageFrameCount(void);
    extern int Abend_Panic(const char *, ...);
    extern void drawCountedTextLine(int, int, int, int, int, const char *, unsigned long);
    extern char *strchr(const char *, int);
    extern unsigned long strlen(const char *);
    extern const char lbl_8033FC08[];
    void *style;
    int lineHeight, useEndPadding, lineCount, lineIndex, lineLength, xOffset, yOffset, picture2;
    char *newline;

    style = UIStyle_get();
    useEndPadding = flags & 1;
    if (*(int *)((char *)style + 0x64) != 0) {
        gxCanvasDrawStamp(*(int *)((char *)style + 0x64), x, y,
                    flags % stampGetFrameCount(*(int *)((char *)style + 0x64)), 0);
    } else if ((picture2 = *(int *)((char *)style + 0x68)) != 0) {
        ((int (*)(int))gxGetImageFrameCount)(picture2);
    }
    if (text == 0) return;
    if (*(int *)((char *)style + 8) != 0) return;
    Abend_Panic(lbl_8033FC08);
    lineHeight = fontLineHeight(*(int **)((char *)style + 4));
    lineCount = textCountChar(text, 10) + 1;
    if (*(int *)((char *)style + 0x38) & 0x10) {
        y -= (int)((((unsigned int)(((int)lineCount - 1) * lineHeight) >> 31) +
                    ((lineCount - 1) * lineHeight))) >> 1;
    } else if (*(int *)((char *)style + 0x38) & 0x40) {
        y -= (lineCount - 1) * lineHeight;
    }
    lineIndex = 0;
    if (lineCount <= 0) return;
    goto check;
body:
    newline = strchr(text, 10);
    if (newline != 0) lineLength = newline - text;
    else lineLength = strlen(text);
    if (useEndPadding != 0) yOffset = *(int *)((char *)style + 0x50);
    else yOffset = *(int *)((char *)style + 0x48);
    if (useEndPadding != 0) xOffset = *(int *)((char *)style + 0x4C);
    else xOffset = *(int *)((char *)style + 0x44);
    drawCountedTextLine(*(int *)((char *)style + 4), 0, *(int *)((char *)style + 0x38),
                x + xOffset, y + yOffset, text, lineLength);
    y += lineHeight;
    newline = strchr(text, 10);
    text = newline;
    if (newline != 0) text = newline + 1;
    lineIndex++;
check:
    if (lineIndex < lineCount) goto body;
}
#pragma scheduling reset
#pragma dont_inline off
extern void drawStyledText(int, int, int, unsigned char, float, float, float, float, float, float);
/* Forwards the integer text/layout arguments to the main styled-text draw helper
   drawStyledText as floats: (styleId, textOrSlot, index, flags, then x, y, depth,
   width, height as floats and scale). */
void drawTextIntArgs(int styleId, int x, int y, int depth, int width, int height, int textOrSlot, int index, float scale, unsigned char flags) {
    drawStyledText(styleId, textOrSlot, index, flags,
                (float)x, (float)y, (float)depth, (float)width, (float)height, scale);
}

extern void screenToCentered(float *, float *, int, int);
#pragma push
#pragma processor 750
/* Center float screen coords like screenToCentered, re-adding the fractional part lost to integer truncation. */ void screenToCenteredFloat(float *outX, float *outY, float screenX, float screenY) {
    /* Converts integer screen coordinates to centered floats, then restores the fractional offsets. */
    screenToCentered(outX, outY, (int)screenX, (int)screenY);
    *outX += screenX - (float)(int)screenX;
    *outY -= screenY - (float)(int)screenY;
}
#pragma pop
extern double lbl_805635A0;
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Lerp between two packed 0xAARRGGBB colors: each of the four bytes is
 * interpolated from fromColor to toColor by t, truncated, and repacked in the
 * same byte order (least-significant byte first). */
/* Lerps between two packed 0xAARRGGBB colors, interpolating each byte and repacking it in the same order. */ unsigned int lerpColorARGB(unsigned int fromColor, unsigned int toColor, float t) {
    float toB, toG, toR, toA, fromB, fromG, fromR, fromA;
    float mixB, mixG, mixR, mixA;
    int outG, outB, outR, outA;
    toB = (float)(unsigned char)toColor;
    fromB = (float)(unsigned char)fromColor;
    mixB = fromB + t * (toB - fromB);
    toG = (float)(unsigned char)(toColor >> 8);
    fromG = (float)(unsigned char)(fromColor >> 8);
    mixG = fromG + t * (toG - fromG);
    outB = (int)mixB;
    toR = (float)(unsigned char)(toColor >> 16);
    fromR = (float)(unsigned char)(fromColor >> 16);
    outG = (int)mixG;
    mixR = fromR + t * (toR - fromR);
    toA = (float)(unsigned char)(toColor >> 24);
    fromA = (float)(unsigned char)(fromColor >> 24);
    outR = (int)mixR;
    mixA = fromA + t * (toA - fromA);
    outA = (int)mixA;
    return ((outB & 0xFF) | ((outG & 0xFF) << 8)) | (((outA & 0xFF) << 24) | ((outR & 0xFF) << 16));
}
extern double fmodThunk(float arg0, double arg1);
extern float getActiveTimeSeconds(void);
extern float getPictureWidth(int arg0, int arg1);
extern float getPictureHeight(int arg0, int arg1);
extern int gxGetImageFrameCount();
extern int countArtSetEntries();
extern void gxDrawPictureAt(int, int, float, float, float);
extern void drawPictureScaled(int, int, int, float, float, float, float, float);
extern void setFontTemplateWord(int);
extern void resetFontTemplateWord(void);
extern void drawTextLine(char *, int, int, int, float, float, float, float, float);
extern void drawSolidRect(int, float, float, float, float, float);
extern void computeHighlightPulse();
extern double sin();
extern void *gLocaleInfo;
extern float lbl_805635A8;
extern double lbl_805635B0;
extern float lbl_805635B8;
extern float lbl_805635BC;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_propagation on
#pragma opt_dead_assignments on
/**
 * Draw a UI text style: the style's picture/animation (pic68/pic6C/pic70) or a
 * solid rect, then its bitmap-font text lines at (farg0, farg1) with size
 * (farg3, farg4) and depth farg2.  arg2_ picks color/mode/offset variant 0 or 1
 * (bit 0), i20_ seeds the shadow pass; first (mode[0]/mode[1]) selects the
 * effect: 0/2 plain, 1 highlight pulse (with an extra scaled picture), 4/5/6
 * pulsing text color.  Called through drawTextIntArgs, which forwards the
 * integer layout arguments as floats.
 */
void drawStyledText(int arg0, int i19arg, int arg2_, unsigned char i20_, float farg0, float farg1, float farg2, float farg3, float farg4, float farg5) {
    struct Style {
        int unk0;
        int unk4;
        int font;
        int color[2];
        int pulseColor[2];
        int unk1C;
        int rectColor[2];
        int unk28;
        int unk2C;
        int unk30;
        float unk34;
        int flags;
        int mode[2];
        int offsetX0;
        int offsetY0;
        int offsetX1;
        int offsetY1;
        int unk54;
        int unk58;
        float unk5C;
        float unk60;
        int unk64;
        int pic68;
        int pic6C;
        int pic70;
    };
    char sp38[0x400];
    float sp30;
    int sp2C;
    float sp28;
    float sp24;
    float sp20;
    float sp1C;
    float sp18;
    float sp14;
    float sp10;
    float spC;
    unsigned char sp8;
    float f0v;
    float f28v;
    float f2v;
    float f29v;
    float f30v;
    float zero;
    float f26v;
    int i30;
    int first;
    struct Style *base;
    int i26;
    int i25;
    int i24;
    int i23;
    int i22;
    int i21;
    int color;
    int i20;
    char *i19;
    unsigned int arg2u;
    int i18;
    int fl;
    char *found;
    (void)arg0;
    (void)farg5;
    f0v = farg0;
    f28v = farg1;
    arg2u = (unsigned int)arg2_;
    i20 = i20_;
    i19 = (char *)i19arg;
    base = (struct Style *)UIStyle_get();
    sp8 = 0xFF;
    sp30 = 0.0f;
    i26 = arg2u & 1;
    sp2C = base->color[arg2u];
    if (i26 != 0) {
        first = base->mode[1];
    } else {
        first = base->mode[0];
    }
    if (first == 1) {
        computeHighlightPulse(&sp8, &sp30, &sp2C, 0);
    }
    if (i26 != 0) {
        first = base->mode[1];
    } else {
        first = base->mode[0];
    }
    i25 = -1;
    if (first == 5 || first == 6) {
        float t = (float)fmodThunk(6.2831855f * getActiveTimeSeconds(), lbl_805635B0);
        f2v = 1.0f;
        if (t < 3.1415927f) {
            f2v = 1.0f - (float)sin(t);
        }
        if (i26 != 0) {
            i25 = ((int (*)(unsigned int, unsigned int, float))lerpColorARGB)(base->pulseColor[1], base->color[1], f2v);
        } else {
            i25 = ((int (*)(unsigned int, unsigned int, float))lerpColorARGB)(base->pulseColor[0], base->color[0], f2v);
        }
    }
    if (base->pic68 != 0) {
        ((void (*)(float *, float *, float, float))screenToCenteredFloat)(&sp28, &sp24, f0v, f28v);
        gxDrawPictureAt(base->pic68, arg2u % (unsigned int)gxGetImageFrameCount(base->pic68), sp28, sp24, 0.0f);
    } else if (base->pic6C != 0) {
        ((void (*)(float *, float *, float, float))screenToCenteredFloat)(&sp20, &sp1C, f0v, f28v);
        i30 = arg2u % (unsigned int)countArtSetEntries(base->pic6C);
        fl = base->flags;
        if (fl & 0x10) {
            sp1C += getPictureHeight(base->pic6C, i30) / 2.0f;
        } else if (fl & 0x40) {
            sp1C += getPictureHeight(base->pic6C, i30);
        }
        fl = base->flags;
        if (fl & 4) {
            sp20 -= (*(float *)((char *)gLocaleInfo + 0x70) + getPictureWidth(base->pic6C, i30)) / 2.0f;
        } else if ((fl & 2) && i19 != 0 && base->font != 0) {
            float tw;
            f29v = UIStyle_getFontScale(base);
            tw = ((float (*)(void *, char *, float))getTextWidth)((void *)base->font, i19, 1.0f);
            sp20 -= tw * f29v;
        }
        f29v = *(float *)((char *)gLocaleInfo + 0x70) + getPictureWidth(base->pic6C, i30);
        f30v = getPictureHeight(base->pic6C, i30);
        drawPictureScaled(base->pic6C, i30, -1, sp20, sp1C, 0.0f, f29v, f30v);
        switch (first) {
        case 1:
            drawPictureScaled(base->pic6C, i30, (sp8 << 24) | 0x00FFFFFF,
                              sp20 - (0.5f * sp30) * f29v, sp1C + (0.5f * sp30) * f30v,
                              0.0f, (1.0f + sp30) * f29v, (1.0f + sp30) * f30v);
            break;
        }
        if (arg2u == 1U) {
            i18 = base->unk54;
            if (i18 >= 0) {
                f30v = getPictureHeight(base->pic6C, i30);
                f29v = getPictureWidth(base->pic6C, base->unk54);
                drawPictureScaled(base->pic6C, i18, -1, sp20 + getPictureWidth(base->pic6C, i30), sp1C, 0.0f, f29v, f30v);
            }
        }
        if (base->pic70 != 0 && arg2u == 1U) {
            i18 = base->unk58;
            f29v = getPictureHeight(base->pic70, i18);
            drawPictureScaled(base->pic70, i18, -1, sp20 + base->unk5C, sp1C + base->unk60, 0.0f, getPictureWidth(base->pic70, base->unk58), f29v);
        }
    } else if (i26 != 0) {
        ((void (*)(float *, float *, float, float))screenToCenteredFloat)(&sp18, &sp14, f0v, f28v);
        fl = base->flags;
        if (fl & 0x10) {
            sp14 += farg4 / 2.0f;
        } else if (fl & 0x40) {
            sp14 += farg4;
        }
        fl = base->flags;
        if (fl & 4) {
            sp18 -= (*(float *)((char *)gLocaleInfo + 0x70) + farg3) / 2.0f;
        } else if (fl & 2) {
            sp18 -= *(float *)((char *)gLocaleInfo + 0x70) + farg3;
        }
        drawSolidRect(base->rectColor[arg2u], sp18, sp14, sp18 + farg3, sp14 - farg4, farg2);
    }
    if (i19 != 0 && base->font != 0) {
        i30 = fontGlyphHeight(base->font);
        i24 = textCountChar(i19, 0xA) + 1;
        fl = base->flags;
        if (fl & 0x10) {
            f28v -= (float)(((i24 - 1) * i30) / 2);
        } else if (fl & 0x40) {
            f28v -= (float)((i24 - 1) * i30);
        }
        for (i23 = 0; i23 < i24; i23++) {
            int v2, v3;
            float tx, ty;
            found = strchr(i19, 0xA);
            if (found != 0) {
                i21 = found - i19;
            } else {
                i21 = strlen(i19);
            }
            strncpy(sp38, i19, i21);
            sp38[i21] = 0;
            if (i26 != 0) {
                v2 = base->offsetX1;
            } else {
                v2 = base->offsetX0;
            }
            tx = f0v + (float)v2;
            if (i26 != 0) {
                v3 = base->offsetY1;
            } else {
                v3 = base->offsetY0;
            }
            ty = f28v + (float)v3;
            ((void (*)(float *, float *, float, float))screenToCenteredFloat)(&sp10, &spC, tx, ty);
            fl = base->flags;
            i22 = 0;
            color = base->color[arg2u];
            if (fl & 1) {
                i22 |= 1;
            }
            if (fl & 4) {
                i22 |= 4;
            }
            if (fl & 2) {
                i22 |= 2;
            }
            if (fl & 8) {
                i22 |= 8;
            }
            if (fl & 0x10) {
                i22 |= 0x10;
            }
            if (fl & 0x20) {
                i22 |= 0x20;
            }
            if (fl & 0x40) {
                i22 |= 0x40;
            }
            zero = 0.0f;
            switch (first) {
            case 2:
                i20 = 1;
            default:
                f26v = UIStyle_getFontScale(base);
                if (i20 != 0) {
                    drawTextLine(sp38, base->font, 0xFF000000, i22, 2.0f + sp10, spC - 2.0f, f26v, zero, 1.0f);
                }
                drawTextLine(sp38, base->font, color, i22, sp10, spC, f26v, zero, 1.0f);
                break;
            case 1:
            case 4:
                drawTextLine(sp38, base->font, sp2C, i22, sp10, spC, UIStyle_getFontScale(base), zero, 1.0f);
                break;
            case 5:
            case 6:
                if (first == 5) {
                    setFontTemplateWord(-1);
                }
                drawTextLine(sp38, base->font, i25, i22, sp10, spC, UIStyle_getFontScale(base), zero, 1.0f);
                if (first == 5) {
                    resetFontTemplateWord();
                }
                break;
            }
            f28v += (float)i30;
            i19 = strchr(i19, 0xA);
            if (i19 != 0) {
                i19++;
            }
        }
    }
}
#pragma pop
#pragma cplusplus on
/* Load UI text style overrides from the style config: for each "style" node, build a 0x58-byte descriptor from the lbl_802F9F58 defaults plus the node's properties and install it in the 0x100-entry style table. */ void loadTextStyleOverrides(void) {
    /* Load UI text style overrides from the style config: for each "style" node,
     * fill a 0x58-byte descriptor from the lbl_802F9F58 defaults plus the node's
     * properties and install it in the 0x100-entry style table via UIStyle_initRecord. */
    struct ConfigNode {
        virtual char *getName();
        virtual int has(const char *);
        virtual void *u2();
        virtual char *getStr(const char *);
        virtual int getIntDef(const char *, int);
        virtual int getInt(const char *);
        virtual int get8(const char *, int);
        virtual void *u7();
        virtual float getFloat(const char *, float);
        virtual void *u9();  virtual void *u10(); virtual void *u11(); virtual void *u12();
        virtual void *u13(); virtual void *u14(); virtual void *u15(); virtual void *u16();
        virtual void *u17(); virtual void *u18(); virtual void *u19(); virtual void *u20();
        virtual void *getPtr(const char *);
    };
    struct ConfigNodeList {
        virtual void *l0();
        virtual void *fetch(int);
    };
    #define StyleTag     lbl_8055B8C4 /* "style" */
    #define AlignLeft    lbl_8055B8CC /* "left" */
    #define AlignRight   lbl_8055B8D4 /* "right" */
    #define AlignCenter  lbl_8055B8DC /* "center" */
    #define AlignTop     lbl_8055B8E4 /* "top" */
    #define AlignMiddle  lbl_8055B8E8 /* "middle" */
    #define AlignBottom  lbl_8055B8F0 /* "bottom" */
    #define ShadowOff    lbl_8055B8F8 /* "off" */
    #define ShadowOn     lbl_8055B8FC /* "on" */
    #define StampProp    lbl_8055B900 /* "stamp" */
    #define ExtArtProp   lbl_8055B908 /* "ext_art" */
    #define ButtonProp   lbl_8055B910 /* "button" */
    Cfg58 styleTemplate;
    Cfg58 styleDesc;
    void* nodeList;
    ConfigNode* node;
    int i;
    int styleIndex;
    unsigned hAlign;
    int vAlign;
    char* strBase;

    strBase = lbl_8033FBE8;
    styleTemplate = *(Cfg58*)&lbl_802F9F58;
    styleTemplate.w[3] = 0xffd6003c;
    styleTemplate.w[4] = 0xffd6003c;
    styleTemplate.w[5] = 0xff2dc82d;
    styleTemplate.w[6] = 0xff2dc82d;
    styleTemplate.w[10] = 0xff2d2dc8;
    styleTemplate.w[11] = 0xff2d2dc8;
    styleTemplate.w[12] = 0xffd6003c;
    styleTemplate.w[13] = 0xffd6003c;
    nodeList = getQuietValueFile(strBase + 0x64, 0xff2dc82d, 0xffd6003c);
    if (nodeList) {
        for (i = 0; (node = (ConfigNode*)((ConfigNodeList*)nodeList)->fetch(i)) != 0; i++) {
            if (stricmp(node->getName(), StyleTag) != 0) {
                continue;
            }
            if (node->has(strBase + 0x70) != 0) {
                styleIndex = node->getInt(strBase + 0x70);
            } else {
                if (node->has(strBase + 0x7c) == 0) {
                    Abend_Log(strBase + 0x88);
                    continue;
                } else {
                    char *s = node->getStr(strBase + 0x7c);
                    styleIndex = findStyleId(s);
                }
            }
            if (styleIndex < 0 || styleIndex >= 0x100) {
                Abend_Log(strBase + 0xb4, node->getIntDef(strBase + 0x7c, (int)(strBase + 0xe4)));
                continue;
            }
            styleDesc = styleTemplate;
            styleDesc.w[0] = node->getIntDef(strBase + 0xf0, styleDesc.w[0]);
            *(float*)&styleDesc.w[1] = node->getFloat(strBase + 0xfc, *(float*)&styleDesc.w[1]);
            hAlign = 1;
            if (node->has(strBase + 0x108) != 0) {
                char *s = node->getStr(strBase + 0x108);
                if (stricmp(s, AlignLeft) == 0) {
                    hAlign = 1;
                } else if (stricmp(s, AlignRight) == 0) {
                    hAlign = 2;
                } else if (stricmp(s, AlignCenter) == 0) {
                    hAlign = 4;
                } else {
                    Abend_Log(strBase + 0x120, s);
                }
            }
            vAlign = 8;
            if (node->has(strBase + 0x154) != 0) {
                char *s = node->getStr(strBase + 0x154);
                if (stricmp(s, AlignTop) == 0) {
                    vAlign = 8;
                } else if (stricmp(s, AlignMiddle) == 0) {
                    vAlign = 0x10;
                } else if (stricmp(s, strBase + 0x168) == 0) {
                    vAlign = 0x20;
                } else if (stricmp(s, AlignBottom) == 0) {
                    vAlign = 0x40;
                } else {
                    Abend_Log(strBase + 0x174, s);
                }
            }
            styleDesc.w[2] = hAlign | vAlign;
            readTextEffectProps((int*)&styleDesc.w[3], node->getPtr(ShadowOff));
            readTextEffectProps((int*)&styleDesc.w[10], node->getPtr(ShadowOn));
            if (node->has(StampProp) != 0) {
                styleDesc.w[17] = (int)node->getStr(StampProp);
            }
            styleDesc.w[21] = node->get8(ExtArtProp, styleDesc.w[21]);
            styleDesc.w[18] = node->get8(ButtonProp, styleDesc.w[18]);
            *(float*)&styleDesc.w[19] = node->getFloat(strBase + 0x1a8, *(float*)&styleDesc.w[19]);
            *(float*)&styleDesc.w[20] = node->getFloat(strBase + 0x1b4, *(float*)&styleDesc.w[20]);
            ((void (*)(int, void*))UIStyle_initRecord)(styleIndex, &styleDesc);
        }
        releaseValueFile(nodeList);
    }
}
#pragma cplusplus reset
/* Release every active UI style record (active byte set) in the 0x100-entry gUIStyleRecords table. */ void UIStyle_releaseAll(void) {
    /* Iterate all 0x100 style entries in gUIStyleRecords (0x74 bytes each) and destroy/reset
     * any active one (byte 0 set) via UIStyle_release. */
    unsigned char *entry = (unsigned char *)gUIStyleRecords;
    int index = 0;
    do {
        if (*entry != 0) {
            UIStyle_release(index);
        }
        index++;
        entry += 0x74;
    } while (index < 0x100);
}

/* Return a pointer to the 0x74-byte UI text style record at the given index in gUIStyleRecords. */
/* Return the 0x74-byte UI text style record for a style index from gUIStyleRecords. */ void *UIStyle_get(int styleIndex) {
    return gUIStyleRecords + styleIndex * 0x74;
}

/* Returns 1.0 if the stored value is below 1.0, otherwise scales it by the byte count from the related object. */
/* Return the style's font scale (obj+0x34): 1.0 when below 1.0, otherwise divided by the font's glyph height. */ float UIStyle_getFontScale(void *obj) {
    if (*(float *)((char *)obj + 0x34) < 1.0f)
        return 1.0f;
    else {
        int count = fontGlyphHeight(*(int *)((char *)obj + 8));
        return *(float *)((char *)obj + 0x34) / (float)count;
    }
}

/* Initializes a UI/text record from a source descriptor: resolves the font texture and resource type, then copies and normalizes its fields. */ void initTextRecordFromDescriptor(void *record, void *descriptor) {
    extern int loadFontTexture(const char *);
    extern unsigned int normalizeTextColorAlpha(unsigned int);
    extern int gxGetImageArt(const char *);
    extern int ArtSetGet(const char *);
    extern int loadStamp(const char *);
    extern char *strstr(const char *, const char *);
    extern char lbl_8033FC40[];
    unsigned char *src;
    unsigned char *dest;
    char *name;
    char *resourceName;
    int color;
    int src48, src54, src40, src3C, src24, src20, src38, src1C, src8;
    float src4, src50, src4C;

    /* Convert/init a UI/text record from a source descriptor: resolve font/texture ids and copy/normalize fields. */
    src = (unsigned char *)descriptor;
    dest = (unsigned char *)record;
    dest[0] = 1;
    *(int *)(dest + 4) = 0;
    *(int *)(dest + 8) = 0;
    name = *(char **)src;
    if (strstr(name, lbl_8055B918) != 0) {
        *(int *)(dest + 8) = loadFontTexture(lbl_8033FC40);
    }
    name = *(char **)src;
    if (strstr(name, lbl_8055B920) != 0) {
        *(int *)(dest + 8) = loadFontTexture(name);
    }
    src4 = *(float *)(src + 4);
    color = *(int *)(src + 0x0C);
    *(float *)(dest + 0x34) = src4;
    *(int *)(dest + 0x0C) = normalizeTextColorAlpha(color);
    *(int *)(dest + 0x10) = normalizeTextColorAlpha(*(int *)(src + 0x28));
    *(int *)(dest + 0x14) = normalizeTextColorAlpha(*(int *)(src + 0x10));
    *(int *)(dest + 0x18) = normalizeTextColorAlpha(*(int *)(src + 0x2C));
    *(int *)(dest + 0x1C) = normalizeTextColorAlpha(*(int *)(src + 0x1C));
    *(int *)(dest + 0x20) = normalizeTextColorAlpha(*(int *)(src + 0x14));
    *(int *)(dest + 0x24) = normalizeTextColorAlpha(*(int *)(src + 0x30));
    *(int *)(dest + 0x28) = normalizeTextColorAlpha(*(int *)(src + 0x18));
    *(int *)(dest + 0x2C) = normalizeTextColorAlpha(*(int *)(src + 0x34));
    color = normalizeTextColorAlpha(*(int *)(src + 0x14));

    resourceName = *(char **)(src + 0x44);
    src8 = *(int *)(src + 8);
    src1C = *(int *)(src + 0x1C);
    src38 = *(int *)(src + 0x38);
    src20 = *(int *)(src + 0x20);
    src24 = *(int *)(src + 0x24);
    src3C = *(int *)(src + 0x3C);
    src40 = *(int *)(src + 0x40);
    src54 = *(int *)(src + 0x54);
    src48 = *(int *)(src + 0x48);
    src4C = *(float *)(src + 0x4C);
    src50 = *(float *)(src + 0x50);
    *(int *)(dest + 0x30) = color;
    *(int *)(dest + 0x38) = src8;
    *(int *)(dest + 0x3C) = src1C;
    *(int *)(dest + 0x40) = src38;
    *(int *)(dest + 0x44) = src20;
    *(int *)(dest + 0x48) = src24;
    *(int *)(dest + 0x4C) = src3C;
    *(int *)(dest + 0x50) = src40;
    *(int *)(dest + 0x54) = src54;
    *(int *)(dest + 0x58) = src48;
    *(float *)(dest + 0x5C) = src4C;
    *(float *)(dest + 0x60) = src50;
    *(int *)(dest + 0x64) = 0;
    *(int *)(dest + 0x68) = 0;
    *(int *)(dest + 0x6C) = 0;
    *(int *)(dest + 0x70) = 0;

    if (resourceName != 0) {
        if (isImageResourceName(resourceName) != 0) {
            *(int *)(dest + 0x68) = gxGetImageArt(resourceName);
        } else if (isArchiveResourceName(resourceName) != 0) {
            *(int *)(dest + 0x6C) = ArtSetGet(resourceName);
        } else {
            *(int *)(dest + 0x64) = loadStamp(resourceName);
        }
    }
    *(int *)(dest + 0x58) = -1;
}

extern double lbl_80563590;
extern int fontGlyphHeight(int);
extern char styleNameTable[];
extern int stricmp(const char *, const char *);
/* Look up a UI/style name in the style table (name/id pairs) and return its id,
   or 0x1A if the name is not found. */
/* Look up a UI/style name in styleNameTable (id/name pairs) and return its id, or 0x1A if not found. */ int findStyleId(const char *styleName) {
    char *entry;
    unsigned int i;

    entry = styleNameTable;
    i = 0;
    for (; i < 0x1B; i++, entry += 8) {
        if (stricmp(styleName, *(const char **)(entry + 4)) == 0)
            return *(int *)(styleNameTable + i * 8);
    }
    return 0x1A;
}

__declspec(section ".sdata") extern char lbl_8055B928[];
extern char lbl_80340070[];
extern int sscanf(const char *, const char *, ...);
/**
 * Parse a style color string: a single hex value (lbl_8055B928) wins; otherwise
 * 3 or 4 comma-separated byte values (lbl_80340070) pack as R,G,B(,A) with a
 * 0xFF alpha; anything else yields the magenta 0xFFFF00FF default.
 */
int parseStyleColor(char *colorText) {
    extern int __rlwimi(int, int, int, int, int);
    volatile int sp18;
    int sp14;
    int sp10;
    int spC;
    int sp8;
    int result;
    int high;
    unsigned low;
    int temp;

    if (sscanf(colorText, lbl_8055B928, (int *)&sp18) == 1)
        return sp18;

    result = sscanf(colorText, lbl_80340070, &sp14, &sp10, &spC, &sp8);
    if (result == 3) {
        low = (unsigned)((sp10 & 0xFF) << 8);
        temp = (sp14 & 0xFF) << 16;
        high = temp;
        low = (unsigned)__rlwimi((int)low, spC, 0, 24, 31);
        high |= 0xFF000000;
        result = (int)(low | (unsigned)high);
        sp18 = result;
        return result;
    }
    if (result == 4) {
        result = ((sp14 & 0xFF) << 24) | ((sp10 & 0xFF) << 16) |
                 ((spC & 0xFF) << 8) | (sp8 & 0xFF);
    } else {
        result = 0xFFFF00FF;
    }
    sp18 = result;
    return result;
}

__declspec(section ".sdata") extern char textEffectNormal[];
__declspec(section ".sdata") extern char lbl_8055B938[];
__declspec(section ".sdata") extern char lbl_8055B940[];
__declspec(section ".sdata") extern char lbl_8055B948[];
__declspec(section ".sdata") extern char lbl_8055B950[];
extern char lbl_8033FBE8[], textEffectNormal[], lbl_8055B938[], lbl_8055B940[], lbl_8055B948[], lbl_8055B950[];
#pragma cplusplus on
void readTextEffectProps(int *out, void *node) {
    /* Read a text-effect descriptor from config node `node` into out[0..6]:
     * four ARGB colors, an effect-type enum, and an x/y offset pair. */
    class Xml {
    public:
        virtual void v0();
        virtual int has(const char *);
        virtual void v2();
        virtual char *get(const char *);
    };
    #define EffectPulse   lbl_8055B938
    #define EffectShadow  lbl_8055B940
    #define OffsetProp    lbl_8055B948
    #define OffsetFmt     lbl_8055B950
    register const char *strBase = lbl_8033FBE8;
    register char *value;
    Xml *xml = (Xml *)node;
    if (!node)
        return;
    if (xml->has(strBase + 0x498))
        out[0] = parseStyleColor(xml->get(strBase + 0x498));
    if (xml->has(strBase + 0x4A4))
        out[1] = parseStyleColor(xml->get(strBase + 0x4A4));
    if (xml->has(strBase + 0x4BC))
        out[2] = parseStyleColor(xml->get(strBase + 0x4BC));
    if (xml->has(strBase + 0x4C8))
        out[3] = parseStyleColor(xml->get(strBase + 0x4C8));
    if (xml->has(strBase + 0x4E0)) {
        value = xml->get(strBase + 0x4E0);
        if (stricmp(value, textEffectNormal) == 0)
            out[4] = 0;
        else if (stricmp(value, EffectPulse) == 0)
            out[4] = 4;
        else if (stricmp(value, EffectShadow) == 0)
            out[4] = 2;
        else if (stricmp(value, strBase + 0x4EC) == 0)
            out[4] = 1;
        else if (stricmp(value, strBase + 0x4F8) == 0)
            out[4] = 5;
        else if (stricmp(value, strBase + 0x504) == 0)
            out[4] = 6;
        else
            out[4] = parseStyleColor(value);
    }
    if (xml->has(OffsetProp))
        sscanf(xml->get(OffsetProp), OffsetFmt, &out[5], &out[6]);
}
#pragma cplusplus off
