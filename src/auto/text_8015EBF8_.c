#include "math.h"
typedef int M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((char *)(expr) + (offset)))
#define M2C_ERROR(msg) ((void)0)
#define M2C_BITWISE(t, v) (v)
extern f32 lbl_805617D4;
extern f64 mslSqrt(f32, f32, f32);
struct Hit { float x; s32 y; };
typedef struct { float x, y; } V2_;
static inline void sub2_(V2_ *o, const V2_ *p, const V2_ *q) {
    o->x = p->x - q->x;
    o->y = p->y - q->y;
}
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055A070[4];
#define CIRCLE_NAME lbl_8055A070 /* .sdata string "circle" */
__declspec(section ".sdata") extern char lbl_8055A078[];
#define ERASER_NAME lbl_8055A078 /* .sdata string "eraser" */
extern int gParamEntryRegistry;
extern int gSortedParamIndex;
void releaseParamObject(int *arg0);
void releaseParamEntryRegistry(int *arg0);
extern float lbl_805617D0;
int stricmp(const char *, const char *);
void samplePathAtPoint(int *, void *, void *);
/* Deleting-destructor: clear the list header's items/count/capacity fields, then
   free the object through operator delete (MemFreeRing, pool 3) when shouldDelete > 0. */
/* Clear the bonus-listener-list header's item/count/capacity fields, then free the object (MemFreeRing, pool 3) if shouldDelete > 0; returns the pointer. */ void* destroyBonusListenerList(void* listenerList, s32 shouldDelete) {
#define freeCppObject fn_80128668  /* C++ "new" deallocator: MemFreeRing(obj, 3) */
    /* Destroy a small struct by clearing its three fields and optionally freeing it. */
    if (listenerList != 0) {
        if (listenerList != 0) {
            *(s32 *)listenerList = 0;
            *((s32 *)listenerList + 1) = 0;
            *((s32 *)listenerList + 2) = 0;
        }
        if (shouldDelete > 0)
            freeCppObject(listenerList);
    }
    return listenerList;
#undef freeCppObject
}

#pragma dont_inline on
/* Convert a sample offset from a stream position into frames (1/60 s) relative to the stream base. */
/* Project the point at entry+4 onto the stream and store the frame number (1/60 s) relative to the stream's base sample in entry[0]. */ void streamFrameAtPoint(unsigned short *entry, void *stream) {
    int sample;
    samplePathAtPoint(&sample, stream, (char *)entry + 4);
    *entry = (sample - ((int *)((void **)stream)[11])[7]) / 60;
}

#define TUBE_TAG 0x54554245          /* little-endian fourcc "TUBE" */
#define TUBE_COUNT_LIMIT 1000
#define TUBE_VALUE_LIMIT lbl_805617D0 /* 0.9f */
/* True when a candidate scene object is a usable "TUBE": its count is below the limit, its tag fourcc is TUBE, and the referenced matrix element exceeds the 0.9f value limit. */ int isUsableTube(void *candidate)
{
  /* True when a candidate scene object is a usable "TUBE": its count is below the
     limit, its tag fourcc is TUBE, and the referenced matrix element is large enough. */
  register int isValid = 0;
  register int isTube = (((int *) candidate)[8] < TUBE_COUNT_LIMIT && ((unsigned int *) candidate)[6] == TUBE_TAG) ? 1 : 0;
  if (isTube != 0)
  {
    if ((float) fabs(((float *) ((void **) candidate)[3])[7]) > TUBE_VALUE_LIMIT)
    {
      isValid = 1;
    }
  }
  return isValid;
}
#pragma dont_inline reset

#pragma push
#pragma auto_inline off
#pragma push
#pragma cplusplus on
/* True when a named scene object's virtual name is "circle" (case-insensitive). */
/* True when a named scene object's virtual name is "circle" (case-insensitive). */ extern "C" int isCircleNode(void **object) {
    class NameNode {
    public:
        virtual char *getName();
    };
    return stricmp(((NameNode *)object)->getName(), (const char *)CIRCLE_NAME) == 0;
}
#pragma cplusplus reset
#pragma pop
#pragma push
#pragma cplusplus on
/* Returns nonzero when a named scene object's name is "eraser" (case-insensitive). */
/* Returns nonzero when a scene object's name is "eraser" (case-insensitive). */ extern "C" int isEraserNode(void **node) {
    class NameNode {
    public:
        virtual char *getName();
    };
    return stricmp(((NameNode *)node)->getName(), (const char *)ERASER_NAME) == 0;
}
#pragma cplusplus reset
#pragma pop
#pragma push
#pragma cplusplus on
/* Count the "circle" children of a scene node: walk the node's children through
   vtable slot +0x60 (get_child) until it returns null, counting the ones
   isCircleNode accepts. */ extern "C" int countCircleChildren(void **node) {
    class Node {
    public:
        virtual void unused01();
        virtual void unused02();
        virtual void unused03();
        virtual void unused04();
        virtual void unused05();
        virtual void unused06();
        virtual void unused07();
        virtual void unused08();
        virtual void unused09();
        virtual void unused10();
        virtual void unused11();
        virtual void unused12();
        virtual void unused13();
        virtual void unused14();
        virtual void unused15();
        virtual void unused16();
        virtual void unused17();
        virtual void unused18();
        virtual void unused19();
        virtual void unused20();
        virtual void unused21();
        virtual void unused22();
        virtual void **get_child(int);
    };
    int circleCount = 0;
    int childIndex;
    void **childNode;
    if (node != 0) {
        for (childIndex = 0; (childNode = ((Node *)node)->get_child(childIndex)) != 0; childIndex++) {
            if (isCircleNode(childNode))
                circleCount++;
        }
    }
    return circleCount;
}

__declspec(section ".sdata") extern char lbl_8055A080[];
__declspec(section ".sdata") extern char lbl_8055A084[];
__declspec(section ".sdata") extern char lbl_8055A08C[];
__declspec(section ".sdata") extern char lbl_8055A090[];
extern char lbl_8032F470[];
extern char lbl_8032F47C[];
extern "C" int strcmp(const char *, const char *);
#pragma scheduling invalid_target
#pragma cplusplus on
#pragma push
#pragma processor 750
/* Parameter registry entries are 0x10 bytes; right/left arrows get a type code. */
#define PARAM_STRIDE 0x10
#define PARAM_TYPE_OFF 0x2
#define PARAM_FLOAT_A_OFF 0x4
#define PARAM_FLOAT_B_OFF 0x8
#define PARAM_VALUE_OFF 0xC
enum {
    PARAM_TYPE_VALUE = 0,
    PARAM_TYPE_LEFT_ARROW = 1,
    PARAM_TYPE_RIGHT_ARROW = 2
};
#define gParamRegistry gParamEntryRegistry
#define gArrowValue lbl_805617D4
#define PARAM_KEY_PACKED lbl_8055A080
#define PARAM_KEY_NAME1 lbl_8055A084
#define PARAM_KEY_NAME2 lbl_8055A08C
#define PARAM_KEY_FLOAT lbl_8055A090
#define PARAM_NAME_LEFT lbl_8032F470
#define PARAM_NAME_RIGHT lbl_8032F47C

