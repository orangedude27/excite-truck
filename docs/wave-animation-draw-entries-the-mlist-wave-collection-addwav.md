# Wave animation draw entries: the mlist wave collection (addWaveDrawEntry / drawFlaggedWaveModels)

# Wave animation draw entries

A small drawing system in the material-list draw-helper file (`main/auto/text_801F1C24_`) that
draws models with a bone-wave animation whose speed comes from the effect-parameter files.

## The collection object

[addWaveDrawEntry](../src/auto/text_801F1C24_.c "[[addWaveDrawEntry]]") keeps one collection per owner object, at `owner+4`. The collection is a
0x108-byte heap object (allocation tagged with `gWaveCollectionAllocLabel`, vtable
`gWaveEntryCollectionVTable`) holding 16 entries of 16 bytes each, starting at offset 0, with
the entry count at `+0x104`. On first use the collection is created and registered with the
material list through [MlistAddDrawEntry](../src/game/mlist.c "[[MlistAddDrawEntry]]").

Each entry:

| offset | field |
| ------ | ----- |
| +0x00 | unused (entry 0's slot is the vtable) |
| +0x04 | model instance id (from `modelSpec+4`) |
| +0x08 | draw object id (flagged via [MlistIsObjectFlagged](../src/game/mlist.c "[[MlistIsObjectFlagged]]")) |
| +0x0C | wave speed along u (`"u_speed"`) |
| +0x10 | wave speed along v (`"v_speed"`) |

## Filling the wave speeds

[addWaveDrawEntry](../src/auto/text_801F1C24_.c "[[addWaveDrawEntry]]") defaults both floats to 0, then looks up the effect-parameter object named
at `modelSpec+0x2C` with [findParamObject](../src/auto/text_802AE2E0_.c "[[findParamObject]]") (which dispatches over the parsed value-file
objects: trkefx.val, sh_trkefx.val, race.res/efx.val). If found, its vtable+0x4C named-float
getter reads two keys — `gWaveSpeedKeyU` (`"u_speed"`, → +0x0C) and `gWaveSpeedKeyV`
(`"v_speed"`, → +0x10). The strings are the global data labels the two keys point at.

## Drawing

[drawFlaggedWaveModels](../src/auto/text_801F1C24_.c "[[drawFlaggedWaveModels]]") walks the entries; for each one flagged in the draw context it scales
the two floats by the game time (`getGameTimeSeconds`), wraps each with `fmod(x, sWaveAnglePeriod)`
(`lbl_80562FA0`), queues the pair through `queueBoneVec3Thunk(low, highPhase, lbl_80562FA8)` to
get a wave handle, and submits the instance with `MRModel_SubmitInstanceAt(entry[1], identity
matrix, waveHandle, -1)`. [clearDrawFlagIfFacingCamera](../src/auto/text_801F1C24_.c "[[clearDrawFlagIfFacingCamera]]") clears an entry's flag once its object
([isObjectFacingAwayFromCamera](../src/auto/text_801F1C24_.c "[[isObjectFacingAwayFromCamera]]")) is no longer facing away from the camera.

*Evidence: all cited functions are matched (byte-identical C).*
