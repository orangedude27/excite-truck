# Event paths: bracket records, event_goal children and the cleared/reached flags

# Event paths: bracket records, event_goal children and the cleared/reached flags

The race-clearing "event path" (career path and challenge path) is built from two
`.val` value files — `ep_career.val` (path type 0) and `ep_chal.val` (path type 1) — and
queried at runtime through a single manager, `gEventPathOracle`
(allocated 0xB020 bytes by the oracle constructor, freed again in the `destroyEventPathOracle`
counterpart). [registerEventPathFile](../src/auto/text_8027AD4C_.c "[[registerEventPathFile]]") loads both files into it.

## Value-file items are called "bracket"

The value-file loader [loadValueFileIntoTable](../src/auto/text_8027AD4C_.c "[[loadValueFileIntoTable]]") is generic: for every item of the file whose
type name is `"bracket"` it appends a record of stride **0x1F4** to the table and calls
[loadBracketRecord](../src/auto/text_8027AD4C_.c "[[loadBracketRecord]]") on it; a record whose load returns 0 is removed again by copying the last
record over it and shrinking the count (the `volatile` count field is what makes MWCC keep that
store/load order).

[loadBracketRecord](../src/auto/text_8027AD4C_.c "[[loadBracketRecord]]") fills one record from the item's attributes and children
(`BRACKET_OFF_*` macros in `src/auto/text_8027AD4C_.c`):

| offset | macro | contents |
|---|---|---|
| +0x04 | `BRACKET_OFF_VALID` | valid flag (returned to the loader) |
| +0x08 | `BRACKET_OFF_ITEM` | the value-file item |
| +0x0C | `BRACKET_OFF_IDENTIFIER` | the item's `"identifier"` value |
| +0x10 | `BRACKET_OFF_NAME` | the item's `"bracket_name"` value — the bracket id used by the queries below |
| +0x14 | `BRACKET_OFF_CONTEXT` | [getContestContextValue](../src/auto/text_8027AD4C_.c "[[getContestContextValue]]") at load time |
| +0x18 | `BRACKET_OFF_GOAL_LIST` | pointer to the goal list, entries of **0x3C** bytes (`GOAL_ENTRY_SIZE`) |
| +0x1C | `BRACKET_OFF_GOAL_COUNT` | goal count (`volatile`) |
| +0x18C | `BRACKET_OFF_STATUS_TEXT` | status text buffer, 0x64 bytes, filled by [getEventPathStatusText](../src/auto/text_8027AD4C_.c "[[getEventPathStatusText]]") |
| +0x1F0 | `BRACKET_OFF_CLEARED` | bracket cleared |
| +0x1F1 | `BRACKET_OFF_REACHED` | bracket reached |
| +0x1F2 | `BRACKET_OFF_ALL_GOALS_MET` | every goal's own `check()` returned true |
| +0x1F3 | `BRACKET_OFF_UNLOCKED` | the bracket has an unlock difficulty |

The attribute names are read from one string pool, `gEventPathStringPool` (formerly
`lbl_80347A50`): `+0xCC` = `"difficulty"`, `+0xE0` = `"bracket_name"`, `+0xF0` = `"identifier"`
(the `ATTR_OFF_*` macros); the pool also holds `"event_goal"` at +0 and `"contest_name"` at
+0xC. If the item has a `"difficulty"` attribute and [getContestContextValue](../src/auto/text_8027AD4C_.c "[[getContestContextValue]]") is below that
difficulty index (as resolved by [findDifficultyByName](../src/auto/text_80204AA4_.c "[[findDifficultyByName]]")), the record is marked invalid before
anything else is read.

## Goals are "event_goal" children

The item's children are walked with the virtual `at(i)` accessor until it returns null, and each
one is loaded into the next 0x3C-byte goal entry by [loadEventGoalEntry](../src/auto/text_8027AD4C_.c "[[loadEventGoalEntry]]") — which checks the
child's type name is `"event_goal"`, then matches its `"contest_name"` against the global
contest table's scene objects and copies the contest id, the grade block, the grade and the
player's saved record into the entry. A child that fails is dropped exactly like a rejected
record.

With at least one goal present, the record asks the manager, by `"bracket_name"` id,
whether the bracket is cleared ([isEventPathBracketCleared](../src/auto/text_8027AD4C_.c "[[isEventPathBracketCleared]]")) and reached
([isEventPathBracketReached](../src/auto/text_8027AD4C_.c "[[isEventPathBracketReached]]")), ANDs every goal's `check()` into +0x1F2, formats the status
text with [getEventPathStatusText](../src/auto/text_8027AD4C_.c "[[getEventPathStatusText]]") and sets +0x1F3 when an unlock difficulty was found. With
no goals left the record is invalid.

## The manager's tables

`gEventPathOracle` keeps a goal table at +0xAF0C (count +0xAF10) of `EventPathRecord`
(stride 0xC: goal type, `"bracket_name"` id, the `"event_path"` scene object) filled by
[registerEventPathFile](../src/auto/text_8027AD4C_.c "[[registerEventPathFile]]"), and a parallel contest-event array (stride 0x14,
`ContestEvent`: event id = path type, contest id, parent field, `"contest_name"`, object) that
[fillContestEvent](../src/auto/text_8027AD4C_.c "[[fillContestEvent]]") fills and [findContestEvent](../src/auto/text_8027AD4C_.c "[[findContestEvent]]") searches by name at load time.

Lookup helpers: [getEventPathRecord](../src/auto/text_8027AD4C_.c "[[getEventPathRecord]]") / [findEventPathRecordByName](../src/auto/text_8027AD4C_.c "[[findEventPathRecordByName]]") find a goal record by
bracket name, [getEventPathRecordByIndex](../src/auto/text_8027AD4C_.c "[[getEventPathRecordByIndex]]") walks it; [initEventPathRecord](../src/auto/text_8027AD4C_.c "[[initEventPathRecord]]") is the small
record filler of the same family; [resetContainerEntries](../src/auto/text_8027AD4C_.c "[[resetContainerEntries]]") clears a container of 0x3C-byte
entries through [resetEffectEntry](../src/auto/text_8027AD4C_.c "[[resetEffectEntry]]").

**Caveat:** [loadValueFileIntoTable](../src/auto/text_8027AD4C_.c "[[loadValueFileIntoTable]]") and [registerEventPathFile](../src/auto/text_8027AD4C_.c "[[registerEventPathFile]]") are still unmatched
reconstructions in `src/auto/text_8027AD4C_.c`; the flow above is read from their source and
their calls, not from a byte-exact match.
