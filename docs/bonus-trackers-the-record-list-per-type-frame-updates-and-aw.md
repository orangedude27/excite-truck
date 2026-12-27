# Bonus trackers: the record list, per-type frame updates and award stats

# Bonus trackers

A "bonus tracker" counts the stunt/bonus events of one category (ring, crash, close call, spin, jump combo, air, drift, car hit, car throw) and turns them into score plus award-stat pushes. All trackers live in `src/auto/text_80157278.cpp`.

## The group

[BonusGroup\_create](../src/auto/text_80157278.cpp "[[BonusGroup_create]]") builds the group object: it installs the array-tracker vtable, sets up the tracker list at `+0x04` (`initTrackerArray`), creates the shared counter sound holder at `+0x50`, and then allocates and pushes **nine** trackers in this order: air ([AirTracker\_create](../src/auto/text_80157278.cpp "[[AirTracker_create]]")), drift ([DriftTracker\_create](../src/auto/text_80157278.cpp "[[DriftTracker_create]]")), close call (`CloseCallTracker_create`), spin (`SpinTracker_create`, `SpinTracker_create`), car throw ([ThrowTracker\_create](../src/auto/text_80157278.cpp "[[ThrowTracker_create]]")), jump combo ([JumpComboTracker\_create](../src/auto/text_80157278.cpp "[[JumpComboTracker_create]]")), car hit ([CarHitTracker\_create](../src/auto/text_80157278.cpp "[[CarHitTracker_create]]")), crash (`CrashTracker_create`) and ring (`RingTracker_create`). Each constructor installs the base tracker vtable first, zeroes the ten records, stores the config and course index and finally swaps in the type's own vtable. After creation every tracker gets its stunt table through [loadBonusStuntTable](../src/auto/text_80157278.cpp "[[loadBonusStuntTable]]"). The group is marked ready at `+0x54` and stores its course index at `+0x58`.

## What every tracker shares

The constructors all follow the same pattern, so the first `0x244` bytes are common:

| offset | meaning |
|---|---|
| +0x00 | vtable |
| +0x04 | course index (`m4`) |
| +0x08 | pointer to the record list |
| +0x0C | number of active records (`mCount`, start 0) |
| +0x10 | record capacity: always 10 (`getBonusTrackerRecordCount` returns `+0x0C`, `getBonusTrackerRecordCapacity` returns 10) |
| +0x14 | the ten `0x38`-byte records (ends at +0x244) |

A record holds three `s32` counters at `+0x00/+0x04/+0x08` and an `f32` value at `+0x0C`; resets such as [BonusTracker\_reset](../src/auto/text_80157278.cpp "[[BonusTracker_reset]]"), [RingTracker\_reset](../src/auto/text_80157278.cpp "[[RingTracker_reset]]") and `resetCarThrowBonusTracker` just zero those four words for every record.

Behind the records each type keeps its own tail, but the same roles recur: a level the progress has to pass (`+0x24C`), a gain that scales the record value (`+0x250`), a hold/combo window timer (`+0x254`), a stop flag or event id (`+0x26C`), three progress counters (`+0x25C`, `+0x260`, `+0x264`) and the instance whose progress is counted (`+0x268`).

## One frame

Each tracker type has its own frame update, and the group calls the one belonging to the type:

