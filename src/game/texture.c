// texture — textures + SimpleHeap ("texture: create %s in scene").
// Recovered TU window 0x802CA0E4..0x802CCB84+thunk (see docs/attribution_analysis.md).
// Static-init thunk fn_802CCB84 (+ .ctors slot 0x802ED5AC) remains in
// auto/text_802CCB84_.c pending a promotion pass.
#include <macros.h>
extern char lbl_8034BA98[];
extern void Abend_Panic(const char *, ...);
extern char lbl_8034B538[];
extern char texMsgBadExtractionName[];
extern void *jumptable_8034B794[];
extern char lbl_8034B618[];
extern int defaultTextureName;
extern int DrawList_isOutsideScene(void);
extern int drCreateTexture(void *, unsigned int);
extern int lbl_8055D038;
extern int lbl_8055D040;
extern int operatorNewArray(int, int *);
extern void fn_802CB424(void);
extern void Abend_Log(const char *, ...);
extern int fn_802D92B8(int);
extern int lbl_8055D03C;
extern char lbl_8034B5F0[];
void fn_802CAC54(int);
void destroyTextureManager(void);
int fn_80128670(int);
int fn_802CA2A8(void *, int, int);
int openResourceStream(void *, int, int *);
int getResourceSizeAligned(void);
int fn_8012C958(int);

#pragma push
#pragma small_data on
DECL_SECTION(".sdata") extern int gTextureSlotTable;
DECL_SECTION(".sdata") extern int gDefaultTextureSlot;
DECL_SECTION(".sdata") extern int gActiveTextureSlot;
void fn_802D8FB4(void);
void gxBindTexture(int, int);
void fn_802DBDE8(int, int);
#pragma small_data off
#pragma pop

extern char lbl_8055D07D;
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
/* Allocate and zero the 512-entry texture-slot table (gTextureSlotTable), then register the built-in "null" and "gclmap" textures; on success select the lightmap and bind its GPU handle. */ /* Initialize the 0x200-entry texture record table, load the null and lightmap textures, and select the lightmap. */ void fn_802CA0E4(void) {
    char *messages = lbl_8034B538;
    int recordOffset;
    int slotIndex;
    int textureId;
    register int lightmapEntry;

    gTextureSlotTable = operatorNewArray(0x9800, &lbl_8055D040);
    fn_802CB424();
    slotIndex = 0;
    recordOffset = 0;
    do {
        memset((void *)(gTextureSlotTable + recordOffset), 0, 0x4C);
        slotIndex++;
        recordOffset += 0x4C;
    } while (slotIndex < 0x200);
    gActiveTextureSlot = -2;
    textureId = ((int (*)(int, int))RegisterTextureByName)(lbl_8055D038, 0);
    gDefaultTextureSlot = textureId;
    if (textureId == -1)
        Abend_Panic(messages + 0x40, lbl_8055D038);
    textureId = ((int (*)(int, int))RegisterTextureByName)((int)(messages + 0x60), 0);
    lbl_8055D03C = textureId;
    if (textureId != -1) {
        Abend_Log(messages + 0x6C);
        lightmapEntry = gTextureSlotTable;
        lightmapEntry += lbl_8055D03C * 0x4C;
        fn_802D92B8(*(int *)(lightmapEntry + 0x28));
        return;
    }
    Abend_Log(messages + 0x88);
}

/* Shut down the texture system: release the built-in texture handles, report any of the 512 texture slots still in use, and free the slot table. */ void fn_802CA1E0(void) {
    /* Texture system shutdown: release active texture handles, warn for any of the
       512 0x4C-byte texture slots still in use, then free the texture pool. */
    int byteOffset;
    int slotIndex;
    if (lbl_8055D03C != -1) {
        fn_802CAC54(lbl_8055D03C);
        lbl_8055D03C = -1;
    }
    fn_802CAC54(gDefaultTextureSlot);
    gDefaultTextureSlot = -1;
    slotIndex = 0;
    byteOffset = 0;
    do {
        if (*(int *)(gTextureSlotTable + byteOffset) != 0)
            Abend_Panic(lbl_8034B5F0, slotIndex, gTextureSlotTable + byteOffset + 4);
        slotIndex++;
        byteOffset += 0x4C;
    } while (slotIndex < 0x200);
    destroyTextureManager();
    fn_80128670(gTextureSlotTable);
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
extern char lbl_8055D048;              /* ".tm0": suffix of a texture archive member's name */
/* Build a texture archive name into dst: bounded-copy srcName, truncate at its '.' extension, then append the ".tm0" suffix; returns dst. */ int fn_802CA2A8(void *dst, int capacity, int srcName) {
    /* Build a texture archive name: copy the source name into the caller's
       buffer, cut it at its '.' extension, then append the ".tm0" suffix. */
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

    dot = gameStrrchr(name, '.'); /* strchr: cut the name at its extension */
    *dot = 0;
    suffix = &lbl_8055D048;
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
#define BuildTextureArchiveName fn_802CA2A8
#define OpenResource openResourceStream
#define GetResourceSize getResourceSizeAligned
#define CloseResource fn_8012C958
    char archiveName[0x20];
    int resourceHandleOut;
    int resourceSize;
    int resourceHandle;
    resourceSize = 0;
    BuildTextureArchiveName(archiveName, 0x20, textureName);
    resourceHandle = OpenResource(archiveName, 0x54455820, &resourceHandleOut);
    if (resourceHandle != 0) {
        resourceSize = GetResourceSize();
        CloseResource(resourceHandle);
    }
    return resourceSize;
#undef BuildTextureArchiveName
#undef OpenResource
#undef GetResourceSize
#undef CloseResource
}

#pragma use_lmw_stmw off
int fn_802CA3F4(void *arg0, int arg1, int arg2, int arg3, int arg4) {
    register unsigned char *src = (unsigned char *)arg1;
    register int value = arg2;
    register int mode1 = arg3;
    register int mode2 = arg4;
    register int *dst = (int *)arg0;
    unsigned char c5, c12, c4, c7, c6, c10;
    unsigned short h12, h0, h2;
    int ptr14;
    int flags;

    memset(arg0, 0, 0x34);
    c5 = src[5];
    c12 = src[0xB];
    c4 = src[4];
    c7 = src[7];
    c6 = src[6];
    h12 = *(unsigned short *)(src + 0xC);
    c10 = src[0xA];
    h0 = *(unsigned short *)src;
    h2 = *(unsigned short *)(src + 2);
    ptr14 = *(int *)(src + 0x14);
    flags = c12 & 1;
    dst[2] = flags;
    dst[0] = c5 & 0x7F;
    dst[5] = c7;
    dst[4] = c6;
    dst[3] = h12;
    dst[6] = c12;
    *(unsigned char *)((char *)arg0 + 0x1C) = c10;
    dst[1] = value;
    dst[8] = (signed char)c4;
    dst[9] = h0;
    dst[10] = h2;
    dst[11] = ptr14;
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
    }
}
#pragma dont_inline on
// Creates a texture from a descriptor and name, logging creation to the current scene when needed.
/* Build a texture-creation request from a descriptor and name, log it in the scene unless it is the default name, then create the texture. */ int fn_802CA4E0(int textureDesc, int textureName, int isRenderTarget, int createParam, int param4) {
    char request[0x34];
    if (DrawList_isOutsideScene() == 0 && (unsigned int)textureName != (unsigned int)defaultTextureName)
        Abend_Log(lbl_8034B618, textureName);
    fn_802CA3F4(request, textureDesc, isRenderTarget == 1 ? 3 : 1, createParam, param4);
    return drCreateTexture(request, textureName);
}
#pragma dont_inline reset
#pragma use_lmw_stmw on

