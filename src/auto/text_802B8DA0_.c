#include "revolution/BTE/stack/include/btm_api.h"
#include "revolution/BTE/stack/btm/btm_int.h"
#include "revolution/BTE/stack/include/hcimsgs.h"
#include "revolution/BTE/gki/platform/gki_int.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void sharedNoopStub(void *);
extern float floorFloat(float);
extern float lbl_80564CB0;
extern float lbl_80564CC8;
extern double lbl_80564CB8;
extern char lbl_8034AA74[];
extern char lbl_8034AA84[];
extern char lbl_8034AA90[];
extern char lbl_8055CF00[4];
void clearGridCell(void *);
void clearRenderEntryRecord(void *);
void *destroyRenderEntryRecord(void *, s32);
void insertRoadObjectIntoGrid(void *, s32, s32, s32);
float ceilFloat(float);
void *findGridCell(s32, s32, s32);
void identityGridNodeSelector(void);
void identityNodeSelector(void);
int alwaysAcceptRecordFilter(void);
void freeStoredBufferAndClear(void *);
s32 getRoadObjectKind(void *);
void readRoadObjectBounds(void *, float *, float *);
int gridCellSizeForCoord(int);
short getRoadObjectGridX(void *);
int getRoadObjectGridY(void *);

typedef struct RenderBatch { u16 **items; int count; int unused; struct RenderBatch *next; } RenderBatch;
typedef struct RenderNode { RenderBatch *batches; int count; int type; u8 enabled; char pad[3]; struct RenderNode *next; char data[0x40]; } RenderNode;
typedef struct RenderEntry { void *name; int state; int kind; RenderNode *nodes; } RenderEntry;
typedef struct RenderList { RenderEntry **items; int count; } RenderList;
typedef struct RenderMatrix { int words[8]; } RenderMatrix;
/* Pool of 0x44-byte tree-shadow-list entries ("treeshdwlst", global gTreeShadowListPool),
 * allocated by createTreeShadowListPool and destroyed by destroyTreeShadowListPool. */
typedef struct TreeShadowListPool {
    int items;     /* 0x00: base of 0x44-byte entry array */
    int usedCount; /* 0x04: number of entries allocated so far */
    int capacity;  /* 0x08: total entry capacity */
    int itemArray; /* 0x0C: __construct_new_array pointer (cookie at itemArray - 0x10) */
} TreeShadowListPool;

/* One 0x44-byte tree-shadow-list entry ("treeshdwlst"): a shadow quad record.
 * initTreeShadowListEntry marks it free/enabled; fn_802BA848 writes the shadow data. */
typedef struct TreeShadowListEntry {
    volatile int unused00;
    volatile int unused04;
    volatile int state;
    volatile unsigned char enabled;
    char shadow[0x34];
} TreeShadowListEntry;

/* Pool of 0x54-byte "roadobject[]" records (global lbl_8055FA78), built by
 * buildFallbackRoadObjectList, filled by fn_802BA010 and destroyed by destroyRoadObjectPool. */
typedef struct RoadObjectPool {
    int items;     /* 0x00: base of the 0x54-byte record array */
    int usedCount; /* 0x04: number of records handed out so far */
    int capacity;  /* 0x08: total record capacity */
    int itemArray; /* 0x0C: the array itself (cookie at itemArray - 0x10) */
} RoadObjectPool;
#define gRoadObjectPool lbl_8055FA78
/* One record of the "roadobject[]" pool (0x54 bytes): a racing-line road piece.
 * buildFallbackRoadObjectList (XLAddRacingLines) builds the pool, fn_802BA010 hands the records
 * out in order and links each into the texture entry's list at +0xC through the
 * record's own +0x10 link; destroyRoadObjectPool destroys the pool. */
typedef struct RoadObject {
    volatile int unused00;          /* 0x00: cleared by the ctor */
    volatile int unused04;          /* 0x04: cleared by the ctor */
    volatile int state;             /* 0x08: 3 in a fresh record, 2 once filled */
    volatile unsigned char enabled; /* 0x0C: 1 in a fresh record; setPooledObjectFlag sets it */
    struct RoadObject *next;        /* 0x10: next record sharing the texture entry */
    s16 item;                       /* 0x14: piece index within the road object */
    s16 radius;                     /* 0x18: piece radius */
    f32 pos[2];                     /* 0x1C: point interpolated along the racing line */
    f32 scale[2];                   /* 0x24: scaled by the texture tiling factor */
    f32 angle;                      /* 0x2C */
    void *roadRecord;               /* 0x30: this road's record from acquireRoadRecord */
    f32 transform[8];               /* 0x34: basis vectors fn_802BA010 builds */
} RoadObject;
#define Mem_freeObject      fn_80128668
#define Mem_freeArray       freeNewArrayBlock
extern int lbl_802FAB40[];
extern void getRoadOpacityTexHandle(void), getSwlMapTextureSlot(void), DrawList_ResetAndBeginMode2(void), DrawList_RestoreNormalMode(void), cpulightResetGxCacheThunk(void), cpulightInvalidatePositionArrayThunk(void), cpulightResetGxCacheTexThunk(void), cpulightInvalidatePositionArrayThunk2(void);
extern void bindTextureSlotToUnit(int,int), gxLoadTexMtx(int,void*,...);
extern void drawCpuLightIndexedMode0(int,int,void*,int), drawCpuLightIndexedMode1(int,int,void*,int);
int isResourceRegistered(void);
extern double cos(double);
extern double sin(double);
extern void *operatorNew(int, void *);
extern void operatorNewArray(int, void *);
extern void *constructNewArray(void *, void *, int, int, int);
extern void initTreeShadowListEntry(void *);
extern char lbl_8034A9F4[];
extern int lbl_8055CEF0;
extern char lbl_8034A990[];
extern char lbl_8034AA1C[];
extern void registerDebugCounter(void *, void *);
extern void constructRecordManagerRecord(void *);
extern void *destroyRecordManagerRecord(void *, s32);
extern void *gTreeShadowListPool;
extern char sRenderEntryList[];
extern int gRenderedTriangleCount, gRenderRecordCount;
extern void *gRecordManager;
int RegisterTextureByName(int, int);
void freeRecordManagerBuffer(void *);
int fn_80128668(void *);
void freeArrayWithCallback(int, void (*)(void));
extern char lbl_804BFFE8[];
extern int sRenderEntryCache[];
extern char sXlteNameBuf;
extern int sXlteTypeTag;
extern char sXLFanEmitterTextureNotFoundMsg[];
extern int callWithCallback(void *, char *);
extern int Abend_Panic(const char *, ...);
extern void *lbl_8055FA78;
extern void *lbl_8055FA80;
void destroyTreeShadowListPool(void *);
void destroyRoadObjectPool(void *);
void destroyRenderEntry(void *);
void destroyRecordManager(void **);
int releaseTextureRef(void);
/* Scalar deleting destructor for the render-entry cache list: zeroes its header and frees it when deletingFlag > 0. */ void* destroyRenderEntryCache(void* object, s32 deletingFlag) {
    /* Destroy a small struct by clearing its three fields and optionally freeing it. */
    if (object != 0) {
        if (object != 0) {
            *(s32 *)object = 0;
            *((s32 *)object + 1) = 0;
            *((s32 *)object + 2) = 0;
        }
        if (deletingFlag > 0)
            fn_80128668(object);
    }
    return object;
}

/* Global-object destructor: zero the 3-word object-list header and free the list when shouldDelete is set. */ void* destroyRenderGlobalObject(void* arg0, s32 arg1) {
    /* Destroy a small struct by clearing its three fields and optionally freeing it. */
    if (arg0 != 0) {
        if (arg0 != 0) {
            *(s32 *)arg0 = 0;
            *((s32 *)arg0 + 1) = 0;
            *((s32 *)arg0 + 2) = 0;
        }
        if (arg1 > 0)
            fn_80128668(arg0);
    }
    return arg0;
}

/* Load a texture from the given path when the DVD/file system is available.
 * Returns the texture handle, or -2 if the path is null or unavailable. */
/* Load the texture named by path once its resource is ready; returns the texture handle, or -2 if path is null/not ready. */ int loadTextureFromPath(int path) {
    int isReady = 0;
    if (path != 0 && isResourceRegistered() != 0) isReady = 1;
    if (isReady != 0) return RegisterTextureByName(path, 0);
    return -2;
}

void *findGridCell(s32, s32, s32);
/* Look up the spatial-grid cell at one corner of a span-sized box centered at
   (centerX, centerY). halfSpan is the box half-size (rounded toward -infinity);
   cornerFlags bit 0 offsets x by +halfSpan instead of -halfSpan, bit 1 does the
   same for y. Both coordinates are truncated to s16 before the grid lookup. */
/* Return the road-object grid cell at the selected corner of a span-sized box centered at (centerX, centerY); cornerFlags bit 0/1 pick +halfSpan for x/y. */ void *findRoadGridCornerCell(s32 centerX, s32 centerY, u32 span, s32 cornerFlags) {
    s32 roundBias = (s32)(span >> 31);
    s32 biasedSpan = roundBias + span;
    s32 halfSpan = biasedSpan >> 1;
    s32 queryX;
    s32 queryY;
    s16 shortQueryX;
    queryX = centerX - halfSpan;
    if (cornerFlags & 1) {
        queryX = centerX + halfSpan;
    }
    shortQueryX = (s16)queryX;
    queryY = centerY - halfSpan;
    if (cornerFlags & 2) {
        queryY = centerY + halfSpan;
    }
    return findGridCell(shortQueryX, (s16)queryY, halfSpan);
}

