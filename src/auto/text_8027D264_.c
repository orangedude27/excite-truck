// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *gRankOverride;
extern void findIndexWithinLimit(void *);
extern void *getContestSlotEntry(int);
extern void getRaceEventDisplayName(int);
extern char contestFriendlyNameKey[];
extern int getEventNameById(int);
extern int kNameKey;
extern int lbl_8055C77C;
extern int lbl_8055C774;
extern int getEveRecord(int);
extern void getEventDisplayName(int);
extern void registerIdentCallback(void *);
extern char gCareerResults[];
extern void careerResultsChunkCallback(int);
extern void careerSlotClearedCallback(int, int);
extern int fn_80128668(void);
extern int fn_8002F53C(void*, void*, void*, int, int);
extern void *__dt__Q34nw4r2ef6EffectFv_8027D434(void*, int);
extern void *constructEffectSlot(void*);
extern void *constructEffectGroupList(void*);
extern void *destroyEffectGroupList(void*, int);
extern void *destroyEffectGroupEntry(void *, int);
extern void resetEffectEntry(void*);
extern void initEffectDataBlock(int*);
extern char sEffectGroupListVtable[];
extern char effectGroupEntryVtable[];
extern char effectSlotVtable[];
extern char gEventPathGroups[];
extern void *destroyValueFileTable(void *);
extern void __array_delete(void *, void *, int, int);
extern void *destroyPlayerGroup(void *, int);
extern int getGameMode(void);
extern void unloadModeResources(void);
extern void loadModeResourcesThunk(int);
extern void fn_8027E0C8(void *, int);
extern unsigned char lbl_8055F66C;
extern void getPlayerGroupSlot(void);

/* Game modes: ids of the entries in the mode-info table at modeInfoTable
 * (looked up by lookupModeInfoEntry; loaded by loadModeResourcesThunk, unloaded by unloadModeResources). */
#define MODE_ARCADE    0x12F
#define MODE_CAREER    0x130
#define MODE_MULTI     0x131
#define MODE_DEMO      0x132
#define MODE_CHALLENGE 0x133
#define MODE_NONE      0x134 /* no mode loaded; set by unloadModeResources (unload) */
#define gModeSwitchBusy lbl_8055F66C /* set while a task runs under a switched mode */
typedef struct Ent_8027DB40 { const char *name; int id; int val; } Ent_8027DB40;
typedef struct VTbl_8027DB40 { void *s[3]; void (*add)(void *, int, int, int); } VTbl_8027DB40;
typedef struct Obj_8027DB40 { VTbl_8027DB40 *vt; } Obj_8027DB40;
extern int getResetRequestedFlag(void);
extern int getMaxExcitePoints(void);
extern Ent_8027DB40 *getUnlockableEntry(int);
extern int getUnlockableCount(void);
extern int countVehiclesByName(int);
extern int *findRecordByName(int, int);
extern int isCarUnlockableAllowed(int);
extern int isUnlockableWithinLimits(int);
extern int isUnlockSubsystemBusy(void);
extern int getAllExtremesChassisUnlocked(void);
extern int isQuitOrResetRequested(void);
extern int getCareerCompletedChassisCount(void);
extern int stricmp(const char *, const char *);
extern char lbl_8055C794[8];
void checkPlayerGroupListValid(void);
extern void *constructChassisList(int);
extern void isCurrentPlayerGroupListValid(void);
#pragma scheduling invalid_target
/* Tear down the gEventPathGroups array: 4 player blocks of 0x3B10 bytes each, destroyed
 * by destroyPlayerGroup through the MSL runtime's array_delete. */
void destroyEventPathGroups(void) {
    __array_delete(gEventPathGroups, destroyPlayerGroup, 0x3B10, 4);
}
#pragma scheduling on
/* Destroys two embedded element arrays (offset 0x2370, count 2, and base, count 3) and optionally frees the block. */
/* Deleting destructor of one player group in gEventPathGroups: frees its 3 career slot containers at +0 and 2 challenge slot containers at +0x2370, then the group itself when deleteFlags > 0. */ void *destroyPlayerGroup(void *group, int deleteFlags) {
    if (group != 0) {
        __array_delete((char *)group + 0x2370, destroyEffectGroupList, 0xBD0, 2);
        __array_delete(group, destroyEffectGroupList, 0xBD0, 3);
        if (deleteFlags > 0) ((void (*)(void *))fn_80128668)(group);
    }
    return group;
}
#pragma scheduling on
/* Deleting destructor of one 0xBD0-byte effect-group list (vtable sEffectGroupListVtable):
 * re-installs the vtable, destroys the embedded value-file table, deletes its six inline
 * 0x1F4-byte entries at +0x14, resets the container and optionally frees the list itself. */
void *destroyEffectGroupList(void *self, int deleteFlags) {
    struct EffectGroupList {
        void *vtable;        /* +0x00: sEffectGroupListVtable */
        int count;           /* +0x04 */
        void **entryArray;   /* +0x08: the inline entries begin at +0x14 */
        int entryCount;      /* +0x0C */
        int entryCapacity;   /* +0x10: 6 */
    };
    struct EffectGroupList *list = (struct EffectGroupList *)self;
    if (self != 0) {
        list->vtable = sEffectGroupListVtable;
        destroyValueFileTable(list);
        if (&list->entryArray != 0) {
            __array_delete((char *)list + 0x14, destroyEffectGroupEntry, 0x1F4, 6);
            if (&list->entryArray != 0) {
                list->entryArray = 0;
                list->entryCount = 0;
                list->entryCapacity = 0;
            }
        }
        if (deleteFlags > 0) ((void (*)(void *))fn_80128668)(list);
    }
    return list;
}

void resetContainerEntries(void *);
/* Deleting destructor of one 0x1F4-byte effect-group entry (vtable effectGroupEntryVtable):
 * resets the embedded effects, deletes its 6 nw4r::ef::Effect elements at +0x24,
 * clears the entry's state fields, and optionally frees the entry itself. */
