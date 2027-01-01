// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
struct Words5_80260E04 { s32 w[5]; };
extern float lbl_80563B88;
extern void hideActiveWindowGroup(s32);
extern s32 fn_8025C204(s32);
extern void showActiveWindowGroup(s32);
extern void updateUiAnimationClock(s32);
extern void uiAnimeScriptGetSetValue(void);
extern u8 sChallengeSelectActive;
extern u8 lbl_8055F3EA;
extern u8 lbl_8055F3EB;
extern void resetHighlightColor(s32 *);
extern float getActiveTimeSeconds(void);
extern float lbl_8055C404, lbl_8055C408, lbl_8055C40C, lbl_8055C410, lbl_8055C414;
extern u8 lbl_8055F3FC, lbl_8055F404, lbl_8055F40C, lbl_8055F414, lbl_8055F41C;
extern float lbl_8055F3F8, lbl_8055F400, lbl_8055F408, lbl_8055F410, lbl_8055F418;
extern float lbl_80563BB0, lbl_80563BB4, lbl_80563BB8;
extern float lbl_80563BBC, lbl_80563BC0, lbl_80563BC4;
#pragma push
#pragma small_data on
extern u8 *selectorWindowState;
#pragma pop
extern u8 sEmptyLabel;
extern u8 dbgEmptyLabel;
extern s32 sBottomBarArtNames[];
extern u8 sEmptyItemLabel;
#pragma push
#pragma small_data off
extern u8 lbl_80345EA0[];
extern u8 lbl_80345E28[];
#pragma pop
extern u8 sChallengeSelectSoundStarted;
/* When the challenge-select screen is active, start its sound handle once (play flag on, loop and fade cleared). */ s32 startChallengeSelectSound(void) {
    void *soundHandle;
    /* On the challenge-select screen, start its sound handle playing once: set the play flag, clear loop and fade-out. */
    if ((s32)sChallengeSelectActive != 0 && (s32)sChallengeSelectSoundStarted == 0) {
        soundHandle = *(void **)(selectorWindowState + 0x14);
        *(u8 *)((u8 *)soundHandle + 0x49) = 1;
        *(u8 *)((u8 *)soundHandle + 0x4B) = 0;
        *(u8 *)((u8 *)soundHandle + 0x4A) = 0;
        sChallengeSelectSoundStarted = 1;
    }
    return 0;
}

extern void setRecordEntryCount(s32);
extern void *getEveRecord(s32);
extern void *constructChassisList(s32);
extern s32 fn_8024DAE0(s32,s32,s32,void*,s32);
extern void Abend_Panic(void *, ...);
extern s32 lbl_8055C400;
#pragma push
#pragma small_data off
extern u8 lbl_80345B40[];
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Choose a vehicle for a challenge: find the record's vehicle_map, wrap its default chassis in a one-entry chassis list, open the selection dialog and return its result. */ extern "C" s32 chooseChallengeVehicle(s32 resultOut, s32 dialogValue, s32 recordId, s32 selector) {
    /* If a global state flag is set, returns success early. Otherwise looks up an
     * object by arg2, queries it for a resource/value (logging errors via
     * Abend_Panic on failure), wraps a valid value in a temporary handle, passes
     * it to fn_8024DAE0, then deletes the handle and returns the result. */
    struct Inner3 {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual s32 vfunc_18(const void*, s32);
    };

    struct Inner2 {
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
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual Inner3* vfunc_5c(const void*);
    };

    struct Obj {
        u8 pad[0x80];
        Inner2* inner;
    };

    struct Handle {
        virtual ~Handle();
        virtual void vfunc_0c(s32, s32, s32);
    };

    const char* base = (const char*)lbl_80345B40;
    if (lbl_8055C400 >= 0) {
        return 1;
    }

    setRecordEntryCount(1);
    Obj* obj = (Obj*)getEveRecord(recordId);
    s32 defaultChassis = 0;
    s32 check;
    if (obj != 0 && obj->inner != 0 && (check = (s32)obj->inner->vfunc_5c(base + 0x90), ((u32)(-check | check) >> 31) != 0)) {
        defaultChassis = obj->inner->vfunc_5c(base + 0x90)->vfunc_18(base + 0xa0, 0);
    } else {
        Abend_Panic((void*)(base + 0xb0));
    }

    Handle* handle = 0;
    if (defaultChassis != 0) {
        handle = (Handle*)constructChassisList(1);
        handle->vfunc_0c(defaultChassis, 1, 0);
    } else {
        Abend_Panic((void*)(base + 0x104));
    }

    s32 result = fn_8024DAE0(resultOut, dialogValue, 0, handle, selector);
    delete handle;
    return result;
}

extern "C" void *getCarDef(int);
extern "C" void *getVehicleByIndex(int);
extern "C" void *getContestSlotEntry(void);
extern void *lbl_8055F3E4;
extern u8 lbl_8055F3E8;
extern "C" void *getVehicleByNumber(void *);
extern "C" void isUnlockableWithinLimits(void *);
extern "C" void applyDriverSelection(s32, s32, s32, s32);
extern "C" s32 getCurrentIdentSlot(void);
extern "C" void *getIdentSlotName(s32);
extern "C" void setIdentSlotName(const char *, s32);
extern "C" s32 getInputNibble(void);
extern "C" void initLeagueEntry(s32, s32);
extern "C" void *getEventContestEntry(s32, s32);
extern "C" void MSingle_DoEventFromArgs(void *);
extern "C" void resetPlayerDriver(s32);
extern "C" void clearAchievementBlocksThunk(void);
extern "C" void *getPlayerSecondaryListSlot(s32);
extern "C" void *operatorNew(s32, void *);
extern "C" void *ArtSetGet(void *);
extern "C" void *loadFontTexture(void *);
extern "C" void *createSoundObject(void *, s32);
extern "C" s32 nandDeviceIsPresent(void);
extern "C" void saveGameNow(void);
extern "C" void *memset(void *, int, unsigned int);
#pragma cplusplus reset
void fn_8026003C(void) {
s32 temp;
#define VC0(o,s) (((s32(*)(void*))(*(void***)(o))[(s)/4])(o))
#define VC1(o,s,a) (((s32(*)(void*,s32))(*(void***)(o))[(s)/4])(o,a))
    char *sel;
    char *strBase = (char *)&lbl_80345B40;
    s32 firstVal, queryId, parameter, localC, local8, found, idx, i, j, wasReady, ok;
    void *obj, *item, *value;
    u8 *groupList;
    s32 groupIndex, itemIndex, count, max;
    firstVal = *(s32 *)((char *)getCarDef(0) + 4);
    localC = *(s32 *)((char *)getVehicleByIndex(*(s32 *)((char *)getCarDef(0) + 0x4C)) + 4);
    local8 = *(s32 *)((char *)getCarDef(0) + 0x50);
    #pragma push
    #pragma cplusplus on
    {
        struct Manager {
            virtual void slot08();
            virtual void slot0C();
            virtual void slot10();
            virtual void slot14();
            virtual void slot18();
            virtual void slot1C();
            virtual s32 selectedItem();
        };
        s32 n0 = *(s32 *)selectorWindowState;
        Manager *mgr = *(Manager **)((char *)selectorWindowState + (n0 << 2) + 0x60);
        found = mgr->selectedItem();
    }
    #pragma pop
    obj = getContestSlotEntry();
    temp = *(s32 *)((char *)obj + 4);
    queryId = temp;
    parameter = *(s32 *)(selectorWindowState + 0x10);
    if (chooseChallengeVehicle((s32)&localC, (s32)&local8, queryId, parameter) == 0) return;
    {
        void *d = getVehicleByNumber((void *)localC);
        if ((*(u32 *)((char *)d + 0xA0) & 0x2) == 0) isUnlockableWithinLimits((char *)d + 0x2C);
    }
    #pragma cplusplus on
    {
        u8 *list = (u8 *)selectorWindowState;
        u8 *p = list;
        u8 *current;
        struct Widget { virtual ~Widget(); };
        Widget *g;
        for (i = 0; i < *(s32 *)(list + 8); i++, p += 4) {
            if (VC0(*(void **)(p + 0x60), 0x48) == 0) {
                wasReady = 0;
                goto closeWidgets;
            }
        }
        wasReady = 1;
closeWidgets:
        current = (u8 *)selectorWindowState;
        g = *(Widget **)(current + 0x14);
        if (g != 0) {
            delete g;
            *(void **)(current + 0x14) = 0;
        }
        sChallengeSelectSoundStarted = 0;
        for (i = 0; i < *(s32 *)(current + 8); i++) {
            obj = (*(void ***)(current + 0x18))[i];
            if (obj) VC1(obj, 0x08, 1);
        }
        for (i = 0; i < *(s32 *)(current + 0xC); i++) {
            obj = (*(void ***)(current + 0x3C))[i];
            if (obj) VC1(obj, 0x08, 1);
        }
    }
    #pragma cplusplus reset
    applyDriverSelection(0, firstVal, localC, local8);
    setIdentSlotName((const char *)getIdentSlotName(getCurrentIdentSlot()), 0);
    initLeagueEntry(getInputNibble(), 0);
    {
        char buf[0xB0];
        s32 st[4];
        memset(buf, 0, 0xB0);
        st[0] = queryId;
        st[1] = -1;
        {
            void *q = getEveRecord(queryId);
            idx = *(s32 *)((char *)q + 0x70);
            while (idx-- > 0) {
                void *r = getEventContestEntry(queryId, idx);
                if (found == *(s32 *)r) st[1] = idx;
            }
        }
        st[2] = parameter;
        *(void **)&st[3] = buf;
        MSingle_DoEventFromArgs(st);
    }
    resetPlayerDriver(0);
    clearAchievementBlocksThunk();
    lbl_8055F3E4 = getPlayerSecondaryListSlot(parameter);
    sel = (char *)selectorWindowState;
    *(s32 *)(sel + 8) = 0;
    *(s32 *)(sel + 0xC) = VC0(lbl_8055F3E4, 0x0C);
    memset((void *)(sel + 0x60), 0, 0x18);
    memset((void *)(sel + 0x54), 0, 0xC);
    *(s32 *)(sel + 0x1C) = 0;
    *(s32 *)(sel + 0x40) = 0;
    groupList = (u8 *)sel;
    groupIndex = 0;
    goto outerCheck;
outerBody:
    *(void **)(groupList + 0x54) = (void *)VC1(lbl_8055F3E4, 0x10, groupIndex);
    obj = operatorNew(0x2C, strBase + 0x144);
    if (obj) {
        item = (void *)VC1(lbl_8055F3E4, 0x10, groupIndex);
        *(s32 *)((char *)obj + 0x14) = 0;
        *(void **)obj = (void *)&lbl_80345E28;
        *(s32 *)((char *)obj + 0x20) = groupIndex;
        *(void **)((char *)obj + 0x18) = item;
        *(u8 *)((char *)obj + 0x1C) = 0;
        *(u8 *)((char *)obj + 0x1D) = 1;
        *(u8 *)((char *)obj + 0x1E) = 0;
        *(u8 *)((char *)obj + 0x1F) = 0;
        *(void **)((char *)obj + 0x24) = ArtSetGet(strBase + 0x150);
        *(void **)((char *)obj + 0x28) = loadFontTexture(strBase + 0x15C);
    }
    count = *(s32 *)(sel + 0x40);
    {
        void **widgets = *(void ***)(sel + 0x3C);
        *(s32 *)(sel + 0x40) = count + 1;
        widgets[count] = obj;
    }
    itemIndex = 0;
    goto innerCheck;
innerBody:
    item = (void *)VC1(*(void **)(groupList + 0x54), 0x1C, itemIndex);
    count = *(s32 *)(sel + 8);
    *(s32 *)(sel + 0x60 + count * 4) = (s32)item;
    {
        void *w = operatorNew(0x28, strBase + 0x168);
        void **widgets;
        if (w) {
            void *group = (void *)VC1(lbl_8055F3E4, 0x10, groupIndex);
            item = (void *)VC1(group, 0x1C, itemIndex);
            *(s32 *)((char *)w + 0x14) = 0;
            *(void **)w = (void *)&lbl_80345EA0;
            *(void **)((char *)w + 0x18) = item;
            *(u8 *)((char *)w + 0x1E) = 0;
            *(u8 *)((char *)w + 0x1C) = 0;
            *(u8 *)((char *)w + 0x1D) = 1;
            *(void **)((char *)w + 0x20) = ArtSetGet(strBase + 0x150);
            *(void **)((char *)w + 0x24) = loadFontTexture(strBase + 0x15C);
        }
        count = *(s32 *)(sel + 0x1C);
        widgets = *(void ***)(sel + 0x18);
        *(s32 *)(sel + 0x1C) = count + 1;
        widgets[count] = w;
    }
    *(s32 *)(sel + 8) = *(s32 *)(sel + 8) + 1;
    itemIndex++;
innerCheck:
    count = VC0(*(void **)(groupList + 0x54), 0x18);
    max = 6;
    if (count < 6) max = count;
    if (itemIndex < max) goto innerBody;
    groupList += 4;
    groupIndex++;
outerCheck:
    count = VC0(lbl_8055F3E4, 0x0C);
    max = 3;
    if (count < 3) max = count;
    if (groupIndex < max) goto outerBody;

    value = createSoundObject(strBase + 0x178, 0);
    *(void **)(sel + 0x14) = value;
    if (value) {
        float targetValue = lbl_80563B88;
        if (targetValue != *(float *)((char *)value + 8)) {
            *(u8 *)((char *)value + 0x4D) = 1;
            *(float *)((char *)value + 8) = targetValue;
        }
    } else Abend_Panic(strBase + 0x188);
    i = 0; j = 0;
    while (i < *(s32 *)(selectorWindowState + 8)) {
        if (lbl_8055F3EB == 0) {
            VC0(*(void **)(*(s32 *)(selectorWindowState + 0x18) + j), 0x60);
            VC0(*(void **)(*(s32 *)(selectorWindowState + 0x18) + j), 0x6C);
        } else if (i == *(s32 *)(selectorWindowState + 0)) {
            VC0(*(void **)(*(s32 *)(selectorWindowState + 0x18) + j), 0x68);
        } else if (i == *(s32 *)(selectorWindowState + 4) * 2 || i == *(s32 *)(selectorWindowState + 4) * 2 + 1) {
            VC0(*(void **)(*(s32 *)(selectorWindowState + 0x18) + j), 0x64);
            VC0(*(void **)(*(s32 *)(selectorWindowState + 0x18) + j), 0x6C);
        } else {
            VC0(*(void **)(*(s32 *)(selectorWindowState + 0x18) + j), 0x6C);
        }
        j += 4; i++;
    }
    i = 0; j = 0;
    while (i < *(s32 *)(selectorWindowState + 0xC)) {
        if (lbl_8055F3EB == 0) {
            if (i == *(s32 *)(selectorWindowState + 4)) {
                VC0(*(void **)(*(s32 *)(selectorWindowState + 0x3C) + j), 0x68);
            } else {
                VC0(*(void **)(*(s32 *)(selectorWindowState + 0x3C) + j), 0x64);
                VC0(*(void **)(*(s32 *)(selectorWindowState + 0x3C) + j), 0x6C);
            }
        } else if (i == *(s32 *)(selectorWindowState + 4)) {
            VC0(*(void **)(*(s32 *)(selectorWindowState + 0x3C) + j), 0x68);
            VC0(*(void **)(*(s32 *)(selectorWindowState + 0x3C) + *(s32 *)(selectorWindowState + 4) * 4), 0x70);
        } else {
            VC0(*(void **)(*(s32 *)(selectorWindowState + 0x3C) + j), 0x60);
            VC0(*(void **)(*(s32 *)(selectorWindowState + 0x3C) + j), 0x6C);
        }
        j += 4; i++;
    }
    {
        u8 *list = selectorWindowState;
        u8 *p = list;
        for (i = 0; i < *(s32 *)(list + 8); p += 4, i++) {
            if (VC0(*(void **)(p + 0x60), 0x48) == 0) {
                ok = 0;
                goto checkRefresh;
            }
        }
        ok = 1;
    }
checkRefresh:
    if (nandDeviceIsPresent() != 0) saveGameNow();
    if (wasReady == 0 && ok != 0) lbl_8055F3E8 = 1;
}
void setSelectorGroupDimFlag(void *widget) {
    /* Set this selector widget's group-dim flag at +0x1D. */
    *(u8 *)((u8 *)widget + 0x1D) = 1;
}

