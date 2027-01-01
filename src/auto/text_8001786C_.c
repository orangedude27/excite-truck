typedef signed long s32;
typedef s32 (*UnkFunc)(s32);

/* A driver/vehicle pairing list, 0x48 bytes: up to 8 driver numbers at +0x4 and
 * the number of the vehicle each of them drives at +0x28, each half carrying a
 * count of its own. */
typedef struct EntryPairList {
    s32 driverCount;
    s32 driverNums[8];
    s32 vehicleCount;
    s32 vehicleNums[8];
} EntryPairList;

/* One driver record (stride 0x5C): the fixed base table sBaseDrivers followed
 * by the ones read from the DAV data (sDriverInfoList).  Only the fields this file
 * touches are named; see src/auto/text_80016354_.c for the rest. */
typedef struct DriverInfo {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 number;         /* unique driver number */
    /* 0x08 */ char name[0x40];
    /* 0x48 */ s32 unk_0x48;
    /* 0x4C */ s32 vehicleIndex;   /* index of the VehicleInfo this driver drives */
    /* 0x50 */ s32 vehicleOverride;
    /* 0x54 */ s32 unk_0x54[2];
} DriverInfo;

/* One vehicle record (stride 0xA8): the fixed base table sBaseVehicleTable followed
 * by the ones read from the DAV data (gVehicleInfoList). */
typedef struct VehicleInfo {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 number;         /* unique vehicle number */
    /* 0x08 */ s32 linkedNumber;   /* number of the vehicle this one is tied to */
    /* 0x0C */ s32 unk_0x0C[8];
    /* 0x2C */ char name[0x24];
    /* 0x50 */ s32 unk_0x50[5];
    /* 0x64 */ s32 altVehicles[12]; /* alternate vehicle numbers it can be given */
    /* 0x94 */ s32 altIndex;       /* which alternate is in use, -1 for none */
    /* 0x98 */ s32 altCount;
    /* 0x9C */ s32 carClass;       /* car class of the name at +0x2C */
    /* 0xA0 */ s32 flags;
    /* 0xA4 */ s32 classMask;
} VehicleInfo;

#define VEHICLE_CLASS_UNCLASSIFIED 6 /* findChassisClassType's answer for an unknown name */

/* Driver/vehicle record accessors (src/auto/text_80016354_.c) and the pairing
 * list helpers defined below in this file. */
#define GetBaseEntryCount         getRecordEntryCount /* records in the fixed base tables */
#define GetBaseDriver             getBaseDriver /* DriverInfo *by index in sBaseDrivers */
#define GetVehicleByIndex         getVehicleByIndex /* VehicleInfo *by index */
#define GetDynamicVehicleCount    getVehicleInfoCount /* number of dynamic vehicle records */
#define GetVehicleByNumber        getVehicleByNumber /* VehicleInfo *by number */
#define SetDriverVehicleOverride  setDriverVehicleOverride /* driver number, vehicle number */
#define GetCarClass               findChassisClassType /* car class of a vehicle name */
#define debug_printf              Abend_Log /* debug console print */
#define STR_UNCLASSIFIED_CAR      lbl_802FD088 /* "DAVMap: WARNING! Player is driving the %s, an unclassified car!" */


// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void* getVehicleByNumber(s32);
extern void Abend_Log(const char*, ...);
extern s32 findChassisClassType(s32);
extern const char lbl_802FD088[];
extern s32 setDriverVehicleOverride(s32, s32);
extern s32 getRecordEntryCount(void);
extern void* getBaseDriver(s32);
extern void* getVehicleByIndex(s32);
extern void warnIfUnclassifiedVehicle(s32);
extern char gForceEnabled;
extern void* gForcedEntryCount;
s32 atoi(void);
#pragma scheduling invalid_target
/* Warn on the debug console when a vehicle's name belongs to no car class. */
/* Print the DAVMap warning on the debug console when the vehicle's name has no car class (findChassisClassType returns VEHICLE_CLASS_UNCLASSIFIED). */ void warnIfUnclassifiedVehicle(s32 vehicleNum) {
    void *vehicleName;
    vehicleName = (void *)((char *)GetVehicleByNumber(vehicleNum) + 0x2C);
    if (GetCarClass((s32)vehicleName) == VEHICLE_CLASS_UNCLASSIFIED) {
        debug_printf(STR_UNCLASSIFIED_CAR, vehicleName);
    }
}

