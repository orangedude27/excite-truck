# Obstacle activation and event dispatch

Obstacles are scene objects with a small state block used by the collision/event system:
an active flag at **+0x220**, an activation timestamp at **+0x21C**, a group-propagation
flag at **+0x223**, a next-peer pointer at **+0x224** (circular ring), a force factor at
**+0xD4**, a world position at **+0x60**, a notifier sub-object at **+0x23C** and a
notifier interface at **+0x240**.

## Activation

[activateObstacle](../src/auto/text_801A9660_.c "[[activateObstacle]]") sets the active flag (+0x220 = 1) and seeds +0x21C from the global
game time `sCurrentGameTime`.

[activateObstacleWithEvent](../src/auto/text_801A9660_.c "[[activateObstacleWithEvent]]") activates an obstacle and can propagate the event through
its group ring: if a next peer exists (+0x224), propagation is enabled (+0x223 != 0) and
the frame counter is past 1, it walks the ring clearing each peer's +0x223 flag and
invoking the event sink's virtual `f0` handler on every peer, clears the obstacle's own
+0x223, then calls [activateObstacle](../src/auto/text_801A9660_.c "[[activateObstacle]]"). [setObstacleActive](../src/auto/text_801A9660_.c "[[setObstacleActive]]") uses it to dispatch the
default obstacle event table (lbl_80335940) when enabling, or simply clears +0x220 when
disabling.

## Hit events

[postObstacleHitEvent](../src/auto/text_801A9660_.c "[[postObstacleHitEvent]]") is a notifier callback: it scales the hit velocity by the
obstacle's +0xD4 force factor divided by one frame time (0.016683381 s), adds the +0x60
world position to the contact offset, and posts obstacle event code 100 through vtable
slot 0x48.

Slot 0x48 is [dispatchObstacleEventForVehicle](../src/auto/text_801A9660_.c "[[dispatchObstacleEventForVehicle]]") (also called directly by
[postObstacleEventForVehicle](../src/auto/text_801A9660_.c "[[postObstacleEventForVehicle]]")): when the event code is a hit code (>= 100) and the
obstacle is currently inactive, it squares the +0xD4 force factor scaled by the constant
1.77778 to get an activation threshold; if the hit velocity's squared magnitude
(`PSVECDotProduct`) exceeds it, it builds a stack `ImpactEvent` (vtable
`sImpactEventVtable` at 0x803357F0, whose handler is fn_801AD5F4; fields: velocity[3],
contact[3], event code, vehicle) and activates the obstacle with it through
[activateObstacleWithEvent](../src/auto/text_801A9660_.c "[[activateObstacleWithEvent]]"). It then always applies the force at the contact point via
`applyForceAtPointWrapper`.

[postObstacleEventForVehicle](../src/auto/text_801A9660_.c "[[postObstacleEventForVehicle]]") additionally checks the caller's scene-object fourcc tag
at +0x10: for the four soevent vehicle tags it notifies slot 2 of the second dispatch
list ([notifySoeventListenersList2](../src/auto/text_801D0590_.c "[[notifySoeventListenersList2]]")) with the obstacle's +0x23C sub-object and the
vehicle's record index at +0x1EC.
