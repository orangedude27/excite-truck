// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

// This file's float constants, all in .sdata2 (read_data shows their values).
extern f32 sSmoothOne;  //  1.0f
extern f32 sSmoothZero;  //  0.0f
extern f32 lbl_805615C0;  //  0.5f
extern f32 sSmoothThree;  //  3.0f
extern f32 sSmoothNegOne;  // -1.0f
extern f32 sSmoothNegTwo;  // -2.0f

extern double cos(double);
extern double sin(double);
extern float dotProduct3(float, float, float, float, float, float);
#define D6(a, b, c, d, e, f) dotProduct3(a, b, c, d, e, f)
static f32 *volatile g_alias_probe;
#define M33CAT(a, b, ab)                                                   \
    { f32 *M33A = (a); f32 *M33B = (b); f32 *M33R = (ab);                  \
    if (M33R == M33B || M33R == M33A) {                                    \
        f32 t0 = D6((a)[0], (b)[0], (a)[3], (b)[1], (a)[6], (b)[2]);       \
        f32 t3 = D6((a)[0], (b)[3], (a)[3], (b)[4], (a)[6], (b)[5]);       \
        f32 t6 = D6((a)[0], (b)[6], (a)[3], (b)[7], (a)[6], (b)[8]);       \
        f32 t1 = D6((a)[1], (b)[0], (a)[4], (b)[1], (a)[7], (b)[2]);       \
        f32 t4 = D6((a)[1], (b)[3], (a)[4], (b)[4], (a)[7], (b)[5]);       \
        f32 t7 = D6((a)[1], (b)[6], (a)[4], (b)[7], (a)[7], (b)[8]);       \
        f32 t2 = D6((a)[2], (b)[0], (a)[5], (b)[1], (a)[8], (b)[2]);       \
        f32 t5 = D6((a)[2], (b)[3], (a)[5], (b)[4], (a)[8], (b)[5]);       \
        f32 t8 = D6((a)[2], (b)[6], (a)[5], (b)[7], (a)[8], (b)[8]);       \
        (ab)[0] = t0; (ab)[3] = t3; (ab)[6] = t6;                          \
        (ab)[1] = t1; (ab)[4] = t4; (ab)[7] = t7;                          \
        (ab)[2] = t2; (ab)[5] = t5; (ab)[8] = t8;                          \
    } else {                                                               \
        (ab)[0] = D6((a)[0], (b)[0], (a)[3], (b)[1], (a)[6], (b)[2]);      \
        (ab)[3] = D6((ab)[0], (b)[3], (a)[3], (b)[4], (a)[6], (b)[5]);     \
        (ab)[6] = D6((ab)[0], (b)[6], (ab)[3], (b)[7], (a)[6], (b)[8]);    \
        (ab)[1] = D6((a)[1], (b)[0], (a)[4], (b)[1], (a)[7], (b)[2]);      \
        (ab)[4] = D6((ab)[1], (b)[3], (a)[4], (b)[4], (a)[7], (b)[5]);     \
        (ab)[7] = D6((ab)[1], (b)[6], (ab)[4], (b)[7], (a)[7], (b)[8]);    \
        (ab)[2] = D6((a)[2], (b)[0], (a)[5], (b)[1], (a)[8], (b)[2]);      \
        (ab)[5] = D6((ab)[2], (b)[3], (a)[5], (b)[4], (a)[8], (b)[5]);     \
        (ab)[8] = D6((ab)[2], (b)[6], (ab)[5], (b)[7], (a)[8], (b)[8]);    \
    } }

static inline void M33Cat(f32 *a, f32 *b, f32 *ab) {
    M33CAT(a, b, ab)
}

extern void gRingChallengeBaseVtbl(void);
/* Install the shared base-class vtable at the head of a freshly allocated
 * RingChallenge object; the derived class then overwrites it with its own. */
void installBaseVtable(void **object) {
    *object = (void *)gRingChallengeBaseVtbl;
}

/* Dot product of two 3D vectors: (ax,ay,az) . (bx,by,bz). */
/* Dot product of two 3D vectors: ax*bx + ay*by + az*bz (terms summed in this order to match the original schedule). */ float dotProduct3(float ax, float bx, float ay, float by, float az, float bz) {
    return (az * bz) + ((ax * bx) + (ay * by));
}