void *destroyEffectGroupEntry(void *self, int deleteFlags) {
    struct EffectGroupEntry {
        void *vtable;         /* +0x00 */
        char pad04[0x14];     /* +0x04: active flag and padding */
        void **effectArray;   /* +0x18: the 6 embedded elements at +0x24 */
        int effectCount;      /* +0x1C */
        int effectCapacity;   /* +0x20 */
    };
    struct EffectGroupEntry *entry = (struct EffectGroupEntry *)self;
    if (self != 0) {
        entry->vtable = effectGroupEntryVtable;
        resetContainerEntries(entry);
        if (&entry->effectArray != 0) {
            __array_delete((char *)entry + 0x24, __dt__Q34nw4r2ef6EffectFv_8027D434, 0x3C, 6);
            if (&entry->effectArray != 0) {
                entry->effectArray = 0;
                entry->effectCount = 0;
                entry->effectCapacity = 0;
            }
        }
        if (deleteFlags > 0) {
            ((void (*)(void *))fn_80128668)(entry);
        }
    }
    return entry;
}

/* Destroys this nw4r::ef::Effect instance and optionally frees its storage. */
void *__dt__Q34nw4r2ef6EffectFv_8027D434(void *this, int deleteFlag) {
    if (this) {
        *(void **)this = effectSlotVtable;
        resetEffectEntry(this);
        if (deleteFlag > 0) ((void (*)(void *))fn_80128668)(this);
    }
    return this;
}

/* Constructor of one 0x3B10-byte player block of gEventPathGroups: builds its 3 main effect-group lists at +0 and its 2 secondary lists at +0x2370 (destroyPlayerGroup tears it down). */ void *constructPlayerGroup(void *playerBlock) {
    /* Constructor of one player's 0x3B10-byte block in the global list array
     * gEventPathGroups (4 blocks; the selected player's is at
     * gEventPathGroups + getCurrentIdentSlot() * 0x3B10): builds the block's 3 main lists at
     * +0 and its 2 secondary lists at +0x2370 -- five 0xBD0-byte lists in all.
     * Each list is built by constructEffectGroupList (a header plus 6 inline 0x1F4-byte
     * entries, each holding 6 items) and destroyed by destroyEffectGroupList.  The static
     * initializer initEventPathGroupStatics runs this over the 4 blocks through fn_8002F53C,
     * the runtime's "construct an array of objects" helper; destroyPlayerGroup is this
     * block's matching destructor. */
#define ConstructArray fn_8002F53C /* runtime/array.s: ctor(elem, 1) per element */
#define ListCtor constructEffectGroupList
#define ListDtor destroyEffectGroupList
#define LIST_SIZE 0xBD0 /* one list: header + 6 entries of 0x1F4 + tail */
    ConstructArray(playerBlock, ListCtor, ListDtor, LIST_SIZE, 3);
    ConstructArray((char *)playerBlock + 0x2370 /* past the 3 main lists */,
                   ListCtor, ListDtor, LIST_SIZE, 2);
#undef ConstructArray
#undef ListCtor
#undef ListDtor
#undef LIST_SIZE
    return playerBlock;
}

void *constructEffectGroupEntry(void *);
/* Construct an object with vtable sEffectGroupListVtable and a 6-element inline array of
 * 0x1F4-byte entries at offset 0x14 (constructed with constructEffectGroupEntry, destroyed
 * with destroyEffectGroupEntry). */
/* Construct the effect group list: install its vtable, zero the counts, and initialize the 6-element inline entry array. */ void *constructEffectGroupList(void *list) {
    struct Object {
        void *vtable;
        int count;
        void *arrayBase;
        int arrayUsed;
        int arrayCapacity;
    };
    struct Object *obj = (struct Object *)list;
    obj->vtable = sEffectGroupListVtable;
    obj->count = 0;
    obj->arrayUsed = 0;
    obj->arrayBase = (char *)list + (unsigned short)0x14;
    obj->arrayCapacity = 6;
    fn_8002F53C((char *)list + 0x14, constructEffectGroupEntry, destroyEffectGroupEntry, 0x1F4, 6);
    return list;
}

int freeObjectWhenDeleting6(int object, int deleteFlag) {
    /* Deleting-destructor helper: free the object with the ring allocator (fn_80128668) when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma scheduling invalid_target
/* Default constructor for a 0x1F4-byte container entry (vtable effectGroupEntryVtable):
   initializes its 6-slot embedded array of 0x3C-byte elements at +0x24 and
   clears its active flag at +0x04. */
/* Default constructor for a 0x1F4-byte effect group entry: installs the vtable, points its embedded 6-slot Effect array (+0x24) and clears the active flag (+0x04). */ void *constructEffectGroupEntry(void *thisPtr) {
    int *embeddedEffects;
    *(void **)thisPtr = effectGroupEntryVtable;
    embeddedEffects = (int *)((char *)thisPtr + 0x24);
    *(int **)((char *)thisPtr + 0x18) = embeddedEffects;
    *(int *)((char *)thisPtr + 0x20) = 6;
    *(int *)((char *)thisPtr + 0x1C) = 0;
    fn_8002F53C(embeddedEffects, constructEffectSlot, __dt__Q34nw4r2ef6EffectFv_8027D434, 0x3C, 6);
    *(char *)((char *)thisPtr + 4) = 0;
    return thisPtr;
}
#pragma scheduling on
/* CodeWarrior deleting-destructor helper: free the object through C++ operator delete
 * (fn_80128668, MemFreeRing mode 3) when deleting, then return it. */
#define freeCppObject fn_80128668 /* C++ "new" deallocator: MemFreeRing(object, 3) */
/* Free the object through C++ operator delete when deleting, then return it. */ int freeObjectWhenDeleting7(int object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        freeCppObject();
    }
    return object;
}
#undef freeCppObject

/* Constructs an nw4r::ef::Effect object (vtable variant at effectSlotVtable):
 * installs the vtable, clears the active flag at +0x04, and initializes the
 * embedded 5-entry data block at +0x14. */
