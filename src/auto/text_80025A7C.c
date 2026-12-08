// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "types.h"
#include "MSL/print_format.h"

/**
 * @brief MSL printf's 64-bit integer conversion: write @p num to the end of the
 *        caller's 512-byte scratch buffer, backwards, and return a pointer to
 *        the resulting NUL-terminated string (0 if it would not fit).
 *
 * Same routine as the static longlong2str() in src/MSL/printf.c; the game links
 * a second copy of MSL's printf.  @p pBuf is the *end* of the buffer (buff +
 * 512 in __dopr), so digits are prepended with --p.  Only the fields
 * parse_format() filled in matter: conversion_char, precision, field_width,
 * alternate_form, justification_options and sign_options.
 */
char* longlong2str_80025A7C(signed long long num, char* pBuf,
                              print_format fmt) {
    unsigned long long unsigned_num, base;
    char* p;
    int n, digits;
    int minus = 0;
    unsigned_num = num;
    minus = 0;

    p = pBuf;
    *--p = 0;
    digits = 0;

    if (!num && !fmt.precision &&
        !(fmt.alternate_form && fmt.conversion_char == 'o')) {
        return p;
    }

    switch (fmt.conversion_char) {
    case 'd':
    case 'i':
        base = 10;

        if (num < 0) {
            if (num != 0x8000000000000000LL)
                unsigned_num = -unsigned_num;

            minus = 1;
        }
        break;

    case 'o':
        base = 8;
        fmt.sign_options = only_minus;
        break;

    case 'u':
        base = 10;
        fmt.sign_options = only_minus;
        break;

    case 'x':
    case 'X':
        base = 16;
        fmt.sign_options = only_minus;
        break;
    }

    do {
        n = unsigned_num % base;
        unsigned_num /= base;

        if (n < 10) {
            n += '0';
        } else {
            n -= 10;

            if (fmt.conversion_char == 'x') {
                n += 'a';
            } else {
                n += 'A';
            }
        }

        *--p = n;
        ++digits;
    } while (unsigned_num != 0);

    if (base == 8 && fmt.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }

    if (fmt.justification_options == zero_fill) {
        fmt.precision = fmt.field_width;

        if (minus || fmt.sign_options != only_minus)
            --fmt.precision;

        if (base == 16 && fmt.alternate_form)
            fmt.precision -= 2;
    }

    if (pBuf - p + fmt.precision > 509)
        return (0);

    while (digits < fmt.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && fmt.alternate_form) {
        *--p = fmt.conversion_char;
        *--p = '0';
    }

    if (minus) {
        *--p = '-';
    } else if (fmt.sign_options == sign_always) {
        *--p = '+';
    } else if (fmt.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}
