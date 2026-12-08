// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include "types.h"

/* f32 absolute value of a double; callers use it for component magnitudes in
 * the quaternion maths of fn_801BA088. */
#define fabs_f32 fn_8002B0A0
f32 fabs_f32(f64 value) {
    f64 absValue = (f32)value;
    absValue = __fabs(absValue);
    return absValue;
}