/* Constructs one nw4r::ef::Effect slot: installs the vtable, clears the active flag, initializes its 5-entry data block. */ void *constructEffectSlot(void *effect)
{
    char *raw = (char *)effect;
    *(void **)raw = effectSlotVtable;
    raw[4] = 0;
    initEffectDataBlock((int *)(raw + 0x14));
    return effect;
}

/* CodeWarrior deleting-destructor of the empty base sub-object at effectSlotVtable+0xA8 (nw4r::ef Effect hierarchy, next to freeObjectWhenDeleting6/7 at +0x58/+0x70): nothing to release, so it just frees the object through the ring heap when shouldFree is set and returns it. */ int freeObjectWhenDeleting8(int object, int shouldFree) {
    /* CodeWarrior deleting-destructor helper: free the object when deleting, then return it. */
    if (object != 0 && shouldFree > 0) {
        fn_80128668();
    }
    return object;
}

#pragma cplusplus on
extern "C" void getTrackDisplayName(void *__restrict selection) {
#define getEntry getContestSlotEntry
#define getRecord getEveRecord
#define localize getEventDisplayName
#define kTrackFlagKey lbl_8055C77C
#define kTrackValueKey lbl_8055C774
    /* Choose the localized track/record name for a selection entry: ask the entry's
       property object (at +0x20) whether the "track" key exists; if so localize that
       key's value, otherwise localize the +8 field of the record named by entry+4. */
    class PropertyBag {
    public:
        virtual void unused0();
        virtual int hasKey(int key);
        virtual void unused2();
        virtual int getKey(int key);
    };
    struct SelectArgs { unsigned char pad[0xC]; int id; };
    int id = ((struct SelectArgs *)selection)->id;
    void *entry = getEntry(id);
    void *props = *(void **)((char *)entry + 0x20);
    if (((PropertyBag *)props)->hasKey((int)&kTrackFlagKey) != 0) {
        props = *(void **)((char *)entry + 0x20);
        localize(((PropertyBag *)props)->getKey((int)&kTrackValueKey));
    } else {
        localize(getRecord(*(int *)((char *)entry + 4)) + 8);
    }
#undef kTrackValueKey
#undef kTrackFlagKey
#undef localize
#undef getRecord
#undef getEntry
}

#pragma cplusplus on
#pragma scheduling on
extern "C" void getContestDisplayName(void *__restrict selection) {
    struct SelectArgs { unsigned char pad[0xC]; int id; };
    class PropertyBag {
    public:
        virtual void unused0();
        virtual void unused1();
        virtual void unused2();
        virtual int getNamedKey(int key);
    };
    /* Look up the contest slot entry for selection+0xC's id and call its property
     * object's "name" getter (virtual slot 3, entry+0x20). */
    int id = ((struct SelectArgs *)selection)->id;
    void *entry = getContestSlotEntry(id);
    void *props = *(void **)((char *)entry + 0x20);
    ((PropertyBag *)props)->getNamedKey((int)&kNameKey);
}
/* UI callback: resolve a selection's contest entry and pass its event id to the event-name lookup. */ extern "C" void getEventDisplayNameForSelection(const void *selection) {
    /* UI callback: read the contest id from selection+0xC, look up its 0x28-byte
     * contest entry, and pass the entry's event id (entry+8) to the event-name lookup. */
    int contestId = *(const int *)((const char *)selection + 0xC);
    getEventNameById(*(int *)((char *)getContestSlotEntry(contestId) + 8));
}

#pragma push
#pragma processor 750
/* UI callback: resolve a selection's contest entry and pass its event-type id to the race event display-name lookup. */ extern "C" void getRaceEventDisplayNameForSelection(const void *arg0) {
    #define GetStateEntry getContestSlotEntry
    #define LookupEventTypeName getRaceEventDisplayName
    /* Validate the event-type id stored at +8 of the per-slot state entry
     * selected by the id at arg0+0xC, by asking for its display name (logs if
     * unknown). */
    int entryId = *(const int *)((const char *)arg0 + 0xC);
    LookupEventTypeName(*(int *)((char *)GetStateEntry(entryId) + 8));
    #undef LookupEventTypeName
    #undef GetStateEntry
}
#pragma pop
extern "C" void setContestFriendlyName(void *__restrict selection) {
    struct InArgs { unsigned char pad[0xC]; int id; };
    class Obj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3(int);
    };
    /* UI callback: read the contest id from selection+0xC, look up its 0x28-byte
     * state-table entry, and call the property handler stored at entry+0x20 with
     * the "friendly_name" key. */
    int id = ((struct InArgs *)selection)->id;
    void *entry = getContestSlotEntry(id);
    void *handler = *(void **)((char *)entry + 0x20);
    ((Obj *)handler)->v3((int)contestFriendlyNameKey);
}
#pragma cplusplus off
#pragma scheduling on
/* Getter, vtable slot 8 of the effect vtable effectSlotVtable: the int at +0x34, the
 * value findEffectThresholdIndex matches against the effect's five thresholds at +0x14 when
 * the valid flag at +0x38 is set. */
int getEffectMatchValue(void *effect) {
    return *(int *)((char *)effect + 0x34);
}
typedef int (*Fn8027D858)(void *, int);
#pragma cplusplus on
/* If obj's id-valid flag (byte at 0x38) is set, call the vtable's slot-0x30 method
 * with the id at 0x34 and return its result; otherwise return -1. */
/* If the effect's valid flag (+0x38) is set, call vtable slot 0x30 with the id at +0x34 and return its result; otherwise return -1. */ extern "C" int findEffectThresholdIndex(void *effect) {
    class EffectObj {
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
        virtual int v10(int);
    };
    if (*(unsigned char *)((char *)effect + 0x38) != 0) {
        return ((EffectObj *)effect)->v10(*(int *)((char *)effect + 0x34));
    }
    return -1;
}
#pragma cplusplus off
/* Effect method: index of the first of the effect's five threshold values
 * (ints at +0x14) that lies within [0, limit]; the limit is passed through in r4. */
