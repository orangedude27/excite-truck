# AI skill/speed table: contest factors, difficulty interpolation, jittered times

# AI skill/speed table

Every AI racer gets a **skill-range** and a **speed factor** from the contest/event data at
race setup; the game stores them per entry in `gAiSkillSpeedTable` and spends them during the
race (spread, jittered element times, qualifying times). The code lives in
`src/auto/text_8013A660_.c`.

## Table layout

`gAiSkillSpeedTable` is an 8-byte float header followed by 8-byte entries, one per AI car:
two floats each (a skill-range value and a speed-factor value;
[getAiSkillSpeedEntry](../src/auto/text_8013A660_.c "[[getAiSkillSpeedEntry]]") returns `base + 8 + index*8`, [setAiSkillSpeedEntry](../src/auto/text_8013A660_.c "[[setAiSkillSpeedEntry]]") writes both
fields of an entry). [getAiSpeedFactor](../src/auto/text_8013A660_.c "[[getAiSpeedFactor]]") returns the entry's speed factor scaled by the
debug slider `aiSpeedFactor`, or a fallback `1.0 - 0.01*index` when `aiSpeedUseFallback` is set
(table unavailable).

## Build flow

[buildAiSkillSpeedTable](../src/auto/text_8013A660_.c "[[buildAiSkillSpeedTable]]") walks the contest definition's `0x78`-byte entries (count at `+0x3C0`,
a value int at `+0x68` of each), collects those ints, calls the builder at `0x8013AC78`
(`fn_8013AC78`, still open), resets `aiSpeedFactor` to `aiDefaultSpeedBase`, adds a debug
float slider row for it, sets `gAiSkillSpeedTableBuilt = 1` and clears `aiSpeedUseFallback`.
[clearAiSkillSpeedTableBuilt](../src/auto/text_8013A660_.c "[[clearAiSkillSpeedTableBuilt]]") drops the flag during AI teardown.

`fn_8013AC78` (by address, open): takes the base pair from [getContestSkillSpeed](../src/auto/text_8013A660_.c "[[getContestSkillSpeed]]") (or a debug
override passed in), sets the driver's `rtt_speed_factor` via [setDriverSpeedFactor](../src/auto/text_8013A660_.c "[[setDriverSpeedFactor]]"), then
scores every car (`randomIntInRange(3, -2, 2)` jitter plus a per-car bonus from the car defs),
sorts with [compareAiCarJitterScore](../src/auto/text_8013A660_.c "[[compareAiCarJitterScore]]"), and writes a descending spread — entry k of n gets
`base - (k/(n-1)) * range` into both of its floats. Finally per-car property overrides (string
keys at `+0xF4`/`+0x10C` of the warning-string block; their content is not decoded) can
overwrite one or both floats.

## Where the base pair comes from

[getContestSkillSpeed](../src/auto/text_8013A660_.c "[[getContestSkillSpeed]]") resolves `entry[0]` to a scene record (0x28 bytes) and, via the id at
`+4`, an event record (0x84/0x88 bytes); the contest table is the scene record's `+0x20` and
the event table the event record's `+0x80`. Each table can supply the pair two ways:

- [readPlainSkillSpeed](../src/auto/text_8013A660_.c "[[readPlainSkillSpeed]]") reads the plain `speed_factor`/`skill_range` elements.
- [readInterpolatedSkillSpeed](../src/auto/text_8013A660_.c "[[readInterpolatedSkillSpeed]]") is used when the table has `easy_skill_range`: it turns the
  race stage (`entry[3]`, the int at `+0xC` of the entry) into a difficulty pair with
  [getStageTableRow](../src/auto/text_8013A660_.c "[[getStageTableRow]]") and lerps each element with [getInterpolatedElement](../src/auto/text_8013A660_.c "[[getInterpolatedElement]]").

If none of the four lookups finds anything it falls back to `defaultSkillRange`/`defaultSpeedFactor`
(0.05 / 1.5) and logs the "no skill for this contest" warning. Unless alternate mode is enabled
([isAlternateModeEnabled](../src/auto/text_8027AA08_.c "[[isAlternateModeEnabled]]")), the stage-scaled `srd`/`sfd` deltas from [getStageElementDelta](../src/auto/text_8013A660_.c "[[getStageElementDelta]]")
are added on.

## Difficulty interpolation

[getStageTableRow](../src/auto/text_8013A660_.c "[[getStageTableRow]]") maps a race stage 0–4 through the `stageRowFractions` table
(`{int row; float frac}` × 5; rows are all 0, fractions 0, 0.5, 1, 0.5, 1) to a row index and a
fraction; stages above 4 panic with "Unrecognized AI Strength %d".
[getInterpolatedElement](../src/auto/text_8013A660_.c "[[getInterpolatedElement]]") builds the difficulty-prefixed names with
[buildDifficultyElementName](../src/auto/text_8013A660_.c "[[buildDifficultyElementName]]") (prefixes `easy_`/`medium_`/`hard_` from `difficultyPrefixes`,
[getDifficultyPrefix](../src/auto/text_8013A660_.c "[[getDifficultyPrefix]]")), reads both through the table's get-float vslot and lerps
`lower + frac*(upper-lower)`. [hasDifficultyElement](../src/auto/text_8013A660_.c "[[hasDifficultyElement]]") tests whether any of the three prefixed
variants exists; [reportMissingDifficultyElements](../src/auto/text_8013A660_.c "[[reportMissingDifficultyElements]]") panics per missing variant, and
[reportMissingElement](../src/auto/text_8013A660_.c "[[reportMissingElement]]") is the per-element warning.

## Spending the table

[getJitteredElementTime](../src/auto/text_8013A660_.c "[[getJitteredElementTime]]") divides an entry's ideal timing ([getIdealExtTiming](../src/auto/text_8013A660_.c "[[getIdealExtTiming]]"): the object's
`IDEAL_EXT_TIMING` extension, default 60.0) by the entry's speed factor and adds a random
fraction of it (`timingJitterMin`..`timingJitterMax`); [getAiQualifyTime](../src/auto/text_8013A660_.c "[[getAiQualifyTime]]") adds the configurable
`qualify_bias` ([getAiConfigFloat](../src/auto/text_8013471C_.c "[[getAiConfigFloat]]"), default 0.0).
