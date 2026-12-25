void drawTreeVolumes(void);
#include "revolution/MTX/mtxtypes.h"
extern int lbl_8034AC48, lbl_8055FAA8, lbl_8055FAAC;
extern void initTreeHit(void);
extern void registerDebugCounter(void *, void *);
extern int isSoftWaterMapPresent(void);
extern int loadTreeListResource();
extern void pushTreeShadowNode(void *);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int sActiveTreeHandle;
extern int sTreeVolumeList;
extern void *sTreeSystemThread;
int isResourceRegistered(void);
extern float lbl_80564D14;
extern float lbl_80564D18;
int RegisterTextureByName(int, int);
void releasePointerTable(void *);
int releaseEntryObject(void *);
void fn_80128668(void *);
extern int ResourceEntry_GetName(int);
extern void Abend_Panic(const char *, ...);
extern int callWithCallback(void *, int);
/* The tree list loaded from "treelist.trl" (its "TLST" block, held in
   sActiveTreeHandle): entryCount entries of TREE_ENTRY_SIZE bytes at `entries`,
   every entry beginning with the tree's name (findTreeByName looks one up).
   Each entry carries three lists: the frame list at +0x20 and two near
   lists at +0x28 and +0x30 (see loadTreeListResource). */
#define TREE_ENTRY_SIZE 0x38
struct TreeList {
    unsigned int entryCount;
    char *entries;
};
__declspec(section ".data") extern int lbl_8034AB38;
/* Returns a handle for the given resource path if valid and initialized, or -2 on failure. */
/* Register texture `name` (scene id 0) when it resolves to a registered resource; otherwise return the invalid handle -2. */ int loadTreeTextureByName(int name) {
    int valid = 0;
    if (name != 0 && isResourceRegistered() != 0) valid = 1;
    if (valid != 0) return RegisterTextureByName(name, 0);
    return -2;
}

#pragma dont_inline on
  int stricmp(const char *, const char *);
  __declspec(section ".sdata") extern const char lbl_8055CF38[];
#define kDynoName lbl_8055CF38 /* .sdata: "dyno", the material-item name tested below */
#pragma push
#pragma cplusplus on
/* Returns nonzero if the material item's name is "dyno" (case-insensitive). */ extern "C" int UMatItem_IsDyno(void *matItem) {
    /* Returns nonzero if the item's name is "dyno". */
    class UMatNamedItem {
    public:
        virtual const char *getName();
    };
    return stricmp((char *)&kDynoName, ((UMatNamedItem *)matItem)->getName()) == 0;
}
#pragma cplusplus reset
#pragma pop

void *findGridCell(short, short, short);
int UMatItem_IsDyno();
    /* Receiver-preserving tail call to UMatItem's is-dyno predicate: forwards the
   material item in r3 and its boolean result in r3, acting as the "is a dyno item"
   filter predicate in the material-item list. */
/* Tail-call thunk over UMatItem_IsDyno; the dyno-item filter predicate in material-item lists. */ void UMatItem_IsDynoThunk(void) {
    UMatItem_IsDyno();
}

#pragma scheduling invalid_target
/* Insert node at the head of the linked list in the FanInfo grid cell for (x, y, cellSize): node's +0 next becomes the old head and the cell's +4 head becomes node. */ void insertGridCellNode(short x, short y, short cellSize, char *node) {
    /* Insert `node` at the head of the linked list stored in the FanInfo grid cell
     * for (x, y, cellSize): node's next pointer (at +0) becomes the old head,
     * and the cell's head (at +4) is set to `node`. */
    char *cell = findGridCell(x, y, cellSize);
    *(char **)node = *(char **)(cell + 4);
    *(char **)(cell + 4) = node;
}
#pragma scheduling on
/* Grid cell size from a coordinate: the power of two equal to the lowest set bit
 * of (coord + 512) within 9 bits, or 512 when no such bit is set. */
/* Grid cell size from a coordinate: the power of two equal to the lowest set bit of (coord + 512) within 9 bits, or 512 when no such bit is set. */ short gridCellSizeFromCoord(int coord) {
    int mask = 0x1FF;
    short biased = coord + 0x200;
    while ((biased & mask) != 0)
        mask >>= 1;
    return mask + 1;
}

/* Initialize and link each 16-byte entry in a table. */
/* Insert every 16-byte entry of gridTable ({entries at +0, count at +4}) into the spatial grid cell for its (x, y) at +4/+6. */ void linkGridEntries(void *gridTable) {
    char *entry;
    int byteOffset;
    int entryIndex;

    byteOffset = 0;
    entryIndex = 0;
    goto check;
loop:
    entry = *(char **)gridTable + byteOffset;
    insertGridCellNode(*(short *)(entry + 4), *(short *)(entry + 6), gridCellSizeFromCoord(*(short *)(entry + 4)), entry);
    byteOffset += 0x10;
    entryIndex++;
check:
    if (entryIndex < *(int *)((char *)gridTable + 4)) goto loop;
}

/* Fetch the model pointer held at +0xC of the resource referenced by node+4;
   callers pass it to getTreeModelDrawCost to count that model's entries. */
/* Fetch the model pointer held at +0xC of the resource referenced by node+4; callers pass it to getTreeModelDrawCost to count that model's entries. */ void *getTreeModelForDrawCost(void *node) {
    return *(void **)(*(char **)((char *)node + 4) + 0xC);
}

