// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "revolution/MTX/vec.h"

extern void *getValueFile(void *);
extern void releaseValueFile(void *);
extern void *operatorNewArray(s32, const char *);
extern void *constructNewArray(void *, void (*)(void), void *, s32, s32);
extern void *modPoolCreate(s32, s32, s32);
extern s32 modPoolReserveSlot(void *, const char *, s32);
extern void Abend_Log(const char *, ...);
extern void noopModPoolElementConstructor(void);
extern int sprintf(char *, const char *, ...);
extern char lbl_8033B9F8[];
extern char lbl_804888B8[];
extern char lbl_8055B418;
extern char lbl_8055B420;
extern float lbl_805630A4;
extern int lbl_8055B414, gModpoolNearestIndex;
extern int gModpoolEntryCount; /* number of entries in the modpool position table */
extern int gModpoolEntryTable; /* base pointer of the 16-byte modpool position table (Vec + slot id) */
extern int gModelPool;
extern int lbl_8055ECCC; /* primary model handle (-1 when unset) */
extern int lbl_8055ECD0; /* secondary model handle (-1 when unset) */
#define sPrimaryModelHandle lbl_8055ECCC
#define sSecondaryModelHandle lbl_8055ECD0
extern unsigned char sRequestedPosPending;
extern void modPoolReleaseLoadedSlot(int);
extern int modPoolDestroy(int);
extern int modPoolGetSlotState(int);
extern int freeNewArrayBlock(int);
extern void *getSceneState(void);
extern int setCachedCullMode(int);
extern void beginModelBatch(void);
extern int DrawModelInstance(int);
extern void submitModelBatch(void);
extern float lbl_805630A0;
extern unsigned char sRequestedPosition[];
extern void MRModel_ReleaseModel(int);

/* Model transform handed to MRModel_SubmitInstanceAt: a 3x3 basis stored as three column
 * Vecs, followed by the translation. */
struct ModelTransform {
    Vec basis[3];
    Vec translate;
};

/* gSelectedModelIds: the models picked out for this frame by fn_80202718 - up to
 * 0x20 model ids followed by their count (at +0x80). */
struct ModelIdList {
    s32 id[0x20];
    s32 count;
};

extern int gModPoolRadiusDefault;
extern int gModPoolRadiusSingleRacer;
extern int GetRacerCount(void);
extern int isResourceRegistered(void);
extern int mrModelCreateFromPath(int, int, int);
#pragma push
#pragma dont_inline on
/* Selects the modpool index-search radius passed as the base to computeWrappedModPoolSlotIndex:
 * the single-racer radius when there is exactly one racer, else the default. */
/* Returns the modpool index-search radius: the single-racer radius when exactly one racer is present, otherwise the default radius. */ int getModPoolSearchRadius(void) {
    int racerCount = GetRacerCount();
    if (racerCount == 1) {
        return gModPoolRadiusSingleRacer;
    }
    return gModPoolRadiusDefault;
}
#pragma pop

/* Load a model by path if the model system is available. Returns the model handle, or -1 on failure. */
/* Creates a model instance from a registered resource path, or returns -1 if the path is not registered. */ int loadModelIfRegistered(int modelPath) {
    int modelHandle = -1;
    if (isResourceRegistered() != 0) {
        modelHandle = mrModelCreateFromPath(modelPath, 0, 0);
    }
    return modelHandle;
}

