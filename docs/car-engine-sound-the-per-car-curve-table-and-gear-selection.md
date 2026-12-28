# Car engine sound: the per-car curve table and gear selection

# Car engine sounds

Each active car owns one **0x34-byte engine-sound entry** in the global
`carEntryArray`. The array is allocated once for `activeCarCount` cars
([allocateCarEntryArray](../src/auto/text_801D1184_.c "[[allocateCarEntryArray]]")), every entry is zeroed by [initCarEntry](../src/auto/text_801D1184_.c "[[initCarEntry]]") (the eight
floats at 0x4..0x20), the first float is reset by [zeroCarEntryValue](../src/auto/text_801D1184_.c "[[zeroCarEntryValue]]")
([resetCarEntries](../src/auto/text_801D1184_.c "[[resetCarEntries]]")) and the whole entry is filled from the car object by
[fillCarEntry](../src/auto/text_801D1184_.c "[[fillCarEntry]]"), which drives the 6-float bundle at 0x4..0x20 through
`fn_801819A0` and copies one more float to +0x30.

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

## Gear selection (unverified decompilation)

A second, per-car record (the object behind `Obj801D`, 0x2C bytes plus eight
16-byte gear records) drives the actual gear/rpm behaviour. `initCarEngineSound`
samples the same curve table to build, for each gear, the speed interval
`[r->b, r->c..d]` at which the next gear should be engaged, scaling each record
by the car's gear ratios (`gCarTable[idx] + 0x32C`). `fn_801D183C` is the
per-frame update: it compares the current rpm against the current gear's
interval and steps the gear index up or down, holds a shift timer so a gear
change cannot be made twice in quick succession, and finally sets the playback
multiplier to `p->mul * gear[|gear| - 1].a`. `resetCarEngineSoundState` clears
the dynamic half of that record between races so the car starts in first gear
with no shift timer.

The split of responsibility matters when porting: the 13-float table is pure
data derived from the car's tuning, while the gear record is runtime state that
must be reset per race.
