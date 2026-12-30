// mroll.cpp — player-info/roll management ("mroll.cpp: get_player_info ...").
// Recovered TU window 0x8023FE20..0x80243460 (see docs/attribution_analysis.md).
// Static-init thunk MRollStaticInit (+ .ctors slot 0x802ED418) remains in
// auto/text_80243410_.c pending a promotion pass.

typedef signed int s32;
typedef unsigned char u8;
typedef int M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((char *)(expr) + (offset)))
#define MROLL_OFF(base, off) ((char *)(base) + (off))
extern int getLocalizedText(void *);
extern void *createRecordCollection(s32);
extern void *memset(void *, int, unsigned int);
extern int boundedSprintf(void *, int, void *, int);
extern void *findRecordByName(void *, s32);
extern void *getVehicleSlotRecord(void *, s32);
extern void *findCarStatsRecord(void *, s32, s32 *, s32);
extern s32 setMenuIconSelectionValue(void *, void *);
extern char lbl_8034287C[];
extern double lbl_80563750;
extern u8 sSelectionResultReady;
extern s32 sSelectionResult;
extern float gZeroF32;
extern char sCarIconArtName[];
extern char kStatLabelFontName[];
extern s32 ArtSetGet(char *, s32, char *, s32);
extern s32 loadFontTexture(char *, char *, s32);
extern char gMRollPlayerSlots[];
extern void *MRollStatLabel_init(void *);
extern void Abend_Panic(char *, ...);
typedef struct Fn241820VT { int pad[3]; int (*isActive)(void *); } Fn241820VT;
typedef struct Fn241820Obj { char pad[0xc]; Fn241820VT *vt; } Fn241820Obj;
typedef int (*Fn241820IsActive)(void *);
/* Mark both MRoll player-info slots empty by writing -1 to each slot's id word. */
void MRoll_clearPlayerSlots(void) {
    register s32 *slotIds = (s32 *)gMRollPlayerSlots;
    *slotIds++ = -1;
    slotIds[3] = -1;
}

s32 MRoll_getActivePlayerCount(void) {
    /* Return how many player slots hold an active (id >= 0) driver. */
    register s32 *slotIds = (s32 *)gMRollPlayerSlots;
    s32 count = 0;
    if (*slotIds++ >= 0) count = 1;
    if (slotIds[3] < 0) return count;
    return count + 1;
}

extern char lbl_803422C0[]; /* "mroll.cpp: get_player_info got bad index %d (there are only %d p..." */

/* g_MRollPlayerSlots (gMRollPlayerSlots): two 0x10-byte player-info slots; slot[0] < 0 means empty. */
typedef struct MRollPlayerSlot {
    s32 id;      /* +0x00 */
    s32 pad1;    /* +0x04 */
    s32 field2;  /* +0x08 */
    s32 field3;  /* +0x0C */
} MRollPlayerSlot;

#pragma scheduling invalid_target
/* Looks up the nth active player-info slot in gMRollPlayerSlots and writes its
 * field2/field3/id through the given out pointers (a null pointer skips that field);
 * panics if fewer than playerIndex + 1 slots are active. */
void MRoll_getPlayerInfo(s32 playerIndex, s32 *outField2, s32 *outField3, s32 *outId) {
    register MRollPlayerSlot *slot = (MRollPlayerSlot *)gMRollPlayerSlots;
    register s32 activeCount = 0;
    register s32 slotIndex = 0;
    for (; slotIndex < 2; slot++, slotIndex++) {
        if (slot->id < 0) continue;
        if (activeCount == playerIndex) {
            if (outField2 != 0) {
                register MRollPlayerSlot *table = (MRollPlayerSlot *)gMRollPlayerSlots;
                table += slotIndex;
                *outField2 = table->field2;
            }
            if (outField3 != 0) {
                register MRollPlayerSlot *table = (MRollPlayerSlot *)gMRollPlayerSlots;
                table += slotIndex;
                *outField3 = table->field3;
            }
            if (outId != 0)
                *outId = ((MRollPlayerSlot *)gMRollPlayerSlots)[slotIndex].id;
            return;
        }
        activeCount++;
    }
    Abend_Panic(lbl_803422C0, playerIndex, activeCount); /* bad index abort */
}

#pragma push
#pragma scheduling on
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" {
void fn_8001880C(void);
void loadCarClassObjects(void);
void CarUIModel_construct(void *, s32);
void *MRollCarIcon_init(void *, s32, s32 *, s32);
void *MRollContainer_init(void *);
void *MRollRecordOption_constructor(void *, s32, void *, void *, void *, void *);
void *MRollMenuItem_constructor(void *, int *, void *);
void MRollMenuItem_addEntry(void *, s32);
void fn_802E317C(char *, s32);
void MRollContainer_setPlayMode(void *, s32);
void setActiveController(s32);
s32 runDescriptorUiFlow(void *, s32, s32, s32);
s32 getInputNibble(void);
void fn_8023D4B8(void);
void freeCarClassObjects(void);
void carStatsShutdown(void);
void __array_delete(void *, void *, s32, s32);
void *MRollStatLabel_deletingDestructor(void *, s32);
s32 releaseArtSet(s32, s32);
void *fn_80255758(void *, s32);
extern char lbl_803425B8[];
extern s32 sMRollEndMenuEntry[];
extern s32 lbl_802FA30C[];
extern u8 sWidescreenFlag;
extern char sMRollRecordOptionVtable[];
extern char sMRollCarIconVtable[];
extern s32 sCarIconIdCounter;
}

struct MRollRecordCol {
    virtual void destroy(s32);
};
struct MRollBaseObj {
    u8 data[0xFC];
    void *sub;
    u8 tail[0x24];
    MRollBaseObj() {
        CarUIModel_construct(this, 0);
    }
    ~MRollBaseObj() {
        fn_80255758(this, -1);
    }
};
struct MRollCarIconCpp {
    u8 base[0xC];
    void *vtable;
    void *secondaryVtable;
    u8 pad14[0x30];
    s32 carIconResource;
    u8 pad48[0x54];
    ~MRollCarIconCpp() {
        s32 lastId;
        vtable = sMRollCarIconVtable;
        secondaryVtable = sMRollCarIconVtable + 0x18;
        lastId = sCarIconIdCounter;
        sCarIconIdCounter = lastId - 1;
        releaseArtSet(carIconResource, lastId);
    }
};
struct MRollContainer {
    s32 header;
    struct { s32 a, b; } pairs[5];
    u8 widgets[5][0x28];
    char texts[5][0x64];
    u8 tail[4];
    ~MRollContainer() {
        __array_delete(widgets, (void *)MRollStatLabel_deletingDestructor, 0x28, 5);
    }
};
struct MRollRecordOpt {
    u8 base[0xC];
    void *vtable;
    u8 pad10[0x14];
    void *records;
    s32 index;
    char name[0x20];
    char recordName[0x20];
    s32 result;
    ~MRollRecordOpt() {
        vtable = sMRollRecordOptionVtable;
        if (records != 0) {
            ((MRollRecordCol *)records)->destroy(1);
        }
    }
};
struct MRollMenuItem {
    u8 pad00[0x34];
    s32 *payload;
    u8 flag;
    char name[0x20];
};
struct MRollPlayerData {
    MRollBaseObj base;
    MRollCarIconCpp carIcon;
    MRollContainer container;
    MRollRecordOpt recordOpt;
    MRollMenuItem menuItem;
    s32 value;
    MRollPlayerData() {}
    MRollPlayerData(char *slot, s32 arg0) {
        MRollCarIcon_init(&carIcon, (s32)(slot + 0xC), &value, (s32)this);
        MRollContainer_init(&container);
        MRollRecordOption_constructor(&recordOpt, (s32)(slot + 4), slot + 8, &carIcon, &container, this);
        MRollMenuItem_constructor(&menuItem, (int *)slot, this);
        MRollMenuItem_addEntry(&menuItem, (s32)&recordOpt);
        MRollMenuItem_addEntry(&menuItem, (s32)&carIcon);
        MRollContainer_setPlayMode(&container, arg0);
    }
    void init(char *slot, s32 arg0) {
        MRollCarIcon_init(&carIcon, (s32)(slot + 0xC), &value, (s32)this);
        MRollContainer_init(&container);
        MRollRecordOption_constructor(&recordOpt, (s32)(slot + 4), slot + 8, &carIcon, &container, this);
        MRollMenuItem_constructor(&menuItem, (int *)slot, this);
        MRollMenuItem_addEntry(&menuItem, (s32)&recordOpt);
        MRollMenuItem_addEntry(&menuItem, (s32)&carIcon);
        MRollContainer_setPlayMode(&container, arg0);
    }
    inline void setup(char *slot, s32 arg0) {
        CarUIModel_construct(&base, 0);
        MRollCarIcon_init(&carIcon, (s32)(slot + 0xC), &value, (s32)this);
        MRollContainer_init(&container);
        MRollRecordOption_constructor(&recordOpt, (s32)(slot + 4), slot + 8, &carIcon, &container, this);
        MRollMenuItem_constructor(&menuItem, (int *)slot, this);
        MRollMenuItem_addEntry(&menuItem, (s32)&recordOpt);
        MRollMenuItem_addEntry(&menuItem, (s32)&carIcon);
        MRollContainer_setPlayMode(&container, arg0);
    }
};
struct MRollTwoPlayers {
    MRollPlayerData p0;
    MRollPlayerData p1;
    MRollTwoPlayers() {}
    MRollTwoPlayers(s32 arg0)
        : p0(gMRollPlayerSlots, arg0), p1(gMRollPlayerSlots + 0x10, arg0) {}
};
struct MRollFocusEntry {
    void *target;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
};
struct MRollJoinLeaveWidget {
    void *vtable;
    u8 pad04[0x10];
    s32 unk14;
    MRollFocusEntry focii[2];
    u8 mode;
    void addFocus(MRollMenuItem *target, s32 a, s32 b, s32 c, s32 d, s32 e) {
        MRollFocusEntry *entry = focii;
        s32 i;
        for (i = 0; i < 2; i++, entry++) {
            if (entry->target == 0) {
                entry->target = target;
                entry->b = b;
                entry->a = a;
                entry->c = c;
                entry->d = d;
                entry->e = e;
                entry->f = 0;
                if (*target->payload < 0) {
                    entry->g = 1;
                    return;
                }
                entry->g = 2;
                return;
            }
        }
        Abend_Panic(lbl_803422C0 + 0x50, 2);
    }
};
struct MRollMenuEntry {
    s32 label;
    s32 type;
    void *value;
    s32 flags;
    s32 id;
    MRollMenuEntry() {}
    MRollMenuEntry(s32 l, s32 t, void *v, s32 f = 0, s32 i = 0) {
        label = l;
        type = t;
        value = v;
        flags = f;
        id = i;
    }
};
struct MRollDialogCfg {
    s32 w[5];
};

