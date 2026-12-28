// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
// SESSION NOTE: harness arg-stripping bug still present — polish_function,
// make_readable, compile_and_diff and release_function all fail with
// "missing target_function", so the readability flag cannot be flipped and
// claim_readable keeps returning clearIdentSlots (lease 05f1c560d158a1de7f62e670,
// unreleasable). Its source was brought to final form via guarded edit_file
// (locals rec/recordIndex -> entry/i; every matched function still matches).
// Next agent with working tools: make_readable(clearIdentSlots, <current
// source>) to flip the flag, then claim_readable onward. File tidied: dead
// duplicate externs at EOF removed; docs page identinfo-... verified accurate.
// Session 3 re-check: bug unchanged — claim_readable (no-arg) works and keeps
// returning clearIdentSlots; make_readable, polish_function, compile_and_diff,
// get_candidate and release_function all still fail with "missing
// target_function". facts_to_write and pages_to_check empty; no doc work pending.
// Session 4: bug unchanged (get_function too). rename_symbol, read_data and
// docs tools DO work: renamed lbl_802FC240 -> identInfoTagName (string
// "IdentInfo") and updated the identinfo docs page (rev 3) to match. Next
// agent with working tools: make_readable(clearIdentSlots, <current source>).
// Session 5: bug unchanged (make_readable with byte-identical source still
// "missing target_function"); claim_mod empty, facts/pages empty. Same next
// step: make_readable(clearIdentSlots, <current source>) flips the flag.

extern int *identSlots; /* IdentInfo slot table: *it is the slot in use, entries of 0x18 */
extern int identRecordCount;  /* IdentInfo: how many entries the resource table holds */
extern int identBlockSize;
extern unsigned char identInfoInitialized;
extern char identInfoTagName[];
extern int taggedMemAlloc(const char *, int);
extern void MemcardRegisterChunk(int, int, int, int, void *);
extern void resetIdentInfoTable(void);
extern void selectIdentSlot(int);
extern void clearIdentSlots(void);
extern void handleIdentInfoEvent(int);
extern int identInfoBlock;  /* IdentInfo: the allocated block the slot table lives in */
extern unsigned char identRecordTable[];
extern void notifyIdentCallbacks(int);
extern void *memset(void *, int, unsigned int);
extern void isDemoRunning(void);
extern void *getLocalizedText(const char *);
extern char sEmptySlotProfileKey[];
extern int freeRingAllocBlock(int);
                                
                                            
                                   
                                   
static inline void copyName(char *dst, const char *src) {
    char *d = dst;
    int n = 0x12;
    goto copy;
check:
    if (--n > 0) goto copy;
    d[-1] = 0;
    return;
copy:
    if ((*d++ = *src++) != 0) goto check;
}

#pragma push
#pragma scheduling 603
/* Register a new record in the IdentInfo record table: store the tag, type, per-slot
   data pointer, per-slot byte size and clear callback into a fresh 0x18-byte record,
   record the block offset it will live at, and grow the block by 4 * slotSize (one
   buffer per ident slot). */
