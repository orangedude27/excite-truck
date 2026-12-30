#include "MSL/ctype.h"
extern void initDriverRecord();
extern void *gVehicleInfoCount;
extern void *gBaseEntryCount;
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char sBaseDrivers[];
#define DRIVER_SIZE   0x5C
extern unsigned char sBaseVehicleTable[];
extern void *findCarDefById();
extern unsigned char *sDriverInfoList;
extern unsigned char *gVehicleInfoList;
extern int stricmp(const char *, const char *);
extern int getVehicleByIndex(int);
extern void *sVehicleSlotTable;
extern char lbl_802FCEA8[];
extern void *sDriverValueFile;
extern int getValueFile(void *);
extern int operatorNewArray(int, void *);
extern void buildDriverVehicleTables(void);
extern void registerIdentRecord(int, int, void *, int, void *);
extern void refreshVehicleSlotColors(void);
extern void *getVehicleSlotRecord(void *, int);

extern void *sDriverInfoCount;
extern void freeNewArrayBlock(void *);
extern void releaseValueFile(void);
#pragma scheduling invalid_target
void initDriverVehicleData(void) {
    /* Initialize the driver/vehicle subsystem: load the driver value file, allocate and
     * build the driver and vehicle tables, reset the base-record count, initialize the
     * four base-driver slots, and register the vehicle-slot colour refresh callback. */
    #define sDriverList       sDriverInfoList  /* DriverInfo[50] table ("DriverInfoList") */
    #define sRecordCount      gBaseEntryCount  /* registered base-table record count */
    int slotIndex;

    sDriverValueFile = (void *)getValueFile(&lbl_802FCEA8[0xC]);          /* "dirt.val" driver value file */
    sDriverList = (void *)operatorNewArray(0x11F8, &lbl_802FCEA8[0x18]);  /* "DriverInfoList" */
    gVehicleInfoList = (void *)operatorNewArray(0x20D0, &lbl_802FCEA8[0x28]); /* "VehicleInfoList" */
    buildDriverVehicleTables();
    sRecordCount = 0;

    slotIndex = 0;
    do {
        initDriverRecord(slotIndex);  /* initialize base-driver slot `slotIndex` */
        slotIndex++;
    } while (slotIndex < 4);

    /* Register refreshVehicleSlotColors against the 0x960-byte sVehicleSlotTable ("Drvr"). */
    registerIdentRecord(0x44727672, 1, &sVehicleSlotTable, 0x960, refreshVehicleSlotColors);
    #undef sDriverList
    #undef sRecordCount
}
#pragma scheduling reset
/* Resets/tears down the global object state used by this subsystem: clears
 * counters/handles, frees the primary buffers (gVehicleInfoList, sDriverInfoList),
 * and destroys the two auxiliary objects (sDriverValueFile, sExtraValueFile) if set. */
/* Tear down the driver/vehicle subsystem: free the driver and vehicle tables and release the parsed value files. */ void shutdownDriverVehicleTables(void) {
    extern void *sDriverValueFile;
    extern void *sExtraValueFile;
    gVehicleInfoCount = 0;
    freeNewArrayBlock(gVehicleInfoList);
    gVehicleInfoList = 0;
    sDriverInfoCount = 0;
    freeNewArrayBlock(sDriverInfoList);
    sDriverInfoList = 0;
    if (sDriverValueFile) {
        ((void (*)(void *))releaseValueFile)(sDriverValueFile);
        sDriverValueFile = 0;
    }
    if (sExtraValueFile) {
        ((void (*)(void *))releaseValueFile)(sExtraValueFile);
        sExtraValueFile = 0;
    }
}

/* Return the DriverInfo at `index` in the DAV-loaded driver table. */
/* Return the 0x5C-byte driver record for `index` in the DAV-loaded driver table. */ void *getCarDef(int index) {
    return sDriverInfoList + index * DRIVER_SIZE;
}

#pragma scheduling invalid_target
/* Return the DriverInfo/car-def record whose id (+0x04) matches: search the fixed base table first, then the DAV-loaded table, defaulting to the first base record. */ void *findCarDefById(int carDefId) {
    /* Find 0x5C-byte entry by id at +0x04 in primary table, then fallback table; default to primary base. */
    unsigned char *record;
    int index;
    for (index = 0, record = sBaseDrivers; index < (int)gBaseEntryCount; record += 0x5C, index++) {
        if (carDefId == *(int *)(record + 4)) {
            return sBaseDrivers + index * 0x5C;
        }
    }
    {
        unsigned char *davRecord;
        unsigned char *davBase;
        int davIndex = 0;
        davRecord = davBase = sDriverInfoList;
        for (davIndex = 0; davIndex < (int)sDriverInfoCount; davRecord += 0x5C, davIndex++) {
            if (carDefId == *(int *)(davRecord + 4)) {
                return davBase + davIndex * 0x5C;
            }
        }
        return sBaseDrivers;
    }
}

/* Number of registered car definitions: the entry count of the sDriverInfoList car-def table. */
void* getCarDefCount(void) {
    return sDriverInfoCount;
}

#pragma dont_inline on
#pragma scheduling invalid_target
/* Return the address of 0xA8-byte entry `index`: the first gVehicleInfoCount entries live in
   the dynamic table (gVehicleInfoList), the rest in the static table (sBaseVehicleTable). */
/* Address of 0xA8-byte vehicle entry `index`: dynamic gVehicleInfoList entries first, then sBaseVehicleTable. */ int getVehicleByIndex(int index) {
    extern void *gVehicleInfoCount;
    if (index < (int)gVehicleInfoCount)
        return (int)(gVehicleInfoList + index * 0xA8);
    return (int)(sBaseVehicleTable + (index - (int)gVehicleInfoCount) * 0xA8);
}

