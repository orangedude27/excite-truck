// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int gTireListTable;
extern int freeNewArrayBlock(int);
extern int constructNewArray(int, int, int, int);
extern int operatorNewArray(int, void *);
extern char sTireListHeapName[];

/* The global "tire_list" table is heap-allocated; the allocator returns a pointer
 * 0x10 past the block base, and freeNewArrayBlock is the matching free routine. */
#define gTireListBuffer  gTireListTable
#define memFree          freeNewArrayBlock
#define ALLOC_HEADER_SIZE 0x10

typedef struct TireEntry {
    unsigned int w[25];
} TireEntry;

#pragma push
#pragma scheduling 603
/* Build the global heap-allocated "tire_list" table (0x64 x 0x20-byte entries) and clear field 20 of each of the first 32 entries. */
void initTireListTable(void) {
    int i;
    gTireListBuffer = ((int (*)(int, int, int, int, int))constructNewArray)(
        operatorNewArray(0xC90, sTireListHeapName), 0, 0, 0x64, 0x20);
    for (i = 0; i < 32; i++) {
        ((TireEntry *)gTireListBuffer)[i].w[20] = 0;
    }
}
#pragma pop
/* Release the heap-allocated "tire_list" table (undoing its 0x10 allocator header)
 * and clear the global pointer. */
/* Release the heap-allocated tire-list table (undoing its 0x10 allocator header) and clear the global pointer. */ void freeTireListTable(void) {
    if (gTireListBuffer != 0) {
        memFree(gTireListBuffer - ALLOC_HEADER_SIZE);
    }
    gTireListBuffer = 0;
}
