# Scene object constructors, alloc tags and scalar deleting destructors (main/auto/text_801F1C24_)

# Scene object constructors, alloc tags and scalar deleting destructors

The draw-helper unit `main/auto/text_801F1C24_` (`src/auto/text_801F1C24_.c`) is a bag of small
scene/effect overlay classes: one constructor per class, many identical scalar deleting
destructors, and the draw routines that use them. The wave-collection part of it has its own
page, [[wave-animation-draw-entries-the-mlist-wave-collection-addwav|wave animation draw entries]].

## The constructor pattern

Every class is created the same way:

```c
void **object = (void **)operatorNew(size, &allocTag);   /* tagged debug heap */
if (object != 0) {
    *object = (void *)vtable;                            /* install the class vtable */
    /* ...clear or initialize a few fields... */
}
```

`operatorNew(size, label)` allocates from the tagged ring heap and records `label` as the
allocation's source name; the label and the vtable are paired `.data` symbols. The classes in
this unit:

| class | size | alloc tag | vtable | constructor |
| --- | --- | --- | --- | --- |
| Generic | 4 | `genericAllocTag` | `genericVtable` | [createGenericObject](../src/auto/text_801F1C24_.c "[[createGenericObject]]") |
| PointFacing | 4 | `pointFacingAllocTag` | `pointFacingVtable` | [createPointFacing](../src/auto/text_801F1C24_.c "[[createPointFacing]]") |
| AxisFacing | 4 | `axisFacingAllocTag` | `axisFacingVtable` | [createAxisFacing](../src/auto/text_801F1C24_.c "[[createAxisFacing]]") |
| Sky | 0x40 | `skyAllocTag` | `skyVtable` | [createSky](../src/auto/text_801F1C24_.c "[[createSky]]") |
| Sun | 0x14 | `sunAllocTag` | `sunVtable` | [createSun](../src/auto/text_801F1C24_.c "[[createSun]]") |
| OptTerrain | 4 | `optTerrainAllocTag` | `optTerrainVtable` | [createOptTerrain](../src/auto/text_801F1C24_.c "[[createOptTerrain]]") |
| XFader | 0xC | `xFaderAllocTag` | `xFaderVtable` | [constructXFader](../src/auto/text_801F1C24_.c "[[constructXFader]]") |
| FlareSource | 4 | `flareSourceAllocTag` | `flareSourceVtable` | [createFlareSource](../src/auto/text_801F1C24_.c "[[createFlareSource]]") |
| Water | 4 | `waterAllocTag` | `waterVtable` | [createWater](../src/auto/text_801F1C24_.c "[[createWater]]") |
| PinkTriangle | 4 | `pinkTriangleAllocTag` | `pinkTriangleVtable` | [createPinkTriangle](../src/auto/text_801F1C24_.c "[[createPinkTriangle]]") |
| FacingTest | 4 | `facingTestAllocTag` | `facingTestVtable` | [createFacingTest](../src/auto/text_801F1C24_.c "[[createFacingTest]]") |
| Scrolling | 8 | `scrollingAllocTag` | `scrollingVtable` | [createScrollingObject](../src/auto/text_801F1C24_.c "[[createScrollingObject]]") |
| CollisionSpace ("MultiFacing") | 8 | `sMultiFacingClassName` | `gCollisionSpaceVtable` | [createTurnSignalSpace](../src/auto/text_801F1C24_.c "[[createTurnSignalSpace]]") |
| AmbientColor | 12 | `sAmbientColorClassName` | `vtbl_AmbientColor` | [createAmbientColor](../src/auto/text_801F1C24_.c "[[createAmbientColor]]") |
| spin list | 0xC | `spinListAllocTag` | `spinListVtable` | (in an unmatched function) |
| wave-entry collection | 0x108 | `gWaveCollectionAllocLabel` | `gWaveEntryCollectionVTable` | [addWaveDrawEntry](../src/auto/text_801F1C24_.c "[[addWaveDrawEntry]]") |

[createSky](../src/auto/text_801F1C24_.c "[[createSky]]") stores a 3x3 identity matrix at +0x0C and flags 1/0 at +0x08/+0x3C; the +0x3C flag
is the alive flag that [destroySky](../src/auto/text_801F1C24_.c "[[destroySky]]") clears and [setSkyFlag](../src/auto/text_801F1C24_.c "[[setSkyFlag]]") sets. [createTurnSignalSpace](../src/auto/text_801F1C24_.c "[[createTurnSignalSpace]]")
additionally registers the "turn.tex" texture slot via `RegisterTextureByName`.