#pragma scheduling invalid_target
/* Return the VehicleInfo (0xA8-byte record) whose number (+0x04) is `vehicleNumber`:
 * search the fixed base table first, then the dynamic table, defaulting to the
 * first dynamic record. */
void *getVehicleByNumber(int vehicleNumber) {
    unsigned char *baseRecord;
    int recordIndex;
    for (recordIndex = 0, baseRecord = sBaseVehicleTable; recordIndex < (int)gBaseEntryCount; baseRecord += 0xA8, recordIndex++) {
        if (vehicleNumber == *(int *)(baseRecord + 4)) {
            return sBaseVehicleTable + recordIndex * 0xA8;
        }
    }
    {
        unsigned char *dynamicRecord;
        unsigned char *dynamicBase;
        int dynamicIndex = 0;
        dynamicRecord = dynamicBase = gVehicleInfoList;
        for (dynamicIndex = 0; dynamicIndex < (int)gVehicleInfoCount; dynamicRecord += 0xA8, dynamicIndex++) {
            if (vehicleNumber == *(int *)(dynamicRecord + 4)) {
                return dynamicBase + dynamicIndex * 0xA8;
            }
        }
        return dynamicBase;
    }
}
#pragma scheduling on

#pragma scheduling on
#pragma dont_inline reset

extern void *gVehicleInfoCount;
/* Number of dynamically registered vehicle-info records (gVehicleInfoList count). */
void* getVehicleInfoCount(void) {
    return gVehicleInfoCount;
}

/* The 0x5C-byte record whose id matches `id` (findCarDefById) holds, at +0x4C, the
 * index of a 0xA8-byte entry; return that entry's address (getVehicleByIndex hands
 * out entries: the first gVehicleInfoCount of them live in the dynamic table
 * gVehicleInfoList, the rest in the static table sBaseVehicleTable). */
/* Return the vehicle entry for car-def `carDefId` (index at +0x4C of the car-def record). */ void *findVehicleByCarDefId(int carDefId) {
    return (void *)getVehicleByIndex(*(int *)((char *)findCarDefById(carDefId) + 0x4C));
}

/* Count the vehicle-info entries in the dynamic table gVehicleInfoList (0xA8-byte
 * stride) whose name at +0x2C matches `name` case-insensitively. */
int countVehiclesByName(const char *name) {
    int offset = 0, count = 0, i = 0;
    while (i < (int)gVehicleInfoCount) {
        if (stricmp((const char *)(gVehicleInfoList + offset + 0x2C), name) == 0)
            count++;
        offset += 0xA8;
        i++;
    }
    return count;
}

#pragma push
#pragma use_lmw_stmw off
/* Return the matchIndex-th 0xA8-byte VehicleInfo entry in gVehicleInfoList whose name (+0x2C) equals `name` case-insensitively, or the table base when there is no such entry. */ void *findRecordByName(const char *name, int matchIndex) {
    /* Find the Nth 0xA8-byte entry whose name at +0x2C matches (case-insensitive); returns base on miss. */
    int byteOffset;
    int matchCount;
    int entryIndex;
    matchCount = 0;
    entryIndex = 0;
    byteOffset = 0;
    while (entryIndex < (int)gVehicleInfoCount) {
        if (stricmp((const char *)(gVehicleInfoList + byteOffset + 0x2C), name) == 0) {
            if (matchCount == matchIndex)
                return gVehicleInfoList + entryIndex * 0xA8;
            matchCount++;
        }
        byteOffset += 0xA8;
        entryIndex++;
    }
    return gVehicleInfoList;
}
#pragma dont_inline on
/* Look up the 0xA8-byte entry whose +0x2C name matches `name`; if its flags at
 * +0xA0 mark it as an alias (bit 1), follow the target id at +0x8 to the real
 * entry. Return the resolved entry's name field (+0x2C). */
/* Resolve a record name to its VehicleInfo name field, following alias entries to the real vehicle. */ void *resolveRecordName(const char *name) {
    void *entry = findRecordByName(name, 0);
    if (*(int *)((char *)entry + 0xA0) & 2) {
        entry = (void *)getVehicleByNumber(*(int *)((char *)entry + 8));
    }
    return (char *)entry + 0x2C;
}

#pragma scheduling invalid_target
/* Find the matchIndex-th 0xA8-byte vehicle record in gVehicleInfoList whose
 * flags at +0xA0 contain every bit of `mask`; returns the table base on a miss. */
void *findVehicleByFlags(unsigned int mask, int matchIndex) {
    unsigned char *record;
    unsigned char *tableBase;
    int matchCount = 0;
    int index = 0;
    record = tableBase = gVehicleInfoList;
    for (index = 0; index < (int)gVehicleInfoCount; record += 0xA8, index++) {
        if (mask == (mask & *(unsigned int *)(record + 0xA0))) {
            if (matchCount == matchIndex)
                return tableBase + index * 0xA8;
            matchCount++;
        }
    }
    return tableBase;
}
#pragma scheduling on
/* Return the DriverInfo at `index` in the fixed base-driver table. */
/* Returns a pointer to the DRIVER_SIZE-byte base DriverInfo entry at index in sBaseDrivers. */ void *getBaseDriver(int index) { return sBaseDrivers + index * DRIVER_SIZE; }

