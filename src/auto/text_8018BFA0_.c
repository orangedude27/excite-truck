#include "math.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#define M2C_FIELD(expr, T, offset) (*(T)((char *)(expr) + (offset)))
typedef struct { float m[12]; } Matrix8018;
extern void PSVECCrossProduct(float *, float *, int *);
extern float PSVECDotProduct(int *, float *);
extern void *getRaceStateBlock();
extern void buildEulerRotationMatrix(void *, void *);
extern void mat33Mul(float *, int *, float *);
extern int randomInt(int, int);
extern void rotateMatrixByEuler(int *, float, float, float);
extern void velocityAtPoint(void *, float *, float *, float, float);
extern void velocityAtPointSecondary(void *, float *, float *);
extern void composeTransform34(void *, float *, int *, int, float, float);
extern float lbl_80561F88, lbl_80561F90, lbl_80561F94, lbl_80561F98, lbl_80561F9C, lbl_80561FA0, lbl_80561FA4, lbl_80561FA8, lbl_80561FAC, lbl_80561FB0, lbl_80561FB4, lbl_80561FB8, lbl_80561FBC, velocityDamping, lbl_80561FC4;
typedef struct Vec_8018 { float x, y, z; } Vec_8018;
static inline void matVec_8018(Vec_8018 *dest, const float *m, const Vec_8018 *v) {
    dest->x = m[0] * v->x + m[3] * v->y + m[6] * v->z;
    dest->y = m[1] * v->x + m[4] * v->y + m[7] * v->z;
    dest->z = m[2] * v->x + m[5] * v->y + m[8] * v->z;
}
static inline Vec_8018 matVecRet_8018(const float *m, const Vec_8018 *v) {
    Vec_8018 r;
    r.x = m[0] * v->x + m[3] * v->y + m[6] * v->z;
    r.y = m[1] * v->x + m[4] * v->y + m[7] * v->z;
    r.z = m[2] * v->x + m[5] * v->y + m[8] * v->z;
    return r;
}
static inline void matVecCopy_8018(Vec_8018 *dest, const float *m, Vec_8018 *src) {
    *dest = *src;
    dest->x = m[0] * dest->x + m[3] * dest->y + m[6] * dest->z;
    dest->y = m[1] * dest->x + m[4] * dest->y + m[7] * dest->z;
    dest->z = m[2] * dest->x + m[5] * dest->y + m[8] * dest->z;
}
static inline void matVecAlias_8018(Vec_8018 *dest, const float *m, const Vec_8018 *src) {
    if (dest == src) {
        float tx = m[0] * src->x + m[3] * src->y + m[6] * src->z;
        float ty = m[1] * src->x + m[4] * src->y + m[7] * src->z;
        float tz = m[2] * src->x + m[5] * src->y + m[8] * src->z;
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = m[0] * src->x + m[3] * src->y + m[6] * src->z;
        dest->y = m[1] * src->x + m[4] * src->y + m[7] * src->z;
        dest->z = m[2] * src->x + m[5] * src->y + m[8] * src->z;
    }
}
static inline void matVecBFA0(Vec_8018 *dest, const float *m, const Vec_8018 *src) {
    float *dy = &dest->y;
    float *dz = &dest->z;
    if (dest == src) {
        float tx = m[6] * src->z + m[0] * src->x + m[3] * src->y;
        float ty = m[7] * src->z + m[1] * src->x + m[4] * src->y;
        float tz = m[8] * src->z + m[2] * src->x + m[5] * src->y;
        dest->x = tx;
        *dy = ty;
        *dz = tz;
    } else {
        dest->x = m[6] * src->z + m[0] * src->x + m[3] * src->y;
        *dy = m[7] * src->z + m[1] * src->x + m[4] * src->y;
        *dz = m[8] * src->z + m[2] * src->x + m[5] * src->y;
    }
}
static inline void matVecAliasF_8018(float *d, const float *m, const float *v) {
    if (d == v) {
        float tx = v[1] * m[3] + v[0] * m[0] + v[2] * m[6];
        float ty = v[1] * m[4] + v[0] * m[1] + v[2] * m[7];
        float tz = v[1] * m[5] + v[0] * m[2] + v[2] * m[8];
        d[0] = tx;
        d[1] = ty;
        d[2] = tz;
    } else {
        d[0] = v[1] * m[3] + v[0] * m[0] + v[2] * m[6];
        d[1] = v[1] * m[4] + v[0] * m[1] + v[2] * m[7];
        d[2] = v[1] * m[5] + v[0] * m[2] + v[2] * m[8];
    }
}
static inline void matVecAliasY_8018(Vec_8018 *dest, const float *m, const Vec_8018 *src) {
    if (dest == src) {
        float tx = src->y * m[3] + src->x * m[0] + src->z * m[6];
        float ty = src->y * m[4] + src->x * m[1] + src->z * m[7];
        float tz = src->y * m[5] + src->x * m[2] + src->z * m[8];
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = src->y * m[3] + src->x * m[0] + src->z * m[6];
        dest->y = src->y * m[4] + src->x * m[1] + src->z * m[7];
        dest->z = src->y * m[5] + src->x * m[2] + src->z * m[8];
    }
}
static inline void matVecMix_8018(Vec_8018 *dest, const float *m, const float *v) {
    if ((float *)dest == v) {
        float tx = m[0] * v[0] + m[3] * v[1] + m[6] * v[2];
        float ty = m[1] * v[0] + m[4] * v[1] + m[7] * v[2];
        float tz = m[2] * v[0] + m[5] * v[1] + m[8] * v[2];
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = m[0] * v[0] + m[3] * v[1] + m[6] * v[2];
        dest->y = m[1] * v[0] + m[4] * v[1] + m[7] * v[2];
        dest->z = m[2] * v[0] + m[5] * v[1] + m[8] * v[2];
    }
}
static inline void matVecMixS_8018(Vec_8018 *dest, const float *m, const float *v) {
    if ((float *)dest == v) {
        float tx = v[1] * m[3] + v[0] * m[0] + v[2] * m[6];
        float ty = v[1] * m[4] + v[0] * m[1] + v[2] * m[7];
        float tz = v[1] * m[5] + v[0] * m[2] + v[2] * m[8];
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = v[1] * m[3] + v[0] * m[0] + v[2] * m[6];
        dest->y = v[1] * m[4] + v[0] * m[1] + v[2] * m[7];
        dest->z = v[1] * m[5] + v[0] * m[2] + v[2] * m[8];
    }
}
static inline void matVecMixY_8018(Vec_8018 *dest, const float *m, const float *v) {
    if ((float *)dest == v) {
        float tx = m[3] * v[1] + m[0] * v[0] + m[6] * v[2];
        float ty = m[4] * v[1] + m[1] * v[0] + m[7] * v[2];
        float tz = m[5] * v[1] + m[2] * v[0] + m[8] * v[2];
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = m[3] * v[1] + m[0] * v[0] + m[6] * v[2];
        dest->y = m[4] * v[1] + m[1] * v[0] + m[7] * v[2];
        dest->z = m[5] * v[1] + m[2] * v[0] + m[8] * v[2];
    }
}

static inline void matVecMixV_8018(Vec_8018 *dest, const float *m, const float *v) {
    if ((float *)dest == v) {
        float tx = v[0] * m[0] + v[1] * m[3] + v[2] * m[6];
        float ty = v[0] * m[1] + v[1] * m[4] + v[2] * m[7];
        float tz = v[0] * m[2] + v[1] * m[5] + v[2] * m[8];
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = v[0] * m[0] + v[1] * m[3] + v[2] * m[6];
        dest->y = v[0] * m[1] + v[1] * m[4] + v[2] * m[7];
        dest->z = v[0] * m[2] + v[1] * m[5] + v[2] * m[8];
    }
}

static inline void matVecMixR_8018(Vec_8018 *dest, const float (*m)[3], const float *v) {
    if ((float *)dest == v) {
        float tx = v[0] * m[0][0] + v[1] * m[1][0] + v[2] * m[2][0];
        float ty = v[0] * m[0][1] + v[1] * m[1][1] + v[2] * m[2][1];
        float tz = v[0] * m[0][2] + v[1] * m[1][2] + v[2] * m[2][2];
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = v[0] * m[0][0] + v[1] * m[1][0] + v[2] * m[2][0];
        dest->y = v[0] * m[0][1] + v[1] * m[1][1] + v[2] * m[2][1];
        dest->z = v[0] * m[0][2] + v[1] * m[1][2] + v[2] * m[2][2];
    }
}

static inline void matVecMixQ_8018(const float *v, const float *m, Vec_8018 *dest) {
    if ((float *)dest == v) {
        float tx = m[3] * v[1] + m[0] * v[0] + m[6] * v[2];
        float ty = m[4] * v[1] + m[1] * v[0] + m[7] * v[2];
        float tz = m[5] * v[1] + m[2] * v[0] + m[8] * v[2];
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = m[3] * v[1] + m[0] * v[0] + m[6] * v[2];
        dest->y = m[4] * v[1] + m[1] * v[0] + m[7] * v[2];
        dest->z = m[5] * v[1] + m[2] * v[0] + m[8] * v[2];
    }
}

static inline float dot_8018(float ax, float bx, float ay, float by, float az, float bz) {
    return (az * bz) + ((ax * bx) + (ay * by));
}

static inline void matVecDot_8018(Vec_8018 *dest, const float *m, const float *v) {
    if ((float *)dest == v) {
        float tx = dot_8018(v[0], m[0], v[1], m[3], v[2], m[6]);
        float ty = dot_8018(v[0], m[1], v[1], m[4], v[2], m[7]);
        float tz = dot_8018(v[0], m[2], v[1], m[5], v[2], m[8]);
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = dot_8018(v[0], m[0], v[1], m[3], v[2], m[6]);
        dest->y = dot_8018(v[0], m[1], v[1], m[4], v[2], m[7]);
        dest->z = dot_8018(v[0], m[2], v[1], m[5], v[2], m[8]);
    }
}

static inline void matVecDotT_8018(Vec_8018 *dest, const float *m, const float *v) {
    if ((float *)dest == v) {
        float tz;
        float ty;
        float tx;
        tx = dot_8018(v[0], m[0], v[1], m[3], v[2], m[6]);
        ty = dot_8018(v[0], m[1], v[1], m[4], v[2], m[7]);
        tz = dot_8018(v[0], m[2], v[1], m[5], v[2], m[8]);
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = dot_8018(v[0], m[0], v[1], m[3], v[2], m[6]);
        dest->y = dot_8018(v[0], m[1], v[1], m[4], v[2], m[7]);
        dest->z = dot_8018(v[0], m[2], v[1], m[5], v[2], m[8]);
    }
}

static inline void matVecDotS_8018(Vec_8018 *dest, const float *m, const float *v) {
    float tx, ty, tz;
    if ((float *)dest == v) {
        tx = dot_8018(v[0], m[0], v[1], m[3], v[2], m[6]);
        ty = dot_8018(v[0], m[1], v[1], m[4], v[2], m[7]);
        tz = dot_8018(v[0], m[2], v[1], m[5], v[2], m[8]);
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = dot_8018(v[0], m[0], v[1], m[3], v[2], m[6]);
        dest->y = dot_8018(v[0], m[1], v[1], m[4], v[2], m[7]);
        dest->z = dot_8018(v[0], m[2], v[1], m[5], v[2], m[8]);
    }
}

static inline void matVecMixW_8018(const Vec_8018 *v, const float *m, Vec_8018 *dest) {
    if (dest == v) {
        float tx = v->y * m[3] + v->x * m[0] + v->z * m[6];
        float ty = v->y * m[4] + v->x * m[1] + v->z * m[7];
        float tz = v->y * m[5] + v->x * m[2] + v->z * m[8];
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = v->y * m[3] + v->x * m[0] + v->z * m[6];
        dest->y = v->y * m[4] + v->x * m[1] + v->z * m[7];
        dest->z = v->y * m[5] + v->x * m[2] + v->z * m[8];
    }
}

