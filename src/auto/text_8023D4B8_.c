  // Code of main that had no source file yet: decomp.wtf gave it this one.
  // split_file divides it into the game's real files (file_status shows its range).
  
      typedef signed int s32;
extern __declspec(section ".sdata") char gBrakingLabel[];
extern __declspec(section ".sdata") char gViewLabel[];
extern __declspec(section ".sdata") char gHornLabel[];
extern __declspec(section ".sdata") char gJBLeftLabel[];
extern __declspec(section ".sdata") char gPOVAnyLabel[];
extern __declspec(section ".sdata") char gHorn2Label[];
extern __declspec(section ".sdata") char gJBUpLabel[];
extern __declspec(section ".sdata") char gJBDownLabel[];
/* Zero-filled sentinel passed as the value to clear a control binding. */
extern __declspec(section ".sdata") int gEmptyControlName;
/* Forward a formatted message to the abnormal-end logger's sink without the panic prefix. */
extern void Abend_Log(void *);
/* No-op rjoy hook from control-scheme setup: passed 1 for schemes 0/2 and 0 for
   schemes 1/3 to toggle rumble; empty in this build. */
extern void rjoySchemeRumbleToggleNoop(int);
/* Initialize the four-entry player-to-control-slot map (mapping[i] = i). */
extern void initContextLeagueMap(void);
#pragma dont_inline getControlScheme

/* One row of the configurable-control table at gDefaultControls (17 rows): the name of a
   control action ("steer_left", "throttle", "e_brake", ...) and the input binding it
   gets back when the control defaults are restored ("Joy Left", "Button 1", "" = none). */
typedef struct DefaultControl {
    char *name;
    char *binding;
} DefaultControl;
#define NUM_DEFAULT_CONTROLS 0x11

/* One row of the control list at gControlInfoTable (0x1D rows), which get_control_info
   (getControlInfo) searches by name; see the "get_control_info: %s was not found in
   all_controls." check there. */
typedef struct ControlInfo {
    int unk0;
    char *name;
} ControlInfo;
#define NUM_CONTROL_INFOS 0x1D

extern void setStringOption(int, int, void *);
extern void loadControlBinding(const char *, int, int);
extern int gEmptyControlName;
extern char lbl_802FA218[];
extern char lbl_80341B8C[];
extern void setControlBindingEntryName(void *);
extern void *lbl_8055F190;
extern int lbl_8055F194;
extern void clearUITableRow(void *, int);
extern void UITable_SelectRow(void *, int, int);
extern void *lbl_8055F19C;
extern void *lbl_8055F190;
extern void applyControlDefaults(void *, int, int);
extern void refreshControlBindings(void *);
  extern void *gControlScheme;
  extern s32 resetControlDefaults(void);
  extern char gDefaultControls[];
  extern s32 stricmp(const char *, const char *);
  extern char gControlInfoTable[];
  extern char msgControlInfoNotFound[];
  extern s32 Abend_Panic(const char *, ...);
  extern char *gNothingLabel;
  extern void writeControlBindingText(void *, s32, void *);