#pragma push
#pragma dont_inline on
/* If the handle at *handle is valid (not -1), release it via MRModel_ReleaseModel and reset to -1. */
/* If the modpool slot *modelHandleSlot holds a loaded model, release it via MRModel_ReleaseModel and reset it to MODEL_INVALID (-1). */ void releaseModelHandle(int *modelHandleSlot) {
    int modelId = *modelHandleSlot;
    if (modelId != -1) {
        MRModel_ReleaseModel(modelId);
        *modelHandleSlot = -1;
    }
}
#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma dont_inline on
/* Return the index of the modpool entry whose stored position is closest to the given position (squared distance). */
int findNearestModPoolIndex(const Vec *position) {
    f32 distanceSquared;
    f32 bestDistanceSq;
    s32 byteOffset;
    s32 nearestIndex;
    s32 index;
    bestDistanceSq = 1e8f;
    byteOffset = 0;
    nearestIndex = 0;
    index = 0;
    goto test;
loop:
    distanceSquared = PSVECSquareDistance(position, (const Vec *)((char *)gModpoolEntryTable + byteOffset));
    if (distanceSquared < bestDistanceSq) {
        bestDistanceSq = distanceSquared;
        nearestIndex = index;
    }
    byteOffset += 0x10;
    index += 1;
test:
    if (index < gModpoolEntryCount)
        goto loop;
    return nearestIndex;
}
#pragma pop

#pragma push
#pragma dont_inline on
/* Wrapped slot index at stride*(step - radius) around centerIndex, or -1 when step is out of range. */
int computeWrappedModPoolSlotIndex(int centerIndex, int radius, int stride, int step) {
    if (step >= gModpoolEntryCount) return -1;
    if (step >= (radius * 2) + 1) return -1;
    return ((stride * (step - radius)) + ((gModpoolEntryCount * 0x64) + centerIndex)) % gModpoolEntryCount;
}

#pragma pop
/* Return a pointer to the stored requested position vector. */
void *getRequestedPosition(void) {
    return sRequestedPosition;
}

#pragma push
#pragma cplusplus on
#pragma dont_inline on
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
void fn_802023D4(void) {
    struct Manager { virtual void *get(void *); };
    struct Position { f32 x, y, z; };
    struct Interface {
        virtual void f0(); virtual void f1(); virtual void f2();
        virtual void f3(); virtual void f4(); virtual s32 getCount(void *);
        virtual void f6(); virtual void f7(); virtual void f8();
        virtual void f9(); virtual void f10();
        virtual Position getPosition(const char *);
    };
    register char *state;
    register s32 offset;
    register void *manager;
    register void *interface;
    register s32 count;
    register s32 i;
    register s32 size;
    f32 * __restrict position_defaults;
    s32 * __restrict flags;
    s32 * __restrict last_flag;
    s32 *entry;
    char name1[32];
    char name2[32];
    void *buffer;

    gModPoolRadiusSingleRacer = 7;
    state = lbl_804888B8;
    manager = getValueFile((void *)"terchunk.val");
    interface = ((Manager *)manager)->get((void *)"chunklist");
    count = ((Interface *)interface)->getCount((void *)"count");
    gModpoolEntryCount = count;
    if (count > 0) {
        size = count << 4;
        buffer = operatorNewArray(size + 0x10, "terchunk");
        gModpoolEntryTable = (s32)constructNewArray(buffer, noopModPoolElementConstructor, NULL, 0x10, gModpoolEntryCount);
        gModelPool = (s32)modPoolCreate(gModpoolEntryCount, 0x20, 0x20000);
        i = 0;
        offset = 0;
        while (i < gModpoolEntryCount) {
            entry = (s32 *)((char *)gModpoolEntryTable + offset);
            sprintf(name1, "chunk%d", i);
            const Position &position = ((Interface *)interface)->getPosition(name1);
            ((f32 *)entry)[0] = position.x;
            ((f32 *)entry)[1] = position.y;
            ((f32 *)entry)[2] = position.z;
            sprintf(name2, "trk%d.mo0", i);
            entry[3] = modPoolReserveSlot((void *)gModelPool, name2, 0);
            offset += 0x10;
            i++;
        }
    } else {
        gModpoolEntryTable = 0;
        gModelPool = 0;
    }
    releaseValueFile(manager);
    lbl_8055ECCC = loadModelIfRegistered((int)"farmodel.mod");
    if (lbl_8055ECCC != -1) Abend_Log("terchunk: has farmodel");
    lbl_8055ECD0 = loadModelIfRegistered((int)"farmodel_2.mod");
    if (lbl_8055ECD0 != -1) Abend_Log("terchunk: has two-sided farmodel");
    position_defaults = (f32 *)(state + 0xAC);
    flags = (s32 *)(state + 0x18);
    last_flag = (s32 *)(state + 0x28);
    lbl_8055B414 = -1;
    position_defaults[0] = 0.0f;
    position_defaults[1] = 0.0f;
    position_defaults[2] = 0.0f;
    sRequestedPosPending = 0;
    gModpoolNearestIndex = -1;
    flags[0] = -1;
    flags[1] = -1;
    flags[2] = -1;
    flags[3] = -1;
    last_flag[0x20] = 0;
}
#pragma pop

