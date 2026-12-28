# GX transform records: per-draw view/state tokens

# GX transform records: per-draw view/state tokens

The GX draw layer selects the view transform for a draw call by a small integer **handle** into a
fixed table of transform records. Each record bundles a 3x4 transform with a snapshot of the
pending TEV-color/default-light state, so a draw site can queue its transform once and have the
renderer apply it later without touching globals at queue time.

## Table and allocation

[initGraphicsSubsystem](../src/game/gx.c "[[initGraphicsSubsystem]]") builds the table at startup: `gGxRecordTable` is an array of
**0x800 records of 0x4C bytes each** (`constructNewArray(buffer, gxBufferManagerNoopCallback, 0,
0x4C, 0x800)`) and `gGxRecordIndex` is a bump allocator reset to 0.

[gxAllocTransformRecord](../src/game/gx.c "[[gxAllocTransformRecord]]") takes a pointer to 12 floats — a 3x4 transform (3x3 rotation matrix
plus 3-float translation) — and:

- returns 0 (the **null handle**) when the bump index has reached 0x800;
- otherwise copies the 12 floats to record +0x00, snapshots the pending TEV state block
  `gPendingTevState` (the block [gxSetDefaultLightDirection](../src/game/gx.c "[[gxSetDefaultLightDirection]]") and [gxSetPendingTevColor1](../src/game/gx.c "[[gxSetPendingTevColor1]]")
  write: two RGBA colors at +0..8, light direction at +0xC, strength at +0x18) into record +0x30
  (9 bytes), +0x3C (direction) and +0x48 (strength), bumps the index, and returns the 1-based
  handle (`slot + 1`).

## Applying a record

[gxApplyTransformRecord](../src/game/gx.c "[[gxApplyTransformRecord]]") selects a record as the current view state and caches the last applied
handle in `gLastAppliedRecordHandle`, re-applying only when the handle changes:

- **handle 0**: writes an identity matrix (1.0 on the diagonal from `lbl_80564F8C`, 0.0 from
  `lbl_80564F88`) into `gViewMtx` and sets `gXformDirty`;
- **handle != 0**: copies the record's rotation/translation into `gViewMtx`, restores the
  record's light bytes/direction/strength into `gPendingTevState` and marks that block dirty
  (flag at +0x5C).

## Users

`MRModelSetTransform` is the one-line "queue then apply" pair:
`gxApplyTransformRecord(gxAllocTransformRecord(transform))`; `applyNullTransformRecord` applies
handle 0 to reset the view. `MlistSetObjectDraw` allocates one record per list object (unused
slots share a record built from fixed constants) and `submitSpinTransforms` feeds it per-object
Y-spin transforms; `MRModel_SubmitInstance*` does the same for model instances. Because the table
is only bump-allocated, handles are effectively frame-scoped tokens — the index is not reset
between draws, only at graphics init.
