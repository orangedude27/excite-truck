# Shape contact probes and the push-out solver

# Shape contact probes and the push-out solver

The narrow phase of the collision system: how a collision shape node tests a point
against the world and pushes objects apart. Everything here lives in the auto unit
`text_80198F14.cpp`.

## The collision shape node

Shape nodes (the `SPHR`, `BOX `, `TUBE`, `FLSR`, `GRUP` objects built by the shape
creation code, see [Collision shape creation (RING, TUBE, SPHR, BOX, polyvol)](collision-shape-creation-ring-tube-sphr-box-polyvol.md "[[page:collision-shape-creation-ring-tube-sphr-box-polyvol]]")) share
a layout used across the contact code:

- `+0x04` — pointer to the attached physics body (checked for non-null to decide who
  gets pushed)
- `+0x0C` — the shape's transform matrix (axis rows at `+0x18`, translation at `+0x24`)
- `+0x18` — the 4-char shape type tag
- `+0x24` — collision radius / probe range (influence passes rewrite it)
- `+0x28` — capsule half-extent along the axis
- `+0x34` — cached world position; `+0x40` — a result vector
- `+0x54`/`+0x58` — min/max influence radius
- `+0x4C` — active-contact flag cleared by [resetShapeContactCache](../src/auto/text_80198F14.cpp "[[resetShapeContactCache]]")

[dispatchCollisionByShapeType](../src/auto/text_80198F14.cpp "[[dispatchCollisionByShapeType]]") dispatches on the tag at `+0x18`: `RAGD`/`POLY`/`RING`
are no-ops, `FLSR` aims a radius then tests, `SPHR` runs [testShapeNodeContact](../src/auto/text_80198F14.cpp "[[testShapeNodeContact]]"),
`BOX `/`GRUP` resolve box contacts, `TUBE` runs [testTubeShapeContact](../src/auto/text_80198F14.cpp "[[testTubeShapeContact]]"), anything else
logs "Unsupported collision type".

## Capsule probes

[testCapsuleShapeContact](../src/auto/text_80198F14.cpp "[[testCapsuleShapeContact]]") turns a capsule into two point probes: the axis (matrix row
`+0x18`) and center (`+0x24`) give the endpoints `center ± axis*extent` (`+0x28`), and
each endpoint is handed to [probeShapeContact](../src/auto/text_80198F14.cpp "[[probeShapeContact]]") with the probe range at `+0x24` and a
zero direction vector.

## The point probe: probeShapeContact

[probeShapeContact](../src/auto/text_80198F14.cpp "[[probeShapeContact]]") does two things:

1. If the global `trackMesh` is loaded, it queries the track mesh
   ([queryMeshPointsNear](../src/auto/text_801CF080_.c "[[queryMeshPointsNear]]")) for up to 64 nearby points and feeds each to the solver
   [pushOutPointPair](../src/auto/text_80198F14.cpp "[[pushOutPointPair]]") (type `0x6e`).
2. It calls [probeContactTwice](../src/auto/text_801E9C80_.c "[[probeContactTwice]]") against the physics body (`+0x6C`); on a hit it builds
   a separation vector from the contact normal (`p64`) and depth (`range − dot`),
   corrects for surface velocity via [velocityAtPoint](../src/auto/text_8017B0B0_.c "[[velocityAtPoint]]"), adds a spin impulse through
   [applySpinImpulse](../src/auto/text_8017B0B0_.c "[[applySpinImpulse]]"), clamps the result vector, and applies it through the object's
   vtable slots 7/8 and `fn_801B34DC`. With no hit it zeroes the result vector.

## The solver: pushOutPointPair

[pushOutPointPair](../src/auto/text_80198F14.cpp "[[pushOutPointPair]]") is the shared push-out step for one point pair `(a, b)`: if
`minDist < |a−b| < range`, it normalizes the direction, scales a push delta by the
remaining depth times a stiffness float at `+0x10` of the shape, calls the shape's
vtable slot 7, runs the surface impulse query [computeContactImpulse](../src/auto/text_80198F14.cpp "[[computeContactImpulse]]"), and on a
positive result applies slot 8 plus `fn_801B34DC` and returns 1.
[dispatchContactPoint](../src/auto/text_80198F14.cpp "[[dispatchContactPoint]]") is a thin forwarder that supplies the source's `+0x34` vector
and `+0x24` range.

