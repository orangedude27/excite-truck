// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
typedef struct { s32 w[12]; } Blk12;
typedef struct { s32 w[9]; } Blk9;
static inline void MtxMulVec3(f32 *m, f32 *src, f32 *dst) {
    f32 x, y, z;
    if (dst == src) {
        x = src[0]; y = src[1]; z = src[2];
        dst[0] = (x * m[0] + y * m[3]) + z * m[6];
        dst[1] = (x * m[1] + y * m[4]) + z * m[7];
        dst[2] = (x * m[2] + y * m[5]) + z * m[8];
    } else {
        x = src[0]; y = src[1]; z = src[2];
        dst[0] = (x * m[0] + y * m[3]) + z * m[6];
        dst[1] = (x * m[1] + y * m[4]) + z * m[7];
        dst[2] = (x * m[2] + y * m[5]) + z * m[8];
    }
}

extern void fn_80128668(void *);
extern void invalidateIndex(void *);
extern s32 sStreamObjectVtable[16];
extern f32 lbl_80561B78;
extern f32 lbl_80561B7C;
extern void updateNodeTransform(void *);
extern f32 PSVECMag(f32 *);
extern f64 sin(f64);
extern f64 cos(f64);
extern void fn_8017AE94(void *, f32 *, f32 *, f32);
extern f64 lbl_80561B90;
extern f32 lbl_80561B80, lbl_80561B84, lbl_80561B88, lbl_80561B8C;

#pragma cplusplus on
struct Fn80179E00Dummy {
    virtual void m0() = 0;
    virtual void m1() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
};
struct Fn80179F94Dummy {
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
    virtual f32 m13(void *, void *, s32) = 0;
};
extern "C" inline void fn_80179E00_virtual_call(void *obj) {
    ((Fn80179E00Dummy *)obj)->m8();
}
#pragma cplusplus reset
extern void fn_80179E00_virtual_call(void *);

#pragma scheduling off
static f32 fn_load(void) { return lbl_80561B78; }
#pragma scheduling invalid_target
/* Initialize a freshly created stream object: install the vtable sStreamObjectVtable,
   clear its data-block pointer, set the identity transform matrix at +0x3C,
   then refresh the transform and initialize the subobject at +0x6C. */
/* Base initializer for a stream-loaded object: install the sStreamObjectVtable, clear the data-block pointer at +0xC, write the identity transform at +0x3C, refresh the node transform and reset the +0x6C subobject. Returns the object. */ void *initStreamObject(void *object) {
    f32 zero = 0.0f;
    f32 one = 1.0f;
    s32 nullBlock;
    *(s32 *)object = (s32)&sStreamObjectVtable[0];
    nullBlock = 0;
    *(s32 *)((u8 *)object + 0xC) = nullBlock;
    *(f32 *)((u8 *)object + 0x3C) = one;
    *(f32 *)((u8 *)object + 0x40) = zero;
    *(f32 *)((u8 *)object + 0x44) = zero;
    *(f32 *)((u8 *)object + 0x48) = zero;
    *(f32 *)((u8 *)object + 0x4C) = one;
    *(f32 *)((u8 *)object + 0x50) = zero;
    *(f32 *)((u8 *)object + 0x54) = zero;
    *(f32 *)((u8 *)object + 0x58) = zero;
    *(f32 *)((u8 *)object + 0x5C) = one;
    *(f32 *)((u8 *)object + 0x60) = zero;
    *(f32 *)((u8 *)object + 0x64) = zero;
    *(f32 *)((u8 *)object + 0x68) = zero;
    updateNodeTransform(object);
    invalidateIndex((u8 *)object + 0x6C);
    return object;
}
#pragma scheduling on
/* Head of a stream-loaded object (vtable sStreamObjectVtable).  createStreamObject creates one
 * through its provider, records the size of the data block it came from and calls
 * the first virtual method, initBodyStateBlock, which reads the block and stores its
 * pointer at +0x0C. */
struct StreamObjectHeader {
    void *vtable;    /* 0x00: sStreamObjectVtable */
    s32 unk04;       /* 0x04: cleared by initBodyStateBlock and updateStreamObject */
    s32 blockSize;   /* 0x08: size of the data block the object was loaded from */
    void *block;     /* 0x0C: the data block itself */
};

/* Record on a stream object (+0x08) the size of the data block it was created from. */
void setObjectBlockSize(void *object, s32 blockSize) {
    ((struct StreamObjectHeader *)object)->blockSize = blockSize;
}

