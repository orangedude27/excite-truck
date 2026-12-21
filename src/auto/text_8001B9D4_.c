#include <types.h>

extern void *getContestSlotEntry();
extern s32 sContestNameKey;
extern s32 insertContestRankingEntry(s32, s32, s32, const char *, s32, s32, f32);

extern char sRealStatInvalidCompareFmt[];
extern const char lbl_80558CD0;
extern u8 lbl_8055D5D8;
extern void Abend_Log(const char *, ...);
extern void *operatorNew(s32, const char *);
extern void MemcardRegisterChunk(u32, s32, void *, u32, void (*)(s32));
extern void registerIdentCallback(void *);
extern s32 getValueFile(const char *);
extern void memset(void *, s32, u32);
extern void statSectionCallback(s32);
extern void statIdentityCallback(s32, s32);

extern void *gStatConfigManager;

extern u32 packEntryRef(u32, u32, u32);
extern void finalizeInContext(s32);

extern void getStatTypeDisplayName(void);

/* A ranking table entry's packed word (packEntryRef) taken apart by decodeEntryRef:
 * which entry of the game's data table (getVehicleByIndex, 0xA8 stride) the record
 * belongs to, which of that entry's values at +0x64 it is, and the flag byte
 * stored with it. */
typedef struct EntryRef {
    s32 entryIndex; /* 0x00: packed byte 0, index into the data table */
    s32 valueIndex; /* 0x04: packed byte 1, index into that entry at +0x64 */
    s32 flag;       /* 0x08: packed byte 2, set when that byte was non-zero */
} EntryRef;

extern s8 lbl_8055D5C8;
extern s32 *gStatArchiveDesc;
extern u8 *gStatBuffer;
extern char lbl_803583C8[];
extern void __array_delete(void *, void *, s32, s32);
extern s32 freeMapMarkerRecordIfAllocated(s32, s32);
extern s32 compareStats(s32, s32, s32, s32);
extern void *gStatSlots[];
extern s32 gStatTypeTable[];
extern const char s_invalidStatTypeMsg[];
extern s32 Abend_Panic(const char *);
extern void initStatSaveSystem(void);
extern void shutdownStatSaveSystem(void);
extern s32 getContestName(s32);
extern void ensureStatRecord(s32, s32, s32);
extern s32 getConfigValue(s32, const char *, void *);
extern void *initRecordValue(void *, s32, s32, s32, s32);
extern char gEmptyStatTableSentinel[];
extern s32 getStatCounterValue(s32, s32, s32, s32, s32);
extern s32 getContestEntryCount(s32, s32, s32, s32);
extern s32 getContestSubEntry(s32, s32, s32, s32);
extern s32 sStatWildcardName;

/* --- the "Stat" memory-card section ---------------------------------------
 * initStatSaveSystem allocates the 0x3E7D0-byte statistics buffer (gStatBuffer) and
 * registers it with the memory-card code as the 'Stat' section, with
 * statSectionCallback as its callback; the card code calls that back with 0 before and
 * 1 after the section is read in, 2 when no save was found, and 3 before and
 * 4 (or 5) after it is written out.
 * The buffer is four 0xDAC4-byte slots followed by the string archive at
 * +0x3D7D0 (its descriptor is gStatArchiveDesc).  A slot starts with its record
 * count at +0x6E00 and then holds that many 0x2C-byte records; the records
 * keep pointers into the archive, so they are shifted by the archive's address
 * while the game runs and shifted back before being written to the card.
 * initStatSaveSystem builds one StatSlot per slot and keeps the four in gStatSlots. */
typedef struct StatSlot {
    u8 *records;     /* 0x00: the slot's records inside the buffer */
    s32 recordCount; /* 0x04: records in use, the buffer's count kept in RAM */
    s32 maxRecords;  /* 0x08: how many fit (0x280) */
} StatSlot;

#define STAT_SLOTS       ((StatSlot **)gStatSlots)
#define STAT_BUFFER      gStatBuffer
#define STAT_BUFFER_SIZE 0x3E7D0
#define STAT_SLOT_SIZE   0xDAC4
/* the record count a slot is saved with, at the head of the slot */
#define STAT_SAVED_COUNT(slot)                                             \
    (*(s32 *)((u8 *)gStatBuffer + (slot) * STAT_SLOT_SIZE + 0x6E00))
/* inside each slot: the saved record count, then the StatRecord table */
#define STAT_SAVED_COUNT_OFFSET  0x6E00
#define STAT_RECORD_TABLE_OFFSET 0x6E04
#define STAT_RECORD_TABLE_COUNT  0xF0   /* StatRecords per slot table */
/* the shared record table just past the four slots (== 4 * STAT_SLOT_SIZE);
 * findContestRecord uses it when asked for a negative slot */
#define STAT_GLOBAL_RECORD_TABLE 0x36B10
#define STAT_FIRST_LOAD lbl_8055D5D8 /* set until the first load is reported */

/* One row of a contest record's ranking list (StatRecord.entries, stride 0x14);
 * insertContestRankingEntry builds one and findContestRankInsertIndex finds where a new one belongs. */
struct StatEntry {
    char *name;  /* +0x00: player name, into the string archive; null ends the list */
    s32 key;     /* +0x04: what the list is ordered by first, highest first */
    s32 value1;  /* +0x08 */
    f32 score;   /* +0x0C: the ranked value, a time on "excite" contests and a
                  *         score on the others */
    u32 encoded; /* +0x10: three packed bytes, see packEntryRef and splitEntryRefWord */
};

/* One contest's statistics record: 0xF0 of them per slot from +0x6E04 (stride
 * 0x74), found by name with findOrCreateContestRecord.  Its ranking list of up to five
 * entries starts at +0x08, so the list is full at five and the record ends at
 * the count itself. */
struct StatRecord {
    char *name;                /* +0x00: the contest's name, into the string archive */
    s32 id;                    /* +0x04: findOrCreateContestRecord matches the caller's id with it */
    struct StatEntry entries[5]; /* +0x08: the ranked entries, best first */
    s32 entryCount;            /* +0x6C: how many of them the record holds */
    u8 inUse;                  /* +0x70: the record holds a contest */
};

/* One record of a settings/value list shown by the UI (buildRecordValueTable,
 * selectBestRecordDisplay, populateTimesScreen); initRecordValue fills one in.
 * Same layout as the RecordValue struct in text_80257284_.c. */
typedef struct RecordValue {
    s32 context;    /* +0x00: profile/archive the record belongs to (ident slot) */
    s32 flags;      /* +0x04: record id, with its value format in bits 8-9 */
    s32 recordSet;  /* +0x08: set whose entry name is looked up (contest record index) */
    s32 entryIndex; /* +0x0C: entry within the record table */
    u8 found;       /* +0x10: the record's config node has a value */
    s32 nodeValue;  /* +0x14: value read straight from the config node */
    void *entries;  /* +0x18: record table holding entryIndex */
    s32 value;      /* +0x1C: value stored for the entry */
    u8 changed;     /* +0x20: override flag, cleared on init */
} RecordValue;

/* Contest type word, ContestEntry+0x08; getSceneContestName gives the names the game's
 * data uses for them. */
#define CONTEST_TYPE_EXCITE 0x00180302 /* "excite": ranked by a smaller value (a time) */
#define CONTEST_TYPE_ZONE 0x00180201   /* "zone" */
#define CONTEST_TYPE_FS 0x00180303     /* "fs" */

/* One contest of the global contest table (contestEntryTable, stride 0x28), which
 * getContestSlotEntry indexes; only the head is used here. */
struct ContestEntry {
    s32 index;   /* +0x00: its index in the table */
    s32 eventId; /* +0x04: the event the contest belongs to */
    s32 type;    /* +0x08: one of the CONTEST_TYPE_* words */
};

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).



extern void statLockHookBase(void);
// Reset words 0-3, 5 and 6 of the seven-word array in *values to -2 ("unset");
// word 4 is deliberately left untouched.
/* Constructor: reset words 0-3, 5, 6 of the element's seven-word array to -2 (unset); word 4 is left alone. */ void initUnsetValues(void *values) {
    ((s32 *)values)[0] = -2;
    ((s32 *)values)[1] = -2;
    ((s32 *)values)[2] = -2;
    ((s32 *)values)[3] = -2;
    ((s32 *)values)[5] = -2;
    ((s32 *)values)[6] = -2;
}

