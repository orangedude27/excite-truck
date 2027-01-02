// Code of main that had no source file yet: decomp.wtf gave it this one.

#pragma cplusplus on
struct Parser {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual int has(const char *);
    virtual int enumerate(int, char **, int *);
    virtual const char *getString(const char *);
    virtual void slot6();
    virtual int getCount(const char *);
    virtual int getOption(const char *, int);
    virtual float getFloat(const char *);
    virtual float getFloatDef(const char *, float);
    virtual void slot11();
    virtual int getFlag(const char *, int);
};
// Same object seen through a vtable without the two leading destructor slots.
struct Parser2 {
    virtual void m0();
    virtual int has(const char *);
    virtual void m2();
    virtual const char *getString(const char *);
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual float getFloat(const char *);
    virtual float getFloatDef(const char *, float);
    virtual void m9();
    virtual int getFlag(const char *, int);
};
struct Parser72028 {
    virtual void _00();
    virtual int has(const char *);
    virtual int enumerate(int, char **, int *);
    virtual const char *getString(const char *);
    virtual void _10();
    virtual int getCount(const char *);
    virtual int getOption(const char *, int);
    virtual float getFloat(const char *);
    virtual float getFloatDef(const char *, float);
    virtual void _24();
    virtual int getFlag(const char *, int);
};
struct Manager {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void *getCamera() = 0;
};
extern "C" static inline void *callGetCamera(void *manager) {
    return ((Manager *)manager)->getCamera();
}
#pragma cplusplus reset

// split_file divides it into the game's real files (file_status shows its range).

extern void updateCameraFromRegionGroup(int, void *);
extern int stricmp(const char *, const char *);
extern char *camTypeNames[];
#define sCamTypeNames camTypeNames

enum CamType {
    CAM_TYPE_FIXED = 0,
    CAM_TYPE_PAN = 1,
    CAM_TYPE_ZOOM = 2,
    CAM_TYPE_CLOSEUP = 3,
    CAM_TYPE_CHASE = 4,
    CAM_TYPE_IN_CAR = 5,
    CAM_TYPE_TWIRL = 6,
    CAM_TYPE_WHEEL = 7,
    CAM_TYPE_REV_WHEEL = 8,
    CAM_TYPE_BUTT = 9,
    CAM_TYPE_HELI = 10,
    CAM_TYPE_MAX = 11,
    CAM_TYPE_R_FIXED = 12,
    CAM_TYPE_S_PAN = 13,
    CAM_TYPE_S_ZOOM = 14,
    CAM_TYPE_S_CLOSEUP = 15,
    CAM_TYPE_HOOD = 16,
    CAM_TYPE_FLYCAM = 17,
    CAM_TYPE_COUNT = 18
};
extern float lbl_80563F48;
extern float lbl_80563F88;
extern void *memset(void *, int, unsigned int);
void *getSceneState(void);
extern void samplePathAtDistance(void **, void *, float);
void loadCameraValTables();
#pragma push
#pragma small_data off
extern unsigned char gRegionGroups[];
#pragma pop
#pragma push
#pragma small_data off
extern char cameraSlotTable[];
#pragma pop
extern int cameraSlotCount;
extern int lbl_8055F54C;
extern signed char gRegionGate;
extern float floatZeroConst;
extern float lbl_80563F44;
extern unsigned char cameraDebugFlag;
extern float cameraPeriod;
extern unsigned char lbl_8055F559;
extern unsigned char lbl_8055F55A;
extern const char lbl_8055C59C[4];
extern const char lbl_80346D90[];
extern const char lbl_80346DC8[];
extern char cameraRegionDefs[];
extern int isReplayMode(void);
extern void samplePathAtPackedPosition(void *, void *, int);
extern int samplePathNodeValue(void *, void *);
extern void Abend_Log(const char *, ...);
extern int scoreCameraRegion(void *, void *, float *, int);
extern int findBestRegion(void *, int);
/* Zero all four components of vec (a 4-float vector). floatZeroConst is 0.0f. */
/* Zeroes all four float components of a 4-float vector (store order 0,1,3,2 as compiled). */ void zeroVec4(void *vec) {
    float zeroScalar = floatZeroConst;
    ((float *)vec)[0] = zeroScalar;
    ((float *)vec)[1] = zeroScalar;
    ((float *)vec)[3] = zeroScalar;
    ((float *)vec)[2] = zeroScalar;
}

/* Debug printf stub (no-op). */
void DBPrintf_80270B00(const char *format, ...) {
#pragma unused(format)
}

#pragma dont_inline on
int getCurrentCameraType(void) {
    /* Return the mode/type (a CamType) at +4 of the current camera object from getSceneState. */
    return *(enum CamType *)((char *)getSceneState() + 4);
}
#pragma dont_inline reset

#pragma push
#pragma small_data off
/* Clear the region pointer of all 32 camera slot table entries (stride 0x1C) and reset the slot count. */ void clearCameraSlotTable(void) {
    /* Clear all 32 slot pointers in the global table (stride 0x1C) and reset its entry count. */
    volatile int *table = (volatile int *)cameraSlotTable;

    *table = 0;
    *(volatile int *)((char *)table + 0x1C) = 0;
    *(volatile int *)((char *)table + 0x38) = 0;
    *(volatile int *)((char *)table + 0x54) = 0;
    *(volatile int *)((char *)table + 0x70) = 0;
    *(volatile int *)((char *)table + 0x8C) = 0;
    *(volatile int *)((char *)table + 0xA8) = 0;
    *(volatile int *)((char *)table + 0xC4) = 0;
    *(volatile int *)((char *)table + 0xE0) = 0;
    *(volatile int *)((char *)table + 0xFC) = 0;
    *(volatile int *)((char *)table + 0x118) = 0;
    *(volatile int *)((char *)table + 0x134) = 0;
    *(volatile int *)((char *)table + 0x150) = 0;
    *(volatile int *)((char *)table + 0x16C) = 0;
    *(volatile int *)((char *)table + 0x188) = 0;
    *(volatile int *)((char *)table + 0x1A4) = 0;
    *(volatile int *)((char *)table + 0x1C0) = 0;
    *(volatile int *)((char *)table + 0x1DC) = 0;
    *(volatile int *)((char *)table + 0x1F8) = 0;
    *(volatile int *)((char *)table + 0x214) = 0;
    *(volatile int *)((char *)table + 0x230) = 0;
    *(volatile int *)((char *)table + 0x24C) = 0;
    *(volatile int *)((char *)table + 0x268) = 0;
    *(volatile int *)((char *)table + 0x284) = 0;
    *(volatile int *)((char *)table + 0x2A0) = 0;
    *(volatile int *)((char *)table + 0x2BC) = 0;
    *(volatile int *)((char *)table + 0x2D8) = 0;
    *(volatile int *)((char *)table + 0x2F4) = 0;
    *(volatile int *)((char *)table + 0x310) = 0;
    *(volatile int *)((char *)table + 0x32C) = 0;
    *(volatile int *)((char *)table + 0x348) = 0;
    *(volatile int *)&cameraSlotCount = 0;
    *(volatile int *)((char *)table + 0x364) = 0;
}

#pragma push
#pragma use_lmw_stmw off
#pragma small_data off
#pragma scheduling invalid_target
/* Rebuild the camera slot table: one cameraSlotTable slot per cameraRegionDef, filling aim floats via computeCameraSlotAim when debugOptions bit 8 is set; keeps one fallback slot when no regions exist. */ void buildCameraSlotTable(void *camera, int debugOptions) {
    /* Rebuild the camera slot table: clear it, then point one 0x1C-byte slot of cameraSlotTable
       at each of the cameraRegionCount 0x60-byte cameraRegionDefs (filling each slot's aim
       floats via computeCameraSlotAim and setting cameraDebugFlag when bit 8 of options is
       set), printing debug records along the way; if no regions exist, keep one fallback slot. */
    extern char lbl_80346B00[];
    extern char cameraRegionDefs[];
    extern char cameraSlotTable[];
    extern int cameraRegionCount;
    extern unsigned char cameraDebugFlag;
    extern void computeCameraSlotAim(void *, void *);
    register char *slotTable;
    register char *strings = lbl_80346B00;
    register char *region;
    register unsigned char printDetails;
    int recordCount;

    clearCameraSlotTable();
    recordCount = cameraRegionCount;
    if (recordCount == 0)
        return;
    printDetails = (debugOptions >> 8) & 1;
    cameraDebugFlag = printDetails;
    DBPrintf_80270B00(strings + 0x1E0, recordCount);
    region = cameraRegionDefs;
    slotTable = cameraSlotTable;
    debugOptions = 0;
    while (debugOptions < cameraRegionCount) {
        char *slot;
        DBPrintf_80270B00(strings + 0x1F8, debugOptions);
        DBPrintf_80270B00(strings + 0x208);
        *(char **)(slotTable + cameraSlotCount * 0x1C) = region;
        slot = slotTable + cameraSlotCount * 0x1C;
        if (printDetails != 0)
            computeCameraSlotAim(slot, camera);
        region += 0x60;
        debugOptions++;
        cameraSlotCount++;
    }
    if (cameraSlotCount == 0) {
        DBPrintf_80270B00(strings + 0x224);
        *(int *)cameraSlotTable = (int)cameraRegionDefs;
        if (printDetails != 0)
            computeCameraSlotAim(cameraSlotTable, camera);
        cameraSlotCount = 1;
    }
}
#pragma pop
/* Map a camera-slot record's raw type (its +0x5C field) to a grouping category: 1 for type 0, 2 for type 1, 0 for anything else. */ int getCameraSlotCategory(int recordType) {
    /* Map a record's raw type (its +0x5C field) to a display category:
     * type 0 -> 1, type 1 -> 2, anything else -> 0. */
    switch (recordType) {
    case 0: return 1;
    case 1: return 2;
    default: return 0;
    }
}