extern void fn_802D8DCC(void *, int);
static inline void swap16_802CA57C(unsigned char *p) {
    unsigned char t = p[0];
    p[0] = p[1];
    p[1] = t;
}
static inline void swap32_802CA57C(unsigned char *p) {
    unsigned char t = p[0];
    p[0] = p[3];
    p[3] = t;
    t = p[1];
    p[1] = p[2];
    p[2] = t;
}
#pragma push
#pragma auto_inline off
/* Byte-swaps and relocates a resource header in place once, then builds a context and processes it. */
/* Byte-swaps and relocates a loaded "TEX " resource header in place once (guarded by the 0x80 flag at +5), then builds a texture request from it and dispatches it to fn_802D8DCC. */ void fn_802CA57C(void *texData, int texturePath, int value, int flags) {
    unsigned char *header = (unsigned char *)texData;
    char request[0x34];
    if ((header[5] & 0x80) == 0) {
        swap32_802CA57C(header + 0x14);
        swap16_802CA57C(header + 0);
        swap16_802CA57C(header + 2);
        swap16_802CA57C(header + 0xC);
        *(int *)(header + 0x14) = (int)((unsigned char *)texData + *(int *)(header + 0x14));
        fn_802CA3F4(request, (int)texData, 0, value, flags);
        fn_802D8DCC(request, texturePath);
        header[5] |= 0x80;
    }
}
#pragma pop
extern int getResourceData(const char *, int *, int *, signed char *, unsigned char *);
extern char lbl_8034B634[];
extern char lbl_8034B658[];
extern void fn_802CA57C(void *, int, int, int);
#pragma scheduling invalid_target
/* Loads a "TEX " texture resource by path (texturePath), verifies 128-byte alignment
   and version 15 (0xF), and endian-swaps/initializes the loaded header when newly
   loaded (swapEndian != 0). */
/* Load a "TEX " texture resource by path, verify 128-byte alignment and version 15, and byte-swap/initialize the loaded header when newly loaded. */ int fn_802CA658(int texturePath, int flags) {
    unsigned int version;
    int dataSize;
    signed char newlyLoaded = 0;
    unsigned char swapEndian = 0;
    int textureData;
    textureData = ((int (*)(int, int, unsigned int *, int *, signed char *, unsigned char *))getResourceData)(texturePath, 0x54455820, &version, &dataSize, &newlyLoaded, &swapEndian);
    if (textureData != 0) {
        if ((textureData & 0x7F) != 0)
            Abend_Panic(lbl_8034B634, texturePath, textureData);
        if (version != 0xF)
            Abend_Panic(lbl_8034B658, texturePath, version);
        if (swapEndian != 0)
            fn_802CA57C((void *)textureData, texturePath, 0, flags);
    }
    return textureData;
}
#pragma scheduling on
    /* Return the MMT_* material-type name string for a material type id (15 names, plus "<unknown>" for out-of-range ids). */
    char *fn_802CA72C(unsigned int matType) {
    char *nameTable = lbl_8034B538;
    switch (matType) {
    case 0: return nameTable + 0x140;
    case 1: return nameTable + 0x150;
    case 2: return nameTable + 0x174;
    case 3: return nameTable + 0x180;
    case 4: return nameTable + 0x190;
    case 5: return nameTable + 0x1A0;
    case 6: return nameTable + 0x1B4;
    case 7: return nameTable + 0x1C0;
    case 8: return nameTable + 0x1CC;
    case 9: return nameTable + 0x1E0;
    case 10: return nameTable + 0x1F0;
    case 11: return nameTable + 0x20C;
    case 12: return nameTable + 0x21C;
    case 13: return nameTable + 0x228;
    case 14: return nameTable + 0x244;
    default: return nameTable + 0x250;
    }
}

#pragma dont_inline fn_802CA7D4
/* Default texture-compatibility callback used by fn_802CA898 (called through an
 * int(*)(int,int,int) cast): always reports true (1), so a matched slot's state
 * is never reset. */
char fn_802CA7D4(void) { return 1; }
/* True when the path's first byte is '*' (0x2A), marking a special extraction name. */
int texIsExtractionName(const unsigned char *path) {
    /* True when the path begins with '*' (0x2A), the marker for a special texture extraction name. */
    return ((signed char)*path - 0x2A) == 0;
}

#pragma dont_inline fn_802CA7F4
/* Return nonzero when the path string contains a '/' separator. */
/* Test whether a path string contains a '/' separator. */ /* Return nonzero when the path string contains a '/' separator. */ /* Return nonzero when the path string contains a '/' separator. */ int fn_802CA7F4(const char *path) { return strchr(path, '/') != 0; }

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
extern void fn_802CA57C(void *, int, int, int);
extern int fn_802CA4E0(int, int, int, int, int);
extern int stricmp(const char *, const char *);
extern unsigned int strlen(const char *);
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
int fn_802CA898(int arg0, int arg1, int arg2, int arg3) {
    struct Entry {
        int refCount;
        char name[0x20];
        int type;
        int handle;
        int resource;
        unsigned char flag;
        unsigned char pad[3];
        int arg3;
        int unk38;
        int size;
        int unk40;
        int unk44;
        int unk48;
    };
    struct Entry *entry;
    unsigned strings;
    unsigned char first;
    int best;
    
    int path_value;
    int size;
    char *src;
    int count;
    char *dst;
    int c;
    int flag;

    path_value = arg0;
    strings = (int)lbl_8034B538;
    if (strlen((char *)path_value) >= 0x10 &&
        ((int (*)(const char *))texIsExtractionName)((char *)path_value) == 0 &&
        fn_802CA7F4((char *)path_value) == 0) {
        Abend_Panic((const char *)(strings + 0x2B8), (char *)path_value, strlen((char *)path_value), 0x10);
    }
    if (strlen((char *)path_value) >= 0x20)
        Abend_Panic((const char *)(strings + 0x2E0), (char *)path_value, strlen((char *)path_value), 0x20);
    if ((signed char)*(char *)path_value == 0 && arg3 == 1)
        path_value = (int)(strings + 0x30C);

    first = *(unsigned char *)path_value;
    flag = arg2 != 0;
    if ((signed char)first == 0 || (signed char)first == '.' || (signed char)first == '#')
        return -1;

    best = -1;
    for (count = 0; count < 0x200; count++) {
        entry = &((struct Entry *)gTextureSlotTable)[count];
        if (entry->refCount > 0) {
            if (stricmp(entry->name, (char *)texGetExtractionName((int)(char *)path_value)) == 0 &&
                entry->type == arg1 &&
                flag == 0) {
                if (((int (*)(int, int, int))fn_802CA7D4)((int)(char *)path_value, arg3, ((struct Entry *)gTextureSlotTable)[count].arg3) == 0) {
                    Abend_Log((const char *)(strings + 0x318), (char *)path_value);
                    ((struct Entry *)gTextureSlotTable)[count].size = 0;
                    ((struct Entry *)gTextureSlotTable)[count].arg3 = 0xE;
                }
                entry->refCount++;
                return count;
            }
        } else if (best < 0) {
            best = count;
        }
    }

    if (best < 0)
        Abend_Panic((const char *)(strings + 0x33C), (char *)path_value);

    if (flag == 0) {
        arg2 = fn_802CA658((int)(char *)path_value, arg3);
        if (arg2 == 0) {
            Abend_Log((const char *)(strings + 0x354), (char *)path_value);
            arg2 = fn_802CA658((int)(strings + 0x370), 0xE);
        }
    } else {
        ((int (*)(int, int, int, int))fn_802CA57C)(arg2, (int)(char *)path_value, 0, arg3);
    }
    if (arg2 == 0)
        return -1;

    entry = &((struct Entry *)gTextureSlotTable)[best];
    entry->flag = flag;
    { int repair_store_value = 1; entry->refCount = repair_store_value; }
    entry->unk48 = 0;
    entry->type = arg1;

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

    entry->unk40 = 0;
    entry->unk44 = 0;
    entry->resource = arg2;
    entry->arg3 = arg3;
    entry->handle = fn_802CA4E0(arg2, (int)(char *)path_value, 0, 0, arg3);
    gActiveTextureSlot = -2;
    return best;
}
#pragma dont_inline reset
#pragma scheduling on
#pragma use_lmw_stmw reset
/* Register a texture slot from its name and scene id (type 0), with no backing resource and fixed category 0xE; returns the slot index. */ /* Register a texture slot from its name and scene id (type 0), with no backing resource and fixed category 0xE; returns the slot index. */ void RegisterTextureByName(int name, int sceneId) {
    /* Register a named texture with a scene id and fixed type 0xE, with no backing resource. */
    fn_802CA898(name, sceneId, 0, 0xE);
}

