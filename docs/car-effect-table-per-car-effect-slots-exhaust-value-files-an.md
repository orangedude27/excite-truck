# Car effect table: per-car effect slots, exhaust value files and model effect feature queries

# Car effect table: per-car slots, exhaust value files, effect feature queries

The car-effect system keeps one **0x28-byte slot per active car** in the global
`gCarEffectTable`. [initCarEffectTable](../src/auto/text_802875B8_.c "[[initCarEffectTable]]") builds it at startup from the real car
record count: each slot is zeroed by [constructCarEffectEntry](../src/auto/text_802875B8_.c "[[constructCarEffectEntry]]") and, when a car's
effect file resolves, filled by [loadCarEffectEntry](../src/auto/text_802875B8_.c "[[loadCarEffectEntry]]"), which formats the path
`"<car name>.car/efx.val"` (`kCarEffectPathFormat`), opens it with `getValueFile`
when `isResourceRegistered` accepts it, and stores the handle at offset 0.

## Slot layout and the exhaust item cache

A slot is `{ s32 handle; s32 items[8]; s32 count; }` (the `CarEffectItems` type).
[loadCarEffectItems](../src/auto/text_802875B8_.c "[[loadCarEffectItems]]") fills the item cache: it looks up `"exhaust1"` … `"exhaust8"`
in the slot's value-file archive with `findMRJTItemValue` (or the `"_20"` variants
when the car's flags carry bit `0x100000`), stopping at the first miss and keeping
the found count. [destroyCarEffectEntry](../src/auto/text_802875B8_.c "[[destroyCarEffectEntry]]") releases the handle and clears the slot
on teardown (`destroyCarEffectTable` destroys the whole array).

## Querying a car's effect data

[queryCarEffectItemValue](../src/auto/text_802875B8_.c "[[queryCarEffectItemValue]]") maps a slot pointer back to its car
(`(entry - gCarEffectTable) / 0x28`), takes the live render object from
`gCarEffectIdTable` (0 beyond the first 8 cars), resolves it with
`getRenderObjectModel` and forwards the item query. [getSceneObjectByName](../src/auto/text_802875B8_.c "[[getSceneObjectByName]]")
sanitizes a name (`' '` → `'_'`, via `copyLookupName`) into a 64-byte buffer and
asks a slot object's first virtual for the object that answers to it.

## Model effect features: named vectors

Two sibling queries reach into a scene object's model:

- [getModelEffectVector](../src/auto/text_802875B8_.c "[[getModelEffectVector]]") — model vtable slot 0 (`getFeature`) fetches the model's
  feature for a name; the feature's vtable slot 11 returns a **named vector**
  (`getNamedVector`). Used for emitter positions, e.g. the `"arm"` vector of an
  `"engine"` feature in [buildEngineSmokeTracks](../src/auto/text_802888D8_.c "[[buildEngineSmokeTracks]]") (engine smoke track table) and in
  the note-track entry builder in `text_80297D5C.cpp`.
- [getModelFeatureVector](../src/auto/text_802875B8_.c "[[getModelFeatureVector]]") — same feature query, but the feature's vtable slot 12
  returns the vector keyed by a second name (`"spread"` at the only known call
  site), offset by a base `Vec3i`.

Both panic with `"efx: this model doesn't support '%s'"` (`sModelNoFeatureMsg`,
through `Abend_Panic`) when the model or the feature is missing; the feature
argument is printed as a string, so features are identified by name.