/* Initializes an object state block from a source descriptor: stores source pointer/id, clears counters/flags, sets float fields to defaults (0 or 1), and initializes a subobject at +0x6C. */
/* Base initializer: stores the descriptor pointer/first word, zeroes counters/flags, sets float fields to 1.0, and resets the subobject at +0x6C. */ void initBodyStateBlock(void *self, void *descriptor) {
#define InitSubObject_0x6C invalidateIndex
    f32 b;
    f32 a;
    s32 zero;
    a = lbl_80561B7C;
    zero = 0;
    *(s32 *)((u8 *)self + 0xC) = (s32)descriptor;
    b = lbl_80561B78;
    *(f32 *)((u8 *)self + 0x30) = a;
    *(f32 *)((u8 *)self + 0x34) = a;
    *(f32 *)((u8 *)self + 0x38) = a;
    *(s32 *)((u8 *)self + 0x24) = zero;
    *(s32 *)((u8 *)self + 0x28) = zero;
    *(f32 *)((u8 *)self + 0x2C) = a;
    *(s32 *)((u8 *)self + 0x10) = *(s32 *)descriptor;
    *(s32 *)((u8 *)self + 0x4) = zero;
    *(f32 *)((u8 *)self + 0x3C) = b;
    *(f32 *)((u8 *)self + 0x40) = a;
    *(f32 *)((u8 *)self + 0x44) = a;
    *(f32 *)((u8 *)self + 0x48) = a;
    *(f32 *)((u8 *)self + 0x4C) = b;
    *(f32 *)((u8 *)self + 0x50) = a;
    *(f32 *)((u8 *)self + 0x54) = a;
    *(f32 *)((u8 *)self + 0x58) = a;
    *(f32 *)((u8 *)self + 0x5C) = b;
    *(f32 *)((u8 *)self + 0x60) = a;
    *(f32 *)((u8 *)self + 0x64) = a;
    *(f32 *)((u8 *)self + 0x68) = a;
    InitSubObject_0x6C((u8 *)self + 0x6C);
#undef InitSubObject_0x6C
}

#pragma cplusplus on
/* Per-frame stream-object update: clear the +0x04 word, run each child's m8 virtual, recompute the node transform, snapshot the world matrix/position at +0xA0, and reset the +0x6C subobject. */ extern "C" void updateStreamObject(void *object) {
    /* Resets the object's per-frame state, updates children and transform, snapshots the current transform, and clears a flag word. */
    struct Dummy {
        virtual void m0() = 0; virtual void m1() = 0; virtual void m2() = 0;
        virtual void m3() = 0; virtual void m4() = 0; virtual void m5() = 0;
        virtual void m6() = 0; virtual void m7() = 0; virtual void m8() = 0;
    };
    s32 childIndex;
    void *childIter;
    s32 m, l, k, j, h, g, f, e, d, c, b, a;
    volatile s32 *base = (volatile s32 *)object;

    *(s32 *)((u8 *)object + 4) = 0;
    childIndex = 0;
    childIter = object;
    goto check;
loop:
    ((struct Dummy *)*(void **)((u8 *)childIter + 0x14))->m8();
    childIter = (u8 *)childIter + 4;
    childIndex++;
check:
    if (childIndex < *(s32 *)((u8 *)object + 0x28)) goto loop;
    updateNodeTransform(object);
    b = base[0x70 / 4]; a = base[0x74 / 4];
    c = base[0x78 / 4]; d = base[0x7C / 4];
    e = base[0x80 / 4]; f = base[0x84 / 4];
    g = base[0x88 / 4]; h = base[0x8C / 4];
    j = base[0x90 / 4]; k = base[0x94 / 4];
    l = base[0x98 / 4]; m = base[0x9C / 4];
    *(s32 *)((u8 *)object + 0xA0) = b; *(s32 *)((u8 *)object + 0xA4) = a;
    *(s32 *)((u8 *)object + 0xA8) = c; *(s32 *)((u8 *)object + 0xAC) = d;
    *(s32 *)((u8 *)object + 0xB0) = e; *(s32 *)((u8 *)object + 0xB4) = f;
    *(s32 *)((u8 *)object + 0xB8) = g; *(s32 *)((u8 *)object + 0xBC) = h;
    *(s32 *)((u8 *)object + 0xC0) = j; *(s32 *)((u8 *)object + 0xC4) = k;
    *(s32 *)((u8 *)object + 0xC8) = l; *(s32 *)((u8 *)object + 0xCC) = m;
    invalidateIndex((u8 *)object + 0x6C);
    return;
}
#pragma cplusplus reset
/* Empty stub with no implementation. */
/* Empty no-op stub in the stream-object module; no callers found in this build. */ void noopStreamObjectStub(void) {

}

/* Intended names: fn_80179EE8 = destroyStreamObject (stream-object destructor),
 * fn_80128668 = freeCppObject (frees a C++ "new" object via MemFreeRing, alloc
 * source 3).  rename_symbol is blocked while the unconfigured review-only file
 * src/game/iy_nw4r_snd.cpp still references the generated names (the tool
 * rewrites it on disk, then ninja fails on its missing build rule); the alias
 * below keeps fn_80128668 readable while the exported symbols stay generated. */
