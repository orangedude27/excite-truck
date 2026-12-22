// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <math.h>
#include "types.h"

typedef struct {
    f32 x[9];
} Mat3x3;

extern f32 f32One2;
extern f32 f32Zero3;
extern void setTransformMatrix(void *dst, void *src);
extern void computeWorldTransform(void *out, void *in, s32 arg2);
extern void MRModel_SetInstanceTransform(s32 arg0, void *out);
extern int sscanf(const char *, const char *, ...);
extern int stricmp(const char *, const char *);
extern char *strcpy(char *, const char *);
extern char sItemNameValueFormat;
extern const char sItemNameFormat[];

void objectPoolDestroy(void*, unsigned int);
void fn_80128668(void*);
extern char lbl_803398D8[];
extern char lbl_80339904[];
extern void *gJointPool;
extern void *operatorNew(s32, void *);
extern void objectPoolConstruct(void *, s32, s32);
void *createModelHandle();
#pragma push
#pragma small_data off
#pragma pop
/* Get the name and value pointers of the MRJT item at index in the sound
 * archive; returns 1 on success, 0 if no matching group or item exists. */
int getMRJTItemByIndex(void *archiveCtx, int index, void **outName, void **outValue) {
#pragma scheduling 603
    int groupList = (int)mrModelGetInstanceGroupList();
    int groupCount = *(int *)(groupList + 0x10);
    int groupOffset = 0;
    while (groupCount > 0) {
        int group = *(int *)(*(int *)(groupList + 0x14) + groupOffset);
        if (*(unsigned int *)group == 0x4D524A54 && index >= 0 && index < *(int *)(group + 8)) {
            int item = group + index * 0x50;
            *outName = (void *)(item + 0xC);
            *outValue = (void *)(item + 0x2C);
            return 1;
        }
        groupOffset += 4;
        groupCount--;
    }
    return 0;
}

#pragma push
#pragma small_data on
extern const char sItemNameFormat[3];
#pragma push
#pragma small_data on
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Look up an MRJT item's value by name in the sound archive (uses first token unless the requested name contains a space). */
/* Find the MRJT sound-archive item whose name matches requestedName (case-insensitive, compared on the item name's first whitespace-delimited token unless requestedName itself contains a space) and store its value pointer in outValue; returns 1 when found, 0 otherwise. */ /* Find the MRJT sound-archive item whose name matches requestedName (case-insensitively, compared on the first whitespace-delimited token unless requestedName itself contains a space) and store its value pointer in outValue; returns 1 on success, 0 when there is no such item. */ int findMRJTItemValue(void *archiveCtx, const char *requestedName, void **outValue) {
    void *itemValuePtr;
    void *itemNamePtr;
    int nameBuffer[16];
    BOOL hasSpace;
    int itemIndex;
    register int zero;

    zero = 0;
    itemValuePtr = (void *)zero;
    itemNamePtr = (void *)zero;
    hasSpace = strchr(requestedName, ' ') != 0;
    for (itemIndex = 0; getMRJTItemByIndex(archiveCtx, itemIndex, &itemNamePtr, &itemValuePtr) != 0; itemIndex++) {
        nameBuffer[0] = zero;
        nameBuffer[1] = zero;
        nameBuffer[2] = zero;
        nameBuffer[3] = zero;
        nameBuffer[4] = zero;
        nameBuffer[5] = zero;
        nameBuffer[6] = zero;
        nameBuffer[7] = zero;
        nameBuffer[8] = zero;
        nameBuffer[9] = zero;
        nameBuffer[10] = zero;
        nameBuffer[11] = zero;
        nameBuffer[12] = zero;
        nameBuffer[13] = zero;
        nameBuffer[14] = zero;
        nameBuffer[15] = zero;
        if (!hasSpace)
            sscanf((const char *)itemNamePtr, sItemNameFormat, (char *)nameBuffer);
        else
            strcpy((char *)nameBuffer, (const char *)itemNamePtr);
        if (stricmp((char *)nameBuffer, requestedName) == 0) {
            *outValue = itemValuePtr;
            return 1;
        }
    }
    *outValue = 0;
    return 0;
}
#pragma use_lmw_stmw reset
#pragma scheduling on
#pragma pop

