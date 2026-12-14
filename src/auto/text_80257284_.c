// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void buildRecordValueTable();
void *constructProfileSelector(void *);
void *UITable_ReadCellText(void *, int, int, int);
void UITable_WriteCell(void *, int, int, void *, int);
void fn_80257A6C(int *, int, int);
void uiCreateTable(int, int, int *);
void uiTableDestroy(int, int);
int fn_80128668(int);
extern int lbl_80563AB8;
int getIdentSlotName(void);
int loadMainMenuResources(void);
int fn_80012780(void);
int unloadModeResources(void);
int runDescriptorUiFlow(int *, int, int, int);
int isDemoRunning(void);
extern char lbl_802FA5E0[], sRecordTableEndEntry[];
extern char lbl_80344CD4[];
extern char lbl_80344CF0[];
extern int lbl_80563AA8, lbl_80563AB0;
extern int lbl_8055B860, lbl_8055BAB8, lbl_8055C1D8, lbl_8055C1E0, lbl_8055C1E8, lbl_8055C1F0;
extern void fn_80236914(void);
int getEveRecordCount(void);
void *getEveRecord(int);
void *getEventContestEntry(int, int);
char *getEventEnvironName(void *);
char *getEventDisplayName(void *);
extern int stricmp(const char *, const char *);
extern char gNameKey[4];
int getContestSlotCount(void);
void *getContestSlotEntry(int);
void *getRaceEventDisplayName(void *);
void *getEventNameById(void *);
void fn_80257BB8(void *, int);
void uiTableClear(void);

#pragma cplusplus on
class MatchDispatch {
public:
    virtual void unused();
    virtual int matches(const char *);
    virtual void unused2();
    virtual void unused3();
    virtual void *fetch(const char *, void *);
};
#pragma cplusplus reset
#pragma push
#pragma use_lmw_stmw off
void fn_80257284(void)
{
  typedef struct 
  {
    int v[5];
  } Header;
  typedef struct 
  {
    int label;
    int type;
    int value;
    int flags;
    int id;
  } Entry;
  typedef struct 
  {
    Header header;
    Entry entries[9];
    int object[0x74];
  } Frame;
  Frame frame;
  int result;
  register int zero asm("r31") = 0;
  register int arg_label asm("r22");
  register int six asm("r23");
  register int setting asm("r24");
  register int minus_one asm("r25") = -1;
  register int mask asm("r26") = 0x1B;
  register int number asm("r27");
  register int second_label asm("r28");
  register int handler asm("r29");
  register int second_count asm("r30") = 0;
  register int *table asm("r7");
  int *p0;
  int *p7;
  int *p21;
  int *p99;
  if (isDemoRunning())
  {
    unloadModeResources();
    fn_80012780();
  }
  constructProfileSelector(frame.object);
  p0 = &frame.object[0];
  p7 = &frame.object[7];
  p21 = &frame.object[21];
  p99 = &frame.object[99];
  frame.entries[0].value = (int) p0;
  frame.entries[0].type = 5;
  frame.entries[0].label = 0;
  frame.entries[0].flags = 0;
  frame.entries[0].id = 0;
  frame.entries[1].type = 13;
  frame.entries[1].label = (int) (&lbl_8055C1D8);
  frame.entries[1].value = (int) p7;
  frame.entries[1].flags = 0;
  frame.entries[1].id = 0;
  frame.entries[2].type = 13;
  frame.entries[2].label = (int) (&lbl_8055C1E0);
  frame.entries[2].value = (int) p21;
  frame.entries[2].flags = 0;
  frame.entries[2].id = 0;
  frame.entries[3].type = 13;
  frame.entries[3].label = (int) (&lbl_8055C1E8);
  frame.entries[3].value = (int) p99;
  frame.entries[3].flags = 0;
  frame.entries[3].id = 0;
  frame.entries[4].type = 13;
  frame.entries[4].label = (int) (&lbl_8055C1F0);
  frame.entries[4].value = (int) p99;
  frame.entries[4].flags = 1;
  frame.entries[4].id = 0;
  getCurrentIdentSlot((int) p99, (int) p21, (int) p7, (float) 13, &lbl_8055C1D8, &lbl_8055C1E0, &lbl_8055C1E8, &lbl_8055C1F0);
  result = getIdentSlotName();
  frame.entries[5].value = result;
  table = (int *) (((char *) (&lbl_802FA5E0)) - 4);
  frame.header.v[0] = *(++table);
  frame.header.v[1] = (int) frame.entries;
  frame.header.v[2] = table[2];
  frame.header.v[3] = table[3];
  frame.header.v[4] = table[4];
  arg_label = (int) (&lbl_80344CD4);
  number = 3;
  six = 6;
  setting = (int) (&lbl_8055B860);
  minus_one = -1;
  mask = 0x1B;
  second_label = (int) (&lbl_8055BAB8);
  handler = (int) fn_80236914;
  frame.entries[5].label = arg_label;
  frame.entries[5].type = number;
  frame.entries[5].flags = second_count;
  frame.entries[5].id = zero;
  frame.entries[6].label = setting;
  frame.entries[6].type = six;
  frame.entries[6].value = zero;
  frame.entries[6].flags = minus_one;
  frame.entries[6].id = mask;
  number = 8;
  frame.entries[7].label = second_label;
  frame.entries[7].type = number;
  frame.entries[7].value = handler;
  frame.entries[7].flags = 2;
  frame.entries[7].id = zero;
  frame.entries[8].label = *((int *) (&sRecordTableEndEntry));
  frame.entries[8].type = *((int *) (((char *) (&sRecordTableEndEntry)) + 4));
  frame.entries[8].value = *((int *) (((char *) (&sRecordTableEndEntry)) + 8));
  frame.entries[8].flags = *((int *) (((char *) (&sRecordTableEndEntry)) + 12));
  frame.entries[8].id = *((int *) (((char *) (&sRecordTableEndEntry)) + 16));
  if (runDescriptorUiFlow((int *) (&frame.header), -999, -999, 1) == (-1))
  {
    if (isDemoRunning() & 0xFFFF)
    {
      unloadModeResources();
      loadMainMenuResources();
    }
  }
  destroyProfileSelector((int) frame.object, -1);
}
#pragma pop

