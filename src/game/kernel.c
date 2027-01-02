// kernel.cpp — engine kernel: stack check, PlatExitProcess, video/canvas init.
// Recovered TU window 0x802E1728..0x802E3028 (see docs/attribution_analysis.md):
// assert string "kernel.cpp". Static-init thunk registerStaticDtorRecord8055FEF0 (+ .ctors slot
// 0x802ED5E8) remains in auto/text_802E3020_.c pending a promotion pass.

typedef struct { char data[0x20]; } GXTexObj;
extern void GXInitTexObj(GXTexObj *, void *, unsigned short, unsigned short, int, int, int, int);
extern void GXInitTexObjLOD(GXTexObj *, int, int, int, int, int, float, float, float);
extern float lbl_805650F0;
#include <revolution/GX/GXVert.h>
extern int sStackGuardInfo[];
extern void DCStoreRange(void *, int);
extern void DCFlushRange(void *, int);
extern char sStackOverrunMsg[];
extern char sStackUsageFormat[];
extern void Abend_Panic(const char *, ...);
extern void Abend_Log(const char *, ...);
extern char lbl_8034CEE4[];
extern int sResetCallbacks[];
extern int sResetCallbackNames[];
extern int sResetCallbackCount;
extern int kernelBootTicks;
extern unsigned int lbl_8055FEFC;
extern unsigned long long __div2i(unsigned long long, unsigned long long);
typedef unsigned long long u64;
extern u64 KERNEL_GetTimeUs(void);
extern u64 OSGetTime(void);
/* The Revolution OS calendar (OSCalendarTime) OSTicksToCalendarTime() fills;
 * months count from 0 and the microsecond field is not read here. */
struct OSTimeCalendar {
    int sec;
    int min;
    int hour;
    int mday;
    int month;
    int year;
    int wday;
    int yday;
    int msec;
};
extern void OSTicksToCalendarTime(u64, struct OSTimeCalendar *);
/* Free the 32-byte-aligned texture-buffer handle stored at +0x178 of the image bank, then clear the field. */
/* Frees the 32-byte-aligned texture-buffer handle cached at +0x178 of the image bank, then clears the field. */ void freeStoredBufferHandle(void *imageBank) {
    int bufferHandle = *(int *)((char *)imageBank + 0x178);
    if (bufferHandle != 0) {
        axfxFreeBlock(bufferHandle);
        *(int *)((char *)imageBank + 0x178) = 0;
    }
}

#pragma scheduling invalid_target
#pragma dont_inline on
/* Round up to the next power of two: 1 << bit_length(value), i.e. 1 for 0 and
 * the smallest power of two strictly greater than value otherwise. Used by
 * lookupTextureWidth to size textures to a power-of-two width. */
/* Round value up to the next power of two: 1 << bit_length(value), so 0 gives 1 and any other value gives the smallest power of two strictly greater than it. Used by lookupTextureWidth to size textures to a power-of-two width. */ unsigned int roundUpPow2(unsigned int value) {
    return 1U << (32 - __cntlzw(value));
}
#pragma scheduling invalid_target
/* Fill a 4-row IA8 lookup texture: each row is a diagonal gradient of
 * (x, y) bytes biased by 0x80, with rowStride entries per row. */
void buildIA8LookupRows(void *dest, unsigned int size, int rowStride) {
    #pragma opt_strength_reduction off
    int xOffset;
    int rowOffset;
    unsigned char *out;
    register unsigned int count = size >> 3;
    register int x = 0;
    register int y = 0;
    int i;
    register int row;

    for (row = 0; row < 4; row++) {
        rowOffset = row * rowStride;
        for (i = 0; i < count; i++) {
            xOffset = x - i;
            out = (unsigned char *)dest + (i + rowOffset) * 2;
            out[0] = (unsigned char)(xOffset + 0x80);
            out[1] = (unsigned char)((y - row) + 0x80);
            y++;
            if (y == 4) {
                y = 0;
                x++;
            }
        }
    }
}
#pragma push
#pragma scheduling on
#pragma optimization_level 4
#pragma optimize_for_size on
#pragma use_lmw_stmw off
#pragma dont_inline on
/* Tile 4-row groups of a linear buffer into dst: each 32-byte dst block gathers 2 words per
 * pixel-pair from each of 4 source rows spaced count*stride bytes apart (row stride = total).
 * buildIA8LookupTexture calls it with stride=2 to expand the linear IA8 lookup buffer into the
 * image bank's tiled layout. outerBytes>>2 gives the number of 4-row groups. */
int interleave4Rows(void *dst, void *src, int count, int outerBytes, int stride)
{
  register unsigned int row;
  register unsigned int outer;
  register unsigned int dstOffset;
  register unsigned int outerCount;
  register unsigned int innerCount;
  register unsigned int total3;
  register unsigned int total2;
  register unsigned int total;
  total = (unsigned int)count * (unsigned int)stride;
  outerCount = (unsigned int)outerBytes >> 2;
  innerCount = total >> 3;
  total2 = total << 1;
  total3 = (total << 2) - total;
  dstOffset = 0;
  outer = 0;
  row = 0;
  for (; outer < outerCount; outer++)
  {
    unsigned int srcOffset = row * total;
    unsigned int i;
    for (i = 0; i < innerCount; i++)
    {
      unsigned int *s = (unsigned int *)((char *)src + srcOffset);
      unsigned int *d = (unsigned int *)((char *)dst + dstOffset);
      unsigned int temp;
      temp = s[0];
      d[0] = temp;
      d[1] = s[1];
      d[2] = *(unsigned int *)((char *)s + total);
      d[3] = *(unsigned int *)((char *)s + total + 4);
      d[4] = *(unsigned int *)((char *)s + total2);
      d[5] = *(unsigned int *)((char *)s + total2 + 4);
      d[6] = *(unsigned int *)((char *)s + total3);
      d[7] = *(unsigned int *)((char *)s + total3 + 4);
      srcOffset += 8;
      dstOffset += 0x20;
    }
    row += 4;
  }
}
#pragma pop
/* Initialize a GX texture object with nearest filtering, the same wrap mode on
 * both axes, no mipmaps, and all LOD/bias values zeroed. */
