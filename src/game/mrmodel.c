// mrmodel — model resource (mrModelLoad/Unload/End, ModelInfo).
// Recovered TU window 0x802C5390..0x802C8238+thunk (see docs/attribution_analysis.md).
// Static-init thunk initModelDisplayStatics (+ .ctors slot 0x802ED5A4) remains in
// auto/text_802C8238_.c pending a promotion pass.
#include "types.h"
extern void clampTextureSlotWeight(int, void *, float, float);
extern void *getResourceData(int, int, u32 *, int *, u8 *, u8 *);
extern void Abend_Panic(const char *, ...);
extern void DCStoreRangeNoSync(const void *, u32);
extern void mrModelFixupResource(void *, int);
extern const char lbl_8034B2E8[];
extern const char lbl_8034B314[];
#pragma push
#pragma small_data off
extern void mrModelEmptyGroupHook(void);
extern void mrModelNoopGroupHook(void);
extern void drSetExtrudeScale(float);
#pragma pop
void VisitGroupIds(void *, void *);
extern int groupDrawMask;
void* MRModel_GetInstance(int);
int isPointInViewVolume(void*, unsigned char*, float*, float);
void MRModel_SubmitInstance(int, int, int, unsigned char, float);

extern int gModelMode;
extern void mrModelHookNoop(void);
int gDisplayEntryPool[4] = {0};
unsigned char gModelDetailLevelTable[72] = {0};
struct Entry16 {
    char data[16];
};
int gModelPool58[3] = {0};
int gModelInstances[3] = {0};
int gModelDisplayEntryPool[3] = {0};
int gModelNameOverrideTable[3] = {0};
#pragma push
#pragma small_data off
int gModelUnk88 = 0;
#pragma pop
extern const char lbl_8034B1D8[];
extern s8 gModelBatchActive;
extern s8 gModelDisplayDirty;
extern void DrawList_beginMode2Draw(int, void *);
extern int gxAllocTransformRecord(void *);
char *getTextureSlotName(char *);
int stricmp(const char *, const char *);
extern const char lbl_8034B3DC[];
extern const char lbl_8034B34C[];
int MRModel_ReleaseResource(int);
int DrawList_isOutsideScene(void);
int Abend_Log(const char *, int);
int MRModel_LoadModel(int);
int mrModelCreateInstance(int, int, int, int);
void MRModel_ReleaseInstance(int);
extern float *DrawList_getGlobalDrawDirection(void);
extern float lbl_80564EF4;
extern int isPointInViewVolumeNoDepth(void *, unsigned char *, float);

/* The model manager's tables, as the dispatch code below walks them.
 *
 * gModelInstances is the {count, capacity, base} of the model instances and
 * MRModel_GetInstance(id) returns base + id * 0x10, one ModelInstance.  Its groups are
 * the GroupEntry records listed by the {count, items} header at +0x04; the
 * instance's own 4x3 world matrix and view tolerance follow that header at
 * +0x1C and +0x20 (MRModel_SubmitInstanceAt transforms a caller's matrix into them).  Each
 * group holds the ModelElements of the model that belong to it, and an element
 * keeps one display-node pointer per instance from +0x14.  MRModel_LinkDisplayEntry links a
 * display entry into a node's list and MRModel_SubmitDisplayEntries sorts those entries and
 * submits them; gModelBatchActive says whether the caller is batching the submits
 * (beginModelBatch sets it, submitModelBatch clears it), and groupDrawMask is the mask of
 * group bits the caller wants drawn (MRModel_SubmitInstanceAt and MRModel_SubmitInstanceWithMask set it per
 * call). */
struct GroupList;
struct ElementList;
struct ModelInstance {
    int refCount;             /* +0x00 reference count, dropped by MRModel_ReleaseInstance */
    struct GroupList *groups; /* +0x04 the model resource the instance draws from */
    int nodeSlot;             /* +0x08 which of an element's node slots to link */
    char *groupPositions;     /* +0x0C per-group {position, tolerance} (the resource's SPHL chunk), or 0 */
};
struct GroupList {
    int count;                /* +0x00 */
    char *items;              /* +0x04 count GroupEntry records, 0x10 each */
};
struct GroupEntry {
    int bitIndex;             /* +0x00 this group's bit in the group mask groupDrawMask */
    int flags;                /* +0x04 bit 0: keep the caller's id in the entry */
    struct ElementList *elements; /* +0x08 the group's elements */
    int id;                   /* +0x0C stored in every entry made for the group */
};
struct ElementList {
    int count;                /* +0x00 */
    char *items;              /* +0x04 pointers to the group's ModelElements */
};
struct ModelElement {
    unsigned int type;        /* +0x00; the instance's node slots follow at +0x14 */
};

/* One 0x14-byte display entry, linked into a model display node's chain by
 * MRModel_LinkDisplayEntry: the surface state packet to draw, the status and
 * transform to apply, the caller's entry id and the next entry. */
struct DisplayEntry {
    int surface;               /* +0x00 surface state packet, drawn by drRenderSurface */
    unsigned char status;      /* +0x04 status byte passed to mrModelStatusHook */
    char pad_05[3];
    int transformId;           /* +0x08 transform record applied by gxApplyTransformRecord */
    int entryId;               /* +0x0C caller's entry id, -1 when the group drops it */
    struct DisplayEntry *next; /* +0x10 next entry in the chain */
};

/* One model display node: the texture slot it draws with and the chain of
 * display entries linked into it by MRModel_LinkDisplayEntry. */
struct DisplayNode {
    int textureSlot;             /* +0x00 texture slot selected for the draw */
    int field_04;                /* +0x04 not used here */
    struct DisplayEntry *entries;/* +0x08 head of the display entry chain */
};

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma push
#pragma scheduling off
/* Return the 0x10-byte ModelInstance record with the given id from the model manager's instance table. */
void *MRModel_GetInstance(int instanceId) {
    u32 instances = *(u32 *)((char *)gModelInstances + 8);
    return (void *)(instances + (instanceId << 4));
}
#pragma scheduling off
/* Return the group list (+0x4) of a model instance by id from the instance table's 0x10-byte records. */ /* Return the group list (ModelInstance.groups, +0x04) of the model instance with the given id. */ int MRModel_GetInstanceGroupList(instanceId)
int instanceId;
{
    /* Return the group list (+0x4) of a model instance by id, from the instance table's 0x10-byte records. */
    int *instances = *(int * volatile *)((char *)gModelInstances + 8);
    return *(int *)((char *)instances + (instanceId << 4) + 4);
}
#pragma scheduling invalid_target
/* Link one display entry into displayNode's chain: take the next record from the
 * gDisplayEntryPool pool, fill it with the group's surface id, status, transform and
 * (when the group keeps caller ids) the entry id, then push it on the node's list. */
void MRModel_LinkDisplayEntry(void *group, void *displayNode, int xform, int callerId, signed char statusByte) {
    struct DisplayEntry *entry;
    if (gDisplayEntryPool[0] < gDisplayEntryPool[1]) {
        entry = (struct DisplayEntry *)gDisplayEntryPool[2] + gDisplayEntryPool[0]++;
    } else {
        entry = 0;
    }
    if (entry == 0)
        return;
    entry->surface = *(int *)((char *)group + 12);
    entry->status = statusByte;
    entry->transformId = xform;
    if ((*(unsigned int *)((char *)group + 4) & 1) != 0)
        entry->entryId = callerId;
    else
        entry->entryId = -1;
    entry->next = *(struct DisplayEntry **)((char *)displayNode + 8);
    *(struct DisplayEntry **)((char *)displayNode + 8) = entry;
}
/* Empty the display-entry pool by resetting its used-count (gDisplayEntryPool[0]) to zero. */ void mrModelResetDisplayEntries(void) {
    /* Reset the used-count at +0 of the display entry pool gDisplayEntryPool, emptying it. */
    gDisplayEntryPool[0] = 0;
}
#pragma dont_inline off

#pragma scheduling on
/* qsort comparator for model display entries: sort by detail level (short at +6), breaking ties by case-insensitive texture name. */
/* qsort comparator: order display entries by detail level (short at +6), ties by case-insensitive texture name. */ int mrModelCompareDisplayEntries(void **leftEntryPtr, void **__restrict rightEntryPtr) {
    void *rightEntry = *rightEntryPtr;
    void *leftEntry = *leftEntryPtr;
    short rightDetail = *(short *)((char *)rightEntry + 6);
    short leftDetail = *(short *)((char *)leftEntry + 6);
    if (leftDetail != rightDetail) return leftDetail - rightDetail;
    return stricmp(getTextureSlotName(*(char **)leftEntry), getTextureSlotName(*(char **)rightEntry));
}
/* Return the 8-byte {items, count} display record for 1-based detail level (1..9) in gModelDetailLevelTable. */
void *MRModel_GetDetailLevelRecord(int level) { return (void *)(gModelDetailLevelTable + (level - 1) * 8); }

/* Return bits 8-15 (the second byte) of the given value as an unsigned byte. */
/* Return the detail level packed in bits 8-15 (the second byte) of a display entry's level field. */ unsigned char getDetailLevel(unsigned int value) { return (unsigned char)(value >> 8); }

#pragma scheduling invalid_target
#pragma dont_inline on
#pragma use_lmw_stmw off
void mrModelSortDisplayEntries(void) {
    extern int lbl_804C1390[];
    extern int gModelDisplayEntryPool[];
    extern s8 gModelDisplayDirty;
    extern void qsort(void *, unsigned int, unsigned int, int (*)(void *, void *));
    int level;
    int sourceOffset;
    int sourceIndex;
    int itemIndex;
    int count;
    register int itemOffset;
    void *table;
    void **list;

    if (*(volatile unsigned char *)&gModelDisplayDirty == 0)
        return;
    lbl_804C1390[0] = 0;
    for (sourceIndex = 0;
         sourceIndex < gModelDisplayEntryPool[0];
         sourceIndex++) {
        void *entry = (char *)(void *)(unsigned long)gModelDisplayEntryPool[2] + sourceIndex * 0x10;
        if (*(unsigned short *)((char *)((char *)(void *)(unsigned long)gModelDisplayEntryPool[2] + sourceIndex * 0x10) + 4) != 0) {
            int *slot;
            if (lbl_804C1390[0] < lbl_804C1390[1]) {
                slot = (int *)lbl_804C1390[2] + lbl_804C1390[0]++;
            } else {
                slot = 0;
            }
            if (slot)
                *slot = (int)entry;
        }
    }

    list = (void **)lbl_804C1390;
    count = lbl_804C1390[0];
    qsort((void *)list[2], count, 4, (int (*)(void *, void *))mrModelCompareDisplayEntries);
    level = 1;
    table = MRModel_GetDetailLevelRecord(level);
    *(void **)table = (void *)list[2];
    for (itemIndex = 0, itemOffset = 0;
         itemIndex < lbl_804C1390[0];
         itemOffset += 4, itemIndex++) {
        void *entry = *(void **)((char *)list[2] + itemOffset);
        while (level < ((int (*)(unsigned int))getDetailLevel)(*(short *)((char *)entry + 6)) && level <= 9) {
            level++;
            count = (int)((char *)list[2] + itemOffset -
                          (char *)*(void **)table) / 4;
            *(int *)((char *)table + 4) = count;
            table = MRModel_GetDetailLevelRecord(level);
            *(void **)table = (char *)list[2] + itemOffset;
        }
    }
    count = (int)((char *)(void *)lbl_804C1390[2] +
                  lbl_804C1390[0] * 4 - (char *)*(void **)table) / 4;
    *(int *)((char *)table + 4) = count;
    while (++level <= 9) {
        table = MRModel_GetDetailLevelRecord(level);
        *(int *)((char *)table + 4) = 0;
    }
    *(volatile unsigned char *)&gModelDisplayDirty = 0;
}
#pragma use_lmw_stmw on
#pragma dont_inline reset
#pragma scheduling on

