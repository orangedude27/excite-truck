// drgc_tex — GC texture creation ("drgc/tex:", drCreateTexture).
// Recovered TU window 0x802D7564..0x802D98BC+thunk (see docs/attribution_analysis.md).
// Static-init thunk fn_802D98BC (+ .ctors slot 0x802ED5C8) remains in
// auto/text_802D98BC_.c pending a promotion pass.
#include "types.h"
extern void DCFlushRange(void *, unsigned int);
extern unsigned int GXGetTexBufferSize(unsigned short, unsigned short, unsigned int, int, unsigned char);
extern void GXInitTexObj(void *, void *, unsigned short, unsigned short, int, int, int, unsigned int);
extern void GXInitTexObjLOD(void *, int, int, float, float, float, int, int, int);
extern void GXInvalidateTexAll(void);
extern float lbl_80565018;
extern float lbl_8056501C;
extern double lbl_80565020;
extern void GXInitTexObjFilter(void *, int, int);
extern void GXInitTexObjWrapMode(void *, int, int);
extern unsigned int lbl_8055FD2C;
extern void *lbl_8055FE1C;
extern void *lbl_8055FE20;
extern void gxDrawSyncAlarm(void);
// Code of main that had no source file yet: decomp.wtf gave it this one.
extern char lbl_8034C4B0[];
extern void Abend_Panic(const char *, ...);
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char gRenderRequest[12];
extern void GXLoadTexObj(void *, int);
extern void fn_80128670(void *);
extern void *sDrTexRecordPool;
extern void *lbl_8055FE18;
extern void fn_802D7564(void);
extern void fn_802E30C8(const char *, ...);
extern void Abend_Panic(const char *, ...);
extern char lbl_8034C460[];
extern char lbl_8034C47C[];
extern char lbl_8034C494[];
extern unsigned short GXGetTexObjWrapS(void *);
extern unsigned short GXGetTexObjWrapT(void *);
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern char lbl_8055D110[];
extern void *fn_8012850C(void *, void *);
extern char lbl_8055D118[4];
extern void *fn_802D7600(void *queue);
extern char lbl_8034C4F8[];
extern char lbl_8034C528[];
extern void fn_801282F4(void);
extern void *fn_801284E8(void *, int);
extern char lbl_8034C4DC[];
extern char lbl_8034C4E8[];
extern void fn_801282EC(int);
extern void GXInitTexObjCI(void *, void *, unsigned short, unsigned short, int, int, int, int, int);
extern void GXInitTlutObj(void *, void *, int, unsigned short);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Debug-dump every in-use drgc texture slot, printing its index, address and S/T wrap modes. */ void fn_802D7564(void) {
    /* Debug-dumps active drgc texture table entries, printing index, entry, and S/T wrap modes. */
    int byteOffset;
    int index;
    unsigned char *texEntry;
    unsigned short wrapT;

    fn_802E30C8(lbl_8034C460);
    index = 0;
    byteOffset = 0;
    do {
        texEntry = (unsigned char *)sDrTexRecordPool + byteOffset;
        if (texEntry[0x20] != 0) {
            wrapT = GXGetTexObjWrapT(texEntry + 0x24) & 0xFFFF;
            fn_802E30C8(lbl_8034C47C, index, texEntry,
                        (unsigned short)GXGetTexObjWrapS(texEntry + 0x24), wrapT);
        }
        index++;
        byteOffset += 0xF4;
    } while (index < 0x1C2);
}
#pragma pop

#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Allocate a free drgc texture-cache slot from the sDrTexRecordPool pool (0x1C2 entries of 0xF4 bytes): clear and mark the first unused slot in use, or dump the table and panic with the requester's name if none are free. */
void *fn_802D7600(void *requesterName) {
    unsigned char *texEntry;
    int index;

    texEntry = (unsigned char *)sDrTexRecordPool;
    for (index = 0; index < 0x1C2; index++) {
        if (texEntry[0x20] == 0) {
            memset(texEntry, 0, 0xF4);
            texEntry[0x20] = 1;
            return texEntry;
        }
        texEntry += 0xF4;
    }
    fn_802D7564();
    Abend_Panic(lbl_8034C494, requesterName);
    return 0;
}
#pragma pop

/* drgc texture format ids: the word at +0x00 of the source texture record that
 * drCreateTexture (fn_802D8E9C) switches on to pick a creator.  The 0x40.. run
 * is the set the game ships content in; the small ids are the older spelling of
 * the same formats that switch still accepts (0 C4, 1 C8, 2 RGB565, 3 RGBA8,
 * 0x10/0x11 CMPR+I4, 0x17 CMPR).  The GX format each one is built in is noted. */
enum DrTexFormat {
    DRTEX_OLD_RGB565 = 2,   /* GX_TF_RGB565, fn_802D7D98 */
    DRTEX_OLD_RGBA8 = 3,    /* GX_TF_RGBA8,  fn_802D7D98 */
    DRTEX_C4 = 0x40,        /* GX_TF_C4,   fn_802D7B5C (palette + 4bpp tiles) */
    DRTEX_C8 = 0x41,        /* GX_TF_C8,   fn_802D7B5C */
    DRTEX_CMPR = 0x42,      /* GX_TF_CMPR, fn_802D8A84, no alpha */
    DRTEX_CMPR_A = 0x43,    /* GX_TF_CMPR, fn_802D8A84, alpha block */
    DRTEX_CMPR_I4 = 0x44,   /* fn_802D8C00: CMPR + a second I4 texture */
    DRTEX_RGB565 = 0x45,    /* GX_TF_RGB565, fn_802D7FA0/fn_802D7D98 */
    DRTEX_RGB5A3 = 0x46,    /* GX_TF_RGB5A3, fn_802D7FA0 */
    DRTEX_RGBA8 = 0x47,     /* GX_TF_RGBA8,  fn_802D7D98 */
    DRTEX_I4 = 0x48,        /* GX_TF_I4,  fn_802D7FA0 */
    DRTEX_I8 = 0x49,        /* GX_TF_I8,  fn_802D7FA0 */
    DRTEX_IA4 = 0x4A,       /* GX_TF_IA4, fn_802D7FA0 */
    DRTEX_IA8 = 0x4B,       /* GX_TF_IA8, fn_802D7FA0 */
    DRTEX_FMT_4C = 0x4C     /* opaque; drCreateTexture rejects it */
};

/* The game's GXTlutObj, as GXInitTlutObj()/GXGetTexObjTlut() use it here: the
 * CLUT entry count the caller passes as the size is kept at +8 and read back
 * by GXGetTexObjTlut(). */
typedef struct DrTlutObj {
    unsigned int sizeReg;  /* at 0x00 */
    unsigned int attrReg;  /* at 0x04: type 0x64 | CLUT address >> 5 */
    unsigned short entries;/* at 0x08: CLUT entry count */
} DrTlutObj;

