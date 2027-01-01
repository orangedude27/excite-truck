// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed int s32;
typedef float f32;
typedef signed char s8;
typedef unsigned char u8;

/* The "proxer" (defaultProxer / currentProxer): the pairwise proximity table of
 * the racing cars. One ProxPair record per unordered pair of cars, plus one
 * ProxRow per car; every row carries three planes of carCount ProxPair
 * pointers, so a car can look up its relation to any other car (its own
 * entries stay 0). */
typedef struct ProxPair {
    s8 near;                    /* +0x00 the two cars are within the radius */
    u8 pad01[3];
    f32 time;                   /* +0x04 seconds until the two would meet */
    u8 hitA;                    /* +0x08 car A (+0x0C) is about to be hit */
    u8 pad09[3];
    s32 indexA;                 /* +0x0C the pair's lower car index */
    u8 hitB;                    /* +0x10 car B (+0x14) is about to be hit */
    u8 pad11[3];
    s32 indexB;                 /* +0x14 the pair's higher car index */
    f32 distSq;                 /* +0x18 dx * dx + dz * dz */
    f32 dx;                     /* +0x1C B's x minus A's */
    f32 dz;                     /* +0x20 B's z minus A's */
    f32 dSpeed;                 /* +0x24 B's speed minus A's */
    f32 dVelocity;              /* +0x28 B's forward velocity minus A's */
} ProxPair;                     /* 0x2C bytes */

typedef struct ProxRow {
    f32 x;                      /* +0x00 */
    f32 z;                      /* +0x04 */
    f32 speed;                  /* +0x08 */
    f32 velocity;               /* +0x0C */
    u8 pad10[4];
    u8 flag14;                  /* +0x14 */
    u8 active;                  /* +0x15 this car's row is filled in */
    u8 state;                   /* +0x16 the car's state bits */
    u8 pad17;
    ProxPair *relations[1];     /* +0x18 plane 0; 3 planes of carCount follow */
} ProxRow;                      /* 0x18 + 12 * carCount bytes */

typedef struct Proxer {
    s32 carCount;               /* +0x00 how many cars the table covers */
    s32 sortIndex;              /* +0x04 car the last sort (proxerSortIndexArray) was for */
    ProxPair *pairs;            /* +0x08 carCount * (carCount - 1) / 2 records */
    s32 rowStride;              /* +0x0C bytes per row: 0x18 + 12 * carCount */
    ProxRow *rows;              /* +0x10 one row per car */
    f32 time;                   /* +0x14 time the table was built */
} Proxer;                       /* 0x18 bytes */
#define F(p,o) (*(f32 *)((char *)(p)+(o)))
#define I(p,o) (*(s32 *)((char *)(p)+(o)))
#define B(p,o) (*(unsigned char *)((char *)(p)+(o)))
#define PAIR_AT(p,o) ((ProxPair *)((char *)(p)->pairs + (o)))   /* pair record o bytes into the table */
extern s32 currentProxer;
extern s32 defaultProxer;
extern s32 sProxerAllocTag;     /* the "Proxer" allocation tag passed to operatorNew */
extern void linkProxerRows(void*);
extern s32 destroyProxerTable(s32, s32);
extern s32 operatorNew(s32, s32*);
/* buildProxerTable (the proxer constructor) is defined below with its real types. */
extern f32 f_zero;
extern f32 sNegativeOne;
extern f32 sFrameDuration;      /* 0.0166834 s (~1/59.94): per-frame delta -> per-second rate */
extern f32 sVelocitySmoothing;  /* 0.8: smoothing applied to a row's per-second velocity */
extern s32 sProxerSortSpec[];   /* {0, -1, &compareProxPair}: compareProxPair as an MWCC pointer-to-member */
extern void proxerSortIndexArray(s32, s32 *, s32, s32, s32 *);
extern void updateProxerCarEntry(void *, s32);
extern s32 getRegisteredObject(s32);
extern s32 mrModelGetInstanceGroupList(s32);
extern void *getDeitySlotThunk(s32);
#pragma push
#pragma scheduling invalid_target   /* scheduling off: buildProxerTable and linkProxerRows only match unscheduled */
extern const char sProxerPairsAllocTag[];   /* allocation tag: "proxer delta." */
extern const char sProxerRowsAllocTag[];   /* allocation tag: "proxer tab" */
extern void *operatorNewArray(s32 size, const char *tag);
extern void *taggedMemAlloc(const char *tag, s32 size);
extern s32 constructNewArray();
extern void *memset(void *, s32, s32);
extern float getPathProgress(void);
extern void constructProxPair(void *);
/** Builds the proximity table ("proxer") for carCount cars: one ProxPair record
 * per unordered pair of cars, cleared and constructed by constructProxPair, plus a
 * carCount-row table whose rows hold three planes of pair pointers, which
 * linkProxerRows links up (a car's own entries stay 0). Returns the table, or the
 * half-built one if either allocation failed, with the build time recorded. */
