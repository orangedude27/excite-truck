extern void *memset(void *, int, unsigned int);
extern void *soundEntryTable;
extern int MRollBothControllersReady(void);
extern unsigned char gControllersReadyCheck;
static inline int find_sound_entry_inline(int *key) {
    void *table = soundEntryTable;
    int i;
    int count = *(int *)((char *)table + 4);
    for (i = 0; i < count; i++) {
        int value;
        int id;
        value = *(int *)(*(char **)table + i * 0x18);
        id = *key;
        if (value == id) return i;
    }
    return -1;
}
static inline int has_sound_entry(int *key) {
    return find_sound_entry_inline(key) != -1;
}
static inline int find_sound_entry_first(int *key) {
    register int byteOffset;
    register int i;
    register int table;
    int count;
    table = (int)soundEntryTable;
    i = 0;
    byteOffset = 0;
    count = *(int *)((char *)table + 4);
    for (; i < count; i++) {
        int value = *(int *)(*(char **)table + byteOffset);
        int id = *key;
        if (value == id) return i;
        byteOffset += 0x18;
    }
    return -1;
}
static inline int find_sound_entry(int id);
typedef signed long s32;
typedef signed char s8;
typedef unsigned char u8;
typedef int M2C_UNK;
#define M2C_FIELD(p,T,o) (*(T*)((u8*)(p)+(o)))
typedef s32 (*UnkFunc)(s32);
extern s32 lbl_802FA4B0[];
extern s32 selectRecordSetAndBuildValueTable(void *, s32);
extern s32 boundedSprintf(void *, s32, const char *, ...);
extern char lbl_80343E70[];
extern char lbl_8055BFF8;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void destroyDynoTexPool(void*, unsigned int);
void fn_80128668(void*);
extern void* gSavedWindowMenuIndex;
s32 getActiveWindowMenuIndex(void);
/* Deleting-destructor helper: free the object with the ring allocator when deleteFlag is set, then return it. */ s32 safeDeleteObject11(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668((void *)object);
    }
    return object;
}

/* Deleting-destructor helper: free the object with the ring allocator when deleting, then return it (also registered as a global-object destructor). */ s32 safeDeleteObject7(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668((void *)object);
    }
    return object;
}

/* Request the grip-name string for the controller scheme index stored in a grip setting. */
void getGripNameForSetting(void *gripSetting) {
    getGripName(*(s32 *)*(void **)((char *)gripSetting + 0x10));
}

/* Intentional no-op (compiles to a bare return): a do-nothing default/virtual hook. */
/* Empty no-op hook, first of the adjacent pair noopStub80249584 / noopStub80249588; does nothing in this build. */ void noopStub80249584(void) {}

/* Intentional no-op (compiles to a bare return): a do-nothing default/virtual hook. */
/* Do-nothing default/virtual hook; compiles to a bare return. */ void noOpDefaultHook(void) {}

#pragma scheduling on
/* Sound-entry filter callback: only for the "excite" contest (entryKey[2]), look
 * the id in entryKey[0] up in the sound table and return that entry's +0x14 flag
 * byte; 0 is returned when the key is for another contest or has no entry. */
int filterExciteContestSoundEntry(int *entryKey) {
    #define EXCITE_EVENT_ID 0x180302
    #pragma scheduling invalid_target
    int flag = entryKey[2] == EXCITE_EVENT_ID;
    if (flag) flag = find_sound_entry_first(entryKey) != -1;
    if (flag) flag = *(unsigned char *)(*(char **)soundEntryTable + find_sound_entry_inline(entryKey) * 0x18 + 0x14);
    #undef EXCITE_EVENT_ID
    return flag;
}
/* "Accept all" filter callback used as the sound-entry filter when no filtering is
 * requested: pairs with filterExciteContestSoundEntry (the conditional filter) and returns 1 so every
 * entry is included.  Extra call arguments are ignored. */
/* Always-true sound-entry filter callback: returns 1 so every entry is included when no filtering is requested. */ int includeAllSoundEntriesFilter(void) { return 1; }

#pragma push
#pragma scheduling invalid_target
int updateWindowMenuTitle(int *outResult) {
    /* UI config callback: copies the title string of the currently selected window menu
       ("Select Location" / "Select Event" / "Select Difficulty") into the window's text
       buffer, then, when the controllers-ready check is enabled and both controllers are
       not ready, reports failure (*outResult = -1, returns 1). */
    extern char *gMenuTitleStrings[3];
    extern unsigned char gControllersReadyCheck;
    extern unsigned char *gWindowTextBuffer;
    extern int MRollBothControllersReady(void);
    char *titleStrings[3];
    char **titlePtr = gMenuTitleStrings;
    int menuIndex;
    char *title;
    int bytesLeft;
    unsigned char *dest;
    unsigned char ch;
    titleStrings[0] = *titlePtr++;
    titleStrings[1] = *titlePtr++;
    titleStrings[2] = *titlePtr;
    menuIndex = getActiveWindowMenuIndex();
    title = titleStrings[menuIndex];
    dest = gWindowTextBuffer;
    bytesLeft = 0x100;
    goto copyByte;
decrement:
    bytesLeft--;
    if (bytesLeft > 0)
        goto copyByte;
    dest[-1] = 0;
    goto done;
copyByte:
    ch = *title++;
    *dest++ = ch;
    if ((signed char)ch != 0)
        goto decrement;
done:
    if (gControllersReadyCheck != 0 && MRollBothControllersReady() == 0) {
        *(volatile int *)outResult = -1;
        return 1;
    }
    return 0;
}
/* Save the active UI window's menu index so restoreSavedWindowMenuIndex can restore it later */ void saveWindowMenuIndex(void) {
#define sSavedMenuIndex gSavedWindowMenuIndex
#define GetMenuIndex    getActiveWindowMenuIndex
    /* Save the active UI window's current menu index so it can be restored later (restoreSavedWindowMenuIndex). */
    sSavedMenuIndex = (void*)GetMenuIndex();
#undef sSavedMenuIndex
#undef GetMenuIndex
}

/* Companion to saveWindowMenuIndex: restores the active UI window's menu index from gSavedWindowMenuIndex. */ void restoreSavedWindowMenuIndex(void) {
#define sSavedMenuIndex gSavedWindowMenuIndex
#define SetMenuIndex    setActiveWindowMenuIndex
    /* Restore the active UI window's menu index from the value saved by saveWindowMenuIndex. */
    SetMenuIndex(sSavedMenuIndex);
#undef sSavedMenuIndex
#undef SetMenuIndex
}

