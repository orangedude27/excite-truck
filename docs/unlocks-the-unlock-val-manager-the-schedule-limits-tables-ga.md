# Unlocks: the unlock.val manager, the schedule/limits tables, gating and car-unlock status

The unlock subsystem decides which cars, schedule entries and other extras the player may see or use, driven by a property file and two in-memory tables. Its home is `main/auto/text_80018B70_` (plus the tiny reputation registrar in `main/auto/text_80197B0_`).

## Loading: [initUnlocks](../src/auto/text_80018B70_.c "[[initUnlocks]]")

`initUnlocks` loads the unlock/properties manager (`gUnlockableProperties`, "sUnlockManager") from **common.res/unlock.val** via `getValueFile`, then builds two tables and clears the reset-request flag:

1. [collectScheduleUnlockables](../src/auto/text_80018B70_.c "[[collectScheduleUnlockables]]") walks the manager's items; every item whose name matches "schedule" appends a 20-byte `UnlockableEntry` — category (`"type"` key), name (`"name"` key), points value (`"points"` key), a cleared flag byte, and the collection index — to the shared `gUnlockableTable`, which is then sorted by [compareUnlockableEntries](../src/auto/text_80018B70_.c "[[compareUnlockableEntries]]") (value ascending, collection index as stable tiebreaker).
2. `fn_80018CCC` walks the items whose name matches the limit-group string and builds `sUnlockableLimits`: one 16-byte record per limit name — `{name, lowerBound, upperBound, value}` — where the two bounds come from the item's typed properties and the value from its `"type"`-group value. Records are appended by name (name lookup is `stricmp`).

`shutdownUnlockManager` releases the value file and clears the pointer.

## Gating: [isUnlockableAllowed](../src/auto/text_80018B70_.c "[[isUnlockableAllowed]]")

`isUnlockableAllowed(category, itemName)` answers whether an entry is currently allowed:

- If a quit/reset is requested (`gResetRequested`), everything is allowed.
- The comparison "mode" is the current player's lifetime score achievement (car category, via `readCurrentPlayerScore`) or the per-player unlock mode (all other categories, via `getUnlockModeForPlayer`).
- It scans `gUnlockableTable` for an entry whose name and category both match; if found and its points value ("rank") is above the mode and its flag byte is 0, the entry is denied (0); otherwise allowed (1). Entries not in the table are allowed.

`getMaxExcitePoints` looks the "MAX_EXCITE_POINTS" entry up in the same table and returns its value, panicking with a not-found message when absent.

## Limits and car-unlock status

`sUnlockableLimits` records back the requirement checks: [getUnlockableValue](../src/auto/text_80018B70_.c "[[getUnlockableValue]]") returns a record's value field (+0xC), `getUnlockableLimits` returns its two bound fields, and [isUnlockableWithinLimits](../src/auto/text_80018B70_.c "[[isUnlockableWithinLimits]]") is true when either bound is met by the matching achievement stat totals (`getAchievementStatTotalThunk` with counter 0 = lower, 1 = upper), or when a reset is requested; an unknown key answers 0.

[CheckCarUnlockStatus](../src/auto/text_80018B70_.c "[[CheckCarUnlockStatus]]") (thunked as `isCarUnlockPending`) walks the schedule table: for every "CAR"-category entry whose limits value is non-zero, if the requirement is *not* within limits the check returns 0 (something still blocking); otherwise 1. The game-loop/menu units poll it (with `isResetPending`/`isQuitOrResetRequested`) through `isUnlockSubsystemBusy` to know when a car-unlock screen or quit is pending.

## Counters and messages

Two int counters live in the "other_unlockables" group of the manager: [getCareerCompletedChassisCount](../src/auto/text_80018B70_.c "[[getCareerCompletedChassisCount]]") ("career_completed_chassis") and [getAllExtremesChassisUnlocked](../src/auto/text_80018B70_.c "[[getAllExtremesChassisUnlocked]]") ("all_extremes_chassis"); both answer 0 when the manager or group/key is missing. `fn_8001931C` picks a localized status string for a limit item — "past end", "in range" or "not reached" — and `displayCarUnlockStatusMessage` / `showCareerCompletedCarUnlock` show the car-unlock status messages via `getLocalizedText`.

The nearby reputation unit (`main/auto/text_80197B0_`) is separate and small: `registerReputationRecord`, `getReputationRating` and `shutdownGameReputation` manage the player's reputation rating records.