#pragma use_lmw_stmw off
/* Register qualifying collection items as 0x10-byte parameter entries, classifying left/right arrows by name. */ extern "C" void registerCollectionParams(void **collection, void *stream) {
    /* Registers each qualifying collection item as a 0x10-byte parameter entry: copies its
       packed floats and stream-derived index, then classifies left/right arrows by name. */
    class Collection {
    public:
        virtual void unused01(); virtual void unused02(); virtual void unused03(); virtual void unused04();
        virtual void unused05(); virtual void unused06(); virtual void unused07(); virtual void unused08();
        virtual void unused09(); virtual void unused10(); virtual void unused11(); virtual void unused12();
        virtual void unused13(); virtual void unused14(); virtual void unused15(); virtual void unused16();
        virtual void unused17(); virtual void unused18(); virtual void unused19(); virtual void unused20();
        virtual void unused21(); virtual void unused22(); virtual void *getAt(s32 index);
    };
    class Item {
    public:
        virtual void unused01(); virtual void unused02(); virtual void unused03(); virtual void unused04();
        virtual void unused05(); virtual void unused06(); virtual void unused07(); virtual void unused08();
        virtual void unused09(); virtual void unused10(); virtual void unused11(); virtual void unused12();
        virtual void unused13(); virtual u64 getPacked(const char *key);
    };
    class NamedItem {
    public:
        virtual void unused01(); virtual void unused02(); virtual void unused03(); virtual void unused04();
        virtual const char *getName(const char *key1, const char *key2);
    };
    class FloatItem {
    public:
        virtual void unused01(); virtual void unused02(); virtual void unused03(); virtual void unused04();
        virtual void unused05(); virtual void unused06(); virtual void unused07();
        virtual f32 getFloat(const char *key);
    };
    void *entry;
    if (collection != 0) {
        f32 arrowValue = gArrowValue;
        void *item;
        s32 index = 0;
        while ((item = ((Collection *)collection)->getAt(index)) != 0) {
            if (isCircleNode((void **)item) != 0) {
                s32 entryCount;
                void *entryArray;
                int *registry = (int *)gParamRegistry;
                entryCount = registry[1];
                entryArray = *(void **)registry;
                union { u64 bits; f32 floats[2]; } packed;
                registry[1] = entryCount + 1;
                entry = (char *)entryArray + entryCount * PARAM_STRIDE;
                packed.bits = ((Item *)item)->getPacked((const char *)PARAM_KEY_PACKED);
                *(f32 *)((char *)entry + PARAM_FLOAT_A_OFF) = packed.floats[0];
                *(f32 *)((char *)entry + PARAM_FLOAT_B_OFF) = packed.floats[1];
                streamFrameAtPoint((unsigned short *)entry, stream);
                {
                    const char *name = ((NamedItem *)item)->getName((const char *)PARAM_KEY_NAME1, (const char *)PARAM_KEY_NAME2);
                    if (strcmp(name, PARAM_NAME_LEFT) == 0) {
                        *(u16 *)((char *)entry + PARAM_TYPE_OFF) = PARAM_TYPE_LEFT_ARROW;
                        *(f32 *)((char *)entry + PARAM_VALUE_OFF) = arrowValue;
                    } else if (strcmp(name, PARAM_NAME_RIGHT) == 0) {
                        *(u16 *)((char *)entry + PARAM_TYPE_OFF) = PARAM_TYPE_RIGHT_ARROW;
                        *(f32 *)((char *)entry + PARAM_VALUE_OFF) = arrowValue;
                    } else {
                        *(u16 *)((char *)entry + PARAM_TYPE_OFF) = PARAM_TYPE_VALUE;
                        *(f32 *)((char *)entry + PARAM_VALUE_OFF) = ((FloatItem *)item)->getFloat((const char *)PARAM_KEY_FLOAT);
                    }
                }
            }
            index++;
        }
    }
}
#pragma pop

#pragma cplusplus reset
#pragma pop

extern int isEraserNode(void **);
extern void Abend_Log(const char *, int, const char *, ...);
extern char lbl_8032F488[];
extern char lbl_8055A080[], lbl_8055A090[], lbl_8055A08C[];
__declspec(section ".sdata") extern char lbl_8055A094[];
#pragma push
#pragma cplusplus on
extern "C" void fn_8015EF84(void **arg0) {
#pragma scheduling 603
    class Root {
    public:
        virtual void unused01(); virtual void unused02(); virtual void unused03(); virtual void unused04();
        virtual void unused05(); virtual void unused06(); virtual void unused07(); virtual void unused08();
        virtual void unused09(); virtual void unused10(); virtual void unused11(); virtual void unused12();
        virtual void unused13(); virtual void unused14(); virtual void unused15(); virtual void unused16();
        virtual void unused17(); virtual void unused18(); virtual void unused19(); virtual void unused20();
        virtual void unused21(); virtual void unused22(); virtual void *getAt(int);
    };
    class Object {
    public:
        virtual void unused01(); virtual void unused02(); virtual void unused03(); virtual void unused04();
        virtual void unused05(); virtual void unused06(); virtual void unused07(); virtual float getRadius(const char *);
        virtual void unused08(); virtual void unused09(); virtual void unused10(); virtual void unused11();
        virtual void unused12(); virtual u64 getPacked(const char *);
    };
    struct Vec2 {
        f32 x;
        f32 y;
    };
    struct Entry {
        s16 type;
        u16 frame;
        Vec2 pos;
        f32 value;
        Entry &operator=(const Entry &other) {
            frame = other.frame;
            type = other.type;
            pos = other.pos;
            value = other.value;
            return *this;
        }
    };
    struct EntryArray {
        Entry *items;
        int count;
        int capacity;
        Entry *alloc;
    };
    int found = 0;
    if (arg0 != 0) {
        int index = 0;
        void *obj;
        while ((obj = ((Root *)arg0)->getAt(index)) != 0) {
            if (isEraserNode((void **)obj)) {
                union { double d; Vec2 v; } coords;
                union { u64 bits; double d; } raw;
                f32 radius;
                f32 radius2;
                int i;
                found++;
                raw.bits = ((Object *)obj)->getPacked(lbl_8055A080);
                coords.d = raw.d;
                radius = ((Object *)obj)->getRadius(lbl_8055A090);
                radius2 = radius * radius;
                i = 0;
                while (i < (*(EntryArray * volatile *)&gParamEntryRegistry)->count) {
                    EntryArray *table = (EntryArray *)gParamEntryRegistry;
                    Entry *entry = &table->items[i];
                    volatile Vec2 diff;
                    f32 dy = coords.v.y - entry->pos.y;
                    f32 dx = coords.v.x - entry->pos.x;
                    f32 dy2 = dy * dy;
                    diff.y = dy;
                    f32 dx2 = dx * dx;
                    diff.x = dx;
                    if (dx2 + dy2 < radius2) {
                        if (i >= 0 && i < table->count) {
                            if (i != table->count - 1) {
                                table->items[i] = table->items[table->count - 1];
                            }
                            table->count--;
                        }
                    } else {
                        i++;
                    }
                }
            }
            index++;
        }
    }
    if (found > 0) {
        Abend_Log(lbl_8032F488, found, found == 1 ? lbl_8055A08C : lbl_8055A094);
    }
}
#pragma cplusplus reset
#pragma pop