#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
s32 fn_8024974C(s32 *arg0, s32 *arg1, s32 *arg2, int arg3) {
    extern void *operatorNew(int, void *);
    extern void *operatorNewArray(int, void *);
    extern void freeNewArrayBlock(void *);
    extern void shrinkRingBlock(void *, int);
    extern void LoadIntOptionValue(s32, s32, s32 *);
    extern s32 setIntOption(s32, s32, s32);
    extern s32 runDescriptorUiFlow(s32 *, s32, s32, s32, s32, s32, s32, s32);
    extern void uiTableDestroy(void *, unsigned int);
    extern void constructDynoTexPool(void *, s32, s32);
    extern void addDynoTexEntry(void *, s32, s32);
    extern void uiAnimeScriptGetSetValue(void);
    extern int filterExciteContestSoundEntry(int *);
    extern int includeAllSoundEntriesFilter(void);
    extern void saveWindowMenuIndex(void);
    extern void restoreSavedWindowMenuIndex(void);
    extern void compareElementStringsIgnoreCase(const char **, const char **);
    extern void initValueTable(void *);
    extern void qsortWrapper(void *, int, int, void *);
    extern void collectEventPathObjectRecords(void *);
    extern s32 getEventDisplayName(s32);
    extern const char *getEventEnvironName(s32);
    extern int getEveRecordCount(void);
    extern int getEveRecord();
    extern int getContestSlotCount(void);
    extern void *getContestSlotEntry(s32);
    extern int stricmp(const char *, const char *);
    extern int strlen(const char *);
    extern int strncmp(const char *, const char *, unsigned int);

    extern s32 lbl_802FA4D4[];
    extern char lbl_80343998[];
    extern s32 lbl_80343C30[];
    extern s32 lbl_80343CA8[];
    extern s32 lbl_80343D18[];
    extern s32 lbl_80343D48[];
    extern s32 lbl_80343D78[];
    extern s32 sModuleParameterBlock[];
    extern int sEmptyItemLabel;
    extern s32 dbgEmptyLabel;
    extern s32 lbl_8055BABC;
    extern s32 sEmptyLabel;
    extern s32 lbl_8055BF10, lbl_8055BF14, lbl_8055BF18;
    extern s32 lbl_8055BF38;
    extern s32 lbl_8055BF40;
    extern s32 lbl_8055BF48;
    extern s32 lbl_8055BF50;
    extern s32 lbl_8055BF58;
    extern s32 lbl_8055BF60;
    extern s32 lbl_8055BFE0;
    extern s32 lbl_8055BFE8;
    extern s32 lbl_8055BFF0;
    extern s32 lbl_8055C000;
    extern u8 lbl_8055F291;
    extern unsigned char *gWindowTextBuffer;

    typedef struct { s32 words[5]; } ConfigTemplate;
    typedef struct {
        s32 *data;
        s32 count;
        s32 cap;
        void *raw;
    } SlotList;
    typedef struct {
        s32 f0;
        s32 f4;
        s32 f8;
    } ContestItem;
    typedef struct {
        u8 f0;
        s32 f4;
        u8 f8;
        void *vtable;
        s32 index;
        s32 f14;
        s32 f18;
        s32 f1C;
        ContestItem items[64];
    } ContestSelector;
    typedef struct {
        u8 f0;
        s32 f4;
        u8 f8;
        void *vtable;
        s32 *items;
        s32 count;
        s32 cap;
        s32 inlineItems[64];
        s32 index;
        void *handlerArg;
        void *handler;
        char path[0x20];
    } MovieSelector;
    typedef struct {
        u8 f0;
        s32 f4;
        u8 f8;
        void *vtable;
        s32 index;
    } DiffSelector;

    ContestSelector contestSel;
    MovieSelector movieSel;
    s32 entries[18 * 5];
    u8 archiveBuf[0xA0];
    char textBuf[0x100];
    u8 sp58[0x54];
    char sp34[0x24];
    DiffSelector diffSel;
    ConfigTemplate cfg;
    SlotList * volatile slotList;

    void *block;
    s32 i, j;
    s32 initialArg0, initialArg1;
    s32 diffVal;
    void *p;
    s32 res;
    char *const strBase = lbl_80343998;

    if (arg3 != 0 && MRollBothControllersReady() == 0) {
        return 0;
    }
    gControllersReadyCheck = (u8)arg3;
    block = operatorNew(0xC0C, &lbl_8055BF38);
    if (block != 0) {
        *(void **)block = (char *)block + 0xC;
        *(s32 *)((char *)block + 8) = 0x80;
        *(s32 *)((char *)block + 4) = 0;
    }
    soundEntryTable = block;
    collectEventPathObjectRecords(block);
    lbl_8055F291 = 0;
    *arg0 = -1;
    *arg1 = 5;
    *arg2 = 0;
    LoadIntOptionValue(0, lbl_8055BF10, arg1);
    LoadIntOptionValue(0, lbl_8055BF14, arg0);

    {
        SlotList *tmp = (SlotList *)operatorNew(0x10, &lbl_8055C000);
        if (tmp != 0) {
            void * volatile tag = &lbl_8055BF40;
            s32 n = getContestSlotCount();
            void *arr = operatorNewArray(n * 8, tag);
            tmp->data = (s32 *)arr;
            tmp->cap = n;
            tmp->count = 0;
            tmp->raw = arr;
        }
        slotList = tmp;
    }
    for (i = 0; i < getContestSlotCount(); i++) {
        void *entry = getContestSlotEntry(i);
        s32 eve = getEveRecord(*(s32 *)((char *)entry + 4)) + 8;
        s32 (*filter)(void *, s32) = arg3 ? (s32 (*)(void *, s32))filterExciteContestSoundEntry : (s32 (*)(void *, s32))includeAllSoundEntriesFilter;
        if (filter(entry, eve) != 0) {
            SlotList *s = slotList;
            s32 idx = s->count;
            s32 *data = s->data;
            s->count = idx + 1;
            data[idx * 2 + 1] = (s32)entry;
            data[idx * 2] = eve;
        }
    }
    {
        SlotList *s = slotList;
        if (s->count < s->cap) {
            shrinkRingBlock(s->raw, (s->cap - s->count) * 8);
            s->cap = s->count;
        }
    }

    contestSel.f0 = 0;
    contestSel.vtable = lbl_80343D78;
    contestSel.f4 = -1;
    contestSel.f8 = 0;
    contestSel.f18 = -1;

    initialArg1 = *arg1;
    initialArg0 = *arg0;

    movieSel.f0 = 0;
    movieSel.f4 = -1;
    movieSel.f8 = 0;
    movieSel.vtable = lbl_80343D48;
    movieSel.items = movieSel.inlineItems;
    movieSel.cap = 0x20;
    movieSel.handlerArg = (void *)&slotList;
    movieSel.handler = &contestSel;
    movieSel.index = 0;
    movieSel.count = 0;

    for (i = 0; i < (*(SlotList **)movieSel.handlerArg)->count; i++) {
        s32 eve = (*(SlotList **)movieSel.handlerArg)->data[i * 2];
        const char *envName = getEventEnvironName(eve);
        int found = 0;
        for (j = 0; j < movieSel.count; j++) {
            if (stricmp((const char *)movieSel.items[j * 2 + 1], envName) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            s32 idx = movieSel.count;
            s32 *dst = &movieSel.items[idx * 2];
            movieSel.count = idx + 1;
            dst[0] = getEventDisplayName(eve);
            dst[1] = (s32)envName;
        }
    }
    qsortWrapper(movieSel.items, movieSel.count, 8, (void *)compareElementStringsIgnoreCase);

    if (initialArg0 >= 0 && initialArg0 < getEveRecordCount()) {
        const char *envName = getEventEnvironName(getEveRecord(initialArg0) + 8);
        for (j = 0; j < movieSel.count; j++) {
            if (stricmp(envName, (const char *)movieSel.items[j * 2 + 1]) == 0) {
                movieSel.index = j;
                break;
            }
        }
    }

    (*(void (**)(void *, void *, s32))(*(u8 **)((char *)movieSel.handler + 0xC) + 0x30))(
        movieSel.handler, movieSel.handlerArg, movieSel.items[movieSel.index * 2 + 1]);
    (*(void (**)(void *, s32, s32))((u8 *)contestSel.vtable + 0x34))(
        &contestSel, initialArg0, initialArg1);
    boundedSprintf(movieSel.path, 0x20, lbl_80343E70, movieSel.items[movieSel.index * 2 + 1], &lbl_8055BFF8);

    p = soundEntryTable;
    {
        u8 *arch = archiveBuf;
        constructDynoTexPool(arch, *(s32 *)((char *)p + 4), 0);
        *(void **)arch = lbl_80343C30;
        *(s32 *)(arch + 0x2C) = 0;
        *(void **)(arch + 0x18) = &lbl_80343C30[3];
        i = 0;
        if (*(s32 *)((char *)p + 4) > 0) {
            const char *prefix = (const char *)&lbl_8055BFE8;
            for (; i < *(s32 *)((char *)p + 4); i++) {
                void *entry = getContestSlotEntry(*(s32 *)(*(char **)p + i * 0x18));
                void *obj = *(void **)((char *)entry + 0x20);
                const char *str = (*(const char *(**)(void *, char *))(*(u8 **)obj + 0x14))(obj, (char *)&lbl_8055BFF0);
                if (strncmp(str, prefix, strlen(prefix)) == 0) {
                    str += strlen(prefix);
                }
                boundedSprintf(sp34, 0x21, (const char *)&lbl_8055BFE0, str);
                addDynoTexEntry(arch, *(s32 *)(*(char **)p + i * 0x18), (s32)sp34);
            }
        }
    }
    *(void **)(archiveBuf + 0x30) = &contestSel;
    *(s32 *)(archiveBuf + 0x34) = -1;
    *(u8 *)(archiveBuf + 0x38) = 0;

    if (arg3 == 0) {
        LoadIntOptionValue(0, lbl_8055BF18, arg2);
    } else {
        *arg2 = 0;
    }
    diffVal = *arg2;
    diffSel.f0 = 0;
    diffSel.f4 = -1;
    diffSel.f8 = 0;
    diffSel.vtable = lbl_80343D18;
    diffSel.index = 0;
    for (i = 0; i < 3; i++) {
        if (diffVal == lbl_802FA4B0[i * 2]) {
            diffSel.index = i;
            break;
        }
    }

    initValueTable(sp58);
    *(void **)(sp58 + 0x50) = lbl_80343CA8;
    *(void **)(sp58 + 0x34) = &lbl_80343CA8[2];
    *(s32 *)(sp58 + 0x48) = 0;
    *(void **)(sp58 + 0x4C) = &contestSel;
    textBuf[0] = 0;
    gWindowTextBuffer = (unsigned char *)textBuf;

    entries[0] = (s32)&sEmptyLabel; entries[1] = 8; entries[2] = (s32)restoreSavedWindowMenuIndex; entries[3] = 0; entries[4] = 0;
    entries[5] = (s32)&lbl_8055BABC; entries[6] = 8; entries[7] = (s32)saveWindowMenuIndex; entries[8] = 1; entries[9] = 0;
    entries[10] = (s32)&lbl_8055BF48; entries[11] = 0x10; entries[12] = 0; entries[13] = (s32)&movieSel; entries[14] = 0;
    entries[15] = (s32)(strBase + 0x9C); entries[16] = 0x10; entries[17] = 0; entries[18] = (s32)&contestSel; entries[19] = 0;
    entries[20] = (s32)(strBase + 0xAC); entries[21] = 0x10; entries[22] = 0; entries[23] = (s32)&diffSel; entries[24] = 0;
    entries[25] = (s32)&sEmptyItemLabel; entries[26] = 6; entries[27] = 0; entries[28] = -1; entries[29] = 0x1B;
    entries[30] = (s32)&sEmptyItemLabel; entries[31] = 6; entries[32] = 0; entries[33] = -2; entries[34] = 0xD;
    entries[35] = (s32)&lbl_8055BF50; entries[36] = 3; entries[37] = (s32)textBuf; entries[38] = 0x100; entries[39] = 0;
    entries[40] = (s32)(strBase + 0xBC); entries[41] = 3; entries[42] = (s32)(archiveBuf + 0x38); entries[43] = 0; entries[44] = 0;
    entries[45] = (s32)(strBase + 0xCC); entries[46] = 0x12; entries[47] = (s32)archiveBuf; entries[48] = 0; entries[49] = 0;
    entries[50] = (s32)(strBase + 0xCC); entries[51] = 2; entries[52] = (s32)(archiveBuf + 0x34); entries[53] = 0; entries[54] = 0;
    entries[55] = 0; entries[56] = 5; entries[57] = (s32)(archiveBuf + 0x18); entries[58] = 0; entries[59] = 0;
    entries[60] = (s32)(strBase + 0xD8); entries[61] = 3; entries[62] = (s32)movieSel.path; entries[63] = 0x20; entries[64] = 0;
    entries[65] = (s32)&lbl_8055BF58; entries[66] = 0xD; entries[67] = (s32)sp58; entries[68] = 0; entries[69] = 0;
    entries[70] = (s32)&lbl_8055BF60; entries[71] = 0xD; entries[72] = (s32)sp58; entries[73] = 1; entries[74] = 0;
    entries[75] = 0; entries[76] = 5; entries[77] = (s32)(sp58 + 0x34); entries[78] = 0; entries[79] = 0;
    entries[80] = (s32)&dbgEmptyLabel; entries[81] = 8; entries[82] = (s32)uiAnimeScriptGetSetValue; entries[83] = 2; entries[84] = 0;
    entries[85] = sModuleParameterBlock[0]; entries[86] = sModuleParameterBlock[1]; entries[87] = sModuleParameterBlock[2]; entries[88] = sModuleParameterBlock[3]; entries[89] = sModuleParameterBlock[4];

    {
        const char *label = strBase + 0xF8;
        if (arg3 != 0) {
            label = strBase + 0xE8;
        }
        cfg = *(const ConfigTemplate *)lbl_802FA4D4;
        cfg.words[0] = (s32)label;
        cfg.words[1] = (s32)entries;
        res = ((s32 (*)(void *, s32, s32, s32))runDescriptorUiFlow)(&cfg, -0x3E7, -0x3E7, 3);
    }

    *arg0 = contestSel.items[contestSel.index].f0;
    *arg1 = contestSel.items[contestSel.index].f4;
    *arg2 = lbl_802FA4B0[diffSel.index * 2];
    setIntOption(0, lbl_8055BF14, *arg0);
    setIntOption(0, lbl_8055BF10, *arg1);
    setIntOption(0, lbl_8055BF18, *arg2);
    gWindowTextBuffer = 0;
    {
        void *tmp = soundEntryTable;
        if (tmp != 0) {
            *(s32 *)((char *)tmp + 0) = 0;
            *(s32 *)((char *)tmp + 4) = 0;
            *(s32 *)((char *)tmp + 8) = 0;
            fn_80128668(tmp);
        }
    }
    soundEntryTable = 0;
    if (res == -1) {
        uiTableDestroy(sp58, 0);
        destroyDynoTexPool(archiveBuf, 0);
        movieSel.index = 0;
        movieSel.items = 0;
        movieSel.count = 0;
        movieSel.cap = 0;
        contestSel.f18 = -1;
        contestSel.index = 0;
        contestSel.f1C = 0;
        {
            SlotList *s = slotList;
            if (s != 0) {
                freeNewArrayBlock(s->raw);
                if (s != 0) {
                    s->data = 0;
                    s->count = 0;
                    s->cap = 0;
                }
                fn_80128668(s);
            }
            slotList = 0;
        }
        return 0;
    }
    uiTableDestroy(sp58, 0);
    destroyDynoTexPool(archiveBuf, 0);
    movieSel.index = 0;
    movieSel.items = 0;
    movieSel.count = 0;
    movieSel.cap = 0;
    contestSel.f18 = -1;
    contestSel.index = 0;
    contestSel.f1C = 0;
    {
        SlotList *s = slotList;
        if (s != 0) {
            freeNewArrayBlock(s->raw);
            if (s != 0) {
                s->data = 0;
                s->count = 0;
                s->cap = 0;
            }
            fn_80128668(s);
        }
        slotList = 0;
    }
    return 1;
}
#pragma pop

void uiTableDestroy(void *, unsigned int);
/* Deleting destructor for nw4hbm::snd::detail::DisposeCallbackManager. */
void *DisposeCallbackManager_deletingDestructor(void *this_, s32 deletingFlag) {
    if (this_) {
        if (this_ != 0) {
            uiTableDestroy(this_, 0);
        }
        if (deletingFlag > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

/* fn_80128668 = freeCppObject: the project-wide C++ deallocator (operator delete,
 * frees via MemFreeRing(obj, 3)). Local alias because the global rename is blocked
 * by leftover draft files still referencing the generated name. */
#define freeCppObject fn_80128668
/* CodeWarrior deleting-destructor helper: free the object with operator delete when deleting, then return it. */ s32 safeDeleteObject12(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with operator delete when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        freeCppObject((void *)object);
    }
    return object;
}
#undef freeCppObject

/* Scalar deleting destructor for nw4hbm::snd::MemorySoundArchive: runs the base
 * subobject destructor (destroyDynoTexPool, deleteFlag 0) and, when deletingFlag > 0,
 * frees the object (fn_80128668 = operator delete, mode 3). Returns this_. */
long __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_8024A1AC(long this_, long deletingFlag) {
    if (this_ != 0) {
        destroyDynoTexPool((void*)this_, 0);
        if (deletingFlag > 0) {
            fn_80128668((void*)this_);
        }
    }
    return this_;
}

#pragma scheduling invalid_target
/* Deleting destructor of the race-movie list: the object keeps its {item array,
 * count, flag} record at +0x10 (items are {id, name} pairs; its prev/next
 * handlers pick a name by the +0x11C index and build a "%s/race.%s" path), so
 * this drops the current selection, re-initialises that record, and frees the
 * object when deleteFlag > 0. The guard tests the record's own address -- an
 * inlined member call's `this != NULL` check, so it can never fail. */
/* Race-movie list deleting destructor: clear the selection index at 0x11C, re-zero the {items, count, flag} record at 0x10, and free the object when shouldFree > 0. */ void *raceMovieListDeletingDestructor(void *listObj, s32 shouldFree) {
    char *base;
    unsigned int offset;
    s32 zero = 0;
    if (listObj != 0) {
        base = (char *)listObj;
        *(s32 *)(base + 0x11C) = zero;
        if ((base + 0x10 != 0) && ((char *)listObj + 0x10 != 0)) {
            offset = 0x10;
            *(s32 *)((char *)listObj + offset) = zero;
            *(s32 *)((char *)listObj + 0x14) = zero;
            *(s32 *)((char *)listObj + 0x18) = zero;
        }
        if (shouldFree > 0) {
            fn_80128668(listObj);
        }
    }
    return listObj;
}
#pragma scheduling reset
/* Deleting-destructor helper: reset fields at +0x10, +0x18, and +0x1C, then free the
 * object when deleteFlag > 0. */
void *listRecordDeletingDestructor(void *self, s32 deleteFlag) {
    if (self != 0) {
        *(s32 *)((char *)self + 0x18) = -1;
        *(s32 *)((char *)self + 0x1C) = *(s32 *)((char *)self + 0x10) = 0;
        if (deleteFlag > 0) {
            fn_80128668(self);
        }
    }
    return self;
}

#pragma push
#pragma scheduling invalid_target
/* Search the list's inline entries (count at +0x14, entries at +0x20, stride 0xC) for the key pair (key0, key1) and store the match's index at +0x10; do nothing when no entry matches. */ void selectListItemByKey(void *list, s32 key0, s32 key1) {
    /* Search entries starting at +0x20 (stride 0xC) for a pair (arg1,arg2) and set the
     * selected index at +0x10 to the match's position; does nothing if not found. */
    s32 count = *(s32 *)((char *)list + 0x14);
    char *entry = (char *)list;
    s32 index = 0;
    while (count-- > 0) {
        if (key0 == *(s32 *)(entry + 0x20) && key1 == *(s32 *)(entry + 0x24)) {
            *(s32 *)((char *)list + 0x10) = index;
            return;
        }
        entry += 0xC;
        index++;
    }
}
#pragma pop
extern char lbl_80343E7C[];
extern int getEventContestEntry();
extern int getEveRecord();
extern const char *getEventEnvironName(s32);
extern int getCurrentEventName(int);
extern int stricmp(const char *, const char *);
static inline s32 find_archive_index(void *record, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (record == (void *)getEventContestEntry(*(int *)((char *)record + 4), i))
            return i;
    }
    return -1;
}
static inline s32 find_table_index(void *table, void *record) {
    s32 i;
    s32 count = *(s32 *)((char *)table + 4);
    for (i = 0; i < count; i++) {
        if (*(s32 *)record == *(s32 *)(*(char **)table + i * 0x18))
            return i;
    }
    return -1;
}
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Append menu entries for every contest-list record whose environ name matches `name`. */ extern "C" void collectContestEntriesByName(void *menu, void **entryList, int name, int unused) {
    class EventObj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual int v4(char *, int);
    };
    int zero = 0;
    register void *object;
    register int i;
    void **listHeader;
    (void)unused;
    *(int *)((char *)menu + 0x1C) = name;
    object = menu;
    *(int *)((char *)object + 0x10) = zero;
    listHeader = entryList;
    i = zero;
    *(int *)((char *)object + 0x14) = zero;
    {
        register int archiveIndex;
        register int archiveCount;
        register void *record;
        register int offset;
        offset = zero;
        goto outer_check;
outer_body:
        if (stricmp((char *)getEventEnvironName(
                        (s32)*(void **)((char *)*(void **)*listHeader + offset)),
                    *(char **)((char *)object + 0x1C)) == 0) {
            void *header = *listHeader;
            int itemCount = *(int *)((char *)object + 0x14);
            char *array = *(char **)header;
            char *entry = array + offset;
            record = *(void **)(entry + 4);
            {
                char *item = (char *)object + itemCount * 0xC;
                *(int *)(item + 0x20) = *(int *)((char *)record + 4);
            }
            archiveCount = *(int *)((char *)((int (*)(int))getEveRecord)(
                             *(int *)((char *)record + 4)) + 0x70);
            archiveIndex = find_archive_index(record, archiveCount);
            *(int *)((char *)object +
                     *(int *)((char *)object + 0x14) * 0xC + 0x24) =
                archiveIndex;
            {
                int tableIndex = find_sound_entry_inline((int *)record);
                if (gControllersReadyCheck != 0 && tableIndex >= 0) {
                    *(int *)((char *)object +
                             *(int *)((char *)object + 0x14) * (unsigned short)0xC + 0x28) =
                        *(int *)(*(char **)soundEntryTable + tableIndex * 0x18 + 4);
                } else {
                    int key = getCurrentEventName(*(int *)record);
                    *(int *)((char *)object +
                             *(int *)((char *)object + 0x14) * 0xC + 0x28) =
                        ((EventObj *)(*(void **)((char *)record + 0x20)))->v4(
                            lbl_80343E7C, key);
                }
            }
            *(int *)((char *)object + 0x14) =
                *(int *)((char *)object + 0x14) + 1;
        }
        offset += 8;
        ++i;
outer_check:
        if (i < *(int *)((char *)*listHeader + 4))
            goto outer_body;
    }
}
#pragma pop
int stricmp(const char*, const char*);
// qsort comparison callback: case-insensitively compare the strings held in the two elements.
/* Case-insensitive comparator for qsort over 8-byte entries holding char* pointers. */ void compareElementStringsIgnoreCase(const char** lhs, const char** rhs) {
    stricmp(*lhs, *rhs);
}

s32 fn_8024974C();
/* Run the selection-menu setup with the conditional filter disabled (accept
 * all), passing through the three output slots that receive the selection. */
/* Run the contest/event selection menu with the conditional contest filter disabled (accept every entry); the three out slots receive the chosen cup index, event index and mirror/mode value. */ void runEventSelectionMenuNoFilter(s32 cupIndexOut, s32 eventIndexOut, s32 mirrorModeOut) {
    fn_8024974C(cupIndexOut, eventIndexOut, mirrorModeOut, 0);
}

extern int getEveRecordCount(void);
extern int getEveRecord();
extern int getEventContestEntry();
extern void LoadIntOptionValue(s32, s32, s32 *);
extern s32 setIntOption(s32, s32, s32);
extern void collectEventPathObjectRecords(void *);
extern u8 fn_8024B070(s32 *, s32 **);
extern s32 lbl_8055BF10;
extern s32 lbl_8055BF14;
static inline s32 find_eve_entry(s32 *entry, s32 count, s32 key) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (*entry == key)
            return i;
        entry = (s32 *)((u8 *)entry + 0x18);
    }
    return -1;
}
#pragma bool_conversion off
/* Restore the saved multiplayer event selection: validate the saved cup and
 * event ids, resolve them through the loaded-object table to a contest slot,
 * normalize the event index, and write the result back to the saved options.
 * Returns 1 when a valid selection was found and stored, 0 otherwise. */
