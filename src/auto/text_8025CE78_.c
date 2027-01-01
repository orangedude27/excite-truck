typedef struct { int id, category, flags; } Record8025;
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_80345718[];
#define sSeqHeapVtable lbl_80345718 /* PSSystem::SeqHeap virtual table (global rename blocked: stale index) */
extern void releaseArtSet(void*, void*);
extern void fn_80128668(void*);
extern int gRecordUiDescriptor;
extern void fn_80128668(void *);
extern void hideActiveWindowGroup(int);
extern void *ArtSetGet(void *, void *, void *);
extern char sCarIconaArtFile[];
extern int sEmptyDefaultName;
extern double lbl_80563B68;
extern float lbl_80563B58, lbl_80563B5C, lbl_80563B60;
extern void screenToCentered(float *, float *, int, int);
extern void drawPictureScaled(int, unsigned char, int, float, float, float, float, float);
extern void drawTexturedQuad(int, int, float, float, float, float, float, float, float, float);
extern int getGameMode(void);
extern void unloadModeResources(void);
extern void loadModeResourcesThunk(int);
extern char lbl_803454C8[];
extern void *initRecordDisplay(void *);
extern int gCarIconManagerRefCount;
extern char lbl_8055C114, lbl_8055C10C;
extern char lbl_80344760[];
extern void *operatorNew(int, void *);
extern void **getValueFile(void *);
extern void *operatorNewArray(int, void *);
extern void *gCarIconManager;
extern char lbl_8055C108[1], lbl_8055C100[1];
extern char lbl_8055C0FC, lbl_8055C0F8, lbl_8055C0F4, lbl_8055C0F0, lbl_8055C0EC;
extern char lbl_80344750, lbl_80344740, lbl_80344730, lbl_80344720;
extern void *RegisterTextureByName(void *, int);
extern void releaseValueFile(void *);
extern int strcmp(const char *, const char *);
extern void runDescriptorUiFlow();
extern void releaseTextureRef(void *);
extern int freeNewArrayBlock(void *);
extern char sModuleStateBlock_80498ED0[];
extern char lbl_802FA678[];
extern char sEmptyItemLabel[1];
extern char lbl_803456B8[];
extern void selectBestRecordDisplay(void *, void *);
#define sp8 low.f8
#define spC low.fC
#define sp10 low.f10
#define sp14 low.f14
#define sp18 low.f18
#define sp1C low.f1C
#define sp30 low.f30
#define sp34 low.f34
#define sp38 low.f38
#define sp3C low.f3C
#define sp40 low.f40
#define desc low.fd
#define DS(off) desc[(((off) - 0xB8) >> 2)]
#define APPEND(v) { int *_d=(int*)(long)gRecordUiDescriptor; int _i=_d[7]; _d[7]=_i+1; ((int*)_d[6])[_i]=(v); }
#pragma use_lmw_stmw off
void fn_8025CE78(void)
{
  char buf6[0x43C];
  char buf5[0x43C];
  int count;
  char buf4[0x43C];
  char buf3[0x43C];
  char buf2[0x43C];
  char buf1[0x43C];
  char buf0[0x43C];
  struct 
  {
    int f8;
    int *fC;
    int f10;
    int f14;
    int f18;
    void *f1C;
    char pad[16];
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40[30];
    int fd[155];
  } low;
  void *list;
  void **items;
  void *item;
  char *name;
  char *entry;
  char *src;
  char c;
  int heapType;
  int i;
  char *dst;
  unsigned int j;
  int __repair_phase_count;
  void *base;
  int heap2;
  heapType = getGameMode();
  if (heapType != 304)
  {
    unloadModeResources();
    loadModeResourcesThunk(304);
  }
  initRecordDisplay(buf0);
  initRecordDisplay(buf1);
  initRecordDisplay(buf2);
  initRecordDisplay(buf3);
  initRecordDisplay(buf4);
  initRecordDisplay(buf5);
  initRecordDisplay(buf6);
  if (gCarIconManagerRefCount == 0)
  {
    list = operatorNew(8, &lbl_8055C114);
    if (list != 0)
    {
      items = getValueFile(&lbl_80344760);
      *((int *) (((char *) list) + 4)) = 0;
      *((void **) list) = operatorNewArray(0xaf0, &lbl_8055C10C);
      for (i = 0;; i++)
      {
        item = ((void *(*)(void *, int)) (*((void **) (((char *) (*items)) + 0xC))))(items, i);
        if (item == 0)
        {
          break;
        }
        name = ((char *(*)(void *)) (*((void **) (((char *) item) + 0x8))))(item);
        if (strcmp(name, lbl_8055C108) == 0)
        {
          for (j = 0; j < 2; j++)
          {
            __repair_phase_count = *((int *) (((char *) list) + 4));
            entry = ((char *) (*((void **) list))) + (__repair_phase_count * 0x38);
            *((int *) (((char *) list) + 4)) = __repair_phase_count + 1;
            src = ((char *(*)(void *, void *, int, void *)) (*((void **) (((char *) item) + 0x14))))(item, &lbl_8055C100, __repair_phase_count, *((void **) list));
            dst = entry;
            count = 32;
            while ((count--) > 1)
            {
              c = *(src++);
              *(dst++) = c;
              if (c == 0)
              {
                break;
              }
            }

            if (count <= 0)
            {
              *dst = 0;
            }
            if (j != 0)
            {
              dst = entry;
              __repair_phase_count = 32;
              while (((*dst) != 0) && ((__repair_phase_count - 1) >= 0))
              {
                dst++;
                __repair_phase_count--;
              }

              if ((__repair_phase_count - 1) >= ((0 - 1) + 1))
              {
                src = &lbl_8055C0FC;
                while ((__repair_phase_count--) > 1)
                {
                  c = *(src++);
                  *(dst++) = c;
                  if (c == 0)
                  {
                    break;
                  }
                }

                if (__repair_phase_count <= 0)
                {
                  *(dst - 1) = 0;
                }
              }
            }
            *((void **) (entry + 0x20)) = RegisterTextureByName((j) ? (&lbl_80344750) : (&lbl_80344740), 0);
            *((void **) (entry + 0x24)) = RegisterTextureByName((j) ? (&lbl_80344730) : (&lbl_80344720), 0);
            *((float *) (entry + 0x28)) = ((float (*)(void *, void *)) (*((void **) (((char *) item) + 0x24))))(item, &lbl_8055C0F8);
            *((float *) (entry + 0x2C)) = ((float (*)(void *, void *)) (*((void **) (((char *) item) + 0x24))))(item, &lbl_8055C0F4);
            *((float *) (entry + 0x30)) = ((float (*)(void *, void *)) (*((void **) (((char *) item) + 0x24))))(item, &lbl_8055C0F0);
            *((float *) (entry + 0x34)) = ((float (*)(void *, void *)) (*((void **) (((char *) item) + 0x24))))(item, &lbl_8055C0EC);
          }

        }
      }

      releaseValueFile(items);
    }
    gCarIconManager = list;
  }
  gCarIconManagerRefCount++;
  *((void **) (buf0 + 0x424)) = gCarIconManager;
  *((void **) (buf1 + 0x424)) = gCarIconManager;
  *((void **) (buf2 + 0x424)) = gCarIconManager;
  *((void **) (buf3 + 0x424)) = gCarIconManager;
  *((void **) (buf4 + 0x424)) = gCarIconManager;
  *((void **) (buf5 + 0x424)) = gCarIconManager;
  *((void **) (buf6 + 0x424)) = gCarIconManager;
  sp30 = 0;
  sp1C = &lbl_803456B8;
  sp34 = (int) (&sp40[0]);
  sp3C = 0x1E;
  sp38 = 0;
  gRecordUiDescriptor = (int) ((long) (&sp1C));
  ((void (*)(void *, int, int, void *, void *, int, void *)) selectBestRecordDisplay)(buf0, 0x40901, 0x1E, &sp40[0], &lbl_803456B8, 0, gCarIconManager);
  if ((*((int *) (buf0 + 0x408))) != 0)
  {
    APPEND(1);
  }
  if ((*((int *) (buf0 + 0x408))) != 1)
  {
    APPEND(0xB);
  }
  if ((*((int *) (buf0 + 0x408))) != 2)
  {
    APPEND(0x15);
  }
  selectBestRecordDisplay(buf1, (void *) 0x40902);
  if ((*((int *) (buf1 + 0x408))) != 0)
  {
    APPEND(2);
  }
  if ((*((int *) (buf1 + 0x408))) != 1)
  {
    APPEND(0xC);
  }
  if ((*((int *) (buf1 + 0x408))) != 2)
  {
    APPEND(0x16);
  }
  selectBestRecordDisplay(buf2, (void *) 0x41206);
  if ((*((int *) (buf2 + 0x408))) != 0)
  {
    APPEND(3);
  }
  if ((*((int *) (buf2 + 0x408))) != 1)
  {
    if (1)
    {
    }
    APPEND(0xD);
  }
  if ((*((int *) (buf2 + 0x408))) != 2)
  {
    APPEND(0x17);
  }
  selectBestRecordDisplay(buf3, (void *) 0x48203);
  if ((*((int *) (buf3 + 0x408))) != 0)
  {
    APPEND(4);
  }
  if ((*((int *) (buf3 + 0x408))) != 1)
  {
    APPEND(0xE);
  }
  if ((*((int *) (buf3 + 0x408))) != 2)
  {
    APPEND(0x18);
  }
  selectBestRecordDisplay(buf4, (void *) 0x50204);
  if ((*((int *) (buf4 + 0x408))) != 0)
  {
    APPEND(5);
  }
  if ((*((int *) (buf4 + 0x408))) != 1)
  {
    APPEND(0xF);
  }
  if ((*((int *) (buf4 + 0x408))) != 2)
  {
    APPEND(0x19);
  }
  DS(0xC0) = (int) (&sp1C);
  DS(0xCC) = (int) (lbl_803454C8 + 0xC);
  DS(0xBC) = 5;
  DS(0xB8) = 0;
  DS(0xC4) = 0;
  DS(0xC8) = 0;
  DS(0xD0) = 3;
  DS(0xD4) = *((int *) (buf0 + 0));
  DS(0xD8) = 0;
  DS(0xDC) = 0;
  DS(0xE4) = 3;
  DS(0xE0) = (int) (lbl_803454C8 + 0x1C);
  DS(0xE8) = (int) (buf0 + 4);
  DS(0xEC) = 0;
  DS(0xF0) = 0;
  DS(0xF8) = 3;
  DS(0xF4) = (int) (lbl_803454C8 + 0x2C);
  DS(0xFC) = (int) (buf0 + 0x20);
  DS(0x100) = 0;
  DS(0x104) = 0;
  DS(0x10C) = 5;
  DS(0x108) = (int) (lbl_803454C8 + 0x40);
  DS(0x110) = (int) (buf0 + 0x40C);
  DS(0x114) = 0;
  DS(0x118) = 0;
  DS(0x120) = 3;
  DS(0x11C) = (int) (lbl_803454C8 + 0x4C);
  DS(0x124) = (*((int *) (buf1 + 0))) & 0xFFFFu;
  DS(0x128) = 0;
  DS(0x12C) = 0;
  DS(0x134) = 3;
  DS(0x130) = (int) (lbl_803454C8 + 0x5C);
  DS(0x138) = (int) (buf1 + 4);
  DS(0x13C) = 0;
  DS(0x140) = 0;
  DS(0x148) = 3;
  DS(0x144) = (int) (lbl_803454C8 + 0x6C);
  DS(0x14C) = (int) (buf1 + 0x20);
  DS(0x150) = 0;
  DS(0x154) = 0;
  DS(0x15C) = 5;
  DS(0x158) = (int) (lbl_803454C8 + 0x80);
  DS(0x160) = (int) (buf1 + 0x40C);
  DS(0x164) = 0;
  DS(0x168) = 0;
  DS(0x16C) = (int) (lbl_803454C8 + 0x8C);
  DS(0x174) = *((int *) (buf2 + 0));
  DS(0x170) = 3;
  DS(0x178) = 0;
  DS(0x17C) = 0;
  DS(0x184) = 3;
  DS(0x180) = (int) (lbl_803454C8 + 0x9C);
  DS(0x188) = (float) ((int) (buf2 + 4));
  DS(0x18C) = 0;
  DS(0x190) = 0;
  DS(0x198) = 3;
  DS(0x194) = (int) (lbl_803454C8 + 0xAC);
  DS(0x19C) = (int) (buf2 + 0x20);
  DS(0x1A0) = 0;
  DS(0x1A4) = 0;
  DS(0x1AC) = 5;
  DS(0x1A8) = (int) (lbl_803454C8 + 0xC0);
  DS(0x1B0) = (int) (buf2 + 0x40C);
  DS(0x1B4) = 0;
  DS(0x1B8) = 0;
  DS(0x1C0) = 3;
  DS(0x1BC) = (int) (lbl_803454C8 + 0xCC);
  DS(0x1C4) = *((int *) (buf3 + 0));
  DS(0x1C8) = 0;
  DS(0x1CC) = 0;
  DS(0x1D4) = 3;
  DS(0x1D0) = (int) (lbl_803454C8 + 0xDC);
  DS(0x1D8) = (int) (buf3 + 4);
  DS(0x1DC) = 0;
  DS(0x1E0) = 0;
  DS(0x1E8) = 3;
  DS(0x1E4) = (int) (lbl_803454C8 + 0xEC);
  DS(0x1EC) = (int) (buf3 + 0x20);
  DS(0x1F0) = 0;
  DS(0x1F4) = 0;
  DS(0x1FC) = 5;
  DS(0x1F8) = (int) (lbl_803454C8 + 0x100);
  DS(0x200) = (int) (buf3 + 0x40C);
  DS(0x204) = 0;
  DS(0x208) = 0;
  DS(0x210) = 3;
  DS(0x20C) = (int) (lbl_803454C8 + 0x10C);
  DS(0x214) = *((int *) (buf4 + 0));
  DS(0x220) = (int) (lbl_803454C8 + 0x11C);
  DS(0x228) = (int) (buf4 + 4);
  DS(0x218) = 0;
  DS(0x21C) = 0;
  DS(0x224) = 3;
  DS(0x22C) = 0;
  DS(0x230) = 0;
  DS(0x238) = 3;
  DS(0x234) = (int) (lbl_803454C8 + 0x12C);
  DS(0x23C) = (int) (buf4 + 0x20);
  DS(0x240) = 0;
  DS(0x244) = 0;
  DS(0x24C) = 5;
  DS(0x248) = (int) (lbl_803454C8 + 0x140);
  DS(0x250) = (int) (buf4 + 0x40C);
  DS(0x254) = 0;
  DS(0x258) = 0;
  DS(0x260) = 3;
  DS(0x25C) = (int) (lbl_803454C8 + 0x14C);
  DS(0x264) = *((int *) (buf5 + 0));
  DS(0x268) = 0;
  DS(0x26C) = 0;
  DS(0x274) = 3;
  DS(0x270) = (int) (lbl_803454C8 + 0x15C);
  DS(0x278) = (int) (buf5 + 4);
  DS(0x27C) = 0;
  DS(0x280) = 0;
  DS(0x288) = 3;
  DS(0x284) = (int) (lbl_803454C8 + 0x16C);
  DS(0x28C) = (int) (buf5 + 0x20);
  DS(0x290) = 0;
  DS(0x294) = 0;
  DS(0x29C) = 5;
  DS(0x298) = (int) (lbl_803454C8 + 0x180);
  DS(0x2A0) = (int) (buf5 + 0x40C);
  DS(0x2A4) = 0;
  DS(0x2A8) = 0;
  DS(0x2B0) = 3;
  DS(0x2AC) = (int) (lbl_803454C8 + 0x18C);
  DS(0x2B4) = *((int *) (buf6 + 0));
  DS(0x2B8) = 0;
  DS(0x2BC) = 0;
  DS(0x2C4) = 3;
  DS(0x2C0) = (int) (lbl_803454C8 + 0x19C);
  base = lbl_803454C8 + 0x1AC;
  DS(0x2C8) = (int) (buf6 + 4);
  DS(0x2CC) = 0;
  DS(0x2D0) = 0;
  DS(0x2D8) = 3;
  DS(0x2D4) = (int) base;
  DS(0x2DC) = (int) (buf6 + 0x20);
  DS(0x2E0) = 0;
  DS(0x2E4) = 0;
  DS(0x2EC) = 5;
  DS(0x2E8) = (int) (lbl_803454C8 + 0x1C0);
  DS(0x2F0) = (int) (buf6 + 0x40C);
  DS(0x2F4) = 0;
  DS(0x2F8) = 0;
  DS(0x300) = 6;
  DS(0x2FC) = (int) (&sEmptyItemLabel);
  DS(0x304) = 0;
  DS(0x308) = -1;
  DS(0x30C) = 0x1B;
  DS(0x310) = *((int *) (sModuleStateBlock_80498ED0 + 0));
  DS(0x314) = *((int *) (sModuleStateBlock_80498ED0 + 4));
  DS(0x318) = *((int *) (sModuleStateBlock_80498ED0 + 8));
  DS(0x31C) = *((int *) (sModuleStateBlock_80498ED0 + 0xC));
  DS(0x320) = *((int *) (sModuleStateBlock_80498ED0 + 0x10));
  sp8 = *((int *) (lbl_802FA678 + 0));
  sp10 = *((int *) (lbl_802FA678 + 8));
  sp14 = *((int *) (lbl_802FA678 + 0xC));
  sp18 = *((int *) (lbl_802FA678 + 0x10));
  spC = &desc[0];
  runDescriptorUiFlow(&sp8, -0x3E7, -0x3E7, 1, 0, 5, base, &desc[0]);
  heap2 = gCarIconManagerRefCount - 1;
  gCarIconManagerRefCount = heap2;
  if (heap2 == 0)
  {
    void *l = gCarIconManager;
    if (l != 0)
    {
      int ci = 0;
      int co = 0;
      while (ci < (*((int *) (((char *) l) + 4))))
      {
        char *e = (*((char **) l)) + co;
        releaseTextureRef(*((void **) (e + 0x20)));
        releaseTextureRef(*((void **) (e + 0x24)));
        co += 0x38;
        ci++;
      }

      freeNewArrayBlock(*((void **) l));
      fn_80128668(l);
    }
    gCarIconManager = 0;
  }
  if (304 != heapType)
  {
    unloadModeResources();
    loadModeResourcesThunk(heapType);
  }
  gRecordUiDescriptor = 0;
  sp34 = 0;
  sp38 = 0;
  sp3C = 0;
  *((void **) (buf6 + 0x40C)) = &lbl_80345718;
  ((void (*)(void *)) releaseArtSet)(*((void **) (buf6 + 0x434)));
  *((void **) (buf5 + 0x40C)) = &lbl_80345718;
  ((void (*)(void *)) releaseArtSet)(*((void **) (buf5 + 0x434)));
  *((void **) (buf4 + 0x40C)) = &lbl_80345718;
  ((void (*)(void *)) releaseArtSet)(*((void **) (buf4 + 0x434)));
  *((void **) (buf3 + 0x40C)) = &lbl_80345718;
  ((void (*)(void *)) releaseArtSet)(*((void **) (buf3 + 0x434)));
  *((void **) (buf2 + 0x40C)) = &lbl_80345718;
  ((void (*)(void *)) releaseArtSet)(*((void **) (buf2 + 0x434)));
  *((void **) (buf1 + 0x40C)) = &lbl_80345718;
  ((void (*)(void *)) releaseArtSet)(*((void **) (buf1 + 0x434)));
  *((void **) (buf0 + 0x40C)) = &lbl_80345718;
  ((void (*)(void *)) releaseArtSet)(*((void **) (buf0 + 0x434)));
}
#undef sp8
#undef spC
#undef sp10
#undef sp14
#undef sp18
#undef sp1C
#undef sp30
#undef sp34
#undef sp38
#undef sp3C
#undef sp40
#undef desc
#undef DS
#undef APPEND

