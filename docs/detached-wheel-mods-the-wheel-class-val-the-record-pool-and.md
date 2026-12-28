# Detached wheel mods: the wheel class .val, the record pool and the LOD tables

# Detached wheel mods: the wheel class .val, the record pool and the LOD tables

Wheels are "detached" from the car mesh: each wheel is a named mod record with its own
models, loaded on demand and drawn as a separate instance. All of it lives in
`src/auto/text_801EFF4C_.c` (main/auto/text_801EFF4C_).

## The record pool

[initWheelModPool](../src/auto/text_801EFF4C_.c "[[initWheelModPool]]") allocates the pool of 8 records (0x138 bytes each) through the debug
allocator (`operatorNewArray`, tag "wheelmod class tab") into `wheelModTable`, with
`wheelModCount` as the fill count. Every record starts empty: no name, remap groups
2*i / 2*i+1, all LOD model handles and switch distances -1 (unset), counts 0.
[getOrCreateWheelMod](../src/auto/text_801EFF4C_.c "[[getOrCreateWheelMod]]") looks a name up case-insensitively (`stricmp`) and, when missing,
appends a record and calls [initWheelMod](../src/auto/text_801EFF4C_.c "[[initWheelMod]]") to fill it.

A record is a `WheelMod` (0xEC bytes: name[0x10], slow/fast remap group ids, tire/rim
radius, width, modelScale, up to 8 `WheelModLod` entries at 0x28, lodCount at 0xE8)
followed by a shadow `WheelLodTable` at 0xEC.

## initWheelMod: from "<class>.val" to models

[initWheelMod](../src/auto/text_801EFF4C_.c "[[initWheelMod]]") copies the class name (16 bytes), requires a registered "<class>.val"
resource (otherwise `Abend_Panic`), then:

- [readWheelModDimensions](../src/auto/text_801EFF4C_.c "[[readWheelModDimensions]]") reads "tire_diameter", "rim_diameter" and "width" (inches)
  from the "dimensions" sub-resource, converts to metres and stores them at 0x18/0x1C/0x20
  with modelScale 1.0 at 0x24.
- [readWheelModLods](../src/auto/text_801EFF4C_.c "[[readWheelModLods]]") parses lod0..lod7 of the "lod" sub-resource, each written
  "<distance> <flag>" ("12.5 y"): the distance is stored squared as `distSq`, the flag
  sets `yesFlag` when it contains 'y'; the first missing entry ends the table and a
  malformed entry is fatal ("wheelmod: bad lod entry in %s: %s").
- [loadWheelModels](../src/auto/text_801EFF4C_.c "[[loadWheelModels]]") loads every entry's left/right models, named after the resource's
  "base" value: "<base><lod><L|R>.mod", falling back to "<base><lod>.mod"; LOD 0 may
  additionally fall back to "<base>1<L|R>.mod" / "<base>1.mod" (borrowed). The
  "slow_remap" and "fast_remap" sub-resources register name-override records
  ([registerEntryNameOverrides](../src/auto/text_801EFF4C_.c "[[registerEntryNameOverrides]]")) into the record's two remap groups, and the models are
  created with `mrModelCreateFromPath`. When width != 0 the first model's X bounding-box
  extent scales the whole set (`modelScale = width / extent`).
- The optional "shadow" sub-resource fills the record's shadow LOD table via
  [loadWheelLodTable](../src/auto/text_801EFF4C_.c "[[loadWheelLodTable]]") (up to eight "<value><lod>.mod" models with squared switch
  distances, plus "dist" and "range" values, range default 500); without the key the
  table's count is zeroed.

## Wheel instances

A car's wheel is a 0x4C-byte `WheelInstance`: [createWheelObject](../src/auto/text_801EFF4C_.c "[[createWheelObject]]") allocates it from the
"wheel" pool and [constructWheelInstance](../src/auto/text_801EFF4C_.c "[[constructWheelInstance]]") attaches a mod record (via
[getOrCreateWheelMod](../src/auto/text_801EFF4C_.c "[[getOrCreateWheelMod]]")), car index and wheel slot 0..3 (slots 1 and 3 are mirrored) and
registers it in the (car, wheel) table `gWheelEntryTable` ([registerWheelEntry](../src/auto/text_801EFF4C_.c "[[registerWheelEntry]]")).
[initDetachedWheelInstance](../src/auto/text_801EFF4C_.c "[[initDetachedWheelInstance]]") is the front/rear wheel-buffer form: carIndex/wheelIndex -1
and `notRegistered` set so it never enters the table. [destroyWheelInstance](../src/auto/text_801EFF4C_.c "[[destroyWheelInstance]]")
unregisters a still-registered instance and frees it when doDelete > 0;
[destroyWheelInstanceAndFree](../src/auto/text_801EFF4C_.c "[[destroyWheelInstanceAndFree]]") / [destroyWheelInstanceKeepAllocated](../src/auto/text_801EFF4C_.c "[[destroyWheelInstanceKeepAllocated]]") are the two
wrapper modes.

Per frame [updateWheelEffectTransform](../src/auto/text_801EFF4C_.c "[[updateWheelEffectTransform]]") copies the source record's draw-state flags
(0..2, 3 hides the wheel, plus the 0x10 "spinning fast" bit when the source's field 0x30
exceeds 30.0), adds the tire radius to the position, transforms it by the car's matrix and
writes the spin angle.

## Shutdown

[resetWheelSubsystem](../src/auto/text_801EFF4C_.c "[[resetWheelSubsystem]]") re-runs [initWheelModPool](../src/auto/text_801EFF4C_.c "[[initWheelModPool]]") and clears `gWheelEntryTable`
([clearWheelEntryTable](../src/auto/text_801EFF4C_.c "[[clearWheelEntryTable]]")). [shutdownWheelMods](../src/auto/text_801EFF4C_.c "[[shutdownWheelMods]]") panics through
[assertWheelModsReleased](../src/auto/text_801EFF4C_.c "[[assertWheelModsReleased]]") if any wheel-entry slot is still allocated, then
[freeWheelMods](../src/auto/text_801EFF4C_.c "[[freeWheelMods]]") releases every loaded model (skipping -1 handles), frees the pool and
zeroes `wheelModTable`/`wheelModCount`.
