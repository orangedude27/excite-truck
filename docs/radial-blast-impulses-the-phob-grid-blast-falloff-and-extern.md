# Radial blast impulses: the phob grid, blast falloff and external impulse entries

# Radial blast impulses

A "blast" in this game is not a special physics feature: it is a loop over the
nearby physics objects ("phobs") that calls the normal external-impulse entry
point once per object, with a direction that points away from the blast origin
and a magnitude that falls off with distance.

## Finding the objects

[gatherPhobLists](../src/auto/text_801B5F40_.c "[[gatherPhobLists]]") maps the world XZ plane to a 100x100 grid of 20-unit cells
and returns in its output array the 1, 2 or 4 grid-cell list heads touched by a
9.6-unit box around the query point, followed by the "big phob" list of objects
too large to live in a cell. It also writes the number of lists through its
count pointer. Callers use this for both collision queries and blasts.

## Applying the blast

[applyRadialBlastAtPoint](../src/auto/text_8017D378_.c "[[applyRadialBlastAtPoint]]") is the blast kernel:

- it asks [gatherPhobLists](../src/auto/text_801B5F40_.c "[[gatherPhobLists]]") for the lists around the origin and walks every
  object in each list through its `next` pointer (`node[1]`);
- an object only takes part if its virtual test at the end of the phob vtable
  accepts the blast (the same fake-vtable trick used elsewhere: the struct is
  declared with stub virtuals `a0()..a13()` and then the real test);
- the object's position is at `+0x60..+0x68`; the squared distance to the
  origin comes from `PSVECDotProduct(diff, diff)`, and an object is skipped
  outside `radius^2` or closer than `floatMinDistSq` (`0.0001`);
- the falloff is `1 - sqrt(distSq)/radius`, i.e. linear in distance, except for
  the object whose index equals the `sourceObject` argument (the body that
  caused the blast), which always uses falloff 1;
- the direction (`diff`) is normalized, then `.y` is reduced by
  `floatBlastDownBias` (`0.15`) so blasts also push objects down/outward;
- the contact point is the object position plus the normalized direction, then
  jittered twice: once by the object's `+0x3c..+0x44` extent and once by its
  `+0x54..+0x5c` extent, each time by a random value in
  `[floatJitterMin, floatJitterMax)` = `[-0.2, 0.2)` from
  [randFloatInRange](../src/auto/text_80129C24_.c "[[randFloatInRange]]") slot 3. The jitter is what makes the object spin.

The impulse vector handed to [applyExternalImpulse](../src/auto/text_8017B0B0_.c "[[applyExternalImpulse]]") is
`direction * (-falloff * strength)`; the magnitude argument is 1.0 because the
scaling is already in the vector, the tag is `1001`, and the owner is
[getRegisteredObject](../src/auto/text_80177814_.c "[[getRegisteredObject]]")`(ownerIndex)` — the vehicle/actor the body belongs to,
or NULL.

## Where it comes from

[handleBallBodyImpact](../src/auto/text_8017D378_.c "[[handleBallBodyImpact]]") is the caller: when the ball body is placed and enabled
(and the option flags allow it for impact types below 100), it records the
body's position and velocity in an EFX event (`appendObjectEventRecord(8, ...)`),
fires `applyRadialBlastAtPoint(bodyPosition, sourceId, 5.0, 17500.0, body->0x1F8)`
through the tuning constants `floatBlastRadius` / `floatBlastStrength`, then
kicks the attached effect objects and detaches the body for repositioning.

## The impulse entry

[applyExternalImpulse](../src/auto/text_8017B0B0_.c "[[applyExternalImpulse]]") does not integrate anything itself: it appends an
entry to the body's external-impulse table (at most 16 entries, taken from the
global pool) holding source id, merge key, the direction scaled by the
magnitude, the contact point, tag and owner, and then applies the impulse to
the body state. The per-frame flow simulation merges entries by merge key and
consumes them, which is why a blast that hits the same body several times in one
frame stays stable.
