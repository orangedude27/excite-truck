# Rain weather effect: samples, depth range and drawing

# Rain weather effect

The rain effect lives in `main/auto/text_802A4A50_` (the weather/effects unit) as a particle system object. Its fields are reused by several helpers with raw offsets: `+0x0` owned point buffer, `+0x4` live drop count, `+0x8` sample limit, `+0xC` texture handle, `+0x10` owning player id, `+0x14` lateral spread scale, `+0x18`/`+0x1C` nearest/farthest drop depth, `+0x34..0x40` misc scales.

## Lifecycle

- [initRainEmitter](../src/auto/text_802A4A50_.c "[[initRainEmitter]]") writes the random-sample config (spread = 1.0, primary range [0.5, `kDefaultRangeMax`], zero defaults) into the object and calls [generateEffectSamples](../src/auto/text_802A4A50_.c "[[generateEffectSamples]]") to fill the drops.
- [generateEffectSamples](../src/auto/text_802A4A50_.c "[[generateEffectSamples]]") fills entries while count (`+4`) < limit (`+8`): each drop gets a random primary depth in [`+0x18`, `+0x1C`], two lateral offsets in ±spread(`+0x14`)*primary, and is appended as a 3-float vector by `appendSampleVector`.
- [destroyRainSystem](../src/auto/text_802A4A50_.c "[[destroyRainSystem]]") releases the texture ref, frees the owned buffer (allocated with a 0x10-byte header) and optionally deletes the object.

## Camera-derived depth range

[updateRainDepthRange](../src/auto/text_802A4A50_.c "[[updateRainDepthRange]]") (called at the top of the per-object update `fn_802A6A7C`) recomputes the drop range from the owning player's camera settings: `+0x14 = tan(fov/2)` (lateral spread), `+0x18 = nearPlane + 1` (nearest drop), and `+0x1C = (-b + sqrt(b²-4·sum·c)) / (2·sum)` with `sum = near+far`, `b = -0.5·sum - 2·far·near` and `c` mixing `near·far/8` with a viewport-width/tan(fov) term — the farthest depth at which drops still fill the visible frustum. The player's fov/near/far/viewport come from the per-player 0xE0-byte config records via `getPlayerProgress`, `getPlayerNearPlane`, `getPlayerFarPlane` and `getPlayerViewportRect`.

## Culling and drawing

- `fn_802A6F70` walks the drop buffer and keeps only drops whose transformed position satisfies `+0x18 < z < +0x1C` and whose x/y stay inside radius cones `radius + z·speed`, compacting the buffer to the survivors.
- [drawRainParticles](../src/auto/text_802A4A50_.c "[[drawRainParticles]]") renders them: with at least one drop it applies the system's mode-2 draw record (texture at `+0xC`), emits one point-sprite quad per drop via `addBatchQuad` into a point batch centered on the system's vec, flushes the batch and restores the normal draw mode.
