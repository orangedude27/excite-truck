# Debug material viewer: object selection and tweaker editing

# Debug material viewer: object selection and tweaker editing

The "tedash.val" debug viewer (unit `src/auto/text_802B5A68_.c`, per-frame driver [updateDebugViewer](../src/auto/text_802B5A68_.c "[[updateDebugViewer]]")) has, besides the terrain-brush modes covered in [tedash.val debug viewer: terrain brush editing](tedash-val-debug-viewer-terrain-brush-editing.md "[[page:tedash-val-debug-viewer-terrain-brush-editing]]"), an object/tweaker subsystem in view mode 0 ("Objects"). It lets the player pick an object inside the current material set and live-edit its "tweaker" values.

## Selection state

Two globals drive it:

- `debugMaterialSetIndex` — which material set the viewer is on; [getCurrentMaterialSet](../src/auto/text_802B5A68_.c "[[getCurrentMaterialSet]]") resolves it through `getMaterialSetAt`. [advanceMaterialSetSelection](../src/auto/text_802B5A68_.c "[[advanceMaterialSetSelection]]") moves it by delta.
- `debugSelectedObjectIndex` — the selected object within that material set, values 0..6. Index 6 is the "All Objects" sentinel: [initDebugResources](../src/auto/text_802B5A68_.c "[[initDebugResources]]") starts with it, and [selectNextDebugObject](../src/auto/text_802B5A68_.c "[[selectNextDebugObject]]") wraps the index mod 7, skipping past the material set's entry count (via `getContainerEntryCount`) until it lands on a valid index or 6.

Per frame [updateDebugViewerFrame](../src/auto/text_802B5A68_.c "[[updateDebugViewerFrame]]") makes the selected material set active (`setActiveMaterialSet`) and, in every view but "Advanced" (mode 1) and while an object other than 6 is selected, narrows the skagbag tables to that object with `setSkagTableSelectionFilter(debugSelectedObjectIndex)`.

## Tweaker records: [getTweakers](../src/auto/text_802B1CE0_.c "[[getTweakers]]")

`getTweakers` (material-set unit `src/auto/text_802B1CE0_.c`) fills an output work list `{items; count; capacity; inline buffer}` with the selected layer's tweaker records. Given the material set's layer set (base pointer at +0, count at +4) and the layer index, each output record is 12 bytes: the value word read from the tweaker record at +0x2A4, the tweaker record pointer itself, and a field pointer at record+0x298. It can also hand back the layer payload pointer (`layer + 4`), whose first byte is the layer's status flag (the panel shows it as "Smooth"/"Clumpy"). An out-of-range layer index logs via `Abend_Log` and fills nothing.

[setupTweakerDebugPanel](../src/auto/text_802B5A68_.c "[[setupTweakerDebugPanel]]") renders mode 0: the status string, a column header, then one row per record (name `"%d"`, value from record word 0), and the currently selected debug entry's two floats via [getSelectedDebugEntry](../src/auto/text_802B5A68_.c "[[getSelectedDebugEntry]]").

## Text commands and drag editing

Debug text lines carry `tag:value` properties. [parseTaggedInt](../src/auto/text_802B5A68_.c "[[parseTaggedInt]]") builds the sscanf pattern `"%s:%%d"` (`.sdata` string `tagScanfFormat`) with the tag name and parses one int from the text line, returning -1 on failure; [parseObjectPropertyInt](../src/auto/text_802B5A68_.c "[[parseObjectPropertyInt]]") runs it with the tag `"object"` (`tagObject`), and [hasObjectProperty](../src/auto/text_802B5A68_.c "[[hasObjectProperty]]") is the "did it parse" predicate.

[adjustObjectTweakerValue](../src/auto/text_802B5A68_.c "[[adjustObjectTweakerValue]]") is the drag handler for an `"object:"` line: it parses the tagged integer as the tweaker row index, calls [getTweakers](../src/auto/text_802B1CE0_.c "[[getTweakers]]") for the selected object's layer, takes the row's tweaker record pointer (record word +4), and adds `dragDelta/2` to the s32 at record offset 0, clamped to 0..128 (0x80). When the clamped value differs from the old one it stores it, then runs [rebuildLayerSpawnLists](../src/auto/text_802B1CE0_.c "[[rebuildLayerSpawnLists]]") (rebuild every layer's spawn list in the material set) and [refreshSkagbagFieldCache](../src/auto/text_802B3F6C_.c "[[refreshSkagbagFieldCache]]") (refresh cached field pointers at record+0xC across all 128 skagbag tables), and returns 1. [refreshSelectedMaterialSet](../src/auto/text_802B5A68_.c "[[refreshSelectedMaterialSet]]") performs the same two rebuilds after a layer-flag edit.

## Notes

- The tweaker value shown by the panel comes from record+0x2A4 while the drag edits record offset 0; the two are kept consistent by the game's own update path (not re-derived here).
- All record offsets above are from the matched C and the original assembly; the 12-byte output record layout is visible in [getTweakers](../src/auto/text_802B1CE0_.c "[[getTweakers]]").