extern void uiTableClear();
extern void initDriverSystem(void);
extern void shutdownDriverInterfaces(void);
extern void uiTableDestroy(void *, int);
extern int getControllerSocketName(int, void *, int, int, void *, int, void *, int);
extern int getCurrentIdentSlot(void);
extern int getIdentSlotName(void);
extern int lbl_8055BC58;
extern int lbl_8055BC60;
extern int lbl_802FA258[];
extern char lbl_803419EC[];
extern char lbl_80341A00[];
typedef struct Rec_8023D4B8 {
    void *name;
    int type;
    void *arg;
    int x;
    int id;
} Rec_8023D4B8;
extern int fn_8023DD80(void);
extern int handleControlDefaultsCommand(void);
extern int selectPreviousControl(void);
extern int selectNextControl(void);
extern void *createContextControlTable(void *, int);
extern void *lbl_8055F198;
extern int sParameterBlock[];
extern int sEmptyItemLabel;
extern int getOrCreateDriverInterface(void);
extern int findContextLeagueIndex(int);
extern int runDescriptorUiFlow(int *, int, int, int, int, int, int, int);
extern void saveStackHeads(void);
extern void restoreStackHeads(void);
extern void UITable_WriteCell(void *, int, int, long, int);
#pragma scheduling invalid_target
void fn_8023D4B8(int arg0) {
#pragma use_lmw_stmw off
    int ctx[14];
    Rec_8023D4B8 recs[10];
    int tbl[5];
    int i;
    int r7;
    int x7;
    int x8;
    lbl_8055F19C = (void *)arg0;
    saveStackHeads();
    setBaseEntryCount(1);
    initLeagueEntry(arg0, 0);
    initDriverSystem();
    findContextLeagueIndex(arg0);
    lbl_8055F198 = (void *)getOrCreateDriverInterface();
    createContextControlTable(ctx, arg0);
    lbl_8055F190 = ctx;
    recs[0].name = &lbl_8055BC58; recs[0].type = 0xD; recs[0].arg = ctx; recs[0].x = 0; recs[0].id = 0;
    recs[1].name = &lbl_8055BC60; recs[1].type = 0xD; recs[1].arg = ctx; recs[1].x = 1; recs[1].id = 0;
    recs[2].type = 6; recs[2].name = &sEmptyItemLabel; recs[2].arg = (void *)selectNextControl; recs[2].x = 0; recs[2].id = 0x128;
    recs[3].type = 6; recs[3].name = &sEmptyItemLabel; recs[3].arg = (void *)selectPreviousControl; recs[3].x = 0; recs[3].id = 0x126;
    recs[4].type = 6; recs[4].name = &sEmptyItemLabel; recs[4].arg = (void *)fn_8023DD80; recs[4].x = 0; recs[4].id = 0xD;
    recs[5].type = 6; recs[5].name = &sEmptyItemLabel; recs[5].arg = 0; recs[5].x = -1; recs[5].id = 0x1B;
    recs[6].type = 6; recs[6].name = &sEmptyItemLabel; recs[6].arg = (void *)handleControlDefaultsCommand; recs[6].x = 0; recs[6].id = 0x6F;
    x7 = 0;
    r7 = ((int (*)(int))getControllerSocketName)(arg0);
    recs[7].name = lbl_803419EC; recs[7].type = 3; recs[7].arg = (void *)r7; recs[7].x = x7; recs[7].id = 0;
    x8 = 0;
    getCurrentIdentSlot();
    i = getIdentSlotName();
    recs[8].type = 3; recs[8].name = lbl_80341A00; recs[8].arg = (void *)i; recs[8].x = x8; recs[8].id = 0;
    recs[9].name = (void *)sParameterBlock[0];
    recs[9].type = sParameterBlock[1];
    recs[9].arg = (void *)sParameterBlock[2];
    recs[9].x = sParameterBlock[3];
    recs[9].id = sParameterBlock[4];
    *(Rec_8023D4B8 *)tbl = *(Rec_8023D4B8 *)lbl_802FA258;
    tbl[1] = (int)recs;
    lbl_8055F194 = 0;
    ((void (*)(void *, int))UITable_SelectRow)(lbl_8055F190, 0);
    ((int (*)(int *, int, int, int))runDescriptorUiFlow)(tbl, -0x3E7, -0x3E7, 1);
    shutdownDriverInterfaces();
    restoreStackHeads();
    uiTableDestroy(ctx, 0);
}
/* GetControlScheme: return the currently selected control scheme (0..3). */
/* Returns the currently selected control scheme (0..3) from gControlScheme. */ void* getControlScheme(void) {
    return gControlScheme;
}
#pragma dont_inline reset

extern void LoadBoolOptionValue(long, void *, char *);
extern void setBoolOption(void);
extern long getPlayerEntryCount(void);
extern unsigned long __AXGetStackHead_80137CFC(long);
extern char gControlOptions[0x400];
extern long gSavedStackHeadCount;
extern long gSavedStackHeads[];
/* Set the currently selected control scheme (0..3), stored in gControlScheme. */
/* Set the currently selected control scheme (0..3) in gControlScheme. */ void setControlScheme(long scheme) {
    gControlScheme = (void *)scheme;
}

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* For the five menu sections 0xC..0x10, read the five selection-option bytes (keys 0x368/0x378/0x38C/0x3A0/0x3B0) via LoadBoolOptionValue, seeding defaults {1,1,0,0,1} when the option is missing. */ void PrepareMenuSelectionLookup(void) {
    /* Initialize five menu option byte fields (offsets 0x368,0x378,0x38C,0x3A0,0x3B0) to defaults over five entries. */
    register long section;
    register char *optionBase = gControlOptions;
    register long i = 0;
    char def368;
    char def378;
    char def38C;
    char def3A0;
    char def3B0;

    do {
        section = 0x10;
        if (i < 4)
            section = i + 0xC;
        def368 = 1;
        def378 = 1;
        def38C = 0;
        def3A0 = 0;
        def3B0 = 1;
        LoadBoolOptionValue(section, optionBase + 0x368, &def368);
        LoadBoolOptionValue(section, optionBase + 0x378, &def378);
        LoadBoolOptionValue(section, optionBase + 0x38C, &def38C);
        LoadBoolOptionValue(section, optionBase + 0x3A0, &def3A0);
        LoadBoolOptionValue(section, optionBase + 0x3B0, &def3B0);
        i++;
    } while (i < 5);
}