#pragma push
#pragma small_data on
#pragma use_lmw_stmw off
/* Find the MRJT sound-archive item whose name matches `itemName` (case-insensitive), copy its value text to `valueOut` when given, and return the item pointer, or 0. */ s32 findMRJTItemByName(s32 archiveCtx, s32 itemName, s32 valueOut) {
    /* Find an "MRJT" group item by name in the sound archive and optionally copy its value text. */
    struct Group {
        int magic;
        int pad;
        int itemCount;
    };
    struct Archive {
        char pad[0x10];
        int groupCount;
        int groups;
    } *archive;
    int groupOffset;
    char *item;
    char name[32];
    int valueBuf[8];
    int groupIndex;
    struct Group *group;
    int index;
    register int zero;
    register int off;

    off = 0;
    zero = 0;
    archive = (struct Archive *)mrModelGetInstanceGroupList();
    groupIndex = zero;
    groupOffset = off;
    while (groupIndex < archive->groupCount) {
        group = (struct Group *)(*(int *)(archive->groups + groupOffset));
        if (group->magic == 0x4D524A54) {
            item = (char *)group + 0xC;
            index = zero;
            while (index < group->itemCount) {
                valueBuf[0] = zero; valueBuf[1] = zero; valueBuf[2] = zero; valueBuf[3] = zero;
                valueBuf[4] = zero; valueBuf[5] = zero; valueBuf[6] = zero; valueBuf[7] = zero;
                if (sscanf(item, (const char *)&sItemNameValueFormat, name, (char *)(void *)valueBuf) >= 1 &&
                    stricmp(name, (const char *)itemName) == 0) {
                    if (valueOut != 0) {
                        strcpy((char *)valueOut, (char *)(void *)valueBuf);
                    }
                    return (s32)group + index * 0x50 + 0xC;
                }
                item += 0x50;
                index++;
            }
        }
        groupOffset += 4;
        groupIndex++;
    }
    return 0;
}
#pragma pop

#pragma pop
/* Allocate and initialize the global joint pool object (0x128-byte blocks of 0x68) and store it in gJointPool. */ void initJointPool(void) {
    /* Allocate and initialize the global "Joint Pool" object and store it in gJointPool. */
    void *jointPool = operatorNew(0x20, lbl_803398D8);
    if (jointPool != 0) {
        ((void (*)(void *, void *, s32, s32))objectPoolConstruct)(jointPool, lbl_803398D8, 0x128, 0x68);
        *(void **)jointPool = lbl_80339904;
    }
    gJointPool = jointPool;
}

#pragma push
#pragma cplusplus on
/* Delete the global Joint Pool object (deleting destructor) and clear its pointer. */ extern "C" void destroyJointPool(void) {
    /* Destroy the global Joint Pool object (deleting destructor) and clear its pointer. */
    class Obj {
    public:
        virtual void destroy(int);
    };
    if (gJointPool != 0) {
        ((Obj*)gJointPool)->destroy(1);
    }
    gJointPool = 0;
}
#pragma cplusplus reset
#pragma pop
/* Destructor for nw4hbm::snd::MemorySoundArchive: runs base destruction with
 * shouldDelete=0, then if requested frees this object. Returns this. */
long __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_801E2FAC(long self, long shouldDelete) {
    if (self != 0) {
        objectPoolDestroy((void *)self, 0);
        if (shouldDelete > 0) {
            fn_80128668((void *)self);
        }
    }
    return self;
}