#pragma scheduling on
int registerTreeModelTexture(void *__restrict model) {
    /* Register and return the texture handle of a tree model: take the name of
     * the model's resource (its entry at model+4), panic if the resource system
     * is not up, then load the texture by name. */
    int textureName = ResourceEntry_GetName(*(int *)((char *)model + 4));
    if (isResourceRegistered() == 0)
        Abend_Panic((const char *)&lbl_8034AB38, textureName);
    return callWithCallback(&loadTreeTextureByName, textureName);
}
double mslSqrt(float, float);
#pragma push
#pragma processor 750
// Scaled XZ-plane length of a Vec at `vec`: returns scale * sqrt(x*x + z*z),
// using the IEEE sqrt helper (the second argument it is passed is ignored).
/* Scaled XZ-plane length of a Vec: scale * sqrt(x*x + z*z) via the IEEE sqrt helper (its second argument is ignored). */ float scaledXZLength(void *vec, float scale) {
    float x = *(float *)vec;
    float z = *(float *)((char *)vec + 8);
    float xSquared = x * x;
    float zSquared = z * z;
    float lengthSquared = xSquared + zSquared;
    return scale * (float)mslSqrt(lengthSquared, z);
}
#pragma pop
void PSVECCrossProduct(Vec *, Vec *, Vec *);
void PSVECNormalize(const Vec *, Vec *);
void queryGroundFromPointNoContext(void *, s32, s32);
#pragma push
#pragma scheduling invalid_target
/* Build a tree's ground-aligned placement frame: orthonormalize the basis from the placement vectors, snap the position toward the ground, and write the ground point plus the scaled curve-basis frames. */
void buildGroundAlignedTreeFrame(float *frame, float *outFrame, float *groundPoint, const float *placement, const float *curve)
{
    float groundProbe[3];
    float basisOffset[3];
    volatile int pad;
    float scale;
    float basis6, basis7, basis8;

    frame[9] = placement[0];
    frame[10] = 0.0f;
    frame[11] = placement[1];
    frame[6] = placement[2];
    frame[7] = 0.0f;
    frame[8] = placement[3];
    frame[3] = 0.0f;
    frame[4] = 1.0f;
    frame[5] = 0.0f;
    PSVECCrossProduct((Vec *)(frame + 3), (Vec *)(frame + 6), (Vec *)frame);
    groundProbe[0] = 0.0f;
    groundProbe[1] = 1.0f;
    groundProbe[2] = 0.0f;
    queryGroundFromPointNoContext(frame + 9, (s32)groundProbe, 0);
    groundPoint[0] = groundProbe[0];
    groundPoint[1] = groundProbe[1];
    groundPoint[2] = groundProbe[2];
    frame[10] -= scaledXZLength((void *)groundProbe, curve[21]);
    if (basisOffset == (const float *)((const char *)curve + 0x34)) {
        float m3, x, m0, y, m4, m1, z, m6, m7, m2, m5, m8;
        m3 = frame[3];
        y = curve[14];
        m4 = frame[4];
        m5 = frame[5];
        m0 = frame[0];
        x = curve[13];
        m1 = frame[1];
        m2 = frame[2];
        m6 = frame[6];
        z = curve[15];
        m7 = frame[7];
        m8 = frame[8];
        basisOffset[0] = (z * m6) + ((x * m0) + (y * m3));
        basisOffset[1] = (z * m7) + ((x * m1) + (y * m4));
        basisOffset[2] = (z * m8) + ((x * m2) + (y * m5));
    } else {
        basis6 = frame[6];
        {
            float m6, m0, m3;
            m3 = frame[3];
            m0 = frame[0];
            m6 = basis6;
            basisOffset[0] = (curve[15] * m6) + ((curve[13] * m0) + (curve[14] * m3));
        }
        basis7 = frame[7];
        {
            float m7, m1, m4;
            m4 = frame[4];
            m1 = frame[1];
            m7 = basis7;
            basisOffset[1] = (curve[15] * m7) + ((curve[13] * m1) + (curve[14] * m4));
            if (1) {}
        }
        basis8 = frame[8];
        {
            float m8, m2, m5;
            m5 = frame[5];
            m2 = frame[2];
            m8 = basis8;
            basisOffset[2] = (curve[15] * m8) + ((curve[13] * m2) + (curve[14] * m5));
        }
    }
    scale = placement[4];
    basisOffset[0] *= scale;
    basisOffset[1] *= scale;
    basisOffset[2] *= scale;
    outFrame[9] = frame[9] + basisOffset[0];
    outFrame[10] = frame[10] + basisOffset[1];
    outFrame[11] = frame[11] + basisOffset[2];
    if ((outFrame + 6) == (const float *)((const char *)curve + 0x40)) {
        float m3, x, m0, y, m4, m1, z, m6, m7, m2, m5, m8;
        m3 = frame[3];
        y = curve[17];
        m4 = frame[4];
        m5 = frame[5];
        m0 = frame[0];
        x = curve[16];
        m1 = frame[1];
        m2 = frame[2];
        m6 = frame[6];
        z = curve[18];
        m7 = frame[7];
        m8 = frame[8];
        outFrame[6] = (z * m6) + ((x * m0) + (y * m3));
        outFrame[7] = (z * m7) + ((x * m1) + (y * m4));
        outFrame[8] = (z * m8) + ((x * m2) + (y * m5));
    } else {
        basis6 = frame[6];
        {
            float m6, m0, m3;
            m3 = frame[3];
            m0 = frame[0];
            m6 = basis6;
            outFrame[6] = (curve[18] * m6) + ((curve[16] * m0) + (curve[17] * m3));
        }
        basis7 = frame[7];
        {
            float m7, m1, m4;
            m4 = frame[4];
            m1 = frame[1];
            m7 = basis7;
            outFrame[7] = (curve[18] * m7) + ((curve[16] * m1) + (curve[17] * m4));
            if (1) {}
        }
        basis8 = frame[8];
        {
            float m8, m2, m5;
            m5 = frame[5];
            m2 = frame[2];
            m8 = basis8;
            outFrame[8] = (curve[18] * m8) + ((curve[16] * m2) + (curve[17] * m5));
        }
    }
    outFrame[0] = 1.0f;
    outFrame[1] = 0.0f;
    outFrame[2] = 0.0f;
    PSVECCrossProduct((Vec *)(outFrame + 6), (Vec *)outFrame, (Vec *)(outFrame + 3));
    PSVECCrossProduct((Vec *)(outFrame + 3), (Vec *)(outFrame + 6), (Vec *)outFrame);
    PSVECNormalize((Vec *)(outFrame + 3), (Vec *)(outFrame + 3));
    PSVECNormalize((Vec *)outFrame, (Vec *)outFrame);
    scale = placement[4];
    frame[0] *= scale;
    frame[1] *= scale;
    frame[2] *= scale;
    frame[3] *= scale;
    frame[4] *= scale;
    frame[5] *= scale;
    frame[6] *= scale;
    frame[7] *= scale;
    frame[8] *= scale;
}
#define TUBE_TAG 0x54554245          /* fourcc stored at +0x18 of TUBE collision shapes (see text_8015EBF8_.c) */
#pragma cplusplus on
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void *createTreeVolumeTube(const void *curve, int shapeType, float scale) {
    /* Ring-allocates a 0x2C-byte TUBE-tagged collision shape from the "tree-volume"
       ring, fills it with two scaled curve floats (+0x24/+0x28) plus defaults
       (+0x10=50000.0f, +0x14=0.2f, +0x20=100), then calls the vtable's slot-0x40
       setter to store shapeType at +0x20 (0x3EB is the subtype the base ctor tweaks). */
    class Dummy {
    public:
        virtual void m0() = 0;
        virtual void m1() = 0;
        virtual void m2() = 0;
        virtual void m3() = 0;
        virtual void m4() = 0;
        virtual void m5() = 0;
        virtual void m6() = 0;
        virtual void m7() = 0;
        virtual void m8() = 0;
        virtual void m9() = 0;
        virtual void m10() = 0;
        virtual void m11() = 0;
        virtual void m12() = 0;
        virtual void m13() = 0;
        virtual void m14(int) = 0;
    };
    extern void *operatorNew(int, int);
    extern int treeVolumeRingLabel[], sTubeShapeVtable[];
    float value = 50000.0f;
    float curveA, curveB;
    curveB = *(const float *)((const char *)curve + 0x1C);
    curveA = *(const float *)((const char *)curve + 0x18);
    float b = curveB * scale;
    float a = curveA * scale;
    char *tube = (char *)operatorNew(0x2C, (int)&treeVolumeRingLabel);
    if (tube != 0) {
        *(int *)(tube + 0xC) = 0;
        *(int *)(tube + 4) = 0;
        *(int *)(tube + 8) = 0;
        *(int *)(tube + 0x18) = TUBE_TAG;
        *(float *)(tube + 0x10) = value;
        *(float *)(tube + 0x14) = 0.2f;
        *(int *)(tube + 0x20) = 100;
        *(int *)(tube + 0x1C) = 0;
        *(float *)(tube + 0x24) = b;
        *(float *)(tube + 0x28) = a;
        *(void **)tube = &sTubeShapeVtable;
    }
    ((Dummy *)tube)->m14(shapeType);
    return tube;
}
#pragma cplusplus reset