s32 MEvent_SelectMultiplayer(s32 *cupIndex, s32 *eventIndex, s32 *mirrorMode) {
    extern void *getContestSlotEntry(s32);
    /* Table of 0x18-byte records filled by collectEventPathObjectRecords, keyed by object id at
     * +0; `bytes` is its inline storage. */
    struct KeyTable {
        void *data;
        s32 count;
        s32 size;
        u8 bytes[0xC00];
    } table;
    s32 key;
    register s32 *tableEntry;
    register s32 tableIndex;
    register s32 recordKey;
    s32 scanIndex;
    register s32 entryCount;
    void *record;
    s32 stored;

    *cupIndex = -1;
    *eventIndex = 0;
    *mirrorMode = 0;
    LoadIntOptionValue(0, lbl_8055BF14, cupIndex);
    LoadIntOptionValue(0, lbl_8055BF10, eventIndex);

    *(volatile s32 *)&table.count = 0;
    *(volatile void **)&table.data = table.bytes;
    *(volatile s32 *)&table.size = 0x80;
    collectEventPathObjectRecords(&table);
    key = -1;

    scanIndex = *cupIndex;
    if (scanIndex >= 0 && scanIndex < getEveRecordCount()) {
        record = (void *)getEveRecord(scanIndex);
        entryCount = *eventIndex;
        if (entryCount >= 0 && entryCount < *(s32 *)((u8 *)record + 0x70)) {
            record = (void *)getEventContestEntry(*(volatile s32 *)cupIndex, entryCount);
            entryCount = table.count;
            recordKey = *(s32 *)record;
            tableEntry = (s32 *)table.data;
            tableIndex = find_eve_entry(tableEntry, entryCount, recordKey);
            if (tableIndex >= 0)
                key = recordKey;
        }
    }

    if (((s32 (*)(s32 *, s32 **))fn_8024B070)(&key, (s32 **)&table.data)) {
        *cupIndex = *(s32 *)((u8 *)getContestSlotEntry(key) + 4);
        *eventIndex = -1;
        entryCount = *(s32 *)((u8 *)getEveRecord(*cupIndex) + 0x70);
        scanIndex = entryCount;
        goto event_continue;
event_loop:
        if (*(s32 *)getEventContestEntry(*cupIndex, scanIndex) == key) {
            *eventIndex = scanIndex;
            goto event_done;
        }
event_continue:
        if (scanIndex-- > 0)
            goto event_loop;
event_done:
        setIntOption(0, lbl_8055BF14, *cupIndex);
        setIntOption(0, lbl_8055BF10, *eventIndex);
        *(volatile s32 *)&table.data = 0;
        stored = 1;
        *(volatile s32 *)&table.count = 0;
        *(volatile s32 *)&table.size = 0;
        return stored;
    }
    *(volatile s32 *)&table.data = 0;
    stored = 0;
    *(volatile s32 *)&table.count = 0;
    *(volatile s32 *)&table.size = 0;
    return stored;
}
/* Sets -1 and returns 1 when the system is not ready, otherwise returns 0. */
/* Return 1 and set *outValue to -1 when both controllers aren't ready yet; else return 0. */ s32 checkControllersNotReady(s32 *outValue) {
    if (MRollBothControllersReady() == 0) {
        *outValue = -1;
        return 1;
    } else {
        return 0;
    }
}

