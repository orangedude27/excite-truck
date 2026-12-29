# Untrimmed auto units in the 0x80034194 DSP/DVD dump break the whole-game link

# Untrimmed auto units in the 0x80034194 DSP/DVD dump break the whole-game link

`src/auto/text_800375A8.c` and `src/auto/text_80039424.c` are linked units whose ranges are
`0x800375A8-0x8003773C` (1 function, [onDiscHeaderReadComplete](../src/auto/text_800375A8.c "[[onDiscHeaderReadComplete]]")) and
`0x80039424-0x8003998C` (5 functions, [dvdCancelAll](../src/auto/text_80039424.c "[[dvdCancelAll]]"), [cbForCancel](../src/auto/text_80039424.c "[[cbForCancel]]"),
[DVDCancelAsyncCore](../src/auto/text_80039424.c "[[DVDCancelAsyncCore]]"), [DVDCancel](../src/auto/text_80039424.c "[[DVDCancel]]"), cancelSyncDoneCallback). Each file instead holds a
verbatim copy of the whole `0x80034194-0x8003A45C` DSP/DVD dump (~3348 lines), so both objects
define every dump symbol twice. A `tidy_file` cleanup of either file was rejected with
`multiply-defined` link errors (`fn_80035C64`, `__DVDHandleFatalCommandResult`,
`__DVDHandleDriveError`, `fn_800393D4`, `fn_8003801C`, `__DVDGetCoverStatus`,
`__DVDHandleCommandStatus`, `cbForGetCoverStatus`, `CoverAlarmHandler`, `__DVDHandleError`,
`fn_80035DA8`, `fn_80039708`, `stateCoverClosed`, `__DVDPause` ...), naming `text_80039424.o`
against the dump copies. Many of them also collide with truly matched donor units, e.g.
`0x80035C64` is `cbForStoreErrorCode1` in `main/revolution/DVD/dvd_donor_2`.

A third file, `src/auto/text_80034194.c` (`0x80034194-0x80035C64`), carries the same dump, is
**not linked** (34 of 60 functions still unmatched), and is the canonical owner of several
functions the trimmed files below need (see the gap list). It can be discarded or trimmed
similarly, but it is not part of the link today.

A **fourth** full copy is `src/revolution/DVD/dvd_donor.c` — the unit
`main/revolution/DVD/dvd_donor` (`0x8003998C-0x80039CE4`, 8 functions, all matched) is also
LINKED, and its source likewise runs the whole dump down to `__DVDTestAlarm`/`fn_80039CE0`
(from about line 1884) even though its own slice starts at `0x8003998C`. So the trim has to
reduce **three linked files** to their own slices, not two; `src/revolution/DVD/dvd.c` is the
same kind of copy but is not a unit and never links.

## Readability work on linked units is blocked (until this is trimmed)

The guard reverts every edit to a linked file with `game no longer builds byte for byte`,
re-running the mechanical cleanup hit the same wall: it was `REVERTED` with the
multiply-defined errors above. So readability work on linked units — `claim_readable` keeps
serving linked TIDY-A-FILE units, `polish_function`/`make_readable` fail — is blocked
project-wide, not just for these files. Edits to **non-linked** units still build-verify and
land (that is how `text_80039F3C.c` got trimmed, and how a comment-only edit to
`src/auto/text_801A6370_.c` landed).

Re-confirmed repeatedly: a comment-only `edit_file` on an unrelated linked unit (e.g.
`src/auto/text_8007011C.c`, `src/auto/text_801B8CB8_.c`) is rejected with the same
`multiply-defined ... in text_80039424.o` errors — the guard rebuilds the whole game, so *any*
edit to *any* linked file fails while the dump duplicates exist, regardless of edit content.

## Why the trim must happen outside the guarded-edit tools

All dump copies must lose their surplus bodies **in the same build**: trimming one file still
leaves the others defining all the shared symbols, so that edit alone fails the build and is
reverted. No sequence of single-file guarded edits can land it.

## Corrected trim recipe (re-verified line numbers and ownership)

