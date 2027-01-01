// texture — textures + SimpleHeap ("texture: create %s in scene").
// Recovered TU window 0x802CA0E4..0x802CCB84+thunk (see docs/attribution_analysis.md).
// Static-init thunk fn_802CCB84 (+ .ctors slot 0x802ED5AC) remains in
// auto/text_802CCB84_.c pending a promotion pass.
#include <macros.h>
extern char sDiscardingName[];
extern void Abend_Panic(const char *, ...);
extern char textureStrings[];
extern char texMsgBadExtractionName[];
extern void *jumptable_8034B794[];
extern char sTexCreateSceneLog[];
extern int defaultTextureName;
extern int DrawList_isOutsideScene(void);
extern int drCreateTexture(void *, unsigned int);
extern int nullTextureName;
extern int texListHeapName;
extern int operatorNewArray(int, int *);
extern void createTextureManager(void);
extern void Abend_Log(const char *, ...);
extern int setLightmapTexture(int);
extern int lightmapTextureSlot;
extern char sTextureStillInUseMsg[];
void releaseTextureRef(int);
void destroyTextureManager(void);
int freeNewArrayBlock(int);
int buildTextureArchiveName(void *, int, int);
int openResourceStream(void *, int, int *);
int getResourceSizeAligned(void);
int loadPoolReleaseObject(int);

#pragma push
#pragma small_data on
DECL_SECTION(".sdata") extern int gTextureSlotTable;
DECL_SECTION(".sdata") extern int gDefaultTextureSlot;
DECL_SECTION(".sdata") extern int gActiveTextureSlot;
void drFreeTexture(void);
void gxBindTexture(int, int);
void cpulightSetTexture(int, int);
#pragma small_data off
#pragma pop

extern char gTextureUpdateEnabled;
extern float lbl_80564F30;
#pragma scheduling invalid_target
extern void RegisterTextureByName(int, int);
extern void *operatorNew(int, void *);
extern int lbl_8055D080;
/* SimpleHeap: the small first-fit heap the texture manager owns (same layout as the
 * SimpleHeap in video.c). One 0x10-byte header owns two block lists; every block
 * carries a 0xABCFEED0 signature and the user pointer sits at block + 0x10. */
typedef struct SimpleHeapBlock {
    /* +0x00 */ unsigned int magic;              /* 0xABCFEED0 */
    /* +0x04 */ unsigned int size;               /* usable bytes after the header */
    /* +0x08 */ struct SimpleHeapBlock *next;
    /* +0x0C */ struct SimpleHeap *heap;         /* heap this block came from */
} SimpleHeapBlock;

typedef struct SimpleHeap {
    /* +0x00 */ unsigned char enabled;           /* set once the free block exists */
    unsigned char pad[3];
    /* +0x04 */ unsigned int alignMask;          /* allocation alignment (0x7F here) */
    /* +0x08 */ SimpleHeapBlock *freeList;       /* free blocks */
    /* +0x0C */ SimpleHeapBlock *allocList;      /* blocks handed out */
} SimpleHeap;
/* Initialize the texture subsystem: create the texture manager, allocate and clear
   the 512-entry texture-slot table, register the built-in null and lightmap
   textures, then bind the lightmap's GX texture object. */
void initTextureState(void) {
    char *strings = textureStrings;
    int slotOffset;
    int slotIndex;
    int textureSlot;
    register int lightmapRecord;

    gTextureSlotTable = operatorNewArray(0x9800, &texListHeapName);
    createTextureManager();
    slotIndex = 0;
    slotOffset = 0;
    do {
        memset((void *)(gTextureSlotTable + slotOffset), 0, 0x4C);
        slotIndex++;
        slotOffset += 0x4C;
    } while (slotIndex < 0x200);
    gActiveTextureSlot = -2;
    textureSlot = ((int (*)(int, int))RegisterTextureByName)(nullTextureName, 0);
    gDefaultTextureSlot = textureSlot;
    if (textureSlot == -1)
        Abend_Panic(strings + 0x40, nullTextureName);
    textureSlot = ((int (*)(int, int))RegisterTextureByName)((int)(strings + 0x60), 0);
    lightmapTextureSlot = textureSlot;
    if (textureSlot != -1) {
        Abend_Log(strings + 0x6C);
        lightmapRecord = gTextureSlotTable;
        lightmapRecord += lightmapTextureSlot * 0x4C;
        setLightmapTexture(*(int *)(lightmapRecord + 0x28));
        return;
    }
    Abend_Log(strings + 0x88);
}

/* Shut down the texture system, the counterpart of initTextureState: release the
 * built-in lightmap and default texture handles, panic if any of the 512
 * 0x4C-byte texture slots is still in use, then destroy the texture manager and
 * free the slot table. */
void shutdownTextureState(void) {
    int slotOffset;
    int slotIndex;
    if (lightmapTextureSlot != -1) {
        releaseTextureRef(lightmapTextureSlot);
        lightmapTextureSlot = -1;
    }
    releaseTextureRef(gDefaultTextureSlot);
    gDefaultTextureSlot = -1;
    slotIndex = 0;
    slotOffset = 0;
    do {
        if (*(int *)(gTextureSlotTable + slotOffset) != 0)
            Abend_Panic(sTextureStillInUseMsg, slotIndex, gTextureSlotTable + slotOffset + 4);
        slotIndex++;
        slotOffset += 0x4C;
    } while (slotIndex < 0x200);
    destroyTextureManager();
    freeNewArrayBlock(gTextureSlotTable);
    gTextureSlotTable = 0;
}
#pragma scheduling on
/* Return the texture-object pointer stored at +0x28 of the given 0x4C-byte texture slot record. */
int getTextureSlotTexObj(int slotIndex) {
    int slotOffset = slotIndex * 0x4C;
    int *textureSlots = (int *)gTextureSlotTable;
    return *(int *)((char *)textureSlots + slotOffset + 0x28);
}

extern char *gameStrrchr(char *, int); /* strchr */
extern char tm0Suffix;              /* ".tm0": suffix of a texture archive member's name */
/* Build the texture-archive member name "<srcName, minus extension>.tm0" in dst,
   truncating both copies to fit capacity bytes; returns dst. */
int buildTextureArchiveName(void *dst, int capacity, int srcName) {
    int remaining = capacity;
    char *name = (char *)dst;
    const char *src = (const char *)srcName;
    const char *suffix;
    char *cursor;
    char *dot;

    {
        int copyCapacity = capacity;
        char *copyDst = name;
        while ((signed char)(*copyDst++ = *src++) != 0) {
            if (--copyCapacity <= 0) {
                copyDst[-1] = 0;
                break;
            }
        }
    }

    dot = gameStrrchr(name, '.'); /* cut the name at its extension */
    *dot = 0;
    suffix = &tm0Suffix;
    cursor = name;
    while ((signed char)*cursor != 0) {
        --remaining;
        ++cursor;
    }
    if (remaining > 0) {
        while ((signed char)(*cursor++ = *suffix++) != 0) {
            if (--remaining <= 0) {
                cursor[-1] = 0;
                break;
            }
        }
    }
    return (int)name;
}

/* Get the size of the "TEX " resource for the named texture, or 0 if absent. */
int getTextureResourceSize(int textureName) {
#define OpenResource openResourceStream
#define GetResourceSize getResourceSizeAligned
#define CloseResource loadPoolReleaseObject
    char archiveName[0x20];
    int resourceHandleOut;
    int resourceSize;
    int resourceHandle;
    resourceSize = 0;
    buildTextureArchiveName(archiveName, 0x20, textureName);
    resourceHandle = OpenResource(archiveName, 0x54455820, &resourceHandleOut);
    if (resourceHandle != 0) {
        resourceSize = GetResourceSize();
        CloseResource(resourceHandle);
    }
    return resourceSize;
#undef OpenResource
#undef GetResourceSize
#undef CloseResource
}

#pragma use_lmw_stmw off
/* Pack a texture descriptor into the 0x34-byte request drCreateTexture consumes:
   word 0 carries the packed format/size bytes, word 1 the value, words 9-10 the
   descriptor's halves, and word 2 the wrap/filter flags derived from the second
   mode argument. */
int buildTexRequest(void *requestOut, int desc, int srcWord, int flags, int param4) {
    register unsigned char *src = (unsigned char *)desc;
    register int value = srcWord;
    register int mode1 = flags;
    register int mode2 = param4;
    register int *dst = (int *)requestOut;
    unsigned char c5, c12, c4, c7, c6, c10;
    unsigned short h12, h0, h2;
    
    
  
    memset(requestOut, 0, 0x34);
    c5 = src[5];
    c12 = src[0xB];
    c4 = src[4];
    c7 = src[7];
    c6 = src[6];
    h12 = *(unsigned short *)(src + 0xC);
    c10 = src[0xA];
    h0 = *(unsigned short *)src;
    h2 = *(unsigned short *)(src + 2);
    srcWord = *(int *)(src + 0x14);
    flags = c12 & 1;
    dst[2] = flags;
    dst[0] = c5 & 0x7F;
    dst[3] = h12;
    dst[4] = c6;
    dst[5] = c7;
    __repair_rows: { dst[6] = c12;
    *(unsigned char *)((char *)requestOut + 0x1C) = c10;
    dst[1] = value;
    dst[11] = srcWord;
    dst[9] = h0;
    dst[10] = h2;
    dst[8] = (signed char)c4;
    dst[12] = mode1;
    if (mode2 == 2) {
        flags |= 1;
        dst[2] = flags;
    } else if (mode2 == 6) {
        flags |= 2;
        dst[2] = flags;
    } else if (mode2 == 5) {
        flags |= 4;
        dst[2] = flags;
    } }
if (0) goto __repair_rows;
}
#pragma dont_inline on
// Creates a texture from a descriptor and name, logging creation to the current scene when needed.
/* Build a texture request from a descriptor, log the name in the scene unless it is the default, then create the texture. */ /* Build a texture-creation request from a descriptor and name, log it in the scene unless it is the default name, then create the texture. */ int createNamedTexture(int desc, int name, int isRenderTarget, int createParam, int param4) {
    char request[0x34];
    if (DrawList_isOutsideScene() == 0 && (unsigned int)name != (unsigned int)defaultTextureName)
        Abend_Log(sTexCreateSceneLog, name);
    buildTexRequest(request, desc, isRenderTarget == 1 ? 3 : 1, createParam, param4);
    return drCreateTexture(request, name);
}
#pragma dont_inline reset
#pragma use_lmw_stmw on

extern void drPrepareTexRequest(void *, int);
/* Byte-swap helpers for converting a big-endian "TEX " resource header in place. */
static inline void swap16(unsigned char *p) {
    unsigned char t = p[0];
    p[0] = p[1];
    p[1] = t;
}
static inline void swap32(unsigned char *p) {
    unsigned char t = p[0];
    p[0] = p[3];
    p[3] = t;
    t = p[1];
    p[1] = p[2];
    p[2] = t;
}
#pragma push
#pragma auto_inline off
/* Byte-swap and relocate a loaded "TEX " resource header in place once (the 0x80
 * flag at +5 marks it converted), then build a texture request from it and
 * dispatch texture creation via drPrepareTexRequest. */
