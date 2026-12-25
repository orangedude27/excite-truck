#include "math.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void PSVECCrossProduct(void *, void *, void *);
typedef struct { float x, y, z; } FV3;
static inline void fv3_sub(const FV3 *a, const FV3 *b, FV3 *out) {
    float x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    out->x = x; out->y = y; out->z = z;
}
static inline void noopPtVal(FV3 a, FV3 b) {}
static inline void noopPtPtr(const FV3 *a, const FV3 *b) {}
extern float PSVECDotProduct(void *, void *);
extern void PSVECNormalize(void *, void *);
extern void mat33Mul(void *, void *, void *);
extern float lbl_805628B8, lbl_805628BC, lbl_805628CC;
extern void addOffsetVector(void *, void *);
extern void updateNodeTransform(int, int, int, int, int, int);
extern void noopStub(float, float);

/* No-op element constructor for the 256 16-byte elements of the vehicle work
 * buffer (vehicleWorkBuf), run over the table by fn_8002F53C from
 * initVehicleWorkPool; leaves each element untouched. */
void vehicleWorkElemCtor(void *element) {
}

#pragma scheduling invalid_target
/* Allocate a 0x278-byte panel tagged "panel", run the shared base constructor
   (constructPhob), install the panel vtable, clear the fields at +0x1EC and +0x1F0,
   append the panel to the global sPanelList, and attach a "ppsys" sub-object
   (createParticleSim) at +0x214.  Returns NULL if the allocation fails. */
