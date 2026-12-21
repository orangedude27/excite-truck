#define NULL 0
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *skagTableSelectionFilter;
extern void fn_80128668(void *);
extern void freeNewArrayBlock(int);
extern void destroySkagBlock(void *);
extern int getSkagbagTable(int, int);
extern unsigned short sSkagRecordIdCounter;
extern int isSkagbagItem(void *);
extern int sRadName;
__declspec(section ".sdata") extern int sRadName;
extern int gSkagbagTables[128];
extern char lbl_8034A408[];
extern void *getQuietValueFile(void *);
extern void releaseValueFile(void *);
extern void *operatorNew(int, void *);
extern float randFloatInRange(int, float, float);
extern void *memset(void *, int, unsigned int);
extern float lbl_80564C48;
extern void *operatorNewArray(int, void *);
extern char lbl_8055CE08[];
__declspec(section ".sdata") extern char lbl_8055CE08[];
__declspec(section ".sdata") extern int gSkagList[];
extern float lbl_80564C30;
extern float lbl_80564C40;
extern float lbl_80564C44;
extern unsigned short lbl_80564C38, lbl_80564C3A, lbl_80564C3C, lbl_80564C3E;
extern int randomIntInRange(int, int, int);
extern void *constructNewArray(void (*)(void), int, int, int);
extern void skagCellNoopInit(void);
extern float lbl_802FAAD0[];
extern int gSkagList[];
extern int fn_802B475C(void *);
extern void *fn_802B47A0(void *, int *, void *, int, int **);
extern int getSkagCellAddress(int, int, int);
extern void *findSkagbagRadItem(void *);
#define GRID (*(int **)gSkagList)
typedef int (*VFn)(void *, void *);
#define VT(o, i) ((VFn)(*(void ***)(o))[i])

/* One block of skag records: constructNewArray's record array plus its header, as
 * fn_802B40F8 and fn_802B47A0 build them.  All four fields are kept as words
 * because the shutdown code clears them with one zero register. */
typedef struct SkagBlock_802B4BDC {
    int records;   /* +0x00 void *records: the array of 0x24-byte skag records */
    int used;      /* +0x04 records taken from the array */
    int capacity;  /* +0x08 records the array holds */
    int end;       /* +0x0C void *end: delete[]'d when the block goes away */
} SkagBlock_802B4BDC;

/* The list of those blocks that gSkagList points at. */
typedef struct SkagList_802B4BDC {
    int blocks;    /* +0x00 void **blocks: array of SkagBlock pointers */
    int count;     /* +0x04 blocks in the array */
    int capacity;  /* +0x08 */
    int base;      /* +0x0C void *base: the blocks array, as destroySkagList frees it */
} SkagList_802B4BDC;

/* Read through volatile: the game reloads the list pointer on every test. */
#define SKAG_LIST (*(SkagList_802B4BDC * volatile *)gSkagList)

/* One cell of a skagbag lookup table: what is at a (x, y) point (getSkagCellAddress
 * indexes them) and how many records it holds (getSkagbagCellItem checks it). */
typedef struct SkagCell_802B4BDC {
    int object;    /* +0x00 void *object */
    int count;     /* +0x04 */
} SkagCell_802B4BDC;

/* A 32x32 lookup table, allocated 0x2004 bytes: the byte at +0x2000 says the
 * cells hold objects that freeSkagTableBlock has to delete first.  The 128 tables of
 * gSkagbagTables are indexed by the size of the skagbag they cover. */
typedef struct SkagTable_802B4BDC {
    SkagCell_802B4BDC cells[0x400];
    unsigned char holdsObjects;  /* +0x2000 */
} SkagTable_802B4BDC;
/* Scalar deleting destructor helper: clears the object's three-word header
 * {+0x00,+0x04,+0x08} to zero, and frees the object when deletingFlag > 0.
 * The redundant null check is intentional (matches the original). */
