#include "types.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct PhobNode {
    s32 value;
    struct PhobNode *next;
} PhobNode;

extern s32 phobNodePool;
extern s32 phobGridLists;
extern s32 bigPhobList;
extern void fn_80128668(s32);
extern void freeNewArrayBlock(s32);
extern void *freePhobListHead;
extern char phobListStrings[];
extern void Abend_Panic(const char *, ...);
#pragma dont_inline on
#pragma scheduling invalid_target
/* Pop one node from the PhobList free list, panicking when empty. */ void *popFromPhobList(void) {
#define sFreeNodeHead freePhobListHead
#define sOutOfNodesMsg phobListStrings
    void *popped = sFreeNodeHead;
    if (popped) {
        sFreeNodeHead = ((void **)popped)[1];
        ((void **)popped)[1] = 0;
        return popped;
    }
    Abend_Panic(sOutOfNodesMsg);
#undef sFreeNodeHead
#undef sOutOfNodesMsg
    return 0;
}
#pragma scheduling on
#pragma dont_inline reset

/* Push a node onto the global free list: link its next field to the old head, then make it the new head. */
void __AXPushCallbackStack(void *arg0) {
#define sFreeNodeHead freePhobListHead
    *((void **)arg0 + 1) = sFreeNodeHead;
    sFreeNodeHead = arg0;
#undef sFreeNodeHead
}

extern void *operatorNewArray(s32, void *);
extern s32 constructNewArray(void *, void *, s32, s32, s32);
extern void *operatorNew(s32, void *);
extern void NWC24Data_Init_801B6098(s32 *);
extern void initPhobGridCell(s32 *);
extern s32 phobNodeCount;
#pragma scheduling invalid_target
/* Initialize the phob collision lists: allocate the pool of phobNodeCount 8-byte nodes and put them all on the free list, allocate the 100x100 grid of cell list heads and the single big-phob list head. */ void initPhobPools(void) {
    /* Initialize the Phob (physics object) node pools and free list. */
    s32 nodeCount;
    s32 nodeOffset;
    s32 index;
    void *node;
    void *block;

    nodeCount = phobNodeCount;
    block = operatorNewArray((nodeCount << 3) + 0x10, phobListStrings + 0x18);
    phobNodePool = constructNewArray(block, (void *)NWC24Data_Init_801B6098, 0, 8, nodeCount);
    block = operatorNewArray(0x9C50, phobListStrings + 0x28);
    phobGridLists = constructNewArray(block, (void *)initPhobGridCell, 0, 4, 0x2710);
    nodeCount = 0;
    freePhobListHead = 0;
    node = operatorNew(4, phobListStrings + 0x34);
    if (node != 0) {
        *(s32 *)node = nodeCount;
    }
    bigPhobList = (s32)node;
    index = 0;
    nodeOffset = 0;
    while (index < phobNodeCount) {
        index++;
        node = (u8 *)phobNodePool + nodeOffset;
        *(void **)((u8 *)node + 4) = freePhobListHead;
        nodeOffset += 8;
        freePhobListHead = node;
    }
}
#pragma scheduling on
/* Pool-element initializer (passed to constructNewArray): zero the 4-byte element. */
/* constructNewArray element initializer for the phob grid: zero each 4-byte cell-list head. */ void initPhobGridCell(s32 *element) {
    *element = 0;
}

void NWC24Data_Init_801B6098(s32 *data) {
    /* Zero the first two words of the record (used as the 8-byte pool-element init callback). */
    data[0] = 0;
    data[1] = 0;
}

/* Free the phob (physics object) pools: the big-phob list node and the node/cell-grid buffers. */
void freePhobPools(void) {
    fn_80128668(bigPhobList);
    if (phobNodePool != 0) freeNewArrayBlock(phobNodePool - 0x10);
    if (phobGridLists != 0) freeNewArrayBlock(phobGridLists - 0x10);
}

static inline s32 GridCell(f32 v) {
    s32 i;
    v += 1000.0f;
    i = (s32)(v / 20.0f);
    if (i < 0)
        i = 0;
    else if (i >= 0x64)
        i = 0x63;
    return i;
}