/* Byte-swap and relocate a loaded big-endian "TEX " resource header in place once (0x80 guard at +5), then build a texture request and dispatch creation via drPrepareTexRequest. */ void prepareTextureResource(void *texData, int texturePath, int value, int flags) {
    unsigned char *header = (unsigned char *)texData;
    char request[0x34];
    if ((header[5] & 0x80) == 0) {
        swap32(header + 0x14);
        swap16(header + 0);
        swap16(header + 2);
        swap16(header + 0xC);
        *(int *)(header + 0x14) = (int)((unsigned char *)texData + *(int *)(header + 0x14));
        buildTexRequest(request, (int)texData, 0, value, flags);
        drPrepareTexRequest(request, texturePath);
        header[5] |= 0x80;
    }
}
#pragma pop
extern int getResourceData(const char *, int *, int *, signed char *, unsigned char *);
extern char sTextureMisalignedMsg[];
extern char sTextureBadVersionMsg[];
extern void prepareTextureResource(void *, int, int, int);
#pragma scheduling invalid_target
/* Loads a 'TEX ' resource by path, panics on misalignment or wrong version, and prepares the header when byte-swapped. */ /* Load a "TEX " texture resource by path, verify 128-byte alignment and version 15, and byte-swap/initialize the loaded header when newly loaded. */ int loadTextureResource(int texturePath, int flags) {
    unsigned int version;
    int dataSize;
    signed char newlyLoaded = 0;
    unsigned char swapEndian = 0;
    int textureData;
    textureData = ((int (*)(int, int, unsigned int *, int *, signed char *, unsigned char *))getResourceData)(texturePath, 0x54455820, &version, &dataSize, &newlyLoaded, &swapEndian);
    if (textureData != 0) {
        if ((textureData & 0x7F) != 0)
            Abend_Panic(sTextureMisalignedMsg, texturePath, textureData);
        if (version != 0xF)
            Abend_Panic(sTextureBadVersionMsg, texturePath, version);
        if (swapEndian != 0)
            prepareTextureResource((void *)textureData, texturePath, 0, flags);
    }
    return textureData;
}
#pragma scheduling on
/* Return the MMT_* material-type name string for a material type id (15 names, plus "<unknown>" for out-of-range ids). */
char *getMaterialTypeName(unsigned int matType) {
    char *nameTable = textureStrings;
    switch (matType) {
    case 0: return nameTable + 0x140;   /* MMT_BASELAYER */
    case 1: return nameTable + 0x150;   /* MMT_BASELAYER_WITH_SIMPLE_SPECULAR */
    case 2: return nameTable + 0x174;   /* MMT_CHROME */
    case 3: return nameTable + 0x180;   /* MMT_ENVLAYER */
    case 4: return nameTable + 0x190;   /* MMT_DECAL_LAYER */
    case 5: return nameTable + 0x1A0;   /* MMT_DECAL_ENVLAYER */
    case 6: return nameTable + 0x1B4;   /* MMT_ZWRITE */
    case 7: return nameTable + 0x1C0;   /* MMT_GLASS */
    case 8: return nameTable + 0x1CC;   /* MMT_GLASS_ENVLAYER */
    case 9: return nameTable + 0x1E0;   /* MMT_GLASS_DECAL */
    case 10: return nameTable + 0x1F0;  /* MMT_GLASS_DECAL_ENVLAYER */
    case 11: return nameTable + 0x20C;  /* MMT_DIRT_LAYER */
    case 12: return nameTable + 0x21C;  /* MMT_INVALID */
    case 13: return nameTable + 0x228;  /* MMT_UNTEXTURED_BASELAYER */
    case 14: return nameTable + 0x244;  /* MMT_UNKNOWN */
    default: return nameTable + 0x250;  /* "<unknown>" */
    }
}

#pragma dont_inline textureCompatAlwaysOk
/* Default texture-compatibility callback used by findOrAllocTextureSlot (called through an
 * int(*)(int,int,int) cast): always reports true (1), so a matched slot's state
 * is never reset. */
/* Default texture-compatibility callback (called via an int(*)(int,int,int) cast from findOrAllocTextureSlot): always reports 1, so a matched slot's state is never reset. */ char textureCompatAlwaysOk(void) { return 1; }
/* True when the path's first byte is '*' (0x2A), marking a special extraction name. */
int texIsExtractionName(const unsigned char *path) {
    /* True when the path begins with '*' (0x2A), the marker for a special texture extraction name. */
    return ((signed char)*path - 0x2A) == 0;
}

#pragma dont_inline texNameHasPathSeparator
/* Return nonzero when the path string contains a '/' separator. */
/* True when a texture name contains a '/' separator (a path rather than a bare name). */ int texNameHasPathSeparator(const char *path) { return strchr(path, '/') != 0; }

/* Returns the trailing name after '/' for a '*'-prefixed extraction path (warning if the separator is missing); otherwise returns the path unchanged. */
int texGetExtractionName(int path) {
    int slashPtr;
    if (((int (*)(const unsigned char *))texIsExtractionName)((const unsigned char *)path) != 0) {
        slashPtr = (int)strchr((char *)path, 0x2F);
        if (slashPtr == 0)
            Abend_Panic(texMsgBadExtractionName, path);
        return slashPtr + 1;
    }
    return path;
}

extern int texGetExtractionName(int);
extern void prepareTextureResource(void *, int, int, int);
extern int createNamedTexture(int, int, int, int, int);
extern int stricmp(const char *, const char *);
extern unsigned int strlen(const char *);
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
/* Look up an in-use slot with the same name and type (bumping its ref count), or
 * allocate the first free one: validate the name, load its "TEX " resource when no
 * handle was passed, copy the name in, and create the named texture. Returns the
 * slot index, or -1 for an empty or '.'/'#'-prefixed placeholder name. */
/* One 0x4C-byte entry of the gTextureSlotTable slot table. */
struct Entry {
    int refCount;            /* 0x00 reference count; <= 0 means the slot is free */
    char name[0x20];         /* 0x04 texture name */
    int type;                /* 0x24 type passed to the registrar */
    int handle;              /* 0x28 GPU texture object, freed via drFreeTexture on the last reference */
    int resource;            /* 0x2C backing resource handle, freed via releaseResource on the last reference */
    unsigned char flag;      /* 0x30 nonzero: cached slot, released via releaseCachedTextureRef */
    unsigned char pad[3];
    int category;            /* 0x34 */
    int unk38;               /* 0x38 */
    int size;                /* 0x3C */
    int texRecord;           /* 0x40 texture record handle freed when the slot manager state is 2 */
    int poolBlock;           /* 0x44 memory-pool node freed with the record */
    int unk48;               /* 0x48 bumped on each texSelectSlot bind */
};

int findOrAllocTextureSlot(int name, int type, int resource, int category) {
    unsigned strings;
    int flag;
    unsigned char first;
    int best;
    
    int path_value;
    int size;
    char *src;
    int count;
    char *dst;
    int c;
    struct Entry *entry;

    path_value = name;
    strings = (int)textureStrings;
    if (strlen((char *)path_value) >= 0x10 &&
        ((int (*)(const char *))texIsExtractionName)((char *)path_value) == 0 &&
        texNameHasPathSeparator((char *)path_value) == 0) {
        Abend_Panic((const char *)(strings + 0x2B8), (char *)path_value, strlen((char *)path_value), 0x10);
    }
    if (strlen((char *)path_value) >= 0x20)
        Abend_Panic((const char *)(strings + 0x2E0), (char *)path_value, strlen((char *)path_value), 0x20);
    if ((signed char)*(char *)path_value == 0 && category == 1)
        path_value = (int)(strings + 0x30C);

    first = *(unsigned char *)path_value;
    flag = resource != 0;
    if ((signed char)first == 0 || (signed char)first == '.' || (signed char)first == '#')
        return -1;

    best = -1;
    for (count = 0; count < 0x200; count++) {
        struct Entry *slot = &((struct Entry *)gTextureSlotTable)[count];
        if (slot->refCount > 0) {
            if (stricmp(slot->name, (char *)texGetExtractionName((int)(char *)path_value)) == 0 &&
                slot->type == type &&
                flag == 0) {
                if (((int (*)(int, int, int))textureCompatAlwaysOk)((int)(char *)path_value, category, ((struct Entry *)gTextureSlotTable)[count].category) == 0) {
                    Abend_Log((const char *)(strings + 0x318), (char *)path_value);
                    ((struct Entry *)gTextureSlotTable)[count].size = 0;
                    ((struct Entry *)gTextureSlotTable)[count].category = 0xE;
                }
                slot->refCount++;
                return count;
            }
        } else if (best < 0) {
            best = count;
        }
    }

    if (best < 0)
        Abend_Panic((const char *)(strings + 0x33C), (char *)path_value);

    if (flag == 0) {
        resource = loadTextureResource((int)(char *)path_value, category);
        if (resource == 0) {
            Abend_Log((const char *)(strings + 0x354), (char *)path_value);
            resource = loadTextureResource((int)(strings + 0x370), 0xE);
        }
    } else {
        ((int (*)(int, int, int, int))prepareTextureResource)(resource, (int)(char *)path_value, 0, category);
    }
    if (resource == 0)
        return -1;

    entry = &((struct Entry *)gTextureSlotTable)[best];
    entry->flag = flag;
    { int repair_store_value = 1; entry->refCount = repair_store_value; }
    entry->unk48 = 0;
    entry->type = type;

    if (((int (*)(const char *))texIsExtractionName)((char *)path_value) == 0) {
        src = (char *)path_value;
        dst = entry->name;
        count = 0x20;
        goto copy1_body;
copy1_check:
        count--;
        if (count > 0)
            goto copy1_body;
        dst[-1] = 0;
        goto copy1_done;
copy1_body:
        c = (unsigned char)*src++;
        *dst++ = c;
        if ((signed char)c != 0)
            goto copy1_check;
copy1_done:
        if (flag != 0)
            size = 0;
        else
            size = getTextureResourceSize((int)(char *)path_value);
        entry->size = size;
        if (size < 0x3E80)
            entry->size = 0;
    } else {
        Abend_Log((const char *)(strings + 0x380), (char *)path_value);
        src = (char *)texGetExtractionName((int)(char *)path_value);
        dst = entry->name;
        count = 0x20;
        goto copy2_body;
copy2_check:
        count--;
        if (count > 0)
            goto copy2_body;
        dst[-1] = 0;
        goto copy2_done;
copy2_body:
        c = (unsigned char)*src++;
        *dst++ = c;
        if ((signed char)c != 0)
            goto copy2_check;
copy2_done:
        entry->size = 0;
    }

    entry->texRecord = 0;
    entry->poolBlock = 0;
    entry->resource = resource;
    entry->category = category;
    entry->handle = createNamedTexture(resource, (int)(char *)path_value, 0, 0, category);
    gActiveTextureSlot = -2;
    return best;
}
#pragma dont_inline reset
#pragma scheduling on
#pragma use_lmw_stmw reset
/* Register a texture slot from its name and scene id (type 0), with no backing resource and fixed category 0xE; returns the slot index. */ void RegisterTextureByName(int name, int sceneId) {
    /* Register a named texture with a scene id and fixed type 0xE, with no backing resource. */
    findOrAllocTextureSlot(name, sceneId, 0, 0xE);
}