extern void DrawList_setupMode2(int);
extern void DrawList_RestoreNormalMode(void);
extern void gxApplyTransformRecord(int);
extern void drRenderSurface(int);
extern void StackAlloc_applyCurrent(void);
extern void mrModelStatusHook(unsigned char);
extern int gModelInstances[];
/* Submit one model display node: select its texture slot and draw mode, apply
 * and draw each entry of its chain, then restore normal mode and clear the chain. */
void MRModel_SubmitDisplayNode(struct DisplayNode *displayNode) {
    struct DisplayEntry *entry;
    if (displayNode->entries != 0) {
        DrawList_setupMode2(displayNode->textureSlot);
        entry = displayNode->entries;
        while (entry != 0) {
            gxApplyTransformRecord(entry->transformId);
            if ((unsigned int)(entry->entryId + 0x10000) != 0xFFFF) {
                StackAlloc_applyCurrent();
            }
            mrModelStatusHook(entry->status);
            drRenderSurface(entry->surface);
            entry = entry->next;
        }
        DrawList_RestoreNormalMode();
        displayNode->entries = 0;
    }
}

extern void mrModelSortDisplayEntries(void);
extern int lbl_804C1390[];
#pragma dont_inline on
#pragma dont_inline on
/* Submit the display entries of one detail level (sortGroup 1..9) or of every
 * level (sortGroup 0) to the draw list: rebuild the sorted entry pool first, then
 * hand each entry's node chain to MRModel_SubmitDisplayNode, and notify the status hook once. */
void MRModel_SubmitDisplayEntries(int sortGroup) {
    int itemCount;
    void **entries;
    int index;
    mrModelSortDisplayEntries();
    if (sortGroup > 0) {
        void *levelRecord = MRModel_GetDetailLevelRecord(sortGroup);
        entries = *(void ***)levelRecord;
        itemCount = *(int *)((char *)levelRecord + 4);
    } else {
        itemCount = lbl_804C1390[0];
        entries = *(void ***)(lbl_804C1390 + 2);
    }
    for (index = 0; index < itemCount; index++) {
        MRModel_SubmitDisplayNode(entries[index]);
    }
    mrModelStatusHook(1);
}
#pragma dont_inline reset

/* No-op default lookup hook for model-element display data, called through a
 * (void *(*)(void *)) cast with a group entry's id at the MRModel_SubmitInstance /
 * fn_802C58FC submit paths. It returns without touching any register, so the id
 * passes straight through as the data pointer handed to clampTextureSlotWeight. */
/* No-op default display-data lookup hook in the MRModel submit paths; returns the id unchanged as the data pointer. */ void noopModelDisplayDataLookup(void) { }

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline MRModel_LinkDisplayEntry
/* Submit one model instance: link a display entry for every visible group element, then sort and submit unless batching. */ void MRModel_SubmitInstance(int instanceId, int transformId, int entryId, unsigned char status, float distance) {
    extern int groupDrawMask;
    extern s8 gModelBatchActive;
    extern void mrModelResetDisplayEntries(void);
    extern void MRModel_SubmitDisplayEntries(int);
    extern void noopModelDisplayDataLookup(void);
    extern void clampTextureSlotWeight(int, void *, float, float);
    extern int isPointInViewVolumeNoDepth(void *, unsigned char *, float);

    struct ModelInstance *instance;
    unsigned char entryStatus;
    int j;
    struct ElementList *elementList;
    int groupOffset;
    int nodeSlotOffset;
    int elementOffset;
    struct GroupList *groups;
    int i;
    struct GroupEntry *entry;

    instance = (struct ModelInstance *)MRModel_GetInstance(instanceId);
    groups = instance->groups;
    if ((u8)gModelBatchActive == 0) {
        mrModelResetDisplayEntries();
    }
    nodeSlotOffset = instance->nodeSlot << 2;
    for (i = 0, groupOffset = 0; i < groups->count; groupOffset += 0x10, i++) {
        int bitIndex;
        entry = (struct GroupEntry *)(groups->items + groupOffset);
        bitIndex = entry->bitIndex;
        if (groupDrawMask & (1 << bitIndex)) {
            unsigned char groupStatus = status;
            char *positions = instance->groupPositions;
            if (positions == 0 || isPointInViewVolumeNoDepth(positions + groupOffset, &groupStatus, *(float *)(positions + groupOffset + 12)) != 0) {
                entryStatus = groupStatus;
                elementList = entry->elements;
                for (j = 0, elementOffset = 0; j < elementList->count; elementOffset += 4, j++) {
                    int draw = 0;
                    struct ModelElement *modelElem = (struct ModelElement *)*(void **)(elementList->items + elementOffset);
                    unsigned int type = modelElem->type;
                    if (type < 13) {
                        int otherPass;
                        draw = 1;
                        switch (type) {
                        case 4:
                        case 6:
                        case 9:
                        case 11:
                            otherPass = 1;
                            break;
                        default:
                            otherPass = 0;
                            break;
                        }
                        if (otherPass) draw = 0;
                    }
                    if (draw) {
                        void *displayNode = *(void **)(nodeSlotOffset + (int)modelElem + 0x14);
                        void *lookupData;
                        ((void (*)(void *, void *, int, int, int))MRModel_LinkDisplayEntry)(entry, displayNode, transformId, entryId, entryStatus);
                        lookupData = ((void *(*)(void *))noopModelDisplayDataLookup)((void *)entry->id);
                        clampTextureSlotWeight(*(int *)displayNode, lookupData, distance, *(float *)((char *)lookupData + 0x18));
                    }
                }
            }
        }
    }
    if ((u8)gModelBatchActive == 0) {
        MRModel_SubmitDisplayEntries(-1);
    }
}
#pragma push
#pragma use_lmw_stmw off
/* Resolve a resource name through gModelNameOverrideTable: bounded-copy the matching (name, id) entry's replacement into outName, or the original lookupName when there is no match. */ /* Resolve a resource name through the model name-override table gModelNameOverrideTable, bounded-copying the matching replacement (or the original lookupName) into outName. */ void resolveModelResourceName(char *outName, int maxLen, const char *lookupName, int id) {
    /* Resolve a resource name through the (name,id) override table, bounded-copying
       the replacement into outName, or the original name when there is no override. */
    int entryByteOffset;
    int entryIndex;
    char *overrideRecord;
    register const unsigned char *copySource;
    unsigned char ch;
    entryIndex = 0;
    entryByteOffset = 0;
    goto table_check;
table_loop:
    overrideRecord = (char *)(unsigned long)gModelNameOverrideTable[2] + entryByteOffset;
    if (stricmp(lookupName, overrideRecord) == 0) {
        if (id == *(int *)(overrideRecord + 0x10)) {
            copySource = (const unsigned char *)(overrideRecord + 0x14);
            goto copy_body;
copy_check:
            if (--maxLen <= 0) {
                outName[-1] = 0;
                goto done;
            }
copy_body:
            ch = *copySource++;
            *outName++ = ch;
            if ((signed char)ch == 0) goto done;
            goto copy_check;
        }
    }
table_next:
    entryByteOffset += 0x2C;
    entryIndex++;
table_check:
    if (entryIndex < gModelNameOverrideTable[0]) goto table_loop;
    else goto fallback_copy;
fallback_copy:
    goto fallback_body;
fallback_check:
    if (--maxLen <= 0) {
        outName[-1] = 0;
        goto done;
    }
fallback_body:
    ch = *lookupName++;
    *outName++ = ch;
    if ((signed char)ch == 0) goto done;
    goto fallback_check;
done:
    return;
}
#pragma pop
/* Combine two byte values into a 16-bit key: high in the upper byte, low in the lower. */
/* Combine two bytes into a 16-bit key, with the high byte first. */ u16 packU16Key(int high, int low) {
    return (u16)((high << 8) | low);
}

#pragma scheduling invalid_target
/* Find a live display entry matching (k0,k1,k2) or allocate a free/new slot for it, bumping its refcount. */ void *MRModel_GetTextureNode(int k0, int k1, u16 k2) {
    struct Entry {
        s32 key0;
        u16 refs;
        s16 key2;
        s32 reserved;
        s32 key1;
    };
    struct Entry *entry;
    register s32 savedArg0 = k0;
    s32 count = gModelDisplayEntryPool[0];
    struct Entry *match = 0;
    struct Entry *freeEntry = 0;
    int one = 1;
    int zero = 0;
    struct Entry *base;
    s32 next;
    s32 i;

    entry = (struct Entry *)(unsigned long)gModelDisplayEntryPool[2];
    for (i = count; i > 0; i--, entry++) {
        if (entry->refs != 0) {
            if (entry->key1 == k1 && entry->key2 == k2 && entry->key0 == k0) {
                match = entry;
                break;
            }
        } else {
            freeEntry = entry;
        }
    }

    if (match == 0) {
        if (freeEntry == 0) {
            if (count < gModelDisplayEntryPool[1]) {
                freeEntry = *(struct Entry * volatile *)&gModelDisplayEntryPool[2] + (*(volatile int *)&gModelDisplayEntryPool[0])++;
            } else {
                freeEntry = 0;
            }
            if (freeEntry == 0) {
                Abend_Panic(lbl_8034B1D8);
            }
        }
        freeEntry->key0 = savedArg0;
        freeEntry->refs = zero;
        match = freeEntry;
        freeEntry->key2 = k2;
        freeEntry->reserved = zero;
        freeEntry->key1 = k1;
        gModelDisplayDirty = one;
    }

    match->refs++;
    return match;
}
/* One model display-node entry from the pool at gModelDisplayEntryPool: key0 is the
 * texture slot whose reference the node holds, refs counts its users and key2
 * is the detail level; the level-sorted display lists are rebuilt when refs
 * drops to zero. */
struct ModelDisplayNode {
    s32 key0;     /* +0x00 texture slot id, released through releaseTextureRef */
    u16 refs;     /* +0x04 reference count */
    s16 key2;     /* +0x06 detail level */
    s32 reserved; /* +0x08 */
    s32 key1;     /* +0x0C */
};
extern void releaseTextureRef(int);
extern s8 gModelDisplayDirty;
/* Release one reference to a model display node: drop its texture slot and
 * decrement its refcount, marking the level-sorted display lists dirty when
 * the count reaches zero. */
void ModelDisplayNode_release(int *displayNode) {
    u16 refCount;
    releaseTextureRef(((struct ModelDisplayNode *)displayNode)->key0);
    refCount = ((struct ModelDisplayNode *)displayNode)->refs;
    refCount--;
    ((struct ModelDisplayNode *)displayNode)->refs = refCount;
    if (refCount == 0) {
        gModelDisplayDirty = 1;
    }
}

#pragma scheduling invalid_target
/* Build the 16-bit texture-cache sub-key: the fixed (5, 0x64) tag from the u16
 * packer, plus the doubled base id and the difference flag's low 16 bits. */
/* Build the 16-bit texture-cache sub-key used to distinguish texture variants: the fixed 0x0564 tag, the doubled base id, and the low 16 bits of the difference flag. */ u16 buildTextureSubKey(int baseId, int diffFlag) {
    return (((int (*)(int, int))packU16Key)(5, 0x64) - -((baseId * 2) & 0xFFFE)) + (diffFlag & 0xFFFF);
}
#pragma scheduling on
extern int RegisterTextureByName(void *, int);
extern void *MRModel_GetTextureNode(int, int, u16);
#pragma push
#pragma small_data off
extern int sZOnlyTexName[];
#pragma push
#pragma small_data off
#pragma scheduling invalid_target
/* Resolve a texture-only element's "zonly.tex" reference into a model texture node handle and store it in the element's node slot. */
/* Resolve a texture-only element's texture reference into a model texture node handle and store it in the element's node slot. */ void MRModel_LinkTextureNode(int *element, int slot, int textureItems) {
    int baseId = *element;
    int textureHandle = RegisterTextureByName(sZOnlyTexName, 0);
    int *sourceTexNode = *(int **)((char *)textureItems + slot * 4 + 0x14);
    s16 textureRef = *(s16 *)((char *)sourceTexNode + 6);
    u16 nodeKey = textureRef - 1;
    *(int *)((char *)element + slot * 4 + 0x14) =
        (int)MRModel_GetTextureNode(textureHandle, baseId, nodeKey);
}
#pragma pop
extern int isResourceRegistered(char *);
extern void boundedSprintf(char *, int, const char *, ...);
extern int registerTexture(char *, int);
extern int getTextureSlotDiffFlag(void);
extern int TextureSlot_getWrapMode(void);
extern int getTextureSlotFilter(int);
__declspec(section ".sdata") extern const char lbl_8055D010[];
/* Resolve an item's texture resource name (optionally with a numbered suffix),
 * register that texture, and store the resulting texture-cache handle in the
 * item's per-slot handle array (+0x14 + slot*4).  The 16-bit sub-key that
 * distinguishes texture variants is built either from the model's difference
 * flag or from the slot's filter and the global wrap mode. */
