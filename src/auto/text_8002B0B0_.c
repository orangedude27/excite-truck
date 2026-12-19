// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include "types.h"

f64 mslSqrt(f64);

/* Single-precision square root: round the input to f32, take the double-precision
 * MSL sqrt, then round the result back to f32 (used for vector lengths). */
f32 sqrtSingle(f64 x) {
    return (f32) mslSqrt((f32) x);
}
