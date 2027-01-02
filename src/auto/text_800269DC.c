// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "stdarg.h"
#include "string.h"
enum justification_options { left_justification, right_justification, zero_fill };

enum sign_options { only_minus, sign_always, space_holder };

enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    long_long_argument,
    wchar_argument,

    intmax_argument,
    size_t_argument,
    ptrdiff_argument,

    long_double_argument,
};

typedef struct {
    unsigned char justification_options;
    unsigned char sign_options;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    int precision;
} print_format;

struct Fmt { char f0; char f1; char f2; char f3; char lenCode; char conv; char f6; char f7; int width; int prec; };
extern char *parse_format_80025258();
extern char *longlong2str_80025A7C();
extern char *long2str_80025854();
extern char *float2str_8002620C();
extern char *double2hex_80025D1C();

static const char *volatile force_pool[] = {
    "0x0p0", "-INF", "-inf", "INF", "inf", "-NAN", "-nan", "NAN", "nan"
};
extern int wcstombs(char *, void *, int);
typedef int (*outfunc)(void *, const char *, int);

char *parse_format_80025258(const char *format_string, va_list *arg, print_format *format);
char *longlong2str_80025A7C(signed long long num, char *buff, print_format format);
char *long2str_80025854(signed long num, char *buff, print_format format);
char *float2str_8002620C(long double num, char *buff, print_format format);
char *double2hex_80025D1C(long double num, char *buff, print_format format);
/* MSL printf formatter: scan format_str, dispatch each conversion to the int/float converters, and emit fields via the WriteProc callback; returns total chars written or -1. */ int __pformatter_800269DC(outfunc WriteProc, void *WriteProcArg, const char *format_str, va_list arg) {
    int num_chars, chars_written, field_width;
    const char *format_ptr;
    const char *curr_format;
    print_format format;
    signed long long_num;
    signed long long long_long_num;
    long double long_double_num;
    char buff[512];
    char *buff_ptr;
    char *string_end;
    char fill_char = ' ';

    format_ptr = format_str;
    chars_written = 0;

    while (*format_ptr) {
        if (!(curr_format = strchr(format_ptr, '%'))) {
            num_chars = strlen(format_ptr);
            chars_written += num_chars;

            if (num_chars && !(*WriteProc)(WriteProcArg, format_ptr, num_chars)) {
                return -1;
            }

            break;
        }

        num_chars = curr_format - format_ptr;
        chars_written += num_chars;

        if (num_chars && !(*WriteProc)(WriteProcArg, format_ptr, num_chars)) {
            return -1;
        }

        format_ptr = curr_format;
        format_ptr = parse_format_80025258(format_ptr, (va_list *)arg, &format);

        switch (format.conversion_char) {
        case 'd':
        case 'i':
            if (format.argument_options == long_argument) {
                long_num = va_arg(arg, signed long);
            } else if (format.argument_options == long_long_argument) {
                long_long_num = va_arg(arg, signed long long);
            } else if (format.argument_options == intmax_argument) {
                long_long_num = va_arg(arg, signed long long);
            } else if (format.argument_options == size_t_argument) {
                long_num = va_arg(arg, unsigned long);
            } else if (format.argument_options == ptrdiff_argument) {
                long_num = va_arg(arg, signed long);
            } else {
                long_num = va_arg(arg, int);
            }

            if (format.argument_options == short_argument) {
                long_num = (signed short)long_num;
            }

            if (format.argument_options == char_argument) {
                long_num = (signed char)long_num;
            }

            if (format.argument_options == long_long_argument || format.argument_options == intmax_argument) {
                if (!(buff_ptr = longlong2str_80025A7C(long_long_num, buff + 512, format))) {
                    goto conversion_error;
                }
                num_chars = buff + 512 - 1 - buff_ptr;
            } else {
                if (!(buff_ptr = long2str_80025854(long_num, buff + 512, format))) {
                    goto conversion_error;
                }
            }

            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (format.argument_options == long_argument) {
                long_num = va_arg(arg, unsigned long);
            } else if (format.argument_options == long_long_argument) {
                long_long_num = va_arg(arg, signed long long);
            } else if (format.argument_options == intmax_argument) {
                long_long_num = va_arg(arg, signed long long);
            } else if (format.argument_options == size_t_argument) {
                long_num = va_arg(arg, unsigned long);
            } else if (format.argument_options == ptrdiff_argument) {
                long_num = va_arg(arg, signed long);
            } else {
                long_num = va_arg(arg, unsigned int);
            }

            if (format.argument_options == short_argument) {
                long_num = (unsigned short)long_num;
            }

            if (format.argument_options == char_argument) {
                long_num = (unsigned char)long_num;
            }

            if (format.argument_options == long_long_argument || format.argument_options == intmax_argument) {
                if (!(buff_ptr = longlong2str_80025A7C(long_long_num, buff + 512, format))) {
                    goto conversion_error;
                }
                num_chars = buff + 512 - 1 - buff_ptr;
            } else {
                if (!(buff_ptr = long2str_80025854(long_num, buff + 512, format))) {
                    goto conversion_error;
                }
            }

            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if (format.argument_options == long_double_argument) {
                long_double_num = va_arg(arg, long double);
            } else {
                long_double_num = va_arg(arg, double);
            }

            if (!(buff_ptr = float2str_8002620C(long_double_num, buff + 512, format))) {
                goto conversion_error;
            }

            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 'a':
        case 'A':
            if (format.argument_options == long_double_argument) {
                long_double_num = va_arg(arg, long double);
            } else {
                long_double_num = va_arg(arg, double);
            }

            if (!(buff_ptr = double2hex_80025D1C(long_double_num, buff + 512, format))) {
                goto conversion_error;
            }

            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 's':
            if (format.argument_options == wchar_argument) {
                wchar_t *wcs_ptr = va_arg(arg, wchar_t *);

                if (wcs_ptr == NULL) {
                    wcs_ptr = L"";
                }

                if ((num_chars = wcstombs(buff, wcs_ptr, sizeof(buff))) < 0) {
                    goto conversion_error;
                }

                buff_ptr = &buff[0];
            } else {
                buff_ptr = va_arg(arg, char *);
            }

            if (buff_ptr == NULL) {
                buff_ptr = "";
            }

            if (format.alternate_form) {
                num_chars = (unsigned char)*buff_ptr++;

                if (format.precision_specified && num_chars > format.precision) {
                    num_chars = format.precision;
                }
            } else if (format.precision_specified) {
                num_chars = format.precision;

                if ((string_end = (char *)memchr((unsigned char *)buff_ptr, 0, num_chars)) != 0) {
                    num_chars = string_end - buff_ptr;
                }
            } else {
                num_chars = strlen(buff_ptr);
            }

            break;

        case 'n':
            buff_ptr = va_arg(arg, char *);

            switch (format.argument_options) {
            case normal_argument:
                *(int *)buff_ptr = chars_written;
                break;
            case short_argument:
                *(signed short *)buff_ptr = chars_written;
                break;
            case long_argument:
                *(signed long *)buff_ptr = chars_written;
                break;
            case intmax_argument:
                *(signed long long *)buff_ptr = chars_written;
                break;
            case size_t_argument:
                *(unsigned long *)buff_ptr = chars_written;
                break;
            case ptrdiff_argument:
                *(signed long *)buff_ptr = chars_written;
                break;
            case long_long_argument:
                *(signed long long *)buff_ptr = chars_written;
                break;
            }

            continue;

        case 'c':
            buff_ptr = buff;
            *buff_ptr = va_arg(arg, int);
            num_chars = 1;
            break;

        case '%':
            buff_ptr = buff;
            *buff_ptr = '%';
            num_chars = 1;
            break;

        case 0xFF:
        default:
        conversion_error:
            num_chars = strlen(curr_format);
            chars_written += num_chars;

            if (num_chars && !(*WriteProc)(WriteProcArg, curr_format, num_chars)) {
                return -1;
            }

            return chars_written;
            break;
        }

        field_width = num_chars;

        if (format.justification_options != left_justification) {
            fill_char = (format.justification_options == zero_fill) ? '0' : ' ';

            if (((*buff_ptr == '+') || (*buff_ptr == '-') || (*buff_ptr == ' ')) && (fill_char == '0')) {
                if ((*WriteProc)(WriteProcArg, buff_ptr, 1) == 0) {
                    return -1;
                }

                ++buff_ptr;
                num_chars--;
            }

            while (field_width < format.field_width) {
                if ((*WriteProc)(WriteProcArg, &fill_char, 1) == 0) {
                    return -1;
                }

                ++field_width;
            }
        }

        if (num_chars && !(*WriteProc)(WriteProcArg, buff_ptr, num_chars)) {
            return -1;
        }

        if (format.justification_options == left_justification) {
            while (field_width < format.field_width) {
                char blank = ' ';

                if ((*WriteProc)(WriteProcArg, &blank, 1) == 0) {
                    return -1;
                }

                ++field_width;
            }
        }

        chars_written += field_width;
    }

    return chars_written;
}
