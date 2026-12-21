// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void StackAlloc_applyCurrent(void);
extern unsigned char gDebugAltDrawPath;
extern int getSlotGroupCount(void *);
extern int getBillboardNodeData(int *, int);
extern int getBillboardNodeCount(void *);
extern int getTextureSlotListHead(int *);
extern int isTextureSlotEmpty(int *);
extern int getPointRecordEntry(int *, int);
extern int getObjectRecordCount(void *);
extern int getObjectRecordEntry(int *, int);
extern int getSlotGroupBase(int *, int);
extern void queueBillboardPoints(void *);
extern int getBillboardCacheEntryCount(void *);
extern void noopBillboardPassHook(void);
extern void fn_802B1758(void *);
extern int setViewRangeEnabled(int);
extern void bindTextureSlotToUnit(int, int);
extern int __AXGetStackHead_802BC30C(int);
extern void getSwlMapTextureSlot(void);
extern void DrawList_ResetAndBeginMode2();
extern void DrawList_RestoreNormalMode(void);
extern void setCpuLightMode(void);
extern void CpuLight_ResetFrameState(void);
extern void drawLitBillboardBatch(int, int, int, int, int, int);
extern void fn_802BB0FC(int, int);
extern void fn_802BB3B8(int, int);

/* fn_80128668 = project-wide C++ deallocator "freeCppObject" (MemFreeRing(obj, 3));
 * global rename is taken, so alias it locally as in other units. */
#define freeCppObject fn_80128668
extern void *gBlockPoolManager;
void destroyBlockPoolManager(void **arg0);
void releaseBufferPointer(void *);
void freeArrayWithCallback(int, void (*)(void));
void *resetAndFreeBlockObject(void *, int);
void fn_80128668(void *);
int isResourceRegistered(void);
int RegisterTextureByName(int, int);
void **getGlobalParameters(void);
extern char lbl_8034A078[];
extern char sLastGmatTrisName[], sLastWmapTrisName[];
extern int gLastGmatTrisCount, gLastWmapTrisCount;
extern void fn_8002F53C(void *, void *, void *, int, int);
extern void boundedSprintf(char *, int, char *, ...);
extern void Abend_Panic(char *, ...);
extern int getTextureSlotDiffFlag(void);
extern void *memset(void *, int, int);
__declspec(section ".sdata") extern char lbl_8055CDA8[];
__declspec(section ".sdata") extern char lbl_8055CD90[];
__declspec(section ".sdata") extern char lbl_8055CD98[];
__declspec(section ".sdata") extern char lbl_8055CDA0[];
__declspec(section ".sdata") extern char lbl_8055CDB0[];
extern char lbl_8034A1F0[];
extern char lbl_8034A210[];
extern char lbl_8034A248[];
extern char lbl_8034A258[];
extern char lbl_8034A264[];
extern float lbl_80564BC0;
extern float lbl_80564BC4;
extern float lbl_80564BC8;
extern float lbl_80564BCC;
void initMaterialRow(void *);
void callWithCallback(void (*)(void *), void *);
extern char isSoftWaterMapPresent(void);
void registerDebugCounter(void *, void *);
void initBlockPoolManager(void);
/* Register texture `name` (scene id 0) when it resolves to a registered resource; otherwise return the invalid handle -2. */ int loadTextureByName(int name) {
    /* If arg0 is non-null and isResourceRegistered() is active, load via RegisterTextureByName(arg0, 0);
       otherwise return -2. */
    int valid = 0;
    if (name != 0 && isResourceRegistered() != 0) valid = 1;
    if (valid != 0) return RegisterTextureByName(name, 0);
    return -2;
}

/* Releases a texture handle slot: if it holds a valid handle, decrements/frees
 * the texture via releaseTextureRef and resets the slot to the invalid handle (-2). */
void releaseTextureHandleSlot(int *slot) {
    int handle = *slot;
    if (handle != -2) {
        releaseTextureRef(handle);
        *slot = -2;
    }
}

#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" int isCrystalModeEnabled(void) {
    class ETConfigAccess {
    public:
        virtual void unused00();
        virtual void unused04();
        virtual void unused08();
        virtual void unused0C();
        virtual void unused10();
        virtual void unused14();
        virtual void *lookup(void *, int);
        virtual void unused24();
        virtual void unused28();
        virtual void unused2C();
        virtual int status(void *, int);
    };
    /* Ask the game's config access object for the "crystal_mode" flag (default 0). */
    return ((ETConfigAccess *)getGlobalParameters())->status(lbl_8034A078, 0);
}
#pragma scheduling on
#pragma cplusplus off
extern void *operatorNew(int, void *);
extern void *operatorNewArray(int, void *);
extern void *constructNewArray(void *, void (*)(void *), void *(*)(void *, int), int, int);
extern void initBlockRecord(void *);
extern char lbl_8034A0A8[];
extern char lbl_8034A27C[];
extern int lbl_8055CD88;
#pragma push
#pragma scheduling 603
void initBlockPoolManager(void)
{
  void *obj;
  int *fields;
  int n = 0x54;
  int i;
  int offset;
  int *entry;
  obj = operatorNew(0x14, lbl_8034A0A8);
  if (obj != 0)
  {
    fields = (int *) constructNewArray(operatorNewArray((n * 0x10) + 0x10, &lbl_8055CD88), initBlockRecord, resetAndFreeBlockObject, 0x10, n);
    ((int **) obj)[1] = fields;
    ((int *) obj)[3] = n;
    ((int *) obj)[2] = 0;
    ((int **) obj)[4] = fields;
    ((void **) obj)[0] = operatorNewArray(((int *) obj)[3] << 10, lbl_8034A27C);
    offset = 0;
    for (i = 0; i < ((int *) obj)[3]; i++)
    {
      char *base = (char *) ((void **) obj)[0];
      int *flds = (int *) ((void **) obj)[1];
      int idx = ((int *) obj)[2];
      ((int *) obj)[2] = idx + 1;
      entry = flds + (idx * 4);
      entry[2] = 0x200;
      flds[idx * 4] = (int) (base + offset);
      offset += 0x400;
      entry[1] = 0;
    }

    ((int *) obj)[2] = 0;
  }
  gBlockPoolManager = obj;
}
/* Reset the object's three 32-bit fields to 0, then free it when
 * shouldDelete > 0 (deleting-destructor style helper). */