void registerItemTexture(void *item, int slot, int subKeyKind, int suffix) {
    char resName[0x100];
    char suffixedName[0x100];
    int secondKey;
    int baseId;
    int textureIndex;
    u16 subKey;

    resolveModelResourceName(resName, 0x100, (char *)item + 4, slot);
    if (suffix != 0) {
        boundedSprintf(suffixedName, 0x100, lbl_8055D010, suffix, resName);
        if (isResourceRegistered(suffixedName) != 0) {
            char *src = suffixedName;
            int count = 0x100;
            char *dst = resName;
            while (*dst++ = *src++) {
                if (--count <= 0) {
                    dst[-1] = '\0';
                    break;
                }
            }
        }
    }
    baseId = *(int *)item;
    textureIndex = registerTexture(resName, baseId);
    if (subKeyKind != 0) {
        subKey = buildTextureSubKey(baseId, getTextureSlotDiffFlag());
    } else {
        secondKey = TextureSlot_getWrapMode();
        subKey = packU16Key(getTextureSlotFilter(textureIndex), secondKey);
    }
    *(int *)((char *)item + slot * 4 + 0x14) = (int)MRModel_GetTextureNode(textureIndex, baseId, subKey);
}

/* Iterate over all 0x10-byte GroupEntry records in a model's GroupList and
 * invoke callback with each group's id (+0x0C). */
/* Visit every GroupEntry in a model's GroupList, calling groupHook with each group's id (+0x0C). */ void VisitGroupIds(void *groupList, void *groupHook) {
    int offset = 0;
    int index = 0;
    while (index < ((struct GroupList *)groupList)->count) {
        void *entries = ((struct GroupList *)groupList)->items;
        int groupId = ((struct GroupEntry *)((char *)entries + offset))->id;
        ((void (*)(int))groupHook)(groupId);
        offset += sizeof(struct GroupEntry);
        index += 1;
    }
}

void MRModel_ReleaseCallback(void *ownerPtr, void *groupList) {
    /* Release callback for a model resource: when its reference count reaches zero,
       walk the resource's group list with the no-op hook mrModelNoopGroupHook. ownerPtr is unused. */
    void *groupHook = mrModelNoopGroupHook;
    ((void (*)(void *, void *))VisitGroupIds)(groupList, groupHook);
}

#pragma pop
s32 FindTaggedResourceChunk(void *, u32);

#define SPHL_CHUNK_TAG 0x5350484C /* 'SPHL' tagged chunk of a model resource */

/* Return a pointer to a model resource's 'SPHL' chunk data (the chunk entry
 * plus 8 bytes), or 0 when the chunk is absent. */
/* Return a pointer to a model resource's 'SPHL' chunk data (chunk entry + 8), or 0 if absent. */ s32 getModelSPHLChunkPointer(void *modelResource) {
    char *chunk = (char *)FindTaggedResourceChunk(modelResource, SPHL_CHUNK_TAG);
    if (chunk != 0) {
        return (s32)(chunk + 8);
    }
    return 0;
}

#pragma scheduling invalid_target
/* Find the first chunk in a resource's tagged list (count at +0x10, chunk-pointer array at +0x14) whose leading tag word matches tag; return the chunk pointer or 0. */ /* Find the first chunk in a resource's tagged list (count at +0x10, chunk-pointer array at +0x14) whose leading tag word matches tag; return the chunk pointer or 0. */ s32 FindTaggedResourceChunk(void *resource, u32 tag) {
    /* Searches the resource's tagged chunk list for an entry whose first field matches tag and returns it, or 0 if not found. */
    s32 count = *(s32 *)((char *)resource + 0x10);
    u32 *result = NULL;
    s32 i;
    for (i = 0; count > i; i++) {
        u32 *entry = *(u32 **)(*(char **)((char *)resource + 0x14) + i * 4);
        if (*entry == tag) {
            result = entry;
            break;
        }
    }
    return (s32)result;
}
/* Find the display-node entry in the pool (gModelDisplayEntryPool) with refs != 0 and key0 == textureSlotId; NULL if none. */ void *MRModel_FindDisplayNode(int textureSlotId) {
    /* Find the active model display node (refs != 0) whose texture-slot key0 matches textureSlotId; return the node or NULL. */
    int count = gModelDisplayEntryPool[0];
    struct ModelDisplayNode *node = (struct ModelDisplayNode *)(unsigned long)gModelDisplayEntryPool[2];
    int i;
    for (i = 0; i < count; i++, node++) {
        if (node->refs != 0 && node->key0 == textureSlotId) {
            return node;
        }
    }
    return 0;
}

extern void *operatorNewArray(int, void *);
extern void *constructNewArray(void *, void *, void *, int, int);
extern char jumptable_8034B1B8[];
extern void ModelDisplayNode_PoolInit(void *);
extern void MRModel_InitDisplayEntryRefCount(s32 *);
#pragma push
#pragma scheduling on
#pragma optimize_for_size on
void MRModel_initEntryPools(void) {
    char *jumpTable = jumptable_8034B1B8;
    void *memory;

    gModelInstances[1] = 0x280;
    memory = operatorNewArray(0x2810, jumpTable + 0x44);
    gModelInstances[2] = (int)constructNewArray(memory, (void (*)(void *))MRModel_InitDisplayEntryRefCount, 0, 0x10, 0x280);
    gModelInstances[0] = 0;

    gDisplayEntryPool[1] = 0x800;
    gDisplayEntryPool[2] = (int)operatorNewArray(0xA000u, jumpTable + 0x58);
    gDisplayEntryPool[0] = 0;

    gModelDisplayEntryPool[1] = 0x400;
    memory = operatorNewArray(0x4010, jumpTable + 0x70);
    gModelDisplayEntryPool[2] = (int)constructNewArray(memory, (void (*)(void *))ModelDisplayNode_PoolInit, 0, 0x10, 0x400);
    gModelDisplayEntryPool[0] = 0;

    gModelPool58[1] = 0x400;
    gModelPool58[2] = (int)operatorNewArray(0x1000, jumpTable + 0x80);
    gModelPool58[0] = 0;

    gModelNameOverrideTable[1] = 0x80;
    gModelNameOverrideTable[2] = (int)operatorNewArray(0x1600, jumpTable + 0x90);
    gModelNameOverrideTable[0] = 0;

    gModelUnk88 = -1;
    gModelMode = 1;
}
#pragma pop
/* Initialize a fresh ModelDisplayNode from the pool: zero its reference count. */
void ModelDisplayNode_PoolInit(void *entry) {
    ((struct ModelDisplayNode *)entry)->refs = 0;
}

/* Pool init callback: zero the ref-count (first word) of each 0x10-byte
 * MRModel display entry when the sublist is constructed. */
/* Pool init callback: zero the ref-count (first word) of each 0x10-byte MRModel display entry when the sublist is constructed. */ void MRModel_InitDisplayEntryRefCount(s32 *entry) {
    *entry = 0;
}

extern void freeNewArrayBlock(void *);
extern void MRModel_GetResourceName(void *);
extern const char mrModelEndNotDestroyedMsg[];
extern const char mrModelEndUnfreedNameMsg[];
extern int (*fn_802E30C8_varargs)(const char *, ...);

struct SubList {
    int count;
    int capacity;
    void *buf;
};

struct MasterList {
    struct SubList list0;
    char pad0[0x58 - 0xC];
    struct SubList list58;
    struct SubList list64;
    struct SubList list70;
    struct SubList list7C;
    int unk88;
};

#define fn_802C6080_free1(list) do { \
    freeNewArrayBlock((list)->buf); \
    (list)->buf = 0; \
    (list)->capacity = 0; \
    (list)->count = 0; \
} while (0)

