#include <types.h>
extern char internalAllocLabel[];

#pragma cplusplus on
class Dummy80128EF0 {
public:
    virtual void d0(s32, void *, s32) {}
    virtual void d1(s32, void *, s32) {}
    virtual void d2(s32, void *, s32) {}
};
#pragma cplusplus off

extern char heapVerboseFlag;
/* sAllocSourceNameTable: the four allocation-source names, indexed by the source id stored at
   heap block header +0x30 -- 0 "new[]", 1 "MemAlloc", 2 "MemAllocPhys", 3 "new". */
__declspec(section ".data") extern u32 sAllocSourceNameTable;
/* sUnknownSourceName: the string "unknown", the name for an out-of-range source id. */
extern u32 sUnknownSourceName;
extern char sMemVerifyAllFails[];
extern char sMemBeginTag[];
extern u8 gHeapEnabled;
extern s32 gNewAllocLabel;
extern s32 kNewAllocFallback;
extern char gHeapRingPrimary[];
extern char gMemDebugStrings[];
extern char sUnknownName[];
extern char kNewNoNameMsg[];
extern char gHeapRingSecondary[];
extern s32 gHeapPendingSize;
extern s32 gHeapReadyFlag;
extern s32 gHeapBufferHandle;
extern char gUseSecondaryHeapRing;
extern char sLightStackMaxAllocMsg[];
void MemDumpRing(void *);

s32 alignUp(s32, s32);
void Abend_Log(void *, void *, void *, ...);
s32 Abend_Panic(void *, void *);
void MemAllocRing(void *, void *, s32);
void getMemoryArenaBounds(s32, void *, void *);
void MemRingInit(void *, s32, s32);
extern void *memset(void *, int, unsigned long);

/* Header of one tagged ring-heap ("STKA") allocation: 0x40 bytes sitting immediately
   before the user pointer that MemRingAlloc hands out. See the debug-heap docs page. */
typedef struct HeapBlockHeader {
    u32 signature;                 /* +0x00 "STKA" magic (0x53544B41) */
    char name[0x20];               /* +0x04 allocation tag / source name */
    u8 allocated;                  /* +0x24 1 while in use, cleared on free */
    u8 pad25[3];
    s32 alignedSize;               /* +0x28 request rounded up to 0x40 */
    s32 requestedSize;             /* +0x2C request as the caller made it */
    s32 allocSource;               /* +0x30 allocation source id (see getAllocSourceName) */
    struct HeapBlockHeader *newer; /* +0x34 head of the ring's live-record list */
    u8 pad38[4];
    u32 trailingSignature;         /* +0x3C "STKA" magic */
} HeapBlockHeader;

/* Control block of one debug heap ring (the object behind gHeapRingPrimary /
   gHeapRingSecondary): a C++ object whose vtable's third slot allocates from the ring,
   followed by the cursor and bookkeeping words that MemRingInit seeds and MemRingAlloc
   maintains. */
typedef struct HeapRingControl {
    void *vtable;            /* +0x00 vtable: slot 2 is the ring's alloc(size, label, source) */
    s32 usedOffset;          /* +0x04 bytes in use -- the write cursor past the last block */
    s32 capacity;            /* +0x08 size of the ring buffer in bytes */
    u8 *base;                /* +0x0C address of the ring buffer */
    HeapBlockHeader *newest; /* +0x10 newest block header (head of the live-record list) */
    s32 peakUsed;            /* +0x14 high-water mark of usedOffset */
    u8 *lowWater;            /* +0x18 lowest block start seen (0x02000000 while unset) */
    u8 *highWater;           /* +0x1C highest block end seen */
} HeapRingControl;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Returns the allocation-routine name string for a heap block's source id, "unknown" when out of range. */ u32 getAllocSourceName(s32 sourceId) {
    /* Name of the routine a heap block was allocated through, looked up by the
     * source id stored at block header +0x30 (0 "new[]", 1 "MemAlloc",
     * 2 "MemAllocPhys", 3 "new"); "unknown" when the id is out of range.
     * The four pointers are copied off the table first, then indexed. */
    const char *names[4];
    const char **cursor = (const char **)&sAllocSourceNameTable;
    names[0] = *cursor++;
    names[1] = *cursor++;
    names[2] = *cursor++;
    names[3] = *cursor;
    if (sourceId >= 0 && (u32)sourceId < 4) return (u32)names[sourceId];
    return (u32)&sUnknownSourceName; /* "unknown" */
}
#pragma scheduling off
/* Round value up to the next multiple of alignment (alignment is a power of two). */ s32 alignUp(s32 value, s32 alignment) {
    /* (value + alignment - 1) & ~(alignment - 1): correct because alignment is a power of two. */
    return ((value + alignment) - 1) & ~(alignment - 1);
}
#pragma scheduling on
/* No-op heap-manager begin hook: initHeapManager passes the "MemBegin" region tag,
   which this profiling stub ignores. */ void heapBeginHook(char *heapTag) {

}

extern char sMemBeginTag[];
extern u32 sAllocSourceNameTable;
extern u32 sUnknownSourceName;
extern char sMemVerifyAllFails[];
#pragma scheduling invalid_target
int initHeapManager(void) {
    s32 mem1Base, mem2Base, mem1Size, mem2Size;
    /* Start the heap manager, mark it ready, and seed the MEM1/MEM2 ring buffers
       with their arena bounds, keeping the primary base as the buffer handle. */
    ((void (*)(char *))heapBeginHook)(sMemBeginTag);
    gHeapReadyFlag = 1;
    gHeapPendingSize = 0;
    mem2Base = 0;
    mem2Size = 0;
    getMemoryArenaBounds(0, &mem1Base, &mem1Size);
    getMemoryArenaBounds(1, &mem2Base, &mem2Size);
    MemRingInit(&gHeapRingPrimary, mem1Base, mem1Size);
    MemRingInit(&gHeapRingSecondary, mem2Base, mem2Size);
    gHeapBufferHandle = mem1Base;
    return 1;
}
#pragma scheduling on
extern void noopHeapBufferRelease(void);
#pragma dont_inline on
/* Shut down heap ring buffers: report usage for both regions, invoke the
   release callback on the primary buffer handle, then clear buffer globals. */