void RegisterTextureWithResource(int textureName, int resourceHandle) {
    /* Register a named texture backed by an existing resource handle, with no scene id and fixed type 0xE. */
    findOrAllocTextureSlot(textureName, 0, resourceHandle, 0xE);
}

/* Register a named texture slot with no scene id and no backing resource, stamping category into the new entry; returns the slot index (the void declaration hides it). */ void registerTexture(int name, int category) {
    /* Register a named texture with no scene id and no backing resource, using type as its category. */
    findOrAllocTextureSlot(name, 0, 0, category);
}

extern void releaseResource(void *);
extern void releaseTextureSlotResource(int);
extern void releaseCachedTextureRef(int);
extern char sGxForgetTextureRefcountMsg[];
  #pragma opt_strength_reduction off
  /* Release one reference to a texture slot: panic if the slot is in range but not
   * loaded, delegate cached slots to releaseCachedTextureRef, otherwise drop the
   * ref count and on the last reference free its resource (+0x2C) and GPU texture
   * object (+0x28). */
  void releaseTextureRef(int textureSlot)
  {
    int *textureEntry;
    int slotOffset;
    char *slotBase;
    if (textureSlot == (-1))
    {
      return;
    }
    if ((textureSlot >= 0) && (textureSlot < 0x200))
    {
      slotOffset = textureSlot * 0x4C;
      slotBase = (char *) gTextureSlotTable;
      textureEntry = (int *) (slotBase + slotOffset);
      if (textureEntry[0] <= 0)
      {
        /* In-range slot with a non-positive ref count: panic with its name. */
        Abend_Panic(sGxForgetTextureRefcountMsg, (slotBase + slotOffset) + 4, textureEntry[0]);
      }
    }
    slotOffset = textureSlot * 0x4C;
    textureEntry = (int *) (((char *) gTextureSlotTable) + slotOffset);
    if ((*((unsigned char *) (((char *) textureEntry) + 0x30))) != 0)
    {
      /* Cached slot: releaseCachedTextureRef drops the count and frees the GPU object. */
      releaseCachedTextureRef(textureSlot);
      return;
    }
    textureEntry[0]--;
    if ((textureEntry[0] == 0) && (textureEntry[0x2C / 4] != 0))
    {
      releaseTextureSlotResource(textureSlot);
      releaseResource((void *) textureEntry[0x2C / 4]);
      textureEntry[0x2C / 4] = 0;
      ((void (*)(int)) drFreeTexture)(textureEntry[0x28 / 4]);
    }
  }
/* Release one reference to a cached texture slot: drop its ref count and, on
 * the last reference, clear its resource handle (+0x2C) and free its GPU
 * texture object (+0x28). */
void releaseCachedTextureRef(int slotIndex) {
    int *textureSlot;
    int refCount;
    if (slotIndex == -1)
        return;
    textureSlot = (int *)(gTextureSlotTable + slotIndex * 0x4C);
    refCount = --textureSlot[0];
    if (refCount != 0)
        return;
    if (textureSlot[0x2C / 4] == 0)
        return;
    textureSlot[0x2C / 4] = 0;
    ((void (*)(int))drFreeTexture)(textureSlot[0x28 / 4]);
}

/* Invalidate the last-bound texture-slot cache so the next texSelectSlot rebinds even an unchanged slot. */
void Texture_InvalidateLastBoundSlot(void) {
    gActiveTextureSlot = -2;
}

#pragma dont_inline texSelectSlot
void texSelectSlot(register int slotIndex) {
    /* Bind the given texture slot to GX: skip if unchanged, restore the built-in
       default slot on -1, otherwise bump the slot's use count and bind its GPU
       handle (falling back to the resource handle at +0x28). */
    if (slotIndex == gActiveTextureSlot)
        return;
    gActiveTextureSlot = slotIndex;
    if (slotIndex == -1) {
        ((void (*)(int))texSelectSlot)(*(volatile int *)&gDefaultTextureSlot);
        return;
    }
    {
        int *entry = (int *)(gTextureSlotTable + slotIndex * 0x4C);
        int textureHandle;
        entry[0x48 / 4]++;
        textureHandle = entry[0x40 / 4];
        if (textureHandle != 0)
            gxBindTexture(textureHandle, 0);
        else
            gxBindTexture(entry[0x28 / 4], 0);
    }
}
/* Bind the texture held in slot textureSlot to GPU texture unit unitIndex; a slot of -1
   binds no texture (handle 0).  A slot record is 0x4C bytes with its handle at +0x28. */
void bindTextureSlotToUnit(int textureSlot, int unitIndex) {
    int recordOffset;
    char *slotTable;
    if (textureSlot == -1) {
        cpulightSetTexture(unitIndex, 0);
    } else {
        recordOffset = textureSlot * 0x4C;
        slotTable = (char *)gTextureSlotTable;
        cpulightSetTexture(unitIndex, *(int *)(slotTable + recordOffset + 0x28));
    }
}

/* Return whether slotIndex is a valid texture slot (0..0x1FF) whose 0x4C-byte record marks a texture as loaded. */ int TextureSlot_isLoaded(int slotIndex) {
    /* Return whether slotIndex names a valid texture slot whose texture is loaded. */
    int isLoaded = 0;
    if (slotIndex >= 0 && slotIndex < 0x200 &&
        *(int *)(gTextureSlotTable + slotIndex * 0x4C) > 0) {
        isLoaded = 1;
    }
    return isLoaded;
}

extern int DrawList_isOutsideScene(void);
extern void Abend_Log(const char *, ...);
extern int buildTexRequest(void *, int, int, int, int);
extern int drCreateTexture(void *, unsigned int);
extern char sTexCreateSceneLog[];
extern char textureStrings[];
extern void *jumptable_8034B794[];
extern int TextureSlot_isLoaded(int);
extern int gTextureSlotTable;
extern char textureNullName[];
extern char invalidTextureName[];
/* Returns the name of a texture slot: "TEXTURE_NULL" for index -1, "(INVALID)" if not loaded, otherwise the slot's stored name. */
char *getTextureSlotName(int textureIndex) {
    int slotOffset;
    char *slot;
    if (textureIndex == -1)
        return textureNullName;
    if (!((int (*)(int))TextureSlot_isLoaded)(textureIndex))
        return invalidTextureName;
    slotOffset = textureIndex * 0x4C;
    slot = (char *)gTextureSlotTable + slotOffset;
    return slot + 4;
}
#pragma dont_inline on
/* Copy a texture name into the given slot's 0x20-byte name buffer (at slot+4), truncating
 * to 0x1F characters and always null-terminating.  Does nothing for an invalid or
 * unloaded slot. */
void setTextureSlotName(int slotIndex, char *srcName) {
    int charsLeft;
    char *nameDst;
    unsigned char ch;

    if (!((int (*)(int))TextureSlot_isLoaded)(slotIndex))
        return;
    nameDst = (char *)gTextureSlotTable + slotIndex * 0x4C + 4;
    charsLeft = 0x20;
    goto copy;
count_check:
    if (--charsLeft > 0)
        goto copy;
    nameDst[-1] = 0;
    goto done;
copy:
    ch = *srcName++;
    *nameDst++ = ch;
    if ((signed char)ch != 0)
        goto count_check;
    goto done;
done:
    ;
}

/* Sets the filter/wrap mode bytes at +8/+9 of a valid texture slot's loaded resource. */
void TextureSlot_setModes(int textureSlot, signed char mode8, signed char mode9) {
#define TextureSlot_isValid TextureSlot_isLoaded
#define gTextureSlots gTextureSlotTable
    int slotOffset;
    int textureResource;

    if (TextureSlot_isValid(textureSlot)) {
        slotOffset = textureSlot * 0x4C;
        textureResource = *(int *)((char *)gTextureSlots + slotOffset + 0x2C);
        *(signed char *)(textureResource + 8) = mode8;
        textureResource = *(int *)((char *)gTextureSlots + slotOffset + 0x2C);
        *(signed char *)(textureResource + 9) = mode9;
    }
#undef TextureSlot_isValid
#undef gTextureSlots
}

#pragma dont_inline reset
int Texture_RenderTargetTraceHook(int);
void prepareTextureResource(void *, int, int, int);
int createNamedTexture(int, int, int, int, int);
int findOrAllocTextureSlot(int, int, int, int);
#pragma push
#pragma small_data on
DECL_SECTION(".sdata") extern int gTextureSlotTable;
#pragma small_data off
#pragma pop
void drFreeTexture(void);
extern int defaultTextureName;
extern int mip0Path;
#pragma scheduling invalid_target
#pragma dont_inline loadMipTexture
int loadMipTexture(void *loadedBlock, void *createParam, void *relocateBase) {
    /* Load a mipmapped texture: byte-swap/relocate the loaded descriptor under the "mip0" path, then create it with the default "mip-0" name. */
    register int data = (int)loadedBlock;
    register int base = (int)relocateBase;
    register int param = (int)createParam;
    ((int (*)(int, int, int, int))prepareTextureResource)(data, (int)&mip0Path, 0, base);
    return createNamedTexture(data, defaultTextureName, 0, param, base);
}
#pragma scheduling on
/* Tail-call forwarder: pass the texture record handle in r3 through to drFreeTexture,
   which drains pending GX work and frees the record's CLUT allocations and slot. */
void freeTextureRecord(void) {
    drFreeTexture();
}

/* No-op callback used throughout the texture module; intentionally does nothing. */ void textureNoopCallback(void) {
    /* Empty no-op callback used throughout the texture module (invoked with two arguments
     * via casts); it intentionally does nothing. */
}

DECL_SECTION(".sdata") extern char gTextureManager[];
#pragma push
#pragma small_data on
DECL_SECTION(".sdata") extern int gTextureSlotTable;
#pragma small_data off
#pragma pop
extern float lbl_80564F40; /* 1.0f: floor for the scale clampTextureSlotWeight weighs a slot by */
extern float lbl_80564F44; /* 1e-5f: weight a slot is raised to when it is just used */
extern float gTexelScale; /* texel scale, set by setTexelScale */
      extern unsigned short lbl_8055FCA8; /* expected value (0x100) compared against a texture's referenced-object field at +0xC */
/* Diff flag for buildTextureSubKey: nonzero when the texture object the slot
 * references has a +0xC u16 field that differs from the expected 0x100.
 * Slot -1 means "no object" and yields 0. */