Proxer *buildProxerTable(Proxer *proxer, s32 carCount) {
    s32 pairCount;
    s32 allocCount;
    s32 rowStride;
    s32 rowSize;
    s32 tableSize;
    ProxRow *rows;
    s32 product;
    s32 signBit;
    product = carCount * (carCount - 1);
    signBit = (s32)(((unsigned)product) >> 31);
    pairCount = (signBit + product) >> 1; /* product / 2, rounded down */
    proxer->carCount = carCount;
    allocCount = (pairCount > 1) ? pairCount : 1;
    proxer->pairs = (ProxPair *)constructNewArray(operatorNewArray(allocCount * sizeof(ProxPair) + 0x10, sProxerPairsAllocTag), (s32)&constructProxPair, 0, sizeof(ProxPair), allocCount);
    rowStride = carCount * 4 - carCount; /* the row's three pointer planes */
    rowSize = rowStride * 4 + 0x18;
    proxer->rowStride = rowSize;
    tableSize = carCount * rowSize;
    rows = (ProxRow *)taggedMemAlloc(sProxerRowsAllocTag, tableSize);
    proxer->rows = rows;
    if (rows != 0 && proxer->pairs != 0) {
        memset(rows, 0, tableSize);
        linkProxerRows(proxer);
    }
    proxer->time = getPathProgress();
    return proxer;
}
/** Element constructor for the ProxPair pool: clear the two car indices, the
 * displacement/speed/velocity fields and the near flag of a fresh record. */
void constructProxPair(void *pair) {
    f32 value = f_zero;
    ((ProxPair *)pair)->indexB = -1;
    ((ProxPair *)pair)->dVelocity = value;
    ((ProxPair *)pair)->dSpeed = value;
    ((ProxPair *)pair)->dz = value;
    ((ProxPair *)pair)->dx = value;
    ((ProxPair *)pair)->indexA = -1;
    ((ProxPair *)pair)->near = 0;
}

#pragma dont_inline on
/** Destroy a Proxer table: free its row block and its ProxPair array (which sits
 * behind a 0x10-byte array-pool header), clear defaultProxer, and delete the table
 * itself when deleteFlag > 0. Returns the table. */
s32 destroyProxerTable(s32 self, s32 deleteFlag) {
#define freeMemAllocBlock freeRingAllocBlock   /* release a "MemAlloc"-source (id 1) block */
#define freeCppObject     fn_80128668   /* release a C++ "new" object (operator delete) */
    Proxer *proxer;
    proxer = (Proxer *)self;
    if (self != 0) {
        if (proxer->rows != 0) {
            freeMemAllocBlock((s32)proxer->rows);
            proxer->rows = 0;
        }
        if (proxer->pairs != 0) {
            if (proxer->pairs != 0)
                freeNewArrayBlock((s32)proxer->pairs - 0x10);
            proxer->pairs = 0;
        }
        defaultProxer = 0;
        if (deleteFlag > 0)
            freeCppObject((void *)self);
    }
    return self;
#undef freeCppObject
#undef freeMemAllocBlock
}

#pragma opt_lifetimes off
#pragma push
#pragma use_lmw_stmw off
/** Link every unordered car pair: each pair record stores (i, j) and all three
 * relation planes of rows i and j point at it; rows start inactive. */
void linkProxerRows(void *proxer) {
    Proxer *g = (Proxer *)proxer;
    s32 i;
    s32 j;
    s32 k = 0;

    for (i = 0; i < g->carCount; i++) {
        ((ProxRow *)((char *)g->rows + i * g->rowStride))->active = 1;
        ((ProxRow *)((char *)g->rows + i * g->rowStride))->relations[i] = 0;
        ((ProxRow *)((char *)g->rows + i * g->rowStride))->relations[i + g->carCount] = 0;
        ((ProxRow *)((char *)g->rows + i * g->rowStride))->relations[i + g->carCount * 2] = 0;
        for (j = i + 1; j < g->carCount; j++) {
            ((ProxRow *)((char *)g->rows + i * g->rowStride))->relations[j] = &g->pairs[k];
            ((ProxRow *)((char *)g->rows + i * g->rowStride))->relations[j + g->carCount] = &g->pairs[k];
            ((ProxRow *)((char *)g->rows + i * g->rowStride))->relations[j + g->carCount * 2] = &g->pairs[k];
            ((ProxRow *)((char *)g->rows + j * g->rowStride))->relations[i] = &g->pairs[k];
            (&((ProxRow *)((char *)g->rows + j * g->rowStride))->relations[(unsigned int)i])[g->carCount] = &g->pairs[k];
            (&((ProxRow *)((char *)g->rows + j * g->rowStride))->relations[(unsigned int)i])[g->carCount * 2] = &g->pairs[k];
            g->pairs[k].indexA = (short)i;
            g->pairs[k].indexB = (short)j;
            k++;
        }
    }
}
#pragma pop
/** Update a proxer table entry, then zero its smoothed vector fields (+8, +0xC, +0x10). */
void resetProxerCarEntry(void *table, s32 index) {
    s32 entryBase;
    f32 zeroValue;
    updateProxerCarEntry(table, index);
    zeroValue = f_zero;
    entryBase = *(s32 *)((char *)table + 0x10) + index * *(s32 *)((char *)table + 0xC);
    *(f32 *)((char *)entryBase + 8) = zeroValue;
    *(f32 *)((char *)entryBase + 0xC) = zeroValue;
    entryBase = *(s32 *)((char *)table + 0x10) + index * *(s32 *)((char *)table + 0xC);
    *(f32 *)((char *)entryBase + 0x10) = zeroValue;
}

