# Eve (event) and contest value-file loading

# Eve (event) and contest value-file loading

When the game loads a race mode's resources, [loadModeResources](../src/auto/text_800126CC_.c "[[loadModeResources]]") builds two parallel
tables of **eve** (event/cup) records and **contest** entries from the value-file objects:

- `eveRecordTable` — 0x84-byte records, count `eveCount`
- `myoEveRecordTable` — 0x88-byte records, count `myoEveCount`
- `contestEntryTable` — 0x28-byte contest entries, count `contestEntryCount`

## Flow

1. [loadModeResources](../src/auto/text_800126CC_.c "[[loadModeResources]]") resets the counters, registers the mode's resource objects and
   then calls [initEveValueFields](../src/auto/text_800126CC_.c "[[initEveValueFields]]") for each registered handle.
2. [initEveValueFields](../src/auto/text_800126CC_.c "[[initEveValueFields]]") walks a value-file object's child objects and compares each
   child's name against the sdata field-name strings:
   - `"include"` (`strEveFieldInclude`): the resource must be registered; its `name`
     element (`strEveFieldName`) is zeroed so it isn't loaded again.
   - `"eve"` (`strEveFieldEve`): if the child matches the current game mode
     ([fieldMatchesCurrentMode](../src/auto/text_800126CC_.c "[[fieldMatchesCurrentMode]]")), [fillEveRecord](../src/auto/text_800126CC_.c "[[fillEveRecord]]") appends a record to
     `eveRecordTable` and `eveCount` grows (max 0x23).
   - `"myo_eve"` (`strEveFieldMyoEve`): same, into `myoEveRecordTable` (record +0x84
     cleared), max 0x23.
   - the object named at `evesValStrings+0x524` becomes `selectedObject` when none set.
3. [fillEveRecord](../src/auto/text_800126CC_.c "[[fillEveRecord]]") memsets the record, stores its index (negative-and-complemented for
   myo records) and reads the table's elements by name — `league` (`strEveFieldLeague`),
   `track` (`strEveFieldTrack`), `name2`/`name`, `laps`, `drivers`, `purse`, `contest`,
   `rounds`, `date`, `time` — plus per-contest data, one contest entry per course.
4. [sortEveTables](../src/auto/text_800126CC_.c "[[sortEveTables]]") then orders both eve tables: by display order
   (`compareDisplayOrder`, child's `display_order` attribute, default 99) in game mode
   0x133, by the record's primary/secondary values (`compareEveRecords`) in mode 0x130,
   and remaps every contest entry's event index to the record's new sorted position.

Per-contest-entry display strings are formatted afterwards with `"%s: %s"`
(`strColonSpaceFormat`) when the mode info requests it.

The struct layouts (`EventRecord`, `ContestEntry`) are documented in the source of the
unit that reads them (text_8023B764_).
