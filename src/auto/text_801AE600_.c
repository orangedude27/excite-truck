#include <types.h>

/* Competitor table (see CompetitorTable below), inside the static race block
   that starts at staticRaceBlock. */
#pragma pool_data on
float staticRaceBlock[16] = { 0 };
int lbl_80435780[0x3E8 / 4] = { 0 };
#pragma pool_data reset
extern float getCompetitorScore(int, float *);
extern void *getRaceResultByIndex(int);
extern void recordPlacingCallback();
extern int *gRaceResultTable;
extern unsigned char *getCarRecord(int);
extern int queryArenaMasterState(void);
extern int buildCompetitorResultTable(void *);
extern int operatorNew(int, const char *);
extern void initRecordMgr(int *);
extern const char lbl_803359A0[];
extern char s_floatEpsilon[];
extern float raceSpeedScale;
extern float raceTimeMinimum;
  extern float gRaceTimeFallback;
  extern float defaultRaceTime;
extern float sInvalidTimeScore;
extern int gRecordMgr;
extern signed char gResultsReady;
  extern int gRaceLapCountTarget;
  extern double lbl_80562568;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern const char lbl_80335980[];
extern const char lbl_80335990[];
extern const char lbl_803359AC[];
extern const char lbl_803359BC[];
extern const char lbl_803359CC[];
extern int operatorNewArray(int, const char *);
extern int carTypeIsReal(int, void *);
extern float lbl_80562574;
extern void createRecordMgr(void);
/* End-of-race bookkeeping.  One static block at staticRaceBlock holds
 *   +0x000  one { score, spare } f32 pair per competitor (Pair8)
 *   +0x040  lbl_80435780: the competitor table (CompetitorTable)
 * and it points at the tables the race allocates on the heap:
 *   gCarLapTable "CarLapTable"      8 slots, a LapResultTable (0x1F5 laps) each
 *   gRaceResultTable "RaceResultTable"  { RaceResult *records; s32 count; }
 *   gRecordMgr "RecordMgr"        handle the stubbed event callbacks take.
 */
typedef struct {
    unsigned char b[0x60];
} Blob60;
typedef struct {              /* one competitor of the race, 0x78 bytes */
    int id;                   /* 0x00 competitor id; 0x50 is one that sets laps */
    Blob60 b;
    int f64, f68, f6c;
    unsigned char f70;        /* 0x70 & 3: state; 0 = still to be placed */
    int f74;
} Ent78;
typedef struct {              /* what lbl_80435780 points at */
    Ent78 entry[8];
    s32 count;                /* 0x3C0 competitors in the table */
    s32 pad;                  /* 0x3C4 */
    s32 order[8];             /* 0x3C8 entry indices, qsort'ed by placing */
} CompetitorTable;
typedef struct {              /* one RaceResultTable record, 0x1C bytes */
    f32 time;                 /* 0x00 computeRaceResultSpeed turns this into the speed */
    f32 speed;                /* 0x04 */
    f32 lapTime;              /* 0x08 the value the placing is sorted by */
    s16 rank;                 /* 0x0C placing; 1 = first, 0 = unplaced */
    u16 flags;                /* 0x0E & 1 took part, & 8 disqualified */
    s16 points;               /* 0x10 for the placing (getPointsForPlacing, stubbed) */
    s16 bonus;                /* 0x12 */
    s16 score;                /* 0x14 shared out by fn_801AEBD0 */
    s16 f16;                  /* 0x16 first sort key of compareRaceResultsByPlacing */
    s16 f18;
    s16 carId;                /* 0x1A racer the record belongs to (getDeitySlotPlacement) */
} RaceResult;
typedef struct {
    char pad[0x20];
    Ent78 e[8];
} Src;
typedef struct {
    float a;
    float b;
} Pair8;

#define COMPETITOR_SETS_LAPS 0x50 /* the competitor id the end-of-race lap tables track */

int isFlagBitSet(int arg0);
#pragma dont_inline on
/* True for competitor id 0x50, the one racer the end-of-race tables keep lap
   times for: createRaceResultTables gives that competitor a CarLapTable slot and
       reportLapCompetitorPlacing looks its placing up. */
/* True for COMPETITOR_SETS_LAPS (0x50), the one racer whose lap times the end-of-race tables keep. */ int isLapTrackedCompetitor(int competitorId) {
    return competitorId == COMPETITOR_SETS_LAPS;
}
#pragma dont_inline reset

/* Points award for a finishing rank: writes RaceResult.points for the given placing
 * (1 = first) in the race/result context, but in this build always returns 0. */
short getPointsForPlacing(int context, short placing) {
    return 0;
}

#pragma dont_inline on
/* True when bit 0 of `flags` is set; callers test an entry's 16-bit flag field this way to
 * check its active/valid mark. */
int isFlagBitSet(int flags) {
    return flags & 1;
}
#pragma dont_inline reset

#pragma dont_inline on
/* True when the result record's flags field (+0x0E) has its active bit (bit 0) set. */
int isRaceResultActive(void *result) {
    return isFlagBitSet(((RaceResult *)result)->flags);
}

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Assign race-result points and bonuses: find the highest score (+0x14) among the
 * active result records (recording every tie), then give each active record its
 * placing-based points from getPointsForPlacing in +0x10, a +5 bonus in +0x12 for a
 * nonzero score, and another +5 if it is tied for the top score. */
