# Car proximity table (proxer) and collision prediction

The game tracks how the racing cars relate to each other in a global pairwise table called the **proxer** (`defaultProxer` / `currentProxer`), built and torn down per race by [createProxer](../src/auto/text_801368F8_.c "[[createProxer]]") and [shutdownProxer](../src/auto/text_801368F8_.c "[[shutdownProxer]]").

## Data layout

- [buildProxerTable](../src/auto/text_801368F8_.c "[[buildProxerTable]]") allocates one `ProxPair` record per unordered car pair (`carCount * (carCount - 1) / 2`, each 0x2C bytes) plus one `ProxRow` per car, then [linkProxerRows](../src/auto/text_801368F8_.c "[[linkProxerRows]]") stores each pair's two car indices (`indexA` < `indexB`) and points all three relation planes of both cars' rows at the record (a car's own entries stay 0), so a car can look up its relation to any other car by index.
- A `ProxPair` holds: `near` (the cars are within the touch radius), `time` (seconds until they would meet), `hitA`/`hitB` (which car is about to be hit), the two car indices, and the deltas `distSq`, `dx`, `dz`, `dSpeed`, `dVelocity` (B minus A).
- A `ProxRow` holds the car's `x`, `z`, `speed`, `velocity`, an `active` flag and its state bits.

## Refreshing

[updateProxerCarEntry](../src/auto/text_801368F8_.c "[[updateProxerCarEntry]]") copies one car's live car object (reached through its deity slot's vtable) into its row, including a smoothed velocity field (previous value low-pass filtered by two constants); [resetProxerCarEntry](../src/auto/text_801368F8_.c "[[resetProxerCarEntry]]") additionally zeroes the smoothed fields. [refreshProxerTable](../src/auto/text_801368F8_.c "[[refreshProxerTable]]") refreshes every row and then recomputes every pair's `dx`/`dz`/`dSpeed`/`dVelocity` and `distSq` (via [recomputeProxPairDistSq](../src/auto/text_801368F8_.c "[[recomputeProxPairDistSq]]")) from the fresh rows. [relinkCurrentProxer](../src/auto/text_801368F8_.c "[[relinkCurrentProxer]]") rebuilds the pair links on demand; [setProxerRowActive](../src/auto/text_801368F8_.c "[[setProxerRowActive]]") toggles a row's active flag.

## Prediction pass

[updateProxPairPredictions](../src/auto/text_801368F8_.c "[[updateProxPairPredictions]]") walks all pairs and, for each:

1. Refreshes the pair's deltas from the two rows.
2. Computes `dz` (B's z minus A's), shrinking it by the touch radius when the gap exceeds the radius and neither car carries a state bit — this wraps the measured gap to the surface separation.
3. Marks the pair `near` when `|dz|` is under the touch radius and the two cars' collision shapes actually touch ([carsCollisionTouch](../src/auto/text_801368F8_.c "[[carsCollisionTouch]]"), which runs [separatingAxisTest](../src/auto/text_801368F8_.c "[[separatingAxisTest]]") in both directions using each car's model instance-group scale).
4. When both cars carry the predictive state bit and the pair is not already `near`, predicts the earliest meeting time along the dz axis: if the two cars' z-velocities share a sign ([valuesShareSign](../src/auto/text_801368F8_.c "[[valuesShareSign]]")), the closing speed is `sign * dVelocity`; the pair meets at `time = -(gap - radius) / closingSpeed` when that is below the maximum time or the gap is already inside the limit radius, and the flags `hitA`/`hitB` say which car the other is heading for. Otherwise (velocities diverging, or gap and velocity disagreeing in sign) the pair is flagged as meeting immediately with `time` from the average speed.

The league constants (touch scale, limit scale, max time, velocity floor, league radius from [getLeagueData](../src/auto/text_80137950_.c "[[getLeagueData]]")) come from the AI-league data block.

## Consumers

- [compareProxPair](../src/auto/text_801368F8_.c "[[compareProxPair]]") orders pairs for the AI: pairs where the context car is about to be hit first, then the `near` flag, then time-to-collision (equal within `timeEpsilon`). [sortProxerRowIndices](../src/auto/text_801368F8_.c "[[sortProxerRowIndices]]") / [proxerSortIndexArray](../src/auto/text_801368F8_.c "[[proxerSortIndexArray]]") run that comparator over a car's relation plane.
- [readProxPairDelta](../src/auto/text_801368F8_.c "[[readProxPairDelta]]") and [readProxPairSpeedDelta](../src/auto/text_801368F8_.c "[[readProxPairSpeedDelta]]") copy a pair's `dx`/`dz` or `dSpeed`/`dVelocity` into an output vector, flipping the sign when the pair is stored B-minus-A from the reading car's perspective (decided by the pair's index and the car's row flag).
- [predictTruckFutureX](../src/auto/text_801368F8_.c "[[predictTruckFutureX]]") extrapolates a car's future x as `row.x + meetingTime * row.speed`, where the meeting time comes from the car's own meeting data.

## Lifecycle notes

The `ProxPair` pool sits behind a 0x10-byte array-pool header (allocated with `constructNewArray`, freed with `freeNewArrayBlock`); the row table is a single `MemAlloc` block tagged "proxer tab" and the pairs "proxer delta.". [destroyProxerTable](../src/auto/text_801368F8_.c "[[destroyProxerTable]]") frees both, clears `defaultProxer`, and deletes the table itself when asked.
