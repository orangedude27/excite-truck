// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <macros.h>
#include <MSL/scanf.h>   /* __StringRead, __InStrCtrl */
#include <MSL/strtoul.h> /* __strtoul, atoi */

/* MSL's error number.  The game's map carries no name for it, so alias the
 * label; atoi reports an out-of-range conversion as 0x22 (ERANGE). */
#define errno lbl_8055D680
extern int errno;

/* CodeWarrior's exception-handling tables for this object: an extab holding one
 * C-language entry (the routine catches nothing itself), and the extabindex
 * record tying it to atoi and to the size of its code. */
typedef struct {
    int (*function)(const char *);
    unsigned int size;
    const unsigned long long *extab;
} AtoiExtabIndex;

#pragma section ".extab"
DECL_SECTION(".extab") const unsigned long long etb_80004698 = 0x0808000000000000ULL;
#pragma section ".extabindex"
DECL_SECTION(".extabindex") const AtoiExtabIndex eti_80004934 = {
    atoi, 0xC4, &etb_80004698
};

int atoi(const char *str) {
    /* MSL atoi: read the number with __strtoul through __StringRead, clamp to
       [INT_MIN, INT_MAX] on overflow and set errno to ERANGE. */
    __InStrCtrl isc;
    int overflow;
    int negative;
    int count;
    unsigned long value;
    int error_result;

    isc.NextChar = (char *)str;
    isc.NullCharDetected = 0;
    value = __strtoul(10, 0x7FFFFFFF, __StringRead, &isc,
                      &count, &negative, &overflow);

    if (overflow || ((!negative) && (value > 0x7FFFFFFF)) ||
                    (negative && (value > 0x80000000))) {
        error_result = negative ? (int)0x80000000U : 0x7FFFFFFF;
        errno = 0x22;
        return error_result;
    }
    if (negative) {
        value = (unsigned long)-(long)value;
    }
    return (int)value;
}
