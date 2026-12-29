# Race HUD overlays: the six widgets, the layout .val resources and their updates

# Race HUD overlays

`main/auto/text_8001DA5C` is the in-race HUD "overlay" system: one table of six widget
objects plus five layout pane containers, built once per race and torn down at the end.
Every widget is a C++ object whose vtable provides `apply(playerIndex, value)` (+0xC) and an
`update()` (+0x8) slot; the drawing itself is done through nw4hbm layout panes, which the
widgets look up by name in the loaded `.val` layout containers.

## What the module owns

[createHudOverlayWidgets](../src/auto/text_8001DA5C.cpp "[[createHudOverlayWidgets]]") loads the five layout containers with `createSaveObject` and
allocates the six widgets, storing each in the global table `hudOverlays[]` (the indices are
the `OVERLAY_*` enum in the file):

| idx | layout / widget | size | notes |
|---|---|---|---|
| - | `betalyt.val`, `betalyt_2.val` | - | the HUD line layout; the `_2` variant is used when `GetRacerCount() == 2` |
| - | `betares.val`, `betares_2.val` | - | the result/prompt layout (`_2` for two racers) |
| - | `laptitle.val` | - | the lap banner |
| 0 | `ScoreOverlay` | 0xC | holds the texture `betatex2.tex` at +4 |
| 1 | `OverheatOverlay` | 0x64 | the overheat text/warn panes |
| 2 | `GradeOverlay` | 0x38 | owns the sound `gradeup.sfx` at +0x24, eight `-1` slots from +4 to +0x20 and two floats at +0x28/+0x30 |
| 3 | `LapTitleOverlay` | 0x44 | |
| 4 | `ContinueOverlay` | 4 | |
| 5 | `OutOfTimeOverlay` | 4 | |

[cleanupRaceOverlays](../src/auto/text_8001DA5C.cpp "[[cleanupRaceOverlays]]") is the mirror image: it calls virtual `cleanup(1)` on the five layouts
and then on all six widgets, clearing every global slot. [resetHudPaneStates](../src/auto/text_8001DA5C.cpp "[[resetHudPaneStates]]") fires the
`update()` slot of all six widgets.

## Dispatch helpers

Thin dispatchers drive single widgets without exposing the table: [notifyScoreOverlayUpdate](../src/auto/text_8001DA5C.cpp "[[notifyScoreOverlayUpdate]]")
(score + grade, with the star count), [applyOverheatHudOverlay](../src/auto/text_8001DA5C.cpp "[[applyOverheatHudOverlay]]") and
[applyLapTitleHudOverlay](../src/auto/text_8001DA5C.cpp "[[applyLapTitleHudOverlay]]") (player to `apply(player, 0)`), [showContinueMenu](../src/auto/text_8001DA5C.cpp "[[showContinueMenu]]")
(`apply(9, 17)`, both arguments ignored) and [hideOutOfTimeOverlay](../src/auto/text_8001DA5C.cpp "[[hideOutOfTimeOverlay]]") (`apply(0, 0)`).

## The overlays

* **Score** - [updateScoreOverlay](../src/auto/text_8001DA5C.cpp "[[updateScoreOverlay]]") picks the `betalyt` variant by racer count, maps the
  difficulty (`getDifficultySceneType()`: 0/1/2 to art index 0/2/4, anything else logs
  "stdoverlay: Couldn't find score art idx" and uses 0) and draws `score_art` from
  `excite_artset`. The star row is the +0x18 word of the `star_color_1` pane, drawn as
  `score_star_art` with the widget's texture. The `score` pane is copied, its text replaced by
  `formatScoreText(score)`, and - when `getRecordEntryCount()` reports one of the two plain
  score modes - `score_slash`/`score_denominator` are filled from `getRankStatValue()`.
* **Overheat** - [updateOverheatOverlay](../src/auto/text_8001DA5C.cpp "[[updateOverheatOverlay]]") keeps a three-float slot per player
  (`slots + playerIndex * 3`): `[1]` the time the truck started overheating, `[2]` the 0..1
  level, `[3]` the truck's own warning level (truck +0x2588 and +0x25A0). The level is pinned
  to 1 while the truck overheats and otherwise falls by `0.0333667` per frame. Above `0.01`
  the localized `RaceOverlay:OVERHEAT` text is drawn between the `overheat_text` and
  `overheat_text_end` panes, fading in over 0.4 s and pulsing its RGB with the 64-frame sine
  pulse while its alpha is `255 * level`; above a warn level of `0.66` the `overheat_warn`
  pane is drawn instead, its colour pulsed between `0xC0FFFFFF` and `0xFFFF2020`.
  [resetOverheatOverlaySlots](../src/auto/text_8001DA5C.cpp "[[resetOverheatOverlaySlots]]") and [resetOverheatRecords](../src/auto/text_8001DA5C.cpp "[[resetOverheatRecords]]") initialise the slots
  (`-999.0f` = not started, level 0, warn 0).
* **Grade** - [updatePlayerHudSlot](../src/auto/text_8001DA5C.cpp "[[updatePlayerHudSlot]]") tracks a rank per player slot (`getGradeRank`), scales a
  `bar` pane by `getTimerFraction`, and fades the rank's text line in with a different
  multiplier above and below 0.5 progress. [resetHudSlotTimes](../src/auto/text_8001DA5C.cpp "[[resetHudSlotTimes]]") puts the not-started sentinel
  back into the two timestamp fields.
* **Lap title** - [drawLapTitle](../src/auto/text_8001DA5C.cpp "[[drawLapTitle]]") records the player's lap number and the time it was reached
  (`getCarRecord(player) + 0x1C`), then, while the lap is younger than the last of the four
  fade thresholds in `sLapTitleFadeSeconds`, picks the band the lap time falls in,
  interpolates the fade value between the thresholds on either side, and draws the localized
  "lap n" / "final lap" / "goal" strings into the left and right name panes of `laptitle.val`
  with that fade.
* **Continue / out-of-time** - [showContinuePrompt](../src/auto/text_8001DA5C.cpp "[[showContinuePrompt]]") sets the `continue_prompt` text key on
  the `betares` layout (2-player variant when needed) and redraws;
  [showTimeoutAndDisqualifiedPanes](../src/auto/text_8001DA5C.cpp "[[showTimeoutAndDisqualifiedPanes]]") does the same for the `timed_out` and `disqualified`
  result panes.

All pane lookups go through a small virtual PaneContainer (`getPane(name)` /
`select(name)`), and the pane records themselves are the 0x20-byte `PaneData` block copied
field by field - colour lives in the +0x18 word and the scale in the float at +0x10. The
system's strings (pane names, message keys, the `%s` format) are one table,
`hudOverlayStrings`, addressed by fixed offsets.