#pragma scheduling invalid_target
#pragma scheduling on
/* Global destructor: delete the 16 map-marker records, freeing each allocated one. */ void freeMapMarkerRecordArray(void) {
    /* Global destructor: array_delete the 16-element array of 0x14-byte ring-challenge map markers, freeing each record. */
#define gMapMarkerRecords lbl_803583C8
    __array_delete(&gMapMarkerRecords, freeMapMarkerRecordIfAllocated, 0x14, 0x10);
#undef gMapMarkerRecords
}
#pragma scheduling reset
/* Element destructor for the map-marker array: frees ptr via the mode-3 pool allocator when ptr is non-null and count is positive; returns ptr unchanged. */ s32 freeMapMarkerRecordIfAllocated(s32 ptr, s32 count) {
    /* Free ptr via the mode-3 pool allocator when it is non-null and count is positive; return ptr unchanged. */
    if (ptr != 0 && count > 0) fn_80128668();
    return ptr;
}

/* Initialize a ring-challenge map-marker record to the free state: id 0, key -1 sentinel, active flag (+0x10) cleared. */ void initMapMarkerRecord(void *record) {
    /* Initialize a 0x14-byte map-marker record: clear +0x0, set the key at +0x4 to the -1 sentinel, clear the byte at +0x10. */
    ((s8 *)record)[0x10] = 0;
    ((s32 *)record)[0] = 0;
    ((s32 *)record)[1] = -1;
}

/* No-op default constructor for 12-byte (Vec3) elements of the global object table; leaves the element untouched. */ void noopVec3ElementInit(void *element) {
    /* No-op default constructor for 12-byte (Vec3) elements of the global object table; leaves the element untouched. */
}

/* Tail-call wrapper for getStatTypeDisplayName: returns the localized display name of the current stat type. */ void getStatTypeName(void) {
    /* Tail-call the handler that returns the localized display name of the current
     * stat type: it reads the message key from the current stat-type info entry
     * (getStatTypeInfo) and resolves it through the locale message table (getLocalizedText). */
    getStatTypeDisplayName();
}

extern s32 formatOptionValue();
/* Tail-call thunk forwarding to formatOptionValue to write a stat option's localized value text. */ void formatStatOptionValue(void) {
    /* Tail-call the handler that writes a config/stat option's localized value
     * into the caller's buffer; formatOptionValue takes the option id, its selected
     * index, the destination and the length through the incoming r3-r6. */
formatOptionValue();
}

/* Tail-call the stat-type lookup: getStatFromIndex scans the stat-type table for
/* Tail-call the stat-type lookup: getStatFromIndex scans the stat-type table for
 * the entry whose id low byte matches the incoming index and returns its code. */
int lookupStatTypeById(int index) {
    return getStatFromIndex(index);
}

/* Enable the statistics memory-card subsystem: mark it active, then set it up. */
#define s_statsEnabled lbl_8055D5C8
/* Enable the stats subsystem and initialize its memory-card save system. */ void enableStatSystem(void) {
    /* 1 = the stats subsystem is active. */
    s_statsEnabled = 1;
    initStatSaveSystem();
}
#undef s_statsEnabled

/* Tear down the statistics section: clear the initialized flag, then free its
 * buffer and four slots (shutdownStatSaveSystem) — the inverse of enableStatSystem. */
/* Clear the stats-enabled flag and tear down the stat save system (inverse of enableStatSystem). */ void shutdownStatSystem(void) {
#define s_statSectionActive lbl_8055D5C8
    s_statSectionActive = 0;
#undef s_statSectionActive
    shutdownStatSaveSystem();
}

#pragma scheduling invalid_target
/* Read one counter of a contest's statistics record.  The record is filed under the
 * contest's name, which getContestName takes from the contest's table entry; when the
 * contest has no name, or its record holds no value for counterIdx, the caller's
 * defaultValue comes back instead. */
/* Read one counter of a contest's stat record; returns defaultValue when the contest has no name. */ s32 getStatValueIndex(s32 slot, s32 key, s32 contestIdx, s32 counterIdx, s32 defaultValue) {
    s32 contestName = getContestName(contestIdx);
    if (contestName != 0) {
        return getStatCounterValue(slot, key, contestName, counterIdx, defaultValue);
    }
    return defaultValue;
}
#pragma push
#pragma scheduling invalid_target
#pragma scheduling on
/* Query how many ranked entries the contest record for contestIdx holds:
 * look the contest's name up from its table entry, then getContestEntryCount. */
void getContestEntryCountByIndex(s32 slot, s32 contestIdx, s32 recordId) {
    s32 savedSlot = slot;
    s32 savedRecordId = recordId;
    ((void (*)(s32, s32, s32))getContestEntryCount)(savedSlot, getContestName(contestIdx), savedRecordId);
}
/* Return the indexed sub-entry of the contest record named by contestIdx, or 0 when the record is absent. */
void *getContestRecordEntry(s32 identSlot, s32 contestIdx, s32 recordValue, s32 subIndex) {
    register s32 index = subIndex;
    register s32 value = recordValue;
    return (void *)getContestSubEntry(identSlot, getContestName(contestIdx), value, index);
}
#pragma scheduling reset
/* Records a player's result in a contest's top-five ranking via insertContestRankingEntry. */ s32 recordContestResult(s32 slot, s32 contestIdx, s32 recordKey, const char *playerName, s32 sortKey, s32 value, f32 score) {
    /* Record a player's result in a contest's top-five statistics ranking. */
#define insertRankingEntry insertContestRankingEntry
    return insertRankingEntry(slot, contestIdx, recordKey, playerName, sortKey, value, score);
#undef insertRankingEntry
}

/* Tail-call thunk to getContestRankIndex: finds the contest's rank/insert index for the incoming key and score. */ void lookupContestRankIndex(void) {
    /* Tail-call the contest-score ranking helper: getContestRankIndex finds the contest's
     * StatRecord and returns the insert/rank index for the incoming key and score
     * (5 when the contest has no record). Args pass through in r3-r6 and f1. */
#define rankContestScore getContestRankIndex
    rankContestScore();
#undef rankContestScore
}

extern void splitEntryRefWord(s32 packed, s32 *entryIndex, s32 *valueIndex, s32 *flag);
/* Decode one ranking entry's packed word into an EntryRef: byte 0 says which
   entry of the game's data table set the record, byte 1 which of that entry's
   values it is and byte 2 whether the flag byte was set (splitEntryRefWord splits
   the three bytes out). */
/* Decodes one packed ranking word into an EntryRef via splitEntryRefWord. */ void decodeEntryRef(EntryRef *entry, s32 packed) {
    EntryRef ref;
    splitEntryRefWord(packed, &ref.entryIndex, &ref.valueIndex, &ref.flag);
    *entry = ref;
}

/* Return the start offset (the s32 at +0x8) of the ARC info record. */
s32 ARCGetStartOffset(void *info) { return ((s32 *)info)[2]; }

/* Returns the address of the stat record's base-value field at offset +0x14; used via casts by getStatBaseValue / getStatBaseValueInt. */
s32 getStatBaseValueFieldAddr(s32 recordAddr) { return recordAddr + 0x14; }

/* Offset helper: address of the stat record's +0x1C value field; field accessors
   like getStatCurrentValue / getStatCurrentValueInt call it through casts. */
s32 statCurrentValueFieldAddr(s32 recordAddr) { return recordAddr + 0x1C; }

/* Store an override value in the resource record's field at +0x1C and flag it present at +0x20. */ void setResourceOverrideField(void *record, s32 value) {
    /* Store an override value in the record's field at +0x1C and flag it present at +0x20. */
    *(s32 *)((char *)record + 0x1C) = value;
    *(s8 *)((char *)record + 0x20) = 1;
}

#pragma push
#pragma small_data off
/* Fill in one RecordValue: store the context/id/set/index, resolve the contest name
 * for the record set, get (or create) its stat-record table, read the config node's
 * value into the record, and cache the value stored for entryIndex. */