/* Initialize the four control-option slots: apply default bindings to each, read the
   selected control scheme (0..3) and set that scheme's option names/bindings; log an
   error for an unrecognized scheme. */
#define InitControlOptionSlots InitMenuSelectionState
void InitControlOptionSlots(void) {
#define sOptionData          gControlOptions
#define ApplyControlDefaults applyControlDefaults
#define GetControlScheme     (((void* (*)(void))getControlScheme)())
#define SetControlOption     setStringOption
    char *optionData = sOptionData;
    int slotIndex;
    int scheme;
    initContextLeagueMap();
    slotIndex = 0;
    do {
        ApplyControlDefaults((void *)slotIndex, 1, 0);
        scheme = (int)GetControlScheme;
        /* The scheme picks a set of button bindings for this slot: 0 and 2 enable
           rumble, 1 and 3 do not (JB = joystick-button controls). */
        switch (scheme) {
        case 0:
            rjoySchemeRumbleToggleNoop(1);
            SetControlOption(slotIndex + 8, (int)gHornLabel, gPOVAnyLabel);
            SetControlOption(slotIndex + 8, (int)gHorn2Label, (void *)&gEmptyControlName);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x1B4), (void *)&gEmptyControlName);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x1CC), (void *)&gEmptyControlName);
            break;
        case 2:
            ((void (*)(void *, ...))Abend_Log)(optionData + 0x3C0);
            rjoySchemeRumbleToggleNoop(1);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x1E4), optionData + 0x400);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x208), optionData + 0x40C);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x1B4), optionData + 0x254);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x1CC), optionData + 0x260);
            SetControlOption(slotIndex + 8, (int)gHornLabel, optionData + 0x278);
            SetControlOption(slotIndex + 8, (int)gBrakingLabel, optionData + 0x418);
            break;
        case 3:
            ((void (*)(void *, ...))Abend_Log)(optionData + 0x424);
            rjoySchemeRumbleToggleNoop(0);
            SetControlOption(slotIndex + 8, (int)gBrakingLabel, optionData + 0x468);
            SetControlOption(slotIndex + 8, (int)gHornLabel, optionData + 0x278);
            SetControlOption(slotIndex + 8, (int)gViewLabel, optionData + 0x29C);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x184), gJBUpLabel);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x16C), gJBDownLabel);
            break;
        case 1:
            rjoySchemeRumbleToggleNoop(0);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x1E4), gJBLeftLabel);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x208), optionData + 0x290);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x184), gJBUpLabel);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x16C), gJBDownLabel);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x1B4), (void *)&gEmptyControlName);
            SetControlOption(slotIndex + 8, (int)(optionData + 0x1CC), (void *)&gEmptyControlName);
            SetControlOption(slotIndex + 8, (int)gBrakingLabel, optionData + 0x468);
            SetControlOption(slotIndex + 8, (int)gHornLabel, optionData + 0x278);
            SetControlOption(slotIndex + 8, (int)gViewLabel, optionData + 0x29C);
            break;
        default:
            Abend_Panic(optionData + 0x474, (int)GetControlScheme);
            break;
        }
        slotIndex++;
    } while (slotIndex < 4);
#undef SetControlOption
#undef GetControlScheme
#undef ApplyControlDefaults
#undef sOptionData
#undef InitControlOptionSlots
}

#pragma scheduling on
#pragma use_lmw_stmw on
#pragma dont_inline on
/* Config boolean helper: when isSet is nonzero, write value into its (section,key)
 * record via setBoolOption (the args are still in r3-r5); otherwise LoadBoolOptionValue
 * reads the option, creating it from value if it is not present yet. */
/* Write a bool option when isSet, else load it with value as its default. */ void setOrLoadBoolOption(long section, void *key, char value, long isSet) {
    char boolValue;
    boolValue = value;
    if (isSet != 0) {
        setBoolOption();
        return;
    }
    LoadBoolOptionValue(section, key, &boolValue);
}