int initGXTexObj(int width, int height, int texFmt, int wrapST, void *texObj, int image) {
    GXInitTexObj((GXTexObj *)texObj, (void *)image, (unsigned short)width, (unsigned short)height,
                 texFmt, wrapST, wrapST, 0);
    GXInitTexObjLOD((GXTexObj *)texObj, 0, 0, 0, 0, 0,
                    lbl_805650F0, lbl_805650F0, lbl_805650F0);
    return 1;
}
#pragma scheduling on
/* Round size up to the next multiple of 128 (128-byte texture/cache-line alignment). */
/* Round a byte count up to the next 128-byte boundary (cache-line/texture alignment). */ int align128(int size) { return (size + 0x7F) & 0xFFFFFF80; }

/* Compute the power-of-two width (pixels) of an IA8 lookup texture from its size: size/8 rounded up to a multiple of 4, then up to a power of two. */ unsigned int lookupTextureWidth(unsigned int size) {
    /* Return a power-of-two texture width: size/8 rounded up to a multiple of 4,
     * then raised to the next power of two by roundUpPow2 when needed. */
    unsigned int width = ((size >> 3) + 3) & ~3;
    if ((width & (width - 1)) != 0)
        return roundUpPow2(width);
    return width;
}

#pragma use_lmw_stmw off
/* Build a 4-row IA8 lookup texture from `size`: pick a power-of-two width, fill
 * a linear IA8 buffer, tile it into imagePtr, flush the cache, initialize texObj
 * and return the texture's 128-byte-aligned byte size.  The chosen width and the
 * fixed height of 4 are written through outWidth/outHeight. */
int buildIA8LookupTexture(int imagePtr, void *texObj, void *outWidth, void *outHeight, unsigned int size) {
    /* Build a 4-row IA8 lookup texture from size and report its power-of-two width. */
    unsigned char linearBuf[0x800];
    int width;
    int alignedBytes;

    width = lookupTextureWidth(size);
    *(int *)outWidth = width;
    *(int *)outHeight = 4;
    alignedBytes = align128(width << 3);
    buildIA8LookupRows(linearBuf, size, width);
    interleave4Rows((void *)imagePtr, linearBuf, width, 4, 2);
    DCFlushRange((void *)imagePtr, alignedBytes);
    initGXTexObj(width, 4, 3, 1, texObj, imagePtr);
    return alignedBytes;
}
#pragma use_lmw_stmw reset
/* Build the image bank's two IA8 lookup textures into consecutive image regions, recording each texture object and its width/height at fixed offsets in obj. */
void buildLookupTextures(void *obj, int imageBase) {
    int firstTexBytes;
    firstTexBytes = buildIA8LookupTexture(imageBase, (char *)obj + 0x190, (char *)obj + 0x180, (char *)obj + 0x184, *(int *)((char *)obj + 0x104));
    buildIA8LookupTexture(imageBase + firstTexBytes, (char *)obj + 0x1b0, (char *)obj + 0x188, (char *)obj + 0x18c, *(int *)((char *)obj + 0x10c));
}

extern int align128(int);
extern unsigned int lookupTextureWidth(unsigned int);
#pragma optimization_level 2
#pragma use_lmw_stmw off
#pragma dont_inline on
/* Compute 128-byte-aligned width/height/byte-span layout values for one image bank slot, returned through the output pointers. */ /* Compute 128-byte-aligned width, height and byte-span layout values for a texture/image descriptor, returning them through the output pointers. */ void calcImageBankSlotLayout(void *desc, int *outCombinedWidth, int *outCombinedPlusHeight, int *outAlignedWidthA, int *outCombinedPlusDoubleHeight, int *outTotalAlignedBytes, int *outWidthFactorMask, int *outHeightFactor, int unused) {
    int alignedWidthA, alignedWidthB, alignedHeight, alignedDimC;
    int baseWidth, baseHeight;
    int widthFactorA, widthFactorB, heightFactor;
    int combinedWidth, totalAlignedBytes;
    widthFactorA = *(int *)((char *)desc + 0x18) ? *(int *)((char *)desc + 4) : 0;
    widthFactorB = *(int *)((char *)desc + 0x3C) ? *(int *)((char *)desc + 4) : 0;
    heightFactor = *(int *)((char *)desc + 0x24) ? *(int *)((char *)desc + 0xC) : 0;
    baseWidth = *(int *)((char *)desc + 8);
    baseHeight = *(int *)((char *)desc + 0x10);
    alignedWidthA = align128(widthFactorA * baseWidth);
    alignedWidthB = align128(widthFactorB * baseWidth);
    alignedHeight = align128(heightFactor * baseHeight);
    alignedDimC = align128(lookupTextureWidth(*(int *)((char *)desc + 0xC)) << 3);
    totalAlignedBytes = align128(lookupTextureWidth(*(int *)((char *)desc + 4)) << 3);
    totalAlignedBytes += alignedDimC;
    *outTotalAlignedBytes = totalAlignedBytes;
    combinedWidth = alignedWidthA + alignedWidthB;
    *outAlignedWidthA = alignedWidthA;
    *outCombinedWidth = combinedWidth;
    *outCombinedPlusHeight = alignedHeight + combinedWidth;
    *outCombinedPlusDoubleHeight = combinedWidth + (alignedHeight << 1);
    *outWidthFactorMask = widthFactorA | widthFactorB;
    *outHeightFactor = heightFactor;
}
#pragma use_lmw_stmw reset
#pragma optimization_level reset
#pragma push
#pragma scheduling invalid_target
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_common_subs off
/* Builds an image bank's textures in one aligned buffer, creating a GXTexObj per used image plus the lookup textures, and freeing the buffer on failure. */ int buildImageBankTextures(void *obj, int unused) {
    /* Build an image bank's textures: ask calcImageBankSlotLayout how the four images of one
     * slot lay out, allocate the whole run of slots as one handle, then make a
     * GX texture object for every image a slot uses and record where its data
     * went.  Free the handle again if anything fails. */
    typedef void (*Calc)(void *, int *, int *, int *, int *, int *, int *, int *);
    int combinedWidth, combinedPlusHeight, alignedWidthA, rowBytes, totalBytes, widthA, widthB;
    int bufferHandle;
    char *slot;
    char *texObjs;
    unsigned char *image;
    int i;
    (void)unused;
    ((Calc)calcImageBankSlotLayout)((char *)obj + 0x100, &combinedWidth, &combinedPlusHeight, &alignedWidthA, &rowBytes, &totalBytes, &widthA, &widthB);
    /* one rowBytes-aligned row of image data per slot, plus the alignment slack */
    bufferHandle = axfxAllocBlock(totalBytes + rowBytes * *(int *)((char *)obj + 0x100) + 0x7F, rowBytes);
    if (bufferHandle == 0) goto fail;
    *(int *)((char *)obj + 0x178) = bufferHandle;
    image = (unsigned char *)(((unsigned int)bufferHandle + 0x7F) & ~0x7F);
    slot = (char *)obj;    /* the slot's own record starts at +0x118 */
    texObjs = (char *)obj; /* and its four GXTexObj at +0x00 */
    for (i = 0; i < *(int *)((char *)obj + 0x100); i++, image += rowBytes, slot += 0x30, texObjs += 0x80) {
        if (*(int *)(slot + 0x118) != 0) {           /* first image */
            *(int *)(slot + 0x11C) = (int)image;     /* where its data went */
            *(int *)(slot + 0x120) = widthA;         /* and its width */
            if (!initGXTexObj(widthA, *(int *)((char *)obj + 0x108), 1, 0, texObjs, (int)image)) goto fail;
        }
        if (*(int *)(slot + 0x124) != 0) {           /* second, at combinedWidth */
            *(int *)(slot + 0x128) = (int)image + combinedWidth;
            *(int *)(slot + 0x12C) = widthB;
            if (!initGXTexObj(widthB, *(int *)((char *)obj + 0x110), 1, 0, texObjs + 0x20, (int)image + combinedWidth)) goto fail;
        }
        if (*(int *)(slot + 0x130) != 0) {           /* third, at combinedPlusHeight */
            *(int *)(slot + 0x134) = (int)image + combinedPlusHeight;
            *(int *)(slot + 0x138) = widthB;
            if (!initGXTexObj(widthB, *(int *)((char *)obj + 0x110), 1, 0, texObjs + 0x40, (int)image + combinedPlusHeight)) goto fail;
        }
        if (*(int *)(slot + 0x13C) != 0) {           /* fourth, at alignedWidthA */
            *(int *)(slot + 0x140) = (int)image + alignedWidthA;
            *(int *)(slot + 0x144) = widthA;
            if (!initGXTexObj(widthA, *(int *)((char *)obj + 0x108), 1, 0, texObjs + 0x60, (int)image + alignedWidthA)) goto fail;
        }
    }
    *(int *)((char *)obj + 0x17C) = rowBytes;
    buildLookupTextures(obj, (int)image);                    /* the two lookup textures after the slots */
    return 1;
fail:
    freeStoredBufferHandle(obj);
    return 0;
}
#pragma pop