/* The vehicle driven by the base driver at `index`: that DriverInfo (0x5C stride, fixed
 * table sBaseDrivers) keeps the index of its VehicleInfo at +0x4C, and getVehicleByIndex
 * turns such an index into the record (dynamic table first, then the fixed one). */
void *getDriverVehicle(int index) {
    return (void *)getVehicleByIndex(*(int *)((char *)getBaseDriver(index) + 0x4C));
}

extern void *gBaseEntryCount;
extern unsigned char sBaseDrivers[];
extern unsigned char sBaseVehicleTable[];
extern void *findCarDefById();
/* Number of registered 0x5C-byte record entries (gBaseEntryCount, the count for the sBaseDrivers record table and its companions). */
void* getRecordEntryCount(void) {
    return gBaseEntryCount;
}

/* Set the registered record-entry count (gBaseEntryCount) that sizes the record tables; real body of the setBaseEntryCount thunk. */
void setRecordEntryCount(void *count) {
    gBaseEntryCount = count;
}

int isBaseDriverId(int id, int index) {
    /* Return 1 if driver record `index` in sBaseDrivers carries car id `id`, else 0. */
    if (index < (int)gBaseEntryCount &&
        id == *(int *)(sBaseDrivers + index * DRIVER_SIZE + 4)) {
        return 1;
    }
    return 0;
}

extern unsigned char sBaseDrivers[];
extern unsigned char sBaseVehicleTable[];
extern void *findCarDefById();
/* Store carDefId in base driver slot slotIndex (+0x04), copy the vehicle fields (+0x4C, +0x50) from the matched car-def record, and reset the paired vehicle slot state (-1000). */ void setupPlayerDriver(void *carDefId, int slotIndex) {
    /* Copy two fields (0x4C, 0x50) from the entry found for arg0 into slot arg1 of sBaseDrivers and reset its paired sBaseVehicleTable state. */
    void *entry = findCarDefById((int)carDefId);
    *(void **)(sBaseDrivers + slotIndex * 0x5C + 4) = carDefId;
    *(int *)(sBaseDrivers + slotIndex * 0x5C + 0x4C) = *(int *)((char *)entry + 0x4C);
    *(int *)(sBaseDrivers + slotIndex * 0x5C + 0x50) = *(int *)((char *)entry + 0x50);
    *(int *)(sBaseVehicleTable + slotIndex * 0xA8 + 4) = -1000;
}
#pragma pop
extern unsigned char *sDriverInfoList;
extern unsigned char *gVehicleInfoList;
/* Set the vehicle override for all base driver entries with the given driver number, then the first matching dynamic entry. */
/* Set the vehicle override for every base driver entry with the given driver number, then the first matching dynamic DriverInfoList entry. */ void setDriverVehicleOverride(int driverNumber, int vehicleOverride) {
    int baseIndex;
    unsigned char *record;
    for (baseIndex = 0, record = sBaseDrivers; baseIndex < (int)gBaseEntryCount; baseIndex++, record += 0x5C) {
        if (driverNumber == *(int *)(record + 4))
            *(int *)(record + 0x50) = vehicleOverride;
    }
    {
        unsigned char *driver;
        unsigned char *tableBase;
        int listIndex = 0;
        driver = tableBase = sDriverInfoList;
        for (listIndex = 0; listIndex < (int)sDriverInfoCount; driver += 0x5C, listIndex++) {
            if (driverNumber == *(int *)(driver + 4)) {
                *(int *)(tableBase + listIndex * 0x5C + 0x50) = vehicleOverride;
                return;
            }
        }
    }
}

#pragma push
#pragma scheduling invalid_target
/* Set the alternate-vehicle field (+0x50) of the driver-definition entry whose id (entry +4) equals carDefId. */
void setDriverAlternateVehicle(int carDefId, int value) {
#define sCarDefList  sDriverInfoList
#define sCarDefCount sDriverInfoCount

    unsigned char *entry;
    unsigned char *base;
    int i = 0;
    entry = base = sCarDefList;
    for (i = 0; i < (int)sCarDefCount; entry += 0x5C, i++) {
        if (carDefId == *(int *)(entry + 4)) {
            *(int *)(base + i * 0x5C + 0x50) = value;
            return;
        }
    }

#undef sCarDefList
#undef sCarDefCount
}
#pragma push
#pragma scheduling invalid_target
/* Apply a driver/vehicle choice to fixed driver slot `driverIndex`: record the driver
 * id, the vehicle record resolved from `vehicleId`, and the override value, then reset
 * the matching base-vehicle entry's number to the -1000 "none" sentinel. */
void applyDriverSelection(int driverIndex, int driverId, int vehicleId, int overrideValue)
{
  struct DriverSlot
  {
    char reserved0[0x4];
    int driverId;
    char reserved1[0x44];
    int vehicleIndex;
    int overrideValue;
    char reserved2[0x8];
  };
  struct DriverSlot *slots = (0, (struct DriverSlot *) sBaseDrivers);
  slots[driverIndex].driverId = driverId;
  slots[driverIndex].vehicleIndex = *((int *) getVehicleByNumber(vehicleId));
  slots[driverIndex].overrideValue = overrideValue;
  *((int *) ((sBaseVehicleTable + (driverIndex * 0xA8)) + 4)) = -1000;
}
#pragma pop
/* Copy a string into the name field (+0x08) of entry `entryIndex` in sBaseDrivers, truncating to 0x40 bytes. */
/* Copy a string into the name field (+0x08) of entry `entryIndex` in sBaseDrivers, truncating to 0x40 bytes. */ void setIdentSlotName(const char *source, int entryIndex) {
    int remaining = 0x40;
    char *dest = (char *)(sBaseDrivers + entryIndex * 0x5C + 8);
    while ((*dest++ = *source++) != 0) {
        if (--remaining <= 0) {
            dest[-1] = 0;
            return;
        }
    }
}

