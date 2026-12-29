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
`fn_80035DA8`, `fn_80039708`, `stateCoverClosed`, `__DVDPause` ...),naming `text_80039424.o` against the dump copies. Many of them also collide with truly matched
donor units, e.g. `0x80035C64` is `cbForStoreErrorCode1` in `main/revolution/DVD/dvd_donor_2`.

A third file, `src/auto/text_80034194.c` (`0x80034194-0x80035C64`), carries the same dump, is
**not linked** (34 of 60 functions still unmatched), and is the canonical owner of several
functions the trimmed files below need (see the gap list). It can be discarded or trimmed
similarly, but it is not part of the link today.

## Readability work on linked units is blocked (until this is trimmed)

The guard reverts every edit to a linked file with `game no longer builds byte for byte`,
re-running the mechanical cleanup hit the same wall: it was `REVERTED` with the
multiply-defined errors above. So readability work on linked units — `claim_readable` keeps
serving `text_800375A8`, `polish_function`/`make_readable` fail with
`game no longer links byte for byte` — is blocked project-wide, not just for this file. Edits
to **non-linked** units still build-verify and land (that is how `text_80039F3C.c` got trimmed).

Re-confirmed later: a comment-only `edit_file` on `src/auto/text_8007011C.c` (an unrelated
linked unit, served by `claim_readable` as a TIDY-A-FILE) is also rejected with the same
`multiply-defined ... in text_80039424.o` errors — the guard rebuilds the whole game, so *any*
edit to *any* linked file fails while the dump duplicates exist, regardless of edit content.

## Why the trim must happen outside the guarded-edit tools

Both dump copies must lose their surplus bodies **in the same build**: trimming one file still
leaves the other defining all the shared symbols, so that edit alone fails the build and is
reverted. No sequence of single-file guarded edits can land it.

## Corrected trim recipe (2026-02 session re-verified line numbers and ownership)

The original recipe (keep only each unit's own functions + two externs) was verified **incomplete**:
several symbols the kept code needs have no provider left after the trim. Verified facts:

- Data symbols (`.sbss`/`.bss`: `errorLogCount`, `__ErrorInfo`, `lbl_8055D8xx`,
  `bootInfo_8055D8C0`, `__DVDThreadQueue`, `DummyCommandBlock_80376AA0`, ...) are defined by
  **no source file at all** — the harness provides them (the current link failure is
  multiply-defined only, never undefined). No action needed for data.
- `fn_8003A1A0` is defined globally in `src/auto/text_80039F3C.c:158` ✓ (that file also defines
  `__DVDStoreErrorCode` at line 126 — same body, two names, no collision).
- `__DVDDequeueWaitingQueue` / `__DVDPopWaitingQueue`: `main/revolution/DVD/dvdqueue`, global ✓.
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
- If `text_80034194.c` is ever trimmed and linked, the kept provider definitions above must move
  out of the dump files in the same build, or duplicates return.

## Conclusion (re-confirmed this session)

Readability work on linked units is blocked until the user trims both files outside the
guard and resolves the static-callback placement question (`stateReady`,
`cbForStoreErrorCode2`, `cbForStateGettingError`) by build iteration. `claim_readable` will keep serving the blocked
file. The `target_function`-stripping bug (`get_candidate`/`compile_and_diff`/`release_function`
drop the parameter) also still stands between workers and the `ticksToSeconds` candidate
(rev `bcf5962e27109ce6244d`).

Latest confirmation of the stripping bug: it also affects `get_assembly` and `propose_change`
(both return `bad arguments ... missing target_function`), on top of the previously listed
`polish_function`, `make_readable`, `get_candidate`, `get_function`, `compile_and_diff`,
`release_function`. Tools that worked in the same session: `get_claims`, `claim_function`,
`claim_readable`, `edit_file`, `read_file`, `search_code`, `docs`, `project_info`,
`file_status`, `search_docs`. Consequence: while the bug stands, no function-scoped work
(matching, polish, release, boundary proposals) is possible at all, independent of the
link-red problem.

Follow-up (later session): `rename_symbol` is confirmed **working while `edit_file` is
link-blocked** — it renamed `lbl_80561130`→`sConstFloat63`, `lbl_80327EE0`→
`sUtBinaryFileFormatCpp`, `lbl_80561134`→`sConstFloatOne64th`, `lbl_80561138`→
`sConstFloat127` across 6 files each with every match preserved. So global renames (tidy
item 3) are still available on linked files; structural edits (duplicate declarations,
types into headers) still need the trim. The stripping bug re-confirmed live on
`get_function`, `get_candidate` and `get_search_brief` the same session.

Re-confirmation (latest session): `claim_readable` served TIDY-A-FILE
`main/auto/text_80171648_` (`src/auto/text_80171648_.c`, 44 lines, single ctor
[initModuleStaticState](../src/auto/text_80171648_.c "[[initModuleStaticState]]")). Its `tidy_file` mechanical dedup of the thrice-repeated extern
block and a manual `edit_file` dedup were both REJECTED/undone with the same
`multiply-defined ... in text_80039424.o` errors — re-confirms that no linked-file edit of
any kind lands while the dump duplicates exist. The stripping bug is still live
(`get_function` → missing target_function). `rename_symbol` worked again: renamed
`lbl_8055E368`→`sModuleDtorRecord_8055E368`, `lbl_8055E370`→`sModuleState_8055E370`,
`lbl_80430358`→`sModuleParams_80430358` (sibling-ctor-unit naming convention), every match
preserved. The TIDY claim was left held to expire naturally; the duplicate-extern dedup
remains for a post-trim session.

Facts about it:
- fact 10 (matched c, not reviewed): rename_symbol refuses any rename that would rebuild more than 50 units, so the runtime static-destructor registrar [fn\_8000D838](../src/auto/text_8000D838.c "[[fn_8000D838]]") (tags a record 0x31 and pushes it onto the global dtor chain, called from ~100 .ctors thunks) cannot get a descriptive global name; its collision check also counts the per-file #define aliases (registerStaticDtorRecord, pushStaticDtorRecord, chainStaticDtorRecord), so those names are taken too.