extern "C" s32 MRoll_SelectTrucks(s32 arg0) {
    MRollJoinLeaveWidget widget;
    register char *strings = lbl_803422C0;
    MRollFocusEntry *focii;
    MRollFocusEntry *entry;
    s32 i;
    s32 ret;
    s32 running;

    fn_8001880C();
    loadCarClassObjects();
    MRollTwoPlayers players(arg0);

    widget.vtable = lbl_803425B8;
    widget.unk14 = 0;
    memset(widget.focii, 0, sizeof(widget.focii));

    focii = widget.focii;
    entry = focii;
    for (i = 0; i < 2; i++, entry++) {
        if (entry->target == 0) {
            entry->target = &players.p0.menuItem;
            entry->b = 1;
            entry->a = 3;
            entry->c = 5;
            entry->d = 7;
            entry->e = 9;
            entry->f = 0;
            if (*players.p0.menuItem.payload < 0) {
                entry->g = 1;
                goto focus0_done;
            }
            entry->g = 2;
            goto focus0_done;
        }
    }
    Abend_Panic(strings + 0x50, 2);
focus0_done:

    entry = focii;
    for (i = 0; i < 2; i++, entry++) {
        if (entry->target == 0) {
            entry->target = &players.p1.menuItem;
            entry->b = 2;
            entry->a = 4;
            entry->c = 6;
            entry->d = 8;
            entry->e = 10;
            entry->f = 0;
            if (*players.p1.menuItem.payload < 0) {
                entry->g = 1;
                goto focus1_done;
            }
            entry->g = 2;
            goto focus1_done;
        }
    }
    Abend_Panic(strings + 0x50, 2);
focus1_done:
    {
        const MRollMenuEntry endEntry = *(const MRollMenuEntry *)sMRollEndMenuEntry;
        MRollMenuEntry entries[38] = {
            MRollMenuEntry(0, 5, &widget),
            MRollMenuEntry(0, 5, &players.p0.menuItem),
            MRollMenuEntry((s32)(strings + 0x90), 0x13, &players.p0),
            MRollMenuEntry((s32)(strings + 0x90), 3, players.p0.recordOpt.name),
            MRollMenuEntry((s32)(strings + 0x9C), 0x10, 0, (s32)&players.p0.recordOpt),
            MRollMenuEntry((s32)(strings + 0xA8), 5, &players.p0.carIcon.secondaryVtable),
            MRollMenuEntry((s32)(strings + 0xB4), 2, &players.p0.recordOpt.result),
            MRollMenuEntry((s32)(strings + 0xC0), 3, players.p0.menuItem.name),
            MRollMenuEntry((s32)(strings + 0xD0), 5, &players.p0.base.sub),
            MRollMenuEntry((s32)(strings + 0xE0), 3, players.p0.container.texts[0]),
            MRollMenuEntry((s32)(strings + 0xF0), 2, &players.p0.container.pairs[0].b),
            MRollMenuEntry((s32)(strings + 0x100), 3, players.p0.container.texts[1]),
            MRollMenuEntry((s32)(strings + 0x110), 2, &players.p0.container.pairs[1].b),
            MRollMenuEntry((s32)(strings + 0x120), 3, players.p0.container.texts[2]),
            MRollMenuEntry((s32)(strings + 0x130), 2, &players.p0.container.pairs[2].b),
            MRollMenuEntry((s32)(strings + 0x140), 3, players.p0.container.texts[3]),
            MRollMenuEntry((s32)(strings + 0x150), 5, players.p0.container.widgets[3]),
            MRollMenuEntry((s32)(strings + 0x168), 3, players.p0.container.texts[4]),
            MRollMenuEntry((s32)(strings + 0x178), 2, &players.p0.container.pairs[4].b),
            MRollMenuEntry(0, 5, &players.p1.menuItem),
            MRollMenuEntry((s32)(strings + 0x188), 0x13, &players.p1),
            MRollMenuEntry((s32)(strings + 0x188), 3, players.p1.recordOpt.name),
            MRollMenuEntry((s32)(strings + 0x194), 0x10, 0, (s32)&players.p1.recordOpt),
            MRollMenuEntry((s32)(strings + 0x1A0), 5, &players.p1.carIcon.secondaryVtable),
            MRollMenuEntry((s32)(strings + 0x1AC), 2, &players.p1.recordOpt.result),
            MRollMenuEntry((s32)(strings + 0x1B8), 3, players.p1.menuItem.name),
            MRollMenuEntry((s32)(strings + 0x1C8), 5, &players.p1.base.sub),
            MRollMenuEntry((s32)(strings + 0x1D8), 3, players.p1.container.texts[0]),
            MRollMenuEntry((s32)(strings + 0x1E8), 2, &players.p1.container.pairs[0].b),
            MRollMenuEntry((s32)(strings + 0x1F8), 3, players.p1.container.texts[1]),
            MRollMenuEntry((s32)(strings + 0x208), 2, &players.p1.container.pairs[1].b),
            MRollMenuEntry((s32)(strings + 0x218), 3, players.p1.container.texts[2]),
            MRollMenuEntry((s32)(strings + 0x228), 2, &players.p1.container.pairs[2].b),
            MRollMenuEntry((s32)(strings + 0x238), 3, players.p1.container.texts[3]),
            MRollMenuEntry((s32)(strings + 0x248), 5, players.p1.container.widgets[3]),
            MRollMenuEntry((s32)(strings + 0x260), 3, players.p1.container.texts[4]),
            MRollMenuEntry((s32)(strings + 0x270), 2, &players.p1.container.pairs[4].b),
            endEntry
        };
        MRollDialogCfg dialog;

        char *title = strings + 0x290;
        if (sWidescreenFlag != 0) {
            title = strings + 0x280;
        }
        dialog = *(const MRollDialogCfg *)lbl_802FA30C;
        dialog.w[0] = (s32)title;
        ret = 1;
        dialog.w[1] = (s32)entries;
        setActiveController(-1);
        running = 1;
        while (running) {
            s32 res = runDescriptorUiFlow(&dialog, -0x3E7, -0x3E7, 1);
            switch (res) {
            case 0:
                ret = 1;
                running = 0;
                break;
            case 1:
                getInputNibble();
                fn_8023D4B8();
                break;
            case 2:
                ret = 0;
                running = 0;
                break;
            default:
                Abend_Panic(strings + 0x2A0, res);
                break;
            }
        }
        setActiveController(0);
        freeCarClassObjects();
        carStatsShutdown();
        return ret;
    }
}
#pragma pop
extern char sMRollRecordOptionVtable[];
/* CodeWarrior D0 deleting-destructor thunk: free obj via operator delete when deleteIt is set, then return it. */ /* CodeWarrior deleting-destructor helper: when deleteFlag > 0, free a non-null object via operator delete (fn_80128668), then return the object. */ s32 mrollD0Destructor(s32 obj, s32 deleteIt) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (obj != 0 && deleteIt > 0) {
        fn_80128668();
    }
    return obj;
}

/* CodeWarrior deleting-destructor (D0) thunk: free a non-null object through
 * operator delete when the delete flag is positive, then return the object. */
/* Scalar deleting destructor for MRollMenuItem: free the non-null object through the pool allocator when deleteFlag is positive, then return it. */ s32 MRollMenuItem_deletingDestructor(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) fn_80128668();
    return object;
}

/* One player's record (truck) choice, built by MRollRecordOption_constructor and destroyed by MRollRecordOption_deletingDestructor.
   Vtable sMRollRecordOptionVtable sits at +0xC (the shared base covers +0x00..+0x0B: u8 flag,
   s32 id = -1, u8 active).  MRoll_SelectTrucks places two of them, one per player slot
   in g_MRollPlayerSlots (gMRollPlayerSlots). */
typedef struct MRollRecordOption {
    u8 base[0xC];        /* +0x00: shared non-virtual base */
    void *vtable;        /* +0x0C: sMRollRecordOptionVtable */
    void *valueSink;     /* +0x10: written with the record's +0x9C field */
    s32 *desiredId;      /* +0x14: id to select, matched against record+0x4 */
    void *ctx;           /* +0x18: selection context (record, index, name) */
    void *playerInfo;    /* +0x1C: 0x2E8-byte player info block filled from the record */
    void *field20;       /* +0x20: block whose +0xDD is cleared when the result is 0 */
    void *records;       /* +0x24: record collection from createRecordCollection(6); owned, deleted here */
    s32 index;           /* +0x28: index of the selected record */
    char name[0x20];     /* +0x2C: item name */
    char recordName[0x20]; /* +0x4C: record's own name (record+0xC) */
    s32 result;          /* +0x6C: collection getResult(index) */
} MRollRecordOption;

/* One player's car icon on the roll (player-select) screen: built by MRollCarIcon_init
   and destroyed by MRollCarIcon_deletingDestructor.  Like MRollRecordOption it sits behind the
   0xC-byte non-virtual base, so its own vtable is at +0xC and the secondary
   base subobject's at +0x10 (both inside the class's vtable sMRollCarIconVtable;
   MRollCarIcon_deletingDestructorThunk is that secondary's deleting destructor). */
typedef struct MRollCarIcon {
    u8 base[0xC];          /* +0x00: shared non-virtual base (u8 flag, s32 id = -1, u8 active) */
    void *vtable;          /* +0x0C: sMRollCarIconVtable */
    void *secondaryVtable; /* +0x10: sMRollCarIconVtable + 0x18 */
    s32 field14;           /* +0x14 */
    s32 field18;           /* +0x18 */
    s32 field1C;           /* +0x1C */
    s32 field20;           /* +0x20 */
    s32 field24;           /* +0x24 */
    s32 field28;           /* +0x28 */
    s32 value;             /* +0x2C: copy of *valuePtr taken by MRollCarIcon_init */
    s32 *valuePtr;         /* +0x30: the value this icon follows */
    s32 id;                /* +0x34: id the icon was built with */
    s32 field38;           /* +0x38 */
    s32 instanceId;        /* +0x3C: id taken from the next-id counter sCarIconIdCounter */
    s32 field40;           /* +0x40 */
    s32 carIconResource;   /* +0x44: "caricona.art" handle loaded by ArtSetGet */
} MRollCarIcon;

extern int fn_80128668(); /* free(): releases an allocation back to the primary/secondary buffer */
#pragma cplusplus on
/* MRollRecordOption_deletingDestructor - deleting destructor for MRollRecordOption: reinstall this option's vtable, destroy the record collection it owns at +0x24, and free the object itself when shouldFree is set. */
extern "C" void *MRollRecordOption_deletingDestructor(MRollRecordOption *self, s32 shouldFree) {
    class RecordCollection {
    public:
        virtual void destroy(s32 deleteFlag); /* slot 0x8: its deleting destructor */
    };
    void *ownedRecords;
    if (self != 0) {
        ownedRecords = self->records;
        self->vtable = sMRollRecordOptionVtable;
        if (ownedRecords != 0) {
            ((RecordCollection *)ownedRecords)->destroy(1);
        }
        if (shouldFree > 0) {
            ((void (*)(void *))fn_80128668)(self);
        }
    }
    return self;
}
#pragma cplusplus reset
extern char sMRollRecordOptionVtable[];
extern char sMRollCarIconVtable[];
extern s32 sCarIconIdCounter;
extern s32 releaseArtSet(s32, s32);
/* Deleting destructor of a player's MRollCarIcon (the "caricona.art" car icon of
   the roll screen): installs this class's two vtables, hands the id it was given
   back to the next-id counter, releases the car-icon resource owned at +0x44
   and, when deleteFlag > 0, frees the object itself through the game's free(). */
/* Deleting destructor for a player's roll-screen car icon: restore vtables, recycle its id and release the art resource, freeing the object when deleteFlag > 0. */ void *MRollCarIcon_deletingDestructor(MRollCarIcon *self, s32 deleteFlag) {
#define CarIcon_vtable sMRollCarIconVtable /* this class's vtable; the secondary base's is at +0x18 */
#define sNextCarIconId sCarIconIdCounter /* next id handed out by MRollCarIcon_init */
#define Resource_release releaseArtSet /* drops one reference on a loaded resource */
    s32 lastId;
    if (self != 0) {
        self->vtable = CarIcon_vtable;
        self->secondaryVtable = CarIcon_vtable + 0x18;
        lastId = sNextCarIconId;
        sNextCarIconId = lastId - 1;
        Resource_release(self->carIconResource, lastId);
        if (deleteFlag > 0) fn_80128668(self); /* free() */
    }
    return self;
#undef CarIcon_vtable
#undef sNextCarIconId
#undef Resource_release
}

extern char lbl_80342734[];
extern s32 releaseFontBlock(s32, s32);
#define sMRollStatLabelVtable lbl_80342734
#define Font_release releaseFontBlock
#define Memory_free fn_80128668

