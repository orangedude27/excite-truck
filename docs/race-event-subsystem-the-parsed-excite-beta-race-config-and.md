# Race-event subsystem: the parsed excite_beta_race config and the event-id tables

# Race-event subsystem

The game's race/track "events" come from two tables, both handled in the unit at `src/auto/text_80007D94_.c`.

## The parsed config: `gRaceEvents`

[loadRaceEventTable](../src/auto/text_80007D94_.c "[[loadRaceEventTable]]") parses the `excite_beta_race` config (strings from `sExciteBetaRaceStrings`) into the global `gRaceEvents`, a `RaceEventTable`: up to 0x28 entries of 0xC bytes each — `{name, displayString, environ}` — with the entry count at +0x1E0 and the owning config object at +0x1E4. Only items whose name matches the "track" filter are collected; past 0x28 entries the game panics. The finished table is sorted by entry name with [compareRaceEventNames](../src/auto/text_80007D94_.c "[[compareRaceEventNames]]") (a case-insensitive `stricmp` comparator).

Lookup helpers read the table by index or name:

- [getRaceEventCount](../src/auto/text_80007D94_.c "[[getRaceEventCount]]") — how many entries the parsed table holds.
- [getRaceEventName](../src/auto/text_80007D94_.c "[[getRaceEventName]]") — entry `index`'s name string, or `"invalid"` when out of range.
- [findRaceEventIndex](../src/auto/text_80007D94_.c "[[findRaceEventIndex]]") — index of the entry whose name matches (case-insensitive), else -1.
- [getEventDisplayName](../src/auto/text_80007D94_.c "[[getEventDisplayName]]") and [getEventEnvironName](../src/auto/text_80007D94_.c "[[getEventEnvironName]]") — the display (offset +4) and environ (offset +8) fields of the entry found by the caller's name lookup. Both are declared with `(void)` parameters even though the caller's name argument is forwarded in r3 to `findRaceEventIndex`; the declarations match the original code shape.

## The static event-id table: `gEventNameTable`

`gEventNameTable` is a separate, compile-time table of `EventNameEntry` rows `{eventId, name, displayName}`, terminated by a zero id. Three lookups scan it:

- [getEventNameById](../src/auto/text_80007D94_.c "[[getEventNameById]]") — name for an id (panics via `s_cantFindEventTypeMsg` when absent).
- [getRaceEventDisplayName](../src/auto/text_80007D94_.c "[[getRaceEventDisplayName]]") — display name for an event type id, falling back to `"unknown"`.
- [findEventIdByName](../src/auto/text_80007D94_.c "[[findEventIdByName]]") — id for an identifier string; logs and returns 0 when absent.

## Lifecycle

[initRaceEventSubsystem](../src/auto/text_80007D94_.c "[[initRaceEventSubsystem]]") parses the config, then runs controller/arcade bootstrap; [shutdownRaceEventSubsystem](../src/auto/text_80007D94_.c "[[shutdownRaceEventSubsystem]]") releases mode resources, resumes the alarm thread and frees the config. [releaseRaceEventConfig](../src/auto/text_80007D94_.c "[[releaseRaceEventConfig]]") releases the config object held at `gRaceEvents+0x1E4` and clears the pointer.

## Related: race entry lists

The race-entry list builders live in `src/auto/text_80009D70_.c`: [copyRaceEntryKeys](../src/auto/text_80009D70_.c "[[copyRaceEntryKeys]]") copies key pairs from a save/config block into the race-state list at `raceState+0x20`, then [buildRaceEntryList](../src/auto/text_80009D70_.c "[[buildRaceEntryList]]") fills each entry's name/driver/vehicle fields from the car and vehicle tables, marks second-half entries as spectators (flag 0x1000 at `raceState+0x3E8`) and appends per-vehicle "Trailer" entries (flag 0x400).
