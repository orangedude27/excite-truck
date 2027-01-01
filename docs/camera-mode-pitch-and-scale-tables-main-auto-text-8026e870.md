# Camera mode pitch and scale tables (main/auto/text_8026E870_)

The camera unit `main/auto/text_8026E870_` maps a small set of "camera modes" (ids 4, 5, 6, 7, 8, 23) to fixed pitch angles and scale factors, then post-processes the pitch for split-screen and blending.

## Supported modes and per-mode values

- [isSupportedCameraMode](../src/auto/text_8026E870_.c "[[isSupportedCameraMode]]") accepts modes {4, 5, 6, 8, 23} via a bitmask test: mode-4 must be ≤ 0x13 and bit `mode-4` of mask 0x80017 must be set. (Mode 7 is used by the pitch/scale tables below but not by this predicate.)
- [getCameraScaleForMode](../src/auto/text_8026E870_.c "[[getCameraScaleForMode]]"): mode 6 → 3.7 (`sCameraScaleType6`), mode 7 → 1.0 (`floatOneConst`), modes 4/8 and any other mode → 1.9 (`sCameraScaleTypeDefault`).
- [getCameraPitchForMode](../src/auto/text_8026E870_.c "[[getCameraPitchForMode]]"): modes 5/7 → −10° (`sCameraPitchType5`), mode 6 → −18° (`sCameraPitchType6`), modes 4/8 and default → −5.5° (`sCameraPitchDefault`). Mode 23 is a speed blend: `−18 + 5 * speedValue` (`sCameraPitch23Slope`), returned only while it stays *below* the −5.5 default; otherwise the default is returned, so the reported pitch never rises above −5.5. `getCameraPitchForModeThunk` is a tail-call alias of it.

## Split-screen pitch remap

[adjustCameraPitchForSplitScreen](../src/auto/text_8026E870_.c "[[adjustCameraPitchForSplitScreen]]") warps an angle through `floatTwoConst * atan(sPitchTangentScale * tan(floatHalfConst * angle))` = `2·atan(0.4·tan(0.5·angle))` while `getActiveRacerCount() > 1`, so each split-screen player sees a fairer view; with one racer the angle passes through unchanged.

## Choosing the pitch for a camera object

[selectCameraPitch](../src/auto/text_8026E870_.c "[[selectCameraPitch]]") reads the camera object (`+0x140` attached object, sub-object angle at `+0x258C`, interpolation factor at `+0x13C`, stored pitch at `+0x194`):

- picks stored angle A (`cameraPitchAngleA`) or B (`cameraPitchAngleB`) depending on whether the sub-object angle exceeds 0.001, and remaps both it and the interpolated angle `cameraPitchBlendBase + t*(cameraPitchLimit − cameraPitchBlendBase)` through the split-screen remap;
- an "elevated" sub-object angle (`+0x25E0` > `floatHalfConst` = 0.5, allowed only when the `+0x259C` flag is set) biases the result toward the stored value with `sElevatedPitchBlend` (0.05), or falls through to a deity-slot element lookup blended with `sInterpolatedPitchBlend` (0.02) when that element's `+0x24` field is 1;
- state changes, a not-ready physics step, the tips overlay, or a missing element take the plain stored pitch at `+0x194`. `cameraPitchLimit` is runtime-initialized (.sbss, zero at boot).

## Scaling by pitch

[scaleScalarByCameraPitch](../src/auto/text_8026E870_.c "[[scaleScalarByCameraPitch]]") returns `selectCameraPitch(object)`; when that pitch exceeds `cameraPitchLimit` it also scales `*scalar` by `cos(pitch*0.25)/cos(limit*0.25)` (`pitchCosScaleQuarter` = 0.25).
