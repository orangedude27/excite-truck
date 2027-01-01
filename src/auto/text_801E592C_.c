#include <types.h>
#include <revolution/MTX/mtxtypes.h> /* Vec */

extern void *mrModelGetInstanceGroupList(void);
extern float dotProduct3(float, float, float, float, float, float);
extern void transformPoint(void *, void *, void *);
extern void mat33Mul(void *, void *, void *);
extern void queueMtxThunk(s32, void *, s32);
struct Rec14 { s32 v[14]; };
struct Rec8 { s32 v[8][14]; };
typedef union { struct Rec14 r; s32 w[14]; } U14;
struct SrcHdr { s32 unk[2]; s32 count; s32 unk2; struct Rec14 data[1]; };
typedef struct { s32 v[12]; } Words12;
typedef struct { s32 pad; s32 v[9]; } Words9;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma scheduling invalid_target
/* Return the first 'MRBN'-tagged group of the model instance passed implicitly in r3, or NULL if none. */ s32 *findMRBNGroup(void) {
    s32 i;
    s32 count;
    void *groupList;
    s32 *group;

    /* Find the first table entry whose tag dword is 'MRBN' (0x4D52424E). */
    groupList = mrModelGetInstanceGroupList();
    count = *(s32 *)((s8 *)groupList + 0x10);
    for (i = 0; i < count; i++) {
        group = ((s32 ***)groupList)[5][i];
        if ((u32)(group[0] + 0xB2AE0000U) == 0x424EU) {
            return group;
        }
    }
    return NULL;
}
#pragma scheduling on
/* No-op placeholder. */
/* No-op stub; freeAnimPlayer/destroyDriverObject pass the MRBN resource entry but nothing is released. */ void noopReleaseMrbnResource(void) {
}

/* Return the record count stored in an MRBN table header (SrcHdr.count at +0x08). */
s32 getMRBNRecordCount(void *mrbnHeader) {
    return ((struct SrcHdr *)mrbnHeader)->count;
}

