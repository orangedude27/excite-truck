// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned int lbl_802ED860[];
extern void *memAlloc(void *, unsigned int, unsigned int *);
extern void *allocFromExistingBlocks(void *, unsigned int, unsigned int *);
extern void initBlockPool(void *, void *, void *, int, void *, int);
/* Allocate a small block of at least `size` bytes from the size-class allocator
 * based at `allocator`: pick the first class in lbl_802ED860 whose capacity fits,
 * lazily build its block pool (allocFromExistingBlocks / memAlloc), and return the
 * payload pointer, writing the class block size through `outSize` (0 on failure). */
void *allocSmallBlock(void *allocator, unsigned int size, unsigned int *outSize)
{
  unsigned int spC;
  unsigned int sp8;
  unsigned int *p = lbl_802ED860;
  unsigned char *pool;
  int i = 0;
  unsigned char *p29;
  unsigned int cnt;
  unsigned int n23;
  unsigned int sz;
  unsigned int sz2;
  int r8;
  unsigned char *h;
  unsigned char *r5;
    
  while (size > (*p))
  {
    p++;
    i++;
  }

  pool = ((unsigned char *) allocator) + (i * 8);
  h = *((unsigned char **) (pool + 8));
  if ((h == 0) || ((*((unsigned int *) (h + 0xC))) == 0))
  {
    cnt = 0xFEC / (*(volatile unsigned int *)((char *)lbl_802ED860 + (i * 4)) + 4);
    if (cnt > 0x100)
    {
      cnt = 0x100;
    }
    n23 = cnt;
    {
      char *tbl = (char *)lbl_802ED860;
      unsigned int i4 = i * 4;
      sz = (0, (*((volatile unsigned int *) (tbl + i4))) + 4);
      while (cnt >= 10)
      {
        p29 = (unsigned char *) allocFromExistingBlocks(allocator, (cnt * sz) + 0x14, &spC);
        if (p29 != 0)
        {
          break;
        }
        if (spC > 0x14)
        {
          cnt = (spC - 0x14) / sz;
        }
        else
        {
          cnt = 0;
        }
      }

      if (p29 == 0)
      {
        cnt = *(unsigned int *) (tbl + i4) + 4;
        sz2 = *(unsigned int *) (tbl + i4) + 0x18;
        for (;;)
        {
          unsigned int temp;
          p29 = (unsigned char *) memAlloc(allocator, (n23 * cnt) + 0x14, &sp8);
          if (p29 != 0)
          {
            break;
          }
          temp = sp8 / sz2;
          n23 = temp;
          if (n23 < 10)
          {
            if (outSize != 0)
            {
              *outSize = 0;
            }
            return 0;
          }
        }

      }
    }
    {
      cnt = *((unsigned int *) (p29 - 4));
      if ((cnt & 1) == 0)
      {
        r8 = *((int *) (cnt + 8));
      }
      else
      {
        r8 = ((*((unsigned int *) (p29 - 8))) & (~7)) - 8;
      }
    }
    if ((*((void **) (pool + 8))) == 0)
    {
      *((void **) (pool + 8)) = p29;
      *((void **) (pool + 4)) = p29;
    }
    initBlockPool(p29, *((void **) (pool + 4)), *((void **) (pool + 8)), i, p29 + 0x14, r8 - 0x14);
    *((void **) (pool + 8)) = p29;
  }
  h = *((unsigned char **) (pool + 8));
  r5 = *((unsigned char **) (h + 0xC));
  *((unsigned int *) (h + 0xC)) = *((unsigned int *) (r5 + 4));
  h = *((unsigned char **) (pool + 8));
  *((int *) (h + 0x10)) = (*((int *) (h + 0x10))) + 1;
  h = *((unsigned char **) (pool + 8));
  if ((*((unsigned int *) (h + 0xC))) == 0)
  {
    *((unsigned int *) (pool + 8)) = *((unsigned int *) (h + 4));
    *((unsigned int *) (pool - -4)) = *((unsigned int *) ((*((unsigned char **) (pool + 4))) + 4));
  }
  if (outSize != 0)
  {
    *outSize = lbl_802ED860[i];
  }
  return r5 + 4;
}
