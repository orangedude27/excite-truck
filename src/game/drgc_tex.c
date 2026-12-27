// drgc_tex — GC texture creation ("drgc/tex:", DRTEXPLACEHOLDER).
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
extern unsigned int gGxPrevDrawSyncCount;
extern void *gEnvMapTexRecord;
extern void *gLightmapTexRecord;
extern void gxDrawSyncAlarm(void);
// Code of main that had no source file yet: decomp.wtf gave it this one.
extern char sUnrecognizedTexFormatMsg[];
extern void Abend_Panic(const char *, ...);
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char gRenderRequest[12];
extern void GXLoadTexObj(void *, int);
extern void freeNewArrayBlock(void *);
extern void *sDrTexRecordPool;
extern void *gActiveTexRecord;
extern void drDebugDumpTexSlots(void);
extern void Abend_Log(const char *, ...);
extern void Abend_Panic(const char *, ...);
extern char sDumpingTexturesHeader[];
extern char sTexSlotLogFormat[];
extern char sDrOutOfTexturesMsg[];
extern unsigned short GXGetTexObjWrapS(void *);
extern unsigned short GXGetTexObjWrapT(void *);
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern char lbl_8055D110[4];
extern void *operatorNewArray(void *, void *);
extern char sDrHandleTexName[4];
extern void *drAllocTexSlot(void *queue);
extern char lbl_8034C4F8[];
extern char lbl_8034C528[];
extern void selectHeapRing(void);
extern void *taggedMemAlloc(void *, int);
extern char lbl_8034C4DC[];
extern char lbl_8034C4E8[];
extern void setHeapPendingSize(int);
extern void GXInitTexObjCI(void *, void *, unsigned short, unsigned short, int, int, int, int, int);
extern void GXInitTlutObj(void *, void *, int, unsigned short);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Debug-dump every in-use drgc texture slot: index, entry pointer and S/T wrap modes. */
void drDebugDumpTexSlots(void) {
    int byteOffset;
    int index;
    unsigned char *texEntry;
    unsigned short wrapT;

    Abend_Log(sDumpingTexturesHeader);
    index = 0;
    byteOffset = 0;
    do {
        texEntry = (unsigned char *)sDrTexRecordPool + byteOffset;
        if (texEntry[0x20] != 0) {  /* slot in use */
            wrapT = GXGetTexObjWrapT(texEntry + 0x24) & 0xFFFF;
            Abend_Log(sTexSlotLogFormat, index, texEntry,
                      (unsigned short)GXGetTexObjWrapS(texEntry + 0x24), wrapT);
        }
        index++;
        byteOffset += 0xF4;  /* size of a texture record */
    } while (index < 0x1C2);
}
#pragma pop

#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Allocate a free drgc texture-cache slot from the sDrTexRecordPool pool (0x1C2 entries of 0xF4 bytes): clear and mark the first unused slot in use, or dump the table and panic with the requester's name if none are free. */
void *drAllocTexSlot(void *requesterName) {
    /* Hand out a free slot of the drgc texture table (sDrTexRecordPool, DRTEX_SLOT_COUNT
       slots of DRTEX_SLOT_STRIDE bytes): clear the first unused slot and mark it in use,
       or dump the table and panic with the requester's name when none is free. */
    unsigned char *slot;
    int index;

    slot = (unsigned char *)sDrTexRecordPool;
    for (index = 0; index < 0x1C2; index++) {
        if (slot[0x20] == 0) {          /* slot not owned yet */
            memset(slot, 0, 0xF4);
            slot[0x20] = 1;             /* mark it in use */
            return slot;
        }
        slot += 0xF4;
    }
    drDebugDumpTexSlots();
    Abend_Panic(sDrOutOfTexturesMsg, requesterName);
    return 0;
}
#pragma pop

/* drgc texture format ids: the word at +0x00 of the source texture record that
 * drCreateTexture switches on to pick a creator.  The 0x40.. run is the set the
 * game ships content in; the small ids are the older spelling of the same formats
 * that switch still accepts (2 RGB565, 3 RGBA8, 0x10/0x11 CMPR+I4, 0x17 CMPR).
 * The GX format each one is built in is noted. */
enum DrTexFormat {
    DRTEX_OLD_RGB565 = 2,   /* GX_TF_RGB565, drCreateColorTexture */
    DRTEX_OLD_RGBA8 = 3,    /* GX_TF_RGBA8,  drCreateColorTexture */
    DRTEX_OLD_CMPR_I4 = 0x10,    /* drCreateCmprI4Texture (0x11 as well) */
    DRTEX_OLD_CMPR = 0x17,       /* GX_TF_CMPR, drCreateCmprTexture */
    DRTEX_C4 = 0x40,        /* GX_TF_C4,   drCreatePaletteTexture (palette + 4bpp tiles) */
    DRTEX_C8 = 0x41,        /* GX_TF_C8,   drCreatePaletteTexture */
    DRTEX_CMPR = 0x42,      /* GX_TF_CMPR, drCreateCmprTexture, no alpha */
    DRTEX_CMPR_A = 0x43,    /* GX_TF_CMPR, drCreateCmprTexture, alpha block */
    DRTEX_CMPR_I4 = 0x44,   /* drCreateCmprI4Texture: CMPR + a second I4 texture */
    DRTEX_RGB565 = 0x45,    /* GX_TF_RGB565, drCreateLinearTexture/drCreateColorTexture */
    DRTEX_RGB5A3 = 0x46,    /* GX_TF_RGB5A3, drCreateLinearTexture */
    DRTEX_RGBA8 = 0x47,     /* GX_TF_RGBA8,  drCreateColorTexture */
    DRTEX_I4 = 0x48,        /* GX_TF_I4,  drCreateLinearTexture */
    DRTEX_I8 = 0x49,        /* GX_TF_I8,  drCreateLinearTexture */
    DRTEX_IA4 = 0x4A,       /* GX_TF_IA4, drCreateLinearTexture */
    DRTEX_IA8 = 0x4B,       /* GX_TF_IA8, drCreateLinearTexture */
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
 * drAllocTexSlot hands out a free one and drTexRecordFree frees it): the runtime
 * texture record the format creators drCreateTexture dispatches to build.
 * Only the fields this TU touches are named; the two GX object pairs are 0x40
 * and 0xC bytes apart, matching GXInitTexObj()/GXInitTlutObj(). */