#define freeCppObject fn_80128668

#pragma dont_inline on
#pragma cplusplus on
extern "C" void *fn_80179EE8(void *obj, s32 shouldFree) {
    struct ChildDummy {
        virtual void dispose(s32) = 0;
    };
    u8 *cursor;
    void *child;
    s32 index;

    /* Stream-object destructor (sStreamObjectVtable slot +0xC): re-install the base
     * vtable, dispose every contained child (pointer array at +0x14, count at +0x28)
     * through the child's slot-0 virtual with argument 1, and free the object itself
     * through MemFreeRing when shouldFree > 0.  Returns obj. */
    if (obj != NULL) {
        *(s32 *)obj = (s32)&sStreamObjectVtable[0];
        cursor = (u8 *)obj;
        index = 0;
        goto check;
    loop:
        child = *(void **)(cursor + 0x14);
        if (child != NULL)
            ((ChildDummy *)child)->dispose(1);
        cursor += 4;
        index += 1;
    check:
        if (index < *(s32 *)((u8 *)obj + 0x28))
            goto loop;
        if (shouldFree > 0)
            freeCppObject(obj);
    }
    return obj;
}
#pragma cplusplus reset
#pragma dont_inline reset

#pragma push
#pragma scheduling off
#pragma cplusplus on
extern "C" void appendMeasuredChild(void *container, void *child) {
    /* Append child to the container's child list (array at +0x14, count at +0x24/+0x28),
       ask the child for its fit value through vtable slot +0x3C, and keep the largest
       value seen in the container's +0x2C max field. */
    s32 childCount;
    void *slot;
    f32 fitValue;
    f32 maxValue;

    childCount = *(s32 *)((u8 *)container + 0x24);
    slot = (u8 *)container + childCount * 4;
    *(void **)((u8 *)slot + 0x14) = child;
    childCount++;
    *(s32 *)((u8 *)container + 0x24) = childCount;
    *(s32 *)((u8 *)container + 0x28) = childCount;
    fitValue = ((Fn80179F94Dummy *)child)->m13(child, slot, childCount - 1);
    maxValue = *(f32 *)((u8 *)container + 0x2C);
    maxValue = maxValue > fitValue ? maxValue : fitValue;
    *(f32 *)((u8 *)container + 0x2C) = maxValue;
}
#pragma cplusplus reset
#pragma pop
/* Empty stub. */
/* Unreferenced empty stub (single blr) between the container-child append helper and copyBytes. */ void noopStub8017A004(void) {

}

/* Byte-by-byte copy of count bytes from src to dst; the goto form keeps the original codegen. */
/* Byte-by-byte copy of count bytes from src to dst; the goto form preserves the original codegen. */ void copyBytes(unsigned char *dst, unsigned char *src, int count) {
    goto check;
loop:
    *dst++ = *src++;
check:
    if (--count >= 0) goto loop;
}