extern char *findDefaultControl(char *);
#pragma use_lmw_stmw off
/* Restore the default control bindings on an options object: for each control in the info table, keep the player's current binding unless it is unset, then apply the fixed extra settings and store the force-feedback flag. */ void applyControlDefaults(void *options, int forceDefault, int enableForceFeedback) {
    /* Applies name/value entries from two tables into a target object, then finalizes a field. */
    typedef struct { int unk0; char *name; } Entry;
    struct StackLocals { int sp8; int spC; char pad[4]; char sp14; };
    volatile struct StackLocals locals;
    register int zero = 0;
    Entry *entry;
    char *targetBase;
    int index;
    int secondIndex;
    void *foundEntry;

    locals.spC = (int)options;
    locals.sp14 = (char)zero;
    targetBase = (char *)options + 8;
    entry = (Entry *)gControlInfoTable;
    index = 0;
    do {
        foundEntry = findDefaultControl(entry->name);
        if (foundEntry != 0) {
            locals.sp8 = zero;
            if (forceDefault == 0)
                loadControlBinding((const char *)&locals.sp8, (int)entry->name, (int)targetBase);
            if (locals.sp8 == 0)
                setStringOption((int)targetBase, (int)entry->name, *(void **)((char *)foundEntry + 4));
        } else {
            setStringOption((int)targetBase, (int)entry->name, (void *)&gEmptyControlName);
        }
        index++;
        entry++;
    } while (index < 0x1D);

    entry = (Entry *)lbl_802FA218;
    secondIndex = 0;
    do {
        setStringOption((int)targetBase, entry->unk0, (void *)entry->name);
        secondIndex++;
        entry++;
    } while (secondIndex < 8);

    setOrLoadBoolOption((long)targetBase, lbl_80341B8C, 1, enableForceFeedback);
}
#pragma use_lmw_stmw on

/* Snapshot the AX stack head of every player entry into gSavedStackHeads (count from getPlayerEntryCount). */ void saveStackHeads(void) {
    /* Snapshot each stack head into the saved-heads array. */
    long *savedHead;
    long index;

    gSavedStackHeadCount = getPlayerEntryCount();
    savedHead = &gSavedStackHeads[0];
    index = 0;
    while (index < gSavedStackHeadCount) {
        *savedHead = __AXGetStackHead_80137CFC(index);
        savedHead++;
        index++;
    }
}

#pragma scheduling invalid_target
void restoreStackHeads(void) {
    long *savedHead;
    long index;

    /* Restore all saved per-slot stack heads, then mark the saved-head list empty. */
    setBaseEntryCount(gSavedStackHeadCount);
    savedHead = &gSavedStackHeads[0];
    index = 0;
    goto check;
loop:
    initLeagueEntry(*savedHead, index);
    savedHead++;
    index++;
check:
    if (index < gSavedStackHeadCount)
        goto loop;
    gSavedStackHeadCount = -1;
}
#pragma scheduling on
char *getControlInfo(char *controlName) {
    /* Find the row of the "all_controls" list whose name matches, or panic when it is missing. */
    ControlInfo *entry;
    s32 index;

    entry = (ControlInfo *)&gControlInfoTable;
    index = 0;
    while (index < NUM_CONTROL_INFOS) {
        if (stricmp(entry->name, controlName) == 0) {
            return (char *)&gControlInfoTable + (index * 8);
        }
        entry++;
        index += 1;
    }
    Abend_Panic(msgControlInfoNotFound, controlName);
    return 0;
}

#pragma scheduling invalid_target
/* Look up a control action by name in the configurable-control table at gDefaultControls
   (17 rows of name + default binding) and return a pointer to its row, or 0 when the
   control is not one the player can bind. */
/* Find a control action's row in gDefaultControls by name (stricmp); returns the row or 0 if the control isn't player-bindable. */ char *findDefaultControl(char *controlName) {
    DefaultControl *entry;
    s32 index;
    s32 moreEntries;
    entry = (DefaultControl *)&gDefaultControls;
    index = 0;
loop_1:
    if (stricmp(entry->name, controlName) == 0) {
        return (char *)&gDefaultControls + (index * sizeof(DefaultControl));
    }
    index += 1;
    moreEntries = index < NUM_DEFAULT_CONTROLS;
    entry += 1;
    if (moreEntries) {
        goto loop_1;
    }
    return 0;
}
/* Reset every configurable control to its defaults: apply the default name/value entries
   to the parent context (lbl_8055F19C), then refill the control rows in the control
   context (lbl_8055F190). */
