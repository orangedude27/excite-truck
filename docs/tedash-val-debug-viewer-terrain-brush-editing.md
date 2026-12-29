# tedash.val debug viewer: terrain brush editing

The "tedash.val" debug viewer (driven by [updateDebugViewer](../src/auto/text_802B5A68_.c "[[updateDebugViewer]]")) edits the terrain in view modes 2 (Material-Map) and 3 (Road-Opacity) via a brush cursor.

## Per-frame flow

[updateTerrainBrush](../src/auto/text_802B5A68_.c "[[updateTerrainBrush]]") runs once per frame in those modes:

1. Bails out if the viewer's busy flag (`gDebugInputState` str2[0], offset 0x34) is set, or if the selected-brush index (gSelectedBrush) is outside `[0, brush-list count)` — the count is the second word of the brush list (gBrushList, `{entries; count; capacity}`, 0x128-byte entries).
2. Probes the world position under the cursor: [probeGroundFromScreenRay](../src/auto/text_80203F88_.c "[[probeGroundFromScreenRay]]") unprojects the cursor's screen coordinates (`gDebugInputState` unk0[1]/unk0[2]) through the current draw-list matrix into a normalized ray and marches it until it hits terrain; the hit position lands in a 3-float stack buffer. No hit → nothing this frame.
3. **Apply path** — button bit 1 of `unk0[3]` pressed on a fresh edge or held (the `gDebugInputState[0]` held-flag plus the gBrushActivePrevFrame flag, which remembers last frame's apply, gate repeats), *and* [terrainRebuildTimerExpired](../src/auto/text_802B5A68_.c "[[terrainRebuildTimerExpired]]") rate-limits the rebuild: marks the whole world dirty via gTerrainDirtyBounds (±0x400), calls [forEachBrushCell](../src/auto/text_802B5A68_.c "[[forEachBrushCell]]") with [applyBrushSample](../src/auto/text_802B5A68_.c "[[applyBrushSample]]") as the per-cell callback, then [rebuildDirtyTerrainBlocks](../src/auto/text_802B5A68_.c "[[rebuildDirtyTerrainBlocks]]") subdivides the grid at block sizes 4..64 and resubmits every block overlapping the dirty bounds (mode 2).
4. **Preview path** — otherwise, if button bit 2 is not set, [forEachBrushCell](../src/auto/text_802B5A68_.c "[[forEachBrushCell]]") runs with [drawTerrainMarkerCallback](../src/auto/text_802B5A68_.c "[[drawTerrainMarkerCallback]]") to draw a marker at the brush location.

## Cell walking

[forEachBrushCell](../src/auto/text_802B5A68_.c "[[forEachBrushCell]]") takes the hit position and the selected brush entry (list base + idx*0x128; width at +0x20, height at +0x24). It converts world → grid by dividing by the 2.0 world-units-per-cell constant, rounds to the current grid step ([getDebugViewScale](../src/auto/text_802B5A68_.c "[[getDebugViewScale]]")), and walks every (row, column) cell of the brush area, skipping cells outside the ±0x200 world bound ([isDebugCoordOutOfRange](../src/auto/text_802B5A68_.c "[[isDebugCoordOutOfRange]]")), invoking the callback with the cell's coordinates and a bilinear terrain sample. In view mode 5 it also brackets the pass with the (empty in this build) overlay hooks [noopTerrainDebugViewerOpen](../src/auto/text_80203F88_.c "[[noopTerrainDebugViewerOpen]]") / [noopTerrainDebugViewerClose](../src/auto/text_80203F88_.c "[[noopTerrainDebugViewerClose]]"), reporting each sampled cell's world position to [drawDebugWorldPoint](../src/auto/text_80203F88_.c "[[drawDebugWorldPoint]]").

## Ground probe

[probeGroundFromScreenRay](../src/auto/text_80203F88_.c "[[probeGroundFromScreenRay]]") (terrain/SolBuilder unit) builds the ray direction from the view matrix rows scaled by screen-half-width / projection factor, normalizes it ([PSVECNormalize](../src/revolution/MTX/vec.c "[[PSVECNormalize]]")), steps along it with a shrinking tolerance until the ground query finds terrain, and writes position (and normal when asked). Returns 1 on hit.
