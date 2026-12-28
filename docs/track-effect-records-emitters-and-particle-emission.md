# Track effect records, emitters and particle emission

The game's track-side effects (boost flames, sparks, glows) are driven by two parallel registries filled at scene load from script objects, then consumed every frame by the effect system.

## Registration

[registerTrackEffect](../src/auto/text_8029F03C_.c "[[registerTrackEffect]]") takes a script object and fills the next 0x78-byte row of `gTrackEffectTable` (count in `gTrackEffectCount`): the effect id (`obj->getId`), the effect name copied into `gEffectNameTable` as 0x24-byte rows, per-property scalars (radius at +0x40, alpha scale at +0x44, packed colour at +0x4C, +0x50, direction vec at +0x54..0x5C), and two sub-records initialised by `initTrackEffectEmitter` (+0x60) and `initTrackEffectChunk` (+0x6C).

[registerNamedObject](../src/auto/text_8029F03C_.c "[[registerNamedObject]]") does the same for emitters: it looks the object's name up in `gEmitterNameTable` (0x24-byte rows, count `gEmitterNameCount`) and allocates a 0x34-byte entry from `gEmitterRecordAllocator` holding the emitter id (+0), position (+4..+0xC), direction (+0x10..+0x18 and +0x1C..+0x24), a bool flag (+0x2E) and the id of the track effect with the same name (`findTrackEffectIdByName`, +0x28). So an emitter and a track effect are linked by name.

## Emission

Events carry an `EffectEventParams`: emitter position (`values[0..2]`), direction (`values[3..5]`), a `spawnKind` short (+0x18) and an `effectId` int (+0x1C). [handleEffectEvent](../src/auto/text_8029F03C_.c "[[handleEffectEvent]]") (event type 10) and [dispatchEffectRecord](../src/auto/text_8029F03C_.c "[[dispatchEffectRecord]]") look the `effectId` up with `findTrackEffectRecord`; the former also advances the copied position by the record's step vector per burst.

[computeEffectEmitParams](../src/auto/text_8029F03C_.c "[[computeEffectEmitParams]]") turns one `gTrackEffectTable` row plus the event's params into emit params: particle count, spawn point (event position + row's +12..14 offset), end direction (scaled by the row's factors at +15..16) and jitter ranges. `width = min(1.0, row[1] * |direction|)` scales count and jitter.

Two consumers:

- [emitEffectParticles](../src/auto/text_8029F03C_.c "[[emitEffectParticles]]") loops `count` times, jitters start/end points around the emitted point (`randFloatBetween`) and calls the object's emit method: jittered spread (`emitEffectEntryJittered`) or full spread (`emitEffectEntryFullSpread`) chosen by the row's flag at +0x68, using the spawned handle at +0x64.
- [spawnEffectObject](../src/auto/text_8029F03C_.c "[[spawnEffectObject]]") loops the same way but hands each jittered start/end pair to the effect object's spawn method (vcall 4, with the `spawnKind`); the end point also gets the row's +0x74 offset.

## Screen glow

[addEffectGlowToScreenFlash](../src/auto/text_8029F03C_.c "[[addEffectGlowToScreenFlash]]") runs per view: for every racer it measures the squared distance (via `PSVECDotProduct`) from the racer's draw-list slot position (+0x24) to the effect point (event position + record position); inside `radius`, it blends the record's alpha-scaled colour into that racer's screen-flash colour.

All of this lives in `src/auto/text_8029F03C_.c`; the per-frame update is `updateTrackEffects` (virtual `Update` on each row's +0x70 object).