#pragma push
#pragma processor 750
extern float dotProduct3(float, float, float, float, float, float);
#pragma scheduling 603
/* Compose two 3x4 transforms: multiply the 3x3 rotations and rebuild the translation from both offsets, staging results when the output aliases an input. */ void composeTransform34(void *outMatrix, float *matA, int *matB, int unusedArg0, float unusedArg1, float unusedArg2) {
    /* Compose two 3x4 transforms: multiply the 3x3 rotations and rebuild the
     * translation from both offsets, staging results when the output aliases an input. */
    float *out = (float *)outMatrix;
    float *b = (float *)matB;
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
    float transformed[3];
    if (out == b || out == matA) {
        m00 = dotProduct3(matA[0], b[0], matA[3], b[1], matA[6], b[2]);
        m01 = dotProduct3(matA[0], b[3], matA[3], b[4], matA[6], b[5]);
        m02 = dotProduct3(matA[0], b[6], matA[3], b[7], matA[6], b[8]);
        m10 = dotProduct3(matA[1], b[0], matA[4], b[1], matA[7], b[2]);
        m11 = dotProduct3(matA[1], b[3], matA[4], b[4], matA[7], b[5]);
        m12 = dotProduct3(matA[1], b[6], matA[4], b[7], matA[7], b[8]);
        m20 = dotProduct3(matA[2], b[0], matA[5], b[1], matA[8], b[2]);
        m21 = dotProduct3(matA[2], b[3], matA[5], b[4], matA[8], b[5]);
        m22 = dotProduct3(matA[2], b[6], matA[5], b[7], matA[8], b[8]);
        out[0] = m00; out[3] = m01; out[6] = m02; out[1] = m10; out[4] = m11; out[7] = m12; out[2] = m20; out[5] = m21; out[8] = m22;
    } else {
        out[0] = dotProduct3(matA[0], b[0], matA[3], b[1], matA[6], b[2]);
        out[3] = dotProduct3(matA[0], b[3], matA[3], b[4], matA[6], b[5]);
        out[6] = dotProduct3(matA[0], b[6], matA[3], b[7], matA[6], b[8]);
        out[1] = dotProduct3(matA[1], b[0], matA[4], b[1], matA[7], b[2]);
        out[4] = dotProduct3(matA[1], b[3], matA[4], b[4], matA[7], b[5]);
        out[7] = dotProduct3(matA[1], b[6], matA[4], b[7], matA[7], b[8]);
        out[2] = dotProduct3(matA[2], b[0], matA[5], b[1], matA[8], b[2]);
        out[5] = dotProduct3(matA[2], b[3], matA[5], b[4], matA[8], b[5]);
        out[8] = dotProduct3(matA[2], b[6], matA[5], b[7], matA[8], b[8]);
    }
    matVecDotS_8018((Vec_8018 *)transformed, matA, b + 9);
    out[9] = matA[9] + transformed[0];
    out[10] = matA[10] + transformed[1];
    out[11] = matA[11] + transformed[2];
    matVecDotS_8018((Vec_8018 *)transformed, out, b + 9);
    out[9] -= transformed[0];
    out[10] -= transformed[1];
    out[11] -= transformed[2];
}
#pragma scheduling reset

/* Empty stub (no operation). */
/* Empty hook: initVehicleAndAudioState calls it as its final step, the mirror of resetHookNoop in the teardown path. */ void initTailHookNoop(void) {

}

/* No-op stub (empty function). */
/* Empty no-op hook; called first by teardownAudioAndPhysics during global teardown. */ void resetHookNoop(void) {
}

extern float gBodyPartDefs[16];
extern float lbl_80561F74;
extern float lbl_80562050;
extern float lbl_80561F8C;
extern float sCurrentGameTime;
extern float kMaxSearchDistance;
extern float PSQUATMultiply(void *, void *);
extern float lbl_80562038;
extern float lbl_8056203C;
extern float lbl_80562040;
extern char lbl_80332758[];
     static inline void matVecAliasV_8018(Vec_8018 *dest, const void *mp, Vec_8018 *src) {
    const Matrix8018 *m = mp;
    if (dest == src) {
        float tx = src->y * m->m[3] + src->x * m->m[0] + src->z * m->m[6];
        float ty = src->y * m->m[4] + src->x * m->m[1] + src->z * m->m[7];
        float tz = src->y * m->m[5] + src->x * m->m[2] + src->z * m->m[8];
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = src->y * m->m[3] + src->x * m->m[0] + src->z * m->m[6];
        dest->y = src->y * m->m[4] + src->x * m->m[1] + src->z * m->m[7];
        dest->z = src->y * m->m[5] + src->x * m->m[2] + src->z * m->m[8];
    }
}
typedef struct { char b[0x290]; } Blob290_8018;
typedef struct { float a, b; int c, d; unsigned char e0, e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17; } Blob22_8018;
extern float lbl_80561F78, lbl_80561F7C, lbl_80561F80, lbl_80561F84;
extern float lbl_8056203C, lbl_80562040;
static inline float Chan_8018F2C0(unsigned char v) {
    const float zero = lbl_80561F74;
    float t = (1.0f < (((float)v - zero) / 255.0f)) ? 1.0f : (((float)v - zero) / 255.0f);
    t = (t > zero) ? t : zero;
    return -0.508f + t * 1.016f;
}

static inline float Chan2_8018F2C0(unsigned char v, float zero, float one, float div, float scale, float bias) {
    float t = (one < (((float)v - zero) / div)) ? one : (((float)v - zero) / div);
    t = (t > zero) ? t : zero;
    return bias + t * scale;
}
#pragma dont_inline on
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Return the 1-based index of the entry in the 0x34-byte table at +0x26C of the owner whose
   orientation quaternion (+0x20) is closest to `target`, or 0 when nothing beats the initial
   sentinel distance. Entry 0 is the table's count/owner slot and is never selected. */
