# Untrimmed auto units in the 0x80034194 DSP/DVD dump break the whole-game link

# Two linked auto units carry a whole dump

The 0x80034194-0x8003A45C region (DSP task code + DVD error handling) was split into four auto units, and three of them still carry the *entire* original dump in their source, not just their own functions:

| source | unit .text range | state |
|---|---|---|
| `src/auto/text_80034194.c` | 0x80034194-0x80035C64 | 26/60 matched, **not linked** (every function of it was archived; the real owners are the donor units, e.g. 0x80035C64 = `cbForStoreErrorCode1` in `main/revolution/DVD/dvd_donor_2`) |
| `src/auto/text_800375A8.c` | 0x800375A8-0x8003773C (1 function, [onDiscHeaderReadComplete](../src/auto/text_800375A8.c "[[onDiscHeaderReadComplete]]")) | 1/1 matched, **linked, untrimmed** |
| `src/auto/text_80039424.c` | 0x80039424-0x8003998C (5 functions, [dvdCancelAll](../src/auto/text_80039424.c "[[dvdCancelAll]]"), [cbForCancel](../src/auto/text_80039424.c "[[cbForCancel]]"), ...) | 5/5 matched, **linked, untrimmed** |
| `src/auto/text_80039F3C.c` | 0x80039F3C-0x8003A45C (10 matched of 29, [\_\_DVDStoreErrorCode](../src/auto/text_80039F3C.c "[[__DVDStoreErrorCode]]"), ...) | **linked, trimmed** |

The two linked files (~3600 lines each) are near-identical copies of the same dump: identical bodies at identical line numbers, e.g. [DVDConvertEntrynumToPath](../src/auto/text_80034194.c "[[DVDConvertEntrynumToPath]]") at 1048/1048, [onDiscHeaderReadComplete](../src/auto/text_800375A8.c "[[onDiscHeaderReadComplete]]") at 2213/2239, `dvdCancelAll` at 3393/3392, `__DSP_boot_task` at 601/601. Because both units are linked, every symbol in the dump is defined twice, and many of them also collide with the real matched donor units that now own those addresses. mwldeppc aborts with

```
multiply-defined: '__DVDHandleFatalCommandResult' in text_80039424.o
multiply-defined: 'fn_80035C64' in text_80039424.o
multiply-defined: '__DVDHandleError' in text_80039424.o   (and more, then "too many link errors")
### mwldeppc.exe Linker Alert:  Link failed.
```

# The correct shape is the trimmed unit

`text_80039F3C.c` is the same kind of auto unit but contains only the functions its own `.text` range owns (1285 lines); it links fine even with unmatched functions. So the fix is to reduce each untrimmed file to the functions inside its own range and drop the rest of the dump.

This is a source/build configuration fix, not a decompilation fix — it cannot be done from inside the judged-edit tools, because `edit_file`/`polish_function`/`make_readable` verify the *whole game* link, and a single-file trim still leaves the other file duplicating that file's own functions. Both trims have to land together before the link succeeds.

# Evidence gathered by guarded experiments (2026-02)

* Making exactly one surplus function `static` in `text_80039424.c` (`fn_80035C64`) removes exactly that symbol from the duplicate list and leaves the rest — so per-symbol internalisation is an alternative to deleting the surplus text, but must also be applied to the whole file.
* Editing the *other* file (`text_800375A8.c`) and letting it recompile leaves the error list unchanged and still naming `text_80039424.o` only: both objects really do carry the whole dump and the linker names one of the two per symbol, so neither file can be fixed alone.
* A `#if 0` around a surplus function does not work as a quick fix either: the dumped code is called from later code in the same file (e.g. `fn_8003A1A0` calls `fn_80035C64`), so disabling the definition breaks the unit's compile.
* The edit guard first compiles the edited file alone, then links the whole game (2026-02 re-confirmation: an unbalanced `#if 0` insertion was rejected at the per-file compile step). So `#if 0`/`#endif` pairs cannot be landed incrementally — each half leaves the file uncompilable — and no sequence of single-file edits can land at all while the other copy still duplicates it.

# Exact trim recipe (to be done outside the judged-edit guard)

Line numbers re-verified against the current files: keep the shared head (lines 1-299: includes, extern declarations, typedefs, the driver `#define` aliases) and only the unit's own functions; delete every other definition in the dump:

* `src/auto/text_800375A8.c` (3634 lines): keep lines 2237-2284 (`#pragma push` / `#pragma use_lmw_stmw off` / comment / [onDiscHeaderReadComplete](../src/auto/text_800375A8.c "[[onDiscHeaderReadComplete]]") / `#pragma pop`); add `extern void logErrorInfo(s32, s32, s32);` and `extern void startBootDataReadAsync(void);` (their definitions live in the deleted dump; the real owners are elsewhere).
* `src/auto/text_80039424.c` (3633 lines): keep lines 3227-3459 — the extern block (`lbl_8055D858`/`lbl_8055D86C`, `lbl_8055D8B8`, `__DVDDequeueWaitingQueue` at 3227-3229, then DVDCancelAsyncCore, DVDCancel, cancelSyncDoneCallback, [dvdCancelAll](../src/auto/text_80039424.c "[[dvdCancelAll]]") ending 3452, `extern s32 lbl_8055D864;` at 3454, [cbForCancel](../src/auto/text_80039424.c "[[cbForCancel]]") 3456-3459); add `extern void *__DVDPopWaitingQueue(void);` (declared only inside the deleted dump). Note: the surplus `fn_800393D4` (DVDResume, lines 3206-3219) sits between the head and this block and must be deleted with the rest of the dump; an earlier revision of this page said the keep range started at 3201, before `fn_800393D4` moved in.
* `src/auto/text_80034194.c` is dead weight (not linked, all functions archived) and can be dropped or trimmed the same way.

All other symbols the kept functions use (`executing_8055D8C8`, `DummyCommandBlock_80376AA0`, `__DVDThreadQueue`, `PausingFlag_8055D850`, `__DVDClearWaitingQueue`, the `ExecutingBlock`/`DummyBlock`/`isCancelDone` aliases) are already declared in the kept head block.

# Consequence while the link fails

Every judged edit on a linked unit is rejected with "with your edit the game no longer builds byte for byte", listing these multiply-defined symbols. Readability work on linked units is blocked project-wide until the dump units are trimmed and the link is green again. Edits to **non-linked** units (`file_status` says "not linked yet (NonMatching)") still verify and land, so readability work can continue there; `rename_symbol` also still works.
