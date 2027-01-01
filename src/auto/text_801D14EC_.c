// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* One gear of a car's engine-sound gear box (the "rec[]" table of a car's state
 * record). ratio is copied from the car's tuning bundle at +0x32C; upshiftSpeed is
 * the sampled speed at which this gear hands over to the next one (100000 = never,
 * top gear); downshiftLo/downshiftHi bound the band below which the shifter drops a
 * gear, 85%/90% of the previous gear's upshiftSpeed. */
typedef struct { float ratio, upshiftSpeed, downshiftLo, downshiftHi; } CarSoundGearRow;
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
    CarSoundGearRow rec[8];
} CarEngineSoundStateRec;
typedef CarSoundGearRow Rec801D;       /* compatibility aliases while callers are renamed */
typedef CarEngineSoundStateRec Obj801D;
typedef CarSoundGearRow CarSoundGear;          /* one gear's row of the engine-sound shift table */
typedef CarEngineSoundStateRec CarEngineSoundState;   /* one car's engine-sound state record in gCarStateRecords */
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

void initCarEngineSound();
/* Tail-call trampoline into initCarEngineSound. */ void initCarEngineSoundThunk(void) {
    initCarEngineSound();
}

extern void *memset(void *, int, unsigned long);
extern unsigned char *carEntryArray;
extern float engineCurveSampleStartSpeed;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Builds the engine-sound gear box of one car (state, record carIndex of
 * gCarStateRecords) right after the per-car tables are loaded.
 *
 * state->mul and state->div are the car's rpm scale factors (the interpolated
 * +0x23E8/+0x2544 range mapped through 2*pi/60 and divided by the +0x35C gain);
 * the 0.10472f must stay a literal here - loading the shared .sdata2 constant of the
 * same value changes the schedule and loses the match.
 * The gear ratios are copied from the car's tuning bundle (gCarTable[carIndex] +
 * 0x32C) into gearRec[i].ratio, then for every gear it samples the car's
 * 13-float engine curve (carEntryArray entry [carIndex]) from 3500 up to the curve's
 * speed limit in steps of 50 and records the first speed at which the next gear's
 * curve output overtakes this gear's: that is the upshift point
 * gearRec[i].upshiftSpeed (100000 = never, for the top gear). The downshift band
 * gearRec[i].downshiftLo..gearRec[i].downshiftHi is 85%/90% of the previous gear's
 * upshift point, clamped by the speed limit and the gear ratio. */
void initCarEngineSound(CarEngineSoundState *state, int carIndex)
{
  float speedSquared; /* dead store (assigned only, never read): the match needs the assignment form */
  unsigned char *tuning = gCarTable[carIndex];
  float *curve = (float *) (carEntryArray + (carIndex * 0x34));
  unsigned char *ratios = tuning + 0x32c;
  float speedLimit;
  float rpmGain;
  float rpmLow;
  float rpmBlend;
  float rpmHigh;
  do { rpmGain = *((float *) (tuning + 0x35c));
  state->mul = rpmGain;
  rpmHigh = *((float *) (tuning + 0x2544));
  rpmLow = *((float *) (tuning + 0x23e8));
  rpmBlend = *((float *) (tuning + 0x358)); } while (0);
  state->div = (.10472f * (rpmLow + (rpmBlend * (rpmHigh - rpmLow)))) / rpmGain;
  speedLimit = curve[12];
  memset(state->rec, 0, 0x70);
  state->max = *((int *) (ratios + 0x34));
  {
    /* Copy the per-gear ratios (0x38 in the tuning bundle, one float per gear). */
    unsigned char *src = ratios;
    unsigned char *dst = (unsigned char *) state;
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
    float curveValue;
    float nextCurveValue;
    float excess;
    CarSoundGear *gearRec = state->rec;
    unsigned char *prevRow = (unsigned char *) state;
    int gearCount;
    int gearIndex;
    for (gearIndex = 0; (gearCount = state->max) > gearIndex; gearRec++, prevRow += 16, gearIndex++)
    {
      ratio = gearRec->ratio;
      if (gearIndex < (gearCount - 1))
      {
        nextRatio = gearRec[1].ratio;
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
            curveValue = curve[10];
            {
              float speed2 = speed * speed;
              float above = (curve[3] + ((curve[2] * speed) + (curve[1] * speed2))) - (curve[9] * excess);
              curveValue = (curveValue > above) ? curveValue : above;
            }
          }
          else
          {
            curveValue = curve[6] + ((curve[5] * speed) + (curve[4] * (speedSquared = speed * speed)));
          }
          {
            float curOutput = ratio * (curveValue - (curve[7] * speed)); /* this gear's curve output */
            if (nextSpeed > curve[11])
              {
                excess = nextSpeed - curve[8];
                if (0.0f > excess)
                {
                  excess = 0.0f;
                }
                nextCurveValue = curve[10];
                {
                  float nextSpeed2 = nextSpeed * nextSpeed;
                  float above = (curve[3] + ((curve[2] * nextSpeed) + (curve[1] * nextSpeed2))) - (curve[9] * excess);
                  {
                      float chosen;
                      if (nextCurveValue > above) {
                          chosen = nextCurveValue;
                      } else {
                          chosen = above;
                      }
                      nextCurveValue = chosen;
                  }
                }
              }
              else
              {
                nextCurveValue = curve[6] + ((curve[5] * nextSpeed) + (curve[4] * ((0, nextSpeed * nextSpeed))));
              }
              if ((nextRatio * (nextCurveValue - (curve[7] * nextSpeed))) > curOutput)
              {
                break;
              }
            }
          }

          gearRec->upshiftSpeed = speed / ratio;
        }
        else
        {
          gearRec->upshiftSpeed = 100000.0f;
        }
        if ((gearIndex - 1) >= 0)
        {
          nextRatio = speedLimit / ratio;
          ratio = *((float *) (prevRow + 0x20));
          if (ratio > nextRatio)
          {
            ratio = nextRatio;
          }
          gearRec->downshiftLo = 0.85f * ratio;
          gearRec->downshiftHi = 0.9f * ratio;
        }
        else
        {
          gearRec->downshiftLo = 0.0f;
          gearRec->downshiftHi = 0.0f;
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
void updateCarGearState(int state, int idx)
{
  CarEngineSoundStateRec *p = (CarEngineSoundStateRec *) state;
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
    CarSoundGearRow *r;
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
    c = r->downshiftLo;
    v = (k + (b * diff1)) / div;
    lo = r->downshiftHi + (g * (c - r->downshiftHi));
    if (cur > 0)
    {
      if (v > r->upshiftSpeed)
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
      x = p->mul * p->rec[getAbs(cur) - 1].ratio;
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
extern int freeNewArrayBlock(int);
/* Free the car-element array (allocated with a 0x10-byte header before the pointer) and clear its global. */ void freeCarStateRecords(void) {
    if (gCarStateRecords != 0) {
        freeNewArrayBlock(gCarStateRecords - 0x10);
    }
    gCarStateRecords = 0;
}

/* Empty placeholder in the car-engine-sound module; no callers found. */ void noopCarEngineSoundStub(void) {

}

extern int activeCarCount;
extern int lbl_8055ABD8;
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

/* Reset every car's engine-sound state: call resetCarEngineSoundState on each 0x9C-byte gCarStateRecords entry up to activeCarCount. */ void resetAllCarEngineSounds(void) {
    int offset = 0;
    int index = 0;
    while (index < activeCarCount) {
        resetCarEngineSoundState(gCarStateRecords + offset, index);
        offset += 0x9c;
        index++;
    }
}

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