/* Zero the 3-word object header and free the block-pool object (MemFreeRing id 3) when shouldDelete is set. */ void *resetAndFreeBlockObject(void *object, int shouldDelete) {
    if (object != 0) {
        if (object != 0) {
            ((int *)object)[0] = 0;
            ((int *)object)[1] = 0;
            ((int *)object)[2] = 0;
        }
        if (shouldDelete > 0) freeCppObject(object);
    }
    return object;
}

/* Zero the three 32-bit fields of a record; used as the element initializer
 * callback passed to constructNewArray (paired with the resetAndFreeBlockObject destructor). */
/* Zeroes the three 32-bit fields of a block record; element initializer callback for constructNewArray. */ void initBlockRecord(void *element) {
    ((int *)element)[0] = 0;
    ((int *)element)[2] = 0;
    ((int *)element)[1] = 0;
}

/* Destroy the global block-pool manager singleton, freeing all of its storage. */
/* Destroy the global block-pool manager singleton, freeing all of its storage. */ void shutdownBlockPoolManager(void) {
    destroyBlockPoolManager(&gBlockPoolManager);
}

#pragma push
#pragma opt_common_subs off
/* Destroy the block-pool manager singleton: release its block buffer and entry array, clear its bookkeeping fields, free it and null the caller's pointer. */ void destroyBlockPoolManager(void **managerPtr) {
    /* Destructor for the pool-manager singleton (gBlockPoolManager): free its data buffer
     * (field[0], via releaseBufferPointer), run __vec_delete over the entry array (field[4])
     * using element destructor resetAndFreeBlockObject, clear the bookkeeping fields [1..3],
     * delete the object itself (__delete), and null the caller's pointer. */
    void *pool = *managerPtr;
    if (pool != 0) {
        if (pool != 0) {
            releaseBufferPointer(pool);
            if ((char *)pool + 4 != 0) {
                freeArrayWithCallback(((int *)pool)[4], (void (*)(void))resetAndFreeBlockObject);
                if ((char *)pool + 4 != 0) {
                    ((int *)pool)[1] = 0;
                    ((int *)pool)[2] = 0;
                    ((int *)pool)[3] = 0;
                }
            }
            freeCppObject(pool);
        }
        *managerPtr = 0;
    }
}
#pragma pop
/* Reset the global block pool's used-count to 0, freeing all currently allocated blocks at once. */
/* Reset the global block pool's used-count to 0, freeing all currently allocated blocks at once. */ void resetBlockPoolUsedCount(void) {
    typedef struct {
        void *bufferBase;
        void *entries;
        volatile int usedCount;
        int capacity;
    } BlockPool;
    ((BlockPool *)gBlockPoolManager)->usedCount = 0;
}

#pragma scheduling invalid_target
/* Register the "last-gmat-tris" and "last-wmap-tris" debug counters, then build the block pool manager. */ void initTrisDebugAndBlockPool(void) {
    /* Register the "last-gmat-tris" and "last-wmap-tris" entries, then build the pool manager. */
    registerDebugCounter(sLastGmatTrisName, &gLastGmatTrisCount);
    registerDebugCounter(sLastWmapTrisName, &gLastWmapTrisCount);
    initBlockPoolManager();
}
#pragma scheduling on
extern void *destroyMaterialRow(void *, int);
typedef struct {
    void **items;
    int count;
    int capacity;
} MaterialEntryList;
__declspec(section ".data") extern MaterialEntryList gMaterialEntryList;
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma opt_common_subs off
void clearEntryList(void) {
    /* Clears the global pool and destroys all entries in gMaterialEntryList, releasing nested handles/rows and freeing each object. */
    extern void __array_delete(void *, void *, int, int);
    extern void releaseTextureHandleSlot(int *);
    extern void shutdownBlockPoolManager(void);
    extern void fn_80128668(void *);
    void *entry;
    int entryOffset;
    int entryIndex;
    void *table;
    int rowIndex;
    int itemIndex;
    char *row;
    int rowOffset;
    int itemOffset;

    shutdownBlockPoolManager();
    table = &gMaterialEntryList;
    entryIndex = 0;
    entryOffset = 0;
    for (; entryIndex < *(int *)((char *)table + 4); entryOffset += 4, entryIndex++) {
        entry = *(void **)(*(char **)&gMaterialEntryList + entryOffset);
        if (entry != 0) {
            for (rowIndex = 0, rowOffset = 0; rowIndex < *(int *)((char *)entry + 0x10); rowOffset += 0x80, rowIndex++) {
                row = *(char **)((char *)entry + 0xc) + rowOffset;
                releaseTextureHandleSlot((int *)(row + 0x7c));
                for (itemIndex = 0, itemOffset = 0; itemIndex < *(int *)(row + 8); itemOffset += 0x10, itemIndex++) {
                    releaseTextureHandleSlot((int *)(*(char **)(row + 4) + itemOffset));
                }
                *(int *)(row + 8) = 0;
            }
            *(int *)((char *)entry + 0x10) = 0;
            if (*(int *)((char *)entry + 8) == *(int *)((char *)entry + 4)) {
                *(int *)((char *)entry + 8) = -2;
            }
            releaseTextureHandleSlot((int *)((char *)entry + 4));
            releaseTextureHandleSlot((int *)((char *)entry + 8));
            if ((char *)entry + 0x324 != 0) {
                if ((char *)entry + 0x324 != 0) {
                    *(int *)((char *)entry + 0x324) = 0;
                    *(int *)((char *)entry + 0x328) = 0;
                    *(int *)((char *)entry + 0x32c) = 0;
                }
            }
            if ((char *)entry + 0x318 != 0) {
                if ((char *)entry + 0x318 != 0) {
                    *(int *)((char *)entry + 0x318) = 0;
                    *(int *)((char *)entry + 0x31c) = 0;
                    *(int *)((char *)entry + 0x320) = 0;
                }
            }
            if ((char *)entry + 0xc != 0) {
                __array_delete((char *)entry + 0x18, destroyMaterialRow, 0x80, 6);
                if ((char *)entry + 0xc != 0) {
                    *(int *)((char *)entry + 0xc) = 0;
                    *(int *)((char *)entry + 0x10) = 0;
                    *(int *)((char *)entry + 0x14) = 0;
                }
            }
            freeCppObject(entry);
        }
    }
    *(int *)((char *)table + 4) = 0;
}
#pragma dont_inline reset

