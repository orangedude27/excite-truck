# Material sets and object spawners (ObjectSetPlacer / ObjectPlacer)

A *material set* turns a model's materials into weighted object-spawn lists used by the effect system.

[buildMatListFromModel](../src/auto/text_802B1CE0_.c "[[buildMatListFromModel]]") walks a model's materials ("mat1", "mat2", ... until the model has none), allocates a 0x454-byte **ObjectSetPlacer** per material (operator-new source label "ObjectSetPlacer") and registers the finished list in the global material-set table (`gMaterialSetRegistry`).

[constructObjectSetPlacer](../src/auto/text_802B1CE0_.c "[[constructObjectSetPlacer]]") builds one ObjectSetPlacer:
- seeds a 128-entry tie-break order array with 0..127 and Fisher-Yates shuffles it ([shuffleIntArray](../src/auto/text_802B1CE0_.c "[[shuffleIntArray]]"));
- reads the material's **"clumpy"** config flag (sdata string, getBool, default 1) into +0x04/+0x05 — 0 means "shuffle the finished spawn list";
- walks the material's sub-items and converts every one whose name is **"object"** ([isMaterialItemObject](../src/auto/text_802B1CE0_.c "[[isMaterialItemObject]]")) into an **ObjectPlacer**: 0x2A8 bytes, source label "ObjectPlacer", appended to a 16-slot item vector at +0x408 ([appendMaterialItemEntry](../src/auto/text_802B1CE0_.c "[[appendMaterialItemEntry]]")).

[constructObjectPlacer](../src/auto/text_802B1CE0_.c "[[constructObjectPlacer]]") reads each item's config: **"model"** name (getText; "nul" means no model), **"weight"** (getInt, default 1) stored at +0x00, radius min/max floats, the item's name text at +0x2A4, loads the named model and registers its texture slot (panicking via `Abend_Panic` on failure), and fills 16 ten-float spawn transforms at +0x18 (random radius in [min, max), random angle, cosine/sine rows).

[buildObjectSpawnList](../src/auto/text_802B1CE0_.c "[[buildObjectSpawnList]]") then expands the weighted ObjectPlacers into the placer's 0x80-entry spawn list (+0x208): it sums the weights, randomly decrements weights until the total fits 128 slots, then gives each item a share proportional to its weight (interleaved by the shuffled tie-break order, 0 filler entries between shares). If the clumpy flag is 0 the list is Fisher-Yates shuffled ([shuffleSpawnList](../src/auto/text_802B1CE0_.c "[[shuffleSpawnList]]")); otherwise the grouped order is kept. The material's index within the model is stored at +0x00.
