#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
#include "MSL/stdarg.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void drawTextLineCore(u8 *, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern f32 getTextWidth(s32, char *, f32);
extern s32 savedFontTemplateWord;
extern s32 gTextCoordTransformHook;
extern void *gTextRenderFunc;
extern void drawTextWithTransform(char *, void *, f32, f32, f32, f32, f32, f32, f32);
typedef struct {
    const char *name;
    f32 scale;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    f32 unk18;
} Fn80231AF0_Entry;
typedef struct {
    Fn80231AF0_Entry *entries;
    s32 count;
} Fn80231AF0_Table;
typedef struct {
    s32 unk0, unk4, unk8, unkC;
    f32 *glyphs;
} Fn80231AF0_Ctx;
typedef struct {
    s32 idx;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 w2;
    s32 flag;
} Fn80231D84_Rec;
typedef struct {
    Fn80231D84_Rec *recs;
    s32 count;
} Fn80231D84_Table;
extern s32 gCurrentDrawColor;
extern u8 lbl_8055F074;
extern f32 lbl_80563690;
extern void renderGlyphQuad(void *arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
extern void drawTextPlain(char *, void *, f32, f32, f32, f32, f32, f32, f32);
extern u8 gTextQueueEnabled;
extern u8 *gTexBlockCache;
extern s32 gPictureDrawQueue[];
extern s32 getCurrentUIContext(void);
extern s32 applyGlobalBrightness(s32);
extern void DrawList_beginMode2Draw(s32, s32);
extern u8 gArtSetRecords[];
__declspec(section ".sdata") extern char sArtSetEntryName[];
__declspec(section ".sdata") extern char sArtSetKeySequence[];
__declspec(section ".sdata") extern char sArtSetKeyArtName[];
__declspec(section ".sdata") extern char sArtSetKeyArtIndex[];
__declspec(section ".sdata") extern char sArtSetKeyTexture[];
__declspec(section ".sdata") extern char sArtSetKeyScale[];
extern void *getQuietValueFile(const char *);
extern void releaseValueFile(void *);
extern void *ArtSetGet(const char *);
extern void *RegisterTextureByName(const char *, s32);
extern s32 strcollThunk(const char *, const char *, s32);
extern f32 getPictureWidth(s32, s32);
extern f32 getPictureHeight(s32, s32);

/* ---- gText: the 'GETX' font texture blocks and the cache they are held in ----
 * Readable aliases; the game's own symbols keep their placeholder names. */
#define gTexMessages lbl_80340440    /* gText's block of message strings */
#define gTexFontNameTag lbl_80340440 /* its first string, "font name": tag the name copies are allocated under */
#define gTexExtension lbl_8055B9D4   /* ".tex" */
/* Offsets into the same string block, used by the inline-art table loader
 * (loadArtSetRecords): the value file it reads and the two per-entry keys. */
#define GTEX_ART_SET_FILE 0x94          /* the value file of inline-art escape sequences */
#define GTEX_ART_SET_KEY_WIDTH 0xA0     /* float: width added to the picture when advancing */
#define GTEX_ART_SET_KEY_UNSHADED 0xB0  /* byte: 1 = keep the draw colour, 0 = brighten it */
#define GETX_FOURCC 0x47544558       /* 'GETX': the fourcc of a font texture block */
#define GTEX_NAME_LEN 0x40           /* room a cache slot reserves for a font name copy */
#define freeRingAllocObject fn_80128668 /* frees a ring-allocated C++ object: MemFreeRing(obj, source 3) */

/* Messages inside the string block at lbl_80340440. */
enum {
    GTEX_MSG_BAD_VERSION = 0xE4,    /* gText: Font "%s" has bad version %d */
    GTEX_MSG_NULL_FONT = 0x108,     /* gText: Null font %s! */
    GTEX_MSG_NO_BLOCK = 0x144,      /* gText: Failed to extract texture with font- returning NULL font. */
    GTEX_MSG_NAME_TOO_LONG = 0x15C, /* gText: Texture name %s is longer than %d, it's %d */
    GTEX_MSG_NO_RESOURCE = 0x190    /* the texture could not be registered */
};

/* A loaded 'GETX' font block, as handed back by the archive manager.
 * records and texture are stored in the file as offsets from the block and are
 * turned into pointers the first time the block is loaded (see loadFontTexture). */
typedef struct GTexBlock {
    /* 0x00 */ s32 resourceIndex;          /* texture index in the gTex resource table */
    /* 0x04 */ s32 unk04;
    /* 0x08 */ struct GTexBlock *outline;  /* the "_ol_<name>" variant, 0 when there is none */
    /* 0x0C */ u16 recordCount;            /* 0x1C-byte records at records[] */
    /* 0x0E */ u16 unk0E;
    /* 0x10 */ s32 records;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 texture;                /* the pixels registered as the resource */
} GTexBlock;

/* One slot of the font block cache: the loaded block, the name it is filed
 * under (a 0x40-byte copy of the file name) and how many hold it -
 * addFontBlockToCache adds to the count and releaseFontBlockUse takes back, releasing the
 * block once the count is gone. */
typedef struct GTexCacheEntry {
    /* 0x00 */ GTexBlock *block;
    /* 0x04 */ char *name;
    /* 0x08 */ s32 useCount;
} GTexCacheEntry;

/* The cache is one 0x16C-byte allocation (initTextFontTracker): its slots, then the
 * number of them in use where the next slot would start. */
#define GTEX_CACHE_MAX 30
typedef struct GTexCache {
    /* 0x000 */ GTexCacheEntry entries[GTEX_CACHE_MAX];
    /* 0x168 */ s32 count;
} GTexCache;

typedef struct {
    const char *seq;
    f32 scale;
    s32 handle;
    void *resource;
    s32 artIdx;
    u8 flag;
    u8 pad[3];
    f32 field18;
} Fn80232230_Record;

/* One 0x1C-byte gArtSetRecords record: an inline-art escape sequence that a text
 * string inserts with a backslash token (see drawTextWithTransform). The picture
 * comes from an art set (+0xC, +0x10) or, when the entry names no art, from a
 * texture slot registered by the loader (+0x8, -1 in the art-set case). */
typedef struct {
    /* 0x00 */ const char *sequence;  /* escape sequence name matched after the token */
    /* 0x04 */ f32 scale;             /* scale of the picture and of the pen advance */
    /* 0x08 */ s32 drawHandle;        /* 0x1C-table draw handle, -1 with an art set */
    /* 0x0C */ void *artSet;          /* art set resource the picture is taken from */
    /* 0x10 */ s32 artIndex;          /* picture index inside that art set */
    /* 0x14 */ u8 unshaded;           /* 1 = keep the draw colour, 0 = brighten it */
    /* 0x15 */ u8 pad[3];
    /* 0x18 */ f32 extraWidth;        /* width added to the picture when advancing */
} ArtSetRecord;

struct Fn80232230_Entry;

struct Fn80232230_EntryVtable {
    void *slot0;
    void *slot1;
    const char *(*getName)(void *);
    s32 (*hasKey)(void *, const char *);
    void *slot4;
    const char *(*getString)(void *, const char *);
    void *slot6;
    s32 (*getInt)(void *, const char *);
    void *slot8;
    void *slot9;
    f32 (*getFloat)(void *, const char *, f32);
    void *slot11;
    u8 (*getByte)(void *, const char *, s32);
};

struct Fn80232230_Entry {
    struct Fn80232230_EntryVtable *vtable;
};

struct Fn80232230_ListVtable {
    void *slot0;
    void *slot1;
    void *slot2;
    struct Fn80232230_Entry *(*getEntry)(void *, s32);
};

struct Fn80232230_List {
    struct Fn80232230_ListVtable *vtable;
};
extern f32 lbl_80563680;
extern f32 f32OneAlt;
extern f32 lbl_80563688;
extern f32 lbl_8056368C;
extern const f64 lbl_80563698;
extern f32 fn_8023400C(s32);
extern void drawPictureScaled(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 beginDrawListPass(s32);
extern void DrawList_RestoreNormalMode(void);
extern void updateDrawListActiveFlag(s32, s32, f32, f32, f32, f32, f32);
extern void DrawList_endMeshPass(void);
static inline void transform_vec_values(const f32 *matrix, const f32 *src, f32 *dst, f32 x, f32 y, f32 z) {
    if (src == dst) {
        f32 xy3 = y * matrix[3];
        f32 xx0 = x * matrix[0];
        f32 xx1 = x * matrix[1];
        f32 yy4 = y * matrix[4];
        f32 xx2 = x * matrix[2];
        f32 yy5 = y * matrix[5];
        f32 q0 = z * matrix[6];
        f32 q1 = z * matrix[7];
        f32 q2 = z * matrix[8];
        f32 outX = (xx0 + xy3) + q0;
        f32 outY = (xx1 + yy4) + q1;
        f32 outZ = (xx2 + yy5) + q2;
        dst[0] = outX;
        dst[1] = outY;
        dst[2] = outZ;
    } else {
        dst[0] = y * matrix[3] + x * matrix[0] + z * matrix[6];
        dst[1] = y * matrix[4] + x * matrix[1] + z * matrix[7];
        dst[2] = y * matrix[5] + x * matrix[2] + z * matrix[8];
    }
    dst[0] += matrix[9];
    dst[1] += matrix[10];
    dst[2] += matrix[11];
}
#define transform_vec(matrix, src, dst) transform_vec_values(matrix, src, dst, (src)[0], (src)[1], (src)[2])
static inline void transform_vec_real(const f32 *m, const f32 *src, f32 *dst) {
    if (src == dst) {
        f32 t0 = src[1] * m[3] + src[0] * m[0];
        f32 t1 = src[0] * m[1] + src[1] * m[4];
        f32 t2 = src[0] * m[2] + src[1] * m[5];
        f32 nx = src[2] * m[6] + t0;
        f32 ny = src[2] * m[7] + t1;
        f32 nz = src[2] * m[8] + t2;
        dst[0] = nx;
        dst[1] = ny;
        dst[2] = nz;
    } else {
        dst[0] = src[2] * m[6] + (src[1] * m[3] + src[0] * m[0]);
        dst[1] = src[2] * m[7] + (src[1] * m[4] + src[0] * m[1]);
        dst[2] = src[2] * m[8] + (src[1] * m[5] + src[0] * m[2]);
    }
    dst[0] += m[9];
    dst[1] += m[10];
    dst[2] += m[11];
}
extern s32 releaseFontBlockUse(s32);
extern void Abend_Log(const char *);
extern void Abend_Panic(const char *);
extern void *operatorNew(s32, const char *);
extern char fontNotFoundLogMsg[];
extern char gFontSystemDoubleInitMsg[];
extern char gFontTrackerAllocTag[];
extern s32 stricmp(const char *, const char *);
extern void *operatorNewArray(s32, const char *);
extern char *strcpy(char *, const char *);
extern char lbl_80340440[];
extern void releaseTextureRef(void *);
extern void releaseResource(void *);
extern void freeNewArrayBlock(void *);
extern void *fontTemplateWord;
extern s32 lbl_8055F058;
extern s32 textQueueBase;
extern char lbl_80340614[];
extern void releaseFontBlock(s32);
extern u32 strlen(const char *);
static inline s32 fn_80231AF0_escape(char *text, f32 w, f32 *adv) {
    Fn80231AF0_Table *table = (Fn80231AF0_Table *)gArtSetRecords;
    s32 i;
    *adv = w;
    if (*text == '\\') {
        for (i = 0; i < table->count; i++) {
            Fn80231AF0_Entry *e;
            const char *name = table->entries[i].name;
            if (strcollThunk(text + 1, name, strlen(name)) == 0) {
                e = &table->entries[i];
                if (e->unkC != 0) {
                    f32 r = w / getPictureHeight(e->unkC, e->unk10);
                    *adv = e->scale * (r * getPictureWidth(e->unkC, e->unk10)) + e->scale * (e->unk18 * r);
                } else {
                    *adv = w * e->scale;
                }
                return strlen(table->entries[i].name) + 1;
            }
        }
    }
    return 0;
}
static inline s32 fn_80231D84_addEscape(f32 *adv, char *text, f32 x, f32 y, f32 z, f32 w, f32 half) {
    s32 i;
    s32 flag;
    *adv = w;
    flag = gCurrentDrawColor;
    if (*text == '\\') {
        for (i = 0; i < ((Fn80231AF0_Table *)gArtSetRecords)->count; i++) {
            Fn80231AF0_Entry *e = &((Fn80231AF0_Table *)gArtSetRecords)->entries[i];
            if (strcollThunk(text + 1, e->name, strlen(e->name)) == 0) {
                Fn80231D84_Rec *r;
                f32 extra = lbl_8056368C;
                r = &((Fn80231D84_Table *)gPictureDrawQueue)->recs[((Fn80231D84_Table *)gPictureDrawQueue)->count++];
                r->idx = i;
                if (e->unkC != 0) {
                    f32 q = w / getPictureHeight(e->unkC, e->unk10);
                    r->w = w * e->scale;
                    r->w2 = q * e->scale * getPictureWidth(e->unkC, e->unk10);
                    extra = e->scale * (e->unk18 * q);
                } else {
                    r->w2 = w * e->scale;
                    r->w = w * e->scale;
                }
                r->x = x;
                r->y = y + w + half * (r->w - w);
                r->z = z;
                r->flag = flag;
                if (adv != 0) {
                    *adv = r->w2 + extra;
                }
                return strlen(e->name) + 1;
            }
        }
    }
    return 0;
}
/* State save/restore hook used by the game-mode dispatcher (dispatchActiveGameState):
 * called with 0 to snapshot state, then with that value to restore it. This
 * build has no state to preserve, so it always reports 0. */
/* State save/restore hook for the game-mode dispatcher: no state to preserve in this build, so it always reports 0. */ s32 saveOrRestoreGameState(s32 snapshot) {
    return 0;
}

#pragma push
#pragma scheduling invalid_target
/* findFontBlockIndex - look up a font/texture block by case-insensitive name in the gTexBlockCache slot table; return its index, or -1 if not found. */
s32 findFontBlockIndex(const char *name) {
    s32 offset = 0;
    s32 i = 0;
    while (i < *(s32 *)(gTexBlockCache + 0x168)) {
        if (stricmp((const char *)(*(void **)(gTexBlockCache + offset + 4)), name) == 0) {
            return i;
        }
        offset += 0xC;
        i++;
    }
    return -1;
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* File a freshly loaded 'GETX' font block in the gText block cache: append a
 * slot for it and file it under a new 0x40-byte copy of the file name it was
 * loaded from, with a use count of 1 (releaseFontBlockUse takes it back again). */
/* File a freshly loaded 'GETX' font block in the gText block cache: append a slot and file it under a new 0x40-byte copy of the file name, with a use count of 1 (releaseFontBlockUse takes it back again). */ void addFontBlockToCache(GTexBlock *block, const char *name) {
    u8 *base;
    s32 count;
    s32 offset;
    GTexCacheEntry *entry;

    base = gTexBlockCache;
    count = ((GTexCache *)base)->count;
    offset = count * sizeof(GTexCacheEntry);
    ((GTexCache *)base)->count = count + 1;
    entry = (GTexCacheEntry *)(base + offset);
    *(GTexBlock **)(base + offset) = block; /* the new slot, addressed off the table */
    entry->useCount = 1;
    entry->name = operatorNewArray(GTEX_NAME_LEN, gTexFontNameTag);
    strcpy(entry->name, name);
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
s32 releaseFontBlockUse(s32 index) {
    s32 offset = index * 0xC;
    GTexCacheEntry *entry = (GTexCacheEntry *)(gTexBlockCache + offset);
    u8 *base;
    s32 last;
    s32 lastOffset;

    /* gText cache: drop one use of a font block. When its use count runs out,
     * release the texture resource, block and name, then remove the slot by
     * moving the last one into its place and shortening the table. */
    if ((entry->useCount -= 1) < 1) {
        releaseTextureRef(*(void **)entry->block);
        releaseResource((void *)entry->block);
        freeNewArrayBlock((void *)entry->name);
        base = gTexBlockCache;
        last = *(s32 *)(base + 0x168) - 1;
        lastOffset = last * 0xC;
        *(s32 *)(base + 0x168) = last;
        *(s32 *)(base + offset) = *(s32 *)(base + lastOffset);
        *(s32 *)(base + offset + 4) = *(s32 *)(base + lastOffset + 4);
        *(s32 *)(base + offset + 8) = *(s32 *)(base + lastOffset + 8);
        return 1;
    }
    return 0;
}
#pragma scheduling invalid_target
/* Finds the texture/font block in the global texture block table by pointer and releases it (decrements its refcount), logging a warning if not found. */
/* Finds the texture/font block in the global texture block table by pointer and releases it (decrements its refcount), logging a warning if not found. */ s32 releaseFontBlockByPointer(void *block) {
    u8 *entry = gTexBlockCache;
    s32 index = 0;
    s32 count = *(s32 *)(gTexBlockCache + 0x168);
    while (index < count) {
        if (*(void **)entry == block) return releaseFontBlockUse(index);
        entry += 0xC;
        index++;
    }
    ((void (*)(const char *, ...))Abend_Log)(fontNotFoundLogMsg, block);
    return 0;
}
#pragma scheduling on
/* No-op debug hook called on a text color before drawing; leaves it unchanged. */ void debugHookTextColor(s32 *color) {
    /* Empty debug hook: receives an in/out value (e.g. text color or spacing) but leaves it unchanged. */
}
#pragma dont_inline off

/* Derive the outline-pass text color: merge primary's low byte into fontTemplateWord, keep its other bytes */ s32 deriveOutlineTextColor(s32 primary) {
    /* Derives the secondary (outline-pass) text color/font-set value by merging bits of
       `primary` with the persistent template word held in fontTemplateWord. */
    u32 baseWord = (u32)fontTemplateWord;
    u32 merged = __rlwinm(baseWord, 0, 8, 15);
    merged = __rlwimi(merged, primary, 0, 0, 7);
    return merged | (baseWord & 0xFFFF);
}

extern s32 sprintf(char *, const char *, ...);
extern s32 isResourceRegistered(const char *);
extern s32 loadFontTexture(const char *);
extern char lbl_8055B9A0;
#pragma push
#pragma scheduling invalid_target
s32 loadOutlineFontTexture(s32 fontName) {
    /* Build "_ol_<name>" and, if that file exists, load/return its outline texture block. */
#define kOutlineNameFmt lbl_8055B9A0 /* "_ol_%s" */
    char outlineName[0x18];
    sprintf(outlineName, &kOutlineNameFmt, fontName);
    if (isResourceRegistered(outlineName) != 0) return loadFontTexture(outlineName);
    return 0;
#undef kOutlineNameFmt
}
#pragma pop

f32 outX, outY, outZ;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma small_data off
#pragma scheduling invalid_target
void fn_80231780(void *arg0) {
    f32 f25, f26, f27, f28, f29, f30, f31;
    f32 pos[3];
    u8 *record;
    s32 color;
    s32 offset;
    s32 i;
    u8 *object;
    

    f31 = lbl_80563680;
    f30 = f32OneAlt;
    f29 = lbl_80563688;
    i = 0;
    offset = 0;
    goto loop_test;

loop_body:
    record = *(u8 **)&gPictureDrawQueue[0] + offset;
    color = *(s32 *)record;
    object = *(u8 **)gArtSetRecords + color * 0x1C;

    if (object[0x14] != 0)
        color = *(s32 *)(record + 0x18);
    else
        color = applyGlobalBrightness((*(s32 *)(record + 0x18) & 0xFF000000) | 0x00FFFFFF);

    if (*(s32 *)(object + 0x0C) != 0) {
        f32 z = *(f32 *)(record + 0x0C);
        f32 y = *(f32 *)(record + 8);
        f32 x = *(f32 *)(record + 4);
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
        if (arg0 != 0) {
            transform_vec_real((const f32 *)arg0, pos, pos);
        }
        {
            f32 rate = *(f32 *)((u8 *)getCurrentUIContext() + 0x38);
            f32 ratio;
            rate = (rate > f31) ? rate : f31;
            ratio = f30 / rate;
            drawPictureScaled(*(s32 *)(object + 0x0C), *(s32 *)(object + 0x10), color,
                        pos[0] - f29 * (ratio * *(f32 *)(record + 0x14) - *(f32 *)(record + 0x14)),
                        pos[1] + f29 * (ratio * *(f32 *)(record + 0x10) - *(f32 *)(record + 0x10)),
                        pos[2], ratio * *(f32 *)(record + 0x14), ratio * *(f32 *)(record + 0x10));
        }
    } else {
        if (arg0 != 0)
            DrawList_beginMode2Draw(*(s32 *)(*(u8 **)gArtSetRecords + *(s32 *)record * 0x1C + 8), (s32)arg0);
        else
            DrawList_beginMode2Draw(*(s32 *)(*(u8 **)gArtSetRecords + *(s32 *)record * 0x1C + 8), getCurrentUIContext());
        beginDrawListPass(4);
        f25 = *(f32 *)(record + 4);
        f26 = *(f32 *)(record + 8);
        f27 = f25 + *(f32 *)(record + 0x14);
        f28 = f26 - *(f32 *)(record + 0x10);
        updateDrawListActiveFlag(color, 0, f25, f26, *(f32 *)(record + 0x0C), lbl_8056368C, lbl_8056368C);
        updateDrawListActiveFlag(color, 0, f27, f26, *(f32 *)(record + 0x0C), f32OneAlt, lbl_8056368C);
        updateDrawListActiveFlag(color, 1, f25, f28, *(f32 *)(record + 0x0C), lbl_8056368C, f32OneAlt);
        updateDrawListActiveFlag(color, 1, f27, f28, *(f32 *)(record + 0x0C), f32OneAlt, f32OneAlt);
        DrawList_endMeshPass();
        DrawList_RestoreNormalMode();
    }
    offset += 0x1C;
    i += 1;

loop_test:
    if (i < gPictureDrawQueue[1]) goto loop_body;
    gPictureDrawQueue[1] = 0;
}
#pragma pop

#pragma scheduling invalid_target
/* Clears the pending picture draw queue: resets its record count to zero. */ void clearPictureDrawQueue(void) {
    /* Clear the pending-record queue by resetting its entry count to zero. */
    gPictureDrawQueue[1] = 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void drawTextWithTransform(char *text, void *ctx, f32 x, f32 y, f32 z, f32 w, f32 sx, f32 sy, f32 sp) {
    register char *curText;
    f32 spC;
    f32 sp8;
    f32 half;
    curText = text;
    strlen(curText);
    half = lbl_80563690;
    while (*curText != 0) {
        int ch = *(u8 *)curText;
        f64 adv = w;
        s32 skip;
        u16 code;
        char *next;
        u8 c;
        register s32 off;

        if (ch == '\\') {
            s32 eo;
            s32 i;
            i = 0;
            eo = 0;
            while (i < ((Fn80231AF0_Table *)gArtSetRecords)->count) {
                Fn80231AF0_Entry *e;
                const char *name = *(const char **)((u8 *)((Fn80231AF0_Table *)gArtSetRecords)->entries + eo);
                if (strcollThunk(curText + 1, name, strlen(name)) == 0) {
                    e = &((Fn80231AF0_Table *)gArtSetRecords)->entries[i];
                    if (e->unkC != 0) {
                        f32 r = w / getPictureHeight(e->unkC, e->unk10);
                        f32 t = r * getPictureWidth(e->unkC, e->unk10);
                        adv = e->scale * t + e->scale * (e->unk18 * r);
                    } else {
                        adv = w * e->scale;
                    }
                    skip = strlen(*(const char **)((u8 *)((Fn80231AF0_Table *)gArtSetRecords)->entries + (u32)i * 0x1C)) + 1;
                    goto have;
                }
                eo += 0x1C;
                i++;
            }
        }
        skip = 0;
have:
        if (skip > 0) {
            curText += skip;
            x += (f32)adv;
            continue;
        }
        c = *(u8 *)curText;
        if ((c & 0xF0) == 0xE0) {
            next = curText + 3;
            code = ((c & 0xF) << 12) | ((((u8 *)curText)[1] & 0x3F) << 6) | (((u8 *)curText)[2] & 0x3F);
        } else if ((c & 0xE0) == 0xC0) {
            next = curText + 2;
            code = ((u8 *)curText)[1] & ~0xC0;
            code |= (c & 0x1F) << 6;
        } else {
            code = c & 0x7F;
            next = curText + 1;
        }
        off = code * 0x1C;
        curText += next - curText;
        x += sy * (sx * *(f32 *)((u8 *)((Fn80231AF0_Ctx *)ctx)->glyphs + off));
        if (lbl_8055F074) {
            ((void (*)(f32 *, f32 *, f32, f32))gTextCoordTransformHook)(&spC, &sp8, x - half, half + y);
            spC += half;
            sp8 -= half;
        } else {
            ((void (*)(f32 *, f32 *, f32, f32))gTextCoordTransformHook)(&spC, &sp8, x, y);
        }
        renderGlyphQuad(ctx, code, spC, sp8 + w, spC + sx * *(f32 *)((u8 *)((Fn80231AF0_Ctx *)ctx)->glyphs + off + 4), sp8, z);
        x += sx * *(f32 *)((u8 *)((Fn80231AF0_Ctx *)ctx)->glyphs + off + 4);
        x += sp + sy * (sx * *(f32 *)((u8 *)((Fn80231AF0_Ctx *)ctx)->glyphs + off + 8));
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling 603
void drawTextPlain(char *text, void *ctx, f32 x, f32 y, f32 z, f32 w, f32 sx, f32 sy, f32 sp) {
    f32 adv;
    f32 half;
    strlen(text);
    half = lbl_80563688;
    while (*text != 0) {
        s32 skip;
        u32 code;
        u8 c;
        char *next;
        int off;
        u8 *g;

        skip = fn_80231D84_addEscape(&adv, text, x, y, z, w, half);
        if (skip > 0) {
            text += skip;
            x += adv;
            continue;
        }
        c = *(u8 *)text;
        if ((c & 0xF0) == 0xE0) {
            code = ((c & 0xF) << 12) | ((((u8 *)text)[1] & 0x3F) << 6) | (((u8 *)text)[2] & 0x3F);
            next = text + 3;
        } else if ((c & 0xE0) == 0xC0) {
            code = ((c & 0x1F) << 6) | (((u8 *)text)[1] & ~0xC0);
            next = text + 2;
        } else {
            code = c & 0x7F;
            next = text + 1;
        }
        code = (u16)code;
        off = code * 0x1C;
        text += next - text;
        g = (u8 *)((Fn80231AF0_Ctx *)ctx)->glyphs;
        x += sy * (sx * *(f32 *)(g + off));
        renderGlyphQuad(ctx, code, x, y + w, x + sx * *(f32 *)(g + off + 4), y, z);
        g = (u8 *)((Fn80231AF0_Ctx *)ctx)->glyphs + off;
        x += sx * *(f32 *)(g + 4);
        x += sp + sy * (sx * *(f32 *)(g + 8));
    }
}
#pragma pop

#pragma pop
/* Consume a leading marker byte (value 1) from the text stream, if present, so the
 * layout/queue code sees the real first character. */
void skipLeadingTextMarker(u8 **textPtr) {
    u8 *text = *textPtr;
    if (*text == 1) *textPtr = text + 1;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
extern void applyTextAlignmentOffset(u8 *, u8 *, f32 *, f32 *, s32, f32, f32);
extern void beginTextDrawWithColor(s32 *, s32);
extern void beginTextDrawWithColorEx(s32 *, s32, s32);
extern void endTextDrawPass(void);
extern void drawGlyphQuad(void *, s32, f32, f32, f32, f32, f32, f32);
#pragma opt_peephole off
void drawTextLineCore(u8 *textBytes, s32 fontId, s32 color, s32 alignFlags, s32 drawFlags, f32 x, f32 y, f32 scale, f32 z, f32 alpha, f32 extraSpacing)
{
    /* Draw one line of text: skip the leading marker byte, apply the TEXT_ALIGN_*
     * alignment offset to the pen point, then run the line-layout callback
     * (gTextRenderFunc) once per pass — the main pass with the font itself, plus a
     * second outline pass with the merged color (deriveOutlineTextColor) and the font's
     * secondary font set (font[8]) when it has one. After each pass, draw the
     * queued picture records (fn_80231780) or clear them (outline pass). */
    s32 textColor;
    f32 penY;
    f32 penX;
    s32 textPtr;
    f32 scaledHeight;
    f32 rate;
    f32 tmpRate;
    s32 passCount;
    s32 isOutlinePass;
    u8 *targetFont;
    s32 drawColor;
    textPtr = (s32) textBytes;
    penX = x;
    penY = y;
    textColor = color;
    /* Opaque-black lines expand glyph quads by half during the coordinate transform. */
    *(s8 *)&lbl_8055F074 = color == 0xFF000000;
    ((void (*)(u8 **, u8 **)) skipLeadingTextMarker)((u8 **) (&textPtr), (u8 **) (&textColor));
    passCount = 1;
    if ((*((u32 *) (((u8 *) fontId) + 8))) != 0)
    {
        passCount = 2;
    }
    rate = *((f32 *) (((u8 *) getCurrentUIContext()) + 0x38));
    tmpRate = ((f32) ((u8 *) fontId)[4]) * scale;
    scaledHeight = tmpRate * rate;
    applyTextAlignmentOffset((u8 *) textPtr, (u8 *) fontId, &penX, &penY, alignFlags, scale, alpha);
    while (passCount > 0)
    {
        drawColor = textColor;
        isOutlinePass = passCount == 2;
        targetFont = (u8 *) fontId;
        if (isOutlinePass != 0)
        {
            targetFont = *((u8 **) (((u8 *) fontId) + 8));
            drawColor = deriveOutlineTextColor(drawColor);
        }
        if (drawFlags != 0)
        {
            beginTextDrawWithColorEx((s32 *) targetFont, drawFlags, drawColor);
        }
        else
        {
            beginTextDrawWithColor((s32 *) targetFont, drawColor);
        }
        rate = *((f32 *) (((u8 *) getCurrentUIContext()) + 0x38));
        {
            f32 rateProduct = scale * rate;
            ((void (*)(u8 *, u8 *, f32, f32, f32, f32, f32, f32, f32)) gTextRenderFunc)((u8 *) textPtr, targetFont, penX, penY, z, scaledHeight, rateProduct, alpha, extraSpacing);
        }
        endTextDrawPass();
        if (isOutlinePass != 0)
        {
            clearPictureDrawQueue();
        }
        else
        {
            fn_80231780((void *) drawFlags);
        }
        passCount -= 1;
    }
}

/* Allocate and clear the 0x16C-byte gText font-tracker cache (gTexBlockCache); panic with the double-init message if one is already allocated. */ void initTextFontTracker(void) {
    /* (Re)initialize the gText font-tracker cache: warn if a cache is already
       allocated, allocate a fresh 0x16C-byte tracker tagged "gtext:fontTracker",
       and clear it. (gTexBlockCache = cache, gFontSystemDoubleInitMsg = double-init message,
       gFontTrackerAllocTag = allocation tag; Abend_Panic reports and aborts.) */
    if (gTexBlockCache != 0) ((void (*)(const char *, ...))Abend_Panic)(gFontSystemDoubleInitMsg);
    gTexBlockCache = operatorNew(0x16C, gFontTrackerAllocTag);
    memset(gTexBlockCache, 0, 0x16C);
}

#pragma cplusplus on
/* Rebuilds gArtSetRecords from the gText value file: clears the record count, then
 * appends one 0x1C-byte record per "esc_seq" entry (sequence name, art set picture
 * or registered texture, scale, unshaded flag, extra width). Called from menu init. */
extern "C" void loadArtSetRecords(void) {
    struct EntryIface {
        virtual const char *getName();
        virtual s32 hasKey(const char *);
        virtual void v10();
        virtual const char *getString(const char *);
        virtual void v18();
        virtual s32 getInt(const char *);
        virtual void v20();
        virtual void v24();
        virtual f32 getFloat(const char *, f32);
        virtual void v2C();
        virtual u8 getByte(const char *, s32);
    };
    struct ListIface {
        virtual void v08();
        virtual EntryIface *getEntry(s32);
    };

    char *messageStrings;
    ArtSetRecord *artRecord;
    ListIface *entryList;
    EntryIface *valueEntry;
    int entryIndex;
    f32 defaultExtraWidth;

    *(s32 *)(gArtSetRecords + 4) = 0;
    messageStrings = lbl_80340440;
    entryList = (ListIface *)getQuietValueFile(messageStrings + GTEX_ART_SET_FILE);
    if (entryList != NULL) {
        defaultExtraWidth = lbl_8056368C;
        for (entryIndex = 0; (valueEntry = entryList->getEntry(entryIndex)) != NULL; entryIndex++) {
            if (stricmp(valueEntry->getName(), sArtSetEntryName) == 0) {
                artRecord = &((ArtSetRecord *)(*(u8 **)gArtSetRecords))[(*(s32 *)(gArtSetRecords + 4))++];
                artRecord->sequence = valueEntry->getString(sArtSetKeySequence);
                if (valueEntry->hasKey(sArtSetKeyArtName) != 0 &&
                    valueEntry->hasKey(sArtSetKeyArtIndex) != 0) {
                    artRecord->artSet = ArtSetGet(valueEntry->getString(sArtSetKeyArtName));
                    artRecord->artIndex = valueEntry->getInt(sArtSetKeyArtIndex);
                    artRecord->extraWidth = valueEntry->getFloat(messageStrings + GTEX_ART_SET_KEY_WIDTH, 0.0f);
                    artRecord->drawHandle = -1;
                } else {
                    artRecord->artSet = 0;
                    artRecord->artIndex = 0;
                    artRecord->extraWidth = defaultExtraWidth;
                    artRecord->drawHandle = (s32)RegisterTextureByName(valueEntry->getString(sArtSetKeyTexture), 0);
                }
                artRecord->scale = valueEntry->getFloat(sArtSetKeyScale, f32OneAlt);
                artRecord->unshaded = valueEntry->getByte(messageStrings + GTEX_ART_SET_KEY_UNSHADED, 0);
            }
        }
        releaseValueFile(entryList);
    }
}
#pragma cplusplus reset
extern void releaseArtSet(void);
#pragma push
#pragma scheduling invalid_target
void shutdownArtSetRecords(void) {
    s32 offset = 0;
    s32 i = 0;

    /* Release every active gArtSetRecords record's art set and texture handle,
     * then clear the count. Each 0x1C-byte record stores a texture handle at
     * +8 (-1 when the entry uses an art set instead) and an art set resource
     * at +0xC. */
    while (i < *(s32 *)(gArtSetRecords + 4)) {
        void *resource = *(void **)(*(u8 **)gArtSetRecords + offset + 0xC);
        if (resource != 0) {
            ((void (*)(void *))releaseArtSet)(resource);
        }
        if (*(s32 *)(*(u8 **)gArtSetRecords + offset + 8) != -1) {
            releaseTextureRef(*(void **)(*(u8 **)gArtSetRecords + offset + 8));
        }
        offset += 0x1C;
        i++;
    }
    *(s32 *)(gArtSetRecords + 4) = 0;
}


extern char gTexMsgFontGone[];
extern void freeTextureSlot(s32 resourceIndex);
extern void freeRingAllocObject(); /* alias for fn_80128668, see above */
/* Frees every still-cached font block at shutdown, logging each by name. */ void freeFontCache(void) {
    s32 entryOffset = 0;
    s32 entryCount = 0;

    /* gText shutdown: every font block still in the cache at this point was
     * never let go by the code that loaded it, so each is reported by name
     * before its texture resource, the block and its name copy are freed. */
    while (entryCount < ((GTexCache *)gTexBlockCache)->count) {
        u8 *entry = gTexBlockCache + entryOffset;
        ((void (*)(const char *, ...))Abend_Log)(gTexMsgFontGone, ((GTexCacheEntry *)entry)->name);
        freeTextureSlot(((GTexCacheEntry *)entry)->block->resourceIndex);
        releaseResource(((GTexCacheEntry *)entry)->block);
        freeNewArrayBlock(((GTexCacheEntry *)entry)->name);
        entryOffset += 0xC;
        entryCount++;
    }
    freeRingAllocObject(gTexBlockCache); /* free the cache table itself */
    gTexBlockCache = 0;
}

#pragma pop
extern void *getResourceData(const char *, s32, u32 *, s32 *, u8 *, u8 *);
extern void gameStrcat(char *, const char *);
extern s32 RegisterTextureWithResource(char *, s32);
extern u32 lbl_8055B9D4;

#pragma push
#pragma small_data on
/* Load a 'GETX' font texture block by archive file name: reuse or refresh a cached block, byte-swap a newly loaded one, register its texture with a "<name>.tex" resource, and add it to the cache. */ s32 loadFontTexture(const char *name) {
    /* gText: load a font texture by archive file name (e.g. "bigtext.gtx").
     * Returns the loaded 'GETX' block, or 0.  A name already in the cache table
     * only has its use count bumped and its "_ol_<name>" variant refreshed; a
     * new block is byte-swapped when the archive read it in the other byte
     * order, registered as a "<name>.tex" texture resource and appended to the
     * cache table. */
    register char *stringBase = gTexMessages;
    s32 index;
    s32 offset;
    u8 *data;         /* the cache slot while it is looked up, the block afterwards */
    u8 *record;
    u8 *recordWords;
    s32 swapWide;
    u8 swapByte2;
    s32 dataSize;     /* block size from the archive manager, unused here */
    u32 version;      /* block format version, expected to be 8 */
    u8 firstLoad;     /* the archive manager allocated the block just now */
    u8 swap;          /* the block's bytes are in the other order */
    void *rawBlock;
    struct { char name[0xC]; s32 pad; } nameBuffer;
    s32 i;
    u8 swapByte;
    u32 value;        /* the slot's use count, then the "_ol_" block it points at */

    index = findFontBlockIndex(name);
    if (index >= 0) {
        /* Already loaded: bump the slot's use count and refresh its outline variant. */
        offset = index * 0xC;
        data = gTexBlockCache + offset;
        value = *(u32 *)(data + 8);
        *(u32 *)(data + 8) = value + 1;
        value = (u32)loadOutlineFontTexture((s32)name);
        *(u32 *)((u8 *)*(u32 *)data + 8) = value;
        return *(s32 *)data;
    }

    firstLoad = 0;
    swap = 0;
    dataSize = 0;
    rawBlock = getResourceData(name, GETX_FOURCC, &version, &dataSize, &firstLoad, &swap);
    data = (u8 *)rawBlock;
    if (rawBlock != 0) {
        if (version != 8) {
            ((void (*)(const char *, ...))Abend_Panic)(stringBase + GTEX_MSG_BAD_VERSION, name, version);
        }
        if (firstLoad == 0) {
            ((void (*)(const char *, ...))Abend_Panic)(stringBase + GTEX_MSG_NULL_FONT, name);
        }
    } else {
        ((void (*)(const char *, ...))Abend_Log)(stringBase + GTEX_MSG_NO_BLOCK, name);
        return 0;
    }

    if (swap != 0) {
        /* Flip the header's 32-bit fields... */
        swapByte = data[0xC]; data[0xC] = data[0xD]; data[0xD] = swapByte;
        swapByte = data[0x14]; data[0x14] = data[0x17]; data[0x17] = swapByte;
        swapByte = data[0x15]; data[0x15] = data[0x16]; data[0x16] = swapByte;
        swapByte = data[0x10]; data[0x10] = data[0x13]; data[0x13] = swapByte;
        swapByte = data[0x11]; data[0x11] = data[0x12]; data[0x12] = swapByte;
        swapByte = data[0x18]; data[0x18] = data[0x1B]; data[0x1B] = swapByte;
        swapByte = data[0x19]; data[0x19] = data[0x1A]; data[0x1A] = swapByte;
        /* ...then turn the two sub-block offsets into pointers. */
        ((GTexBlock *)data)->records += (u32)data;
        ((GTexBlock *)data)->texture += (u32)data;

        /* Every record is 0x1C bytes of seven 32-bit words; the last three words
         * are re-read from the record's start, so they swap in their own step. */
        i = 0;
        offset = 0;
        for (; i < ((GTexBlock *)data)->recordCount; i++, offset += 0x1C) {
            record = (u8 *)((GTexBlock *)data)->records + offset;
            swapByte = record[0xC]; record[0xC] = record[0xF]; record[0xF] = swapByte;
            swapByte = record[0xD]; record[0xD] = record[0xE]; record[0xE] = swapByte;
            swapByte = record[0x10]; record[0x10] = record[0x13]; record[0x13] = swapByte;
            swapByte = record[0x11]; record[0x11] = record[0x12]; record[0x12] = swapByte;
            swapByte = record[0x14]; record[0x14] = record[0x17]; record[0x17] = swapByte;
            swapByte = record[0x15]; record[0x15] = record[0x16]; record[0x16] = swapByte;
            swapByte = record[0x18]; record[0x18] = record[0x1B]; record[0x1B] = swapByte;
            swapByte = record[0x19]; record[0x19] = record[0x1A]; record[0x1A] = swapByte;

            recordWords = (u8 *)((GTexBlock *)data)->records + offset;
            swapWide = recordWords[0]; recordWords[0] = recordWords[3]; recordWords[3] = (u8)swapWide;
            swapByte2 = recordWords[1]; recordWords[1] = recordWords[2]; recordWords[2] = swapByte2;

            recordWords = (u8 *)((GTexBlock *)data)->records + offset;
            swapByte2 = recordWords[8]; recordWords[8] = recordWords[0xB]; recordWords[0xB] = swapByte2;
            swapByte2 = recordWords[9]; recordWords[9] = recordWords[0xA]; recordWords[0xA] = swapByte2;

            recordWords = (u8 *)((GTexBlock *)data)->records + offset;
            swapByte2 = recordWords[4]; recordWords[4] = recordWords[7]; recordWords[7] = swapByte2;
            swapByte2 = recordWords[5]; recordWords[5] = recordWords[6]; recordWords[6] = swapByte2;
        }
    }

    /* The texture resource is named after the first 11 characters of the file name. */
    strncpy(nameBuffer.name, name, 0xB);
    nameBuffer.name[0xB] = 0;
    gameStrcat(nameBuffer.name, (const char *)&gTexExtension);
    if (strlen(nameBuffer.name) > 0x10) {
        ((void (*)(const char *, ...))Abend_Panic)(stringBase + GTEX_MSG_NAME_TOO_LONG, nameBuffer.name, 0x10, strlen(nameBuffer.name));
    }
    index = RegisterTextureWithResource(nameBuffer.name, ((GTexBlock *)data)->texture);
    if (index == -1) {
        ((void (*)(const char *, ...))Abend_Log)(stringBase + GTEX_MSG_NO_RESOURCE);
        return 0;
    }
    ((GTexBlock *)data)->resourceIndex = index;
    ((GTexBlock *)data)->outline = (GTexBlock *)loadOutlineFontTexture((s32)name);
    addFontBlockToCache((GTexBlock *)data, name);
    return (s32)data;
}

#pragma dont_inline on
/* Give a loaded 'GETX' font block back to the gText block cache: first the
 * outline variant linked at +8, dropping that link once the cache has really
 * released it, then the block itself (releaseFontBlockByPointer releases one block and
 * answers 0 when it is not filed in the cache). */
void releaseFontBlock(s32 blockAddress) {
    GTexBlock *block = (GTexBlock *)blockAddress;
    GTexBlock *outline = block->outline;
    if (outline != 0 && releaseFontBlockByPointer(outline) != 0) {
        block->outline = 0;
    }
    releaseFontBlockByPointer(block);
}
#pragma dont_inline off

#pragma pop
/* Set the persistent font/outline template word that deriveOutlineTextColor merges the primary text style into. */
/* Set the persistent font/outline template word that deriveOutlineTextColor merges the primary text style into. */ void setFontTemplateWord(void* word) {
    fontTemplateWord = word;
}

/* Restore fontTemplateWord to the saved default (savedFontTemplateWord, zero at boot): the base word that deriveOutlineTextColor folds primary styling into. */
void resetFontTemplateWord(void) {
    fontTemplateWord = (void *)savedFontTemplateWord;
}

f32 getTextWidth(s32 font, char *text, f32 extra) {
    f32 height;
    f32 width;
    f64 escapeWidth;
    f32 escapeScale;
    register s32 index;
    register u8 *recordCount;
    s32 tokenIndex;
    s32 tokenOffset;
    u8 *character;
    const char *token;
    register u8 *next;
    register u8 *entry;
    register u8 *glyphs;
    register u8 *glyph;
    s32 consumed;
    register u16 codepoint;
    u8 first;

    if (text == NULL) {
        return 0.0f;
    }

    width = 0.0f;
    index = 0;
    height = width;
    strlen(text);
    recordCount = (u8 *)(&((s32 *)gArtSetRecords)[1]);
    goto char_test;

char_body:
    escapeWidth = (f32)*(u8 *)(font + 4);
    escapeScale = (f32)*(u8 *)(font + 4);

    if ((s8)*(volatile u8 *)(text + index) == '\\') {
        character = (u8 *)text + index + 1;
        for (tokenIndex = 0, tokenOffset = 0; tokenIndex < *(s32 *)recordCount; tokenOffset += 0x1C, tokenIndex++) {
            token = *(const char **)(*(u8 **)gArtSetRecords + tokenOffset);
            if (strcollThunk((const char *)character, token, strlen(token)) == 0) {
                entry = *(u8 **)gArtSetRecords + (u32)tokenIndex * 0x1C;
                if (*(s32 *)(entry + 0xC) != 0) {
                    f32 t;
                    escapeScale /= getPictureHeight(*(s32 *)(entry + 0xC), *(s32 *)(entry + 0x10));
                    t = escapeScale * getPictureWidth(*(s32 *)(entry + 0xC), *(s32 *)(entry + 0x10));
                    escapeWidth = *(f32 *)(entry + 4) * t
                                + *(f32 *)(entry + 4) * (*(f32 *)(entry + 0x18) * escapeScale);
                } else {
                    escapeWidth = escapeScale * *(f32 *)(entry + 4);
                }
                consumed = strlen(*(const char **)(*(u8 **)gArtSetRecords + tokenIndex * 0x1C)) + 1;
                goto match;
            }
        }
    }
    consumed = 0;
match:
    if (consumed != 0) {
        index += consumed;
        width += (f32)escapeWidth;
        goto char_test;
    }

    first = text[index];
    character = (u8 *)text + index;
    if ((first & 0xF0) == 0xE0) {
        codepoint = ((first & 0x0F) << 12) | ((character[1] & 0x3F) << 6) | (character[2] & 0x3F);
        next = character + 3;
    } else if ((first & 0xE0) == 0xC0) {
        codepoint = ((first & 0x1F) << 6) | __rlwinm(character[1], 0, 26, 23);
        next = character + 2;
    } else {
        codepoint = first & 0x7F;
        next = character + 1;
    }

    glyphs = *(u8 **)(font + 0x10);
    glyph = glyphs + (u16)codepoint * 0x1C;
    index += next - character;
    width += *(f32 *)(glyph + 4);
    height += *(f32 *)glyph + *(f32 *)(glyph + 8);

char_test:
    if ((s8)*(volatile u8 *)(text + index) != 0) goto char_body;

    height *= extra;
    return (width + height) * *(f32 *)((u8 *)getCurrentUIContext() + 0x38);
}
/* Return a font's height byte (stored at offset 4), used as the glyph size for text layout and scaling. */
/* Return a font's height byte (stored at offset 4), used as the glyph size for text layout and scaling. */ u8 fontGlyphHeight(void *font) {
    return ((u8 *)font)[4];
}

/* Return a font's descent byte (offset +5): the distance from the baseline down to the
 * bottom of the glyph box, used for baseline alignment of text layout. */
u8 fontDescent(void *font) {
    return ((u8 *)font)[5];
}

// Selects the text-layout routine and coordinate-transform hook: with a transform
// callback set, text is rendered directly; otherwise layout records are built.
/* Store the glyph coord-transform hook; draw text directly with it when set, else use the plain renderer */ void setTextRenderHook(s32 coordTransform) {
    void *layoutFunc = (void *)drawTextWithTransform;
    gTextCoordTransformHook = coordTransform;
    if (coordTransform == 0) {
        layoutFunc = (void *)drawTextPlain;
    }
    gTextRenderFunc = layoutFunc;
}

#pragma push
#pragma processor 750
#pragma dont_inline on
void drawTextLine(char *text, s32 font, s32 color, s32 x, f32 y, f32 scaleX, f32 scaleY, f32 spacing, f32 alpha) {
    s32 adjustedColor = color;

    /* drawTextLineFlags with alignment flags 0 and 0.0f default extra spacing (lbl_8056368C):
     * let the debug hook adjust the color, then draw the line via drawTextLineCore
     * when the text is non-empty. */
    debugHookTextColor(&adjustedColor);
    if ((s8)*text != 0) {
        drawTextLineCore((u8 *)text, font, adjustedColor, x, 0, y, scaleX, scaleY, spacing, alpha, lbl_8056368C);
    }
}

#pragma push
#pragma processor 750
#pragma dont_inline on
/* Measures string width/spacing and draws it (via drawTextLineCore) when non-empty, after adjusting arg2 via debugHookTextColor. */
/* Draw one line of text justified to a fixed width: spread (lineWidth - measured width) over the string's characters as extra letter spacing, then draw it (via drawTextLineCore) when it is not empty. */ void drawJustifiedTextLine(char *text, s32 font, s32 color, s32 x, f32 y, f32 scaleX, f32 scaleY, f32 lineWidth, f32 spacing, f32 alpha) {
    s32 adjustedColor = color;
    f32 justifySpacing = lineWidth - scaleY * getTextWidth(font, text, alpha);

    justifySpacing /= (f32)strlen(text);
    debugHookTextColor(&adjustedColor);
    if ((s8)*text != 0) {
        drawTextLineCore((u8 *)text, font, adjustedColor, x, 0, y, scaleX, scaleY, spacing, alpha, justifySpacing);
    }
}
#pragma pop

#pragma pop
#pragma dont_inline off

extern int vsprintf(char *, const char *, va_list);
extern f32 lbl_8056368C;
extern f32 f32OneAlt;
extern void drawTextLineCore(u8 *, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void drawTextLine(char *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void renderGlyphQuad(void *arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
extern void applyTextAlignmentOffset(u8 *arg0, u8 *arg1, f32 *arg2, f32 *arg3, s32 arg4, f32 farg0, f32 farg1);
extern void beginTextDrawPass(s32 *arg0, s32 arg1);
extern void endTextDrawPass(void);
extern void DrawList_RestoreNormalMode(void);
#pragma push
#pragma processor 750
#pragma dont_inline on
/* drawTextLine variant: adjusts the color via the debug hook, then draws the line with the given alignment flags and default 0.0f extra spacing when the text is non-empty. */ void drawTextLineFlags(u8 *text, s32 font, s32 color, s32 x, s32 flags, f32 y, f32 scaleX, f32 scaleY, f32 spacing, f32 alpha) {
    /* Adjust color via debug hook, then draw text with default extra spacing when non-empty. */
    s32 adjustedColor = color;

    debugHookTextColor(&adjustedColor);
    if ((s8)*text != 0) {
        drawTextLineCore(text, font, adjustedColor, x, flags, y, scaleX, scaleY, spacing, alpha, lbl_8056368C);
    }
}
#pragma push
#pragma opt_common_subs off
#pragma scheduling on
/* Draws text with the given font/color/flags at (x, y): measures the run, then for each of up to two passes (secondary color/font when the font has a secondary set) decodes the UTF-8-ish run, advances the pen by each glyph's advance and submits the glyph quad. Returns nothing; the pen point is mutated through the frame temporaries. */ void drawFontText(u8 *textBytes, s32 fontId, s32 color, s32 flags, f32 x, f32 y, f32 scale, f32 spacing, f32 extra) {
    u8 *pText = textBytes;
    s32 nFont = fontId;
    s32 sp10;
    f32 spC;
    f32 sp8;
    s32 curColor;
    u32 code;
    u8 first;
    u8 *end;
    u8 *start;
    s32 offset;
    s32 textOffset;
    s32 passes;
    s32 curFont;
    s32 temp;
    sp8 = x;
    spC = y;
    sp10 = color;
    debugHookTextColor(&sp10);
    if ((s8)*pText != 0) {
        f32 rate = *(f32 *)((u8 *)getCurrentUIContext() + 0x34);
        f32 f0 = (f32)*(u8 *)(nFont + 4) * scale;
        f32 fontHeight = f0 * rate;
        applyTextAlignmentOffset(pText, (u8 *)nFont, &sp8, &spC, flags, scale, extra);
        {
            f32 startX = sp8;
            strlen((const char *)pText);
            passes = (*(void **)(nFont + 8) != NULL) + 1;
            while (passes > 0) {
                temp = *(volatile s32 *)&sp10;
                curColor = temp;
                sp8 = startX;
                curFont = nFont;
                textOffset = 0;
                if (passes == 2) {
                    curFont = *(s32 *)(nFont + 8);
                    curColor = deriveOutlineTextColor(curColor);
                }
                beginTextDrawPass((s32 *)curFont, curColor);
                while ((s8)pText[textOffset] != 0) {
                    first = pText[textOffset];
                    start = pText + textOffset;
                    if ((first & 0xF0) == 0xE0) {
                        code = ((first & 0x0F) << 12) | ((start[1] & 0x3F) << 6) | (start[2] & 0x3F);
                        end = start + 3;
                    } else if ((first & 0xE0) == 0xC0) {
                        code = ((first & 0x1F) << 6) | __rlwinm(start[1], 0, 26, 23);
                        end = start + 2;
                    } else {
                        code = first & 0x7F;
                        end = start + 1;
                    }
                    code = (u16)code;
                    offset = code * 0x1C;
                    sp8 += scale * *(f32 *)(*(u8 **)(curFont + 0x10) + offset) * extra;
                    renderGlyphQuad((void *)curFont, code, sp8, spC - fontHeight, sp8 + scale * *(f32 *)(*(u8 **)(curFont + 0x10) + offset + 4), spC, spacing);
                    sp8 += scale * *(f32 *)(*(u8 **)(curFont + 0x10) + offset + 4);
                    textOffset += end - start;
                    sp8 += extra * (scale * *(f32 *)(*(u8 **)(curFont + 0x10) + offset + 8));
                }
                endTextDrawPass();
                passes--;
            }
        }
    }
}
#pragma pop
extern u8 fontGlyphHeight(void *);
extern void queueTextDraw(s32, s32, s32, s32, f32, f32, f32);
extern f32 getTextWidth(s32, char *, f32);
/* Readable aliases for the pieces Text_drawWordWrapped wraps text with; the game's own
 * symbols keep their placeholder names. */
#define gTextFontHeight fontGlyphHeight   /* the font's line height, one byte into the font */
#define gTextMeasureWidth getTextWidth /* pixel width of a string in a font, plus extra spacing */
#define gTextDrawLine drawTextLine     /* draw one line of text now */
#define gTextQueueDraw queueTextDraw    /* queue one line of text to be drawn */
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling off
void Text_drawWordWrapped(char *string, s32 font, s32 color, s32 flags, s32 mode, f32 x, f32 y, f32 width, f32 scale, f32 spacing, f32 extra) {
#pragma scheduling invalid_target
    /* Word-wrapped text draw: takes the whole UTF-8 characters of `string` that still
     * measure under `width` into lineBuffer, breaking the line back at the last space
     * so words are not cut ('\n' and '|' are hard breaks, '^' draws as a space), and
     * draws it at (x, y) one line height lower each time -- straight away (mode 0) or
     * queued for the next frame. */
    char lineBuffer[512];
    char *text = string;
    s32 line = 0;
    s32 charLen;
    strlen(text);
    while ((s8)*text) {
        char *lineStart = text;
        s32 length;
        char *savedText;
        s32 savedLength;
        s32 i;
        memset(lineBuffer, 0, sizeof(lineBuffer));
        length = 0;
        /* add characters while the line, measured with the text so far, still fits */
        while (scale * gTextMeasureWidth(font, lineBuffer, extra) < width && *text && (s8)*text != '\n' && (s8)*text != '|') {
            char *charEnd;
            u8 ch = *(u8 *)text;
            if ((ch & 0xF0) == 0xE0) charEnd = text + 3;
            else if ((ch & 0xE0) == 0xC0) charEnd = text + 2;
            else charEnd = text + 1;
            charLen = charEnd - text;
            for (i = 0; i < charLen; i++) lineBuffer[length++] = *text++;
        }
        savedText = text;
        savedLength = length;
        /* back up to the last space so the line ends on a whole word */
        if ((s8)*text) {
            while ((s8)*text != ' ' && text != lineStart && (s8)*text != '\n' && (s8)*text != '|') {
                text--;
                length--;
            }
        }
        /* nothing to break at: the word is wider than the line, so cut it here */
        if (text == lineStart) { text = savedText; length = savedLength; }
        lineBuffer[length] = 0;
        if ((s8)*text == ' ' || (s8)*text == '\n' || (s8)*text == '|') text++;
        for (i = 0; i < length; i++) if (lineBuffer[i] == '^') lineBuffer[i] = ' ';
        {
            f32 ypos = y - (f32)line * (scale * (f32)((s32 (*)(void *))gTextFontHeight)((void *)font));
            line++;
            if (mode == 0) gTextDrawLine(lineBuffer, font, color, flags, x, ypos, scale, spacing, extra);
            else gTextQueueDraw((s32)lineBuffer, color, flags, 0, x, ypos, scale);
        }
    }
}
void fn_80233354(u8 *text, u8 *ctx, s32 arg2, s32 flags, f32 x, f32 y, f32 sx, f32 z)
{
  s32 sp8;
  f32 y0;
  f32 charW;
  s32 pos;
  s32 pass;
  u8 *base;
  f32 temp;
  
  debugHookTextColor(&arg2);
  y0 = y;
  strlen((char *) text);
  if (((s8) (*text)) != 0)
  {
    u8 first = *text;
    charW = ((f32) ctx[4]) * sx;
    if ((first & 0xF0) == 0xE0)
    {
      y += 0;
    }
    else if ((first & 0xE0) == 0xC0)
    {
      y += 0;
    }
    if (flags & 1)
    {
      y += 0;
    }
    else if (flags & 2)
    {
      getTextWidth((s32) ctx, (char *) text, 1.0f);
    }
    else if (flags & 4)
    {
      getTextWidth((s32) ctx, (char *) text, 1.0f);
    }
    if (flags & 8)
    {
      x += ((f32) ctx[4]) * sx;
    }
    else if (flags & 0x20)
    {
      x += ((f32) ctx[6]) * sx;
    }
    else if (flags & 0x10)
    {
      x += (((f32) ctx[4]) * sx) / 2.0f;
    }
    pass = ((*((u32 *) (ctx + 8))) != 0) + 1;
    while (pass > 0)
    {
      s32 arg;
      y = y0;
      arg = arg2;
      base = ctx;
      pos = 0;
      if (pass == 2)
      {
        base = *((u8 **) (ctx + 8));
        arg = deriveOutlineTextColor(arg);
      }
      beginTextDrawWithColor((s32 *) base, arg);
      while (((s8) text[pos]) != 0)
      {
        u8 *g;
        u16 code;
        u8 *next;
        u8 *p;
        u8 ch;
        p = &((u8 *)text)[pos];
        ch = ((u8 *)text)[pos];
        if ((ch & 0xF0) == 0xE0)
        {
          code = (((ch & 0xF) << 12) | ((p[1] & 0x3F) << 6)) | (p[2] & 0x3F);
          next = p + 3;
        }
        else if ((ch & 0xE0) == 0xC0)
        {
          code = ((ch & 0x1F) << 6) | __rlwinm(p[1], 0, 26, 23);
          next = p + 2;
        }
        else
        {
          code = ch & 0x7F;
          next = p + 1;
        }
        g = *((u8 **) (base + 0x10));
        y = y - (sx * (*((f32 *) (g + (code * 0x1C)))));
        drawGlyphQuad(base, code, x, y, z, x + charW, y - (sx * (*((f32 *) ((g + (code * 0x1C)) + 4)))), z);
        g = (*((u8 **) (base + 0x10))) + (code * 0x1C);
        pos += next - p;
        y -= sx * ((*((f32 *) (g + 4))) + (*((f32 *) (g + 8))));
      }

      endTextDrawPass();
      pass--;
    }
  }
}

#pragma pop
#pragma scheduling reset

#pragma scheduling reset
extern void fn_8022C8B98(void);
extern s32 gCurrentDrawColor;
extern void drawTextLineCore(u8 *, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void drawText(u8 *, s32, s32, s32, f32, f32, f32);
/* Draw text at (x, y) using the given font, with no picture, default color, and no extra offset. */
/* Draw text at (x, y) using the given font, with default color (-1), line spacing 9, no picture and z=0. */ void drawTextDefault(u8 *text, s32 font, f32 x, f32 y) {
    drawText(text, font, -1, 9, x, y, lbl_8056368C);
}

#pragma push
#pragma dont_inline on
/* Draw text at (x, y) with default vertical scale, alpha, and no extra offset when the string is non-empty. */
void drawText(u8 *text, s32 font, s32 color, s32 lineSpacing, f32 x, f32 y, f32 z) {
    #pragma scheduling invalid_target
    s32 colorValue;

    colorValue = color;
    debugHookTextColor(&colorValue);
    if ((s8)*text != 0) {
        drawTextLineCore(text, font, colorValue, lineSpacing, 0, x, y, f32OneAlt, z, f32OneAlt, lbl_8056368C);
    }
}
#pragma pop

/* Format a printf-style string into a local buffer, then draw it at (x, y, z)
 * with the given font, color and line spacing via drawText. */
void drawTextFormatted(s32 font, s32 color, s32 lineSpacing, const char *fmt, f32 x, f32 y, f32 z, ...) {
    #pragma scheduling invalid_target
    char buffer[0x78];
    va_list args;

    va_start(args, z);
    vsprintf(buffer, fmt, args);
    drawText((u8 *)buffer, font, color, lineSpacing, x, y, z);
}

/* Format a string into a 0x80-byte scratch buffer with vsprintf and draw the
 * result with drawTextLine at (x, y) using the given font, color, flags, scale,
 * spacing and alpha. */
void drawFormattedTextLine(f32 x, s32 font, f32 y, s32 color, f32 spacing, f32 scale, s32 flags, f32 extra, const char *fmt, ...) {
    #pragma scheduling invalid_target
    char buffer[0x80];
    va_list args;
    va_start(args, fmt);
    vsprintf(buffer, fmt, args);
    drawTextLine(buffer, font, color, flags, x, y, scale, spacing, extra);
}

#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
void drawTextf(s32 x, s32 y, s32 color, s32 param, const char *fmt, f32 scaleX, f32 scaleY, f32 unkF2, f32 unkF3, f32 alpha, ...) {
    /* Format a debug text string and draw it if non-empty. */
    char textBuffer[0x80];
    va_list args;

    va_start(args, alpha);
    vsprintf(textBuffer, fmt, args);
    drawTextLineFlags((u8 *)textBuffer, x, y, color, param, scaleX, scaleY, unkF3, unkF2, alpha);
}
#pragma pop

extern void drawFontText(u8 *, s32, s32, s32, f32, f32, f32, f32, f32);
#pragma push
#pragma use_lmw_stmw off
/* printf-style text drawing: formats `fmt` into a 0x80-byte scratch buffer, then
 * renders it with drawFontText at (x, y) using the given font pointer, color,
 * flags, scale, spacing and extra scale. */
void drawFontTextf(f32 x, s32 font, f32 y, s32 color, f32 spacing, f32 scale, s32 flags, f32 extra, const char *fmt, ...) {
    #pragma scheduling invalid_target
    char buffer[0x80];
    va_list args;

    va_start(args, fmt);
    vsprintf(buffer, fmt, args);
    drawFontText((u8 *)buffer, font, color, flags, x, y, scale, spacing, extra);
}
extern void fillVertex(void *, s32, f32, f32, f32, f32, f32); /* fill a 0x18-byte vertex: x, y, z, colour, u, v */
extern void DrawList_SubmitTriangles(void *, s32, u16 *, s32, s32, s32, s32, s32);
typedef struct IndexList_802F9FF0 { u16 idx[6]; } IndexList_802F9FF0; /* quad triangles (0,1,3) and (0,3,2) */
extern IndexList_802F9FF0 gQuadIndexList; /* shared quad index list for glyph billboards */
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Build and submit a textured quad for one font glyph (spaces draw nothing): four
 * Pack6 vertices are filled from the corner positions (x0,y0)-(x1,y1), a common depth
 * and the glyph's UV rectangle, then drawn with the shared quad index list. */
/* Build and submit a textured quad for one font glyph (spaces draw nothing): four Pack6 vertices from the corner positions, common depth and the glyph's UV rectangle, drawn with the shared quad index list. */ void renderGlyphQuad(void *fontObject, s32 glyphIndex, f32 x0, f32 y0, f32 x1, f32 y1, f32 z) {
    register void *font = fontObject;
    s32 glyphData[2];
    u8 vertex11[0x18];
    u8 vertex01[0x18];
    u8 vertex10[0x18];
    u8 vertex00[0x18];
    IndexList_802F9FF0 indices;
    u8 *glyph;
    if (glyphIndex != 0x20) {
        glyphData[0] = glyphIndex * 0x1C;
        glyph = (*((u8 **) (((u8 *) font) + 0x10))) + glyphData[0];
        glyphData[1] = gCurrentDrawColor;
        fillVertex(vertex00, glyphData[1], x0, y0, z, *((f32 *) (glyph + 0xC)), *((f32 *) (glyph + 0x10)));
        glyph = (*((u8 **) (((u8 *) font) + 0x10))) + glyphData[0];
        fillVertex(vertex10, glyphData[1], x1, y0, z, *((f32 *) (glyph + 0x14)), *((f32 *) (glyph + 0x10)));
        glyph = (*((u8 **) (((u8 *) font) + 0x10))) + glyphData[0];
        fillVertex(vertex01, glyphData[1], x0, y1, z, *((f32 *) (glyph + 0xC)), *((f32 *) (glyph + 0x18)));
        glyph = (*((u8 **) (((u8 *) font) + 0x10))) + glyphData[0];
        fillVertex(vertex11, glyphData[1], x1, y1, z, *((f32 *) (glyph + 0x14)), *((f32 *) (glyph + 0x18)));
        indices = gQuadIndexList;
        ((void (*)(void *, s32, u16 *, s32))DrawList_SubmitTriangles)(vertex00, 4, indices.idx, 6);
    }
}
#pragma pop

extern f32 lbl_80563688;
/* How applyTextAlignmentOffset moves the pen point back before a string is drawn; the text
   drawing entry points pass these down as their layout flags (the UI's
   TEXT_ALIGN_CENTER is 0x4|0x10, centring the string on the point). */
#define TEXT_ALIGN_BEARING  0x1  /* by the first glyph's left bearing */
#define TEXT_ALIGN_RIGHT    0x2  /* by the whole string's measured width */
#define TEXT_ALIGN_CENTER_X 0x4  /* by half of that width */
#define TEXT_ALIGN_TOP      0x8  /* by the font's height (font[4]) */
#define TEXT_ALIGN_CENTER_Y 0x10 /* by half of that height */
#define TEXT_ALIGN_ASCENT   0x20 /* by the font's second height (font[6]) */
#pragma scheduling invalid_target
/* Move the pen point (*x, *y) back by the part of the string's size the
   TEXT_ALIGN_* flags ask for, so that the string is drawn anchored on it:
   the width comes from the first glyph's left bearing (0x1), from the whole
   string measured by getTextWidth (0x2) or half of that (0x4), and the height
   from the font's own height byte font[4] (0x8), half of it (0x10) or the
   second height byte font[6] (0x20), all scaled by the font scale and the
   renderer's rate (getCurrentUIContext()'s field 0x38). */
void applyTextAlignmentOffset(u8 *text, u8 *font, f32 *x, f32 *y, s32 flags, f32 scale, f32 extra) {
    u32 codepoint;
    f32 renderRate;
    if (flags & TEXT_ALIGN_BEARING) {
        u8 firstByte = text[0];
        if ((firstByte & 0xF0) == 0xE0) {
            codepoint = ((firstByte & 0x0F) << 12) | ((text[1] & 0x3F) << 6) | (text[2] & 0x3F);
        } else if ((firstByte & 0xE0) == 0xC0) {
            codepoint = ((firstByte & 0x1F) << 6) | (text[1] & ~0xC0);
        } else {
            codepoint = firstByte & 0x7F;
        }
        *x -= *(f32 *)(*(u8 **)(font + 0x10) + (codepoint & 0xFFFF) * 0x1C);
    } else if (flags & TEXT_ALIGN_RIGHT) {
        *x -= scale * getTextWidth((s32)font, (char *)text, extra);
    } else if (flags & TEXT_ALIGN_CENTER_X) {
        f32 scaledWidth = scale * getTextWidth((s32)font, (char *)text, extra);
        *x -= scaledWidth * lbl_80563688;
    }
    renderRate = *(f32 *)((u8 *)getCurrentUIContext() + 0x38);
    if (flags & TEXT_ALIGN_TOP) {
        *y -= renderRate * ((f32)font[4] * scale);
    } else if (flags & TEXT_ALIGN_ASCENT) {
        *y -= renderRate * ((f32)font[6] * scale);
    } else if (flags & TEXT_ALIGN_CENTER_Y) {
        f32 scaledHeight = renderRate * ((f32)font[4] * scale);
        *y -= scaledHeight * lbl_80563688;
    }
}
/* Set the current draw color and submit the object to the draw list. */
/* Set the current text draw color from a brightness-adjusted RGBA value and submit the font object to the mode-2 draw list. */ void beginTextDrawWithColor(s32 *font, s32 color) {
    s32 uiContext = getCurrentUIContext();
    gCurrentDrawColor = applyGlobalBrightness(color);
    DrawList_beginMode2Draw(*font, (s32)uiContext);
}
#pragma scheduling reset
/* Set the current text/UI draw color from an RGBA value and apply it to the target's draw state. */
void beginTextDrawWithColorEx(s32 *font, s32 uiContext, s32 color) {
    /* Like beginTextDrawWithColor, but the draw context is passed in rather than taken
       from getCurrentUIContext(). */
    gCurrentDrawColor = applyGlobalBrightness(color);
    DrawList_beginMode2Draw(*font, uiContext);
}

extern void DrawList_beginOrthoProjection(s32);
/* Current text/UI draw color, packed RGBA with brightness-scaled red. */
#define CurrentDrawColor gCurrentDrawColor
/* Begin a text draw pass: set the current draw color from a brightness-adjusted RGBA value and start the ortho 2D projection for the font object. */ void beginTextDrawPass(s32 *font, s32 color) {
    /* Set the current draw color from an RGBA value, then submit the font object to the draw list. */
    CurrentDrawColor = applyGlobalBrightness(color);
    DrawList_beginOrthoProjection(*font);
}

/* gText: end a text draw pass. Restores the drawlist's normal GX render mode and
 * reapplies the matrix state saved by beginTextDrawPass/DrawList_beginOrthoProjection, then clears it. */
/* Ends a text draw pass by restoring the drawlist's normal GX render mode and matrix state. */ void endTextDrawPass(void) {
    DrawList_RestoreNormalMode();
}

typedef struct IndexList_80233EC0 { u16 idx[6]; } IndexList_80233EC0;
extern IndexList_80233EC0 quadIndices;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Draw one glyph quad for a non-space character: build four vertices from the glyph's
 * UV bounds in the font's 0x1C-byte glyph record (color from CurrentDrawColor/gCurrentDrawColor),
 * placed at the rectangle (x0,y0,z0)-(x1,y1,z1), and submit them with index list quadIndices. */
/* Draw one non-space glyph as a textured quad from the font glyph's UV bounds at (x0,y0,z0)-(x1,y1,z1). */ void drawGlyphQuad(void *arg0, s32 glyphIndex, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1)
{
  register void *font = arg0;
  s32 glyphInfo[2];
  u8 vertex11[0x18];
  u8 vertex01[0x18];
  u8 vertex10[0x18];
  u8 vertex00[0x18];
  IndexList_80233EC0 indices;
  u8 *glyph;
  if (glyphIndex != 0x20)
  {
    glyphInfo[0] = glyphIndex * 0x1C;
    glyph = (*((u8 **) (((u8 *) font) + 0x10))) + glyphInfo[0];
    glyphInfo[1] = gCurrentDrawColor;
    fillVertex(vertex00, glyphInfo[1], x0, y0, z0, *((f32 *) (glyph + 0xC)), *((f32 *) (glyph + 0x18)));
    glyph = (*((u8 **) (((u8 *) font) + 0x10))) + glyphInfo[0];
    fillVertex(vertex10, glyphInfo[1], x1, y0, z0, *((f32 *) (glyph + 0xC)), *((f32 *) (glyph + 0x10)));
    glyph = (*((u8 **) (((u8 *) font) + 0x10))) + glyphInfo[0];
 dummy_label_265160: ;
    fillVertex(vertex01, glyphInfo[1], x0, y1, z1, *((f32 *) (glyph + 0x14)), *((f32 *) (glyph + 0x18)));
    glyph = (*((u8 **) (((u8 *) font) + 0x10))) + glyphInfo[0];
    fillVertex(vertex11, glyphInfo[1], x1, y1, z1, *((f32 *) (glyph + 0x14)), *((f32 *) (glyph + 0x10)));
    indices = quadIndices;
    ((void (*)(void *, s32, u16 *, s32)) DrawList_SubmitTriangles)(vertex00, 4, indices.idx, 6);
  }
}

f32 fn_8023400C(s32 arg0) {
    register f32 width;
    register f32 height;
    f64 escapeWidth;
    f32 escapeScale;
    register s32 offset;
    register s32 index;
    u8 *font;
    char *text;
    register u8 *recordCount;
    register s32 tokenIndex;
    register s32 tokenOffset;
    u8 *next;
    u16 codepoint;
    u8 *character;
    u8 first;
    register u8 *entry;
    register u8 *glyphs;
    register u8 *glyph;
    s32 consumed;

    offset = arg0 * 0x58;
    width = lbl_8056368C;
    index = 0;
    height = width;
    text = (char *)(*(volatile s32 *)&textQueueBase) + offset;
    font = (u8 *)(*(volatile s32 *)&lbl_8055F058);
    strlen(text);
    recordCount = (u8 *)(&((s32 *)gArtSetRecords)[1]);
    goto char_test;

char_body:
    escapeWidth = (f32)*(u8 *)(font + 4);
    escapeScale = (f32)*(u8 *)(font + 4);

    if ((s8)*(volatile u8 *)(text + index) == '\\') {
        u8 *temp;
        temp = (u8 *)text + index + 1;
        character = temp;
        for (tokenIndex = 0, tokenOffset = 0; tokenIndex < *(s32 *)recordCount; tokenOffset += 0x1C, tokenIndex++) {
            const char *token = *(const char **)(*(u8 **)gArtSetRecords + tokenOffset);
            if (strcollThunk((const char *)character, token, strlen(token)) == 0) {
                entry = *(u8 **)gArtSetRecords + (u32)tokenIndex * 0x1C;
                if (*(s32 *)(entry + 0xC) != 0) {
                    escapeScale /= getPictureHeight(*(s32 *)(entry + 0xC), *(s32 *)(entry + 0x10));
                    escapeWidth = *(f32 *)(entry + 4) * (escapeScale * getPictureWidth(*(s32 *)(entry + 0xC), *(s32 *)(entry + 0x10)))
                                + *(f32 *)(entry + 4) * (*(f32 *)(entry + 0x18) * escapeScale);
                } else {
                    escapeWidth = escapeScale * *(f32 *)(entry + 4);
                }
                consumed = strlen(*(const char **)(*(u8 **)gArtSetRecords + tokenIndex * 0x1C)) + 1;
                goto match;
            }
        }
    }
    consumed = 0;
match:
    if (consumed != 0) {
        index += consumed;
        width += (f32)escapeWidth;
        goto char_test;
    }

    first = text[index];
    character = (u8 *)text + index;
    if ((first & 0xF0) == 0xE0) {
        codepoint = ((first & 0x0F) << 12) | ((character[1] & 0x3F) << 6) | (character[2] & 0x3F);
        next = character + 3;
    } else if ((first & 0xE0) == 0xC0) {
        codepoint = ((first & 0x1F) << 6) | __rlwinm(character[1], 0, 26, 23);
        next = character + 2;
    } else {
        codepoint = first & 0x7F;
        next = character + 1;
    }

    glyphs = *(u8 **)(font + 0x10);
    consumed = (u16)codepoint;
    glyph = glyphs + consumed * 0x1C;
    index += next - character;
    width += *(f32 *)(glyph + 4);
    height += *(f32 *)glyph + *(f32 *)(glyph + 8);

char_test:
    if ((s8)*(volatile u8 *)(text + index) != 0) goto char_body;

    text = (char *)(*(volatile s32 *)&textQueueBase) + offset;
    width *= *(f32 *)(text + 0x50);
    height *= *(f32 *)(text + 0x54);
    return width + height;
}

/* ---- Text draw queue: entry layout and alignment flags for the layout pass ----
 * gActiveFont points at the active font; gTextQueue is the base of the array of
 * 0x58-byte text entries that queueTextDraw fills. */
#define gActiveFont lbl_8055F058
#define gTextQueue textQueueBase
#define gHalf lbl_80563688 /* 0.5f */

/* Offsets inside one text queue entry. */
enum {
    TEXTQ_STRIDE = 0x58,
    TEXTQ_POS_X = 0x40,
    TEXTQ_POS_Y = 0x44,
    TEXTQ_SCALE = 0x50,
    TEXTQ_ALT_SCALE = 0x54
};

/* Flags selecting which glyph metric is subtracted from an entry's position. */
enum {
    TEXT_ADJ_X_GLYPH = 0x1,
    TEXT_ADJ_X_FULL = 0x2,
    TEXT_ADJ_X_HALF = 0x4,
    TEXT_ADJ_Y_LINE = 0x8,
    TEXT_ADJ_Y_LINE_HALF = 0x10,
    TEXT_ADJ_Y_ALT = 0x20
};

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Shift a queued text entry's x/y position by glyph metrics according to the adjustment flags. */ void adjustTextEntryPosition(s32 entryIndex, s32 flags) {
    /* Shifts a queued text entry's x/y position by glyph metrics for alignment. */
    register unsigned int entryOffset = entryIndex * TEXTQ_STRIDE;
    u8 *font = (u8 *)gActiveFont;
    register u16 codepoint;
    u8 *entry;
    u8 firstByte;
    u8 *queueBase = (u8 *)gTextQueue;
    u8 *glyphTable;
    u8 *glyph;
    f32 lineScale;
    f32 glyphRate;
    register f32 glyphScale;
    entry = queueBase + entryOffset;
    lineScale = *(f32 *)(entry + TEXTQ_SCALE);
    glyphScale = *(f32 *)(entry + TEXTQ_ALT_SCALE);

    if (flags & TEXT_ADJ_X_GLYPH) {
        firstByte = entry[0];
        if ((firstByte & 0xF0) == 0xE0) {
            codepoint = ((firstByte & 0x0F) << 12) | ((entry[1] & 0x3F) << 6) | (entry[2] & 0x3F);
        } else if ((firstByte & 0xE0) == 0xC0) {
            codepoint = ((firstByte & 0x1F) << 6) | __rlwinm(entry[1], 0, 26, 23);
        } else {
            codepoint = firstByte & 0x7F;
        }
        glyphTable = *(u8 **)(font + 0x10);
        glyph = glyphTable + codepoint * 0x1C;
        {
            glyphRate = *(volatile f32 *)glyph;
            *(volatile f32 *)((s32)queueBase + entryOffset + TEXTQ_POS_X) -= glyphScale * glyphRate;
        }
    } else if (flags & TEXT_ADJ_X_FULL) {
        *(f32 *)((u8 *)gTextQueue + entryOffset + TEXTQ_POS_X) -= fn_8023400C(entryIndex);
    } else if (flags & TEXT_ADJ_X_HALF) {
        f32 halfWidth = fn_8023400C(entryIndex);
        halfWidth *= gHalf;
        *(f32 *)((u8 *)gTextQueue + entryOffset + TEXTQ_POS_X) -= halfWidth;
    }

    if (flags & TEXT_ADJ_Y_LINE) {
        *(f32 *)((u8 *)gTextQueue + entryOffset + TEXTQ_POS_Y) -= (f32)font[4] * lineScale;
    } else if (flags & TEXT_ADJ_Y_ALT) {
        *(f32 *)((u8 *)gTextQueue + entryOffset + TEXTQ_POS_Y) -= (f32)font[6] * lineScale;
    } else if (flags & TEXT_ADJ_Y_LINE_HALF) {
        {
            register u32 lineHeight;
            u8 *queueReload;
            f32 yDelta;
            lineHeight = font[4];
            yDelta = (f32)lineHeight * lineScale;
            queueReload = (u8 *)*(volatile s32 *)&gTextQueue;
            *(f32 *)(queueReload + entryOffset + TEXTQ_POS_Y) -= yDelta * gHalf;
        }
    }
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
void fn_8023441C(const char *arg0)
{
  textQueueBase = (s32) ((void *(*)(s32, const char *)) operatorNewArray)(0x2100, lbl_80340614);
  *((u64 *) (&lbl_8055F058)) = (u64) ((u32) (loadFontTexture(arg0) & 0xFF));
}
#pragma pop
/* Release the active font and free the text-queue buffer, clearing both globals. */ void shutdownTextRendering(void) {
    /* Release the active font and free the text-queue buffer, clearing both globals. */
    releaseFontBlock(gActiveFont);
    gActiveFont = 0;
    freeNewArrayBlock((void *)gTextQueue);
    gTextQueue = 0;
}

extern s32 textQueueBase;
extern s32 lbl_8055F058;
extern void releaseFontBlock(s32);
extern char lbl_80340614[];
extern u32 strlen(const char *);
/* Returns 1 if the text-queue buffer (textQueueBase) is allocated, 0 otherwise. */ s32 textQueueIsAllocated(void) {
    /* Return 1 if the text-queue buffer is allocated, 0 otherwise (neg/or/shift is a != 0 test). */
    s32 textQueue = textQueueBase;
    u32 nonzero = (u32)(-textQueue) | (u32)textQueue;
    return (s32)(nonzero >> 31);
}

/* Set the global text-queuing flag (gTextQueueEnabled) that begin/endOverlayTextPass toggle. */ void setTextQueueEnabled(u8 value) {
    /* Set a byte of the text/font system's global state (gActiveFont + 0xC). */
    gTextQueueEnabled = value;
}

extern s32 deriveOutlineTextColor(s32);
extern void skipLeadingTextMarker(u8 **);
extern void adjustTextEntryPosition(s32, s32);
extern void flushTextQueue(void);
extern f32 lbl_805636A8;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
void queueTextDraw(s32 text, s32 fontSet, s32 color, s32 fontId, f32 x, f32 y, f32 scale) {
    /* Queues an on-screen text draw: copies the string/font-set pair into the next
       slot, records position/scale/color/font, flushes if the queue is full. */
    s32 fontSetId;
    s32 textStr;

    textStr = text;
    fontSetId = fontSet;
    ((void (*)(u8 **, u8 **))skipLeadingTextMarker)((u8 **)&textStr, (u8 **)&fontSetId);
    if (*(s32 *)((u8 *)&lbl_8055F058 + 4) >= 0x60)
        flushTextQueue();

    {
        register s32 *queueState = (s32 *)&lbl_8055F058;

        strncpy((char *)((u8 *)textQueueBase + queueState[1] * 0x58), (char *)textStr, 0x40);
        *((u8 *)textQueueBase + queueState[1] * 0x58 + 0x3F) = 0;
        *(s32 *)((u8 *)textQueueBase + queueState[1] * 0x58 + 0x48) = fontSetId;
        *(s32 *)((u8 *)textQueueBase + queueState[1] * 0x58 + 0x4C) = deriveOutlineTextColor(fontSetId);
        *(f32 *)((u8 *)textQueueBase + queueState[1] * 0x58 + 0x40) = x;
        *(f32 *)((u8 *)textQueueBase + queueState[1] * 0x58 + 0x44) = y;
        *(f32 *)((u8 *)textQueueBase + queueState[1] * 0x58 + 0x50) = scale;
        if (fontId != 0)
            *(f32 *)((u8 *)textQueueBase + queueState[1] * 0x58 + 0x54) = lbl_805636A8 * scale;
        else
            *(f32 *)((u8 *)textQueueBase + queueState[1] * 0x58 + 0x54) = scale;
        adjustTextEntryPosition(queueState[1], color);
        {
            register s32 *nextQueueState = (s32 *)&lbl_8055F058;
            nextQueueState[1] = nextQueueState[1] + 1;
        }
    }
}
#pragma dont_inline off
#pragma pop
/* Total number of characters in all queued text draw entries (each entry holds its
 * string at offset 0 and is TEXTQ_STRIDE bytes apart). */
s32 getQueuedTextTotalLength(void) {
    char *entryString;
    s32 entryCount;
    s32 totalChars;
    s32 i;
    totalChars = 0;
    i = 0;
    entryString = (char *)gTextQueue;
    entryCount = *(s32 *)((u8 *)&gActiveFont + 4);
    for (; i < entryCount; i++) {
        totalChars += strlen(entryString);
        entryString += TEXTQ_STRIDE;
    }
    return totalChars;
}

extern s32 strcollThunk(const char *, const char *, s32);
extern f32 getPictureWidth(s32, s32);
extern f32 getPictureHeight(s32, s32);
extern void DrawList_ResetAndBeginMode2(s32);
#pragma cplusplus reset
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void flushTextQueue(void)
{
  u8 *temp;
  typedef struct TextEntry {
    char text[0x40];
    f32 x;
    f32 y;
    s32 color;
    s32 shadowColor;
    f32 scale;
    f32 kerning;
  } TextEntry;
  f32 f30 = lbl_80563688;
  f32 f31 = lbl_8056368C;
  f32 f28;
  f32 f27;
  f32 f26;
  f32 f25;
  f32 f24;
  volatile f32 sp8;
  s32 mode;
  s32 i;
  s32 charIndex;
  s32 nameIndex;
  s32 *colorPtr;
  u8 *object;
  s32 glyphOffset;
  u8 *glyphDef;
  s32 fontColor;
  u8 *start;
  s32 totalChars;
  s32 charStep;
  s32 glyphIndex;
  u16 decoded;
  s32 code;
  s32 *queue;
  u8 *render;
  u8 *glyphs;
  u8 *end;
  u8 c;

  temp = (u8 *) lbl_8055F058;
  object = temp;
  for (mode = ((*((u8 **) (object + 8))) != 0) + 1; mode > 0; mode--)
  {
    if (mode == 2)
    {
      object = *((u8 **) (lbl_8055F058 + 8));
    }
    else
    {
      object = (u8 *) lbl_8055F058;
    }

    DrawList_ResetAndBeginMode2(*((s32 *) object));
    totalChars = getQueuedTextTotalLength();
    totalChars <<= 2;
    if ((totalChars > 0) && (beginDrawListPass(totalChars) != 0))
    {
      for (i = 0; i < (*((s32 *) (((u8 *) (&lbl_8055F058)) + 4))); i++)
      {
        TextEntry *record = &((TextEntry *) textQueueBase)[i];

        f26 = record->y;
        f28 = ((f32) object[4]) * record->scale;
        f27 = f28 + f26;
        if (mode == 2)
        {
          colorPtr = &record->shadowColor;
        }
        else
        {
          colorPtr = &record->color;
        }
        f25 = record->x;
        strlen(((TextEntry *) (*(volatile s32 *)&textQueueBase))[i].text);
        charIndex = 0;
        while (((TextEntry *) textQueueBase)[i].text[charIndex] != 0)
        {
          sp8 = f28;
          fontColor = *colorPtr;
          charStep = 0;
          if (((TextEntry *) textQueueBase)[i].text[charIndex] == '\\')
          {
            start = (u8 *)&((TextEntry *) textQueueBase)[i].text[charIndex];
            glyphOffset = 0;
            for (nameIndex = 0; nameIndex < ((s32 *) gArtSetRecords)[1]; nameIndex++, glyphOffset += 0x1C)
            {
              glyphDef = (*((u8 **) gArtSetRecords)) + glyphOffset;
              if (strcollThunk((const char *) (start + 1), (const char *) (*((u8 **) glyphDef)), strlen((const char *) (*((u8 **) glyphDef)))) == 0)
              {
                queue = (s32 *) gPictureDrawQueue;
                f24 = lbl_8056368C;
                glyphIndex = queue[1];
                render = (*((u8 **) gPictureDrawQueue)) + (glyphIndex * 0x1C);
                queue[1] = glyphIndex + 1;
                *((s32 *) render) = nameIndex;
                if ((*((s32 *) (glyphDef + 0x0C))) != 0)
                {
                  f24 = f28 / getPictureHeight(*((s32 *) (glyphDef + 0x0C)), *((s32 *) (glyphDef + 0x10)));
                  *((f32 *) (render + 0x10)) = f28 * (*((f32 *) (glyphDef + 4)));
                  *((f32 *) (render + 0x14)) = (f24 * (*((f32 *) (glyphDef + 4)))) * getPictureWidth(*((s32 *) (glyphDef + 0x0C)), *((s32 *) (glyphDef + 0x10)));
                  f24 = (*((f32 *) (glyphDef + 4))) * ((*((f32 *) (glyphDef + 0x18))) * f24);
                }
                else
                {
                  *((f32 *) (render + 0x14)) = f28 * (*((f32 *) (glyphDef + 4)));
                  *((f32 *) (render + 0x10)) = f28 * (*((f32 *) (glyphDef + 4)));
                }
                *((f32 *) (render + 4)) = f25;
                *((f32 *) (render + 8)) = f27 + (f30 * ((*((f32 *) (render + 0x10))) - f28));
                *((f32 *) (render + 0x0C)) = f31;
                *((s32 *) (render + 0x18)) = fontColor;
                if ((&sp8) != 0)
                {
                  sp8 = (*((f32 *) (render + 0x14))) + f24;
                }
                charStep = ((s32) strlen((const char *) (*((u8 **) glyphDef)))) + 1;
                break;
              }
            }
          }
          if (charStep > 0)
          {
            charIndex += charStep;
            f25 += sp8;
            continue;
          }
          start = (u8 *)&((TextEntry *) textQueueBase)[i].text[charIndex];
          c = start[0];
          if ((c & 0xF0) == 0xE0)
          {
            decoded = (((c & 0x0F) << 12) | ((start[1] & 0x3F) << 6)) | (start[2] & 0x3F);
            end = start + 3;
          }
          else if ((c & 0xE0) == 0xC0)
          {
            decoded = ((c & 0x1F) << 6) | (start[1] & ~0xC0);
            end = start + 2;
          }
          else
          {
            decoded = c & 0x7F;
            end = start + 1;
          }
          code = decoded;
          glyphOffset = code * 0x1C;
          glyphs = *((u8 **) (object + 0x10));
          f25 += record->kerning * (*((f32 *) (glyphs += glyphOffset)));
          f24 = f25 + (record->scale * (*((f32 *) (glyphs + 4))));
          charStep = end - start;
          if (code != 0x20)
          {
            ((void (*)(f32, f32, f32, f32, f32, s32, s32))updateDrawListActiveFlag)(f25, f27, lbl_8056368C, *((f32 *) (glyphs + 0x0C)), *((f32 *) (glyphs + 0x10)), *colorPtr, 0);
            glyphs = *((u8 **) (object + 0x10)) + glyphOffset;
            ((void (*)(f32, f32, f32, f32, f32, s32, s32))updateDrawListActiveFlag)(f24, f27, lbl_8056368C, *((f32 *) (glyphs + 0x14)), *((f32 *) (glyphs + 0x10)), *colorPtr, 0);
            glyphs = *((u8 **) (object + 0x10)) + glyphOffset;
            ((void (*)(f32, f32, f32, f32, f32, s32, s32))updateDrawListActiveFlag)(f25, f26, lbl_8056368C, *((f32 *) (glyphs + 0x0C)), *((f32 *) (glyphs + 0x18)), *colorPtr, 1);
            glyphs = *((u8 **) (object + 0x10)) + glyphOffset;
            ((void (*)(f32, f32, f32, f32, f32, s32, s32))updateDrawListActiveFlag)(f24, f26, lbl_8056368C, *((f32 *) (glyphs + 0x14)), *((f32 *) (glyphs + 0x18)), *colorPtr, 1);
          }
          charIndex += charStep;
          glyphs = *((u8 **) (object + 0x10)) + glyphOffset;
          f25 += record->scale * (*((f32 *) (glyphs + 4)));
          f25 += record->kerning * (*((f32 *) (glyphs + 8)));
        }
      }
      DrawList_endMeshPass();
    }
    DrawList_RestoreNormalMode();
    if (mode == 2)
    {
      clearPictureDrawQueue();
    }
    else
    {
      fn_80231780(0);
    }
  }
  *((s32 *) (((u8 *) (&lbl_8055F058)) + 4)) = 0;
}
#pragma dont_inline off
#pragma scheduling on
#pragma pop

/* Reset the on-screen text draw queue to empty by zeroing its entry count (gActiveFont + 4). */
/* Reset the on-screen text draw queue to empty by zeroing its entry count (gActiveFont + 4). */ void resetTextDrawQueue(void) {
    *(s32 *)((u8 *)&gActiveFont + 4) = 0;
}

/* Text draw settings kept inside a HUD/screen object; drawTextStyled and friends read
   these to draw a formatted string (see drawTextLine for the draw call itself). */
typedef struct {
    s32 font;        /* font context pointer, e.g. the "bigtext.gtx" one at bigTextFontHandle */
    s32 color;       /* RGBA pen colour, 0xFF000000 = shadowed text */
    s32 style;       /* layout flags passed to applyTextAlignmentOffset (wrap/spacing modes) */
    f32 scale;       /* text scale */
    f32 spacing;     /* extra horizontal scale used when measuring the string */
} TextDrawStyle;

#pragma push
#pragma processor 750
/* printf-style text draw for a screen object: formats `fmt` (plus the variadic
   arguments) into a scratch buffer and draws it at (x, y) with drawTextLine, using the
   font, colour, style flags, scale and spacing of the text settings record `style`.
   The fixed 1.0f (f32OneAlt) is the pen value drawTextLine's callers normally pass
   there. */
/* Format `fmt` into a scratch buffer and draw it at (x, y) with drawTextLine using the font/colour/style/scale/spacing of `style`. */ void drawTextStyled(TextDrawStyle *style, const char *fmt, f32 x, f32 y, ...) {
    char scratch[0x80];
    va_list args;

    va_start(args, y);
    vsprintf(scratch, fmt, args);
    drawTextLine(scratch, style->font, style->color, style->style, x, y,
                style->scale, f32OneAlt, style->spacing);
}
#pragma pop
extern s32 releaseFontBlockUse(s32);
extern void Abend_Log(const char *);
extern void Abend_Panic(const char *);
extern void *operatorNew(s32, const char *);
extern char fontNotFoundLogMsg[];
extern char gFontSystemDoubleInitMsg[];
extern char gFontTrackerAllocTag[];
typedef struct { const char *name; f32 scale; u8 pad[4]; s32 font; s32 glyph; f32 offset; } GlyphCommand;
typedef struct { u8 pad[0x10]; GlyphCommand *glyphs; } DrawContext;