int findNearestEntryIndex(void *owner, void *target) {
    float minDistance = kMaxSearchDistance;
    int entryOffset, bestIndex, entryIndex;
    int **countPtr = (int **)((char *)owner + 0x26C);
    bestIndex = 0;
    entryIndex = 1;
    entryOffset = 0x34;
    while (entryIndex < **countPtr) {
        float distance = PSQUATMultiply(target, (char *)*countPtr + entryOffset + 0x20);
        if (distance < minDistance) {
            minDistance = distance;
            bestIndex = entryIndex;
        }
        entryOffset += 0x34;
        entryIndex++;
    }
    return bestIndex;
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

extern void *memset(void *, int, unsigned long);
extern int findMRJTItemValue(int, void *, void *);
extern void CarStateCopyOut(int, void *);
extern void initEmbeddedCarState(void *);
extern void Abend_Panic(void *, ...);
extern void *getContestSlotEntry(int);
static inline void transform_8018(Vec_8018 *dest, const float *m, const Vec_8018 *src) {
    if (dest == src) {
        float tx = src->z * m[6] + (src->x * m[0] + src->y * m[3]);
        float ty = src->z * m[7] + (src->x * m[1] + src->y * m[4]);
        float tz = src->z * m[8] + (src->x * m[2] + src->y * m[5]);
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = src->z * m[6] + (src->x * m[0] + src->y * m[3]);
        dest->y = src->z * m[7] + (src->x * m[1] + src->y * m[4]);
        dest->z = src->z * m[8] + (src->x * m[2] + src->y * m[5]);
    }
}
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" void fn_8018C5A0(char *arg0, char *arg1)
{
  char *base = lbl_80332758;
  char *p19;
  char *p20;
  int i;
  register char *p30;
  int j;
  Vec_8018 v;
  Vec_8018 zero;
  void *sp8;
  float f31;
  float f30;
  memset(arg0 + 0x152C, 0, 0x900);
  f31 = lbl_80561F74;
  p19 = base + 0xE8;
  f30 = lbl_80561F78;
  p20 = arg0 + 0x152C;
  for (i = 0; i < 0x11; i++, p19 += 0x40, p20 += 0x80)
  {
    if (findMRJTItemValue(*((int *) (((char *) arg0) + 0x59C)), *((void **) (((char *) p19) + 4)), p20) != 0)
    {
      float *m = *((float **) (((char *) p20) + 0));
      matVecDotT_8018(&v, m, (float *) (p19 + 0x24));
      v.x += m[9];
      v.y += m[10];
      v.z += m[11];
      *((int *) (((char *) p20) + 4)) = findNearestEntryIndex(arg0, &v);
      zero.x = f31;
      zero.y = f31;
      zero.z = f31;
      m = *((float **) (((char *) p20) + 0));
      matVecDotT_8018(&v, m, (float *) &zero);
      v.x += m[9];
      v.y += m[10];
      v.z += m[11];
      *((int *) (((char *) p20) + 8)) = findNearestEntryIndex(arg0, &v);
      *((float *) (((char *) p20) + 0x14)) = f30;
    }
  }

  *((int *) (((char *) arg0) + 0x5F8)) = *(*((int **) (((char *) arg0) + 0x26C)));
  {
    *((float *) (((char *) arg0) + 0x5F4)) = 1818.0f / (0.4545f * (*((float *) (((char *) arg1) + 8))));
    if (*((float *) (((char *) arg0) + 0x314)) >= -0.0001f)
    {
      *((float *) (((char *) arg0) + 0x5F4)) *= *((float *) (((char *) arg0) + 0x314));
    }
    else
    {
      *((float *) (((char *) arg0) + 0x5F4)) = fabs(*((float *) (((char *) arg0) + 0x314)));
    }
  }
  if ((*((int *) (((char *) arg0) + 0x1F0))) == 0x50)
  {
    struct VCall_8018 {
      virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
      virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
      virtual float f8(void *, float);
    };
    VCall_8018 *o = *((VCall_8018 **) (((char *) getContestSlotEntry(*((int *) getRaceStateBlock()))) + 0x20));
    float t = o->f8(base + 0x680, lbl_80561F88);
    *((float *) (((char *) arg0) + 0x5F4)) = (*((float *) (((char *) arg0) + 0x5F4))) * t;
  }
  *((float *) (((char *) arg0) + 0x5F4)) = (*((float *) (((char *) arg0) + 0x5F4))) * lbl_80561F8C;
  if ((*((int *) (((char *) arg0) + 0x328))) != 0)
  {
    CarStateCopyOut(*((int *) (((char *) arg0) + 0x328)), arg0 + 0x1E44);
  }
  else
  {
    initEmbeddedCarState(arg0 + 0x1E44);
  }
  *((Blob290_8018 *) (arg0 + 0x20F8)) = *((Blob290_8018 *) (arg0 + 0x1E44));
  {
    Blob22_8018 *d = (Blob22_8018 *) (arg0 + 0x2388);
    Blob22_8018 *s = (Blob22_8018 *) (arg0 + 0x20D4);
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
    d->e0 = s->e0; d->e1 = s->e1; d->e2 = s->e2; d->e3 = s->e3;
    d->e4 = s->e4; d->e5 = s->e5; d->e6 = s->e6; d->e7 = s->e7;
    d->e8 = s->e8; d->e9 = s->e9; d->e10 = s->e10; d->e11 = s->e11;
    d->e12 = s->e12; d->e13 = s->e13; d->e14 = s->e14; d->e15 = s->e15;
    d->e16 = s->e16; d->e17 = s->e17;
  }
  *((unsigned char *) (((char *) arg0) + 0x1E2C)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E2D)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E2E)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E2F)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E30)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E31)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E32)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E33)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E34)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E35)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E36)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E37)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E38)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E39)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E3A)) = 0xFF;
  *((unsigned char *) (((char *) arg0) + 0x1E3B)) = 0xFF;
  p30 = base + 0x5B0;
  for (j = 0; j < 0xD; j++, p30 += 0x10)
  {
    char *s4;
    char *t26;
    sp8 = 0;
    s4 = *((char **) (((char *) p30) + 0));
    t26 = arg0 + (*((int *) (((char *) p30) + 4)));
    if (s4[0] == 0x24)
    {
      if (s4[1] == 0x57)
      {
        *((char *) (((char *) t26) + 0x1E2C)) = findNearestEntryIndex(arg0, (arg0 + ((s4[2] - 0x30) * 0x74)) + 0x23DC);
      }
      else
      {
        Abend_Panic(base + 0x694);
      }
    }
    if (findMRJTItemValue(*((int *) (((char *) arg0) + 0x59C)), *((void **) (((char *) p30) + 0)), &sp8) != 0)
    {
      *((char *) (((char *) t26) + 0x1E2C)) = findNearestEntryIndex(arg0, ((char *) sp8) + 0x24);
    }
  }

}
#pragma cplusplus reset
typedef struct { int x, y; } Pair8018;
static void matVecS_8018(Vec_8018 *dest, const float *m, const Vec_8018 *v) {
    if (dest == v) {
        float tx = dot_8018(v->x, m[0], v->y, m[3], v->z, m[6]);
        float ty = dot_8018(v->x, m[1], v->y, m[4], v->z, m[7]);
        float tz = dot_8018(v->x, m[2], v->y, m[5], v->z, m[8]);
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = dot_8018(v->x, m[0], v->y, m[3], v->z, m[6]);
        dest->y = dot_8018(v->x, m[1], v->y, m[4], v->z, m[7]);
        dest->z = dot_8018(v->x, m[2], v->y, m[5], v->z, m[8]);
    }
}
static void matVecSM_8018(Vec_8018 *dest, const float *m, const Vec_8018 *v) {
    if ((void *)dest == (void *)m) {
        float tx = dot_8018(m[0], ((const float *)v)[0], m[1], ((const float *)v)[3], m[2], ((const float *)v)[6]);
        float ty = dot_8018(m[0], ((const float *)v)[1], m[1], ((const float *)v)[4], m[2], ((const float *)v)[7]);
        float tz = dot_8018(m[0], ((const float *)v)[2], m[1], ((const float *)v)[5], m[2], ((const float *)v)[8]);
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = dot_8018(m[0], ((const float *)v)[0], m[1], ((const float *)v)[3], m[2], ((const float *)v)[6]);
        dest->y = dot_8018(m[0], ((const float *)v)[1], m[1], ((const float *)v)[4], m[2], ((const float *)v)[7]);
        dest->z = dot_8018(m[0], ((const float *)v)[2], m[1], ((const float *)v)[5], m[2], ((const float *)v)[8]);
    }
}
static void matVecLocal_8018(Vec_8018 *dest, const float *m, const Vec_8018 *v) {
    if (dest == v) {
        float tx = dot_8018(v->x, m[0], v->y, m[3], v->z, m[6]);
        float ty = dot_8018(v->x, m[1], v->y, m[4], v->z, m[7]);
        float tz = dot_8018(v->x, m[2], v->y, m[5], v->z, m[8]);
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        float tx = dot_8018(v->x, m[0], v->y, m[3], v->z, m[6]);
        float ty = dot_8018(v->x, m[1], v->y, m[4], v->z, m[7]);
        float tz = dot_8018(v->x, m[2], v->y, m[5], v->z, m[8]);
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    }
}
static inline void matVecSA_8018(Vec_8018 *dest, const float *m, const Vec_8018 *v) {
    if (dest == v) {
        float tx = dot_8018(v->x, m[0], v->y, m[3], v->z, m[6]);
        float ty = dot_8018(v->x, m[1], v->y, m[4], v->z, m[7]);
        float tz = dot_8018(v->x, m[2], v->y, m[5], v->z, m[8]);
        dest->x = tx;
        dest->y = ty;
        dest->z = tz;
    } else {
        dest->x = dot_8018(v->x, m[0], v->y, m[3], v->z, m[6]);
        dest->y = dot_8018(v->x, m[1], v->y, m[4], v->z, m[7]);
        dest->z = dot_8018(v->x, m[2], v->y, m[5], v->z, m[8]);
    }
}
#pragma scheduling on
void fn_8018CB3C(char *arg0) {
    typedef struct { float m[9]; } Mtx33_8018;
    typedef struct { Mtx33_8018 rot; Vec_8018 pos; } Transform8018;
    typedef struct {
        int unk0, unk4, unk8;
        Vec_8018 axis;
        Vec_8018 offset;
        char pad[0x1C];
    } Entry8018;
    Transform8018 matrix;
    Transform8018 rotation2;
    Transform8018 rotation4;
    Transform8018 transform;
    float scaleMatrix[9];
    float scaleVec[3];
    float localPos[3];
    float origin[3];
    float world[3];
    float velocity[3];
    float force[3];
    float delta[3];
    float cross[3];
    float localAxis[3];
    float worldAxis[3];
    float scaled2[3];
    float rotated2[3];
    float scaled4[3];
    float rotated4[3];
    register char *var_r20 = arg0 + 0x152C;
    register const Entry8018 *var_r19 = (const Entry8018 *)&gBodyPartDefs;
    register int var_r18 = 0;
    float var_f1_2;
    float var_f1;
    float var_f0_3;
    float var_f0_2;
    float var_f0;
    float temp_f0;
    float temp_f1_4;
    float temp_f1_7;
    float temp_f2_10;
    do {
        void *temp_r5 = M2C_FIELD(var_r20, char **, 0);
        if ((temp_r5 != 0) && ((int)M2C_FIELD(var_r20, int *, 0x7C) == 2)) {
            float ax = var_r19->axis.x;
            float ay = var_r19->axis.y;
            float az = var_r19->axis.z;
            matrix.rot = ((Transform8018 *)temp_r5)->rot;
            matrix.pos = ((Transform8018 *)temp_r5)->pos;
            {
                float temp_f3 = M2C_FIELD(var_r20, float *, 0xC);
                scaleVec[0] = ax * temp_f3;
                scaleVec[1] = ay * temp_f3;
                scaleVec[2] = az * temp_f3;
            }
            buildEulerRotationMatrix((int *)scaleMatrix, scaleVec);
            mat33Mul(matrix.rot.m, (int *)scaleMatrix, matrix.rot.m);
            matVecLocal_8018((Vec_8018 *)localPos, matrix.rot.m, &var_r19->offset);
            localPos[0] += matrix.pos.x;
            localPos[1] += matrix.pos.y;
            localPos[2] += matrix.pos.z;
            matVecS_8018((Vec_8018 *)origin, (float *)(arg0 + 0x3C), (Vec_8018 *)(M2C_FIELD(var_r20, char **, 0) + 0x24));
            origin[0] += M2C_FIELD(arg0, float *, 0x60);
            origin[1] += M2C_FIELD(arg0, float *, 0x64);
            origin[2] += M2C_FIELD(arg0, float *, 0x68);
            matVecS_8018((Vec_8018 *)world, (float *)(arg0 + 0x3C), (Vec_8018 *)localPos);
            world[0] += M2C_FIELD(arg0, float *, 0x60);
            world[1] += M2C_FIELD(arg0, float *, 0x64);
            world[2] += M2C_FIELD(arg0, float *, 0x68);
            ((void (*)(void *, float *, float *))velocityAtPoint)(arg0, velocity, world);
            velocityAtPointSecondary(arg0, force, origin);
            force[1] += 4.905f;
            force[0] *= 0.4f;
            force[1] *= 0.4f;
            force[2] *= 0.4f;
            delta[0] = world[0] - origin[0];
            delta[1] = world[1] - origin[1];
            delta[2] = world[2] - origin[2];
            if (randomInt(4, 4) < 3) {
                force[0] += velocity[0] * 0.3f;
                force[1] += velocity[1] * 0.3f;
                force[2] += velocity[2] * 0.3f;
            }
            PSVECCrossProduct(delta, force, (int *)cross);
            matVecS_8018((Vec_8018 *)localAxis, (float *)M2C_FIELD(var_r20, char **, 0), &var_r19->axis);
            matVecS_8018((Vec_8018 *)worldAxis, (float *)(arg0 + 0x3C), (Vec_8018 *)localAxis);
            var_f1 = -PSVECDotProduct((int *)cross, worldAxis);
            if (5.0f < var_f1) {
                var_f1 = 5.0f;
            }
            var_f1 = (var_f1 > -5.0f) ? var_f1 : -5.0f;
            temp_f1_4 = M2C_FIELD(var_r20, float *, 0x10) + var_f1;
            var_f0 = temp_f1_4 - (0.0002f * (0.016683351f * temp_f1_4));
            M2C_FIELD(var_r20, float *, 0x10) = var_f0;
            if (20.0f < var_f0) {
                var_f0 = 20.0f;
            }
            var_f0 = (var_f0 > -20.0f) ? var_f0 : -20.0f;
            M2C_FIELD(var_r20, float *, 0x10) = var_f0;
            temp_f0 = M2C_FIELD(var_r20, float *, 0xC);
            if (temp_f0 > 1.0f) {
                M2C_FIELD(var_r20, float *, 0xC) = 1.0f;
                var_f0_2 = M2C_FIELD(var_r20, float *, 0x10);
                var_f0_2 = (var_f0_2 < 0.0f) ? var_f0_2 : 0.0f;
                M2C_FIELD(var_r20, float *, 0x10) = var_f0_2;
            } else if (temp_f0 < 0.045f) {
                if ((M2C_FIELD(((void *(*)(void))getRaceStateBlock)(), int *, 4) & 0x4000) && (M2C_FIELD(var_r20, float *, 0x10) < 0.0f) && (randomInt(4, 0xA) < 1)) {
                    M2C_FIELD(var_r20, float *, 0xC) = 0.0f;
                    M2C_FIELD(var_r20, float *, 0x10) = 0.0f;
                    M2C_FIELD(var_r20, int *, 0x7C) = 0;
                } else {
                    M2C_FIELD(var_r20, float *, 0x10) = (float)(M2C_FIELD(var_r20, float *, 0x10) + (0.016683351f * (2000.0f * (0.045f - M2C_FIELD(var_r20, float *, 0xC)))));
                }
            }
            var_f0_3 = M2C_FIELD(var_r20, float *, 0xC) + (0.016683351f * M2C_FIELD(var_r20, float *, 0x10));
            M2C_FIELD(var_r20, float *, 0xC) = var_f0_3;
            var_f0_3 = (var_f0_3 > -0.045f) ? var_f0_3 : -0.045f;
            M2C_FIELD(var_r20, float *, 0xC) = var_f0_3;
            {
                float ax2 = var_r19->axis.x;
                float ay2 = var_r19->axis.y;
                float az2 = var_r19->axis.z;
                {
                    char *temp_r3_4 = M2C_FIELD(var_r20, char **, 0);
                    rotation2.pos.x = M2C_FIELD(temp_r3_4, float *, 0x24);
                    rotation2.pos.y = M2C_FIELD(temp_r3_4, float *, 0x28);
                    rotation2.pos.z = M2C_FIELD(temp_r3_4, float *, 0x2C);
                    {
                        char *temp_r3_5 = arg0 + (M2C_FIELD(var_r20, int *, 8) * 0xC);
                        rotation2.pos.x += M2C_FIELD(temp_r3_5, float *, 0xD94);
                        rotation2.pos.y += M2C_FIELD(temp_r3_5, float *, 0xD98);
                        rotation2.pos.z += M2C_FIELD(temp_r3_5, float *, 0xD9C);
                    }
                }
                {
                    float temp_f3_4 = M2C_FIELD(var_r20, float *, 0xC);
                    scaled2[0] = ax2 * temp_f3_4;
                    scaled2[1] = ay2 * temp_f3_4;
                    scaled2[2] = az2 * temp_f3_4;
                }
            }
            matVecS_8018((Vec_8018 *)rotated2, (float *)M2C_FIELD(var_r20, char **, 0), (Vec_8018 *)scaled2);
            rotateMatrixByEuler((int *)&rotation2, rotated2[1], rotated2[0], rotated2[2]);
            ((Transform8018 *)(var_r20 + 0x48))->rot = ((Transform8018 *)(var_r20 + 0x18))->rot;
            ((Transform8018 *)(var_r20 + 0x48))->pos = ((Transform8018 *)(var_r20 + 0x18))->pos;
            ((void (*)(void *, float *, int *))composeTransform34)(var_r20 + 0x18, (float *)(arg0 + 0x70), (int *)&rotation2);
            if ((int)M2C_FIELD(var_r20, unsigned char *, 0x78) == 0) {
                M2C_FIELD(var_r20, unsigned char *, 0x78) = 1U;
                ((Transform8018 *)(var_r20 + 0x48))->rot = ((Transform8018 *)(var_r20 + 0x18))->rot;
                ((Transform8018 *)(var_r20 + 0x48))->pos = ((Transform8018 *)(var_r20 + 0x18))->pos;
            }
            M2C_FIELD(var_r20, float *, 0x10) = 0.0f;
        } else if ((temp_r5 != 0) && ((int)M2C_FIELD(var_r20, int *, 0x7C) == 4)) {
            float temp_f0_3 = M2C_FIELD(var_r20, float *, 0xC) + (0.016683351f * M2C_FIELD(var_r20, float *, 0x10));
            M2C_FIELD(var_r20, float *, 0xC) = temp_f0_3;
            if ((temp_f0_3 < 0.0f) || (M2C_FIELD(var_r20, float *, 0xC) > M2C_FIELD(var_r20, float *, 0x14))) {
                float hi = M2C_FIELD(var_r20, float *, 0x14);
                float temp_f0_4 = M2C_FIELD(var_r20, float *, 0xC);
                var_f1_2 = (hi < temp_f0_4) ? hi : temp_f0_4;
                var_f1_2 = (var_f1_2 > 0.0f) ? var_f1_2 : 0.0f;
                M2C_FIELD(var_r20, float *, 0xC) = (float)((2.0f * var_f1_2) - M2C_FIELD(var_r20, float *, 0xC));
                M2C_FIELD(var_r20, float *, 0x10) = (float)-M2C_FIELD(var_r20, float *, 0x10);
            }
            {
                float ax4 = var_r19->axis.x;
                float ay4 = var_r19->axis.y;
                float az4 = var_r19->axis.z;
                {
                    char *temp_r3_7 = M2C_FIELD(var_r20, char **, 0);
                    rotation4.pos.x = M2C_FIELD(temp_r3_7, float *, 0x24);
                    rotation4.pos.y = M2C_FIELD(temp_r3_7, float *, 0x28);
                    rotation4.pos.z = M2C_FIELD(temp_r3_7, float *, 0x2C);
                    {
                        char *temp_r3_8 = arg0 + (M2C_FIELD(var_r20, int *, 8) * 0xC);
                        rotation4.pos.x += M2C_FIELD(temp_r3_8, float *, 0xD94);
                        rotation4.pos.y += M2C_FIELD(temp_r3_8, float *, 0xD98);
                        rotation4.pos.z += M2C_FIELD(temp_r3_8, float *, 0xD9C);
                    }
                }
                {
                    float temp_f3_5 = M2C_FIELD(var_r20, float *, 0xC);
                    scaled4[0] = ax4 * temp_f3_5;
                    scaled4[1] = ay4 * temp_f3_5;
                    scaled4[2] = az4 * temp_f3_5;
                }
            }
            matVecS_8018((Vec_8018 *)rotated4, (float *)M2C_FIELD(var_r20, char **, 0), (Vec_8018 *)scaled4);
            rotateMatrixByEuler((int *)&rotation4, rotated4[1], rotated4[0], rotated4[2]);
            ((Transform8018 *)(var_r20 + 0x48))->rot = ((Transform8018 *)(var_r20 + 0x18))->rot;
            ((Transform8018 *)(var_r20 + 0x48))->pos = ((Transform8018 *)(var_r20 + 0x18))->pos;
            if (M2C_FIELD(((void *(*)(void))getRaceStateBlock)(), int *, 0x10) & 2) {
                transform.rot = ((Transform8018 *)(arg0 + 0x70))->rot;
                transform.pos = ((Transform8018 *)(arg0 + 0x70))->pos;
                temp_f2_10 = transform.rot.m[0] * -1.0f;
                temp_f1_7 = transform.rot.m[1] * -1.0f;
                transform.rot.m[0] = temp_f2_10;
                transform.rot.m[1] = temp_f1_7;
                transform.rot.m[2] *= -1.0f;
                ((void (*)(void *, float *, int *))composeTransform34)(var_r20 + 0x18, transform.rot.m, (int *)&rotation4);
                M2C_FIELD(var_r20, float *, 0x18) = (float)(M2C_FIELD(var_r20, float *, 0x18) * -1.0f);
                M2C_FIELD(var_r20, float *, 0x1C) = (float)(M2C_FIELD(var_r20, float *, 0x1C) * -1.0f);
                M2C_FIELD(var_r20, float *, 0x20) = (float)(M2C_FIELD(var_r20, float *, 0x20) * -1.0f);
            } else {
                ((void (*)(void *, float *, int *))composeTransform34)(var_r20 + 0x18, (float *)(arg0 + 0x70), (int *)&rotation4);
            }
            if ((int)M2C_FIELD(var_r20, unsigned char *, 0x78) == 0) {
                M2C_FIELD(var_r20, unsigned char *, 0x78) = 1U;
                ((Transform8018 *)(var_r20 + 0x48))->rot = ((Transform8018 *)(var_r20 + 0x18))->rot;
                ((Transform8018 *)(var_r20 + 0x48))->pos = ((Transform8018 *)(var_r20 + 0x18))->pos;
            }
        }
        var_r18 += 1;
        var_r20 += 0x80;
        var_r19 += 1;
    } while (var_r18 < 0x11);
}

