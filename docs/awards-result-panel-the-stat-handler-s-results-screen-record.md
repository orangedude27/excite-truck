# Awards result panel: the stat handler's results screen, record rows and reveal animation

# Awards result panel

After a contest, the results ("awards") screen lives at the tail of the
stat/awards manager: [createStatHandler](../src/auto/text_801CB2D8_.c "[[createStatHandler]]") allocates the `0x618`-byte
`StatHandler` published in `sStatHandler`, and everything from `+0x2C0` on is
the result panel block. [updateAwardsResultPanel](../src/auto/text_801CB2D8_.c "[[updateAwardsResultPanel]]") runs it every frame: it
skips while [statManagerIsUnavailable](../src/auto/text_801CB2D8_.c "[[statManagerIsUnavailable]]"), calls [fillResultPanelText](../src/auto/text_801CB2D8_.c "[[fillResultPanelText]]") with
the panel region (`handler + 0x2C0`) and the handler itself, fires the panel's
finish timeline via `applyEffectTimeline` (target `handler + 0x2C8`,
data `handler + 0x608`), and calls `showContinueMenu()` once the block state
(`+0x2C0`) reaches 3 — the same test as [statManagerIsComplete](../src/auto/text_801CB2D8_.c "[[statManagerIsComplete]]").

## Panel layout (handler + 0x2C0)

- `+0x000` (`0x2C0`): **state**, the reveal state machine 0→1→2→3 (below).
- `+0x004` (`0x2C4`): reveal **progress** float, eased toward its target in state 2.
- `+0x008` (`0x2C8`): **pool / anim object** — gates `fillResultPanelText`
  (it returns while this is 0), is passed to
  `startArtAnim`/`pauseArtAnim`/`advanceAnimPlayer` together with the s32 at
  `+0x1C` (`0x2DC`), and is the per-frame `applyEffectTimeline` target.
- `+0x00C..+0x014` (`0x2CC..0x2D4`): the three **art panel actors**; their
  display flags (bytes `+0x49..+0x4C`) are toggled as the reveal advances.
- `+0x18` (`0x2D8`): animation frame counter the state machine waits on.
- `+0x020..`: the **top-5 ranking rows**, five `0x3C`-byte slots filled from
  `getContestRecordEntry(getCurrentIdentSlot(), key0, key1, i)`: score
  (`formatGroupedInt`, `0x14`), name (`0x14`, via `__AXGetStackHead` when the
  entry's name index is not -1, else the empty `sBlankString`), time
  (`formatTenthsTime`, `0x14`). Empty rows get the `-` placeholder
  (`sDashPlaceholder`) in the score and name fields and the sentinel time.
- `+0x14C`: new-record count (`formatGroupedInt` of handler `+0x2AC`);
  `+0x160`: record holder name; `+0x174`: record time; `+0x264`: identity
  slot name (`getIdentSlotName`); `+0x188..+0x276`: the headline label/name/
  time and title texts chosen from `sStatHandlerStrings` localized-text
  offsets.
- `+0x348..+0x354` (`handler 0x608..0x614`): art-panel floats reset each call
  to `+0x348 = 1` (`sStatOneFloat`), `+0x34C/+0x350/+0x354 = 0`
  (`sStatZeroFloat`); with no valid rank, `+0x350` becomes
  `sTwentyFloat * progress` (20.0). This is the data region
  `updateAwardsResultPanel` hands to `applyEffectTimeline`.

## Text selection

`key0`/`key1` (handler `+0x000/+0x004`, copied from the race state by
`createStatHandler`) identify the contest. `isX` tests
`*(s32*)(getContestSlotEntry(key0) + 8) == 0x180302` — a contest-type tag
(guess: event match vs. ordinary contest) that picks which localized label
pair and title go on the panel. When the queued award has a value
(handler `+0x2BC` has-value flag) and `evaluateFloatStat` accepts it, the
panel shows the new record time from handler `+0x2B8`; otherwise it shows the
saved record (`statValueIsSet`/`getStatCurrentValue`) or the invalid-time
sentinel `-sTimeInvalidSentinel`.

## Reveal state machine

- **0**: `startArtAnim(anim, obj+0x1C)`; state = 1.
- **1**: wait while the anim frame counter (`+0x18`) is 0 or still counts
  down past the award rank (`handler + 0x2B4`, `valid` when 0..4); then
  `pauseArtAnim`, set the first actor's flags (`+0x4A=0, +0x4B=1, +0x49=1`,
  then `+0x4A=1, +0x4C=0`) and the second/third actor's (`+0x49=1, +0x4B=0,
  +0x4A=0`, chosen by `valid`); state = 2.
- **2**: `progress = min(progress + sRevealStep, sStatOneFloat)` where
  `sRevealStep = 0.0834168f` (≈5/60, the per-frame step); when
  `|progress - sStatOneFloat| <= s_floatEpsilon`, state = 3 (then
  `showContinueMenu`).
- **3**: idle. Anything else panics with the `sStatHandlerStrings` message
  at `+0x16C`.

While a rank is valid (`0..4`), the eased reveal floats are also written into
the handler's float area (`+0x2CC..+0x2EC` relative to the panel, i.e.
`handler 0x580..0x590`) plus a per-rank pair at `panel + 0x2F8 + rank*16` —
`1 + sRevealGain * progress` (gain 0.2) for the main value, and the
coefficients `sNeg19Float`, `sThreeFloat`, `sTwentySevenFloat` and
`sNeg36Float` scaled by progress for the others — the values the art-panel
timeline consumes.

*Note: `fillResultPanelText` is still an open (unmatched) claim; its
behaviour above is read from its best saved C, the rest from matched code.*