#define DRTEX_SLOT_COUNT 0x1C2 /* number of DrTexRecord slots in sDrTexRecordPool */
#define DRTEX_SLOT_STRIDE 0xF4 /* byte stride between consecutive slots */
#define DRTEX_RECENT_BIND_AGE 0xFFFFFF00U /* (unsigned)(gGxPrevDrawSyncCount - lastBoundFrame) >= this means the record was bound within the last 256 draw syncs */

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
    unsigned int blendMode;   /* at 0xDC: 16-bit GX blend mode applied when the record is bound (setRequestedBlendMode802D3ECC) */
    unsigned int stateFlags;  /* at 0xE0: render-state flags word OR'd over gxRenderStateFlags on bind;
                                 bit1 z source, bit2 z compare on, bit3 CPU-lit surface path (drgc_surf),
                                 bit6 force-alpha path, bit8 TEV alpha from the texture (GX_CA_TEXA) */
    unsigned char alphaRef;   /* at 0xE4: alpha-compare reference used when the record is bound (gAlphaCompareRef) */
    char pad_E5[0x03];        /* at 0xE5..0xE7 */
    void *resourceHandle;     /* at 0xE8: owned texel buffer (a MemAlloc block), freed when the slot is released */
    unsigned int lastBoundFrame; /* at 0xEC: GX draw-sync count when last bound (gGxDrawSyncCount) */
    unsigned int bindCount;      /* at 0xF0: number of times this record has been GX-bound */
} DrTexRecord;

/* Source texture descriptor handed to the format creators (drCreateTexture's
 * first argument): the image plus the sampler/render state drApplyTexDescState
 * copies into the DrTexRecord it builds. */
typedef struct DrTexDesc {
    unsigned int format;      /* at 0x00: drgc tex format id in the low byte (enum DrTexFormat) */
    unsigned int allocFlag;   /* at 0x04: 3 = creators allocate their own texel buffer */
    unsigned int pad_08;      /* at 0x08 */
    unsigned int blendMode;   /* at 0x0C: 16-bit GX blend mode recorded on the new record */
    unsigned int wrapMode;    /* at 0x10: bit0 S wrap, bit1 T wrap (0 GX_REPEAT, 1 GX_MIRROR) */
    unsigned int depthFlags;  /* at 0x14: bit0 z compare on, bit1 z source; all three set = CPU-lit path */
    unsigned int stateFlags;  /* at 0x18: bit1 force nearest filter, bit2 force-alpha state bit */
    unsigned char alphaRef;   /* at 0x1C: alpha-compare reference */
} DrTexDesc;

/* The GX texture map the setters below bind a record's two GXTexObjs to
 * (GXLoadTexObj's second argument): the base pass takes TEX0 and its alpha
 * plane TEX1, the environment map TEX2 and its alpha plane TEX4, the lightmap
 * TEX3, which is not allowed an alpha plane at all. */
enum DrTexMap {
    DRTEXMAP_BASE = 0,        /* gxBindTexture: base texture */
    DRTEXMAP_BASE_ALPHA = 1,  /* gxBindTexture: its alpha plane */
    DRTEXMAP_ENV = 2,         /* setEnvMapTexture: environment map */
    DRTEXMAP_LIGHTMAP = 3,    /* setLightmapTexture: lightmap */
    DRTEXMAP_ENV_ALPHA = 4    /* setEnvMapTexture: the envmap's alpha plane */
};

/* Byte 0x0B of the render request block gRenderRequest (the state the setters
 * hand to the pipeline builder buildDefaultTevPipeline/gxApplyRenderRequest, which keeps the last
 * applied copy at gAppliedRenderRequest): the texture bound as environment map ships a
 * second, alpha-plane texture, so the pass needs its extra stage. */
#define DRREQ_ENV_ALPHA_TEX 0x0B

#pragma dont_inline on
/* Marks a drgc texture record slot free and releases its external resource handle, if any. */
/* Free a drgc texture record slot: clear its inUse flag and release its owned MemAlloc texel buffer, if any. */ void drTexRecordFree(void *record) {
    extern void freeRingAllocBlock(s32);
    s32 resourceHandle;

    resourceHandle = *(s32 *)((u8 *)record + 0xE8);
    *(s8 *)((u8 *)record + 0x20) = 0;
    if (resourceHandle != 0) {
        freeRingAllocBlock(resourceHandle);
        *(s32 *)((u8 *)record + 0xE8) = 0;
    }
}
#pragma dont_inline reset

#pragma scheduling invalid_target
#pragma dont_inline on
/* Does this drgc texture format carry an alpha channel?  1 = yes: drApplyTexDescState
 * then sets the 0x100 bit of the texture's draw-state word (+0xE0), which is
 * what makes the texture stage take TEV alpha from the texture (GX_CA_TEXA in
 * the TEV pipeline builder buildDefaultTevPipeline).  Paletted formats count as alpha
 * because their CLUT entries carry it; the CMPR pair splits on the alpha block
 * (DRTEX_CMPR_A vs DRTEX_CMPR), and DRTEX_CMPR_I4 keeps its alpha in the second
 * (I4) texture, so the primary one reports none.  The legacy ids 0 and 1 abort
 * before this code, so only the 0x40.. set reaches it; an id the switch does
 * not know panics with sUnrecognizedTexFormatMsg. */
int drTexFormatHasAlpha(int texFormat) {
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
    Abend_Panic(sUnrecognizedTexFormatMsg, texFormat);
    return 1;
}
#pragma dont_inline reset

#pragma push
#pragma scheduling invalid_target
/* Copy a source texture descriptor's sampler/render state into a fresh DrTexRecord:
 * wrap and filter both GX texture objects, then the blend mode, alpha reference
 * and the render-state flags word applied when the record is bound. */