int getTextureSlotDiffFlag(int slot) {
    int *slotEntry;
    unsigned short expected;
    if (slot == -1)
        return 0;
    slotEntry = (int *)(slot * 0x4C + gTextureSlotTable);
    expected = lbl_8055FCA8;
    return *(unsigned short *)(*(slotEntry + 11) + 0xC) != expected;
}
void clampTextureSlotWeight(int, float, float);
/* Bind a texture slot as a render target: forward the slot's +0x28 GPU handle to the (no-op) texture trace hook. */ int Texture_BindRenderTarget(int textureSlot) {
    /* Forward a texture slot's +0x28 handle to the no-op trace hook Texture_RenderTargetTraceHook. */
    int *slotEntry = (int *)(gTextureSlotTable + textureSlot * 0x4C);
    return Texture_RenderTargetTraceHook(slotEntry[0x28 / 4]);
}

int Texture_ShadowMapTraceHook(int);
/* Forward the shadow-map texture slot's +0x28 GPU handle to the no-op Texture_ShadowMapTraceHook. */
int Texture_BindShadowMap(int textureSlot) {
    int *slotEntry = (int *)(gTextureSlotTable + textureSlot * 0x4C);
    return Texture_ShadowMapTraceHook(slotEntry[0x28 / 4]);
}

extern void setTextureCopyObject(int);
extern void copyTextureToEFB(void);
extern int currentTextureIndex;
void selectTexture(int textureIndex) {
    /* Bind the GX texture object held in texture slot `textureIndex` for the active
     * draw context; the -1/-2 sentinel indices instead clear the binding and index. */
    if (textureIndex != -1 && textureIndex != -2) {
        int slotOffset = textureIndex * 0x4C;
        int *slot = (int *)(gTextureSlotTable + slotOffset);
        setTextureCopyObject(slot[0x28 / 4]);
        currentTextureIndex = textureIndex;
        return;
    }
    copyTextureToEFB();
    currentTextureIndex = -2;
}

#pragma use_lmw_stmw off
extern int sTextureDescAllocTag;
/* The 0x18-byte resource descriptor a texture slot keeps at +0x2C: the GX texture
   description (size, format, mips, id) plus the filter/wrap mode bytes read back by
   getTextureSlotFilter / TextureSlot_getWrapMode and the GPU texture object handle. */
typedef struct TextureResourceDesc {
    unsigned short width;      /* +0x00 */
    unsigned short height;     /* +0x02 */
    unsigned char format;      /* +0x04 */
    unsigned char mipCount;    /* +0x05 */
    unsigned char reserved6;   /* +0x06 */
    unsigned char createFlags; /* +0x07 */
    unsigned char filter;      /* +0x08: default 5 (GX_LINEAR) */
    unsigned char wrapMode;    /* +0x09: default 0x32 (GX_CLAMP) */
    unsigned char fieldA;      /* +0x0A */
    unsigned char mipFlag;     /* +0x0B: 2 as built */
    unsigned short texId;      /* +0x0C */
    unsigned short reservedE;  /* +0x0E */
    int reserved10;            /* +0x10 */
    int gpuTexObj;             /* +0x14 */
} TextureResourceDesc;
/* Allocate and initialize a texture resource descriptor: dimensions, pixel format,
   mip count and texture id, with the default filter (5), wrap mode (0x32) and mip
   flag (2), and no GPU texture object yet. */
int createTextureResourceDesc(int width, int height, int format, unsigned char mipCount, unsigned short texId, unsigned char createFlags) {
    TextureResourceDesc *resource = (TextureResourceDesc *)operatorNew(0x18, &sTextureDescAllocTag);
    resource->width = width;
    resource->height = height;
    resource->format = format;
    resource->mipCount = mipCount;
    resource->texId = texId;
    resource->reserved6 = 0;
    resource->filter = 5;
    resource->wrapMode = 0x32;
    resource->createFlags = createFlags;
    resource->mipFlag = 2;
    resource->gpuTexObj = 0;
    resource->fieldA = 0;
    return (int)resource;
}

/* Return a texture slot's filter byte (+8 of its resource), or 5 for no texture. */
/* Return the filter byte at +8 of the texture descriptor attached to a slot; the -1 no-texture sentinel yields the default 5. */ char getTextureSlotFilter(int textureSlot) {
    int slotOffset;
    char *slotTable;
    if (textureSlot == -1)
        return 5;
    slotOffset = textureSlot * 0x4C;
    slotTable = (char *)gTextureSlotTable;
    return *(char *)(*(int *)(slotTable + slotOffset + 0x2C) + 8);
}

/* Return a texture slot's mode byte (+9 of its resource), or 0x32 for no texture. */
/* Return a texture slot's wrap-mode byte (offset +9 of its resource descriptor), or 0x32 for the -1 no-texture sentinel. */ char TextureSlot_getWrapMode(int textureSlot) {
    int slotOffset;
    char *slots;
    if (textureSlot == -1)
        return 0x32;
    slotOffset = textureSlot * 0x4C;
    slots = (char *)gTextureSlotTable;
    return *(char *)(*(int *)(slots + slotOffset + 0x2C) + 9);
}

extern char sTexOutOfTextureSlots[];
// The texture slot table: 0x200 slots of texSlotSize bytes, allocated as one
// block by initTextureState. Slot 0 is the reserved "no texture" slot, so
// allocation starts at 1. A slot is
// { s32 inUse; char name[0x20]; ?; s32 texture; void *sizeRecord; ... }.
#define textureSlots gTextureSlotTable
#define texSlotSize 0x4C
#define texSlotGroups 0x49 /* 73 groups of 7 slots: the 511 allocatable ones */
#pragma push
#pragma opt_propagation off
// Allocate a texture slot: return the address of the first free one (its
// "in use" flag clear) after the reserved slot 0, walking the table 7 slots
// at a time. With none left it reports that and hands back the slot in front
// of the array, which no caller may use.
/* Returns the address of the first free texture slot in the table, or panics if all slots are in use. */ int allocateTextureSlot(void) {
    int slotIndex = 1;                 /* slot 0 is reserved */
    int freeSlot = -1;                 /* slot number, -1 while none is free */
    int group;
    unsigned char *groupBase = (unsigned char *)textureSlots + texSlotSize;
    for (group = 0; group < texSlotGroups; group++) {
        if (*(int *)groupBase == 0) { freeSlot = slotIndex; goto found; }
        slotIndex++;
        if (*(int *)(groupBase + texSlotSize) == 0) { freeSlot = slotIndex; goto found; }
        slotIndex++;
        if (*(int *)(groupBase + 2 * texSlotSize) == 0) { freeSlot = slotIndex; goto found; }
        slotIndex++;
        if (*(int *)(groupBase + 3 * texSlotSize) == 0) { freeSlot = slotIndex; goto found; }
        slotIndex++;
        if (*(int *)(groupBase + 4 * texSlotSize) == 0) { freeSlot = slotIndex; goto found; }
        slotIndex++;
        if (*(int *)(groupBase + 5 * texSlotSize) == 0) { freeSlot = slotIndex; goto found; }
        slotIndex++;
        if (*(int *)(groupBase + 6 * texSlotSize) == 0) { freeSlot = slotIndex; goto found; }
        groupBase += 7 * texSlotSize;
        slotIndex++;
    }
found:
    if (freeSlot < 0)
        Abend_Panic(sTexOutOfTextureSlots); /* "tex: Out of texture slots" */
    return (int)((unsigned char *)textureSlots + freeSlot * texSlotSize);
}
#pragma pop

#pragma push
#pragma small_data on
extern char rtargSlotName;
extern char rtargTextureName;
extern unsigned short renderTargetTextureId;
#pragma small_data off
#pragma pop
extern int createTextureResourceDesc(int, int, int, unsigned char, unsigned short, unsigned char);
#pragma dont_inline on
#pragma push
#pragma opt_propagation off
/* Allocate and initialize a render-target texture slot, create its texture, and return its index in the slot table. */
int createRenderTargetTexture(int width, int height, int unused, int flagsMask) {
    int mipCount;
    const char *slotName;
    unsigned short texId;
    unsigned char createFlags;
    int *slot;

    texId = renderTargetTextureId;
    slotName = &rtargSlotName;
    createFlags = 3;
    if (flagsMask & 0x20)
        createFlags = 2;
    if (flagsMask & 0x40)
        createFlags &= ~2;
    mipCount = (flagsMask & 1) + 2;
    slot = (int *)allocateTextureSlot();
    memset(slot, 0, 0x4C);
    slot[0] = 1;
    slot[9] = 0;
    slot[15] = 0;
    slot[16] = 0;
    slot[17] = 0;
    slot[13] = 0xE;
    strcpy((char *)slot + 4, slotName);
    slot[11] = createTextureResourceDesc(width, height, 1, (unsigned char)mipCount, texId, createFlags);
    slot[10] = createNamedTexture(slot[11], (int)&rtargTextureName, 1, 0, slot[13]);
    return ((char *)slot - (char *)textureSlots) / 0x4C;
}
#pragma pop
/* Release a texture slot: destroy its GPU texture object, free its resource handle, and clear the slot. */
/* Release a texture slot: destroy its GPU texture handle (+0x28), free its resource handle (+0x2C) via freeCppObject (fn_80128668), then clear both handles and the refcount (+0) to empty the slot. */ /* Release a texture slot: destroy its GPU texture handle (+0x28), free its resource handle (+0x2C), then clear both handles and the refcount (+0) to empty the slot. */ void freeTextureSlot(int slotIndex) {
    int *slot = (int *)(gTextureSlotTable + slotIndex * 0x4C);
    ((void (*)(int))drFreeTexture)(slot[0x28 / 4]);
    fn_80128668(slot[0x2C / 4]);
    slot[0x2C / 4] = 0;
    slot[0] = 0;
}

/* Return the larger of a texture slot's width and height (its longest side). */ int getTextureSlotLongestSide(int slotIndex) {
    int *slotData = (int *)(textureSlots + slotIndex * texSlotSize);
    unsigned short *dimensions = (unsigned short *)slotData[0x2C / 4];
    if ((int)dimensions[1] > (int)dimensions[0])
        return dimensions[1];
    return dimensions[0];
}

