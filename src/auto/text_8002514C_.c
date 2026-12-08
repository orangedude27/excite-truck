// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef unsigned int u32;
typedef int s32;
typedef float f32;
/* Classify a float: 1=NaN, 2=infinity, 3=zero, 4=normal, 5=subnormal. */
s32 __fpclassifyf(f32 x) {
    union { f32 f; u32 u; } bits;
    u32 exponentBits;
    bits.f = x;
    exponentBits = bits.u & 0x7F800000;
    switch (exponentBits) {
    case 0x7F800000: {
        u32 fractionBits = bits.u & 0x7FFFFF;
        return ((s32)(-fractionBits | fractionBits) >> 31) + 2;
    }
    case 0:
        if (bits.u & 0x7FFFFF) return 5;
        return 3;
    default:
        return 4;
    }
}