extern f32 lbl_80561B80, lbl_80561B84, lbl_80561B88, lbl_80561B8C;
extern f32 lbl_80561B98, lbl_80561B9C;
extern f32 s_floatEpsilon[];
extern f64 acosThunk(f64);
extern f32 mslSqrt(void *, int, int, f32, f32, f32, f32, f32, f32, f32);
extern f64 lbl_80561B90;
extern f32 PSVECMag(f32 *);
extern f64 sin(f64);
extern f64 cos(f64);
extern void fn_8017AE94(void *, f32 *, f32 *, f32);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
void fn_8017A028(void *o, const u16 *p, const u16 *q, s32 *r, s32 *s, f32 angle)
{
    struct Transform {
        f32 rot[9];
        f32 pos[3];
    };
    struct Transform mtxA;
    struct Transform mtxB;
    f32 a[3];
    f32 b[3];
    f32 x;
    f32 sn;
    f32 sn_arm;

    copyBytes((u8 *)mtxA.pos, (u8 *)p + 8, 12);
    copyBytes((u8 *)mtxB.pos, (u8 *)q + 8, 12);

    {
        f32 vz, vy, vx, t;
        t = (1.0f < (((f32)p[2] - lbl_80561B7C) / 65535.0f)) ? 1.0f : (((f32)p[2] - lbl_80561B7C) / 65535.0f);
        t = (t > 0.0f) ? t : 0.0f;
        vz = -6.2831855f + t * lbl_80561B88;

        t = (1.0f < (((f32)p[1] - lbl_80561B7C) / 65535.0f)) ? 1.0f : (((f32)p[1] - lbl_80561B7C) / 65535.0f);
        t = (t > 0.0f) ? t : 0.0f;
        vy = -6.2831855f + t * lbl_80561B88;

        t = (1.0f < (((f32)p[0] - lbl_80561B7C) / 65535.0f)) ? 1.0f : (((f32)p[0] - lbl_80561B7C) / 65535.0f);
        t = (t > 0.0f) ? t : 0.0f;
        vx = -6.2831855f + t * lbl_80561B88;

        a[0] = vx;
        a[1] = vy;
        a[2] = vz;
    }

    {
        f32 vz, vy, vx, t;
        t = (1.0f < (((f32)q[2] - lbl_80561B7C) / 65535.0f)) ? 1.0f : (((f32)q[2] - lbl_80561B7C) / 65535.0f);
        t = (t > 0.0f) ? t : 0.0f;
        vz = -6.2831855f + t * lbl_80561B88;

        t = (1.0f < (((f32)q[1] - lbl_80561B7C) / 65535.0f)) ? 1.0f : (((f32)q[1] - lbl_80561B7C) / 65535.0f);
        t = (t > 0.0f) ? t : 0.0f;
        vy = -6.2831855f + t * lbl_80561B88;

        t = (1.0f < (((f32)q[0] - lbl_80561B7C) / 65535.0f)) ? 1.0f : (((f32)q[0] - lbl_80561B7C) / 65535.0f);
        t = (t > 0.0f) ? t : 0.0f;
        vx = -6.2831855f + t * lbl_80561B88;

        b[0] = vx;
        b[1] = vy;
        b[2] = vz;
    }

    {
        f32 x_arm;
        f32 mag = PSVECMag(a);
        if (mag > 0.0001f) {
            f32 k = 1.0f / mag;
            f32 y, z, c, t;
            x_arm = k * a[0];
            y = k * a[1];
            z = k * a[2];
            sn_arm = (f32)sin(mag);
            c = (f32)cos(mag);
            t = 1.0f - c;
            mtxA.rot[0] = c + t * (x_arm * x_arm);
            mtxA.rot[4] = c + t * (y * y);
            mtxA.rot[8] = c + t * (z * z);
            mtxA.rot[1] = (t * x_arm) * y + sn_arm * z;
            mtxA.rot[3] = (t * x_arm) * y - sn_arm * z;
            mtxA.rot[2] = (t * x_arm) * z - sn_arm * y;
            mtxA.rot[6] = (t * x_arm) * z + sn_arm * y;
            mtxA.rot[5] = (t * y) * z + sn_arm * x_arm;
            mtxA.rot[7] = (t * y) * z - sn_arm * x_arm;
        } else {
            mtxA.rot[0] = 1.0f;
            mtxA.rot[1] = 0.0f;
            mtxA.rot[2] = 0.0f;
            mtxA.rot[3] = 0.0f;
            mtxA.rot[4] = 1.0f;
            mtxA.rot[5] = 0.0f;
            mtxA.rot[6] = 0.0f;
            mtxA.rot[7] = 0.0f;
            mtxA.rot[8] = 1.0f;
        }
    }

    {
        f32 mag = PSVECMag(b);
        if (mag > 0.0001f) {
            f32 k = 1.0f / mag;
            f32 y, z, c, t;
            x = k * b[0];
            y = k * b[1];
            z = k * b[2];
            sn = (f32)sin(mag);
            c = (f32)cos(mag);
            t = 1.0f - c;
            mtxB.rot[0] = c + t * (x * x);
            mtxB.rot[1] = (t * x) * y + sn * z;
            mtxB.rot[3] = (t * x) * y - sn * z;
            mtxB.rot[2] = (t * x) * z - sn * y;
            mtxB.rot[4] = c + t * (y * y);
            mtxB.rot[5] = (t * y) * z + sn * x;
            mtxB.rot[6] = (t * x) * z + sn * y;
            mtxB.rot[7] = (t * y) * z - sn * x;
            mtxB.rot[8] = c + t * (z * z);
        } else {
            mtxB.rot[0] = 1.0f;
            mtxB.rot[1] = 0.0f;
            mtxB.rot[2] = 0.0f;
            mtxB.rot[3] = 0.0f;
            mtxB.rot[4] = 1.0f;
            mtxB.rot[5] = 0.0f;
            mtxB.rot[6] = 0.0f;
            mtxB.rot[7] = 0.0f;
            mtxB.rot[8] = 1.0f;
        }
    }

    fn_8017AE94((u8 *)o + 0x3c, mtxA.rot, mtxB.rot, angle);
    updateNodeTransform(o);
    *s = 20;
    *r = 20;
}
#pragma pop
/* Tail-calls updateNodeTransform with the same object. */
/* Recompute a node's world transform: tail-calls updateNodeTransform with the same object; the transform builders call it after rewriting the node's local matrix, before relinking the node into the render list. */ void refreshNodeWorldTransform(void *object) {
    updateNodeTransform(object);
}