/* Tail-call wrapper for external callers: branches to initDriverRecord, which
 * (re)initializes the DriverInfo record for the driver index left in r3 --
 * the argument passes straight through the branch. */
/* Tail-call wrapper: forwards to initDriverRecord, which (re)initializes the DriverInfo entry for the driver index passed in r3. */ /* Tail-call thunk forwarding to initDriverRecord. */ void resetPlayerDriver(void) {
    initDriverRecord();
}

#pragma dont_inline getBaseDriver
/* Copy a driver's saved vehicle-tuning record into out (enabled flag plus 24 floats), or fill out with the default vehicle tuning when no saved record exists for the driver id. */ void getDriverVehicleTuning(void *tuning, int driverId) {
    extern unsigned char lbl_80357C20[];
    extern void *initDefaultVehicleTuning(void *);
    int recordIndex;
    int driverIndex;

    /* Find a matching active record in the 0x68-byte table lbl_80357C20 by id; copy its fields to out, or fall back to initDefaultVehicleTuning. */
    recordIndex = -1;
    for (driverIndex = 0; driverIndex < *(int *)&gBaseEntryCount && recordIndex == -1; driverIndex++) {
        if (driverId == *(int *)((unsigned char *)getVehicleByIndex(*(int *)((unsigned char *)getBaseDriver(driverIndex) + 0x4C)) + 4))
            recordIndex = driverIndex;
    }
    if (recordIndex != -1) {
        unsigned char *base = lbl_80357C20;
        int offset = recordIndex * 0x68;
        if (base[offset] != 0) {
            unsigned char *record = base + offset;
            *(unsigned char *)tuning = record[4];
            *(float *)((unsigned char *)tuning + 4) = *(float *)(record + 8);
            *(float *)((unsigned char *)tuning + 8) = *(float *)(record + 0xC);
            *(float *)((unsigned char *)tuning + 0xC) = *(float *)(record + 0x10);
            *(float *)((unsigned char *)tuning + 0x10) = *(float *)(record + 0x14);
            *(float *)((unsigned char *)tuning + 0x14) = *(float *)(record + 0x18);
            *(float *)((unsigned char *)tuning + 0x18) = *(float *)(record + 0x1C);
            *(float *)((unsigned char *)tuning + 0x1C) = *(float *)(record + 0x20);
            *(float *)((unsigned char *)tuning + 0x20) = *(float *)(record + 0x24);
            *(float *)((unsigned char *)tuning + 0x24) = *(float *)(record + 0x28);
            *(float *)((unsigned char *)tuning + 0x28) = *(float *)(record + 0x2C);
            *(float *)((unsigned char *)tuning + 0x2C) = *(float *)(record + 0x30);
            *(float *)((unsigned char *)tuning + 0x30) = *(float *)(record + 0x34);
            *(float *)((unsigned char *)tuning + 0x34) = *(float *)(record + 0x38);
            *(float *)((unsigned char *)tuning + 0x38) = *(float *)(record + 0x3C);
            *(float *)((unsigned char *)tuning + 0x3C) = *(float *)(record + 0x40);
            *(float *)((unsigned char *)tuning + 0x40) = *(float *)(record + 0x44);
            *(float *)((unsigned char *)tuning + 0x44) = *(float *)(record + 0x48);
            *(float *)((unsigned char *)tuning + 0x48) = *(float *)(record + 0x4C);
            *(float *)((unsigned char *)tuning + 0x4C) = *(float *)(record + 0x50);
            *(float *)((unsigned char *)tuning + 0x50) = *(float *)(record + 0x54);
            *(float *)((unsigned char *)tuning + 0x54) = *(float *)(record + 0x58);
            *(float *)((unsigned char *)tuning + 0x58) = *(float *)(record + 0x5C);
            *(float *)((unsigned char *)tuning + 0x5C) = *(float *)(record + 0x60);
            *(float *)((unsigned char *)tuning + 0x60) = *(float *)(record + 0x64);
            return;
        }
    }
    initDefaultVehicleTuning(tuning);
}
/* Address of the 12-byte record the 'Drvr' resource (refreshVehicleSlotColors) keeps for the
 * vehicle `entry` in slot group `slot` (0..3).  A vehicle that borrows another
 * one's data (+0xA0 flag bit 2) answers with the record of the vehicle whose
 * number is at +8. */
void *getVehicleSlotRecord(void *vehicleEntry, int slot) {
    /* A vehicle as the driver tables keep it (0xA8 bytes, built by
     * registerDriverFromNode); only the fields this look-up reads are named. */
    struct VehicleInfo {
        int index;        /* +0x00 its place in the vehicle table */
        int number;       /* +0x04 the number the game hands out */
        int borrowNumber; /* +0x08 vehicle borrowed while the flag is set */
        char pad[0x94];
        int flags;        /* +0xA0 */
    };
    /* One of the four per-vehicle records fillVehicleSlotColor fills in. */
    struct VehicleSlot {
        int colorIndex;     /* +0x00 colour index into VehicleInfo +0x64 */
        int colorIndex2;    /* +0x04 starts the same; callers keep them apart */
        unsigned char flag; /* +0x08 cleared with the record */
    };
    #define VEHICLE_BORROWS     2       /* flags bit: use borrowNumber's records */
    #define VEHICLES_PER_SLOT   50      /* vehicles in one slot group */
    #define FindVehicleByNumber getVehicleByNumber  /* vehicle entry with a given number */

    struct VehicleInfo *entry;
    struct VehicleSlot *record;

    entry = (struct VehicleInfo *)vehicleEntry;
    if (entry->flags & VEHICLE_BORROWS) {
        entry = (struct VehicleInfo *)FindVehicleByNumber(entry->borrowNumber);
    }
    record = (struct VehicleSlot *)((char *)sVehicleSlotTable +
                                    ((entry->index + (slot * VEHICLES_PER_SLOT)) *
                                     sizeof(struct VehicleSlot)));
#undef VEHICLE_BORROWS
#undef VEHICLES_PER_SLOT
#undef FindVehicleByNumber
    return record;
}