void assignRaceResultPoints(int context) {
    struct {
        int numTied;
        int indices[8];
        int bestScore;
    } topScores;
    register int recordIndex;
    register int byteOffset;
    register int scanIndex;
    register char *record;
    register int tieIndex;
    char *resultRecord;
    topScores.bestScore = -1;
    topScores.numTied = 0;
    for (scanIndex = 0, byteOffset = 0; scanIndex < lbl_80435780[0x3C0 / 4]; byteOffset += 0x1C, scanIndex++) {
        record = (char *)*gRaceResultTable + byteOffset;
        if (isRaceResultActive(record) != 0) {
            if (*(short *)(record + 0x14) >= topScores.bestScore) {
                if (*(short *)(record + 0x14) > topScores.bestScore) {
                    topScores.numTied = 0;
                }
                topScores.indices[topScores.numTied++] = scanIndex;
                topScores.bestScore = *(short *)(record + 0x14);
            }
        }
    }
    for (recordIndex = 0, scanIndex = 0; recordIndex < lbl_80435780[0x3C0 / 4]; scanIndex += 0x1C, recordIndex++) {
        resultRecord = (char *)*gRaceResultTable + scanIndex;
        if (isRaceResultActive(resultRecord) != 0) {
            *(short *)(resultRecord + 0x10) = getPointsForPlacing(context, *(short *)(resultRecord + 0xC));
            *(short *)(resultRecord + 0x12) = 0;
            if (*(short *)(resultRecord + 0x14) != 0) {
                *(short *)(resultRecord + 0x12) += 5;
            }
            for (tieIndex = 0; tieIndex < topScores.numTied; tieIndex++) {
                if (recordIndex == topScores.indices[tieIndex]) {
                    *(short *)(resultRecord + 0x12) += 5;
                }
            }
        }
    }
}
/* Return the placement state (low 2 bits of byte 0x70) of a race competitor; 0 means still unplaced. */
/* Return a race competitor's placing state: low 2 bits of its +0x70 byte; 0 means still unplaced. */ int getCompetitorPlacingState(void *entry) {
    return ((Ent78 *)entry)->f70 & 3;
}
#pragma dont_inline reset

#pragma scheduling invalid_target
/* End of the race-result pass: in mode 2 with a full grid, look up the placing
   of the last competitor that sets lap times (id 0x50) and is still unplaced,
   and hand it to the RecordMgr callback (recordPlacingCallback, stubbed out here).  The
   competitor table holds 8 records, so the count > 10 test never lets it run. */
/* End of race-result pass (mode 2, full grid): find the unplaced lap-time competitor (id 0x50) with the best rank and report it to the RecordMgr callback. */ void reportLapCompetitorPlacing(s32 mode) {
    register s32 hasFullGrid;
    register CompetitorTable *competitorTable;
    register Ent78 *competitor;
    s16 rank;
    s32 index;

    hasFullGrid = 0;
    if (mode == 2 && ((CompetitorTable *)lbl_80435780)->count > 10)
        hasFullGrid = 1;
    if (hasFullGrid != 0) {
        competitor = (Ent78 *)lbl_80435780;
        competitorTable = (CompetitorTable *)competitor;
        rank = 0;
        index = 0;
        for (; index < competitorTable->count; competitor++, index++) {
            if (competitor->id == 0x50 && getCompetitorPlacingState(competitor) == 0) {
                RaceResult *result = (RaceResult *)getRaceResultByIndex(index);
                if (result != 0)
                    rank = result->rank;
            }
        }
        if (rank >= 1)
            recordPlacingCallback(gRecordMgr, rank);
    }
}
#pragma scheduling on
extern int gRaceLapCountTarget;
extern float raceTimeMinimum;
extern double lbl_80562568;
/* Mark a race-result flags word as "took part" (0x1); when extra is nonzero also set 0x4. */
/* Sets the took-part flag (bit 0) of a RaceResult flags word; when extra is nonzero it also sets bit 2 (0x4), used by initMissingRaceResults for placeholder results. */ void markRaceResultTookPart(unsigned short *flags, int extra) {
    unsigned short marked = *flags | 1;
    *flags = marked;
    if (extra) *flags = marked | 4;
}

#pragma scheduling invalid_target
/* Compute a RaceResult's speed (+0x04) from its time and entry count: with a positive count and time above raceTimeMinimum, speed = raceSpeedScale*count/time, normalized by count/gRaceLapCountTarget; otherwise the speed is the defaultRaceTime sentinel. */ /* Compute a race-result record's speed (offset 0x04): when the count at offset 0x18 is positive and time (offset 0x00) exceeds 1, speed = (speedScale*count/time) * (count/maxCount); otherwise speed is set to -1. */ void computeRaceResultSpeed(void *result) {
    float resultSpeed;
    float raceTime;
    short entryCount;

    entryCount = *(short *)((char *)result + 0x18);
    if (entryCount > 0) {
        raceTime = *(float *)result;
        if (raceTime > raceTimeMinimum) {
            resultSpeed = (raceSpeedScale * (float)entryCount) / raceTime;
            *(float *)((char *)result + 4) = resultSpeed;
            *(float *)((char *)result + 4) =
                resultSpeed * ((float)(*(short *)((char *)result + 0x18)) / (float)gRaceLapCountTarget);
            return;
        }
    }
    *(float *)((char *)result + 4) = defaultRaceTime;
}

