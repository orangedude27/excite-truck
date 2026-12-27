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
/* lbl_802F8E40: the four allocation-source names, indexed by the source id stored at
   heap block header +0x30 -- 0 "new[]", 1 "MemAlloc", 2 "MemAllocPhys", 3 "new". */
__declspec(section ".data") extern u32 lbl_802F8E40;
/* lbl_80559968: the string "unknown", the name for an out-of-range source id. */
extern u32 lbl_80559968;
extern char sMemVerifyAllFails[];
extern char sMemBeginTag[];
extern u8 gHeapDisabled;
extern s32 gNewAllocLabel;
extern s32 kNewAllocFallback;
extern char gHeapRingPrimary[];
extern s32 lbl_8041E140_s32[];
extern char gMemDebugStrings[];
extern char stkaUnknownName[];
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

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Returns the allocation-routine name string for a heap block's source id, "unknown" when out of range. */ u32 getAllocSourceName(s32 sourceId) {
    /* Name of the routine a heap block was allocated through, looked up by the
     * source id stored at block header +0x30 (0 "new[]", 1 "MemAlloc",
     * 2 "MemAllocPhys", 3 "new"); "unknown" when the id is out of range.
     * The four pointers are copied off the table first, then indexed. */
    const char *names[4];
    const char **cursor = (const char **)&lbl_802F8E40;
    names[0] = *cursor++;
    names[1] = *cursor++;
    names[2] = *cursor++;
    names[3] = *cursor;
    if (sourceId >= 0 && (u32)sourceId < 4) return (u32)names[sourceId];
    return (u32)&lbl_80559968; /* "unknown" */
}
#pragma scheduling off
/* Round value up to the next multiple of alignment (alignment is a power of two). */ s32 alignUp(s32 value, s32 alignment) {
    /* Round value up to the next multiple of alignment (alignment is a power of two). */
    return ((value + alignment) - 1) & ~(alignment - 1);
}
#pragma scheduling on
/* No-op heap-manager begin hook: the caller passes a memory-region tag string,
   but this stub ignores it and does nothing. */
/* No-op heap-manager begin hook: initHeapManager passes the "MemBegin" region tag, which this profiling stub ignores. */ void heapBeginHook(char *heapTag) {

}

extern char sMemBeginTag[];
extern u32 lbl_802F8E40;
extern u32 lbl_80559968;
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

/* No-op hook in the heap subsystem, invoked during per-scene initialization;
   intentionally does nothing. */
/* No-op heap-subsystem checkpoint called once per frame by the root-mode UI update (fn_802168F0, right after UiGroup_Notify); the debug check does nothing in this build. */ void heapFrameCheckpoint(void) {

}

void setHeapPendingSize(s32 size) {
    /* Store the pending heap size that the next MemAllocRing allocation will consume. */
    #define heapPendingSize gHeapPendingSize
    heapPendingSize = size;
    #undef heapPendingSize
}

/* Set gUseSecondaryHeapRing to 1 when the secondary ring's size word is positive. */ void selectHeapRing(void) {
    /* Select the secondary heap ring (gUseSecondaryHeapRing = 1) when its size word is positive.
       The bit trick (-v & ~v) >> 31 is 1 exactly when v > 0. */
    s32 secondarySize = ((s32 *)gHeapRingSecondary)[2];
    gUseSecondaryHeapRing = (u32)((-secondarySize) & ~secondarySize) >> 31;
}

#define heapRingPrimary   gHeapRingPrimary
#define heapRingSecondary gHeapRingSecondary
/* Bytes currently allocated from the primary (0) or secondary (1) heap ring, else 0. */
/* Return bytes allocated in the primary (0) or secondary (1) heap ring, else 0. */ s32 getHeapRingAllocBytes(s32 ring) {
    if (ring == 0) return ((s32 *)gHeapRingPrimary)[1];
    if (ring == 1) return ((s32 *)gHeapRingSecondary)[1];
    return 0;
}

