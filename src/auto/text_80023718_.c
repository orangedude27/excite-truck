#include "ansi_fp.h"
#include "math.h"
#include <ansi_fp.h>
#include <math.h>
extern int fn_800251B0(void);
extern double lbl_80560570;
extern int __cntlzw(unsigned int);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int fn_800251B0(void);
extern double lbl_80560570;
extern int __cntlzw(unsigned int);
extern unsigned long long fn_8002FE08(double);
#pragma use_lmw_stmw off
void __num2dec_internal(decimal *arg0, double value) {
    int exponent;
    int bitCount;
    double fraction;
    decimal integer;
    decimal power;
    unsigned int *words;
    register decimal *out = arg0;
    struct { signed char value; } sign;
    struct { int value; } shift;

    sign.value = (signed char)(fn_800251B0() != 0);
    if (lbl_80560570 == value) {
        out->sign = sign.value;
        out->exp = 0;
        out->sig.length = 1;
        out->sig.text[0] = 0;
        return;
    }
    if (__fpclassifyd(value) <= 2) {
        out->sign = sign.value;
        out->exp = 0;
        out->sig.length = 1;
        out->sig.text[0] = __fpclassifyd(value) == 1 ? 0x4E : 0x49;
        return;
    }
    if (sign.value) {
        value = -value;
    }
    fraction = frexp(value, &exponent);
    words = (unsigned int *)&fraction;
    {
        unsigned int low = words[1];
        unsigned int high = words[0] | 0x100000;
        bitCount = 32 - __cntlzw((low - 1) & ~low);
        shift.value = bitCount;
        if (low == 0) {
            bitCount = 32 - __cntlzw((high - 1) & ~high);
            shift.value = bitCount + 32;
        }
    }
    shift.value = 0x35 - shift.value;
    __two_exp(&power, exponent - shift.value);
    __ull2dec(&integer, (unsigned long long)ldexp(fraction, shift.value));
    __timesdec(out, &integer, &power);
    out->sign = sign.value;
}
