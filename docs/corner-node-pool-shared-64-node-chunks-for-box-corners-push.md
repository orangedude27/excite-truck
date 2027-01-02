# Corner node pool: shared 64-node chunks for box corners, push nodes and vehicle contact nodes

# Corner node pool

A single global arena of fixed-size 40-byte nodes backs every per-object node
list (box-corner lists, model push-node lists, vehicle contact nodes). It lives
in `src/auto/text_801ADAF4_.c`.

## The pool record

[initVehicleNodePool](../src/auto/text_801ADAF4_.c "[[initVehicleNodePool]]") runs during track load (in the `text_80177814_` load
sequence, right before the three-pass `loadStreamObjectOfType` loop). It
allocates an 8-byte record `{head, tag}` through `operatorNew` with the
allocation label `"corner-alloc"` (`gCornerAllocLabel`), sets `head = NULL`
and `tag = &gCornersTag` (the string `"corners"`), and stores it in the global
`gCornerNodePool`.

## Allocating a node

[allocNodeFromPool](../src/auto/text_801ADAF4_.c "[[allocNodeFromPool]]") returns the next node and count-increments the head
chunk. When the head chunk is NULL or full (`count == 64`) it grows a fresh
`NodeChunk` — `{next, count, elems[64]}` — through `operatorNew` tagged with
the pool's `"corners"` tag, and initializes every element: `pos = 0`,
`forceScale = 1000.0` (`lbl_8056254C`), `limitScale = -1000.0`
(`lbl_80562550`), `spin = 0`, `acc = 0`, `next = 0`.

## Freeing

[freeNodeList](../src/auto/text_801ADAF4_.c "[[freeNodeList]]") runs at shutdown: it walks the chunk list off the pool record,
frees every chunk with `operator delete` (`fn_80128668`), frees the pool record
itself, and clears `gCornerNodePool`. Nodes are never freed individually.

## Node layout and consumers

A node is 40 bytes: `next` (+0x00), then nine floats (+0x04..+0x24). The
`VehicleNode` typedef in the pool file names the floats `pos[3]`,
`forceScale`, `limitScale`, `spin`, `acc[3]`; list consumers overlay the same
bytes as `values[9]` (e.g. `BoxCornerNode` in `text_801A9660_`, `PushNode` in
`text_8018185C_`): `values[0..2]` = position, `values[3]` = mass/force scale,
`values[4]` = 0.5, `values[5..8]` = 0.

- `addBoxCorner`/`addBoxCorners` (`text_801A9660_`) push the eight corners of a
  box onto the corner list at object +0xD0.
- `text_8018185C_` builds `pushNodes` lists from model bounding boxes.
- [updateVehicleNodeForces](../src/auto/text_801ADAF4_.c "[[updateVehicleNodeForces]]") consumes a node per frame: it raycasts down from
  the node's world position (vehicle matrix × `pos` + origin), mixes the
  vehicle's point velocity into `acc`, and pushes the contact/drag force
  through the vehicle's `applyForceAtPoint` vtable slot, logging "hit corner"
  for the player car (`id == 0x50434152`).

The pool is sized lazily: one 64-node chunk (~2.5 KB plus header) is allocated
per 64 nodes drawn.
