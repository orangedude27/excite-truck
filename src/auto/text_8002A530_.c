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

extern LocaleCompat lbl_802FE850;

#define strtoul_isspace(c) ((c) < 0 || (c) >= 0x100 ? 0 : (lbl_802FE850.ctype_cmpt_ptr->ctype_map_ptr[(c)] & 0x100))
#define strtoul_isdigit(c) ((c) < 0 || (c) >= 0x100 ? 0 : (lbl_802FE850.ctype_cmpt_ptr->ctype_map_ptr[(c)] & 0x8))
#define strtoul_isalpha(c) ((c) < 0 || (c) >= 0x100 ? 0 : (lbl_802FE850.ctype_cmpt_ptr->ctype_map_ptr[(c)] & 0x1))
#define strtoul_toupper(c) ((c) < 0 || (c) >= 0x100 ? (c) : lbl_802FE850.ctype_cmpt_ptr->upper_map_ptr[(c)])

#pragma push
#pragma cplusplus on
#pragma exceptions on
extern "C" unsigned long __strtoul(int base, int max_width, int (*ReadProc)(void *, int, int), void *ReadProcArg,
                        int *chars_scanned, int *negative, int *overflow) {
    int c;
    int state = 1;
    int count = 0;
    int spaces = 0;
    unsigned long acc = 0;
    unsigned long limit = 0;

    *overflow = 0;
    *negative = 0;
    if (base < 0 || base == 1 || base > 36 || max_width < 1) {
        state = 0x40;
    } else {
        c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
    }
    if (base != 0) {
        limit = (unsigned long)-1 / base;
    }
    while (count <= max_width && c != -1 && !(state & 0x60)) {
        switch (state) {
        case 1:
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
            state = 2;
            break;
        case 2:
            if ((base == 0 || base == 16) && c == '0') {
                state = 4;
                count++;
                c = (*ReadProc)(ReadProcArg, 0, 0);
            } else {
                state = 8;
            }
            break;
        case 4:
            if (c == 'X' || c == 'x') {
                base = 16;
                state = 8;
                count++;
                c = (*ReadProc)(ReadProcArg, 0, 0);
            } else {
                if (base == 0) {
                    base = 8;
                }
                state = 0x10;
            }
            break;
        case 8:
        case 0x10:
            if (base == 0) {
                base = 10;
            }
            if (limit == 0) {
                limit = (unsigned long)-1 / base;
            }
            if (strtoul_isdigit(c)) {
                c -= '0';
                if (c >= base) {
                    state = (state == 0x10) ? 0x20 : 0x40;
                    c += '0';
                    break;
                }
            } else {
                if (!strtoul_isalpha(c) || strtoul_toupper(c) - 0x37 >= base) {
                    if (state == 0x10) {
                        state = 0x20;
                    } else {
                        state = 0x40;
                    }
                    break;
                }
                c = strtoul_toupper(c) - 0x37;
            }
            if (acc > limit) {
                *overflow = 1;
            }
            acc *= base;
            if ((unsigned long)c > (unsigned long)-1 - acc) {
                *overflow = 1;
            }
            acc += c;
            state = 0x10;
            count++;
            c = (*ReadProc)(ReadProcArg, 0, 0);
            break;
        }
    }
    if (!(state & 0x34)) {
        acc = 0;
        *chars_scanned = 0;
    } else {
        *chars_scanned = count + spaces - 1;
    }
    (*ReadProc)(ReadProcArg, c, 1);
    return acc;
}
#pragma pop