#pragma peephole on
/* qsort comparator: order sort entries by the float in each record chosen by the entry's "special" flag at +4 (offset 0xC when set, 0x4 otherwise). */ int compareCameraSlotsByValue(void *left, const void *right) {
    /* qsort comparator: order sort entries by the float in each record selected by the entry's "special" flag at +4. */
    float *rightValue;
    float *leftValue;
    if (*((const unsigned char *)right + 4) != 0) {
        rightValue = (float *)(*(char * const *)((const char *)right) + 0xC);
    } else {
        rightValue = (float *)(*(char * const *)((const char *)right) + 4);
    }
    if (*((unsigned char *)left + 4) != 0) {
        leftValue = (float *)(*(char **)left + 0xC);
    } else {
        leftValue = (float *)(*(char **)left + 4);
    }
    return (int)(*leftValue - *rightValue);
}
extern float lbl_80563F40;
#pragma scheduling invalid_target
void smoothAdjacentCameraSlots(void *entryA, void *entryB, float margin) {
    /* Update a shared clamped value for two nodes, using alternating record offsets selected by each node's flag. */
    unsigned char flag = *(unsigned char *)((char *)entryA + 4);
    char *record;
    float *valuePtr, *otherValuePtr;
    float value, otherValue, average;

    if (flag) {
        record = *(char **)entryA;
        valuePtr = (float *)(record + 0x10);
    } else {
        record = *(char **)entryA;
        valuePtr = (float *)(record + 8);
    }
    value = *valuePtr;

    if (*(unsigned char *)((char *)entryB + 4)) {
        otherValuePtr = (float *)(*(char **)entryB + 0xC);
    } else {
        otherValuePtr = (float *)(*(char **)entryB + 4);
    }
    otherValue = *otherValuePtr;

    if (flag) {
        valuePtr = (float *)(record + 0xC);
    } else {
        valuePtr = (float *)(record + 4);
    }
    if (value < *valuePtr) {
        value += margin;
    }

    if (flag) {
        valuePtr = (float *)(record + 0xC);
    } else {
        valuePtr = (float *)(record + 4);
    }
    if (otherValue < *valuePtr) {
        otherValue += margin;
    }

    if (flag) {
        valuePtr = (float *)(record + 0xC);
    } else {
        valuePtr = (float *)(record + 4);
    }

    average = lbl_80563F40 * (value + otherValue);
    if (*valuePtr > average) {
        otherValue = *valuePtr;
    } else {
        otherValue = average;
    }

    if (otherValue >= margin) {
        otherValue -= margin;
    }

    if (flag) {
        valuePtr = (float *)(record + 0x10);
    } else {
        valuePtr = (float *)(record + 8);
    }
    *valuePtr = otherValue;

    if (*(unsigned char *)((char *)entryB + 4)) {
        otherValuePtr = (float *)(*(char **)entryB + 0xC);
    } else {
        otherValuePtr = (float *)(*(char **)entryB + 4);
    }
    *otherValuePtr = otherValue;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
int fn_80270EC4(void *arg0, int arg1)
{
  struct SortEntry
  {
    char *record;
    unsigned char special;
    unsigned char pad[3];
  };
  extern char lbl_80346B00[];
  extern char cameraSlotTable[];
  extern int cameraSlotCount;
  extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));
  struct SortEntry entries[64];
  register char *name = lbl_80346B00;
  register int flags = arg1;
  register int groupOffset;
  register int one;
  register int zero;
  register int category;
  register int count;
  register int byteOffset;
  register int i;
  int __block_byteOffset;
  int last;
  struct SortEntry *p;
  char *record;
  int j;
  buildCameraSlotTable(arg0, flags);
  if ((flags & 0x100) != 0)
  {
    category = 0;
    one = 1;
    groupOffset = 0;
    zero = 0;
    do
    {
      record = cameraSlotTable;
      count = 0;
      __block_byteOffset = 0;
      i = 0;
      while (i < (*((volatile int *) (&cameraSlotCount))))
      {
        if (category == getCameraSlotCategory(*((int *) ((*((char **) record)) + 0x5C))))
        {
          struct SortEntry *out = (struct SortEntry *) (((char *) entries) + __block_byteOffset);
          ((struct SortEntry *) (((char *) entries) + __block_byteOffset))->record = record;
          out->special = zero;
          if ((*((unsigned char *) (record + 0x14))) != 0)
          {
            __block_byteOffset += 8;
            out = (struct SortEntry *) (((char *) entries) + __block_byteOffset);
            out->record = out[-1].record;
            ((struct SortEntry *) (((char *) entries) + __block_byteOffset))->special = one;
            count++;
          }
          count++;
          __block_byteOffset += 8;
        }
        record += 0x1C;
        i++;
      }

      if (count > 0)
      {
        int j;
        qsort(entries, count, 8, (int (*)(const void *, const void *)) compareCameraSlotsByValue);
        p = entries;
        last = count - 1;
        {
          float threshold = *((float *) ((((char *) (*((void **) (((char *) arg0) + 0x2C)))) + groupOffset) + 8));
          for (j = 0; j < last; j++, p++)
          {
            smoothAdjacentCameraSlots(p, &entries[j + 1], threshold);
          }

          smoothAdjacentCameraSlots(&entries[last], &entries[0], threshold);
        }
      }
      category++;
      groupOffset += 4;
    }
    while (category < 3);
    DBPrintf_80270B00(name + 0x250, cameraSlotCount);
    {
      int j;
      char *record = cameraSlotTable;
      for (j = 0; j < (*((volatile int *) (&cameraSlotCount))); record += 0x1C, j++)
      {
        DBPrintf_80270B00(name + 0x268, j, *((float *) (record + 4)), *((float *) (record + 8)));
        if ((*((unsigned char *) (record + 0x14))) != 0)
        {
          DBPrintf_80270B00(name + 0x27C, j, *((float *) (record + 0xC)), *((float *) (record + 0x10)));
        }
      }

    }
  }
}

#pragma cplusplus on
/*
 * find_best_region() of the "TV Set 1" camera module: pick the region the
 * subject should be judged by and return its index in the region array
 * cameraRegionDefs (stride 0x60), or -1 when there is no region at all.
 *
 * When the table was built with a camera (cameraDebugFlag), the point the camera
 * ray hits is worked out first and left in cameraPeriod, which is what
 * scoreCameraRegion scores the regions against.  Every slot of the live table
 * cameraSlotTable (stride 0x1C, cameraSlotCount of them) is then scored once:
 *   - the highest-scoring region scoreCameraRegion accepts wins outright
 *     (bestScore / bestIndex);
 *   - otherwise the highest-scoring region that is switched on (its +0x58) is
 *     kept as a fallback (fallbackScore / fallbackIndex);
 *   - with neither, and a group wanted, the search is repeated over every group
 *     (group = -1, the CG_ANY of the two debug strings) after complaining once;
 *     a second failure complains once more and gives up with -1.
 */
/* Pick the highest-scoring camera region for a subject, falling back to an enabled region or an all-groups retry, and return its index. */ extern "C" int findBestRegion(void *subject, int group) {
    struct { void *region; float t; int slot; } alongRay;
    struct { void *region; float t; int slot; } alongPath;
    float score;
    float scoreWhenUnscored;
    float bestScore;
    float fallbackScore;
    void *p; /* the camera first, then the table slot being scanned */
    int found;
    int foundFallback;
    int bestIndex;
    int fallbackIndex;
    int i;
    bestScore = lbl_80563F44;
    fallbackScore = bestScore;
    found = 0;
    foundFallback = 0;
    bestIndex = -1;
    fallbackIndex = -1;
    if (cameraDebugFlag != 0) {
        float *dest;
        p = (*(Manager **)((char *)subject + 0x270))->getCamera();
        dest = &cameraPeriod;
        if (isReplayMode() != 0) {
            samplePathAtPackedPosition(&alongRay, p, *(int *)((char *)subject + 0x2678));
            *dest = *(float *)((char *)alongRay.region + 0x1C) + *(float *)((char *)alongRay.region + 0x18) * alongRay.t;
        } else {
            int offset = samplePathNodeValue(p, (char *)p + 4);
            samplePathAtPackedPosition(&alongPath, p, offset);
            *dest = *(float *)((char *)alongPath.region + 0x1C) + *(float *)((char *)alongPath.region + 0x18) * alongPath.t;
        }
    }
    scoreWhenUnscored = lbl_80563F48;
    p = cameraSlotTable;
    for (i = 0; i < cameraSlotCount; p = (char *)p + 0x1C, i++) {
        score = scoreWhenUnscored;
        if (scoreCameraRegion(p, subject, &score, group) != 0) {
            if (found == 0 || bestScore < score) {
                bestScore = score;
                bestIndex = i;
                found = 1;
            }
        } else if (found == 0) {
            if (foundFallback == 0 || fallbackScore < score) {
                if (*(int *)(*(char **)p + 0x58) != 0) {
                    fallbackScore = score;
                    fallbackIndex = i;
                    foundFallback = 1;
                }
            }
        }
    }
    if (found == 0) {
        found = foundFallback;
        bestIndex = fallbackIndex;
    }
    if (found == 0) {
        if (group != -1) {
            if (lbl_8055F559 == 0) {
                lbl_8055F559 = 1;
                Abend_Log(lbl_8055C59C, lbl_80346D90);
            }
            return findBestRegion(subject, -1);
        }
        if (lbl_8055F55A == 0) {
            lbl_8055F55A = 1;
            Abend_Log(lbl_8055C59C, lbl_80346DC8);
        }
        return -1;
    }
    return ((unsigned int)*(char **)((char *)cameraSlotTable + bestIndex * 0x1C) - (unsigned int)cameraRegionDefs) / 96U;
}
#pragma cplusplus reset
#pragma push
#pragma small_data on
#pragma push
#pragma cplusplus on
#pragma scheduling invalid_target
extern const char lbl_8055C5A0[];
#pragma push
#pragma cplusplus on
#pragma scheduling invalid_target
/* Load camera and region definitions from a parsed node tree into the camera/region tables. */
/* Load camera and region definitions from a parsed value-file node tree into the camera and region tables, using a default value file when the main one is absent. */ extern "C" void loadCameraRegionDefs(void *rootNode) {
    class Item { public: virtual const char *getName(); };
    class Iterator { public: virtual void unused(); virtual Item *next(int); };
    extern char lbl_80346B00[];
    extern char sCameraDefs[];
    extern char cameraRegionDefs[];
    extern const char lbl_8055C59C[4];
    extern const char lbl_8055C5A0[1];
    extern int lbl_8055F548;
    extern int cameraRegionCount;
    extern unsigned char lbl_8055F55B;
    extern int isResourceRegistered(void *);
    extern void *getValueFile(void *);
    extern void releaseValueFile(void *);
    extern int fn_80272028(void *, void *);
    extern int fn_80272DCC(void *, void *);
    extern void clearCameraEntryTable(void);
    extern int registerSpecialCameraNode(void *);
    extern void fn_80277828(void);
    extern void Abend_Log(const char *, ...);
    extern int stricmp(const char *, const char *);
    register char *cameraTable;
    register char *regionTable;
    register Iterator *iterator;
    register Item *node;
    register int index;
    register char *stringBase = lbl_80346B00;
    cameraRegionCount = 0;
    lbl_8055F548 = 0;
    clearCameraEntryTable();
    if (isResourceRegistered(rootNode) != 0) {
        iterator = (Iterator *)getValueFile(rootNode);
        cameraTable = sCameraDefs;
        regionTable = cameraRegionDefs;
        index = 0;
        while ((node = iterator->next(index)) != 0) {
            if (stricmp(node->getName(), lbl_8055C5A0) == 0) {
                if (fn_80272DCC(cameraTable + lbl_8055F548 * 0x60, node) != 0)
                    lbl_8055F548 += 1;
            } else if (stricmp(node->getName(), stringBase + 0x2FC) == 0) {
                if (fn_80272028(regionTable + cameraRegionCount * 0x60, node) != 0)
                    cameraRegionCount += 1;
            } else if (registerSpecialCameraNode(node) == 0) {
                Abend_Log(stringBase + 0x30C, node->getName());
            }
            index += 1;
        }
        releaseValueFile(iterator);
    } else if (isResourceRegistered(stringBase + 0x334) != 0) {
        register Iterator *iterator;
        register Item *node;
        register int index;
        register char *cameraTable;
        iterator = (Iterator *)getValueFile(stringBase + 0x334);
        cameraTable = sCameraDefs;
        index = 0;
        while ((node = iterator->next(index)) != 0) {
            if (stricmp(node->getName(), lbl_8055C5A0) == 0) {
                if (lbl_8055F548 < 0xC8) {
                    if (fn_80272DCC(cameraTable + lbl_8055F548 * 0x60, node) != 0)
                        lbl_8055F548 += 1;
                    else
                        Abend_Log(stringBase + 0x340, index);
                } else if (lbl_8055F55B == 0) {
                    lbl_8055F55B = 1;
                    Abend_Log(lbl_8055C59C, stringBase + 0x370);
                }
            }
            index += 1;
        }
        releaseValueFile(iterator);
    }
    fn_80277828();
}
#pragma pop