#pragma push
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
void *acquireRenderEntry(int slot, void *record) {
    /* Return the cached XLFanEmitter render entry for slot; on first use allocate a
     * 0x10 "xlte" object, load its texture by name and register it in the entry list. */
    struct Entry {
        char *name;
        int state;
        void *data;
        unsigned long reserved;
    };
    struct List {
        void **items;
        int count;
    };
    void **cache = (void **)sRenderEntryCache;
    struct Entry *entry = (struct Entry *)cache[slot];
    void *textureHandle;
    char *name;
    int textureState;
    int count;
    struct List *entryList;
    void **items;
    if (entry == 0) {
        name = (char *)&sXlteNameBuf;
        entry = (struct Entry *)operatorNew(0x10, (void *)&sXlteTypeTag);
        if (entry) {
            entry->name = name;
            textureHandle = *(void * volatile *)((char *)record + 8);
            if (*(volatile signed char *)name != 0)
                textureState = callWithCallback((void *)loadTextureFromPath, name);
            else
                textureState = -2;
            entry->state = textureState;
            if (textureState == -2 && *(volatile signed char *)name != 0)
                Abend_Panic(sXLFanEmitterTextureNotFoundMsg, name);
            entry->reserved = 0;
            entry->data = textureHandle;
        }
        cache[slot] = entry;
        entryList = (struct List *)sRenderEntryList;
        items = ((struct List *)sRenderEntryList)->items;
        count = entryList->count;
        entryList->count = count + 1;
        items[count] = (void *)entry;
    }
    return cache[slot];
}
#pragma pop
#pragma push
#pragma scheduling invalid_target

extern void *getGlobalParameters();
extern void boundedSprintf(void *, int, const char *, ...);
extern int lbl_804C004C[];
extern const float lbl_80564CC0;
extern float lbl_80564CC4;
extern char lbl_8055CED4;
extern char lbl_8055CEDC;
extern char lbl_8055CEE4;
extern char lbl_8034A990[];
#pragma cplusplus on
/* Takes the next free record out of the road-record pool at lbl_804C004C
 * ({ records, count }) and fills it in from the game's config access
 * (getGlobalParameters): the entry named "road<road+1>", or plain "road" when that one
 * is missing, supplies this road's texture scale ("tex_scale_v", default
 * lbl_80564CC0) and draw priority ("prio", default 0).  The record's first
 * word is a placeholder the caller replaces.
 */
extern "C" void *acquireRoadRecord(int road) {
    struct RoadRecord {
        float value;    /* set to lbl_80564CC4 (0.5f) here, overwritten by the caller */
        float texScaleV;
        int prio;
    };
    /* The game's config/parameter access object; slots the record uses are
       named, the rest only hold the vtable open (first method = 0x8). */
    class ETConfigAccess {
    public:
        virtual void unused08();
        virtual void unused0C();
        virtual void unused10();
        virtual void unused14();
        virtual void unused18();
        virtual void unused1C();
        virtual int getInteger(const char *, int);
        virtual void unused24();
        virtual float getFloat(const char *, float);
        virtual void unused2C();
        virtual void unused30();
        virtual void unused34();
        virtual void unused38();
        virtual void unused3C();
        virtual void unused40();
        virtual void unused44();
        virtual void unused48();
        virtual void unused4C();
        virtual void unused50();
        virtual void unused54();
        virtual void unused58();
        virtual ETConfigAccess *find(const char *);
    };
    float defaultTexScaleV = lbl_80564CC0;
    int defaultPrio = 0;
    int *pool;
    void *records;
    int index;
    int offset;
    int count;
    struct RoadRecord *record;
    void *rawConfig;
    char name[0x20];
    ETConfigAccess *config;
    ETConfigAccess *roadConfig;

    pool = lbl_804C004C;
    records = (void *)pool[0];
    index = pool[1];
    offset = index * 12;
    count = index + 1;
    pool[1] = count;
    record = (struct RoadRecord *)((char *)records + offset);
    record->prio = defaultPrio;
    record->texScaleV = defaultTexScaleV;

    rawConfig = getGlobalParameters();
    boundedSprintf(name, 0x20, (const char *)&lbl_8055CED4, road + 1);

    config = (ETConfigAccess *)rawConfig;
    roadConfig = config->find(name);
    if (roadConfig == 0)
        roadConfig = config->find((const char *)&lbl_8055CEDC);

    if (roadConfig != 0) {
        record->texScaleV = roadConfig->getFloat(lbl_8034A990, record->texScaleV);
        record->prio = roadConfig->getInteger((const char *)&lbl_8055CEE4, record->prio);
    }

    record->value = lbl_80564CC4;
    return record;
}
#pragma cplusplus reset

#pragma pop
/* Stub filter callback: callers pass a record via a cast and expect zero to mean "accept"; always accepts. */
/* Stub record filter callback: always returns 0, so callers treat every record as accepted. */ int alwaysAcceptRecordFilter(void) {
    return 0;
}