#pragma push
#pragma inline_depth 0
#pragma use_lmw_stmw off
/* Count how many of the collision-group children are usable TUBE objects. */ int countUsableTubes(void **groups, int numGroups) {
    /* Count valid tube/track entries across the given node groups. */
    void **groupPtr = groups;
    int childOffset;
    int tubeCount = 0;
    int groupIndex;
    int *group;
    int childIndex;
    int groupCount = numGroups;
    void *child;
    void *tubeCandidate;
    for (groupIndex = 0; groupIndex < groupCount; groupIndex++) {
        group = *(int **)groupPtr;
        if (group != 0) {
            for (childIndex = 0, childOffset = 0; childIndex < group[0]; childOffset += 4, childIndex++) {
                child = *(void **)((char *)((void **)group)[1] + childOffset);
                tubeCandidate = *(void **)((char *)child + 0x3C);
                if (isUsableTube(tubeCandidate))
                    tubeCount++;
            }
        }
        groupPtr++;
    }
    return tubeCount;
}

extern f32 lbl_805617D4, lbl_805617D8, lbl_805617DC, lbl_805617E0;
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
#pragma processor 750
/* Writes one 0x10-byte TUBE registry entry: the two parameter floats are the object's
 * X/Z position extrapolated along its velocity over a signed time delta (negated when
 * velY >= 0), and the parameter value is a heading angle grown by the object's
 * horizontal speed; the type field is set to 0 (plain value). */
void fillTubeParamEntry(void *out, void * __restrict candidate)
{
    struct Motion {
        f32 pad[6];      /* 0x00-0x17: unused here */
        f32 velX;        /* 0x18 */
        f32 velY;        /* 0x1C */
        f32 velZ;        /* 0x20 */
        f32 posX;        /* 0x24 */
        f32 posY;        /* 0x28 */
        f32 posZ;        /* 0x2C */
    };
    struct Tube {
        char pad0[0xC];
        struct Motion *motion;   /* 0x0C */
        char pad1[0x14];
        f32 baseAngle;           /* 0x24 */
        f32 time;                /* 0x28 */
    };
    struct Tube *tube = (struct Tube *)candidate;
    struct Motion *motion = tube->motion;
    f32 baseAngle = tube->baseAngle;
    f32 velX = motion->velX;
    f32 velZ = motion->velZ;
    f32 predicted[5];
    f32 speed;
    f32 scaledSpeed;
    f32 angle;
    predicted[0] = velX;
    predicted[1] = velZ;
    speed = (f32) ((double (*)(f32)) mslSqrt)((velX * velX) + (velZ * velZ));
    scaledSpeed = 3.05f * speed;
    angle = baseAngle + (0.5f * scaledSpeed);
    *((f32 *) (((char *) out) + 0xC)) = angle;
    {
        struct Motion *motion2 = tube->motion;
        f32 velY = motion2->velY;
        if (velY < 0.0f)
        {
            f32 timeDelta = tube->time - lbl_805617E0;   /* 1.525f */
            predicted[2] = motion2->posX + (motion2->velX * timeDelta);
            predicted[3] = motion2->posY + (motion2->velY * timeDelta);
            predicted[4] = motion2->posZ + (motion2->velZ * timeDelta);
        }
        else
        {
            f32 timeDelta = -(tube->time - lbl_805617E0);
            predicted[2] = motion2->posX + (motion2->velX * timeDelta);
            predicted[3] = motion2->posY + (motion2->velY * timeDelta);
            predicted[4] = motion2->posZ + (motion2->velZ * timeDelta);
        }
    }
    *((f32 *) (((char *) out) + 4)) = predicted[2];
    *((f32 *) (((char *) out) + 8)) = predicted[4];
    *((u16 *) (((char *) out) + 2)) = 0;
}
void fillTubeParamEntry();
extern f64 mslSqrt(f32, f32, f32);
void streamFrameAtPoint(unsigned short *, void *);
int isUsableTube(void *);
void fillTubeParamEntry(void *, void *);
#pragma scheduling invalid_target
/* Collects valid tube-related entries from a list of node groups into the global entry buffer. */
/* Walk the node-group list, keep candidates that pass the TUBE check, and append each one's 0x10-byte parameter entry to the global registry. */ void collectTubeParamEntries(void **nodeGroups, int groupCount, void *context) {
    void *candidate;
    void **groupPtr = nodeGroups;
    int childOffset;
    int groupIndex;
    int *group;
    int childIndex;
    void *stream = context;
    int groupCountLimit = groupCount;
    for (groupIndex = 0; groupIndex < groupCountLimit; groupPtr++, groupIndex++) {
        group = *(int **)groupPtr;
        if (group != 0) {
            for (childIndex = 0, childOffset = 0; childIndex < group[0]; childOffset += 4, childIndex++) {
                void *node = *(void **)((char *)((void **)group)[1] + childOffset);
                candidate = *(void **)((char *)node + 0x3C);
                if (isUsableTube(candidate)) {
                    int entryIndex;
                    void *entryArray;
                    volatile int *entryRecord = (volatile int *)gParamEntryRegistry;
                    entryArray = (void *)entryRecord[0];
                    entryIndex = entryRecord[1]++;
                    node = (char *)entryArray + entryIndex * 0x10;
                    fillTubeParamEntry(node, candidate);
                    streamFrameAtPoint((unsigned short *)node, stream);
                }
            }
        }
    }
}

#pragma pop
/* Sort comparator: order records by their leading unsigned-short key (used by qsortWrapper). */
/* qsort comparator for the 0x10-byte TUBE registry entries built by fillTubeParamEntry: orders them by the leading u16 key at +0x0. */ int compareTubeParamEntries(unsigned short *lhsEntry, unsigned short *rhsEntry) {
    return *lhsEntry - *rhsEntry;
}

