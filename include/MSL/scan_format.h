#ifndef _MSL_SCAN_FORMAT_H
#define _MSL_SCAN_FORMAT_H

/* Format-specifier types shared by MSL scanf's parse_format
   (src/auto/text_80027790_.c) and __sformatter (src/auto/text_80027E44_.c). */

enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    intmax_argument,
    size_t_argument,
    ptrdiff_argument,
    long_long_argument,
    double_argument,
    long_double_argument,
    wchar_argument
};

typedef unsigned char char_map[32];

typedef struct {
    unsigned char suppress_assignment;
    unsigned char field_width_specified;
    unsigned char argument_options;
    unsigned char conversion_char;
    int           field_width;
    char_map char_set;
} scan_format;

#define set_char_map(map, ch) map[(unsigned char)ch >> 3] |= (1 << (ch & 7))
#define tst_char_map(map, ch) (map[(unsigned char)ch >> 3] &  (1 << (ch & 7)))

#endif /* _MSL_SCAN_FORMAT_H */
