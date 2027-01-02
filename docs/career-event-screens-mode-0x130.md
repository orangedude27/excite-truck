# Career event screens (mode 0x130)

# Career event screens (mode 0x130)

The career/event menu flow lives in `src/auto/text_8027D264_.c`.

## Entry points

- [runCareerScreen](../src/auto/text_8027D264_.c "[[runCareerScreen]]")(screenIndex) is the mode wrapper: it sets `gModeSwitchBusy`, switches the game to `MODE_CAREER` (unloading/reloading mode resources when a different mode was active), runs [runEventScreen](../src/auto/text_8027D264_.c "[[runEventScreen]]") with `getPlayerGroupSlot` as the list-builder callback and the given `screenIndex`, then restores the mode that was active on entry. A second wrapper for the same task uses a different builder callback (the event-path group list) and the same mode 0x130.

## The screen task

[runEventScreen](../src/auto/text_8027D264_.c "[[runEventScreen]]")(listBuilder, screenIndex) loops the whole screen until the menu is cancelled:

1. Seeds the player's driver/vehicle/track parameters from car def 0 (`getCarDef`, `getVehicleByIndex`) and builds the event list through the `listBuilder` callback.
2. `selectMenuItemValue` (in `src/auto/text_8027E908_.c`) drives the menu over a 0x14-byte `options` buffer: it writes the chosen entry's key into `menuValue` and returns nonzero while an entry is selected.
3. For the chosen entry it resolves the default vehicle (`resolveDefaultVehicle`), applies driver selection, and runs the contest (`runContestEvent`) into a 0xB0-byte result buffer, with `gRankOverride` set from the selected sub-entry's rank value.
4. If the contest produced results (`resultBuf[2] > 0`), it updates career results (`updateCareerResults`), rebuilds the event list, and shows reward banners: newly unlocked vehicles (`isUnlockableWithinLimits` before/after the event), pending car unlocks (`isCarUnlockPending`), and achievements (`fillAchievementCounterValuesThunk` into a 3-int array, `buildAchievementBannerRows`, `finalizeAchievementsThunk`). Banner entries are collected in a record-list handle from `constructChassisList(2)` (`add`/`setSlot(count()-1, msg)`/`release(1)`); `buildAndPlaySequenceBuffer` plays them back.
5. After the event it re-reads the selected item/sub states and writes "newly set" flags into `options[0..0x12]` (state delta at `options+4`, selected key at `options+8`, per-field before/after comparisons), so the next menu pass can mark entries as newly completed. Then `saveGameNow`.

## Related pieces

- [createRecordCollection](../src/auto/text_8027D264_.c "[[createRecordCollection]]") builds the unlock/chassis record handle used by reward displays: it counts qualifying unlockable entries (`getUnlockableEntry`, `findRecordByName`, `isCarUnlockableAllowed`, `isUnlockableWithinLimits`, record field `+0xA0` bit 1) and adds pending-unlock and career-completed rows.
- The event-entry list is a C++ object with virtual `getCount`/`getItem`; items have sub-entries whose virtual slots report the menu key (0x20), state (0x28), rank override (0x38) and completion flags (0x40/0x48). [areAllListEntriesValid](../src/auto/text_8027AD4C_.c "[[areAllListEntriesValid]]") checks every item's valid() slot (0x20).
- Mode switching helpers: `gModeSwitchBusy`, `getGameMode`, `loadModeResourcesThunk`, `unloadModeResources`, `MODE_CAREER`.