#pragma processor 750
#pragma use_lmw_stmw off
#pragma optimization_level 4
/* Draws the current Bink movie frame as one GX textured quad: configures a
 * 4-stage TEV/IndTex pipeline over the movie's texture objects, streams four
 * vertices (position16 + alpha color + UV floats) straight to the FIFO, and
 * rescales the movie's texture matrices by its frame size. `movie` is the Bink
 * movie/ring object; frameWidth/frameHeight its pixel size; x0/y0 the top-left
 * corner; scaleX/scaleY the per-axis size factors; globalAlpha the 0..1 opacity
 * clamped to a byte for the vertex colors. */
void drawBinkMovieQuad(void *movie, unsigned int frameWidth, unsigned int frameHeight, float x0, float y0, float scaleX, float scaleY, float globalAlpha) {
    extern float alphaClampMax, alphaClampMin, alphaBias, alphaScale;
    extern int sIndTexMatrix[];
    extern float sIdentityTexMatrix[], sTexMatrix0[], sTexMatrix1[];
    extern unsigned short tevColor0, tevColor1, tevColor2, tevColor3;
    extern unsigned char kColor0_0, kColor0_1, kColor0_2, kColor0_3;
    extern unsigned char kColor1_0, kColor1_1, kColor1_2, kColor1_3;
    extern unsigned char kColor2_0, kColor2_1, kColor2_2, kColor2_3;
    extern void GXSetVtxAttrFmt(int, int, int, int, int);
    extern void GXClearVtxDesc(void);
    extern void GXLoadTexObj(void *, int);
    extern void GXSetVtxDesc(int, int);
    extern void GXSetNumChans(int);
    extern void GXSetNumTexGens(int);
    extern void GXSetNumTevStages(int);
    extern void GXSetNumIndStages(int);
    extern void GXSetIndTexOrder(int, int, int);
    extern void GXSetBlendMode(int, int, int, int);
    extern void GXSetTevIndirect(int, int, int, int, int, int, int, int, int, int);
    extern void GXSetTevOrder(int, int, int, int);
    extern void GXSetTevColorIn(int, int, int, int, int);
    extern void GXSetTevColorOp(int, int, int, int, int, int);
    extern void GXSetTevAlphaIn(int, int, int, int, int);
    extern void GXSetTevAlphaOp(int, int, int, int, int, int);
    extern void GXSetTevKColorSel(int, int);
    extern void GXSetTevKAlphaSel(int, int);
    extern void GXSetTevSwapMode(int, int, int);
    extern void GXSetTevColorS10(int, unsigned short *, unsigned short, unsigned short, unsigned short);
    extern void GXSetTevKColor(int, unsigned char *, unsigned char, unsigned char, unsigned char);
    extern void GXSetTevSwapModeTable(int, int, int, int, int);
    extern void GXSetIndTexMtx(int, int *, int);
    extern void GXSetTexCoordGen2(int, int, int, int, int, int);
    extern void GXLoadTexMtxImm(float *, int, int);
    extern void GXBegin(int, int, int);
    unsigned long hasExtraTex;
    register unsigned char alphaByte;
    short xLeft, yTop, xRight, yBottom;
    float s0, t0, s1, t1;

    if (globalAlpha >= alphaClampMax) alphaByte = 0xFF;
    else if (globalAlpha <= alphaClampMin) alphaByte = 0;
    else alphaByte = (unsigned char)(alphaBias + alphaScale * globalAlpha);
    switch (*(int *)((char *)movie + 0x140)) {  /* +0x140: extra overlay-texture layer flag; 0 = none */
    default: hasExtraTex = 1; break;
    case 0: hasExtraTex = 0; break;
    }
    /* mark the current video-ring slot's buffer flag (+0x1D0) used: its decoded payload is live */
    *(int *)((char *)movie + *(int *)((char *)movie + 0x114) * 4 + 0x1D0) = 1;  /* +0x114: current slot index */
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xE, 1, 4, 0);
    GXClearVtxDesc();
    GXLoadTexObj((char *)movie + (*(int *)((char *)movie + 0x114) << 7), 0);
    GXLoadTexObj((char *)movie + 0x190, 1);
    GXLoadTexObj((char *)movie + 0x1B0, 2);
    GXLoadTexObj((char *)movie + (*(int *)((char *)movie + 0x114) << 7) + 0x20, 3);
    GXLoadTexObj((char *)movie + (*(int *)((char *)movie + 0x114) << 7) + 0x40, 4);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxDesc(0xE, 1);
    if (hasExtraTex) GXLoadTexObj((char *)movie + (*(int *)((char *)movie + 0x114) << 7) + 0x60, 5);
    GXSetNumChans(1);
    GXSetNumTexGens(4);
    GXSetNumTevStages(4);
    GXSetNumIndStages(3);
    GXSetIndTexOrder(0, 1, 1);
    GXSetIndTexOrder(1, 2, 2);
    if (hasExtraTex) {
        GXSetBlendMode(1, 4, 5, 0);
    } else if (alphaByte != 0xFF) {
        GXSetBlendMode(1, 4, 5, 0);
    } else {
        GXSetBlendMode(1, 1, 0, 0);
    }
    GXSetTevIndirect(0, 1, 0, 7, 1, 0, 0, 0, 0, 0);
    GXSetTevOrder(0, 0, 4, 0xFF);
    GXSetTevColorIn(0, 0xF, 8, 0xE, 2);
    GXSetTevColorOp(0, 0, 0, 0, 0, 0);
    GXSetTevAlphaIn(0, 7, 4, 6, 1);
    GXSetTevAlphaOp(0, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(0, 0xC);
    GXSetTevKAlphaSel(0, 0x1C);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevIndirect(1, 1, 0, 7, 1, 0, 0, 0, 0, 0);
    GXSetTevOrder(1, 0, 3, 0xFF);
    GXSetTevColorIn(1, 0xF, 8, 0xE, 0);
    GXSetTevColorOp(1, 0, 0, 1, 0, 0);
    GXSetTevAlphaIn(1, 7, 4, 6, 0);
    GXSetTevAlphaOp(1, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(1, 0xD);
    GXSetTevKAlphaSel(1, 0x1D);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevIndirect(2, 0, 0, 7, 1, 0, 0, 0, 0, 0);
    GXSetTevOrder(2, 3, 0, 0xFF);
    GXSetTevColorIn(2, 0xF, 8, 0xC, 0);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(2, 4, 7, 7, 0);
    GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(2, 0, 0);
    if (hasExtraTex) {
        GXSetTevIndirect(3, 0, 0, 7, 1, 0, 0, 0, 0, 0);
        GXSetTevOrder(3, 3, 5, 4);
        GXSetTevColorIn(3, 1, 0, 0xE, 0xF);
        GXSetTevColorOp(3, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(3, 7, 4, 5, 7);
        GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
        GXSetTevSwapMode(3, 0, 0);
        GXSetTevKColorSel(3, 0xE);
    } else {
        GXSetTevOrder(3, 0xFF, 0xFF, 4);
        GXSetTevColorIn(3, 1, 0, 0xE, 0xF);
        GXSetTevColorOp(3, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(3, 7, 6, 5, 7);
        GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
        GXSetTevSwapMode(3, 0, 0);
        GXSetTevKColorSel(3, 0xE);
    }
    {
        unsigned short c[4];
        c[0] = tevColor0;
        c[1] = tevColor1;
        c[2] = tevColor2;
        c[3] = tevColor3;
        GXSetTevColorS10(1, c, tevColor2, tevColor1, tevColor0);
    }
    {
        unsigned char c[4];
        c[0] = kColor0_0;
        c[1] = kColor0_1;
        c[2] = kColor0_2;
        c[3] = kColor0_3;
        GXSetTevKColor(0, c, kColor0_2, kColor0_1, kColor0_0);
    }
    {
        unsigned char c[4];
        c[0] = kColor1_0;
        c[1] = kColor1_1;
        c[2] = kColor1_2;
        c[3] = kColor1_3;
        GXSetTevKColor(1, c, kColor1_2, kColor1_1, kColor1_0);
    }
    {
        unsigned char c[4];
        c[0] = kColor2_0;
        c[1] = kColor2_1;
        c[2] = kColor2_2;
        c[3] = kColor2_3;
        GXSetTevKColor(2, c, kColor2_2, kColor2_1, kColor2_0);
    }
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetIndTexMtx(1, sIndTexMatrix, 4);
    s0 = (float)(*(unsigned int *)((char *)movie + 0x104) >> 3) / (float)*(unsigned int *)((char *)movie + 0x180);
    t0 = (float)*(unsigned int *)((char *)movie + 0x108) / (float)*(unsigned int *)((char *)movie + 0x184);
    s1 = (float)(*(unsigned int *)((char *)movie + 0x10C) >> 3) / (float)*(unsigned int *)((char *)movie + 0x188);
    t1 = (float)*(unsigned int *)((char *)movie + 0x110) / (float)*(unsigned int *)((char *)movie + 0x18C);
    sTexMatrix0[0] = s0;
    sTexMatrix0[5] = t0;
    sTexMatrix1[0] = s1;
    sTexMatrix1[5] = t1;
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7D);
    GXSetTexCoordGen2(2, 1, 4, 0x24, 0, 0x7D);
    GXSetTexCoordGen2(3, 1, 5, 0x27, 0, 0x7D);
    GXLoadTexMtxImm(sIdentityTexMatrix, 0x1E, 1);
    GXLoadTexMtxImm(sTexMatrix0, 0x21, 1);
    GXLoadTexMtxImm(sTexMatrix1, 0x24, 1);
    GXLoadTexMtxImm(sIdentityTexMatrix, 0x27, 1);
    GXBegin(0x80, 0, 4);
    xLeft = x0;
    yTop = y0;
    xRight = (short)(xLeft + (int)((float)frameWidth * scaleX));
    yBottom = (short)(yTop + (int)((float)frameHeight * scaleY));
    *(volatile short *)0xCC008000 = xLeft;
    *(volatile short *)0xCC008000 = yTop;
    *(volatile short *)0xCC008000 = 0;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile float *)0xCC008000 = 0.0f;
    *(volatile float *)0xCC008000 = 0.0f;
    *(volatile float *)0xCC008000 = 0.0f;
    *(volatile float *)0xCC008000 = 0.0f;
    *(volatile short *)0xCC008000 = xRight;
    *(volatile short *)0xCC008000 = yTop;
    *(volatile short *)0xCC008000 = 0;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile float *)0xCC008000 = 1.0f;
    *(volatile float *)0xCC008000 = 0.0f;
    *(volatile float *)0xCC008000 = 1.0f;
    *(volatile float *)0xCC008000 = 0.0f;
    *(volatile short *)0xCC008000 = xRight;
    *(volatile short *)0xCC008000 = yBottom;
    *(volatile short *)0xCC008000 = 0;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile float *)0xCC008000 = 1.0f;
    *(volatile float *)0xCC008000 = 1.0f;
    *(volatile float *)0xCC008000 = 1.0f;
    *(volatile float *)0xCC008000 = 1.0f;
    *(volatile short *)0xCC008000 = xLeft;
    *(volatile short *)0xCC008000 = yBottom;
    *(volatile short *)0xCC008000 = 0;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile unsigned char *)0xCC008000 = alphaByte;
    *(volatile float *)0xCC008000 = 0.0f;
    *(volatile float *)0xCC008000 = 1.0f;
    *(volatile float *)0xCC008000 = 0.0f;
    *(volatile float *)0xCC008000 = 1.0f;
}
void videoRingFlushSlot(void *ring) {
    /* Write back the current video-ring slot's decoded payload so the GPU can read it: slot index at +0x114, slots at +0x11C (stride 0x30), byte count at +0x17C. */
    DCStoreRange(*(void **)((char *)ring + *(int *)((char *)ring + 0x114) * 0x30 + 0x11C),
                 *(int *)((char *)ring + 0x17C));
}