/* One slot of the drgc texture table (sDrTexRecordPool, 0xF4 bytes per slot;
 * fn_802D7600 hands out a free one and drTexRecordFree frees it): the runtime
 * texture record the drCreateTexture (fn_802D8E9C) format creators build.
 * Only the fields this TU touches are named; the two GX object pairs are 0x40
 * and 0xC bytes apart, matching GXInitTexObj()/GXInitTlutObj(). */
#define DRTEX_SLOT_COUNT 0x1C2 /* number of DrTexRecord slots in sDrTexRecordPool */
#define DRTEX_SLOT_STRIDE 0xF4 /* byte stride between consecutive slots */

typedef struct DrTexRecord {
    char name[0x20];          /* at 0x00: texture name, copied by the creator */
    unsigned char inUse;      /* at 0x20: slot owner flag */
    char pad_21[0x03];
    char texObj[0x40];        /* at 0x24: primary GXTexObj */
    DrTlutObj tlutObj;        /* at 0x64: its GXTlutObj (the RGB565 CLUT) */
    void *rgbClut;            /* at 0x70: RGB565 palette, rgbClutSize bytes */
    unsigned int rgbClutSize; /* at 0x74 */
    char alphaTexObj[0x40];   /* at 0x78: secondary GXTexObj (the alpha plane) */
    DrTlutObj alphaTlutObj;   /* at 0xB8: its GXTlutObj (the alpha CLUT) */
    void *alphaClut;          /* at 0xC4: alpha palette, alphaClutSize bytes */
    unsigned int alphaClutSize;/* at 0xC8 */
    unsigned char hasAlphaTex;/* at 0xCC: format ships the second texture */
    void *texelData;          /* at 0xD0: primary texture image */
    unsigned int texelSize;   /* at 0xD4: its size */
        void *srcClut;            /* at 0xD8: source RGBA8888 palette the CLUTs come from */
    char pad_DC[0xC];         /* at 0xDC..0xE7 */
    void *resourceHandle;     /* at 0xE8: owned texel buffer (a MemAlloc block), freed when the slot is released */
    unsigned int lastBoundFrame; /* at 0xEC: GX draw-sync count when last bound (lbl_8055FD30) */
    unsigned int bindCount;      /* at 0xF0: number of times this record has been GX-bound */
} DrTexRecord;

/* The GX texture map the setters below bind a record's two GXTexObjs to
 * (GXLoadTexObj's second argument): the base pass takes TEX0 and its alpha
 * plane TEX1, the environment map TEX2 and its alpha plane TEX4, the lightmap
 * TEX3, which is not allowed an alpha plane at all. */
enum DrTexMap {
    DRTEXMAP_BASE = 0,        /* gxBindTexture: base texture */
    DRTEXMAP_BASE_ALPHA = 1,  /* gxBindTexture: its alpha plane */
    DRTEXMAP_ENV = 2,         /* fn_802D9230: environment map */
    DRTEXMAP_LIGHTMAP = 3,    /* fn_802D92B8: lightmap */
    DRTEXMAP_ENV_ALPHA = 4    /* fn_802D9230: the envmap's alpha plane */
};

/* Byte 0x0B of the render request block gRenderRequest (the state the setters
 * hand to the pipeline builder buildDefaultTevPipeline/fn_802D2B0C, which keeps the last
 * applied copy at lbl_804C9930): the texture bound as environment map ships a
 * second, alpha-plane texture, so the pass needs its extra stage. */
#define DRREQ_ENV_ALPHA_TEX 0x0B

#pragma dont_inline on
/* Marks a drgc texture record slot free and releases its external resource handle, if any. */
/* Free a drgc texture record slot: clear its inUse flag and release its owned MemAlloc texel buffer, if any. */ void drTexRecordFree(void *record) {
    extern void fn_80128658(s32);
    s32 resourceHandle;

    resourceHandle = *(s32 *)((u8 *)record + 0xE8);
    *(s8 *)((u8 *)record + 0x20) = 0;
    if (resourceHandle != 0) {
        fn_80128658(resourceHandle);
        *(s32 *)((u8 *)record + 0xE8) = 0;
    }
}
#pragma dont_inline reset

#pragma scheduling invalid_target
#pragma dont_inline on
/* Does this drgc texture format carry an alpha channel?  1 = yes: fn_802D7780
 * then sets the 0x100 bit of the texture's draw-state word (+0xE0), which is
 * what makes the texture stage take TEV alpha from the texture (GX_CA_TEXA in
 * the TEV pipeline builder fn_802D2684).  Paletted formats count as alpha
 * because their CLUT entries carry it; the CMPR pair splits on the alpha block
 * (DRTEX_CMPR_A vs DRTEX_CMPR), and DRTEX_CMPR_I4 keeps its alpha in the second
 * (I4) texture, so the primary one reports none.  The legacy paletted ids 0 and
 * 1 are deliberately absent: they abort here, so only the 0x40.. pair reaches
 * this code.  An id the switch does not know prints
 * "drgc/tex: 0x%x is unrecognized tex format" and exits. */
int fn_802D76DC(int texFormat) {
    switch (texFormat) {
    case DRTEX_OLD_RGBA8:
    case DRTEX_C4:
    case DRTEX_C8:
    case DRTEX_CMPR_A:
    case DRTEX_RGB5A3:
    case DRTEX_RGBA8:
    case DRTEX_IA4:
    case DRTEX_IA8:
        return 1;
    case DRTEX_OLD_RGB565:
    case DRTEX_CMPR:
    case DRTEX_CMPR_I4:
    case DRTEX_RGB565:
    case DRTEX_I4:
    case DRTEX_I8:
    case DRTEX_FMT_4C:
        return 0;
    }
    Abend_Panic(lbl_8034C4B0, texFormat);
    return 1;
}
#pragma dont_inline reset

#pragma push
#pragma scheduling invalid_target
void fn_802D7780(const void *arg0, const void *arg1)
{
  volatile short filter = *((u32 *) (((u8 *) arg1) + 0x10));
  u32 opts = *((u32 *) (((u8 *) arg1) + 0x18));
  int wrapS = filter & 1;
  int wrapT = (filter & 2) != 0;
  u32 firstMode;
  u32 transfer;
  u32 id;
  if ((opts & 2) == 0)
  {
    GXInitTexObjFilter(((u8 *) arg0) + 0x24, 0, 0);
    if ((*((u8 *) (((u8 *) arg0) + 0xCC))) != 0)
    {
      GXInitTexObjFilter(((u8 *) arg0) + 0x78, 0, 0);
    }
  }
  GXInitTexObjWrapMode(((u8 *) arg0) + 0x24, wrapS, wrapT);
  if ((*((u8 *) (((u8 *) arg0) + 0xCC))) != 0)
  {
    GXInitTexObjWrapMode(((u8 *) arg0) + 0x78, wrapS, wrapT);
  }
  firstMode = *((u32 *) (((u8 *) arg1) + 0x14));
  transfer = *((u32 *) (((u8 *) arg1) + 0x0C));
  *((u32 *) (((u8 *) arg0) + 0xDC)) = transfer;
  *((u8 *) (((u8 *) arg0) + 0xE4)) = *((u8 *) (((u8 *) arg1) + 0x1C));
  *((u32 *) (((u8 *) arg0) + 0xE0)) = 0;
  if (firstMode & 1)
  {
    *((u32 *) (((u8 *) arg0) + 0xE0)) |= 4;
  }
  if ((*((u32 *) (((u8 *) arg1) + 0x14))) & 2)
  {
    *((u32 *) (((u8 *) arg0) + 0xE0)) |= 2;
  }
  if ((*((u32 *) (((u8 *) arg1) + 0x14))) == 7)
  {
    *((u32 *) (((u8 *) arg0) + 0xE0)) |= 8;
  }
  if ((*((u32 *) (((u8 *) arg1) + 0x18))) & 4)
  {
    *((u32 *) (((u8 *) arg0) + 0xE0)) |= 0x40;
  }
  id = *((u32 *) arg1);
  if (fn_802D76DC(id & 0xFF) != 0)
  {
    *((u32 *) (((u8 *) arg0) + 0xE0)) |= 0x100;
  }
}
#pragma pop

