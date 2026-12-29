# Static constructors and destructor records

Every TU with module-scope objects that need teardown gets a `.ctors` entry
(`DECL_SECTION(".ctors") funcptr_t D_802EDXXX = ...`) pointing at a tiny static
constructor. The constructors do two things, sometimes both:

## 1. Static-destructor registration

`fn_8000D838` — aliased file-locally as `registerStaticDtorRecord`
("tag the record 0x31 and push it on the static-destructor chain") — hangs a
record on the runtime's global destructor list (head names seen:
`gDtorChainHead`, `gStaticDtorListHead`). Most units pass the address of their
record (`&gTeamRegistryDtorNode` in [initTeamRegistry](../src/auto/text_8027AD04_.c "[[initTeamRegistry]]")); a few pass the
4-byte tagged object itself ([registerStaticDtorRecord8055F570](../src/auto/text_80276060_.c "[[registerStaticDtorRecord8055F570]]")).

Larger objects additionally go through
`__register_global_object(obj, deleter, linkNode)`, which chains the object on
the global dtor list with its own deleter — e.g. [initTeamRegistry](../src/auto/text_8027AD04_.c "[[initTeamRegistry]]") registers
the team registry with `deleteObjectIfFlagged`, which frees it only when its
flag is set.

## 2. Descriptor/menu state-block boot defaults

Several constructors initialize a UI state block with the same shape
([initDescriptorState](../src/auto/text_8024492C_.c "[[initDescriptorState]]"), [constructMenuFooterObj](../src/auto/text_80249468_.c "[[constructMenuFooterObj]]"),
[initSoundOptionState](../src/auto/text_80263EE0_.c "[[initSoundOptionState]]"), [ctorInitDbgTimesScreenState](../src/auto/text_8025FE3C_.c "[[ctorInitDbgTimesScreenState]]")):

- a 5-word static menu entry `{label=0, type=0x7B, value=0, flags=0, id=0}` —
  type 0x7B (123) is the sentinel "descriptor item" type; the entry is later
  copied as a `MenuEntry` into a menu header for `runDescriptorUiFlow`
  (see `showContestEntryScreen`);
- a status word set to `0x7F000000` at boot (the project's "state flags"
  value, cf. `sMRollStateFlags`, `gSettingsStateFlags`);
- a dead `ptr = block + 1` store kept only to mirror the original's register
  use.

These blocks live in `.bss`/`.sbss` (zeros at boot); the constructor only
restates the defaults and registers teardown.