#pragma processor 750
#pragma dont_inline on
void initMissingRaceResults(void) {
    /* Gives every real car record's RaceResultTable slot a default result while it is
       still inactive: took-part and disqualified flags, the -1 default time, then the
       speed recomputed from those fields (which stays -1). */
    int recordCount;
    f32 defaultTime;
    int byteOffset;
    int index;
    RaceResult *result;
    recordCount = getRealCarRecordCount();
    defaultTime = defaultRaceTime;
    index = 0;
    byteOffset = 0;
    while (index < recordCount) {
        if (index < gRaceResultTable[1]) {
            result = (RaceResult *)((char *)gRaceResultTable[0] + byteOffset);
            if (!isRaceResultActive(result)) {
                markRaceResultTookPart(&result->flags, 1);
                result->flags |= 8; /* disqualified */
                result->time = defaultTime;
                computeRaceResultSpeed(result);
            }
        }
        byteOffset += 0x1C;
        index++;
    }
}
#pragma dont_inline reset
#pragma processor gekko

/* Return the competitor's race-result time (entry+8), writing the derived speed raceSpeedScale/time through outValue; -1 speed and an 86400 s fallback time when the entry is inactive. */ float getCompetitorRaceTime(int competitorIndex, float *outValue) {
    /* Returns a competitor's stored lap/time value, optionally writing a derived inverse value to outValue. */
    char *entry;
    if (outValue != 0) *outValue = defaultRaceTime;
    entry = (char *)gRaceResultTable[0] + competitorIndex * 0x1C;
    if (isRaceResultActive(entry)) {
        if (outValue != 0) *outValue = raceSpeedScale / *(float *)(entry + 8);
        return *(float *)(entry + 8);
    }
    return gRaceTimeFallback;
}

#pragma small_data off
extern float defaultRaceTime;
extern float raceSpeedScale;
extern float gRaceTimeFallback;
extern int gRaceLapCountTarget;
extern double lbl_80562568;
extern float raceTimeMinimum;
extern void markRaceResultTookPart(unsigned short *, int);
extern void computeRaceResultSpeed(void *);
extern int getRealCarRecordCount(void);
extern double __fabs(double);
/* Three-way compare for qsort: values within the zero epsilon are equal, otherwise ordered by magnitude. */ int compareFloatsWithEpsilon(float lhs, float rhs) {
#define gZeroEpsilon s_floatEpsilon
    /* Three-way compare for qsort: values within the zero epsilon are equal, otherwise ordered by magnitude. */
    float diff = lhs - rhs;
    float magnitude = (float)__fabs((double)diff);
    if (magnitude <= *(float *)(void *)&gZeroEpsilon) return 0;
    if (rhs < lhs) return 1;
    return -1;
#undef gZeroEpsilon
}

#pragma push
#pragma dont_inline on
/* Compare two race-result indices by placement for qsort: sort non-disqualified
 * entries by their recorded rank key, break ties by race time, and push
 * disqualified or missing entries to the end. */
/* qsort comparator over race-result indices: rank key first, race time as tiebreak, disqualified or missing entries last. */ int compareRaceResultsByPlacing(const void *left, const void *right) {
    int leftIndex = *(const int *)left;
    int rightIndex = *(const int *)right;
    RaceResult *leftResult = (RaceResult *)getRaceResultByIndex(leftIndex);
    RaceResult *rightResult = (RaceResult *)getRaceResultByIndex(rightIndex);
    int cmp;

    if (leftResult != 0 && rightResult != 0) {
        unsigned short leftFlags = leftResult->flags;
        unsigned short rightFlags = rightResult->flags;
        if (((leftFlags | rightFlags) & 8) == 0) {
            short rightRankKey = rightResult->f16;
            short leftRankKey = leftResult->f16;
            if (leftRankKey == rightRankKey) {
                return compareFloatsWithEpsilon(leftResult->time, rightResult->time);
            }
            return leftRankKey - rightRankKey;
        }
        cmp = -1;
        if ((leftFlags & 8) != 0) {
            cmp = 1;
        }
        return cmp;
    }

    cmp = -1;
    if (leftResult == 0) {
        cmp = 1;
    }
    return cmp;
}
#pragma pop

#pragma push
#pragma processor 750
#pragma dont_inline on
/* Compare two entry IDs by their scores (from getCompetitorScore), treating values below 1.0 as a sentinel (10000.0). */
/* qsort comparator: orders two result IDs by score; scores below raceTimeMinimum count as sInvalidTimeScore. */ int compareRaceResultsByScore(const void *a, const void *b) {
    float scoreA;
    float scoreB;
    float adjustedB;
    int idB = *(const int *)b;
    scoreA = getCompetitorScore(*(const int *)a, 0);
    scoreB = getCompetitorScore(idB, 0);
    adjustedB = scoreB;
    if (scoreA < raceTimeMinimum)
        scoreA = sInvalidTimeScore;
    if (scoreB < raceTimeMinimum)
        adjustedB = sInvalidTimeScore;
    return compareFloatsWithEpsilon(scoreA, adjustedB);
}
#pragma dont_inline reset
#pragma pop

