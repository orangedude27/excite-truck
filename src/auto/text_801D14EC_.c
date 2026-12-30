// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* One gear of a car's engine-sound gear box. a (ratio) is the gear ratio copied
 * from the car's tuning bundle at +0x32C; b (upshift) is the sampled speed at which
 * this gear hands over to the next one; c (downshiftLo) and d (downshiftHi) bound the
 * band below which the shifter drops a gear, 85%/90% of the previous gear's upshift. */
typedef struct { float a, b, c, d; } Rec801D;
/* Per-car engine-sound state: one 0x9C-byte record per active car in gCarStateRecords
 * (rec[] is declared as eight records but only max <= 7 gears are ever filled, which is
 * why the rec-array memset below is 0x70 bytes). out is the playback multiplier the
 * engine sound runs at, f4 a shift blip (0.8 up, -1 down), in the requested gear (-10 =
 * "no change"), cur/prev/target the gear numbers (negative = reverse), timer1/timer2 the
 * shift hold timers, div/mul the rpm scale factors and rec the gear table. */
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
typedef Rec801D CarSoundGear;          /* one gear's row of the engine-sound shift table */
typedef Obj801D CarEngineSoundState;   /* one car's engine-sound state record in gCarStateRecords */
extern unsigned char *gCarTable[];
extern float sEngineZero, rpmOvershootScale, rpmCorrectionWeight, downshiftHoldLimit, shiftHoldLimit, frameDeltaTime, shiftChangeTimeout, upshiftBlipAmount, downshiftBlipAmount, reverseGearRateScale;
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
extern float lbl_80562A50, engineCurveSampleStartSpeed, lbl_80562A5C, lbl_80562A60, lbl_80562A64, lbl_80562A68;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Builds the engine-sound gear box of one car (gear, record carIndex of
 * gCarStateRecords) right after the per-car tables are loaded.
 *
 * gear->mul and gear->div are the car's rpm scale factors (the interpolated
 * +0x23E8/+0x2544 range mapped through 2*pi/60 and divided by the +0x35C gain);
 * the 0.10472f must stay a literal here - loading the shared .sdata2 constant of the
 * same value changes the schedule and loses the match.
 * The gear ratios are copied from the car's tuning bundle (gCarTable[carIndex] +
 * 0x32C) into rec[i].a, then for every gear the contractor samples the car's
 * 13-float engine curve (carEntryArray entry [carIndex]) from 3500 up to the curve's
 * speed limit in steps of 50 and records the first speed at which the next gear's
 * curve value overtakes this gear's: that is the upshift point rec[i].b (100000 =
 * never, for the top gear). The downshift band rec[i].c..rec[i].d is 85%/90% of the
 * previous gear's upshift point, clamped by the speed limit and the gear ratio. */