/* Scalar deleting destructor for gMaterialSetRegistry: zeroes the registry's first three words, and frees the object when deletingFlag > 0. */ void *destroyMaterialSetRegistry(void *registry, int deletingFlag) {
    if (registry != NULL) {
        if (registry != NULL) {
            *(int *)registry = 0;
            *((int *)registry + 1) = 0;
            *((int *)registry + 2) = 0;
        }
        if (deletingFlag > 0)
            fn_80128668(registry);
    }
    return registry;
}

int stricmp(const char *, const char *);
extern char sSkagbagName[];
__declspec(section ".sdata") extern char sSkagbagName[];
#pragma push
#pragma cplusplus on
/* Returns 1 when the material item's virtual name (getName) equals sSkagbagName ("skagbag"). */ extern "C" int isSkagbagItem(void *namedItem) {
    /* RealName: UMatItem_IsSkagbag (returns nonzero if the item's name is "skagbag"). */
    class UMatNamedItem {
    public:
        virtual const char *getName();
    };
    return stricmp((char *)&sSkagbagName, ((UMatNamedItem *)namedItem)->getName()) == 0;
}
#pragma cplusplus reset
#pragma pop
/* Take the next skag record ID: return the current 16-bit counter value and increment it. */
unsigned short takeNextSkagRecordId(void) {
    unsigned short id = sSkagRecordIdCounter;
    sSkagRecordIdCounter = id + 1;
    return id;
}

#pragma push
#pragma cplusplus on
#pragma scheduling invalid_target
#pragma dont_inline on
/* Return the first list element named "skagbag" (isSkagbagItem) whose check("rad") returns 1, or NULL. */ extern "C" void *findSkagbagRadItem(void *list) {
    /* Find the first list element whose name matches sSkagbagName (via
     * isSkagbagItem) and whose check(&sRadName "rad") returns 1. */
    class Object {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual int check(int *);
    };
    class List {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
        virtual void f12();
        virtual void f13();
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void f21();
        virtual void *get(int);
    };
    void *item;
    int index = 0;

    goto get_next;
check:
    if (isSkagbagItem(item) != 0) {
        if (((Object *)item)->check(&sRadName) == 1)
            goto done;
    }
    index += 1;
get_next:
    item = ((List *)list)->get(index);
    if (item != 0)
        goto check;
done:
    return item;
}
#pragma dont_inline off
#pragma cplusplus reset
#pragma pop
/* Returns the cached skag table entry for index arg0 when allowed by the current selection filter. */
/* Returns the skagbag table at index when the table exists and matches the current selection filter (-1 = any); otherwise 0. */ int getSkagbagTable(int index, int selector) {
    int table;
    if (index >= 0 && (unsigned int)index < 0x80) {
        table = gSkagbagTables[index];
        if (table != 0) {
            if ((int)skagTableSelectionFilter == -1 || selector == (int)skagTableSelectionFilter) {
                return table;
            }
        }
    }
    return 0;
}