#pragma unroll off
#pragma ctrloop on
void createTextureManager(void)
{
  typedef struct Node
  {
    int a;
    int b;
    int c;
    int d;
    struct Node *next;
  } Node;
  typedef struct Heap
  {
    int magic;
    int size;
    int unk8;
    void *sub;
  } Heap;
  typedef struct Sub
  {
    char used;
    char pad[3];
    int mask;
    void *heap;
    int unkC;
  } Sub;
  typedef struct Big
  {
    int a;
    int b;
    int c;
    int d;
    int e;
    void *f14;
    int g[3];
    int f24;
    int f28;
    int f2C;
  } Big;
  typedef struct Mgr
  {
    int f0;
    Big *f4;
    Big *f8;
    int fC;
    Node *f10;
    Node *f14;
    int f18[2];
    Heap *heap;
    Sub *sub;
    int f28;
    int f2C;
    int f30;
    int f34;
    void *f38;
    int slots[0x2800 / 4];
    int pad283C;
    int pad2840;
    int f2844;
    int f2848;
  } Mgr;
  Mgr *m;
  Heap *h;
  Sub *s;
  Big *n;
  Node *nd;
  int i;
  char *strs = textureStrings;
  int zero;
  int zero2;
  m = (Mgr *) operatorNew(0x284C, strs + 0x488);
  if (m != 0)
  {
    int v;
    int *p;
    volatile int count;
    zero = 0;
    m->heap = 0;
    m->sub = 0;
    m->f2C = zero;
    m->f30 = zero;
    m->f34 = zero;
    m->f28 = 0x177000;
    setHeapPendingSize(0x80);
    selectHeapRing();
    m->heap = (Heap *) operatorNewArray(0x177000, (int *) (strs + 0x494));
    s = (Sub *) operatorNew(0x10, strs + 0x4A0);
    if (s != 0)
    {
      int mask;
      h = m->heap;
      s->unkC = zero;
      s->mask = 0x7F;
      h->magic = 0xABCFEED0;
      h->unk8 = zero;
      mask = s->mask;
      h->size = 0x177000 - ((mask + 0x10) & (~mask));
      h->sub = s;
      s->heap = h;
      s->used = 1;
    }
    m->sub = s;
    zero2 = 0;
    s->used = zero2;
    m->f38 = &m->heap;
    n = (Big *) operatorNewArray(0x30, (int *) (strs + 0x4B0));
    m->f8 = n;
    m->f4 = n;
    m->f0 = zero2;
    n->f14 = ((char *) n) + 0x18;
    m->f8->f2C = zero2;
    nd = (Node *) operatorNewArray(0xC8, &lbl_8055D080);
    m->f14 = nd;
    m->f10 = nd;
    m->fC = zero2;
    for (i = 0; i < 9; i++)
    {
      m->f14[i].next = &m->f14[i + 1];
    }

    m->f14[i].next = (Node *) zero2;
    memset(m->f18, 0, 8);
    m->f2844 = zero2;
    memset(m->slots, 0, 0x2800);
    p = (int *) m;
    v = 0;
    do
    {
      int k;
      for (k = 0; k < 8; k++)
      {
        p[0xF + (k * 5)] = v++;
      }

      p += 40;
    }
    while (v < 512);
    m->f2848 = 0;
  }
  *((void **) gTextureManager) = m;
}
extern char sSimpleHeapDestroyedMsg[];
extern char sSimpleHeapName[];
extern char sFreeTotalKFmt[];
extern char sFreeBlockEntryFmt[];
extern char sAllocTotalKFmt[];
extern char sAllocBlockEntryFmt[];
extern char sAllocatedListHeader[];
extern char sSimpleHeapDumpFmt[];
extern char sFreeListHeader;
#pragma opt_propagation off
/* Destroy the global texture manager: free its big-block list (+8) and node list (+0x14), destroy its simple heap (+0x24) -- dumping allocated/free block lists and panicking if any block is still handed out -- then free its heap array (+0x20), free the manager itself and clear gTextureManager. */ void destroyTextureManager(void) {
    register void *heap;
    register unsigned int allocBytes;
    register void *freeBlock;
    register void *allocBlock;
    register void *mgr = *(void **)gTextureManager;
    register unsigned int freeBytes;

    if (mgr != 0) {
        if (mgr != 0) {
            freeNewArrayBlock(*(int *)((char *)mgr + 8));
            freeNewArrayBlock(*(int *)((char *)mgr + 0x14));
            *(int *)((char *)mgr + 0x38) = 0;
            heap = *(void **)((char *)mgr + 0x24);
            if (heap != 0) {
                if (*(int *)((char *)heap + 0xC) != 0) {
                    Abend_Log(sSimpleHeapDumpFmt, sSimpleHeapName);
                    Abend_Log(sAllocatedListHeader);
                    allocBytes = 0;
                    allocBlock = *(void **)((char *)heap + 0xC);
                    while (allocBlock != 0) {
                        Abend_Log(sAllocBlockEntryFmt, (char *)allocBlock + 0x10, *(int *)((char *)allocBlock + 4));
                        allocBytes += *(unsigned int *)((char *)allocBlock + 4);
                        allocBlock = *(void **)((char *)allocBlock + 8);
                    }
                    Abend_Log(sAllocTotalKFmt, allocBytes >> 10);
                    freeBytes = 0;
                    Abend_Log(&sFreeListHeader);
                    freeBlock = *(void **)((char *)heap + 8);
                    while (freeBlock != 0) {
                        Abend_Log(sFreeBlockEntryFmt, (char *)freeBlock + 0x10, *(int *)((char *)freeBlock + 4));
                        freeBytes += *(unsigned int *)((char *)freeBlock + 4);
                        freeBlock = *(void **)((char *)freeBlock + 8);
                    }
                    Abend_Log(sFreeTotalKFmt, freeBytes >> 10);
                    Abend_Panic(sSimpleHeapDestroyedMsg);
                }
                fn_80128668(heap);
            }
            freeNewArrayBlock(*(int *)((char *)mgr + 0x20));
            *(int *)((char *)mgr + 0x20) = 0;
            *(void **)((char *)mgr + 0x24) = 0;
            *(int *)((char *)mgr + 0x28) = 0;
        }
        fn_80128668(mgr);
    }
    *(void **)gTextureManager = 0;
}
#pragma opt_propagation reset

extern void cancelAsyncRequestStream(int);
extern void drTexRecordFreeThunk(void *);
extern void TexRequestMoveToFront(int **, int, int *);
extern char sQuickUnloadName;
#pragma push
#pragma small_data on
DECL_SECTION(".sdata") extern char gTextureManager[];
#pragma push
#pragma scheduling invalid_target
DECL_SECTION(".data") extern char sQuickUnloadName;
/* Free the resource backing one texture slot and clear its state field (the
 * manager's 0x14-byte slot record at +0x40): state 2 frees the slot's GPU texture
 * record and returns its pool block, coalescing neighbours and notifying the slot
 * with the "quick-unload" callback; state 1 cancels a pending async request, closes
 * the resource handle, frees the request node and returns its pool block likewise. */
void releaseTextureSlotResource(int slotIndex)
{
  char *slotRecord;
  char *textureManager;
  char *entry;
  char *node;
  char **scanLink;
  char *pool;
  char **link;
  char **mergeLink;
  int mergeCandidate;
  int merged;
  int pageSize;
  char *other;
  textureManager = *((char **) gTextureManager);
  slotRecord = textureManager + (slotIndex * 0x14);
  merged = *((int *) (slotRecord + 0x40));
  if (merged == 2)
  {
    entry = ((char *) gTextureSlotTable) + (slotIndex * 0x4C);
    ((void (*)(int)) freeTextureRecord)(*((int *) (entry + 0x40)));
    *((int *) (entry + 0x40)) = 0;
    pool = *((char **) ((*((char **) (textureManager + 0x38))) + 4));
    link = (char **) (pool + 0xC);
    node = (char *) ((*((int *) (entry + 0x44))) - ((*((int *) (pool + 4))) + 1));
    while ((other = *link) != 0)
    {
      if (other == node)
      {
        *link = *((char **) (node + 8));
        break;
      }
      link = (char **) (other + 8);
    }

    mergeLink = (char **) (pool + 8);
    *((char **) (node + 8)) = *mergeLink;
    *mergeLink = node;
    do
    {
      scanLink = (char **) (pool + 8);
      merged = 0;
      while ((other = *scanLink) != 0)
      {
        mergeCandidate = 1;
        pageSize = *((int *) (pool + 4));
        if (((((((char *) (*mergeLink)) + pageSize) + (*((int *) ((*mergeLink) + 4)))) + 1) != other) && ((((((char *) other) + pageSize) + (*((int *) (other + 4)))) + 1) != (*mergeLink)))
        {
          mergeCandidate = 0;
        }
        if (mergeCandidate != 0)
        {
          link = mergeLink;
          if ((((((char *) other) + pageSize) + (*((int *) (other + 4)))) + 1) == (*mergeLink))
          {
            link = scanLink;
            scanLink = mergeLink;
          }
          *((int *) ((*link) + 4)) = ((*((int *) ((*link) + 4))) + (*((int *) ((*scanLink) + 4)))) + ((pageSize + 0x10) & (~pageSize));
          *scanLink = *((char **) ((*scanLink) + 8));
          mergeLink = link;
          merged = 1;
          break;
        }
        scanLink = (char **) (other + 8);
      }

    }
    while (merged != 0);
    *((int *) (entry + 0x44)) = 0;
    ((void (*)(void *, void *)) textureNoopCallback)(entry + 4, &sQuickUnloadName);
  }
  else
    if (merged == 1)
  {
    entry = *((char **) textureManager);
    while (entry != 0)
    {
      if ((*((int *) (entry + 4))) == slotIndex)
      {
        other = *((char **) (textureManager + 0xC));
        while (other != 0)
        {
          if ((*((char **) (other + 0xC))) == entry)
          {
            *((char **) (other + 0xC)) = 0;
          }
          other = *((char **) (other + 0x10));
        }

        if ((*((int *) (entry + 0x10))) == (-1))
        {
          cancelAsyncRequestStream(*((int *) entry));
        }
        loadPoolReleaseObject(*((int *) entry));
        *((int *) entry) = 0;
        drTexRecordFreeThunk(*((void **) (entry + 0xC)));
        *((int *) (entry + 0xC)) = 0;
        pool = *((char **) ((*((char **) (textureManager + 0x38))) + 4));
        link = (char **) (pool + 0xC);
        node = (char *) ((*((int *) (entry + 8))) - ((*((int *) (pool + 4))) + 1));
        while (other = *link)
        {
          if (other == node)
          {
            *link = *((char **) (node + 8));
            break;
          }
          link = (char **) (other + 8);
        }

        mergeLink = (char **) (pool + 8);
        *((char **) (8 + node)) = *mergeLink;
        *mergeLink = node;
        do
        {
          scanLink = (char **) (pool + 8);
          merged = 0;
          while ((other = *scanLink) != 0)
          {
            pageSize = *((int *) (pool + 4));
            mergeCandidate = 1;
            if (((((((char *) (*mergeLink)) + pageSize) + (*((int *) ((*mergeLink) + 4)))) + 1) != other) && ((((((char *) other) + pageSize) + (*((int *) (other + 4)))) + 1) != (*mergeLink)))
            {
              mergeCandidate = 0;
            }
            if (mergeCandidate != 0)
            {
              link = mergeLink;
              if ((((((char *) other) + pageSize) + (*((int *) (other + 4)))) + 1) == (*mergeLink))
              {
                link = scanLink;
                scanLink = mergeLink;
              }
              *((int *) ((*link) + 4)) = ((*((int *) ((*link) + 4))) + (*((int *) ((*scanLink) + 4)))) + ((pageSize + 0x10) & (~pageSize));
              *scanLink = *((char **) ((*scanLink) + 8));
              mergeLink = link;
              merged = 1;
              break;
            }
            scanLink = (char **) (other + 8);
          }

        }
        while (merged != 0);
        *((int *) (entry + 8)) = 0;
        TexRequestMoveToFront((int **) (textureManager + 4), (int) textureManager, (int *) entry);
        break;
      }
      entry = *((char **) (entry + 0x14));
    }

  }
  *((int *) ((textureManager + (slotIndex * 0x14)) + 0x40)) = 0;
}
#pragma pop
 void TexRequestUnlink();
 extern char texMsgUnlinkNodeNotFound[];