/* Append one driver/vehicle number pair to the EntryPairList: store the driver
   number in the next slot of the driver half (+4), the vehicle number in the next
   slot of the vehicle half (+0x28), and advance each half's count. */
/* Append a driver/vehicle number pair to the EntryPairList, advancing each half's count. */ void addDriverVehiclePair(void* list, s32 driverNum, s32 vehicleNum) {
    s32 driverIndex;
    s32 vehicleIndex;
    driverIndex = *(s32*)list;
    *(s32*)((char*)list + (driverIndex << 2) + 4) = driverNum;
    vehicleIndex = *(s32*)((char*)list + 0x24);
    *(s32*)list = driverIndex + 1;
    *(s32*)((char*)list + (vehicleIndex << 2) + 0x28) = vehicleNum;
    *(s32*)((char*)list + 0x24) = vehicleIndex + 1;
}
#pragma scheduling on
/* Whether a driver takes his vehicle from the vehicle record's alternate list instead of the one picked for him; always off in this build. */
s32 isVehicleOverrideEnabled(void) { return 0; }

/* Apply the currently selected alternate vehicle for a vehicle number to the given driver. */
void applyAlternateVehicle(s32 driverNum, s32 vehicleNum) {
    VehicleInfo *info = (VehicleInfo *)getVehicleByNumber(vehicleNum);
    volatile s32 *pAltIndex = (volatile s32 *)&info->altIndex;
    s32 altIndex = *pAltIndex;
    setDriverVehicleOverride(driverNum, info->altVehicles[altIndex]);
}

#pragma use_lmw_stmw off
#pragma dont_inline on
/* Fill a driver/vehicle pairing list from the game's fixed roster: every base
 * driver record contributes its number and the number of the vehicle record it
 * is assigned to, each vehicle is checked for having a car class, and the
 * driver's alternate vehicle is re-applied when that override is switched on. */
void buildBaseEntryList(EntryPairList *list) {
    register s32 driverCount;
    register s32 entryIndex;
    register s32 driverNum;
    register s32 vehicleNum;
    DriverInfo *driver;
    VehicleInfo *vehicle;

    driverCount = GetBaseEntryCount();
    list->vehicleCount = 0;
    entryIndex = 0;
    list->driverCount = 0;
    for (; entryIndex < driverCount; entryIndex++) {
        driver = (DriverInfo *)GetBaseDriver(entryIndex);
        driverNum = driver->number;
        vehicle = (VehicleInfo *)GetVehicleByIndex(driver->vehicleIndex);
        vehicleNum = vehicle->number;
        addDriverVehiclePair(list, driverNum, vehicleNum);
        warnIfUnclassifiedVehicle(vehicleNum);
        if (isVehicleOverrideEnabled() != 0) {
            applyAlternateVehicle(driverNum, vehicleNum);
        }
    }
}
#pragma dont_inline reset
#pragma use_lmw_stmw reset

#pragma dont_inline on
/* Linear membership test: true when word matches any of the count 32-bit words at values (used on the {count, values} exclusion lists). */ s32 containsValue(void *word, s32 values, s32 count) {
    s32 index;
    /* Linear membership test: true when key matches one of the count words. */
    for (index = 0; index < count; index++) {
        if ((s32)word == *(s32 *)(values + index * 4)) return 1;
    }
    return 0;
}

/* True when objectId appears in the exclusion list {count at +0x24, values from +0x28}. */
s32 isObjectIdExcluded(s32 objectId, s32 exclusions) {
    return containsValue((void *)objectId, exclusions + 0x28, *(s32 *)(exclusions + 0x24));
}

#pragma dont_inline off

extern s32 containsValue(void *, s32, s32);
/* Membership test: true when `key` is one of the words in the counted array
 * pointed to by `countAndValues` (count at [0], values starting at [1]). */