void *initRecordValue(void *recordValue, s32 context, s32 flags, s32 recordSet, s32 entryIndex) {
    RecordValue *record = (RecordValue *)recordValue;
    s32 contestName;
    record->context = context;
    record->entryIndex = entryIndex;
    record->flags = flags;
    record->recordSet = recordSet;
    contestName = getContestName(recordSet);
    if (contestName != 0) {
        record->entries =
            (void *)((void *(*)(s32, s32, s32))ensureStatRecord)(record->context, record->flags, contestName);
        record->found = getConfigValue(record->flags, (const char *)contestName, &record->nodeValue);
    } else {
        record->entries = &gEmptyStatTableSentinel;
        record->found = 0;
    }
    record->value = *(s32 *)((u8 *)record->entries + record->entryIndex * 0xC + 8);
    record->changed = 0;
    return recordValue;
}
#pragma pop
/* Return 1 if the record's backing-data entry has its flag byte (+0x10) set, or the record carries an explicit override (+0x20); else 0. */ s32 statValueIsSet(void *record) {
    /* Return 1 if the record's backing-data entry has its flag byte (+0x10)
     * set, or the record carries an explicit override (+0x20); else 0. */
    s32 flagged = 0;
    u8 *entry = (u8 *)(((s32 *)record)[6] + ((s32 *)record)[3] * 0xC);
    if (entry[0x10] != 0)
        goto yes;
    if (((u8 *)record)[0x20] == 0)
        goto done;
yes:
    flagged = 1;
done:
    return flagged;
}

/* Read a stat object's type word at +0x04 (e.g. 0x22205, 0x20507); bits 0x60000 pick the comparison mode. */
s32 getStatTypeWord(void *stat) {
    return ((s32 *)stat)[1];
}

/* Return the flag byte at offset 0x10 of the record; the stat comparison helpers test it zero/non-zero. */
u8 getStatSetupFlag(void *record) {
    return *(u8 *)((u8 *)record + 0x10);
}

/* Forward an entry's command (+4) and value (+0x1C) to formatOptionValue along with the destination pointer and extra parameter. */
/* Format a map marker record entry: forward its command (+4) and value (+0x1C) with the destination buffer/size to formatOptionValue. */ void formatRecordEntry(void *entry, s32 dest, s32 param) {
    s32 buffer = dest;
    s32 bufSize = param;
    s32 entryAddr = (s32)entry;
    s32 command = *(s32 *)(entryAddr + 4);
    s32 value = *(s32 *)(entryAddr + 0x1C);
    formatOptionValue(command, value, buffer, bufSize);
}

#pragma dont_inline on
/* Decode the packed word at +0xC of record's selected backing-data entry (entry table at +0x18, entry index at +0xC, stride 0xC) into out. */ void decodeRecordEntryRef(EntryRef *out, void *record) {
    /* Decode the packed word at +0xC of this record's selected backing-data entry
     * (entries at +0x18, index at +0xC, stride 0xC) into out. */
    decodeEntryRef(out, *(s32 *)((u8 *)*(void **)((u8 *)record + 0x18) + *(s32 *)((u8 *)record + 0xC) * 0xC + 0xC));
}
#pragma scheduling invalid_target
/* Returns 1 when ranking record A sorts before record B, comparing their selected stat entries via compareStats. */ u32 recordSortsBefore(const void *recordA, const void *recordB) {
    /* "Sorts before" predicate for ranking records: each points at a backing-data
       table (+0x18) and an entry index (+0xC); compare those entries and return 1
       only when the first sorts before the second (comparator result is negative). */
    u32 dataA = *(const u32 *)((const s8 *)recordA + 0x18);
    u32 indexA = *(const u32 *)((const s8 *)recordA + 0xC);
    u32 dataB = *(const u32 *)((const s8 *)recordB + 0x18);
    u32 indexB = *(const u32 *)((const s8 *)recordB + 0xC);
    u32 cmp = compareStats(dataA, indexA, dataB, indexB);
    return (cmp & 0x80000000) >> 31;
}
#pragma scheduling on
extern void *getDriverVehicle(s32);
extern void *getVehicleSlotRecord(void *, s32);
#pragma push
#pragma small_data off
#pragma pop
/* Finalize a pending stat entry: store its computed value, set its ready flag and packed entry-ref in the owner table, then clear the dirty flag. */ void finalizeStatEntry(void *statEntry) {
    /* Finalizes a pending entry update for this object, storing computed data in its owner table and clearing the dirty flag. */
    u8 *self = (u8 *)statEntry;
    s32 entryIndex;
    void *driverRecord;
    void *valueRecord;
    if (self[0x20] != 0) {
        if (*(void **)(self + 0x18) != &gEmptyStatTableSentinel) {
            entryIndex = *(s32 *)(self + 0xC);
            *(s32 *)((u8 *)*(void **)(self + 0x18) + entryIndex * 0xC + 8) = *(s32 *)(self + 0x1C);
            entryIndex = *(s32 *)(self + 0xC);
            *(u8 *)((u8 *)*(void **)(self + 0x18) + entryIndex * 0xC + 0x10) = 1;
            driverRecord = getDriverVehicle(0);
            valueRecord = getVehicleSlotRecord(driverRecord, 0);
            *(s32 *)((u8 *)*(void **)(self + 0x18) + *(s32 *)(self + 0xC) * 0xC + 0xC) = packEntryRef(*(u32 *)driverRecord, *(u32 *)((u8 *)valueRecord + 4), *(u8 *)((u8 *)valueRecord + 8));
            finalizeInContext(*(s32 *)statEntry);
        }
    }
    self[0x20] = 0;
}
#pragma scheduling invalid_target
#pragma scheduling on
/* Refresh a stat record: cache its table entry's value field into +0x1C and clear its dirty flag at +0x20. */ void resetStatRecord(void *record) {
    u8 *bytes = (u8 *)record;
    /* Cache the +8 field of table element [index] (table pointer at +0x18,
       index at +0xC, 0xC-byte stride) into +0x1C, then clear the byte at +0x20. */
    *(s32 *)(bytes + 0x1C) =
        *(s32 *)((u8 *)*(void **)(bytes + 0x18) + *(s32 *)(bytes + 0xC) * 0xC + 8);
    *(u8 *)(bytes + 0x20) = 0;
}
#pragma scheduling reset
void *initRecordValueInPlace(void *recordValue, s32 context, s32 flags, s32 recordSet, s32 entryIndex) {
    /* Fill in recordValue exactly like initRecordValue (see the RecordValue struct),
       then hand the same pointer back so callers can initialise a record in place
       inside an expression. */
    initRecordValue(recordValue, context, flags, recordSet, entryIndex);
    return recordValue;
}

s32 getStatBaseValueFieldAddr(s32 arg0);
#pragma dont_inline reset
/* Read the f32 field at offset +0x14 of record via its accessor. */
/* Read the f32 base-value field at offset +0x14 of a stat record via its address accessor. */ f32 getStatBaseValue(s32 record) {
    return *(f32 *)((s32 (*)(s32))getStatBaseValueFieldAddr)(record);
}

/* Read the float field at offset 0x1C of a resource record, via its
 * address helper. */
/* Read the current value (float) at offset 0x1C of a stat record via the record-address helper. */ f32 getStatCurrentValue(s32 record) {
    return *(f32 *)((s32 (*)(s32))statCurrentValueFieldAddr)(record);
}

extern void setResourceOverrideField();
extern void setResourceOverrideField(void *arg0, s32 arg1);
typedef void (*ResourceFieldSetter)(s32, s32);
/* Store the bit pattern of `value` as an override value in the resource record. */
void setResourceFloatOverride(s32 record, f32 value) {
    f32 bits = value;
    ((ResourceFieldSetter)setResourceOverrideField)(record, *(s32 *)&bits);
}

#pragma push
#pragma dont_inline on
#pragma paired off
#pragma paired_single off
/* Float counterpart of the integer statistic check (evaluateIntStat): say whether
   `threshold` compares true against a statistic's float value -- greater-than or
   less-than as the stat record's compare-type bits (0x40000 / 0x20000) select,
   with the current value at +0x1C when the statistic has one and the configured
   base value at +0x14 otherwise. A statistic that is not set up at all simply
   passes, and an unknown compare type is reported as fatal. Statistic type
   0x20507 with ARC data present takes its direction from event id 0x180302. */
s32 evaluateFloatStat(s32 stat, f32 threshold) {
    f32 limit;
    s32 typeWord;
    s32 compareType;

    if (statValueIsSet((void *)stat) == 0 &&
        ((s32 (*)(void *))getStatSetupFlag)((void *)stat) == 0) {
        goto return_one;
    }
    if (statValueIsSet((void *)stat) != 0) {
        limit = getStatCurrentValue(stat);
    } else {
        limit = getStatBaseValue(stat);
    }
    typeWord = getStatTypeWord((void *)stat);
    compareType = typeWord & 0x60000;
    if ((u32)(typeWord - 0x20000) == 0x507 && ARCGetStartOffset((void *)stat) >= 0) {
        if (*(u32 *)((u8 *)getContestSlotEntry() + 8) == 0x180302) {
            compareType = 0x20000;
        } else {
            compareType = 0x40000;
        }
    }
    switch (compareType) {
    case 0x40000:
        goto compare_greater;
    case 0x20000:
        goto compare_less;
    default:
        break;
    }
    {
        s32 logBits = getStatTypeWord((void *)stat) & 0x60000;
        s32 logType = getStatTypeWord((void *)stat);
        ((void (*)(const char *, ...))Abend_Panic)(sRealStatInvalidCompareFmt, logType, logBits);
    }
compare_greater:
    return threshold > limit;
compare_less:
    return threshold < limit;
return_one:
    return 1;
}
#pragma pop

