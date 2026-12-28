// Scan-only sibling of memAlloc (0x80021D48) in the game's Block/SubBlock allocator:
// tries to serve a request from the blocks already on the circular list, never linking
// a fresh one. See allocFromExistingBlocks below; Block_subBlock is defined in
// text_80021948_.c.

extern void* Block_subBlock(void*, unsigned int, unsigned int*);
int allocFromExistingBlocks(void** list, unsigned int size, int* outMax) {
    /* memAlloc's scan-only sibling: allocate `size` bytes (rounded up to a
     * multiple of 8, minimum 0x50) from the circular block list at *list
     * without ever linking a new block.  *outMax receives the largest free
     * capacity (block max_size - 8) seen while scanning, so the caller can
     * retry smaller.  Returns the data pointer (8 bytes past the subblock
     * header) on success, 0 when the list is empty or nothing fits. */
    void* block;
    char* sub;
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
    return (int)(sub + 8);
}
