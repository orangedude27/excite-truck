// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct { float a, b, c, d; } Rec801D;
typedef struct {
    float out;
    float f4;
    int in;
    int cur;
    int prev;
    int target;
    float timer1;
    float timer2;
    int max;
    float div;
    float mul;
    Rec801D rec[8];
} Obj801D;
extern unsigned char *gCarTable[];
extern float sEngineZero, lbl_80562A6C, lbl_80562A70, lbl_80562A74, lbl_80562A78, lbl_80562A7C, lbl_80562A80, lbl_80562A84, lbl_80562A88, lbl_80562A8C;
extern int getAbs(int);
#pragma scheduling invalid_target
extern char lbl_80338238[];
extern char lbl_80338244[];
// Allocates and initializes the "carelmgr" object, assigning its vtable when allocation succeeds.
void createCarelemgrSecond(void) {
    extern void *operatorNew(int, const char *);
    extern void constructAudioListener(void);
    void *carelemgr;
    carelemgr = operatorNew(4, (const char *)&lbl_80338238[0]);
    if (carelemgr != 0) {
        constructAudioListener();
        *(void **)carelemgr = &lbl_80338244[0];
    }
}
#pragma scheduling on

extern float sEngineZero;
void initCarEngineSound();
/* Tail-call trampoline into initCarEngineSound. */
/* Tail-call trampoline into initCarEngineSound. */ void initCarEngineSoundThunk(void) {
    initCarEngineSound();
}

extern void *memset(void *, int, unsigned long);
extern unsigned char *carEntryArray;
extern float lbl_80562A50, lbl_80562A54, lbl_80562A5C, lbl_80562A60, lbl_80562A64, lbl_80562A68;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
void initCarEngineSound(Obj801D *p, int idx)
{
  float new_var2;
  unsigned char *cfg = gCarTable[idx];
  float *curve = (float *) (carEntryArray + (idx * 0x34));
  unsigned char *ratios = cfg + 0x32c;
  float new_var;
  float limit;
  float v;
  float base;
  float scale;
  float top;
  v = *((float *) (cfg + 0x35c));
  p->mul = v;
  top = *((float *) (cfg + 0x2544));
  base = *((float *) (cfg + 0x23e8));
  scale = *((float *) (cfg + 0x358));
  p->div = (.10472f * (base + (scale * (top - base)))) / v;
  limit = curve[12];
  memset(p->rec, 0, 0x70);
  p->max = *((int *) (ratios + 0x34));
  {
    unsigned char *src = ratios;
    unsigned char *dst = (unsigned char *) p;
    int i;
    for (i = 0; i < (*((int *) (ratios + 0x34))); i++)
    {
      *((float *) (dst + 0x2c)) = *((float *) (src + 0x38));
      src += 4;
      dst += 16;
    }

  }
  {
    float a;
    float b;
    float x;
    float y;
    float t;
    float u;
    float z;
    float zero = sEngineZero;
    float dscale = lbl_80562A68;
    float cscale = lbl_80562A64;
    float last = lbl_80562A60;
    float step = lbl_80562A5C;
    Rec801D *r = p->rec;
    unsigned char *prev = (unsigned char *) p;
    int count;
    int i;
    for (i = 0; (count = p->max) > i; r++, prev += 16, i++)
    {
      a = r->a;
      if (i < (count - 1))
      {
        b = r[1].a;
        for (x = lbl_80562A54; x < limit; x += step)
        {
          y = (x / a) * b;
          if (x > ((0, curve[11])))
          {
            z = x - curve[8];
            if (zero > z)
            {
              z = zero;
            }
            t = curve[10];
            {
              float tp = (curve[3] + ((curve[1] * (x * x)) + (curve[2] * x))) - (curve[9] * z);
              if (t > tp)
              {
                t = t;
              }
              else
              {
                t = tp;
              }
            }
          }
          else
          {
            t = curve[6] + ((curve[5] * x) + (curve[4] * (new_var2 = x * x)));
          }
          t = a * (t - (curve[7] * x));
          if (y > curve[11])
          {
            z = y - curve[8];
            if (zero > z)
            {
              z = zero;
            }
            new_var = curve[9];
            u = curve[10];
            {
              float up = (curve[3] + ((curve[2] * y) + (curve[1] * (y * y)))) - (new_var * z);
              if (u > up)
              {
                u = u;
              }
              else
              {
                u = up;
              }
            }
          }
          else
          {
            u = curve[6] + ((curve[5] * y) + (curve[4] * ((0, y * y))));
          }
          if ((b * (u - (curve[7] * y))) > t)
          {
            break;
          }
        }

        r->b = x / a;
      }
      else
      {
        r->b = last;
      }
      if ((i - 1) >= 0)
      {
        x = limit;
        x = x / a;
        y = *((float *) (prev + 0x20));
        if (y > x)
        {
          y = x;
        }
        r->c = cscale * y;
        r->d = dscale * y;
      }
      else
      {
        r->c = zero;
        r->d = zero;
      }
    }

  }
}

