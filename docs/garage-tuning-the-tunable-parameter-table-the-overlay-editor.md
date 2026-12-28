# Garage tuning: the tunable-parameter table, the overlay editor and applying a tune

The garage screen lets the player tune 19 physics parameters of the selected truck. The system spans two units: the garage overlay and its input/draw loop in `main/auto/text_801DDE78_`, and the parameter list plus the "apply the tune" path in the car-physics unit `main/auto/text_8018185C_`.

## The tunable-parameter block

A vehicle record's tunable physics parameters live at `car + 0x32C .. +0x440` (`TUNE_BLOCK_OFFSET 0x32C`, reached by [getActiveVehicle](../src/auto/text_801DDE78_.c "[[getActiveVehicle]]") / `getActiveTuneBlock`). The active vehicle is the `gCarTable` entry picked by the vehicle-slot index for slot 0.

[CarPhysics\_registerTunables](../src/auto/text_8018185C_.c "[[CarPhysics_registerTunables]]") offers each parameter to a collector, recording the live float's address with its display name, unit and the slider's min/max/step. The collected rows are 28-byte `TunableParam` records (name, unit, value pointer, default value, min, max, step) gathered in `sTunableParamTable` by [addTunableParamRecord](../src/auto/text_801DDE78_.c "[[addTunableParamRecord]]"):

| parameter | field | unit | min | max | step |
|---|---|---|---|---|---|
| Mass | +0x00 | kg | 100 | 5000 | 50 |
| Pitch Moment | +0x04 | kg m2 | 100 | 50000 | 50 |
| Yaw Moment | +0x08 | kg m2 | 100 | 50000 | 50 |
| Roll Moment | +0x0C | kg m2 | 100 | 50000 | 50 |
| Front Track | +0x10 | m | 0.1 | 5 | 0.01 |
| Rear Track | +0x14 | m | 0.1 | 5 | 0.01 |
| Wheelbase | +0x18 | m | 0.1 | 5 | 0.01 |
| CG Height | +0x20 | m | -1 | 1 | 0.01 |
| Final Drive | +0x30 | — | 0.5 | 6 | 0.05 |
| Front Height | +0x80 | m | 0 | 1 | 0.01 |
| Front Springs | +0x84 | N/m | 1000 | 50000 | 500 |
| Front Damping | +0x8C | N-s/m | 500 | 10000 | 50 |
| Rear Height | +0xC8 | m | 0 | 1 | 0.01 |
| Rear Springs | +0xCC | N/m | 1000 | 50000 | 500 |
| Rear Damping | +0xD4 | N-s/m | 500 | 10000 | 50 |
| Tire Grip | +0x110 | G | 0.1 | 3 | 0.1 |
| Tire Slip | +0x114 | — | 0.1 | 6 | 0.1 |
| Engine Power | car+0x2DC | — | 0.1 | 3 | 0.05 |
| Speed Limiter | car+0x5A8 | m/s | 10 | 200 | 1 |

## Rebuild and snapping ([fn\_801DDF0C](../src/auto/text_801DDE78_.c "[[fn_801DDF0C]]"))

`fn_801DDF0C` runs at the top of both the draw and the input handler. When the selected vehicle changed (the recorded entry-set pointer differs from the active vehicle id) it clears the table, re-collects it through `CarPhysics_registerTunables`, then snaps every live value onto a multiple of its step: `x = value/step` is rounded to nearest (threshold/offset constants at `lbl_80562BC4`/`lbl_80562BC0`) and written back; the record's default is refreshed to the snapped value.

## Editing ([handleGarageTuningInput](../src/auto/text_801DDE78_.c "[[handleGarageTuningInput]]"))

The four arrow keys drive the list (row -1 is the header row): up/down move the selection, left/right step the selected value by its step, clamped to min/max. After a value edit, [syncSuspensionTuning](../src/auto/text_801DDE78_.c "[[syncSuspensionTuning]]") copies the edited suspension floats of the tune block forward by 0x24 — front block +0x80..+0xA0 to +0xA4..+0xC4, rear block +0xC8..+0xE8 to +0xEC..+0x10C — so the *applied* suspension values the physics reads sit 0x24 past the edited ones, and [applyVehicleTuning](../src/auto/text_8018185C_.c "[[applyVehicleTuning]]") then re-applies the tune. The reset key (0x58) on the header row restores every parameter's default and re-applies. Any handled key stamps `lastEditMs` (KERNEL_GetTimeMs), which drives the draw fade.

## Drawing ([fn\_801DE154](../src/auto/text_801DDE78_.c "[[fn_801DE154]]"))

The draw function loads the overlay layout created by [initGarageOverlay](../src/auto/text_801DDE78_.c "[[initGarageOverlay]]") from "garage.val", queries three layout rows (base position, highlight color, end position) and walks the parameter table writing one line per row: the parameter name, then unit, value and a marker string that is "default" when the value equals the default, otherwise an up/down arrow by sign. The selected row uses the highlight color. 5000 ms (0x1388) after the last edit the text fades out: the alpha term `(elapsed - 5000) * 0xC0 / 1000` is clamped to 0xC0 and subtracted from the color's alpha byte.

## Applying a tune ([applyVehicleTuning](../src/auto/text_8018185C_.c "[[applyVehicleTuning]]"))

`applyVehicleTuning(car)` (car-physics unit) reloads the car's saved state first when the un-impair flag at +0x328 is set (state copy-out, pose restore, and on some drivers a reset to default appearance), copies the pose floats +0x458..+0x460 to +0x30..+0x38, scales the tuning floats (+0x32C..+0x338) by their divisors into the suspension/drivetrain call, stores the mass (+0x32C) at +0xD4 and its reciprocal 1/mass at +0xE4, then refreshes the vehicle mass records, the car-entry record (`fillCarEntry`) and the engine-sound state (`initCarEngineSound`) for that car's slot.

Lifecycle: `initGarageOverlay` creates the overlay and stamps the time; `stampGarageLastEditTime` re-stamps; `destroyGarageOverlay` destroys the layout. The overlay is opened from the game-loop/menu unit (`initGarageOverlay` is called in `main/auto/text_80177814_`).