/* Empty stub (no operation). */
/* Unreferenced empty stub (single blr) between the container-child append helper and copyBytes. */ void noopStub(void) {

}

#pragma cplusplus on
/* Recomputes this scene node's world transform and then updates every child node.
 * Node layout used here:
 *   +0x14   child node pointers, +0x28 how many there are
 *   +0x30   local position
 *   +0x3C   12-float local matrix: rotation in [0..8], translation in [9..11]
 *   +0x70   world matrix (the local rotation), +0x94 world position
 *   +0xA0   the world matrix and position saved from the previous update
 * The world position is the local position transformed by the local matrix plus that
 * matrix's translation; the two vtable queries at +0x40/+0x44 gate the child walk. */
extern "C" void updateNodeTransform(void *arg0) {
    struct B12 { s32 w[12]; };
    struct B9 { s32 w[9]; };
    struct Dummy {
        virtual void m0() = 0; virtual void m1() = 0; virtual void m2() = 0;
        virtual void m3() = 0; virtual void m4() = 0; virtual void m5() = 0;
        virtual void m6() = 0; virtual void m7() = 0; virtual void m8() = 0;
        virtual void m9() = 0; virtual void m10() = 0; virtual void m11() = 0;
        virtual void m12() = 0; virtual void m13() = 0; virtual s32 m14() = 0;
        virtual s32 m15() = 0;
    };
    struct Child {
        virtual void m0() = 0; virtual void m1() = 0;
    };
    u8 *self = (u8 *)arg0;
    f32 *matrix = (f32 *)(self + 0x3C);
    f32 *worldPos = (f32 *)(self + 0x94);
    const f32 *localPos = (const f32 *)(self + 0x30);
    void *childSlot;
    s32 childIndex;

    /* keep the world transform of the previous update at +0xA0 */
    *(struct B12 *)(self + 0xA0) = *(struct B12 *)(self + 0x70);
    if ((const f32 *)worldPos == localPos) {
        f32 x, y, z;
        f32 m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = matrix[3]; m11 = matrix[4]; m12 = matrix[5]; m00 = matrix[0]; m01 = matrix[1]; m02 = matrix[2]; m20 = matrix[6]; m21 = matrix[7]; m22 = matrix[8];
        x = *(f32 *)(self + 0x30); y = *(f32 *)(self + 0x34); z = *(f32 *)(self + 0x38);
        *(f32 *)(self + 0x94) = z * m20 + (x * m00 + y * m10);
        *(f32 *)(self + 0x98) = z * m21 + (x * m01 + y * m11);
        *(f32 *)(self + 0x9C) = z * m22 + (x * m02 + y * m12);
    } else {
        f32 x, y, z;
        f32 m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = matrix[3]; m11 = matrix[4]; m12 = matrix[5]; m00 = matrix[0]; m01 = matrix[1]; m02 = matrix[2]; m20 = matrix[6]; m21 = matrix[7]; m22 = matrix[8];
        x = *(f32 *)(self + 0x30); y = *(f32 *)(self + 0x34); z = *(f32 *)(self + 0x38);
        *(f32 *)(self + 0x94) = z * m20 + (x * m00 + y * m10);
        *(f32 *)(self + 0x98) = z * m21 + (x * m01 + y * m11);
        *(f32 *)(self + 0x9C) = z * m22 + (x * m02 + y * m12);
    }
    /* add the matrix's translation, then publish the rotation as the world matrix */
    *(f32 *)(self + 0x94) += matrix[9];
    *(f32 *)(self + 0x98) += matrix[10];
    *(f32 *)(self + 0x9C) += matrix[11];
    *(struct B9 *)(self + 0x70) = *(struct B9 *)(self + 0x3C);

    if (((struct Dummy *)arg0)->m15() && ((struct Dummy *)arg0)->m14()) {
        childIndex = 0;
        childSlot = self;
        goto check;
    loop:
        ((struct Child *)*(void **)((u8 *)childSlot + 0x14))->m1();
        childSlot = (u8 *)childSlot + 4;
        childIndex++;
    check:
        if (childIndex < *(s32 *)(self + 0x28)) goto loop;
    }
}
#pragma cplusplus reset
/* Empty stub (no operation). */
/* Unreferenced empty stub (single blr) between the virtual-update helper and the matrix-to-quat converter; sibling of noopStub8017A004. */ void noopStub8017A800(void) {

}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
s32 fn_8017A804(void *arg0, void *arg1) {
    f32 v[3], q[4];
    f32 *qp;
    f32 (*m)[3] = (f32 (*)[3])((u8 *)arg0 + 0x3C);
    f32 trace, t, scale, angle, si, x, y, z;
    s32 k, i, j;
    *(f32 *)((u8 *)arg1+8)=*(f32 *)((u8 *)arg0+0x60);
    *(f32 *)((u8 *)arg1+12)=*(f32 *)((u8 *)arg0+0x64);
    *(f32 *)((u8 *)arg1+16)=*(f32 *)((u8 *)arg0+0x68);
    trace=m[2][2]+(m[0][0]+m[1][1]);
    if(trace>0.0f){
        t=(f32)((double (*)(float))mslSqrt)(1.0f+trace);
        scale=0.5f/t;
        q[3]=0.5f*t;
        q[0]=scale*(m[1][2]-m[2][1]);
        q[1]=scale*(m[2][0]-m[0][2]);
        q[2]=scale*(m[0][1]-m[1][0]);
    }else{
        qp = q;
        i=0;
        if(*(volatile f32 *)&m[1][1]>*(volatile f32 *)&m[0][0])i=1;
        if(*(volatile f32 *)&m[2][2]>*(volatile f32 *)&m[i][i])i=2;
        k=((j=(i+1)%3)+1)%3;
        t=(f32)((double (*)(float))mslSqrt)(1.0f+(m[i][i]-(m[j][j]+m[k][k])));
        scale=0.5f/t;
        qp[i]=0.5f*t;
        qp[3]=scale*(m[j][k]-m[k][j]);
        qp[j]=scale*(m[i][j]+m[j][i]);
        qp[k]=scale*(m[i][k]+m[k][i]);
    }
    angle=(f32)acosThunk(q[3]);
    si=(f32)sin(angle);
    if((f32)__fabs(si)>s_floatEpsilon[0]){
        scale=(2.0f*angle)/si;
        v[0]=q[0]*scale; v[1]=q[1]*scale; v[2]=q[2]*scale;
    }else{v[0]=0.0f;v[1]=0.0f;v[2]=0.0f;}
    x=(1.0f<((v[0]-(-6.2831854820251465f))/12.566370964050293f))?1.0f:((v[0]-(-6.2831854820251465f))/12.566370964050293f);
    x=x>0.0f?x:0.0f;
    ((s16*)arg1)[0]=(s16)(0.5f+(lbl_80561B7C+x*lbl_80561B80));
    y=(1.0f<((v[1]-(-6.2831854820251465f))/12.566370964050293f))?1.0f:((v[1]-(-6.2831854820251465f))/12.566370964050293f);
    y=y>0.0f?y:0.0f;
    ((s16*)arg1)[1]=(s16)(0.5f+(lbl_80561B7C+y*lbl_80561B80));
    z=(1.0f<((v[2]-(-6.2831854820251465f))/12.566370964050293f))?1.0f:((v[2]-(-6.2831854820251465f))/12.566370964050293f);
    z=z>0.0f?z:0.0f;
    ((s16*)arg1)[2]=(s16)(0.5f+(lbl_80561B7C+z*lbl_80561B80));
    return 20;
}
#pragma pop