#pragma opt_common_subs off
void *destroyMaterialRow(void *row, int shouldDelete) {
    /* Element destructor of one 0x80-byte material row of gMaterialEntryList:
     * clear the row's embedded item list (pointer +0x04, count +0x08,
     * capacity +0x0C), then free the row itself when shouldDelete is positive.
     * The repeated "(char *)row + 4 != 0" guards are the compiler's form of the
     * inlined list destructor's self-check and must stay. */
    if (row != 0) {
        if ((char *)row + 4 != 0) {
            if ((char *)row + 4 != 0) {
                ((int *)row)[1] = 0;
                ((int *)row)[2] = 0;
                ((int *)row)[3] = 0;
            }
        }
        if (shouldDelete > 0) freeCppObject(row);
    }
    return row;
}
#pragma push
#pragma opt_common_subs on
#pragma cplusplus on
extern "C" void fn_802B0B20(void *arg0, void *arg1) {
    class VObj {
    public:
        virtual int v00();
        virtual int v01(char *);
        virtual void v02();
        virtual void *v03(char *);
        virtual int v04(char *, void *);
        virtual void v05();
        virtual int v06(char *, int);
        virtual float v07(char *);
        virtual void v08();
        virtual void v09();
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
        virtual VObj *v21(char *);
    };
    char *sbase = lbl_8034A078;
    if (gMaterialEntryList.count + 1 <= gMaterialEntryList.capacity) {
        char *obj = (char *)operatorNew(0xA40, sbase + 0x5C);
        if (obj != 0) {
            int idx;
            char buf[0x10];
            *(char **)(obj + 0xC) = obj + 0x18;
            *(int *)(obj + 0x14) = 6;
            *(int *)(obj + 0x10) = 0;
            fn_8002F53C(obj + 0x18, (void *)initMaterialRow, (void *)destroyMaterialRow, 0x80, 6);
            *(int *)(obj + 0x318) = 0;
            *(int *)(obj + 0x320) = 0;
            *(int *)(obj + 0x31C) = 0;
            *(char **)(obj + 0x324) = obj + 0x330;
            *(int *)(obj + 0x32C) = 0xC0;
            *(int *)(obj + 0x328) = 0;
            {
                int *p = (int *)(obj + 0x934);
                do {
                    *p = 0;
                    p++;
                } while (p < (int *)(obj + 0xA38));
            }
            *obj = (((int (*)(void))isSoftWaterMapPresent)() == 0 && ((int (*)(void))isCrystalModeEnabled)() == 0);
            idx = 1;
            while (1) {
                VObj *mat;
                boundedSprintf(buf, 0x10, lbl_8055CDA8, idx);
                if ((((VObj *)arg0)->v21(buf) ? 1 : 0) == 0) {
                    break;
                }
                mat = ((VObj *)arg0)->v21(buf);
                if ((mat->v21(lbl_8055CDA0) ? 1 : 0) != 0) {
                    VObj *gr = ((VObj *)arg0)->v21(buf)->v21(lbl_8055CD98);
                    int id = ((VObj *)arg0)->v21(buf)->v00();
                    char *row = *(char **)(obj + 0xC) + ((*(int *)(obj + 0x10))++ * 0x80);
                    float arrB[2] = { 0.2f, 0.05f };
                    float arrA[2] = { 0.2f, 0.05f };
                    if (arg1 != 0) {
                        arrA[0] = ((VObj *)arg1)->v07(sbase + 0x6C);
                        arrA[1] = ((VObj *)arg1)->v07(sbase + 0x78);
                        arrB[0] = ((VObj *)arg1)->v07(sbase + 0x84);
                        arrB[1] = ((VObj *)arg1)->v07(sbase + 0x90);
                    }
                    gr->v04(sbase + 0x9C, sbase + 0xA8);
                    *(int *)(row + 0x7C) = ((int (*)(void))loadTextureByName)();
                    {
                        int t = 1;
                        char tbuf[0x10];
                        float *pa = &arrA[1]; float *pb = &arrB[1];
                        while (1) {
                            boundedSprintf(tbuf, 0x10, lbl_8055CD90, t);
                            if (gr->v01(tbuf) == 0) {
                                break;
                            }
                            {
                                void *tex = gr->v03(tbuf);
                                char *item = *(char **)(row + 4) + ((*(int *)(row + 8))++ * 0x10);
                                int v;
                                float fb;
                                fb = *(pb - 1);
                                *(float *)(item + 4) = *(pa - 1);
                                *(float *)(item + 8) = fb;
                                *(int *)(item + 0xC) = t - 1;
                                v = ((int (*)(void *, void *))callWithCallback)((void *)loadTextureByName, tex);
                                *(int *)item = v;
                                if (*(int *)item == -2) {
                                    Abend_Panic(sbase + 0xB4, tex);
                                }
                                if (t == 1 && *(int *)item != -2 && getTextureSlotDiffFlag() != 0 && ((int (*)(void))isCrystalModeEnabled)() == 0) {
                                    Abend_Panic(sbase + 0xD8, tex);
                                }
                                pb++;
                                pa++;
                                t++;
                            }
                        }
                    }
                    *(int *)(row + 0x70) = id;
                    memset(row + 0x74, 0, 8);
                    *(int *)(row + 0x78) = gr->v06(sbase + 0x118, 2);
                    *(int *)(row + 0x74) = gr->v06(sbase + 0x130, 0);
                } else {
                    Abend_Panic(lbl_8034A210, buf);
                }
                idx++;
            }
            if (*(int *)(obj + 0x10) == 0) {
                Abend_Panic(lbl_8034A1F0, *(void **)(obj + 0xA3C));
            }
            *(void **)(obj + 0xA3C) = ((VObj *)arg0)->v03(lbl_8055CDB0);
            ((VObj *)arg0)->v04(lbl_8034A264, 0);
            *(int *)(obj + 4) = ((int (*)(void))loadTextureByName)();
            ((VObj *)arg0)->v04(lbl_8034A258, lbl_8034A248);
            {
                int v = ((int (*)(void))loadTextureByName)();
                *(int *)(obj + 8) = v;
                if (v == -2) {
                    *(int *)(obj + 8) = *(int *)(obj + 4);
                }
            }
        }
        {
            void **list = gMaterialEntryList.items;
            int c = gMaterialEntryList.count++;
            list[c] = obj;
        }
    }
}
#pragma cplusplus off
#pragma pop
extern char s_softWaterMapPresent;
char isSoftWaterMapPresent(void);
char getCrystalMode(void);
void resetBlockPoolUsedCount(void);
void resetRenderStatistics(void);
int gxAllocDisplayListBufferThunk(void);
int stricmp(const char *, const char *);
extern float lbl_80564BD0;
void fn_802BAFF8(int, void *);
typedef struct { float x, y, z; } Vec3_802B;
#pragma push
#pragma scheduling invalid_target
/* Generic indirect-call trampoline: invoke the callback with one opaque argument. */
/* Trampoline: invoke `callback` with the one opaque argument `arg`. */ void callWithCallback(void (*callback)(void *), void *arg) {
    callback(arg);
}
#pragma scheduling invalid_target
/* Material row constructor: embedded item list points at inline storage (+0x10), count 0, capacity 6. */ void initMaterialRow(void *object) {
    /* Initialize a collection object: point its items field (+0x4) at the inline
     * storage at +0x10, set the element count (+0x8) to 0 and capacity (+0xC) to 6. */
    ((int *)object)[1] = (int)((char *)object + 0x10);
    ((int *)object)[3] = 6;
    ((int *)object)[2] = 0;
}
#pragma scheduling on
#pragma use_lmw_stmw off
/* Find an entry in gMaterialEntryList by case-insensitively matching name against its field at 0xa3c. */
/* Finds the material entry whose name (+0xA3C) matches entryName case-insensitively, scanning the global gMaterialEntryList pool; returns 0 when there is no match. */ void *findMaterialEntryByName(const char *entryName) {
    int byteOffset;
    void *found;
    int i;
    found = 0;
    i = 0;
    byteOffset = 0;
    while (i < *(int *)((char *)&gMaterialEntryList + 4)) {
        void **entries = *(void ***)&gMaterialEntryList;
        void *entry = *(void **)((char *)entries + byteOffset);
        if (stricmp(entryName, *(const char **)((char *)entry + 0xa3c)) == 0) {
            found = entry;
            break;
        }
        byteOffset += 4;
        i += 1;
    }
    return found;
}
#pragma optimize_for_size on
#pragma dont_inline on
/* Reset terrain-material render state at course load: clear the gmat/wmap triangle counters, allocate the material display-list buffer, reset the block pool, clear the 13-entry batch table, and set the special-render flag when the material id is -2 or the map is a soft-water/crystal map. */ void initMaterialRenderState(void *materialState) {
    int *batchTable;
    int batchIndex;
    int specialMode;

    /* Initialize global state and object fields, clear a 13-entry table, and set a flag based on id/conditions. */
    gLastWmapTrisCount = 0;
    gLastGmatTrisCount = 0;
    ((int *)materialState)[0x318 / 4] = ((int (*)(int))gxAllocDisplayListBufferThunk)(0x24000);
    ((int *)materialState)[0x320 / 4] = 0x3000;
    ((int *)materialState)[0x31c / 4] = 0;
    resetRenderStatistics();
    resetBlockPoolUsedCount();

    batchTable = (int *)materialState;
    for (batchIndex = 0; batchIndex < 13; batchIndex++) {
        ((int *)((char *)batchTable + 0x934))[0] = 0;
        ((int *)((char *)batchTable + 0x934))[1] = 0;
        ((int *)((char *)batchTable + 0x934))[2] = 0;
        ((int *)((char *)batchTable + 0x934))[3] = 0;
        ((int *)((char *)batchTable + 0x934))[4] = 0;
        batchTable = (int *)((char *)batchTable + 0x14);
    }

    specialMode = 0;
    ((int *)materialState)[0xa38 / 4] = 0;
    ((int *)materialState)[0x328 / 4] = 0;
    if (((int *)materialState)[1] == -2 || ((int (*)(void))isSoftWaterMapPresent)() != 0 || ((int (*)(void))getCrystalMode)() != 0) {
        specialMode = 1;
    }
    ((char *)materialState)[1] = (char)specialMode;
}
#pragma dont_inline reset
#pragma optimize_for_size off
/* Append a point to the render state's 12-byte-stride point array
 * ({ void *points @0x318; int count @0x31C; int capacity @0x320; }) and return
 * the point's index; returns 0 for a null state and clamps to the last index
 * when the array is full. */