void drApplyTexDescState(void *recordRaw, const void *descSrc)
{
    DrTexRecord *record = (DrTexRecord *) recordRaw;
    const DrTexDesc *desc = (const DrTexDesc *) descSrc;
  u32 wrap = desc->wrapMode;
  u32 t = (wrap >> 1) & 1;
  int wrapS = wrap & 1;
  int wrapT = (-t | t) >> 31;
  if ((desc->stateFlags & 2) == 0)
  {
    GXInitTexObjFilter(record->texObj, 0, 0);
    if (record->hasAlphaTex != 0)
    {
      GXInitTexObjFilter(record->alphaTexObj, 0, 0);
    }
  }
  GXInitTexObjWrapMode(record->texObj, wrapS, wrapT);
  if (record->hasAlphaTex != 0)
  {
    GXInitTexObjWrapMode(record->alphaTexObj, wrapS, wrapT);
  }
  record->blendMode = desc->blendMode;
  record->alphaRef = desc->alphaRef;
  record->stateFlags = 0;
  if (desc->depthFlags & 1)
  {
    record->stateFlags |= 4;
  }
  if (desc->depthFlags & 2)
  {
    record->stateFlags |= 2;
  }
  if (desc->depthFlags == 7)
  {
    record->stateFlags |= 8;
  }
  if (desc->stateFlags & 4)
  {
    record->stateFlags |= 0x40;
  }
  if (drTexFormatHasAlpha(desc->format & 0xFF) != 0)
  {
    record->stateFlags |= 0x100;
  }
}
#pragma pop