/* Open this selector row's group: set the expanded flag at +0x1E. */ void setSelectorGroupExpanded(void *row) {
    /* Open this selector row's group: set the expanded flag at +0x1E (see SelectorGroupRow.expanded). */
    *(u8 *)((u8 *)row + 0x1E) = 1;
}

void clearSelectorRowFlags(void *row) {
    /* Clear this selector row's expanded (+0x1E) and on-cursor (+0x1C) flags. */
    *(u8 *)((u8 *)row + 0x1E) = 0;
    *(u8 *)((u8 *)row + 0x1C) = 0;
}

/* Clear the dim flag at +0x1D of a selector widget. */
void clearSelectorGroupDimFlag(void *widget) {
    *(u8 *)((u8 *)widget + 0x1D) = 0;
}

/* If the selector row's on_cursor flag (+0x1C) is clear, set it along with pad_0x1F. */ void trySetRowCursorAndPadFlag(void *row) {
    /* If this object's active flag at +0x1C is clear, set it along with flag +0x1F. */
    if (*(u8 *)((u8 *)row + 0x1C) == 0) {
        *(u8 *)((u8 *)row + 0x1C) = 1;
        *(u8 *)((u8 *)row + 0x1F) = 1;
    }
}

/* Clear the dim flag at +0x1D of a selector widget. */ void clearSelectorItemDimFlag(void *widget) {
    /* Draw this selector row normally: clear the dim flag at +0x1D (see SelectorGroupRow.dim). */
    *(u8 *)((u8 *)widget + 0x1D) = 0;
}

/* If this object's active flag at +0x1C is clear, set flag +0x1E and mark it active. */ void tryActivateObject(void *self) {
    /* If this object's active flag at +0x1C is clear, set flag +0x1E and mark it active. */
    if (*(u8 *)((u8 *)self + 0x1C) == 0) {
        *(u8 *)((u8 *)self + 0x1E) = 1;
        *(u8 *)((u8 *)self + 0x1C) = 1;
    }
}

void clearSelectorRowCursorFlag(void *row) {
    /* Clear the selector row's on-cursor flag at +0x1C (SelectorGroupRow.on_cursor). */
    *(u8 *)((u8 *)row + 0x1C) = 0;
}

/* Set this selector widget's group-dim flag at +0x1D. */ void setSelectorItemDimFlag(void *widget) {
    /* Set this selector item widget's dim flag at +0x1D. */
    *(u8 *)((u8 *)widget + 0x1D) = 1;
}

/* --- one group row of the challenge-difficulty selector ------------------ */
/* 0x2C bytes, allocated by safeDeleteObject13 with the vtable named below: the item
   rows (SelectorItem, below) have the same shape without the group number at
   0x20.  Slot 0x8 of both vtables is the row's destructor, which the screen
   loop's cleanup calls as destroy(1). */
typedef struct {
    void *vtable;      /* 0x00 the vtable above */
    s32   base[4];     /* 0x04 widget base class */
    s32   unused_0x14; /* 0x14 kept zero */
    void *data;        /* 0x18 the data node this row shows */
    u8    on_cursor;   /* 0x1C the cursor is on this row */
    u8    dim;         /* 0x1D draw this row dimmed */
    u8    expanded;    /* 0x1E this row's group is open */
    u8    pad_0x1F;    /* 0x1F */
    s32   group;       /* 0x20 which group of the data source this row shows */
    void *art;         /* 0x24 gArt resource, from ArtSetGet */
    void *font;        /* 0x28 gText font block, from loadFontTexture */
} SelectorGroupRow;
#define SELECTOR_GROUP_VTABLE lbl_80345E28

#pragma push
#pragma small_data off
/* SelectorGroupRow_deletingDestructor - deleting destructor of one challenge-selector group row (slot 0x8 of SELECTOR_GROUP_VTABLE, called as destroy(1) by the screen loop's cleanup): drop the two resources the row was built with (the gArt animation set and the gText font block), then free the row itself when deleteFlag is set. */
void *SelectorGroupRow_deletingDestructor(SelectorGroupRow *row, s32 deleteFlag) {
    if (row != 0) {
        row->vtable = &SELECTOR_GROUP_VTABLE;
        /* releaseArtSet only reads its first argument; the vtable is what the
         * store above leaves in the second register. */
        releaseArtSet((s32)row->art, (s32 *)&SELECTOR_GROUP_VTABLE);
        row->art = 0;
        releaseFontBlock((s32)row->font);
        row->font = 0;
        if (deleteFlag > 0) fn_80128668(row);
    }
    return row;
}
#pragma pop
extern s32 fn_80128668(void);
extern s32 releaseFontBlock(s32);
extern s32 releaseArtSet(s32, s32 *);
/* --- one item row of the challenge-difficulty selector ------------------- */
/* 0x28 bytes, allocated by Selector_buildWidgetLists with the vtable named below; the group
   rows (SelectorGroupRow, above) have the same shape plus their group number
   at 0x20.  Slot 0x8 of both vtables is the destructor SelectorGroupRow_deletingDestructor/SelectorItem_deletingDestructor,
   which the screen's cleanup loop calls as destroy(1). */
