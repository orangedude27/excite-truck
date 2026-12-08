/* MSL's multi-precision decimal support (CodeWarrior's Decimal.c), the routines
 * behind printf()/strtold() and __two_exp().  The game's build carries no name
 * for this object, so the file keeps the address it starts at. */

#include "MSL/ansi_fp.h"

/* Read the NUL-terminated ASCII digit string `str` into the decimal `d`, with
 * the caller's `exponent` (the power of ten of the first digit, so the value is
 * 0.<digits> x 10^(exponent+1)) stored as given and the sign cleared.  Each
 * character loses its '0' bias and is kept as a 0..9 digit, most significant
 * first, up to the SIGDIGLEN that sig.text can hold.
 *
 * Whatever follows those digits then rounds the last one: greater than half
 * rounds up, exactly half rounds up only when the last digit is odd - so that
 * it ends even - and rounding up carries through runs of 9s, extending the
 * value's exponent when it carries out of the most significant digit.
 *
 * The rounding character is compared against 5 rather than against '5', as in
 * the original: every ASCII digit is already above 5, so a leftover character
 * normally rounds up and the tie-to-even path only ever sees a raw 5 byte. */
void __str2dec(decimal *d, const char *str, short exponent) {
    unsigned char *src;
    unsigned char *trailing;
    unsigned char *lastDigit;
    unsigned char *firstDigit;
    int count;
    int ch;

    src = (unsigned char *)str;
    d->exp = exponent;
    d->sign = 0;
    /* One volatile byte store per digit, as the original has it. */
    for (count = 0; count < SIGDIGLEN && (signed char)*src != 0;) {
        *((volatile unsigned char *)&d->sig.text[count++]) =
            (unsigned char)(*src++ - '0');
    }

    d->sig.length = (unsigned char)count;
    ch = *src; /* the first character left out, which now rounds the digits */
    if ((signed char)ch == 0) /* nothing was left out: exact */
        return;
    if ((signed char)ch < 5) /* below half: round down */
        return;
    if ((signed char)ch > 5) /* above half: round up */
        goto round_up;

    trailing = src + 1; /* exactly half so far - does anything follow it? */
    goto load_trailing;
check_zero:
    if ((signed char)ch != '0') /* a non-zero past the half: more than half */
        goto round_up;
    trailing++;
load_trailing:
    ch = *trailing;
    if ((signed char)ch != 0)
        goto check_zero;
    /* an exact tie: round up only when that leaves an even last digit */
    if ((d->sig.text[count - 1] & 1) == 0)
        return;

round_up:
    firstDigit = d->sig.text;
    lastDigit = firstDigit + d->sig.length - 1;
carry:
    if (*lastDigit < 9) { /* the +1 fits: the carry stops here */
        *lastDigit = *lastDigit + 1;
        return;
    }
    if (lastDigit == firstDigit) { /* every digit was a 9: 0.999.. becomes 1.0.. */
        *lastDigit = 1;
        d->exp = d->exp + 1;
        return;
    }
    *lastDigit = 0; /* a 9 rolls over and carries into the digit before it */
    lastDigit--;
    goto carry;
}