#pragma push
#pragma opt_common_subs off
void fn_801AEBD0(void)
{
  int value = gRaceLapCountTarget;
  int i;
  int share;
  int count = lbl_80435780[0x3C0 / 4];
  int remainder;
  short temp;
  for (i = 0; i < ((CompetitorTable *)lbl_80435780)->count; i++)
  {
    short *item = (short *) ((*gRaceResultTable) + (i * 0x1C));
    temp = item[0x14 / 2];
    value -= temp;
  }

  share = value / 3;
  remainder = value % 3;
  {
    int offset;
    for (offset = 0, i = 0; i < (*((volatile int *) (((char *) lbl_80435780) + 0x3C0))); i++, offset += 0x1C)
    {
      char *entry = ((char *) (*((volatile int *) gRaceResultTable))) + offset;
      short type = *((short *) (entry + 0xC));
      if (type < 4)
      {
        *((short *) (entry + 0x14)) += share;
        if (type == 1)
        {
          *((short *) ((((char *) (*((volatile int *) gRaceResultTable))) + offset) + 0x14)) += remainder;
        }
      }
    }

  }
}
#pragma pop
/* No-op callback (empty stub). */
/* Empty no-op step in the InitGameMenuSubsystems boot sequence. */ void noopBootStepStub(void) {

}

/* No-op teardown stub: called during the menu/bootstrap shutdown sequence but does nothing. */
/* Empty no-op step in the InitGameMenuSubsystems boot sequence. */ void raceResultsTeardownStub(void) {

}

extern signed char gArenaEventActive;
extern void notifyArenaMasterEventEnabled(void);
extern void stopArenaEventMaster(void);
extern float getCompetitorScore(int, float *);
extern int compareFloatsWithEpsilon(float, float);
extern void *getRaceResultByIndex(int);
/* Set the global arena-event flag (gArenaEventActive) to 1/true, then notify the
 * arena-event master via notifyArenaMasterEventEnabled (its f46 virtual call). */
void setArenaEventReplayFlag(void) {
    gArenaEventActive = 1;
    notifyArenaMasterEventEnabled();
}

/* Disable the arena event: clear its active flag and invoke the master object's stop handler (stopArenaEventMaster). */
/* Turn off the arena event: clear its active flag, then call the master's stop handler. */ void disableArenaEvent(void) {
#define s_arenaEventActive gArenaEventActive /* nonzero while the arena event is enabled */
    s_arenaEventActive = 0;
#undef s_arenaEventActive
    stopArenaEventMaster();
}