extern void *operatorNew(int, const char *);
extern void *operatorNewArray(int, int);
extern void qsortWrapper(void *, int, int, void *);
extern int compareTubeParamEntries(unsigned short *, unsigned short *);
extern char lbl_8032F4A0[];
extern int lbl_8055A098, gParamEntryRegistry, gSortedParamIndex;
#pragma push
#pragma scheduling 603
/* Collects, per index, the registry entry that first reaches it, into the arrow buffer. */
void fn_8015F3FC(void *arg0)
{
  int offset;
  int max;
  int *src;
  int index;
  int i;
  
  int count;
  int *dst;
  int *array;
  int *out;
  int *items;

  if ((*((volatile int *) (gParamEntryRegistry + 4))) <= 0)
  {
    return;
  }
  qsortWrapper(*((void **) gParamEntryRegistry), *((volatile int *) (gParamEntryRegistry + 4)), 0x10, compareTubeParamEntries);
  count = (*((unsigned int *) ((*((int *) (((char *) arg0) + 0x2c))) + 0x18))) >> 16;
  dst = (int *) operatorNew(0x10, lbl_8032F4A0);
  if (dst)
  {
    array = (int *) operatorNewArray(count * 4, (int) (&lbl_8055A098));
    dst[0] = (int) array;
    dst[2] = count;
    dst[1] = 0;
    dst[3] = (int) array;
  }
  *((int *) (&gSortedParamIndex)) = (int) dst;
  index = 0;
  i = 0;
  offset = 0;
  for (; i < count; i++)
  {
    max = *((volatile int *) (gParamEntryRegistry + 4));
    while ((index < (max - 1)) && ((*((unsigned short *) (((char *) (*((int *) gParamEntryRegistry))) + offset))) < i))
    {
      offset += 0x10;
      index++;
    }

    if ((index == ((*((volatile int *) (gParamEntryRegistry + 4))) - 1)) && ((*((unsigned short *) (((char *) (*((int *) gParamEntryRegistry))) + offset))) < i))
    {
      src = (int *) (*((int *) gParamEntryRegistry));
      out = *((int **) (&gSortedParamIndex));
      items = (int *) out[0];
      max = out[1];
      out[1] = max + 1;
      items[max] = (int) src;
    }
    else
    {
      src = (int *) (((char *) (*((int *) gParamEntryRegistry))) + offset);
      out = *((int **) (&gSortedParamIndex));
      items = (int *) out[0];
      max = out[1];
      out[1] = max + 1;
      items[max] = (int) src;
    }
  }
}
#pragma pop
/* Empty no-op hook called during AI car setup, between aiCarSetupNoopHook and initGradeSchedule. */ void aiCarSetupNoopHookSecond(void) {
    /* Reserved no-op hook called during AI car setup (fn_8013477C), after aiCarSetupNoopHook and before initGradeSchedule. */
}

/* Releases the car-parameter globals at AI shutdown: the sorted index and the entry registry. */ void releaseObstacleParamData(void) {
    // Releases the module's two global parameter structures: the derived item-pointer array at
    // gSortedParamIndex and the parameter-entry registry (gParamRegistry) at gParamEntryRegistry.
    releaseParamObject(&gSortedParamIndex);
    releaseParamEntryRegistry(&gParamRegistry);
}