struct CurveData {
    int w0, w1, w2, w3, w4, w5;
    float f6;
    float f7;
};
struct Arg2 {
    char pad[0x28];
    int val28;
    int type2c;
    u8 flag30;
    char pad31[3];
    struct CurveData curve;
};
extern void buildGroundAlignedTreeFrame();
extern int addTreeToClass(void *, int);
extern void *createStaticObjectInstance(void *, void *, int);
extern int lbl_8055FAB0;
extern float lbl_80564D14, lbl_80564D24, lbl_80564D28;
#pragma opt_common_subs off
void fn_802BCA8C(void *arg0, void *arg1, struct Arg2 *arg2)
{
  struct CurveData curveData;
  char sp28[0x38];
  int value;
  void *result;
  float scale;
  int flag;
  buildGroundAlignedTreeFrame(((char *) arg0) + 0xC, sp28, arg0, arg1, arg2);
  value = addTreeToClass(((char *) arg0) + 0xC, arg2->val28);
  if ((*((unsigned char *) (&lbl_8055FAB0))) != 0)
  {
    scale = *((volatile float *) (((char *) arg1) + 0x10));
    result = createStaticObjectInstance(createTreeVolumeTube(&arg2->curve, arg2->type2c, scale), sp28, value);
    *((void **) (((char *) arg0) + 0x3C)) = result;
    flag = *((volatile unsigned char *) (&arg2->flag30));
    *((float *) (((char *) arg0) + 0x40)) = (*((float *) (((char *) arg0) + 0x34))) - (*((float *) (((char *) result) + 0x28)));
    if ((flag != 0) && (arg2->type2c != 0x74))
    {
      float f3 = arg2->curve.f6;
      float f2 = arg2->curve.f7;
      float f0;
      int w4;
      int w3;
      int w2;
      int w1;
      int w0;
      int w5;
      curveData.f6 = f3;
      f2 = f2 + lbl_80564D24;
      w5 = arg2->curve.w5;
      w1 = arg2->curve.w1;
      w2 = arg2->curve.w2;
      w3 = arg2->curve.w3;
      w4 = arg2->curve.w4;
      scale = *((volatile float *) (((char *) arg1) + 0x10));
      w0 = arg2->curve.w0;
      curveData.w0 = w0;
      curveData.w1 = w1;
      curveData.w2 = w2;
      curveData.w3 = w3;
      curveData.w4 = w4;
      curveData.w5 = w5;
      curveData.f7 = f2;
      f0 = f3 + lbl_80564D28;
      curveData.f6 = f0;
      createStaticObjectInstance(createTreeVolumeTube(&curveData, 0x3EB, scale), sp28, value);
    }
  }
  else
  {
    float neg = lbl_80564D14;
    *((void **) (((char *) arg0) + 0x3C)) = 0;
    *((float *) (((char *) arg0) + 0x40)) = neg;
  }
  *((int *) (((char *) arg0) + 4)) = 0;
}
#pragma opt_common_subs reset
extern void getQuietValueFile(void);
extern void MRModel_LoadModel(void);
extern void *callOneArgThunk(void *, const char *);
extern void *callCallback(void *, int);
extern int registerTreeModelTexture(void *);
void releaseTreeListWrapper(int *);
void releaseTextureRef(int);
int MRModel_ReleaseResource(int);
void releaseValueFile();
extern int getTreeModelDrawCost(void *);
extern int surfaceTypeFromName(void);
extern int addTreeClass(void *);
extern float PSVECMag(const Vec *);
extern void PSVECNormalize(const Vec *, Vec *);
extern int lbl_8034AB38;
extern void *sTreeValueFile;
__declspec(section ".sdata") extern const char lbl_8055CF40[];
__declspec(section ".sdata") extern const char lbl_8055CF48[];
__declspec(section ".sdata") extern const char lbl_8055CF50[];
__declspec(section ".sdata") extern const char lbl_8055CF58[];
__declspec(section ".sdata") extern const char lbl_8055CF60[];
extern float halfExtentScale;
__declspec(section ".data") extern int lbl_8034AB38;
__declspec(section ".data") extern int sTreeVolumeList;
extern void *getTreeModelForDrawCost(void *);
#pragma push
#pragma scheduling invalid_target
#pragma push
#pragma cplusplus on
extern "C" void fn_802BCBDC(void) {
    class Query {
    public:
        virtual void m0();
        virtual Query *getItem(int);
        virtual void m2();
        virtual void *getString(const char *);
        virtual const char *getStringDefault(const char *, const char *);
        virtual void m5();
        virtual void m6();
        virtual float getFloat(const char *);
        virtual float getFloatDefault(const char *, float);
        virtual void m9();
        virtual int getBoolDefault(const char *, int);
        virtual Vec get(const char *);
        virtual void m12();
        virtual void m13();
        virtual void m14();
        virtual void m15();
        virtual void m16();
        virtual void m17();
        virtual void m18();
        virtual void m19();
        virtual void m20();
        virtual void *getAttr23(const char *);
    };
    char *entry;
    register s32 count;
    register Query *item;
    register unsigned long i;
    void *list;
    char *rdata = (char *)&lbl_8034AB38;
    float half;
    Vec bounds[2];
    Vec center;
    float dx, nx, dy, dz;
    float cx, cy, cz;
    void *value;

    list = callOneArgThunk(getQuietValueFile, rdata + 0x28);
    sTreeValueFile = list;
    if (!list)
        return;
    half = halfExtentScale;
    for (i = 0; (item = ((Query *)sTreeValueFile)->getItem(i)) != 0; i++) {
        if (((int (*)(void *))UMatItem_IsDynoThunk)(item) != 0) {
            count = *(int *)((char *)&sTreeVolumeList + 4);
            entry = *(char **)&sTreeVolumeList + count * 0x60;
            *(int *)((char *)&sTreeVolumeList + 4) = count + 1;
            *(void **)entry = item->getString(lbl_8055CF40);
            *(void **)(entry + 4) = item->getAttr23(rdata + 0x38);
            value = item->getString(rdata + 0x44);
            *(void **)(entry + 0x18) = callCallback(MRModel_LoadModel, (int)value);
            *(void **)(entry + 0x1C) = getTreeModelForDrawCost(*(void **)(entry + 0x18));
            *(int *)(entry + 0x20) = registerTreeModelTexture(*(void **)(entry + 0x18));
            *(int *)(entry + 0x24) = getTreeModelDrawCost(*(void **)(entry + 0x1C));
            value = item->getString(rdata + 0x50);
            *(void **)(entry + 8) = callCallback(MRModel_LoadModel, (int)value);
            *(void **)(entry + 0xC) = getTreeModelForDrawCost(*(void **)(entry + 8));
            *(int *)(entry + 0x10) = registerTreeModelTexture(*(void **)(entry + 8));
            *(int *)(entry + 0x14) = getTreeModelDrawCost(*(void **)(entry + 0xC));
            *(float *)(entry + 0x5C) = item->getFloatDefault(rdata + 0x5C, 0.0f);
            *(unsigned char *)(entry + 0x30) = item->getBoolDefault(rdata + 0x68, 1);
            item->getStringDefault(rdata + 0x74, lbl_8055CF48);
            *(int *)(entry + 0x2C) = surfaceTypeFromName();
            *(int *)(entry + 0x28) = addTreeClass(item);
            *(Vec *)&bounds[0].x = item->get(lbl_8055CF50);
            *(Vec *)&bounds[1].x = item->get(lbl_8055CF58);
            {
                register float minX = bounds[0].x, minY = bounds[0].y, minZ = bounds[0].z;
                float maxX = bounds[1].x, maxY = bounds[1].y, maxZ = bounds[1].z;
                dx = maxX - minX;
                nx = minX - maxX;
                dy = maxY - minY;
                dz = maxZ - minZ;
                cx = minX + half * dx;
                cy = minY + half * dy;
                cz = minZ + half * dz;
            }
            *(float *)(entry + 0x34) = cx;
            *(float *)(entry + 0x38) = cy;
            *(float *)(entry + 0x3C) = cz;
            center.z = cz;
            center.x = cx;
            center.y = cy;
            *(float *)(entry + 0x40) = nx;
            *(float *)(entry + 0x44) = bounds[0].y - bounds[1].y;
            *(float *)(entry + 0x48) = bounds[0].z - bounds[1].z;
            *(float *)(entry + 0x4C) = PSVECMag((Vec *)(entry + 0x40)) * half;
            PSVECNormalize((Vec *)(entry + 0x40), (Vec *)(entry + 0x40));
            *(float *)(entry + 0x50) = item->getFloat(lbl_8055CF60);
            *(float *)(entry + 0x54) = item->getFloat(rdata + 0x80);
            *(int *)(entry + 0x58) = 0;
        }
    }
}

#pragma push
#pragma scheduling off
extern "C" void finalizeTreeVolumes(void) {
    /* Tree-volume subsystem finalizer (the Subsystem_Finalize step of shutdownTreeSystem):
       release every TreeVolume's treelist wrapper (+0x58), far model (+0x18) and its
       light texture (+0x20), near model (+8) and its texture (+0x10), then clear the
       list count and release the tree value file fn_802BCBDC loaded. */
    char *entry;
    int offset;
    int i;
    void *valueFile;
    int *count = (int *)((char *)&sTreeVolumeList + 4);
    i = 0;
    offset = 0;
    for (; i < *count; i++) {
        entry = *(char **)&sTreeVolumeList + offset;
        releaseTreeListWrapper((int *)(entry + 0x58));
        releaseTextureRef(*(int *)(entry + 0x20));
        MRModel_ReleaseResource(*(int *)(entry + 0x18));
        *(int *)(entry + 0x18) = 0;
        releaseTextureRef(*(int *)(entry + 0x10));
        MRModel_ReleaseResource(*(int *)(entry + 8));
        *(int *)(entry + 8) = 0;
        offset += 0x60;
    }
    valueFile = sTreeValueFile;
    *count = 0;
    if (valueFile != 0) {
        releaseValueFile(valueFile);
        sTreeValueFile = 0;
    }
}
#pragma pop
/* Release and clear the object pointer stored at *slot: if non-null, destroy
 * the subobjects held at +8 and +4, run releaseEntryObject on the object, free it
 * with fn_80128668, and set *slot to null. */
/* If *wrapperSlot is non-null, release its +8 and +4 pointer tables and +0 entry object via the ring heap, then null the slot. */ void releaseTreeListWrapper(int *wrapperSlot) {
    int wrapper;
    wrapper = *wrapperSlot;
    if (wrapper != 0) {
        if (wrapper != 0) {
            releasePointerTable((char *)wrapper + 8);
            releasePointerTable((char *)wrapper + 4);
            releaseEntryObject((void *)wrapper);
            fn_80128668((void *)wrapper);
        }
        *wrapperSlot = 0;
    }
}

#pragma pop