extern void *objectPoolAlloc(void *);
extern s32 isResourceRegistered(char *);
extern s32 mrModelCreateFromPath(char *, s32, s32);
extern void Abend_Log(const char *, ...);
extern char lbl_803398E4[];
#pragma scheduling invalid_target
// Allocate a model-handle object from the joint pool and initialize it with an
// identity matrix and an empty model handle (-1). When archiveCtx is not -1,
// look up the archive item by name (which yields a resource path), copy the
// item's data in, and load the model that the path points to.
/* Allocate a model-handle object with an identity transform and empty handle, then load the model named by the archive item when one is given. */ void *createModelHandle(s32 archiveCtx, s32 itemName, s32 variant)
{
  struct Pair
  {
    s32 x[2];
  };
  char path[0x28];
  s32 *handle;
  s32 *item;
  f32 *matrix;
  f32 other;
  f32 one;
  handle = (s32 *) objectPoolAlloc(gJointPool);
  handle[1] = 0;
  handle[0] = -1;
  matrix = (f32 *) (handle + 2);
  one = 1.0f;
  other = 0.0f;
  matrix[0] = one;
  matrix[1] = other;
  matrix[2] = other;
  matrix[3] = other;
  matrix[4] = one;
  matrix[5] = other;
  matrix[6] = other;
  matrix[7] = other;
  matrix[8] = one;
  matrix[9] = other;
  matrix[10] = other;
  matrix[11] = other;
  matrix[12] = one;
  matrix[13] = other;
  matrix[14] = other;
  matrix[15] = other;
  matrix[16] = one;
  matrix[17] = other;
  matrix[18] = other;
  matrix[19] = other;
  matrix[20] = one;
  matrix[21] = other;
  matrix[22] = other;
  matrix[23] = other;
  if (archiveCtx == (-1))
  {
    return handle;
  }
  item = (s32 *) findMRJTItemByName(archiveCtx, itemName, (s32) path);
  if (item != 0)
  {
    ((struct Pair *) (handle + 14))[0] = ((struct Pair *) (item + 8))[0];
    ((struct Pair *) (handle + 14))[1] = ((struct Pair *) (item + 8))[1];
    ((struct Pair *) (handle + 14))[2] = ((struct Pair *) (item + 8))[2];
    ((struct Pair *) (handle + 14))[3] = ((struct Pair *) (item + 8))[3];
    handle[22] = item[16];
    ((struct Pair *) (handle + 23))[0] = ((struct Pair *) (item + 17))[0];
    handle[25] = item[19];
    if ((path[0] != 0) && (strchr(path, '.') != 0))
    {
      if (isResourceRegistered(path) != 0)
      {
        if (variant >= 0)
        {
          handle[0] = mrModelCreateFromPath(path, variant, 0);
        }
        else
        {
          handle[0] = mrModelCreateFromPath(path, 0, 0);
        }
      }
      else
      {
        Abend_Log(lbl_803398E4, itemName, path);
      }
    }
  }
  return handle;
}
/* Allocates a child record from *record and stores a back-pointer to record at offset 4. */
/* Create a model handle (caller args pass through to createModelHandle) and store a back-pointer to record at handle offset 4; the handle stays in r3 for the caller. */ void createLinkedModelHandle(s32 *record) {
    *(s32 **)((u8 *)((void *(*)(s32))createModelHandle)(*record) + 4) = record;
}

/* Look up an MRJT sound-archive item by name, copying its value to outValue when
 * that buffer is given. Returns 1 if an item with the name exists, 0 otherwise. */
/* 1 when the sound archive has an MRJT item with this name, copying its value text to valueOut when given. */ s32 hasMRJTItem(s32 itemName, s32 valueOut) {
    extern s32 findMRJTItemByName(s32, s32, s32);
    return findMRJTItemByName(itemName, valueOut, 0) != 0;
}

/* Releases the referenced resource if present, then returns the handle object to its pool. */
/* Tear down a model-handle object: release the MRModel instance it points at (unless the sentinel -1) and give the handle slot back to the global joint pool. */ void destroyModelHandle(s32 *handle) {
    s32 model = *handle;
    if (model != -1) {
        MRModel_ReleaseModel(model);
    }
    objectPoolFree((s32)gJointPool, handle);
}