#pragma scheduling 603
#pragma processor 750
#pragma use_lmw_stmw off
void fn_802B9108(short arg0) {
    typedef struct Node {
        void *data;
        volatile s32 used;
        s32 capacity;
        struct Node *next;
    } Node;
    typedef struct Pool {
        void *itemBuf;
        Node *nodes;
        volatile s32 used;
        s32 capacity;
        Node *nodeArray;
    } Pool;
    struct Frame {
        float vec1[2];
        float vec2[2];
        s16 sz;
        void *grid;
        s32 gridCount;
        Pool *mgr;
        void **items;
        s32 itemCount;
        s32 itemCap;
        void *itemBuf[64];
    } frame;
    s32 denom;
    s32 rows;
    s32 gridCount;
    Pool *mgr;
    s32 i;
    s32 off;
    float k1;
    float k2;

    denom = arg0 * 2;
    frame.sz = arg0;
    rows = 0x400 / denom;
    gridCount = rows * rows;
    frame.gridCount = gridCount;
    frame.grid = ((void *(*)(void *, void *, int, int, int))constructNewArray)(
        ((void *(*)(int, void *))operatorNewArray)(gridCount * 8 + 0x10, lbl_8055CF00),
        clearGridCell, 0, 8, gridCount);
    mgr = (Pool *)operatorNew(0x14, lbl_8034AA84);
    if (mgr != 0) {
        s32 cap = (gridCount * 6) / 4;
        Node *recs = (Node *)((void *(*)(void *, void *, void *, int, int))constructNewArray)(
            ((void *(*)(int, void *))operatorNewArray)(cap * 0x10 + 0x10, &lbl_8055CEF0),
            clearRenderEntryRecord, (void *)destroyRenderEntryRecord, 0x10, cap);
        mgr->nodes = recs;
        mgr->capacity = cap;
        mgr->used = 0;
        mgr->nodeArray = recs;
        mgr->itemBuf = ((void *(*)(int, void *))operatorNewArray)((u32)cap * 0x10, lbl_8034AA74);
        off = 0;
        for (i = 0; i < mgr->capacity; i++) {
            s32 idx = mgr->used;
            void *buf = mgr->itemBuf;
            Node *nodes = mgr->nodes;
            Node *node;
            mgr->used = idx + 1;
            node = &nodes[idx];
            node->data = (char *)buf + off;
            off += 0x10;
            node->capacity = 4;
            node->used = 0;
        }
        mgr->used = 0;
    }
    frame.mgr = mgr;

    k1 = lbl_80564CB0;
    k2 = lbl_80564CC8;
    for (i = 0, off = 0; i < *(s32 *)(sRenderEntryList + 4); i++, off += 4) {
        void *entry = *(void **)(*(char **)sRenderEntryList + off);
        s32 kind = getRoadObjectKind(*(void **)((char *)entry + 0xC));
        switch (kind) {
        case 0:
        case 1:
            if (frame.sz == 4) {
                float halfCell = (float)frame.sz * k1;
                float cellSize = k2 * halfCell;
                void *node = *(void **)((char *)entry + 0xC);
                while (node != 0) {
                    s16 minX, minY, maxX, maxY;
                    s32 x, y;
                    sharedNoopStub(frame.vec1);
                    sharedNoopStub(frame.vec2);
                    readRoadObjectBounds(((void *(*)(void *))identityNodeSelector)(node), frame.vec1, frame.vec2);
                    minX = (s16)((halfCell + cellSize * floorFloat(frame.vec1[0] / cellSize)) / k1);
                    minY = (s16)((halfCell + cellSize * floorFloat(frame.vec1[1] / cellSize)) / k1);
                    maxX = (s16)((cellSize * ceilFloat(frame.vec2[0] / cellSize) - halfCell) / k1);
                    maxY = (s16)((cellSize * ceilFloat(frame.vec2[1] / cellSize) - halfCell) / k1);
                    for (x = minX; x <= maxX; x = (s16)(x + frame.sz * 2)) {
                        for (y = minY; y <= maxY; y = (s16)(y + frame.sz * 2)) {
                            insertRoadObjectIntoGrid(&frame.sz, (s32)node, x, y);
                        }
                    }
                    node = *(void **)((char *)node + 0x10);
                }
            }
            break;
        case 2:
            {
                void *node = *(void **)((char *)entry + 0xC);
                while (node != 0) {
                    void *pp = ((void *(*)(void *))identityGridNodeSelector)(node);
                    if (frame.sz == (s16)gridCellSizeForCoord(getRoadObjectGridX(pp))) {
                        s16 y = (s16)getRoadObjectGridY(pp);
                        insertRoadObjectIntoGrid(&frame.sz, (s32)node, getRoadObjectGridX(pp), y);
                    }
                    node = *(void **)((char *)node + 0x10);
                }
            }
            break;
        }
    }

    {
        s32 sz0 = frame.sz;
        if (sz0 > 4 && sz0 <= 8) {
            s32 gx, gy;
            s32 step = sz0 * 2;
            for (gx = sz0 - 0x200; gx < 0x200; gx += step) {
                for (gy = sz0 - 0x200; gy < 0x200; gy += step) {
                    s32 corner;
                    frame.items = frame.itemBuf;
                    frame.itemCap = 0x40;
                    frame.itemCount = 0;
                    for (corner = 0; corner < 4; corner++) {
                        void **cell = ((void **(*)(s16, s16, s32, s32))findRoadGridCornerCell)((s16)gx, (s16)gy, sz0, corner);
                        void **p = (void **)*cell;
                        while (*p != 0) {
                            void *item = *p;
                            u32 itemKind = ((u32 *)item)[2];
                            if (itemKind <= 1U) {
                                s32 found;
                                s32 ii;
                                for (ii = 0; ii < frame.itemCount; ii++) {
                                    if (frame.items[ii] == *p) {
                                        found = ii;
                                        goto found_item;
                                    }
                                }
                                found = -1;
                            found_item:
                                if (found == -1 && frame.itemCount + 1 <= frame.itemCap && (itemKind != 1U || frame.sz <= 4)) {
                                    s32 cnt = frame.itemCount;
                                    void **arr = frame.items;
                                    frame.itemCount = cnt + 1;
                                    arr[cnt] = *p;
                                }
                            }
                            p++;
                        }
                    }
                    {
                        s32 ii;
                        for (ii = 0; ii < frame.itemCount; ii++) {
                            void *item = frame.items[ii];
                            s32 sz = frame.sz;
                            s32 d = sz * 2;
                            s32 cy = (gy - sz + 0x200) / d;
                            s32 cr = 0x400 / d;
                            s32 cx = (gx - sz + 0x200) / d;
                            s32 cellIdx = cx + cy * cr;
                            Node **cellPtr = (Node **)((char *)frame.grid + cellIdx * 8);
                            Pool *pool = frame.mgr;
                            Node *tail = cellPtr[1];
                            void **slot = 0;
                            if (tail == 0 || tail->used + 1 > tail->capacity) {
                                Node *newNode = 0;
                                if (pool->used + 1 <= pool->capacity) {
                                    s32 u = pool->used;
                                    Node *nodes = pool->nodes;
                                    pool->used = u + 1;
                                    newNode = &nodes[u];
                                    newNode->used = 0;
                                    newNode->next = 0;
                                }
                                if (newNode != 0) {
                                    if (cellPtr[0] == 0) {
                                        cellPtr[0] = newNode;
                                    }
                                    if (cellPtr[1] != 0) {
                                        cellPtr[1]->next = newNode;
                                    }
                                    cellPtr[1] = newNode;
                                    newNode->next = 0;
                                    tail = cellPtr[1];
                                    {
                                        s32 u = tail->used;
                                        void *data = tail->data;
                                        tail->used = u + 1;
                                        slot = (void **)((char *)data + u * 4);
                                    }
                                }
                            } else {
                                s32 u = tail->used;
                                void *data = tail->data;
                                tail->used = u + 1;
                                slot = (void **)((char *)data + u * 4);
                            }
                            if (slot != 0) {
                                *slot = item;
                            }
                        }
                    }
                    frame.items = 0;
                    frame.itemCount = 0;
                    frame.itemCap = 0;
                }
            }
        }
    }

    {
        s32 fx, fy;
        for (fx = arg0 - 0x200; fx < 0x200; fx += denom) {
            for (fy = arg0 - 0x200; fy < 0x200; fy += denom) {
                void *record = findGridCell((s16)fx, (s16)fy, arg0);
                void *glist = lbl_8055FA80;
                s32 savedCount = ((s32 *)glist)[1];
                s32 sz = frame.sz;
                s32 d = sz * 2;
                s32 cy = (fy - sz + 0x200) / d;
                s32 cr = 0x400 / d;
                s32 cx = (fx - sz + 0x200) / d;
                s32 cellIdx = cx + cy * cr;
                Node *cellNode = *(Node **)((char *)frame.grid + cellIdx * 8);
                while (cellNode != 0) {
                    s32 used = cellNode->used;
                    s32 ii;
                    for (ii = 0; ii < used; ii++) {
                        void *item = ((void **)cellNode->data)[ii];
                        if (((u32 *)item)[2] != 2U || ((int (*)(void *))alwaysAcceptRecordFilter)(record) == 0) {
                            s32 flag = 0;
                            s32 gc;
                            void **arr;
                            glist = lbl_8055FA80;
                            gc = ((s32 *)glist)[1];
                            arr = ((void ***)glist)[0];
                            ((s32 *)glist)[1] = gc + 1;
                            arr[gc] = item;
                            if (((u32 *)item)[2] == 2U) {
                                void *obj = ((void *(*)(void))getGlobalParameters)();
                                if (((s32 (**)(void *, void *, s32))(*(void **)obj))[12](obj, lbl_8034AA90, 1) != 0) {
                                    flag = 1;
                                }
                            }
                            if (flag != 0) {
                                ((s32 *)record)[2] |= 0x800000;
                            }
                            if (((u32 *)item)[2] == 2U) {
                                ((s32 *)record)[2] |= 0x1000000;
                            }
                        }
                    }
                    cellNode = cellNode->next;
                }
                glist = lbl_8055FA80;
                {
                    s32 gc = ((s32 *)glist)[1];
                    void **arr = ((void ***)glist)[0];
                    ((s32 *)glist)[1] = gc + 1;
                    arr[gc] = 0;
                }
                ((void **)record)[0] = (char *)((void ***)lbl_8055FA80)[0] + savedCount * 4;
            }
        }
    }

    if (frame.mgr != 0) {
        Pool *m = frame.mgr;
        freeStoredBufferAndClear(m);
        if ((char *)m + 4 != 0) {
            freeArrayWithCallback((s32)m->nodeArray, (void (*)(void))destroyRenderEntryRecord);
            if ((char *)m + 4 != 0) {
                m->nodes = 0;
                m->used = 0;
                m->capacity = 0;
            }
        }
        fn_80128668(m);
    }
    if (frame.grid != 0) {
        freeNewArrayBlock((s32)frame.grid - 0x10);
    }
}
/* Frees the buffer pointer stored at offset 0 of the given object, if non-null, and clears it. */
/* Free the buffer stored at offset 0 of the object, if non-null, then clear the slot. */ void freeStoredBufferAndClear(void *object) {
    void *buf = *(void **)object;
    if (buf != NULL) {
        freeNewArrayBlock(buf);
        *(void **)object = NULL;
    }
}

/* Return the racing-line RoadObject's grid Y coordinate: the signed short at +0x18
   (companion to getRoadObjectGridX, the grid X at +0x14). */
int getRoadObjectGridY(void *roadObject) {
    return (short)((int *)roadObject)[6];
}

extern short gridCellSizeTable[];
#pragma push
#pragma scheduling invalid_target
/* Look up a power-of-two cell size for a signed grid coordinate: bias by 0x200 so it is
   nonnegative, wrap to 0..31, then read the lowest-set-bit table gridCellSizeTable. */
/* Returns the road grid cell size for a signed grid coordinate: bias by 0x200 so it is nonnegative, wrap to 0..31, then read the lowest-set-bit cell-size table. */ int gridCellSizeForCoord(int coord) {
    short cellIndex;
    cellIndex = coord + 0x200;
    cellIndex %= 32;
    return gridCellSizeTable[cellIndex];
}
#pragma scheduling on
#pragma pop
/* Return the road object's grid X coordinate (signed short at +0x14); companion to getRoadObjectGridY at +0x18. */
short getRoadObjectGridX(void *roadObject) {
    return (short)((int *)roadObject)[5];
}

/* Identity stub for the road-grid builder: the kind==2 (grid-coords) path calls it
 * through a void*(*)(void*) cast and it leaves the node pointer in r3 untouched, so the
 * grid-coord reads see the same node that was passed in. */
void identityGridNodeSelector(void) {}

#pragma scheduling invalid_target
/* Insert a road object into the spatial-hash grid cell covering (gridX, gridY): compute the
   cell from the frame's cell size, append the object pointer to that cell's node chain,
   and take a fresh node from the frame's pool when the tail node's item buffer is full. */
void insertRoadObjectIntoGrid(void *frame, s32 object, s32 gridX, s32 gridY)
{
  typedef struct Node
  {
    s32 *data;
    volatile s32 used;
    s32 capacity;
    struct Node *next;
  } Node;
  typedef struct Pool
  {
    void *itemBuf;
    Node *nodes;
    volatile s32 used;
    s32 capacity;
  } Pool;
  Pool *pool;
  s32 denom;
  s32 y;
  s32 rows;
  s32 x;
  s32 index;
  s32 item;
  s32 used;
  s32 size;
  Node **cell;
  Node *node;
  Node *new_node;
  Node *tail;
  s32 *data;
  s32 *slot;
  size = *((s16 *) frame);
  pool = *((Pool **) (((char *) frame) + 0xC));
  denom = size * 2;
  y = ((gridY - size) + 0x200) / denom;
  rows = 0x400 / denom;
  x = ((gridX - size) + 0x200) / denom;
  index = x + (y * rows);
  cell = (Node **) (((char *) (*((void **) (((char *) frame) + 4)))) + (index * 8));
  node = cell[1];
  slot = 0;
  data = tail->data;
  if ((node == 0) || ((node->used + 1) > node->capacity))
  {
    node = 0;
    if ((pool->used + 1) <= pool->capacity)
    {
      new_node = &pool->nodes[pool->used++];
      node = new_node;
      node->used = 0;
      node->next = 0;
    }
    if (node != 0)
    {
      if (cell[0] == 0)
      {
        cell[0] = node;
      }
      if (cell[1] != 0)
      {
        cell[1]->next = node;
      }
      cell[1] = node;
      node->next = 0;
      tail = cell[1];
      item = tail->used;
      data = tail->data;
      slot = data + item;
      tail->used = item + 1;
    }
  }
  else
  {
    tail = node;
    item = tail->used;
    data = tail->data;
    slot = data + item;
    tail->used = item + 1;
  }
  if (slot != 0)
  {
    *slot = object;
  }
}
extern double ceil(double);
// Returns ceil(value): the smallest integer greater than or equal to value.
/* Return ceil(value): the smallest integer greater than or equal to value. */ float ceilFloat(float value) {
    return ceil(value);
}