#pragma dont_inline reset
#pragma pop

#pragma scheduling on
extern char lbl_80346E90[];
void loadCameraRegionDefs(void *);
/* Populate the camera and region tables by walking the "camera3.val" resource:
   loadCameraRegionDefs resets the tables and collects their entries. */
void loadCameraValTables(void) {
    loadCameraRegionDefs(lbl_80346E90);
}

typedef signed int s32;
typedef unsigned char u8;
void *getSessionOwner(void);
s32 fn_80270EC4(void *, s32);
/* RealName: refreshCameraSlotTable (reinitialize current object state while preserving a field) */
void refreshCameraSlotTable(void) {
    /* Rebuild the camera slot table for the currently selected camera type (fn_80270EC4
       rebuilds the owner's camera records), keeping the owner's field at +0xC intact. */
    s32 ownerField0C;
    void *owner;
    void *ownerSingleton;
    ownerSingleton = getSessionOwner();
    ownerField0C = *(s32 *)((u8 *)ownerSingleton + 0xC);
    owner = ownerSingleton;
    fn_80270EC4(owner, getCurrentCameraType());
    *(s32 *)((u8 *)owner + 0xC) = ownerField0C;
}

typedef float f32;
extern f32 degToRadScale;
#define DEG_TO_RAD degToRadScale /* pi / 180: converts degrees to radians */
#pragma opt_propagation off
/* Convert the three angles (degrees) in effect at +0xC/+0x10/+0x14 to radians
   by multiplying with degToRadScale (pi/180), and store them to out[0..2]. */
/* Convert the effect's three degree angles (+0xC/+0x10/+0x14) to radians via degToRadScale, storing them to out[0..2]. */ void convertEffectAnglesToRadians(void *out, void *effect)
{
  f32 scale, degX, degY, degZ;
  f32 radZ, radY, radX;
  degZ = *((f32 *) (((u8 *) effect) + 0x14));
  scale = degToRadScale;
  degY = *((f32 *) (((u8 *) effect) + 0x10));
  degX = *((f32 *) (((u8 *) effect) + 0xC));
  radZ = scale * degZ;
  radY = scale * degY;
  radX = scale * degX;
  *((f32 *) (((u8 *) out) + 8)) = radZ;
  *((f32 *) (((u8 *) out) + 0)) = radX;
  *((f32 *) (((u8 *) out) + 4)) = radY;
}
#pragma opt_propagation reset
extern f32 gEffectAngleMinRad;
extern f32 gEffectAngleMaxRad;
/* Convert a camera effect's interpolated C angle (+0x18, in degrees) to radians and clamp it to [gEffectAngleMinRad, gEffectAngleMaxRad]. */ f32 getClampedEffectAngleRadians(void *effect) {
    /* Return the effect field at +0x18 scaled by degToRadScale and clamped to [gEffectAngleMaxRad, gEffectAngleMinRad]. */
    f32 angleRadians;
    f32 result;
    f32 angleDegrees;
    angleDegrees = *(f32 *)((u8 *)effect + 0x18);
    angleRadians = degToRadScale;
    result = gEffectAngleMaxRad;
    angleRadians *= angleDegrees;
    result = (result < angleRadians) ? result : angleRadians;
    result = (result > gEffectAngleMinRad) ? result : gEffectAngleMinRad;
    return result;
}

