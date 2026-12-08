#include "ansi_fp.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma opt_propagation off
/* MSL decimal arithmetic: result = left - right.
 *
 * The operands are decimal values whose sig.text holds sig.length base-10
 * digits, most significant first, with exp the power of ten of the first digit.
 * The difference is computed in place in a copy of `left`, least significant
 * digit first: right's digits are lined up through the exponent difference, the
 * digits of right that fall below the last kept position only take part in the
 * rounding of that digit, and the result is finally renormalised (leading zeros
 * dropped, exponent lowered, trailing zeros trimmed). */
void __minus_dec(decimal *result, const decimal *left, const decimal *right) {
    int len;
    int exp_diff;
    int guard_idx;
    int round_down;
    unsigned char *dst_digits;
    unsigned char *dst_end;
    unsigned char *rhs_digits;
    unsigned char *rhs_cur;
    unsigned char *rhs_start;
    unsigned char *borrow_ptr;
    unsigned char *p;
    unsigned char *digits_end;
    unsigned char *src_ptr;
    unsigned char *scan_ptr;
    unsigned char *scan_end;
    *result = *left;
    /* A normalised value starts with a non-zero digit, so this means right == 0 */
    if (right->sig.text[0] != 0) {
        /* Work over as many positions as the two operands span, shifted by the
           difference of their exponents, but never past the digit buffer. */
        len = result->sig.length;
        if (len < right->sig.length) {
            len = right->sig.length;
        }
        exp_diff = result->exp - right->exp;
        len = len + exp_diff;
        if (len > SIGDIGLEN) {
            len = SIGDIGLEN;
        }
        /* Pad the result with low-order zeros so both operands line up */
        while (result->sig.length < len) {
            result->sig.text[result->sig.length++] = 0;
        }
        dst_digits = result->sig.text;
        dst_end = dst_digits + len;
        /* Stop where right's own digits run out */
        if ((right->sig.length + exp_diff) < len) {
            dst_end = dst_digits + (right->sig.length + exp_diff);
        }
        rhs_digits = (unsigned char *)right->sig.text;
        /* rhs_cur is right's digit that weighs the same as the digit at dst_end */
        rhs_cur = rhs_digits + ((dst_end - dst_digits) - exp_diff);
        rhs_start = rhs_cur;
        /* Subtract from the least significant end, borrowing where needed */
        while ((dst_end > dst_digits) && (rhs_cur > rhs_digits)) {
            dst_end--;
            rhs_cur--;
            if (*dst_end < *rhs_cur) {
                /* Find the next non-zero digit above, take one from it and hand
                   ten on down through the zeros to the digit being subtracted */
                borrow_ptr = dst_end - 1;
                while (*borrow_ptr == 0) {
                    borrow_ptr--;
                }
                p = borrow_ptr;
                while (p != dst_end) {
                    *p -= 1;
                    p++;
                    *p += 10;
                }
            }
            *dst_end -= *rhs_cur;
        }
        /* rhs_start is right's first digit that was too low to subtract; if there
           are any such digits left over they decide how dst_end gets rounded. */
        guard_idx = rhs_start - rhs_digits;
        if (guard_idx < right->sig.length) {
            round_down = 0;
            if (*rhs_start < 5) {
                round_down = 1;
            } else if (*rhs_start == 5) {
                scan_end = (unsigned char *)right->sig.text + right->sig.length;
                for (scan_ptr = rhs_start + 1; scan_ptr < scan_end; scan_ptr++) {
                    if (*scan_ptr != 0) {
                        goto skip_dec;
                    }
                }
                /* Exactly half: keep the digit even */
                dst_end = dst_digits + guard_idx + exp_diff;
                if ((*(--dst_end) & 1) != 0) {
                    round_down = 1;
                }
            }
            if (round_down != 0) {
                if (*dst_end < 1u) {
                    borrow_ptr = dst_end - 1;
                    while (*borrow_ptr == 0) {
                        borrow_ptr--;
                    }
                    while (borrow_ptr != dst_end) {
                        *borrow_ptr -= 1;
                        borrow_ptr++;
                        *borrow_ptr += 10;
                    }
                }
                *dst_end -= 1;
            }
        }
    skip_dec:
        /* Drop the leading zeros the subtraction may have left, lowering the
           exponent by the same number of places */
        src_ptr = dst_digits;
        while (*src_ptr == 0) {
            src_ptr++;
        }
        if (src_ptr > dst_digits) {
            unsigned char shift = (unsigned char)(src_ptr - dst_digits);
            result->exp -= shift;
            digits_end = dst_digits + result->sig.length;
            p = dst_digits;
            while (src_ptr < digits_end) {
                *p++ = *src_ptr++;
            }
            result->sig.length -= shift;
        }
        /* Trim the low-order zeros back off the length */
        dst_digits = result->sig.text;
        p = dst_digits + result->sig.length;
        while (p > dst_digits) {
            if (*--p != 0) {
                break;
            }
        }
        result->sig.length = (unsigned char)((p - dst_digits) + 1);
    }
}
#pragma opt_propagation reset