#pragma push
#pragma cplusplus on
#pragma scheduling 603
extern "C" void updateProxerCarEntry(void *arg0, s32 arg1) {
    struct Dummy {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void *v4();
    };
    int stride = *(int*)((char*)arg0 + 0xC);
    void *base = *(void**)((char*)arg0 + 0x10);
    void *entry = (char*)base + arg1 * stride;
    void *obj = ((Dummy*)getDeitySlotThunk(arg1))->v4();
    if (*(unsigned char*)((char*)entry + 0x15) != 0) {
        int c = (*(unsigned char*)((char*)entry + 0x15) == 0);
        void *r4, *r5;
        float f1, f2, f0, f3;
        *(unsigned char*)((char*)entry + 0x14) = c;
        r5 = *(void**)((char*)obj + 4);
        f2 = *(float*)((char*)obj + 8);
        r4 = *(void**)((char*)r5 + 0x14);
        f1 = *(float*)((char*)r5 + 0x2C);
        f0 = *(float*)((char*)r4 + 0x2C);
        f3 = *(float*)((char*)obj + 0x40);
        f0 = (f0 - f1) * f2 + f1;
        f2 = f3 + f0;
        f1 = *(float*)((char*)obj + 0x48) + *(float*)((char*)r5 + 0x30);
        if (c != 0) {
            f1 = *(float*)((char*)arg0 + 0x14) - f1;
        }
        *(float*)((char*)entry + 8) = *(float*)((char*)obj + 0x44);
        *(float*)((char*)entry + 0) = f2;
        *(float*)((char*)entry + 4) = f1;
        f2 = *(float*)((char*)entry + 0xC);
        *(float*)((char*)entry + 0xC) = *(float*)((char*)obj + 0x4C);
        if (*(unsigned char*)((char*)entry + 0x14) != 0) {
            *(float*)((char*)entry + 0xC) *= sNegativeOne;
        }
        f0 = *(float*)((char*)entry + 0xC);
        f1 = (f0 - f2) / sFrameDuration;
        f3 = *(float*)((char*)entry + 0x10);
        f0 = (f1 - f3) * sVelocitySmoothing + f3;
        *(float*)((char*)entry + 0x10) = f0;
        unsigned char flag = *(unsigned char*)((char*)*(void**)((char*)obj + 4) + 0x35);
        *(unsigned char*)((char*)entry + 0x16) = flag;
        if ((flag & ~1) && (flag & 1)) {
            void *sub = *(void**)((char*)*(void**)((char*)obj + 4) + 0x14);
            if (!(*(unsigned char*)((char*)sub + 0x35) & 1)) {
                *(unsigned char*)((char*)entry + 0x16) &= ~1;
            }
        }
    } else {
        float zero2 = f_zero;
        *(float*)((char*)entry + 4) = zero2;
        *(float*)((char*)entry + 0) = zero2;
        *(float*)((char*)entry + 0xC) = zero2;
        *(float*)((char*)entry + 8) = zero2;
        *(unsigned char*)((char*)entry + 0x16) = 0;
    }
}
#pragma pop

/** Set the active flag (+0x15) of car carIndex's row in the proxer table. */
void setProxerRowActive(void *proxerObj, s32 carIndex, signed char active) {
    Proxer *proxer = (Proxer *)proxerObj;
    ((ProxRow *)((char *)proxer->rows + carIndex * proxer->rowStride))->active = active;
}

#pragma scheduling 603
/** Sort the index array of one relation plane of car carIndex's proxer row (the
 * third plane, at rows + carIndex * rowStride + 0x18 + 8 * carCount) using
 * compareProxPair, and record the car in proxer->sortIndex. sProxerSortSpec holds
 * that comparator as an MWCC pointer-to-member-function value. */
