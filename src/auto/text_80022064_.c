// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Block sizes by size-class index: 4, 0xC, 0x14, 0x24, 0x34, 0x44 bytes. */
extern const int lbl_802ED860[];
#define sBlockSizes lbl_802ED860

/* Set up a fixed-size block pool: link it into the pool list, then thread the
   buffer into a free list of blocks. */
void initBlockPool(void *pool_, void *prevPool, void **nextLink, int sizeIndex, void *buffer, unsigned int bufferSize) {
    struct Node {
        void *prev;
        void **next;
        unsigned int entrySize;
        void *head;
        int unk10;
    };
    struct Node *pool = (struct Node *)pool_;
    unsigned int blockSize = sBlockSizes[sizeIndex];
    unsigned int blockStride = blockSize + 4;
    unsigned int blockCount = bufferSize / blockStride;
    unsigned int i;
    unsigned char *currentBlock = (unsigned char *)buffer;
    unsigned char *nextBlock;

    pool->prev = prevPool;
    pool->next = nextLink;
    ((struct Node *)prevPool)->next = pool_;
    *nextLink = pool_;
    pool->entrySize = blockSize;
    for (i = 0; i < blockCount - 1; i++) {
        nextBlock = currentBlock + blockStride;
        *(void **)currentBlock = pool_;
        *(void **)(currentBlock + 4) = nextBlock;
        currentBlock = nextBlock;
    }
    *(void **)currentBlock = pool_;
    *(void **)(currentBlock + 4) = 0;
    pool->head = buffer;
    pool->unk10 = 0;
}