void shutdownHeapRings(void) {
    MemDumpRing(gHeapRingPrimary);
    MemDumpRing(gHeapRingSecondary);
    ((void (*)(s32))noopHeapBufferRelease)(gHeapBufferHandle);
    gHeapBufferHandle = 0;
    gHeapReadyFlag = 0;
}
#pragma dont_inline reset

/* No-op heap-subsystem checkpoint called once per frame by the root-mode UI update
   (right after UiGroup_Notify); the debug check does nothing in this build. */ void heapFrameCheckpoint(void) {

}

void setHeapPendingSize(s32 size) {
    /* Store the pending heap size that the next MemAllocRing allocation will consume. */
    #define heapPendingSize gHeapPendingSize
    heapPendingSize = size;
    #undef heapPendingSize
}

/* Select the secondary heap ring (gUseSecondaryHeapRing = 1) when its size word is
   positive. The bit trick (-v & ~v) >> 31 is 1 exactly when v > 0. */ void selectHeapRing(void) {
    s32 secondarySize = ((HeapRingControl *)gHeapRingSecondary)->capacity;
    gUseSecondaryHeapRing = (u32)((-secondarySize) & ~secondarySize) >> 31;
}

#define heapRingPrimary   gHeapRingPrimary
#define heapRingSecondary gHeapRingSecondary
/* Bytes currently allocated from the primary (0) or secondary (1) heap ring, else 0. */ s32 getHeapRingAllocBytes(s32 ring) {
    if (ring == 0) return ((HeapRingControl *)gHeapRingPrimary)->usedOffset;
    if (ring == 1) return ((HeapRingControl *)gHeapRingSecondary)->usedOffset;
    return 0;
}

extern char kMemAllocDisabledMsg[];
s32 heapNoopHook(void);
void *MemRingAlloc(void *, s32, char *, s32);
#pragma cplusplus on
#pragma scheduling invalid_target
/* MemAllocRing: allocate `size` bytes from a debug heap ring, tagged with `label` and the allocation source id. */ extern "C" void MemAllocRing(void *label, void *size, s32 allocSource) {
    /* MemAlloc: allocate `size` bytes out of the debug heap ring, tagged with
     * `label` and the allocation source id (0 "new[]", 1 "MemAlloc",
     * 2 "MemAllocPhys", 3 "new" -- see getAllocSourceName).  Called through the
     * wrappers below, and with the "unknown" tag by the default-new wrapper.
     *
     * With the heap subsystem switched off nothing is allocated, the call is
     * only logged when the verbose flag is set.  When setHeapPendingSize parked an
     * alignment on the allocator, the ring is first padded with an anonymous
     * "internal" block so that this allocation starts on one of its boundaries,
     * and the request is consumed.  The block itself comes from the secondary
     * ring when selectHeapRing selected it and from the primary ring otherwise;
     * that selection goes back to the primary ring afterwards. */
    #define heapEnabled     gHeapEnabled
    #define heapVerbose     heapVerboseFlag
    #define heapPendingSize gHeapPendingSize
    #define heapUseSecondary gUseSecondaryHeapRing
    #define memAllocDisabledMsg kMemAllocDisabledMsg /* "MemAlloc(%s): Subsystem is disabled." */

    /* The heap rings are C++ objects; their vtable's third slot allocates from
     * them (label and source id go along with the size). */
    struct HeapRing {
        virtual void d0();
        virtual void d1();
        virtual void *alloc(s32 size, void *label, s32 allocSource);
    };
    void *ring;
    void *padBlock;
    s32 ringPos;

    heapNoopHook();
    if (heapEnabled == 0 && (u8)heapVerbose != 0) {
        ((s32 (*)(const char *, ...))Abend_Panic)(memAllocDisabledMsg, label);
    }

    if (heapPendingSize != 0) {
        if ((u8)heapUseSecondary == 0) {
            if (heapPendingSize > 0x40) {
                ring = heapRingPrimary;
                ringPos = *(s32 *)((u8 *)ring + 0xC) +
                          *(s32 *)((u8 *)ring + 4);
                if (((ringPos + 0x40) & (heapPendingSize - 1)) != 0) {
                    padBlock = ((HeapRing *)ring)->alloc(
                        (heapPendingSize - 1) &
                            (heapPendingSize - ((ringPos + 0x80) & (heapPendingSize - 1))),
                        internalAllocLabel, 3);
                    *(u8 *)((u8 *)padBlock - 0x1C) = 0;
                }
            }
        } else if (heapPendingSize > 0x40) {
            ring = heapRingSecondary;
            ringPos = *(s32 *)((u8 *)ring + 0xC) +
                      *(s32 *)((u8 *)ring + 4);
            if (((ringPos + 0x40) & (heapPendingSize - 1)) != 0) {
                padBlock = ((HeapRing *)ring)->alloc(
                    (heapPendingSize - 1) &
                        (heapPendingSize - ((ringPos + 0x80) & (heapPendingSize - 1))),
                                            internalAllocLabel, 3);
                *(u8 *)((u8 *)padBlock - 0x1C) = 0;
            }
        }
        heapPendingSize = 0;
    }

    if ((u8)heapUseSecondary != 0) {
        ((void *(*)(void *, void *, void *, s32))MemRingAlloc)(
            heapRingSecondary, size, label, allocSource);
    } else {
        ((void *(*)(void *, void *, void *, s32))MemRingAlloc)(
            heapRingPrimary, size, label, allocSource);
    }
    heapUseSecondary = 0;
    #undef heapEnabled
    #undef heapVerbose
    #undef heapPendingSize
    #undef heapUseSecondary
    #undef memAllocDisabledMsg

}
#pragma scheduling on
#pragma cplusplus off

