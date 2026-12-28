# Spring-wall contacts (truck wall-bounce impulses)

Every car object carries **eight spring-wall contact slots** starting at `+0x2724`, 0x24 bytes apart (each slot: wall normal, start/target speed, plane distance, elapsed time, duration, and the `wall` key holding the slot, 0 when free). This is the system that bounces the player's truck off stage walls.

## Claiming a slot

When a wall collision is reported, [checkTruckWallContact](../src/auto/text_801A520C_.c "[[checkTruckWallContact]]") scans the eight slots:

- a slot that is **free** (`wall == 0`) or already held by the **same wall** becomes the candidate;
- any slot held by **another wall** is remembered as the *held contact* and passed along, so the new contact's normal can be flipped away from it (two contacts on one car must not push against each other);
- if no slot is available it logs `"springwall: Out of walls!"`.

It then tells the truck subobject at `+0x270C` (vtable slot 12) about the zero-vector action `0x3EA`.

[claimWallContact](../src/auto/text_801A520C_.c "[[claimWallContact]]") fills the chosen slot: it copies the wall plane's normal (flipped via `PSVECDotProduct` with the held contact's normal when they oppose), records how far the car's contact point stood from the wall plane one frame ago ([contactPlaneDistance](../src/auto/text_801A520C_.c "[[contactPlaneDistance]]") with the position lagged back by `sContactFrameLag`), and turns the speed the car is closing on the normal into an impulse speed clamped between `sClosingSpeedMin` and `sClosingSpeedMax`, scaled by `sImpulseSpeedScale` (0.2, also the ease-in duration). A slot the same wall already owns only gets its timer restarted.

## Per-frame impulse

[truckUpdate](../src/auto/text_801A520C_.c "[[truckUpdate]]") runs [applyWallContactImpulse](../src/auto/text_801A520C_.c "[[applyWallContactImpulse]]") on all eight slots every frame. Each engaged slot eases the push speed from `startSpeed` toward `targetSpeed` over `duration` (`blend = elapsed / duration`), builds a separation/restitution impulse along the stored normal, converts it to a force and sends it through `applyForceAtPoint` at the car's position (offset along its flat direction when the push is large), and advances `elapsed`. Once `elapsed > 0.2 + duration` and the ease-in is finished, the slot is released (`wall = 0`).

## Reset

[resetCarContactsAndHop](../src/auto/text_801A520C_.c "[[resetCarContactsAndHop]]") releases all contacts by clearing each slot's `wall` field (`+0x2744` stepping 0x24) when the car is reset to its saved pose.
