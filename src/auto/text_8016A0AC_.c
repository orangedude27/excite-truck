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

typedef struct {
    u8 flag;
    char name[30];
    s32 handle;
    s32 id;
} Entry28;
typedef struct {
    Entry28* data;
    s32 count;
    s32 limit;
    s32 pad0c;
    Entry28* ptr10;
    s32 cap;
} Ctr804302F0;
/* Readable alias: dynamic array of model entries (flag, name, handle, model at +0x20). */
typedef Ctr804302F0 ModelEntryPool;
extern void* getTrackRootObject(void);
extern s32 constructNewArray(void*, void*, void*, s32, s32);
extern s32 operatorNewArray(s32, void*);
extern s32 isResourceRegistered(void*);
extern void boundedSprintf(void*, s32, void*, ...);
extern s32 mrModelCreateFromPath(void*, s32, s32);
extern void Abend_Log(void*, ...);
extern void buildModelEntryPool(void*);
extern void initModelEntryElement(u8*);
s32 buildCoursePathGraph();
extern char lbl_80330510[];
extern char lbl_803304F8[];
extern char lbl_80330654[];
extern char lbl_8033062C[];
extern char lbl_80330604[];
extern char sRingCreatedLogMsg[];
extern char lbl_80330540[];
extern char lbl_80330578[];
extern char lbl_803305A0[];
extern char lbl_803305D8[];
extern char sModelRecordTable[];
extern char lbl_8055A1D0[];
extern char lbl_8055A1D8[];
extern char lbl_8055A1E0[];
extern char lbl_8055A1E8[];
extern char lbl_8055A1F0[];
extern char lbl_8055A1F8[];
extern char lbl_8055A200[];
extern void initModelBEntryElement(u8*);
extern u8 *releaseModelEntryElement(u8*, s32);
extern void initModelRecordElement(u8*);
extern void *releaseModelRecordElement(void*, s32);
extern char lbl_804302E0[];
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
typedef struct { f32 f[9]; s32 w[3]; } Blk8016A438;
typedef struct { f32 f[9]; } Mat9_8016A438;
typedef struct { s32 w[3]; } Vec3_8016A438;
extern f32 getGameTimeSeconds(void);
extern void DrawList_setAlpha(f32);
extern void DrawList_resetAlpha(void);
extern void MRModel_SubmitInstanceAt(s32, f32*, s32, s32);
extern f32 lbl_80561960;
extern f32 lbl_80561970;
extern f32 lbl_80561974;
extern f32 lbl_80561978;
extern f32 lbl_8056197C;

/* Empty stub. */
/* Empty element constructor for the 8 gObjectPrevPositions entries (each 0x10 bytes: frame plus last x/y/z); initSpinMatrixTables runs it over the table via __construct_array, and it has nothing to initialize in this build. */ void noopPrevPositionElementInit(void) {
}

/* Once the scene's objects exist, register their names (buildModelEntryPool) and
   rebuild the course/path graph (buildCoursePathGraph). The forwarded argument is an
   unused callback context; both callees ignore it. */
/* Once the scene's objects exist, register their models (buildModelEntryPool) and rebuild the course/path graph (buildCoursePathGraph); the forwarded argument is unused. */ void registerSceneObjects(void* unused) {
    buildModelEntryPool(unused);
    buildCoursePathGraph();
}