#pragma scheduling invalid_target
/* Constructor of the profile/record selector: sets its vtable and creates the profile-list (0x1C, 0x28-wide rows), record-list (0x54, 0x40-wide) and record-value (0x18C) UITables. */ void *constructProfileSelector(void *selector) {
    /* Initialize the object's vtable and sub-tables at +0x1C, +0x54, and +0x18C. */
    #define kVTable lbl_80344CF0
    #define kSubTableSizesA lbl_80563AA8
    #define kSubTableSizesB lbl_80563AB0
    #define InitSubTable uiCreateTable
    #define InitValueTable fn_80257B7C

    *(int *)selector = (int)&kVTable;
    *(int *)((char *)selector + 0x14) = 0;
    ((void (*)(int, int, int, int *))InitSubTable)((int)((char *)selector + 0x1C), 0x28, 2, &kSubTableSizesA);
    ((void (*)(int, int, int, int *))InitSubTable)((int)((char *)selector + 0x54), 0x40, 2, &kSubTableSizesB);
    InitValueTable((int)((char *)selector + 0x18C));
    return selector;

    #undef kVTable
    #undef kSubTableSizesA
    #undef kSubTableSizesB
    #undef InitSubTable
    #undef InitValueTable
}
#pragma scheduling on

/* Destructor of the profile/record selector the menu of fn_80257284 builds on
   its stack (vtable lbl_80344CF0): clear the three UITables the object owns -
   the profile list, the records of the profile selected in it, and the
   seven-row value list of the record selected there - and free the object
   itself only when the deleting flag is set (the caller above passes -1, it
   sits on the stack). */
