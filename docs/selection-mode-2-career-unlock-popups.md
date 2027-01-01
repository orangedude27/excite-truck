# Selection-mode-2 career unlock popups

# Selection-mode-2 career unlock popups

The career/eBI unit `main/auto/text_8027E908_` shows two families of descriptor-menu
popups around the career unlocks. Both run the generic descriptor menu
[runDescriptorUiFlow](../src/auto/text_802115AC.cpp "[[runDescriptorUiFlow]]")(menu, -999, -999, 1) described on
[Kiosk demo selection: the cup tile screen and the EVE demo lookup](kiosk-demo-selection-the-cup-tile-screen-and-the-eve-demo-lo.md "[[page:kiosk-demo-selection-the-cup-tile-screen-and-the-eve-demo-lo]]"); menu items are
{name-token, type, data, a, b} rows (the `CareerMenuItem` struct in the file).

## The difficulty-unlock popup ([showCareerDifficultyUnlockPopup](../src/auto/text_8027E908_.c "[[showCareerDifficultyUnlockPopup]]"))

Called with an event index. It builds the event path string
`"EventPath:CAREER_DIFFICULTY_%d_UNLOCKED"` with `boundedSprintf`, then a 6-row menu:

1. type 5 row writing into `gLocalizedTextBuffer` (the congratulations text
   `"EventPath:CONGRATULATIONS"` resolved by `getLocalizedText`),
2. a `"#title"` row (type 3) carrying that localized text,
3. a `"#message"` row (type 3) carrying the localized event path text,
4. an empty-label row (`sEmptyItemLabel`, type 6, a=-2, b=13),
5. a callback row (type 8) that calls [setSelectionMode2Flag](../src/auto/text_8027E908_.c "[[setSelectionMode2Flag]]") with 2,
6. the menu-state words copied from `gUiMenuState`.

Its 5-word header is assembled from the `lbl_802FA85C` template table (word 0 picked by
`arr[index]`, index = arg0-1), the row pointer, and `lbl_802FA898` whose +8 slot holds
[playCareerLevelUpSound](../src/auto/text_8027E908_.c "[[playCareerLevelUpSound]]") as the header callback. Before running the flow it clears
`selectionMode2Flag` and `careerLevelUpSoundPlayed` so the one-shot sound can fire again.
[showUnlockMessagePopup](../src/auto/text_8027E908_.c "[[showUnlockMessagePopup]]") is a sibling popup with the same row shape built from a different string
block (guess: same purpose for another career event).

## Selection-mode-2 flag and level-up sound

[setSelectionMode2Flag](../src/auto/text_8027E908_.c "[[setSelectionMode2Flag]]") sets the byte `selectionMode2Flag` when its argument is 2 (it
is invoked as the type-8 callback row above) and refreshes the uiAnime value via
`uiAnimeScriptGetSetValue`. [playCareerLevelUpSound](../src/auto/text_8027E908_.c "[[playCareerLevelUpSound]]") plays
`"unlocked_career_a_levelup.sfx"` once per session (`careerLevelUpSoundPlayed` latch)
through the career manager object's `f12` ([getCareerManager](../src/auto/text_8027E908_.c "[[getCareerManager]]")), and only while
`selectionMode2Flag` is set.

## The unlock name popup ([showTitleMessagePopup](../src/auto/text_8027E908_.c "[[showTitleMessagePopup]]"))

A 4-row menu: a `"#title"` row with the name, a `"#message"` row with the text, an
empty-label row, and the `gUiMenuState` words; header words from the `lbl_802FA848`
template table. Its caller [updateEbiEntryPanel](../src/auto/text_8027E908_.c "[[updateEbiEntryPanel]]") watches the eBI list's scroll span
while `selectionMode2Flag` is set: when the scroll position crosses an unlockable entry's
threshold ([getUnlockableEntry](../src/auto/text_80018B70_.c "[[getUnlockableEntry]]") from the unlock subsystem,
[Unlocks: the unlock.val manager, the schedule/limits tables, gating and car-unlock status](unlocks-the-unlock-val-manager-the-schedule-limits-tables-ga.md "[[page:unlocks-the-unlock-val-manager-the-schedule-limits-tables-ga]]")), it picks a
localized name text by category ("car" vs "rank", compared with `stricmp` against the
category names) and shows it through `showTitleMessagePopup(name, text)`.

Porting note: the type codes (3 = text row, 5 = buffer row, 6 = empty row, 8 = callback
row) are read off the row shapes here and the kiosk menu; the descriptor flow itself
interprets them.