extern void freeArrayWithCallback(void*, void *(*)(void*, s32));
extern void* releaseModelRecordElement(void*, s32);
extern char sModelRecordTable[];
extern ModelEntryPool gModelEntryPool;
extern f32 sFloatMinusOne;
extern f32 lbl_8056195C;
extern f32 sCurrentGameTime;
#pragma small_data off
#pragma scheduling invalid_target
/* Clears active flags in both object/record tables and resets each record's per-entry state and timer values. */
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
/* Enable the named object class: mark its table entry active and enable/reset
   every record it owns. Returns 1 if the name was found, 0 otherwise. */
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
    /* Deactivate the named object group: clear its active flag and reset each active instance's timer. */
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
extern f32 lbl_80561960;
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
/* Activate nearby unvisited records for the player object and return how many were activated. */ s32 activateNearbyRecords(void)
{
  /* Activate nearby entries in sModelRecordTable for the current player object:
     mark each unvisited active entry within radius as visited, record the time,
     and return how many were activated this call. */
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
    radiusBonus = lbl_80561960;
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
void fn_8016A438(void)
{
  Blk8016A438 blk;
  register s32 j;
  register char *ent;
  register char *rec;
  register s32 offset;
  register s32 index;
  f32 c70 = lbl_80561970;
  f32 c60 = lbl_80561960;
  f32 c74 = lbl_80561974;
  f32 t;
  f32 scale;
  f32 c7c = lbl_8056197C;
  f32 now;
  index = 0;
  offset = 0;
  while (index < sModelEntryTable.unk_0x4)
  {
    ent = sModelEntryTable.unk_0x0 + offset;
    j = *((s32 *) (ent + 0x24));
    while ((j--) > 0)
    {
      rec = (*((char **) sModelRecordTable)) + (((*((s32 *) (ent + 0x20))) + j) * 0x48);
      if ((*((u8 *) rec)) == 0)
      {
        continue;
      }
      now = getGameTimeSeconds();
      t = ((now - (*((f32 *) (rec + 0x44)))) - c70) / c74;
      if (c60 < t)
      {
        t = c60;
      }
      t = (t > c70) ? (t) : (c70);
      scale = c70 + (t * c60);
      scale = ((*((u8 *) (rec + 0x3C))) != 0) ? (scale) : (c60 - scale);
      if (scale > 0.01f)
      {
        DrawList_setAlpha((float) scale);
        *((Mat9_8016A438 *) blk.f) = *((Mat9_8016A438 *) (rec + 0xC));
        *((Vec3_8016A438 *) blk.w) = *((Vec3_8016A438 *) (rec + 0x30));
        blk.f[0] *= scale;
        blk.f[1] *= scale;
        blk.f[2] *= scale;
        blk.f[3] *= scale;
        blk.f[4] *= scale;
        blk.f[5] *= scale;
        blk.f[6] *= scale;
        blk.f[7] *= scale;
        blk.f[8] *= scale;
        if ((*((u8 *) (rec + 0x3D))) != 0)
        {
          MRModel_SubmitInstanceAt(*((s32 *) ((*((char **) (rec + 8))) + 0x20)), blk.f, -1, 4);
          if (((now - (*((f32 *) (rec + 0x40)))) > c7c) && ((*((u8 *) (rec + 0x3C))) != 0))
          {
            *((u8 *) (rec + 0x3C)) = 0;
            *((f32 *) (rec + 0x44)) = sCurrentGameTime;
          }
        }
        else
        {
          MRModel_SubmitInstanceAt(*((s32 *) ((*((char **) (rec + 8))) + 0x20)), blk.f, -1, 2);
        }
        DrawList_resetAlpha();
      }
    }

    offset += 0x2c;
    index++;
  }

}
#pragma pop

void destroyModelEntryPool(s32 arg0);

/* Shut down the model subsystem: clear the two manager pools (destroyModelManagers),
   then release the model-entry pool (destroyModelEntryPool). */
void shutdownModelSubsystem(void* unused) {
    destroyModelEntryPool(destroyModelManagers(unused));
}

extern f32 lbl_80561970;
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
        result.first = lbl_80561970;
        result.second = lbl_80561970;
        return result;
    }
}

