// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <revolution/GX/GXTypes.h>  // GXCullMode, for the draw passes below
struct VT_C { void *v0; void *v4; void *v8; int (*fC)(void *, void *); };
struct VT_20 { void *v0; void *v4; void *v8; void *vc; void *v10; void *v14; void *v18; void *v1c; int (*f20)(void *, void *, int); };
__declspec(section ".sdata") extern const char sKeyModel[], lbl_8055B2B0[], lbl_8055B2B8[], lbl_8055B2C0[];
extern s32 gBatchedGobList;
extern "C" s32 MRModel_LoadModel(void *);
extern "C" s32 MRModel_ReleaseResource(f32);
extern "C" s32 activeAnimCount;
extern "C" const char sKeyDropHeight[];
extern "C" const f32 sOneInchInMeters;
extern "C" {
__declspec(section ".sdata") extern const char lbl_8055B3B8[];
__declspec(section ".sdata") extern const char lbl_8055B3C0[];
extern const char lbl_8033B578[];
extern const char lbl_80488898[];
extern u8 sStageSoundList;
extern u8 lbl_8055EC40;
extern s32 soundPropertyManager;
void linkNodeAtListHead(void **, void *);
void *createSound3D(s32, s32, void *, void *);
}
extern "C" void EventUnInstallHandler(void *);
extern "C" {
extern u8 lbl_8033B418[], lbl_8033B53C[], sRingvolShapeName[], sTubevolShapeName[];
extern u8 sBaseShapeVtable[], sRingShapeVtable[], sTubeShapeVtable[];
extern const f32 lbl_80563010;
extern f32 lbl_80562FFC;
void fn_801A324C(void*, s32, void*, f32, f32);
}
struct FAAVec { f32 x; f32 y; f32 z; };
struct StageM33 { f32 m[3][3]; };
struct StageV3 { f32 v[3]; };
struct AttrVec { f32 x; f32 y; f32 z; };
struct AttrObject {
    virtual void s8(); virtual void sC(); virtual void s10(); virtual void s14(); virtual void s18();
    virtual void s1C(); virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2C();
    virtual void s30();
    virtual AttrVec getVec(const char *);
};

struct FAANames { char *n[24]; };
struct FAANames2 { u32 w[24]; };
struct FAADest { u8 b[0x80]; };
class FAAMgr {
public:
    virtual void a8();
    virtual void aC();
    virtual void a10();
    virtual void *get(const char *);
    virtual const char *getD(const char *, const char *);
    virtual void a1C();
    virtual void a20();
    virtual f32 getF(const char *);
    virtual f32 getFD(const char *, f32);
    virtual void a2C();
    virtual void a30();
    virtual FAAVec getV(const char *);
};
extern "C" void *memcpy(void *, const void *, unsigned int);
extern u32 sShapeTypeNames[];
__declspec(section ".sdata") extern const char sKeyRad[], sKeyDx[], sKeyDy[], sKeyDz[], sKeyTopRad[], sKeyHit[], sKeyWid[], sKeyLen[], sPlnExt[], sMshExt[], sKeyYRad[], sKeyOffset[];
extern const f32 gGravity;
extern "C" char *gameStrrchr(char *, s32);
extern const f32 gDefaultMass, gDefaultInertia;
__declspec(section ".sdata") extern const char sKeyMass[], sKeyMx[], sKeyMy[], sKeyMz[];
extern "C" int surfaceTypeFromName(const char *);
class F8988Mgr {
public:
    virtual void v8();
    virtual s32 has(const char *);
    virtual void v10();
    virtual const char *get(const char *);
    virtual const char *getD(const char *, const char *);
    virtual void v1C();
    virtual void v20();
    virtual f32 getF(const char *);
    virtual f32 getFD(const char *, f32);
    virtual s32 has2(const char *);
    virtual void v30();
    virtual FAAVec getV(const char *);
};


extern "C" {
extern void **staticObjectListHead;
extern s32 nextStaticObjectId;
extern u8 lbl_8055EC3C;
extern void *staticGobList;
extern void *staticGobListDrawLast;
__declspec(section ".sdata") extern char lbl_8055B398[];
__declspec(section ".sdata") extern char lbl_8055B3A0[];
extern u8 gBatchedGobVtable[];
extern const float gZero;
extern "C" void *mrModelCreateFromPath(void *, int, int);
extern "C" void *DrawList_getGlobalDrawDirection(void);
extern "C" void addStaticShadowRecord(void *, void *, u32, f32, f32);
extern "C" void registerShadowListener(void *);
extern "C" void addGlobalRingFire(void *);
extern "C" void addManualFabricEntry(void *, void *);
extern "C" void seqHeapInit(void *, void *, void *);
extern "C" void registerWorldObject(void *);
extern "C" void *createBoxShape(void *);
extern "C" void fn_801FC048(void *);
extern "C" void spawnPolyvolEffect(void *);
extern "C" void createRingShape(void *);
extern "C" void createTubeShape(void *);
extern "C" void *createStaticObject(void **, s32, s32, s32, s32, void *);
extern "C" void prependNodeToList(void **, void *);
extern "C" s32 getDefaultFacingDrawMask(void);
extern "C" s32 getFacingDrawMask(void *);
extern "C" s32 getFacingDrawMaskXAxis(void *);
extern u8 lbl_8033B5B8[];
void buildStaticGobTable(void);
void serializeStaticObjects(void *);
void setSecondaryCollisionGroupThunk(void);
void *registerValueFileStaticObject(void);
void *operatorNew(u32, void *);
void *initSoeventNode(void *, s32, s32, s32, s32, void *);
void *getSceneState(void);
s32 setCachedCullMode(s32);
void beginModelBatch(void);
void submitModelBatch(void);
void mrModelFlushDisplayEntries(void);
}


extern "C" {
extern char lbl_8033AF80[];
extern char lbl_8033B440[];
__declspec(section ".sdata") extern char lbl_8055B300[];
__declspec(section ".sdata") extern char lbl_8055B308[];
__declspec(section ".sdata") extern char sEmptyDefault[];
extern s32 sObjectsKey;
extern void **staticGobIdTable;
extern s32 staticGobCount;
void **getQuietValueFile(void *);
void releaseValueFile(void *);
void getResourceValue(void **, void *, void *);
void clearAndFreeObject(void **, s32);
void *getTrackRootObject(void);
void createDynoObjectsFromResource(void *, s32);
s32 initObstacleShapeRecord(void *, void *);
}

extern "C" {
extern s32 gScratchArenaRemaining;
s32 ignoreNotifySink(s32, s32, s32, void *);
void *DrawList_getCurrentMatrix(void);
void MRModel_SubmitInstanceAt(s32, void *, s32, s32);
f32 PSVECDotProduct(const f32 *, const f32 *);
}

class F9CleanCall {
public:
    virtual void first();
    virtual void next(s32);
};

class EncodedRecordSource {
public:
    virtual void v8();
    virtual int vC();  // nonzero when the source carries an encoded record
    virtual void v10();
    virtual void *v14(s32);  // encoded record for the given key/index
};
typedef EncodedRecordSource F7A88Class;
extern "C" int decodeBase64(void *, s32, void *);
class F9Resource {
public:
    virtual void *s8(void *);
    virtual void sC();
    virtual s32 s10(void *);
};
class F9Manager {
public:
    virtual void s8();
    virtual void sC();
    virtual void s10();
    virtual void s14();
    virtual void s18();
    virtual void s1C();
    virtual void s20();
    virtual void s24();
    virtual void s28();
    virtual void s2C();
    virtual s32 s30(void *, s32);
};

class F7E20VTable {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual f32 apply(const char *, f32);
};

struct FIterVT {
    void *vtable; // 0x0
    void *vtbl;   // 0x8
};

struct FIter60 {
    void *vtable; // 0x0
    void *unused[23];
    void *vtbl; // 0x60
};

extern u8 sPlacedObjInitVT[];
extern const f32 gZero;
extern const f32 gDefaultDropHeight;
extern "C" void *memset(void *, s32, u32);

struct F92VT {
    u8 pad[8];
    void (*fn8)(void *, s32); // 0x8
};

struct FListVT {
    u8 pad[0x60];
    void *(*get)(void *self, s32 idx); // 0x60
};

struct FNodeVT {
    u8 pad[8];
    char *(*name)(void *self); // 0x8
};

struct F92Obj {
    u8 pad0[0x20];
    void *f20;  // 0x20: next object on the placed-object list
    void *f24;  // 0x24: next object of this object's own child chain
    f32 f28;    // 0x28
    u8 pad2[0x60 - 0x2c];
    s8 b60;     // 0x60
    u8 pad3[0x74 - 0x61];
    s32 w74;    // 0x74
    s32 w78;    // 0x78
    f32 f7c;    // 0x7c
    f32 f80;    // 0x80
    u8 pad4[0x104 - 0x84];
    void *w104; // 0x104
    void *w108; // 0x108: dispatch table; its slot 8 destroys the object
};
extern "C" void *initPlacedObject(F92Obj *);
extern "C" void noopObstacleInitStub(void);
extern "C" int isAllowedObstacleType(void *);

struct F92Node {
    u8 pad0[0x20];
    F92Node *next; // 0x20: next object on the placed-object list
    F92Node *f24;  // 0x24: next object of this object's own child chain
};

extern "C" void destroyStageAnimList(void **);
extern "C" void shutdownTerrainSolids(void);
extern "C" void freeNewArrayBlock(void *);
extern "C" void destroyResourceOwnerList(void **);
extern "C" void destroyPlacedObjectList(F92Node **);
extern "C" s32 applyStaticGobActiveEvent(void *);
extern "C" void destroyStageSoundList(void **);
extern "C" void clear__Q211J2DBloSaver19CTextureNameConnectFv(void **);
extern "C" void *staticGobListDrawLast;
extern "C" void *sStageAnimList;
extern "C" void *lbl_8055EC60;
extern "C" void *placedObjectList;
extern "C" void *gResourceOwnerList;
extern "C" {

extern u8 sObjectPropertiesName[];
extern u8 lbl_8033B210[];
extern u8 lbl_8033B024[];
extern u32 placedObjectCreators[8];
__declspec(section ".sdata") extern u8 sKeyType[];
__declspec(section ".sdata") extern u8 lbl_8055B2D4[];
__declspec(section ".sdata") extern u8 lbl_8055B2DC[];
extern s32 sObjectNameStr;
__declspec(section ".sdata") extern const char lbl_8055B37C[];
extern u8 sDynoName[];
extern void *placedObjectList;
extern void *gResourceOwnerList;
int stricmp(const char *, const char *);
    void *createPlacedObject(void *a, s32 b, s32 c);
  void Abend_Panic(const char *, ...);
  s32 isDynoNode(void *node);
      void *findNodeByName(void *fn, void *node);
          void findDynoResourceOwner(void *node);
              void *createAndLinkPlacedObject(void *node = 0);
        }
extern "C" void *createDynoObject(void *node, s32 arg);
extern "C" void createDynoObjectsFromList(void *list, s32 arg);
extern "C" void pushNodeOntoList(F92Node **list, F92Node *node);

struct F9Node {
    void *vtable; // 0x0
    char *name;   // 0x4
    void *next;   // 0x8
    // 0x20
    void *next2;
};

class FNode2 {
public:
    virtual void v4();
    virtual const char *name();
};

class FList2 {
public:
    virtual void *s4();
    virtual void *s8();
    virtual void *sC();
    virtual void *s10();
    virtual void *s14();
    virtual void *s18();
    virtual void *s1C();
    virtual void *s20();
    virtual void *s24();
    virtual void *s28();
    virtual void *s2C();
    virtual void *s30();
    virtual void *s34();
    virtual void *s38();
    virtual void *s3C();
    virtual void *s40();
    virtual void *s44();
    virtual void *s48();
    virtual void *s4C();
    virtual void *s50();
    virtual void *s54();
    virtual void *s58();
    virtual void *s5C();
    virtual void *get(s32 idx);
};

struct F92Tbl {
    u8 pad[8];
    void (*fn8)(void *, s32); // 0x8
};

struct F92Elem {
    u8 pad0[0x24];
    F92Elem *next;          // 0x24
    u8 pad1[0x108 - 0x28];
    F92Tbl *tbl;            // 0x108
};

struct F9NodeFn {
    void *vtable; // 0x0
    void (*fn)(void *); // 0x8
};

struct F9List {
    void *vtable; // 0x0
    char *name;   // 0x4
    void *next;   // 0x8
    void *next2;  // 0x20
};

#pragma dont_inline on
/* Model-draw gate consulted by the batched GOB draw passes; always open, so every eligible node may be submitted. */
/* Model-draw gate consulted by the batched GOB draw passes; always open, so every eligible node may be submitted. */ extern "C" u32 canSubmitStaticModels(void) { return 1; }

extern "C" void PSVECCrossProduct(const f32 *, f32 *);
extern "C" f32 PSVECDotProduct(const f32 *, const f32 *);
extern const f32 gNegativeOne;
/* Make the packed 3x3 rotation basis in `basis` consistently handed: if
 * (row0 x row1) . row2 is negative the axes are flipped, so negate row0 to
 * restore the same orientation. */
extern "C" void fixBasisHandedness(void *basis) {
    f32 (*rows)[3] = (f32 (*)[3])basis;
    f32 cross[3];
    ((void (*)(const f32 *, const f32 *, f32 *))PSVECCrossProduct)(rows[0], rows[1], cross);
    if (PSVECDotProduct(cross, rows[2]) < gZero) {
        rows[0][0] *= gNegativeOne;
        rows[0][1] *= gNegativeOne;
        rows[0][2] *= gNegativeOne;
    }
}

#pragma use_lmw_stmw off
extern "C" s32 decodeEncodedRecord(void *source, s32 recordIndex, void *out, s32 outSize) {
#pragma scheduling invalid_target
    /* Decode the source object's encoded string for recordIndex (v14) into out
       (at most outSize bytes); 1 on success, 0 when nothing is encoded or decoding fails. */
    s32 result = 0;
    if (((EncodedRecordSource *)source)->vC()) {
        result = decodeBase64(out, outSize, ((EncodedRecordSource *)source)->v14(recordIndex));
    }
    return result;
}
#pragma use_lmw_stmw on
extern "C" void fixBasisHandedness(void *);
extern "C" s32 decodeEncodedRecord(void *, s32, void *, s32);
__declspec(section ".sdata") extern const char gBasisXKey[];
__declspec(section ".sdata") extern const char gBasisYKey[];
__declspec(section ".sdata") extern const char gBasisZKey[];
__declspec(section ".sdata") extern const char gOriginKey[];
extern "C" s32 decodeEncodedRecord(void *, s32, void *, s32);
extern "C" void fixBasisHandedness(void *);
extern s32 decodeEncodedRecord(void *, s32, void *, s32);
extern void fixBasisHandedness(void *);
__declspec(section ".sdata") extern const char gBasisXKey[], gBasisYKey[], gBasisZKey[], gOriginKey[];
#pragma push
#pragma use_lmw_stmw off
#pragma opt_lifetimes off
/** Fill `frame` (a 3x4 matrix: basis_x/basis_y/basis_z rows then origin) from
 * `source`'s encoded record `recordKey` ("frame64"/"unfloat_frame64"): base64
 * bytes are byte-swapped into place; with no encoded record the frame is built
 * from the source's basis_x/basis_y/basis_z/origin vector attributes. The basis
 * is then made right-handed. Used by buildPlacementMatrix and buildFloatFrame. */
extern "C" s32 loadFrameFromRecord(void *frame, void *source, s32 recordKey)
{
  u8 *dst = (u8 *) frame;
  s32 i;
  AttrObject *obj = (AttrObject *) source;
  if (decodeEncodedRecord(obj, recordKey, dst, 0x30) != 0)
  {
    u8 tmp;
    u8 *row = dst;
    for (i = 0; i < 2; i++)
    {
      tmp = row[0]; row[0] = row[3]; row[3] = tmp;
      tmp = row[1]; row[1] = row[2]; row[2] = tmp;
      tmp = row[4]; row[4] = row[7]; row[7] = tmp;
      tmp = row[5]; row[5] = row[6]; row[6] = tmp;
      tmp = row[8]; row[8] = row[0xB]; row[0xB] = tmp;
      tmp = row[9]; row[9] = row[0xA]; row[0xA] = tmp;
      tmp = row[0xC]; row[0xC] = row[0xF]; row[0xF] = tmp;
      tmp = row[0xD]; row[0xD] = row[0xE]; row[0xE] = tmp;
      tmp = row[0x10]; row[0x10] = row[0x13]; row[0x13] = tmp;
      tmp = row[0x11]; row[0x11] = row[0x12]; row[0x12] = tmp;
      tmp = row[0x14]; row[0x14] = row[0x17]; row[0x17] = tmp;
      tmp = row[0x15]; row[0x15] = row[0x16]; row[0x16] = tmp;
      row += 0x18;
    }
  }
  else
  {
    f32 *out = (f32 *) frame;
    const AttrVec &bx = obj->getVec(gBasisXKey);
    out[0] = bx.x;
    out[1] = bx.y;
    out[2] = bx.z;
    const AttrVec &by = obj->getVec(gBasisYKey);
    out[3] = by.x;
    out[4] = by.y;
    out[5] = by.z;
    const AttrVec &bz = obj->getVec(gBasisZKey);
    out[6] = bz.x;
    out[7] = bz.y;
    out[8] = bz.z;
    const AttrVec &org = obj->getVec(gOriginKey);
    out[9] = org.x;
    out[10] = org.y;
    out[11] = org.z;
  }
  fixBasisHandedness(frame);
}
#pragma pop
extern "C" s32 findDifficultyByName(void);
extern "C" s32 getDifficultySceneType(void);
extern "C" char gUnfloatFrame64Key[];
extern "C" char gDifficultyLevelKey[];
#pragma scheduling invalid_target
/* Initializes output frame record from the queried source object: if it has an "unfloat_frame64" entry, load the base 3x4 matrix and add the scaled 0x0C/0x10/0x14 offsets into 0x24/0x28/0x2C (scale from config+0x28); set frame+0x38 from the difficulty level (or the current scene type when absent); store the source object at frame+0x34. */ extern "C" void buildFloatFrame(void *config, void *frame, void *source) {
    /* Initializes output record arg1 from queried object arg2:
       if "unfloat_frame64" is present, loads base data via loadFrameFromRecord then scales/adds offsets 0x0C/0x10/0x14 into 0x24/0x28/0x2C using scale at arg0+0x28;
       if "difficulty_level" is present, sets arg1+0x38 from findDifficultyByName() and finishes it, else uses getDifficultySceneType();
       stores arg2 at arg1+0x34. */
    struct VTable {
        virtual void slot0();
        virtual s32 check(const char *);
        virtual void slot2();
        virtual void finish(const char *);
    };
    if (((VTable *)source)->check(gUnfloatFrame64Key) != 0) {
        ((s32 (*)(void *, void *, s32))loadFrameFromRecord)(frame, source, (s32)gUnfloatFrame64Key);
        f32 scale = *(f32 *)((u8 *)config + 0x28);
        *(f32 *)((u8 *)frame + 0x24) =
            *(f32 *)((u8 *)frame + 0x24) + *(f32 *)((u8 *)frame + 0x0C) * scale;
        *(f32 *)((u8 *)frame + 0x28) =
            *(f32 *)((u8 *)frame + 0x28) + *(f32 *)((u8 *)frame + 0x10) * scale;
        *(f32 *)((u8 *)frame + 0x2C) =
            *(f32 *)((u8 *)frame + 0x2C) + *(f32 *)((u8 *)frame + 0x14) * scale;
    }
    if (((VTable *)source)->check(gDifficultyLevelKey) != 0) {
        ((VTable *)source)->finish(gDifficultyLevelKey);
        *(s32 *)((u8 *)frame + 0x38) = findDifficultyByName();
    } else {
        *(s32 *)((u8 *)frame + 0x38) = getDifficultySceneType();
    }
    *(void **)((u8 *)frame + 0x34) = source;
}
#pragma scheduling on
extern "C" void initPlacedObjectDropHeight(void *node, void *object) {
    /* The parameter node, read only through the float accessor at vtable slot 0x28. */
    class Node {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual f32 getFloat(const char *key, f32 defaultValue);
    };
    u8 *obj = (u8 *)object;
    f32 lowest;
    f32 dropHeight;

    /* An object with a model (its name at 0x61) starts one inch above the ground, so
     * subtract the model's lowest point (model+0x34); an object without one starts at
     * zero.  The release call keeps its float signature for the match: r3 still holds
     * the model pointer. */
    if (*(s8 *)(obj + 0x61) != 0) {
        lowest = -*(f32 *)((u8 *)MRModel_LoadModel(obj + 0x61) + 0x34);
        dropHeight = sOneInchInMeters + lowest;
        *(f32 *)(obj + 0x28) = dropHeight;
        MRModel_ReleaseResource(lowest);
    } else {
        *(f32 *)(obj + 0x28) = gZero;
    }
    /* A "drop_height" in the object's parameter file overrides the computed default. */
    *(f32 *)(obj + 0x28) =
        ((Node *)node)->getFloat(sKeyDropHeight, *(f32 *)(obj + 0x28));
}
#pragma scheduling on
extern u8 gLocalFrameKey[];
extern s32 gFrame64Key;
extern f32 lbl_80562FFC;
s32 transformPoint(void *, void *, s32);
extern "C" void transformPoint(void *, void *, void *);
s32 mat33Mul(void *, void *, s32);
extern "C" void mat33Mul(void *, void *, void *);
#pragma scheduling invalid_target
/* Fill `placement` with the node's local 3x4 placement matrix, decoded from the
 * "frame64" attribute of its "local_frame" child; a node without one gets the
 * identity matrix. When `parentTransform` is given the matrix is composed with it
 * (its translation by transformPoint, its 3x3 basis by mat33Mul). Returns non-zero
 * when a local frame or a parent transform was applied. */
