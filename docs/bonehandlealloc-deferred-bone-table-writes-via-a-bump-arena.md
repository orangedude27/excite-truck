# BoneHandleAlloc: deferred bone-table writes via a bump arena

# BoneHandleAlloc — deferred table writes through a bump arena

The game keeps the CPU-light parameter table and the shared bone matrix / tail
matrix tables as flat global arrays (declared file-locally in stackalloc.c as
`cpuLightParams`, `gBoneMatrixTable`, `gBoneTailMatrix`). Instead of writing
them in place during model setup, the code *queues* a write as a record in a
small bump arena and applies it later.

## The allocator

One global instance (`boneHandleAlloc`) is a `StackAlloc` object over a
0x19000-byte arena named "StackAlloc::buf":

- `buffer` / `capacity` / `used` — bump-allocate from the arena base.
- `copyVec3` / `copyMtx` / `copyInt` — three callbacks used when applying a record:
  [StackAlloc\_copyVec3](../src/game/stackalloc.c "[[StackAlloc_copyVec3]]") writes 12-byte vec3 elements into the CPU-light table,
  [StackAlloc\_copyMtx](../src/game/stackalloc.c "[[StackAlloc_copyMtx]]") writes 0x30-byte 3x4 matrices into the bone matrix table,
  [StackAlloc\_copyInt](../src/game/stackalloc.c "[[StackAlloc_copyInt]]") writes 4-byte elements.
- `current` — the record being applied (-1 when nothing queued yet),
  `status` / `initialized` — a busy/status byte pair saved into each record and
  restored on apply.

Each arena block is laid out `[u32 1][record, alignedSize bytes][u32 alignedSize]`
and takes `used += alignedSize + 8`. If `alignedSize + used + 8 > capacity` the
allocator calls `Abend_Panic` with "insufficient mem" and returns 0 — it never
wraps around.

## Record format

A record (kind 7) carries `index` (first table element), `count` (elements),
`elemType` (0 = Vec3/copyVec3, 1 = matrix/copyMtx), a saved `status` byte, and
`data[]`. An optional companion record in `next` holds a 4-byte write
`{index, count, data}` applied through copyInt right after the main one — used
by the combined queuer `fn_802DA550`.

## Queuers

- [StackAlloc\_queueVec3](../src/game/stackalloc.c "[[StackAlloc_queueVec3]]") — `count` vec3s (12 B each) at `index`.
- [StackAlloc\_queueMtx](../src/game/stackalloc.c "[[StackAlloc_queueMtx]]") — `count` 3x4 matrices (0x30 B each), elemType 1.
- [queueBoneVec3](../src/game/stackalloc.c "[[queueBoneVec3]]") — a fixed single vec3 `{x, y, 1/(z*z)}` at index 1 (0x2c-byte block).
- [queueViewBasisRecord](../src/game/stackalloc.c "[[queueViewBasisRecord]]") — the view-basis draw record: scales the caller's two
  3-float basis vectors by +10 and -10 into 12 floats and queues them at index
  0x4C, then applies immediately. Reached through the tail-call thunk
  `applyViewBasisToRenderState` in mrmodel.c, which several scene drawers use
  after building a camera/view basis.

## Applying

[StackAlloc\_applyCurrent](../src/game/stackalloc.c "[[StackAlloc_applyCurrent]]") runs the queue: with a record given it applies that,
otherwise the arena's `current` record (queueing a zeroed 0x50-vec3 record first
when `current == -1`). It calls the `elemType` callback with the record's
`index`/`count`/`data`, then the companion copyInt write if any, and restores
`alloc->status` from the record. The surface drawers in drgc_surf.c later read
direction vectors out of the CPU-light table these writes produced.

## Lifecycle

[StackAlloc\_reset](../src/game/stackalloc.c "[[StackAlloc_reset]]") empties the arena (`used = 0`, `current = -1`, `status = 1`,
`initialized = 0`); [StackAlloc\_destroyGlobal](../src/game/stackalloc.c "[[StackAlloc_destroyGlobal]]") frees the arena block and the
object and clears the global pointer; the deleting destructor
[StackAlloc\_deletingDestructor](../src/game/stackalloc.c "[[StackAlloc_deletingDestructor]]") reinstalls the vtable and frees the buffer.
