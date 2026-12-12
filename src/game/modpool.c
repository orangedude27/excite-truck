// modpool — model pool ("modpool: oldest_model is NULL", loadpool).
// Recovered TU window 0x802CE3A4..0x802CE858+thunk (see docs/attribution_analysis.md).
// Static-init thunk fn_802CE858 (+ .ctors slot 0x802ED5B8) remains in
// auto/text_802CE858_.c pending a promotion pass.
int fn_80128668(void *);
int freeNewArrayBlock(int);
int loadPoolDestroy(int, int);
char *strcpy(char *, const char *);
void mrModelUnregisterTextures(int);
void fn_802C703C(int);
extern void *operatorNew(int, void *);
extern void *operatorNewArray(int, void *);
extern void *loadPoolCreate(void *, int, int);
extern void *constructNewArray(void *, int, int, int);
extern char gLoadPoolAllocName[]; /* "loadpool" - allocation name for the load pool */
extern char gModelPoolAllocName[]; /* "modelpool" - allocation name for model storage */
extern void modPoolInitSlot(void *);
__declspec(section ".sdata") extern char gModPoolAllocName[]; /* "modpool" - allocation name for the manager */

/* Model-pool manager ("modpool"), 0x14 bytes. */
struct ModelPoolManager {
    void *slots;         /* 0x00: table of slotCount 0x40-byte model slots */
    void *loadPool;      /* 0x04: load pool used for async model loads */
    int slotCount;       /* 0x08: number of allocated slots */
    int maxActive;       /* 0x0C: active-capacity limit used when evicting;
                          *     also the entry count of the load pool */
    int requestCounter;  /* 0x10: request stamp for oldest-first eviction */
};
/* Allocates and initializes the model-pool manager: a 0x14-byte control block,
 * a load pool of maxActive entries of loadStride bytes each, and slot storage
 * for slotCount 0x40-byte slots initialized by modPoolInitSlot.
 * Returns NULL if the manager allocation fails. */
void *modPoolCreate(int slotCount, int maxActive, int loadStride) {
    int count;
    void *manager;
    void *loadPool;
    void *slotStorage;

    manager = operatorNew(0x14, gModPoolAllocName);
    if (manager != 0) {
        *(int *)((char *)manager + 8) = slotCount;
        *(int *)((char *)manager + 0xC) = maxActive;
        loadPool = operatorNew(0x10, gLoadPoolAllocName);
        if (loadPool != 0) loadPool = ((void *(*)(void *, int, int))loadPoolCreate)(loadPool, *(int *)((char *)manager + 0xC), loadStride);
        *(void **)((char *)manager + 4) = loadPool;
        count = *(int *)((char *)manager + 8);
        slotStorage = operatorNewArray((count << 6) + 0x10, gModelPoolAllocName);
        *(void **)manager = ((void *(*)(void *, void *, int, int, int))constructNewArray)(slotStorage, modPoolInitSlot, 0, 0x40, count);
        *(int *)((char *)manager + 0x10) = 0;
    }
    return manager;
}

/* Reset one 0x40-byte model-pool slot: clear its in-use flag and state, drop its handles and request, and reset its timestamp. */ void modPoolInitSlot(void *modelSlot) {
    /* Initialise one 0x40-byte model-pool slot to its empty state: clear the
     * manager pointer, in-use flag and state, and reset the load/model handles
     * and timestamp to their "none" values. */
    *(int *)((char *)modelSlot + 4) = 0;
    *(unsigned char *)modelSlot = 0;
    *(int *)((char *)modelSlot + 0x38) = 0;
    *(int *)((char *)modelSlot + 0x34) = -1;
    *(int *)((char *)modelSlot + 0x30) = 0;
    *(int *)((char *)modelSlot + 0x2C) = -1;
    *(int *)((char *)modelSlot + 0x3C) = -1;
}

/* Destroy a model-pool manager: free its slot-storage block, delete the load pool, then free the manager itself. */ void modPoolDestroy(void *manager) {
    int slotStorage;
    /* Destroys a modpool object: frees its data buffer, releases its load pool, and deletes the object. */
    if (manager != 0) {
        slotStorage = *(int *)manager;
        if (slotStorage != 0) {
            freeNewArrayBlock(slotStorage - 0x10);
        }
        loadPoolDestroy(*(int *)((char *)manager + 4), 1);
        fn_80128668(manager);
    }
}

