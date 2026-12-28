# Role entry table: the race role slots, their lon windows and start times

# Role entry table: the race role slots, their lon windows and start times

`roleEntryTable` (a `.data` global, `lbl_8042FEB0` in the raw dump) is the
game's table of race "roles" — per-role scheduling slots the AI/racer code
uses to spread roles over the course. Its 12-byte header is:

- `+0x00` entries pointer — at boot points at the table's own inline slots
  at `+0x0C` (8 slots × 0x14 bytes);
- `+0x04` entry count;
- `+0x08` capacity (8).

Each 0x14-byte entry ([initRoleEntries](../src/auto/text_80165970_.c "[[initRoleEntries]]") describes it as):

| offset | field | source |
|--------|-------|--------|
| +0x00 | `min_lon` | the role object's `"min_lon"` value |
| +0x04 | `max_lon` | `"max_lon"` value |
| +0x08 | half cycle | `"cycle_t"` / 2 |
| +0x0C | start time | `gameClock - rand(0 .. cycle_t)` |
| +0x10 | id | `-1` = free slot |

## Lifecycle

- **Boot.** [initRoleEntryTable](../src/auto/text_80167784_.c "[[initRoleEntryTable]]") (0x80167784, a `.ctors` unit init in
  `src/auto/text_80167784_.c`) points the header at its inline slots, zeroes
  the count, stores capacity 8, and registers the table with
  `__register_global_object(roleEntryTable, destroyRoleEntryTable,
  roleEntryTableDtorChain)` so its destructor runs at shutdown (see
  [Unit .ctors initializers and the static-destructor chain](unit-ctors-initializers-and-the-static-destructor-chain.md "[[page:unit-ctors-initializers-and-the-static-destructor-chain]]") for the
  registration system).
- **Fill.** [initRoleEntries](../src/auto/text_80165970_.c "[[initRoleEntries]]") walks a parameter list of virtual objects,
  keeps those named `"role"` (via `strRoleKey`), reads their
  `min_lon`/`max_lon`/`cycle_t` values and appends one entry each, with a
  randomized start time inside the current game-clock cycle and id `-1`.
- **Claim.** [claimFreeRoleEntry](../src/auto/text_80165970_.c "[[claimFreeRoleEntry]]") scans for the first entry with id
  `== -1`, stamps it with the caller's id and returns it (or NULL).
- **Re-randomize.** A reset path in `src/auto/text_80165970_.c` walks the
  count and gives every entry a fresh `startTime = gameClock -
  rand(lbl_8056189C .. scale * halfCycle)` and id `-1`, re-spreading the
  roles for a new run.
- **Teardown.** [destroyRoleEntryTable](../src/auto/text_801677DC_.c "[[destroyRoleEntryTable]]") (0x801677DC) zeroes the entry's
  three word fields and frees the object through the ring allocator when its
  `shouldDelete` argument is positive.

The same unit also holds the tutorial-progress adjustor and player-progress
helpers; the role table itself is the only global state it owns.
