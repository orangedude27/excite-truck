// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef unsigned char u8;
extern float sCatchupStatus[];
extern int lbl_8055E174;
extern double lbl_80561468;
extern float sDefaultCatchupValue;
void updateCatchupStatus(void);
extern int sCatchupCarLimit;
extern float sCatchupValueFloor, sRoundHalf;
extern float sCatchupParams[];
extern int getSceneState(void);
extern void readCatchupParams(float*, int);
extern void getStageTableRow(int*, float*, int);
extern void *getValueFile(void *);
extern void releaseValueFile(void *);
extern void Abend_Panic(const char *);
extern int stricmp(const char *, const char *);
extern char lbl_8032C390[];
extern const char *lbl_802F9388[];
extern char lbl_80559CD8;
#pragma push
#pragma cplusplus on
#pragma scheduling invalid_target
#pragma paired off
#pragma paired_single off
#pragma processor 750
#pragma use_lmw_stmw off
#pragma readonly_strings off
#pragma pool_strings off
/* Fill a 3x4 catch-up-assist parameter table from catchup.val: one row each for Easy, Medium and Hard. */
extern "C" void readCatchupParams(float *outParams, int carCount) {
    struct ValueFileList {
        virtual void v0() = 0;
        virtual void *getAt(int) = 0;
    };
    struct ValueFileSection {
        virtual const char *getName() = 0;
    };
    struct ValueFileData {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual float getFloat(const char *) = 0;
    };
    const char **difficultyName;
    float *paramRow;
    void *valueTable;
    void *entry;
    int entryIndex;
    const char *sectionName;
    unsigned int difficultyIndex;
    valueTable = getValueFile((void *)"catchup.val");
    if (valueTable == 0) goto error;
    entryIndex = 0;
    while ((entry = ((ValueFileList *)valueTable)->getAt(entryIndex)) != 0) {
        sectionName = ((ValueFileSection *)entry)->getName();
        const char *difficultyNames[3] = { "Easy", "Medium", "Hard" };
        paramRow = outParams;
        for (difficultyIndex = 0, difficultyName = difficultyNames; difficultyIndex < 3; difficultyIndex++, difficultyName++, paramRow += 4) {
            if (stricmp(*difficultyName, sectionName) == 0) {
                paramRow[0] = ((ValueFileData *)entry)->getFloat("begin_t");
                paramRow[1] = ((ValueFileData *)entry)->getFloat("effect_t");
                paramRow[2] = ((ValueFileData *)entry)->getFloat("speed_factor");
                paramRow[3] = (float)carCount * ((ValueFileData *)entry)->getFloat("compare_car_pct");
            }
        }
        entryIndex++;
    }
    releaseValueFile(valueTable);
    return;
error:
    ((void (*)(const char *, ...))Abend_Panic)("no catchup.val?");
}
#pragma pop

#pragma cplusplus on
extern "C" int getVehicleSlotIndex(int);
extern "C" int getDeitySlotCount(void);
extern "C" int getDeitySlotForRank(int);
extern "C" void *getDeitySlotThunk(int);
extern "C" float getDeitySlotRankGap(int, int);
extern "C" u8 readCatchupScore(float *);
extern "C" void updateCatchupStatus(void);
extern float sCatchupScoreThreshold;
#pragma scheduling 603
/* Periodic catch-up update (every 8 ticks, from updatePeriodicTick). If player 0 is
 * ahead of the last AI car compared (up to sCatchupCarLimit of them, walked from the
 * top rank down), it stores the ranking gap getDeitySlotRankGap(player, ai) in the
 * status record and flags it when the gap falls below sCatchupScoreThreshold. Then,
 * when that flag is set, it turns the stored score into the catch-up value at +0x8 by
 * lerping from sDefaultCatchupValue toward sCatchupParams[2] with the score's
 * progress ratio clamped to [0, 1]; otherwise it resets the value to the default. */
