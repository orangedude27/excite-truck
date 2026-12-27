# Tagged debug heap: allocation sources, ring free and the MemStream cursor wrappers

# Tagged debug heap

The unit `src/auto/text_801281A0_.c` (region `auto_03_801281A0_text`) holds the game's debug/tagged ring heap. Allocation goes through `MemAllocRing(tag, size, sourceId)`; the free path is [MemFreeRing](../src/auto/text_801281A0_.c "[[MemFreeRing]]")(`MemFreeRing(ptr, allocSource)`): it runs whenever the subsystem-enable byte (`gHeapEnabled`, 0 = disabled) is clear or the pointer is non-null — running the no-op hook (`heapNoopHook`), logging "MemFree: Subsystem is disabled." via `Abend_Panic` when disabled and the verbose flag (`heapVerboseFlag`) is set — then range-checks the pointer against the primary ring `heapRingPrimary` (start at +0xC, size at +8) and hands `(ring, ptr, allocSource)` to `freeRingHeapBlock`, falling back to `heapRingSecondary` outside the primary range.

Every allocation source id has a named one-argument free thunk that pins the id and tail-calls `MemFreeRing`:

| source id | allocator | free thunk |
|---|---|---|
| 0 | `operatorNewArray` ("new[]") | [freeNewArrayBlock](../src/auto/text_801281A0_.c "[[freeNewArrayBlock]]") |
| 1 | `MemAlloc` (`taggedMemAlloc`) | `freeRingAllocBlock` |
| 2 | `MemAllocPhys` (`AllocPhysHeap`) | `freePhysBlock` |
| 3 | `operatorNew` / `defaultOperatorNew` (C++ new) | `fn_80128668` — the project-wide deallocator, aliased in most units as `#define freeCppObject fn_80128668` (a global rename is blocked because files alias the name with `#define`) |

`defaultOperatorNew` is the default `operator new(size)` wrapper: it allocates from the ring tagged with the pending allocation label (`gNewAllocLabel`, "<unknown>" when unset), or logs the request and returns `kNewAllocFallback` when the subsystem is off.

`fn_80128668` is the free behind every CodeWarrior deleting-destructor shim in the codebase (`deleteObjectIfDeleting*`, `__dt__Q36nw4hbm2ut5ColorFv`, …): free the object through the thunk when the delete flag is positive, then return it. Freed blocks are stamped with the `0x2bad2bad` poison (seen in [MemStreamPtr\_destroy](../src/auto/text_8012F31C_.c "[[MemStreamPtr_destroy]]")); block headers carry a "STKA" signature (see `shrinkRingBlock`).

## MemStream / MemStreamPtr

`src/auto/text_8012F31C_.c` wraps the heap in an SDK-style in-memory stream: a `MemStream` is a `{u8 *buffer; s32 size;}` object plus its backing buffer (both tagged `"MemStream"`), and a `MemStreamPtr` is an 8-byte `{MemStream *stream; s32 pos;}` cursor (tagged `"MemStreamPtr"`) with create/destroy/rewind/seek/tell and word/block read-write helpers ([MemStream\_create](../src/auto/text_8012F31C_.c "[[MemStream_create]]"), [MemStreamPtr\_write](../src/auto/text_8012F31C_.c "[[MemStreamPtr_write]]")).

Basis: matched source of `text_801281A0_.c` and `text_8012F31C_.c`; the ring-ownership routing in `MemFreeRing` is read from that source, not re-verified against the assembly this session. Revision 3: corrected the enable-flag semantics after renaming `gHeapDisabled` → `gHeapEnabled` (0 = subsystem disabled), added `defaultOperatorNew`.