// Reads a node's 2D float bounds into min (+0x14/+0x18) and max (+0x1C/+0x20).
/* Read a road-grid object's 2D float bounds into min (+0x14/+0x18) and max (+0x1C/+0x20). */ void readRoadObjectBounds(void *roadObject, float *min, float *max) {
    min[0] = *(float *)((char *)roadObject + 0x14);
    min[1] = *(float *)((char *)roadObject + 0x18);
    max[0] = *(float *)((char *)roadObject + 0x1C);
    max[1] = *(float *)((char *)roadObject + 0x20);
}

// No-op identity callback: invoked through its `void *(*)(void *)` cast at the
// call site, it leaves the node pointer in r3 untouched, so the bounds reader
// receives the very same node that was passed in.
/* Identity node-selector callback for the road-grid builder: readRoadObjectBounds calls it through a void*(*)(void*) cast and it leaves the node pointer in r3 untouched, so the bounds reader uses the node passed in. */ void identityNodeSelector(void) {
}

/* Return the kind discriminator at offset 0x8 of a road-object node; callers switch on it (0/1 use object bounds, 2 uses grid coords). */
s32 getRoadObjectKind(void *node) { return ((s32 *)node)[2]; }

/* Resets the three 32-bit fields of a container to zero and, when shouldFree
 * is positive, frees the container itself. */
/* Element destructor for the render-entry cache: zeroes the record's three header words and frees it (ring id 3) when shouldFree > 0. */ void *destroyRenderEntryRecord(void *record, s32 shouldFree) {
    if (record != 0) {
        if (record != 0) {
            *(s32 *)record = 0;
            *((s32 *)record + 1) = 0;
            *((s32 *)record + 2) = 0;
        }
        if (shouldFree > 0)
            fn_80128668(record);
    }
    return record;
}

/* Zeroes the three 32-bit fields of a record; used as the clear callback when
 * allocating the game manager's 0x10-byte records. */
/* Element constructor for the record manager's 0x10-byte Record entries: zeroes the record's three 32-bit header words. */ void clearRenderEntryRecord(void *container) {
    ((int *)container)[0] = 0;
    ((int *)container)[2] = 0;
    ((int *)container)[1] = 0;
}

/* Zeroes the two 32-bit fields of an 8-byte grid cell; used as the clear callback for the spatial grid. */
/* Clear callback for the spatial grid: zeroes the two 32-bit fields of an 8-byte grid cell. */ void clearGridCell(void *cell) {
    ((int *)cell)[1] = 0;
    ((int *)cell)[0] = 0;
}

/* qsort comparator: order records by the key at index 2 (byte offset 8);
 * returns the difference of the two keys, as qsort expects. */
/* qsort comparator: order records by the key at index 2 (byte offset 8); returns the difference of the two keys, as qsort expects. */ int compareRenderEntryKey(int **recordA, int **recordB) {
    return (*recordA)[2] - (*recordB)[2];
}

#pragma push
#pragma scheduling 603
#pragma cplusplus on
extern "C" void *memset(void *, int, unsigned long);
extern "C" void fn_802B9B68(void)
{
  struct Data {
    int pad[4];
  };
  struct Record {
    Data *data;
    int used;
    int capacity;
    void *pad;
  };
  struct Manager {
    Data *pool;
    Record *records;
    int index;
    int count;
    Record *allocation;
  };
  typedef void *(*AllocArray)(void *, void (*)(void *), void *(*)(void *, s32), int, int);

  char *base = lbl_8034A990;
  Manager *manager;
  registerDebugCounter(base + 0xC, &gRenderedTriangleCount);
  registerDebugCounter(base + 0x18, &gRenderRecordCount);
  memset(sRenderEntryCache, 0, 0x10);
  manager = (0, (Manager *) operatorNew(0x14, base + 0x24));
  if (manager != 0)
  {
    Record *records = (Record *) ((AllocArray) constructNewArray)(
        ((void *(*)(int, void *)) operatorNewArray)(0x5010, &lbl_8055CEF0),
        constructRecordManagerRecord, destroyRecordManagerRecord, 0x10, 0x500);
    manager->records = records;
    manager->count = 0x500;
    manager->index = 0;
    manager->allocation = records;
    manager->pool = (Data *) ((void *(*)(int, void *)) operatorNewArray)(manager->count * 0x10, lbl_8034AA1C);
    for (int i = 0; i < manager->count; i++)
    {
      Data *block = &manager->pool[i];
      Record *n = manager->records;
      int idx = manager->index++;
      n[idx].data = block;
      n[idx].capacity = 4;
      n[idx].used = 0;
    }
    manager->index = 0;
  }
  gRecordManager = manager;
  gTreeShadowListPool = 0;
  lbl_8055FA78 = 0;
}
#pragma cplusplus off
#pragma pop
/* Resets the three 32-bit fields of a container to zero and, when shouldFree
 * is positive, frees the container itself. */
/* Record destructor for the record manager: zero the record's 3-word header and free the record when shouldFree is set. */ void *destroyRecordManagerRecord(void *object, s32 shouldFree) {
    if (object != 0) {
        if (object != 0) {
            *(s32 *)object = 0;
            *((s32 *)object + 1) = 0;
            *((s32 *)object + 2) = 0;
        }
        if (shouldFree > 0)
            fn_80128668(object);
    }
    return object;
}

/* Pool element constructor: zero the three 32-bit fields of a 0x10-byte container. */
/* Element constructor for the record manager's 0x10-byte Record entries: zeroes the record's three 32-bit header words. */ void constructRecordManagerRecord(void *container) {
    ((int *)container)[0] = 0;
    ((int *)container)[2] = 0;
    ((int *)container)[1] = 0;
}

#pragma force_active on
void fn_802B9D08(void) {
    static int sBssHead[3];
    static struct { void **items; int count; char pad[0x50]; } sList1;
    static struct { void **items; int count; char pad[0x34]; } sList2;
    static char sCache[0x10];
    register void *node;
    register int offset;
    register long i;
    destroyTreeShadowListPool(&gTreeShadowListPool);
    destroyRoadObjectPool(&lbl_8055FA78);
    i = 0;
    offset = 0;
    while (i < sList1.count) {
        node = *(void **)((char *)sList1.items + offset);
        if (node) {
            int v;
            *(int *)((char *)node + 0x0C) = 0;
            v = *(int *)((char *)node + 4);
            if (v != -2) {
                ((int (*)(int))releaseTextureRef)(v);
            }
            fn_80128668(node);
        }
        offset += 4;
        i += 1;
    }
    sList1.count = 0;
    sList2.count = 0;
    destroyRenderEntry(&lbl_8055FA80);
    memset(sCache, 0, 0x10);
    destroyRecordManager(&gRecordManager);
}
/* Destroy the tree-shadow-list entry pool (*poolSlot), freeing its
   0x10-byte-cookie-prefixed entry array and the pool header itself. */
/* Destroy the tree-shadow-list entry pool pointed to by poolSlot, freeing its cookie-prefixed entry array and the pool header, then NULL the slot. */ void destroyTreeShadowListPool(void* poolSlot) {
    TreeShadowListPool* pool = *(TreeShadowListPool**)poolSlot;
    if (pool != NULL) {
        if (pool != NULL) {
            int itemArray = pool->itemArray;
            if (itemArray != 0) {
                Mem_freeArray(itemArray - 0x10);
            }
            if (pool != NULL) {
                pool->items = 0;
                pool->usedCount = 0;
                pool->capacity = 0;
            }
            Mem_freeObject(pool);
        }
        *(void**)poolSlot = NULL;
    }
}

/* Destroy the roadobject[] record pool (*poolSlot, e.g. gRoadObjectPool),
 * freeing its 0x10-byte-cookie-prefixed record array and the pool header itself. */
/* Destroy the roadobject record pool at *poolSlot: free its record array and header, then null the slot. */ void destroyRoadObjectPool(void* poolSlot) {
    RoadObjectPool* pool = *(RoadObjectPool**)poolSlot;
    if (pool != NULL) {
        if (pool != NULL) {
            int itemArray = pool->itemArray;
            if (itemArray != 0) {
                Mem_freeArray(itemArray - 0x10);
            }
            if (pool != NULL) {
                pool->items = 0;
                pool->usedCount = 0;
                pool->capacity = 0;
            }
            Mem_freeObject(pool);
        }
        *(void**)poolSlot = NULL;
    }
}

/* Destroy the object stored at `slot`: free its owned array field, clear its first three words, delete it, and clear the slot. */ void destroyRenderEntry(void *slot) {
    /* Destroys the object stored at *arg0: frees its owned array field,
       clears its first three words, frees the object, and clears the slot. */
    void *object = *(void **)slot;
    if (object != 0) {
        if (object != 0) {
            freeNewArrayBlock(((s32 *)object)[3]);
            if (object != 0) {
                ((s32 *)object)[0] = 0;
                ((s32 *)object)[1] = 0;
                ((s32 *)object)[2] = 0;
            }
            fn_80128668(object);
        }
        *(void **)slot = 0;
    }
}

#pragma push
#pragma opt_common_subs off
/* Shuts the record manager down: frees its slot pool, destroys the record array with freeArrayWithCallback (running the record destructor over every record and freeing the block), clears the bookkeeping, deletes the manager and leaves *managerSlot NULL. */ void destroyRecordManager(void **managerSlot) {
    /* Record manager built by fn_802B9B68 (the global at gRecordManager). */
    struct RecordManager {
        void *dataPool;    /* 0x00: 0x10 slot words per record */
        void *records;     /* 0x04: array of 0x10-byte records */
        int nextRecord;    /* 0x08: next free record */
        int count;         /* 0x0C: records in the array */
        void *recordArray; /* 0x10: the records block, owned by __vec_delete */
    };
    struct RecordManager *recordManager = (struct RecordManager *)*managerSlot;
    /* Shuts the record manager down: frees its slot pool, destroys the record
     * array with the MSL array helper freeArrayWithCallback (__vec_delete), which runs the
     * record destructor destroyRecordManagerRecord over every record and frees the block, then
     * clears the bookkeeping, frees the manager itself and leaves *managerSlot
     * NULL.  fn_802B9D08 calls it with &gRecordManager. */
    if (recordManager != 0) {
        if (recordManager != 0) {
            freeRecordManagerBuffer(recordManager);
            if ((char *)recordManager + 4 != 0) {
                freeArrayWithCallback((int)recordManager->recordArray, (void (*)(void))destroyRecordManagerRecord);
                if ((char *)recordManager + 4 != 0) {
                    recordManager->records = 0;
                    recordManager->nextRecord = 0;
                    recordManager->count = 0;
                }
            }
            fn_80128668(recordManager);
        }
        *managerSlot = 0;
    }
}
#pragma pop
/* Free the owned data buffer at offset 0 of the manager, if present, and clear the pointer. */
/* Free the buffer stored at offset 0 of the object, if non-null, then clear the slot. */ void freeRecordManagerBuffer(void *object) {
    void *buf = *(void **)object;
    if (buf != NULL) {
        freeNewArrayBlock(buf);
        *(void **)object = NULL;
    }
}