extern float lbl_80561FC8, lbl_80561FCC, lbl_80561FD8, lbl_80561FDC, lbl_80561FE0, lbl_80561FE4, lbl_80561FE8, animLerpFraction;
extern float lbl_80561FD0, lbl_80561FD4;
__declspec(section ".data") extern float s_floatEpsilon;
#pragma scheduling 603
void fn_8018DA5C(char *arg0, char *arg1)
{
  char *p = arg0;
  float *v = (float *) (arg0 + 0xd94);
  char *out = arg1;
  int n;
  int n_b;
  float rx;
  float ry;
  float rz;
  for (n_b = 0; n_b < (*((int *) (((char *) arg0) + 0x5f8))); n_b++)
  {
    rx = (*((float *) (((char *) p) + 0xd94))) * 0.8f;
    ry = (*((float *) (((char *) p) + 0xd98))) * 0.8f;
    rz = (*((float *) (((char *) p) + 0xd9c))) * 0.8f;
    *((float *) (((char *) p) + 0xd94)) = rx + ((1.0f - 0.8f) * (*((float *) (((char *) p) + 0x5fc))));
    *((float *) (((char *) p) + 0xd98)) = ry + ((1.0f - 0.8f) * (*((float *) (((char *) p) + 0x600))));
    *((float *) (((char *) p) + 0xd9c)) = rz + ((1.0f - 0.8f) * (*((float *) (((char *) p) + 0x604))));
    p += 12;
    *((float *) (((char *) out) + 0x2e0)) = v[0];
    *((float *) (((char *) out) + 0x2e4)) = v[1];
    *((float *) (((char *) out) + 0x2e8)) = v[2];
    v += 3; out += 12;
  }

  if (*((unsigned char *) (((char *) arg0) + 0x26e0)))
  {
    float f = *((float *) (((char *) arg0) + 0x26e8));
    float bias = 0.2f * (*((float *) (((char *) arg0) + 0x26e4)));
    float scale = 0.1f * (*((float *) (((char *) arg0) + 0x26ec)));
    float mult;
    f = (f > (-0.25f)) ? (f) : (-0.25f);
    mult = 0.5f * f;
    out = arg1 + 12;
    for (n = 1; n < (*((int *) (((char *) arg0) + 0x5f8))); n++, out += 12)
    {
      Vec_8018 vec;
      float dist;
      float t;
      char *entry = (*((char **) (((char *) arg0) + 0x26c))) + (n * 0x34);
      float ez = *((float *) (((char *) entry) + 0x28));
      vec.x = 0.0f;
      dist = (float) fabs(ez);
      t = dist - 0.7f;
      vec.x += scale * ((-0.3f) * ((*((float *) (((char *) entry) + 0x20))) * t));
      vec.y = 0.0f + (scale * ((-0.3f) * ((*((float *) (((char *) entry) + 0x24))) * t)));
      vec.z = 0.0f + (((-0.5f) * ez) * scale);
      t = 3.0f - dist;
      if (0.0f > t)
      {
        t = 0.0f;
      }
      vec.y += mult * ((*((float *) (((char *) ((*((char **) (((char *) arg0) + 0x26c))) + (n * 0x34))) + 0x24))) * t);
      t = 3.0f - ((float) fabs(*((float *) (((char *) entry) + 0x28))));
      if (0.0f > t)
      {
        t = 0.0f;
      }
      vec.x += bias * t;
      *((float *) (((char *) out) + 0x2e0)) = vec.x;
      *((float *) (((char *) out) + 0x2e4)) = vec.y;
      *((float *) (((char *) out) + 0x2e8)) = vec.z;
    }

  }
  *((int *) (((char *) arg1) + 0x29c)) |= *((int *) (((char *) arg0) + 0x1e40));
  {
    typedef struct { float m[9]; } Mtx33_8018;
    typedef struct { Mtx33_8018 rot; Vec_8018 pos; } Transform8018;
    float blend = animLerpFraction;
    char *table = (char *) gBodyPartDefs;
    char *entry = arg0 + 0x152c;
    int i;
    *((int *) (((char *) arg1) + 0xa78)) = 0;
    for (i = 0; i < 17; i++, table += 0x40, entry += 0x80)
    {
      int state;
      if (!(*((int *) (((char *) entry) + 0))))
      {
        continue;
      }
      state = *((int *) (((char *) entry) + 0x7c));
      if ((!state) || (state == 1))
      {
        continue;
      }
      if (state == 3)
      {
        *((int *) (((char *) arg1) + 0x29c)) &= ~(1 << (*((int *) (((char *) table) + 8))));
      }
      state = *((int *) (((char *) entry) + 0x7c));
      if ((state == 2) || (state == 4))
      {
        int index = (*((int *) (((char *) arg1) + 0xa78)))++;
        char *dest = (arg1 + (index * 0x34)) + 0xa7c;
        if (((float) fabs(blend - 1.0f)) <= s_floatEpsilon)
        {
          ((Transform8018 *) dest)->rot = ((Transform8018 *) (((char *) entry) + 0x18))->rot;
          ((Transform8018 *) dest)->pos = ((Transform8018 *) (((char *) entry) + 0x18))->pos;
        }
        else
        {
          Transform8018 tmp;
          float *d = tmp.rot.m;
          float *a = (float *) (entry + 0x18);
          float *b = (float *) (entry + 0x48);
          int k;
          for (k = 0; k < 12; k++)
          {
            float t1 = a[k], t0 = b[k];
            d[k] = t0 + (blend * (t1 - t0));
          }

          ((Transform8018 *) dest)->rot = tmp.rot;
          ((Transform8018 *) dest)->pos = tmp.pos;
        }
        *((int *) (((char *) ((arg1 + (index * 0x34)) + 0xa7c)) + 0x30)) = 1 << (*((int *) (((char *) table) + 8)));
      }
    }

  }
}
extern float PSVECMag(void *);
extern void PSVECNormalize(float *, float *);
extern float lbl_80561F74, lbl_80561F88, velocityDamping;
extern float lbl_80561FEC, lbl_80561FF0, lbl_80561FF4;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling 603
void propagateForceAlongLinks(void *carBase, int boneIndex, float *force, int skipBone, int depth)
{
  char *car = (char *) carBase ;
  char *record = (*((char **) (car + 0x26C))) + (boneIndex * 0x34);
  register float forceScale;
  register float forceMag;
  float gain;
  float damping;
  float scaled[3];
  Vec_8018 normal;
  float center[3];
  float sum[3];
  float delta[3];
  float next[3];
  float basis[3];
  float *velocity;
  float *linkWeight;
  float dot;
  float projX;
  float projY;
  float projZ;
  int linkA;
  int selected;
  int offset;
  int i;
  char *link;
  char *manager;
  char *otherRecord;
  float *otherVelocity;
  float temp;
  gain = lbl_80561FF0 * (*((float *) (record + 0x30)));
  forceScale = lbl_80561FEC * gain;
  forceMag = PSVECMag(force);
  temp = force[1] * forceScale;
  scaled[1] = temp;
  scaled[0] = force[0] * forceScale;
  scaled[2] = force[2] * forceScale;
  scaled[1] = (scaled[1] < 0.0f) ? scaled[1] : 0.0f;
  damping = velocityDamping;
  velocity = (float *) ((Vec_8018 *) (car + 0x5FC) + *((int *) (record + 4)));
  velocity[0] = velocity[0] + (scaled[0] * damping);
  velocity[1] = velocity[1] + (scaled[1] * damping);
  velocity[2] = velocity[2] + (scaled[2] * damping);
  dot = PSVECDotProduct((int *) velocity, (float *) (record + 0x20));
  if (dot > 0.0f)
  {
    normal = *(Vec_8018 *) (record + 0x20);
    PSVECNormalize(&normal.x, &normal.x);
    dot = -PSVECDotProduct((int *) velocity, &normal.x);
    velocity[0] = velocity[0] + (normal.x * dot);
    velocity[1] = velocity[1] + (normal.y * dot);
    velocity[2] = velocity[2] + (normal.z * dot);
  }
  {
    float lo;
    float hi;
    hi = *((float *) (record + 0x14));
    lo = *((float *) (record + 8));
    hi = (hi < velocity[0]) ? hi : velocity[0];
    velocity[0] = (hi > lo) ? hi : lo;
  }
  {
    float lo;
    float hi;
    hi = *((float *) (record + 0x18));
    lo = *((float *) (record + 0xC));
    hi = (hi < velocity[1]) ? hi : velocity[1];
    velocity[1] = (hi > lo) ? hi : lo;
  }
  {
    float lo;
    float hi;
    hi = *((float *) (record + 0x1C));
    lo = *((float *) (record + 0x10));
    hi = (hi < velocity[2]) ? hi : velocity[2];
    velocity[2] = (hi > lo) ? hi : lo;
  }
  if (depth <= 2)
  {
    float distance;
    float scale;
    center[0] = (*((float *) (record + 0x20))) + (*((float *) ((car + (boneIndex * 0xC)) + 0x5FC)));
    center[1] = (*((float *) (record + 0x24))) + (*((float *) ((car + (boneIndex * 0xC)) + 0x600)));
    center[2] = (*((float *) (record + 0x28))) + (*((float *) ((car + (boneIndex * 0xC)) + 0x604)));
    i = 0;
    offset = 0;
    while (i < (*((int *) ((*((char **) (car + 0x26C))) + 0x20F0))))
    {
      manager = *((char **) (car + 0x26C));
      link = (*((char **) (manager + 0x20EC))) + offset;
      linkA = *((int *) link);
      linkWeight = &(*((float *) (link + 8)));
      if (((linkA == boneIndex) && (*((int *) (link + 4)) != skipBone)) || ((*((int *) (link + 4)) == boneIndex) && (linkA != skipBone)))
      {
        selected = (linkA == boneIndex) ? (*((int *) (link + 4))) : (linkA);
        otherRecord = manager + (selected * 0x34);
        otherVelocity = (float *) ((car + ((selected * 0xC) ^ 0)) + 0x5FC);
        sum[0] = (*((float *) (otherRecord + 0x20))) + otherVelocity[0];
        sum[1] = (*((float *) (otherRecord + 0x24))) + otherVelocity[1];
        sum[2] = (*((float *) (otherRecord + 0x28))) + otherVelocity[2];
        delta[0] = sum[0] - center[0];
        delta[1] = sum[1] - center[1];
        delta[2] = sum[2] - center[2];
        distance = PSVECMag(delta);
        if (distance > 0.01f)
        {
          distance = 1.0f / distance;
          delta[0] = delta[0] * distance;
          delta[1] = delta[1] * distance;
          delta[2] = delta[2] * distance;
          dot = -PSVECDotProduct((int *) delta, force);
          projX = force[0] + (delta[0] * dot);
          projY = force[1] + (delta[1] * dot);
          projZ = force[2] + (delta[2] * dot);
          next[0] = projX;
          next[1] = projY;
          next[2] = projZ;
          scale = *((float *) (link + 0xC));
          next[0] = next[0] * scale;
          next[1] = next[1] * scale;
          next[2] = next[2] * scale;
          dot = PSVECDotProduct((int *) force, delta);
          scale = (*linkWeight) * dot;
          next[0] = next[0] + (delta[0] * scale);
          next[1] = next[1] + (delta[1] * scale);
          next[2] = next[2] + (delta[2] * scale);
          scale = forceMag * (*((float *) (link + 0x10)));
          basis[0] = 0.0f;
          basis[1] = 1.0f;
          basis[2] = 0.0f;
          next[0] = next[0] + (basis[0] * scale);
          next[1] = next[1] + (basis[1] * scale);
          next[2] = next[2] + (basis[2] * scale);
        }
        else
        {
          scale = *linkWeight;
          projX = force[0] * scale;
          projY = force[1] * scale;
          projZ = force[2] * scale;
          next[0] = projX;
          next[1] = projY;
          next[2] = projZ;
        }
        propagateForceAlongLinks(carBase, selected, next, boneIndex, depth + 1);
      }
      offset += 0x14;
      i++;
    }

  }
}
#pragma pop
#pragma cplusplus on
extern "C" void *getArenaMaster(void);
extern "C" int dispatchChallengeSubTask(int, int, int);
extern "C" int resetSlipRecord(int);
#pragma cplusplus reset
#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void resetTruckSlipState(void *truck) {
    /* Reset this truck's slip/skid runtime state: notify the mode master and the
     * active challenge sub-task, reinit the truck's slip record in the effect
     * manager, and clear its cached slip fields, timers and racer-property id. */
    /* The current game mode's master object (getArenaMaster); slot 0xA4 is its
     * per-truck hook, called here while the truck's slip state is cleared. */
    class ModeMaster {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
        virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(void *);
    };
    /* The truck's per-racer slot at +0x270; get() (slot 0x10) hands out the
     * racer property record whose +0x4 int is the racer property. */
    struct DeitySlot { virtual void *v0(); virtual void *v1(); virtual void *get(); };
    void *master;
    void *deitySlot;
    int racerProperty;
    int deityRaw;
    register float zero;
    register float half;
    master = (void *)getArenaMaster();
    ((ModeMaster *)master)->v39(truck);
    dispatchChallengeSubTask(0, *(int *)((char *)truck + 0x1EC), 0);
    resetSlipRecord(*(int *)((char *)truck + 0x1EC));
    zero = lbl_80561F74;
    half = lbl_80561F8C;
    *(volatile float *)((char *)truck + 0x258C) = zero;
    deityRaw = *(volatile int *)((char *)truck + 0x270);
    deitySlot = (void *)deityRaw;
    *(float *)((char *)truck + 0x2690) = half;
    *(float *)((char *)truck + 0x25BC) = zero;
    *(float *)((char *)truck + 0x26A0) = sCurrentGameTime;
    deitySlot = ((DeitySlot *)deitySlot)->get();
    racerProperty = (int)*(volatile int *)((char *)deitySlot + 4);
    zero = (float)*(volatile float *)&lbl_80561F74;
    *(int *)((char *)truck + 0x26A4) = racerProperty;
    *(float *)((char *)truck + 0x2588) = zero;
    *(float *)((char *)truck + 0x25A0) = zero;
    *(char *)((char *)truck + 0x259D) = 0;
    *(char *)((char *)truck + 0x259C) = 0;
    *(int *)((char *)truck + 0x2638) = 0;
    *(int *)((char *)truck + 0x2644) = 0;
    *(float *)((char *)truck + 0x2630) = zero;
    *(float *)((char *)truck + 0x262C) = zero;
    *(float *)((char *)truck + 0x2628) = zero;
}
#pragma cplusplus reset
#pragma scheduling on
float PSVECSquareDistance(float *, float *);         /* extern */
void *getRaceStateBlock();              /* extern */
void *getRegisteredObject(int);                             /* extern */
int appendEventRecord(int, float *, int);       /* extern */
int getArenaCarState(float, float, float, float, float, float);      /* extern */
int resetTruckCountdown(void *);                        /* extern */
void fn_8018F76C(void *, int);                   /* extern */
int forwardTwoArgsToArenaMaster(int, int);                      /* extern */
void fn_801BF2A4(void *, int, float *, void *, void *, int, void *, float, float, float); /* extern */
void Abend_Log(void *, int);                   /* extern */
extern float s_floatEpsilon;
extern float lbl_8055A460;
extern float lbl_80561F98;
extern float lbl_80561FC4;
extern float lbl_80561FD0;
extern float lbl_80561FD4;
extern float lbl_80561FEC;
extern float lbl_80561FF4;
extern float lbl_80561FF8;
extern float lbl_80561FFC;
extern float lbl_80562000;
extern float lbl_80562004;
extern float lbl_80562008;
extern float lbl_8056200C;
extern float lbl_80562010;
extern float lbl_80562014;
extern float lbl_80562018;
extern float lbl_8056201C;
extern float lbl_80562020;
extern float lbl_80562024;
extern float lbl_80562028;
extern float lbl_8056202C;
extern float lbl_80562030;
extern float lbl_80562034;
#pragma push
#pragma ppc_psq_save off
void fn_8018E3EC(char *arg0, float *arg1, void *arg2, int arg3, int arg4, int arg5, int arg_sp0) {
    extern float __fabsf(float);
extern float lbl_80561FE8;
extern float s_floatEpsilon;
extern float lbl_8055A460;
extern float lbl_80561F74;
extern float lbl_80561F88;
extern float lbl_80561F8C;
extern float lbl_80561F98;
extern float lbl_80561FC4;
extern float lbl_80561FD0;
extern float lbl_80561FD4;
extern float lbl_80561FE4;
extern float lbl_80561FEC;
extern float lbl_80561FF4;
extern float lbl_80561FF8;
extern float lbl_80561FFC;
extern float lbl_80562000;
extern float lbl_80562004;
extern float lbl_80562008;
extern float lbl_8056200C;
extern float lbl_80562010;
extern float lbl_80562014;
extern float lbl_80562018;
extern float lbl_8056201C;
extern float lbl_80562020;
extern float lbl_80562024;
extern float lbl_80562028;
extern float lbl_8056202C;
extern float lbl_80562030;
extern float lbl_80562034;

    short spEC;
    float spE0[3];
    float spDC;
    float spD8;
    float spD4;
    float spD0;
    float spCC;
    float spC8;
    volatile float spC4;
    volatile int spC0;
    volatile float spBC;
    float spB8;
    float spB4;
    float spB0;
    float spA4;
    float spA0;
    float sp9C;
    float sp98;
    float sp94;
    float sp90;
    float sp8C;
    float sp88;
    float sp84;
    float sp80;
    float sp7C;
    float sp78;
    float sp74;
    float sp70;
    float sp6C;
    float sp68;
    float sp64;
    float sp60;
    float sp5C;
    float sp58;
    float sp54;
    float sp50;
    float sp4C;
    float sp48;
    float sp44;
    float sp40;
    float sp30;
    float sp20;
    float sp1C;
    float spC;
    float *temp_r3_3;
    float *temp_r3_4;
    float *temp_r3_7;
    float temp_f0;
    float temp_f0_2;
    float temp_f0_3;
    float temp_f0_4;
    float temp_f0_5;
    float temp_f0_6;
    float temp_f0_7;
    float temp_f0_8;
    float temp_f0_9;
    float temp_f1;
    float temp_f1_10;
    float temp_f1_11;
    float temp_f1_12;
    float temp_f1_13;
    float temp_f1_2;
    float temp_f1_3;
    float temp_f1_4;
    float temp_f1_5;
    float temp_f1_6;
    float temp_f1_7;
    float temp_f1_8;
    float temp_f1_9;
    float temp_f23;
    float temp_f23_2;
    float temp_f23_3;
    float temp_f23_4;
    float temp_f24;
    float temp_f25;
    float temp_f25_2;
    float temp_f26;
    float temp_f26_2;
    float temp_f28;
    float temp_f29;
    float temp_f2;
    float temp_f2_2;
    float temp_f2_3;
    float temp_f2_4;
    float temp_f2_5;
    float temp_f2_6;
    float temp_f2_7;
    float temp_f30;
    float temp_f31;
    float temp_f3;
    float temp_f3_2;
    float temp_f3_3;
    float temp_f3_4;
    float temp_f4;
    float temp_f4_2;
    float temp_f4_3;
    float temp_f5;
    float temp_f5_2;
    float temp_f6;
    float temp_f6_2;
    float temp_f7;
    float temp_r5;
    float temp_r8;
    float var_f0;
    float var_f0_2;
    float var_f0_3;
    float var_f1;
    float var_f1_2;
    float var_f1_3;
    float var_f1_4;
    float var_f1_5;
    float var_f22;
    float var_f22_2;
    float var_f22_3;
    float var_f25;
    float var_f2;
    float var_f2_2;
    float var_f2_3;
    float var_f2_4;
    float var_f3;
    int temp_cr0_eq;
    int temp_cr0_eq_2;
    int temp_r0;
    int temp_r0_2;
    int temp_r21;
    int temp_r22;
    int temp_r3_5;
    int temp_r3_9;
    int temp_r4;
    int temp_r4_2;
    int temp_r7;
    int var_r0;
    int var_r17;
    int var_r17_2;
    int var_r19;
    int var_r19_2;
    int var_r20;
    int var_r20_2;
    int var_r20_3;
    int var_r4;
    int var_r4_2;
    unsigned char temp_r3_6;
    void **temp_r3_10;
    void **temp_r3_11;
    void *temp_r17;
    void *temp_r18;
    void *temp_r20;
    void *temp_r26;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_8;
    void *temp_r4_3;
    void *temp_r5_2;
    void *temp_r6;
    void *temp_r9;
    char *var_r18;
    void *var_r21;
    char *var_r21_2;
    char *var_r22;
    char *var_r24;

    register float divisor = *(volatile float *)((char *)arg0 + 0xD4);
    register float numerator = lbl_80561FF8;
    temp_f6 = numerator / divisor;
    temp_f5 = M2C_FIELD(arg1, float *, 0) * temp_f6;
    temp_f3 = M2C_FIELD(arg1, float *, 4) * temp_f6;
    temp_f1 = M2C_FIELD(arg1, float *, 8) * temp_f6;
    temp_f4 = M2C_FIELD(arg0, float *, 0x26F0) + temp_f5;
    temp_f2 = M2C_FIELD(arg0, float *, 0x26F4) + temp_f3;
    M2C_FIELD(arg0, float *, 0x26F0) = temp_f4;
    M2C_FIELD(arg0, float *, 0x26F4) = temp_f2;
    M2C_FIELD(arg0, float *, 0x26F8) = (float) (M2C_FIELD(arg0, float *, 0x26F8) + temp_f1);
    if (getArenaCarState(temp_f1, temp_f2, temp_f3, temp_f4, temp_f5, temp_f6) != 0) {
        0;
        if ((__fabsf(M2C_FIELD(arg0, float *, 0x2690)) <= s_floatEpsilon) && (((M2C_FIELD(arg0, float *, 0x4C) < lbl_80561F74) && (arg5 != 0x6D)) || (arg5 == 0x3E7))) {
            resetTruckSlipState(arg0);
        }
        if (arg5 == 0x73) {
            var_r4 = 1;
            if (((int) M2C_FIELD(arg0, unsigned char *, 0x25C8) == 0) && (M2C_FIELD(arg0, float *, 0x25BC) <= s_floatEpsilon)) {
                var_r4 = 0;
            }
            if (var_r4 == 0) {
                goto block_11;
            }
        } else {
block_11:
            if (arg5 == 0x74) {
                return;
            }
            spC8 = M2C_FIELD(arg1, float *, 0);
            spCC = M2C_FIELD(arg1, float *, 4);
            spD0 = M2C_FIELD(arg1, float *, 8);
            if (arg3 != 0) {
                spC8 *= lbl_80561FC4;
                spCC *= lbl_80561FC4;
                spD0 *= lbl_80561FC4;
            }
            temp_r5 = M2C_FIELD(arg2, float *, 0);
            temp_r4 = M2C_FIELD(arg2, int *, 4);
            spBC = temp_r5;
            spC0 = temp_r4;
            spC4 = M2C_FIELD(arg2, float *, 8);
            temp_f24 = PSVECMag(&spC8);
            if (!(M2C_FIELD(getRaceStateBlock(), int *, 4) & 0x4000) && (M2C_FIELD(arg0, float *, 0x2690) < lbl_80561FFC)) {
                if (!(temp_f24 < lbl_80562000) && (sCurrentGameTime >= (lbl_80561FE8 + M2C_FIELD(arg0, float *, 0x26D8))) && ((arg4 < 0) || (M2C_FIELD(arg0, float *, 0x25BC) <= s_floatEpsilon))) {
                    spB4 = spCC;
                    var_f1 = lbl_80561F74;
                    spB0 = spC8;
                    spB8 = spD0;
                    if (var_f1 < spB4) {

                    } else {
                        var_f1 = spB4;
                    }
                    spB4 = var_f1;
                    temp_f1_2 = PSVECMag(&spB0);
                    var_f22 = temp_f1_2;
                    if (arg4 >= 0) {
                        var_f22 = temp_f1_2 * lbl_80561F98;
                        if (((int) M2C_FIELD(arg0, int *, 0x1F0) != 0x50) && (M2C_FIELD(arg0, float *, 0x25BC) <= s_floatEpsilon) && ((M2C_FIELD(getRegisteredObject(arg4), float *, 0x25BC) > s_floatEpsilon) || (var_f22 > lbl_80562004)) && (M2C_FIELD(getRegisteredObject(arg4), float *, 0x25D4) > M2C_FIELD(arg0, float *, 0x25D4))) {
                            resetTruckCountdown(arg0);
                        }
                    } else if (arg5 == 0x73) {
                        var_f22 = temp_f1_2 * lbl_8055A460;
                    }
                    if ((((arg4 >= 0) && (M2C_FIELD(getRegisteredObject(arg4), float *, 0x25BC) > s_floatEpsilon)) || (!(var_f22 < lbl_80562008) && ((arg4 >= 0) || !(M2C_FIELD(arg0, float *, 0x25D4) < lbl_8056200C) || !(var_f22 < lbl_80562010)))) && (((unsigned int) (M2C_FIELD(getRaceStateBlock(), int *, 4) + 0xFFE80000) != 0x304U) || ((int) M2C_FIELD(arg0, int *, 0x1F0) != 0x50) || (arg4 < 0))) {
                        resetTruckSlipState(arg0);
                        goto block_43;
                    }
                }
            } else {
block_43:
                var_r18 = (char *)arg0 + 0xC;
                var_f25 = lbl_80562014;
                var_r21 = 0;
                spA4 = lbl_80561F74;
                temp_f26 = lbl_80562018;
                var_r19 = 1;
                spC = lbl_80561F74;
                var_r17 = 0x34;
                temp_f23 = lbl_8056201C;
                sp1C = lbl_80561F74;
loop_49:
                if (var_r19 < (int) M2C_FIELD(arg0, int *, 0x5F8)) {
                    temp_r3 = M2C_FIELD(arg0, char **, 0x26C) + var_r17;
                    temp_r20 = (char *)temp_r3 + 4;
                    if ((int) M2C_FIELD(temp_r3, unsigned char *, 0x34) == 0) {
                        sp98 = M2C_FIELD(temp_r20, float *, 0x1C) + (M2C_FIELD(var_r18, float *, 0x5FC) * temp_f26);
                        sp9C = M2C_FIELD(temp_r20, float *, 0x20) + (M2C_FIELD(var_r18, float *, 0x600) * temp_f26);
                        temp_f1_3 = M2C_FIELD(var_r18, float *, 0x604) * temp_f26;
                        spA0 = M2C_FIELD(temp_r20, float *, 0x24) + temp_f1_3;
                        temp_f1_4 = PSVECSquareDistance(&sp98, (float *)&spBC);
                        if ((temp_f1_4 < temp_f23) && (temp_f1_4 < var_f25)) {
                            var_f25 = temp_f1_4;
                            var_r21 = temp_r20;
                            sp20 = sp98;
                            sp30 = sp9C;
                            sp40 = spA0;
                        }
                    }
                    var_r17 += 0x34;
                    var_r18 += 0xC;
                    var_r19 += 1;
                    goto loop_49;
                }
                if (var_r21 != 0) {
                    temp_r4_2 = M2C_FIELD(var_r21, int *, 0);
                    temp_r9 = (char *)arg0 + (temp_r4_2 * 0xC);
                    temp_r8 = M2C_FIELD(temp_r9, float *, 0x600);
                    sp8C = M2C_FIELD(temp_r9, float *, 0x5FC);
                    sp90 = temp_r8;
                    sp94 = M2C_FIELD(temp_r9, float *, 0x604);
                    propagateForceAlongLinks(arg0, temp_r4_2, &spC8, -1, 0);
                    temp_f2_2 = spC8 * lbl_80561FC4;
                    temp_f1_5 = spCC * lbl_80561FC4;
                    sp80 = temp_f2_2;
                    sp84 = temp_f1_5;
                    sp88 = spD0 * lbl_80561FC4;
                    PSVECNormalize(&sp80, &sp80);
                    temp_r5_2 = (char *)arg0 + (M2C_FIELD(var_r21, int *, 0) * 0xC);
                    sp74 = sp8C - M2C_FIELD(temp_r5_2, float *, 0x5FC);
                    sp78 = sp90 - M2C_FIELD(temp_r5_2, float *, 0x600);
                    sp7C = sp94 - M2C_FIELD(temp_r5_2, float *, 0x604);
                    var_r20 = 1;
                    temp_f23_2 = (float) fabs(PSVECDotProduct((int *)(&sp80), &sp74));
                    temp_r3_2 = (char *)arg0 + (M2C_FIELD(var_r21, int *, 0) * 0xC);
                    var_r19_2 = 0x34;
                    temp_f4_2 = M2C_FIELD(var_r21, float *, 0x1C) + M2C_FIELD(temp_r3_2, float *, 0x5FC);
                    temp_f2_3 = M2C_FIELD(var_r21, float *, 0x20) + M2C_FIELD(temp_r3_2, float *, 0x600);
                    temp_f0 = M2C_FIELD(var_r21, float *, 0x24) + M2C_FIELD(temp_r3_2, float *, 0x604);
                    temp_f29 = lbl_80561FD4;
                    sp68 = temp_f4_2;
                    sp6C = temp_f2_3;
                    sp70 = temp_f0;
                    temp_f30 = lbl_80561FD0;
                    temp_f31 = lbl_80561F88;
                    temp_f28 = lbl_80561F74;
loop_80:
                    if (var_r20 < (int) M2C_FIELD(arg0, int *, 0x5F8)) {
                        temp_r18 = M2C_FIELD(arg0, char **, 0x26C) + var_r19_2;
                        temp_r17 = (char *)arg0 + (M2C_FIELD(temp_r18, int *, 4) * 0xC);
                        temp_f5_2 = M2C_FIELD(temp_r18, float *, 0x20) + M2C_FIELD(temp_r17, float *, 0x5FC);
                        temp_f4_3 = M2C_FIELD(temp_r18, float *, 0x24) + M2C_FIELD(temp_r17, float *, 0x600);
                        temp_f3_2 = M2C_FIELD(temp_r18, float *, 0x28) + M2C_FIELD(temp_r17, float *, 0x604);
                        temp_f2_4 = temp_f5_2 - (float) temp_f4_2;
                        temp_f1_6 = temp_f4_3 - (float) temp_f2_3;
                        sp5C = temp_f5_2;
                        sp60 = temp_f4_3;
                        sp64 = temp_f3_2;
                        sp50 = temp_f2_4;
                        sp54 = temp_f1_6;
                        sp58 = temp_f3_2 - (float) temp_f0;
                        temp_f1_7 = PSVECDotProduct((int *)(&sp80), &sp50);
                        if (temp_f1_7 < temp_f23_2) {
                            var_f22_2 = temp_f1_7;
                        } else {
                            var_f22_2 = temp_f23_2;
                        }
                        if (var_f22_2 > temp_f28) {
                            var_f1_2 = PSVECDotProduct((int *)(&sp50), &sp50);
                            if (temp_f29 > var_f1_2) {
                                var_f1_2 = temp_f29;
                            }
                            var_f3 = temp_f30 / var_f1_2;
                            if (temp_f31 < var_f3) {
                                var_f3 = temp_f31;
                            }
                            temp_f3_3 = -var_f22_2 * var_f3;
                            temp_f2_5 = M2C_FIELD(temp_r17, float *, 0x5FC) + (sp80 * temp_f3_3);
                            M2C_FIELD(temp_r17, float *, 0x5FC) = temp_f2_5;
                            M2C_FIELD(temp_r17, float *, 0x600) = (float) (M2C_FIELD(temp_r17, float *, 0x600) + (sp84 * temp_f3_3));
                            M2C_FIELD(temp_r17, float *, 0x604) = (float) (M2C_FIELD(temp_r17, float *, 0x604) + (sp88 * temp_f3_3));
                            var_f1_3 = M2C_FIELD(temp_r18, float *, 0x14);
                            temp_f0_2 = M2C_FIELD(temp_r18, float *, 8);
                            if (var_f1_3 < temp_f2_5) {

                            } else {
                                var_f1_3 = temp_f2_5;
                            }
                            if (var_f1_3 > temp_f0_2) {

                            } else {
                                var_f1_3 = temp_f0_2;
                            }
                            M2C_FIELD(temp_r17, float *, 0x5FC) = var_f1_3;
                            var_f2 = M2C_FIELD(temp_r18, float *, 0x18);
                            temp_f0_3 = M2C_FIELD(temp_r17, float *, 0x600);
                            temp_f1_8 = M2C_FIELD(temp_r18, float *, 0xC);
                            if (var_f2 < temp_f0_3) {

                            } else {
                                var_f2 = temp_f0_3;
                            }
                            if (var_f2 > temp_f1_8) {

                            } else {
                                var_f2 = temp_f1_8;
                            }
                            M2C_FIELD(temp_r17, float *, 0x600) = var_f2;
                            var_f2_2 = M2C_FIELD(temp_r18, float *, 0x1C);
                            temp_f0_4 = M2C_FIELD(temp_r17, float *, 0x604);
                            temp_f1_9 = M2C_FIELD(temp_r18, float *, 0x10);
                            if (var_f2_2 < temp_f0_4) {

                            } else {
                                var_f2_2 = temp_f0_4;
                            }
                            if (var_f2_2 > temp_f1_9) {

                            } else {
                                var_f2_2 = temp_f1_9;
                            }
                            M2C_FIELD(temp_r17, float *, 0x604) = var_f2_2;
                        }
                        var_r19_2 += 0x34;
                        var_r20 += 1;
                        goto loop_80;
                    }
                    temp_f26_2 = lbl_80561FF4;
                    var_r22 = (char *)arg0 + 0x152C;
                    temp_f25 = lbl_80561FD0;
                    var_r21_2 = (char *)&lbl_80332758 + 0xE8;
                    temp_f23_3 = lbl_80561FE4;
                    var_r20_2 = 0;
                    do {
                        if ((((int) M2C_FIELD(var_r22, int *, 0) != 0) && ((int) M2C_FIELD(var_r22, int *, 4) > 0) && ((int) M2C_FIELD(var_r22, int *, 0x7C) == 0)) || ((int) M2C_FIELD(var_r22, int *, 0x7C) == 2)) {
                            temp_r3_3 = (float *)((char *)arg0 + (M2C_FIELD(var_r22, int *, 4) * 0xC) + 0x5FC);
                            temp_f0_5 = M2C_FIELD(var_r21_2, float *, 0x30);
                            if (PSVECDotProduct((int *)(temp_r3_3), temp_r3_3) > (temp_f0_5 * temp_f0_5)) {
                                temp_r3_4 = (float *)((char *)var_r21_2 + 0xC);
                                0;
                                if ((float) fabs(PSVECDotProduct((int *)(temp_r3_4), temp_r3_4)) != s_floatEpsilon) {
                                    if ((unsigned int) M2C_FIELD(var_r21_2, unsigned int *, 0) <= 1U) {
                                        if ((int) M2C_FIELD(var_r22, int *, 0x7C) != 2) {
                                            M2C_FIELD(var_r22, int *, 0x7C) = 2;
                                            M2C_FIELD(var_r22, signed char *, 0x78) = 0;
                                        }
                                    } else {
                                        temp_r3_5 = randomInt(4, 0xA);
                                        if ((int) M2C_FIELD(var_r22, int *, 0x7C) == 2) {
                                            if (temp_r3_5 < 2) {
                                                M2C_FIELD(var_r22, int *, 0x7C) = 3;
                                                M2C_FIELD(var_r22, signed char *, 0x78) = 0;
                                            }
                                        } else {
                                            if (temp_r3_5 < 7) {
                                                M2C_FIELD(var_r22, int *, 0x7C) = 2;
                                            } else if (temp_r3_5 < 8) {
                                                M2C_FIELD(var_r22, int *, 0x7C) = 3;
                                            } else {
                                                M2C_FIELD(var_r22, int *, 0x7C) = 1;
                                            }
                                            M2C_FIELD(var_r22, signed char *, 0x78) = 0;
                                        }
                                        if ((int) M2C_FIELD(var_r22, int *, 0x7C) == 2) {
                                            var_f0 = M2C_FIELD(var_r22, float *, 0xC);
                                            if (var_f0 > temp_f26_2) {

                                            } else {
                                                var_f0 = temp_f26_2;
                                            }
                                            M2C_FIELD(var_r22, float *, 0xC) = var_f0;
                                            var_f0_2 = M2C_FIELD(var_r22, float *, 0x10);
                                            if (var_f0_2 > temp_f25) {

                                            } else {
                                                var_f0_2 = temp_f25;
                                            }
                                            M2C_FIELD(var_r22, float *, 0x10) = var_f0_2;
                                        }
                                    }
                                } else {
                                    M2C_FIELD(var_r22, int *, 0x7C) = 3;
                                    M2C_FIELD(var_r22, signed char *, 0x78) = 0;
                                }
                                if ((int) M2C_FIELD(var_r22, int *, 0x7C) == 3) {
                                    temp_r7 = M2C_FIELD(var_r21_2, int *, 8);
                                    temp_r4_3 = M2C_FIELD(arg0, char **, 0x26C) + (temp_r7 * 0x18);
                                    temp_r6 = (char *)temp_r4_3 + 0x2138;
                                    temp_f0_6 = M2C_FIELD(temp_r4_3, float *, 0x2138) + M2C_FIELD(temp_r4_3, float *, 0x2144);
                                    sp44 = temp_f0_6;
                                    temp_f1_10 = temp_f0_6 * temp_f23_3;
                                    temp_f0_7 = M2C_FIELD(temp_r6, float *, 4) + M2C_FIELD(temp_r6, float *, 0x10);
                                    sp48 = temp_f0_7;
                                    temp_f3_4 = M2C_FIELD(temp_r6, float *, 8);
                                    temp_f2_6 = temp_f3_4 + M2C_FIELD(temp_r6, float *, 0x14);
                                    sp48 = temp_f0_7 * temp_f23_3;
                                    sp44 = temp_f1_10;
                                    sp4C = temp_f2_6 * temp_f23_3;
                                    fn_801BF2A4(arg0, 1 << temp_r7, &sp44, temp_r6, (char *)temp_r6 + 0xC, M2C_FIELD(var_r21_2, int *, 0x34), (char *)var_r21_2 + 0x38, temp_f1_10, temp_f2_6, temp_f3_4);
                                }
                            }
                        }
                        var_r20_2 += 1;
                        var_r22 += 0x80;
                        var_r21_2 += 0x40;
                    } while (var_r20_2 < 0x11);
                    temp_f25_2 = lbl_80561FEC;
                    var_r24 = (char *)&lbl_80332758 + 0x5B0;
                    temp_f23_4 = lbl_80561F8C;
                    var_r20_3 = 0;
                    do {
                        temp_r21 = M2C_FIELD(var_r24, int *, 4);
                        temp_r26 = arg0 + temp_r21;
                        temp_r3_6 = M2C_FIELD(temp_r26, unsigned char *, 0x1E2C);
                        temp_r22 = 1 << temp_r21;
                        if ((temp_r3_6 != 0xFF) && !(M2C_FIELD(arg0, int *, 0x1E3C) & temp_r22)) {
                            temp_r3_7 = (float *)((char *)arg0 + (temp_r3_6 * 0xC) + 0x5FC);
                            temp_f0_8 = M2C_FIELD(var_r24, float *, 8);
                            if (PSVECDotProduct((int *)(temp_r3_7), temp_r3_7) > (temp_f0_8 * temp_f0_8)) {
                                M2C_FIELD(arg0, int *, 0x1E3C) = (int) (M2C_FIELD(arg0, int *, 0x1E3C) | temp_r22);
                                temp_r0 = M2C_FIELD(var_r24, int *, 0xC);
                                if (temp_r0 > 0) {
                                    M2C_FIELD(arg0, int *, 0x1E40) = (int) (M2C_FIELD(arg0, int *, 0x1E40) | (1 << temp_r0));
                                }
                                if ((temp_r21 >= 2) && (temp_r21 <= 7)) {
                                    temp_r3_8 = M2C_FIELD(arg0, char **, 0x26C) + (M2C_FIELD(temp_r26, unsigned char *, 0x1E2C) * 0x34);
                                    if (&spD4 == (float *)((char *)temp_r3_8 + 0x20)) {
                                        temp_f6_2 = M2C_FIELD(temp_r3_8, float *, 0x24);
                                        temp_f0_9 = M2C_FIELD(temp_r3_8, float *, 0x20);
                                        temp_f7 = M2C_FIELD(temp_r3_8, float *, 0x28);
                                        spD4 = (temp_f7 * M2C_FIELD(arg0, float *, 0x54)) + ((temp_f0_9 * M2C_FIELD(arg0, float *, 0x3C)) + (temp_f6_2 * M2C_FIELD(arg0, float *, 0x48)));
                                        spD8 = (temp_f7 * M2C_FIELD(arg0, float *, 0x58)) + ((temp_f0_9 * M2C_FIELD(arg0, float *, 0x40)) + (temp_f6_2 * M2C_FIELD(arg0, float *, 0x4C)));
                                        spDC = (temp_f7 * M2C_FIELD(arg0, float *, 0x5C)) + ((temp_f0_9 * M2C_FIELD(arg0, float *, 0x44)) + (temp_f6_2 * M2C_FIELD(arg0, float *, 0x50)));
                                    } else {
                                        spD4 = (M2C_FIELD(temp_r3_8, float *, 0x28) * M2C_FIELD(arg0, float *, 0x54)) + ((M2C_FIELD(temp_r3_8, float *, 0x20) * M2C_FIELD(arg0, float *, 0x3C)) + (M2C_FIELD(temp_r3_8, float *, 0x24) * M2C_FIELD(arg0, float *, 0x48)));
                                        spD8 = (M2C_FIELD(temp_r3_8, float *, 0x28) * M2C_FIELD(arg0, float *, 0x58)) + ((M2C_FIELD(temp_r3_8, float *, 0x20) * M2C_FIELD(arg0, float *, 0x40)) + (M2C_FIELD(temp_r3_8, float *, 0x24) * M2C_FIELD(arg0, float *, 0x4C)));
                                        spDC = (M2C_FIELD(temp_r3_8, float *, 0x28) * M2C_FIELD(arg0, float *, 0x5C)) + ((M2C_FIELD(temp_r3_8, float *, 0x20) * M2C_FIELD(arg0, float *, 0x44)) + (M2C_FIELD(temp_r3_8, float *, 0x24) * M2C_FIELD(arg0, float *, 0x50)));
                                    }
                                    temp_f2_7 = spD8;
                                    temp_f1_11 = spDC;
                                    spD4 += M2C_FIELD(arg0, float *, 0x60);
                                    spD8 = temp_f2_7 + M2C_FIELD(arg0, float *, 0x64);
                                    spDC = temp_f1_11 + M2C_FIELD(arg0, float *, 0x68);
                                    velocityAtPoint(arg0, spE0, &spD4, temp_f1_11, temp_f2_7);
                                    spEC = M2C_FIELD(arg0, short *, 0x6C);
                                    appendEventRecord(7, &spD4, 0x1C);
                                }
                                if ((temp_r21 >= 8) && (temp_r21 <= 0xB) && (randomInt(4, 0xA) < 5)) {
                                    fn_8018F76C(arg0, temp_r21 - 8);
                                }
                                if (temp_r21 == 0xC) {
                                    if (randomInt(4, 0xA) < 5) {
                                        M2C_FIELD(arg0, int *, 0x268C) = 6;
                                    } else {
                                        M2C_FIELD(arg0, int *, 0x268C) = 3;
                                    }
                                    if ((int) M2C_FIELD(arg0, int *, 0x15A8) != 3) {
                                        var_f0_3 = M2C_FIELD(arg0, float *, 0x1538);
                                        M2C_FIELD(arg0, int *, 0x15A8) = 2;
                                        M2C_FIELD(arg0, signed char *, 0x15A4) = 0;
                                        M2C_FIELD(arg0, float *, 0x153C) = temp_f25_2;
                                        if (var_f0_3 > temp_f23_4) {

                                        } else {
                                            var_f0_3 = temp_f23_4;
                                        }
                                        M2C_FIELD(arg0, float *, 0x1538) = var_f0_3;
                                    }
                                }
                            }
                        }
                        var_r20_3 += 1;
                        var_r24 += 0x10;
                    } while (var_r20_3 < 0xD);
                }
                var_f22_3 = M2C_FIELD(arg0, float *, 0x2690);
                if (M2C_FIELD(getRaceStateBlock(), int *, 4) & 0x4000) {
                    temp_r0_2 = M2C_FIELD(arg0, int *, 0x268C);
                    var_r17_2 = 0;
                    if (temp_r0_2 == 0) {
                        if (temp_f24 > lbl_80562020) {
                            if (arg5 != 0x70) {
                                var_f1_4 = lbl_80561FD4;
                            } else {
                                var_f1_4 = lbl_80562024;
                            }
                            var_f2_3 = lbl_80562028 * temp_f24;
                            if (var_f2_3 < var_f1_4) {

                            } else {
                                var_f2_3 = var_f1_4;
                            }
                            temp_f1_12 = M2C_FIELD(arg0, float *, 0x2690) + var_f2_3;
                            M2C_FIELD(arg0, float *, 0x2690) = temp_f1_12;
                            if ((temp_f1_12 > lbl_8056202C) || ((temp_f1_12 > lbl_80561F8C) && (var_f2_3 > lbl_80562030))) {
                                if (randomInt(4, 2) != 0) {
                                      M2C_FIELD(arg0, int *, 0x268C) = 2;
                                  } else {
                                      M2C_FIELD(arg0, int *, 0x268C) = 3;
                                  }
                                if (((int) M2C_FIELD(arg0, int *, 0x26B0) < 0) && (randomInt(4, 6) == 0)) {
                                    var_r0 = 2;
                                      if ((spC4 > lbl_80561F74) && (spBC < lbl_80561F74)) {
                                          var_r0 = 3;
                                      }
                                      M2C_FIELD(arg0, int *, 0x26B0) = var_r0;
                                }
                            }
                        }
                    } else if ((temp_r0_2 >= 1) && (temp_r0_2 <= 4)) {
                        if (temp_f24 > lbl_80562020) {
                            if (arg5 != 0x70) {
                                var_f1_5 = lbl_80561FD4;
                            } else {
                                var_f1_5 = lbl_80562024;
                            }
                            var_f2_4 = lbl_80562028 * temp_f24;
                            if (var_f2_4 < var_f1_5) {

                            } else {
                                var_f2_4 = var_f1_5;
                            }
                            temp_f1_13 = M2C_FIELD(arg0, float *, 0x2690) + var_f2_4;
                            M2C_FIELD(arg0, float *, 0x2690) = temp_f1_13;
                            if ((arg5 == 0x70) && (arg4 == (int) M2C_FIELD(arg0, int *, 0x1EC)) && (temp_f1_13 > lbl_80562034)) {
                                if (var_f22_3 > lbl_80562034) {

                                } else {
                                    var_f22_3 = lbl_80562034;
                                }
                                M2C_FIELD(arg0, float *, 0x2690) = var_f22_3;
                            }
                            if (M2C_FIELD(arg0, float *, 0x2690) > lbl_80561F88) {
                                M2C_FIELD(arg0, float *, 0x2690) = (float) lbl_80561F88;
                                temp_r3_9 = randomInt(4, 3);
                                switch (temp_r3_9) { /* irregular */
                                case 0:
                                    M2C_FIELD(arg0, int *, 0x268C) = 0xA;
                                    break;
                                case 1:
                                    M2C_FIELD(arg0, int *, 0x268C) = 0xB;
                                    break;
                                default:
                                    M2C_FIELD(arg0, int *, 0x268C) = 0xC;
                                    break;
                                }
                                if (randomInt(4, 4) == 0) {
                                    if (spC4 > lbl_80561F74) {
                                          var_r4_2 = (spBC >= lbl_80561F74) ? 1 : 0;
                                      } else {
                                          var_r4_2 = (spBC < lbl_80561F74) ? 3 : 2;
                                      }
                                      if (!(M2C_FIELD(((char *)arg0 + (var_r4_2 * 0x74)), int *, 0x241C) & 8)) {
                                        fn_8018F76C(arg0, var_r4_2);
                                    }
                                }
                                Abend_Log((char *)&lbl_80332758 + 0x6B8, M2C_FIELD(arg0, int *, 0x1EC));
                                var_r17_2 = 1;
                                forwardTwoArgsToArenaMaster(M2C_FIELD(arg0, int *, 0x1EC), arg4);
                            }
                        }
                    } else if (temp_r0_2 >= 9) {
                        temp_r3_10 = M2C_FIELD(arg0, void ***, 0x270);
                        if (M2C_FIELD(*temp_r3_10, int (**)(void **), 0x38)(temp_r3_10) == 0) {
                            Abend_Log((char *)&lbl_80332758 + 0x6CC, M2C_FIELD(arg0, int *, 0x1EC));
                            var_r17_2 = 1;
                        }
                    }
                    if (var_r17_2 != 0) {
                        temp_r3_11 = M2C_FIELD(arg0, void ***, 0x270);
                        M2C_FIELD(*temp_r3_11, int (**)(void **, int), 0x30)(temp_r3_11, arg4);
                    }
                }
                M2C_FIELD(arg0, float *, 0x269C) = (float) lbl_80561F74;
            }
        }
    }
}