/* taggedMemAlloc: allocate `size` bytes tagged with `label` from the debug heap ring, via MemAllocRing with allocation source id 1 ("MemAlloc"). */
s32 taggedMemAlloc(void *label, void *size) {
    MemAllocRing(label, size, 1);
}

/* Debug heap allocation wrapper: allocate `size` bytes tagged with `label`, using allocation source id 2 ("MemAllocPhys"). */ void AllocPhysHeap(void *label, void *size) {
    MemAllocRing(label, size, 2);
}

/* Named heap allocation through C++ operator new (source id 3): allocate `size` bytes
   from the debug heap ring, tagged with `label` as the allocation's source name. */ void operatorNew(void *size, void *label) {
    MemAllocRing(label, size, 3);
}

/* Debug allocator wrapper: allocate a size-byte block through the "new[]" source (id 0), tagged with label. */
void operatorNewArray(s32 size, void *label) {
    MemAllocRing(label, (void *)size, 0);
}

#pragma opt_propagation off
/* The scalar `new` operator: allocate `size` bytes through MemAllocRing under the
   "new" source id (3), tagged with the debug allocation label parked in
   gNewAllocLabel, or the literal "<unknown>" when no label was set.  With the heap
   subsystem switched off the request is reported through Abend_Panic and the
   no-allocation fallback is returned instead. */
s32 defaultOperatorNew(s32 size) {
    if (gHeapEnabled == 0)
        goto do_log;
    {
        void *label;
        switch ((s32)gNewAllocLabel) {
        case 0:
            label = sUnknownName; /* "<unknown>" */
            break;
        default:
            label = (void *)gNewAllocLabel;
            break;
        }
        return ((s32 (*)(void *, void *, s32))MemAllocRing)(label, (void *)size, 3);
    }
do_log:
    ((s32 (*)(const char *, ...))Abend_Panic)(kNewNoNameMsg, size);
    return kNewAllocFallback;
}
#pragma opt_propagation reset
extern char kMemFreeDisabledMsg[];
void freeRingHeapBlock(void *, u8 *, s32, s32);
#pragma dont_inline on
#pragma scheduling invalid_target
void MemFreeRing(s32 ptr, s32 allocSource) {
    /* Free the ring-buffer allocation at `ptr` back to the debug heap: pick the
     * ring whose address range owns the block (primary first) and free it there.
     * With the heap subsystem switched off nothing is freed, and the call is only
     * logged when the verbose flag is set. */
    #define heapEnabled        gHeapEnabled
    #define heapVerbose        heapVerboseFlag
    #define memFreeDisabledMsg kMemFreeDisabledMsg /* "MemFree: Subsystem is disabled." */
    s32 inPrimaryBuffer;
    u32 bufferStart;
    u32 bufferEnd;

    if (((s32)heapEnabled == 0) || (ptr != 0)) {
        heapNoopHook();
        if (((s32)heapEnabled == 0) && ((u8)heapVerbose != 0))
            ((s32 (*)(const char *, ...))Abend_Panic)(memFreeDisabledMsg);

        inPrimaryBuffer = 0;
        bufferStart = (u32)((HeapRingControl *)heapRingPrimary)->base;
        if ((u32)ptr >= bufferStart) {
            bufferEnd = bufferStart + ((HeapRingControl *)heapRingPrimary)->capacity;
            if ((u32)ptr < bufferEnd)
                inPrimaryBuffer = 1;
        }
        if (inPrimaryBuffer != 0) {
            ((void (*)(void *, u8 *, s32))freeRingHeapBlock)(heapRingPrimary, (u8 *)ptr, allocSource);
            return;
        }
        ((void (*)(void *, u8 *, s32))freeRingHeapBlock)(heapRingSecondary, (u8 *)ptr, allocSource);
    }
    #undef heapEnabled
    #undef heapVerbose
    #undef memFreeDisabledMsg
}
#pragma scheduling on
#pragma dont_inline reset

/* Raise the heap verbose flag (counterpart of clearHeapVerboseFlag; isSaveStateClear reads it). */
void setHeapVerboseFlag(void) {
    heapVerboseFlag = 1;
}

extern char heapVerboseFlag;
/* Lower the heap verbose flag (counterpart of setHeapVerboseFlag; isSaveStateClear reads it). */
void clearHeapVerboseFlag(void) {
    heapVerboseFlag = 0;
}

/* Return nonzero while the save-state flag (heapVerboseFlag) is clear. */ s32 isSaveStateClear(void) {
    u8 flag = heapVerboseFlag;
    return flag == 0;
}

/* No-op release callback for the primary heap buffer handle: heap shutdown
   (shutdownHeapRings) invokes it with the buffer handle, but this build does nothing. */ void noopHeapBufferRelease(void) {

}

/* AX "get studio name" accessor stub, dispatched indirectly through a
 * function-pointer table. Returns the studio-name string; this build keeps
 * the placeholder "<unknown>" in sUnknownName. */
const char* __AXGetStudio_80129164(void) {
    #define s_studioName sUnknownName
    return s_studioName;
    #undef s_studioName
}

