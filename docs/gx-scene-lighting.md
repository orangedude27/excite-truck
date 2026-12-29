# GX scene lighting

# GX scene lighting

Excite Truck shades the track with the Wii's GX two-color-channel pipeline: `GX_COLOR0` carries the unlit base and `GX_COLOR1` is lit by up to eight GX light objects kept in a pooled `.bss` array (`sLightObjs_802D18E8[8][0x40]`, one `GXLightObj` each, 0x40 bytes).

## Per-frame setup

[gxSetupSceneLights](../src/game/gx.c "[[gxSetupSceneLights]]") rebuilds the lights whenever the render pipeline is (re)applied — it runs from [gxApplyViewXform](../src/game/gx.c "[[gxApplyViewXform]]") when the pipeline mode is 4 and from the render-request applier:

- The light direction is the view direction: the translation column of `sViewFrom` minus that of `sViewTo`, normalised (length clamped to at least 0.001 so a degenerate look-at cannot divide by zero).
- If the scene light table (`gSceneLightCount` entries of 0x14 bytes: position, RGBA colour, scale) is non-empty, every entry is turned into a GX light object by [gxInitPointLight](../src/game/gx.c "[[gxInitPointLight]]").
- If the table is empty, one fallback light is used instead: its colour channels are scaled by its strength and its cone is 64.0 wide.
- The objects are then uploaded to the GX light channels starting at `GX_LIGHT1` with the SDK's `GXLoadLightObjImm` (immediate FIFO upload of one light object per channel bit), the channel count is set to 2, and `GXSetChanCtrl` enables `GX_COLOR1` with the accumulated light mask and specular attenuation; `GX_ALPHA1` stays disabled.

## Light object construction

[gxInitPointLight](../src/game/gx.c "[[gxInitPointLight]]") fills one `GXLightObj`: the entry's RGBA colour, a direction derived from the entry position and the frame direction (the SDK stores directional lights as a position pushed to infinity plus a unit direction), and a distance-attenuation cone whose spread scales with the entry's `scale`.

## Teardown

[GXResetSceneLightsPipeline](../src/game/gx.c "[[GXResetSceneLightsPipeline]]") is the pipeline's reset callback: it drops back to one unlit colour channel (`GXSetNumChans(1)`, `GX_COLOR1` disabled, no light mask) and clears the TEV swap selectors, so a scene without lights renders unlit.

The game-side deferred light state (position, colour, distance attenuation, channel material/ambient colours) is re-applied per frame from the scene struct in [gxSyncRenderState](../src/game/gx.c "[[gxSyncRenderState]]") when the light's `enabled` flag is set.