/* Reset every configurable control to its default bindings: apply the default name/value entries to the parent options object, then refill the control rows in the control context. */ int resetControlDefaults() {
    applyControlDefaults(lbl_8055F19C, 1, 1);
    refreshControlBindings(lbl_8055F190);
}

extern void *lbl_8055F198;
extern int lbl_802FA26C[];
extern int sParameterBlock[];
extern int lbl_8055BC88;
extern int lbl_8055BC90;
extern int sEmptyItemLabel;
extern int runDescriptorUiFlow(int *, int, int, int, int, int, int, int);
extern long UITable_ReadCellText(void *, int, int, int *);
extern void saveControlBindingOption(const char *, int, int);
extern void applyDriverOptions(void);
extern void *initControlBindingEntry(void *, void *);
extern void resolveSelectedControlBinding(void *, int *);
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" int fn_8023DD80(void) {
    struct Interface {
        virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
        virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
        virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
        virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
        virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
        virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
        virtual void slot24(); virtual void slot25(); virtual void *query();
    };
    struct BindingRecord {
        int name;
        int contextId;
        int type;
        char terminator;
        char pad[3];
    };
    struct ControlBindingEntry {
        char data[0x28];
    };
    struct MenuEntry {
        void *label;
        int type;
        void *value;
        int flags;
        int id;
        void init(void *l, int t, void *v, int f, int i) {
            type = t;
            label = l;
            value = v;
            flags = f;
            id = i;
        }
    };
    struct MenuHeader {
        void *layout;
        MenuEntry *entries;
        int a;
        int b;
        int c;
    };

    if (lbl_8055F194 >= 0x11) {
        resetControlDefaults();
        return 0;
    }

    BindingRecord loadRec;
    loadRec.contextId = (int)lbl_8055F19C;
    loadRec.terminator = 0;
    void *q = ((Interface *)lbl_8055F198)->query();
    loadControlBinding((char *)&loadRec, (int)((char **)gDefaultControls)[lbl_8055F194 * 2], (int)q);

    ControlBindingEntry entry;
    initControlBindingEntry(&entry, &loadRec);

    MenuEntry items[5];
    items[0].value = (void *)UITable_ReadCellText(lbl_8055F190, lbl_8055F194, 0, 0);
    items[0].flags = 0;
    items[0].id = 0;
    items[0].label = &lbl_8055BC88;
    items[0].type = 3;

    items[1].label = &lbl_8055BC90;
    items[1].type = 0x10;
    items[1].value = 0;
    items[1].flags = (int)&entry;
    items[1].id = 0;

    items[2].type = 6;
    items[2].label = &sEmptyItemLabel;
    items[2].value = 0;
    items[2].flags = -1;
    items[2].id = 0x1B;

    items[3].type = 6;
    items[3].label = &sEmptyItemLabel;
    items[3].value = 0;
    items[3].flags = -2;
    items[3].id = 0xD;

    items[4].label = (void *)sParameterBlock[0];
    items[4].type = sParameterBlock[1];
    items[4].value = (void *)sParameterBlock[2];
    items[4].flags = sParameterBlock[3];
    items[4].id = sParameterBlock[4];

    MenuHeader menu = *(MenuHeader *)lbl_802FA26C;
    menu.entries = items;

    if (((int (*)(MenuHeader *, int, int, int))runDescriptorUiFlow)(&menu, -0x3E7, -0x3E7, 1) != -1) {
        BindingRecord saveRec;
        saveRec.contextId = (int)lbl_8055F19C;
        saveRec.terminator = 0;
        resolveSelectedControlBinding(&entry, (int *)&saveRec);
        saveControlBindingOption((char *)&saveRec, (int)((char **)gDefaultControls)[lbl_8055F194 * 2],
            (int)((Interface *)lbl_8055F198)->query());
        refreshControlBindings(lbl_8055F190);
        applyDriverOptions();
    }
    return 0;
}
#pragma cplusplus reset
#pragma scheduling on
#pragma use_lmw_stmw on
/* Deleting-destructor helper: free obj via the pool allocator when it is non-null and deleteIt is set, then return it. */ int safeDeleteObject5(int obj, int deleteIt) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (obj != 0 && deleteIt > 0) {
        fn_80128668();
    }
    return obj;
}