The original recipe (keep only each unit's own functions + two externs) was verified **incomplete**:
several symbols the kept code needs have no provider left after the trim. Verified facts:

- Data symbols (`.sbss`/`.bss`: `errorLogCount`, `__ErrorInfo`, `lbl_8055D8xx`,
  `bootInfo_8055D8C0`, `__DVDThreadQueue`, `DummyCommandBlock_80376AA0`, ...) are defined by
  **no source file at all** — the harness provides them (the current link failure is
  multiply-defined only, never undefined). No action needed for data.
- `fn_8003A1A0` is defined globally in `src/auto/text_80039F3C.c:158`; that file also defines
  `__DVDStoreErrorCode` at line 126 — same body, two names, no collision.
- `__DVDDequeueWaitingQueue` / `__DVDPopWaitingQueue`: `main/revolution/DVD/dvdqueue`, global.
- `fn_8003BCDC` = `DVDLowClearCoverInterrupt` (`src/revolution/DVD/dvd_broadway_donor.c:1012`,
  global) and `fn_8003B218` = `DVDLowRequestError` (`src/revolution/DVD/dvd_broadway.c:508`,
  global): rename the references in kept code to the canonical names (same address, same
  codegen) or the link gets undefined `fn_` symbols.
- `fn_80035C78` = `cbForStoreErrorCode2` (`dvd_donor_2.c:251`) and `fn_80035E6C` =
  `cbForStateGettingError` (`dvd_donor_2.c:356`) are **static** in the donors: no global symbol
  exists. Kept code references them by `bl` (onDiscHeaderReadComplete lines 2256/2258/2281;
  onBootDataReadComplete 1322/1326/1352). A kept definition would place code at 0x80035C78 /
  0x80035E6C, where donor_2 already places its statics — needs build iteration to see whether
  the harness tolerates identical duplicate placement.
- `stateReady` (0x80038040, canonical `dvd_donor_3`) is **static** in every donor file: no global
  symbol. Kept code calls it via the head's `#define stateReady __DVDStateReady`
  (onBootDataReadComplete:1338; cancel block 3271/3296/3303/3434). Same placement question.
- Provider functions whose canonical owner is the **unlinked** `text_80034194`: `logErrorInfo`
  (0x800356F4), `startBootDataReadAsync` (0x8003588C), `onBootDataReadComplete` (0x80035A04),
  `cbForCancelSync` (0x800356EC), `DVDReadPrio` (0x800355C4), `__DVDFSInit`. `src/revolution/DVD/dvdfs.c`
  (which also defines `DVDReadPrio`/`__DVDFSInit`) **is not a unit** and never links. So the
  trimmed files must keep the definitions (exactly one copy each):
  - `src/auto/text_800375A8.c`: keep 1–299 (head), then
    - 706–719 `__DVDFSInit` (needed by kept onBootDataReadComplete:1331),
    - 1194–1216 `logErrorInfo`,
    - 1254–1354 `startBootDataReadAsync` + `onBootDataReadComplete` (pragma `dont_inline on/off` included),
    - 2237–2284 `onDiscHeaderReadComplete`.
  - `src/auto/text_80039424.c`: keep 1–299 (head), then
    - 1188–1192 `cbForCancelSync` (needed by kept DVDReadPrio:3329),
    - 3227–3459 the cancel block — note it **includes** `DVDReadPrio` (3313–3353), which
      `src/game/filecd.c` calls: this copy becomes the sole provider.
  - `src/revolution/DVD/dvd_donor.c`: keep only `0x8003998C-0x80039CE4` (its 8 matched
    functions, the tail from `__BS2DVDLowCallback` on) and drop everything before it.
- If `text_80034194.c` is ever trimmed and linked, the kept provider definitions above must move
  out of the dump files in the same build, or duplicates return.

## What still works while the link is red

`rename_symbol` keeps working on linked units (name-only, no relink) and is the only naming
tool left; it accepts one rename at a time and preserves every match. Recent sessions used it to
normalise the `.ctors` thunk units: `lbl_8055Exxx` -> `sDtorRecord_8055Exxx` and
`registerDtor_8055xxxx` / `registerStaticDtorRecord55xxxx` / `staticObjectInit` /
`registerGlobalStaticObject` -> `registerDtorRecord_<unit address>` across
`text_801B8CB8_`, `text_801D117C_`, `text_801D21B8_`, `text_801D9CBC_`, `text_801DA6E4_`,
`text_801DB338_`, `text_801DDE70_`, `text_801E3638_`. The `.ctors` template itself is
[fn\_8000D838](../src/auto/text_8000D838.c "[[fn_8000D838]]") (tags a record 0x31 and pushes it onto the global dtor chain, called from ~100
thunks); it cannot be renamed — the rebuild cap rejects it and its name-collision check counts
the per-file `#define` aliases (`registerStaticDtorRecord`, `pushStaticDtorRecord`,
`chainStaticDtorRecord`), so each file calls through one of those aliases instead.

The `target_function`-stripping bug (`get_candidate`/`compile_and_diff`/`release_function`/
`get_function`/`get_assembly`/`propose_change`/`get_search_brief`/`polish_function`/
`make_readable`/`add_note` drop the parameter) also still stands between workers and the
`ticksToSeconds` candidate (rev `bcf5962e27109ce6244d`).