/* Destructor-like cleanup: clears a global state, zeroes fields at +0x18..+0x20
 * when present, and optionally deletes the object. */
/* Destructor for the record-display object: clears the active UI descriptor, zeroes the +0x18..+0x20 fields, and frees the object when deleteFlag > 0. */ void *destroyRecordDisplay(void *display, int deleteFlag)
{
  char *base;
  unsigned int off;
  if (display)
  {
    int zero = 0;
    base = (char *) display;
    gRecordUiDescriptor = 0;
    if (((base + 0x18) != 0) && ((((char *) display) + 0x18) != 0))
    {
      off = 0x18;
      *((int *) (((char *) display) + off)) = zero;
      *((int *) (((char *) display) + 0x1c)) = zero;
      *((int *) (((char *) display) + 0x20)) = zero;
    }
    if (deleteFlag > 0)
    {
      fn_80128668(display);
    }
  }
  return display;
}

/* Record-display constructor (consumed by selectBestRecordDisplay): clears the status and
 * record-list fields, loads the "caricona.art" car-icon art set into the resource slot at
 * +0x434, installs the PSSystem::SeqHeap vtable at +0x40C, and initializes the name -- the
 * pointer at +0x0 and the 20-byte inline buffer at +0x4 -- from the empty default name. */
void *initRecordDisplay(void *display) {
#pragma scheduling invalid_target
    char *defaultName;       /* source string being copied (the empty default name) */
    int copyBudget;          /* copy budget: at most 0x14 (20) bytes */
    char *nameDst;           /* write cursor into the +0x4 inline name buffer */
    char *nameFieldDefault;  /* separate reload of the default name for the +0x18/+0x1C stores (scheduling) */
    *(volatile int *)((char *)display + 0x420) = 0;
    *(volatile void **)((char *)display + 0x40C) = sSeqHeapVtable;
    *(int *)((char *)display + 0x424) = 0;
    *((char *)display + 0x42C) = 0;
    *(void **)((char *)display + 0x434) = ((void *(*)(const char *))ArtSetGet)(sCarIconaArtFile);
    nameDst = (char *)display + 4;
    *(void **)display = (void *)&sEmptyDefaultName;
    defaultName = (char *)&sEmptyDefaultName;
    copyBudget = 0x14;
    goto copy;
    do {
        if (--copyBudget <= 0) {
            nameDst[-1] = 0;
            break;
        }
    copy:
        *nameDst++ = *defaultName++;
    } while (nameDst[-1]);
    nameFieldDefault = (char *)&sEmptyDefaultName;
    *(int *)((char *)display + 0x408) = 0;
    *(void **)((char *)display + 0x1C) = nameFieldDefault;
    *(void **)((char *)display + 0x18) = nameFieldDefault;
    *((char *)display + 0x20) = 0;
    *((char *)display + 0x42C) = 0;
    return display;
}