/* Report 1 when value lies in the half-open range [region[1], region[1] + region[3]) of a memory-region descriptor, else 0. */ s32 isValueInRegion(void *region, u32 value) {
    /* 1 when value falls in the half-open range [region[1], region[1] + region[3])
     * held by this memory-region descriptor, 0 otherwise. */
    u32 start = ((u32 *)region)[1];
    s32 result = 0;
    if (value >= start && value < start + ((u32 *)region)[3]) {
        result = 1;
    }
    return result;
}

/* Return an arena descriptor's used byte count: word 2 (offset 0x8), the used
 * side of the used/capacity pair that arenaFreeSpace subtracts. */
s32 getArenaUsedSize(void *descriptor) { return ((s32 *)descriptor)[2]; }

/* Free space of an arena region: difference of its two 32-bit count fields (word 3 minus word 2), e.g. capacity minus used. */ s32 arenaFreeSpace(void *region) { return ((s32 *)region)[3] - ((s32 *)region)[2]; }

/* Return this memory descriptor's word-3 count field (offset 0xC), the "capacity" side of the capacity/used pair in arenaFreeSpace. */
s32 regionCapacity(void *region) {
    /* Capacity of a memory-region descriptor: its word-3 count field (offset 0xC),
     * the "capacity" side of the capacity/used pair used by arenaFreeSpace. */
    return ((s32 *)region)[3];
}

/* Empty no-op hook, first of the adjacent heap-init stubs (noopStub801291BC /
   heapNoopStub801291C0 / heapNoopStub801291C4) that intentionally do nothing. */ void noopStub801291BC(void) {

}

/* Empty no-op hook, second of the adjacent run noopStub801291BC / heapNoopStub801291C0 /
   heapNoopStub801291C4; does nothing. */ void heapNoopStub801291C0(void) {

}

/* Empty no-op stub, third of the adjacent run noopStub801291BC / heapNoopStub801291C0 /
   heapNoopStub801291C4; nothing calls it, so it just returns. */ void heapNoopStub801291C4(void) {

}

/* Report 1 when value points into this heap's ring buffer, [buffer[3], buffer[3] + buffer[2]), else 0. */ s32 isValueInHeapRingBuffer(void *buffer, u32 value) {
    u32 bufferStart = ((u32 *)buffer)[3];
    s32 result = 0;
    if (value >= bufferStart) {
        u32 bufferEnd = bufferStart + ((u32 *)buffer)[2];
        if (value < bufferEnd) result = 1;
    }
    return result;
}

/* Return this heap region's base field (offset 0x4), the lower bound used by arenaUsedBytes. */ s32 heapRegionBase(void *region) {
#define HEAP_BASE_INDEX 1
    s32 base = ((s32 *)region)[HEAP_BASE_INDEX];
    return base;
}

/* Bytes currently used in this heap region: high-water mark (+0x08) minus base (+0x04). */ s32 arenaUsedBytes(void *region) {
    return ((s32 *)region)[2] - ((s32 *)region)[1];
}

/* Return this heap region's high-water-mark field (offset 0x8), the upper bound used by arenaUsedBytes. */ s32 heapRegionHighWater(void *region) { return ((s32 *)region)[2]; }

/* Empty no-op stub in the heap/ring region, first of the adjacent pair
   noopStub80129214 / noopStub80129218; the heap code calls nothing here. */ void noopStub80129214(void) {

}

/* Empty no-op stub, second of the pair noopStub80129214 / noopStub80129218; does nothing. */
void noopStub80129218(void) {

}

#pragma cplusplus on
#pragma scheduling invalid_target
/* Pad a heap ring (as MemAllocRing does for a pending alignment) so the next block
   starts 0x40-byte aligned: if (used at +4 + cursor at +0xC + 0x40) is not aligned to
   the requested buffer size, allocate a padding block through the ring's alloc vfunc
   and clear the flag byte at offset -0x1C. */ extern "C" void padHeapRing(void *ring, s32 pendingSize) {
    struct Ring {
        virtual void d0();
        virtual void d1();
        virtual void *alloc(s32, void *, s32);
    };
    void *ring2;
    void *padBlock;
    s32 ringPos;
    s32 mask;
    s32 size;
    s32 offset;
    if (pendingSize <= 0x40)
        return;
    ring2 = ring;
    size = pendingSize;
    mask = size - 1;
    ringPos = (s32)((HeapRingControl *)ring2)->base + ((HeapRingControl *)ring2)->usedOffset;
    if (((ringPos + 0x40) & mask) != 0) {
        offset = mask & (size - ((ringPos + 0x80) & mask));
        padBlock = ((Ring *)ring2)->alloc(offset, internalAllocLabel, 3);
        ((HeapBlockHeader *)((u8 *)padBlock - 0x40))->allocated = 0;
    }
}
#pragma scheduling on
#pragma cplusplus off
void MemFreeRing(s32, s32);

/* Free a "MemAlloc"-source (id 1) heap block through the ring-buffer free routine. */
void freeRingAllocBlock(s32 block) {
    MemFreeRing(block, 1);
}

/* Free a block allocated through MemAllocPhys (allocation source id 2):
   hand it and the source id to MemFreeRing, which routes it to the right heap. */
void freePhysBlock(s32 block) {
    MemFreeRing(block, 2);
}

/* The game's C++ operator delete: releases an object that was allocated with plain
   `new` (allocation source id 3, see getAllocSourceName) by handing it to MemFreeRing,
   which picks the ring heap that owns the address before freeing. Callers pass the
       object pointer here cast to an integer. Kept as fn_80128668 globally because most
         of the game's units alias it locally under its operator-delete name; a global
         rename (e.g. to operatorDelete) was refused: it would rebuild 256 units, over
         the 50-unit rename limit (same situation as fn_8000D838, docs fact 10). */
void fn_80128668(s32 object) {
    MemFreeRing(object, 3);
}

/* Free a block allocated through new[] (allocator source id 0) via MemFreeRing,
   which routes it to the right heap by address range. */