void findEffectThresholdIndexWithinLimit(void *effect) {
    findIndexWithinLimit((char *)effect + 0x14);
}

extern void getArrayElement(void *);
/* Effect getter: return the element at `index` of the effect object's embedded int array at +0x14
 * (getArrayElement(effect + 0x14, index); the index passes through in r4). */
int getEffectDataElement(void *effect, int index) {
    return ((int (*)(void *, int))getArrayElement)((char *)effect + 0x14, index);
}

/* Return the int field at offset 0xC of the nw4r::ef effect object. */
/* Effect field getter: return the int field at offset 0xC of the effect object. */ int getEffectField0xC(void *effect) {
    return ((int *)effect)[3];
}

/* Return the int field at offset 0x30 of the nw4r::ef effect object. */
/* Return the int field at offset 0x30 of the nw4r::ef effect object. */ int getEffectField30(void *effect) { return *(int *)((char *)effect + 0x30); }

/* Return the int field at offset 0x28 of the nw4r::ef effect object. */
/* Return the int field at offset 0x28 of the nw4r::ef effect object (the vtable slot-0x38 getter). */ int getEffectField28(void *effect) {
    return *(int *)((char *)effect + 0x28);
}

#pragma cplusplus on
/* Return the effect's 5-entry data block element (+0x14) indexed by the int field at +0x28 (the vtable slot-0x38 getter). */ extern "C" void getIndexedEffectData(void *effect) {
    /* Forward v12() result to getArrayElement on the embedded object at +0x14. */
    class Obj {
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
        virtual int v12();
    };
    int value = ((Obj *)effect)->v12();
    ((int (*)(void *, int))getArrayElement)((char *)effect + 0x14, value);
}
#pragma cplusplus off
/* Effect field getter: return the int field at offset 0x2C of the nw4r::ef effect object. */
int getEffectField2C(void *effect) { return *(int *)((char *)effect + 0x2C); }

/* Effect field getter: return the int field at offset 0xC of the effect object. */
int getEffectField0C(void *effect) {
    return ((int *)effect)[3];
}

/* Effect field getter: return the int field at offset 0x10 of the effect object. */
int getEffectField10(void *effect) {
    return ((int *)effect)[4];
}

/* Effect field getter: return the int field at offset 0x14 of the effect object. */
int getEffectField14(void *effect) {
    return ((int *)effect)[5];
}

/* Return the int field at offset 0x1C of the nw4r::ef effect object (sibling getters cover +0xC/+0x28/+0x30). */ int getEffectField0x1C(void *effect) { return *(int *)((char *)effect + 0x1C); }

/* Returns the address of the index-th 0x3C-byte effect element in the array whose base pointer is stored at +0x18 of the effect container. */ int getEffectArrayElement(void *container, int index) {
    // Return the address of the index-th 0x3C-byte effect element in the container's embedded array (base at +0x18).
    return ((int *)container)[6] + index * 0x3C;
}

/* Entry field getter: return the first byte of the 4-byte field at offset 0x1F0 of the entry
  * (the sibling byte getters cover the remaining bytes of the field). */
unsigned char getEntryByte1F0(void *entry) {
    return ((unsigned char *)entry)[0x1F0];
}

/* Return the second byte of the 4-byte field at offset 0x1F0 of the entry (sibling byte getters cover 0x1F0/0x1F2/0x1F3). */ unsigned char getEntryByte1F1(void *entry) { return ((unsigned char *)entry)[0x1F1]; }

/* Return the third byte of the 4-byte field at offset 0x1F0 of the entry. */
/* Return the third byte of the 4-byte field at offset 0x1F0 of the entry (siblings getEntryByte1F0/1F1/1F3 cover the other bytes). */ unsigned char getEntryByte1F2(void *entry) { return ((unsigned char *)entry)[0x1F2]; }

/* Entry field getter: return the fourth byte of the 4-byte field at offset 0x1F0
 * of the entry (siblings getEntryByte1F0/1F1/1F2 cover the lower bytes). */
unsigned char getEntryByte1F3(void *entry) {
    return ((unsigned char *)entry)[0x1F3];
}

/* Return the address of the embedded field at offset 0x18C of base. */
/* Return the address of the embedded field at offset 0x18C of obj (address getter, like getEffectArrayElement). */ int getFieldAddress18C(int obj) {
    return obj + 0x18C;
}

/* Return the int field at offset 0xC of the nw4r::ef effect object (a second copy of getEffectField0C). */
/* Effect field getter: return the int field at offset 0xC of the effect object. */ int getEffectField0C2(void *effect) {
    return ((int *)effect)[3];
}

/* Address of the index-th 0x1F4-byte element in the container's table (base pointer at +0x8). */
/* Effect-group-list virtual: address of the index-th 0x1F4-byte entry in the list's inline entry array (base at +0x8). */ int getEffectGroupListEntryAddress(void *container, int index) {
    return ((int *)container)[2] + index * 0x1F4;
}

/* Effect-group-list getter: the tail byte at +0xBCC (after the six 0x1F4-byte
 * entries), the flag loadValueFileIntoTable stores when loading a value file. */
unsigned char getEffectGroupListLoadFlag(void *list) { return ((unsigned char *)list)[0xBCC]; }

/* Career-results save-block chunk callback: events 0 and 2 clear the 4-player 0x20-byte score block; all other events are ignored. */ void careerResultsChunkCallback(int event) {
    /* Career-result save-block callback: on events 0 or 2, clear the whole 4-player score block. */
    if (event == 1) {
        return;
    }
    if (event < 1) {
        if (event < 0) {
            return;
        }
    } else if (event >= 3) {
        return;
    }
    memset(gCareerResults, 0, 0x20);
}

  extern char gCareerResults[];
  extern int memset(void *, int, unsigned int);
  extern char sCareerSlotClearedLog[];
  extern void Abend_Log(char *, ...);
