# Race countdown timer HUD

The pre-race countdown is drawn by `drawRaceCountdown` (called from [drawCountdownTimer](../src/auto/text_8000DFA8_.c "[[drawCountdownTimer]]")). It reads a float race timer at offset 0x10 of the game-state sub-object ([getGameStateSub](../src/auto/text_801E78D8_.c "[[getGameStateSub]]")) and renders one of three states into a 32-byte text buffer:

- **Numbers 3-2-1** — while `0.01 < time <= 3.0` it shows `(s32)ceil(time)`, formatted with the message key at `gGlyphIndexTable+0x190` ([getLocalizedTextThunk](../src/auto/text_8012FAB8_.c "[[getLocalizedTextThunk]]")). When the shown number differs from the saved last-number slot `sCountdownLastNumber` (init -1) it triggers the per-step sound `gCountdownLowSound`; the draw scale is the fractional remainder `number - time` (pop effect).
- **"GO!"** — once the timer drops below 0.01, while `-time < 1.5` it shows the key at `gGlyphIndexTable+0x1A4` and triggers the "GO" sound `gCountdownHighSound` on the first frame. Scale is `clamp(-time - 0.5, 0, 1)`. During the last 0.7 s of the phase the alpha fades linearly from 255 to 0: with `y = 1.5 + time`, if `y < 0.7` then `alpha *= y / 0.7`, folded into the top byte of the style word.
- **Nothing** — otherwise the number stays -1 and no text is drawn.

For the text draw it looks up two style records in the save-data object (`saveDataObject`) by keys at `gGlyphIndexTable+0x1B8` and `+0x1C4`, copies both 0x20-byte style records, sets the faded alpha into the upper byte of field 0x18 of the first record, and calls `hudDrawFormatted` between `setFontTemplateWord(-1)` / `resetFontTemplateWord()`. The viewport is saved/restored around the whole draw.