void freeNewArrayBlock(s32 block) {
    MemFreeRing(block, 0);
}

#pragma scheduling invalid_target
/* Shrink a ring-heap block by `size` rounded down to 64: reduce the aligned size
   (header+0x28, i.e. data-0x18) and the requested size (header+0x2C, data-0x14) and the
   primary ring's used counter (+4), then re-stamp the STKA signature at the new end. */ void shrinkRingBlock(void *block, s32 size) {
    HeapBlockHeader *header = (HeapBlockHeader *)((u8 *)block - 0x40);
    s32 shrinkAmount = size & ~0x3F;
    s32 markerOffset;
    u32 marker;

    header->alignedSize -= shrinkAmount;
    header->requestedSize -= shrinkAmount;
    ((HeapRingControl *)gHeapRingPrimary)->usedOffset -= shrinkAmount;
    markerOffset = ((s32 (*)(s32, s32))alignUp)(header->requestedSize, 4);
    marker = 0x53544B41;
    *(u32 *)((u8 *)block + markerOffset) = marker;
}
#pragma scheduling on
/* Initialize a MemAlloc heap ring descriptor: record its capacity and base address,
 * zero the cursor, live-record list and peak, and log the ring's range when a base is
 * given (seeding lowWater with the 0x02000000 sentinel). A ring requested with a size
 * but without a base address is a bug: panic with the size in KB. */
void MemRingInit(void *ring, s32 baseAddr, s32 sizeBytes) {
    HeapRingControl *heapRing = (HeapRingControl *)ring;
    char *messages = gMemDebugStrings; /* MemAlloc string table */
    s32 zero = 0;
    heapRing->capacity = sizeBytes;
    heapRing->usedOffset = zero;
    heapRing->newest = NULL;
    heapRing->base = (u8 *)baseAddr;
    if (baseAddr != 0) {
        Abend_Log(messages + 0xE8, (void *)baseAddr, (void *)sizeBytes);
        Abend_Log(messages + 0x10C, (void *)heapRing->base, (void *)((u8 *)heapRing->base + heapRing->capacity));
        heapRing->highWater = NULL;
        heapRing->peakUsed = zero;
        heapRing->lowWater = (u8 *)0x02000000;
        return;
    }
    if (sizeBytes == 0) {
        heapRing->highWater = NULL;
        heapRing->peakUsed = zero;
        return;
    }
    ((s32 (*)(const char *, ...))Abend_Panic)(messages + 0x130, (void *)(sizeBytes / 1024));
}

#pragma push
#pragma cplusplus on
/* Dump one debug heap ring's usage stats; if it recorded an allocation error, flush it and panic. */ extern "C" void MemDumpRing(void *ringObject) {
    struct Obj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void m14(s32);
    };
    struct S {
        void *vtable;
        s32 errorCode;
        s32 endOffset;
        s32 currentUsed;
        s32 f10;
        s32 startOffset;
        u32 highWaterMark;
        u32 capacity;
    };
    struct S *ring = (struct S *)ringObject;

    /* Print ring-buffer usage stats and abort if an allocation error was recorded. */
    Abend_Log(gMemDebugStrings + 0x140, (void *)(ring->startOffset / 1024), (void *)ring->capacity, (void *)(ring->capacity >> 10));
    Abend_Log(gMemDebugStrings + 0x178, (void *)ring->highWaterMark, (void *)(ring->highWaterMark >> 10), (void *)((ring->capacity - ring->highWaterMark) >> 10));
    ((void (*)(void *, ...))Abend_Log)(gMemDebugStrings + 0x1AC, (void *)((ring->endOffset - ring->startOffset) / 1024));
    if (ring->errorCode != 0) {
        ((Obj *)ringObject)->m14(1);
        ((s32 (*)(void *, ...))Abend_Panic)(gMemDebugStrings + 0x1C8, (void *)ring->errorCode);
    }
    ring->currentUsed = 0;
}
#pragma pop
/* Block-lookup stub that always reports "not found" (returns NULL); the allocation
   routine MemRingAlloc calls it before creating a record, and always falls through. */
void *stubFindBlockNull(void *ring, s32 size) {
    return 0;
}

