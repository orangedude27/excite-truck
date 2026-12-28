// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef int s32;
#pragma push
#pragma cplusplus on
class ParticleConfig {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual const char *getText(const char *);
    virtual void v4();
    virtual void v5();
    virtual int getInt(const char *, int);
    virtual void v6();
    virtual float getFloat(const char *, float);
    virtual void v8();
    virtual int getBool(const char *, int);
};
#pragma pop
extern void *operatorNew(int, const char *);
extern void boundedSprintf(char *, int, const char *, ...);
extern void initMaterialList(void *);
extern void **appendMaterialListEntry(void *, void **__restrict);
extern void *constructObjectSetPlacer(void *, void *, void *);
extern int hasMaterial(void *);
extern char matListSrcLabel[];
extern char objectSetPlacerSrcLabel[];
extern char matNameFmtStr;
extern char nameKeyStr;

#pragma dont_inline on
int getMaterialGroupCount(void *);
int *getMaterialGroupAt(int *, int);
#pragma dont_inline reset
int drawMaterialGroup(int);
int buildLayerSpawnList(int);
extern int gDebugObjectCount;
extern int gDebugTriangleCount;
extern float lbl_80564C00, lbl_80564C04, sTwoPiFloat;
typedef struct { float x, y, z; } ParticleVec3;
extern float randFloatInRange(float, float);
extern double cos(float);
extern double sin(float);
extern char gmatSetStrBase[];
extern char bufferListSrcLabel[];
extern int dsaBufSrcLabel;
extern void registerDebugCounter(void *, void *);
extern void *operatorNew(int, const char *);
extern void *operatorNewArray(int, const char *);
extern void *constructNewArray(void *, void (*)(void *), void *(*)(void *, int), int, int);
extern void clearMaterialPoolElement(void *);
extern void releaseMaterialDataBlock(void);
extern void *destroyMaterialPoolElement(void *, int);

int isResourceRegistered(void);
int RegisterTextureByName(int, int);
extern void fn_80128668(void *);
/* Scalar deleting destructor helper: clears the object's three-word header
 * {+0x00,+0x04,+0x08} to zero, and frees the object when deletingFlag > 0.
 * The redundant null check is intentional (matches the original). */
/* Zero the 3-word object header and free the material-pool object (MemFreeRing id 3) when deletingFlag is set. */ void *resetAndFreeMaterialObject(void *this_, int deletingFlag) {
    if (this_ != 0) {
        if (this_ != 0) {
            *(int *)this_ = 0;
            *((int *)this_ + 1) = 0;
            *((int *)this_ + 2) = 0;
        }
        if (deletingFlag > 0)
            fn_80128668(this_);
    }
    return this_;
}

int registerTextureSlotByName(int textureName) {
    /* Register the named texture when the name resolves to a resource entry (isResourceRegistered takes its path in r3, so the name rides along); otherwise return -2. */
    int isValid = 0;

    if (textureName != 0 && isResourceRegistered() != 0) isValid = 1;
    if (isValid != 0) return RegisterTextureByName(textureName, 0);
    return -2;
}

/* Per-instance draw cost of a loaded model resource (a tree class's near or
 * far model), taken from its header according to the format FourCC at +0x00:
 *   'SIND' - the entry count stored at +0x20
 *   'NDL2' - the entry count stored at +0x1C, less the 2 words that head it
 * Any other format falls back to a cost of 1000.  fn_802BCBDC stores the
 * result in each tree class entry's near/far cost fields (+0x14 / +0x24);
 * drawTreeVolumes adds that cost up for every instance it draws and skips the
 * second pass once it exceeds 10. */
int getTreeModelDrawCost(void *model) {
#define TAG_SIND 0x53494E44 /* 'SIND' model format */
#define TAG_NDL2 0x4E444C32 /* 'NDL2' model format */
    typedef struct {
        int tag;       /* format FourCC, one of the TAG_ values above */
        int pad04[6];
        int ndl2Count; /* 'NDL2': entries at +0x1C, header words included */
        int sindCount; /* 'SIND': entries at +0x20 */
    } ModelHeader;
    int tag = *(int *)model;
    switch (tag) {
    case TAG_SIND:
        return ((ModelHeader *)model)->sindCount;
    case TAG_NDL2:
        return ((ModelHeader *)model)->ndl2Count - 2;
    default:
        return 1000;
    }
#undef TAG_SIND
#undef TAG_NDL2
}

extern void *gMaterialNodePool;
extern struct Unk802B2C98 gMaterialSetRegistry;
void releaseItemResource(void **);
void destroyMaterialPool(void **);
void fn_80128668(void *);
extern int lbl_8055CDB8;
#define kObjectName lbl_8055CDB8 /* .sdata: "object", the material-item name tested below */
int stricmp(const char *, const char *);
#pragma push
#pragma cplusplus on
/* Returns nonzero when the material item's name is "object". */ extern "C" int isMaterialItemObject(void *matItem) {
    /* RealName: UMatItem_IsObject (returns nonzero if the material item's name is "object"). */
    class UMatNamedItem {
    public:
        virtual const char *getName();
    };
    return stricmp((char *)&kObjectName, ((UMatNamedItem *)matItem)->getName()) == 0;
}

extern "C" void initMaterialNodePool(void)
{
    struct Data {
        int pad[5];
    };
    struct Node {
        Data *data;
        int count;
        int capacity;
        void *pad;
    };
    struct Pool {
        Data *data;
        Node *nodes;
        int used;
        volatile int capacity;
        Node *storage;
    };
    typedef void *(*AllocArray)(void *, void (*)(void *), void *(*)(void *, int), int, int);

    registerDebugCounter(gmatSetStrBase + 0xC, &gDebugObjectCount);
    registerDebugCounter(gmatSetStrBase + 0x18, &gDebugTriangleCount);

    Pool *pool = (Pool *)operatorNew(0x14, gmatSetStrBase + 0x28);
    if (pool != 0) {
        void *mem = operatorNewArray(0x610, (const char *)&dsaBufSrcLabel);
        Node *nodes = (Node *)((AllocArray)constructNewArray)(mem, clearMaterialPoolElement, destroyMaterialPoolElement, 0x10, 0x60);
        pool->nodes = nodes;
        pool->capacity = 0x60;
        int cap = pool->capacity;
        pool->used = 0;
        pool->storage = nodes;

        int total = cap * 0x40;
        void *dataMem = operatorNewArray(total * 0x14 + 0x10, bufferListSrcLabel);
        pool->data = (Data *)((AllocArray)constructNewArray)(dataMem, (void (*)(void *))releaseMaterialDataBlock, 0, 0x14, total);

        int i = 0;
        while (i < pool->capacity) {
            Data *block = &pool->data[i * 0x40];
            Node *n = pool->nodes;
            int idx = pool->used++;
            n[idx].data = block;
            n[idx].capacity = 0x40;
            n[idx].count = 0;
            i++;
        }
        pool->used = 0;
    }
    gMaterialNodePool = pool;
}

