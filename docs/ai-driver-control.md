# AI driver control

# AI driver control

Excite Truck's computer racers are **AI drivers**: per-car controller records (the layout is
spelled out inside [updateAIDriverTarget](../src/auto/text_8019309C_.c "[[updateAIDriverTarget]]")) that steer the same trucks the player drives.
The driver code lives mainly in `src/auto/text_8019309C_.c`.

## Per-frame flow

- [updateActiveAIDriver](../src/auto/text_8019309C_.c "[[updateActiveAIDriver]]") is one tick of an active driver: it accumulates `speed * dt` into a
  global distance accumulator, marks the driver's row active in the proximity ("proxer") table,
  damps the steer-rate field (+0x248) by the fixed traction factor `sSteerRateDecay` (~0.9409)
  via [decaySteerRate](../src/auto/text_8019309C_.c "[[decaySteerRate]]"), then runs the driver state and impact-timer updates.
- [updateAIDriverTarget](../src/auto/text_8019309C_.c "[[updateAIDriverTarget]]") produces the target point: it blends the racing-line values stored at
  +0x24 of two path cursors (`cursorA`/`cursorB`, linked through +0x14) weighted by each
  cursor's progress scale and the time difference (blend threshold 1.5 s). In mode 1 the result
  goes through [computeAIDriverControls](../src/auto/text_8019309C_.c "[[computeAIDriverControls]]"); otherwise the target point is used directly, and
  during the ramp-up window after a (re)start it is lerped (t² ease) from a copy offset by the
  actor's scaled local translation. Then come the easing, steering and output passes, and flag
  0x50 is set when the automation entry says so.
- [computeAIDriverControls](../src/auto/text_8019309C_.c "[[computeAIDriverControls]]") adds the rubber-band layer on top of the base path-following
  output: a global AI rate scale (further eased toward the race-end value while the end-of-race
  physics command flag 0x400 is set), plus either a rival truck's contribution (dot product of
  the truck axis with the offset to a rival found in the rank-sorted "deity slot" table, via
  [dotAxisWithPointOffset](../src/auto/text_8019309C_.c "[[dotAxisWithPointOffset]]")) or a quaternion-alignment boost when a leader quaternion is
  present. It interpolates a frame index, dispatches to the truck's controller callback and
  raises the drive flags (always 0x826; +0x10 when the truck's +0x2610 flag is clear).
- Steering direction: [updateDriverSteeringDirection](../src/auto/text_8019309C_.c "[[updateDriverSteeringDirection]]") transforms the target into the truck's
  local frame and normalizes the XY vector to unit length (denominator clamped by
  `lbl_80562148`), storing the result at vec40/vec44.

## Pedal mapping

[computeAiThrottleBrake](../src/auto/text_8019309C_.c "[[computeAiThrottleBrake]]") maps the AI's inputs (accel pedal, speed·direction dot product,
brake pedal) to throttle, brake and gear direction:

- |accel| < 0.1 → coast: brake 1.0, throttle 0.0, direction 0.
- Otherwise, if the speed dot product is small (|speedDot| < 0.444) or agrees in sign with the
  ratio, it drives: throttle = |ratio| / 4.905, brake 0.
- If the signs disagree (driving into the direction of travel), it brakes instead:
  brake = |ratio| / 11.772, throttle 0.
- Gear direction is +1 or -1 by the sign of accel.

Here `ratio = (accel - speedDot + 1.33333) / brakeIn`.

## Stuck state

When the truck is nearly stopped (speed at +0x270 below `lbl_805621BC`) while the impact
timer at +0x2A0 has grown past `lbl_80562210`, [updateDriverImpactTimer](../src/auto/text_8019309C_.c "[[updateDriverImpactTimer]]") moves the driver
into drive state 1 at +0x210 (saving the adjustment accumulator +0x26C into +0x218).
[updateStuckDriverState](../src/auto/text_8019309C_.c "[[updateStuckDriverState]]") then ticks that state via [dispatchAIDriverState](../src/auto/text_8019309C_.c "[[dispatchAIDriverState]]"):

- It buckets the gap between +0x26C and the saved +0x218 against the two-float table
  `sStuckPhaseLimits` {0.1, 1.0}: phase 0, 1 or 2. If either context flag (truck+0x23AC at
  +0x17C / +0x108) is clear, the tick does nothing.
- Phase 0 pushes the truck along its +0x88 axis by `sStuckPushForce` (-44500) at the point
  truck+0x94 (via [applyForceAtPoint](../src/auto/text_8017B0B0_.c "[[applyForceAtPoint]]")) and then falls through to the recovery controls.
- The recovery controls ([setCarGearDir](../src/auto/text_8018185C_.c "[[setCarGearDir]]") reverse, [setTruckSteerValue](../src/auto/text_8018185C_.c "[[setTruckSteerValue]]") from the negated x
  of vec40 clamped to -1..1, brake released, +0x25E8 = 1) run in phases 0 and 1; while the
  speed is below 4.44444 they also set +0x25E0 = 1, drop +0x25E8 to 0 and push with
  `sStalledPushForce` (-31150).
- Phase 2 is the transition: the drive state at +0x210 takes the pending state at +0x214 and
  +0x214 is re-armed to 2.

## Lifecycle

- [resetAndPlaceAIDriver](../src/auto/text_8019309C_.c "[[resetAndPlaceAIDriver]]") (via the per-entry [restartAiDriverCallback](../src/auto/text_8019309C_.c "[[restartAiDriverCallback]]")): reset the state
  machine, clear the active flag (+0x250), copy the follow rate from the truck context (+0x25D4)
  to +0x270, mark the AI tuning blend as starting now, place the driver on its path, restart the
  AI parameter blend, then clear +0x14 and zero the speed.
- [deactivateAIDriver](../src/auto/text_8019309C_.c "[[deactivateAIDriver]]"): full brake, zero steering and steer value, clear state flag +0x260D,
  and deactivate the driver's proximity-table row.
- [applyAIDriverOrbitScaling](../src/auto/text_8019309C_.c "[[applyAIDriverOrbitScaling]]") scales the driver's speed scalar (+0x28) by the per-car factor
  from [computeVehicleFactor](../src/auto/text_80165970_.c "[[computeVehicleFactor]]") (1.0 while the automation system is off) and, once 4 s past the
  mode intro, forces the drive word at +0x2D0 to 0x1150.

## Guesses

- The "deity slot" table is the rank-sorted car table ([anyPlayerCarFromRank](../src/auto/text_8019309C_.c "[[anyPlayerCarFromRank]]") scans it by
  rank); "proxer" rows are a proximity/nearby-object table. Both names come from surrounding
  code, not from the game.
- Individual drive-flag bits (0x826, 0x10, 0x1150) are not decoded here.
- The truck's +0x88 vector is used against contact normals in [handleTruckCollision](../src/auto/text_8019309C_.c "[[handleTruckCollision]]") and as
  the push axis in [updateStuckDriverState](../src/auto/text_8019309C_.c "[[updateStuckDriverState]]"); it is likely an up-axis, and the exact meaning
  of the two context flags at truck+0x23AC +0x17C/+0x108 is not decoded.