int loadPoolReleaseSlot(int, int);
void loadPoolPoll(int);
void Abend_Log(const char *, ...);
extern char lbl_8034BCF0[]; /* "modpool: oldest_model is NULL (%d)" */
#pragma push
#pragma scheduling invalid_target
#pragma optimize_for_size on
#pragma use_lmw_stmw off
/* Make room in the model pool: recycle every finished slot (state 3) whose load request has
 * completed, pick the loaded slot (state 2) carrying the oldest request stamp (+0x3C against
 * the pool's counter at +0x10), and, once the pool has no spare capacity (count at +0xC), evict
 * that slot - drop its textures and instance and mark it finished (state 3) - or log when there
 * is nothing to evict. Polls the load pool last. */
void modPoolEvictOldestModel(void *pool, int arg1) {
    void *entry;
    int oldestAge;
    int inUseCount;
    int i;
    int offset;
    void *manager = pool;
    void *victim;
    inUseCount = 0;
    victim = 0;
    oldestAge = -1;
    i = 0;
    offset = 0;
    while (i < *(int *)((char *)manager + 8)) {
        entry = (char *)*(void **)manager + offset;
        if (*(int *)((char *)entry + 0x38) == 3 &&
            loadPoolReleaseSlot(*(int *)((char *)manager + 4), *(int *)((char *)entry + 0x2C))) {
            *(int *)((char *)entry + 0x38) = 0;
            *(int *)((char *)entry + 0x2C) = -1;
        }
        if (*(int *)((char *)entry + 0x38) != 0) inUseCount++;
        if (*(int *)((char *)entry + 0x38) == 2) {
            int age = *(int *)((char *)manager + 0x10) - *(int *)((char *)entry + 0x3C);
            if (age > oldestAge || victim == 0) {
                oldestAge = age;
                victim = entry;
            }
        }
        offset += 0x40;
        i++;
    }
    if (*(int *)((char *)manager + 0xC) - inUseCount < 1) {
        if (victim != 0) {
            if (*(int *)((char *)victim + 0x38) == 2) {
                mrModelUnregisterTextures(*(int *)((char *)victim + 0x30));
                fn_802C703C(*(int *)((char *)victim + 0x34));
                *(int *)((char *)victim + 0x34) = -1;
                *(int *)((char *)victim + 0x30) = 0;
                *(int *)((char *)victim + 0x38) = 3;
            }
        } else {
            Abend_Log(lbl_8034BCF0, *(int *)((char *)manager + 0x10));
        }
    }
    loadPoolPoll(*(int *)((char *)manager + 4));
}
#pragma pop
#pragma scheduling on

#pragma push
#pragma scheduling invalid_target
void *modPoolReserveSlot(void *pool, const char *name, int value) {
    /* Reserve a free model-pool slot (not in use, state 0), bind it to the
       pool, copy in the model name and store the caller value; returns NULL
       when every slot is busy. */
    struct ModelSlot {
        unsigned char inUse;      /* 0x00 */
        unsigned char pad0[3];    /* 0x01 */
        void *manager;            /* 0x04 */
        char name[0x20];          /* 0x08 */
        int value;                /* 0x28 */
        int loadRequest;          /* 0x2C */
        int modelData;            /* 0x30 */
        int modelHandle;          /* 0x34 */
        int state;                /* 0x38 */
    };
    struct ModelPoolManager *manager = (struct ModelPoolManager *)pool;
    int slotsLeft = manager->slotCount;
    int slotOffset = 0;
    struct ModelSlot *slot;

    while (slotsLeft > 0) {
        slot = (struct ModelSlot *)((char *)manager->slots + slotOffset);
        if (slot->inUse == 0 && slot->state == 0) {
            slot->inUse = 1;
            slot->manager = manager;
            strcpy(slot->name, name);
            slot->value = value;
            goto done;
        }
        slotOffset += 0x40;
        slotsLeft--;
    }
    slot = 0;
done:
    return slot;
}
#pragma pop
/* Release a loaded model-pool slot (state 2): drop its model data and instance, reset both handles to their none values, set state 3 (finished, awaiting reclaim), and clear its in-use flag. */ void modPoolReleaseLoadedSlot(void *modelSlot) {
    /* Release a loaded modpool slot (state 2): destroy its model/handle, mark state 3, and clear the in-use flag. */
    if (*(int *)((char *)modelSlot + 0x38) == 2 && *(int *)((char *)modelSlot + 0x38) == 2) {
        mrModelUnregisterTextures(*(int *)((char *)modelSlot + 0x30));
        fn_802C703C(*(int *)((char *)modelSlot + 0x34));
        *(volatile int *)((char *)modelSlot + 0x34) = -1;
        *(volatile int *)((char *)modelSlot + 0x30) = 0;
        *(volatile int *)((char *)modelSlot + 0x38) = 3;
    }
    *(unsigned char *)modelSlot = 0;
}