#define fn_802C6080_free2(list) do { \
    void *buf = (list)->buf; \
    if (buf != 0) { \
        freeNewArrayBlock((char *)buf - 0x10); \
    } \
    (list)->count = 0; \
    (list)->buf = 0; \
    (list)->capacity = 0; \
} while (0)
#pragma push
#pragma opt_propagation on
/* Shut down the model manager: log every model instance still alive (leaked), then free all of its pools and clear their {count, capacity, base} headers. */ void mrModelEnd(void) {
    int instanceId;
    void *buf;

    for (instanceId = 0; instanceId < gModelInstances[0]; instanceId++) {
        if (*(int *)((char *)gModelInstances[2] + instanceId * 0x10) > 0) {
            ((void (*)(const char *, ...))Abend_Log)(mrModelEndNotDestroyedMsg, instanceId);
            ((void (*)(const char *, ...))Abend_Log)(mrModelEndUnfreedNameMsg, ((int (*)(int))MRModel_GetResourceName)(instanceId));
        }
    }

    freeNewArrayBlock((void *)gModelNameOverrideTable[2]);
    gModelNameOverrideTable[2] = 0;
    gModelNameOverrideTable[1] = 0;
    gModelNameOverrideTable[0] = 0;

    buf = (void *)gModelDisplayEntryPool[2];
    if (buf != 0) {
        freeNewArrayBlock((char *)buf - 0x10);
    }
    gModelDisplayEntryPool[0] = 0;
    gModelDisplayEntryPool[2] = 0;
    gModelDisplayEntryPool[1] = 0;

    freeNewArrayBlock((void *)gModelPool58[2]);
    gModelPool58[2] = 0;
    gModelPool58[1] = 0;
    gModelPool58[0] = 0;

    freeNewArrayBlock((void *)gDisplayEntryPool[2]);
    gDisplayEntryPool[2] = 0;
    gDisplayEntryPool[1] = 0;
    gDisplayEntryPool[0] = 0;

    buf = (void *)gModelInstances[2];
    if (buf != 0) {
        freeNewArrayBlock((char *)buf - 0x10);
    }
    gModelInstances[0] = 0;
    gModelInstances[2] = 0;
    gModelInstances[1] = 0;
}
#pragma pop
extern void mrRelocatePointer(s32 *value, s32 delta);
extern void mrRelocateEntryPtr(s32 *value, s32 delta);
extern void mrRelocateEntryPtrNullSafe(s32 *value, s32 delta);
extern void drLoadSurface(unsigned char *arg0, s32 arg1, s32 arg2);
static inline void mr_swap4(unsigned char *q) {
    unsigned char t = q[0]; q[0] = q[3]; q[3] = t;
    t = q[1]; q[1] = q[2]; q[2] = t;
}
#define SW4(p, o) do { \
    unsigned char t = (p)[o]; (p)[o] = (p)[(o)+3]; (p)[(o)+3] = t; \
    t = (p)[(o)+1]; (p)[(o)+1] = (p)[(o)+2]; (p)[(o)+2] = t; \
} while (0)
extern char lbl_8034B2BC[];
extern void mrRelocateTablePtr(s32 *, s32);
extern void mrRelocateResourcePtr(s32 *, s32);
extern void mrModelRelocateEmbeddedPtr(s32 *, s32);
extern void mrRelocateSubtablePtr(s32 *, s32);
extern void mrRelocateResourcePtrAlt(s32 *, s32);
#pragma opt_lifetimes off
void mrModelFixupResource(void *arg0, int arg1)
{
  unsigned char *p = (unsigned char *) arg0;
  unsigned char *base;
  s32 t2;
  s32 t3;
  s32 t5;
  s32 t6;
  s32 t8;
  s32 t9;
  s32 t10;
  s32 t14;
  s32 t15;
  s32 t16;
  s32 t17;
  s32 t26;
  s32 t18;
  s32 t19;
  s32 t22;
  s32 t20;
  s32 t23;
  s32 t24;
  s32 t25;
  s32 t28;
  s32 s6;
  s32 __repair_t15_1;
  s32 s9;
  s32 s12;
  unsigned int s13;
  s32 s14;
  s32 s15;
  s32 s16;
  s32 s17;
  s32 s18;
  s32 t0;
  s32 s19;
  s32 s20;
  s32 s21;
  int i;
  int j_1;
  int j;
  int k;
  int tag;
  unsigned char pad;
  int ctr;
  int ctr_0x4D52424E;
  int sp10;
  int sp8;
  int spC;
  int k_1;
  unsigned char *q2;
  (void) arg1;
  if ((*((unsigned int *) p)) >= 0x3E80)
  {
 do { return; } while (0);
  }
  if ((*((unsigned int *) (p + 0x10))) < 0x3E80)
  {
    return;
  }
  t0 = p[0xE];
  sp10 = (0, t0);
  t2 = p[0x1B];
  sp8 = t2;
  t2 = sp8;
  t3 = p[0x1A];
  t15 = p[0x19];
  spC = t3;
  t3 = spC;
  t28 = p[0];
  p[0xD] = t0;
  t0 = p[1];
  p[0x18] = t2;
  t20 = p[5];
  t26 = p[0x10];
  t10 = p[6];
  t2 = p[4];
  t9 = p[0x13];
  t19 = p[0x11];
  t8 = p[0x12];
  t25 = p[0x14];
  t18 = p[0x15];
  t24 = p[8];
  t17 = p[9];
  t23 = p[0xC];
  t14 = p[0xF];
  p[3] = t28;
  p[0] = p[3];
  p[1] = p[2];
  p[2] = t0;
  p[4] = p[7];
  p[7] = t2;
  p[5] = t10;
  p[6] = t20;
  p[0x10] = t9;
  p[0x13] = t26;
  p[0x11] = t8;
  p[0x12] = t19;
  p[0x14] = p[0x17];
  p[0x16] = t18;
  p[0x17] = t25;
  p[0x15] = p[0x16];
  p[8] = p[0xB];
  p[0xB] = t24;
  p[9] = p[0xA];
  p[0xA] = t17;
  p[0xC] = p[0xF];
  p[0xF] = t23;
  t16 = p[0xD];
  p[0xE] = t16;
  t22 = p[0x18];
  p[0x1B] = t22;
  p[0x19] = t3;
  p[0x1A] = t15;
  __repair_t15_1 = p[0x1C];
  p[0x1C] = p[0x1F];
  p[0x1F] = __repair_t15_1;
  t15 = p[0x1D];
  p[0x1D] = p[0x1E];
  p[0x1E] = t15;
  t15 = p[0x20];
  p[0x20] = p[0x23];
  p[0x23] = t15;
  t15 = p[0x21];
  p[0x21] = p[0x22];
  p[0x22] = t15;
  t15 = p[0x24];
  p[0x24] = p[0x27];
  p[0x27] = t15;
  s6 = p[0x25];
  p[0x25] = p[0x26];
  p[0x26] = s6;
  s6 = p[0x28];
  p[0x28] = p[0x2B];
  p[0x2B] = s6;
  s6 = p[0x29];
  p[0x29] = p[0x2A];
  p[0x2A] = s6;
  s9 = p[0x2C];
  p[0x2C] = p[0x2F];
  p[0x2F] = s9;
  s9 = p[0x2D];
  p[0x2D] = p[0x2E];
  p[0x2E] = s9;
  s9 = p[0x30];
  p[0x30] = p[0x33];
  p[0x33] = s9;
  s12 = p[0x31];
  p[0x31] = p[0x32];
  p[0x32] = s12;
  s13 = p[0x34];
  p[0x34] = p[0x37];
  p[0x37] = s13;
  s14 = p[0x35];
  p[0x35] = p[0x36];
  p[0x36] = s14;
  s15 = p[0x38];
  p[0x38] = p[0x3B];
  p[0x3B] = s15;
  s16 = p[0x39];
  p[0x39] = p[0x3A];
  p[0x3A] = s16;
  s17 = p[0x3C];
  p[0x3C] = p[0x3F];
  p[0x3F] = s17;
  s18 = p[0x3D];
  p[0x3D] = p[0x3E];
  p[0x3E] = s18;
  s19 = p[0x40];
  p[0x40] = p[0x43];
  p[0x43] = s19;
  s20 = p[0x41];
  p[0x41] = p[0x42];
  p[0x42] = s20;
  s21 = p[0x44];
  p[0x44] = p[0x47];
  p[0x47] = s21;
  p[0x45] = p[0x46];
  mrRelocatePointer((s32 *) (p + 4), (s32) arg0);
  base = *((unsigned char **) (p + 4));
  i = 0;
  while (0 < (*((int *) p)))
  {
    unsigned char *e = base + (i * 0x10);
    SW4(e, 0);
    SW4(e, 4);
    SW4(e, 8);
    SW4(e, 0xC);
    mrRelocateEntryPtr((s32 *) (e + 0xC), (s32) arg0);
    drLoadSurface(*((unsigned char **) (e + 0xC)), (s32) arg0, arg1);
    mrRelocateEntryPtrNullSafe((s32 *) (e + 8), (s32) arg0);
    i++;
  }

  mrRelocateTablePtr((s32 *) (p + 0x14), (s32) arg0);
  {
    for (j_1 = 0; j_1 < (*((int *) (p + 0x10))); j_1++)
    {
      unsigned char *r = (unsigned char *) ((*((u32 *) (p + 0x14))) + (j_1 * 4));
      unsigned char *q;
      SW4(r, 0);
      mrRelocateResourcePtr((s32 *) r, (s32) arg0);
      q = *((unsigned char **) r);
      SW4(q, 0);
      SW4(q, 4);
      switch (*((s32 *) q))
      {
        case 0x4D524A54:
        {
          unsigned char *s;
          SW4(q, 8);
          s = q + 0x2C;
          {
            for (k_1 = 0; k_1 < (*((int *) (q + 8))); k_1++)
            {
              ctr = 2;
              do
              {
                SW4(s, 0);
                SW4(s, 4);
                SW4(s, 8);
                SW4(s, 0xC);
                SW4(s, 0x10);
                SW4(s, 0x14);
                s += 0x18;
              }
              while ((--ctr) != 0);
              s += 0x50;
            }

          }
          break;
        }

        case 0x4D52424E:
        {
          unsigned char *s;
          SW4(q, 8);
          s = q + 0x10;
          for (j = 0; j < (*((int *) (q + 8))); j++)
          {
            k = 2;
            do
            {
              SW4(s, 0);
              SW4(s, 4);
              SW4(s, 8);
              SW4(s, 0xC);
              SW4(s, 0x10);
              SW4(s, 0x14);
              s += 0x18;
            }
            while ((--k) != 0);
            SW4(s, 0x18);
            SW4(s, 0x1C);
            SW4(s, 0x20);
            SW4(s, 0x24);
            s += 0x38;
          }

          break;
        }

        case 0x5350484C:
        {
          unsigned char *s = q + 8;
          for (j = 0; (j + 1) < ((*((int *) p)) + 1); j++)
          {
            SW4(s, 0);
            SW4(s, 4);
            SW4(s, 8);
            SW4(s, 0xC);
            s += 0x10;
          }

          break;
        }

        default:
          Abend_Panic(lbl_8034B2BC, (s32) arg0, arg1);
          break;

      }

    }

  }
  mrModelRelocateEmbeddedPtr((s32 *) (p + 0xC), (s32) arg0);
  for (j = 0; j < (*((int *) (p + 8))); j++)
  {
    unsigned char *r = (unsigned char *) ((*((u32 *) (p + 0xC))) + (j * 4));
    unsigned char *q;
    SW4(r, 0);
    mrRelocateEntryPtrNullSafe((s32 *) r, (s32) arg0);
    q = *((unsigned char **) r);
    SW4(q, 0);
    SW4(q, 4);
    mrRelocateSubtablePtr((s32 *) (q + 4), (s32) arg0);
    for (k = 0; k < (*((int *) q)); k++)
    {
      unsigned char *r2 = (unsigned char *) ((*((u32 *) (q + 4))) + (k * 4));
      SW4(r2, 0);
      mrRelocateResourcePtrAlt((s32 *) r2, (s32) arg0);
      q2 = *((unsigned char **) r2);
      SW4(q2, 0);
    }

  }

}
/* Relocate an embedded pointer while mrModelFixupResource converts a model: add delta, but leave a zero (null) field untouched. */
/* Relocate an embedded pointer while mrModelFixupResource converts a model: add delta, but leave a zero (null) field untouched. */ void mrRelocatePointer(s32 *value, s32 delta) {
    s32 ptr = *value;
    if (ptr != 0) {
        *value = ptr + delta;
    }
}

void mrRelocateEntryPtr(s32 *value, s32 delta) {
    /* Add the load-base delta to a stored non-null pointer (a model entry's pointer field); a zero/null sentinel is left unchanged. */
    s32 cur = *value;
    if (cur != 0) {
        *value = cur + delta;
    }
}

void mrRelocateTablePtr(s32 *value, s32 delta) {
    /* Relocate a model table pointer while mrModelFixupResource converts a model: add delta, but leave a zero (null) field untouched. */
    s32 ptr = *value;
    if (ptr != 0) {
        *value = ptr + delta;
    }
}

/* Add delta to *value, leaving a zero (null) resource pointer untouched. */ /* Relocate an embedded pointer while mrModelFixupResource converts a model: add delta, but leave a zero (null) field untouched. */ void mrRelocateResourcePtr(s32 *slot, s32 delta) {
    /* Add delta to *value, leaving a zero (null) sentinel unchanged. */
    s32 ptr = *slot;
    if (ptr != 0) {
        *slot = ptr + delta;
    }
}

/* Relocate an embedded pointer while mrModelFixupResource converts a model: add the delta, but leave a zero (null) field untouched. */ /* Relocate an embedded pointer while mrModelFixupResource converts a model: add delta, but leave a zero (null) field untouched. */ void mrModelRelocateEmbeddedPtr(s32 *slot, s32 offset) {
    /* Add delta to *value, leaving a zero (null) sentinel unchanged. */
    s32 ptr = *slot;
    if (ptr != 0) {
        *slot = ptr + offset;
    }
}

/* Relocate an embedded pointer while mrModelFixupResource converts a model: add the delta, but leave a zero (null) field untouched. */ /* Relocate an embedded pointer while mrModelFixupResource converts a model: add delta, but leave a zero (null) field untouched. */ void mrRelocateEntryPtrNullSafe(s32 *slot, s32 offset) {
    /* Add delta to *value, leaving a zero (null) sentinel unchanged. */
    s32 ptr = *slot;
    if (ptr != 0) {
        *slot = ptr + offset;
    }
}

/* Relocate an embedded sub-table pointer during model resource fixup: add delta, leaving a zero (null) sentinel unchanged. */ /* Relocate an embedded pointer while mrModelFixupResource converts a model: add delta, but leave a zero (null) field untouched. */ void mrRelocateSubtablePtr(s32 *slot, s32 delta) {
    /* Add delta to *value, leaving a zero (null) sentinel unchanged. */
    s32 ptr = *slot;
    if (ptr != 0) {
        *slot = ptr + delta;
    }
}

/* Add delta to *value, leaving a zero (null) resource pointer untouched. */ /* Relocate an embedded pointer while mrModelFixupResource converts a model: add delta, but leave a zero (null) field untouched. */ void mrRelocateResourcePtrAlt(s32 *slot, s32 delta) {
    /* Add delta to *value, leaving a zero (null) sentinel unchanged. */
    s32 ptr = *slot;
    if (ptr != 0) {
        *slot = ptr + delta;
    }
}

/* Load a MODL model resource by path; on a swapped-endian load verify version
 * 12, flush the cache and byte-fix the data, and on a first reference walk its
 * group list. */