/* Move a texture-request node from the source list to the front of the destination list: unlink it, then link it at *destHead. */
void TexRequestMoveToFront(int **destHead, int srcLink, int *requestNode) {
    TexRequestUnlink(srcLink, requestNode);
    *(int **)((char *)requestNode + 0x14) = *destHead;
    *destHead = requestNode;
}

#pragma scheduling invalid_target
/* Unlink a texture-request node from the list whose head pointer is *link; nodes chain through their +0x14 field. Panics with texMsgUnlinkNodeNotFound if the node is not on the list. */
void TexRequestUnlink(register int **link, int *node, int *scan) {
    int found = 0;
    while ((scan = *link) != 0) {
        if (scan == node) {
            int *next = *(int **)((char *)node + 0x14);
            *link = next;
            *(int **)((char *)node + 0x14) = 0;
            found = 1;
            break;
        }
        link = (int **)((char *)scan + 0x14);
    }
    if (found == 0)
        Abend_Panic(texMsgUnlinkNodeNotFound);
}

#pragma use_lmw_stmw off
extern void startStreamTransfer(void *, int, int, int);
extern char sDiscardedName[];
extern char sLoadingName;
extern void texMoveNode(void **, void **, void *);
#pragma use_lmw_stmw off
/* Evict the loaded texture nodes whose priority is at or below priorityLimit:
 * move them from the manager's loaded list (+0xC) to its free list (+0x10),
 * release their texture handles, and drop the last reference of any child
 * request, kicking off its stream transfer and releasing its texture slot. */
void evictTextureNodes(void *managerPtr, int limit) {
    register void **manager = (void **)managerPtr;
    register int priorityLimit = limit;
    register char *childResource;
    register char *node = (char *)manager[3];
    register int zero = 0;
    register int minusOne = -1;
    int refCount;

    goto check;
inspect:
    if (*(int *)(node + 8) > priorityLimit)
        goto advance;
    ((void (*)(int, const char *))textureNoopCallback)(*(int *)node, sDiscardedName);
    ((void (*)(int))freeTextureRecord)(*(int *)(node + 4));
    *(int *)(node + 4) = zero;
    texMoveNode(manager + 4, manager + 3, node);
    childResource = *(char **)(node + 0xC);
    if (childResource != 0) {
        refCount = *(int *)(childResource + 0x10) - 1;
        *(int *)(childResource + 0x10) = refCount;
        if (refCount == 0) {
            *(int *)(childResource + 0x10) = minusOne;
            startStreamTransfer(*(void **)childResource, *(int *)(childResource + 8),
                        *(int *)((char *)gTextureSlotTable +
                            *(int *)(childResource + 4) * 0x4C + 0x3C), 0);
            ((void (*)(void *, const char *))textureNoopCallback)(
                (void *)((char *)gTextureSlotTable + *(int *)(childResource + 4) * 0x4C + 4),
                &sLoadingName);
        }
        *(void **)(node + 0xC) = 0;
    }
    node = (char *)manager[3];
    goto check;
advance:
    node = *(char **)(node + 0x10);
check:
    if (node != 0)
        goto inspect;
}
#pragma use_lmw_stmw on

#pragma scheduling on
/* tex_unlink_node(list_head, node), old-style on purpose: its 3rd register only
   carries the scan pointer the search starts from, which the callee overwrites
   with *list_head before reading it. */
void texUnlinkNode();

/* Move one texture node from a list of the texture manager to another: unlink it
 * from the list whose head pointer is at srcHead, then push it on the front of the
 * list whose head pointer is at destHead.  The manager keeps the textures it holds
 * loaded in the list at +0xC and the spare nodes in the list at +0x10, both chained
 * through the node's +0x10 link; tex_unlink_node reports
 * "tex:unlink_node: can't find node!" if the node was not on srcHead's list. */
/* Move one texture node from the source manager list to the front of the destination list; panic if the node is not on the source list. */ void texMoveNode(void **destHead, void **srcHead, void *node) {
    /* One node of those two lists (evictTextureNodes and evictLoadedTextureRecord build and retire them). */
    typedef struct TexNode {
        /* 0x00 */ char *name;        /* the texture table entry's name (+0x04) */
        /* 0x04 */ int texHandle;     /* the entry's +0x40; released by freeTextureRecord */
        /* 0x08 */ int priority;      /* kept while above the eviction limit */
        /* 0x0C */ void *request;     /* the load waiting on this texture, or 0 */
        /* 0x10 */ struct TexNode *next; /* the link this rewires */
    } TexNode;

    texUnlinkNode(srcHead, node);
    ((TexNode *)node)->next = *(TexNode **)destHead;
    *destHead = node;
}

void texUnlinkNode(void **, void *, void *);
extern char texMsgUnlinkNodeNotFound[];
/* Unlink node from the texture list headed at *link (nodes chained through their +0x10 link); panic with texMsgUnlinkNodeNotFound if the node is not on that list. */
void texUnlinkNode(register void **link, void *node, void *scan) {
    int found = 0;
    while ((scan = *link) != 0) {
        if (scan == node) {
            void *next = *(void **)((char *)node + 0x10);
            *link = next;
            *(void **)((char *)node + 0x10) = 0;
            found = 1;
            break;
        }
        link = (void **)((char *)scan + 0x10);
    }
    if (found == 0)
        Abend_Panic(texMsgUnlinkNodeNotFound);
}

extern int drTexPoolHasFreeSlot(void);
extern void startTextureRequestRead(void *, void *);
extern void TexClearRequestRefs(void *, unsigned int);
extern void prepareTextureRequest(int **, int *, int);
extern int evictLoadedTextureRecord(void *, int, int, int);
extern int getTextureHeap(void *);
extern void *texHeapAlloc(void *, int);
/* Service the texture manager's active request: split the priority-sorted node list so lower-priority textures can be evicted, allocate the request's texture from the heap (freeing nodes until it fits), and mark the texture active on success. */ void texAllocPending(void *texMgr) {
    // Queue the pending texture by priority, allocate it, evicting lower-priority entries until it fits.
    char *base;
    int texId;
    char *freeTex;
    char *record;
    char *request;
    int allocated;
    int zero = 0;
    char *activeTex;
    char *scanNode;
    char **link;
    int lowerPriority;

    activeTex = *(char **)((char *)texMgr + 0x2844);
    base = (char *)texMgr;
    if (activeTex == 0)
        return;
    if (*(void **)((char *)texMgr + 4) == 0)
        return;

    link = (char **)(base + 0x283C);
    goto load_scan;
compare_scan:
    lowerPriority = *(float *)(scanNode + 8) < *(float *)(activeTex + 8);
    if (lowerPriority != 0) {
        *(char **)(base + 0x2840) = scanNode;
        *link = 0;
        goto scan_done;
    }
    link = (char **)(scanNode + 0x10);
load_scan:
    scanNode = *link;
    if (scanNode != 0)
        goto compare_scan;
scan_done:
    request = *(char **)(base + 4);
    allocated = zero;
    activeTex = *(char **)(base + 0x2844);
    freeTex = *(char **)(base + 0x283C);
    texId = *(int *)activeTex;
    if (request != 0) {
        if (drTexPoolHasFreeSlot() != 0) {
            record = (char *)gTextureSlotTable + texId * 0x4C;
            *(int *)(request + 0x10) = zero;
        alloc_loop:
            *(void **)(request + 8) =
                texHeapAlloc((void *)getTextureHeap(base),
                            *(int *)(record + 0x3C));
            if (*(void **)(request + 8) == 0 && freeTex != 0 &&
                evictLoadedTextureRecord(base, *(int *)freeTex,
                            *(int *)(freeTex + 0xC) + 2, (int)request) != 0) {
                *(int *)(freeTex + 4) = zero;
                freeTex = *(char **)(freeTex + 0x10);
                (*(int *)(request + 0x10))++;
                goto alloc_loop;
            }
            if (*(void **)(request + 8) != 0) {
                prepareTextureRequest((int **)base, (int *)request, texId);
                if (*(int *)(request + 0x10) == zero)
                    startTextureRequestRead(base, request);
                allocated = 1;
            } else {
                TexClearRequestRefs(base, (unsigned int)request);
                *(int *)(request + 0x10) = zero;
            }
        } else if (freeTex != 0 &&
                   *(int *)((char *)gTextureSlotTable +
                            *(int *)freeTex * 0x4C + 0x44) != zero &&
                   evictLoadedTextureRecord(base, *(int *)freeTex,
                               *(int *)(freeTex + 0xC) + 2, zero) != 0) {
            *(int *)(freeTex + 4) = zero;
        }
    }
    if (allocated != zero) {
        activeTex = *(char **)(base + 0x2844);
        *(int *)(activeTex + 4) = 1;
    }
}

void TexClearRequestRefs(void *texMgr, unsigned int request) {
    /* Clear a pending texture request from every loaded-texture record in the manager's +0xC list. */
    typedef struct TexNode {
        /* 0x00 */ char *name;
        /* 0x04 */ int texHandle;
        /* 0x08 */ int priority;
        /* 0x0C */ void *request;
        /* 0x10 */ struct TexNode *next;
    } TexNode;
    TexNode *node;
    node = *(TexNode **)((char *)texMgr + 0xC);
    while (node != 0) {
        if ((unsigned int)node->request == request)
            node->request = 0;
        node = node->next;
    }
}

void startTextureRequestRead(void *mgr, void *request) {
    extern char sLoadingName;
    *(int *)((char *)request + 0x10) = -1;
    ((void (*)(int, int, int, int))startStreamTransfer)(*(int *)((char *)request + 0), *(int *)((char *)request + 8), *(int *)((char *)gTextureSlotTable + *(int *)((char *)request + 4) * 0x4C + 0x3C), 0);
    ((void (*)(void *, void *))textureNoopCallback)((char *)gTextureSlotTable + *(int *)((char *)request + 4) * 0x4C + 4, &sLoadingName);
}