int appendPointToBuffer(const void *owner, const Vec3_802B *point) {
    volatile int *state = (volatile int *)owner;
    int nextCount;
    int index;
    float z, y, x;
    float *points, *dst;
    if (state == 0) return 0;
    nextCount = state[0x31C / 4] + 1;
    if (nextCount <= state[0x320 / 4]) {
        index = state[0x31C / 4];
        x = point->x;
        y = point->y;
        z = point->z;
        points = (float *)state[0x318 / 4];
        state[0x31C / 4] = index + 1;
        dst = (float *)((char *)points + index * 12);
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    }
    return (unsigned short)(state[0x31C / 4] - 1);
}

/* Reserves 0x18 units from the global block pool for one record: picks the chain at
 * owner+0x934[index] (index = selector[2]&0x3F, or 0 for the mode>=4 special case),
 * carving a fresh node from gBlockPoolManager when the head node is missing or full.
 * On success writes {buffer, 0x18} to *outDesc, records the chain head at
 * owner+0xA38 (later shrunk/finalized by finalizePoolRecord), and returns 1; 0 on failure. */
/* Reserves 0x18 units from the global block pool for one record, chaining a node into owner+0x934[index] and recording the head at owner+0xA38. */ int reservePoolRecord(void *owner, void *outDesc, void *selector, int mode) {
    typedef struct BlockNode {
        void *data;
        volatile int usedSize;
        int capacity;
        struct BlockNode *next;
    } BlockNode;

    typedef struct BlockPool {
        void *bufferBase;
        BlockNode *entries;
        volatile int usedCount;
        int capacity;
    } BlockPool;

    int chainIndex;
    BlockNode *node;
    BlockPool *pool;
    void *allocResult;
    int success;
    int currentUsed;
    void *nodeData;

    if (owner == 0) return 0;

    if ((4 >= mode) || (((unsigned char *)owner)[1] != 0)) {
        chainIndex = ((int *)selector)[2] & 0x3f;
    } else {
        chainIndex = 0;
    }

    pool = (BlockPool *)gBlockPoolManager;
    selector = (char *)owner + chainIndex * 4;
    node = *(BlockNode **)(selector = (char *)selector + 0x934);
    allocResult = 0;

    if (node == 0 || node->usedSize + 0x18 > node->capacity) {
        node = 0;
        if (pool->usedCount + 1 <= pool->capacity) {
            node = &pool->entries[pool->usedCount++];
            node->usedSize = 0;
            node->next = 0;
        }
        if (node != 0) {
            node->next = *(BlockNode **)selector;
            *(BlockNode **)selector = node;
            currentUsed = node->usedSize;
            nodeData = node->data;
            allocResult = (char *)nodeData + currentUsed * 2;
            node->usedSize = currentUsed + 0x18;
        }
    } else {
        currentUsed = node->usedSize;
        nodeData = node->data;
        allocResult = (char *)nodeData + currentUsed * 2;
        node->usedSize = currentUsed + 0x18;
    }

    if (allocResult != 0) {
        *(void **)outDesc = allocResult;
        *(short *)((char *)outDesc + 6) = 0x18;
    }

    success = (allocResult == 0) ? 0 : 1;
    if (success) {
        *(void **)((char *)owner + 0xA38) = selector;
    }
    return success;
}