#pragma dont_inline on
/* Resets the dynamic state fields (offsets 0x00-0x1C) of one car-engine-sound record
 * in gCarStateRecords to zero/zero-float, leaving its curve tables intact.
 * carIndex is unused; kept for the caller's signature. */
void resetCarEngineSoundState(int record, int carIndex) {
    float zero = sEngineZero;
    *(int *)((char *)record + 0x10) = 0;
    *(float *)record = zero;
    *(float *)((char *)record + 4) = zero;
    *(float *)((char *)record + 0x1C) = zero;
    *(float *)((char *)record + 0x18) = zero;
    *(int *)((char *)record + 0xC) = 0;
    *(int *)((char *)record + 0x14) = 0;
    *(int *)((char *)record + 8) = 0;
}
#pragma dont_inline off

#pragma pop

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
void fn_801D183C(int arg0, int idx)
{
  Obj801D *p = (Obj801D *) arg0;
  unsigned char *cfg = gCarTable[idx];
  float g = *((float *) (cfg + 0x25F4));
  int in = p->in;
  int cur;
  float lim;
  int tgt;
  float x;
  int new_var2;
  float t1;
  float new_var;
  p->f4 = 0.0f;
  if (in == (-10))
  {
    if (p->target < 1)
    {
      { int repair_store_value = 1; p->target = repair_store_value; }
      p->cur = 1;
    }
    if (p)
    {
    }
  }
  else
  {
    p->target = in;
  }
  cur = p->cur;
  if (p->in != (-10))
  {
    cur = p->in;
    p->cur = cur;
  }
  else
    if (cur == (*p).target)
  {
    Rec801D *r;
    float lo;
    float v;
    float m;
    float a;
    float b;
    float prod;
    float div;
    float diff1;
    float c;
    float k;
    if (cur < 1)
    {
      cur = 1;
      p->target = cur;
    }
    r = &p->rec[cur - 1];
    m = *((float *) (cfg + 0x25D8));
    a = lbl_80562A6C;
    prod = m * a;
    k = *((float *) (cfg + 0x25CC));
    b = lbl_80562A70;
    div = (0, p->div);
    diff1 = prod - k;
    c = r->c;
    v = (k + (b * diff1)) / div;
    lo = r->d + (g * (c - r->d));
    if (cur > 0)
    {
      if (v > r->b)
      {
        if (cur < p->max)
        {
          cur++;
        }
      }
      else
        if (v < lo)
      {
        if (cur > 1)
        {
          cur--;
        }
      }
    }
    p->cur = cur;
  }
  tgt = p->target;
  if (cur != tgt)
  {
    int f = 0;
    if ((cur == p->prev) && (cur < tgt))
    {
      f = 1;
    }
    lim = (f) ? (lbl_80562A74) : (lbl_80562A78);
    if (((cur >= (1 ^ 0)) && (tgt >= 1)) && (!(p->timer2 > lim)))
    {
      cur = tgt;
      p->cur = tgt;
    }
  }
  tgt = p->target;
  {
    float dt = lbl_80562A7C;
    p->timer2 = p->timer2 + dt;
    if (tgt != cur)
    {
      t1 = p->timer1 + dt;
      p->timer1 = t1;
      if (((cur >= 1) && (tgt >= 1)) && (t1 > lbl_80562A80))
      {
        p->prev = p->target;
        p->target = cur;
        p->timer1 = 0.0f;
        p->timer2 = 0.f;
      }
      else
      {
        new_var2 = cur;
        if ((cur > 1) && (tgt > new_var2))
        {
          p->f4 = lbl_80562A84;
        }
        else
          if ((tgt < cur) && (tgt != 0))
        {
          new_var = lbl_80562A88;
          p->f4 = new_var;
          if (p)
          {
          }
        }
      }
    }
    else
    {
      p->timer1 = 0.0f;
    }
  }
  if (cur != 0)
  {
    x = p->rec[getAbs(cur) - 1].a * p->mul;
  }
  else
  {
    x = 0.0f;
  }
  p->out = x;
  if (cur < 0)
  {
    p->out = (float) x;
    p->out = lbl_80562A8C;
    p->out = p->out * p->out;
  }
}
#pragma pop
void destroyAudioListener(void*, unsigned int);
void fn_80128668(void*);
/* Deleting destructor for nw4hbm::snd::MemorySoundArchive: run base destruction, then free storage if requested. */
long __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_801D1AB4(long self, long shouldDelete) {
    if (self != 0) {
        destroyAudioListener((void*)self, 0);
        if (shouldDelete > 0) {
            fn_80128668((void*)self);
        }
    }
    return self;
}