extern void *sDriverValueFile;
extern void *sExtraValueFile;
extern char lbl_802FCEEC[];
extern void loadCarClassObjects(void);
extern void freeCarClassObjects(void);
extern void checkDuplicateNumbers(void);
extern void registerDriversAndVehicles(void **);
extern void Abend_Panic(const char *, ...);
#pragma push
#pragma processor 750
/* Rebuilds vehicle-related lookup data: resets counts, loads driver/vehicle tables if present, resolves each entry's vehicle index, then finalizes initialization. */
/* Rebuild the driver/vehicle tables: reset both counts, load entries from the driver and vehicle config sections, resolve each driver's vehicle index (falling back to a round-robin assignment), then check for duplicate numbers and release the car-class search manager. */ void buildDriverVehicleTables(void) {
    int driverOffset;
    unsigned char *vehiclePtr;
    int driverIndex;
    unsigned char *driverPtr;
    int foundVehicle, vehicleIndex;
    int vehicleCount;

    loadCarClassObjects();
    sDriverInfoCount = 0;
    gVehicleInfoCount = 0;
    if (sDriverValueFile != 0) registerDriversAndVehicles(sDriverValueFile);
    if (sExtraValueFile != 0) registerDriversAndVehicles(sExtraValueFile);
    if (gVehicleInfoCount == 0) Abend_Panic(lbl_802FCEEC);
    for (driverIndex = 0, driverOffset = 0; driverIndex < (int)sDriverInfoCount; driverOffset += 0x5C, driverIndex++) {
        vehicleCount = (int)gVehicleInfoCount;
        foundVehicle = 0;
        driverPtr = sDriverInfoList + driverOffset;
        vehiclePtr = gVehicleInfoList;
        for (vehicleIndex = 0; vehicleIndex < vehicleCount; vehiclePtr += 0xA8, vehicleIndex++) {
            if (*(int *)(vehiclePtr + 4) == *(int *)(driverPtr + 0x4C)) {
                *(int *)(driverPtr + 0x4C) = vehicleIndex;
                foundVehicle = 1;
                break;
            }
        }
        if (!foundVehicle) *(int *)(driverPtr + 0x4C) = driverIndex % (int)gVehicleInfoCount;
    }
    checkDuplicateNumbers();
    freeCarClassObjects();
}
__declspec(section ".sdata") extern char STR_DRIVER[];
__declspec(section ".sdata") extern char STR_VEHICLE[];
extern void registerDriverFromNode(void *);
extern void registerVehicleFromNode(void *);
#pragma cplusplus on
/* Walk a config node's children and register each "driver" or "vehicle" entry via its handler. */ extern "C" void registerDriversAndVehicles(void **parentNode) {
    /* Iterate child nodes and dispatch "driver"/"vehicle" entries to their handlers. */
    struct Node {
        virtual const char *name();
    };
    struct List {
        virtual void m0();
        virtual void *get(int);
    };
    void *child;
    int i;
    i = 0;
    for (; (child = ((List *)parentNode)->get(i)) != 0; i++) {
        if (stricmp(((Node *)child)->name(), STR_DRIVER) == 0) {
            registerDriverFromNode(child);
        } else if (stricmp(((Node *)child)->name(), STR_VEHICLE) == 0) {
            registerVehicleFromNode(child);
        }
    }
}
#pragma cplusplus reset
extern __Locale __current_locale;
extern char rgbColorFormat[];
__declspec(section ".sdata") extern char hexColorFormat[];
extern int sscanf(const char *, const char *, ...);
#pragma push
#pragma processor gekko
#pragma dont_inline parseColorString
/* Parse a color string ("0xRRGGBB" hex or "R, G, B" decimal) into an ARGB color, defaulting to 0xFF008040. */
int parseColorString(const char *text) {
    unsigned int hexValue, red, green, blue;
    int ch;
    int firstChar = *(const unsigned char *)text;
    int color = 0xFF008040;
    if (firstChar == '0') {
        ch = text[1];
        ch = (ch < 0 || ch >= 256) ? ch : __current_locale.cmap->to_lower_table[ch];
        if (ch == 'x') {
            const char *hexText = text + 2;
            if (sscanf(hexText, hexColorFormat, &hexValue) == 1) color = hexValue;
            goto done;
        }
    }
    if ((signed char)firstChar >= '0' && (signed char)firstChar <= '9' &&
        sscanf(text, rgbColorFormat, &red, &green, &blue) == 3) {
        color = (blue & 255) | ((green & 255) << 8) | ((red & 255) << 16) | 0xFF000000;
    }
done:
    return color;
}

extern char sDriverNumberKey, sDriverNameKey, sDriverRankKey;
extern char sDefaultDriverNameFmt[];
extern void boundedSprintf(char *, int, const char *, ...);
#pragma cplusplus on
/* Register one driver from a "driver" node of the DAV tree (dispatched by the
   node walker): append a DriverInfo to the dynamic driver list at its current
   count, then give it its number, its name ("defname-<index>" when the node
   carries none) and its rank, leaving the vehicle index and colour at their
   defaults. */
