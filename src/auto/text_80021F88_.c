// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int Block_subBlock(void*, unsigned int, int*);
int allocFromExistingBlocks(void** list, unsigned int size, int* outMax) {
    /* memAlloc's scan-only sibling: allocate `size` bytes (rounded up to a
     * multiple of 8, minimum 0x50) from the circular block list at *list
     * without ever linking a new block.  *outMax receives the largest free
     * capacity (block max_size - 8) seen while scanning, so the caller can
     * retry smaller.  Returns the data pointer (8 bytes past the subblock
     * header) on success, 0 when the list is empty or nothing fits. */
    void* block;
    int sub;
    size = (size + 15) & ~7;
    if (size < 0x50) size = 0x50;
    *outMax = 0;
    block = *list;
    if (!block) return 0;
    for (;;) {
        if (size <= *(unsigned int *)((char *)block + 8)) {
            sub = Block_subBlock(block, size, 0);
            if (sub) {
                *list = block;
                break;
            }
        }
        if (*(unsigned int *)((char *)block + 8) > 8
            && *(unsigned int *)outMax < *(unsigned int *)((char *)block + 8) - 8) {
            *(unsigned int *)outMax = *(unsigned int *)((char *)block + 8) - 8;
        }
        block = *(void **)((char *)block + 4);
        if (block == *list) return 0;
    }
    return sub + 8;
}