void sortProxerRowIndices(void *table, s32 carIndex) {
    s32 cmp[3];
    s32 *source;
    s32 stride;
    s32 carCount;
    s32 rowBase;
    s32 destination;

    source = sProxerSortSpec;
    cmp[0] = *source++;
    cmp[1] = *source++;
    cmp[2] = *source++;
    stride = *(s32 *)((char *)table + 0xC);
    carCount = *(s32 *)table;
    rowBase = *(s32 *)((char *)table + 0x10);
    destination = rowBase + carIndex * stride;
    destination += carCount * 8;
    destination += 0x18;
    proxerSortIndexArray((s32)table, (s32 *)destination, (s32)cmp, carIndex, (s32 *)rowBase);
}
extern void *getDeitySlotThunk(int);
extern void recomputeProxPairDistSq(void*);
#pragma push
#pragma cplusplus on
extern "C" void *getDeitySlotThunk(int);
extern "C" void recomputeProxPairDistSq(void*);
extern "C" void refreshProxerTable(Proxer *proxer) {
    /* A car's deity slot (getDeitySlotThunk -> getDeitySlot) exposes its car object
     * through vtable slot 6; that object carries x/z at +0x60/+0x68 and vx/vz at
     * +0x118/+0x120. */
    struct DeitySlot {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void *getCarObject();
    };
    ProxRow *row;
    s32 carIndex;
    s32 carCount;
    s32 pairCount;
    s32 pairOffset;
    s32 pairIndex;

    /* Copy each car's position and velocity into its ProxRow, mark the row's
     * state byte, then recompute every ProxPair's dx/dz/dSpeed/dVelocity deltas
     * and squared distance from the refreshed rows. */
    carIndex = 0;
    while (carIndex < proxer->carCount) {
        s32 rowStride = proxer->rowStride;
        row = (ProxRow *)((char *)proxer->rows + carIndex * rowStride);
        void *carObject = ((DeitySlot *)getDeitySlotThunk(carIndex))->getCarObject();
        row->x = *(f32 *)((char *)carObject + 0x60);
        row->z = *(f32 *)((char *)carObject + 0x68);
        row->speed = *(f32 *)((char *)carObject + 0x118);
        row->velocity = *(f32 *)((char *)carObject + 0x120);
        row->state = 1;
        carIndex++;
    }
    carCount = proxer->carCount;
    pairCount = carCount * (carCount - 1) / 2;
    pairIndex = 0;
    pairOffset = 0;
    while (pairIndex < pairCount) {
        ProxPair *pairCheck;
        ProxRow *rowA;
        ProxRow *rowB;
        s32 rowStride;
        ProxRow *rows;
        ProxPair *pair;

        rowStride = proxer->rowStride;
        pair = (ProxPair *)((char *)proxer->pairs + pairOffset);
        rows = proxer->rows;
        rowA = (ProxRow *)((char *)rows + pair->indexA * rowStride);
        rowB = (ProxRow *)((char *)rows + pair->indexB * rowStride);
        pair->dSpeed = rowB->speed - rowA->speed;
        pair->dVelocity = rowB->velocity - rowA->velocity;
        pairCheck = (ProxPair *)((char *)proxer->pairs + pairOffset);
        pairCheck->dx = rowB->x - rowA->x;
        pairCheck->dz = rowB->z - rowA->z;
        recomputeProxPairDistSq((char *)proxer->pairs + pairOffset);
        pairOffset += 0x2C;
        pairIndex++;
    }
}
#pragma scheduling reset
#pragma cplusplus reset
#pragma pop
/* Return whether valueA and valueB share a sign (their product is non-negative). */
s32 valuesShareSign(f32 valueA, f32 valueB) {
    return valueA * valueB >= f_zero;
}

extern float PSVECDotProduct(const void *, const void *);
#pragma push
#pragma scheduling on
/* Separating-axis style test: scale each object's +0x18 vector by its factor,
 * add the +0x24 vector, and return TRUE when the delta of the two scaled
 * centers projects positively onto objB's +0x18 axis. */
s32 separatingAxisTest(const void *objA, const void *objB, f32 scaleA, f32 scaleB)
{
  struct { f32 x, y, z; } centerA, centerB, delta;
  centerA.x = (*((f32 *) (((char *) objA) + 0x18)) * scaleA) + *((f32 *) (((char *) objA) + 0x24));
  centerA.y = (*((f32 *) (((char *) objA) + 0x1C)) * scaleA) + *((f32 *) (((char *) objA) + 0x28));
  centerA.z = (*((f32 *) (((char *) objA) + 0x20)) * scaleA) + *((f32 *) (((char *) objA) + 0x2C));
  centerB.x = (*((f32 *) (((char *) objB) + 0x18)) * scaleB) + *((f32 *) (((char *) objB) + 0x24));
  centerB.y = (*((f32 *) (((char *) objB) + 0x1C)) * scaleB) + *((f32 *) (((char *) objB) + 0x28));
  centerB.z = (*((f32 *) (((char *) objB) + 0x20)) * scaleB) + *((f32 *) (((char *) objB) + 0x2C));
  delta.x = centerA.x - centerB.x;
  delta.y = centerA.y - centerB.y;
  delta.z = centerA.z - centerB.z;
  return PSVECDotProduct((const void *) &delta, (const void *) (((const char *) objB) + 0x18)) > f_zero;
}
#pragma pop
/* Return whether cars indexA and indexB are close enough for their collision shapes to touch:
 * look both up in the object table, get each one's model instance-group list (for the shape
 * scale), and run the separating-axis test in both directions. */
