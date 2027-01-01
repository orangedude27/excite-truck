# RNG: seven subtract-with-borrow state blocks

# RNG: seven subtract-with-borrow state blocks

The game's randomness comes from seven independent state blocks at 0x804223F8
(`gRngStateBuffer`, seven `RngState` entries of `RNG_STATE_SIZE` = 0x19C bytes each).

Each `RngState` (see `src/auto/text_80129C24_.c`) holds:
- `initialized` (0x000): set once the table has been filled,
- `table[97]` (0x004): floats in [0,1),
- `acc`, `lag`, `wrap` (0x188..0x190) and two cursors `index0`, `index1` (0x194/0x198).

## Initialization

[initAllRngSlots](../src/auto/text_80129C24_.c "[[initAllRngSlots]]") calls [initRngSlot](../src/auto/text_80129C24_.c "[[initRngSlot]]") for slots 0..6; [initRngSlot](../src/auto/text_80129C24_.c "[[initRngSlot]]") seeds each slot with
the fixed pair 0x5AC2/0x43DB via [initRngStateBlock](../src/auto/text_80129C24_.c "[[initRngStateBlock]]"). [seedRngSlot](../src/auto/text_80129C24_.c "[[seedRngSlot]]") is the alternate path:
when the debug override [isDirectToTrackOptionSet](../src/auto/text_80019898_.c "[[isDirectToTrackOptionSet]]") is on it forces seeds 0x29885B/0x1A5A7D,
otherwise it logs the pair with `Abend_Log` ("seed[%d]: %d, %d"), then re-initializes.

[initRngStateBlock](../src/auto/text_80129C24_.c "[[initRngStateBlock]]")(state, seedA, seedB) derives four hash registers a,b,c,d from the two
integer seeds using `fmod` (MSL fmod thunked to `__ieee754_fmod`), then fills the 97-slot
table: for each slot i it runs 24 rounds where each round advances the hash (a,b,c <- b,c,m
and d <- (53d+1) mod mD) and adds weight 0.5^(k+1) to the slot's total when the test
`fmod(d*m, mTest) >= 32` passes. Finally it sets the subtract-with-borrow stage:
`acc = 362436/2^24`, `lag = 7654321/2^24`, `wrap = (2^24-3)/2^24`, cursors `index0 = 96`,
`index1 = 32`, and marks the block initialized.

## Menu-startup reseed of slot 6

At the end of `InitGameMenuSubsystems` (game_menu_init), [seedRngFromStartupCalendar](../src/game/game_menu_init.c "[[seedRngFromStartupCalendar]]") reads
the console startup clock with `KERNEL_ReadStartupCalendar` and re-seeds RNG slot 6 from four
16-bit date/time halfwords: two are scaled (×43200, ×3600, ×60 — day/minute-style time units)
and combined with XORs and the other halfwords shifted left 8 into the two integer seeds passed
to [seedRngSlot](../src/auto/text_80129C24_.c "[[seedRngSlot]]"). Menu randomness therefore varies with the system clock. The function then
draws `randomInt(6, 10)` and probes size-texture names from a table (the `resourceExists`
checks after the first are stubs whose result is unused).

## Drawing

[nextRngFloat](../src/auto/text_80129C24_.c "[[nextRngFloat]]") is the subtract-with-borrow step: delta = table[index0] - table[index1],
wrapped into [0,1) if negative; both cursors decrement and wrap back to 96; then
`acc -= lag` (wrapped with `wrap` if negative); the result is `delta - acc` wrapped into [0,1).
The two cursors start 64 apart (96 and 32) with table size 97, so this is a classic
subtract-with-borrow generator over floats.

Convenience wrappers over slot `slot`:
- [randomInt](../src/auto/text_80129C24_.c "[[randomInt]]")(slot, range) = `range * nextRngFloat` clamped below `range` (so rounding can
  never reach `range`),
- [randomIntInRange](../src/auto/text_80129C24_.c "[[randomIntInRange]]")(slot, min, max) = `min + randomInt(slot, max - min)`,
- [randFloatInRange](../src/auto/text_80129C24_.c "[[randFloatInRange]]")(slot, minValue, maxValue) = `minValue + (maxValue - minValue) *
  randomInt(slot, 100000) / 99999`.

## Hooks

[initRandomAndResources](../src/auto/text_80129BD4_.c "[[initRandomAndResources]]") re-seeds the seven blocks at start of run; [rngFrameEndHook](../src/auto/text_80129C24_.c "[[rngFrameEndHook]]") is
the matching end-of-frame hook called from `AppMain` (a no-op in this build).