extern char lbl_8032A034[];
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
    #define heapDisabled    gHeapDisabled
    #define heapVerbose     heapVerboseFlag
    #define heapPendingSize gHeapPendingSize
    #define heapUseSecondary gUseSecondaryHeapRing
    #define memAllocDisabledMsg lbl_8032A034 /* "MemAlloc(%s): Subsystem is disabled." */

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
    if (heapDisabled == 0 && (u8)heapVerbose != 0) {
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
    #undef heapDisabled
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

/* Debug heap allocation wrapper: allocate `size` bytes tagged with `label`, using allocation source id 2. */
/* Allocate `size` bytes from the debug heap tagged with `tag`, using allocation source id 2 ("MemAllocPhys"). */ void AllocPhysHeap(void *tag, void *size) {
    MemAllocRing(tag, size, 2);
}

/* Named heap allocation through C++ operator new (source id 3): allocates
   `size` bytes and records `label` as the allocation's source name. */
/* C++ operator new (source id 3): allocate `size` bytes from the debug heap ring, tagged with `label`. */ void operatorNew(void *size, void *label) {
    MemAllocRing(label, size, 3);
}

/* Debug allocator wrapper: allocate a size-byte block through the "new[]" source (id 0), tagged with name. */
void operatorNewArray(s32 size, void *name) {
    MemAllocRing(name, (void *)size, 0);
}

#pragma opt_propagation off
/* operator new(size): allocate `size` bytes from the debug heap ring, tagged with
   the pending allocation label (gNewAllocLabel, "<unknown>" when unset) and source
   id 3; with the heap subsystem disabled, log the request and return the fallback. */
s32 defaultOperatorNew(s32 size) {
    if (gHeapDisabled == 0)
        goto do_log;
    {
        void *tag;
        switch ((s32)gNewAllocLabel) {
        case 0:
            tag = stkaUnknownName; /* "<unknown>" */
            break;
        default:
            tag = (void *)gNewAllocLabel;
            break;
        }
        return ((s32 (*)(void *, void *, s32))MemAllocRing)(tag, (void *)size, 3);
    }
do_log:
    ((s32 (*)(const char *, ...))Abend_Panic)(kNewNoNameMsg, size);
    return kNewAllocFallback;
}
#pragma opt_propagation reset
extern char lbl_8032A0A0[];
void freeRingHeapBlock(void *, u8 *, s32, s32);
#pragma dont_inline on
#pragma scheduling invalid_target
void MemFreeRing(s32 ptr, s32 allocSource) {
    /* Free the ring-buffer allocation at `ptr` back to the debug heap: pick the
     * ring whose address range owns the block (primary first) and free it there.
     * With the heap subsystem switched off nothing is freed, and the call is only
     * logged when the verbose flag is set. */
    #define heapDisabled       gHeapDisabled
    #define heapVerbose        heapVerboseFlag
    #define memFreeDisabledMsg lbl_8032A0A0 /* "MemFree: Subsystem is disabled." */
    s32 inPrimaryBuffer;
    u32 bufferStart;
    u32 bufferEnd;

    if (((s32)heapDisabled == 0) || (ptr != 0)) {
        heapNoopHook();
        if (((s32)heapDisabled == 0) && ((u8)heapVerbose != 0))
            ((s32 (*)(const char *, ...))Abend_Panic)(memFreeDisabledMsg);

        inPrimaryBuffer = 0;
        bufferStart = *(u32 *)(heapRingPrimary + 0xC);
        if ((u32)ptr >= bufferStart) {
            bufferEnd = bufferStart + *(u32 *)(heapRingPrimary + 8);
            if ((u32)ptr < bufferEnd)
                inPrimaryBuffer = 1;
        }
        if (inPrimaryBuffer != 0) {
            ((void (*)(void *, u8 *, s32))freeRingHeapBlock)(heapRingPrimary, (u8 *)ptr, allocSource);
            return;
        }
        ((void (*)(void *, u8 *, s32))freeRingHeapBlock)(heapRingSecondary, (u8 *)ptr, allocSource);
    }
    #undef heapDisabled
    #undef heapVerbose
    #undef memFreeDisabledMsg
}
#pragma scheduling on
#pragma dont_inline reset

#pragma scheduling on
/* Raise the heap verbose flag (counterpart of clearHeapVerboseFlag; isSaveStateClear reads it). */
void setHeapVerboseFlag(void) {
    heapVerboseFlag = 1;
}

extern char heapVerboseFlag;
/* Lower the heap verbose flag (counterpart of setHeapVerboseFlag; isSaveStateClear reads it). */
void clearHeapVerboseFlag(void) {
    heapVerboseFlag = 0;
}

/* Return nonzero while the save-state flag at heapVerboseFlag is clear. */
/* Return nonzero while the save-state flag (heapVerboseFlag) is clear. */ s32 isSaveStateClear(void) {
    u8 flag = heapVerboseFlag;
    return flag == 0;
}

/* No-op release callback for the primary heap buffer handle: heap shutdown
 * (shutdownHeapRings) invokes it with the buffer handle, but this build does nothing. */
/* No-op release callback for the primary heap buffer handle; does nothing in this build. */ void noopHeapBufferRelease(void) {

}

/* AX "get studio name" accessor stub, dispatched indirectly through a
 * function-pointer table. Returns the studio-name string; this build keeps
 * the placeholder "<unknown>" in stkaUnknownName. */
const char* __AXGetStudio_80129164(void) {
    #define s_studioName stkaUnknownName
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

/* Difference of this descriptor's two 32-bit count fields (word 3 minus word 2), e.g. capacity minus used. */
/* Free space of an arena region: difference of its two 32-bit count fields (word 3 minus word 2), e.g. capacity minus used. */ s32 arenaFreeSpace(void *region) { return ((s32 *)region)[3] - ((s32 *)region)[2]; }

/* Return this memory descriptor's word-3 count field (offset 0xC), the "capacity" side of the capacity/used pair in arenaFreeSpace. */
s32 regionCapacity(void *region) {
    /* Capacity of a memory-region descriptor: its word-3 count field (offset 0xC),
     * the "capacity" side of the capacity/used pair used by arenaFreeSpace. */
    return ((s32 *)region)[3];
}

/* No-op placeholder hook; one of a run of adjacent empty stubs
 * (noopStub801291BC, heapNoopStub801291C0, heapNoopStub801291C4, ...) that intentionally do nothing. */
/* No-op stub: one of a run of adjacent empty callbacks; does nothing. */ void noopStub801291BC(void) {

}

/* No-op placeholder hook; one of a run of adjacent empty stubs
 * (noopStub801291BC, heapNoopStub801291C0, heapNoopStub801291C4, ...) that intentionally do nothing. */
/* Empty no-op hook; one of a run of adjacent empty stubs in the heap init region that intentionally do nothing. */ void heapNoopStub801291C0(void) {

}

/* No-op placeholder hook; one of a run of adjacent empty stubs
 * (noopStub801291BC, heapNoopStub801291C0, heapNoopStub801291C4, ...) that intentionally do nothing. */
/* Empty no-op stub, third of the adjacent run noopStub801291BC / heapNoopStub801291C0 / heapNoopStub801291C4; nothing calls it, so it just returns. */ void heapNoopStub801291C4(void) {

}

/* 1 when value points into this heap's ring buffer, held as the half-open range
 * [buffer[3], buffer[3] + buffer[2]); 0 otherwise. */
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
    /* Return this heap region's base field (offset 0x4), the lower bound used by arenaUsedBytes. */
    s32 base = ((s32 *)region)[HEAP_BASE_INDEX];
    return base;
}

/* Bytes currently used in this heap region: high-water mark (+0x08) minus base (+0x04). */ s32 arenaUsedBytes(void *region) {
    /* Bytes currently used in this heap region: high-water mark (+0x08) minus base (+0x04). */
    return ((s32 *)region)[2] - ((s32 *)region)[1];
}

/* Return this heap region's high-water-mark field (offset 0x8), the upper bound used by arenaUsedBytes. */ s32 heapRegionHighWater(void *region) { return ((s32 *)region)[2]; }

/* No-op placeholder hook; one of a run of adjacent empty stubs that intentionally do nothing. */
/* Empty no-op stub in the heap/ring region, first of the adjacent pair noopStub80129214 / noopStub80129218; the heap code calls nothing here. */ void noopStub80129214(void) {

}

/* No-op placeholder hook; one of a run of adjacent empty stubs that intentionally do nothing. */
void noopStub80129218(void) {

}

#pragma cplusplus on
#pragma scheduling invalid_target
/* Pad a ring buffer's allocation so the next block starts 0x40-byte aligned:
 * if (used + 0x40) is not aligned to the buffer size, allocate a padding block
 * through the ring's alloc vfunc and clear the flag byte at offset -0x1C. */
/* Pad a heap ring (as MemAllocRing does for a pending alignment) so the next block starts 0x40-byte aligned. */ extern "C" void padHeapRing(void *ring, s32 pendingSize) {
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
    ringPos = *(s32 *)((u8 *)ring2 + 0xC) + *(s32 *)((u8 *)ring2 + 4);
    if (((ringPos + 0x40) & mask) != 0) {
        offset = mask & (size - ((ringPos + 0x80) & mask));
        padBlock = ((Ring *)ring2)->alloc(offset, internalAllocLabel, 3);
        *(u8 *)((u8 *)padBlock - 0x1C) = 0;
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
   of the game's units alias it locally as `freeCppObject`. */
void fn_80128668(s32 object) {
    MemFreeRing(object, 3);
}

/* Free a block allocated through new[] (allocator source id 0) via MemFreeRing,
   which routes it to the right heap by address range. */
void freeNewArrayBlock(s32 block) {
    MemFreeRing(block, 0);
}

#pragma scheduling invalid_target
/* Shrink a ring-heap block by `shrinkAmount` (rounded down to 64): reduce the sizes recorded at data-0x18/data-0x14 and the primary ring's used counter, then re-stamp the STKA signature at the new end. */ void shrinkRingBlock(void *block, s32 size) {
    /* Shrink a primary-heap block by a 64-byte-aligned amount and stamp a "STKA" marker at its new end. */
    s32 *data = (s32 *)block;
    s32 shrinkAmount = size & ~0x3F;
    s32 markerOffset;
    u32 magic;

    data[-6] -= shrinkAmount;
    data[-5] -= shrinkAmount;
    ((s32 *)gHeapRingPrimary)[1] -= shrinkAmount;
    markerOffset = ((s32 (*)(s32, s32))alignUp)(data[-5], 4);
    magic = 0x53544B41;
    *(u32 *)((u8 *)data + markerOffset) = magic;
}
#pragma scheduling on
/* Initialize a MemAlloc heap ring descriptor: record the capacity (+0x08) and
 * base address (+0x0C), zero the counters, and log the ring's range when a base
 * is given (setting the +0x18 ring flag to 0x02000000). A ring requested with a
 * size but without a base address is a bug: panic with the size in KB. */
void MemRingInit(void *ring, s32 baseAddr, s32 sizeBytes) {
    s32 *words = (s32 *)ring;
    char *messages = gMemDebugStrings; /* MemAlloc string table */
    s32 zero = 0;
    words[2] = sizeBytes;
    words[1] = zero;
    words[4] = zero;
    words[3] = baseAddr;
    if (baseAddr != 0) {
        Abend_Log(messages + 0xE8, (void *)baseAddr, (void *)sizeBytes);
        Abend_Log(messages + 0x10C, (void *)words[3], (void *)(words[3] + words[2]));
        words[7] = zero;
        words[5] = zero;
        words[6] = 0x02000000;
        return;
    }
    if (sizeBytes == 0) {
        words[7] = zero;
        words[5] = zero;
        return;
    }
    ((s32 (*)(const char *, ...))Abend_Panic)(messages + 0x130, (void *)(sizeBytes / 1024));
}

#pragma push
#pragma cplusplus on
/* Dump one debug heap ring's usage stats; if it recorded an allocation error, flush it and panic. */ extern "C" void MemDumpRing(void *arg0) {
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
    struct S *ring = (struct S *)arg0;

    /* Print ring-buffer usage stats and abort if an allocation error was recorded. */
    Abend_Log(gMemDebugStrings + 0x140, (void *)(ring->startOffset / 1024), (void *)ring->capacity, (void *)(ring->capacity >> 10));
    Abend_Log(gMemDebugStrings + 0x178, (void *)ring->highWaterMark, (void *)(ring->highWaterMark >> 10), (void *)((ring->capacity - ring->highWaterMark) >> 10));
    ((void (*)(void *, ...))Abend_Log)(gMemDebugStrings + 0x1AC, (void *)((ring->endOffset - ring->startOffset) / 1024));
    if (ring->errorCode != 0) {
        ((Obj *)arg0)->m14(1);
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

extern char lbl_8032A1F8[];
extern char lbl_8032A204[];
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
extern "C" void *MemRingAlloc(void *arg0, s32 arg1, char *arg2, s32 arg3) {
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
    s32 request = arg1;
    void *found;
    void *record;
    u8 *start;
    u8 *p;
    s32 limit;
    s32 rounded;
    u8 *end;
    u8 *beg;
    s32 peak;
    s32 cur;
    arg1 = ((s32 (*)(s32, s32))alignUp)(arg1, 0x40);
    found = ((void *(*)(void *, s32))stubFindBlockNull)(arg0, arg1);
    if (found != NULL) {
        sprintf((char *)found + 4, lbl_8032A1F8, arg2, arg1);
        *((u8 *)found + 0x24) = 1;
        return (u8 *)found + 0x40;
    }
    limit = arg1 + *(s32 *)((u8 *)arg0 + 4) + 0x40;
    if (limit >= *(s32 *)((u8 *)arg0 + 8)) {
        ((Ring *)arg0)->flush(1);
        ((s32 (*)(void *, ...))Abend_Panic)(lbl_8032A204, arg2, arg1);
    }
    record = (void *)((u8 *)*(void **)((u8 *)arg0 + 0xC) + *(s32 *)((u8 *)arg0 + 4));
    memset(record, 0, 0x40);
    strcpy((char *)record + 4, arg2);
    *((u8 *)record + 0x24) = 1;
    *(s32 *)((u8 *)record + 0x30) = arg3;
    *(s32 *)((u8 *)record + 0x28) = arg1;
    *(s32 *)((u8 *)record + 0x2C) = request;
    *(u32 *)record = 0x53544B41;
    *(void **)((u8 *)record + 0x34) = *(void **)((u8 *)arg0 + 0x10);
    *(u32 *)((u8 *)record + 0x3C) = 0x53544B41;
    *(void **)((u8 *)arg0 + 0x10) = record;
    memset((u8 *)record + 0x40, 0xE3, arg1);
    start = (u8 *)record + 0x40;
    p = start + *(s32 *)((u8 *)record + 0x2C);
    while (p < start + ((s32 (*)(s32, s32))alignUp)(*(s32 *)((u8 *)record + 0x2C), 4))
        *p++ = 0xE3;
    limit = arg1 + *(s32 *)((u8 *)arg0 + 4) + 0x40;
    *(s32 *)((u8 *)arg0 + 4) = limit;
    if (limit < *(s32 *)((u8 *)arg0 + 8)) {
        u8 *tail = (u8 *)record + ((s32 (*)(s32, s32))alignUp)(*(s32 *)((u8 *)record + 0x2C), 4);
        *(u32 *)(tail + 0x40) = 0x53544B41;
    }
    peak = *(s32 *)((u8 *)arg0 + 0x14);
    cur = *(s32 *)((u8 *)arg0 + 4);
    *(s32 *)((u8 *)arg0 + 0x14) = (peak < cur) ? cur : peak;
    beg = (u8 *)record + 0x40;
    end = (u8 *)record + arg1 + 0x40;
    if (end >= *(u8 **)((u8 *)arg0 + 0x1C))
        *(u8 **)((u8 *)arg0 + 0x1C) = end;
    if (beg < *(u8 **)((u8 *)arg0 + 0x18))
        *(u8 **)((u8 *)arg0 + 0x18) = beg;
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
    fillByte = blockData + *(s32 *)(header + 0x2C);
    while (fillByte < blockData + ((s32 (*)(s32, s32))alignUp)(*(s32 *)(header + 0x2C), 4)) {
        if (*fillByte != HEAP_FILL_PATTERN)
            ((s32 (*)(void *, ...))Abend_Panic)(
                panicMsgs + 0x278, fillByte, fillByte - (blockData + *(s32 *)(header + 0x2C)), header + 4, *fillByte, HEAP_FILL_PATTERN);
        fillByte++;
    }
    if (*(u32 *)(header + 0x3C) != STKA_SIGNATURE)
        ((s32 (*)(void *, ...))Abend_Panic)(panicMsgs + 0x2C8, header + 4, *(u32 *)(header + 0x3C));
    if (header[0x24] == 0)
        ((s32 (*)(void *, ...))Abend_Panic)(panicMsgs + 0x304, header + 4);
    if (*(s32 *)(header + 0x30) != allocSource) {
        u32 newname = ((u32 (*)(s32))getAllocSourceName)(allocSource);
        u32 oldname = ((u32 (*)(s32))getAllocSourceName)(*(s32 *)(header + 0x30));
        ((s32 (*)(void *, ...))Abend_Panic)(panicMsgs + 0x31C, header + 4, oldname, newname);
    }
    header[0x24] = 0;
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
extern char lbl_80559970, lbl_80559974;
#pragma scheduling on
#pragma opt_lifetimes off
void fn_80128C5C(void *arg0, int arg1, int arg2) {
    register char *text = gMemDebugStrings;
    register int used;
    register int count;
    int offset;
    int equal;
    int useAlt;
    void *message;
    if ((arg1 & 1) != 0) {
        ((void (*)(void *, ...))Abend_Log)(text + 0x348);
        offset = 0;
        used = 0;
        count = 0;
        goto check;
    loop:
        {
            char *record = *(char **)((char *)arg0 + 0xC) + offset;
            if (*(unsigned int *)record != 0x53544B41)
                ((void (*)(void *, ...))Abend_Panic)(text + 0x380, record);
            equal = !strcmp(record + 4, text + 0x5C);
            useAlt = 0;
            if (*(unsigned char *)(record + 0x24) != 0) {
                if (equal == 0)
                    useAlt = 1;
            }
            message = useAlt ? (void *)&lbl_80559970 : (void *)&lbl_80559974;
            Abend_Log(text + 0x394, message,
                        record + 4, (void *)*(int *)(record + 0x28), record);
            if (*(unsigned char *)(record + 0x24) == 0)
                used += *(int *)(record + 0x28) + 0x40;
            count++;
            offset += *(int *)(record + 0x28) + 0x40;
            if ((offset & 0x1F) == 0)
                KERNEL_WaitMilliseconds(1);
        }
    check:
        if (offset < *(int *)((char *)arg0 + 4))
            goto loop;
        Abend_Log(text + 0x3B4,
                    (void *)(*(int *)((char *)arg0 + 4) / 1024),
                    (void *)(*(int *)((char *)arg0 + 8) / 1024),
                    (void *)((*(int *)((char *)arg0 + 8) - *(int *)((char *)arg0 + 4)) / 1024),
                    (void *)(used / 1024));
        ((void (*)(void *, ...))Abend_Log)(text + 0x3E8, (void *)count);
        ((void (*)(void *, ...))Abend_Log)(text + 0x3F8);
    }
}
/* Verify every block of a ring heap: from offset 0 step by (the block's size
 * word at +0x28) + a 0x40 header while offset stays below the ring's limit at
 * +4, panicking with 'MemVerifyAll fails %x' if any block's signature word is
 * not 'STKA' (0x53544B41). */
void MemVerifyAll(void *ring) {
    register s32 *ringWords = (s32 *)ring;
    register s32 offset = 0;
    register s32 *block;
    goto check;
loop:
    block = (s32 *)(ringWords[3] + offset);
    if ((u32)block[0] != 0x53544B41) /* 'STKA' */
        ((s32 (*)(const char *, ...))Abend_Panic)(sMemVerifyAllFails, block);
    offset = offset + block[10] + 0x40;
check:
    if (offset < ringWords[1])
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
 * header+4), or the "<unknown>" string when the header signature is invalid. */
/* Return the name string stored in an STKA block's 0x40-byte header (header+4), or "<unknown>" when the header signature is invalid. */ void *getSTKABlockName(void *unused, void *pBlock) {
    if ((u32)*(s32 *)((u8 *)pBlock - 0x40) != STKA_SIGNATURE) {
        return &stkaUnknownName;
    }
    return (u8 *)pBlock - 0x3C;
}
#undef STKA_SIGNATURE

/* Initialize a stack allocator's bookkeeping words: base pointer, zeroed cursor, size counter, and zeroed peak counter. */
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
 * converting its byte counters at +0x10 and +0xC to KiB. */
/* Log the light stack allocator's peak and total byte counters in KiB ("LightStackAllocator: Max alloc %dK/%dK"). */ void logLightStackAllocatorPeak(void *allocator) {
    Abend_Log(sLightStackMaxAllocMsg,
        (void *)(*(s32 *)((u8 *)allocator + 0x10) / 1024),
        (void *)(*(s32 *)((u8 *)allocator + 0xC) / 1024));
}

extern s32 alignUp(s32, s32);
extern s32 Abend_Panic(void *, void *);
extern char lbl_8032A470[];
/* Allocate `requestSize` bytes from the light stack arena: 16-byte align the size, reserve a 0x20-byte header/trailer, panic with the allocation name and its size in KiB when the arena would overflow, write the 0xAAAA5555 header tag and 0xFEEDFACE trailer canary, fill the user area with 0xE3 and update the peak-usage word. Returns the user pointer. */ void *stackArenaAlloc(void *allocator, s32 requestSize, void *allocName, s32 allocTag) {
    /* Allocate from a light/stack heap with debug canaries, logging if it would overflow. */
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
        ((void (*)(void *, ...))Abend_Panic)(lbl_8032A470, name, alignedSize / 1024);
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