extern char texMsgLoadFail[];
extern char texMsgBadVersion[];
int drAllocHandleTexSlot(void);
/* Prepare a texture request for loading: build the ".tm0" archive name for texId, open its TEX resource stream, record the tex id and drgc handle-tex slot, panic on load/version errors, then move the request to the front of the manager's request list. */ void prepareTextureRequest(int **texMgr, int *request, int texId) {
    int entryOffset = texId * 0x4C;
    char texName[0x20];
    int version;

    /* Set up a texture record for texId: build its ".tm0" name, load the TEX
       resource (version to version), store texId and drgc-tex context, report
       load/version errors, then link the record into the list. */
    request[0] = openResourceStream((char *)buildTextureArchiveName(texName, 0x20, (int)((char *)gTextureSlotTable + entryOffset + 4)), 0x54455820, &version);
    request[1] = texId;
    request[3] = drAllocHandleTexSlot();
    if (request[0] == 0)
        Abend_Panic(texMsgLoadFail, texName);
    if ((unsigned int)version != 0xF)
        Abend_Panic(texMsgBadVersion, texName, version, 0xF);
    ((void (*)(int **, int, int *))TexRequestMoveToFront)(texMgr, (int)texMgr + 4, request);
}

#pragma optimization_level 2
#pragma opt_common_subs off
/* Evict the texture record loaded in slotIndex: move its GPU record handle into a
 * spare manager node on the loaded list with the given priority and request, clear
 * the slot's record handle, return the slot's pool block to the pool with
 * coalescing, and notify the slot via the "DISCARDING" callback; returns 1 when a
 * spare node was available, 0 otherwise. */
int evictLoadedTextureRecord(void *textureManager, int slotIndex, int priority, int request)
{
  int result = 0;
char *__repair_phase_joined;
char *other;
char **link;
char **scanLink;
char *table;
int merged;
int mergeCandidate;
char *joined;
int pageSize;
char *pool;
char **mergeLink;
joined = *((char **) (((char *) textureManager) + 0x10));
if (joined != 0)
{
  table = (char *) (gTextureSlotTable + (slotIndex * 0x4C));
  *((int *) (joined + 4)) = *((int *) (table + 0x40));
  *((int *) (joined + 8)) = priority;
  *((int *) (joined + 0xC)) = request;
  *((char **) joined) = table + 4;
  ((void (*)(void **, void **, void *)) texMoveNode)((void **) (((char *) textureManager) + 0xC), (void **) (((char *) textureManager) + 0x10), joined);
  *((int *) (table + 0x40)) = 0;
  pool = *((char **) ((*((char **) (((char *) textureManager) + 0x38))) + 4));
  link = (char **) (pool + 0xC);
  joined = (char *) ((long long) ((*((int *) (table + 0x44))) - ((*((int *) (pool + 4))) + 1)));
    while ((other = *link) != 0)
    {
      if (other == joined)
      {
        *link = *((char **) (joined + 8));
        break;
      }
      link = (char **) (other + 8);
    }

    mergeLink = (char **) (pool + 8);
    *((char **) (joined + 8)) = *mergeLink;
    *mergeLink = joined;
    do
    {
      scanLink = (char **) (pool + 8);
      merged = 0;
      while ((other = *scanLink) != 0) {
        mergeCandidate = 1;
        joined = *mergeLink;
        pageSize = *((int *) (pool + 4));
        if (((((joined + 1) + pageSize) + (*((int *) (joined + 4)))) != other) && ((((other + 1) + pageSize) + (*((int *) (other + 4)))) != joined))
        {
          mergeCandidate = 0;
        }
        if (mergeCandidate != 0)
        {
          char **link_a1;
          link_a1 = mergeLink;
          if ((((other + 1) + pageSize) + (*((int *) (other + 4)))) == joined)
          {
            link_a1 = scanLink;
            scanLink = mergeLink;
          }
          __repair_phase_joined = *link_a1;
          mergeLink = link_a1;
          merged = 1;
          *((int *) (__repair_phase_joined + 4)) = ((*((int *) (__repair_phase_joined + 4))) + (*((int *) ((*scanLink) + 4)))) + ((pageSize + ((short) 0x10)) & (~pageSize));
          *scanLink = *((char **) ((*scanLink) + 8));
          break;
        }
        else
        {
          scanLink = (char **) (other + 8);
        }
      }

    }
    while (merged != 0);
    *((int *) (table + 0x44)) = 0;
    result = 1;
    ((void (*)(void *, void *)) textureNoopCallback)(table + 4, &sDiscardingName);
  }
  return result;
}
#pragma opt_common_subs on
#pragma optimization_level reset

extern char sSimpleHeapOOMMsg[];
/* Best-fit allocation from a SimpleHeap: pick the smallest free block that fits the
 * aligned size, split off the remainder when it is large enough, and return the
 * block's payload pointer, or 0 if nothing fits (panicking when the heap says so). */
void *texHeapAlloc(void *heapPtr, int sizeBytes)
{
    typedef struct SimpleHeapNode {
        unsigned int magic;
        int size;
        struct SimpleHeapNode *next;
        void *heap;
    } SimpleHeapNode;
    typedef struct SimpleHeap {
        unsigned char panicOnFail;
        char pad[3];
        int alignMask;
        SimpleHeapNode *freeList;
        SimpleHeapNode *usedList;
    } SimpleHeap;

    SimpleHeap *heap = (SimpleHeap *)heapPtr;
    SimpleHeapNode *node;
    int best;
    SimpleHeapNode **link;
    SimpleHeapNode **choice;
    void *result;

    best = 0x7FFFFFFF;
    link = &heap->freeList;
    result = 0;
    choice = 0;
    sizeBytes = ~heap->alignMask & (sizeBytes + heap->alignMask);

    while ((node = *link) != 0) {
        if (node->size >= sizeBytes && best > node->size) {
            choice = link;
            best = node->size;
        }
        link = &node->next;
    }

    if (choice != 0) {
        SimpleHeapNode *block = *choice;
        SimpleHeapNode *next = block->next;
        SimpleHeapNode *split = 0;
        int remaining = block->size - sizeBytes;
        if (remaining > ((~heap->alignMask & (heap->alignMask + 0x10)) + 0x20)) {
            char *p = ((char *)block + heap->alignMask) + sizeBytes;
            *(int *)(p + 1) = 0xABCFEED0;
            split = (SimpleHeapNode *)(p + 1);
            *(int *)(p + 9) = 0;
            *(int *)(p + 5) = remaining - ((heap->alignMask + 0x10) & ~heap->alignMask);
            *(void **)(p + 0xD) = heap;
            block->size = sizeBytes;
        }
        if (split != 0) {
            split->next = next;
            *choice = split;
        } else {
            *choice = next;
        }
        block->next = heap->usedList;
        heap->usedList = block;
        result = (char *)block + heap->alignMask + 1;
    }

    if (result == 0 && heap->panicOnFail != 0) {
        Abend_Panic(sSimpleHeapOOMMsg);
    }
    return result;
}

/* Return the SimpleHeap handle used for texture allocations: the scene context
   holds a heap container at +0x38, whose +4 field is the heap handle. */
int getTextureHeap(void *context) {
    /* Return the SimpleHeap handle used for texture allocations: the scene
     * context holds a heap container at +0x38 whose +4 field is the handle. */
    char *heapContainer = *(char **)((char *)context + 0x38);
    return *(int *)(heapContainer + 4);
}

extern int completeStreamRead(void *, int *);
#pragma dont_inline on
extern char sLoadedName;
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma use_lmw_stmw off
void processTextureRequests(void *managerRoot) {
    struct { int *v; } requestRef;
    register int nullValue = 0;
    register int slotDoneFlag = 2;
    struct { int v; } entrySlot;
    register char *manager = (char *)managerRoot;
    #define request requestRef.v
    #define entry entrySlot.v
    int loadedSize;
    int loadedBlock;

    /* Walk the pending request list: for a request whose async resource has
     * finished loading, fill its 0x4C-byte record in gTextureSlotTable, create
     * the mip texture, tag the record "LOADED", accumulate its size into the
     * manager's +0x18 counter and mark the request's status slot at +0x40 done,
     * then restart from the list head until no request completes. */
outer:
    request = *(int **)manager;
    entry = -2;
    while (request != 0) {
        if (request[4] == -1) {
            loadedBlock = completeStreamRead((void *)request[0], &loadedSize);
            if (loadedBlock != 0) {
                entry = gTextureSlotTable + request[1] * 0x4C;
                *(int *)(entry + 0x44) = request[2];
                *(int *)(entry + 0x40) = loadMipTexture((void *)loadedBlock,
                    (void *)request[3],
                    (void *)*(int *)(gTextureSlotTable + 0x34 + request[1] * 0x4C));
                request[3] = nullValue;
                loadPoolReleaseObject(request[0]);
                request[0] = nullValue;
                request[2] = nullValue;
                TexRequestMoveToFront((int **)(manager + 4), (int)manager, request);
                ((void (*)(void *, const char *))textureNoopCallback)(
                    (void *)(entry + 4), &sLoadedName);
                *(int *)(manager + 0x18) += *(int *)(entry + 0x3C);
                entry = request[1];
                break;
            }
        }
        request = *(int **)((char *)request + 0x14);
    }
    if (entry != -2) {
        *(int *)(manager + entry * 0x14 + 0x40) = slotDoneFlag;
        goto outer;
    }
#undef request
#undef entry
}
#pragma scheduling on
#pragma use_lmw_stmw on
#pragma dont_inline reset
extern double lbl_80564F38;
#pragma fp_contract on
/* Set the texel scale to 2.0f * rightSlope / viewportWidth. */ void setTexelScale(int viewportWidth, float rightSlope) {
    gTexelScale = (2.0f * rightSlope) / (float)viewportWidth;
}
/* Clamp a texture slot's keep-alive weight (+0x38) to at most
   scale * texelScale * max(1.0f, minWeight); ignore invalid indices, a disabled
   texture system, or unused slots. */
void clampTextureSlotWeight(int textureIndex, float minWeight, float scale) {
    #pragma scheduling invalid_target
    int slotOffset;
    char *textureSlot;
    float clampedMin;
    float currentWeight;
    float maxWeight;
    if (textureIndex == -1)
        return;
    slotOffset = textureIndex * 0x4C;
    textureSlot = (char *)gTextureSlotTable + slotOffset;
    if ((unsigned char)gTextureUpdateEnabled == 0)
        return;
    if (*(int *)(textureSlot + 0x3C) == 0)
        return;
    clampedMin = lbl_80564F40;
    clampedMin = (clampedMin > minWeight) ? clampedMin : minWeight;
    currentWeight = *(float *)(textureSlot + 0x38);
    maxWeight = scale * (gTexelScale * clampedMin);
    currentWeight = (currentWeight < maxWeight) ? currentWeight : maxWeight;
    *(float *)(textureSlot + 0x38) = currentWeight;
}
#pragma dont_inline off
/* Marks a texture slot as used this pass: raises its keep-alive weight (+0x38)
 * to the floor clampTextureSlotWeight keeps (the 1.0f / 1e-5f pair in .sdata2) and stamps
 * its use count (+0x48) with 1000000, so the eviction pass evictUnusedTextures - which
 * only weighs slots whose count is positive - leaves it resident.
 * The slot index -1 (no texture) is ignored. */