/* Handles a per-slot career/path event; for event 0 logs the cleared slot and zeroes its 8-byte state entry. */
/* Career (PCRR) identity-clear callback: for event 0 log that slot `slotIndex` was cleared and zero that slot's 8-byte record in gCareerResults. */ void careerSlotClearedCallback(int slotIndex, int event) {
    switch (event) {
    case 0:
        Abend_Log(sCareerSlotClearedLog, slotIndex);
        memset(gCareerResults + slotIndex * 8, 0, 8);
        break;
    default:
        break;
    }
}

__declspec(section ".data") extern char gCareerResults[];
void updateCareerResults(void) {
    /* Update the current player's 8-byte career-result entry: word 0 accumulates the
     * full resource sizes of the 3 player groups; word 1 gets the loaded/declared
     * resource-size ratio as a 0..100 score (negative results clamped to 0). */
    int groupSizeSum, groupSizeTotal;
    int loadedSizeSum, loadedWeight;
    int *playerEntry;
    int percent;
    int i;
    int total;
    int weight;
    int j;
    int playerIndex;
    int clampedScore;
    playerIndex = getCurrentIdentSlot() << 3;
    playerEntry = (int *)((char *)&gCareerResults + playerIndex);
    playerEntry[0] = 0;
    i = 0;
    do {
        sumPlayerGroupFullResourceSizes(i, &groupSizeSum, &groupSizeTotal);
        playerEntry[0] += groupSizeSum;
        i++;
    } while (i < 3);
    total = 0;
    weight = 0;
    j = 0;
    do {
        sumPlayerGroupLoadedResourceSizes(j, &loadedSizeSum, &loadedWeight);
        j++;
        total += loadedSizeSum;
        weight += loadedWeight;
    } while (j < 3);
    percent = total * 100 / weight;
    percent &= (-percent & ~percent) >> 31; /* clamp negative scores to 0 */
    clampedScore = percent >= 100 ? 100 : percent;
    playerEntry[1] = clampedScore;
}

extern int kNameKey;
extern int lbl_8055C77C;
extern int lbl_8055C774;
extern int getEveRecord(int);
extern void getEventDisplayName(int);
extern void MemcardRegisterChunk(int, int, void *, int, void *);
extern void registerIdentCallback(void *);
extern void careerResultsChunkCallback(int);
extern void careerSlotClearedCallback(int, int);
/* Register the career-result save block (ID 'PCBR') and its load/slot-clear callback. */
/* Registers the career-result save block: memcard chunk 'PCRR' (gCareerResults, 0x20 bytes) with careerResultsChunkCallback, plus the careerSlotClearedCallback identity callback. */ void registerCareerResultsChunk(void) {
    MemcardRegisterChunk(0x50435252, 1, &gCareerResults, 0x20, careerResultsChunkCallback);
    registerIdentCallback(careerSlotClearedCallback);
}

#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" void *createRecordCollection(int arg0)
{
  class Handle {
  public:
    virtual void release(int flag);
    virtual void add(int id, int a, int b);
  };
  int flagA;
  int bit2;
  int cnt;
  int i;
  int limit;
  int filtered;
  int bit1;
  int bit1Zero;
  Ent_8027DB40 *e;
  int *info;
  Handle *obj;
  int b;
  int c;
  flagA = arg0 & 1;
  bit1 = (arg0 >> 1) & 1;
  bit2 = (arg0 >> 2) & 1;
  if (getResetRequestedFlag() != 0)
  {
    flagA = 1;
  }
  limit = getMaxExcitePoints();
  filtered = ((flagA == 0) && (((int (*)(int)) checkPlayerGroupListValid)(0) == 0)) ? 1 : 0;
  cnt = 0;
  for (i = 0; i < getUnlockableCount(); i++)
  {
    e = getUnlockableEntry(i);
    if ((((((filtered & 0xFF) == 0) || (e->val <= limit)) && (e != 0)) && (stricmp(e->name, lbl_8055C794) == 0)) && (countVehiclesByName(e->id) > 0))
    {
      cnt++;
    }
  }

  if (isUnlockSubsystemBusy() != 0)
  {
    cnt++;
  }
  if (isQuitOrResetRequested() != 0)
  {
    cnt++;
  }
  obj = (0, (Handle *) constructChassisList(cnt));
  bit1Zero = !bit1;
  for (i = 0; i < getUnlockableCount(); i++)
  {
    e = getUnlockableEntry(i);
    if (((((filtered == 0) || (e->val <= limit)) && (e != 0)) && (stricmp(e->name, lbl_8055C794) == 0)) && (countVehiclesByName(e->id) > 0))
    {
      info = findRecordByName(e->id, 0);
      bit1 = 1;
      if ((flagA == 0) && (isCarUnlockableAllowed(e->id) == 0))
      {
        bit1 = 0;
      }
      b = ((!(info[0xA0 / 4] & 2)) && (info[8 / 4] != info[4 / 4])) ? 1 : 0;
      if ((bit1 == 0) && (bit2 != 0))
      {
        continue;
      }
      c = ((b != 0) && ((flagA != 0) || ((bit1Zero != 0) && (isUnlockableWithinLimits(e->id) != 0)))) ? 1 : 0;
      obj->add(e->id, bit1, c);
    }
  }

  if (isUnlockSubsystemBusy() != 0)
  {
    obj->add(getAllExtremesChassisUnlocked(), 1, 0);
  }
  if (isQuitOrResetRequested() != 0)
  {
    obj->add(getCareerCompletedChassisCount(), 1, 0);
  }
  return obj;
}
#pragma cplusplus off
/* Runs fn_8027E0C8's task under "career" mode: switches the current game mode
 * to career (loading it if a different one is active), invokes the task with
 * getPlayerGroupSlot as its data-block callback for the given screen, then restores
 * the mode that was active on entry if the task left a different one. */
