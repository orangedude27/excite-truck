// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
extern int sTubeShapeVtable[64];
extern "C" s32 resolveCapsulePairContact(void*, void*, s32, void*);
extern "C" char lbl_80333640[];
extern "C" void* operatorNew(s32, const char*);
extern "C" void addCollisionGroupChild(void*, void*);
extern "C" void getObjectWorldPosition(void*, void*);
extern "C" s32 fn_8019C854(void*, void*);
#include <revolution/MTX/vec.h>
struct CornerV3 {
    f32 x, y, z;
};
static inline void CornerV3Copy(CornerV3* d, const CornerV3* s) {
    ((u32*)d)[0] = ((const u32*)s)[0];
    ((u32*)d)[1] = ((const u32*)s)[1];
    ((u32*)d)[2] = ((const u32*)s)[2];
}
#pragma always_inline on
static inline void fn8019F4D4Store(f32 *f, f32 a, f32 b, f32 c) {
    f[0] = a;
    f[1] = b;
    f[2] = c;
}
#pragma always_inline reset

static inline void fn801A1F98Transform(volatile f32 *dst, volatile f32 *src, f32 *matrix) {
    f32 x = src[0];
    f32 y = src[1];
    f32 z = src[2];
    if (dst == src) {
        dst[0] = (x * matrix[0] + y * matrix[3]) + z * matrix[6];
        dst[1] = (x * matrix[1] + y * matrix[4]) + z * matrix[7];
        dst[2] = (x * matrix[2] + y * matrix[5]) + z * matrix[8];
    } else {
        dst[0] = (y * matrix[3] + x * matrix[0]) + z * matrix[6];
        dst[1] = (y * matrix[4] + x * matrix[1]) + z * matrix[7];
        dst[2] = (y * matrix[5] + x * matrix[2]) + z * matrix[8];
    }
}
static inline void fn801A1F98Transform(volatile f32 *dst, volatile f32 *compare, volatile f32 *src, f32 *matrix) {
    f32 x = src[0];
    f32 y = src[1];
    f32 z = src[2];
    if (dst == compare) {
        dst[0] = (x * matrix[0] + y * matrix[3]) + z * matrix[6];
        dst[1] = (x * matrix[1] + y * matrix[4]) + z * matrix[7];
        dst[2] = (x * matrix[2] + y * matrix[5]) + z * matrix[8];
    } else {
        dst[0] = (y * matrix[3] + x * matrix[0]) + z * matrix[6];
        dst[1] = (y * matrix[4] + x * matrix[1]) + z * matrix[7];
        dst[2] = (y * matrix[5] + x * matrix[2]) + z * matrix[8];
    }
}
class VTab1A1E7C {
 public:
 virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
 virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
 virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
 virtual void v15(); virtual void v16(); virtual void v17();
 virtual void *Call();
};
class Fn801A401CDispatch {
public:
    virtual void v0(); virtual void v1();
    virtual void Call(void*);
};
class Fn801A4A8CVTable {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void Call(void *, s32, s32);
};
class PrimaryChildDispatch {
public:
    virtual void Dummy0();
    virtual void Call();
};

class Fn8019EA7CDispatch {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void* Get();
};

#pragma opt_tail_call on
__declspec(section ".data") extern f32 s_floatEpsilon;
extern f32 sNegOne;
extern f32 fltHalf;
extern f32 s_floatOne;
extern f32 s_floatZero;
extern f32 lbl_8056231C, lbl_80562320, lbl_80562324, lbl_80562328, lbl_80562330, lbl_805622D4, sParallelAxisEpsilon, lbl_805622D8;
extern s32 trackMesh;
extern "C" s32 queryMeshPointsNear(s32, void*, void*, s32*, s32, f32);
extern "C" s32 pushOutPointPair(void*, void*, s32, s32, s32, f32);
extern "C" s32 probeContactTwice(void*, void*, void*, s32, s32, f32);
extern "C" void applySpinImpulse(void*, Vec*);
extern "C" f32 computeContactImpulse(void*, f32*, void*, f32*, f32*, f32, f32);
// 3x3 matrix times vector; the original inlines it with a src == dst check, so both branches are emitted.
#pragma always_inline on
static inline void Fn8019DF88MultVec(const f32 *m, const f32 *src, f32 *dst) {
    if (dst == src) {
        f32 x, y, z;
        f32 m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = m[3]; m11 = m[4]; m12 = m[5];
        m00 = m[0]; m01 = m[1]; m02 = m[2];
        m20 = m[6]; m21 = m[7]; m22 = m[8];
        x = src[0]; y = src[1]; z = src[2];
        dst[0] = z * m20 + (x * m00 + y * m10);
        dst[1] = z * m21 + (x * m01 + y * m11);
        dst[2] = z * m22 + (x * m02 + y * m12);
    } else {
        f32 x, y, z;
        f32 m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = m[3]; m11 = m[4]; m12 = m[5];
        m00 = m[0]; m01 = m[1]; m02 = m[2];
        m20 = m[6]; m21 = m[7]; m22 = m[8];
        x = src[0]; y = src[1]; z = src[2];
        dst[0] = z * m20 + (x * m00 + y * m10);
        dst[1] = z * m21 + (x * m01 + y * m11);
        dst[2] = z * m22 + (x * m02 + y * m12);
    }
}
#pragma always_inline reset
extern "C" void fn_801B34DC(void*, s32, Vec*, Vec*, Vec*, s32);
extern "C" f32 PSVECMag(const Vec*);
extern "C" f32 PSVECDotProduct(const Vec*, const Vec*);
extern "C" void velocityAtPoint(s32, Vec*, s32);
extern "C" void probeShapeContact(void*, void*, void*, f32);
inline void fn_8019AC44_compat(f32* a, f32* b, f32 c) {}
static inline void fn_8019AC44_3(f32* a, f32* b, f32 c) {}
extern char sCollisionGroupVtable[];
extern void resetShapeContactCache();
extern "C" f64 mslSqrt(f32);
extern "C" void initBaseShape(void*, s32, s32);
extern char sSphrShapeVtable[];
extern f32 sShapeBeamWidth;
extern f32 lbl_80562318;
extern f32 lbl_8056235C, lbl_80562360, lbl_80562364, lbl_80562368;
extern f32 floatThreePointThreeFive;
extern f32 sParallelAxisEpsilon;
extern "C" void** getArenaMaster(void);
extern "C" f32 getLfoWaveVelocityScale(void*);
extern "C" void cutTreeOnHit(void**, s32);

extern "C" void applySphereInfluence(void*, void*);
extern "C" void applyBoxInfluence(void*, void*, s32, s32);
extern "C" void resolveSphereContact(void*, void*, s32, s32);
extern "C" void testShapeNodeContact(void*, s32);
extern "C" void Abend_Panic(const char*, ...);
__declspec(section ".sdata") extern char lbl_8055A4C4[];
extern "C" const char lbl_803335EC[];
extern void queueGroundInfluenceBool(s32, s32, f32, f32);
extern "C" void invokeSubObjectSlot48(void*);
extern "C" void noopStub8019F3D0(void);
extern "C" void dispatchNotifyInterface(void*);
extern "C" void notifySolid(s32);
extern "C" void appendObjectEventRecord(s32, s32*, s32);
extern "C" s32 releaseResourceEntry(void*, void*, s32);
extern "C" s32 drawMeshWireframeBeams(s32, s32);
extern "C" void notifyListeners(void);
extern "C" void releaseResourceHandle(void);
extern "C" s32 MeshRayCast_801CF828(s32, s32, s32, s32, s32);
extern s32 trackMesh;
extern "C" s32 loadTrackMesh(void*);
extern s32 trackMeshResourceName[];
extern "C" void updateShapeTransform(void*);
extern "C" void runVehicleSoeventInstance(void);
extern "C" void notifySoeventListeners(void*, void*, void*, void*);
#pragma push
#pragma small_data off
extern char lbl_803336F8[];
#pragma pop

class VTab19 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void slot0x4C();
};

class VTab12C4 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
};
class VTab1250 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
};

class VTab13 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual void slot0x34(s32);
};
class Fn80199894VTab1C {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4();
    virtual void Call(f32*, f32*, s32, void*);
};
class Fn80199894VTab1CWide {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4();
    virtual void Call(f32*, f32*, s32, void*, f32, f32, f32);
};
class Fn80199894VTab20 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Call(void*, f32*, f32*, s32, f32*, void*, f32);
};
class Fn80199894VTab20Wide {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Call(void*, f32*, f32*, s32, f32*, void*, f32, f32, f32, f32);
};
class Fn80199894GlobalVTab {
public:
    virtual void v0();     virtual void v1();     virtual void v2();     virtual void v3();
    virtual void v4();     virtual void v5();     virtual void v6();     virtual void v7();
    virtual void v8();     virtual void v9();     virtual void v10();     virtual void v11();
    virtual void v12();     virtual void v13();     virtual void v14();     virtual void v15();
    virtual void v16();     virtual void v17();     virtual void v18();     virtual void v19();
    virtual void v20();     virtual void v21();     virtual void v22();     virtual void v23();
    virtual void v24();     virtual void v25();     virtual void v26();     virtual void v27();
    virtual void v28();     virtual void v29();     virtual void v30();     virtual void v31();
    virtual void v32();     virtual void v33();     virtual void v34();     virtual void v35();
    virtual void v36();
    virtual void Call(void*, s32, void*);
};
class Fn80199894TempVTab {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual s32 Get();
    virtual void Set(s32);
};
class Fn80199894VTab30Getter {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void** Get();
};
class Fn80199894VTab30With {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void** Get(f32, f32);
};

extern "C" void applyExternalImpulse(s32, s32, s32, s32, s32, s32, s32);
extern "C" void hitSoeventTrigger(s32, s32, s32, s32 = 0);
  extern "C" void notifySolidsInList(void*);
extern void* lbl_8055A508;
extern void* lbl_8055A510;

void applyShapeCollisionResponse(void) __attribute__((noreturn));

extern "C" s32 fn_80128668(void);
extern "C" void checkTruckWallContact(void*, u32 = 0);
extern "C" void velocityAtPoint(s32, Vec*, s32);
extern f32 s_floatZero, lbl_805622E4, fltHalf;
extern "C" f32 PSVECMag(const Vec*);
#pragma dont_inline on
/* Deleting destructor for PSGame::SoundTable::CategoryMgr: clear the first word, and free when shouldDelete > 0. */
extern "C" void* __dt__Q36PSGame10SoundTable11CategoryMgrFv(void* thisPtr, s32 shouldDelete) {
    if (thisPtr != NULL) {
        if (thisPtr != NULL) {
            *(u32*)thisPtr = 0;
        }
        if (shouldDelete > 0) {
            ((void (*)(void*))fn_80128668)(thisPtr);
        }
    }
    return thisPtr;
}

extern "C" f64 __fabs(f64);
#pragma push
#pragma ppc_psq_save off
#pragma paired off
#pragma paired_single off
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma opt_unroll_count 2
extern "C" int fn_80198F64(void *arg0, int arg1, void *arg2, float *arg3, void *arg4, float *arg5, float farg0)
{
    struct ContactPlane {
        Vec n;
        f32 d;
    };
    struct EdgeCyl {
        Vec pos;
        Vec axis;
        f32 radius;
    };

    const Vec *pt = (const Vec *)arg0;
    u8 *obj = (u8 *)arg1;
    Vec *outPos = (Vec *)arg2;
    f32 *outDepth = arg3;
    Vec *outDir = (Vec *)arg4;
    const Vec *inVec = (const Vec *)arg5;
    f32 radius = farg0;

    ContactPlane contacts[9];
    Vec localPt;
    Vec boxMin;
    Vec boxMax;
    Vec localVec;

    const f32 *m = *(const f32 **)(obj + 0xC);
    localPt.x = pt->x - m[9];
    localPt.y = pt->y - m[10];
    localPt.z = pt->z - m[11];
    {
        f32 m01 = m[1], m11 = m[4], m21 = m[7];
        f32 m00 = m[0], m10 = m[3], m20 = m[6];
        f32 m02 = m[2], m12 = m[5], m22 = m[8];
        f32 x = localPt.x;
        f32 y = localPt.y;
        f32 z = localPt.z;
        localPt.x = z * m02 + (x * m00 + y * m01);
        localPt.y = z * m12 + (x * m10 + y * m11);
        localPt.z = z * m22 + (x * m20 + y * m21);
    }

    CornerV3Copy((CornerV3 *)&boxMin, (const CornerV3 *)(obj + 0x24));
    CornerV3Copy((CornerV3 *)&boxMax, (const CornerV3 *)(obj + 0x30));

    if (localPt.x > boxMax.x + radius ||
        localPt.y > boxMax.y + radius ||
        localPt.z > boxMax.z + radius ||
        localPt.x < boxMin.x - radius ||
        localPt.y < boxMin.y - radius ||
        localPt.z < boxMin.z - radius) {
        return 0;
    }

    m = *(const f32 **)(obj + 0xC);
    if (&localVec == inVec) {
        f32 m01 = m[1], m11 = m[4], m21 = m[7];
        f32 m00 = m[0], m10 = m[3], m20 = m[6];
        f32 m02 = m[2], m12 = m[5], m22 = m[8];
        f32 x = inVec->x;
        f32 y = inVec->y;
        f32 z = inVec->z;
        localVec.x = z * m02 + (x * m00 + y * m01);
        localVec.y = z * m12 + (x * m10 + y * m11);
        localVec.z = z * m22 + (x * m20 + y * m21);
    } else {
        localVec.x = inVec->z * m[2] + (inVec->x * m[0] + inVec->y * m[1]);
        localVec.y = inVec->z * m[5] + (inVec->x * m[3] + inVec->y * m[4]);
        localVec.z = inVec->z * m[8] + (inVec->x * m[6] + inVec->y * m[7]);
    }

    f32 sumSq = 0.0f;
    s32 count = 0;

    {
        ContactPlane *plane = (ContactPlane *)(obj + 0x3C);
        for (s32 i = 0; i < *(s32 *)(obj + 0xBC); i++, plane++) {
            f32 ext = (f32)__fabs((f64)PSVECDotProduct(&localVec, &plane->n));
            f32 dist = (PSVECDotProduct(&localPt, &plane->n) - plane->d) + ext;
            if (dist >= 0.001f) {
                contacts[count].n.x = plane->n.x;
                contacts[count].n.y = plane->n.y;
                contacts[count].n.z = plane->n.z;
                contacts[count].d = dist;
                count++;
                sumSq += dist * dist;
            }
        }
    }

    {
        Vec sp2C;
        EdgeCyl *cyl = (EdgeCyl *)(obj + 0xC0);
        for (s32 i = 0; i < *(s32 *)(obj + 0xDC); i++, cyl++) {
            sp2C.x = localPt.x - cyl->pos.x;
            sp2C.y = localPt.y - cyl->pos.y;
            sp2C.z = localPt.z - cyl->pos.z;
            f32 t = -PSVECDotProduct(&sp2C, &cyl->axis);
            sp2C.x += cyl->axis.x * t;
            sp2C.y += cyl->axis.y * t;
            sp2C.z += cyl->axis.z * t;
            f32 mag = PSVECMag(&sp2C);
            f32 sep = cyl->radius - mag;
            if (mag > 0.01f && sep > 0.001f) {
                f32 inv = -1.0f / mag;
                contacts[count].n.x = sp2C.x * inv;
                contacts[count].n.y = sp2C.y * inv;
                contacts[count].n.z = sp2C.z * inv;
                contacts[count].d = sep;
                count++;
                sumSq += sep * sep;
            }
        }
    }

    if (count == 0) {
        return 0;
    }

    {
        Vec sp20;
        Vec sp14;
        Vec sp8;
        f32 invSum = 1.0f / sumSq;
        CornerV3Copy((CornerV3 *)&sp20, (const CornerV3 *)&localPt);
        ContactPlane *p = contacts;
        while (count > 0) {
            f32 w = p->d;
            f32 s = -w * (invSum * (w * w));
            sp20.x += p->n.x * s;
            sp20.y += p->n.y * s;
            sp20.z += p->n.z * s;
            p++;
            count--;
        }

        m = *(const f32 **)(obj + 0xC);
        if (&sp14 == &sp20) {
            f32 m10 = m[3], m11 = m[4], m12 = m[5];
            f32 m00 = m[0], m01 = m[1], m02 = m[2];
            f32 m20 = m[6], m21 = m[7], m22 = m[8];
            f32 x = sp20.x, y = sp20.y, z = sp20.z;
            sp14.x = z * m20 + (x * m00 + y * m10);
            sp14.y = z * m21 + (x * m01 + y * m11);
            sp14.z = z * m22 + (x * m02 + y * m12);
        } else {
            sp14.x = sp20.z * m[6] + (sp20.x * m[0] + sp20.y * m[3]);
            sp14.y = sp20.z * m[7] + (sp20.x * m[1] + sp20.y * m[4]);
            sp14.z = sp20.z * m[8] + (sp20.x * m[2] + sp20.y * m[5]);
        }

        sp14.x += m[9];
        sp14.y += m[10];
        sp14.z += m[11];

        sp8.x = sp14.x - pt->x;
        sp8.y = sp14.y - pt->y;
        sp8.z = sp14.z - pt->z;

        f32 mag = PSVECMag(&sp8);
        f32 depth = radius - mag;
        *outDepth = depth;
        if (depth > 0.0f) {
            f32 inv = -1.0f / mag;
            outPos->x = sp14.x;
            outPos->y = sp14.y;
            outPos->z = sp14.z;
            outDir->x = sp8.x * inv;
            outDir->y = sp8.y * inv;
            outDir->z = sp8.z * inv;
            return 1;
        }
    }

    return 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* The slip a contact has to rub off.  For the two shapes that touch, it takes
 * the velocity each one has at the contact point (velocityAtPoint; a shape with no
 * rigid body at +0x04 counts as still), takes their difference and drops the
 * part of it along the contact normal, leaving how the two surfaces slide over
 * each other.  That tangential slip is turned around and scaled by kSlipScale,
 * then shortened to at most half the two shapes' radii added times `scale`, and
 * written to `out`. */
/* Compute the clamped tangential slip velocity at a contact, used to drive friction between the two touching shapes. */ extern "C" void computeContactSlip(Vec* out, s32 contactPoint, Vec* normal, void* shapeA, void* shapeB, f32 scale) {
    #define kZero      s_floatZero /* 0.0f */
    #define kSlipScale lbl_805622E4 /* -1000.0f */
    #define kHalf      fltHalf /* 0.5f */
    /* The two shapes of a contact, as resolveContactCore hands them over. */
    struct Collider {
        u8  pad00[0x04];
        s32 body;      /* +0x04: rigid body moving the shape, 0 when it cannot move */
        u8  pad08[0x08];
        f32 push;      /* +0x10: how hard the shape pushes, used by the caller */
        f32 radius;    /* +0x14: how far the contact may move it */
    };
    Vec proj, rel, velA, velB, slip;
    f32 dot, mag, limit;
    s32 bodyA = ((Collider *)shapeA)->body;
    s32 bodyB = ((Collider *)shapeB)->body;
    if (bodyA) velocityAtPoint(bodyA, &velA, contactPoint);
    else { velA.x=kZero; velA.y=kZero; velA.z=kZero; }
    if (bodyB) velocityAtPoint(bodyB, &velB, contactPoint);
    else { velB.x=kZero; velB.y=kZero; velB.z=kZero; }
    rel.x=velA.x-velB.x; rel.y=velA.y-velB.y; rel.z=velA.z-velB.z;
    dot=PSVECDotProduct(normal,&rel);
    proj.x=normal->x*dot; proj.y=normal->y*dot; proj.z=normal->z*dot;
    rel.x-=proj.x; rel.y-=proj.y; rel.z-=proj.z;
    slip.x=rel.x*kSlipScale; slip.y=rel.y*kSlipScale; slip.z=rel.z*kSlipScale;
    mag=PSVECMag(&slip);
    {
        f32 k = kHalf * scale;
        f32 radiusB = ((Collider *)shapeB)->radius;
        f32 radiusA = ((Collider *)shapeA)->radius;
        limit = k * (radiusA + radiusB);
    }
    if (mag>limit) { f32 s=limit/mag; slip.x*=s; slip.y*=s; slip.z*=s; }
    out->x = slip.x;
    out->y = slip.y;
    out->z = slip.z;

    #undef kZero
    #undef kSlipScale
    #undef kHalf
}
#pragma pop
/* Run the wall-contact search/update (checkTruckWallContact) for this object only when its +0x10 fourcc tag is 'PCAR' or 'ACAR' (a truck). */ extern "C" void updateTruckWallContact(void* truck, u32 wallKey = 0) {
    /* Forward a car to checkTruckWallContact only when its +0x10 tag is 'PCAR' (0x50434152) or 'ACAR' (0x41434152). */
    u32 tag = *(u32*)((u8*)truck + 0x10);
    if ((u32)(tag - 0x50430000) == 0x4152 ||
        (u32)(tag - 0x41430000) == 0x4152) {
        checkTruckWallContact(truck, wallKey);
    }
}
#pragma dont_inline reset

extern f32 s_floatZero, lbl_805622D4, sNegOne, s_floatOne, fltHalf, lbl_805622EC, lbl_805622F0, lbl_805622F4, lbl_805622F8, lbl_805622FC, lbl_80562300, lbl_80562304, lbl_80562308, lbl_8056230C, lbl_80562310;
extern f32 getLfoWaveVelocityScale(void*);
extern void **getArenaMaster();
extern void cutTreeOnHit(void**, s32);
extern "C" f32 __fabsf(f32);
#pragma dont_inline on
extern "C" void **getArenaMaster();
#pragma dont_inline on
#pragma scheduling invalid_target
extern "C" void resolveContactCore(void *arg0, void *arg1, void *arg2_raw, void *arg3_raw, s32 arg4_raw, s32 arg5_raw, f32 farg0, f32 farg1, f32 farg2)
{
  f32 stackStorage[80];
  f32 *sp = stackStorage;
  void *temp_r31;
  void *temp_r30;
  void *temp_r29;
  void *temp_r28;
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f0_4;
  volatile f32 temp_f0_5;
  f32 temp_f0_6;
  f32 temp_f0_7;
  f32 temp_f10;
  f32 temp_f1;
  f32 temp_f1_2;
  f32 temp_f1_3;
  f32 temp_f1_4;
  f32 temp_f1_5;
  f32 temp_f1_6;
  f32 temp_f1_7;
  volatile f32 temp_f27;
  f32 temp_f27_2;
  f32 temp_f27_3;
  f32 temp_f28;
  f32 temp_f2;
  f32 temp_f2_10;
  f32 temp_f2_11;
  f32 temp_f2_2;
  f32 temp_f2_3;
  f32 temp_f2_4;
  f32 temp_f2_5;
  f32 temp_f2_6;
  f32 temp_f2_7;
  f32 temp_f2_8;
  f32 temp_f2_9;
  f32 temp_f31;
  f32 temp_f31_2;
  f32 temp_f3;
  f32 temp_f3_2;
  f32 temp_f3_3;
  f32 temp_f3_4;
  f32 temp_f3_5;
  f32 temp_f3_6;
  f32 temp_f4;
  f32 temp_f4_2;
  f32 temp_f4_3;
  f32 temp_f4_4;
  f32 var_f29;
  f32 var_f30;
  f32 temp_f5;
  volatile f32 temp_f5_2;
  f32 temp_f7;
  f32 temp_f7_2;
  volatile f32 temp_f8;
  f32 temp_f8_2;
  f32 temp_f9;
  f32 temp_f9_2;
  f32 var_f1;
  f32 var_f1_2;
  f32 var_f28;
  f32 var_f2;
  f32 var_f3;
  f32 var_f4;
  f32 var_f5;
  s32 temp_cr0_eq;
  s32 temp_cr0_gt;
  s32 temp_r27;
  s32 temp_r26;
  s32 temp_r27_2;
  s32 temp_r30_2;
  s32 temp_r4;
  s32 temp_r4_2;
  s32 var_r0;
  s32 var_r0_2;
  s32 var_r4;
  void **temp_r3;
  temp_r26 = *((s32 *) (((u8 *) arg1) + 0x20));
  temp_r27 = *((s32 *) (((u8 *) arg0) + 0x20));
  temp_r31 = *((void **) (((u8 *) arg0) + 0xC));
  temp_r30 = *((void **) (((u8 *) arg1) + 0xC));
  temp_r29 = *((void **) (((u8 *) arg0) + 4));
  temp_r28 = *((void **) (((u8 *) arg1) + 4));
  if (temp_r26 == 0x3EA)
  {
    updateTruckWallContact(temp_r29);
    return;
  }
  if (temp_r26 >= 0x3E8)
  {
    if (temp_r29 != NULL)
    {
      temp_r4 = *((s32 *) (((u8 *) temp_r29) + 0x10));
      switch (temp_r4)
      {
        default:
          var_r0 = 0;
          break;
        case 0x4E434152:

        case 0x43415220:

        case 0x41434152:

        case 0x50434152:
          var_r0 = 1;
          break;
      }

      if (var_r0 != 0)
      {
        ((Fn80199894GlobalVTab *) getArenaMaster())->Call(temp_r29, temp_r26, arg1);
      }
    }
  }
  if ((temp_r26 >= 0x3E8) || (temp_r27 >= 0x3E8))
  {
    sp[1] = s_floatZero;
    sp[2] = s_floatZero;
    sp[3] = s_floatZero;
    ((Fn80199894VTab1C *) arg0)->Call((f32 *) (&sp[1]), (f32 *) arg2_raw, temp_r26, temp_r28);
    sp[7] = s_floatZero;
    sp[8] = s_floatZero;
    sp[9] = s_floatZero;
    ((Fn80199894VTab1C *) arg1)->Call((f32 *) (&sp[7]), (f32 *) arg2_raw, temp_r27, temp_r29);
    sp[4] = s_floatZero;
    sp[5] = s_floatZero;
    sp[6] = s_floatZero;
    ((Fn80199894VTab20 *) arg1)->Call(arg0, (f32 *) (&sp[4]), (f32 *) arg2_raw, temp_r26, (f32 *) arg2_raw, temp_r29, lbl_805622D4);
    sp[1] = s_floatZero;
    sp[2] = s_floatZero;
    sp[3] = s_floatZero;
    ((Fn80199894VTab20 *) arg0)->Call(arg1, (f32 *) (&sp[1]), (f32 *) arg2_raw, temp_r27, (f32 *) arg2_raw, temp_r28, lbl_805622D4);
    return;
  }
  temp_f2 = *((f32 *) (((u8 *) ((f32 *) arg2_raw)) + 0));
  temp_f1 = *((f32 *) (((u8 *) ((f32 *) arg2_raw)) + 4));
  temp_f0 = *((f32 *) (((u8 *) ((f32 *) arg2_raw)) + 8));
  sp[76] = temp_f2;
  sp[77] = temp_f1;
  sp[78] = temp_f0;
  sp[73] = temp_f2;
  sp[74] = temp_f1;
  sp[75] = temp_f0;
  if ((temp_r29 != NULL) && (temp_r28 != NULL))
  {
    var_f3 = lbl_805622EC;
    temp_f0_2 = (*((f32 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0xC)))) + 0x28))) - temp_f1;
    if (var_f3 < temp_f0_2)
    {
      var_f3 = temp_f0_2;
    }
    if (var_f3 > lbl_805622F0)
    {
      var_f3 = lbl_805622F0;
    }
    var_f4 = lbl_805622EC;
    temp_f0_3 = (*((f32 *) (((u8 *) (*((void **) (((u8 *) arg1) + 0xC)))) + 0x28))) - (*((f32 *) (((u8 *) ((f32 *) arg2_raw)) + 4)));
    if (var_f4 < temp_f0_3)
    {
      var_f4 = temp_f0_3;
    }
    if (var_f4 > lbl_805622F0)
    {
      var_f4 = lbl_805622F0;
    }
    temp_f2_2 = *((f32 *) (((u8 *) ((f32 *) arg2_raw)) + 4));
    sp[77] = temp_f2_2 + (lbl_805622F4 * var_f3);
    sp[74] = temp_f2_2 + (lbl_805622F4 * var_f4);
  }
  if (temp_r29 != NULL)
  {
    velocityAtPoint((s32) temp_r29, (Vec *) ((f32 *) (&sp[67])), (s32) ((f32 *) arg2_raw));
  }
  else
  {
    sp[67] = s_floatZero;
    sp[68] = s_floatZero;
    sp[69] = s_floatZero;
  }
  if (temp_r28 != NULL)
  {
    velocityAtPoint((s32) temp_r28, (Vec *) ((f32 *) (&sp[64])), (s32) ((f32 *) arg2_raw));
  }
  else
  {
    sp[64] = s_floatZero;
    sp[65] = s_floatZero;
    sp[66] = s_floatZero;
  }
  temp_f4 = sp[67] - sp[64];
  temp_f2_3 = sp[68] - sp[65];
  sp[61] = temp_f4;
  sp[62] = temp_f2_3;
  sp[63] = sp[69] - sp[66];
  temp_f1_2 = PSVECDotProduct((const Vec *) ((f32 *) (&sp[61])), (const Vec *) ((f32 *) arg3_raw));
  temp_f0_4 = *((f32 *) (((u8 *) arg1) + 0x10));
  temp_f31 = temp_f1_2;
  var_f2 = *((f32 *) (((u8 *) arg0) + 0x10));
  if (var_f2 <= temp_f0_4)
  {
    var_f2 = temp_f0_4;
  }
  else
  {
  }
  if (temp_f1_2 > s_floatZero)
  {
    var_f2 *= lbl_805622F8;
  }
  var_f1 = farg0 * var_f2;
  if (var_f1 > lbl_805622FC)
  {
    var_f1 = lbl_805622FC;
  }
  temp_f5 = fltHalf * var_f1;
  temp_f4_2 = (*((f32 *) (((u8 *) ((f32 *) arg3_raw)) + 0))) * temp_f5;
  temp_f3 = (*((f32 *) (((u8 *) ((f32 *) arg3_raw)) + 4))) * temp_f5;
  sp[58] = s_floatZero;
  temp_f2_4 = (*((f32 *) (((u8 *) ((f32 *) arg3_raw)) + 8))) * temp_f5;
  sp[70] = temp_f4_2;
  sp[71] = temp_f3;
  sp[72] = temp_f2_4;
  sp[59] = s_floatZero;
  sp[60] = s_floatZero;
  computeContactSlip((Vec *) ((f32 *) (&sp[58])), (s32) ((f32 *) arg2_raw), (Vec *) ((f32 *) arg3_raw), arg0, arg1, var_f1);
  sp[71] += sp[59];
  temp_f3_2 = *((f32 *) (((u8 *) ((f32 *) arg2_raw)) + 0));
  sp[72] += sp[60];
  temp_f2_5 = *((f32 *) (((u8 *) ((f32 *) arg2_raw)) + 4));
  sp[70] += sp[58];
  temp_f1_3 = *((f32 *) (((u8 *) ((f32 *) arg2_raw)) + 8));
  sp[55] = temp_f3_2 - (*((f32 *) (((u8 *) temp_r31) + 0x24)));
  sp[56] = temp_f2_5 - (*((f32 *) (((u8 *) temp_r31) + 0x28)));
  sp[57] = temp_f1_3 - (*((f32 *) (((u8 *) temp_r31) + 0x2C)));
  sp[52] = temp_f3_2 - (*((f32 *) (((u8 *) temp_r30) + 0x24)));
  sp[53] = temp_f2_5 - (*((f32 *) (((u8 *) temp_r30) + 0x28)));
  sp[54] = temp_f1_3 - (*((f32 *) (((u8 *) temp_r30) + 0x2C)));
  if (temp_f31 < s_floatZero)
  {
    PSVECCrossProduct((const Vec *) ((f32 *) (&sp[55])), (const Vec *) ((f32 *) arg3_raw), (Vec *) ((f32 *) (&sp[46])));
    PSVECCrossProduct((const Vec *) ((f32 *) (&sp[52])), (const Vec *) ((f32 *) arg3_raw), (Vec *) ((f32 *) (&sp[43])));
    if (temp_r29 != NULL)
    {
      if (((f32 *) (&sp[40])) == ((f32 *) (&sp[46])))
      {
        sp[40] = (sp[48] * (*((f32 *) (((u8 *) temp_r29) + 0x160)))) + ((sp[46] * (*((f32 *) (((u8 *) temp_r29) + 0x148)))) + (sp[47] * (*((f32 *) (((u8 *) temp_r29) + 0x154)))));
        sp[41] = (sp[48] * (*((f32 *) (((u8 *) temp_r29) + 0x164)))) + ((sp[46] * (*((f32 *) (((u8 *) temp_r29) + 0x14C)))) + (sp[47] * (*((f32 *) (((u8 *) temp_r29) + 0x158)))));
        sp[42] = (sp[48] * (*((f32 *) (((u8 *) temp_r29) + 0x168)))) + ((sp[46] * (*((f32 *) (((u8 *) temp_r29) + 0x150)))) + (sp[47] * (*((f32 *) (((u8 *) temp_r29) + 0x15C)))));
      }
      else
      {
        sp[40] = (sp[48] * (*((f32 *) (((u8 *) temp_r29) + 0x160)))) + ((sp[46] * (*((f32 *) (((u8 *) temp_r29) + 0x148)))) + ((float) (sp[47] * (*((f32 *) (((u8 *) temp_r29) + 0x154))))));
        sp[41] = (sp[48] * (*((f32 *) (((u8 *) temp_r29) + 0x164)))) + ((sp[46] * (*((f32 *) (((u8 *) temp_r29) + 0x14C)))) + (sp[47] * (*((f32 *) (((u8 *) temp_r29) + 0x158)))));
        sp[42] = (sp[48] * (*((f32 *) (((u8 *) temp_r29) + 0x168)))) + ((sp[46] * (*((f32 *) (((u8 *) temp_r29) + 0x150)))) + (sp[47] * (*((f32 *) (((u8 *) temp_r29) + 0x15C)))));
      }
    }
    else
    {
      sp[40] = s_floatZero;
      sp[41] = s_floatZero;
      sp[42] = s_floatZero;
    }
    PSVECCrossProduct((const Vec *) ((f32 *) (&sp[40])), (const Vec *) ((f32 *) (&sp[55])), (Vec *) ((f32 *) (&sp[34])));
    if (temp_r28 != NULL)
    {
      if (((f32 *) (&sp[37])) == ((f32 *) (&sp[43])))
      {
        sp[37] = (sp[45] * (*((f32 *) (((u8 *) temp_r28) + 0x160)))) + ((sp[43] * (*((f32 *) (((u8 *) temp_r28) + 0x148)))) + (sp[44] * (*((f32 *) (((u8 *) temp_r28) + 0x154)))));
        sp[38] = (sp[45] * (*((f32 *) (((u8 *) temp_r28) + 0x164)))) + ((sp[43] * (*((f32 *) (((u8 *) temp_r28) + 0x14C)))) + (sp[44] * (*((f32 *) (((u8 *) temp_r28) + 0x158)))));
        sp[39] = (float) ((sp[45] * (*((f32 *) (((u8 *) temp_r28) + 0x168)))) + ((sp[43] * (*((f32 *) (((u8 *) temp_r28) + 0x150)))) + (sp[44] * (*((f32 *) (((u8 *) temp_r28) + 0x15C))))));
      }
      else
      {
        sp[37] = (sp[45] * (*((f32 *) (((u8 *) temp_r28) + 0x160)))) + ((sp[43] * (*((f32 *) (((u8 *) temp_r28) + 0x148)))) + (sp[44] * (*((f32 *) (((u8 *) temp_r28) + 0x154)))));
        sp[38] = (sp[45] * (*((f32 *) (((u8 *) temp_r28) + 0x164)))) + ((sp[43] * (*((f32 *) (((u8 *) temp_r28) + 0x14C)))) + (sp[44] * (*((f32 *) (((u8 *) temp_r28) + 0x158)))));
        sp[39] = (sp[45] * (*((f32 *) (((u8 *) temp_r28) + 0x168)))) + ((sp[43] * (*((f32 *) (((u8 *) temp_r28) + 0x150)))) + (sp[44] * (*((f32 *) (((u8 *) temp_r28) + 0x15C)))));
      }
    }
    else
    {
      sp[37] = s_floatZero;
      sp[38] = s_floatZero;
      sp[39] = s_floatZero;
    }
    PSVECCrossProduct((const Vec *) ((f32 *) (&sp[37])), (const Vec *) ((f32 *) (&sp[52])), (Vec *) ((f32 *) (&sp[31])));
    sp[49] = sp[34] + sp[31];
    sp[50] = sp[35] + sp[32];
    sp[51] = sp[36] + sp[33];
    if (temp_r29 != NULL)
    {
      var_f30 = s_floatOne / (*((f32 *) (((u8 *) temp_r29) + 0xD4)));
    }
    else
    {
      var_f30 = s_floatZero;
    }
    if (temp_r28 != NULL)
    {
      var_f29 = s_floatOne / (*((f32 *) (((u8 *) temp_r28) + 0xD4)));
    }
    else
    {
      var_f29 = s_floatZero;
    }
    var_f28 = s_floatZero;
    if ((-temp_f31) < lbl_80562304)
    {
      var_f28 = lbl_80562300;
    }
    temp_f27 = PSVECDotProduct((const Vec *) ((f32 *) arg3_raw), (const Vec *) ((f32 *) (&sp[49])));
    temp_f0_5 = -temp_f31;
    temp_f9 = *((f32 *) (((u8 *) ((f32 *) arg3_raw)) + 0));
    temp_f8 = *((f32 *) (((u8 *) ((f32 *) arg3_raw)) + 4));
    temp_f7 = *((f32 *) (((u8 *) ((f32 *) arg3_raw)) + 8));
    temp_f5_2 = temp_f9 * temp_f0_5;
    temp_f10 = (-(s_floatOne + var_f28)) * PSVECDotProduct((const Vec *) ((f32 *) (&sp[61])), (const Vec *) ((f32 *) arg3_raw));
    temp_f2_6 = sp[62] + (temp_f8 * temp_f0_5);
    temp_f31_2 = temp_f10 / ((var_f30 + var_f29) + temp_f27);
    temp_f9_2 = temp_f9 * temp_f31_2;
    temp_f8_2 = temp_f8 * temp_f31_2;
    temp_f7_2 = temp_f7 * temp_f31_2;
    sp[28] = temp_f9_2;
    temp_f4_3 = sp[61] + temp_f5_2;
    sp[29] = temp_f8_2;
    sp[30] = temp_f7_2;
    temp_f3_3 = *((f32 *) (((u8 *) arg0) + 0x14));
    temp_f1_4 = temp_f3_3 + (*((f32 *) (((u8 *) arg1) + 0x14)));
    sp[25] = temp_f4_3;
    sp[26] = temp_f2_6;
    temp_f28 = fltHalf * temp_f1_4;
    sp[27] = sp[63] + (temp_f7 * temp_f0_5);
    var_f1_2 = PSVECMag((const Vec *) ((f32 *) (&sp[25])));
    temp_cr0_gt = var_f1_2 > lbl_80562308;
    if (temp_cr0_gt != 0)
    {
      if (temp_cr0_gt != 0)
      {
      }
      else
      {
        var_f1_2 = lbl_80562308;
      }
      temp_f3_4 = s_floatOne / var_f1_2;
      temp_f2_7 = sp[25] * temp_f3_4;
      temp_f1_5 = sp[26] * temp_f3_4;
      sp[25] = temp_f2_7;
      sp[26] = temp_f1_5;
      sp[27] *= temp_f3_4;
      PSVECCrossProduct((const Vec *) ((f32 *) (&sp[55])), (const Vec *) ((f32 *) (&sp[25])), (Vec *) ((f32 *) (&sp[19])));
      PSVECCrossProduct((const Vec *) ((f32 *) (&sp[52])), (const Vec *) ((f32 *) (&sp[25])), (Vec *) ((f32 *) (&sp[16])));
      if (temp_r29 != NULL)
      {
        if (((f32 *) (&sp[13])) == ((f32 *) (&sp[19])))
        {
          sp[13] = (sp[21] * (*((f32 *) (((u8 *) temp_r29) + 0x160)))) + ((sp[19] * (*((f32 *) (((u8 *) temp_r29) + 0x148)))) + (sp[20] * (*((f32 *) (((u8 *) temp_r29) + 0x154)))));
          sp[14] = (sp[21] * (*((f32 *) (((u8 *) temp_r29) + 0x164)))) + ((sp[19] * (*((f32 *) (((u8 *) temp_r29) + 0x14C)))) + (sp[20] * (*((f32 *) (((u8 *) temp_r29) + 0x158)))));
          sp[15] = (sp[21] * (*((f32 *) (((u8 *) temp_r29) + 0x168)))) + ((sp[19] * (*((f32 *) (((u8 *) temp_r29) + 0x150)))) + (sp[20] * (*((f32 *) (((u8 *) temp_r29) + 0x15C)))));
        }
        else
        {
          sp[13] = (sp[21] * (*((f32 *) (((u8 *) temp_r29) + 0x160)))) + ((sp[19] * (*((f32 *) (((u8 *) temp_r29) + 0x148)))) + (sp[20] * (*((f32 *) (((u8 *) temp_r29) + 0x154)))));
          sp[14] = (sp[21] * (*((f32 *) (((u8 *) temp_r29) + 0x164)))) + ((sp[19] * (*((f32 *) (((u8 *) temp_r29) + 0x14C)))) + (sp[20] * (*((f32 *) (((u8 *) temp_r29) + 0x158)))));
          sp[15] = (sp[21] * (*((f32 *) (((u8 *) temp_r29) + 0x168)))) + ((sp[19] * (*((f32 *) (((u8 *) temp_r29) + 0x150)))) + (sp[20] * (*((f32 *) (((u8 *) temp_r29) + 0x15C)))));
        }
      }
      else
      {
        sp[13] = s_floatZero;
        sp[14] = s_floatZero;
        sp[15] = s_floatZero;
      }
      PSVECCrossProduct((const Vec *) ((f32 *) (&sp[13])), (const Vec *) ((f32 *) (&sp[55])), (Vec *) ((f32 *) (&sp[7])));
      if (temp_r28 != NULL)
      {
        if (((f32 *) (&sp[10])) == ((f32 *) (&sp[16])))
        {
          sp[10] = (sp[18] * (*((f32 *) (((u8 *) temp_r28) + 0x160)))) + ((sp[16] * (*((f32 *) (((u8 *) temp_r28) + 0x148)))) + (sp[17] * (*((f32 *) (((u8 *) temp_r28) + 0x154)))));
          sp[11] = (sp[18] * (*((f32 *) (((u8 *) temp_r28) + 0x164)))) + ((sp[16] * (*((f32 *) (((u8 *) temp_r28) + 0x14C)))) + (sp[17] * (*((f32 *) (((u8 *) temp_r28) + 0x158)))));
          sp[12] = (sp[18] * (*((f32 *) (((u8 *) temp_r28) + 0x168)))) + ((sp[16] * (*((f32 *) (((u8 *) temp_r28) + 0x150)))) + (sp[17] * (*((f32 *) (((u8 *) temp_r28) + 0x15C)))));
        }
        else
        {
          sp[10] = (sp[18] * (*((f32 *) (((u8 *) temp_r28) + 0x160)))) + ((sp[16] * (*((f32 *) (((u8 *) temp_r28) + 0x148)))) + (sp[17] * (*((f32 *) (((u8 *) temp_r28) + 0x154)))));
          sp[11] = (sp[18] * (*((f32 *) (((u8 *) temp_r28) + 0x164)))) + ((sp[16] * (*((f32 *) (((u8 *) temp_r28) + 0x14C)))) + (sp[17] * (*((f32 *) (((u8 *) temp_r28) + 0x158)))));
          sp[12] = (sp[18] * (*((f32 *) (((u8 *) temp_r28) + 0x168)))) + ((sp[16] * (*((f32 *) (((u8 *) temp_r28) + 0x150)))) + (((0, sp[17])) * (*((f32 *) (((u8 *) temp_r28) + 0x15C)))));
        }
      }
      else
      {
        sp[10] = s_floatZero;
        sp[11] = s_floatZero;
        sp[12] = s_floatZero;
      }
      PSVECCrossProduct((const Vec *) ((f32 *) (&sp[10])), (const Vec *) ((f32 *) (&sp[52])), (Vec *) ((f32 *) (&sp[4])));
      temp_f4_4 = sp[7] + sp[4];
      temp_f2_8 = sp[8] + sp[5];
      sp[22] = temp_f4_4;
      sp[23] = temp_f2_8;
      sp[24] = sp[9] + sp[6];
      temp_f27_2 = PSVECDotProduct((const Vec *) ((f32 *) (&sp[25])), (const Vec *) ((f32 *) (&sp[22])));
      var_f5 = (sNegOne * PSVECDotProduct((const Vec *) ((f32 *) (&sp[61])), (const Vec *) ((f32 *) (&sp[25])))) / ((var_f30 + var_f29) + temp_f27_2);
      temp_f0_6 = (f32) __fabsf(temp_f31_2 * temp_f28);
      if (temp_f0_6 < var_f5)
      {
        var_f5 = temp_f0_6;
      }
      temp_f0_7 = -temp_f0_6;
      if (var_f5 <= temp_f0_7)
      {
        var_f5 = temp_f0_7;
      }
      else
      {
      }
      sp[29] += sp[26] * var_f5;
      sp[28] += sp[25] * var_f5;
      sp[30] += sp[27] * var_f5;
    }
    temp_f27_3 = s_floatOne;
    if ((temp_r29 == NULL) == 0)
    {
      if ((temp_r29 == NULL) == 0)
      {
        temp_r4_2 = *((s32 *) (((u8 *) temp_r29) + 0x10));
        if (temp_r4_2 != 0x4E434152)
        {
          if (temp_r4_2 < 0x4E434152)
          {
            if (temp_r4_2 != 0x43415220)
            {
              if (temp_r4_2 < 0x43415220)
              {
                if (temp_r4_2 != 0x41434152)
                {
                  goto block_98;
                }
                goto block_97;
              }
              goto block_98;
            }
            goto block_97;
          }
          if (temp_r4_2 != 0x50434152)
          {
            goto block_98;
          }
          goto block_97;
        }
        block_97:
        var_r0_2 = 1;

      }
      else
      {
        block_98:
        var_r0_2 = 0;

      }
      if ((var_r0_2 != 0) && (((u32) (temp_r26 - 0x73)) <= 1U))
      {
        var_r4 = 1;
        if ((((s32) (*((u8 *) (((u8 *) temp_r29) + 0x25C8)))) == 0) && (!((((u32) 0) >> 0x1EU) & 1)))
        {
          var_r4 = 0;
        }
        if ((var_r4 != 0) || (temp_r26 == 0x74))
        {
          ;
          if (((PSVECDotProduct((const Vec *) ((f32 *) (&sp[28])), (const Vec *) ((f32 *) (&sp[28]))) == lbl_8056230C) && ((*((f32 *) (((u8 *) temp_r29) + 0x25D4))) > lbl_80562310)) && (((Fn80199894VTab30Getter *) arg1)->Get() != NULL))
          {
            temp_f1_6 = getLfoWaveVelocityScale(temp_r29);
            temp_f2_9 = sp[29] * temp_f1_6;
            temp_f3_5 = sp[28] * temp_f1_6;
            sp[28] = temp_f3_5;
            sp[29] = temp_f2_9;
            sp[30] *= temp_f1_6;
            temp_r3 = ((Fn80199894VTab30With *) arg1)->Get(temp_f2_9, temp_f3_5);
            temp_r27_2 = ((Fn80199894TempVTab *) temp_r3)->Get();
            cutTreeOnHit(temp_r3, *((s32 *) (((u8 *) temp_r29) + 0x1EC)));
            var_r4 = ((Fn80199894TempVTab *) temp_r3)->Get();
            temp_r30_2 = var_r4;
            if ((temp_r27_2 != 0) && (var_r4 == 0))
            {
              ((Fn80199894TempVTab *) temp_r3)->Set(temp_r27_2);
              hitSoeventTrigger((s32) (*((s32 *) (((u8 *) arg1) + 8))), (s32) ((f32 *) arg2_raw), (s32) temp_r29);
              ((Fn80199894TempVTab *) temp_r3)->Set(temp_r30_2);
            }
          }
        }
      }
    }
    ((Fn80199894VTab20 *) arg0)->Call(arg1, (f32 *) (&sp[28]), (f32 *) (&sp[76]), *((s32 *) (((u8 *) arg1) + 0x20)), (f32 *) arg2_raw, temp_r28, temp_f27_3);
    temp_f2_10 = sp[29] * sNegOne;
    temp_f3_6 = sp[28] * sNegOne;
    sp[28] = temp_f3_6;
    sp[29] = temp_f2_10;
    sp[30] *= sNegOne;
    ((Fn80199894VTab20Wide *) arg1)->Call(arg0, (f32 *) (&sp[28]), (f32 *) (&sp[73]), *((s32 *) (((u8 *) arg0) + 0x20)), (f32 *) arg2_raw, temp_r29, temp_f27_3, temp_f2_10, temp_f3_6, sNegOne);
    if (((void *) arg4_raw) != NULL)
    {
      fn_801B34DC((void *) arg4_raw, (s32) ((void *) arg5_raw), (Vec *) ((f32 *) arg2_raw), (Vec *) ((f32 *) (&sp[28])), (Vec *) ((f32 *) arg3_raw), (s32) (*((s32 *) (((u8 *) arg1) + 0x20))));
    }
    else
    {
      fn_801B34DC(arg0, (s32) arg1, (Vec *) ((f32 *) arg2_raw), (Vec *) ((f32 *) (&sp[28])), (Vec *) ((f32 *) arg3_raw), (s32) (*((s32 *) (((u8 *) arg1) + 0x20))));
    }
  }
  ((Fn80199894VTab1C *) arg0)->Call((f32 *) (&sp[70]), (f32 *) (&sp[76]), *((s32 *) (((u8 *) arg1) + 0x20)), temp_r28);
  temp_f2_11 = sp[70] * sNegOne;
  temp_f1_7 = sp[71] * sNegOne;
  sp[70] = temp_f2_11;
  sp[71] = temp_f1_7;
  sp[72] *= sNegOne;
  ((Fn80199894VTab1CWide *) arg1)->Call((f32 *) (&sp[70]), (f32 *) (&sp[73]), *((s32 *) (((u8 *) arg0) + 0x20)), temp_r29, temp_f1_7, temp_f2_11, sNegOne);
}
#pragma dont_inline reset
#pragma scheduling on
/* Return the shape's id: the 32-bit field at offset 8 (zeroed by the shape
 * constructors, passed to hitSoeventTrigger for sound events). */
extern "C" s32 getShapeId(void *shape) {
    return *(s32 *)((u8 *)shape + 8);
}

extern "C" void resolveContactCore(void*, void*, void*, void*, s32, s32, f32, f32, f32);
#pragma scheduling invalid_target
/* Contact-response wrapper for the core resolver resolveContactCore: forwards the shape
 * pair as-is when shapeA has a rigid body at +4 or flagA is set; otherwise swaps
 * the two shapes, flips the contact normal (x -1 into a stack temp) and swaps
 * flagA/flagB and floatA/floatB before resolving. */
extern "C" void resolveShapeContact(void *shapeA, void *shapeB, void *contactPoint,
                            Vec *normal, s32 flagA, s32 flagB,
                            f32 depth, f32 floatA, f32 floatB) {
    f32 savedFloatA = floatA;

    if (*(s32 *)((u8 *)shapeA + 4) != 0 || flagA != 0) {
        resolveContactCore(shapeA, shapeB, contactPoint, normal, flagA, flagB,
                    depth, savedFloatA, floatB);
    } else {
        register f32 x = normal->x;
        register f32 scale = sNegOne;
        register f32 sx = x * scale;
        register f32 sy = normal->y * scale;
        register f32 sz = normal->z * scale;
        Vec scaledNormal;
        scaledNormal.x = sx;
        scaledNormal.y = sy;
        scaledNormal.z = sz;
        resolveContactCore(shapeB, shapeA, contactPoint, &scaledNormal, flagB, flagA,
                    depth, floatB, savedFloatA);
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" s32 pushOutPointPair(void* arg0, void* arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0) {
    struct VtblObj {
        virtual void unused0() {}
        virtual void unused1() {}
        virtual void unused2() {}
        virtual void unused3() {}
        virtual void unused4() {}
        virtual void slot7(Vec *, s32, s32, s32) {}
        virtual void slot8(s32, Vec *, s32, s32, s32, s32, f32) {}
    };
    Vec d, dir, v20, delta, v8;
    f32 mag, rem, var4, ret, k, dy, dz;
    s32 obj;
    f32 temp;
    Vec* a = (Vec*)arg1;
    Vec* b = (Vec*)arg2;
    temp = -(b->y) + a->y;
    dy = temp;
    d.x = (a->x - b->x);
    dz = a->z - b->z;
    d.y = dy;
    d.z = dz;
    mag = PSVECMag(&d);
    obj = *(s32*)((u8*)arg0 + 4);
    if (mag > lbl_805622D4 && mag < farg0) {
        rem = farg0 - mag;
        dir.x = d.x * (s_floatOne / mag);
        dir.y = d.y * (s_floatOne / mag);
        dir.z = d.z * (s_floatOne / mag);
        velocityAtPoint(obj, &v20, arg2);
        k = rem * *(f32*)((u8*)arg0 + 0x10);
        PSVECDotProduct(&v20, &dir);
        delta.x = dir.x * k;
        delta.y = dir.y * k;
        delta.z = dir.z * k;
        ((VtblObj *)arg0)->slot7(&delta, arg2, arg3, 0);
        ret = computeContactImpulse((void*)(obj + 0x60), (f32*)&v20, (void*)(obj + 0x148), (f32*)arg2, (f32*)&dir, *(f32*)(obj + 0xD4), sShapeBeamWidth);
        if (ret > s_floatZero) {
            v8.x = dir.x * ret; v8.y = dir.y * ret; v8.z = dir.z * ret;
            var4 = lbl_805622D4;
            var4 = (var4 > rem) ? var4 : rem;
            ((VtblObj *)arg0)->slot8(arg4, &v8, arg2, arg3, 0, 0, var4);
            fn_801B34DC(arg0, 0, (Vec*)arg2, &v8, &dir, arg3);
        }
        return 1;
    }
    return 0;
}
#pragma pop
/* Forward a generated contact point into the contact solver pushOutPointPair, supplying the source's +0x34 vector and +0x24 range float alongside the forwarded args. */ extern "C" void dispatchContactPoint(void* source, s32 point, s32 type, s32 vehicle) {
    /* Forward a generated SPHR collision point to pushOutPointPair, supplying the
     * source's +0x34 vector and +0x24 float alongside the three forwarded args. */
    pushOutPointPair(source, (u8*)source + 0x34, point, type, vehicle, *(f32*)((u8*)source + 0x24));
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
extern "C" s32 resolveSphereOverlap(void *obj, void *pos, void *other, void *otherPos, s32 a, s32 b, f32 radius, f32 otherRadius) {
    Vec delta, normal, point;
    Vec *p = (Vec *)pos;
    Vec *q = (Vec *)otherPos;
    f32 dx = p->x - q->x;
    f32 dy = p->y - q->y;
    f32 dz = p->z - q->z;
    f64 absdx = __fabs((f64)dx);
    delta.y = dy;
    f32 adx = (f32)absdx;
    delta.z = dz;
    f32 sum = radius + otherRadius;
    delta.x = dx;
    s32 result = 0;
    if (adx < sum && (f32)__fabs((f64)dz) < sum && (f32)__fabs((f64)dy) < sum) {
        f32 length = PSVECMag(&delta);
        if (!((f32)__fabs((f64)length) <= s_floatEpsilon)) {
            f32 depth = otherRadius + (-length + radius);
            if (depth > s_floatZero) {
                f32 scale = s_floatOne / length;
                f32 nz, ny, nx;
                nx = delta.x * scale;
                ny = delta.y * scale;
                nz = delta.z * scale;
                normal.x = nx;
                normal.z = nz;
                normal.y = ny * lbl_80562300;
                PSVECNormalize(&normal, &normal);
                f32 distance = lbl_80562318 * (radius + length - otherRadius);
                f32 px = p->x + normal.x * distance;
                f32 py = p->y + normal.y * distance;
                f32 pz = p->z + normal.z * distance;
                point.x = px;
                point.y = py;
                point.z = pz;
                if (*(s32 *)((u8 *)obj + 4)) {
                    resolveShapeContact(obj, other, &point, &normal, a, b, depth, s_floatZero, s_floatZero);
                } else {
                    normal.x *= sNegOne;
                    normal.y *= sNegOne;
                    normal.z *= sNegOne;
                    do { resolveShapeContact(other, obj, &point, &normal, a, b, depth, s_floatZero, s_floatZero); } while (0);
                }
                result = 1;
            }
        }
    }
    return result;
}
static inline f32 fn_8019AC44_max(f32 a, f32 b) {
    if (a <= b) return b;
    return a;
}

extern "C" void probeShapeContact(void* arg0, void* arg1, void* arg2, f32 farg0) {
    struct VtblObj {
        virtual void unused0() {}
        virtual void unused1() {}
        virtual void unused2() {}
        virtual void unused3() {}
        virtual void unused4() {}
        virtual void slot7(Vec*, Vec*, s32, s32) {}
        virtual void slot8(s32, Vec*, Vec*, s32, s32, s32, f32) {}
    };
    Vec work[64]; s32 count, sp8; Vec p70,p64,delta,p4c,p40,p34,p28,p1c,p10;
    f32 dot,mag,limit,scale,varf1,f31,dx,dy,dz,tx,ty,tz,ux,uy,uz,vx,vy,vz,px,py,pz; void* body=*(void**)((u8*)arg0+4);
    if (trackMesh!=0) { count=0x40; queryMeshPointsNear((s32)trackMesh,arg1,work,&count,0,farg0); Vec *wp = work; for(s32 i=0;i<count;wp++,++i) pushOutPointPair(arg0,arg1,(s32)wp,0x6e,0,farg0); }
    if (probeContactTwice((u8*)body+0x6c,arg1,&p70,(s32)&p64,(s32)&sp8,farg0)!=0) {
        dx=((Vec*)arg1)->x-p70.x; dy=((Vec*)arg1)->y-p70.y; dz=((Vec*)arg1)->z-p70.z; delta.x=dx; delta.y=dy; delta.z=dz;
        dot=PSVECDotProduct(&p64,&delta); f31=farg0-dot; velocityAtPoint((s32)body,&p4c,(s32)&p70);
        farg0=f31* *(f32*)((u8*)arg0+0x10); dot=-PSVECDotProduct(&p4c,&p64);
        px=p64.x; pz=p64.z; py=p64.y;
        tx = px * farg0;
        ux = p4c.x + px * dot;
        uy = p4c.y + py * dot;
        uz = p4c.z + pz * dot;
        ty = py * farg0;
        p40.x = tx;
        tz = pz * farg0;
        p40.y = ty;
        vx = ux * lbl_8056231C;
        p34.x = ux;
        vy = uy * lbl_8056231C;
        p40.z = tz;
        vz = uz * lbl_8056231C;
        p34.y = uy; p34.z = uz;
        ((Vec*)arg2)->x+=vx; ((Vec*)arg2)->y+=vy; ((Vec*)arg2)->z+=vz;
        mag=PSVECMag((Vec*)arg2); if(mag>lbl_80562320){scale=lbl_80562320/mag;((Vec*)arg2)->x*=scale;((Vec*)arg2)->y*=scale;((Vec*)arg2)->z*=scale;}
        p28.x=p34.x*lbl_80562324; p28.y=p34.y*lbl_80562324; p28.z=p34.z*lbl_80562324;
        limit=lbl_80562328* *(f32*)((u8*)body+0xd4); p28.x+=((Vec*)arg2)->x*limit; p28.y+=((Vec*)arg2)->y*limit; p28.z+=((Vec*)arg2)->z*limit;
        mag=PSVECMag(&p28); scale=farg0* *(f32*)((u8*)arg0+0x14); scale = (scale > lbl_80562320) ? scale : lbl_80562320;
        if(mag>scale){limit=scale/mag;p28.x*=limit;p28.y*=limit;p28.z*=limit;}
        p40.x+=p28.x;p40.y+=p28.y;p40.z+=p28.z;
        dot=farg0*-PSVECDotProduct((Vec*)((u8*)body+0x124),&p64)*sParallelAxisEpsilon;
        p1c.x=p64.x*dot;p1c.y=p64.y*dot;p1c.z=p64.z*dot;
        applySpinImpulse(body,&p1c);
        ((VtblObj*)arg0)->slot7(&p40,&p70,sp8,0);
        scale=lbl_80562330*computeContactImpulse((u8*)body+0x60,(f32*)&p4c,(void*)((u8*)body+0x148),(f32*)&p70,(f32*)&p64,*(f32*)((u8*)body+0xd4),s_floatZero);
        if(scale>s_floatZero){
            p10.x=p64.x*scale;p10.y=p64.y*scale;p10.z=p64.z*scale;
            varf1=lbl_805622D4; varf1 = (varf1 > f31) ? varf1 : f31;
            ((VtblObj*)arg0)->slot8(0,&p10,&p70,sp8,0,0,varf1);
            fn_801B34DC(arg0,0,&p70,&p10,&p64,sp8);
        }
    } else {f32 s=s_floatZero;((Vec*)arg2)->x=s;((Vec*)arg2)->y=s;((Vec*)arg2)->z=s;}
}
#pragma pop

extern "C" s32 resolveSphereOverlap(void*, void*, void*, void*, s32, s32, f32, f32);
void resolveSphereContact(void* shapeA, void* shapeB, s32 flagA, s32 flagB) {
    /* Sphere/sphere collision wrapper: run resolveSphereOverlap on the two collision shapes'
       world positions (+0x34) and collision radii (+0x24). */
    f32 radiusB = *(f32*)((u8*)shapeB + 0x24);
    typedef s32 (*ResolveSpheresFn)(void*, void*, void*, void*, s32, s32, void*, f32, f32);
    ((ResolveSpheresFn)resolveSphereOverlap)(shapeA, (u8*)shapeA + 0x34, shapeB, (u8*)shapeB + 0x34, flagA, flagB, shapeB, *(f32*)((u8*)shapeA + 0x24), radiusB);
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" s32 fn_8019B08C(void *arg0, const Vec *arg1, void *arg2, f32 farg0)
{
  void *objA = arg0;
  const Vec *point = arg1;
  void *objB = arg2;
  f32 *m = *((f32 **) (((u8 *) objB) + 0xC));
  Vec local;
  volatile Vec v_px;
  volatile Vec v_mx;
  Vec tmp;
  Vec worldPoint;
  Vec worldNormal;
  Vec normal;
  Vec copy;
  volatile Vec v_pz;
  volatile Vec v_py;
  volatile Vec v_mz;
  volatile Vec v_my;
  f32 dx = point->x - m[9];
  f32 dy = point->y - m[10];
  f32 dz = point->z - m[11];
  local.z = (dz * m[8]) + ((dx * m[6]) + (dy * m[7]));
  local.x = (dz * m[2]) + ((dx * m[0]) + (dy * m[1]));
  local.y = (dz * m[5]) + ((dx * m[3]) + (dy * m[4]));
  f32 halfHeight = *((f32 *) (((u8 *) objB) + 0x28));
  if ((local.z < halfHeight) && (local.z > (-halfHeight)))
  {
    f32 mag = (f32) mslSqrt((local.x * local.x) + (local.y * local.y));
    f64 temp;
    temp = (f64) mag;
    if (!(((f32) __fabs(temp)) <= s_floatEpsilon))
    {
      f32 radius = *((f32 *) (((u8 *) objB) + 0x24));
      f32 depth = farg0 + ((-mag) + radius);
      if (depth > s_floatZero)
      {
        f32 mx = m[9];
        f32 my = m[10];
        f32 mz = m[11];
        tmp.x = local.x;
        tmp.y = local.y;
        tmp.z = s_floatZero;
        f32 py = point->y;
        f32 pz = point->z;
        f32 px = point->x;
        f32 scale = (*((f32 *) (((u8 *) objB) + 0x24)) - depth) / mag;
        v_py.y = py;
        v_pz.z = pz;
        tmp.z = local.z;
        v_px.x = px;
        v_mx.x = mx;
        v_my.y = my;
        v_mz.z = mz;
        tmp.x = local.x * scale;
        tmp.y = local.y * scale;
        {
          f32 *dst = &worldPoint.x;
          f32 *src = &tmp.x;
          f32 *mw = *((f32 **) (((u8 *) objB) + 0xC));
          if (src == dst)
          {
            f32 m3, y, m4, m5, m0, x, m1, m2, m6, z, m7, m8;
            m3 = mw[3];
            y = src[1];
            m4 = mw[4];
            m5 = mw[5];
            m0 = mw[0];
            x = src[0];
            m1 = mw[1];
            m2 = mw[2];
            m6 = mw[6];
            z = src[2];
            m7 = mw[7];
            m8 = mw[8];
            dst[0] = (z * m6) + ((x * m0) + (y * m3));
            dst[1] = (z * m7) + ((x * m1) + (y * m4));
            dst[2] = (z * m8) + ((x * m2) + (y * m5));
          }
          else
          {
            {
              f32 m3 = mw[3], m0 = mw[0], m6 = mw[6];
              dst[0] = (src[2] * m6) + ((src[0] * m0) + (src[1] * m3));
            }
            {
              f32 m4 = mw[4], m1 = mw[1], m7 = mw[7];
              dst[1] = (src[2] * m7) + ((src[0] * m1) + (src[1] * m4));
            }
            {
              f32 m5 = mw[5], m2 = mw[2], m8 = mw[8];
              dst[2] = (src[2] * m8) + ((src[0] * m2) + (src[1] * m5));
            }
          }
          dst[0] += mw[9];
          dst[1] += mw[10];
          dst[2] += mw[11];
        }
        normal.x = local.x;
        normal.y = local.y;
        normal.z = s_floatZero;
        PSVECNormalize(&normal, &normal);
        {
          f32 *dst = &worldNormal.x;
          f32 *src = &normal.x;
          f32 *mm = *((f32 **) (((u8 *) objB) + 0xC));
          if (src == dst)
          {
            f32 m3, y, m4, m5, m0, x, m1, m2, m6, z, m7, m8;
            m3 = mm[3];
            y = src[1];
            m4 = mm[4];
            m5 = mm[5];
            m0 = mm[0];
            x = src[0];
            m1 = mm[1];
            m2 = mm[2];
            m6 = mm[6];
            z = src[2];
            m7 = mm[7];
            m8 = mm[8];
            dst[0] = (z * m6) + ((x * m0) + (y * m3));
            dst[1] = (z * m7) + ((x * m1) + (y * m4));
            dst[2] = (z * m8) + ((x * m2) + (y * m5));
          }
          else
          {
            {
              f32 m3 = mm[3], m0 = mm[0], m6 = mm[6];
              dst[0] = (src[2] * m6) + ((src[0] * m0) + (src[1] * m3));
            }
            {
              f32 m4 = mm[4], m1 = mm[1], m7 = mm[7];
              dst[1] = (src[2] * m7) + ((src[0] * m1) + (src[1] * m4));
            }
            {
              f32 m5 = mm[5], m2 = mm[2], m8 = mm[8];
              dst[2] = (src[2] * m8) + ((src[0] * m2) + (src[1] * m5));
            }
          }
        }
        copy.x = worldNormal.x;
        copy.y = worldNormal.y;
        copy.z = worldNormal.z;
        resolveShapeContact(objA, objB, &worldPoint, &copy, 0, 0, depth, s_floatZero, s_floatZero);
        return 1;
      }
    }
  }
  return 0;
}
#pragma pop
extern "C" void Abend_Log(const char *, ...);
extern f32 lbl_805622D8, lbl_80562300, lbl_80562334, lbl_80562338, lbl_8056233C;
extern char lbl_80333448[];
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
#pragma ppc_psq_save off
extern "C" s32 fn_8019B4D8(void *arg0, void *arg1, void *arg2, s32 arg3, f32 farg0) {
    char *dbg = lbl_80333448;
    f32 *matrix = (f32 *)((VTab1A1E7C *)arg1)->Call();
    f32 m[12];
    Vec local;
    Vec point;
    Vec d;
    Vec vel;
    Vec q;
    Vec n;
    {
        s32 *mw = (s32 *)m;
        s32 *src = (s32 *)matrix;
        mw[0] = src[0]; mw[1] = src[1]; mw[2] = src[2]; mw[3] = src[3];
        mw[4] = src[4]; mw[5] = src[5]; mw[6] = src[6]; mw[7] = src[7];
        mw[8] = src[8]; mw[9] = src[9]; mw[10] = src[10]; mw[11] = src[11];
    }
    {
        f32 dx = *(f32 *)arg2 - m[9];
        f32 dy = *(f32 *)((u8 *)arg2 + 4) - m[10];
        f32 dz = *(f32 *)((u8 *)arg2 + 8) - m[11];
        local.x = (dz * m[2]) + ((dx * m[0]) + (dy * m[1]));
        local.y = (dz * m[5]) + ((dx * m[3]) + (dy * m[4]));
        local.z = (dz * m[8]) + ((dx * m[6]) + (dy * m[7]));
    }
    if (arg3 != 0) {
        Abend_Log(dbg, local.x, local.y, local.z, *(f32 *)((u8 *)arg1 + 0x24), *(f32 *)((u8 *)arg1 + 0x28), *(f32 *)((u8 *)arg1 + 0x2c));
    }
    {
        f32 hi = *(f32 *)((u8 *)arg1 + 0x24);
        f32 lo = -hi;
        f32 v = (hi < local.x) ? hi : local.x;
        local.x = (v > lo) ? v : lo;
        hi = *(f32 *)((u8 *)arg1 + 0x28);
        lo = -hi;
        v = (hi < local.y) ? hi : local.y;
        local.y = (v > lo) ? v : lo;
        hi = *(f32 *)((u8 *)arg1 + 0x2c);
        lo = -hi;
        v = (hi < local.z) ? hi : local.z;
        local.z = (v > lo) ? v : lo;
    }
    {
        f32 *src = &local.x;
        f32 *dst = &point.x;
        if (dst == src) {
            f32 p0 = src[1] * m[3];
            f32 p1 = src[1] * m[4];
            f32 p5 = src[1] * m[5];
            f32 p6 = src[2] * m[6];
            f32 p2 = src[0] * m[0];
            f32 p3 = src[0] * m[1];
            f32 p4 = src[0] * m[2];
            f32 p7 = src[2] * m[7];
            f32 p8 = src[2] * m[8];
            f32 rx = p6 + (p2 + p0);
            f32 ry = p7 + (p3 + p1);
            f32 rz = p8 + (p4 + p5);
            dst[0] = rx; dst[1] = ry; dst[2] = rz;
        } else {
            f32 p0 = src[1] * m[3];
            f32 p1 = src[1] * m[4];
            f32 p5 = src[1] * m[5];
            f32 p6 = src[2] * m[6];
            f32 p2 = src[0] * m[0];
            f32 p3 = src[0] * m[1];
            f32 p4 = src[0] * m[2];
            f32 p7 = src[2] * m[7];
            f32 p8 = src[2] * m[8];
            f32 rx = p6 + (p2 + p0);
            f32 ry = p7 + (p3 + p1);
            f32 rz = p8 + (p4 + p5);
            dst[0] = rx; dst[1] = ry; dst[2] = rz;
        }
        {
            f32 px = point.x + m[9];
            f32 py = point.y + m[10];
            f32 pz = point.z + m[11];
            f32 dx = px - *(f32 *)arg2;
            f32 dy = py - *(f32 *)((u8 *)arg2 + 4);
            f32 dz = pz - *(f32 *)((u8 *)arg2 + 8);
            point.x = px;
            point.y = py;
            point.z = pz;
            d.x = dx;
            d.y = dy;
            d.z = dz;
        }
    }
    f32 f30 = (f32)mslSqrt(PSVECDotProduct(&d, &d));
    f32 f31 = lbl_80562300 + (-f30 + farg0);
    if (f30 < lbl_805622D8) {
        if (arg3 != 0) Abend_Log(dbg + 0x28, f30);
        void *r26 = *(void **)((u8 *)arg1 + 4);
        if (r26 != 0) {
            d.x = *(f32 *)((u8 *)r26 + 0x118) * sNegOne;
            d.y = *(f32 *)((u8 *)r26 + 0x11C) * sNegOne;
            d.z = *(f32 *)((u8 *)r26 + 0x120) * sNegOne;
            f30 = PSVECMag(&d);
            if (arg3 != 0) Abend_Log(dbg + 0x58, f30);
            if (f30 < lbl_80562334) {
                if (arg3 != 0) Abend_Log(dbg + 0x6C);
                return 0;
            }
            f31 = lbl_80562338;
            if (f30 < lbl_805622D8) return 0;
        } else if (r26 != 0) {
            Abend_Panic(dbg + 0x78);
            velocityAtPoint((s32)r26, &vel, (s32)arg2);
            {
                f32 px = *(f32 *)arg2 + vel.x * lbl_8056233C;
                f32 py = *(f32 *)((u8 *)arg2 + 4) + vel.y * lbl_8056233C;
                f32 pz = *(f32 *)((u8 *)arg2 + 8) + vel.z * lbl_8056233C;
                f32 ex = px - m[9];
                f32 ey = py - m[10];
                f32 ez = pz - m[11];
                point.x = px;
                point.y = py;
                point.z = pz;
                local.x = (ez * m[2]) + ((ex * m[0]) + (ey * m[1]));
                local.y = (ez * m[5]) + ((ex * m[3]) + (ey * m[4]));
                local.z = (ez * m[8]) + ((ex * m[6]) + (ey * m[7]));
            }
            if (arg3 != 0) {
                Abend_Log(dbg, local.x, local.y, local.z, *(f32 *)((u8 *)arg1 + 0x24), *(f32 *)((u8 *)arg1 + 0x28), *(f32 *)((u8 *)arg1 + 0x2c));
            }
            {
                f32 hi = *(f32 *)((u8 *)arg1 + 0x24);
                f32 lo = -hi;
                f32 v = (hi < local.x) ? hi : local.x;
                local.x = (v > lo) ? v : lo;
                hi = *(f32 *)((u8 *)arg1 + 0x28);
                lo = -hi;
                v = (hi < local.y) ? hi : local.y;
                local.y = (v > lo) ? v : lo;
                hi = *(f32 *)((u8 *)arg1 + 0x2c);
                lo = -hi;
                v = (hi < local.z) ? hi : local.z;
                local.z = (v > lo) ? v : lo;
            }
            {
                f32 *src = &local.x;
                f32 *dst = &q.x;
                if (dst == src) {
                    f32 p0 = src[1] * m[3];
                    f32 p1 = src[1] * m[4];
                    f32 p5 = src[1] * m[5];
                    f32 p6 = src[2] * m[6];
                    f32 p2 = src[0] * m[0];
                    f32 p3 = src[0] * m[1];
                    f32 p4 = src[0] * m[2];
                    f32 p7 = src[2] * m[7];
                    f32 p8 = src[2] * m[8];
                    f32 rx = p6 + (p2 + p0);
                    f32 ry = p7 + (p3 + p1);
                    f32 rz = p8 + (p4 + p5);
                    dst[0] = rx; dst[1] = ry; dst[2] = rz;
                } else {
                    f32 p0 = src[1] * m[3];
                    f32 p1 = src[1] * m[4];
                    f32 p5 = src[1] * m[5];
                    f32 p6 = src[2] * m[6];
                    f32 p2 = src[0] * m[0];
                    f32 p3 = src[0] * m[1];
                    f32 p4 = src[0] * m[2];
                    f32 p7 = src[2] * m[7];
                    f32 p8 = src[2] * m[8];
                    f32 rx = p6 + (p2 + p0);
                    f32 ry = p7 + (p3 + p1);
                    f32 rz = p8 + (p4 + p5);
                    dst[0] = rx; dst[1] = ry; dst[2] = rz;
                }
                q.x += m[9];
                q.y += m[10];
                q.z += m[11];
            }
            if (arg3 != 0) Abend_Log(dbg + 0xB8, q.x, q.y, q.z);
            {
                f32 dx = q.x - *(f32 *)arg2;
                f32 dy = q.y - *(f32 *)((u8 *)arg2 + 4);
                f32 dz = q.z - *(f32 *)((u8 *)arg2 + 8);
                d.x = dx;
                d.y = dy;
                d.z = dz;
            }
            f30 = PSVECMag(&d);
            if (f30 < lbl_805622D8) {
                if (arg3 != 0) Abend_Log(dbg + 0xD4, f30);
                return 0;
            }
            f31 = lbl_80562338;
        } else {
            return 0;
        }
    }
    if (f31 > s_floatZero) {
        f32 inv = sNegOne / f30;
        n.x = d.x * inv;
        n.y = d.y * inv;
        n.z = d.z * inv;
        if (arg3 != 0) {
            Abend_Log(dbg + 0x108, arg0, arg1, *(s32 *)((u8 *)arg0 + 0x20));
            f32 *t4 = *(f32 **)((u8 *)arg0 + 0xC);
            Abend_Log(dbg + 0x12C, t4[9], t4[10], t4[11]);
            Abend_Log(dbg + 0x138, f31);
        }
        resolveShapeContact(arg0, arg1, &point, &n, 0, 0, f31, s_floatZero, s_floatZero);
        if (arg3 != 0) Abend_Log(dbg + 0x144);
        return 1;
    }
    if (arg3 != 0) Abend_Log(dbg + 0x16C, f31);
    return 0;
}
#pragma pop
/* Return the shape matrix pointer stored at offset 0xC of a collision shape object. */
extern "C" s32 getShapeMatrix(void *obj) {
    return ((s32 *)obj)[0xC / 4];
}

extern f32 lbl_80562340, lbl_80562344, lbl_8055A4C0;
extern "C" f32 PSVECSquareDistance(const Vec *, const Vec *);
extern "C" s32 fn_8019BD54(void *arg0, void *arg1, s32 arg2_raw, s32 arg3_raw) {
    const f32 *arg2 = (const f32 *)arg2_raw;
    const f32 *arg3 = (const f32 *)arg3_raw;
    f32 mat[12];
    Vec center;
    Vec worldPt;
    Vec localPt;
    Vec spherePos;
    Vec velA;
    Vec velB;
    Vec relVel;
    Vec prevPos;
    Vec toBox;
    Vec delta;
    Vec normal;
    Vec offset;
    f32 distSq;
    f32 sumR;

    if (arg2 == NULL) {
        const f32 *m = (const f32 *)((Fn8019EA7CDispatch *)arg1)->Get();
        distSq = PSVECSquareDistance((const Vec *)((u8 *)arg0 + 0x34), (const Vec *)(m + 9));
    } else {
        const f32 *m = (const f32 *)((Fn8019EA7CDispatch *)arg1)->Get();
        f32 *dst = &center.x;
        if (dst == arg2) {
            f32 p0 = arg2[1] * m[3];
            f32 p1 = arg2[1] * m[4];
            f32 p5 = arg2[1] * m[5];
            f32 p6 = arg2[2] * m[6];
            f32 p2 = arg2[0] * m[0];
            f32 p3 = arg2[0] * m[1];
            f32 p4 = arg2[0] * m[2];
            f32 p7 = arg2[2] * m[7];
            f32 p8 = arg2[2] * m[8];
            f32 rx = p6 + (p2 + p0);
            f32 ry = p7 + (p3 + p1);
            f32 rz = p8 + (p4 + p5);
            dst[0] = rx; dst[1] = ry; dst[2] = rz;
        } else {
            {
                f32 m3 = m[3], m0 = m[0], m6 = m[6];
                dst[0] = (arg2[2] * m6) + ((arg2[0] * m0) + (arg2[1] * m3));
            }
            {
                f32 m4 = m[4], m1 = m[1], m7 = m[7];
                dst[1] = (arg2[2] * m7) + ((arg2[0] * m1) + (arg2[1] * m4));
            }
            {
                f32 m5 = m[5], m2 = m[2], m8 = m[8];
                dst[2] = (arg2[2] * m8) + ((arg2[0] * m2) + (arg2[1] * m5));
            }
        }
        center.x += m[9];
        center.y += m[10];
        center.z += m[11];
        distSq = PSVECSquareDistance((const Vec *)((u8 *)arg0 + 0x34), &center);
    }

    sumR = *(f32 *)((u8 *)arg0 + 0x24) + *(f32 *)((u8 *)arg1 + 0x30);
    if (distSq > sumR * sumR) {
        return 0;
    }

    {
        const s32 *src = (const s32 *)((Fn8019EA7CDispatch *)arg1)->Get();
        s32 *dst = (s32 *)mat;
        dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; dst[3] = src[3];
        dst[4] = src[4]; dst[5] = src[5]; dst[6] = src[6]; dst[7] = src[7];
        dst[8] = src[8]; dst[9] = src[9]; dst[10] = src[10]; dst[11] = src[11];
    }
    if (arg2 != NULL) {
        f32 *dst = &offset.x;
        if (dst == arg2) {
            f32 p0 = arg2[1] * mat[3];
            f32 p1 = arg2[1] * mat[4];
            f32 p5 = arg2[1] * mat[5];
            f32 p6 = arg2[2] * mat[6];
            f32 p2 = arg2[0] * mat[0];
            f32 p3 = arg2[0] * mat[1];
            f32 p4 = arg2[0] * mat[2];
            f32 p7 = arg2[2] * mat[7];
            f32 p8 = arg2[2] * mat[8];
            f32 rx = p6 + (p2 + p0);
            f32 ry = p7 + (p3 + p1);
            f32 rz = p8 + (p4 + p5);
            dst[0] = rx; dst[1] = ry; dst[2] = rz;
        } else {
            {
                f32 m3 = mat[3], m0 = mat[0], m6 = mat[6];
                dst[0] = (arg2[2] * m6) + ((arg2[0] * m0) + (arg2[1] * m3));
            }
            {
                f32 m4 = mat[4], m1 = mat[1], m7 = mat[7];
                dst[1] = (arg2[2] * m7) + ((arg2[0] * m1) + (arg2[1] * m4));
            }
            {
                f32 m5 = mat[5], m2 = mat[2], m8 = mat[8];
                dst[2] = (arg2[2] * m8) + ((arg2[0] * m2) + (arg2[1] * m5));
            }
        }
        mat[9] += offset.x;
        mat[10] += offset.y;
        mat[11] += offset.z;
    }

    void *bodyA = *(void **)((u8 *)arg0 + 4);
    void *bodyB = *(void **)((u8 *)arg1 + 4);
    u32 inside = 0;

    spherePos.x = ((f32 *)arg0)[0x34 / 4];
    spherePos.y = ((f32 *)arg0)[0x38 / 4];
    spherePos.z = ((f32 *)arg0)[0x3C / 4];
    {
        f32 dx = spherePos.x - mat[9];
        f32 dy = spherePos.y - mat[10];
        f32 dz = spherePos.z - mat[11];
        localPt.x = dz * mat[2] + (dx * mat[0] + dy * mat[1]);
        localPt.y = dz * mat[5] + (dx * mat[3] + dy * mat[4]);
        localPt.z = dz * mat[8] + (dx * mat[6] + dy * mat[7]);
    }

    if (arg3 == NULL || (localPt.x * arg3[0]) > s_floatZero || (f32)__fabs(arg3[1]) > *(f32 *)((u8 *)arg1 + 0x28)) {
        f32 ex = *(f32 *)((u8 *)arg1 + 0x24);
        if (localPt.x > ex) {
            localPt.x = ex;
        } else if (localPt.x < -ex) {
            localPt.x = -ex;
        } else {
            inside |= 1;
        }
    }

    {
        f32 ey = *(f32 *)((u8 *)arg1 + 0x28);
        if (localPt.y > ey) {
            localPt.y = ey;
        } else if (localPt.y < -ey) {
            localPt.y = -ey;
        } else {
            inside |= 2;
        }
    }

    {
        s32 flags = *(s32 *)((u8 *)arg1 + 0x34);
        if ((flags & 1) && localPt.z > *(f32 *)((u8 *)arg1 + 0x2C)) {
            return 0;
        }
        if ((flags & 2) && localPt.z < -*(f32 *)((u8 *)arg1 + 0x2C)) {
            return 0;
        }
    }

    {
        f32 ez = *(f32 *)((u8 *)arg1 + 0x2C);
        if (localPt.z > ez) {
            localPt.z = ez;
        } else if (localPt.z < -ez) {
            localPt.z = -ez;
        } else {
            inside |= 4;
        }
    }

    if (inside == 7) {
        if (bodyA != NULL) {
            velocityAtPoint((s32)bodyA, &velA, (s32)&spherePos);
        } else {
            velA.x = s_floatZero;
            velA.y = s_floatZero;
            velA.z = s_floatZero;
        }
        if (bodyB != NULL) {
            velocityAtPoint((s32)bodyB, &velB, (s32)&spherePos);
        } else {
            velB.x = s_floatZero;
            velB.y = s_floatZero;
            velB.z = s_floatZero;
        }
        relVel.x = velA.x - velB.x;
        relVel.y = velA.y - velB.y;
        relVel.z = velA.z - velB.z;
        prevPos.x = spherePos.x + relVel.x * lbl_80562340;
        prevPos.y = spherePos.y + relVel.y * lbl_80562340;
        prevPos.z = spherePos.z + relVel.z * lbl_80562340;
        toBox.x = mat[9] - spherePos.x;
        toBox.y = mat[10] - spherePos.y;
        toBox.z = mat[11] - spherePos.z;
        if (PSVECDotProduct(&toBox, &relVel) > lbl_805622D4) {
            f32 dx = prevPos.x - mat[9];
            f32 dy = prevPos.y - mat[10];
            f32 dz = prevPos.z - mat[11];
            localPt.x = dz * mat[2] + (dx * mat[0] + dy * mat[1]);
            localPt.y = dz * mat[5] + (dx * mat[3] + dy * mat[4]);
            localPt.z = dz * mat[8] + (dx * mat[6] + dy * mat[7]);
        }
    }

    {
        f32 *dst = &worldPt.x;
        const f32 *src = &localPt.x;
        if (dst == src) {
            f32 p0 = src[1] * mat[3];
            f32 p1 = src[1] * mat[4];
            f32 p5 = src[1] * mat[5];
            f32 p6 = src[2] * mat[6];
            f32 p2 = src[0] * mat[0];
            f32 p3 = src[0] * mat[1];
            f32 p4 = src[0] * mat[2];
            f32 p7 = src[2] * mat[7];
            f32 p8 = src[2] * mat[8];
            f32 rx = p6 + (p2 + p0);
            f32 ry = p7 + (p3 + p1);
            f32 rz = p8 + (p4 + p5);
            dst[0] = rx; dst[1] = ry; dst[2] = rz;
        } else {
            f32 p0 = src[1] * mat[3];
            f32 p1 = src[1] * mat[4];
            f32 p5 = src[1] * mat[5];
            f32 p6 = src[2] * mat[6];
            f32 p2 = src[0] * mat[0];
            f32 p3 = src[0] * mat[1];
            f32 p4 = src[0] * mat[2];
            f32 p7 = src[2] * mat[7];
            f32 p8 = src[2] * mat[8];
            f32 rx = p6 + (p2 + p0);
            f32 ry = p7 + (p3 + p1);
            f32 rz = p8 + (p4 + p5);
            dst[0] = rx; dst[1] = ry; dst[2] = rz;
        }
        worldPt.x += mat[9];
        worldPt.y += mat[10];
        worldPt.z += mat[11];
    }

    delta.x = worldPt.x - spherePos.x;
    delta.y = worldPt.y - spherePos.y;
    delta.z = worldPt.z - spherePos.z;
    f32 dist = (f32)mslSqrt(PSVECDotProduct(&delta, &delta));
    if (dist < lbl_80562308) {
        return 0;
    }

    f32 pen = lbl_80562300 + (-dist + *(f32 *)((u8 *)arg0 + 0x24));
    if (pen > s_floatZero) {
        f32 inv = sNegOne / dist;
        f32 f30 = s_floatZero;
        f32 f29 = s_floatZero;
        normal.x = delta.x * inv;
        normal.y = delta.y * inv;
        normal.z = delta.z * inv;

        if (bodyB != NULL && bodyA != NULL) {
            s32 f1 = *(s32 *)((u8 *)arg1 + 0x1C);
            s32 f0 = *(s32 *)((u8 *)arg0 + 0x1C);
            s32 mask = (-(s32)(((u32)~(f1 ^ f0) >> 2U) & 1U) & 2) | 1;
            s32 b1 = (f1 & mask) != 0;
            s32 b0 = (f0 & mask) != 0;
            if (b1) {
                s32 okA;
                if (bodyA == NULL) goto carA_false;
                switch (*(s32 *)((u8 *)bodyA + 0x10)) {
                case 0x4E434152:
                case 0x43415220:
                case 0x41434152:
                case 0x50434152:
                    okA = 1;
                    break;
                default:
                carA_false:
                    okA = 0;
                    break;
                }
                if (okA != 0) goto car_hit;
            }
            if (b0) {
                s32 okB;
                if (bodyB == NULL) goto carB_false;
                switch (*(s32 *)((u8 *)bodyB + 0x10)) {
                case 0x4E434152:
                case 0x43415220:
                case 0x41434152:
                case 0x50434152:
                    okB = 1;
                    break;
                default:
                carB_false:
                    okB = 0;
                    break;
                }
                if (okB != 0) {
                car_hit:
                    f32 scale = lbl_8055A4C0;
                    f32 t = lbl_80562344 * (PSVECDotProduct((const Vec *)((u8 *)bodyA + 0x54), (const Vec *)((u8 *)bodyB + 0x54)) - fltHalf);
                    f32 clamped = (s_floatOne < t) ? s_floatOne : t;
                    clamped = (clamped > s_floatZero) ? clamped : s_floatZero;
                    scale *= clamped;
                    if (b0) {
                        f30 = scale;
                    }
                    if (b1) {
                        f29 = scale;
                    }
                }
            }
        }

        if (bodyA != NULL) {
            resolveShapeContact(arg0, arg1, &worldPt, &normal, 0, 0, pen, f30, f29);
        } else {
            normal.x *= sNegOne;
            normal.y *= sNegOne;
            normal.z *= sNegOne;
            resolveShapeContact(arg1, arg0, &worldPt, &normal, 0, 0, pen, f29, f30);
        }
        return 1;
    }
    return 0;
}

#pragma push
#pragma processor 750
#pragma ppc_psq_save off
extern "C" s32 fn_8019C854(void* arg0, void* arg1) {
    Vec local;
    Vec point;
    Vec normal;
    Vec worldPoint;
    Vec worldNormal;
    f32 radius;
    f32 otherRadius;
    f32 halfHeight;
    f32 depth;

    {
        f32* matrix = *(f32**)((u8*)arg1 + 0xC);
        f32 x = *(f32*)((u8*)arg0 + 0x34) - matrix[9];
        f32 y = *(f32*)((u8*)arg0 + 0x38) - matrix[10];
        f32 z = *(f32*)((u8*)arg0 + 0x3C) - matrix[11];
        local.x = x;
        local.x = (z * matrix[2]) + (x * matrix[0] + y * matrix[1]);
        local.y = (z * matrix[5]) + (x * matrix[3] + y * matrix[4]);
        local.z = (z * matrix[8]) + (x * matrix[6] + y * matrix[7]);
    }
    radius = *(f32*)((u8*)arg0 + 0x24);
    halfHeight = *(f32*)((u8*)arg1 + 0x28);
    otherRadius = *(f32*)((u8*)arg1 + 0x24);
    {
        f32 upper = radius + halfHeight;
        if (local.z < upper && local.z > -upper) {
            f32 distance = (f32)mslSqrt(local.y * local.y + local.x * local.x);
            f32 absDiff = (f32)__fabs((f64)(distance - otherRadius));
            depth = (radius + halfHeight) - absDiff;
            if (depth > s_floatZero) {
                if (distance > otherRadius + halfHeight) {
                    f32 scale = (distance - radius) / distance;
                    point.x = local.x * scale;
                    point.y = local.y * scale;
                    point.z = local.z * scale;
                } else if (distance < otherRadius - halfHeight) {
                    f32 scale = (distance + radius) / distance;
                    point.x = local.x * scale;
                    point.y = local.y * scale;
                    point.z = local.z * scale;
                } else {
                    point.x = local.x;
                    point.y = local.y;
                    point.z = local.z;
                }

                point.z = s_floatZero;
                normal.x = local.x - point.x;
                normal.y = local.y - point.y;
                normal.z = local.z - point.z;
                PSVECNormalize(&normal, &normal);
                point.z = local.z;

                {
                    f32* dst = &worldPoint.x;
                    f32* src = &point.x;
                    f32* matrix = *(f32**)((u8*)arg1 + 0xC);
                    if (dst == src) {
                        f32 m3, y, m4, m5, m0, x, m1, m2, m6, z, m7, m8;
                        m3 = matrix[3];
                        y = src[1];
                        m4 = matrix[4];
                        m5 = matrix[5];
                        m0 = matrix[0];
                        x = src[0];
                        m1 = matrix[1];
                        m2 = matrix[2];
                        m6 = matrix[6];
                        z = src[2];
                        m7 = matrix[7];
                        m8 = matrix[8];
                        dst[0] = (z * m6) + ((x * m0) + (y * m3));
                        dst[1] = (z * m7) + ((x * m1) + (y * m4));
                        dst[2] = (z * m8) + ((x * m2) + (y * m5));
                    } else {
                        f32 m3 = matrix[3], m0 = matrix[0], m6 = matrix[6];
                        dst[0] = (src[2] * m6) + ((src[0] * m0) + (src[1] * m3));
                        {
                            f32 m4 = matrix[4], m1 = matrix[1], m7 = matrix[7];
                            dst[1] = (src[2] * m7) + ((src[0] * m1) + (src[1] * m4));
                        }
                        {
                            f32 m5 = matrix[5], m2 = matrix[2], m8 = matrix[8];
                            dst[2] = (src[2] * m8) + ((src[0] * m2) + (src[1] * m5));
                        }
                    }
                    dst[0] += matrix[9];
                    dst[1] += matrix[10];
                    dst[2] += matrix[11];
                }
                {
                    f32* dst = &worldNormal.x;
                    f32* src = &normal.x;
                    f32* matrix = *(f32**)((u8*)arg1 + 0xC);
                    if (dst == src) {
                        f32 m3, y, m4, m5, m0, x, m1, m2, m6, z, m7, m8;
                        m3 = matrix[3];
                        y = src[1];
                        m4 = matrix[4];
                        m5 = matrix[5];
                        m0 = matrix[0];
                        x = src[0];
                        m1 = matrix[1];
                        m2 = matrix[2];
                        m6 = matrix[6];
                        z = src[2];
                        m7 = matrix[7];
                        m8 = matrix[8];
                        dst[0] = (z * m6) + ((x * m0) + (y * m3));
                        dst[1] = (z * m7) + ((x * m1) + (y * m4));
                        dst[2] = (z * m8) + ((x * m2) + (y * m5));
                    } else {
                        f32 m3 = matrix[3], m0 = matrix[0], m6 = matrix[6];
                        dst[0] = (src[2] * m6) + ((src[0] * m0) + (src[1] * m3));
                        {
                            f32 m4 = matrix[4], m1 = matrix[1], m7 = matrix[7];
                            dst[1] = (src[2] * m7) + ((src[0] * m1) + (src[1] * m4));
                        }
                        {
                            f32 m5 = matrix[5], m2 = matrix[2], m8 = matrix[8];
                            dst[2] = (src[2] * m8) + ((src[0] * m2) + (src[1] * m5));
                        }
                    }
                }
                resolveShapeContact(arg0, arg1, &worldPoint, &worldNormal, 0, 0, depth, s_floatZero, s_floatZero);
                return 1;
            }
        }
    }
    return 0;
}
extern "C" s32 testPointContact(void *arg0, Vec *arg1, void *arg2, f32 farg0)
{
  f32 temp;
  if (fn_8019B08C(arg0, arg1, arg2, farg0) != 0)
  {
    return 1;
  }
  CornerV3 pos;
  CornerV3 neg;
  u32 axisBits[3];
  u32 transBits[3];
  u32 *m = *((u32 **) (((u8 *) arg2) + 0xC));
  f32 dim = *((f32 *) (((u8 *) arg2) + 0x28));
  f32 negDim = -dim;
  axisBits[2] = m[8];
  axisBits[0] = m[6];
  axisBits[1] = m[7];
  transBits[0] = m[9];
  transBits[1] = m[10];
  transBits[2] = m[11];
  f32 radius = *((f32 *) (((u8 *) arg2) + 0x24));
  f32 *axis = (f32 *) axisBits;
  f32 *trans;
  temp = trans[0];
  pos.x = temp + (axis[0] * dim);
  neg.x = ((f32 *) transBits)[0] + (axis[0] * negDim);
  pos.y = ((f32 *) transBits)[1] + (axis[1] * dim);
  neg.y = ((f32 *) transBits)[1] + (axis[1] * negDim);
  pos.z = ((f32 *) transBits)[2] + (axis[2] * dim);
  neg.z = ((f32 *) transBits)[2] + (axis[2] * negDim);
  s32 result = 0;
  result = (result | resolveSphereOverlap(arg0, arg1, arg2, &pos, 0, 0, farg0, radius)) != 0;
  result = (result | resolveSphereOverlap(arg0, arg1, arg2, &neg, 0, 0, farg0, radius)) != 0;
  return result;
}
#pragma pop

/* Collision objects the influence/collision handlers in this file work on.
   dispatchShapeCollision and dispatchShapeInfluence choose a handler from the four-character shape tag
   at +0x18 ('SPHR' sphere, 'TUBE', 'BOX ', 'FLSR' floor, 'RING', 'POLY', 'GRUP'). */
struct CollisionObject {
    u32 flags;             /* 0x00: which side resolveSphereOverlap reports the hit against */
    u8 pad04[0x8];
    void *axisSource;      /* 0x0C: object whose +0x0C holds the influence axis */
    u8 pad10[0x14];
    f32 radius;            /* 0x24: collision radius the handlers below write and resolveSphereOverlap reads */
    u8 pad28[0xC];
    Vec position;          /* 0x34: world position */
    u8 pad40[0x14];
    f32 minRadius;         /* 0x54: radius the directional falloff scales down to */
    f32 maxRadius;         /* 0x58: radius it scales up to */
};

#pragma scheduling on
extern void testPointContact(void*, f32, s32);
extern void testPointContact(void*, void*, s32, f32);
/* Narrow-phase contact test: run the shape/object contact helper with this shape node's cached world position (+0x34) and current collision radius (+0x24). */ void testShapeNodeContact(void *shapeNode, s32 object) {
    /* Narrow-phase collision test: run the contact helper testPointContact with the shape
       node's cached world position (+0x34) and collision radius (+0x24) against an object. */
    CollisionObject *shape = (CollisionObject *)shapeNode;
    testPointContact(shapeNode, &shape->position, object, shape->radius);
}

/* Sphere ('SPHR') influence pass: set this sphere's collision radius from how well the sphere-to-object direction lines up with its influence axis, then run the sphere/sphere contact test. */ extern "C" void applySphereInfluence(void *object, void *shape) {
    /* Sphere ('SPHR') influence pass: point this sphere's collision radius at an object.
       The vector from the sphere's centre to the object is normalised (1/distance) and
       projected on the sphere's influence axis; how well the two line up (|dot|, 0..1)
       picks a radius between the sphere's min (+0x54) and max (+0x58).  Objects closer
       than 0.1 (squared) simply get the larger of the two.  The radius is stored at
       +0x24, which the sphere/sphere collision resolveSphereContact then runs with. */
    CollisionObject *sphere = (CollisionObject *)shape;
    Vec *objectPos = (Vec *)((u8 *)object + 0x34);
    f32 push[3];
    push[0] = objectPos->x - sphere->position.x;
    push[1] = objectPos->y - sphere->position.y;
    f32 sphereZ = sphere->position.z;
    f32 objectZ = objectPos->z;
    push[2] = objectZ - sphereZ;
    f32 squareDistance = PSVECSquareDistance(objectPos, &sphere->position);
    f32 radius;
    if (squareDistance > sParallelAxisEpsilon /* 0.1f */) {
        f32 invDistance = s_floatOne /* 1.0f */ / (f32)mslSqrt(squareDistance);
        push[0] *= invDistance;
        push[1] *= invDistance;
        push[2] *= invDistance;
        Vec *axis = (Vec *)((u8 *)sphere->axisSource + 0xC);
        f32 alignment = PSVECDotProduct((Vec *)push, axis);
        f32 maxRadius = sphere->maxRadius;
        f32 minRadius = sphere->minRadius;
        f32 strength = (f32)__fabs((f64)alignment);
        radius = minRadius + strength * (maxRadius - minRadius);
    } else {
        f32 maxRadius = sphere->maxRadius;
        f32 minRadius = sphere->minRadius;
        radius = (minRadius > maxRadius) ? minRadius : maxRadius;
    }
    sphere->radius = radius;
    resolveSphereContact(object, shape, 0, 0);
}

/* Aim a shape node's collision radius at another collision object: the vector from
 * the object's matrix translation (the object's +0xC is its matrix, position at
 * +0x24) to the shape's cached world position (+0x34) is normalised (1/distance)
 * and projected on the shape's influence axis (row +0xC of its matrix); how well
 * the two line up (|dot|, 0..1) picks a radius between the shape's min (+0x54)
 * and max (+0x58) radius, and objects closer than 0.1 (squared) simply get the
 * larger of the two.  The radius is stored at +0x24, which the narrow-phase
 * contact testShapeNodeContact then runs with. */
extern "C" void aimShapeRadiusAtObject(void *object, void *shapeNode) {
    struct ObjectBody { u8 pad[0x24]; Vec point; };
    struct ShapeBody { u8 pad[0x34]; Vec point; };
    ObjectBody *objectBody = (ObjectBody *)*(void **)((u8 *)object + 0xC);
    ShapeBody *shape = (ShapeBody *)shapeNode;
    f32 toObject[3];
    toObject[0] = objectBody->point.x - shape->point.x;
    toObject[1] = objectBody->point.y - shape->point.y;
    toObject[2] = objectBody->point.z - shape->point.z;
    f32 squareDistance = PSVECSquareDistance(&objectBody->point, &shape->point);
    f32 radius;
    if (squareDistance > sParallelAxisEpsilon /* 0.1f */) {
        f32 invDistance = s_floatOne /* 1.0f */ / (f32)mslSqrt(squareDistance);
        toObject[0] *= invDistance;
        toObject[1] *= invDistance;
        toObject[2] *= invDistance;
        Vec *influenceAxis = (Vec *)((u8 *)*(void **)((u8 *)shapeNode + 0xC) + 0xC);
        f32 alignment = PSVECDotProduct((Vec *)toObject, influenceAxis);
        f32 maxRadius = *(f32 *)((u8 *)shapeNode + 0x58);
        f32 minRadius = *(f32 *)((u8 *)shapeNode + 0x54);
        f32 strength = (f32)__fabs((f64)alignment);
        radius = minRadius + strength * (maxRadius - minRadius);
    } else {
        f32 maxRadius = *(f32 *)((u8 *)shapeNode + 0x58);
        f32 minRadius = *(f32 *)((u8 *)shapeNode + 0x54);
        radius = (minRadius > maxRadius) ? minRadius : maxRadius;
    }
    *(f32 *)((u8 *)shapeNode + 0x24) = radius;
    testShapeNodeContact(shapeNode, (s32)object);
}

extern "C" void applyBoxInfluence(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    /* 'BOX ' influence pass: aim this box node's collision radius (written to +0x24) at an
       object.  The vector from the box's position to the object's is normalised (1/distance)
       and projected on the box's influence axis; |dot| (0..1) picks a radius between the box's
       min (+0x54) and max (+0x58) radius.  Bodies closer than 0.1 (squared) simply get the
       larger of the two.  fn_8019BD54 then resolves the box/body contact with that radius. */
    CollisionObject *box = (CollisionObject *)arg0;
    Vec position;
    Vec delta;

    getObjectWorldPosition(&position, arg1);
    delta.x = position.x - box->position.x;
    delta.y = position.y - box->position.y;
    delta.z = position.z - box->position.z;

    f32 distance = PSVECSquareDistance(&position, &box->position);
    f32 result;
    if (distance > sParallelAxisEpsilon) {
        f32 root = (f32)mslSqrt(distance);
        f32 scale = s_floatOne / root;
        delta.x *= scale;
        delta.y *= scale;
        delta.z *= scale;

        Vec *axis = (Vec *)((u8 *)box->axisSource + 0xC);
        f32 dot = PSVECDotProduct(&delta, axis);
        register f32 high;
        register f32 low;
        register f32 magnitude;
        high = box->maxRadius;
        low = box->minRadius;
        magnitude = (f32)__fabs((f64)dot);
        f32 difference = high - low;
        result = low + magnitude * difference;
    } else {
        f32 high = box->maxRadius;
        f32 low = box->minRadius;
        if (low > high) result = low;
        else result = high;
    }

    box->radius = result;
    fn_8019BD54(arg0, arg1, arg2, arg3);
}

extern "C" f32 PSVECSquareDistance(const Vec*, const Vec*);
extern "C" f32 PSVECDotProduct(const Vec*, const Vec*);
extern f32 sParallelAxisEpsilon;
/* Floor ('FLSR') influence pass: point the object and the floor shape at each
   other.  For each side the vector toward the other is normalised (1/distance)
   and projected on that side's influence axis; how well the two line up
   (|dot|, 0..1) picks a radius between that side's min (+0x54) and max
   (+0x58).  Sides closer than 0.1 (squared) simply get the larger of the two.
   Both radii are stored at +0x24, which resolveSphereContact then runs the collision
   between the two positions with. */
/* Floor (FLSR) influence pass: for each of the two colliding shapes, pick a collision radius by projecting the normalized vector toward the other shape onto that shape's influence axis and lerping between its min/max radius (or taking the max when very close); store both radii at +0x24, then run the sphere/sphere collision. */ extern "C" void applyFloorInfluence(void *object, void *shape) {
    CollisionObject *obj = (CollisionObject *)object;
    CollisionObject *floorShape = (CollisionObject *)shape;
    {
    Vec toFloor;
    toFloor.x = floorShape->position.x - obj->position.x;
    Vec *floorPos = &floorShape->position;
    toFloor.y = floorPos->y - obj->position.y;
    toFloor.z = floorPos->z - obj->position.z;
    f32 squareDistance = PSVECSquareDistance(floorPos, &obj->position);
    f32 radius;
    if (squareDistance > sParallelAxisEpsilon /* 0.1f */) {
        f32 distance = (f32)mslSqrt(squareDistance);
        f32 invDistance = s_floatOne /* 1.0f */ / distance;
        toFloor.x *= invDistance;
        toFloor.y *= invDistance;
        toFloor.z *= invDistance;
        Vec *axis = (Vec *)((u8 *)obj->axisSource + 0xC);
        f32 alignment = PSVECDotProduct(&toFloor, axis);
        register f32 maxRadius;
        register f32 minRadius;
        register f32 strength;
        maxRadius = obj->maxRadius;
        minRadius = obj->minRadius;
        strength = (f32)__fabs((f64)alignment);
        f32 spread = maxRadius - minRadius;
        radius = minRadius + strength * spread;
    } else {
        f32 maxRadius = obj->maxRadius;
        f32 minRadius = obj->minRadius;
        if (minRadius > maxRadius) radius = minRadius;
        else radius = maxRadius;
    }
    obj->radius = radius;
    }
    {
    Vec toObject;
    toObject.x = obj->position.x - floorShape->position.x;
    toObject.y = obj->position.y - floorShape->position.y;
    toObject.z = obj->position.z - floorShape->position.z;
    f32 squareDistance = PSVECSquareDistance(&obj->position, &floorShape->position);
    f32 radius;
    if (squareDistance > sParallelAxisEpsilon /* 0.1f */) {
        f32 distance = (f32)mslSqrt(squareDistance);
        f32 invDistance = s_floatOne /* 1.0f */ / distance;
        toObject.x *= invDistance;
        toObject.y *= invDistance;
        toObject.z *= invDistance;
        Vec *axis = (Vec *)((u8 *)floorShape->axisSource + 0xC);
        f32 alignment = PSVECDotProduct(&toObject, axis);
        register f32 maxRadius;
        register f32 minRadius;
        register f32 strength;
        maxRadius = floorShape->maxRadius;
        minRadius = floorShape->minRadius;
        strength = (f32)__fabs((f64)alignment);
        f32 spread = maxRadius - minRadius;
        radius = minRadius + strength * spread;
    } else {
        f32 maxRadius = floorShape->maxRadius;
        f32 minRadius = floorShape->minRadius;
        if (minRadius > maxRadius) radius = minRadius;
        else radius = maxRadius;
    }
    floorShape->radius = radius;
    }
    resolveSphereContact(object, shape, 0, 0);
}

extern "C" void applyRingInfluence(void *shapeNode, void *object) {
    struct ShapeBody { u8 pad[0x34]; Vec position; };
    struct ObjectBody { u8 pad[0x24]; Vec position; };
    /* Ring ('RING') influence pass: aim the shape node's collision radius (+0x24) by
       projecting the normalized shape-to-object vector onto the shape's influence axis
       and lerping between its min (+0x54) and max (+0x58) radius (or taking the larger
       when very close), then run the ring contact resolver. */
    ShapeBody *shape = (ShapeBody *)shapeNode;
    ObjectBody *objectBody = (ObjectBody *)*(void **)((u8 *)object + 0xC);
    Vec *objectPoint = &objectBody->position;
    f32 delta[3];
    delta[0] = objectPoint->x - shape->position.x;
    delta[1] = objectPoint->y - shape->position.y;
    f32 shapeZ = shape->position.z;
    f32 objectZ = objectPoint->z;
    delta[2] = objectZ - shapeZ;
    f32 squareDistance = PSVECSquareDistance(objectPoint, &shape->position);
    f32 radius;
    if (squareDistance > sParallelAxisEpsilon) {
        f32 invDistance = s_floatOne / (f32)mslSqrt(squareDistance);
        delta[0] *= invDistance;
        delta[1] *= invDistance;
        delta[2] *= invDistance;
        Vec *influenceAxis = (Vec *)((u8 *)*(void **)((u8 *)shapeNode + 0xC) + 0xC);
        f32 alignment = PSVECDotProduct((Vec *)delta, influenceAxis);
        f32 maxRadius = *(f32 *)((u8 *)shapeNode + 0x58);
        f32 minRadius = *(f32 *)((u8 *)shapeNode + 0x54);
        f32 strength = (f32)__fabs((f64)alignment);
        radius = minRadius + strength * (maxRadius - minRadius);
    } else {
        f32 maxRadius = *(f32 *)((u8 *)shapeNode + 0x58);
        f32 minRadius = *(f32 *)((u8 *)shapeNode + 0x54);
        radius = (minRadius > maxRadius) ? minRadius : maxRadius;
    }
    *(f32 *)((u8 *)shapeNode + 0x24) = radius;
    fn_8019C854(shapeNode, object);
}

extern "C" void PSVECCrossProduct(const Vec *, const Vec *, Vec *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Solve rayStart + t*rayDir = axisStart + s*axisDir for two moving points:
   normal = rayDir x axisDir; if |normal|^2 is non-negligible, Cramer's rule gives
   t (*outRayT) and s (*outAxisS); returns 0 if the directions are (near-)parallel.
   Used by intersectRayCapsule. */
extern "C" s32 intersectMovingLines(const Vec *rayStart, const Vec *rayDir, const Vec *axisStart, const Vec *axisDir, f32 *outRayT, f32 *outAxisS) {
    Vec delta;
    Vec normal;
    f32 denom;
    delta.x = axisStart->x - rayStart->x;
    delta.y = axisStart->y - rayStart->y;
    delta.z = axisStart->z - rayStart->z;
    PSVECCrossProduct(rayDir, axisDir, &normal);
    denom = PSVECDotProduct(&normal, &normal);
    if (denom > 1e-6f) {
        f32 detMat[3][3];
        f32 tRay;
        f32 tAxis;
        detMat[0][0] = delta.x; detMat[0][1] = axisDir->x; detMat[0][2] = normal.x;
        detMat[1][0] = delta.y; detMat[1][1] = axisDir->y; detMat[1][2] = normal.y;
        detMat[2][0] = delta.z; detMat[2][1] = axisDir->z; detMat[2][2] = normal.z;
        tRay = detMat[0][0] * (detMat[1][1] * detMat[2][2] - detMat[1][2] * detMat[2][1]) +
               detMat[0][1] * (detMat[1][2] * detMat[2][0] - detMat[1][0] * detMat[2][2]) +
               detMat[0][2] * (detMat[1][0] * detMat[2][1] - detMat[1][1] * detMat[2][0]);
        *outRayT = tRay / denom;
        detMat[0][1] = rayDir->x;
        detMat[1][1] = rayDir->y;
        detMat[2][1] = rayDir->z;
        tAxis = detMat[0][0] * (detMat[1][1] * detMat[2][2] - detMat[1][2] * detMat[2][1]) +
                detMat[0][1] * (detMat[1][2] * detMat[2][0] - detMat[1][0] * detMat[2][2]) +
                detMat[0][2] * (detMat[1][0] * detMat[2][1] - detMat[1][1] * detMat[2][0]);
        *outAxisS = tAxis / denom;
        return 1;
    }
    return 0;
}

/** Capsule-vs-capsule contact: each shape is a capsule collider (transform at +0xC with its
 * centre-axis segment: zAxis at +0x18, translation at +0x24; contact radius at +0x24; axis
 * half-length at +0x28). Finds the closest points t0/t1 on the two centre-axis segments
 * (parallel axes fall back to a midpoint projection), rejects or clamps them to +/- half-length
 * (`clamp`), and when the segments are closer than the summed radii hands the contact to
 * resolveShapeContact with the segment midpoint, the unit normal from B to A and the overlap
 * depth. Returns 1 when a contact was resolved, 0 otherwise. */
s32 resolveCapsulePairContact(void* shapeA, void* shapeB, s32 clamp, void* contactOwner) {
    f32 cofactor[3][3];
    Vec aPos, bPos, p, q, aAxis, bAxis, diff, cross, mid, d, delta, center, normal;
    f32 den, t0, t1, halfA, halfB;

    {
        f32* m0 = *(f32**)((u8*)shapeA + 0xC);
        f32* m1 = *(f32**)((u8*)shapeB + 0xC);
        aPos.x = m0[9];
        aPos.y = m0[10];
        aPos.z = m0[11];
        bPos.x = m1[9];
        bPos.y = m1[10];
        bPos.z = m1[11];
    }
    {
        f32* m0 = *(f32**)((u8*)shapeA + 0xC);
        aAxis.x = m0[6];
        aAxis.y = m0[7];
        aAxis.z = m0[8];
    }
    {
        f32* m1 = *(f32**)((u8*)shapeB + 0xC);
        bAxis.x = m1[6];
        bAxis.y = m1[7];
        bAxis.z = m1[8];
    }
    diff.x = bPos.x - aPos.x;
    diff.y = bPos.y - aPos.y;
    diff.z = bPos.z - aPos.z;

    PSVECCrossProduct(&aAxis, &bAxis, &cross);
    den = PSVECDotProduct(&cross, &cross);
    halfA = *(f32*)((u8*)shapeA + 0x28);
    halfB = *(f32*)((u8*)shapeB + 0x28);
    if (den < sParallelAxisEpsilon) {
        mid.x = aPos.x + bPos.x;
        mid.y = aPos.y + bPos.y;
        mid.z = aPos.z + bPos.z;
        mid.x *= fltHalf;
        mid.y *= fltHalf;
        mid.z *= fltHalf;
        d.x = mid.x - aPos.x;
        d.y = mid.y - aPos.y;
        d.z = mid.z - aPos.z;
        t0 = PSVECDotProduct(&aAxis, &d);
        d.x = mid.x - bPos.x;
        d.y = mid.y - bPos.y;
        d.z = mid.z - bPos.z;
        t1 = PSVECDotProduct(&bAxis, &d);
    } else {
        if (!((f32)__fabs((f64)den) <= s_floatEpsilon)) {
            cofactor[0][0] = diff.x; cofactor[0][1] = bAxis.x; cofactor[0][2] = cross.x;
            cofactor[1][0] = diff.y; cofactor[1][1] = bAxis.y; cofactor[1][2] = cross.y;
            cofactor[2][0] = diff.z; cofactor[2][1] = bAxis.z; cofactor[2][2] = cross.z;
            t0 = (cofactor[0][0] * (cofactor[1][1] * cofactor[2][2] - cofactor[1][2] * cofactor[2][1])
                + cofactor[0][1] * (cofactor[1][2] * cofactor[2][0] - cofactor[1][0] * cofactor[2][2])
                + cofactor[0][2] * (cofactor[1][0] * cofactor[2][1] - cofactor[1][1] * cofactor[2][0])) / den;
            cofactor[0][1] = aAxis.x;
            cofactor[1][1] = aAxis.y;
            cofactor[2][1] = aAxis.z;
            t1 = (cofactor[0][0] * (cofactor[1][1] * cofactor[2][2] - cofactor[1][2] * cofactor[2][1])
                + cofactor[0][1] * (cofactor[1][2] * cofactor[2][0] - cofactor[1][0] * cofactor[2][2])
                + cofactor[0][2] * (cofactor[1][0] * cofactor[2][1] - cofactor[1][1] * cofactor[2][0])) / den;
        } else {
            return 0;
        }
    }

    if (!clamp) {
        if (t0 < -halfA || t0 > halfA || t1 < -halfB || t1 > halfB) {
            return 0;
        }
    } else {
        if (t0 < -halfA) t0 = -halfA;
        if (t0 > halfA) t0 = halfA;
        if (t1 < -halfB) t1 = -halfB;
        if (t1 > halfB) t1 = halfB;
    }

    p.x = aPos.x + aAxis.x * t0;
    p.y = aPos.y + aAxis.y * t0;
    p.z = aPos.z + aAxis.z * t0;
    q.x = bPos.x + bAxis.x * t1;
    q.y = bPos.y + bAxis.y * t1;
    q.z = bPos.z + bAxis.z * t1;
    delta.x = q.x - p.x;
    delta.y = q.y - p.y;
    delta.z = q.z - p.z;
    {
        f32 dist = PSVECMag(&delta);
        f32 depth;
        if ((f32)__fabs((f64)dist) <= s_floatEpsilon) {
            return 0;
        }
        {
            f32 r1 = *(f32*)((u8*)shapeB + 0x24);
            f32 r0 = *(f32*)((u8*)shapeA + 0x24);
            depth = r0 + r1 - dist;
        }
        if (depth < s_floatZero) {
            return 0;
        }
        center.x = p.x + q.x;
        center.y = p.y + q.y;
        center.z = p.z + q.z;
        center.x *= fltHalf;
        center.y *= fltHalf;
        center.z *= fltHalf;
        
        normal.x = delta.x * (sNegOne / dist);
        normal.y = delta.y * (sNegOne / dist);
        normal.z = delta.z * (sNegOne / dist);
        resolveShapeContact(contactOwner ? contactOwner : shapeA, shapeB, &center, &normal, 0, 0, depth, s_floatZero, s_floatZero);
    }
    return 1;
}

#pragma push
#pragma scheduling 603
#pragma processor 750
extern "C" s32 fn_8019DAB0(void *arg0, void *arg1)
{
  s32 result = 0;
  result = (result | resolveCapsulePairContact(arg0, arg1, 0, 0)) != 0;
  if (result)
  {
    return 1;
  }
  {
    void *shape = *((void **)(((u8 *)arg0) + 0xC));
    f32 radius = *((f32 *)(((u8 *)arg0) + 0x28));
    f32 width = *((f32 *)(((u8 *)arg0) + 0x24));
    Vec plus;
    Vec minus;
    Vec axis = *((Vec *)(((u8 *)shape) + 0x18));
    Vec center = *((Vec *)(((u8 *)shape) + 0x24));
    f32 negRadius = -radius;
    f32 dx = axis.x * radius;
    f32 dy = axis.y * radius;
    f32 dz = axis.z * radius;
    plus.x = center.x + dx;
    plus.y = center.y + dy;
    plus.z = center.z + dz;
    dx = axis.x * negRadius;
    dy = axis.y * negRadius;
    dz = axis.z * negRadius;
    minus.x = center.x + dx;
    minus.y = center.y + dy;
    minus.z = center.z + dz;

    result = (result | fn_8019B08C(arg0, &plus, arg1, width)) != 0;
    result = (result | fn_8019B08C(arg0, &minus, arg1, width)) != 0;
    return result;
  }
}
#pragma pop
extern "C" s32 testTubeShapeContact(void *arg0, void *arg1) {
char *__repair_addr;

    struct Interface {
        virtual ~Interface() {}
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
        virtual f32 getRadius() = 0;
    };
    Vec delta;
    void *shape1 = *(void **)((u8 *)arg1 + 0xC);
    void *shape0 = *(void **)((u8 *)arg0 + 0xC);
__repair_addr = (char *)((u8 *)shape0 + 0x24);

    delta.x = *(f32 *)(__repair_addr) - *(f32 *)((u8 *)shape1 + 0x24);
    delta.y = *(f32 *)((u8 *)shape0 + 0x28) - *(f32 *)((u8 *)shape1 + 0x28);
    delta.z = *(f32 *)((u8 *)shape0 + 0x2C) - *(f32 *)((u8 *)shape1 + 0x2C);
    f32 radius1 = ((Interface *)arg1)->getRadius();
    f32 radius0 = ((Interface *)arg0)->getRadius();
    f32 radius = radius0 + radius1;
    f32 radiusSquared = radius * radius;
    if (PSVECDotProduct(&delta, &delta) < radiusSquared) {
        s32 found = 0;
        found = (found | fn_8019DAB0(arg0, arg1)) != 0;
        if (found) {
            return 1;
        }
        void *shape = *(void **)((u8 *)arg0 + 0xC);
        f32 radius2 = *(f32 *)((u8 *)arg0 + 0x28);
        f32 width = *(f32 *)((u8 *)arg0 + 0x24);
        Vec plus;
        Vec minus;
        Vec axis = *((Vec *)(((u8 *)shape) + 0x18));
        Vec center = *((Vec *)(((u8 *)shape) + 0x24));
        f32 negRadius = -radius2;
        plus.x = center.x + (axis.x * radius2);
        plus.y = center.y + (axis.y * radius2);
        plus.z = center.z + (axis.z * radius2);
        minus.x = center.x + (axis.x * negRadius);
        minus.y = center.y + (axis.y * negRadius);
        minus.z = center.z + (axis.z * negRadius);
        found = (found | testPointContact(arg0, &plus, arg1, width)) != 0;
        if (found) {
            return 1;
        }
        return testPointContact(arg0, &minus, arg1, width) != 0;
    }
    return 0;
}

#pragma processor reset

/* Bounding-sphere radius of a capsule collider: its contact radius (+0x24) plus the
   half-length (+0x28) of its centre-axis segment. */
extern "C" f32 getCapsuleBoundingRadius(void *shape) {
    return *(f32*)((u8*)shape + 0x24) + *(f32*)((u8*)shape + 0x28);
}

extern f32 fltHalf;
extern f32 fltTwo;
extern "C" s32 queryMeshPointsNear(s32, void*, void*, s32*, s32, f32);
extern f32 fltFour;
extern f32 fltRayEpsilon;
extern f32 fltMinMag;
#pragma processor 750
#pragma scheduling invalid_target
/* Ray-sphere intersection: solve the quadratic, and if the near hit is closer than *bestDist, store the distance and normalized center-to-hit normal. */ extern "C" s32 intersectRaySphere(const f32 *rayOrigin, const f32 *rayDir, f32 *bestDist, f32 *hitNormal, const f32 *sphereCenter, void *unused, f32 radius) {
    f32 dx = rayOrigin[0] - sphereCenter[0];
    f32 dy = rayOrigin[1] - sphereCenter[1];
    f32 dz = rayOrigin[2] - sphereCenter[2];
    f32 delta[3];
    f32 twiceProj;
    f32 deltaLenSq;
    f32 radiusSq;
    f32 projSq;
    f32 disc;
    f32 sqrtDisc;
    f32 hitT;
    f32 invMag;
    delta[0] = dx;
    delta[1] = dy;
    delta[2] = dz;
    twiceProj = fltTwo * PSVECDotProduct((const Vec *)delta, (const Vec *)rayDir);
    deltaLenSq = PSVECDotProduct((const Vec *)delta, (const Vec *)delta);
    radiusSq = radius * radius;
    projSq = twiceProj * twiceProj;
    disc = projSq - fltFour * (deltaLenSq - radiusSq);
    if (disc > fltRayEpsilon) {
        sqrtDisc = (f32)mslSqrt(disc);
        hitT = fltHalf * (-twiceProj - sqrtDisc);
        if (hitT >= s_floatZero && hitT < *bestDist) {
            *bestDist = hitT;
            hitNormal[0] = delta[0] + rayDir[0] * hitT;
            hitNormal[1] = delta[1] + rayDir[1] * hitT;
            hitNormal[2] = delta[2] + rayDir[2] * hitT;
            sqrtDisc = PSVECMag((const Vec *)hitNormal);
            invMag = s_floatOne / (fltMinMag > sqrtDisc ? fltMinMag : sqrtDisc);
            f32 o0 = hitNormal[0] * invMag;
            f32 o1 = hitNormal[1] * invMag;
            f32 o2 = hitNormal[2] * invMag;
            hitNormal[0] = o0;
            hitNormal[1] = o1;
            hitNormal[2] = o2;
            return 1;
        }
    }
    return 0;
}

#pragma push
#pragma processor 750
#pragma scheduling 750
#pragma dont_inline off
extern "C" f32 computeContactImpulse(void *arg0, f32 *arg1, void *arg2, f32 *arg3, f32 *arg4, f32 farg0, f32 farg1)
{
  Vec velocity;
  Vec delta;
  Vec normalCopy;
  Vec normal;
  Vec cross;
  Vec rotated;
  Vec result;
  f32 *m = (f32 *) arg2;
  u32 nz = ((u32 *) arg4)[2];
  f32 *p = (f32 *) arg0;
  u32 ny = ((u32 *) arg4)[1];
  f32 dx = arg3[0] - p[0];
  f32 dy = arg3[1] - p[1];
  f32 dz = arg3[2] - p[2];
  f32 vz = arg1[2];
  f32 vy = arg1[1];
  f32 vx = arg1[0];
  u32 nx = ((u32 *) arg4)[0];
  velocity.x = vx;
  velocity.y = vy;
  velocity.z = vz;
  delta.x = dx;
  delta.y = dy;
  delta.z = dz;
  ((u32 *) (&normalCopy))[0] = nx;
  ((u32 *) (&normalCopy))[1] = ny;
  ((u32 *) (&normalCopy))[2] = nz;
  if (PSVECDotProduct(&velocity, (Vec *) arg4) < s_floatZero)
  {
    ((u32 *) (&normal))[0] = ((u32 *) (&normalCopy))[0];
    ((u32 *) (&normal))[1] = ((u32 *) (&normalCopy))[1];
    ((u32 *) (&normal))[2] = ((u32 *) (&normalCopy))[2];
    PSVECNormalize(&normal, &normal);
    PSVECCrossProduct(&delta, &normal, &cross);
    Fn8019DF88MultVec(m, (f32 *) (&cross), (f32 *) (&rotated));
    PSVECCrossProduct(&rotated, &delta, &result);
    f32 denominator = (s_floatOne / farg0) + PSVECDotProduct(&normal, &result);
    if (((f32) __fabs((f64) denominator)) > lbl_8056235C)
    {
      f32 impulse = ((-(s_floatOne + farg1)) * PSVECDotProduct(&velocity, &normal)) / denominator;
      f32 ret = (lbl_80562360 < impulse) ? (lbl_80562360) : (impulse);
      return ret;
    }
  }
  return s_floatZero;
}
#pragma pop

/* Clip a ray parameter interval against one axis-aligned slab; updates [*minT, *maxT] and returns nonzero if it remains valid. */ extern "C" s32 clipIntervalToSlab(f32* minT, f32* maxT, f32 origin, f32 dir, f32 halfExtent) {
    /* Clip a ray parameter interval against one axis-aligned slab; updates [*minT, *maxT] and returns nonzero if it remains valid. */
    if ((f32)__fabs(dir) <= s_floatEpsilon) {
        if (origin < -halfExtent) goto ret0;
        if (!(origin > halfExtent)) goto ret1;
ret0:
        return 0;
ret1:
        return 1;
    }
    f32 diff;
    f32 negExtent = -halfExtent;
    diff = halfExtent - origin;
    origin = negExtent - origin;
    halfExtent = diff / dir;
    dir = origin / dir;
    f32 tNear = (dir < halfExtent) ? dir : halfExtent;
    f32 curMin = *minT;
    *minT = (curMin > tNear) ? curMin : tNear;
    f32 tFar = (dir > halfExtent) ? dir : halfExtent;
    f32 curMax = *maxT;
    *maxT = (curMax < tFar) ? curMax : tFar;
    if (*minT > *maxT) return 0;
    return !(*maxT < s_floatZero);
}

/* Ray/box intersection in the box's local space: the ray origin and direction are
   transformed by the box's world matrix (arg3), then clipped against the box slab
   [-halfX..halfX] x [-halfY..halfY] x [-halfZ..halfZ].  On a hit nearer than the
   current value of hitDistance, stores the new distance there and returns 1. */
extern "C" s32 intersectRayOBB(s32 rayOrigin, s32 rayDirection, s32 hitDistance, void *boxMatrix, f32 halfX, f32 halfY, f32 halfZ)
{
  Vec origin;
  Vec direction;
  f32 minimum;
  f32 maximum;
  f32 *matrix;
  f32 m1;
  f32 m2;
  f32 m3;
  f32 m4;
  f32 m8;
  f32 m7;
  f32 m6;
  f32 m5;
  f32 *p;
  f32 *v;
  f32 y;
  f32 x;
  f32 z;
  f32 temp;
  matrix = (f32 *) boxMatrix;
  m1 = matrix[1];
  m2 = matrix[2];
  m3 = matrix[3];
  m4 = matrix[4];
  m5 = matrix[5];
  m6 = matrix[6];
  m7 = matrix[7];
  m8 = matrix[8];
  p = (f32 *) rayOrigin;
  v = (f32 *) rayDirection;
  do { do { do { y = p[1] - matrix[10]; } while (0); } while (0); } while (0);
  x = p[0] - matrix[9];
  z = p[2] - matrix[11];
  temp = z * m2;
  do { origin.x = temp + ((y * m1) + (x * matrix[0])); } while (0);
  do { origin.z = (z * m8) + ((x * m6) + (y * m7)); } while (0);
  origin.y = (z * m5) + ((x * m3) + (y * m4));
  if (((f32 *) (&direction)) == v)
  {
    f32 vx;
    f32 vy;
    f32 vz;
    f32 temp2;
    vx = v[0];
    vy = v[1];
    vz = v[2];
    temp2 = vz * m2;
    temp = m1;
    direction.x = temp2 + ((vy * temp) + (vx * matrix[0]));
    direction.y = (vz * m5) + ((0, (vx * m3) + (vy * m4)));
    direction.z = (vz * m8) + ((vy * m7) + (vx * m6));
  }
  else
  {
    direction.x = (v[2] * m2) + ((v[1 & 0xFFFFFFFFFFFFFFFFu] * temp) + (matrix[0] * v[0]));
    direction.y = (v[2] * m5) + ((v[1] * m4) + (v[0] * m3));
    direction.z = (v[2] * m8) + ((v[1] * m7) + (v[0] * m6));
  }
  maximum = (0, lbl_80562368);
  minimum = lbl_80562364;
  if (((clipIntervalToSlab(&minimum, &maximum, origin.x, direction.x, halfX) && clipIntervalToSlab(&minimum, &maximum, origin.y, direction.y, halfY)) && clipIntervalToSlab(&minimum, &maximum, origin.z, direction.z, halfZ)) && (minimum < (*((f32 *) hitDistance))))
  {
    *((f32 *) hitDistance) = minimum;
    return 1;
  }
  return 0;
}

extern "C" u8 lbl_80435020[];
extern f32 lbl_8056236C;
#pragma scheduling invalid_target
extern "C" s32 fn_8019B4D8(void*, void*, void*, s32, f32);
struct Fn8019E874Xf { f32 m[9]; Vec pos; };
class Fn801A0F10Child {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void Update();
};
extern "C" void getCornerPosition(s32, s32, void*);
extern "C" void fn_801BEB44(s32, s32, void*, f32*);
struct Fn801A4548Hdr { s32 count; u8* list; s32 count2; u8* shorts; s32 unk10; void* fn; };
static inline void Fn801A4548Swap2(u8* q) {
    u8 t = q[0]; q[0] = q[1]; q[1] = t;
}
static inline void Fn801A4548Swap4(u8* q) {
    u8 t;
    t=q[0]; q[0]=q[3]; q[3]=t;
    t=q[1]; q[1]=q[2]; q[2]=t;
}
class Fn8019E874Obj {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17();
    virtual Fn8019E874Xf* GetXf();
};
#pragma scheduling on
extern "C" s32 fn_8019E500(void* arg0, void* arg1) {
    u32 copied[12];
    f32* matrix = (f32*)((VTab1A1E7C*)arg1)->Call();
    u32 temp;
    temp = ((u32*)matrix)[0];
    copied[0]=temp; copied[1]=((u32*)matrix)[1];
    copied[2]=((u32*)matrix)[2]; copied[3]=((u32*)matrix)[3];
    copied[4]=((u32*)matrix)[4]; copied[5]=((u32*)matrix)[5];
    copied[6]=((u32*)matrix)[6]; copied[7]=((u32*)matrix)[7];
    copied[8]=((u32*)matrix)[8]; copied[9]=((u32*)matrix)[9];
    copied[10]=((u32*)matrix)[10]; copied[11]=((u32*)matrix)[11];
    s32 result=0;
    f32 rows[3][4] = {};
    f32 output[12];
    *(f64*)&rows[0][0]=*(f64*)&copied[0];
    *(u32*)&rows[0][2]=copied[2];
    rows[0][3]=*(f32*)((u8*)arg1+0x24);
    *(f64*)&rows[1][0]=*(f64*)&copied[3];
    *(u32*)&rows[1][2]=copied[5];
    rows[1][3]=*(f32*)((u8*)arg1+0x28);
    *(f64*)&rows[2][0]=*(f64*)&copied[6];
    *(u32*)&rows[2][2]=copied[8];
    rows[2][3]=*(f32*)((u8*)arg1+0x2c);
    for (s32 row=0; row<3; row++) {
        if (row!=1) {
            f32 px=*(f32*)&copied[9];
            f32 py=*(f32*)&copied[10];
            f32 pz=*(f32*)&copied[11];
            s32 next=(row+1)%3, prev=(row+2)%3;
            f32 c0=rows[row][0], c1=rows[row][1], c2=rows[row][2];
            f32* arow=rows[next];
            f32 a0=arow[0], a1=arow[1], a2=arow[2];
            f32 d0=arow[3]-0.75f;
            f32* brow=rows[prev];
            f32 b0=brow[0], b1=brow[1], b2=brow[2];
            f32 d1=brow[3]-0.75f;
            output[6]=c0;
            output[7]=c1;
            output[8]=c2;
            output[0]=a0;
            output[1]=a1;
            output[2]=a2;
            output[3]=b0;
            output[4]=b1;
            output[5]=b2;
            for (s32 i=0;i<4;i++) {
                output[9]=px;
                output[10]=py;
                output[11]=pz;
                f32 a=(i&1) ? -1.0f : 1.0f;
                f32 s0=d0*a;
                output[9]+=a0*s0;
                output[10]+=a1*s0;
                output[11]+=a2*s0;
                f32 b=(i&2) ? -1.0f : 1.0f;
                f32 s1=d1*b;
                output[9]+=b0*s1;
                output[10]+=b1*s1;
                output[11]+=b2*s1;
                u8* dbg = lbl_80435020;
                if (dbg != 0) {
                    f32 u10 = *(f32*)((u8*)arg1+0x10);
                    f32 u14 = *(f32*)((u8*)arg1+0x14);
                    void* u4 = *(void**)((u8*)arg1+4);
                    f32 len = rows[row][3];
                    *(void**)(dbg+0xc)=output;
                    *(void**)(dbg+0x4)=u4;
                    *(s32*)(dbg+0x8)=0;
                    *(u32*)(dbg+0x18)=0x54554245;
                    *(f32*)(dbg+0x10)=u10;
                    *(f32*)(dbg+0x14)=u14;
                    *(s32*)(dbg+0x20)=0x64;
                    *(s32*)(dbg+0x1c)=0;
                    *(f32*)(dbg+0x24)=0.75f;
                    *(f32*)(dbg+0x28)=len;
                    *(void**)(dbg+0x0)=sTubeShapeVtable;
                }
                result=(result | resolveCapsulePairContact(dbg,arg0,1,arg1)) != 0;
            }
        }
    }
    return result;
}
/* CodeWarrior scalar deleting-destructor helper: free `object` via operator delete (MemFreeRing mode 3) when `shouldDestroy` is positive, then return the pointer. */
extern "C" s32 freeObjectWhenRequested(s32 object, s32 shouldDestroy) {
    if (object != 0 && shouldDestroy > 0) {
        fn_80128668();
    }
    return object;
}

#pragma push
#pragma scheduling on
extern "C" s32 fn_8019E874(void* arg0, void** arg1, void* arg2, f32 f1, f32 f2, f32 f3, f32 f4) {
    s32 kind = *(s32*)((u8*)arg0 + 0x20);
    Vec p;
    Vec d;
    if (kind == 0x73) goto dispatch;
    if (kind != 0x74) goto main;
dispatch:
    return fn_8019E500(arg0, arg1);
main:
    Fn8019E874Xf b = *((Fn8019E874Obj*)arg1)->GetXf();
    Fn8019E874Xf a = **(Fn8019E874Xf**)((u8*)arg0 + 0xC);
    f32 dx = a.pos.x - b.pos.x;
    f32 dy = a.pos.y - b.pos.y;
    f32 dz = a.pos.z - b.pos.z;
    p.x = a.pos.x;
    p.y = a.pos.y;
    p.z = a.pos.z;
    d.x = dx;
    d.y = dy;
    d.z = dz;
    f32 neg;
    f32 lim = *(f32*)((u8*)arg0 + 0x28);
    neg = -lim;
    f32 t = -PSVECDotProduct((Vec*)&a.m[6], &d);
    lim = (lim < t) ? lim : t;
    lim = (lim > neg) ? lim : neg;
    p.x += a.m[6] * lim;
    p.y += a.m[7] * lim;
    p.z += a.m[8] * lim;
    return fn_8019B4D8(arg0, arg1, &p, 0, *(f32*)((u8*)arg0 + 0x24));
}
#pragma pop
extern "C" s32 fn_8019E874(void*, void**, void*, f32, f32, f32, f32);
extern void resolveSphereOverlap(void*, void*, void*, s32, s32, void*, f32, f32);
extern void pushOutPointPair(void*, s32, s32, s32, f32);
#pragma use_lmw_stmw off
/* 'BOX ' shape handler: take the offset from the box node's transform to the object's own shape transform (+0x24/+0x28/+0x2C, kept in the volatile stack slots the match needs) and resolve the contact through fn_8019E874, reporting whether it reacted. */ extern "C" s32 resolveBoxShapeContact(void* object, void* shapeNode) {
    void* boxXf;
    void* ownXf;
    f32 ownZ;
    f32 deltaY;
    f32 ownY;
    f32 deltaX;
    volatile f32 sp[9];
    s32 hit = 0;

    boxXf = ((Fn8019EA7CDispatch*)shapeNode)->Get();
    ownXf = *(void**)((u8*)object + 0xC);
    ownY = *(f32*)((u8*)ownXf + 0x28);
    deltaX = *(f32*)((u8*)ownXf + 0x24) - *(f32*)((u8*)boxXf + 0x24);
    ownZ = *(f32*)((u8*)ownXf + 0x2C);
    deltaY = ownY - *(f32*)((u8*)boxXf + 0x28);
    sp[6] = deltaX;
    sp[1] = deltaY;
    sp[5] = ownZ - *(f32*)((u8*)boxXf + 0x2C);
    hit = (hit | fn_8019E874(object, (void**)shapeNode, ownXf, ownZ, deltaY, ownY, deltaX)) != 0;
    return hit;
}
#pragma use_lmw_stmw on
/* Byte-swap all four 16-bit fields of each 8-byte hierarchy node in a SOLB resource's table, recursing into the four children of every node whose child-start index (+4) is non-zero. */ extern "C" void byteSwapHierarchyNodes(s32 baseRaw, s32 index) {
    u8 *base = (u8 *)baseRaw;
    u32 offset = index * 8;
    u8 *node = base + offset;
    u8 temp;

    /* Byte-swap the four 16-bit fields of this 8-byte node, then recurse into
       four children starting at the child index stored in the node's third
       field (offset 4) when it is non-zero. */
    temp = base[offset];
    base[offset] = node[1];
    node[1] = temp;

    temp = node[2]; node[2] = node[3]; node[3] = temp;
    temp = node[4]; node[4] = node[5]; node[5] = temp;
    temp = node[6]; node[6] = node[7]; node[7] = temp;

    if (*(u16 *)(node + 4) != 0) {
        s32 child;
        for (child = 0; child < 4; child++) {
            byteSwapHierarchyNodes(baseRaw, *(u16 *)(node + 4) + child);
        }
    }
}

/* Call virtual slot 0x48 on the sub-object at owner+4, if present. */ extern "C" void invokeSubObjectSlot48(void* owner) {
    /* Invoke the slot-0x48 (v16) hook on the sub-object held at +4 of the owner, if present. */
    VTab19* part = *(VTab19**)((u8*)owner + 4);
    if (part == NULL) {
        return;
    }
    part->v16();
}

#pragma scheduling on
/* Shape hit dispatcher: when the shape has a rigid body at +4, forward the hit to
 * applyExternalImpulse (body, shape as sourceId, mergeKey, direction, contact, tag,
 * contactOverride, owner; the float magnitude passes through in f1); otherwise, when
 * the shape's soevent id at +8 is set, fire hitSoeventTrigger(id, contact, owner,
 * direction) for the sound event instead. */
extern "C" void dispatchShapeHit(void *shape, s32 mergeKey, s32 direction, s32 contact, s32 tag, s32 contactOverride, s32 owner) {
    s32 obj = *(s32 *)((u8 *)shape + 4);
    if (obj != 0) {
        /* Eight arguments although the declaration above lists seven: the extra `owner` rides in
           r10, so the call has to go through a cast to compile - keep it that way. */
        ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32))applyExternalImpulse)(obj, (s32)shape, mergeKey, direction, contact, tag, contactOverride, owner);
    } else if ((obj = *(s32 *)((u8 *)shape + 8)) != 0) {
        hitSoeventTrigger(obj, contact, owner, direction);
    }
}
#pragma scheduling reset
/* Invoke the slot-0x4C hook on the sub-object held at +4 of owner, if present (pairs with invokeSubObjectSlot48). */ extern "C" void invokeSubObjectSlot4C(void* owner) {
    /* Invoke the slot-0x4C hook on the sub-object held at +4 of the owner, if present. */
    VTab19* part = *(VTab19**)((u8*)owner + 4);
    if (part == NULL) {
        return;
    }
    part->slot0x4C();
}

/* Store value at +8, then tail-call the object's slot-0x34 virtual with value+4. */ extern "C" void storeValueAndInvokeSlot34(VTab13* this_, s32 stored) {
    /* Store value at +8 and forward value+4 to this object's slot-0x34 virtual method. */
    *(s32*)((u8*)this_ + 8) = stored;
    this_->slot0x34(stored + 4);
}

extern "C" void applyExternalImpulse(s32, s32, s32, s32, s32, s32, s32);
/* Virtual slot-0x34 setter: store the shape's frame index at +0xC. */ extern "C" void setShapeFrame(void* shape, s32 frame) {
    /* Store `value` into the 32-bit field at offset +0xC of `obj`. */
    *(s32*)((u8*)shape + 0xC) = frame;
}

extern char sBaseShapeVtable[];
#pragma use_lmw_stmw off
/* Shared base-shape constructor: install sBaseShapeVtable at +0, byte-swap the five packed 32-bit words at +0x10..+0x23 when `byteSwap` is set (data loaded from file is big-endian), then set +8 = owner, +4 = 0 and +0xC = owner + 4. */ extern "C" void initBaseShape(void* shape, s32 owner, s32 byteSwap) {
    /* Shared base constructor: install the vtable at +0, optionally byte-swap
     * the five packed 32-bit words at +0x10..+0x23 (endian conversion of data
     * loaded from file), then set +8 = owner, +4 = 0 and +0xC = owner + 4. */
    // Bytes saved aside while reversing each word: b18 is the byte at 0x18,
    // etc. The first byte of each word is declared before its second so each
    // gets its own register and all ten reads happen before any write.
    u8 b18, b10, b14, b20, b1c;
    u8 b19, b11, b15, b21, b1d;
    *(void**)shape = &sBaseShapeVtable;
    if (byteSwap != 0) {
        b18 = *(u8*)((u8*)shape + 0x18);
        b19 = *(u8*)((u8*)shape + 0x19);
        b10 = *(u8*)((u8*)shape + 0x10);
        b11 = *(u8*)((u8*)shape + 0x11);
        b14 = *(u8*)((u8*)shape + 0x14);
        b15 = *(u8*)((u8*)shape + 0x15);
        b20 = *(u8*)((u8*)shape + 0x20);
        b21 = *(u8*)((u8*)shape + 0x21);
        b1c = *(u8*)((u8*)shape + 0x1c);
        b1d = *(u8*)((u8*)shape + 0x1d);
        *(u8*)((u8*)shape + 0x18) = *(u8*)((u8*)shape + 0x1b);
        *(u8*)((u8*)shape + 0x1b) = b18;
        *(u8*)((u8*)shape + 0x19) = *(u8*)((u8*)shape + 0x1a);
        *(u8*)((u8*)shape + 0x1a) = b19;
        *(u8*)((u8*)shape + 0x10) = *(u8*)((u8*)shape + 0x13);
        *(u8*)((u8*)shape + 0x13) = b10;
        *(u8*)((u8*)shape + 0x11) = *(u8*)((u8*)shape + 0x12);
        *(u8*)((u8*)shape + 0x12) = b11;
        *(u8*)((u8*)shape + 0x14) = *(u8*)((u8*)shape + 0x17);
        *(u8*)((u8*)shape + 0x17) = b14;
        *(u8*)((u8*)shape + 0x15) = *(u8*)((u8*)shape + 0x16);
        *(u8*)((u8*)shape + 0x16) = b15;
        *(u8*)((u8*)shape + 0x20) = *(u8*)((u8*)shape + 0x23);
        *(u8*)((u8*)shape + 0x23) = b20;
        *(u8*)((u8*)shape + 0x21) = *(u8*)((u8*)shape + 0x22);
        *(u8*)((u8*)shape + 0x22) = b21;
        *(u8*)((u8*)shape + 0x1c) = *(u8*)((u8*)shape + 0x1f);
        *(u8*)((u8*)shape + 0x1f) = b1c;
        *(u8*)((u8*)shape + 0x1d) = *(u8*)((u8*)shape + 0x1e);
        *(u8*)((u8*)shape + 0x1e) = b1d;
    }
    *(s32*)((u8*)shape + 8) = owner;
    *(s32*)((u8*)shape + 4) = 0;
    *(s32*)((u8*)shape + 0xC) = owner + 4;
}
 #pragma use_lmw_stmw on
 
 
 
/* Sphere shape constructor: run the shared base-shape constructor and install
 * sSphrShapeVtable; when the parameters came from a file (byteSwap) reverse the bytes
 * of the packed radius word (+0x24) and of the three words at +0x28..+0x33, adding the
 * 3.35 radius offset for shape id 0x3EB. Then clear the derived floats at
 * +0x34..+0x48, the one at +0x50 and the flag byte at +0x4C. */
extern "C" void* initSphereShape(void* shape, void* owner, s32 byteSwap) {
    ((void(*)(void*,s32,s32))initBaseShape)(shape, (s32)owner, byteSwap);
    *(void**)shape = &sSphrShapeVtable;
    if (byteSwap != 0) {
        u8 *params = (u8 *)shape + 0x24;
        u8 first = params[0];
        u8 second = params[1];
        params[0] = params[3];
        params[3] = first;
        params[1] = params[2];
        params[2] = second;
        for (s32 i = 0; i < 3; i++) {
            u8 *word = (u8 *)shape + 0x28 + i * 4;
            for (s32 j = 0; j < 2; j++) {
                u8 t = word[j];
                word[j] = word[3 - j];
                word[3 - j] = t;
            }
        }
        if (*(s32*)((u8*)shape + 0x20) == 0x3EB)
            *(f32*)((u8*)shape + 0x24) += floatThreePointThreeFive;
    }
    *(u8*)((u8*)shape + 0x4C) = 0;
    *(f32*)((u8*)shape + 0x34) = 0.0f;
    *(f32*)((u8*)shape + 0x38) = 0.0f;
    *(f32*)((u8*)shape + 0x3C) = 0.0f;
    *(f32*)((u8*)shape + 0x40) = 0.0f;
    *(f32*)((u8*)shape + 0x44) = 0.0f;
    *(f32*)((u8*)shape + 0x48) = 0.0f;
    *(f32*)((u8*)shape + 0x50) = 0.0f;
    return shape;
}
/* Add the translation vector held in source (+0x30) into the destination Vec,
 * component by component. */
/* Add the translation vector at offsetVector+0x30 into a Vec's x, y, z components. */ extern "C" void addOffsetVector(void* offsetVector, Vec* vec) {
    vec->x += *(f32*)((u8*)offsetVector + 0x30);
    vec->y += *(f32*)((u8*)offsetVector + 0x34);
    vec->z += *(f32*)((u8*)offsetVector + 0x38);
}

/* Rotate the object's local input point (+0x28) by the world 3x3 matrix at +0xC and add that matrix's
 * translation (m[9..11]), leaving the world-space result in the object's output point (+0x34).
 * The first branch is the in-place case: the point is read into temporaries before being overwritten. */
extern "C" void transformInputToWorld(void* effect) {
    struct EffectPoint {
        char pad0[0xC];
        f32* matrix;
        char pad10[0x18];
        Vec input;
        volatile Vec output;
    };
    EffectPoint* self = (EffectPoint*)effect;
    f32* mtx = self->matrix;
    if (&self->output == (volatile Vec*)&self->input) {
        float px, py, pz;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = mtx[3]; m11 = mtx[4]; m12 = mtx[5]; m00 = mtx[0]; m01 = mtx[1]; m02 = mtx[2]; m20 = mtx[6]; m21 = mtx[7]; m22 = mtx[8];
        px = self->input.x; py = self->input.y; pz = self->input.z;
        self->output.x = pz * m20 + (px * m00 + py * m10);
        self->output.y = pz * m21 + (px * m01 + py * m11);
        self->output.z = pz * m22 + (px * m02 + py * m12);
    } else {
        float px, py, pz;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = mtx[3]; m00 = mtx[0]; m20 = mtx[6];
        px = self->input.x; py = self->input.y; pz = self->input.z;
        self->output.x = pz * m20 + (px * m00 + py * m10);
        m11 = mtx[4]; m01 = mtx[1]; m21 = mtx[7];
        self->output.y = pz * m21 + (px * m01 + py * m11);
        m12 = mtx[5]; m02 = mtx[2]; m22 = mtx[8];
        self->output.z = pz * m22 + (px * m02 + py * m12);
    }
    self->output.x += mtx[9];
    self->output.y += mtx[10];
    self->output.z += mtx[11];
}

#define gZeroFloat s_floatZero /* 0.0f, shared constant in .sdata2 */
/* Reset a collision shape's cached contact state: zero the six contact floats at +0x34..+0x48 and clear the active flag at +0x4C. */ extern "C" void resetShapeContactCache(void* sphereShape) {
    /* Reset a collision shape's cached runtime state: zero the two stored
       contact vectors at +0x34..+0x48 and clear the active flag at +0x4C. */
    f32 zero = gZeroFloat;
    *(u8*)((u8*)sphereShape + 0x4C) = 0;
    *(f32*)((u8*)sphereShape + 0x40) = zero;
    *(f32*)((u8*)sphereShape + 0x44) = zero;
    *(f32*)((u8*)sphereShape + 0x48) = zero;
    *(f32*)((u8*)sphereShape + 0x34) = zero;
    *(f32*)((u8*)sphereShape + 0x38) = zero;
    *(f32*)((u8*)sphereShape + 0x3C) = zero;
}
#undef gZeroFloat

/* Run the collision handler for a shape, chosen by its 4-char type tag at +0x18; RAGD is ignored and an unknown tag panics. */ extern "C" void dispatchShapeCollision(void *object, void *shape) {
    /* Dispatch a collision/shape query by the 4-character type tag stored at arg1+0x18. */
    struct DispatchA { virtual void v0(); virtual void v1(); virtual void Call(void *); };
    struct DispatchB { virtual void u0(); virtual void u1(); virtual void Call(void *); };
    struct DispatchC { virtual void w0(); virtual void w1(); virtual void Call(void *); };
    s32 shapeType = *(s32 *)((u8 *)shape + 0x18);
    switch (shapeType) {
    case 'FLSR':
        applySphereInfluence(object, shape);
        return;
    case 'SPHR':
        resolveSphereContact(object, shape, 0, 0);
        return;
    case 'TUBE':
        testShapeNodeContact(object, (s32)shape);
        return;
    case 'BOX ':
        fn_8019BD54(object, shape, 0, 0);
        return;
    case 'GRUP':
        ((DispatchB *)shape)->Call(object);
        return;
    case 'RING':
        fn_8019C854(object, shape);
        return;
    case 'POLY':
        ((DispatchA *)shape)->Call(object);
        return;
    case 'PMSH':
        ((DispatchC *)shape)->Call(object);
        return;
    case 'RAGD':
        break;
    default:
        Abend_Panic(lbl_803335EC, shapeType);
        break;
    }
}

/* Forward to the collision-response helper probeShapeContact, supplying obj's embedded
 * position vector (obj+0x34), its result vector (obj+0x40) and the scale at obj+0x24. */
/* Forward to the collision-response helper probeShapeContact with the shape's position (+0x34), result vector (+0x40) and scale (+0x24). */ extern "C" void applyShapeCollisionResponse(void* obj) {
    probeShapeContact(obj, (u8*)obj + 0x34, (u8*)obj + 0x40, *(f32*)((u8*)obj + 0x24));
}

/* Forward to the collision-response helper intersectRaySphere, supplying obj's embedded
 * position vector (obj+0x34) and radius/scale (obj+0x24); arg1-arg4 pass through. */
/* Run intersectRaySphere against this shape's sphere: center at +0x34, radius at +0x24; the ray args pass through. */ extern "C" void intersectRayWithShapeSphere(void *obj, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    ((s32 (*)(s32, s32, s32, s32, void *, void *, f32))intersectRaySphere)(arg1, arg2, arg3, arg4, (u8 *)obj + 0x34, obj, *(f32 *)((u8 *)obj + 0x24));
}

#pragma push
#pragma scheduling 603
extern "C" void fn_8019F1D4(void* arg0, void* arg1, void* arg2) {
    volatile f32* out1 = (volatile f32*)arg1;
    volatile f32* out2 = (volatile f32*)arg2;
    volatile f32 inputA[2];
    volatile f32 inputB[4];
    f32 y2;
    f32 y1;
    f32 y0;
    f32 x2;
    f32 x1;
    f32 x0;
    f32 right;
    f32 mid;
    f32 left;
    f32 scaleA;
    f32 width;
    width = *(f32*)((u8*)arg0 + 0x24);
    mid = *(f32*)((u8*)arg0 + 0x38);
    left = *(f32*)((u8*)arg0 + 0x34);
    scaleA = width * sNegOne;
    right = *(f32*)((u8*)arg0 + 0x3C);
    x0 = left + scaleA;
    x1 = mid + scaleA;
    x2 = right + scaleA;
    y0 = left + width * s_floatOne;
    y1 = mid + width * s_floatOne;
    y2 = right + width * s_floatOne;
    inputA[0] = width;
    inputA[1] = width;
    out1[0] = x0;
    out1[1] = x1;
    out1[2] = x2;
    inputB[0] = width;
    inputB[1] = left;
    inputB[2] = mid;
    inputB[3] = right;
    out2[0] = y0;
    out2[1] = y1;
    out2[2] = y2;
}
/* Draw the shape's beam sphere: clamp its +0x24 radius to a 0.2 minimum (lbl_80562300) and draw a red (gShapeBeamColor) sphere at its +0x34 position. */ extern "C" void drawShapeBeamSphere(void *shape) {
    extern f32 lbl_80562300;
    extern s32 gShapeBeamColor;
    extern void drawSphereAt(void*, s32, f32);
    /* Clamp the shape's +0x24 scale to a minimum of 0.2, then pass its +0x34
       position and the clamped scale to drawSphereAt via handle gShapeBeamColor. */
    f32 scale = *(f32*)((u8*)shape + 0x24);
    scale = (scale > lbl_80562300) ? scale : lbl_80562300;
    drawSphereAt((u8*)shape + 0x34, gShapeBeamColor, scale);
}

extern "C" void Abend_Log(const char *, ...);
extern const char lbl_80333614[];
extern u8 lbl_80562374;
extern u8 lbl_80562375;
extern u8 lbl_80562376;
extern u8 lbl_80562377;
extern u8 lbl_80562378;
extern "C" void dispatchShapeInfluence(s32 context, void *shape) {
    /* Dispatch a collision-influence pass from the shape's 4-char type tag at
     * +0x18: FLSR floor, SPHR sphere, TUBE, BOX, GRUP/POLY virtual Call, RING;
     * RAGD is ignored and an unknown tag raises an error with its text. */
    u32 shapeType = *(u32 *)((u8 *)shape + 0x18);
    switch (shapeType) {
    case 'FLSR':
        applyFloorInfluence((void *)context, shape);
        return;
    case 'SPHR':
        applySphereInfluence(shape, (void *)context);
        return;
    case 'TUBE':
        aimShapeRadiusAtObject(shape, (void *)context);
        return;
    case 'BOX ':
        applyBoxInfluence((void *)context, shape, 0, 0);
        return;
    case 'GRUP':
    case 'POLY':
        ((Fn801A401CDispatch *)shape)->Call((void *)context);
        return;
    case 'RING':
        applyRingInfluence((void *)context, shape);
        return;
    case 'RAGD':
        break;
    default: {
        u8 tagText[5] = {
            lbl_80562374,
            lbl_80562375,
            lbl_80562376,
            lbl_80562377,
            lbl_80562378
        };
        *(u32 *)tagText = *(u32 *)((u8 *)shape + 0x18);
        Abend_Log(lbl_80333614, tagText);
        return;
    }
    }
}

/* Unreferenced empty stub (blr) in the collision/shape-dispatch unit; no callers in source. */ extern "C" void noopStub8019F3D0(void) {
    /* Empty stub (no operation). */
}

extern "C" s32 fn_80128668(void);
/* If ptr is set and count is positive, free the object (fn_80128668 receives
 * ptr in r3); always return ptr unchanged. */
/* CodeWarrior scalar deleting-destructor helper: free `object` via operator delete (MemFreeRing mode 3) when `shouldDestroy` is positive, then return the pointer. */ extern "C" s32 freeShapeWhenRequested(s32 object, s32 shouldDestroy) {
    if (object != 0 && shouldDestroy > 0) {
        fn_80128668();
    }
    return object;
}

#pragma scheduling on
extern "C" void fn_8019F414(void *arg0) {
    extern void addOffsetVector(void*, void*);
    extern void transformInputToWorld(void*);
    struct MyVec {
        f32 x, y, z;
    };
    struct Sub {
        u8 pad0[0xC];
        f32 offset;
        u8 pad10[0x20];
        MyVec pos;
    };
    struct Parent {
        u8 pad0[0x30];
        MyVec pos;
    };
    struct Obj {
        u8 pad0[0x4];
        Parent *parent;
        u8 pad8[0x1C];
        f32 radius;
        MyVec pos;
        u8 pad34[0x20];
        Sub *sub;
        f32 xOffset;
    };
    Obj *obj = (Obj *)arg0;
    Parent *parent = obj->parent;
    Sub *sub = obj->sub;
    MyVec sp = sub->pos;
    sp.x -= parent->pos.x;
    sp.y -= parent->pos.y;
    sp.z -= parent->pos.z;
    sp.x += obj->xOffset;
    sp.y += (obj->radius + 0.06f) + sub->offset;
    obj->pos.x = sp.x;
    obj->pos.y = sp.y;
    obj->pos.z = sp.z;
    if (parent != 0) {
        addOffsetVector(parent, &obj->pos);
    }
    transformInputToWorld(obj);
}
#pragma push
#pragma dont_inline off
#pragma inline_depth(8)
/* Invokes the surface sub-object's slot-0x4C hook, then writes inputVec minus its component along the surface normal (sub-object at +0xC, normal at its +0xC) into the result slots. */ extern "C" void projectVecOntoSurfacePlane(void *surface, void *inputVec) {
    invokeSubObjectSlot4C(surface);
    f32 scale = -PSVECDotProduct(
        (const Vec *)((u8 *)*(void **)((u8 *)surface + 0xC) + 0xC),
        (const Vec *)inputVec);
    const f32 *normal = (const f32 *)((u8 *)*(void **)((u8 *)surface + 0xC) + 0xC);
    const f32 *vec = (const f32 *)inputVec;
    f32 x = vec[0] + normal[0] * scale;
    f32 y = vec[1] + normal[1] * scale;
    f32 z = vec[2] + normal[2] * scale;
    f32 scratch[3];
    fn8019F4D4Store(scratch, x, y, z);
}
#pragma pop
/* Tail-call thunk: forwards unchanged to applyShapeCollisionResponse, which dispatches to the probeShapeContact physics routine. */
/* Tail-call alias of applyShapeCollisionResponse (shape-contact physics dispatch); no direct callers found in source. */ extern "C" void shapeCollisionResponseAlias(void) {
    applyShapeCollisionResponse();
}

#pragma processor 750
#pragma scheduling on
extern "C" void *fn_8019F564(void *arg0, s32 arg1, const void *arg2, s32 arg3, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f)
{
  extern char lbl_80333A58[];
  f32 m = (e > f) ? e : f;
  s32 *temp;
  if (d > m)
  {
    m = d;
  }
  temp = (s32 *) (((u8 *) arg0) + 0xC);
  *temp = arg1;
  *((s32 *) (((u8 *) arg0) + 4)) = arg3;
  *((s32 *) (((u8 *) arg0) + 0x18)) = 0x53504852;
  *((s32 *) (((u8 *) arg0) + 8)) = 0;
  *((f32 *) (((u8 *) arg0) + 0x10)) = a;
  *((f32 *) (((u8 *) arg0) + 0x14)) = b;
  *((s32 *) (((u8 *) arg0) + 0x20)) = 100;
  *((s32 *) (((u8 *) arg0) + 0x1C)) = 0;
  {
    f32 pz;
    f32 py;
    f32 px;
    f32 rad;
    px = *((f32 *) arg2);
    py = *((f32 *) (((u8 *) arg2) + 4));
    pz = *((f32 *) (((u8 *) arg2) + 8));
    rad = 0.5f * m;
    *((void **) arg0) = &sSphrShapeVtable;
    *((f32 *) (((u8 *) arg0) + 0x24)) = rad;
    *((f32 *) (((u8 *) arg0) + 0x34)) = 0.0f;
    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
    *((f32 *) (((u8 *) arg0) + 0x3C)) = 0.0f;
    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
    *((f32 *) (((u8 *) arg0) + 0x44)) = 0.0f;
    *((f32 *) (((u8 *) arg0) + 0x48)) = 0.0f;
    *((u8 *) (((u8 *) arg0) + 0x4C)) = 0;
    *((f32 *) (((u8 *) arg0) + 0x50)) = 0.0f;
    *((f32 *) (((u8 *) arg0) + 0x28)) = px;
    *((f32 *) (((u8 *) arg0) + 0x2C)) = py;
    *((f32 *) (((u8 *) arg0) + 0x30)) = pz;
  }
  if (arg3)
  {
    addOffsetVector((void *) arg3, (Vec *) (((u8 *) arg0) + 0x28));
  }
  *((void **) arg0) = &lbl_80333A58;
  *((f32 *) (((u8 *) arg0) + 0x54)) = c;
  *((f32 *) (((u8 *) arg0) + 0x58)) = 0.5f * d;
  *((f32 *) (((u8 *) arg0) + 0x5C)) = 0.5f * e;
  *((f32 *) (((u8 *) arg0) + 0x60)) = 0.5f * f;
  *((f32 *) (((u8 *) arg0) + 0x64)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x68)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x6C)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x70)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x74)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x78)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x7C)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x80)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x84)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x88)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x8C)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x90)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x94)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x98)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0x9C)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0xA0)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0xA4)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0xA8)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0xAC)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0xB0)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0xB4)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0xB8)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0xBC)) = 0.0f;
  *((f32 *) (((u8 *) arg0) + 0xC0)) = 0.0f;
  return arg0;
}
/* Reset a shape: reinitialize its base state, then clear the 24 cached contact floats at +0x64..+0xC0. */ extern "C" void resetShapeCache(void *shape) {
    /* Reset object fields by reinitializing its base state and zeroing the float block at +0x64..+0xC0. */
    f32 zero;

    resetShapeContactCache(shape);
    zero = s_floatZero;
    *(f32 *)((u8 *)shape + 0x64) = zero;
    *(f32 *)((u8 *)shape + 0x68) = zero;
    *(f32 *)((u8 *)shape + 0x6C) = zero;
    *(f32 *)((u8 *)shape + 0x70) = zero;
    *(f32 *)((u8 *)shape + 0x74) = zero;
    *(f32 *)((u8 *)shape + 0x78) = zero;
    *(f32 *)((u8 *)shape + 0x7C) = zero;
    *(f32 *)((u8 *)shape + 0x80) = zero;
    *(f32 *)((u8 *)shape + 0x84) = zero;
    *(f32 *)((u8 *)shape + 0x88) = zero;
    *(f32 *)((u8 *)shape + 0x8C) = zero;
    *(f32 *)((u8 *)shape + 0x90) = zero;
    *(f32 *)((u8 *)shape + 0x94) = zero;
    *(f32 *)((u8 *)shape + 0x98) = zero;
    *(f32 *)((u8 *)shape + 0x9C) = zero;
    *(f32 *)((u8 *)shape + 0xA0) = zero;
    *(f32 *)((u8 *)shape + 0xA4) = zero;
    *(f32 *)((u8 *)shape + 0xA8) = zero;
    *(f32 *)((u8 *)shape + 0xAC) = zero;
    *(f32 *)((u8 *)shape + 0xB0) = zero;
    *(f32 *)((u8 *)shape + 0xB4) = zero;
    *(f32 *)((u8 *)shape + 0xB8) = zero;
    *(f32 *)((u8 *)shape + 0xBC) = zero;
    *(f32 *)((u8 *)shape + 0xC0) = zero;
}

extern "C" f64 getGroundHeightAt(void*, f32, f32);
extern "C" void noopCollisionContactHook(void*, Vec*, Vec*);
extern "C" void applyForceAtPoint(s32, Vec*, s32);
extern "C" f64 fmodThunk(f32, f64);
extern "C" f64 sin(f64);
extern f32 lbl_80562380, lbl_80562384, lbl_80562388, sCurrentGameTime, lbl_8056238C, lbl_80562398, lbl_8056239C, lbl_805623A0, lbl_805623A4, lbl_805623A8, lbl_805623AC, lbl_805623B0, lbl_805623B4, fltTwo;
extern f64 lbl_80562390;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void fn_8019F780(void *arg0) {
    struct Self {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5(Vec *, Vec *, s32, s32);
        virtual void v6(s32, Vec *, Vec *, s32, s32, s32, f32);
        u8 *body;
        u8 pad08[4];
        f32 *mtx;
        f32 stiffness;
        u8 pad14[0x10];
        f32 radius;
        u8 pad28[0x0c];
        Vec pos;
        u8 pad40[0x0c];
        u8 inWater;
        u8 pad4d[3];
        f32 waterY;
        f32 friction;
        Vec halfExtents;
        Vec slip[8];
    };
    Self *self = (Self *)arg0;
    u8 *body = self->body;
    Vec q;
    Vec hit;
    Vec nrm;
    s32 sp8;
    q.x = self->pos.x;
    q.y = self->pos.y;
    q.z = self->pos.z;
    if (probeContactTwice(body + 0x6c, &q, &hit, (s32)&nrm, (s32)&sp8, self->radius + 1.5f) != 0) {
        if (sp8 == 7) {
            if (self->inWater == 0) {
                Vec sp84;
                velocityAtPoint((s32)body, &sp84, (s32)&hit);
                noopCollisionContactHook(arg0, &hit, &sp84);
                self->inWater = 1;
            }
            self->waterY = hit.y;
        } else {
            Vec c[8];
            Vec *pc = c;
            Vec *ps = c;
            Vec *slip = self->slip;
            u8 *selfSlip = (u8 *)self;
            s32 i;
            self->inWater = 0;
            { f32 z = -self->halfExtents.z, y = -self->halfExtents.y, x = -self->halfExtents.x; c[0].y = y; c[0].x = x; c[0].z = z; }
            { f32 z = -self->halfExtents.z, y = -self->halfExtents.y, x =  self->halfExtents.x; c[1].x = x; c[1].y = y; c[1].z = z; }
            { f32 z = -self->halfExtents.z, x = -self->halfExtents.x, y =  self->halfExtents.y; c[2].y = y; c[2].x = x; c[2].z = z; }
            { f32 z = -self->halfExtents.z, x =  self->halfExtents.x, y =  self->halfExtents.y; c[3].x = x; c[3].y = y; c[3].z = z; }
            { f32 y = -self->halfExtents.y, x = -self->halfExtents.x, z =  self->halfExtents.z; c[4].z = z; c[4].x = x; c[4].y = y; }
            { f32 y = -self->halfExtents.y, x =  self->halfExtents.x, z =  self->halfExtents.z; c[5].x = x; c[5].y = y; c[5].z = z; }
            { f32 x = -self->halfExtents.x, y =  self->halfExtents.y, z =  self->halfExtents.z; c[6].y = y; c[6].x = x; c[6].z = z; }
            { f32 z =  self->halfExtents.z, y =  self->halfExtents.y, x =  self->halfExtents.x; c[7].x = x; c[7].y = y; c[7].z = z; }
            for (i = 0; i < 8; i++, pc++, ps++, slip++, selfSlip += 0xc) {
                Vec w;
                Vec delta;
                f32 *m = self->mtx;
                f32 dist;
                Vec *dst = &w;
                if (dst == pc) {
                    f32 cx, cy, cz;
                    f32 m0, m3, m6, m1, m4, m7, m2, m5, m8;
                    m3 = m[3]; m4 = m[4]; m5 = m[5];
                    m0 = m[0]; m1 = m[1]; m2 = m[2];
                    m6 = m[6]; m7 = m[7]; m8 = m[8];
                    cx = ps->x; cy = ps->y; cz = ps->z;
                    f32 tx = cz * m6 + (cx * m0 + cy * m3);
                    f32 ty = cz * m7 + (cx * m1 + cy * m4);
                    f32 tz = cz * m8 + (cx * m2 + cy * m5);
                    dst->x = tx;
                    dst->y = ty;
                    dst->z = tz;
                } else {
                    f32 m3 = m[3], m0 = m[0], cx = ps->x, cy = ps->y, m6 = m[6], cz = ps->z;
                    dst->x = cz * m6 + (cx * m0 + cy * m3);
                    f32 m4 = m[4], m1 = m[1], m7 = m[7];
                    dst->y = cz * m7 + (cx * m1 + cy * m4);
                    f32 m5 = m[5], m2 = m[2], m8 = m[8];
                    dst->z = cz * m8 + (cx * m2 + cy * m5);
                }
                w.x += m[9];
                w.y += m[10];
                w.z += m[11];
                hit.x = w.x;
                hit.z = w.z;
                hit.y = getGroundHeightAt(body + 0x6c, w.x, w.z);
                delta.x = hit.x - w.x;
                delta.y = hit.y - w.y;
                delta.z = hit.z - w.z;
                dist = PSVECDotProduct(&delta, &nrm);
                if (dist > 0.0f) {
                    Vec sp60;
                    Vec sp54;
                    Vec v48;
                    Vec v3c;
                    f32 d2, fac, push, lim, mag, k;
                    velocityAtPoint((s32)body, &sp60, (s32)&w);
                    d2 = PSVECDotProduct(&sp60, &nrm);
                    fac = -d2;
                    sp54.x = sp60.x + nrm.x * fac;
                    sp54.y = sp60.y + nrm.y * fac;
                    sp54.z = sp60.z + nrm.z * fac;
                    slip->x += sp54.x * 0.01668335f;
                    slip->y += sp54.y * 0.01668335f;
                    slip->z += sp54.z * 0.01668335f;
                    mag = PSVECMag(slip);
                    if (mag > 0.02f) {
                        f32 s = 0.02f / mag;
                        slip->x *= s;
                        slip->y *= s;
                        slip->z *= s;
                    }
                    push = dist * self->stiffness * (d2 < 0.0f ? 1.0f : 0.2f);
                    v48.x = nrm.x * push;
                    v48.y = nrm.y * push;
                    v48.z = nrm.z * push;
                    k = -3.0f * *(f32 *)(body + 0xd4);
                    v3c.x = sp54.x * k;
                    v3c.y = sp54.y * k;
                    v3c.z = sp54.z * k;
                    lim = -30.0f * *(f32 *)(body + 0xd4);
                    v3c.x += slip->x * lim;
                    v3c.y += slip->y * lim;
                    v3c.z += slip->z * lim;
                    mag = PSVECMag(&v3c);
                    lim = push * self->friction;
                    if (mag > lim) {
                        f32 s = lim / mag;
                        v3c.x *= s;
                        v3c.y *= s;
                        v3c.z *= s;
                    }
                    v48.x += v3c.x;
                    v48.y += v3c.y;
                    v48.z += v3c.z;
                    self->v5(&v48, &w, sp8, 0);
                    mag = computeContactImpulse(body + 0x60, (f32 *)&sp60, body + 0x148, (f32 *)&w, (f32 *)&nrm, *(f32 *)(body + 0xd4), 0.0f);
                    if (mag > 0.0f) {
                        Vec v30;
                        v30.x = nrm.x * mag;
                        v30.y = nrm.y * mag;
                        v30.z = nrm.z * mag;
                        if (0.001f > dist) dist = 0.001f;
                        self->v6(0, &v30, &w, sp8, 0, 0, dist);
                    }
                } else {
                    ((Self *)selfSlip)->slip[0].x = 0.0f;
                    ((Self *)selfSlip)->slip[0].y = 0.0f;
                    ((Self *)selfSlip)->slip[0].z = 0.0f;
                }
            }
        }
    } else {
        s32 i;
        for (i = 0; i < 8; i++) {
            self->slip[i].x = 0.0f;
            self->slip[i].y = 0.0f;
            self->slip[i].z = 0.0f;
        }
    }
    if (self->inWater != 0) {
        Vec a;
        f32 y = (self->waterY - self->pos.y) + self->radius;
        velocityAtPoint((s32)body, &a, (s32)&self->pos);
        f32 t = 6.2831855f * sCurrentGameTime;
        f32 s = (f32)sin((f64)(f32)fmodThunk(self->pos.x + t * 0.5f, (f64)6.2831855f));
        y += 0.0254f * (1.0f + s);
        if (y > 0.0f) {
            Vec b1;
            Vec b2;
            f32 r = self->radius;
            f32 r2 = r * r;
            f32 area = 3.1415927f * r2;
            f32 vol = 0.4f * (4.1887903f * r * r2);
            f32 k3 = -area * (500.0f + 10.0f * PSVECMag(&a));
            b1.x = a.x * k3;
            b1.y = a.y * k3;
            b1.z = a.z * k3;
            applyForceAtPoint((s32)body, &b1, (s32)&self->pos);
            f32 f2 = 2.0f * self->radius;
            k3 = 1000.0f + 0.1f * y;
            y = (y < f2) ? y : f2;
            b2.y = 9.81f * (k3 * (vol * y));
            b2.x = 0.0f;
            b2.z = 0.0f;
            applyForceAtPoint((s32)body, &b2, (s32)&self->pos);
            return;
        }
        self->inWater = 0;
    }
}
#pragma pop

/* Tail-call thunk: forward owner to invokeSubObjectSlot48 (slot 0x48 hook on the sub-object at +4). */ extern "C" void invokeSubObjectSlot48Thunk(void* owner) {
    /* Tail-call thunk that forwards the owner to invokeSubObjectSlot48, which invokes the
       v16 hook on the sub-object held at +4. */
    ((void (*)(void))invokeSubObjectSlot48)();
}

extern "C" void resetShapeToBaseOffset(void* shape) {
    /* Reset runtime state (resetShapeContactCache clears +0x34..+0x4C) then copy the base
       offset at +0x54..+0x5C into the current offset at +0x28..+0x30 and clear
       the active flag at +0x78. */
    resetShapeContactCache();
    *(f32*)((u8*)shape + 0x28) = *(f32*)((u8*)shape + 0x54);
    *(f32*)((u8*)shape + 0x2C) = *(f32*)((u8*)shape + 0x58);
    *(f32*)((u8*)shape + 0x30) = *(f32*)((u8*)shape + 0x5C);
    *(u8*)((u8*)shape + 0x78) = 0;
}

#pragma push
#pragma processor gekko
#pragma scheduling on
#pragma opt_common_subs on
/* Constructor for the 'GRUP' collision shape group: installs sCollisionGroupVtable, records host/owner, sets tag 0x47525550 and limit 100, clears the child-list count, floats and -1 child index. */ extern "C" void initCollisionGroup(void* group, s32 host, s32 owner) {
    *(s32*)((u8*)group + 0xC) = host;
    *(s32*)((u8*)group + 4) = owner;
    *(s32*)((u8*)group + 8) = 0;
    *(s32*)((u8*)group + 0x18) = 0x47525550;
    *(f32*)((u8*)group + 0x10) = 0.0f;
    *(f32*)((u8*)group + 0x14) = 0.0f;
    *(s32*)((u8*)group + 0x20) = 0x64;
    *(s32*)((u8*)group + 0x1C) = 0;
    *(void**)group = &sCollisionGroupVtable;
    *(f32*)((u8*)group + 0x170) = 0.0f;
    *(f32*)((u8*)group + 0x178) = 0.0f;
    *(f32*)((u8*)group + 0x16C) = 0.0f;
    *(f32*)((u8*)group + 0x168) = 0.0f;
    *(f32*)((u8*)group + 0x164) = 0.0f;
    *(s32*)((u8*)group + 0x174) = 0;
    *(s32*)((u8*)group + 0x17C) = 0;
    *(s32*)((u8*)group + 0x180) = -1;
}
#pragma pop
/* Destructor: set vtable, destroy owned items/child, and optionally free self. */
extern "C" void* destroyCollisionGroup(void* group, s32 deleteSelf) {
    /* Destructor for the 'GRUP' collision shape group: reset the vtable, destroy
       each owned shape item (slot 0 of their vtable, flag 1) and the primary
       child at +0x17C, then free the group itself when deleteSelf is positive. */
    struct ShapeItem {
        virtual void destroy(s32) = 0;
    };
    if (group != 0) {
        *(void**)group = &sCollisionGroupVtable;
        void* entries = group;
        s32 i = 0;
        while (i < *(s32*)((u8*)group + 0x174)) {
            void* item = *(void**)((u8*)entries + 0x24);
            if (item != 0)
                ((ShapeItem*)item)->destroy(1);
            entries = (u8*)entries + 4;
            i++;
        }
        void* child = *(void**)((u8*)group + 0x17c);
        if (child != 0)
            ((ShapeItem*)child)->destroy(1);
        if (deleteSelf > 0)
            ((void (*)(void*))fn_80128668)(group);
    }
    return group;
}

/* Free obj as a C++ new-object (allocation source 3) when count is positive, then return obj. */ extern "C" s32 deleteObjectIfCounted(s32 obj, s32 count) {
    /* Return the item pointer unchanged; if it is non-null and count is
     * positive, free it through fn_80128668 as a side effect. */
    if (obj != 0 && count > 0) {
        fn_80128668();
    }
    return obj;
}

extern "C" void forwardTickToPrimaryChild(void* group) {
    /* Forward the group's per-frame tick (child vtable slot 0xC) to the primary child shape at group+0x17C. */
    PrimaryChildDispatch* child = (PrimaryChildDispatch*)*(void**)((u8*)group + 0x17C);
    child->Call();
}

extern s32 gFrameCount;  // current frame counter; setGameFrameCount sets it (and its seconds form sCurrentGameTime) once per frame
extern "C" void tickGroupChildren(void* group) {
    /* Tick the group's children once per frame.  The group keeps at +0x180 the
     * frame counter (gFrameCount) it last ran on; on a new frame it stores the
     * counter and calls the children's per-frame virtual (vtable slot 0xC) for
     * every child pointer at +0x24 (count at +0x174). */
    s32 currentFrame = gFrameCount;
    if (currentFrame != *(s32*)((u8*)group + 0x180)) {
        *(s32*)((u8*)group + 0x180) = currentFrame;
        class Child {
        public:
            virtual void v08();
            virtual void Tick();
            virtual void v10();
            virtual void v14();
        };
        register u8* childCursor = (u8*)group;
        register s32 childIndex = 0;
        goto check;
    loop:
        Child* child = *(Child**)(childCursor + 0x24);
        child->Tick();
        childCursor += 4;
        childIndex++;
    check:
        if (childIndex < *(s32*)((u8*)group + 0x174))
            goto loop;
    }
}

typedef struct Arg0_801A01E0 {
    char pad[0x178];
    float value;
} Arg0_801A01E0;

#pragma push
#pragma dont_inline off
#pragma always_inline on
struct V3_801A01E0 {
    f32 x, y, z;
    inline V3_801A01E0() {}
    inline V3_801A01E0(f32 a, f32 b, f32 c) {
        x = a;
        y = b;
        z = c;
    }
    inline V3_801A01E0(f32 a) {
        x = a;
        y = a;
        z = a;
    }
};
#pragma pop
extern "C" void fn_801A01E0(void* arg0, void* arg1, void* arg2) {
    volatile f32 inputA[2];
    f32 inputB[4];
    volatile f32* first = (volatile f32*)arg1;
    volatile f32* second = (volatile f32*)arg2;
    f32 value = *(f32*)((u8*)arg0 + 0x178);
    void* base = *(void**)((u8*)arg0 + 0xC);
    f32 x = *(f32*)((u8*)base + 0x24);
    f32 scaleA = value * sNegOne;
    f32 y = *(f32*)((u8*)base + 0x28);
    f32 scaleB = value * s_floatOne;
    f32 z = *(f32*)((u8*)base + 0x2C);
    f32 x0 = x + scaleA;
    f32 y0 = y + scaleA;
    f32 z0 = z + scaleA;
    f32 y1 = y + scaleB;
    f32 x1 = x + scaleB;
    f32 z1 = z + scaleB;
    inputA[0] = value;
    first[0] = x0;
    inputA[1] = value;
    first[2] = z0;
    inputB[2] = y;
    inputB[3] = z;
    inputB[0] = value;
    inputB[1] = x;
    first[1] = y0;
    second[0] = x1;
    second[1] = y1;
    second[2] = z1;
}

#pragma push
#pragma processor 750
extern "C" void fn_801A0258(void *arg0, void *arg1, f32 farg0, f32 farg1, f32 farg2) {
    struct Object {
        void *vtable; s32 field4; s32 field8; s32 fieldC; f32 field10; f32 field14;
        s32 field18; s32 field1C; s32 field20; f32 field24; f32 field28; f32 field2C;
        f32 field30; f32 field34; f32 field38; f32 field3C; f32 field40; f32 field44;
        f32 field48; u8 field4C; u8 pad4D[3]; f32 field50;
    };
    Object *object = (Object *)operatorNew(0x54, lbl_80333640);
    if (object != 0) {
        s32 type = *(s32 *)((u8 *)arg0 + 4);
        object->fieldC = *(s32 *)((u8 *)arg0 + 0xC);
        f32 zero = 0.0f;
        object->field4 = type;
        register f32 z;
        register f32 y;
        register f32 x;
        x = *(volatile f32 *)arg1;
        object->field8 = 0;
        y = *(volatile f32 *)((u8 *)arg1 + 4);
        object->field18 = 0x53504852;
        z = *(volatile f32 *)((u8 *)arg1 + 8);
        object->field10 = farg1;
        object->field14 = farg2;
        object->field20 = 100;
        object->field1C = 0;
        object->vtable = sSphrShapeVtable;
        object->field24 = farg0;
        object->field34 = zero; object->field38 = zero;
        object->field3C = zero; object->field40 = zero;
        object->field44 = zero; object->field48 = zero;
        object->field4C = 0; object->field50 = zero;
        object->field28 = x; object->field2C = y; object->field30 = z;
        if (type == 0) {
        } else {
            addOffsetVector((void *)type, (Vec *)((u8 *)object + 0x28));
        }
    }
    addCollisionGroupChild(arg0, object);
}
#pragma pop
/* Store an effect in the manager, dispatch its setup callback, and expand the bounding radius. */
extern "C" void addCollisionGroupChild(void* group, void* shape) {
    extern f32 PSVECMag(const Vec*);
    extern f32 fltHalf;
    struct EffectArg {
        u8 pad[0x24];
        f32 radius;
        Vec position;
    };
    class Dispatch {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13();
        virtual void Call(s32, void*);
    };
    /* Add a collision shape as a child of a physics group: append the shape pointer
       to the child array at +0x24 (count at +0x174), cache its position and radius
       in the group's inline record slot (+0x64, 0x10 bytes each), run the group's
       setup dispatch (vtable slot 0x40) with the group type at +0x20, grow the
       group's bounding radius at +0x178/+0x170 to mag(position) + radius + 0.5
       when larger, and bump the child count. */
    EffectArg* effect = (EffectArg*)shape;
    *(void**)((u8*)group + (*(s32*)((u8*)group + 0x174) << 2) + 0x24) = shape;
    u8* record = (u8*)group + (*(s32*)((u8*)group + 0x174) << 4);
    *(f32*)(record + 0x64) = effect->position.x;
    *(f32*)(record + 0x68) = effect->position.y;
    *(f32*)(record + 0x6C) = effect->position.z;
    *(f32*)(record + 0x70) = effect->radius;
    ((Dispatch*)*(void**)((u8*)group + (*(s32*)((u8*)group + 0x174) << 2) + 0x24))->Call(*(s32*)((u8*)group + 0x20), record);
    f32 length = PSVECMag(&effect->position);
    f32 value = length + effect->radius;
    value = fltHalf + value;
    if (value > *(f32*)((u8*)group + 0x178)) {
        *(f32*)((u8*)group + 0x178) = value;
        *(f32*)((u8*)group + 0x170) = value;
    }
    *(s32*)((u8*)group + 0x174) = *(s32*)((u8*)group + 0x174) + 1;
}

// Sets a group's primary child and copies the child's center position into the group's cached position.
/* Set the collision group's primary child shape (+0x17C) and cache the child's center position (+0x24) into the group's position (+0x164). */ extern "C" void setGroupPrimaryShape(void* group, void* child) {
    *(void**)((u8*)group + 0x17C) = child;
    *(f32*)((u8*)group + 0x164) = *(f32*)((u8*)child + 0x24);
    *(f32*)((u8*)group + 0x168) = *(f32*)((u8*)child + 0x28);
    *(f32*)((u8*)group + 0x16C) = *(f32*)((u8*)child + 0x2C);
}

extern f32 lbl_805623B8;
extern f32 lbl_805623BC;
/* Rotate src by the transpose-indexed 3x3 matrix m (box space back to world space);
 * the dst == &src check stays in the code, so both branches are emitted. */
static inline void fn801A0464RotateVec(Vec *dst, const Vec &src, const f32 *m) {
    f32 x = src.x;
    f32 y = src.y;
    f32 z = src.z;
    if (dst == &src) {
        f32 rx = (x * m[0] + y * m[3]) + z * m[6];
        f32 ry = (x * m[1] + y * m[4]) + z * m[7];
        f32 rz = (x * m[2] + y * m[5]) + z * m[8];
        dst->x = rx;
        dst->y = ry;
        dst->z = rz;
    } else {
        dst->x = (y * m[3] + x * m[0]) + z * m[6];
        dst->y = (y * m[4] + x * m[1]) + z * m[7];
        dst->z = (y * m[5] + x * m[2]) + z * m[8];
    }
}

/* registers are saved with _savegpr */
#pragma use_lmw_stmw off
extern "C" void fn_801A0464(void *arg0, void *arg1) {
    s32 e;
    u8 buffer[0x300];
    Vec boxDelta;
    Vec local;
    Vec corner;
    Vec q;
    Vec out;
    Vec diff;
    Vec center;
    Vec polyPoint;
    Vec nrm;
    Vec hit;
    Vec size;
    Vec tmp;
    Vec v;
    Vec meshDelta;
    Vec boxCenter;
    Vec delta;
    f32 push;
    f32 depth;
    s32 count;
    u8 *self = (u8 *)arg0;
    u8 *other = (u8 *)arg1;
    u32 tag = *(u32 *)(other + 0x18);

    if (tag == 0x47525550) {
        u8 *otherOwner = *(u8 **)(other + 4);
        if (otherOwner != 0) {
            u8 *selfOwner = *(u8 **)(self + 4);
            if (selfOwner != 0) {
                f32 otherDist = *(f32 *)(otherOwner + 0xD4);
                f32 selfDist = *(f32 *)(selfOwner + 0xD4);
                if (selfDist < otherDist) {
                    ((Fn801A401CDispatch *)other)->Call(self);
                    return;
                }
            }
        }
        f32 *a = *(f32 **)(self + 0xC);
        f32 *b = *(f32 **)(other + 0xC);
        delta.x = a[9] - b[9];
        delta.y = a[10] - b[10];
        delta.z = a[11] - b[11];
        f32 dist2 = PSVECDotProduct(&delta, &delta);
        f32 r = *(f32 *)(self + 0x178) + *(f32 *)(other + 0x178);
        if (dist2 < r * r) {
            ((void (*)(void *))tickGroupChildren)(other);
            s32 i = 0;
            u8 *ent = other;
            while (i < *(s32 *)(other + 0x174)) {
                fn_8019BD54(*(void **)(ent + 0x24), *(void **)(self + 0x17C), 0, 0);
                ent += 4;
                i++;
            }
        }
    } else if (tag == 0x424F5820) {
        getObjectWorldPosition(&boxCenter, other);
        f32 *a = *(f32 **)(self + 0xC);
        boxDelta.x = a[9] - boxCenter.x;
        boxDelta.y = a[10] - boxCenter.y;
        boxDelta.z = a[11] - boxCenter.z;
        f32 d0 = (f32)__fabs((f64)PSVECDotProduct(&boxDelta, *(Vec **)(other + 0xC)));
        f32 hx = *(f32 *)(other + 0x24);
        if (d0 < *(f32 *)(self + 0x178) + hx) {
            f32 d1 = (f32)__fabs((f64)PSVECDotProduct(&boxDelta, (Vec *)(*(u8 **)(other + 0xC) + 0x18)));
            f32 hz = *(f32 *)(other + 0x2C);
            if (d1 < *(f32 *)(self + 0x178) + hz) {
            u8 *owner = *(u8 **)(self + 4);
            f32 *m = *(f32 **)(other + 0xC);
            local.x = *(f32 *)(owner + 0x60) - m[9];
            local.y = *(f32 *)(owner + 0x64) - m[10];
            local.z = *(f32 *)(owner + 0x68) - m[11];
            {
                f32 m01 = m[1], m00 = m[0];
                f32 m11 = m[4], m10 = m[3];
                f32 m21 = m[7], m20 = m[6];
                f32 m02 = m[2], m12 = m[5], m22 = m[8];
                f32 x = local.x;
                f32 y = local.y;
                f32 z = local.z;
                local.x = z * m02 + (x * m00 + y * m01);
                local.y = z * m12 + (x * m10 + y * m11);
                local.z = z * m22 + (x * m20 + y * m21);
            }
            ((void (*)(void *))tickGroupChildren)(self);
            s32 i = 0;
            u8 *ent = self;
            while (i < *(s32 *)(self + 0x174)) {
                fn_8019BD54(*(void **)(ent + 0x24), other, 0, (s32)&local);
                ent += 4;
                i++;
            }
            if (*(s32 *)(other + 0x20) < 8) {
                u8 *obj = *(u8 **)(self + 4);
                s32 boxOk;
                if (obj == 0) goto box_set0;
                switch (*(s32 *)(obj + 0x10)) {
                case 0x4E434152:
                case 0x43415220:
                case 0x41434152:
                case 0x50434152:
                    boxOk = 1;
                    goto box_done;
                }
            box_set0:
                boxOk = 0;
            box_done:
                if (boxOk != 0) {
                    s32 body = *(s32 *)(obj + 0x1EC);
                    s32 k = 0;
                    f32 one = s_floatOne;
                    f32 eps = lbl_805622D8;
                    do {
                        f32 *bm;
                        getCornerPosition(body, k, &corner);
                        bm = *(f32 **)(other + 0xC);
                        q.x = corner.x - bm[9];
                        q.y = corner.y - bm[10];
                        q.z = corner.z - bm[11];
                        {
                            f32 m01 = bm[1], m00 = bm[0];
                            f32 m11 = bm[4], m10 = bm[3];
                            f32 m21 = bm[7], m20 = bm[6];
                            f32 m02 = bm[2], m12 = bm[5], m22 = bm[8];
                            f32 x = q.x;
                            f32 y = q.y;
                            f32 z = q.z;
                            q.x = z * m02 + (x * m00 + y * m01);
                            q.y = z * m12 + (x * m10 + y * m11);
                            q.z = z * m22 + (x * m20 + y * m21);
                        }
                        f32 sx = *(f32 *)(other + 0x24);
                        f32 sy = *(f32 *)(other + 0x28);
                        f32 sz = *(f32 *)(other + 0x2C);
                        f32 c = q.x;
                        if (sx < c) c = sx;
                        q.x = (c > -sx) ? c : -sx;
                        c = q.y;
                        if (sy < c) c = sy;
                        q.y = (c > -sy) ? c : -sy;
                        c = q.z;
                        if (sz < c) c = sz;
                        q.z = (c > -sz) ? c : -sz;
                        bm = *(f32 **)(other + 0xC);
                        {
                            Vec *dst = &out;
                            Vec *src = &q;
                            if (dst == src) {
                                f32 m10 = bm[3], m11 = bm[4], m12 = bm[5];
                                f32 m00 = bm[0], m01 = bm[1], m02 = bm[2];
                                f32 m20 = bm[6], m21 = bm[7], m22 = bm[8];
                                f32 rx = src->x, ry = src->y, rz = src->z;
                                f32 tx = rz * m20 + (rx * m00 + ry * m10);
                                f32 ty = rz * m21 + (rx * m01 + ry * m11);
                                f32 tz = rz * m22 + (rx * m02 + ry * m12);
                                dst->x = tx;
                                dst->y = ty;
                                dst->z = tz;
                            } else {
                                dst->x = (src->y * bm[3] + src->x * bm[0]) + src->z * bm[6];
                                dst->y = (src->y * bm[4] + src->x * bm[1]) + src->z * bm[7];
                                dst->z = (src->y * bm[5] + src->x * bm[2]) + src->z * bm[8];
                            }
                        }
                        out.x += bm[9];
                        out.y += bm[10];
                        out.z += bm[11];
                        diff.x = corner.x - out.x;
                        diff.y = corner.y - out.y;
                        diff.z = corner.z - out.z;
                        f32 mag = PSVECMag(&diff);
                        if (mag > eps) {
                            f32 inv = one / mag;
                            diff.x *= inv;
                            diff.y *= inv;
                            diff.z *= inv;
                            fn_801BEB44(body, k, &out, (f32 *)&diff);
                        }
                        k++;
                    } while (k < 4);
                }
            }
            }
        }
    } else if (tag == 0x53504852 || tag == 0x464C5352) {
        u8 *col = *(u8 **)(self + 0x17C);
        u32 c0 = *(u32 *)(col + 0x38);
        u32 c1 = *(u32 *)(col + 0x3C);
        ((u32 *)&center)[0] = c0;
        ((u32 *)&center)[1] = c1;
        ((u32 *)&center)[2] = *(u32 *)(col + 0x40);
        u8 *owner = *(u8 **)(self + 4);
        if (owner != 0) {
            center.x += *(f32 *)(owner + 0x30);
            center.y += *(f32 *)(owner + 0x34);
            center.z += *(f32 *)(owner + 0x38);
        }
        if (*(u32 *)(other + 0x18) == 0x53504852) {
            fn_8019BD54(other, *(void **)(self + 0x17C), (s32)&center, 0);
        } else {
            applyBoxInfluence(other, *(void **)(self + 0x17C), (s32)&center, 0);
        }
    } else if (tag == 0x54554245) {
        resolveBoxShapeContact(other, *(void **)(self + 0x17C));
    } else if (tag == 0x52494E47) {
        ((void (*)(void *))tickGroupChildren)(self);
        s32 i = 0;
        u8 *ent = self;
        while (i < *(s32 *)(self + 0x174)) {
            fn_8019C854(*(void **)(ent + 0x24), other);
            ent += 4;
            i++;
        }
    } else if (tag == 0x52414744) {
        ((Fn801A401CDispatch *)other)->Call(self);
    } else if (tag == 0x504F4C59) {
        ((void (*)(void *))tickGroupChildren)(self);
        s32 i = 0;
        u8 *ent = self;
        while (i < *(s32 *)(self + 0x174)) {
            ((Fn801A401CDispatch *)other)->Call(*(void **)(ent + 0x24));
            ent += 4;
            i++;
        }
        u8 *obj = *(u8 **)(self + 4);
        s32 ok;
        if (obj == 0) goto poly_set0;
        switch (*(s32 *)(obj + 0x10)) {
        case 0x4E434152:
        case 0x43415220:
        case 0x41434152:
        case 0x50434152:
            ok = 1;
            goto poly_done;
        }
    poly_set0:
        ok = 0;
    poly_done:
        if (ok != 0) {
            e = *(s32 *)(obj + 0x1EC);
            s32 k = 0;
            f32 scale = lbl_805623B8;
            do {
                getCornerPosition(e, k, &polyPoint);
                size.x = *(f32 *)(obj + 0x3C) * scale;
                size.y = *(f32 *)(obj + 0x40) * scale;
                size.z = *(f32 *)(obj + 0x44) * scale;
                if (fn_80198F64(&polyPoint, (int)other, &hit, &depth, &nrm, (float *)&size, s_floatOne)) {
                    fn_801BEB44(e, k, &hit, (f32 *)&nrm);
                }
                k++;
            } while (k < 4);
        }
    } else if (tag == 0x504D5348) {
        ((void (*)(void *))tickGroupChildren)(self);
        s32 i = 0;
        u8 *ent = self;
        while (i < *(s32 *)(self + 0x174)) {
            ((Fn801A401CDispatch *)other)->Call(*(void **)(ent + 0x24));
            ent += 4;
            i++;
        }
        u8 *obj = *(u8 **)(self + 4);
        s32 ok;
        if (obj == 0) goto mesh_set0;
        switch (*(s32 *)(obj + 0x10)) {
        case 0x4E434152:
        case 0x43415220:
        case 0x41434152:
        case 0x50434152:
            ok = 1;
            goto mesh_done;
        }
    mesh_set0:
        ok = 0;
    mesh_done:
        if (ok != 0) {
            e = *(s32 *)(obj + 0x1EC);
            s32 k = 0;
            f32 one = s_floatOne;
            s32 maxCount = 0x40;
            f32 zero = lbl_805622D4;
            push = lbl_805623BC;
            do {
                getCornerPosition(e, k, &tmp);
                ((u32 *)&v)[0] = ((u32 *)&tmp)[0];
                ((u32 *)&v)[1] = ((u32 *)&tmp)[1];
                ((u32 *)&v)[2] = ((u32 *)&tmp)[2];
                v.x += *(f32 *)(obj + 0x48) * push;
                v.y += *(f32 *)(obj + 0x4C) * push;
                v.z += *(f32 *)(obj + 0x50) * push;
                count = maxCount;
                queryMeshPointsNear(*(s32 *)(other + 0x24), &v, buffer, &count, *(s32 *)(other + 0xC), fltTwo);
                for (s32 j = 0; j < count; j++) {
                    Vec *cur = &((Vec *)buffer)[j];
                    meshDelta.x = v.x - cur->x;
                    meshDelta.y = v.y - cur->y;
                    meshDelta.z = v.z - cur->z;
                    f32 mag = PSVECMag(&meshDelta);
                    if (mag > zero) {
                        f32 inv = one / mag;
                        meshDelta.x *= inv;
                        meshDelta.y *= inv;
                        meshDelta.z *= inv;
                        fn_801BEB44(e, k, (f32 *)cur, (f32 *)&meshDelta);
                    }
                }
                k++;
            } while (k < 4);
        }
    }
}

#pragma dont_inline reset
#pragma use_lmw_stmw reset
#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
/* Per-frame physics-group pass: tick and update children, then push a driven car's four physics corners out of nearby track-mesh points. */ extern "C" void stepPhysicsGroup(void* group) {
    /* Per-frame pass of a physics group: tick its children, run each child's own
       update, and then -- when the group drives a car and the "track.msh" mesh is
       loaded -- push the car's four physics corners out of the track mesh points
       that lie around them. */
    s32 count;
    Vec corner;
    Vec points[0x40];
    u8* carObj;
    s32 i;
    u8* entry;
    tickGroupChildren(group);                                  /* the children's once-per-frame tick */
    entry = (u8*)group;
    for (i = 0; i < *(s32*)((u8*)group + 0x174); i++) {  /* then each child's own update */
        ((Fn801A0F10Child*)*(void**)(entry + 0x24))->Update();
        entry += 4;
    }
    if (trackMesh != 0) {                             /* the cached "track.msh" mesh */
        carObj = *(u8**)((u8*)group + 4);                   /* the object this group drives */
        s32 isCar;
        if (carObj == 0) goto set0;
        switch (*(s32*)(carObj + 0x10)) {                   /* its type tag: NCAR, CAR , ACAR, PCAR */
        case 0x4E434152:
        case 0x43415220:
        case 0x41434152:
        case 0x50434152:
            isCar = 1;
            goto done;
        }
    set0:
        isCar = 0;
    done:
        if (isCar != 0) {
            s32 body = *(s32*)(carObj + 0x1EC);             /* the car's physics body */
            s32 k = 0;                                   /* its four corners */
            f32 one = s_floatOne;                      /* 1.0f */
            f32 minDist = lbl_805622D4;                  /* 0.001f: what counts as a hit */
            do {
                getCornerPosition(body, k, &corner);           /* where corner k is this frame */
                Vec v = corner;
                v.x += *(f32*)(carObj + 0x48) * one;        /* dragged along by the car's velocity */
                v.y += *(f32*)(carObj + 0x4C) * one;
                v.z += *(f32*)(carObj + 0x50) * one;
                count = 0x40;
                queryMeshPointsNear(trackMesh, &v, points, &count, 0, fltTwo);  /* mesh points near it */
                for (s32 j = 0; j < count; j++) {
                    Vec d;                               /* corner minus that point */
                    d.x = v.x - points[j].x;
                    d.y = v.y - points[j].y;
                    d.z = v.z - points[j].z;
                    f32 mag = PSVECMag(&d);
                    if (mag > minDist) {
                        f32 inv = one / mag;             /* push straight out of it */
                        d.x *= inv;
                        d.y *= inv;
                        d.z *= inv;
                        fn_801BEB44(body, k, (f32*)&points[j], (f32*)&d);
                    }
                }
                k++;
            } while (k < 4);
        }
    }
}
#pragma pop
extern "C" void tickGroupChildren(void*);
#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Ray-cast a group's child shapes: reject the whole group with a bounding-sphere test against the ray, then test each child with intersectRaySphere, keeping the nearest hit in *hitDist / *hitPoint. */ extern "C" s32 raycastGroupChildren(void *group, const f32 *rayOrigin, s32 rayDir, f32 *hitDist, s32 hitPoint) {
    /* Test a sphere-swept query against the object's children: compute the projected
     * distance from the base position to vec, and if within the radius range check
     * each child entry with intersectRaySphere, returning 1 if any child is hit. */
    f32 centerDelta[3];
    void *baseNode = *(void **)((u8 *)group + 0xC);
    centerDelta[0] = *(f32 *)((u8 *)baseNode + 0x24) - rayOrigin[0];
    centerDelta[1] = *(f32 *)((u8 *)baseNode + 0x28) - rayOrigin[1];
    centerDelta[2] = *(f32 *)((u8 *)baseNode + 0x2C) - rayOrigin[2];
    f32 centerProj = PSVECDotProduct((const Vec *)centerDelta, (const Vec *)(u32)rayDir);
    f32 boundRadius = *(f32 *)((u8 *)group + 0x178);
    if (centerProj >= -boundRadius && centerProj < *hitDist + boundRadius) {
        tickGroupChildren(group);
        s32 anyHit = 0;
        s32 childIndex = 0;
        while (childIndex < *(s32 *)((u8 *)group + 0x174)) {
            void *childSlot = (u8 *)group + childIndex * 4;
            void *child = *(void **)((u8 *)childSlot + 0x24);
            if (((s32 (*)(s32, s32, s32, s32, void *, f32))intersectRaySphere)((s32)rayOrigin, rayDir, (s32)hitDist, hitPoint,
                            (u8 *)child + 0x34,
                            *(f32 *)((u8 *)child + 0x24)) != 0) {
                anyHit = 1;
            }
            childIndex++;
        }
        return anyHit;
    }
    return 0;
}
#pragma pop
#pragma scheduling on
/* Call v08 on each child in the list (count at +0x174), then mark the active index at +0x180 as none. */
/* Call v08 (slot 0x28) on each group child (+0x24 list, count +0x174), then set the active index (+0x180) to -1. */ extern "C" void endGroupChildrenAndClearActiveIndex(void *container) {
    VTab1250 **childEntries = (VTab1250 **)container;
    s32 childIndex = 0;
    while (childIndex < *(s32 *)((u8 *)container + 0x174)) {
        childEntries[9]->v08();
        childEntries++;
        childIndex++;
    }
    *(s32 *)((u8 *)container + 0x180) = -1;
}

/* Store value at +0x1C, notify the primary child at +0x17C, then broadcast the value
 * to each entry in the child pointer array at +0x24 (count at +0x174). */
/* Virtual attribute setter (vtable slot 0x44): store the value at group+0x1C, forward it to the primary child at +0x17C, then to every child pointer in the array at +0x24. */ extern "C" void setGroupAttributeAndPropagate(void *group, s32 value) {
    class FirstDispatch {
    public:
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14();
        virtual void call();
    };
    class EntryDispatch {
    public:
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14();
        virtual void call(s32);
    };

    *(s32 *)((u8 *)group + 0x1C) = value;
    FirstDispatch *primaryChild = *(FirstDispatch **)((u8 *)group + 0x17C);
    primaryChild->call();
    u8 *entryPtr = (u8 *)group;
    s32 index = 0;
    while (index < *(s32 *)((u8 *)group + 0x174)) {
        EntryDispatch *child = *(EntryDispatch **)(entryPtr + 0x24);
        child->call(value);
        entryPtr += 4;
        index++;
    }
}

/* Leaf-shape attribute setter (vtable slot 0x44): stores the value at shape+0x1C and stops there,
   since a leaf has no children to propagate it to. */
extern "C" void setShapeAttribute(void *shape, s32 value) { *(s32 *)((u8 *)shape + 0x1C) = value; }

extern "C" void setGroupTypeAndBroadcast(void *group, s32 type) {
    /* Set a shape group's type/subtype field (+0x20) and push it to every child:
       first the primary child at +0x17C, then each pointer in the child array at
       +0x24 (count at +0x174), through vtable slot 0x40. */
    class Dispatch {
    public:
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual void d5();
        virtual void d6();
        virtual void d7();
        virtual void d8();
        virtual void d9();
        virtual void d10();
        virtual void d11();
        virtual void d12();
        virtual void d13();
        virtual void setType(s32);
    };
    *(s32 *)((u8 *)group + 0x20) = type;
    void *primaryChild = *(void **)((u8 *)group + 0x17C);
    ((Dispatch *)primaryChild)->setType(type);
    u8 *entry = (u8 *)group;
    s32 index = 0;

    while (index < *(s32 *)((u8 *)group + 0x174)) {
        void *child = *(void **)(entry + 0x24);
        ((Dispatch *)child)->setType(type);
        entry += 4;
        index++;
    }
}

/* Invoke the children's slot-0x4C virtual on the primary child (+0x17C) and on each entry in the child list (+0x24, count at +0x174). */ extern "C" void broadcastGroupChildren(void* self) {
    class Dispatch {
    public:
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
        virtual void d16();
        virtual void Call();
    };
    /* Invoke Call() on the primary child (+0x17C) and on each entry in the child list (+0x24, count at +0x174). */
    void* primaryChild = *(void**)((u8*)self + 0x17C);
    ((Dispatch*)primaryChild)->Call();
    u8* childCursor = (u8*)self;
    s32 childIndex = 0;
    goto check;
loop:
    ((Dispatch*)*(void**)(childCursor + 0x24))->Call();
    childCursor += 4;
    childIndex++;
check:
    if (childIndex < *(s32*)((u8*)self + 0x174)) goto loop;
}

/* Scale the collision group: rescale its +0x170 factor into +0x178 and push each child's scaled 4-float vector (from +0x64) into the child's +0x24..0x30 fields, then scale the tail vector into the primary child. */ extern "C" void scaleCollisionGroup(void* group, f32 scale) {
    f32* srcVectors = (f32*)((u8*)group + 0x64);
    u8* entries = (u8*)group;
    s32 i = 0;
    volatile f32 tmp[3];
    void* child;

    /* Scales this object's stored factors/vectors and per-entry values by the given scale. */
    *(f32*)((u8*)group + 0x178) = *(f32*)((u8*)group + 0x170) * scale;
    goto check;

loop:
    f32 zRaw;
    f32 yRaw;
    f32 xRaw;
    f32 z;
    f32 y;
    f32 x;
    xRaw = srcVectors[0];
    i++;
    yRaw = srcVectors[1];
    x = xRaw * scale;
    zRaw = srcVectors[2];
    child = *(void**)(entries + 0x24);
    y = yRaw * scale;
    z = zRaw * scale;
    *(f32*)((u8*)child + 0x28) = x;
    *(f32*)((u8*)child + 0x2c) = y;
    *(f32*)((u8*)child + 0x30) = z;

    f32 w = srcVectors[3] * scale;
    srcVectors += 4;
    child = *(void**)(entries + 0x24);
    entries += 4;
    tmp[0] = x;
    tmp[1] = y;
    tmp[2] = z;
    *(f32*)((u8*)child + 0x24) = w;

check:
    if (i < *(s32*)((u8*)group + 0x174)) {
        goto loop;
    }

    child = *(void**)((u8*)group + 0x17c);
    f32 tailX = *(f32*)((u8*)group + 0x164) * scale;
    f32 tailY = *(f32*)((u8*)group + 0x168) * scale;
    f32 tailZ = *(f32*)((u8*)group + 0x16c) * scale;
    *(f32*)((u8*)child + 0x24) = tailX;
    *(f32*)((u8*)child + 0x28) = tailY;
    *(f32*)((u8*)child + 0x2c) = tailZ;
}

__declspec(section ".data") extern void* sCapsuleShapeVtable;
extern f32 floatThreePointThreeFive;
#pragma push
#pragma small_data off
/* Capsule shape constructor: run the shared base-shape init, install the capsule vtable, and when the data came from a file (byteSwap) reverse the radius (+0x24) and half-height (+0x28) floats; subtype 0x3EB shapes then grow the radius by 3.35. */
extern "C" void* initCapsuleShape(void* shape, void* owner, s32 byteSwap) {
    u8 byte24;
    u8 byte28;
    u8 byte25;
    u8 byte29;
    ((void(*)(void*,s32,s32))initBaseShape)(shape, (s32)owner, byteSwap);
    *(void**)shape = &sCapsuleShapeVtable;
    if (byteSwap != 0) {
        byte24 = *(u8*)((u8*)shape + 0x24);
        byte25 = *(u8*)((u8*)shape + 0x25);
        byte28 = *(u8*)((u8*)shape + 0x28);
        byte29 = *(u8*)((u8*)shape + 0x29);
        *(u8*)((u8*)shape + 0x24) = *(u8*)((u8*)shape + 0x27);
        *(u8*)((u8*)shape + 0x27) = byte24;
        *(u8*)((u8*)shape + 0x25) = *(u8*)((u8*)shape + 0x26);
        *(u8*)((u8*)shape + 0x26) = byte25;
        *(u8*)((u8*)shape + 0x28) = *(u8*)((u8*)shape + 0x2B);
        *(u8*)((u8*)shape + 0x2B) = byte28;
        *(u8*)((u8*)shape + 0x29) = *(u8*)((u8*)shape + 0x2A);
        *(u8*)((u8*)shape + 0x2A) = byte29;
        if (*(s32*)((u8*)shape + 0x20) == 0x3EB)
            *(f32*)((u8*)shape + 0x24) += floatThreePointThreeFive;
    }
    return shape;
}
#pragma pop
extern f32 s_floatZero, lbl_805622D4, s_floatOne;
#pragma use_lmw_stmw off
/* Ray-vs-capsule contact: intersect the ray with the capsule axis (times clamped to +/- half-height); if the hit is within (0, *maxTime) and within the radius, store the hit time in *maxTime and the normalized contact normal in normal, and return 1. */
extern "C" s32 intersectRayCapsule(void *shape, Vec *rayOrigin, Vec *rayDir, f32 *maxTime, Vec *normal)
{
  f32 rayTime = s_floatZero;
  f32 axisTime = s_floatZero;
  Vec *mat = *((Vec **) (((u8 *) shape) + 0xC));
  Vec *axis = (Vec *) (((u8 *) mat) + 0x18);
  Vec *center = (Vec *) (((u8 *) mat) + 0x24);
  if (intersectMovingLines(rayOrigin, rayDir, center, axis, &rayTime, &axisTime) == 0)
  {
    goto fail;
  }
  f32 negHalfHeight;
  f32 clampedAxisTime;
  f32 halfHeight = *((f32 *) (((u8 *) shape) + 0x28));
  negHalfHeight = -halfHeight;
  clampedAxisTime = (halfHeight < axisTime) ? halfHeight : axisTime;
  clampedAxisTime = (clampedAxisTime > negHalfHeight) ? clampedAxisTime : negHalfHeight;
  axisTime = clampedAxisTime;
  if (!((rayTime > s_floatZero) && (rayTime < (*maxTime))))
  {
    goto fail;
  }
  Vec rayPoint;
  Vec axisPoint;
  f32 t = (f32) ((f64) clampedAxisTime);
  f32 px = rayOrigin->x + rayDir->x * rayTime;
  f32 py = rayOrigin->y + rayDir->y * rayTime;
  f32 pz = rayOrigin->z + rayDir->z * rayTime;
  rayPoint.x = px;
  rayPoint.y = py;
  rayPoint.z = pz;
  axisPoint.x = center->x + (axis->x * t);
  axisPoint.y = center->y + (axis->y * t);
  axisPoint.z = center->z + (axis->z * t);
  if (PSVECSquareDistance(&rayPoint, &axisPoint) < ((*((f32 *) (((u8 *) shape) + 0x24))) * (*((f32 *) (((u8 *) shape) + 0x24)))))
  {
    normal->x = rayPoint.x - axisPoint.x;
    normal->y = rayPoint.y - axisPoint.y;
    normal->z = rayPoint.z - axisPoint.z;
    f32 mag = PSVECMag(normal);
    f32 denom = (lbl_805622D4 > mag) ? (lbl_805622D4) : (mag);
    f32 scale = s_floatOne / denom;
    normal->x *= scale;
    normal->y *= scale;
    normal->z *= scale;
    *maxTime = rayTime;
    return 1;
  }
  fail:
  return 0;
}
/* Draw a solid yellow debug beam along a capsule collision shape's axis, from center - axis*extent to center + axis*extent; the beam width scales with the capsule radius. */
extern "C" void debugDrawCapsule(void* capsule) {
    extern f32 fltTwo;
    extern void drawSolidBeam(void*, void*, s32, f32);
    f32 axisAndCenter[6]; /* [0..2] the axis direction, [3..5] the segment center */
    f32 start[3];
    f32 end[3];
    const u32* shapeWords; /* the shape's axis+center block at +0x18, copied word for word */
    f32 extent;            /* capsule half-height at +0x28 */
    f32 negExtent;

    shapeWords = (const u32*)((u8*)*(void**)((u8*)capsule + 0xC) + 0x18);
    ((u32*)axisAndCenter)[0] = shapeWords[0];
    ((u32*)axisAndCenter)[1] = shapeWords[1];
    ((u32*)axisAndCenter)[2] = shapeWords[2];
    ((u32*)axisAndCenter)[3] = shapeWords[3];
    ((u32*)axisAndCenter)[4] = shapeWords[4];
    ((u32*)axisAndCenter)[5] = shapeWords[5];
    extent = *(f32*)((u8*)capsule + 0x28);
    start[0] = axisAndCenter[3] + axisAndCenter[0] * extent;
    start[1] = axisAndCenter[4] + axisAndCenter[1] * extent;
    start[2] = axisAndCenter[5] + axisAndCenter[2] * extent;
    negExtent = -*(f32*)((u8*)capsule + 0x28);
    end[0] = axisAndCenter[3] + axisAndCenter[0] * negExtent;
    end[1] = axisAndCenter[4] + axisAndCenter[1] * negExtent;
    end[2] = axisAndCenter[5] + axisAndCenter[2] * negExtent;
    drawSolidBeam(start, end, 0x40FFFF00, fltTwo * *(f32*)((u8*)capsule + 0x24));
}
#pragma scheduling on
extern int sTubeShapeVtable[64];
extern "C" void* initCapsuleShape(void*, void*, s32);
#pragma scheduling off
/* TubeShape constructor: run the capsule-shape base initializer, then install the tube vtable. */ extern "C" void** TubeShapeCtor(void** shape) {
#define BaseCtor initCapsuleShape
#define DerivedVtable sTubeShapeVtable
    /* Construct a derived object: run the base initializer, then install the derived vtable. */
    ((void* (*)(void*))BaseCtor)(shape);
    *shape = &DerivedVtable;
    return shape;
#undef BaseCtor
#undef DerivedVtable
}

#pragma scheduling on
/* Write the world-space bounding box of a capsule-like shape: the transform at +0xC
   gives the centre (+0x24) and local Z axis (+0x18), the segment endpoints are
   centre +/- axis*extent (extent read from +0x24), and each endpoint is expanded by
   that same extent before the per-axis min/max of the pair goes to outMin/outMax. */
extern "C" void computeCapsuleBounds(const void *shape, f32 *outMin, f32 *outMax)
{
  void *transform = *((void **) (((u8 *) shape) + 0xC));
  f32 extent = *((f32 *) (((u8 *) shape) + 0x24));
  Vec center = *((Vec *) (((u8 *) transform) + 0x24));
  Vec axis = *((Vec *) (((u8 *) transform) + 0x18));
  Vec endPlus;
  Vec endMinus;
  endPlus.x = center.x + (axis.x * extent);
  endPlus.y = center.y + (axis.y * extent);
  endPlus.z = center.z + (axis.z * extent);
  endMinus.x = center.x + (axis.x * (-extent));
  endMinus.y = center.y + (axis.y * (-extent));
  endMinus.z = center.z + (axis.z * (-extent));
  Vec minCorner;
  Vec lowPlus;
  Vec lowMinus;
  lowMinus.x = endMinus.x - extent;
  lowMinus.y = endMinus.y - extent;
  lowMinus.z = endMinus.z - extent;
  lowPlus.x = endPlus.x - extent;
  lowPlus.y = endPlus.y - extent;
  lowPlus.z = endPlus.z - extent;
  f32 minZ = (lowPlus.z < lowMinus.z) ? (lowPlus.z) : (lowMinus.z);
  f32 minY = (lowPlus.y < lowMinus.y) ? (lowPlus.y) : (lowMinus.y);
  f32 minX = (lowPlus.x < lowMinus.x) ? (lowPlus.x) : (lowMinus.x);
  minCorner.x = minX;
  minCorner.y = minY;
  minCorner.z = minZ;
  outMin[0] = (f32)(f64)minCorner.x;
  outMin[1] = (f32)(f64)minCorner.y;
  outMin[2] = (f32)(f64)minCorner.z;
  Vec maxCorner;
  Vec highPlus;
  Vec highMinus;
  highMinus.z = endMinus.z + extent;
  highMinus.y = endMinus.y + extent;
  highMinus.x = endMinus.x + extent;
  highPlus.z = endPlus.z + extent;
  highPlus.y = endPlus.y + extent;
  highPlus.x = endPlus.x + extent;
  f32 maxZ = (highPlus.z > highMinus.z) ? (highPlus.z) : (highMinus.z);
  f32 maxY = (highPlus.y > highMinus.y) ? (highPlus.y) : (highMinus.y);
  f32 maxX = (highPlus.x > highMinus.x) ? (highPlus.x) : (highMinus.x);
  maxCorner.x = maxX;
  maxCorner.y = maxY;
  maxCorner.z = maxZ;
  outMax[0] = (f32)(f64)maxCorner.x;
  outMax[1] = (f32)(f64)maxCorner.y;
  outMax[2] = (f32)(f64)maxCorner.z;
}
extern "C" void aimShapeRadiusAtObject(void*, void*);
extern "C" s32 testTubeShapeContact(void*, void*);
extern "C" void testShapeNodeContact(void*, s32);
extern "C" void Abend_Log(const char*, ...);
extern "C" const char lbl_80333650[];
#pragma scheduling on
/* Object-path contact dispatch: switch on the 4-char tag at shapeNode+0x18.  FLSR aims
   the shape's influence radius at `object`, SPHR tests a sphere node, BOX resolves a box
   contact against `object` and GRUP resolves the same test against the child shape at
   +0x17C, TUBE tests a tube; RAGD/POLY/RING do nothing here, and an unknown tag logs
   "Unsupported collision type" with the raw tag.  This is the sibling, not the same
   switch, of dispatchShapeContactByType. */
extern "C" void dispatchCollisionByShapeType(void* object, void* shapeNode) {
    s32 shapeType = *(s32*)((u8*)shapeNode + 0x18);
    switch (shapeType) {
    case 'RAGD':
    case 'POLY':
    case 'RING':
        break;
    case 'FLSR':
        aimShapeRadiusAtObject(object, shapeNode);
        break;
    case 'SPHR':
        testShapeNodeContact(shapeNode, (s32)object);
        break;
    case 'BOX ':
        resolveBoxShapeContact(object, shapeNode);
        break;
    case 'TUBE':
        testTubeShapeContact(object, shapeNode);
        break;
    case 'GRUP':
        resolveBoxShapeContact(object, *(void**)((u8*)shapeNode + 0x17C));
        break;
    default:
        Abend_Log(lbl_80333650, shapeType);
        break;
    }
}
/* 3x3 rotation basis (three rows; +0x18 is the local Z axis) plus translation at +0x24,
   as stored by the collision shapes in this unit. */
struct ShapeTransform {
    Vec xAxis;        /* +0x00 */
    Vec yAxis;        /* +0x0C */
    Vec zAxis;        /* +0x18: the shape's local Z axis */
    Vec translation;  /* +0x24: the shape's world position */
};
/* Capsule collider node header shared by the capsule queries in this unit. */
struct CapsuleShapeNode {
    u8 pad00[0xC];
    ShapeTransform *transform;  /* +0x0C: owner transform; +0x18 is its local Z axis, +0x24 its world position */
    u8 pad10[0x10];
    s32 drawCounter;            /* +0x20: frames since the shape spawned; debug drawing is yellow while below 1000 */
    f32 radius;                 /* +0x24: contact radius, used as the probe range */
    f32 halfLength;             /* +0x28: half-length of the capsule's centre-axis segment */
};
/** Probes both ends of a capsule collider's centre axis for the push-out solver: the owner
    transform's local Z axis (zAxis, +0x18) and position (translation, +0x24) give the segment
    ends position +/- axis*halfLength, and each end is handed to probeShapeContact with the
    capsule radius as probe range and a zero probe direction. */
extern "C" void testCapsuleShapeContact(CapsuleShapeNode *shapeNode) {
    CapsuleShapeNode *capsule = shapeNode;
    Vec axisEndPoint;
    Vec oppositeEndPoint;
    Vec noProbeDirection;
    ShapeTransform *transform = capsule->transform;
    f32 halfLength = capsule->halfLength;
    Vec axis = transform->zAxis;
    Vec center = transform->translation;
    axisEndPoint.x = center.x + axis.x * halfLength;
    axisEndPoint.y = center.y + axis.y * halfLength;
    axisEndPoint.z = center.z + axis.z * halfLength;
    oppositeEndPoint.x = center.x + axis.x * -halfLength;
    oppositeEndPoint.y = center.y + axis.y * -halfLength;
    oppositeEndPoint.z = center.z + axis.z * -halfLength;
    f32 contactRadius = capsule->radius;
    noProbeDirection.x = 0.0f;
    noProbeDirection.y = 0.0f;
    noProbeDirection.z = 0.0f;
    probeShapeContact(shapeNode, &axisEndPoint, &noProbeDirection, contactRadius);
    probeShapeContact(shapeNode, &oppositeEndPoint, &noProbeDirection, contactRadius);
}

extern "C" void debugDrawScaledTransformAxes(void*, u32, f32, f32, f32);
extern "C" void debugDrawCapsuleAxes(CapsuleShapeNode *shapeNode) {
    /* Debug-draw the capsule's transform axes: yellow while the counter at +0x20 is below
     * 1000, green afterwards. The axes are scaled by the capsule's cross-section radius
     * (+0x24) on X and Y and by its axis half-length (+0x28) on Z. */
    if (shapeNode->drawCounter < 1000) {
        f32 radius = shapeNode->radius;
        f32 halfLength = shapeNode->halfLength;
        debugDrawScaledTransformAxes(shapeNode->transform, 0x40FFFF00, radius, radius, halfLength);
    } else {
        f32 radius = shapeNode->radius;
        f32 halfLength = shapeNode->halfLength;
        debugDrawScaledTransformAxes(shapeNode->transform, 0x4000FF80, radius, radius, halfLength);
    }
}
extern char sBoxShapeVtable[];
#pragma use_lmw_stmw off
extern "C" void* initBoxShape(void *shape, s32 owner, s32 byteSwap) {
    /* Box shape constructor: initializes the shared base shape, installs the
     * box vtable and, when the data was loaded from a file (byteSwap), reverses
     * the bytes of the packed parameter words at 0x24..0x37. */
    // The ten bytes kept aside while reversing: b24 is the byte at 0x24, and so
    // on. The five first bytes of the words are declared before the five second
    // ones because that declaration order is what gives each of them its own
    // register, so all twenty bytes are read before any is written back.
    u8 b24, b28, b2c, b30, b34;
    u8 b25, b29, b2d, b31, b35;
    ((void(*)(void*,s32,s32))initBaseShape)(shape, owner, byteSwap);
    *(void**)shape = &sBoxShapeVtable;
    if (byteSwap != 0) {
        b24 = *(u8*)((u8*)shape + 0x24);
        b25 = *(u8*)((u8*)shape + 0x25);
        b28 = *(u8*)((u8*)shape + 0x28);
        b29 = *(u8*)((u8*)shape + 0x29);
        b2c = *(u8*)((u8*)shape + 0x2C);
        b2d = *(u8*)((u8*)shape + 0x2D);
        b30 = *(u8*)((u8*)shape + 0x30);
        b31 = *(u8*)((u8*)shape + 0x31);
        b34 = *(u8*)((u8*)shape + 0x34);
        b35 = *(u8*)((u8*)shape + 0x35);
        *(u8*)((u8*)shape + 0x24) = *(u8*)((u8*)shape + 0x27);
        *(u8*)((u8*)shape + 0x27) = b24;
        *(u8*)((u8*)shape + 0x25) = *(u8*)((u8*)shape + 0x26);
        *(u8*)((u8*)shape + 0x26) = b25;
        *(u8*)((u8*)shape + 0x28) = *(u8*)((u8*)shape + 0x2B);
        *(u8*)((u8*)shape + 0x2B) = b28;
        *(u8*)((u8*)shape + 0x29) = *(u8*)((u8*)shape + 0x2A);
        *(u8*)((u8*)shape + 0x2A) = b29;
        *(u8*)((u8*)shape + 0x2C) = *(u8*)((u8*)shape + 0x2F);
        *(u8*)((u8*)shape + 0x2F) = b2c;
        *(u8*)((u8*)shape + 0x2D) = *(u8*)((u8*)shape + 0x2E);
        *(u8*)((u8*)shape + 0x2E) = b2d;
        *(u8*)((u8*)shape + 0x30) = *(u8*)((u8*)shape + 0x33);
        *(u8*)((u8*)shape + 0x33) = b30;
        *(u8*)((u8*)shape + 0x31) = *(u8*)((u8*)shape + 0x32);
        *(u8*)((u8*)shape + 0x32) = b31;
        *(u8*)((u8*)shape + 0x34) = *(u8*)((u8*)shape + 0x37);
        *(u8*)((u8*)shape + 0x37) = b34;
        *(u8*)((u8*)shape + 0x35) = *(u8*)((u8*)shape + 0x36);
        *(u8*)((u8*)shape + 0x36) = b35;
    }
    return shape;
}
#pragma use_lmw_stmw on
/* Shape-side contact dispatch, the counterpart of dispatchCollisionByShapeType: switch on
   the FourCC tag at shape+0x18.  FLSR runs applyBoxInfluence (which aims the influence
   radius and resolves the contact), SPHR runs the sphere/body contact test, TUBE resolves
   a box contact, and GRUP runs the group's virtual handler; any other tag does nothing. */
extern "C" void dispatchShapeContactByType(void* object, void* shape) {
    switch (*(s32*)((u8*)shape + 0x18)) {
    case 'FLSR':
        applyBoxInfluence(shape, object, 0, 0);
        break;
    case 'SPHR':
        fn_8019BD54(shape, object, 0, 0);
        break;
    case 'TUBE':
        resolveBoxShapeContact(shape, object);
        break;
    case 'GRUP':
        ((Fn801A401CDispatch*)shape)->Call(object);
        break;
    }
}

extern "C" void applyBoxInfluence(void*, void*, s32, s32);
extern "C" s32 intersectRayOBB(s32, s32, s32, void*, f32, f32, f32);
#pragma paired off
#pragma paired_single off
/* Ray-cast a box shape: test the ray against the box's oriented bounds (half-extents
 * at +0x24..0x2C) using its world transform; on hit, report the up normal (0, 1, 0)
 * in outNormal and return 1. */
extern "C" s32 intersectRayBox(void *box, s32 rayOrigin, s32 rayDirection, s32 hitDistance, void *outNormal) {
    register f32 halfZ = *(f32 *)((u8 *)box + 0x2c);
    register f32 halfY = *(f32 *)((u8 *)box + 0x28);
    register f32 halfX = *(f32 *)((u8 *)box + 0x24);
    void *transform = ((VTab1A1E7C *)box)->Call();
    if (intersectRayOBB(rayOrigin, rayDirection, hitDistance, transform, halfX, halfY, halfZ)) {
        f32 up;
        f32 zero;
        zero = s_floatZero;
        up = s_floatOne;
        *(f32 *)outNormal = zero;
        *((f32 *)outNormal + 1) = up;
        *((f32 *)outNormal + 2) = zero;
        return 1;
    }
    return 0;
}
#pragma paired_single reset
#pragma paired reset
/* Copy an object's world position (the +0x24..+0x2C translation of the matrix returned by
   its vtable slot 18) into out. */
extern "C" void getObjectWorldPosition(void* out, void* object) {
    void* result = ((VTab1A1E7C*)object)->Call();
    do {
    s32 y = *(s32*)((u8*)result + 0x28);
    s32 x = *(s32*)((u8*)result + 0x24);
    *(s32*)out = x;
    *(s32*)((u8*)out + 4) = y;
    *(s32*)((u8*)out + 8) = *(s32*)((u8*)result + 0x2C);
    } while (0);
}

#pragma use_lmw_stmw off
/* Compute the world-space AABB of a box: transform its eight half-extent corners through the object's virtual Call() matrix and expand outMin/outMax. */ extern "C" void computeBoxBounds(const void *box, f32 *outMin, f32 *outMax)
{
  f32 worldPoint[3];
  f32 localCorners[24];
  register f32 halfX;
  register f32 halfY;
  register f32 halfZ;
  halfZ = *((f32 *) (((char *) box) + 0x2C));
  halfY = *((f32 *) (((char *) box) + 0x28));
  halfX = *((f32 *) (((char *) box) + 0x24));
  register f32 negHalfX;
  register f32 negHalfY;
  register f32 negHalfZ;
  negHalfY = -halfY;
  negHalfX = -halfX;
  localCorners[1] = halfY;
  negHalfZ = -halfZ;
  localCorners[0] = halfX;
  localCorners[2] = halfZ;
  localCorners[3] = negHalfX;
  localCorners[4] = halfY;
  localCorners[5] = halfZ;
  localCorners[6] = halfX;
  localCorners[7] = negHalfY;
  localCorners[8] = halfZ;
  localCorners[9] = negHalfX;
  localCorners[10] = negHalfY;
  localCorners[11] = halfZ;
  localCorners[12] = halfX;
  localCorners[13] = halfY;
  localCorners[14] = negHalfZ;
  localCorners[15] = negHalfX;
  localCorners[16] = halfY;
  localCorners[17] = negHalfZ;
  localCorners[18] = halfX;
  localCorners[19] = negHalfY;
  localCorners[20] = negHalfZ;
  localCorners[21] = negHalfX;
  localCorners[22] = negHalfY;
  localCorners[23] = negHalfZ;
  f32 *transform = (f32 *) ((VTab1A1E7C *) box)->Call();
  outMin[0] = transform[9];
  outMin[1] = transform[10];
  outMin[2] = transform[11];
  transform = (f32 *) ((VTab1A1E7C *) box)->Call();
  outMax[0] = transform[9];
  outMax[1] = transform[10];
  outMax[2] = transform[11];
  f32 *dst = worldPoint;
  f32 *compare = localCorners;
  f32 *corner = localCorners;
  int cornerIdx = 0;
  for (; cornerIdx < 8; cornerIdx++)
  {
    transform = (f32 *) ((VTab1A1E7C *) box)->Call();
    if (dst == compare)
    {
      f32 cx, cy, cz;
      f32 m0, m3, m6, m1, m4, m7, m2, m5, m8;
      m3 = transform[3]; m4 = transform[4]; m5 = transform[5];
      m0 = transform[0]; m1 = transform[1]; m2 = transform[2];
      m6 = transform[6]; m7 = transform[7]; m8 = transform[8];
      cx = corner[0]; cy = corner[1]; cz = corner[2];
      f32 t0 = cz * m6 + (cx * m0 + cy * m3);
      f32 t1 = cz * m7 + (cx * m1 + cy * m4);
      f32 t2 = cz * m8 + (cx * m2 + cy * m5);
      dst[0] = t0;
      dst[1] = t1;
      dst[2] = t2;
    }
    else
    {
      f32 m3, cx, m0, cy, m6, cz, m4, m1, m7, m5, m2, m8;
      m3 = transform[3];
      cy = corner[1];
      m0 = transform[0];
      cx = corner[0];
      m6 = transform[6];
      cz = corner[2];
      dst[0] = cx * m0 + cy * m3 + cz * m6;
      m4 = transform[4];
      m1 = transform[1];
      m7 = transform[7];
      dst[1] = cx * m1 + cy * m4 + cz * m7;
      m5 = transform[5];
      m2 = transform[2];
      m8 = transform[8];
      dst[2] = cx * m2 + cy * m5 + cz * m8;
    }
    worldPoint[0] += transform[9];
    worldPoint[1] += transform[10];
    worldPoint[2] += transform[11];
    {
      f32 p = worldPoint[0]; f32 m = outMin[0];
      m = (m < p) ? (m) : (p);
      outMin[0] = m;
    }
    {
      f32 p = worldPoint[1]; f32 m = outMin[1];
      m = (m < p) ? (m) : (p);
      outMin[1] = m;
    }
    {
      f32 p = worldPoint[2]; f32 m = outMin[2];
      m = (m < p) ? (m) : (p);
      outMin[2] = m;
    }
    {
      f32 p = worldPoint[0]; f32 m = outMax[0];
      m = (m > p) ? (m) : (p);
      outMax[0] = m;
    }
    {
      f32 p = worldPoint[1]; f32 m = outMax[1];
      m = (m > p) ? (m) : (p);
      outMax[1] = m;
    }
    {
      f32 p = worldPoint[2]; f32 m = outMax[2];
      m = (m > p) ? (m) : (p);
      outMax[2] = m;
    }
    compare += 3;
    corner += 3;
  }
}

/* Debug-draws an object's world transform: fetches its 12-word matrix via vtable slot 0x50, copies it to the stack and submits it to debugDrawScaledTransformAxes with color 0x50000000 and the scale fields at +0x24/+0x28/+0x2C. */ extern "C" void debugDrawObjectTransform(void* object) {
    /* Copy a 12-word transform from the object's vtable slot 0x50 into a temp buffer and submit it with this object's position (+0x24/28/2C) to debugDrawScaledTransformAxes (tag 0x50000000). */
    volatile u32* result = (volatile u32*)((VTab1A1E7C*)object)->Call();
    volatile u32 words[12];
    u32 value1;
    u32 value0;
    value0 = result[0];
    value1 = result[1];
    words[0] = value0;
    words[1] = value1;
    u32 value3;
    u32 value2;
    value2 = result[2];
    value3 = result[3];
    words[2] = value2;
    words[3] = value3;
    u32 value5;
    u32 value4;
    value4 = result[4];
    value5 = result[5];
    words[4] = value4;
    words[5] = value5;
    u32 value7;
    u32 value6;
    value6 = result[6];
    value7 = result[7];
    words[6] = value6;
    words[7] = value7;
    u32 value8 = result[8];
    words[8] = value8;
    u32 value9 = result[9];
    u32 value10 = result[10];
    words[9] = value9;
    words[10] = value10;
    u32 value11 = result[11];
    words[11] = value11;
    f32 scaleZ = *(f32*)((u8*)object + 0x2c);
    f32 scaleY = *(f32*)((u8*)object + 0x28);
    f32 scaleX = *(f32*)((u8*)object + 0x24);
    typedef void (*Fn801E44F4)(volatile u32*, u32, u32, f32, f32, f32);
    ((Fn801E44F4)debugDrawScaledTransformAxes)(words, 0x50000000, value9, scaleX, scaleY, scaleZ);
}

#pragma push
#pragma scheduling 603
extern "C" void *initBoxShapeFromBounds(void *shape, s32 frame, const void *center, s32 owner, f32 mass, f32 coef, f32 halfX, f32 halfY, f32 halfZ)
{
    /* Initialize a box shape at `center` from half-extents: shrink the extents by 0.2,
     * set radius = 0.2 + sqrt(sum of squares), tag it 'BOX ' and install the box vtable. */
    extern char sBoxShapeVtableAlt[];
    f32 dy2, dx2, dz2, diffZ, diffY, diffX;
    f32 dist;
    f32 centerZ, centerY, centerX, radius;
    diffY = halfY - 0.2f;
    diffX = halfX - 0.2f;
    diffZ = halfZ - 0.2f;
    dy2 = diffY * diffY;
    dx2 = diffX * diffX;
    dz2 = diffZ * diffZ;
    dist = dz2 + (dx2 + dy2);
    *((f32 *) (((u8 *) shape) + 0x10)) = mass;
    *((s32 *) (((u8 *) shape) + 0xC)) = frame;
    *((s32 *) (((u8 *) shape) + 4)) = owner;
    *((s32 *) (((u8 *) shape) + 8)) = 0;
    *((u32 *) (((u8 *) shape) + 0x18)) = 0x424F5820;
    *((f32 *) (((u8 *) shape) + 0x14)) = coef;
    *((s32 *) (((u8 *) shape) + 0x20)) = 100;
    *((s32 *) (((u8 *) shape) + 0x1C)) = 0;
    *((void **) shape) = sBoxShapeVtable;
    *((f32 *) (((u8 *) shape) + 0x24)) = diffX;
    *((f32 *) (((u8 *) shape) + 0x28)) = diffY;
    *((f32 *) (((u8 *) shape) + 0x2C)) = diffZ;
    *((s32 *) (((u8 *) shape) + 0x34)) = 0;
    f32 sq = (f32) mslSqrt(dist);
    const f32 *centerVec = (const f32 *) center;
    centerX = centerVec[0];
    centerY = centerVec[1];
    radius = 0.2f + sq;
    centerZ = centerVec[2];
    *((f32 *) (((u8 *) shape) + 0x38)) = centerX;
    *((f32 *) (((u8 *) shape) + 0x30)) = radius;
    *((void **) shape) = sBoxShapeVtableAlt;
    *((f32 *) (((u8 *) shape) + 0x3C)) = centerY;
    *((f32 *) (((u8 *) shape) + 0x40)) = centerZ;
    return shape;
}
#pragma pop
/* CodeWarrior scalar deleting-destructor helper for a collision shape item: when the object is non-null and shouldDestroy is positive it hands the item to the C++ deallocator (fn_80128668, MemFreeRing mode 3), then returns it unchanged. */ extern "C" s32 freeShapeItemWhenRequested(s32 object, s32 shouldDestroy) {
    /* If object is non-null and shouldDestroy > 0, signal it for destruction
     * via fn_80128668 (calls MemFreeRing with mode 3). Returns the object. */
    if (object != 0 && shouldDestroy > 0) {
        fn_80128668();
    }
    return object;
}

#pragma dont_inline off
/* Transform input by the cached matrix (3x3 linear part plus translation) into output; preload all coefficients when input and output alias. */
/* Copies the object's 3x3 matrix into its cache, then transforms input by that matrix's linear part plus translation into output, preloading coefficients when input and output alias. */ extern "C" void cacheMatrixAndTransformVec(void *obj) {
    struct Row { f32 v[3]; };
    struct MatrixVecTransform {
        char pad0[0xC];
        f32 *matrix;
        char pad10[0x28];
        Vec input;
        Row cache[3];
        volatile Vec output;
    };
    MatrixVecTransform *self = (MatrixVecTransform *)obj;
    f32 *m = self->matrix;
    self->cache[0] = ((Row *)m)[0];
    self->cache[1] = ((Row *)m)[1];
    self->cache[2] = ((Row *)m)[2];
    if (&self->output == (volatile Vec *)&self->input) {
        float x, y, z;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = m[3]; m11 = m[4]; m12 = m[5]; m00 = m[0]; m01 = m[1]; m02 = m[2]; m20 = m[6]; m21 = m[7]; m22 = m[8];
        x = self->input.x; y = self->input.y; z = self->input.z;
        self->output.x = z * m20 + (x * m00 + y * m10);
        self->output.y = z * m21 + (x * m01 + y * m11);
        self->output.z = z * m22 + (x * m02 + y * m12);
    } else {
        float x, y, z;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = m[3]; m00 = m[0]; m20 = m[6];
        x = self->input.x; y = self->input.y; z = self->input.z;
        self->output.x = z * m20 + (x * m00 + y * m10);
        m11 = m[4]; m01 = m[1]; m21 = m[7];
        self->output.y = z * m21 + (x * m01 + y * m11);
        m12 = m[5]; m02 = m[2]; m22 = m[8];
        self->output.z = z * m22 + (x * m02 + y * m12);
    }
    self->output.x += m[9];
    self->output.y += m[10];
    self->output.z += m[11];
}
extern "C" char lbl_80333818[];
extern "C" void setShapeInfluenceParams(void*, s32, s32, f32);
#pragma scheduling on
/* RAGD influence-shape constructor: installs the vtable, the shape's transform (+0xC),
   its body pointer (+4), the extra owner field (+0x30), the 'RAGD' tag (+0x18), default
   influence floats 1.0 at +0x10/+0x14 and segment count 100 at +0x20, then applies the
   default influence parameters (first index 0, count -1).  Returns the shape. */
extern "C" void *initRagdShape(void *shape, s32 transform, s32 ownerField30, s32 body)
{
  f32 init = 1.0f;
  void **temp;
  temp = (void **) shape;
  *temp = lbl_80333818;
  *((s32 *) (((u8 *) shape) + 0xC)) = transform;
  *((s32 *) (((u8 *) shape) + 0x30)) = ownerField30;
  *((s32 *) (((u8 *) shape) + 4)) = body;
  *((s32 *) (((u8 *) shape) + 8)) = 0;
  *((s32 *) (((u8 *) shape) + 0x18)) = 'RAGD';
  *((f32 *) (((u8 *) shape) + 0x10)) = init;
  *((f32 *) (((u8 *) shape) + 0x14)) = 1.0f;
  *((s32 *) (((u8 *) shape) + 0x20)) = 0x64;
  *((void **) shape) = lbl_80333818;
  *((s32 *) (((u8 *) shape) + 0x1C)) = 0;
  ((void (*)(void *, s32, s32)) setShapeInfluenceParams)(shape, 0, -1);
  return shape;
}
/* Set the tail fields of the object built by initRagdShape: an extent/scale float
 * at +0x24 and two integer parameters at +0x28 and +0x2C. */
/* Set the tail fields of a 'RAGD'-tagged shape-influence object: radius at +0x24 and the first/count parameter pair at +0x28/+0x2C (read back by fn_801A26FC). */ extern "C" void setShapeInfluenceParams(void* obj, s32 firstIndex, s32 count, f32 radius) {
    *(f32*)((u8*)obj + 0x24) = radius;
    *(s32*)((u8*)obj + 0x28) = firstIndex;
    *(s32*)((u8*)obj + 0x2C) = count;
}

extern f32 s_floatOne;
/* Writes the bounding box of a sphere shape: its body position offset by -radius (outMin) and +radius (outMax). */ extern "C" void computeSphereBounds(const void *shape, f32 *outMin, f32 *outMax) {
    struct V3 {
        f32 x, y, z;
        inline V3(f32 a, f32 b, f32 c) {
            x = a;
            y = b;
            z = c;
        }
    };
    f32 radius = *((const f32 *)(((const u8 *)shape) + 0x24));
    V3 one(1.0f, 1.0f, 1.0f);
    void *body = *((void * const *)(((const u8 *)shape) + 0xC));
    outMin[0] = (*((f32 *)(((u8 *)body) + 0x24))) + (one.x * (-radius));
    outMin[1] = (*((f32 *)(((u8 *)body) + 0x28))) + (one.y * (-radius));
    outMin[2] = (*((f32 *)(((u8 *)body) + 0x2C))) + (one.z * (-radius));
    outMax[0] = (*((f32 *)(((u8 *)body) + 0x24))) + (one.x * radius);
    outMax[1] = (*((f32 *)(((u8 *)body) + 0x28))) + (one.y * radius);
    outMax[2] = (*((f32 *)(((u8 *)body) + 0x2C))) + (one.z * radius);
}

struct Fn801A26FCMtx { f32 m[9]; Vec t; };
struct Fn801A26FCObj {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual f32 getRadius();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual f32 *getPos();
    virtual Fn801A26FCMtx *getMtx();
};
#pragma always_inline on
static inline void MtxMulVecPosInl(const f32 *m, const f32 *src, f32 *dst) {
    if (dst == src) {
        f32 x = src[0], y = src[1], z = src[2];
        dst[0] = z * m[6] + (x * m[0] + y * m[3]);
        dst[1] = z * m[7] + (x * m[1] + y * m[4]);
        dst[2] = z * m[8] + (x * m[2] + y * m[5]);
    } else {
        dst[0] = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
        dst[1] = src[2] * m[7] + (src[0] * m[1] + src[1] * m[4]);
        dst[2] = src[2] * m[8] + (src[0] * m[2] + src[1] * m[5]);
    }
}
#pragma always_inline reset
extern f32 lbl_805623AC;
extern f32 lbl_805623C0;
extern "C" int fn_80198F64(void *, int, void *, float *, void *, float *, float);
extern "C" void ImpactEffect_calcHitAndNormal(void*, void*, void*, void*, void*, s32, s32, void* = 0, void* = 0);
extern "C" void extractPolyShapeData(void*, s32*, f32**, s32*);
#pragma push
#pragma processor 750
extern "C" void fn_801A26FC(void* arg0, void* arg1) {
char *__repair_addr;

    Fn801A26FCMtx mtx;
    Vec pos;
    f32 vecA[3];
    f32 vecB[3];
    f32 outHit[3];
    f32 outN[3];
    f32 vecA2[3];
    f32 vecB2[3];
    f32 n[3];
    f32 q[3];
    f32 pos68[3];
    f32 up[3];
    f32 pos50[3];
    f32 zero[3];
    Vec delta;
    f32 tmp[3];
    Vec delta2;
    s32 count;
    f32* list;
    s32 pad;
    f32 depth;
    Fn801A26FCObj* other = (Fn801A26FCObj*)arg1;
    u32 type = *(u32*)((u8*)arg1 + 0x18);
    if (type == 0x47525550U) {
        f32* a = *(f32**)((u8*)arg0 + 0xC);
        f32* b = *(f32**)((u8*)arg1 + 0xC);
        delta.x = a[9] - b[9];
        delta.y = a[10] - b[10];
        delta.z = a[11] - b[11];
        f32 d = PSVECDotProduct(&delta, &delta);
        f32 radius = *(f32*)((u8*)arg0 + 0x24) + other->getRadius();
        if (d < radius * radius) {
            Fn801A26FCObj* obj = *(Fn801A26FCObj**)((u8*)arg1 + 0x17C);
            u8* owner;
            {
                struct VecArr { f32 v[3]; };
                *(VecArr*)&pos = *(VecArr*)((u8*)obj + 0x38);
            }
            vecA[0] = s_floatZero; vecA[1] = s_floatZero; vecA[2] = s_floatZero;
            vecB[0] = s_floatZero; vecB[1] = s_floatZero; vecB[2] = s_floatZero;
            owner = *(u8**)((u8*)arg1 + 4);
            if (owner != 0) {
__repair_addr = (char *)(owner + 0x118);

                vecA[0] = *(f32*)(__repair_addr);
                vecA[1] = *(f32*)(owner + 0x11C);
                vecA[2] = *(f32*)(owner + 0x120);
                vecB[0] = *(f32*)(owner + 0x124);
                vecB[1] = *(f32*)(owner + 0x128);
                vecB[2] = *(f32*)(owner + 0x12C);
                pos.x = pos.x + *(f32*)(owner + 0x30);
                pos.y = pos.y + *(f32*)(owner + 0x34);
                pos.z = pos.z + *(f32*)(owner + 0x38);
            }
            mtx = *obj->getMtx();
            if (tmp == (f32*)&pos) {
                f32 m3 = mtx.m[3], y = pos.y, m4 = mtx.m[4];
                f32 x = pos.x, m0 = mtx.m[0], m1 = mtx.m[1];
                f32 z = pos.z, m6 = mtx.m[6], m7 = mtx.m[7], m2 = mtx.m[2], m5 = mtx.m[5], m8 = mtx.m[8];
                tmp[0] = z * m6 + (x * m0 + y * m3);
                tmp[1] = z * m7 + (x * m1 + y * m4);
                tmp[2] = z * m8 + (x * m2 + y * m5);
            } else {
                f32 m3 = mtx.m[3], y = pos.y, m4 = mtx.m[4];
                f32 x = pos.x, m0 = mtx.m[0], m1 = mtx.m[1];
                f32 z = pos.z, m6 = mtx.m[6], m7 = mtx.m[7], m2 = mtx.m[2], m5 = mtx.m[5], m8 = mtx.m[8];
                tmp[0] = z * m6 + (x * m0 + y * m3);
                tmp[1] = z * m7 + (x * m1 + y * m4);
                tmp[2] = z * m8 + (x * m2 + y * m5);
            }
            mtx.t.x = mtx.t.x + tmp[0];
            mtx.t.y = mtx.t.y + tmp[1];
            mtx.t.z = mtx.t.z + tmp[2];
            {
                f32 pz = *(f32*)((u8*)obj + 0x2C);
                f32 py = *(f32*)((u8*)obj + 0x28);
                f32 px = *(f32*)((u8*)obj + 0x24);
                pos68[0] = px;
                pos68[1] = py;
                pos68[2] = pz;
            }
            ImpactEffect_calcHitAndNormal(*(void**)((u8*)arg0 + 0x30), &mtx, pos68, vecA, vecB,
                        *(s32*)((u8*)arg0 + 0x28), *(s32*)((u8*)arg0 + 0x2C), outHit, outN);
            if (PSVECDotProduct((Vec*)outN, (Vec*)outN) > lbl_805623AC) {
                up[0] = s_floatZero; up[1] = s_floatOne; up[2] = s_floatZero;
                fn_801B34DC(arg1, 0, (Vec*)outHit, (Vec*)outN, (Vec*)up, *(s32*)((u8*)arg0 + 0x20));
            }
        }
    } else if (type == 0x424F5820U) {
        f32* o = other->getPos();
        f32* p = *(f32**)((u8*)arg0 + 0xC);
        delta2.x = p[9] - o[9];
        delta2.y = p[10] - o[10];
        delta2.z = p[11] - o[11];
        f32 dd = PSVECDotProduct(&delta2, &delta2);
        f32 r0 = *(f32*)((u8*)arg1 + 0x30);
        f32 r = *(f32*)((u8*)arg0 + 0x24) + r0;
        if (dd < r * r) {
            u8* owner;
            vecA2[0] = s_floatZero; vecA2[1] = s_floatZero; vecA2[2] = s_floatZero;
            vecB2[0] = s_floatZero; vecB2[1] = s_floatZero; vecB2[2] = s_floatZero;
            owner = *(u8**)((u8*)arg1 + 4);
            if (owner != 0) {
                vecA2[0] = *(f32*)(owner + 0x118);
                vecA2[1] = *(f32*)(owner + 0x11C);
                vecA2[2] = *(f32*)(owner + 0x120);
                vecB2[0] = *(f32*)(owner + 0x124);
                vecB2[1] = *(f32*)(owner + 0x128);
                vecB2[2] = *(f32*)(owner + 0x12C);
            }
            {
                f32 pz = *(f32*)((u8*)arg1 + 0x2C);
                f32 py = *(f32*)((u8*)arg1 + 0x28);
                f32 px = *(f32*)((u8*)arg1 + 0x24);
                pos50[0] = px;
                pos50[1] = py;
                pos50[2] = pz;
            }
            void* r4 = other->getPos();
            ImpactEffect_calcHitAndNormal(*(void**)((u8*)arg0 + 0x30), r4, pos50, vecA2, vecB2, 0, -1, 0, 0);
        }
    } else if (type == 0x504F4C59U) {
        s32 i;
        f32 z;
        count = 0;
        extractPolyShapeData(*(void**)((u8*)arg0 + 0x30), &count, &list, &pad);
        z = s_floatZero;
        for (i = 0; i < count; i++) {
          s32 off = i * 0xC;
            zero[0] = z; zero[1] = z; zero[2] = z;
            if (fn_80198F64((u8*)list + off, (int)arg1, n, &depth, q, zero, lbl_805623C0)) {
                f32 d = depth;
                f32* e = (f32*)((u8*)list + off);
                e[0] = e[0] + q[0] * d;
                e[1] = e[1] + q[1] * d;
                e[2] = e[2] + q[2] * d;
            }
        }
    }
}
/* Address of the shape node's z-extent field at +0x44 (the x/y extents sit at +0x3C/+0x40). */
extern "C" void* getShapeNodeZExtentPtr(void* node) {
    return (u8*)node + 0x44;
}

/* Return this collision shape's bounding radius (stored at +0x178). */
extern "C" f32 getShapeBoundingRadius(void *shape) {
    return *(f32 *)((u8 *)shape + 0x178);
}

extern "C" void drawChildBeamSphereSingleRadius(void *shape) {
    extern s32 gShapeBeamColor;
    extern void drawSphereAt(s32, s32, s32, f32);
    /* Draws the beam sphere at the child (+0xC) position child+0x24 with the raw
       shape+0x24 radius. drawSphereAt only consumes r3 (position) and f1 (radius);
       the color and child arguments reproduce the original call shape. */
    s32 child = *(s32 *)((u8 *)shape + 0xC);
    drawSphereAt(child + 0x24, gShapeBeamColor, child, *(f32 *)((u8 *)shape + 0x24));
}

extern char sRingShapeVtable;
extern void drawSphereAt(s32, s32, s32, f32);
extern s32 gShapeBeamColor;
__declspec(section ".data") extern char sRingShapeVtable;
/* Ring ("RING") collision-shape constructor used by the shape factory: run the
   shared base-shape constructor, install sRingShapeVtable, and when the data
   came from a byte-swapped (big-endian) file also reverse the shape's two
   4-byte fields at +0x24 and +0x28 (its centre x/y or radius pair). */
extern "C" void* initRingShape(void* object, s32 owner, s32 byteSwap) {
    u8 byte24;
    u8 byte28;
    u8 byte25;
    u8 byte29;

    ((void(*)(void*,s32,s32))initBaseShape)(object, owner, byteSwap);
    *(void**)object = &sRingShapeVtable;
    if (byteSwap != 0) {
        byte24 = *(u8*)((u8*)object + 0x24);
        byte25 = *(u8*)((u8*)object + 0x25);
        byte28 = *(u8*)((u8*)object + 0x28);
        byte29 = *(u8*)((u8*)object + 0x29);
        *(u8*)((u8*)object + 0x24) = *(u8*)((u8*)object + 0x27);
        *(u8*)((u8*)object + 0x27) = byte24;
        *(u8*)((u8*)object + 0x25) = *(u8*)((u8*)object + 0x26);
        *(u8*)((u8*)object + 0x26) = byte25;
        *(u8*)((u8*)object + 0x28) = *(u8*)((u8*)object + 0x2B);
        *(u8*)((u8*)object + 0x2B) = byte28;
        *(u8*)((u8*)object + 0x29) = *(u8*)((u8*)object + 0x2A);
        *(u8*)((u8*)object + 0x2A) = byte29;
    }
    return object;
}

extern "C" void dispatchShapeNodeByType(s32 arg0, void *arg1) {
    extern u8 lbl_8055E5A4;
    extern u8 lbl_8055E5A5;
    extern char lbl_80333448[];
    extern char lbl_8055A4C4[];
    /* Dispatch collision/shape node handling by the 4CC type tag at node+0x18. */
    char *messageBase = lbl_80333448;
    s32 nodeType = *(s32 *)((u8 *)arg1 + 0x18);
    switch (nodeType) {
    case 'POLY':
        break;
    case 'SPHR':
        fn_8019C854(arg1, (void *)arg0);
        break;
    case 'GRUP': {
        u8 *groupEntry = (u8 *)arg1;
        s32 i = 0;
        while (i < *(s32 *)((u8 *)arg1 + 0x174)) {
            fn_8019C854(*(void **)(groupEntry + 0x24), (void *)arg0);
            groupEntry += 4;
            i++;
        }
        break;
    }
    case 'BOX ':
        if (!lbl_8055E5A4) {
            lbl_8055E5A4 = 1;
            Abend_Log(lbl_8055A4C4, messageBase + 0x22C);
        }
        break;
    case 'RAGD':
        if (!lbl_8055E5A5) {
            lbl_8055E5A5 = 1;
            Abend_Log(lbl_8055A4C4, messageBase + 0x254);
        }
        break;
    case 'FLSR':
        applyRingInfluence(arg1, (void *)arg0);
        break;
    default:
        Abend_Panic(messageBase + 0x280, nodeType);
        break;
    }
}

#pragma always_inline on
static inline void MtxMulVecInl(const f32 *m, const f32 *src, f32 *dst) {
    if (src == dst) {
        f32 x = src[0], y = src[1], z = src[2];
        dst[0] = z * m[6] + (x * m[0] + y * m[3]);
        dst[1] = z * m[7] + (x * m[1] + y * m[4]);
        dst[2] = z * m[8] + (x * m[2] + y * m[5]);
    } else {
        dst[0] = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
        dst[1] = src[2] * m[7] + (src[0] * m[1] + src[1] * m[4]);
        dst[2] = src[2] * m[8] + (src[0] * m[2] + src[1] * m[5]);
    }
}
static inline void MtxMulVecInl(const f32 *m, const f32 *src, const f32 *srcCmp, f32 *dst) {
    if (srcCmp == dst) {
        f32 x = src[0], y = src[1], z = src[2];
        dst[0] = z * m[6] + (x * m[0] + y * m[3]);
        dst[1] = z * m[7] + (x * m[1] + y * m[4]);
        dst[2] = z * m[8] + (x * m[2] + y * m[5]);
    } else {
        dst[0] = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
        dst[1] = src[2] * m[7] + (src[0] * m[1] + src[1] * m[4]);
        dst[2] = src[2] * m[8] + (src[0] * m[2] + src[1] * m[5]);
    }
}
static inline void MtxMulVecRevInl(const f32 *m, const f32 *src, f32 *dst) {
    if (dst == src) {
        f32 y = src[1], x = src[0], z = src[2];
        f32 rx = z * m[6] + (x * m[0] + y * m[3]);
        f32 ry = z * m[7] + (x * m[1] + y * m[4]);
        f32 rz = z * m[8] + (x * m[2] + y * m[5]);
        dst[0] = rx;
        dst[1] = ry;
        dst[2] = rz;
    } else {
        dst[0] = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
        dst[1] = src[2] * m[7] + (src[0] * m[1] + src[1] * m[4]);
        dst[2] = src[2] * m[8] + (src[0] * m[2] + src[1] * m[5]);
    }
}
#pragma always_inline reset
/* No-op stub in the shape/collision-node code: empty body, no calls and no state
 * touched, reachable only through a function pointer (e.g. a default virtual). */
/* Unreferenced empty stub in the shape/collision-node unit; reachable only through a function pointer (e.g. a default virtual), touches no state. */ extern "C" void noopStub801A2EC8(void) {

}

#pragma scheduling on
/* World-space AABB of a box shape: build its eight corners from the radius (+0x24)
 * and half height (+0x28) -- the horizontal half extent is radius+halfHeight --
 * transform them by the shape's matrix at box+0xC and expand outMin/outMax around
 * that matrix's translation.  Sibling of computeBoxBounds. */
extern "C" void computeBoxWorldAabb(const void *box, f32 *outMin, f32 *outMax)
{
  f32 worldCorner[3];
  f32 corners[24];
  register f32 halfA;
  register f32 halfB;
  register f32 halfC;
  halfB = *((f32 *) (((char *) box) + 0x28));
  halfA = *((f32 *) (((char *) box) + 0x24));
  halfC = halfA + halfB;
  corners[0] = -halfC;
  corners[1] = -halfC;
  corners[2] = -halfB;
  corners[3] = -halfC;
  corners[4] = -halfC;
  corners[5] = halfB;
  corners[6] = -halfC;
  corners[7] = halfC;
  corners[8] = -halfB;
  corners[9] = -halfC;
  corners[10] = halfC;
  corners[11] = halfB;
  corners[12] = halfC;
  corners[13] = -halfC;
  corners[14] = -halfB;
  corners[15] = halfC;
  corners[16] = -halfC;
  corners[17] = halfB;
  corners[18] = halfC;
  corners[19] = halfC;
  corners[20] = -halfB;
  corners[21] = halfC;
  corners[22] = halfC;
  corners[23] = halfB;
  f32 *matrix = *(f32 **) (((char *) box) + 0xC);
  outMin[0] = matrix[9];
  outMin[1] = matrix[10];
  outMin[2] = matrix[11];
  matrix = *(f32 **) (((char *) box) + 0xC);
  outMax[0] = matrix[9];
  outMax[1] = matrix[10];
  outMax[2] = matrix[11];
  f32 *worldOut = worldCorner;
  f32 *cornerGuard = corners;
  f32 *cornerIn = corners;
  int cornerIndex = 0;
  for (; cornerIndex < 8; cornerIndex++)
  {
    matrix = *(f32 **) (((char *) box) + 0xC);
    if (worldOut == cornerGuard)
    {
      f32 cx, cy, cz;
      f32 m0, m3, m6, m1, m4, m7, m2, m5, m8;
      m3 = matrix[3]; m4 = matrix[4]; m5 = matrix[5];
      m0 = matrix[0]; m1 = matrix[1]; m2 = matrix[2];
      m6 = matrix[6]; m7 = matrix[7]; m8 = matrix[8];
      cx = cornerIn[0]; cy = cornerIn[1]; cz = cornerIn[2];
      f32 t0 = cz * m6 + (cx * m0 + cy * m3);
      f32 t1 = cz * m7 + (cx * m1 + cy * m4);
      f32 t2 = cz * m8 + (cx * m2 + cy * m5);
      worldOut[0] = t0;
      worldOut[1] = t1;
      worldOut[2] = t2;
    }
    else
    {
      f32 m3, cx, m0, cy, m6, cz, m4, m1, m7, m5, m2, m8;
      m3 = matrix[3];
      cy = cornerIn[1];
      m0 = matrix[0];
      cx = cornerIn[0];
      m6 = matrix[6];
      cz = cornerIn[2];
      worldOut[0] = cx * m0 + cy * m3 + cz * m6;
      m4 = matrix[4];
      m1 = matrix[1];
      m7 = matrix[7];
      worldOut[1] = cx * m1 + cy * m4 + cz * m7;
      m5 = matrix[5];
      m2 = matrix[2];
      m8 = matrix[8];
      worldOut[2] = cx * m2 + cy * m5 + cz * m8;
    }
    worldCorner[0] += matrix[9];
    worldCorner[1] += matrix[10];
    worldCorner[2] += matrix[11];
    {
      f32 p = worldCorner[0]; f32 m = outMin[0];
      m = (m < p) ? (m) : (p);
      outMin[0] = m;
    }
    {
      f32 p = worldCorner[1]; f32 m = outMin[1];
      m = (m < p) ? (m) : (p);
      outMin[1] = m;
    }
    {
      f32 p = worldCorner[2]; f32 m = outMin[2];
      m = (m < p) ? (m) : (p);
      outMin[2] = m;
    }
    {
      f32 p = worldCorner[0]; f32 m = outMax[0];
      m = (m > p) ? (m) : (p);
      outMax[0] = m;
    }
    {
      f32 p = worldCorner[1]; f32 m = outMax[1];
      m = (m > p) ? (m) : (p);
      outMax[1] = m;
    }
    {
      f32 p = worldCorner[2]; f32 m = outMax[2];
      m = (m > p) ? (m) : (p);
      outMax[2] = m;
    }
    cornerGuard += 3;
    cornerIn += 3;
  }
}
/* Draw the red beam sphere at the child's (+0xC) position, radius = shape+0x24 + shape+0x28. */ extern "C" void drawChildBeamSphere(void *shapeObj) {
    /* Forward to drawSphereAt (matrix/translation setup via handle gShapeBeamColor):
     * the child referenced at +0xC (its +0x24 position) and a scale formed by
     * adding the two floats at +0x24 and +0x28 of this shape. */
    ((void (*)(s32, s32, f32))drawSphereAt)(*(s32*)((u8*)shapeObj + 0xC) + 0x24, gShapeBeamColor, *(f32*)((u8*)shapeObj + 0x24) + *(f32*)((u8*)shapeObj + 0x28));
}

extern char lbl_80333778[];
__declspec(section ".sdata") extern char lbl_8055A4C8[];
__declspec(section ".sdata") extern char lbl_8055A4D0[];
__declspec(section ".sdata") extern char lbl_8055A4D4[];
__declspec(section ".sdata") extern char lbl_8055A4D8[];
__declspec(section ".sdata") extern char lbl_8055A4E0[];
__declspec(section ".sdata") extern char lbl_8055A4E4[];
__declspec(section ".sdata") extern char lbl_8055A4E8[];
__declspec(section ".sdata") extern char lbl_8055A4F0[];
__declspec(section ".sdata") extern char lbl_8055A4F8[];
__declspec(section ".sdata") extern char lbl_8055A500[];
extern "C" int strcmp(const char *, const char *);
struct TagVec3 { f32 x, y, z; };
class TagNode {
public:
    virtual const char *GetName();            // 0x08
    virtual void k1(); virtual void k2(); virtual void k3(); virtual void k4();
    virtual void k5(); virtual void k6();
    virtual f32 GetFloat(const char *);       // 0x24
    virtual void k8(); virtual void k9(); virtual void k10();
    virtual TagVec3 GetVec3(const char *);    // 0x34
};
class TagList {
public:
    virtual TagNode *GetChild(const char *);  // 0x08
    virtual TagNode *GetNth(int);             // 0x0C
};
extern "C" TagList *getValueFile(void *, void *);
extern "C" void releaseValueFile(TagList *);
#pragma scheduling invalid_target
/* POLY shape constructor: installs the polygon vtable and the 'POLY' tag (+0x18), copies
   polyCount 16-byte polygon entries from polyData to +0x3C, and stores the two bounding
   vectors (minCorner/maxCorner) at +0x24..+0x38 plus two scalars at +0x10/+0x14. */
extern "C" void initPolyShape(void *polyShape, s32 transform, void *polyData, s32 polyCount, void *minCorner, void *maxCorner, f32 scalar10, f32 scalar14) {
    u32 magic = 0x504F4C59;
    void *vt = lbl_80333778;
    *(s32*)((u8*)polyShape + 4) = 0;
    *(void**)polyShape = vt;
    *(s32*)((u8*)polyShape + 8) = 0;
    *(s32*)((u8*)polyShape + 0xC) = transform;
    *(f32*)((u8*)polyShape + 0x10) = scalar10;
    *(f32*)((u8*)polyShape + 0x14) = scalar14;
    *(s32*)((u8*)polyShape + 0x18) = magic;
    *(s32*)((u8*)polyShape + 0x1C) = 0;
    *(s32*)((u8*)polyShape + 0x20) = 100;
    *(s32*)((u8*)polyShape + 0xDC) = 0;
    *(s32*)((u8*)polyShape + 0xBC) = polyCount;
    u8 *dst = (u8*)polyShape;
    u8 *src = (u8*)polyData;
    for (s32 i = 0; i < *(s32*)((u8*)polyShape + 0xBC); i++) {
        s32 t0 = *(volatile s32*)src;
        u32 t1 = *(volatile s32*)(src + 4);
        *(s32*)(dst + 0x3C) = t0;
        register unsigned int t2 = *(s32*)(src + 8);
        *(s32*)(dst + 0x40) = t1;
        f32 f = *(f32*)(src + 0xC);
        *(s32*)(dst + 0x44) = t2;
        *(f32*)(dst + 0x48) = f;
        src += 0x10;
        dst += 0x10;
    }
    f32 b2;
    register f32 b1;
    f32 b0;
    register f32 a2;
    f32 a1;
    register f32 a0;
    a0 = ((f32*)minCorner)[0];
    a1 = ((f32*)minCorner)[1];
    a2 = ((f32*)minCorner)[2];
    b0 = ((f32*)maxCorner)[0];
    b1 = ((f32*)maxCorner)[1];
    b2 = ((f32*)maxCorner)[2];
    *(f32*)((u8*)polyShape + 0x24) = a0;
    *(f32*)((u8*)polyShape + 0x28) = a1;
    *(f32*)((u8*)polyShape + 0x2C) = a2;
    *(f32*)((u8*)polyShape + 0x30) = b0;
    *(f32*)((u8*)polyShape + 0x34) = b1;
    *(f32*)((u8*)polyShape + 0x38) = b2;
}

struct Obj324C {
    void *vtbl;
    int f4, f8, fc;
    f32 f10, f14;
    int f18, f1c, f20;
    f32 f24, f28, f2c, f30, f34, f38;
    u8 pad[0xBC - 0x3C];
    int bc;
};
#pragma push
#pragma opt_lifetimes off
extern "C" void *fn_801A324C(void *arg0, int arg1, void *arg2, f32 farg0, f32 farg1) {
    register TagList *list;
    unsigned int i;
    TagNode *child;
    TagNode *node;
    *(int *)((u8 *)arg0 + 0xC) = arg1;
    *(int *)((u8 *)arg0 + 4) = 0;
    *(int *)((u8 *)arg0 + 8) = 0;
    u8 *self = (u8 *)arg0;
    *(f32 *)(self + 0x10) = farg0;
    *(int *)(self + 0x18) = 0x504F4C59;
    *(f32 *)(self + 0x14) = farg1;
    *(int *)(self + 0x20) = 100;
    *(int *)(self + 0x1C) = 0;
    *(void **)self = lbl_80333778;
    list = getValueFile(arg2, lbl_80333778);
    *(int *)(self + 0xBC) = 0;
    *(int *)(self + 0xDC) = 0;
    node = list->GetChild(lbl_8055A4C8);
    {
        const TagVec3 &v = node->GetVec3(lbl_8055A4D0);
        *(f32 *)(self + 0x24) = v.x;
        *(f32 *)(self + 0x28) = v.y;
        *(f32 *)(self + 0x2C) = v.z;
    }
    {
        const TagVec3 &v = node->GetVec3(lbl_8055A4D4);
        *(f32 *)(self + 0x30) = v.x;
        *(f32 *)(self + 0x34) = v.y;
        *(f32 *)(self + 0x38) = v.z;
    }
    for (i = 0; (child = list->GetNth(i)) != 0; i++) {
        if (strcmp(child->GetName(), lbl_8055A4D8) == 0) {
            int idx = *(int *)(self + 0xBC);
            u8 *rec;
            rec = self + idx * 0x10;
            *(int *)(self + 0xBC) = idx + 1;
            {
                const TagVec3 &v = child->GetVec3(lbl_8055A4E0);
                *(f32 *)(rec + 0x3C) = v.x;
                *(f32 *)(rec + 0x40) = v.y;
                *(f32 *)(rec + 0x44) = v.z;
            }
            *(f32 *)(rec + 0x48) = child->GetFloat(lbl_8055A4E4);
        } else if (strcmp(child->GetName(), lbl_8055A4E8) == 0) {
            int idx = *(int *)(self + 0xDC);
            u8 *rec;
            *(int *)(self + 0xDC) = idx + 1;
            rec = self + idx * 0x1C;
            {
                const TagVec3 &v = child->GetVec3(lbl_8055A4F0);
                *(f32 *)(rec + 0xC0) = v.x;
                *(f32 *)(rec + 0xC4) = v.y;
                *(f32 *)(rec + 0xC8) = v.z;
            }
            {
                const TagVec3 &v = child->GetVec3(lbl_8055A4F8);
                *(f32 *)(rec + 0xCC) = v.x;
                *(f32 *)(rec + 0xD0) = v.y;
                *(f32 *)(rec + 0xD4) = v.z;
            }
            *(f32 *)(rec + 0xD8) = child->GetFloat(lbl_8055A500);
        }
    }
    releaseValueFile(list);
    return arg0;
}
#pragma push
#pragma opt_lifetimes on
extern "C" void fn_801A34D0(void *arg0, Vec *arg1, Vec *arg2) {
    extern f32 lbl_80562380;
    struct Bounds { u8 pad0[0xC]; f32 *matrix; u8 pad1[0x14]; Vec min; Vec max; };
    Bounds *box = (Bounds *)arg0;
    f32 sp14[3];
    f32 sp8[3];
    f32 *mat = box->matrix;
    if (&sp8[0] == &box->min.x) {
        f32 x, y, z;
        f32 m0, m3, m6, m1, m4, m7, m2, m5, m8;
        m3 = mat[3]; m4 = mat[4]; m5 = mat[5];
        m0 = mat[0]; m1 = mat[1]; m2 = mat[2];
        m6 = mat[6]; m7 = mat[7]; m8 = mat[8];
        x = box->min.x; y = box->min.y; z = box->min.z;
        f32 t0 = z * m6 + (x * m0 + y * m3);
        f32 t1 = z * m7 + (x * m1 + y * m4);
        f32 t2 = z * m8 + (x * m2 + y * m5);
        sp8[0] = t0; sp8[1] = t1; sp8[2] = t2;
    } else {
        f32 nv6 = mat[6];
        {
            f32 m6, m0, m3;
            m3 = mat[3];
            m0 = mat[0];
            m6 = nv6;
            sp8[0] = (box->min.z * m6) + ((box->min.x * m0) + (box->min.y * m3));
        }
        f32 nv7 = mat[7];
        {
            f32 m7, m1, m4;
            m4 = mat[4];
            m1 = mat[1];
            m7 = nv7;
            sp8[1] = (box->min.z * m7) + ((box->min.x * m1) + (box->min.y * m4));
        }
        f32 nv8 = mat[8];
        {
            f32 m8, m2, m5;
            m5 = mat[5];
            m2 = mat[2];
            m8 = nv8;
            sp8[2] = (box->min.z * m8) + ((box->min.x * m2) + (box->min.y * m5));
        }
    }
    sp8[0] += mat[9]; sp8[1] += mat[10]; sp8[2] += mat[11];
    f32 *mat2 = *(f32 * volatile *)((u8 *)box + 0xC);
    if (&sp14[0] == &box->max.x) {
        f32 x, y, z;
        f32 m0, m3, m6, m1, m4, m7, m2, m5, m8;
        m3 = mat2[3]; m4 = mat2[4]; m5 = mat2[5];
        m0 = mat2[0]; m1 = mat2[1]; m2 = mat2[2];
        m6 = mat2[6]; m7 = mat2[7]; m8 = mat2[8];
        x = box->max.x; y = box->max.y; z = box->max.z;
        f32 t0 = z * m6 + (x * m0 + y * m3);
        f32 t1 = z * m7 + (x * m1 + y * m4);
        f32 t2 = z * m8 + (x * m2 + y * m5);
        sp14[0] = t0; sp14[1] = t1; sp14[2] = t2;
    } else {
        f32 nv6 = mat2[6];
        {
            f32 m6, m0, m3;
            m3 = mat2[3];
            m0 = mat2[0];
            m6 = nv6;
            sp14[0] = (box->max.z * m6) + ((box->max.x * m0) + (box->max.y * m3));
        }
        f32 nv7 = mat2[7];
        {
            f32 m7, m1, m4;
            m4 = mat2[4];
            m1 = mat2[1];
            m7 = nv7;
            sp14[1] = (box->max.z * m7) + ((box->max.x * m1) + (box->max.y * m4));
        }
        f32 nv8 = mat2[8];
        {
            f32 m8, m2, m5;
            m5 = mat2[5];
            m2 = mat2[2];
            m8 = nv8;
            sp14[2] = (box->max.z * m8) + ((box->max.x * m2) + (box->max.y * m5));
        }
    }
    sp14[0] += mat2[9]; sp14[1] += mat2[10]; sp14[2] += mat2[11];
    arg2->x = sp8[0];
    arg2->y = sp8[1];
    arg2->z = sp8[2];
    arg1->x = arg2->x;
    arg1->y = arg2->y;
    arg1->z = arg2->z;
    {
        struct H {
            static inline f32 minF(f32 a, f32 b) { return a < b ? a : b; }
            static inline f32 maxF(f32 a, f32 b) { return a > b ? a : b; }
        };
        arg1->x = H::minF(arg1->x, sp14[0]);
        arg1->y = H::minF(arg1->y, sp14[1]);
        arg1->z = H::minF(arg1->z, sp14[2]);
        arg2->x = H::maxF(arg2->x, sp14[0]);
        arg2->y = H::maxF(arg2->y, sp14[1]);
        arg2->z = H::maxF(arg2->z, sp14[2]);
    }
    f32 pad = 1.5f;
    arg2->x = arg2->x + pad;
    arg2->z = arg2->z + pad;
    arg1->x = arg1->x - pad;
    arg1->z = arg1->z - pad;
}
#pragma pop
/* Return the length of the larger of the two basis vectors at offsets 0x30 and 0x24. */ extern "C" f32 getMaxBasisVectorLength(s32 self) {
    /* Return the length of the larger of the two basis vectors at offsets 0x30 and 0x24. */
    f32 sqLen1 = PSVECDotProduct((Vec *)(self + 0x30), (Vec *)(self + 0x30));
    f32 sqLen2 = PSVECDotProduct((Vec *)(self + 0x24), (Vec *)(self + 0x24));
    f32 maxSqLen = sqLen2 > sqLen1 ? sqLen2 : sqLen1;
    return (f32)mslSqrt(maxSqLen);
}
#pragma fp_contract off
#pragma scheduling on
extern float s_floatZero, sNegOne, lbl_805623C0;
extern float PSVECDotProduct(float *, void *);
extern int resolveShapeContact(void *, int, void *, void *, int, int, float, float, float);
#pragma fp_contract off
#pragma scheduling on
#pragma use_lmw_stmw off
/* Resolve obstacle shape contacts: for FLSR shapes lerp floor influence toward the target value, then test each shape vertex and the shape box against the actor and emit contact responses. */ extern "C" void resolveObstacleShapeContacts(int obstacle, void *shape) {
    u8 *shapeRec = (u8 *)shape;
    f32 worldPt[3];
    f32 hitNormal[3];
    f32 hitPos[3];
    f32 normal2[3];
    f32 pos2[3];
    f32 zeroVec[3];
    f32 zeroVec2[3];
    f32 axis[3];
    f32 hitDepth;
    f32 depth2;
    switch (*(s32 *)(shapeRec + 0x18)) {
    case 0x464c5352: {
        f32 dot;
        f32 currentValue;
        f32 blend;
        f32 targetValue;
        axis[0] = s_floatZero;
        axis[1] = sNegOne;
        axis[2] = s_floatZero;
        dot = PSVECDotProduct(axis, (u8 *)*(void **)(shapeRec + 0xc) + 0xc);
        blend = __fabs(dot);
        targetValue = *(f32 *)(shapeRec + 0x58);
        currentValue = *(f32 *)(shapeRec + 0x54);
        *(f32 *)(shapeRec + 0x24) = currentValue + blend * (targetValue - currentValue);
        break;
    }
    case 0x53504852:
        break;
    default:
        return;
    }
    {
        u8 *owner = *(u8 **)(shapeRec + 4);
        if (owner != 0) {
            u8 *node = *(u8 **)(owner + 0xd0);
            if (node != 0) {
                f32 zero;
                f32 radius = lbl_805623C0;
                f32 *matrix = (f32 *)(owner + 0x3c);
                zero = s_floatZero;
                while (node != 0) {
                    f32 *vertex = (f32 *)(node + 4);
                    if (worldPt == vertex) {
                        f32 x, y, zz;
                        f32 m00, m10, m20, m01, m11, m21, m02, m12, m22;
                        m10 = matrix[3]; m11 = matrix[4]; m12 = matrix[5];
                        m00 = matrix[0]; m01 = matrix[1]; m02 = matrix[2];
                        m20 = matrix[6]; m21 = matrix[7]; m22 = matrix[8];
                        x = vertex[0]; y = vertex[1]; zz = vertex[2];
                        worldPt[0] = zz * m20 + (x * m00 + y * m10);
                        worldPt[1] = zz * m21 + (x * m01 + y * m11);
                        worldPt[2] = zz * m22 + (x * m02 + y * m12);
                    } else {
                        f32 y0, x0, m00, m10, m20, z0;
                        m10 = matrix[3]; y0 = vertex[1]; m00 = matrix[0]; x0 = vertex[0]; m20 = matrix[6]; z0 = vertex[2];
                        worldPt[0] = z0 * m20 + (x0 * m00 + y0 * m10);
                        {
                            f32 y1, x1, m01, m11, m21, z1;
                            m11 = matrix[4]; y1 = vertex[1]; m01 = matrix[1]; x1 = vertex[0]; m21 = matrix[7]; z1 = vertex[2];
                            worldPt[1] = z1 * m21 + (x1 * m01 + y1 * m11);
                        }
                        {
                            f32 y2, x2, m02, m12, m22, z2;
                            m12 = matrix[5]; y2 = vertex[1]; m02 = matrix[2]; x2 = vertex[0]; m22 = matrix[8]; z2 = vertex[2];
                            worldPt[2] = z2 * m22 + (x2 * m02 + y2 * m12);
                        }
                    }
                    worldPt[0] = worldPt[0] + *(f32 *)(owner + 0x60);
                    worldPt[1] = worldPt[1] + *(f32 *)(owner + 0x64);
                    worldPt[2] = worldPt[2] + *(f32 *)(owner + 0x68);
                    worldPt[1] = worldPt[1] + radius;
                    zeroVec[0] = zero; zeroVec[1] = zero; zeroVec[2] = zero;
                    if (fn_80198F64(worldPt, obstacle, hitPos, &hitDepth, hitNormal, zeroVec, radius)) {
                        resolveShapeContact(shape, (void *)obstacle, hitPos, (Vec *)hitNormal, 0, 0, hitDepth, s_floatZero, s_floatZero);
                    }
                    node = *(u8 **)node;
                }
            }
        }
        zeroVec2[0] = s_floatZero; zeroVec2[1] = s_floatZero; zeroVec2[2] = s_floatZero;
        if (fn_80198F64(shapeRec + 0x34, obstacle, pos2, &depth2, normal2, zeroVec2, *(f32 *)(shapeRec + 0x24))) {
            resolveShapeContact(shape, (void *)obstacle, pos2, (Vec *)normal2, 0, 0, depth2, s_floatZero, s_floatZero);
        }
    }
    }
extern f32 sShapeBeamWidth;
extern "C" void drawSolidBeam(void*, void*, s32, f32);
      /* Draw the POLY shape's debug beams: for each 16-byte vertex entry (entries at +0x3C,
     * count at +0xBC), scale x/y/z by the entry's 4th float, transform by the matrix at +0xC,
     * and draw a red (gShapeBeamColor) beam of width sShapeBeamWidth from the matrix
     * translation (the shape's world origin) to the transformed point.
     * `drawContext` is unused by the original code (the beams are drawn through globals). */
  extern "C" void debugDrawPolyBeams(void *polyShape, void *drawContext)
  {
    struct VecWords { u32 w[3]; };
    VecWords origin;
    f32 scaled[3];
    f32 worldPoint[3];
    f32 *vertex = (f32 *) (((u8 *) polyShape) + 0x3C);
    const f32 *matrix = *((const f32 **) (((u8 *) polyShape) + 0xC));
    s32 color = gShapeBeamColor;
    s32 vertexIndex = 0;
    origin = *((const VecWords *) (matrix + 9));
    for (; vertexIndex < *((s32 *) (((u8 *) polyShape) + 0xBC)); vertex += 4, vertexIndex++)
    {
      f32 vertexScale = vertex[3];
      scaled[0] = vertex[0] * vertexScale;
      scaled[1] = vertex[1] * vertexScale;
      scaled[2] = vertex[2] * vertexScale;
      const f32 *mat = *((const f32 **) (((u8 *) polyShape) + 0xC));
      /* worldPoint == scaled is never true (distinct arrays); the two branches
         mirror the target's duplicated transform code and must both stay. */
      if (worldPoint == scaled)
      {
        float m00, m01, m02, m10, m11, m20, m21, m12, m22;
        float o0, o1, o2;
        float x = scaled[0];
        float y = scaled[1];
        float z = scaled[2];
        m10 = mat[3];
        m00 = mat[0];
        m11 = mat[4];
        m01 = mat[1];
        m12 = mat[5];
        m02 = mat[2];
        m20 = mat[6];
        m21 = mat[7];
        m22 = mat[8];
        o0 = (z * m20) + ((x * m00) + (y * m10));
        o1 = (z * m21) + ((x * m01) + (y * m11));
        o2 = (z * m22) + ((x * m02) + (y * m12));
        worldPoint[0] = o0;
        worldPoint[1] = o1;
        worldPoint[2] = o2;
      }
      else
      {
        float m10 = mat[3];
        float m00 = mat[0];
        float m20 = mat[6];
        float x = scaled[0];
        float y = scaled[1];
        float z = scaled[2];
        worldPoint[0] = (z * m20) + ((x * m00) + (y * m10));
        float m11 = mat[4];
        float m01 = mat[1];
        float m21 = mat[7];
        worldPoint[1] = (z * m21) + ((x * m01) + (y * m11));
        float m12 = mat[5];
        float m02 = mat[2];
        float m22 = mat[8];
        worldPoint[2] = (z * m22) + ((x * m02) + (y * m12));
      }
      worldPoint[0] += mat[9];
      worldPoint[1] += mat[10];
      worldPoint[2] += mat[11];
      drawSolidBeam(&origin, worldPoint, color, sShapeBeamWidth);
    }

  }

#pragma push
#pragma small_data off
__declspec(section ".data") extern s32 sMeshShapeVtable;
/* 'PMSh' mesh-shape constructor: stores the transform (+0xC) and owner (+0x08), the
   'PMSH' tag, the usual 1.0/1.0/100 defaults, installs sMeshShapeVtable, loads the
   track mesh named by meshPath and derives minBound/maxBound from its vertices.
   Returns the shape. */
extern "C" void *initMeshShape(void *shape, s32 transform, s32 meshPath, s32 owner) {
    struct MeshVec {
        f32 x, y, z;
        MeshVec() {}
        MeshVec(f32 _x, f32 _y, f32 _z) : x(_x), y(_y), z(_z) {}
    };
    struct TrackMesh {
        u8 pad0[0x08];
        MeshVec *verts;   /* +0x08 */
        s32 numVerts;     /* +0x0C */
    };
    struct MeshShape {
        void *vtable;         /* +0x00 */
        s32 zero04;           /* +0x04 */
        s32 owner;            /* +0x08 */
        s32 transform;        /* +0x0C */
        f32 radius;           /* +0x10 */
        f32 factor;           /* +0x14 */
        s32 tag;              /* +0x18 */
        s32 zero1C;           /* +0x1C */
        s32 segmentCount;     /* +0x20 */
        TrackMesh *mesh;      /* +0x24 */
        MeshVec minBound;     /* +0x28 */
        MeshVec maxBound;     /* +0x34 */
        static inline f32 minF(f32 a, f32 b) {
            return a < b ? a : b;
        }
        static inline f32 maxF(f32 a, f32 b) {
            return a > b ? a : b;
        }
        static inline MeshVec vecMin(const MeshVec &a, const MeshVec &b) {
            return MeshVec(
                minF(a.x, b.x),
                minF(a.y, b.y),
                minF(a.z, b.z)
            );
        }
        static inline MeshVec vecMax(const MeshVec &a, const MeshVec &b) {
            return MeshVec(
                maxF(a.x, b.x),
                maxF(a.y, b.y),
                maxF(a.z, b.z)
            );
        }
    };
    MeshShape *self = (MeshShape *)shape;
    self->transform = transform;
    self->tag = 0x504D5348;
    self->owner = owner;
    self->zero04 = 0;
    self->radius = 1.0f;
    self->factor = 1.0f;
    self->segmentCount = 100;
    self->zero1C = 0;
    self->vtable = &sMeshShapeVtable;
    self->mesh = (TrackMesh *)loadTrackMesh((void *)meshPath);
    self->maxBound = self->mesh->verts[0];
    self->minBound = self->maxBound;
    for (s32 i = 1; i < self->mesh->numVerts; i++) {
        self->minBound = MeshShape::vecMin(self->minBound, self->mesh->verts[i]);
        self->maxBound = MeshShape::vecMax(self->maxBound, self->mesh->verts[i]);
    }
    return self;
}
#pragma pop
extern "C" void swapMeshBytes(void*);
__declspec(section ".data") extern s32 sMeshShapeVtable;
/* Construct a 'PMSH' mesh shape whose mesh header sits inline at +0x40: run the
 * shared base-shape constructor, install sMeshShapeVtable and, when the source
 * data is still big-endian, aim +0x24 at the inline mesh and byte-swap it. */
extern "C" void* initInlineMeshShape(void* shape, s32 owner, s32 byteSwap) {
    ((void(*)(void*,s32,s32))initBaseShape)(shape, owner, byteSwap);
    *(void**)shape = &sMeshShapeVtable;
    if (byteSwap != 0) {
        *(void**)((u8*)shape + 0x24) = (u8*)shape + 0x40;
        swapMeshBytes((u8*)shape + 0x40);
    }
    return shape;
}

#pragma push
#pragma small_data off
extern "C" void *__dt__Q28PSSystem7SeqHeapFv_801A3FB8(void *thisPtr, s32 deleteFlag) {
    /* PSSystem::SeqHeap destructor: install vtable, destroy owned heap object, then optionally free. */
    if (thisPtr != 0) {
        *(void **)thisPtr = &sMeshShapeVtable;
        ((void (*)(void *))releaseResourceHandle)(*(void **)((u8 *)thisPtr + 0x24));
        if (deleteFlag > 0)
            ((void (*)(void *))fn_80128668)(thisPtr);
    }
    return thisPtr;
}
#pragma pop
extern "C" void dispatchTaggedShape(void *context, void *shape) {
    /* Dispatch by the tag at shape+0x18: "GRP " (0x47525550) calls the group's virtual
       Call(context); "SPHR" (0x53504852) queries up to 0x40 mesh contact points of
       0xC bytes each around shape->data with queryMeshPointsNear (radius fltTwo * shape->scale,
       mesh from context+0x24, matrix from context+0x0C) and forwards every point to
       dispatchContactPoint as contact type 0x6E. */
    extern f32 fltTwo;
    struct SPHRArg {
        u8 pad0[0x18];
        s32 tag;
        u8 pad1[8];
        f32 scale;
        u8 pad2[0xC];
        u8 data[1];
    };
    s32 tag = *(s32 *)((u8 *)shape + 0x18);
    if ((u32)(tag + 0xB8AE0000) == 0x5550U) {
        ((Fn801A401CDispatch *)shape)->Call(context);
        return;
    }
    if ((u32)(tag + 0xACB00000) == 0x4852U) {
        u8 pointBuffer[0x300];
        register u8 *currentPoint;
        register SPHRArg *source = (SPHRArg *)shape;
        volatile s32 pointCount = 0x40;
        register f32 scaleFactor = fltTwo;
        register f32 sourceScale = source->scale;
        queryMeshPointsNear(*(s32 *)((u8 *)context + 0x24), source->data, pointBuffer,
                    (s32 *)&pointCount, *(s32 *)((u8 *)context + 0x0C),
                    scaleFactor * sourceScale);
        currentPoint = pointBuffer;
        register s32 pointIndex = 0;
        while (pointIndex < pointCount) {
            dispatchContactPoint(source, (s32)currentPoint, 0x6E, (s32)context);
            currentPoint += 0xC;
            pointIndex++;
        }
    }
}

#pragma push
#pragma processor gekko
extern "C" s32 fn_801A40F8(void *arg0, f32 * __restrict arg1, f32 *arg2, s32 arg3, f32 *arg4) {
    f32 stack[9];
    f32 ix = arg1[0];
    f32 iy = arg1[1];
    f32 *m = (f32 *)*(void **)((u8 *)arg0 + 0xC);
    f32 dx = ix - m[9];
    f32 iz = arg1[2];
    f32 temp;
    stack[6] = dx;
    f32 dy = iy - m[10];
    stack[7] = dy;
    f32 dz = iz - m[11];
    stack[8] = dz;
    f32 m8, m7, m6, m5, m4, m3, m2, m1, m0;
    m0 = m[0];
    m1 = m[1];
    temp = m[2];
    m2 = temp;
    m3 = m[3];
    m4 = m[4];
    m5 = m[5];
    m6 = m[6];
    m7 = m[7];
    m8 = m[8];
    stack[6] = (m2 * dz) + ((dy * m1) + (dx * m0));
    stack[7] = (dz * m5) + ((dy * m4) + (dx * m3));
    stack[8] = (dz * m8) + ((dy * m7) + (dx * m6));
    f32 *m2p = (f32 *)*(void **)((u8 *)arg0 + 0xC);
    if (&stack[3] == arg2) {
        f32 a1, x, a0, y, a4, a3, z, a2, a5, a6, a7, a8;
        a1 = m2p[1];
        y = arg2[1];
        a4 = m2p[4];
        a7 = m2p[7];
        a0 = m2p[0];
        x = arg2[0];
        a3 = m2p[3];
        a6 = m2p[6];
        a2 = m2p[2];
        z = arg2[2];
        a5 = m2p[5];
        a8 = m2p[8];
        stack[3] = (z * a2) + ((x * a0) + (y * a1));
        stack[4] = (z * a5) + ((x * a3) + (y * a4));
        stack[5] = (z * a8) + ((x * a6) + (y * a7));
    } else {
        {
            f32 c2, c0, c1;
            c1 = m2p[1];
            c0 = m2p[0];
            c2 = m2p[2];
            stack[3] = (arg2[2] * c2) + ((arg2[0] * c0) + (arg2[1] * c1));
        }
        {
            f32 c5, c3, c4;
            c4 = m2p[4];
            c3 = m2p[3];
            c5 = m2p[5];
            stack[4] = (arg2[2] * c5) + ((arg2[0] * c3) + (arg2[1] * c4));
        }
        {
            f32 c8, c6, c7;
            c7 = m2p[7];
            c6 = m2p[6];
            c8 = m2p[8];
            stack[5] = (arg2[2] * c8) + ((arg2[0] * c6) + (arg2[1] * c7));
        }
    }
    typedef s32 (*Call)(s32, f32 *, f32 *, s32, f32 *);
    if (((Call)MeshRayCast_801CF828)(*(s32 *)((u8 *)arg0 + 0x24), &stack[6], &stack[3], arg3, &stack[0]) != 0) {
        f32 *m3 = (f32 *)*(void **)((u8 *)arg0 + 0xC);
        if (arg4 == &stack[0]) {
            f32 b3, x, b0, y, b4, b1, z, b6, b7, b2, b5, b8;
            b3 = m3[3];
            y = stack[1];
            b4 = m3[4];
            b5 = m3[5];
            b0 = m3[0];
            x = stack[0];
            b1 = m3[1];
            b2 = m3[2];
            b6 = m3[6];
            z = stack[2];
            b7 = m3[7];
            b8 = m3[8];
            arg4[0] = (z * b6) + ((x * b0) + (y * b3));
            arg4[1] = (z * b7) + ((x * b1) + (y * b4));
            arg4[2] = (z * b8) + ((x * b2) + (y * b5));
        } else {
            {
                f32 d6, d0, d3;
                d3 = m3[3];
                d0 = m3[0];
                d6 = m3[6];
                arg4[0] = (stack[2] * d6) + ((stack[0] * d0) + (stack[1] * d3));
            }
            {
                f32 d7, d1, d4;
                d4 = m3[4];
                d1 = m3[1];
                d7 = m3[7];
                arg4[1] = (stack[2] * d7) + ((stack[0] * d1) + (stack[1] * d4));
            }
            {
                f32 d8, d2, d5;
                d5 = m3[5];
                d2 = m3[2];
                d8 = m3[8];
                arg4[2] = (stack[2] * d8) + ((stack[0] * d2) + (stack[1] * d5));
            }
        }
        return 1;
    }
    return 0;
}
#pragma pop
/* Copy the two basis vectors at offsets 0x28 and 0x34 of source into the outFirst/outSecond output vectors. */ extern "C" void copyVec3Pair(void* source, void* outFirst, void* outSecond) {
    /* Copy the two 3D vectors at offsets 0x28 and 0x34 of source into outFirst and outSecond. */
    f32 firstZ, firstY, firstX, secondZ, secondY, secondX;
    firstX = *(f32*)((u8*)source + 0x28);
    firstY = *(f32*)((u8*)source + 0x2C);
    firstZ = *(f32*)((u8*)source + 0x30);
    *(f32*)((u8*)outFirst + 0x0) = firstX;
    secondX = *(f32*)((u8*)source + 0x34);
    *(f32*)((u8*)outFirst + 0x4) = firstY;
    secondY = *(f32*)((u8*)source + 0x38);
    *(f32*)((u8*)outFirst + 0x8) = firstZ;
    secondZ = *(f32*)((u8*)source + 0x3C);
    *(f32*)((u8*)outSecond + 0x0) = secondX;
    *(f32*)((u8*)outSecond + 0x4) = secondY;
    *(f32*)((u8*)outSecond + 0x8) = secondZ;
}

#pragma scheduling invalid_target
/* Returns the length of the larger of the two basis vectors at offsets 0x34 and 0x28. */ extern "C" f32 getBasisScale(s32 self) {
    f32 firstSqLen = PSVECDotProduct((Vec *)(self + 0x34), (Vec *)(self + 0x34));
    f32 secondSqLen = PSVECDotProduct((Vec *)(self + 0x28), (Vec *)(self + 0x28));
    f32 maxSqLen = secondSqLen > firstSqLen ? secondSqLen : firstSqLen;
    /* Returns the length of the larger of the two basis vectors at offsets 0x34 and 0x28. */
    return (f32)mslSqrt(maxSqLen);
}
#pragma scheduling on
/* Debug-draw callback: forwards the holder's drawable/mesh pointer (+0x24) and
 * its transform matrix (+0xC, or null for identity) to drawMeshWireframeBeams. */
/* Debug-draw callback: wireframes the holder's triangle mesh (+0x24) using its transform matrix (+0xC, null = identity). */ extern "C" void debugDrawMeshWireframe(void* object) {
    drawMeshWireframeBeams(*(s32*)((u8*)object + 0x24), *(s32*)((u8*)object + 0xC));
}

/* List-notify callback: run notifySolid for every solid in the [count, arrayPtr] list (SOLB release path, releaseSolbResource). */ extern "C" void notifySolidsInList(void* resourceList) {
    /* Call notifySolid for each object pointer in the list at [count, arrayPtr]. */
    register s32* list = (s32*)resourceList;
    register s32 byteOffset = 0;
    register s32 index = 0;
    goto check;
loop:
    notifySolid(*(s32*)((u8*)list[1] + byteOffset));
    byteOffset += 4;
    index++;
check:
    if (index < list[0]) goto loop;
}

#pragma scheduling invalid_target
/* SOLB unload callback: run the resource release path with notifySolidsInList so every solid in the resource's list gets notified. */ extern "C" void releaseSolbResource(void* solbResource) {
    /* Release callback for a loaded SOLB resource: run the release path again with the list-notification callback (notifySolidsInList), which notifies every object in the resource's list. */
    releaseResourceEntry(solbResource, &notifySolidsInList, 0);
}

extern "C" s32 getResourceData(s32, s32*, s32, s32, s32, s32);
extern "C" void byteSwapHierarchyNodes(s32, s32);
extern "C" void relocateListPointer(s32*, s32);
extern "C" void relocateHierarchyPointer(s32*, s32);
extern "C" void relocateShortsPointer(s32*, s32);
extern "C" void relocateListEntryPointer(s32*, s32);
extern "C" void* initGroupShape(void*, s32, void*);
static inline void Swap4(u8* q) {
    u8 t;
    t = q[0]; q[0] = q[3]; q[3] = t;
    t = q[1]; q[1] = q[2]; q[2] = t;
}
extern "C" void releaseSolbResource(void*);
#pragma push
#pragma dont_inline off
extern "C" void* loadSolbResource(s32 arg0) {
    s32 size;
    u8 ok = 0;
    u8 *temp;
    Fn801A4548Hdr* h = (Fn801A4548Hdr*)((s32 (*)(s32, s32, s32*, s32, s32, s32))getResourceData)(arg0, 0x534F424C, &size, 0, 0, (s32)&ok);
    if (h && ok) {
        s32* lp = (s32*)&h->list;
        Fn801A4548Swap4((u8*)h);
        Fn801A4548Swap4((u8*)h+8);
        Fn801A4548Swap4(((u8*)lp));
        Fn801A4548Swap4((u8*)h+12);
        Fn801A4548Swap4((u8*)h+16);
        relocateListPointer(lp, (s32)h);
        relocateHierarchyPointer((s32*)&h->unk10, (s32)h);
        relocateShortsPointer((s32*)&h->shorts, (s32)h);
        for (s32 i=0; i<h->count; i++) {
            Fn801A4548Swap4(h->list+i*4);
            relocateListEntryPointer((s32*)(h->list+i*4), (s32)h);
        }
        for (s32 i=0; i<h->count2; i++) {
            Fn801A4548Swap2(h->shorts+i*2);
        }
        byteSwapHierarchyNodes(h->unk10, 0);
        for (s32 i=0; i<h->count; i++) {
            s32 q=*(s32*)(h->list+i*4);
            s32 a2 = q+0x4c;
            u8 okv = ok;
            if (q) ((void (*)(s32, s32, s32))initGroupShape)(q, okv, a2);
        }
        h->fn=(void*)loadSolbResource;
    }
    return h;
}
#pragma pop
/* SOLB relocation: add base to the stored list pointer field, leaving a zero (null) sentinel unchanged. */ extern "C" void relocateListPointer(s32 *field, s32 base) {
    /* Add delta to *value, leaving a zero (null) sentinel unchanged. */
    s32 cur = *field;
    if (cur != 0) {
        *field = cur + base;
    }
}

/* Relocate a stored offset: add base to *field when it is nonzero (0 is left as null). */
/* SOLB relocation: add the resource base to the stored hierarchy-node pointer, leaving a zero (null) field unchanged. */ extern "C" void relocateHierarchyPointer(s32* field, s32 base) {
    s32 offset = *field;
    if (offset != 0) {
        *field = offset + base;
    }
}

/* Add base to *field (the SOLB header's shorts pointer) unless it is zero. */ extern "C" void relocateShortsPointer(s32* field, s32 base) {
    /* Relocate a stored offset: add base to *pOffset, but leave a zero (null) offset untouched. */
    s32 cur = *field;
    if (cur != 0) {
        *field = cur + base;
    }
}

/* Relocate a stored offset into a pointer by adding the resource base address;
 * a zero offset (null entry) is left unchanged. */
/* SOLB relocation: add the resource base to one stored list-entry pointer, leaving a zero (null) entry unchanged. */ extern "C" void relocateListEntryPointer(s32* offsetPtr, s32 base) {
    s32 offset = *offsetPtr;
    if (offset != 0) {
        *offsetPtr = offset + base;
    }
}

#pragma push
#pragma unroll off
/* CollisionGroup::enableAll: mark every solid in the group active by setting
 * the byte at +0x40 of each entry pointer in the group's array to 1.
 * The group holds a count at +0 and a pointer to the solid array at +4. */
/* Set the active byte (+0x40) of every solid in the collision group's array to 1. */ extern "C" void enableAllCollisionGroup(void* group) {
    s32 offset;
    s32 index;
    index = 0;
    offset = 0;
    while (index < *(s32*)group) {
        void** solids = *(void***)((u8*)group + 4);
        index += 1;
        void* solid = *(void**)((u8*)solids + offset);
        *(u8*)((u8*)solid + 0x40) = 1;
        offset += 4;
    }
}
#pragma pop
/* Prepares each entry pointer in a collision group's list (count at +0, entries at +4) by calling the per-entry prepare stub on it; no-op for a null group. */ extern "C" void prepareCollisionGroup(void* groupInfo) {
    /* Iterates a group's entries and calls dispatchNotifyInterface on each, if the group is non-null. */
    register s32* groupData = (s32*)groupInfo;
    if (groupData == 0) {
        return;
    }
    register s32 counter;
    register s32 byteOffset;
    byteOffset = 0;
    counter = 0;
    goto check;
loop:
    dispatchNotifyInterface((void*)(*(s32*)((u8*)groupData[1] + counter)));
    counter += 4;
    byteOffset++;
check:
    if (byteOffset < groupData[0]) goto loop;
}

#pragma opt_tail_call on
/* Switch a soevent instance on/off: when its active byte changes, post EFX event 12 carrying the instance id and the new state, then store it. */ extern "C" void setSoeventInstanceActive(void* soevent, u8 active) {
    /* If the instance's active/state byte at +0x40 changes, post an event (id 12) carrying its value at +0x38 and the new state, then store it. */
    if (*(u8*)((u8*)soevent + 0x40) != active) {
        struct Local {
            s32 value;
            u8 type;
        } local;
        local.value = *(s32*)((u8*)soevent + 0x38);
        local.type = active;
        appendObjectEventRecord(12, (s32*)&local.value, 8);
        *(u8*)((u8*)soevent + 0x40) = active;
    }
}

/* Set the "dyno" attribute to "unknown" via the two-string virtual method (vtable slot 0x18) on the interface held at +0x48 of owner. */ extern "C" void setOwnerDynoAttrUnknown(void* owner) {
    /* Invoke the fifth virtual method (vtable slot 0x18) on the interface object stored at +0x48 of owner, passing the strings "dyno" and "unknown". */
    struct VTable {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void notify(void*, void*);
    };
    VTable* iface = *(VTable**)((u8*)owner + 0x48);
    iface->notify(&lbl_8055A508, &lbl_8055A510);
}

extern "C" void queueGroundInfluenceBool(void*, s32, f32, f32);
void updateShapeTransform(void* instance) {
    struct Matrix { virtual void v0(); virtual void update(); };
    u8* obj = (u8*)instance;
    s32 shapeType;
    void* shape;
    f32 scale;
    f32 shapeScale;
    f32 scaledOffset;
    f32 posX;
    f32 posY;
    f32 posZ;
    volatile f32 out[3];

    /* Mark the instance dirty, update its attached shape's matrix, then recompute
     * the world position for sphere ('SPHR') or tube ('TUBE') shapes. */
    *(u8*)(obj + 0x40) = 1;
    ((Matrix*)*(void**)(obj + 0x3C))->update();
    shapeType = *(s32*)((u8*)*(void**)(obj + 0x3C) + 0x18);
    if (shapeType == 0x53504852) {
        shape = *(void**)(obj + 0x3C);
        queueGroundInfluenceBool((u8*)shape + 0x38, 0, *(f32*)((u8*)shape + 0x34), *(f32*)((u8*)shape + 0x3C));
        queueGroundInfluenceBool(obj + 0x2C, 0, *(f32*)(obj + 0x28), *(f32*)(obj + 0x30));
    }
    if (shapeType == 0x54554245) {
        scale = *(f32*)(obj + 0x20) > s_floatZero ? sNegOne : s_floatOne;
        shapeScale = *(f32*)((u8*)*(void**)(obj + 0x3C) + 0x28);
        scaledOffset = scale * shapeScale;
        posX = *(f32*)(obj + 0x28) + *(f32*)(obj + 0x1C) * scaledOffset;
        posY = *(f32*)(obj + 0x2C) + *(f32*)(obj + 0x20) * scaledOffset;
        posZ = *(f32*)(obj + 0x30) + *(f32*)(obj + 0x24) * scaledOffset;
        out[0] = posX;
        out[1] = posY;
        out[2] = posZ;
        queueGroundInfluenceBool(obj + 0x2C, 0, posX, posZ);
    }
}

/* If the solid/instance has a notify interface at +0x48, dispatch it to every registered listener (notifyListeners). */
/* Dispatch the solid's notify interface to every registered listener when the interface pointer at +0x48 is present. */ void dispatchNotifyInterface(void* solid) {
    if (*(s32*)((u8*)solid + 0x48) != 0) {
        notifyListeners();
    }
}

extern "C" void notifySolidListeners(void);
extern "C" void applyBoxInfluence(void*, void*, s32, s32);
extern "C" s32 resolveBoxShapeContact(void*, void*);
extern f32 lbl_8056237C;
extern f32 lbl_80562300;
extern void addOffsetVector(void*, void*);
extern void transformInputToWorld(void*);
extern void drawSphereAt(void*, s32, f32);
/* If the solid/instance has a notify interface at +0x48, dispatch it to every listener in the first dispatch list. */ void notifySolid(s32 solid) {
    /* If the solid/instance has a notify interface at +0x48, dispatch it to every listener in the first dispatch list (notifySolidListeners). */
    if (*(s32*)((u8*)solid + 0x48) != 0) {
        notifySolidListeners();
    }
}

#pragma scheduling invalid_target
/* Sound-event trigger hit by a vehicle: when the trigger instance is active
 * (+0x40), runs its sound event (runVehicleSoeventInstance = SoeventTrigger_Update, which
 * takes instance/position/object straight from r3-r5) and, if it has
 * listeners (+0x48), tells them too (notifySoeventListeners). */
/* Soevent trigger hit by a vehicle: run the trigger's sound-event instance when active, and notify its listeners if any. */ extern "C" void hitSoeventTrigger(s32 instance, s32 position, s32 object, s32 extra) {
    if (*(u8*)((u8*)instance + 0x40) != 0) {
        runVehicleSoeventInstance();
        if (*(s32*)((u8*)instance + 0x48) != 0) {
            notifySoeventListeners((void*)instance, (void*)position, (void*)object, (void*)extra);
        }
    }
}
#pragma scheduling on
/* Soevent / static-object node constructor: installs the soevent vtable and copies the
   caller's 12-word world matrix into the node at +0x04, then stores classId (+0x34),
   instanceId (+0x38), owner (+0x3C) and the context hook (+0x48) and lets the owner's
   vtable slot 9 see the new node.  Returns the node. */
extern "C" void* initSoeventNode(void* node, s32 instanceId, s32 classId, void* owner, u32* worldMatrix, s32 context, s32 arg6) {
    struct VTable2C {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void Call(void*, s32, s32);
    };
    register void* vtable = lbl_803336F8;
    s32 t11, t10, t9, t8, t7, t6, t5, t4, t3, t2, t1, t0;
    t0 = *(volatile s32*)((char*)worldMatrix + 0x00);
    t2 = *(volatile s32*)((char*)worldMatrix + 0x08);
    t3 = *(volatile s32*)((char*)worldMatrix + 0x0C);
    t4 = *(volatile s32*)((char*)worldMatrix + 0x10);
    t5 = *(volatile s32*)((char*)worldMatrix + 0x14);
    t6 = *(volatile s32*)((char*)worldMatrix + 0x18);
    t1 = *(volatile s32*)((char*)worldMatrix + 0x04);
    t8 = *(volatile s32*)((char*)worldMatrix + 0x20);
    t9 = *(volatile s32*)((char*)worldMatrix + 0x24);
    t10 = *(volatile s32*)((char*)worldMatrix + 0x28);
    t7 = *(volatile s32*)((char*)worldMatrix + 0x1C);
    t11 = *(volatile s32*)((char*)worldMatrix + 0x2C);
    *(void**)((u8*)node + 0x3C) = owner;
    *(s32*)((u8*)node + 0x38) = instanceId;
    *(s32*)((u8*)node + 0x48) = context;
    *(s32*)((u8*)node + 0x34) = classId;
    *(s32*)((u8*)node + 4) = t0;
    *(s32*)((u8*)node + 8) = t1;
    *(s32*)((u8*)node + 0xC) = t2;
    *(s32*)((u8*)node + 0x10) = (s32)t3;
    *(s32*)((u8*)node + 0x14) = t4;
    *(s32*)((u8*)node + 0x18) = t5;
    *(s32*)((u8*)node + 0x1C) = t6;
    *(s32*)((u8*)node + 0x20) = t7;
    *(s32*)((u8*)node + 0x24) = t8;
    *(s32*)((u8*)node + 0x28) = t9;
    *(s32*)((u8*)node + 0x2C) = (int)t10;
    *(void**)node = vtable;
    *(s32*)((u8*)node + 0x30) = t11;
    ((VTable2C*)owner)->Call(node, classId, (s32)owner);
    updateShapeTransform(node);
    return node;
}

#pragma push
#pragma dont_inline off
#pragma use_lmw_stmw off
/* Group-shape constructor: installs the group vtable, byte-swaps the two 6-word child
   transforms when the data came from a file, then hands the child shape (arg2) to the
   constructor selected by its FourCC tag at +0x18 (BOX / SPHR / TUBE / RING / PMSH);
   unknown tags leave the child slot null.  Returns the group shape. */
extern "C" void* initGroupShape(void* groupShape, s32 byteSwap, void* childShape) {
    u8* p = (u8*)groupShape;
    s32 magic;
    *(void**)groupShape = lbl_803336F8;
    if (byteSwap) {
        u8 b3a, b3b, b36, b37, b34, b38, b35, b39;
        b34 = p[0x34];
        b37 = p[0x37];
        b35 = p[0x35];
        b36 = p[0x36];
        b38 = p[0x38];
        b3b = p[0x3B];
        b39 = p[0x39];
        b3a = p[0x3A];
        p[0x34] = b37;
        p[0x37] = b34;
        p[0x35] = b36;
        p[0x36] = b35;
        p[0x38] = b3b;
        p[0x3B] = b38;
        p[0x39] = b3a;
        p[0x3A] = b39;
        for (s32 i = 0; i < 2; i++) {
            u8* q = p + 4 + i * 0x18;
            Swap4(q); Swap4(q + 4); Swap4(q + 8);
            Swap4(q + 0xC); Swap4(q + 0x10); Swap4(q + 0x14);
        }
    }
    *(s32*)(p + 0x48) = 0;
    magic = *(s32*)((u8*)childShape + 0x18);
    if (byteSwap) Swap4((u8*)&magic);
    switch (magic) {
    case 0x424F5820:
        if (childShape) childShape = ((void* (*)(void*, void*, s32))initBoxShape)(childShape, groupShape, byteSwap);
        *(void**)(p + 0x3C) = childShape;
        break;
    case 0x53504852:
        if (childShape) childShape = ((void* (*)(void*, void*, s32))initSphereShape)(childShape, groupShape, byteSwap);
        *(void**)(p + 0x3C) = childShape;
        break;
    case 0x54554245:
        if (childShape) childShape = ((void* (*)(void*, void*, s32))TubeShapeCtor)(childShape, groupShape, byteSwap);
        *(void**)(p + 0x3C) = childShape;
        break;
    case 0x52494E47:
        if (childShape) childShape = ((void* (*)(void*, void*, s32))initRingShape)(childShape, groupShape, byteSwap);
        *(void**)(p + 0x3C) = childShape;
        break;
    case 0x504D5348:
        if (childShape) childShape = ((void* (*)(void*, void*, s32))initInlineMeshShape)(childShape, groupShape, byteSwap);
        *(void**)(p + 0x3C) = childShape;
        break;
    default:
        *(void**)(p + 0x3C) = 0;
        break;
    }
    updateShapeTransform(groupShape);
    return groupShape;
}
#pragma pop
/* Static initializer: load the "track.msh" mesh resource and cache its handle in trackMesh. */
extern "C" void initTrackMesh(void) {
    trackMesh = loadTrackMesh(&trackMeshResourceName[0]);
}
#pragma pop
/* Release the global subsystem handle trackMesh if set, then clear it. */
/* Release the global trackMesh resource handle if set, then clear it. */ extern "C" void releaseTrackMesh(void) {
    if (trackMesh != 0) {
        ((void (*)(s32))releaseResourceHandle)(trackMesh);
        trackMesh = 0;
    }
}

extern "C" void notifyListeners(void);
extern s32 trackMesh;
extern void releaseResourceHandle(void);
extern s32 MeshRayCast_801CF828(s32, s32, s32, s32, s32);
/* Ray-cast against the cached "track.msh" mesh (trackMesh); on a hit, record result code 0x6E in *resultCodeOut and return 1. */
extern "C" s32 rayCastTrackMesh(Vec *origin, Vec *dir, f32 *ioDist, Vec *normalOut, s32 *resultCodeOut) {
    if ((trackMesh != 0) && (MeshRayCast_801CF828((s32)trackMesh, (s32)origin, (s32)dir, (s32)ioDist, (s32)normalOut) != 0)) {
        *resultCodeOut = 0x6E;
        return 1;
    }
    return 0;
}

/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator (MemFreeRing source 3) when the delete flag is positive, then return it. */ extern "C" s32 deleteObjectIfDeleting31(s32 object, s32 shouldDestroy) {
    /* If object is non-null and shouldDestroy > 0, signal it for destruction
     * via fn_80128668 (calls MemFreeRing with mode 3). Returns the object. */
    if (object != 0 && shouldDestroy > 0) {
        fn_80128668();
    }
    return object;
}

/* CodeWarrior scalar deleting destructor: hands the object to operator delete (MemFreeRing source 3) when the delete flag is positive, then returns the pointer. */ extern "C" s32 deleteObjectIfDeleting34(s32 object, s32 deleteFlag) {
    /* If object is non-null and shouldDestroy > 0, signal it for destruction
     * via fn_80128668 (calls MemFreeRing with mode 3). Returns the object. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

extern "C" s32 freeCppObjectIfShouldDestroy(s32 object, s32 shouldDestroy) {
    /* fn_80128668 is the project-wide C++ deallocator (operator delete: frees a "new"
       object via MemFreeRing, allocation source id 3); project name freeCppObject. */
    if (object != 0 && shouldDestroy > 0) {
        fn_80128668();
    }
    return object;
}

/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator (MemFreeRing source 3) when the delete flag is positive, then return it. */ extern "C" s32 deleteObjectIfDeleting33(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator (MemFreeRing source 3) when the delete flag is positive, then return it. */ extern "C" s32 deleteObjectIfDeleting35(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* fn_80128668 is the project-wide C++ deallocator (operator delete: frees a "new"
 * object via MemFreeRing, allocation source id 3); project name freeCppObject. */
extern "C" s32 freeCppObjectIfCountPositive(s32 ptr, s32 count) {
    if (ptr != 0 && count > 0) {
        fn_80128668();
    }
    return ptr;
}

/* fn_80128668 is the project-wide C++ deallocator (operator delete: frees a "new"
 * object via MemFreeRing, allocation source id 3); project name freeCppObject. */
extern "C" s32 freeCppObjectWhenDeleting(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* fn_80128668 is the project-wide C++ deallocator (operator delete: frees a "new"
 * object via MemFreeRing, allocation source id 3); project name freeCppObject. */
extern "C" s32 freeObjectIfCountPositive(s32 ptr, s32 count) {
    if (ptr != 0 && count > 0) {
        fn_80128668();
    }
    return ptr;
}

/* Return the shape's own sphere radius (the float at +0x24), used as the ray-cast
   test sphere and passed to drawSphereAt for beam spheres. */
extern "C" f32 getShapeRadius(void *shape) {
    return *(f32 *)((u8 *)shape + 0x24);
}

/* Set the group container's active index (+0x180) to -1, meaning no selection. */ extern "C" void clearGroupActiveIndex(void* container) {
    /* Clear this container's active index at +0x180 to -1 (no selection). */
    *(s32*)((u8*)container + 0x180) = -1;
}

/* Return the collision shape's outer bounding radius (the float at +0x30); distance cutoffs pair it with the +0x24 inner radius. */
extern "C" f32 getShapeOuterRadius(void *shape) {
    return *(f32 *)((u8 *)shape + 0x30);
}

/* Return the sphere-shape radius field at +0x24 (same field as getShapeRadius). */ extern "C" f32 getSphereShapeRadius(void *shape) {
    /* Return the floating-point field at offset 0x24 of object. */
    return ((f32 *)shape)[0x24 / 4];
}

/* Return the shape's half height (the float at +0x28), the axial half extent of a
   cylinder/capsule shape whose radius is at +0x24. */
extern "C" float getShapeHalfHeight(void* shape) {
    return *(float*)((char*)shape + 0x28);
}

/* Default shape-vtable accessor (slot next to the radius/half-height getters): a shape
   that does not provide the queried feature answers 0. */
extern "C" s32 alwaysZeroShapeSlot(void) {
    return 0;
}

/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator (fn_80128668, MemFreeRing source 3) when the delete flag is positive, then return it. */ extern "C" s32 deleteObjectIfDeleting36(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Getter: return the object's listener/notify interface pointer at +0x48; nonzero means
   there are listeners to dispatch to. */
extern "C" s32 getNotifyListener(void* object) {
    return *(s32*)((u8*)object + 0x48);
}

/* Return the address of the sub-object embedded at +0x28 of the given object. */
/* Return the address of the sub-object embedded at +0x28 of the owner. */ extern "C" s32 getSubObjectAt28(s32 owner) {
    return owner + 0x28;
}

/* Getter: return the byte flag at offset 0x40 of the given object. */
/* Return the SoeventInstance active flag at +0x40 (set by setSoeventInstanceActive). */ extern "C" u8 getSoeventInstanceActive(void *instance) { return *((u8*)instance + 0x40); }

extern "C" void setSoeventInstanceActive(void*, u8);

/* Typed thunk for setSoeventInstanceActive: forward the instance and its new state
 * unchanged (the instance byte at +0x40 is only stored when the state changes). */
/* Typed thunk for setSoeventInstanceActive: forwards the instance and its new state unchanged (the state byte at +0x40 is only stored when it changes). */ extern "C" void setSoeventInstanceActiveThunk(void *instance, u8 active) {
    ((void (*)(void *, u8))setSoeventInstanceActive)(instance, active);
}

/* Call virtual slot 0x40 on the sub-object at owner+0x3C, if present. */ extern "C" void invokeSubObjectSlot40(void* owner) {
    /* Invoke the slot-0x40 hook on the sub-object held at +0x3C of the owner. */
    VTab19* part = *(VTab19**)((u8*)owner + 0x3C);
    if (part == NULL) {
        return;
    }
    part->v14();
}

/* Return the id field at +0x20 of the shape attached to a collision instance at +0x3C, or -1 if no shape is attached. */ extern "C" s32 getAttachedShapeId(void* owner) {
    /* Return the +0x20 field of the sub-object held at +0x3C of 'owner', or -1 if absent. */
    void* part = *(void**)((u8*)owner + 0x3C);
    if (part != NULL) {
        return *(s32*)((u8*)part + 0x20);
    }
    return -1;
}

/* Read the shape's 5th packed parameter word at +0x34 (the +0x24..+0x34 words are
 * byte-swapped at file load); setter is setShapeParamWord4. */
extern "C" s32 getShapeParamWord4(void* shape) {
    return *(s32*)((u8*)shape + 0x34);
}

/* Setter for the shape parameter word at +0x34 (byte-swapped at file load, read back by
   getShapeParamWord4). */
extern "C" void setShapeParamWord4(void* shape, s32 value) {
    *(s32*)((u8*)shape + 0x34) = value;
}
extern void* sCapsuleShapeVtable;
extern f32 floatThreePointThreeFive;
typedef void (*VFunc)(void*);
typedef void (*VFuncArg)(void*, s32);
extern f32 sNegOne;
class Fn8019E874Dispatch {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual Vec* GetVector();
};