#pragma cplusplus on
extern "C" int KERNEL_GetTimeMs(void);
extern "C" int lbl_8055F548;
extern "C" unsigned char lbl_8055F55C;
extern "C" unsigned char lbl_8055F480;
extern "C" float lbl_8055C598;
extern "C" float lbl_80563F40, lbl_80563F50, lbl_80563F54, lbl_80563F58, lbl_80563F5C, lbl_80563F60, lbl_80563F64, lbl_80563F68, lbl_80563F6C, lbl_80563F70, lbl_80563F74, lbl_80563F78;
extern "C" char lbl_80346E9C[], lbl_80346EC8[];
extern "C" int sCurrentDebugMatrix[12];
extern "C" void *isPhysicsReady(void);
extern "C" void NoiseWalk_Advance(void *, int, void *);
extern "C" void fn_80266070(void *, void *, void *, void *);
extern "C" void SplineCursor_Advance(void *, int, void *, int, float);
extern "C" void adjustCameraPositionAlongDirection(void *, void *, void *, void *, void *);
extern "C" void fn_80266388(void *, void *, void *, void *, void *);
extern "C" void invalidateIndex(void *);
extern "C" int probeGroundSurface(void *, void *);
extern "C" float getGroundHeightAt(void *, float, float);
extern "C" int randomIntInRange(int, int, int);
extern "C" void fn_80274730(void *, float, float, float, float);
extern "C" void fn_802749FC(void *, float *);
extern "C" void setupCameraForMode(int, void *);
extern "C" void updateCameraIdle(void *);
extern "C" void placeCameraMode3(void *);
extern "C" void fn_80266A0C(void *, float *, void *, float);
extern "C" void fn_80274F74(void *, float *, float);
extern "C" void updateLookAtDistance(void *, float, float);
extern "C" void fn_802751AC(void *);
extern "C" void fn_80275410(void *);
extern "C" void fn_802756A4(void *);
extern "C" void fn_80275938(void *);
extern "C" void placeOrbitCamera(void *, float, float, float);
extern "C" void fn_80275D0C(void *);
extern "C" void Abend_Panic(const char *, ...);
extern "C" void transformPoint(void *, float *, void *);
extern "C" void mat33Mul(void *, float *, void *);
extern "C" float PSVECDotProduct(const float *, const float *);
#pragma dont_inline off
#pragma cplusplus reset
struct W12 { int w[12]; };
struct Mat33_721 { float m[9]; };
struct Vec3_721 { float x, y, z; };
static inline void copyMat33_721(void *dst, const void *src) {
    *(struct Mat33_721 *)dst = *(const struct Mat33_721 *)src;
}
static inline void copyVec3_721(void *dst, const void *src) {
    *(struct Vec3_721 *)dst = *(const struct Vec3_721 *)src;
}
#pragma cplusplus on
extern "C" void updateCameraFromRegionGroup(int mode, void *arg1)
{
  void *s;
  struct Ent
  {
    float cur[3];
    float curB[3];
    float curC;
    unsigned char active;
    unsigned char flags;
    unsigned char pad1E[2];
    float from[3];
    float to[3];
    float fromB[3];
    float toB[3];
    float fromC;
    float toC;
    int mode;
    int pad5C;
  };
  struct Rec
  {
    char pad0[0x18];
    int choice[16];
    int count;
    int pad5C;
  };
  struct Zone
  {
    int pad0;
    float a0;
    float b0;
    float a1;
    float b1;
    int pad14[2];
  };
  struct Table
  {
    struct
    {
      int f0;
      int f4;
      int f8;
      int count;
    } hdr;
    char pad10[0x60];
    Ent ents[200];
    Rec recs[32];
    char pad5770[0x10];
    Zone zones[1];
  };
  Table *tbl = (Table *) gRegionGroups;
  char *cam;
  int arg;
  int changed;
  int idx;
  Ent *e;
  char *o = (char *) arg1;
  float temp;
  cam = (char *) (*((Manager **) ((*((char **) (o + 0x140))) + 0x270)))->getCamera();
  switch (((*((char **) (cam + 4))) != 0) ? (*((unsigned char *) ((*((char **) (cam + 4))) + 0x34))) : (3))
  {
    case 1:
      arg = 0;
      break;

    case 2:
      arg = 1;
      break;

    default:
      if (lbl_8055F55C == 0)
    {
      lbl_8055F55C = 1;
      Abend_Log(lbl_8055C59C, lbl_80346E9C);
    }

    case 0:
      arg = tbl->hdr.count + 2;
      break;

  }

  getCurrentCameraType();
  if (lbl_8055F548 > 1)
  {
    changed = 0;
    if (mode == 11)
    {
      idx = findBestRegion(*((void **) (o + 0x140)), arg);
      if (idx >= 0)
      {
        *((int *) (o + 0x14C)) = idx;
        if (idx != (*((int *) (o + 0x150))))
        {
          Rec *rec;
          *((int *) (o + 0x150)) = idx;
          {
            char *recBase = (char *)tbl + 0x4B70;
            rec = (Rec *)(recBase + idx * 0x60);
          }
          changed = 1;
          *((int *) (o + 0x148)) = rec->choice[randomIntInRange(6, 0, rec->count)];
        }
      }
    }
    else
    {
      idx = -1;
    }
    if (idx >= 0)
    {
      float vec[3];
      float d[3];
      e = &tbl->ents[*((int *) (o + 0x148))];
      if (e->active != 0)
      {
        Zone *z = &tbl->zones[idx];
        if (cameraDebugFlag != 0)
        {
          float a = z->a0;
          float b = z->b0;
          float t = lbl_80563F48;
          float v = cameraPeriod;
          float r;
          if (a >= b)
          {
            if (v >= a)
            {
              b += ((float *) ((*((char **) (cam + 0x2C))) + 8))[((*((char **) (cam + 4))) != 0) ? (*((unsigned char *) ((*((char **) (cam + 4))) + 0x34))) : (3)];
            }
            else
            {
              a -= ((float *) ((*((char **) (cam + 0x2C))) + 8))[((*((char **) (cam + 4))) != 0) ? (*((unsigned char *) ((*((char **) (cam + 4))) + 0x34))) : (3)];
            }
          }
          if ((a <= v) && (v <= b))
          {
            t = (v - a) / (b - a);
          }
          else
          {
            a = z->a1;
            b = z->b1;
            if (a >= b)
            {
              if (v >= a)
              {
                b += ((float *) ((*((char **) (cam + 0x2C))) + 8))[((*((char **) (cam + 4))) != 0) ? (*((unsigned char *) ((*((char **) (cam + 4))) + 0x34))) : (3)];
              }
              else
              {
                a -= ((float *) ((*((char **) (cam + 0x2C))) + 8))[((*((char **) (cam + 4))) != 0) ? (*((unsigned char *) ((*((char **) (cam + 4))) + 0x34))) : (3)];
              }
            }
            if ((a <= v) && (v <= b))
            {
              t = (v - a) / (b - a);
            }
          }
          if (t < lbl_80563F44)
          {
            r = lbl_80563F44;
          }
          else if (t > lbl_80563F50)
          {
            r = lbl_80563F50;
          }
          else if (t > lbl_80563F48)
          {
            float temp2;
            temp = lbl_80563F54 * t;
            temp2 = lbl_80563F58 * t;
            r = (t * (temp * t)) + (temp2 * t);
          }
          else
          {
            float temp2;
            temp = lbl_80563F54 * t;
            temp2 = lbl_80563F58 * t;
            r = (t * (temp * t)) - (temp2 * t);
          }
          {
            float p[3];
            float q[3];
            p[1] = e->from[1] + (r * (e->to[1] - e->from[1]));
            p[2] = e->from[2] + (r * (e->to[2] - e->from[2]));
            p[0] = e->from[0] + (r * (e->to[0] - e->from[0]));
            e->cur[0] = p[0];
            e->cur[1] = p[1];
            e->cur[2] = p[2];
            q[1] = e->fromB[1] + (r * (e->toB[1] - e->fromB[1]));
            q[0] = e->fromB[0] + (r * (e->toB[0] - e->fromB[0]));
            q[2] = e->fromB[2] + (r * (e->toB[2] - e->fromB[2]));
            e->curB[0] = q[0];
            e->curB[1] = q[1];
            e->curB[2] = q[2];
            e->curC = e->fromC + (r * (e->toC - e->fromC));
          }
        }
        else
        {
          e->cur[0] = e->from[0];
          e->cur[1] = e->from[1];
          e->cur[2] = e->from[2];
          e->curB[0] = e->fromB[0];
          e->curB[1] = e->fromB[1];
          e->curB[2] = e->fromB[2];
          e->curC = e->fromC;
        }
      }
      {
        float zero;
        *((float *) (o + 0x7C)) = e->cur[0];
        *((float *) (o + 0x80)) = e->cur[1];
        *((float *) (o + 0x84)) = e->cur[2];
        zero = 0.0f;
        *((float *) (o + 0x120)) = zero;
        *((float *) (o + 0x124)) = zero;
        *((float *) (o + 0x128)) = zero;
      }
      if (lbl_8055F54C != e->mode)
      {
        invalidateIndex(o + 0x1EC);
      }
      if ((e->flags & 2) != 0U)
      {
        s = isPhysicsReady();
        NoiseWalk_Advance(o + 0x160, KERNEL_GetTimeMs(), s);
        fn_80266070(o + 0x160, o + 0x4C, o + 0xE4, o + 0x12C);
      }
      else
      {
        *((float *) (o + 0x4C)) = *((float *) (o + 0xE4));
        *((float *) (o + 0x50)) = *((float *) (o + 0xE8));
        *((float *) (o + 0x54)) = *((float *) (o + 0xEC));
      }
      if (e->flags & 1)
      {
        s = isPhysicsReady();
        float diff;
        float v;
        SplineCursor_Advance(o + 0x178, KERNEL_GetTimeMs(), s, changed, *((float *) (o + 0xBC)));
        diff = (*((float *) (o + 0xBC))) - (*((float *) (o + 0x180)));
        v = (*((float *) (o + 0x180))) + ((*((float *) (o + 0x184))) * diff);
        *((float *) (o + 0x194)) = v;
        *((float *) (o + 0xBC)) = v;
      }
      switch (e->mode)
      {
        case 1:
        {
          float c = e->curC;
          fn_80274730(o, degToRadScale * c, lbl_80563F44, lbl_80563F44, lbl_80563F48);
          break;
        }

        case 5:
        {
          lbl_8055F480 = 1;
          vec[0] = lbl_80563F5C;
          vec[1] = lbl_80563F50;
          vec[2] = lbl_80563F48;
          fn_802749FC(o, vec);
          break;
        }

        case 4:
          setupCameraForMode(4, o);
          break;

        case 2:
          updateCameraIdle(o);
          break;

        case 3:
          placeCameraMode3(o);
          break;

        case 12:
        {
          float tmp[3];
          float f = getClampedEffectAngleRadians(e);
          convertEffectAnglesToRadians(tmp, e);
          fn_80266A0C(o, tmp, e, f);
          break;
        }

        case 0:
        {
          float tmp[3];
          float f = getClampedEffectAngleRadians(e);
          convertEffectAnglesToRadians(tmp, e);
          fn_80274F74(o, tmp, f);
          break;
        }

        case 17:
          updateLookAtDistance(o, e->curB[0], e->curB[1]);
          break;

        case 16:
          fn_802751AC(o);
          break;

        case 7:
          fn_80275410(o);
          break;

        case 8:
          fn_802756A4(o);
          break;

        case 9:
          fn_80275938(o);
          break;

        case 6:
          placeOrbitCamera(o, lbl_80563F60, lbl_80563F64, lbl_80563F50);
          break;

        case 10:
          fn_80275D0C(o);
          break;

        default:
          Abend_Panic(lbl_80346EC8);
          break;

      }

      lbl_8055F54C = e->mode;
      if (e->flags & 1)
      {
        adjustCameraPositionAlongDirection(o + 0x178, o + 0x7C, o + 0x7C, o + 0x70, o + 0x4C);
      }
      if (e->flags & 4)
      {
        fn_80266388(o + 0x188, isPhysicsReady(), o + 0x58, e, *((void **) (o + 0x140)));
      }
      if (e->flags & 8)
      {
        float dot;
        d[0] = (*((float *) (o + 0xE4))) - (*((float *) (o + 0x7C)));
        d[1] = (*((float *) (o + 0xE8))) - (*((float *) (o + 0x80)));
        d[2] = (*((float *) (o + 0xEC))) - (*((float *) (o + 0x84)));
        dot = PSVECDotProduct(d, (float *) (o + 0x70));
        dot = (lbl_8055C598 < lbl_80563F48) ? (dot) : (lbl_8055C598);
        dot = (dot > lbl_80563F68) ? (dot) : (lbl_80563F68);
        *((float *) (o + 0x1A0)) = dot;
      }
    }
    else if (idx != (-10))
    {
      struct {
        float m[9];
        float a[3];
      } tr;
      tr.a[0] = lbl_80563F48;
      tr.a[1] = lbl_80563F6C;
      tr.a[2] = lbl_80563F48;
      tr.m[0] = lbl_80563F50;
      tr.m[1] = lbl_80563F48;
      tr.m[2] = lbl_80563F48;
      tr.m[3] = lbl_80563F48;
      tr.m[4] = lbl_80563F48;
      tr.m[5] = lbl_80563F50;
      tr.m[6] = lbl_80563F48;
      tr.m[7] = lbl_80563F44;
      tr.m[8] = lbl_80563F48;
      transformPoint(o + 0x7C, tr.a, o + 0xC0);
      mat33Mul(o + 0x58, tr.m, o + 0xC0);
      copyMat33_721(sCurrentDebugMatrix, o + 0x58);
      copyVec3_721(sCurrentDebugMatrix + 9, o + 0x7C);
    }
  }
  else
  {
    float x = *((float *) (o + 0xE4));
    float z = *((float *) (o + 0xEC));
    float k = lbl_80563F70;
    float h = lbl_80563F74;
    float c = lbl_80563F40;
    *((float *) (o + 0x7C)) = k * (((float) ((int) (c + (h + (x / k))))) - h);
    *((float *) (o + 0x84)) = k * (((float) ((int) (c + (h + (z / k))))) - h);
    invalidateIndex(o + 0x1EC);
    if (probeGroundSurface(o + 0x1EC, o + 0x7C) == 0)
    {
      *((float *) (o + 0x80)) = getGroundHeightAt(o + 0x1EC, *((float *) (o + 0xE4)), *((float *) (o + 0xEC)));
    }
    *((float *) (o + 0x80)) += lbl_80563F78;
    updateCameraIdle(o);
    copyMat33_721(sCurrentDebugMatrix, o + 0x58);
    copyVec3_721(sCurrentDebugMatrix + 9, o + 0x7C);
  }
}
#pragma dont_inline on
#pragma cplusplus reset
/* CameraType_fromName: look up a camera mode index by its name string, returning CAM_TYPE_MAX (11) if not found. */
/* Look up a camera mode index by its name string, returning CAM_TYPE_MAX (11) if not found. */ int cameraTypeFromName(const char *typeName) {
    char **nameEntry = sCamTypeNames;
    int typeIdx = 0;
    do {
        if ((typeIdx != CAM_TYPE_MAX) && (stricmp(typeName, *nameEntry) == 0)) return typeIdx;
        ++typeIdx;
        ++nameEntry;
    } while (typeIdx < CAM_TYPE_COUNT);
    return CAM_TYPE_MAX;
}
#pragma cplusplus on
extern "C" void initCameraTypeRecord(void *);
extern "C" unsigned char findEventIdByName(int);
extern "C" int strncmp(const char *, const char *, unsigned int);
extern "C" int sprintf(char *, const char *, ...);
extern "C" void DBPrintf_80270B00(const char *, ...);
extern "C" char lbl_80346B00[];
 extern "C" char lbl_8055C5A4;
 extern "C" char lbl_8055C5AC;
 extern "C" char lbl_8055C5B4;
