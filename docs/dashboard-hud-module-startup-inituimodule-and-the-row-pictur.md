# Dashboard/HUD module startup: initUiModule and the row-picture box

# Dashboard/HUD module startup

`initUiModule` is the one-shot initialiser of the in-race dashboard/HUD module
(`src/auto/text_8000DFA8_.c`); `shutdownUiModule` undoes it in reverse order.
Both are called from the session setup/teardown in `main`.

## What it loads

Each load caches a refcounted handle from a resource name:

| resource | helper | cached in |
| --- | --- | --- |
| `"hlparrow.mod"` | [loadDashArrowModel](../src/auto/text_8000DFA8_.c "[[loadDashArrowModel]]") | `sArrowModelHandle` |
| `"1E0"`, `"1F0"` (art sets) | [loadHudArtSets](../src/auto/text_8000DFA8_.c "[[loadHudArtSets]]") | `gHudList0`, `gHudList1` |
| `"200"` (countdown art + `321low/high.sfx`) | [initCountdown](../src/auto/text_8000DFA8_.c "[[initCountdown]]") | `gCountdownFileHandle`, `gCountdownLowSound`, `gCountdownHighSound` |
| `"interlude.art"`, `"uifnt.gtx"` x2 | [loadInterludeBannerResources](../src/auto/text_8000DFA8_.c "[[loadInterludeBannerResources]]") | `gInterludeArtFile`, `gValueBannerFont`, `gInterludeBannerFont` |
| `"228"` | [loadHudIconArtSet](../src/auto/text_8000DFA8_.c "[[loadHudIconArtSet]]") | `gHudIconArtSet` |
| `"238"` | [loadContinuePromptArtSet](../src/auto/text_8000DFA8_.c "[[loadContinuePromptArtSet]]") | `gContinuePromptArtSet` |
| `"244"` | [openFrameArt](../src/auto/text_8000DFA8_.c "[[openFrameArt]]") | `frameArtSet` |
| `"250"` (font) | `loadFontTexture` | `dashFont` |
| `"260"` (`.val`) | `createSaveObject` | `saveDataObject` |

The numeric names are entries of the UI resource table (the string pool that
starts at `gGlyphIndexTable`).

## The row-picture box (`sArtSetHolderObject`)

A global C++ object with its own destructor, registered in
[initHudStaticState](../src/auto/text_80012314_.c "[[initHudStaticState]]"). Layout:

- words 0..3 (`+0x00..+0x0F`, f32): the height of one HUD row,
- `+0x10..+0x4F`: up to eight `{ f32 width; f32 height; }` pictures copied out
  of the row art set, front to back,
- `+0x50` (word `0x14`): the art-set handle,
- `+0x54` (word `0x15`): the tint colour, always `0x66000000`.

`initUiModule` picks the art set from the number of drivers
(`getRecordEntryCount`, the count of registered race record entries):

- two or more drivers: `"centerrows2.art"` (the name pointer `gMultiRowArtName`),
  each row 13 px high,
- one driver: `"center_rows.art"` (`gSingleRowArtName`), the single row 23 px
  high.

A missing art set, or one with fewer than four pictures
(`countArtSetEntries`), aborts with `"init_box_info: art resource %s was not
found!"` / `"... doesn't have enough parts!"` through `Abend_Log`; the
too-small case also drops the reference again with `releaseArtSet`.

## Per-driver-count UI parameters

- `gCenterItemMaxWidth` (f32) is the width budget a centred HUD text may use:
  128 px with three or more drivers, 240 px otherwise. [addTextToHudList2](../src/auto/text_8000DFA8_.c "[[addTextToHudList2]]")
  reads it to wrap centre-list rows.
- Word 1 and word 2 of the first glyph-table record (`gGlyphIndexTable[1]` /
  `[2]`, read back by [getGlyphRecordWord1](../src/auto/text_8000DFA8_.c "[[getGlyphRecordWord1]]") / [getGlyphRecordWord2](../src/auto/text_8000DFA8_.c "[[getGlyphRecordWord2]]")) are set
  to `0,4` for one driver and `3,7` for several, i.e. they select which row
  layout the glyph table's first record describes.
- `sCountdownLastNumber` is reset to `-1` so the next countdown tick redraws and
  replays its sound.

See [HUD list drawing: left, right and center row lists](hud-list-drawing-left-right-and-center-row-lists.md "[[page:hud-list-drawing-left-right-and-center-row-lists]]") for what the three
HUD row lists do with these resources, and
[Race countdown timer HUD](race-countdown-timer-hud.md "[[page:race-countdown-timer-hud]]") for the countdown itself.