#pragma dont_inline reset
/* Advances the Bink movie ring's current slot index (+0x114), wrapping at the slot count (+0x100), and clears the buffer flag (+0x1D0) of the new current slot. Called each frame by BinkMovie_Update. */
void advanceVideoRing(void *ring) {
#define currentIndex ((int *)((char *)ring + 0x114))
#define slotCount ((int *)((char *)ring + 0x100))
#define slotFlag(index) (*(int *)((char *)ring + 0x1D0 + (index) * 4))
    int index = *currentIndex + 1;
    if (index >= *slotCount)
        index = 0;
    if (slotFlag(index))
        slotFlag(index) = 0;
#undef currentIndex
#undef slotCount
#undef slotFlag
}

#pragma push
#pragma opt_schedule off
/* Paints the 0x7400-byte stack region below this frame with 0x53FFEEDD and stores the painted top and bottom in sStackGuardInfo, so an abend dump can tell how deep the stack grew; logs the requested size in KB and the top address. */ void fillStackGuardRegion(void) {
    extern char sStackCheckLogStr[];
    int paintTop[2];
    int **guardInfo = (int **)sStackGuardInfo;
    int stackSize;
    register int wordCount;
    register int wordIndex;

    sStackGuardInfo[0] = 0x7400;
    guardInfo[1] = paintTop;
    stackSize = sStackGuardInfo[0];
    Abend_Log(sStackCheckLogStr, stackSize / 1024, paintTop);
    wordCount = sStackGuardInfo[0] / 4;
    for (wordIndex = 0; wordIndex < wordCount; wordIndex++) {
        (*(int **)&sStackGuardInfo[1])[-wordIndex] = 0x53FFEEDD;
    }
    *(int **)((char *)sStackGuardInfo + 8) =
        (int *)((char *)(*(int **)((char *)sStackGuardInfo + 4)) +
                (-(wordCount - 1) * 4));
}
/* At shutdown, scan stack-guard words from deepest to shallowest and report
 * measured stack usage at the first guard word whose magic value was overwritten. */