s32 carsCollisionTouch(s32 indexA, s32 indexB) {
    s32 objA;
    s32 objB;
    s32 modelA;
    s32 modelB;
    objA = getRegisteredObject(indexA);
    objB = getRegisteredObject(indexB);
    modelA = mrModelGetInstanceGroupList(*(s32 *)(objA + 0x59C));
    modelB = mrModelGetInstanceGroupList(*(s32 *)(objB + 0x59C));
    return separatingAxisTest((void *)(objA + 0x3C), (void *)(objB + 0x3C), *(f32 *)(modelA + 0x40), *(f32 *)(modelB + 0x3C)) &&
           separatingAxisTest((void *)(objB + 0x3C), (void *)(objA + 0x3C), *(f32 *)(modelB + 0x40), *(f32 *)(modelA + 0x3C));
}

extern void *getLeagueData(int);
/* Proximity prediction tuning, all f32 constants in .sdata2.  Two cars count as
 * touching when they are closer than sProxTouchScale (2) league radii, and a
 * predicted meeting is only kept while it happens before sProxMaxTime (8)
 * seconds; a pair whose closing speed is below sProxVelocityFloor (-8/9) is
 * treated as not closing in, and sProxLimitScale (5) league radii is the
 * distance at which a pair already counts as overlapping at t = 0.
 * sProxDefaultTime (123) is the "they will never meet" sentinel,
 * sProxHalfScale is 0.5 and sProxOne is 1.0. */
extern float sProxHalfScale, sProxOne, sProxTouchScale, sProxDefaultTime, sProxLimitScale, sProxVelocityFloor, sProxMaxTime;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/** Proximity prediction pass over the AI league's proxer table: for every unordered pair of cars,
 * refresh the pair's dSpeed/dVelocity/dx/dz from the two car rows, detect a near touch (within the
 * touch radius and with touching collision shapes), and predict the earliest time the pair would
 * meet, storing it in the pair's time field and flagging which car (hitA/hitB) would be hit.
 *
 * Only pairs in which both cars carry a common state bit (both racing, both under AI control, ...)
 * are predicted at all; every other pair is marked as neither hit.  The prediction assumes the
 * pair keeps its current velocity difference:
 *  - both cars moving the same way: when sign * dz > 0 the time is
 *    -((sign * dz - leagueRadius) / (sign * dVelocity)) and the hitA flag is used, otherwise the
 *    time is -((leagueRadius + sign * dz) / (sign * dVelocity)) and the hitB flag is used, with
 *    sign being the sign of car A's row velocity.  Either way the close-rate is compared against
 *    sProxVelocityFloor first, so a pair that is not actually closing in only gets an immediate
 *    hit (time = maxTime) when it is already within the limit distance;
 *  - moving toward each other (dVelocity and dz of opposite sign): the time is
 *    (|dz| - leagueRadius) / |dVelocity| and both cars are flagged;
 *  - otherwise nobody is hit.
 * A pair whose `near` flag is already set is hit immediately, and a meeting predicted beyond
 * maxTime falls back to maxTime when the pair is within the limit distance, else to "no hit".
 * The extra getLeagueData(-1) call and the __repair_* locals are there for the match: the
 * original reloads the league pointer and reuses those temporaries. */