void fn_8018F2C0(void *__restrict arg0, const void *__restrict arg1) {
    struct ColorByte {
        unsigned char r, g, b, a;
    };
    struct CarState {
        struct ColorByte colors[164];
        float f290;
        float f294;
        int f298;
        int f29C;
        unsigned char partFlags[17];
    };
    struct CarPart {
        unsigned char dirty;
        unsigned char pad[3];
        int state;
        unsigned char pad2[0x78];
    };
    struct Car {
        unsigned char pad0[0x5F8];
        int colorCount;
        struct { float x, y, z; } colors[162];
        struct { float x, y, z; } colorsCopy[162];
        unsigned char pad1[0x78];
        struct CarPart parts[17];
        unsigned char pad2[0x18];
        int f1E3C;
        unsigned char pad3[0x84C];
        int f268C;
        float f2690;
        float f2694;
        float f2698;
    };
    struct Car *__restrict car = (struct Car *__restrict)arg0;
    const struct CarState *__restrict state = (const struct CarState *__restrict)arg1;
    int i;
    float t;
    float f;
    float rangeMin;
    float rangeSpan;
    float byteScale;
    float fZero;
    float fOne;

    f = state->f290;
    car->f2690 = f;
    car->f2694 = f;
    car->f2698 = state->f294;
    car->f268C = state->f298;

    rangeMin = -0.508f;
    rangeSpan = 1.016f;
    byteScale = 255.0f;
    fZero = 0.0f;
    fOne = 1.0f;

    for (i = 0; i < car->colorCount; i++) {
        t = (fOne < (((float)state->colors[i].r - fZero) / byteScale)) ? fOne : (((float)state->colors[i].r - fZero) / byteScale);
        t = (t > fZero) ? t : fZero;
        car->colors[i].x = rangeMin + t * rangeSpan;

        t = (fOne < (((float)state->colors[i].g - fZero) / byteScale)) ? fOne : (((float)state->colors[i].g - fZero) / byteScale);
        t = (t > fZero) ? t : fZero;
        car->colors[i].y = rangeMin + t * rangeSpan;

        t = (fOne < (((float)state->colors[i].b - fZero) / byteScale)) ? fOne : (((float)state->colors[i].b - fZero) / byteScale);
        t = (t > fZero) ? t : fZero;
        t = rangeMin + t * rangeSpan;
        car->colors[i].z = t;

        car->colorsCopy[i].x = car->colors[i].x;
        car->colorsCopy[i].y = car->colors[i].y;
        car->colorsCopy[i].z = t;
    }

    for (i = 0; i < 17; i++) {
        car->parts[i].state = state->partFlags[i];
        car->parts[i].dirty = 0;
    }
    car->f1E3C = state->f29C;
}
extern float lbl_80561F88;
extern float lbl_80562038;
extern float lbl_8056203C;
extern float lbl_80562040;
#pragma scheduling invalid_target
/* Packs the car's render color state into the compact carstate buffer: converts every color entry's three float channels (stored in the -0.508..0.508 range) to 0..255 bytes, then stores the 17 body-part color indices and the part-update bitmask. */
void packCarColorState(void *car, void *state) {
    f32 __repair_pin_0;
    unsigned char *carBytes;
    unsigned char *out;
    float channel;
    int i;
    float roundBias;
    float byteScale;
    float fZero;
    float rangeSpan;
    float rangeMin;
    float fOne;

    fOne = 1.0f;
    fZero = 0.0f;
    rangeMin = -0.508f;
    rangeSpan = 1.016f;
    byteScale = 255.0f;
    roundBias = 0.5f;

    carBytes = (unsigned char *)car;
    out = (unsigned char *)state;
    *(float *)(out + 0x290) = *(float *)(carBytes + 0x2690);
    *(float *)(out + 0x294) = *(float *)(carBytes + 0x2698);
    *(int *)(out + 0x298) = *(int *)(carBytes + 0x268C);

    for (i = 0; i < *(int *)((unsigned char *)car + 0x5F8); i++) {
        channel = (*(float *)(carBytes + 0x5FC) - rangeMin) / rangeSpan;
        channel = (fOne < channel) ? fOne : channel;
        channel = (channel > fZero) ? channel : fZero;
        out[0] = (unsigned char)(int)(roundBias + (fZero + channel * byteScale));

        channel = (*(float *)(carBytes + 0x600) - rangeMin) / rangeSpan;
        channel = (fOne < channel) ? fOne : channel;
        channel = (channel > fZero) ? channel : fZero;
        out[1] = (unsigned char)(int)(roundBias + (fZero + channel * byteScale));

        channel = (*(float *)(carBytes + 0x604) - rangeMin) / rangeSpan;
        channel = (fOne < channel) ? fOne : channel;
        channel = (channel > fZero) ? channel : fZero;
        out[2] = (unsigned char)(int)(roundBias + (fZero + channel * byteScale));

        carBytes += 0xC;
        out += 4;
    }

    out = (unsigned char *)state;
    *(unsigned char *)(out + 0x2A0) = *(int *)((unsigned char *)car + 0x15A8);
    *(unsigned char *)(out + 0x2A1) = *(int *)((unsigned char *)car + 0x1628);
    *(unsigned char *)(out + 0x2A2) = *(int *)((unsigned char *)car + 0x16A8);
    *(unsigned char *)(out + 0x2A3) = *(int *)((unsigned char *)car + 0x1728);
    *(unsigned char *)(out + 0x2A4) = *(int *)((unsigned char *)car + 0x17A8);
    *(unsigned char *)(out + 0x2A5) = *(int *)((unsigned char *)car + 0x1828);
    *(unsigned char *)(out + 0x2A6) = *(int *)((unsigned char *)car + 0x18A8);
    *(unsigned char *)(out + 0x2A7) = *(int *)((unsigned char *)car + 0x1928);
    *(unsigned char *)(out + 0x2A8) = *(int *)((unsigned char *)car + 0x19A8);
    *(unsigned char *)(out + 0x2A9) = *(int *)((unsigned char *)car + 0x1A28);
    *(unsigned char *)(out + 0x2AA) = *(int *)((unsigned char *)car + 0x1AA8);
    *(unsigned char *)(out + 0x2AB) = *(int *)((unsigned char *)car + 0x1B28);
    *(unsigned char *)(out + 0x2AC) = *(int *)((unsigned char *)car + 0x1BA8);
    *(unsigned char *)(out + 0x2AD) = *(int *)((unsigned char *)car + 0x1C28);
    *(unsigned char *)(out + 0x2AE) = *(int *)((unsigned char *)car + 0x1CA8);
    *(unsigned char *)(out + 0x2AF) = *(int *)((unsigned char *)car + 0x1D28);
    *(unsigned char *)(out + 0x2B0) = *(int *)((unsigned char *)car + 0x1DA8);
    *(int *)(out + 0x29C) = *(int *)((unsigned char *)car + 0x1E3C);
}
#pragma scheduling on
void resetSceneLights(void *sceneState) {
    int slotsLeft;
    float rangeScale;
    float zero;
    char *lightDef;
    char *lightSlot;

    slotsLeft = 0x11;
    zero = lbl_80561F74;
    lightDef = (char *)&gBodyPartDefs;
    lightSlot = (char *)sceneState + 0x152C;
    rangeScale = lbl_80562050;
    for (; slotsLeft != 0; slotsLeft--) {
        if (*(int *)lightSlot != 0 && *(int *)(lightSlot + 0x7C) == 0 &&
            (unsigned int)(*(int *)lightDef - 0xE) <= 2U) {
            *(int *)(lightSlot + 0x7C) = 4;
            *(char *)(lightSlot + 0x78) = 0;
            *(float *)(lightSlot + 0xC) = zero;
            *(float *)(lightSlot + 0x10) = *(float *)(lightSlot + 0x14) / rangeScale;
        }
        lightDef += 0x40;
        lightSlot += 0x80;
    }
}

