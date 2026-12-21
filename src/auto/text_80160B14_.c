#include <revolution/MTX/mtxtypes.h>
extern float sOneF32;
extern double mslSqrt(float);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void freeRingAllocBlock(void);

/* Tail-call wrapper to freeRingAllocBlock. */
/* Tail-call alias: forwards straight to freeRingAllocBlock; compiles to a bare b. */ void freeRingAllocBlockAlias(void) {
	freeRingAllocBlock();
}

/* Normalize a 2D float vector in place (x = x / |v|, y = y / |v|). */
/* Normalize a 2D float vector in place (x = x / |v|, y = y / |v|). */ void normalizeVector2(float *vec) {
    float y;
    float x;
    float scale;
    y = vec[1];
    x = vec[0];
    scale = sOneF32 / (float) mslSqrt((x * x) + (y * y));
    vec[0] = vec[0] * scale;
    vec[1] = vec[1] * scale;
}

/* Store the 2D vector difference out = a - b. */
/* Store the 2D vector difference out = a - b. */ void subtractVector2(float *out, float *a, float *b) {
    float x = a[0] - b[0];
    float y = a[1] - b[1];
    out[0] = x;
    out[1] = y;
}

/* Store the 2D vector scale * a into out (out = a * scale). */ void scaleVector2(float *out, float *a, float scale) {
    /* Store the 2D vector scale out = a * scale. */
    float x = a[0] * scale;
    float y = a[1] * scale;
    out[0] = x;
    out[1] = y;
}

/* Store the 2D vector sum out = a + b. */ void addVector2(float *out, float *a, float *b) {
    /* Store the 2D vector sum out = a + b. */
    float x = a[0] + b[0];
    float y = a[1] + b[1];
    out[0] = x;
    out[1] = y;
}

/* Return the squared 2D distance between points a and b (dx*dx + dy*dy).
 * Keeping the square avoids a sqrt in nearest-point comparisons. */
/* Return the squared 2D distance between a and b (dx*dx + dy*dy); avoids sqrt in nearest-point comparisons. */ float getVec2DistanceSquared(const Vec2 *a, const Vec2 *b) {
    Vec2 d;
    d.y = a->y - b->y;
    d.x = a->x - b->x;
    return d.x * d.x + d.y * d.y;
}
/* Return zero: the default/null value for this accessor stub. */
/* Default-valued stub in this unit's run of tiny stubs: always answers 0. */ long stubReturnZeroValue(void) {
    return 0;
}

/* Constant accessor stub: returns the float 5.0 (the original keeps it as the
 * .sdata2 float lbl_80561834); no direct callers in the decomp. */
float alwaysReturnsFiveF32Stub(void) {
    return 5.0f;
}

/* Empty stub. */
/* Empty no-op stub (bare blr): the last placeholder in this unit's run of tiny stubs; no direct callers in the decomp. */ void emptyNoopStub(void) {
}