/* Returns the loaded model handle from a ready model-pool slot (state 2 at +0x38),
   or -1 when the slot is not in the loaded state. */
/* Return the loaded model id stored at +0x34 when this model-pool slot is loaded (state 2 at +0x38), otherwise -1. */ int modPoolGetLoadedModelId(void *slot) {
    if (*(int *)((char *)slot + 0x38) == 2) {
        return *(int *)((char *)slot + 0x34);
    }
    return -1;
}

extern void modPoolOnLoadComplete(int, int, void *);
extern int loadPoolStartRequest(int, void *, int, int *, void *, void *, int, int);
#pragma push
#pragma scheduling invalid_target
/* Stamp a model-pool slot with the pool's request counter (+0x3C) and, when it is idle (+0x38 == 0), start an async 'MODL' load into it, saving the request id at +0x2C and marking the slot busy. */
/* Stamp a model-pool slot with the pool's request counter (+0x3C) and, when it is idle (+0x38 == 0), start an async 'MODL' load into it via modPoolOnLoadComplete, saving the request id at +0x2C and marking the slot busy. */ void modPoolRequestModelLoad(void *modelSlot) {
    void *pool = *(void **)((char *)modelSlot + 4);
    int requestId;
    int loadedSize;

    *(int *)((char *)modelSlot + 0x3C) = (*(int *)((char *)pool + 0x10))++;
    if (*(int *)((char *)modelSlot + 0x38) == 0) {
        loadedSize = 0;
        requestId = loadPoolStartRequest(
            *(int *)((char *)pool + 4),
            (char *)modelSlot + 8,
            0x4D4F444C,
            &loadedSize,
            (void *)modPoolOnLoadComplete,
            modelSlot,
            0,
            -1);
        if (requestId >= 0) {
            *(int *)((char *)modelSlot + 0x2C) = requestId;
            *(int *)((char*)modelSlot + 0x38) = 1;
        }
    }
}
#pragma pop
#pragma scheduling on
void modPoolOnLoadComplete(int arg0, int arg1, void *arg2);
/* ModPool_onLoadComplete: async MODL load callback that fixes up the model resource, registers its textures, and creates a model instance if the slot is still in use. */
/* Async MODL-load callback: if the model-pool slot is still busy, store the loaded resource, fix it up, register its textures and create a model instance (state 2); otherwise mark the slot idle with no request. */ /* Async MODL-load callback: if the model-pool slot is still busy, store the loaded resource, fix it up, register its textures and create a model instance (state 2); otherwise mark the slot idle with no request. */ void modPoolOnLoadComplete(int modelData, int loadedSize, void *modelSlot) {
#define mrModelCreateInstance fn_802C6DC4
    unsigned char *slot = (unsigned char *)modelSlot;
    if (*slot != 0) {
        *(int *)(slot + 0x30) = modelData;
        mrModelFixupResource(modelData, slot + 8);
        mrModelRegisterTextures(*(int *)(slot + 0x30));
        *(int *)(slot + 0x34) = mrModelCreateInstance(slot + 8, *(int *)(slot + 0x30), 0, 0);
        *(int *)(slot + 0x38) = 2;
    } else {
        *(int *)(slot + 0x38) = 0;
        *(int *)(slot + 0x2C) = -1;
    }
#undef mrModelCreateInstance
}

/* Return the load state of this ModPool slot (0 = unused, 1 = loading, 2 = loaded). */
int fn_802CE850(void *slot) {
    return *(int *)((char *)slot + 0x38);
}