#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
void fn_802D78D4(void *arg0, void *arg1, unsigned int arg2, unsigned int arg3)
{
    unsigned short __repair_narrow_0;
  union Pixel
  {
    unsigned int word;
    unsigned char c[4];
  };
  unsigned short *rgb = (unsigned short *) arg0;
  unsigned short *alpha = (unsigned short *) arg1;
  unsigned int *src = (unsigned int *) arg2;
  int n = (unsigned short) ((int) arg3);
  int i;
  for (i = 0; i < n; i++)
  {
    union Pixel p;
    unsigned short temp;
    do
    {
      p.word = src[i]; rgb[i] = (unsigned short) ((((p.c[0] << 8) & 0xF800) | ((p.c[1] << 3) & 0x7E0)) | ((p.c[2] & 0xF8) >> 3));
    }
    while (0);
    temp = (unsigned short) (p.c[3] << 8);
    __repair_narrow_0 = temp;
    alpha[i] = __repair_narrow_0;
  }

}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void *fn_802D7B5C(void *arg0, void *arg1)
{
  int palBytes;
  void *obj = arg0;
  int isCi4;
  int width;
  char __repair_width_1;
  int height;
  char *texData;
  int count;
  char *dst;
  unsigned char ch;
  int size;
  char *name = (char *) arg1;
  unsigned int type;
  void *texture;
  unsigned long long fmt;
  type = *((unsigned int *) obj);
  isCi4 = 1;
  if ((type != 0) && (type != 0x40))
  {
    isCi4 = 0;
  }
  texture = *((void **) (((char *) obj) + 0x30));
  switch ((unsigned int) texture)
  {
    case 0:
      texture = fn_802D7600(name);
      break;

    default:
      break;

  }

  count = 0x20;
  dst = (char *) texture;
  goto copy_char;
  count_down:
  count--;

  if (count > 0)
  {
    goto copy_char;
  }
  dst[-1] = 0;
  goto copied_name;
  copy_char:
  ch = (unsigned char) (*name);

  name++;
  *dst = (char) ch;
  dst++;
  if (((signed char) ch) != 0)
  {
    goto count_down;
  }
  copied_name:
  count = 0x100;

  if (isCi4 != 0)
  {
    count = 0x10;
  }
  width = *((int *) (*((char **) (((char *) obj) + 0x2C))));
  fn_801282EC(0x20);
  palBytes = count * 2;
  *((void **) (((char *) texture) + 0x70)) = fn_8012850C((void *) palBytes, lbl_8034C4DC);
  fn_801282EC(0x20);
  dst = (char *) fn_8012850C((void *) palBytes, lbl_8034C4E8);
  *((void **) (((char *) texture) + 0xC4)) = dst;
  *((char *) (((char *) texture) + 0xCC)) = 1;
  *((int *) (((char *) texture) + 0xD8)) = width;
  *((int *) (((char *) texture) + 0x74)) = palBytes;
  fn_802D78D4(*((void **) (((char *) texture) + 0x70)), dst, width, count);
  DCFlushRange(*((void **) (((char *) texture) + 0x70)), *((unsigned int *) (((char *) texture) + 0x74)));
  GXInitTlutObj(((char *) texture) + 0x64, *((void **) (((char *) texture) + 0x70)), 1, (unsigned short) count);
  *((int *) (((char *) texture) + 0xC8)) = palBytes;
  DCFlushRange(*((void **) (((char *) texture) + 0xC4)), palBytes);
  GXInitTlutObj(((char *) texture) + 0xB8, *((void **) (((char *) texture) + 0xC4)), 0, (unsigned short) count);
  __repair_width_1 = *((int *) (((char *) obj) + 0x24));
  height = *((int *) (((char *) obj) + 0x28));
  if (isCi4 != 0)
  {
    fmt = 8;
  }
  else
  {
    fmt = 9;
  }
  GXGetTexBufferSize((unsigned short) __repair_width_1, (unsigned short) height, fmt, 0, 1);
  texData = *((char **) (((char *) obj) + 0x2C));
  dst = *((char **) (texData + 4));
  *((char **) (((char *) texture) + 0xD0)) = dst;
  size = (__repair_width_1 * height) / ((isCi4 != 0) + 1);
  *((int *) (((char *) texture) + 0xD4)) = size;
  DCFlushRange(dst, size);
  if (isCi4 == 0)
  {
    fmt = 9;
  }
  else
  {
    fmt = 8;
  }
  GXInitTexObjCI(((char *) texture) + 0x24, *((void **) (texData + 4)), (unsigned short) __repair_width_1, (unsigned short) height, fmt, 1, 1, 0, 0);
  if (isCi4 == 0)
  {
    fmt = 9;
  }
  else
  {
    fmt = 8;
  }
  GXInitTexObjCI(((char *) texture) + 0x78, *((void **) (texData + 4)), (unsigned short) __repair_width_1, (unsigned short) height, fmt, 1 & 0xFFFFFFFF, 1, 0, 1);
  GXInvalidateTexAll();
  fn_802D7780(texture, obj);
  return texture;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void *fn_802D7D98(void *arg0, void *arg1)
{
  void *texture;
  void *obj = arg0;
  int format;
  int width;
  s32 height;
  int count;
  char *dst;
  unsigned char ch;
  int mult;
  u32 type;
  unsigned int size;
  unsigned int lod;
  char *buf;
  char *name = (char *) arg1;
  format = -1;
  type = *((u32 *) obj);
  if ((type == 0x47) || (type == 3))
  {
    format = 6;
  }
  else
    if ((type == 0x45) || (type == 2))
  {
    format = 4;
  }
  else
  {
    Abend_Panic(lbl_8034C4F8);
  }
  texture = *((void **) (((char *) obj) + 0x30));
  switch ((int) texture)
  {
    case 0:
      goto alloc_texture;

    default:
      goto got_texture;

  }

  alloc_texture:
  texture = fn_802D7600(name);

  got_texture:
  dst = (char *) texture;

  count = 0x20;
  goto copy_char;
  count_down:
  count--;

  if (count > 0)
  {
    goto copy_char;
  }
  dst[-1] = 0;
  goto copied_name;
  copy_char:
  ch = (unsigned char) (*name);

  name++;
  *dst = (char) ch;
  dst++;
  if (((signed char) ch) != 0)
  {
    goto count_down;
  }
  copied_name:
  *((int *) (((char *) texture) + 0x70)) = 0;

  width = *((int *) (((char *) obj) + 0x24));
  *((int *) (((char *) texture) + 0xC4)) = 0;
  *((char *) (((char *) texture) + 0xCC)) = 0;
  height = *((int *) (((char *) obj) + 0x28));
  size = GXGetTexBufferSize((unsigned short) width, (unsigned short) height, format, 0, 1);
  if ((*((unsigned int *) (((char *) obj) + 4))) == 3)
  {
    fn_801282F4();
    fn_801282EC(0x80);
    buf = (char *) fn_801284E8(lbl_8034C528, (int) size);
    *((char **) (((char *) texture) + 0xE8)) = buf;
  }
  else
  {
    buf = *((char **) ((*((char **) (((char *) obj) + 0x2C))) + 4));
  }
  *((char **) (((char *) texture) + 0xD0)) = buf;
  mult = 2;
  if (format == 6)
  {
    mult = 4;
  }
  mult = (mult & 0xFFFF) * (width * height);
  *((int *) (((char *) texture) + 0xD4)) = mult;
  DCFlushRange(*((void **) (((char *) texture) + 0xD0)), mult);
  mult = *((int *) (((char *) obj) + 0x20));
  lod = ((unsigned int) ((((char) (mult ^ 2)) >> 1) - (((long) (mult ^ 2)) & mult))) >> 31;
  GXInitTexObj(((char *) texture) + 0x24, buf, (unsigned short) width, (unsigned short) height, format, 1, 1, lod);
  if (lod != 0)
  {
    GXInitTexObjLOD((char *) (((unsigned int) texture) + 0x24), 5, 1, lbl_80565018, (float) ((*((int *) (((char *) obj) + 0x20))) - 1), lbl_8056501C, 1, 1, 0);
  }
  GXInvalidateTexAll();
  fn_802D7780(texture, obj);
  return texture;
}

extern int stricmp(const char *, const char *);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void *fn_802D7FA0(void *arg0, void *arg1)
{
  char *base = lbl_8034C460;
  char *texture;
  int format = -1;
  char *obj = (char *) arg0;
  int divisor = -1;
  int width;
  int height;
  char *work = (char *) arg1;
  char *temp;
  char *data;
  int count;
  char *dst;
  unsigned char ch;
  u32 type;
  int mult;
  type = *((u32 *) obj);
  switch (type)
  {
    case 0x48:
      divisor = 4;
      format = 0;
      break;

    case 0x49:
      divisor = 8;
      format = 1;
      break;

    case 0x4A:
      divisor = 8;
      format = 2;
      break;

    case 0x4B:
      divisor = 16;
      format = 3;
      break;

    case 0x45:
      divisor = 16;
      format = 4;
      break;

    case 0x46:
      divisor = 16;
      format = 5;
      break;

    default:
      Abend_Panic(base + 0xd8, type);
      break;

  }

  texture = *((char **) (obj + 0x30));
  switch ((int) texture)
  {
    case 0:
      goto alloc_texture;

    default:
      goto got_texture;

  }

  alloc_texture:
  texture = fn_802D7600(work);

  got_texture:
  dst = texture;

  count = 0x20;
  goto copy_char;
  count_down:
  count--;

  if (count > 0)
  {
    goto copy_char;
  }
  dst[-1] = 0;
  goto copied_name;
  copy_char:
  ch = (unsigned char) (*work);

  work++;
  *dst = (char) ch;
  dst++;
  if (((signed char) ch) != 0)
  {
    goto count_down;
  }
  copied_name:
  width = *((int *) (obj + 0x24));

  height = *((int *) (obj + 0x28));
  *((int *) (texture + 0x70)) = 0;
  temp = *((char **) (obj + 0x2C));
  *((int *) (texture + 0xC4)) = 0;
  *((char *) (texture + 0xCC)) = 0;
  count = ((width * height) * 8) / divisor;
  data = *((char **) (temp + 4));
  *((char **) (texture + 0xD0)) = data;
  *((int *) (texture + 0xD4)) = count;
  DCFlushRange(data, count);
  mult = *((int *) (obj + 0x20));
  mult = ((u32) (((mult ^ 2) >> 1) - ((mult ^ 2) & mult))) >> 31;
  GXInitTexObj(texture + 0x24, data, (unsigned short) width, (unsigned short) height, format, 1, 1, mult);
  height = *((int *) (obj + 0x20));
  if (mult != 0)
  {
    if (stricmp(texture, base + 0x104) == 0)
    {
      fn_802E30C8(base + 0x114, texture);
      height = 4;
    }
  }
  if (mult != 0)
  {
    GXInitTexObjLOD((char *) (((u32) texture) + 0x24), 5, 1, lbl_80565018, (float) (height - 1), lbl_8056501C, 1, 1, 0);
  }
  GXInvalidateTexAll();
  fn_802D7780(texture, obj);
  return texture;
}
#pragma pop

#pragma pop

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma unroll off
void fn_802D81C4(void *arg0, int arg1) {
    unsigned char *s2 = *(unsigned char **)((char *)arg0 + 0x2C);
    unsigned char *p = *(unsigned char **)(s2 + 4);
    int width = *(int *)((char *)arg0 + 0x24);
    int height = *(int *)((char *)arg0 + 0x28);
    unsigned char *q;
    unsigned char *d = p;
    unsigned char *line;
    unsigned char *tmp;
    int n = (width * height) / 2;
    int i = 0, x, y, halfw, size;
    if (n > 0) {
        for (; i < n; i++) {
            *d = (unsigned char)((*d >> 4) | (*d << 4));
            d++;
        }
    }
    q = *(unsigned char **)s2;
    for (i = 0; i < 4; i++) {
        unsigned char t;
        t = q[0]; q[0] = q[3]; q[3] = t;
        t = q[1]; q[1] = q[2]; q[2] = t;
        t = q[4]; q[4] = q[7]; q[7] = t;
        t = q[5]; q[5] = q[6]; q[6] = t;
        q += 0x10;
    }
    halfw = width / 2;
    fn_801282EC(0x20);
    size = halfw * height;
    tmp = fn_8012850C((void *)size, lbl_8055D110);
    memcpy(tmp, p, (unsigned int)size);
    for (y = 0; y < height; y++) {
        line = tmp + y * halfw;
        for (x = 0; x < halfw; x++) {
            p[((y / 8) * (halfw / 4) + x / 4) * 32 + (y % 8) * 4 + x % 4] = *line++;
        }
    }
    fn_80128670(tmp);
}
#pragma unroll reset
extern char lbl_8034C5AC[];
/* Prepares a C8 (8bpp paletted) drgc source texture for GX in place: byte-swaps its 256-entry RGBA8888 palette, then reorders the linear image into GX 4x8 tiles through a temporary buffer. */ /* Prepares an 8-bit paletted (C8) drgc source texture for GX in place: byte-swaps the 256-entry RGBA8888 palette, then rewrites the linear image into GX 4x8 tiled order through a temporary copy. arg1 is unused (shared C4/C8 dispatch signature). */ void prepareC8TextureForGx(void *textureSource, int formatTag)
{
  void **textureData = *((void ***) (((char *) textureSource) + 0x2c));
  int width = *((int *) (((char *) textureSource) + 0x24));
  int height = *((int *) (((char *) textureSource) + 0x28));
  unsigned char *imageData = (unsigned char *) textureData[1];
  unsigned char *linearImage;
  unsigned char *paletteData = (unsigned char *) textureData[0];
  unsigned char swapByte;
  int paletteBlocks = (formatTag != 0) ? (128) : (128);
  int i;
  int x;
  for (i = 0; i < paletteBlocks; i++)
  {
    swapByte = paletteData[0]; paletteData[0] = paletteData[3]; paletteData[3] = swapByte;
    swapByte = paletteData[1]; paletteData[1] = paletteData[2]; paletteData[2] = swapByte & 0xFF;
    swapByte = paletteData[4]; paletteData[4] = paletteData[7]; paletteData[7] = swapByte;
    swapByte = paletteData[5]; paletteData[5] = paletteData[6]; paletteData[6] = swapByte;
    paletteData += 8;
  }

  fn_801282EC(0x20);
  linearImage = (unsigned char *) fn_8012850C((void *) (width * height), lbl_8034C5AC);
  memcpy(linearImage, imageData, width * height);
  for (i = 0; i < height; i++)
  {
    for (x = 0; x < width; x++)
    {
      imageData[(((((i / 4) * (width / 8)) + (x / 8)) * 32) + ((i % 4) * 8)) + (x % 8)] = linearImage[(i * width) + x] & 0xFF;
    }

  }

  fn_80128670(linearImage);
}

#pragma processor reset
void *fn_802D8A84(void *arg0, void *arg1) {
    struct TexHeader { char pad[0x24]; char obj[32]; };
    void *texture;
    void *obj = arg0;
    int width;
    int height;
    int bytes;
    int format;
    int count;
    char *dst;
    unsigned char ch;
    char *work = (char *)arg1;
    char *image;

    texture = *(void **)((char *)obj + 0x30);
    texture = texture != 0 ? texture : fn_802D7600(work);

    dst = (char *)texture;
    count = 0x20;
    goto copy_char;
count_down:
    count--;
    if (count > 0) {
        goto copy_char;
    }
    dst[-1] = 0;
    goto copied_name;
copy_char:
    ch = (unsigned char)*work;
    work++;
    *dst = (char)ch;
    dst++;
    if ((signed char)ch != 0) {
        goto count_down;
    }
copied_name:
    height = *(int *)((char *)obj + 0x28);
    width = *(int *)((char *)obj + 0x24);
    *(int *)((char *)texture + 0x70) = 0;
    *(int *)((char *)texture + 0xC4) = 0;
    GXGetTexBufferSize((unsigned short)width, (unsigned short)height, 0xE, 0, 1);
    bytes = height * width;
    image = *(char **)(*(char **)((char *)obj + 0x2C) + 4);
    *(char **)((char *)texture + 0xD0) = image;
    bytes = (int)((u32)bytes + ((u32)bytes >> 31)) >> 1;
    *(int *)((char *)texture + 0xD4) = bytes;
    DCFlushRange(image, bytes);

    format = *(int *)((char *)obj + 0x20);
    GXInitTexObj(((struct TexHeader *)texture)->obj, image, (unsigned short)width,
                 (unsigned short)height, 0xE, 1, 1,
                 (u32)((((format ^ 2) >> 1) - ((format ^ 2) & format))) >> 31);
    if ((u32)((((format ^ 2) >> 1) - ((format ^ 2) & format))) >> 31) {
        GXInitTexObjLOD((char *)texture + 0x24, 5, 1, lbl_80565018,
                        (float)(*(int *)((char *)obj + 0x20) - 1), lbl_8056501C, 1, 1, 0);
    }
    GXInvalidateTexAll();
    fn_802D7780(texture, obj);
    return texture;
}
/* Free the drgc texture-cache pool (an array of 0x1C2 DrTexRecord slots of
 * 0xF4 bytes) back to the heap and clear the global pointer. */
void drTexCacheShutdown(void) {
    fn_80128670(sDrTexRecordPool);
    sDrTexRecordPool = 0;
}

extern void fn_802D81C4(void *, int);
extern void prepareC8TextureForGx(void *, int);
#pragma processor 750
#pragma scheduling invalid_target
void fn_802D8DCC(void *arg0, int arg1) {
 unsigned char *p = *(unsigned char **)((char *)arg0 + 0x2C);
 unsigned char t;
 unsigned int kind;
t=p[0]; p[0]=p[3]; p[3]=t;
t=p[1]; (*(unsigned char **)((char *)arg0 + 0x2C))[1]=p[2]; p[2]=t;
if (*(int *)(p+0) != 0) *(unsigned char **)(p+0) = p + *(int *)(p+0);
t=p[4]; p[4]=p[7]; p[7]=t;
t=p[5]; p[5]=p[6]; p[6]=t;
if (*(int *)(p+4) != 0) *(unsigned char **)(p+4) = p + *(int *)(p+4);
t=p[8]; p[8]=p[11]; p[11]=t;
t=p[9]; p[9]=p[10]; p[10]=t;
if (*(int *)(p+8) != 0) *(unsigned char **)(p+8) = p + *(int *)(p+8);
kind=*(unsigned int *)arg0;
if (kind == 0x40 || kind == 0) fn_802D81C4(arg0,arg1);
else if (kind == 0x41 || kind == 1) fn_802D86BC(arg0,arg1);
}
extern void *fn_802D7B5C(void *, void *);
extern void *fn_802D7FA0(void *, void *);
extern void *fn_802D8A84(void *, void *);
extern void *fn_802D8C00(void *, void *);
extern void fn_802D9340(void *);
extern char lbl_8034C5C8[];
extern void *fn_802D7D98(void *, void *);
#pragma push
#pragma scheduling on
/* Create a texture for the named source record: dispatch on its drgc format id
   (enum DrTexFormat) to the matching creator, log an error for an unknown id,
   then flush the finished texture and return it. */
/* Create a drgc texture for the named source record by dispatching on its format id to the matching creator, logging unknown formats, then flush and return the texture. */ void *fn_802D8E9C(const void *source, void *nameArg) {
    void *texture = 0;
    int format = *(const int *)source;
    void *name = nameArg;
    if (format == 0x17) goto build_cmpr;
    if (format >= 0x17) goto check_modern;
    if (format == 0x10) goto build_cmpr;
    if (format >= 0x10) goto check_old_cmpr;
    if (format >= 0x02) goto check_old_rgb;
    if (format < 0) goto unknown_format;
    goto build_palette;
check_old_rgb:
    if (format < 0x04) goto build_rgba;
    goto unknown_format;
check_old_cmpr:
    if (format < 0x12) goto build_cmpr_i4;
    goto unknown_format;
check_modern:
    if (format == 0x44) goto build_cmpr_i4;
    if (format >= 0x44) goto check_modern_tail;
    if (format >= 0x42) goto build_cmpr;
    if (format < 0x40) goto unknown_format;
    goto build_palette;
check_modern_tail:
    if (format == 0x47) goto build_rgba;
    if (format < 0x47) goto build_linear;
    if (format >= 0x4C) goto unknown_format;
build_linear:
    texture = fn_802D7FA0((void *)source, name);
    goto done;
build_palette:
    texture = fn_802D7B5C((void *)source, name);
    goto done;
build_cmpr:
    texture = fn_802D8A84((void *)source, name);
    goto done;
build_cmpr_i4:
    texture = fn_802D8C00((void *)source, name);
    goto done;
build_rgba:
    texture = fn_802D7D98((void *)source, name);
    goto done;
unknown_format:
    Abend_Panic(lbl_8034C5C8, format, name);
done:
    fn_802D9340(texture);
    return texture;
}
#pragma pop
void fn_802D8FB4(void *texObj) {
    DrTexRecord *tex = (DrTexRecord *)texObj;

    /* Release a drgc texture: drain pending GX work if it was bound recently,
     * free its two CLUT allocations and its slot/resource handle, then clear it
     * from whichever of the three cached active-texture slots points at it. */
    if (tex->bindCount != 0 &&
        (unsigned int)(lbl_8055FD2C - tex->lastBoundFrame) >= 0xFFFFFF00U) {
        gxDrawSyncAlarm();
    }
    if (tex->rgbClut != 0) {
        fn_80128670(tex->rgbClut);
    }
    if (tex->alphaClut != 0) {
        fn_80128670(tex->alphaClut);
    }
    drTexRecordFree(texObj);
    if (lbl_8055FE18 == texObj) {
        lbl_8055FE18 = 0;
    }
    if (lbl_8055FE1C == texObj) {
        lbl_8055FE1C = 0;
    }
    if (lbl_8055FE20 == texObj) {
        lbl_8055FE20 = 0;
    }
}

extern unsigned int lbl_8055FD2C;
extern void *lbl_8055FE1C;
extern void *lbl_8055FE20;
extern void gxDrawSyncAlarm(void);

/* Return 1 if any texture slot in the drgc pool has no owner (inUse == 0), else 0. */
int fn_802D9068(void) {
    DrTexRecord *slot = (DrTexRecord *)sDrTexRecordPool;
    int slotIndex = 0;
    while (slotIndex < DRTEX_SLOT_COUNT) {
        if (slot->inUse == 0) return 1;
        slot = (DrTexRecord *)((char *)slot + DRTEX_SLOT_STRIDE);
        slotIndex++;
    }
    return 0;
}

/* Reserve a drgc texture slot for the "handle" texture (name used in the out-of-textures message). */
void fn_802D9154(void) {
    fn_802D7600(lbl_8055D118);
}

extern void drTexRecordFree(void *);
void fn_802D915C(void *record) {
    /* Texture-manager entry point: release a drgc texture record (free its slot and resource handle) via the shared helper. */
    drTexRecordFree(record);
}

extern void drInvalidateVertexFormatCache(void);
extern void fn_802CFF5C(void *);
extern void fn_802CFFA4(unsigned int);
extern void GXLoadTlut(void *, int);
extern unsigned int gxRenderStateFlags;
extern unsigned char gAlphaCompareRef;
extern unsigned int lbl_8055FD30;
/* Bind a texture (and optional secondary texture/TLUT) to GX state and record it as the active primary texture. */ void gxBindTexture(void *texture) {
    char *tex = (char *)texture;
    /* Bind a texture (and optional secondary texture/T LUT) to GX state and record it as the active primary texture. */
    drInvalidateVertexFormatCache();
    lbl_8055FE18 = texture;
    fn_802CFF5C((void *)(*(unsigned int *)(tex + 0xE0) | (gxRenderStateFlags & ~0x14E)));
    fn_802CFFA4(*(unsigned int *)(tex + 0xDC));
    gAlphaCompareRef = *(unsigned char *)(tex + 0xE4);
    if (*(int *)(tex + 0x70) != 0) GXLoadTlut(tex + 0x64, 0);
    GXLoadTexObj(tex + 0x24, 0);
    if (*(unsigned char *)(tex + 0xCC) != 0) {
        if (*(int *)(tex + 0xC4) != 0) GXLoadTlut(tex + 0xB8, 1);
        GXLoadTexObj(tex + 0x78, 1);
    }
    *(volatile unsigned int *)(tex + 0xEC) = lbl_8055FD30;
    *(unsigned int *)(tex + 0xF0) += 1;
    gRenderRequest[8] = *(volatile unsigned char *)(tex + 0xCC);
}

extern void *lbl_8055FE1C;
extern void *lbl_8055FE20;
extern char lbl_8034C5F0[];
extern char lbl_8034C620[];
extern char lbl_8034C650[];
extern unsigned char gRenderRequest[12];
extern void Abend_Panic(const char *, ...);
extern void GXInitTexObjWrapMode(void *, int, int);
extern void GXLoadTexObj(void *, int);
extern void DCFlushRange(void *, unsigned int);
extern unsigned int GXGetTexObjTlut(void *);
extern void fn_802D78D4(void *, void *, unsigned int, unsigned int);
extern void GXInvalidateTexAll(void);
extern void fn_802D9230(void *);
/* Re-apply the active environment-map texture after a GX state reset: rebind
 * the cached record lbl_8055FE1C through fn_802D9230 to reload its GX slots. */
void fn_802D92B0(void) {
    fn_802D9230(lbl_8055FE1C);
}
/* Cache a drgc texture record as the active environment map, warn if it has a
 * CLUT, bind its primary and optional alpha GXTexObjs to TEX2/TEX4, and flag the
 * alpha stage in the render request block. */
void fn_802D9230(void *texRecord) {
    DrTexRecord *record;
    lbl_8055FE1C = texRecord;
    if (((DrTexRecord *)texRecord)->rgbClut != 0) Abend_Panic(lbl_8034C5F0, texRecord);
    record = (DrTexRecord *)texRecord;
    GXLoadTexObj(record->texObj, DRTEXMAP_ENV);
    if (record->hasAlphaTex != 0) GXLoadTexObj(record->alphaTexObj, DRTEXMAP_ENV_ALPHA);
    gRenderRequest[DRREQ_ENV_ALPHA_TEX] = record->hasAlphaTex;
}

extern void gxDrawSyncAlarm(void);
extern void fn_80128670(void *);
extern unsigned int lbl_8055FD2C;
/* Sets the active lightmap texture, validates it (no alpha channel or LUT), and loads it into GX texture slot 3. */
void fn_802D92B8(void *lightmap) {
    char *lightmapBytes;
    lbl_8055FE20 = lightmap;
    if (((unsigned char *)lightmap)[0xCC]) Abend_Panic(lbl_8034C620, lightmap);
    if (*(unsigned int *)((char *)lightmap + 0x70)) Abend_Panic(lbl_8034C650, lightmap);
    lightmapBytes = (char *)lightmap;
    GXInitTexObjWrapMode(lightmapBytes + 0x24, 0, 0);
    GXLoadTexObj(lightmapBytes + 0x24, 3);
}

/* Push a freshly created drgc texture out to memory so GX can read it: flush the
 * texel image, re-split the source RGBA8888 palette into the record's RGB565
 * and alpha CLUTs when it has one (fn_802D78D4, entry count from the primary
 * tlut object) and flush both palettes, then invalidate GX's whole texture
 * cache.  drCreateTexture (fn_802D8E9C) calls it on whatever its format
 * creator returned, including the 0 it returns on an unknown format. */
void fn_802D9340(void *record) {
    DrTexRecord *tex = (DrTexRecord *)record;
    unsigned int texelAddr;
    texelAddr = (unsigned int)tex->texelData;
    if (texelAddr != 0 && tex->texelSize != 0) {
        DCFlushRange((void *)texelAddr, tex->texelSize);
    }
    if (tex->rgbClut != 0 && tex->rgbClutSize != 0) {
        fn_802D78D4(tex->rgbClut, tex->alphaClut, (unsigned int)tex->srcClut,
                    GXGetTexObjTlut(&tex->tlutObj) & 0xFFFF);
        DCFlushRange(tex->rgbClut, tex->rgbClutSize);
    }
    if (tex->alphaClut != 0) {
        DCFlushRange(tex->alphaClut, tex->alphaClutSize);
    }
    GXInvalidateTexAll();
}

extern float lbl_80565018;
/* Constant getter: returns 0.0f (lbl_80565018). A no-op-style float stub whose
 * value callers such as fn_802C9A4C ignore. */
float fn_802D93E0(void) {
    return lbl_80565018;
}

extern void gxPrepareFrame(void);
extern int lbl_8055FE24;
/* Reset the GX state, then select `texObj` as the current texture object for the
 * GX texture-copy path (lbl_8055FE24); copyTextureToEFB consumes and clears it. */
/* Flush all pending GX state, then bind `texObj` as the current texture object for the texture-copy path; copyTextureToEFB consumes and clears the binding. */ void setTextureCopyObject(int texObj) {
    gxPrepareFrame();
    lbl_8055FE24 = texObj;
}

extern int GXGetTexObjMipMap(void *);
extern void *GXGetTexObjFmt(void *);
extern void GXCopyTex(void *, int);
extern void GXSetTexCopySrc(unsigned short, unsigned short, unsigned short, unsigned short);
extern void GXSetTexCopyDst(unsigned short, unsigned short, int, unsigned char);
extern void GXSetZMode(int, int, int);
extern void GXSetColorUpdate(int);
extern void gxMarkAllStateDirty(void);
#pragma opt_propagation off
/* Copy the currently bound texture (lbl_8055FE24) into the EFB, then clear the binding: take the copy size from the texture object's wrap fields, set up the GX texture-copy source/destination, force depth test on with colour writes, copy with a depth clear, and reset lbl_8055FE24 to zero. */ void copyTextureToEFB(void)
{
  unsigned int zero;
  void *texObj;
  long long width;
  unsigned int height;
  gxPrepareFrame();
  texObj = ((char *) lbl_8055FE24) - (-0x24);
  width = GXGetTexObjWrapS(texObj) & 0xFFFF;
  height = GXGetTexObjWrapT(texObj) & 0xFFFF;
  zero = 0;
  GXSetTexCopySrc((0, zero), zero, width, height);
  GXSetTexCopyDst(width, height, GXGetTexObjMipMap(texObj), zero);
  GXSetZMode(1, 7, 1);
  GXSetColorUpdate(1);
  GXCopyTex(GXGetTexObjFmt(texObj), 1);
  lbl_8055FE24 = zero;
  gxMarkAllStateDirty();
}
extern void *sDrTexRecordPool;
extern char lbl_8034C5B8[];
extern void *fn_8012850C(void *, void *);
/* Returns the currently bound primary texture object, or NULL when none is bound. */
void* fn_802D94DC(void) {
    return lbl_8055FE18;
}

extern float lbl_80565028;
#pragma push
#pragma processor 750
#pragma paired off
#pragma paired_single off
#pragma use_lmw_stmw off
#pragma unroll off
void fn_802D94E4(void *arg0, void *arg1, void *arg2, float farg0) {
    struct TexWrap { u8 pad[0x24]; u8 tex; } *t0 = arg0;
    struct TexWrap *t1 = arg1;
    struct TexWrap *t2 = arg2;
    unsigned int *dst, *src1, *src2;
    int wrapS, wrapT, count, i;
    unsigned int blend, inv;
    unsigned int *invs = &inv;
    unsigned int a, b;
    unsigned int c0, c1, c2, c3, out;
    wrapS = GXGetTexObjWrapS(&t0->tex);
    wrapT = GXGetTexObjWrapT(&t0->tex);
    count = (wrapT * wrapS * 16) / 32;
    dst = (unsigned int *)((char *)GXGetTexObjFmt(&t0->tex) - 0x40000000);
    src1 = (unsigned int *)((char *)GXGetTexObjFmt(&t1->tex) - 0x40000000);
    src2 = (unsigned int *)((char *)GXGetTexObjFmt(&t2->tex) - 0x40000000);
    blend = (unsigned int)(lbl_80565028 * farg0);
    inv = 256 - blend;
    for (i = 0; i < count; i++) {
        a = *src1;
        src1++;
        b = *src2;
        src2++;
        c0 = inv * (a & 255) + (b & 255) * blend;
        a >>= 8;
        b >>= 8;
        c1 = inv * (a & 255) + (b & 255) * blend;
        a >>= 8;
        b >>= 8;
        c2 = inv * (a & 255) + (b & 255) * blend;
        c3 = inv * ((a >> 8) & 255) + ((b >> 8) & 255) * blend;
        out = c0 >> 8;
        out |= c1 & 0xFFFFFF00;
        out |= (c2 << 8) & 0xFFFF0000;
        out |= (c3 << 16) & 0xFF000000;
        *dst = out;
        dst++;
    }
}
#pragma pop

#pragma opt_common_subs off
void fn_802D9628(register void *arg0, register int arg1, register int arg2, register int arg3) {
    #pragma opt_common_subs off
    register int wrap;
    register int mip;
    int base;
    int tile;
    int fmt;
    unsigned int ysign;
    unsigned int yoff;
    unsigned int xsign;
    unsigned int xoff;
    int pixel;
    unsigned int value;
    mip = GXGetTexObjMipMap((char *)arg0 + 0x24);
    wrap = GXGetTexObjWrapS((char *)arg0 + 0x24) & 0xFFFF;
    GXGetTexObjWrapT((char *)arg0 + 0x24);
    fmt = (int)GXGetTexObjFmt((char *)arg0 + 0x24);
    base = fmt - 0x40000000;
    if (mip == 0) {
        tile = arg1 / 8 + (arg2 / 8) * (wrap / 8);
        base += tile << 5;
        ysign = (unsigned int)arg2 >> 31;
        yoff = (arg2 << 29) - ysign;
        xoff = arg1 << 29;
        xsign = (unsigned int)arg1 >> 31;
        xoff -= xsign;
        pixel = (int)((((xoff << 3) | (xoff >> 29)) + xsign +
                       ((((yoff << 3) | (yoff >> 29)) + ysign) * 8)) * 4) / 8;
        value = (unsigned char)arg3;
        if ((arg1 & 1) == 0) {
            unsigned char old = *(unsigned char *)(base + pixel);
            *(unsigned char *)(base + pixel) = (unsigned char)((value & 0xF0) | (old & 0x0F));
        } else {
            unsigned char old = *(unsigned char *)(base + pixel);
            *(unsigned char *)(base + pixel) = (unsigned char)(((value >> 4) & 0x0F) | (old & 0xF0));
        }
    }
}
#pragma opt_common_subs reset

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma opt_common_subs off
int fn_802D972C(register void *arg0, register int arg1, register int arg2) {
    register int wrap;
    register int mip;
    int base;
    int tile;
    unsigned int ysign;
    unsigned int yoff;
    unsigned int xsign;
    unsigned int xoff;
    register int pixel;
    unsigned int value;
    int doubled;
    mip = GXGetTexObjMipMap((char *)arg0 + 0x24);
    wrap = GXGetTexObjWrapS((char *)arg0 + 0x24) & 0xFFFF;
    GXGetTexObjWrapT((char *)arg0 + 0x24);
    base = (int)GXGetTexObjFmt((char *)arg0 + 0x24) - 0x40000000;
    if (mip == 0) {
        tile = arg1 / 8 + (arg2 / 8) * (wrap / 8);
        base += tile << 5;
        ysign = (unsigned int)arg2 >> 31;
        yoff = (arg2 << 29) - ysign;
        xoff = arg1 << 29;
        xsign = (unsigned int)arg1 >> 31;
        xoff -= xsign;
        pixel = (int)((((xoff << 3) | (xoff >> 29)) + xsign + ((((yoff << 3) | (yoff >> 29)) + ysign) * 8)) * 4) / 8;
        if ((arg1 & 1) == 0) {
            value = (*(unsigned char *)(base + pixel) >> 4) & 0xF;
        } else {
            value = *(unsigned char *)(base + pixel) & 0xF;
        }
        doubled = value | (value * 0x10);
        return (doubled << 24) | ((doubled << 8) | doubled | (doubled << 16));
    }
    if (mip == 6) {
        char *p;
        tile = arg1 / 4 + (arg2 / 4) * (wrap / 4);
        base += tile << 6;
        ysign = (unsigned int)arg2 >> 31;
        yoff = (arg2 << 30) - ysign;
        xoff = arg1 << 30;
        xsign = (unsigned int)arg1 >> 31;
        xoff -= xsign;
        pixel = (int)((((xoff << 2) | (xoff >> 30)) + xsign + ((((yoff << 2) | (yoff >> 30)) + ysign) * 4)) * 0x10) / 8;
        p = (char *)pixel;
        p += base;
        value = *(unsigned short *)p;
        return (*(unsigned short *)(p + 0x20) & ~0xFFFF0000) | (value << 16);
    }
    return 0;
}
#pragma pop
extern void DCFlushRange(void *, unsigned int);
extern unsigned int GXGetTexBufferSize(unsigned short, unsigned short, unsigned int, int, unsigned char);
extern void GXInitTexObj(void *, void *, unsigned short, unsigned short, int, int, int, unsigned int);
extern void GXInitTexObjLOD(void *, int, int, float, float, float, int, int, int);
extern float lbl_80565018;
extern float lbl_8056501C;
extern double lbl_80565020;

#pragma opt_propagation off
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void *fn_802D8C00(void *arg0, void *arg1)
{
  void *obj;
  int w;
  short h;
  unsigned char *p;
  obj = fn_802D8A84(arg0, arg1);
  w = *((int *) (((char *) arg0) + 0x24));
  h = *((int *) (((char *) arg0) + 0x28));
  *((volatile unsigned char *) (((char *) obj) + 0xCC)) = 1;
  GXGetTexBufferSize((unsigned short) w, (unsigned short) h, 0xE, 0, 1);
  p = *((unsigned char **) ((*((unsigned char **) (((char *) arg0) + 0x2C))) + 8));
  DCFlushRange(p, (w * h) / 2);
  {
    int b;
    int a;
    int fmt = *((int *) (((char *) arg0) + 0x20));
    u32 lod;
    b = fmt ^ 2;
    a = b >> 1;
    b &= fmt;
    lod = ((u32) (a - b)) >> 31;
    GXInitTexObj(((char *) obj) + 0x78, p, (unsigned short) w, (unsigned short) h, 0, 1, 1, lod);
    if (lod != 0)
    {
      float conv = (float) ((*((int *) (((char *) arg0) + 0x20))) - 1);
      GXInitTexObjLOD((char *) (((u32) obj) + 0x78), 5, 1, lbl_80565018, conv, lbl_8056501C, 0, 1, 0);
    }
  }
  fn_802D7780(obj, arg0);
  return obj;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Allocate the drgc texture cache's "texture_list" pool of DRTEX_SLOT_COUNT
 * DrTexRecord slots, zero every slot, and clear the bound-texture globals. */
void fn_802D8D1C(void) {
    int byteOffset;
    int entryIndex;

    lbl_8055FE24 = 0;
    lbl_8055FE20 = 0;
    lbl_8055FE1C = 0;
    lbl_8055FE18 = 0;
    sDrTexRecordPool = fn_8012850C((void *)(DRTEX_SLOT_COUNT * DRTEX_SLOT_STRIDE), &lbl_8034C5B8);

    entryIndex = 0;
    byteOffset = 0;
    do {
        memset((char *)sDrTexRecordPool + byteOffset, 0, DRTEX_SLOT_STRIDE);
        entryIndex++;
        byteOffset += DRTEX_SLOT_STRIDE;
    } while (entryIndex < DRTEX_SLOT_COUNT);
}
#pragma pop

