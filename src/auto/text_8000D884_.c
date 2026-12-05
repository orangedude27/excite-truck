// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int *lbl_8055D46C; /* IdentInfo slot table: *it is the slot in use, entries of 0x18 */
extern int lbl_8055D464;  /* IdentInfo: how many entries the resource table holds */
extern int lbl_80558A88;
extern unsigned char lbl_8055D470;
extern char lbl_802FC240[];
extern int fn_801284E8(const char *, int);
extern void fn_802E6BD8(int, int, int, int, void *);
extern void fn_8000DD98(void);
extern void fn_8000D984(int);
extern void fn_8000DA80(void);
extern void fn_8000DC84(int);
extern int lbl_8055D468;  /* IdentInfo: the allocated block the slot table lives in */
extern unsigned char lbl_8034F650[];
extern void fn_8000DF2C(int);
extern void *memset(void *, int, unsigned int);
extern void fn_80247624(void);
extern void *getLocalizedText(const char *);
extern char lbl_802FC24C[];
extern int fn_80128658(int);
extern void fn_80247624(void);
extern void *getLocalizedText(const char *);
extern char lbl_802FC24C[];
extern int fn_80128658(int);
static inline void copyName(char *dst, const char *src) {
    int n = 0x12;
    char *d = dst;
    char c;
    goto copy;
check:
    if (--n > 0) goto copy;
    d[-1] = 0;
    return;
copy:
    c = *src++;
    *d++ = c;
    if (c != 0) goto check;
}

void fn_8000D884(int arg0, int arg1, int arg2, int arg3, int arg4) {
    int *entry;
    int count;
    int offset;
    int *temp;

    count = lbl_8055D464;
    temp = (int *)(lbl_8034F650 + count * 0x18);
    entry = temp;
    entry[0] = arg0;
    entry[2] = arg2;
    entry[3] = arg3;
    entry[4] = arg4;
    lbl_8055D464 = count + 1;
    entry[1] = arg1;
    entry[5] = lbl_80558A88;
    offset = arg3 * 4;
    lbl_80558A88 += offset;
}

#pragma push
#pragma scheduling invalid_target
void fn_8000D8C8(void) {
    /* Initialize the IdentInfo subsystem: allocate its buffer, register it, then
       run setup for each of the four initial IDs. */
    int id;
    int stack = *(volatile int *)&lbl_80558A88;

    *(volatile unsigned char *)&lbl_8055D470 = 1;
    fn_802E6BD8(0x49646E74, 2,
        (*(volatile int *)&lbl_8055D468 = fn_801284E8(lbl_802FC240, stack)),
        lbl_80558A88, fn_8000DC84);
    lbl_8055D46C = (int *)lbl_8055D468;
    fn_8000DD98();
    for (id = 3; id >= 0; id--) {
        fn_8000D984(id);
        fn_8000DA80();
    }
}
#pragma pop
void fn_8000D94C(void) {
#define gIdentInfoBlock  lbl_8055D468
#define gIdentInfoSlots  lbl_8055D46C
#define MemFree          fn_80128658
    /* Shut the IdentInfo subsystem down: drop its slot table, hand the block
     * it was allocated from (named "IdentInfo") back and forget its address. */
    int zero;
    zero = 0;
    gIdentInfoSlots = (int *)zero;
    MemFree(gIdentInfoBlock);
    gIdentInfoBlock = zero;
#undef MemFree
#undef gIdentInfoSlots
#undef gIdentInfoBlock
}