enum {
    MROLL_STAT_FONT_OFFSET      = 0x18,
    MROLL_STAT_RANK_OFFSET      = 0x1C,
    MROLL_STAT_FLAG_OFFSET      = 0x20,
    MROLL_STAT_VALUE_PTR_OFFSET = 0x24
};
/* Deleting destructor for a UI car stat label: reinstalls its vtable, clears its value pointer/flag, releases its font, and frees the object when requested. */
void *MRollStatLabel_deletingDestructor(void *thisLabel, s32 shouldFree) {
    s32 zeroValue = 0;
    if (thisLabel != 0) {
        *(s32 *)((char *)thisLabel + MROLL_STAT_VALUE_PTR_OFFSET) = zeroValue;
        *(void **)thisLabel = sMRollStatLabelVtable;
        *(s32 *)((char *)thisLabel + MROLL_STAT_FLAG_OFFSET) = zeroValue;
        Font_release(*(s32 *)((char *)thisLabel + MROLL_STAT_FONT_OFFSET), (s32)sMRollStatLabelVtable);
        *(s32 *)((char *)thisLabel + MROLL_STAT_FONT_OFFSET) = zeroValue;
        if (shouldFree > 0) Memory_free(thisLabel);
    }
    return thisLabel;
}

/* Store the play-mode flag (MRoll_SelectTrucks arg: 1 single, runMultiplayerLoop multi) in the panel's tail byte at +0x2E8; stat widgets read it when drawing. */ void MRollContainer_setPlayMode(void *panel, s32 mode) {
    /* Set the signed 8-bit field at offset 0x2E8 of a menu/UI object. */
    *(signed char *)((char *)panel + 0x2E8) = (signed char)mode;
}

/* Append `entryId` to the MRollMenuItem's entry list, then refresh every item's
 * selected flag and displayed value from the menu's shared payload. */
void MRollMenuItem_addEntry(void *menu, s32 entryId) {
    void *item;
    s32 count = *(s32 *)((char *)menu + 0x2C);
    s32 index;
    s32 value;
    char *entryCursor = (char *)menu;
    s32 isSelected;
    *(s32 *)((char *)menu + 0x18 + count * 4) = entryId;
    *(s32 *)((char *)menu + 0x2C) = count + 1;
    for (index = 0; index < *(s32 *)((char *)menu + 0x2C);) {
        value = **(s32 **)((char *)menu + 0x34);
        isSelected = *(u8 *)((char *)menu + 0x38) != 0 && index == *(s32 *)((char *)menu + 0x30);
        item = *(void **)(entryCursor + 0x18);
        entryCursor += 4;
        index++;
        *(u8 *)item = isSelected;
        *(s32 *)((char *)item + 4) = value;
    }
}

#pragma scheduling invalid_target
/* Construct an MRoll menu item: bind its vtable, owner and followed value, copy the empty or controller-socket name, then refresh every entry's selected flag and displayed value. */ void *MRollMenuItem_constructor(void *menuItemOut, int *valuePtr, void *ownerObj) {
    extern unsigned char *getControllerSocketName(int);
    extern char lbl_80342650[];
    extern char lbl_8055BD60;
#define gMRollMenuItemVtable lbl_80342650
#define gMRollEmptyName      lbl_8055BD60
    struct Constructor {
        void *vtable;
        u8 pad4[0x10];
        int field14;
        void *entries[4];
        void *owner;
        int count;
        int selected;
        int *payload;
        u8 active;
        char name[0x20];
    };
    struct Constructor *item = (struct Constructor *)menuItemOut;
    int index;

    /* Constructs a menu item: binds its vtable, owner and value pointer, copies the default or value-indexed name, and refreshes each entry's selected flag and displayed value. */
    item->vtable = gMRollMenuItemVtable;
    {
        char *nameSource;
        int remaining;
        char *nameDest = item->name;
        item->owner = ownerObj;
        item->field14 = 0;
        item->count = 0;
        item->selected = 0;
        item->payload = valuePtr;
        item->active = 1;
        remaining = 0x20;
        nameSource = &gMRollEmptyName;
        while ((signed char)(*nameDest++ = *nameSource++) != 0) {
            if (--remaining <= 0) {
                nameDest[-1] = 0;
                break;
            }
        }
    }
    *(int *)((unsigned char *)item->owner + 0xD8) = *item->payload;
    if (*item->payload < 0) {
        char *nameSource = &gMRollEmptyName;
        int remaining = 0x20;
        char *nameDest = item->name;
        while ((signed char)(*nameDest++ = *nameSource++) != 0) {
            if (--remaining <= 0) {
                nameDest[-1] = 0;
                break;
            }
        }
    } else {
        char *nameSource = (char *)getControllerSocketName(*item->payload);
        int remaining = 0x20;
        char *nameDest = item->name;
        while ((signed char)(*nameDest++ = *nameSource++) != 0) {
            if (--remaining <= 0) {
                nameDest[-1] = 0;
                break;
            }
        }
    }
    {
        void *entryItem;
        int isSelected;
        int currentValue;
        register void **entryCursor = (void **)item;
        index = 0;
        while (index < item->count) {
            currentValue = *item->payload;
            isSelected = item->active != 0 && index == item->selected;
            entryItem = entryCursor[6];
            entryCursor++;
            index++;
            *(u8 *)entryItem = isSelected;
            *(int *)((char *)entryItem + 4) = currentValue;
        }
    }
    return item;
#undef gMRollEmptyName
#undef gMRollMenuItemVtable
}
#pragma cplusplus on
struct MRollInfoPair {
    s32 a, b;
};
struct MRollInfoHeader {
    s32 header;
    MRollInfoPair pairs[5];
};
struct MRollRecordCollection {
    virtual s32 f0() = 0;
    virtual s32 f1() = 0;
    virtual s32 f2() = 0;
    virtual s32 getCount() = 0;
    virtual void *getItem(s32) = 0;
    virtual s32 getResult(s32) = 0;
    virtual void f8() = 0;
    virtual void f9() = 0;
    virtual void f10() = 0;
    virtual void f11() = 0;
    virtual void f12() = 0;
    virtual void f13() = 0;
    virtual void f14() = 0;
    virtual void f15() = 0;
    virtual void f16() = 0;
    virtual void f17() = 0;
    virtual void f18() = 0;
    virtual void f19() = 0;
    virtual void f20() = 0;
    virtual void f21() = 0;
    virtual void f22() = 0;
    virtual void f23() = 0;
    virtual void draw(s32, void *, void *) = 0;
};
/* View of a player's MRollCarIcon as used by MRollRecordOption_constructor:
   the selected record, its index, the value pointer/id/instance fields and
   the icon's 0x40-byte name live at +0x28..+0x9B. */
struct MRollCarIconCtx {
    u8 pad00[0x28];
    void *record;
    s32 idx;
    s32 *field30;
    void **field34;
    void *field38;
    s32 field3C;
    u8 pad40[8];
    s32 field48;
    float field4C;
    float field50;
    u8 pad54[8];
    char name5C[0x40];
};
/* View of a player's MRollContainer (player-info panel): 0x2C-byte header of
   five 8-byte pairs, five 0x28-byte stat widgets, five 0x64-byte texts. */
struct MRollInfoPanel {
    MRollInfoHeader info;
    u8 widgets[5][0x28];
    char texts[5][0x64];
    u8 tail2E8[4];
};
/* Store the selected record in the car-icon context, clamp its index to the
   record's entry count, and rebuild the icon's name from the record's entry
   list; publishes the index through field30 and seeds the icon's anim fields. */
static inline void MRollCarIcon_applyRecord(MRollCarIconCtx *ctx, void *record) {
    if (ctx->record != 0) {
        s32 savedIdx = ctx->idx;
        void *sub = getVehicleSlotRecord(ctx->record, ctx->field3C);
        *(s32 *)((u8 *)sub + 4) = savedIdx;
    }
    ctx->record = record;
    s32 curIdx = ctx->idx;
    if (*(s32 *)((u8 *)record + 0x98) - 1 < curIdx) {
        curIdx = *(s32 *)((u8 *)record + 0x98) - 1;
    }
    ctx->idx = curIdx;

    s32 idx = *(s32 *)((u8 *)getVehicleSlotRecord(ctx->record, ctx->field3C) + 4);
    ctx->idx = idx;
    ctx->name5C[0] = 0;
    if (idx >= 0 && idx < *(s32 *)((u8 *)ctx->record + 0x98)) {
        void *val = *(void **)((u8 *)ctx->record + 0x64 + idx * 4);
        *ctx->field34 = val;
        setMenuIconSelectionValue(ctx->field38, val);
        ((int (*)(void *, int, void *, ...))boundedSprintf)(
            ctx->name5C, 0x40, lbl_8034287C,
            ctx->idx + 1);
        {
            char *src = (char *)getLocalizedText((s32 *)ctx->name5C);
            char *dst = ctx->name5C;
            s32 n = 0x40;
            while ((*dst++ = *src++) != 0) {
                if (--n <= 0) {
                    dst[-1] = 0;
                    break;
                }
            }
        }
    }

    *ctx->field30 = ctx->idx;
    ctx->field48 = -0xFA;
    ctx->field4C = (float)ctx->idx;
    ctx->field50 = (float)ctx->idx;
}
/* Copy the info named itemName into the player-info panel: the 0x2C-byte
   header of five pairs, each pair's text into its 0x64-byte slot, and a draw
   of every stat widget; clears the panel when the item is unknown. */
static inline void MRollContainer_showInfo(MRollInfoPanel *infoDst, char *itemName) {
    void *info = ((void *(*)(void *))findCarStatsRecord)(itemName);
    if (info != 0) {
        infoDst->info = *(MRollInfoHeader *)info;

        for (s32 i = 0; i < 5; i++) {
            char *src = (char *)infoDst->info.pairs[i].a;
            if (src != 0) {
                char *dst = infoDst->texts[i];
                s32 n = 0x64;
                while ((*dst++ = *src++) != 0) {
                    if (--n <= 0) {
                        dst[-1] = 0;
                        break;
                    }
                }
            } else {
                infoDst->texts[i][0] = 0;
            }
            ((MRollRecordCollection *)infoDst->widgets[i])->draw(i, &infoDst->info.pairs[i].b, infoDst->tail2E8);
        }
    } else {
        memset(infoDst, 0, 0x2C);
        infoDst->texts[0][0] = 0;
        infoDst->texts[1][0] = 0;
        infoDst->texts[2][0] = 0;
        infoDst->texts[3][0] = 0;
        infoDst->texts[4][0] = 0;
    }
}
/* Builds a player's record (truck) choice option: installs the class vtable,
   builds the record collection (createRecordCollection(6)), selects the entry whose record
   id matches *desiredId, copies the item name and the record's own name into
   name/recordName, stores the collection result (setting playerData+0xDD when
   it is 0) and refreshes the car-icon context and the player-info panel.
   Returns the option object. */