void updateProxerPairPredictions(Proxer *proxer) {
    register float maxTime, velocityFloor, zero, limitScale, defaultTime, touchThreshold, halfScale, leagueRadius, hitLimit;
    register float distance, velocity, sign;
    float dz;
    float hitTime;
    float __repair_phase_t;
    float zCarA;                /* car A's row z */
    float zCarB;                /* car B's row z */
    register void *rowA, *rowB;
    register int pairOffset, pairIndex, pairCount;
    int nearFlag;
    int rowStride;
    void *pair;
    void *pair2;                /* the same record reloaded for the dx/dz stores */
    void *__repair_phase_pair;
    void *rowBase;
    leagueRadius = F(getLeagueData(-1), 4);
    getLeagueData(-1);
    pairCount = proxer->carCount * (proxer->carCount - 1) / 2;
    touchThreshold = leagueRadius * sProxTouchScale;
    maxTime = sProxMaxTime; velocityFloor = sProxVelocityFloor; zero = f_zero;
    limitScale = sProxLimitScale; halfScale = sProxHalfScale; defaultTime = sProxDefaultTime;
    pairIndex = 0;
    pairOffset = 0;
    for (; pairIndex < pairCount; pairOffset += 0x2c, pairIndex++) {
        rowStride = proxer->rowStride;
        pair = (char *)proxer->pairs + pairOffset;
        rowBase = (void *)proxer->rows;
        rowA = (char *)rowBase + ((ProxPair *)pair)->indexA * rowStride;
        rowB = (char *)rowBase + ((ProxPair *)pair)->indexB * rowStride;
        ((ProxPair *)pair)->dSpeed = ((ProxRow *)rowB)->speed - ((ProxRow *)rowA)->speed;
        ((ProxPair *)pair)->dVelocity = ((ProxRow *)rowB)->velocity - ((ProxRow *)rowA)->velocity;
        pair2 = (char *)proxer->pairs + pairOffset;
        ((ProxPair *)pair2)->dx = ((ProxRow *)rowB)->x - ((ProxRow *)rowA)->x;
        ((ProxPair *)pair2)->dz = ((ProxRow *)rowB)->z - ((ProxRow *)rowA)->z;
        zCarA = ((ProxRow *)rowA)->z;
        zCarB = ((ProxRow *)rowB)->z;
        dz = zCarB - zCarA;
        if ((float)__fabs(dz) > proxer->time * halfScale && !((((ProxRow *)rowA)->state | ((ProxRow *)rowB)->state) & 8)) {
            sign = dz > zero ? sProxOne : sNegativeOne;
            dz += proxer->time * -sign;
        }
        nearFlag = 0;
        ((ProxPair *)((char *)proxer->pairs + pairOffset))->dz = dz;
        if ((float)__fabs(dz) < touchThreshold && carsCollisionTouch(((ProxPair *)((char *)proxer->pairs + pairOffset))->indexA, ((ProxPair *)((char *)proxer->pairs + pairOffset))->indexB))
            nearFlag = 1;
        ((ProxPair *)((char *)proxer->pairs + pairOffset))->near = nearFlag;
        ((ProxPair *)((char *)proxer->pairs + pairOffset))->time = defaultTime;
        if (((ProxRow *)rowA)->state & ((ProxRow *)rowB)->state) {
            __repair_phase_pair = (char *)proxer->pairs + pairOffset;
            if (!B(__repair_phase_pair, 0)) {
                hitLimit = limitScale * leagueRadius;
                if (valuesShareSign(((ProxRow *)rowA)->velocity, ((ProxRow *)rowB)->velocity)) {
                    sign = ((ProxRow *)rowA)->velocity > zero ? sProxOne : sNegativeOne;
                    if (sign * ((ProxPair *)__repair_phase_pair)->dz > zero) {
                        ((ProxPair *)__repair_phase_pair)->hitB = 0;
                        if (sign * ((ProxPair *)__repair_phase_pair)->dVelocity < velocityFloor) {
                            hitTime = -((sign * ((ProxPair *)__repair_phase_pair)->dz - leagueRadius) / (sign * ((ProxPair *)__repair_phase_pair)->dVelocity));
                            if (hitTime < maxTime || sign * ((ProxPair *)__repair_phase_pair)->dz <= hitLimit) {
                                ((ProxPair *)__repair_phase_pair)->hitA = 1;
                                ((ProxPair *)__repair_phase_pair)->time = hitTime;
                            } else ((ProxPair *)__repair_phase_pair)->hitA = 0;
                        } else if (sign * ((ProxPair *)__repair_phase_pair)->dz <= hitLimit) {
                            ((ProxPair *)__repair_phase_pair)->time = maxTime;
                            ((ProxPair *)__repair_phase_pair)->hitA = 1;
                        } else ((ProxPair *)__repair_phase_pair)->hitA = 0;
                    } else {
                        ((ProxPair *)__repair_phase_pair)->hitA = 0;
                        velocity = ((ProxPair *)__repair_phase_pair)->dVelocity;
                        if (sign * -velocity < velocityFloor) {
                            distance = ((ProxPair *)__repair_phase_pair)->dz;
                            __repair_phase_t = -((leagueRadius + sign * distance) / (sign * velocity));
                            if (__repair_phase_t < maxTime || sign * -distance <= hitLimit) {
                                ((ProxPair *)__repair_phase_pair)->hitB = 1;
                                ((ProxPair *)__repair_phase_pair)->time = __repair_phase_t;
                            } else ((ProxPair *)__repair_phase_pair)->hitB = 0;
                        } else if (sign * -((ProxPair *)__repair_phase_pair)->dz <= hitLimit) {
                            ((ProxPair *)__repair_phase_pair)->time = maxTime;
                            ((ProxPair *)__repair_phase_pair)->hitB = 1;
                        } else ((ProxPair *)__repair_phase_pair)->hitB = 0;
                    }
                } else if (!valuesShareSign(((ProxPair *)__repair_phase_pair)->dVelocity, ((ProxPair *)__repair_phase_pair)->dz)) {
                    {
                        double av = __fabs(((ProxPair *)__repair_phase_pair)->dVelocity);
                        distance = (float)__fabs(((ProxPair *)__repair_phase_pair)->dz);
                        velocity = (float)av;
                        ((ProxPair *)__repair_phase_pair)->time = (distance - leagueRadius) / velocity;
                    }
                    ((ProxPair *)__repair_phase_pair)->hitB = 1;
                    ((ProxPair *)__repair_phase_pair)->hitA = 1;
                } else {
                    ((ProxPair *)__repair_phase_pair)->hitB = 0;
                    ((ProxPair *)__repair_phase_pair)->hitA = 0;
                }
            } else {
                ((ProxPair *)__repair_phase_pair)->hitB = 1;
                ((ProxPair *)__repair_phase_pair)->hitA = 1;
            }
        } else {
            ((ProxPair *)((char *)proxer->pairs + pairOffset))->hitB = 0;
            ((ProxPair *)((char *)proxer->pairs + pairOffset))->hitA = 0;
        }
        recomputeProxPairDistSq((char *)proxer->pairs + pairOffset);
    }
}
#pragma pop
extern float f_zero;
extern float timeEpsilon;
extern float __fabsf(float);
extern double __fabs(double);
/** Sort comparator for ProxPair records: pairs whose car (context+4) is about to be
 * hit come first, then the near flag, then time-to-collision (equal within
 * timeEpsilon = 0.01). */