#pragma scheduling invalid_target
void finalizePoolRecord(void *owner, int gridCell, void *recordDesc, int recordType, float recordTime) {
    typedef struct BlockNode {
        void *data;
        volatile int usedSize;
        int capacity;
        struct BlockNode *next;
    } BlockNode;

    typedef struct TimedRecord {
        int id;
        float time;
    } TimedRecord;

    typedef struct RecordOwner {
        char pad[0x324];
        TimedRecord *entries;
        volatile int used;
        int capacity;
    } RecordOwner;

    RecordOwner *self = (RecordOwner *)owner;
    BlockNode **nodeSlotPtr;
    BlockNode *blockNode;
    int recordId;
    int shouldQueue;
    unsigned short recordSize;
    TimedRecord *entry;
    float remainingTime;

    /* Finalizes the record reservePoolRecord reserved: shrinks the pending block at +0xA38 by the unused part of its 0x18-unit reservation and clears the pending slot; when recordType == 4 and recordTime < 1.0, queues (recordId, 1.0 - recordTime) in the timed-record list; then notifies fn_802BAFF8. */
    if (self == 0) return;

    recordId = *(int *)recordDesc;
    nodeSlotPtr = *(BlockNode ***)((char *)self + 0xa38);
    recordSize = *(unsigned short *)((char *)recordDesc + 4);
    blockNode = *nodeSlotPtr;
    blockNode->usedSize -= 0x18 - recordSize;
    *(void **)((char *)self + 0xa38) = 0;

    shouldQueue = (recordType == 4 && recordTime < lbl_80564BD0); /* 1.0f */
    if (shouldQueue) {
        if (self->used + 1 <= self->capacity) {
            remainingTime = lbl_80564BD0 - recordTime;
            entry = &self->entries[self->used++];
            entry->time = remainingTime;
            entry->id = recordId;
        }
    }

    fn_802BAFF8(gridCell, &recordId);
}

