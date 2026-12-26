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
    unsigned int origsize = ths->size & ~7;
    int isfree = !(ths->size & 2);
    int isprevalloc = ths->size & 4;
    SubBlock *np = (SubBlock *)((unsigned char *)ths + sz);
    Block *bp = (Block *)(((unsigned int)ths->block & ~1) | 1);
    int this_alloc;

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

void *Block_subBlock(void *arg0, unsigned int size, unsigned int *outMax) {
    unsigned int *heap = (unsigned int *)arg0;
    unsigned int *head;
    unsigned int *blk;
    unsigned int *newb;
    unsigned int cur, maxSize;
    unsigned int w0, rem, t;
    int hasNext, nextBit;
    unsigned char *end;

    head = *(unsigned int **)((unsigned char *)heap + (heap[3] & ~7) - 4);
    if (head == 0) {
        heap[2] = 0;
        return 0;
    }
    blk = head;
    cur = blk[0] & ~7;
    maxSize = cur;
    while (cur < size) {
        blk = (unsigned int *)blk[3];
        cur = blk[0] & ~7;
        if (maxSize < cur) maxSize = cur;
        if (head == blk) {
            heap[2] = maxSize;
            if (outMax != 0) *outMax = maxSize - 8;
            return 0;
        }
    }
    if (cur - size >= 0x50) {
      unsigned int *newb;
        newb = (unsigned int *)((unsigned char *)blk + size);
        w0 = blk[0];
        t = (blk[1] & ~1) | 1;
        rem = w0 & ~7;
        blk[1] = t;
        hasNext = !(w0 & 2);
        blk[0] = size;
        if (w0 & 4) blk[0] |= 4;
        nextBit = !hasNext;
        if (nextBit) {
            blk[0] |= 2;
            newb[0] |= 4;
        } else {
            newb[-1] = size;
        }
        newb[1] = t;
        rem = rem - size;
        newb[0] = rem;
        if (nextBit) newb[0] |= 4;
        if (nextBit) {
            newb[0] |= 2;
            *(unsigned int *)((unsigned char *)newb + rem) |= 4;
        } else {
            *(unsigned int *)((unsigned char *)newb + rem - 4) = rem;
        }
        if (hasNext) {
            unsigned int *n = (unsigned int *)blk[3];
            newb[3] = (unsigned int)n;
            n[2] = (unsigned int)newb;
            newb[2] = (unsigned int)blk;
            blk[3] = (unsigned int)newb;
        }
    }
    *(unsigned int **)((unsigned char *)heap + (heap[3] & ~7) - 4) = (unsigned int *)blk[3];
    w0 = blk[0];
    blk[0] = w0 | 2;
    *(unsigned int *)((unsigned char *)blk + (w0 & ~7)) |= 4;
    end = (unsigned char *)heap + (heap[3] & ~7);
    if (*(unsigned int **)(end - 4) == blk) *(unsigned int **)(end - 4) = (unsigned int *)blk[3];
    if (*(unsigned int **)(end - 4) == blk) {
        *(unsigned int *)(end - 4) = 0;
        heap[2] = 0;
    } else {
        ((unsigned int *)blk[3])[2] = blk[2];
        ((unsigned int *)blk[2])[3] = blk[3];
    }
    if (outMax != 0) *outMax = (blk[0] & ~7) - 8;
    return blk;
}