/* Run a career screen (fn_8027E0C8's task with getPlayerGroupSlot) under career mode, restoring the entry game mode afterwards. */ void runCareerScreen(int screenIndex) {
    int prevMode;
    int currentMode;

    gModeSwitchBusy = 1;
    prevMode = getGameMode();
    if (prevMode != MODE_CAREER) {
        if (prevMode != MODE_NONE) unloadModeResources();
        loadModeResourcesThunk(MODE_CAREER);
    }
    fn_8027E0C8(getPlayerGroupSlot, screenIndex);
    gModeSwitchBusy = 0;
    currentMode = getGameMode();
    if (prevMode != currentMode) {
        if (currentMode != MODE_NONE) unloadModeResources();
        if (prevMode != MODE_NONE) loadModeResourcesThunk(prevMode);
    }
}

/* Tail-call alias for isCurrentPlayerGroupListValid; its result stays in r3 for the caller. */ void checkPlayerGroupListValid(void) {
    /* Alias that forwards to isCurrentPlayerGroupListValid: validates every entry of the current
     * player's primary group list (the group index is passed through in r3). */
    isCurrentPlayerGroupListValid();
}

/* Attract-menu setup: free event-path groups, seed contest results, rebuild player-group entries, refresh career results. */ void initAttractMenuState(void) {
    /* Reset the effect and score state: release cached effect references, rebuild
       the effects for mode 0x130, and refresh the current player's score entry. */
    clearEventPathGroups();
    recordSeedContestResults();
    initPlayerGroupEventEntries();
    updateCareerResults();
}

#pragma dont_inline on
/* Return the career result score (first s32 of the 8-byte slot) of the given player. */ int getCareerResultScore(int playerIndex) {
    return *(int *)((char *)&gCareerResults + playerIndex * 8);
}
#pragma dont_inline reset

/* OS alarm callback: refresh the value tied to the currently selected ident.
   Reads the active index with getCurrentIdentSlot and reads that entry's first word
   from the 8-byte-record table at gCareerResults via getCareerResultScore. The alarm
   itself is unused. */
int getCurrentPlayerCareerScore(void) {
    /* Return the career-result score of the currently selected ident: read the active
       ident slot and take the first word of that slot's 8-byte record in gCareerResults. */
    return getCareerResultScore(getCurrentIdentSlot());
}

/* Return the temporary rank override (gRankOverride) set during scene setup, or -1 when none is active. */ void* getRankOverride(void) {
#define rankOverride gRankOverride
    /* Get the temporary rank override set during scene setup (-1 = none). */
    return rankOverride;
#undef rankOverride
}

/* Empty stub: callers pass (arg0, object, value) — amasterForwardAndScaleTuning does so right
   after scaling the object's float at +0x50 — but all arguments are ignored
   and nothing is done; compiles to a bare 'blr'. */
/* Empty tuning hook called after scaling in amasterForwardAndScaleTuning; ignores all arguments. */ void noopForwardAndScaleTuning(int arg0, void *arg1, float arg2) {
}

extern void *createRecordCollection(int);
extern void *constructChassisList(int);
extern int fn_8024DAE0(int, int, int, void *, int);
extern char lbl_80347E30[];
extern char lbl_80347E40[];
#pragma cplusplus on
/* Look up the "vehicle_map"/"default_vehicle" entry for the given record and pass it to fn_8024DAE0:
 * if present wrap the found vehicle id in a handle (constructChassisList), otherwise build a default list (createRecordCollection). */
/* Look up the "vehicle_map"/"default_vehicle" entry for a record and pass it on: if present wrap the found vehicle id in a handle, otherwise build a default record collection, then release the handle. */ extern "C" int resolveDefaultVehicle(int arg0, int arg1, int arg2, int arg3, int arg4) {
    extern void setRecordEntryCount(int);
    extern int getEveRecord(int);

    class Result {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual int vfunc_18(const char *key, int flag);
    };
    class Inner {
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
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual Result *vfunc_5c(const char *key);
    };
    class Handle {
    public:
        virtual void release(int flag);
        virtual void vfunc_0c(int found, int a, int b);
    };
    struct Obj {
        unsigned char pad[0x80];
        Inner *inner;
    };

    setRecordEntryCount(1);
    void *manager = (void *)getEveRecord(arg2);
    int found = 0;
    if (manager != 0) {
        Inner *inner = ((Obj *)manager)->inner;
        if (inner != 0) {
            int check = (int)inner->vfunc_5c(lbl_80347E30);
            if (((unsigned int)(-check | check) >> 31) != 0) {
                inner = ((Obj *)manager)->inner;
                Result *r = inner->vfunc_5c(lbl_80347E30);
                found = r->vfunc_18(lbl_80347E40, 0);
            }
        }
    }
    if (found == 0) {
        manager = createRecordCollection(0);
    } else {
        manager = constructChassisList(1);
        ((Handle *)manager)->vfunc_0c(found, 1, 0);
    }
    int result = fn_8024DAE0(arg0, arg1, 0, manager, arg3);
    if (manager != 0) {
        ((Handle *)manager)->release(1);
    }
    return result;
}
#pragma cplusplus off
void *getEventContestEntry(int, int);
void MSingle_DoEventFromArgs(void *);
void runContestEvent(int resultBuf, int contestSlot, int param) {
    /* For the contest in contestSlot: take its event context from the slot table
     * entry (+4), scan downward from the event record's entry count (+0x70) for
     * the contest entry whose id matches the slot (found index, -1 if none), then
     * pack context, found index, param and result buffer and run the event
     * through MSingle_DoEventFromArgs (MSingle_DoEvent). */
    struct EventArgs {
        int contextId;
        int foundIndex;
        int param;
        int resultBuf;
    } args;
    int index;
    int key = contestSlot;
    void *slot;

    slot = getContestSlotEntry(contestSlot);
    args.contextId = *(int *)((char *)slot + 4);
    args.foundIndex = -1;
    index = *(int *)((char *)((void *(*)(int))getEveRecord)(args.contextId) + 0x70);
    goto test;
loop:
    if (key != *(int *)getEventContestEntry(args.contextId, index)) {
        goto test;
    }
    args.foundIndex = index;
test:
    if (index-- > 0) {
        goto loop;
    }
    args.param = param;
    args.resultBuf = resultBuf;
    MSingle_DoEventFromArgs(&args);
}