/* Mark a texture slot as used: raise its keep-alive weight and stamp a large use count so the eviction pass leaves it resident (-1 is ignored). */ void markTextureSlotUsed(int textureIndex) {
#define gTextureSlots gTextureSlotTable
#define TEX_KEEP_USE_COUNT 1000000
    int slotOffset;
    if (textureIndex == -1)
        return;
    clampTextureSlotWeight(textureIndex, lbl_80564F40, lbl_80564F44);
    slotOffset = textureIndex * 0x4C;
    *(int *)((char *)gTextureSlots + slotOffset + 0x48) = TEX_KEEP_USE_COUNT;
#undef gTextureSlots
#undef TEX_KEEP_USE_COUNT
}

extern int lbl_8055FCC0;
extern float lbl_80564F48;
extern int KERNEL_GetTimeMs(void);
#pragma scheduling on
void resetTextureSlots(void) {
    float f = 1000000000000.0f;
    int offset = 0;
    unsigned int i;
    int counter;
    int zero = 0;
    int next;
    void *root;

    for (i = 0; i < 0x40; i++) {
        *(float *)((char *)gTextureSlotTable + offset + 0x38) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x48) = zero;
        *(float *)((char *)gTextureSlotTable + offset + 0x84) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x94) = zero;
        *(float *)((char *)gTextureSlotTable + offset + 0xD0) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0xE0) = zero;
        *(float *)((char *)gTextureSlotTable + offset + 0x11C) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x12C) = zero;
        *(float *)((char *)gTextureSlotTable + offset + 0x168) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x178) = zero;
        *(float *)((char *)gTextureSlotTable + offset + 0x1B4) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x1C4) = zero;
        *(float *)((char *)gTextureSlotTable + offset + 0x200) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x210) = zero;
        *(float *)((char *)gTextureSlotTable + offset + 0x24C) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x25C) = zero;
        offset += 0x260;
    }

    {
        static int sCounter;
        root = *(void **)gTextureManager;
        *(void **)((char *)root + 0x2844) = 0;
        *(void **)((char *)root + 0x283C) = 0;
        *(void **)((char *)root + 0x2840) = 0;
        counter = sCounter;
        sCounter = counter + 1;
    }
    if ((unsigned char)counter == 0)
        *(int *)((char *)root + 0x1C) = KERNEL_GetTimeMs();
}

/* Set the texture-system flag (gTextureUpdateEnabled): zero disables per-entry texture
 * processing/updates; nonzero enables it. Read back by getTextureUpdateEnabled. */
/* Set gTextureUpdateEnabled: zero skips per-entry texture weight updates and the eviction pass; nonzero enables them. Read back by getTextureUpdateEnabled. */ void setTextureUpdateEnabled(char value) {
    gTextureUpdateEnabled = value;
}

/* Returns gTextureUpdateEnabled, the texture-system flag set through setTextureUpdateEnabled.
 * Zero disables per-entry texture processing/updates; shown on the debug overlay. */
/* Return gTextureUpdateEnabled, the flag set by setTextureUpdateEnabled; zero skips per-entry texture weight updates and eviction. */ char getTextureUpdateEnabled(void) {
    return gTextureUpdateEnabled;
}

/* Return 1 when the texture manager is absent or its +4 block-list head is non-zero; drawDebugPanel shows the CACHING label while this is 0. */ int isTextureCacheIdle(void) {
    char *manager = *(char **)gTextureManager;
    return manager == 0 || *(int *)(manager + 4) != 0;
}
extern float lbl_80564F4C;
extern float lbl_80564F50;
#pragma push
#pragma cplusplus reset
#pragma processor 750
#pragma use_lmw_stmw off
typedef struct TexPriorityNode {
    int f0;
    int f4;
    float f8;
    int fC;
    struct TexPriorityNode *f10;
} TexPriorityNode;

static inline void texUpdatePriorityNode(char *root, TexPriorityNode *node, float value, int updateFrame) {
    node->f8 = value;
    if (updateFrame && node->f4 == 2) {
        node->fC = *(int *)(root + 0x2848);
    }
    if (node->f4 == 0 && value < 0.75f &&
        (*(TexPriorityNode **)(root + 0x2844) == 0 ||
         ((node->f8 < (*(TexPriorityNode **)(root + 0x2844))->f8) & 0xFFFFu))) {
        *(TexPriorityNode **)(root + 0x2844) = node;
    }
    if (node->f4 == 2) {
        TexPriorityNode *scan;
        TexPriorityNode **link = (TexPriorityNode **)(root + 0x283C);
        while ((scan = *link) != 0) {
            if ((scan->f8 < node->f8) & 0xFFFFu) {
                break;
            }
            link = &scan->f10;
        }
        node->f10 = scan;
        *link = node;
    }
}

void evictUnusedTextures(void)
{
  typedef struct TexNode
  {
    unsigned int f0;
    int f4;
    float f8;
    int fC;
    struct TexNode *f10;
  } TexNode;
  char *entry;
  int slotOffset;
  int offset;
  int i;
  char **scanLink;
  char **mergeLink;
  for (i = 0; i < 0x200; i++)
  {
    entry = ((char *) gTextureSlotTable) + ((i * 19) << 2);
    {
      int has3C = (*((int *) (entry + 0x3C))) != 0;
      if (((*((int *) entry)) > 0) && has3C)
      {
        if ((*((int *) (entry + 0x48))) > 0)
        {
          float convertedFloat;
          float value;
          int ret;
          ret = getTextureSlotLongestSide(i);
          convertedFloat = (float) (ret * 2);
          value = convertedFloat * (*((float *) (entry + 0x38)));
          value = value - 1.0f;
          {
            TexNode *node;
            char *root = *((char **) gTextureManager);
            node = &((TexNode *) (root + 0x3C))[i];
            node->f8 = value;
            if (node->f4 == 2)
            {
              node->fC = *((int *) (root + 0x2848));
            }
            if (((node->f4 == 0) && (value < 0.75f)) && (((*((TexNode **) (root + 0x2844))) == 0) || ((node->f8 < (*((TexNode **) (root + 0x2844)))->f8) & 0xFFFFu)))
            {
              *((TexNode **) (root + 0x2844)) = node;
            }
            if (node->f4 == 2)
            {
              TexNode *scan;
              TexNode **link = (TexNode **) (root + 0x283C);
              while ((scan = *link) != 0)
              {
                if ((scan->f8 < node->f8) & 0xFFFFu)
                {
                  break;
                }
                link = &scan->f10;
              }
              *link = node;
              node->f10 = scan;
            }
          }
        }
        else
        {
          char *root = *((char **) gTextureManager);
          TexNode *node = &((TexNode *) (root + 0x3C))[i];
          float value = 4.0f;
          node->f8 = value;
          if (((node->f4 == 0) && (value < 0.75f)) && (((*((TexNode **) (root + 0x2844))) == 0) || ((node->f8 < (*((TexNode **) (root + 0x2844)))->f8) & 0xFFFFu)))
          {
            *((TexNode **) (root + 0x2844)) = node;
          }
          if (node->f4 == 2)
          {
            TexNode *scan;
            TexNode **link = (TexNode **) (root + 0x283C);
            while ((scan = *link) != 0)
            {
              if ((scan->f8 < node->f8) & 0xFFFFu)
              {
                break;
              }
              link = &scan->f10;
            }
            *link = node;
            node->f10 = scan;
          }
        }
      }
    }
  }
  if ((unsigned char) gTextureUpdateEnabled == 0)
  {
    char *root = *((char **) gTextureManager);
    char *node = *((char **) (root + 0x283C));
    while (node != 0)
    {
      if ((*((int *) (node + 4))) == 2)
      {
        char *head = *((char **) (root + 0x10));
        int flag = 0;
        int unk = (*((int *) (node + 0xC))) + 2;
        int slot = *((int *) node);
        if (head != 0)
        {
          char *entry2 = ((char *) gTextureSlotTable) + (slot * 0x4C);
          *((int *) (head + 4)) = *((int *) (entry2 + 0x40));
          *((int *) (head + 8)) = unk;
          *((int *) (head + 0xC)) = 0;
          *((char **) head) = entry2 + 4;
          texMoveNode((void **) (root + 0xC), (void **) (root + 0x10), head);
          *((int *) (entry2 + 0x40)) = 0;
          {
            char *pool;
            char **link;
            char *freeNode;
            char *other;
            pool = *((char **) ((*((char **) (root + 0x38))) + 4));
            link = (char **) (pool + 0xC);
            freeNode = (char *) ((*((int *) (entry2 + 0x44))) - ((*((int *) (pool + 4))) + 1));
            while ((other = *link) != 0)
            {
              if (other == freeNode)
              {
                *link = *((char **) (freeNode + 8));
                break;
              }
              link = (char **) (other + 8);
            }
            mergeLink = (char **) (pool + 8);
            *((char **) (freeNode + 8)) = *mergeLink;
            *mergeLink = freeNode;
            {
              char *other2;
              int pageSize;
              
              do
              {
                scanLink = (char **) (pool + 8);
                i = 0;
                while ((other2 = *scanLink) != 0)
                {
                  int canMerge;
                  pageSize = *((int *) (pool + 4));
                  canMerge = (((((((char *) (*mergeLink)) + pageSize) + (*((int *) ((*mergeLink) + 4)))) + 1) == other2) || ((((((char *) other2) + pageSize) + (*((int *) (other2 + 4)))) + 1) == (*mergeLink)));
                  if (canMerge)
                  {
                    link = mergeLink;
                    if ((((((char *) other2) + pageSize) + (*((int *) (other2 + 4)))) + 1) == (*mergeLink))
                    {
                      link = scanLink;
                      scanLink = mergeLink;
                    }
                    mergeLink = link;
                    i = 1;
                    *((int *) ((*link) + 4)) = ((*((int *) ((*link) + 4))) + (*((int *) ((*scanLink) + 4)))) + ((pageSize + 0x10) & (~pageSize));
                    *scanLink = *((char **) ((*scanLink) + 8));
                    break;
                  }
                  scanLink = (char **) (other2 + 8);
                }
              }
              while (i != 0);
            }
            *((int *) (entry2 + 0x44)) = 0;
            flag = 1;
            ((void (*)(void *, void *)) textureNoopCallback)(entry2 + 4, &sDiscardingName);
          }
        }
        if (flag != 0)
        {
          *((int *) (node + 4)) = 0;
        }
        break;
      }
      node = *((char **) (node + 0x10));
    }
  }
  {
    char *root = *((char **) gTextureManager);
    processTextureRequests(root);
    texAllocPending(root);
    evictTextureNodes(root, *((int *) (root + 0x2848)));
    *((int *) (root + 0x2848)) = (*((int *) (root + 0x2848))) + 1;
  }
  gActiveTextureSlot = -2;
}
#pragma pop
