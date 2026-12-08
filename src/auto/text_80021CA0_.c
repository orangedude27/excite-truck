// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void SubBlock_merge_next(unsigned int *subBlock, void **freeListHead) {
    /* Merge subBlock with the following subblock when it is free, updating the
       combined size/flags, boundary tags, and removing the next subblock from
       the free list if needed. */
    unsigned int thisWord;
    unsigned int nextWord;
    unsigned int thisSize;
    unsigned int *nextBlock;
    unsigned int combinedSize;
    unsigned int combinedWord;
    thisWord = *subBlock;
    thisSize = thisWord & ~7u;
    nextBlock = (unsigned int *)((unsigned char *)subBlock + thisSize);
    nextWord = *nextBlock;
    if (nextWord & 2)
        return;
    combinedSize = thisSize + (nextWord & ~7u);
    combinedWord = (combinedSize & ~7u) | (thisWord & 7u);
    *subBlock = combinedWord;
    if (!(combinedWord & 2))
        *(unsigned int *)((unsigned char *)subBlock + combinedSize - 4) = combinedSize;
    if (!(*subBlock & 2))
        *(unsigned int *)((unsigned char *)subBlock + combinedSize) &= ~4;
    else
        *(unsigned int *)((unsigned char *)subBlock + combinedSize) |= 4;
    if (*freeListHead == nextBlock)
        *freeListHead = *(void **)((unsigned char *)*freeListHead + 12);
    if (*freeListHead == nextBlock)
        *freeListHead = 0;
    *(void **)((unsigned char *)*(void **)((unsigned char *)nextBlock + 12) + 8) = *(void **)((unsigned char *)nextBlock + 8);
    *(void **)((unsigned char *)*(void **)((unsigned char *)nextBlock + 8) + 12) = *(void **)((unsigned char *)nextBlock + 12);
}
