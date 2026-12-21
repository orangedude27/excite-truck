#include "revolution/GX/GXVert.h"
typedef struct { int words[8]; } GXDescCopy;
typedef struct { int words[16]; } GXMatrix4Copy;
typedef struct { int words[12]; } GXMatrix3Copy;
typedef struct { GXDescCopy desc; GXMatrix4Copy fmt; GXMatrix4Copy proj; GXMatrix3Copy mtx; } GXBlockCopy;
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void *fn_80128668(void *);
void freeNewArrayBlock(int);
extern void *cachedBlurTexture;
extern float splitRegionTable[];
/* Scalar deleting-style helper: zero the first three fields when non-null,
 * then free storage via fn_80128668 (operator delete, mode 3) if deletingFlag > 0. */
/* atexit destructor for the CPU-light billboard batch: zero its first three fields, then free it via MemFreeRing when deletingFlag > 0. */ void *destroyCpuLightBillboardBatch(void *batch, int deletingFlag) {
    void *self = batch;
    if (batch != (void *)0) {
        if ((batch != (void *)0) && (batch != (void *)0)) {
            *(int *)batch = 0;
            *(int *)((char *)batch + 4) = 0;
            *(int *)((char *)batch + 8) = 0;
        }
        if (deletingFlag > 0) {
            fn_80128668(self);
        }
    }
    return self;
}

extern int gEfbWidth;
extern int gEfbHeight;
extern char sBlurTexAllocTag[];
extern char sGcTextureAllocTag[];
extern void *getCurrentRenderMode(void);
void *operatorNew(int, void *);
int operatorNewArray(int, void *);
void GXInitTexObj(void *, void *, unsigned short, unsigned short, int, int, int, int);
void GXInitTexObjFilter(void *, int, int);
/* Cached blur render target (0x50 bytes): an embedded GXTexObj, the owned
 * half-resolution RGB565 copy buffer, that copy's size, the mipmap flag handed
 * to GXSetTexCopyDst and a flag telling whether the copy is still current. */
typedef struct BlurTexture {
    unsigned char texObj[0x40];
    void *pixels;
    volatile int width;
    volatile int height;
    unsigned char mipmap;
    unsigned char valid;
} BlurTexture;
/* Create the cached blur render target: size a half-resolution RGB565 copy of the EFB,
 * allocate its pixel buffer and initialize/filter the GX texture object the glow pass
 * copies into. Called once during GX init. */
void createBlurTexture(void) {
#pragma scheduling 603
#pragma opt_common_subs off
    void *renderMode = getCurrentRenderMode();
    gEfbWidth = *(unsigned short *)((char *)renderMode + 4);
    gEfbHeight = *(unsigned short *)((char *)renderMode + 6);
    {
        BlurTexture *tex = (BlurTexture *)operatorNew(0x50, sBlurTexAllocTag);
        if (tex != 0) {
            int height, width;
            height = gEfbHeight;
            width = gEfbWidth;
            tex->mipmap = 1;
            if (tex->mipmap) {
                tex->width = width / 2;
                tex->height = height / 2;
            } else {
                tex->width = width;
                tex->height = height;
            }
            {
                int texWidth = tex->width;
                int texHeight = tex->height;
                tex->pixels = (void *)operatorNewArray(texHeight * (texWidth * 2), sGcTextureAllocTag);
            }
            GXInitTexObj(tex, tex->pixels, tex->width, tex->height, 4, 0, 0, 0);
            GXInitTexObjFilter(tex, 1, 1);
            tex->valid = 0;
        }
        cachedBlurTexture = tex;
    }
}

/* RealName: Gfx_DestroyCachedTexObj (release cached texture object and clear global)
 * If the global cached texture object exists, releases its owned resource at +0x40
 * and frees the object, then clears the global pointer.
 */