extern "C" s32 buildPlacementMatrix(void *placement, void *node, s32 parentTransform) {
    struct VCall {
        virtual s32 f0();
        virtual s32 f1();
        virtual s32 f2();
        virtual s32 f3();
        virtual s32 f4();
        virtual s32 f5();
        virtual s32 f6();
        virtual s32 f7();
        virtual s32 f8();
        virtual s32 f9();
        virtual s32 f10();
        virtual s32 f11();
        virtual s32 f12();
        virtual s32 f13();
        virtual s32 f14();
        virtual s32 f15();
        virtual s32 f16();
        virtual s32 f17();
        virtual s32 f18();
        virtual s32 f19();
        virtual s32 f20();
        /* The only slot used here; the dummies above put it at vtable +0x5C. */
        virtual s32 get(const u8 *);
    };
    s32 localFrame = ((VCall *)node)->get(gLocalFrameKey); /* "local_frame" */
    if (localFrame != 0) {
        ((s32 (*)(void *, void *, s32))loadFrameFromRecord)(placement, (void *)localFrame, (s32)&gFrame64Key); /* "frame64" */
    } else {
        /* No local frame: the identity 3x4 matrix, one on the diagonal. */
        f32 zero = gZero;
        f32 one = lbl_80562FFC;
        volatile f32 *matrix = (volatile f32 *)placement;
        matrix[1] = zero;
        matrix[0] = one;
        matrix[2] = zero;
        matrix[3] = zero;
        matrix[4] = one;
        matrix[5] = zero;
        matrix[6] = zero;
        matrix[7] = zero;
        matrix[8] = one;
        matrix[9] = zero;
        matrix[10] = zero;
        matrix[11] = zero;
    }
    if (parentTransform != 0) {
        transformPoint((u8 *)placement + 0x24, (u8 *)placement + 0x24, (void *)parentTransform);
        mat33Mul(placement, placement, (void *)parentTransform);
    }
    s32 applied = 0;
    if (localFrame != 0) goto set_applied;
    if (parentTransform == 0) goto done;
set_applied:
    applied = 1;
done:
    return applied;
}
    // Reads a placement group descriptor: stores model/extend_dist/cutoff_dist, then copies
    // each child named "group" as (normal xyz, id) records and writes the record count.
    extern "C" void fn_801F7FA0(void *output, void *input, void *unused) {
    struct Vector {
        f32 x;
        f32 y;
        f32 z;
    };
    struct Child {
        virtual const char *name();
        virtual void v0C();
        virtual void v10();
        virtual void v14();
        virtual void v18();
        virtual s32 value(const char *);
        virtual void v20();
        virtual void v24();
        virtual void v28();
        virtual void v2C();
        virtual void v30();
        virtual Vector vector(const char *);
    };
    struct Parent {
        virtual void v08();
        virtual void v0C();
        virtual void v10();
        virtual void *first(const char *);
        virtual void v18();
        virtual void v1C();
        virtual void v20();
        virtual f32 getFloat(const char *);
        virtual void v28();
        virtual void v2C();
        virtual void v30();
        virtual void v34();
        virtual void v38();
        virtual void v3C();
        virtual void v40();
        virtual void v44();
        virtual void v48();
        virtual void v4C();
        virtual void v50();
        virtual void v54();
        virtual void v58();
        virtual void v5C();
        virtual Child *getChild(s32);
    };
    extern const char lbl_8033AFF4[]; /* "extend_dist" */
    extern const char lbl_8033B000[]; /* "cutoff_dist" */
    extern int stricmp(const char *, const char *);

    register u8 *recordPtr;
    register s32 offsetCount;
    register s32 childIndex;
    register Child *child;
    register Parent *parent = (Parent *)input;
    register u8 *dst = (u8 *)output;

    *(void **)dst = parent->first(sKeyModel);
    *(f32 *)(dst + 4) = parent->getFloat(lbl_8033AFF4);
    *(f32 *)(dst + 8) = parent->getFloat(lbl_8033B000);

    recordPtr = dst;
    offsetCount = 0;
    childIndex = 0;
    while (parent->getChild(childIndex) != 0) {
        child = parent->getChild(childIndex);
        if (stricmp(child->name(), lbl_8055B2B0) == 0) {
            const Vector& values = child->vector(lbl_8055B2B8);
            *(f32 *)(recordPtr + 0x0C) = values.x;
            *(f32 *)(recordPtr + 0x10) = values.y;
            *(f32 *)(recordPtr + 0x14) = values.z;
            *(s32 *)(recordPtr + 0x18) = child->value(lbl_8055B2C0);
            recordPtr += 0x10;
            offsetCount++;
        }
        childIndex++;
    }
    *(s32 *)(dst + 0x8C) = offsetCount;
}



#pragma scheduling on

extern "C" int stricmp(const char *, const char *);
extern "C" const char sCompositeTypeName[];
extern "C" __declspec(section ".sdata") const char kSoundTypeName[];
extern "C" s32 MRModel_LoadModel(void *);
extern "C" s32 MRModel_ReleaseResource(f32);
extern "C" void fn_80128668(void);
extern "C" const char sKeyDropHeight[];
extern "C" const f32 sOneInchInMeters;
/* Nonzero when typeName is the "composite" object type (case-insensitive). */ extern "C" s32 isCompositeObjectType(const char *typeName) {
    /* Non-zero when typeName names the "composite" resource type (case-insensitive). */
    return stricmp(typeName, sCompositeTypeName) == 0;
}

extern "C" const char sAnimationTypeName[];
/* Returns nonzero when `typeName` is the "animation" object type, compared case-insensitively. */
/* Nonzero when typeName is the "animation" object type (case-insensitive). */ extern "C" s32 isAnimationObjectType(const char *typeName) {
    return stricmp(typeName, sAnimationTypeName) == 0;
}

#pragma push
#pragma small_data on
#pragma pop
extern "C" const f32 gZero;
/* Non-zero when typeName names the "sound" object type, case-insensitively. */ extern "C" s32 isSoundTypeName(const char *typeName) {
    /* Non-zero when typeName names the "sound" object type, compared case-insensitively. */
    return stricmp(typeName, kSoundTypeName) == 0;
}

/* Keys createPlacedObject reads out of the parameter node (the game's object/parameter files). */
#define OBJ_KEY_TYPE        ((const char *)sKeyType)  /* "type": composite / animation / sound */
#define OBJ_KEY_MODEL       sKeyModel                  /* "model" */
#define OBJ_KEY_NAME        ((const char *)lbl_8055B2DC)  /* "name" */
#define OBJ_KEY_SHADOW      ((const char *)lbl_8055B2D4)  /* "shadow" */
#define OBJ_KEY_DROP_HEIGHT sKeyDropHeight                  /* "drop_height" */
#define OBJ_KEY_FORBIDDEN   ((const char *)lbl_8033B024)  /* "forbidden_in_objects_file" */

/* The shadow description fn_801F7FA0 builds at +0x78 of a created object. */
struct ShadowDesc {
    void *model;   /* 0x00 the shadow's model node */
    f32 f04;       /* 0x04 */
    f32 f08;       /* 0x08 */
    u8 parts[0x8C - 0xC];
    s32 count;     /* 0x8C how many shadow parts were found */
};

/* The part of a created object that the factory fills in; composite/animation/sound
 * objects carry more after this (see createSoundDI and createObstacle). */
struct PlacedObj {
    char name[0x20];      /* 0x00 "name", copied when the caller asks for it */
    u8 pad20[0x28 - 0x20];
    f32 dropHeight;       /* 0x28 height the object may drop, from "drop_height" */
    u8 forbidden;         /* 0x2C "forbidden_in_objects_file" flag */
    u8 pad2D[3];
    f32 placement[12];    /* 0x30 3x4 placement matrix built by buildPlacementMatrix */
    u8 hasPlacement;      /* 0x60 set when the placement came from the node */
    char model[0x10];     /* 0x61 "model" */
    u8 pad71[0x78 - 0x71];
    ShadowDesc shadow;    /* 0x78 */
};

/* Create a placed object from a parameter node: pick the type's creator from placedObjectCreators, then fill the shared placement, model, drop height, forbidden flag, shadow and optional name. */
extern "C" void *createPlacedObject(void *node, s32 transform, s32 copyName) {
    /* The parameter node: reads values and child nodes by key through its vtable. */
    class Node {
    public:
        virtual void s8();
        virtual void sC();
        virtual void s10();
        virtual const char *getString(const char *);   /* 0x14: a string value */
        virtual void s18();
        virtual void s1C();
        virtual void s20();
        virtual void s24();
        virtual f32 getFloat(const char *, f32);       /* 0x28: a float, with a default */
        virtual void s2C();
        virtual u8 getFlag(const char *, s32);         /* 0x30: a boolean, with a default */
        virtual void s34();
        virtual void s38();
        virtual void s3C();
        virtual void s40();
        virtual void s44();
        virtual void s48();
        virtual void s4C();
        virtual void s50();
        virtual void s54();
        virtual void s58();
        virtual void *getNode(const char *);           /* 0x58: a child node */
    };
    /* One row of the type table: a "is this our type?" test (0 = take anything) and a creator. */
    struct TypeEntry {
        s32 (*matches)(const char *);
        void *(*create)(void *);
    };
    struct TypeTable { TypeEntry entry[4]; };
    TypeEntry *entry;
    const char *typeName = ((Node *)node)->getString(OBJ_KEY_TYPE);
    TypeTable table = *(TypeTable *)placedObjectCreators;
    PlacedObj *obj = 0;
    entry = table.entry;
    for (u32 i = 0; i < 4; i++, entry++) {
        if (entry->matches == 0 || entry->matches(typeName) != 0) {
            obj = (PlacedObj *)table.entry[i].create(node);
            break;
        }
    }
    if (isCompositeObjectType(typeName) == 0) {  /* not a "composite": it is placed in the world itself */
        const char *s = ((Node *)node)->getString(OBJ_KEY_MODEL);
        s32 n = 0x10;
        char *d = obj->model;
        u8 c;
        goto copyModel;
        for (;;) {
            if (--n <= 0) { d[-1] = 0; break; }   /* model name truncated to 15 characters */
copyModel:
            c = *s++;
            *d++ = c;
            if ((s8)c == 0) break;
        }
        obj->hasPlacement = buildPlacementMatrix(obj->placement, node, transform);
        initPlacedObjectDropHeight(node, obj);
        obj->forbidden = ((Node *)node)->getFlag(OBJ_KEY_FORBIDDEN, 0);
        if (((Node *)node)->getNode(OBJ_KEY_SHADOW) != 0) {
            ((void (*)(void *, void *))fn_801F7FA0)(&obj->shadow, ((Node *)node)->getNode(OBJ_KEY_SHADOW));
        }
    } else {  /* a composite has no model: only how far it may fall */
        obj->dropHeight = ((Node *)node)->getFloat(OBJ_KEY_DROP_HEIGHT, obj->dropHeight);
    }
    if (copyName != 0) {
        const char *s = ((Node *)node)->getString(OBJ_KEY_NAME);
        s32 n = 0x20;
        char *d = obj->name;
        u8 c;
        goto copyNameLoop;
        for (;;) {
            if (--n <= 0) { d[-1] = 0; break; }   /* name truncated to 31 characters */
copyNameLoop:
            c = *s++;
            *d++ = c;
            if ((s8)c == 0) break;
        }
    }
    return obj;
}

__declspec(section ".sdata") extern const char sKeyModel[], lbl_8055B2B0[], lbl_8055B2B8[], lbl_8055B2C0[], lbl_8055B2E4[], lbl_8055B2EC[];
extern "C" int sprintf(char *, const char *, ...);
// Allocates and initializes a 0x168-byte object: sets vtables/default fields, resolves
// named resources and flags from the manager, and returns the initialized object.
/* Allocates a 0x168-byte object and initializes its vtables, fields and manager-resolved resources/flags. */ extern "C" void *createManagedObject(void *manager) {
    class Manager {
    public:
        virtual void m8();
        virtual int has(const char *);
        virtual void m10();
        virtual void *get(const char *);
        virtual void *combine(const char *, void *);
        virtual void m1C();
        virtual void m20();
        virtual void m24();
        virtual void m28();
        virtual void m2C();
        virtual u8 flag(const char *, s32);
    };
    register const char *base = lbl_8033AF80;
    u8 *object = (u8 *)operatorNew(0x168, (void *)lbl_8055B2E4);
    char resourceName[0x20];
    if (object != 0) {
        *(void **)(object + 0x108) = sPlacedObjInitVT;
        *(s32 *)(object + 0x78) = 0;
        *(f32 *)(object + 0x7C) = gZero;
        *(f32 *)(object + 0x80) = gZero;
        *(s32 *)(object + 0x104) = 0;
        *(s32 *)(object + 0x24) = 0;
        *(s32 *)(object + 0x20) = 0;
        *(f32 *)(object + 0x28) = gDefaultDropHeight;
        object[0x60] = 1;
        memset(object, 0x61, 0x20);
        memset(object + 0x61, 0x61, 0x10);
        *(s32 *)(object + 0x74) = -1;
        *(void **)(object + 0x108) = lbl_8033B418;
        *(void **)(object + 0x13C) = ((Manager *)manager)->combine(base + 0xC0, ((Manager *)manager)->get(sKeyModel));
        *(void **)(object + 0x140) = ((Manager *)manager)->get(base + 0xCC);
        *(s32 *)(object + 0x160) = 1;
        while (*(s32 *)(object + 0x160) < 8) {
            sprintf(resourceName, base + 0xD8, *(s32 *)(object + 0x160) + 1);
            if (((Manager *)manager)->has(resourceName) == 0) {
                break;
            }
            *(void **)(object + 0x140 + (*(s32 *)(object + 0x160) * 4)) = ((Manager *)manager)->get(resourceName);
            *(s32 *)(object + 0x160) = *(s32 *)(object + 0x160) + 1;
        }
        object[0x164] = ((Manager *)manager)->flag(lbl_8055B2EC, 1);
        object[0x165] = ((Manager *)manager)->flag(base + 0xE8, 1);
        ((Manager *)manager)->get((const char *)lbl_8055B2DC);
    }
    return object;
}