typedef struct {
    void *vtable;      /* 0x00 the vtable above */
    s32   base[4];     /* 0x04 widget base class */
    s32   unused_0x14; /* 0x14 kept zero */
    void *data;        /* 0x18 the data node this row shows */
    u8    on_cursor;   /* 0x1C the cursor is on this row */
    u8    dim;         /* 0x1D draw this row dimmed */
    u8    expanded;    /* 0x1E this row's group is open */
    u8    pad_0x1F;    /* 0x1F */
    void *art;         /* 0x20 gArt resource, from ArtSetGet */
    void *font;        /* 0x24 gText font block, from loadFontTexture */
} SelectorItem;
#define SELECTOR_ITEM_VTABLE lbl_80345EA0
#pragma push
#pragma small_data off
/* SelectorItem_deletingDestructor - deleting destructor of one challenge-selector item row (slot 0x8 of SELECTOR_ITEM_VTABLE, called as destroy(1) by the screen loop's cleanup): drop the two resources the row was built with (the gArt animation set and the gText font block), then free the row itself when deleteFlag is set. */
void *SelectorItem_deletingDestructor(SelectorItem *item, s32 deleteFlag) {
    if (item != 0) {
        item->vtable = &SELECTOR_ITEM_VTABLE;
        /* releaseArtSet only reads its first argument; the vtable is what the
         * store above leaves in the second register. */
        releaseArtSet((s32)item->art, (s32 *)&SELECTOR_ITEM_VTABLE);
        item->art = 0;
        releaseFontBlock((s32)item->font);
        item->font = 0;
        /* fn_80128668 has an unprototyped declaration in the shared headers, so it
         * is called through this cast (the free-the-row step). */
        if (deleteFlag > 0) ((void (*)(void *))fn_80128668)(item);
    }
    return item;
}
extern void *lbl_8055F3E4;
extern u8 lbl_8055F3E8;
extern s32 lbl_802FA6C0[];
extern u8 sTimedUiGroupMenuEntry[];
extern s32 getGameMode(void);
extern void unloadModeResources(void);
extern void loadModeResourcesThunk(s32);
extern void *getPlayerSecondaryListSlot(s32);
extern void fn_8026003C(void);
extern s32 runDescriptorUiFlow(s32 *, s32, s32, s32);
extern s32 getBottomBarArtName(s32 *);
extern s32 getTopBarArtName(s32 *);
extern s32 getWordArrayAddress(s32 *, s32);
extern s32 getBufferWordAddress(s32 *, s32);
extern void setDbgMenuObjectItem(void *, s32, s32);
extern void initDbgValueMenuItem(void *, s32, s32, s32);
extern void setDbgMenuCallbackItem(void *, s32);
extern void addDebugMenuItemCallback(void *, s32);
extern void storeS32Value(s32 *, s32);
extern void fn_80261AF0(s32 *, s32);
extern void Selector_buildWidgetLists(s32 *);
extern void initInlineBufferList3(void *);
extern void initInlineItemList6(void *);
extern void initSelectorKeyBindingRow(void *, s32, s32, s32);
extern void copyFiveWordBlock(s32 *, s32 *);
extern void selectorHideAllWindowGroups(void);
extern void selectChallengeOption(s32);
extern s32 selectorMoveCursorUp(void);
extern s32 selectorMoveCursorDown(void);
extern s32 selectorOpenGroup(void *);
extern s32 selectorOpenItemDetails(void);
extern s32 selectorCloseGroup(void);
#pragma push
#pragma small_data on
#pragma pop
#pragma push
#pragma small_data off
#pragma pop
extern s32 table[];
#pragma push
#pragma small_data on
#pragma pop
#pragma push
#pragma small_data off
#pragma pop
#pragma cplusplus on
extern "C" s32 safeDeleteObject13(s32, s32);
#pragma push
extern "C" void fn_80260954(s32 arg0) {
    struct Dummy { virtual void destroy(s32); };
          typedef struct {
              s32 word[5];
          } Obj20;
          typedef struct {
              s32 bufA[9];
              s32 header[6];
              s32 bufB[15];
              Obj20 objects[19];
          } Frame;
      
          s32 *table;
          s32 initialMode;
          u8 *stringBase = (u8 *)&lbl_80345B40;
          Frame frame;
          register s32 *header;
          s32 sp8;
          s32 args[5];
          s32 currentMode;
          s32 i;
          s32 offset;
          void *object;
          s32 value;
          s32 result;
          
          
        initialMode = getGameMode();
          if (initialMode != 0x130) {
              if (initialMode != 0x134) {
                  unloadModeResources();
              }
              loadModeResourcesThunk(0x130);
          }
          lbl_8055F3E4 = getPlayerSecondaryListSlot(arg0);
          header = frame.header;
          initInlineItemList6(frame.bufA);
          initInlineBufferList3(frame.bufB);
          *(void **)&selectorWindowState = &header[0];
          header[1] = 0;
          header[4] = arg0;
          header[0] = 0;
          header[5] = 0;
          Selector_buildWidgetLists(header);
          table = lbl_802FA6C0;
      
      do {
          ((void (*)(void))fn_8026003C)();
          if (lbl_8055F3E8 != 0) {
              fn_80261AF0(frame.header, frame.header[4] + 1);
              lbl_8055F3E8 = 0;
              if (frame.header[4] == 0) {
                  lbl_8055F3EB = 0;
                  result = -1;
                  goto loop_end;
              }
          }
      
          storeS32Value(&sp8, frame.header[4]);
          addDebugMenuItemCallback(&frame.objects[0], (s32)selectorHideAllWindowGroups);
          setDbgMenuCallbackItem(&frame.objects[1], (s32)selectChallengeOption);
      
          value = *(s32 *)(u32)getBufferWordAddress(frame.bufB, 0);
           setDbgMenuObjectItem(&frame.objects[2], (s32)(stringBase + 0x1B8), value);
          value = *(s32 *)(u32)getBufferWordAddress(frame.bufB, 1);
           setDbgMenuObjectItem(&frame.objects[3], (s32)(stringBase + 0x1C8), value);
          value = *(s32 *)(u32)getBufferWordAddress(frame.bufB, 2);
           setDbgMenuObjectItem(&frame.objects[4], (s32)(stringBase + 0x1D8), value);
          value = *(s32 *)(u32)getWordArrayAddress(frame.bufA, 0);
           setDbgMenuObjectItem(&frame.objects[5], (s32)(stringBase + 0x1E8), value);
          value = *(s32 *)(u32)getWordArrayAddress(frame.bufA, 1);
           setDbgMenuObjectItem(&frame.objects[6], (s32)(stringBase + 0x1F8), value);
          value = *(s32 *)getWordArrayAddress(frame.bufA, 2);
           setDbgMenuObjectItem(&frame.objects[7], (s32)(stringBase + 0x208), value);
          value = *(s32 *)(u32)getWordArrayAddress(frame.bufA, 3);
           setDbgMenuObjectItem(&frame.objects[8], (s32)(stringBase + 0x218), value);
          value = *(s32 *)(u32)getWordArrayAddress(frame.bufA, 4);
           setDbgMenuObjectItem(&frame.objects[9], (s32)(stringBase + 0x228), value);
          value = *(s32 *)(u32)getWordArrayAddress(frame.bufA, 5);
           setDbgMenuObjectItem(&frame.objects[10], (s32)(stringBase + 0x238), value);
          initDbgValueMenuItem(&frame.objects[11], (s32)(stringBase + 0x248),
                      getTopBarArtName(&sp8), 0);
          initDbgValueMenuItem(&frame.objects[12], (s32)(stringBase + 0x258),
                      getBottomBarArtName(&sp8), 0);
          initSelectorKeyBindingRow(&frame.objects[13], 0x126, 0, (s32)selectorMoveCursorUp);
          initSelectorKeyBindingRow(&frame.objects[14], 0x128, 0, (s32)selectorMoveCursorDown);
          initSelectorKeyBindingRow(&frame.objects[15], 0xD, -2, (s32)selectorOpenGroup);
          initSelectorKeyBindingRow(&frame.objects[16], 0x121, 0, (s32)selectorOpenItemDetails);
          initSelectorKeyBindingRow(&frame.objects[17], 0x1B, -1, (s32)selectorCloseGroup);
          copyFiveWordBlock((s32 *)&frame.objects[18], (s32 *)&sTimedUiGroupMenuEntry);
      
          args[0] = table[0];
          args[1] = table[1];
          args[2] = table[2];
          args[3] = table[3];
          args[4] = table[4];
          args[1] = (s32)&frame.objects[0];
      
          for (;;) {
              result = runDescriptorUiFlow(args, -0x3E7, -0x3E7, 1);
              switch (result) {
              case -2:
                  safeDeleteObject13((s32)&sp8, -1);
                  result = -2;
                  goto result_done;
              case -1:
                  safeDeleteObject13((s32)&sp8, -1);
                  result = -1;
                  goto result_done;
              default:
                  Abend_Panic(stringBase + 0x268);
                  continue;
              }
          }
      result_done:;
      loop_end:;
      } while (result != -1);
      
          *(void **)&selectorWindowState = 0;
          if (frame.header[5] != 0) {
              if (frame.header[5] != 0) {
                  object = (void *)frame.header[5];
                                  ((Dummy *)object)->destroy(1);
              }
              frame.header[5] = 0;
          }
          sChallengeSelectSoundStarted = 0;
      
          for (i = 0, offset = 0; i < frame.header[2]; offset += 4, i++) {
              object = *(void **)((u8 *)(u32)frame.bufA[0] + offset);
              if (object != 0) {
                                  ((Dummy *)object)->destroy(1);
              }
          }
          for (i = 0, offset = 0; i < frame.header[3]; offset += 4, i++) {
              object = *(void **)((u8 *)(u32)frame.bufB[0] + offset);
              if (object != 0) {
                                  ((Dummy *)object)->destroy(1);
              }
          }
      
          frame.bufB[0] = 0;
          frame.bufB[1] = 0;
          frame.bufB[2] = 0;
          frame.bufA[0] = 0;
          frame.bufA[1] = 0;
          frame.bufA[2] = 0;
      
          currentMode = getGameMode();
          if (initialMode != currentMode) {
              if (currentMode != 0x134) {
                  unloadModeResources();
              }
              if (initialMode != 0x134) {
                  loadModeResourcesThunk(initialMode);
              }
          }
      }
