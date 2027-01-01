// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
#include <MSL/extras.h>

#pragma cplusplus on
class ObjVt {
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
    virtual s32 f(void* a, s32 b);
};
#pragma cplusplus off

extern void fn_80128668(void*);
/* C++ global operator delete: frees a new-allocated block via MemFreeRing(block, 3). */
#define freeCppObject fn_80128668
extern void MRModel_ReleaseModel(void*);
/* Model-name manager header (sModelEntryTable): name pool pointer +0x0
   (entry names start at +1), entry count +0x4, pad +0x8, owned element
   array +0x10, array capacity +0x14. */
typedef struct {
    char* unk_0x0;
    s32 unk_0x4;
    s32 unk_0x8;
    void* array;
    s32 cap;
} Unk8016A0AC;
extern Unk8016A0AC sModelEntryTable;

/* Model entry element (0x28 bytes): live flag, model name, MRModel handle, ring index. */
typedef struct {
    u8 flag;
    char name[30];
    s32 handle;
    s32 id;
} ModelEntry;
/* Dynamic array of model entries: element data, count/limit, MechaSimpleArray
 * header pointer at +0x10, capacity. */
typedef struct {
    ModelEntry* data;
    s32 count;
    s32 limit;
    s32 pad0c;
    ModelEntry* mechaHeader;
    s32 cap;
} ModelEntryArray;
#define ptr10 mechaHeader
extern void* getTrackRootObject(void);
extern s32 constructNewArray(void*, void*, void*, s32, s32);
extern s32 operatorNewArray(s32, void*);
extern s32 isResourceRegistered(void*);
extern void boundedSprintf(void*, s32, void*, ...);
extern s32 mrModelCreateFromPath(void*, s32, s32);
extern void Abend_Log(void*, ...);
extern void buildModelEntryPool(void*);
extern void initModelEntryElement(u8*);
s32 buildCoursePathGraph(void);
extern char strMechaSimpleArrayTab[];
extern char strMechaSimpleArray[];
extern char fmtRingTypeMissing[];
extern char fmtRingFrame64Missing[];
extern char fmtRingRadiusMissing[];
extern char sRingCreatedLogMsg[];
extern char strDashLine[];
extern char fmtRingsOutOfOrder[];
extern char strDashLineLong[];
extern char fmtRingSetNameMissing[];
extern char sModelRecordTable[];
extern char keyRing[];
extern char keyName1[];
extern char keyName2[];
extern char keyFrame64[];
extern char keyRadius1[];
extern char keyFrame642[];
extern char keyRadius2[];
extern void initModelBEntryElement(u8*);
extern u8 *releaseModelEntryElement(u8*, s32);
extern void initModelRecordElement(u8*);
extern void *releaseModelRecordElement(void*, s32);
extern char sModelGlobalState[];
extern float lbl_8056195C;
extern void *getTrackRootObject(void);
extern void *getDifficultySettingString(void*);
extern void *getQuietValueFile(void);
extern void releaseValueFile(void*);
extern float PSVECDotProduct(float*, float*, float);
extern void* destroyModelInstanceElement(void*, s32);
extern char sRadiusScoreModeKey[];
extern char sMechaSimpleArrayTypeName[];
extern char sRingCreatedLogMsg[];
extern char sStuntRingModelFmt[];
extern char sFreestyleRingModelFmt[];
typedef struct { f32 f[9]; s32 w[3]; } FadeDrawXform;
typedef struct { f32 f[9]; } Mat3x3;
typedef struct { s32 w[3]; } Pos3;

extern f32 getGameTimeSeconds(void);
extern void DrawList_setAlpha(f32);
extern void DrawList_resetAlpha(void);
extern void MRModel_SubmitInstanceAt(s32, f32*, s32, s32);
extern f32 gFOne;
extern f32 gFZero;
extern f32 floatQuarter;
extern f32 lbl_80561978;
extern f32 gFHalf;

/* Empty stub. */
/* Empty element constructor for the 8 gObjectPrevPositions entries (each 0x10 bytes: frame plus last x/y/z); initSpinMatrixTables runs it over the table via __construct_array, and it has nothing to initialize in this build. */ void noopPrevPositionElementInit(void) {
}

/* Once the scene's objects exist, register their models (buildModelEntryPool) and rebuild the course/path graph (buildCoursePathGraph); the forwarded argument is unused. */ void registerSceneObjects(void* unused) {
    buildModelEntryPool(unused);
    buildCoursePathGraph();
}