/* A moving body's pose, whose frame transformPointToWorld transforms points into: the
 * body's world frame as three axes (the columns of the 3x3 at 0x3C) and its
 * world position at 0x60 -- the layout the RigidBody note in
 * src/auto/text_8017B0B0_.c describes. */
typedef struct Vec { f32 x, y, z; } Vec;
typedef struct BodyPose {
    char pad_00[0x3C];
    Vec axes[3];    /* 0x3C the body's world frame, one axis per column */
    Vec position;   /* 0x60 the body's world position */
} BodyPose;

/* Carry a point given in a body's own frame out into the world:
 * dst = axes[0]*src->x + axes[1]*src->y + axes[2]*src->z + position, the 3x3 of
 * the body's world frame at 0x3C (one axis per column) times the point, plus the
 * body's world position at 0x60, which m[9..11] point at (see BodyPose above).
 * The point is read into temporaries first when dst and src are the same Vec, so
 * the transform can be applied in place. */
/* Carry a point from a body's own frame out into the world: rotate by the 3x3 of the body frame at 0x3C, then translate by the world position at 0x60; safe to apply in place. */ void transformPointToWorld(void *body, Vec *dst, const Vec *src) {
    float *m = (float *)((BodyPose *)body)->axes;
    if ((const Vec *)dst == src) {
        float x, y, z;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = m[3]; m11 = m[4]; m12 = m[5]; m00 = m[0]; m01 = m[1]; m02 = m[2]; m20 = m[6]; m21 = m[7]; m22 = m[8];
        x = src->x; y = src->y; z = src->z;
        dst->x = z * m20 + (x * m00 + y * m10);
        dst->y = z * m21 + (x * m01 + y * m11);
        dst->z = z * m22 + (x * m02 + y * m12);
    } else {
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = m[3]; m00 = m[0]; m20 = m[6];
        dst->x = src->z * m20 + (src->x * m00 + src->y * m10);
        m11 = m[4]; m01 = m[1]; m21 = m[7];
        dst->y = src->z * m21 + (src->x * m01 + src->y * m11);
        m12 = m[5]; m02 = m[2]; m22 = m[8];
        dst->z = src->z * m22 + (src->x * m02 + src->y * m12);
    }
    dst->x += m[9];
    dst->y += m[10];
    dst->z += m[11];
}


