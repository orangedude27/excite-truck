// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include "types.h"

/* Return the absolute value of value as a single-precision float. */
f32 floatAbs(f64 value) {
    f64 magnitude = (f32)value;
    magnitude = __fabs(magnitude);
    return magnitude;
}