/* Element constructor that the array allocator constructNewArray runs over each
 * 0x10-byte modpool entry (position + slot record) fn_802023D4 allocates: the
 * entries are plain data filled in afterwards, so it does nothing. */
/* Empty per-element constructor for modpool entries: entries are plain data filled in later by fn_802023D4. */ void noopModPoolElementConstructor(void) {

}

void shutdownModPool(void) {
    extern int gModpoolEntryCount;
    extern int gModpoolEntryTable;
    extern int gModelPool;
    extern int lbl_8055ECCC;
    extern int lbl_8055ECD0;
    extern int gSelectedModelIds[];
    extern void releaseModelHandle(int *);
    extern void modPoolReleaseLoadedSlot(int);
    extern int modPoolDestroy(int);
    extern int freeNewArrayBlock(int);
    int byteOffset;
    int index;

    /* Tear down the modpool system built by fn_802023D4: release the two cached model
     * handles, release every loaded slot, destroy the pool manager, free the position
     * table and reset this frame's selected-model count. */
    releaseModelHandle(&sSecondaryModelHandle);
    releaseModelHandle(&sPrimaryModelHandle);
    index = 0;
    byteOffset = 0;
    goto test;
loop:
    modPoolReleaseLoadedSlot(*(int *)((char *)gModpoolEntryTable + byteOffset + 12));
    byteOffset += 0x10;
    index += 1;
test:
    if (index < gModpoolEntryCount)
        goto loop;
    if (gModpoolEntryCount > 0) {
        modPoolDestroy(gModelPool);
        gModelPool = 0;
        if (gModpoolEntryTable != 0)
            freeNewArrayBlock(gModpoolEntryTable - 0x10);
        gModpoolEntryTable = 0;
    }
    gModpoolEntryCount = 0;
    gSelectedModelIds[0x20] = 0; /* struct ModelIdList.count */
}

/* Draw the cached primary and secondary model handles (if set) in the cull mode selected by the current frame flags, restoring the previous mode. */ void drawCachedModels(void) {
    /* Draw the two cached model handles (if set) in the mode selected by the current frame flags, restoring the previous draw mode. */
    int savedCullMode;
    unsigned int sceneFrameFlags = *(unsigned int *)((char *)getSceneState() + 16);
    int cullMode = 2;
    if ((sceneFrameFlags >> 1) & 1) cullMode = 1;
    savedCullMode = setCachedCullMode(cullMode);
    if (sPrimaryModelHandle != -1) { beginModelBatch(); DrawModelInstance(sPrimaryModelHandle); submitModelBatch(); }
    setCachedCullMode(0);
    if (sSecondaryModelHandle != -1) { beginModelBatch(); DrawModelInstance(sSecondaryModelHandle); submitModelBatch(); }
    setCachedCullMode(savedCullMode);
}

