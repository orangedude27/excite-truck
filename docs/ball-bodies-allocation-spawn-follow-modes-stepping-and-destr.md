# Ball bodies: allocation, spawn, follow modes, stepping and destruction

# Ball bodies

A "ball body" is a small rigid-body ball that follows a scene object (an AI
truck, a vehicle). It is the physics side of the ball mechanic: gameplay code
spawns, resets and destroys it through the entry points below, and one function
steps it every frame.

## The object

The body is a 0x230-byte object whose primary vtable is `sBallBodyVtable` and
whose secondary vtable pointer (the multiple-inheritance sub-object) lives at
`+0x1EC`. The layout used in this unit is declared as `BallBody` in
`src/auto/text_8017D378_.c`: rotation matrix at `+0x3C..+0x5F`, position at
`+0x60`, ground id at `+0x6C`, velocity at `+0x118`, state bytes at `+0x1E8..`,
the follow target and decision timer at `+0x1F0..`, three owned sound emitter
handles at `+0x218..+0x220` and three spawn floats at `+0x224`.

## Lifecycle

[createBallBody](../src/auto/text_8017D378_.c "[[createBallBody]]") allocates the 0x230 bytes with `operatorNew` against the pool
descriptor `lbl_8055A310`, runs the base phob constructor and installs
`sBallBodyVtable` plus its `+0x54` secondary vtable at `+0x1EC`.

[setupBallBody](../src/auto/text_8017D378_.c "[[setupBallBody]]") gives the fresh body its target and equipment: it copies the
follow target id from the spawn params, asks [getTargetSpawnPosition](../src/auto/text_8017D378_.c "[[getTargetSpawnPosition]]") for that
target's spawn point and places the body there, builds a `'SPHR'` sphere child
shape whose sizes are the params' radii converted to metres (the `0.0254`
factors; the `4.45` factor is most likely a pound-to-kilogram conversion — a
guess), appends the shape to the body, registers the body in the object registry
with [addEntry](../src/auto/text_801D0B34_.c "[[addEntry]]"), sets `enabled` from the params, copies three floats to
`+0x224`, and creates the three owned 3D sound emitters with [createSound3D](../src/auto/text_802062E8.cpp "[[createSound3D]]")
(looping, ids 5, 8 and 5, fed the body's velocity and position copies).

[resetBallBody](../src/auto/text_8017D378_.c "[[resetBallBody]]") (a slot of `sBallBodyVtable`) drops the body's contacts, snaps
it back to its target's spawn point, clears `moved`, `placed` and
`needsReposition`, and — when the option flags enable simulation — restarts the
follow-mode decision 1.5 s into the future.

[destroyBallBody](../src/auto/text_8017D378_.c "[[destroyBallBody]]") is the scalar deleting destructor: it restores both vtables,
removes the registry entry, releases the three sounds (each through its vtable
slot 2 with flag 1), runs the base destructor and frees the storage when
`deleteFlags > 0`.

## One frame: stepBallBody

[stepBallBody](../src/auto/text_8017D378_.c "[[stepBallBody]]") is the frame step. In order:

1. if the body asked to be repositioned, it is snapped back to the target's
   spawn point and the flag is cleared;
2. the follow mode is decided once per `decideTime`: [getRegisteredObject](../src/auto/text_80177814_.c "[[getRegisteredObject]]")
   gives the target's scene object, whose four-character tag at `+0x10` is
   compared with `'ACAR'` (a truck), making the body mode 1 or mode 2;
3. the global `s_optionFlags` decide whether the ball is simulated (bit 0
   together with bit 3 or bit 7 of the byte). While it is not, the body is glued
   to the target's spawn point and its velocity is zeroed;
4. the first time the body may be simulated it is "placed": it asks
   [getDeitySlot](../src/auto/text_801B06D8_.c "[[getDeitySlot]]") for the target's vehicle state and, if the target is still in
   play (`state+0x24 == 0`), picks a random spot beside the target, builds an
   upright identity transform there lifted by the body's float height, and hands
   the result to the body-move routine [fn\_8017DEE0](../src/auto/text_8017D378_.c "[[fn_8017DEE0]]") with a ground id and three
   zero attenuation values;
5. the ground under the body is probed ([probeGroundSurface](../src/auto/text_801E9C80_.c "[[probeGroundSurface]]")); with no ground
   the body asks for a reposition;
6. finally the rigid-body integration step [fn\_8017B81C](../src/auto/text_8017B0B0_.c "[[fn_8017B81C]]") runs.

## Getting hit

When something hits the body the collision code calls
[handleBallBodyImpact](../src/auto/text_8017D378_.c "[[handleBallBodyImpact]]"), which records the body's position and velocity in an
EFX event, fires a radial blast at the body position (see
[Radial blast impulses: the phob grid, blast falloff and external impulse entries](radial-blast-impulses-the-phob-grid-blast-falloff-and-extern.md "[[page:radial-blast-impulses-the-phob-grid-blast-falloff-and-extern]]")), then
detaches the body — clearing `enabled` and setting `needsReposition` — and
forwards the impact to the base handler.