#pragma use_lmw_stmw off
#pragma opt_propagation off
s32 fn_8024A6EC(s32 *arg0, void *arg1) {
    extern int MRollBothControllersReady();
    extern void *buildArchiveEntryList(void *, void *, int);
    extern void selectEntryByName(void *, char *);
    extern s32 configGetEntryName(void *, s32);
    extern s32 getRecordThirdFieldAddress(s32, s32);
    extern s32 getRecordFieldAddress(s32, s32);
    extern s32 getRecordExtraFieldAddress(s32, s32);
    extern s32 runDescriptorUiFlow(s32 *, s32, s32, s32, s32, s32, s32, s32);
    extern char lbl_80343998[];
    extern s32 lbl_802FA4E8[];
    extern s32 sModuleParameterBlock[];
    extern int lbl_8055BF68, lbl_8055BF70, lbl_8055BF78, lbl_8055BF80;
    extern int lbl_8055BF88, lbl_8055BF90, lbl_8055BF98, lbl_8055BFA0;
    extern int lbl_8055BFA8, lbl_8055BFB0, lbl_8055BFB8;
    extern int sEmptyItemLabel;
    typedef struct { s32 w[5]; } Desc5;
    struct {
        Desc5 header;
        s32 pad;
        Desc5 items[32];
        s32 work[0xA4];
    } f;
    s32 *work;
    char *base = lbl_80343998;
    s32 z_1;
    s32 z_2;
    s32 z_3;
    s32 z_4;
    s32 z_5;
    s32 z_6;
    s32 z_7;
    s32 z_8;
    s32 z_9;
    s32 z_10;
    s32 z_11;
    s32 z_12;
    s32 z_13;
    s32 z_14;
    s32 z_15;
    s32 z_16;
    s32 z_17;
    s32 r;
    if (MRollBothControllersReady() == 0) return 0;
    ((void (*)(void *, void *))buildArchiveEntryList)(f.work, arg1);
    selectEntryByName(f.work, (char *)*arg0);
    work = f.work;
    f.items[0].w[0] = (s32)&lbl_8055BF68; f.items[0].w[1] = 5; f.items[0].w[2] = (s32)work; f.items[0].w[3] = 0; f.items[0].w[4] = 0;
    z_1 = 0; f.items[1].w[2] = configGetEntryName(work, 0); f.items[1].w[1] = 3; f.items[1].w[0] = (s32)(base + 0x118); f.items[1].w[3] = z_1; f.items[1].w[4] = 0;
    f.items[2].w[1] = 0; f.items[2].w[0] = (s32)(base + 0x118); f.items[2].w[2] = 0; f.items[2].w[3] = 1; f.items[2].w[4] = 0;
    z_2 = 0; f.items[3].w[2] = configGetEntryName(work, 1); f.items[3].w[1] = 3; f.items[3].w[0] = (s32)(base + 0x124); f.items[3].w[3] = z_2; f.items[3].w[4] = 0;
    f.items[4].w[1] = 0; f.items[4].w[0] = (s32)(base + 0x124); f.items[4].w[2] = 0; f.items[4].w[3] = 2; f.items[4].w[4] = 0;
    z_3 = 0; f.items[5].w[2] = configGetEntryName(work, 2); f.items[5].w[1] = 3; f.items[5].w[0] = (s32)(base + 0x130); f.items[5].w[3] = z_3; f.items[5].w[4] = 0;
    f.items[6].w[1] = 0; f.items[6].w[0] = (s32)(base + 0x130); f.items[6].w[2] = 0; f.items[6].w[3] = 3; f.items[6].w[4] = 0;
    z_4 = 0; f.items[7].w[2] = configGetEntryName(work, 3); f.items[7].w[1] = 3; f.items[7].w[0] = (s32)(base + 0x13C); f.items[7].w[3] = z_4; f.items[7].w[4] = 0;
    f.items[8].w[1] = 0; f.items[8].w[0] = (s32)(base + 0x13C); f.items[8].w[2] = 0; f.items[8].w[3] = 4; f.items[8].w[4] = 0;
    z_5 = 0; f.items[9].w[2] = configGetEntryName(work, 4); f.items[9].w[1] = 3; f.items[9].w[0] = (s32)(base + 0x148); f.items[9].w[3] = z_5; f.items[9].w[4] = 0;
    f.items[10].w[1] = 0; f.items[10].w[0] = (s32)(base + 0x148); f.items[10].w[2] = 0; f.items[10].w[3] = 5; f.items[10].w[4] = 0;
    z_6 = 0; f.items[11].w[2] = configGetEntryName(work, 5); f.items[11].w[1] = 3; f.items[11].w[0] = (s32)(base + 0x154); f.items[11].w[3] = z_6; f.items[11].w[4] = 0;
    f.items[12].w[1] = 0; f.items[12].w[0] = (s32)(base + 0x154); f.items[12].w[2] = 0; f.items[12].w[3] = 6; f.items[12].w[4] = 0;
    z_7 = 0; f.items[13].w[2] = configGetEntryName(work, 6); f.items[13].w[1] = 3; f.items[13].w[0] = (s32)(base + 0x160); f.items[13].w[3] = z_7; f.items[13].w[4] = 0;
    f.items[14].w[1] = 0; f.items[14].w[0] = (s32)(base + 0x160); f.items[14].w[2] = 0; f.items[14].w[3] = 7; f.items[14].w[4] = 0;
    z_8 = 0; f.items[15].w[2] = getRecordFieldAddress((s32)work, 0); f.items[15].w[1] = 3; f.items[15].w[0] = (s32)&lbl_8055BF70; f.items[15].w[3] = z_8; f.items[15].w[4] = 0;
    z_9 = 0; f.items[16].w[2] = getRecordThirdFieldAddress((s32)work, 0); f.items[16].w[1] = 3; f.items[16].w[0] = (s32)(base + 0x16C); f.items[16].w[3] = z_9; f.items[16].w[4] = 0;
    f.items[17].w[2] = getRecordExtraFieldAddress((s32)work, 0); f.items[17].w[1] = 2; f.items[17].w[0] = (s32)&lbl_8055BF78; f.items[17].w[3] = 0; f.items[17].w[4] = 0;
    z_10 = 0; f.items[18].w[2] = getRecordFieldAddress((s32)work, 1); f.items[18].w[1] = 3; f.items[18].w[0] = (s32)&lbl_8055BF80; f.items[18].w[3] = z_10; f.items[18].w[4] = 0;
    z_11 = 0; f.items[19].w[2] = getRecordThirdFieldAddress((s32)work, 1); f.items[19].w[1] = 3; f.items[19].w[0] = (s32)(base + 0x178); f.items[19].w[3] = z_11; f.items[19].w[4] = 0;
    f.items[20].w[2] = getRecordExtraFieldAddress((s32)work, 1); f.items[20].w[1] = 2; f.items[20].w[0] = (s32)&lbl_8055BF88; f.items[20].w[3] = 0; f.items[20].w[4] = 0;
    z_12 = 0; f.items[21].w[2] = getRecordFieldAddress((s32)work, 2); f.items[21].w[1] = 3; f.items[21].w[0] = (s32)&lbl_8055BF90; f.items[21].w[3] = z_12; f.items[21].w[4] = 0;
    z_13 = 0; f.items[22].w[2] = getRecordThirdFieldAddress((s32)work, 2); f.items[22].w[1] = 3; f.items[22].w[0] = (s32)(base + 0x184); f.items[22].w[3] = z_13; f.items[22].w[4] = 0;
    f.items[23].w[2] = getRecordExtraFieldAddress((s32)work, 2); f.items[23].w[1] = 2; f.items[23].w[0] = (s32)&lbl_8055BF98; f.items[23].w[3] = 0; f.items[23].w[4] = 0;
    z_14 = 0; f.items[24].w[2] = getRecordFieldAddress((s32)work, 3); f.items[24].w[1] = 3; f.items[24].w[0] = (s32)&lbl_8055BFA0; f.items[24].w[3] = z_14; f.items[24].w[4] = 0;
    z_15 = 0; f.items[25].w[2] = getRecordThirdFieldAddress((s32)work, 3); f.items[25].w[1] = 3; f.items[25].w[0] = (s32)(base + 0x190); f.items[25].w[3] = z_15; f.items[25].w[4] = 0;
    f.items[26].w[2] = getRecordExtraFieldAddress((s32)work, 3); f.items[26].w[1] = 2; f.items[26].w[0] = (s32)&lbl_8055BFA8; f.items[26].w[3] = 0; f.items[26].w[4] = 0;
    z_16 = 0; f.items[27].w[2] = getRecordFieldAddress((s32)work, 4); f.items[27].w[1] = 3; f.items[27].w[0] = (s32)&lbl_8055BFB0; f.items[27].w[3] = z_16; f.items[27].w[4] = 0;
    z_17 = 0; f.items[28].w[2] = getRecordThirdFieldAddress((s32)work, 4); f.items[28].w[1] = 3; f.items[28].w[0] = (s32)(base + 0x19C); f.items[28].w[3] = z_17; f.items[28].w[4] = 0;
    f.items[29].w[2] = getRecordExtraFieldAddress((s32)work, 4); f.items[29].w[1] = 2; f.items[29].w[0] = (s32)&lbl_8055BFB8; f.items[29].w[3] = 0; f.items[29].w[4] = 0;
    f.items[30].w[1] = 6; f.items[30].w[0] = (s32)&sEmptyItemLabel; f.items[30].w[2] = 0; f.items[30].w[3] = -1; f.items[30].w[4] = 0x1b;
    f.items[31].w[0] = sModuleParameterBlock[0]; f.items[31].w[1] = sModuleParameterBlock[1]; f.items[31].w[2] = sModuleParameterBlock[2]; f.items[31].w[3] = sModuleParameterBlock[3]; f.items[31].w[4] = sModuleParameterBlock[4];
    f.header = *(const Desc5 *)lbl_802FA4E8;
    f.header.w[1] = (s32)f.items;
    r = ((s32 (*)(Desc5 *, s32, s32, s32))runDescriptorUiFlow)(&f.header, -0x3E7, -0x3E7, 1);
    if (r != -1) {
        *arg0 = configGetEntryName(work, r - 1);
        work[6] = 0;
        work[7] = 0;
        work[8] = 0;
        return 1;
    }
    work[6] = 0;
    work[7] = 0;
    work[8] = 0;
    return 0;
}
#pragma opt_propagation reset
#pragma use_lmw_stmw reset
/* Destructor of the archive entry-list object (vtable ArchiveList_vtable): drops
 * the entry-array descriptor at +0x18 (array pointer, count and capacity; the
 * entries themselves live in the inline buffer at +0x24, so nothing is freed),
 * then frees the object itself only when shouldDelete > 0. */