extern void *lbl_8055FA84;
/* Reset the racing-lines record counter that road-object and render-entry
 * registration bumps (fn_802BA010, fn_802BA580, fn_802BAA68). */
void resetRoadRecordCount(void) {
    #define s_recordCount lbl_8055FA84
    s_recordCount = 0;
    #undef s_recordCount
}

#pragma cplusplus on
extern "C" int KERNEL_GetTimeMs(void *);
extern "C" void constructPathFollower(void *);
extern "C" void setPathFollowerResource(void *, void *);
extern "C" void *getSceneCallbackSingleton(void);
extern "C" void *acquireRoadRecord(int);
extern "C" void *getNextRoadObjectExt(void *, void *);
extern "C" void *acquireRenderEntry(int, void *);
extern "C" void samplePathAtPackedPosition(void *, void *, int);
extern "C" void destroySubobject(void *, int);
extern "C" double mslSqrt(void *, void *, short, float, float, float);
extern "C" double fmodThunk(void *, float, double, float);
extern "C" void Abend_Log(void *, ...);
extern "C" void *lbl_8055FA78;
extern "C" void *lbl_8055FA84;
extern "C" char lbl_8034A9C0[];
extern "C" char s_tookMsFormat[];
extern "C" double lbl_80564CD0;
extern "C" float lbl_80564CCC, lbl_80564CC4, lbl_80564CD8;
extern void constructPathFollower(void *);
extern void setPathFollowerResource(void *, void *);
extern void *getSceneCallbackSingleton(void);
extern void *acquireRoadRecord(int);
extern void *getNextRoadObjectExt(void *, void *);
extern void *acquireRenderEntry(int, void *);
extern void samplePathAtPackedPosition(void *, void *, int);
extern void destroySubobject(void *, int);
extern double mslSqrt(void *, void *, short, float, float, float);
extern double fmodThunk(void *, float, double, float);
extern void *lbl_8055FA78;
extern char lbl_8034A9C0[];
extern char s_tookMsFormat[];
extern double lbl_80564CD0;
extern float lbl_80564CCC, lbl_80564CC4, lbl_80564CD8;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma ppc_psq_save off
extern "C" void fn_802BA010(void *arg0, int arg1) {
    struct Dummy {
        virtual void v0();
        virtual void *v1(int);
    };
    struct Vec2 {
        float x;
        float y;
    };
    struct SplineNode {
        Vec2 pos;
        Vec2 dir;
        int unk10;
        SplineNode *next;
        float segLen;
        float totalDist;
    };
    struct SplineHit {
        SplineNode *node;
        float t;
        int pad;
        void GetPos(Vec2 *out) const {
            SplineNode *n = node;
            out->x = n->pos.x + t * (n->next->pos.x - n->pos.x);
            out->y = n->pos.y + t * (n->next->pos.y - n->pos.y);
        }
        void GetDir(Vec2 *out) const {
            SplineNode *n = node;
            float f = t;
            float dx = n->dir.x + f * (n->next->dir.x - n->dir.x);
            out->x = dx;
            float dy = n->dir.y + f * (n->next->dir.y - n->dir.y);
            out->y = dy;
            float invLen = 1.0f / (float)((double (*)(double))mslSqrt)(dx * dx + dy * dy);
            out->x *= invLen;
            out->y *= invLen;
        }
        float GetDist() const {
            return node->totalDist + node->segLen * t;
        }
    };
    struct Follower {
        int f00, f04, f08, f0C, f10, f14, f18, f1C, f20, f24, f28, f2C, f30;
        Follower() { constructPathFollower(this); }
        ~Follower() { destroySubobject(this, -1); }
    };
    struct ScopedTimer {
        const char *name;
        int start;
        ScopedTimer(const char *n) {
            name = n;
            start = ((int (*)(void))KERNEL_GetTimeMs)();
        }
        ~ScopedTimer() {
            int elapsed = ((int (*)(void))KERNEL_GetTimeMs)() - start;
            if (elapsed > 500) {
                Abend_Log(s_tookMsFormat, name, elapsed);
            }
        }
    };
    struct RoadRecord {
        float scaleU;
        float scaleV;
    };
    struct RoadEntry {
        short item;
        short radius;
        int dist;
    };
    struct RoadLine {
        int unk00;
        int unk04;
        int count;
        int unk0C;
        float width;
        RoadEntry entries[1];
    };
    struct RoadObj {
        int unk00;
        int unk04;
        int state;
        unsigned char enabled;
        RoadObj *next;
        int item;
        int radius;
        Vec2 pos;
        Vec2 dir;
        float vOffset;
        RoadRecord *roadRecord;
        float transform[8];
        void Init(int it, int rad, RoadRecord *rr) {
            state = 2;
            item = it;
            radius = rad;
            roadRecord = rr;
        }
    };
    struct RoadPool {
        RoadObj *items;
        int usedCount;
        RoadObj *Alloc() {
            return &items[usedCount++];
        }
    };
    struct TexEntry {
        void *unk00;
        int unk04;
        int unk08;
        RoadObj *head;
    };

    ScopedTimer timer(lbl_8034A9C0);
    if (arg0 == 0) {
        arg0 = ((Dummy *)getSceneCallbackSingleton())->v1(0);
    }
    Follower follower;
    setPathFollowerResource(&follower, arg0);

    RoadObj *record;
    RoadEntry *entry;
    RoadRecord *buffer;
    RoadLine *current;
    int index;

    buffer = (RoadRecord *)acquireRoadRecord(arg1);
    current = (RoadLine *)getNextRoadObjectExt(arg0, 0);
    if (current != 0) {
        float w = current->width;
        buffer->scaleU = 1.0f / w;
        __repair_rows: {
            TexEntry *next = (TexEntry *)acquireRenderEntry(arg1, buffer);
            if (next != 0) {
                entry = current->entries;
                for (index = 0; index < current->count; index++, entry++) {
                    SplineHit hit;
                    samplePathAtPackedPosition(&hit, &follower, entry->dist);
                    record = ((RoadPool *)lbl_8055FA78)->Alloc();
                    record->Init(entry->item, entry->radius, buffer);

                    hit.GetPos(&record->pos);
                    hit.GetDir(&record->dir);
                    record->vOffset = (float)((double (*)(double, double))fmodThunk)(buffer->scaleV * hit.GetDist(), 1.0);

                    {
                        Vec2 pos = record->pos;
                        Vec2 dir = record->dir;
                        RoadRecord *rr = record->roadRecord;
                        float scaleU = rr->scaleU;
                        float scaleV = rr->scaleV;
                        float nx = -pos.x;
                        record->transform[0] = dir.y * scaleU;
                        record->transform[1] = 0.0f;
                        record->transform[2] = -dir.x * scaleU;
                        record->transform[3] = 0.5f + scaleU * (nx * dir.y + pos.y * dir.x);
                        record->transform[4] = dir.x * scaleV;
                        record->transform[5] = 0.0f;
                        record->transform[6] = dir.y * scaleV;
                        record->transform[7] = record->vOffset + scaleV * (nx * dir.x - pos.y * dir.y);
                    }

                    record->next = next->head;
                    next->head = record;
                    ++*(int *)&lbl_8055FA84;
                }
            }
            current = (RoadLine *)getNextRoadObjectExt(arg0, current);
        }
if (current != 0) goto __repair_rows;
    }
}
#pragma pop
extern "C" void initRoadObjectRecord(void *);
extern "C" char lbl_8034A9D0[];
extern "C" char lbl_8034A9E4[];
#pragma processor 750
#pragma scheduling invalid_target
extern "C" void buildFallbackRoadObjectList(void) {
    struct Dummy { virtual void v0(); virtual void *v1(int); };
    struct {
        char *name;
        int start;
        void **data;
        int count;
        int cap;
        void *buf[4];
    } s;
    void *first, *cur, *p, *off, *n, *entry, *buffer, *items;
    int i, k, total, obj, j;
    int elapsed;
    s.name = lbl_8034A9D0;
    s.start = KERNEL_GetTimeMs(lbl_8034A9D0);
    s.data = s.buf;
    s.cap = 4;
    s.count = 0;
    first = ((Dummy *)getSceneCallbackSingleton())->v1(0);
    cur = first;
    for (i = 0; s.count + 1 <= s.cap && i < 3;) {
        if (cur != 0) {
            void **dp = s.data;
            n = (void *)(s.count++);
            dp[(int)n] = cur;
        }
        i++;
        cur = ((Dummy *)getSceneCallbackSingleton())->v1(i);
        if (cur == first || cur == 0) break;
    }
    total = 0;
    for (k = 0, off = 0; k < s.count; off = (void *)((int)off + 4), k++) {
        obj = *(int *)((char *)s.data + (int)off);
        p = getNextRoadObjectExt((void *)obj, 0);
        if (p != 0) {
            do {
                total += *(int *)((char *)p + 8);
                p = getNextRoadObjectExt((void *)obj, p);
            } while (p != 0);
        }
    }
    entry = operatorNew(0x10, lbl_8034A9E4);
    if (entry != 0) {
        struct RoadObj { char pad[0x54]; };
        buffer = ((void *(*)(unsigned int, char *))operatorNewArray)(total * sizeof(RoadObj) + 0x10, lbl_8034A9E4);
        items = constructNewArray(buffer, (void *)initRoadObjectRecord, 0, sizeof(RoadObj), total);
        *(void **)entry = items;
        *(int *)((char *)entry + 8) = total;
        *(int *)((char *)entry + 4) = 0;
        *(void **)((char *)entry + 0xC) = items;
    }
    lbl_8055FA78 = entry;
    for (j = 0, off = 0; j < s.count; off = (void *)((int)off + 4), j++)
        fn_802BA010(*(void **)((char *)s.data + (int)off), j);
    s.data = 0;
    s.count = 0;
    s.cap = 0;
    elapsed = ((int (*)(void))KERNEL_GetTimeMs)() - s.start;
    if (elapsed > 0x1F4)
        Abend_Log(s_tookMsFormat, s.name, elapsed);
}
#pragma scheduling 750