#pragma scheduling invalid_target
void fn_80202718(int arg0) {
    extern int gSelectedModelIds[], lbl_804888D0[];
    extern unsigned char lbl_8055ECD8;
    extern void *DrawList_getCurrentMatrix(void);
    extern int getCurrentPlayerIndex(void);
    extern void getPlayerConfigLong(int);
    extern void *getCarRecord(void);
    extern void noopStub801DCEF0(void);
    extern int modPoolGetLoadedModelId(int);
    extern void MRModel_SubmitInstanceWithMask(int, int);
    int i, center, result, count, base, dir;
    int *data;
    float x, y, z;
    float *o;
    Vec local;
    gSelectedModelIds[0x20] = 0;
    if (lbl_8055ECD8) {
        int v;
        getPlayerConfigLong(-1);
        v = *(short *)(*(int *)((char *)getCarRecord() + 8) + 0x30);
        if (v >= 0) noopStub801DCEF0();
        return;
    }
    if (gModpoolEntryCount == 0) {
        drawCachedModels();
        return;
    }
    o = (float *)DrawList_getCurrentMatrix();
    center = findNearestModPoolIndex((Vec *)(o + 9));
    lbl_804888D0[getCurrentPlayerIndex()] = center;
    data = (int *)(gModpoolEntryTable + (((center + 1) % gModpoolEntryCount) * 16));
    x = ((float *)data)[0];
    y = ((float *)data)[1];
    z = ((float *)data)[2];
    x -= o[9];
    y -= o[10];
    z -= o[11];
    dir = 1;
    local.x = z * o[2] + (x * o[0] + y * o[1]);
    local.y = z * o[5] + (x * o[3] + y * o[4]);
    local.z = z * o[8] + (x * o[6] + y * o[7]);
    if (local.z < lbl_805630A4) dir = -1;
    base = getModPoolSearchRadius();
    count = lbl_8055B414;
    if (count >= 0) {
        base = 0;
        center = count;
    }
    i = 0;
    while ((result = computeWrappedModPoolSlotIndex(center, base, dir, i)) >= 0) {
        data = (int *)(gModpoolEntryTable + result * 16);
        modPoolRequestModelLoad(data[3], 0);
        result = modPoolGetLoadedModelId(data[3]);
        if (result != -1) {
            MRModel_SubmitInstanceWithMask(result, -13);
            count = gSelectedModelIds[0x20];
            if ((unsigned int)count < 0x20) {
                gSelectedModelIds[count] = result;
                gSelectedModelIds[0x20] = count + 1;
            }
        }
        i++;
    }
    drawCachedModels();
}
#pragma scheduling on
extern int gModpoolNearestIndex;
extern int fn_802023E4(void);
extern int getModPoolSearchRadius(void);
extern void *getRequestedPosition(void);
extern int findNearestModPoolIndex(const Vec *);
extern int computeWrappedModPoolSlotIndex(int, int, int, int);
extern int modPoolRequestModelLoad(int, int);
extern int modPoolEvictOldestModel(int);
#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
void refreshModPoolAroundRequestedPos(void) {
    /* When a requested position is pending, find the nearest modpool entry, preload the model slots within the search radius around it, clear the flag, then service the pool. */
    int nearestIndex, searchRadius, step, slotIndex;
    int *entry;
    Vec requestedPos;

    if (gModpoolEntryCount <= 0)
        return;
    gModpoolNearestIndex = -1;
    if (sRequestedPosPending != 0) {
        requestedPos = *(Vec *)getRequestedPosition();
        nearestIndex = findNearestModPoolIndex(&requestedPos);
        gModpoolNearestIndex = nearestIndex;
        searchRadius = getModPoolSearchRadius();
        step = 0;
        goto test;
loop:
        entry = (int *)(gModpoolEntryTable + (slotIndex << 4));
        modPoolRequestModelLoad(entry[3], 0);
        step++;
test:
        slotIndex = computeWrappedModPoolSlotIndex(nearestIndex, searchRadius, 1, step);
        if (slotIndex >= 0)
            goto loop;
    }
    sRequestedPosPending = 0;
    modPoolEvictOldestModel(gModelPool);
}
void drawModPoolWaveModels(void) {
    /* Per-frame wave draw: queue a 1 Hz sawtooth wave record (value = 1 - frac(gameTime)),
     * then draw each model picked for this frame in gSelectedModelIds with an identity
     * ModelTransform and that record (draw flag 8). */
    float transform[12]; /* struct ModelTransform: identity basis, zero translation */
    /* Wave parameters: period 1.0 s (double), peak 1.0f, floor 0.0f, z scale 50.0f. */
    extern double lbl_805630A8;
    extern float lbl_805630A4, lbl_805630B0, lbl_805630B4;
    extern int gSelectedModelIds[]; /* struct ModelIdList: ids, count at +0x80 */
    extern float getGameTimeSeconds(void);
    extern double mslFmod();
    extern int queueBoneVec3Thunk(float, float, float); /* tail call to queueBoneVec3 */
    extern void MRModel_SubmitInstanceAt(int, float *, int, int);
    float timeValue;
    int *base, *entry;
    int waveRecord, index;

    timeValue = getGameTimeSeconds();
    waveRecord = queueBoneVec3Thunk(lbl_805630B0 - (float)mslFmod(timeValue, lbl_805630A8),
                             lbl_805630A4, lbl_805630B4);
    transform[0] = lbl_805630B0;
    transform[1] = lbl_805630A4;
    transform[2] = lbl_805630A4;
    transform[3] = lbl_805630A4;
    transform[4] = lbl_805630B0;
    transform[5] = lbl_805630A4;
    transform[6] = lbl_805630A4;
    transform[7] = lbl_805630A4;
    transform[8] = lbl_805630B0;
    transform[9] = lbl_805630A4;
    transform[10] = lbl_805630A4;
    transform[11] = lbl_805630A4;
    entry = gSelectedModelIds;
    base = entry;
    index = 0;
    goto test;
loop:
    MRModel_SubmitInstanceAt(*entry, transform, waveRecord, 8);
    entry++;
    index++;
test:
    if (index < base[0x20])
        goto loop;
}