void updateCatchupStatus(void) {
    /* Deity (AI truck) slot wrapper: vtable slot 2 returns the truck object. */
    struct Dummy {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void *get() = 0;
    };
    float storedScore;   /* catch-up score read back out of the status record */
    int playerSlot;      /* deity slot of player 0's vehicle, negative when absent */
    void *bestItem;      /* truck object of the last AI car compared */
    int remaining;       /* how many more AI cars the scan may look at */
    int rank;            /* 0-based rank being visited, walking downward */
    int bestIndex;       /* deity slot of the last AI car compared */
    double score;
    float rounded;

    *((volatile u8 *)sCatchupStatus + 4) = 0;
    playerSlot = getVehicleSlotIndex(0);
    if (playerSlot >= 0) {
        remaining = sCatchupCarLimit;
        bestItem = 0;
        bestIndex = -1;
        rank = getDeitySlotCount() - 1;
        while (rank >= 0) {
            bestIndex = getDeitySlotForRank(rank);
            bestItem = ((struct Dummy *)getDeitySlotThunk(bestIndex))->get();
            remaining--;
            if (remaining <= 0) break;
            rank--;
        }
        if (bestItem != 0) {
            /* Player's truck is ahead of the last compared AI car: rescore the gap. */
            if (*(int *)((char *)((struct Dummy *)getDeitySlotThunk(playerSlot))->get() + 4) >
                *(int *)((char *)bestItem + 4)) {
                sCatchupStatus[0] = getDeitySlotRankGap(playerSlot, bestIndex);
                *(int *)((char *)sCatchupStatus + 0xc) = bestIndex;
                *((u8 *)sCatchupStatus + 4) = (sCatchupStatus[0] < sCatchupScoreThreshold);
            }
        }
    }
    if (((int (*)(float *))readCatchupScore)(&storedScore) != 0) {
        float scoreOverEffect;
        float beginTime;
        float speedFactor;
        float progressRatio;
        float effectWindow;
        float catchupValue;
        beginTime = sCatchupParams[0];
        scoreOverEffect = storedScore - beginTime;
        catchupValue = sDefaultCatchupValue;
        effectWindow = (beginTime + sCatchupParams[1]) - beginTime;
        speedFactor = sCatchupParams[2];
        progressRatio = scoreOverEffect / effectWindow;
        catchupValue = (catchupValue < progressRatio) ? catchupValue : progressRatio;
        catchupValue = (catchupValue > sCatchupValueFloor) ? catchupValue : sCatchupValueFloor;
        sCatchupStatus[2] = sDefaultCatchupValue + catchupValue * (speedFactor - sDefaultCatchupValue);
    } else {
        sCatchupStatus[2] = sDefaultCatchupValue;
    }
}
#pragma cplusplus reset

/* Sets up the catch-up parameters for a race: reads the Easy/Medium/Hard rows from
 * catchup.val (readCatchupParams), interpolates each field with the current stage's
 * progress, stores them in sCatchupParams, rounds compare_car_pct*carCount into
 * sCatchupCarLimit (the number of AI cars the catch-up pass compares, at least 1),
 * and clamps the speed_factor endpoint to at most sDefaultCatchupValue. */
void setupCatchupParams(int carCount) {
    float paramRows[12]; /* 3 difficulty rows x {begin_t, effect_t, speed_factor, compare_car_pct} */
    int rowIndex;        /* interpolated row index from the stage table */
    float stageProgress; /* 0..1 blend between the two neighbouring difficulty rows */
    volatile float *p;
    volatile float *dst;
    float t0, t1, t2, t3;
    float vf;
    double v;
    int index;
    int limit;
    int roundedPct;
    *((unsigned char*)sCatchupStatus + 4) = 0;
    readCatchupParams(paramRows, carCount);
    index = *(int*)((char*)getSceneState() + 0xC);
    getStageTableRow(&rowIndex, &stageProgress, index);
    p = paramRows + rowIndex * 4;
    dst = (volatile float *)sCatchupParams;
    t0 = p[4];
    t1 = p[0];
    dst[0] = t1 + stageProgress * (t0 - t1);
    t0 = p[5];
    t1 = p[1];
    dst[1] = t1 + stageProgress * (t0 - t1);
    t0 = p[6];
    t1 = p[2];
    dst[2] = t1 + stageProgress * (t0 - t1);
    t0 = p[7];
    t1 = p[3];
    vf = (float)(t1 + stageProgress * (t0 - t1));
    dst[3] = vf;
    vf = dst[3];
    if (vf < sCatchupValueFloor) v = vf - sRoundHalf;
    else v = sRoundHalf + vf;
    limit = (int)v;
    roundedPct = 1;
    if (limit > 1) roundedPct = limit;
    limit = carCount - 1;
    if (roundedPct < limit) limit = roundedPct;
    sCatchupCarLimit = limit;
    sCatchupParams[2] = (sCatchupParams[2] < sDefaultCatchupValue) ? sCatchupParams[2] : sDefaultCatchupValue;
}
#pragma scheduling on
/* Reset the shared status record: set the value at +0x08 to its default of 1.0,
 * clear the periodic-update counter, and clear the flag byte at +0x04. */
/* Reset the shared catchup status record: default the catchup value (+0x8), clear the periodic-update counter, and clear the below-threshold flag (+0x4). */ void resetCatchupStatus(void) {
    *(float *)((char *)sCatchupStatus + 8) = sDefaultCatchupValue;
    lbl_8055E174 = 0;
    *((u8 *)sCatchupStatus + 4) = 0;
}

#define sPeriodicUpdateCounter lbl_8055E174

/* Increments the periodic-update tick counter and refreshes the shared status
   record every 8 ticks. */
/* Increments the periodic-update tick counter and refreshes the shared catch-up status record every 8 ticks. */ void updatePeriodicTick(void) {
    sPeriodicUpdateCounter++;
    if ((sPeriodicUpdateCounter & 7) == 0) {
        updateCatchupStatus();
    }
}

/* Copies the stored score (record +0x0) into *outScore and returns the flag
 * byte at +0x4, which records whether that score fell below the threshold. */
/* Copy the stored catchup score into *outScore and return the flag byte at +4 (whether that score fell below the threshold). */ u8 readCatchupScore(float *outScore) {
    *outScore = sCatchupStatus[0];
    return *((u8 *)sCatchupStatus + 4);
}