#pragma cplusplus reset

/* __construct_array initializer: clear a roadobject[] record's two leading words, mark it free (state 3) and enabled. */ void initRoadObjectRecord(void *entry) {
    /* __construct_array initializer for one "roadobject[]" record: clears the two
       leading words, marks the record free (state 3) and enabled (byte at +0xC). */
    RoadObject *record = (RoadObject *)entry;
    record->unused04 = 0;
    record->unused00 = 0;
    record->state = 3;
    record->enabled = 1;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline on
#pragma push
#pragma scheduling 603
extern "C" void *fn_802BA580(void **arg0, void *arg1, float scale) {
    class Object { public:
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual char *name(void *);
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual unsigned long long value(void *);
    };
    extern int Abend_Panic(const char *, ...);
    extern int callWithCallback(void *, char *);
    extern int stricmp(const char *,const char *);
    extern void sharedNoopStub(void *);
    extern void copyXZComponents(void *, void *);
    extern void normalizeVector2(void *);
    extern void scaleVector2(void *, void *, float);
    extern void intVec3Copy(void *, void *);
    extern void *DrawList_getGlobalDrawDirection(void);
    extern void addScaledVec2(void *, void *, void *, float);
    extern void noopVec3ElementInit(void *);
    extern float getGroundHeightAndNormal(void *, float, float);
    extern float dotVec2(void *, void *);
    extern float remapRange(float,float,float,float,float);
    extern void rotateVector2D90(void *);
    extern void fn_802BA848(void *,void *,void *,void *);
    extern float lbl_80564CDC, lbl_80564CC4, lbl_80564CD8;
    extern float lbl_80564CE0, lbl_80564CE4, lbl_80564CE8, lbl_80564CCC;
    extern int lbl_8055CF04, lbl_8055CEF8, sXlteTypeTag;
    float j[3], h[3];
    union { unsigned long long bits; float v[2]; } value;
    float g[2], f[2], e[2], d[2], c[2], b[2], a[2];
    int *cand;
    int *entry;
    int index;
    char *name;
    char *result;
    int state;
    TreeShadowListPool *pool = (TreeShadowListPool *)gTreeShadowListPool;
    result = (char *)pool->items + pool->usedCount++ * 0x44;
    sharedNoopStub(a); sharedNoopStub(b); sharedNoopStub(c); sharedNoopStub(d);
    value.bits = ((Object *)arg0)->value(&lbl_8055CF04);
    scaleVector2(d,&value,scale);
    intVec3Copy(h,DrawList_getGlobalDrawDirection());
    sharedNoopStub(e);
    copyXZComponents(e,h);
    normalizeVector2(e);
    scaleVector2(b,e,d[1]);
    scaleVector2(c,e,d[0]);
    rotateVector2D90(c);
    addScaledVec2(a,arg1,c,lbl_80564CDC);
    sharedNoopStub(f);
    addScaledVec2(f,arg1,b,lbl_80564CC4);
    noopVec3ElementInit(j);
    {
        float diff = getGroundHeightAndNormal(j,f[0],f[1]);
        if (diff != lbl_80564CD8) {
            sharedNoopStub(g);
            copyXZComponents(g,j);
            scaleVector2(b,b,remapRange(lbl_80564CE0,lbl_80564CE4,lbl_80564CE8,lbl_80564CCC,dotVec2(g,e)));
        }
    }
    fn_802BA848(result,c,b,a);
    *(int *)(result+8)=1;
    name=((Object *)arg0)->name(&lbl_8055CEF8);
    for (index = 0; index < *(volatile int *)(sRenderEntryList + 4); index++) {
        cand = ((*(int ***)sRenderEntryList)[index]);
        if (stricmp((char *)cand[0], name) == 0) {
            entry = cand;
            goto found;
        }
    }
    {
        int **slot = &(*(int ***)sRenderEntryList)[(*(volatile int *)(sRenderEntryList + 4))++];
        entry = (int *)operatorNew(0x10, &sXlteTypeTag);
        if (entry) {
            entry[0] = (int)name;
            if ((signed char)*name) state = callWithCallback((void *)loadTextureFromPath, name);
            else state = -2;
            entry[1] = state;
            if (state == -2 && (signed char)*name) Abend_Panic((char *)&sXLFanEmitterTextureNotFoundMsg, name);
            entry[3] = 0;
            entry[2] = 999;
        }
        *slot = entry;
    }
found:
    *(int *)(result+16)=entry[3];
    entry[3]=(int)result;
    lbl_8055FA84=(void *)((int)lbl_8055FA84+1);
    return result;
}
#pragma pop
extern f32 lbl_80564CCC, lbl_80564CD8, lbl_80564CEC;
extern "C" f32 lbl_80564CCC, lbl_80564CD8, lbl_80564CEC;
extern "C" void fn_802BA848(f32 *out, const f32 *a, const f32 *b, const f32 *c)
{
  f32 k1 = lbl_80564CEC;
  f32 x0 = b[0];
  f32 y1 = a[1];
  f32 y0 = a[0];
  f32 x1 = b[1];
  f32 z0 = c[0];
  f32 d = (y0 * x1) - (x0 * y1);
  f32 z1 = c[1];
  f32 lo = x0 + z0;
  f32 hi = x0 + (z0 + y0);
  f32 u;
  f32 v;
  f32 w;
  f32 q;
  f32 t;
  f32 v5;
  f32 n_lo;
f32 __repair_n_lo_1;
  f32 n_hi;
  f32 one = lbl_80564CD8;
  f32 temp;
  f32 temp2;
  out[10] = one;
  u = y0 / ((double) d);
  ;
  t = k1 * one;
  f32 cc = lbl_80564CCC;
  out[11] = (-x0) / d;
  out[14] = t;
  q = x1 / d;
  
  out[9] = q;
  out[13] = (w = (-y1) / d) * k1;
  out[15] = k1 * u;
  out[12] = -((z0 * q) + (z1 * ((-x0) / d)));
  temp2 = (f32) ((0, -((double) ((z1 * u) + (z0 * w)))));
  out[16] = (temp2 * k1) + cc;
  lo = (lo < hi) ? (lo) : (hi);
  hi = c[0] + a[0];
  lo = (hi < lo) ? (hi) : (lo);
  hi = c[0];
  v5 = (hi < lo) ? (hi) : (lo);
  n_hi = b[1] + (c[1] + a[1]);
  n_lo = c[1] + b[1];
  out[5] = v5;
  lo = n_lo;
  if (1)
  {
    hi = n_hi;
    lo = (lo < hi) ? (lo) : (hi);
    hi = c[1] + a[1];
    lo = (hi < lo) ? (hi) : (lo);
    hi = c[1];
    v5 = (hi < lo) ? (hi) : (lo);
    n_hi = b[0] + (c[0] + a[0]);
    __repair_n_lo_1 = c[0] + b[0];
    out[6] = v5;
    lo = __repair_n_lo_1;
    hi = n_hi;
    lo = (lo > hi) ? (lo) : (hi);
    hi = c[0] + a[0];
    lo = (hi > lo) ? (hi) : (lo);
    hi = c[0];
    v5 = (hi > lo) ? (hi) : (lo);
    n_hi = b[1] + (c[1] + a[1]);
    n_lo = c[1] + b[1];
    out[7] = v5;
    lo = n_lo;
    hi = n_hi;
    lo = (lo > hi) ? (lo) : (hi);
  }
  
  lo = ((c[1] + a[1]) > lo) ? ((c[1] + a[1])) : (lo);
  hi = c[1];
  out[8] = (hi > lo) ? (hi) : (lo);
}

#pragma cplusplus reset
#pragma pop

/* Rotate a 2D float vector 90 degrees in place: (x, y) becomes (y, -x). */ void rotateVector2D90(void *vec) {
    /* Rotate a 2D float vector 90 degrees in place: (x, y) becomes (y, -x). */
    float x = *(float *)vec;
    float y = *((float *)vec + 1);
    *(float *)vec = y;
    *((float *)vec + 1) = -x;
}

#pragma cplusplus on
#pragma dont_inline on
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void rotateVector2D(void *, float);
extern "C" float degAngleToRadians(float);
extern "C" void *fn_802BAA68(void **arg0, char *arg1) {
    class Object { public:
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual char *name(void *);
        virtual void v4(); virtual void v5();
        virtual int v6(void *, int);
        virtual void v7();
        virtual float v8(void *, float);
        virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual unsigned long long value(void *);
    };
    extern int Abend_Panic(const char *, ...);
    extern int stricmp(const char *,const char *);
    extern int callWithCallback(void *, char *);
    extern void sharedNoopStub(void *);
    extern void normalizeVector2(void *);
    extern void copyXZComponents(void *, void *);
    extern void scaleVector2(void *, void *, float);
    extern void addScaledVec2(void *, void *, void *, float);
    extern void copyWordPair(void *, void *);
    extern float lbl_80564CDC, lbl_80564CD8, lbl_80564CEC;
    extern int lbl_8055CF10, lbl_8055CF0C, lbl_8055CEF8, sXlteTypeTag;
    union { unsigned long long bits; float v[2]; } value;
    float e[2], c[2], b[2], a[2];
    int index;
    int *entry;
    int *cand;
    char *name;
    char *result;
    int state;
    long extra;
    register float angle;
    register float k;
    TreeShadowListPool *pool = (TreeShadowListPool *)gTreeShadowListPool;
    result = (char *)pool->items + pool->usedCount++ * 0x44;
    sharedNoopStub(a); sharedNoopStub(b); sharedNoopStub(c);
    copyXZComponents(b, arg1 + 0x18);
    normalizeVector2(b);
    copyXZComponents(c, arg1);
    normalizeVector2(c);
    copyXZComponents(a, arg1 + 0x24);
    value.bits = ((Object *)arg0)->value(&lbl_8055CF10);
    copyWordPair(e, &value);
    scaleVector2(b, b, e[1]);
    scaleVector2(c, c, e[1]);
    k = lbl_80564CEC;
    angle = degAngleToRadians(k * ((Object *)arg0)->v8(&lbl_8055CF0C, lbl_80564CD8));
    rotateVector2D(b, angle);
    rotateVector2D(c, angle);
    addScaledVec2(a, a, c, lbl_80564CDC);
    addScaledVec2(a, a, b, lbl_80564CDC);
    fn_802BA848((float *)result, c, b, a);
    *(int *)(result+8) = 0;
    name = ((Object *)arg0)->name(&lbl_8055CEF8);
    extra = ((Object *)arg0)->v6(&lbl_8055CEE4, 0x378);
    for (index = 0; index < *(volatile int *)(sRenderEntryList + 4); index++) {
        cand = (*(int ***)sRenderEntryList)[index];
        if (stricmp((char *)cand[0], name) == 0) {
            entry = cand;
            goto found;
        }
    }
    {
        int count = (*(volatile int *)(sRenderEntryList + 4))++;
        int byteOff = count << 2;
        char *items = *(char **)sRenderEntryList;
        entry = (int *)operatorNew(0x10, &sXlteTypeTag);
        if (entry) {
            entry[0] = (int)name;
            if ((signed char)*name) state = callWithCallback((void *)loadTextureFromPath, name);
            else state = -2;
            entry[1] = state;
            if (state == -2 && (signed char)*name) Abend_Panic((char *)&sXLFanEmitterTextureNotFoundMsg, name);
            entry[3] = 0;
            entry[2] = extra;
        }
        *(int **)(items + byteOff) = entry;
    }
found:
    *(int *)(result+16) = entry[3];
    entry[3] = (int)result;
    lbl_8055FA84 = (void *)((int)lbl_8055FA84 + 1);
    return result;
}
#pragma pop
#pragma cplusplus reset

#pragma push
#pragma processor 750
/* Rotate a 2D vector in place by angle radians: (x, y) -> (x*cos - y*sin, x*sin + y*cos). */ void rotateVector2D(void *vec, float angle) {
    float cosine;
    register float oldX;
    float sine;
    float *vector = (float *)vec;

    /* Rotate the 2D vector in place by angle (radians): (x, y) -> (x*c - y*s, x*s + y*c). */
    oldX = vector[0];
    cosine = (float)cos(angle);
    sine = (float)sin(angle);
    vector[0] = vector[0] * cosine - vector[1] * sine;
    vector[1] = oldX * sine + vector[1] * cosine;
}
#pragma pop
int fn_80128668(void *);
int freeNewArrayBlock(int);
double cos(double);
double sin(double);
extern float lbl_80564CF0;
/* Convert an angle in degrees to radians (pi/180); callers feed the result to
 * the sin/cos rotation in rotateVector2D. */
float degAngleToRadians(float degrees) {
    #define DEG_TO_RAD lbl_80564CF0
    return DEG_TO_RAD * degrees;
    #undef DEG_TO_RAD
}

#pragma cplusplus on
extern "C" void initTreeShadowListEntry(void *);
/* Allocate the tree-shadow-list pool: a 0x10-byte TreeShadowListPool header plus entryCount
 * initialized 0x44-byte entries (constructed by initTreeShadowListEntry), tagged "treeshdwlst". */
extern "C" void createTreeShadowListPool(s32 entryCount) {
    void *pool = operatorNew(0x10, lbl_8034A9F4);
    if (pool != 0) {
        void *buffer = ((void *(*)(int, void *))operatorNewArray)(entryCount * 0x44 + 0x10, lbl_8034A9F4);
        void *items = constructNewArray(buffer, initTreeShadowListEntry, 0, 0x44, entryCount);
        *(void **)pool = items;
        *(s32 *)((char *)pool + 8) = entryCount;
        *(s32 *)((char *)pool + 4) = 0;
        *(void **)((char *)pool + 0xC) = items;
    }
    gTreeShadowListPool = pool;
}
#pragma cplusplus reset

/* __construct_array initializer: clear a fresh entry's two leading words, mark it
 * free (state 3) and enabled (byte at +0xC). */
void initTreeShadowListEntry(void *entry) {
    TreeShadowListEntry *record = (TreeShadowListEntry *)entry;
    record->unused04 = 0;
    record->unused00 = 0;
    record->state = 3;
    record->enabled = 1;
}

extern char lbl_8034AA00[];
extern char lbl_8034AA10[];
extern int lbl_8055CEF0;
extern void *lbl_8055FA80;
extern int KERNEL_GetTimeMs(void *);
extern void fn_802B9108(short);
extern void shrinkRingBlock(void *, int);
extern void qsortWrapper(void *, void *, int, int (**)(int **, int **));
extern void Abend_Log(void *, ...);
/* Build the global object-grid pool (lbl_8055FA80, "gpobject"): size it for
   4..64 cell grids over 1024 units, allocate the slot buffer, run fn_802B9108
   for each grid size to populate it, trim unused slots, sort the object list
   in sRenderEntryList, and warn if "XLEndAddObjects" took over 500 ms.
   The scheduling pragma below is load-bearing: without it the code drops to 90.6%. */
void initObjectGridPool(void) {
    #pragma scheduling invalid_target
    int total;
    volatile int start;
    int n;
    void *table;
    void *items;
    char * volatile name; /* lbl_8034AA00 "XLEndAddObjects" */
    char *allocationName; /* lbl_8034AA10 "gpobject" */
    short listSize;
    short passSize;
    int elapsed;
    name = (char *)&lbl_8034AA00;
    start = KERNEL_GetTimeMs((char *)&lbl_8034AA00);
    total = 0;
    for (passSize = 4; passSize <= 0x40; passSize *= 2) {
        total += (0x400 / (passSize * 2)) * (0x400 / (passSize * 2)) * 5;
    }
    allocationName = (char *)&lbl_8034AA10;
    table = operatorNew(0x10, allocationName);
    if (table != 0) {
        items = ((void *(*)(int, void *))operatorNewArray)(total * 4, &lbl_8055CEF0);
        ((void **)table)[0] = items;
        ((int *)table)[2] = total;
        ((int *)table)[1] = 0;
        ((void **)table)[3] = items;
    }
    lbl_8055FA80 = table;
    for (listSize = 4; listSize <= 0x40; listSize *= 2)
        fn_802B9108(listSize);
    table = lbl_8055FA80;
    if (((int *)table)[1] < ((int *)table)[2]) {
        n = ((int *)table)[2] - ((int *)table)[1];
        shrinkRingBlock(((void **)table)[3], n * 4);
        ((int *)table)[2] = ((int *)table)[1];
    }
    qsortWrapper(*(void **)sRenderEntryList, *((void **)sRenderEntryList + 1), 4,
                (int (**)(int **, int **))compareRenderEntryKey);
    elapsed = ((int (*)(void))KERNEL_GetTimeMs)() - start;
    if (elapsed > 0x1F4)
        Abend_Log(&s_tookMsFormat, name, elapsed);
}

typedef signed char s8;
/* Store value into the single-byte state/enable flag at offset +0xC of a
 * pooled object (road pieces, gems and list-node owners all use this byte). */
/* Stores value into the state/enable flag byte at +0xC of a pooled object. */ void setPooledObjectFlag(void* object, s8 value) {
    ((s8*)object)[0xC] = value;
}

#pragma push
#pragma scheduling invalid_target
void resetRenderStatistics(void) {
    /* Clear the frame's triangle/record counters, walk every render entry's node
     * chain, and restart the record manager's next-record index. */
    void **entries = *(void ** volatile *)sRenderEntryList;
    int count = *(volatile int *)(sRenderEntryList + 4);
    RenderNode *node;
    gRenderedTriangleCount = 0;
    gRenderRecordCount = 0;
    while (count > 0) {
        node = ((RenderEntry *)*entries)->nodes;
        while (node != 0)
            node = node->next;
        entries++;
        count--;
    }
    *(int *)((char *)gRecordManager + 8) = 0;
}
#pragma scheduling on
#pragma pop
#pragma push
#pragma always_inline on
static inline int *fn_802BAFF8_allocSlot(void *entry) {
    void *queue = *(void **)((char *)entry + 4);
    int *slot = 0;
    void *pool = *(void * volatile *)&gRecordManager;
    int count;
    if (queue == 0 || *(volatile int *)((char *)queue + 4) + 1 > *(volatile int *)((char *)queue + 8)) {
        void *node = 0;
        if (*(volatile int *)((char *)pool + 8) + 1 <= *(volatile int *)((char *)pool + 0xC)) {
            node = (char *)*(void **)((char *)pool + 4) + (*(volatile int *)((char *)pool + 8))++ * 0x10;
            *(int *)((char *)node + 4) = 0;
            *(int *)((char *)node + 0xC) = 0;
        }
        if (node != 0) {
            if (*(void **)entry == 0)
                *(void **)entry = node;
            queue = *(void **)((char *)entry + 4);
            if (queue != 0)
                *(void **)((char *)queue + 0xC) = node;
            *(void **)((char *)entry + 4) = node;
            *(void **)((char *)node + 0xC) = 0;
            queue = *(void **)((char *)entry + 4);
            count = *(int *)((char *)queue + 4);
            slot = (int *)(*(int *)queue + count * 4);
            *(int *)((char *)queue + 4) = count + 1;
        }
    } else {
        count = *(int *)((char *)queue + 4);
        slot = (int *)(*(int *)queue + count * 4);
        *(int *)((char *)queue + 4) = count + 1;
    }
    return slot;
}
#pragma pop
void fn_802BAFF8(void ***arg0, int *arg1) {
    int zero = 0;
    arg0 = (void ***)*arg0;
    while (*(void **)arg0 != 0) {
        void *entry = *(void **)arg0;
        void *queue = *(void **)((char *)entry + 4);
        int *slot = 0;
        void *pool = *(void * volatile *)&gRecordManager;
        unsigned int count;
        if (queue == 0 || *(volatile int *)((char *)queue + 4) + 1 > *(volatile int *)((char *)queue + 8)) {
            void *node = 0;
            if (*(volatile int *)((char *)pool + 8) + 1 <= *(volatile int *)((char *)pool + 0xC)) {
                node = (char *)*(void **)((char *)pool + 4) + (*(volatile int *)((char *)pool + 8))++ * 0x10;
                *(int *)((char *)node + 4) = zero;
                *(int *)((char *)node + 0xC) = zero;
            }
            if (node != 0) {
                if (*(void **)entry == 0)
                    *(void **)entry = node;
                queue = *(void **)((char *)entry + 4);
                if (queue != 0)
                    *(void **)((char *)queue + 0xC) = node;
                *(void **)((char *)entry + 4) = node;
                *(void **)((char *)node + 0xC) = (void *)zero;
                queue = *(void **)((char *)entry + 4);
                count = *(int *)((char *)queue + 4);
                slot = (int *)(*(int *)queue + count * 4);
                *(int *)((char *)queue + 4) = count + 1;
            }
        } else {
            count = *(int *)((char *)queue + 4);
            slot = (int *)(*(int *)queue + count * 4);
            *(int *)((char *)queue + 4) = count + 1;
        }
        if (slot != 0) {
            *slot = *arg1;
            gRenderRecordCount++;
        }
        arg0 = (void ***)((char *)arg0 + 4);
    }
}

#pragma scheduling invalid_target
#pragma push
#pragma use_lmw_stmw off
unsigned int fn_802BB0FC(int a, int b)
{
  int i;
  int i_arm;
  int off;
  RenderEntry *entry;
  RenderNode *node;
  RenderBatch *batch;
  int j;
  int v;
  u16 **items;
  RenderMatrix matrix;
  for (off = 0, i = 0; i < (*((s32 *) (sRenderEntryList + 4))); i++, off += 4)
  {
    if (batch || node->batches)
    {
      entry = *((RenderEntry **) ((*((char **) sRenderEntryList)) + off));
    }
    else
    {
      entry = *((RenderEntry **) ((*((char **) sRenderEntryList)) + off));
    }
    if (entry->kind != 999)
    {
      continue;
    }
    node = entry->nodes;
    if (node == 0)
    {
      continue;
    }
    if (entry->state == (-2))
    {
      goto clear_nodes;
    }
    switch (node->type)
    {
      case 0:

      case 1:
      {
        DrawList_ResetAndBeginMode2();
        cpulightResetGxCacheThunk();
        node = entry->nodes;
        while (node)
        {
          if (node->batches != 0)
          {
            if (node->enabled)
            {
              ((void (*)(int, void *)) gxLoadTexMtx)(0, ((char *) node) + 0x24);
              batch = node->batches;
              do
              {
                for (j = 0; j < batch->count; j++)
                {
                  items = batch->items;
                  drawCpuLightIndexedMode0(a, b, items[j], (*items[j]) + 1);
                  i_arm = (v = (*items[j]) - 1) & (~(v >> 31)); gRenderedTriangleCount += i_arm;
                }

                batch = batch->next;
              }
              while (batch);
            }
            node->count = 0;
            node->batches = 0;
          }
          node = node->next;
        }

        cpulightInvalidatePositionArrayThunk();
        DrawList_RestoreNormalMode();
        break;
      }

      case 2:
      {
        getSwlMapTextureSlot();
        DrawList_ResetAndBeginMode2();
        cpulightResetGxCacheTexThunk();
        bindTextureSlotToUnit(entry->state, 1);
        bindTextureSlotToUnit(((int (*)(void)) getRoadOpacityTexHandle)(), 2);
        matrix = *((RenderMatrix *) lbl_802FAB40);
        ((void (*)(int, void *)) gxLoadTexMtx)(2, &matrix);
        node = entry->nodes;
        while (node)
        {
          if (node->batches)
          {
            ((void (*)(int, void *)) gxLoadTexMtx)(0, ((char *) node) + 0x34);
            batch = node->batches;
            do
            {
              for (j = 0; j < batch->count; j++)
              {
                items = batch->items;
                drawCpuLightIndexedMode1(a, b, items[j], (*items[j]) + 1);
                gRenderedTriangleCount += (0, (v = (*items[j]) - 1) & (~(v >> 31)));
              }

              batch = batch->next;
            }
            while (batch);
            node->count = 0;
            node->batches = 0;
          }
          node = node->next;
        }

        bindTextureSlotToUnit(-1, 1);
        bindTextureSlotToUnit(-1, 2);
        cpulightInvalidatePositionArrayThunk2();
        DrawList_RestoreNormalMode();
        break;
      }

    }

    continue;
    clear_nodes:
    while (node)
    {
      node->count = 0;
      node->batches = 0;
      node = node->next;
    }


  }

}
#pragma push
#pragma scheduling on
volatile unsigned short fn_802BB3B8(unsigned int a, int b)
{
  int i;
  int i_arm;
  int off;
  RenderEntry *entry;
  RenderNode *node;
  RenderBatch *batch;
  int j;
  int v;
  u16 **items;
  RenderMatrix matrix;
  int zero = 0;
  for (i = 0, off = 0; i < (*((s32 *) (sRenderEntryList + 4))); i++, off += 4)
  {
    if (batch)
    {
      entry = *((RenderEntry **) ((*((char **) sRenderEntryList)) + off));
    }
    else
    {
      entry = *((RenderEntry **) ((*((char **) sRenderEntryList)) + off));
    }
    if (entry->kind == 999)
    {
      continue;
    }
    node = entry->nodes;
    if (!node)
    {
      continue;
    }
    if (entry->state == (-2))
    {
      goto clear_nodes;
    }
    switch (node->type)
    {
      case 0:

      case 1:
      {
        DrawList_ResetAndBeginMode2();
        cpulightResetGxCacheThunk();
        node = entry->nodes;
        while (node)
        {
          if (node->batches)
          {
            if (node->enabled)
            {
              ((void (*)(int, void *)) gxLoadTexMtx)(0, ((char *) node) + 0x24);
              batch = node->batches;
              do
              {
                for (j = 0; j < batch->count; j++)
                {
                  items = batch->items;
                  drawCpuLightIndexedMode0(a, b, items[j], (*items[j]) + 1);
                  i_arm = (v = (*items[j]) - 1) & (~(v >> 31)); gRenderedTriangleCount += i_arm;
                }

                batch = batch->next;
              }
              while (batch);
            }
            node->count = zero;
            node->batches = (RenderBatch *) zero;
          }
          node = node->next;
        }

        cpulightInvalidatePositionArrayThunk();
        DrawList_RestoreNormalMode();
        break;
      }

      case 2:
      {
        getSwlMapTextureSlot();
        DrawList_ResetAndBeginMode2();
        cpulightResetGxCacheTexThunk();
        bindTextureSlotToUnit(entry->state, 1);
        bindTextureSlotToUnit(((int (*)(void)) getRoadOpacityTexHandle)(), 2);
        matrix = *((RenderMatrix *) lbl_802FAB40);
        ((void (*)(int, void *)) gxLoadTexMtx)(2, &matrix);
        node = entry->nodes;
        while (node)
        {
          if (node->batches)
          {
            ((void (*)(int, void *)) gxLoadTexMtx)(0, ((char *) node) + 0x34);
            batch = node->batches;
            do
            {
              for (j = 0; j < batch->count; j++)
              {
                items = batch->items;
                drawCpuLightIndexedMode1(a, b, items[j], (*items[j]) + 1);
                gRenderedTriangleCount += (0, (v = (*items[j]) - 1) & (~(v >> 31)));
              }

              batch = batch->next;
            }
            while (batch);
            node->count = zero;
            node->batches = (RenderBatch *) zero;
          }
          node = node->next;
        }

        bindTextureSlotToUnit(-1, 1);
        bindTextureSlotToUnit(-1, 2);
        cpulightInvalidatePositionArrayThunk2();
        DrawList_RestoreNormalMode();
        break;
      }

    }

    continue;
    clear_nodes:
    while (node)
    {
      node->count = zero;
      node->batches = (RenderBatch *) zero;
      node = node->next;
    }


  }

}
#pragma pop

extern int sRenderEntryCache[];
extern char lbl_8034AA50[];
extern int callWithCallback(void *, char *);
extern int releaseTextureRef(void);
extern int Abend_Panic(const char *, ...);
extern int stricmp(const char *, const char *);
extern int loadTextureFromPath(int);
#pragma push
#pragma scheduling invalid_target
void fn_802BB674(char *arg0, int arg1) {
    struct Entry { char *name; int state; };
    struct Entry *entry = ((struct Entry **)sRenderEntryCache)[arg1];
    if (entry != 0 && stricmp(entry->name, arg0) != 0) {
        int result;
        if (entry->state != -2) {
            ((void (*)(int))releaseTextureRef)(entry->state);
        }
        {
            char first = *arg0;
            result = -2;
            if (first != 0) {
                result = callWithCallback(loadTextureFromPath, arg0);
            }
            entry->state = result;
        }
        entry->name = arg0;
        if (result == -2 && *(volatile signed char *)entry->name != 0) {
            Abend_Panic(lbl_8034AA50);
        }
    }
}