/* Control-config command handler: reset every configurable control to defaults, report success */ s32 handleControlDefaultsCommand(void) {
#define ResetControlsToDefaults resetControlDefaults
    /* Control-config screen command handler: reset every configurable control to its defaults, then report success. */
    ResetControlsToDefaults();
    return 0;
#undef ResetControlsToDefaults
}

/* Input command 0x126 of the control-configuration screen: unhighlight the row of the
   control list the cursor is on, move the cursor to the previous control (wrapping from
   the first row back to the last one) and highlight that row. */
/* Control-config input 0x126: unhighlight the current row, move the cursor to the previous control (wrapping to the last), and highlight it. */ int selectPreviousControl(void) {
    /* The control list (a UITable, one row per configurable control) and the row the
       cursor is on; fn_8023D4B8 builds both, refreshControlBindings fills the rows. */
#define gControlTable lbl_8055F190
#define gCursorRow lbl_8055F194
#define UITable_ClearRow clearUITableRow  /* writes tag 0 into every cell of a row */
    struct UITable {
        char *text;   /* 0x00 every cell's string */
        int columns;  /* 0x04 */
        int rowsUsed; /* 0x08 rows written so far */
    };
    int rowsUsed;
    int previous;

    UITable_ClearRow(gControlTable, gCursorRow);
    rowsUsed = ((struct UITable *)gControlTable)->rowsUsed;
    previous = (rowsUsed + gCursorRow - 1) % rowsUsed;
    gCursorRow = previous;
    UITable_SelectRow(gControlTable, previous, rowsUsed);
#undef gControlTable
#undef gCursorRow
#undef UITable_ClearRow
    return 0;
}

/* Input command 0x128 of the control-configuration screen: unhighlight the row of the
   control list the cursor is on, move the cursor to the next control (wrapping from the
   last row back to the first) and highlight that row. */
int selectNextControl(void) {
    /* The control list (a UITable, one row per configurable control) and the row the
       cursor is on; fn_8023D4B8 builds both, refreshControlBindings fills the rows. */
#define gControlTable lbl_8055F190
#define gCursorRow lbl_8055F194
#define UITable_ClearRow clearUITableRow  /* writes tag 0 into every cell of a row */
    struct UITable {
        char *text;   /* 0x00 every cell's string */
        int columns;  /* 0x04 */
        int rowsUsed; /* 0x08 rows written so far */
    };
    int rowsUsed;
    int incremented;
    int next;

    UITable_ClearRow(gControlTable, gCursorRow);
    rowsUsed = ((struct UITable *)gControlTable)->rowsUsed;
    incremented = gCursorRow + 1;
    next = incremented % rowsUsed;
    gCursorRow = next;
    UITable_SelectRow(gControlTable, next, incremented);
#undef gControlTable
#undef gCursorRow
#undef UITable_ClearRow
    return 0;
}

extern int fn_80128668(void);
extern void applyControlDefaults(void *, int, int);
extern char gBrakingLabel[];
extern char gViewLabel[];
extern char gHornLabel[];
extern char gJBLeftLabel[];
extern char gPOVAnyLabel[];
extern char gHorn2Label[];
extern char gJBUpLabel[];
extern char gJBDownLabel[];
extern void initContextLeagueMap(void);

extern void Abend_Log(void *);
extern void rjoySchemeRumbleToggleNoop(int);
extern void *lbl_8055F19C;
extern void *lbl_8055F190;
extern int lbl_8055F194;
extern void clearUITableRow(void *, int);
extern void UITable_SelectRow(void *, int, int);
extern int lbl_80563748;
extern void *uiCreateTable(void *, int, int, int *);
extern int findContextLeagueIndex(int);
extern int getOrCreateDriverInterface(void);
extern void refreshControlBindings(void *);
/* Initialize a request/context object: run the base initializer, store the parameter, cache the related object, and finish setup. */
/* Create a context's control table: base UI table of 2 rows, remember the context id at 0x30, cache the driver interface at 0x34, and rebuild the bindings list. */ void *createContextControlTable(void *controlTable, int contextId) {
    uiCreateTable(controlTable, 0x12, 2, &lbl_80563748);
    *(int *)((char *)controlTable + 0x30) = contextId;
    findContextLeagueIndex(contextId);
    *(int *)((char *)controlTable + 0x34) = getOrCreateDriverInterface();
    refreshControlBindings(controlTable);
    return controlTable;
}