## Scalar deleting destructors

CodeWarrior deleting-destructors take an extra `deleteFlag`: when it is positive the object is
handed to `fn_80128668` (the game's `operator delete`, the MemFree ring source-3 thunk) and the
object pointer is returned either way. The unit contains one byte-identical copy per class
(`deleteObjectIfDeleting39`, `freeObjectOnDeleteFlag`..`7`, `freeWaterObjectOnDeleteFlag`,
`freeObjectWhenDeletingAndReturn`, ...). Class-specific ones differ:

- [destroySky](../src/auto/text_801F1C24_.c "[[destroySky]]") — clears the +0x3C alive flag, then frees when asked.
- [destroySpinList](../src/auto/text_801F1C24_.c "[[destroySpinList]]") — restores `spinListVtable`, frees the entry array (`freeNewArrayBlock`)
  when present, then frees the object when asked.
- [destroyXFader](../src/auto/text_801F1C24_.c "[[destroyXFader]]") — reinstalls `xFaderVtable`, then frees when asked.
- [\_\_dt\_\_Q28PSSystem7SeqHeapFv\_801F3460](../src/auto/text_801F1C24_.c "[[__dt__Q28PSSystem7SeqHeapFv_801F3460]]") — restores `sunVtable`, calls `setLightAmbientColor(-1, ...)`, then frees when asked.

## Draw helpers in the same unit

- [buildCameraBasis](../src/auto/text_801F1C24_.c "[[buildCameraBasis]]") — camera-facing orthonormal basis (right/up/forward) from the view matrix
  (`DrawList_getCurrentMatrix`), with an axis-aligned fallback when the cross product degenerates.
- [drawModelInstanceTree](../src/auto/text_801F1C24_.c "[[drawModelInstanceTree]]") / [drawModelInstanceTreeUnrolled](../src/auto/text_801F1C24_.c "[[drawModelInstanceTreeUnrolled]]") — in-order draw of a model-instance
  tree (node: +0 model handle, +4 left, +8 right), unrolled five levels deep.
- [drawCameraFacingBillboards](../src/auto/text_801F1C24_.c "[[drawCameraFacingBillboards]]") — camera-facing quad billboards: one of 32 sprite frames (8x4
  atlas) picked from the camera-to-position `atan2` angle, quad built from `billboardQuadIndices`
  and submitted as two triangles in mode 2.
- [updateSkyPlaneMask](../src/auto/text_801F1C24_.c "[[updateSkyPlaneMask]]") — the sky dome's 32 [[SkyPlane|direction planes]] (normal + covered angle,
  in a `SkyResource` at +0x2C, byte-swapped by [byteSwapSkyPlanes](../src/auto/text_801F1C24_.c "[[byteSwapSkyPlanes]]")): a plane counts when the
  camera view axis is nearer its normal than `cos(baseAngle + plane->angle)`; the plane mask goes
  to `MRModel_SubmitInstanceAt` with the sky matrix (position kept on the camera).
- [submitSpinTransforms](../src/auto/text_801F1C24_.c "[[submitSpinTransforms]]") — per spin-list entry (object id, position, base 3x3 matrix, spinRate):
  build a Y rotation by `spinRate * getGameTimeSeconds()`, combine it with the base matrix and
  submit the 3x4 transform as the object's draw transform.
- [sunByteSwap](../src/auto/text_801F1C24_.c "[[sunByteSwap]]") / [flareSourceByteSwap](../src/auto/text_801F1C24_.c "[[flareSourceByteSwap]]") / [swapTwoDwordByteOrder](../src/auto/text_801F1C24_.c "[[swapTwoDwordByteOrder]]") — big-endian→host byte
  swaps of serialized TMH param fields; the raw 16-byte value field of a TMH render-parameter
  block is at +0x2C ([getTMHParamValueField](../src/auto/text_801F1C24_.c "[[getTMHParamValueField]]")).

*Evidence: all cited functions are matched (byte-identical C) except where noted; the spin-list
constructor lives in an unmatched function of the same unit.*