extern "C" void registerDriverFromNode(void *configNode) {
    /* The config node interface; only the two virtual getters are used here. */
    struct ConfigNode {
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual char *getString(const char *key, int defaultValue);
        virtual void m5();
        virtual int getInt(const char *key, int defaultValue);
    };
    /* One driver as the driver lists keep it. */
    struct DriverInfo {
        int index;        /* +0x00 its place in the driver list */
        int number;       /* +0x04 number the game hands out, must be unique */
        char name[0x40];  /* +0x08 */
        int rank;         /* +0x48 */
        int vehicleIndex; /* +0x4C index into the vehicle list, -1 = unset */
        int color;        /* +0x50 RGBA colour, default 0xFF008040 */
        int unk54;        /* +0x54 */
        void *configNode; /* +0x58 node this driver was read from */
    };
    #define sDriverList  sDriverInfoList /* DriverInfo[50] */
    #define sDriverCount sDriverInfoCount /* entries in sDriverList */
    DriverInfo *driver;
    int number;
    char *name;
    int remaining;
    char *dest;

    driver = (DriverInfo *)(sDriverList + (int)sDriverCount * 0x5C);
    driver->configNode = configNode;
    driver->index = (int)sDriverCount;
    number = ((ConfigNode *)configNode)->getInt(&sDriverNumberKey, (int)sDriverCount);
    name = ((ConfigNode *)configNode)->getString(&sDriverNameKey, 0);
    if (name != 0) {
        remaining = 0x40;
        dest = driver->name;
        while (*dest++ = *name++) {
            if (--remaining <= 0) {
                dest[-1] = 0;
                break;
            }
        }
    } else {
        ((void (*)(char *, int, const char *, ...))boundedSprintf)(driver->name, 0x40, sDefaultDriverNameFmt, driver->index);
    }
    driver->number = number;
    driver->unk54 = -1;
    driver->rank = ((ConfigNode *)configNode)->getInt(&sDriverRankKey, number);
    driver->vehicleIndex = -1;
    driver->color = 0xFF008040;
    sDriverCount = (void *)((int)sDriverCount + 1);
}

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw off
extern char lbl_802FCEA8[];
__declspec(section ".sdata") extern char lbl_80558C08[];
__declspec(section ".sdata") extern char lbl_80558C10[];
__declspec(section ".sdata") extern char lbl_80558BD0[];
extern char *gameStrrchr(char *, int);
extern "C" char *getLocalizedText(char *);
extern int parseColorString(const char *);
extern int findChassisClassType(char *);
extern "C" void Abend_Panic(const char *, ...);
extern "C" void boundedSprintf(char *, int, const char *, ...);
extern "C" void registerVehicleFromNode(void *arg0) {
#pragma dont_inline on
    struct Interface {
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual char *m3(const char *, int);
        virtual char *m4(const char *, void *);
        virtual void m5();
        virtual int m6(const char *, int);
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual int m10(const char *, int);
    };
    int v31, v30, v29;
    char *base;
    char *entry;
    char *r26;
    int off;
    int eidx;
    int flag;
    int c;
    int count;
    count = (int)gVehicleInfoCount;
    base = lbl_802FCEA8;
    entry = (char *)gVehicleInfoList + count * 0xA8;
    *(int *)entry = count;
    *(int *)(entry + 4) = (int)gVehicleInfoCount | 0x40000000;
    {
        char *s = ((Interface *)arg0)->m3(lbl_80558C08, count);
        int n = 0x20;
        char *dst = entry + 0x2C;
        while (*dst++ = *s++) {
            if (--n <= 0) { dst[-1] = 0; break; }
        }
    }
    c = *(signed char *)(entry + 0x2C);
    switch (c < 0 || c >= 0x100) {
    case 0:
        c = (*(unsigned char **)((char *)__current_locale.cmap + 0xC))[c];
        break;
    default:
        break;
    }
    *(unsigned char *)(entry + 0x2C) = c;
    v29 = ((Interface *)arg0)->m10(base + 0x74, 0);
    v30 = ((Interface *)arg0)->m10(base + 0x84, 0);
    v31 = ((Interface *)arg0)->m10(lbl_80558C10, 0);
    r26 = (char *)0;
    if (v29 != 0) {
        *(int *)(entry + 8) = 0;
        {
            char sp88[64];
            char *s = entry + 0x2C;
            int n = 0x40;
            char *dst = sp88;
            while (*dst++ = *s++) {
                if (--n <= 0) { dst[-1] = 0; break; }
            }
            {
                char *found = gameStrrchr(sp88, 0x5F);
                if (found != (char *)0) {
                    *found = 0;
                    eidx = 0;
                    off = 0;
                    while (eidx < (int)gVehicleInfoCount) {
                        if (stricmp(sp88, (char *)gVehicleInfoList + off + 0x2C) == 0) {
                            *(int *)(entry + 8) = *(int *)((char *)gVehicleInfoList + eidx * 0xA8 + 4);
                            *(int *)((char *)gVehicleInfoList + eidx * 0xA8 + 8) = *(int *)(entry + 4);
                            r26 = (char *)gVehicleInfoList + eidx * 0xA8 + 0x2C;
                            break;
                        }
                        off += 0xA8;
                        eidx++;
                    }
                    if (*(int *)(entry + 8) == 0) Abend_Panic(base + 0x94, entry + 0x2C);
                } else {
                    Abend_Panic(base + 0xC4, entry + 0x2C);
                }
            }
        }
    } else {
        *(int *)(entry + 8) = *(int *)(entry + 4);
    }
    {
        char *s = ((Interface *)arg0)->m4(base + 0xFC, r26 ? r26 : entry + 0x2C);
        int n = 0x20;
        char *dst = entry + 0xC;
        while (*dst++ = *s++) {
            if (--n <= 0) { dst[-1] = 0; break; }
        }
    }
    {
        char *s = base + 0x10C;
        int n = 0x10;
        char *dst = entry + 0x4C;
        while (*dst++ = *s++) {
            if (--n <= 0) { dst[-1] = 0; break; }
        }
    }
    {
        char sp48[64];
        char *s;
        boundedSprintf(sp48, 0x40, base + 0x118, (int)(entry + 0xC));
        s = getLocalizedText(sp48);
        {
            int n = 0x20;
            char *dst = entry + 0xC;
            while (*dst++ = *s++) {
                if (--n <= 0) { dst[-1] = 0; break; }
            }
        }
    }
    *(int *)(entry + 0x98) = 0;
    while (*(int *)(entry + 0x98) < 0xC) {
        char sp28[32];
        char *s;
        boundedSprintf(sp28, 0x20, base + 0x124, *(int *)(entry + 0x98) + 1);
        s = ((Interface *)arg0)->m4(sp28, 0);
        if (s != (char *)0) {
            *(int *)(entry + 0x64 + *(int *)(entry + 0x98) * 4) = parseColorString(s);
        } else {
            int idx = *(int *)(entry + 0x98);
            if (idx != 0) break;
            *(int *)(entry + 0x64 + idx * 4) = 0xFF008040;
            *(int *)(entry + 0x98) = idx + 1;
            break;
        }
        *(int *)(entry + 0x98) = *(int *)(entry + 0x98) + 1;
    }
    *(int *)(entry + 0x94) = ((Interface *)arg0)->m6(base + 0x134, 0) - 1;
    *(int *)(entry + 0x9C) = findChassisClassType(entry + 0x2C);
    *(int *)(entry + 0xA0) = 0;
    if (((Interface *)arg0)->m10(base + 0x14C, 0) != 0) *(int *)(entry + 0xA0) |= 1;
    if (v29 != 0) *(int *)(entry + 0xA0) |= 2;
    if (v30 != 0) *(int *)(entry + 0xA0) |= 4;
    if (v31 != 0) *(int *)(entry + 0xA0) |= 8;
    *(int *)(entry + 0xA4) = 0x0FF807FF;
    eidx = 0;
    while (1) {
        char sp8[32];
        int count2;
        boundedSprintf(sp8, 0x20, base + 0x158, eidx + 1);
        count2 = ((Interface *)arg0)->m6(sp8, 0);
        if (count2 == 0) break;
        if (count2 >= 0) *(int *)(entry + 0xA4) |= (1 << count2);
        else *(int *)(entry + 0xA4) &= ~(1 << -count2);
        eidx++;
    }
    boundedSprintf(entry + 0x5C, 8, lbl_80558BD0, *(int *)(entry + 4) & 0xBFFFFFFF);
    gVehicleInfoCount = (void *)((int)gVehicleInfoCount + 1);
}
#pragma cplusplus reset
#pragma pop

