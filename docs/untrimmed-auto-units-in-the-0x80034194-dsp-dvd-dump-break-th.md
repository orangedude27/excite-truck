# Untrimmed auto units in the 0x80034194 DSP/DVD dump and the whole-game link

# Untrimmed auto units in the 0x80034194 DSP/DVD dump and the whole-game link

**Status: RED (re-verified live again, two sessions running).** A comment-only `edit_file` probe on a linked unit
(`src/revolution/HBM/nw4hbm/snd/snd_StrmPlayer_2.cpp`) was rejected with `multiply-defined:
'__DVDHandleFatalCommandResult' / 'fn_80035C64' / 'fn_80035CB4' / 'fn_80037A8C' / 'fn_80035DA8' /
'__DVDHandleDriveError' / '__DVDHandleError' / 'fn_8003801C' in text_80039424.o`, followed by
`too many link errors` / `mwldeppc.exe Linker Alert`. The edit guard builds and links the whole
game for units that are already LINKED, so **every** guarded edit to a linked unit is refused
project-wide, comment-only ones included. Edits on the not-yet-linked unit `src/auto/text_80034194.c` do land ("every matched function still matches").

**Latest re-verification (readability session, most recent):** the CST_*-enum readability edit on
`src/auto/text_80089E20.c` was again rejected with the identical 8 multiply-defined symbols in
`text_80039424.o` and rolled back; the matching C is intact. The `target_function`-stripping bug
also stands and is now confirmed for `propose_change` and `make_readable` as well as
`get_candidate`, `get_function`, `release_function`, so neither the edit route nor the
boundary/repair route is available. `claim_readable` meanwhile cycles between the stuck
`l2c_csm_dispatch` lease and functions whose C is already fully readable (`getLfoAwareTruckOffset`
in the not-yet-linked `src/auto/text_8018185C_.c`): with no function-scoped tool the readable
flag cannot be recorded even when the source needs no further work, and while the file is not
linked its edits do land.

## The three copies

The whole `0x80034194`-`0x80039CE0` DSP/DVD region exists as three near-identical files
(3633/3634 lines each; line numbers line up: `__DVDHandleError` at 1684 in both linked files,
`onDiscHeaderReadComplete` at 2239, `fn_8003773C` at 2292, `DVDReadPrio` at 3315,
`fn_80039CE0` at 3630):

| file | unit status | owns (its real range) |
| --- | --- | --- |
| `src/auto/text_80034194.c` | not linked yet, 26/60 matched | `0x80034194-0x80035C64` |
| `src/auto/text_800375A8.c` | LINKED, 1/1 matched | `0x800375A8-0x8003773C` = [onDiscHeaderReadComplete](../src/auto/text_800375A8.c "[[onDiscHeaderReadComplete]]") (404 bytes) |
| `src/auto/text_80039424.c` | LINKED, 5/5 matched | `0x80039424-0x8003998C` = [DVDCancelAsyncCore](../src/auto/text_80039424.c "[[DVDCancelAsyncCore]]") (840 bytes), [DVDReadPrio](../src/auto/text_80034194.c "[[DVDReadPrio]]"), [DVDCancel](../src/auto/text_80039424.c "[[DVDCancel]]"), cancelSyncDoneCallback, [dvdCancelAll](../src/auto/text_80039424.c "[[dvdCancelAll]]"), [cbForCancel](../src/auto/text_80039424.c "[[cbForCancel]]") |

The neighbouring slices either side of the region belong to other units (`0x8003773C` =
[stateCoverClosed](../src/revolution/DVD/dvd_donor_3.c "[[stateCoverClosed]]") in `main/revolution/DVD/dvd_donor_3`, `0x8003998C` =
`__BS2DVDLowCallback` in `main/revolution/DVD/dvd_donor`), so the duplicate definitions are
exactly the surplus bodies inside the two linked auto files.

## Why an agent cannot trim it through the guarded tools

- **Both directions are two-edit jobs, and no intermediate state links.** Any partial trim of one
  file leaves the surplus symbols of the other file still duplicated (rejected), and the last
  edit only passes when it is the *only* edit. Chunked deletions therefore all roll back; the
  repair has to land as one edit (an `old` string of ~3400 lines) or go through the app's
  split/boundary machinery.
- **Statics pin the surplus to its file.** The five functions `src/auto/text_80039424.c` really
  owns reference dump-internal symbols (`stateReady`, `__DVDPopWaitingQueue`, `ExecutingBlock`,
  `PauseFlag`, `DummyBlock`, `__DVDThreadQueue`), so deleting that file's surplus first leaves
  undefined references until the sibling is trimmed too.
- `src/auto/text_800375A8.c` is the cheaper direction: everything
  [onDiscHeaderReadComplete](../src/auto/text_800375A8.c "[[onDiscHeaderReadComplete]]") touches is declared `extern` at the top of the file
  (`onBootDataReadComplete`, `lbl_80376A80`, `fn_80035C78`, `fn_8003A1A0`, `fn_8003B218`,
  `errorLogCount`, `lbl_8055D860`, `__ErrorInfo`, `fn_8003BCDC`, `bootInfo_8055D8C0`), and the
  three dump-local helpers it calls (`logErrorInfo`, `onBootDataReadComplete`, `fn_80035C78`) are
  also defined in `text_80039424.c`. Reducing it to its own function would leave exactly one
  remaining duplicate, `onDiscHeaderReadComplete` itself, which the sibling also defines.
- A third full copy used to live in `src/revolution/DVD/dvd_donor.c` (unlinked slice
  `0x8003998C-0x80039CE4`).

Recipe for the user, unchanged in substance: trim the two linked files down to their own ranges
in **one** go (drop everything outside the range, keep the includes/typedefs/externs the kept
functions use, and declare the callees above and below the range as `extern`), or let the app's
`propose_change` boundary tools (`keep` / `data` / `split_gap` / `trim_start`) do it once their
`target_function` plumbing works.

## What else is broken (verified)

- The `target_function`-stripping bug stands: `get_function`, `get_candidate`, `get_assembly`,
  `compile_and_diff`, `compile_patch`, `try_local_repairs`, `polish_function`, `make_readable`,
  `release_function`, `add_note` and `propose_change` all answer `bad arguments ... missing
  target_function`, so no readable flag can be set and `claim_readable` keeps returning the same
  function (its lease is not renewed, so it expires on its own). `propose_change` confirmed
  affected again in the most recent session, which closes the "boundary tools as the fix" route
  as well.
- Working tools: `read_file`, `search_code`, `edit_file` (non-linked units only), `file_status`,
  `get_claims`, `claim_readable`, `claim_function` (reserves a lease but is a dead end),
  `resolve_addresses`, docs tools.
- `rename_symbol` is effectively blocked for anything duplicated across the DSP/DVD and FFT
  units, because a rename rebuilds the linked units too and the link is red.

Facts about it:
- fact 10 (matched c, not reviewed): rename_symbol refuses any rename that would rebuild more than 50 units, so the runtime static-destructor registrar [fn\_8000D838](../src/auto/text_8000D838.c "[[fn_8000D838]]") (tags a record 0x31 and pushes it onto the global dtor chain, called from ~100 .ctors thunks) cannot get a descriptive global name; its collision check also counts the per-file #define aliases (registerStaticDtorRecord, pushStaticDtorRecord, chainStaticDtorRecord), so those names are taken too.
