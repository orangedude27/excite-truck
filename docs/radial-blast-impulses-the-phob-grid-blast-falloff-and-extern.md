# Radial blast impulses: the phob grid, blast falloff and external impulse entries

# Radial blast impulses

A "blast" is not a special physics feature here: it is a loop over the nearby
physics objects ("phobs") that calls the normal external-impulse entry point
once per object, with a direction pointing away from the blast origin and a
magnitude that falls off with distance.

## Finding the objects

[gatherPhobLists](../src/auto/text_801B5F40_.c "[[gatherPhobLists]]") maps the world XZ plane to a 100x100 grid of 20-unit cells
and returns in its output array the 1, 2 or 4 grid-cell list heads touched by a
9.6-unit box around the query point, followed by the "big phob" list of objects
too large to live in a cell; it also writes the number of lists through its
count pointer. Collision queries and blasts both use it.

## Applying the blast

[applyRadialBlastAtPoint](../src/auto/text_8017D378_.c "[[applyRadialBlastAtPoint]]") is the blast kernel:

- it asks [gatherPhobLists](../src/auto/text_801B5F40_.c "[[gatherPhobLists]]") for the lists around the origin and walks each
  list through the object's `next` pointer (`node[1]`);
- an object takes part only if the virtual test at the end of the phob vtable
  accepts the blast (fake-vtable trick: stub virtuals `a0()..a13()`, then the
  real test, which reads as `PhysObject::isBlastable`);
- the body transform is a phob prefix (`Phob` in
  `src/auto/text_8017D378_.c`): a body-to-world rotation matrix at `+0x3C`
  (row 0 = right, row 1 = forward, row 2 = up) and the position at
  `+0x60..+0x68`. The squared distance to the origin comes from
  `PSVECDotProduct(diff, diff)`, where `diff = origin - position`; an object is
  skipped outside `radius^2` or closer than `floatMinDistSq` (`0.0001`);
- falloff is `1 - sqrt(distSq)/radius`, linear in distance, except for the
  object whose pointer value equals the caller's `sourceObject` argument (the
  body that caused the blast), which always gets falloff 1;
- the direction (`diff`, normalized) has its `.y` reduced by
  `floatBlastDownBias` (`0.15`) so the blast also drives objects down/outward;
- the contact point starts as `position + direction`, then is jittered twice:
  once along the body's right axis (`rotation[0..2]`, `+0x3C`) and once along
  its up axis (`rotation[6..8]`, `+0x54`), each time by a random value in
  `[floatJitterMin, floatJitterMax)` = `[-0.2, 0.2)` from [randFloatInRange](../src/auto/text_80129C24_.c "[[randFloatInRange]]")
  slot 3. Because those rows are the body's own axes, the offset contact point
  gives the impulse a torque, which is what makes the object spin.

The vector handed to [applyExternalImpulse](../src/auto/text_8017B0B0_.c "[[applyExternalImpulse]]") is
`direction * (-falloff * strength)`; the magnitude argument is 1.0 because the
scaling is already in the vector, the tag is `1001`, and the owner argument is
[getRegisteredObject](../src/auto/text_80177814_.c "[[getRegisteredObject]]")`(ownerIndex)` — the vehicle/actor the body belongs to,
or NULL.

## Where it comes from

[handleBallBodyImpact](../src/auto/text_8017D378_.c "[[handleBallBodyImpact]]") is the caller: when the ball body is placed and enabled
(and the option flags allow it for impact types below 100) it records the body's
position and velocity in an EFX event (`appendObjectEventRecord(8, ...)`), then
fires `applyRadialBlastAtPoint(bodyPosition, sourceId, 5.0, 17500.0,
body->0x1F8)` through the tuning constants `floatBlastRadius` /
`floatBlastStrength`, kicks the attached effect objects and detaches the body
for repositioning.

## The impulse entry

[applyExternalImpulse](../src/auto/text_8017B0B0_.c "[[applyExternalImpulse]]") integrates nothing itself: it appends an entry to the
body's external-impulse table (at most 16 entries, taken from the global pool)
holding source id, merge key, the direction scaled by the magnitude, the contact
point, tag and owner, and then applies the impulse to the body state. The
per-frame flow simulation merges entries by merge key and consumes them, which
is why a blast that hits the same body several times in one frame stays stable.