extern void *gCarLapTable;
extern int getDeitySlotCount(void);
extern int getDeitySlotPlacement(int);
extern int getContestLapTarget(void);
extern void *memset(void *, int, unsigned int);
#pragma push
#pragma processor 750
/* Reset the race's end-of-race tables: put every RaceResultTable record back to the default (fallback lap time, unplaced rank, deity-slot car id) and zero the lap counters of the 8 CarLapTable slots, then latch the contest lap-count target. */ void resetRaceResultTables(void)
{
  register int *resultTable;
  register RaceResult *record;
  register int recordIndex;
  register int recordOffset;
  register int lapTableIndex;
  register int counter;
  register int **lapTable;
  register int lapOffset;
  register int *carLapTable;
  register float fallbackTime;
  register int zero;
  if ((*((unsigned char *) (&gArenaEventActive))) == 0)
  {
    resultTable = gRaceResultTable;
    recordIndex = 0;
    fallbackTime = gRaceTimeFallback;
    recordOffset = 0;
    for (; recordIndex < resultTable[1]; recordIndex++)
    {
      int selected;
      record = (RaceResult *) (((char *) resultTable[0]) + recordOffset);
      memset(record, 0, 0x1C);
      record->lapTime = fallbackTime;
      counter = -100;
      record->rank = counter;
      if (recordIndex < getDeitySlotCount())
      {
        selected = getDeitySlotPlacement(recordIndex);
      }
      else
        if (1)
      {
        selected = -1;
      }
      record->carId = selected;
      recordOffset += 0x1C;
    }

    for (lapTableIndex = 0, lapTable = (int **) gCarLapTable; lapTableIndex < 8; lapTable++, lapTableIndex++)
    {
      carLapTable = *lapTable;
      if (carLapTable != 0)
      {
        counter = 0;
        lapOffset = 0;
        while (counter < carLapTable[1])
        {
          *((short *) ((((char *) carLapTable[0]) + lapOffset) + 6)) = 0;
          counter++;
          lapOffset += 8;
        }
      }
    }

  }
  gRaceLapCountTarget = getContestLapTarget();
}
#define COPY_BLOB96(d, s) \
    ((char *)(d))[4] = ((char *)(s))[4]; ((char *)(d))[5] = ((char *)(s))[5]; \
    ((char *)(d))[6] = ((char *)(s))[6]; ((char *)(d))[7] = ((char *)(s))[7]; \
    ((char *)(d))[8] = ((char *)(s))[8]; ((char *)(d))[9] = ((char *)(s))[9]; \
    ((char *)(d))[10] = ((char *)(s))[10]; ((char *)(d))[11] = ((char *)(s))[11]; \
    ((char *)(d))[12] = ((char *)(s))[12]; ((char *)(d))[13] = ((char *)(s))[13]; \
    ((char *)(d))[14] = ((char *)(s))[14]; ((char *)(d))[15] = ((char *)(s))[15]; \
    ((char *)(d))[16] = ((char *)(s))[16]; ((char *)(d))[17] = ((char *)(s))[17]; \
    ((char *)(d))[18] = ((char *)(s))[18]; ((char *)(d))[19] = ((char *)(s))[19]; \
    ((char *)(d))[20] = ((char *)(s))[20]; ((char *)(d))[21] = ((char *)(s))[21]; \
    ((char *)(d))[22] = ((char *)(s))[22]; ((char *)(d))[23] = ((char *)(s))[23]; \
    ((char *)(d))[24] = ((char *)(s))[24]; ((char *)(d))[25] = ((char *)(s))[25]; \
    ((char *)(d))[26] = ((char *)(s))[26]; ((char *)(d))[27] = ((char *)(s))[27]; \
    ((char *)(d))[28] = ((char *)(s))[28]; ((char *)(d))[29] = ((char *)(s))[29]; \
    ((char *)(d))[30] = ((char *)(s))[30]; ((char *)(d))[31] = ((char *)(s))[31]; \
    ((char *)(d))[32] = ((char *)(s))[32]; ((char *)(d))[33] = ((char *)(s))[33]; \
    ((char *)(d))[34] = ((char *)(s))[34]; ((char *)(d))[35] = ((char *)(s))[35]; \
    ((char *)(d))[36] = ((char *)(s))[36]; ((char *)(d))[37] = ((char *)(s))[37]; \
    ((char *)(d))[38] = ((char *)(s))[38]; ((char *)(d))[39] = ((char *)(s))[39]; \
    ((char *)(d))[40] = ((char *)(s))[40]; ((char *)(d))[41] = ((char *)(s))[41]; \
    ((char *)(d))[42] = ((char *)(s))[42]; ((char *)(d))[43] = ((char *)(s))[43]; \
    ((char *)(d))[44] = ((char *)(s))[44]; ((char *)(d))[45] = ((char *)(s))[45]; \
    ((char *)(d))[46] = ((char *)(s))[46]; ((char *)(d))[47] = ((char *)(s))[47]; \
    ((char *)(d))[48] = ((char *)(s))[48]; ((char *)(d))[49] = ((char *)(s))[49]; \
    ((char *)(d))[50] = ((char *)(s))[50]; ((char *)(d))[51] = ((char *)(s))[51]; \
    ((char *)(d))[52] = ((char *)(s))[52]; ((char *)(d))[53] = ((char *)(s))[53]; \
    ((char *)(d))[54] = ((char *)(s))[54]; ((char *)(d))[55] = ((char *)(s))[55]; \
    ((char *)(d))[56] = ((char *)(s))[56]; ((char *)(d))[57] = ((char *)(s))[57]; \
    ((char *)(d))[58] = ((char *)(s))[58]; ((char *)(d))[59] = ((char *)(s))[59]; \
    ((char *)(d))[60] = ((char *)(s))[60]; ((char *)(d))[61] = ((char *)(s))[61]; \
    ((char *)(d))[62] = ((char *)(s))[62]; ((char *)(d))[63] = ((char *)(s))[63]; \
    ((char *)(d))[64] = ((char *)(s))[64]; ((char *)(d))[65] = ((char *)(s))[65]; \
    ((char *)(d))[66] = ((char *)(s))[66]; ((char *)(d))[67] = ((char *)(s))[67]; \
    ((char *)(d))[68] = ((char *)(s))[68]; ((char *)(d))[69] = ((char *)(s))[69]; \
    ((char *)(d))[70] = ((char *)(s))[70]; ((char *)(d))[71] = ((char *)(s))[71]; \
    ((char *)(d))[72] = ((char *)(s))[72]; ((char *)(d))[73] = ((char *)(s))[73]; \
    ((char *)(d))[74] = ((char *)(s))[74]; ((char *)(d))[75] = ((char *)(s))[75]; \
    ((char *)(d))[76] = ((char *)(s))[76]; ((char *)(d))[77] = ((char *)(s))[77]; \
    ((char *)(d))[78] = ((char *)(s))[78]; ((char *)(d))[79] = ((char *)(s))[79]; \
    ((char *)(d))[80] = ((char *)(s))[80]; ((char *)(d))[81] = ((char *)(s))[81]; \
    ((char *)(d))[82] = ((char *)(s))[82]; ((char *)(d))[83] = ((char *)(s))[83]; \
    ((char *)(d))[84] = ((char *)(s))[84]; ((char *)(d))[85] = ((char *)(s))[85]; \
    ((char *)(d))[86] = ((char *)(s))[86]; ((char *)(d))[87] = ((char *)(s))[87]; \
    ((char *)(d))[88] = ((char *)(s))[88]; ((char *)(d))[89] = ((char *)(s))[89]; \
    ((char *)(d))[90] = ((char *)(s))[90]; ((char *)(d))[91] = ((char *)(s))[91]; \
    ((char *)(d))[92] = ((char *)(s))[92]; ((char *)(d))[93] = ((char *)(s))[93]; \
    ((char *)(d))[94] = ((char *)(s))[94]; ((char *)(d))[95] = ((char *)(s))[95]; \
    ((char *)(d))[96] = ((char *)(s))[96]; ((char *)(d))[97] = ((char *)(s))[97]; \
    ((char *)(d))[98] = ((char *)(s))[98]; ((char *)(d))[99] = ((char *)(s))[99];
