# Truck tuning parameter tables: normal, alternate (LFO) and dirty

# Truck tuning parameter tables: normal, alternate (LFO) and dirty

The car-physics unit `main/auto/text_8018185C_` keeps three float tables of truck
tuning constants in .bss, all filled once at startup by [initTruckTuningParams](../src/auto/text_8018185C_.c "[[initTruckTuningParams]]")
(from .sdata2 constants, then editable through debug float slider rows):

- `normalTruckParams[10]` — the "OK-landing" boost tuning: min air-time required,
  max landing speed, boost strength, boost time, boost time per air-time and the
  max boost time (slider names in [initTruckTuningParams](../src/auto/text_8018185C_.c "[[initTruckTuningParams]]")).
- `alternateTruckParams[16]` — the turbo/LFO-mode tuning: TEMP fade rates (ground/air),
  burn rate, boost strength, overheat time/braking/throttle/target speed and
  non-boost slowdown. The burn rate entry `[3]` is forced to 0 when the
  `unlimited_turbo` difficulty setting is on.
- `sDirtyTruckParams[8]` — the "dirty truck" table used while a truck carries its
  dirty flag; entries include the speed-blend base/target and a tuning-timer threshold.

## Who picks which table

`gLfoModeFlag` is set by [initVehicleAndAudioState](../src/auto/text_8018185C_.c "[[initVehicleAndAudioState]]") from bit 19 of the race-state
word (the AXFX LFO config mode). The small accessors then choose a value:

- [getDirtyScaledTruckValue](../src/auto/text_8018185C_.c "[[getDirtyScaledTruckValue]]") — truck field +0x2D8 times `sDirtyTruckParams[6]`
  when the truck's dirty flag (+0x259D) is set, else `normalTruckParams[6]`.
- [getLfoAwareTruckOffset](../src/auto/text_8018185C_.c "[[getLfoAwareTruckOffset]]") — truck field +0x2D0 plus `sDirtyTruckParams[7]`
  (dirty), `alternateTruckParams[13]` (LFO mode) or `normalTruckParams[7]`;
  callers scale the result by a fixed coefficient (e.g. 0.4444).
- [getLfoAwareTruckTuningValue](../src/auto/text_8018185C_.c "[[getLfoAwareTruckTuningValue]]") — `alternateTruckParams[14]` in LFO mode,
  else `normalTruckParams[2]`.
- [getLfoAwareTruckSpeedScale](../src/auto/text_8018185C_.c "[[getLfoAwareTruckSpeedScale]]") — `alternateTruckParams[15]` in LFO mode,
  else `normalTruckParams[3]`.

## The dirty-flag speed blend

[updateTruckDirtySpeed](../src/auto/text_8018185C_.c "[[updateTruckDirtySpeed]]") sets the truck's dirty flag (+0x259D) and rewrites its
speed (+0x258C): a base value built from truck[+0x2CC] × [getDirtyTruckBaseScale](../src/auto/text_8018185C_.c "[[getDirtyTruckBaseScale]]")
(`sDirtyTruckParams[3]`) × truck[+0x3A0] is blended toward `sDirtyTruckParams[0]`
by the caller's factor. [isTruckTuningTimerExpired](../src/auto/text_8018185C_.c "[[isTruckTuningTimerExpired]]") compares the truck's +0x2618
tuning timer against `sDirtyTruckParams[1]`; the flag is cleared again by the
reset/cleanup paths (e.g. text_8018BFA0_).

These tables are separate from the garage's per-car tunable block
([[page:garage-tuning-the-tunable-parameter-table-the-overlay-editor|garage tuning]]):
the tables are global physics constants, the tune block is the selected car's
player-editable values.