/* Build a player's record-choice option: create the 6-entry record collection, select the record matching *desiredId, copy item/record names, store the result, refresh car-icon context and info panel. */ extern "C" void *MRollRecordOption_constructor(void *selfObj, s32 valueSinkPtr, void *desiredIdObj, void *ctxObj, void *infoDstObj, void *playerDataObj) {
    struct SelfObj {
        u8 flag;                  /* +0x00 */
        s32 id;                   /* +0x04: -1 until a record is selected */
        u8 active;                /* +0x08: 1 once the collection exists */
        void *vtable;             /* +0x0C: sMRollRecordOptionVtable */
        s32 *valueSink;           /* +0x10: written with the record's +0x9C field */
        s32 *desiredId;           /* +0x14: id to select, matched against record+0x4 */
        MRollCarIconCtx *ctx;     /* +0x18: car-icon selection context */
        MRollInfoPanel *infoDst;  /* +0x1C: player-info panel filled from the record */
        u8 *playerData;           /* +0x20: +0xDD set when the result is 0 */
        MRollRecordCollection *col; /* +0x24: record collection from createRecordCollection(6) */
        s32 index;                /* +0x28: index of the selected record */
        char name[0x20];          /* +0x2C: item name */
        char recordName[0x20];    /* +0x4C: record's own name (record+0xC) */
        s32 result;               /* +0x6C: collection getResult(index) */
    };

    s32 count, entryIndex, selectedIndex;
    s32 *desiredId;
    SelfObj *self;

    self = (SelfObj *)selfObj;
    desiredId = (s32 *)desiredIdObj;
    self->valueSink = (s32 *)valueSinkPtr;
    self->id = -1;
    self->flag = 0;
    self->active = 0;
    self->vtable = sMRollRecordOptionVtable;
    self->desiredId = desiredId;
    self->ctx = (MRollCarIconCtx *)ctxObj;
    self->infoDst = (MRollInfoPanel *)infoDstObj;
    self->playerData = (u8 *)playerDataObj;
    self->col = (MRollRecordCollection *)createRecordCollection(6);
    self->active = 1;
    self->index = 0;

    /* Find the entry whose record id equals the desired id. */
    count = self->col->getCount();
    entryIndex = 0;
    while (entryIndex < count) {
        void *item = self->col->getItem(entryIndex);
        void *record = findRecordByName(item, 0);
        if (*(s32 *)((u8 *)record + 4) == *desiredId) {
            self->index = entryIndex;
            break;
        }
        entryIndex++;
    }

    selectedIndex = self->index;
    if (selectedIndex >= 0 && selectedIndex < self->col->getCount()) {
        void *item = self->col->getItem(selectedIndex);
        void *record = findRecordByName(item, 0);
        u8 *recordBytes = (u8 *)record;
        *self->desiredId = *(s32 *)(recordBytes + 4);
        *self->valueSink = *(s32 *)(recordBytes + 0x9C);

        {
            s32 n = 0x20;
            char *dst = self->name;
            char *src = (char *)item;
            while ((*dst++ = *src++) != 0) {
                if (--n <= 0) {
                    dst[-1] = 0;
                    break;
                }
            }
        }

        {
            char *src = (char *)record + 0xC;
            s32 n = 0x20;
            char *dst = self->recordName;
            while ((*dst++ = *src++) != 0) {
                if (--n <= 0) {
                    dst[-1] = 0;
                    break;
                }
            }
        }

        self->result = self->col->getResult(self->index);
        *(bool *)(self->playerData + 0xDD) = (self->result == 0);

        MRollCarIcon_applyRecord(self->ctx, record);
        MRollContainer_showInfo(self->infoDst, self->name);
    }

    return self;
}
#pragma cplusplus reset

extern void fn_8002F53C(void *, void *, void *, s32, s32);
extern void *memset(void *, int, unsigned int);
/* Set a stat label's one-based display rank, value pointer and flag for drawing. */
/* Set a stat label's one-based display rank, value pointer and flag for drawing. */ void MRollStatLabel_setDisplayData(void *label, s32 rankIndex, s32 valuePtr, s32 flag) {
    *(s32 *)((u8 *)label + MROLL_STAT_VALUE_PTR_OFFSET) = valuePtr;
    *(s32 *)((u8 *)label + MROLL_STAT_RANK_OFFSET) = rankIndex + 1;
    *(s32 *)((u8 *)label + MROLL_STAT_FLAG_OFFSET) = flag;
}

/* Constructs an MRollContainer's five stat-label widgets (0x28 bytes each at +0x2C), zeroes the 0x2C-byte header/pair block, and clears the leading flag byte of each of the five 0x64-byte text blocks. */
void *MRollContainer_init(void *container) {
    fn_8002F53C((u8 *)container + 0x2C, MRollStatLabel_init, MRollStatLabel_deletingDestructor, 0x28, 5);
    memset(container, 0, 0x2C);
    *(u8 *)((u8 *)container + 0xF4) = 0;
    *(u8 *)((u8 *)container + 0x158) = 0;
    *(u8 *)((u8 *)container + 0x1BC) = 0;
    *(u8 *)((u8 *)container + 0x220) = 0;
    *(u8 *)((u8 *)container + 0x284) = 0;
    return container;
}

/* Initializes an MRoll stat label with its vtable, default fields, and the uifnt_o.gtx font resource. */
void *MRollStatLabel_init(void *statLabel) {
    s32 zero = 0;
    s32 minusOne = -1;
    *(void **)statLabel = sMRollStatLabelVtable;
    *(s32 *)((u8 *)statLabel + 0x14) = zero;
    *(s32 *)((u8 *)statLabel + 0x1C) = minusOne;
    *(s32 *)((u8 *)statLabel + MROLL_STAT_VALUE_PTR_OFFSET) = zero;
    *(s32 *)((u8 *)statLabel + MROLL_STAT_FLAG_OFFSET) = zero;
    *(s32 *)((u8 *)statLabel + MROLL_STAT_FONT_OFFSET) = ((s32 (*)(char *))loadFontTexture)(kStatLabelFontName);
    return statLabel;
}

/* Construct one player's roll-screen car icon: install the class's two vtables and the
   shared base fields, copy *valuePtr, remember the id and the owning MRollPlayerData,
   take the next instance id from sCarIconIdCounter, load the "caricona.art" art set
   through ArtSetGet and zero the icon's float fields. */
void *MRollCarIcon_init(void *icon, s32 id, s32 *valuePtr, s32 owner) {
    s32 nextId;
    s32 resource;
    float zero;

    *(void **)((u8 *)icon + 0xC) = sMRollCarIconVtable;
    *(s32 *)((u8 *)icon + 4) = -1;
    *(u8 *)icon = 0;
    *((u8 *)icon + 8) = 1;
    *(s32 *)((u8 *)icon + 0x24) = 0;
    *(void **)((u8 *)icon + 0x10) = sMRollCarIconVtable + 0x18;
    *(s32 *)((u8 *)icon + 0x28) = 0;
    *(s32 *)((u8 *)icon + 0x2C) = *valuePtr;
    *(s32 **)((u8 *)icon + 0x30) = valuePtr;
    *(s32 *)((u8 *)icon + 0x34) = id;
    *(s32 *)((u8 *)icon + 0x38) = owner;

    nextId = sCarIconIdCounter;
    *(s32 *)((u8 *)icon + 0x3C) = nextId;
    sCarIconIdCounter = nextId + 1;

    resource = ((s32 (*)(char *))ArtSetGet)(sCarIconArtName);
    zero = gZeroF32;
    *(s32 *)((u8 *)icon + 0x44) = resource;
    *(float *)((u8 *)icon + 0x58) = zero;
    *(float *)((u8 *)icon + 0x54) = zero;
    *(u8 *)((u8 *)icon + 0x5C) = 0;

    return icon;
}

/* If a pending result flag is set, copy its value to outResult and return 1; otherwise return 0. */
/* MRoll getter: if a pending selection result is queued (flag sSelectionResultReady), copy its code from sSelectionResult into outResult and return 1; otherwise return 0. */ s32 MRoll_getPendingResult(s32 *outResult) {
    if (sSelectionResultReady != 0) {
        *outResult = sSelectionResult;
        return 1;
    }
    return 0;
}

#pragma dont_inline on
extern void MRoll_clearPlayerSlots(void);
/* Non-inlined wrapper that tail-calls MRoll_clearPlayerSlots to reset the
 * mroll player slots (gMRollPlayerSlots) to -1 before truck selection. */
/* Reset the mroll player slots to -1 (empty) before truck selection; tail-calls MRoll_clearPlayerSlots. */ void MRoll_Reset(void) { MRoll_clearPlayerSlots(); }
#pragma dont_inline reset

#pragma dont_inline on
extern s32 MRoll_getActivePlayerCount(void);
/* Non-inlined wrapper that tail-calls the active-driver-slot counter;
 * the returned count drives the caller's per-driver refresh loop. */
s32 MRoll_getActivePlayerCountWrapper(void) {
    return MRoll_getActivePlayerCount();
}
#pragma dont_inline reset

extern void MRoll_getPlayerInfo();
/* Wrapper over MRoll_getPlayerInfo: fetch the mroll params for the driver at driverIndex. */
void MRoll_getDriverInfo(s32 driverIndex, s32 *outField2, s32 *outField3, s32 *outId) {
    MRoll_getPlayerInfo(driverIndex, outField2, outField3, outId);
}

#pragma dont_inline MRollBothControllersReady
/* Return nonzero when both player controller ports (0 and 1) report connected. */
s32 MRollBothControllersReady(void) {
    s32 ready;
    ready = 0;
    if ((RjoyIsPadConnected(0) != 0) && (RjoyIsPadConnected(1) != 0)) {
        ready = 1;
    }
    return ready;
}

extern u8 sSelectionResultReady;
extern s32 sSelectionResult;
extern float gZeroF32;
extern char sCarIconArtName[];
extern char kStatLabelFontName[];
s32 ArtSetGet(char *, s32, char *, s32);
s32 loadFontTexture(char *, char *, s32);
/* Unused no-op stub in the mroll (player-info/roll) module; this build leaves it empty. */
/* Unused empty stub in the mroll module; this build links it as a bare blr. */ void MRoll_noopStub(void) {
}

/* Unused no-op stub in the mroll (player-info/roll) module; this build leaves it empty. */
/* Unused no-op stub in the mroll module; this build leaves it empty. */ void MRoll_unusedStub(void) {
}

extern int screenToCentered(float *, float *, int, int);
extern int boundedSprintf(void *, int, void *, int);
extern int getLocalizedText(void *);
extern int drawTextLine(int, int, int, float, float, float, float, float);
extern int gStatTierThresholds[3];
extern char msgKeyCarStatText[];
extern float lbl_8056375C, lbl_80563760, lbl_80563764;
#pragma processor 750
/* Draw an MRoll car-stat label: derive a 0..3 tier from the stat value at
 * +0x24 against the thresholds, format the localized message key
 * "UICar:STAT_%i_TEXT_%i" from the label's rank and tier, pick the flag-driven
 * style and scale, then draw the localized text at the label's screen position.
 * Labels with a negative rank (+0x1C) are skipped. */