void *destroyArchiveList(void *object, int shouldDelete) {
    struct ArchiveList {
        void *vtable;             /* 0x00 */
        char pad04[0x14];
        void **entries;           /* 0x18: sorted unique (name, flag) entries */
        s32 entryCount;           /* 0x1C */
        s32 entryCapacity;        /* 0x20: 10 while the inline array is used */
    };
    struct ArchiveList *list = (struct ArchiveList *)object;

    if (object != 0) {
        if (&list->entries != 0) {
            if (&list->entries != 0) {
                list->entries = 0;
                list->entryCount = 0;
                list->entryCapacity = 0;
            }
        }
        if (shouldDelete > 0) fn_80128668(object);
    }
    return object;
}

extern void *initSoundSearchResult(void *, const char *, void *);
extern void selectSoundMatchById(void *, s32);
extern s32 configField64Offset(s32);
extern s32 getMatchEntryString(void *, s32);
extern s32 getSoundMatchValue(void *, s32);
extern s32 getSoundArchivePtr(s32);
extern s32 configField98Offset(s32);
extern s32 runDescriptorUiFlow(s32 *, s32, s32, s32, s32, s32, s32, s32);
extern void destroyDynoTexPool(void *, unsigned int);
extern s32 lbl_802FA4FC[];
extern char lbl_80343998[];
extern s32 sModuleParameterBlock[];
extern int sEmptyItemLabel;
extern int lbl_8055BF68;
#pragma opt_common_subs off
#pragma use_lmw_stmw off
s32 fn_8024ACB4(s32 *arg0, s32 arg1, void *arg2) {
    typedef struct { s32 words[5]; } ConfigTemplate;
    union {
        s32 words[126];
        struct {
            ConfigTemplate header;
            s32 setup[116];
            ConfigTemplate footer;
        } parts;
    } config;
    register s32 *output = arg0;
    register void *work = arg2;
    char *const name = lbl_80343998;
    register s32 zero = 0;
    register s32 three = 3;
    register s32 five = 5;
    s32 minusOne = -1;
    s32 hex12 = 0x12;
    register const char *label = (const char *)arg1;
    s32 result;

    if (MRollBothControllersReady() == 0) return 0;
    initSoundSearchResult((char *)config.words + 0x18, label, work);
    selectSoundMatchById((char *)config.words + 0x18, *output);
    config.words[46] = (s32)&lbl_8055BF68; work = (char *)config.words + 0x18; config.words[49] = zero;
    config.words[48] = (s32)work;
    config.words[47] = five;
    config.words[50] = zero;

    config.words[53] = getMatchEntryString(work, 0);
    label = name + 0x16c;
    config.words[52] = three;
    config.words[51] = (s32)label;
    config.words[54] = 0;
    config.words[55] = zero;
    config.words[59] = getSoundMatchValue(work, 0);
    config.words[57] = zero;
    config.words[56] = (s32)label;
    config.words[58] = zero;
    config.words[60] = zero;

    config.words[63] = getMatchEntryString(work, 1);
    label = name + 0x178;
    config.words[62] = three;
    config.words[61] = (s32)label;
    config.words[64] = zero;
    config.words[65] = zero;
    config.words[69] = getSoundMatchValue(work, 1);
    config.words[67] = zero;
    config.words[66] = (s32)label;
    config.words[68] = zero;
    config.words[70] = zero;

    config.words[73] = getMatchEntryString(work, 2);
    label = name + 0x184;
    config.words[72] = three;
    config.words[71] = (s32)label;
    config.words[74] = zero;
    config.words[75] = zero;
    config.words[79] = getSoundMatchValue(work, 2);
    config.words[77] = zero;
    config.words[76] = (s32)label;
    config.words[78] = zero;
    config.words[80] = zero;

    config.words[83] = getMatchEntryString(work, 3);
    label = name + 0x190;
    config.words[82] = three;
    config.words[81] = (s32)label;
    config.words[84] = zero;
    config.words[85] = zero;
    config.words[89] = getSoundMatchValue(work, 3);
    config.words[87] = zero;
    config.words[86] = (s32)label;
    config.words[88] = zero;
    config.words[90] = zero;

    config.words[93] = getMatchEntryString(work, 4);
    label = name + 0x19c;
    config.words[92] = three;
    config.words[91] = (s32)label;
    config.words[94] = zero;
    config.words[95] = zero;
    config.words[99] = getSoundMatchValue(work, 4);
    config.words[97] = zero;
    config.words[96] = (s32)label;
    config.words[98] = zero;
    config.words[100] = zero;

    config.words[103] = getSoundArchivePtr((s32)work);
    label = name + 0xCC;
    config.words[102] = hex12;
    config.words[101] = (s32)label;
    config.words[104] = zero;
    config.words[105] = zero;
    config.words[108] = configField98Offset((s32)work);
    config.words[107] = 2;
    config.words[106] = (s32)label;
    config.words[109] = zero;
    config.words[110] = zero;
    config.words[113] = configField64Offset((s32)work);
    config.words[112] = three;
    config.words[111] = (s32)(name + 0xBC);
    config.words[115] = zero;
    config.words[114] = zero;
    config.words[117] = 6;
    config.words[116] = (s32)&sEmptyItemLabel;
    config.words[118] = zero;
    config.words[119] = minusOne;
    config.words[121] = sModuleParameterBlock[0];
    config.words[120] = 0x1B;
    config.words[122] = sModuleParameterBlock[1];
    config.words[123] = sModuleParameterBlock[2];
    config.words[124] = sModuleParameterBlock[3];
    config.words[125] = sModuleParameterBlock[4];
    config.parts.header = *(const ConfigTemplate *)lbl_802FA4FC;
    config.words[1] = (s32)&config.words[46];

    result = runDescriptorUiFlow(config.words, -0x3E7, -0x3E7, 1,
                         config.words[4], config.words[3],
                         config.words[2], config.words[0]);
    if (result != -1) {
        *output = result;
        destroyDynoTexPool((char *)config.words + 0x64, -1);
        config.words[12] = zero;
        config.words[13] = zero;
        config.words[14] = zero;
        return 1;
    }
    destroyDynoTexPool((char *)config.words + 0x64, -1);
    config.words[12] = zero;
    config.words[13] = zero;
    config.words[14] = zero;
    return 0;
}
/* Destructor of the sound-archive selector object: tears down the embedded
 * nw4hbm::snd::MemorySoundArchive at +0x4C (flag -1: the archive itself is a
 * member, so it is not freed), drops the entry-array descriptor at +0x18
 * (array pointer, count and capacity), and frees the object itself only when
 * deleteFlag > 0 (the scalar-deleting-destructor case). */
/* Destructor of the sound-archive selector: destroys its embedded memory sound archive, clears the entry-array descriptor, and frees the object when deleteFlag > 0. */ void *destroySoundArchiveSelector(void *object, s32 deleteFlag) {
    struct ArchiveSelector {
        void* vtable;                // at 0x00
        s32 field_4;                 // at 0x04
        s32 field_8;                 // at 0x08
        s32 field_C;                 // at 0x0C
        s32 field_10;                // at 0x10
        s32 field_14;                // at 0x14
        void** entries;              // at 0x18: matching sound entries
        s32 entryCount;              // at 0x1C
        s32 entryCapacity;           // at 0x20: 10 while the inline array is used
        char inlineEntries[0x28];    // at 0x24: first entries live here
        s32 soundArchive;            // at 0x4C: nw4hbm::snd::MemorySoundArchive
    };
    struct ArchiveSelector* self = (struct ArchiveSelector*)object;

    if (object != 0) {
        destroyDynoTexPool(&self->soundArchive, -1);
        if (&self->entries != 0) {
            if (&self->entries != 0) {
                self->entries = 0;
                self->entryCount = 0;
                self->entryCapacity = 0;
            }
        }
        if (deleteFlag > 0) {
            fn_80128668(object);
        }
    }
    return object;
}