#pragma push
#pragma optimization_level 2
#pragma scheduling invalid_target
void fn_8000D984(int selectedIndex) {
    int *record;
    int *currentSlotPtr;
    int i;

    fn_8000DF2C(2);
    currentSlotPtr = lbl_8055D46C;
    record = (int *)lbl_8034F650;
    *currentSlotPtr = selectedIndex;
    i = 0;
    goto check;
loop:
    currentSlotPtr = lbl_8055D46C;
    i++;
    *(int *)record[2] = record[3] * *currentSlotPtr + (lbl_8055D468 + record[5]);
    record += 6;
check:
    if (i < lbl_8055D464) goto loop;
    fn_8000DF2C(3);
}
#pragma pop
int fn_8000DA10(void) {
    /* Return the currently selected IdentInfo slot (table of 0x18-byte records). */
    #define gIdentInfoSlots lbl_8055D46C
    return *gIdentInfoSlots;
    #undef gIdentInfoSlots
}

#pragma push
#pragma optimization_level 2
void fn_8000DA1C(const char *name) {
    /* Mark the current IdentInfo slot in use (status 2) and copy a name into its 0x12-byte name field. */
    #define gIdentInfoSlots lbl_8055D46C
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
void fn_8000DA80(void) {
    int *entry;
    int i;

    entry = (int *)((char *)lbl_8055D46C + *lbl_8055D46C * 0x18);
    *(volatile int *)&entry[1] = 0;
    fn_8000DF2C(0);
    entry = (int *)lbl_8034F650;
    i = (int)(entry - (int *)lbl_8034F650);
    goto check;
loop:
    memset(**(void ***)(&entry[2]), 0, entry[3]);
    if (entry[4] != 0)
        ((void (*)(void))entry[4])();
    entry += 6;
    i++;
check:
    if (i < lbl_8055D464) goto loop;
}

/* Mark the currently selected IdentInfo slot as active (state 2). */
void fn_8000DB18(void) {
    int *currentSlot;
    currentSlot = (int *)((char *)lbl_8055D46C + *lbl_8055D46C * 0x18);
    currentSlot[1] = 2;
}

void *fn_8000DB34(int index) {
    /* Return a 0x18-byte table entry's data, loading the fallback resource if not ready. */
    char *entry;
    fn_80247624();
    entry = (char *)lbl_8055D46C + index * 0x18;
    if (*(int *)(entry + 4) == 0)
        return getLocalizedText(lbl_802FC24C);
    return entry + 8;
}

/* Return nonzero when IdentInfo slot 'slot' is in the active state (2). */
int fn_8000DB8C(int slot) {
#define gIdentInfoSlots lbl_8055D46C
    return *(int *)((char *)gIdentInfoSlots + slot * 0x18 + 4) == 2;
#undef gIdentInfoSlots
}

/* Return nonzero when IdentInfo slot 'slot' is unloaded / not ready (state 0). */
int fn_8000DBAC(int slot) {
#define gIdentInfoSlots lbl_8055D46C
    return *(int *)((char *)gIdentInfoSlots + slot * 0x18 + 4) == 0;
#undef gIdentInfoSlots
}

extern int lbl_8055D460;
extern unsigned int lbl_8034F628[];
extern char lbl_802FC264[];
extern void Abend_Log();
#pragma push
#pragma scheduling invalid_target
/* Registers an identity callback if not already present; warns on duplicates. */
void fn_8000DBC8(int callback) {
    int count;
    unsigned int *entry;

    count = lbl_8055D460;
    entry = lbl_8034F628;
    for (; count > 0; count--) {
        if (*entry == (unsigned int)callback) {
            ((void (*)(const char *, ...))Abend_Log)(lbl_802FC264, callback);
            return;
        }
        entry++;
    }
    lbl_8034F628[lbl_8055D460++] = callback;
}
/* CopyPlayerNameSlot: copies a player name string into the given slot's name
 * buffer (0x12 bytes at playerNameBase + slotIndex * 0x12 + 0x64), stopping at
 * a NUL terminator and forcing NUL-termination if the source is truncated. */
void fn_8000DC28(const char *source, int slotIndex) {
#define playerNameBase lbl_8055D46C
    int remaining = 0x12;
    char *slotPtr;
    volatile char *dst;

    slotPtr = (char *)playerNameBase;
    slotPtr += slotIndex * 0x12;
    dst = (volatile char *)(slotPtr + 0x64);
    while ((*dst++ = *source++) != '\0') {
        if (--remaining > 0)
            continue;
        dst[-1] = '\0';
#undef playerNameBase
        return;
    }
#undef playerNameBase
}
int fn_8000DC70(int identIndex) {
    // Address of the 0x12-byte name string for this identifier in the IdentInfo block.
    return (int)((char *)lbl_8055D46C + identIndex * 0x12 + 0x64);
}

#pragma push
#pragma optimization_level reset
#pragma dont_inline on
void fn_8000DC84(int event) {
    int *slotTable;
    int slotState;
    int slotIndex;
    /* Handle IdentInfo events: select the current slot, reset slots, or
     * update the state of each occupied slot. */
    switch (event) {
    case 1:
        fn_8000D984(*lbl_8055D46C);
        break;
    case 2:
        fn_8000DD98();
        break;
    case 3:
        fn_8000DF2C(1);
    case 4:
        slotState = 1;
        for (slotIndex = 1; slotIndex < 20; slotIndex += 6) {
            slotTable = lbl_8055D46C;
            if (slotTable[slotIndex] != 0) slotTable[slotIndex] = slotState;
        }
        break;
    case 5:
        slotState = 2;
        for (slotIndex = 1; slotIndex < 20; slotIndex += 6) {
            slotTable = lbl_8055D46C;
            if (slotTable[slotIndex] != 0) slotTable[slotIndex] = slotState;
        }
        break;
    }
}
#pragma pop
extern char lbl_80558A8C;
extern char lbl_802FC298[];
extern void fn_801345D8(char *, int, const char *, ...);
#pragma ctrloop on
#pragma use_lmw_stmw off
void fn_8000DD98(void)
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
    #define COPY_NAME(dst_expr, src_expr) do { \
        int _n = 0x12; \
        char *_d = (dst_expr); \
        const char *_s = (src_expr); \
        char _c; \
        goto _copy; \
    _check: \
        if (--_n > 0) goto _copy; \
        _d[-1] = 0; \
        break; \
    _copy: \
        _c = *_s++; \
        *_d++ = _c; \
        if (_c != 0) goto _check; \
    } while (0)
    int i;
    int index;
    IdentTable *table;

    table = (IdentTable *)lbl_8055D46C;
    table->activeSlot = 0;
    for (i = 0; i < 4; i++) {
        ((IdentTable *)lbl_8055D46C)->slots[i].state = 0;
        copyName(((IdentTable *)lbl_8055D46C)->slots[i].name, (char *)&lbl_80558A8C);
    }
    for (index = 0; index < 4; index++) {
        fn_801345D8(((IdentTable *)lbl_8055D46C)->names[index], 0x12, lbl_802FC298, index + 1);
        copyName(((IdentTable *)lbl_8055D46C)->names[index],
            getLocalizedText(((IdentTable *)lbl_8055D46C)->names[index]));
        ((IdentTable *)lbl_8055D46C)->ids[index] = -1;
    }
}
#pragma ctrloop reset
#pragma use_lmw_stmw reset
void fn_8000DF2C(int event) {
    /* Notify every registered callback of event, passing the current context
       (*lbl_8055D46C) and the event id. Callbacks are in lbl_8034F628. */
#define callbackTable lbl_8034F628
#define callbackCount lbl_8055D460
#define currentContextPtr lbl_8055D46C
    unsigned int *entry;
    int i;
    i = 0;
    entry = callbackTable;
    while (i < callbackCount) {
        ((void (*)(int, int))*entry)(*currentContextPtr, event);
        entry++;
        i++;
    }
#undef callbackTable
#undef callbackCount
#undef currentContextPtr
}

#pragma scheduling on
#pragma optimization_level 4
#pragma use_lmw_stmw on
extern int lbl_8055D460;
extern unsigned int lbl_8034F628[];
extern char lbl_802FC264[];
extern void Abend_Log();
