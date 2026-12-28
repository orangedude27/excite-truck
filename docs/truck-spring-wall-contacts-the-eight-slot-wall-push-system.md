# Truck spring-wall contacts: the eight-slot wall push system

When a truck (a car tagged 'PCAR' or 'ACAR') collides with a wall, the collision
reporter in `src/auto/text_80198F14.cpp` calls [checkTruckWallContact](../src/auto/text_801A520C_.c "[[checkTruckWallContact]]")(truck, wallKey).
Every car carries **eight spring-wall contact slots** starting at +0x2724, 0x24 bytes
apart (the `WallContact` struct in `src/auto/text_801A520C_.c`: wall normal, closing/
target speed, plane distance, contact timer, duration, and the wall id holding the slot).

## Claiming a slot

[checkTruckWallContact](../src/auto/text_801A520C_.c "[[checkTruckWallContact]]") scans the eight slots for the reported wall: a free slot, or
one the wall already holds, becomes the candidate; a slot held by *another* wall is
passed along as `heldContact`. It then calls [claimWallContact](../src/auto/text_801A520C_.c "[[claimWallContact]]"), which

- takes the wall plane's normal (the wall record at `wallKey`), **flipped** (via
  `sNegOneFloat`, -1.0) when it points against the held contact's normal, so two
  contacts on one car never push against each other;
- measures how far the car's contact point stood from the plane one frame ago
  (position + velocity * `sContactFrameLag`, -0.0166834) with [contactPlaneDistance](../src/auto/text_801A520C_.c "[[contactPlaneDistance]]");
- turns the closing speed (velocity dotted with the normal) into an impulse speed:
  clamped between `sClosingSpeedMin` (0.888889) and `sClosingSpeedMax` (17.7778),
  scaled by `sImpulseSpeedScale` (0.2), which is also the ease-in `duration`;
- restarts only the timer for a slot the same wall already owns.

If no slot is free it logs "springwall: Out of walls!" (`sSpringWallOutOfWallsMsg`),
then tells the truck's subobject at +0x270C (vtable slot 12) about the zero-vector
action 0x3EA.

## Pushing every frame

[truckUpdate](../src/auto/text_801A520C_.c "[[truckUpdate]]") runs [applyWallContactImpulse](../src/auto/text_801A520C_.c "[[applyWallContactImpulse]]") on **all eight slots** every frame
with a zero point velocity. A slot held by a wall (`wall != 0`) blends its ease-in
(`elapsed / duration`, clamped 0..1) between start and target speed, folds in a
restitution bounce (6.6666665) when the car still closes on the normal, scales the
impulse into a force (divided by the frame time `sOneFrameTime`, 0.0166834, times the
car mass at +0xD4), caps the vertical share (0.44444445 scaled by 0.1 when rising
fast), and sends it through `applyForceAtPoint` at the car centre — pushed ahead
along the car's direction when the pitch angle (+0x124) is past 15 degrees (sdata2
`lbl_80562404`/`408`/`40C` = 0.261799/2.0/-0.1) and the car is falling. The contact
timer advances by the frame time and the slot is freed (`wall = 0`) once `elapsed`
passes `duration + 0.2` while not engaged.

## Reset

[resetCarContactsAndHop](../src/auto/text_801A520C_.c "[[resetCarContactsAndHop]]") clears the wall id word (+0x20) of all eight slots
(+0x2744..+0x2840), releasing every held contact, and re-arms the hop state at
+0x2714.