#pragma cplusplus reset
extern char lbl_802FD00C[];
extern char lbl_802FD040[];
/* The two lists registerDriverFromNode and registerVehicleFromNode build up, both allocated under the
 * names in lbl_802FCEA8 and holding at most 50 entries:
 *   DriverInfo  { int id; int number; char name[0x40]; ... }  0x5C bytes
 *   VehicleInfo { int id; int number; ... char name[]; ... }  0xA8 bytes
 * The number at +4 is what the game hands out to a driver / vehicle and has to
 * be unique, which is what checkDuplicateNumbers checks. */
#define sDriverList          sDriverInfoList /* DriverInfo[50], "DriverInfoList" */
#define sDriverCount         sDriverInfoCount /* entries in sDriverList */
#define STR_DUP_DRIVER_NUM   lbl_802FD00C /* "driver: Drivers %s and %s have the same number (%d)" */
#define STR_DUP_VEHICLE_NUM  lbl_802FD040 /* "driver: two vehicles (%s and %s) have the same number (%d)" */
#define debug_print          Abend_Panic  /* debug console print */
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling on
/* Report every pair of drivers, and every pair of vehicles, that were given the
 * same number: both lists are walked as an O(n^2) triangle and each clash is
 * printed to the debug console with the two names and the number. */