extern char kAllocRecordNameFmt[];
extern char kMemAllocExceededStackMsg[];
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
#pragma use_lmw_stmw off
#pragma scheduling on
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma cplusplus on
extern "C" void *MemRingAlloc(void *ring, s32 size, char *name, s32 allocSource) {
    /* Allocate from one debug heap ring: round the request up to 0x40, reuse a free
       record when the lookup finds one (today it never does), otherwise carve a new
       STKA record at the ring's write pointer, fill the block with the 0xE3 debug
       pattern and update the used/peak/low/high-water bookkeeping. Returns the user
       pointer just past the 0x40-byte header. */
    struct Ring {
        virtual void d0();
        virtual void d1();
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
        virtual void m5();
        virtual void m6();
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual void flush(s32);
    };
    s32 requestedSize = size;
    void *reusedBlock;
    void *record;
    u8 *start;
    u8 *p;
    s32 limit;
    s32 rounded;
    u8 *end;
    u8 *beg;
    s32 peak;
    s32 cur;
    HeapRingControl *heapRing;
    size = ((s32 (*)(s32, s32))alignUp)(size, 0x40);
    reusedBlock = ((void *(*)(void *, s32))stubFindBlockNull)(ring, size);
    if (reusedBlock != NULL) {
        sprintf(((HeapBlockHeader *)reusedBlock)->name, kAllocRecordNameFmt, name, size);
        ((HeapBlockHeader *)reusedBlock)->allocated = 1;
        return (u8 *)reusedBlock + 0x40;
    }
    heapRing = (HeapRingControl *)ring;
    limit = size + heapRing->usedOffset + 0x40;
    if (limit >= heapRing->capacity) {
        ((Ring *)ring)->flush(1);
        ((s32 (*)(void *, ...))Abend_Panic)(kMemAllocExceededStackMsg, name, size);
    }
    record = (void *)(heapRing->base + heapRing->usedOffset);
    memset(record, 0, 0x40);
    strcpy(((HeapBlockHeader *)record)->name, name);
    ((HeapBlockHeader *)record)->allocated = 1;
    ((HeapBlockHeader *)record)->allocSource = allocSource;
    ((HeapBlockHeader *)record)->alignedSize = size;
    ((HeapBlockHeader *)record)->requestedSize = requestedSize;
    ((HeapBlockHeader *)record)->signature = 0x53544B41;
    ((HeapBlockHeader *)record)->newer = heapRing->newest;
    ((HeapBlockHeader *)record)->trailingSignature = 0x53544B41;
    heapRing->newest = (HeapBlockHeader *)record;
    memset((u8 *)record + 0x40, 0xE3, size);
    start = (u8 *)record + 0x40;
    p = start + ((HeapBlockHeader *)record)->requestedSize;
    while (p < start + ((s32 (*)(s32, s32))alignUp)(((HeapBlockHeader *)record)->requestedSize, 4))
        *p++ = 0xE3;
    limit = size + heapRing->usedOffset + 0x40;
    heapRing->usedOffset = limit;
    if (limit < heapRing->capacity) {
        u8 *tail = (u8 *)record + ((s32 (*)(s32, s32))alignUp)(((HeapBlockHeader *)record)->requestedSize, 4);
        *(u32 *)(tail + 0x40) = 0x53544B41;
    }
    peak = heapRing->peakUsed;
    cur = heapRing->usedOffset;
    heapRing->peakUsed = (peak < cur) ? cur : peak;
    beg = (u8 *)record + 0x40;
    end = (u8 *)record + size + 0x40;
    if (end >= heapRing->highWater)
        heapRing->highWater = end;
    if (beg < heapRing->lowWater)
        heapRing->lowWater = beg;
    return (u8 *)record + 0x40;
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma scheduling on
#pragma cplusplus off
#pragma use_lmw_stmw on
u32 getAllocSourceName(s32);
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void freeRingHeapBlock(void *heap, u8 *blockData, s32 allocSource, s32 unused) {
    /* Validate a ring-heap allocation's 0x40-byte header and data region, report any
       corruption to the panic logger, then walk the heap's free list to recompute its
       used offset. blockData points just past the header; unused is not used by callers. */
    #define STKA_SIGNATURE 0x53544B41
    #define HEAP_FILL_PATTERN 0xE3
    u8 *fillByte;
    char *panicMsgs;
    u8 *header;
    u32 signature;
    u8 *freeEntry;
    header = blockData - 0x40;
    panicMsgs = gMemDebugStrings;
    signature = *(u32 *)header;
    if (signature != STKA_SIGNATURE)
        ((s32 (*)(void *, ...))Abend_Panic)(panicMsgs + 0x228, header);
    if (*(u32 *)(blockData + ((s32 (*)(s32, s32))alignUp)(*(s32 *)(blockData - 0x14), 4)) != STKA_SIGNATURE)
        ((s32 (*)(void *, ...))Abend_Panic)(panicMsgs + 0x244, header + 4);
    fillByte = blockData + ((HeapBlockHeader *)header)->requestedSize;
    while (fillByte < blockData + ((s32 (*)(s32, s32))alignUp)(((HeapBlockHeader *)header)->requestedSize, 4)) {
        if (*fillByte != HEAP_FILL_PATTERN)
            ((s32 (*)(void *, ...))Abend_Panic)(
                panicMsgs + 0x278, fillByte, fillByte - (blockData + ((HeapBlockHeader *)header)->requestedSize), header + 4, *fillByte, HEAP_FILL_PATTERN);
        fillByte++;
    }
    if (*(u32 *)(header + 0x3C) != STKA_SIGNATURE)
        ((s32 (*)(void *, ...))Abend_Panic)(panicMsgs + 0x2C8, header + 4, *(u32 *)(header + 0x3C));
    if (((HeapBlockHeader *)header)->allocated == 0)
        ((s32 (*)(void *, ...))Abend_Panic)(panicMsgs + 0x304, header + 4);
    if (*(s32 *)(header + 0x30) != allocSource) {
        u32 newname = ((u32 (*)(s32))getAllocSourceName)(allocSource);
        u32 oldname = ((u32 (*)(s32))getAllocSourceName)(*(s32 *)(header + 0x30));
        ((s32 (*)(void *, ...))Abend_Panic)(panicMsgs + 0x31C, header + 4, oldname, newname);
    }
    ((HeapBlockHeader *)header)->allocated = 0;
    goto check;
loop:
    if (*(u8 *)((u8 *)freeEntry + 0x24) != 0)
        goto done;
    *(void **)((u8 *)heap + 0x10) = *(void **)((u8 *)freeEntry + 0x34);
    *(void **)((u8 *)freeEntry + 0x34) = 0;
check:
    freeEntry = *(u8 **)((u8 *)heap + 0x10);
    if (freeEntry != 0)
        goto loop;
done:
    if (freeEntry != 0) {
        unsigned int offset = (unsigned int)freeEntry - *(unsigned int *)((u8 *)heap + 0xC);
        unsigned int value = *(unsigned int *)(freeEntry + 0x28);
        value += offset;
        *(unsigned int *)((u8 *)heap + 4) = value + 0x40;
    } else
        *(u32 *)((u8 *)heap + 4) = 0;
    #undef STKA_SIGNATURE
    #undef HEAP_FILL_PATTERN
}
extern int strcmp(const char *, const char *);
/* Two adjacent 1-character .sdata strings, passed as the first argument of the
   per-block dump format at gMemDebugStrings+0x394: sBlockMarkInternal (a 4-byte
   empty string, so the column stays blank) for an allocated block whose tag is
   not the allocator's own label -- that label is the one at
   gMemDebugStrings+0x5C, internalAllocLabel ("internal") -- and sBlockMarkNormal
   ("!") for a free block or for one of the allocator's padding blocks. */
extern char sBlockMarkInternal, sBlockMarkNormal;
#pragma push
#pragma opt_lifetimes on
void MemDumpRingBlocks(void *ring, int flags, int unused) {
    HeapRingControl *heapRing = (HeapRingControl *)ring;
    char *text = gMemDebugStrings;
    int used;
    int count;
    int offset;
    int equal;
    int markInternal;
    void *mark;
    if ((flags & 1) != 0) {
        ((void (*)(void *, ...))Abend_Log)(text + 0x348);
        offset = 0;
        used = 0;
        count = 0;
        goto check;
    loop:
        {
            HeapBlockHeader *record = (HeapBlockHeader *)(heapRing->base + offset);
            if (record->signature != 0x53544B41)
                ((void (*)(void *, ...))Abend_Panic)(text + 0x380, record);
            equal = !strcmp(record->name, text + 0x5C);
            markInternal = 0;
            if (record->allocated != 0) {
                if (equal == 0)
                    markInternal = 1;
            }
            mark = markInternal ? (void *)&sBlockMarkInternal : (void *)&sBlockMarkNormal;
            Abend_Log(text + 0x394, mark,
                        record->name, (void *)record->alignedSize, record);
            if (record->allocated == 0)
                used += record->alignedSize + 0x40;
            count++;
            offset += record->alignedSize + 0x40;
            if ((offset & 0x1F) == 0)
                KERNEL_WaitMilliseconds(1);
        }
    check:
        if (offset < heapRing->usedOffset)
            goto loop;
        Abend_Log(text + 0x3B4,
                    (void *)(heapRing->usedOffset / 1024),
                    (void *)(heapRing->capacity / 1024),
                    (void *)((heapRing->capacity - heapRing->usedOffset) / 1024),
                    (void *)(used / 1024));
        ((void (*)(void *, ...))Abend_Log)(text + 0x3E8, (void *)count);
        ((void (*)(void *, ...))Abend_Log)(text + 0x3F8);
    }
}
#pragma pop
/* Verify every block of a ring heap: from offset 0 step by the block's aligned
 * size (+0x28) plus its 0x40-byte header while the offset stays below the ring's
 * usedOffset, panicking with 'MemVerifyAll fails %x' if any block's signature
 * word is not 'STKA' (0x53544B41). */
void MemVerifyAll(void *ring) {
    register HeapRingControl *heapRing = (HeapRingControl *)ring;
    register s32 offset = 0;
    register HeapBlockHeader *block;
    goto check;
loop:
    block = (HeapBlockHeader *)(heapRing->base + offset);
    if (block->signature != 0x53544B41) /* 'STKA' */
        ((s32 (*)(const char *, ...))Abend_Panic)(sMemVerifyAllFails, block);
    offset = offset + block->alignedSize + 0x40;
check:
    if (offset < heapRing->usedOffset)
        goto loop;
}

/* Reserve a 64-byte-aligned block of `size` bytes at the top (end) of a heap arena and return its address, or 0 when there is not enough room. */ s32 allocHeapBlockFromTop(void *heap, s32 size) {
    /* Return an aligned allocation address from the end of heap space, or 0 if not enough room. */
    s32 alignedSize = ((s32 (*)(s32, s32))alignUp)(size, 0x40);
    s32 top = *(s32 *)((u8 *)heap + 8);
    s32 block;
    if (*(s32 *)((u8 *)heap + 4) < top - alignedSize)
        block = *(s32 *)((u8 *)heap + 0xC) + top - alignedSize;
    else
        block = 0;
    return block;
}

#define STKA_SIGNATURE 0x53544B41
/* Return the name string stored in an STKA allocation's 0x40-byte header (at
 * header+4), or the "<unknown>" string when the header signature is invalid. */ void *getSTKABlockName(void *unused, void *pBlock) {
    HeapBlockHeader *header = (HeapBlockHeader *)((u8 *)pBlock - 0x40);
    if (header->signature != STKA_SIGNATURE) {
        return &sUnknownName;
    }
    return header->name;
}
#undef STKA_SIGNATURE

/* Initialize a stack arena: record its base (+4), zero the cursor (+8), record the size (+0xC) and zero the peak-usage counter (+0x10). */ void initStackArena(void *allocator, s32 base, s32 size) {
    s32 *words = (s32 *)allocator;
    words[1] = base;
    words[2] = 0;
    words[3] = size;
    words[4] = 0;
}

#pragma cplusplus on
extern "C" void padStackArenaToAlignment(void *allocator, s32 alignment) {
    /* Advance the stack arena's cursor to the next `alignment` boundary (keeping at least 0x30 bytes of gap), reserve the padding block through the arena's "internal" alloc vfunc, and write a 0x06630216 pad marker at the old cursor. */
    s32 base;
    s32 cursor;
    u32 padOffset;

    cursor = *(s32 *)((u8 *)allocator + 8);
    padOffset = alignment - (cursor & (alignment - 1));
    if (padOffset < 0x30U) {
        padOffset += alignment;
    }

    base = *(s32 *)((u8 *)allocator + 4);
    ((Dummy80128EF0 *)allocator)->d2(padOffset - 0x30, &internalAllocLabel, 3);
    *(u32 *)(base + cursor) = 0x06630216;
}
#pragma cplusplus off
/* Log the light stack allocator's peak usage ("Max alloc <max>K/<total>K"),
   converting its byte counters at +0x10 and +0xC to KiB. */ void logLightStackAllocatorPeak(void *allocator) {
    Abend_Log(sLightStackMaxAllocMsg,
        (void *)(*(s32 *)((u8 *)allocator + 0x10) / 1024),
        (void *)(*(s32 *)((u8 *)allocator + 0xC) / 1024));
}

extern s32 alignUp(s32, s32);
extern s32 Abend_Panic(void *, void *);
extern char kLightStackNoRoomMsg[];
/* Allocate `requestSize` bytes from the light stack arena: 16-byte align the size, reserve a 0x20-byte header/trailer, panic with the allocation name and its size in KiB when the arena would overflow, write the 0xAAAA5555 header tag and 0xFEEDFACE trailer canary, fill the user area with 0xE3 and update the peak-usage word. Returns the user pointer. */ void *stackArenaAlloc(void *allocator, s32 requestSize, void *allocName, s32 allocTag) {
    register u32 *arena = (u32 *)allocator;
    register void *name = allocName;
    s32 totalSize;
    s32 alignedSize;
    u32 usedOffset;
    u8 *bufferStart;
    u8 *blockBase;
    u8 *userPtr;
    u8 *trailer;
    volatile u32 *arenaVolatile;
    s32 peakUsed;

    alignedSize = ((s32 (*)(s32, s32))alignUp)(requestSize, 0x10);
    totalSize = alignedSize + 0x20;
    if (totalSize + arena[2] > arena[3]) {
        ((void (*)(void *, ...))Abend_Panic)(kLightStackNoRoomMsg, name, alignedSize / 1024);
    }
    usedOffset = arena[2];
    bufferStart = (u8 *)arena[1];
    blockBase = bufferStart + usedOffset;
    userPtr = blockBase + 0x10;
    *(u32 *)blockBase = 0xAAAA5555;
    *(s32 *)(blockBase + 4) = allocTag;
    arenaVolatile = arena;
    trailer = (u8 *)(arenaVolatile[1] + arenaVolatile[2]);
    trailer += alignedSize;
    *(u32 *)(trailer + 0x10) = 0xFEEDFACE;
    *(s32 *)(trailer + 0x14) = alignedSize;
    arena[2] = arena[2] + totalSize;
    memset(userPtr, 0xE3, alignedSize);
    peakUsed = (s32)arenaVolatile[4];
    arena[4] = ((s32)arena[2] > peakUsed) ? arena[2] : peakUsed;
    return userPtr;
}

#pragma dont_inline on
/* RealName: Arena_TrimToLastAllocatedBlock (rewinds used offset past trailing free blocks until the last allocated block tag is found). */
void arenaTrimToLastAllocatedBlock(void *arena) {
#define ALLOC_BLOCK_TAG_MAGIC 0x5555U
#define ALLOC_BLOCK_TAG_BIAS  0x55560000U
    s32 *header;
    s32 blockBase;
    void *blockEnd;
    while (*(volatile s32 *)((u8 *)arena + 8) > 0) {
        blockBase = *(s32 *)((u8 *)arena + 4);
        blockEnd = (void *)(blockBase + *(s32 *)((u8 *)arena + 8));
        header = (s32 *)((u8 *)blockEnd - 0x20 - *(s32 *)((u8 *)blockEnd - 0xC));
        if ((u32)*header + ALLOC_BLOCK_TAG_BIAS == ALLOC_BLOCK_TAG_MAGIC)
            return;
        *(s32 *)((u8 *)arena + 8) = (s32)((u8 *)header - (u8 *)blockBase);
    }
#undef ALLOC_BLOCK_TAG_MAGIC
#undef ALLOC_BLOCK_TAG_BIAS
}
#pragma dont_inline reset

/* Mark an arena block's header tag as free, then rewind the arena to the last allocated block. */ void arenaFreeBlock(void *arena, void *block) {
    /* Mark the block's header tag as free, then rewind the arena to the last allocated block. */
#define ALLOC_BLOCK_FREE_TAG 0x06630216
    *(s32 *)((u8 *)block - 0x10) = ALLOC_BLOCK_FREE_TAG;
    arenaTrimToLastAllocatedBlock(arena);
#undef ALLOC_BLOCK_FREE_TAG
}

/* Reserve a 64-byte-aligned block from the top (end) of a lite arena and return its address, or 0 when the arena's cursor leaves less than `size` bytes of room. */ s32 allocLiteArenaBlockFromTop(void *region, s32 size) {
    /* Return an aligned address from the end of the region, or 0 if there is no room. */
    s32 alignedSize = ((s32 (*)(s32, s32))alignUp)(size, 0x40);
    s32 regionSize = *(s32 *)((u8 *)region + 0xC);
    s32 block;
    if (*(s32 *)((u8 *)region + 8) < regionSize - alignedSize)
        block = *(s32 *)((u8 *)region + 4) + regionSize - alignedSize;
    else
        block = 0;
    return block;
}

extern char sLiteAllocatorUsageMsg[];
#pragma scheduling invalid_target
/* Log the lite allocator's used and total byte counters in KiB ("Lite Allocator, using %dK/%dK"). */ void logLiteAllocatorUsage(void *allocator) {
    /* Log the lite allocator's usage ("using <used>K/<total>K"), converting
     * its byte counters at +8 and +0xC to KiB. */
    Abend_Log(sLiteAllocatorUsageMsg,
        (void *)(*(s32 *)((u8 *)allocator + 8) / 1024),
        (void *)(*(s32 *)((u8 *)allocator + 0xC) / 1024));
}
#pragma scheduling on