extern "C" int fn_80272028(void *arg0, Parser72028 *arg1, int arg_sp0)
{
  char *path;
  int hash;
  char buffer[0x10];
  register char *name;
  register Parser72028 *parser;
  register void *output;
  char *p;
  int index;
  
  unsigned char bit;
  name = lbl_80346B00;
  parser = arg1;
  output = arg0;
  initCameraTypeRecord(arg0);
  if (parser->has(name + 0x424) == 0)
  {
    DBPrintf_80270B00(name + 0x430, name + 0x424);
    return 0;
  }
  *((float *) output) = parser->getFloat(name + 0x424);
  if (parser->has(name + 0x464) == 0)
  {
    DBPrintf_80270B00(name + 0x430, name + 0x464);
    return 0;
  }
  *((float *) (((char *) output) + 4)) = parser->getFloat(name + 0x464);
  if (parser->has(name + 0x470) == 0)
  {
    DBPrintf_80270B00(name + 0x430, name + 0x470);
    return 0;
  }
  *((float *) (((char *) output) + 8)) = parser->getFloat(name + 0x470);
  if (parser->has(&lbl_8055C5A4) == 0)
  {
    DBPrintf_80270B00(name + 0x430, &lbl_8055C5A4);
    return 0;
  }
  *((float *) (((char *) output) + 0xC)) = parser->getFloat(&lbl_8055C5A4);
  *((int *) (((char *) output) + 0x5C)) = parser->getOption(&lbl_8055C5AC, 2);
  index = 0;
  while (parser->enumerate(index, &path, &hash) != 0)
  {
    register char *s = path;
    if ((strncmp(s, &lbl_8055C5B4, 5) == 0) && (s[5] != '_'))
    {
      bit = findEventIdByName(hash);
      if (((int) bit) < 0x20)
      {
        *((int *) (((char *) output) + 0x10)) |= 1 << bit;
      }
      else
      {
        *((int *) (((char *) output) + 0x14)) |= 1 << (bit - 0x20);
      }
    }
    index++;
  }

  if (parser->has(name + 0x47C) == 0)
  {
    DBPrintf_80270B00(name + 0x430, name + 0x47C);
    return 0;
  }
  *((int *) (((char *) output) + 0x58)) = parser->getCount(name + 0x47C);
  p = (char *) output;
  for (index = 0; index < (*((int *) (((char *) output) + 0x58))); index++)
  {
    sprintf(buffer, name + 0x48C, index);
    if (parser->has(buffer) == 0)
    {
      DBPrintf_80270B00(name + 0x430, buffer);
      if (((!name) && (!name)) && (!name))
      {
      }
      return 0;
    }
    *((int *) (p + 0x18)) = parser->getCount(buffer);
    p += 4;
  }

  return 1;
}
#pragma cplusplus reset

extern int stricmp(const char *, const char *);
extern char *camTypeNames[];
extern float lbl_80563F48;
extern float lbl_80563F88;
extern void *memset(void *, int, unsigned int);
#pragma scheduling invalid_target
/* Default-initialize a camera type record (0x60 bytes; the entries of the table
 * initialized here are the ones cameraTypeFromName looks up, e.g. "TV Set 1"):
 * zero the three offset floats, set the default radius of 10, clear the two
 * event-id mask words at +0x10, zero the count at +0x58 and give the option at
 * +0x5C its default of 2.  Runs before the .txt parser fills the record in. */
void initCameraTypeRecord(void *obj) {
    float radius = 10.0f;
    float zero = 0.0f;
    *(float *)((char *)obj + 0x0) = zero;
    *(float *)((char *)obj + 0x4) = zero;
    *(float *)((char *)obj + 0x8) = zero;
    *(float *)((char *)obj + 0xC) = radius;
    memset((char *)obj + 0x10, 0, 8);
    *(int *)((char *)obj + 0x58) = 0;
    *(int *)((char *)obj + 0x5C) = 2;
}

#pragma processor 750
/* Sample a 2D path position: samplePathAtDistance locates the path node and 0..1 fraction at the follower's distance, then lerp the node's (x,y) toward the next node's by that fraction into outPos. */ /* Sample a 2D path position: samplePathAtDistance finds the path node and 0..1 fraction at the follower's distance, then lerp the node's (x,y) toward the next node's by that fraction into outPos. */ /* Sample a 2D path position: samplePathAtDistance finds the path node and 0..1 fraction at the follower's distance, then lerp the node's (x,y) toward the next node's by that fraction into outPos. */ void samplePathPosition(void *follower, void *outPos) {
    void *sample;
    void *node;
    float fraction;
    float startX;
    float startY;
    ((void (*)(void **, void *))samplePathAtDistance)(&sample, follower);
    node = sample;
    fraction = *(float *)((char *)&sample + 4);
    startX = *(float *)node;
    *(float *)outPos = startX + (*(float *)*(void **)((char *)node + 0x14) - startX) * fraction;
    startY = *(float *)((char *)node + 4);
    *(float *)((char *)outPos + 4) = startY + (*(float *)((char *)*(void **)((char *)node + 0x14) + 4) - startY) * fraction;
}
extern float lbl_8055F560, lbl_80563F40, lbl_80563F48;
extern void samplePathAtDistance(void **, void *, float);
#pragma ppc_psq_save off
#pragma ppc_psq_save off
float fn_80272428(void *arg0, void *arg1, float a, float b, float radius)
{
  struct Result
  {
    void *node;
    float fraction;
    s32 mode;
  };
  struct Point
  {
    float x;
    float y;
  };
  float period = *((float *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x2C)))) + 8));
  struct Result resultA;
  struct Result resultB;
  volatile struct Point pointA;
  volatile struct Point pointB;
  volatile struct Point deltaA;
  volatile struct Point deltaB;
  void *new_var[2];
  float fraction;
  float dx_1;
  float dx_2;
  float dy_1;
  float dy_2;
  float squareX_1;
  float squareX_2;
  float squareY;
  float x;
  float y;
  double tmpD;
  float distA;
  float distB;
  float mid;
  register float argA = a;
  register float argB = b;
  register float argR = radius;
  float temp;
  float temp2;
  float temp3;
  float temp4;
  float temp5;
  float temp6;
  if (argA > argB)
  {
    float span = argB - (argA - period);
    temp3 = span * span;
    temp = temp3;
    if (temp < lbl_8055F560)
    {
      return argA;
    }
  }
  else
  {
    float span = argB - argA;
    if ((span * span) < lbl_8055F560)
    {
      return argA;
    }
  }
  samplePathAtDistance((void **) (&resultA), arg0, argA);
  new_var[1] = resultA.node;
  fraction = resultA.fraction;
  new_var[0] = (0, *((void **) (((u8 *) new_var[1]) + 0x14)));
  temp6 = *((float *) (((u8 *) new_var[0]) + 4));
  temp2 = *((float *) new_var[1]);
  temp4 = *((float *) (((u8 *) new_var[1]) + 4));
  y = temp4;
  x = temp2 + (fraction * ((*((float *) new_var[0])) - temp2));
  temp5 = fraction * (temp6 - y);
  y = (*((float *) (((u8 *) new_var[1]) + 4))) + temp5;
  dy_1 = y - (*((float *) (((u8 *) arg1) + 4)));
  dx_1 = x - (*((float *) arg1));
  pointA.x = x;
  pointA.y = y;
  squareX_1 = dx_1 * dx_1;
  deltaA.x = dx_1;
  squareY = dy_1 * dy_1;
  deltaA.y = dy_1;
  tmpD = __fabs((double) (argR - (squareX_1 + squareY)));
  distA = (float) tmpD;
  if (distA < lbl_8055F560)
  {
    return argA;
  }
  samplePathAtDistance((void **) (&resultB), arg0, argB);
  new_var[1] = resultB.node;
  fraction = resultB.fraction;
  new_var[0] = (0, *((void **) (((u8 *) new_var[1]) + 0x14)));
  temp6 = *((float *) (((u8 *) new_var[0]) + 4));
  temp2 = *((float *) new_var[1]);
  temp4 = *((float *) (((u8 *) new_var[1]) + 4));
  y = temp4;
  x = temp2 + (fraction * ((*((float *) new_var[0])) - temp2));
  temp5 = fraction * (temp6 - y);
  y = (*((float *) (((u8 *) new_var[1]) + 4))) + temp5;
  dy_2 = y - (*((float *) (((u8 *) arg1) + 4)));
  dx_2 = x - (*((float *) arg1));
  pointB.x = x;
  pointB.y = y;
  squareX_2 = dx_2 * dx_2;
  deltaB.x = dx_2;
  squareY = dy_2 * dy_2;
  deltaB.y = dy_2;
  tmpD = __fabs((double) (argR - (squareX_2 + squareY)));
  distB = (float) tmpD;
  if (distB < lbl_8055F560)
  {
    return argB;
  }
  if (argA > argB)
  {
    mid = (argB + (argA - period)) * lbl_80563F40;
    if (mid < lbl_80563F48)
    {
      mid = mid + period;
    }
  }
  else
  {
    mid = (argA + argB) * lbl_80563F40;
  }
  if (distA < distB)
  {
    return fn_80272428(arg0, arg1, argA, mid, argR);
  }
  return fn_80272428(arg0, arg1, mid, argB, argR);
}
#pragma ppc_psq_save reset
#pragma ppc_psq_save reset
extern char lbl_8034705C[];
/* Debug trace of a path sample: print the given curve parameter and the 2D point
 * the follower sits at, as "  %s: %.3f  (%.3f, %.3f)".  `label` is the address
 * of the sample's name string, passed as an int by the callers. */
void debugPrintPathSample(int label, void *follower, float param) {
    float point[2];
    samplePathPosition(follower, point);
    DBPrintf_80270B00(lbl_8034705C, label, param, point[0], point[1]);
}

#pragma dont_inline on
/* RealName: IsFloatStrictlyBetween_802726AC - 1 when value lies strictly between
   the two bounds, whichever order they are given in. isFloatInRangeInclusive adds the two
   endpoints; kept out of line so that caller shares this half. */
/* Return 1 when value lies strictly between the two bounds, whichever order they are given in; isFloatInRangeInclusive adds the two endpoints. */ s32 isFloatStrictlyBetween(f32 value, f32 boundA, f32 boundB) {
    /* Return 1 when value lies strictly between boundA and boundB, whichever order they are given. */
    if (boundA < boundB) {
        return (boundA < value) && (value < boundB);
    }
    return (boundA > value) && (value > boundB);
}
#pragma dont_inline reset

extern int isFloatStrictlyBetween(float, float, float);
/* RealName: IsFloatInRangeInclusive_802726EC - 1 when value is either bound or
   lies strictly between them (the bounds may come in either order); the strict
   middle is isFloatStrictlyBetween. The curve intersection code calls it with
   0.0f..1.0f (lbl_80563F48..lbl_80563F50) so that only quadratic roots falling
   on the segment being tested are kept. */