void KERNEL_ReportStackUsage(void) {
    int stackSizeBytes = *(int *)sStackGuardInfo;
    int *guardTop = *(int **)((char *)sStackGuardInfo + 4);
    int wordIndex;
    int guardWordCount = stackSizeBytes / 4;
    for (wordIndex = guardWordCount - 1; wordIndex >= 0; --wordIndex) {
        if (guardTop[-wordIndex] != 0x53ffeedd) {
            Abend_Log(sStackUsageFormat, (wordIndex * 4) / 1024, stackSizeBytes / 1024);
            return;
        }
    }
}

/* Abort with "STACK OVERRUN!" if the configured stack-guard magic word (0x53FFEEDD) has been overwritten. */
void checkStackGuard(void) {
    /* Deepest configured guard word (set up by the KERNEL_Init guard writer). */
    int **guard = (int **)((char *)sStackGuardInfo + 8);
    if (*guard == 0)
        return;
    if (**guard == 0x53ffeedd)
        return;
    Abend_Panic(sStackOverrunMsg);
}

/* Empty placeholder in the kernel startup sequence (KERNEL_Init): the paired
 * subsystem needs no initialization in this build. Its shutdown counterpart is
 * kernelNoopShutdownHook. */
/* Empty init hook in KERNEL_Init; the paired subsystem needs no init in this build (shutdown counterpart kernelNoopShutdownHook). */ void kernelNoopInitHook(void) {}