#pragma push
#pragma paired_single off
void createRaceResultTables(Src *arg0)
{
  int *p;
  int *q;
  int i;
  char *base = (char *) staticRaceBlock;
  gResultsReady = 1;
  q = (int *) lbl_803359BC;
  do { p = (int *) operatorNew(0x24, lbl_80335980);
  if (p != 0)
  {
    memset(p, 0, 0x20);
    p[8] = 8;
  }
  gCarLapTable = p;
  q = (int *) operatorNew(8, lbl_80335990);
  if (q != 0)
  {
    float v;
    q[1] = 8;
    q[0] = operatorNewArray(q[1] * 0x1C, lbl_803359CC);
    v = gRaceTimeFallback;
    for (i = 0; i < q[1]; i++)
    {
      int off = i * 0x1C;
      char *d = ((char *) q[0]) + off;
      int sel;
      memset(d, 0, 0x1C);
      *((float *) (d + 8)) = v;
      *((short *) (d + 0xC)) = -100;
      sel = (i < getDeitySlotCount()) ? (getDeitySlotPlacement(i)) : (-1);
      *((short *) (d + 0x1A)) = sel;
    }

  }
  gRaceResultTable = q;
  gRecordMgr = ((int (*)(void *)) createRecordMgr)(arg0); } while (0);
  {
    Ent78 *dst = (Ent78 *) (((char *) staticRaceBlock) + 0x40);
    int *dcount = (int *) (((char *) dst) + 0x3C0);
    *dcount = 0;
    for (i = 0; i < (*((int *) (((char *) arg0) + 0x3E0))); i++)
    {
      Ent78 *s = &arg0->e[i];
      Ent78 *d = &dst[i];
      int id = s->id;
      if (carTypeIsReal(id, ((char *) arg0) + 0x3E4) == 0)
      {
        break;
      }
      d->id = id & 0xFFFF;
      COPY_BLOB96(d, ((char *) s) + 0x20);
      d->f6c = *((int *) (((char *) s) + 0x6C));
      d->f64 = *((int *) (((char *) s) + 0x64));
      d->f68 = *((int *) (((char *) s) + 0x68));
      d->f70 = *(((char *) s) + 0x70);
      d->f74 = *((int *) (((char *) s) + 0x74));
      ((int *) (base + 0x408))[i] = i;
      (*dcount)++;
      if (isLapTrackedCompetitor(id) != 0)
      {
        int *r = (int *) gCarLapTable;
        int *t = (int *) operatorNew(8, lbl_803359AC);
        if (t != 0)
        {
          int k;
          t[1] = 0x1F5;
          t[0] = operatorNewArray(0xFA8, (const char *) q);
          for (k = 0; k < t[1]; k++)
          {
            *((short *) ((((char *) t[0]) + (k * 8)) + 6)) = 0;
          }

        }
        r[i] = (int) t;
      }
    }

  }
  {
    float *fp = (float *) base;
    int n = *((int *) (((char *) base) + 0x400));
    for (i = 0; i < n; i++)
    {
      *(fp++) = defaultRaceTime;
      *(fp++) = raceTimeMinimum;
    }

  }
  gArenaEventActive = 0;
  raceSpeedScale = lbl_80562574;
  gRaceLapCountTarget = -1;
  {
    char *p4 = base + 0x428;
    for (i = 0; i < 4; i++, p4 += 0x10)
    {
      memset(p4, 0, 0x10);
    }

  }
}
#pragma pop
extern void deleteRecordMgr(int);
extern void freeNewArrayBlock(void *);
  /* fn_80128668: frees a C++ new object from ring allocation source id 3 (tail-call to
     MemFreeRing(obj, 3)). Rename to freeRingNewObject is blocked: a stale index references
     a non-existent build target text_800D86F0.o, so rename_symbol cannot rebuild. */
  extern void fn_80128668();
/* Heap-backed end-of-race tables: gCarLapTable (the car-lap-table slot array),
   gRaceResultTable, gRecordMgr and gResultsReady are allocated by
   createRaceResultTables and released by destroyRaceResultTables below. */