/* Return 1 when value equals either bound or lies strictly between them (bounds in either order); the curve intersection code calls it with 0.0f..1.0f so only quadratic roots on the tested segment are kept. */ int isFloatInRangeInclusive(float value, float boundA, float boundB) {
    int inRange = 0;
    if (value == boundA || value == boundB || isFloatStrictlyBetween(value, boundA, boundB) != 0) {
        inRange = 1;
    }
    return inRange;
}

extern float s_floatEpsilon[];
extern float lbl_80563F40, lbl_80563F48, lbl_80563F50, lbl_80563F8C, lbl_80563F90;
extern double fabs(double);
extern double mslSqrt(void);
extern void fn_801355C0(void *, void *, int, void **, int);
extern void *memmove(void *, void *, int);
#pragma cplusplus on
void computeCameraSlotAim(void *arg0, void *arg1) {
    typedef struct {
        float x;
        float y;
    } Vec2;
    typedef struct {
        void *seg;
        float t;
        int flag;
    } PathQuery;
    typedef struct Seg {
        float x;
        float y;
        float unk8;
        float unkC;
        unsigned int index;
        struct Seg *next;
        float segLen;
        float segOffset;
    } Seg;
    typedef struct {
        void *def;
        float vals[4];
        unsigned char hasFour;
    } CamSlot;

    PathQuery query;
    Vec2 center;
    float four;
    float one;
    float zero;
    float totalLen;
    float radius;
    float radiusSq;
    Seg *head;
    Seg *cur;
    int count;
    int done;
    char *base = lbl_80346B00;
    CamSlot *slot = (CamSlot *)arg0;
    float two;

    {
        void *def = slot->def;
        float cx = *(float *)def;
        float cy = *(float *)((char *)def + 8);
        center.x = cx;
        center.y = cy;
    }
    radius = *(float *)((char *)slot->def + 0xC);
    totalLen = *(float *)((char *)*(void **)((char *)arg1 + 0x2C) + 8);
    radiusSq = radius * radius;
    *(int *)((char *)arg1 + 0xC) = getCameraSlotCategory(*(int *)((char *)slot->def + 0x5C));

    count = 0;
    two = lbl_80563F8C;
    head = *(Seg **)((char *)*(void **)((char *)arg1 + 0x2C) + 0x1C);
    done = 0;
    one = lbl_80563F50;
    four = lbl_80563F90;
    zero = lbl_80563F48;
    cur = head;

    do {
        Seg *next = cur->next;
        int numRoots = 0;
        Vec2 pA;
        Vec2 pB;
        Vec2 ab;
        Vec2 ca;
        float roots[2];
        float dx = next->x - cur->x;
        float dy = next->y - cur->y;
        float a;
        float b;
        float c;
        float disc;
        int i;
        float temp2;

        pA.x = (cur->x + zero * dx);
        pA.y = cur->y + zero * dy;
        pB.y = cur->y + one * dy;
        pB.x = cur->x + one * dx;

        ab.x = pB.x - pA.x;
        ab.y = pB.y - pA.y;
        ca.x = pA.x - center.x;
        ca.y = pA.y - center.y;

        a = ab.x * ab.x + ab.y * ab.y;
        b = 2.0f * (ca.x * ab.x + ca.y * ab.y);
        disc = b * b - (4.0f * a) * (ca.x * ca.x + ca.y * ca.y - radiusSq);

        if (!((float)__fabs((double)a) <= s_floatEpsilon[0]) && disc > zero) {
            float sqrtDisc = (float)((double (*)(double))mslSqrt)(disc);
            numRoots = 2;
            roots[0] = (-b - sqrtDisc) / (2.0f * a);
            roots[1] = (-b + sqrtDisc) / (2.0f * a);
        }

        for (i = 0; i < numRoots; i++) {
            if (isFloatInRangeInclusive(roots[i], lbl_80563F48, lbl_80563F50) != 0) {
                float dist = cur->segOffset + cur->segLen * roots[i];
                if (count < 4) {
                    slot->vals[count++] = dist;
                    DBPrintf_80270B00(lbl_80346B00 + 0x578, slot->vals[count - 1]);
                } else {
                    DBPrintf_80270B00(base + 0x590, dist);
                }
            }
        }

        {
            Seg *nextSeg = cur->next;
            unsigned int prevIdx = cur->index;
            cur = nextSeg;
            if (nextSeg == head || count >= 4 || nextSeg->index == 0) {
                done = 1;
            } else if (nextSeg->index < prevIdx) {
                DBPrintf_80270B00(base + 0x5B8);
                done = 1;
            }
        }
    } while (!done);

    if (count == 0) {
        float temp;
        float lo;
        float hi;
        DBPrintf_80270B00(base + 0x5EC);
        query.seg = 0;
        query.flag = 0x2710;
        query.t = lbl_80563F48;
        fn_801355C0(arg1, &center, 0, &query.seg, 0);
        temp = ((Seg *)query.seg)->segOffset + ((Seg *)query.seg)->segLen * query.t;
        lo = temp - radius;
        if (radius > temp) {
            lo += totalLen;
        }
        hi = temp + radius;
        if (radius > totalLen - temp) {
            hi -= totalLen;
        }
        slot->vals[0] = fn_80272428(arg1, &center, lo, temp, radiusSq);
        slot->vals[1] = fn_80272428(arg1, &center, temp, hi, radiusSq);
        count = 2;
    } else if (count == 1) {
        slot->vals[1] = slot->vals[0];
        count++;
    } else if (count == 3) {
        slot->vals[3] = slot->vals[2];
        count++;
    }

    if (count > 2) {
        DBPrintf_80270B00(base + 0x61C);
        { int repair_store_value = 1; slot->hasFour = repair_store_value; }
    } else {
        slot->hasFour = 0;
    }

    {
        Vec2 pt;
        Vec2 diff1;
        ((void (*)(void *, void *, float))samplePathPosition)(arg1, &pt, lbl_80563F40 * (slot->vals[0] + slot->vals[1]));
        diff1.y = pt.y - center.y;
        diff1.x = pt.x - center.x;
        if (diff1.x * diff1.x + diff1.y * diff1.y > radiusSq) {
            if (slot->hasFour != 0) {
                Vec2 diff2;
                ((void (*)(void *, void *, float))samplePathPosition)(arg1, &pt, lbl_80563F40 * (slot->vals[1] + slot->vals[2]));
                diff2.y = pt.y - center.y;
                diff2.x = pt.x - center.x;
                if (diff2.x * diff2.x + diff2.y * diff2.y > radiusSq) {
                    slot->hasFour = 0;
                } else {
                    float old = slot->vals[0];
                    memmove(&slot->vals[0], &slot->vals[1], 0xC);
                    slot->vals[3] = old;
                }
            }
            if (slot->hasFour == 0) {
                float old = slot->vals[0];
                slot->vals[0] = slot->vals[1];
                slot->vals[1] = old;
            }
        }
    }

    DBPrintf_80270B00(base + 0x634, center.x, center.y);
    debugPrintPathSample((int)(base + 0x65C), arg1, slot->vals[0]);
    debugPrintPathSample((int)(base + 0x668), arg1, slot->vals[1]);
    if (slot->hasFour != 0) {
        debugPrintPathSample((int)(base + 0x674), arg1, slot->vals[2]);
        debugPrintPathSample((int)(base + 0x684), arg1, slot->vals[3]);
    }
}
#pragma cplusplus reset
/* Returns whether a value lies within an interval, adjusting a wrapped lower/upper bound by the period. */
/* Returns whether a value lies within an interval, adjusting a wrapped lower/upper bound by the period. */ int valueInWrappedRange(float value, float lower, float upper, float period) {
    int inRange;
    if (lower == upper) return 1;
    if (lower > upper) {
        if (lower > value) lower -= period;
        else upper += period;
    }
    inRange = 0;
    if ((value >= lower) && (value <= upper)) inRange = 1;
    return inRange;
}
#pragma dont_inline reset

extern unsigned char cameraDebugFlag;
extern float cameraPeriod;
extern float lbl_80563F50;
extern float PSQUATMultiply(void *, void *);
extern int valueInWrappedRange(float, float, float, float);
#pragma cplusplus on
#pragma push
#pragma processor 750
#pragma scheduling on
/* Score the camera region held in 'regionSlot' for 'subject': reject disabled or
   wrong-group regions; with camera debug on, accept at once when the camera ray-hit
   value lies in either of the slot's period-wrapped ranges. Otherwise score by the
   distance from the region's point past its radius, 1.0 inside and 1/(1+dist) beyond.
   Writes the score to *outScore and returns nonzero when the region is accepted. */
/* Score a camera region for a subject: reject disabled/wrong-group regions; in camera-debug mode accept via ray-hit range test; otherwise score by distance past the region radius (1.0 inside, 1/(1+dist) beyond). Returns nonzero when accepted. */ extern "C" int scoreCameraRegion(void *regionSlot, void *subject, float *outScore, int group) {
    struct CameraManager {
        virtual void slot0() = 0;
        virtual void slot1() = 0;
        virtual void slot2() = 0;
        virtual void slot3() = 0;
        virtual void *getCamera() = 0;
    };
    float cameraY;
    int accepted;

    *outScore = 0.0f;
    if (*(int *)((char *)*(void **)regionSlot + 0x58) == 0) return 0;
    if (group != -1 && group != *(int *)((char *)*(void **)regionSlot + 0x5C)) return 0;
    accepted = 1;
    if (cameraDebugFlag != 0) {
        void *manager = *(void **)((char *)subject + 0x270);
        void *camera = ((CameraManager *)manager)->getCamera();
        camera = *(void **)((char *)camera + 0x2C);
        cameraY = *(float *)((char *)camera + 8);
        if (valueInWrappedRange(cameraPeriod, *(float *)((char *)regionSlot + 4), *(float *)((char *)regionSlot + 8), cameraY) != 0 ||
            (*(unsigned char *)((char *)regionSlot + 0x14) != 0 &&
             valueInWrappedRange(cameraPeriod, *(float *)((char *)regionSlot + 0xC), *(float *)((char *)regionSlot + 0x10), cameraY) != 0)) {
            *outScore = 1.0f;
            return 1;
        }
        accepted = 0;
    }
    {
        float distancePastRadius = PSQUATMultiply((char *)subject + 0x60, *(void **)regionSlot) -
                                   *(float *)((char *)*(void **)regionSlot + 0xC);
        if (distancePastRadius <= 0.0f) *outScore = 1.0f;
        else *outScore = 1.0f / (1.0f + distancePastRadius);
    }
    return accepted;
}