/* Empty shutdown hook in KERNEL_Shutdown; the paired subsystem needs no teardown in this build (startup counterpart kernelNoopInitHook). */
/* Empty shutdown hook in KERNEL_Shutdown; the paired subsystem needs no teardown in this build (startup counterpart kernelNoopInitHook). */ void kernelNoopShutdownHook(void) {}

extern void OSInit(void);
extern void LCEnable(void);
extern void initializeVI(void);
extern void postLCEnableInitHook(void);
extern void InitFileSubsystem(void);
extern void initAXDmaBuffer(void);
extern void Abend_InitLog(void);
extern void kernelNoopInitHook(void);
extern void initHeapManager(int);
extern void ConfigReadSystemSettings(void);
extern void StreamBegin(void);
extern void InitKeyHistorySubsystem(void);
extern void initBgTasks(void);
extern void initNandSaveSubsystem(void);
extern void profilerInit(void);
extern void initPadSystem(void);
extern void Spu_Init(void);
extern void initStrmBank(void);
extern void initMp3Music(void);
extern void initGraphicsSubsystem(void);
extern void initHomeButtonChannel2(void);
extern void KERNEL_ReadStartupCalendar(void *);
extern void fillStackGuardRegion(void);
extern void addBgCallback(void *, void *);
extern char lbl_8034CCE0[];

/* The halfword-packed calendar KERNEL_ReadStartupCalendar writes (struct OSTimeCalendar above
 * compressed into the 0x18 bytes the start-up log prints from). */
struct StartupCalendar {
    unsigned short year;     /* 0x00 */
    unsigned short month;    /* 0x02, 1-12 */
    unsigned short day;      /* 0x04 */
    unsigned short hour;     /* 0x06 */
    unsigned short minute;   /* 0x08 */
    unsigned short second;   /* 0x0A */
    int msec;                /* 0x0C */
    int weekDay;             /* 0x10 */
    unsigned short pad14[2]; /* 0x14 */
};

/* The strings of this file's block at lbl_8034CCE0 that start-up logs with. */
#define KERNEL_DATE_FORMAT (base + 0x78) /* "date: %d/%d/%d (%d)" */
#define KERNEL_TIME_FORMAT (base + 0x8C) /* "time: %d:%02d:%02d" */
#define KERNEL_STACK_CHECK_NAME (base + 0xA0) /* "check_stack" */

#pragma scheduling on
/* Start-up: bring up the OS and every engine subsystem in order, log the date and time
 * the game started, then arm the stack watermark check - fillStackGuardRegion fills the guard
 * area with 0x53FFEEDD and checkStackGuard, registered under the name "check_stack",
 * reports "STACK OVERRUN!" once that marker is gone.  Returning 1 is main()'s cue to
 * run the matching shutdown (KERNEL_Shutdown) and panic. */
int KERNEL_Init(void) {
    /* Bring up the OS and all engine subsystems in order, log the console's
     * start date/time, arm the stack guard, and return 1 so main() runs the
     * matching shutdown. */
    struct StartupCalendar startTime;
    char * const base = lbl_8034CCE0;
    OSInit();
    initializeVI();
    LCEnable();
    postLCEnableInitHook();
    InitFileSubsystem();
    initAXDmaBuffer();
    Abend_InitLog();
    kernelNoopInitHook();
    initHeapManager(0x02000000);
    ConfigReadSystemSettings();
    StreamBegin();
    InitKeyHistorySubsystem();
    initBgTasks();
    initNandSaveSubsystem();
    profilerInit();
    initPadSystem();
    Spu_Init();
    initStrmBank();
    initMp3Music();
    initGraphicsSubsystem();
    initHomeButtonChannel2();
    KERNEL_ReadStartupCalendar(&startTime);
    Abend_Log(KERNEL_DATE_FORMAT, startTime.month, startTime.day, startTime.year, startTime.weekDay);
    Abend_Log(KERNEL_TIME_FORMAT, startTime.hour, startTime.minute, startTime.second);
    fillStackGuardRegion();
    addBgCallback(checkStackGuard, KERNEL_STACK_CHECK_NAME);
    return 1;
}
extern void DCStoreRange(void *, int);
extern void removeBgCallback(void *);
extern void KERNEL_ReportStackUsage(void);
extern void shutdownHomeButtonChannel2(void);
extern void gxShutdown(void);
extern void shutdownMp3Music(void);
extern void destroyStrmBankManager(void);
extern void Spu_Shutdown(void);
extern void shutdownPadInput(void);
extern void Profiler_PrintCountersReport(void);
extern void NandSaveShutdown(void);
extern void reportLeakedBgHooks(void);
extern void resetSavedStatePointer(void);
extern void StreamEnd(void);
extern void ConfigShutdown(void);
extern void shutdownHeapRings(void);
extern void kernelNoopShutdownHook(void);
extern void Abend_CloseLogFile(void);
extern void axDspShutdownStub(void);
extern void File_ShutdownSubsystem(void);
extern void kernelShutdownTeardownNoop(void);
extern void checkStackGuard(void);
extern int scanBootArguments(void *);
extern int KERNEL_Init(void);
extern void AppMain(void);
extern void KERNEL_Shutdown(void);
/* Shut down every engine/kernel subsystem in reverse startup order; unregister the stack-overrun check first. */
void KERNEL_Shutdown(void) {
    removeBgCallback((void *)checkStackGuard); /* unregister stack check callback */
    KERNEL_ReportStackUsage();
    shutdownHomeButtonChannel2();
    gxShutdown();
    shutdownMp3Music();
    destroyStrmBankManager();
    Spu_Shutdown();
    shutdownPadInput();
    Profiler_PrintCountersReport();
    NandSaveShutdown();
    reportLeakedBgHooks();
    resetSavedStatePointer();
    StreamEnd();
    ConfigShutdown();
    shutdownHeapRings();
    kernelNoopShutdownHook();
    Abend_CloseLogFile();
    axDspShutdownStub();
    File_ShutdownSubsystem();
    kernelShutdownTeardownNoop();
}
extern void OSPanic(const char *, int, const char *, ...);
extern char lbl_8034CD8C[];
__declspec(section ".sdata") extern char lbl_8055D174[];
int main(void) {
    int bootArgs[0x40] = {0};

    /* Initialize from boot arguments, run the main loop, then shut down; panic if it returns. */
    if (scanBootArguments(bootArgs) != 0) {
        if (KERNEL_Init() != 0) {
            AppMain();
            KERNEL_Shutdown();
        }
    }

    OSPanic(lbl_8034CD8C, 0xD2, lbl_8055D174);
    return 0;
}

