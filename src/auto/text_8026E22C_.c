#include "types.h"
#include "revolution/MTX/vec.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern const f32 sdata2Zero;
extern const f32 sdata2One;
extern const f32 floatEpsilonConst;
extern f32 lbl_80563E28;
extern double mslSqrt(double);
extern void slerpQuat(float *, float *, float *, float);

static inline void mtx_to_quat(float m[3][3], float *q) {
    register float *dst asm("r31");
    float sum = m[0][0] + m[1][1] + m[2][2];
    float sn, inv, q3, q0, q1, q2;
    int i, j, k;
    if (sum > sdata2Zero) {
        sn = (float)mslSqrt(sdata2One + sum);
        inv = lbl_80563E28 / sn;
        q3 = lbl_80563E28 * sn;
        q0 = inv * (m[1][2] - m[2][1]);
        q1 = inv * (m[2][0] - m[0][2]);
        q2 = inv * (m[0][1] - m[1][0]);
        q[3] = q3; q[0] = q0; q[1] = q1; q[2] = q2;
    } else {
        dst = q;
        i = 0;
        if (m[1][1] > m[0][0]) i = 1;
        if (m[2][2] > m[i][i]) i = 2;
        j = (i + 1) % 3;
        k = (j + 1) % 3;
        sn = (float)mslSqrt(sdata2One + (m[i][i] - (m[j][j] + m[k][k])));
        inv = lbl_80563E28 / sn;
        q3 = lbl_80563E28 * sn;
        q0 = inv * (m[j][k] - m[k][j]);
        q1 = inv * (m[i][j] + m[j][i]);
        q2 = inv * (m[i][k] + m[k][i]);
        dst[i] = q3; dst[3] = q0; dst[j] = q1; dst[k] = q2;
    }
}
extern float __fabsf(float);
extern double fabs(double);
extern double __fabs(double);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void blendCameraTransforms(float *out, const float *a, const float *b, float t) {
    float q[4], av[4], bv[4];
    mtx_to_quat((float (*)[3])a, av);
    mtx_to_quat((float (*)[3])b, bv);
    slerpQuat(q, av, bv, t);
    {
        float x = q[0], y = q[1], z = q[2], w = q[3];
        float xx = x * (2 * x), yy = y * (2 * y), zz = z * (2 * z);
        float xy = x * (2 * y), xz = x * (2 * z), yz = y * (2 * z);
        float wx = w * (2 * x), wy = w * (2 * y), wz = w * (2 * z);
        out[0] = 1.0f - (yy + zz);
        out[4] = 1.0f - (xx + zz);
        out[8] = 1.0f - (xx + yy);
        out[1] = xy + wz; out[3] = xy - wz;
        out[2] = xz - wy; out[6] = xz + wy;
        out[5] = yz - wx; out[7] = yz + wx;
        out[9] = a[9] + t * (b[9] - a[9]);
        out[10] = a[10] + t * (b[10] - a[10]);
        out[11] = a[11] + t * (b[11] - a[11]);
    }
}
#pragma pop

void buildLookAtMatrixCore(f32* arg0, f32* __restrict arg1, f32* __restrict arg2, f32* arg3) {
    volatile f32 delta[3];
    f32 z[3];
    f32 y[3];
    f32 x[3];
    f32* matrix = arg0;
    f32 x0, x1, x2, z0, z1, z2;
    f32 one, zero;
    f32 dy, dx;
    f32 qz, qy, qx;
    f32 pz, py, px;
    f32 dz;
    f32 temp;

    px = arg1[0];
    qx = arg2[0];
    py = arg1[1];
    temp = qx - px;
    dx = temp;
    pz = arg1[2];
    qy = arg2[1];
    qz = arg2[2];
    dy = qy - py;
    dz = qz - pz;
    arg0[11] = pz;
    arg0[10] = py;
    delta[1] = dy;
    delta[0] = dx;
    delta[2] = dz;
    one = sdata2One;

    arg0[9] = px;
    matrix[0] = one;
    zero = sdata2Zero;
    matrix[1] = zero;
    matrix[2] = zero;
    matrix[3] = zero;
    matrix[4] = one;
    matrix[5] = zero;
    matrix[6] = zero;
    matrix[7] = zero;
    matrix[8] = one;

    if (PSVECDotProduct((Vec*)delta, (Vec*)delta) < sdata2One) {
        return;
    }
    if ((f32)__fabs((double)delta[0]) < floatEpsilonConst) {
        if ((f32)__fabs((double)delta[2]) < floatEpsilonConst) {
            return;
        }
    }
    matrix[6] = delta[0];
    matrix[7] = delta[1];
    matrix[8] = delta[2];
    PSVECCrossProduct((Vec*)arg3, (Vec*)&matrix[6], (Vec*)matrix);
    PSVECCrossProduct((Vec*)&matrix[6], (Vec*)matrix, (Vec*)&matrix[3]);
    x2 = matrix[2]; x1 = matrix[1]; x0 = matrix[0];
    x[0] = x0; x[1] = x1; x[2] = x2;
    z2 = matrix[8]; z1 = matrix[7]; z0 = matrix[6];
    z[0] = z0; z[1] = z1; z[2] = z2;
    PSVECCrossProduct((Vec*)z, (Vec*)x, (Vec*)y);
    PSVECNormalize((Vec*)x, (Vec*)x);
    PSVECNormalize((Vec*)y, (Vec*)y);
    PSVECCrossProduct((Vec*)x, (Vec*)y, (Vec*)z);
    matrix[0] = x[0]; matrix[1] = x[1]; matrix[2] = x[2];
    matrix[3] = y[0]; matrix[4] = y[1]; matrix[5] = y[2];
    matrix[6] = z[0]; matrix[7] = z[1]; matrix[8] = z[2];
}

/* Build a look-at orientation matrix inside the object at offset +0x58 (22 floats in), pointing from eye to target with the given up vector. */ void buildLookAtMatrix(f32* eye, f32* target, f32* matrixBase, f32* up) {
    /* Build the look-at orientation matrix at obj+0x58 (22 floats in), pointing from `from` to `to` with `up`. */
    buildLookAtMatrixCore(matrixBase + 22, eye, target, up);
}

#pragma scheduling on