/* Returns the cached value at +4 of the first item in the container held at entry+0x58,
 * or 0 when the entry's context (+4) or the container is null. */
/* Cached value (+0x04) of a tree volume's first frame-list point, or 0 when the volume has no param object (+0x04) or no treelist wrapper (+0x58). */ int getTreeVolumeFirstPointValue(void *treeVolume) {
    int pointValue = 0;
    if (*(int *)((char *)treeVolume + 4) != 0) {
        void **frameList = *(void ***)((char *)treeVolume + 0x58);
        if (frameList != 0)
            pointValue = *(int *)((char *)*frameList + 4);
    }
    return pointValue;
}

int strcmp(const char *, const char *);
int fn_802BA580(int, float *, float);
/* Recompute every frame point's cached value (+0x04) of a tree volume's treelist from the point's world position and radius; skipped when the volume has no param object or no treelist wrapper. */ void refreshTreePointValues(void *volume) {
    /* Refresh each list entry's computed value from its position/radius via fn_802BA580. */
    char *point;
    char *frameList;
    void *lightObject;
    int pointOffset;
    int pointCount;
    int pointIndex;
    float pointPos[2];

    if (*(int *)((char *)volume + 4) != 0 && (lightObject = *(void **)((char *)volume + 0x58)) != 0) {
        frameList = *(char **)lightObject;
        pointCount = *(int *)(frameList + 4);
        pointIndex = 0;
        pointOffset = 0;
        while (pointIndex < pointCount) {
            int treeParam;
            float pointRadius;
            lightObject = *(void **)((char *)volume + 0x58);
            frameList = *(char **)lightObject;
            point = *(char **)frameList + pointOffset;
            pointPos[0] = *(float *)(point + 0x30);
            pointPos[1] = *(float *)(point + 0x38);
            pointRadius = *(float *)(point + 0x1c);
            treeParam = *(int *)((char *)volume + 4);
            *(int *)(point + 4) = fn_802BA580(treeParam, pointPos, pointRadius);
            pointOffset += 0x44;
            pointIndex++;
        }
    }
}

#pragma push
#pragma use_lmw_stmw off
/* Find a tree by name in the loaded tree list: its entries are TREE_ENTRY_SIZE
   bytes each and start with the tree's name. Returns the entry, or 0 when the
   list holds no tree of that name. */
/* Find a tree by name in the loaded tree list; returns its entry or 0. */ void *findTreeByName(void *treeList, const char *name) {
    unsigned int offset;
    unsigned int entryCount = ((struct TreeList *)treeList)->entryCount;
    char *entries;
    unsigned int index = 0;
    offset = 0;
    while (index < entryCount) {
        entries = ((struct TreeList *)treeList)->entries;
        if (strcmp(entries + offset, name) == 0)
            return entries + index * TREE_ENTRY_SIZE;
        offset += TREE_ENTRY_SIZE;
        index++;
    }
    return 0;
}

#pragma push
#pragma processor 750
int loadTreeListResource(void *arg0)
{
  extern void *getResourceData(void *, unsigned int, unsigned int *, int, int, unsigned char *);
  extern void *operatorNew(int, int);
  extern void *fn_802BD414(int, volatile int *);
  extern void *fn_802BD478(int, volatile int *);
  extern void swapTreeListBlock(void *, int);
  extern void PumpSystemTasks(void);
  register char *strings = (char *) (&lbl_8034AB38);
  unsigned int spC = 0;
  unsigned char sp8;
  void *object = getResourceData(strings + 0x8C, 0x544C5354, &spC, 0, 0, &sp8);
  sActiveTreeHandle = (int) object;
  if (object != 0)
  {
    if (spC == 2)
    {
      if (sp8 != 0)
      {
        swapTreeListBlock(object, (int) (((char *) object) + 8));
      }
      {
        register float normalization = lbl_80564D18;
        register void *zero = 0;
        register int offset = 0;
        register int index = 0;
        while (index < (*((int *) (((char *) (&sTreeVolumeList)) + 4))))
        {
          register char *entry = (*((char **) (&sTreeVolumeList))) + offset;
          const char *name = *((const char **) entry);
          void *descriptor = findTreeByName((void *) sActiveTreeHandle, name);
          if (descriptor != 0)
          {
            void *wrapper = operatorNew(0xC, (int) (strings + 0x9C));
            if (wrapper != 0)
            {
              *((void **) wrapper) = ((void *(*)(int, volatile int *)) fn_802BD414)((int) (strings + 0xA8), (volatile int *) (((char *) descriptor) + 0x20));
              *((void **) (((char *) wrapper) + 4)) = ((void *(*)(int, volatile int *)) fn_802BD478)((int) (strings + 0xB8), (volatile int *) (((char *) descriptor) + 0x28));
              *((void **) (((char *) wrapper) + 8)) = ((void *(*)(int, volatile int *)) fn_802BD478)((int) (strings + 0xB8), (volatile int *) (((char *) descriptor) + 0x30));
              {
                int pointCount = *((int *) (((char *) (*((void **) wrapper))) + 4));
                int pointIndex = 0;
                int pointOffset = 0;
                volatile float sp[5];
                while (pointIndex < pointCount)
                {
                  char *point = (*((char **) (*((void **) wrapper)))) + pointOffset;
                  volatile float *pointValues = (volatile float *) point;
                  float x;
                  float xx;
                  float z;
                  float zz;
                  float xValue;
                  float zValue;
                  float scale;
                  double root;
                  sp[0] = *((float *) (point + 0x30));
                  sp[1] = *((float *) (point + 0x38));
                  sp[4] = PSVECMag((const Vec *) (point + 0x24));
                  x = pointValues[9];
                  sp[2] = x;
                  xx = x * x;
                  z = pointValues[11];
                  sp[3] = z;
                  zz = z * z;
                  root = mslSqrt(zz + xx, z);
                  xValue = sp[2];
                  zValue = sp[3];
                  scale = normalization / ((float) root);
                  sp[2] = xValue * scale;
                  sp[3] = zValue * scale;
                  fn_802BCA8C((*((char **) (*((void **) wrapper)))) + pointOffset, (void *) sp, (struct Arg2 *) entry);
                  if ((pointIndex & 0x3F) == 0)
                  {
                    PumpSystemTasks();
                  }
                  pointOffset += 0x44;
                  pointIndex += 1;
                }

              }
              linkGridEntries(*((void **) (((char *) wrapper) + 4)));
              linkGridEntries(*((void **) (((char *) wrapper) + 8)));
            }
            *((void **) (entry + 0x58)) = wrapper;
          }
          else
          {
            *((void **) (entry + 0x58)) = zero;
          }
          offset += 0x60;
          index += 1;
        }

      }
    }
    else
    {
      ((void (*)(void *)) Abend_Panic)(strings + 0xC8);
    }
  }
}
#pragma pop

#pragma pop
void *operatorNew(int, int);
int strcmp(const char *, const char *);
int fn_802BA580(int, float *, float);
#pragma push
#pragma cplusplus on
void *fn_802BD414(int arg0, volatile int *arg1)
{
  volatile int *result = (volatile int *) operatorNew(0xC, arg0);
  if (result != 0)
  {
    int first = arg1[0];
    int zero = 0;
    result[0] = arg1[1];
    result[2] = first;
    result[1] = zero;
    result[1] = result[1] + arg1[0];
  }
  return (void *) result;
}
#pragma pop
void *fn_802BD478(int arg0, volatile int *arg1)
{
  volatile int *result = (volatile int *) operatorNew(0xC, arg0);
  if (result != 0)
  {
    int first = arg1[0];
    result[0] = arg1[1];
    result[2] = first;
    result[1] = 0;
    result[1] = result[1] + arg1[0];
  }
  return (void *) result;
}
#pragma pop
/* Byte-swap the loaded treelist.trl TLST block in place and add loadBase to every stored offset to turn them into pointers. */ void swapTreeListBlock(void *block, int loadBase) {
    extern void fn_802BD69C(void *, int);
    extern void fn_802BD5B0(void *, int);
#define SwapTreeFrameList fn_802BD69C
#define SwapTreeNearList  fn_802BD5B0
#define RelocateOffset    relocateTreeOffset
    /* RealName: SwapTreeListBlock. Byte-swap the loaded "treelist.trl" TLST
       block in place and relocate its offsets: convert the header and each
       tree entry's frame list (+0x20) and near lists (+0x28/+0x30) from
       big-endian, then add `dataBase` to every stored offset to turn it into
       a real pointer. */
    unsigned char *bytes = block;
    struct TreeList *list = block;
    char *entry;
    int offset;
    unsigned int index;
    unsigned char b7, b2, b3, b0, b1, b4, b5;
    b4 = bytes[4]; b5 = bytes[5];
    b7 = bytes[7];
    bytes[4] = b7; b0 = bytes[0]; b3 = bytes[3]; bytes[7] = b4;
    b1 = bytes[1]; b2 = bytes[2]; bytes[5] = bytes[6]; bytes[6] = b5;
    bytes[0] = b3; bytes[3] = b0; bytes[1] = b2; bytes[2] = b1;
    *(int *)(bytes + 4) = RelocateOffset(*(int *)(bytes + 4), loadBase);
    index = 0;
    offset = 0;
    while (index < list->entryCount) {
        entry = list->entries + offset;
        SwapTreeFrameList(entry + 0x20, loadBase);
        SwapTreeNearList(entry + 0x28, loadBase);
        SwapTreeNearList(entry + 0x30, loadBase);
        offset += TREE_ENTRY_SIZE;
        index++;
    }
#undef SwapTreeFrameList
#undef SwapTreeNearList
#undef RelocateOffset
}
#pragma pop