#pragma push
#pragma cplusplus on
#pragma processor 750
#pragma use_lmw_stmw off
#pragma inline_depth(0)
#pragma dont_inline on
extern "C" void fn_802B40F8(void)
{
  class ValNode {
  public:
    virtual void *getSection(const char *);
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual int getInt(const void *);
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void *getItem(int);
  };
  float st[2];
  unsigned short sel[4];
  float d[2];
  int sp20[4];
  int *sp30[4];
  char *cb = lbl_8034A408;
  float *tab = lbl_802FAAD0;
  void *obj;
  void *list;
  int *grid;
  void *sub;
  int i;
  int k;
  int a;
  int b;
  float f29;
  float f30;
  float f31;
  float f28;
  int *blk;
  int *arr2;
  int sz;
  void *m;
  char *rec;
  int tries;
  unsigned short s;

  obj = getQuietValueFile(cb + 0x4C);
  list = ((ValNode *)obj)->getSection(cb + 0x58);
  if (list != NULL)
  {
    int count = ((ValNode *)list)->getInt(cb + 0x68);
    grid = (int *)operatorNew(0x10, cb + 0x78);
    if (grid != NULL)
    {
      void *p = operatorNewArray(count * 4, lbl_8055CE08);
      grid[0] = (int)p;
      grid[2] = count;
      grid[1] = 0;
      grid[3] = (int)p;
    }
    GRID = grid;
    sub = findSkagbagRadItem(list);
    f29 = lbl_80564C30;
    f30 = lbl_80564C40;
    f31 = lbl_80564C44;
    f28 = lbl_80564C48;
    float (*tab2)[2] = (float (*)[2])(tab + 8);
    for (i = 0; i < GRID[2]; i++)
    {
      blk = (int *)operatorNew(0x10, cb + 0x88);
      if (blk != NULL)
      {
        int w = ((ValNode *)sub)->getInt(cb + 0x98);
        w = ((w * 2) - w) / 10;
        int h = ((ValNode *)sub)->getInt(cb + 0xA4);
        int maxCnt = (((h * 2) - h) / 10) + 1;
        int cnt = randomIntInRange(0, w, maxCnt);
        void *mem = operatorNewArray((cnt * 0x24) + 0x10, lbl_8055CE08);
        blk[0] = (int)((void *(*)(void *, void (*)(void), int, int, int))constructNewArray)(mem, skagCellNoopInit, 0, 0x24, cnt);
        blk[2] = cnt;
        blk[1] = 0;
        blk[3] = blk[0];
        if (cnt > 0)
        {
          for (k = 0; k < blk[2]; k++)
          {
            rec = ((char *)blk[0]) + (blk[1] * 0x24);
            blk[1]++;
            tries = 0;
            while (tries++ < 500)
            {
              int j;
              bool hit;
              *((float *)rec) = randFloatInRange(0, lbl_80564C44, lbl_80564C30);
              *((float *)(rec + 4)) = randFloatInRange(0, lbl_80564C44, lbl_80564C30);
              hit = false;
              for (j = 0; !hit && (j < (blk[1] - 1)); j++)
              {
                float dy = (*((float *)((((char *)blk[0]) + (k * 0x24)) + 4))) - (*((float *)(rec + 4)));
                float dx = (*((float *)(((char *)blk[0]) + (k * 0x24)))) - (*((float *)rec));
                d[0] = dx;
                d[1] = dy;
                hit = ((dx * dx) + (dy * dy)) > f28;
              }
              if (!hit)
                break;
            }
            *((short *)(rec + 8)) = takeNextSkagRecordId();
            memset(rec + 0xC, 0, 0x18);
          }
        }
        {
          float f4 = f29 * f30;
          for (k = 0; k < blk[1]; k++)
          {
            unsigned short code = 0;
            char *t = ((char *)blk[0]) + (k * 0x24);
            float ax = (*((float *)t)) - f4;
            float ay = (*((float *)(t + 4))) - f4;
            bool c1 = (ax + ay) > f31;
            bool c2 = ((-ax) + ay) > f31;
            if (c1)
              code |= 1;
            if (c2)
              code |= 2;
            sel[0] = lbl_80564C38;
            sel[1] = lbl_80564C3A;
            sel[2] = lbl_80564C3C;
            sel[3] = lbl_80564C3E;
            s = sel[code];
            *((unsigned short *)(t + 0xA)) = s;
            float v = ((*((float *)(t + 4))) - f4) / f29;
            float u = ((*((float *)t)) - f4) / f29;
            st[1] = v;
            st[0] = u;
            float nx = (tab2[s][0] * u) + (tab2[s][1] * v);
            float ny = (tab2[(s + 1) & 3][0] * u) + (tab2[(s + 1) & 3][1] * v);
            *((float *)t) = nx;
            *((float *)(t + 4)) = ny;
          }
        }
      }
      {
        int c = GRID[1];
        int *arr = (int *)GRID[0];
        GRID[1] = c + 1;
        arr[c] = (int)blk;
      }
    }

    arr2 = (int *)operatorNew(0x2004, cb + 0xB0);
    if (arr2 != NULL)
    {
      void *g = GRID;
      for (a = 0; a < 0x20; a++)
      {
        for (b = 0; b < 0x20; b++)
        {
          int *e = (int *)((((char *)arr2) + (((a & 0xFFFFu) * 8) & 0xF8)) + ((((short)b) << 8) & 0x1F00));
          e[0] = fn_802B475C(g);
          e[1] = 0;
        }
      }
      *(((char *)arr2) + 0x2000) = 0;
    }
    gSkagbagTables[1] = (int)arr2;
    k = 0;
    while ((m = ((ValNode *)list)->getItem(k)) != NULL)
    {
      if (isSkagbagItem(m) != 0)
      {
        sz = ((ValNode *)m)->getInt(&sRadName);
        if (sz >= 0 && (unsigned int)sz < 0x80 && sz != 1)
        {
          int *t = (int *)operatorNew(0x2004, cb + 0xBC);
          if (t != NULL)
          {
            int base = gSkagbagTables[sz / 2];
            int x;
            int y;
            memset(t, 0, 0x2000);
            for (x = 0; x < 0x20; x += sz)
            {
              for (y = 0; y < 0x20; y += sz)
              {
                void *res;
                int *ox = (int *)tab;
                int *oy = (int *)tab + 4;
                for (b = 0; b < 4; b++)
                {
                  int *c = (int *)getSkagCellAddress(base, (short)(x + ((sz * ox[b]) / 2)), (short)(y + ((sz * oy[b]) / 2)));
                  sp20[b] = c[0];
                  sp30[b] = c + 1;
                }
                res = operatorNew(0x10, cb + 0xC8);
                if (res != NULL)
                {
                  res = fn_802B47A0(res, sp20, m, sz, sp30);
                }
                *((int *)getSkagCellAddress((int)t, (short)x, (short)y)) = (int)res;
                ((int *)getSkagCellAddress((int)t, (short)x, (short)y))[1] = 0;
              }
            }
            *(((char *)t) + 0x2000) = 1;
          }
          gSkagbagTables[sz] = (int)t;
        }
      }
      k++;
    }
  }
  releaseValueFile(obj);
  skagTableSelectionFilter = (void *)(-1);
}
#pragma cplusplus reset
#pragma pop
int randomIntInRange(int, int, int);
#pragma push
#pragma cplusplus on
extern "C" int randomIntInRange(int, int, int);
extern "C" int fn_802B475C(void* arg0) {
    int index = randomIntInRange(0, 0, *(int*)((char*)arg0 + 4));
    int temp;
    temp = ((int*)*(void**)arg0)[index];
    return temp;
}
#pragma cplusplus reset
#pragma pop
extern void skagCellNoopInit(void);
extern void *memcpy(void *, const void *, unsigned int);
extern int randomIntInRange(int, int, int);
extern void *operatorNewArray(int, void *);
extern void *constructNewArray(void (*)(void), int, int, int);
extern char lbl_8034A4A0[];
extern char lbl_8034A4AC[];
extern char lbl_8055CE08[];
extern float lbl_80564C30;
extern float lbl_80564C40;
extern float lbl_80564C44;
extern unsigned short lbl_80564C38, lbl_80564C3A, lbl_80564C3C, lbl_80564C3E;
extern float lbl_802FAAD0[];
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void *fn_802B47A0(void *arg0, int *arg1, void *arg2, int arg3, int **arg4)
{
  int __repair_literal;
  int sp[4];
  float st[2];
  unsigned short sel[4];
  float quad[4];
  int *out = (int *) arg0;
  int cnt;
  int n;
  int lane;
  int __repair_result_lane;
  int tries;
  int k;
  int t1;
  int q2;
  float f28;
  float f27;
  float f29;
  float f30;
  float f25;
  float f26;
  float *tab = lbl_802FAAD0;
  int (**vt)(void *, void *) = *((int (***)(void *, void *)) arg2);
  int temp;
  __repair_literal = vt[7](arg2, lbl_8034A4A0);
  lane = arg3 * __repair_literal;
  __repair_literal = (arg3 * lane) / 10;
  lane = vt[7](arg2, lbl_8034A4AC);
  temp = ((arg3 * (arg3 * lane)) / 10) + 1;
  lane = temp;
  cnt = randomIntInRange(0, __repair_literal, lane);
  operatorNewArray(((cnt * 0x24) & 0xFFu) + 0x10, lbl_8055CE08);
  ((int *) arg0)[0] = (int) constructNewArray(skagCellNoopInit, 0, 0x24, cnt);
  ((int *) arg0)[3] = ((int *) arg0)[0];
  ((int *) arg0)[1] = 0;
  f28 = ((float) (arg3 / 2)) * lbl_80564C30;
  f27 = ((float) arg3) * lbl_80564C30;
  sp[0] = (sp[1] = (sp[2] = (sp[3] = 0)));
  ((int *) arg0)[2] = cnt;
  __repair_result_lane = randomIntInRange(0, 0, 4);
  f29 = lbl_80564C40;
  f30 = f28 * f29;
  f25 = f27 * f29;
  f26 = lbl_80564C44;
  for (k = 0; k < out[2]; k++)
  {
    char *src;
    char *dst;
    float x;
    float y;
    float nx;
    float ny;
    float ex;
    float ey;
    float u;
    float v;
    float d0;
    unsigned short code;
    unsigned short s;
    int *lanep;
    tries = 0;
    do
    {
      if (1)
      {
        lane = (lane + 1) & 3;
      }
      tries++;
    }
    while (((tries + 1) <= 100) && (sp[lane] >= ((int *) arg1[lane])[1]));
    lanep = (int *) arg1[lane];
    k = out[1] * 0x24; dst = ((char *) out[0]) + k;
    src = ((char *) lanep[0]) + (sp[lane] * 0x24);
    out[1]++;
    *((unsigned short *) (dst + 8)) = *((unsigned short *) (src + 8));
    memcpy(dst + 0xc, src + 0xc, 0x18);
    s = *((unsigned short *) (src + 0xa));
    x = ((*((float *) src)) * f28) * f29;
    y = ((*((float *) (src + 4))) * f28) * f29;
    __repair_literal = 2;
    nx = (f30 + (tab[8 + ((((s * __repair_literal) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu)] * x)) + (tab[8 + (((s + 1) & 3) * 2)] * y);
    ny = (f30 + (tab[9 + (s * 2)] * x)) + (tab[9 + (((s + 1) & 3) * 2)] * y);
    quad[0] = nx;
    quad[1] = ny;
    ex = nx + (f28 * ((float) tab[lane]));
    ey = ny + (f28 * ((float) tab[4 + lane]));
    quad[2] = ex;
    quad[3] = ey;
    d0 = ex - f25;
    code = 0;
    t1 = ((d0 + (ey - f25)) >= f26);
    q2 = (((-d0) + (ey - f25)) >= f26);
    if (t1)
    {
      code |= 1;
    }
    if (q2)
    {
      code |= 2;
    }
    sel[0] = lbl_80564C38;
    sel[1] = lbl_80564C3A;
    sel[2] = lbl_80564C3C;
    sel[3] = lbl_80564C3E;
    u = (quad[2] - f25) / f27;
    v = (quad[3] - f25) / f27;
    st[1] = v;
    s = sel[code];
    st[0] = u;
    *((unsigned short *) (dst + 0xa)) = s;
    sp[lane] += 1;
    *((float *) dst) = (tab[8 + (s * 2)] * u) + (tab[9 + (s * 2)] * v);
    *((float *) (dst + 4)) = (tab[8 + (((s + 1) & 3) * 2)] * u) + (tab[9 + (((s + 1) & 3) * 2)] * v);
  }

  *arg4[0] = sp[0];
  *arg4[1] = sp[1];
  *arg4[2] = sp[2];
  *arg4[3] = sp[3];
  return arg0;
}
#pragma pop
/* Return the address of the SkagCell at grid coords (x, y) in the 32x32 table at `base`: both coords wrap mod 32, cells are 8 bytes. */
int getSkagCellAddress(int base, int x, int y) {
    return base + (((x & 0x1F) + ((y << 5) & 0x3E0)) << 3);
}

/* No-op element constructor for the grid record arrays allocated with
 * constructNewArray (0x24-byte records); the records need no initialization. */
/* No-op element constructor passed to constructNewArray for each 0x24-byte skagbag cell record. */ void skagCellNoopInit(void) {}

extern int gSkagList[];
extern void freeSkagTableBlock(void *);
extern void destroySkagList(void *);
__declspec(section ".sdata") extern int gSkagList[];
#pragma push
#pragma scheduling invalid_target
/* Frees everything the skagbag tables hold: first the cell objects of each of
 * the 128 lookup tables of gSkagbagTables, then every record block of the skag
 * list at gSkagList and the list itself. */
void freeSkagbagTables(void) {
    SkagBlock_802B4BDC *block;
    int zeroWord;
    int byteOffset;
    SkagTable_802B4BDC **table;
    int tableIndex;
    int blockIndex;

    tableIndex = 0;
    table = (SkagTable_802B4BDC **)gSkagbagTables;
    do {
        freeSkagTableBlock(table);
        tableIndex += 1;
        table += 1;
    } while ((unsigned int)tableIndex < 0x80);

    blockIndex = 0;
    byteOffset = 0;
    zeroWord = 0;
    goto check_count;
loop:
    block = *(SkagBlock_802B4BDC **)((char *)SKAG_LIST->blocks + byteOffset);
    if (block != 0) {
        if (block != 0) {
            int end = block->end;
            if (end != 0)
                freeNewArrayBlock(end - 0x10);
            if (block != 0) {
                block->records = zeroWord;
                block->used = zeroWord;
                block->capacity = zeroWord;
            }
        }
        fn_80128668(block);
    }
    byteOffset += 4;
    blockIndex += 1;
check_count:
    if (blockIndex < SKAG_LIST->count)
        goto loop;
    destroySkagList(gSkagList);
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Free the 0x400-entry skag table block owned by *owner, destroying each entry first when the block's active flag is set, then clear *owner. */ void freeSkagTableBlock(void *owner) {
    /* Free the 0x400-entry block owned by *owner, finalizing each entry if active. */
    unsigned int entryIndex;
    char *entry;
    void *block;

    block = *(void **)owner;
    if (block != 0) {
        if (block != 0) {
            if (*(unsigned char *)((char *)block + 0x2000) != 0) {
                entryIndex = 0;
                entry = (char *)block;
                do {
                    int hasMore;
                    destroySkagBlock(entry);
                    entryIndex += 1;
                    hasMore = entryIndex < 0x400;
                    entry += 8;
                    if (!hasMore)
                        break;
                } while (1);
            }
            fn_80128668(block);
        }
        *(void **)owner = 0;
    }
}
#pragma pop
/* Destroy the object pointed to by *owner (freeing its buffer at offset 0xC,
   clearing its first three fields, and freeing the object), then clear *owner. */
/* Free *owner's skag block: release its buffer (offset 0xC) when nonzero, clear its first three fields, free the block, then null *owner. */ void destroySkagBlock(void *owner) {
    void *block = *(void **)owner;
    if (block != NULL) {
        if (block != NULL) {
            if (block != NULL) {
                int bufferSize = ((int *)block)[3];
                if (bufferSize != 0) {
                    freeNewArrayBlock(bufferSize - 0x10);
                }
                if (block != NULL) {
                    ((int *)block)[0] = 0;
                    ((int *)block)[1] = 0;
                    ((int *)block)[2] = 0;
                }
            }
            fn_80128668(block);
        }
        *(void **)owner = NULL;
    }
}

/* Destroy the skagbag object stored at `slot`: free its owned buffer, clear its first three fields, delete it, and clear the slot. */ void destroySkagList(void *slot) {
    /* Destroys the object stored at *arg0: frees its owned buffer, clears its
       first three fields, frees the object, and clears the slot. */
    void *object = *(void **)slot;
    if (object != NULL) {
        if (object != NULL) {
            freeNewArrayBlock(((int *)object)[3]);
            if (object != NULL) {
                ((int *)object)[0] = 0;
                ((int *)object)[1] = 0;
                ((int *)object)[2] = 0;
            }
            fn_80128668(object);
        }
        *(void **)slot = NULL;
    }
}

void resetSkagTableSelectionFilter(void) {
    /* Clear the skag-table selection filter (all-bits set) so every entry is accepted by getSkagbagTable. */
    skagTableSelectionFilter = (void*)-1;
}

/* Set the skag-table selection filter (see getSkagbagTable): -1 accepts every
   entry, otherwise only entries whose selector matches this value. */
/* Sets the skag-table selection filter used by getSkagbagTable: (void*)-1 accepts every entry, otherwise only entries whose selector matches. */ void setSkagTableSelectionFilter(void* selector) {
    skagTableSelectionFilter = selector;
}

extern int getSkagbagFieldData(int, unsigned short, int);
#pragma push
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Refresh the cached field pointers (record+0xC) for every record in all 128 skagbag tables, using getSkagbagFieldData lookups. */ void refreshSkagbagFieldCache(int context, int unused) {
    unsigned int slotIndex;
    int fieldIndex;
    int *record;
    int recordCount;
    int *table;
    int recordOffset;
    int *fieldOut;
    char *slot;
    int *recordSet;
    unsigned int tableIndex;
    int hasMoreSlots;
    int hasMoreTables;

    /* Refresh cached field pointers for every record in all skagbag tables. */
    table = gSkagbagTables;
    tableIndex = 0;
outer_loop:
    slot = (char *)*table;
    if (slot != 0) {
        slotIndex = 0;
slot_loop:
        recordSet = *(int **)slot;
        if (recordSet != 0) {
            recordCount = 0;
            recordOffset = 0;
            goto record_test;
record_loop:
            record = (int *)(*(int *)recordSet + recordOffset);
            fieldOut = record;
            fieldIndex = 0;
field_loop:
            *(int *)((char *)fieldOut + 0xC) =
                getSkagbagFieldData(context, *(unsigned short *)((char *)record + 8), fieldIndex);
            fieldIndex++;
            fieldOut++;
            if (fieldIndex < 6)
                goto field_loop;
            recordOffset += 0x24;
            recordCount++;
record_test:
            if (recordCount < recordSet[1])
                goto record_loop;
        }
        slotIndex++;
        hasMoreSlots = slotIndex < 0x400;
        slot += 8;
        if (hasMoreSlots)
            goto slot_loop;
    }
    tableIndex++;
    hasMoreTables = tableIndex < 0x80;
    table++;
    if (hasMoreTables)
        goto outer_loop;
}
#pragma push
#pragma scheduling 603
#pragma inline_depth(0)
/* Returns the item pointer stored in skagbag table cell (cellX, cellY) when its count is positive, after writing the cell's field to out; 0 otherwise. */ void *getSkagbagCellItem(void *out, int cellX, int cellY, int tableIndex, int selector) {
    int item = 0;
    int table = getSkagbagTable(tableIndex, selector);
    if (table != 0) {
        int offset = (((cellX & 0x1F) + ((cellY << 5) & 0x3E0)) << 3);
        int *cell = (int *)(table + offset);
        int *entry;
        *(int *)out = cell[1];
        entry = (int *)cell[0];
        if (entry[1] > 0) {
            item = (int)entry;
        } else {
            item = 0;
        }
    }
    return (void *)item;
}
#pragma pop
typedef struct { int *ptr; int value; } Slot;
typedef struct { char *data; int count; } Entry;
typedef struct { int a, b, c, d; } EtOut;