#pragma push
#pragma cplusplus off
#pragma opt_loop_invariants off
#pragma use_lmw_stmw off
#pragma opt_lifetimes off
/* Render/dispatch pass for this manager's cached entries: set up the active
 * path (single or alternate based on gDebugAltDrawPath), walk each slot group and
 * submit non-empty node records to drawLitBillboardBatch, then tear down and run the
 * post-pass callbacks. */
/* Draw all CPU-lit billboard batches for a material set: set up lighting and texture state, walk each slot group's node lists and submit non-empty records to the batch drawer, then restore state and run the post-pass callbacks. */ void drawLitBillboardPass(void *materialSet) {
    int recordCount;
    int *node;
    int isFirstInGroup;
    unsigned slotIndex;
    unsigned groupMask;
    int cacheCount;
    int objEntryIndex;
    int *slot;
    int cacheBase;
    int objEntry;
    int slotGroupIndex;
    int savedState;

    noopBillboardPassHook();
    if (getBillboardCacheEntryCount((char *)materialSet + 0x318) > 0) {
        queueBillboardPoints(materialSet);
        savedState = setViewRangeEnabled(0);
        if (gDebugAltDrawPath != 0) {
            DrawList_ResetAndBeginMode2(*(int *)((char *)materialSet + 4));
        } else {
            DrawList_ResetAndBeginMode2();
            getSwlMapTextureSlot();
        }
        getCrystalMode();
        setCpuLightMode();
        for (slotGroupIndex = 0; slotGroupIndex < getSlotGroupCount((char *)materialSet + 0xC); slotGroupIndex++) {
            objEntry = getSlotGroupBase((int *)((char *)materialSet + 0xC), slotGroupIndex) + 4;
            if (gDebugAltDrawPath != 0) {
                bindTextureSlotToUnit(*(int *)(getSlotGroupBase((int *)((char *)materialSet + 0xC), slotGroupIndex) + 0x7C), 1);
                bindTextureSlotToUnit(__AXGetStackHead_802BC30C(slotGroupIndex), 2);
            } else {
                for (objEntryIndex = 0; objEntryIndex < getObjectRecordCount((void *)objEntry); objEntryIndex++) {
                    bindTextureSlotToUnit(*(int *)getObjectRecordEntry((int *)objEntry, objEntryIndex), objEntryIndex + 1);
                }
                bindTextureSlotToUnit(__AXGetStackHead_802BC30C(slotGroupIndex), 3);
            }
            cacheBase = getPointRecordEntry((int *)((char *)materialSet + 0x318), 0);
            cacheCount = getBillboardCacheEntryCount((char *)materialSet + 0x318);
            groupMask = 1 << slotGroupIndex;
            slotIndex = groupMask;
            slot = (int *)((unsigned)materialSet + (groupMask << 2) + 0x934);
            for (; slotIndex < 0x41; slot++, slotIndex++) {
                if ((slotIndex & groupMask) && isTextureSlotEmpty(slot) == 0) {
                    isFirstInGroup = (((groupMask - 1) & slotIndex) == 0);
                    for (node = (int *)getTextureSlotListHead(slot); node != 0; node = (int *)node[3]) {
                        recordCount = getBillboardNodeCount(node);
                        if (recordCount > 0) {
                            drawLitBillboardBatch(cacheBase, cacheCount, getBillboardNodeData(node, 0), recordCount, isFirstInGroup, slotGroupIndex);
                        }
                    }
                }
            }
            if (gDebugAltDrawPath != 0) {
                bindTextureSlotToUnit(-1, 1);
                bindTextureSlotToUnit(-1, 2);
            } else {
                for (cacheBase = 0; cacheBase < getObjectRecordCount((void *)objEntry); cacheBase++) {
                    bindTextureSlotToUnit(-1, cacheBase + 1);
                }
                bindTextureSlotToUnit(-1, 3);
            }
        }
        CpuLight_ResetFrameState();
        DrawList_RestoreNormalMode();
        setViewRangeEnabled(savedState);
        savedState = getBillboardCacheEntryCount((char *)materialSet + 0x318);
        fn_802BB0FC(getPointRecordEntry((int *)((char *)materialSet + 0x318), 0), savedState);
        fn_802B1758(materialSet);
        savedState = getBillboardCacheEntryCount((char *)materialSet + 0x318);
        fn_802BB3B8(getPointRecordEntry((int *)((char *)materialSet + 0x318), 0), savedState);
    }
}
#pragma pop
extern float lbl_80564BB8, lbl_80564BD0, lbl_80564BD4, lbl_80564BD8;
extern float lbl_80564BDC, lbl_80564BE0, lbl_80564BE4, lbl_80564BE8;
extern double lbl_80564BF0;
extern float lbl_804BE190[];
extern unsigned short lbl_802FAAB0[];
extern void getSwlMapTextureSlot(void);
extern void DrawList_ResetAndBeginMode2();
extern void DrawList_RestoreNormalMode(void);
extern void cpulightSetupDrawForMode(int);
extern void CpuLight_ResetVideoState(void);
extern void CpuLight_DrawFadeFans();
extern float getGroundHeightAndNormal(int, float, float);
#pragma push
#pragma processor 750
void fn_802B1758(void *arg0) {
    int cacheCount;
    void *cache;
    char *entry;
    unsigned offset;
    float setupA[3];
    float setupB[3];
    int sign;
    float radius;
    float *point;
    float z;
    float y;
    float x;
    unsigned short values[14];

    if (*(void **)((char *)arg0 + 0x934) != 0 && *(int *)((char *)arg0 + 4) != -2) {
        void *v_node_a1;
        int v_i_a1;
        int v_state_a1;
        v_state_a1 = *(int *)((char *)arg0 + 4);
        setupA[2] = lbl_80564BD0;
        setupA[0] = lbl_80564BD0 / (lbl_80564BD4 * lbl_80564BB8);
        setupA[1] = lbl_80564BD8;
        StackAlloc_queueVec3(1, setupA, 1);
        StackAlloc_applyCurrent();
        getSwlMapTextureSlot();
        DrawList_ResetAndBeginMode2();
        cpulightSetupDrawForMode(v_state_a1);

        cache = *(void **)((char *)arg0 + 0x318);
        cacheCount = *(int *)((char *)arg0 + 0x31C);
        v_node_a1 = *(void **)((char *)arg0 + 0x934);
        while (v_node_a1) {
            CpuLight_DrawFadeFans(cache, cacheCount, *(void **)v_node_a1, *(int *)((char *)v_node_a1 + 4));
            v_node_a1 = *(void **)((char *)v_node_a1 + 0xC);
        }
        v_i_a1 = 0;
        offset = 0;
        while (v_i_a1 < *(int *)((char *)arg0 + 0x328)) {
            entry = (char *)*(void **)((char *)arg0 + 0x324) + offset;
            setupA[2] = *(float *)(entry + 4);
            StackAlloc_queueVec3(1, setupA, 1);
            StackAlloc_applyCurrent();
            CpuLight_DrawFadeFans(cache, cacheCount, *(void **)entry, *(unsigned short *)*(void **)entry + 1);
            offset += 8;
            v_i_a1++;
        }
        CpuLight_ResetVideoState();
        DrawList_RestoreNormalMode();
    }

    if (*(unsigned char *)arg0 != 0) {
        int v_state_a2;
        v_state_a2 = *(int *)((char *)arg0 + 8);
        if (v_state_a2 != -2) {
            int v_i_a2;
            if (v_state_a2 == *(int *)((char *)arg0 + 4))
                setupB[0] = lbl_80564BD0 / (lbl_80564BD4 * lbl_80564BB8);
            else
                setupB[0] = lbl_80564BDC / (lbl_80564BD4 * lbl_80564BB8);
            setupB[1] = lbl_80564BD8;
            setupB[2] = lbl_80564BD0;
            StackAlloc_queueVec3(1, setupB, 1);
            StackAlloc_applyCurrent();
            getSwlMapTextureSlot();
            DrawList_ResetAndBeginMode2();
            cpulightSetupDrawForMode(v_state_a2);

            {
                float t = lbl_80564BD4 * lbl_80564BB8;
                radius = t * lbl_80564BE4;
                radius = lbl_80564BE0 + radius;
            }
            point = lbl_804BE190;
            for (v_i_a2 = 0; v_i_a2 < 4; v_i_a2++) {
                sign = (v_i_a2 & 1) ? -1 : 1;
                x = (float)sign * radius;
                sign = (v_i_a2 & 2) ? -1 : 1;
                z = (float)sign * radius;
                y = getGroundHeightAndNormal(0, x, z);
                point[0] = x;
                point[1] = y;
                point[2] = z;
                point += 3;
            }

            radius = lbl_80564BE8 * lbl_80564BB8;
            point = (float *)((char *)lbl_804BE190 + 0x30);
            for (v_i_a2 = 4; v_i_a2 < 8; v_i_a2++) {
                sign = (v_i_a2 & 1) ? -1 : 1;
                x = radius * (float)sign;
                sign = (v_i_a2 & 2) ? -1 : 1;
                z = radius * (float)sign;
                y = getGroundHeightAndNormal(0, x, z);
                point[0] = x;
                point[1] = y;
                point[2] = z;
                point += 3;
            }

            {
                unsigned short *p = (unsigned short *)lbl_802FAAB0;
                values[0] = *p++;
                values[1] = *p++;
                values[2] = *p++;
                values[3] = *p++;
                values[4] = *p++;
                values[5] = *p++;
                values[6] = *p++;
                values[7] = *p++;
                values[8] = *p++;
                values[9] = *p++;
                values[10] = *p++;
                values[11] = *p++;
                values[12] = *p++;
                values[13] = *p++;
            }
            CpuLight_DrawFadeFans(lbl_804BE190, 8, values, 0xE);
            CpuLight_ResetVideoState();
            DrawList_RestoreNormalMode();
        }
    }
    *(int *)((char *)arg0 + 0x328) = 0;
}
#pragma pop
/* Return the element count kept in the second word of this container header. */
/* Return the element count kept in the second word of the container header (slot-group table at materialSet+0xC). */ int getSlotGroupCount(void *container) {
    return ((int *)container)[1];
}