extern s32 isLastLayoutUnset(void);
extern s32 fn_8024A6EC(s32 *, void *);
extern s32 fn_8024ACB4(s32 *, s32, void *);
extern u8 lbl_8055F298;
static inline s32 findEntry8024B070(s32 **arg1, s32 *arg0, s32 n) {
    s32 offset;
    s32 i;
    i = 0;
    offset = 0;
    for (; i < n; offset += 0x18, i++) {
        s32 item = *(s32 *)((u8 *)*arg1 + offset);
        s32 key = *arg0;
        if (item == key) return i;
    }
    return -1;
}

#pragma push
#pragma scheduling reset
u8 fn_8024B070(s32 *arg0, s32 **arg1) {
    s32 i = findEntry8024B070(arg1, arg0, *(const s32 *)((const u8 *)arg1 + 4));
    s32 sp8;
    if (i >= 0) {
        sp8 = *(s32 *)((u8 *)*arg1 + i * 0x18 + 0xC);
    } else {
        sp8 = 0;
    }
    if (isLastLayoutUnset() != 0) {
        lbl_8055F298 = 0;
    }
    while (lbl_8055F298 != 0 || fn_8024A6EC(&sp8, arg1) != 0) {
        lbl_8055F298 = 0;
        if (fn_8024ACB4(arg0, sp8, arg1) != 0) {
            lbl_8055F298 = 1;
            break;
        }
    }
    return lbl_8055F298;
}
extern void *getContestSlotEntry(s32);
extern int strlen(const char *);
extern int strncmp(const char *, const char *, unsigned int);
extern s32 sNameKey;
extern s32 sCareerPrefix;
extern s32 sTexPathFormat;
extern char sTexturePathBuffer[];
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma dont_inline getContestSlotTexturePath
extern s32 getContestSlotTexturePath(s32);
#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* Build the texture path "/<name>.tex" for a contest slot entry's name (stripping the career_ prefix) into a static buffer. */ s32 getContestSlotTexturePath(s32 slotIndex) {
    class Obj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual char *get(const char *);
    };
    void *manager;
    void *object;
    char *result;
    char *prefix;
    char *buffer;

    manager = ((void *(*)(s32))getContestSlotEntry)(slotIndex);
    object = *(void **)((char *)manager + 0x20);
    result = ((Obj *)object)->get((const char *)&sNameKey);
    prefix = (char *)&sCareerPrefix;
    if (strncmp(result, prefix, strlen(prefix)) == 0) {
        result += strlen(prefix);
    }
    buffer = sTexturePathBuffer;
    ((void (*)(void *, int, const char *, ...))boundedSprintf)(
        buffer, 0x21, (const char *)&sTexPathFormat, result);
    return (s32)buffer;
}
#pragma pop
/* RealName: CompareArchiveEntryByName (qsort comparator: flagged entries first, then case-insensitive name) */
/* qsort comparator for 8-byte archive entries: flagged entries (byte 4) sort first, then case-insensitive name via stricmp. */ int compareArchiveEntryByName(char *arg0, char *arg1) {
#define CompareArchiveEntryByName compareArchiveEntryByName
#define entryA arg0
#define entryB arg1
    /* Compare 8-byte archive entries: sort flagged entries before unflagged, then by name (case-insensitive). */
    unsigned char first = ((unsigned char *)entryA)[4];
    if (first != 0 && ((unsigned char *)entryB)[4] == 0) return 1;
    if (((unsigned char *)entryB)[4] != 0 && first == 0) return -1;
    return stricmp(*(char **)entryA, *(char **)entryB);
#undef first
#undef entryA
#undef entryB
#undef CompareArchiveEntryByName
}

extern void *getLocalizedText(void *);
extern char lbl_80343B54[];
#pragma push
#pragma use_lmw_stmw off
void initWindowMenuNameRecords(arg0)
void *arg0;
{
    s32 one;
    s32 selected;
    s32 i;
    s32 offset;
    char *search;
    void *list;
    s32 zero;
    unsigned int entry;
    unsigned int record;
    u8 **strings;
    selected = getActiveWindowMenuIndex();
    *(s32 *)((u8 *)arg0 + 0x280) = selected;
    strings = *(u8 ***)((u8 *)arg0 + 0x18);
    search = (char *)strings[selected * 2];
    memset((u8 *)arg0 + 0x78, 0, 0x208);
    one = 1;
    i = 0;
    *(s32 *)((u8 *)arg0 + 0xDC) = one;
    offset = 0;
    *(s32 *)((u8 *)arg0 + 0x144) = one;
    zero = 0;
    *(s32 *)((u8 *)arg0 + 0x1AC) = one;
    *(s32 *)((u8 *)arg0 + 0x214) = one;
    *(s32 *)((u8 *)arg0 + 0x27C) = one;
    goto check_loop;
loop_body:
    entry = *(unsigned int *)list + offset;
    if (stricmp(search, *(char **)(entry + 0xC)) == 0) {
        record = (unsigned int)arg0 + *(s32 *)(entry + 8) * 0x68 + 0x78;
        {
            char *src = *(char **)(entry + 4);
            s32 remaining = 0x32;
            char *dst = (char *)record;
            while ((s8)(*dst++ = *src++) != 0) {
                if (--remaining <= 0) {
                    dst[-1] = zero;
                    break;
                }
            }
        }
        if (*(u8 *)(entry + 0x14) != 0) {
            char *src = *(char **)(entry + 0x10);
            s32 remaining = 0x32;
            char *dst = (char *)(record + 0x32);
            while ((s8)(*dst++ = *src++) != 0) {
                if (--remaining <= 0) {
                    dst[-1] = zero;
                    break;
                }
            }
            *(s32 *)(record + 0x64) = one;
        } else {
            char *src = (char *)getLocalizedText(lbl_80343B54);
            s32 remaining = 0x32;
            char *dst = (char *)(record + 0x32);
            while ((s8)(*dst++ = *src++) != 0) {
                if (--remaining <= 0) {
                    dst[-1] = zero;
                    break;
                }
            }
            *(s32 *)(record + 0x64) = zero;
        }
    }
    offset += 0x18;
    i++;
check_loop:
    list = *(void **)((u8 *)arg0 + 0x74);
    if (i < *(s32 *)((u8 *)list + 4)) {
        goto loop_body;
    }
}
#pragma pop
extern void qsortWrapper(void *, int, int, void *);
extern char ArchiveList_vtable[];
extern int stricmp(const char *, const char *);
extern void *memset(void *, int, unsigned int);
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Build the sorted unique archive entry list: for each 0x18-byte entry of archiveRoot, append (name, flag) when the name is new, then qsort the 8-byte entries with CompareArchiveEntryByName and clear the scratch area. */ void *buildArchiveEntryList(void *archiveList, void *archiveRoot, int unused) {
    /* Build sorted unique archive entry list from archiveRoot into archiveList. */
    typedef struct ArchiveEntry {
        char pad0[0xC];
        char *name;
        unsigned char pad10[8];
    } ArchiveEntry;
    register int hasSpecialEntry = 1;
    register ArchiveEntry *entry;
    register int itemOffset;
    register int isUnique;
    register int innerIndex;
    register int outerOffset;
    register int outerIndex;
    volatile int *itemCount = (volatile int *)((char *)archiveList + 0x1C);
    (void)unused;
    *(void **)((char *)archiveList + 0x74) = archiveRoot;
    *(int *)((char *)archiveList + 0x14) = 0;
    *(char **)archiveList = ArchiveList_vtable;
    *(void **)((char *)archiveList + 0x18) = (char *)archiveList + 0x24;
    *(int *)((char *)archiveList + 0x20) = 10;
    *itemCount = 0;
    *((unsigned char *)archiveList + 0x284) = 0;
    outerIndex = 0;
    outerOffset = 0;
    while (outerIndex < *(int *)((char *)archiveRoot + 4)) {
        entry = (ArchiveEntry *)((char *)*(void **)archiveRoot + outerOffset);
        isUnique = 1;
        innerIndex = 0;
        itemOffset = 0;
        while (innerIndex < *itemCount) {
            if (((unsigned char *)entry)[0x14] == 0 ||
                stricmp(*(char **)(*(char **)((char *)archiveList + 0x18) + itemOffset),
                        entry->name) == 0)
                isUnique = 0;
            itemOffset += 8;
            innerIndex++;
        }
        if (isUnique) {
            int n = *itemCount;
            void * volatile *itemsField =
                (void * volatile *)((char *)archiveList + 0x18);
            void *items = *itemsField;
            void *slot;
            *itemCount = n + 1;
            slot = (char *)items + n * 8;
            *(char **)slot = entry->name;
            *((unsigned char *)slot + 4) = ((unsigned char *)entry)[0x15];
        }
        if (((unsigned char *)entry)[0x14] != 0 &&
            ((unsigned char *)entry)[0x15] != 0)
            *((unsigned char *)archiveList + 0x284) = hasSpecialEntry;
        outerOffset += 0x18;
        outerIndex++;
    }
    qsortWrapper(*(void **)((char *)archiveList + 0x18),
                *itemCount, 8, compareArchiveEntryByName);
    memset((char *)archiveList + 0x78, 0, 0x208);
    *(int *)((char *)archiveList + 0x280) = -1;
    return archiveList;
}
#pragma scheduling reset
#pragma use_lmw_stmw reset
/* Select the entry by name in this object's list, storing its index at +0x280 (or 0 if not found). */
void selectEntryByName(void *owner, char *entryName) {
    register s32 entryOffset;
    register s32 entryIndex;
    *(s32 *)((char *)owner + 0x280) = 0;
    if (entryName != 0) {
        entryIndex = 0;
        entryOffset = 0;
        while (entryIndex < *(s32 *)((char *)owner + 0x1C)) {
            if (stricmp(*(char **)((char *)*(s32 **)((char *)owner + 0x18) + entryOffset), entryName) == 0) {
                *(s32 *)((char *)owner + 0x280) = entryIndex;
            }
            entryOffset += 8;
            entryIndex++;
        }
    }
}

/* gEmptyString: shared zero buffer in .sdata, used as an empty C string fallback. */
#define gEmptyString lbl_8055BFD8

/* Return the name pointer of the indexed entry in the config's entry array, or the shared empty string when out of range */ s32 configGetEntryName(void *config, s32 index) {
    /* Return the first word (name pointer) of the indexed 8-byte entry in the
     * config's inline entry array, or the shared empty-string pointer if out of range. */
    extern s32 gEmptyString;
    if (index < *(s32 *)((char *)config + 0x1C)) {
        return *(s32 *)((char *)*(s32 **)((char *)config + 0x18) + index * 8);
    }
    return (s32)&gEmptyString;
}