#pragma scheduling on
void fn_801E5998(const void *src, const void *dst, s32 *outCount) {
    s32 count = ((s32 *)src)[2];
    s32 i;
    for (i = 0; i < count; i++) {
        struct Rec14 *d = (struct Rec14 *)dst;
        const struct SrcHdr *s = (const struct SrcHdr *)src;
        d[i] = s->data[i];
    }
    *outCount = count;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
s32 fn_801E5E24(volatile long arg0, void *arg1, s32 arg2, void *arg3)
{
  register float ONE = 1.0f;
  register float ZERO = 0.0f;
  register float NEG = -1.0f;
  float m[9];
  float a[9];
  float c[9];
  float b[3];
  float qy;
  float qx;
  float qz;
  float qw;
  float xx2;
  float zz2;
  float wx2;
  float wy2;
  float wz2;
  float xy2;
  float xz2;
  float yz2;
  float yy2;
  float t[3];
  float s[3];
  float v[3];
  float bufA[384];
  float bufB[384];
  float tmpM[12];
  float tmpV[12];
  float tmpR[12];
  
  s32 idx;
  s32 *pBase = (s32 *) arg0;
  s32 count = arg2;
  float *curRec = (float *) (arg0 + 0x10);
  float *pOut = (float *) arg3;
  float *curQ = (float *) arg1;
  float *curDst = bufB;
  if (count > 0)
  {
    for (arg2 = 0; arg2 < count; arg2++)
    {
      float temp;
      qx = curQ[4];
      temp = qx * (qx + qx);
      qy = curQ[5];
      qz = curQ[6];
      qw = curQ[7];
      xx2 = temp;
      yy2 = qy * (qy + qy);
      xz2 = qx * (qz + qz);
      zz2 = qz * (qz + qz);
      xy2 = qx * (qy + qy);
      yz2 = qy * (qz + qz);
      wx2 = qw * (qx + qx);
      wy2 = qw * (qy + qy);
      wz2 = qw * (qz + qz);
      m[0] = ONE - (yy2 + zz2);
      m[1] = xy2 - wz2;
      m[2] = xz2 + wy2;
      m[3] = xy2 + wz2;
      m[4] = ONE - (zz2 + xx2);
      m[5] = yz2 - wx2;
      m[6] = xz2 - wy2;
      m[7] = yz2 + wx2;
      m[8] = ONE - ((0, xx2 + yy2));
      idx = ((s32 *) curRec)[12];
      a[0] = curRec[0 * 0];
      a[1] = curRec[1];
      a[2] = curRec[2];
      a[3] = curRec[3];
      a[4] = curRec[4];
      a[5] = curRec[5];
      a[6] = curRec[6];
      a[7] = curRec[7];
      a[8] = curRec[8];
      b[0] = curRec[9];
      b[1] = curRec[10];
      b[2] = curRec[11];
      if ((idx < 1) ^ 0)
      {
        c[0] = ONE;
        c[1] = ZERO;
        c[2] = ZERO;
        c[3] = ZERO;
        c[4] = ONE;
        c[5] = ZERO;
        c[6] = ZERO;
        c[7] = ZERO;
        c[8] = ONE;
      }
      else
      {
        float *src = (float *) (((u8 *) bufB) + (idx * 0x30));
        c[0] = src[0];
        c[1] = src[1];
        c[2] = src[2];
        c[3] = src[3];
        c[4] = src[4];
        c[5] = src[5];
        c[6] = src[6];
        c[7] = src[7];
        c[8] = src[8];
      }
      t[0] = dotProduct3(m[0], a[0], m[1], a[3], m[2], a[6]);
      t[1] = dotProduct3(m[0], a[1], m[1], a[4], m[2], a[7]);
      t[2] = dotProduct3(m[0], a[2], m[1], a[5], m[2], a[8]);
      s[0] = dotProduct3(m[3], a[0], m[4], a[3], m[5], a[6]);
      s[1] = dotProduct3(m[3], a[1], m[4], a[4], m[5], a[7]);
      s[2] = dotProduct3(m[3], a[2], m[4], a[5], m[5], a[8]);
      v[0] = dotProduct3(m[6], a[0], m[7], a[3], m[8], a[6]);
      v[1] = dotProduct3(m[6], a[1], m[7], a[4], m[8], a[7]);
      v[2] = dotProduct3(m[6], a[2], m[7], a[5], m[8], a[8]);
      tmpR[0] = t[0];
      tmpR[1] = s[0];
      tmpR[2] = v[0];
      tmpR[3] = t[1];
      tmpR[4] = s[1];
      tmpR[5] = v[1];
      tmpR[6] = t[2];
      tmpR[7] = s[2];
      tmpR[8] = v[2];
      tmpV[0] = (b[2] * v[2]) + ((t[0] * b[0]) + (b[1] * s[0]));
      tmpV[1] = (b[2] * s[2]) + ((t[1] * b[0]) + (b[1] * s[1]));
      tmpV[2] = (b[2] * v[2]) + ((b[0] * v[0]) + (b[1] * v[1]));
      tmpV[0] *= NEG;
      tmpV[1] *= NEG;
      tmpV[2] *= NEG;
      transformPoint(tmpM, tmpV, tmpR);
      mat33Mul(tmpV, tmpR, tmpR);
      transformPoint((void *) (((u8 *) curDst) + 0x24), tmpM, tmpR);
      mat33Mul(curDst, tmpV, tmpR);
      curRec += 14;
      curQ += 4;
      curDst += 12;
    }

  }
  if (pOut != 0)
  {
    for (arg2 = 0; arg2 < 12; arg2++)
    {
      ((s32 *) pOut)[arg2] = ((s32 *) bufB)[arg2];
    }

  }
  {
    s32 n = pBase[3];
    float *src = bufB;
    s32 k;
    s32 base = arg0;
    for (k = 0; k < count; k++)
    {
      s32 id = *((s32 *) (base + 0x44));
      if (id >= 0)
      {
        float *dst = (float *) (((u8 *) bufA) + (id * 0x30));
        ((float *) (((u8 *) bufA) + (id * 0x30)))[0] = src[0];
        ((float *) (((u8 *) bufA) + (id * 0x30)))[1] = src[1];
        ((float *) (((u8 *) bufA) + (id * 0x30)))[2] = src[2];
        ((float *) (((u8 *) bufA) + (id * 0x30)))[3] = src[3];
        ((float *) (((u8 *) bufA) + (id * 0x30)))[4] = src[4];
        ((float *) (((u8 *) bufA) + (id * 0x30)))[5] = src[5];
        ((float *) (((u8 *) bufA) + (id * 0x30)))[6] = src[6];
        ((float *) (((u8 *) bufA) + (id * 0x30)))[7] = src[7];
        ((float *) (((u8 *) bufA) + (id * 0x30)))[8] = src[8];
        ((float *) (((u8 *) bufA) + (id * 0x30)))[9] = src[9];
        dst[10] = src[10];
        ((float *) (((u8 *) bufA) + (id * 0x30)))[11] = src[11];
      }
      base += 0x38;
      src += 12;
    }

    queueMtxThunk(0, bufA, n);
  }
  return 0;
}
#pragma pop

extern void mat33Mul(void *, void *, void *);
extern void noopVec3ElementInit(void *);
extern void addVec3(void *, void *, void *);
extern void vec3_sub(void *, void *, void *);
extern void transpose3x3Matrix(void *);
extern void Mtx33MultVec(void *, void *, void *);
extern void queueMtxThunk(s32, void *, s32);
#pragma push
#pragma use_lmw_stmw off
void fn_801E65BC(void *arg0, void *arg1, s32 arg2, void *arg3, s32 arg4)
{
    typedef struct { f32 v[9]; } Mtx33;
    typedef struct { f32 v[12]; } Mtx34;
    struct Rec {
        Mtx33 rot;
        Vec pos;
        s32 idx;
    };
    Mtx34 out[32];
    Mtx34 src;
    Mtx33 rot;
    Vec tmp;
    struct Rec *b;
    Mtx34 *a;
    s32 n;
    s32 i;
    s32 idx;

    if (arg3 != 0) {
        *(Mtx34 *)arg3 = *(Mtx34 *)arg1;
    }
    n = ((s32 *)arg0)[3];
    a = (Mtx34 *)arg1;
    b = (struct Rec *)((u8 *)arg0 + 0x10);
    for (i = 0; i < arg2; i++) {
        idx = b->idx;
        if (idx >= 0) {
            src = *a;
            rot = b->rot;
            transpose3x3Matrix(&rot);
            mat33Mul(&out[idx], &src, &rot);
            noopVec3ElementInit(&tmp);
            Mtx33MultVec(&tmp, &b->pos, &out[idx]);
            vec3_sub(&out[idx].v[9], &b->pos, &tmp);
            addVec3(&out[idx].v[9], &out[idx].v[9], &src.v[9]);
            vec3_sub(&out[idx].v[9], &out[idx].v[9], &b->pos);
        }
        b++;
        a++;
    }
    queueMtxThunk(0, out, n);
}
#pragma pop
/* Mtx3MultVec: transform the vector in by the 3x3 matrix m (three rows of three
   floats, out = in * m) and store the result in out.  When out and in are the
   same vector the source is read into registers first, so it is safe to
   transform in place. */
/* Transforms vector in by the 3x3 matrix m (out = in * m); reads the source into registers first when out aliases in, so in-place is safe. */ void Mtx33MultVec(void *argOut, void *argIn, void *argMtx) {
    Vec *out = (Vec *)argOut;
    float *in = (float *)argIn;
    const float *m = (const float *)argMtx;

    if (out == (Vec *)argIn) {
        float x, y, z;
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        m10 = m[3]; m11 = m[4]; m12 = m[5]; m00 = m[0]; m01 = m[1]; m02 = m[2]; m20 = m[6]; m21 = m[7]; m22 = m[8];
        x = in[0]; y = in[1]; z = in[2];
        out->x = z * m20 + (x * m00 + y * m10);
        out->y = z * m21 + (x * m01 + y * m11);
        out->z = z * m22 + (x * m02 + y * m12);
    } else {
        float m00, m10, m20, m01, m11, m21, m02, m12, m22;
        float y;
        m10 = m[3]; m00 = m[0]; m20 = m[6]; m11 = m[4]; m01 = m[1]; m21 = m[7]; m12 = m[5]; m02 = m[2]; m22 = m[8];
        out->x = in[2] * m20 + (in[0] * m00 + in[1] * m10);
        y = in[1];
        out->y = in[2] * m21 + (in[0] * m01 + y * m11);
        y = in[1];
        out->z = in[2] * m22 + (in[0] * m02 + y * m12);
    }
}
#pragma fp_contract on