/* Gfx_DestroyCachedTexObj: releases the cached texture object's owned resource (+0x40) and frees it, then clears the global. */ void freeCachedBlurTexture(void) {
#define sCachedTexObj cachedBlurTexture
    void *cachedTexObj = sCachedTexObj;

    if (cachedTexObj != 0) {
        freeNewArrayBlock(*(int*)((char*)cachedTexObj + 0x40));
        fn_80128668(cachedTexObj);
    }
    sCachedTexObj = 0;
#undef sCachedTexObj
}

extern float lbl_80565088, sBlurCopyOneF, sBlurCopyZeroF, lbl_80565094;
/* Initialize per-region split-screen UV/bounds entries for the given region count and clear the cached texture dirty flag. */
void initSplitScreenRegions(int numRegions) {
    float two;
    float one;
    float zero;
    float negOne;
    int region;
    float *entry;
    int regionCount;

    zero = sBlurCopyZeroF;
    one = sBlurCopyOneF;
    two = lbl_80565094;
    negOne = lbl_80565088;
    *(int *)((char *)splitRegionTable + 0x90) = numRegions;
    entry = splitRegionTable;
    for (region = 0; region < (regionCount = *(int *)((char *)splitRegionTable + 0x90)); entry += 9, region++) {
        if (regionCount < 3) {
            entry[0] = negOne; entry[1] = one; entry[4] = zero; entry[5] = one;
        } else if (region % 2 == 0) {
            entry[0] = negOne; entry[1] = zero; entry[4] = zero; entry[5] = two;
        } else {
            entry[0] = zero; entry[1] = one; entry[4] = two; entry[5] = one;
        }
        if (regionCount == 1) {
            entry[2] = one; entry[3] = negOne; entry[6] = zero; entry[7] = one;
        } else if (region < (regionCount + 1) / 2) {
            entry[2] = one; entry[3] = zero; entry[6] = zero; entry[7] = two;
        } else {
            entry[2] = zero; entry[3] = negOne; entry[6] = two; entry[7] = one;
        }
        entry[8] = zero;
    }
    *(unsigned char *)((char *)cachedBlurTexture + 0x4D) = 0;
}

/* Store value into the +0x20 field of the index-th 0x24-byte split-region texture-copy cache entry. */ void setSplitRegionCopyValue(int index, float value) {
    /* Set the +0x20 field of the index-th 0x24-byte entry in the texture-copy cache table. */
    *(float *)((char *)splitRegionTable + (index * 0x24) + 0x20) = value;
}

/* Empty no-op in the split-screen view-region/texture-copy cache group (compiles to a bare blr); reached through splitScreenNoop, so caller arguments are ignored. */ void splitRegionNoop(void) {
    /* Empty no-op in the split-screen view-region / texture-copy cache group,
       sitting between setSplitRegionCopyValue (cache write) and fn_802DD754.  When reached
       through the splitScreenNoop tail-call wrapper the caller's arguments are
       ignored and nothing changes; compiles to a bare 'blr'. */
}