/* Address of the field at +0xAA in record recordIndex of a 0x68-byte-stride array based at base. */ s32 getRecordThirdFieldAddress(s32 base, s32 recordIndex) {
    /* Address of the field at +0xAA in record recordIndex of a 0x68-byte-stride array based at base. */
    return base + recordIndex * 0x68 + 0xAA;
}

/* Address of the field at +0x78 in record recordIndex of a 0x68-byte-stride array based at base. */ s32 getRecordFieldAddress(s32 base, s32 recordIndex) {
    /* Address of the field at +0x78 in record recordIndex of a 0x68-byte-stride array based at base. */
    return base + recordIndex * 0x68 + 0x78;
}

/* Return a pointer (as s32) to the text field at offset 0xDC within the
 * index-th 0x68-byte record of the table based at base (work + 0x18). */
/* Address of the field at +0xDC in record recordIndex of a 0x68-byte-stride array based at base. */ s32 getRecordExtraFieldAddress(s32 base, s32 recordIndex) {
    return base + recordIndex * 0x68 + 0xDC;
}

/* updateWindowMenuSelection - set the active window-menu index from the menu object, hide window groups from its start index (+0x1C) up to its count (+0x20), show/hide group 10 per its flag byte (+0x284), then refresh the display (initWindowMenuNameRecords). */
void updateWindowMenuSelection(void *menu) {
    s32 index;
    setActiveWindowMenuIndex(*(s32 *)((char *)menu + 0x280));
    index = *(s32 *)((char *)menu + 0x1C);
    goto loop_test;
    do {
        hideActiveWindowGroup(index + 1);
        index++;
    loop_test:
        ;
    } while (index < *(s32 *)((char *)menu + 0x20));
    if (*(unsigned char *)((char *)menu + 0x284) == 0)
        hideActiveWindowGroup(10);
    else
        showActiveWindowGroup(10);
    initWindowMenuNameRecords(menu);
}

/* Tail-call thunk forwarding to initWindowMenuNameRecords with the object pointer still in r3. */ void initWindowMenuNameRecordsThunk(void) {
    /* Tail-call the menu/UI name-record initializer, forwarding the object
       pointer still held in r3. */
    initWindowMenuNameRecords();
}

/* Cache the selected entry (from getActiveWindowMenuIndex): store its index, copy up to 0x32 chars of its name into the local buffer at +0x64, and cache its value pointer at +0x98. */
/* Cache the active menu selection: store its index (+0x9C), copy its name (max 0x32 chars) to +0x64 and its value pointer to +0x98. */ void cacheSelectedMenuEntry(void *menu) {
    s32 entryIndex;
    void **entries;
    char character;
    char *src;
    s32 charsLeft;
    char *dst;

    entryIndex = getActiveWindowMenuIndex();
    *(s32 *)((char *)menu + 0x9C) = entryIndex;
    entries = *(void ***)((char *)menu + 0x18);
    dst = (char *)menu + 0x64;
    charsLeft = 0x32;
    src = *(char **)((char *)entries[entryIndex] + 0x10);
    goto copy;
decrement:
    charsLeft--;
    if (charsLeft > 0)
        goto copy;
    dst[-1] = 0;
    goto done;
copy:
    character = *src++;
    *dst++ = character;
    if ((signed char)character != 0)
        goto decrement;
done:
    entries = *(void ***)((char *)menu + 0x18);
    entryIndex = *(s32 *)((char *)menu + 0x9C);
    *(s32 *)((char *)menu + 0x98) = *(s32 *)entries[entryIndex];
}

#pragma push
#pragma scheduling on
#pragma opt_loop_invariants off
#pragma use_lmw_stmw off
#pragma opt_common_subs off
/* Build a sound-archive search result: set up its vtable, match array (capacity 10) and name pool, record every entry whose name equals searchName, then clear the current-selection fields. */ void *initSoundSearchResult(void *result, const char *searchName, void *entryTable) {
    extern char lbl_80343B70[];
    void constructDynoTexPool(void *, s32, s32);
    void addDynoTexEntry(void *, s32, s32);
    s32 getContestSlotTexturePath(s32);
    char *entry;
    s32 byteOffset, index;
    /* Build a sound-archive search result: set up its vtable, match array (capacity
     * 10) and name pool, record every entry whose name equals searchName, then
     * clear the current-selection fields. */
    *(s32 *)((char *)result + 0x14) = 0;
    *(void **)result = lbl_80343B70;
    *(void **)((char *)result + 0x18) = (char *)result + 0x24;
    *(s32 *)((char *)result + 0x20) = 10;
    *(s32 *)((char *)result + 0x1C) = 0;
    constructDynoTexPool((char *)result + 0x4C, 10, 0);
    index = 0;
    byteOffset = 0;
    while (index < *(s32 *)((char *)entryTable + 4)) {
        entry = *(char **)entryTable + byteOffset;
        if (stricmp(searchName, *(char **)(entry + 0xC)) == 0) {
            register s32 matchCount;
            register void **matches;
            matchCount = *(s32 *)((char *)result + 0x1C);
            matches = *(void ***)((char *)result + 0x18);
            *(s32 *)((char *)result + 0x1C) = matchCount + 1;
            matches[matchCount] = entry;
            addDynoTexEntry((char *)result + 0x4C, *(s32 *)entry, getContestSlotTexturePath(*(s32 *)entry));
        }
        byteOffset += 0x18;
        index++;
    }
    *(char *)((char *)result + 0x64) = 0;
    *(s32 *)((char *)result + 0x98) = -1;
    *(s32 *)((char *)result + 0x9C) = -1;
    return result;
}
#pragma pop
/* Find the sound-search match whose entry id equals entryId and store its index in the selection field (+0x9C); leave -1 when nothing matches. */ void selectSoundMatchById(void *searchResult, s32 entryId) {
    /* Find the entry whose id matches targetId and store its index at +0x9C, or -1 if not found. */
    s32 matchOffset;
    s32 matchIndex;
    *(s32 *)((char *)searchResult + 0x9C) = -1;
    matchIndex = 0;
    matchOffset = 0;
    while (matchIndex < *(s32 *)((char *)searchResult + 0x1C)) {
        if (entryId == **(s32 **)((char *)*(s32 **)((char *)searchResult + 0x18) + matchOffset))
            *(s32 *)((char *)searchResult + 0x9C) = matchIndex;
        matchOffset += 4;
        matchIndex++;
    }
}

/* Return the address of the embedded field at offset 0x64 of base. */
/* Returns the address of the embedded field at offset 0x64 of entryBase (config word 113). */ s32 configField64Offset(s32 entryBase) { return entryBase + 0x64; }

/* gEmptyString: shared zero buffer in .sdata, used as an empty C string fallback. */
#define gEmptyString lbl_8055BFD8

/* Return the s32 at offset 4 of the indexed entry in the config's entry array,
 * or a pointer to an empty string when the index is out of range. */
/* Return the string at +4 of the sound-search match entry `index`, or the shared empty string when out of range. */ s32 getMatchEntryString(void *searchResult, s32 index) {
    extern s32 gEmptyString;
    s32 **matches;
    if (index < *(s32 *)((char *)searchResult + 0x1C)) {
        matches = *(s32 ***)((char *)searchResult + 0x18);
        return *(s32 *)((char *)matches[index] + 4);
    }
    return (s32)&gEmptyString;
}

/* Return the value (first s32) of the indexed entry in the sound-search config's entry array, or -1 when the index is out of range. */ s32 getSoundMatchValue(void *soundConfig, s32 index) {
    /* Return the first s32 of the indexed entry in the config's entry array, or -1 when out of range. */
    s32 **entries;
    if (index < *(s32 *)((char *)soundConfig + 0x1C)) {
        entries = *(s32 ***)((char *)soundConfig + 0x18);
        return *(s32 *)entries[index];
    }
    return -1;
}

/* Return the address of the embedded field at offset 0x4C of base. */
/* Returns a pointer to the sound-search object's embedded sound archive (the +0x4C member torn down by destroySoundArchiveSelector). */ s32 getSoundArchivePtr(s32 searchResult) {
    return searchResult + 0x4C;
}

/* Return the address of the embedded field at offset 0x98 of base. */
/* Returns the address of the embedded field at offset 0x98 of entryBase (config word 108). */ s32 configField98Offset(s32 entryBase) {
    return entryBase + 0x98;
}

/* Refreshes per-entry UI state: notifies the handler for the selected entry (0x9C),
   marks active entries with flag 0x14 clear, and marks inactive slots beyond 0x1C. */
void updateWindowMenuGroups(void *windowMenu) {
    int offset;
    int index;
    setActiveWindowMenuIndex(*(int *)((char *)windowMenu + 0x9C));
    index = 0;
    offset = 0;
    while (index < *(int *)((char *)windowMenu + 0x20)) {
        if (index < *(int *)((char *)windowMenu + 0x1C)) {
            if (*(unsigned char *)((char *)*(int *)((char *)*(int **)((char *)windowMenu + 0x18) + offset) + 0x14) == 0) {
                disableActiveWindowGroup(index + 1);
            }
        } else {
            hideActiveWindowGroup(index + 1);
        }
        offset += 4;
        index++;
    }
}

/* Tail-call the selected-entry cache refresh, forwarding the sound-list object pointer unchanged. */
/* Tail-call wrapper forwarding the menu object to cacheSelectedMenuEntry. */ void cacheSelectedMenuEntryThunk(void *menu) {
    cacheSelectedMenuEntry(menu);
}

/* Return the third s32 field (+0x28) of the selector's currently selected 0xC-byte entry. */ s32 getSelectedEntryThirdValue(void *selector) {
    /* Return the third s32 field (+0x28) of the selector's currently selected 0xC-byte entry. */
    char *entry = (char *)selector + *(s32 *)((char *)selector + 0x10) * 0xC;
    return *(s32 *)(entry + 0x28);
}

/* Move the menu selector to the previous entry, wrapping to the last when at 0. */ void moveMenuSelectionBack(void *selector) {
    /* Move the selection to the previous entry, wrapping to the last when at 0. */
    s32 count = *(s32 *)((char *)selector + 0x14);
    s32 index = *(s32 *)((char *)selector + 0x10);
    *(s32 *)((char *)selector + 0x10) = (count + index - 1) % count;
}

/* Move the selection to the next entry, wrapping to the first when at the end */ void moveMenuSelectionForward(void *selector) {
    /* Move the selection to the next entry, wrapping to the first when at the end. */
    s32 index = *(s32 *)((char *)selector + 0x10);
    s32 count = *(s32 *)((char *)selector + 0x14);
    *(s32 *)((char *)selector + 0x10) = (index + 1) % count;
}

