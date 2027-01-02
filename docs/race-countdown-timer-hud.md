# Race countdown timer HUD

# Race countdown timer HUD

The pre-race countdown is drawn by `drawRaceCountdown` (called from [drawCountdownTimer](../src/auto/text_8000DFA8_.c "[[drawCountdownTimer]]")). It reads a float race timer at offset 0x10 of the game-state sub-object ([getGameStateSub](../src/auto/text_801E78D8_.c "[[getGameStateSub]]")) and renders one of three states into a 32-byte text buffer:

- **Numbers 3-2-1** — while `0.01 < time <= 3.0` it shows `(s32)ceil(time)`, formatted with the message key at `gGlyphIndexTable+0x190` ([getLocalizedTextThunk](../src/auto/text_8012FAB8_.c "[[getLocalizedTextThunk]]")). When the shown number differs from the saved last-number slot `sCountdownLastNumber` (init -1) it triggers the per-step sound `gCountdownLowSound`; the draw scale is the fractional remainder `number - time` (pop effect).
- **"GO!"** — once the timer drops below 0.01, while `-time < 1.5` it shows the key at `gGlyphIndexTable+0x1A4` and triggers the "GO" sound `gCountdownHighSound` on the first frame. Scale is `clamp(-time - 0.5, 0, 1)`. During the last 0.7 s of the phase the alpha fades linearly from 255 to 0: with `y = 1.5 + time`, if `y < 0.7` then `alpha *= y / 0.7`, folded into the top byte of the style word.
- **Nothing** — otherwise the number stays -1 and no text is drawn.

For the text draw it looks up two style records in the save-data object (`saveDataObject`) by keys at `gGlyphIndexTable+0x1B8` and `+0x1C4`, copies both 0x20-byte style records, sets the faded alpha into the upper byte of field 0x18 of the first record, and calls `hudDrawFormatted` between `setFontTemplateWord(-1)` / `resetFontTemplateWord()`. The viewport is saved/restored around the whole draw.

## Race-start info panels on the same timeline

[drawRaceStartInfoPanels](../src/auto/text_801491B8_.c "[[drawRaceStartInfoPanels]]") draws the other race-start HUD information on the same round clock (`elapsed`, the float at game-state +0x10), walking the timeline backwards from 8.0 s in fixed sub-windows:

| boundary constant | value | window |
|---|---|---|
| `sEightSeconds` | 8.0 | rank/score panel end |
| −0.8, −0.3 | 7.2, 6.9 | score fade-out window |
| −0.15 | 6.75 | time-diff panel end |
| −0.8, −0.3 | 5.95, 5.65 | diff fade-out window |
| −0.15 | 5.5 | lap-count panel end |
| −0.8, −0.3 | 4.7, 4.4 | lap fade-out window / countdown timer end |

The countdown timer itself only draws while `elapsed < 4.4 s`. The whole panel set is skipped while a challenge sub-task is active ([isChallengeTaskActive](../src/auto/text_80160C8C_.c "[[isChallengeTaskActive]]")).

Panel and detail text objects are looked up each frame from the race layout selected by racer count (`raceLayout2P` when [GetRacerCount](../src/auto/text_801E78D8_.c "[[GetRacerCount]]") == 2, else `raceLayout1P`) through the layout object's vtable slot 1, keyed by string-table entries in `hiScoreTargetStrings` (+0xC34/+0xC44 rank panel, +0xC54/+0xC60 score, +0xC90/+0xC9C diff, +0x334..+0x360 diff widgets, +0x344 diff target).

Each visible panel fades out on its own sub-window: `progress = clamp((elapsed - fadeStart) / (fadeEnd - fadeStart), 0, 1)`, and the fade value fed to the HUD printers is the smoothstep-style curve `-2f³+3f²` for `f` in (0,1] and `-2f³-3f²` for `f < 0`, clamped to [-1, 1] (constants `kNegativeOne`/`sOneScale`).

- **Rank/score panel** — prints the localized rank text ([getLocalizedText](../src/auto/text_8012FAB8_.c "[[getLocalizedText]]")), formats the player's rank stat ([getRankStatValue](../src/auto/text_8016071C_.c "[[getRankStatValue]]")) with [formatGroupedInt](../src/auto/text_8012FAB8_.c "[[formatGroupedInt]]"), copies the 0x20-byte style record out of the score panel object, shifts its x by `-0.5 * measureStyledTextWidth(...)` and prints it into the detail object; [notifyScoreOverlayUpdate](../src/auto/text_8001DA5C.cpp "[[notifyScoreOverlayUpdate]]") is called every frame with the player's car index ([GetPlayerCarIndex](../src/auto/text_801E78D8_.c "[[GetPlayerCarIndex]]")).
- **Time-diff panel** — maps the scene difficulty ([getDifficultySceneType](../src/auto/text_80204AA4_.c "[[getDifficultySceneType]]"): 0→1, 1→3, 2→5, other logs via [Abend\_Log](../src/game/abend.c "[[Abend_Log]]")) and draws two [hudDrawWidgetPair](../src/auto/text_80144F40.cpp "[[hudDrawWidgetPair]]") widget groups. The time difference is `*(f32*)(timesBase+0x8DC) - *(f32*)(timesBase+0x8D4)`, clamped to ≥ 0, appended to the diff record by [appendTimeToTextEntry](../src/auto/text_801491B8_.c "[[appendTimeToTextEntry]]") after [interpolateHudEntry](../src/auto/text_80144F40.cpp "[[interpolateHudEntry]]") sets the style.
- **Lap-count panel** — reads the lap count at game-state +8, formats it with [writeTextNumber](../src/auto/text_8012FAB8_.c "[[writeTextNumber]]"), copies the lap panel object's style record (same x-shift as the score panel) and prints it; [setLapReadout](../src/auto/text_80013BD0_.c "[[setLapReadout]]") records the count for the player config. [findLapBody0Element](../src/auto/text_80013BD0_.c "[[findLapBody0Element]]")/[findLapNumberElement](../src/auto/text_80013BD0_.c "[[findLapNumberElement]]") pick the layout elements (widescreen vs 4:3).

All text drawing goes through [hudPrintFormatted](../src/auto/text_80144F40.cpp "[[hudPrintFormatted]]"); the function always returns 1.
