# The track.sol (SOLB) collision resource: header, byte-swap, solid records and quadtree

# The track.sol (SOLB) collision resource

The track's static collision data ships as the resource `"track.sol"`, looked up by the
FourCC `'SOLB'` (`0x534F424C`) through `getResourceData`. It is loaded twice:

- at init, [initTrackCollisionGroup](../src/auto/text_801E1F8C_.c "[[initTrackCollisionGroup]]") caches the handle in `primaryCollisionGroup` and
  the same call site eventually hands it to the collision system;
- once the stage's static objects exist, [applyTrackSol](../src/auto/text_801F7A0C.cpp "[[applyTrackSol]]") loads it again to bind each
  solid record to the static object that owns it.

[loadSolbResource](../src/auto/text_80198F14.cpp "[[loadSolbResource]]") is the only loader; [releaseSolbResource](../src/auto/text_80198F14.cpp "[[releaseSolbResource]]") is its unload path.

## Header

The resource starts with a six-word header (`Fn801A4548Hdr` in
`src/auto/text_80198F14.cpp`):

| offset | type | meaning |
|---|---|---|
| `+0x00` | `s32` | number of solid records |
| `+0x04` | `u8 *` | array of that many solid-record pointers |
| `+0x08` | `s32` | number of 16-bit entries in the leaf table |
| `+0x0C` | `u8 *` | leaf table: `u16` indices that select solids out of `+0x04` |
| `+0x10` | `u8 *` | quadtree node table |
| `+0x14` | `void *` | callback slot, filled by the loader with its own address |

## Loading: byte-swap then relocate

File data is big-endian, so [loadSolbResource](../src/auto/text_80198F14.cpp "[[loadSolbResource]]") first byte-swaps the five header words
(`+0x00`, `+0x04`, `+0x08`, `+0x0C`, `+0x10`), then adds the resource's own address to
every stored pointer field: the solid array, the leaf table and the quadtree table. It
then walks the solid array, byte-swapping each entry pointer and relocating it, swaps the
`+0x08` leaf-table `u16` values, byte-swaps the quadtree with
[byteSwapHierarchyNodes](../src/auto/text_80198F14.cpp "[[byteSwapHierarchyNodes]]"), and finally converts every solid record with
[initGroupShape](../src/auto/text_80198F14.cpp "[[initGroupShape]]").

[byteSwapHierarchyNodes](../src/auto/text_80198F14.cpp "[[byteSwapHierarchyNodes]]")(table, 0) treats the quadtree as 8-byte nodes of four `u16`
fields: it swaps all four of a node's halves and, when the field at `+4` (the child-start
index) is non-zero, recurses into the four children at `child + 0..3`. The signature of
the recursion is why a node's child indices are absolute node indices.

## Solid records

A solid record is a 0x4C-byte group header with its collision shape embedded at `+0x4C`:

- `+0x00` vtable (`lbl_803336F8`)
- `+0x04 .. +0x33` two 24-byte transform records, byte-swapped when the data came from a file
- `+0x34`, `+0x38` two more words, byte-swapped the same way; `+0x38` is the id of the
  static object the solid belongs to
- `+0x3C` pointer to the child shape built at `+0x4C`
- `+0x40` "enabled" byte (see below), `+0x48` cleared by the constructor
- `+0x4C` the child collision shape

[initGroupShape](../src/auto/text_80198F14.cpp "[[initGroupShape]]") installs the group vtable, does the swaps, reads the child's FourCC tag
at `child + 0x18` and constructs the matching shape — [initBoxShape](../src/auto/text_80198F14.cpp "[[initBoxShape]]") for `"BOX "`,
[initSphereShape](../src/auto/text_80198F14.cpp "[[initSphereShape]]") for `"SPHR"`, `TubeShapeCtor` for `"TUBE"`, [initRingShape](../src/auto/text_80198F14.cpp "[[initRingShape]]") for
`"RING"`, [initInlineMeshShape](../src/auto/text_80198F14.cpp "[[initInlineMeshShape]]") for `"PMSH"` — then runs `updateShapeTransform`.

## Binding solids to static objects

[applyTrackSol](../src/auto/text_801F7A0C.cpp "[[applyTrackSol]]") compares each solid record's `+0x38` id with the id at `+0x3C` of every
static GOB node and, on a match, stores `record + 4` (the transform block) at the node's
`+0x34`. It then invokes the header's `+0x14` callback slot, and every node left without a
solid is queued for the terrain influence pass with `queueGroundInfluenceBool`.

## Quadtree queries

[collideActiveObjectGroups](../src/auto/text_801E1F8C_.c "[[collideActiveObjectGroups]]") descends the table at `+0x10` for each active object group.
A node is `u16 range[4]`: `range[0]..range[1]` is a half-open index range into the
`+0x0C` leaf table, `range[2]` is the base index of the four children (0 = leaf). Descending
keeps the world bounds `±0x2625A00` and halves them per level, picking child
`0..3` from the x/z quadrant of the query point scaled by `kQuadTreeScale`. Each leaf
index selects a solid through the `+0x04` array; solids whose `+0x40` byte is set are
collided with the query point through `collideGroupSolidsWithObject`.

## Enabling and unloading

[enableAllCollisionGroup](../src/auto/text_80198F14.cpp "[[enableAllCollisionGroup]]") sets the `+0x40` byte of every solid in a group, and
[prepareCollisionGroup](../src/auto/text_80198F14.cpp "[[prepareCollisionGroup]]") runs `dispatchNotifyInterface` over the same
`[count at +0x00, array at +0x04]` pair, so both use the SOLB header prefix directly.
On unload [releaseSolbResource](../src/auto/text_80198F14.cpp "[[releaseSolbResource]]") calls `releaseResourceEntry(resource,
&notifySolidsInList, 0)`, which in turn runs [notifySolid](../src/auto/text_80198F14.cpp "[[notifySolid]]") for every solid record in the
list.

## Guess

The `+0x14` callback slot holds the address of [loadSolbResource](../src/auto/text_80198F14.cpp "[[loadSolbResource]]") itself after loading,
yet callers invoke it with no or with the resource as its only argument. The slot is
probably meant to be a release/reload hook; the value stored is the loader's address, so
the intent cannot be read off this code with certainty.