/* True when `key` appears in the {count, values[]} exclusion list at `countAndValues`. */ s32 isValueExcluded(void *key, s32 *countAndValues) {
    return containsValue(key, (s32)(countAndValues + 1), countAndValues[0]);
}

extern void *getCarDef(s32);
extern s32 getCarDefCount(void);
extern void shuffleList(void *);
#pragma scheduling invalid_target
#pragma dont_inline on
/* Build a shuffled list of every driver number that is not in the exclusion set:
 * walk the whole driver table, append each non-excluded driver's number to the
 * counted list (items pointer at +0, count at +4), then shuffle the result. */
/* Append every car-def number not in excludedList (a {count, values} list) to outList, then shuffle the result. */ void buildNonExcludedDriverList(void *outList, s32 excludedList) {
    s32 driverIndex = 0;
    while (driverIndex < getCarDefCount()) {
        DriverInfo *driver = (DriverInfo *)getCarDef(driverIndex);
        s32 driverNumber = driver->number;
        if (isValueExcluded((void *)driverNumber, (s32 *)excludedList) == 0) {
            s32 itemCount = *(s32 *)((char *)outList + 4);
            void *values = *(void **)outList;
            *(s32 *)((char *)outList + 4) = itemCount + 1;
            ((s32 *)values)[itemCount] = driverNumber;
        }
        driverIndex++;
    }
    shuffleList(outList);
}
// Shuffles an int list (items pointer at +0, count at +4): walk each position
// and swap its value with one chosen at random in [0, count) from RNG slot 1.
/* Shuffle a counted int list (items at +0, count at +4) by swapping each slot with a random one from RNG slot 1. */ void shuffleList(void* list) {
    extern s32 randomInt(s32);
    register s32* listHeader = (s32*)list;
    register s32 offset = 0;
    register s32 index = 0;
    register s32 value;
    register s32* items;
    goto check;
loop:
    {
        s32 swapIndex = ((s32 (*)(s32, s32))randomInt)(1, listHeader[1]);
        items = (s32*)listHeader[0];
        value = *(s32*)((char*)items + offset);
        index++;
        *(s32*)((char*)items + offset) = items[swapIndex];
        offset += 4;
        items[swapIndex] = value;
    }
check:
    value = listHeader[1];
    if (index < value) goto loop;
}

extern s32 getVehicleInfoCount(void);
extern s32 isObjectIdExcluded(s32, s32);
extern void shuffleList(void*);
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
void buildVehicleList(void *vehicleList, s32 exclusions) {
    /* Collect vehicle numbers whose flags allow selection and whose linked vehicle
     * is absent from the exclusion set, then shuffle the collected list. */
    register s32 i;
    register s32 vehicleNumber;
    register s32 linkedNumber;
    register s32 skip;
    register unsigned long flags;
    register s32 bit2;
    register s32 bit3;
    register s32 count;
    register void **items;
    VehicleInfo *vehicle;

    i = 0;
    while (i < GetDynamicVehicleCount()) {
        vehicle = (VehicleInfo *)GetVehicleByIndex(i);
        flags = vehicle->flags;
        skip = 0;
        vehicleNumber = vehicle->number;
        linkedNumber = vehicle->linkedNumber;
        bit2 = (flags >> 2) & 1;
        bit3 = (flags >> 3) & 1;
        if ((flags & 2) || bit2 || bit3) skip = 1;
        if (!skip && isObjectIdExcluded(vehicleNumber, exclusions) == 0 && isObjectIdExcluded(linkedNumber, exclusions) == 0) {
            count = *(s32 *)((char *)vehicleList + 4);
            items = *(void ***)vehicleList;
            *(s32 *)((char *)vehicleList + 4) = count + 1;
            items[count] = (void *)vehicleNumber;
        }
        i++;
    }
    shuffleList(vehicleList);
}
extern void *getVehicleByIndex(s32);
extern void *findCarDefById(s32);
extern void shuffleWordList(void *);
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
/* Fill `list` (an {s32 *items; s32 count} pair) with every vehicle id from the
 * first vehicle container, then remove the vehicle targeted by each car-def id in
 * `exclusions` (exclusions[0] is the count, exclusions[1..n] the ids); removal is
 * swap-with-last. Finally shuffle `list` with shuffleWordList. */
