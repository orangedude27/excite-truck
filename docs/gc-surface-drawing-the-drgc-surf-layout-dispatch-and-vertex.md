# GC surface drawing: the drgc_surf layout dispatch and vertex-array drawers

The GC surface renderer draws a surface by binding its vertex arrays to GX and
replaying a prebuilt display list. Every surface is described by a
`struct SurfDraw` record; the byte at **+0x08** is a *vertex layout id* (numbered
from 10) and [drDrawSurfByLayout](../src/game/drgc_surf.c "[[drDrawSurfByLayout]]") switches on it to pick a drawer. Unsupported
ids hit `Abend_Panic`.

## Two families of drawer

**Static binders** (e.g. [drDrawSurfLayout10](../src/game/drgc_surf.c "[[drDrawSurfLayout10]]"), [drDrawSurfLayout11](../src/game/drgc_surf.c "[[drDrawSurfLayout11]]"),
[drDrawSurfLayout12](../src/game/drgc_surf.c "[[drDrawSurfLayout12]]"), [drDrawSurfLayout14](../src/game/drgc_surf.c "[[drDrawSurfLayout14]]"), [drDrawSurfLayout28](../src/game/drgc_surf.c "[[drDrawSurfLayout28]]"),
[drDrawSurfLayout30](../src/game/drgc_surf.c "[[drDrawSurfLayout30]]")) do no geometry work: they call `GXSetArray` for each of
the three arrays at `positions`/`normals`/`colors` (+0x20/+0x24/+0x28) with the
layout's GX attribute and stride, then `GXCallDisplayList(displayList, listSize)`.
Which attribute a field becomes varies by layout — `normals` binds `GX_VA_NRM` in
one layout and `GX_VA_CLR0` in another, `colors` binds `GX_VA_TEX0`, `GX_VA_TEX1`
or `GX_VA_CLR1` — so the binding table is per-layout, not fixed.

**Rebuilders** (e.g. [drDrawSurfLayout13](../src/game/drgc_surf.c "[[drDrawSurfLayout13]]"), [drDrawSurfLayout19](../src/game/drgc_surf.c "[[drDrawSurfLayout19]]"),
[drDrawSurfLayout14Skinned](../src/game/drgc_surf.c "[[drDrawSurfLayout14Skinned]]"), [drDrawSurfLayout26](../src/game/drgc_surf.c "[[drDrawSurfLayout26]]")) first rebuild a fresh
12-byte position array. Each source vertex is a 16-byte packed record: a 3-float
base position at +0x0, two direction-table indices at +0xC/+0xD and two 0..255
weights at +0xE/+0xF. The drawer adds both weighted direction vectors —
`pos + dirA*(wA/255) + dirB*(wB/255)` — where the direction vectors are read from
the `cpuLightParams` table (a runtime-filled BSS buffer of 3-float direction
vectors, indexed `dirIndex * 12`). It bump-allocates the output from the GX
display-list buffer with `gxAllocDisplayListBuffer(count*12)`, binds the result as
`GX_VA_POS`, then binds the remaining arrays and draws. This is the CPU-side
skinning/displacement path.

## Skinned vs static selection

[drDrawSurfByLayout](../src/game/drgc_surf.c "[[drDrawSurfByLayout]]") consults `getBoneHandleAllocStatus()` to choose the
skinned rebuild variant over the static bind for layout 14 (case 4) and for the
position+normal layouts 16/18 (cases 6/8: [drDrawSurfPosNormals](../src/game/drgc_surf.c "[[drDrawSurfPosNormals]]") vs
[drDrawSurfPosNormalsMorph](../src/game/drgc_surf.c "[[drDrawSurfPosNormalsMorph]]")).

## CPU-lit two-pass path

[drDrawSurfCpuLit](../src/game/drgc_surf.c "[[drDrawSurfCpuLit]]") draws a CPU-lit surface in two alpha passes: it sets the
transparent pass state with `drSetPassAlphaZState(0)`, rebuilds the vertex arrays
via `drDrawSurfByLayout`, flips to the opaque state with
`drSetPassAlphaZState(1)`, then replays the surface's display list.

## Vertex-format cache and deferred transforms

[drDrawSurfVertexFormat](../src/game/drgc_surf.c "[[drDrawSurfVertexFormat]]") caches the surface's vertex format in
`gCachedVertexFormat`/`gCachedVertexMode` and only re-issues the format
display-list when it changes. Large rebuild layouts can queue their vertex
transform in a `struct SurfXformQueue` (0x400 entries) that
`drRunDeferredSurfTransforms` drains out of L2 at the start of the next frame,
falling back to transforming inline once the queue is full.