/* Load a MODL model resource by path; on a swapped-endian load verify version 12, flush the cache, byte-fix the data, and on a first reference walk its group list. */ int MRModel_LoadModel(int modelPath) {
#define modlTag         0x4D4F444C
#define expectedVersion 0xC
    void *modelData;
    int dataSize;
    u32 version;
    u8 swapEndian;
    u8 isNew;

    modelData = getResourceData(modelPath, modlTag, &version, &dataSize, &isNew, &swapEndian);
    if (modelData != 0) {
        if (swapEndian != 0) {
            if (version != expectedVersion) {
                Abend_Panic(lbl_8034B2E8, version, expectedVersion, modelPath);
            }
            DCStoreRangeNoSync(modelData, dataSize);
            mrModelFixupResource(modelData, modelPath);
        }
        if (isNew != 0) {
            VisitGroupIds(modelData, mrModelEmptyGroupHook);
        }
        return (int)modelData;
    }
    Abend_Panic(lbl_8034B314, modelPath);
    return 0;
#undef modlTag
#undef expectedVersion
}

#pragma dont_inline on
/* Release a model resource, with MRModel_ReleaseCallback called when its reference count reaches zero. */
/* Release a model resource via the refcounted resource manager, invoking MRModel_ReleaseCallback when the count reaches zero. */ int MRModel_ReleaseResource(int resource) {
    return releaseResourceEntry((void *)resource, (void *)MRModel_ReleaseCallback, resource);
}
#pragma dont_inline reset

/* Empty model-system hook, invoked once from the world/race init sequence
 * (beginWorldCommon) alongside the other subsystem resets. This build needs no model
 * state set up here, so it does nothing. */
/* Empty world-init hook: beginWorldCommon calls this for the model subsystem, but this build needs no model state reset here. */ void mrModelWorldInitNoop(void) { }

/* Public accessor used across the game: hand an instance id to MRModel_GetInstanceGroupList and
 * return the model instance's group list (the +0x4 field of its 0x10-byte record)
 * as an opaque pointer. */
/* Public accessor: return the model instance's group list (ModelInstance.groups, +0x04) for the given instance id. */ void *mrModelGetInstanceGroupList(int instanceId) { return (void *)MRModel_GetInstanceGroupList(instanceId); }

#pragma scheduling invalid_target
/* Decrement the instance refcount; when it reaches zero, release each display-node reference in the instance's group/element tables and clear the group and link pointers. */ void MRModel_ReleaseInstance(int modelId) {
    u8 *instance = (u8 *)MRModel_GetInstance(modelId);
    s32 groupOff, elementOff, groupIndex;
    u8 *group;
    s32 elementIndex;
    u8 *groupList, *groupTable, *elementTable, *element;
    u8 *displayNode;

    /* Release a model instance: decrement its refcount and, when it hits zero,
     * walk the instance's group/element tables to drop each display-node
     * reference, then clear its group and link pointers. */
    if (--*(s32 *)instance <= 0) {
        groupIndex = 0;
        groupOff = 0;
        goto outer_check;

    outer_setup:
        groupList = *(u8 **)(instance + 4);
        groupTable = *(u8 **)(groupList + 0xC);
        group = *(u8 **)(groupTable + groupOff);
        elementIndex = 0;
        elementOff = 0;
        goto inner_check;

    inner_body:
        elementTable = *(u8 **)(group + 4);
        element = *(u8 **)(elementTable + elementOff);
        displayNode = *(u8 **)(element + (*(s32 *)(instance + 8) << 2) + 0x14);
        *(u8 **)(element + (*(s32 *)(instance + 8) << 2) + 0x14) = 0;
        ModelDisplayNode_release((int *)displayNode);
        elementOff += 4;
        elementIndex++;

    inner_check:
        if (elementIndex < *(s32 *)group) goto inner_body;
        groupOff += 4;
        groupIndex++;

    outer_check:
        groupList = *(u8 **)(instance + 4);
        if (groupIndex < *(s32 *)(groupList + 8)) goto outer_setup;

        *(void **)(instance + 4) = 0;
        *(void **)(instance + 0xC) = 0;
    }
}
/* Release a loaded model instance: if the handle is MODEL_INVALID (-1), log a warning; otherwise fetch its group list, drop the instance reference, then release the group-list resource. */
/* Release a loaded model instance by handle: warn via the abnormal-end log if the handle is MODEL_INVALID (-1), else release the instance's group list. */ void MRModel_ReleaseModel(int modelHandle) {
    int groupList;
    if (modelHandle == -1) {
        ((int (*)(const char *, ...))Abend_Log)(lbl_8034B34C);
        return;
    }
    groupList = MRModel_GetInstanceGroupList();
    MRModel_ReleaseInstance(modelHandle);
    MRModel_ReleaseResource(groupList);
}

/* Return 1 when any element in the model's group/element tables has a nonzero base id, else 0. */
s32 mrModelNeedsSubKeys(void *model) {
    s32 groupOff;
    s32 groupCount;
    s32 elementOff;
    s32 groupIndex;
    char *group;
    s32 elementCount;
    s32 elementIndex;
    groupCount = *(s32 *)((char *)model + 8);
    groupIndex = 0;
    groupOff = 0;
    while (groupIndex < groupCount) {
        group = *(char **)(*(char **)((char *)model + 0xC) + groupOff);
        elementCount = *(s32 *)group;
        for (elementIndex = 0, elementOff = 0; elementIndex < elementCount; elementIndex++, elementOff += 4) {
            char *element = *(char **)(*(char **)(group + 4) + elementOff);
            if (*(s32 *)element != 0) {
                return 1;
            }
        }
        groupOff += 4;
        groupIndex++;
    }
    return 0;
}

extern const char sModelInstancePoolFullPanic[];
extern const char sModelVariantRangeFmt[];
/* Create the model instance that draws modelResource at variantIdx, or take a
 * new reference to the one already there, and return its id.  A new instance
 * fills the first empty slot (or extends gModelInstances), records the resource
 * and its SPHL chunk, and registers the texture of every element in every group
 * for the instance's node slot. */
int mrModelCreateInstance(int modelPath, int modelResource, int variantIdx, int createFlags) {
    int instanceCount = gModelInstances[0];
    char *cursor = (char *)(unsigned long)gModelInstances[2];
    int groupOffset;
    int elementOffset;
    char *instance;
    char *freeSlot;
    int i;

    instance = 0;
    freeSlot = 0;

    for (i = 0; i < instanceCount; i++) {
        if (*(int *)cursor > 0) {
            if (*(int *)(cursor + 8) == variantIdx) {
                if ((u32)*(int *)(cursor + 4) == (u32)modelResource) {
                    instance = cursor;
                    break;
                }
            }
        } else {
            freeSlot = cursor;
        }
        cursor += 0x10;
    }

    if (instance == 0) {
        if (freeSlot == 0) {
            int *table = gModelInstances;
            if (instanceCount < table[1]) {
                freeSlot = (char *)(unsigned long)table[2] + gModelInstances[0]++ * 0x10;
            } else {
                freeSlot = 0;
            }
            if (freeSlot == 0) {
                Abend_Panic(sModelInstancePoolFullPanic);
            }
        }

        *(int *)freeSlot = 0;
        *(int *)(freeSlot + 4) = modelResource;
        *(int *)(freeSlot + 8) = variantIdx;
        *(int *)(freeSlot + 0xC) = getModelSPHLChunkPointer((void *)(unsigned long)modelResource);
        {
            int maxVariant = *(int *)((char *)(unsigned long)modelResource + 0x18);
            if (variantIdx >= maxVariant) {
                Abend_Panic(sModelVariantRangeFmt, variantIdx, maxVariant, modelPath);
            }
        }

        {
            register int needSubKeys = mrModelNeedsSubKeys((void *)(unsigned long)modelResource);
            register int outer = 0;
            groupOffset = 0;
            for (; outer < *(int *)((char *)(unsigned long)modelResource + 8); groupOffset += 4, outer++) {
                void **groupTable = *(void ***)((char *)(unsigned long)modelResource + 0xC);
                char *group = *(char **)((char *)groupTable + groupOffset);
                register int inner = 0;
                elementOffset = 0;
                for (; inner < *(int *)group; elementOffset += 4, inner++) {
                    void **elements = *(void ***)(group + 4);
                    void *element = *(void **)((char *)elements + elementOffset);
                    if (*(u32 *)element == 7) {
                        MRModel_LinkTextureNode((int *)element, *(int *)(freeSlot + 8), *(int *)elements);
                    } else {
                        registerItemTexture(element, *(int *)(freeSlot + 8), needSubKeys, createFlags);
                    }
                }
            }
        }
        instance = freeSlot;
    }

    (*(int *)instance)++;
    return (int)(instance - (char *)(unsigned long)gModelInstances[2]) / 0x10;
}

#pragma push
#pragma small_data off
#pragma pop
/* Registers a model's textures: visits every group in
 * groupList through VisitGroupIds with the per-group hook mrModelEmptyGroupHook. */
void mrModelRegisterTextures(void *groupList) {
    /* Register a model's textures by walking every group in its group list
     * through VisitGroupIds with the no-op per-group hook mrModelEmptyGroupHook. */
    ((void (*)(void *, void *))VisitGroupIds)(groupList, mrModelEmptyGroupHook);
}

extern void mrModelNoopGroupHook(void);
/* Walk every group in groupList through VisitGroupIds using a no-op per-group hook (pair of the texture-registration helper, called when releasing a model). */ void mrModelUnregisterTextures(void *groupList) {
    /* Visit every group in groupList with the no-op per-group hook mrModelNoopGroupHook. */
    ((void (*)(void *, void *))VisitGroupIds)(groupList, mrModelNoopGroupHook);
}

#define Abend_warn(fmt, arg) ((int (*)(const char *, ...))Abend_Log)(fmt, arg)
#define sModelLoadInSceneFmt lbl_8034B3DC
#define mrModelLoadResource MRModel_LoadModel


/* Loads a MODL model resource by path and creates a model instance, warning when called during an active scene render pass. */
/* Load a MODL model by path and create an instance, warning when called during an active scene render pass. */ void mrModelCreateFromPath(void *modelPath, int variantIdx, int createFlags) {
    if (DrawList_isOutsideScene() == 0) {
        Abend_warn(sModelLoadInSceneFmt, modelPath);
    }
    mrModelCreateInstance((int)modelPath, mrModelLoadResource((int)modelPath), variantIdx, createFlags);
}

/* Thunk: release the model instance with the given id by forwarding to
 * MRModel_ReleaseInstance, which drops its refcount and frees its display nodes at zero. */
/* Release the model instance with the given id: forwards to MRModel_ReleaseInstance, which drops the refcount and frees its display nodes at zero. */ void releaseModelInstance(int modelId) {
    MRModel_ReleaseInstance(modelId);
}

int DrawList_isOutsideScene(void);
int Abend_Log(const char*, int);
extern const char lbl_8034B34C[];
int MRModel_GetInstanceGroupList();
int MRModel_ReleaseResource(int);
int MRModel_LoadModel(int);
extern const char lbl_8034B3DC[];
int isPointInViewVolume(void*, unsigned char*, float*, float);
void MRModel_SubmitInstance(int, int, int, unsigned char, float);
void DrawModelInstance(int instanceId) {
    /* Draw one model instance if its stored world position passes the view-volume test. */
    float depth;
    unsigned char status;
    void *instanceHeader;

    if (instanceId != -1) {
        instanceHeader = *(void **)((char *)MRModel_GetInstance(instanceId) + 4);
        if (isPointInViewVolume((char *)instanceHeader + 0x20, &status, &depth, *(float *)((char *)instanceHeader + 0x1C))) {
            MRModel_SubmitInstance(instanceId, 0, -1, status, depth);
        }
    }
}

