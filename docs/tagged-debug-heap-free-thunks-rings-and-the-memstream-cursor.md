# Tagged debug heap: ring block layout, allocation sources, free thunks and the MemStream cursor

# Tagged debug heap

The unit `src/auto/text_801281A0_.c` (region `auto_03_801281A0_text`) holds the game's debug/tagged ring heap plus the small stack ("light") arenas. Two rings back the heap: `gHeapRingPrimary` (MEM1) and `gHeapRingSecondary` (MEM2), both started by `initHeapManager` through `MemRingInit` (capacity word +8, used offset +4, buffer base +0xC).

## Allocation

Allocation goes through `MemAllocRing(tag, size, sourceId)`: it runs the no-op hook (`heapNoopHook`), honours the alignment parked by `setHeapPendingSize` (padding the selected ring through `padHeapRing` and clearing the pad block's flag byte at `-0x1C`), then calls [MemRingAlloc](../src/auto/text_801281A0_.c "[[MemRingAlloc]]") on the secondary ring when `selectHeapRing` selected it and on the primary ring otherwise, resetting the selection afterwards.

`MemRingAlloc` uses the ring words `+4` used bytes, `+8` capacity, `+0xC` buffer base, `+0x10` newest block record, `+0x14` peak, `+0x18`/`+0x1C` low/high-water marks. It rounds the request up to `0x40`, looks it up with `stubFindBlockNull` (which always reports "not found", so every allocation carves a fresh record at `base + used`), and panics through `Abend_Panic` with "MemAlloc(%s, %d): exceeded stack" when the ring cannot hold the block.

## Block header (0x40 bytes, immediately before the returned user pointer)

| offset | meaning |
|---|---|
| +0x00 | "STKA" signature `0x53544B41` |
| +0x04 | name string (the allocation tag) |
| +0x24 | allocated flag (1 while in use; the free path clears it) |
| +0x28 | aligned size (rounded up to 0x40) |
| +0x2C | requested size |
| +0x30 | allocation source id |
| +0x34 | link to the next-newer record (the ring's `+0x10` head is pushed) |
| +0x3C | trailing "STKA" signature |

The user area behind the header is filled with `0xE3`, and the bytes between the requested and the aligned size are filled again afterwards so that the unused tail of a block is recognisable.

## Free

The free path is [`MemFreeRing(ptr, allocSource)`](`MemFreeRing`): it runs whenever the subsystem-enable byte (`gHeapEnabled`, 0 = disabled) is clear or the pointer is non-null — running `heapNoopHook`, logging "MemFree: Subsystem is disabled." via `Abend_Panic` when disabled and the verbose flag (`heapVerboseFlag`) is set — then range-checks the pointer against the primary ring (start at +0xC, size at +8) and hands `(ring, ptr, allocSource)` to [freeRingHeapBlock](../src/auto/text_801281A0_.c "[[freeRingHeapBlock]]"), falling back to `gHeapRingSecondary` outside the primary range.

`freeRingHeapBlock` validates the record before touching it: leading and trailing "STKA" signatures, the `0xE3` fill of the unused tail, the allocated flag, and the source id (compared through `getAllocSourceName`, which maps ids to the strings "new[]", "MemAlloc", "MemAllocPhys", "new", "unknown"). Any mismatch panics with a message from the `gMemDebugStrings` table. It then clears the allocated flag, walks the record list from the ring's `+0x10` head relinking the still-allocated records, and finally rewrites the ring's used offset at `+4` to the end of the last live block (0 when nothing is left).

## Allocation sources and their free thunks

Every allocation source id has a named one-argument free thunk that pins the id and tail-calls `MemFreeRing`:

| source id | allocator | free thunk |
|---|---|---|
| 0 | `operatorNewArray` ("new[]") | [freeNewArrayBlock](../src/auto/text_801281A0_.c "[[freeNewArrayBlock]]") |
| 1 | `MemAlloc` (`taggedMemAlloc`) | `freeRingAllocBlock` |
| 2 | `MemAllocPhys` (`AllocPhysHeap`) | `freePhysBlock` |
| 3 | `operatorNew` / `defaultOperatorNew` (C++ new) | `fn_80128668` — the project-wide deallocator, aliased in most units as `#define freeCppObject fn_80128668` (a global rename is blocked by the rename tool's unit budget, because the deleting-destructor shims call it from ~256 places) |

`defaultOperatorNew` is the default `operator new(size)` wrapper: it allocates from the ring tagged with the pending allocation label (`gNewAllocLabel`, "<unknown>" when unset), or logs "new called with no name!" and returns `kNewAllocFallback` when the subsystem is off.

`fn_80128668` is the free behind every CodeWarrior deleting-destructor shim in the codebase (`deleteObjectIfDeleting*`, `__dt__Q36nw4hbm2ut5ColorFv`, …): free the object through the thunk when the delete flag is positive, then return it. Freed blocks are stamped with the `0x2bad2bad` poison (seen in [MemStreamPtr\_destroy](../src/auto/text_8012F31C_.c "[[MemStreamPtr_destroy]]")).

## Diagnostics

- `MemDumpRing(ring)` prints a ring's used/capacity/peak figures in KiB, panics with a recorded allocation error code, then zeroes the used counter.
- [MemDumpRingBlocks](../src/auto/text_801281A0_.c "[[MemDumpRingBlocks]]") walks one ring from offset 0 to the used limit, validating every "STKA" signature and logging each block's allocated/free state, name, size and address, then prints the ring totals.
- `MemVerifyAll(ring)` is the terse variant: step by each block's aligned size + 0x40 and panic with "MemVerifyAll fails %x" on a bad signature.
- `shrinkRingBlock` shrinks a block by a 64-byte multiple, moving both size words and the ring's used counter and re-stamping the trailing "STKA" at the new end.
- `getSTKABlockName` reads a block's name out of its header (returning "<unknown>" when the signature is bad).

## Light/stack arenas

The same unit holds the stack ("light") arenas: `initStackArena(base, size)` seeds `{base +4, cursor +8, size +0xC, peak +0x10}`; [stackArenaAlloc](../src/auto/text_801281A0_.c "[[stackArenaAlloc]]") 16-byte aligns the request, adds a 0x20-byte header/trailer, panics when the arena would overflow, writes the `0xAAAA5555` header tag, the `0xFEEDFACE` trailer canary and the aligned size behind it, fills the user area with `0xE3` and updates the peak word. `arenaFreeBlock` stamps a block header as free (`0x06630216`) and calls `arenaTrimToLastAllocatedBlock`, which rewinds the arena cursor past trailing free blocks. `padStackArenaToAlignment` reserves a padding block through the arena's vtable so the next block starts on an `alignment` boundary; `logLiteAllocatorUsage` / `logLightStackAllocatorPeak` report both arenas in KiB.

## MemStream / MemStreamPtr

`src/auto/text_8012F31C_.c` wraps the heap in an SDK-style in-memory stream: a `MemStream` is a `{u8 *buffer; s32 size;}` object plus its backing buffer (both tagged `"MemStream"`), and a `MemStreamPtr` is an 8-byte `{MemStream *stream; s32 pos;}` cursor (tagged `"MemStreamPtr"`) with create/destroy/rewind/seek/tell and word/block read-write helpers ([MemStream\_create](../src/auto/text_8012F31C_.c "[[MemStream_create]]"), [MemStreamPtr\_write](../src/auto/text_8012F31C_.c "[[MemStreamPtr_write]]")).

Basis: matched source of `text_801281A0_.c` and `text_8012F31C_.c`. The block-header offsets and the free-list rebuild come from `MemRingAlloc` and `freeRingHeapBlock`; the ring word meanings from `MemRingInit`, `MemFreeRing` and `MemRingAlloc`. Revision 4: added the ring block layout, the allocation/free path detail, diagnostics and the light/stack arenas.