/* Indexed accessor: returns the stored base value advanced by two per step (stride of a two-word record). */
/* Dereference `base` and advance the fetched pointer by 2 bytes per `step`; drawLitBillboardPass uses step 0 to get a billboard node's data pointer. */ int getBillboardNodeData(int *base, int step) { return *base + step * 2; }

/* Return the record count held in the word at +4 of a record-list node. */
/* Return the record count held in the word at +4 of a billboard record-list node. */ int getBillboardNodeCount(void *node) { return ((int *)node)[1]; }

/* Return the first node of a slot's linked list (slot[0]); 0 means the slot is empty. */
/* Returns the first node pointer (slot[0]) of a texture handle slot's linked list; 0 means the slot is empty. */ int getTextureSlotListHead(int *slot) { return *slot; }

/* Return non-zero when the slot's stored handle is zero (the slot is empty). */
/* Return non-zero when the texture slot's stored handle is zero (the slot is empty). */ int isTextureSlotEmpty(int *slot) { return *slot == 0; }

/* Address of the 3-component (12-byte) point at `index` in the table whose base
   pointer is stored at `basePtr`. */
/* Address of the 12-byte 3-component point record at `index` in the table based at `*basePtr`. */ int getPointRecordEntry(int *basePtr, int index) {
    return *basePtr + (index * 0xC);
}