/* Draw an MRoll car-stat label: tier 0..3 from the stat value vs gStatTierThresholds, format the "UICar:STAT_%i_TEXT_%i" key from rank and tier, then draw the localized text at the label's screen position. */ void MRoll_drawCarStatLabel(void *statLabel) {
    char msgKey[0x1E];
    float centeredX, centeredY;
    int tier;
    float textScale;
    int style;
    int localizedText;
    int *tierThresholds;
    volatile int *valuePtr;
    int statValue;

    screenToCentered(&centeredX, &centeredY, *(int *)((char *)statLabel + 4), *(int *)((char *)statLabel + 8));
    if (*(int *)((char *)statLabel + 0x1C) >= 0) {
        valuePtr = *(volatile int * volatile *)((char *)statLabel + MROLL_STAT_VALUE_PTR_OFFSET);
        tierThresholds = gStatTierThresholds;
        statValue = *valuePtr;
        tier = 0;
        if (statValue != 0 && statValue >= tierThresholds[0])
            tier = 1;
        valuePtr = *(volatile int * volatile *)((char *)statLabel + MROLL_STAT_VALUE_PTR_OFFSET);
        statValue = *valuePtr;
        if (statValue != 0 && statValue >= tierThresholds[1])
            tier = 2;
        valuePtr = *(volatile int * volatile *)((char *)statLabel + MROLL_STAT_VALUE_PTR_OFFSET);
        statValue = *valuePtr;
        if (statValue != 0 && statValue >= tierThresholds[2])
            tier = 3;
        ((int (*)(void *, int, void *, ...))boundedSprintf)(msgKey, 0x1E, msgKeyCarStatText, *(int *)((char *)statLabel + 0x1C), tier);
        textScale = lbl_8056375C;
        style = 0xA;
        if (*(unsigned char *)*(void **)((char *)statLabel + MROLL_STAT_FLAG_OFFSET)) {
            textScale = lbl_80563760;
            style = 9;
        }
        localizedText = getLocalizedText(msgKey);
        ((int (*)(int, int, int, int, float, float, float, float, float))drawTextLine)(localizedText, *(int *)((char *)statLabel + MROLL_STAT_FONT_OFFSET), -0x100, style, centeredX, centeredY, textScale, gZeroF32, lbl_80563764);
    }
}
#pragma processor reset
extern void suppressUiKeySound(void);
extern int playUiSound(int);
extern float getActiveTimeSeconds();
extern float lbl_80563764, lbl_80563768, lbl_8056376C, lbl_80563770;
extern float lbl_80563774, lbl_80563778, lbl_8056377C;
#pragma push
#pragma scheduling on
#pragma cplusplus on
struct MRollSelectorBase {
    u8 pad00[0xC];
};
struct MRollSelector : MRollSelectorBase {
    virtual void v0();
    virtual s32 v1();
    virtual s32 v2();
};
extern "C" s32 fn_80241354(void *arg0, s32 arg1)
{
  char *base = (char *) arg0;
  s32 direction = arg1;
  s32 active = 0;
  void *child;
  int count;
  int index;
  int frame;
  int boundary;
  int result;
  result = ((MRollSelector *) arg0)->v2();
  if (result != 0)
  {
    active = 1;
    switch (direction)
    {
      case 0x127:
      {
        index = (*((int *) (base + 0x2C))) + 1;
        *((int *) (base + 0x2C)) = index;
        count = *((int *) (((char *) (*((void **) (base + 0x28)))) + 0x98));
        boundary = 0;
        if (index >= count)
        {
          *((int *) (base + 0x2C)) = count - 1;
          boundary = 1;
        }
        if (boundary != 0)
        {
          suppressUiKeySound();
          playUiSound(1);
          goto done;
        }
        if ((*((void **) (base + 0x28))) != 0)
        {
          index = *((volatile int *) (base + 0x2C));
          child = getVehicleSlotRecord(*((void **) (base + 0x28)), *((int *) (base + 0x3C)));
          *((int *) (((char *) child) + 4)) = index;
        }
        index = *((int *) (base + 0x2C));
        *((signed char *) (base + 0x5C)) = 0;
        if ((index >= 0) && (index < (*((int *) (((char *) (*((void **) (base + 0x28)))) + 0x98)))))
        {
          char c;
          int n;
          char *dst;
          char *src;
          child = *((void **) ((((char *) (*((void **) (base + 0x28)))) + 0x64) + (index * 4)));
          *(*((void ***) (base + 0x34))) = child;
          setMenuIconSelectionValue(*((void **) (base + 0x38)), child);
          ((int (*)(void *, int, char *, ...)) boundedSprintf)(base + 0x5C, 0x40, lbl_8034287C, (*((int *) (base + 0x2C))) + 1);
          src = (char *) getLocalizedText(base + 0x5C);
          dst = base + 0x5C;
          n = 0x40;
          goto copy_body_forward;
          copy_check_forward:
          if ((--n) <= 0)
          {
            dst[-1] = 0;
            goto copy_done_forward;
          }

          copy_body_forward:
          c = *(src++);

          *(dst++) = c;
          if (((signed char) c) != 0)
          {
            goto copy_check_forward;
          }
          copy_done_forward:
          ;
        }
        **((int **) (base + 0x30)) = *((int *) (base + 0x2C));
        frame = (int) (getActiveTimeSeconds() * 1000.0f);
        float temp = ((float) (frame - (*((int *) (base + 0x48))))) / 250.0f;
        float t = (1.0f < temp) ? (1.0f) : (temp);
        t = (t > 0.0f) ? (t) : (0.0f);
        float curve = (t < -1.0f) ? (-1.0f) : ((t > 1.0f) ? (1.0f) : ((t > 0.0f) ? ((t * ((-2.0f * t) * t)) + ((3.0f * t) * t)) : ((t * ((-2.0f * t) * t)) - ((3.0f * t) * t))));
        *((int *) (base + 0x48)) = frame;
        float end = *((float *) (base + 0x50));
        float start = *((float *) (base + 0x4C));
        *((float *) (base + 0x4C)) = start + (curve * (end - start));
        *((float *) (base + 0x50)) = (float) (*((int *) (base + 0x2C)));
        *((float *) (base + 0x58)) = 5.0f;
        break;
      }

      case 0x125:
      {
        index = (*((int *) (base + 0x2C))) - 1;
        *((int *) (base + 0x2C)) = index;
        boundary = 0;
        if (index < 0)
        {
          *((int *) (base + 0x2C)) = 0;
          boundary = 1;
        }
        if (boundary != 0)
        {
          suppressUiKeySound();
          playUiSound(1);
          goto done;
        }
        if ((*((void **) (base + 0x28))) != 0)
        {
          index = *((volatile int *) (base + 0x2C));
          child = getVehicleSlotRecord(*((void **) (base + 0x28)), *((int *) (base + 0x3C)));
          *((int *) (((char *) child) + 4)) = index;
        }
        index = *((int *) (base + 0x2C));
        *((signed char *) (base + 0x5C)) = 0;
        if ((index >= 0) && (index < (*((int *) (((char *) (*((void **) (base + 0x28)))) + 0x98)))))
        {
          char c;
          int n;
          char *dst;
          char *src;
          child = *((void **) ((((char *) (*((void **) (base + 0x28)))) + 0x64) + (index * 4)));
          *(*((void ***) (base + 0x34))) = child;
          setMenuIconSelectionValue(*((void **) (base + 0x38)), child);
          ((int (*)(void *, int, char *, ...)) boundedSprintf)(base + 0x5C, 0x40, lbl_8034287C, (*((int *) (base + 0x2C))) + 1);
          src = (char *) getLocalizedText(base + 0x5C);
          dst = base + 0x5C;
          n = 0x40;
          goto copy_body_backward;
          copy_check_backward:
          if ((--n) <= 0)
          {
            dst[-1] = 0;
            goto copy_done_backward;
          }

          copy_body_backward:
          c = *(src++);

          *(dst++) = c;
          if (((signed char) c) != 0)
          {
            goto copy_check_backward;
          }
          copy_done_backward:
          ;
        }
        **((int **) (base + 0x30)) = *((int *) (base + 0x2C));
        frame = (int) (getActiveTimeSeconds() * 1000.0f);
        float temp = ((float) (frame - (*((int *) (base + 0x48))))) / 250.0f;
        float t = (1.0f < temp) ? (1.0f) : (temp);
        t = (t > 0.0f) ? (t) : (0.0f);
        float curve = (t < -1.0f) ? (-1.0f) : ((t > 1.0f) ? (1.0f) : ((t > 0.0f) ? ((t * ((-2.0f * t) * t)) + ((3.0f * t) * t)) : ((t * ((-2.0f * t) * t)) - ((3.0f * t) * t))));
        *((int *) (base + 0x48)) = frame;
        float end = *((float *) (base + 0x50));
        float start = *((float *) (base + 0x4C));
        *((float *) (base + 0x4C)) = start + (curve * (end - start));
        *((float *) (base + 0x50)) = (float) (*((int *) (base + 0x2C)));
        *((float *) (base + 0x54)) = 5.0f;
        break;
      }

      default:

      case 0x126:
        active = 0;
        break;

    }

  }
  done:
  return active;
}
#pragma pop
extern float lbl_80563780, lbl_80563784, lbl_80563788, lbl_8056378C, lbl_80563790, lbl_80563794;
extern float getActiveTimeSeconds();
extern void drawPictureScaled(int, int, unsigned, float, float, float, float, float);
extern void gxDrawPictureQuad(int, int, unsigned, float, float, float, float, float, float, float, float);
extern s32 getMenuArrowArtSet(s32);
extern float getPictureHeight(s32, s32);
extern float getPictureWidth(s32, s32);
extern void drawPicture(s32, s32, float, float, float);
extern void drawStyledText(int, void *, int, int, float, float, float, float, float, float, float, float);
#pragma push
#pragma scheduling on
#pragma cplusplus on
extern "C" void renderMrollStrip(void *arg0) {
    char *self = (char *)arg0;
    float sx, sy;
    if (*(int *)(self + 0x28) != 0 && ((Fn241820Obj *)self)->vt->isActive(self) != 0) {
        float k255, k03, k07, zero, one, half, w, h, cw, base;
        float t, c, f4c;
        int i;
        screenToCentered(&sx, &sy, *(int *)(self + 0x14), *(int *)(self + 0x18));
        w = (float)*(int *)(self + 0x1c);
        h = (float)*(int *)(self + 0x20);
        cw = w / lbl_80563780;
        t = (float)((int)(lbl_80563768 * getActiveTimeSeconds()) - *(int *)(self + 0x48)) / lbl_8056376C;
        t = (lbl_80563764 < t) ? lbl_80563764 : t;
        t = (t > gZeroF32) ? t : gZeroF32;
        c = (t < lbl_80563770) ? lbl_80563770 : ((t > lbl_80563764) ? lbl_80563764 : ((t > gZeroF32) ? (t * ((lbl_80563774 * t) * t) + (lbl_80563778 * t) * t) : (t * ((lbl_80563774 * t) * t) - (lbl_80563778 * t) * t)));
        f4c = *(float *)(self + 0x4c);
        half = lbl_80563784;
        zero = gZeroF32;
        one = lbl_80563764;
        k07 = lbl_8056378C;
        k03 = lbl_80563788;
        k255 = lbl_80563790;
        base = ((sx + w * half) - cw * half) - cw * (f4c + c * (*(float *)(self + 0x50) - f4c));
        for (i = 0; i < *(int *)(*(char **)(self + 0x28) + 0x98); i++) {
            float x = base + (float)i * cw;
            if (x + cw > sx && x < sx + w) {
                unsigned col, white;
                int a;
                float v;
                v = (x + cw * half) - sx;
                if (v > w * half) v = w - v;
                v = (v - zero) / (w * half - zero);
                if (one < v) v = one;
                v = (v > zero) ? v : zero;
                a = (int)(k255 * (k03 + v * k07));
                col = *(unsigned *)(*(char **)(self + 0x28) + i * 4 + 0x64);
                white = (a << 24) | 0xFFFFFF;
                col = (col & 0xFFFFFF) | (a << 24);
                if (x > sx && x + cw < sx + w) {
                    drawPictureScaled(*(int *)(self + 0x44), 3, col, x, sy, gZeroF32, cw, h);
                    drawPictureScaled(*(int *)(self + 0x44), 6, white, x, sy, gZeroF32, cw, h);
                } else if (x > sx) {
                    float p = cw - ((x + cw) - (sx + w));
                    float q = p / cw;
                    gxDrawPictureQuad(*(int *)(self + 0x44), 3, col, x, sy, p, h, gZeroF32, gZeroF32, q, lbl_80563764);
                    gxDrawPictureQuad(*(int *)(self + 0x44), 6, white, x, sy, p, h, gZeroF32, gZeroF32, q, lbl_80563764);
                } else {
                    float p = cw - (sx - x);
                    float q = (cw - p) / cw;
                    gxDrawPictureQuad(*(int *)(self + 0x44), 3, col, sx, sy, p, h, q, gZeroF32, lbl_80563764, lbl_80563764);
                    gxDrawPictureQuad(*(int *)(self + 0x44), 6, white, sx, sy, p, h, q, gZeroF32, lbl_80563764, lbl_80563764);
                }
            }
        }
        if (((Fn241820Obj *)self)->vt->isActive(self) != 0) {
            if (*(int *)(self + 0x2c) > 0) {
                s32 o = getMenuArrowArtSet(0);
                float k = (h - getPictureHeight(o, 1)) * lbl_80563784;
                float m = lbl_80563794 + *(float *)(self + 0x54);
                drawPicture(o, 1, (sx - getPictureWidth(o, 1)) - m, sy - k, gZeroF32);
            }
            if (*(int *)(self + 0x2c) < *(int *)(*(char **)self + 0x28) + 0x98 == 0) {}
            if (*(int *)(self + 0x2c) < *(int *)(*(char **)(self + 0x28) + 0x98) - 1) {
                s32 o = getMenuArrowArtSet(1);
                float k = (h - getPictureHeight(o, 1)) * lbl_80563784;
                drawPicture(o, 1, (lbl_80563794 + *(float *)(self + 0x58)) + (sx + w), sy - k, gZeroF32);
            }
            {
                float a = *(float *)(self + 0x54) - lbl_80563764;
                float b;
                *(float *)(self + 0x54) = (gZeroF32 > a) ? gZeroF32 : a;
                b = *(float *)(self + 0x58) - lbl_80563764;
                *(float *)(self + 0x58) = (gZeroF32 > b) ? gZeroF32 : b;
            }
        }
    } else {
        float x = (float)*(int *)(self + 0x14);
        float y = (float)*(int *)(self + 0x18);
        float w = (float)*(int *)(self + 0x1c);
        float h = (float)*(int *)(self + 0x20);
        drawStyledText(0xCC, self + 0x5C, 0, 0, x + lbl_80563784 * w, y + lbl_80563784 * h, gZeroF32, w, h, lbl_80563764, x, y);
    }
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Refresh every entry of a selection menu: for each of the count (+0x2C) item
 * pointers in the array at +0x18, store whether that row is the selected one
 * (menu enabled at +0x38 and this index == the selected index at +0x30) into the
 * item's flag byte at +0, and the value the menu follows (*+0x34) into its word
 * at +4. Same refresh as MRollMenuItem_addEntry, without appending an entry first. */
/* Refresh every entry of a selection menu: store the selected flag and followed value into each item's output fields. */ void MRollMenuItem_refreshEntries(void *menu) {
    void *entryItem;
    s32 entryIndex;
    s32 followedValue;
    char *entryCursor = (char *)menu;
    s32 isSelected;

    for (entryIndex = 0; entryIndex < *(s32 *)((char *)menu + 0x2C);) {
        followedValue = **(s32 **)((char *)menu + 0x34);
        isSelected = *(u8 *)((char *)menu + 0x38) != 0 && entryIndex == *(s32 *)((char *)menu + 0x30);
        entryItem = *(void **)(entryCursor + 0x18);
        entryCursor += 4;
        entryIndex++;
        *(u8 *)entryItem = isSelected;
        *(s32 *)((char *)entryItem + 4) = followedValue;
    }
}
#pragma pop
/* If the menu is enabled and its followed value (*+0x34) matches the current input nibble, refresh every entry as MRollMenuItem_refreshEntries does and return 1; otherwise return 0. */ s32 MRollMenuItem_updateOnInputMatch(void *menu) {
    /* If active and synced with the current selection value, write selection/value to each output entry and return 1; otherwise return 0. */
    s32 index;
    s32 isSelected;
    void *entryItem;
    s32 followedValue;
    void *entryCursor;

    if (*(s32 *)*(s32 **)((char *)menu + 0x34) == getInputNibble()) {
        if (*(u8 *)((char *)menu + 0x38) != 0)
            goto do_loop;
    }
    return 0;

do_loop:
    entryCursor = menu;
    index = 0;
    while (index < *(s32 *)((char *)menu + 0x2C)) {
        followedValue = *(s32 *)*(s32 **)((char *)menu + 0x34);
        isSelected = (*(u8 *)((char *)menu + 0x38) != 0 && index == *(s32 *)((char *)menu + 0x30)) ? 1 : 0;
        entryItem = *(void **)((char *)entryCursor + 0x18);
        entryCursor = (char *)entryCursor + 4;
        ++index;
        *(u8 *)entryItem = isSelected;
        *(s32 *)((char *)entryItem + 4) = followedValue;
    }
    return 1;
}
#pragma scheduling on
/* Returns the offset of a menu entry's record-name field (entry+0x4C; record+0xC is copied there). */ s32 MRollMenuItem_recordNameOffset(s32 entryBase) {
#define RECORD_NAME_FIELD_OFFSET 0x4C
    /* Field accessor: offset a UI entry base to its record-name field (record+0xC is copied here). */
    return entryBase + RECORD_NAME_FIELD_OFFSET;
}

#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
struct Pair8_80241EF0 {
    s32 a, b;
};
struct Info2C_80241EF0 {
    s32 header;
    Pair8_80241EF0 pairs[5];
};
struct Collection_80241EF0 {
    virtual s32 f0() = 0;
    virtual s32 f1() = 0;
    virtual s32 f2() = 0;
    virtual s32 getCount() = 0;
    virtual void *getItem(s32) = 0;
    virtual s32 getResult(s32) = 0;
    virtual void f8() = 0;
    virtual void f9() = 0;
    virtual void f10() = 0;
    virtual void f11() = 0;
    virtual void f12() = 0;
    virtual void f13() = 0;
    virtual void f14() = 0;
    virtual void f15() = 0;
    virtual void f16() = 0;
    virtual void f17() = 0;
    virtual void f18() = 0;
    virtual void f19() = 0;
    virtual void f20() = 0;
    virtual void f21() = 0;
    virtual void f22() = 0;
    virtual void f23() = 0;
    virtual void draw(s32, void *, void *) = 0;
};
struct CtxObj_80241EF0 {
    u8 pad00[0x28];
    void *record;
    s32 idx;
    s32 *field30;
    void **field34;
    void *field38;
    s32 field3C;
    u8 pad40[8];
    s32 field48;
    float field4C;
    float field50;
    u8 pad54[8];
    char name5C[0x40];
};
struct InfoDstObj_80241EF0 {
    Info2C_80241EF0 info;
    u8 widgets[5][0x28];
    char texts[5][0x64];
    u8 tail2E8[4];
};
extern "C" void *findRecordByName(void *, s32);
extern "C" void *getVehicleSlotRecord(void *, s32);
extern "C" void *findCarStatsRecord(void *, s32, s32 *, s32);
extern "C" s32 setMenuIconSelectionValue(void *, void *);
extern "C" char lbl_8034287C[];
static inline void updateCtx_80241EF0(CtxObj_80241EF0 *ctx, void *record) {
    if (ctx->record != 0) {
        s32 savedIdx = ctx->idx;
        void *sub = getVehicleSlotRecord(ctx->record, ctx->field3C);
        *(s32 *)((u8 *)sub + 4) = savedIdx;
    }
    ctx->record = record;
    s32 curIdx = ctx->idx;
    if (*(s32 *)((u8 *)record + 0x98) - 1 < curIdx) {
        curIdx = *(s32 *)((u8 *)record + 0x98) - 1;
    }
    ctx->idx = curIdx;

    s32 idx = *(s32 *)((u8 *)getVehicleSlotRecord(ctx->record, ctx->field3C) + 4);
    ctx->idx = idx;
    ctx->name5C[0] = 0;
    if (idx >= 0 && idx < *(s32 *)((u8 *)ctx->record + 0x98)) {
        void *val = *(void **)((u8 *)ctx->record + 0x64 + idx * 4);
        *ctx->field34 = val;
        setMenuIconSelectionValue(ctx->field38, val);
        ((int (*)(void *, int, void *, ...))boundedSprintf)(
            ctx->name5C, 0x40, lbl_8034287C,
            ctx->idx + 1);
        {
            char *src = (char *)getLocalizedText((s32 *)ctx->name5C);
            char *dst = ctx->name5C;
            s32 n = 0x40;
            while ((*dst++ = *src++) != 0) {
                if (--n <= 0) {
                    dst[-1] = 0;
                    break;
                }
            }
        }
    }

    *ctx->field30 = ctx->idx;
    ctx->field48 = -0xFA;
    ctx->field4C = (float)ctx->idx;
    ctx->field50 = (float)ctx->idx;
}
static inline void updateInfoDst_80241EF0(InfoDstObj_80241EF0 *infoDst, char *name2C) {
    void *info = ((void *(*)(void *))findCarStatsRecord)(name2C);
    if (info != 0) {
        infoDst->info = *(Info2C_80241EF0 *)info;

        for (s32 i = 0; i < 5; i++) {
            char *src = (char *)infoDst->info.pairs[i].a;
            if (src != 0) {
                char *dst = infoDst->texts[i];
                s32 n = 0x64;
                while ((*dst++ = *src++) != 0) {
                    if (--n <= 0) {
                        dst[-1] = 0;
                        break;
                    }
                }
            } else {
                infoDst->texts[i][0] = 0;
            }
            ((Collection_80241EF0 *)infoDst->widgets[i])->draw(i, &infoDst->info.pairs[i].b, infoDst->tail2E8);
        }
    } else {
        memset(infoDst, 0, 0x2C);
        infoDst->texts[0][0] = 0;
        infoDst->texts[1][0] = 0;
        infoDst->texts[2][0] = 0;
        infoDst->texts[3][0] = 0;
        infoDst->texts[4][0] = 0;
    }
}
/* Advance the collection to its next entry, copy the selected item's name and record name, and refresh the viewer context and info panel. */
extern "C" void advanceMRollCollection(void *selfObj, s32 unusedArg1) {
    struct SelfObj {
        u8 pad00[0x10];
        s32 *field10;
        s32 *field14;
        CtxObj_80241EF0 *ctx;
        InfoDstObj_80241EF0 *infoDst;
        u8 *field20;
        Collection_80241EF0 *col;
        s32 index;
        char name2C[0x20];
        char name4C[0x20];
        s32 result;
    };
    SelfObj *self = (SelfObj *)selfObj;
    s32 index;
    u8 *recordBytes;

    self->index++;
    if (self->index >= self->col->getCount()) {
        self->index = 0;
    }
    index = self->index;
    if (index < 0) return;
    if (self->index >= self->col->getCount()) return;
    void *item = self->col->getItem(self->index);
    void *record = findRecordByName(item, 0);
    recordBytes = (u8 *)record;
    *self->field14 = *(s32 *)(recordBytes + 4);
    *self->field10 = *(s32 *)(recordBytes + 0x9C);

    {
        s32 n = 0x20;
        char *dst = self->name2C;
        char *src = (char *)item;
        while ((*dst++ = *src++) != 0) {
            if (--n <= 0) {
                dst[-1] = 0;
                break;
            }
        }
    }

    {
        char *src = (char *)record + 0xC;
        s32 n = 0x20;
        char *dst = self->name4C;
        while ((*dst++ = *src++) != 0) {
            if (--n <= 0) {
                dst[-1] = 0;
                break;
            }
        }
    }

    self->result = self->col->getResult(self->index);
    *(bool *)(self->field20 + 0xDD) = (self->result == 0);

    updateCtx_80241EF0(self->ctx, record);
    updateInfoDst_80241EF0(self->infoDst, self->name2C);
}
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma cplusplus reset

extern void *findRecordByName(void *, s32);
extern void *getVehicleSlotRecord(void *, s32);
extern void *findCarStatsRecord(void *, s32, s32 *, s32);
extern s32 setMenuIconSelectionValue(void *, void *);
extern char lbl_8034287C[];
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Step the collection selection back one entry (wrapping around to the last
   entry) and republish the selected record: its id and value, its item name and
   record name, the "result is zero" flag on the player data, the car-icon
   context and the player-info panel. Mirror of advanceMRollCollection, which
   steps forward. */
extern "C" void retreatMRollCollection(void *selfObj, s32 unusedArg1) {
    struct SelfObj {
        u8 flag;                  /* +0x00 */
        s32 id;                   /* +0x04 */
        u8 active;                /* +0x08 */
        void *vtable;             /* +0x0C */
        s32 *valueSink;           /* +0x10 */
        s32 *desiredId;           /* +0x14 */
        MRollCarIconCtx *ctx;     /* +0x18 */
        MRollInfoPanel *infoDst;  /* +0x1C */
        u8 *playerData;           /* +0x20 */
        MRollRecordCollection *col; /* +0x24 */
        s32 index;                /* +0x28 */
        char name[0x20];          /* +0x2C */
        char recordName[0x20];    /* +0x4C */
        s32 result;               /* +0x6C */
    };

    SelfObj *self = (SelfObj *)selfObj;
    self->index--;
    if (self->index < 0) {
        self->index = self->col->getCount() - 1;
    }

    if (self->index >= 0 && self->index < self->col->getCount()) {
        void *collectionItem = self->col->getItem(self->index);
        void *recordEntry = findRecordByName(collectionItem, 0);
        u8 *recordFields = (u8 *)recordEntry;
        *self->desiredId = *(s32 *)(recordFields + 4);
        *self->valueSink = *(s32 *)(recordFields + 0x9C);

        {
            s32 n = 0x20;
            char *dst = self->name;
            char *src = (char *)collectionItem;
            while ((*dst++ = *src++) != 0) {
                if (--n <= 0) {
                    dst[-1] = 0;
                    break;
                }
            }
        }

        {
            char *src = (char *)recordEntry + 0xC;
            s32 n = 0x20;
            char *dst = self->recordName;
            while ((*dst++ = *src++) != 0) {
                if (--n <= 0) {
                    dst[-1] = 0;
                    break;
                }
            }
        }

        self->result = self->col->getResult(self->index);
        *(bool *)(self->playerData + 0xDD) = (self->result == 0);

        MRollCarIcon_applyRecord(self->ctx, recordEntry);
        MRollContainer_showInfo(self->infoDst, self->name);
    }
}
#pragma cplusplus on
/* Returns the item at the object's current index (+0x28) from the collection at
   +0x24, or 0 if the index is negative or out of range. */
extern "C" s32 getCurrentCollectionItem(void *self) {
    /* Return the item at the object's current index in its collection, or 0 when out of range. */
    struct Collection {
        virtual s32 reserved0() = 0;
        virtual s32 reserved1() = 0;
        virtual s32 reserved2() = 0;
        virtual s32 getCount() = 0;
        virtual s32 reserved4() = 0;
        virtual s32 getItem(s32) = 0;
    };
    s32 index = *(s32 *)((u8 *)self + 0x28);
    Collection *collection;
    if (index >= 0) {
        collection = *(Collection **)((u8 *)self + 0x24);
        if (index < collection->getCount()) {
            collection = *(Collection **)((u8 *)self + 0x24);
            return collection->getItem(index);
        }
    }
    return 0;
}
#pragma cplusplus off
extern void hideActiveWindowGroup(s32);
extern void showActiveWindowGroup(s32);
extern void Abend_Panic(char *, ...);
extern u8 *getControllerSocketName(s32);
extern char lbl_80342840[];
extern char lbl_8055BD60;
#pragma push
#pragma use_lmw_stmw off
void MRoll_initControllerScreen(void *arg0, s32 arg1)
{
    struct MRollSlot {
        u8 *widget;
        s32 group1;
        s32 group2;
        s32 group3;
        s32 group4;
        s32 group5;
        s32 prevState;
        s32 currState;
    };
    struct MRollScreen {
        u8 pad0[0x18];
        struct MRollSlot slots[2];
        u8 allReady;
    };
    struct MRollScreen *screen = (struct MRollScreen *)arg0;
    u8 *base;
    s32 outer;
    s32 i;
    s32 mode;
    s32 selected;
    unsigned refreshIndex;
    struct MRollSlot *slot;
    u8 *widget;

    *((volatile u8 *)(&sSelectionResultReady)) = 0;
    base = (u8 *)arg0;
    outer = 0;
    do {
        u8 *widget = *(u8 **)(base + 0x18);
        *(*(s32 **)(widget + 0x34)) = outer;
        *(s32 *)(*(u8 **)(widget + 0x28) + 0xD8) = *(*(s32 **)(widget + 0x34));
        if (*(*(s32 **)(widget + 0x34)) < 0) {
            char *src = &lbl_8055BD60;
            int n = 0x20;
            char *dst = (char *)(widget + 0x39);
            while ((signed char)(*dst++ = *src++) != 0) {
                if (--n <= 0) {
                    dst[-1] = 0;
                    break;
                }
            }
        } else {
            char *src = (char *)getControllerSocketName(*(*(s32 **)(widget + 0x34)));
            int n = 0x20;
            char *dst = (char *)(widget + 0x39);
            while ((signed char)(*dst++ = *src++) != 0) {
                if (--n <= 0) {
                    dst[-1] = 0;
                    break;
                }
            }
        }
        {
            u8 *entry = widget;
            i = 0;
            while (i < *(volatile s32 *)(widget + 0x2C)) {
                s32 selectedValue = *(*(s32 **)(widget + 0x34));
                s32 isSelected = (*(u8 *)(widget + 0x38) != 0) && (i == *(s32 *)(widget + 0x30));
                u8 *child = *(u8 **)(entry + 0x18);
                entry += 4;
                i++;
                *(u8 *)child = (u8)isSelected;
                *(s32 *)(child + 4) = selectedValue;
            }
        }
        *(s32 *)(base + 0x34) = 2;
        outer++;
        base += 0x20;
    } while (outer < 2);

    screen->allReady = 0;
    for (i = 0; i < 2; i++) {
        screen->slots[i].prevState = 0;
    }

    selected = 0;
    for (i = 0; i < 2; i++) {
        s32 s = screen->slots[i].currState;
        if (s > 1 && s != 4) {
            mode = 0;
            goto mode_done;
        }
        if (s == 4) {
            selected++;
        }
    }
    mode = (selected >= 2);
mode_done:
    if (screen->allReady != (unsigned)mode) {
        for (i = 0; i < 2; i++) {
            screen->slots[i].prevState = 0;
        }
    }

    slot = screen->slots;
    for (refreshIndex = 0; refreshIndex < 2U; refreshIndex++, slot++) {
        s32 current = slot->currState;
        s32 previous = slot->prevState;
        if (current != previous) {
            switch (current) {
            case 0:
                break;
            case 1:
                showActiveWindowGroup(slot->group1);
                hideActiveWindowGroup(slot->group2);
                hideActiveWindowGroup(slot->group3);
                break;
            case 2:
            case 3:
                hideActiveWindowGroup(slot->group1);
                showActiveWindowGroup(slot->group2);
                hideActiveWindowGroup(slot->group3);
                showActiveWindowGroup(slot->group5);
                if (refreshIndex != 0 && slot->currState == 2) {
                    hideActiveWindowGroup(slot->group4);
                } else {
                    showActiveWindowGroup(slot->group4);
                }
                {
                    u8 *list = slot->widget;
                    u8 *child;
                    s32 idx;
                    s32 selectedValue;
                    u8 *entry;
                    s32 isSelected;
                    *(u8 *)(list + 0x38) = 1;
                    entry = list;
                    for (idx = 0; idx < *(volatile s32 *)(list + 0x2C);) {
                        selectedValue = *(*(s32 **)(list + 0x34));
                        isSelected = (*(u8 *)(list + 0x38) != 0) && (idx == *(s32 *)(list + 0x30));
                        child = *(u8 **)(entry + 0x18);
                        entry += 4;
                        idx++;
                        *(u8 *)child = (u8)isSelected;
                        *(s32 *)(child + 4) = selectedValue;
                    }
                }
                break;
            case 4:
                hideActiveWindowGroup(slot->group1);
                showActiveWindowGroup(slot->group2);
                showActiveWindowGroup(slot->group3);
                hideActiveWindowGroup(slot->group5);
                showActiveWindowGroup(slot->group4);
                {
                    u8 *list = slot->widget;
                    u8 *child;
                    s32 idx;
                    s32 selectedValue;
                    u8 *entry;
                    s32 isSelected;
                    *(u8 *)(list + 0x38) = 0;
                    entry = list;
                    for (idx = 0; idx < *(volatile s32 *)(list + 0x2C);) {
                        selectedValue = *(*(s32 **)(list + 0x34));
                        isSelected = (*(u8 *)(list + 0x38) != 0) && (idx == *(s32 *)(list + 0x30));
                        child = *(u8 **)(entry + 0x18);
                        entry += 4;
                        idx++;
                        *(u8 *)child = (u8)isSelected;
                        *(s32 *)(child + 4) = selectedValue;
                    }
                }
                break;
            default:
                Abend_Panic(lbl_80342840, current, refreshIndex);
                break;
            }
            slot->prevState = slot->currState;
        }
    }

    ((mode != 0) ? showActiveWindowGroup : hideActiveWindowGroup)(0x1E);
    if (mode != 0) {
        for (i = 7; i <= 0xA; i++) {
            hideActiveWindowGroup(i);
        }
    }
    screen->allReady = (u8)mode;
}
#pragma pop
extern s32 sControllerScreenTick;
extern s32 RjoyIsPadConnected(s32);
#pragma cplusplus on
extern "C" s32 sControllerScreenTick;
extern "C" s32 RjoyIsPadConnected(s32);
extern "C" u8 *getControllerSocketName(s32);
extern "C" void hideActiveWindowGroup(s32);
extern "C" void showActiveWindowGroup(s32);
extern "C" void Abend_Panic(char *, ...);
#pragma optimize_for_size off
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
/* Per-frame update of the controller-selection screen: every 10th tick re-check
 * both pads and reset a panel whose controller has been disconnected, recompute
 * the "both pads selected" mode, then run each panel's show/hide state machine
 * and queue the "no controllers" selection result. */
extern "C" void MRoll_updateControllerScreen(void *screen) {
    register unsigned panelIndex;
    s32 bothSelected;
    s32 i, selectedCount, selectedValue, newState, oldState;
    s32 port0State, port1State;
    s32 pollTick, quotient;
    u8 *panel, *firstPanel, *firstPanelSlot, *rowList, *entry, *child, *list;
    unsigned panelNumber;
    int ch;
    u8 *srcName;
    s32 room;
    u8 *dstName;

    pollTick = sControllerScreenTick + 1;
    sControllerScreenTick = pollTick;
    if (pollTick - (pollTick / 10) * 10 == 0) {
        firstPanel = (u8 *)screen;
        firstPanelSlot = firstPanel + 0x18;
        panelNumber = 0;
        do {
            if (*(s32 *)(firstPanel + 0x34) > 1 &&
                RjoyIsPadConnected(**(s32 **)(*(u8 **)(firstPanel + 0x18) + 0x34)) == 0) {
                rowList = *(u8 **)firstPanelSlot;
                **(s32 **)(rowList + 0x34) = -1;
                *(s32 *)(*(u8 **)(rowList + 0x28) + 0xD8) =
                    **(s32 **)(rowList + 0x34);

#pragma optimize_for_size on
                selectedCount = **(s32 **)(rowList + 0x34);
                if (0 > selectedCount) {
                    srcName = (u8 *)&lbl_8055BD60;
                    dstName = rowList + 0x39;
                    room = 0x20;
                    goto copy_check0;
copy_check_loop0:
                    --room;
                    if (room > 0) goto copy_check0;
                    dstName[-1] = 0;
                    goto copy_done0;
copy_check0:
                    ch = (signed char)*srcName++;
                    *dstName++ = (u8)ch;
                    if (ch == 0) goto copy_done0;
                    goto copy_check_loop0;
copy_done0:;
                } else {
                    s32 room1;
                    u8 *dstName1;
                    srcName = getControllerSocketName(selectedCount);
                    dstName1 = rowList + 0x39;
                    room1 = 0x20;
                    goto copy_check1;
copy_check_loop1:
                    --room1;
                    if (room1 > 0) goto copy_check1;
                    dstName1[-1] = 0;
                    goto copy_done1;
copy_check1:
                    ch = (signed char)*srcName++;
                    *dstName1++ = (u8)ch;
                    if (ch != 0) goto copy_check_loop1;
copy_done1:;
                }

#pragma optimize_for_size off
                {
                    s32 rowIndex;
                    s32 selection;
                    u8 *rowCursor = rowList;
                    rowIndex = 0;
                    goto init_child_check;
init_child_body:
                    selection = **(s32 **)(rowList + 0x34);
                    room = (*(u8 *)(rowList + 0x38) != 0 &&
                         rowIndex == *(s32 *)(rowList + 0x30));
                    child = *(u8 **)(rowCursor + 0x18);
                    *(u8 *)child = (u8)room;
                    *(s32 *)(child + 4) = selection;
                    rowCursor += 4;
                    rowIndex += 1;
init_child_check:
                    if (rowIndex < *(volatile s32 *)(rowList + 0x2C)) goto init_child_body;
                }
                *(s32 *)(firstPanelSlot + (int)0x1C) = 1;
            }
            panelNumber += 1;
            firstPanel += 0x20;
            firstPanelSlot += 0x20;
        } while (panelNumber < 2U);
    }

#pragma optimize_for_size on
    port0State = *(s32 *)((u8 *)screen + 0x34);
    selectedCount = 0;
    bothSelected = 0;
    if (port0State <= 1) goto mode_a_ok;
    if (port0State == 4) goto mode_a_ok;
    bothSelected = 0;
    goto mode_done;
mode_a_ok:
    if (port0State == 4) selectedCount = 1;
    port1State = *(s32 *)((u8 *)screen + 0x54);
    if (port1State <= 1) goto mode_b_ok;
    if (port1State == 4) goto mode_b_ok;
    bothSelected = 0;
    goto mode_done;
mode_b_ok:
    if (port1State == 4) selectedCount++;
    bothSelected = selectedCount >= 2;
mode_done:
#pragma optimize_for_size off
    if (*(u8 *)((u8 *)screen + 0x58) != (unsigned)bothSelected) {
        *(s32 *)((u8 *)screen + 0x30) = 0;
        *(s32 *)((u8 *)screen + 0x50) = 0;
    }

    panel = (u8 *)screen + 0x18;
    for (panelIndex = 0; panelIndex < 2U; panelIndex++, panel += 0x20) {
        newState = *(s32 *)(panel + 0x1C);
        oldState = *(s32 *)(panel + 0x18);
        if (newState != oldState) {
            switch (newState) {
            case 0:
                break;
            case 1:
                showActiveWindowGroup(*(s32 *)(panel + 4));
                hideActiveWindowGroup(*(s32 *)(panel + 8));
                hideActiveWindowGroup(*(s32 *)(panel + 0x0C));
                break;
            case 2:
            case 3:
                hideActiveWindowGroup(*(s32 *)(panel + 4));
                showActiveWindowGroup(*(s32 *)(panel + 8));
                hideActiveWindowGroup(*(s32 *)(panel + 0x0C));
                showActiveWindowGroup(*(s32 *)(panel + 0x14));
                if (panelIndex != 0 && *(s32 *)(panel + (s32)0x1C) == 2) {
                    hideActiveWindowGroup(*(s32 *)(panel + 0x10));
                } else {
                    showActiveWindowGroup(*(s32 *)(panel + 0x10));
                }
                {
                    u8 *rowList1 = *(u8 **)panel;
                    s32 rowIndex1;
                    s32 selection1;
                    u8 *rowCursor1;
                    *(u8 *)(rowList1 + 0x38) = 1;
                    rowCursor1 = rowList1;
                    rowIndex1 = 0;
                    goto on_child_check;
on_child_body:
                    selection1 = **(s32 **)(rowList1 + 0x34);
                    room = (*(u8 *)(rowList1 + 0x38) != 0 &&
                         rowIndex1 == *(s32 *)(rowList1 + 0x30));
                    child = *(u8 **)(rowCursor1 + 0x18);
                    *(u8 *)child = (u8)room;
                    *(s32 *)(child + 4) = selection1;
                    rowCursor1 += 4;
                    rowIndex1++;
on_child_check:
                    if (rowIndex1 < *(volatile s32 *)(rowList1 + 0x2C)) goto on_child_body;
                }
                break;
            case 4:
                hideActiveWindowGroup(*(s32 *)(panel + 4));
                showActiveWindowGroup(*(s32 *)(panel + 8));
                showActiveWindowGroup(*(s32 *)(panel + 0x0C));
                hideActiveWindowGroup(*(s32 *)(panel + 0x14));
                showActiveWindowGroup(*(s32 *)(panel + 0x10));
                {
                    u8 *rowList2 = *(u8 **)panel;
                    s32 rowIndex2;
                    s32 selection2;
                    u8 *rowCursor2;
                    *(u8 *)(rowList2 + 0x38) = 0;
                    rowCursor2 = rowList2;
                    rowIndex2 = 0;
                    goto off_child_check;
off_child_body:
                    selection2 = **(s32 **)(rowList2 + 0x34);
                    room = (*(u8 *)(rowList2 + 0x38) != 0 &&
                         rowIndex2 == *(s32 *)(rowList2 + 0x30));
                    child = *(u8 **)(rowCursor2 + 0x18);
                    *(u8 *)child = (u8)room;
                    *(s32 *)(child + 4) = selection2;
                    rowCursor2 += 4;
                    rowIndex2++;
off_child_check:
                    if (rowIndex2 < *(volatile s32 *)(rowList2 + 0x2C)) goto off_child_body;
                }
                break;
            default:
                Abend_Panic(lbl_80342840, newState, panelIndex);
                break;
            }
            *(s32 *)(panel + 0x18) = *(s32 *)(panel + 0x1C);
        }
    }

    (bothSelected != 0 ? showActiveWindowGroup : hideActiveWindowGroup)(0x1E);
    if (bothSelected != 0) {
        for (i = 7; i <= 0xA; i++) {
            hideActiveWindowGroup(i);
        }
    }
    *(u8 *)((u8 *)screen + 0x58) = (u8)bothSelected;
    if (MRollBothControllersReady() == 0) {
        sSelectionResultReady = 1;
        sSelectionResult = 0;
    }
}
#pragma cplusplus reset
#pragma use_lmw_stmw off
s32 handleMrollInput(void *arg0, s32 arg1) {
    int flag;
    u8 *base = (u8 *)arg0;
    s32 channel = getInputNibble();
    s32 selected;
    s32 pp;
    s32 i;
    register u8 *slot;
    s32 state0;
    s32 active;
    s32 cond;
    unsigned long eq;
    s32 modeB, mode;
    s32 cntSel;
    if (2 <= channel) return 0;
    slot = base + channel * 0x20;
    state0 = *(s32 *)(slot + 0x34);
    pp = **(s32 **)(*(u8 **)(slot + 0x18) + 0x34);
    eq = (channel == pp);
    cond = 0;
    if (state0 > 1 && eq != 0) cond = 1;
    active = (cond != 0 ? channel : -1);
    selected = (*(s32 *)(slot + 0x34) == 1 ? channel : -1);
    switch (arg1) {
    case 0x1B:
        if (active >= 0) {
            slot = base + active * 0x20;
            *(s32 *)(slot + 0x34) -= 1;
            if (*(s32 *)(slot + 0x34) == 1) {
                if (active == 0) {
                    sSelectionResultReady = 1;
                    sSelectionResult = 0;
                } else {
                    suppressUiKeySound();
                    playUiSound(1);
                }
                *(s32 *)(slot + 0x34) = 2;
            }
            {
                void *e;
                s32 v;
                u8 *obj = *(u8 **)(slot + 0x18);
                u8 *cur = (*(u8 **)(slot + 0x18));
                *(s32 *)(obj + 0x30) = (*(s32 *)(slot + 0x34) != 2);
                i = 0;
                goto upd_check0;
upd_body0:
                {
                    s32 sel;
                    v = **(s32 **)(obj + 0x34);
                    sel = (*(u8 *)(obj + 0x38) != 0 && i == *(s32 *)(obj + 0x30)) ? 1 : 0;
                    e = *(void **)(cur + 0x18);
                    cur += 4; i++;
                    *(u8 *)e = (u8)sel;
                    *(s32 *)((u8 *)e + 4) = v;
                }
upd_check0:
                if (i < *(s32 *)(obj + 0x2C)) goto upd_body0;
            }
        } else {
            sSelectionResultReady = 1;
            sSelectionResult = 0;
        }
        break;
    case 0xD:
        {
            s32 v0;
            v0 = *(s32 *)((u8 *)arg0 + 0x34);
            cntSel = 0;
            mode = 0;
            if (v0 <= 1) goto mode_a_ok;
            if (v0 == 4) goto mode_a_ok;
            mode = 0;
            goto mode_done;
mode_a_ok:
            if (v0 == 4) cntSel = 1;
            modeB = *(s32 *)((u8 *)arg0 + 0x54);
            if (modeB <= 1) goto mode_b_ok;
            if (modeB == 4) goto mode_b_ok;
            mode = 0;
            goto mode_done;
mode_b_ok:
            if (modeB == 4) cntSel++;
            mode = cntSel >= 2;
mode_done:;
            if (mode != 0) {
                if (channel == 0) {
                    sSelectionResultReady = 1;
                    sSelectionResult = 2;
                } else {
                    suppressUiKeySound();
                    playUiSound(1);
                }
                break;
            }
        }
        if (active >= 0) {
            s32 cnt2 = 0;
            s32 st;
            slot = base + active * 0x20;
            st = *(volatile s32 *)(slot + 0x34);
            if (st > 1 && st != 4) cnt2++;
            st = *(volatile s32 *)(slot + 0x34);
            if (st > 1 && st != 4) cnt2++;
            if (cnt2 <= 0) break;
            if (*(volatile s32 *)(slot + 0x34) > 1) {
                u8 *obj = *(u8 **)(slot + 0x18);
                unsigned done;
                if (*(u8 *)(obj + 0x38)) {
                    s32 idx = 0;
                    u8 *cur2 = obj;
                    while (idx < *(s32 *)(obj + 0x2C)) {
                        u8 *ee = *(u8 **)(cur2 + 0x18);
                        s32 (*fn)(void *) = ((s32 (**)(void *))(*(void **)((u8 *)ee + 0xC)))[5];
                        if (fn((void *)ee) == 0) {
                            done = 0;
                            goto scan_done;
                        }
                        cur2 += 4; idx++;
                    }
                }
                done = *(u8 *)(obj + 0x38);
scan_done:
                if (done) {
                    *(s32 *)(slot + 0x34) += 1;
                    {
                        void *e;
                        s32 v;
                        u8 *obj2 = *(u8 **)(slot + 0x18);
                        u8 *cur3 = obj2;
                        *(s32 *)(obj2 + 0x30) = (*(s32 *)(slot + 0x34) != 2);
                        i = 0;
                        goto upd_check1;
upd_body1:
                        {
                            s32 sel;
                            v = **(s32 **)(obj2 + 0x34);
                            sel = (*(u8 *)(obj2 + 0x38) != 0 && i == *(s32 *)(obj2 + 0x30)) ? 1 : 0;
                            e = *(void **)(cur3 + 0x18);
                            cur3 += 4; i++;
                            *(u8 *)e = (u8)sel;
                            *(s32 *)((u8 *)e + 4) = v;
                        }
upd_check1:
                        if (i < *(s32 *)(obj2 + 0x2C)) goto upd_body1;
                    }
                }
            }
        } else if (selected >= 0) {
            u8 *obj;
            long off = selected << 5;
            signed char c;
            u8 *src;
            s32 n;
            u8 *dst;
            obj = *(u8 **)((u8 *)arg0 + off + 0x18);
            **(s32 **)(obj + 0x34) = channel;
            *(s32 *)(*(u8 **)(obj + 0x28) + 0xD8) = **(s32 **)(obj + 0x34);
            if (**(s32 **)(obj + 0x34) < 0) {
                src = (u8 *)&lbl_8055BD60;
                dst = obj + 0x39;
                n = 0x20;
                goto copy_check0;
do {
                --n;
                if (n > 0) goto copy_check0;
                dst[-1] = 0;
                goto copy_done0;
copy_check0:
                c = *src++;
                *dst++ = (u8)c;
                } while (c != 0);
copy_done0:;
            } else {
                src = getControllerSocketName(**(s32 **)(obj + 0x34));
                dst = obj + 0x39;
                n = 0x20;
                goto copy_check1;
copy_loop1:
                --n;
                if (n > 0) goto copy_check1;
                dst[-1] = 0;
                goto copy_done1;
copy_check1:
                flag = *src++;
                c = flag;
                *dst++ = (u8)c;
                if (c != 0) goto copy_loop1;
copy_done1:;
            }
            {
                void *e;
                s32 v;
                u8 *cur4 = obj;
                i = 0;
                goto upd_check2;
upd_body2:
                {
                    s32 sel;
                    v = **(s32 **)(obj + 0x34);
                    sel = (*(u8 *)(obj + 0x38) != 0 && i == *(s32 *)(obj + 0x30)) ? 1 : 0;
                    e = *(void **)(cur4 + 0x18);
                    cur4 += 4; i++;
                    *(u8 *)e = (u8)sel;
                    *(s32 *)((u8 *)e + 4) = v;
                }
upd_check2:
                if (i < *(s32 *)(obj + 0x2C)) goto upd_body2;
            }
            *(s32 *)((u8 *)arg0 + (s32)off + 0x34) = 2;
        }
        break;
    case 0x6F:
        break;
    default:
        return 0;
    }
    return 1;
}