/* Print a debug message for every pair of drivers, and every pair of vehicles, that share the same number (O(n^2) scan of both lists). */ void checkDuplicateNumbers(void) {
    {
        register int nextOffset;
        register int offset;
        register int i;
        register int j;
        register int nextNumber;
        register int number;

        for (i = 0, offset = 0; i < (int)sDriverCount; offset += 0x5C, i++) {
            for (j = i + 1, nextOffset = j * 0x5C; j < (int)sDriverCount; nextOffset += 0x5C, j++) {
                nextNumber = *(int *)(sDriverList + nextOffset + 4);
                number = *(int *)((u32)offset + (u32)sDriverList + 4);
                if (number == nextNumber) {
                    debug_print(STR_DUP_DRIVER_NUM, (void *)((u32)offset + (u32)sDriverList + 8), sDriverList + nextOffset + 8, nextNumber);
                }
            }
        }
    }

    {
        register int j;
        register int i;
        register int nextOffset;
        register int offset;
        register int number;
        register int nextNumber;

        for (i = 0, offset = 0; i < (int)gVehicleInfoCount; offset += 0xA8, i++) {
            for (j = i + 1, nextOffset = j * 0xA8; j < (int)gVehicleInfoCount; nextOffset += 0xA8, j++) {
                number = *(int *)((u32)offset + (u32)gVehicleInfoList + 4);
                nextNumber = *(int *)(gVehicleInfoList + nextOffset + 4);
                if (number == nextNumber) {
                    debug_print(STR_DUP_VEHICLE_NUM, (void *)((u32)offset + (u32)gVehicleInfoList + 0x2C), gVehicleInfoList + nextOffset + 0x2C, number);
                }
            }
        }
    }
}
#pragma pop
extern unsigned char sPlayerNameFormat[];  /* "Player-%d": default base-driver name */
extern void *memset(void *, int, unsigned int);
/* File-local view of the fixed base-driver record table (11 slots of 0x5C bytes;
 * slots 0..3 are the playable base drivers). initDriverRecord resets one slot:
 * id = -1000 means "unassigned", name = "Player-<n>", rating = 1000. */
static struct {
    struct {
        u32 unk0;
        s32 id;          /* driver number; -1000 while the slot is unassigned */
        char name[0x40]; /* "Player-<slot+1>" by default */
        s32 rating;      /* 1000 by default */
        u8 pad[0x10];
    } d[11];
    u8 pad[0x410 - 11 * 0x5C];
} sLocalDriverPool;
/* Per-slot lookup byte tables cleared (byte 0) alongside each driver record. */
static u8 sLocalSlotFlags[4][8];
static u8 sLocalSlotData[4][0x68];
#pragma push
#pragma use_lmw_stmw off
/* (Re)initialize base-driver slot `driverIndex` (0..3): zero its 0x5C-byte record,
 * mark it unassigned with the sentinel id -1000, give it the default name
 * "Player-<n>" (1-based), set the default rating 1000, and clear the slot's
 * lookup flag and data bytes. Called by initDriverVehicleData and by the
 * resetPlayerDriver thunk (resetDriverSlot) whenever the base table is reset. */
void initDriverRecord(int driverIndex) {
    memset(&sLocalDriverPool.d[driverIndex], 0, 0x5C);
    sLocalDriverPool.d[driverIndex].id = -1000;
    ((void (*)(char *, int, const char *, ...))boundedSprintf)(
        sLocalDriverPool.d[driverIndex].name, 0x40, (const char *)sPlayerNameFormat, driverIndex + 1);
    sLocalDriverPool.d[driverIndex].rating = 1000;
    sLocalSlotFlags[driverIndex][0] = 0;
    sLocalSlotData[driverIndex][0] = 0;
}
#pragma pop
void fillVehicleSlotColor(const void *vehicleInfo, int slotIndex, void *slotRecord) {
    /* Fill a vehicle's slot record with the color index chosen for one of its
     * four slots: use the preferred color offset by the slot when set, or else
     * derive it from the vehicle number. */
    struct VehicleInfo {
        int index;           /* +0x00 its place in the vehicle table */
        int number;          /* +0x04 the number the game hands out */
        char pad[0x8C];      /* includes int colors[12] at +0x64 */
        int preferredColor;  /* +0x94 -1 when no preferred color */
        int colorCount;      /* +0x98 number of valid colors */
    };
    struct VehicleSlot {
        int colorIndex;    /* +0x00 */
        int colorIndex2;   /* +0x04 kept equal to colorIndex here */
        signed char flag;  /* +0x08 cleared with the record */
    };
    const struct VehicleInfo *vehicle = vehicleInfo;
    struct VehicleSlot *slot = slotRecord;
    int preferredColor;
    int colorIndex;
    int colorCount;
    int derivedColor;

    memset(slot, 0, 0xC);
    preferredColor = vehicle->preferredColor;
    slot->flag = 0;
    if (preferredColor >= 0) {
        colorIndex = (preferredColor + slotIndex) % vehicle->colorCount;
        slot->colorIndex = colorIndex;
        slot->colorIndex2 = colorIndex;
        return;
    }
    colorCount = vehicle->colorCount;
    derivedColor = (vehicle->number + ((slotIndex * colorCount) / 4)) % colorCount;
    slot->colorIndex = derivedColor;
    slot->colorIndex2 = derivedColor;
}
#pragma dont_inline on
/* 'Drvr' resource callback: clear the 0x960-byte sVehicleSlotTable, then for every
 * vehicle in gVehicleInfoList that is not borrowing another vehicle's data (flags +0xA0
 * bit 2), fill its four slot color records via getVehicleSlotRecord/fillVehicleSlotColor. */
/* Clear the vehicle slot color table, then refill slot colors for every non-borrowing vehicle in the driver list. */ void refreshVehicleSlotColors(void) {
    int offset;
    int count;
    void *entry;
    int slot;

    memset(sVehicleSlotTable, 0, 0x960);
    count = 0;
    offset = 0;
    goto loop_test;
loop_body:
    entry = gVehicleInfoList + offset;
    if ((*(int *)((char *)entry + 0xA0) & 2) == 0) {
        slot = 0;
        do {
            fillVehicleSlotColor(entry, slot, getVehicleSlotRecord(entry, slot));
            slot++;
        } while (slot < 4);
    }
    offset += 0xA8;
    count++;
loop_test:
    if (count < (int)gVehicleInfoCount) {
        goto loop_body;
    }
}
#pragma dont_inline reset