#pragma opt_propagation reset
void MRModel_SubmitInstanceAt(int arg0, void *arg1, int arg2, int arg3) {
    extern int gxAllocTransformRecord(void *);
    struct LocalResult {
        unsigned char status;
        unsigned char padding[3];
        float scalar;
        float vector[3];
    } local;
    const float *rot;
    const float *input;
    void *manager;
    unsigned long previousMask;
    unsigned long ok;

    if (arg0 == -1)
        return;
    previousMask = groupDrawMask;
    groupDrawMask = (int)arg3;
    manager = MRModel_GetInstance(arg0);
    rot = (const float *)((char *)*(void **)((char *)manager + 4) + 0x20);
    input = (const float *)arg1;
    if (local.vector == rot) {
        float x, y, z;
        float m0, m3, m6, m1, m4, m7, m2, m5, m8;
        m3 = input[3];
        m4 = input[4];
        m5 = input[5];
        m0 = input[0];
        m1 = input[1];
        m2 = input[2];
        m6 = input[6];
        m7 = input[7];
        m8 = input[8];
        x = rot[0];
        y = rot[1];
        z = rot[2];
        local.vector[0] = z * m6 + (x * m0 + y * m3);
        local.vector[1] = z * m7 + (x * m1 + y * m4);
        local.vector[2] = z * m8 + (x * m2 + y * m5);
    } else {
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        float y;
        m10 = input[3];
        m00 = input[0];
        m20 = input[6];
        m11 = input[4];
        m01 = input[1];
        m21 = input[7];
        m12 = input[5];
        m02 = input[2];
        m22 = input[8];
        local.vector[0] = rot[2] * m20 + (rot[0] * m00 + rot[1] * m10);
        y = rot[1];
        local.vector[1] = rot[2] * m21 + (rot[0] * m01 + y * m11);
        y = rot[1];
        local.vector[2] = rot[2] * m22 + (rot[0] * m02 + y * m12);
    }
    {
        float tx = local.vector[0] + input[9];
        float ty = local.vector[1] + input[10];
        float tz = input[11] + local.vector[2];
        local.vector[0] = tx;
        local.vector[1] = ty;
        local.vector[2] = tz;
    }
    ok = ((int (*)(float, void *, unsigned char *, float *))isPointInViewVolume)(*(float *)((char *)*(void **)((char *)manager + 4) + 0x1C), local.vector, &local.status, &local.scalar);
    if (ok)
        MRModel_SubmitInstance(arg0, gxAllocTransformRecord(arg1), arg2, local.status, local.scalar);
    groupDrawMask = previousMask;
}
extern unsigned char gModelDrawContext[];
extern float gModelBaseRadius;
extern float PSVECSquareDistance(const float *, const float *);
/* For each type-2 group of the model, cull it by SPHL sphere distance and submit
 * its eligible elements through MRModel_LinkDisplayEntry / clampTextureSlotWeight using the global context. */
/* Cull each type-2 group of a model instance by its SPHL bounding-sphere distance from the camera, then link a display entry for every eligible element and update that element's texture-slot weight. */ /* Submit eligible elements of the model's type-2 groups for display, culling groups by SPHL sphere distance first. */ void MRModel_SubmitType2Groups(int instanceId, float viewDistance) {
    char *group;
    int transformId;
    int elementIndex;
    int *elements;
    int groupOffset;
    void *sphereCenter;
    void *sphereTolerance;
    int elementOffset;
    int *groups;
    void *sphl;
    int groupIndex;
    float squareDistance;
    float baseRadius;

    if ((unsigned int)(*(unsigned int *)gModelDrawContext + 0x10000U) == 0xFFFFU)
        return;
    if (instanceId == -1)
        return;

    groups = (int *)MRModel_GetInstanceGroupList(instanceId);
    if (*groups <= 0)
        return;

    baseRadius = gModelBaseRadius;
    sphl = (void *)getModelSPHLChunkPointer(groups);
    sphereCenter = sphl;
    sphereTolerance = sphl;

    for (groupIndex = 0, groupOffset = 0;
         groupIndex < *groups;
         groupOffset += 0x10,
         sphereCenter = (char *)sphereCenter + 0x10,
         sphereTolerance = (char *)sphereTolerance + 0x10,
         groupIndex++) {
        if (*(int *)((char *)*(int **)((char *)groups + 4) + groupOffset) != 2)
            continue;
        if (sphl != 0) {
            squareDistance = PSVECSquareDistance((float *)(gModelDrawContext + 4),
                                                 (float *)sphereCenter);
            if (!(squareDistance < (viewDistance + *(float *)((char *)sphereTolerance + 0xC)) *
                                    (viewDistance + *(float *)((char *)sphereTolerance + 0xC))))
                continue;
        }

        elementIndex = 0;
        transformId = *(int *)gModelDrawContext;
        elementOffset = 0;
        group = (char *)*(int **)((char *)groups + 4) + groupOffset;
        elements = *(int **)(group + 8);

        for (; elementIndex < *elements;
             elementOffset += 4, elementIndex++) {
            int valid = 0;
            void **innerEntries = *(void ***)((char *)elements + 4);
            void *element = *(void **)((char *)innerEntries + elementOffset);
            unsigned int type = *(unsigned int *)element;

            if (type < 13) {
                int skip;
                valid = 1;
                switch (type) {
                case 4:
                case 6:
                case 9:
                case 11:
                    skip = 1;
                    break;
                default:
                    skip = 0;
                    break;
                }
                if (skip)
                    valid = 0;
            }
            if (valid) {
                void *node = *(void **)((char *)element + 0x14);
                void *lookupData;
                MRModel_LinkDisplayEntry(group, node, transformId, -1, 0);
                lookupData = ((void *(*)(void *))noopModelDisplayDataLookup)(
                    *(void **)(group + 0xC));
                clampTextureSlotWeight(*(int *)node, lookupData, baseRadius,
                            *(float *)((char *)lookupData + 0x18));
            }
        }
    }
}

/* Apply a caller-supplied 3x4 world transform to a model instance, with the default draw entry id and the all-groups mask. */
void MRModel_SetInstanceTransform(int instanceId, void *transform) {
    MRModel_SubmitInstanceAt(instanceId, transform, -1, -1);
}

/* Draw a model instance with a temporary group mask: test its stored transform
   against the view and submit it for drawing if visible, then restore the mask. */
/* Draw one model instance under a temporary group mask: set the mask, view-cull the instance, submit it if visible, restore the mask. */ /* Draw one model instance under a temporary group mask: set the mask, view-cull the instance, submit it if visible, then restore the previous mask. */ void MRModel_SubmitInstanceWithMask(int instanceId, int groupMask) {
    float distance;
    unsigned char visibilityStatus;
    int savedGroupMask;
    void *groupHeader;

    if (instanceId != -1) {
        savedGroupMask = groupDrawMask;
        groupDrawMask = groupMask;
        groupHeader = *(void **)((char *)MRModel_GetInstance(instanceId) + 4);
        if (isPointInViewVolume((char *)groupHeader + 0x20, &visibilityStatus, &distance, *(float *)((char *)groupHeader + 0x1C))) {
            MRModel_SubmitInstance(instanceId, 0, -1, visibilityStatus, distance);
        }
        groupDrawMask = savedGroupMask;
    }
}

#pragma push
#pragma processor 750
#pragma scheduling reset
#pragma opt_propagation on
#pragma opt_lifetimes on
void MRModel_SubmitInstanceWithTexture(int instanceId, const float *transform, int textureSlot) {
    /* Transform the instance's stored world position (group list +0x20) by the
     * caller's 3x4 matrix, view-cull the result with the instance's tolerance
     * (+0x1C), then submit every group for drawing under the given texture
     * slot: batched display entries when gModelBatchActive, otherwise an
     * immediate mode-2 draw-list pass. */
    struct CullResult {
        unsigned char status;
        unsigned char padding[3];
        float depth;
        float point[3];
    } local;
    void *groups;
    void *displayNode;
    float *viewPos;
    float *out;
    const float *input;
    int slot = textureSlot;
    const float *xform = transform;
    void *instance = MRModel_GetInstance(instanceId);
    viewPos = (float *)((char *)*(void * volatile *)((char *)instance + 4) + 0x20);
    out = local.point;
    groups = *(void **)((char *)instance + 4);
    input = xform;
    if (out == viewPos) {
        float x, y, z;
        float m0, m3, m6, m1, m4, m7, m2, m5, m8;
        m3 = input[3];
        m4 = input[4];
        m5 = input[5];
        m0 = input[0];
        m1 = input[1];
        m2 = input[2];
        m6 = input[6];
        m7 = input[7];
        m8 = input[8];
        x = viewPos[0];
        y = viewPos[1];
        z = viewPos[2];
        out[0] = z * m6 + (x * m0 + y * m3);
        out[1] = z * m7 + (x * m1 + y * m4);
        out[2] = z * m8 + (x * m2 + y * m5);
    } else {
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        float y;
        m10 = input[3];
        m00 = input[0];
        m20 = input[6];
        m11 = input[4];
        m01 = input[1];
        m21 = input[7];
        m12 = input[5];
        m02 = input[2];
        m22 = input[8];
        out[0] = viewPos[2] * m20 + (viewPos[0] * m00 + viewPos[1] * m10);
        y = viewPos[1];
        out[1] = viewPos[2] * m21 + (viewPos[0] * m01 + y * m11);
        y = viewPos[1];
        out[2] = viewPos[2] * m22 + (viewPos[0] * m02 + y * m12);
    }
    {
        float tx = out[0] + input[9];
        float ty = out[1] + input[10];
        float tz = out[2] + input[11];
        out[0] = tx;
        out[1] = ty;
        out[2] = tz;
    }
    if (((int (*)(float, void *, unsigned char *, float *))isPointInViewVolume)(*(float *)((char *)*(void **)((char *)instance + 4) + 0x1C), local.point, &local.status, &local.depth)) {
        if ((u8)gModelBatchActive != 0) {
            int i;
            displayNode = MRModel_FindDisplayNode(slot);
            xform = (const float *)gxAllocTransformRecord((void *)xform);
            for (i = 0; i < *(int *)groups; i++) {
                char *group = *(char **)((char *)groups + 4) + i * 0x10;
                ((void (*)(void *, void *, int, int, int))MRModel_LinkDisplayEntry)(group, displayNode, (int)xform, -1, local.status);
            }
        } else {
            int i;
            DrawList_beginMode2Draw(slot, (void *)xform);
            mrModelStatusHook(local.status);
            for (i = 0; i < *(int *)groups; i++) {
                char *group = *(char **)((char *)groups + 4) + i * 0x10;
                drRenderSurface(*(int *)(group + 0xC));
            }
            DrawList_RestoreNormalMode();
        }
    }
}
#pragma pop
 extern void queueViewBasisRecord(const float *);
/* Forward the caller's six-float model transform to queueViewBasisRecord, which
 * scales it into a 12-float array and queues it as a draw record.  It is a
 * tail call, so the transform pointer simply stays in r3. */
/* Tail-call thunk: forwards the caller's six-float transform to queueViewBasisRecord, which scales it into a 12-float array and queues it as a draw record. */ void applyViewBasisToRenderState(const float *transform) { queueViewBasisRecord(transform); }

/* Queue the caller's 12-float model transform as a draw record, then select it
 * as the current GX state: gxAllocTransformRecord returns the new record's handle and
 * gxApplyTransformRecord applies that record. */
/* Queue the caller's 12-float model transform as a draw record, then select it as the current GX state. */ void MRModelSetTransform(void *transform) {
    gxApplyTransformRecord(gxAllocTransformRecord(transform));
}

void applyNullTransformRecord(void);
#pragma dont_inline applyNullTransformRecord
/* Select the default GX material/vertex state (null record handle) instead of a transform record. */
/* Reset the GX view transform to the default identity matrix by applying the null (record 0) transform. */ void applyNullTransformRecord(void) {
    gxApplyTransformRecord(0);
}

/* Read the model instance's bounding box: copy the six floats at +0x2C..+0x40 of the
   instance's group list into the six output pointers (min/max per axis). The group-list
   pointer is reloaded per field, matching the target. */