/* Destructor for PSSystem::SeqHeap (address-suffixed variant): restore vtable, release the owned subobject/resource, and conditionally delete storage. */
void* __dt__Q28PSSystem7SeqHeapFv_8025DA88(void* seqHeap, int shouldDelete) {
    if (seqHeap != 0) {
        *(void**)seqHeap = lbl_80345718;
        releaseArtSet(*(void**)((char*)seqHeap + 0x28), lbl_80345718);
        if (shouldDelete > 0) {
            fn_80128668(seqHeap);
        }
    }
    return seqHeap;
}

extern void *getCurrentIdentSlot(void);
extern int getContestSlotCount(void);
extern void *getContestSlotEntry(int);
extern int getEveRecord(void *);
extern void *getVehicleByIndex(int);
extern int getStatTypeName(void *);
extern void initRecordValue(void *, void *, void *, int, int);
extern int statValueIsSet(void *);
extern int recordSortsBefore(void *, void *);
extern void formatRecordEntry(void *, void *, int);
extern void decodeRecordEntryRef(void *, void *);
extern char *getEventDisplayName(void *);
extern char *boundedSprintf(char *, int, const char *, ...);
extern int stricmp(const char *, const char *);
static inline int FindRecord8025(const char *name, char *table) {
    int offset, index;
    for (index = 0, offset = 0; index < *(int *)(table + 4); offset += 0x38, index++) {
        if (stricmp(*(char **)table + offset, name) == 0) return index;
    }
    return -1;
}
extern char lbl_8055C3E4, lbl_8055C3E8, lbl_8055C3EC, lbl_8055C3F8;
extern char lbl_803456A4[];
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void selectBestRecordDisplay(void *arg0, void *arg1) {
    /* Select the best matching record for arg1, copy its display/name data into arg0, or fill defaults if none found. */
    struct Source {
        virtual void s2();
        virtual int has(const char *);
        virtual void s4();
        virtual char *get(const char *);
    };
    char current[0x24], best[0x24], selected[0x24];
    int best_i=-1, j, i, best_j=-1;
    Record8025 record, result;
    char *obj=(char *)arg0;
    for (j=0;j<3;j++) {
        for(i=0;i<getContestSlotCount();i++) {
            initRecordValue(current,getCurrentIdentSlot(),arg1,i,j);
            if (statValueIsSet(current)) {
                if(best_i<0) { best_i=i; best_j=j; }
                else {
                    initRecordValue(best,getCurrentIdentSlot(),arg1,best_i,best_j);
                    if(recordSortsBefore(current,best)) { best_i=i; best_j=j; }
                }
            }
        }
    }
    *(int *)obj=getStatTypeName(arg1);
    if(best_i<0) {
        const char *src=&lbl_8055C3E4;
        int n=0x14;
        char *dst=obj+4;
        goto copy1;
        do { if (--n <= 0) { dst[-1]=0; break; }
copy1:      *dst++=*src++; } while(dst[-1]);
        dst=obj+0x20; src=&lbl_8055C3E8; n=0x3e8;
        goto copy2;
        do { if (--n <= 0) { dst[-1]=0; break; }
copy2:      *dst++=*src++; } while(dst[-1]);
        *(char **)(obj+0x1c)=&lbl_8055C3E4;
        best_j=0;
        *(char **)(obj+0x18)=&lbl_8055C3E4;
    } else {
        char *entry;
        char *value;
        char *details;
        char *table;
        int index, offset;
        int category;
        initRecordValue(selected,getCurrentIdentSlot(),arg1,best_i,best_j);
        formatRecordEntry(selected,obj+4,0x14);
        entry=(char *)getContestSlotEntry(best_i);
        if((*(Source **)(entry+0x20))->has(&lbl_8055C3EC))
            *(char **)(obj+0x18)=getEventDisplayName((*(Source **)(entry+0x20))->get(&lbl_8055C3EC));
        else
            *(char **)(obj+0x18)=getEventDisplayName((void *)(getEveRecord(*(void **)(entry+4))+8));
        value=(*(Source **)(entry+0x20))->get(lbl_803456A4);
        *(char **)(obj+0x1c)=value;
        boundedSprintf(obj+0x20,0x3e8,&lbl_8055C3F8,*(char **)(obj+0x18),value+1);
        decodeRecordEntryRef(&result,selected);
        record=result;
        category=record.category;
        obj[0x438]=*(char *)&record.flags;
        details=(char *)getVehicleByIndex(record.id);
        index=FindRecord8025(details+0x2c,*(char **)(obj+0x424));
        *(int *)(obj+0x428)=index;
        *(int *)(obj+0x430)=*(int *)(details+category*4+0x64);
        obj[0x42c]=1;
    }
    *(int *)(obj+0x408)=best_j;
}

