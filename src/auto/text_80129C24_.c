// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
//
// DATA NOTE (the reason this unit is still NonMatching while all nine functions match):
// the original translation unit has an empty .sdata2 - every float/double it touches is a
// shared constant in 0x80561250..0x805612B8.  From the reference disassembly
// build/REXE01/asm/auto/text_80129C24_.s (@sda21 operands):
//   0x80561250 2^52 int->double conversion bias (double, 0x4330000080000000)
//   0x80561258 99999.0f (s_ninetyNineThousand)      0x8056125C 0.0f
//   0x80561260/0x80561268 sSeedDivisorA / sSeedModulusA (double)
//   0x80561270/0x80561278 sSeedDivisorB / sSeedModulusB (double)
//   0x80561280 sSeedModulusD (double)              0x80561288 0.5f
//   0x80561290 sSeedModulusM (double)              0x80561298 rngOne (1.0f)
//   0x8056129C 53.0f                               0x805612A0 sSeedModulusTest (double)
//   0x805612A8 32.0f   0x805612AC acc   0x805612B0 lag   0x805612B4 wrap
// Because the C below spells those numbers as literals (and folds the acc/lag/wrap ratios),
// MWCC pools its own copies (@44, @102..@109) and the unit's data no longer matches.  Those
// addresses are not carved as data symbols in this project yet (resolve_addresses says
// "unknown"), so the literals cannot be replaced by references until that block is carved.

extern void initRngSlot(int);

#define RNG_STATE_SIZE 0x19C
#define InitRngState initRngStateBlock       /* initialize RNG state block with two seeds */
#define IsDebugSeedOverrideEnabled isDirectToTrackOptionSet /* gBootOptionMask bit 0 */
#define DebugPrintf Abend_Log
#define sSeedLogFormat lbl_8032A5C0    /* "seed[%d]: %d, %d" */
#define gRngStateBuffer lbl_804223F8   /* array of 0x19C-byte RNG state entries */
#define Rng_NextFloat nextRngFloat      /* next [0,1) float drawn from a state block */

/* One RNG state block (RNG_STATE_SIZE bytes): a table of 97 floats in [0,1)
   walked by two cursors 64 apart, whose differences (wrapped back into [0,1))
   feed a second subtract-with-borrow stage. */
typedef struct RngState {
    unsigned char initialized; /* 0x000: set once the table has been filled */
    float table[97];           /* 0x004: [0,1) values, indexed by the cursors */
    float acc;                 /* 0x188: second stage's running value */
    float lag;                 /* 0x18C: value subtracted from acc */
    float wrap;                /* 0x190: 0.99999994, added when a difference is negative */
    int index0;                /* 0x194: table cursor, wraps back to 96 */
    int index1;                /* 0x198: table cursor, wraps back to 96 */
} RngState;
#define RNG_LAST_INDEX 96       /* last table slot; cursors wrap back to it */

/* Fill all seven RNG state slots with their default seed pair. */
void initAllRngSlots(void) {
    int slotIndex = 0;
    do {
        initRngSlot(slotIndex);
        slotIndex++;
    } while (slotIndex < 7);
}

/* End-of-frame hook of the RNG module: the main loop (AppMain) calls it once per
 * iteration through shutdownRandomAndResources, right after shutdownResourceSystem,
 * mirroring the start-of-frame hook initRandomAndResources, which re-seeds the seven RNG
 * states.  Nothing has to be done in this build, so it just returns. */
void rngFrameEndHook(void) {

}

#pragma push
#pragma small_data off
extern char lbl_804223F8[];
#pragma pop
extern void initRngStateBlock(void *, int, int);
extern int isDirectToTrackOptionSet(void);
extern int Abend_Log(const char *, int, int, int);
extern char lbl_8032A5C0[];
extern float nextRngFloat(void *);
#pragma scheduling invalid_target
/* Initialize one RNG state slot (slotIndex) with the default seed pair 0x5AC2/0x43DB. */ void initRngSlot(int slotIndex) {
    /* Initialize one RNG state slot with the default seed pair. */
    char *state = gRngStateBuffer + slotIndex * RNG_STATE_SIZE;
    InitRngState(state, 0x5AC2, 0x43DB);
}
#pragma scheduling on
/* Set the RNG seed pair for slot `slotIndex`, logging non-debug seeds, then (re)initialize that slot's state. */
/* Set the RNG seed pair for slot `slotIndex` (fixed debug seeds 0x29885B/0x1A5A7D when the debug override is on, otherwise log the seeds), then (re)initialize that slot's RNG state. */ void seedRngSlot(int slotIndex, int seedA, int seedB) {
    int finalSeedA = seedA;
    int finalSeedB = seedB;
    if (IsDebugSeedOverrideEnabled() != 0) {
        finalSeedA = 0x29885B;
        finalSeedB = 0x1A5A7D;
    } else {
        ((int (*)(const char *, ...))DebugPrintf)(
            sSeedLogFormat, slotIndex, finalSeedA, finalSeedB);
    }
    InitRngState((char *)gRngStateBuffer + slotIndex * RNG_STATE_SIZE, finalSeedA, finalSeedB);
}

/* Draw a random integer in [0, range) from RNG slot `slot`: scale that slot's
   next [0,1) float by `range`, clamped so rounding can never reach `range`. */