#pragma push
#pragma processor 750
#pragma opt_propagation off
#pragma scheduling 603
void computeWorldTransform(void *out, void *in, s32 arg2) {
    struct Matrix { s32 m[9]; };
    struct Vector { s32 v[3]; };
    struct Transform { struct Matrix m; struct Vector v; };
    struct Locals {
        struct Transform result;
        struct Matrix mat1;
        struct Vector vec1;
        struct Transform parent;
    } local;
    void *next = *(void **)((u8 *)in + 4);
    if (next) {
        computeWorldTransform(&local.parent, next, arg2);
    } else {
        s32 *src = (s32 *)arg2;
        register s32 a11;
        register s32 a10;
        register s32 a9;
        register s32 a8;
        register s32 a7;
        register s32 a6;
        register s32 a5;
        register s32 a4;
        register s32 a3;
        register s32 a2;
        register s32 a1;
        register s32 a0;
        s32 temp;
        temp = src[0];
        a0=temp; a1=src[1]; a2=src[2]; a3=src[3];
        a4=src[4]; a5=src[5]; a6=src[6]; a7=src[7];
        a8=src[8]; a9=src[9]; a10=src[10]; a11=src[11];
        ((s32 *)&local.parent)[0]=a0; ((s32 *)&local.parent)[1]=a1; ((s32 *)&local.parent)[2]=a2; ((s32 *)&local.parent)[3]=a3;
        ((s32 *)&local.parent)[4]=a4; ((s32 *)&local.parent)[5]=a5; ((s32 *)&local.parent)[6]=a6; ((s32 *)&local.parent)[7]=a7;
        ((s32 *)&local.parent)[8]=a8; ((s32 *)&local.parent)[9]=a9; ((s32 *)&local.parent)[10]=a10; ((s32 *)&local.parent)[11]=a11;
    }
    transformPoint(&local.vec1, (u8 *)in + 0x5C, &local.parent);
    mat33Mul(&local.mat1, (u8 *)in + 0x38, &local.parent);
    transformPoint(&local.result.v, (u8 *)in + 0x2C, &local.mat1);
    mat33Mul(&local.result.m, (u8 *)in + 8, &local.mat1);
    ((struct Transform *)out)->m = local.result.m;
    ((struct Transform *)out)->v = local.result.v;
}
#pragma pop
void computeNodeWorldTransform(void *outTransform, void *node) {
    /* World transform of a model node when there is no extra base transform: compose
     * the node's local 3x3 matrix + translation with its parent chain starting from
     * the identity matrix, and write the 12-word result to outTransform. */
    f32 identity[12];
    identity[0] = 1.0f;
    identity[1] = 0.0f;
    identity[2] = 0.0f;
    identity[3] = 0.0f;
    identity[4] = 1.0f;
    identity[5] = 0.0f;
    identity[6] = 0.0f;
    identity[7] = 0.0f;
    identity[8] = 1.0f;
    identity[9] = 0.0f;
    identity[10] = 0.0f;
    identity[11] = 0.0f;
    computeWorldTransform(outTransform, node, (s32)identity);
}
/* Copy the XYZ world translation that computeWorldTransform produces into outTranslation. */
void computeNodeWorldTranslation(void *outTranslation, void *node, void *parentTransform) {
    f32 world[12];
    computeWorldTransform(world, node, (s32)parentTransform);
    *(f32 *)((u8 *)outTranslation + 0) = world[9];
    *(f32 *)((u8 *)outTranslation + 4) = world[10];
    *(f32 *)((u8 *)outTranslation + 8) = world[11];
}

