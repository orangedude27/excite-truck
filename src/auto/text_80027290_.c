/* MSL's printf string sink (CodeWarrior's printf.c): __StringWrite(), the write
 * callback sprintf()/snprintf() hand to __pformatter() so the formatted text
 * goes into the caller's buffer instead of into a file. */

#include "MSL/scanf.h"
#include <macros.h>

extern void* memcpy(void*, const void*, unsigned int);

/* CodeWarrior's exception-handling tables for this object: an extab holding one
 * C-language entry (the routine catches nothing itself), and the extabindex
 * record tying it to __StringWrite and to the size of its code. */
typedef struct {
    int (*function)(__OutStrCtrl *, const void *, unsigned int);
    unsigned int size;
    const unsigned long long *extab;
} StringWriteExtabIndex;

int __StringWrite(__OutStrCtrl *ctrl, const void *pBuffer, unsigned int char_num);

#pragma section ".extab"
DECL_SECTION(".extab") const unsigned long long etb_80004628 = 0x1008000000000000ULL;
#pragma section ".extabindex"
DECL_SECTION(".extabindex") const StringWriteExtabIndex eti_8000488C = {
    __StringWrite, 0x6C, &etb_80004628
};

/* Append `char_num` bytes of `pBuffer` to the string the control block `ctrl`
 * describes, cut short by whatever room is left in it, and report success. */
int __StringWrite(__OutStrCtrl *ctrl, const void *pBuffer, unsigned int char_num) {
    unsigned int used = ctrl->CharsWritten;
    unsigned int capacity = ctrl->MaxCharCount;
    unsigned int count = capacity - used;
    if (used + char_num <= capacity)
        count = char_num;
    memcpy(ctrl->CharStr + used, pBuffer, count);
    ctrl->CharsWritten += count;
    return 1;
}