void buildAlternateVehicleList(void *list, s32 *exclusions)
{
  char *__repair_addr;
  register s32 k;
  register s32 *items;
  register void *cursor;
  register s32 i;
  register s32 n;
  register void *object;
  register s32 *entry;
  s32 j;
  s32 offset;
  unsigned long target;
  entry = exclusions;
  object = getVehicleByIndex(0);
  cursor = object;
  i = 0;
  while (i < (*((s32 *) (((char *) object) + 0x98))))
  {
    n = *((s32 *) (((char *) list) + 4));
    i++;
    items = *((s32 **) list);
    *((s32 *) (((char *) list) + 4)) = n + 1;
    items[n] = *((s32 *) (((char *) cursor) + 0x64));
    cursor = ((char *) cursor) + 4;
  }

  k = 0;
  while (k < exclusions[0])
  {
    object = findCarDefById(entry[1]);
    __repair_addr = (char *) (((char *) list) + 4);
    n = *((s32 *) __repair_addr);
    j = 0;
    offset = 0;
    target = *((unsigned long *) (((char *) object) + 0x50));
    while (j < n)
    {
      if ((*((unsigned long *) (((char *) (*((s32 **) list))) + offset))) == target)
      {
        if (items)
        {
          goto found;
        }
        else
        {
          goto found;
        }
      }
      offset += 4;
      j++;
    }

    j = -1;
    found:
    if (j == (-1))
    {
    }
    else
      if (j < 0)
      {
      }
      else
        if (j < (*((s32 *) (((char *) list) + 4))))
        {
          if (j != ((*((s32 *) (((char *) list) + 4))) - 1))
          {
            items = *((s32 **) list);
            items[j] = items[(*((s32 *) (((char *) list) + 4))) - 1];
          }
          *((s32 *) (((char *) list) + 4)) = (*((s32 *) (((char *) list) + 4))) - 1;
        }

    k++;
    entry++;
  }

  shuffleWordList(list);
}
#pragma dont_inline reset
#pragma use_lmw_stmw reset
#pragma scheduling on
extern void buildNonExcludedDriverList(void *, s32);
extern void addDriverVehiclePair(void *, s32, s32);
extern void setDriverAlternateVehicle(s32, s32);
#pragma scheduling invalid_target
/* Populate pairList with numPairs driver/vehicle pairs, picking each entry
 * round-robin from shuffled lists of eligible drivers, vehicles and alternate
 * vehicles; exclusions filters the candidates used by those builders. */
void BuildEntryPairs(s32 *pairList, s32 numPairs, s32 *exclusions) {
    struct { s32 *items; s32 count; s32 capacity; s32 buf[50]; } drivers, vehicles, altVehicles;
    s32 pairIndex;
    s32 driverNumber;
    s32 vehicleNumber;
    s32 altVehicleNumber;
    *(s32 *)((char *)pairList + 0x24) = 0;
    *pairList = 0;
    if (numPairs > 0) {
        drivers.items = drivers.buf; drivers.count = 0; drivers.capacity = 50;
        buildNonExcludedDriverList(&drivers, (s32)exclusions);
        vehicles.capacity = 50; vehicles.items = vehicles.buf; vehicles.count = 0;
        buildVehicleList(&vehicles, (s32)exclusions);
        altVehicles.capacity = 50; altVehicles.items = altVehicles.buf; altVehicles.count = 0;
        buildAlternateVehicleList(&altVehicles, exclusions);
        for (pairIndex = 0; pairIndex < numPairs; pairIndex++) {
            driverNumber = drivers.items[pairIndex % drivers.count];
            vehicleNumber = vehicles.items[pairIndex % vehicles.count];
            altVehicleNumber = altVehicles.items[pairIndex % altVehicles.count];
                addDriverVehiclePair(pairList, driverNumber, vehicleNumber);
    if (isVehicleOverrideEnabled()) applyAlternateVehicle(driverNumber, vehicleNumber);
            else setDriverAlternateVehicle(driverNumber, altVehicleNumber);
        }
        altVehicles.items = 0; altVehicles.count = 0; altVehicles.capacity = 0;
        vehicles.items = 0; vehicles.count = 0; vehicles.capacity = 0;
        drivers.items = 0; drivers.count = 0; drivers.capacity = 0;
    }
}
#pragma scheduling reset
/* Whether the fixed roster holds exactly one driver/vehicle entry. */
s32 hasSingleBaseEntry(void) {
    return getRecordEntryCount() == 1;
}

