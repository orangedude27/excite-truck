# Collision shape creation (RING, TUBE, SPHR, BOX, polyvol)

# Collision shape creation

The static-object spawner in `text_801F7A0C` creates collision shapes from a spawn point.
It switches on `*(spawn + 0x15c) - 6` (allowed types masked by `0x12319`) and calls one
creator per shape type; anything else panics via `Abend_Panic`. The returned object is
then linked into the stage's static object list with [createStaticObject](../src/auto/text_801F7A0C.cpp "[[createStaticObject]]") and its
vtable slot 4 (`vt[0x10]`) is invoked with the spawn's `+0x154` pointer.

## Creator dispatch

| type | creator | shape | heap label |
|---|---|---|---|
| `vv == 0` or `9` | [createBoxShape](../src/auto/text_801F7A0C.cpp "[[createBoxShape]]") | box, 0x38 bytes | `sWallvolShapeName` ("ewcv:wallvol") |
| `vv == 3` | [createRingShape](../src/auto/text_801F7A0C.cpp "[[createRingShape]]") | ring, 0x2C bytes | "ewcv:ringvol" |
| `vv == 4` | [spawnPolyvolEffect](../src/auto/text_801F7A0C.cpp "[[spawnPolyvolEffect]]") | effect, 0xE0 bytes | "ewcv:polyvol" |
| `vv == 8` | [fn\_801FC048](../src/auto/text_801F7A0C.cpp "[[fn_801FC048]]") | sphere, 0x54 bytes | `lbl_8033B54C` |
| `vv == 16` | [createTubeShape](../src/auto/text_801F7A0C.cpp "[[createTubeShape]]") | tube, 0x2C bytes | "ewcv:tubevol" |

## Common shape layout

All shapes are allocated with [operatorNew](../src/auto/text_801281A0_.c "[[operatorNew]]")(size, heapLabel) and share a header; the
0x2C-byte ring/tube header is spelled out as `struct VolumeShape` in the source next to
[createTubeShape](../src/auto/text_801F7A0C.cpp "[[createTubeShape]]"), and [createBoxShape](../src/auto/text_801F7A0C.cpp "[[createBoxShape]]") spells out the 0x38-byte box header as
`struct BoxVolumeShape`:

- `+0x00` vtable — first set to `sBaseShapeVtable`, then overwritten with the
  subclass vtable (`sRingShapeVtable`, `sTubeShapeVtable`, `sSphrShapeVtable`,
  `sBoxShapeVtable`).
- `+0x04`, `+0x08`, `+0x0C` — zeroed (id/list fields; `+0x0C` later holds the
  instance's matrix handle).
- `+0x10` radius: `50000.0f` for ring, tube and box, `lbl_80563010` (= 50000.0f) for
  the sphere.
- `+0x14` factor: `1.0f` for ring/tube, `lbl_80563014` (= 0.2f) for sphere/box,
  and 0.2f for the tree-volume tube built by [createTreeVolumeTube](../src/auto/text_802BC334_.c "[[createTreeVolumeTube]]").
- `+0x18` fourcc tag: `"TUBE"` (`0x54554245`), `"RING"` (`0x52494E47`),
  `"SPHR"` (`0x53504852`), `"BOX "` (`0x424F5820`).
- `+0x1C` zero, `+0x20` segment count = 100.
- `+0x24`, `+0x28` — the two curve parameters. The spawner copies them from the
  spawn point's `+0x58` (x) and `+0x5C` (y), plus `+0x60` (z) for the box.

The tube's `+0x28` is not just a centre value: [updateShapeTransform](../src/auto/text_80198F14.cpp "[[updateShapeTransform]]") reads it as the
volume's length scale and offsets the instance position along the instance's own axis by
`±(+0x28)`, which is why the curve parameters are also what [createTreeVolumeTube](../src/auto/text_802BC334_.c "[[createTreeVolumeTube]]")
scales from its curve record.

Shape-specific extras:

- Box ([createBoxShape](../src/auto/text_801F7A0C.cpp "[[createBoxShape]]")): the box header adds `+0x2C` half-extent Z, `+0x30` bound
  radius and `+0x34`. The spawn's three size floats are each halved (`0.5f`) into
  `+0x24/+0x28/+0x2C`, and `+0x30` stores `0.2f + mslSqrt(x² + y² + z²)` computed in
  double. The same header shape is built inline by `setupBoxCollisionVolume`, which
  takes half-extents straight from its descriptor instead of halving spawn sizes.
- Sphere ([fn\_801FC048](../src/auto/text_801F7A0C.cpp "[[fn_801FC048]]")): zero-initializes `+0x28`..`+0x50` (matrix/offset fields);
  on allocation failure it calls [addOffsetVector](../src/auto/text_80198F14.cpp "[[addOffsetVector]]") instead of returning 0.
- Polyvol ([spawnPolyvolEffect](../src/auto/text_801F7A0C.cpp "[[spawnPolyvolEffect]]")): not a primitive shape; allocates a 0xE0-byte
  "ewcv:polyvol" effect and builds its POLY records from the tag list at
  `spawn + 0x58` via `fn_801A324C`.

## Notes

- The fourcc at `+0x18` is little-endian stored, so it reads as the tag written
  backwards in a big-endian view (e.g. `0x54554245` = "TUBE").
- [createTubeShape](../src/auto/text_801F7A0C.cpp "[[createTubeShape]]") and [createRingShape](../src/auto/text_801F7A0C.cpp "[[createRingShape]]") differ only in vtable, heap label and
  fourcc; the ring writes its curve parameters after the subclass vtable store, the tube
  before (statement order forced by the matching).
- Each creator's `operatorNew` label is a debug source name, not a resource path: the box
  passes "ewcv:wallvol", so the box collision volume is referred to as a wall volume in
  the allocation log.