#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
/* Count the records of the named model group that the object has passed: an
 * entry counts when (record position - object position) dot the record's local
 * Z axis is below the zero threshold lbl_80561970. */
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
        planeThreshold = lbl_80561970;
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
/* Count how many named entries in the sModelEntryTable table match the given name (case-insensitive). */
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
    s32 removedSlot;
    void* scoreModeObj;
    Entry28* entry;
    volatile Ctr804302F0* pool;
    u8* d;
    u8* s;
    s32 poolCount;
    s32 ringIndex;
    scoreModeObj = *(void**)((char*)getTrackRootObject() + 0x20);
    gRadiusScoreMode = ((ObjVt*)scoreModeObj)->f(&sRadiusScoreModeKey, 0);
    if (gModelEntryPool.ptr10 != 0) {
        freeArrayWithCallback(gModelEntryPool.ptr10, destroyModelInstanceElement);
        gModelEntryPool.ptr10 = 0;
        gModelEntryPool.cap = 0;
        gModelEntryPool.data = 0;
        gModelEntryPool.count = 0;
        gModelEntryPool.limit = 0;
    }
    gModelEntryPool.cap = 5;
    gModelEntryPool.ptr10 = (Entry28*)constructNewArray((void*)operatorNewArray(gModelEntryPool.cap * 0x28 + 0x10, &sMechaSimpleArrayTypeName), initModelEntryElement, destroyModelInstanceElement, 0x28, gModelEntryPool.cap);
    gModelEntryPool.data = gModelEntryPool.ptr10;
    gModelEntryPool.limit = gModelEntryPool.cap;
    gModelEntryPool.count = 0;
    ringIndex = 1;
    while (gModelEntryPool.count + 1 <= gModelEntryPool.limit && ringIndex < 0x64) {
        entry = &gModelEntryPool.data[((volatile Ctr804302F0 *)&gModelEntryPool)->count++];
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
            removedSlot = pool->count - 1;
            if (removedSlot >= 0) {
                poolCount = pool->count;
                if (removedSlot < poolCount) {
                    if (removedSlot != poolCount - 1) {
                        u8* dst = (u8*)gModelEntryPool.data + removedSlot * 0x28;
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
/* Per-element constructor callback for the model entry pool's constructNewArray: clears a new 0x28-byte Entry28's live flag byte at +0. */
void initModelEntryElement(u8 *entry) {
    *entry = 0;
}

/* Destroy/cleanup helper: if the object is live, release its owned resource at +0x20 and mark it dead, then optionally free the object. */
/* Destroy a model-instance pool element: release its owned MRModel at +0x20 if live, clear the live flag, and free the element when deleteFlag > 0. */ /* Destroy a model instance element: release its owned MRModel (+0x20) and clear its live flag if live; if shouldDelete > 0, free the element to memory ring 3 (fn_80128668). Returns self. */ void* destroyModelInstanceElement(void* element, s32 deleteFlag) {
    if (element != 0) {
        if (*(u8*)element != 0) {
            MRModel_ReleaseModel(*(void**)((u8*)element + 0x20));
            *(u8*)element = 0;
        }
        if (deleteFlag > 0) fn_80128668(element);
    }
    return element;
}

#pragma push
#pragma use_lmw_stmw off
s32 buildCoursePathGraph(s32 unused) {
    typedef struct AEntry { u8 flag; u8 pad1[3]; void *ptr4; void *ptr8; float data[11]; u8 b3c; u8 b3d; u8 pad3e[2]; float f40; float f44; } AEntry;
    typedef struct BEntry { u8 flag; char name[31]; s32 first; s32 count; u8 last; } BEntry;
    Ctr804302F0 *aMgr;
    void *sub;
    register BEntry *bEnt;
    void *cfg;
    AEntry *p2;
    AEntry *aEnt;
    void *iter;
    s32 k2;
    void *obj;
    Ctr804302F0 *bMgr;
    void *item;
    int j;
    s32 i;
    float floats[12];
    float v2[3];
    float v1[3];
    register float base;
    float limit;
    aMgr = (Ctr804302F0 *)(lbl_804302E0 + 0x38);
    bMgr = (Ctr804302F0 *)(lbl_804302E0 + 0x60);
    if (aMgr->ptr10 != 0) {
        freeArrayWithCallback(aMgr->ptr10, releaseModelRecordElement);
        aMgr->ptr10 = 0;
        aMgr->cap = 0;
        aMgr->data = 0;
        aMgr->count = 0;
        aMgr->limit = 0;
    }
    aMgr->cap = 0xb4;
    aMgr->ptr10 = (void*)constructNewArray((void*)operatorNewArray(aMgr->cap * 0x48 + 0x10, &lbl_80330510), initModelRecordElement, releaseModelRecordElement, 0x48, aMgr->cap);
    aMgr->data = aMgr->ptr10;
    aMgr->limit = aMgr->cap;
    aMgr->count = 0;
    if (bMgr->ptr10 != 0) {
        bMgr->cap = 0;
        freeArrayWithCallback(bMgr->ptr10, (void*(*)(void*,s32))releaseModelEntryElement);
        bMgr->ptr10 = 0;
        bMgr->count = 0;
        bMgr->data = 0;
        bMgr->limit = 0;
    }
    bMgr->cap = 0x24;
    bMgr->ptr10 = (void*)constructNewArray((void*)operatorNewArray(bMgr->cap * 0x2c + 0x10, &lbl_803304F8), initModelBEntryElement, (void*)releaseModelEntryElement, 0x2c, bMgr->cap);
    bMgr->data = bMgr->ptr10;
    bMgr->limit = bMgr->cap;
    bMgr->count = 0;
    obj = *(void **)((char *)getTrackRootObject() + 0x20);
    cfg = getDifficultySettingString((char*)sRadiusScoreModeKey + 0x14);
    if (((s32 (*)(void*, void*, s32))(*(void ***)obj)[3])(obj, cfg, 0) != 0) {
        ((void *(*)(void*, void*))(*(void ***)obj)[5])(obj, cfg);
        iter = getQuietValueFile();
        if (iter) {
            limit = lbl_80561970;
            base = lbl_8056195C;
            for (i = 0; ; i++) {
                item = ((void *(*)(void*, s32))(*(void ***)iter)[2])(iter, i);
                if (!item) break;
                ((void (*)(void*))(*(void ***)item)[2])(item);
                if (strcmp((char *)((void *(*)(void*))(*(void ***)item)[2])(item), (char*)sRadiusScoreModeKey + 0x24) == 0) {
                    bMgr->count += 1;
                    bEnt = &((BEntry *)bMgr->data)[bMgr->count];
                    bEnt->flag = 0;
                    if (((void *(*)(void*, char*))(*(void ***)item)[2])(item, lbl_8055A1E0) != 0) {
                        char *nm = ((char *(*)(void*, void*))(*(void ***)item)[5])(item, lbl_8055A1D8);
                        char *dst = bEnt->name;
                        unsigned k = 0x1e;
                        loop_goto_1:
                        if (k-- > 0)
                        {
                            char c = *nm++;
                            *dst++ = c;
                            if (c == 0) goto loop_goto_end_1;
                            goto loop_goto_1;
                        }
                        loop_goto_end_1:;
                        dst[-1] = 0;
                        bEnt->first = aMgr->count;
                        bEnt->count = 0;
                        for (j = 0; ; j++) {
                            sub = ((void *(*)(void*, s32))(*(void ***)iter)[24])(item, j);
                            if (sub == 0) break;
                            ((void (*)(void*))(*(void ***)sub)[2])(sub);
                            if (strcmp((char *)((void *(*)(void*))(*(void ***)sub)[2])(sub), lbl_8055A1D0) == 0) {
                                aEnt = &((AEntry *)aMgr->data)[aMgr->count];
                                aMgr->count++;
                                aEnt->flag = 0;
                                if (((s32 (*)(void*, void*, s32, void*))(*(void ***)sub)[3])(sub, lbl_8055A200, aMgr->count, aMgr->data) != 0) {
                                    if (((s32 (*)(void*, void*, s32, void*))(*(void ***)sub)[3])(sub, lbl_8055A1F8, aMgr->count, aMgr->data) == 0) {
                                        Abend_Log(&lbl_8033062C);
                                    } else {
                                        aEnt->ptr4 = ((void *(*)(void*, void*))(*(void ***)sub)[7])(sub, lbl_8055A1F0);
                                        ((void (*)(void*, void*, void*))(*(void ***)sub)[17])(floats, sub, lbl_8055A1E8);
                                        aEnt->data[0] = floats[0];
                                        aEnt->data[1] = floats[1];
                                        aEnt->data[2] = floats[2];
                                        aEnt->data[3] = floats[3];
                                        aEnt->data[5] = floats[5];
                                        aEnt->data[4] = floats[4];
                                        aEnt->data[6] = floats[6];
                                        aEnt->data[8] = floats[8];
                                        aEnt->data[7] = floats[7];
                                        aEnt->data[9] = floats[9];
                                        aEnt->data[10] = floats[10];
                                        {
                                            register s32 found = -1;
                                            s32 ctr = ((Ctr804302F0 *)(lbl_804302E0 + 0x10))->count;
                                            for (p2 = (AEntry *)((Ctr804302F0 *)(lbl_804302E0 + 0x10))->data; ctr > 0; p2++, ctr--) {
                                                if (p2->ptr4 == aEnt->ptr4) { found = (s32)(p2 - (AEntry *)((Ctr804302F0 *)(lbl_804302E0 + 0x10))->data); break; }
                                            }
                                            if (0 <= found) {
                                                aEnt->ptr8 = &((AEntry *)((Ctr804302F0 *)(lbl_804302E0 + 0x10))->data)[found];
                                                aEnt->b3c = 0;
                                                aEnt->f44 = base;
                                                aEnt->flag = 1;
                                            } else {
                                                Abend_Log(&lbl_80330654, aEnt->ptr4);
                                            }
                                        }
                                    }
                                } else {
                                    Abend_Log(&lbl_80330604);
                                }
                                if (aEnt->flag != 0) {
                                    bEnt->count++;
                                } else {
                                    if (aMgr->count > 0) {
                                        aMgr->count--;
                                    }
                                }
                            }
                        }
                        if (bEnt->count > 2) {
                            AEntry *firstEnt = &((AEntry *)aMgr->data)[bEnt->first];
                            AEntry *secondEnt = &((AEntry *)aMgr->data)[bEnt->first + 1];
                            v1[0] = secondEnt->data[9] - firstEnt->data[9];
                            v1[1] = secondEnt->data[10] - firstEnt->data[10];
                            v1[2] = secondEnt->data[11] - firstEnt->data[11];
                            for (k2 = bEnt->first + 2; k2 < bEnt->first + bEnt->count; k2++) {
                                AEntry *cur = &((AEntry *)aMgr->data)[k2];
                                register AEntry *prev = &((AEntry *)aMgr->data)[k2 - 1];
                                v2[0] = cur->data[9] - prev->data[9];
                                v2[1] = cur->data[10] - prev->data[10];
                                v2[2] = cur->data[11] - prev->data[11];
                                if (((f32(*)(f32*, f32*))PSVECDotProduct)(v2, v1) < limit) {
                                    Abend_Log(&lbl_803305A0);
                                    Abend_Log(&lbl_80330578, bEnt->name + 1);
                                    Abend_Log(&lbl_80330540);
                                }
                            }
                        }
                        bEnt->last = 0;
                        bEnt->flag = 1;
                    } else {
                        Abend_Log(&lbl_803305D8);
                    }
                    if (bEnt->flag == 0 && bMgr->count > 0) {
                        bMgr->count--;
                    }
                }
            }
            releaseValueFile(iter);
            goto __shared_return_0;
        }
        Abend_Log(&sRadiusScoreModeKey[0x30], ((void *(*)(void*, void*))(*(void ***)obj)[5])(obj, &sRadiusScoreModeKey[0x58]));
        goto __shared_return_0;
    }
    Abend_Log(&sRadiusScoreModeKey[0x64]);
    __shared_return_0:
    return 0;
}
#pragma pop
/* Pool-element initializer: clear a newly allocated element's first
 * (in-use/state) byte, matching the clear done by the pool's release callback. */
/* Constructs a newly allocated B-manager entry: clears its in-use flag byte, matching releaseModelEntryElement. */ void initModelBEntryElement(u8* element) { *element = 0; }

/* RealName: unknown (pool element dtor/init helper; clears first byte and optionally frees when flag > 0) */
/* Clear a model-entry element's first byte and, when shouldFree > 0, release its ring-allocated storage. */ u8 *releaseModelEntryElement(u8 *ptr, s32 shouldFree) {
    /* Clear the object and, when requested, release its storage. */
    if (ptr) {
        *ptr = 0;
        if (shouldFree > 0) fn_80128668(ptr);
    }
    return ptr;
}

/* Pool-element initializer for the A manager: clear a newly allocated element's
 * first (in-use/state) byte, matching the clear in the release callback releaseModelRecordElement. */
/* Pool-element init callback: clear a new model record's first (in-use/state) byte, pairing with releaseModelRecordElement. */ void initModelRecordElement(u8* element) { *element = 0; }

/* Reset the object's byte flag and optionally free it. */
/* Scalar deleting destructor for a model-record element: clears the element's first byte flag and, when the delete flag is set, frees the element's memory (via the C++ operator delete helper). */ void *releaseModelRecordElement(void *object, s32 deleteFlag) {
    if (object) {
        *(u8 *)object = 0;
        if (deleteFlag > 0)
            fn_80128668(object);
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
    if (gModelEntryPool.ptr10 != 0) {
        freeArrayWithCallback(gModelEntryPool.ptr10, destroyModelInstanceElement);
        gModelEntryPool.ptr10 = 0;
        gModelEntryPool.cap = 0;
        gModelEntryPool.data = 0;
        gModelEntryPool.count = 0;
        gModelEntryPool.limit = 0;
    }
}
#pragma scheduling on
