# Contest high-score records: the stat-record table, lookup and ranking

# Contest high-score records

The stats unit keeps one high-score table per save slot inside the global
`gStatBuffer`. Each contest gets a `struct StatRecord` (0x74 bytes, 0xF0 of
them per slot): the contest's interned name at +0x00, the record id at +0x04,
up to five ranked `struct StatEntry` results from +0x08 (name, key, value1,
score, and a packed vehicle/entry reference word), the entry count at +0x6C
and an in-use flag at +0x70.

## Finding and creating records

[findOrCreateContestRecord](../src/auto/text_8001B9D4_.c "[[findOrCreateContestRecord]]") is the single lookup path: it computes the slot's
record table at `gStatBuffer + slot*0xDAC4 + 0x6E04` (or `+0x36B10` for the
negative "default" slot), scans the 0xF0 records for a matching id and name
(case-insensitive `stricmp`), and returns the first free record it passes. With
the create flag it logs the "Stats: creating a new high score list for %s"
message (`s_creatingHighScoreListMsg`), clears and initialises the first free
record (interning the name through the slot's string archive, `gStatArchiveDesc`),
and panics with "Stats: didn't find an empty slot for %s!"
(`s_noEmptyStatSlotMsg`) when the table is full.

Read-only callers ([getContestEntryCount](../src/auto/text_8001B9D4_.c "[[getContestEntryCount]]"), [getContestSubEntry](../src/auto/text_8001B9D4_.c "[[getContestSubEntry]]")) pass the
create flag clear, so a missing record simply yields 0.

## Ranking

[insertContestRankingEntry](../src/auto/text_8001B9D4_.c "[[insertContestRankingEntry]]") is the write path: it finds/creates the record
for the contest named by [getContestName](../src/auto/text_8001B9D4_.c "[[getContestName]]") (a property query on the global
contest table entry), then asks [findContestRankInsertIndex](../src/auto/text_8001B9D4_.c "[[findContestRankInsertIndex]]") where the new
result belongs. The list runs from the highest `key` down, and within one key
from the best `score` down — but "excite" contests (`CONTEST_TYPE_EXCITE`,
ranked by a finish time) are smaller-is-better, every other contest type is
larger-is-better. Only the best five entries are kept; the shifted-out entries
are memmoved down and the new entry is written at its rank. Each entry's
vehicle/flag reference is packed by [packEntryRef](../src/auto/text_8001B9D4_.c "[[packEntryRef]]") into one word and decoded
again by [splitEntryRefWord](../src/auto/text_8001B9D4_.c "[[splitEntryRefWord]]"). [getContestRankIndex](../src/auto/text_8001B9D4_.c "[[getContestRankIndex]]") exposes the same
insertion index (5 when the contest has no record) for callers outside the unit.
