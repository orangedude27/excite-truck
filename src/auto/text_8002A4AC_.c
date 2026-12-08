// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <math.h>
#include <scanf.h>
#include <MSL/strtold.h>

extern __declspec(section ".sdata") int lbl_8055D680;

double atof(const char *str) {
    /* Parses a floating-point value from a string and sets errno (lbl_8055D680) to 0x22 on overflow/range error. */
    int overflow;
    int chars_scanned;
    __InStrCtrl input_ctrl;
    double value;
    double abs_value;
    input_ctrl.NextChar = (char *)str;
    input_ctrl.NullCharDetected = 0;
    value = (double)__strtold(0x7FFFFFFF, __StringRead, (void *)&input_ctrl, &chars_scanned, &overflow);
    abs_value = fabs(value);
    if (overflow || (value != 0.0 && (abs_value < 2.2250738585072014e-308 || abs_value > 1.7976931348623157e308))) {
        lbl_8055D680 = 0x22;
    }
    return value;
}
