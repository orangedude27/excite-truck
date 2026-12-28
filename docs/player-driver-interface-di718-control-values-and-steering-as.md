# Player driver interface: Di718 control values and steering assist

# Player driver interface (Di718): control values and steering assist

The unit `main/auto/text_8017EB68_` keeps one **driver interface** per player
(`struct Di718` in `src/auto/text_8017EB68_.c`). Each interface converts the
player's input bindings into the physics control values every frame and exposes
them to the physics driver through its vtable.

## Layout (only the fields the code touches are named)

| offset | field | meaning |
|-------|-------|---------|
| +0x00 | `vtable` | base ctor [setDriverInterfaceBaseVtable](../src/auto/text_8017EB68_.c "[[setDriverInterfaceBaseVtable]]") stores the all-null base vtable `lbl_80331EFC`; the live vtable is `lbl_80331E78` |
| +0x04 | `index` | driver index |
| +0x08 | `axStackHead` | `__AXGetStackHead_80137CFC(index)` |
| +0x0C | `pad0C[8]` | control values, `enum DriverControl`: STEER, STEER2, BRAKE, BRAKE2, CLUTCH, THROTTLE, THROTTLE2, E_BRAKE |
| +0x2C | `level2C[9]` | response levels, `enum DriverLevel` (`steer_dead_spot`, `steer_overshoot`, `steer_speed`, …) |
| +0x50 | `pad50` | gear (−1 = reverse) and gear count |
| +0x58.. | flags | horn, shift, reverse, help, sound-driven, throttle edge, … |
| +0x60/+0x64 | `pad60`/`pad64` | steering-curve expansion, two passes |
| +0x6C | `slot[42]` | input bindings, `enum DriverBinding` |
| +0x340.. | options | `game_pad` ramp, `free_shift`, controller-status flags, digital throttle/braking |

[resetDriverBindings](../src/auto/text_8017EB68_.c "[[resetDriverBindings]]") fills the bindings and levels from the player's options;
[updateDriverControls](../src/auto/text_8017EB68_.c "[[updateDriverControls]]") (per-frame, also reached as `physDriverUpdate`) turns
each bound slot into a control value with analog rates, dead-zones and digital
presses.

## The steer2 assist axis

`CTRL_STEER2` (+0x10) is a second steering axis driven only by the
`steer2_left`/`steer2_right` buttons: it always decays toward zero at a rate
scaled by `LEVEL_STEER_SPEED`, the buttons push it back, and it is clamped to
[−1, 1] (block inside `updateDriverControls`).

[isSteeringActive](../src/auto/text_8017EB68_.c "[[isSteeringActive]]") reports whether a real steering binding is in use: the
`game_pad` ramp option (`flag340` at +0x340) is set, or either steering binding
(`slot[0]` at +0x6C, `slot[1]` at +0x7C) is a supported control type.

## Steering value for physics

[getDriverSteeringValue](../src/auto/text_8017EB68_.c "[[getDriverSteeringValue]]") (vtable slot f1, `lbl_80331E78`+0xC) is what the
physics driver reads as the steering value:

- if `isSteeringActive()` (vtable slot f21, +0x5C) is true → return the raw
  `CTRL_STEER`;
- otherwise blend: `shaped = max(steer, 1.0)`, `lower = min(steer, -1.0)`,
  `shaped = min(shaped, steer + steer2)`, `shaped = max(shaped, lower)` — the
  steer2 axis can only push the value up to 1.0 (and, past steer = 1.0, pull it
  down), never below the floor.

The same vtable also exposes the small accessors next to it (`getDriverStatSum`,
`driverStatToUnitFactor`, `getHornFlag`, `getDriverCameraLookAxis`, …), so the
physics side reads driver state without knowing the struct layout.
