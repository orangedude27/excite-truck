# Rain: the rain system record, per-frame advection and drop sample generation

The rain effect (`gRainSystem`, sibling of the snow system on [Weather particles: the snow emitter record, frustum setup and per-frame culling](weather-particles-the-snow-emitter-record-frustum-setup-and.md "[[page:weather-particles-the-snow-emitter-record-frustum-setup-and]]")) is one weather-particle record driven once per frame by [updateWeatherEffects](../src/auto/text_802A4A50_.c "[[updateWeatherEffects]]") → `fn_802A6A7C` and drawn by [drawRainParticles](../src/auto/text_802A4A50_.c "[[drawRainParticles]]").

## The rain record

Reading `fn_802A6A7C`, `fn_802A6F70`, [generateFrustumEffectSamples](../src/auto/text_802A4A50_.c "[[generateFrustumEffectSamples]]") and [updateRainDepthRange](../src/auto/text_802A4A50_.c "[[updateRainDepthRange]]"), the record holds:

| offset | field |
| --- | --- |
| +0x00 | point buffer (`{x, y, z}` f32 triplets) |
| +0x04 | drop count |
| +0x08 | drop capacity (also the generation limit) |
| +0x10 | player/model id — the draw-list slot `getPlayerDrawListSlot` reads |
| +0x14 | tan(FOV/2), lateral spread per unit depth |
| +0x18 | nearest depth (near plane + 1) |
| +0x1C | farthest depth (larger quadratic root) |
| +0x20 | world position (3 x f32) |
| +0x2C | velocity / offset vector (3 x f32) |
| +0x38 | basis vector from the player's view rotation (3 x f32) |

## Lifecycle and depth band

`spawnRainSystem` allocates the system (`gRainSystem`) at weather intensity 1.0; [resetWeatherSystems](../src/auto/text_802A4A50_.c "[[resetWeatherSystems]]") re-inits it through `initRainEmitter`, which writes the effect's random-sample config (spread 1.0, primary range [0.5, kDefaultRangeMax], the rest zero) and then calls [generateEffectSamples](../src/auto/text_802A4A50_.c "[[generateEffectSamples]]") to fill the buffer with the plain uniform profile. Every frame `fn_802A6A7C` first calls [updateRainDepthRange](../src/auto/text_802A4A50_.c "[[updateRainDepthRange]]"), which rebuilds the depth band for the current player camera: **+0x14** = tan(fov/2), **+0x18** = near plane + 1, **+0x1C** = the larger root of a quadratic in `sum = near + far`, `-0.5·sum - 2·far·near` and `near·far/8 - 0.015·(viewportRight·4·near)·(far-near)/(2·tanHalfFov)`. (The snow effect takes the near root with different constants — same idea, different band.)

## Per-frame update — `fn_802A6A7C`

1. Takes the player's draw-list matrix through the model id at +0x10 and stores the view rotation applied to `(0, 1, 0)` into the basis vector at +0x38.
2. If `checkPlayerEntryFlags(model) == 0`: advects the existing drops with `fn_802A6F70` — it builds an offset from the caller's displacement plus the basis vector times the frame delta, adds it to each drop, keeps the drops whose depth is inside (+0x18, +0x1C) and whose lateral offsets stay inside `(0.25 + depth·tanHalfFov/aspect)`, and compacts the survivors, rewriting the count — then `fn_802A71C4` (now [generateFrustumEffectSamples](../src/auto/text_802A4A50_.c "[[generateFrustumEffectSamples]]")) refills the buffer up to capacity.
3. Otherwise the drops are respawned with the plain [generateEffectSamples](../src/auto/text_802A4A50_.c "[[generateEffectSamples]]") profile, and their velocity is the basis vector times 0.25.
4. Copies the matrix translation into the record's position (+0x20).

## Drop sample generation — [generateFrustumEffectSamples](../src/auto/text_802A4A50_.c "[[generateFrustumEffectSamples]]")

Companion of [generateEffectSamples](../src/auto/text_802A4A50_.c "[[generateEffectSamples]]") that keeps drops inside the camera frustum. While count < capacity it appends one `{x, y, depth}` per drop, the depth lerped over the depth band (+0x18..+0x1C), and the lateral terms are `depth · tan(fov/2) / aspect` (x) and `depth · tan(fov/2)` (y) times a random fraction, so the spread widens with depth. Two profiles are used, chosen by the record's vertical velocity (+0x34): a falling or level effect (`velZ >= -0.01`, constant `lbl_805648C4`) stays inside an oval derived from the +0x38/+0x3C basis terms, while a rising effect bends the depth distribution by `(t² - t)·-velZ`. [appendSampleVector](../src/auto/text_802A4A50_.c "[[appendSampleVector]]") is the shared store helper that also bumps the count.

## Draw — [drawRainParticles](../src/auto/text_802A4A50_.c "[[drawRainParticles]]")

With at least one drop, the pass lowers the LOD bias (`particleLog2Two`), opens a mode-2 draw on the record's texture handle and current matrix, starts a point batch over the record's position vector, pushes one quad per drop, and restores the normal mode and LOD bias.