/* Destroys the param object stored at *slot: frees its owned array field, clears its first three words, ring-frees the object and clears the slot. */ void releaseParamObject(int *slot) {
    /* Destroys the object stored at *slot: frees its owned array field,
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

/* Frees the entry record `slot` points at - the module's global one,
   gParamEntryRegistry, that buildObstacleParamRegistry builds: first the entry array the record owns
   (whose block starts 0x10 before the pointer kept at +0x0C), then the record
   itself, and clears the slot. */
/* Release the parameter-entry record the slot points at (the module's global gParamRegistry): free the entry array behind its +0x0C pointer, clear and free the record, and empty the slot. */ void releaseParamEntryRegistry(int *slot) {
    #define Mem_freeArray  freeNewArrayBlock   /* free what operatorNewArray allocated */
    #define Mem_freeObject fn_80128668   /* free what operatorNew allocated */
    /* A record of 0x10-byte entries; +0x0C is the array's own pointer, the
       block behind it holding the allocator's cookie 0x10 bytes earlier. */
    struct EntryRecord {
        int items;     /* 0x00: base of the entry array */
        int usedCount; /* 0x04: entries filled so far */
        int capacity;  /* 0x08: entries the array holds */
        int itemArray; /* 0x0C: the array (cookie at itemArray - 0x10) */
    };
    struct EntryRecord *record = *(struct EntryRecord **)slot;
    if (record != 0) {
        if (record != 0) {
            int itemArray = record->itemArray;
            if (itemArray != 0) {
                Mem_freeArray(itemArray - 0x10);
            }
            if (record != 0) {
                record->items = 0;
                record->usedCount = 0;
                record->capacity = 0;
            }
            Mem_freeObject(record);
        }
        *(void **)slot = 0;
    }
    #undef Mem_freeArray
    #undef Mem_freeObject
}

extern void *getSessionOwner(void);
extern void **getQuietValueFile(const char *);
extern void releaseValueFile(void **);
extern int countUsableTubes(void **, int);
extern int countCircleChildren(void **);
extern void collectTubeParamEntries(void **, int, void *);
extern void fn_8015EF84(void **);
extern void registerCollectionParams(void **, void *);
extern void fn_8015F3FC(void *);
extern void *constructNewArray(void *, void (*)(void *), void (*)(void *), int, int);
extern void noopEntryRecordConstructor(void);
extern char lbl_8032F4AC[], lbl_8032F4B8[];
__declspec(section ".sdata") extern char lbl_8055A0A0[];
extern int lbl_8055A098, gParamEntryRegistry;
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* buildObstacleParamRegistry: load the "aiobst.val" resource and build the global
 * parameter registry (gParamEntryRegistry, gParamRegistry).  Counts the valid tube/track
 * entries in the given collision-group list plus the "circle" children of the
 * file's "objects" collection; when any are found, allocates the 0x10-byte entry
 * record and array, then collects the tube entries and registers the collection
 * items as parameter entries before closing the value file. */
extern "C" void buildObstacleParamRegistry(void **arg0, s32 arg1) {
    struct Resource {
        virtual void **get(const char *);
    };
    void **itemObject;
    void *processContext;
    void **resourceHandle;
    s32 entryCount;
    void *entryRecord;
    void *entryArray;

    processContext = getSessionOwner();
    resourceHandle = getQuietValueFile(lbl_8032F4AC);
    if (resourceHandle != 0) {
        itemObject = ((Resource *)resourceHandle)->get(lbl_8055A0A0);
    } else {
        itemObject = 0;
    }

    entryCount = countUsableTubes(arg0, arg1);
    entryCount += countCircleChildren(itemObject);
    if (entryCount > 0) {
        /* Build and populate the global entry record when any entries are found. */
        register const char *recordName = lbl_8032F4B8;
        entryRecord = operatorNew(0x10, recordName);
        if (entryRecord != 0) {
            register int arrayAllocSize = (entryCount << 4) + 0x10;
            register int arrayTag = (int)&lbl_8055A098;
            entryArray = operatorNewArray(arrayAllocSize, arrayTag);
            entryArray = constructNewArray(entryArray, (void (*)(void *))noopEntryRecordConstructor, 0, 0x10, entryCount);
            *(void **)entryRecord = entryArray;
            *(s32 *)((char *)entryRecord + 8) = entryCount;
            *(s32 *)((char *)entryRecord + 4) = 0;
            *(void **)((char *)entryRecord + 0xC) = entryArray;
        }
        gParamEntryRegistry = (s32)entryRecord;
        collectTubeParamEntries(arg0, arg1, processContext);
        fn_8015EF84(itemObject);
        registerCollectionParams(itemObject, processContext);
        fn_8015F3FC(processContext);
    }

    if (resourceHandle != 0) {
        releaseValueFile(resourceHandle);
    }
}
#pragma cplusplus reset
#pragma pop

/* Empty stub. */
/* Per-element no-op constructor for constructNewArray when building the obstacle parameter entry array; entries are filled in later, nothing to initialize. */ void noopEntryRecordConstructor(void) {
}



extern f32 lbl_805617D4, lbl_805617E4, lbl_805617E8, lbl_805617EC, lbl_805617F0;
extern const f64 lbl_805617F8;
extern f32 hitDirectionMagnitudeFloor;
extern f64 mslSqrt(f32, f32, f32);
f32 PSVECDotProduct(void *, void *);
#pragma scheduling 603
#pragma processor 750
/* Map the dot product of vecA and vecB through a ramp centered at -40/3 (width 80/3),
   clamp it to [0,1] and scale it to a signed index in [-range/4, +range/4]. */
s32 dotProductToSignedIndex(s32 range, void * __restrict vecA, void * __restrict vecB)
{
  f32 scale = ((f32) range) * lbl_805617E4;
  f32 t = (PSVECDotProduct(vecA, vecB) - (-40.0f / 3.0f)) / (80.0f / 3.0f);
  f32 blend = 1.0f;
  blend = (blend < t) ? (blend) : (t);
  blend = (blend > 0.0f) ? (blend) : (0.0f);
  return (s32) ((-scale) + (blend * (scale - (-scale))));
}
extern f32 sSpectrumBinScale;
extern f32 lbl_805617DC;
extern f32 sSpectrumMaxSpread;
s32 fn_8015F848(f32 *arg0, f32 farg0)
{
  f32 *var_r5;
  f32 *var_r6;
  f32 *temp_r7;
  f32 threshold;
  f32 temp_f6;
  f32 temp_f2;
  s32 var_r9;
  s32 var_r8;
  threshold = sSpectrumBinScale;
  var_r5 = arg0;
  var_r8 = -1;
  var_r9 = 0;
  do
  {
    f32 temp;
    temp = *var_r5;
    temp_f6 = temp;
    if (temp_f6 < farg0)
    {
      if (var_r8 > 0)
      {
        f32 half = farg0 * 0.5f;
        temp_r7 = (f32 *) (((char *) arg0) + (var_r8 * 8));
        if ((((f32) fabs((double) ((*temp_r7) - temp_f6))) < half) && ((threshold * ((f32) (var_r9 - var_r8))) < 3.289f))
        {
          f32 temp_f6_a1;
          var_r6 = temp_r7;
          for (; var_r8 <= var_r9; var_r6 = (f32 *) (((char *) var_r6) + 8), var_r8++)
          {
            temp_f2 = *var_r5;
            temp_f6_a1 = *temp_r7;
            temp_f6_a1 = (temp_f6_a1 < temp_f2) ? (temp_f6_a1) : (temp_f2);
            *var_r6 = temp_f6_a1;
          }

        }
      }
      var_r8 = var_r9;
    }
    var_r9 += 1;
    var_r5 = (f32 *) (((char *) var_r5) + 8);
  }
  while (var_r9 < 0x40);
  return (((u32) var_r8) >> 31) ^ 1;
}

extern long sSpectrumBinCount;
extern float lbl_8056180C;
/* Finds the smallest magnitude across the interleaved spectrum of 64 {x,y} bins
 * (seeded by limit), then pushes every bin away from that minimum by the 1.5x
 * factor lbl_8056180C, exaggerating the peaks of the spectrum. */
void expandSpectrumAroundMin(float *spectrum, float limit)
{
  #pragma scheduling off
  #pragma opt_propagation off
  s32 size;
  s32 i;
  s32 binCount;
  float minValue;
  float candidate;
  float *scan;
  size = *(volatile long *)&sSpectrumBinCount;
  i = 0;
  binCount = (size / 2) + 1;
  minValue = limit;
  scan = spectrum;
  for (; i < binCount; i++)
  {
    candidate = scan[64];
    minValue = (minValue < candidate) ? (minValue) : (candidate);
    candidate = spectrum[(32 - i) * 2];
    minValue = (minValue < candidate) ? (minValue) : (candidate);
    scan += 2;
  }
  {
    s32 rows;
    float expansion;
    float current0;
    float current1;
    float current2;
    float current3;
    float current4;
    float current5;
    float current6;
    float current7;
    rows = 8;
    expansion = lbl_8056180C;
    for (i = 0; i < rows; i++)
    {
      current0 = (current4 = spectrum[0]);
      spectrum[0] = current0 + ((current0 - minValue) * expansion);
      current1 = spectrum[2];
      spectrum[2] = current1 + ((current1 - minValue) * expansion);
      current2 = spectrum[4];
      spectrum[4] = current2 + ((current2 - minValue) * expansion);
      current3 = spectrum[6];
      spectrum[6] = current3 + ((current3 - minValue) * expansion);
      current4 = spectrum[8];
      spectrum[8] = current4 + ((current4 - minValue) * expansion);
      current5 = spectrum[10];
      spectrum[10] = current5 + ((current5 - minValue) * expansion);
      current6 = spectrum[12];
      spectrum[12] = current6 + ((current6 - minValue) * expansion);
      current7 = spectrum[14];
      spectrum[14] = current7 + ((current7 - minValue) * expansion);
      spectrum += 16;
    }
  }
}

#pragma dont_inline on
#pragma scheduling invalid_target
/* Finds the next entry index > arg1 in a 0x40-element array of 8-byte records {f32 value, s32 type} whose value is > threshold, stopping at type 1 or returning a type-2 candidate; returns -1 if none. */
/* Scan forward from startIndex for the next hit whose value exceeds threshold, stopping at a type-1 hit; a type-2 hit is kept as a fallback candidate. */ s32 findNextHitAbove(void *hits, s32 startIndex, f32 threshold) {
    s32 found = -1;
    s32 i;
    if (((s32 *)((char *)hits + startIndex * 8))[1] != 1) {
        for (i = startIndex + 1; i < 0x40; i++) {
            void *hit = (char *)hits + i * 8;
            if (*(f32 *)hit > threshold) {
                found = i;
                break;
            }
            if (((s32 *)hit)[1] == 1) break;
            if (((s32 *)hit)[1] == 2) found = i;
        }
    }
    return found;
}
#pragma scheduling on
/* Scan backwards from startIndex for the previous hit whose value exceeds threshold; a type-1 hit is kept as a fallback candidate and a type-2 hit ends the scan. Returns -1 if none. */
s32 findPrevHitAbove(void *hits, s32 startIndex, f32 threshold) {
    struct Hit *h = (struct Hit *)hits;
    s32 found = -1;
    s32 i;
    if (h[startIndex].y != 2) {
        for (i = startIndex - 1; i >= 0; i--) {
            if (h[i].x > threshold) {
                found = i;
                break;
            }
            if (h[i].y == 2) break;
            if (h[i].y == 1) found = i;
        }
    }
    return found;
}
#pragma dont_inline reset
#pragma scheduling reset
extern f32 velocityStep;
#pragma push
#pragma scheduling on
#pragma opt_propagation on
/* Copy a 0x30-byte motion object (6-float rotation, velocity, position) and advance its position by velocity * 3.1. */
void copyAndAdvanceObject(void * __restrict dstParam, void * __restrict srcParam)
{
  typedef struct { f32 x, y, z; } Vec3_;
  typedef struct { f32 m[6]; } Mat6_;
  typedef struct { Mat6_ rot; Vec3_ vel; Vec3_ pos; } Obj_;
  Obj_ *dst = (Obj_ *)dstParam;
  const Obj_ *src = (const Obj_ *)srcParam;
  f32 newX, newY, newZ;

  dst->vel = src->vel;
  dst->pos = src->pos;
  newX = dst->pos.x + dst->vel.x * velocityStep;
  newY = dst->pos.y + dst->vel.y * velocityStep;
  newZ = dst->pos.z + dst->vel.z * velocityStep;
  dst->rot = src->rot;
  dst->pos.x = newX;
  dst->pos.y = newY;
  dst->pos.z = newZ;
}
#pragma pop
extern f32 lbl_80561814, lbl_80561818, lbl_8056181C, lbl_80561820, lbl_80561824, sSpectrumWidth;
extern void noopHitParamHook(void);
extern void *normalizeHitDirection(void *, void *);
extern void storeVec2Pair(void *, void *, float, float, float, float);
extern s32 s32Min(s32, s32);
extern int absInt(int);
extern void noopCursorPassthrough(void);
extern void setVector2D(void *, float, float);
extern void copyWordPair(void *, void *);
extern f32 copyXZComponents(f32 *, f32 *);
extern void sharedNoopStub(void);
extern s32 field3CAddr(s32);
extern s32 arrayElementAddr(s32 *, s32);
extern s32 arrayElementCount(void *);
extern void fn_801602D4(void *, int *, void *, unsigned char, float);
extern void expandVec2ToVec3(void *, void *);
extern int fn_8019321C(void *, void *, void *);
extern int copyPoint2D(int, void *);
extern void noopVec3ElementInit(void *);
extern int getRecordPlayerCount(void);
extern void getVehicleSlotIndex(int);
extern void getRegisteredObject(void);
#pragma scheduling invalid_target
s32 fn_8015FBCC(void *arg0, s32 arg1, u8 arg2, s32 arg3) {
    struct Hit table[64];
    u32 sp68[12];
    f32 sp50[6];
    f32 sp40[4];
    s32 sp30[4];
    u8 sp28[8];
    f32 sp18[2];
    f32 sp20[2];
    f32 sp10[2];
    u8 sp8;
    f32 lim, tmp, f1, fv;
    s32 idx, t26, t27, t29, t31, t3;
    void *obj2, *sub;
    s32 *p26;
    struct Hit *hp;
    f32 *fp;
    int ctr, j, n;
    s32 ret = 0;

    if ((void *)gSortedParamIndex != (void *)0) {
        obj2 = ((void *(*)(void *))(*(void ***) *(void **)((char *)arg0 + 0x270))[6])(*(void **)((char *)arg0 + 0x270));
        sub = *(void **)((char *)obj2 + 0x2C);
        idx = (*(s32 *)((char *)obj2 + 4) - *(s32 *)((char *)sub + 0x1C)) / 60;
        ((void (*)(void *, void *, void *, int))copyAndAdvanceObject)(sp68, (char *)arg0 + 0x3C, sub, 0x88888889);
        tmp = *(f32 *)((char *)arg0 + 0x25D4) * lbl_80561814;
        lim = (lbl_80561818 > tmp) ? tmp : lbl_80561818;
        sp8 = arg2;
        p26 = (s32 *)((s32 **)gSortedParamIndex)[0][idx];
        ((void (*)(void *, void *))noopHitParamHook)(&sp8, *(void **)gSortedParamIndex);
        hp = table;
        for (j = 0; j < 64; j++) { hp->x = lim; hp->y = 0; hp++; }
        normalizeHitDirection(sp50, (void *)sp68);
        n = 0;
        do {
            fn_801602D4(table, (int *)p26, sp50, sp8, lim);
            p26 = (s32 *)((char *)p26 + 0x10);
            if ((s32)p26 > arrayElementAddr((s32 *)gParamEntryRegistry, arrayElementCount((void *)gParamEntryRegistry) - 1)) {
                p26 = (s32 *)arrayElementAddr((s32 *)gParamEntryRegistry, 0);
            }
            n++;
        } while (n < 0x32);
        for (n = 0; n < getRecordPlayerCount(); n++) {
            getVehicleSlotIndex(n);
            getRegisteredObject();
            t27 = ((int (*)(void))field3CAddr)() + 0x24;
            ((void (*)(void *))sharedNoopStub)(sp10);
            copyXZComponents(sp10, (f32 *)&sp10[t27]);
            sp30[0] = 0; sp30[1] = 0; sp30[2] = 0;
            *(f32 *)&sp30[3] = 0.0f;
            copyWordPair(&sp30[1], sp10);
            *(f32 *)&sp30[3] = lbl_8056181C;
            fn_801602D4(table, (int *)&sp30, sp50, sp8, lim);
        }
        t26 = fn_8015F848((f32 *)table, lim);
        f1 = ((f32 (*)(f32 *, f32))expandSpectrumAroundMin)((f32 *)table, lim);
        if (t26 != 0) {
            if (arg3 != 0) {
                hp = table;
                ctr = 0x10;
                do {
                    hp->x = (hp->x >= lim) ? f1 : lim; hp++;
                    hp->x = (hp->x >= lim) ? f1 : lim; hp++;
                    hp->x = (hp->x >= lim) ? f1 : lim; hp++;
                    hp->x = (hp->x >= lim) ? f1 : lim; hp++;
                    ctr -= 4;
                } while (ctr != 0);
            }
            setVector2D(sp18, lbl_805617D4, lbl_805617D4);
            setVector2D(sp20, lbl_805617D4, lbl_805617D4);
            t3 = dotProductToSignedIndex(0x40, (char *)arg0 + 0x118, ((void *(*)(void *))noopCursorPassthrough)(sp68));
            t31 = t3 + 0x20;
            if (table[t31].x < lim) {
                t26 = findNextHitAbove(table, t31, lim);
                t27 = findPrevHitAbove(table, t31, lim);
                if ((t26 >= 0) && ((t27 < 0) || ((t29 = absInt(t27 - t31)), (absInt(t26 - t31) < t29)))) {
                    fv = (f32)t26;
                    fv = sSpectrumBinScale * fv;
                    storeVec2Pair(sp18, &table, lbl_80561820 + (fv - sSpectrumWidth * lbl_805617DC), table[t26 - 1].x, fv, fv);
                    ((void (*)(void *, f32, f32))storeVec2Pair)(sp20, lbl_80561820, lbl_805617D4);
                    ret = 1;
                } else if ((t27 >= 0) && ((t26 < 0) || ((t29 = absInt(t27 - t31)), (absInt(t26 - t31) > t29)))) {
                    fv = (f32)t27;
                    fv = sSpectrumBinScale * fv;
                    storeVec2Pair(sp18, &table, (fv - sSpectrumWidth * lbl_805617DC) - lbl_80561820, table[t27 + 1].x, fv, fv);
                    ((void (*)(void *, f32, f32))storeVec2Pair)(sp20, lbl_80561824, lbl_805617D4);
                    ret = 1;
                }
            } else {
                t29 = absInt(0);
                t29 = 0x20 - t29;
                t3 = s32Min(t29, ((s32)(((u32)sSpectrumBinCount >> 31) + sSpectrumBinCount) >> 1) + absInt(t3) + 1);
                ctr = t3 - 1;
                j = 1;
                fp = (f32 *)((char *)table + t31 * 8 + 8);
                if (t3 > 1) {
                    do {
                        if (*fp < lim) {
                            t3 = t31 + j;
                            fv = (f32)(t3 - 1);
                            f1 = sSpectrumBinScale * fv;
                            storeVec2Pair(sp18, &table, (f1 - sSpectrumWidth * lbl_805617DC) - lbl_80561820, table[t3].x, f1, fv);
                            ((void (*)(void *, f32, f32))storeVec2Pair)(sp20, lbl_80561824, lbl_805617D4);
                            ret = 1;
                        } else {
                            t3 = t31 - j;
                            if (table[t3].x < lim) {
                                fv = (f32)(t3 + 1);
                                f1 = sSpectrumBinScale * fv;
                                storeVec2Pair(sp18, &table, lbl_80561820 + (f1 - sSpectrumWidth * lbl_805617DC), f1, sSpectrumBinScale, fv);
                                ((void (*)(void *, f32, f32))storeVec2Pair)(sp20, lbl_80561820, lbl_805617D4);
                                ret = 1;
                            } else {
                                fp++;
                                j++;
                                ctr--;
                            }
                        }
                    } while (ctr != 0);
                }
            }
            if (ret != 0) {
                ((void (*)(void *))sharedNoopStub)(sp28);
                fn_8019321C(sp28, sp18, sp68);
                if (arg1 != 0) copyPoint2D(arg1, sp28);
                noopVec3ElementInit(sp40);
                expandVec2ToVec3(sp40, sp28);
            }
        }
    }
    return ret;
}
#pragma scheduling on
extern f32 lbl_805617D4;
/* Expand a 2-component (x, y) float vector into a 3-component (x, 0, y) vector, with a zero middle component. */ void expandVec2ToVec3(void *dst, void *src) {
    /* Expand a 2-component (x, y) float vector into a 3-component (x, 0, y) vector, with a zero middle component. */
    register f32 y, mid, x;
    x = *(f32 *)((u8 *)src + 0);
    mid = lbl_805617D4;
    y = *(f32 *)((u8 *)src + 4);
    *(f32 *)((u8 *)dst + 0) = x;
    *(f32 *)((u8 *)dst + 4) = mid;
    *(f32 *)((u8 *)dst + 8) = y;
}

#pragma dont_inline on
/* Return the smaller of the two values a and b. */
/* Return the smaller of the two integer values a and b. */ s32 s32Min(s32 a, s32 b) {
    if (b < a) {
        return b;
    }
    return a;
}

/* Write the two-float pair (x, y) into the output at +0/+4; the remaining arguments are unused. */
/* Write the (x, y) float pair into the output's two components; the context and extra args are unused. */ void storeVec2Pair(void *out, void *context, float x, float y, float unusedA, float unusedB) {
    *(f32 *)((u8 *)out + 0) = x;
    *(f32 *)((u8 *)out + 4) = y;
}

/* Return the integer absolute value without branching: (value ^ sign) - sign, sign = value >> 31. */
int absInt(int value) {
    int sign;
    sign = value >> 31;
    return (sign ^ value) - sign;
}

/* Empty stub: caller in fn_8015FBCC passes &sp68 and uses the untouched r3 as the second vector to dotProductToSignedIndex, so it acts as a no-op passthrough. */ void noopCursorPassthrough(void) {
}

// Set both components of a 2D vector (two adjacent f32s).
/* Writes x and y into the two adjacent f32 components of a 2D vector. */ void setVector2D(void *vec, f32 x, f32 y) {
    *(f32 *)((u8 *)vec + 0) = x;
    *(f32 *)((u8 *)vec + 4) = y;
}

/* Copies two consecutive 32-bit words (8 bytes) from source to dest. */ void copyWordPair(void *dest, void *source) {
    /* Copy one 8-byte pair of words from src to dst. */
    struct Pair { u32 first; u32 second; };
    *(struct Pair *)dest = *(struct Pair *)source;
}

/* Copies a 3D vector's X and Z components (elements 0 and 2) into a 2D vector, returning X. */ f32 copyXZComponents(f32 *out, f32 *vec) {
    /* Copy a 3D vector's X and Z components (elements 0 and 2) into a 2D vector, returning X. */
    f32 x = vec[0];
    f32 z = vec[2];
    out[0] = x;
    out[1] = z;
    return x;
}

/* No-op stub. */
/* Empty no-op placeholder called with pointer args from several units; does nothing. */ void sharedNoopStub(void) {
}

s32 field3CAddr(s32 object) {
    /* Field-offset helper: return a pointer to the field at +0x3C of the given object;
     * callers (stepBallBody and others) treat it as a sub-object and read fields inside it. */
    return object + 0x3C;
}

/* Compute the address of the index-th 16-byte record in the array whose base pointer is stored at *arg0 (a ring-buffer header: +0 base pointer, +4 record count). */
/* Address of the index-th 16-byte record in the array whose header (base pointer at +0, count at +4) is passed in. */ s32 arrayElementAddr(s32 *header, s32 index) {
    return *header + (index * 0x10);
}

/* Returns the record count at +0x4 of a 16-byte-record array header
 * (base pointer at +0), the partner of arrayElementAddr. */
s32 arrayElementCount(void *header) {
    return ((s32 *)header)[1];
}
#pragma dont_inline reset

extern float dotDirectionWithOffset(void *, void *, void *);
extern float vec2CrossZ(void *, void *, void *);
extern float sSpectrumBinScale, lbl_805617D4, lbl_805617DC, lbl_805617E8, sSpectrumWidth, sSpectrumBinTotal;
#pragma push
#pragma processor 750
#pragma opt_common_subs off
void fn_801602D4(void *arg0_, int *arg1_, void *arg2_, unsigned char arg3_, float arg4_)
{
  struct Hit *hits = (struct Hit *) arg0_;
  char *src = (char *) arg1_;
  char *desc4 = src + 4;
  float pos;
  float dist;
  float h;
  float low;
  float high;
  float t;
  int first;
  int last;
  int i;

  dist = dotDirectionWithOffset(arg2_, desc4, (char *) arg2_ + 0x10) - *(float *) (src + 0xC);
  if (dist > lbl_805617D4 && dist < arg4_)
  {
    float lo;
    float hi;
    float posPlusH;
    float posMinusH;
    float temp;
    pos = vec2CrossZ(arg2_, desc4, (char *) arg2_ + 0x10);
    temp = *(float *) (src + 0xC);
    h = temp;
    posPlusH = pos + h;
    lo = -sSpectrumWidth * lbl_805617DC;
    if (posPlusH > lo)
    {
      posMinusH = pos - h;
      hi = sSpectrumWidth * lbl_805617DC;
      low = lo;
      high = hi;
      if (posMinusH < hi)
      {
        switch (*(s16 *) (src + 2))
        {
          case 0:
            t = ((pos - h) - low) / (high - low);
            t = (lbl_805617E8 < t) ? lbl_805617E8 : t;
            t = (t > lbl_805617D4) ? t : lbl_805617D4;
            first = (int) (lbl_805617D4 + t * sSpectrumBinTotal);
            t = ((sSpectrumBinScale + (pos + *(float *) (src + 0xC))) - (-sSpectrumWidth * lbl_805617DC)) / ((sSpectrumWidth * lbl_805617DC) - (-sSpectrumWidth * lbl_805617DC));
            t = (lbl_805617E8 < t) ? lbl_805617E8 : t;
            t = (t > lbl_805617D4) ? t : lbl_805617D4;
            last = (int) (lbl_805617D4 + t * sSpectrumBinTotal);
            break;
          case 2:
            first = 0;
            t = ((pos + sSpectrumBinScale) - low) / (high - low);
            t = (lbl_805617E8 < t) ? lbl_805617E8 : t;
            t = (t > lbl_805617D4) ? t : lbl_805617D4;
            last = (int) (lbl_805617D4 + t * sSpectrumBinTotal);
            break;
          case 1:
            t = (pos - low) / (high - low);
            t = (lbl_805617E8 < t) ? lbl_805617E8 : t;
            t = (t > lbl_805617D4) ? t : lbl_805617D4;
            first = (int) (lbl_805617D4 + t * sSpectrumBinTotal);
            last = 0x40;
            break;
          default:
            first = last = 0;
            break;
        }

        for (i = first; i < last; i++)
        {
          if (dist < hits[i].x)
          {
            hits[i].x = dist;
            hits[i].y = *(s16 *) (src + 2);
          }
        }
      }
    }
  }
}

/* Returns the 2-D dot product of a direction with the vector from current to projected (how far the projected point lies along that direction). */
float dotDirectionWithOffset(void * __restrict direction, void * __restrict projectedPoint, void * __restrict currentPoint) {
    volatile float d[2];
    float dotY;
    float dotX;
    float offsetY;
    float offsetX;
    float dirY;
    float dirX;
    offsetX = ((float *)projectedPoint)[0] - ((float *)currentPoint)[0];
    offsetY = ((float *)projectedPoint)[1] - ((float *)currentPoint)[1];
    dirX = ((float *)direction)[0];
    dirY = ((float *)direction)[1];
    dotX = dirX * offsetX;
    d[0] = offsetX;
    dotY = dirY * offsetY;
    d[1] = offsetY;
    return dotX + dotY;
}

#pragma scheduling on
/* Z component of the 2D cross product: p0.y*(p1-p2).x - p0.x*(p1-p2).y,
   the signed perpendicular offset of p0 against the segment p1->p2. */
f32 vec2CrossZ(void * __restrict p0, void * __restrict p1, void * __restrict p2) {
    volatile f32 d[2];
    f32 r2;
    f32 r1;
    f32 dy;
    f32 dx;
    f32 y;
    f32 negPx;
    negPx = -((f32 *)p0)[0];
    dx = ((f32 *)p1)[0] - ((f32 *)p2)[0];
    dy = ((f32 *)p1)[1] - ((f32 *)p2)[1];
    y = ((f32 *)p0)[1];
    r1 = y * dx;
    d[0] = dx;
    r2 = negPx * dy;
    d[1] = dy;
    return r1 + r2;
}
/* Normalize the hit direction (src[6], src[8]) to at least 0.01 length, write the 2x2 direction matrix and two extra floats to dst[0..5], and return dst. */
void *normalizeHitDirection(void * __restrict dstRaw, void * __restrict srcRaw)
{
  f32 *dst = (f32 *)dstRaw;
  f32 *src = (f32 *)srcRaw;
  f32 y;
  f32 x;
  f32 magnitude;
  f32 floor;
  f32 extraY;
  f32 extraX;
  f32 dirY;
  f32 dirX;
  f32 clamped;
  f32 normDirY;
  f32 scale;
  f32 normDirX;
  x = src[6];
  y = src[8];
  dst[0] = x;
  dst[1] = y;
  magnitude = (f32)((f64 (*)(f32))mslSqrt)(x * x + y * y);
  floor = hitDirectionMagnitudeFloor;
  if (floor > magnitude)
  {
    clamped = floor;
  }
  else
  {
    clamped = magnitude;
  }
  extraX = src[9];
  scale = lbl_805617E8 / clamped;
  dirX = dst[0];
  extraY = src[11];
  dirY = dst[1];
  dst[4] = extraX;
  normDirX = dirX * scale;
  dst[5] = extraY;
  normDirY = dirY * scale;
  dst[0] = normDirX;
  dst[1] = normDirY;
  dst[2] = normDirY;
  dst[3] = -normDirX;
  return dstRaw;
}
#pragma scheduling on
/* Empty stub. */
/* Empty hit-parameter hook: called as (modeByte, sortedParamIndex) at the start of the hit parameter sweep, but does nothing in this release build. */ void noopHitParamHook(void) {
}