void MRModel_GetBoundingBox(void *modelId, f32 *minX, f32 *maxX, f32 *minY, f32 *maxY, f32 *minZ, f32 *maxZ) {
    void *entry = MRModel_GetInstance((int)modelId);
    *minX = *(f32 *)((u8 *)*(void **)((u8 *)entry + 4) + 0x2C);
    *maxX = *(f32 *)((u8 *)*(void **)((u8 *)entry + 4) + 0x30);
    *minY = *(f32 *)((u8 *)*(void **)((u8 *)entry + 4) + 0x34);
    *maxY = *(f32 *)((u8 *)*(void **)((u8 *)entry + 4) + 0x38);
    *minZ = *(f32 *)((u8 *)*(void **)((u8 *)entry + 4) + 0x3C);
    *maxZ = *(f32 *)((u8 *)*(void **)((u8 *)entry + 4) + 0x40);
}

#pragma dont_inline MRModel_GetBoundingBox
/* Read a model instance's six bounding-box floats (min/max per axis) into out[0..5]. */
void MRModel_GetBoundingBoxArray(void *model, f32 *out) {
    MRModel_GetBoundingBox(model, out, out + 1, out + 2, out + 3, out + 4, out + 5);
}

/* Return the model instance's view tolerance (+0x1C of its group list) - the
 * threshold passed to the visibility/culling test in isPointInViewVolume. */
float getModelInstanceTolerance(int instanceId) {
    struct ModelInstance *instance = (struct ModelInstance *)MRModel_GetInstance(instanceId);
    return *(float *)((char *)instance->groups + 0x1C);
}

/* Parse a NUL-terminated hexadecimal string (0-9 and uppercase A-F) into an
 * integer: shift the result left four bits per character and OR in its digit. */
/* Parse a NUL-terminated hexadecimal string (0-9 and uppercase A-F) into an integer: shift the result left four bits per character, then OR in that character's digit value. */ s32 parseHexString(char *hexString) {
    s32 result = 0;
    s32 digit;
    s32 isDigit;
    u8 ch;
    while (*hexString != 0) {
        result <<= 4;
        ch = *hexString;
        isDigit = 0;
        if ((s8)ch >= '0' && (s8)ch <= '9')
            isDigit = 1;
        digit = (s8)ch - '7';
        if (isDigit != 0)
            digit = (s8)ch - '0';
        result |= digit;
        hexString++;
    }
    return result;
}

#pragma scheduling on
/* Copy model name-override records into the override table, clearing each record's back-reference. */ /* Register `recordCount` 0x2C-byte model resource name-override records from `records` into the name-override table gModelNameOverrideTable ({used count, capacity, base} of 0x2C-byte entries). Each record holds a 16-byte lookup name at +0, an id at +0x10, a 16-byte replacement name at +0x14, and a back-reference pointer at +0x28 that is cleared to -1 on copy. The next free entry is taken for each record; bytes are moved individually so the copy is safe even if the source overlaps the table. */ void mrModelRegisterNameOverrides(void *records, s32 recordCount)
{
  /* Copy `count` 0x2C-byte model records from `src` into the model-entry pool
   * gModelNameOverrideTable (used-count at +0, capacity at +4, base at +8), taking the next
   * free entry for each record.  Each record's +0x28 word is a back-pointer key
   * that is reset to -1 on copy.  The bytes are moved one at a time so that the
   * copy is safe even when the source overlaps the pool. */
  for (; recordCount > 0; recordCount--)
  {
    volatile u8 *recordBytes = (volatile u8 *) records;
    volatile u8 *entryBytes;
    s32 entryIndex;
    s32 *backRef = *((s32 **) (((u8 *) records) + 0x28));
    u8 a;
    u8 b;
    u32 idWord;
    u32 word24;
    u32 keyWord;
    if (backRef != 0)
    {
      *backRef = -1;
    }
    entryIndex = gModelNameOverrideTable[0];
    if (entryIndex < gModelNameOverrideTable[1])
    {
      s32 offset = entryIndex * 0x2C;
      unsigned char *base = (unsigned char *) ((unsigned long) gModelNameOverrideTable[2]);
      gModelNameOverrideTable[0] = entryIndex + 1;
      entryBytes = (volatile u8 *) (base + offset);
    }
    else
    {
      entryBytes = 0;
    }
    a = recordBytes[0];
    b = recordBytes[1];
    entryBytes[0] = a;
    a = recordBytes[2];
    entryBytes[1] = b;
    b = recordBytes[3];
    entryBytes[2] = a;
    a = recordBytes[4];
    entryBytes[3] = b;
    b = recordBytes[5];
    entryBytes[4] = a;
    a = recordBytes[6];
    entryBytes[5] = b;
    b = recordBytes[7];
    entryBytes[6] = a;
    a = recordBytes[8];
    entryBytes[7] = b;
    b = recordBytes[9];
    entryBytes[8] = a;
    a = recordBytes[10];
    entryBytes[9] = b;
    b = recordBytes[11];
    entryBytes[10] = a;
    a = recordBytes[12];
    entryBytes[11] = b;
    b = recordBytes[13];
    entryBytes[12] = a;
    a = recordBytes[14];
    entryBytes[13] = b;
    b = recordBytes[15];
    entryBytes[14] = a;
    *(u32 *)&idWord = *(volatile u32 *)(recordBytes + 0x10);
    entryBytes[15] = b;
    b = recordBytes[0x14];
    *((volatile u32 *) (entryBytes + 0x10)) = *(u32 *)&idWord;
    a = recordBytes[0x15];
    entryBytes[0x14] = b;
    b = recordBytes[0x16];
    entryBytes[0x15] = a;
    a = recordBytes[0x17];
    entryBytes[0x16] = b;
    b = recordBytes[0x18];
    entryBytes[0x17] = a;
    a = recordBytes[0x19];
    entryBytes[0x18] = b;
    b = recordBytes[0x1A];
    entryBytes[0x19] = a;
    a = recordBytes[0x1B];
    entryBytes[0x1A] = b;
    b = recordBytes[0x1C];
    entryBytes[0x1B] = a;
    a = recordBytes[0x1D];
    entryBytes[0x1C] = b;
    b = recordBytes[0x1E];
    entryBytes[0x1D] = a;
    a = recordBytes[0x1F];
    entryBytes[0x1E] = b;
    b = recordBytes[0x20];
    entryBytes[0x1F] = a;
    a = recordBytes[0x21];
    entryBytes[0x20] = b;
    b = recordBytes[0x22];
    entryBytes[0x21] = a;
    a = recordBytes[0x23];
    entryBytes[0x22] = b;
    word24 = *((volatile u32 *) (recordBytes + 0x24));
    entryBytes[0x23] = a;
    keyWord = *((volatile u32 *) (recordBytes + 0x28));
    records = ((u8 *) records) + 0x2C;
    *((volatile u32 *) (entryBytes + 0x24)) = word24;
    *((volatile u32 *) (entryBytes + 0x28)) = keyWord;
  }

}
extern int gModelNameOverrideTable[];
extern void mrModelClearNameOverrides(void);
/* Empty the model name-override table by resetting its used-count (gModelNameOverrideTable[0]) to zero. */ void mrModelClearNameOverrides(void) {
    /* Reset the used-count at +0 of the model entry pool gModelNameOverrideTable, emptying it. */
    gModelNameOverrideTable[0] = 0;
}

/* Diagnostic helper: returns the resource name of the model at the given index
   (carried in the pointer-typed argument) for use in debug printf calls. */
/* Diagnostic helper: return the resource name of the model instance at instanceId (via its group node) for debug printf calls. */ /* Diagnostic helper: return the resource name of the model instance at the given index (via its group node) for debug printf calls. */ void MRModel_GetResourceName(void* instanceId) {
    getResourceNodeName(MRModel_GetInstanceGroupList(instanceId));
}

/* Tail-call thunk: branches to StackAlloc_queueVec3, the stack-allocator helper that
 * queues a kind-7 record with 12 bytes (a vec3) per element in the
 * BoneHandleAlloc arena; the caller's arguments pass straight through. */
/* Thunk: tail-call StackAlloc_queueVec3, queueing a kind-7 record with 12 bytes (a vec3) per element. */ void queueVec3Thunk(void) { StackAlloc_queueVec3(); }

extern void StackAlloc_queueMtx(void);
/* Tail-call thunk: forward to StackAlloc_queueMtx, the model stack-record allocator
   (records of 0x30 bytes per element, tagged kind 7). */
/* Tail-call thunk over StackAlloc_queueMtx: queues a kind-7 record of `count` 0x30-byte bone matrices from `data`, index included; callers pass (index, data, count). */ void queueMtxThunk(void) { StackAlloc_queueMtx(); }

extern void queueBoneVec3(void);
/* Tail-call thunk: branches to the stack-allocator helper queueBoneVec3, which
 * queues a three-float record {x, y, 1/(z*z)} in the BoneHandleAlloc arena.
 * The float arguments (f1-f3) pass straight through the branch; callers use
 * this as void *(*)(float, float, float). */
/* Tail-call thunk over queueBoneVec3, which queues {x, y, 1/(z*z)} in the BoneHandleAlloc arena; float args pass straight through. */ void queueBoneVec3Thunk(void) { queueBoneVec3(); }

extern void StackAlloc_queueMtx(void);
extern void queueBoneVec3(void);
extern void fn_802DA550(void);
/* Tail-call thunk: branches straight to fn_802DA550, the stack-allocator helper
 * callers know as NewPartKey, which allocates a part-name key record. All six
 * arguments pass through unchanged; callers declare this with the same signature. */
/* Thunk: tail-call fn_802DA550 (NewPartKey), which allocates a part-name key record; all six args pass through. */ void newPartKeyThunk(void) { fn_802DA550(); }

extern s8 gModelBatchActive;
extern void mrModelResetDisplayEntries(void);
/* Begin a model-draw batch: mark submits as batched and empty the display
 * entry pool (mrModelResetDisplayEntries) — paired with submitModelBatch, which submits and clears. */
void beginModelBatch(void) {
    /* Begin a model draw batch: mark submits as batched and empty the display-entry pool. */
    gModelBatchActive = 1;
    mrModelResetDisplayEntries();
}

/* End a model draw batch: refresh all nine sort groups (level 0 means all) and clear the batch-active flag set by beginModelBatch. */ /* End a model draw batch: refresh all nine sort groups (level 0 means all) and clear the batch-active flag set by beginModelBatch. */ void submitModelBatch(void) {
#define s_modelBatchActive gModelBatchActive
    /* Submit all nine model sort groups and clear the batch flag. */
    int groupId = 0;

    do {
        MRModel_SubmitDisplayEntries(groupId);
        groupId++;
    } while (groupId < 9);
    s_modelBatchActive = 0;
#undef s_modelBatchActive
}

/* Restore the default GX material state, then release the model display entries for the given sort group; for the extra group 9 also empty the display-entry pool. */
/* Restore the default GX material state, then submit the model display entries for the given sort group; group 9 also empties the display-entry pool. */ void mrModelSubmitDisplayGroup(int groupId) {
    applyNullTransformRecord();
    MRModel_SubmitDisplayEntries(groupId);
    if (groupId == 9) {
        mrModelResetDisplayEntries();
    }
}

#pragma dont_inline on
/* End a run of model draws: reset sort group 9, the extra group that is not
 * part of submitModelBatch's nine, which also empties the display entry pool
 * (mrModelResetDisplayEntries).  Callers pair it with beginModelBatch, which starts a batch. */
/* End a model-draw run: submit sort group 9 (the extra group outside a batch's nine), which also empties the display-entry pool. */ void mrModelFlushDisplayEntries(void) {
    mrModelSubmitDisplayGroup(9);
}
#pragma dont_inline reset
void drSetCullModeSwap(void);
/* Tail-call alias: forwards the game-mode flag bit (in r3) to drSetCullModeSwap, which stores it to a global. */
/* Tail-call alias forwarding the flag in r3 to drSetCullModeSwap, which stores the surf cull-mode swap global. */ void drForwardCullModeSwap(void) { drSetCullModeSwap(); }

