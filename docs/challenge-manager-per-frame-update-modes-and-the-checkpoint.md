# Challenge Manager: per-frame update, modes and the checkpoint race

# Challenge Manager: per-frame update, modes and the checkpoint race

[updateChallengeManager](../src/auto/text_8013CB10.cpp "[[updateChallengeManager]]") (src/auto/text_8013CB10.cpp) runs once per frame for a Challenge
Manager record. The manager keeps its entry array pointer at `+0x98`, the entry count (as an
`int *`) at `+0x9C`, and the current mode at `+0x94`. The active entry index comes from a
ring buffer at `+0xC0` (`ZoneMasterRingBuf` nodes, read with `RingBufPeek`); out-of-range or
index 0 falls back to entry 0.

## Mode dispatch (switch on `+0x94`)

- **0 — off**: clears every entry's fields `+0x34`, `+0x35`, `+0x20`, `+0x38`, `+0x30` (and the
  `+0x24` byte flag of entry 0).
- **6 — checkpoint race** (see below).
- **1–5 — green-flag challenge variants**: each reads `getGreenFlagTimeRemaining()`, stores it
  into the car (`+0x18`), and drives the car's `+0x10` deadline field from entry/`getEntryInfoValue`
  data, zeroing it when the green-flag time is negative or past the entry's first value, or when
  the scene at `+0x90` is inactive (`isSceneActive`) or `hasElapsedAtLeastOneSecond` is false.
  Entry `+0x34` tracks the green-flag time while `+0x35` (greenFlagActive) is clear, and the
  modes differ in which info value (`getEntryInfoValue(entry, 0)` vs `..., 4)`) and which gate
  flag (`entryGateAlwaysOpen`, `sChallengeMode1GateOpen`, `sChallengeMode2GateOpen`,
  `sChallengeMode4GateOpen`, or none) gates `testCheckpointCrossing` before the deadline is
  zeroed. Mode 1 also runs a 5-second elapsed window built from `timeBonusDecayPerFrame` and
  `kZeroScalar`.
- **default**: `Abend_Panic` on `lbl_80493B6C`.

## Mode 6: checkpoint race

Requires a car at manager `+0x10` whose state `+0x14 == 1`. Entry values: `entry[0]` = goal
time, `entry[4]` = target lap count, `entry[8]` = laps completed. The car's lap time (`+0x1C`)
and lap counter drive `car[+0x10]` (next deadline): zeroed when the lap time exceeds the goal
time or the lap count passes the target, otherwise set to the goal time.

A "bonus bank" volume follows the car: `car[+0x24]` selects one of 8 rows (clamped) of
`bonusBankVolumeLevels` (4 floats each, added to `car[+0x25]` clamped 0..3); the bonus grows by
`k6Point75Seconds * bonusParams[+0x38]` (`gTimeBonusParams`, clamped to 0), feeds the volume
scaled by `kHalfScalar` (floored at 0), then decays per frame by `bonusParams[+0x38] / 100`
(floored at 0).

`getZoneState28Copy(self + 0x98)` is called every frame but its result is unused in the
matched code (a dead load kept for the original's schedule).

Entry-field semantics (`+0x30`..`+0x38`) beyond the above are inferred from the match; the
car-side fields (`+0x10`, `+0x14`, `+0x18`, `+0x1C`, `+0x24`, `+0x25`) are read/written here
and in `findCarNextCheckpoint`/`initCarEntryFromModel` (which also set `sChallengeMode6GateOpen`
and `entryGateAlwaysOpen`).
