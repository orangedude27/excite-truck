# Catch-up assist (AI rubber-banding)

# Catch-up assist

Excite Truck keeps the AI field near the player with a catch-up ("rubber-band")
system whose parameters come from the data file `catchup.val`.

## Parameters

[readCatchupParams](../src/auto/text_8013B7B4_.c "[[readCatchupParams]]") reads `catchup.val` and fills a 3x4 table (one row per
difficulty: Easy, Medium, Hard) with `begin_t`, `effect_t`, `speed_factor` and
`compare_car_pct` (scaled by the car count). [setupCatchupParams](../src/auto/text_8013B7B4_.c "[[setupCatchupParams]]") then
interpolates the neighbouring rows with the current stage's progress
(`getSceneState`/`getStageTableRow`) into `sCatchupParams`, rounds
`compare_car_pct` into `sCatchupCarLimit` — the number of AI cars the catch-up
pass compares, at least 1 and at most carCount-1 — and clamps the
`speed_factor` endpoint to at most `sDefaultCatchupValue` (1.0).

## Status record

`sCatchupStatus` is a small shared record:

| offset | meaning |
| ------ | ------- |
| +0x0 | catch-up score (float) |
| +0x4 | below-threshold flag (byte) |
| +0x8 | catch-up value (float, default 1.0) |
| +0xC | deity slot of the compared AI car (int) |

[resetCatchupStatus](../src/auto/text_8013B7B4_.c "[[resetCatchupStatus]]") resets it at race setup; [readCatchupScore](../src/auto/text_8013B7B4_.c "[[readCatchupScore]]") copies the
score out and returns the flag.

## Periodic update

[updatePeriodicTick](../src/auto/text_8013B7B4_.c "[[updatePeriodicTick]]") runs from the AI proximity update and calls
[updateCatchupStatus](../src/auto/text_8013B7B4_.c "[[updateCatchupStatus]]") every 8 ticks. That pass walks the AI cars from the top
rank down (at most `sCatchupCarLimit` of them, via `getDeitySlotForRank`); when
player 0's truck is ahead of the last one compared (the int at object +4), it
stores the ranking gap from [getDeitySlotRankGap](../src/auto/text_801B06D8_.c "[[getDeitySlotRankGap]]") in the record and sets the
flag when the gap falls below `sCatchupScoreThreshold` (1000.0).

[getDeitySlotRankGap](../src/auto/text_801B06D8_.c "[[getDeitySlotRankGap]]") orders two deity slots by their rank field (+0x8) and
returns a per-unit score times the progress difference (+0x14 minus a
+0x74 carry), or, when the ranks match, the magnitude of the slot-pair
distance from `fn_801365C4`.

## Catch-up value

When the flag is set, the score is turned into the catch-up value at +0x8: the
progress ratio `(score - begin_t) / effect_t` is clamped to [0, 1] and lerps
`sDefaultCatchupValue` toward `sCatchupParams[2]` (`speed_factor`). Otherwise
the value resets to the default. The value is what the rest of the game applies
to AI speed to pull the field toward the player.