/* Destructor of the profile/record selector: destroys its three UITables (profile list, record list, record values) and frees the object when deletingFlag > 0. */ int destroyProfileSelector(int self, int deletingFlag) {
    /* The object's three UITables, by offset; constructProfileSelector builds them. */
    enum {
        PROFILE_TABLE = 0x1C, /* the profiles by name (buildProfileSelectorTable) */
        RECORD_TABLE = 0x54,  /* the records of the selected profile */
        VALUE_TABLE = 0x18C   /* the selected record's seven values (buildRecordValueTable) */
    };
    int valueTable;
    #define Table_dtor     uiTableDestroy
    #define Mem_freeObject fn_80128668

    if (self != 0) {
        valueTable = self + VALUE_TABLE;
        if (valueTable != 0) {
            Table_dtor(valueTable, 0);
        }
        Table_dtor(self + RECORD_TABLE, -1);
        Table_dtor(self + PROFILE_TABLE, -1);
        if (deletingFlag > 0) {
            Mem_freeObject(self);
        }
    }

    #undef Table_dtor
    #undef Mem_freeObject
    return self;
}

#pragma use_lmw_stmw off
#pragma cplusplus on
/* Build the profile-name table (+0x1C) of a settings selector: for every
 * registered event that carries a contest matching the "name" key, append its
 * profile name as a new row (key column then display column) unless that name is
 * already present; then select the first row and mark the table built. */
extern "C" void buildProfileSelectorTable(void *arg0, void *arg1) {
    typedef struct {
        char pad0[0x18];
        int selectedIndex;
        char table_1c[8];
        int rowCount;
        char pad28[0x24];
        int modified;
        char built;
    } Selector;
    typedef struct {
        char pad[8];
        char name[8];
    } Entry;
    Selector *selector = (Selector *)arg0;
    int matched;
    int eventIndex;
    int contestIndex;
    int profileName;
    int rowIndex;
    Entry *eventRecord;
    char *existingName;

    selector->selectedIndex = 0;
    eventIndex = 0;
    while (eventIndex < getEveRecordCount()) {
        eventRecord = (Entry *)getEveRecord(eventIndex);
        matched = 0;
        contestIndex = 0;
        while (matched == 0 && contestIndex < *(int *)((char *)eventRecord + 0x70)) {
            if (((MatchDispatch *)*(void **)((char *)getEventContestEntry(eventIndex, contestIndex) + 0x20))->matches(gNameKey) != 0) {
                matched = 1;
            }
            contestIndex++;
        }
        if (matched != 0) {
            profileName = (int)getEventEnvironName(&eventRecord->name);
            matched = 0;
            rowIndex = 0;
            while (matched == 0 && rowIndex < selector->rowCount) {
                existingName = (char *)UITable_ReadCellText(&selector->table_1c, rowIndex, 1, 0);
                if (stricmp((char *)profileName, existingName) == 0) {
                    matched = 1;
                }
                rowIndex++;
            }
            if (matched == 0) {
                matched = selector->rowCount;
                UITable_WriteCell(&selector->table_1c, matched, 1, (void *)profileName, 0);
                UITable_WriteCell(&selector->table_1c, matched, 0, getEventDisplayName(&eventRecord->name), 0);
            }
        }
        eventIndex++;
    }
    selector->modified = 0;
    UITable_WriteCell(&selector->table_1c, selector->modified, 0,
                      UITable_ReadCellText(&selector->table_1c, 0, 0, 0), 1);
    selector->built = 1;
}

