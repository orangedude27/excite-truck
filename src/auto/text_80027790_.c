// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

#include <MSL/ctype.h>
#include <MSL/scan_format.h>

extern __Locale __current_locale; /* MSL current locale (_current_locale), .data:0x802FE850 */

/* MSL isdigit: digit test through the current C locale's character-type table. */
static inline int msl_isdigit(int c) {
    return (c < 0 || c >= 256) ? 0 : (*(const unsigned short **)((char *)__current_locale.cmap + 8))[c] & 8;
}

/* MSL scanf's conversion-specification parser (printf's is parse_format_80025258).
   Parses one scanf spec from *format_string into *format (assignment suppression, field
   width, length modifier, conversion and scanset), returning a pointer just past it;
   conversion_char 0xFF flags a bad spec. */
const char* parse_format_80109DEC(const char* format_string, scan_format *format) {
    const char* s = format_string;
    int c;
    int length_modifier_found, invert;
    scan_format f = { 0, 0, normal_argument, 0, 2147483647, { 0 } };

    if (((c = *++s) == '%')) {
        f.conversion_char = c;
        *format = f;
        return ((const char*)s + 1);
    }

    if (c == '*') {
        f.suppress_assignment = 1;
        c = *++s;
    }

    if (msl_isdigit(c)) {
        f.field_width = 0;

        do {
            f.field_width = (f.field_width * 10) + (c - '0');
            c = *++s;
        } while (msl_isdigit(c));

        if (f.field_width == 0) {
            f.conversion_char = 0xFF;
            *format = f;
            return ((const char*)s + 1);
        }

        f.field_width_specified = 1;
    }

    length_modifier_found = 1;

    switch (c) {
        case 'h':
            f.argument_options = short_argument;
            if (s[1] == 'h') {
                f.argument_options = char_argument;
                c = *++s;
            }
            break;
        case 'l':
            f.argument_options = long_argument;
            if (s[1] == 'l') {
                f.argument_options = long_long_argument;
                c = *++s;
            }
            break;
        case 'L':
            f.argument_options = long_double_argument;
            break;
        case 'j':
            f.argument_options = intmax_argument;
            break;
        case 'z':
            f.argument_options = size_t_argument;
            break;
        case 't':
            f.argument_options = ptrdiff_argument;
            break;
        default:
            length_modifier_found = 0;
    }

    if (length_modifier_found) {
        c = *++s;
    }

    f.conversion_char = c;

    switch (c) {
        case 'd':
        case 'i':
        case 'u':
        case 'o':
        case 'x':
        case 'X':
            if (f.argument_options == long_double_argument) {
                f.conversion_char = 0xFF;
                break;
            }
            break;

        case 'a':
        case 'A':
        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if (f.argument_options == char_argument || f.argument_options == short_argument || f.argument_options == intmax_argument || f.argument_options == size_t_argument || f.argument_options == ptrdiff_argument || f.argument_options == long_long_argument) {
                f.conversion_char = 0xFF;
                break;
            }
            if (f.argument_options == long_argument) {
                f.argument_options = double_argument;
            }
            break;

        case 'p':
            f.argument_options = long_argument;
            f.conversion_char = 'x';
            break;

        case 'c':
            if (f.argument_options == long_argument) {
                f.argument_options = wchar_argument;
            } else {
                if (f.argument_options != normal_argument) {
                    f.conversion_char = 0xFF;
                }
            }
            break;

        case 's':
            if (f.argument_options == long_argument) {
                f.argument_options = wchar_argument;
            } else {
                if (f.argument_options != normal_argument) {
                    f.conversion_char = 0xFF;
                }
            }
            {
                int i;
                unsigned char* p;
                for (i = sizeof(f.char_set), p = f.char_set; i; --i) {
                    *p++ = 0xFF;
                }
                f.char_set[1] = 0xC1;
                f.char_set[4] = 0xFE;
            }
            break;

        case 'n':
            break;

        case '[':
            if (f.argument_options == long_argument) {
                f.argument_options = wchar_argument;
            } else {
                if (f.argument_options != normal_argument) {
                    f.conversion_char = 0xFF;
                }
            }

            c = *++s;
            invert = 0;

            if (c == '^') {
                invert = 1;
                c = *++s;
            }

            if (c == ']') {
                set_char_map(f.char_set, ']');
                c = *++s;
            }

            while (c && c != ']') {
                int range_end;
                set_char_map(f.char_set, c);

                if (*(s + 1) == '-' && (range_end = *(s + 2)) != 0 && range_end != ']') {
                    while (++c <= range_end) {
                        set_char_map(f.char_set, c);
                    }
                    c = *(s += 3);
                } else {
                    c = *++s;
                }
            }

            if (!c) {
                f.conversion_char = 0xFF;
                break;
            }

            if (invert) {
                int i;
                unsigned char* p;
                for (i = sizeof(f.char_set), p = f.char_set; i; --i, ++p) {
                    *p = ~*p;
                }
                break;
            }
            break;
        default:
            f.conversion_char = 0xFF;
            break;
    }

    *format = f;
    return ((const char*)s + 1);
}