#pragma push
#pragma processor 750
#pragma opt_propagation off
void rotateMatrixByEuler(f32 *m, f32 ax, f32 ay, f32 az)
{
  f32 b[9];
  f32 new_var;
  f32 *bp;
  f32 c;
  f32 s;
  c = cos(ax);
  s = sin(ax);
  {
    m[0] = c;
    m[1] = 0.0f;
    bp = b;
    m[3] = 0.0f;
    m[2] = -s;
    m[4] = 1.0f;
    m[5] = 0.0f;
    m[6] = s;
    m[7] = 0.0f;
    m[8] = c;
  }
  c = cos(ay);
  s = sin(ay);
  {
    f32 z = sSmoothZero;
    f32 o = sSmoothOne;
    bp[1] = z;
    bp[0] = o;
    bp[2] = z;
    bp[3] = z;
    new_var = c;
    bp[4] = new_var;
    bp[5] = s;
    bp[6] = z;
    bp[7] = -s;
    bp[8] = c;
  }
  M33Cat(m, bp, m);
  bp = b;
  c = cos(az);
  s = sin(az);
  {
    f32 z = sSmoothZero;
    f32 o = sSmoothOne;
    bp[0] = c;
    bp[1] = s;
    bp[2] = z;
    bp[3] = -s;
    bp[4] = c;
    bp[5] = z;
    bp[6] = z;
    bp[7] = z;
    bp[8] = sSmoothOne;
  }
  M33Cat(m, bp, m);
}
#pragma opt_propagation reset
#pragma pop

void setLightAttenuation(void *attn, f32 aa, f32 ab, f32 ac) {
    /* Store the three light distance-attenuation coefficients into a 12-byte
     * attenuation triple. */
    struct Attn {
        f32 aa;
        f32 ab;
        f32 ac;
    };
    ((struct Attn *)attn)->aa = aa;
    ((struct Attn *)attn)->ab = ab;
    ((struct Attn *)attn)->ac = ac;
}

#pragma push
#pragma scheduling full
/* Copy a 3x4 (48-byte) transform matrix from src into dst; used for camera/world matrices before transformPoint. */ void mat3x4Copy(int *dst, const int *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
}
#pragma pop
/* Odd smoothstep: clamps x to [-1,1] and returns sign(x) * (3x^2 - 2x^3), the
 * S-curve that eases a signed blend factor between -1 and 1.  Callers hand the
 * result to lerpBySignedFactor(), which lerps between two values by it.
 * (The curve is built as x*(-2x^2) +/- 3x^2 so both halves share one shape.) */
f32 smoothStepSigned(f32 x) {
    f32 sq, cu; /* 3x^2 and -2x^2, built up below */
    if (x < sSmoothNegOne) return sSmoothNegOne;
    if (x > sSmoothOne) return sSmoothOne;
    if (x > sSmoothZero) {
        sq = sSmoothThree;
        cu = sSmoothNegTwo;
        cu *= x;
        sq *= x;
        cu *= x;
        sq *= x;
        x *= cu;
        return x + sq;
    }
    sq = sSmoothThree;
    cu = sSmoothNegTwo;
    cu *= x;
    sq *= x;
    cu *= x;
    sq *= x;
    x *= cu;
    return x - sq;
}

/* Reset a voice object's state: set the +0x4A flag and clear the +0x4C flag. */ void resetVoiceState(void *voice) {
    // Set the sound voice's flag at +0x4A and clear the one at +0x4C.
    ((u8 *)voice)[0x4A] = 1;
    ((u8 *)voice)[0x4C] = 0;
}

/* Pack four byte components into a 32-bit RGBA color word (red high byte, alpha low byte). */ unsigned int packRGBAColor(unsigned int r, unsigned int g, unsigned int b, unsigned int a) {
    /* Pack four byte components into a 32-bit RGBA color word (red in the high byte, alpha in the low byte). */
    unsigned int lowBytes = (a & 0xFF) | ((b << 8) & 0xFF00);
    unsigned int highBytes = (r << 24) | ((g << 16) & 0xFF0000);
    return lowBytes | highBytes;
}
#pragma scheduling on
/* Linear interpolation: blend from a to b by factor t (a + t*(b-a)). */
/* Linear interpolation: blend from a to b by factor t as a + t*(b - a). */ float lerpFloat(float a, float b, float t) {
    return a + (t * (b - a));
}

extern f32 lbl_805615C0;
#pragma push
#pragma scheduling on
/* Round a float to the nearest integer, halves away from zero: bias by 0.5 in
 * the sign's direction, then truncate toward zero. */