typedef void *(*FillMemFn)();
/* memset-style wrapper: fill count bytes at dest with the byte val via the
 * low-level fill routine, then return the original dest pointer. */
void *initRecordValueInPlaceCopy(void *recordValue, s32 context, s32 flags) {
    /* Byte-identical out-of-line copy of initRecordValueInPlace (initRecordValueInPlace).
       Only the first three arguments are spelled out: the unprototyped call leaves
       r6/r7 (recordSet, entryIndex) untouched, so initRecordValue still receives
       them as the caller passed them (the cast also keeps MWCC from inlining it). */
    ((void *(*)())initRecordValue)(recordValue, context, flags);
    return recordValue;
}

#pragma dont_inline on
typedef s32 (*ValueGetter)(void);
/* Read the s32 base-value field at +0x14 of the stat record passed through in r3 (the address helper keeps the incoming register, so the call is made through a no-arg pointer cast). */ s32 getStatBaseValueInt(void) {
    // Call the pointer-returning helper (getStatBaseValueFieldAddr) and read the s32 it points at.
    return *(s32 *)((ValueGetter)getStatBaseValueFieldAddr)();
}

/* Return the stat record's cached 32-bit value at +0x1C: the address helper
   adds 0x1C to the record pointer still left in r3; the cast drops the argument
   so the helper sees only the pointer already in r3. */
s32 getStatCurrentValueInt(void) {
    return *(s32 *)((s32 (*)(void))statCurrentValueFieldAddr)();
}

#pragma dont_inline reset
/* Trampoline: tail-calls setResourceOverrideField from trySetIntStatOverride with the record/value args still in r3/r4. */ void setResourceOverrideFieldTrampoline(void) {
    /* Trampoline that tail-calls the stat-record override setter with its raw
     * record/value arguments (r3/r4 still in place); the cast keeps it a plain
     * branch rather than a typed two-argument call. */
#define setRecordOverride setResourceOverrideField
    ((void (*)(void))setRecordOverride)();
#undef setRecordOverride
}

extern const char sIntStatInvalidCompareFmt[];
#pragma dont_inline on
s32 evaluateIntStat(void *stat, s32 threshold) {
    /* Evaluate an integer statistic against a threshold: read the stat's current
     * value (its override getter when a value is set, else its base value), then
     * compare it less-than or greater-than according to the compare-type bits
     * (0x40000 / 0x20000) of the stat record. An unknown compare type panics with
     * sIntStatInvalidCompareFmt and falls through to the less-than result; an
     * unconfigured stat simply returns 1. */
    s32 limit;
    s32 compareType;
    if (statValueIsSet(stat) == 0) {
        if (((s32 (*)(void *))getStatSetupFlag)(stat) == 0)
            goto return_true;
    }
    if (statValueIsSet(stat) != 0) {
        limit = ((s32 (*)(void *))getStatCurrentValueInt)(stat);
    } else {
        limit = ((s32 (*)(void *))getStatBaseValueInt)(stat);
    }
    compareType = getStatTypeWord(stat) & 0x60000;
    switch (compareType) {
    case 0x40000: goto compare_greater;
    case 0x20000: goto compare_less;
    default: break;
    }
    ((s32 (*)(const char *, ...))Abend_Panic)(sIntStatInvalidCompareFmt, getStatTypeWord(stat), getStatTypeWord(stat) & 0x60000);
compare_greater:
    return limit < threshold;
compare_less:
    return threshold < limit;
return_true:
    return 1;
}
#pragma dont_inline reset
/* Return 1 if two stat record names match case-insensitively, or if either is the "*" wildcard. */
s32 statsNameMatches(const char *nameA, const char *nameB) {
    s32 isMatch = (stricmp(nameA, nameB) == 0 ||
                   stricmp(nameA, &sStatWildcardName) == 0 ||
                   stricmp(nameB, &sStatWildcardName) == 0);
    return isMatch;
}
#pragma dont_inline on
/* Stats_recordMatches: return 1 if the stat record's key equals key and its name matches name (case-insensitive or "*" wildcard, see Stats_nameMatches). */
/* Return 1 if the stat record's key equals key and its name matches name (case-insensitive or "*" wildcard, see statsNameMatches). */ s32 statsRecordMatches(void *__restrict record, u32 key, const char *name) {
    s32 matches = 0;
    u32 recordKey = *(u32 *)record;
    if (recordKey == key && statsNameMatches(*(const char **)((u8 *)record + 4), name) != 0) {
        matches = 1;
    }
    return matches;
}
#pragma dont_inline reset
#pragma push
#pragma use_lmw_stmw off
/* Search a stat slot's record list for the record matching (key, name). */
s32 findStatRecord(s32 slotIndex, u32 key, const char *name) {
    void *record;
    s32 offset;
    s32 index;
    struct StatSlot *slot;
    index = 0;
    offset = 0;
    goto bottom;
top:
    record = (void *)(slot->records + offset);
    if (statsRecordMatches(record, key, name) != 0) {
        return (s32)record;
    }
    offset += 0x2C;
    index++;
bottom:
    slot = STAT_SLOTS[slotIndex];
    if (index < slot->recordCount)
        goto top;
    return 0;
}
#pragma pop
#pragma use_lmw_stmw reset
#pragma dont_inline reset
extern const char lbl_802FD750[];
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma scheduling on
static __inline char *internStatString(s32 *descriptor, char *input) {
    char *p;
    char *out;
    s32 room;
    *((u8 *)descriptor + 8) = 0;
    p = *(char **)descriptor;
    while (*p != 0 && p - *(char **)descriptor < descriptor[1]) {
        if (stricmp(p, input) == 0) {
            return p;
        }
        while (*p != 0) {
            p++;
        }
        p++;
    }
    out = p;
    room = descriptor[1] - (p - *(char **)descriptor) - 1;
    while ((*out++ = *input++) != 0) {
        if (--room <= 0) {
            out[-1] = 0;
            break;
        }
    }
    return p;
}
/* Adds a new (key, name) stat record to stat slot slotIndex: panics if the slot is full, interns the name into the slot's string archive, clears the record's three counter "set" flags (+0x10/+0x1C/+0x28) and refreshes the slot's saved record count in the buffer; returns the new 0x2C-byte record. */ s32 createStatRecord(s32 slotIndex, s32 key, s32 name) {
    char *internedName;
    void *slot;
    s32 recordCount;
    char *records;
    s32 offset;
    char *entry;
    char *inputName = (char *)name;
    void *slotAfterCheck;
    slot = gStatSlots[slotIndex];
    recordCount = *(s32 *)((u8 *)slot + 4);
    if (recordCount + 1 > *(s32 *)((u8 *)slot + 8)) {
        ((s32 (*)(const char *, ...))Abend_Panic)(lbl_802FD750, slotIndex, 0x280);
    }
    slotAfterCheck = gStatSlots[slotIndex];
    slot = slotAfterCheck;
    recordCount = *(s32 *)((u8 *)slot + 4);
    records = *(char **)slot;
    offset = recordCount * 0x2C;
    *(s32 *)((u8 *)slot + 4) = recordCount + 1;
    entry = records + offset;
    *(s32 *)entry = key;
    internedName = internStatString(gStatArchiveDesc, inputName);
    *(char **)(entry + 4) = internedName;
    *(u8 *)(entry + 0x10) = 0;
    *(u8 *)(entry + 0x1C) = 0;
    *(u8 *)(entry + 0x28) = 0;
    *(s32 *)(gStatBuffer + slotIndex * 0xDAC4 + 0x6E00) = *(s32 *)((u8 *)gStatSlots[slotIndex] + 4);
    return (s32)entry;
}
#pragma pop
/* Innermost no-op of the statistics subsystem's lock chain
   (statLockHook -> statLockHookMiddle -> here): locking is compiled out of
   this build, so the hook just returns. */
void statLockHookBase(void) {
}

