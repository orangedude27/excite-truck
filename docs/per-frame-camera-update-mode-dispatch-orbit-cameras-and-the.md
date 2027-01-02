# Per-frame camera update: mode dispatch, orbit cameras and the crowd-cheer ramp

# Per-frame camera update: mode dispatch, orbit cameras and the crowd-cheer ramp

[updateCameraPerFrame](../src/auto/text_80265DD8_.c "[[updateCameraPerFrame]]") (main/auto/text_80265DD8_, 0x802693F4) is the per-frame update of one
entry of the four-camera array (`Camera`, 0x228 bytes). It runs once per camera from the unit's
main camera loop, which passes the camera record, a `useViewIndex` out-flag and the camera's slot.

## Working transform and reset flags

Each frame the camera copies the followed subject's rotation matrix (subject `+0x3C`) into its
working matrix at `+0xC0` and its position (subject `+0x60`) into the working position at `+0xE4`,
then rotates the subject's `+0x30` offset vector by that matrix and adds it to `+0xE4` (the
3x3 column-major multiply, matching the accepted column-major rule). The subject's `+0x118..0x120`
point is mirrored into both `+0x120..0x128` and `+0x12C..0x134` (the two points handed to
`setSoundManagerSlotData`), and `+0xE4` is copied to `+0x40..0x48`.

Two one-byte flags gate per-frame work downstream: `+0x138` (reset) is set when the mode at
`+0x10` changed since last frame — except for the deliberate 4↔0x19 (JumpCam) transitions — and
when the subject pointer at `+0x140` differs from the last one cached at `+0x144` (which also sets
`+0x139`). A pending reset invalidates the camera's view index at `+0x1EC` via
[invalidateIndex](../src/auto/text_801E9C80_.c "[[invalidateIndex]]") and stops the shake easing below. [advanceRegionGroupCursor](../src/auto/text_80270AE8_.c "[[advanceRegionGroupCursor]]") runs every
frame before the reset checks.

When physics is not ready ([isPhysicsReady](../src/auto/text_80176460_.c "[[isPhysicsReady]]")), the shake amount `+0x13C` is driven toward
`min(1.0, SHAKE_GAIN(0.03) * subject[+0x25D4])`, eased by `SHAKE_EASE(0.05)` per frame, or snapped
to the target on a reset.

## Mode dispatch

After a gate call (`fn_8026A698(cam, camIndex)` returning 0), the mode at `+0x10` selects the
placement handler:

| mode | handler |
|------|---------|
| 0 | `fn_80273BD0` |
| 1 / 26-no-physics | `placeCameraMode2Thunk` |
| 2 / 26-physics | `placeCameraMode2` / `fn_80268358` (chosen by bit 8 of `getActivePhysicsCommandFlags()`) |
| 3 | `applyFlippedTransform` |
| 4–8, 23 | [setupCameraForMode](../src/auto/text_8026E870_.c "[[setupCameraForMode]]") (then [Camera\_updateReplaySpin](../src/auto/text_80265DD8_.c "[[Camera_updateReplaySpin]]") when `sSpinActive`) |
| 9 | `fn_802704E4` |
| 10, 16 | `placeCameraMode10And16` |
| 11 | `updateCameraFromRegionGroupThunk` |
| 12–15 | `fn_80273604(cam, slot 1..4)` |
| 17 | `fn_8026DAA8` (+ `useViewIndex`) |
| 18 | `placeCameraMode18` (+ `useViewIndex`) |
| 19 / 20 | copy a fixed transform: `lbl_80499920` / `sMode20Transform` into `+0x58`/`+0x7C` |
| 21 | `applyCameraViewMatrix` (zeroes `+0x120..0x128`, + `useViewIndex`) |
| 22 | `setCameraMode22Preset` |
| 24 | `fn_8027847C` |
| 25 | `applyCameraBlendTransform` (+ `useViewIndex`) |
| 27 | orbit camera: radius `ORBIT_A_RADIUS`(8), height `ORBIT_A_HEIGHT`(1.6), rate `ORBIT_SPIN_RATE`(0.9) |
| 28 | orbit camera: radius 20, height 300, rate 4 (the slope terms are multiplied by a zero mode value) |
| 29 / 31 | `setupCameraForMode(7, cam)` |
| 30 | orbit camera: radius `ORBIT_B_RADIUS`(9), height `ORBIT_B_HEIGHT`(2.6), rate 0.9 |
| 32 | `fn_80277A14(cam, camIndex)` |
| default | `Abend_Panic` |

Modes 17/18/21/25/11 set `useViewIndex`, which tells the caller to use the camera's own `+0x1EC`
view index instead of the subject's `+0x6C` short.

## Orbit cameras

Modes 27/28/30 call the orbit helper `fn_80275B9C` (src/auto/text_80273A88_): angle =
`fmod(spinRate * sCurrentGameTime, 2pi)` (stored at `+0x15C`), an XZ offset
`(cos·radius, 0, sin·radius)` plus a fixed Y lift is added to the working position, a ground probe
at `+0x1EC` may snap/blend the Y, `height` is added, and a look-at matrix is built from the
position toward `+0xE4`; the fov `+0xBC` is set to a fixed constant.

## Crowd-cheer volume ramp

After dispatch the camera captures a cscript keyframe ([captureCscriptKeyframe](../src/auto/text_8027820C_.c "[[captureCscriptKeyframe]]")), stores the
current mode as the previous mode (`+4 = +0x10`) and copies the fov `+0xBC` to `+0x194`.

For crowd-cheer modes ([isCrowdCheerCameraMode](../src/auto/text_80265DD8_.c "[[isCrowdCheerCameraMode]]")) with no pending reset, the frame computes:
a 0→1 ramp `clamp((now − cam[+0x1F0]) / CHEER_RAMP(0.25))`, a magnitude
`max(CHEER_RAMP, min(1, PSVECMag(subject+0x26b4) * CHEER_MAG_SCALE(0.0014) * CROWD_MAG_SCALE(0.65)))`
times that ramp, and a smoothstep-family fade curve (`3x² − 2x³` for x>0, mirrored below 0, with
x = `(0.5 − (now − +0x158)) / 0.5` saturated at ±1). If the magnitude exceeds both
`CHEER_VOL_MIN(0.04)` and `currentVolume * curve`, the volume `+0x154` is raised to the magnitude
and `+0x158` is stamped with `now` (the ramp-out clock). Otherwise both are zeroed.

See also [Camera shake and easing: the NoiseWalk ring and the SplineCursor](camera-shake-and-easing-the-noisewalk-ring-and-the-splinecur.md "[[page:camera-shake-and-easing-the-noisewalk-ring-and-the-splinecur]]") for the NoiseWalk
look shake and the fov spline cursor, and
[Camera mode pitch and scale tables (main/auto/text\_8026E870\_)](camera-mode-pitch-and-scale-tables-main-auto-text-8026e870.md "[[page:camera-mode-pitch-and-scale-tables-main-auto-text-8026e870]]") for the fixed pitch/scale
tables of modes 4–8/23.