#pragma pop
/* Deleting-destructor helper: free the object with the ring allocator when deleteFlag is set, then return it. */ s32 safeDeleteObject13(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Copy 5 words from source to dst, loading all five before storing any (no overlap aliasing). */ void copyFiveWordBlock(s32 *dst, s32 *source) {
    /* Copy a 5-word block from source to dst, reading through a volatile
     * pointer so all five words are loaded before any is written. */
    s32 fifth;
    s32 fourth;
    s32 third;
    s32 second;
    s32 first;
    volatile s32 *src = source;
    first = src[0];
    second = src[1];
    third = src[2];
    fourth = src[3];
    fifth = src[4];
    dst[0] = first;
    dst[1] = second;
    dst[2] = third;
    dst[3] = fourth;
    dst[4] = fifth;
}

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* The challenge-difficulty selector (described in full further down). */
typedef struct {
    s32 cursor;                 /* 0x00 item the cursor is on */
    s32 group;                  /* 0x04 group the cursor is on */
    s32 item_count;             /* 0x08 widgets in the item array */
    s32 group_count;            /* 0x0C widgets in the group array */
    u8  pad_0x10[4];
    void *value_widget;         /* 0x14 the value display, looked up by createSoundObject */
    u8 *item_widgets;           /* 0x18 SelectorWidget *[item_count] */
    s32 item_widget_count;      /* 0x1C items pushed on the item array so far */
    u8  pad_0x20[0x1C];
    u8 *group_widgets;          /* 0x3C SelectorWidget *[group_count] */
    s32 group_widget_count;     /* 0x40 groups pushed on the group array so far */
    u8  pad_0x44[0x10];
    void *group_data[3];        /* 0x54 the data node of each group built */
    s32 group_item_data[6];     /* 0x60 the data nodes of the items built so far */
} SelectorView;
#define SELECTOR          ((SelectorView *)selectorWindowState)
#define SELECTOR_IN_ITEMS (lbl_8055F3EB) /* 0: cursor on a group, 1: in its items */
struct SelectorWidget {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C();
    virtual void setDim();      /* 0x60 */
    virtual void clearDim();    /* 0x64 */
    virtual void setCursor();   /* 0x68 */
    virtual void clearCursor(); /* 0x6C */
    virtual void setExpanded(); /* 0x70 */
};
/* Close the group the selector's cursor is inside (input event 0x1B of the
 * challenge screen, the pair of selectorOpenGroup, which opens it).
 *
 * Only reachable from inside a group: with the cursor still on the group list the
 * callback reports that it did nothing by returning 1, which is how the screen
 * tells a "leave" pressed there.  Otherwise the cursor steps back out to the
 * groups -- every group widget first loses its cursor -- and both widget lists are
 * repainted the way selectorOpenGroup does it, now with the cursor outside: the whole
 * item list dims and loses its cursor, the group the cursor stands on gets
 * setCursor() and every other group comes out of the dim state. */
/* Close the selector's open group on a leave press: move the cursor back to the group list and repaint both widget lists; return 1 if there was no open group. */ extern "C" s32 selectorCloseGroup(void) {
    s32 offset;
    s32 i;

    if (SELECTOR_IN_ITEMS != 0) {
        /* the cursor leaves the item list and goes back to the groups */
        SELECTOR_IN_ITEMS = 0;
        {
            /* This first loop keeps its own counter pair in its own block;
             * reusing the outer i and offset here shifts the registers the
             * loops below leave their widgets in. */
            s32 groupOffset;
            s32 groupIndex;
            groupIndex = 0;
            groupOffset = 0;
            for (; groupIndex < SELECTOR->group_count; groupOffset += 4, groupIndex++) {
                (*(SelectorWidget **)(SELECTOR->group_widgets + groupOffset))->clearCursor();
            }
        }

        /* repaint the item list */
        i = 0;
        offset = 0;
        for (; i < SELECTOR->item_count; offset += 4, i++) {
            if (SELECTOR_IN_ITEMS == 0) {
                /* the cursor went back to the groups, so the whole list dims;
                 * the branches below it are the ones the callbacks that run
                 * with the cursor inside a group take */
                (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->setDim();
                (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearCursor();
            } else if (i == SELECTOR->cursor) {
                (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->setCursor();
            } else if (i == SELECTOR->group * 2 || i == SELECTOR->group * 2 + 1) {
                /* the two items of the open group stay bright */
                (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearDim();
                (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearCursor();
            } else {
                (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearCursor();
            }
        }

        /* repaint the group list */
        i = 0;
        offset = 0;
        for (; i < SELECTOR->group_count; offset += 4, i++) {
            if (SELECTOR_IN_ITEMS == 0) {
                if (i == SELECTOR->group) {
                    /* the group the cursor came back to */
                    (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->setCursor();
                } else {
                    (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->clearDim();
                    (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->clearCursor();
                }
            } else if (i == SELECTOR->group) {
                /* the group the cursor is inside: open, and let it show its items */
                (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->setCursor();
                (*(SelectorWidget **)(SELECTOR->group_widgets + SELECTOR->group * 4))->setExpanded();
            } else {
                (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->setDim();
                (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->clearCursor();
            }
        }
    } else {
        return 1;
    }
    return 0;
}
#pragma push
#pragma cplusplus on
/* Input 0x121 on the challenge-difficulty selector: while the selector is open,
   lock the UI, hide window group 30, read the selected item's data node (its
   value and the event-slot param through its virtual getters), open the event's
   record-details window, then show the group again and unlock. */
extern "C" s32 selectorOpenItemDetails(void) {
    struct SelectorItemData {
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void v3(); virtual void v4(); virtual void v5();
        virtual s32 getParam(u8 *self);
        virtual s32 getValue();
    };
    s32 itemValue = 0;
    u32 *selectorBase;
    SelectorItemData *itemData;
    s32 slotParam;
    if (lbl_8055F3EB != 0) {
        lbl_8055F3EA = 1;
        hideActiveWindowGroup(30);
        selectorBase = (u32 *)selectorWindowState;
        itemData = *(SelectorItemData **)(selectorBase + selectorBase[0] + 0x18);
        itemValue = itemData->getValue();
        selectorBase = (u32 *)selectorWindowState;
        itemData = *(SelectorItemData **)(selectorBase + selectorBase[0] + 0x18);
        slotParam = itemData->getParam((u8 *)selectorBase);
        ((s32 (*)(s32, s32))fn_8025C204)(slotParam, itemValue);
        showActiveWindowGroup(30);
        updateUiAnimationClock(0);
        lbl_8055F3EA = 0;
    }
    return 0;
}
#pragma pop
#ifndef SELECTOR
/* --- the two-level selector of the challenge-difficulty screen --------- */
/* selectorWindowState points at the frame header the screen loop (fn_80260954)
   builds on its stack, which carries the state of its cursor: a list of
   groups (the difficulties, from the data source lbl_8055F3E4) and, inside
   each group, its items.  Selector_buildWidgetLists creates the two widget arrays and
   stores them at 0x18 and 0x3C; the input callbacks selectorOpenGroup (enter),
   selectorMoveCursorUp (up), selectorMoveCursorDown (down) and selectorCloseGroup (leave) move the
   cursor and repaint both lists, and lbl_8055F3EB says which list the
   cursor is in. */
typedef struct {
    s32 cursor;                 /* 0x00 item the cursor is on */
    s32 group;                  /* 0x04 group the cursor is on */
    s32 item_count;             /* 0x08 widgets in the item array */
    s32 group_count;            /* 0x0C widgets in the group array */
    u8  pad_0x10[4];
    void *value_widget;         /* 0x14 the value display, looked up by createSoundObject */
    u8 *item_widgets;           /* 0x18 SelectorWidget *[item_count] */
    s32 item_widget_count;      /* 0x1C items pushed on the item array so far */
    u8  pad_0x20[0x1C];
    u8 *group_widgets;          /* 0x3C SelectorWidget *[group_count] */
    s32 group_widget_count;     /* 0x40 groups pushed on the group array so far */
    u8  pad_0x44[0x10];
    void *group_data[3];        /* 0x54 the data node of each group built */
    s32 group_item_data[6];     /* 0x60 the data nodes of the items built so far */
} SelectorView;
#define SELECTOR          ((SelectorView *)selectorWindowState)
#define SELECTOR_IN_ITEMS (lbl_8055F3EB) /* 0: cursor on a group, 1: in its items */

/* --- a group or item widget of that selector --------------------------- */
/* Slots 0x08-0x5C belong to the widget base class (its Draw is the slot the
   .data vtables fill at 0x28, fn_802621F0 for items).  The selector only
   uses the five state setters below, which set the flags Draw reads: 0x1C
   = the cursor is on this widget, 0x1D = dim it.  0x60 and 0x64 are the
   slots the two vtables (lbl_80345E28 groups, lbl_80345EA0 items) point at
   setSelectorGroupDimFlag/clearSelectorGroupDimFlag and setSelectorItemDimFlag/clearSelectorItemDimFlag, which set and clear
   byte 0x1D; the last three are named from how the selector calls them. */
struct SelectorWidget {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C();
    virtual void setDim();      /* 0x60 */
    virtual void clearDim();    /* 0x64 */
    virtual void setCursor();   /* 0x68 */
    virtual void clearCursor(); /* 0x6C */
    virtual void setExpanded(); /* 0x70 */
};
#endif

/* --- the data the selector shows ---------------------------------------- */
/* lbl_8055F3E4, the handle getPlayerSecondaryListSlot returns for the screen's argument.  Its
   groups are the difficulties and each group's items are the choices listed
   under it; Selector_buildWidgetLists turns at most 3 groups and 6 items per group into the
   two widget lists. */
struct SelectorDataGroup;
struct SelectorData {
    virtual void v08();
    virtual s32 groupCount();                /* 0x0C how many groups there are */
    virtual SelectorDataGroup *group(s32);   /* 0x10 one group, by number */
    virtual void v14();
};
struct SelectorDataGroup {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual s32 itemCount();                 /* 0x18 how many items this group has */
    virtual void *item(s32);                 /* 0x1C one item's data node */
};
#pragma pop
#pragma push
#pragma cplusplus on
/* Open the group the selector's cursor is on (input event 0xD of the challenge
 * screen, the pair of selectorCloseGroup, which closes it again).
 *
 * Only reachable from the group list: from inside a group the callback reports
 * that it did nothing by returning 1.  Otherwise the cursor moves into the
 * group, on its first item (the group holds the two items group * 2 and
 * group * 2 + 1), and both widget lists are repainted as selectorMoveCursorDown does it:
 * the item under the cursor gets setCursor(), the two items of the open group
 * come out of the dim state, everything else is dimmed, and the open group is
 * the one widget that gets setExpanded().
 */
/* Open the group the selector's cursor is on: move the cursor into it and repaint both lists, keeping the open group and its two items bright. */ extern "C" s32 selectorOpenGroup(void *unused) {
    s32 offset;
    s32 i;

    if (SELECTOR_IN_ITEMS != 0) return 1;

    /* the cursor goes into the group it was standing on */
    SELECTOR_IN_ITEMS = 1;
    i = 0;
    offset = 0;
    SELECTOR->cursor = SELECTOR->group << 1;

    /* repaint the item list */
    for (; i < SELECTOR->item_count; offset += 4, i++) {
        if (SELECTOR_IN_ITEMS == 0) {
            /* the cursor is not here, so the whole list dims */
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->setDim();
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearCursor();
        } else if (i == SELECTOR->cursor) {
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->setCursor();
        } else if (i == SELECTOR->group * 2 || i == SELECTOR->group * 2 + 1) {
            /* the two items of the group that was opened stay bright */
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearDim();
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearCursor();
        } else {
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearCursor();
        }
    }

    /* repaint the group list */
    i = 0;
    offset = 0;
    for (; i < SELECTOR->group_count; offset += 4, i++) {
        if (SELECTOR_IN_ITEMS == 0) {
            if (i == SELECTOR->group) {
                (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->setCursor();
            } else {
                (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->clearDim();
                (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->clearCursor();
            }
        } else if (i == SELECTOR->group) {
            /* the group the cursor is inside: open, and let it show its items */
            (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->setCursor();
            (*(SelectorWidget **)(SELECTOR->group_widgets + SELECTOR->group * 4))->setExpanded();
        } else {
            (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->setDim();
            (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->clearCursor();
        }
    }
    return 0;
}
/* Move the selector's cursor down (input event 0x128 of the challenge screen).
 *
 * The cursor walks the group list while it is outside one, and the items of
 * its group once it is inside; either way it stops at the last entry.  Both
 * widget lists are then repainted: the widget the cursor is on gets
 * setCursor(), the items of the group the cursor belongs to are taken out of
 * the dim state, and everything else is dimmed and cleared.  selectorMoveCursorUp is
 * the same walk upwards.
 */
/* Challenge-selector down input: advance the cursor within the group list or its items, then repaint both widget lists so the active cursor/group items are bright and everything else is dimmed. */ extern "C" s32 selectorMoveCursorDown(void) {
    s32 widgetByteOffset;
    s32 i;

    if (SELECTOR_IN_ITEMS == 0) {
        /* still on the group list: go to the next group */
        SELECTOR->group += 1;
        if (SELECTOR->group >= SELECTOR->group_count) {
            SELECTOR->group = SELECTOR->group_count - 1;
        }
    } else {
        /* inside the group: go to its next item, the last of the two shown */
        SELECTOR->cursor += 1;
        if (SELECTOR->cursor > SELECTOR->group * 2 + 1) {
            SELECTOR->cursor = SELECTOR->group * 2 + 1;
        }
    }

    /* repaint the item list */
    i = 0;
    widgetByteOffset = 0;
    for (; i < SELECTOR->item_count; widgetByteOffset += 4, i++) {
        if (SELECTOR_IN_ITEMS == 0) {
            /* the cursor is not here, so the whole list dims */
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetByteOffset))->setDim();
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetByteOffset))->clearCursor();
        } else if (i == SELECTOR->cursor) {
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetByteOffset))->setCursor();
        } else if (i == SELECTOR->group * 2 || i == SELECTOR->group * 2 + 1) {
            /* the two items of the group the cursor is in stay bright */
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetByteOffset))->clearDim();
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetByteOffset))->clearCursor();
        } else {
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetByteOffset))->clearCursor();
        }
    }

    /* repaint the group list */
    i = 0;
    widgetByteOffset = 0;
    for (; i < SELECTOR->group_count; widgetByteOffset += 4, i++) {
        if (SELECTOR_IN_ITEMS == 0) {
            if (i == SELECTOR->group) {
                (*(SelectorWidget **)(SELECTOR->group_widgets + widgetByteOffset))->setCursor();
            } else {
                (*(SelectorWidget **)(SELECTOR->group_widgets + widgetByteOffset))->clearDim();
                (*(SelectorWidget **)(SELECTOR->group_widgets + widgetByteOffset))->clearCursor();
            }
        } else if (i == SELECTOR->group) {
            /* the group the cursor is inside: open, and let it show its items */
            (*(SelectorWidget **)(SELECTOR->group_widgets + widgetByteOffset))->setCursor();
            (*(SelectorWidget **)(SELECTOR->group_widgets + SELECTOR->group * 4))->setExpanded();
        } else {
            (*(SelectorWidget **)(SELECTOR->group_widgets + widgetByteOffset))->setDim();
            (*(SelectorWidget **)(SELECTOR->group_widgets + widgetByteOffset))->clearCursor();
        }
    }
    return 0;
}
#pragma cplusplus off
extern s32 sBottomBarArtNames[];
extern u8 sEmptyItemLabel;
#pragma push
#pragma scheduling invalid_target
/* Initialize a kind-6 selector-menu row: a key-binding holding the handler, key code and delta, with the default empty label. */ void initSelectorKeyBindingRow(void *item, s32 keyCode, s32 delta, s32 handler) {
    /* Initialize a kind-6 debug-menu item: a key-binding row holding the handler,
     * key code and delta, with the default empty label. */
    struct MenuRow {
        void *name;  /* 0x00 */
        int type;    /* 0x04 */
        void *data;  /* 0x08 */
        int a;       /* 0x0C */
        int b;       /* 0x10 */
    };
    struct MenuRow *row = (struct MenuRow *)item;
    row->data = (void *)handler;
    row->type = 6;
    row->name = &sEmptyItemLabel;
    row->a = delta;
    row->b = keyCode;
}
#pragma push
#pragma cplusplus on
/* Move the selector's cursor up (the input event pairing with selectorMoveCursorDown).
 *
 * The cursor walks the group list while it is outside one, and the items of
 * its group once it is inside; either way it stops at the first entry.  Both
 * widget lists are then repainted as selectorMoveCursorDown does it: the widget holding
 * the cursor gets setCursor(), the items of the cursor's group come out of the
 * dim state and everything else is dimmed and cleared.
 */
/* Move the challenge selector's cursor up within the group list or the current group's items, then repaint both widget lists so only the active cursor/group items stay bright. */ extern "C" s32 selectorMoveCursorUp(void) {
    s32 widgetOffset;
    s32 widgetIdx;

    if (SELECTOR_IN_ITEMS == 0) {
        /* still on the group list: go back to the previous group */
        SELECTOR->group -= 1;
        if (SELECTOR->group < 0) {
            SELECTOR->group = 0;
        }
    } else {
        /* inside the group: go to its previous item, the first of the two shown */
        SELECTOR->cursor -= 1;
        if (SELECTOR->cursor < SELECTOR->group * 2) {
            SELECTOR->cursor = SELECTOR->group * 2;
        }
    }

    /* repaint the item list */
    widgetIdx = 0;
    widgetOffset = 0;
    for (; widgetIdx < SELECTOR->item_count; widgetOffset += 4, widgetIdx++) {
        if (SELECTOR_IN_ITEMS == 0) {
            /* the cursor is not here, so the whole list dims */
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetOffset))->setDim();
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetOffset))->clearCursor();
        } else if (widgetIdx == SELECTOR->cursor) {
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetOffset))->setCursor();
        } else if (widgetIdx == SELECTOR->group * 2 || widgetIdx == SELECTOR->group * 2 + 1) {
            /* the two items of the group the cursor is in stay bright */
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetOffset))->clearDim();
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetOffset))->clearCursor();
        } else {
            (*(SelectorWidget **)(SELECTOR->item_widgets + widgetOffset))->clearCursor();
        }
    }

    /* repaint the group list */
    widgetIdx = 0;
    widgetOffset = 0;
    for (; widgetIdx < SELECTOR->group_count; widgetOffset += 4, widgetIdx++) {
        if (SELECTOR_IN_ITEMS == 0) {
            if (widgetIdx == SELECTOR->group) {
                (*(SelectorWidget **)(SELECTOR->group_widgets + widgetOffset))->setCursor();
            } else {
                (*(SelectorWidget **)(SELECTOR->group_widgets + widgetOffset))->clearDim();
                (*(SelectorWidget **)(SELECTOR->group_widgets + widgetOffset))->clearCursor();
            }
        } else if (widgetIdx == SELECTOR->group) {
            /* the group the cursor is inside: open, and let it show its items */
            (*(SelectorWidget **)(SELECTOR->group_widgets + widgetOffset))->setCursor();
            (*(SelectorWidget **)(SELECTOR->group_widgets + SELECTOR->group * 4))->setExpanded();
        } else {
            (*(SelectorWidget **)(SELECTOR->group_widgets + widgetOffset))->setDim();
            (*(SelectorWidget **)(SELECTOR->group_widgets + widgetOffset))->clearCursor();
        }
    }
    return 0;
}
#pragma pop
/* Return the bottom-bar art filename (bar4_bot_e/s/m.art) selected by *index. */ s32 getBottomBarArtName(s32 *index) {
    /* Return the bottom-bar art filename (bar4_bot_e/s/m.art) selected by *indexPtr. */
    s32 *names = sBottomBarArtNames;
    s32 namesCopy[3];
    namesCopy[0] = *names++;
    namesCopy[1] = *names++;
    namesCopy[2] = *names;
    return namesCopy[*index];
}