/* Return the element count held in the second word (+4) of this object-record table header. */
/* Return the record count held in the word at +4 of a billboard record-list node. */ int getObjectRecordCount(void *node) {
    return ((int *)node)[1];
}

/* Address of the 16-byte object record at `index` in the table whose base pointer is stored at `basePtr`. */
/* Address of the 16-byte object record at `index` in the table whose base pointer is stored at `basePtr`. */ int getObjectRecordEntry(int *recordTable, int recordIndex) {
    return *recordTable + (recordIndex * 0x10);
}

/* Return the address of one 128-byte slot-group record within the slot-group table at *tableBase. */
int getSlotGroupBase(int *tableBase, int groupIndex) {
    return *tableBase + (groupIndex << 7);
}


extern float lbl_80564BF8;
extern int StackAlloc_queueVec3(int, void *, int);
extern void StackAlloc_applyCurrent(void);
/* Queues a pair of 3D points built from the source list at offset 0xC of this
 * object into the stack allocator, then flushes the pending record. Each entry
 * contributes its values at +4 and +8 as X/Y with Z fixed to 1/2048. */
/* Builds one 3D point per entry of the material set's source list (X/Y from the entry's +4/+8 floats, Z fixed at 1/2048) and queues them with the stack allocator. */ void queueBillboardPoints(void *materialSet) {
    float points[3];
    register char *entryList;
    register int entryOffset;
    register float *out;
    register int index;

    entryList = *(char **)((char *)materialSet + 0xC);
    out = points;
    index = 0;
    entryOffset = 0;
    while (index < *(int *)(entryList + 8)) {
        char *entries = *(char **)(entryList + 4);
        *out = *(float *)(entries + entryOffset + 4);
        out[1] = *(float *)(*(char **)(entryList + 4) + entryOffset + 8);
        out[2] = 0.00048828125f;
        out += 3;
        entryOffset += 0x10;
        index++;
    }
    StackAlloc_queueVec3(1, points, 2);
    StackAlloc_applyCurrent();
}

/* Return the element count at +4 of a cache table (whose base pointer is at +0). */
/* Return the element count at +4 of a cache table (base pointer at +0), e.g. the billboard cache in materialSet at +0x318. */ int getBillboardCacheEntryCount(void *table) {
    return ((int *)table)[1];
}

/* No-op hook called at the start of the manager's render/dispatch pass
 * (drawLitBillboardPass); left empty in this build. */
void noopBillboardPassHook(void) {}

/* Copy the 3-float point at index from pointBuffer's +0x318 point table into *outPoint. */ void copyPointFromBuffer(void *pointBuffer, void *outPoint, int index) {
    /* Copy the 3-component point at `index` from pointBuffer's +0x318 vector table into *outPoint. */
    float *source = (float *)((char *)((int *)pointBuffer)[0x318 / 4] + index * 0xc);
    float *dest = (float *)outPoint;
    dest[0] = source[0];
    dest[1] = source[1];
    dest[2] = source[2];
}

/* Returns the number of water layers in a layer set (count word at +0x10); pairs with getWaterLayerName. */ int getWaterLayerCount(void *layerSet) {
    // Return the number of water layers in a layer set (paired with getWaterLayerName).
    return ((int *)layerSet)[4];
}

extern char gUnknownLayerName[];
/* Return the name string of water layer layerIndex in the layer set (name pointer at +0x70 of each 0x80-byte layer), or gUnknownLayerName when the index is out of range. */ void *getWaterLayerName(void *layerSet, int layerIndex) {
    /* Return the name string of a water layer in the set, or "<unknown>" when the index is out of range. */
    if (layerIndex >= 0 && layerIndex < ((int *)layerSet)[4]) {
        return *(void **)((char *)((int *)layerSet)[3] + layerIndex * 0x80 + 0x70);
    }
    return &gUnknownLayerName;
}

int getMaterialSurfaceId(void *rowTable, int surfaceIndex, int variant) {
    /* Fetch one of the two ids stored at +0x74 / +0x78 of a 0x80-byte surface
       row, chosen by variant (0 or 1); return 0 when the row is out of range. */
    if (surfaceIndex >= 0 && surfaceIndex < *(int *)((char *)rowTable + 0x10)) {
        unsigned int rowsBase = *(unsigned int *)((char *)rowTable + 0xC);
        unsigned int rowAddr = rowsBase + (unsigned int)(surfaceIndex << 7);
        rowAddr += (unsigned int)(variant << 2);
        return *(int *)(rowAddr + 0x74);
    }
    return 0;
}