extern void *getCarDef(int arg0);
extern void *getVehicleByIndex(void *arg0);
extern void *getVehicleByNumber(int arg0);
extern void applyDriverSelection(int arg0, int arg1, int arg2, int arg3);
extern int getCurrentIdentSlot(void);
extern void getIdentSlotName(void);
extern void setIdentSlotName(int arg0);
extern void getInputNibble(void);
extern void initLeagueEntry(int arg0);
extern void setExcitePointsCapped(int arg0);
extern void resetPlayerDriver(int arg0);
extern void initCareerManagerThunk(void);
extern void destroyCareerManagerThunk(void);
extern int selectMenuItemValue(int *arg0, void *arg1, unsigned char *arg2);
extern int areAllListEntriesValid(void *arg0);
extern int getUnlockableValue(void *arg0);
extern int fn_8001931C(void *arg0);
extern int isCarUnlockPending(void);
extern int displayCarUnlockStatusMessage(void);
extern void fillAchievementCounterValuesThunk(int *arg0);
extern void buildAndPlaySequenceBuffer(int arg0, int arg1, void *arg2, int *arg3);
extern void fn_8025A204(void);
extern void finalizeAchievementsThunk(void);
extern void saveGameNow(void);
#pragma dont_inline on
void fn_8027E0C8(void *arg0, int arg1)
{
  int chain28b;
  int chain20;
  int chain48;
  int chain40;
  int info;
  int bab1;
int __repair_phase_bab1;
  void *list;
  int v22;
  int v21;
  
  int v20;
  int v19;
  int flag18;
  int a194CC;
  void *item;
  int idx14;
  int idx16;
  int spE8;
  unsigned char buf[0xB0];
  unsigned char frame[0x14];
  int z[3];
  int key;
  int sp10;
  int spC;
  void *cb;
  int sel;
  int a19604;
  void *sub;
  int flag29;
  int cnt30;
  void *obj29;
  int diff;
  int a19604new;
  void *t0;
  void *t1;
  int chain28_1;
  int chain28_2;
  int flagCheck;
  int a19604old;
  int tmpFlag;
  int tmp20;
  int flagSecond;
  int j16;
  cb = arg0;
  key = -1;
  spE8 = *((int *) (((char *) getCarDef(0)) + 4));
  sp10 = *((int *) (((char *) getVehicleByIndex(*((void **) (((char *) getCarDef(0)) + 0x4C)))) + 4));
  spC = *((int *) (((char *) getCarDef(0)) + 0x50));
  list = ((void *(*)(int)) cb)(arg1);
  initCareerManagerThunk();
  memset(frame, 0, 0x14);
  while (selectMenuItemValue(&key, list, frame) != 0)
  {
    memset(frame, 0, 0x14);
    if (((int (*)(int *, int *, int, int)) resolveDefaultVehicle)(&sp10, &spC, *((int *) (((char *) getContestSlotEntry(key)) + 4)), arg1) != 0)
    {
    int idx16;
      idx14 = -1;
      idx16 = -1;
      v22 = 0;
      v21 = 0;
      v20 = 0;
      v19 = 0;
      flag18 = 1;
      for (chain28b = 0; chain28b < ((int (*)(void *)) (*((void **) (((char *) (*((void **) list))) + 0xC))))(list); chain28b++)
      {
        item = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) list))) + 0x10))))(list, chain28b);
        sel = ((int (*)(void *)) (*((void **) (((char *) (*((void **) item))) + 0x20))))(item);
        flag18 = ((flag18 != 0) && (sel != 0)) ? (1) : (0);
        for (a19604 = 0; a19604 < ((int (*)(void *)) (*((void **) (((char *) (*((void **) item))) + 0x18))))(item); a19604++)
        {
          sub = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) item))) + 0x1C))))(item, a19604);
          if (key == ((int (*)(void *)) (*((void **) (((char *) (*((void **) sub))) + 0x20))))(sub))
          {
            idx16 = a19604;
            idx14 = chain28b;
            v22 = ((int (*)(void *)) (*((void **) (((char *) (*((void **) sub))) + 0x40))))(sub);
            v21 = ((int (*)(void *)) (*((void **) (((char *) (*((void **) sub))) + 0x48))))(sub);
            v20 = sel;
            v19 = ((int (*)(void *)) (*((void **) (((char *) (*((void **) item))) + 0x28))))(item);
          }
        }

      }

      t0 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) list))) + 0x10))))(list, idx14);
      t1 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) t0))) + 0x1C))))(t0, idx16);
      chain28_1 = ((int (*)(void *)) (*((void **) (((char *) (*((void **) t1))) + 0x28))))(t1);
      __repair_phase_bab1 = areAllListEntriesValid(list);
      info = (int) getVehicleByNumber(sp10);
      flag29 = 0;
      flagCheck = !((*((int *) (((char *) info) + 0xA0))) & 2);
      if ((flagCheck != 0) && (isUnlockableWithinLimits(info + 0x2C) != 0))
      {
        flag29 = 1;
      }
      a194CC = isUnlockSubsystemBusy();
      a19604old = isQuitOrResetRequested();
      destroyCareerManagerThunk();
      applyDriverSelection(0, spE8, sp10, spC);
      getCurrentIdentSlot();
      ((void (*)(int, int)) setIdentSlotName)(((int (*)(void)) getIdentSlotName)(), 0);
      ((void (*)(int, int)) initLeagueEntry)(((int (*)(void)) getInputNibble)(), 0);
      setExcitePointsCapped(((int (*)(int)) checkPlayerGroupListValid)(0) == 0);
      t0 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) list))) + 0x10))))(list, idx14);
      if (((int (*)(void *)) (*((void **) (((char *) (*((void **) t0))) + 0x20))))(t0) != 0)
      {
        sel = 0;
      }
      else
        if (arg1 || v21)
      {
        t0 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) list))) + 0x10))))(list, idx14);
        t1 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) t0))) + 0x1C))))(t0, idx16);
        sel = ((int (*)(void *)) (*((void **) (((char *) (*((void **) t1))) + 0x38))))(t1);
      }
      else
      {
        t0 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) list))) + 0x10))))(list, idx14);
        t1 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) t0))) + 0x1C))))(t0, idx16);
        sel = ((int (*)(void *)) (*((void **) (((char *) (*((void **) t1))) + 0x38))))(t1);
      }
      gRankOverride = (void *) sel;
      memset(buf, 0, 0xB0);
      runContestEvent((int) buf, key, arg1);
      gRankOverride = (void *) (-1);
      resetPlayerDriver(0);
      setExcitePointsCapped(0);
      list = ((void *(*)(int)) cb)(arg1);
      initCareerManagerThunk();
      if (((int *) buf)[2] > 0)
      {
        updateCareerResults();
        t0 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) list))) + 0x10))))(list, idx14);
        t1 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) t0))) + 0x1C))))(t0, idx16);
        chain28_2 = ((int (*)(void *)) (*((void **) (((char *) (*((void **) t1))) + 0x28))))(t1);
        cnt30 = 0;
        if ((flagCheck != 0) && (isUnlockableWithinLimits(info + 0x2C) != 0))
        {
          cnt30 = 1;
        }
        z[0] = 0;
        z[1] = 0;
        z[2] = 0;
        fillAchievementCounterValuesThunk(z);
        obj29 = constructChassisList(2);
        if ((flag29 == 0) && (cnt30 != 0))
        {
          ((void (*)(void *, int, int, int)) (*((void **) (((char *) (*((void **) obj29))) + 0xC))))(obj29, getUnlockableValue((char *) (info + 0x2C)), 1, 0);
          info = fn_8001931C(((char *) info) + 0x2C);
          ((void (*)(void *, int, int)) (*((void **) (((char *) (*((void **) obj29))) + 0x10))))(obj29, ((int (*)(void *)) (*((void **) (((char *) (*((void **) obj29))) + 0x14))))(obj29) - 1, info);
        }
        if ((a194CC == 0) && (isCarUnlockPending() != 0))
        {
          ((void (*)(void *, int, int, int)) (*((void **) (((char *) (*((void **) obj29))) + 0xC))))(obj29, getAllExtremesChassisUnlocked(), 1, 0);
          a194CC = displayCarUnlockStatusMessage();
          ((void (*)(void *, int, int)) (*((void **) (((char *) (*((void **) obj29))) + 0x10))))(obj29, ((int (*)(void *)) (*((void **) (((char *) (*((void **) obj29))) + 0x14))))(obj29) - 1, a194CC);
        }
        buildAndPlaySequenceBuffer(z[1], z[2], obj29, &spC);
        if (obj29 != 0)
        {
          ((void (*)(void *, int)) (*((void **) (((char *) (*((void **) obj29))) + 8))))(obj29, 1);
        }
        fn_8025A204();
        finalizeAchievementsThunk();
        if (((int (*)(void *)) (*((void **) (((char *) (*((void **) list))) + 0x14))))(list) != 0)
        {
          t0 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) list))) + 0x10))))(list, idx14);
          t1 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) t0))) + 0x1C))))(t0, idx16);
          chain40 = ((int (*)(void *)) (*((void **) (((char *) (*((void **) t1))) + 0x40))))(t1);
          t0 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) list))) + 0x10))))(list, idx14);
          t1 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) t0))) + 0x1C))))(t0, idx16);
          chain48 = ((int (*)(void *)) (*((void **) (((char *) (*((void **) t1))) + 0x48))))(t1);
          t0 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) list))) + 0x10))))(list, idx14);
          chain20 = ((int (*)(void *)) (*((void **) (((char *) (*((void **) t0))) + 0x20))))(t0);
          t0 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) list))) + 0x10))))(list, idx14);
          chain28b = ((int (*)(void *)) (*((void **) (((char *) (*((void **) t0))) + 0x28))))(t0);
          idx14 = areAllListEntriesValid(list);
          flagSecond = 1;
          for (j16 = 0; j16 < ((int (*)(void *)) (*((void **) (((char *) (*((void **) list))) + 0xC))))(list); j16++)
          {
            tmpFlag = flagSecond;
            flagSecond = 0;
            if (tmpFlag)
            {
              t0 = ((void *(*)(void *, int)) (*((void **) (((char *) (*((void **) list))) + 0x10))))(list, j16);
              tmp20 = ((int (*)(void *)) (*((void **) (((char *) (*((void **) t0))) + 0x20))))(t0);
              if (tmp20 != 0)
              {
                flagSecond = 1;
              }
            }
          }

          a19604new = isQuitOrResetRequested();
          diff = chain28_2 - chain28_1;
          *((int *) (frame + 4)) = diff;
          frame[0] = (diff > 0) ? (1) : (0);
          *((int *) (frame + 8)) = key;
          frame[0xC] = ((v22 == 0) && (chain40 != 0)) ? (1) : (0);
          frame[0xD] = ((v21 == 0) && (chain48 != 0)) ? (1) : (0);
          frame[0xE] = ((v20 == 0) && (chain20 != 0)) ? (1) : (0);
          frame[0xF] = ((v19 == 0) && (chain28b != 0)) ? (1) : (0);
          frame[0x10] = ((flag18 == 0) && (flagSecond != 0)) ? (1) : (0);
          frame[0x11] = ((__repair_phase_bab1 == 0) && (idx14 != 0)) ? (1) : (0);
          frame[0x12] = ((a19604old == 0) && (a19604new != 0)) ? (1) : (0);
        }
      }
      saveGameNow();
    }
  }

  destroyCareerManagerThunk();
}
