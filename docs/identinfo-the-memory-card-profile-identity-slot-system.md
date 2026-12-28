# IdentInfo: the memory-card profile (identity slot) system

IdentInfo is the game's save-profile layer for the memory card: four player
slots, each a 0x18-byte entry, plus a table of registered subsystem records
that get per-slot storage carved out of the same block.

## Storage and lifecycle

- [initIdentInfoSystem](../src/auto/text_8000D884_.c "[[initIdentInfoSystem]]") allocates the block with `taggedMemAlloc` (tag
  `identInfoTagName`, the string "IdentInfo", size `identBlockSize`),
  registers it with the memcard manager as chunk `'Idnt'`
  (`MemcardRegisterChunk(0x49646E74, 2, block, size, handleIdentInfoEvent)`),
  points the global `identSlots` at the block and resets it
  ([resetIdentInfoTable](../src/auto/text_8000D884_.c "[[resetIdentInfoTable]]")), then selects and clears slots 3..0. It also sets
  the `identInfoInitialized` flag.
- [shutdownIdentInfoSystem](../src/auto/text_8000D884_.c "[[shutdownIdentInfoSystem]]") frees the block back to the ring allocator and
  clears `identSlots`/`identInfoBlock`.
- `identSlots` layout (from [resetIdentInfoTable](../src/auto/text_8000D884_.c "[[resetIdentInfoTable]]")): word 0 is the active
  slot index; then four 0x18-byte `IdentSlot`s (`state` at +0, 0x14-byte
  `name`); then four 0x12-byte localized default names ("Player N"); then
  four ids, initialised to -1.

## Slot state machine

Slot `state` (word at entry+4): **0 = empty**, **1 = used/pending**,
**2 = active**. [activateSelectedIdentSlot](../src/auto/text_8000D884_.c "[[activateSelectedIdentSlot]]") sets the selected slot to 2;
[isIdentSlotActive](../src/auto/text_8000D884_.c "[[isIdentSlotActive]]") / [isIdentSlotEmpty](../src/auto/text_8000D884_.c "[[isIdentSlotEmpty]]") test it;
[nameCurrentIdentSlot](../src/auto/text_8000D884_.c "[[nameCurrentIdentSlot]]") marks the slot used and copies a 0x12-byte name into
entry+8; [getIdentSlotName](../src/auto/text_8000D884_.c "[[getIdentSlotName]]") returns entry+8 or the localized
`UIProfile:EMPTY_SLOT` text for an unused slot.

## Selection and records

- [selectIdentSlot](../src/auto/text_8000D884_.c "[[selectIdentSlot]]") sets the active slot (`*identSlots`) and recomputes
  every record's data pointer: `*rec[2] = block + rec[5] + rec[3] * slot`
  (per-slot base, stride, and pointer-to-pointer).
- [registerIdentRecord](../src/auto/text_8000D884_.c "[[registerIdentRecord]]") registers a record: it appends a 0x18-byte entry
  (tag, type, data-pointer address, per-slot size, clear callback, block
  offset) to `identRecordTable`, bumps `identRecordCount`, and grows the
  block-size bumper `identBlockSize` by `slotByteSize * 4` (one buffer per
  ident slot). The one known caller registers the driver record `'Drvr'` with
  `sVehicleSlotTable` (size 0x960, callback `refreshVehicleSlotColors`) in
  text_80016354_.c.
- [clearIdentSlots](../src/auto/text_8000D884_.c "[[clearIdentSlots]]") zeroes the selected slot's state, notifies callbacks of
  event 0, then for every record memsets the current slot's data buffer
  (`*rec[2]`, `rec[3]` bytes) and runs the record's optional clear callback
  `rec[4]`.

## Callbacks

Subsystems register with [registerIdentCallback](../src/auto/text_8000D884_.c "[[registerIdentCallback]]") (duplicates are rejected
with an `Abend_Log` warning); [notifyIdentCallbacks](../src/auto/text_8000D884_.c "[[notifyIdentCallbacks]]") calls each one as
`cb(*identSlots, event)`. Known event ids: 0 = slot cleared, 1 = table
changed, 2 = slot change begin, 3 = slot change end.
[handleIdentInfoEvent](../src/auto/text_8000D884_.c "[[handleIdentInfoEvent]]") is the memcard chunk's handler: 1 re-selects the
active slot, 2 resets the table, 3 notifies callbacks of 1, 4/5 rewrite all
four slots' states to 1/2 (walking word offsets 4, 0x1C, 0x34, 0x4C).

## Player flow

[selectIdentSlotForUse](../src/auto/text_8024C370_.c "[[selectIdentSlotForUse]]") (text_8024C370_.c) picks a slot from the driver
menu: empty slots run the name-entry dialog (`showNameEnterDialog`) then
create the slot (select, clear, name, write memcard image, refresh); existing
slots are just selected. The menu's load/save actions
(`reloadSaveDataAndRefreshMenu`, `storeSaveDataAndRefreshMenu`) re-read or
write the whole save image and rebuild the displayed name/state arrays.