#pragma push
#pragma small_data off
/* Compute a node's world-space translation from an identity local transform. */
/* Compute the node's world-space translation by transforming with an identity local matrix. */ void getNodeWorldTranslation(void *outTranslation, void *node) {
    f32 identity[12];
    identity[0] = 1.0f;
    identity[1] = 0.0f;
    identity[2] = 0.0f;
    identity[3] = 0.0f;
    identity[4] = 1.0f;
    identity[5] = 0.0f;
    identity[6] = 0.0f;
    identity[7] = 0.0f;
    identity[8] = 1.0f;
    identity[9] = 0.0f;
    identity[10] = 0.0f;
    identity[11] = 0.0f;
    ((void (*)(void *, void *, f32 *))computeNodeWorldTranslation)(outTranslation, node, identity);
}

#pragma push
#pragma processor 750
void setInstanceWorldTransform(const s32 *modelTransform, s32 baseTransformPtr) {
    /* If the model-transform object holds a valid instance id, compute its world
       transform from the parent chain and base transform, then apply it to that instance. */
    s32 worldTransform[12];

    if (*modelTransform != -1) {
        computeWorldTransform(&worldTransform[0], (s32 *)modelTransform, baseTransformPtr);
        MRModel_SetInstanceTransform(*modelTransform, &worldTransform[0]);
    }
}
#pragma pop
/* Return the model object stored as the first word of a model-handle record. */
s32 getModelObjectFromHandle(s32 *handle) {
    return *handle;
}

#pragma push
#pragma processor 750
#pragma opt_propagation off
void setTransformZRotation(s32 transformObj, f32 angle) {
    /* Give the transform object (3x3 matrix at +0x08, translation at +0x2C) a
     * pure rotation by angle about the Z axis, [c s 0; -s c 0; 0 0 1], with
     * zero translation; setTransformMatrix installs the matrix and clears the
     * translation. */
    f32 cosAngle;
    f32 sinAngle;
    Mat3x3 rot;
    Mat3x3 *m = &rot;
    cosAngle = (f32)((double (*)(float))cos)(angle);
    sinAngle = (f32)((double (*)(float))sin)(angle);
    m->x[0] = cosAngle;
    m->x[1] = sinAngle;
    m->x[2] = f32Zero3; /* 0.0f */
    m->x[3] = -sinAngle;
    m->x[4] = cosAngle;
    m->x[5] = f32Zero3; /* 0.0f */
    m->x[6] = f32Zero3; /* 0.0f */
    m->x[7] = f32Zero3; /* 0.0f */
    m->x[8] = f32One2; /* 1.0f */
    setTransformMatrix((void *)transformObj, m);
}
#pragma pop
/* Copy 9 words from src to dst+0x8..0x28 and set dst+0x2C..0x34 to zero (f32Zero3). */
/* Copy a Mat3x3 into the transform object's matrix at +0x08 and clear its translation at +0x2C. */ void setTransformMatrix(void *dst, void *src) {
    f32 zero = f32Zero3;
    s32 *srcWords = (s32 *)src;
    s32 *dstWords = (s32 *)dst;
    f32 *dstFloats = (f32 *)((u8 *)dst + 0x2C);
    s32 word8, word7, word6, word5, word4, word3, word2, word1, word0;
    word0 = srcWords[0];
    word1 = srcWords[1];
    word2 = srcWords[2];
    word3 = srcWords[3];
    word4 = srcWords[4];
    word5 = srcWords[5];
    word6 = srcWords[6];
    word7 = srcWords[7];
    word8 = srcWords[8];
    dstFloats[0] = zero;
    dstFloats[1] = zero;
    dstFloats[2] = zero;
    dstWords[2] = word0;
    dstWords[3] = word1;
    dstWords[4] = word2;
    dstWords[5] = word3;
    dstWords[6] = word4;
    dstWords[7] = word5;
    dstWords[8] = word6;
    dstWords[9] = word7;
    dstWords[10] = word8;
}

#pragma push
#pragma small_data off
/* Returns the position vector held at +0x5C of a model handle (created by createModelHandle). */ float *getModelHandlePosition(void *handle) {
    /* Model-resource helper: return the float vector held at +0x5C of the handle (e.g. a node position). */
    return (float *)((char *)handle + 0x5C);
}

