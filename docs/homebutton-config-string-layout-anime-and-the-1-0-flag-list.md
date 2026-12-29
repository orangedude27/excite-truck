# HomeButton config string: layout, anime and the 1/0 flag list

The HomeButton (home menu) controller is configured from one comma-separated
config string. `parseHomeButtonConfig` (matched, 0x800C7774) finds the string
pointer at `*(paramBlock + 4) + 0xC`, where `paramBlock = homeButton + 4`, and
splits it:

- **Field 1 — layout name**: copied into a fresh allocator block stored at
  `homeButton + 0xA4` (NUL-terminated, from `gHomeButtonAllocatorPtr`; on
  allocation failure it panics with the HBMBase assertion
  "Failed assertion mpLayoutName").
- **Field 2 — anime name**: same, into `homeButton + 0xA8` ("Failed assertion
  mpAnimeName").
- **Field 3..N — flags**: for every remaining `','` in the string, the
  character right after the comma becomes an s32 flag: `'1'` → 1, anything
  else → 0, stored at `homeButton + 0x94 + count*4`. The number of flags is
  written to `homeButton + 8` and three times that count to `homeButton + 0xC`
  (three s32 slots per flag, only the first filled here — *guess*: the extra
  slots are padding for a 3-field-per-flag layout consumed elsewhere).

Both name buffers are freed with `MEMFreeToAllocator(gHomeButtonAllocatorPtr, ...)`
in the HomeButton controller's destructor. The caller (the controller's
constructor, e.g. `fn_800C6CE8` in the overlay units) runs
`parseHomeButtonConfig` followed by `parseQuotedFieldTable` on the same object,
then builds the rest of the controller. What the individual flag values mean
to the HomeButton UI is not established here (*guess*).

[parseHomeButtonConfig](../src/auto/text_800B72EC.cpp "[[parseHomeButtonConfig]]")