void fn_80128668(void*);
long __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_8017B038(long self, long shouldDelete) {
    /* Deleting destructor: destroy base and optionally free storage. */
    if (self != 0) {
        fn_80179EE8((void *)self, 0);
        if (shouldDelete > 0) {
            fn_80128668((void *)self);
        }
    }
    return self;
}

/* Empty stub. */
/* Unreferenced empty stub (single blr) that follows the MemorySoundArchive deleting destructor. */ void noopStub8017B090(void) {

}

/* Virtual query on the MemorySoundArchive vtable: always returns the fixed value 0x14. */ int getSoundArchiveQueryTwenty(void) {
    /* Virtual query on the MemorySoundArchive vtable: returns the fixed value 0x14. */
    return 0x14;
}

/* Virtual SoundArchive query: reports false by writing 0 to the caller's output flag. */
/* Virtual query on the static sound archive vtable: always reports false by writing 0 to the caller's output flag. */ void soundArchiveReportsFalse(void* self, signed char* outFlag) {
    *outFlag = 0;
}
extern int lbl_80331C28[64];
#define SoundArchiveBaseCtor initStreamObject
#define MemorySoundArchiveVtable lbl_80331C28
#pragma scheduling off
/* Construct a MemorySoundArchive: run the base initializer, then install this class's vtable. */
/* MemorySoundArchive constructor: run the stream-object base init, then install the class vtable. */ void** MemorySoundArchiveCtor(void** archive) {
    SoundArchiveBaseCtor(archive);
    *archive = &MemorySoundArchiveVtable;
    return archive;
}

typedef struct { int a, b; } Pair8;
extern void *operatorNew(int, void *);
extern void appendMeasuredChild(void *, void *);
extern void Abend_Log(const char *, ...);
extern f32 mslSqrt(void *, int, int, f32, f32, f32, f32, f32, f32, f32);
extern f32 lbl_80561BA0, lbl_80561BA4;
extern const char str_box_volume[], str_collision_not_supported[], sBaseShapeVtable[], sBoxShapeVtable[];
#pragma dont_inline appendMeasuredChild
void setupBoxCollisionVolume(void *volume, void *descriptor) {
    /* Initialize a collision-volume object from a descriptor: run the state
     * block init, copy the transform/state fields, recompute the node's world
     * transform, then for descriptor type 0 allocate a 0x38-byte "box-volume"
     * shape centered at the descriptor's translation (radius inflated by the
     * half-diagonal) and append it as a measured child.  Other types are not
     * supported and only get logged. */
#pragma scheduling on
#pragma dont_inline on
#pragma optimization_level 3
    unsigned char *srcBytes = (unsigned char *)descriptor;
    unsigned char *dstBytes = (unsigned char *)volume;
    void *shape;
    int box = 0x424F5820;
    int zero = 0;
    float x, y, z;

    ((void (*)(void *))initBodyStateBlock)(volume);

    *(Pair8 *)(dstBytes + 0x3C) = *(Pair8 *)(srcBytes + 8);
    *(Pair8 *)(dstBytes + 0x44) = *(Pair8 *)(srcBytes + 0x10);
    *(Pair8 *)(dstBytes + 0x4C) = *(Pair8 *)(srcBytes + 0x18);
    *(Pair8 *)(dstBytes + 0x54) = *(Pair8 *)(srcBytes + 0x20);
    *(int *)(dstBytes + 0x5C) = *(int *)(srcBytes + 0x28);
    *(Pair8 *)(dstBytes + 0x60) = *(Pair8 *)(srcBytes + 0x2C);
    *(int *)(dstBytes + 0x68) = *(int *)(srcBytes + 0x34);

    updateNodeTransform(volume);
    switch (*(int *)(srcBytes + 0x38)) {
    case 0:
        shape = operatorNew(0x38, (void *)str_box_volume);
        if (shape != 0) {
            z = *(float *)(srcBytes + 0x44);
            y = *(float *)(srcBytes + 0x40);
            x = *(float *)(srcBytes + 0x3C);
            *(void **)shape = (void *)sBaseShapeVtable;
            *(void **)((unsigned char *)shape + 0xC) = dstBytes + 0x3C;
            *(int *)((unsigned char *)shape + 4) = zero;
            *(int *)((unsigned char *)shape + 8) = zero;
            *(int *)((unsigned char *)shape + 0x18) = box;
            *(float *)((unsigned char *)shape + 0x10) = 50000.0f;
            *(float *)((unsigned char *)shape + 0x14) = 0.2f;
            *(int *)((unsigned char *)shape + 0x20) = 100;
            *(int *)((unsigned char *)shape + 0x1C) = zero;
            *(void **)shape = (void *)sBoxShapeVtable;
            *(float *)((unsigned char *)shape + 0x24) = x;
            *(float *)((unsigned char *)shape + 0x28) = y;
            *(float *)((unsigned char *)shape + 0x2C) = z;
            *(int *)((unsigned char *)shape + 0x34) = zero;
            *(float *)((unsigned char *)shape + 0x30) = 0.2f +
                (float)((double (*)(float))mslSqrt)(x * x + y * y + z * z);
        }
        appendMeasuredChild(volume, shape);
        break;
    default:
        Abend_Log(str_collision_not_supported);
        break;
    }
}

