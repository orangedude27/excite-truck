// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include "types.h"

f64 mslSqrt(f64);

/* Single-precision sqrt: round the input to f32, take the double-precision
 * sqrt, then round the result back to f32 (used for vector lengths). */
#define sqrt_f32 fn_8002B0B0
f32 sqrt_f32(f64 x) {
#define sqrt_d mslSqrt
    return (f32) sqrt_d((f32) x);
#undef sqrt_d
}