## Sphere–sphere contacts

[resolveSphereContact](../src/auto/text_80198F14.cpp "[[resolveSphereContact]]") runs [resolveSphereOverlap](../src/auto/text_80198F14.cpp "[[resolveSphereOverlap]]") on two shapes' world positions
(`+0x34`) and radii (`+0x24`). On overlap it normalizes the separation (with the y
component scaled by `lbl_80562300`, a gravity-flattening factor), picks a contact point
offset by `lbl_80562318 * (rA + len − rB)`, and hands point/normal/depth to
[resolveShapeContact](../src/auto/text_80198F14.cpp "[[resolveShapeContact]]"), which picks which shape's physics body (`+0x04`) gets moved:
the body-owning shape goes to [resolveContactCore](../src/auto/text_80198F14.cpp "[[resolveContactCore]]") directly, otherwise the arguments
swap and the normal is scaled by `lbl_805622DC`.

## Capsule–capsule contacts

[resolveCapsulePairContact](../src/auto/text_80198F14.cpp "[[resolveCapsulePairContact]]") is the direct capsule-vs-capsule test (used instead of
the two point probes when both shapes are capsules). Each capsule is read straight from
its transform matrix at `+0x0C`: axis row at `+0x18` (matrix words 6–8), translation at
`+0x24` (words 9–11); the contact radius is the shape's `+0x24` and the axis
half-length its `+0x28`. It finds the closest points `t0`/`t1` on the two centre-axis
segments by solving the 3×3 determinant system built from `diff`, the two axes and
their cross product, divided by `|aAxis×bAxis|²`; when the axes are nearly parallel
(`den < sParallelAxisEpsilon`) or that determinant is zero it falls back to projecting
the midpoint of the two centres onto each axis. The `clamp` flag decides whether
parameters outside `±halfLength` reject the pair or get clamped to the capsule ends.
If the closest points are nearer than the summed radii (`depth = rA + rB − dist ≥ 0`),
it hands the segment midpoint, the unit normal from B to A (`delta/dist` negated) and
the depth to [resolveShapeContact](../src/auto/text_80198F14.cpp "[[resolveShapeContact]]") and returns 1; otherwise 0.

## Ray queries against capsules

[intersectRayCapsule](../src/auto/text_80198F14.cpp "[[intersectRayCapsule]]") tests a ray (`rayOrigin`, `rayDir`) against a capsule shape and
writes the hit time into `maxTime` and a unit normal out. It reads the capsule's axis
and centre from the transform matrix at `+0x0C` (rows `+0x18`/`+0x24`), then asks
[intersectMovingLines](../src/auto/text_80198F14.cpp "[[intersectMovingLines]]") to solve `rayOrigin + t*rayDir = center + s*axis` for the two
parameters: the ray direction and the capsule axis are treated as two moving points,
and Cramer's rule on the cross-product normal gives the ray time `t` and the axis
parameter `s` (`|normal|²` must exceed a small epsilon, otherwise the directions are
near-parallel and the query fails). `s` is clamped to `±` the capsule half-extent at
`+0x28`; the hit only counts when `t` lies inside `(0, *maxTime)`, the point on the ray
is within the capsule radius (`+0x24`, squared) of the clamped axis point, and the
normal `rayPoint − axisPoint` is normalized (floored against `lbl_805622D4` to avoid
division blow-ups).

## Influence passes

[applySphereInfluence](../src/auto/text_80198F14.cpp "[[applySphereInfluence]]") and [aimShapeRadiusAtObject](../src/auto/text_80198F14.cpp "[[aimShapeRadiusAtObject]]") rewrite a shape's radius at
`+0x24` from how well the direction to a target lines up with the shape's influence
axis (|dot| between 0 and 1 maps min `+0x54` → max `+0x58`; closer than 0.1² takes the
larger), then run the matching contact test with the new radius.

Facts about it:
- fact 7 (assembly, not reviewed): Capsule shape nodes carry a counter at +0x20: [debugDrawCapsuleAxes](../src/auto/text_80198F14.cpp "[[debugDrawCapsuleAxes]]") draws the axes yellow while it is below 1000 and green afterwards, scaling by radius +0x24 on X/Y and half-length +0x28 on Z through the transform at +0x0C.