extern void PSVECCrossProduct(float *, float *, float *);
extern void PSVECNormalize(float *, float *);
#pragma optimization_level 4
#pragma opt_pointer_aliasing on
void fn_8017AE94(void *arg0, float *arg1, float *arg2, float farg0)
{
  float *base = (float *) arg0;
  float *out = base;
  float *a = arg1;
  float *b = arg2;
  struct Temps
  {
    float sp8[3];
    float sp14[3];
    float sp20[3];
  } temp;
  float t8;
  register int i;
  float t0;
  float t2;
  float t3;
  float t4_1;
  float t4_2;
  float t5;
  float t6;
  float t7;
  float t9;
  float t10;
  float t11;
  for (i = 0; i < 2; i++)
  {
    t0 = b[0];
    t7 = a[0];
    t2 = b[1];
    t3 = t0 - t7;
    t10 = a[1];
    t0 = b[2];
    t4_1 = t2 - t10;
    t8 = a[2];
    t5 = farg0 * t3;
    t2 = b[3];
    t9 = farg0 * t4_1;
    t3 = t0 - t8;
    t6 = a[3];
    t11 = t7 + t5;
    t0 = b[4];
    t5 = t2 - t6;
    t7 = farg0 * t3;
    t4_2 = a[4];
    t3 = t0 - t4_2;
    t0 = b[5];
    t2 = a[5];
    t5 = farg0 * t5;
    out[0] = t11;
    t9 = t10 + t9;
    a += 6;
    t0 = t0 - t2;
    t3 = farg0 * t3;
    b += 6;
    t0 = farg0 * t0;
    out[1] = t9;
    t7 = t8 + t7;
    t5 = t5 + t6;
    t3 = t4_2 + t3;
    out[2] = t7;
    t0 = t2 + t0;
    out[3] = t5;
    out[4] = t3;
    out[5] = t0;
    out += 6;
  }

  PSVECNormalize(base, base);
  PSVECNormalize(base + 3, base + 3);
  PSVECNormalize(base + 6, base + 6);
  {
    float x;
    float y;
    float z;
    if (t5)
    {
      z = base[2];
      y = base[1];
      x = base[0];
      temp.sp8[0] = x;
      temp.sp8[1] = y;
      temp.sp8[2] = z;
      z = base[8];
      y = base[7];
      x = base[6];
      temp.sp20[0] = x;
      temp.sp20[1] = y;
      temp.sp20[2] = z;
    }
    else
    {
      z = base[2];
      y = base[1];
      x = base[0];
      temp.sp8[0] = x;
      temp.sp8[1] = y;
      temp.sp8[2] = z;
      z = base[8];
      y = base[7];
      x = base[6];
      temp.sp20[0] = x;
      temp.sp20[1] = y;
      temp.sp20[2] = z;
    }
  }
  PSVECCrossProduct(temp.sp20, temp.sp8, temp.sp14);
  PSVECNormalize(temp.sp8, temp.sp8);
  PSVECNormalize(temp.sp14, temp.sp14);
  PSVECCrossProduct(temp.sp8, temp.sp14, temp.sp20);
  base[0] = temp.sp8[0];
  base[1] = temp.sp8[1];
  base[2] = temp.sp8[2];
  base[3] = temp.sp14[0];
  base[4] = temp.sp14[1];
  base[5] = temp.sp14[2];
  base[6] = temp.sp20[0];
  base[7] = temp.sp20[1];
  base[8] = temp.sp20[2];
}
#pragma unroll reset
#pragma optimize_for_size reset