#pragma push
#pragma dont_inline on
void convertPaletteToCluts(void *rgbIn, void *alphaIn, unsigned int srcIn, unsigned int countIn)
{
    unsigned short __repair_narrow_0;
    union Pixel
    {
      unsigned int word;
      unsigned char c[4];
    };
    unsigned short *rgb = (unsigned short *) rgbIn;
    unsigned short *alpha = (unsigned short *) alphaIn;
    unsigned int *src = (unsigned int *) srcIn;
    int n = (unsigned short) ((int) countIn);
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
void *drCreatePaletteTexture(void *sourceDesc, void *sourceName) {
    /* Create a paletted (C4/C8) texture record: reuse or allocate a slot, copy the name,
     * build the RGB565 and alpha CLUTs from the source RGBA8888 palette, and init both
     * GXTexObjs (the second, alpha-plane object shares the same texel data). */
    int clutEntries;
    int nameCount;
    int clutBytes;
    int srcClut;
    char *cursor;
    int width;
    int height;
    char *srcData;
    unsigned char ch;
    int texelBytes;
    unsigned int format;
    char *name = (char *)sourceName;
    void *desc = sourceDesc;
    int isCi4 = 1;
    void *record;

    format = *(unsigned int *)desc;
    if (format != 0 && format != DRTEX_C4) {
        isCi4 = 0;
    }
    record = *(void **)((char *)desc + 0x30);
    record = record != 0 ? record : drAllocTexSlot(name);

    nameCount = 0x20;
    cursor = (char *)record;
    goto copy_char;
count_down:
    nameCount--;
    if (nameCount > 0) {
        goto copy_char;
    }
    cursor[-1] = 0;
    goto copied_name;
copy_char:
    ch = (unsigned char)*name;
    name++;
    *cursor = (char)ch;
    cursor++;
    if ((signed char)ch != 0) {
        goto count_down;
    }
copied_name:
    clutEntries = 0x100;
    if (isCi4 != 0) {
        clutEntries = 0x10;
    }
    srcClut = *(int *)(*(char **)((char *)desc + 0x2C));
    setHeapPendingSize(0x20);
    clutBytes = clutEntries * 2;
    *(void **)((char *)record + 0x70) = operatorNewArray((void *)clutBytes, lbl_8034C4DC);
    setHeapPendingSize(0x20);
    cursor = (char *)operatorNewArray((void *)clutBytes, lbl_8034C4E8);
    *(void **)((char *)record + 0xC4) = cursor;
    *((char *)record + 0xCC) = 1;
    *(int *)((char *)record + 0xD8) = srcClut;
    *(int *)((char *)record + 0x74) = clutBytes;
    convertPaletteToCluts(*(void **)((char *)record + 0x70), cursor, srcClut, clutEntries);
    DCFlushRange(*(void **)((char *)record + 0x70), *(unsigned int *)((char *)record + 0x74));
    GXInitTlutObj((char *)record + 0x64, *(void **)((char *)record + 0x70), 1, (unsigned short)clutEntries);
    *(int *)((char *)record + 0xC8) = clutBytes;
    DCFlushRange(*(void **)((char *)record + 0xC4), clutBytes);
    GXInitTlutObj((char *)record + 0xB8, *(void **)((char *)record + 0xC4), 0, (unsigned short)clutEntries);
    width = *(int *)((char *)desc + 0x24);
    height = *(int *)((char *)desc + 0x28);
    GXGetTexBufferSize((unsigned short)width, (unsigned short)height, (unsigned int)(isCi4 ? (void *)8 : (void *)9), 0, 1);
    srcData = *(char **)((char *)desc + 0x2C);
    cursor = *(char **)(srcData + 4);
    *(char **)((char *)record + 0xD0) = cursor;
    texelBytes = (width * height) / ((isCi4 != 0) + 1);
    *(int *)((char *)record + 0xD4) = texelBytes;
    DCFlushRange(cursor, texelBytes);
    GXInitTexObjCI((char *)record + 0x24, *(void **)(srcData + 4), (unsigned short)width, (unsigned short)height, (int)(isCi4 ? (void *)8 : (void *)9), 1, 1, 0, 0);
    GXInitTexObjCI((char *)record + 0x78, *(void **)(srcData + 4), (unsigned short)width, (unsigned short)height, (int)(isCi4 ? (void *)8 : (void *)9), 1, 1, 0, 1);
    GXInvalidateTexAll();
    drApplyTexDescState(record, desc);
    return record;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling reset
void *drCreateColorTexture(void *objSrc, void *nameSrc)
{
    void *texture;
    void *obj = objSrc;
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
    char *name = (char *) nameSrc;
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
      default:
        goto got_texture;
  
    case 0:
        goto alloc_texture;
  
      }
  
    alloc_texture:
    texture = drAllocTexSlot(name);
  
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
      selectHeapRing();
      setHeapPendingSize(0x80);
      buf = (char *) taggedMemAlloc(lbl_8034C528, (int) size);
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
    lod = (mult > 2);
    GXInitTexObj(((char *) texture) + 0x24, buf, (unsigned short) width, (unsigned short) height, format, 1, 1, lod);
    if (lod != 0)
    {
      GXInitTexObjLOD((char *) (((unsigned int) texture) + 0x24), 5, 1, lbl_80565018, (float) ((*((int *) (((char *) obj) + 0x20))) - 1), lbl_8056501C, 1, 1, 0);
    }
    GXInvalidateTexAll();
    drApplyTexDescState(texture, obj);
    return texture;
  }
extern int stricmp(const char *, const char *);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Build a GX texture from a linear drgc source record: pick the GX pixel format and
   bytes-per-texel divisor from the format id, copy the name into the texture slot,
   flush the image, init the GX tex obj (with LOD params when mipmapped) and return it. */
void *drCreateLinearTexture(void *source, void *name)
{
  char *texture;
  int format = -1;
  char *obj = (char *) source;
  int divisor = -1;
  char *base = sDumpingTexturesHeader;
  int width;
  int height;
  char *work = (char *) name;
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
  texture = drAllocTexSlot(work);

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
  data = *((char **) (*((char **) (obj + 0x2C)) + 4));
  *((int *) (texture + 0x70)) = 0;
  *((int *) (texture + 0xC4)) = 0;
  *((char *) (texture + 0xCC)) = 0;
  count = ((width * height) * 8) / divisor;
  *((char **) (texture + 0xD0)) = data;
  *((int *) (texture + 0xD4)) = count;
  DCFlushRange(data, count);
  mult = (*((int *) (obj + 0x20)) > 2);
  GXInitTexObj(texture + 0x24, data, (unsigned short) width, (unsigned short) height, format, 1, 1, mult);
  height = *((int *) (obj + 0x20));
  if (mult != 0)
  {
    if (stricmp(texture, base + 0x104) == 0)
    {
      Abend_Log(base + 0x114, texture);
      height = 4;
    }
  }
  if (mult != 0)
  {
    GXInitTexObjLOD((char *) (((u32) texture) + 0x24), 5, 1, lbl_80565018, (float) (height - 1), lbl_8056501C, 1, 1, 0);
  }
  GXInvalidateTexAll();
  drApplyTexDescState(texture, obj);
  return texture;
}
#pragma pop

#pragma pop

#pragma use_lmw_stmw off
/* Prepares a 4-bit paletted (C4) drgc source texture for GX in place: nibble-swaps the
   packed image, byte-swaps its 16-entry RGBA8888 palette, then rewrites the linear image
   into GX 2x4 tiled order through a temporary copy. formatTag is unused (shared dispatch). */
void prepareC4TextureForGx(void *textureSource, int formatTag) {
  unsigned char *s2 = *((unsigned char **) (((char *) textureSource) + 0x2C));
  unsigned char *p = *((unsigned char **) ((*((unsigned char **) (((char *) textureSource) + 0x2C))) + 4));
  int height = *((int *) (((char *) textureSource) + 0x28));
  unsigned char *q;
  int width = *((int *) (((char *) textureSource) + 0x24));
  unsigned char *line;
  unsigned char *tmp;
  int n = ((*((int *) (((char *) textureSource) + 0x28))) * width) / 2;
  int y;
  short halfw;
  int size;
  int i = 0;
  unsigned char *d = p;
  int x;
  if (n > 0)
  {
    for (; i < n; i++)
    {
      *d = (unsigned char) (((*d) >> 4) | ((*d) << 4));
      d++;
    }

  }
  q = *((unsigned char **) s2);
  for (i = 0; i < 4; i++)
  {
    unsigned char t;
    t = q[0]; q[0] = q[3]; q[3] = t;
    t = q[1]; q[1] = q[2]; q[2] = t;
    t = q[4]; q[4] = q[7]; q[7] = t;
    t = q[5]; q[5] = ((((((((((q[6] & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF; q[6] = t;
    q += 0x10;
  }

  setHeapPendingSize(0x20);
  size = (halfw = ((unsigned short) width) / 2) * height;
  tmp = (unsigned char *) operatorNewArray((void *) size, lbl_8055D110);
  memcpy(tmp, p, (unsigned int) size);
  for (y = 0; (0 + 1) <= (height & 0xFFFFu); y++)
  {
    line = tmp + (y * halfw);
    for (x = 0; x < ((char) halfw); x++)
    {
      do
      {
        p[(((((y / 8) * (halfw / 4)) + (x / 4)) * 32) + ((y % 8) * 4)) + (x % 4)] = *(line++);
      }
      while (0 != 0);
    }

  }

  freeNewArrayBlock(tmp);
}
#pragma unroll reset
extern char lbl_8034C5AC[];
/* Prepares an 8-bit paletted (C8) drgc source texture for GX in place: byte-swaps the
   256-entry RGBA8888 palette, then rewrites the linear image into GX 4x8 tiled order
   through a temporary copy. formatTag is unused (shared C4/C8 dispatch signature). */
void prepareC8TextureForGx(void *textureSource, int formatTag)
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

  setHeapPendingSize(0x20);
  linearImage = (unsigned char *) operatorNewArray((void *) (width * height), lbl_8034C5AC);
  memcpy(linearImage, imageData, width * height);
  for (i = 0; i < height; i++)
  {
    for (x = 0; x < width; x++)
    {
      imageData[(((((i / 4) * (width / 8)) + (x / 8)) * 32) + ((i % 4) * 8)) + (x % 8)] = linearImage[(i * width) + x] & 0xFF;
    }

  }

  freeNewArrayBlock(linearImage);
}

#pragma processor gekko
/* Build a GX texture from a compressed (CMPR, 0xE) drgc source record: reuse or allocate
    the texture slot, copy the name in, flush the half-size image, init the GX tex obj
    (with LOD params when mipmapped) and return the slot. */
void *drCreateCmprTexture(void *source, void *name) {
    struct TexHeader { char pad[0x24]; char obj[32]; };
    void *texture;
    int width;
    int height;
    int bytes;
    int format;
    int lod;
    int count;
    char *dst;
    unsigned char ch;
    char *work = (char *)name;
    char *image;

    texture = *(void **)((char *)source + 0x30);
    texture = texture != 0 ? texture : drAllocTexSlot(work);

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
    width = *(int *)((char *)source + 0x24);
    height = *(int *)((char *)source + 0x28);
    *(int *)((char *)texture + 0x70) = 0;
    *(int *)((char *)texture + 0xC4) = 0;
    GXGetTexBufferSize((unsigned short)width, (unsigned short)height, 0xE, 0, 1);
    image = *(char **)(*(char **)((char *)source + 0x2C) + 4);
    *(char **)((char *)texture + 0xD0) = image;
    bytes = (width * height) / 2;
    *(int *)((char *)texture + 0xD4) = bytes;
    DCFlushRange(image, bytes);

    format = *(int *)((char *)source + 0x20);
    lod = (format > 2);
    GXInitTexObj(((struct TexHeader *)texture)->obj, image, (unsigned short)width,
                 (unsigned short)height, 0xE, 1, 1, lod);
    if (lod != 0) {
        GXInitTexObjLOD((char *)texture + 0x24, 5, 1, lbl_80565018,
                        (float)(*(int *)((char *)source + 0x20) - 1), lbl_8056501C, 1, 1, 0);
    }
    GXInvalidateTexAll();
    drApplyTexDescState(texture, source);
    return texture;
}
/* Free the drgc texture-cache pool (an array of 0x1C2 DrTexRecord slots of
 * 0xF4 bytes) back to the heap and clear the global pointer. */
void drTexCacheShutdown(void) {
    freeNewArrayBlock(sDrTexRecordPool);
    sDrTexRecordPool = 0;
}

extern void prepareC4TextureForGx(void *, int);
extern void prepareC8TextureForGx(void *, int);
#pragma processor 603
/* Endian-fix the pointer/size pairs inside a drgc source record's data block, then
   dispatch on the record's format id to the C4 or C8 in-place GX preparer. */
void drPrepareTexRequest(void *source, int formatTag) {
  unsigned char *p = *(unsigned char **)((char *)source + 0x2C);
  unsigned char t;
  unsigned int kind;
t=p[0]; p[0]=p[3]; p[3]=t;
t=p[1]; (*(unsigned char **)((char *)source + 0x2C))[1]=p[2]; p[2]=t;
if (*(int *)(p+0) != 0) *(unsigned char **)(p+0) = p + *(int *)(p+0);
t=p[4]; p[4]=p[7]; p[7]=t;
t=p[5]; p[5]=p[6]; p[6]=t;
if (*(int *)(p+4) != 0) *(unsigned char **)(p+4) = p + *(int *)(p+4);
t=p[8]; p[8]=p[11]; p[11]=t;
t=p[9]; p[9]=p[10]; p[10]=t;
if (*(int *)(p+8) != 0) *(unsigned char **)(p+8) = p + *(int *)(p+8);
kind=*(unsigned int *)source;
if (kind == 0x40 || kind == 0) prepareC4TextureForGx(source,formatTag);
else if (kind == 0x41 || kind == 1) prepareC8TextureForGx(source,formatTag);
}
extern void *drCreatePaletteTexture(void *, void *);
extern void *drCreateLinearTexture(void *, void *);
extern void *drCreateCmprTexture(void *, void *);
extern void *drCreateCmprI4Texture(void *, void *);
extern void drFlushTexture(void *);
extern char sDrTexUnknownTypeFmt[];
extern void *drCreateColorTexture(void *, void *);
#pragma push
#pragma scheduling on
/* Create a drgc texture for the named source record: dispatch on its format id
   (enum DrTexFormat) to the matching creator, panic on an unknown id, then flush
   the finished texture and return it. */
void *drCreateTexture(const void *source, void *nameArg) {
    void *texture = 0;
    int format = *(const int *)source;
    void *name = nameArg;
    if (format == DRTEX_OLD_CMPR) goto build_cmpr;       /* legacy 0x17 CMPR */
    if (format >= DRTEX_OLD_CMPR) goto check_modern;
    if (format == DRTEX_OLD_CMPR_I4) goto build_cmpr;    /* legacy 0x10 */
    if (format >= DRTEX_OLD_CMPR_I4) goto check_old_cmpr;
    if (format >= DRTEX_OLD_RGB565) goto check_old_rgb;  /* legacy 2/3 RGB */
    if (format < 0) goto unknown_format;
    goto build_palette;                                  /* legacy 0/1 C4/C8 */
check_old_rgb:
    if (format < 0x04) goto build_rgba;
    goto unknown_format;
check_old_cmpr:
    if (format < 0x12) goto build_cmpr_i4;              /* legacy 0x11 too */
    goto unknown_format;
check_modern:
    if (format == DRTEX_CMPR_I4) goto build_cmpr_i4;
    if (format >= DRTEX_CMPR_I4) goto check_modern_tail;
    if (format >= DRTEX_CMPR) goto build_cmpr;
    if (format < DRTEX_C4) goto unknown_format;
    goto build_palette;
check_modern_tail:
    if (format == DRTEX_RGBA8) goto build_rgba;
    if (format < DRTEX_RGBA8) goto build_linear;
    if (format >= DRTEX_FMT_4C) goto unknown_format;
build_linear:
    texture = drCreateLinearTexture((void *)source, name);
    goto done;
build_palette:
    texture = drCreatePaletteTexture((void *)source, name);
    goto done;
build_cmpr:
    texture = drCreateCmprTexture((void *)source, name);
    goto done;
build_cmpr_i4:
    texture = drCreateCmprI4Texture((void *)source, name);
    goto done;
build_rgba:
    texture = drCreateColorTexture((void *)source, name);
    goto done;
unknown_format:
    Abend_Panic(sDrTexUnknownTypeFmt, format, name);
done:
    drFlushTexture(texture);
    return texture;
}
#pragma pop
void drFreeTexture(void *texObj) {
    DrTexRecord *tex = (DrTexRecord *)texObj;

    /* Release a drgc texture: drain pending GX work if it was bound recently,
     * free its two CLUT allocations and its slot/resource handle, then clear it
     * from whichever of the three cached active-texture slots points at it. */
    if (tex->bindCount != 0 &&
        (unsigned int)(gGxPrevDrawSyncCount - tex->lastBoundFrame) >= DRTEX_RECENT_BIND_AGE) {
        gxDrawSyncAlarm();
    }
    if (tex->rgbClut != 0) {
        freeNewArrayBlock(tex->rgbClut);
    }
    if (tex->alphaClut != 0) {
        freeNewArrayBlock(tex->alphaClut);
    }
    drTexRecordFree(texObj);
    if (gActiveTexRecord == texObj) {
        gActiveTexRecord = 0;
    }
    if (gEnvMapTexRecord == texObj) {
        gEnvMapTexRecord = 0;
    }
    if (gLightmapTexRecord == texObj) {
        gLightmapTexRecord = 0;
    }
}

extern unsigned int gGxPrevDrawSyncCount;
extern void *gEnvMapTexRecord;
extern void *gLightmapTexRecord;
extern void gxDrawSyncAlarm(void);

/* Return 1 if any texture slot in the drgc pool has no owner (inUse == 0), else 0. */
/* Scan the drgc texture pool: return 1 if any slot is unused (inUse == 0), else 0. */ int drTexPoolHasFreeSlot(void) {
    DrTexRecord *record = (DrTexRecord *)sDrTexRecordPool;
    int i = 0;
    while (i < DRTEX_SLOT_COUNT) {
        if (record->inUse == 0) return 1;
        record = (DrTexRecord *)((char *)record + DRTEX_SLOT_STRIDE);
        i++;
    }
    return 0;
}

/* Reserve a drgc texture slot for the "handle" texture (name used in the out-of-textures message). */
/* Reserve a drgc texture slot for the handle texture (sDrHandleTexName names the requester in the out-of-textures panic). */ void drAllocHandleTexSlot(void) {
    drAllocTexSlot(sDrHandleTexName);
}

extern void drTexRecordFree(void *);
/* Thunk into the drgc texture manager: frees a texture record slot via drTexRecordFree from the texture.c entry-release path. */ void drTexRecordFreeThunk(void *record) {
    /* Texture-manager entry point: release a drgc texture record (free its slot and resource handle) via the shared helper. */
    drTexRecordFree(record);
}

extern void drInvalidateVertexFormatCache(void);
extern void setGxRenderStateFlags(void *);
extern void setRequestedBlendMode802D3ECC(unsigned int);
extern void GXLoadTlut(void *, int);
extern unsigned int gxRenderStateFlags;
extern unsigned char gAlphaCompareRef;
extern unsigned int gGxDrawSyncCount;
/* Bind a texture (and optional secondary texture/TLUT) to GX state and record it as the active primary texture. */ void gxBindTexture(void *texture) {
    char *tex = (char *)texture;
    /* Bind a texture (and optional secondary texture/T LUT) to GX state and record it as the active primary texture. */
    drInvalidateVertexFormatCache();
    gActiveTexRecord = texture;
    setGxRenderStateFlags((void *)(*(unsigned int *)(tex + 0xE0) | (gxRenderStateFlags & ~0x14E)));
    setRequestedBlendMode802D3ECC(*(unsigned int *)(tex + 0xDC));
    gAlphaCompareRef = *(unsigned char *)(tex + 0xE4);
    if (*(int *)(tex + 0x70) != 0) GXLoadTlut(tex + 0x64, 0);
    GXLoadTexObj(tex + 0x24, 0);
    if (*(unsigned char *)(tex + 0xCC) != 0) {
        if (*(int *)(tex + 0xC4) != 0) GXLoadTlut(tex + 0xB8, 1);
        GXLoadTexObj(tex + 0x78, 1);
    }
    *(volatile unsigned int *)(tex + 0xEC) = gGxDrawSyncCount;
    *(unsigned int *)(tex + 0xF0) += 1;
    gRenderRequest[8] = *(volatile unsigned char *)(tex + 0xCC);
}

extern void *gEnvMapTexRecord;
extern void *gLightmapTexRecord;
extern char lbl_8034C5F0[];
extern char sLightmapAlphaPanicMsg[];
extern char sLightmapLutPanicMsg[];
extern unsigned char gRenderRequest[12];
extern void Abend_Panic(const char *, ...);
extern void GXInitTexObjWrapMode(void *, int, int);
extern void GXLoadTexObj(void *, int);
extern void DCFlushRange(void *, unsigned int);
extern unsigned int GXGetTexObjTlut(void *);
extern void convertPaletteToCluts(void *, void *, unsigned int, unsigned int);
extern void GXInvalidateTexAll(void);
extern void setEnvMapTexture(void *);
/* Re-apply the active environment-map texture after a GX state reset: rebind
 * the cached record gEnvMapTexRecord through setEnvMapTexture to reload its GX slots. */
/* Re-applies the cached environment-map record (gEnvMapTexRecord) after a GX state reset, e.g. from gxInitRenderState. */ void reapplyEnvMapTexture(void) {
    setEnvMapTexture(gEnvMapTexRecord);
}
/* Cache a drgc texture record as the active environment map, reject records with a
 * CLUT, bind its primary and optional alpha GXTexObjs to TEX2/TEX4, and flag the
 * alpha stage in the render request block. */
void setEnvMapTexture(void *texRecord) {
    DrTexRecord *record;
    gEnvMapTexRecord = texRecord;
    if (((DrTexRecord *)texRecord)->rgbClut != 0) Abend_Panic(lbl_8034C5F0, texRecord);
    record = (DrTexRecord *)texRecord;
    GXLoadTexObj(record->texObj, DRTEXMAP_ENV);
    if (record->hasAlphaTex != 0) GXLoadTexObj(record->alphaTexObj, DRTEXMAP_ENV_ALPHA);
    gRenderRequest[DRREQ_ENV_ALPHA_TEX] = record->hasAlphaTex;
}

extern void gxDrawSyncAlarm(void);
extern void freeNewArrayBlock(void *);
extern unsigned int gGxPrevDrawSyncCount;
/* Sets the active lightmap texture, validates it (no alpha channel or LUT), and loads it into GX texture slot 3. */
/* Install a lightmap texture record: reject an alpha channel (+0xCC) or LUT data (+0x70), then set clamp wrap modes and load its GX texture object (+0x24) into slot 3. */ void setLightmapTexture(void *lightmap) {
    char *texObj;
    gLightmapTexRecord = lightmap;
    if (((unsigned char *)lightmap)[0xCC]) Abend_Panic(sLightmapAlphaPanicMsg, lightmap);
    if (*(unsigned int *)((char *)lightmap + 0x70)) Abend_Panic(sLightmapLutPanicMsg, lightmap);
    texObj = (char *)lightmap;
    GXInitTexObjWrapMode(texObj + 0x24, 0, 0);
    GXLoadTexObj(texObj + 0x24, 3);
}

/* Push a freshly created drgc texture out to memory so GX can read it: flush the
 * texel image, re-split the source RGBA8888 palette into the record's RGB565
 * and alpha CLUTs when it has one (convertPaletteToCluts, entry count from the primary
 * tlut object) and flush both palettes, then invalidate GX's whole texture
   * cache.  drCreateTexture calls it on whatever its format
 * creator returned, including the 0 it returns on an unknown format. */
/* Flush a freshly created drgc texture to memory for GX: write back the texel image, split the source RGBA8888 palette into the record's RGB565 and alpha CLUTs (entry count from its TlutObj) and flush both, then invalidate GX's texture cache. */ void drFlushTexture(void *record) {
    DrTexRecord *tex = (DrTexRecord *)record;
    unsigned int texelAddr;
    texelAddr = (unsigned int)tex->texelData;
    if (texelAddr != 0 && tex->texelSize != 0) {
        DCFlushRange((void *)texelAddr, tex->texelSize);
    }
    if (tex->rgbClut != 0 && tex->rgbClutSize != 0) {
        convertPaletteToCluts(tex->rgbClut, tex->alphaClut, (unsigned int)tex->srcClut,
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
 * value callers such as setFloatStateStub ignore. */
/* Stub getter returning the 0.0f .sdata2 constant; its caller setFloatStateStub tail-branches here and ignores the value. */ float getZeroFloatStub(void) {
    return lbl_80565018;
}

extern void gxPrepareFrame(void);
extern int gBoundTexObj;
/* Reset the GX state, then select `texObj` as the current texture object for the
 * GX texture-copy path (gBoundTexObj); copyTextureToEFB consumes and clears it. */
/* Flush all pending GX state, then bind `texObj` as the current texture object for the texture-copy path; copyTextureToEFB consumes and clears the binding. */ void setTextureCopyObject(int texObj) {
    gxPrepareFrame();
    gBoundTexObj = texObj;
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
/* Copy the currently bound texture (gBoundTexObj) into the EFB, then clear the binding: take the copy size from the texture object's wrap fields, set up the GX texture-copy source/destination, force depth test on with colour writes, copy with a depth clear, and reset gBoundTexObj to zero. */ void copyTextureToEFB(void)
{
  unsigned int zero;
  void *texObj;
  long long width;
  unsigned int height;
  gxPrepareFrame();
  texObj = ((char *) gBoundTexObj) - (-0x24);
  width = GXGetTexObjWrapS(texObj) & 0xFFFF;
  height = GXGetTexObjWrapT(texObj) & 0xFFFF;
  zero = 0;
  GXSetTexCopySrc((0, zero), zero, width, height);
  GXSetTexCopyDst(width, height, GXGetTexObjMipMap(texObj), zero);
  GXSetZMode(1, 7, 1);
  GXSetColorUpdate(1);
  GXCopyTex(GXGetTexObjFmt(texObj), 1);
  gBoundTexObj = zero;
  gxMarkAllStateDirty();
}
extern void *sDrTexRecordPool;
extern char sTexRecordPoolTag[];
extern void *operatorNewArray(void *, void *);
/* Returns the currently bound primary texture object, or NULL when none is bound. */
/* Return the currently bound primary texture record (gActiveTexRecord), or NULL if none is bound. */ void* drGetActiveTexRecord(void) {
    return gActiveTexRecord;
}

extern float texBlendScale;
#pragma push
#pragma processor 750
#pragma paired off
#pragma paired_single off
#pragma use_lmw_stmw off
#pragma unroll off
/* Linearly blend two textures into a destination texture: each 32-bit word's four
 * 8-bit channels are interpolated with fixed-point weights 256*mix and 256-256*mix;
 * the word count (width*height/2) comes from the destination's wrap fields, which
 * store the size the way copyTextureToEFB reads them. */
/* Blends two textures into a destination texture: each 32-bit word's four 8-bit channels are interpolated with fixed-point weights 256*mix and 256-256*mix over width*height/2 words. */ void drBlendTextures(void *dstSlot, void *srcSlotA, void *srcSlotB, float mix)
{
  struct TexSlot
  {
    u8 pad[0x24];    // texture slot header; the GXTexObj lives at +0x24
    u8 tex;
  } *dstTex = dstSlot;
  struct TexSlot *srcTexA = srcSlotA;
  struct TexSlot *srcTexB = srcSlotB;
  unsigned int *dstWords;
  unsigned int *srcWordsA;
  unsigned int *srcWordsB;
  int width;
  int height;
  int wordCount;
  int i;
  unsigned int mixWeight;
  unsigned int invWeight;
  unsigned int wordA;
  unsigned int wordB;
  do
  {
    unsigned int c0;
    unsigned int c1;
    unsigned int c2;
    unsigned int out;
    unsigned int invWeightRaw;
    width = GXGetTexObjWrapS(&dstTex->tex);
    height = GXGetTexObjWrapT(&dstTex->tex);
    wordCount = ((height * width) * 16) / 32;
    dstWords = (unsigned int *) (((char *) GXGetTexObjFmt(&dstTex->tex)) - 0x40000000);
    srcWordsA = (unsigned int *) (((char *) GXGetTexObjFmt(&srcTexA->tex)) - 0x40000000);
    srcWordsB = (unsigned int *) (((char *) GXGetTexObjFmt(&srcTexB->tex)) - 0x40000000);
    mixWeight = (unsigned int) (texBlendScale * mix);  // texBlendScale is 256.0f
    invWeightRaw = 256 - mixWeight;
    invWeight = invWeightRaw;
    for (i = 0; i < wordCount; i++)
    {
      wordA = *srcWordsA;
      srcWordsA++;
      wordB = *srcWordsB;
      srcWordsB++;
      c0 = ((wordA & 255) * invWeight) + ((wordB & 255) * mixWeight);
      wordA >>= 8;
      wordB >>= 8;
      c1 = ((wordA & 255) * invWeight) + ((wordB & 255) * mixWeight);
      wordA >>= 8;
      wordB >>= 8;
      c2 = ((wordA & 255) * invWeight) + ((wordB & 255) * mixWeight);
      out = c0 >> 8;
      out |= c1 & 0xFFFFFF00;
      out |= (c2 << 8) & 0xFFFF0000;
      out |= (((((wordA >> 8) & 255) * invWeight) + (((wordB >> 8) & 255) * mixWeight)) << 16) & 0xFF000000;
      *dstWords = out;
      dstWords++;
    }

  }
  while (0);
}
#pragma pop

#pragma opt_common_subs off
/* Writes one 4-bit palette index (nibble) at texel (x, y) of a mip-0 C4 GX texture,
   merging it into the existing byte without disturbing the other nibble. */
void writeTexelNibble(register void *tex, register int x, register int y, register int nibble)
{
  register int mip;
  register int wrap;
  int tile;
  int pixel;
  unsigned int value;
  int base;
  unsigned char temp;
  mip = GXGetTexObjMipMap(((char *) tex) + 0x24);
  wrap = GXGetTexObjWrapS(((char *) tex) + 0x24) & (0xFFFF & 0xFFu);
  GXGetTexObjWrapT(((char *) tex) + 0x24);
  base = ((int) GXGetTexObjFmt(((char *) tex) + 0x24)) - 0x40000000;
  if (mip == 0)
  {
    tile = (x / 8) + ((y / 8) * (wrap / 8));
    base += tile << 5;
    pixel = (((x % 8) + ((y % 8) * 8)) * 4) / 8;
    temp = (unsigned char) nibble;
    value = temp;
    if ((x & 1) == 0)
    {
      unsigned char old = *((unsigned char *) (pixel + base));
      *((unsigned char *) (pixel + base)) = (unsigned char) ((value & 0xF0) | (old & 0x0F));
    }
    else
    {
      unsigned char old = *((unsigned char *) (pixel + base));
      *((unsigned char *) (pixel + base)) = (unsigned char) (((value >> 4) & 0x0F) | (old & 0xF0));
    }
  }
}
#pragma opt_common_subs reset

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma opt_common_subs off
/* Reads one 4-bit palette index at texel (x, y) of a C4 GX texture and expands it to
   a full RGBA8888 word; mip level 6 reads the 16-bit I4 format instead. */
int drSampleTexture(register void *tex, register int x, register int y)
{
  register int wrap;
  register int mip;
  int base;
  int tile;
  int pixel;
  unsigned int value;
  int doubled;
  mip = GXGetTexObjMipMap(((char *) tex) + 0x24);
  wrap = (0, GXGetTexObjWrapS(((char *) tex) + 0x24) & 0xFFFF);
  GXGetTexObjWrapT(((char *) tex) + 0x24);
  base = ((int) GXGetTexObjFmt(((char *) tex) + 0x24)) - 0x40000000;
  if (!mip)
  {
    int off = (x / 8) + ((y / 8) * (wrap / 8));
    int addr = base + (off << 5);
    pixel = ((((x % 8) + ((y % 8) * 8)) * 4) / 8) & 0xFFu;
    if ((x & 1) == 0)
    {
      value = ((*((unsigned char *) (pixel + addr))) >> 4) & 0xF;
    }
    else
    {
      value = (*((unsigned char *) (pixel + addr))) & 0xF;
    }
    doubled = value | (value * 0x10);
    return (doubled << 24) | (((doubled << 8) | doubled) | (doubled << 16));
  }
  if (mip == 6)
  {
    char *p;
    tile = (x / 4) + ((y / 4) * (wrap / 4));
    base += tile << 6;
    p = (char *) ((((x % 4) + ((y % 4) * 4)) * 0x10) / 8);
    p += base;
    value = *((unsigned short *) p);
    return ((*((unsigned short *) (p + 0x20))) & (~0xFFFF0000)) | (value << 16);
  }
  return x * 0;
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
/* Build a GX texture from a 4-bit compressed (CMPR I4) drgc source record: create the
   CMPR texture first, then re-init a second tex obj over the record's I4 image plane
   (with LOD params when the format id says mipmapped) and return the slot. */
void *drCreateCmprI4Texture(void *source, void *name)
{
  void *obj;
  int w;
  short h;
  unsigned char *p;
  obj = drCreateCmprTexture(source, name);
  w = *((int *) (((char *) source) + 0x24));
  h = *((int *) (((char *) source) + 0x28));
  *((volatile unsigned char *) (((char *) obj) + 0xCC)) = 1;
  GXGetTexBufferSize((unsigned short) w, (unsigned short) h, 0xE, 0, 1);
  p = *((unsigned char **) ((*((unsigned char **) (((char *) source) + 0x2C))) + 8));
  DCFlushRange(p, (w * h) / 2);
  {
    int b;
    int a;
    int fmt = *((int *) (((char *) source) + 0x20));
    u32 lod;
    b = fmt ^ 2;
    a = b >> 1;
    b &= fmt;
    lod = ((u32) (a - b)) >> 31;
    GXInitTexObj(((char *) obj) + 0x78, p, (unsigned short) w, (unsigned short) h, 0, 1, 1, lod);
    if (lod != 0)
    {
      float conv = (float) ((*((int *) (((char *) source) + 0x20))) - 1);
      GXInitTexObjLOD((char *) (((u32) obj) + 0x78), 5, 1, lbl_80565018, conv, lbl_8056501C, 0, 1, 0);
    }
  }
  drApplyTexDescState(obj, source);
  return obj;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Allocate the drgc texture cache's "texture_list" pool of DRTEX_SLOT_COUNT
 * DrTexRecord slots, zero every slot, and clear the bound-texture globals. */
/* Allocate the drgc texture cache's "texture_list" pool of DrTexRecord slots from the game heap, zero every slot, and clear the bound-texture state globals. */ void drTexRecordPoolInit(void) {
    int slotOffset;
    int slotIndex;

    gBoundTexObj = 0;
    gLightmapTexRecord = 0;
    gEnvMapTexRecord = 0;
    gActiveTexRecord = 0;
    sDrTexRecordPool = operatorNewArray((void *)(DRTEX_SLOT_COUNT * DRTEX_SLOT_STRIDE), &sTexRecordPoolTag);

    slotIndex = 0;
    slotOffset = 0;
    do {
        memset((char *)sDrTexRecordPool + slotOffset, 0, DRTEX_SLOT_STRIDE);
        slotIndex++;
        slotOffset += DRTEX_SLOT_STRIDE;
    } while (slotIndex < DRTEX_SLOT_COUNT);
}
#pragma pop