#pragma cplusplus reset
#pragma pop
/* No-op destructor passed to constructNewArray for the data-block array built by the
 * material pool init (initMaterialNodePool): data blocks need no teardown. */
void releaseMaterialDataBlock(void) {}

/* Deleting destructor for a material node-pool element: zeroes the node's three
 * 32-bit fields (owned array, count, capacity) and, when shouldDelete > 0, also
 * frees the node through C++ operator delete. */
void *destroyMaterialPoolElement(void *object, int shouldDelete) {
    #define freeCppObject fn_80128668   /* operator delete: MemFreeRing(object, 3) */
    if (object != 0) {
        if (object != 0) {
            *(int *)object = 0;
            *((int *)object + 1) = 0;
            *((int *)object + 2) = 0;
        }
        if (shouldDelete > 0)
            freeCppObject(object);
    }
    return object;
    #undef freeCppObject
}

/* Zero the three 32-bit fields of a pool node; used as the element initializer
 * callback passed to constructNewArray (paired with the destroyMaterialPoolElement destructor). */
/* Zeroes the three 32-bit fields of a material pool node; element initializer for constructNewArray. */ void clearMaterialPoolElement(void *element) {
    ((int *)element)[0] = 0;
    ((int *)element)[2] = 0;
    ((int *)element)[1] = 0;
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma opt_common_subs off
/* Tears down the global material registry gMaterialSetRegistry: for each material set,
 * material and owned item it releases the resource and frees the object, clears
 * the parent's array/count/capacity fields, then empties the registry count. */
void destroyMaterialRegistry(void) {
    #pragma scheduling invalid_target
    /* Tears down the global material registry gMaterialSetRegistry: destroys the material
       pool, then for every material set, every material in it and every item the
       material owns, releases the item's resource and frees the objects, clears
       each parent's array/count/capacity fields, and finally empties the registry. */
    void *materialSet;
    int matIndex;
    void *material;
    int itemIndex;
    void *item;
    int setOffset;
    int matOffset;
    int itemOffset;
    int setIndex;
    void *registry;

    destroyMaterialPool(&gMaterialNodePool);
    registry = &gMaterialSetRegistry;
    setIndex = 0;
    setOffset = 0;
    for (; setIndex < *(int *)((char *)registry + 4); setOffset += 4, setIndex++) {
        materialSet = *(void **)(*(char **)&gMaterialSetRegistry + setOffset);
        if (materialSet != 0) {
            for (matIndex = 0, matOffset = 0; matIndex < *(int *)((char *)materialSet + 4); matOffset += 4, matIndex++) {
                material = *(void **)(*(char **)materialSet + matOffset);
                if (material != 0) {
                    for (itemIndex = 0, itemOffset = 0; itemIndex < *(int *)((char *)material + 0x40c); itemOffset += 4, itemIndex++) {
                        item = *(void **)(*(char **)((char *)material + 0x408) + itemOffset);
                        if (item != 0) {
                            releaseItemResource((void **)((char *)item + 0xc));
                            fn_80128668(item);
                        }
                    }
                    *(int *)((char *)material + 0x40c) = 0;
                    if ((char *)material + 0x408 != 0) {
                        if ((char *)material + 0x408 != 0) {
                            *(int *)((char *)material + 0x408) = 0;
                            *(int *)((char *)material + 0x40c) = 0;
                            *(int *)((char *)material + 0x410) = 0;
                        }
                    }
                    fn_80128668(material);
                }
            }
            *(int *)((char *)materialSet + 4) = 0;
            if (materialSet != 0) {
                if (materialSet != 0) {
                    *(int *)materialSet = 0;
                    *((int *)materialSet + 1) = 0;
                    *((int *)materialSet + 2) = 0;
                }
            }
            fn_80128668(materialSet);
        }
    }
    *(int *)((char *)registry + 4) = 0;
}
#pragma pop

void freeNewArrayBlock(void *);
void releaseMaterialPoolBuffer(void *);
void freeArrayWithCallback(int, void (*)(void));
void *destroyMaterialPoolElement(void *, int);
void fn_80128668(void *);
void destroyMaterialPool(void **arg0);
void releaseTextureRef(int);
void MRModel_ReleaseResource(void *);
int randomIntInRange(int, int, int);

#pragma push
#pragma opt_common_subs off
/* Destroy the material pool object sitting in *poolSlot and clear the slot: free the
   pool's owned data buffer, delete its element array (each element through
   destroyMaterialPoolElement) and clear the bookkeeping words, then free the object. */ void destroyMaterialPool(void **poolSlot) {
    void *pool = *poolSlot;
    if (pool != 0) {
        if (pool != 0) {
            releaseMaterialPoolBuffer(pool);
            if ((char *)pool + 4 != 0) {
                freeArrayWithCallback(((int *)pool)[4], (void (*)(void))destroyMaterialPoolElement);
                if ((char *)pool + 4 != 0) {
                    ((int *)pool)[1] = 0;
                    ((int *)pool)[2] = 0;
                    ((int *)pool)[3] = 0;
                }
            }
            fn_80128668(pool);
        }
        *poolSlot = 0;
    }
}
#pragma pop
/* Free the owned buffer stored at *object (allocated with a header at -0x10) and clear the pointer. */
/* Free the material pool's owned buffer (allocated with a 0x10 header before the data pointer) and clear the pool's buffer pointer. */ void releaseMaterialPoolBuffer(void *pool) {
    void *ownedBuffer = *(void **)pool;
    if (ownedBuffer != 0) {
        if (ownedBuffer != 0) {
            freeNewArrayBlock((char *)ownedBuffer - 0x10);
        }
        *(void **)pool = 0;
    }
}

#pragma push
#pragma opt_common_subs off
/* Releases a material item's texture reference and model resource (if any) and frees the item, clearing the caller's slot. */ void releaseItemResource(void **itemSlot) {
    void *item = *itemSlot;
    if (item != 0) {
        if (item != 0) {
            int handle = ((int *)item)[2];
            if (handle != -2) {
                releaseTextureRef(handle);
                ((int *)item)[2] = -2;
            }
            {
                void *resource = *(void **)item;
                if (resource != 0) {
                    MRModel_ReleaseResource(resource);
                }
            }
            fn_80128668(item);
        }
        *itemSlot = 0;
    }
}

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma opt_common_subs off
/* Build a named material list for a model object: for i=1,2,... format "mat%d", stop when the model has no such material, allocate and fill a material item, append it to a new 0x28-byte list vector, store the list's "name" key, and register the list in the global material-list table. */ extern "C" void buildMatListFromModel(void *model) {
    /* RealName: MatList_BuildFromModel
     * Builds a named list of the materials (mat1, mat2, ...) exposed by the model
     * object and registers the list in the global material-list table. */
    class Obj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void *getName(const char *);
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
        virtual int findMaterial(const char *);
    };

    char matName[16];
    void *materials;
    int matIndex;
    void *material;
    void *materialSlot;
    int listCount;
    Obj *modelObj = (Obj *)model;

    listCount = *(int *)((char *)&gMaterialSetRegistry + 4);
    if (listCount + 1 > *(int *)((char *)&gMaterialSetRegistry + 8))
        return;

    materials = operatorNew(0x28, matListSrcLabel);
    if (materials != 0) {
        initMaterialList(materials);
        matIndex = 1;
        do {
            boundedSprintf(matName, 0x10, (const char *)&matNameFmtStr, matIndex);
            if (((int (*)(void *, void *))hasMaterial)(modelObj, matName) == 0)
                break;
            material = operatorNew(0x454, objectSetPlacerSrcLabel);
            if (material != 0) {
                material = constructObjectSetPlacer(material, (void *)modelObj->findMaterial(matName), (void *)(matIndex - 1));
            }
            materialSlot = material;
            appendMaterialListEntry(materials, &materialSlot);
            matIndex++;
        } while (1);
        *(void **)((char *)materials + 0x24) = modelObj->getName((const char *)&nameKeyStr);
    }

    void **listTable = *(void ***)&gMaterialSetRegistry;
    int *listCountPtr = (int *)((char *)&gMaterialSetRegistry + 4);
    int listIndex = (*listCountPtr)++;
    listTable[listIndex] = materials;
}

