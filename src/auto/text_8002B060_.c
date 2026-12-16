// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <macros.h>

extern double frexp(double, int *);
extern double ldexp(double, int);

double fdlibm_scalbn(double x, int n);

/* CodeWarrior's exception-handling tables for this object: an extab holding one
 * C-language entry (the routine catches nothing itself), and the extabindex
 * record tying it to scalbn and to the size of its code. */
typedef struct {
    double (*function)(double, int);
    unsigned int size;
    const unsigned long long *extab;
} ScalbnExtabIndex;

#pragma section ".extab"
DECL_SECTION(".extab") const unsigned long long etb_800046A8 = 0x0808000000000000ULL;
#pragma section ".extabindex"
DECL_SECTION(".extabindex") const ScalbnExtabIndex eti_8000494C = {
    fdlibm_scalbn, 0x40, &etb_800046A8
};

/* MSL scalbn (fdlibm s_scalbn.c, frexp+ldexp form): return x * 2**n by
 * splitting x with frexp and reassembling with ldexp. The mantissa is frexp's
 * return value in f1 and ldexp's argument in f1, so it never touches memory —
 * the code holds x in f1 across both calls. */
/* scalbn(x, n): multiply x by 2**n via frexp (split mantissa/exponent), add n to the exponent and ldexp back; x is held in f1 across both calls, so no memory traffic. */ double fdlibm_scalbn(double x, int n) {
    int exponent;
    x = frexp(x, &exponent);
    exponent += n;
    return ldexp(x, exponent);
}