void initCarEngineSound(Obj801D *gear, int carIndex)
{
  float speedSquared;
  unsigned char *cfg = gCarTable[carIndex];
  float *curve = (float *) (carEntryArray + (carIndex * 0x34));
  unsigned char *ratios = cfg + 0x32c;
  float speedLimit;
  float rpmGain;
  float rpmLow;
  float rpmBlend;
  float rpmHigh;
  do { rpmGain = *((float *) (cfg + 0x35c));
  gear->mul = rpmGain;
  rpmHigh = *((float *) (cfg + 0x2544));
  rpmLow = *((float *) (cfg + 0x23e8));
  rpmBlend = *((float *) (cfg + 0x358)); } while (0);
  gear->div = (.10472f * (rpmLow + (rpmBlend * (rpmHigh - rpmLow)))) / rpmGain;
  speedLimit = curve[12];
  memset(gear->rec, 0, 0x70);
  gear->max = *((int *) (ratios + 0x34));
  {
    /* Copy the per-gear ratios (0x38 in the tuning bundle, one float per gear). */
    unsigned char *src = ratios;
    unsigned char *dst = (unsigned char *) gear;
    int i;
    for (i = 0; i < (*((int *) (ratios + 0x34))); i++)
    {
      *((float *) (dst + 0x2c)) = *((float *) (src + 0x38));
      src += 4;
      dst += 16;
    }

  }
  {
    float ratio;
    float nextRatio;
    float speed;
    float nextSpeed;
    float value;
    float nextValue;
    float excess;
    Rec801D *rec = gear->rec;
    unsigned char *prevRec = (unsigned char *) gear;
    int gearCount;
    int gearIndex;
    for (gearIndex = 0; (gearCount = gear->max) > gearIndex; rec++, prevRec += 16, gearIndex++)
    {
      ratio = rec->a;
      if (gearIndex < (gearCount - 1))
      {
        nextRatio = rec[1].a;
        for (speed = engineCurveSampleStartSpeed; speed < speedLimit; speed += 50.0f)
        {
          {
            float rpm = speed / ratio;
            nextSpeed = rpm * nextRatio;
          }
          if (speed > curve[11])
          {
            excess = speed - curve[8];
            if (0.0f > excess)
            {
              excess = 0.0f;
            }
            value = curve[10];
            {
              float speed2 = speed * speed;
              float above = (curve[3] + ((curve[2] * speed) + (curve[1] * speed2))) - (curve[9] * excess);
              value = (value > above) ? value : above;
            }
          }
          else
          {
            value = curve[6] + ((curve[5] * speed) + (curve[4] * (speedSquared = speed * speed)));
          }
          {
            float curOutput = ratio * (value - (curve[7] * speed));
            if (nextSpeed > curve[11])
            {
              excess = nextSpeed - curve[8];
              if (0.0f > excess)
              {
                excess = 0.0f;
              }
              nextValue = curve[10];
              {
                float nextSpeed2 = nextSpeed * nextSpeed;
                float above = (curve[3] + ((curve[2] * nextSpeed) + (curve[1] * nextSpeed2))) - (curve[9] * excess);
                {
                    float chosen;
                    if (nextValue > above) {
                        chosen = nextValue;
                    } else {
                        chosen = above;
                    }
                    nextValue = chosen;
                }
              }
            }
            else
            {
              nextValue = curve[6] + ((curve[5] * nextSpeed) + (curve[4] * ((0, nextSpeed * nextSpeed))));
            }
            if ((nextRatio * (nextValue - (curve[7] * nextSpeed))) > curOutput)
            {
              break;
            }
          }
        }

        rec->b = speed / ratio;
      }
      else
      {
        rec->b = 100000.0f;
      }
      if ((gearIndex - 1) >= 0)
      {
        nextRatio = speedLimit / ratio;
        ratio = *((float *) (prevRec + 0x20));
        if (ratio > nextRatio)
        {
          ratio = nextRatio;
        }
        rec->c = 0.85f * ratio;
        rec->d = 0.9f * ratio;
      }
      else
      {
        rec->c = 0.0f;
        rec->d = 0.0f;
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
void updateCarGearState(int arg0, int idx)
{
  Obj801D *p = (Obj801D *) arg0;
  unsigned char *cfg = gCarTable[idx];
  float g = *((float *) (cfg + 0x25F4));
  int in = p->in;
  int cur;
  float lim;
  int tgt;
  float t1;
  p->f4 = 0.0f;
  if (in == (-10))
  {
    if (p->target < 1)
    {
      { int repair_store_value = 1; p->target = repair_store_value; }
      p->cur = 1;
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
  else if (cur == p->target)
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
    a = rpmOvershootScale;
    prod = m * a;
    k = *((float *) (cfg + 0x25CC));
    b = rpmCorrectionWeight;
    div = p->div;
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
      else if (v < lo)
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
    lim = (f) ? (downshiftHoldLimit) : (shiftHoldLimit);
    if ((cur >= 1) && (tgt >= 1) && (!(p->timer2 > lim)))
    {
      cur = tgt;
      p->cur = tgt;
    }
  }
  {
    float t2 = p->timer2;
    float dt = frameDeltaTime;
    tgt = p->target;
    p->timer2 = t2 + dt;
    if (tgt != cur)
    {
      t1 = p->timer1 + dt;
      p->timer1 = t1;
      if ((cur < 1) || (tgt < 1) || (t1 > shiftChangeTimeout))
      {
        p->prev = p->target;
        p->target = cur;
        p->timer1 = 0.0f;
        p->timer2 = 0.0f;
      }
      else if ((cur > 1) && (tgt > cur))
      {
        p->f4 = upshiftBlipAmount;
      }
      else if ((tgt < cur) && (tgt != 0))
      {
        p->f4 = downshiftBlipAmount;
      }
    }
    else
    {
      p->timer1 = 0.0f;
    }
  }
  {
    float x;
    if (cur != 0)
    {
      x = p->mul * p->rec[getAbs(cur) - 1].a;
    }
    else
    {
      x = 0.0f;
    }
    p->out = x;
    if (cur < 0)
    {
      p->out = (float)(double)x * reverseGearRateScale;
    }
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
void updateCarGearState(int, int);
void initCarEngineSoundThunk(void);
int operatorNewArray(int, int *);
int constructNewArray(int, int, int, int);
/* Update every active car's 0x9C-byte state record in gCarStateRecords via updateCarGearState. */ void updateActiveCarStates(void) {
    /* Call updateCarGearState on each 0x9C-byte entry in the table at gCarStateRecords. */
    int offset = 0;
    int index = 0;
    while (index < activeCarCount) {
        updateCarGearState(gCarStateRecords + offset, index);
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