/* Return the sum of two integers (used to advance a stored value by a delta). */
/* Relocate a treelist.trl offset: add the block's load base so a stored relative offset becomes a real pointer. */ int relocateTreeOffset(int storedOffset, int loadBase) { return storedOffset + loadBase; }

#pragma cplusplus on
extern "C" void fn_802BD5B0(void *arg0, int arg1) {
    extern int addInts(int, int);
    extern float lbl_80564D30;
    unsigned char *p = (unsigned char *)arg0;
    unsigned char tmp;
    unsigned char *entry;
    int offset;
    unsigned int i;
    float zero;
    unsigned char b7, b2, b3, b0, b1, b4, b5;
    b4 = p[4]; b5 = p[5];
    b7 = p[7];
    p[4] = b7; b0 = p[0]; b3 = p[3]; p[7] = b4;
    b1 = p[1]; b2 = p[2]; p[5] = p[6]; p[6] = b5;
    p[0] = b3; p[3] = b0; p[1] = b2; p[2] = b1;
    *(int *)(p + 4) = addInts(*(int *)(p + 4), arg1);
    i = 0; zero = -1.0f; offset = 0;
    while (i < *(unsigned int *)p) {
        unsigned char tmp;
        entry = *(unsigned char **)(p + 4) + offset;
        tmp = entry[4]; entry[4] = entry[5]; entry[5] = tmp;
        tmp = entry[6]; entry[6] = entry[7]; entry[7] = tmp;
        tmp = entry[8]; entry[8] = entry[9]; entry[9] = tmp;
        tmp = entry[10]; entry[10] = entry[11]; entry[11] = tmp;
        *(float *)(entry + 12) = zero;
        offset += 0x10; i++;
    }
}
#pragma cplusplus reset

/* Return the sum of two integers (used to advance a stored value by a delta). */
/* Returns value + delta. */ int addInts(int value, int delta) { return value + delta; }

#pragma push
void fn_802BD69C(void *arg0, int arg1)
{
  extern int relocateFrameListOffset(int, int);
  unsigned char *p = arg0;
  long i;
  unsigned char b7;
  unsigned long offset;
  unsigned char *entry;
  unsigned char b2;
  unsigned char b3;
  unsigned char b0;
  unsigned char b1;
  unsigned char b4;
  unsigned char b5;
  unsigned char tmp;
  b4 = p[4];
  b5 = p[5];
  b7 = p[7];
  p[4] = b7;
  b0 = p[0];
  b3 = p[3];
  p[7] = (s32)b4;
  b1 = p[1];
  b2 = p[2];
  p[5] = p[6];
  p[6] = b5;
  p[0] = b3;
  p[3] = (s32)b0;
  p[1] = b2;
  p[2] = b1;
  *((int *) (p + 4)) = relocateFrameListOffset(*((int *) (p + 4)), arg1);
  offset = 0;
  i = 0;
  while (i < (*((unsigned int *) p)))
  {
    int j;
    entry = ((*((unsigned char **) (p + 4))) + offset) + 0xC;
    for (j = 0; j < 2; j++, entry += 0x18)
    {
      tmp = entry[0];
      entry[0] = entry[3];
      entry[3] = tmp;
      i = entry[1];
      entry[1] = entry[2];
      tmp = i;
      entry[2] = tmp;
      tmp = entry[4];
      entry[4] = entry[7];
      entry[7] = tmp;
      tmp = entry[5];
      entry[5] = entry[6];
      entry[6] = tmp;
      tmp = entry[8];
      entry[8] = entry[0xB];
      entry[0xB] = tmp;
      tmp = entry[9];
      entry[9] = entry[0xA];
      entry[0xA] = (int)tmp;
      offset = 0xC;
      tmp = entry[0xC];
      entry[offset] = entry[0xF];
      entry[0xF] = tmp;
      tmp = entry[0xD];
      entry[0xD] = entry[0xE];
      entry[0xE] = tmp;
      tmp = entry[0x10];
      entry[0x10] = entry[0x13];
      entry[0x13] = tmp;
      tmp = entry[0x11];
      entry[0x11] = entry[0x12];
      entry[0x12] = tmp;
      tmp = entry[0x14];
      entry[0x14] = entry[0x17];
      entry[0x17] = tmp;
      tmp = entry[0x15];
      entry[0x15] = entry[0x16];
      entry[0x16] = tmp;
    }

    offset += 0x44;
    i += 1;
  }

}
#pragma scheduling on
#pragma pop

// Relocation fixup helper: add a delta to a stored pointer/value and return the adjusted result.
/* Relocate a frame-list offset: add the block's load base so a stored relative offset becomes a real pointer. */ int relocateFrameListOffset(int storedOffset, int loadBase) { return storedOffset + loadBase; }

__declspec(section ".data") extern int lbl_8034AC48;
#pragma scheduling invalid_target
extern int __cntlzw(unsigned int);
#pragma scheduling invalid_target
/* Tree-system startup for a level: primes the tree-hit and tree-descriptor
   subsystems, registers the two debug counters, loads the tree list when a
   software map is present, and creates and publishes the System dispatch
   object. */
/* Level-start setup for the tree systems: prime tree-hit/descriptor state, register the debug counters, load the tree list, and publish the tree System object. */ void initTreeSystems(void) {
#define treeStrings     lbl_8034AB38
#define counterHits     lbl_8055FAA8
#define counterCost     lbl_8055FAAC
#define noMapFlag       lbl_8055FAB0
#define systemObject    sTreeSystemThread
#define objectVtable    lbl_8034AC48
#define InitTreeHit     initTreeHit
#define InitTreeDesc    fn_802BCBDC
#define RegisterCounter registerDebugCounter
#define HasMapTexture   isSoftWaterMapPresent
#define LoadTreeList    loadTreeListResource
#define AllocNamed      operatorNew
#define InitDispatch    pushTreeShadowNode

    char *treeNames = (char *)&treeStrings;
    void *newObject;
    int hasWaterMap;

    InitTreeHit();
    InitTreeDesc();
    RegisterCounter(treeNames + 0xE8, &counterHits);
    RegisterCounter(treeNames + 0xF4, &counterCost);
    hasWaterMap = HasMapTexture();
    *(char *)&noMapFlag = hasWaterMap == 0;
    if (hasWaterMap != 0) {
        ((void (*)(void))LoadTreeList)();
    }
    newObject = AllocNamed(8, (int)(treeNames + 0x104));
    if (newObject != 0) {
        InitDispatch(newObject);
        *(void **)((char *)newObject + 4) = &objectVtable;
    }
    systemObject = newObject;
    return;

#undef treeStrings
#undef counterHits
#undef counterCost
#undef noMapFlag
#undef systemObject
#undef objectVtable
#undef InitTreeHit
#undef InitTreeDesc
#undef RegisterCounter
#undef HasMapTexture
#undef LoadTreeList
#undef AllocNamed
#undef InitDispatch
}
#pragma scheduling on
/* Chained initializer: parses the tree/resource data (loadTreeListResource) and then
 * sets up each entry's render state (initTreeClassEntries). */
/* Loads the tree list resource (loadTreeListResource), then initializes the tree class entries (initTreeClassEntries). */ void initTreeVolumesAndClasses(void* unusedParam) {
    initTreeClassEntries(loadTreeListResource(unusedParam));
}