void *createPanel(void)
{
  extern void *operatorNew(int, void *);
  extern void constructPhob(void);
  extern int createParticleSim(int, int, int, void *, int);
  extern int sPanelTag;
  extern char sPanelVtable[];
  extern char sPanelList[];
  extern int sPanelCount;
  void *panel = operatorNew(0x278, &sPanelTag);
  if (panel != 0)
  {
    unsigned int index;
    constructPhob();
    *((char **) panel) = sPanelVtable;
    *((int *) (((char *) panel) + 0x1EC)) = 0;
    *((int *) (((char *) panel) + 0x1F0)) = -1;
    index = sPanelCount;
    *((void **) (sPanelList + (index * 4))) = panel;
    sPanelCount = ++index;
    *((int *) (((char *) panel) + 0x214)) = createParticleSim(4, 6, 2, sPanelList, index);
  }
  return panel;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
int fn_801BF2A4(int arg0, int arg1, float *arg2, float *arg3, float *arg4, int arg5, int *arg6)
{
  extern void noopVec3ElementInit(void *);
  extern void mat3x4Copy(void *, int);
  extern void vec3Copy(float *, float *);
  extern void noopMatrixElementInit(void *);
  extern int field3CAddr(int);
  char *new_var;
  extern void setIdentityTransform(void *, int, int);
  extern int getTriggerParamField118(int);
  extern int getTriggerParamField70(int);
  extern void fn_801C1CBC(int, int, void *, int, void *, int, void *);
  extern void invalidateIndex(void);
  extern void fn_801C256C(int, int, int, int);
  extern void GXInitLightAttnA_80144B44(void *, float, float, float);
  extern float getGameClockSeconds(void);
  extern int getField59C(void *);
  extern int getField5A4(void *);
  extern void setPanelPosition(void *, float *);
  extern void scaleVec3(float *, float *, float);
  extern long getPanelChildByIndex(void *, long);
  extern long getObjectTypeTag(void *);
  extern void setSpherePosition(void *, float *);
  extern void translateTransformByPoint(float *, const float *);
  extern void setPanelLocalMatrix(void *, const void *);
  extern void GXInitLightAttnA_801BFEBC(void *, float, float, float);
  extern long field6CAddr(long);
  extern void noopQuadCornerElementInit(void *);
  extern void transformPoint(float *, float *, const float *);
  extern void addVec3(float *, float *, float *);
  extern void buildOrthonormalBasis(char *, float *, FV3 *);
  extern void composeTransformInv(float *, const float *, const float *, int);
  extern int field124Addr(int);
  extern float lbl_805628C0;
  extern float lbl_805628C4;
  extern float lbl_805628C8;
  extern float lbl_805628B8;
  extern char s_floatEpsilon[];
  extern long long lbl_802F98D0[];
  extern char sPanelList[];
  extern int sPanelCount;
  struct 
  {
    float sp8[3];
    float sp14[3];
    float sp20[3];
    float sp2C[3];
    int sp38[6];
    float sp50[12];
    float sp80[3];
    float sp8C[3];
    float sp98[3];
    float spA4[3];
    float spB0[12];
    float spE0[20];
    int sp130[24];
  } frame;
  register void *found;
  long cb;
  if (((float) fabs(arg3[0] - arg4[0])) <= (*((float *) s_floatEpsilon)))
  {
    if (((float) fabs(arg3[1] - arg4[1])) <= (*((float *) s_floatEpsilon)))
    {
      if (((float) fabs(arg3[2] - arg4[2])) <= (*((float *) s_floatEpsilon)))
      {
        return 0;
      }
    }
  }
  found = 0;
  {
    struct SearchCtx { void **ptr; int cnt; } sc;
    int i;
    sc.ptr = (void **) sPanelList;
    sc.cnt = sPanelCount;
    for (i = 0; i < sc.cnt; i++)
    {
      void *obj = *sc.ptr;
      if ((*((int *) (((char *) obj) + 0x1EC))) == 0)
      {
        found = ((void **) sPanelList)[i];
        break;
      }
      sc.ptr++;
    }

  }
  if (found == 0)
  {
    float f0val;
    float f1val = *((float *) (((char *) ((void **) sPanelList)[0]) + 0x218));
    found = ((void **) sPanelList)[0];
    {
      struct SearchCtx { void **ptr; int cnt; } sc;
      int j;
      sc.ptr = (void **) sPanelList;
      sc.cnt = sPanelCount;
      for (j = 0; j < sc.cnt; j++)
      {
        register void *obj = *sc.ptr;
        f0val = *((float *) (((char *) obj) + 0x218));
        if (f0val <= f1val)
        {
          f1val = f0val;
          found = obj;
        }
        sc.ptr++;
      }

    }
  }
  if (found)
  {
    *((float *) (((char *) found) + 0x218)) = getGameClockSeconds();
    *((int *) (((char *) found) + 0x1EC)) = arg0;
    *((int *) (((char *) found) + 0x1F0)) = getField59C((void *) arg0);
    *((int *) (((char *) found) + 0x1F4)) = arg1;
    *((int *) (((char *) found) + 0x1F8)) = getField5A4((void *) ((long) (*((int *) (((char *) found) + 0x1EC)))));
    setPanelPosition(found, arg2);
    noopVec3ElementInit(frame.sp8);
    scaleVec3(frame.sp8, arg2, lbl_805628C0);
    cb = getPanelChildByIndex(found, 0);
    if (cb != 0)
    {
      if (((unsigned) (((int) getObjectTypeTag((void *) cb)) - 0x53500000)) == 0x4852U)
      {
        setSpherePosition((void *) cb, frame.sp8);
      }
    }
    mat3x4Copy(frame.sp50, getTriggerParamField70(arg0));
    translateTransformByPoint(frame.sp50, frame.sp8);
    setPanelLocalMatrix(found, frame.sp50);
    GXInitLightAttnA_801BFEBC(((char *) found) + 0x118, lbl_805628B8, lbl_805628B8, lbl_805628B8);
    GXInitLightAttnA_801BFEBC(((char *) found) + 0x124, lbl_805628B8, lbl_805628B8, lbl_805628B8);
    field6CAddr((long) found);
    invalidateIndex();
    ((void (*)(void *)) noopQuadCornerElementInit)(frame.spE0);
    ((void (*)(void *)) noopQuadCornerElementInit)(&frame.spE0[5]);
    ((void (*)(void *)) noopQuadCornerElementInit)(&frame.spE0[10]);
    ((void (*)(void *)) noopQuadCornerElementInit)(&frame.spE0[15]);
    {
      struct Big
      {
        long long v[12];
      } *dst = (struct Big *) frame.sp130;
      struct Big *src = (struct Big *) lbl_802F98D0;
      *dst = *src;
    }
    noopVec3ElementInit(frame.sp14);
    noopVec3ElementInit(frame.sp20);
    addVec3(frame.sp14, arg3, arg2);
    addVec3(frame.sp20, arg4, arg2);
    *((int *) (((char *) found) + 0x21C)) = 0;
    *((int *) (((char *) found) + 0x220)) = 0;
    *((int *) (((char *) found) + 0x224)) = 1;
    *((int *) (((char *) found) + 0x22C)) = 2;
    new_var = (char *) found;
    setIdentityTransform(new_var + 0x230, 1, 0);
    {
      unsigned c;
      int b;
      unsigned int a;
      float cond2;
      float cond1;
      a = 1;
      b = 4;
      cond2 = frame.sp20[1] - frame.sp14[1];
      cond1 = frame.sp20[0] - frame.sp14[0];
      c = 2;
      if (cond2 > cond1)
      {
        b = 1;
        c = 2;
        a = 4;
      }
      {
        float f31v = lbl_805628C8;
        float f30v = lbl_805628C4;
        int idx = 0;
        float *p = frame.spE0;
        do
        {
          float var_f3;
          float var_f2;
          float var_f1;
          if (idx & c)
          {
            var_f3 = frame.sp14[2];
          }
          else
          {
            var_f3 = frame.sp20[2];
          }
          if (idx & b)
          {
            var_f2 = frame.sp14[1];
          }
          else
          {
            var_f2 = frame.sp20[1];
          }
          if (idx & a)
          {
            var_f1 = frame.sp14[0];
          }
          else
          {
            var_f1 = frame.sp20[0];
          }
          GXInitLightAttnA_80144B44(frame.sp2C, var_f1, var_f2, var_f3);
          transformPoint(p, frame.sp2C, frame.sp50);
          p[3] = f30v;
          idx++;
          p[4] = f31v;
          p += 5;
        }
        while (4 > idx);
      }
    }
    noopVec3ElementInit(frame.sp80);
    noopVec3ElementInit(frame.sp8C);
    noopVec3ElementInit(frame.sp98);
    noopVec3ElementInit(frame.spA4);
    {
      float *srcp = frame.spE0;
      float *dstp = frame.sp80;
      int idx = 0;
      do
      {
        vec3Copy(dstp, srcp);
        idx++;
        srcp += 5;
        dstp += 3;
      }
      while (idx < 4);
    }
    noopMatrixElementInit(frame.spB0);
    buildOrthonormalBasis(found, frame.spB0, (FV3 *) frame.sp80);
    ((void (*)(float *, float *, float *)) composeTransformInv)((float *) (((char *) found) + 0x230), frame.sp50, frame.spB0);
    {
      int idx = 0;
      int *dstp = frame.sp38;
      int *srcp = arg6;
      while (idx < arg5)
      {
        dstp[0] = *srcp;
        dstp[1] = field3CAddr(arg0);
        srcp++;
        idx += 1;
        dstp[2] = 0;
        dstp += 3;
      }

    }
    fn_801C1CBC(*((int *) (((char *) found) + 0x214)), 4, frame.spE0, 6, frame.sp130, arg5, frame.sp38);
    {
      int r26v = field124Addr(arg0);
      int r25v = field3CAddr(arg0);
      fn_801C256C(*((int *) (((char *) found) + 0x214)), getTriggerParamField118(arg0), r25v + 0x24, r26v);
    }
    return 1;
  }
  return 0;
}
#pragma pop
/* Field-offset helper: address of the field at +0x124 of the given object. */ int field124Addr(int object) {
    /* Field-offset helper: return a pointer to the field at +0x124 of the given object. */
    return object + 0x124;
}

/* Dot product of two 3-vectors handed over as six scalars: (ax,ay,az) . (bx,by,bz),
 * summed as (az*bz) + ((ax*bx) + (ay*by)). */
extern float dotProduct3(float, float, float, float, float, float);
#pragma push
#pragma processor 750
/* out = a^-1 composed with b, for two 4x3 column-major rigid transforms: the 3x3
 * rotation in elements 0..8 (stored as its three basis vectors x, y and z) and the
 * translation in 9..11.  The rotation of the result is a^T * b - each element is the
 * dot product of one of a's basis vectors with one of b's - and its translation is
 * a^T * (b.t - a.t), so the result is b seen from a's frame.  a's rotation is copied
 * and transposed in place first, which turns a's columns (the basis vectors) into the
 * rows the nine dot products walk; when the caller passes out == b the products are
 * collected in temporaries before being stored, so writing out cannot disturb the
 * reads of b. */
/* Compute out = a^-1 composed with b for two 4x3 rigid transforms, giving b expressed in a's frame (transpose a's rotation, dot it with b's, then transform the translation difference). */ void composeTransformInv(float *out, const float *b, const float *a, int unused) {
    /* a's rotation, transposed; the raw bits member keeps the copy a plain 9-float block. */
    union { unsigned int bits[9]; float values[9]; } rotT;
    register float *t = rotT.values;
    float e1, e2, e5;                     /* off-diagonal elements being swapped */
    float m22;                            /* result element (row 2, column 2) */
    float m00, m01, m02, m10, m11, m12, m20, m21; /* the other result elements */
    float dx, dy, dz;                     /* b.t - a.t */
    float az, ay, ax, bx, by, bz, cx, cy, cz; /* a's rotation, by basis vector */
    ((FV3 *)rotT.values)[0] = ((const FV3 *)a)[0];
    ((FV3 *)rotT.values)[1] = ((const FV3 *)a)[1];
    ((FV3 *)rotT.values)[2] = ((const FV3 *)a)[2];
    e1 = t[1];
    e2 = t[2];
    e5 = t[5];
    t[1] = t[3];
    t[3] = e1;
    t[2] = t[6];
    t[6] = e2;
    t[5] = t[7];
    t[7] = e5;
    if (out == b || out == rotT.values) {
        m00 = dotProduct3(t[0], b[0], t[3], b[1], t[6], b[2]);
        m01 = dotProduct3(t[0], b[3], t[3], b[4], t[6], b[5]);
        m02 = dotProduct3(t[0], b[6], t[3], b[7], t[6], b[8]);
        m10 = dotProduct3(t[1], b[0], t[4], b[1], t[7], b[2]);
        m11 = dotProduct3(t[1], b[3], t[4], b[4], t[7], b[5]);
        m12 = dotProduct3(t[1], b[6], t[4], b[7], t[7], b[8]);
        m20 = dotProduct3(t[2], b[0], t[5], b[1], t[8], b[2]);
        m21 = dotProduct3(t[2], b[3], t[5], b[4], t[8], b[5]);
        m22 = dotProduct3(t[2], b[6], t[5], b[7], t[8], b[8]);
        out[0] = m00;
        out[3] = m01;
        out[6] = m02;
        out[1] = m10;
        out[4] = m11;
        out[7] = m12;
        out[2] = m20;
        out[5] = m21;
        out[8] = m22;
    } else {
        out[0] = dotProduct3(t[0], b[0], t[3], b[1], t[6], b[2]);
        out[3] = dotProduct3(t[0], b[3], t[3], b[4], t[6], b[5]);
        out[6] = dotProduct3(t[0], b[6], t[3], b[7], t[6], b[8]);
        out[1] = dotProduct3(t[1], b[0], t[4], b[1], t[7], b[2]);
        out[4] = dotProduct3(t[1], b[3], t[4], b[4], t[7], b[5]);
        out[7] = dotProduct3(t[1], b[6], t[4], b[7], t[7], b[8]);
        out[2] = dotProduct3(t[2], b[0], t[5], b[1], t[8], b[2]);
        out[5] = dotProduct3(t[2], b[3], t[5], b[4], t[8], b[5]);
        out[8] = dotProduct3(t[2], b[6], t[5], b[7], t[8], b[8]);
    }
    dx = b[9] - a[9];
    out[9] = dx;
    dy = b[10] - a[10];
    out[10] = dy;
    dz = b[11] - a[11];
    ax = a[0]; bx = a[3]; cx = a[6];
    ay = a[1]; by = a[4]; cy = a[7];
    az = a[2]; bz = a[5]; cz = a[8];
    az = dz * az + (dx * ax + dy * ay);
    bz = dz * bz + (dx * bx + dy * by);
    cz = dz * cz + (dx * cx + dy * cy);
    out[9] = az; out[10] = bz; out[11] = cz;
}
#pragma pop
void transformPoint(float *, float *, const float *);
/* Build a 3x4 basis matrix from four indexed points in `points` (indices held in `base` at 0x21C/0x220/0x224/0x228): orthonormalize the two edge vectors when their cross product is non-degenerate, else use identity axes, then store the translation and rotation through transformPoint/mat33Mul. */
void buildOrthonormalBasis(char *base, float *out, FV3 *points) {
    float normal[3], axis1[3], axis0[3];
    float basis[12];
    FV3 *ptA, *ptB;
    float z, y, x;

    ptA = &points[*(int *)(base + 0x21C)];
    x = ptA->x; y = ptA->y; z = ptA->z;
    basis[9] = x; basis[10] = y; basis[11] = z;
    ptA = &points[*(int *)(base + 0x220)];
    ptB = &points[*(int *)(base + 0x224)];
    x = ptB->x - ptA->x; y = ptB->y - ptA->y; z = ptB->z - ptA->z;
    basis[0] = x; basis[1] = y; basis[2] = z;
    ptA = &points[*(int *)(base + 0x228)];
    ptB = &points[*(int *)(base + 0x22C)];
    x = ptB->x - ptA->x; y = ptB->y - ptA->y; z = ptB->z - ptA->z;
    basis[3] = x; basis[4] = y; basis[5] = z;
    PSVECCrossProduct(&basis[0], &basis[3], &basis[6]);
    if (PSVECDotProduct(&basis[6], &basis[6]) > lbl_805628CC) {
        float a0, a1, a2, b0, b1, b2;
        a2 = basis[2]; a1 = basis[1]; a0 = basis[0]; b2 = basis[8]; b1 = basis[7]; b0 = basis[6];
        axis0[0] = a0; axis0[1] = a1; axis0[2] = a2;
        normal[0] = b0; normal[1] = b1; normal[2] = b2;
        PSVECCrossProduct(normal, axis0, axis1);
        PSVECNormalize(axis0, axis0);
        PSVECNormalize(axis1, axis1);
        PSVECCrossProduct(axis0, axis1, normal);
        basis[0] = axis0[0]; basis[1] = axis0[1]; basis[2] = axis0[2];
        basis[3] = axis1[0]; basis[4] = axis1[1]; basis[5] = axis1[2];
        basis[6] = normal[0]; basis[7] = normal[1]; basis[8] = normal[2];
    } else {
        float zero = lbl_805628B8, one = lbl_805628BC;
        basis[1] = zero;
        basis[0] = one;
        basis[2] = zero;
        basis[3] = zero;
        basis[4] = one;
        basis[5] = zero;
        basis[6] = zero;
        basis[7] = zero;
        basis[8] = one;
    }
    transformPoint(out + 9, (float *)(base + 0x254), basis);
    mat33Mul(out, base + 0x230, basis);
}

#pragma dont_inline off
#pragma opt_propagation reset

#pragma scheduling invalid_target
/* Transform a 3D point by a 3x4 matrix (3x3 rotation/scale in elements 0-8, translation in 9-11) into out; handles out == in. */
/* Transform a 3D point by a 3x4 matrix (3x3 rotation/scale in elements 0-8, translation in 9-11) into out; handles out == in. */ void transformPoint(float *out, float *in, const float *mtx) {
    if (out == in) {
        float x, y, z;
        float m0, m3, m6, m1, m4, m7, m2, m5, m8;
        m3 = mtx[3];
        m4 = mtx[4];
        m5 = mtx[5];
        m0 = mtx[0];
        m1 = mtx[1];
        m2 = mtx[2];
        m6 = mtx[6];
        m7 = mtx[7];
        m8 = mtx[8];
        x = in[0];
        y = in[1];
        z = in[2];
        out[0] = z * m6 + (x * m0 + y * m3);
        out[1] = z * m7 + (x * m1 + y * m4);
        out[2] = z * m8 + (x * m2 + y * m5);
    } else {
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        float y;
        m10 = mtx[3];
        m00 = mtx[0];
        m20 = mtx[6];
        m11 = mtx[4];
        m01 = mtx[1];
        m21 = mtx[7];
        m12 = mtx[5];
        m02 = mtx[2];
        m22 = mtx[8];
        out[0] = in[2] * m20 + (in[0] * m00 + in[1] * m10);
        y = in[1];
        out[1] = in[2] * m21 + (in[0] * m01 + y * m11);
        y = in[1];
        out[2] = in[2] * m22 + (in[0] * m02 + y * m12);
    }
    {
        float tx = out[0] + mtx[9];
        float ty = out[1] + mtx[10];
        float tz = out[2] + mtx[11];
        out[0] = tx;
        out[1] = ty;
        out[2] = tz;
    }
}
#pragma scheduling reset
/* Add two 3D vectors component-wise and store the result in out. */
void addVec3(float *out, float *srcA, float *srcB) {
    float x = srcA[0] + srcB[0];
    float y = srcA[1] + srcB[1];
    float z = srcA[2] + srcB[2];
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* No-op initialiser for the four 5-float (0x14-byte) quad-corner entries of
 * fn_801BF2A4's frame scratch block, run once per corner before the corners are
 * transformed into the panel's local space; leaves each entry untouched. */
void noopQuadCornerElementInit(void *corner) {
}

/* Return the address of the embedded field at offset 0x6C of base. */
/* Field-offset helper: return a pointer to the field at +0x6C of the given object. */ long field6CAddr(long obj) { return obj + 0x6C; }

/* GXInitLightAttnA: store the three cosine-attenuation coefficients (aa, ab, ac) at the head of a GX light object. */
void GXInitLightAttnA_801BFEBC(void *lightObj, float aa, float ab, float ac) {
    ((float *)lightObj)[0] = aa;
    ((float *)lightObj)[1] = ab;
    ((float *)lightObj)[2] = ac;
}

#pragma push
#pragma processor 750
/* Copies a 3x4 matrix (rotation in [0..8], translation in [9..11]) into the panel's
   local matrix at +0x3C, then recomputes its world transform. */
void setPanelLocalMatrix(void *panel, const void *matrix) {
    struct Mat3x4 { float m[12]; };
    *(struct Mat3x4 *)((char *)panel + 0x3C) = *(const struct Mat3x4 *)matrix;
    ((void (*)(void *))updateNodeTransform)(panel);
}
#pragma pop
static inline void inline_transform_vec(float *out, const float *in, const float *m) {
    if (out == in) {
        float y0 = m[3] * in[1];
        float y1 = m[4] * in[1];
        float y2 = m[5] * in[1];

        float x0 = m[0] * in[0];
        float x1 = m[1] * in[0];
        float x2 = m[2] * in[0];

        float z0 = m[6] * in[2];
        float z1 = m[7] * in[2];
        float z2 = m[8] * in[2];

        out[0] = z0 + (x0 + y0);
        out[1] = z1 + (x1 + y1);
        out[2] = z2 + (x2 + y2);
    } else {
        {
            float m3 = m[3];
            float y0 = in[1] * m3;
            float m0 = m[0];
            float x0 = in[0] * m0;
            float m6 = m[6];
            float z0 = in[2] * m6;
            out[0] = (x0 + y0) + z0;
        }
        {
            float m4 = m[4];
            float y1 = in[1] * m4;
            float m1 = m[1];
            float x1 = in[0] * m1;
            float m7 = m[7];
            float z1 = in[2] * m7;
            out[1] = (x1 + y1) + z1;
        }
        {
            float m5 = m[5];
            float y2 = in[1] * m5;
            float m2 = m[2];
            float x2 = in[0] * m2;
            float m8 = m[8];
            float z2 = in[2] * m8;
            out[2] = (x2 + y2) + z2;
        }
    }
}

#pragma scheduling invalid_target
/* Add a point to a 3x4 transform: rotate `point` by the matrix's 3x3 orientation
 * (rows [0..2], [3..5], [6..8], read as out[i] = x*m[i] + y*m[3+i] + z*m[6+i])
 * and add the result into its translation column [9..11].  The in-place case
 * (point pointing at the caller's own scratch, which is what `rotated` is here)
 * reads the vector first so the partial results don't overwrite it. */
void translateTransformByPoint(float *transform, const float *point) {
    float rotated[3];
    if (rotated == point) {
        float x, y, z;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = transform[3]; m11 = transform[4]; m12 = transform[5];
        m00 = transform[0]; m01 = transform[1]; m02 = transform[2];
        m20 = transform[6]; m21 = transform[7]; m22 = transform[8];
        x = point[0]; y = point[1]; z = point[2];
        rotated[0] = z * m20 + (x * m00 + y * m10);
        rotated[1] = z * m21 + (x * m01 + y * m11);
        rotated[2] = z * m22 + (x * m02 + y * m12);
    } else {
        float m00, m01, m02, m10, m11, m12, m20, m21, m22;
        m10 = transform[3]; m00 = transform[0]; m20 = transform[6];
        rotated[0] = point[2] * m20 + (point[0] * m00 + point[1] * m10);
        m11 = transform[4]; m01 = transform[1]; m21 = transform[7];
        rotated[1] = point[2] * m21 + (point[0] * m01 + point[1] * m11);
        m12 = transform[5]; m02 = transform[2]; m22 = transform[8];
        rotated[2] = point[2] * m22 + (point[0] * m02 + point[1] * m12);
    }
    transform[9] += rotated[0];
    transform[10] += rotated[1];
    transform[11] += rotated[2];
}
extern void addOffsetVector(void *, void *);
/* Copy a 3D position into the object's +0x28 field, then add the source object's
   offset vector (source+0x30) to it via addOffsetVector when a source pointer exists at +4. */
/* Copy a 3D position into the sphere's +0x28 field, then add the related source object's offset vector (source+0x30) when present. */ void setSpherePosition(void *sphere, float *position) {
    struct Sphere { char pad[0x28]; float posX, posY, posZ; };
    struct Sphere *sphereObj = (struct Sphere *)sphere;
    void *offsetSource = *(void **)((char *)sphere + 4);
    float z, y, x;
    x = position[0];
    y = position[1];
    z = position[2];
    sphereObj->posX = x;
    sphereObj->posY = y;
    sphereObj->posZ = z;
    if (offsetSource == 0) return;
    addOffsetVector(offsetSource, &sphereObj->posX);
}

/* Returns the 4-byte type tag (four-character code) at offset +0x18 of `obj`, which callers compare against tags such as 'SPHR'. */
/* Reads the object's four-character type tag at offset 0x18 (e.g. 'SPHR' for spheres). */ long getObjectTypeTag(void *obj) { return *(long *)((char *)obj + 0x18); }

long getPanelChildByIndex(void *panel, long index) {
    // Bounds-checked lookup of an entry in the pointer array embedded at +0x14 of obj (its length is at +0x24);
    // returns 0 when index is out of range.
    if (index >= 0 && index < *(long *)((char *)panel + 0x24))
        return *(long *)((char *)panel + index * 4 + 0x14);
    return 0;
}

/* Scale a 3-component vector component-wise: out = src * scale. */
/* Scale a 3-component vector component-wise: out = src * scale. */ void scaleVec3(float *out, float *src, float scale) {
    float z, y, x;
    x = src[0];
    y = src[1];
    z = src[2];
    x *= scale;
    y *= scale;
    z *= scale;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

extern void updateNodeTransform(int, int, int, int, int, int);
extern void noopStub(float, float);
/* Copy the 3-component position into the panel's +0x30/+0x34/+0x38 position fields, then call the empty placeholder hook noopStub. */ void setPanelPosition(void *panel, float *position) {
    /* Copy a 3-component position into the object at +0x30/+0x34/+0x38 and notify noopStub. */
    float x = position[0];
    float y = position[1];
    float z = position[2];
    *(float *)((char *)panel + 0x30) = x;
    *(float *)((char *)panel + 0x34) = y;
    *(float *)((char *)panel + 0x38) = z;
    noopStub(y, x);
}

/* Sibling of getField59C: the 32-bit field at +0x5A4 of the same block.  The panel
 * placement routine caches both (getField59C at +0x1F0, this value at +0x1F8). */
int getField5A4(void *object) { return *(int *)((char *)object + 0x5A4); }

// Return the 32-bit field stored at offset 0x59C of the given object.
/* Read the 32-bit field stored at offset +0x59C of the given object. */ int getField59C(void *object) { return *(int *)((char *)object + 0x59C); }

/* Returns the shared game clock (seconds since start), used to timestamp
   scene-state records such as the one stamped at +0x218 by the caller. */
/* Returns the current game time in seconds (sCurrentGameTime). */ float getGameClockSeconds(void) {
    extern float sCurrentGameTime; /* current game time */
    return sCurrentGameTime;
}

extern void destroyTexPatternAnimation(void *, int);
extern void fn_80179EE8(void *, int);
extern void fn_80128668(void *);
extern int sPanelCount;
extern char sPanelVtable[];
/* Destructor-like cleanup: installs vtable, decrements ref count, tears down subobject at +0x214, runs base dtor, optionally frees. */
/* Panel destructor: reinstalls the panel vtable, removes the panel from the global panel list, destroys the texture-pattern animation at +0x214, runs the base object destructor, and frees the panel when deleteFlag > 0. */ void *destroyPanel(void *self, int deleteFlag) {
    int panelCount;
    if (self != 0) {
        *(void **)self = sPanelVtable;
        panelCount = sPanelCount;
        sPanelCount = panelCount - 1;
        destroyTexPatternAnimation(*(void **)((char *)self + 0x214), panelCount);
        if (self != 0) fn_80179EE8(self, 0);
        if (deleteFlag > 0) fn_80128668(self);
    }
    return self;
}

/* Initializes an object (arg0) with setup params from arg1, sets default transform/volume fields, creates a "panelvol" subobject, attaches it, and clears a flag at 0x1E8. */
/* Constructor: base-constructs self from config, sets default transform/volume floats, allocates a "panelvol" node, initializes it as a RAGD-tagged volume via fn_801A25F8, appends it to self's child list and clears the flag at +0x1E8. */ void initPanelVolume(void *obj, int *param) {
    struct Setup {
        int value;
        int size;
        float first;
        float second;
        float third;
        float fourth;
    };
    struct Frame {
        float stack0;
        float stack1;
        float stack2;
        float stack3;
        float stack4;
        float stack5;
        float stack6;
        float stack7;
        float stack8;
        float stack9;
        volatile struct Setup setup;
    };
    extern void *memset(void *, int, unsigned int);
    extern void initPhobBody(void *, void *);
    extern void *operatorNew(int, void *);
    extern void *fn_801A25F8(void *, void *, int, void *, float);
    extern void appendMeasuredChild(void *, void *);
    extern float lbl_805628B8, lbl_805628D0, lbl_805628D4, lbl_805628D8;
    extern float lbl_805628DC, lbl_805628E0, lbl_805628E4;
    extern char lbl_80336AE4[];
    struct Frame frame;
    void *result;
    memset((void *)&frame.setup, 0, 0x18);
    {
        float next, first;
        int value;
        /* lbl_805628D0 = 45.45, lbl_805628D4 = 4.22799 */
        first = *(volatile float *)&lbl_805628D0;
        frame.setup.size = 0x18;
        next = *(volatile float *)&lbl_805628D4;
        value = *(volatile int *)param;
        frame.setup.value = value;
        frame.setup.first = first;
        frame.setup.second = next;
        frame.setup.third = next;
        frame.setup.fourth = next;
    }
    initPhobBody(obj, (void *)&frame.setup);
    {
        float f3 = lbl_805628B8;
        float f2 = lbl_805628D8;
        float f1 = lbl_805628DC;
        float f0 = lbl_805628E0;
        *(float *)((char *)obj + 0x1FC) = f3;
        *(float *)((char *)obj + 0x200) = f3;
        *(float *)((char *)obj + 0x204) = f2;
        *(float *)((char *)obj + 0x208) = f3;
        *(float *)((char *)obj + 0x20C) = f1;
        *(float *)((char *)obj + 0x210) = f0;
        frame.stack6 = f3;
        frame.stack1 = f3;
        frame.stack5 = f3;
        result = ((void *(*)(int, const char *, float, float, float))operatorNew)(
            0x34, lbl_80336AE4, f1, f2, f3);
    }
    if (result != 0) {
        float value = lbl_805628E4;
        int field = *(int *)((char *)obj + 0x214);
        result = fn_801A25F8(result, (char *)obj + 0x3C, field, obj, value);
    }
    appendMeasuredChild(obj, result);
    *(unsigned char *)((char *)obj + 0x1E8) = 0;
}

static inline void helper_801C02F4(void *self, int flag) {
    if (flag) {
        *(int *)((char *)self + 0x1F0) = 0;
    } else {
        *(int *)((char *)self + 0x1F0) = -1;
    }
}

#pragma push
#pragma scheduling reset
#pragma opt_peephole reset
#pragma opt_propagation reset
/* Initialize a scene node (phob) to its defaults: reset the object, give it an identity local matrix translated to (0, -500, 0), clear its animation ids, refresh its world transform, and zero its extra float fields. */ void initSceneNodeDefaults(void *node) {
    struct Mat43 {
        float m[4][3];
    };
    extern void resetObjectFully(void *);
    struct Mat43 mat;
    float f = -1000.0f;

    *(int *)((char *)node + 0x1EC) = 0;
    *(float *)((char *)node + 0x218) = f;
    if (*(int *)((char *)node + 0x1EC) != 0) {
        *(int *)((char *)node + 0x1F0) = 0;
    } else {
        *(int *)((char *)node + 0x1F0) = -1;
    }
    resetObjectFully(node);

    mat.m[0][0] = 1.0f;
    mat.m[0][1] = 0.0f;
    mat.m[0][2] = 0.0f;
    mat.m[1][0] = 0.0f;
    mat.m[1][1] = 1.0f;
    mat.m[1][2] = 0.0f;
    mat.m[2][0] = 0.0f;
    mat.m[2][1] = 0.0f;
    mat.m[2][2] = 1.0f;
    mat.m[3][0] = 0.0f;
    mat.m[3][2] = 0.0f;
    mat.m[3][1] = -500.0f;

    *(int *)((char *)node + 0x1F4) = -1;
    *(int *)((char *)node + 0x1F8) = 0;
    *(struct Mat43 *)((char *)node + 0x3C) = mat;
    ((void (*)(void *))updateNodeTransform)(node);

    {
        float f0, f1, f2;
        f2 = 0.0f;
        f1 = -1000.0f;
        f0 = 1.0f;
        *(float *)((char *)node + 0x118) = f2;
        *(float *)((char *)node + 0x11C) = f2;
        *(float *)((char *)node + 0x120) = f2;
        *(float *)((char *)node + 0x124) = f2;
        *(float *)((char *)node + 0x128) = f2;
        *(float *)((char *)node + 0x12C) = f2;
        *(float *)((char *)node + 0x260) = f2;
        *(float *)((char *)node + 0x264) = f1;
        *(float *)((char *)node + 0x268) = f2;
        *(float *)((char *)node + 0x26C) = f2;
        *(float *)((char *)node + 0x270) = f0;
        *(float *)((char *)node + 0x274) = f2;
    }
}
#pragma pop
/* Nonzero if this scene light is in use: +0x1EC holds its owner id (0 when free). */ int isSceneLightInUse(void *sceneLight) {
    // Nonzero if this scene light is in use: +0x1EC holds its owner id (0 when free).
    return *(int *)((char *)sceneLight + 0x1EC) != 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
int fn_801C0454(void *arg0) {
    extern void vec3Copy(float *, float *);
    extern void noopMatrixElementInit(void *);
    extern void fn_8017C7C8(void *, void *, void *);
    extern int queryGroundFromPoint(void *, float *, float *, void *, int);
    extern void fn_801C2694(int, void *, int *, float *, float *, void *, void *);
    extern float squareFloat(float);
    extern void concatTransform34(void *, void *, void *, int);
    extern void setIdentityMat3(void *);
    extern void orthonormalizeBasisInPlace(void *);
    extern float vectorSquaredLength(FV3 *v);
    extern void crossProduct(void *, void *, void *);
    extern void vec3_sub(float *, float *, float *);
    extern float lbl_805628C8;
    extern float lbl_805628F0;
    extern float lbl_805628F4;
    extern float lbl_805628F8;
    extern float lbl_805628FC;
    struct Pt { float x, y, z; };
    struct {
        float sp8;
        int spC;
        struct Pt tmpPts[16];
        float spD0[3];
        float spDC[3];
        float spE8[3];
        float spF4[3];
        float sp100[12];
        float sp130[12];
        struct Pt pts[14];
    } frame;
    int i;
    int n;
    float f31;
    if (*(int *)((char *)arg0 + 0x1EC) != 0) {
        if (*(int *)((char *)arg0 + 0x214) != 0) {
            fn_8017C7C8(arg0, frame.spF4, frame.spE8);
            frame.spC = 8;
            *(int *)&frame.spDC[0] = *(int *)((char *)arg0 + 0x60);
            *(int *)&frame.spDC[1] = *(int *)((char *)arg0 + 0x64);
            *(int *)&frame.spDC[2] = *(int *)((char *)arg0 + 0x68);
            if (queryGroundFromPoint((char *)arg0 + 0x6C, frame.spDC, frame.spD0, &frame.sp8, *(int *)((char *)arg0 + 0x60)) != 0) {
                frame.spDC[0] = frame.spDC[0] + (frame.spD0[0] * lbl_805628C8);
                frame.spDC[1] = frame.spDC[1] + (frame.spD0[1] * lbl_805628C8);
                frame.spDC[2] = frame.spDC[2] + (frame.spD0[2] * lbl_805628C8);
                frame.spD0[0] = frame.spD0[0] * lbl_805628F0;
                frame.spD0[1] = frame.spD0[1] * lbl_805628F0;
                frame.spD0[2] = frame.spD0[2] * lbl_805628F0;
                frame.spD0[0] = frame.spD0[0] + (*(float *)((char *)arg0 + 0x26C) * lbl_805628F4);
                frame.spD0[1] = frame.spD0[1] + (*(float *)((char *)arg0 + 0x270) * lbl_805628F4);
                frame.spD0[2] = frame.spD0[2] + (*(float *)((char *)arg0 + 0x274) * lbl_805628F4);
                PSVECNormalize(frame.spD0, frame.spD0);
                *(float *)((char *)arg0 + 0x260) = frame.spDC[0];
                *(float *)((char *)arg0 + 0x264) = frame.spDC[1];
                *(float *)((char *)arg0 + 0x268) = frame.spDC[2];
                *(float *)((char *)arg0 + 0x26C) = frame.spD0[0];
                *(float *)((char *)arg0 + 0x270) = frame.spD0[1];
                *(float *)((char *)arg0 + 0x274) = frame.spD0[2];
                fn_801C2694(*(int *)((char *)arg0 + 0x214), frame.pts, &frame.spC, frame.spDC, frame.spD0, frame.spF4, frame.spE8);
                n = frame.spC;
                for (i = 0; i < n; i++) {
                    frame.tmpPts[i] = frame.pts[i];
                    frame.tmpPts[i].y += lbl_805628F8;
                }
                noopMatrixElementInit(&frame.sp100[0]);
                vec3Copy(&frame.sp100[9], &frame.pts[*(int *)((char *)arg0 + 0x21C)].x);
                vec3_sub(&frame.sp100[0], &frame.pts[*(int *)((char *)arg0 + 0x224)].x, &frame.pts[*(int *)((char *)arg0 + 0x220)].x);
                vec3_sub(&frame.sp100[3], &frame.pts[*(int *)((char *)arg0 + 0x22C)].x, &frame.pts[*(int *)((char *)arg0 + 0x228)].x);
                crossProduct(&frame.sp100[6], &frame.sp100[0], &frame.sp100[3]);
                f31 = squareFloat(lbl_805628FC);
                if (((float (*)(void *))vectorSquaredLength)(&frame.sp100[6]) > f31) {
                    orthonormalizeBasisInPlace(&frame.sp100[0]);
                } else {
                    setIdentityMat3(&frame.sp100[0]);
                }
                ((void (*)(void *, void *, void *))concatTransform34)(frame.sp130, (char *)arg0 + 0x230, &frame.sp100[0]);
                {
                    struct Pt *dst = (struct Pt *)((char *)arg0 + 0x3C);
                    struct Pt *src = (struct Pt *)frame.sp130;
                    dst[0] = src[0];
                    dst[1] = src[1];
                    dst[2] = src[2];
                    dst[3] = src[3];
                }
                ((void (*)(void *))updateNodeTransform)(arg0);
            }
        }
    }
    return 0;
}
#pragma pop

#pragma push
#pragma processor 750
/* Concatenate two 3x4 transforms: out = matrix * input, with alias-safe paths for shared translation or output/operands. */ void concatTransform34(void *outMtx, void *inMtx, void *multMtx, int unused) {
    /* Concatenate two 3x4 transforms: out = matrix * input.
     *
     * Every matrix here is twelve floats: the 3x3 part in column-major order
     * (the element of row r, column c at c * 3 + r, so m<col><row> below) and
     * the translation column at [9..11].  The 3x3 part is the plain product
     * row(matrix) . col(input), each element through dotProduct3() (the
     * three-term dot product ax*bx + ay*by + az*bz), and the translation is
     * matrix applied to input's translation plus matrix's own translation.
     *
     * Both halves keep an alias-safe path: when the translation is read from
     * where it is about to be written (out + 9 == input + 9) its three floats
     * are latched first, and when the output is the input or the multiplier all
     * nine products are taken before any of them is stored. */
    float *out = (float *)outMtx;
    float *input = (float *)inMtx;
    float *matrix = (float *)multMtx;
    float r0c0, r0c1, r0c2, r1c0;
    float r1c1, r1c2, r2c0, r2c1;
    float r2c2;
    if (out + 9 == input + 9) {
        /* Same translation column: latch input's translation before writing. */
        float tx, ty, tz;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = matrix[3]; m11 = matrix[4]; m12 = matrix[5];
        m00 = matrix[0]; m01 = matrix[1]; m02 = matrix[2];
        m20 = matrix[6]; m21 = matrix[7]; m22 = matrix[8];
        tx = input[9]; ty = input[10]; tz = input[11];
        out[9] = tz * m20 + (tx * m00 + ty * m10);
        out[10] = tz * m21 + (tx * m01 + ty * m11);
        out[11] = tz * m22 + (tx * m02 + ty * m12);
    } else {
        float m00, m01, m02, m10, m11, m12, m20, m21, m22;
        m10 = matrix[3]; m00 = matrix[0]; m20 = matrix[6];
        out[9] = input[11] * m20 + (input[9] * m00 + input[10] * m10);
        m11 = matrix[4]; m01 = matrix[1]; m21 = matrix[7];
        out[10] = input[11] * m21 + (input[9] * m01 + input[10] * m11);
        m12 = matrix[5]; m02 = matrix[2]; m22 = matrix[8];
        out[11] = input[11] * m22 + (input[9] * m02 + input[10] * m12);
    }
    out[9] += matrix[9];
    out[10] += matrix[10];
    out[11] += matrix[11];
    if (out == input || out == matrix) {
        /* Output aliases one of the operands: take every product first. */
        r0c0 = dotProduct3(matrix[0], input[0], matrix[3], input[1], matrix[6], input[2]);
        r0c1 = dotProduct3(matrix[0], input[3], matrix[3], input[4], matrix[6], input[5]);
        r0c2 = dotProduct3(matrix[0], input[6], matrix[3], input[7], matrix[6], input[8]);
        r1c0 = dotProduct3(matrix[1], input[0], matrix[4], input[1], matrix[7], input[2]);
        r1c1 = dotProduct3(matrix[1], input[3], matrix[4], input[4], matrix[7], input[5]);
        r1c2 = dotProduct3(matrix[1], input[6], matrix[4], input[7], matrix[7], input[8]);
        r2c0 = dotProduct3(matrix[2], input[0], matrix[5], input[1], matrix[8], input[2]);
        r2c1 = dotProduct3(matrix[2], input[3], matrix[5], input[4], matrix[8], input[5]);
        r2c2 = dotProduct3(matrix[2], input[6], matrix[5], input[7], matrix[8], input[8]);
        out[0] = r0c0;
        out[3] = r0c1;
        out[6] = r0c2;
        out[1] = r1c0;
        out[4] = r1c1;
        out[7] = r1c2;
        out[2] = r2c0;
        out[5] = r2c1;
        out[8] = r2c2;
    } else {
        out[0] = dotProduct3(matrix[0], input[0], matrix[3], input[1], matrix[6], input[2]);
        out[3] = dotProduct3(matrix[0], input[3], matrix[3], input[4], matrix[6], input[5]);
        out[6] = dotProduct3(matrix[0], input[6], matrix[3], input[7], matrix[6], input[8]);
        out[1] = dotProduct3(matrix[1], input[0], matrix[4], input[1], matrix[7], input[2]);
        out[4] = dotProduct3(matrix[1], input[3], matrix[4], input[4], matrix[7], input[5]);
        out[7] = dotProduct3(matrix[1], input[6], matrix[4], input[7], matrix[7], input[8]);
        out[2] = dotProduct3(matrix[2], input[0], matrix[5], input[1], matrix[8], input[2]);
        out[5] = dotProduct3(matrix[2], input[3], matrix[5], input[4], matrix[8], input[5]);
        out[8] = dotProduct3(matrix[2], input[6], matrix[5], input[7], matrix[8], input[8]);
    }
}
/* Initialize the 3x3 matrix at out to the identity (1.0 on the diagonal, 0.0 elsewhere). */
/* Initialize the 3x3 matrix at out to the identity (1.0 on the diagonal, 0.0 elsewhere). */ void setIdentityMat3(void *out)
{
    float *m = (float *)out;
    float zeroF = lbl_805628B8;
    float oneF = lbl_805628BC;
    m[1] = zeroF;
    m[0] = oneF;
    m[2] = zeroF;
    m[3] = zeroF;
    m[4] = oneF;
    m[5] = zeroF;
    m[6] = zeroF;
    m[7] = zeroF;
    m[8] = oneF;
}

#pragma pop
/* Reverse-ordered scalar loads keep the vector copies and final register restore matching. */
/* Orthonormalize a 3x3 basis in place: normalize row 0, cross with row 2 and normalize the cross, then rebuild row 2 as row0 x normal. */ void orthonormalizeBasisInPlace(void *basis) {
    /* Orthonormalize a 3x3 basis (3 row vectors in a float[9]) using cross products and normalization. */
    extern void PSVECNormalize(void *, void *);
    float vec2[3];
    float cross[3];
    float vec0[3];
    float *rows = (float *)basis;
    float x, y, z, a, b, c;
    z = rows[2];
    y = rows[1];
    x = rows[0];
    vec0[0] = x;
    vec0[1] = y;
    vec0[2] = z;
    c = rows[8];
    b = rows[7];
    a = rows[6];
    vec2[0] = a;
    vec2[1] = b;
    vec2[2] = c;
    PSVECCrossProduct(vec2, vec0, cross);
    PSVECNormalize(vec0, vec0);
    PSVECNormalize(cross, cross);
    PSVECCrossProduct(vec0, cross, vec2);
    rows[0] = vec0[0];
    rows[1] = vec0[1];
    rows[2] = vec0[2];
    rows[3] = cross[0];
    rows[4] = cross[1];
    rows[5] = cross[2];
    rows[6] = vec2[0];
    rows[7] = vec2[1];
    rows[8] = vec2[2];
}
#pragma scheduling on
extern float PSVECDotProduct(void *, void *);
extern void PSVECCrossProduct(void *, void *, void *);
extern float lbl_805628B8;
extern float lbl_805628BC;
/* Squared length of a 3D vector: its dot product with itself. Callers test a cross
   product with it to tell a usable basis from a degenerate (near-parallel) one. */
/* Squared length of a 3D vector: dot(v, v); callers use it to reject degenerate bases. */ float vectorSquaredLength(FV3 *v) { return PSVECDotProduct(v, v); }

/* Compute the cross product of vectors `a` and `b` into `out`. */
/* Compute the cross product of vectors `a` and `b` into `out`. */ void crossProduct(void *out, void *a, void *b) {
    PSVECCrossProduct(a, b, out);
}

/* Subtract two 3D vectors component-wise: out = lhs - rhs. */ void vec3_sub(float *out, float *lhs, float *rhs) {
    /* Subtract two 3D vectors component-wise: out = lhs - rhs. */
    fv3_sub((const FV3 *)lhs, (const FV3 *)rhs, (FV3 *)out);
}

#pragma push
#pragma scheduling invalid_target
#pragma opt_propagation off
void fn_801C0E94(void *arg0, int arg1)
{
  extern float lbl_805628BC;
  extern float animLerpFraction;
  extern char s_floatEpsilon[];
  unsigned char *src = (unsigned char *) arg0;
  float base = lbl_805628BC;
  float top = animLerpFraction;
  unsigned char *dst = ((unsigned char *) arg1) + (*((unsigned int *) (src + 8)));
  float delta = top - base;
  if (((float) fabs(delta)) <= (*((float *) s_floatEpsilon)))
  {
    struct Mtx33
    {
      float m[9];
    };
    struct Vec3
    {
      float v[3];
    };
    *((struct Mtx33 *) dst) = *((struct Mtx33 *) (src + 0x70));
    *((struct Vec3 *) (dst + 0x24)) = *((struct Vec3 *) (src + 0x94));
  }
  else
  {
    struct Blend6
    {
      float v[6];
    } tmp[2];
    float *a = (float *) (src + 0x70);
    float *b = (float *) (src + 0xA0);
    int i;
    for (i = 0; i < 2; i++)
    {
      float a0 = a[0];
      float a1 = a[1];
      float b0 = b[0];
      float a2 = a[2];
      float a3 = a[3];
      float b1 = b[1];
      float a4 = a[4];
      float a5 = a[5];
      float b2 = b[2];
      float b3 = b[3];
      float b4 = b[4];
      float b5 = b[5];
      float temp;
      temp = b0 + (animLerpFraction * (a0 - b0));
      tmp[i].v[0] = temp;
      tmp[i].v[1] = b1 + (animLerpFraction * (a1 - b1));
      tmp[i].v[2] = b2 + (animLerpFraction * (a2 - b2));
      tmp[i].v[4] = b4 + (animLerpFraction * (a4 - b4));
      tmp[i].v[3] = b3 + (animLerpFraction * (a3 - b3));
      tmp[i].v[5] = b5 + (animLerpFraction * (a5 - b5));
      a += 6;
      b += 6;
    }

    *((unsigned int *) (dst + 0x00)) = *((unsigned int *) (&tmp[0].v[0]));
    *((unsigned int *) (dst + 0x04)) = *((unsigned int *) (&tmp[0].v[1]));
    *((unsigned int *) (dst + 0x08)) = *((unsigned int *) (&tmp[0].v[2]));
    *((unsigned int *) (dst + 0x0C)) = *((unsigned int *) (&tmp[0].v[3]));
    *((unsigned int *) (dst + 0x10)) = *((unsigned int *) (&tmp[0].v[4]));
    *((unsigned int *) (dst + 0x14)) = *((unsigned int *) (&tmp[0].v[5]));
    *((unsigned int *) (dst + 0x18)) = *((unsigned int *) (&tmp[1].v[0]));
    *((unsigned int *) (dst + 0x1C)) = *((unsigned int *) (&tmp[1].v[1]));
    *((unsigned int *) (dst + 0x20)) = *((unsigned int *) (&tmp[1].v[2]));
    *((unsigned int *) (dst + 0x24)) = *((unsigned int *) (&tmp[1].v[3]));
    *((unsigned int *) (dst + 0x28)) = *((unsigned int *) (&tmp[1].v[4]));
    *((unsigned int *) (dst + 0x2C)) = *((unsigned int *) (&tmp[1].v[5]));
  }
  *((short *) (dst + 0x30)) = *((short *) (src + 0x6C));
  dst = ((unsigned char *) arg1) + (*((unsigned int *) (src + 8)));
  *((unsigned int *) (dst + 0x34)) = *((unsigned int *) (src + 0x1F0));
  *((unsigned int *) (dst + 0x38)) = *((unsigned int *) (src + 0x1F4));
  *((unsigned int *) (dst + 0x3C)) = *((unsigned int *) (src + 0x1F8));
}
#pragma pop
