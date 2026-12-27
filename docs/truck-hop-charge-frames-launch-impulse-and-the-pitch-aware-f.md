# Truck hop: charge frames, launch impulse and the pitch-aware force kick

The truck's hop (jump) is a small state machine run once per frame from [truckUpdate](../src/auto/text_801A520C_.c "[[truckUpdate]]"):
when the truck's +0x2710 flag and the global `lbl_8055A518` gate are set, the hop state
object at `car + 0x2714` is handed to [updateTruckHop](../src/auto/text_801A520C_.c "[[updateTruckHop]]") together with a reference speed
read from the truck record's info (+0x20 float).

**Hop state layout** (`car + 0x2714`):

| offset | field |
|---|---|
| +0x0 | request flag (1 = a hop is wanted) |
| +0x4 | upward launch impulse (set at launch, cleared on re-arm) |
| +0x8 | game time of the last launch (`sCurrentGameTime` stamp) |
| +0xC | charge frames counted so far |

**Charging** ([updateTruckHop](../src/auto/text_801A520C_.c "[[updateTruckHop]]")): while a request is up, a hop only charges when the
truck is grounded (body +0x23CC/+0x2440 "in air" flags clear, +0x24B4/+0x2528 "on wheels"
flags set), its speed at +0x25D4 is above `sHopMinSpeedRatio` (0.6) of the reference speed,
and its vertical speed at +0x11C is small and positive (`> sZeroValue` and
`< sHalfValue * bodySpeed`) — i.e. not already hopping or landing. Each charging frame
increments +0xC; on the fifth frame the launch fires: the time at +0x8 is stamped, the
impulse at +0x4 becomes `9.81f * clamp(1 - speedRatio, 0, 1) * body+0xD4` (a slow truck
gets the full kick), the request is cleared, and `applyHopForce` fires for the remaining
charge frames. If charging stops early, +0xC is reset.

**Kick application** ([applyHopForce](../src/auto/text_801A520C_.c "[[applyHopForce]]")): adds a world-+Y force of `hopState+0x4` through
`applyForceAtPoint`. When the body's pitch angle (+0x124) is past 15 degrees, the force
point is pushed ahead along the body's velocity (+0x54) by `max(0, 2*(-0.1 - velocity.y))`
— never backwards — so a kick lands further ahead the faster the vehicle is falling, and
pitches it instead of only lifting it.

**Re-arm**: with no request, `applyHopForce` fires every frame, and once the drive state
(body +0x2620) is positive and more than one second (`sOneValue`) has passed since the
last launch (+0x8), the request (+0), charge frames (+0xC), launch time (+0x8) and
impulse (+0x4) are all zeroed/1 so a new hop can charge.