#pragma push
#pragma processor 750
#pragma opt_propagation on
#pragma opt_lifetimes off
void mrModelDrawIfVisible(int instanceId, const float *transform, int groupMask, float extraScale) {
    /* Transform the model instance's world rotation by the caller's 3x3 matrix,
     * add the matrix translation and a global draw-direction offset, then test
     * the resulting point against the view volume (isPointInViewVolumeNoDepth).  When it is
     * visible, queue the 12-float transform as the current draw state and draw
     * every group surface whose type bit is set in groupMask. */
    int i;
    struct {
        unsigned char status;
        float vector[3];
    } node;
    void *instance;
    void *groupList;
    float *worldRot;
    const float *input;

    instance = MRModel_GetInstance(instanceId);
    node.status = 1;
    worldRot = (float *)((char *)*(void **)((char *)instance + 4) + 0x20);
    input = transform;
    if (node.vector == worldRot) {
        float x, y, z;
        float m0, m3, m6, m1, m4, m7, m2, m5, m8;
        m3 = input[3];
        m4 = input[4];
        m5 = input[5];
        m0 = input[0];
        m1 = input[1];
        m2 = input[2];
        m6 = input[6];
        m7 = input[7];
        m8 = input[8];
        x = worldRot[0];
        y = worldRot[1];
        z = worldRot[2];
        node.vector[0] = z * m6 + (x * m0 + y * m3);
        node.vector[1] = z * m7 + (x * m1 + y * m4);
        node.vector[2] = z * m8 + (x * m2 + y * m5);
    } else {
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        float y;
        m10 = input[3];
        m00 = input[0];
        m20 = input[6];
        m11 = input[4];
        m01 = input[1];
        m21 = input[7];
        m12 = input[5];
        m02 = input[2];
        m22 = input[8];
        node.vector[0] = worldRot[2] * m20 + (worldRot[0] * m00 + worldRot[1] * m10);
        y = worldRot[1];
        node.vector[1] = worldRot[2] * m21 + (worldRot[0] * m01 + y * m11);
        y = worldRot[1];
        node.vector[2] = worldRot[2] * m22 + (worldRot[0] * m02 + y * m12);
    }
    {
        float tx = node.vector[0] + input[9];
        float ty = node.vector[1] + input[10];
        float tz = node.vector[2] + input[11];
        node.vector[0] = tx;
        node.vector[1] = ty;
        node.vector[2] = tz;
    }
    {
        float *vec = DrawList_getGlobalDrawDirection();
        float scale = lbl_80564EF4 * extraScale;
        node.vector[0] += vec[0] * scale;
        node.vector[1] += vec[1] * scale;
        node.vector[2] += vec[2] * scale;
        if (isPointInViewVolumeNoDepth(node.vector, &node.status, scale + *(float *)((char *)*(void **)((char *)instance + 4) + 0x1C)) != 0) {
            drSetExtrudeScale(extraScale);
            mrModelStatusHook(node.status);
            MRModelSetTransform((void *)transform);
            groupList = mrModelGetInstanceGroupList(instanceId);
            for (i = 0; i < *(int *)groupList; i++) {
                char *item = *(char **)((char *)groupList + 4) + i * 0x10;
                if (groupMask & (1 << *(int *)item)) {
                    drRenderSurface(*(int *)(item + 0xC));
                }
            }
        }
    }
}
#pragma pop
extern signed char gModelBatchActive;
extern int setCachedCullMode(int);
extern void *DrawList_getCurrentMatrix(void);
extern float PSQUATMultiply(void *, void *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline MRModel_LinkDisplayEntry
/* Draw a model instance under a temporary group mask of 8 and a cull mode: queue the caller's
 * bone vector {boneX, boneY, cullDistance}, transform the instance's stored world position by
 * the caller's 3x4 matrix and view-cull it; if visible, reset/submit display entries around a
 * pass that culls each masked group by its SPHL position's distance from the draw matrix and
 * links display entries for the group's eligible elements. */
void MRModel_SubmitInstanceWithBoneCull(int instanceId, const float *transform, int cullMode, float boneX, float boneY, float cullDistance) {
    register void *instanceRaw;
    void *node;
    int j;
    struct ElementList *elementList;
    int groupOffset;
    int nodeSlotOffset;
    int elementOffset;
    void *boneHandle;
    int transformRecord;
    struct GroupList *groupList;
    int i;
    struct GroupEntry *entry;
    unsigned char entryStatus;
    struct {
        unsigned char status;
        unsigned char pad[3];
        float depth;
        float groupPos[3];
        float instancePos[3];
    } local;
    struct ModelInstance *instance;
    float *storedPos;
    float *out;
    const float *input;
    float viewDepth;
    int savedCullMode;
    unsigned long savedGroupMask;

    boneHandle = ((void *(*)(float, float, float))queueBoneVec3Thunk)(boneX, boneY, cullDistance);
    savedCullMode = setCachedCullMode(cullMode);
    savedGroupMask = groupDrawMask;
    groupDrawMask = 8;
    instanceRaw = MRModel_GetInstance(instanceId);
    storedPos = (float *)((char *)*(void **)((char *)instanceRaw + 4) + 0x20);
    instance = (struct ModelInstance *)instanceRaw;
    out = local.instancePos;
    input = transform;
    if (out == storedPos) {
        float x, y, z;
        float m0, m3, m6, m1, m4, m7, m2, m5, m8;
        m3 = input[3];
        m4 = input[4];
        m5 = input[5];
        m0 = input[0];
        m1 = input[1];
        m2 = input[2];
        m6 = input[6];
        m7 = input[7];
        m8 = input[8];
        x = storedPos[0];
        y = storedPos[1];
        z = storedPos[2];
        out[0] = z * m6 + (x * m0 + y * m3);
        out[1] = z * m7 + (x * m1 + y * m4);
        out[2] = z * m8 + (x * m2 + y * m5);
    } else {
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        float y;
        m10 = input[3];
        m00 = input[0];
        m20 = input[6];
        m11 = input[4];
        m01 = input[1];
        m21 = input[7];
        m12 = input[5];
        m02 = input[2];
        m22 = input[8];
        out[0] = storedPos[2] * m20 + (storedPos[0] * m00 + storedPos[1] * m10);
        y = storedPos[1];
        out[1] = storedPos[2] * m21 + (storedPos[0] * m01 + y * m11);
        y = storedPos[1];
        out[2] = storedPos[2] * m22 + (storedPos[0] * m02 + y * m12);
    }
    {
        float tx = out[0] + input[9];
        float ty = out[1] + input[10];
        float tz = out[2] + input[11];
        out[0] = tx;
        out[1] = ty;
        out[2] = tz;
    }
    if (((int (*)(float, void *, unsigned char *, float *))isPointInViewVolume)(*(float *)((char *)*(void **)((char *)instanceRaw + 4) + 0x1C), local.instancePos, &local.status, &local.depth) != 0) {
        transformRecord = gxAllocTransformRecord((void *)transform);
        groupList = instance->groups;
        if ((unsigned char)gModelBatchActive == 0) {
            mrModelResetDisplayEntries();
        }
        nodeSlotOffset = instance->nodeSlot << 2;
        for (i = 0, groupOffset = 0; i < groupList->count; groupOffset += 0x10, i++) {
            int bitIndex;
            int ok;
            char *posBase;
            entry = (struct GroupEntry *)(groupList->items + groupOffset);
            bitIndex = entry->bitIndex;
            if (groupDrawMask & (1 << bitIndex)) {
                entryStatus = local.status;
                posBase = instance->groupPositions;
                if (posBase == 0) {
                    ok = 1;
                } else {
                    float *grot = (float *)(posBase + groupOffset);
                    if (local.groupPos == grot) {
                        float x, y, z;
                        float m0, m3, m6, m1, m4, m7, m2, m5, m8;
                        m3 = input[3];
                        m4 = input[4];
                        m5 = input[5];
                        m0 = input[0];
                        m1 = input[1];
                        m2 = input[2];
                        m6 = input[6];
                        m7 = input[7];
                        m8 = input[8];
                        x = grot[0];
                        y = grot[1];
                        z = grot[2];
                        local.groupPos[0] = z * m6 + (x * m0 + y * m3);
                        local.groupPos[1] = z * m7 + (x * m1 + y * m4);
                        local.groupPos[2] = z * m8 + (x * m2 + y * m5);
                    } else {
                        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
                        float y;
                        m10 = input[3];
                        m00 = input[0];
                        m20 = input[6];
                        m11 = input[4];
                        m01 = input[1];
                        m21 = input[7];
                        m12 = input[5];
                        m02 = input[2];
                        m22 = input[8];
                        local.groupPos[0] = grot[2] * m20 + (grot[0] * m00 + grot[1] * m10);
                        y = grot[1];
                        local.groupPos[1] = grot[2] * m21 + (grot[0] * m01 + y * m11);
                        y = grot[1];
                        local.groupPos[2] = grot[2] * m22 + (grot[0] * m02 + y * m12);
                    }
                    {
                        float tx = local.groupPos[0] + input[9];
                        float ty = local.groupPos[1] + input[10];
                        float tz = local.groupPos[2] + input[11];
                        local.groupPos[0] = tx;
                        local.groupPos[1] = ty;
                        local.groupPos[2] = tz;
                    }
                    {
                        float *matPos = (float *)DrawList_getCurrentMatrix() + 9;
                        float dist = PSQUATMultiply(local.groupPos, matPos);
                        float tol = *(const float *)(posBase + groupOffset + 12);
                        ok = (dist - tol) < cullDistance;
                    }
                }
                if (!ok)
                    continue;
                viewDepth = local.depth;
                elementList = entry->elements;
                for (j = 0, elementOffset = 0; j < elementList->count; elementOffset += 4, j++) {
                    int valid = 0;
                    struct ModelElement *elem = (struct ModelElement *)*(void **)(elementList->items + elementOffset);
                    unsigned int type = elem->type;
                    if (type < 13) {
                        int skip;
                        valid = 1;
                        switch (type) {
                        case 4:
                        case 6:
                        case 9:
                        case 11:
                            skip = 1;
                            break;
                        default:
                            skip = 0;
                            break;
                        }
                        if (skip) valid = 0;
                    }
                    if (valid) {
                        void *lookupData;
                        node = *(void **)(nodeSlotOffset + (int)elem + 0x14);
                        ((void (*)(void *, void *, int, int, int))MRModel_LinkDisplayEntry)(entry, node, transformRecord, (int)boneHandle, entryStatus);
                        lookupData = ((void *(*)(void *))noopModelDisplayDataLookup)((void *)entry->id);
                        clampTextureSlotWeight(*(int *)node, lookupData, viewDepth, *(float *)((char *)lookupData + 0x18));
                    }
                }
            }
        }
        if ((unsigned char)gModelBatchActive == 0) {
            MRModel_SubmitDisplayEntries(-1);
        }
    }
    groupDrawMask = savedGroupMask;
    setCachedCullMode(savedCullMode);
}
#pragma pop
/* Sets gModelMode, the model manager's mode selector: 1 normally, 2 when
 * the caller requests the alternate mode (non-zero flag). */
/* Set the model manager's mode selector gModelMode to 1 normally, or 2 when the alternate-mode flag is non-zero. */ void MRModel_SetMode(s32 useAltMode) {
    s32 mode;

    mode = 1;
    if (useAltMode != 0) {
        mode = 2;
    }
    gModelMode = mode;
}

/* mrmodel: forward to the model-manager hook (mrModelHookNoop), a no-op in this build. */
/* Tail-branch thunk over the empty model-manager hook mrModelHookNoop. */ void mrModelHookNoopThunk(void) {
    mrModelHookNoop();
}

extern void waterAmplitudeHook(void);
/* mrmodel: forward the water-amplitude config value to the model-config setter
 * (waterAmplitudeHook, a no-op in this build). */
/* Forwards the water-amplitude config value to the model-config setter waterAmplitudeHook (a no-op in this build). */ void setWaterAmplitude(float waterAmplitude) { waterAmplitudeHook(); }

extern int groupDrawMask;
extern int releaseResourceEntry(void *, void *, int);

