// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
// OPEN ITEM (name only): float2str_8002620C at 0x8002620C is otherwise fully
// readable (block comment, named params/locals, MSL decimal/decform/print_format
// types, MAX_FLOAT_PRECISION) and its symbols.txt name is already float2str.
// The generated C name cannot be renamed: edit_file renames of the definition are
// rejected ("breaks 1 matched function: float2str_8002620C" - the guard keys the
// record by its saved C name), rename_symbol only touches symbols.txt/MSL files,
// and the record-name/readable-flag tools (polish_function, make_readable,
// compile_and_diff, release_function) drop target_function. Callers in
// src/auto/text_800269DC.c (extern, prototype, call site) must be renamed in the
// same guarded step once the tool layer is fixed; rename them together with the
// definition or the game will not link.
#include "types.h"
#include <ansi_fp.h>
#include <locale.h>
#include <string.h>

#include <MSL/print_format.h>

extern struct lconv lbl_802FE6A0;
#define __lconv lbl_802FE6A0

#define MAX_FLOAT_PRECISION 509 // most characters the %e/%f/%g float buffer can hold

typedef struct CtypeTable {
    char pad[8];
    unsigned short *map;
} CtypeTable;

typedef struct LocaleData {
    char pad[0x38];
    CtypeTable *ctype;
} LocaleData;

extern LocaleData __current_locale;

// MSL's isupper(), inlined: the ctype table marks uppercase letters with bit 9.
static inline int my_isupper(int c)
{
    return (c < 0 || c >= 256) ? 0 : (__current_locale.ctype->map[c] & 0x200);
}

static const char *volatile force_pool[] = { "0x0p0" };

void round_decimal(decimal *, int);

// MSL printf's "%e"/"%E"/"%f"/"%F"/"%g"/"%G" conversion: renders num into the
// buffer that ends at buff, built backwards from the end, and returns the
// first character written (0 when the precision is too large for the buffer).
char *float2str_8002620C(long double num, char *buff, print_format format)
{
    decimal dec;
    decform form;
    char *p;
    char *q;
    int n, digits, sign;
    int int_digits, frac_digits;
    int radix_marker;

    radix_marker = *(unsigned char*)__lconv.decimal_point;

    if (format.precision > MAX_FLOAT_PRECISION) {
        return 0;
    }

    form.style = (char)decform_style_normal;
    form.digits = 0x20; // 32 significant digits
    __num2dec(&form, num, &dec);
    p = (char *)dec.sig.text + dec.sig.length;

    while (dec.sig.length > 1 && *--p == '0') {
        --dec.sig.length;
        ++dec.exp;
    }

    switch (*dec.sig.text) {
    case '0':
        dec.exp = 0;
        break;
    case 'I':
        if (num < 0) {
            p = buff - 5;

            if (my_isupper(format.conversion_char)) {
                strcpy(p, "-INF");
            } else {
                strcpy(p, "-inf");
            }
        } else {
            p = buff - 4;
            if (my_isupper(format.conversion_char)) {
                strcpy(p, "INF");
            } else {
                strcpy(p, "inf");
            }
        }

        return p;

    case 'N':
        if (dec.sign) {
            p = buff - 5;

            if (my_isupper(format.conversion_char)) {
                strcpy(p, "-NAN");
            } else {
                strcpy(p, "-nan");
            }
        } else {
            p = buff - 4;
            if (my_isupper(format.conversion_char)) {
                strcpy(p, "NAN");
            } else {
                strcpy(p, "nan");
            }
        }

        return p;
    }

    dec.exp += (dec.sig.length - 1);

    p = buff;
    *--p = 0;

    switch (format.conversion_char) {
    case 'g':
    case 'G':

        if (dec.sig.length > format.precision) {
            round_decimal(&dec, format.precision);
        }

        if (dec.exp < -4 || dec.exp >= format.precision) {
            if (format.alternate_form) {
                --format.precision;
            } else {
                format.precision = dec.sig.length - 1;
            }

            if (format.conversion_char == 'g') {
                format.conversion_char = 'e';
            } else {
                format.conversion_char = 'E';
            }

            goto e_format;
        }

        if (format.alternate_form) {
            format.precision -= dec.exp + 1;
        } else {
            if ((format.precision = dec.sig.length - (dec.exp + 1)) < 0) {
                format.precision = 0;
            }
        }

        goto f_format;

    case 'e':
    case 'E':
    e_format:

        if (dec.sig.length > format.precision + 1) {
            round_decimal(&dec, format.precision + 1);
        }

        n = dec.exp;
        sign = '+';

        if (n < 0) {
            n = -n;
            sign = '-';
        }

        for (digits = 0; n || digits < 2; ++digits) {
            *--p = n % 10 + '0';
            n /= 10;
        }

        *--p = sign;
        *--p = format.conversion_char;

        if (buff - p + format.precision > MAX_FLOAT_PRECISION) {
            return 0;
        }

        if (dec.sig.length < format.precision + 1) {
            for (n = format.precision + 1 - dec.sig.length + 1; --n;) {
                *--p = '0';
            }
        }

        for (n = dec.sig.length, q = (char *)dec.sig.text + dec.sig.length; --n;) {
            *--p = *--q;
        }

        if (format.precision || format.alternate_form) {
            *--p = radix_marker;
        }

        *--p = *dec.sig.text;

        if (dec.sign)
            *--p = '-';
        else if (format.sign_options == sign_always)
            *--p = '+';
        else if (format.sign_options == space_holder)
            *--p = ' ';

        break;

    case 'f':
    case 'F':
    f_format:

        if ((frac_digits = -dec.exp + dec.sig.length - 1) < 0)
            frac_digits = 0;

        if (frac_digits > format.precision) {
            round_decimal(&dec, dec.sig.length - (frac_digits - format.precision));

            if ((frac_digits = -dec.exp + dec.sig.length - 1) < 0)
                frac_digits = 0;
        }

        if ((int_digits = dec.exp + 1) < 0)
            int_digits = 0;

        if (int_digits + frac_digits > MAX_FLOAT_PRECISION)
            return 0;

        q = (char *)dec.sig.text + dec.sig.length;

        for (digits = 0; digits < (format.precision - frac_digits); ++digits)
            *--p = '0';

        for (digits = 0; digits < frac_digits && digits < dec.sig.length; ++digits)
            *--p = *--q;

        for (; digits < frac_digits; ++digits)
            *--p = '0';

        if (format.precision || format.alternate_form)
            *--p = radix_marker;

        if (int_digits) {
            for (digits = 0; digits < int_digits - dec.sig.length; ++digits) {
                *--p = '0';
            }

            for (; digits < int_digits; ++digits) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }

        if (dec.sign)
            *--p = '-';
        else if (format.sign_options == sign_always)
            *--p = '+';
        else if (format.sign_options == space_holder)
            *--p = ' ';

        break;
    }

    return p;
}