#pragma cplusplus on
extern "C" char lbl_8055C5BC[4];
extern "C" char lbl_8055C5C0[4];
extern "C" char lbl_8055C5C4[4];
extern "C" char lbl_8055C5C8[8];
extern "C" char lbl_8055C5D0[8];
extern "C" char lbl_8055C5D8[8];
extern "C" char lbl_8055C5E0[8];
extern "C" char lbl_8055C5E8[8];
extern "C" char lbl_8055C5F0[8];
extern "C" char lbl_8055C5F8[8];
extern "C" char lbl_8055C600[8];
extern "C" char lbl_8055C608[4];
extern "C" char lbl_8055C60C[4];
extern "C" char lbl_8055C610[4];
extern "C" char lbl_8055C614[8];
extern "C" char lbl_8055C61C[8];
extern "C" char lbl_8055C624[8];
extern "C" char lbl_8055C62C[8];
extern "C" float lbl_80563F94;
extern "C" float lbl_80563F98;
extern "C" float lbl_80563F50;
#pragma processor gekko
extern "C" int fn_80272DCC(void *arg0, Parser2 *arg1)
{
  int a;
  int b;
  int c;
  int d;
  int flags;
  register char *name = lbl_80346B00;
  Parser2 *p = arg1;
  char *o = (char *) arg0;
  if (((((p->has(lbl_8055C5BC) != 0) && (p->has(lbl_8055C5C0) != 0)) && (p->has(lbl_8055C5C4) != 0)) && ((p->has(lbl_8055C5C8) != 0) || (p->has(lbl_8055C5D0) != 0))) && (p->has(lbl_8055C5D8) != 0))
  {
    *((float *) o) = p->getFloat(lbl_8055C5BC);
    *((float *) (o + 4)) = p->getFloat(lbl_8055C5C0);
    *((float *) (o + 8)) = p->getFloat(lbl_8055C5C4);
    if (p->has(lbl_8055C5D0) != 0)
    {
      *((float *) (o + 0x18)) = p->getFloat(lbl_8055C5D0);
    }
    else
    {
      *((float *) (o + 0x18)) = 0.75f * p->getFloat(lbl_8055C5C8);
    }
    *((int *) (o + 0x58)) = cameraTypeFromName(p->getString(lbl_8055C5D8));
    *((float *) (o + 0xC)) = p->getFloatDef(lbl_8055C5E0, 0.0f);
    *((float *) (o + 0x10)) = p->getFloatDef(lbl_8055C5E8, 0.0f);
    *((float *) (o + 0x14)) = p->getFloatDef(lbl_8055C5F0, 1.0f);
    a = p->getFlag(name + 0x690, 0);
    b = p->getFlag(lbl_8055C5F8, 0);
    c = p->getFlag(lbl_8055C600, 0);
    d = p->getFlag(name + 0x69C, 0);
    (flags = (a | ((((-b) | b) >> 31) & 2)) | ((((-c) | c) >> 31) & 4)) |= (((-d) | d) >> 31) & 8;
    *((unsigned char *) (o + 0x1D)) = flags;
    switch (*((int *) (o + 0x58)))
    {
        int *temp;
      case 13:
        *((int *) (o + 0x58)) = 1;
        temp = (int *) (o + 0x58);
        *((unsigned char *) (o + 0x1D)) = ((unsigned char) flags) | 2;
        break;

      case 14:
        *temp = 2;
 do { *((unsigned char *) (o + 0x1D)) = ((unsigned char) flags) | 2; break; } while (0);

      case 15:
        *((int *) (o + 0x58)) = 3;
        *((unsigned char *) (o + 0x1D)) = ((unsigned char) flags) | 2;
        break;

      case 12:
        *((int *) (o + 0x58)) = 0; *((unsigned char *) (o + 0x1D)) = ((unsigned char) flags) | 4;
        break;

    }

    if (((p->has(lbl_8055C608) != 0) && (p->has(lbl_8055C60C) != 0)) && (p->has(lbl_8055C610) != 0))
    {
      *((unsigned char *) (o + 0x1C)) = 1;
      *((float *) (o + 0x20)) = *((volatile float *) o);
      *((float *) (o + 0x24)) = *((float *) (o + 4));
      *((float *) (o + 0x28)) = *((float *) (o + 8));
      *((float *) (o + 0x38)) = *((float *) (o + 0xC));
      *((float *) (o + 0x3C)) = *((float *) (o + 0x10));
      *((float *) (o + 0x40)) = *((float *) (o + 0x14));
      *((float *) (o + 0x50)) = *((float *) (o + 0x18));
      *((float *) (o + 0x2C)) = p->getFloatDef(lbl_8055C608, *((float *) o));
      *((float *) (o + 0x30)) = p->getFloatDef(lbl_8055C60C, 20.0f + (*((float *) (o + 4))));
      *((float *) (o + 0x34)) = p->getFloatDef(lbl_8055C610, *((float *) (o + 8)));
      if (p->has(name + 0x6A8) != 0)
      {
        *((float *) (o + 0x54)) = p->getFloat(name + 0x6A8);
      }
      else
        if (p->has(lbl_8055C614) != 0)
      {
        *((float *) (o + 0x54)) = 0.75f * p->getFloat(lbl_8055C614);
      }
      else
      {
        *((float *) (o + 0x54)) = *((float *) (o + 0x50));
      }
      *((float *) (o + 0x44)) = p->getFloatDef(lbl_8055C61C, *((float *) (o + 0x38)));
      *((float *) (o + 0x48)) = p->getFloatDef(lbl_8055C624, *((float *) (o + 0x3C)));
      *((float *) (o + 0x4C)) = p->getFloatDef(lbl_8055C62C, *((float *) (o + 0x40)));
    }
    else
    {
      *((unsigned char *) (o + 0x1C)) = 0;
    }
    return 1;
  }
  return 0;
}
#pragma cplusplus reset

#pragma pop
#pragma cplusplus reset

/* Zero the 5 RegionGroup records (0x14-byte stride) and seed their group counts/cursors, then load the camera tables from camera3.val. */ void initRegionGroupDefaults(void) {
    unsigned char *groups = gRegionGroups;
    memset(groups, 0, 0x64);
    *(int *)(groups + 0x18) = 0;
    *(int *)(groups + 0x1C) = 1;
    *(int *)(groups + 0x2C) = 1;
    *(int *)(groups + 0x30) = 1;
    *(int *)(groups + 0x40) = 2;
    *(int *)(groups + 0x44) = 3;
    *(int *)(groups + 0x54) = 5;
    *(int *)(groups + 0x58) = 3;
    loadCameraValTables();
}
extern int lbl_8055F54C;
/* The CamType the last camera update applied: updateCameraFromRegionGroup compares it with the camera
 * entry's mode and re-applies the camera setup when it differs, then stores it back.
 * Writing CAM_TYPE_COUNT (out of range of every real mode) invalidates the cache. */
#define sLastCamType lbl_8055F54C
/* refreshCameraSlotTable: reinitialize the current object (rebuilding its camera record table)
 * while preserving the field at offset 0xC. */
#define reinitCurrentObject refreshCameraSlotTable
#pragma dont_inline on
/* Refresh the camera slot table and invalidate the cached camera type so the next update re-applies the current mode. */ void resetCameraSlotState(void) {
    /* Reinitialize the current object's camera state and invalidate the cached camera
     * type, so the next update sees its mode as newly selected and re-applies it. */
    reinitCurrentObject();
    sLastCamType = CAM_TYPE_COUNT;
}
#pragma dont_inline reset
/* Empty no-op called from the sound-system shutdown shutdownSoundSystem, just after the
   keyframe list is freed; this build has no camera/event state to tear down here. */
/* No-op teardown hook called from shutdownSoundSystem just after the keyframe list is freed; empty in this build. */ void soundShutdownEmptyHook(void) {
}

/* Advance the region-group cursor for this event (if the gate is open and the event's group is valid), mark the event when the group has multiple regions, and always clear the gate. */ void advanceRegionGroupCursor(void *event) {
    /* Advance the region-group cursor for this event (if allowed) and mark
     * the object when the group has multiple regions; always clear the gate. */
    unsigned char *group;
    s32 groupIdx;
    s32 cursor;
    s32 count;
    if (*(unsigned char *)((char *)event + 0x138) != 0)
        goto clear;
    if (*(unsigned char *)&gRegionGate == 0)
        goto clear;
    groupIdx = eventTypeToRegionGroup(*(int *)((char *)event + 0x10));
    if (groupIdx == 6)
        goto clear;
    group = gRegionGroups + groupIdx * 0x14;
    cursor = *(int *)(group + 0xC) + 1;
    *(int *)(group + 0xC) = cursor;
    count = *(int *)(group + 0x8);
    if (cursor < count)
        goto check;
    *(int *)(group + 0xC) = 0;
check:
    if (*(int *)(group + 0x8) <= 1)
        goto clear;
    *(unsigned char *)((char *)event + 0x138) = 1;
clear:
    gRegionGate = 0;
}

/* Tail-call wrapper: forwards the mode and object to the camera/event update updateCameraFromRegionGroup. */
/* Tail-call thunk: camera event mode 11 forwards (mode, obj) to updateCameraFromRegionGroup. */ void updateCameraFromRegionGroupThunk(int mode, void *obj) {
    updateCameraFromRegionGroup(mode, obj);
}

#pragma dont_inline on
/* Map an event type to its region-group index (0-4 for types 11-15), or 6 if it has no region group. */
/* Map an event type to its region-group index (types 11-15 map to groups 0-4; anything else has no region group and returns 6). */ int eventTypeToRegionGroup(int eventType) {
    switch (eventType) {
    case 11: return 0;
    case 12: return 1;
    case 13: return 2;
    case 14: return 3;
    case 15: return 4;
    default: return 6;
    }
}
#pragma dont_inline reset

/* The five region groups of the event types eventTypeToRegionGroup maps 11..15 onto (the table at
 * 0x8049A258).  A group is the run of region records from `start` to `start + count` in
 * the table at 0x80346BA0; `cursor` is which of them is current.  initRegionGroupDefaults fills the
 * groups in and advanceRegionGroupCursor advances a cursor, wrapping it back to 0 at `count`. */
typedef struct RegionGroup {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 start;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 cursor;
} RegionGroup;

/* One region record of the table at 0x80346BA0 (0x28 bytes): the kind of region it is --
 * placeCameraFromRegionGroup switches on it (0, 2, 4, 5, 7 and 0x22) --, where and how big it is, and
 * two per-record flags whose meaning the readers only show through the bit masks they
 * build (getEventRegionFlags reports 0x1 when flag24 is clear and 0x4 when flag25 is). */
typedef struct RegionRecord {
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ f32 pos[3];
    /* 0x14 */ f32 dir[3];
    /* 0x20 */ f32 scale;
    /* 0x24 */ u8 flag24;
    /* 0x25 */ u8 flag25;
    /* 0x26 */ short unk26;
} RegionRecord;