#pragma scheduling invalid_target
/* Initialize a debug-menu item of kind 3 (editable value): store the label
   pointer, the data value and one kind-specific word, and clear the last word
   (see DbgMenuItem below). */
void initDbgValueMenuItem(void *item, s32 label, s32 value, s32 extra) {
    s32 zero;
    *(s32 *)item = label;
    zero = 0;
    *(s32 *)((u8 *)item + 4) = 3;
    *(s32 *)((u8 *)item + 8) = value;
    *(s32 *)((u8 *)item + 0xC) = extra;
    *(s32 *)((u8 *)item + 0x10) = zero;
}
#pragma scheduling on
extern s32 sTopBarArtNames[];
/* Returns the "bar4 top" art filename (index 0=e, 1=s, 2=m) for the index at *arg0. */
/* Return the top-bar art filename (bar4_top_e/s/m.art) selected by *index. */ s32 getTopBarArtName(s32 *index) {
    s32 *names = sTopBarArtNames;
    s32 artNames[3];
    artNames[0] = *names++;
    artNames[1] = *names++;
    artNames[2] = *names;
    return artNames[*index];
}

/* Return the byte address of word `index` in the array whose base address is stored at *basePtr. */
/* Return the byte address of word `index` in the array whose base address is stored at *basePtr. */ s32 getWordArrayAddress(s32 *basePtr, s32 index) {
    return *basePtr + index * 4;
}

/* One line of a debug menu: label, kind (5 = object, 8 = callback), the value
   it edits and two kind-specific words. */
typedef struct DbgMenuItem {
    void *name;
    int type;
    void *data;
    int a;
    int b;
} DbgMenuItem;

/* Set up a debug-menu item that edits the object pointer at `data` (kind 5):
   store the label and the data pointer, and clear the two kind-specific words. */
/* Sets up a kind-5 (object) debug-menu item: label, data pointer, cleared kind words. */ void setDbgMenuObjectItem(void *item, s32 label, s32 objectPtr) {
    s32 zero = 0;
    DbgMenuItem *m = (DbgMenuItem *)item;
    m->name = (void *)label;
    m->type = 5;
    m->data = (void *)objectPtr;
    m->a = zero;
    m->b = zero;
}

/* Return the byte address of word `index` in the array whose base address is stored at *basePtr. */
/* Return the byte address of word `index` in the array whose base address is stored at *basePtr. */ s32 getBufferWordAddress(s32 *basePtr, s32 index) {
    return *basePtr + index * 4;
}

/* Fills a debug-menu item as a kind-8 callback entry invoking arg1, with the shared empty label as its name. */ void setDbgMenuCallbackItem(void *arg0, s32 arg1) {
    /* Set up a debug-menu item that invokes `arg1` when selected (kind 8). */
    DbgMenuItem *item = (DbgMenuItem *)arg0;
    item->data = (void *)arg1;
    item->type = 8;
    item->name = &dbgEmptyLabel;
    item->a = 2;
    item->b = 0;
}

/* Debug-menu callback: activate challenge-select only when the chosen menu index is 2. */ void selectChallengeOption(s32 selectedIndex) {
    /* Menu callback: set the challenge-select flag when the selected index is 2. */
    uiAnimeScriptGetSetValue();
    *(signed char*)&sChallengeSelectActive = (selectedIndex - 2) == 0;
}

/* Set up a debug-menu item that invokes the callback (kind 8) when selected, with an empty label */ void addDebugMenuItemCallback(void *menuItem, s32 callback) {
    /* Set up a debug-menu item that invokes `arg1` when selected (kind 8). */
    DbgMenuItem *item = (DbgMenuItem *)menuItem;
    item->data = (void *)callback;
    item->type = 8;
    item->name = &sEmptyLabel;
    item->a = 0;
    item->b = 0;
}

/* Iterates over count entries stored at offset 0xC of selectorWindowState and calls
 * hideActiveWindowGroup for each with argument (index + 10). */
/* Hides every UI window group (IDs 10..count+9) opened by the challenge selector. */ void selectorHideAllWindowGroups(void) {
    s32 groupIndex;
    groupIndex = 0;
    goto check;
loop:
    hideActiveWindowGroup(groupIndex + 10);
    groupIndex++;
check:
    if (groupIndex < *(s32 *)(selectorWindowState + 0xC)) goto loop;
}

extern void boundedSprintf(char *, s32, const char *, ...);
extern s32 getLocalizedText(const void *);
#pragma push
#pragma small_data off
extern char lbl_80345DE0[];
extern char lbl_80345E0C[];
extern u8 lbl_80498F20[];
extern s32 lbl_802FA6D4[];
#pragma pop
#pragma push
#pragma small_data on
extern u8 lbl_8055C418;
extern u8 lbl_8055C420;
#pragma pop

/* Store `value` into the s32 pointed to by `dst`. */
/* Store value into the s32 slot pointed to by dst. */ void storeS32Value(s32 *dst, s32 value) { *dst = value; }