#pragma cplusplus off
#pragma push
#pragma optimization_level 3
#pragma opt_pointer_aliasing on
/* Append *value to the pointer vector's data array, advance its count, and
 * return the address of the newly filled slot. */
void **appendMaterialListEntry(void *list, void **__restrict value) {
    int count;
    void **entries;
    int nextCount;
    count = ((int *)list)[1];
    entries = *(void ***)list;
    nextCount = count + 1;
    ((int *)list)[1] = nextCount;
    entries[count] = *value;
    return &entries[count];
}
#pragma pop

extern char objectPlacerSrcLabel[];
extern char clumpyKeyStr;
extern void *operatorNew(int, const char *);
extern void shuffleIntArray(int *, int);
extern void *constructObjectPlacer(void *, void *);
extern void **appendMaterialItemEntry(void *, void **__restrict);
extern void buildObjectSpawnList(void *);
#define matIndex materialIndex /* bridge */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
/**
 * ObjectSetPlacer constructor -- buildMatListFromModel calls this once per model
 * material ("mat1", "mat2", ...) right after allocating the 0x454-byte object
 * (operator new label "ObjectSetPlacer"). It seeds a 128-entry tie-break order
 * array with 0..127 and shuffles it, reads the material's "clumpy" config flag
 * (default 1) into the bytes at +0x04/+0x05, converts every sub-item named
 * "object" into an ObjectPlacer (0x2A8 bytes, label "ObjectPlacer") appended to
 * the item vector at +0x408, builds the 0x80-entry spawn list from those
 * weighted items (buildObjectSpawnList), and stores the material's index within
 * the model at +0x00. Returns the object.
 */
extern "C" void *constructObjectSetPlacer(void *self, void *material, void *matIndex) {
    /* Material config object: virtual getBool("clumpy", 1) at slot 10, getSubItem(int) at slot 21. */
    class MaterialConfig {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual int getBool(const char *, int);
        virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
        virtual void v19(); virtual void v20(); virtual void v21(); virtual void *getSubItem(int);
    };
    struct Placer {
        void *materialIndex;      /* +0x000: this material's index within the model */
        char clumpy;              /* +0x004: 0 = shuffle the spawn list afterwards */
        char pad[2];              /* +0x005: copy of the clumpy flag */
        int tieBreakOrder[0x80];  /* +0x008: shuffled 0..127 */
        char spawnList[0x200];    /* +0x208: filled by buildObjectSpawnList */
        void **itemVec;           /* +0x408: ObjectPlacer items; inline storage at +0x414 */
        int itemCount;            /* +0x40C */
        int itemCap;              /* +0x410 */
    };
    struct Placer *p = (struct Placer *)self;
    int itemIndex;
    void *subItem;
    void *placer;
    void *slot;
    p->itemVec = (void **)((char *)p + 0x414);
    p->itemCap = 16;
    p->itemCount = 0;
    p->clumpy = 0;
    p->pad[0] = 0; /* zeroed here, then overwritten with the getBool result below */
    int filled = 0;
    int *orderSlot = (int *)self;
    while (filled < 0x80) {
        orderSlot[2] = filled++;
        orderSlot++;
    }
    shuffleIntArray(p->tieBreakOrder, 0x80);
    p->pad[0] = ((MaterialConfig *)material)->getBool(&clumpyKeyStr, 1);
    p->clumpy = p->pad[0];
    for (itemIndex = 0; (subItem = ((MaterialConfig *)material)->getSubItem(itemIndex)) != 0; itemIndex++) {
        if (isMaterialItemObject(subItem) != 0) {
            placer = operatorNew(0x2A8, objectPlacerSrcLabel);
            if (placer != 0) {
                placer = constructObjectPlacer(placer, subItem);
            }
            slot = placer;
            appendMaterialItemEntry(&p->itemVec, &slot);
        }
    }
    buildObjectSpawnList(self);
    p->materialIndex = matIndex;
    return self;
}
#pragma cplusplus reset
#pragma pop

#pragma pop
int randomIntInRange(int, int, int);
#pragma push
#pragma use_lmw_stmw off
/* Shuffle an integer array in place (Fisher-Yates): swap each element except the
 * last with one drawn at random from the elements after it. `offset` walks the
 * array in bytes. */
/* Shuffle an int array in place (Fisher-Yates): swap each element except the last with a random later element. */ void shuffleIntArray(int *array, int count) {
    int limit;
    int offset;
    int i;
    i = 0;
    limit = count - 1;
    offset = 0;
    while (i < limit) {
        int swapIndex = randomIntInRange(0, i + 1, count);
        int saved = array[offset / 4];
        array[offset / 4] = array[swapIndex];
        array[swapIndex] = saved;
        i++;
        offset += 4;
    }
}
#pragma pop
void shuffleSpawnList(int *, int);
void *memset(void *, int, unsigned int);
#pragma push
#pragma scheduling 603
/**
 * Fills the ObjectSetPlacer's 0x80-entry spawn list (+0x208) from its weighted
 * ObjectPlacer item vector (+0x408): sums the items' weights, randomly decrements
 * weights until the total fits in 128 slots, then gives each item a share of the
 * slots proportional to its weight (interleaved by the shuffled tie-break order,
 * with 0 filler entries between shares), writing item pointers into the list.
 * When the placer's clumpy flag (+0x004) is 0 the finished list is Fisher-Yates
 * shuffled; otherwise the grouped order is kept.
 */