/* Draw a random integer in [0, range) from RNG slot `slot`: scale the slot's next [0,1) float by `range`, clamped so rounding never reaches `range`. */ int randomInt(int slot, int range) {
    RngState *state = (RngState *)(gRngStateBuffer + slot * RNG_STATE_SIZE);
    int value = (int)((float)range * Rng_NextFloat(state));
    if (value < range - 1)
        return value;
    return range - 1;
}

#pragma dont_inline on
/* Draw a random integer in [min, max) from RNG slot `slot`. */ int randomIntInRange(int slot, int min, int max) {
    /* Draw a random integer in [min, max) from RNG slot `slot`. */
    return min + randomInt(slot, max - min);
}
#pragma dont_inline off
int randomInt(int, int);
extern float s_ninetyNineThousand;
#pragma push
#pragma processor 750
#pragma dont_inline on
/* Returns a random float in [minValue, maxValue) from RNG slot rngSlot, scaled by the 99999 divisor randomInt(slot, 100000) clamps to. */ float randFloatInRange(int rngSlot, float minValue, float maxValue) {
    /* Returns a random float in [minValue, maxValue) using the given RNG slot. */
    float value = randomInt(rngSlot, 100000);
    float range = maxValue - minValue;
    return minValue + range * (value / s_ninetyNineThousand);
}
#pragma dont_inline off
#pragma pop
extern double fmodThunk(double, double);
extern float rngOne, sSeedDivisorA, sSeedDivisorB;
extern double sSeedModulusA, sSeedModulusB, sSeedModulusD, sSeedModulusM, sSeedModulusTest;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
  /* Derive four hash registers (hashRegA..hashRegD) from the two integer seeds, fill the
     97-slot table with halved-weight sums of the hash-bit test, then set the
     subtract-with-borrow cursor state (acc/lag/wrap, indices 96 and 32) and mark
     the block initialized. */
void initRngStateBlock(void *rngState, int seedA, int seedB)
{
  RngState *state = (RngState *)rngState;
  int hashRegA = (int)(float)fmodThunk((float)seedA / sSeedDivisorA, sSeedModulusA) + 2;
  int hashRegB = (int)(float)fmodThunk((float)seedA, sSeedModulusA) + 2;
  int hashRegC = (int)(float)fmodThunk((float)seedB / sSeedDivisorB, sSeedModulusB) + 1;
  int hashRegD = (int)(float)fmodThunk((float)seedB, sSeedModulusD);
  int slot;
  int bit;
  float dScaled;
  for (slot = 0; slot <= RNG_LAST_INDEX; slot++)
  {
    float slotValue = 0.0f;
    float bitWeight = 0.5f;
    bit = 0;
    if (bit <= 23)
    {
    do
    {
      int hashStep = (int)(float)fmodThunk((float)hashRegC * (float)fmodThunk((float)(hashRegA * hashRegB), sSeedModulusM), sSeedModulusM);
      do { hashRegA = hashRegB;
      hashRegB = hashRegC;
      hashRegC = hashStep;
      dScaled = 53.0f * (float)hashRegD + 1.0f;
      hashRegD = (int)(float)fmodThunk(dScaled, sSeedModulusD);
      if ((float)fmodThunk((float)(hashRegD * hashStep), sSeedModulusTest) >= 32.0f)
      {
        slotValue += bitWeight;
      } } while (0);
      bitWeight = bitWeight * (0.5f);
    next_j:
      bit++;
    }
    while (bit <= 23);
    }
    state->table[slot] = slotValue;
  }
  /* Second-stage constants: 0.021602869f, 0.45623308f and 0.99999982f (k/2^24 steps). */
  state->acc = 362436.0f / 16777216.0f;
  state->lag = 7654321.0f / 16777216.0f;
  state->wrap = 16777213.0f / 16777216.0f;
  state->index0 = RNG_LAST_INDEX;
  state->index1 = 32;
  state->initialized = 1;
}
#pragma pop
/* Advance one RNG state block by a subtract-with-borrow step and return the next
 * float in [0,1): difference the two table cursors (wrapping negatives back into
 * range), decrement both cursors, update the second-stage accumulator, then return
 * the delta minus that accumulator wrapped into range. */
float nextRngFloat(void *rngState) {
    RngState *state = (RngState *)rngState;
    int index0 = state->index0;
    int index1 = state->index1;
    float *value0 = &state->table[index0];
    float *value1 = &state->table[index1];
    float delta = *value0 - *value1;
    if (delta < 0.0f)
        delta = rngOne + delta;
    *value0 = delta;
    {
        int n = state->index0 - 1;
        state->index0 = n;
        if (n < 0) state->index0 = RNG_LAST_INDEX;
    }
    {
        int n = state->index1 - 1;
        state->index1 = n;
        if (n < 0) state->index1 = RNG_LAST_INDEX;
    }
    {
        float t = state->acc - state->lag;
        *(volatile float *)&state->acc = t;
        if (t < 0.0f) {
            t = t + state->wrap;
            *(float *)&state->acc = t;
        }
    }
    {
        float result = delta - state->acc;
        if (result < 0.0f)
            return rngOne + result;
        return result;
    }
}

