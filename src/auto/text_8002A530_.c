// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef struct CtypeCompat {
    int unk0;
    int unk4;
    const unsigned short *ctype_map_ptr;
    const unsigned char *upper_map_ptr;
    const unsigned char *lower_map_ptr;
} CtypeCompat;

typedef struct LocaleCompat {
    char pad[0x38];
    CtypeCompat *ctype_cmpt_ptr;
} LocaleCompat;

extern LocaleCompat __current_locale;

#define strtoul_isspace(c) ((c) < 0 || (c) >= 0x100 ? 0 : (__current_locale.ctype_cmpt_ptr->ctype_map_ptr[(c)] & 0x100))
#define strtoul_isdigit(c) ((c) < 0 || (c) >= 0x100 ? 0 : (__current_locale.ctype_cmpt_ptr->ctype_map_ptr[(c)] & 0x8))
#define strtoul_isalpha(c) ((c) < 0 || (c) >= 0x100 ? 0 : (__current_locale.ctype_cmpt_ptr->ctype_map_ptr[(c)] & 0x1))
#define strtoul_toupper(c) ((c) < 0 || (c) >= 0x100 ? (c) : __current_locale.ctype_cmpt_ptr->upper_map_ptr[(c)])

/* MSL scan states for __strtoul (same machine as src/MSL/strtoul.c). */
enum scan_states { start = 0x01, check_for_zero = 0x02, leading_zero = 0x04, need_digit = 0x08, digit_loop = 0x10, finished = 0x20, failure = 0x40 };

#pragma push
#pragma cplusplus on
#pragma exceptions on
extern "C" unsigned long __strtoul(int base, int max_width, int (*ReadProc)(void *, int, int), void *ReadProcArg,
                        int *chars_scanned, int *negative, int *overflow) {
    /* MSL __strtoul: scan characters from ReadProc (mode 0 = read, 1 = unget)
     * into an unsigned long in `base` (0 = infer from prefix), at most
     * max_width chars; report sign, overflow and chars consumed via out
     * params, returning 0 when the scan fails. */
    int c;
    int scan_state = start;
    int count = 0;
    int spaces = 0;
    unsigned long value = 0;
    unsigned long value_max = 0;

    *overflow = 0;
    *negative = 0;
    if (base < 0 || base == 1 || base > 36 || max_width < 1) {
        scan_state = failure;
    } else {
        c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
    }
    if (base != 0) {
        value_max = (unsigned long)-1 / base;
    }
    while (count <= max_width && c != -1 && !(scan_state & (finished | failure))) {
        switch (scan_state) {
        case start:
            if (strtoul_isspace(c)) {
                c = (*ReadProc)(ReadProcArg, 0, 0);
                spaces++;
                break;
            }
            if (c == '+') {
                count++;
                c = (*ReadProc)(ReadProcArg, 0, 0);
            } else if (c == '-') {
                count++;
                c = (*ReadProc)(ReadProcArg, 0, 0);
                *negative = 1;
            }
            scan_state = check_for_zero;
            break;
        case check_for_zero:
            if ((base == 0 || base == 16) && c == '0') {
                scan_state = leading_zero;
                count++;
                c = (*ReadProc)(ReadProcArg, 0, 0);
            } else {
                scan_state = need_digit;
            }
            break;
        case leading_zero:
            if (c == 'X' || c == 'x') {
                base = 16;
                scan_state = need_digit;
                count++;
                c = (*ReadProc)(ReadProcArg, 0, 0);
            } else {
                if (base == 0) {
                    base = 8;
                }
                scan_state = digit_loop;
            }
            break;
        case need_digit:
        case digit_loop:
            if (base == 0) {
                base = 10;
            }
            if (value_max == 0) {
                value_max = (unsigned long)-1 / base;
            }
            if (strtoul_isdigit(c)) {
                c -= '0';
                if (c >= base) {
                    scan_state = (scan_state == digit_loop) ? finished : failure;
                    c += '0';
                    break;
                }
            } else {
                if (!strtoul_isalpha(c) || strtoul_toupper(c) - 0x37 >= base) {
                    if (scan_state == digit_loop) {
                        scan_state = finished;
                    } else {
                        scan_state = failure;
                    }
                    break;
                }
                c = strtoul_toupper(c) - 0x37;
            }
            if (value > value_max) {
                *overflow = 1;
            }
            value *= base;
            if ((unsigned long)c > (unsigned long)-1 - value) {
                *overflow = 1;
            }
            value += c;
            scan_state = digit_loop;
            count++;
            c = (*ReadProc)(ReadProcArg, 0, 0);
            break;
        }
    }
    if (!(scan_state & (leading_zero | digit_loop | finished))) {
        value = 0;
        *chars_scanned = 0;
    } else {
        *chars_scanned = count + spaces - 1;
    }
    (*ReadProc)(ReadProcArg, c, 1);
    return value;
}
#pragma pop