#pragma push
#pragma small_data off
#pragma dont_inline on
/* A four-bit report on the region an event type is pointed at: 0x1 when that record's
 * flag24 is clear, 0x4 when its flag25 is clear, 0x2 when it is a kind-2 region and 0x8
 * when it is a kind-0 one -- or 0x8 for every type while lbl_8055F480 is set.  An event
 * type with no region group of its own (eventTypeToRegionGroup's 6, and 0, which type 11 shares)
 * answers from its kind alone: kind 0 gives 0x8, kind 1 nothing, kind 2 0x6 and anything
 * else 0x5 -- the same bits a record with both flags clear and another kind would give.
 * The repeated `eventType == 1` test is the original's; the target keeps the dead branch
 * it leaves, so the if-chain below stands in for its switch on the event type. */
int getEventRegionFlags(int eventType) {
    extern unsigned char lbl_8055F480;
    extern unsigned char lbl_80346BA0[];
    int group = eventTypeToRegionGroup(eventType);
    int flags = 0;
    RegionGroup *entry;
    RegionRecord *record;

    if (lbl_8055F480 != 0) {
        flags |= 8;
    } else if (group != 6 && group != 0) {
        entry = (RegionGroup *)(gRegionGroups + group * 0x14);
        record = (RegionRecord *)(lbl_80346BA0 + (entry->cursor + entry->start) * 0x28);
        if (record->flag24 == 0)
            flags |= 1;
        else if (record->kind == 2)
            flags |= 2;
        else if (record->kind == 0)
            flags |= 8;
        if (record->flag25 == 0)
            flags |= 4;
    } else {
        if (eventType == 1) goto done;
        if (eventType == 1) goto fallback;
        if (eventType >= 1) goto check3;
        if (eventType < 0) goto fallback;
        goto flag8;
check3:
        if (eventType >= 3) goto fallback;
        flags |= 6;
        goto done;
flag8:
        flags |= 8;
        goto done;
fallback:
        flags |= 5;
    }
done:
    return flags;
}
#pragma dont_inline reset
#pragma pop
/* When objectIndex is 0 (the primary object), store `state` into the global gate byte. */
/* When objectIndex is 0 (the primary object), store `state` into the global region-gate byte. */ void setRegionGateIfPrimary(int objectIndex, signed char state) {
    if (objectIndex == 0) {
        gRegionGate = state;
    }
}

/* Camera modes 12-15: resolves the region-group table entry for arg1 (1..4) and places the camera from
 * the region found there, switching on the region's kind: 0x22 builds a frame at the region's point
 * along its direction, above the ground, and derives the FOV from its angle; 0/2 delegate to
 * placeCameraMode0 / fn_80274268; 4/5/7 run the car chase camera toward the neighbouring region (or the
 * group's previous region when there is none); anything else logs and falls back to setupCameraForMode(4). */
void placeCameraFromRegionGroup(void *arg0, s32 arg1)
{
  extern float PSVECMag(float *);
  extern double sin(float);
  extern double cos(float);
  extern void mat33Mul(void *, float *, void *);
  extern void transformPoint(void *, float *, void *);
  extern void updateCarChaseCameraThunk();
  extern void setupCameraForMode(s32, void *);
  extern s32 eventTypeToRegionGroup(s32);
  extern void placeCameraMode0(void);
  extern void fn_80274268(void);
  extern void Abend_Log(const char *, ...);
  extern unsigned char gRegionGroups[];
  extern u8 lbl_80346BA0[];
  extern char lbl_80347310[];
  extern float lbl_80563F48;
  extern float degToRadScale;
  extern float lbl_80563F50;
  extern float lbl_80563F9C;
  u8 *table;
  u8 *state;
  s32 kind;
  table = ((u8 *) (&gRegionGroups)) + (arg1 * 0x14);
  state = lbl_80346BA0 + (((*((s32 *) (table + 4))) + (*((s32 *) (table + 0xC)))) * 0x28);
  kind = *((s32 *) state);
  switch (kind)
  {
    case 0x22:
    {
      struct Scratch
      {
        float vec[3];
        float pad;
        float matrix[9];
        float pos[3];
      } scratch;
      float mag;
      float nx;
      float ny;
      float nz;
      float sine;
      float oneMinusCos;
      float t0;
      float t1;
      float t2;
      register float t3;
      float t4;
      float t5;
      float cosine;
      float scale = 0.0174532925f;
      *((s32 *) (((u8 *) arg0) + 88)) = *((s32 *) (((u8 *) arg0) + 192));
      *((s32 *) (((u8 *) arg0) + 92)) = *((s32 *) (((u8 *) arg0) + 196));
      *((s32 *) (((u8 *) arg0) + 96)) = *((s32 *) (((u8 *) arg0) + 200));
      *((s32 *) (((u8 *) arg0) + 100)) = *((s32 *) (((u8 *) arg0) + 204));
      *((s32 *) (((u8 *) arg0) + 104)) = *((s32 *) (((u8 *) arg0) + 208));
      *((s32 *) (((u8 *) arg0) + 108)) = *((s32 *) (((u8 *) arg0) + 212));
      *((s32 *) (((u8 *) arg0) + 112)) = *((s32 *) (((u8 *) arg0) + 216));
      *((s32 *) (((u8 *) arg0) + 116)) = *((s32 *) (((u8 *) arg0) + 220));
      *((s32 *) (((u8 *) arg0) + 120)) = *((s32 *) (((u8 *) arg0) + 224));
      *((s32 *) (((u8 *) arg0) + 124)) = *((s32 *) (((u8 *) arg0) + 228));
      *((s32 *) (((u8 *) arg0) + 128)) = *((s32 *) (((u8 *) arg0) + 232));
      *((s32 *) (((u8 *) arg0) + 132)) = *((s32 *) (((u8 *) arg0) + 236));
      scratch.pos[0] = *((float *) (state + 8));
      scratch.pos[1] = *((float *) (state + 0xC));
      scratch.pos[2] = *((float *) (state + 0x10));
      scratch.vec[0] = (*((float *) (state + 0x14))) * scale;
      scratch.vec[1] = (*((float *) (state + 0x18))) * scale;
      scratch.vec[2] = (*((float *) (state + 0x1C))) * scale;
      nz = PSVECMag(scratch.vec);
      if (nz > lbl_80563F9C)
      {
        t0 = lbl_80563F50 / nz;
        nx = t0 * scratch.vec[0];
        ny = t0 * scratch.vec[1];
        mag = t0 * scratch.vec[2];
        sine = (float) sin(nz);
        cosine = (float) cos(nz);
        oneMinusCos = lbl_80563F50 - cosine;
        t1 = sine * mag;
        t2 = oneMinusCos * nx;
        t3 = ny * t2;
        scratch.matrix[0] = cosine + (oneMinusCos * (nx * nx));
        t4 = mag * t2;
        t5 = sine * ny;
        t0 = mag * (oneMinusCos * ny);
        scratch.matrix[1] = t3 + t1;
        ;
        scratch.matrix[3] = t3 - t1;
        scratch.matrix[2] = t4 - t5;
        scratch.matrix[4] = cosine + (oneMinusCos * (ny * ny));
        scratch.matrix[5] = (mag * (oneMinusCos * ny)) + (sine * nx);
        scratch.matrix[6] = t4 + t5;
        scratch.matrix[8] = cosine + (oneMinusCos * (mag * mag));
        scratch.matrix[7] = t0 - (sine * nx);
      }
      else
      {
        scratch.matrix[0] = lbl_80563F50;
        scratch.matrix[1] = lbl_80563F48;
        scratch.matrix[2] = lbl_80563F48;
        scratch.matrix[3] = lbl_80563F48;
        scratch.matrix[4] = lbl_80563F50;
        scratch.matrix[5] = lbl_80563F48;
        scratch.matrix[6] = lbl_80563F48;
        scratch.matrix[7] = lbl_80563F48;
        scratch.matrix[8] = lbl_80563F50;
      }
      transformPoint(((u8 *) arg0) + 0x7C, scratch.pos, ((u8 *) arg0) + 0xC0);
      mat33Mul(((u8 *) arg0) + 0x58, scratch.matrix, ((u8 *) arg0) + 0xC0);
      *((float *) (((u8 *) arg0) + 0xBC)) = (*((float *) (state + 0x20))) * degToRadScale;
      return;
    }

    case 0:
      placeCameraMode0();
      return;

    case 2:
      fn_80274268();
      return;

    case 4:

    case 5:

    case 7:
    {
      s32 other = eventTypeToRegionGroup(*((s32 *) (((u8 *) arg0) + 4)));
      if (((other != 6) && (other != 0)) && (other != arg1))
      {
        u8 *otherTable = ((u8 *) (&gRegionGroups)) + (other * 0x14);
        u8 *otherState = lbl_80346BA0 + (((*((s32 *) (otherTable + 4))) + (*((s32 *) (otherTable + 0xC)))) * 0x28);
        updateCarChaseCameraThunk(*((s32 *) state), *((s32 *) otherState), arg0, *((s32 *) (otherTable + 4)));
      }
      else
      {
        s32 wrap = *((s32 *) (table + 8));
        s32 start2 = *((s32 *) (table + 4));
        s32 count2 = *((s32 *) (table + 0xC));
        s32 index = start2 + (((wrap + count2) - 1) % wrap);
        u8 *prevState = lbl_80346BA0 + (index * 0x28);
        updateCarChaseCameraThunk(*((s32 *) state), *((s32 *) prevState), arg0, start2, wrap);
      }
      return;
    }

    default:
      Abend_Log(lbl_80347310, kind);
      setupCameraForMode(4, arg0);
      return;

  }

}
extern int fn_80128668(void);
/* Deleting-destructor helper: free the object with the mode-3 ring allocator when deleteFlag is set, then return it. */ int safeDeleteObject16(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma push
#pragma small_data off
extern char cameraSlotTable[];
#pragma pop
#pragma push
#pragma small_data off
extern unsigned char gRegionGroups[];
#pragma pop
extern int cameraSlotCount;
extern f32 floatZeroConst;
extern int stricmp(const char *, const char *);
extern char *camTypeNames[];
extern float lbl_80563F48;
extern float lbl_80563F88;
extern void *memset(void *, int, unsigned int);
typedef struct { void **v; } Obj;
typedef int (*Has)(Obj *, const char *);
typedef float (*Get)(Obj *, const char *);
typedef int (*Find)(Obj *, const char *, int);
typedef float (*Get3)(Obj *, const char *, float,float,float,float,float,float,float);
extern int lbl_8055F548;
extern int cameraRegionCount;
extern unsigned char lbl_8055F55B;

