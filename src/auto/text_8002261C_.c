// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <macros.h>

extern unsigned char lbl_8035BB58[];
#define sHeapPool lbl_8035BB58
extern const unsigned char lbl_8055D678;
#define sPoolInitialized lbl_8055D678
extern void *memset(void *, int, unsigned int);
extern void deallocate_from_fixed_pools(void ***, unsigned char *, unsigned int);
extern void Block_link(void *, void *);
extern void __sys_free(void *);
void free(void *arg0);

typedef struct {
    void (*function)(void *);
    unsigned int size;
    const unsigned long long *extab;
} FreeExtabIndex;

#pragma section ".extab"
DECL_SECTION(".extab") const unsigned long long etb_80004550 = 0x1008000000000000ULL;
#pragma section ".extabindex"
DECL_SECTION(".extabindex") const FreeExtabIndex eti_80004748 = {
    free, 0x130, &etb_80004550
};
#pragma section ".extab"
#pragma section ".extabindex"
void free(void *arg0) {
    void ***pool;
    unsigned int size;
    unsigned int header;
    unsigned int flags;
    unsigned char *subBlock;
    unsigned char *nextBlock;
    if (sPoolInitialized == 0) {
        memset(sHeapPool, 0, 0x34);
        *(unsigned char *)&sPoolInitialized = 1;
    }
    pool = (void ***)sHeapPool;
    if (arg0 != 0) {
        header = *(unsigned int *)((unsigned char *)arg0 - 4);
        if ((header & 1) == 0) {
            size = *(unsigned int *)(header + 8);
        } else {
            size = (*(unsigned int *)((unsigned char *)arg0 - 8) & ~7u) - 8;
        }
        if (size <= 68) {
            deallocate_from_fixed_pools(pool, (unsigned char *)arg0, size);
            return;
        }
        subBlock = (unsigned char *)arg0 - 8;
        arg0 = (void *)(*(volatile unsigned int *)((unsigned char *)arg0 - 4) & ~1u);
        Block_link(arg0, subBlock);
        flags = *(unsigned int *)((unsigned char *)arg0 + 0x10);
        size = 0;
        if ((flags & 2) == 0 && ((flags & ~7u) == ((*(unsigned int *)((unsigned char *)arg0 + 0xC) & ~7u) - 0x18))) {
            size = 1;
        }
        if (size != 0) {
            unsigned char *prevBlock;
            prevBlock = *(unsigned char **)((unsigned char *)arg0 + 4);
            if (prevBlock == (unsigned char *)arg0) {
                prevBlock = 0;
            }
            if ((unsigned char *)*pool == (unsigned char *)arg0) {
                *pool = (void **)prevBlock;
            }
            if (prevBlock != 0) {
                nextBlock = *(unsigned char **)arg0;
                *(unsigned char **)prevBlock = nextBlock;
                *(unsigned char **)(nextBlock + 4) = prevBlock;
            }
            *(unsigned char **)((unsigned char *)arg0 + 4) = 0;
            *(unsigned char **)arg0 = 0;
            __sys_free(arg0);
        }
    }
}