#pragma scheduling invalid_target
extern "C" void fn_802576EC(void *arg0) {
    char *self = (char *)arg0;
    char *entry;
    register int pos;
    char *key;
    int i;
    int mode;
    char *name;
    MatchDispatch *obj;

    if (*(unsigned char *)(self + 0x50) != 0) {
        key = (char *)UITable_ReadCellText(self + 0x1C, *(int *)(self + 0x4C), 1, 0);
        ((void (*)(void *))uiTableClear)(self + 0x54);
        i = 0;
        while (i < getContestSlotCount()) {
            entry = (char *)getContestSlotEntry(i);
            obj = *(MatchDispatch **)(entry + 0x20);
            if (obj->matches(gNameKey) != 0) {
                name = getEventEnvironName((*(MatchDispatch **)(entry + 0x20))->fetch((const char *)&lbl_8055C1D8, (char *)getEveRecord(*(int *)(entry + 4)) + 8));
                if (stricmp(name, key) == 0) {
                    pos = *(int *)(self + 0x5C);
                    UITable_WriteCell(self + 0x54, pos, 0, getRaceEventDisplayName(*(void **)(entry + 8)), 0);
                    UITable_WriteCell(self + 0x54, pos, 1, getEventNameById(*(void **)(entry + 8)), 0);
                    *(int *)(self + pos * 4 + 0x8C) = *(int *)entry;
                }
            }
            i++;
        }
        *(int *)(self + 0x84) = 0;
        *(unsigned char *)(self + 0x88) = 1;
        *(unsigned char *)(self + 0x50) = 0;
    }
    if (*(unsigned char *)(self + 0x88) != 0) {
        if (*(int *)(self + 0x5C) > 0) {
            fn_80257BB8(self + 0x18C, *(int *)(self + *(int *)(self + 0x84) * 4 + 0x8C));
        } else {
            ((void (*)(void *))uiTableClear)(self + 0x18C);
        }
        *(unsigned char *)(self + 0x88) = 0;
    }
    mode = *(int *)(self + 0x18) == 0 ? 1 : 2;
    UITable_WriteCell(self + 0x1C, *(int *)(self + 0x4C), 0, UITable_ReadCellText(self + 0x1C, *(int *)(self + 0x4C), 0, 0), mode);
    if (*(int *)(self + 0x5C) > 0) {
        mode = *(int *)(self + 0x18) == 1 ? 1 : 2;
        UITable_WriteCell(self + 0x54, *(int *)(self + 0x84), 0, UITable_ReadCellText(self + 0x54, *(int *)(self + 0x84), 0, 0), mode);
    }
}
#pragma scheduling on

#pragma cplusplus reset

/* Handle profile/record selector navigation events: 0x125/0x127 switch focus between the profile and record groups, 0x126/0x128 move the highlighted row in the focused group and mark its table modified. */ int handleProfileSelectorEvent(void *menu, int eventId) {
    char *self = (char *)menu;
    switch (eventId) {
    case 0x125:
        if (*(int *)(self + 0x18) == 1)
            *(int *)(self + 0x18) = 0;
        goto return_one;
    case 0x127:
        if (*(int *)(self + 0x18) == 0 && *(int *)(self + 0x5C) > 0)
            *(int *)(self + 0x18) = 1;
        goto return_one;
    case 0x126:
    case 0x128:
        switch (*(int *)(self + 0x18)) {
        case 0: {
            int increment = (unsigned int)eventId == 0x128u;
            int itemCount;
            UITable_WriteCell(self + 0x1C, *(int *)(self + 0x4C), 0,
                        UITable_ReadCellText(self + 0x1C, *(int *)(self + 0x4C), 0, 0), 0);
            itemCount = *(int *)(self + 0x24);
            fn_80257A6C((int *)(self + 0x4C), increment ? 1 : -1, itemCount);
            *(char *)(self + 0x50) = 1;
            goto return_one;
        }
        case 1: {
            int increment = (unsigned int)eventId == 0x128u;
            int itemCount;
            UITable_WriteCell(self + 0x54, *(int *)(self + 0x84), 0,
                        UITable_ReadCellText(self + 0x54, *(int *)(self + 0x84), 0, 0), 0);
            itemCount = *(int *)(self + 0x5C);
            fn_80257A6C((int *)(self + 0x84), increment ? 1 : -1, itemCount);
            *(char *)(self + 0x88) = 1;
            goto return_one;
        }
        }
        goto return_one;
    }
    return 0;
return_one:
    return 1;
}

/* Advance a selector index by a delta (+1/-1), wrapping it into [0, count).
 * Adding count before the modulo keeps negative steps positive. */
void fn_80257A6C(int *index, int delta, int count) { *index = (*index + (count + delta)) % count; }

int getCurrentIdentSlot(void);
int lookupStatTypeById(int);
void *getStatTypeName(void);
void initRecordValue(void *, int, int, int, int);
int statValueIsSet(void *);
void *fn_8001BD38(void *, void *, int);
void uiTableClear(void);
extern char notSetText[];

