# Interlude debug menu and timeline editor

# Interlude debug menu and timeline editor

The unit `main/auto/text_801C2F58_` holds Excite Truck's on-console debug menu: a table-driven
menu that edits a timeline of debug events (sound samples, curve events, AI-think "interlude"
commands, position markers) which the race replays/interprets.

## Menu table and dispatch

[fn\_801C855C](../src/auto/text_801C2F58_.c "[[fn_801C855C]]") builds the menu at runtime: a 0x210-byte root (`sDebugMenuTable`) whose slots hold
arrays of 16-byte items `{ const char *name; void *callback; u32 id; s32 flags; }`, with the item
names packed as strings in `lbl_80336B00`. Item ids seen in the table include 0x11
([setDebugPositionToReference](../src/auto/text_801C2F58_.c "[[setDebugPositionToReference]]")) and 0x12 ([resetDebugPosition](../src/auto/text_801C2F58_.c "[[resetDebugPosition]]")).

The action to run lives in the global `sMenuAction` (`lbl_8055E868`). An item callback either
installs the next action itself (e.g. [applyWhoListAll](../src/auto/text_801C2F58_.c "[[applyWhoListAll]]"), [selectInterludeMode2](../src/auto/text_801C2F58_.c "[[selectInterludeMode2]]")) or returns it
([setDebugPositionToReference](../src/auto/text_801C2F58_.c "[[setDebugPositionToReference]]") returns `saveDebugReferencePosition`). The idle/default action is
the no-op [menuActionIdle](../src/auto/text_801C2F58_.c "[[menuActionIdle]]"); [resetDebugMenuState](../src/auto/text_801C2F58_.c "[[resetDebugMenuState]]") returns everything to that state and clears
the name lists.

## Text field and who-filters

Typed values come from the 256-byte console line `consoleLine`, opened/closed with
`setDebugTextEntryActive` (`sTextFieldFlag` `lbl_8055E83A` gates the draw). Examples:
[consoleSetInterludeIndex](../src/auto/text_801C2F58_.c "[[consoleSetInterludeIndex]]") parses an int, [setMenuPositionZ](../src/auto/text_801C2F58_.c "[[setMenuPositionZ]]") parses a float.

The name lists `sWhoList`/`sWhoNotList` hold space-separated player/object names;
`parseWhoListMask` turns a list into a player mask and a timeline entry's mask is
`mask(sWhoList) & ~mask(sWhoNotList)` (see [addSoundSampleToTimeline](../src/auto/text_801C2F58_.c "[[addSoundSampleToTimeline]]"), [fn\_801C7C04](../src/auto/text_801C2F58_.c "[[fn_801C7C04]]")).
Empty lists default to "nobody" ([applyWhoList](../src/auto/text_801C2F58_.c "[[applyWhoList]]")) or "all" ([applyWhoListAll](../src/auto/text_801C2F58_.c "[[applyWhoListAll]]")).

## Timeline entries

[appendTimelineEntry](../src/auto/text_801C2F58_.c "[[appendTimelineEntry]]") adds a 0x30C-byte entry to `sTimelineEntryTable` (count
`sTimelineEntryCount`); after edits the table is re-sorted with `compareTimelineEntries`.
Entry layout observed in code: type at +8, who-mask at +0xC, name strings at +0x10/+0x110.
Types seen: 3 = sound sample ([addSoundSampleToTimeline](../src/auto/text_801C2F58_.c "[[addSoundSampleToTimeline]]"), flags from `sDebugTimelineFlag`/
`sSampleOverlapFlag`/`sSampleMusicFlag`), 4 = curve/angle event ([fn\_801C7C04](../src/auto/text_801C2F58_.c "[[fn_801C7C04]]"), mode from
`sDebugCurveMode`), 5 = AI-think interlude (mode from `sInterludeMode`: 0 = Park per
[selectParkInterludeMode](../src/auto/text_801C2F58_.c "[[selectParkInterludeMode]]"), 3 = Follow per [selectInterludeFollow](../src/auto/text_801C2F58_.c "[[selectInterludeFollow]]")), 6 = position marker
([fn\_801C7FE4](../src/auto/text_801C2F58_.c "[[fn_801C7FE4]]"), copies the debug reference position).

## Debug position state

`lbl_80437D88` (`Unk_80437D88`) holds the position state: reference position at +0x4E0
(`sDebugRefPosition`), saved position at +0x4D4 (`savedDebugPosition`), current slot at +0x6F8
(`sDebugPosSlot`), with `sDebugPosFlag` (`lbl_8055E83B`) marking position mode active.
[setDebugPositionToReference](../src/auto/text_801C2F58_.c "[[setDebugPositionToReference]]") (id 0x11) loads the slot/saved position from the reference and
arms [saveDebugReferencePosition](../src/auto/text_801C2F58_.c "[[saveDebugReferencePosition]]") as the next action; [resetDebugPosition](../src/auto/text_801C2F58_.c "[[resetDebugPosition]]") (id 0x12) resets
the slot, clears the flag and returns to idle.