/* Select a UITable row: rewrite every cell of the row with tag 1 (selected),
   the counterpart of clearUITableRow's tag 0. The third argument is unused. */
void UITable_SelectRow(void *table, int row, int unused) {
    int col;
    if (row < 0)
        return;
    if (row >= *(int *)((char *)table + 8))
        return;
    col = *(int *)((char *)table + 4);
    while (col-- > 0) {
        UITable_WriteCell(table, row, col, UITable_ReadCellText(table, row, col, 0), 1);
    }
}

/* Clear a UITable row: for every column of the row, rewrite the cell with tag 0 (unselected). */ void clearUITableRow(void *table, int row) {
    /* Clear all entries in a table row by writing a 0 flag/value to each column slot. */
    int column;
    if (row < 0) {
        return;
    }
    if (row >= *(int *)((char *)table + 8)) {
        return;
    }
    column = *(int *)((char *)table + 4);
    while (column-- > 0) {
        UITable_WriteCell(table, row, column, UITable_ReadCellText(table, row, column, 0), 0);
    }
}

extern char gRestoreDefaultsLabel[];
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void refreshControlBindings(void *controlTable) {
    /* Rebuild the control-bindings list (17 controls + "Restore Defaults"): for
       each row set column 0 to the control's display name and column 1 to its
       current binding string (or the "(nothing)" string when unbound). */
    struct DriverInterface {
        virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
        virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
        virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
        virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
        virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
        virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
        virtual void slot24(); virtual void slot25(); virtual void *getControlConfig();
    };
    struct BindingState {
        int lookupResult;
        int contextId;
        char pad0[4];
        char terminator;
        char pad1[3];
        char bindingText[0x14];
    } bindingState;
    register int zero = 0;
    register char *controlRow;
    int row;
    DriverInterface *driverInterface;

    uiTableClear();
    bindingState.contextId = *(int *)((char *)controlTable + 0x30);
    controlRow = &gDefaultControls[zero];
    bindingState.terminator = zero;
    for (row = 0; row < 0x11; row++, controlRow += 8) {
        UITable_WriteCell(controlTable, row, 0, (long)*(char **)getControlInfo(*(char **)controlRow), 0);
        driverInterface = *(DriverInterface **)((char *)controlTable + 0x34);
        loadControlBinding((const char *)&bindingState.lookupResult, (int)*(char **)controlRow, (int)driverInterface->getControlConfig());
        if (bindingState.lookupResult == 0) {
            char c;
            char *fallbackText = gNothingLabel;
            int count = 0x14;
            char *outText = bindingState.bindingText;
            goto read;
            do {
                count--;
                if (count <= 0) {
                    outText[-1] = zero;
                    break;
                }
            read:
                c = *fallbackText++;
                *outText++ = c;
            } while ((signed char)c != 0);
        } else {
            writeControlBindingText(bindingState.bindingText, 0x14, &bindingState.lookupResult);
        }
        UITable_WriteCell(controlTable, row, 1, (long)bindingState.bindingText, 0);
    }
    UITable_WriteCell(controlTable, 0x11, 0, (long)gRestoreDefaultsLabel, 0);
}
#pragma cplusplus reset
#pragma pop

/* Write a control binding entry's display name into its 0x14-byte buffer at +0x14: from the binding named by its index at +0x10, or the empty gNothingLabel when the index is -1. */ void setControlBindingEntryName(void *entry) {
    /* Fill the object's 0x14-byte name buffer at +0x14 from its name index at +0x10, or copy a default empty string when the index is -1. */
    struct NameInfo {
        int unk0;
        int unk4;
        char unk8[4];
        char unkC;
    } nameInfo;
    unsigned char *src;
    unsigned char c;
    int remaining;
    unsigned char *dst;

    if (*(int *)((char *)entry + 0x10) == -1) {
        src = (unsigned char *)gNothingLabel;
        remaining = 0x14;
        dst = (unsigned char *)entry + 0x14;
        goto copy;
    check_count:
        remaining--;
        if (remaining > 0)
            goto copy;
        dst[-1] = 0;
        return;
    copy:
        c = *src++;
        *dst++ = c;
        if ((signed char)c != 0)
            goto check_count;
        return;
    }

    nameInfo.unk4 = 0;
    nameInfo.unkC = 0;
    fn_801A9050(&nameInfo, *(int *)((char *)entry + 0x10));
    writeControlBindingText((char *)entry + 0x14, 0x14, &nameInfo);
}