extern void freeArrayWithCallback(void*, void *(*)(void*, s32));
extern void* releaseModelRecordElement(void*, s32);
extern char sModelRecordTable[];
extern ModelEntryArray gModelEntryPool;
extern f32 sFloatMinusOne;
extern f32 lbl_8056195C;
extern f32 sCurrentGameTime;
#pragma small_data off
#pragma scheduling invalid_target
/* Clear every model entry's active flag and reset all model records: active/visited flags off, respawn timer -1.0f, last-seen time -100.0f. */ void deactivateAllModelEntries(void) {
    s32 entryIndex;
    for (entryIndex = 0; entryIndex < sModelEntryTable.unk_0x4; entryIndex++) {
        ((u8 *)sModelEntryTable.unk_0x0)[entryIndex * 0x2C + 0x28] = 0;
    }
    {
        register u8 *record;
        register s32 recordOffset;
        register s32 recordIndex;
        register f32 lastSeenReset;
        register f32 timerReset;
        timerReset = sFloatMinusOne;
        lastSeenReset = lbl_8056195C;
        recordIndex = 0;
        recordOffset = 0;
        goto check_record;
    next_record:
        recordIndex++;
        record = (u8 *)(*(s32 *)sModelRecordTable) + recordOffset;
        record[0x3C] = 0;
        recordOffset += 0x48;
        record[0x3D] = 0;
        *(f32 *)(record + 0x40) = timerReset;
        *(f32 *)(record + 0x44) = lastSeenReset;
    check_record:
        if (recordIndex < *(s32 *)(sModelRecordTable + 4))
            goto next_record;
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Activates the named model entry in sModelEntryTable (0x2C-byte entries, name at +1, case-insensitive): sets its active flag at +0x28 and enables/resets each 0x48-byte record it owns in sModelRecordTable (+0x3C=1, +0x3D=0, +0x40=-1.0f, +0x44=sCurrentGameTime); returns 1 if the name matched, 0 otherwise. */ s32 activateModelEntry(const char *name) {
    register s32 found;
    register f32 resetTime = sFloatMinusOne;
    s32 recordIdx;
    u8 *entry;
    u8 *record;
    s32 entryOffset;
    s32 entryIdx;
    found = 0;
    entryIdx = 0;
    entryOffset = 0;
    while (entryIdx < sModelEntryTable.unk_0x4) {
        if (stricmp(sModelEntryTable.unk_0x0 + entryOffset + 1, name) == 0) {
            entry = (u8 *)sModelEntryTable.unk_0x0 + entryOffset;
            entry[0x28] = 1;
            recordIdx = 0;
            while (recordIdx < *(s32 *)(entry + 0x24)) {
                record = (u8 *)*(s32 *)sModelRecordTable + ((*(s32 *)(entry + 0x20) + recordIdx) * 0x48);
                record[0x3d] = 0;
                *(f32 *)(record + 0x40) = resetTime;
                record[0x3c] = 1;
                *(f32 *)(record + 0x44) = sCurrentGameTime;
                recordIdx++;
            }
            found = 1;
        }
        entryOffset += 0x2c;
        entryIdx++;
    }
    return found;
}
#pragma pop
extern f32 sCurrentGameTime;
#pragma push
#pragma small_data off
/* Deactivate the named model entry: clear its active flag and deactivate/reset each record it owns (mirror of activateModelEntry). */ void deactivateModelEntry(const char *name) {
    s32 recordIdx;
    u8 *entry;
    u8 *record;
    s32 entryOffset;
    s32 entryIdx;
    entryIdx = 0;
    entryOffset = 0;
    while (entryIdx < sModelEntryTable.unk_0x4) {
        if (stricmp(sModelEntryTable.unk_0x0 + entryOffset + 1, name) == 0) {
            entry = (u8 *)sModelEntryTable.unk_0x0 + entryOffset;
            entry[0x28] = 0;
            recordIdx = 0;
            while (recordIdx < *(s32 *)(entry + 0x24)) {
                record = (u8 *)*(s32 *)sModelRecordTable + ((*(s32 *)(entry + 0x20) + recordIdx) * 0x48);
                if (record[0x3c] != 0) {
                    record[0x3c] = 0;
                    *(f32 *)(record + 0x44) = sCurrentGameTime;
                }
                recordIdx++;
            }
        }
        entryOffset += 0x2c;
        entryIdx++;
    }
}
#pragma pop
extern f32 PSVECSquareDistance(void *, void *);
extern s32 getRegisteredObject(void);
extern u8 gRadiusScoreMode;
extern f64 lbl_80561968;
extern f32 gFOne;
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
/* Activate nearby entries in sModelRecordTable for the current player object:
   mark each unvisited active entry within radius as visited, record the time,
   and return how many were activated this call. */ s32 activateNearbyRecords(void)
{
    f32 radiusBonus;
  f32 radius;
  s32 player;
  s32 activated;
  u8 *entry;
  s32 candidate;
  s32 offset;
  s32 activatedCount;
  s32 index;
  f32 *radiusBonusPtr;

  player = getRegisteredObject();
  radiusBonusPtr = &radiusBonus;
  if (player)
  {
    radiusBonus = gFOne;
    activatedCount = 0;
    index = 0;
    offset = 0;
    while (index < *(s32 *)(sModelRecordTable + 4))
    {
      activated = 0;
      candidate = 0;
      entry = (u8 *)(*(s32 *)sModelRecordTable + offset);
      if (entry[0x3c] && !entry[0x3d])
      {
        candidate = 1;
      }
      if (candidate)
      {
        radius = (f32)(*(s32 *)(entry + 4));
        if (gRadiusScoreMode)
        {
          radius += *radiusBonusPtr;
        }
        if (PSVECSquareDistance((void *)(player + 0x60), entry + 0x30) < (radius * radius))
        {
          entry[0x3d] = 1;
          activated = 1;
          *(f32 *)(entry + 0x40) = sCurrentGameTime;
        }
      }
      if (activated)
      {
        activatedCount++;
      }
      offset += 0x48;
      index++;
    }
    return activatedCount;
  }
  return 0;
}
#pragma push
#pragma processor 750
/* Fade-draws the ring records listed by the sModelEntryTable groups: for each record whose
 * +0 flag is set, compute a fade parameter t over floatQuarter (0.25 s) from the record's
 * fade clock (+0x44), clamped to [gFZero, gFOne]; scale = t while the record's fade flag
 * (+0x3C) is set, else gFOne - t.  When scale > 0.01, draw the record's model instance
 * (handle via the model group pointer at +8) at its stored matrix (+0xC) scaled by scale
 * and its stored position (+0x30), with alpha = scale: submit type 4 if the record was
 * visited (+0x3D), else type 2.  Half a second (gFHalf) after a visited record's visit
 * time (+0x40), clear its fade flag and reset its fade clock so it fades back out. */
void drawFadingRecordEntries(void)
{
  FadeDrawXform xf;
  register s32 recordIndex;
  register char *groupEntry;
  register char *record;
  register s32 groupOffset;
  register s32 groupIndex;
  f32 zero = gFZero;
  f32 one = gFOne;
  f32 quarter = floatQuarter;
  f32 fadeT;
  f32 scale;
  f32 half = gFHalf;
  f32 now;
  groupIndex = 0;
  groupOffset = 0;
  while (groupIndex < sModelEntryTable.unk_0x4)
  {
    groupEntry = sModelEntryTable.unk_0x0 + groupOffset;
    recordIndex = *((s32 *) (groupEntry + 0x24));
    while ((recordIndex--) > 0)
    {
      record = (*((char **) sModelRecordTable)) + (((*((s32 *) (groupEntry + 0x20))) + recordIndex) * 0x48);
      if ((*((u8 *) record)) == 0)
      {
        continue;
      }
      now = getGameTimeSeconds();
      fadeT = ((now - (*((f32 *) (record + 0x44)))) - zero) / quarter;
      if (one < fadeT)
      {
        fadeT = one;
      }
      fadeT = (fadeT > zero) ? (fadeT) : (zero);
      scale = zero + (fadeT * one);
      scale = ((*((u8 *) (record + 0x3C))) != 0) ? (scale) : (one - scale);
      if (scale > 0.01f)
      {
        DrawList_setAlpha((float) scale);
        *((Mat3x3 *) xf.f) = *((Mat3x3 *) (record + 0xC));
        *((Pos3 *) xf.w) = *((Pos3 *) (record + 0x30));
        xf.f[0] *= scale;
        xf.f[1] *= scale;
        xf.f[2] *= scale;
        xf.f[3] *= scale;
        xf.f[4] *= scale;
        xf.f[5] *= scale;
        xf.f[6] *= scale;
        xf.f[7] *= scale;
        xf.f[8] *= scale;
        if ((*((u8 *) (record + 0x3D))) != 0)
        {
          MRModel_SubmitInstanceAt(*((s32 *) ((*((char **) (record + 8))) + 0x20)), xf.f, -1, 4);
          if (((now - (*((f32 *) (record + 0x40)))) > half) && ((*((u8 *) (record + 0x3C))) != 0))
          {
            *((u8 *) (record + 0x3C)) = 0;
            *((f32 *) (record + 0x44)) = sCurrentGameTime;
          }
        }
        else
        {
          MRModel_SubmitInstanceAt(*((s32 *) ((*((char **) (record + 8))) + 0x20)), xf.f, -1, 2);
        }
        DrawList_resetAlpha();
      }
    }

    groupOffset += 0x2c;
    groupIndex++;
  }

}
#pragma pop

void destroyModelEntryPool(s32 arg0);

/* Shut down the model subsystem: clear the two manager pools (destroyModelManagers),
   then release the model-entry pool (destroyModelEntryPool). */
void shutdownModelSubsystem(void* unused) {
    destroyModelEntryPool(destroyModelManagers(unused));
}

extern f32 gFZero;
typedef struct { f32 first; f32 second; } FloatPair8016A6B0;
/* Find the map marker position for the ring-set marker named markerName: scan the model entry table (0x2C-byte entries, name at +1, case-insensitive) and compare the paired record's type field (+4) with ringSetType; on a match return the record's two marker floats (+0x30 first, +0x38 second), otherwise (0, 0). */
FloatPair8016A6B0 findMapMarkerPosition(const char *markerName, s32 ringSetType) {
    register s32 nameOffset;
    register s32 recordOffset;
    register s32 index;
    index = 0;
    nameOffset = 0;
    recordOffset = 0;
    while (index < sModelEntryTable.unk_0x4) {
        if (stricmp(sModelEntryTable.unk_0x0 + nameOffset + 1, markerName) == 0) {
            char *records = *(char **)sModelRecordTable;
            if (ringSetType == *(s32 *)(records + recordOffset + 4)) {
                FloatPair8016A6B0 result;
                result.second = *(f32 *)(records + index * 0x48 + 0x38);
                result.first = *(f32 *)(records + index * 0x48 + 0x30);
                return result;
            }
        }
        nameOffset += 0x2c;
        recordOffset += 0x48;
        index++;
    }
    {
        FloatPair8016A6B0 result;
        result.first = gFZero;
        result.second = gFZero;
        return result;
    }
}

#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
/* Count the records of the named model group that the object has passed: an
 * entry counts when (record position - object position) dot the record's local
 * Z axis is below the zero threshold gFZero. */
s32 countGroupEntriesPassed(const char *groupName, s32 objectIndex) {
    register void *object;
    register s32 groupNameOffset;
    register s32 recordOffset;
    register s32 passedCount;
    register s32 groupIndex;
    register const char *wantedName;
    register f32 planeThreshold;
    wantedName = groupName;
    passedCount = 0;
    object = ((void*(*)(s32))getRegisteredObject)(objectIndex);
    if (object != 0) {
        planeThreshold = gFZero;
        groupIndex = 0;
        groupNameOffset = 0;
        recordOffset = 0;
        while (groupIndex < sModelEntryTable.unk_0x4) {
            if (stricmp(sModelEntryTable.unk_0x0 + groupNameOffset + 1, wantedName) == 0) {
                char *record = *(char **)sModelRecordTable + recordOffset;
                f32 delta[3];
                delta[0] = *(f32 *)(record + 0x30) - *(f32 *)((char *)object + 0x60);
                delta[1] = *(f32 *)(record + 0x34) - *(f32 *)((char *)object + 0x64);
                delta[2] = *(f32 *)(record + 0x38) - *(f32 *)((char *)object + 0x68);
                if (((f32(*)(f32*, f32*))PSVECDotProduct)(delta, (f32 *)(record + 0x24)) < planeThreshold) {
                    passedCount++;
                }
            }
            groupNameOffset += 0x2c;
            recordOffset += 0x48;
            groupIndex++;
        }
    }
    return passedCount;
}
#pragma pop

#pragma use_lmw_stmw off
/* Count how many named entries in the sModelEntryTable table match the given name (case-insensitive). */ s32 countMatchingModelEntries(const char* name) {
    s32* entryCount;
    s32 entryOffset;
    s32 matchCount;
    s32 index;
    entryCount = &sModelEntryTable.unk_0x4;
    matchCount = 0;
    index = 0;
    entryOffset = 0;
    while (index < *entryCount) {
        if (stricmp(sModelEntryTable.unk_0x0 + entryOffset + 1, name) == 0) matchCount++;
        entryOffset += 0x2C;
        index++;
    }
    return matchCount;
}

#pragma cplusplus on
/* Rebuilds the ring model pool gModelEntryPool: frees any previous pool, allocates a
 * 5-slot MechaSimpleArray, then fills it with up to 5 live entries named
 * freestyle_ring_<n>.mod (radius score mode) or stunt_ring_<n>.mod, creating each model
 * with mrModelCreateFromPath and logging it.  Entries whose model could not be created
 * are swap-removed from the pool.  Also caches the track manager's "radius_score_mode"
 * answer in gRadiusScoreMode (read by activateNearbyRecords).  The argument is unused. */
extern "C" void buildModelEntryPool(void* unused) {
    s32 removedIndex;
    void* radiusScoreModeProvider;
    ModelEntry* entry;
    volatile ModelEntryArray* pool;
    u8* d;
    u8* s;
    s32 poolCount;
    s32 ringIndex;
    radiusScoreModeProvider = *(void**)((char*)getTrackRootObject() + 0x20);
    gRadiusScoreMode = ((ObjVt*)radiusScoreModeProvider)->f(&sRadiusScoreModeKey, 0);
    if (gModelEntryPool.mechaHeader != 0) {
        freeArrayWithCallback(gModelEntryPool.mechaHeader, destroyModelInstanceElement);
        gModelEntryPool.mechaHeader = 0;
        gModelEntryPool.cap = 0;
        gModelEntryPool.data = 0;
        gModelEntryPool.count = 0;
        gModelEntryPool.limit = 0;
    }
    gModelEntryPool.cap = 5;
    gModelEntryPool.mechaHeader = (ModelEntry*)constructNewArray((void*)operatorNewArray(gModelEntryPool.cap * 0x28 + 0x10, &sMechaSimpleArrayTypeName), initModelEntryElement, destroyModelInstanceElement, 0x28, gModelEntryPool.cap);
    gModelEntryPool.data = gModelEntryPool.mechaHeader;
    gModelEntryPool.limit = gModelEntryPool.cap;
    gModelEntryPool.count = 0;
    ringIndex = 1;
    while (gModelEntryPool.count + 1 <= gModelEntryPool.limit && ringIndex < 0x64) {
        entry = &gModelEntryPool.data[((volatile ModelEntryArray *)&gModelEntryPool)->count++];
        if (entry->flag != 0) {
            MRModel_ReleaseModel((void*)entry->handle);
            entry->flag = 0;
        }
        if (gRadiusScoreMode != 0) {
            boundedSprintf(entry->name, 0x1e, &sFreestyleRingModelFmt, ringIndex);
        } else {
            boundedSprintf(entry->name, 0x1e, &sStuntRingModelFmt, ringIndex);
        }
        if (isResourceRegistered(entry->name) != 0) {
            entry->handle = mrModelCreateFromPath(entry->name, 0, 0);
            entry->id = ringIndex;
            entry->flag = 1;
            Abend_Log(&sRingCreatedLogMsg, ringIndex, entry->name);
        }
        if (entry->flag == 0) {
            pool = &gModelEntryPool;
            removedIndex = pool->count - 1;
            if (removedIndex >= 0) {
                poolCount = pool->count;
                if (removedIndex < poolCount) {
                    if (removedIndex != poolCount - 1) {
                        u8* dst = (u8*)gModelEntryPool.data + removedIndex * 0x28;
                        u8* src = (u8*)gModelEntryPool.data + (poolCount - 1) * 0x28;
                        dst[0] = src[0];
                        {
                            struct Name30 { char v[30]; };
                            *(struct Name30 *)(dst + 1) = *(struct Name30 *)(src + 1);
                        }
                        *(s32*)(dst + 0x20) = *(s32*)(src + 0x20);
                        *(s32*)(dst + 0x24) = *(s32*)(src + 0x24);
                    }
                    pool->count = pool->count - 1;
                }
            }
        }
        ringIndex++;
    }
}
#pragma cplusplus off
/* Per-element constructor callback for the model entry pool's constructNewArray: clears a new 0x28-byte ModelEntry's live flag byte at +0. */
void initModelEntryElement(u8 *entry) {
    *entry = 0;
}

/* Destroy a model instance element: release its owned MRModel (+0x20) and clear its live flag if live; if shouldDelete > 0, free the element to memory ring 3 (fn_80128668). Returns self. */ void* destroyModelInstanceElement(void* element, s32 deleteFlag) {
    if (element != 0) {
        if (*(u8*)element != 0) {
            MRModel_ReleaseModel(*(void**)((u8*)element + 0x20));
            *(u8*)element = 0;
        }
        if (deleteFlag > 0) freeCppObject(element);
    }
    return element;
}

#pragma push
#pragma cplusplus on
extern "C" int strcmp(const char *, const char *);
struct Mat9_Path { f32 f[9]; };
struct Vec3_Path { f32 x, y, z; };
struct Xform_Path { Mat9_Path rot; Vec3_Path pos; };

struct PathAEntry {
    u8 flag;
    s32 id;
    ModelEntry *model;
    f32 xf[12];
    u8 b3c;
    u8 b3d;
    f32 f40;
    f32 f44;
};

struct PathBEntry {
    u8 flag;
    char name[30];
    s32 first;
    s32 count;
    u8 last;
};

struct PathValObj {
    virtual void v0();
    virtual void v1();
    virtual char *getName();
    virtual s32 hasKey(const char *);
    virtual void v4();
    virtual char *getString(const char *);
    virtual void v6();
    virtual s32 getInt(const char *);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual Xform_Path getXform(const char *);
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual PathValObj *getSub(s32);
};

struct PathValFile {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual PathValObj *getItem(s32);
};

template <typename T>
struct PathSimpleArray {
    T *data;
    s32 count;
    s32 limit;
    s32 pad0c;
    T *mechaHeader;
    s32 cap;

    void clear(void *(*dtor)(void *, s32)) {
        if (mechaHeader != 0) {
            freeArrayWithCallback(mechaHeader, dtor);
            mechaHeader = 0;
            cap = 0;
            data = 0;
            count = 0;
            limit = 0;
        }
    }

    void alloc(s32 n, void *typeName, void *ctor, void *dtor) {
        cap = n;
        mechaHeader = (T *)constructNewArray(
            (void *)operatorNewArray(cap * (s32)sizeof(T) + 0x10, typeName),
            ctor, dtor, (s32)sizeof(T), cap);
        data = mechaHeader;
        limit = cap;
        count = 0;
    }

    T *push() {
        return &data[count++];
    }

    void remove(s32 idx) {
        volatile s32 *cntPtr = &count;
        if (idx >= 0) {
            s32 cnt = *cntPtr;
            if (idx < cnt) {
                if (idx != cnt - 1) {
                    data[idx] = data[cnt - 1];
                }
                *cntPtr = *cntPtr - 1;
            }
        }
    }
};

struct PathModelGlobalState {
    u8 pad00[0x10];
    PathSimpleArray<ModelEntry> pool;
    u8 pad28[0x10];
    PathSimpleArray<PathAEntry> aMgr;
    u8 pad50[0x10];
    PathSimpleArray<PathBEntry> bMgr;

    s32 findModelById(s32 id) {
        for (s32 i = 0; i < pool.count; i++) {
            if (pool.data[i].id == id) {
                return i;
            }
        }
        return -1;
    }
};
#pragma pop

#pragma push
#pragma small_data on
#pragma use_lmw_stmw off
s32 buildCoursePathGraph(void) {
    typedef struct { f32 f[9]; } Mat9_Local;
    typedef struct { f32 x, y, z; } Vec3_Local;
    typedef struct { Mat9_Local rot; Vec3_Local pos; } Xform_Local;
    typedef struct AEntry {
        u8 flag;
        s32 id;
        ModelEntry *model;
        Mat9_Local rot;
        Vec3_Local pos;
        u8 b3c;
        u8 b3d;
        f32 f40;
        f32 f44;
    } AEntry;
    typedef struct BEntry {
        u8 flag;
        char name[30];
        s32 first;
        s32 count;
        u8 last;
    } BEntry;
    typedef struct {
        u8 pad00[0x10];
        ModelEntryArray pool;
        u8 pad28[0x10];
        ModelEntryArray aMgr;
        u8 pad50[0x10];
        ModelEntryArray bMgr;
    } ModelGlobalState;

    extern char keyRing[5];
    extern char keyName1[5];
    extern char keyName2[5];
    extern char keyFrame64[5];
    extern char keyRadius1[5];
    extern char keyFrame642[5];
    extern char keyRadius2[5];

    ModelGlobalState *gs = (ModelGlobalState *)sModelGlobalState;
    ModelEntryArray *aMgr;
    ModelEntryArray *bMgr;
    void *obj;
    void *cfg;
    void *iter;
    void *item;
    void *sub;
    BEntry *bEnt;
    AEntry *aEnt;
    s32 i;
    s32 j;
    s32 k2;
    f32 v2[3];
    f32 v1[3];
    f32 limit;
    f32 base;

    if (((ModelGlobalState *)sModelGlobalState)->aMgr.mechaHeader != 0) {
        freeArrayWithCallback(((ModelGlobalState *)sModelGlobalState)->aMgr.mechaHeader, releaseModelRecordElement);
        ((ModelGlobalState *)sModelGlobalState)->aMgr.mechaHeader = 0;
        ((ModelGlobalState *)sModelGlobalState)->aMgr.cap = 0;
        ((ModelGlobalState *)sModelGlobalState)->aMgr.data = 0;
        ((ModelGlobalState *)sModelGlobalState)->aMgr.count = 0;
        ((ModelGlobalState *)sModelGlobalState)->aMgr.limit = 0;
    }
    ((ModelGlobalState *)sModelGlobalState)->aMgr.cap = 0xb4;
    ((ModelGlobalState *)sModelGlobalState)->aMgr.mechaHeader = (ModelEntry *)constructNewArray(
        (void *)operatorNewArray(((ModelGlobalState *)sModelGlobalState)->aMgr.cap * 0x48 + 0x10, &strMechaSimpleArrayTab),
        initModelRecordElement, releaseModelRecordElement, 0x48, ((ModelGlobalState *)sModelGlobalState)->aMgr.cap);
    ((ModelGlobalState *)sModelGlobalState)->aMgr.data = ((ModelGlobalState *)sModelGlobalState)->aMgr.mechaHeader;
    ((ModelGlobalState *)sModelGlobalState)->aMgr.limit = ((ModelGlobalState *)sModelGlobalState)->aMgr.cap;
    ((ModelGlobalState *)sModelGlobalState)->aMgr.count = 0;
    aMgr = &gs->aMgr;

    bMgr = &gs->bMgr;
    if (bMgr->mechaHeader != 0) {
        freeArrayWithCallback(bMgr->mechaHeader, (void *(*)(void *, s32))releaseModelEntryElement);
        bMgr->mechaHeader = 0;
        bMgr->cap = 0;
        gs->bMgr.data = 0;
        bMgr->count = 0;
        bMgr->limit = 0;
    }
    bMgr->cap = 0x24;
    bMgr->mechaHeader = (ModelEntry *)constructNewArray(
        (void *)operatorNewArray(bMgr->cap * 0x2c + 0x10, &strMechaSimpleArray),
        initModelBEntryElement, (void *)releaseModelEntryElement, 0x2c, bMgr->cap);
    gs->bMgr.data = bMgr->mechaHeader;
    bMgr->limit = bMgr->cap;
    bMgr->count = 0;

    obj = *(void **)((char *)getTrackRootObject() + 0x20);
    cfg = getDifficultySettingString(sRadiusScoreModeKey + 0x14);
    if (((s32 (*)(void *, void *))(*(void ***)obj)[3])(obj, cfg) != 0) {
        iter = ((void *(*)(void *))getQuietValueFile)(((void *(*)(void *, void *))(*(void ***)obj)[5])(obj, cfg));
        if (iter != 0) {
            limit = gFZero;
            base = lbl_8056195C;
            for (j = 0; (item = ((void *(*)(void *, s32))(*(void ***)iter)[3])(iter, j)) != 0; j++) {
                if (strcmp(((char *(*)(void *))(*(void ***)item)[2])(item), sRadiusScoreModeKey + 0x24) == 0) {
                    bEnt = &((BEntry *)gs->bMgr.data)[bMgr->count++];
                    bEnt->flag = 0;
                    if (((s32 (*)(void *, void *))(*(void ***)item)[3])(item, keyName2) != 0) {
                        char *nm = ((char *(*)(void *, void *))(*(void ***)item)[5])(item, keyName1);
                        char *dst = bEnt->name;
                        s32 k = 0x1e;
                        while ((*dst++ = *nm++) != 0) {
                            if (--k <= 0) {
                                dst[-1] = 0;
                                break;
                            }
                        }
                        bEnt->first = aMgr->count;
                        bEnt->count = 0;
                        for (i = 0; (sub = ((void *(*)(void *, s32))(*(void ***)item)[24])(item, i)) != 0; i++) {
                            if (strcmp(((char *(*)(void *))(*(void ***)sub)[2])(sub), keyRing) == 0) {
                                aEnt = &((AEntry *)gs->aMgr.data)[aMgr->count++];
                                aEnt->flag = 0;
                                if (((s32 (*)(void *, void *))(*(void ***)sub)[3])(sub, keyRadius2) != 0) {
                                    if (((s32 (*)(void *, void *))(*(void ***)sub)[3])(sub, keyFrame642) != 0) {
                                        Xform_Local xf;
                                        aEnt->id = ((s32 (*)(void *, void *))(*(void ***)sub)[7])(sub, keyRadius1);
                                        ((void (*)(Xform_Local *, void *, void *))(*(void ***)sub)[17])(&xf, sub, keyFrame64);
                                        aEnt->rot = xf.rot;
                                        aEnt->pos = xf.pos;
                                        {
                                            s32 found;
                                            s32 poolCount = gs->pool.count;
                                            ModelEntry *poolData = gs->pool.data;
                                            ModelEntry *p = poolData;
                                            for (found = 0; found < poolCount; found++, p++) {
                                                if (p->id == aEnt->id) {
                                                    goto found_model;
                                                }
                                            }
                                            found = -1;
                                        found_model:
                                            if (found >= 0) {
                                                aEnt->model = &poolData[found];
                                                aEnt->b3c = 0;
                                                aEnt->f44 = base;
                                                aEnt->flag = 1;
                                            } else {
                                                Abend_Log(&fmtRingTypeMissing, aEnt->id);
                                            }
                                        }
                                    } else {
                                        Abend_Log(&fmtRingFrame64Missing);
                                    }
                                } else {
                                    Abend_Log(&fmtRingRadiusMissing);
                                }
                                if (aEnt->flag != 0) {
                                    bEnt->count++;
                                } else {
                                    volatile ModelEntryArray *va = aMgr;
                                    s32 idx = va->count - 1;
                                    if (idx >= 0) {
                                        s32 cnt = va->count;
                                        if (idx < cnt) {
                                            if (idx != cnt - 1) {
                                                AEntry *dstE = &((AEntry *)gs->aMgr.data)[idx];
                                                AEntry *srcE = &((AEntry *)gs->aMgr.data)[cnt - 1];
                                                struct Xform12 { u32 w[12]; };
                                                dstE->flag = srcE->flag;
                                                dstE->id = srcE->id;
                                                dstE->model = srcE->model;
                                                *(struct Xform12 *)&dstE->rot = *(struct Xform12 *)&srcE->rot;
                                                dstE->b3c = srcE->b3c;
                                                dstE->b3d = srcE->b3d;
                                                dstE->f40 = srcE->f40;
                                                dstE->f44 = srcE->f44;
                                            }
                                            va->count = va->count - 1;
                                        }
                                    }
                                }
                            }
                        }
                        if (bEnt->count > 2) {
                            AEntry *firstEnt = &((AEntry *)gs->aMgr.data)[bEnt->first];
                            AEntry *secondEnt = &((AEntry *)gs->aMgr.data)[bEnt->first + 1];
                            v1[0] = secondEnt->pos.x - firstEnt->pos.x;
                            v1[1] = secondEnt->pos.y - firstEnt->pos.y;
                            v1[2] = secondEnt->pos.z - firstEnt->pos.z;
                            for (k2 = bEnt->first + 2; k2 < bEnt->first + bEnt->count; k2++) {
                                AEntry *prev = &((AEntry *)gs->aMgr.data)[k2 - 1];
                                AEntry *cur = &((AEntry *)gs->aMgr.data)[k2];
                                v2[0] = cur->pos.x - prev->pos.x;
                                v2[1] = cur->pos.y - prev->pos.y;
                                v2[2] = cur->pos.z - prev->pos.z;
                                if (((f32 (*)(f32 *, f32 *))PSVECDotProduct)(v2, v1) < limit) {
                                    Abend_Log(&strDashLineLong);
                                    Abend_Log(&fmtRingsOutOfOrder, bEnt->name);
                                    Abend_Log(&strDashLine);
                                    break;
                                }
                            }
                        }
                        bEnt->last = 0;
                        bEnt->flag = 1;
                    } else {
                        Abend_Log(&fmtRingSetNameMissing);
                    }
                    if (bEnt->flag == 0) {
                        volatile ModelEntryArray *vb = bMgr;
                        s32 idx = vb->count - 1;
                        if (idx >= 0) {
                            s32 cnt = vb->count;
                            if (idx < cnt) {
                                if (idx != cnt - 1) {
                                    BEntry *dstE = &((BEntry *)gs->bMgr.data)[idx];
                                    BEntry *srcE = &((BEntry *)gs->bMgr.data)[cnt - 1];
                                    struct Name30 { char v[30]; };
                                    dstE->flag = srcE->flag;
                                    *(struct Name30 *)dstE->name = *(struct Name30 *)srcE->name;
                                    dstE->first = srcE->first;
                                    dstE->count = srcE->count;
                                    dstE->last = srcE->last;
                                }
                                vb->count = vb->count - 1;
                            }
                        }
                    }
                }
            }
            releaseValueFile(iter);
        } else {
            Abend_Log(sRadiusScoreModeKey + 0x30, ((void *(*)(void *, void *))(*(void ***)obj)[5])(obj, sRadiusScoreModeKey + 0x58));
        }
    } else {
        Abend_Log(sRadiusScoreModeKey + 0x64);
    }
}
#pragma pop
/* Constructs a newly allocated B-manager entry: clears its in-use flag byte, matching releaseModelEntryElement. */ void initModelBEntryElement(u8* element) { *element = 0; }

/* Clear a model-entry element's first byte and, when shouldFree > 0, release its ring-allocated storage. */ u8 *releaseModelEntryElement(u8 *ptr, s32 shouldFree) {
    /* Clear the object and, when requested, release its storage. */
    if (ptr) {
        *ptr = 0;
        if (shouldFree > 0) freeCppObject(ptr);
    }
    return ptr;
}

/* Pool-element init callback: clear a new model record's first (in-use/state) byte, pairing with releaseModelRecordElement. */ void initModelRecordElement(u8* element) { *element = 0; }

/* Scalar deleting destructor for a model-record element: clears the element's first byte flag and, when the delete flag is set, frees the element's memory (via the C++ operator delete helper). */ void *releaseModelRecordElement(void *object, s32 deleteFlag) {
    if (object) {
        *(u8 *)object = 0;
        if (deleteFlag > 0)
            freeCppObject(object);
    }
    return object;
}

#pragma optimize_for_size on
/* Shut down the model subsystem's two managers: destroy each one's owned array
 * through its element destructor, clear every manager field, and return 0 when
 * the record manager had no array to destroy. */
int destroyModelManagers(void) {
    if (*(void **)((char *)&sModelEntryTable + 0x10) != 0) {
        freeArrayWithCallback(*(void **)((char *)&sModelEntryTable + 0x10), (void *(*)(void *, s32))releaseModelEntryElement);
        *(s32 *)((char *)&sModelEntryTable + 0x10) = 0;
        *(s32 *)((char *)&sModelEntryTable + 0x14) = 0;
        sModelEntryTable.unk_0x0 = 0;
        *(s32 *)((char *)&sModelEntryTable + 4) = 0;
        *(s32 *)((char *)&sModelEntryTable + 8) = 0;
    }
    {
        void *recordArray = *(void **)(sModelRecordTable + 0x10);
        if (recordArray != 0) {
            freeArrayWithCallback(recordArray, releaseModelRecordElement);
            *(s32 *)(sModelRecordTable + 0x10) = 0;
            *(s32 *)(sModelRecordTable + 0x14) = 0;
            *(s32 *)sModelRecordTable = 0;
            *(s32 *)(sModelRecordTable + 4) = 0;
            *(s32 *)(sModelRecordTable + 8) = 0;
        } else {
            return (int)recordArray;
        }
    }
}
#pragma optimize_for_size reset
/* Release every active model entry in the pool and free the pool's entry array, resetting gModelEntryPool. */ void destroyModelEntryPool(s32 unused) {
    register void *entry;
    register s32 offset;
    register s32 count;
    count = 0;
    offset = 0;

    /* Release all active model entries, then destroy the model-entry pool. */
    while (count < gModelEntryPool.count) {
        entry = (void*)((u8*)gModelEntryPool.data + offset);
        if (*(u8*)entry != 0) {
            MRModel_ReleaseModel(*(void**)((u8*)entry + 0x20));
            *(u8*)entry = 0;
        }
        offset += 0x28;
        count++;
    }
    if (gModelEntryPool.mechaHeader != 0) {
        freeArrayWithCallback(gModelEntryPool.mechaHeader, destroyModelInstanceElement);
        gModelEntryPool.mechaHeader = 0;
        gModelEntryPool.cap = 0;
        gModelEntryPool.data = 0;
        gModelEntryPool.count = 0;
        gModelEntryPool.limit = 0;
    }
}
#pragma scheduling on