void RegisterTextureWithResource(int textureName, int resourceHandle) {
    /* Register a named texture backed by an existing resource handle, with no scene id and fixed type 0xE. */
    fn_802CA898(textureName, 0, resourceHandle, 0xE);
}

/* Register a named texture slot with no scene id and no backing resource, stamping category into the new entry; returns the slot index (the void declaration hides it). */ void registerTexture(int name, int category) {
    /* Register a named texture with no scene id and no backing resource, using type as its category. */
    fn_802CA898(name, 0, 0, category);
}

extern void releaseResource(void *);
extern void fn_802CB82C(int);
extern void fn_802CAD28(int);
extern char lbl_8034B8E0[];
#pragma opt_strength_reduction off
void fn_802CAC54(int arg0)
{
  int *entry;
  int offset;
  char *base;
  if (arg0 == (-1))
  {
    return;
  }
  if ((arg0 >= 0) && (arg0 < 0x200))
  {
    offset = arg0 * 0x4C;
    base = (char *) gTextureSlotTable;
    entry = (int *) (base + offset);
    if (entry[0] <= 0)
    {
      Abend_Panic(lbl_8034B8E0, (base + offset) + 4);
    }
  }
  offset = arg0 * ((long) 0x4C);
  entry = (int *) (((char *) gTextureSlotTable) + offset);
  if ((*((unsigned char *) (((char *) entry) + 0x30))) != 0)
  {
    fn_802CAD28(arg0);
    return;
  }
  entry[0]--;
  if ((entry[0] == 0) && (entry[0x2C / 4] != 0))
  {
    fn_802CB82C(arg0);
    releaseResource((void *) entry[0x2C / 4]);
    entry[0x2C / 4] = 0;
    ((void (*)(int)) fn_802D8FB4)(entry[0x28 / 4]);
  }
}
/* Release one reference to a texture slot; on the final reference, clear the slot's resource handle at +0x2C and free its GPU texture object at +0x28 via fn_802D8FB4. */ /* Release one reference to a texture slot (the matching counterpart to fn_802CAC54's non-cached release path); on the final reference, clear the slot's resource handle at +0x2C and free its GPU texture object at +0x28 via fn_802D8FB4. */ void fn_802CAD28(int slotIndex) {
    int *textureSlot;
    int refCount;
#define gTextureSlots gTextureSlotTable
    /* Release a texture slot reference; on the last one, drop its resource handle and GPU texture object. */
    if (slotIndex == -1)
        return;
    textureSlot = (int *)(gTextureSlots + slotIndex * 0x4C);
    refCount = --textureSlot[0];
    if (refCount != 0)
        return;
    if (textureSlot[0x2C / 4] == 0)
        return;
    textureSlot[0x2C / 4] = 0;
    ((void (*)(int))fn_802D8FB4)(textureSlot[0x28 / 4]);
#undef gTextureSlots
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
/* Bind the texture of slot textureSlot (no texture for -1) to unitIndex via fn_802DBDE8. */
/* Bind the texture held in slot textureSlot to GPU texture unit unitIndex; a slot of -1 binds no texture (handle 0). Each slot record is 0x4C bytes with its GPU handle at +0x28. */ /* Bind the texture held in slot textureSlot to GPU texture unit unitIndex; a slot of -1 binds no texture (handle 0). Each slot record is 0x4C bytes with its GPU handle at +0x28. */ void fn_802CADD0(int textureSlot, int unitIndex) {
    int recordOffset;
    char *slotTable;
    if (textureSlot == -1) {
        fn_802DBDE8(unitIndex, 0);
    } else {
        recordOffset = textureSlot * 0x4C;
        slotTable = (char *)gTextureSlotTable;
        fn_802DBDE8(unitIndex, *(int *)(slotTable + recordOffset + 0x28));
    }
}

/* Return whether slotIndex is a valid texture slot (0..0x1FF) whose 0x4C-byte record marks a texture as loaded. */ /* Return whether slotIndex is a valid texture slot (0..0x1FF) whose 0x4C-byte record marks a texture as loaded. */ int TextureSlot_isLoaded(int slotIndex) {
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
extern int fn_802CA3F4(void *, int, int, int, int);
extern int drCreateTexture(void *, unsigned int);
extern char lbl_8034B618[];
extern char lbl_8034B538[];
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
/* Copy a texture name into the given slot's 0x20-byte name buffer, truncating to
 * 0x1F characters and always null-terminating. Does nothing for an invalid or
 * unloaded slot. */
void fn_802CAE98(int slotIndex, char *srcName) {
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
int fn_802DB2C0(int);
void fn_802CA57C(void *, int, int, int);
int fn_802CA4E0(int, int, int, int, int);
int fn_802CA898(int, int, int, int);
#pragma push
#pragma small_data on
DECL_SECTION(".sdata") extern int gTextureSlotTable;
#pragma small_data off
#pragma pop
void fn_802D8FB4(void);
extern int defaultTextureName;
extern int mip0Path;
#pragma scheduling invalid_target
#pragma dont_inline loadMipTexture
int loadMipTexture(void *loadedBlock, void *createParam, void *relocateBase) {
    /* Load a mipmapped texture: byte-swap/relocate the loaded descriptor under the "mip0" path, then create it with the default "mip-0" name. */
    register int data = (int)loadedBlock;
    register int base = (int)relocateBase;
    register int param = (int)createParam;
    ((int (*)(int, int, int, int))fn_802CA57C)(data, (int)&mip0Path, 0, base);
    return fn_802CA4E0(data, defaultTextureName, 0, param, base);
}
#pragma scheduling on
void fn_802CB3F4(void) {
#define releaseTexture fn_802D8FB4
    /* Tail-forward the caller's texture handle to the texture-object releaser. */
    releaseTexture();
#undef releaseTexture
}

void fn_802CB3F8(void) {
    /* Empty no-op callback used throughout the texture module (invoked with two arguments
     * via casts); it intentionally does nothing. */
}

DECL_SECTION(".sdata") extern char gTextureManager[];
#pragma push
#pragma small_data on
DECL_SECTION(".sdata") extern int gTextureSlotTable;
#pragma small_data off
#pragma pop
extern float lbl_80564F40; /* 1.0f: floor for the scale fn_802CC550 weighs a slot by */
extern float lbl_80564F44; /* 1e-5f: weight a slot is raised to when it is just used */
extern float lbl_8055FCC4; /* texel scale, set by fn_802CC518 */
      extern unsigned short lbl_8055FCA8; /* expected value (0x100) compared against a texture's referenced-object field at +0xC */
/* Return nonzero when the referenced texture object's +0xC u16 differs from
 * the expected value; slot -1 has no object and yields 0. */
int fn_802CAF8C(int slot) {
    int *slotEntry;
    unsigned short expected;
    if (slot == -1)
        return 0;
    slotEntry = (int *)(slot * 0x4C + gTextureSlotTable);
    expected = lbl_8055FCA8;
    return *(unsigned short *)(*(slotEntry + 11) + 0xC) != expected;
}
void fn_802CC550(int, float, float);
/* Bind a texture slot as a render target: forward the slot's +0x28 GPU handle to the (no-op) texture trace hook. */ int Texture_BindRenderTarget(int textureSlot) {
    /* Forward a texture slot's +0x28 handle to the no-op trace hook fn_802DB2C0. */
    int *slotEntry = (int *)(gTextureSlotTable + textureSlot * 0x4C);
    return fn_802DB2C0(slotEntry[0x28 / 4]);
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
extern int lbl_8055D070;
/* Allocate and initialize a 0x18-byte texture descriptor with the given dimensions, format, mip count, texture id and creation flags. */ int fn_802CB2FC(int width, int height, int format, unsigned char mipCount, unsigned short texId, unsigned char createFlags) {
    /* Allocate and initialize a 0x18-byte texture/entry record with the given fields and defaults. */
    unsigned char *desc = (unsigned char *)operatorNew(0x18, &lbl_8055D070);
    *(unsigned short *)(desc + 0) = width;
    *(unsigned short *)(desc + 2) = height;
    desc[4] = format;
    desc[5] = mipCount;
    *(unsigned short *)(desc + 0xC) = texId;
    desc[6] = 0;
    desc[8] = 5;
    desc[9] = 0x32;
    desc[7] = createFlags;
    desc[0xB] = 2;
    *(int *)(desc + 0x14) = 0;
    desc[0xA] = 0;
    return (int)desc;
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

extern char lbl_8034B940[];
// The texture slot table: 0x200 slots of texSlotSize bytes, allocated as one
// block by fn_802CA0E4. Slot 0 is the reserved "no texture" slot, so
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
/* Allocate a texture slot: return the address of the first free one (in-use flag clear) from slot 1 onward, checking seven slots per group; on exhaustion panic and return the address just before the table. */ int fn_802CB018(void) {
    int index = 1;                    /* slot 0 is reserved */
    int freeSlot = -1;                  /* slot number, -1 while none is free */
    int group;
    unsigned char *groupStart = (unsigned char *)textureSlots + texSlotSize;
    for (group = 0; group < texSlotGroups; group++) {
        if (*(int *)groupStart == 0) { freeSlot = index; goto found; }
        index++;
        if (*(int *)(groupStart + texSlotSize) == 0) { freeSlot = index; goto found; }
        index++;
        if (*(int *)(groupStart + 2 * texSlotSize) == 0) { freeSlot = index; goto found; }
        index++;
        if (*(int *)(groupStart + 3 * texSlotSize) == 0) { freeSlot = index; goto found; }
        index++;
        if (*(int *)(groupStart + 4 * texSlotSize) == 0) { freeSlot = index; goto found; }
        index++;
        if (*(int *)(groupStart + 5 * texSlotSize) == 0) { freeSlot = index; goto found; }
        index++;
        if (*(int *)(groupStart + 6 * texSlotSize) == 0) { freeSlot = index; goto found; }
        groupStart += 7 * texSlotSize;
        index++;
    }
found:
    if (freeSlot < 0)
        Abend_Panic(lbl_8034B940); /* "tex: Out of texture slots" */
    return (int)((unsigned char *)textureSlots + freeSlot * texSlotSize);
}
#pragma pop

#pragma push
#pragma small_data on
extern char lbl_8055D05C;
extern char lbl_8055D064;
extern unsigned short lbl_8055FCAA;
#pragma small_data off
#pragma pop
extern int fn_802CB2FC(int, int, int, unsigned char, unsigned short, unsigned char);
#pragma dont_inline on
#pragma push
#pragma opt_propagation off
/* Allocate and initialize a render-target texture slot ("rtarg") and return its slot index. */
int fn_802CB128(int width, int height, int unused, int flagsMask) {
#define rtargName       lbl_8055D05C
#define rtTexName       lbl_8055D064
#define nextTexId       lbl_8055FCAA
#define allocTexSlot    fn_802CB018
#define makeTexDesc     fn_802CB2FC
#define createTexture   fn_802CA4E0
    int mipCount;
    const char *slotName;
    unsigned short texId;
    unsigned char createFlags;
    int *slot;

    /* Allocate and initialize a render-target ("rtarg") texture slot, then
     * return its index in the texture-slot table. */
    texId = nextTexId;
    slotName = &rtargName;
    createFlags = 3;
    if (flagsMask & 0x20)
        createFlags = 2;
    if (flagsMask & 0x40)
        createFlags &= ~2;
    mipCount = (flagsMask & 1) + 2;
    slot = (int *)allocTexSlot();
    memset(slot, 0, 0x4C);
    slot[0] = 1;
    slot[9] = 0;
    slot[15] = 0;
    slot[16] = 0;
    slot[17] = 0;
    slot[13] = 0xE;
    strcpy((char *)slot + 4, slotName);
    slot[11] = makeTexDesc(width, height, 1, (unsigned char)mipCount, texId, createFlags);
    slot[10] = createTexture(slot[11], (int)&rtTexName, 1, 0, slot[13]);
    return ((char *)slot - (char *)textureSlots) / 0x4C;
#undef createTexture
#undef makeTexDesc
#undef allocTexSlot
#undef nextTexId
#undef rtTexName
#undef rtargName
}
#pragma pop
/* Release a texture slot: destroy its GPU texture object, free its resource handle, and clear the slot. */
/* Release a texture slot: destroy its GPU texture handle (+0x28), free its resource handle (+0x2C), then clear both handles and the refcount (+0) to empty the slot. */ /* Release a texture slot: destroy its GPU texture handle (+0x28), free its resource handle (+0x2C), then clear both handles and the refcount (+0) to empty the slot. */ /* Release a texture slot: destroy its GPU texture handle (+0x28), free its resource handle (+0x2C), then clear both handles and the refcount (+0) to empty the slot. */ void freeTextureSlot(int slotIndex) {
    int *slot = (int *)(gTextureSlotTable + slotIndex * 0x4C);
    ((void (*)(int))fn_802D8FB4)(slot[0x28 / 4]);
    fn_80128668(slot[0x2C / 4]);
    slot[0x2C / 4] = 0;
    slot[0] = 0;
}

/* Return the larger of a texture slot's width and height (its longest side). */
/* Return the larger of a texture slot's width and height (its longest side). */ int getTextureSlotLongestSide(int slotIndex) {
    int *slotData = (int *)(textureSlots + slotIndex * texSlotSize);
    unsigned short *dimensions = (unsigned short *)slotData[0x2C / 4];
    if ((int)dimensions[1] > (int)dimensions[0])
        return dimensions[1];
    return dimensions[0];
}

#pragma unroll off
#pragma ctrloop on
void fn_802CB424(void)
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
  char *strs = lbl_8034B538;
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
    fn_801282EC(0x80);
    fn_801282F4();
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
    count = 0x40;
    p = (int *) m;
    v = 0;
    do
    {
      int k;
      for (k = 0; (unsigned short) (k < 8); k++)
      {
        p[0xF + (k * 5)] = v++;
      }

      p += 40;
    }
    while ((--count) != 0);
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
            fn_80128670(*(int *)((char *)mgr + 8));
            fn_80128670(*(int *)((char *)mgr + 0x14));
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
            fn_80128670(*(int *)((char *)mgr + 0x20));
            *(int *)((char *)mgr + 0x20) = 0;
            *(void **)((char *)mgr + 0x24) = 0;
            *(int *)((char *)mgr + 0x28) = 0;
        }
        fn_80128668(mgr);
    }
    *(void **)gTextureManager = 0;
}
#pragma opt_propagation reset

extern void fn_8012C90C(int);
extern void fn_802D915C(void *);
extern void TexRequestMoveToFront(int **, int, int *);
extern char lbl_8034B9F4;
#pragma push
#pragma small_data on
DECL_SECTION(".sdata") extern char gTextureManager[];
#pragma push
#pragma scheduling invalid_target
DECL_SECTION(".data") extern char lbl_8034B9F4;
void fn_802CB82C(int arg0) {
    char *temp_r31;
    char *temp_r29;
    char *temp_r30;
    int temp_r0;
    char *pool, *node, *other, *joined;
    char **link, **mergeLink, **scanLink;
    int pageSize, merged, mergeCandidate;

    temp_r29 = *(char **)gTextureManager;
    temp_r31 = temp_r29 + arg0 * 0x14;
    temp_r0 = *(int *)(temp_r31 + 0x40);

    if (temp_r0 == 2) {
        temp_r30 = (char *)gTextureSlotTable + arg0 * 0x4C;
        ((void (*)(int))fn_802CB3F4)(*(int *)(temp_r30 + 0x40));
        *(int *)(temp_r30 + 0x40) = 0;
        pool = *(char **)(*(char **)(temp_r29 + 0x38) + 4);
        link = (char **)(pool + 0xC);
        node = (char *)(*(int *)(temp_r30 + 0x44) - (*(int *)(pool + 4) + 1));
        while ((other = *link) != 0) {
            if (other == node) {
                *link = *(char **)(node + 8);
                break;
            }
            link = (char **)(other + 8);
        }
        mergeLink = (char **)(pool + 8);
        *(char **)(node + 8) = *mergeLink;
        *mergeLink = node;
        do {
            scanLink = (char **)(pool + 8);
            merged = 0;
            while ((other = *scanLink) != 0) {
                pageSize = *(int *)(pool + 4);
                mergeCandidate = 1;
                if (((char *)*mergeLink + pageSize + *(int *)(*mergeLink + 4) + 1 != other) &&
                    ((char *)other + pageSize + *(int *)(other + 4) + 1 != *mergeLink))
                    mergeCandidate = 0;
                if (mergeCandidate != 0) {
                    link = mergeLink;
                    if ((char *)other + pageSize + *(int *)(other + 4) + 1 == *mergeLink) {
                        link = scanLink;
                        scanLink = mergeLink;
                    }
                    merged = 1;
                    *(int *)(*link + 4) = (((pageSize + 0x10) & ~pageSize) +
                        (*(int *)(*link + 4) + *(int *)(*scanLink + 4)));
                    *scanLink = *(char **)(*scanLink + 8);
                    break;
                }
                scanLink = (char **)(other + 8);
            }
        } while (merged != 0);
        *(int *)(temp_r30 + 0x44) = 0;
        ((void (*)(void *, void *))fn_802CB3F8)(temp_r30 + 4, &lbl_8034B9F4);
    } else if (temp_r0 == 1) {
        temp_r30 = *(char **)temp_r29;
        while (temp_r30 != 0) {
            if (*(int *)(temp_r30 + 4) == arg0) {
                other = *(char **)(temp_r29 + 0xC);
                while (other != 0) {
                    if (*(char **)(other + 0xC) == temp_r30)
                        *(char **)(other + 0xC) = 0;
                    other = *(char **)(other + 0x10);
                }
                if (*(int *)(temp_r30 + 0x10) == -1)
                    fn_8012C90C(*(int *)temp_r30);
                fn_8012C958(*(int *)temp_r30);
                *(int *)temp_r30 = 0;
                fn_802D915C(*(void **)(temp_r30 + 0xC));
                *(int *)(temp_r30 + 0xC) = 0;

                pool = *(char **)(*(char **)(temp_r29 + 0x38) + 4);
                link = (char **)(pool + 0xC);
                node = (char *)(*(int *)(temp_r30 + 8) - (*(int *)(pool + 4) + 1));
                while ((other = *link) != 0) {
                    if (other == node) {
                        *link = *(char **)(node + 8);
                        break;
                    }
                    link = (char **)(other + 8);
                }
                mergeLink = (char **)(pool + 8);
                *(char **)(node + 8) = *mergeLink;
                *mergeLink = node;
                do {
                    scanLink = (char **)(pool + 8);
                    merged = 0;
                    while ((other = *scanLink) != 0) {
                        pageSize = *(int *)(pool + 4);
                        mergeCandidate = 1;
                        if (((char *)*mergeLink + pageSize + *(int *)(*mergeLink + 4) + 1 != other) &&
                            ((char *)other + pageSize + *(int *)(other + 4) + 1 != *mergeLink))
                            mergeCandidate = 0;
                        if (mergeCandidate != 0) {
                            link = mergeLink;
                            if ((char *)other + pageSize + *(int *)(other + 4) + 1 == *mergeLink) {
                                link = scanLink;
                                scanLink = mergeLink;
                            }
                            merged = 1;
                            *(int *)(*link + 4) = (((pageSize + 0x10) & ~pageSize) +
                                (*(int *)(*link + 4) + *(int *)(*scanLink + 4)));
                            *scanLink = *(char **)(*scanLink + 8);
                            break;
                        }
                        scanLink = (char **)(other + 8);
                    }
                } while (merged != 0);
                *(int *)(temp_r30 + 8) = 0;
                TexRequestMoveToFront((int **)(temp_r29 + 4), (int)temp_r29, (int *)temp_r30);
                break;
            }
            temp_r30 = *(char **)(temp_r30 + 0x14);
        }
    }
    *(int *)(temp_r31 + 0x40) = 0;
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
extern char lbl_8034BA28[];
extern char lbl_8055D088;
extern void texMoveNode(void **, void **, void *);
#pragma use_lmw_stmw off
/* Discard texture nodes with priority <= arg1 from the active list, moving them to
 * the free list and releasing/dereferencing any associated child resources. */
/* Evict texture nodes whose priority is at or below priorityLimit from the manager's loaded list to its free list, releasing their textures and any child resource's last reference. */ void fn_802CBC3C(void *managerPtr, int arg1) {
    register void **manager = (void **)managerPtr;
    register int priorityLimit = arg1;
    register char *childResource;
    register char *node = (char *)manager[3];
    register int zero = 0;
    register int minusOne = -1;
    int refCount;

    goto check;
inspect:
    if (*(int *)(node + 8) > priorityLimit)
        goto advance;
    ((void (*)(int, const char *))fn_802CB3F8)(*(int *)node, lbl_8034BA28);
    ((void (*)(int))fn_802CB3F4)(*(int *)(node + 4));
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
            ((void (*)(void *, const char *))fn_802CB3F8)(
                (void *)((char *)gTextureSlotTable + *(int *)(childResource + 4) * 0x4C + 4),
                &lbl_8055D088);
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
    /* One node of those two lists (fn_802CBC3C and fn_802CC10C build and retire them). */
    typedef struct TexNode {
        /* 0x00 */ char *name;        /* the texture table entry's name (+0x04) */
        /* 0x04 */ int texHandle;     /* the entry's +0x40; released by fn_802CB3F4 */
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

extern int fn_802D9068(void);
extern void startTextureRequestRead(void *, void *);
extern void TexClearRequestRefs(void *, unsigned int);
extern void fn_802CC03C(int **, int *, int);
extern int fn_802CC10C(void *, int, int, int);
extern int getTextureHeap(void *);
extern void *fn_802CC2C8(void *, int);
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
        if (fn_802D9068() != 0) {
            record = (char *)gTextureSlotTable + texId * 0x4C;
            *(int *)(request + 0x10) = zero;
        alloc_loop:
            *(void **)(request + 8) =
                fn_802CC2C8((void *)getTextureHeap(base),
                            *(int *)(record + 0x3C));
            if (*(void **)(request + 8) == 0 && freeTex != 0 &&
                fn_802CC10C(base, *(int *)freeTex,
                            *(int *)(freeTex + 0xC) + 2, (int)request) != 0) {
                *(int *)(freeTex + 4) = zero;
                freeTex = *(char **)(freeTex + 0x10);
                (*(int *)(request + 0x10))++;
                goto alloc_loop;
            }
            if (*(void **)(request + 8) != 0) {
                fn_802CC03C((int **)base, (int *)request, texId);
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
                   fn_802CC10C(base, *(int *)freeTex,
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
    extern char lbl_8055D088;
    *(int *)((char *)request + 0x10) = -1;
    ((void (*)(int, int, int, int))startStreamTransfer)(*(int *)((char *)request + 0), *(int *)((char *)request + 8), *(int *)((char *)gTextureSlotTable + *(int *)((char *)request + 4) * 0x4C + 0x3C), 0);
    ((void (*)(void *, void *))fn_802CB3F8)((char *)gTextureSlotTable + *(int *)((char *)request + 4) * 0x4C + 4, &lbl_8055D088);
}

extern char lbl_8034BA34[];
extern char lbl_8034BA70[];
int fn_802D9154(void);
void fn_802CC03C(int **listHead, int *record, int texId) {
    int entryOffset = texId * 0x4C;
    char nameBuf[0x20];
    int version;

    /* Set up a texture record for texId: build its ".tm0" name, load the TEX
       resource (version to version), store texId and drgc-tex context, report
       load/version errors, then link the record into the list. */
    record[0] = openResourceStream((char *)fn_802CA2A8(nameBuf, 0x20, (int)((char *)gTextureSlotTable + entryOffset + 4)), 0x54455820, &version);
    record[1] = texId;
    record[3] = fn_802D9154();
    if (record[0] == 0)
        Abend_Panic(lbl_8034BA34, nameBuf);
    if ((unsigned int)version != 0xF)
        Abend_Panic(lbl_8034BA70, nameBuf, version, 0xF);
    ((void (*)(int **, int, int *))TexRequestMoveToFront)(listHead, (int)listHead + 4, record);
}

#pragma optimization_level 2
#pragma opt_common_subs off
int fn_802CC10C(void *arg0, int arg1, int arg2, int arg3) {
    int result = 0;
    char *table;
    char *node;
    char *pool;
    char **link;
    char **mergeLink;
    char **scanLink;
    char *other;
    char *joined;
    int pageSize;
    int mergeCandidate;
    int merged;

    node = *(char **)((char *)arg0 + 0x10);
    if (node != 0) {
        table = (char *)(gTextureSlotTable + arg1 * 0x4C);
        *(int *)(node + 4) = *(int *)(table + 0x40);
        *(int *)(node + 8) = arg2;
        *(int *)(node + 0xC) = arg3;
        *(char **)node = table + 4;
        ((void (*)(void **, void **, void *))texMoveNode)(
            (void **)((char *)arg0 + 0xC),
            (void **)((char *)arg0 + 0x10), node);
        *(int *)(table + 0x40) = 0;

        pool = *(char **)(*(char **)((char *)arg0 + 0x38) + 4);
        link = (char **)(pool + 0xC);
        node = (char *)(*(int *)(table + 0x44) - (*(int *)(pool + 4) + 1));
        for (other = *link; other != 0; other = *link) {
            if (other == node) {
                *link = *(char **)(node + 8);
                break;
            }
            link = (char **)(other + 8);
        }

        mergeLink = (char **)(pool + 8);
        *(char **)(node + 8) = *mergeLink;
        *mergeLink = node;
        do {
            scanLink = (char **)(pool + 8);
            merged = 0;
            other = *scanLink;
            while (other != 0) {
                joined = *mergeLink;
                pageSize = *(int *)(pool + 4);
                mergeCandidate = 1;
                if (((char *)((unsigned int)joined + pageSize +
                               *(int *)(joined + 4) + 1) != other) &&
                    ((char *)((unsigned int)other + pageSize +
                               *(int *)(other + 4) + 1) != joined))
                    mergeCandidate = 0;
                if (mergeCandidate != 0) {
                    link = mergeLink;
                    if ((char *)((unsigned int)other + pageSize +
                                 *(int *)(other + 4) + 1) == joined) {
                        link = scanLink;
                        scanLink = mergeLink;
                    }
                    joined = *link;
                    mergeLink = link;
                    merged = 1;
                    *(int *)(joined + 4) =
                        (((pageSize + 0x10) & ~pageSize) +
                         (*(int *)(joined + 4) + *(int *)(*scanLink + 4)));
                    *scanLink = *(char **)(*scanLink + 8);
                    scanLink = (char **)(joined + 8);
                } else {
                    scanLink = (char **)(other + 8);
                }
                other = *scanLink;
            }
        } while (merged != 0);
        *(int *)(table + 0x44) = 0;
        result = 1;
        ((void (*)(void *, void *))fn_802CB3F8)(table + 4, &lbl_8034BA98);
    }
    return result;
}
#pragma opt_common_subs on
#pragma optimization_level reset

extern char lbl_8034BB28[];
void *fn_802CC2C8(void *arg0, int arg1)
{
  volatile int *manager = (volatile int *) arg0;
  int size = manager[1];
  int mask = ~size;
  int aligned = (((unsigned char) arg1) + size) & mask;
  char *node = (char *) 0x80000000;
  void *result = 0;
  char **link = (char **) (((char *) arg0) + 8);
  int best = ((int) node) - 1;
  char **choice = 0;
  int s2;
  int temp;
  while (node != 0)
  {
    int start = *((int *) (node + 4));
    if ((start >= aligned) && (best > start))
    {
      choice = link;
      best = start;
    }
    link = (char **) (node + 8);
    node = *link;
  }

  if (choice != 0)
  {
    char *block = *choice;
    char *next = *((char **) (block + 8));
    char *split = 0;
    int remaining = (*((int *) (block + 4))) - aligned;
    temp = (mask & (size + 0x10)) + 0x20;
    if (remaining > temp)
    {
      char *p = (block + size) + aligned;
      *((int *) (p + 1)) = 0xABCFEED0;
      split = p + 1;
      *((int *) (p + 9)) = 0;
      s2 = manager[1];
      *((int *) (p + 5)) = remaining - ((s2 + 0x10) & (~s2));
      *((void **) (p + 0xD)) = arg0;
      *((int *) (block + 4)) = aligned;
    }
    if (split != 0)
    {
      *((char **) (split + 8)) = next;
      *choice = split;
    }
    else
    {
      *choice = next;
    }
    *((char **) (block + 8)) = *((char **) (((char *) arg0) + 0xC));
    *((char **) (((char *) arg0) + 0xC)) = block;
    result = (block + manager[1]) + 1;
  }
  if ((result == 0) && ((*((unsigned char *) arg0)) != 0))
  {
    Abend_Panic(lbl_8034BB28);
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
extern char lbl_8055D090;
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma use_lmw_stmw off
void fn_802CC410(void *texMgr) {
    struct { int *v; } w_request;
    register int zero = 0;
    register int doneFlag = 2;
    struct { int v; } w_entrySlot;
    register char *manager = (char *)texMgr;
    #define request w_request.v
    #define entry w_entrySlot.v
    int loadedSize;
    int loadedBlock;

    /* Process the manager's pending texture requests: for a request whose async
     * resource is loaded, fill its 0x4C-byte record in gTextureSlotTable, tag it
     * "LOADED", accumulate its size into +0x18, and mark its status slot at
     * +0x40 done; then restart from the list head until none is ready. */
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
                request[3] = zero;
                fn_8012C958(request[0]);
                request[0] = zero;
                request[2] = zero;
                TexRequestMoveToFront((int **)(manager + 4), (int)manager, request);
                ((void (*)(void *, const char *))fn_802CB3F8)(
                    (void *)(entry + 4), &lbl_8055D090);
                *(int *)(manager + 0x18) += *(int *)(entry + 0x3C);
                entry = request[1];
                break;
            }
        }
        request = *(int **)((char *)request + 0x14);
    }
    if (entry != -2) {
        *(int *)(manager + entry * 0x14 + 0x40) = doneFlag;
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
void fn_802CC518(int arg0, float arg1) {
    lbl_8055FCC4 = (2.0f * arg1) / (float)arg0;
}
/* Clamp a texture slot's keep-alive weight (+0x38) to a scaled minimum; ignore invalid indices, a disabled texture system, or unused slots. */
void fn_802CC550(int textureIndex, float minWeight, float scale) {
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
    if ((unsigned char)lbl_8055D07D == 0)
        return;
    if (*(int *)(textureSlot + 0x3C) == 0)
        return;
    clampedMin = lbl_80564F40;
    clampedMin = (clampedMin > minWeight) ? clampedMin : minWeight;
    currentWeight = *(float *)(textureSlot + 0x38);
    maxWeight = scale * (lbl_8055FCC4 * clampedMin);
    currentWeight = (currentWeight < maxWeight) ? currentWeight : maxWeight;
    *(float *)(textureSlot + 0x38) = currentWeight;
}
#pragma dont_inline off
/* Marks a texture slot as used this pass: raises its keep-alive weight (+0x38)
 * to the floor fn_802CC550 keeps (the 1.0f / 1e-5f pair in .sdata2) and stamps
 * its use count (+0x48) with 1000000, so the eviction pass fn_802CC770 - which
 * only weighs slots whose count is positive - leaves it resident.
 * The slot index -1 (no texture) is ignored. */
/* Mark a texture slot as used: raise its keep-alive weight and stamp a large use count so the eviction pass leaves it resident (-1 is ignored). */ void markTextureSlotUsed(int textureIndex) {
#define gTextureSlots gTextureSlotTable
#define TEX_KEEP_USE_COUNT 1000000
    int slotOffset;
    if (textureIndex == -1)
        return;
    fn_802CC550(textureIndex, lbl_80564F40, lbl_80564F44);
    slotOffset = textureIndex * 0x4C;
    *(int *)((char *)gTextureSlots + slotOffset + 0x48) = TEX_KEEP_USE_COUNT;
#undef gTextureSlots
#undef TEX_KEEP_USE_COUNT
}

extern int lbl_8055FCC0;
extern float lbl_80564F48;
extern int KERNEL_GetTimeMs(void);
#pragma scheduling on
void fn_802CC60C(void) {
    float f = 1000000000000.0f;
    int offset = 0;
    int i;
    int counter;
    int next;
    void *root;

    for (i = 0; i < 0x40; i++) {
        *(float *)((char *)gTextureSlotTable + offset + 0x38) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x48) = 0;
        *(float *)((char *)gTextureSlotTable + offset + 0x84) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x94) = 0;
        *(float *)((char *)gTextureSlotTable + offset + 0xD0) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0xE0) = 0;
        *(float *)((char *)gTextureSlotTable + offset + 0x11C) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x12C) = 0;
        *(float *)((char *)gTextureSlotTable + offset + 0x168) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x178) = 0;
        *(float *)((char *)gTextureSlotTable + offset + 0x1B4) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x1C4) = 0;
        *(float *)((char *)gTextureSlotTable + offset + 0x200) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x210) = 0;
        *(float *)((char *)gTextureSlotTable + offset + 0x24C) = f;
        *(int *)((char *)gTextureSlotTable + offset + 0x25C) = 0;
        offset += 0x260;
    }

#pragma scheduling off
    root = *(void **)gTextureManager;
    *(int *)((char *)root + 0x2844) = 0;
    counter = lbl_8055FCC0;
    *(int *)((char *)root + 0x283C) = 0;
    next = counter + 1;
    *(int *)((char *)root + 0x2840) = 0;
    lbl_8055FCC0 = next;
    if ((unsigned char)counter == 0)
        *(int *)((char *)root + 0x1C) = KERNEL_GetTimeMs();
#pragma scheduling on
}

/* Set the texture-system flag (lbl_8055D07D): zero disables per-entry texture
 * processing/updates; nonzero enables it. Read back by fn_802CC744. */
void fn_802CC73C(char enabled) {
    lbl_8055D07D = enabled;
}

/* Returns lbl_8055D07D, the texture-system flag set through fn_802CC73C.
 * Zero disables per-entry texture processing/updates; shown on the debug overlay. */
char fn_802CC744(void) {
    return lbl_8055D07D;
}

#pragma push
#pragma cplusplus on
int fn_802CC74C(void) { int result = 0; char *p = *(char **)gTextureManager; if (p != 0) { if (*(int *)(p + 4) != 0) result = 1; } return result; }
#pragma cplusplus reset
#pragma pop
extern float lbl_80564F4C;
extern float lbl_80564F50;
#pragma push
#pragma cplusplus reset
#pragma processor 750
#pragma use_lmw_stmw off
void fn_802CC770(void)
{
  char *entry;
  int slotOffset;
  int offset;
  int i;
  float f4C;
  float f40;
  float f50;
  i = 0;
  offset = 0;
  slotOffset = 0;
  f40 = lbl_80564F40;
  f50 = lbl_80564F50;
  f4C = lbl_80564F4C;
  do
  {
    entry = ((char *) gTextureSlotTable) + offset;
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
          value = value - f40;
          {
            char *root = *((char **) gTextureManager);
            char *node = ((root + slotOffset) + 0x3C);
            *((float *) (node + 8)) = value;
            if ((*((int *) (node + 4))) == 2)
            {
              *((int *) (node + 0xC)) = *((int *) (root + 0x2848));
            }
            if ((((*((int *) (node + 4))) == 0) && (value < f4C)) && (((*((char **) (root + 0x2844))) == 0) || ((value < (*((float *) ((*((char **) (root + 0x2844))) + 8)))) & 0xFFFFu)))
            {
              *((char **) (root + 0x2844)) = node;
            }
            if ((*((int *) (node + 4))) == 2)
            {
              char **link = (char **) (root + 0x283C);
              char *scan;
              while ((scan = *link) != 0)
              {
                if ((*((float *) (scan + 8))) < (*((float *) (node + 8))))
                {
                  break;
                }
                link = (char **) (scan + 0x10);
              }
              *((void **) (node + 0x10)) = scan;
              *link = node;
            }
          }
        }
        else
        {
          char *root = *((char **) gTextureManager);
          char *node = (root + slotOffset) + 0x3C;
          *((float *) (node + 8)) = f50;
          if ((((*((int *) (node + 4))) == 0) && (f50 < f4C)) && (((*((char **) (root + 0x2844))) == 0) || (((*((float *) (node + 8))) < (*((float *) ((*((char **) (root + 0x2844))) + 8)))) & 0xFFFFu)))
          {
            *((char **) (root + 0x2844)) = node;
          }
          if ((*((int *) (node + 4))) == 2)
          {
            char **link = (char **) (root + 0x283C);
            char *scan;
            while ((scan = *link) != 0)
            {
              if ((*((float *) (scan + 8))) < (*((float *) (node + 8))))
              {
                break;
              }
              link = (char **) (scan + 0x10);
            }
            *link = node;
            *((void **) (node + 0x10)) = scan;
          }
        }
      }
    }
    i++;
    offset += 0x4C;
    slotOffset += 0x14;
  }
  while (i < 0x200);
  if ((unsigned char) lbl_8055D07D == 0)
  {
    char *root = *((char **) gTextureManager);
    char *node = *((char **) (root + 0x283C));
    while (node != 0)
    {
      if ((*((int *) (node + 4))) == 2)
      {
        char *head = *((char **) (root + 0x10));
        int flag = 0;
        if (head != 0)
        {
          char *entry2 = ((char *) gTextureSlotTable) + ((*((int *) node)) * 0x4C);
          *((int *) (head + 4)) = *((int *) (entry2 + 0x40));
          *((int *) (head + 8)) = (*((int *) (node + 0xC))) + 2;
          *((int *) (head + 0xC)) = 0;
          *((char **) head) = entry2 + 4;
          texMoveNode((void **) (root + 0xC), (void **) (root + 0x10), head);
          *((int *) (entry2 + 0x40)) = 0;
          {
            char *pool;
            char **link;
            char *freeNode;
            char *other;
            char **mergeLink;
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
              int merged;
              char **scanLink;
              do
              {
                scanLink = (char **) (pool + 8);
                merged = 0;
                while ((other2 = *scanLink) != 0)
                {
                  pageSize = *((int *) (pool + 4));
                  if (((((((char *) (*mergeLink)) + (*((int *) ((*mergeLink) + 4)))) + pageSize) + 1) == other2) || ((((((char *) other2) + pageSize) + (*((int *) (other2 + 4)))) + 1) == (*mergeLink)))
                  {
                    link = mergeLink;
                    if ((((((char *) other2) + pageSize) + (*((int *) (other2 + 4)))) + 1) == (*mergeLink))
                    {
                      link = scanLink;
                      scanLink = mergeLink;
                    }
                    mergeLink = link;
                    merged = 1;
                    *((int *) ((*link) + 4)) = ((*((int *) ((*link) + 4))) + (*((int *) ((*scanLink) + 4)))) + ((pageSize + 0x10) & (~pageSize));
                    *scanLink = *((char **) ((*scanLink) + 8));
                    break;
                  }
                  scanLink = (char **) (other2 + 8);
                }
              }
              while (merged != 0);
            }
            *((int *) (entry2 + 0x44)) = 0;
            flag = 1;
            ((void (*)(void *, void *)) fn_802CB3F8)(entry2 + 4, &lbl_8034BA98);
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
    fn_802CC410(root);
    texAllocPending(root);
    fn_802CBC3C(root, *((int *) (root + 0x2848)));
    *((int *) (root + 0x2848)) = (*((int *) (root + 0x2848))) + 1;
  }
  gActiveTextureSlot = -2;
}
#pragma pop
extern void Abend_Panic(const char *, ...);
extern char texMsgBadExtractionName[];

extern int lbl_8055D03C;
extern char lbl_8034B5F0[];
void fn_802CAC54(int);
void destroyTextureManager(void);
int fn_80128670(int);
int fn_802CA2A8(void *, int, int);
int openResourceStream(void *, int, int *);
int getResourceSizeAligned(void);
int fn_8012C958(int);
extern char lbl_8034B538[];
extern char textureNullName[];
extern char invalidTextureName[];
extern int TextureSlot_isLoaded(int);
extern char lbl_8034B538[];