#pragma push
#pragma opt_propagation off
#pragma opt_lifetimes off
/* Cyclically shift this binding entry's selected index (at +0x10) by shift within the binding count, then refresh its display name. */ int cycleControlBindingEntry(int entry, int shift)
{
  s32 maxBinding = getMaxControlBindingIndex();
  s32 *entryWords = (s32 *) entry;
  s32 oldIndex = entryWords[4];
  s32 wrap = maxBinding + 1;
  s32 span = wrap + shift;
  s32 next = oldIndex + 1;
  entryWords[4] = ((next + span) % wrap) - 1;
  setControlBindingEntryName(entryWords);
}
#pragma pop
/* Construct a control-binding UI entry: clear the flag bytes, set the id at +4 and the
   binding index at +0x10 to -1 (none), install the class vtable at +0xC, then scan every
   input binding (highest index down to 0) and remember the index whose name/type match
   desc; finally resolve the display name into the +0x14 buffer. */
void *initControlBindingEntry(void *self, void *desc) {
    extern int getMaxControlBindingIndex(void);
    extern int fn_801A9050(void *, int);
    extern void setControlBindingEntryName(void *);
    extern char lbl_80341C50[];
    struct BindingRecord { int name; int id; unsigned int type; char pad[4]; } entry;
    int zero = 0;
    int index;
    *(char *)self = zero;
    *(s32 *)((char *)self + 4) = -1;
    *((char *)self + 8) = zero;
    *(char **)((char *)self + 0xC) = lbl_80341C50;
    *(s32 *)((char *)self + 0x10) = -1;
    index = getMaxControlBindingIndex();
    goto test;
loop:
    entry.id = zero;
    entry.pad[0] = zero;
    fn_801A9050(&entry, index);
    if (entry.name == *(s32 *)desc && entry.type == *(unsigned int *)((char *)desc + 8))
        *(s32 *)((char *)self + 0x10) = index;
test:
    if (index-- > 0)
        goto loop;
    setControlBindingEntryName(self);
    return self;
}

/* Resolve the control binding selected at config+0x10 into out (fn_801A9050 looks the entry up by index); clear out when nothing is selected (-1). */ void resolveSelectedControlBinding(void *config, int *out) {
    /* Resolve the selected entry in a config: if its index at +0x10 is -1
       (nothing selected), clear the output; otherwise look the entry up by
       index and write the result through out. */
    int bindingIndex = *(int *)((char *)config + 0x10);
    if (bindingIndex == -1) {
        *out = 0;
        return;
    }
    fn_801A9050(out, bindingIndex);
}

extern int GRIP_NAMES[];
extern int getMaxControlBindingIndex(void);
extern void setControlBindingEntryName();
/* Return the controller grip-name string registered at the given scheme index. */ char *getGripName(int gripIndex) {
    /* Return the controller grip-name string registered at the given scheme index. */
    return (char *)GRIP_NAMES[gripIndex];
}

  extern s32 GRIP_NAMES[];
extern s32 getMaxControlBindingIndex(void);
        extern void setControlBindingEntryName(void *);
/* Address helper: returns a pointer to the field at offset +0x14 of `record`. */
/* Returns a pointer to the field at offset +0x14 of the control-binding record (siblings step the +0x10 counter via cycleControlBindingEntry). */ s32 controlBindingField20Ptr(s32 record) {
    return record + 0x14;
}

/* Wrapper: step the record's +0x10 counter up by one (with wraparound) via cycleControlBindingEntry. */
/* Cycle a control-binding record's selected index (+0x10) forward by one, wrapping; counterpart of retreatControlBinding. */ void advanceControlBinding(s32 record) {
    cycleControlBindingEntry(record, 1);
}

int cycleControlBindingEntry(int, int);
/* Wrapper: step the record's +0x10 counter down by one (with wraparound) via cycleControlBindingEntry. */
/* Steps this binding entry's selected index (+0x10) down by one, wrapping, then refreshes its display name. */ void retreatControlBinding(int record) {
    cycleControlBindingEntry(record, -1);
}

  extern s32 resetControlDefaults(void);
  extern char gDefaultControls[];
  extern s32 stricmp(const char *, const char *);
  extern char gControlInfoTable[];
  extern char msgControlInfoNotFound[];
  extern s32 Abend_Panic(const char *, ...);
  #pragma cplusplus on
struct Dummy8023E1FC {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void *v14();
};
#pragma cplusplus reset
