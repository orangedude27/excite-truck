// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct Block Block;
typedef struct SubBlock SubBlock;

struct Block {
    Block *prev;
    Block *next;
    unsigned int max_size;
    unsigned int size;
};

struct SubBlock {
    unsigned int size;
    Block *block;
    SubBlock *prev;
    SubBlock *next;
};

/* No-op default constructor for the eight 0x70-byte tips-camera slots: initTipsCameras
   hands it to constructArray instead of a real constructor, so each slot is left untouched. */
void tipsCameraDefaultCtor(void) {
}

static inline void SubBlock_split(SubBlock *ths, unsigned int sz) {
    int isfree;
    int isprevalloc;
    SubBlock *np;
    Block *bp;
    unsigned int origsize;
    int this_alloc;

    origsize = ths->size & ~7;
    isfree = !(ths->size & 2);
    isprevalloc = ths->size & 4;
    np = (SubBlock *)((unsigned char *)ths + sz);
    bp = (Block *)(((unsigned int)ths->block & ~1) | 1);

    ths->block = bp;
    ths->size = sz;
    if (isprevalloc)
        ths->size |= 4;
    this_alloc = !isfree;
    if (this_alloc) {
        ths->size |= 2;
        np->size |= 4;
    } else {
        ((unsigned int *)np)[-1] = sz;
    }
    np->block = bp;
    origsize -= sz;
    np->size = origsize;
    if (this_alloc)
        np->size |= 4;
    if (this_alloc) {
        np->size |= 2;
        *(unsigned int *)((unsigned char *)np + origsize) |= 4;
    } else {
        *(unsigned int *)((unsigned char *)np + origsize - 4) = origsize;
    }
    if (isfree) {
        np->next = ths->next;
        np->next->prev = np;
        np->prev = ths;
        ths->next = np;
    }
}

static inline void Block_unlink(Block *ths, SubBlock *sb) {
    SubBlock **st = (SubBlock **)((unsigned char *)ths + (ths->size & ~7) - 4);
    if (*st == sb)
        *st = sb->next;
    if (*st == sb) {
        *st = 0;
        ths->max_size = 0;
    } else {
        sb->next->prev = sb->prev;
        sb->prev->next = sb->next;
    }
}

/* Carves a sub-block of at least `size` out of a block's free list: splits the first big-enough sub-block, unlinks it, marks it allocated, and records the largest free size seen; returns 0 when the list ran out. */ void *Block_subBlock(void *block, unsigned int size, unsigned int *outMax) {
    Block *blk = (Block *)block;
    SubBlock *first;
    SubBlock *found;
    unsigned int foundSize;
    unsigned int maxSize;

    first = *(SubBlock **)((unsigned char *)blk + (blk->size & ~7) - 4);
    if (first == 0) {
        blk->max_size = 0;
        return 0;
    }
    found = first;
    foundSize = found->size & ~7;
    maxSize = foundSize;
    while (foundSize < size) {
        found = found->next;
        foundSize = found->size & ~7;
        if (maxSize < foundSize)
            maxSize = foundSize;
        if (found == first) {
            blk->max_size = maxSize;
            if (outMax != 0)
                *outMax = maxSize - 8;
            return 0;
        }
    }
    if (foundSize - size >= 0x50)
        SubBlock_split(found, size);
    *(SubBlock **)((unsigned char *)blk + (blk->size & ~7) - 4) = found->next;
    {
        unsigned int w0 = found->size;
        found->size = w0 | 2;
        *(unsigned int *)((unsigned char *)found + (w0 & ~7)) |= 4;
    }
    Block_unlink(blk, found);
    if (outMax != 0)
        *outMax = (found->size & ~7) - 8;
    return found;
}
