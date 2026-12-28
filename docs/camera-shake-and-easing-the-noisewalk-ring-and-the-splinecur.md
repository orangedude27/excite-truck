# Camera shake and easing: the NoiseWalk ring and the SplineCursor

The four-camera array (the `Camera` struct in `src/auto/text_80265DD8_.c`) gets two kinds of per-frame motion on top of its mode placement: a **random walk** that shakes the look point, and a **cubic-eased cursor** that eases the field of view. Both are advanced from the main camera update (`src/auto/text_80270AE8_.c`, the `e->flags & 2` / `e->flags & 1` branches) using [KERNEL\_GetTimeMs](../src/game/kernel.c "[[KERNEL_GetTimeMs]]") and paused by [isPhysicsReady](../src/auto/text_80176460_.c "[[isPhysicsReady]]").

## The noise ring

The noise ring is a static array of `NOISE_POINT_COUNT` = 100 `NoisePoint { x, y, duration }` entries (`lbl_804999A0`). [NoisePoints\_Randomize](../src/auto/text_80265DD8_.c "[[NoisePoints_Randomize]]") refills the whole ring with random values — x/y are degrees drawn from ±`lbl_8055C4E0` / `lbl_8055C4E4` and converted to radians by `pi/180`, duration is a random int in `lbl_8055C4E8..lbl_8055C4EC` — and runs once during camera-system init, together with the camera reset.

Every camera carries a `NoiseWalk` cursor at `+0x160` (`index`, `elapsed`, `lastTime`, `weight`, `x`, `y`). [NoiseWalk\_Reset](../src/auto/text_80265DD8_.c "[[NoiseWalk_Reset]]") zeroes it; [NoiseWalk\_Advance](../src/auto/text_80265DD8_.c "[[NoiseWalk_Advance]]") walks it: it accumulates the time since the last call into `elapsed`, steps the index forward while `elapsed` exceeds the current point's duration, eases the step to the next point with the smoothstep `3t²−2t³` of the fraction (clamped to ±1, and odd about zero so a negative fraction — time run backwards — leans back towards the previous point), and leaves the interpolated `x`/`y` and the `weight`. A non-zero `paused` argument only re-syncs the clock, so paused time never moves the walk.

The main camera update feeds the walk into the look point through [fn\_80266070](../src/auto/text_80265DD8_.c "[[fn_80266070]]"): it scales a direction vector (camera `+0x12C`) by the walk's `y`, adds `weight * `[PSVECMag](../src/revolution/MTX/vec.c "[[PSVECMag]]")`(direction)` on top as a vertical component, and writes the result to camera `+0x4C` around the base at `+0xE4` — i.e. the walk offsets where the camera looks.

## The SplineCursor

Each camera also has a 0x1C-byte `SplineCursor` at `+0x178` (`include/game/physcam.h`). [SplineCursor\_Reset](../src/auto/text_80265DD8_.c "[[SplineCursor_Reset]]") / [Camera\_InitSplineCursor](../src/auto/text_80265DD8_.c "[[Camera_InitSplineCursor]]") clear both indices, seed the value at `+8` from `lbl_8055C4C0` and the scale at `+0xC` to 1.0.

[SplineCursor\_Advance](../src/auto/text_80265DD8_.c "[[SplineCursor_Advance]]") does three things in order: if the reset-scale flag is set it re-seeds the `+8` value from `lbl_8055C4BC * scaleFactor` clamped to `lbl_8055C4C0` and clears the elapsed accumulator; if hard-reset it just re-stamps the time; otherwise it accumulates the time delta into `+4`, normalizes the accumulated time between `lbl_8055C4B4` (min) and `lbl_8055C4B8` (max), clamps that to 0..1 as `phase`, and evaluates a cubic curve of the smoothstep family (`3x²` and `-2x³` terms from `lbl_80563C34` / `lbl_80563C30`, saturated at 0.0 and 1.0) writing the eased output to `+0xC`.

The main camera update (flag `& 1`) advances the cursor with the millisecond clock and then eases the camera's field-of-view field `+0xBC`: `v = cursor[+8] + cursor[+0xC] * (fov − cursor[+8])`, storing the result back into both `+0x194` and `+0xBC` — the cursor value at `+8` acts as the pivot the eased output lerps the fov around.
