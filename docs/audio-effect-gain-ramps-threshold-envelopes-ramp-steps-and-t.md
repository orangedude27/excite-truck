# Audio effect gain ramps: threshold envelopes, ramp steps and the 12.20 ramp tables

# Audio effect gain ramps

One family of sound effects in the game (the effect/mixer units around `0x800B72EC`,
`0x800B36CC`, `0x800B4BD8`) does not filter samples directly. It keeps **gain ramp
words** and rewrites them every frame from a threshold value; the DSP side then
multiplies its signal by them. Everything is 12.20 fixed point: `0x00100000` is 1.0, and
a multiply of two such values is `(s32)(((s64)a * b) >> 20)`.

## The effect object

The update routine [fn\_800BC538](../src/auto/text_800B72EC.cpp "[[fn_800BC538]]") takes the effect object as its first argument. The
fields it uses (from the best-attempt layout `Fn800BC538Obj`, so the names are ours):

| offset | meaning |
| --- | --- |
| `+0x04` | `mode`, the effect variant word (0 selects the "crossfade" behaviour) |
| `+0x1C` | `sub`, a second variant selector picking one of six threshold tables |
| `+0x9BC` / `+0x9C0` | `longCount`, `shortCount`: how many ramp words of each kind to update |
| `+0x9DC` / `+0x9E0` / `+0x9E4` | one-shot init flags for the mixed / long / short threshold tables |
| `+0x9E8` | flag: the per-step ramp table below has been built (it sits in a hole in `Fn800BC538Obj`) |
| `+0x9EC`, `+0x9F8`, `+0xA00` | `shortVal`, `mixVal`, `mixThr`: the 12-step threshold envelopes |
| `+0xA2A`, `+0xA56` | `longThr`, `shortThr`: threshold breakpoints |
| `+0xA6E` | 33-entry `s16` table of per-step gain factors (see below) |

The two gain buffers the routine writes live in the caller's mixer block at `+0x1B00`
and `+0x3F00`, each split into three band windows of `0x900` bytes (576 12.20 words), so
one call can rewrite six band ramps of up to 576 words each.

## Threshold envelope → ramp step

For each ramp word the routine walks the effect's threshold table with the incoming
`threshold` argument (an `s16`, a speed/RPM-like signal) and finds the first breakpoint
it exceeds. `shortVal`/`mixVal` give both the minimum index at which updating starts and,
read backwards, which **ramp step** (`sel`) applies to that word. `sel` is then mapped
through one of two `s16` index tables handed in by the caller (`arg5`, and
`arg6 + sel * 3` for the three bands) to the step number passed to
[applyRampScalePair](../src/auto/text_800B72EC.cpp "[[applyRampScalePair]]").

The envelopes the object is filled from on first use are named constants now:
`sShortEnvelopeTables` (six 0x28-byte entries, each a 12-entry `s16` threshold array
followed by a 12-entry `u8` starting-index array, picked by mode and sub),
`sMixThrBands8` / `sMixValBands8` (8 bands, mode 0) and `sMixThrBands6` /
`sMixValBands6` (6 bands, mode 1).

## The ramp tables

[applyRampScalePair](../src/auto/text_800B72EC.cpp "[[applyRampScalePair]]") needs a factor per ramp step, and takes it from a 33-entry table
built once per effect instance from one of two constant ramps chosen by the caller's
`rampSet` word:

* **steep** — halves every two steps, i.e. about `-3 dB` per step
  (`0x100000, 0x100000, 0xB504F, 0xB504F, 0x80000, …`, where `0xB504F` is 1/√2);
* **shallow** — halves every four steps, i.e. about `-1.5 dB` per step
  (`0x100000, 0x100000, 0xD744F, 0xD744F, 0xB504F, …`, where `0xD744F` is 2^-1/4).

The same ramps also exist as one shared read-only table, `sAudioRampTables` (formerly
`lbl_802F3238`, the `RampTables` struct in `src/auto/text_800B72EC.cpp`): two 8-entry
**crossfade** ramps (a monotone 0 → 1.0 fade-in at `+0x0` and its mirror fade-out at
`+0x20`), then the shallow 33-entry ramp at `+0x40` with its trailing constant words, then
the steep one at `+0xE8`. The copies of `applyRampScalePair` in the sibling overlays read
that shared table directly; the copy in `text_800B72EC.cpp` carries the same numbers as
function-local constants.

## What applyRampScalePair does with a step

[applyRampScalePair](../src/auto/text_800B72EC.cpp "[[applyRampScalePair]]") is called once per ramp word with a pair of slot pointers (a
buffer-A word and a buffer-B word):

* `mode == 0` (crossfade behaviour): B gets `A * fadeOut[index]` and A gets
  `A * fadeIn[index]`, using the two 8-entry crossfade ramps, so one buffer fades in
  while the other fades out. The per-instance table is not touched.
* otherwise the per-instance table is used: an **even** step writes
  `B = A * tab[index]`; an **odd** step first copies `B = A` and then attenuates A by
  `tab[index + 1]`.

That is why the step number indexes the table doubled: one entry per ramp word, pairs
of entries per gain step, the odd entry being a plain copy plus attenuation.

Most units define the multiply as a local `static inline` named
`fn_800C0E7C_fxmul(a, b)`; that helper is unrelated to the 649-instruction function that
is also called `fn_800C0E7C`.

## The band rotation next to it

The same mixer block is also rotated band-to-band by [fn\_800BD970](../src/auto/text_800B72EC.cpp "[[fn_800BD970]]") and its copies: for
a run of 8 words it applies `a = (y*sin + x*cos) >> 24` and `b = (y*cos - x*sin) >> 24`
with the 24-bit fractional coefficient tables `sBandRotationCos` and `sBandRotationSin`
(eight entry pairs; cos rises 0.735 → 1.0 while sin falls 0.44 → 0, i.e. the angle closes
to zero).

Facts about it:
- fact 24 (matched c, not reviewed): [applyRampScalePair](../src/auto/text_800B72EC.cpp "[[applyRampScalePair]]") exists in three matched copies: src/auto/text_800B72EC.cpp carries the four gain ramps as function-local constants, while the copies in src/auto/text_800B36CC.cpp and the linked src/auto/text_800B4BD8.cpp index the shared read-only table sAudioRampTables directly (fade-in at +0x0, fade-out at +0x20, shallow at +0x40, steep at +0xE8) — reading the shared table keeps the relocations the overlay's original object had.
- fact 17 (matched c, not reviewed): The gain-ramp effect code is duplicated per overlay unit: about fifteen `src/auto/text_*.cpp` units each carry their own file-local `RampScaleState` struct and their own byte-identical copy of [applyRampScalePair](../src/auto/text_800B72EC.cpp "[[applyRampScalePair]]") (with the `fn_800C0E7C_fxmul` 12.20 multiply at the top of each file), so a struct field or helper rename must be applied to every copy at once.