extern double lbl_805650A0;
extern float lbl_80565094, lbl_80565098;
void setupBlurCopyRenderState(void);
void fn_802DD898(void *, float, float);
void restoreDefaultRenderState();
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_common_subs off
void fn_802DD754(void)
{
  float *entry;
  register int i;
  register int j;
  register int one;
  register void *texObj;
  int new_var;
  int found;
  float *base;
  one = 1;
  entry = splitRegionTable;
  for (found = *((int *) (((char *) splitRegionTable) + 0x90)); found > 0; found--, entry += 9)
  {
    if (entry[8] > lbl_80565098)
    {
      found = 1;
      goto done;
    }
  }

  found = 0;
  done:
  if (found != 0)
  {
    setupBlurCopyRenderState();
    base = splitRegionTable;
    for (i = 0; i < 5; i++)
    {
      texObj = cachedBlurTexture;
      GXSetTexCopySrc(0, 0, (unsigned short) gEfbWidth, (unsigned short) gEfbHeight);
      GXSetTexCopyDst((unsigned short) (*((int *) (((char *) texObj) + 0x44))), (unsigned short) (*((int *) (((char *) texObj) + 0x48))), 4, *((unsigned char *) (((char *) texObj) + 0x4C)));
      new_var = i;
      GXCopyTex(*((void **) (((char *) texObj) + 0x40)), 0);
      *((unsigned char *) (((char *) texObj) + 0x4D)) = one;
      GXLoadTexObj(cachedBlurTexture, 0);
      entry = splitRegionTable;
      for (j = 0; j < (*((int *) (((char *) base) + 0x90))); j++, entry += 9)
      {
        ((void (*)(void *, int, float, float)) fn_802DD898)(entry, new_var, (float) (one << i), lbl_80565094);
      }

    }

    ((void (*)(void)) restoreDefaultRenderState)();
  }

}
#pragma pop
extern float sBlurCopyOneF, sBlurCopyZeroF, lbl_80565094, lbl_80565098;
extern float lbl_805650A8, lbl_805650AC, lbl_805650B0, lbl_805650B4;
extern float lbl_805650B8, lbl_805650BC, lbl_805650C0, lbl_805650C4;
extern int gxAllocDisplayListBuffer(int);
extern void GXSetArray(unsigned int, void *, unsigned int);
extern void GXBegin(unsigned char, unsigned char, unsigned short);
extern float sBlurCopyOneF,sBlurCopyZeroF,lbl_80565094,lbl_80565098;
extern float lbl_805650A8,lbl_805650AC,lbl_805650B0,lbl_805650B4;
extern float lbl_805650B8,lbl_805650BC,lbl_805650C0,lbl_805650C4;
extern void GXSetArray(unsigned int,void *,unsigned int);
extern void GXBegin(unsigned char,unsigned char,unsigned short);
#pragma push
#pragma processor 750
void fn_802DD898(void *arg0, float farg0, float farg1)
{
  register float scale = lbl_805650A8;
  int tempColor = 0xff;
  register void *box = arg0;
  u32 alpha;
    u32 __repair_alpha_1;
  register float f31;
  register float f30;
  register float t1;
  register float t0;
  register float t0_1;
  register float t30;
  register float t91;
  register float t97;
  register float t09;
  register float z;
  register float xl;
  register float xh;
  register float yh;
  register float uh;
  register float vl;
  register float vh;
  register float *v;
  register int i;
  alpha = (int) (((*((float *) (((char *) box) + 0x20))) * scale) * farg1);
  alpha = ((unsigned) alpha) & (((s32) ((-alpha) & (~alpha))) >> 31);
  if (alpha < 0xff)
  {
    if (vl)
    {
      tempColor = alpha;
    }
    else
    {
      tempColor = alpha;
    }
  }
  __repair_alpha_1 = tempColor | (-0x100);
  f31 = (((((*((float *) (((char *) box) + 0x14))) - (*((float *) (((char *) box) + 0x10)))) * farg0) * lbl_80565094) * lbl_80565098) / lbl_805650AC;
  f30 = (((((*((float *) (((char *) box) + 0x1C))) - (*((float *) (((char *) box) + 0x18)))) * farg0) * lbl_80565094) * lbl_80565098) / lbl_805650AC;
  v = (float *) gxAllocDisplayListBuffer(0x240);
  i = 0;
  t0_1 = sBlurCopyZeroF;
  z = lbl_80565094;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t0_1);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t0_1);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t0_1);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t0_1);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  t09 = lbl_805650B0;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t09);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t09);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t09);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((((0, vh)) - vl) * t09);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i += 1;
  t1 = sBlurCopyOneF;
  xl = *((float *) (((char *) box) + 0x0));
  xh = *((float *) (((char *) box) + 0x4));
  v[(i * 6) + 0] = xl + ((xh - xl) * t0_1);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t1);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t0_1);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t1);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  t97 = lbl_805650B4;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t09);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t97);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t97);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t97);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t1);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t1);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t1);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t1);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  t91 = lbl_805650B8;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t91);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t97);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t91);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t97);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t1);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t0_1);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t1);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t0_1);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t91);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t09);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t91);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t09);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t0_1);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t0_1);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t0_1);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t0_1);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t09);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t09);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t09);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t09);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t09);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t09);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t09);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t09);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  t30 = lbl_805650BC;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t30);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t30);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t30);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t30);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t09);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t97);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t09);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t97);
  ((unsigned int *) v)[(i * 6) + 5] = 0;
  i++;
  t0 = lbl_805650C0;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t30);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t0);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t30);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t0);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  xl = *((float *) (((char *) box) + 0x0));
  xh = *((float *) (((char *) box) + 0x4));
  v[(i * 6) + 0] = xl + ((xh - xl) * t91);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t97);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t91);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t97);
  ((unsigned int *) v)[(i * 6) + 5] = 0;
  i++;
  t1 = lbl_805650C4;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t1);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t0);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t1);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t0);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t91);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t09);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t91);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t09);
  ((unsigned int *) v)[(i * 6) + 5] = 0;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t1);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t30);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t1);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t30);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t09);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t09);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t09);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t09);
  ((unsigned int *) v)[(i * 6) + 5] = 0;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t30);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t30);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t30);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t30);
  ((unsigned int *) v)[(i * 6) + 5] = __repair_alpha_1;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t30);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t30);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t30);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t30);
  ((unsigned int *) v)[(i * 6) + 5] = 0;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t30);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t0);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t30);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t0);
  ((unsigned int *) v)[(i * 6) + 5] = 0;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t1);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t30);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t1);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t30);
  ((unsigned int *) v)[(i * 6) + 5] = 0;
  i++;
  xh = *((float *) (((char *) box) + 0x4));
  xl = *((float *) (((char *) box) + 0x0));
  v[(i * 6) + 0] = xl + ((xh - xl) * t1);
  yh = *((float *) (((char *) box) + 0xC));
  v[(i * 6) + 1] = (*((float *) (((char *) box) + 0x8))) + ((yh - (*((float *) (((char *) box) + 0x8)))) * t0);
  v[(i * 6) + 2] = z;
  uh = (*((float *) (((char *) box) + 0x14))) - f31;
  v[(i * 6) + 3] = ((*((float *) (((char *) box) + 0x10))) + f31) + ((uh - ((*((float *) (((char *) box) + 0x10))) + f31)) * t1);
  vh = (*((float *) (((char *) box) + 0x1C))) - f30;
  vl = (*((float *) (((char *) box) + 0x18))) + f30;
  v[(i * 6) + 4] = vl + ((vh - vl) * t0);
  ((unsigned int *) v)[(i * 6) + 5] = 0;
  i++;
  GXSetArray(9, v, 0x18);
  GXSetArray(0xD, v + 3, 0x18);
  GXSetArray(0xB, v + 5, 0x18);
  GXBegin(0x98, 0, 0x18);
  GXPosition1x8(0);
  GXColor1x8(0);
  GXTexCoord1x8(0);
  GXPosition1x8(1);
  GXColor1x8(1);
  GXTexCoord1x8(1);
  GXPosition1x8(2);
  GXColor1x8(2);
  GXTexCoord1x8(2);
  GXPosition1x8(3);
  GXColor1x8(3);
  GXTexCoord1x8(3);
  GXPosition1x8(4);
  GXColor1x8(4);
  GXTexCoord1x8(4);
  GXPosition1x8(5);
  GXColor1x8(5);
  GXTexCoord1x8(5);
  GXPosition1x8(6);
  GXColor1x8(6);
  GXTexCoord1x8(6);
  GXPosition1x8(7);
  GXColor1x8(7);
  GXTexCoord1x8(7);
  GXPosition1x8(8);
  GXColor1x8(8);
  GXTexCoord1x8(8);
  GXPosition1x8(9);
  GXColor1x8(9);
  GXTexCoord1x8(9);
  GXPosition1x8(10);
  GXColor1x8(10);
  GXTexCoord1x8(10);
  GXPosition1x8(11);
  GXColor1x8(11);
  GXTexCoord1x8(11);
  GXPosition1x8(12);
  GXColor1x8(12);
  GXTexCoord1x8(12);
  GXPosition1x8(13);
  GXColor1x8(13);
  GXTexCoord1x8(13);
  GXPosition1x8(14);
  GXColor1x8(14);
  GXTexCoord1x8(14);
  GXPosition1x8(15);
  GXColor1x8(15);
  GXTexCoord1x8(15);
  i = 16;
  __repair_rows:
  {
    GXPosition1x8((u8) i);
    GXColor1x8((u8) i);
    GXTexCoord1x8((u8) i);
    i++;
  }

  if ((i + 1) <= ((0x18 + 1) - 1))
  {
    goto __repair_rows;
  }
}
#pragma pop
/* Resets the split-screen region count at +0x90 to zero, disabling all view regions. */
void resetSplitRegionTable(void) {
    *(int *)((char *)splitRegionTable + 0x90) = 0;
}