/* Scalar deleting destructor for the placed-object init vtable: free via operator delete when deleting, return the object. */ /* Deleting-destructor helper: free the object through the ring free helper (allocation source 3) when deleteFlag is set, then return it. */ extern "C" s32 deletePlacedObjectInit(s32 obj, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (obj != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return obj;
}

extern "C" void *sSoundDITag;
extern u8 sSoundDIVT[];
#pragma scheduling invalid_target
extern "C" void *createSoundDI(void) {
    /* Creator for "sound"-type placed objects (a row of placedObjectCreators, matched by
     * isSoundTypeName): allocate the 0x10C-byte SoundDI object, initialize it like initPlacedObject
     * (base dispatch table, default fields, 0x61-filled name/model buffers, -1 index),
     * then switch +0x108 to the sound vtable sSoundDIVT. */
    F92Obj *obj = (F92Obj *)operatorNew(0x10C, &sSoundDITag);
    if (obj) {
        f32 dropHeight = gDefaultDropHeight;
        f32 zero = gZero;
        obj->w108 = sPlacedObjInitVT;
        obj->w78 = 0;
        obj->f7c = zero;
        obj->f80 = zero;
        obj->w104 = 0;
        obj->f24 = 0;
        obj->f20 = 0;
        obj->f28 = dropHeight;
        obj->b60 = 1;
        memset(obj, 0x61, 0x20);
        memset((char *)obj + 0x61, 0x61, 0x10);
        obj->w74 = -1;
        obj->w108 = sSoundDIVT;
    }
    return obj;
}
#pragma scheduling on
/* Keys the obstacle creator reads from the parameter node.  The strings sit in the pool at
 * lbl_8033AF80 ("polyhedra") unless they are named out of small data. */
#define OBS_TAG_OBSTACLE      (base + 0xF4)   /* "ObstacleDI": what to call the allocation */
#define OBS_KEY_FACING_TEST   (base + 0x100)  /* "facing_test" */
#define OBS_KEY_REFLECT_LOAD  (base + 0x110)  /* "reflect_on_load" */
#define OBS_KEY_FACING_X_TEST (base + 0x120)  /* "facing_x_test" */
#define OBS_KEY_FABRIC        lbl_8055B300    /* "fabric" */
#define OBS_KEY_EFFECT        lbl_8055B308    /* "effect": the fabric's effect name */
#define OBS_NO_EFFECT         sEmptyDefault    /* "" - the node asked for no effect */
#define OBS_KEY_DRAW_LAST     (base + 0x130)  /* "draw_last" */
#define OBS_KEY_ONESIDED      (base + 0x13C)  /* "onesided" */
#define OBS_KEY_SOBJ_EVENT    (base + 0x148)  /* "sobj_event" */
#define OBS_KEY_DEFAULT_PROPS (base + 0x154)  /* "default_properties" */

/* The obstacle's option word, at +0x190 of the object. */
#define OBS_OPT_FACING_TEST   0x1   /* turn to face the camera (drawObstacleInstance) */
#define OBS_OPT_NOT_FLOATER   0x4   /* its "type" is neither "floater" nor "gfx" (isAllowedObstacleType) */
#define OBS_OPT_FACING_X      0x20  /* "facing_x_test" */
#define OBS_OPT_FABRIC        0x40  /* "fabric": cloth, with its effect name at +0x194 */
#define OBS_OPT_DRAW_LAST     0x80  /* "draw_last": drawn after everything else */
#define OBS_OPT_REFLECT_LOAD  0x100 /* "reflect_on_load": mirror the placement (reflectPlacementOnLoad) */
#define OBS_OPT_ONESIDED      0x200 /* "onesided": nothing shows through it */

/* createObstacle - the obstacle creator.  The object factory (createPlacedObject) falls through to it for
 * any node whose "type" is none of composite / animation / sound, so an obstacle is what a plain
 * object in the game's object files becomes.  It allocates the object under the "ObstacleDI" tag,
 * builds the part every created object shares plus the "OBST" record at +0x10C (initObstacleShapeRecord), and
 * finally reads the obstacle-only switches and values out of the parameter node. */
/* Object-factory creator for plain objects: allocate an obstacle, init the shared object part and OBST record, then read the obstacle-only options, effect name, event id and default-properties node out of the parameter node. */ extern "C" void *createObstacle(void *node) {
    /* What this creator adds past the part every created object shares. */
    struct Obstacle {
        u8 pad[0x108];
        void *vtable;        /* 0x108 the obstacle's own vtable, lbl_8033B440 */
        s32 obst;            /* 0x10C the "OBST" record initObstacleShapeRecord fills in */
        u8 pad110[0x190 - 0x110];
        u32 options;         /* 0x190 the OBS_OPT_* bits */
        const char *effect;  /* 0x194 the fabric's effect name, "" when there is none */
        s32 sobjEvent;       /* 0x198 "sobj_event", -1 when the node has none */
        void *defaultProps;  /* 0x19C the "default_properties" child node */
    };
    /* The parameter node: reads values and child nodes by key through its vtable. */
    class Node {
    public:
        virtual void s8();
        virtual void sC();
        virtual void s10();
        virtual const char *getString(const char *);  /* 0x14: a string value */
        virtual void s18();
        virtual void s1C();
        virtual s32 getInt(const char *, s32);   /* 0x20: an int, with a default */
        virtual void s24();
        virtual void s28();
        virtual void s2C();
        virtual s32 getFlag(const char *, s32);  /* 0x30: a boolean, with a default */
        virtual void s34();
        virtual void s38();
        virtual void s3C();
        virtual void s40();
        virtual void s44();
        virtual void s48();
        virtual void s4C();
        virtual void s50();
        virtual void s54();
        virtual void s58();
        virtual void *getNode(const char *);     /* 0x5C: a child node */
    };
    const char *base = lbl_8033AF80;
    void *object;
    object = operatorNew(0x1A0, (void *)OBS_TAG_OBSTACLE);
    if (object != 0) {
        initPlacedObject((F92Obj *)object);                 /* what every created object starts with */
        ((Obstacle *)object)->vtable = lbl_8033B440;   /* ... drawn and updated as an obstacle */
        ((void (*)(void *))noopObstacleInitStub)(&((Obstacle *)object)->obst);
        ((Obstacle *)object)->options = 0;
        {
            Obstacle *sub = (Obstacle *)object;
            sub->obst = 0;                             /* the "OBST" fourcc, which initObstacleShapeRecord rewrites */
            initObstacleShapeRecord(&sub->obst, node);             /* the obstacle settings held in the node */
        }
        if (isAllowedObstacleType(node) == 0) ((Obstacle *)object)->options |= OBS_OPT_NOT_FLOATER;
        if (((Node *)node)->getFlag(OBS_KEY_FACING_TEST, 0)) ((Obstacle *)object)->options |= OBS_OPT_FACING_TEST;
        if (((Node *)node)->getFlag(OBS_KEY_REFLECT_LOAD, 0)) ((Obstacle *)object)->options |= OBS_OPT_REFLECT_LOAD;
        if (((Node *)node)->getFlag(OBS_KEY_FACING_X_TEST, 0)) ((Obstacle *)object)->options |= OBS_OPT_FACING_X;
        if (((Node *)node)->getFlag(OBS_KEY_FABRIC, 0)) {
            ((Obstacle *)object)->options |= OBS_OPT_FABRIC;
            ((Obstacle *)object)->effect = ((Node *)node)->getString(OBS_KEY_EFFECT);
        } else {
            ((Obstacle *)object)->effect = OBS_NO_EFFECT;
        }
        if (((Node *)node)->getFlag(OBS_KEY_DRAW_LAST, 0)) ((Obstacle *)object)->options |= OBS_OPT_DRAW_LAST;
        if (((Node *)node)->getFlag(OBS_KEY_ONESIDED, 0)) ((Obstacle *)object)->options |= OBS_OPT_ONESIDED;
        ((Obstacle *)object)->sobjEvent = ((Node *)node)->getInt(OBS_KEY_SOBJ_EVENT, -1);
        ((Obstacle *)object)->defaultProps = ((Node *)node)->getNode(OBS_KEY_DEFAULT_PROPS);
    }
    return object;
}

extern u32 allowedObstacleTypes[];
extern "C" u32 placedObjectCreators[8];
extern u8 sKeyType[];
__declspec(section ".sdata") extern u8 sKeyType[];
extern "C" int isAllowedObstacleType(void *node) {
    /* Return 1 if the node's "type" string is one of the allowed obstacle
     * types ("floater", "gfx"), otherwise 0. */
    class ParameterNode {
    public:
        virtual void v0();
        virtual void v4();
        virtual void v8();
        virtual char *getString(const char *, u32, u32);
    };
    u32 allowedTypes[3];
    u32 *typeEntry = allowedObstacleTypes;
    allowedTypes[0] = *typeEntry++;
    allowedTypes[1] = *typeEntry++;
    allowedTypes[2] = *typeEntry;
    char *nodeType = ((ParameterNode *)node)->getString(OBJ_KEY_TYPE, allowedTypes[1], allowedTypes[0]);
    u32 *candidate = allowedTypes;
    while (*candidate != 0) {
        if (stricmp((const char *)*candidate, nodeType) == 0) return 1;
        candidate++;
    }
    return 0;
}

/* Initialize an obstacle shape record ("OBST", 0x84 bytes) from config properties.
 * Rejects disallowed types, fills header/mass/inertia/surface/shape data, and
 * returns 1 on success or 0 on failure. */
extern "C" s32 initObstacleShapeRecord(void *shapeRecord, void *configMgr) {
    char *dest = (char *)shapeRecord;
    const char *base = lbl_8033AF80;
    F8988Mgr *mgr = (F8988Mgr *)configMgr;
    const char *typeName;
    void *modelRes;
    u32 shapeIndex;
    char *shapeName;
    char **entry;
    u32 allowedTypes[3];
    u32 *source = allowedObstacleTypes;
    allowedTypes[0] = *source++;
    allowedTypes[1] = *source++;
    allowedTypes[2] = *source;
    typeName = mgr->get((const char *)sKeyType);
    int typeFound;
    u32 *candidate = allowedTypes;
    while (*candidate != 0) {
        if (stricmp((const char *)*candidate, typeName) == 0) {
            typeFound = 1;
            goto typeChecked;
        }
        candidate++;
    }
    typeFound = 0;
typeChecked:
    if (typeFound) goto failed;
    *(u32 *)dest = 0x4F425354;
    *(s32 *)(dest + 4) = 0x84;
    *(s32 *)(dest + 0x54) = 0;
    if (mgr->has(base + 0x168)) {
        if (mgr->has2(base + 0x168)) {
            *(s32 *)(dest + 0x54) |= 4;
        } else {
            *(s32 *)(dest + 0x54) |= 8;
        }
    }
    *(s32 *)(dest + 0x80) = 0;
    *(f32 *)(dest + 8) = mgr->getFD(sKeyMass, gDefaultMass);
    *(f32 *)(dest + 0xC) = mgr->getFD(sKeyMx, gDefaultInertia);
    *(f32 *)(dest + 0x10) = mgr->getFD(sKeyMy, gDefaultInertia);
    *(f32 *)(dest + 0x14) = mgr->getFD(sKeyMz, gDefaultInertia);
    s32 initial;
    if (mgr->has(base + 0x178)) {
        initial = surfaceTypeFromName(mgr->get(base + 0x178));
    } else {
        initial = 0x64;
    }
    *(s32 *)(dest + 0x48) = initial;
    *(f32 *)(dest + 0x4C) = mgr->getFD(base + 0x184, 1.0f);
    FAANames2 names = *(FAANames2 *)sShapeTypeNames;
    shapeName = (char *)mgr->get((const char *)sKeyType);
    entry = (char **)names.w;
    shapeIndex = 0;
    while (stricmp(*entry, shapeName) != 0) {
        shapeIndex++;
        entry++;
        if (shapeIndex == 0x18) {
            Abend_Panic(base + 0x190, shapeName);
        }
    }
    *(s32 *)(dest + 0x50) = shapeIndex;
    switch (shapeIndex) {
    case 0:
    case 14:
    case 17:
    case 19:
        *(f32 *)(dest + 0x58) = mgr->getF(sKeyRad);
        break;
    case 1:
    case 2:
    case 3:
    case 6:
    case 15:
        *(f32 *)(dest + 0x58) = mgr->getF(sKeyDx);
        *(f32 *)(dest + 0x5C) = mgr->getF(sKeyDy);
        *(f32 *)(dest + 0x60) = mgr->getF(sKeyDz);
        break;
    case 4:
        *(f32 *)(dest + 0x58) = mgr->getF(base + 0x1A8);
        *(f32 *)(dest + 0x5C) = mgr->getF(sKeyTopRad);
        *(f32 *)(dest + 0x60) = mgr->getF(sKeyHit);
        break;
    case 8:
        *(f32 *)(dest + 0x58) = mgr->getF(sKeyHit);
        *(f32 *)(dest + 0x5C) = mgr->getF(sKeyWid);
        *(f32 *)(dest + 0x60) = mgr->getF(sKeyLen);
        break;
    case 5:
    case 7:
        *(f32 *)(dest + 0x58) = mgr->getF(sKeyRad);
        *(f32 *)(dest + 0x5C) = mgr->getF(sKeyHit);
        break;
    case 9:
        *(f32 *)(dest + 0x58) = mgr->getF(base + 0x1B4);
        *(f32 *)(dest + 0x5C) = mgr->getF(base + 0x1C0);
        break;
    case 10:
    {
        const char *src = mgr->getD(base + 0x1CC, sEmptyDefault);
        s32 bytesLeft = 0x10;
        char *out = dest + 0x58;
        u8 ch;
        goto body1;
        for (;;) {
            if (--bytesLeft <= 0) { out[-1] = 0; break; }
        body1:
            ch = *src++;
            *out++ = ch;
            if ((s8)ch == 0) break;
        }
        if (*(s8 *)(dest + 0x58) != 0) {
            goto done;
        }
        src = mgr->getD(sKeyModel, sEmptyDefault);
        bytesLeft = 0x10;
        out = dest + 0x58;
        goto body2;
        for (;;) {
            if (--bytesLeft <= 0) { out[-1] = 0; break; }
        body2:
            ch = *src++;
            *out++ = ch;
            if ((s8)ch == 0) break;
        }
        {
            char *dotPos = gameStrrchr(dest + 0x58, 0x2E);
            if (dotPos == 0) {
                goto done;
            }
            *dotPos = 0;
        }
        out = dest + 0x58;
        bytesLeft = 0x10;
        src = sPlnExt;
        while (out[0] != 0) {
            bytesLeft--;
            out++;
        }
        if (bytesLeft <= 0) {
            break;
        }
        goto body3;
        for (;;) {
            if (--bytesLeft <= 0) { out[-1] = 0; break; }
        body3:
            ch = *src++;
            *out++ = ch;
            if ((s8)ch == 0) break;
        }
        break;
    }
    case 20:
    {
        const char *src = mgr->getD(base + 0x1CC, sEmptyDefault);
        s32 bytesLeft = 0x10;
        char *out = dest + 0x58;
        u8 ch;
        goto body4;
        for (;;) {
            if (--bytesLeft <= 0) { out[-1] = 0; break; }
        body4:
            ch = *src++;
            *out++ = ch;
            if ((s8)ch == 0) break;
        }
        if (*(s8 *)(dest + 0x58) != 0) {
            goto done;
        }
        src = mgr->getD(sKeyModel, sEmptyDefault);
        bytesLeft = 0x10;
        out = dest + 0x58;
        goto body5;
        for (;;) {
            if (--bytesLeft <= 0) { out[-1] = 0; break; }
        body5:
            ch = *src++;
            *out++ = ch;
            if ((s8)ch == 0) break;
        }
        {
            char *dotPos = gameStrrchr(dest + 0x58, 0x2E);
            if (dotPos == 0) {
                goto done;
            }
            *dotPos = 0;
        }
        out = dest + 0x58;
        bytesLeft = 0x10;
        src = sMshExt;
        while (out[0] != 0) {
            bytesLeft--;
            out++;
        }
        if (bytesLeft <= 0) {
            break;
        }
        goto body6;
        for (;;) {
            if (--bytesLeft <= 0) { out[-1] = 0; break; }
        body6:
            ch = *src++;
            *out++ = ch;
            if ((s8)ch == 0) break;
        }
        break;
    }
    case 11:
    {
        void *model = (void *)mgr->get(sKeyModel);
        modelRes = (void *)MRModel_LoadModel(model);
        memcpy(dest + 0x58, (u8 *)modelRes + 0x2C, 0x1C);
        *(f32 *)(dest + 0x70) = mgr->getFD(base + 0x1D8, gZero);
        ((void (*)(void *))MRModel_ReleaseResource)(modelRes);
        break;
    }
    case 12:
        *(f32 *)(dest + 0x58) = mgr->getF(sKeyRad);
        *(f32 *)(dest + 0x5C) = mgr->getF(sKeyHit);
        break;
    case 13:
    case 18:
    case 22:
        *(f32 *)(dest + 0x58) = mgr->getF(sKeyRad);
        *(f32 *)(dest + 0x5C) = mgr->getF(sKeyLen);
        *(f32 *)(dest + 0x60) = gGravity * mgr->getFD(base + 0x1EC, gZero);
        break;
    case 16:
    {
        *(f32 *)(dest + 0x58) = mgr->getF(sKeyDx);
        *(f32 *)(dest + 0x5C) = mgr->getF(sKeyDy);
        *(f32 *)(dest + 0x60) = mgr->getF(sKeyDz);
        const FAAVec *vec = &mgr->getV(base + 0x204);
        *(f32 *)(dest + 0x64) = vec->x;
        *(f32 *)(dest + 0x68) = vec->y;
        *(f32 *)(dest + 0x6C) = vec->z;
        break;
    }
    case 21:
    {
        const char *src = (const char *)mgr->get(sKeyModel);
        s32 bytesLeft = 0x10;
        char *out = dest + 0x6C;
        u8 ch;
        goto body7;
        for (;;) {
            if (--bytesLeft <= 0) { out[-1] = 0; break; }
        body7:
            ch = *src++;
            *out++ = ch;
            if ((s8)ch == 0) break;
        }
        *(f32 *)(dest + 0x58) = mgr->getF(sKeyRad);
        *(f32 *)(dest + 0x5C) = mgr->getFD(sKeyYRad, *(f32 *)(dest + 0x58));
        const FAAVec &vec = mgr->getV(sKeyOffset);
        *(f32 *)(dest + 0x60) = vec.x;
        *(f32 *)(dest + 0x64) = vec.y;
        *(f32 *)(dest + 0x68) = vec.z;
        break;
    }
    default:
        break;
    }
done:
    return 1;
failed:
    *(u32 *)dest = 0;
    return 0;
}

/* Empty stub called on a newly created obstacle's OBST field; does nothing in this build. */ extern "C" void noopObstacleInitStub(void) {
    /* No-op stub: called on a newly created obstacle's OBST field, does nothing in this build. */
}

#pragma scheduling invalid_target
extern "C" void *initPlacedObject(F92Obj *obj) {
    /* Initialize a fresh placed object: install the base dispatch table and default
     * fields, fill the two name/model buffers with 'a', and mark the index unset (-1). */
    f32 dropHeight = gDefaultDropHeight;
    f32 zero = gZero;
    obj->w108 = sPlacedObjInitVT;
    obj->w78 = 0;
    obj->f7c = zero;
    obj->f80 = zero;
    obj->w104 = 0;
    obj->f24 = 0;
    obj->f20 = 0;
    obj->f28 = dropHeight;
    obj->b60 = 1;
    memset(obj, 0x61, 0x20);
    memset((char *)obj + 0x61, 0x61, 0x10);
    obj->w74 = -1;
    return obj;
}
#pragma scheduling on
extern "C" s32 buildPlacementMatrix(void *out, void *self, s32 arg);
extern "C" int strcmp(const char *, const char *);
#pragma use_lmw_stmw off
/* Return the list of placed objects created from every child node named "object", transformed by this node's placement matrix. */ extern "C" void *collectObjectChildren(void *self) {
    /* Collect child nodes named "object" and build a linked list of placed instances. */
    class Node {
    public:
        virtual const char *name();
    };
    class List {
    public:
        virtual void *s4();
        virtual void *s8();
        virtual void *sC();
        virtual void *s10();
        virtual void *s14();
        virtual void *s18();
        virtual void *s1C();
        virtual void *s20();
        virtual void *s24();
        virtual void *s28();
        virtual void *s2C();
        virtual void *s30();
        virtual void *s34();
        virtual void *s38();
        virtual void *s3C();
        virtual void *s40();
        virtual void *s44();
        virtual void *s48();
        virtual void *s4C();
        virtual void *s50();
        virtual void *s54();
        virtual void *s58();
        virtual void *get(s32);
    };

    u8 frameData[0x30];
    void *transform;
    void *head;
    void *child;
    s32 index;

    transform = 0;
    if (buildPlacementMatrix(frameData, self, 0) != 0) {
        transform = frameData;
    }
    head = 0;
    index = 0;
    goto get_node;

body:
    if (strcmp(((Node *)child)->name(), (const char *)&sObjectNameStr) == 0) {
        void *placed = createPlacedObject(child, (s32)transform, 0);
        *(void **)((u8 *)placed + 0x24) = head;
        head = placed;
    }
    index++;

get_node:
    child = ((List *)self)->get(index);
    if (child != 0) {
        goto body;
    }

    return head;
}

#pragma push
#pragma scheduling invalid_target
/* Create a placed object from the given node and push it onto the global placed-object list. */ extern "C" void *createAndLinkPlacedObject(void *node) {
    /* Create a placed object from the given node and push it onto the global
     * placed-object list (placedObjectList). */
    void *placedObj = createPlacedObject(node, 0, 1);
    pushNodeOntoList((F92Node **)&placedObjectList, (F92Node *)placedObj);
    return placedObj;
}
#pragma scheduling on
#pragma pop
/* Push `node` onto the front of the F92Node list headed by `*list`. */
/* Push `node` onto the front of the placed-object list headed by `*list`. */ extern "C" void pushNodeOntoList(F92Node **list, F92Node *node) {
    node->next = *list;
    *list = node;
}

__declspec(section ".sdata") extern u8 sDynoName[];
extern "C" s32 isDynoNode(void *node) {
    /* Nonzero when the node's virtual name is "dyno" (case-insensitive). */
    struct NameNode { virtual const char *getName(); };
    return stricmp(((NameNode *)node)->getName(), (const char *)sDynoName) == 0;
}

/* Case-insensitive check that a scene node's virtual getName() equals "object_properties". */ extern "C" s32 isNodeNamedObjectProperties(void *node) {
#define kObjectPropertiesName sObjectPropertiesName
    /* Returns nonzero when the node's virtual name is "object_properties" (case-insensitive). */
    struct NameNode { virtual const char *getName(); };
    return stricmp(((NameNode *)node)->getName(), (const char *)kObjectPropertiesName) == 0;
#undef kObjectPropertiesName
}

extern u8 gClassFilePool[];
void *getQuietValueFile(char *);
void releaseValueFile(void);
extern "C" int vsprintf(char *, const char *, va_list);
extern void *operatorNew(u32, void *);
extern void *getQuietValueFile(char *);
extern void releaseValueFile(void);
/* Format a variadic resource name, turn it into a "class_file" owner with
 * getQuietValueFile, and prepend an 8-byte node holding that owner to the global
 * owner list gResourceOwnerList; free the node and owner if parsing produced nothing. */
extern "C" void registerResourceOwner(const char *format, ...) {
    char buffer[0x100];
    void *node;
    void *parsed;
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    node = operatorNew(8, gClassFilePool);
    if (node != 0) {
        *(void * volatile *)node = getQuietValueFile((void *)buffer);
    }
    parsed = *(void * volatile *)node;
    if (parsed != 0) {
        *(void **)((u8 *)node + 4) = gResourceOwnerList;
        gResourceOwnerList = node;
    } else if (node != 0) {
        if (parsed != 0) {
            releaseValueFile(parsed);
        }
        *(void * volatile *)node = 0;
        ((void (*)(void *))fn_80128668)(node);
    }
}

__declspec(section ".sdata") extern u8 lbl_8055B2DC[];
/* Search the resource-owner list for a node accepted by a type predicate whose "name" matches; abort with "Can't find" when absent. */ extern "C" void *findNodeByName(void *arg0, void *arg1) {
    /* Search the linked list of owners in gResourceOwnerList for a node accepted by
       the predicate arg0 whose name (looked up with key "name" / lbl_8055B2DC)
       matches arg1. Walks each owner's get(index) sequence; aborts with
       "Can't find \"%s\"" if not found. */
    class Owner {
    public:
        virtual void f0();
        virtual void *get(s32 index);
    };
    class Node {
    public:
        virtual void f0();
        virtual void f4();
        virtual void f8();
        virtual const char *name(const char *key);
    };
    void *node = 0;
    void *list = *(void * volatile *)&gResourceOwnerList;
    s32 index = 0;
    goto outer_check;
next_list:
    index = 0;
    goto get_next;
check_node:
    if (((s32 (*)(void *))arg0)(node) == 0) goto increment;
    if (stricmp(((Node *)node)->name((const char *)lbl_8055B2DC),
                (const char *)arg1) == 0) goto list_advance;
increment:
    index++;
get_next:
    node = ((Owner *)*(void **)list)->get(index);
    if (node != 0) goto check_node;
list_advance:
    list = *(void **)((char *)list + 4);
outer_check:
    if (node != 0) goto done;
    if (list != 0) goto next_list;
done:
    if (node == 0) Abend_Panic((const char *)lbl_8033B210, (const char *)arg1);
    return node;
}

/* Look up a named "dyno" node: search the owner list via findNodeByName, using the dyno-type predicate isDynoNode, for a node whose name matches `name`. */
/* Search the resource-owner list for a node named `name` that passes the isDynoNode predicate. */ extern "C" void findDynoResourceOwner(void *nodeName) {
    findNodeByName((void *)isDynoNode, nodeName);
}

/* Look up a named "object_properties" node: search the owner list via findNodeByName, using the object-properties predicate isNodeNamedObjectProperties, for a node whose name matches `name`. */
/* Find the named "object_properties" node in the resource-owner list via findNodeByName; aborts if absent. */ extern "C" void findObjectPropertiesNode(void *name) {
    findNodeByName((void *)isNodeNamedObjectProperties, name);
}

#pragma dont_inline on
extern "C" void *findOrCreateDynoObject(void *name) {
    /* Look up a placed object named "name" in the linked list at placedObjectList
       (next at +0x20); if not found, register the name via findDynoResourceOwner
       and create/append one. */
    F92Node *node = (F92Node *)placedObjectList;
    while (node != NULL) {
        if (stricmp((char *)name, (char *)node) == 0) {
            break;
        }
        node = node->next;
    }
    if (node == NULL) {
        findDynoResourceOwner(name);
        node = (F92Node *)((void *(*)(void))createAndLinkPlacedObject)();
    }
    return node;
}
#pragma dont_inline reset
extern "C" void transformPoint(void *, void *, void *);
extern "C" void mat33Mul(void *, void *, void *);
extern "C" void noopStageObjectLoadHook(void *, void *);
extern "C" u8 lbl_8055EC7C;
extern "C" void fn_801F973C(void *arg0, void *arg1, u32 arg2)
{
  u8 scratch[0x38];
  u32 temp;
  u32 flags;
  register s32 zero;
  void *node;
  class DispatchPad { public: char pad[0x108]; };
  class Dispatchable : public DispatchPad {
  public:
    virtual void v0();
    virtual void v1();
    virtual void call(void *, void *);
  };
  if (((!node) && (!node)) && (!node))
  {
  }
  if ((arg2 & 2) != 0)
  {
    temp = (*((volatile u8 *) (&lbl_8055EC7C))) == 0;
    flags = (*((volatile u32 *) (((u8 *) arg0) + 0x24))) != 0;
    *((volatile u8 *) (&lbl_8055EC7C)) = temp;
    if (temp != 0)
    {
      flags |= 2;
    }
    node = arg0;
    zero = 0;
    while (node != 0)
    {
      *((s32 *) (scratch + 0x34)) = zero;
      *((s32 *) (scratch + 0x30)) = zero;
      transformPoint(scratch + 0x24, ((u8 *) node) + 0x54, arg1);
      mat33Mul(scratch, ((u8 *) node) + 0x30, arg1);
      s32 value = *((s32 *) (((u8 *) arg1) + 0x34));
      *((s32 *) (scratch + 0x30)) = flags;
      *((s32 *) (scratch + 0x34)) = value;
      ((Dispatchable *) node)->call(scratch, node);
      node = *((void **) (((u8 *) node) + 0x24));
    }
  }
  if ((arg2 & 1) != 0)
  {
    noopStageObjectLoadHook(arg0, arg1);
  }
}

/* Build a dynamic object ("dyno") from a level node: resolve its type definition, initialize a parameter record, reject disallowed types (unless flags allows), wrong-difficulty types or "Star", then spawn the type's object list. */ extern "C" void *createDynoObject(void *node, s32 flags) {
    struct Lookup {
        virtual void a();
        virtual void b();
        virtual void c();
        virtual void *get(const char *);
    };
    struct Dispatch {
        u8 padding[0x108];
        virtual void a();
        virtual void init(void *, void *);
    };
    /* Build a dynamic object ("dyno") from a level node: look up its type,
       initialize a parameter record, then reject disallowed types (+0x2A0),
       types whose difficulty level differs from the current one (+0x2E0) or
       "Star" (+0x318), otherwise register the object. */
    extern void Abend_Log(const char *, ...);
    extern s32 getDifficultySceneType(void);
    extern int strcmp(const char *, const char *);
    extern u8 lbl_8055EC42;
    register char *logBase = lbl_8033AF80;
    char *dynoName = (char *)((Lookup *)node)->get((const char *)sDynoName);
    void *dynoType = findOrCreateDynoObject(dynoName);
    u8 params[0x40];

    *(s32 *)(params + 0x34) = 0;
    *(s32 *)(params + 0x30) = 0;
    ((Dispatch *)dynoType)->init(params, node);

    if (*(u8 *)((u8 *)dynoType + 0x2C) != 0 && (flags & 4) == 0) {
        Abend_Panic(logBase + 0x2A0, dynoType);
    }
    if (*(s32 *)(params + 0x38) != getDifficultySceneType()) {
        Abend_Log(logBase + 0x2E0, dynoName);
    } else if (lbl_8055EC42 != 0 && strcmp(dynoName, (const char *)lbl_8055B37C) == 0) {
        Abend_Log(logBase + 0x318, dynoName);
    } else {
        ((void (*)(void *, void *, u32))fn_801F973C)(dynoType, params, (u32)flags);
    }
}

#pragma dont_inline on
/* Scan nodeList by index and create a dyno object for each node whose name
   matches "object" (sObjectNameStr, case-insensitive). */
extern "C" void createDynoObjectsFromList(void *nodeList, s32 flags) {
    class Node {
    public:
        virtual const char *getName();
    };
    class List {
    public:
        virtual void *s4();
        virtual void *s8();
        virtual void *sC();
        virtual void *s10();
        virtual void *s14();
        virtual void *s18();
        virtual void *s1C();
        virtual void *s20();
        virtual void *s24();
        virtual void *s28();
        virtual void *s2C();
        virtual void *s30();
        virtual void *s34();
        virtual void *s38();
        virtual void *s3C();
        virtual void *s40();
        virtual void *s44();
        virtual void *s48();
        virtual void *s4C();
        virtual void *s50();
        virtual void *s54();
        virtual void *s58();
        virtual void *get(s32);
    };
    void *node;
    char *nodeName;
    s32 index = 0;
    goto get_cur;
body:
    nodeName = (char *)((Node *)node)->getName();
    if (stricmp(nodeName, (const char *)&sObjectNameStr) == 0) {
        createDynoObject(node, flags);
    }
    index++;
get_cur:
    node = ((List *)nodeList)->get(index);
    if (node != 0) {
        goto body;
    }
}
/* Destroy the chain of objects linked through the +0x24 child link of `parent`,
 * starting with its first child; the chain itself is left linked, only its
 * members are destroyed. */
/* Destroys every object on the child chain hanging off parent's +0x24 link, calling each object's destructor with the delete flag set; the chain links are left intact. */ extern "C" void destroyPlacedObjectChildren(F92Obj *parent) {
    /* The same dispatch table as in destroyPlacedObjectList: it is kept at +0x108, so a base
     * class of that size reaches it, and its first declared virtual is the table's
     * slot 8 - the destructor, called with the delete flag set. */
    class DispatchPad {
    public:
        char pad[0x108];
    };
    class Destroyable : public DispatchPad {
    public:
        virtual void destroy(int);
    };
    F92Obj *cur = (F92Obj *)*(void **)((char *)parent + 0x24);
    F92Obj *next;
    while (cur != NULL) {
        next = (F92Obj *)*(void **)((char *)cur + 0x24);
        if (cur != NULL) {
            ((Destroyable *)cur)->destroy(1);
        }
        cur = next;
    }
}
#pragma scheduling on
/* Destroy every placed object on the list whose head is *listHead: each object
 * first loses the child chain hanging off its +0x24 link
 * (destroyPlacedObjectChildren), then the object itself, and the list head is
 * cleared once the walk is done. Called on static-object subsystem shutdown. */
extern "C" void destroyPlacedObjectList(F92Node **listHead) {
    /* A placed object keeps its dispatch table at +0x108; MWCC reaches it through
     * a base class of that size, whose first declared virtual is the table's slot
     * 8 - the destructor, called here with the delete flag set. */
    class DispatchPad {
    public:
        char pad[0x108];
    };
    class Destroyable : public DispatchPad {
    public:
        virtual void destroy(int);
    };
    F92Node *object = *listHead;
    F92Node *nextObject;
    while (object != 0) {
        destroyPlacedObjectChildren((F92Obj *)object);
        nextObject = object->next;
        if (object != 0) {
            ((Destroyable *)object)->destroy(1);
        }
        object = nextObject;
    }
    *listHead = 0;
}

#pragma dont_inline on
/* Resolve a resource from arg0, and if it contains an "objects" child apply createDynoObjectsFromList to it with arg1. */
/* Resolves the value file at resourcePath and, if it holds an "objects" list, creates dyno objects from that list with objectType and releases the file. */ extern "C" void createDynoObjectsFromResource(void *resourcePath, s32 objectType) {
    F9Resource *resource = (F9Resource *)getQuietValueFile(resourcePath);
    if (resource != 0) {
        if (resource->s10(&sObjectsKey) != 0) {
            createDynoObjectsFromList(resource->s8(&sObjectsKey), objectType);
        }
        releaseValueFile(resource);
    }
}
/* Configure static objects/collections on startup from named resources under the "objects" group. */
/* Loads the stage's static object/collection resources under the "objects" group at startup. */ extern "C" int initObjectResources(void) {
    void *objects;
    char *stringPool = lbl_8033AF80;
    getResourceValue(&objects, stringPool + 0x35C, &sObjectsKey);
    if (objects != 0) createDynoObjectsFromList(objects, 3);
    createDynoObjectsFromResource(stringPool + 0x368, 3);
    F9Manager *manager = *(F9Manager **)((u8 *)getTrackRootObject() + 0x20);
    if (manager->s30(stringPool + 0x378, 0) != 0)
        createDynoObjectsFromResource(stringPool + 0x38C, 3);
    createDynoObjectsFromResource(stringPool + 0x39C, 2);
    clearAndFreeObject(&objects, -1);
}
#pragma dont_inline reset

// One node of the static-object ("StaticObject"/GOB) lists chained through
// `next`. Only the fields this unit reads are named; the rest is id, name and
// position data handled by the code that creates the nodes.
struct StaticGob {
    s32 modelId;          // +0x00 model instance drawn from the world matrix
    f32 world[12];        // +0x04 inline 3x4 world matrix (used when worldOverride is 0)
    void *worldOverride;  // +0x34 external world matrix, used when non-null
    u8 pad_38[4];         // +0x38
    s32 gobId;        // +0x3C GOB id to sort/search on (negative: not in the table)
    u8 flag40;        // +0x40 active: drawn by the static-GOB passes when set
    u8 flag41;        // +0x41 set: drawn by the batched cull pass, clear: by the plain pass
    StaticGob *next;  // +0x44 next GOB in the list
};

/* qsort comparator: order StaticGob nodes by their GOB id (+0x3C). */
extern "C" s32 compareStaticGobId(StaticGob **lhs, StaticGob **rhs) {
    return (*lhs)->gobId - (*rhs)->gobId;
}

/* buildStaticGobTable - once the stage's objects exist, count the nodes with a valid GOB id in
 * the two static-object lists (staticGobList first, then the draw_last list
 * staticGobListDrawLast), allocate the sorted table staticGobIdTable for them under the
 * "StaticGOB tab" tag, fill it in that same order and qsort it by GOB id, so the GOB-flag
 * event handler (applyStaticGobActiveEvent) can binary-search it. */
#pragma push
#pragma scheduling 603
extern "C" void buildStaticGobTable(void) {
    extern char staticGobTabTag[];                // "StaticGOB tab": alloc name
    extern void *operatorNewArray(u32, void *);
    extern int qsort(void *, u32, u32, int (*)(const void *, const void *));
    extern int compareStaticGobId(const void *, const void *);
    s32 tableIndex;
    staticGobCount = 0;
    {
        StaticGob *gob = (StaticGob *)staticGobList;
        while (gob != 0) {
            if (gob->gobId >= 0)
                ++staticGobCount;
            gob = gob->next;
        }
    }
    {
        StaticGob *gob = (StaticGob *)staticGobListDrawLast;
        while (gob != 0) {
            if (gob->gobId >= 0)
                ++staticGobCount;
            gob = gob->next;
        }
    }
    if (staticGobCount >= 1) {
        staticGobIdTable = (void **)operatorNewArray(staticGobCount * 4, staticGobTabTag);
        tableIndex = 0;
        {
            StaticGob *gob = (StaticGob *)staticGobList;
            while (gob != 0) {
                if (gob->gobId >= 0)
                    ((StaticGob **)staticGobIdTable)[tableIndex++] = gob;
                gob = gob->next;
            }
        }
        {
            StaticGob *gob = (StaticGob *)staticGobListDrawLast;
            while (gob != 0) {
                if (gob->gobId >= 0)
                    ((StaticGob **)staticGobIdTable)[tableIndex++] = gob;
                gob = gob->next;
            }
        }
        qsort(staticGobIdTable, staticGobCount, 4, compareStaticGobId);
    }
}
#pragma pop

/* EventSetStaticGobActive - event-handler registry (src/game/world/event.c) callback for
 * event type 0xC, registered by initStaticGobSubsystem.  The script hands over a payload record;
 * binary-search the GOB id table buildStaticGobTable built for the GOB id it names and, on a hit,
 * write the record's byte into that GOB's +0x40 active flag (submitStaticGobModels only draws a GOB
 * with the flag set, and activateStageAnimations starts every GOB with it set).  Always reports the
 * 8 payload bytes as consumed. */
/* Event 0xC handler: binary-search the GOB id table and set the named GOB's +0x40 active flag; always consumes 8 payload bytes. */ extern "C" s32 applyStaticGobActiveEvent(void *payload) {
    /* The event record: a GOB id and the flag value to give it. */
    struct GobFlagEvent {
        s32 gobId;  /* +0x00 GOB id to look up */
        u8 flag;    /* +0x04 value for that GOB's +0x40 active flag */
    };
    GobFlagEvent *event = (GobFlagEvent *)payload;

    if (staticGobIdTable != 0) {
        s32 low = 0;
        s32 high = staticGobCount - 1;
        while (low <= high) {
            s32 mid = (low + high) / 2;
            StaticGob *node = ((StaticGob **)staticGobIdTable)[mid];
            if (event->gobId > node->gobId) low = mid + 1;
            else if (event->gobId < node->gobId) high = mid - 1;
            else {
                node->flag40 = event->flag;
                return 8;
            }
        }
    }
    return 8;
}

extern "C" void *getVehicleByNumber(s32);
extern "C" s32 checkStageItemsEnabled(void *stageContext) {
    /* Scan the 0x78-byte item list at arg0+0x20 (count at +0x3c0): if any item has type 0x50, require flag bit 4 in getVehicleByNumber(item[+0x6c])+0xa0 and return 1 only when all such items satisfy it. */
    char *item;
    s32 allRequiredFlagsSet = 0;
    char *itemsBase = (char *)stageContext + 0x20;
    s32 i;

    item = itemsBase;
    for (i = 0; i < *(s32 *)(itemsBase + 0x3c0); item += 0x78, i++) {
        if (*(s32 *)item == 0x50) {
            allRequiredFlagsSet = 1;
            if (!(*(u32 *)((char *)getVehicleByNumber(*(s32 *)(item + 0x6c)) + 0xa0) & 4)) {
                return 0;
            }
        }
    }
    return allRequiredFlagsSet;
}

extern "C" void Event_RegisterHandler(void *, s32);
extern "C" void stageSolBuildHookNoop(void);
__declspec(section ".sdata") extern const char lbl_8055B390[];
/* Initializes the StaticGOB/SolBuilder subsystem for a stage: loads its obstacle/track/tree value files, resets GOB state, allocates the static-object list head, resolves the anim and sound property managers, and registers the GOB-flag event handler. */ extern "C" void initStaticGobSubsystem(void *stageContext) {
    /* Initializes global subsystem state, logs setup strings, allocates a small handle slot, and registers callbacks. */
    extern s32 activeAnimCount;
    extern void *animPropertyManager;
    extern void *staticGobListDrawLast;
    extern u8 lbl_8055EC42;
    register u32 zero = 0;
    s32 stringPool = (s32)lbl_8033AF80;
    void *listHeadSlot;

    placedObjectList = (void *)zero;
    registerResourceOwner((const char *)(stringPool + 0x3BC));
    registerResourceOwner((const char *)(stringPool + 0x3D4), stageContext);
    registerResourceOwner((const char *)(stringPool + 0x39C));
    registerResourceOwner((const char *)(stringPool + 0x3E8));

    staticGobList = (void *)zero;
    lbl_8055EC3C = 1;
    staticGobListDrawLast = (void *)zero;
    staticGobIdTable = (void **)zero;
    staticGobCount = zero;
    lbl_8055EC42 = (u8)checkStageItemsEnabled(stageContext);
    gScratchArenaRemaining = -0x4E20;

    listHeadSlot = operatorNew(4, (void *)(stringPool + 0x3F8));
    if (listHeadSlot != 0)
        *(s32 *)listHeadSlot = zero;
    staticObjectListHead = (void **)listHeadSlot;
    nextStaticObjectId = 0x2710;
    activeAnimCount = zero;
    animPropertyManager = ((void *(*)(void *))findObjectPropertiesNode)((void *)lbl_8055B390);
    soundPropertyManager = (s32)(u32)((void *(*)(void *))findObjectPropertiesNode)((void *)kSoundTypeName);
    ((void (*)(void *))stageSolBuildHookNoop)(stageContext);
    Event_RegisterHandler((void *)applyStaticGobActiveEvent, 0xC);
}

extern void EventUnInstallHandler(void *);
extern void shutdownTerrainSolids(void);
extern void fn_80128668(void);
/* fn_80128668 is the game's C++ object free (MemFreeRing with allocation source 3).
 * rename_symbol cannot take the name freeCppObject (already used elsewhere in the
 * project), so alias it locally, as text_80179D08_.c and text_80218E98.cpp do. */
#define freeCppObject fn_80128668
extern void freeNewArrayBlock(void *);
/* Stage-teardown counterpart of initStaticGobSubsystem: uninstalls the GOB-flag event
 * handler, runs the terrain-solids shutdown hook, frees the static-object list head and the
 * sorted static-GOB id table, then clears/destroys the static-GOB, stage-animation,
 * placed-object, resource-owner and stage-sound collections. */
/* Tears down everything initStaticGobSubsystem set up for the stage. */ extern "C" void shutdownStaticGobSubsystem(void) {
    EventUnInstallHandler((void *)applyStaticGobActiveEvent);
    shutdownTerrainSolids();
    soundPropertyManager = 0;
    if (staticObjectListHead != 0) {
        *staticObjectListHead = 0;
        freeCppObject();
    }
    staticObjectListHead = 0;
    if (staticGobIdTable != 0) {
        freeNewArrayBlock((void *)staticGobIdTable);
    }
    clear__Q211J2DBloSaver19CTextureNameConnectFv((void **)&staticGobList);
    clear__Q211J2DBloSaver19CTextureNameConnectFv((void **)&staticGobListDrawLast);
    destroyStageAnimList((void **)&sStageAnimList);
    destroyStageAnimList((void **)&lbl_8055EC60);
    destroyPlacedObjectList((F92Node **)&placedObjectList);
    destroyResourceOwnerList((void **)&gResourceOwnerList);
    destroyStageSoundList((void **)&sStageSoundList);
}
#undef freeCppObject

extern "C" void MRModel_ReleaseModel(s32);
void EventUnInstallHandler(void *);
void shutdownTerrainSolids(void);
void fn_80128668(void);
void freeNewArrayBlock(void);
extern "C" void destroyStageAnimList(void **);
void destroyPlacedObjectList(void *);
extern "C" void destroyResourceOwnerList(void **);
void destroyStageSoundList(void *);
extern "C" void clear__Q211J2DBloSaver19CTextureNameConnectFv(void **);
void fn_80128668(void);
extern "C" void startAnimPlayer(void *, s32, f32);
extern "C" void releaseAnimDataRef(void *);
extern "C" void freeAnimPlayer(void *);
void EventUnInstallHandler(void *);
void shutdownTerrainSolids(void);
void freeNewArrayBlock(void);
void destroyPlacedObjectList(void *);
void destroyStageSoundList(void *);
/* Clears a linked list of texture name connections, releasing each node's texture and freeing the node. */
extern "C" void clear__Q211J2DBloSaver19CTextureNameConnectFv(void **head) {
    void *node;
    void *next;
    node = *head;
    while (node != 0) {
        next = *(void **)((char *)node + 0x44);
        if (node != 0) {
            MRModel_ReleaseModel(*(s32 *)node);
            ((void (*)(void *))fn_80128668)(node);
        }
        node = next;
    }
    *head = 0;
}

/* Destroy a list of stage-animation groups: stop each group's animation player (+0x30), drop the references to its animation data (+0x34, count at +0x54), free the player and the node, then clear the head. */ extern "C" void destroyStageAnimList(void **listHead) {
    /* Destroy a linked list: tear down each node's resources/subitems, free the node, and clear the head. */
    int i;
    void *animDataPtr;
    void *groupNode;
    void *nextGroup;

    groupNode = *listHead;
    while (groupNode != 0) {
        nextGroup = *(void **)((char *)groupNode + 0x68);
        if (groupNode != 0) {
            startAnimPlayer(*(void **)((char *)groupNode + 0x30), 0, gZero);
            animDataPtr = groupNode;
            for (i = 0; i < *(s32 *)((char *)groupNode + 0x54); i++) {
                releaseAnimDataRef(*(void **)((char *)animDataPtr + 0x34));
                animDataPtr = (char *)animDataPtr + 4;
            }
            freeAnimPlayer(*(void **)((char *)groupNode + 0x30));
            ((void (*)(void *))fn_80128668)(groupNode);
        }
        groupNode = nextGroup;
    }
    *listHead = 0;
}

/* Destroy a singly-linked list of resource owners (next at +4): release each node's owned value-file object at +0 via releaseValueFile, clear the slot, free the node itself, then null the head. */ extern "C" void destroyResourceOwnerList(void **head) {
    /* Walk a singly-linked list (next at +4), destroying and freeing each node.
     * Each node owns an object at +0 freed via releaseValueFile; the slot is cleared
     * and the node is freed with fn_80128668, then the head is cleared. */
    void *node = *head;
    while (node != 0) {
        void *next = *(void **)((char *)node + 4);
        if (node != 0) {
            void *ownedObject = *(void **)node;
            if (ownedObject != 0) releaseValueFile(ownedObject);
            *(s32 *)node = 0;
            ((void (*)(void *))fn_80128668)(node);
        }
        node = next;
    }
    *head = 0;
}

extern "C" void destroyStageSoundList(void **listHead) {
    /* Tear down the stage's sound-entry list: for each node, delete its Sound3D
     * at +0x10 through the vtable's first slot (the destructor) with delete flag
     * 1 so the sound frees itself, clear the slot, free the node with the global
     * operator delete (fn_80128668), then clear the head. Nodes chain via +0x14. */
    struct Sound {
        virtual void release(s32 deleteSound);
    };
    void *node = *listHead;
    while (node != 0) {
        void *next = *(void **)((u8 *)node + 0x14);
        if (node != 0) {
            void *sound = *(void **)((u8 *)node + 0x10);
            if (sound != 0 && sound != 0) {
                ((Sound *)sound)->release(1);
            }
            *(void **)((u8 *)node + 0x10) = 0;
            ((void (*)(void *))fn_80128668)(node);
        }
        node = next;
    }
    *listHead = 0;
}

extern void* staticGobList;
extern void* staticGobListDrawLast;
extern void* sStageAnimList;
extern s32 randomIntInRange(s32, s32);
extern s32 startAnimPlayer(s32, s32, f32);
extern "C" s32 randomIntInRange(s32, s32, s32);
/* Marks flag/list nodes as active and starts playback for each active animation
 * group node in the third list (random choice when multiple clips, or clip 0). */
/* Mark every static gob node active, then start each stage animation group: a random clip when its state is not stopped, otherwise clip 0. */ extern "C" void activateStageAnimations(void) {
    unsigned char *node;
    void *groupNode;
    s32 clipIndex;
    s32 clipCount;
    node = (unsigned char *)staticGobList;
    while (node != 0) {
        node[0x40] = 1;
        node = *(unsigned char **)(node + 0x44);
    }
    node = (unsigned char *)staticGobListDrawLast;
    while (node != 0) {
        node[0x40] = 1;
        node = *(unsigned char **)(node + 0x44);
    }
    groupNode = sStageAnimList;
    while (groupNode != 0) {
        clipCount = *(s32 *)((char *)groupNode + 0x54);
        if (clipCount > 0) {
            if (*(s32 *)((char *)groupNode + 0x60) != 1) {
                clipIndex = randomIntInRange(0, 0, clipCount);
                startAnimPlayer(*(s32 *)((char *)groupNode + 0x30),
                            *(s32 *)((char *)groupNode + 0x34 + clipIndex * 4),
                            gZero);
            } else {
                startAnimPlayer(*(s32 *)((char *)groupNode + 0x30), 0, gZero);
            }
        }
        groupNode = *(void **)((char *)groupNode + 0x68);
    }
}

extern "C" int isObjectSetupActive(void);
extern "C" int initObjectResources();
/* Build the stage's static objects during world setup, unless a setup is already active. */ extern "C" void initObjectResourcesIfIdle(void) {
    // During world setup, build the stage's static-object/animation groups from the
    // "objects" resource data (initObjectResources), but only if that has not been done yet
    // (isObjectSetupActive reports an active setup).
    if (isObjectSetupActive() == 0) {
        initObjectResources();
    }
}

#pragma push
#pragma always_inline on
inline void fn_801FA2C4_setAnim(u8 *p, s32 mode) {
    typedef s32 (*Fn3)(s32, s32, s32);
    if (mode == 1)
        startAnimPlayer(*(void **)(p + 0x30), 0, gZero);
    else
        startAnimPlayer(*(void **)(p + 0x30), *(s32 *)(p + ((Fn3)randomIntInRange)(0, 0, *(s32 *)(p + 0x54)) * 4 + 0x34), gZero);
}
extern "C" f32 readFrameTime(void);
extern "C" u8 *getPlayerDrawListSlot(s32);
extern "C" f32 PSVECSquareDistance(const void *, const void *);
extern "C" void fn_801E6E9C(void *, f32);
extern "C" s32 isAnimClipFinished(void *);
extern "C" s32 getMaxTrackedObjects(void);
extern "C" void endStageDistanceAnimHook(void);
/* Once per frame the stage's distance-controlled animations -- the objects
 * fn_801FC274 built from the "objects" resource and pushed on the list
 * sStageAnimList -- are started and stopped by how far the player is from them,
 * and every animation player is advanced by the frame time.  A node of that
 * list:
 *   +0x24 its world position (the last column of the 3x4 matrix at +0x00)
 *   +0x30 its animation player, +0x34 the animation data it may play
 *   +0x54 how many of those there are
 *   +0x58 the load pass it was built in, +0x59 whether distance rules it
 *   +0x5c the squared radius it wakes inside, +0x60 its state, +0x68 the next
 * The state is 0 while it plays, 1 while it is stopped and 2 for the objects
 * that run whatever the distance is and are left alone here.  Playing and
 * stopped swap as the object comes within its radius carrying the tag of the
 * load pass now in effect -- the second byte of lbl_8055EC40, which
 * fn_801FC274 stamps new objects with its first -- and each playing object
 * holds one of the slots activeAnimCount counts against the cap getMaxTrackedObjects
 * returns (8).  A node with several clips picks a new one when the running
 * clip ends.  The sound entries of the other list, sStageSoundList, are then
 * switched on or off by that same tag, and the end-of-pass hook endStageDistanceAnimHook
 * runs. */
#pragma push
#pragma opt_propagation off
#pragma processor 750
/* Each frame, start or stop the stage's distance-controlled animations by player proximity and the current load-pass tag, advance their players, toggle pass-tagged sounds, then run the end-of-pass hook. */ extern "C" void updateStageDistanceAnims(void) {
    extern unsigned char lbl_8055EC40;
    u8 *passTag;
    u8 *node;
    int statePlaying;
    int stateStopped;
    f32 dt;
    dt = readFrameTime();
    node = (u8 *)sStageAnimList;
    stateStopped = 1;
    passTag = (u8 *)&lbl_8055EC40;
    statePlaying = 0;
    /* Every distance-controlled animation of the stage, in turn. */
    for (; node != 0; node = *(u8 **)(node + 0x68)) {
        s32 close = PSVECSquareDistance(getPlayerDrawListSlot(0) + 0x24, node + 0x24) < *(f32 *)(node + 0x5c);
        s32 active;
        s32 near;
        s32 state = *(s32 *)(node + 0x60);
        if (state != 2) {
            active = 0;
            near = 0;
            if (node[0x59] != 0 && close)
                near = 1;
            if (near != 0 && node[0x58] == passTag[1])
                active = 1;
            switch (state) {
            case 0:
                /* playing, but out of range or left behind by the load pass:
                 * stop it and give the tracked-object slot back */
                if (active == 0) {
                    activeAnimCount = activeAnimCount - 1;
                    *(s32 *)(node + 0x60) = stateStopped;
                    /* setAnim(node, stateStopped): the stopped state plays no
                     * clip at all, any other state picks one at random */
                    if (stateStopped != 1) {
                        s32 clip = ((s32 (*)(s32, s32, s32))randomIntInRange)(statePlaying, statePlaying, *(s32 *)(node + 0x54));
                        startAnimPlayer(*(void **)(node + 0x30), *(s32 *)(node + clip * 4 + 0x34), gZero);
                    } else
                        startAnimPlayer(*(void **)(node + 0x30), statePlaying, gZero);
                }
                break;
            case 1:
                /* stopped and now in range: start it, while the tracked-object
                 * cap (getMaxTrackedObjects) leaves room */
                if (active != 0 && activeAnimCount < getMaxTrackedObjects()) {
                    activeAnimCount = activeAnimCount + 1;
                    *(s32 *)(node + 0x60) = statePlaying;
                    if (statePlaying != 1) {
                        s32 clip = ((s32 (*)(s32, s32, s32))randomIntInRange)(statePlaying, statePlaying, *(s32 *)(node + 0x54));
                        startAnimPlayer(*(void **)(node + 0x30), *(s32 *)(node + clip * 4 + 0x34), gZero);
                    } else
                        startAnimPlayer(*(void **)(node + 0x30), statePlaying, gZero);
                }
                break;
            }
        }
        fn_801E6E9C(*(void **)(node + 0x30), dt);
        /* A node with several clips picks a fresh one once the running clip
         * reaches its end; a stopped one is simply held at no clip. */
        if (*(s32 *)(node + 0x54) > 1 && isAnimClipFinished(*(void **)(node + 0x30)) != 0) {
            s32 state2 = *(s32 *)(node + 0x60);
            if (state2 != 1) {
                s32 clip = ((s32 (*)(s32, s32, s32))randomIntInRange)(statePlaying, statePlaying, *(s32 *)(node + 0x54));
                startAnimPlayer(*(void **)(node + 0x30), *(s32 *)(node + clip * 4 + 0x34), gZero);
            } else
                startAnimPlayer(*(void **)(node + 0x30), statePlaying, gZero);
        }
    }
    {
        /* The sound entries built with the stage: the ones of the load pass now
         * in effect are switched on, everything an earlier pass left behind off. */
        u8 *tag = (u8 *)&lbl_8055EC40;
        u8 entryTag;
        u8 *sound;
        u8 *entry;
        for (entry = *(u8 **)&sStageSoundList; entry != 0; entry = *(u8 **)(entry + 0x14)) {
            sound = *(u8 **)(entry + 0x10);
            if (sound != 0) {
                entryTag = entry[0xc];
                if (entryTag == tag[1]) {
                    sound[0x4a] = 0;
                    sound[0x4b] = 1;
                    sound[0x49] = 1;
                } else {
                    sound[0x4a] = 1;
                    sound[0x4c] = 0;
                }
            }
        }
    }
    endStageDistanceAnimHook();
}
#pragma pop
extern "C" void drawAnimNodeModel(s32, void *);
extern "C" u32 canSubmitStaticModels(void);
extern "C" void MRModel_SubmitInstanceAt(s32, void *, s32, s32);
extern "C" void *staticGobListDrawLast;
extern "C" void *sStageAnimList;
extern "C" u8 lbl_8055EC40;
#pragma scheduling invalid_target
/* Submit each active GOB-list node's model for drawing (view-culled), then draw the model of every animation node whose type byte matches the global flag. */ extern "C" void drawModelNodes(void) {
    /* Iterates two global lists: for each active node in the first list triggers MRModel_SubmitInstanceAt when enabled, and for each node in the second list matching lbl_8055EC40's second byte calls drawAnimNodeModel. */
    void *gobNode;
    void *animNode;
    gobNode = staticGobListDrawLast;
    while (gobNode != 0) {
        if (*((u8 *)gobNode + 0x41) == 0 &&
            *((u8 *)gobNode + 0x40) != 0 &&
            canSubmitStaticModels() != 0) {
            MRModel_SubmitInstanceAt(*(s32 *)gobNode, *(void **)((u8 *)gobNode + 0x34) ? *(void **)((u8 *)gobNode + 0x34) : (u8 *)gobNode + 4, -1, -0xF);
        }
        gobNode = *(void **)((u8 *)gobNode + 0x44);
    }
    animNode = sStageAnimList;
    while (animNode != 0) {
        if (canSubmitStaticModels() != 0 &&
            *(u8 *)((u8 *)animNode + 0x58) == *((u8 *)&lbl_8055EC40 + 1)) {
            drawAnimNodeModel(*(s32 *)((u8 *)animNode + 0x30), animNode);
        }
        animNode = *(void **)((u8 *)animNode + 0x68);
    }
}

/* The model manager's batched-draw API (src/game/mrmodel.c) and the render
 * state, as this file's draw passes use them. */
#define GetRenderState      getSceneState  /* the game's render-state block */
#define RENDER_FLAG_MIRROR  2            /* its +0x10 bit 1: the view is mirrored, so front and back culling swap */
#define ModelSetCullMode    setCachedCullMode  /* GXSetCullMode for the next draws; returns the mode it replaced */
#define ModelBeginBatch     beginModelBatch  /* start a batched submit run */
#define ModelFlushBatch     submitModelBatch  /* submit the 9 sort groups and end the run */
#define ModelFinishBatch    mrModelFlushDisplayEntries  /* ModelFlushGroup(9): the last group, then reset */
#define ModelDraw           MRModel_SubmitInstanceAt  /* draw a model instance at a world matrix */
#define GOB_DRAW_LIST       gBatchedGobList /* head of the batched GOB list */
#define GOB_GROUP_MASK      (-0xF)       /* draw groups to keep: all but the first four */

/* One node of the batched object ("GOB") list chained through `next`, beside
 * the two StaticGob lists in staticGobList and staticGobListDrawLast.  Only the fields
 * the draw passes read are named; the rest is handled by the code that builds
 * and destroys the node (its destructor is destroyBatchedGob). */
struct BatchedGob {
    void *vtable;        // +0x00 the node's vtable, gBatchedGobVtable
    f32 world[12];       // +0x04 3x4 world matrix the model is drawn at
    u8 pad34[8];         // +0x34 what the node keeps after its matrix
    s32 gobId;           // +0x3C model instance drawn from `world`
    u8 pad40[4];         // +0x40 unused gap before the owned model
    s32 ownedModel;      // +0x44 model this node created and owns; -1 when it has none
    u8 pad48[0x50 - 0x48];
    u8 batchDraw;        // +0x50 set: drawn by the batched pass, clear: drawn on its own
    u8 pad51[3];
    BatchedGob *next;    // +0x54 next GOB in the list
};

/* Draws the batched GOB list (gBatchedGobList) in one run: picks the cull mode for
 * the view (front when the render state says it is mirrored, back otherwise),
 * opens a batched submit run in the model manager, draws every node whose batch
 * flag is set at its own world matrix, then flushes the sort groups and
 * restores the cull mode. */
/* Draws every batchDraw node of the batched GOB list (gBatchedGobList) as one model batch, front-culled when the view is mirrored, back otherwise. */ extern "C" void drawBatchedGobs(void) {
    u32 flags = *(u32 *)((u8 *)GetRenderState() + 0x10);
    GXCullMode cullMode = GX_CULL_BACK;
    if (flags & RENDER_FLAG_MIRROR) cullMode = GX_CULL_FRONT;
    GXCullMode prevCullMode = (GXCullMode)ModelSetCullMode(cullMode);
    ModelBeginBatch();
    BatchedGob *node = (BatchedGob *)GOB_DRAW_LIST;
    while (node != 0) {
        if (node->batchDraw != 0 && canSubmitStaticModels() != 0) {
            ModelDraw(node->gobId, node->world, -1, GOB_GROUP_MASK);
        }
        node = node->next;
    }
    ModelFlushBatch();
    ModelFinishBatch();
    ModelSetCullMode(prevCullMode);
}

#pragma scheduling on
/* submitStaticGobModels - walk the staticGobList node list and submit each active, non-batched GOB node's model for plain drawing (view-culled). */ extern "C" void submitStaticGobModels(void) {
    StaticGob *node = (StaticGob *)staticGobList;
    while (node != 0) {
        if (node->flag41 == 0 && node->flag40 != 0 && canSubmitStaticModels() != 0) {
            MRModel_SubmitInstanceAt(node->modelId, node->worldOverride != 0 ? node->worldOverride : node->world, -1, GOB_GROUP_MASK);
        }
        node = node->next;
    }
}
#pragma dont_inline reset

/* drawBatchedStaticGobs - draw the static GOB nodes flagged for the batched pass
   (flag41 and flag40 set) in one run: pick the cull mode from the render state
   (front when the view is mirrored, back otherwise), open a batched submit run,
   draw every such node at its world matrix (the +0x34 override when set, else
   the inline matrix at +4), then flush the sort groups and restore the cull mode. */
extern "C" void drawBatchedStaticGobs(void) {
    u32 flags = *(u32 *)((u8 *)GetRenderState() + 0x10);
    GXCullMode cullMode = GX_CULL_BACK;
    if (flags & RENDER_FLAG_MIRROR) cullMode = GX_CULL_FRONT;
    GXCullMode prevCullMode = (GXCullMode)ModelSetCullMode(cullMode);
    ModelBeginBatch();
    StaticGob *node = (StaticGob *)staticGobList;
    while (node != 0) {
        if (node->flag41 != 0 && node->flag40 != 0 && canSubmitStaticModels() != 0) {
            ModelDraw(node->modelId, node->worldOverride != 0 ? node->worldOverride : node->world, -1, GOB_GROUP_MASK);
        }
        node = node->next;
    }
    ModelFlushBatch();
    ModelFinishBatch();
    ModelSetCullMode((s32)prevCullMode);
}

extern "C" void *findOrCreateDynoObject(void *);
extern "C" void fn_801F973C(void *, void *, u32);
#pragma use_lmw_stmw off
extern "C" void fn_801FA7F4(void *arg0, const u32 *arg1, s32 arg2)
{
    volatile u32 *src = (volatile u32 *)arg1;
    s32 t11, t10, t9, t8, t7, t6, t5, t4, t3, t2, t1, t0;
    s32 zero = 0;
    f32 data[14];
    t0 = src[0];
    ((u32 *)data)[13] = zero;
    t2 = src[2];
    t1 = src[1];
    t3 = src[3];
    t4 = src[4];
    t5 = src[5];
    t6 = src[6];
    t7 = src[7];
    t8 = src[8];
    t9 = src[9];
    t10 = src[10];
    t11 = src[11];
    ((u32 *)data)[12] = zero;
    ((u32 *)data)[0] = t0;
    ((u32 *)data)[1] = t1;
    ((u32 *)data)[2] = t2;
    ((u32 *)data)[3] = t3;
    ((u32 *)data)[4] = t4;
    ((u32 *)data)[5] = t5;
    ((u32 *)data)[6] = t6;
    ((u32 *)data)[7] = t7;
    ((u32 *)data)[8] = t8;
    ((u32 *)data)[9] = t9;
    ((u32 *)data)[10] = t10;
    ((u32 *)data)[11] = t11;
    ((s32 *)data)[13] = arg2;
    {
        void *obj = findOrCreateDynoObject(arg0);
        f32 scale = *(f32 *)((u8 *)obj + 0x28);
        data[9] += data[3] * scale;
        data[10] += data[4] * scale;
        data[11] += data[5] * scale;
        ((u32 *)data)[12] = zero;
        fn_801F973C(obj, data, 2);
    }
}
extern "C" void *createStaticObjectInstance(void *owner, void *worldMatrix, s32 classId) {
    /* Register a soevent instance for a static scene object: take a fresh instance id,
     * build the 0x4C-byte node (inline world matrix, class id, instance id, owner object
     * and listener hook), push it onto the static-object list and hand back the node's
     * matrix payload. */
    struct StaticObjectNode {
        void *vt;                /* 0x00 soevent vtable */
        f32 matrix[12];          /* 0x04 inline world matrix, the returned payload */
        s32 classId;             /* 0x34 soevent class to run */
        s32 instanceId;          /* 0x38 reported when the state changes */
        void *owner;             /* 0x3C object the instance belongs to */
        u8 active;               /* 0x40 */
        u8 pad41[3];
        void *next;              /* 0x44 next node in the static-object list */
        s32 extra;               /* 0x48 second listener hook */
    };
    s32 id = nextStaticObjectId++;
    void **list;
    void *context;
    StaticObjectNode *node;

    context = registerValueFileStaticObject();
    list = staticObjectListHead;
    node = (StaticObjectNode *)operatorNew(0x4C, lbl_8033B5B8);
    if (node != 0) node = (StaticObjectNode *)initSoeventNode(node, id, classId, (s32)owner, (s32)worldMatrix, context);
    node->next = *list;
    *list = node;
    return node->matrix;
}
#pragma pop
extern void **staticObjectListHead;
extern s32 nextStaticObjectId;
extern u8 lbl_8055EC3C;
extern void *staticGobList;
extern u8 lbl_8033B5B8[];
void buildStaticGobTable(void);
void serializeStaticObjects(void *);
void setSecondaryCollisionGroupThunk(void);
void *registerValueFileStaticObject(void);
void *operatorNew(u32, void *);
void *initSoeventNode(void *, s32, s32, s32, s32, void *);
void *getSceneState(void);
s32 setCachedCullMode(s32);
void beginModelBatch(void);
void submitModelBatch(void);
void mrModelFlushDisplayEntries(void);
/* Startup finalizer: build the sorted GOB table, serialize the static-object list, run the setup hook, clear the active flag. */ extern "C" void finalizeStaticObjectSystem(void) {
#define finishStaticObjectSetup setSecondaryCollisionGroupThunk
#define staticObjectList staticObjectListHead
#define staticObjectsActiveFlag lbl_8055EC3C
    /* Startup finalizer for the StaticGOB/StaticObject subsystem: build the sorted GOB table, serialize the static-object list, run the setup hook, and clear the active flag. */
    buildStaticGobTable();
    serializeStaticObjects(staticObjectList);
    finishStaticObjectSetup();
    staticObjectsActiveFlag = 0;
#undef staticObjectsActiveFlag
#undef staticObjectList
#undef finishStaticObjectSetup
}

extern "C" void *loadSolbResource(void *);
extern "C" void queueGroundInfluenceBool(void *, s32, f32, f32);
extern "C" void noopTrackSolBuiltHook(void);
extern "C" u8 sTrackSolPath[];
/* Apply the stage's track.sol resource: link each solid entry to the static object with
 * the matching id, release the resource, run the terrain hook, then initialize unbound
 * nodes in the two static-object lists. */
/* Applies the stage's "track.sol" resource: links each solid entry to the static object with the matching id, releases the resource, runs the terrain hook, then initializes unbound nodes in the two static-object lists. */ extern "C" void applyTrackSol(void) {
    void *solData = loadSolbResource(sTrackSolPath);
    s32 objIndex, entryIndex;
    if (solData != 0) {
        for (objIndex = 0; objIndex < staticGobCount; objIndex++) {
            s32 entryCount = *(s32 *)solData;
            void *staticObj = staticGobIdTable[objIndex];
            for (entryIndex = 0; entryIndex < entryCount; entryIndex++) {
                void *solEntry = *(void **)((u8 *)*(void **)((u8 *)solData + 4) + entryIndex * 4);
                if (*(s32 *)((u8 *)solEntry + 0x38) == *(s32 *)((u8 *)staticObj + 0x3C)) {
                    *(void **)((u8 *)staticObj + 0x34) = (u8 *)solEntry + 4;
                    break;
                }
            }
        }
        ((void (*)(void *))(*(void **)((u8 *)solData + 0x14)))(solData);
    }
    noopTrackSolBuiltHook();
    for (void *node = staticGobList; node != 0; node = *(void **)((u8 *)node + 0x44)) {
        if (*(s32 *)((u8 *)node + 0x34) == 0)
            queueGroundInfluenceBool((u8 *)node + 0x2C, 0, *(f32 *)((u8 *)node + 0x28), *(f32 *)((u8 *)node + 0x30));
    }
    for (void *node = staticGobListDrawLast; node != 0; node = *(void **)((u8 *)node + 0x44)) {
        if (*(s32 *)((u8 *)node + 0x34) == 0)
            queueGroundInfluenceBool((u8 *)node + 0x2C, 0, *(f32 *)((u8 *)node + 0x28), *(f32 *)((u8 *)node + 0x30));
    }
}

/* Resolve a config "type" string to one of 24 shape kinds, store its index, then fill that kind's parameters into dest. */ extern "C" void FAAReadShapeParams(char *dest, void *mgr) {
    /* Resolve the config "type" string to one of 24 shape/primitive kinds, store
       its index at dest+0x50, then fill dest+0x58.. with that kind's parameters:
       radii/scales, a vector, or a model filename built from "mode" plus a
       ".pln"/".msh" suffix. */
    const char *keyBase = lbl_8033AF80;
    u32 typeIndex;
    char *typeName;
    char **entry;
    FAANames2 typeNames = *(FAANames2 *)sShapeTypeNames;
    typeName = (char *)((FAAMgr *)mgr)->get((const char *)sKeyType);
    entry = (char **)typeNames.w;
    typeIndex = 0;
    while (stricmp(*entry, typeName) != 0) {
        typeIndex++;
        entry++;
        if (typeIndex == 0x18) {
            Abend_Panic(keyBase + 0x190, typeName);
        }
    }
    *(s32 *)((u8 *)dest + 0x50) = typeIndex;
    switch (typeIndex) {
    case 0:
    case 14:
    case 17:
    case 19:
        *(f32 *)((u8 *)dest + 0x58) = ((FAAMgr *)mgr)->getF(sKeyRad);
        break;
    case 1:
    case 2:
    case 3:
    case 6:
    case 15:
        *(f32 *)((u8 *)dest + 0x58) = ((FAAMgr *)mgr)->getF(sKeyDx);
        *(f32 *)((u8 *)dest + 0x5C) = ((FAAMgr *)mgr)->getF(sKeyDy);
        *(f32 *)((u8 *)dest + 0x60) = ((FAAMgr *)mgr)->getF(sKeyDz);
        break;
    case 4:
        *(f32 *)((u8 *)dest + 0x58) = ((FAAMgr *)mgr)->getF(keyBase + 0x1A8);
        *(f32 *)((u8 *)dest + 0x5C) = ((FAAMgr *)mgr)->getF(sKeyTopRad);
        *(f32 *)((u8 *)dest + 0x60) = ((FAAMgr *)mgr)->getF(sKeyHit);
        break;
    case 8:
        *(f32 *)((u8 *)dest + 0x58) = ((FAAMgr *)mgr)->getF(sKeyHit);
        *(f32 *)((u8 *)dest + 0x5C) = ((FAAMgr *)mgr)->getF(sKeyWid);
        *(f32 *)((u8 *)dest + 0x60) = ((FAAMgr *)mgr)->getF(sKeyLen);
        break;
    case 5:
    case 7:
        *(f32 *)((u8 *)dest + 0x58) = ((FAAMgr *)mgr)->getF(sKeyRad);
        *(f32 *)((u8 *)dest + 0x5C) = ((FAAMgr *)mgr)->getF(sKeyHit);
        break;
    case 9:
        *(f32 *)((u8 *)dest + 0x58) = ((FAAMgr *)mgr)->getF(keyBase + 0x1B4);
        *(f32 *)((u8 *)dest + 0x5C) = ((FAAMgr *)mgr)->getF(keyBase + 0x1C0);
        break;
    case 10:
    {
        const char *src = ((FAAMgr *)mgr)->getD(keyBase + 0x1CC, sEmptyDefault);
        s32 room = 0x10;
        char *dst = dest + 0x58;
        u8 ch;
        goto body1;
        for (;;) {
            if (--room <= 0) { dst[-1] = 0; break; }
        body1:
            ch = *src++;
            *dst++ = ch;
            if ((s8)ch == 0) break;
        }
        if (*(s8 *)(dest + 0x58) != 0) {
            return;
        }
        src = ((FAAMgr *)mgr)->getD(sKeyModel, sEmptyDefault);
        room = 0x10;
        dst = dest + 0x58;
        goto body2;
        for (;;) {
            if (--room <= 0) { dst[-1] = 0; break; }
        body2:
            ch = *src++;
            *dst++ = ch;
            if ((s8)ch == 0) break;
        }
        {
            char *dot = gameStrrchr(dest + 0x58, 0x2E);
            if (dot == 0) {
                return;
            }
            *dot = 0;
        }
        dst = dest + 0x58;
        room = 0x10;
        src = sPlnExt;
        while (dst[0] != 0) {
            room--;
            dst++;
        }
        if (room <= 0) {
            break;
        }
        goto body3;
        for (;;) {
            if (--room <= 0) { dst[-1] = 0; break; }
        body3:
            ch = *src++;
            *dst++ = ch;
            if ((s8)ch == 0) break;
        }
        break;
    }
    case 20:
    {
        const char *src = ((FAAMgr *)mgr)->getD(keyBase + 0x1CC, sEmptyDefault);
        s32 room = 0x10;
        char *dst = dest + 0x58;
        u8 ch;
        goto body4;
        for (;;) {
            if (--room <= 0) { dst[-1] = 0; break; }
        body4:
            ch = *src++;
            *dst++ = ch;
            if ((s8)ch == 0) break;
        }
        if (*(s8 *)(dest + 0x58) != 0) {
            return;
        }
        src = ((FAAMgr *)mgr)->getD(sKeyModel, sEmptyDefault);
        room = 0x10;
        dst = dest + 0x58;
        goto body5;
        for (;;) {
            if (--room <= 0) { dst[-1] = 0; break; }
        body5:
            ch = *src++;
            *dst++ = ch;
            if ((s8)ch == 0) break;
        }
        {
            char *dot = gameStrrchr(dest + 0x58, 0x2E);
            if (dot == 0) {
                return;
            }
            *dot = 0;
        }
        dst = dest + 0x58;
        room = 0x10;
        src = sMshExt;
        while (dst[0] != 0) {
            room--;
            dst++;
        }
        if (room <= 0) {
            break;
        }
        goto body6;
        for (;;) {
            if (--room <= 0) { dst[-1] = 0; break; }
        body6:
            ch = *src++;
            *dst++ = ch;
            if ((s8)ch == 0) break;
        }
        break;
    }
    case 11:
    {
        void *modeName = ((FAAMgr *)mgr)->get(sKeyModel);
        void *model = (void *)MRModel_LoadModel(modeName);
        memcpy(dest + 0x58, (u8 *)model + 0x2C, 0x1C);
        *(f32 *)(dest + 0x70) = ((FAAMgr *)mgr)->getFD(keyBase + 0x1D8, gZero);
        ((void (*)(void *))MRModel_ReleaseResource)(model);
        break;
    }
    case 12:
        *(f32 *)(dest + 0x58) = ((FAAMgr *)mgr)->getF(sKeyRad);
        *(f32 *)(dest + 0x5C) = ((FAAMgr *)mgr)->getF(sKeyHit);
        break;
    case 13:
    case 18:
    case 22:
        *(f32 *)(dest + 0x58) = ((FAAMgr *)mgr)->getF(sKeyRad);
        *(f32 *)(dest + 0x5C) = ((FAAMgr *)mgr)->getF(sKeyLen);
        *(f32 *)(dest + 0x60) = gGravity * ((FAAMgr *)mgr)->getFD(keyBase + 0x1EC, gZero);
        break;
    case 16:
    {
        *(f32 *)(dest + 0x58) = ((FAAMgr *)mgr)->getF(sKeyDx);
        *(f32 *)(dest + 0x5C) = ((FAAMgr *)mgr)->getF(sKeyDy);
        *(f32 *)(dest + 0x60) = ((FAAMgr *)mgr)->getF(sKeyDz);
        const FAAVec &vec = ((FAAMgr *)mgr)->getV(keyBase + 0x204);
        *(f32 *)(dest + 0x64) = vec.x;
        *(f32 *)(dest + 0x68) = vec.y;
        *(f32 *)(dest + 0x6C) = vec.z;
        break;
    }
    case 21:
    {
        const char *src = (const char *)((FAAMgr *)mgr)->get(sKeyModel);
        s32 room = 0x10;
        char *dst = dest + 0x6C;
        u8 ch;
        goto body7;
        for (;;) {
            if (--room <= 0) { dst[-1] = 0; break; }
        body7:
            ch = *src++;
            *dst++ = ch;
            if ((s8)ch == 0) break;
        }
        *(f32 *)(dest + 0x58) = ((FAAMgr *)mgr)->getF(sKeyRad);
        *(f32 *)(dest + 0x5C) = ((FAAMgr *)mgr)->getFD(sKeyYRad, *(f32 *)(dest + 0x58));
        const FAAVec &vec = ((FAAMgr *)mgr)->getV(sKeyOffset);
        *(f32 *)(dest + 0x60) = vec.x;
        *(f32 *)(dest + 0x64) = vec.y;
        *(f32 *)(dest + 0x68) = vec.z;
        break;
    }
    default:
        return;
    }
}

/* Reserve `size` bytes in the scratch arena: bump the remaining-space counter down and return its new offset. */ extern "C" s32 scratchArenaAlloc(s32 size) {
#define sArenaRemaining gScratchArenaRemaining
    /* Allocate size bytes from the scratch arena: decrement the remaining-space
       counter and return its new value. */
    return sArenaRemaining -= size;
#undef sArenaRemaining
}

/* Deleting-destructor helper: free the object through the ring free helper (allocation source 3) when deleteFlag is set, then return it. */ extern "C" s32 freeObjectIfDeletingAndReturn(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Deleting-destructor helper: free the object through the ring free helper (allocation source 3) when deleteFlag is set, then return it. */ extern "C" s32 freeObjectViaRingWhenDeleting(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

extern "C" f32 queryGroundHeight(f32 x, f32 z);
extern "C" void buildFloatFrame(void *, void *, void *);
extern "C" void reflectPlacementOnLoad(void *obj, void *placement, void *source) {
    /* Build the object's float frame from the source node, then, when the obstacle's
       "reflect_on_load" option (OBS_OPT_REFLECT_LOAD) is set, re-seat the placement:
       slide it down along the placement's 0x0C axis by the drop height, snap Y to the
       ground below the new X/Z, then slide back up along the same axis by the height. */
    buildFloatFrame(obj, placement, source);
    if (*(u32 *)((u8 *)obj + 0x190) & OBS_OPT_REFLECT_LOAD) {
        f32 drop = -*(f32 *)((u8 *)obj + 0x28);
        f32 x = *(f32 *)((u8 *)placement + 0x24) + *(f32 *)((u8 *)placement + 0x0C) * drop;
        f32 y = *(f32 *)((u8 *)placement + 0x28) + *(f32 *)((u8 *)placement + 0x10) * drop;
        f32 z = *(f32 *)((u8 *)placement + 0x2C) + *(f32 *)((u8 *)placement + 0x14) * drop;
        *(f32 *)((u8 *)placement + 0x24) = x;
        *(f32 *)((u8 *)placement + 0x28) = y;
        *(f32 *)((u8 *)placement + 0x2C) = z;
        *(f32 *)((u8 *)placement + 0x28) = queryGroundHeight(x, z);
        drop = *(f32 *)((u8 *)obj + 0x28);
        *(f32 *)((u8 *)placement + 0x24) += *(f32 *)((u8 *)placement + 0x0C) * drop;
        *(f32 *)((u8 *)placement + 0x28) += *(f32 *)((u8 *)placement + 0x10) * drop;
        *(f32 *)((u8 *)placement + 0x2C) += *(f32 *)((u8 *)placement + 0x14) * drop;
    }
}

#pragma use_lmw_stmw off
extern "C" void drawObstacleInstance(void *__restrict model, void *matrix) {
    /* Pick model draw flags: when the obstacle's facing-test option (OBS_OPT_FACING_TEST)
       is set, compare the object's position against its facing direction relative to the
       camera to mark it behind (0x10) or in front (0x20), then submit the draw with those
       flags; otherwise submit with no facing flags (-0xF). */
    s32 isBehind;
    s32 drawFlags;
    f32 camZ;
    f32 camY;
    f32 camX;
    f32 posZ;
    f32 posY;
    f32 posX;
    f32 delta[3];
    void *cameraMatrix;

    if (*(u32 *)((u8 *)model + 0x190) & OBS_OPT_FACING_TEST) {
        cameraMatrix = DrawList_getCurrentMatrix();
        posX = *(f32 *)((u8 *)matrix + 0x24);
        posY = *(f32 *)((u8 *)matrix + 0x28);
        camX = *(f32 *)((u8 *)cameraMatrix + 0x24);
        posZ = *(f32 *)((u8 *)matrix + 0x2C);
        delta[0] = posX - camX;
        camY = *(f32 *)((u8 *)cameraMatrix + 0x28);
        delta[1] = posY - camY;
        camZ = *(f32 *)((u8 *)cameraMatrix + 0x2C);
        delta[2] = posZ - camZ;
        isBehind = PSVECDotProduct(delta, (const f32 *)((u8 *)matrix + 0x18)) < gZero;
        drawFlags = (isBehind ? 0x10 : 0x20) | 1;
    } else {
        drawFlags = -0xF;
    }
    MRModel_SubmitInstanceAt(*(s32 *)((u8 *)model + 0x74), matrix, -1, drawFlags);
}
#pragma use_lmw_stmw reset
/* Forwards a stage-object notification to the no-op sink ignoreNotifySink. */ extern "C" void forwardStageObjectNotification(void *sender, s32 code, void *target) {
    // Forward a notification to the no-op handler: pull a field from each object and append the sender.
    ignoreNotifySink(code, *(s32 *)((u8 *)target + 0x34), *(s32 *)((u8 *)sender + 0x19C), sender);
}

#pragma push
#pragma processor 750
extern "C" void fn_801FB420(const void *arg0, const void *arg1) {
    typedef void *(*FnPtr)(void *);
    typedef void (*RingFireFn)(void *, f32);
    struct ShadowPt {
        f32 x, y, z;
        u32 bit;
    };
    class ParVObj {
    public:
        virtual void v8();
        virtual int vC(const char *);
        virtual void v10();
        virtual void v14();
        virtual void v18();
        virtual void v1C();
        virtual s32 v20(const char *, s32);
    };
    class ShapeVObj {
    public:
        virtual void v8(); virtual void vC();
        virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
        virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
        virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
        virtual void v40(void *);
    };
    struct SelfObj {
        u8 pad00[0x61];
        char modelPath[0x17];
        void *shadowModel;     // +0x78
        f32 shadowFade;        // +0x7C
        f32 shadowCull;        // +0x80
        ShadowPt pts[8];       // +0x84
        s32 numPts;            // +0x104
        u8 pad108[4];          // +0x108
        u8 shapeCfg[0x18];     // +0x10C
        u32 worldMtx[12];      // +0x124
        void *shapeParam;      // +0x154
        u8 pad158[4];          // +0x158
        s32 shapeType;         // +0x15C
        u32 extraFlags;        // +0x160
        f32 ringFireScale;     // +0x164
        u8 pad168[0x20];       // +0x168
        s32 field188;          // +0x188
        void *o34Copy;         // +0x18C
        u32 flags;             // +0x190
        void *fabricParam;     // +0x194
        s32 staticObjParam;    // +0x198
    };
    struct ParObj {
        u32 mtx[12];           // +0x00
        u32 flags30;           // +0x30
        ParVObj *vobj;         // +0x34
    };

    SelfObj *self = (SelfObj *)arg0;
    ParObj *par = (ParObj *)arg1;
    char *base = lbl_8033AF80;
    s32 id = -1;
    self->field188 = id;
    if ((self->flags & 4) != 0) {
        s32 isStatic;
        ParVObj *o34 = par->vobj;
        if (o34 != 0 && o34->vC(lbl_8055B398) != 0) {
            isStatic = 0;
        } else {
            s32 t = self->shapeType - 6;
            isStatic = 0;
            if ((u32)t <= 0x10 && (((1u << t) & 0x12319u) != 0)) {
                isStatic = 1;
            }
        }
        if (isStatic != 0) {
            s32 cnt = nextStaticObjectId++;
            void *staticObj = 0;
            ShapeVObj *shape;
            switch (self->shapeType) {
            case 6:
            case 15:
                shape = (ShapeVObj *)createBoxShape(self->shapeCfg);
                break;
            case 14:
            case 19:
                shape = (ShapeVObj *)((FnPtr)fn_801FC048)(self->shapeCfg);
                break;
            case 10:
                shape = (ShapeVObj *)((FnPtr)spawnPolyvolEffect)(self->shapeCfg);
                break;
            case 9:
                shape = (ShapeVObj *)((FnPtr)createRingShape)(self->shapeCfg);
                break;
            case 22:
                shape = (ShapeVObj *)((FnPtr)createTubeShape)(self->shapeCfg);
                break;
            default:
                Abend_Panic(base + 0x510);
                shape = 0;
                break;
            }
            if (shape != 0) {
                shape->v40(self->shapeParam);
                staticObj = createStaticObject((void **)staticObjectListHead, cnt, self->staticObjParam, (s32)shape, (s32)par, par->vobj);
            }
            u8 *obj = (u8 *)operatorNew(0x48, (void *)(base + 0x540));
            if (obj != 0) {
                u32 f = self->flags;
                void *fp;
                if ((f & 0x20) != 0) {
                    fp = (void *)getFacingDrawMaskXAxis;
                } else {
                    fp = (void *)getDefaultFacingDrawMask;
                    if ((f & 1) != 0) fp = (void *)getFacingDrawMask;
                }
                *(void **)obj = mrModelCreateFromPath(self->modelPath, 0, 0);
                for (s32 k = 0; k < 12; k++) ((u32 *)(obj + 4))[k] = par->mtx[k];
                obj[0x41] = (u8)((f >> 9) & 1);
                *(void **)(obj + 0x34) = staticObj;
                *(void **)(obj + 0x38) = fp;
                *(s32 *)(obj + 0x3c) = cnt;
                if (self->shadowModel != 0) {
                    void *vec = DrawList_getGlobalDrawDirection();
                    u32 mask = 0xFFFFFFFFu;
                    f32 *m = (f32 *)(obj + 4);
                    for (s32 i = 0; i < self->numPts; i++) {
                        f32 tmp[3];
                        f32 *dst = tmp;
                        f32 *src = &self->pts[i].x;
                        if (dst == src) {
                            f32 x = self->pts[i].x;
                            f32 y = self->pts[i].y;
                            f32 z = self->pts[i].z;
                            f32 rx = z * m[6] + (x * m[0] + y * m[3]);
                            f32 ry = z * m[7] + (x * m[1] + y * m[4]);
                            f32 rz = z * m[8] + (x * m[2] + y * m[5]);
                            dst[0] = rx;
                            dst[1] = ry;
                            dst[2] = rz;
                        } else {
                            dst[0] = self->pts[i].z * m[6] + (self->pts[i].x * m[0] + self->pts[i].y * m[3]);
                            dst[1] = self->pts[i].z * m[7] + (self->pts[i].x * m[1] + self->pts[i].y * m[4]);
                            dst[2] = self->pts[i].z * m[8] + (self->pts[i].x * m[2] + self->pts[i].y * m[5]);
                        }
                        if (PSVECDotProduct((const f32 *)vec, tmp) < gZero) {
                            mask &= ~(1u << self->pts[i].bit);
                        }
                    }
                    addStaticShadowRecord(self->shadowModel, (void *)(obj + 4), mask, self->shadowFade, self->shadowCull);
                }
            }
            if ((self->flags & 0x80) != 0) {
                prependNodeToList(&staticGobListDrawLast, obj);
            } else {
                prependNodeToList(&staticGobList, obj);
            }
            if ((self->flags & 2) != 0) {
                ((RingFireFn)addGlobalRingFire)(par, self->ringFireScale);
            }
            if ((self->flags & 0x40) != 0) {
                addManualFabricEntry(self->fabricParam, par);
            }
        } else {
            u32 v30 = par->flags30;
            u32 m0 = par->mtx[0], m1 = par->mtx[1], m2 = par->mtx[2], m3 = par->mtx[3];
            u32 m4 = par->mtx[4], m5 = par->mtx[5], m6 = par->mtx[6], m7 = par->mtx[7];
            u32 m8 = par->mtx[8], m9 = par->mtx[9], m10 = par->mtx[10], m11 = par->mtx[11];
            void *v = par->vobj;
            self->worldMtx[0] = m0; self->worldMtx[1] = m1; self->worldMtx[2] = m2; self->worldMtx[3] = m3;
            self->worldMtx[4] = m4; self->worldMtx[5] = m5; self->worldMtx[6] = m6; self->worldMtx[7] = m7;
            self->worldMtx[8] = m8; self->worldMtx[9] = m9; self->worldMtx[10] = m10; self->worldMtx[11] = m11;
            self->o34Copy = v;
            if ((v30 & 1) != 0) {
                self->extraFlags = v30;
            }
            u32 batchFlag = (self->flags >> 9) & 1;
            u8 *obj = (u8 *)operatorNew(0x58, (void *)(base + 0x54c));
            if (obj != 0) {
                u32 f = self->flags;
                void *fp;
                if ((f & 0x20) != 0) {
                    fp = (void *)getFacingDrawMaskXAxis;
                } else {
                    fp = (void *)getDefaultFacingDrawMask;
                    if ((f & 1) != 0) fp = (void *)getFacingDrawMask;
                }
                seqHeapInit(obj, self->shapeCfg, self->modelPath);
                *(void **)obj = gBatchedGobVtable;
                *(s32 *)(obj + 0x44) = -1;
                *(f32 *)(obj + 0x48) = gZero;
                *(f32 *)(obj + 0x4c) = gZero;
                *(void **)(obj + 0x40) = fp;
                s32 hasShadow;
                if (self->shadowModel != 0) {
                    *(void **)(obj + 0x44) = mrModelCreateFromPath(self->shadowModel, 0, 0);
                    *(f32 *)(obj + 0x48) = self->shadowFade;
                    *(f32 *)(obj + 0x4c) = self->shadowCull;
                    hasShadow = 1;
                } else {
                    hasShadow = 0;
                }
                if (hasShadow != 0) {
                    registerShadowListener(obj);
                }
                obj[0x50] = (u8)batchFlag;
                if (batchFlag != 0) {
                    *(void **)(obj + 0x54) = (void *)gBatchedGobList;
                    gBatchedGobList = (s32)obj;
                } else {
                    *(s32 *)(obj + 0x54) = 0;
                }
            }
            registerWorldObject(obj);
        }
    } else {
        ParVObj *o34 = par->vobj;
        if (o34 != 0) {
            id = o34->v20(lbl_8055B3A0, -1);
        }
        u8 *obj = (u8 *)operatorNew(0x48, (void *)(base + 0x540));
        if (obj != 0) {
            u32 f = self->flags;
            void *fp;
            if ((f & 0x20) != 0) {
                fp = (void *)getFacingDrawMaskXAxis;
            } else {
                fp = (void *)getDefaultFacingDrawMask;
                if ((f & 1) != 0) fp = (void *)getFacingDrawMask;
            }
            *(void **)obj = mrModelCreateFromPath(self->modelPath, 0, 0);
            for (s32 k = 0; k < 12; k++) ((u32 *)(obj + 4))[k] = par->mtx[k];
            obj[0x41] = (u8)((f >> 9) & 1);
            *(s32 *)(obj + 0x34) = 0;
            *(void **)(obj + 0x38) = fp;
            *(s32 *)(obj + 0x3c) = id;
            if (self->shadowModel != 0) {
                void *vec = DrawList_getGlobalDrawDirection();
                u32 mask = 0xFFFFFFFFu;
                f32 *m = (f32 *)(obj + 4);
                for (s32 i = 0; i < self->numPts; i++) {
                    f32 tmp[3];
                    f32 *dst = tmp;
                    f32 *src = &self->pts[i].x;
                    if (dst == src) {
                        f32 x = self->pts[i].x;
                        f32 y = self->pts[i].y;
                        f32 z = self->pts[i].z;
                        f32 rx = z * m[6] + (x * m[0] + y * m[3]);
                        f32 ry = z * m[7] + (x * m[1] + y * m[4]);
                        f32 rz = z * m[8] + (x * m[2] + y * m[5]);
                        dst[0] = rx;
                        dst[1] = ry;
                        dst[2] = rz;
                    } else {
                        dst[0] = self->pts[i].z * m[6] + (self->pts[i].x * m[0] + self->pts[i].y * m[3]);
                        dst[1] = self->pts[i].z * m[7] + (self->pts[i].x * m[1] + self->pts[i].y * m[4]);
                        dst[2] = self->pts[i].z * m[8] + (self->pts[i].x * m[2] + self->pts[i].y * m[5]);
                    }
                    if (PSVECDotProduct((const f32 *)vec, tmp) < gZero) {
                        mask &= ~(1u << self->pts[i].bit);
                    }
                }
                addStaticShadowRecord(self->shadowModel, (void *)(obj + 4), mask, self->shadowFade, self->shadowCull);
            }
        }
        if ((self->flags & 0x80) != 0) {
            prependNodeToList(&staticGobListDrawLast, obj);
        } else {
            prependNodeToList(&staticGobList, obj);
        }
        if ((self->flags & 2) != 0) {
            ((RingFireFn)addGlobalRingFire)(par, self->ringFireScale);
        }
        if ((self->flags & 0x40) != 0) {
            addManualFabricEntry(self->fabricParam, par);
        }
    }
}
#pragma pop
/* Prepend node to the linked list: store the old head at offset 0x44 of node, then make node the head. */ extern "C" void prependNodeToList(void **headPtr, void *node) {
    /* Prepend node to the linked list: store the old head at offset 0x44 of node, then make node the head. */
    *(void **)((u8 *)node + 0x44) = *headPtr;
    *headPtr = node;
}

/* Default node callback installed at +0x38: returns the constant mask -0xF when no dynamic visibility callback is selected. */
/* Default facing-test callback installed at +0x38 of a static draw object when no directional mask is selected; returns the constant mask -0xF (all groups but 0-3). */ extern "C" s32 getDefaultFacingDrawMask(void) {
    return -0xF;
}

extern "C" s32 getFacingDrawMask(void *matrix) {
    /* Facing-test callback installed at +0x38 of a static draw object: compare the
       placement's direction (+0x18) with its position (+0x24) relative to the
       camera and return the model draw-group mask for behind (1 | 0x10) or in
       front (1 | 0x20). */
    s32 isBehind;
    s32 drawFlags;
    f32 camZ;
    f32 camY;
    f32 camX;
    f32 posZ;
    f32 posY;
    f32 posX;
    f32 delta[3];
    void *cameraMatrix;

    cameraMatrix = DrawList_getCurrentMatrix();
    posX = *(f32 *)((u8 *)matrix + 0x24);
    posY = *(f32 *)((u8 *)matrix + 0x28);
    camX = *(f32 *)((u8 *)cameraMatrix + 0x24);
    posZ = *(f32 *)((u8 *)matrix + 0x2C);
    delta[0] = posX - camX;
    camY = *(f32 *)((u8 *)cameraMatrix + 0x28);
    delta[1] = posY - camY;
    camZ = *(f32 *)((u8 *)cameraMatrix + 0x2C);
    delta[2] = posZ - camZ;
    isBehind = PSVECDotProduct(delta, (const f32 *)((u8 *)matrix + 0x18)) < gZero;
    drawFlags = 0x20;
    if (isBehind) drawFlags = 0x10;
    return drawFlags | 1;
}

/* Facing-test callback: dot the camera-to-object offset with the frame's first rotation row (X axis) and return the draw-group mask (1 | 0x10 behind, 1 | 0x20 in front). */ extern "C" s32 getFacingDrawMaskXAxis(void *matrix) {
    /* Check whether object faces the camera (dot of its vector vs camera-to-object < 0) and return flags. */
    s32 isBehind;
    s32 drawFlags;
    f32 camZ;
    f32 camY;
    f32 camX;
    f32 posZ;
    f32 posY;
    f32 posX;
    f32 delta[3];
    void *cameraMatrix;

    cameraMatrix = DrawList_getCurrentMatrix();
    posX = *(f32 *)((u8 *)matrix + 0x24);
    posY = *(f32 *)((u8 *)matrix + 0x28);
    camX = *(f32 *)((u8 *)cameraMatrix + 0x24);
    posZ = *(f32 *)((u8 *)matrix + 0x2C);
    delta[0] = posX - camX;
    camY = *(f32 *)((u8 *)cameraMatrix + 0x28);
    delta[1] = posY - camY;
    camZ = *(f32 *)((u8 *)cameraMatrix + 0x2C);
    delta[2] = posZ - camZ;
    isBehind = PSVECDotProduct(delta, (const f32 *)matrix) < gZero;
    drawFlags = 0x20;
    if (isBehind) drawFlags = 0x10;
    return drawFlags | 1;
}

#pragma push
#pragma use_lmw_stmw off
/* Allocates and initializes a 0x4C-byte StaticObject, prepends it to the static-object list, and returns a pointer to its payload at +4. */ extern "C" void *createStaticObject(void **listHead, s32 objectId, s32 spareValue, s32 resource, s32 params, void *owner) {
    /* Allocate and initialize an object, prepend it to a linked list, and return a pointer to its payload (+4). */
    void *object = operatorNew(0x4C, lbl_8033B5B8);
    if (object != 0) {
        object = initSoeventNode(object, objectId, spareValue, resource, params, owner);
    }
    *(void **)((u8 *)object + 0x44) = *listHead;
    *listHead = object;
    return (u8 *)object + 4;
}
/* Layout of the 0x2C-byte collision volumes allocated by the *vol spawners in this
   file. The base-class fields at +0x04..+0x0C are cleared first, the derived vtable
   is installed last, and the four-character tag at +0x18 selects the derived type
   ('TUBE', 'RING'). */
struct VolumeShape {
    void **vtable;   /* 0x00: vtable (base-class vtable during construction, derived after) */
    s32 field04;     /* 0x04 */
    s32 field08;     /* 0x08 */
    s32 matrix;      /* 0x0C: matrix handle, attached after construction */
    f32 radius;      /* 0x10: base collision radius, 50000.0f for the volume primitives */
    f32 factor;      /* 0x14: radius factor applied to the curve parameters */
    u32 tag;         /* 0x18: four-character shape tag */
    s32 field1C;     /* 0x1C */
    s32 segments;    /* 0x20: tessellation count (100) */
    f32 curveA;      /* 0x24: first curve parameter */
    f32 curveB;      /* 0x28: second curve parameter, used as the length scale of the volume */
};
#pragma push
#pragma processor 750
/* Allocates a 0x2C-byte volume tagged "TUBE" (radius 50000, factor 1, 100 segments),
 * installs the tube vtable, and stores the spawn's +0x58/+0x5C floats as its curve
 * parameters. */
extern "C" void createTubeShape(void *__restrict spawn) {
    /* The static-object spawner passes the placed object's record; only its volume
       size floats at +0x58/+0x5C are used for a tube (the box also takes +0x60). */
    struct SpawnVolume { u8 pad[0x58]; f32 sizeX; f32 sizeY; };
    SpawnVolume *__restrict node = (SpawnVolume *)spawn;
    VolumeShape *__restrict shape = (VolumeShape *)operatorNew(0x2C, sTubevolShapeName);
    if (shape != 0) {
        f32 curveA = node->sizeX;
        f32 curveB = node->sizeY;
        shape->vtable = (void **)sBaseShapeVtable;
        shape->matrix = 0;
        shape->field04 = 0;
        shape->field08 = 0;
        shape->tag = 0x54554245; /* "TUBE" */
        shape->radius = 50000.0f;
        shape->factor = 1.0f;
        shape->segments = 100;
        shape->field1C = 0;
        shape->curveA = curveA;
        shape->curveB = curveB;
        shape->vtable = (void **)sTubeShapeVtable;
    }
}
#pragma pop
extern "C" void createRingShape(void *__restrict spawn) {
    /* Allocate a 0x2C-byte shape tagged "RING" (radius 50000, factor 1, 100 segments),
     * install the ring vtable, and store the spawn's +0x58/+0x5C floats as its center. */
    void *__restrict obj = operatorNew(0x2C, sRingvolShapeName);
    if (obj != 0) {
        f32 x = *(f32 *)((char *)spawn + 0x58);
        f32 y = *(f32 *)((char *)spawn + 0x5C);
        *(void **)obj = sBaseShapeVtable;
        *(s32 *)((char *)obj + 0xC) = 0;
        *(s32 *)((char *)obj + 4) = 0;
        *(s32 *)((char *)obj + 8) = 0;
        *(s32 *)((char *)obj + 0x18) = 0x52494E47; /* "RING" */
        *(f32 *)((char *)obj + 0x10) = 50000.0f;
        *(f32 *)((char *)obj + 0x14) = 1.0f;
        *(s32 *)((char *)obj + 0x20) = 100;
        *(s32 *)((char *)obj + 0x1C) = 0;
        *(void **)obj = sRingShapeVtable;
        *(f32 *)((char *)obj + 0x24) = x;
        *(f32 *)((char *)obj + 0x28) = y;
    }
}
#pragma push
#pragma processor 750
/* Spawn a "polyvol" special effect: allocate a 0xE0-byte object tagged "ewcv:polyvol"
 * and construct its POLY records from the tag list at spawn+0x58, passing 50000.0f
 * and the effect's +0x4C float to the constructor. */
/* Allocate the 0xE0-byte "ewcv:polyvol" effect for the given spawn point and construct its POLY records from the tag list at spawn+0x58. */ extern "C" void spawnPolyvolEffect(void* spawn) {
    register f32 value = 50000.0f;
    void* effect = operatorNew(0xE0, lbl_8033B53C);
    if (effect != 0) fn_801A324C(effect, 0, (char*)spawn + 0x58, value, *(f32*)((char*)spawn + 0x4C));
}
#pragma pop

extern u8 lbl_8033B54C[], sSphrShapeVtable[];
extern f32 lbl_80563014;
extern "C" void addOffsetVector(void);
#pragma push
#pragma processor 750
extern "C" void addOffsetVector(void);
#pragma optimization_level 2
extern "C" void fn_801FC048(void *__restrict arg0) {
    volatile f32 sp10;
    volatile f32 spC;
    volatile f32 sp8;
    register f32 temp_f31 = lbl_80563010;
    void *heap = lbl_8033B54C;
    void *obj = operatorNew(0x54, heap);
    if (obj != 0) {
        f32 value, zero, x;
        value = 0.2f;
        zero = 0.0f;
        *(volatile void **)obj = sBaseShapeVtable;
        *(s32 *)((u8 *)obj + 0xC) = 0;
        *(s32 *)((u8 *)obj + 4) = 0;
        *(s32 *)((u8 *)obj + 8) = 0;
        x = *(f32 *)((u8 *)arg0 + 0x58);
        *(s32 *)((u8 *)obj + 0x18) = 0x53504852;
        *(f32 *)((u8 *)obj + 0x10) = temp_f31;
        *(f32 *)((u8 *)obj + 0x14) = value;
        *(s32 *)((u8 *)obj + 0x20) = 0x64;
        *(s32 *)((u8 *)obj + 0x1C) = 0;
        *(void **)obj = sSphrShapeVtable;
        *(f32 *)((u8 *)obj + 0x24) = x;
        *(f32 *)((u8 *)obj + 0x34) = zero;
        *(f32 *)((u8 *)obj + 0x38) = zero;
        *(f32 *)((u8 *)obj + 0x3C) = zero;
        *(f32 *)((u8 *)obj + 0x40) = zero;
        *(f32 *)((u8 *)obj + 0x44) = zero;
        *(f32 *)((u8 *)obj + 0x48) = zero;
        *(u8 *)((u8 *)obj + 0x4C) = 0;
        *(f32 *)((u8 *)obj + 0x50) = zero;
        *(f32 *)((u8 *)obj + 0x28) = zero;
        *(f32 *)((u8 *)obj + 0x2C) = zero;
        sp8 = zero;
        spC = zero;
        sp10 = zero;
        *(f32 *)((u8 *)obj + 0x30) = zero;
    } else {
        addOffsetVector();
    }
}
#pragma optimization_level reset
extern f32 lbl_80563014, lbl_80563018;
extern u8 sBoxShapeVtable[], sWallvolShapeName[];
extern "C" f64 mslSqrt(void);
#pragma scheduling invalid_target
/* Spawner for a box ("wall") collision volume: allocate a 0x38-byte shape tagged
 * "BOX " (radius 50000, factor 0.2, 100 segments), store half of the spawn record's
 * size floats (+0x58/+0x5C/+0x60) as its half-extents and set its bounding radius to
 * 0.2 + the length of that half-extent vector. Returns the new shape, or 0 when the
 * allocation failed. */
extern "C" void *createBoxShape(void *__restrict spawn) {
    /* The static-object spawner's record; only the volume size floats at
       +0x58/+0x5C/+0x60 are used (a tube takes the first two, a box all three). */
    struct SpawnBox {
        u8 pad[0x58];
        f32 sizeX;
        f32 sizeY;
        f32 sizeZ;
    };
    /* A box volume is a 0x38-byte volume shape: the fields at +0x00..+0x28 have the
       same layout as the 0x2C-byte VolumeShape used by the tube/ring spawners, and the
       box adds an explicit half-extent vector (+0x24..+0x2C, reusing the curve slots)
       plus the bounding radius at +0x30. */
    struct BoxVolumeShape {
        void **vtable;      /* 0x00: base-class vtable during construction */
        s32 field04;        /* 0x04 */
        s32 field08;        /* 0x08 */
        s32 matrix;         /* 0x0C: matrix handle, attached after construction */
        f32 radius;         /* 0x10: collision radius (50000 for the volume primitives) */
        f32 factor;         /* 0x14: radius factor (0.2) */
        u32 tag;            /* 0x18: four-character shape tag, "BOX " */
        s32 field1C;        /* 0x1C */
        s32 segments;       /* 0x20: tessellation count (100) */
        f32 halfX;          /* 0x24: half-extent along X */
        f32 halfY;          /* 0x28: half-extent along Y */
        f32 halfZ;          /* 0x2C: half-extent along Z */
        f32 boundRadius;    /* 0x30: 0.2 + length of the half-extent vector */
        s32 field34;        /* 0x34 */
    };
    SpawnBox *__restrict spawnBox = (SpawnBox *)spawn;
    /* The volume primitives all use a huge nominal radius; the box is bounded by the
       half-extent vector instead. */
    f32 collisionRadius = 50000.0f;
    BoxVolumeShape *__restrict shape = (BoxVolumeShape *)operatorNew(0x38, sWallvolShapeName);
    if (shape != 0) {
        shape->vtable = (void **)sBaseShapeVtable;
        shape->matrix = 0;
        shape->field04 = 0;
        shape->field08 = 0;
        shape->tag = 0x424F5820; /* "BOX " */
        shape->radius = collisionRadius;
        shape->factor = 0.2f;
        shape->segments = 100;
        shape->field1C = 0;
        f32 halfScale = 0.5f;
        f32 halfX, halfY;
        halfY = spawnBox->sizeY * halfScale;
        halfX = spawnBox->sizeX * halfScale;
        f32 halfZ = spawnBox->sizeZ * halfScale;
        shape->vtable = (void **)sBoxShapeVtable;
        shape->halfX = halfX;
        shape->halfY = halfY;
        shape->halfZ = halfZ;
        shape->field34 = 0;
        shape->boundRadius = 0.2f + (f32)((f64 (*)(f32))mslSqrt)((halfZ * halfZ) + ((halfX * halfX) + (halfY * halfY)));
    }
    return shape;
}

#pragma pop
/* Deleting destructor for a managed object (createManagedObject): reset the vtable at +0x108 to lbl_8033B418, then free the object via fn_80128668 when shouldDelete is positive. */ extern "C" void *deleteManagedObject(void *object, s32 shouldDelete) {
    /* Destructor-style helper: install the object's vtable and optionally free it. */
#define vtable_801FC228 lbl_8033B418

    if (object == 0) goto done;
    *(volatile void **)((char *)object + 0x108) = vtable_801FC228;
    if (shouldDelete <= 0) goto done;
    fn_80128668();
done:
    return object;

#undef vtable_801FC228
}

extern "C" void *createAnimPlayer(s32, s32, s32);
extern "C" void *loadAnimResource(char *);
extern "C" void setAnimDataFlag(void *, s32);
extern "C" s32 randomIntInRange(s32, s32, s32);
extern "C" void pushNodeOntoListHead(void **, void *);
extern "C" __declspec(section ".sdata") const char lbl_8055B3A8[];
extern "C" __declspec(section ".sdata") const char lbl_8055B3B0[];
extern "C" const char lbl_8033B56C[];
extern "C" const f32 lbl_8056301C;
extern "C" void *animPropertyManager;
extern "C" void fn_801FC274(void *arg0, void *arg1) {
    struct ManagerAt24 {
        virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
        virtual void a4(); virtual void a5(); virtual void a6(); virtual void action(const char *);
    };
    struct ManagerAt28 {
        virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7();
        virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
        virtual f32 value(const char *);
    };
    struct Obj5c { u8 pad[0x5c]; f32 val; };
    volatile u32 *input = (volatile u32 *)arg1;
    u32 w11, w10, w9, w8;
    register u32 w7, w6, w5, w4;
    u32 w3, w2, w1, w0;
    w0 = input[0]; w1 = input[1]; w2 = input[2]; w3 = input[3];
    w4 = input[4]; w5 = input[5]; w6 = input[6]; w7 = input[7];
    w8 = input[8]; w9 = input[9]; w10 = input[10]; w11 = input[11];
    *(u32 *)((u8 *)arg0 + 0x10c) = w0;
    *(u32 *)((u8 *)arg0 + 0x110) = w1;
    *(u32 *)((u8 *)arg0 + 0x114) = w2;
    *(u32 *)((u8 *)arg0 + 0x118) = w3;
    *(u32 *)((u8 *)arg0 + 0x11c) = w4;
    *(u32 *)((u8 *)arg0 + 0x120) = w5;
    *(u32 *)((u8 *)arg0 + 0x124) = w6;
    *(u32 *)((u8 *)arg0 + 0x128) = w7;
    *(u32 *)((u8 *)arg0 + 0x12c) = w8;
    *(u32 *)((u8 *)arg0 + 0x130) = w9;
    *(u32 *)((u8 *)arg0 + 0x134) = w10;
    *(u32 *)((u8 *)arg0 + 0x138) = w11;

    void *object = operatorNew(0x6c, (void *)lbl_8055B3A8);
    if (object) {
        Obj5c *o5c = (Obj5c *)object;
        *(const char **)((u8 *)object + 0x64) = lbl_8055B3B0;
        ManagerAt28 *resource = *(ManagerAt28 **)((u8 *)arg1 + 0x34);
        *(void **)((u8 *)object + 0x30) =
            createAnimPlayer(*(s32 *)((u8 *)arg0 + 0x13c),
                        *(u8 *)((u8 *)arg0 + 0x165) != 0, 0);
        register long i = 0;
        *(s32 *)((u8 *)object + 0x54) = *(s32 *)((u8 *)arg0 + 0x160);
        void *source = arg0;
        void *destination = object;
        while (i < *(s32 *)((u8 *)object + 0x54)) {
            *(void **)((u8 *)destination + 0x34) =
                loadAnimResource(*(char **)((u8 *)source + 0x140));
            source = (u8 *)source + 4;
            destination = (u8 *)destination + 4;
            i++;
        }
        setAnimDataFlag(*(void **)((u8 *)object + 0x30),
                    *(s32 *)((u8 *)object + 0x54) <= 1);
        if (*(u8 *)((u8 *)arg0 + 0x165) != 0) {
            *(s32 *)((u8 *)object + 0x60) = 1;
            *(u8 *)((u8 *)object + 0x59) = 1;
            if (resource != 0 && animPropertyManager != 0) {
                ((ManagerAt24 *)animPropertyManager)->action(lbl_8033B56C);
                o5c->val = ((ManagerAt28 *)resource)->value(lbl_8033B56C);
            } else {
                o5c->val = lbl_8056301C;
            }
            o5c->val = o5c->val * o5c->val;
        } else {
            *(s32 *)((u8 *)object + 0x60) = 2;
            if (*(s32 *)((u8 *)object + 0x60) != 1) {
                unsigned index = randomIntInRange(0, 0, *(s32 *)((u8 *)object + 0x54));
                volatile s32 *entries = (volatile s32 *)((u8 *)object + index * 4);
                startAnimPlayer(*(void **)((u8 *)object + 0x30),
                            entries[0x34 / 4], gZero);
            } else {
                startAnimPlayer(*(void **)((u8 *)object + 0x30), 0, gZero);
            }
        }
        *(u8 *)((u8 *)object + 0x5a) = 0;
        register int a = *(u32 *)((u8 *)arg0 + 0x10c);
        u32 b = *(u32 *)((u8 *)arg0 + 0x110);
        *(u32 *)((u8 *)object + 4) = b;
        *(u32 *)object = a;
        b = *(u32 *)((u8 *)arg0 + 0x118);
        a = *(u32 *)((u8 *)arg0 + 0x114);
        *(u32 *)((u8 *)object + 0xc) = b;
        *(u32 *)((u8 *)object + 8) = a;
        b = *(u32 *)((u8 *)arg0 + 0x120);
        a = *(u32 *)((u8 *)arg0 + 0x11c);
        *(u32 *)((u8 *)object + 0x14) = b;
        *(u32 *)((u8 *)object + 0x10) = a;
        b = *(u32 *)((u8 *)arg0 + 0x128);
        a = *(u32 *)((u8 *)arg0 + 0x124);
        *(u32 *)((u8 *)object + 0x1c) = b;
        *(u32 *)((u8 *)object + 0x18) = a;
        a = *(u32 *)((u8 *)arg0 + 0x12c);
        *(u32 *)((u8 *)object + 0x20) = a;
        a = *(u32 *)((u8 *)arg0 + 0x130);
        b = *(u32 *)((u8 *)arg0 + 0x134);
        *(u32 *)((u8 *)object + 0x24) = a;
        *(u32 *)((u8 *)object + 0x28) = b;
        a = *(u32 *)((u8 *)arg0 + 0x138);
        *(u32 *)((u8 *)object + 0x2c) = a;
        *(u32 *)((u8 *)object + 0x68) = 0;
        *(u8 *)((u8 *)object + 0x58) = lbl_8055EC40;
    }
    pushNodeOntoListHead((void **)&sStageAnimList, object);
}

/* Push node onto the front of the intrusive singly-linked list whose head pointer is list;
 * each node's next link is stored at offset 0x68. */
/* Push node onto the front of an intrusive singly-linked list; the node's next link is at offset 0x68. */ extern "C" void pushNodeOntoListHead(void **list, void *node) {
    *(void **)((u8 *)node + 0x68) = *list;
    *list = node;
}

#pragma dont_inline on
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
// Creates an EWSound data entry from resource fields, resolves/instantiates its sound item,
// syncs volume/update params onto the item when present, tags it, and appends it to the list.
extern "C" void fn_801FC4E8(void *self, void *arg1) {
    struct ManagerLookup { virtual void a0(); virtual void a1(); virtual void a2(); virtual s32 lookup(const char *, s32); };
    struct ManagerFinish { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void finish(const char *); };
    struct ResourceGet { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual s32 get(const char *, s32); };
    struct ResourceValue { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual f32 value(const char *); };
    struct ResourceUpdate { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual f32 update(const char *, void *, f32); };
    struct Data { s32 a; s32 b; s32 c; u8 d; u8 pad[3]; void *item; };
    Data *data = (Data *)operatorNew(0x18, (void *)lbl_8055B3B8);
    if (data != 0) {
        volatile s32 *input = (volatile s32 *)arg1;
        s32 a = input[9];
        const char *name = kSoundTypeName;
        s32 b = input[10];
        data->a = a;
        s32 c = input[11];
        data->b = b;
        ResourceGet *resource = *(ResourceGet **)((u8 *)arg1 + 0x34);
        data->c = c;
        s32 first = ((ManagerLookup *)soundPropertyManager)->lookup(name, data->b);
        s32 key = resource->get(name, first);
        ((ManagerFinish *)soundPropertyManager)->finish(lbl_8055B3C0);
        f32 value = ((ResourceValue *)resource)->value(lbl_8055B3C0);
        data->item = createSound3D(key, 8, (void *)lbl_80488898, data);
        if (data->item != 0) {
            void *item = data->item;
            if (value != *(f32 *)((u8 *)item + 8)) {
                *((u8 *)item + 0x4D) = 1;
                *(f32 *)((u8 *)item + 8) = value;
            }
            *(f32 *)((u8 *)data->item + 0x6C) =
                ((ResourceUpdate *)resource)->update(lbl_8033B578, data->item, *(f32 *)((u8 *)data->item + 0x6C));
        }
        data->d = lbl_8055EC40;
    }
    linkNodeAtListHead((void **)&sStageSoundList, data);
}
#pragma scheduling on
#pragma pop
#pragma dont_inline reset
/* Push node onto the front of the intrusive singly-linked list whose head pointer is list;
 * each node's next link is stored at offset 0x14. */
/* Push node onto the front of the intrusive singly-linked list whose head pointer is list; each node's next link is stored at offset 0x14. */ extern "C" void linkNodeAtListHead(void **headPtr, void *node) {
    *(void **)((u8 *)node + 0x14) = *headPtr;
    *headPtr = node;
}

extern "C" s32 soundPropertyManager;
typedef void (*NoopHandler)(s32, s32, s32);
/* Forward a notification to the noop sink with the object's resource-getter field (+0x34) and the sound property manager. */ extern "C" void forwardNotifyToSink(void *unused, s32 messageCode, void *object) {
    #define gResourceManager soundPropertyManager
    /* Forward to the empty scratch handler with the object's resource-getter
       field (+0x34) and the global resource manager. */
    ((NoopHandler)ignoreNotifySink)(messageCode, *(s32 *)((u8 *)object + 0x34), gResourceManager);
    #undef gResourceManager
}

/* Return the zero float constant (gZero) used as a default throughout this subsystem. */
/* Returns the shared zero float constant gZero; a default-value getter reached through the sound unit's vtable. */ extern "C" f32 getZeroFloat(void) {
    return gZero;
}

/* Unreferenced empty stub (blr only) in the sound unit, before its sibling stub at 0x801FC670. */ extern "C" void noopStub801FC66C(void) {
    /* Empty stub: no operation in this build. */
}

/* Empty stub. */
/* Empty no-op stub in the batched-GOB unit; no callers found. */ extern "C" void noopBatchedGobStub2(void) {

}

extern u8 gBatchedGobVtable[];
extern s32 gBatchedGobList;
void MRModel_ReleaseModel(s32);
void *__dt__Q28PSSystem7SeqHeapFv_801EACF8(void *, s32);
void fn_80128668(void *);
#pragma small_data off
/* Destroy one batched-GOB node: restore its vtable, unlink it from gBatchedGobList,
 * release the model it owns (when one was created), run the SeqHeap base destructor,
 * and free the node itself when shouldDelete is set. Returns the node. */
extern "C" void *destroyBatchedGob(BatchedGob *node, s32 shouldDelete) {
    void **link;
    void *next;
    if (node != 0) {
        node->vtable = gBatchedGobVtable;
        link = (void **)&gBatchedGobList;
        while ((next = *link) != 0) {
            if (next == node) { *link = node->next; break; }
            link = (void **)((u8 *)next + 0x54);
        }
        if ((u32)node + 0x44 != 0 && node->ownedModel != -1) MRModel_ReleaseModel(node->ownedModel);
        __dt__Q28PSSystem7SeqHeapFv_801EACF8(node, 0);
        if (shouldDelete > 0) fn_80128668(node);
    }
    return node;
}

/* Draw pass for one batched-GOB node outside the batched run: if the node is not
 * claimed by the batched pass (batchDraw clear) and the model system's draw gate
 * (canSubmitStaticModels) allows it, submit its model instance at the world matrix
 * the node carries, keeping every draw group but the first four. */
extern "C" void drawGobNode(BatchedGob *node) {
    if (node->batchDraw == 0 && canSubmitStaticModels() != 0) {
        ModelDraw(node->gobId, node->world, -1, GOB_GROUP_MASK);
    }
}

extern "C" f32 GetPlayerSpeed(s32);
extern "C" f32 DrawList_squaredDistanceToCamera(void *);
extern "C" f64 mslSqrt(void);
extern "C" void mrModelDrawIfVisible(s32, void *, s32);
extern f32 s_floatEpsilon;
extern f32 s_extrudeFadeSeconds;
#pragma push
#pragma processor 750
__declspec(section ".data") extern f32 s_floatEpsilon;
extern "C" f32 GetPlayerSpeed(s32);
extern "C" f32 DrawList_squaredDistanceToCamera(void *);
extern "C" f64 mslSqrt(void);
extern "C" void mrModelDrawIfVisible(s32, void *, s32);
#pragma push
#pragma processor 750
/* Extrude-scale update: if the node's camera distance times player speed exceeds the node's threshold (+0x4C), fade its +0x48 scale toward 0 over 5 s past the threshold (clamped [0,1]); else keep it. Submit the node's model instance (matrix at +0x04) with that extrude when it is not ~0. */ extern "C" void GOB_UpdateExtrude(void *node)
{
  u8 *fadePtr;
  f32 speed = GetPlayerSpeed(-1);
  f32 speedSq = speed * speed;
  u8 *idPtr;
  f32 distSq;
  f32 extrude;
  f32 threshold;
  f32 distance;
  f32 startVal;
  f32 pastThresh;
  f32 fadeT;
  f32 fade;
  fadePtr = ((u8 *) node) + 0x48;
  distSq = DrawList_squaredDistanceToCamera(((u8 *) node) + 0x28);
  if ((distSq * speedSq) > ((*((f32 *) (((u8 *) node) + 0x4C))) * (*((f32 *) (((u8 *) node) + 0x4C)))))
  {
    distance = (f32) mslSqrt();
    threshold = *((f32 *) (((u8 *) node) + 0x4C));
    pastThresh = distance - threshold;
    startVal = *((f32 *) fadePtr);
    fadeT = (pastThresh - gZero) / s_extrudeFadeSeconds;
    fade = lbl_80562FFC;
    fade = (fade < fadeT) ? (fade) : (fadeT);
    fade = (fade > gZero) ? (fade) : (gZero);
    extrude = startVal + (fade * (gZero - startVal));
  }
  else
  {
    extrude = *((f32 *) fadePtr);
  }
  if (!(((f32) __fabs((f64) extrude)) <= s_floatEpsilon))
  {
    idPtr = ((u8 *) node) + 0x44;
    ((void (*)(s32, void *, s32, f32)) mrModelDrawIfVisible)(*((s32 *) idPtr), ((u8 *) node) + 4, -1, extrude);
  }
}
#pragma pop
extern "C" {
extern u8 lbl_8033B418[], lbl_8033B53C[], sRingvolShapeName[], sTubevolShapeName[];
extern u8 sBaseShapeVtable[], sRingShapeVtable[], sTubeShapeVtable[];
extern f32 lbl_80562FFC;
void fn_801A324C(void*, s32, void*, f32, f32);
}
struct FC048Obj {
    void *vtable;
    s32 f4;
    s32 f8;
    s32 fc;
    f32 f10;
    f32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    f32 f24;
    f32 f28;
    f32 f2c;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3c;
    f32 f40;
    f32 f44;
    f32 f48;
    u8 f4c;
    u8 pad[3];
    f32 f50;
};

