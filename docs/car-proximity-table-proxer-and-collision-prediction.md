# Car proximity table (proxer) and collision prediction

The game tracks how the racing cars relate to each other in a global pairwise table called the **proxer** (`defaultProxer` / `currentProxer`), built and torn down per race by [createProxer](../src/auto/text_801368F8_.c "[[createProxer]]") and [shutdownProxer](../src/auto/text_801368F8_.c "[[shutdownProxer]]").

## Data layout

- [buildProxerTable](../src/auto/text_801368F8_.c "[[buildProxerTable]]") allocates one `ProxPair` record per unordered car pair (`carCount * (carCount - 1) / 2`, each 0x2C bytes) plus one `ProxRow` per car, then [linkProxerRows](../src/auto/text_801368F8_.c "[[linkProxerRows]]") stores each pair's two car indices (`indexA` < `indexB`) and points all three relation planes of both cars' rows at the record (a car's own entries stay 0), so a car can look up its relation to any other car by index.
- A `ProxPair` holds: `near` (the cars are within the touch radius), `time` (seconds until they would meet, 123.0 meaning "never"), `hitA`/`hitB` (which car is about to be hit), the two car indices, and the deltas `distSq`, `dx`, `dz`, `dSpeed`, `dVelocity` (B minus A).
- A `ProxRow` holds the car's `x`, `z`, `speed`, `velocity`, an `active` flag and its state bits.

## Refreshing

[updateProxerCarEntry](../src/auto/text_801368F8_.c "[[updateProxerCarEntry]]") copies one car's live car object (reached through its deity slot's vtable) into its row, including a smoothed velocity field (previous value low-pass filtered by two `.sdata2` constants: the per-frame step `sFrameDuration` ≈ 0.0166834 s used to turn the per-frame delta into a per-second rate, and the 0.8 smoothing factor `sVelocitySmoothing`); [resetProxerCarEntry](../src/auto/text_801368F8_.c "[[resetProxerCarEntry]]") additionally zeroes the smoothed fields. [refreshProxerTable](../src/auto/text_801368F8_.c "[[refreshProxerTable]]") refreshes every row and then recomputes every pair's `dx`/`dz`/`dSpeed`/`dVelocity` and `distSq` (via [recomputeProxPairDistSq](../src/auto/text_801368F8_.c "[[recomputeProxPairDistSq]]")) from the fresh rows. [relinkCurrentProxer](../src/auto/text_801368F8_.c "[[relinkCurrentProxer]]") rebuilds the pair links on demand; [setProxerRowActive](../src/auto/text_801368F8_.c "[[setProxerRowActive]]") toggles a row's active flag.

## Prediction pass

[updateProxerPairPredictions](../src/auto/text_801368F8_.c "[[updateProxerPairPredictions]]") walks all pairs and, for each:

1. Refreshes the pair's deltas from the two rows.
2. Computes `dz` (B's z minus A's). When the gap exceeds half the current time value's worth of travel (`|dz| > time * 0.5`) and neither row carries state bit 8, it is shrunk by one full `time` step in the direction of the gap — a wrap-around correction so the measured gap becomes the surface separation.
3. Marks the pair `near` when `|dz|` is under the touch radius and the two cars' collision shapes actually touch ([carsCollisionTouch](../src/auto/text_801368F8_.c "[[carsCollisionTouch]]"), which runs [separatingAxisTest](../src/auto/text_801368F8_.c "[[separatingAxisTest]]") in both directions using each car's model instance-group scale).
4. Only when the two rows share at least one state bit (`stateA & stateB != 0`) is a meeting predicted; every other pair gets `hitA = hitB = 0` and keeps `time = 123`. A pair that is already `near` is hit immediately (`hitA = hitB = 1`). When both cars' velocities share a sign ([valuesShareSign](../src/auto/text_801368F8_.c "[[valuesShareSign]]")) the pair is closing head-to-tail and the close rate is compared with the velocity floor:
   - `sign * dz > 0` (B ahead along the pair's direction): `time = -((sign * dz - leagueRadius) / (sign * dVelocity))`, stored with `hitA = 1` when it is under the maximum time or the gap is already inside the limit radius.
   - otherwise: `time = -((leagueRadius + sign * dz) / (sign * dVelocity))`, stored with `hitB = 1` under the same conditions.
   - a pair that is not closing fast enough is only flagged (`time = maxTime`) when it is already within the limit radius.
   When the velocities do *not* share a sign and `dVelocity` and `dz` disagree in sign, the cars are moving toward each other: `time = (|dz| - leagueRadius) / |dVelocity|` and both cars are flagged. Otherwise nobody is hit.

The league constants are f32 values in `.sdata2`: the touch radius is `2 * leagueRadius` (from [getLeagueData](../src/auto/text_80137950_.c "[[getLeagueData]]")), the limit radius `5 * leagueRadius`, the maximum predicted time is 8 s, the closing-speed floor `-8/9`, the half step 0.5 and the "never" time 123.

## Consumers

- [compareProxPair](../src/auto/text_801368F8_.c "[[compareProxPair]]") orders pairs for the AI: pairs where the context car is about to be hit first, then the `near` flag, then time-to-collision (equal within `timeEpsilon`). [sortProxerRowIndices](../src/auto/text_801368F8_.c "[[sortProxerRowIndices]]") / [proxerSortIndexArray](../src/auto/text_801368F8_.c "[[proxerSortIndexArray]]") run that comparator over one car's relation plane — the third plane of the car's row, at `rows + carIndex * rowStride + 0x18 + 8 * carCount` — and record the car in the table's `sortIndex`.
- The comparator is not passed as a plain function pointer: the global `sProxerSortSpec` holds `{0, -1, &compareProxPair}`, i.e. `compareProxPair` in MWCC's pointer-to-member-function form (adjustment 0, virtual index -1), and [proxerSortIndexArray](../src/auto/text_801368F8_.c "[[proxerSortIndexArray]]") invokes it through a pointer-to-member of a dummy `CompareObject`, which is why the sort helper is compiled as C++.
- [readProxPairDelta](../src/auto/text_801368F8_.c "[[readProxPairDelta]]") and [readProxPairSpeedDelta](../src/auto/text_801368F8_.c "[[readProxPairSpeedDelta]]") copy a pair's `dx`/`dz` or `dSpeed`/`dVelocity` into an output vector, flipping the sign when the pair is stored B-minus-A from the reading car's perspective (decided by the pair's index and the car's row flag).
- [predictTruckFutureX](../src/auto/text_801368F8_.c "[[predictTruckFutureX]]") extrapolates a car's future x as `row.x + meetingTime * row.speed`, where the meeting time comes from the car's own meeting data.

## Lifecycle notes

The `ProxPair` pool sits behind a 0x10-byte array-pool header (allocated with `constructNewArray`, freed with `freeNewArrayBlock`); the row table is a single `MemAlloc` block tagged "proxer tab" and the pairs "proxer delta.". The table object itself is a C++ `operatorNew` allocation tagged "Proxer" (`sProxerAllocTag`). [destroyProxerTable](../src/auto/text_801368F8_.c "[[destroyProxerTable]]") frees both blocks, clears `defaultProxer`, and deletes the table itself when asked.