/* A "UITB" text table: rows of strings packed into one character buffer, each
   row rowSize bytes and each column a fixed offset/size inside it.
   Built by uiCreateTable, cleared by uiTableClear, cells written by UITable_WriteCell
   and read back by UITable_ReadCellText. */
struct UITable {
    char *text;               /* 0x00 every cell's string */
    int columns;              /* 0x04 */
    int rowsUsed;             /* 0x08 highest row written + 1 */
    int rows;                 /* 0x0C capacity */
    int rowsInit;             /* 0x10 capacity the text buffer was sized for */
    int rowSize;              /* 0x14 bytes of text per row */
    int *columnSizes;         /* 0x18 string capacity of each column */
    int *columnStarts;        /* 0x1C where each column starts in a row */
    int cursor;               /* 0x20 */
    int updates;              /* 0x24 bumped by every change */
    int magic;                /* 0x28 'UITB' */
    int field_2C;             /* 0x2C -1 as built */
    int recordSet;            /* 0x30 which set of records to list */
};

/* One record of the listed set, as filled in by initRecordValue: the config node
   carrying the record plus the value stored for it. */
struct RecordValue {
    int context;              /* 0x00 profile/archive the record belongs to */
    int flags;                /* 0x04 record id, with its value format in bits 8-9 */
    int recordSet;            /* 0x08 set the record's node name is looked up in */
    int entryIndex;           /* 0x0C entry within the record table */
    unsigned char found;      /* 0x10 the record's config node has a value */
    int nodeValue;            /* 0x14 value read straight from the config node */
    void *entries;            /* 0x18 record table holding entryIndex */
    int value;                /* 0x1C value stored for the entry */
    unsigned char changed;    /* 0x20 */
};
#pragma dont_inline on
/* Rebuild the seven-row record list for the set selected in table->recordSet:
   column 0 gets the record's name and column 1 its value formatted into text,
   or "Not set!" when the record has no value. */
/* Rebuild the seven value rows of a settings selector: row i names stat type i+1 in column 0 and shows its stored value formatted in column 1, or notSetText when the record has no value. */ void buildRecordValueTable(struct UITable *table) {
    struct RecordValue recordValue;
    char valueText[0x14];
    int row;
    int statType;

    ((void (*)(void *))uiTableClear)(table);
    row = 0;
    do {
        statType = lookupStatTypeById(row + 1);
        UITable_WriteCell(table, row, 0, getStatTypeName(), 0);
        initRecordValue(&recordValue, getCurrentIdentSlot(), statType, table->recordSet, 0);
        if (statValueIsSet(&recordValue) != 0) {
            UITable_WriteCell(table, row, 1, fn_8001BD38(&recordValue, valueText, 0x14), 0);
        } else {
            UITable_WriteCell(table, row, 1, &notSetText, 0);
        }
        row += 1;
    } while (row < 7);
}
#pragma dont_inline reset

#pragma scheduling invalid_target
int fn_80257B7C(int table) {
#define InitSubTable uiCreateTable
#define kValueColumnWidths lbl_80563AB8
#define VALUE_TABLE_ROWS 7
#define VALUE_TABLE_COLUMNS 2
    /* RealName: InitValueTable - initialize the 7x2 value UITable (two 20-wide
     * columns) at object+0x18C and return the table pointer. */
    ((int (*)(int, int, int, int *))InitSubTable)(table, VALUE_TABLE_ROWS, VALUE_TABLE_COLUMNS, &kValueColumnWidths);
    return table;
#undef InitSubTable
#undef kValueColumnWidths
#undef VALUE_TABLE_ROWS
#undef VALUE_TABLE_COLUMNS
}
#pragma scheduling on

/* Point the value table at one of the records (its recordSet, +0x30) and rebuild
 * its seven rows to list that record's values. */
void fn_80257BB8(void *table, int recordSet) {
    ((struct UITable *)table)->recordSet = recordSet;
    buildRecordValueTable((struct UITable *)table);
}
