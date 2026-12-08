/* MSL's snprintf (CodeWarrior's printf.c): format into a string buffer of a
 * known size. */

#include "MSL/stdarg.h"
#include "MSL/scanf.h"
#include <macros.h>

typedef unsigned int u32;
extern u32 __pformatter_800269DC(void *, void **, const char *, void *);
extern int __StringWrite(__OutStrCtrl *, const void *, unsigned int);

/* CodeWarrior's exception-handling tables for this object: an extab holding one
 * entry for the routine (it catches nothing itself), and the extabindex record
 * tying it to snprintf and to the size of its code. */
typedef struct {
    int (*function)(char *, u32, const char *, ...);
    unsigned int size;
    const unsigned long long *extab;
} SnprintfExtabIndex;

int snprintf(char *s, u32 size, const char *format, ...);

#pragma section ".extab"
DECL_SECTION(".extab") const unsigned long long etb_80004648 = 0x2808000000000000ULL;
#pragma section ".extabindex"
DECL_SECTION(".extabindex") const SnprintfExtabIndex eti_800048BC = {
    snprintf, 0xD8, &etb_80004648
};

/* Format `format` and its arguments into `s`, writing at most `size` bytes.
 * The return is how many characters the formatting produced: the text is
 * NUL-terminated where it ended when it all fit, and otherwise the buffer is
 * filled and terminated at size - 1. */
int snprintf(char *s, u32 size, const char *format, ...) {
    va_list args;
    __OutStrCtrl state;
    register char *str = s;
    register u32 max = size;
    u32 end;

    va_start(args, format);
    state.CharStr = str;
    state.MaxCharCount = max;
    state.CharsWritten = 0;
    end = __pformatter_800269DC(__StringWrite, (void **)&state.CharStr, format, args);
    if (str) {
        if (end < max)
            str[end] = 0;
        else if (max != 0)
            *(str + max - 1) = 0;
    }
    return end;
}
