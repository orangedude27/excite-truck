# Car engine sound: the per-car curve table and gear selection

# Car engine sounds

Each active car owns one **0x34-byte engine-sound entry** in the global
`carEntryArray`. The array is allocated once for `activeCarCount` cars
([allocateCarEntryArray](../src/auto/text_801D1184_.c "[[allocateCarEntryArray]]")), every entry is zeroed by [initCarEntry](../src/auto/text_801D1184_.c "[[initCarEntry]]") (the eight
floats at 0x4..0x20), the first float is reset by [zeroCarEntryValue](../src/auto/text_801D1184_.c "[[zeroCarEntryValue]]")
([resetCarEntries](../src/auto/text_801D1184_.c "[[resetCarEntries]]")) and the whole entry is filled from the car object by
[fillCarEntry](../src/auto/text_801D1184_.c "[[fillCarEntry]]") and its trampoline [fillCarEntryThunk](../src/auto/text_801D1184_.c "[[fillCarEntryThunk]]") (the iterator callback
[fillCarEntryCallback](../src/auto/text_801D1184_.c "[[fillCarEntryCallback]]") walks the array). The array itself carries a 0x10-byte
allocation header that [freeCarEntries](../src/auto/text_801D1184_.c "[[freeCarEntries]]") skips when freeing it, and it is
allocated under the name string `carelemNameStr` ("carelem").

Because `0x34` is exactly 13 floats, the entry can be read as `float entry[13]`
and that is how the curve evaluator treats it:

| float | meaning |
| --- | --- |
| [0] | output of the curve evaluation |
| [1], [2], [3] | quadratic `c + b*f + a*f^2` used above the threshold |
| [4], [5], [6] | quadratic used below the threshold |
| [7] | linear damping term, subtracted as `entry[7] * f` |
| [8] | start of the excess-speed range |
| [9] | gain of the excess-speed term |
| [10] | floor of the curve value |
| [11] | threshold between the two quadratics |
| [12] | speed limit (peak) of the curve |

## Building the table

[fillCarEntry](../src/auto/text_801D1184_.c "[[fillCarEntry]]") takes the car object `gCarTable[carIndex]`, gathers three of its
acoustic parameters (the floats at +0x2DC, +0x2E4 and +0x2E8) plus two more floats
out of the car's tuning bundle at +0x32C, and passes them to
[buildCarEngineSoundCurve](../src/auto/text_8018185C_.c "[[buildCarEngineSoundCurve]]") with a 1.25 scale (`carEntryBundleScale`) applied to
the first. That helper packs the six scalars into a local array and calls
[computeEngineSoundCurve](../src/auto/text_8018185C_.c "[[computeEngineSoundCurve]]"), which is where the coefficients above are actually
computed: it normalises the RPM terms (5252.0f / value), clamps small divisors to
1e-05f, derives the excess-range start as `y / 8000`, and writes the two
quadratics as a slope plus a tangent line. [fillCarEntry](../src/auto/text_801D1184_.c "[[fillCarEntry]]") then copies one more
float (source+0x390, the curve's speed limit) into entry[12]'s slot at +0x30.

## Evaluating the curve

[updateCarEngineSoundEntry](../src/auto/text_801D1184_.c "[[updateCarEngineSoundEntry]]") is the whole curve evaluation. It reads the car's
speed factor from the car object (`gCarTable[carIndex] + 0x25D0`) and its gain
scale from `+0x25F4`, then

* if `f > entry[11]`: `value = max(entry[10], entry[3] + entry[2]*f + entry[1]*f^2
  - entry[9] * max(0, f - entry[8]))`
* else: `value = entry[6] + entry[5]*f + entry[4]*f^2`

and finally stores `entry[0] = gain * value - f * entry[7]`. The result is scaled
by the car's gain so several cars can share the same curve shape at different
volumes. [updateEngineSoundEntries](../src/auto/text_801D1184_.c "[[updateEngineSoundEntries]]") runs this for every active car each frame;
[updateEngineSoundCollection](../src/game/engsnd.c "[[updateEngineSoundCollection]]") is the sibling mixer (main/game/engsnd) that later
turns per-entry values into playback rates and volumes for the sound objects.

## Gear selection

A second per-car record drives gear/rpm behaviour: a **0x9C-byte** object (the
type behind `CarEngineSoundState`/`Obj801D`) made of 0x2C bytes of scalars plus
seven 16-byte gear rows of type `CarSoundGear`/`Rec801D` — the C struct
over-declares `rec[8]`, but the array is cleared with a 0x70-byte memset and only
`max <= 7` gears are filled. [initCarEngineSound](../src/auto/text_801D14EC_.c "[[initCarEngineSound]]") builds one of them from
`tuning = gCarTable[carIndex]`:

* `state->mul` = float at `tuning+0x35C`; `state->div` =
  `0.10472f * (base + scale*(top - base)) / mul` with base =
  `tuning+0x23E8`, scale = `tuning+0x358`, top = `tuning+0x2544` (0.10472 ≈ 2π/60,
  an RPM→rad/s conversion); `state->max` = int at `tuning+0x360`.
* each gear row starts as `rec[i].ratio` = float at `tuning+0x364 + 4*i` (the
  per-gear ratio copied from the tuning bundle at `tuning+0x32C`).
* for every gear but the top one, it scans `speed` upward from
  `engineCurveSampleStartSpeed` (3500) in steps of 50.0f while
  `speed < curve[12]`, evaluating the same two-branch curve value as
  [updateCarEngineSoundEntry](../src/auto/text_801D1184_.c "[[updateCarEngineSoundEntry]]") (without the gain) at `speed` and at the next
  gear's equivalent speed (`nextSpeed = speed * rec[i+1].ratio / rec[i].ratio`),
  forming an output estimate `ratio * (curveValue - curve[7]*speed)` for each
  gear, and stops at the first speed where the next gear's estimate exceeds the
  current gear's. That speed over `rec[i].ratio` becomes the upshift point
  `rec[i].upshiftSpeed`; the top gear gets `rec[i].upshiftSpeed = 100000.0f`
  (never upshift).
* `rec[i].downshiftLo = 0.85 * min(curve[12]/rec[i].ratio,
  rec[i-1].upshiftSpeed)` and `rec[i].downshiftHi = 0.9 *` the same min (first
  gear: both 0) — a hysteresis band below the upshift point.

[updateCarGearState](../src/auto/text_801D14EC_.c "[[updateCarGearState]]") (0x801D183C) is the per-frame update: it computes a target
speed `v = (k + b*(m*a - k)) / div` (m = `tuning+0x25D8`, k = `tuning+0x25CC`,
a/b = tuning floats `0x80562A6C`/`0x80562A70`), steps the gear index up when
`v > rec[cur-1].upshiftSpeed` and down when `v` falls below the band
`rec[cur-1].downshiftHi + gain*(rec[cur-1].downshiftLo -
rec[cur-1].downshiftHi)` (gain = `tuning+0x25F4`), holds shift timers
(`timer1`/`timer2`) so a gear change cannot repeat in quick succession
(force-commit after 0.25 s, blip `f4` by 0.8 upshift / -1.0 downshift), and
finally sets the playback multiplier to `state->mul * rec[|gear| - 1].ratio`
scaled by -0.67 for reverse gear. [resetCarEngineSoundState](../src/auto/text_801D14EC_.c "[[resetCarEngineSoundState]]") clears the dynamic
half of that record between races so the car starts in first gear with no shift
timer.

The split of responsibility matters when porting: the 13-float table is pure
data derived from the car's tuning, while the gear record is runtime state that
must be reset per race.
