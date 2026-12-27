# Stat memory-card section: buffer layout, keyed records and pointer relocation

# Stat memory-card section

The statistics subsystem ([initStatSaveSystem](../src/auto/text_8001B9D4_.c "[[initStatSaveSystem]]")) allocates one
`0x3E7D0`-byte buffer (`gStatBuffer`, allocated with the `"StatsMC"` cookie
`s_statsMCCookie`) and registers it with the memory-card code as the `'Stat'`
chunk (`MemcardRegisterChunk(0x53746174, 7, ...)`) with [statSectionCallback](../src/auto/text_8001B9D4_.c "[[statSectionCallback]]").
[shutdownStatSaveSystem](../src/auto/text_8001B9D4_.c "[[shutdownStatSaveSystem]]") is its inverse.

## Buffer layout

The buffer is **four slots of `0xDAC4` bytes** (`STAT_SLOT_SIZE`) followed by
the string archive at `+0x3D7D0`; the archive's descriptor (base pointer,
`0x1000` capacity, dirty flag at +8) is `gStatArchiveDesc`. Each slot holds:

- `+0x0000`: a list of up to `0x280` **keyed records of `0x2C` bytes**
  (`struct StatCountedRecord` in [getStatCounterValue](../src/auto/text_8001B9D4_.c "[[getStatCounterValue]]")): key at +0x00,
  name pointer at +0x04 (into the archive), and three `0xC`-byte counters at
  +0x08 (value, spare, "set" flag at +0x10/+0x1C/+0x28).
- `+0x6E00`: the slot's saved keyed-record count (`STAT_SAVED_COUNT`).
- `+0x6E04`: the slot's **StatRecord table** — `0xF0` records of `0x74` bytes
  (see [findOrCreateContestRecord](../src/auto/text_8001B9D4_.c "[[findOrCreateContestRecord]]")).

Just past the four slots at `+0x36B10` is a shared global StatRecord table
(`STAT_GLOBAL_RECORD_TABLE`), used when callers ask for a negative slot.

## Keyed records

[findStatRecord](../src/auto/text_8001B9D4_.c "[[findStatRecord]]") scans a slot's list for a record whose key equals and whose
name matches ([statsNameMatches](../src/auto/text_8001B9D4_.c "[[statsNameMatches]]"): case-insensitive `stricmp`, or the `"*"`
wildcard `sStatWildcardName`); [createStatRecord](../src/auto/text_8001B9D4_.c "[[createStatRecord]]") appends one, panicking with
`s_couldntAddStatMsg` when the slot is full, interning the name and clearing
the three "set" flags. [getStatCounterValue](../src/auto/text_8001B9D4_.c "[[getStatCounterValue]]") reads one of a record's three
counters, falling back to the caller's default when unset. [ensureStatRecord](../src/auto/text_8001B9D4_.c "[[ensureStatRecord]]")
find-or-creates; contest ranking writes go through the StatRecord table instead
([insertContestRankingEntry](../src/auto/text_8001B9D4_.c "[[insertContestRankingEntry]]")).

## Card callbacks

[statSectionCallback](../src/auto/text_8001B9D4_.c "[[statSectionCallback]]") receives the chunk code's events: **0** before a read,
**1** after (relocate pointers in, sync the four `StatSlot` counts from the
buffer, run the one-time first-load hook [noopStatFirstLoadInit](../src/auto/text_8001B9D4_.c "[[noopStatFirstLoadInit]]")), **2** when
no save exists (zero the whole buffer), **3** before a write (relocate
pointers out), **4/5** after the write (relocate back in).
[statIdentityCallback](../src/auto/text_8001B9D4_.c "[[statIdentityCallback]]"), registered with `registerIdentCallback`, zeroes a
slot's buffer region when its identity is cleared (event 0, logged with
`sStatIdentityClearedMsg`).

## Pointer relocation

Records store pointers into the archive, which live at different addresses
each session, so the card holds **archive-relative offsets**.
[relocateStatRecordPointers](../src/auto/text_8001B9D4_.c "[[relocateStatRecordPointers]]") applies a transform to every pointer: the
keyed records' names (+0x04) of all four slots, then each slot's StatRecord
table and the global table via [applyTransformToStatRecords](../src/auto/text_8001B9D4_.c "[[applyTransformToStatRecords]]") (record name
+0x00 and, per the in-use-gated entry count at +0x6C, each ranked entry's
name at +0x08). [statOffsetToArchivePointer](../src/auto/text_8001B9D4_.c "[[statOffsetToArchivePointer]]") adds and
[statPointerToArchiveOffset](../src/auto/text_8001B9D4_.c "[[statPointerToArchiveOffset]]") subtracts the archive base `*gStatArchiveDesc`;
[relocateLoadedStatPointers](../src/auto/text_8001B9D4_.c "[[relocateLoadedStatPointers]]") and [unrelocateStatRecordsForSave](../src/auto/text_8001B9D4_.c "[[unrelocateStatRecordsForSave]]") wrap them
for load and save.

## Locking

The stat code's lock hooks ([statLockHook](../src/auto/text_8001B9D4_.c "[[statLockHook]]") → `statLockHookMiddle` →
[statLockHookBase](../src/auto/text_8001B9D4_.c "[[statLockHookBase]]")) are compiled out of this build: the chain just returns.
