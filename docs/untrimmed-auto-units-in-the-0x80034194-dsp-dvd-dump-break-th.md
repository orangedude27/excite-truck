# Untrimmed auto units in the 0x80034194 DSP/DVD dump and the whole-game link

# Untrimmed auto units in the 0x80034194 DSP/DVD dump and the whole-game link

**Status: RED (re-verified live this session).** A comment-only `edit_file` probe on the
linked unit `src/auto/text_800D2480.cpp` was rejected with `multiply-defined:
'__DVDHandleError' in text_80039424.o` (also `__DVDHandleFatalCommandResult`, `fn_80035C64`,
`fn_80035CB4`, `fn_80035DA8`, `fn_80037A8C`, `__DVDHandleDriveError`, `fn_8003801C`,
`too many link errors`). The same session's edit on the *not-yet-linked* unit
`src/auto/text_80034194.c` landed ("every matched function still matches"), so the edit guard
builds/links the whole game only for units that are already LINKED. Every guarded edit to a
linked unit is therefore refused project-wide, comment-only ones included. An earlier revision
of this page claimed the link was green; that is not the state of the tree now.

## The three copies

The whole `0x80034194`-`0x80039CE0` DSP/DVD region exists as three near-identical files:

| file | unit status | owns (its real range) |
| --- | --- | --- |
| `src/auto/text_80034194.c` | not linked yet, 26/60 matched | `0x80034194-0x80035C64` |
| `src/auto/text_800375A8.c` | LINKED, 1/1 matched | `0x800375A8-0x8003773C` ([onDiscHeaderReadComplete](../src/auto/text_800375A8.c "[[onDiscHeaderReadComplete]]")) |
| `src/auto/text_80039424.c` | LINKED, 5/5 matched | `0x80039424-0x8003998C` ([DVDReadPrio](../src/auto/text_80034194.c "[[DVDReadPrio]]"), [DVDCancel](../src/auto/text_80039424.c "[[DVDCancel]]"), cancelSyncDoneCallback, [dvdCancelAll](../src/auto/text_80039424.c "[[dvdCancelAll]]"), [cbForCancel](../src/auto/text_80039424.c "[[cbForCancel]]")) |

The two linked files still hold the full ~3600-line dump each; their line numbers line up
(`fn_8003773C` at 2292, `DVDReadPrio` at 3315, `fn_80039CE0` at 3630), i.e. the surplus bodies
are verbatim copies, so both objects define every dump symbol and the link stops.

## Why an agent cannot trim it through the guarded tools

The five functions that `src/auto/text_80039424.c` really owns reference symbols that only the
surplus dump part defines: `stateReady`, `__DVDPopWaitingQueue`, `DVDCancelAsync`,
`DVDCancelAsyncCore`, `ExecutingBlock`, `PauseFlag`, `DummyBlock`, `__DVDThreadQueue`. Trimming
the surplus region in one file therefore leaves undefined references until the sibling file is
trimmed too, and the guard requires a byte-identical build *after every single edit* - no
intermediate state can pass. What is needed is the app's boundary/split machinery
(`propose_change` with `keep`/`data`/`split_gap`/`delay_slot`), which is unusable while the
`target_function`-stripping bug lasts (see below).

History, kept as a recipe for the user: trim `src/auto/text_800375A8.c` **and**
`src/auto/text_80039424.c` down to their own ranges in one go (drop everything outside the
range, keep the includes/typedefs/externs the kept functions use, and declare the callees above
and below the range as `extern`). A third full copy used to live in
`src/revolution/DVD/dvd_donor.c` (unlinked slice `0x8003998C-0x80039CE4`).

## What else is broken (verified this session)

- The `target_function`-stripping bug stands: `get_function`, `get_candidate`, `get_assembly`,
  `compile_and_diff`, `compile_patch`, `try_local_repairs`, `polish_function`, `make_readable`,
  `release_function`, `add_note` all answer `bad arguments ... missing target_function`, so no
  readable flag can be set and `claim_readable` keeps returning the same function.
- Working tools: `read_file`, `search_code`, `edit_file` (non-linked units only),
  `file_status`, `get_claims`, `claim_readable` (no renewal on refusal), docs tools.
- `rename_symbol` is effectively blocked for anything duplicated across the DSP/DVD and FFT
  units, because a rename rebuilds the linked units too and the link is red.