#pragma scheduling invalid_target
/* Tear down the heap-backed end-of-race tables created by createRaceResultTables. */ void destroyRaceResultTables(void) {
    /* Tear down the heap-backed end-of-race tables allocated by createRaceResultTables:
       destroy the RecordMgr, free each of the 8 CarLapTables (their lap arrays
       and the table structs), then the table array, and finally the
       RaceResultTable and its records. */
    register unsigned int slotIndex;
    register int **slot;
    register int *lapTable;
    register int **carLapTable;
    int recordMgr = gRecordMgr;
    int zero = 0;
    gResultsReady = 0;
    deleteRecordMgr(recordMgr);
    carLapTable = (int **)gCarLapTable;
    gRecordMgr = zero;
    if (carLapTable != 0) {
        slot = carLapTable;
        for (slotIndex = 0; slotIndex < 8U; slotIndex++, slot++) {
            lapTable = *slot;
            if (lapTable != 0) {
                if (lapTable != 0) {
                    freeNewArrayBlock((void *)*lapTable);
                    *lapTable = zero;
                    fn_80128668(lapTable);
                }
                *(volatile int **)slot = 0;
            }
        }
        fn_80128668(carLapTable);
    }
    {
        register int **raceResultTable;
        raceResultTable = (int **)gRaceResultTable;
        gCarLapTable = 0;
        if (raceResultTable != 0) {
            freeNewArrayBlock((void *)*raceResultTable);
            *raceResultTable = 0;
            fn_80128668(raceResultTable);
        }
    }
    gRaceResultTable = 0;
}
#pragma scheduling on

#pragma scheduling invalid_target
/* End-of-race pass: mark each RaceResultTable record that took part and whose CarMgr car record is active with the 0x2 flag bit at +0xE. */ void markRaceResultsWithActiveCar(void) {
    int *tableBase = lbl_80435780;
    int byteOffset = 0;
    int index = 0;

    while (index < tableBase[0x3C0 / 4]) {
        char *result = (char *)gRaceResultTable[0] + byteOffset;
        if (isRaceResultActive(result) && *getCarRecord(index)) {
            *(unsigned short *)(result + 0xE) |= 2;
        }
        byteOffset += 0x1C;
        index++;
    }
}
extern int getActivePhysicsMode(void);
extern void initMissingRaceResults(void);
extern void markRaceResultsWithActiveCar(void);
extern void noopRecordCallback(void);
extern void noopRaceResultsCallback(void);
extern void noopRecordMgrRaceCallback(void);
extern int getSelectedLeague(void);
extern int compareRaceResultsByPlacing(const void *, const void *);
extern int compareRaceResultsByScore(const void *, const void *);
extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));
extern void logDeityStuffQualifyInfo(int, int, float);
#pragma small_data off
#pragma dont_inline on
#pragma pool_data on
void runEndOfRaceProcessing(void)
{
  CompetitorTable *tbl = (CompetitorTable *) lbl_80435780;
  register int mode;
  register unsigned int notTwo;
  register float *value;
  register int dataIndex;
  register int entryOffset;
  register int entryCount;
  register int rank;
  register int *sorted;
  register int finalIndex;
  register int *finalSorted;
  mode = getActivePhysicsMode();
  notTwo = ((unsigned int) ((2 - mode) | (mode - 2))) >> 31;
  if (notTwo == 0)
  {
    initMissingRaceResults();
  }
  markRaceResultsWithActiveCar();
  for (entryCount = 0, entryOffset = 0; entryCount < (*((int *) (((char *) gCarLapTable) + 0x20))); entryOffset += 4, entryCount++)
  {
    int *entry = *((int **) (((char *) gCarLapTable) + entryOffset));
    if (entry != 0)
    {
      ((void (*)(int, int, int)) noopRecordCallback)(gRecordMgr, entry[0], entry[1]);
    }
  }

  if (notTwo == 0)
  {
    ((void (*)(int, int, int)) noopRaceResultsCallback)(gRecordMgr, gRaceResultTable[0], gRaceResultTable[1]);
  }
  if (mode == 1)
  {
    value = (float *) staticRaceBlock;
    for (dataIndex = 0; dataIndex < tbl->count; dataIndex++, value += 2)
    {
      value[0] = getCompetitorRaceTime(dataIndex, value + 1);
    }

  }
  {
    sorted = (int *) tbl->order;
    qsort(sorted, tbl->count, 4, (mode == 1) ? (compareRaceResultsByScore) : (compareRaceResultsByPlacing));
  }
  {
    rank = 0;
    sorted = (int *) tbl->order;
    for (; rank < tbl->count; rank++, sorted++)
    {
      short index = *sorted;
      short rankValue = rank + 1;
      *((short *) ((((char *) gRaceResultTable[0]) + (index * 0x1C)) + 0xC)) = rankValue;
    }

  }
  fn_801AEBD0();
  assignRaceResultPoints((int) getSelectedLeague());
  if (notTwo == 0)
  {
    ((void (*)(int, int, int)) noopRecordMgrRaceCallback)(gRecordMgr, gRaceResultTable[0], gRaceResultTable[1]);
  }
  reportLapCompetitorPlacing(mode);
  if (mode == 1)
  {
    finalSorted = (int *) tbl->order;
    for (finalIndex = 0; finalIndex < tbl->count; finalSorted++, finalIndex++)
    {
      int index = *finalSorted;
      float itemValue = getCompetitorScore(index, 0);
      logDeityStuffQualifyInfo(index, finalIndex, itemValue);
    }

  }
}
#pragma pool_data reset
#pragma dont_inline reset
#pragma small_data on

#pragma scheduling on
/* Return the result-table entry at the given index, or NULL if out of range or invalid. */
/* Return the race-result entry at `index`, or NULL when out of range or the entry is not active. */ void *getRaceResultByIndex(int index) {
    void *entry = 0;

    if (index < gRaceResultTable[1]) {
        entry = (char *)gRaceResultTable[0] + index * 0x1C;
        if (!isRaceResultActive(entry)) {
            entry = 0;
        }
    }
    return entry;
}

