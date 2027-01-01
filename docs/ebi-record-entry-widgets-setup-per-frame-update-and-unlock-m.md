# EBI record entry widgets: setup, per-frame update and unlock messages

# EBI record entry widgets: setup, per-frame update and unlock messages

The career screen's record list ([Career menu: the entry-list widget and its star ring](career-menu-the-entry-list-widget-and-its-star-ring.md "[[page:career-menu-the-entry-list-widget-and-its-star-ring]]") is the
ring widget that shows the same list) is built from per-entry widget objects, the *EBI record
entries*. The live list is `ebiEntryList` (entry pointers at +0x00, count at +0x04, walked by the
file-local linear-search helpers), the currently highlighted entry is the global
`selectedEbiEntry`, and the list of UI element records lives at `gUiMenuState + 0xE0`.

## Entry record layout (as used here)

* `+0x04/+0x08` target screen position; `+0x1C` the entry's UI window group id;
  `+0x20/+0x24` desired and last-applied visibility flag (the group is shown/hidden when they differ);
* `+0x28..+0x34` current position, `+0x38` approach speed, `+0x3C` eased progress, `+0x40` easing
  mode (0 = quadratic `p*p`, 1 = cubic-ish clamp with the `lbl_80564210..lbl_80564218` polynomial,
  default = clamped progress), `+0x44` "move finished" flag;
* `+0x48/+0x4C` animation target position, `+0x50/+0x5C` move-animation request flags,
  `+0x54/+0x58` alternate target;
* `+0x60` the child record object (virtuals: `text()`, `mode()`, `flagA()`, `flagB()`, a name and
  a value string);
* `+0x64` fill fade (0..1), `+0x6C` (0x1E bytes) the "current/total" text, `+0x8A` (10 bytes) the
  last-seen audio stack head name, `+0x94` selected flag, `+0x98/+0x99` flagA/flagB unlock flags
  latched from the child, `+0x9C` flagA "message posted" latch.

## One-time setup ([setupEbiEntry](../src/auto/text_8027E908_.c "[[setupEbiEntry]]"))

Stores the entry's custom UI control group at `+0x1C`, copies the target position into
`+0x48/+0x4C` and `+0x68`, zeroes the eased alpha, raises the move flag `+0x50`, then formats the
child's grouped-int `text()` into `+0x6C`, appends `"/"` plus the child's `suffix()` (the
`"12/34"` counter), and posts the first-time unlock messages below.

## Per-frame update ([updateEbiEntry](../src/auto/text_8027E908_.c "[[updateEbiEntry]]"))

1. Applies the visibility flag: `showActiveWindowGroup`/`hideActiveWindowGroup` on `+0x1C` when
   `+0x20` changed, then moves the group with `UIMoveGroup`.
2. Eases `+0x3C` by `+0x38 * getFrameDeltaTime()`, clamps by the `+0x40` mode, and interpolates the
   position from `+0x28..+0x34` toward `+0x48/+0x4C` with the eased shape.
3. Rebuilds the `+0x6C` text (`formatGroupedInt` of `text()`, then `"/"` + `suffix()`).
4. Refreshes the fill fade `+0x64` (delta `getFrameDeltaTime() / lbl_8056422C`, negated for
   unselected entries, clamped to [0,1]); the star-icon window groups at entry slot `+0x0B`
   (flagA) and `+0x15` (flagB) are moved by the fade and shown/hidden with the latched flags.
5. When an unlock flag rises (`+0x98 == 0 && flagA() != 0`, same for flagB) it plays the
   career manager sound `base+0x1BC` / `base+0x1E0` and posts the unlock message; when the audio
   stack head name (`__AXGetStackHead`) changes and `mode()` is 0..4 it plays `base+0x1A0`/`base+0x180`
   and stores the new name.

## Unlock messages

Every message is `boundedSprintf(text, 0x64, "%s%d", formatString, slotIndex + 1)` where
`slotIndex` is the entry's index in `ebiEntryList`; then [activateTrailByName](../src/auto/text_80236728_.c "[[activateTrailByName]]") starts the named
trail and [addAnimToWaitFor](../src/auto/text_8027E908_.c "[[addAnimToWaitFor]]") queues the anim wait (0x1E-byte slots in the
`gActiveUiListState` list, `Abend_Log` on overflow).

## The record popup ([showCareerRecordPopup](../src/auto/text_8027E908_.c "[[showCareerRecordPopup]]"))

Opened when the panel requests it (`updateEbiEntryPanel` field `+0x2B`): formats a title from the
record's name, copies the `"nocup_unlock"` record key, fetches two career-manager record handles
(`v10`/`v11`), builds a fill widget whose `values[]` come from the record item's `v16()`, and runs
[runDescriptorUiFlow](../src/auto/text_802115AC.cpp "[[runDescriptorUiFlow]]"); afterwards the widget is removed from the UI list and
`gSelectedEntry` cleared. [showUnlockMessagePopup](../src/auto/text_8027E908_.c "[[showUnlockMessagePopup]]") and [showTitleMessagePopup](../src/auto/text_8027E908_.c "[[showTitleMessagePopup]]")
([Selection-mode-2 career unlock popups](selection-mode-2-career-unlock-popups.md "[[page:selection-mode-2-career-unlock-popups]]")) are the simpler sibling popups.

Porting note: the `+0x0B`/`+0x15` star groups are addressed relative to the entry's *slot index in
ebiEntryList*, not to the record, so the search helper's index is part of the layout contract.