#pragma scheduling invalid_target
unsigned int KERNEL_GetTimeMs(void) {
    unsigned long long now;
    unsigned long long diff;
    unsigned int baseHigh;
    unsigned int baseLow;
    unsigned int ticks;
    unsigned int factor;
    now = OSGetTime();
    if ((*(volatile int *)&kernelBootTicks | *(volatile unsigned int *)&lbl_8055FEFC) == 0) {
        *(volatile unsigned int *)&lbl_8055FEFC = (unsigned int)now;
        *(volatile int *)&kernelBootTicks = (unsigned int)(now >> 32);
    }
    baseLow = *(volatile unsigned int *)&lbl_8055FEFC;
    ticks = *(volatile unsigned int *)0x800000F8;
    factor = (ticks >> 2) / 1000;
    baseHigh = *(volatile unsigned int *)&kernelBootTicks;
    diff = now - (((unsigned long long)baseHigh << 32) | baseLow);
    return (unsigned int)__div2i(diff, factor);
}
#pragma scheduling on
extern int kernelBootTicks;
extern unsigned int lbl_8055FEFC;
extern unsigned long long __div2i(unsigned long long, unsigned long long);
#pragma scheduling invalid_target
unsigned long long KERNEL_GetTimeUs(void)
{
  /* Return microseconds elapsed since boot: convert OSGetTime ticks using the
   * bus clock and the boot tick count stored in kernelBootTicks. */
  unsigned long long now = OSGetTime();
  unsigned long long elapsed = now - (*((unsigned long long *) (&kernelBootTicks)));
  unsigned int busClock = (*((volatile unsigned int *) 0x800000F8)) & 0xFFFFFFFF;
  unsigned int scale = (busClock >> 2) / 125000;
  return __div2i(elapsed << 3, scale);
}
#pragma scheduling on
/* Store the console's real date and time (RTC ticks from OSGetTime(), broken
 * out by OSTicksToCalendarTime()) into the halfword-packed calendar struct
 * KERNEL_Init logs "date:" and "time:" from at start-up.  The month is kept
 * 1-12 here, unlike the OS calendar's 0-11. */
/* Read the console RTC and store the current date/time into the halfword-packed startup calendar, converting the month from 0-based to 1-based. */ void KERNEL_ReadStartupCalendar(void *calendarOut) {
    struct OSTimeCalendar calendar;
    struct StartupCalendar *out = (struct StartupCalendar *)calendarOut;

    OSTicksToCalendarTime(OSGetTime(), &calendar);
    out->second = (short)calendar.sec;
    out->minute = (short)calendar.min;
    out->hour = (short)calendar.hour;
    out->day = (short)calendar.mday;
    out->month = (short)(calendar.month + 1);
    out->year = (short)calendar.year;
    out->weekDay = calendar.wday;
    out->msec = calendar.msec;
}
#pragma scheduling invalid_target
/* Busy-wait until the microsecond timer from KERNEL_GetTimeUs shows that
 * `milliseconds` have elapsed, quitting early if the timer jumps backwards. */
void KERNEL_WaitMilliseconds(int milliseconds) {
    /* Busy-wait until KERNEL_GetTimeUs has advanced by milliseconds * 1000 us;
     * also stop if the microsecond counter wraps backwards. */
    long long limitUs = (long long)milliseconds * 1000;
    u64 startUs = KERNEL_GetTimeUs();
    u64 nowUs;
    for (;;) {
        nowUs = KERNEL_GetTimeUs();
        if ((long long)(nowUs - startUs) >= limitUs || (long long)nowUs < (long long)startUs) {
            break;
        }
    }
}
#pragma scheduling on
/* Append a reset callback and the name it logs under to the parallel registration tables. */ void KERNEL_AddResetCallback(int callback, int logName) {
    /* Append a reset callback and its log name to the parallel registration tables. */
    int index = sResetCallbackCount;
    sResetCallbackCount = index + 1;
    sResetCallbacks[index] = callback;
    sResetCallbackNames[index] = logName;
}
/* Reset / power-down.
 * A subsystem that has to wind down before the console leaves the game
 * registers with KERNEL_AddResetCallback(callback, name):
 *   sResetCallbacks[]  the registered callbacks
 *   sResetCallbackNames[]  the name a callback logs under when it cancels a reset
 *   sResetCallbackCount    how many are registered
 * KERNEL_Reset runs the table, then resets. */
typedef int (*ResetCallback)(int request, int mode);

/* First argument handed to a reset callback. */
#define KERNEL_RESET_ASK 0 /* may we reset?  answer 1 to cancel it */
#define KERNEL_RESET_NOTIFY 1 /* the reset is on: save, close, stop */

/* The mode KERNEL_Reset is asked for (the Home Menu hands back its own). */
#define KERNEL_MODE_RESTART 0 /* hot-reset the console */
#define KERNEL_MODE_MENU 1 /* back to the Wii Menu */
#define KERNEL_MODE_STANDBY 2 /* power the console off */

/* WPAD keeps reporting this while the controllers are still powering down. */
#define KERNEL_WPAD_SHUTTING_DOWN 4