#pragma push
#pragma scheduling 603
#pragma cplusplus on
extern "C" void getCCRecordBase(int, int *);
extern "C" void updateCurrentEffectSlot(int, int, int, int, int);
extern "C" float lbl_80562054;
extern "C" float lbl_80561F98;
extern "C" float lbl_80561F74;
extern "C" float lbl_80561F9C;
extern "C" char lbl_80332E40[];
extern "C" void fn_8018F76C(void *arg0, int arg1) {
    struct Vec3 {
        float x, y, z;
        Vec3() {}
        Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
        void storeTo(float *dst) const { dst[0] = x; dst[1] = y; dst[2] = z; }
    };
    struct Vec4 {
        float x, y, z, w;
        Vec4() {}
        Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
        Vec4 &operator=(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
    };
    struct CarRecord {
        unsigned char pad0[0x70];
        Vec4 wheelRadii;
    };
    struct F3 {
        float v[3];
    };
    struct Transform {
        F3 r0;
        F3 r1;
        F3 r2;
        float pos[3];
    };
    struct RawVec3 {
        int x, y, z;
    };
    char *base = (char *)arg0;
    char *state = base + arg1 * 0x74;
    if (*(int *)(state + 0x241C) & 8)
        ((void (*)(const char *, ...))Abend_Log)(lbl_80332E40, arg1, *(int *)(base + 0x1EC));
    Transform xform;
    float radii[4];
    float vel[3];
    float out[3];
    int itmp[4];
    CarRecord *p;
    int raw0c;
    float raw08;
    getCCRecordBase(*(int *)(base + 0x1EC), (int *)&p);
    CarRecord *rec = p;
    int *qi = (int *)&rec->wheelRadii;
    itmp[3] = qi[3];
    raw08 = ((float *)itmp)[3];
    *(RawVec3 *)&itmp[0] = *(RawVec3 *)&qi[0];
    raw0c = *(int *)&raw08;
    Vec3(((float *)itmp)[0], ((float *)itmp)[1], ((float *)itmp)[2]).storeTo(radii);
    radii[3] = *(float *)&raw0c;
    radii[arg1] *= 0.15f;
    Vec4 v4(radii[0], radii[1], radii[2], radii[3]);
    rec->wheelRadii = v4;
    xform.r0 = *(F3 *)(base + 0x3C);
    xform.r1 = *(F3 *)(base + 0x48);
    xform.r2 = *(F3 *)(base + 0x54);
    xform.pos[0] = *(float *)(state + 0x23D0);
    xform.pos[1] = *(float *)(state + 0x23D4);
    xform.pos[2] = *(float *)(state + 0x23D8);
    xform.pos[0] += 0.3f * xform.r1.v[0];
    xform.pos[1] += 0.3f * xform.r1.v[1];
    xform.pos[2] += 0.3f * xform.r1.v[2];
    ((void (*)(void *, float *, float *))velocityAtPoint)(arg0, vel, xform.pos);
    float val = *(float *)(state + 0x23AC);
    if ((float)__fabs((double)val) < 5.0f) {
        float k;
        if (val > 0.0f) {
            k = 0.0f;
        }
        k = *(float *)(state + 0x23AC);
        out[0] = xform.r0.v[0] * k;
        out[1] = xform.r0.v[1] * k;
        out[2] = xform.r0.v[2] * k;
        out[0] += *(float *)(base + 0x124);
        out[1] += *(float *)(base + 0x128);
        out[2] += *(float *)(base + 0x12C);
        updateCurrentEffectSlot(*(int *)(base + 0x1EC), arg1, (int)&xform, (int)vel, (int)out);
    }
    *(int *)(state + 0x241C) |= 8;
}
#pragma cplusplus off
#pragma pop
extern void fn_801BF2A4(void *, int, float *, void *, void *, int, void *, float, float, float);
extern float lbl_80561FE4;
#pragma push
#pragma use_lmw_stmw off
/* For each of the 17 scene light slots that is active and waiting (status 0 or
 * 2), build a light from the matching 0x40-byte definition in gBodyPartDefs:
 * the scaled midpoint of its two position vectors, plus the attached data and
 * pool index, is handed to fn_801BF2A4, then the slot is marked done. */
/* For each of the 17 scene light slots that is active and waiting (status 0 or 2), builds a light from its 0x40-byte definition: the scaled midpoint of its two position vectors plus the attached data goes to fn_801BF2A4, then the slot is marked done. */ void buildSceneLights(void *sceneState) {
    unsigned char *base = (unsigned char *)sceneState;
    char *lightSlot = (char *)sceneState + 0x152C;
    char *lightDef = (char *)&gBodyPartDefs;
    float scale = lbl_80561FE4;
    int i = 0;
    int one = 1;
    int three = 3;
    int zero = 0;
    do {
        if ((*(int *)lightSlot != 0 && *(int *)(lightSlot + 4) > 0 &&
             *(volatile int *)(lightSlot + 0x7C) == 0) ||
             *(volatile int *)(lightSlot + 0x7C) == 2) {
                int rowIndex = *(int *)(lightDef + 8);
                char *entryBase = *(char **)(base + 0x26C) + rowIndex * 0x18;
                int dataCount = *(int *)(lightDef + 0x34);
                float *lightPos = (float *)(entryBase + 0x2138);
                float midpoint[3];
                midpoint[0] = *(float *)(entryBase + 0x2138) + *(float *)(entryBase + 0x2144);
                midpoint[1] = lightPos[1] + lightPos[4];
                midpoint[2] = lightPos[2] + lightPos[5];
                midpoint[0] *= scale;
                midpoint[1] *= scale;
                midpoint[2] *= scale;
                ((void (*)(void *, int, float *, void *, void *, int, void *))fn_801BF2A4)(sceneState, one << rowIndex, midpoint, lightPos, (char *)lightPos + 0xC, dataCount, lightDef + 0x38);
                *(int *)(lightSlot + 0x7C) = three;
                *(char *)(lightSlot + 0x78) = zero;
        }
        i++;
        lightSlot += 0x80;
        lightDef += 0x40;
    } while (i < 0x11);
}
#pragma pop
extern float lbl_80561F74;
extern float lbl_80562050;
extern float lbl_80561F8C;
extern float sCurrentGameTime;
extern float kMaxSearchDistance;
int dispatchChallengeSubTask(int, int, int);
int resetSlipRecord(int);
float PSQUATMultiply(void *, void *);

