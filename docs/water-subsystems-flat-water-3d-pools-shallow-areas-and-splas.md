# Water subsystems: flat water, 3D pools, shallow areas and splash effects

The game's water lives in `main/auto/text_8029C1C4_.c` and has four cooperating parts, all set up by [initWaterSubsystems](../src/auto/text_8029C1C4_.c "[[initWaterSubsystems]]") at track load and torn down by [destroyWaterSubsystems](../src/auto/text_8029C1C4_.c "[[destroyWaterSubsystems]]") at shutdown:

## Flat water (the "flatwtr" model)

[loadWaterConfig](../src/auto/text_8029C1C4_.c "[[loadWaterConfig]]") opens the `flatwtr.mod` resource model (handle cached in `waterModelHandle`, -1 when absent) and reads two parameters from the `flat_water` interface's param object: `period` (default 2.0) and `amplitude` (default 0.025), handing them to the water-surface setters. [renderWater](../src/auto/text_8029C1C4_.c "[[renderWater]]") draws the model itself each frame via `DrawModelInstance` when the handle is valid. See also [Water reflection: the mirrored world matrix and the six-face env map](water-reflection-the-mirrored-world-matrix-and-the-six-face.md "[[page:water-reflection-the-mirrored-world-matrix-and-the-six-face]]").

## 3D water pools

[buildWaterPools](../src/auto/text_8029C1C4_.c "[[buildWaterPools]]") reads the `water3d.val` parameter file; each entry carries an `origin` (Vec3), `right`/`up` (Vec2) rectangle and a `texture_name`. Up to 8 pools are allocated (0x78 bytes each, alloc tag "water pool") from a shared defaults block (simulation values 0.25/0/0/0.9875/0.05/0.05, texture -1, bytes 0x20/0xE4) and stored in `waterPools`/`numWaterPools`. [checkWaterPoolSeparation](../src/auto/text_8029C1C4_.c "[[checkWaterPoolSeparation]]") panics ("water: pools are too close") at init if any two pool bounding spheres are closer than `kWaterPoolMinSeparation` (250). Per frame [WaterPool\_StepAll](../src/auto/text_8029C1C4_.c "[[WaterPool_StepAll]]") steps every pool when the frame delta is above epsilon; [renderWater](../src/auto/text_8029C1C4_.c "[[renderWater]]") additionally draws the surface grid of only the *nearest* visible pool (bounding-sphere distance minus spread). [destroyWaterPools](../src/auto/text_8029C1C4_.c "[[destroyWaterPools]]") frees them all.

## Shallow water areas

[loadShallowWaterAreas](../src/auto/text_8029C1C4_.c "[[loadShallowWaterAreas]]") reads the same origin/right/up rectangle keys from another VALT file (up to 16 areas, 0x44-byte texture-pattern-animation objects, alloc tag at base+0x11C) into `shallowWaterAreas`/`numShallowWaterAreas`. Each area near the camera gets its splash quads drawn in [renderWater](../src/auto/text_8029C1C4_.c "[[renderWater]]"); [destroyShallowWaterAreas](../src/auto/text_8029C1C4_.c "[[destroyShallowWaterAreas]]") frees them.

## Vehicle splash interaction

If any of the above is active, [initWaterSubsystems](../src/auto/text_8029C1C4_.c "[[initWaterSubsystems]]") registers [waterSplashCallback](../src/auto/text_8029C1C4_.c "[[waterSplashCallback]]") with the per-car callback system (see [Per-car callbacks: the per-frame near-object list and the callback registry](per-car-callbacks-the-per-frame-near-object-list-and-the-cal.md "[[page:per-car-callbacks-the-per-frame-near-object-list-and-the-cal]]")). Each frame the callback walks the sorted near-object list and, for every object closer than `maxSplashDistance` (2500), moving faster than `minSplashSpeed` (2.5) and still flagged, reports it to every water pool (`WaterPool_VehicleSplash`), every shallow area (`spawnWaterContactSplashesIfNear`) and, when the splash effect system is up (`isSplashSystemActive`), emits particles from the object (`emitWaterSplashes`).

The splash particle effect itself is created once by [createWaterSplashEmitter](../src/auto/text_8029C1C4_.c "[[createWaterSplashEmitter]]"): it looks up `splash_texture` and `shading` params on the `water` param object (defaults `splash.tex` and 0.75) and, if any water is present, fills a 0xA0-byte effect descriptor (mode 2, 512 emitters, rate 0.75) and spawns the `splash` effect through `createParticleEffect`, caching the handle in `waterSplashEmitter`; [destroyWaterSplashEmitter](../src/auto/text_8029C1C4_.c "[[destroyWaterSplashEmitter]]") releases it at teardown.