/* Middle link of the statistics subsystem's lock chain (statLockHook -> here ->
   statLockHookBase): forwards to the no-op base hook, as locking is compiled out. */
void statLockHookMiddle(void) {
    statLockHookBase();
    __builtin_unreachable();
}

/* Top of the statistics lock-hook chain: forwards to statLockHookMiddle (locking is compiled out of this build). */ void statLockHook(void) {
    /* Top of the statistics lock-hook chain: forwards down to statLockHookMiddle,
     * which reaches the no-op base hook; locking is compiled out of this build. */
    statLockHookMiddle();
}

extern void *gStatSlots[];
extern s32 gStatTypeTable[];
extern const char s_invalidStatTypeMsg[];
extern s32 Abend_Panic(const char *);
#pragma scheduling invalid_target
#pragma scheduling on
/* Returns the 3-word gStatTypeTable entry for a stat type id; panics with "invalid type" and returns NULL if absent. */ s32 *getStatTypeInfo(s32 statType) {
    /* Look up a stat type info entry by id; report and return NULL if not found. */
    s32 *entry = gStatTypeTable;
    s32 entryType;
    for (; (entryType = *entry) != 0; entry += 3) {
        if (entryType == statType) {
            return entry;
        }
    }
    ((s32 (*)(const char *, ...))Abend_Panic)(s_invalidStatTypeMsg, statType);
    return 0;
}

extern const char lbl_802FD894[];
extern const char lbl_802FD8C4[];
#pragma use_lmw_stmw off
void *findOrCreateContestRecord(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *descriptor;
    s32 room;
    s32 i;
    char *out;
    char *p;
    char *freeEntry;
    char *name = (char *)arg1;
    s32 val = arg2;
    char *record;

    if (arg0 < 0) {
        record = (char *)(gStatBuffer + 0x36B10);
    } else {
        record = (char *)(gStatBuffer + arg0 * 0xDAC4 + 0x6E04);
    }
    freeEntry = 0;
    i = 0;
    __repair_rows: {
        if (*(u8 *)(record + 0x70) == 0) {
            freeEntry = record;
        } else if (*(s32 *)(record + 4) == val &&
                   *(s32 *)record != 0 &&
                   stricmp(name, *(const char **)record) == 0) {
            return record;
        }
        i++;
        record += 0x74;
    }
if (i < 0xF0) goto __repair_rows;

    if (arg3 == 0) {
        return 0;
    }
    Abend_Log(lbl_802FD894, name);
    if (freeEntry == 0) {
        ((s32 (*)(const char *, ...))Abend_Panic)(lbl_802FD8C4, name);
    }
    memset(freeEntry, 0, 0x74);

    descriptor = gStatArchiveDesc;
    *((u8 *)descriptor + 8) = 0;
    p = *(char **)descriptor;
    while (*p != 0 && (p - *(char **)descriptor) < descriptor[1]) {
        if (stricmp(p, name) == 0) {
            goto found;
        }
        while (*p != 0) {
            p++;
        }
        p++;
    }
    out = p;
    room = descriptor[1] - (p - *(char **)descriptor) - 1;
    while ((*out++ = *name++) != 0) {
        if (--room <= 0) {
            out[-1] = 0;
            break;
        }
    }
found:
    *(char **)freeEntry = p;
    *(s32 *)(freeEntry + 4) = val;
    *(u8 *)(freeEntry + 0x70) = 1;
    return freeEntry;
}
typedef s32 *(*StatTypeGetter)(void);
/* Pass the message-pointer field (+8) of the stat-type entry returned by
 * getStatTypeInfo to the message mapper getLocalizedText. */
/* Resolve the display name of the stat type passed in r3: look up its stat-type entry and map the entry's message key at +0x8 through the locale message table. */ void getStatTypeDisplayName(void) {
    getLocalizedText(*(s32 *)((u8 *)((StatTypeGetter)getStatTypeInfo)() + 8));
}

