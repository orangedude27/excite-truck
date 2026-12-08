// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <MSL/mem_funcs.h>

/* Copy n bytes from src to dst, choosing a forward or reverse copy so overlapping
 * ranges are handled correctly; large aligned copies use the long-copy helpers. */
void* memmove(void* dst, const void* src, size_t n) {
    int reverse = (unsigned long)dst > (unsigned long)src;
    unsigned long addr_diff = (unsigned long)dst ^ (unsigned long)src;

    if (n >= 32) {
        if (addr_diff & 3) {
            if (!reverse)
                __copy_longs_unaligned(dst, src, n);
            else
                __copy_longs_rev_unaligned(dst, src, n);
        } else {
            if (!reverse)
                __copy_longs_aligned(dst, src, n);
            else
                __copy_longs_rev_aligned(dst, src, n);
        }
        return dst;
    }

    if (!reverse) {
        const unsigned char* s = (const unsigned char*)src - 1;
        unsigned char* d = (unsigned char*)dst - 1;
        n++;
        while (--n) *++d = *++s;
    } else {
        const unsigned char* s = (const unsigned char*)src + n;
        unsigned char* d = (unsigned char*)dst + n;
        n++;
        while (--n) *--d = *--s;
    }
    return dst;
}