int compareProxPair(void *context, void *left, void *right) {
    unsigned char leftState;
    unsigned char rightState;
    int contextId;
    float diff;

    /* Compare two entries for the given context id, by state flags and value. */
    if (left == 0 || right == 0)
        goto null_arg;

    contextId = *(int*)((char*)context + 4);
    if (contextId == *(int*)((char*)left + 0xC))
        leftState = *(unsigned char*)((char*)left + 8);
    else
        leftState = *(unsigned char*)((char*)left + 0x10);

    if (contextId == *(int*)((char*)right + 0xC))
        rightState = *(unsigned char*)((char*)right + 8);
    else
        rightState = *(unsigned char*)((char*)right + 0x10);

    if (leftState ^ rightState) {
        if (leftState != 0)
            return -1;
        return 1;
    }

    if (leftState != 0 && rightState != 0) {
        if (*(unsigned char*)left != 0 || *(unsigned char*)right != 0) {
            if (*(unsigned char*)left ^ *(unsigned char*)right) {
                if (*(unsigned char*)left == 0)
                    return -1;
                return 1;
            }
            return 0;
        }

        diff = *(float*)((char*)left + 4) - *(float*)((char*)right + 4);
        if ((float)__fabs(diff) < timeEpsilon)
            return 0;
        if (diff > f_zero)
            return 1;
        return -1;
    }

    return 0;

null_arg:
    return left == 0 ? 1 : -1;
}

s32 arrayVirtualDispatchThunk(void *, s32, s32);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling 603
#pragma cplusplus on
extern "C" void proxerSortIndexArray(s32 arg0, s32 *arg1, s32 arg2, s32 arg3, s32 *arg4) {
    struct CompareObject { s32 compare(s32, s32); };
    typedef s32 (CompareObject::*CompareMethod)(s32, s32);
    s32 *item;
    s32 flag;
    s32 start;
    s32 length;
    s32 end;
    s32 index;
    s32 temp;
    CompareMethod *method;
    ((Proxer *)arg0)->sortIndex = arg3;
    start = 0;
    length = ((Proxer *)arg0)->carCount;
    method = (CompareMethod *)arg2;
    do {
        index = start + 1;
        item = arg1 + index;
        end = length;
        flag = 1;
        while (index < length) {
            if ((((CompareObject *)arg0)->*(*method))(item[-1], item[0]) > 0) {
                temp = item[-1];
                end = index + 1;
                item[-1] = item[0];
                item[0] = temp;
                if (flag != 0) {
                    temp = index - 2;
                    start = temp & ~(temp >> 31);
                }
                flag = 0;
            }
            item++;
            index++;
        }
        length = end;
    } while (flag == 0);
}
#pragma scheduling on
#pragma cplusplus reset
#pragma pop
/* Recompute a proximity pair's squared horizontal distance: distSq = dx*dx + dz*dz. */
void recomputeProxPairDistSq(void *pairArg) {
    ProxPair *pair = (ProxPair *)pairArg;
    f32 dz;
    f32 dx;
    dz = pair->dz;
    dx = pair->dx;
    pair->distSq = dx * dx + dz * dz;
}