#pragma small_data off
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma scheduling invalid_target
/* Populate a competitor summary buffer with count and per-entry result ids/states (skipped if blocked). */
/* Fill a competitor summary buffer (count header + 0x14-byte entries with each race result's placing, -1 when missing); skipped when the arena-event query or the deity-slot table build reports nonzero. */ void buildCompetitorSummary(void *output) {
    void *summary = output;
    char *entry;
    int count;
    register int index;
    register int zero;
    register int missingPlacing;

    if (queryArenaMasterState() != 0)
        goto done;
    if (buildCompetitorResultTable(summary) != 0)
        goto done;

    count = lbl_80435780[0x3C0 / 4];
    zero = 0;
    *(int *)summary = count;
    entry = (char *)summary + 0x10;
    *(int *)((char *)summary + 4) = zero;
    missingPlacing = -1;
    *((signed char *)summary + 0xC) = zero;
    *((signed char *)summary + 0xD) = 1;
    index = 0;

    for (; index < count; entry += 0x14, index++) {
        void *item = getRaceResultByIndex(index);
        if (item != 0) {
            *(int *)(entry + 4) = *(short *)((char *)item + 0xC);
            *(int *)(entry + 8) = zero;
            entry[0x10] = zero;
        } else {
            *(int *)(entry + 4) = missingPlacing;
            *(int *)(entry + 8) = zero;
            entry[0x10] = zero;
        }
    }

done:
    ;
}
#pragma scheduling on
#pragma dont_inline reset
#pragma use_lmw_stmw reset
#pragma small_data on
/* Read competitorId's {score, spare} pair from the static race block: return
   its score and, when spareOut is non-null, store its spare value there. */
float getCompetitorScore(int competitorId, float *spareOut) {
    if (spareOut != 0) *spareOut = *(float *)((char *)staticRaceBlock + 4 + (competitorId << 3));
    return staticRaceBlock[competitorId * 2];
}

/* Allocate the 4-byte RecordMgr (operatorNew tag "RecordMgr") and run its constructor
 * with -1, keeping the allocated object in r3 (callers store it in gRecordMgr). */
void createRecordMgr(void) {
    int recordMgr = operatorNew(4, lbl_803359A0);
    if (recordMgr != 0) {
        ((void (*)(int *, int))initRecordMgr)((int *)recordMgr, -1);
    }
}
/* RecordMgr deleting destructor: runs the CodeWarrior deleting-destructor helper with
 * deleteFlag = 1, freeing the ring-allocated object during end-of-race teardown. */
void deleteRecordMgr(int recordMgr) { deleteAndFreeObject(recordMgr, 1); }

extern int operatorNew(int, const char *);
extern void initRecordMgr(int *);
extern const char lbl_803359A0[];
extern float staticRaceBlock[];

/* RecordMgr constructor: clear the object's first field (used by createRecordMgr). */
void initRecordMgr(int *recordMgr) {
    *recordMgr = 0;
}

/* CodeWarrior deleting-destructor helper: free object via Mem_freeObject (fn_80128668)
   when deleteFlag > 0, then return object. */
/* Free the object via the ring deallocator when deleteFlag > 0, then return it. */ int deleteAndFreeObject(int obj, int deleteFlag) {
    if (obj != 0 && deleteFlag > 0) fn_80128668();
    return obj;
}

/* No-op RecordMgr callback.  The end-of-race pass (runEndOfRaceProcessing) fires it as
 * (record manager, result records, record count) once the RaceResult records
 * are ready, but this build ignores all three arguments. */
/* No-op RecordMgr callback fired once the RaceResult records are ready; args ignored. */ void noopRaceResultsCallback(void) {

}

/* Stubbed RecordMgr callback.  Once the race results are ranked, reportLapCompetitorPlacing reports
 * the finishing placing of the competitor the race keeps lap times for (id 0x50) as
 * (record manager, rank); this build ignores both arguments. */
/* Stubbed RecordMgr callback: ignored (record manager, rank) args from reportLapCompetitorPlacing. */ void recordPlacingCallback(int recordMgr, int rank) {

}

/* Stubbed RecordMgr callback.  The end-of-race pass (runEndOfRaceProcessing) fires it as
 * (record manager, result records, record count) once the RaceResult records
 * have been ranked and reported (fn_801AEBD0 / assignRaceResultPoints), when
 * mode == 2; this build ignores all three arguments. */
/* Stub RecordMgr callback fired with (record manager, result records, count) after race results are ranked when mode == 2; ignores all arguments. */ void noopRecordMgrRaceCallback(void) {

}

/* Empty record-callback stub invoked per car-lap entry during race-result processing. */ void noopRecordCallback(void) {
    /* Empty stub (no operation). */
}
extern int operatorNew(int, const char *);
extern void initRecordMgr(int *);
extern const char lbl_803359A0[];
extern float staticRaceBlock[];
extern int *gRaceResultTable;
extern unsigned char *getCarRecord(int);
extern int queryArenaMasterState(void);
extern int buildCompetitorResultTable(void *);
