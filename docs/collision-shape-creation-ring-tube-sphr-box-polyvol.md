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
| `vv == 0` or `9` | [fn\_801FC12C](../src/auto/text_801F7A0C.cpp "[[fn_801FC12C]]") | box, 0x38 bytes | `lbl_8033B55C` ("ewcv:boxvol") |
| `vv == 3` | [createRingShape](../src/auto/text_801F7A0C.cpp "[[createRingShape]]") | ring, 0x2C bytes | "ewcv:ringvol" |
| `vv == 4` | [spawnPolyvolEffect](../src/auto/text_801F7A0C.cpp "[[spawnPolyvolEffect]]") | effect, 0xE0 bytes | "ewcv:polyvol" |
| `vv == 8` | [fn\_801FC048](../src/auto/text_801F7A0C.cpp "[[fn_801FC048]]") | sphere, 0x54 bytes | `lbl_8033B54C` |
| `vv == 16` | [createTubeShape](../src/auto/text_801F7A0C.cpp "[[createTubeShape]]") | tube, 0x2C bytes | "ewcv:tubevol" |

## Common shape layout

All shapes are allocated with [operatorNew](../src/auto/text_801281A0_.c "[[operatorNew]]")(size, heapLabel) and share a header:

- `+0x00` vtable — first set to `sBaseShapeVtable`, then overwritten with the
  subclass vtable (`sRingShapeVtable`, `sTubeShapeVtable`, `sSphrShapeVtable`,
  `sBoxShapeVtable`).
- `+0x04`, `+0x08`, `+0x0C` — zeroed (id/list fields).
- `+0x10` radius: `50000.0f` for ring/tube, `lbl_80563010` (= 50000.0f) for the
  sphere, and for the box the sphere radius scaled by `lbl_80563018` (half).
- `+0x14` factor: `1.0f` for ring/tube, `lbl_80563014` (= 0.2f) for sphere/box.
- `+0x18` fourcc tag: `"TUBE"` (`0x54554245`), `"RING"` (`0x52494E47`),
  `"SPHR"` (`0x53504852`), `"BOX "` (`0x424F5820`).
- `+0x1C` zero, `+0x20` segment count = 100.
- `+0x24`.. center/extent floats read from the spawn point: `+0x58` (x),
  `+0x5C` (y), and `+0x60` (z, box only).

Shape-specific extras:

- Box ([fn\_801FC12C](../src/auto/text_801F7A0C.cpp "[[fn_801FC12C]]")): extents are scaled by the half factor, and `+0x30` stores a
  derived radius `0.2f + mslSqrt(x² + y² + z²)` computed in double.
- Sphere ([fn\_801FC048](../src/auto/text_801F7A0C.cpp "[[fn_801FC048]]")): zero-initializes `+0x28`..`+0x50` (matrix/offset fields);
  on allocation failure it calls [addOffsetVector](../src/auto/text_80198F14.cpp "[[addOffsetVector]]") instead of returning 0.
- Polyvol ([spawnPolyvolEffect](../src/auto/text_801F7A0C.cpp "[[spawnPolyvolEffect]]")): not a primitive shape; allocates a 0xE0-byte
  "ewcv:polyvol" effect and builds its POLY records from the tag list at
  `spawn + 0x58` via `fn_801A324C`.

## Notes

- The fourcc at `+0x18` is little-endian stored, so it reads as the tag written
  backwards in a big-endian view (e.g. `0x54554245` = "TUBE").
- [createTubeShape](../src/auto/text_801F7A0C.cpp "[[createTubeShape]]") and [createRingShape](../src/auto/text_801F7A0C.cpp "[[createRingShape]]") differ only in vtable, heap label and
  fourcc; the ring writes its center floats after the subclass vtable store, the tube
  before (statement order forced by the matching).