- [BonusTracker\_updateFromPlayer](../src/auto/text_80157278.cpp "[[BonusTracker_updateFromPlayer]]") — advances all three progress counters by `speed * 0.0166834` (one 60 Hz frame, `lbl_8056177C`), lets the type react to "level reached" and "progress updated", and emits the current record when the last one is reached.
- `BonusTracker_updateFromInput` — the same for input-driven types.
- [BonusTracker\_updateStandalone](../src/auto/text_80157278.cpp "[[BonusTracker_updateStandalone]]") — timer-driven variant with no player.
- [BonusTracker\_updateCountdown](../src/auto/text_80157278.cpp "[[BonusTracker_updateCountdown]]") — decays the window timer (`max(0, m254 - one frame)`), holds it at two frames (`lbl_8056179C` = 0.0333667) while the car is idle and the tracker still runs, then either scores the accrued multiplier or cancels the pending bonus.
- `updateBonusTracker` — the eight-slot variant used by the car-throw tracker: while the "any slot active" byte at `+0x2F0` is set it steps each `0x10`-byte slot at `+0x270` through a six-state machine (`+0x00` state, `+0x04` previous state, `+0x08` registered object id) keyed off the car's `+0x2620` state counter.
- [JumpComboTracker\_update](../src/auto/text_80157278.cpp "[[JumpComboTracker_update]]") — the jump-combo variant: accrues time at `+0x270` while the car's `+0x2620` state counter is positive, replays the record once per combo step (bumping the combo level `+0x274` and the pending count `+0x278`, reloading the combo window `+0x254` from `+0x250`), awards stat `0x50204` once the accrued time passes 0.8 s, then decays the window and scores.
- [updateTreeRunBonusTracker](../src/auto/text_80157278.cpp "[[updateTreeRunBonusTracker]]") — the tree-run variant: consumes the eight `{id, time, flag}` event slots at `+0x26C` (written by `recordTreeRunBonusEvent`), scoring at most one expired entry per frame and clearing the started latch `+0x2D1` after 10 s at rest.
- @updateDashBonusTracker and `updateTimedBonusTracker` — the dash and timed variants.

## Scoring and award stats

Scoring always ends in [finalizeBonusAccumulator](../src/auto/text_80157278.cpp "[[finalizeBonusAccumulator]]"): it multiplies the pending multiplier (`m25c`, kept at `1.0f` when idle) by the current record's value (`v18(v21())` of the tracker), applies the result through the type's `v33`/`v31` hooks, clears the pending count and puts the multiplier back to `1.0f`. The value it returns is what the frame update returns.

Award statistics are pushed with `pushAwardStatEvent(statId, objectIndex, count)` (which forwards to the stat system through [pushAwardStatEvent](../src/auto/text_801CB2D8_.c "[[pushAwardStatEvent]]") in `text_801CB2D8_.c`). Bonus trackers use two ids: `0x50204` for the combo/award counter and `0x48203` for the drift and close-call counters; the object index is always the tracker's `+0x04` word. `flushPendingBonusEvent` does the deferred form: when the event id at `+0x258` is set and the pending count at `+0x260` is positive, it pushes the event and clears the count. [JumpComboTracker\_settle](../src/auto/text_80157278.cpp "[[JumpComboTracker_settle]]") is the jump-combo teardown that flushes both the generic pending event and the combo count, then zeroes the combo fields.

## Event hooks

Types also take direct events besides the frame updates: `recordTreeRunBonusEvent` keeps a ring of eight `{id, time, flag}` entries to drop repeats within 5 s, `startTreeRunBonusTracker` latches the first frame the player moves, `setStopFlagOnEvent6` raises the `+0x26C` stop flag, and `isTreeRunBonusTrackerStarted` reads the latched flag. [BonusListenerList\_RemoveObject](../src/auto/text_80157278.cpp "[[BonusListenerList_RemoveObject]]") unregisters a listener object from the bonus listener list.

Basis: matched source of `src/auto/text_80157278.cpp` (`BonusGroup_create`, the `*_create` constructors, the update functions, `BonusTracker_reset`/`RingTracker_reset`/`resetCarThrowBonusTracker`, `finalizeBonusAccumulator`, `flushPendingBonusEvent`). The 0.8 s, 0.1 s, 10 s and two-frame constants were read from `.sdata2` (`lbl_805617A8` = 0.8, `lbl_805617A4` = 0.1, `lbl_805617A0` = 10, `lbl_8056179C` = 0.0333667, `lbl_8056177C` = 0.0166834).
