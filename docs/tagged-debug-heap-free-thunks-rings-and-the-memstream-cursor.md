# Tagged debug heap: free thunks, rings and the MemStream cursor wrappers

# Tagged debug heap

The code region `auto_03_801281A0_text` holds the game's debug/tagged heap. Its core free routine (`fn_80128584`) takes a pointer in r3 and a tag in r4: after a guard on the heap-state flags `lbl_8055DF80`/`lbl_8055DF88` (and a sync call `fn_80127964`), it range-checks the pointer against a ring header at `lbl_8041E140` (base at +0xC, size at +8) and hands `(ring, pointer, tag)` to `fn_80128AA4`, falling back to the ring at `lbl_8041E160` when the pointer is outside the first ring (basis: assembly, from the matched draft of `fn_80128584`).

Four two-instruction thunks pin the tag and tail-call that free:

| thunk | tag (r4) | role |
|---|---|---|
| `fn_80128670` | 0 | (unused as far as the sources show) |
| `fn_80128658` | 1 | (unused as far as the sources show) |
| `fn_80128660` | 2 | (unused as far as the sources show) |
| [fn\_80128668](../src/auto/text_801281A0_.c "[[fn_80128668]]") | 3 | **delete** — the deallocator behind every CodeWarrior deleting-destructor shim in the codebase (`deleteObjectIfDeleting*`, `__dt__Q36nw4hbm2ut5ColorFv`, …) |

The matching allocations are `operatorNew(size, tagString)` and `operatorNewArray(size, tagString)`; freed blocks are stamped with the `0x2bad2bad` poison (seen in [MemStreamPtr\_destroy](../src/auto/text_8012F31C_.c "[[MemStreamPtr_destroy]]")). Allocation tag strings name the owner, e.g. `"MemStream"` and `"MemStreamPtr"`.

## MemStream / MemStreamPtr

`src/auto/text_8012F31C_.c` wraps the heap in an SDK-style in-memory stream: a `MemStream` is a `{u8 *buffer; s32 size;}` object plus its backing buffer (both tagged `"MemStream"`), and a `MemStreamPtr` is an 8-byte `{MemStream *stream; s32 pos;}` cursor (tagged `"MemStreamPtr"`) with `create`/`destroy`/`rewind`/`seek`/`tell` and word/block read-write helpers ([MemStream\_create](../src/auto/text_8012F31C_.c "[[MemStream_create]]"), [MemStreamPtr\_write](../src/auto/text_8012F31C_.c "[[MemStreamPtr_write]]")).

What is not known: the meaning of tag values 0–2, and exactly what the `lbl_8055DF80`/`lbl_8055DF88` flags gate (a guess: heap-logging/leak-check state).
