# Untrimmed auto units in the 0x80034194 DSP/DVD dump and the whole-game link

# Untrimmed auto units in the 0x80034194 DSP/DVD dump and the whole-game link

**Status: resolved (re-verified this session).** The whole-game link is GREEN again: a
comment-only `edit_file` probe on the linked unit `src/auto/text_800056C8.c` landed with
"every matched function still matches", and `file_status` reports `src/auto/text_800375A8.c`
(1/1 matched) and `src/auto/text_80039424.c` (5/5 matched) as LINKED. The dump copies are
still physically in those files (the surplus `fn_8003xxxx` bodies remain at their old line
numbers), so whatever fixed the link did so on the build/harness side (surplus dump bodies are
no longer pulled into the linked objects), not by trimming the sources. The old trim recipe
below is kept only as history; **no user action is needed for the link any more.**

## History: what the problem was

`src/auto/text_800375A8.c` and `src/auto/text_80039424.c` are linked units whose ranges are
`0x800375A8-0x8003773C` (1 function, [onDiscHeaderReadComplete](../src/auto/text_800375A8.c "[[onDiscHeaderReadComplete]]")) and
`0x80039424-0x8003998C` (5 functions, [dvdCancelAll](../src/auto/text_80039424.c "[[dvdCancelAll]]"), [cbForCancel](../src/auto/text_80039424.c "[[cbForCancel]]"),
[DVDCancelAsyncCore](../src/auto/text_80039424.c "[[DVDCancelAsyncCore]]"), [DVDCancel](../src/auto/text_80039424.c "[[DVDCancel]]"), cancelSyncDoneCallback). Each file held a verbatim copy
of the whole `0x80034194-0x8003A45C` DSP/DVD dump (~3348 lines), so both objects defined every
dump symbol twice and the guard rejected every guarded edit project-wide with
`multiply-defined` link errors (`fn_80035C64`, `__DVDHandleFatalCommandResult`,
`fn_800393D4`, `__DVDGetCoverStatus`, ...), naming `text_80039424.o`. A third full copy was
`src/revolution/DVD/dvd_donor.c` (unlinked slice `0x8003998C-0x80039CE4`). The documented fix
was a coordinated three-file trim in one build; that recipe is obsolete now that the link is
green without it.

## What is still broken (verified live after the link fix)

- The `target_function`-stripping bug stands: `get_candidate`, `get_function`, `get_assembly`,
  `compile_and_diff`, `compile_patch`, `try_local_repairs`, `polish_function`, `make_readable`,
  `release_function`, `add_note` all return `bad arguments ... missing target_function`.
  Working tools: `read_file`, `search_code`, `file_status`, `list_functions`, `edit_file`,
  `rename_symbol`, `claim_readable`, `claim_function`, `get_claims`, docs tools.
- A stuck claim lease on `initCreditsPageItem` (unit `main/auto/text_80263F30_`, best score 12,
  rev `302b84a6498b41838c4d`, token `e0c1a32e475d1b4556bd6ab9`) blocks `claim_readable` and new
  claims; it can be neither matched (compile tools dead) nor released (release dead). When the
  compile tools are fixed: run `try_local_repairs` on that revision (remaining families:
  signedness=3, declaration_order=1), then release.
- `rename_symbol` still refuses wide renames (limit 50 units): the runtime static-destructor
  registrar [fn\_8000D838](../src/auto/text_8000D838.c "[[fn_8000D838]]") (tags a record 0x31 and pushes it onto the global dtor chain, called
  from ~100 .ctors thunks; this session its rename to `pushDtorRecord` was rejected with
  "would rebuild 355 units") cannot get a descriptive global name, and its collision check
  counts the per-file `#define` aliases (`registerStaticDtorRecord`, `pushStaticDtorRecord`,
  `chainStaticDtorRecord`, `registerGlobalDtorRecord`, `registerDtorRecord`), so those names are
  taken too.