void finalizeTreeVolumes(void);
void releaseResource(void);
void shutdownTreeHit(void);
void deleteThreads__6SystemFv_802BDCA4(void **);
/* Shuts down the tree subsystem: finalize the volumes, release the active
   tree handle if one is loaded, tear down treehit, then destroy the system
   thread object stored in sTreeSystemThread. */
void shutdownTreeSystem(void) {
    int handle;

    finalizeTreeVolumes();
    handle = sActiveTreeHandle;
    if (handle != 0) {
        ((int (*)(int))releaseResource)(handle);
        sActiveTreeHandle = 0;
    }
    shutdownTreeHit();
    deleteThreads__6SystemFv_802BDCA4(&sTreeSystemThread);
}

extern int lbl_8034AB38, lbl_8034AC48;
extern int lbl_8055FAA8, lbl_8055FAAC, lbl_8055FAB0;
extern void *sTreeSystemThread;
#pragma push
#pragma cplusplus on
/* Deletes the System thread object stored in *threadSlot, if any, then clears the slot. */
extern "C" void deleteThreads__6SystemFv_802BDCA4(void **threadSlot) {
    class Base {
    public:
        void *unk0;
    };
    class ThreadObject : public Base {
    public:
        virtual void dummy1();
        virtual void dummy2();
        virtual void destroy(int);
    };
    ThreadObject *thread = *(ThreadObject **)threadSlot;
    if (thread) {
        if (thread)
            thread->destroy(1);
        *(ThreadObject **)threadSlot = 0;
    }
}
#pragma cplusplus reset
#pragma pop
void unlinkAndFreeNode(void*, unsigned int);
#pragma push
#pragma scheduling invalid_target
/* Release the pointer list stored at *slot (an owner's +4 / +8 subobject slot, see
 * releaseTreeListWrapper): clear its { item array, count, capacity } header, free it with
 * fn_80128668 and set the slot to null. */
/* Releases the pointer list at *ownerSlot: clears its {items, count, capacity} header, frees it via the ring allocator (id 3) and nulls the slot. */ void releasePointerTable(void *ownerSlot) {
    struct PtrTable {
        /* 0x0 */ void **items;
        /* 0x4 */ int count;
        /* 0x8 */ int capacity;
    } *table = *(void **)ownerSlot;

    if (table) {
        if (table) {
            table->items = 0;
            table->count = 0;
            table->capacity = 0;
            fn_80128668(table);
        }
        *(void **)ownerSlot = 0;
    }
}

/* Clears the 3-word object at *ownerSlot, frees it via the ring allocator (id 3) and nulls the slot. */ int releaseEntryObject(void *ownerSlot) {
    /* Clear the 3-word object stored at *slot, free it (mode 3), and clear the slot. */
    void *object = *(void **)ownerSlot;
    if (object) {
        if (object) {
            *(int *)object = 0;
            ((int *)object)[1] = 0;
            ((int *)object)[2] = 0;
            fn_80128668(object);
        }
        *(void **)ownerSlot = 0;
    }
}

#pragma pop
/* Destructor for nw4hbm::snd::MemorySoundArchive: runs base destruction with
 * shouldDelete=0, then if requested frees this object. Returns this. */
long __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_802BDCFC(long self, long shouldDelete) {
    if (self != 0) {
        unlinkAndFreeNode((void *)self, 0);
        if (shouldDelete > 0) {
            fn_80128668((void *)self);
        }
    }
    return self;
}

/* Forward to the instanced debug-entry drawer (drawDebugEntries / drawTreeVolumes),
 * used here to draw pending entries during a scene transition. */
/* Tail-call thunk over drawTreeVolumes; draws pending tree-volume entries during a scene transition. */ void drawTreeVolumesThunk(void) {
    drawTreeVolumes();
}

/* Per-frame tree pass: latches the frame clock, advances the tree hit-swing
 * animation, then draws the tree volumes. */
void updateAndDrawTreeVolumes(void) {
    getGameTimeSeconds();
    updateTreeHitSwings();
    if (debugDrawEnabledFlag() != 0) {
        drawTreeVolumes();
    }
}

extern int lbl_8055FAA8;
extern int lbl_8055FAAC;
extern float lbl_80564D4C;
void enableCpuLighting(void);
int debugDrawEnabledFlag(void);
void getSwlMapTextureSlot(void);
void DrawList_ResetAndBeginMode2(void);
void fn_802DC71C(int, int);
void buildCameraBasis(float *);
char *GetRacerEntry(int);
float PSVECSquareDistance(void *, void *);
void fn_802DCAE4(int, float *, float);
void fn_802DC8B4(void);
void DrawList_RestoreNormalMode(void);
void disableCpuLighting(void);

/* One "tree-volume" entry of the list at sTreeVolumeList (fn_802BCBDC fills one in
 * per tree-volume item, loadTreeListResource hangs the treelist.trl wrapper on it at
 * +0x58).  The CPU-light pass reads the far model's light handle (+0x1C) and
 * texture set (+0x20), that model's level (+0x24) and the wrapper (+0x58). */
#define TREE_VOLUME_SIZE 0x60
struct TreeVolume {
    /* 0x00 */ const char *name;
             char pad04[0x18];
    /* 0x1C */ int lightModel;   /* getTreeModelForDrawCost(far model) */
    /* 0x20 */ int lightTexture; /* registerTreeModelTexture(far model) */
    /* 0x24 */ int modelLevel;   /* getTreeModelDrawCost(lightModel); lights draw up to 10 */
             char pad28[0x30];
    /* 0x58 */ struct TreeLightObject *lightObject;
             char pad5C[4];
};

/* The treelist.trl wrapper allocated by loadTreeListResource: the tree's frame-list
 * points and the two near-list groups built over them (releaseTreeListWrapper releases
 * all three lists). */
struct TreeLightObject {
    /* 0x00 */ struct TreePointList *frames;
    /* 0x04 */ struct TreeGroupList *nearA;
    /* 0x08 */ struct TreeGroupList *nearB;
};

/* { items, count, count-at-load } list headers (fn_802BD414 / fn_802BD478). */
struct TreePointList {
    /* 0x00 */ struct TreePoint *points;
    /* 0x04 */ int count;
    /* 0x08 */ int total;
};
struct TreeGroupList {
    /* 0x00 */ struct TreeGroup *groups;
    /* 0x04 */ int count;
    /* 0x08 */ int total;
};

/* One frame-list point (0x44 bytes, byte-swapped by fn_802BD69C): the CPU-light
 * pass uses its radius (+0x1C, refreshed by refreshTreePointValues) and its world
 * position (+0x30). */
#define TREE_POINT_SIZE 0x44
struct TreePoint {
             char pad0[4];
    /* 0x04 */ int value;
             char pad08[0x14];
    /* 0x1C */ float radius;
             char pad20[4];
    /* 0x24 */ float direction[3];
    /* 0x30 */ float position[3];
             char pad3C[8];
};

/* One near-list group (0x10 bytes, byte-swapped by fn_802BD5B0): the range of
 * frame-list points it covers and a weight fn_802BD5B0 clears to -1.0f; a
 * negative weight disables the group. */
