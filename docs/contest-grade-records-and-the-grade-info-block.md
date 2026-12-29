# Contest grade records and the grade-info block

# Contest grade records and the grade-info block

A contest result is stored as a C++ "grade record" object with virtual accessors.
[readGradeInfoFromRecord](../src/auto/text_8001D7D8_.c "[[readGradeInfoFromRecord]]") (0x8001D8B4) reads that object into a plain 6-int
**grade-info block**:

- Slot 5 holds the player's **grade index** into the shared `gradeNames` table
  `{"S", "A", "B", "C", "D"}`. The record's grade-name string is fetched with the
  virtual `getString(key, fallback)` call, keyed by the ROM string at 0x802FDB44
  with fallback 0x802FDB54, then matched case-insensitively (`stricmp`) against
  `gradeNames`; if nothing matches, slot 5 defaults to 2.
- Slots 0–4 hold the **per-grade rank thresholds**, read with the virtual
  `getInt(gradeNames[j], -1)` for each grade letter (key = the letter itself,
  `-1` when absent). Slot 4 (the "D" threshold) is then cleared to 0.

[getGradeIndex](../src/auto/text_8001D7D8_.c "[[getGradeIndex]]") is the simple string→index lookup over the same `gradeNames`
table (0-based, `-1` when the name is not one of the five grades), and
[readGradeInfo](../src/auto/text_8001D7D8_.c "[[readGradeInfo]]") is a thin wrapper that calls `readGradeInfoFromRecord` and
returns the block it filled.

Small helpers used around grade/effect data in the same unit:
[initEffectDataBlock](../src/auto/text_8001D7D8_.c "[[initEffectDataBlock]]") fills a 5-entry data block with the `-1` "no entry"
sentinel, [findIndexWithinLimit](../src/auto/text_8001D7D8_.c "[[findIndexWithinLimit]]") returns the first of five values lying in
`[0, limit]` (or `-1`), and [getArrayElement](../src/auto/text_8001D7D8_.c "[[getArrayElement]]") is a plain array read.

*Guess:* slots 0–3 are the score thresholds a player must reach for grades
S/A/B/C in the contest ranking shown on the results screen; the exact meaning of
slot 4 being cleared is not confirmed.