extern void* getEveRecord(s32);
extern void* getEventContestEntry(s32, s32);
extern s32 hasSingleBaseEntry(void);
#pragma scheduling invalid_target
#pragma dont_inline on
s32 getEventTargetEntryCount(s32 eventId) {
    /* Total number of driver/vehicle entries to use for this event: a forced
     * override (gForcedEntryCount) forms a floor against the base-table count;
     * otherwise, when the fixed roster holds exactly one entry, the largest
     * entry request (+0x10) among the event's contest entries, or just the
     * base entry count when it holds more than one. */
    s32 value, best, index;
    void *eventRecord;
    if ((s32)gForcedEntryCount != 0) {
        value = GetBaseEntryCount();
        best = (s32)gForcedEntryCount;
        if (value > best) best = value;
        return best;
    }
    if (hasSingleBaseEntry() == 0) return GetBaseEntryCount();
    best = 0;
    eventRecord = getEveRecord(eventId);
    index = 0;
    while (index < *(s32*)((char*)eventRecord + 0x70)) {
        value = *(s32*)((char*)getEventContestEntry(eventId, index) + 0x10);
        if (value > best) best = value;
        index++;
    }
    return best;
}
#pragma dont_inline off
#pragma scheduling on
extern void* findRecordByName(void*, s32);
extern const char lbl_802FD0C8[];
extern const char lbl_802FD0D8[];
extern const char lbl_80357DC0[];
#define gForceChassisKey  lbl_802FD0C8 /* "force_chassis": davmap config key */
#define gForceChassisLog  lbl_802FD0D8 /* "davmap: using force_chassis \"%s\"" */
#define gChassisNameBuf   lbl_80357DC0 /* .bss buffer the mapped chassis name is written into */
#pragma cplusplus on
/* Apply the "force_chassis" config override: read the forced chassis name from the
 * context's DAV map interface; if one is set, log it and patch every vehicle entry
 * slot of the entry list (count at +0x24, ids at +0x28 up) to the resource id of the
 * record with that name. */
extern "C" void applyForceChassisOverride(void *outList, s32 contextId) {
    struct DavMapConfig {
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual char *getConfigValue(const char *key, const char *buffer);
    };
    struct DavMapHolder {
        char pad[0x80];
        DavMapConfig *config;
    };
    char *chassisName;
    s32 i;
    DavMapHolder *holder = (DavMapHolder *)getEveRecord(contextId);
    chassisName = holder->config->getConfigValue(gForceChassisKey, gChassisNameBuf);
    if (chassisName != 0 && (signed char)*chassisName != 0) {
        Abend_Log(gForceChassisLog, chassisName);
        for (i = 0; i < *(s32 *)((char *)outList + 0x24); i++) {
            *(s32 *)((char *)outList + i * 4 + 0x28) = *(s32 *)((char *)findRecordByName(chassisName, 0) + 4);
        }
    }
}