#define TREE_GROUP_SIZE 0x10
struct TreeGroup {
             char pad0[8];
    /* 0x08 */ short pointCount;
    /* 0x0A */ short pointStart;
    /* 0x0C */ float weight;
};

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* RealName: DrawTreeVolumeCpuLights (see the comment in the body). */
/* Queue camera-facing CPU light sprites for tree-volume frame points within radius of the player, with alpha fading over the last 50 units. */ void DrawTreeVolumeCpuLights_802BDD8C(float radius) {
#define BeginCpuLighting   enableCpuLighting
#define EndCpuLighting     disableCpuLighting
#define GetSwlMapSlot      getSwlMapTextureSlot
#define BeginDrawList      DrawList_ResetAndBeginMode2
#define EndDrawList        DrawList_RestoreNormalMode
#define BeginLightBatch    fn_802DC71C
#define FlushLightBatch    fn_802DC8B4
#define QueueLightSprite   fn_802DCAE4
#define BuildCameraBasis   buildCameraBasis
#define GetPlayerEntry     GetRacerEntry
#define kZero              lbl_80564D14 /* 0.0f */
#define kOne               lbl_80564D18 /* 1.0f */
#define kFadeRange         lbl_80564D4C /* 50.0f */
#define treeList           sTreeVolumeList /* { char *entries; int count; } of TreeVolume records */
#define lightCount         lbl_8055FAA8 /* debug counter "tree-count" */
#define lightCost          lbl_8055FAAC /* debug counter "tree-tri-count" */
    /* CPU-light pass over the tree list: for every tree volume that has a
     * treelist wrapper at +0x58 and a far model of level 10 or below, open a
     * light batch on that model and queue one camera-facing light sprite for
     * every frame-list point of the volume's near-list groups that lies within
     * `radius` of the current player.  A sprite's alpha fades from full at
     * radius-50 to none at `radius`; the sprite's 3x3 part is the camera basis
     * scaled by the point's radius. */
    float sprite[12];
    float basis[12];
    struct TreePointList *points;
    struct TreeGroupList *groups;
    int pointIdx;
    int model;
    int j;
    char *camPos;
    struct TreeVolume *tree;
    struct TreeGroup *group;
    int treeOff;
    int groupOff;
    int pointOff;
    int i;
    int *list;
    struct TreePoint *point;
    BeginCpuLighting();
    if (debugDrawEnabledFlag() != 0) {
        float one = kOne;
        float minWeight = kZero;
        float falloff;
        float fadeRange = kFadeRange;
        float outerSq;
        lightCost = 0;
        lightCount = 0;
        list = &treeList;
        i = 0;
        treeOff = 0;
        while (i < list[1]) {
            tree = (struct TreeVolume *)(*(char **)&treeList + treeOff);
            {
                struct TreeLightObject *lightObject = tree->lightObject;
                if (lightObject != 0) {
                    groups = lightObject->nearA;
                    points = lightObject->frames;
                    if (tree->modelLevel <= 10) {
                        GetSwlMapSlot(); /* its result reaches BeginDrawList in r3 */
                        BeginDrawList();
                        BeginLightBatch(tree->lightModel, tree->lightTexture);
                        outerSq = radius * radius;
                        falloff = outerSq - (radius - fadeRange) * (radius - fadeRange);
                        BuildCameraBasis(basis);
                        camPos = GetPlayerEntry(-1) + 0x24;
                        j = 0;
                        groupOff = 0;
                        while (j < groups->count) {
                            group = (struct TreeGroup *)((char *)groups->groups + groupOff);
                            {
                                int enabled = (group->weight >= minWeight);
                                if (enabled) {
                                    pointIdx = group->pointStart;
                                    model = tree->lightModel;
                                    pointOff = pointIdx * TREE_POINT_SIZE;
                                    while (pointIdx < group->pointStart + group->pointCount) {
                                        point = (struct TreePoint *)((char *)points->points + pointOff);
                                        {
                                            float distSq = PSVECSquareDistance(point->position, camPos);
                                            if (distSq <= outerSq) {
                                                float alpha = (outerSq - distSq) / falloff;
                                                float scale;
                                                if (one < alpha) alpha = one;
                                                scale = point->radius;
                                                sprite[9] = point->position[0];
                                                sprite[10] = point->position[1];
                                                sprite[11] = point->position[2];
                                                sprite[0] = basis[0] * scale;
                                                sprite[1] = basis[1] * scale;
                                                sprite[2] = basis[2] * scale;
                                                sprite[3] = basis[3] * scale;
                                                sprite[4] = basis[4] * scale;
                                                sprite[5] = basis[5] * scale;
                                                sprite[6] = basis[6] * scale;
                                                sprite[7] = basis[7] * scale;
                                                sprite[8] = basis[8] * scale;
                                                QueueLightSprite(model, sprite, alpha);
                                            }
                                        }
                                        pointOff += TREE_POINT_SIZE;
                                        pointIdx++;
                                    }
                                }
                            }
                            groupOff += TREE_GROUP_SIZE;
                            j++;
                        }
                        FlushLightBatch();
                        EndDrawList();
                    }
                }
            }
            treeOff += TREE_VOLUME_SIZE;
            i++;
        }
    }
    EndCpuLighting();
#undef EndCpuLighting
#undef BeginCpuLighting
#undef GetSwlMapSlot
#undef BeginDrawList
#undef EndDrawList
#undef BeginLightBatch
#undef FlushLightBatch
#undef QueueLightSprite
#undef BuildCameraBasis
#undef GetPlayerEntry
#undef kZero
#undef kOne
#undef kFadeRange
#undef treeList
#undef lightCount
#undef lightCost
}
#pragma pop
/* Stamp a band-selected weight into the +0xC field of every node in a grid
 * cell's list: 1.0 (lbl_80564D18) below band 8, fadeWeight at band 8, and
 * 0.0 (lbl_80564D14) above band 8. The cell's head pointer is at +4 and each
 * node's next pointer is at +0. */
/* Stamp a distance-band-selected weight (1.0 / fadeWeight / 0.0 around band 8) into every node of a grid cell's list. */ void stampGridCellNodeWeights(void *gridCell, int band, float fade) {
    float weight = fade;
    void *node;
    if (band < 8) {
        weight = lbl_80564D18;
    } else if (band == 8) {
        weight = fade;
    } else {
        weight = lbl_80564D14;
    }
    node = *(void **)((char *)gridCell + 4);
    while (node != 0) {
        *(float *)((char *)node + 0xC) = weight;
        node = *(void **)node;
    }
}

extern float lbl_80564D14;
extern float lbl_80564D18;
void setPooledObjectFlag(void *, int);
/* If the owner back-pointer stored 8 bytes before `node` is non-null, set the
 * owner's +0xC byte field to `value` via setPooledObjectFlag. */
/* Sets the flag byte on the owning object (back-pointer 8 bytes before the node) if it exists, via setPooledObjectFlag. */ void setOwnerFlag(void *owner, int value) {
    owner = *(void **)((char *)owner - 8);
    if (owner != 0) {
        setPooledObjectFlag(owner, value);
    }
}

/* True when `p` lies inside the 16-byte-element block [start, start + count * 16). */
#pragma push
#pragma dont_inline off
static inline int mapBlockContains(void *p, char *block) {
    int found = 0;
    if ((unsigned)p >= *(unsigned *)block && (unsigned)p < *(unsigned *)block + *(unsigned *)(block + 4) * 0x10) {
        found = 1;
    }
    return found;
}

/* Given a pointer to a TreeGroup, returns the TreeVolume entry whose treelist
 * wrapper's near-list group array (+0x08: groups pointer + count) contains that
 * pointer (each group is 0x10 bytes); 0 if no volume owns it. */