#pragma cplusplus on
extern "C" void fn_80261AF0(s32 *arg0, s32 arg1)
{
    struct Header {
        s32 v[5];
    };
    struct MenuEntry {
        const void *label;
        s32 type;
        s32 value;
        s32 flags;
        s32 id;

        MenuEntry(const void *name, const void *data) {
            label = name;
            type = 5;
            value = (s32)data;
            flags = 0;
            id = 0;
        }
        static MenuEntry make3(const void *name, s32 data, s32 a = 0) {
            MenuEntry e;
            e.type = 3;
            e.value = data;
            e.label = name;
            e.flags = a;
            e.id = 0;
            return e;
        }
        MenuEntry() {}
        MenuEntry(const void *name, s32 data, s32 a = 0) {
            *this = make3(name, data, a);
        }
        MenuEntry(s32 keyCode, s32 delta, s32 handler = 0) {
            type = 6;
            label = &sEmptyItemLabel;
            value = handler;
            flags = delta;
            id = keyCode;
        }
        MenuEntry(void (*handler)(s32)) {
            type = 8;
            label = &dbgEmptyLabel;
            value = (s32)handler;
            flags = 2;
            id = 0;
        }
    };

    char buffer[100];
    boundedSprintf(buffer, 100, lbl_80345DE0, arg1);

    MenuEntry menu[] = {
        MenuEntry((const void *)0, (const void *)lbl_80498F20),
        MenuEntry((const void *)&lbl_8055C418, getLocalizedText(lbl_80345E0C)),
        MenuEntry((const void *)&lbl_8055C420, getLocalizedText(buffer)),
        MenuEntry(13, -2),
        MenuEntry(selectChallengeOption),
        *(MenuEntry *)sTimedUiGroupMenuEntry
    };

    Header descriptor = *(Header *)lbl_802FA6D4;
    descriptor.v[1] = (s32)menu;
    runDescriptorUiFlow(descriptor.v, -999, -999, 1);
}
extern "C" void *operatorNew(s32, void *);
extern "C" void *createSoundObject(void *, s32);
extern "C" void *ArtSetGet(void *);
extern "C" void *loadFontTexture(void *);
extern "C" void *memset(void *, int, unsigned int);
/* Repaint both widget lists of the selector for its cursor state. */
static inline void Selector_Repaint(void) {
    s32 i;
    s32 offset;

    for (i = 0, offset = 0; i < SELECTOR->item_count; offset += 4, i++) {
        if (SELECTOR_IN_ITEMS == 0) {
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->setDim();
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearCursor();
        } else if (i == SELECTOR->cursor) {
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->setCursor();
        } else if (i == SELECTOR->group * 2 || i == SELECTOR->group * 2 + 1) {
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearDim();
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearCursor();
        } else {
            (*(SelectorWidget **)(SELECTOR->item_widgets + offset))->clearCursor();
        }
    }
    for (i = 0, offset = 0; i < SELECTOR->group_count; offset += 4, i++) {
        if (SELECTOR_IN_ITEMS == 0) {
            if (i == SELECTOR->group) {
                (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->setCursor();
            } else {
                (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->clearDim();
                (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->clearCursor();
            }
        } else if (i == SELECTOR->group) {
            (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->setCursor();
            (*(SelectorWidget **)(SELECTOR->group_widgets + SELECTOR->group * 4))->setExpanded();
        } else {
            (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->setDim();
            (*(SelectorWidget **)(SELECTOR->group_widgets + offset))->clearCursor();
        }
    }
}
#pragma scheduling invalid_target
extern "C" void Selector_buildWidgetLists(s32 *view) {
    /* Build both widget lists of the challenge-difficulty selector.
     *
     * view is the screen's frame header, which becomes selectorWindowState (SELECTOR).
     * For every group of the data source (at most 3) one SelectorGroupRow is
     * allocated and pushed on the group list at 0x3C, and for every one of its
     * items (at most 6) one SelectorItem is allocated and pushed on the item
     * list at 0x18; the group's data node goes to 0x54 and each item's data
     * node to 0x60.  Both kinds of row start off-cursor and dimmed (byte 0x1D)
     * and hold the gArt animation and gText font Draw needs.  The value display
     * named at stringBase + 0x178 is looked up for the header's 0x14 slot, and
     * both lists are finally painted for the cursor state -- the same painting
     * Selector_Repaint() does, which the original keeps inline here. */
    u8 *stringBase;
    u8 *groupList;
    s32 groupIndex;
    s32 itemIndex;
    s32 rowIndex;
    s32 widgetOffset;
    s32 entryCount;
    s32 limit;
    void *object;
    void *item;
    float targetValue;
    SelectorView *selector;

    stringBase = (u8 *)&lbl_80345B40;
    ((SelectorView *)view)->item_count = 0;
    ((SelectorView *)view)->group_count = ((SelectorData *)lbl_8055F3E4)->groupCount();
    memset((char *)view + 0x60, 0, 0x18);
    memset((char *)view + 0x54, 0, 0xC);
    ((SelectorView *)view)->item_widget_count = 0;
    ((SelectorView *)view)->group_widget_count = 0;
    groupList = (u8 *)view;
    groupIndex = 0;
    goto outerCheck;
outerBody:
    /* the group's data node, kept at 0x54 so the inner loop can reach it */
    *(SelectorDataGroup **)(groupList + 0x54) =
        ((SelectorData *)lbl_8055F3E4)->group(groupIndex);
    object = operatorNew(0x2C, stringBase + 0x144); /* one SelectorGroupRow */
    if (object != 0) {
        item = (void *)((SelectorData *)lbl_8055F3E4)->group(groupIndex);
        ((SelectorGroupRow *)object)->unused_0x14 = 0;
        ((SelectorGroupRow *)object)->vtable = &SELECTOR_GROUP_VTABLE;
        ((SelectorGroupRow *)object)->group = groupIndex;
        ((SelectorGroupRow *)object)->data = item;
        ((SelectorGroupRow *)object)->on_cursor = 0;
        ((SelectorGroupRow *)object)->dim = 1;
        ((SelectorGroupRow *)object)->expanded = 0;
        ((SelectorGroupRow *)object)->pad_0x1F = 0;
        ((SelectorGroupRow *)object)->art = ArtSetGet(stringBase + 0x150);
        ((SelectorGroupRow *)object)->font = loadFontTexture(stringBase + 0x15C);
    }
    {
        void **array = (void **)((SelectorView *)view)->group_widgets;
        entryCount = ((SelectorView *)view)->group_widget_count;
        ((SelectorView *)view)->group_widget_count = entryCount + 1;
        array[entryCount] = object;
    }
    itemIndex = 0;
    goto innerCheck;
innerBody:
    item = (void *)((SelectorDataGroup *)*(void **)(groupList + 0x54))->item(itemIndex);
    entryCount = ((SelectorView *)view)->item_count;
    ((SelectorView *)view)->group_item_data[entryCount] = (s32)item;
    item = operatorNew(0x28, stringBase + 0x168); /* one SelectorItem */
    if (item != 0) {
        object = ((SelectorData *)lbl_8055F3E4)->group(groupIndex);
        object = ((SelectorDataGroup *)object)->item(itemIndex);
        ((SelectorItem *)item)->unused_0x14 = 0;
        ((SelectorItem *)item)->vtable = &SELECTOR_ITEM_VTABLE;
        ((SelectorItem *)item)->data = object;
        ((SelectorItem *)item)->expanded = 0;
        ((SelectorItem *)item)->on_cursor = 0;
        ((SelectorItem *)item)->dim = 1;
        ((SelectorItem *)item)->art = ArtSetGet(stringBase + 0x150);
        ((SelectorItem *)item)->font = loadFontTexture(stringBase + 0x15C);
    }
    {
        void **array = (void **)((SelectorView *)view)->item_widgets;
        entryCount = ((SelectorView *)view)->item_widget_count;
        ((SelectorView *)view)->item_widget_count = entryCount + 1;
        array[entryCount] = item;
    }
    itemIndex++;
    ((SelectorView *)view)->item_count += 1;
innerCheck:
    /* a group shows at most six of its items */
    entryCount = ((SelectorDataGroup *)*(void **)(groupList + 0x54))->itemCount();
    limit = 6;
    if (entryCount < 6) limit = entryCount;
    if (itemIndex < limit) goto innerBody;
    groupList += 4;
    groupIndex++;
outerCheck:
    /* and the screen offers at most three groups */
    entryCount = ((SelectorData *)lbl_8055F3E4)->groupCount();
    limit = 3;
    if (entryCount < 3) limit = entryCount;
    if (groupIndex < limit) goto outerBody;

    object = createSoundObject(stringBase + 0x178, 0);
    ((SelectorView *)view)->value_widget = object;
    if (object != 0) {
        targetValue = lbl_80563B88;
        if (targetValue != *(float *)((char *)object + 8)) {
            *(u8 *)((char *)object + 0x4D) = 1;
            *(float *)((char *)object + 8) = targetValue;
        }
    } else {
        Abend_Panic(stringBase + 0x188);
    }

    rowIndex = 0;
    widgetOffset = 0;
    goto firstCheck;
firstBody:
    if (SELECTOR_IN_ITEMS == 0) {
        object = *(void **)(selector->item_widgets + widgetOffset);
        ((SelectorWidget *)object)->setDim();
        object = *(void **)(SELECTOR->item_widgets + widgetOffset);
        ((SelectorWidget *)object)->clearCursor();
    } else if (rowIndex == selector->cursor) {
        object = *(void **)(selector->item_widgets + widgetOffset);
        ((SelectorWidget *)object)->setCursor();
    } else if (rowIndex == selector->group * 2 || rowIndex == selector->group * 2 + 1) {
        object = *(void **)(selector->item_widgets + widgetOffset);
        ((SelectorWidget *)object)->clearDim();
        object = *(void **)(SELECTOR->item_widgets + widgetOffset);
        ((SelectorWidget *)object)->clearCursor();
    } else {
        object = *(void **)(selector->item_widgets + widgetOffset);
        ((SelectorWidget *)object)->clearCursor();
    }
    widgetOffset += 4;
    rowIndex++;
firstCheck:
    selector = SELECTOR;
    if (rowIndex < selector->item_count) goto firstBody;

    rowIndex = 0;
    for (widgetOffset = 0; selector = SELECTOR, rowIndex < selector->group_count; rowIndex++) {
        if (SELECTOR_IN_ITEMS == 0) {
            if (rowIndex == selector->group) {
                ((SelectorWidget *)*(void **)(selector->group_widgets + widgetOffset))->setCursor();
            } else {
                ((SelectorWidget *)*(void **)(selector->group_widgets + widgetOffset))->clearDim();
                ((SelectorWidget *)*(void **)(SELECTOR->group_widgets + widgetOffset))->clearCursor();
            }
        } else if (rowIndex == selector->group) {
            ((SelectorWidget *)*(void **)(selector->group_widgets + widgetOffset))->setCursor();
            selector = SELECTOR;
            ((SelectorWidget **)selector->group_widgets)[selector->group]->setExpanded();
        } else {
            ((SelectorWidget *)*(void **)(selector->group_widgets + widgetOffset))->setDim();
            ((SelectorWidget *)*(void **)(SELECTOR->group_widgets + widgetOffset))->clearCursor();
        }
        widgetOffset += 4;
    }
}
#pragma scheduling on
#pragma cplusplus reset

/* Initialize an inline-buffer list with capacity 3: its items pointer targets the
 * inline storage at +0xC, its element count (+0x4) starts at 0. */
void initInlineBufferList3(void *list) {
    s32 count;
    *(s32 *)list = (s32)((u8 *)list + 0xC);
    *(s32 *)((u8 *)list + 8) = 3;
    count = 0;
    *(s32 *)((u8 *)list + 4) = count;
}

#pragma scheduling invalid_target
/* Initialize an inline item list: items point at the +0xC storage, count (+0x4) = 0, capacity (+0x8) = 6. */ void initInlineItemList6(void *inlineList) {
    /* Initialize a collection object: point its items at the inline storage
     * at +0xC, set the element count (+0x4) to 0 and its capacity (+0x8) to 6. */
    *(s32 *)inlineList = (s32)((u8 *)inlineList + 0xC);
    *(s32 *)((u8 *)inlineList + 8) = 6;
    *(s32 *)((u8 *)inlineList + 4) = 0;
}
#pragma scheduling on
/* No-op virtual stub in this build, next to selectorNoopVirtualStub2 and the default
 * getter selectorDisabledFeatureStub; no implementation is needed here. */
/* No-op virtual stub in the selector UI; the build needs no implementation here. */ void selectorNoopVirtualStub(void) {
}

/* No-op virtual stub in this build, next to selectorNoopVirtualStub and the default
 * getter selectorDisabledFeatureStub; no implementation is needed here. */
/* No-op virtual stub in the selector UI; the build needs no implementation here. */ void selectorNoopVirtualStub2(void) {
}

/* Stub returning a default value of 0. */
/* Disabled feature stub in the selector UI region: always returns 0 (siblings at 0x80262158/0x8026215C are empty void stubs). */ s32 selectorDisabledFeatureStub(void) {
    return 0;
}

/* Per-frame UI update: resets the animation clock and clears the widget's pending flag, then shows window group 0x1E or hides it. */ void updateUiWindowGroup(void *widget) {
    /* If the object's flag at +0x1E is set while sChallengeSelectActive is set and lbl_8055F3EA is clear,
       clear that flag and call updateUiAnimationClock(0). Then enable UI element 0x1E with showActiveWindowGroup if
       lbl_8055F3EB is set and lbl_8055F3EA is clear, otherwise disable it with hideActiveWindowGroup. */
    if (*(u8 *)((u8 *)widget + 0x1E) && sChallengeSelectActive && !lbl_8055F3EA) {
        updateUiAnimationClock(0);
        *(u8 *)((u8 *)widget + 0x1E) = 0;
    }
    if (lbl_8055F3EB && !lbl_8055F3EA) {
        showActiveWindowGroup(0x1E);
        return;
    }
    hideActiveWindowGroup(0x1E);
}

extern void screenToCentered(float *, float *, s32, s32);
extern void computeHighlightPulse(u8 *, float *, u32 *, s32);
extern void drawPictureScaled(void *, s32, s32, float, float, float, float, float);
extern void drawTextLine(char *, s32, s32, s32, float, float, float, float, float);
extern void formatGroupedInt(char *, s32, s32);
extern void boundedSprintf(char *, s32, const char *, ...);
extern void *__AXGetStackHead(void);
extern u8 lbl_8055F3F4;
extern float lbl_8055F3F0;
extern char lbl_8055C428;
extern char lbl_8055C42C;
extern char lbl_8055C434;
extern double lbl_80563BA8;
extern float lbl_80563B88;
extern float lbl_80563B8C;
extern float sTimedUiGroupPayloadFloat_80563B90;
extern float lbl_80563B94;
extern float lbl_80563B98;
extern float lbl_80563B9C;
extern float lbl_80563BA0;
#pragma cplusplus on
extern "C" void fn_802621F0(void *arg0) { struct Dummy { virtual void m0() = 0; virtual char *m1() = 0; virtual void m2() = 0; virtual char *m3() = 0; virtual void m4() = 0; virtual void m5() = 0; virtual void m6() = 0; virtual void m7() = 0; virtual s32 m8() = 0; virtual s32 m9() = 0; virtual s32 m10() = 0; virtual s32 m11() = 0; virtual void m12() = 0; virtual s32 m13() = 0; virtual void m14() = 0; virtual s32 m15() = 0; }; char text2[0x1E]; char text1[0x1E]; u8 alpha; float width; float height; s32 output; float scale; s32 mode; s32 color2; s32 marker; Dummy *obj; char *name; if ((signed char)lbl_8055F3F4 == 0) { s32 initial = *(s32 *)((u8 *)arg0 + 0x10); float initialFloat = (float)initial; lbl_8055F3F4 = 1; lbl_8055F3F0 = -initialFloat * lbl_80563B8C; } screenToCentered(&width, &height, *(s32 *)((u8 *)arg0 + 4), *(s32 *)((u8 *)arg0 + 8)); output = -1; mode = 0; marker = -1; color2 = -1; if (*(u8 *)((u8 *)arg0 + 0x1C) != 0) { output = -1; mode = 1; marker = -1; color2 = -1; } else if (*(u8 *)((u8 *)arg0 + 0x1D) != 0) { output = -1; marker = -1; color2 = -1; } drawPictureScaled(*(void **)((u8 *)arg0 + 0x20), mode, color2, width, height, sTimedUiGroupPayloadFloat_80563B90, (float)*(s32 *)((u8 *)arg0 + 0xC), (float)*(s32 *)((u8 *)arg0 + 0x10)); if (*(u8 *)((u8 *)arg0 + 0x1C) != 0 && lbl_8055F3EA == 0) { computeHighlightPulse(&alpha, &scale, (u32 *)&output, 0); color2 = (color2 & 0x00FF0000) | ((u32)alpha << 24) | (color2 & 0xFFFF); drawPictureScaled(*(void **)((u8 *)arg0 + 0x20), mode, color2, width - scale * (lbl_80563B8C * (float)*(s32 *)((u8 *)arg0 + 0xC)), height + scale * (lbl_80563B8C * (float)*(s32 *)((u8 *)arg0 + 0x10)), sTimedUiGroupPayloadFloat_80563B90, (lbl_80563B88 + scale) * (float)*(s32 *)((u8 *)arg0 + 0xC), (lbl_80563B88 + scale) * (float)*(s32 *)((u8 *)arg0 + 0x10)); } obj = (Dummy *)*(void **)((u8 *)arg0 + 0x18); drawTextLine(obj->m1(), *(s32 *)((u8 *)arg0 + 0x24), output, 0x11, lbl_80563B94 + width, height + lbl_8055F3F0, lbl_80563B98, sTimedUiGroupPayloadFloat_80563B90, lbl_80563B88); obj = (Dummy *)*(void **)((u8 *)arg0 + 0x18); if (obj->m9() != -1) { obj = (Dummy *)*(void **)((u8 *)arg0 + 0x18); obj->m9(); name = (char *)__AXGetStackHead(); } else { name = &lbl_8055C428; } drawTextLine(name, *(s32 *)((u8 *)arg0 + 0x24), marker, 0x14, lbl_80563B9C + width, height + lbl_8055F3F0, lbl_80563B98, sTimedUiGroupPayloadFloat_80563B90, lbl_80563B88); obj = (Dummy *)*(void **)((u8 *)arg0 + 0x18); formatGroupedInt(text1, 0x1E, obj->m13()); obj = (Dummy *)*(void **)((u8 *)arg0 + 0x18); if (obj->m8() <= 0) { boundedSprintf(text2, 0x1E, &lbl_8055C42C, &text1[1]); } else { obj = (Dummy *)*(void **)((u8 *)arg0 + 0x18); formatGroupedInt(text2, 0x1E, obj->m8()); boundedSprintf(text2, 0x1E, &lbl_8055C434, text2, &text1[1]); } drawTextLine(text2, *(s32 *)((u8 *)arg0 + 0x24), output, 0x12, lbl_80563BA0 + width, height + lbl_8055F3F0, lbl_80563B98, sTimedUiGroupPayloadFloat_80563B90, lbl_80563B88); }
#pragma cplusplus reset
/* No-op handler stub, paired with selectorNoopHandlerStub2 and the zero-returning
 * defaultCallbackReturnsZero; this build supplies no behaviour for it. */
/* No-op virtual stub in the selector UI; the build needs no implementation here. */ void selectorNoopHandlerStub(void) {
}

/* No-op handler stub, paired with selectorNoopHandlerStub and the zero-returning
 * defaultCallbackReturnsZero; this build supplies no behaviour for it. */
/* No-op virtual stub in the selector UI; the build needs no implementation here. */ void selectorNoopHandlerStub2(void) {
}

/* Default value-returning callback stub (alongside the no-op handlers selectorNoopHandlerStub/selectorNoopHandlerStub2): reports a zero result. */
/* Default value-returning callback stub (alongside the no-op handlers selectorNoopHandlerStub/selectorNoopHandlerStub2): reports a zero result. */ s32 defaultCallbackReturnsZero(void) {
    return 0;
}

/* Restart the widget's animation: when its pending-refresh flag (+0x1F) is set and the
 * challenge-select screen is active, reset the shared animation clock and clear the flag. */
void restartWidgetAnimation(void *widget) {
    if (*(u8 *)((u8 *)widget + 0x1F) && sChallengeSelectActive) {
        updateUiAnimationClock(0);
        *(u8 *)((u8 *)widget + 0x1F) = 0;
    }
}

#pragma push
#pragma processor 750
void fn_802625D4(void *arg0, s32 arg_sp0)
{
  float sp10;
  float spC;
  s32 sp8;
  float temp_f0;
  float temp_f0_2;
  float temp_f0_3;
  float temp_f0_4;
  float var_f3_3;
  float temp_f1;
  float temp_f1_2;
  float temp_f1_3;
  float temp_f1_4;
  float temp_f2;
  float temp_f2_2;
  float temp_f2_3;
  float temp_f2_4;
  float temp_f2_5;
  float temp_f2_6;
  float temp_b;
  float var_f28;
  float var_f31;
  float var_f30;
  float var_f29;
  float var_f3;
  float var_f3_2;
  float var_f5;
  float var_f5_2;
  float var_f6;
  float var_f6_2;
  float var_f6_3;
  float var_f6_4;
  float var_f7;
  float var_f7_2;
  s32 temp_r0;
  s32 temp_r0_2;
  s32 temp_r0_3;
  s32 temp_r0_4;
  s32 var_r31;
  void **temp_r3;
  s32 color2;
  int unused_pad;
  screenToCentered(&sp10, &spC, *((s32 *) (((u8 *) arg0) + 4)), *((s32 *) (((u8 *) arg0) + 8)));
  var_r31 = (*((s32 *) (lbl_80345B40 + ((*((s32 *) (((u8 *) arg0) + 0x20))) * 4)))) + 1;
  color2 = -1;
  sp8 = -1;
  if ((*((u8 *) (((u8 *) arg0) + 0x1C))) != 0)
  {
    s32 *temp;
    temp = (s32 *) (lbl_80345B40 + ((*((s32 *) (((u8 *) arg0) + 0x20))) * 4));
    sp8 = -1;
    color2 = -1;
    var_r31 = *temp;
  }
  else
    if ((*((u8 *) (((u8 *) arg0) + 0x1D))) != 0)
  {
    color2 = -1;
  }
  if (((signed char) lbl_8055F3FC) == 0)
  {
    lbl_8055F3FC = 1;
    lbl_8055F3F8 = lbl_8055C410 + lbl_8055C414;
  }
  if (((signed char) lbl_8055F404) == 0)
  {
    lbl_8055F400 = lbl_8055C408 * ((float) (*((s32 *) (((u8 *) arg0) + 0xC))));
    lbl_8055F404 = 1;
  }
  if (((signed char) lbl_8055F40C) == 0)
  {
    lbl_8055F408 = lbl_8055C408 * ((float) (*((s32 *) (((u8 *) arg0) + 0x10))));
    lbl_8055F40C = 1;
  }
  if (((signed char) lbl_8055F414) == 0)
  {
    lbl_8055F410 = lbl_8055C40C * ((float) (*((s32 *) (((u8 *) arg0) + 0xC))));
    lbl_8055F414 = 1;
  }
  if (((signed char) lbl_8055F41C) == 0)
  {
    lbl_8055F418 = lbl_8055C40C * ((float) (*((s32 *) (((u8 *) arg0) + 0x10))));
    lbl_8055F41C = 1;
  }
  if (((*((u8 *) (((u8 *) arg0) + 0x1E))) != 0) && (sChallengeSelectActive != 0))
  {
    showActiveWindowGroup((*((s32 *) (((u8 *) arg0) + 0x20))) + 0xA);
  }
  else
  {
    hideActiveWindowGroup((*((s32 *) (((u8 *) arg0) + 0x20))) + 0xA);
  }
  if ((*((u8 *) (((u8 *) arg0) + 0x1C))) != 0)
  {
    var_f31 = sp10 - (lbl_8055F410 * lbl_80563B8C);
    var_f30 = spC + (lbl_8055F418 * lbl_80563B8C);
    var_f29 = lbl_8055F410 + ((float) (*((s32 *) (((u8 *) arg0) + 0xC))));
    var_f28 = lbl_8055F418 + ((float) (*((s32 *) (((u8 *) arg0) + 0x10))));
    if ((*((u8 *) (((u8 *) arg0) + 0x1E))) == 0)
    {
      temp_f1 = getActiveTimeSeconds();
      var_f3 = lbl_8055C404;
      if ((temp_f1 - var_f3) > lbl_8055F3F8)
      {
        var_f3 = (float) ((double) temp_f1);
        lbl_8055C404 = temp_f1;
      }
      temp_f1_2 = temp_f1 - ((float) ((double) var_f3));
      if (temp_f1_2 < lbl_8055C410)
      {
        var_f3_2 = lbl_80563B88;
        temp_f0 = (temp_f1_2 - sTimedUiGroupPayloadFloat_80563B90) / (lbl_8055C410 - sTimedUiGroupPayloadFloat_80563B90);
        var_f3_2 = (var_f3_2 < temp_f0) ? (var_f3_2) : (temp_f0);
        var_f3_2 = (var_f3_2 > sTimedUiGroupPayloadFloat_80563B90) ? (var_f3_2) : (sTimedUiGroupPayloadFloat_80563B90);
        temp_f0_2 = sTimedUiGroupPayloadFloat_80563B90 + (var_f3_2 * lbl_80563B88);
        var_f5 = lbl_80563BB0;
        if (temp_f0_2 < lbl_80563BB0) var_f5 = lbl_80563BB0;
        else if (temp_f0_2 > lbl_80563B88) var_f5 = lbl_80563B88;
        else if (temp_f0_2 > sTimedUiGroupPayloadFloat_80563B90) var_f5 = -2.0f * temp_f0_2 * temp_f0_2 * temp_f0_2 + 3.0f * temp_f0_2 * temp_f0_2;
        else var_f5 = -2.0f * temp_f0_2 * temp_f0_2 * temp_f0_2 - 3.0f * temp_f0_2 * temp_f0_2;
        var_f6 = lbl_80563BB0;
        temp_b = sp10 - (lbl_8055F410 * lbl_80563B8C);
        temp_f2 = sp10 - (lbl_8055F400 * lbl_80563B8C);
        var_f31 = temp_f2 + (var_f5 * (temp_b - temp_f2));
        if (temp_f0_2 < lbl_80563BB0) var_f6 = lbl_80563BB0;
        else if (temp_f0_2 > lbl_80563B88) var_f6 = lbl_80563B88;
        else if (temp_f0_2 > sTimedUiGroupPayloadFloat_80563B90) var_f6 = -2.0f * temp_f0_2 * temp_f0_2 * temp_f0_2 + 3.0f * temp_f0_2 * temp_f0_2;
        else var_f6 = -2.0f * temp_f0_2 * temp_f0_2 * temp_f0_2 - 3.0f * temp_f0_2 * temp_f0_2;
        var_f7 = lbl_80563BB0;
        temp_b = spC + (lbl_8055F418 * lbl_80563B8C);
        temp_f2_2 = spC + (lbl_8055F408 * lbl_80563B8C);
        var_f30 = temp_f2_2 + (var_f6 * (temp_b - temp_f2_2));
        if (temp_f0_2 < lbl_80563BB0) var_f7 = lbl_80563BB0;
        else if (temp_f0_2 > lbl_80563B88) var_f7 = lbl_80563B88;
        else if (temp_f0_2 > sTimedUiGroupPayloadFloat_80563B90) var_f7 = -2.0f * temp_f0_2 * temp_f0_2 * temp_f0_2 + 3.0f * temp_f0_2 * temp_f0_2;
        else var_f7 = -2.0f * temp_f0_2 * temp_f0_2 * temp_f0_2 - 3.0f * temp_f0_2 * temp_f0_2;
        temp_r0 = *((s32 *) (((u8 *) arg0) + 0xC));
        var_f6_2 = lbl_80563BB0;
        temp_b = lbl_8055F410 + ((float) temp_r0);
        temp_f2_3 = lbl_8055F400 + ((float) temp_r0);
        var_f29 = temp_f2_3 + (var_f7 * (temp_b - temp_f2_3));
        if (temp_f0_2 < lbl_80563BB0) var_f6_2 = lbl_80563BB0;
        else if (temp_f0_2 > lbl_80563B88) var_f6_2 = lbl_80563B88;
        else if (temp_f0_2 > sTimedUiGroupPayloadFloat_80563B90) var_f6_2 = -2.0f * temp_f0_2 * temp_f0_2 * temp_f0_2 + 3.0f * temp_f0_2 * temp_f0_2;
        else var_f6_2 = -2.0f * temp_f0_2 * temp_f0_2 * temp_f0_2 - 3.0f * temp_f0_2 * temp_f0_2;
        temp_r0_2 = *((s32 *) (((u8 *) arg0) + 0x10));
        temp_b = lbl_8055F418 + ((float) temp_r0_2);
        temp_f1_3 = lbl_8055F408 + ((float) temp_r0_2);
        var_f28 = temp_f1_3 + (var_f6_2 * (temp_b - temp_f1_3));
      }
      else
      {
        var_f3_3 = lbl_80563B88;
        temp_f0_3 = (temp_f1_2 - lbl_8055C410) / ((lbl_8055C410 + lbl_8055C414) - lbl_8055C410);
        var_f3_3 = (var_f3_3 < temp_f0_3) ? (var_f3_3) : (temp_f0_3);
        var_f3_3 = (var_f3_3 > sTimedUiGroupPayloadFloat_80563B90) ? (var_f3_3) : (sTimedUiGroupPayloadFloat_80563B90);
        temp_f0_4 = sTimedUiGroupPayloadFloat_80563B90 + (var_f3_3 * lbl_80563B88);
        var_f5_2 = lbl_80563BB0;
        if (temp_f0_4 < lbl_80563BB0) var_f5_2 = lbl_80563BB0;
        else if (temp_f0_4 > lbl_80563B88) var_f5_2 = lbl_80563B88;
        else if (temp_f0_4 > sTimedUiGroupPayloadFloat_80563B90) var_f5_2 = -2.0f * temp_f0_4 * temp_f0_4 * temp_f0_4 + 3.0f * temp_f0_4 * temp_f0_4;
        else var_f5_2 = -2.0f * temp_f0_4 * temp_f0_4 * temp_f0_4 - 3.0f * temp_f0_4 * temp_f0_4;
        var_f6_3 = lbl_80563BB0;
        temp_b = sp10 - (lbl_8055F400 * lbl_80563B8C);
        temp_f2_4 = sp10 - (lbl_8055F410 * lbl_80563B8C);
        var_f31 = temp_f2_4 + (var_f5_2 * (temp_b - temp_f2_4));
        if (temp_f0_4 < lbl_80563BB0) var_f6_3 = lbl_80563BB0;
        else if (temp_f0_4 > lbl_80563B88) var_f6_3 = lbl_80563B88;
        else if (temp_f0_4 > sTimedUiGroupPayloadFloat_80563B90) var_f6_3 = -2.0f * temp_f0_4 * temp_f0_4 * temp_f0_4 + 3.0f * temp_f0_4 * temp_f0_4;
        else var_f6_3 = -2.0f * temp_f0_4 * temp_f0_4 * temp_f0_4 - 3.0f * temp_f0_4 * temp_f0_4;
        var_f7_2 = lbl_80563BB0;
        temp_b = spC + (lbl_8055F408 * lbl_80563B8C);
        temp_f2_5 = spC + (lbl_8055F418 * lbl_80563B8C);
        var_f30 = temp_f2_5 + (var_f6_3 * (temp_b - temp_f2_5));
        if (temp_f0_4 < lbl_80563BB0) var_f7_2 = lbl_80563BB0;
        else if (temp_f0_4 > lbl_80563B88) var_f7_2 = lbl_80563B88;
        else if (temp_f0_4 > sTimedUiGroupPayloadFloat_80563B90) var_f7_2 = -2.0f * temp_f0_4 * temp_f0_4 * temp_f0_4 + 3.0f * temp_f0_4 * temp_f0_4;
        else var_f7_2 = -2.0f * temp_f0_4 * temp_f0_4 * temp_f0_4 - 3.0f * temp_f0_4 * temp_f0_4;
        temp_r0_3 = *((s32 *) (((u8 *) arg0) + 0xC));
        var_f6_4 = lbl_80563BB0;
        temp_b = lbl_8055F400 + ((float) temp_r0_3);
        temp_f2_6 = lbl_8055F410 + ((float) temp_r0_3);
        var_f29 = temp_f2_6 + (var_f7_2 * (temp_b - temp_f2_6));
        if (temp_f0_4 < lbl_80563BB0) var_f6_4 = lbl_80563BB0;
        else if (temp_f0_4 > lbl_80563B88) var_f6_4 = lbl_80563B88;
        else if (temp_f0_4 > sTimedUiGroupPayloadFloat_80563B90) var_f6_4 = -2.0f * temp_f0_4 * temp_f0_4 * temp_f0_4 + 3.0f * temp_f0_4 * temp_f0_4;
        else var_f6_4 = -2.0f * temp_f0_4 * temp_f0_4 * temp_f0_4 - 3.0f * temp_f0_4 * temp_f0_4;
        temp_r0_4 = *((s32 *) (((u8 *) arg0) + 0x10));
        temp_b = lbl_8055F408 + ((float) temp_r0_4);
        temp_f1_4 = lbl_8055F418 + ((float) temp_r0_4);
        var_f28 = temp_f1_4 + (var_f6_4 * (temp_b - temp_f1_4));
      }
      resetHighlightColor(&sp8);
    }
    else
    {
      sp8 = -0x35BC;
    }
    drawPictureScaled(*((void **) (((u8 *) arg0) + 0x24)), 0x12, color2, var_f31, var_f30, sTimedUiGroupPayloadFloat_80563B90, var_f29, var_f28);
  }
  drawPictureScaled(*((void **) (((u8 *) arg0) + 0x24)), var_r31, color2, sp10, spC, sTimedUiGroupPayloadFloat_80563B90, (float) (*((s32 *) (((u8 *) arg0) + 0xC))), (float) (*((s32 *) (((u8 *) arg0) + 0x10))));
  temp_r3 = *((void **) (((u8 *) arg0) + 0x18));
  {
    char *name = (*(char *(**)(void **)) (((u8 *) (*temp_r3)) + 0xC))(temp_r3);
    drawTextLine(name, *((s32 *) (((u8 *) arg0) + 0x28)), sp8, 0x11, lbl_80563BBC + sp10, lbl_80563BC0 + spC, lbl_80563BC4, sTimedUiGroupPayloadFloat_80563B90, lbl_80563B88);
  }
}
#pragma pop
