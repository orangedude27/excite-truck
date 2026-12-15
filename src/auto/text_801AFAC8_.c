// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int lbl_8055E640;
extern int freeNewArrayBlock(int);
extern int constructNewArray(int, int, int, int);
extern int operatorNewArray(int, void *);
extern char lbl_803359E0[];

/* The global "tire_list" table is heap-allocated; the allocator returns a pointer
 * 0x10 past the block base, and freeNewArrayBlock is the matching free routine. */
#define gTireListBuffer  lbl_8055E640
#define memFree          freeNewArrayBlock
#define ALLOC_HEADER_SIZE 0x10

typedef struct TireEntry {
    unsigned int w[25];
} TireEntry;

volatile unsigned int fn_801AFAC8(void)
{
  int temp;
  lbl_8055E640 = ((int (*)(int, int, int, int, int)) constructNewArray)(fn_8012850C(0xC90, lbl_803359E0), 0, 0, 0x64, 0x20);
  {
    int off = 0;
    int i;
    for (i = 0; i < 2; i++)
    {
      *((int *) ((lbl_8055E640 + off) + 0x50)) = 0;
      temp = lbl_8055E640 + off;
      *((int *) (temp + 0xB4)) = 0;
      *((int *) ((lbl_8055E640 + off) + 0x118)) = 0;
      *((int *) ((lbl_8055E640 + off) + 0x17C)) = 0;
      *((int *) ((lbl_8055E640 + off) + 0x1E0)) = 0;
      *((int *) ((lbl_8055E640 + off) + 0x2A8)) = 0;
      *((int *) ((lbl_8055E640 + off) + 0x244)) = 0;
      *((int *) ((lbl_8055E640 + off) + 0x30C)) = 0;
      *((int *) ((lbl_8055E640 + off) + 0x50)) = 0;
      *((int *) ((lbl_8055E640 + off) + 0xB4)) = 0;
      *((int *) ((lbl_8055E640 + off) + 0x118)) = 0;
      *((int *) ((lbl_8055E640 + off) + 0x17C)) = 0;
      *((int *) ((lbl_8055E640 + off) + ((short) 0x1E0))) = 0;
      *((int *) ((lbl_8055E640 + off) + 0x244)) = 0;
      *((int *) ((lbl_8055E640 + off) + 0x2A8)) = 0;
      off += 0x320;
      *((int *) (((lbl_8055E640 + off) + 0x30C) & 0xFFFFFFFFFFFFFFFFu)) = 0;
      off += 0x320;
    }

  }
}
#pragma opt_strength_reduction reset
/* Release the heap-allocated "tire_list" table (undoing its 0x10 allocator header)
 * and clear the global pointer. */
void fn_801AFBE8(void) {
    if (gTireListBuffer != 0) {
        memFree(gTireListBuffer - ALLOC_HEADER_SIZE);
    }
    gTireListBuffer = 0;
}
