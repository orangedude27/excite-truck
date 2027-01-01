# Fence posts and the shared fence rope

# Fence posts and the shared fence rope

Fence posts are an obstacle subclass (`src/auto/text_801A9660_`, the "fencepst" object)
whose posts in a level are strung together by one shared Verlet rope solver.

## Object layout (obstacle part + post part)

A post is an obstacle first (see [Obstacle activation and event dispatch](obstacle-activation-and-event-dispatch.md "[[page:obstacle-activation-and-event-dispatch]]")), so it
carries the obstacle state block at +0x21C..+0x238, a notifier sub-object at **+0x23C**,
a notifier interface at **+0x240**, its node matrix at **+0x3C** and world position at
**+0x60**. The post adds:

| offset | field |
|---|---|
| +0x118..+0x12C | sway vector, zeroed and damped every frame |
| +0x1EC | render matrix used by the rope |
| +0x210 | position copied into +0x60 each frame |
| +0x23C | parent post (the previous post it is roped to), 0 for the first |
| +0x244 / +0x248 / +0x24C | rope point (x, radius from the config, z) |
| +0x250 | this post's slot in the level's post table |
| +0x254 | first rope point index, -1 until the rope is built |

## Construction

[constructFencePost](../src/auto/text_801A9660_.c "[[constructFencePost]]") runs the shared obstacle base construction, installs
`sFencePostVtable`, takes the next slot in `sFencePostTable` (`sFencePostCount`
incremented) and clears the rope point index to -1; the first post of a level zeroes
`sFenceRope`.

[initObstacleBody](../src/auto/text_801A9660_.c "[[initObstacleBody]]") is the shared in-place obstacle constructor used by fence posts and
dynamic obstacles: it initializes the Phob body from the mode config, resets the obstacle
state block, copies the config's matrix/position, builds the per-mode collision shapes
(the switch is on the config's mode id at +0x50) and links the object into the
`sObstacleListHead` peer ring.

[initFencePole](../src/auto/text_801A9660_.c "[[initFencePole]]") then stores the config's radius (+0x5C) at +0x248, zeroes the rope
point, and binds **+0x23C** to the previous post in `sFencePostTable` when the two posts
are closer than `fencePoleBindRangeSq` (binding is logged through `Abend_Log`). That
parent link is what the rope interpolates along.

## The rope solver

[buildFenceRope](../src/auto/text_801A9660_.c "[[buildFenceRope]]") allocates the one solver shared by the whole fence once posts exist:
`createParticleSim(5 * posts, 5 * posts - 1, posts)` - five rope points per post, four
fewer links, one anchor per post (see
[Particle simulation (ppsys): the 0x70-byte sim block, its step, the wave kick and fence ropes](particle-simulation-ppsys-the-0x70-byte-sim-block-its-step-t.md "[[page:particle-simulation-ppsys-the-0x70-byte-sim-block-its-step-t]]")).

[rebuildFenceRopeFromPosts](../src/auto/text_801A9660_.c "[[rebuildFenceRopeFromPosts]]") (a post vtable slot) refills that solver from the posts when
one is (re)initialized: for every post it transforms the post's rope point (+0x244) into
world space with its matrix (+0x1EC), and for a post that has a parent it transforms the
parent's point too and inserts four interpolated points between the two, linking them with
weight -0.5. Each post records its first point index at +0x254 and contributes an anchor
pointing at its +0x3C matrix so the rope follows the post. The arrays are handed to the
ppsys builder `fn_801C1CBC`.

## Per frame

[updateFencePost](../src/auto/text_801A9660_.c "[[updateFencePost]]") (vtable slot) runs [updateObstacle](../src/auto/text_801A9660_.c "[[updateObstacle]]"), then while the post is active
damps its sway vector at +0x124 by 0.9, zeroes +0x118, twists the sway by
`0.1 * cross(+0x48, +0x1F8)` while the factor at +0x4C is below 0.92, and copies +0x210
over +0x60.

[emitFenceRopeMeshEvents](../src/auto/text_801A9660_.c "[[emitFenceRopeMeshEvents]]") is called every frame through
[emitFenceRopeMeshEventsThunk](../src/auto/text_801A9660_.c "[[emitFenceRopeMeshEventsThunk]]") by the effect-list update: it steps the rope with
[updateFenceRopeSim](../src/auto/text_801C109C.cpp "[[updateFenceRopeSim]]") using a shared parameter template, then emits one EFX event record
of type 6 per post (`appendEventRecord(6, ...)`) carrying that post's slice of the point
cloud - from the parent's +0x254 up to its own +0x254 - so the renderer can draw the rope
segments.

## Teardown

[destroyFencePost](../src/auto/text_801A9660_.c "[[destroyFencePost]]") resets the vtable, decrements `sFencePostCount` and, when the last
post goes, destroys the shared rope solver (`destroyTexPatternAnimation`) and zeroes
`sFenceRope`, then runs the obstacle cleanup and frees the post when asked.

## Springs

The same unit also carries the spring helper used for towed vehicles:
[initSpringFromLocalAnchor](../src/auto/text_801A9660_.c "[[initSpringFromLocalAnchor]]") transforms a point given in the spring body's local frame to
world space (and into the other body's local frame when there is one) and hands target,
body, anchor, strength and range to [initSpring](../src/auto/text_801A9660_.c "[[initSpring]]");
[initSpringPreservingRestLength](../src/auto/text_801A9660_.c "[[initSpringPreservingRestLength]]") re-initializes a spring while keeping its current rest
length.