#pragma cplusplus on
#pragma scheduling invalid_target
/* Patch each entry's linked id from a per-entry car name resolved through the DAV map data interface. */ extern "C" void applyCarNameOverrides(void *outList, s32 contextId) {
    /* Resolve per-entry car name overrides from a DAV map data interface and patch each entry's linked id. */
    struct DavMapInterface {
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
        virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
        virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
        virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
        virtual void m20();
        virtual void *get(const char *);
    };
    struct DavMapNameInterface {
        virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
        virtual char *get(const char *, void *);
    };
    struct DavMapHolder { char pad[0x80]; DavMapInterface *iface; };
    extern char sCarOverrideNoneName;
    extern char sCarIndexKeyFormat;
    extern void boundedSprintf(void *, s32, const char *, ...);
    extern int stricmp(const char *, const char *);
    register const char *strings;
    register s32 *entry;
    register DavMapNameInterface *nameIface;
    register char *carTypeName;
    register char *mappedName;
    register s32 i;
    register s32 found;
    register s32 j;
    strings = lbl_802FD088;
    nameIface = (DavMapNameInterface *)((DavMapHolder *)getEveRecord(contextId))->iface->get(strings + 0x74);
    if (nameIface == 0) return;
    Abend_Log(strings + 0x80);
    carTypeName = nameIface->get(strings + 0xB0, 0);
    mappedName = nameIface->get(strings + 0xC0, 0);
    entry = (s32 *)outList;
    for (i = 0; i < *(s32 *)((char *)outList + 0x24); entry++, i++) {
        found = 0;
        for (j = 0; j < getRecordEntryCount(); j++) {
            if (*(s32 *)((char *)getBaseDriver(j) + 4) == entry[1]) {
                found = 1;
                break;
            }
        }
        if (mappedName != 0 && found != 0) {
            if (stricmp(mappedName, &sCarOverrideNoneName) != 0) {
                entry[10] = *(s32 *)((char *)findRecordByName(mappedName, 0) + 4);
            }
        } else {
            char carKey[0x20];
            char *resultName;
            boundedSprintf(carKey, 0x20, &sCarIndexKeyFormat, i + 1);
            resultName = nameIface->get(carKey, carTypeName);
            if (stricmp(resultName, &sCarOverrideNoneName) != 0) {
                entry[10] = *(s32 *)((char *)findRecordByName(resultName, 0) + 4);
            }
        }
    }
}
#pragma scheduling on
#pragma cplusplus reset

#pragma cplusplus reset
/* Append all driver and vehicle number pairs from src into dst, growing each
 * half's count as entries are added. */
/* Append all driver/vehicle number pairs from srcList into dst, growing each half's count as entries are added. */ void appendEntryPairs(void* dst, void* srcList) {
    s32 dstIndex;
    s32 value;
    s32* src;
    s32 i;
    s32 dstIndex2;
    s32 value2;
    s32* src2;
    s32 i2;
    src = (s32*)srcList;
    for (i = 0; i < *(s32*)srcList; i++) {
        dstIndex = *(s32*)dst;
        value = *(s32*)((char*)src + 4);
        src++;
        *(s32*)((char*)dst + dstIndex * 4 + 4) = value;
        *(s32*)dst = dstIndex + 1;
    }
    src2 = (s32*)srcList;
    for (i2 = 0; i2 < *(s32*)((char*)srcList + 0x24); i2++) {
        dstIndex2 = *(s32*)((char*)dst + 0x24);
        value2 = *(s32*)((char*)src2 + 0x28);
        src2++;
        *(s32*)((char*)dst + dstIndex2 * 4 + 0x28) = value2;
        *(s32*)((char*)dst + 0x24) = dstIndex2 + 1;
    }
}

#pragma push
#pragma dont_inline on
/* Build a 0x48-byte entry-pair selection list: load car-class data, collect the base entries, append a clamped extra selection, merge both lists, apply the context's force-chassis and car-name ID patches, then free the car-class data. */ void buildEntrySelectionList(void* outList, s32 contextId) {
    /* Build a 0x48-byte output list: load car class data, collect the base
       entries, append a clamped extra selection, merge both lists, apply ID
       patches for the given context, then unload the data. */
    EntryPairList baseList;
    EntryPairList selectedList;
    s32 extraCount;
    extern void fn_80013C804(void);
    extern s32 getEventTargetEntryCount(s32);
    extern void BuildEntryPairs(s32*, s32, s32*);
    extern void applyForceChassisOverride(void*, s32);
    extern void applyCarNameOverrides(void*, s32);
    extern void freeCarClassObjects(void);
    loadCarClassObjects();
    buildBaseEntryList(&baseList);
    extraCount = getEventTargetEntryCount(contextId) - baseList.driverCount;
    BuildEntryPairs((s32 *)&selectedList, extraCount & ~(extraCount >> 31), (s32 *)&baseList);
    memset(outList, 0, 0x48);
    appendEntryPairs(outList, &selectedList);
    appendEntryPairs(outList, &baseList);
    applyForceChassisOverride(outList, contextId);
    applyCarNameOverrides(outList, contextId);
    freeCarClassObjects();
}
#pragma push
#pragma dont_inline on
/* Return the number of entries to use: gForcedEntryCount forces a fixed minimum (capped
 * below by the base entry count), otherwise, when only the single base entry
 * exists, the larger of the base entry count and the value at +0x10 of the given
 * entry; with more than one base entry, just the base entry count. */