#pragma scheduling on
#pragma pop
extern unsigned char sRequestedPosPending;
extern int gModelPool, lbl_8055ECCC, lbl_8055ECD0;
extern int gSelectedModelIds[];
extern float lbl_805630A4, lbl_805630B0, lbl_805630B4;
extern double lbl_805630A8;
extern double mslFmod(double);
extern int queueBoneVec3Thunk(float, float, float);
extern void MRModel_SubmitInstanceAt(int, float *, int, int);
int modPoolGetSlotState(int);
void modPoolReleaseLoadedSlot(int);
int modPoolDestroy(int);
int freeNewArrayBlock(int);
void releaseModelHandle(int *);
void *getSceneState(void);
int setCachedCullMode(int);
void beginModelBatch(void);
int DrawModelInstance(int);
void submitModelBatch(void);
#pragma push
#pragma scheduling on
/* Sets the stored requested position from the given XYZ vector and marks it pending for the next modpool slot refresh. */
void setRequestedPos(const float *position) {
    float z, y, x;
    x = position[0];
    y = position[1];
    z = position[2];
    ((float *)sRequestedPosition)[0] = x;
    ((float *)sRequestedPosition)[1] = y;
    ((float *)sRequestedPosition)[2] = z;
    sRequestedPosPending = 1;
}
#pragma pop
int countLoadingModPoolEntries(void) {
    /* Count entries in the 16-byte table at gModpoolEntryTable (count gModpoolEntryCount) whose field at +0xC passes modPoolGetSlotState. */
    extern int gModpoolEntryCount;
    extern int gModpoolEntryTable;
    extern int modPoolGetSlotState(int);
    int entryOffset;
    int loadingCount;
    int entryIndex;

    if (gModpoolEntryCount <= 0)
        goto return_zero;
    loadingCount = 0;
    entryIndex = 0;
    entryOffset = 0;
    goto test;
loop:
    if (modPoolGetSlotState(*(int *)((char *)gModpoolEntryTable + entryOffset + 12)) == 1)
        loadingCount++;
    entryOffset += 16;
    entryIndex++;
test:
    if (entryIndex < gModpoolEntryCount)
        goto loop;
    return loadingCount;
return_zero:
    return 0;
}