/* Copy a proximity pair's dx/dz into out, flipping the sign when the pair points away from carIndex (that car's row flag inverts the test). */ void readProxPairDelta(void *pair, s32 carIndex, void *out) {
    extern f32 sNegativeOne;
    s32 proxer;
    s32 rowStride;
    long pairIndexB;
    s32 indexDiff;
    s32 rows;
    s32 row;
    unsigned int isPairB;
    register unsigned char rowFlag;
    f32 dx;
    f32 dz;

    /* Write a proximity pair's dx/dz into `out`, flipping the sign when the pair
     * points away from `carIndex` (that car's row flag inverts the test). */
    proxer = defaultProxer;
    rowStride = *(s32 *)((char *)proxer + 0xC);
    pairIndexB = *(s32 *)((char *)pair + 0x14);
    indexDiff = pairIndexB - carIndex;
    rows = *(s32 *)((char *)proxer + 0x10);
    row = rows + carIndex * rowStride;
    rowFlag = *(unsigned char *)((char *)row + 0x14);
    isPairB = indexDiff == 0;
    if ((isPairB ^ rowFlag) != 0) {
        f32 flip;
        dx = *(f32 *)((char *)pair + 0x1C);
        flip = sNegativeOne;
        dx = dx * flip;
        dz = *(f32 *)((char *)pair + 0x20) * flip;
        *(f32 *)out = dx;
        *(f32 *)((char *)out + 4) = dz;
        return;
    }
    {
        f32 copyDz;
        f32 copyDx;
        copyDx = *(f32 *)((char *)pair + 0x1C);
        copyDz = *(f32 *)((char *)pair + 0x20);
        *(f32 *)out = copyDx;
        *(f32 *)((char *)out + 4) = copyDz;
    }
}

/* Write a proximity pair's speed/velocity deltas into out, flipping the sign when the
 * pair points away from carIndex (that car's row flag inverts the test). */
/* Write a proximity pair's dSpeed/dVelocity into out, flipping the sign when the pair points away from carIndex (that car's row flag inverts the test). Twin of readProxPairDelta. */ void readProxPairSpeedDelta(void *pair, s32 carIndex, void *out) {
    extern f32 sNegativeOne;
    s32 proxer;
    s32 rowStride;
    s32 rows;
    s32 indexDiff;
    s32 pairIndexB;
    s32 row;
    register s32 isPairB;
    unsigned char rowFlag;
    f32 dSpeed;
    f32 dVelocity;

    proxer = defaultProxer;
    rowStride = *(s32 *)((char *)proxer + 0xC);
    pairIndexB = *(s32 *)((char *)pair + 0x14);
    indexDiff = pairIndexB - carIndex;
    rows = *(s32 *)((char *)proxer + 0x10);
    row = rows + carIndex * rowStride;
    rowFlag = *(unsigned char *)((char *)row + 0x14);
    isPairB = indexDiff == 0;
    if ((isPairB ^ rowFlag) != 0) {
        f32 flip;
        dSpeed = *(f32 *)((char *)pair + 0x24);
        flip = sNegativeOne;
        dSpeed = dSpeed * flip;
        dVelocity = *(f32 *)((char *)pair + 0x28) * flip;
        *(f32 *)out = dSpeed;
        *(f32 *)((char *)out + 4) = dVelocity;
        return;
    }
    {
        f32 copyDVelocity;
        f32 copyDSpeed;
        copyDSpeed = *(f32 *)((char *)pair + 0x24);
        copyDVelocity = *(f32 *)((char *)pair + 0x28);
        *(f32 *)out = copyDSpeed;
        *(f32 *)((char *)out + 4) = copyDVelocity;
    }
}

/* Predict a car's future X from its proximity row: proxRow.x + meetingTime * proxRow.speed. */ float predictTruckFutureX(void *car)
{
    float meetingTime;
    float *meetingData;
    int rowOffset = (*(int *)((char *)car + 0x18)) * (*(int *)(defaultProxer + 0xC));
    int base;
    float *proxRow = (float *)(*(int *)(defaultProxer + 0x10) + rowOffset);
    meetingData = *(float **)car;
    return proxRow[0] + ((meetingTime = meetingData[1]) * proxRow[2]);
}

/** Allocate and initialize the global Proxer object for the given car count, storing it as
 * both the current and the default instance. */
void createProxer(s32 carCount) {
  Proxer *proxer = (Proxer *)operatorNew(0x18, &sProxerAllocTag);
  if (proxer != 0) proxer = buildProxerTable(proxer, carCount);
  currentProxer = (s32)proxer;
  defaultProxer = (s32)proxer;
}

/**
 * Tear down the global proximity table: destroy the current Proxer instance
 * (freeing it), then clear both the current and default instance pointers.
 */
void shutdownProxer(void) {
#define destroyProxer destroyProxerTable
#define gProxerCurrent currentProxer
#define gProxerDefault defaultProxer
    destroyProxer(gProxerCurrent, 1);
    gProxerCurrent = 0; gProxerDefault = 0;
#undef gProxerDefault
#undef gProxerCurrent
#undef destroyProxer
}

/* Rebuild the pairwise proximity links in the current Proxer object. */
void relinkCurrentProxer(void) {
#define gProxerCurrent currentProxer
    linkProxerRows((void *)gProxerCurrent);
#undef gProxerCurrent
}