#pragma push
#pragma processor 750
#pragma paired_single off
#pragma scheduling 603
extern "C" void fn_8025DDD0(void *arg0, int arg1) {
    float spC, sp8, outC, out8, f29, f28, f27, f26, f25, f24;
    float tmpA, tmpB;
    unsigned int color, packed;
    int blue, green, red;
    char *item;
    unsigned char temp;
    temp = *(unsigned char *)((char *)arg0 + 0x20);
    if (temp == 0)
        return;
    screenToCentered(&spC, &sp8, *(int *)((char *)arg0 + 4), *(int *)((char *)arg0 + 8));
    f25 = (float)*(int *)((char *)arg0 + 0xC);
    tmpB = lbl_80563B58 + sp8;
    f24 = (float)*(int *)((char *)arg0 + 0x10);
    tmpA = spC - lbl_80563B58;
    drawPictureScaled(*(int *)((char *)arg0 + 0x28), *(unsigned char *)((char *)arg0 + 0x2C), -1,
        tmpA, tmpB, lbl_80563B5C,
        lbl_80563B60 + f25, lbl_80563B60 + f24);
    item = (char *)**(void ***)((char *)arg0 + 0x18) + *(int *)((char *)arg0 + 0x1C) * 0x38;
    out8 = sp8;
    outC = spC;
    f26 = *(float *)(item + 0x28);
    f27 = *(float *)(item + 0x2C);
    f28 = *(float *)(item + 0x30);
    f29 = *(float *)(item + 0x34);
    color = *(unsigned int *)((char *)arg0 + 0x24);
    drawTexturedQuad(*(int *)(item + 0x20), -1, outC, out8, f25, f24, f26, f27, f28, f29);
    blue = (int)(unsigned char)color * 65025;
    blue = (blue / 256) / 256;
    green = (int)(unsigned char)(color >> 8) * 65025;
    green = (green / 256) / 256;
    red = (int)(unsigned char)(color >> 16) * 65025;
    red = (red / 256) / 256;
    packed = (red & 255) << 16;
    packed |= 0xFF000000;
    packed &= 0xFFFF00FF; packed = packed | ((green & 255) << 8);
    packed = (packed & 0xFFFFFF00) | (blue & 255);
    drawTexturedQuad(*(int *)(item + 0x24), packed,
        outC, out8, f25, f24, f26, f27, f28, f29);
}
/* Hide every window group listed in the object's id array (0x18, count at 0x1C). */ extern "C" void hideAllListedWindowGroups(void *listObj) {
    /* Notify each entry in the object's list (array at offset 0x18, count at 0x1C). */
    register long *object = (long *)listObj;
    register long byteOffset = 0;
    register long index = 0;
    goto check;
loop:
    hideActiveWindowGroup(*(long *)((unsigned char *)object[6] + byteOffset));
    byteOffset += 4;
    index++;
check:
    if (index < object[7])
        goto loop;
}
#pragma pop
extern void *getCurrentIdentSlot(void); extern int getContestSlotCount(void); extern void *getContestSlotEntry(int); extern int getEveRecord(void *); extern void *getVehicleByIndex(int); extern int getStatTypeName(void *); extern void initRecordValue(void *, void *, void *, int, int); extern int statValueIsSet(void *); extern int recordSortsBefore(void *, void *); extern void formatRecordEntry(void *, void *, int); extern void decodeRecordEntryRef(void *, void *); extern char *getEventDisplayName(void *); extern char *boundedSprintf(char *, int, const char *, ...); extern int stricmp(const char *, const char *); extern char lbl_8055C3E4, lbl_8055C3E8, lbl_8055C3EC, lbl_8055C3F8; extern char lbl_803456A4[];