/* Read the two s32 fields (+0x20/+0x24) of the selector's selected entry, store both through the out pointers, and return the first */ s32 getSelectedEntryPair(void *selector, s32 *outFirst, s32 *outSecond) {
    /* Read two values (+0x20, +0x24) from the selector's currently selected
     * 0xC-byte entry, write them to the two outputs, and return the first. */
    char *entry = (char *)selector + *(s32 *)((char *)selector + 0x10) * 0xC;
    s32 value1 = *(s32 *)(entry + 0x20);
    s32 value2 = *(s32 *)(entry + 0x24);
    *outFirst = value1;
    *outSecond = value2;
    return value1;
}

/* Returns the first s32 of the currently selected 8-byte entry in a selector's
   item array (array pointer at +0x10, selected index at +0x11C). */
/* Returns the first s32 of the currently selected 8-byte entry in the selector's item array (+0x10, index at +0x11C). */ s32 getSelectedSelectorItemValue(void *selector) {
    return *(s32 *)(*(char **)((char *)selector + 0x10) + *(s32 *)((char *)selector + 0x11C) * 8);
}

/* Race-movie selector, the list selectPrevRaceMovie/selectNextRaceMovie step through: +0x10 is an
 * array of {id, name} pairs (+0x14 its count), +0x11C the current entry, +0x120 an
 * argument handed to the handler object at +0x124, and +0x128 a 0x20-byte buffer
 * holding the current entry's archive path "<name>/race.m2v". */
typedef struct RaceMovieSelector {
    char pad_00[0x10];
    s32 *items;    /* 0x10: {id, name} pairs, 8 bytes each */
    s32 count;     /* 0x14 */
    char pad_18[0x104];
    s32 index;     /* 0x11C: currently selected entry */
    s32 handlerArg; /* 0x120: first argument of the handler's select() */
    void *handler; /* 0x124: notified when the selection changes */
    char path[0x20]; /* 0x128: "<name>/race.m2v" */
} RaceMovieSelector;

#pragma cplusplus on
/* Move the race-movie selector to the previous entry (wrapping), notify the selection handler and rebuild the "<name>/race.m2v" path. */ extern "C" void selectPrevRaceMovie(RaceMovieSelector *selector) {
    #define sRacePathFormat lbl_80343E70 /* "%s/race.%s" */
    #define sM2vExtension   lbl_8055BFF8 /* "m2v" */
    #define sSnprintf       boundedSprintf
    class Base {
    public:
        char pad[0xC];
    };
    /* selection handler: vtable+0x30 = select(handlerArg, entryName) */
    class SelectionHandler : public Base {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void select(s32 handlerArg, s32 entryName);
    };
    s32 itemCount = selector->count;
    s32 newIndex = (itemCount + selector->index - 1) % itemCount;
    selector->index = newIndex;
    ((SelectionHandler *)selector->handler)->select(selector->handlerArg, selector->items[newIndex * 2 + 1]);
    sSnprintf(selector->path, 0x20, (const char *)&sRacePathFormat, selector->items[selector->index * 2 + 1], (const char *)&sM2vExtension);
}
#pragma cplusplus on
/* Move the race-movie selector to the next entry (wrapping), notify the selection handler and rebuild the "<name>/race.m2v" path. */ extern "C" void selectNextRaceMovie(RaceMovieSelector *selector) {
    #define sRacePathFormat lbl_80343E70 /* "%s/race.%s" */
    #define sM2vExtension   lbl_8055BFF8 /* "m2v" */
    #define sSnprintf       boundedSprintf
    class Base {
    public:
        char pad[0xC];
    };
    /* selection handler: vtable+0x30 = select(handlerArg, entryName) */
    class SelectionHandler : public Base {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void select(s32 handlerArg, s32 entryName);
    };
    s32 next = (selector->index + 1) % selector->count;
    selector->index = next;
    ((SelectionHandler *)selector->handler)->select(selector->handlerArg, selector->items[next * 2 + 1]);
    sSnprintf(selector->path, 0x20, (const char *)&sRacePathFormat, selector->items[selector->index * 2 + 1], (const char *)&sM2vExtension);
}
#pragma cplusplus off
void decrementSoundCount(void *sound) {
    /* Decrement the sound's counter at +0x10 in place, saturating at zero
       (max(value - 1, 0); its partner incrementDifficultyIndex increments it, capped at 2). */
    s32 decremented = *(s32 *)((char *)sound + 0x10) - 1;
    *(s32 *)((char *)sound + 0x10) = decremented & ((-decremented & ~decremented) >> 31);
}

/* Increment the difficulty index at +0x10 in place, saturating at 2 (min(value + 1, 2)) */ void incrementDifficultyIndex(void *obj) {
    /* Increment the counter at +0x10 in place, saturating at 2 (min(value + 1, 2)). */
    register s32 capped = 2;
    register s32 incremented = *(s32 *)((char *)obj + 0x10) + 1;
    if (incremented <= 2) capped = incremented;
    *(s32 *)((char *)obj + 0x10) = capped;
}

/* Return the difficulty name string from the difficulty table selected by the index at +0x10. */ s32 getDifficultyName(void *obj) {
    /* Return the difficulty-name string from lbl_802FA4B0 selected by the index at +0x10. */
    return *(s32 *)((char *)lbl_802FA4B0 + (*(s32 *)((char *)obj + 0x10) << 3) + 4);
}

#pragma cplusplus on
#pragma scheduling invalid_target
/* Refresh a contest value table: ask the contest source object (+0x4C) through vtable slot 12 for the active entry's (event id, contest index), look that entry up and point the value table's rows at it. */ extern "C" void refreshContestValueTable(void *valueTable) {
    class Base {
    public:
        char pad[0xC];
    };
    class Dummy : public Base {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12(s32 *, s32 *);
    };
    s32 eventId;
    s32 contestIndex;
    void *contestSource = *(void **)((char *)valueTable + 0x4C);

    /* Query the child object for two ids via vtable slot 12, then apply the looked-up value to this object. */
    ((Dummy *)contestSource)->v12(&eventId, &contestIndex);
    selectRecordSetAndBuildValueTable(valueTable, *(s32 *)getEventContestEntry(eventId, contestIndex));
}
#pragma scheduling on
#pragma cplusplus off

extern char sFriendlyNameKey[];
#pragma cplusplus on
/* Cache the currently selected contest: ask the selector at +0x30 for its
 * (event, contest) selection, keep the record's id at +0x34 and copy the
 * record's "friendly_name" parameter into the 100-byte name buffer at +0x38,
 * truncating it to fit. With no selector the id becomes -1 and the name is
 * cleared. */
extern "C" void refreshSelectedContest(void *self) {
    class Base {
    public:
        char pad[0xC];
    };
    /* contest selector: vtable+0x38 = getSelection(&eventId, &contestIndex) */
    class Selector : public Base {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void getSelection(s32 *eventId, s32 *contestIndex);
    };
    /* contest record's parameter block: vtable+0x14 = get(name) -> string value */
    class Params {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual char *get(const char *name);
    };
    s32 contestIndex, eventId;
    unsigned char *src;
    unsigned char c;
    s32 remaining;
    unsigned char *dst;
    void *selector = *(void **)((char *)self + 0x30);
    if (selector != 0) {
        ((Selector *)selector)->getSelection(&eventId, &contestIndex);
        void *contest = (void *)getEventContestEntry(eventId, contestIndex);
        *(s32 *)((char *)self + 0x34) = *(s32 *)contest;
        Params *params = *(Params **)((char *)contest + 0x20);
        src = (unsigned char *)params->get(sFriendlyNameKey);
        remaining = 0x64;
        dst = (unsigned char *)self + 0x38;
        goto copy;
    check_remaining:
        remaining--;
        if (remaining > 0)
            goto copy;
        dst[-1] = 0;
        return;
    copy:
        c = *src++;
        *dst++ = c;
        if ((signed char)c != 0)
            goto check_remaining;
        return;
    }
    *(s32 *)((char *)self + 0x34) = -1;
    *(char *)((char *)self + 0x38) = 0;
}
#pragma cplusplus on
/* Virtual method (reached through the thunk at refreshSelectedContestAltThunk, which shifts `this` by -0x18).
 * Asks the contest selector held at +0x30 for the current (event, contest) selection, looks
 * that contest record up with getEventContestEntry, keeps the record's id at +0x34 and copies the
 * record's parameter block (record+0x20) "friendly_name" string (sFriendlyNameKey) into the
 * 100-byte name buffer at +0x38, truncating it to fit. With no selector (+0x30 == 0) the id
 * becomes -1 and the name is cleared. */
extern "C" void refreshSelectedContestAlt(void *self) {
    class Base {
    public:
        char pad[0xC];
    };
    /* contest selector: vtable+0x38 = getSelection(&eventId, &contestIndex) */
    class Selector : public Base {
    public:
        virtual void pad0();
        virtual void pad1();
        virtual void pad2();
        virtual void pad3();
        virtual void pad4();
        virtual void pad5();
        virtual void pad6();
        virtual void pad7();
        virtual void pad8();
        virtual void pad9();
        virtual void pad10();
        virtual void pad11();
        virtual void getSelection(s32 *eventId, s32 *contestIndex);
    };
    /* contest record's parameter block: vtable+0x14 = get(name) -> string value */
    class Params {
    public:
        virtual void pad0();
        virtual void pad1();
        virtual void pad2();
        virtual char *get(const char *name);
    };
    s32 contestIndex, eventId;
    unsigned char *src;
    unsigned char c;
    s32 remaining;
    unsigned char *dst;
    void *selector = *(void **)((char *)self + 0x30);
    if (selector != 0) {
        ((Selector *)selector)->getSelection(&eventId, &contestIndex);
        void *contest = (void *)getEventContestEntry(eventId, contestIndex);
        *(s32 *)((char *)self + 0x34) = *(s32 *)contest;
        Params *params = *(Params **)((char *)contest + 0x20);
        src = (unsigned char *)params->get(sFriendlyNameKey); /* "friendly_name" */
        remaining = 0x64;
        dst = (unsigned char *)self + 0x38;
        goto copy;
    check_remaining:
        remaining--;
        if (remaining > 0)
            goto copy;
        dst[-1] = 0;
        return;
    copy:
        c = *src++;
        *dst++ = c;
        if ((signed char)c != 0)
            goto check_remaining;
        return;
    }
    *(s32 *)((char *)self + 0x34) = -1;
    *(char *)((char *)self + 0x38) = 0;
}
#pragma scheduling on
#pragma cplusplus off
extern void *soundEntryTable;
static inline int find_sound_entry(int id) {
    int i;
    int count = *(int *)((char *)soundEntryTable + 4);
    for (i = 0; i < count; i++) {
        if (*(int *)(*(char **)soundEntryTable + i * 0x18) == id) return i;
    }
    return -1;
}
