# Per-car callbacks: the per-frame near-object list and the callback registry

Several gameplay subsystems need, every frame, a list of the cars/objects near the players. The race unit (src/auto/text_802875B8_.c) provides this through three pieces:

## The callback registry

[registerCarCallback](../src/auto/text_802875B8_.c "[[registerCarCallback]]") appends a callback pointer to the global callback list (the .bss array `gCallbackList` at lbl_804B31E0) and advances the module's callback count `gCarCallbackCount`. Systems register during their init: [waterSplashCallback](../src/auto/text_8029C1C4_.c "[[waterSplashCallback]]") (water splashes), [updateCarSmokeEffects](../src/auto/text_802888D8_.c "[[updateCarSmokeEffects]]"), [updateRaceEffectEntries](../src/auto/text_80297D5C.cpp "[[updateRaceEffectEntries]]"), [emitWheelTrailEffectsPerFrame](../src/auto/text_802A1590.cpp "[[emitWheelTrailEffectsPerFrame]]"), and a few other per-frame updaters.

## Building the near-object list

[sortCarsByPlayerDistance](../src/auto/text_802875B8_.c "[[sortCarsByPlayerDistance]]") runs first each frame. For every car snapshot in the car snapshot pool (descriptor `carSnapshotPoolDesc`: record base at +0, active count at +4; each record is 0x160 bytes, position at +0x24) it computes the minimum speed-scaled squared distance to any racer's entry position — distance × playerSpeed² — and writes a 0x10-byte record `{snapshot, carIndex, bestDistance, flag}` into `carDistanceRecords`. The flag marks whether the car is *not* the racer being compared (or that racer's entry is flagged). The records are then qsorted by distance (scaled by sDistanceSortScale in [CompareCarDistanceRecords](../src/auto/text_802875B8_.c "[[CompareCarDistanceRecords]]")), nearest first.

The record layout is described as `NearObject` in src/auto/text_8029C1C4_.c: object pointer, object index, scaled squared distance, and the flag.

## Dispatch

[runCarCallbacks](../src/auto/text_802875B8_.c "[[runCarCallbacks]]") loops over the registered callbacks and calls each one as `callback(carDistanceRecords, activeCount)`. [startupGameSubsystems](../src/auto/text_802875B8_.c "[[startupGameSubsystems]]") calls it once per frame right after [sortCarsByPlayerDistance](../src/auto/text_802875B8_.c "[[sortCarsByPlayerDistance]]").

Callbacks read the list read-only: e.g. [waterSplashCallback](../src/auto/text_8029C1C4_.c "[[waterSplashCallback]]") reports each object closer than maxSplashDistance (2500.0), moving faster than minSplashSpeed (2.5) and still flagged, to the water pools, shallow-water areas and splash emitters.