/* Round a float to the nearest integer, halves away from zero, via a 0.5 bias and truncation. */ s32 roundHalfAwayFromZero(f32 value) {
    f32 biased;
    if (value < 0.0f) {
        biased = value - 0.5f;
    } else {
        biased = 0.5f + value;
    }
    return (s32)biased;
}
#pragma pop
/* Return the square of value. */
/* Return the square of value. */ f32 squareFloat(f32 value) {
    return value * value;
}

/* Transforms a 3-component vector by a 4x4 float matrix: subtracts the
   matrix's +9..+11 column from the vector, then multiplies out[i] = sum of
   vec[j] * m[i][j] across j (interleaved by the scheduler for the target). */
void transformVecByMatrix(float *out, float *vec, float (*m)[4])
{
  float x = vec[0] - m[2][1];
  float y = vec[1] - m[2][2];
  float a0 = x * m[0][0];
  float b0 = y * m[0][1];
  float a2 = x * m[1][2];
  float a1 = ((0, m[0][3])) * x;
  float b1 = y * m[1][0];
  float b2 = y * m[1][3];
  float o1 = (0, a1 + b1);
  float z = vec[2] - m[2][3];
  float m5v = m[1][1];
  float c1 = z * m5v;
  float o2 = a2 + b2;
  float o0 = ((double) a0) + b0;
  float c0 = z * m[0][2];
  float c2 = z * m[2][0];
  o2 += c2;
  o1 += c1;
  o0 = o0 + c0;
  out[1] = o1;
  out[0] = o0;
  out[2] = o2;
}
/* Copy three consecutive s32 words from src to dst.  The source is read through
 * a volatile pointer into staged locals so all three loads precede any store. */
/* Copy a 3-component (12-byte) s32 vector from src into dst; the volatile source pointer keeps the three loads ahead of the stores. */ void intVec3Copy(s32 *dst, s32 *src) {
 s32 w2, w1, w0;
 volatile s32 *volatileSrc = src;
 w0 = volatileSrc[0]; w1 = volatileSrc[1]; w2 = volatileSrc[2];
 dst[0] = w0; dst[1] = w1; dst[2] = w2;
}

/* Fill out[0..8] with a row-major 3x3 scale matrix: sx, sy, sz on the diagonal and zero (sSmoothZero) everywhere else. */ void buildScaleMatrix3x3(f32 *out, f32 sx, f32 sy, f32 sz) {
    /* Build a 3x3 diagonal (scale) matrix: sx, sy, sz on the diagonal, zero elsewhere. */
    f32 zero = sSmoothZero;
    out[0] = sx;
    out[1] = zero;
    out[2] = zero;
    out[3] = zero;
    out[4] = sy;
    out[5] = zero;
    out[6] = zero;
    out[7] = zero;
    out[8] = sz;
}

/* Copy a 3-component (12-byte) float vector from src into dst. */ void vec3Copy(f32 *dst, f32 *src) {
    /* Copy a 3-component (12-byte) float vector from src into dst. */
    f32 z, y, x;
    x = src[0];
    y = src[1];
    z = src[2];
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

/* Empty no-op stub -- an unimplemented callback/virtual slot that does nothing
 * (a bare 'blr').  It sits with the default return-FALSE predicates
 * ringChallengeFalseQueryStub and defaultFalseQueryStub, at the end of this stretch of math helpers. */
/* No-op constructor for 0x30-byte matrix elements (array-element init sibling of noopVec3ElementInit); compiles to a bare blr. */ void noopMatrixElementInit(void) {
}

/* Default false predicate at vtable offset 0x3C of the RingChallenge base-class
 * vtable (gRingChallengeBaseVtbl): unconditionally returns FALSE (0). */
s32 ringChallengeFalseQueryStub(void) {
    return 0;
}

/* Default implementation of a virtual method of the class whose vtable is
 * gRingChallengeBaseVtbl -- the base-class vtable installBaseVtable() stores at the head of an
 * object under construction.  This method sits at vtable offset 0x50 (the 19th
 * declared virtual); like most entries of that table it is an empty stub, so
 * derived objects that need behaviour here simply override it. */
/* No-op constructor for 0x30-byte matrix elements (array-element init sibling of noopVec3ElementInit); compiles to a bare blr. */ void ringChallengeBaseSlot50Stub(void) {
}

/* Default query stub in the RingChallenge vtable stub run: always reports FALSE (0), so derived classes must override it to answer yes. */ s32 defaultFalseQueryStub(void) {
    /* Default no-op predicate: unconditionally returns FALSE (0). */
    return 0;
}