/* Returns the PhobList head for an object at pos with bounding radius: objects
   larger than one 20-unit grid cell go into the global bigphoblist (bigPhobList),
   and smaller ones go into the 100x100 XZ cell grid (phobGridLists). */
/* Return the phob list head for a bounding sphere: radius > 20 units goes to bigPhobList, otherwise the 100x100 XZ cell list. */ s32 getPhobList(void *position, f32 radius) {
    s32 cellX;
    s32 cellZ;
    if (radius > 20.0f)
        return bigPhobList;
    cellX = GridCell(((f32 *)position)[0]);
    cellZ = GridCell(((f32 *)position)[2]);
    return phobGridLists + ((cellX + cellZ * 0x64) * 4);
}

#pragma sym off
/*
 * PhobList gather: collects the phob (physics object) lists to test against a
 * point. The world's XZ plane is a 100x100 grid of 20-unit cells starting at
 * -1000 (phobGridLists, "phoblist": one list head per cell). Returns in outLists
 * the cells touched by a 9.6-unit box around pos (1, 2 or 4 of them), followed
 * by the "bigphoblist" (bigPhobList) of objects too large for a cell;
 * *outCount receives how many lists were written.
 */
/* Gathers the phob grid-cell lists touched by a box around a point, plus the big-phob list, for collision queries. */ void gatherPhobLists(u32 *outLists, s32 *outCount, const f32 *pos) {
    s32 minX = GridCell(pos[0] - 9.599999f);
    s32 maxX = GridCell(9.599999f + pos[0]);
    s32 minZ = GridCell(pos[2] - 9.599999f);
    s32 maxZ = GridCell(9.599999f + pos[2]);
    if (minX != maxX) {
        if (minZ != maxZ) {
            *outCount = 4;
            outLists[0] = phobGridLists + ((minX + minZ * 100) * 4);
            outLists[1] = phobGridLists + ((maxX + minZ * 100) * 4);
            outLists[2] = phobGridLists + ((minX + maxZ * 100) * 4);
            outLists[3] = phobGridLists + ((maxX + maxZ * 100) * 4);
        } else {
            *outCount = 2;
            outLists[0] = phobGridLists + ((minX + minZ * 100) * 4);
            outLists[1] = phobGridLists + ((maxX + minZ * 100) * 4);
        }
    } else if (minZ != maxZ) {
        *outCount = 2;
        outLists[0] = phobGridLists + ((minX + minZ * 100) * 4);
        outLists[1] = phobGridLists + ((minX + maxZ * 100) * 4);
    } else {
        *outCount = 1;
        outLists[0] = phobGridLists + ((minX + minZ * 100) * 4);
    }
    {
        /* Big phobs are always tested. */
        outLists[(*outCount)++] = bigPhobList;
    }
}
#pragma sym on
extern void *popFromPhobList(void);
extern void __AXPushCallbackStack(void *);
extern char lbl_80335F20[];
/* Push a new PhobList node holding value onto the front of *head, taking the node from the free list. */ void pushOntoPhobList(void **head, s32 data) {
    /* Allocate a node, store the value, and push it onto the front of the list. */
    void *node = popFromPhobList();
    *(s32 *)node = data;
    *(void **)((u8 *)node + 4) = *head;
    *head = node;
}

#pragma scheduling on
#pragma dont_inline on
/* Remove the first node storing value from a PhobList and recycle the node onto
 * the free list; log "PhobList: removing unknown phob" if no node matched. */
/* Remove the first node whose value matches from a PhobList, recycle that node onto the free list, and panic if no node held the value. */ void removeFromPhobList(void **head, void *value) {
    PhobNode *node = *head;
    PhobNode *prev;
    PhobNode *cur;
    if ((void *)node->value == value) {
        *head = node->next;
        __AXPushCallbackStack(node);
        return;
    }
    prev = node;
    while ((cur = prev->next) != 0) {
        if ((void *)cur->value == value) {
            prev->next = cur->next;
            __AXPushCallbackStack(cur);
            return;
        }
        prev = cur;
    }
    Abend_Panic(lbl_80335F20);
}