/* The strings of this file's block at lbl_8034CCE0 that the reset path logs with. */
#define KERNEL_LOG_RESET_BEGIN (base + 0xB8) /* "resetting system..." */
#define KERNEL_LOG_CANCELLED (base + 0xCC) /* " reset cancelled by %s" */
#define KERNEL_LOG_RESET_OKAY (base + 0xE4) /* "kernel: reset is okay" */
#define KERNEL_LOG_CANCEL_DVD (base + 0xFC) /* "kernel: cancelling DVD..." */
#define KERNEL_LOG_DVD_FAIL (base + 0x118) /* "DVDCancelAll fails" */
#define KERNEL_LOG_RESET_MODE (base + 0x12C) /* "doing reset %d" */
#define KERNEL_LOG_RESTART (base + 0x13C) /* "kernel: doing restart" */
#define KERNEL_LOG_DISC_ERROR (base + 0x154) /* "kernel: restart during disk error (go to menu)" */
#define KERNEL_LOG_POWER_DOWN (base + 0x184) /* "kernel: doing power down" */
#define KERNEL_LOG_WAIT_WPAD (base + 0x1A0) /* "kernel: waiting for WPAD to shut down" */
#define KERNEL_LOG_WPAD_DOWN (base + 0x1C8) /* "kernel: WPAD has shut down" */
#define KERNEL_LOG_MENU (base + 0x1E4) /* "kernel: doing return to menu" */

extern int dvdCancelAll(void); /* DVDCancelAll: non-zero when the cancel failed */
extern int isDvdDriveActive(void); /* the disc/drive error state is set */
extern int isDvdDriveReady(void); /* that state is 1: the reset button, not a bad disc */
extern int wudGetStatusThunk(void); /* WPAD shutdown status */
extern void OSRestartSystem(int); /* OSReset: hot-reset the console */
extern void WPADTeardown(void); /* WPADiClose: start the controllers powering down */
extern void OSReturnToMenu(void);
extern void OSShutdownSystem(void);

#pragma push
#pragma scheduling invalid_target
/* Leave the game and hand the console back, in `mode`: KERNEL_MODE_RESTART
 * hot-resets, KERNEL_MODE_STANDBY powers off and anything else returns to the
 * Wii Menu.  Every subsystem registered a reset callback with KERNEL_AddResetCallback;
 * each is first asked whether the reset may go ahead - the first one to answer
 * 1 cancels the whole thing and is named in the log - and otherwise told, last
 * registered first, that it is happening.  The DVD drive's queued requests are
 * cancelled next, and a restart falls back to the Wii Menu when the disc is
 * misbehaving rather than the reset button having been held. */
/* Leave the game and hand the console back in `mode`: ask every registered reset callback for a veto (first one answering 1 cancels and is logged), notify the rest last-registered-first, cancel queued DVD requests, then restart, power down, or return to the Wii Menu. */ void KERNEL_Reset(int mode) {
    char *base = lbl_8034CCE0;
    ResetCallback *callback;
    ResetCallback *last;
    int i;
    int n;

    /* Ask every subsystem whether the reset may go ahead. */
    Abend_Log(KERNEL_LOG_RESET_BEGIN);
    callback = (ResetCallback *)sResetCallbacks;
    for (i = 0; i < sResetCallbackCount; callback++, i++) {
        if ((*callback)(KERNEL_RESET_ASK, mode) == 1) {
            Abend_Log(KERNEL_LOG_CANCELLED, (const char *)sResetCallbackNames[i]);
            return;
        }
    }
    /* Nobody objected: tell them all, last registered first. */
    Abend_Log(KERNEL_LOG_RESET_OKAY);
    n = sResetCallbackCount - 1;
    last = (ResetCallback *)sResetCallbacks + n;
    for (; n >= 0; last--, n--) {
        (*last)(KERNEL_RESET_NOTIFY, mode);
    }
    Abend_Log(KERNEL_LOG_CANCEL_DVD);
    if (dvdCancelAll()) Abend_Log(KERNEL_LOG_DVD_FAIL);
    Abend_Log(KERNEL_LOG_RESET_MODE, mode);
    if (mode == KERNEL_MODE_RESTART) {
        if (isDvdDriveActive() == 0 || isDvdDriveReady() != 0) {
            Abend_Log(KERNEL_LOG_RESTART);
            OSRestartSystem(0);
        } else {
            Abend_Log(KERNEL_LOG_DISC_ERROR);
            OSReturnToMenu();
        }
        return;
    }
    if (mode == KERNEL_MODE_STANDBY) {
        Abend_Log(KERNEL_LOG_POWER_DOWN);
        WPADTeardown();
        Abend_Log(KERNEL_LOG_WAIT_WPAD);
        while (wudGetStatusThunk() == KERNEL_WPAD_SHUTTING_DOWN) {}
        Abend_Log(KERNEL_LOG_WPAD_DOWN);
        OSShutdownSystem();
        return;
    }
    Abend_Log(KERNEL_LOG_MENU);
    OSReturnToMenu();
}
#pragma pop

#pragma scheduling invalid_target
/* Abort with a "PlatExitProcess(%d)" panic message carrying the exit code. */
void KERNEL_PlatExitProcess(int exitCode) {
#define KERNEL_LOG_PLAT_EXIT lbl_8034CEE4
    Abend_Panic(KERNEL_LOG_PLAT_EXIT, exitCode);
#undef KERNEL_LOG_PLAT_EXIT
}
#pragma scheduling on
extern unsigned int roundUpPow2(unsigned int);
extern void buildIA8LookupRows(void *, unsigned int, int);
extern int interleave4Rows(void *, void *, int, int, int);
extern int initGXTexObj(int, int, int, int, void *, int);
extern void DCFlushRange(void *, int);

extern void DCStoreRange(void *, int);
extern void removeBgCallback(void *);
extern void KERNEL_ReportStackUsage(void);
extern void shutdownHomeButtonChannel2(void);
extern void gxShutdown(void);
extern void shutdownMp3Music(void);
extern void destroyStrmBankManager(void);
extern void Spu_Shutdown(void);
extern void shutdownPadInput(void);
extern void Profiler_PrintCountersReport(void);
extern void NandSaveShutdown(void);
extern void reportLeakedBgHooks(void);
extern void resetSavedStatePointer(void);
extern void StreamEnd(void);
extern void ConfigShutdown(void);
extern void shutdownHeapRings(void);
extern void Abend_CloseLogFile(void);
extern void axDspShutdownStub(void);
extern void File_ShutdownSubsystem(void);
extern void kernelShutdownTeardownNoop(void);
extern int scanBootArguments(void *);
extern int KERNEL_Init(void);
extern void AppMain(void);
extern void OSPanic(const char *, int, const char *, ...);
extern char lbl_8034CD8C[];
extern char lbl_8055D174[];
extern void KERNEL_Shutdown(void);