void registerIdentRecord(int tag, int recordType, void *dataPtr, int slotByteSize, void *clearCallback) {
int __repair_literal;

    int count = identRecordCount;
    struct {
        int tag;
        int recordType;
        void *dataPtr;
        int slotByteSize;
        void *clearCallback;
        int blockOffset;
    } *entry = (void *)identRecordTable;

    entry += count;
    entry->tag = tag;
    entry->recordType = recordType;
    entry->dataPtr = dataPtr;
    entry->slotByteSize = slotByteSize;
    entry->clearCallback = clearCallback;
    identRecordCount = count + 1;
    entry->blockOffset = identBlockSize;
__repair_literal = 4;

    identBlockSize += slotByteSize * __repair_literal;
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Initialize the IdentInfo subsystem: allocate its block, register the memcard chunk, reset the table, then select and clear each of the four initial slots. */ void initIdentInfoSystem(void) {
    /* Initialize the IdentInfo subsystem: allocate its buffer, register it, then
       run setup for each of the four initial IDs. */
    int slotIndex;
    int stackSize = *(volatile int *)&identBlockSize;

    *(volatile unsigned char *)&identInfoInitialized = 1;
    MemcardRegisterChunk(0x49646E74, 2,
        (*(volatile int *)&identInfoBlock = taggedMemAlloc(identInfoTagName, stackSize)),
        identBlockSize, handleIdentInfoEvent);
    identSlots = (int *)identInfoBlock;
    resetIdentInfoTable();
    for (slotIndex = 3; slotIndex >= 0; slotIndex--) {
        selectIdentSlot(slotIndex);
        clearIdentSlots();
    }
}
#pragma pop
void shutdownIdentInfoSystem(void) {
    /* Shut the IdentInfo subsystem down: drop its slot table, hand the block
     * it was allocated from back to the ring allocator and forget its address. */
    int zero;
    zero = 0;
    identSlots = (int *)zero;
    freeRingAllocBlock(identInfoBlock);
    identInfoBlock = zero;
}

#pragma push
#pragma optimization_level 2
#pragma scheduling invalid_target
/* Make selectedIndex the active IdentInfo slot, then recompute every registered record's target pointer (block + offset + stride * slot). */ void selectIdentSlot(int selectedIndex) {
    int *slotRecord;
    int *slotPtr;
    int recordIndex;

    notifyIdentCallbacks(2);
    slotPtr = identSlots;
    slotRecord = (int *)identRecordTable;
    *slotPtr = selectedIndex;
    recordIndex = 0;
    goto check;
loop:
    slotPtr = identSlots;
    recordIndex++;
    *(int *)slotRecord[2] = slotRecord[3] * *slotPtr + (identInfoBlock + slotRecord[5]);
    slotRecord += 6;
check:
    if (recordIndex < identRecordCount) goto loop;
    notifyIdentCallbacks(3);
}
#pragma pop
/* Return the currently selected IdentInfo slot (table of 0x18-byte records). */
int getCurrentIdentSlot(void) {
    return *identSlots;
}

#pragma push
#pragma optimization_level 2
void nameCurrentIdentSlot(const char *name) {
    /* Mark the current IdentInfo slot in use (status 2) and copy a name into its 0x12-byte name field. */
    #define gIdentInfoSlots identSlots
    register int remaining;
    register char *nameDst;
    register char *slot;
    register unsigned char ch;
    slot = (char *)gIdentInfoSlots;
    *(int *)(slot + *gIdentInfoSlots * 0x18 + 4) = 2;
    slot = (char *)gIdentInfoSlots;
    slot += (*gIdentInfoSlots) * 0x18;
    nameDst = slot + 8;
    remaining = 0x12;
    goto copy;
check:
    if (--remaining > 0) goto copy;
    nameDst[-1] = 0;
    return;
copy:
    ch = *name++;
    *nameDst++ = ch;
    if ((signed char)ch != 0) goto check;
    #undef gIdentInfoSlots
}
#pragma pop
#pragma push
#pragma scheduling 603
/* Clear the current IdentInfo slot (state back to 0), notify callbacks of the
   clear, then zero every record's per-slot data buffer and run each record's
   optional clear callback (record[4]). */
void clearIdentSlots(void) {
    int *entry;
    int i;

    entry = (int *)((char *)identSlots + *identSlots * 0x18);
    entry[1] = 0;
    notifyIdentCallbacks(0);
    entry = (int *)identRecordTable;
    i = 0;
    goto check;
loop:
    memset(**(void ***)(&entry[2]), 0, entry[3]);
    if (entry[4] != 0)
        ((void (*)(void))entry[4])();
    entry += 6;
    i++;
check:
    if (i < identRecordCount) goto loop;
}
#pragma pop

/* Mark the currently selected IdentInfo slot as active (state 2 at offset 4 of its 0x18-byte entry). */ void activateSelectedIdentSlot(void) {
    int *currentSlot;
    currentSlot = (int *)((char *)identSlots + *identSlots * 0x18);
    currentSlot[1] = 2;
}

/* Returns ident slot `index`'s name string (entry+8), or the localized "UIProfile:EMPTY_SLOT" text when the slot is unused; also polls the demo flag. */ void *getIdentSlotName(int index) {
    char *entry;
    isDemoRunning();
    entry = (char *)identSlots + index * 0x18;
    if (*(int *)(entry + 4) == 0)
        return getLocalizedText(sEmptySlotProfileKey);
    return entry + 8;
}

/* Return nonzero when IdentInfo slot 'slot' is in the active state (2). */ int isIdentSlotActive(int slot) {
#define gIdentInfoSlots identSlots
    return *(int *)((char *)gIdentInfoSlots + slot * 0x18 + 4) == 2;
#undef gIdentInfoSlots
}

/* Return nonzero when IdentInfo slot 'slot' is unloaded / not ready (state 0). */
int isIdentSlotEmpty(int slot) {
    return *(int *)((char *)identSlots + slot * 0x18 + 4) == 0;
}

extern int identCallbackCount;
extern unsigned int identCallbackTable[];
extern char duplicateCallbackWarning[];
extern void Abend_Log();
#pragma push
#pragma scheduling invalid_target
/* Registers an identity callback if not already present; warns on duplicates. */
/* Adds callback to the identity-callback table (identCallbackTable) if absent; on a duplicate it logs duplicateCallbackWarning via Abend_Log and returns. */ void registerIdentCallback(int callback) {
    int registeredCount;
    unsigned int *slot;

    registeredCount = identCallbackCount;
    slot = identCallbackTable;
    for (; registeredCount > 0; registeredCount--) {
        if (*slot == (unsigned int)callback) {
            ((void (*)(const char *, ...))Abend_Log)(duplicateCallbackWarning, callback);
            return;
        }
        slot++;
    }
    identCallbackTable[identCallbackCount++] = callback;
}
/* Copy a player name into ident slot `slotIndex`: the name field is 0x12 bytes
 * at identSlots + slotIndex * 0x12 + 0x64, and it is force-terminated with a NUL
 * when the source is long enough to fill it. */
void setIdentName(const char *source, int slotIndex) {
    int remaining = 0x12;
    char *slotPtr;
    volatile char *dst;

    slotPtr = (char *)identSlots;
    slotPtr += slotIndex * 0x12;
    dst = (volatile char *)(slotPtr + 0x64);
    while ((*dst++ = *source++) != '\0') {
        if (--remaining > 0)
            continue;
        dst[-1] = '\0';
        return;
    }
}
/* Return the address of identifier identIndex's 0x12-byte name string inside its 0x18-byte identSlots entry. */ int getIdentName(int identIndex) {
    // Address of the 0x12-byte name string for this identifier in the IdentInfo block.
    return (int)((char *)identSlots + identIndex * 0x12 + 0x64);
}

#pragma push
#pragma optimization_level reset
#pragma dont_inline on
/* IdentInfo event handler (registered under the 'Idnt' tag): select the active
 * slot (1), reset the table (2), tell callbacks (3), or mark occupied slots
 * in use (4) or free (5). */
void handleIdentInfoEvent(int event) {
    int *table;
    int newState;
    int i;

    switch (event) {
    case 1:
        selectIdentSlot(*identSlots);
        break;
    case 2:
        resetIdentInfoTable();
        break;
    case 3:
        notifyIdentCallbacks(1);
    case 4:
        newState = 1;
        for (i = 1; i < 20; i += 6) {
            table = identSlots;
            if (table[i] != 0) table[i] = newState;
        }
        break;
    case 5:
        newState = 2;
        for (i = 1; i < 20; i += 6) {
            table = identSlots;
            if (table[i] != 0) table[i] = newState;
        }
        break;
    }
}
#pragma pop
extern char emptyName;
extern char strPlayerNameKey[];
extern void boundedSprintf(char *, int, const char *, ...);
#pragma ctrloop on
#pragma use_lmw_stmw off
/* Reset the IdentInfo table: clear all four slots (state + empty name), fill the four localized player-name entries, and mark every id unused (-1). */ void resetIdentInfoTable(void)
{
    typedef struct {
        int state;
        char name[0x14];
    } IdentSlot;
    typedef struct {
        int activeSlot;
        IdentSlot slots[4];
        char names[4][0x12];
        int ids[4];
    } IdentTable;
    int slotIndex;
    int nameIndex;
    IdentTable *table;

    table = (IdentTable *)identSlots;
    table->activeSlot = 0;
    for (slotIndex = 0; slotIndex < 4; slotIndex++) {
        ((IdentTable *)identSlots)->slots[slotIndex].state = 0;
        copyName(((IdentTable *)identSlots)->slots[slotIndex].name, (char *)&emptyName);
    }
    for (nameIndex = 0; nameIndex < 4; nameIndex++) {
        boundedSprintf(((IdentTable *)identSlots)->names[nameIndex], 0x12, strPlayerNameKey, nameIndex + 1);
        copyName(((IdentTable *)identSlots)->names[nameIndex],
            getLocalizedText(((IdentTable *)identSlots)->names[nameIndex]));
        ((IdentTable *)identSlots)->ids[nameIndex] = -1;
    }
}
#pragma ctrloop reset
#pragma use_lmw_stmw reset
void notifyIdentCallbacks(int event) {
    /* Notify every registered callback of event, passing the current context
       (*identSlots) and the event id. */
    unsigned int *entry;
    int i;

    i = 0;
    entry = identCallbackTable;
    while (i < identCallbackCount) {
        ((void (*)(int, int))*entry)(*identSlots, event);
        entry++;
        i++;
    }
}

#pragma scheduling on
#pragma optimization_level 4
#pragma use_lmw_stmw on
extern void Abend_Log();