extern unsigned int lbl_802FAD58[];
extern int gEfbWidth, gEfbHeight;
extern float sBlurCopyOneF, sBlurCopyZeroF;
extern double lbl_805650A0;
extern void GXClearVtxDesc(void);
extern void GXSetVtxDescv(void *);
extern void GXSetVtxAttrFmtv(int, void *);
extern void GXSetViewport(float, float, float, float, float, float);
extern void GXSetProjection(void *, int);
extern void GXLoadPosMtxImm(void *, int);
extern void GXSetCurrentMtx(int);
extern void GXSetNumChans(int);
extern void GXSetChanCtrl(int, int, int, int, int, int, int);
extern void GXSetupSingleTextureTevPipeline(void);
extern void GXSetColorUpdate(int);
extern void GXSetZMode(int, int, int);
extern void GXSetAlphaCompare(int, int, int, int, int);
#pragma push
#pragma use_lmw_stmw off
/* Set the 2D full-screen render state (viewport, projection, identity position matrix, color channels, single-texture TEV, Z/alpha compare) used before copying the EFB into the split-screen blur texture; restoreDefaultRenderState undoes it. */ void setupBlurCopyRenderState(void) {
    {
        unsigned int desc[8] = {
            9, 2,
            13, 2,
            11, 2,
            255, 0
        };
        GXClearVtxDesc();
        GXSetVtxDescv(desc);
    }
    {
        unsigned int fmt[16] = {
            9, 1, 4, 0,
            13, 1, 4, 0,
            11, 1, 5, 0,
            255, 0, 0, 0
        };
        GXSetVtxAttrFmtv(0, fmt);
    }
    GXSetViewport(sBlurCopyZeroF, sBlurCopyZeroF,
        (float)gEfbWidth, (float)gEfbHeight, sBlurCopyZeroF, sBlurCopyOneF);
    {
        float proj[4][4] = {
            { 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f, -0.5f },
            { 0.0f, 0.0f, 0.0f, 1.0f }
        };
        GXSetProjection(proj, 1);
    }
    {
        float mtx[3][4] = {
            { 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 1.0f, 0.0f }
        };
        GXLoadPosMtxImm(mtx, 0);
    }
    GXSetCurrentMtx(0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetChanCtrl(5, 0, 1, 1, 0, 0, 2);
    GXSetupSingleTextureTevPipeline();
    GXSetColorUpdate(1);
    GXSetZMode(0, 7, 0);
    GXSetAlphaCompare(4, 0, 0, 7, 255);
}
#pragma pop
void GXResetTevSwapModeAndBlend(void); /* video.c: GXSetTevSwapMode(0,0,0) + apply pending blend mode */
void gxInitRenderState(void); /* gx.c: rebuild default texcoord-gen / TEV / matrix state */
/* Restores the renderer's default state at the end of the glow/blur pass:
 * clears the TEV swap mode and applies any pending blend-mode change, then
 * rebuilds the default texture-coordinate generators, TEV order/op and
 * current matrix. */
/* Restore default renderer state after the glow/blur pass: clear TEV swap mode, apply pending blend, rebuild default texgen/TEV/matrix state. */ void restoreDefaultRenderState(void) {
    GXResetTevSwapModeAndBlend();
    gxInitRenderState();
}