extern int gCarStateRecords;
extern float sEngineZero;
extern int freeNewArrayBlock(int);
/* Free the car-element array (allocated with a 0x10-byte header before the pointer) and clear its global. */
/* Free the car-element array (header 0x10 bytes before the pointer) and clear the global. */ void freeCarStateRecords(void) {
    if (gCarStateRecords != 0) {
        freeNewArrayBlock(gCarStateRecords - 0x10);
    }
    gCarStateRecords = 0;
}

/* No-op stub. */
/* Empty placeholder in the car-engine-sound module; no callers found. */ void noopCarEngineSoundStub(void) {

}

extern int activeCarCount;
extern int lbl_8055ABD8;
extern float sEngineZero;
void fn_801D183C(int, int);
void initCarEngineSoundThunk(void);
int operatorNewArray(int, int *);
int constructNewArray(int, int, int, int);
/* Update every active car's 0x9C-byte state record in gCarStateRecords via fn_801D183C. */ void updateActiveCarStates(void) {
    /* Call fn_801D183C on each 0x9C-byte entry in the table at gCarStateRecords. */
    int offset = 0;
    int index = 0;
    while (index < activeCarCount) {
        fn_801D183C(gCarStateRecords + offset, index);
        offset += 0x9c;
        index++;
    }
}

/* Initializes each element in the gCarStateRecords object table by calling
 * resetCarEngineSoundState on every entry (0x9C bytes each) up to activeCarCount. */
/* Reset every car's engine-sound state: call resetCarEngineSoundState on each 0x9C-byte gCarStateRecords entry up to activeCarCount. */ void resetAllCarEngineSounds(void) {
    int offset = 0;
    int index = 0;
    while (index < activeCarCount) {
        resetCarEngineSoundState(gCarStateRecords + offset, index);
        offset += 0x9c;
        index++;
    }
}

/* Iterator callback: call initCarEngineSoundThunk (the per-car carelem initializer) on the
 * 0x9C-byte "carelem" record for car index carIndex in the table at gCarStateRecords.
 * unused is the callback's context argument. */
/* Iterator callback: initialize one car's engine sound (initCarEngineSoundThunk) on its 0x9C-byte state record in gCarStateRecords. */ void initCarEngineSoundCallback(void *context, int carIndex) {
    ((void (*)(int))initCarEngineSoundThunk)(gCarStateRecords + carIndex * 0x9C);
}

/* Allocates activeCarCount 0x9C-byte "carelem" records (tag lbl_8055ABD8),
 * initializes them, and stores the array pointer in gCarStateRecords. */
void allocateCarElemArray(void) {
    int count = activeCarCount;
    int buffer = operatorNewArray(count * 0x9C + 0x10, &lbl_8055ABD8);
    gCarStateRecords = ((int (*)(int, int, int, int, int))constructNewArray)(buffer, 0, 0, 0x9C, count);
}

