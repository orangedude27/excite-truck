# Path followers and center lines

# Path followers and center lines

The game tracks vehicles and the ideal racing line with **path followers**:
objects that remember a place on a *path* — a circular linked list of straight
stretches — and can move along it, project world points onto it and sample
values (times, progress) along it. The unit is `src/auto/text_80135278_.c`;
the same word `dlatlong` tags the per-segment time buffers
([initLineTimesBuffer](../src/auto/text_80135278_.c "[[initLineTimesBuffer]]") allocates them as `"dlatlong:times"`).

## The path: a circular list of stretches

Each stretch is a `PathNode` (0x3C bytes):

| offset | meaning |
| ------ | ------- |
| +0x00 | start point (x, y) — flat 2-D, height ignored |
| +0x08 | direction of the stretch (x, y), *not* unit length |
| +0x10 | per-node value the samplers interpolate (node index) |
| +0x14 | next stretch (`next->pathDistance >= d` ends a search) |
| +0x18 | length of this stretch |
| +0x1C | distance along the path at the stretch's start |
| +0x20 | per-node float value (racing-line value) |
| +0x34/+0x35 | kind/flag bytes; a change between neighbours clamps a sample |

The list is circular: the first stretch sits at `path + 0x1C`, and the path
resource also holds the total length at `+8` and a start offset at `+0x1C`.

## The follower object

A follower (the `Unk_80135278` struct, vtable `sPathFollowerVTable`) keeps:

| offset | meaning |
| ------ | ------- |
| +0x04 | current stretch |
| +0x08 | fraction along it (0..1) |
| +0x0C | tag (0x2710 = "not found") |
| +0x10/+0x14 | unit direction at the follower's place |
| +0x18/+0x1C | vector from the place to the target point |
| +0x28 | off-path flag |
| +0x2C | active path resource |
| +0x38/+0x3C | right-hand perpendicular of the direction ([setPathRightPerpendicular](../src/auto/text_80135278_.c "[[setPathRightPerpendicular]]")) |
| +0x40/+0x48/+0x4C | lateral offset, distance-along value and smoothed delta |
| +0x50/+0x54 | per-node sample buffer (times) and count |
| +0x64 | path-update flag, cleared by [clearPathUpdateFlag](../src/auto/text_80135278_.c "[[clearPathUpdateFlag]]") |

## Placing and moving

- [findPathStretch](../src/auto/text_80135278_.c "[[findPathStretch]]") locates the stretch a point lies beside: first pass looks
  for a *straddling* pair (point ahead of one stretch, behind the next) within
  1000 units across, second pass falls back to the least along²+across² within
  4e6, else logs the two `"ideal:"` warnings and returns 0.
- [fn\_801355C0](../src/auto/text_80135278_.c "[[fn_801355C0]]") projects a world point onto the path with up to 10
  refinement iterations, walking whole stretches when the point lies beyond a
  node's length; [samplePathAtPoint](../src/auto/text_80135278_.c "[[samplePathAtPoint]]") wraps it.
- [pathFollowerStep](../src/auto/text_80135278_.c "[[pathFollowerStep]]") advances the follower toward a target point and returns
  status 0 (wrapped past a node), 1 (looped the list), 2 (normal) or 3 (went
  backwards past the start, clamped after 10 nodes).
- [advancePathFollower](../src/auto/text_80135278_.c "[[advancePathFollower]]") moves the follower a fixed world distance, carrying
  leftover distance across stretch boundaries, and optionally outputs position,
  unit direction, interpolated node value and the new sample.
- [samplePathAtDistance](../src/auto/text_80135278_.c "[[samplePathAtDistance]]") wraps any (possibly negative) distance into one path
  period with `fmod` and walks to the containing stretch;
  [samplePathAhead](../src/auto/text_80135278_.c "[[samplePathAhead]]") walks from the path start to a distance;
  [samplePathAtPackedPosition](../src/auto/text_80135278_.c "[[samplePathAtPackedPosition]]") decodes a packed `index << 16 | fraction`
  position; [samplePathNodeValue](../src/auto/text_80135278_.c "[[samplePathNodeValue]]") interpolates the integer node value.

## Per-frame update

[fn\_80136068](../src/auto/text_80135278_.c "[[fn_80136068]]") runs the follower each frame: steps it toward the target,
fills the sample buffer with `sCurrentGameTime` over the nodes passed since the
last frame (indices rebased through the resource's node count at `+0x18`),
recomputes the lateral offset (+0x40) and distance value (+0x48), and smooths
the change into +0x44 when the node kind bytes changed or the node moved.
[updatePathFollower](../src/auto/text_80135278_.c "[[updatePathFollower]]") is the resource-change entry: it re-inits the follower
over a range and fills the buffer with `sCurrentGameTime + lbl_8056133C`.

## Users

- **Wrong-way detection**: [vecPointsBackwardsAlongPath](../src/auto/text_80135278_.c "[[vecPointsBackwardsAlongPath]]") dots a vehicle's
  vector with the follower's direction; `updateWrongWayFlag` calls it with
  4.44444 every frame.
- **Catch-up assist**: [fn\_801365C4](../src/auto/text_80135278_.c "[[fn_801365C4]]") compares two followers on the same path
  (interpolated node values at the same index) — the catch-up system ranks AI
  cars with it (see [Catch-up assist (AI rubber-banding)](catch-up-assist-ai-rubber-banding.md "[[page:catch-up-assist-ai-rubber-banding]]")).
- **Course progress**: [getPathProgress](../src/auto/text_80135278_.c "[[getPathProgress]]") reads the active course tracker's
  progress value; [initLineSampler](../src/auto/text_80135278_.c "[[initLineSampler]]") builds a line sampler over a path
  resource, resolving it from the PSSystem singleton when the caller passes 0.
- [restartPathFollower](../src/auto/text_80135278_.c "[[restartPathFollower]]") / [startPathFollower](../src/auto/text_80135278_.c "[[startPathFollower]]") are the scene hooks that
  (re)start a follower on objects whose virtual kind reports 1.