#pragma processor 750
#pragma scheduling invalid_target
s32 formatOptionValue(s32 optionId, s32 value, s32 buffer, s32 bufSize) {
    extern char sRealStatInvalidCompareFmt[];
    extern char lbl_80558CA4;
    extern char lbl_80558CAC;
    extern char lbl_80558CB4;
    extern char lbl_80558CBC;
    extern char lbl_80558CC4;
    extern char lbl_80558CCC;
    extern int formatTenthsTime();
    extern int formatLocaleNumber();
    extern int getLocalizedText();
    extern int boundedSprintf();
    extern int formatOrdinalString();
    extern s32 Abend_Panic(const char *);
    char *msgBase = sRealStatInvalidCompareFmt;
    s32 bufSize2 = bufSize;
    s32 buffer2 = buffer;
    s32 value2 = value;
    s32 valueBits = value;
    s32 outer = optionId & 0x300;
    switch (outer) {
    case 0x100: {
        f32 f = *(f32 *)&valueBits;
        switch (optionId & 0x1FC00) {
        case 0x400:
            ((void (*)(void *, s32, f32))formatTenthsTime)((void *)buffer2, bufSize2, f);
            break;
        case 0x800:
            ((void (*)(void *, s32, s32, f32))formatLocaleNumber)((void *)buffer2, bufSize2, 1, f);
            break;
        default:
            ((void (*)(const char *, ...))Abend_Panic)(msgBase + 0x218, optionId & 0x1FC00);
        case 0x4000:
            ((void (*)(void *, s32, void *, ...))boundedSprintf)((void *)buffer2, bufSize2, &lbl_80558CA4, f);
            break;
        }
        break;
    }
    case 0x200: {
        switch (optionId & 0x1FC00) {
        case 0x1000: {
            char *sfx = (value2 == 1) ? &lbl_80558CB4 : &lbl_80558CBC;
            ((void (*)(void *, s32, void *, ...))boundedSprintf)((void *)buffer2, bufSize2, &lbl_80558CAC, value2, sfx);
            break;
        }
        case 0x2000:
            ((s32 (*)(s32, s32))formatOrdinalString)(value2, buffer2);
            break;
        case 0x8000: {
            s32 v = ((s32 (*)(void *))getLocalizedText)(msgBase + 0x260);
            ((void (*)(void *, s32, void *, ...))boundedSprintf)((void *)buffer2, bufSize2, &lbl_80558CC4, value2 * 0x168, (void *)(v + 1));
            break;
        }
        case 0x10000: {
            s32 v = ((s32 (*)(void *))getLocalizedText)(msgBase + 0x278);
            ((void (*)(void *, s32, void *, ...))boundedSprintf)((void *)buffer2, bufSize2, &lbl_80558CAC, value2, (void *)(v + 1));
            break;
        }
        default:
            ((void (*)(const char *, ...))Abend_Panic)(msgBase + 0x294, optionId & 0x1FC00);
        case 0x4000:
            ((void (*)(void *, s32, void *, ...))boundedSprintf)((void *)buffer2, bufSize2, &lbl_80558CCC, value2);
            break;
        }
        break;
    }
    default:
        ((void (*)(const char *, ...))Abend_Panic)(msgBase + 0x2D8, optionId & 0x300);
        ((void (*)(void *, s32, void *, ...))boundedSprintf)((void *)buffer2, bufSize2, msgBase + 0x2FC);
        break;
    }
    return buffer2;
}
extern const char kStatInvalidIndexMsg[];
/* Look up a record/stat entry by index in gStatTypeTable (3-word entries, id in low byte), returning the entry's first word or 0 and reporting invalid indices. */
/* Find the stat-type entry whose packed code has `index` in its low byte and return that code; panic and return 0 when no entry matches. */ int getStatFromIndex(u32 index) {
    volatile s32 *statEntry;
    s32 statTypeCode;

    statEntry = gStatTypeTable;
    goto check;
loop:
    if ((u8)statTypeCode == index) {
        return *statEntry;
    }
    statEntry += 3;
check:
    statTypeCode = *statEntry;
    if (statTypeCode != 0) {
        goto loop;
    }
    ((s32 (*)(const char *, ...))Abend_Panic)(kStatInvalidIndexMsg, index);
    return 0;
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma scheduling on
/* Set up the "Stat" memory-card section: allocate and clear the statistics
 * buffer, give each of its four slots and the trailing string archive a
 * descriptor, register the section and its callback with the memory-card code,
 * open the stats value file and mark the first load as pending. */
void initStatSaveSystem(void) {
    char *strings = sRealStatInvalidCompareFmt;
    s32 slotOffset;
    void **slotPtr;
    s32 slotIndex;
    s32 maxRecords = 0x280;
    s32 recordCount = 0;
    void *descriptor;

    Abend_Log(strings + 0x344, STAT_BUFFER_SIZE);
    STAT_BUFFER = operatorNew(STAT_BUFFER_SIZE, (const char *)&lbl_80558CD0);
    memset(STAT_BUFFER, 0, STAT_BUFFER_SIZE);
    slotPtr = gStatSlots;
    slotIndex = 0;
    slotOffset = 0;
    do {
        descriptor = operatorNew(0xC, strings + 0x374);
        if (descriptor != 0) {
            *(u8 **)descriptor = STAT_BUFFER + slotOffset;
            *(s32 *)((u8 *)descriptor + 8) = maxRecords;
            *(s32 *)((u8 *)descriptor + 4) = recordCount;
        }
        slotIndex++;
        *slotPtr = descriptor;
        slotOffset += STAT_SLOT_SIZE;
        slotPtr++;
    } while (slotIndex < 4);
    descriptor = operatorNew(0x14, strings + 0x380);
    if (descriptor != 0) {
        *(u8 **)descriptor = STAT_BUFFER + 0x3D7D0;
        *(s32 *)((u8 *)descriptor + 4) = 0x1000;
    }
    gStatArchiveDesc = descriptor;
    MemcardRegisterChunk(0x53746174, 7, STAT_BUFFER, STAT_BUFFER_SIZE, statSectionCallback);
    registerIdentCallback(statIdentityCallback);
    gStatConfigManager = (void *)getValueFile(strings + 0x390);
    STAT_FIRST_LOAD = 1;
}
#pragma pop

extern void releaseValueFile(void *);
extern int fn_80128668();
/* Shut down the statistics subsystem: close the config, release the archive descriptor,
 * destroy the four slot objects, then free the stat buffer. */
void shutdownStatSaveSystem(void) {
    /* fn_80128668 is C++ operator delete (MemFreeRing(object, 3)); renaming it
     * project-wide exceeds the 15-unit rebuild limit (260 units reference it). */

    StatSlot **slotCursor;
    s32 slotIndex;

    releaseValueFile(gStatConfigManager);
    fn_80128668(gStatArchiveDesc);
    slotCursor = (StatSlot **)gStatSlots;
    slotIndex = 0;
    do {
        StatSlot *statSlot = *slotCursor;
        if (statSlot == 0) {
        } else {
            if (statSlot == 0) {
            } else {
                statSlot->records = 0;
                statSlot->recordCount = 0;
                statSlot->maxRecords = 0;
            }
            fn_80128668();
        }
        slotIndex++;
        slotCursor++;
    } while (slotIndex < 4);
    fn_80128668(gStatBuffer);
    gStatBuffer = 0;
}

extern s32 *getStatTypeInfo(s32);
extern int stricmp(const char *, const char *);
extern char sRealStatInvalidCompareFmt[];
extern char lbl_80558CD8;
extern void *gStatConfigManager;
extern void *gLocaleInfo;
#pragma dont_inline on
#pragma scheduling invalid_target
#pragma cplusplus on
/* Looks up a named config node valid for the given archive context and writes its int or (optionally scaled) float value to the output. */ extern "C" s32 getConfigValue(s32 flags, const char *name, void *outValue) {
    struct ConfigNode {
        virtual const char *GetName();
        virtual s32 IsValid(s32 context);
        virtual void Unused2();
        virtual void Unused3();
        virtual const char *GetParam(const char *key, void *dst);
        virtual s32 GetInt(s32 context);
        virtual void Unused6();
        virtual f32 GetFloat(s32 context);
    };
    struct ConfigManager {
        virtual ConfigNode *GetFallback(const char *name);
        virtual ConfigNode *GetAt(s32 index);
    };
    s32 *archive;
    char *stringBase;
    ConfigNode *node;
    s32 index;
    f32 floatValue;

    /* Look up a named config node and read its int/float value for the archive context. */
    stringBase = sRealStatInvalidCompareFmt;
    if (name == 0) {
        return 0;
    }

    archive = getStatTypeInfo(flags);
    if (archive[1] == 0) {
        return 0;
    }

    index = 0;
    while ((node = ((ConfigManager *)gStatConfigManager)->GetAt(index)) != 0) {
        if (stricmp(node->GetName(), stringBase + 0x39C) == 0 &&
            stricmp(node->GetParam(stringBase + 0x3AC, &lbl_80558CD8), name) == 0 &&
            node->IsValid(archive[1]) != 0) {
            break;
        }
        index++;
    }

    if (node == 0) {
        node = ((ConfigManager *)gStatConfigManager)->GetFallback(stringBase + 0x3BC);
    }

    if (outValue != 0) {
        switch (flags & 0x300) {
        case 0x200:
            *(s32 *)outValue = node->GetInt(archive[1]);
            break;
        case 0x100:
            floatValue = node->GetFloat(archive[1]);
            switch (flags & 0x1FC00) {
            case 0x800:
                floatValue /= *(f32 *)((char *)gLocaleInfo + 0x10);
                break;
            }
            *(s32 *)outValue = *(s32 *)&floatValue;
            break;
        }
    }

    return 1;
}
#pragma cplusplus reset
#pragma scheduling on
#pragma dont_inline reset
/* Ensures an entry exists for the given key: looks it up, and creates it if not found. */
/* Take the stat lock hook, then make sure a record for (key, name) exists in stat slot slotIndex: find it, or create it if absent. */ void ensureStatRecord(s32 slotIndex, s32 key, s32 name) {
    statLockHookMiddle();
    if (((s32 (*)(s32, s32, s32))findStatRecord)(slotIndex, key, name) == 0) {
        createStatRecord(slotIndex, key, name);
    }
}

#pragma use_lmw_stmw off
/* Reads one of a stat record's three counters: finds the record filed under (key, name) in a
 * stat slot's record list and returns that counter's saved value, or the caller's default when
 * the slot holds no such record or the counter has never been written. */
/* Read one of a stat record's three counters by (key, name); defaultValue if no record or counter unset. */ s32 getStatCounterValue(s32 slot, s32 key, s32 name, s32 counterIdx, s32 defaultValue) {
    /* One of the record's counters; the flag says the counter holds a value, and createStatRecord
     * clears all three when it adds a record. */
    struct StatCounter {
        s32 value; /* +0x08 + i * 0xC: the saved value */
        s32 spare; /* +0x0C + i * 0xC */
        u8 set;    /* +0x10 + i * 0xC */
    };
    /* A record of a stat slot's list, 0x2C bytes; findStatRecord searches the list by key and
     * name for it. */
    struct StatCountedRecord {
        u32 key;                        /* +0x00: what the record is filed under */
        char *name;                     /* +0x04: its name, into the slot's string archive */
        struct StatCounter counters[3]; /* +0x08: the three counters */
    };
    struct StatCountedRecord *record;
    struct StatCounter *counter;

    statLockHook(); /* the stat code's lock hook, an empty stub in this build */
    record = ((struct StatCountedRecord *(*)(s32, s32, s32))findStatRecord)(slot, key, name);
    if (record == 0) {
        goto fallback;
    }
    counter = &record->counters[counterIdx];
    if (counter->set != 0) {
        goto result;
    }
fallback:
    return defaultValue;
result:
    return counter->value;
}
#pragma use_lmw_stmw reset
/* Finds the named contest's stat record in slot (without creating one) and returns its ranked-entry count, or 0 */ s32 getContestEntryCount(s32 slot, s32 name, s32 recordId, s32 unused) {
    /* Find the named contest's stat record (without creating it) and return its ranked-entry count, or 0. */
    struct StatRecord *record;
    if (name != 0) {
        record = (struct StatRecord *)findOrCreateContestRecord(slot, name, recordId, 0);
        if (record != 0) {
            return record->entryCount;
        }
    }
    return 0;
}

s32 getContestSubEntry(s32 archiveId, s32 recordName, s32 recordValue, s32 subIndex) {
    /* Return a pointer to the indexed sub-entry (0x14 bytes, starting at +8) in the
       named contest record, or 0 if the record is missing or the index is out of range. */
    u8 *record;
    if (recordName != 0) {
        record = (u8 *)findOrCreateContestRecord(archiveId, recordName, recordValue, 0);
        if (record != 0) {
            if (subIndex < *(s32 *)(record + 0x6C)) {
                return (s32)(record + subIndex * 0x14 + 8);
            }
        }
    }
    return 0;
}

#pragma push
#pragma processor 750
/* Where a new entry belongs in a contest record's ranking list: walks the list
 * and returns how many entries come before one holding key and score, which is
 * its entryCount when the entry does not make the list at all.  The list runs
 * from the highest key down and entries of one key from the best score down; a
 * score is smaller-is-better on "excite" contests, which rank a finish time,
 * and larger-is-better on every other contest type. */
s32 findContestRankInsertIndex(void *record, s32 contestIdx, s32 key, f32 score) {
    struct ContestEntry *contest = (struct ContestEntry *)getContestSlotEntry(contestIdx);
    s32 count = ((struct StatRecord *)record)->entryCount;
    s32 i;
    for (i = 0; i < count; record = (u8 *)record + 0x14, i++) {
        struct StatEntry *entry = (struct StatEntry *)((u8 *)record + 8);
        s32 entryKey;
        if (entry->name == 0) break;
        entryKey = entry->key;
        if (entryKey < key) break;
        if (key == entryKey) {
            if (contest->type == CONTEST_TYPE_EXCITE) {
                if (entry->score > score) break;
            } else if (entry->score < score) break;
        }
    }
    return i;
}
#pragma pop
int getContestRankIndex(slot, contestIdx, recordId, key, score)
s32 slot, contestIdx, recordId, key;
double score;
{
    /* Find contest contestIdx's StatRecord in slot slot (id recordId), creating it
       when missing, then return where key/score ranks in its list; 5 when the contest
       has no record. */
    s32 contestName = getContestName(contestIdx);
    void *statRecord;
    if (contestName != 0) {
        statRecord = findOrCreateContestRecord(slot, contestName, recordId, 1);
        return ((int (*)(void *, s32, s32, double))findContestRankInsertIndex)(statRecord, contestIdx, key, score);
    }
    return 5;
}

#pragma scheduling on
#pragma processor 750
s32 insertContestRankingEntry(s32 arg0, s32 arg1, s32 arg2, const char *arg3, s32 arg4, s32 arg5, f32 arg6) {
    struct SavedValues {
        char *name;
        s32 value0;
        s32 value1;
        f32 scale;
        unsigned encoded;
    };
    char *cursor;
    void *record;
    s32 count;
    s32 temp;
    s32 maxCount;
    s32 offset;
    s32 sourceByte;
    s32 remaining;
    s32 oldCount;
    s32 *pool;
    char *base;
    char *dest;
    void *entry;
    void *layout;
    volatile struct SavedValues saved;
    temp = getContestName(arg1);
    if (temp != 0) {
        record = findOrCreateContestRecord(arg0, temp, arg2, 1);
        count = findContestRankInsertIndex(record, arg1, arg4, arg6);
        if (5 > count) {
            pool = gStatArchiveDesc;
            *(u8 *)((u8 *)pool + 8) = 0;
            cursor = *(char **)pool;
            while (*(s8 *)cursor != 0 &&
                   cursor - *(char **)pool < *(s32 *)((u8 *)pool + 4)) {
                if (stricmp(cursor, arg3) != 0) {
                    while (*(s8 *)cursor != 0) cursor += 1;
                    cursor++;
                    continue;
                }
                goto name_ready;
            }
            dest = cursor;
            remaining = *(s32 *)((u8 *)pool + 4) -
                        (cursor - *(char **)pool) - 1;
            goto copy_name;
        decrement:
            remaining--;
            if (remaining <= 0) {
                dest[-1] = 0;
                goto name_ready;
            }
        copy_name:
            sourceByte = (u8)*arg3;
            arg3++;
            *dest = (u8)sourceByte;
            dest++;
            if ((s8)sourceByte != 0) goto decrement;
        name_ready:
            saved.name = cursor;
            saved.value0 = arg4;
            saved.value1 = arg5;
            saved.scale = arg6;
            entry = getDriverVehicle(0);
            layout = getVehicleSlotRecord(entry, 0);
            saved.encoded = packEntryRef(*(u32 *)entry,
                                        *(u32 *)((u8 *)layout + 4),
                                        *(u8 *)((u8 *)layout + 8));
            oldCount = *(s32 *)((u8 *)record + 0x6C);
            maxCount = oldCount <= 4 ? oldCount : 4;
            *(s32 *)((u8 *)record + 0x6C) = maxCount;
            offset = count * 0x14;
            base = (char *)record + offset;
            dest = base + 8;
            memmove(dest + 0x14, dest, (maxCount - count) * 0x14);
            *(char **)dest = saved.name;
            *(s32 *)(base + 0xC) = saved.value0;
            *(s32 *)((short)base + 0x10) = saved.value1;
            *(f32 *)(base + 0x14) = saved.scale;
            *(s32 *)(base + 0x18) = saved.encoded;
            oldCount = *(s32 *)((u8 *)record + 0x6C);
            *(s32 *)((u8 *)record + 0x6C) = oldCount + 1;
            return 1;
        }
        return 0;
    }
    return 0;
}
/* Packs an EntryRef (entry index in bits 0-7, value index in bits 8-15, flag in bits 16-23) into one word; splitEntryRefWord decodes it. */ u32 packEntryRef(u32 entryIndex, u32 valueIndex, u32 flag) {
    /* Pack an EntryRef (entry index, value index, flag) into the low three bytes
       of one word; splitEntryRefWord decodes it. */
    u32 packed = entryIndex | (flag << 16);
    packed |= valueIndex << 8;
    return packed;
}

#pragma scheduling invalid_target
/* Decode a packed ranking word: byte 0 -> entryIndex, byte 1 -> valueIndex,
 * byte 2 non-zero -> flag (stored as a signed byte). */
/* Decode a packed ranking word: byte 0 -> entryIndex, byte 1 -> valueIndex, byte 2 non-zero -> flag (stored as a signed byte). */ void splitEntryRefWord(s32 packed, s32 *entryIndex, s32 *valueIndex, s32 *flag) {
    u32 word = packed;
    u32 flagByte = (word >> 16) & 0xFF;
    u32 valueByte = (word >> 8) & 0xFF;
    *entryIndex = word & 0xFF;
    *valueIndex = valueByte;
    *(s8 *)flag = (flagByte != 0);
}

#pragma cplusplus on
extern "C" s32 getContestName(s32 contestIdx) {
    class NamedEntry {
    public:
        virtual void v0(s32, s32);
        virtual void v1(s32, s32);
        virtual void v2(s32, s32);
        virtual void v3(s32, s32);
        virtual s32 get(s32 key, s32 index);
    };
    /* Look up the contest table entry for contestIdx and query its "name" property (index 0). */
    NamedEntry *entry = *(NamedEntry **)((char *)getContestSlotEntry() + 0x20);
    return entry->get((s32)&sContestNameKey, 0);
}
#pragma cplusplus off

#pragma scheduling on
/* Save the current context index, switch to contextIndex, run its finalize step, then restore the previous context. */ void finalizeInContext(s32 contextIndex) {
    /* Save the current context index, switch to contextIndex, run its finalize step,
       then restore the previous context. */
    s32 savedContextIndex;
    savedContextIndex = getCurrentIdentSlot();
    selectIdentSlot(contextIndex);
    activateSelectedIdentSlot();
    selectIdentSlot(savedContextIndex);
}

extern const char lbl_802FDAAC[];
extern const char lbl_802FDAD8[];
/* Compares two 0xC-byte stat entries by index; returns -1/0/1 for sorting. */
/* Compares two ranking-stat entries by their data type and sort direction: -1/0/1 for ascending or descending float/int values, panicking on invalid types. */ s32 compareStats(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *entryA = (u8 *)(arg0 + arg1 * 0xC);
    u8 *entryB;
    s32 dataType;
    s32 sortMode;

    if (*(u8 *)(entryA + 0x10) != 0) {
        entryB = (u8 *)(arg2 + arg3 * 0xC);
        if (*(u8 *)(entryB + 0x10) != 0) {
            dataType = *(s32 *)arg0 & 0x300;
            switch (dataType) {
            case 0x100:
                sortMode = *(s32 *)arg0 & 0x60000;
                switch (sortMode) {
                case 0x20000:
                    return *(f32 *)(entryA + 8) < *(f32 *)(entryB + 8) ? -1 : 1;
                case 0x40000:
                    return *(f32 *)(entryA + 8) > *(f32 *)(entryB + 8) ? -1 : 1;
                default:
                    ((void (*)(const char *, ...))Abend_Panic)(lbl_802FDAAC, sortMode);
                    return 0;
                }
            case 0x200:
                sortMode = *(s32 *)arg0 & 0x60000;
                switch (sortMode) {
                case 0x20000:
                    return *(s32 *)(entryA + 8) < *(s32 *)(entryB + 8) ? -1 : 1;
                case 0x40000:
                    return *(s32 *)(entryA + 8) > *(s32 *)(entryB + 8) ? -1 : 1;
                default:
                    ((void (*)(const char *, ...))Abend_Panic)(lbl_802FDAAC, sortMode);
                    return 0;
                }
            default:
                ((void (*)(const char *, ...))Abend_Panic)(lbl_802FDAD8, dataType);
                return 0;
            }
        }
        return -1;
    }
    return *(u8 *)(arg2 + arg3 * 0xC + 0x10);
}

/* Relocate a saved record pointer: add the statistics string archive's base address
 * (the first field of the descriptor pointed to by gStatArchiveDesc) to an archive-relative
 * offset. Used as the apply callback by applyTransformToStatRecords; inverse of statPointerToArchiveOffset. */
/* Relocate a saved record pointer: add the statistics string archive base (first field of *gStatArchiveDesc) to an archive-relative offset. */ s32 statOffsetToArchivePointer(s32 offset) {
    return offset + *gStatArchiveDesc;
}

/* Un-relocate a saved record pointer: subtract the statistics string archive's
 * base address (the first field of the descriptor pointed to by gStatArchiveDesc),
 * turning an in-memory archive pointer back into a relative offset before it is
 * written to the memory card. Inverse of statOffsetToArchivePointer. */
/* Un-relocate a saved record pointer: subtract the statistics archive's base address, giving a memory-card relative offset. */ s32 statPointerToArchiveOffset(s32 pointer) {
    return pointer - *gStatArchiveDesc;
}

#pragma push
#pragma use_lmw_stmw off
/* Apply a transform callback (e.g. statOffsetToArchivePointer when relocating a
 * loaded save) to each active 0x74-byte stat record's base pointer at +0x0 and to
 * each of its *(+0x6C) 0x14-byte subentry pointers at +0x8; +0x70 gates activity. */
void applyTransformToStatRecords(void *entries, s32 count, s32 (*transform)(s32), s32 unused) {
    u8 *entry = (u8 *)entries;
    u8 *subentry;
    s32 entryIndex;
    s32 subIndex;
    for (entryIndex = 0; entryIndex < count; entryIndex++) {
        if (*(u8 *)(entry + 0x70) != 0) {
            *(s32 *)entry = transform(*(s32 *)entry);
            subentry = entry;
            for (subIndex = 0; subIndex < *(s32 *)(entry + 0x6C); subIndex++) {
                *(s32 *)(subentry + 8) = transform(*(s32 *)(subentry + 8));
                subentry += 0x14;
            }
        }
        entry += 0x74;
    }
}
#pragma scheduling invalid_target
#pragma scheduling on
/* Apply a pointer-relocation callback to every record pointer in the statistics
 * buffer: for each of the four slots, relocate the saved records' name pointers
 * (count at +0x6E00, 0x2C-byte records from +0x6E04), then the slot's StatRecord
 * table, and finally the shared global record table past the four slots. */
void relocateStatRecordPointers(void *relocationCallback) {
    s32 slotOffset;
    u8 *entryPtr;
    s32 slotIndex;
    u8 *slotBase;
    s32 entryIndex;
    s32 (*fixupCallback)(s32);

    fixupCallback = (s32 (*)(s32))relocationCallback;
    slotIndex = 0;
    slotOffset = 0;
loop_outer_528:
    entryIndex = 0;
    slotBase = gStatBuffer + slotOffset;
    entryPtr = slotBase;
    while (entryIndex < *(s32 *)(slotBase + STAT_SAVED_COUNT_OFFSET)) {
        *(s32 *)(entryPtr + 4) = fixupCallback(*(s32 *)(entryPtr + 4));
        entryPtr += 0x2C;
        entryIndex += 1;
    }
    ((void (*)(void *, s32, s32 (*)(s32)))applyTransformToStatRecords)(slotBase + STAT_RECORD_TABLE_OFFSET, STAT_RECORD_TABLE_COUNT, fixupCallback);
    slotIndex += 1;
    slotOffset += STAT_SLOT_SIZE;
    if (slotIndex < 4) goto loop_outer_528;
    ((void (*)(void *, s32, s32 (*)(s32)))applyTransformToStatRecords)(gStatBuffer + STAT_GLOBAL_RECORD_TABLE, STAT_RECORD_TABLE_COUNT, fixupCallback);
}
#pragma scheduling reset
extern s32 statOffsetToArchivePointer(s32);
extern void relocateStatRecordPointers(void *);
/* Relocate the statistics record pointers after the "Stat" section is read from the memory card: add the string archive's base address to every saved offset (relocateStatRecordPointers applies statOffsetToArchivePointer). */
/* Relocate stat record pointers into the loaded string archive after the Stat section is read. */ void relocateLoadedStatPointers(void) {
    relocateStatRecordPointers(statOffsetToArchivePointer);
}

extern s32 statPointerToArchiveOffset(s32);
/* Turn every stat record pointer into a memory-card archive offset before the Stat section is written. */
void unrelocateStatRecordsForSave(void) {
    relocateStatRecordPointers(statPointerToArchiveOffset);
}

extern void relocateLoadedStatPointers(void);
extern void unrelocateStatRecordsForSave(void);
extern void noopStatFirstLoadInit(void);
extern void memset(void *, s32, u32);
extern u8 lbl_8055D5D8;
#pragma dont_inline on
/* The 'Stat' section's memory-card callback.  It keeps the four slots' record
 * counts in RAM in step with the buffer, and moves the record pointers onto
 * and back off the string archive around a transfer: relocateLoadedStatPointers adds the
 * archive's address (records hold offsets on the card), unrelocateStatRecordsForSave takes it
 * back off. */
/* Memory-card callback for the 'Stat' section: on load/write events it syncs the four slots' record counts and relocates record pointers between archive pointers and card offsets. */ void statSectionCallback(s32 command) {
    switch (command) {
    case 1: /* the section has just been read off the card */
        relocateLoadedStatPointers();
        STAT_SLOTS[0]->recordCount = STAT_SAVED_COUNT(0);
        STAT_SLOTS[1]->recordCount = STAT_SAVED_COUNT(1);
        STAT_SLOTS[2]->recordCount = STAT_SAVED_COUNT(2);
        STAT_SLOTS[3]->recordCount = STAT_SAVED_COUNT(3);
        if (STAT_FIRST_LOAD != 0) { /* the very first load of the session */
            noopStatFirstLoadInit();
            STAT_FIRST_LOAD = 0;
        }
    case 0: /* the section is about to be read */
        return;
    case 2: /* nothing on the card: start the statistics from empty */
        memset(STAT_BUFFER, 0, STAT_BUFFER_SIZE);
        STAT_SLOTS[0]->recordCount = STAT_SAVED_COUNT(0);
        STAT_SLOTS[1]->recordCount = STAT_SAVED_COUNT(1);
        STAT_SLOTS[2]->recordCount = STAT_SAVED_COUNT(2);
        STAT_SLOTS[3]->recordCount = STAT_SAVED_COUNT(3);
        return;
    case 3: /* the section is about to be written: store archive offsets */
        unrelocateStatRecordsForSave();
        return;
    case 4:
    case 5: /* the section is on the card: the pointers are ours again */
        relocateLoadedStatPointers();
        break;
    default:
        return;
    }
}

extern void Abend_Log(const char *, ...);
extern const char sStatIdentityClearedMsg[];
#pragma scheduling invalid_target
#pragma scheduling on
/* Identity callback (registered via registerIdentCallback): event 0 means a slot was cleared, so drop its records. */
void statIdentityCallback(s32 slot, s32 event) {
    switch (event) {
    case 0:
        Abend_Log(sStatIdentityClearedMsg, slot);
        memset(STAT_BUFFER + slot * STAT_SLOT_SIZE, 0, STAT_SLOT_SIZE);
        STAT_SLOTS[slot]->recordCount = 0;
        break;
    default:
        break;
    }
}
/* One-time statistics initialization hook, called by the 'Stat' memory-card callback on the section's first load; a no-op in this build. */ void noopStatFirstLoadInit(void) {
    /* One-time statistics initialization hook, called by the 'Stat' memory-card
     * callback on the very first load of the section; a no-op in this build. */
}
#pragma paired off
#pragma paired_single off
#pragma use_lmw_stmw off
#pragma scheduling invalid_target