/* Return the active entry count for a slot state: the forced minimum (or base count), else the larger of the base count and the slot's count when a single base entry exists. */ s32 getActiveEntryCount(void *slotState) {
    s32 baseCount;
    s32 count;

    if (gForcedEntryCount != 0) {
        baseCount = getRecordEntryCount();
        count = (s32)gForcedEntryCount;
        if (baseCount > count) count = baseCount;
        return count;
    }
    if (hasSingleBaseEntry() != 0) {
        baseCount = getRecordEntryCount();
        count = *(s32 *)((char *)slotState + 0x10);
        if (baseCount > count) count = baseCount;
    } else {
        count = getRecordEntryCount();
    }
    return count;
}
#pragma pop
extern void *getContestSlotEntry(s32);
#pragma use_lmw_stmw off
/* Build a reversed copy of a driver/vehicle pairing list: clear the destination,
 * then copy up to `count` pairs from the end of the source list towards its front
 * (last driver/vehicle first). The entry count comes from the per-slot state via
 * getActiveEntryCount. */
/* Build a reversed copy of a driver/vehicle pairing list: clear the destination, then copy up to the active entry count of pairs from the source list's end toward its front. */ void buildReversedEntryPairs(EntryPairList *dst, s32 slotIndex, const EntryPairList *src)
{
  s32 count;
  s32 i;
  s32 srcDriverCount;
  s32 listSize;
  count = getActiveEntryCount(getContestSlotEntry(slotIndex));
  listSize = 0x48;
  memset(dst, 0, listSize);
  for (i = 0; i < count; i++)
  {
    srcDriverCount = src->driverCount;
    dst->driverNums[i] = src->driverNums[(srcDriverCount - 1) - i];
    dst->driverCount++;
    dst->vehicleNums[i] = src->vehicleNums[(src->vehicleCount - 1) - i];
    dst->vehicleCount++;
  }
}

/* Set the forced entry-count override (gForcedEntryCount) to atoi()'s result. */
/* Store atoi()'s result (the config's forced-entry-count value, passed through in r3) as the entry-count override. */ void setForceEntryCount(void) {
    gForcedEntryCount = (void*)atoi();
}

void setForceChassisName(const char* chassisName) {
    /* Copy the config's "force_chassis" name into the 64-byte chassis-name buffer
     * (gChassisNameBuf); force a NUL into the last byte if the input fills it. */
    int remaining = 0x40;
    volatile char* destination = (volatile char*)gChassisNameBuf;
    while ((*destination++ = *chassisName++) != '\0') {
        if (--remaining > 0) {
            continue;
        }
        destination[-1] = '\0';
        return;
    }
}

/* Enable the debug force option by setting its flag byte to 1. */
void setForceEnabled(void) {
    gForceEnabled = 1;
}

/* Shuffle the indexed word array. Reload its base after the random call. */
#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
/* Fisher-Yates shuffle of a {items*, count} word list: swap each word with the word at a random index. */
void shuffleWordList(void* list) {
    extern s32 randomInt(s32);
    register s32* fields = (s32*)list;
    register s32 byteOffset = 0;
    register s32 i = 0;
    register s32 scratch;
    register s32* items;
    goto check;
loop:
    {
        s32 randIndex = ((s32 (*)(s32, s32))randomInt)(1, fields[1]);
        items = (s32*)fields[0];
        scratch = *(s32*)((char*)items + byteOffset);
        i++;
        *(s32*)((char*)items + byteOffset) = items[randIndex];
        byteOffset += 4;
        items[randIndex] = scratch;
    }
check:
    scratch = fields[1];
    if (i < scratch) goto loop;
}
#pragma pop