void buildObjectSpawnList(void *placer)
{
  struct ArgLayout
  {
    int matIndex;             /* +0x000 */
    unsigned char clumpy;     /* +0x004: 0 = shuffle the spawn list afterwards */
    int tieBreakOrder[0x80];  /* +0x008: shuffled 0..127 */
    int *spawnList[0x80];     /* +0x208: output entries */
    int **itemVec;            /* +0x408: ObjectPlacer items */
    int itemCount;            /* +0x40C */
  };
  struct ArgLayout *self = (struct ArgLayout *)placer;
  int total = 0;
  int i;
  int rem;
  int idx;

  for (i = 0; i < self->itemCount; i++)
  {
    total += *self->itemVec[i];
  }

  if (total > 0x80)
  {
    idx = randomIntInRange(0, 0, self->itemCount);
    do
    {
      int *p = self->itemVec[idx];
      if (*p > 0)
      {
        *p = *p - 1;
        total--;
      }
      idx = (idx + 1) % self->itemCount;
    }
    while (total > 0x80);
  }

  memset(self->spawnList, 0, 0x200);
  {
    int pos = 0;
    int dbl;
    int count;
    rem = 0x80 - total;
    dbl = rem * 2;
    for (i = 0; i < (count = self->itemCount); i++)
    {
      int avg = dbl / count;
      int *obj = self->itemVec[i];
      int lim = rem;
      int j;
      if (avg < lim)
      {
        lim = avg;
      }
      if (lim > 0)
      {
        int n = self->tieBreakOrder[i & 0x7F] % lim;
        for (j = 0; j < n; j++)
        {
          self->spawnList[pos++] = 0;
        }
        rem -= n;
      }
      for (j = 0; j < *obj; j++)
      {
        self->spawnList[pos++] = obj;
      }
    }
  }

  if (self->clumpy == 0)
  {
    shuffleSpawnList((int *)self->spawnList, 0x80);
  }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
/* ShuffleSpawnList: Fisher-Yates shuffle of the emitter spawn list -- every
   entry but the last is swapped with one drawn at random from the entries after
   it, so the weighted list built by buildObjectSpawnList comes out in random order.
   `entries` holds `count` 4-byte pointers; `bytePos` walks them in bytes. */
/* Shuffle the emitter spawn list in place (Fisher-Yates): swap each entry but the last with a random later entry. */ void shuffleSpawnList(int *list, int count) {
#define RandomIntInRange randomIntInRange /* random int in [min, max) of RNG slot 0 */
    int limit;
    int bytePos;
    int i;
    i = 0;
    limit = count - 1;
    bytePos = 0;
    while (i < limit) {
        int swapWith = RandomIntInRange(0, i + 1, count);
        int saved = list[bytePos / 4];
        list[bytePos / 4] = list[swapWith];
        list[swapWith] = saved;
        i++;
        bytePos += 4;
    }
#undef RandomIntInRange
}

        #pragma push
   #pragma cplusplus off
   #pragma scheduling invalid_target
   #pragma dont_inline on
   #pragma opt_common_subs off
   #pragma optimization_level 3
   #pragma opt_pointer_aliasing on
/* Append *pValue to the { void **data; int count; } pointer vector and return the new slot. */
/* Append *pValue to the { void **data; int count; } pointer vector and return the new slot. */ void **appendMaterialItemEntry(void *list, void **__restrict pValue) {
    int index;
    void **entries;
    int newIndex;
    index = ((int *)list)[1];
    entries = *(void ***)list;
    newIndex = index + 1;
    ((int *)list)[1] = newIndex;
    entries[index] = *pValue;
    return &entries[index];
}
 #pragma pop

extern void callCallback(void (*)(void *), void *);
extern char modelNameKeyStr[8], nulNameStr[4], weightKeyStr[4];
extern void MRModel_LoadModel(void *);
extern int callWithCallback(void *, int);
extern int ResourceEntry_GetName(void *);
extern void Abend_Panic(const char *, ...);
#pragma push
#pragma processor 750
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma scheduling on
/**
 * ObjectPlacer constructor -- constructObjectSetPlacer calls this for every
 * model sub-item named "object" after allocating the 0x2A8-byte object
 * (operator new label "ObjectPlacer"). It builds a 12-byte model holder
 * (source label at base+0x70): loads the item's named model, registers its
 * texture slot (panics if the model or slot is missing), then fills the
 * placer: weight at +0x00 (getInt, default 1), texture handle at +0x04/+0x08,
 * model holder at +0x0C, radius min/max floats at +0x298/+0x29C, name text at
 * +0x2A4, and 16 ten-float spawn transforms at +0x18 (random radius in
 * [min, max), random angle, cosine/sine rows). Returns the object.
 */
extern "C" void *constructObjectPlacer(void *self, void *config)
{
  char *base = gmatSetStrBase;
  char *p = (char *) operatorNew(12, base + 0x70);
  void *item;
  void *child;
  const char *name;
  int key;
  int value;
  int valid;
  char *obj = (char *) self;
  float *entry;
  float angle;
  double one;
  double zero;
  double cosine;
  double sine;
  double negSine;
  unsigned int i;
  float radius;
  if (p != 0)
  {
    name = ((ParticleConfig *) config)->getText(modelNameKeyStr);
    *((int *) (p + 8)) = -2;
    if (stricmp(name, nulNameStr) == 0)
    {
      *((void **) p) = 0;
    }
    else
    {
      item = ((void *(*)(void *, void *)) callCallback)((void *) MRModel_LoadModel, (void *) name);
      *((void **) p) = item;
      if (item != 0)
      {
        child = *((void **) (((char *) item) + 4));
        key = ResourceEntry_GetName(child);
        value = *((int *) (((char *) child) + 12));
        valid = 0;
        if (value != 0)
        {
          *((int *) (p + 8)) = ((int (*)(void *, int)) callWithCallback)((void *) registerTextureSlotByName, key);
          if ((*((int *) (p + 8))) == (-2))
          {
            Abend_Panic(base + 0x80, key);
          }
          *((int *) (p + 4)) = value;
          valid = 1;
        }
        if (!valid)
        {
          Abend_Panic(base + 0xA0, name);
        }
      }
      else
      {
        Abend_Panic(base + 0xE4, name);
      }
    }
  }
  *((void **) (obj + 12)) = p;
  *((int *) (obj + 0x14)) = 0;
  *((int *) (obj + 0x10)) = 0;
  *((int *) obj) = ((ParticleConfig *) config)->getInt(weightKeyStr, 1);
  *((const char **) (obj + 0x2A4)) = ((ParticleConfig *) config)->getText(modelNameKeyStr);
  *((float *) (obj + 8)) = ((ParticleConfig *) config)->getFloat(base + 0x104, 0.0f);
  *((float *) (obj + 0x298)) = ((ParticleConfig *) config)->getFloat(base + 0x110, 1.0f);
  *((float *) (obj + 0x29C)) = ((ParticleConfig *) config)->getFloat(base + 0x11C, 1.0f);
  *((char *) (obj + 4)) = ((ParticleConfig *) config)->getBool(base + 0x128, 0);
  entry = (float *) (obj + 0x18);
  zero = 0.0;
  one = 1.0;
  for (i = 0; i < 16; i++, entry += 10)
  {
    entry[9] = ((float (*)(int, float, float)) randFloatInRange)(0, *((float *) (obj + 0x298)), *((float *) (obj + 0x29C)));
    angle = ((float (*)(int, float, float)) randFloatInRange)(0, lbl_80564C00, sTwoPiFloat);
    cosine = (float) cos(angle);
    sine = (float) sin(angle);
    negSine = -sine;
    radius = entry[9];
    entry[0] = ((float) cosine) * ((double) radius);
    entry[2] = ((float) negSine) * radius;
    entry[1] = ((float) zero) * radius;
    radius = entry[9];
    entry[3] = ((float) zero) * radius;
    entry[5] = ((float) zero) * radius;
    entry[4] = ((float) one) * radius;
    radius = entry[9];
    entry[6] = radius * ((float) sine);
    entry[7] = ((float) zero) * radius;
    entry[8] = ((float) cosine) * radius;
  }

  *((char *) (obj + 0x2A0)) = 0;
  return obj;
}
#pragma pop

#pragma scheduling invalid_target
/* Trampoline: invoke `callback` with `arg`; callers cast it to the callback's real prototype. */
void callCallback(void (*callback)(void *), void *arg) {
    callback(arg);
}
#pragma scheduling invalid_target
/* Draws every group of a material set (a group array with its count at +4): resets the per-frame "gobjects"/"gobject-tris" debug counters, then has each group update its instance transforms and draw its queued geometry. Used by the scene transition (drawBracketedMaterialSetScene) and the debug draw pass (drawDebugOverlayPass). */ void drawMaterialSetGroups(int *arg0) {
    int *container = arg0;
    int groupIndex;
    gDebugObjectCount = 0;
    gDebugTriangleCount = 0;
    groupIndex = 0;
    goto check;
loop:
    drawMaterialGroup(*getMaterialGroupAt(container, groupIndex));
    groupIndex++;
check:
    if (groupIndex < getMaterialGroupCount(container)) {
        goto loop;
    }
}
#pragma scheduling on
#pragma push
#pragma dont_inline on
/* Return the element count at +4 of a container (whose base pointer is at +0). */
/* Returns the group count stored at +4 of a material set container (base pointer at +0). */ int getMaterialGroupCount(void *container) {
    return ((int *)container)[1];
}
#pragma pop

extern double cos(float);
extern double sin(float);
extern double fmodThunk(float, double);
extern float randFloatInRange(float, float);
extern float getGameTimeSeconds(void);
extern void buildCameraBasis(float *);
extern void getSwlMapTextureSlot(void);
extern void DrawList_ResetAndBeginMode2(void);
extern void DrawList_RestoreNormalMode(void);
extern void fn_802DC71C(int, int);
extern void fn_802DC8B4(void);
extern void fn_802DCAE4(int, float *, void *, void *, float);
extern float lbl_80564C00, lbl_80564C04, sTwoPiFloat;
extern float sPiFloat, sFiveFloat, sTwoFloat;
extern double sTwoPiDouble, lbl_80564C28;
#pragma push
#pragma processor 750
int drawMaterialGroup(int arg0)
{
  char *obj;
  char *base;
  char *transform;
  register float *entry;
  char *head;
  float stack[24];
  double conversion;
  float scaleY;
  float scaleX;
  double negSine;
  float normal;
  float scaleZ;
  float vertical;
  float angle;
  float radial;
  float radius;
  float x;
  float x2;
  float yz;
  double sine;
  float x3;
  float product0;
  float temp;
  float product1;
  double cosine;
  float scale;
  register int arrayOffset;
  register int j;
  register int index;
  int zero;
  int eight;
  int row;
  int byteOffset;
  int n;
  unsigned char *data;
  unsigned char *record;
  unsigned short selector;
  unsigned char temp2;
  float temp3;
  base = (char *) arg0;
  conversion = lbl_80564C28;
  scaleY = sFiveFloat;
  index = 0;
  scaleX = sPiFloat;
  scaleZ = sTwoFloat;
  arrayOffset = 0;
  normal = lbl_80564C00;
  vertical = lbl_80564C04;
  zero = 0;
  eight = 8;
  goto outer_check;
outer_body:
  obj = *((char **) ((*((char **) (base + 0x408))) + arrayOffset));
  head = *((char **) (obj + 0x10));
  if (head != 0)
  {
    temp2 = *((unsigned char *) (obj + 0x2A0));
    if (temp2 != 0)
    {
      double drad = normal;
      double dvert = vertical;
      float temp4;
      temp4 = (float) dvert;
      entry = (float *) (obj + 0x18);
      temp3 = (float) drad;
      radial = temp3;
      vertical = temp4;
      j = 0;
      do
      {
        radius = ((float (*)(int, float, float)) randFloatInRange)(0, *((float *) (obj + 0x298)), *((float *) (obj + 0x29C)));
        entry[9] = radius;
        angle = ((float (*)(int, float, float)) randFloatInRange)(0, lbl_80564C00, sTwoPiFloat);
        cosine = cos(angle);
        sine = (float) sin(angle);
        temp = entry[9];
        x = temp;
        j++;
        product1 = (0, ((double) radial) * x);
        product0 = ((float) cosine) * x;
        entry[0] = product0;
        entry[1] = product1;
        entry[2] = ((float) (negSine = -sine)) * x;
        x2 = ((0, entry))[9];
        yz = radial * x2;
        entry[3] = yz;
        entry[4] = vertical * x2;
        entry[5] = yz;
        x3 = entry[9];
        entry[6] = x3 * ((float) sine);
        entry[7] = radial * x3;
        entry[8] = x3 * ((float) cosine);
        entry += 10;
      }
      while (((unsigned int) j) < 16U);
      *((unsigned char *) (obj + 0x2A0)) = (unsigned char) zero;
    }
    if ((*((unsigned char *) (obj + 4))) != 0)
    {
      buildCameraBasis(stack);
      entry = (float *) (obj + 0x18);
      {
        volatile float *vEntry = (volatile float *) entry;
        for (j = 0; j < eight; j++)
        {
          scale = vEntry[9];
          entry[0] = stack[0] * scale;
          entry[1] = stack[1] * scale;
          entry[2] = stack[2] * scale;
          scale = vEntry[9];
          entry[3] = stack[3] * scale;
          entry[4] = stack[4] * scale;
          entry[5] = stack[5] * scale;
          scale = vEntry[9];
          entry[6] = stack[6] * scale;
          entry[7] = stack[7] * scale;
          entry[8] = stack[8] * scale;
          scale = vEntry[19];
          entry[10] = stack[0] * scale;
          entry[11] = stack[1] * scale;
          entry[12] = stack[2] * scale;
          scale = vEntry[19];
          entry[13] = stack[3] * scale;
          entry[14] = stack[4] * scale;
          entry[15] = stack[5] * scale;
          scale = vEntry[19];
          entry[16] = stack[6] * scale;
          entry[17] = stack[7] * scale;
          entry[18] = stack[8] * scale;
          entry += 20;
          vEntry = (volatile float *) entry;
        }
      }
    }
    else if ((*((float *) (obj + 8))) > normal)
    {
      normal = getGameTimeSeconds();
      entry = (float *) (obj + 0x18);
      j = 0;
      do
      {
        angle = (float) fmodThunk(((scaleX * ((float) j)) / scaleY) + normal, 6.2831854820251465);
        sine = (float) sin(angle);
        entry[3] = (*((float *) (obj + 8))) * ((float) sine);
        angle = (float) fmodThunk(((scaleX * ((float) j)) / scaleY) + (scaleZ * normal), 6.2831854820251465);
        cosine = (float) cos(angle);
        j++;
        entry[5] = (*((float *) (obj + 8))) * ((float) cosine);
        entry += 10;
      }
      while (((unsigned int) j) < 16U);
    }
    getSwlMapTextureSlot();
    DrawList_ResetAndBeginMode2();
    fn_802DC71C(*((int *) ((*((char **) (obj + 0xC))) + 4)), *((int *) ((*((char **) (obj + 0xC))) + 8)));
    do
    {
      n = *((int *) (head + 4));
      row = 0;
      byteOffset = 0;
      while (row < n)
      {
        data = *((unsigned char **) head);
        record = data + byteOffset;
        stack[21] = *((float *) (record + 4));
        stack[22] = *((float *) (record + 8));
        stack[23] = *((float *) (record + 0xC));
        selector = *((unsigned short *) record);
        transform = obj + ((selector & 0xF) * 0x28);
        ((ParticleVec3 *) (stack + 12))[0] = ((ParticleVec3 *) (transform + 0x18))[0];
        ((ParticleVec3 *) (stack + 12))[1] = ((ParticleVec3 *) (transform + 0x18))[1];
        ((ParticleVec3 *) (stack + 12))[2] = ((ParticleVec3 *) (transform + 0x18))[2];
        fn_802DCAE4(*((int *) ((*((char **) (obj + 0xC))) + 4)), stack + 12, transform, record, *((float *) (record + 0x10)));
        byteOffset += 0x14;
        row++;
      }
      head = *((char **) (head + 0xC));
    }
    while (head != 0);
    fn_802DC8B4();
    DrawList_RestoreNormalMode();
  }
  arrayOffset += 4;
  index++;
outer_check:
  if (index < (*((int *) (base + 0x40C))))
  {
    goto outer_body;
  }
}
#pragma pop
#pragma push
#pragma dont_inline on
/* Pointer to the 32-bit element at `index` in the array whose base pointer is stored at `basePtr`. */
/* Return the group entry at groupIndex from the group array (array base at +0) of a material set. */ int *getMaterialGroupAt(int *groupSet, int groupIndex) {
    return (int *)((char *)*groupSet + groupIndex * 4);
}
#pragma pop

extern char tweakersOutOfRangeMsg[];
extern void Abend_Log(const char *, ...);
#pragma scheduling invalid_target
/* GetTweakers: fill the output work list with the requested layer's tweaker records and return the layer payload pointer; log and bail if the layer index is out of range. */ void getTweakers(int *outList, int *outLayer, int *layers, int layerIndex)
{
    /* GetTweakers: fill the output work list with the tweaker records of the
     * requested layer and hand back that layer's payload pointer; report the
     * request and bail out if the layer index is out of range. */
    int layer;
    int *tweaker;
    int i;
    int offset;

    if (layerIndex >= 0 && layerIndex < layers[1]) {
        layer = *(int *)(*layers + layerIndex * 4);
        if (outList != 0) {
            i = 0;
            offset = 0;
            while (i < *(int *)(layer + 0x40C) &&
                   outList[1] + 1 <= outList[2]) {
                i++;
                tweaker = *(int **)(*(int *)(layer + 0x408) + offset);
                offset += 4;
                {
                    int *dst = (int *)((char *)outList[0] + outList[1]++ * 0xC);
                    dst[0] = *(int *)((char *)tweaker + 0x2A4);
                    dst[1] = (int)tweaker;
                    dst[2] = (int)((char *)tweaker + 0x298);
                }
            }
        }
        if (outLayer != 0)
            *outLayer = layer + 4;
        return;
    }
    Abend_Log(tweakersOutOfRangeMsg, layerIndex, 0, layers[1]);
}
int getMaterialGroupCount(void *);
int *getMaterialGroupAt(int *, int);
#pragma dont_inline reset
int drawMaterialGroup(int);
extern int gDebugObjectCount;
extern int gDebugTriangleCount;
int buildLayerSpawnList(int);
#pragma dont_inline on
#pragma dont_inline reset
/* Rebuild the spawn list of every layer in a material set (base pointer at +0,
 * layer count at +4); run by the debug material viewer when the selection changes. */
void rebuildLayerSpawnLists(int *layerSet) {
    int *set = layerSet;
    int i = 0;
    goto check;
loop:
    buildLayerSpawnList(*getMaterialGroupAt(set, i));
    i++;
check:
    if (i < getMaterialGroupCount(set)) {
        goto loop;
    }
}
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma ctrloop on
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma scheduling invalid_target
int buildLayerSpawnList(int arg)
{
  unsigned char *p = (unsigned char *) arg;
  int total;
  int sp420[128];
  volatile int sp418;
  volatile int sp41C;
  volatile int *sp414;
  int sp214[128];
  int sp210;
  volatile int sp20C;
  volatile int *sp208;
  int sp8[128];
  int remain;
  int dbl;
  int idx;
  int k;
  int pos;
  int pos_1;
  int i;
  int **list;
  if (p[5] != p[4])
  {
    total = 0;
    i = *((int *) (((char *) p) + 0x40C));
    for (list = *((int ***) (((char *) p) + 0x408)); i > 0; i--)
    {
      total += *list[0], list++;
    }

    if (total > 0x80)
    {
      volatile int count = *((int *) (((char *) p) + 0x40C));
      idx = randomIntInRange(0, 0, count);
      do
      {
        int *q = (*((int ***) (((char *) p) + 0x408)))[idx];
        if ((*q) > 0)
        {
          *q = (*q) - 1;
          total--;
        }
        idx = (idx + 1) % count;
      }
      while (total > 0x80);
    }
    memset(((char *) p) + 0x208, 0, 0x200);
    remain = 0x80 - ((char) total);
    dbl = remain * 2;
    pos = 0;
    for (k = 0; k < (*((int *) (((char *) p) + 0x40C))); k++)
    {
      int *obj = (*((int ***) (((char *) p) + 0x408)))[k];
      int lim = dbl / ((*((int *) (((char *) p) + 0x40C))) & 0xFFFFFFFFu);
      int c;
      int j;
      if (lim > remain)
      {
        lim = remain;
      }
      if (lim > 0)
      {
        int n = (*((int *) ((((char *) p) + 8) + ((k & 0x7F) << 2)))) % lim;
        for (j = 0; j < n; j++)
        {
          ((int *) (((char *) p) + 0x208))[pos++] = 0;
        }

        remain -= n;
      }
      for (j = 0; j < (c = *obj); j++)
      {
        ((int *) (((char *) p) + 0x208))[pos++] = (int) obj;
      }

    }

    if (p[4] == 0)
    {
      shuffleSpawnList((int *) (((char *) p) + 0x208), 0x80);
    }
    dummy_label_928011:
    ;

    ;
    ;
    ;
    ;
    ;
  }
  else
  {
    sp41C = 0x80;
    sp414 = &sp420[0];
    sp418 = 0;
    sp208 = &sp214[0];
    sp210 = 0x80;
    sp20C = 0;
    memcpy(sp8, ((char *) p) + 0x208, 0x200);
    total = 0;
    i = *((int *) (((char *) p) + 0x40C));
    for (list = *((int ***) (((char *) p) + 0x408)); i > 0; i--)
    {
      dbl = *list[0], list++; total += dbl;
    }

    if (total > 0x80)
    {
      volatile unsigned int count = *((int *) (((char *) p) + 0x40C));
      idx = randomIntInRange(0, 0, count);
      do
      {
        int *q = (*((int ***) (((char *) p) + 0x408)))[idx];
        if ((*q) > 0)
        {
          *q = (*q) - 1;
          total--;
        }
        idx = (idx + 1) % count;
      }
      while (total > 0x80);
    }
    memset(((char *) p) + 0x208, 0, 0x200);
    remain = 0x80 - total;
    dbl = remain * 2;
    pos_1 = 0;
    for (k = 0; k < (*((int *) (((char *) p) + 0x40C))); k++)
    {
      int *obj = (*((int ***) (((char *) p) + 0x408)))[k];
      volatile int lim = dbl / (*((int *) (((char *) p) + 0x40C)));
      int c;
      int j;
      if (remain < lim)
      {
        lim = remain;
      }
      if (lim > 0)
      {
        int n = sp8[k & 0x7F] % lim;
        for (j = 0; j < n; j++)
        {
          sp8[pos_1++] = 0;
        }

        remain -= n;
      }
      for (j = 0; j < (c = *obj); j++)
      {
        sp8[pos_1++] = (int) obj;
      }

    }

    if (p[4] == 0)
    {
      shuffleSpawnList((int *) (((char *) p) + 0x208), 0x80);
    }
    {
      int ctr = 16;
      int *src = sp8;
      do
      {
        sp414[sp418++] = src[0];
        sp414[sp418++] = src[1];
        sp414[sp418++] = src[2];
        sp414[sp418++] = src[3];
        sp414[sp418++] = src[4];
        sp414[sp418++] = src[5];
        sp414[sp418++] = src[6];
        sp414[sp418++] = src[7];
        src += 8;
      }
      while (--ctr);
    }
    {
      int ctr = 16;
      char *q = ((char *) p) + 0x208;
      do
      {
        sp208[sp20C++] = *((int *) q);
        sp208[sp20C++] = *((int *) (q + 4));
        sp208[sp20C++] = *((int *) (q + 8));
        sp208[sp20C++] = *((int *) (q + 0xC));
        sp208[sp20C++] = *((int *) (q + 0x10));
        sp208[sp20C++] = *((int *) (q + 0x14));
        sp208[sp20C++] = *((int *) (q + 0x18));
        sp208[sp20C++] = *((int *) (q - (-0x1C)));
        q += 0x20;
      }
      while (--ctr);
    }
    {
      int m = 0;
      int found;
      int j;
      while ((m + 1) <= sp418)
      {
        found = -1;
        for (j = 0; j < sp20C; j++)
        {
          if (((unsigned) sp208[j]) == ((unsigned) sp414[m]))
          {
            found = j;
            break;
          }
        }

        if (found == (-1))
        {
          m++;
        }
        else
        {
          if (found != (sp20C - 1))
          {
            sp208[found] = sp208[sp20C - 1];
          }
          sp20C--;
          if (m != (sp418 - 1))
          {
            sp414[m] = sp414[sp418 - 1];
          }
          sp418--;
        }
      }

      i = 0;
      while (sp20C > 0)
      {
        int idx2 = ((int *) (((char *) p) + 8))[i];
        if (((unsigned) sp8[idx2]) == ((unsigned) ((int *) sp414)[0]))
        {
          sp8[idx2] = sp208[0];
          if ((sp20C - 1) != 0)
          {
            sp208[0] = sp208[sp20C - 1];
          }
          sp20C--;
          if ((sp418 - 1) != 0)
          {
            sp414[0] = sp414[sp418 - 1];
          }
          sp418--;
        }
        i = (i + 1) % 128;
      }

    }
    memcpy(((char *) p) + 0x208, sp8, 0x200);
    sp208 = 0; sp20C = 0; sp210 = 0;
    sp414 = 0; sp418 = 0; sp41C = 0;
  }
  p[5] = p[4];
  return arg;
}
#pragma pop
void *getSkagbagFieldData(void *skagbag, int fieldSlot, int recordIndex) {
    /* Look up record recordIndex's cached field data for field slot (fieldSlot & 0x7F)
     * in the skagbag: each record holds a 128-entry table of field blocks at +0x208;
     * return the block's data at +0x10, or 0 when the index is out of range, the slot
     * is empty, or the block has no data yet. */
    void *fieldData = 0;
    if (recordIndex >= 0 && recordIndex < ((int *)skagbag)[1]) {
        void *records = *(void **)skagbag;
        void *slotEntry = (char *)((void **)records)[recordIndex] + ((fieldSlot & 0x7F) * 4);
        void *fieldBlock = *(void **)((char *)slotEntry + 0x208);
        fieldData = 0;
        if (fieldBlock != 0) {
            void *blockState = *(void **)((char *)fieldBlock + 0xC);
            fieldData = 0;
            if (*(int *)blockState != 0) {
                fieldData = (char *)fieldBlock + 0x10;
            }
        }
    }
    return fieldData;
}

#pragma opt_propagation off
void queueParticleRecord(void *queueArg, void *pos, short value, float weight) {
    extern int gMaterialQueueOverflowCount;
    extern void *gMaterialNodePool;
    /* Append a {value,x,y,z,weight} record to a per-object queue: take a 0x14-byte
     * slot from the tail block, linking in a fresh block from the global node pool
     * (gMaterialNodePool) when the tail is full; bump gMaterialQueueOverflowCount if no block is free. */
    typedef struct Entry {
        short value; unsigned short padding; float x; float y; float z; float weight;
    } Entry;
    typedef struct Node {
        void *data; volatile int count; int capacity; struct Node *next;
    } Node;
    typedef struct Queue { Node *head; Node *tail; } Queue;
    typedef struct Pool { void *buffer; Node *nodes; volatile int used; int capacity; } Pool;
    Queue *queue = (Queue *)queueArg;
    Node *tail = queue->tail;
    Pool *pool = (Pool *)gMaterialNodePool;
    Entry *record = 0;
    int slotIndex; char *blockData; Node *node;
    if (tail == 0 || tail->count + 1 > tail->capacity) {
        Node *newNode = 0;
        if (pool->used + 1 <= pool->capacity) {
            newNode = (Node *)((char *)pool->nodes + pool->used++ * 0x10);
            newNode->count = 0; newNode->next = 0;
        }
        if (newNode != 0) {
            if (queue->head == 0) queue->head = newNode;
            { Node *prev = queue->tail; if (prev != 0) prev->next = newNode; }
            queue->tail = newNode; newNode->next = 0;
            node = queue->tail; slotIndex = node->count; blockData = (char *)node->data;
            record = (Entry *)(blockData + slotIndex * 0x14);
            node->count = slotIndex + 1;
        }
    } else {
        slotIndex = tail->count; blockData = (char *)tail->data;
        record = (Entry *)(blockData + slotIndex * 0x14);
        tail->count = slotIndex + 1;
    }
    if (record != 0) {
        float x = ((float *)pos)[0]; float y = ((float *)pos)[1];
        record->x = x;
        { float z = ((float *)pos)[2]; record->y = y; record->z = z; }
        record->value = value; record->weight = weight;
    } else gMaterialQueueOverflowCount += 1;
}
#pragma opt_propagation reset
/* Return the element count at +4 of a container (whose base pointer is at +0). */
/* Return the element count at +4 of a container (base pointer at +0), e.g. the material-set table at +8. */ int getContainerEntryCount(void *container) {
    return ((int *)container)[1];
}

typedef struct {
    void *m0;
    void *m4;
    void *m8;
    void *mC;
    void *m10;
    void *m14;
    void *m18;
    void *m1C;
    void *m20;
    void *m24;
    void *m28;
    void *m2C;
    void *m30;
    void *m34;
    void *m38;
    void *m3C;
    void *m40;
    void *m44;
    void *m48;
    void *m4C;
    void *m50;
    void *m54;
    void (*m58)(void);
    int (*m5C)(void);
} Unk802B2C44;

typedef struct Unk802B2C98 {
    void *m0;
    int m4;
    int m8;
    int mC;
    int m10;
    int m14;
    int m18;
    int m1C;
    int m20;
    int m24;
} Unk802B2C98;
extern Unk802B2C98 gMaterialSetRegistry;

extern int gMaterialQueueOverflowCount;
extern void *gMaterialNodePool;

#pragma push
#pragma cplusplus on
/* Return nonzero if the model object exposes a named material (child) via its virtual slot-21 lookup. */ extern "C" int hasMaterial(void *model) {
    class NamedObject {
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
        virtual int hasChild();
    };
    /* Return nonzero if the named child exists, via the virtual lookup at
       vtable slot 21 (+0x5C). The child name reaches the virtual method in r4
       from the caller and passes through unchanged (this wrapper takes no
       second argument, so the compiler never overwrites r4). */
    return ((NamedObject *)model)->hasChild() != 0;
}
#pragma cplusplus reset
#pragma pop
#pragma scheduling invalid_target
/* Initialize a material list: point its items at the inline 6-slot storage at +0xC, count 0, capacity 6. */ void initMaterialList(void *list) {
    /* Initialize a collection object: point its items at the inline storage
     * at +0xC, set the element count (+0x4) to 0 and its capacity (+0x8) to 6. */
    *(int *)list = (int)((char *)list + 0xC);
    *(int *)((char *)list + 8) = 6;
    *(int *)((char *)list + 4) = 0;
}
#pragma scheduling on

#pragma push
#pragma use_lmw_stmw off
#pragma opt_common_subs off
#pragma scheduling invalid_target
/* Find the material set registered under `name` in gMaterialSetRegistry and
   return it, or 0 if no set has that name. */
int findMaterialSetByName(char *name) {
    void *registry;
    int setOffset;
    int found;
    int setIndex;

    registry = &gMaterialSetRegistry;
    found = 0;
    setIndex = 0;
    setOffset = 0;
    for (; setIndex < *(int *)((char *)registry + 4); setOffset += 4, setIndex++) {
        if (stricmp(name, *(char **)(*(char **)(*(char **)&gMaterialSetRegistry + setOffset) + 0x24)) == 0) {
            found = (int)((void **)*(char **)&gMaterialSetRegistry)[setIndex];
            break;
        }
    }
    return found;
}
#pragma scheduling on
#pragma pop
/* Resets per-entry state for all entries in every group of the container and clears the pool's active count and global flag. */
void resetMaterialQueues(void *container) {
    /* Reset the material system's particle-queue state (called from the material
     * render init in fn_802AEB3C): for every group of the container, clear the
     * queue head/tail fields (+0x10/+0x14) of each item in its +0x408 array and
     * reset the node pool's used count; finally clear the queue-overflow counter. */
    int setIndex = 0;
    int itemIndex;
    int offset = 0;
    int innerIndex;
    while (setIndex < ((int *)container)[1]) {
        void *group = *(void **)((char *)*(void **)container + offset);
        ((int *)gMaterialNodePool)[2] = 0;
        itemIndex = 0;
        innerIndex = 0;
        while (itemIndex < ((int *)group)[0x103]) {
            void *item = *(void **)((char *)*(void **)((char *)group + 0x408) + innerIndex);
            ((int *)item)[5] = 0;
            ((int *)item)[4] = 0;
            itemIndex++;
            innerIndex += 4;
        }
        offset += 4;
        setIndex++;
    }
    gMaterialQueueOverflowCount = 0;
}