void *findTreeVolumeForGroup(void *groupPtr) {
    int count = *(int *)((char *)&sTreeVolumeList + 4);
    int found;
    char *entry = *(char **)&sTreeVolumeList;
    int i;
    unsigned *item;
    for (i = 0; i < count; i++, entry += 0x60) {
        item = *(unsigned **)(entry + 0x58);
        if (item != 0) {
            unsigned start;
            item = *(unsigned **)((char *)item + 8);
            found = 0;
            start = item[0];
            if ((unsigned)groupPtr >= start && (unsigned)groupPtr < start + item[1] * 0x10) {
                found = 1;
            }
            if (found != 0) {
                return entry;
            }
        }
    }
    return 0;
}
#pragma pop
#pragma scheduling on
extern void *findTreeVolumeForGroup(void *);
extern void *findGridCell(short, short, short);
extern float worldToCellDivisor, halfExtentScale;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void queryNearbyMapMeshes(void *position, float (*meshCallback)(int, int, int, short, float, float, float))
{
  float worldZ;
  float worldX;
  float worldToCellScale;
  float halfWidth;
  short cellBaseX;
  short cellBaseZ;
  int zOffset;
  int xOffset;
  void *cell;
  void *node;
  void *object;
  void *mapData;
  void *meshData;
  short gridX;
  short gridZ;
  float meshWidth;
  float meshDepth;
  /* Visit every map mesh object in the 3x3 grid of cells around a world position and hand its model, map data and half-extents to the mesh callback. Skips objects without map data; the callback gets (object id, map instance record, stride 0x44, cell z, half width, depth, width). */
  worldX = *((volatile float *) position);
  worldToCellScale = worldToCellDivisor;
  xOffset = -0x80;
  worldZ = *((volatile float *) (((char *) position) + 8));
  cellBaseX = (short) (((((short) ((int) (worldX / worldToCellScale))) / 0x80) * 0x80) + 0x40);
  halfWidth = halfExtentScale;
  cellBaseZ = (short) (((((short) ((int) (worldZ / worldToCellScale))) / 0x80) * 0x80) + 0x40);
  for (; xOffset <= 0x80; xOffset += 0x80)
  {
    for (zOffset = -0x80; zOffset <= 0x80; zOffset += 0x80)
    {
      cell = findGridCell((short) (cellBaseX + xOffset), (short) (cellBaseZ + zOffset), 0x40);
      node = *((void **) (((char *) cell) + 4));
      while (node != 0)
      {
        object = findTreeVolumeForGroup(node);
        mapData = *((void **) (((char *) object) + 0x58));
        if ((mapData != 0) && ((*((int *) (((char *) object) + 0x24))) <= 10))
        {
          meshData = *((void **) (((char *) object) + 0x18));
          gridX = *((short *) (((char *) node) + 0xA));
          gridZ = *((short *) (((char *) node) + 8));
          meshWidth = (*((float *) (((char *) meshData) + 0x30))) - (*((float *) (((char *) meshData) + 0x2C)));
          meshDepth = (*((float *) (((char *) meshData) + 0x38))) - (*((float *) (((char *) meshData) + 0x34)));
          meshCallback(*((int *) (((char *) object) + 0x20)), (((*((int *) (*((void **) mapData)))) + (gridX * 0x44)) & 0xFFFFFFFF) + 0x30, 0x44, gridZ, meshWidth * halfWidth, meshDepth, meshWidth);
        }
        node = *((void **) node);
      }

    }

  }

}
#pragma pop
extern int sTreeVolumeList;
#pragma push
#pragma use_lmw_stmw off
/* Sum getTreeVolumeFirstPointValue over each 0x60-byte entry in the list at sTreeVolumeList. */
/* Sum the first treelist point value of every tree volume in sTreeVolumeList. */ int sumTreeVolumeFirstPointValues(void) {
    int entryOffset;
    int total;
    int index;
    total = 0;
    index = 0;
    entryOffset = 0;
    while (index < *(int *)((char *)&sTreeVolumeList + 4)) {
        total += getTreeVolumeFirstPointValue(*(char **)&sTreeVolumeList + entryOffset);
        entryOffset += 0x60;
        index++;
    }
    return total;
}
#pragma pop
/* Calls refreshTreePointValues for each 0x60-byte entry in the global list at sTreeVolumeList. */
/* Recompute the cached frame-point values of every 0x60-byte entry in the tree volume list. */ void refreshAllTreeVolumes(void) {
    int entryOffset = 0;
    int index = 0;
    while (index < *(int *)((char *)&sTreeVolumeList + 4)) {
        refreshTreePointValues(*(char **)&sTreeVolumeList + entryOffset);
        entryOffset += 0x60;
        index++;
    }
}

void *operatorNew(int, int);

/* Two draw passes at 0x802BD814. Layouts below follow the indexed load strides:
 * 0x60 per entry, 0x10 per group, 0x44 per instance. */
typedef struct { unsigned char pad[0x28]; float height; } DrawAnchorBD814;
typedef struct {
    unsigned char pad0[0xC];
    float transform[9];
    float position[3];
    DrawAnchorBD814 *anchor;
    float heightOffset;
} DrawInstanceBD814;
typedef struct { DrawInstanceBD814 *data; int count; } DrawInstancesBD814;
typedef struct { int pad[2]; short count, first; float time; } DrawGroupBD814;
typedef struct { DrawGroupBD814 *data; int count; } DrawGroupsBD814;
typedef struct {
    DrawInstancesBD814 *instances;
    DrawGroupsBD814 *firstPass, *secondPass;
} DrawDataBD814;
typedef struct {
    int pad0[3];
    int firstHandle, firstState, firstCost;
    int pad18;
    int secondHandle, secondState, secondCost;
    unsigned char pad28[0x30];
    DrawDataBD814 *data;
    int pad5C;
} DrawEntryBD814;
typedef struct { DrawEntryBD814 *data; int count; } DrawEntriesBD814;
extern float lbl_80564D30, lbl_80564D34, lbl_80564D38;
extern float lbl_80564D3C, lbl_80564D40, lbl_80564D44, lbl_80564D48;
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
#pragma cplusplus on
extern "C" void drawTreeVolumes(void)
{
  float constant40;
  float constant3C;
  float constant30;
  float new_var3;
  float new_var2;
  float constant44;
  float constant14;
  float new_var;
  float constant18;
  DrawEntriesBD814 *entries = (DrawEntriesBD814 *) (&sTreeVolumeList);
  float constant38;
  float constant34;
  float transform[12];
  float matrix[12];
  int entryIndex;
  new_var2 = lbl_80564D40;
  new_var = lbl_80564D14;
  constant18 = lbl_80564D18;
  constant14 = new_var;
  constant40 = new_var2;
  constant44 = lbl_80564D44;
  new_var2 = lbl_80564D48;
  constant30 = lbl_80564D30;
  constant3C = lbl_80564D3C;
  constant38 = lbl_80564D38;
  constant34 = lbl_80564D34;
  lbl_8055FAAC = 0;
  lbl_8055FAA8 = 0;
  for (entryIndex = 0; entryIndex < entries->count; ++entryIndex)
  {
    DrawEntryBD814 *entry = &entries->data[entryIndex];
    DrawDataBD814 *data = entry->data;
    DrawGroupsBD814 *groups;
    DrawInstancesBD814 *instances;
    int groupIndex;
    if (!data)
    {
      continue;
    }
    groups = data->firstPass;
    instances = data->instances;
    getSwlMapTextureSlot();
    DrawList_ResetAndBeginMode2();
    fn_802DC71C(entry->firstHandle, entry->firstState);
    for (groupIndex = 1 * 0; groupIndex < groups->count; ++groupIndex)
    {
      DrawGroupBD814 *group = &groups->data[groupIndex];
      float t = (group->time - constant34) / constant38;
      float alpha;
      int visible;
      if (constant18 < t)
      {
        t = constant18;
      }
      t = (t > constant14) ? (t) : (constant14);
      alpha = constant14 + (t * constant18);
      visible = group->time >= constant14;
      new_var3 = constant40;
      if (visible && (alpha > constant3C))
      {
        int index;
        int handle = entry->firstHandle;
        int cost = entry->firstCost;
        if (1)
        {
        }
        for (index = group->first; index < (group->first + group->count); ++index)
        {
          DrawInstanceBD814 *instance = &instances->data[index & 0xFFFFFFFFFFFFFFFF];
          if (instance->anchor && (instance->position[1] > new_var3))
          {
            instance->position[1] = instance->anchor->height + instance->heightOffset;
          }
          fn_802DCAE4(handle, instance->transform, alpha);
          ++lbl_8055FAA8;
          lbl_8055FAAC += cost;
        }

        group->time = constant30;
      }
    }

    fn_802DC8B4();
    DrawList_RestoreNormalMode();
    groups = entry->data->secondPass;
    instances = entry->data->instances;
    if (entry->secondCost <= 10)
    {
      getSwlMapTextureSlot();
      DrawList_ResetAndBeginMode2();
      fn_802DC71C(entry->secondHandle, entry->secondState);
      buildCameraBasis(matrix);
      for (groupIndex = 0; groupIndex < groups->count; ++groupIndex)
      {
        DrawGroupBD814 *group = &groups->data[groupIndex];
        int visible = group->time >= constant14;
        if (visible)
        {
          float t = (group->time - constant44) / new_var2;
          float alpha;
          if (constant18 < t)
          {
            t = constant18;
          }
          t = (t > constant14) ? (t) : (constant14);
          alpha = constant18 + (t * constant30);
          if (alpha > constant3C)
          {
            int index;
            int handle = entry->secondHandle;
            int cost = entry->secondCost;
            for (index = group->first; index < (group->first + group->count); ++index)
            {
              DrawInstanceBD814 *instance = &instances->data[index];
              float scale;
              if (instance->anchor && (instance->position[1] > new_var3))
              {
                instance->position[1] = instance->anchor->height + instance->heightOffset;
              }
              scale = instance->transform[4];
              transform[9] = instance->position[0];
              transform[10] = instance->position[1];
              transform[11] = instance->position[2];
              transform[0] = matrix[0] * scale;
              transform[1] = matrix[1] * scale;
              transform[2] = matrix[2] * scale;
              transform[3] = matrix[3] * scale;
              transform[4] = matrix[4] * scale;
              transform[5] = matrix[5] * scale;
              transform[6] = matrix[6] * scale;
              transform[7] = matrix[7] * scale;
              transform[8] = matrix[8] * scale;
              fn_802DCAE4(handle, transform, alpha);
              ++lbl_8055FAA8;
              lbl_8055FAAC += cost;
            }

          }
          group->time = constant30;
        }
      }

      fn_802DC8B4();
      DrawList_RestoreNormalMode();
    }
  }

}
#pragma pop

#pragma cplusplus reset
