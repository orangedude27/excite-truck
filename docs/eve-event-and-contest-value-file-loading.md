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

## The eve record, field by field (0x84 bytes)

[fillEveRecord](../src/auto/text_800126CC_.c "[[fillEveRecord]]") writes the record in this order; the offsets are the ones its code
uses, so a port can read a table slot directly:

| offset | contents |
| --- | --- |
| +0x00 | event id — its own index in `eveRecordTable`, or `-1-index` in `myoEveRecordTable` |
| +0x04 | league enum, resolved from the `league` element against the four league names ([getLeagueData](../src/auto/text_80137950_.c "[[getLeagueData]]")); 0 when the element is absent |
| +0x08 | track name, 0x20 bytes; panics when [findRaceEventIndex](../src/auto/text_80007D94_.c "[[findRaceEventIndex]]") does not know it |
| +0x28 | display name, 0x40 bytes — the `name2` element when present, else `name` |
| +0x68, +0x6C | the two sort keys [compareEveRecords](../src/auto/text_800126CC_.c "[[compareEveRecords]]") orders by (both set to 1 here) |
| +0x70 | number of contest entries this event appended (max 0x40, and at least 1) |
| +0x74 | car class, read from the element at `evesValStrings+0x18C` (`EVE_STR_CAR_CLASS_FIELD`) and resolved by [getCarClassTypeByName](../src/auto/text_8013C748_.c "[[getCarClassTypeByName]]"); 6 means "no chassis" and panics, an absent element means 1 |
| +0x78 | the event value: `kDefaultEveEventValue` (12.0f) |
| +0x7C | the prize-list node; each prize's chassis class is validated and at most 8 are allowed |
| +0x80 | the parsed source node (the value-file object) |

The value at +0x78 is the field [classifyCurrentEventValue](../src/auto/text_800126CC_.c "[[classifyCurrentEventValue]]") buckets: it passes it to
[classifyAboveThreshold](../src/auto/text_800126CC_.c "[[classifyAboveThreshold]]"), which returns 2 when it is above
`kEventValueClassifyThreshold` (16.0) and 1 otherwise.

## A contest entry (0x28 bytes of `contestEntryTable`)

One entry per `contest` child of an event, appended in child order:

| offset | contents |
| --- | --- |
| +0x00 | its index in the table |
| +0x04 | the owning event's id |
| +0x08 | the course's own event id (`findEventIdByName` of its `eve` element), which [getRaceEventDisplayName](../src/auto/text_80007D94_.c "[[getRaceEventDisplayName]]") turns into the display name |
| +0x0C | laps (`laps`, default 0) |
| +0x10 | a second count, read from the element at `evesValStrings+0x25C` (`EVE_STR_CONTEST_COUNT_FIELD`; default 8, panic above 8) — the element's own name is not yet identified |
| +0x14 | driver mask: the `evesValStrings+0x2C8` element (`EVE_STR_MASK_SOURCE_FIELD`), or `1 << (n-1)` when the `evesValStrings+0x250` element (`EVE_STR_DRIVER_BIT_FIELD`) gives a count, then OR-ed with the event's own mask and cleared by the `evesValStrings+0x3D0` element (`EVE_STR_MASK_CLEAR_FIELD`) |
| +0x18 | rounds (`rounds`, default 1) |
| +0x1C | purse (`purse`, default 1000) |
| +0x20 | the contest's value-file object |
| +0x24 | in-use flag: 1 while the entry holds a contest, cleared by [applyMyoEventCounts](../src/auto/text_800126CC_.c "[[applyMyoEventCounts]]") |

Both levels assert field absence with [assertEveFieldAbsent](../src/auto/text_800126CC_.c "[[assertEveFieldAbsent]]"), which panics with
`sEveFieldAbsentPanicMsg` when an element that must not appear (laps, drivers, purse,
league, date, time at event level; league, date, time at contest level) is present.

The string-pool offsets [fillEveRecord](../src/auto/text_800126CC_.c "[[fillEveRecord]]") uses (field names and panic messages into the
`evesValStrings` pool) are named `EVE_STR_*` constants above the function in
text_800126CC_.c; the names reflect each string's role, since the pool text itself is
not readable through the project's data tools.
