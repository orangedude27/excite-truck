// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <macros.h>

extern unsigned char sHeapPool[];
extern const unsigned char sPoolInitialized;
extern void *memset(void *, int, unsigned int);
extern void deallocate_from_fixed_pools(void ***, unsigned char *, unsigned int);
extern void Block_link(void *, void *);
extern void __sys_free(void *);
void free(void *block);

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
/* Frees a block allocated from the fixed-size-pool heap: small blocks (<= 68 bytes)
   go back to the pools; large blocks are unlinked from the doubly linked block list
   (and dropped from the pool head) and handed to the system allocator. */
void free(void *block) {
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
    if (block != 0) {
        header = *(unsigned int *)((unsigned char *)block - 4);
        if ((header & 1) == 0) {
            size = *(unsigned int *)(header + 8);
        } else {
            size = (*(unsigned int *)((unsigned char *)block - 8) & ~7u) - 8;
        }
        if (size <= 68) {
            deallocate_from_fixed_pools(pool, (unsigned char *)block, size);
            return;
        }
        subBlock = (unsigned char *)block - 8;
        block = (void *)(*(volatile unsigned int *)((unsigned char *)block - 4) & ~1u);
        Block_link(block, subBlock);
        flags = *(unsigned int *)((unsigned char *)block + 0x10);
        size = 0;
        if ((flags & 2) == 0 && ((flags & ~7u) == ((*(unsigned int *)((unsigned char *)block + 0xC) & ~7u) - 0x18))) {
            size = 1;
        }
        if (size != 0) {
            unsigned char *prevBlock;
            prevBlock = *(unsigned char **)((unsigned char *)block + 4);
            if (prevBlock == (unsigned char *)block) {
                prevBlock = 0;
            }
            if ((unsigned char *)*pool == (unsigned char *)block) {
                *pool = (void **)prevBlock;
            }
            if (prevBlock != 0) {
                nextBlock = *(unsigned char **)block;
                *(unsigned char **)prevBlock = nextBlock;
                *(unsigned char **)(nextBlock + 4) = prevBlock;
            }
            *(unsigned char **)((unsigned char *)block + 4) = 0;
            *(unsigned char **)block = 0;
            __sys_free(block);
        }
    }
}
