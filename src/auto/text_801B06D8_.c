#include <types.h>
extern void resetCarToDefaultAppearance(void *);
extern char lbl_80335A94[];
extern s32 gFrameCount;
typedef s32 M2C_UNK;
extern void *getArenaMaster(void);
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern void *getSceneCallbackSingleton(void);
extern void *operatorNew(s32, const char *);
extern void *initLineSampler(void *, s32, void *);
extern void *constructPathFollower(void);
extern char sDeityCenterLineName[], sDeityRacingLineName[];

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern u8 lbl_8055E674;
extern u8 lbl_8055E698;
extern s32 lbl_8055E69C;
extern s32 sPcarSlotCount;
extern s32 sRaceActiveFlag;
extern u8 sArenaEventEnabled;
extern u8 lbl_8055E692;
extern void *getDeitySlot(s32);
extern s32 fn_80128668(void);
void *destroyDeitySlot(void *, s32);
extern void *constructDeitySlot(void *);
extern void *getRaceStateBlock(void);
extern char sDeitySlotVtable[];
extern f32 lbl_80562604;
extern f32 s_unrankedSentinel;
extern void *memset(void *, int, unsigned long);
extern void *sDeitySlotCount; /* count (s32) of deity slot indices in the order table sDeitySlotOrderTable */
extern u8 sDeadlineArmed;
extern f32 sDeadline;
extern s32 sDeityScheduleBaseTime;
extern s32 s_resourceContainer;
extern s32 s_secondaryResourceContainer;
extern void *sDeitySlotCutoff;
extern void *sDeitySlotTable; /* base of the deity (AI truck) slot table; one 0x80-byte slot per index */
extern f32 sCurrentGameTime;
extern f32 sGreenFlagDeadline;
extern s32 sDeitySlotOrderTable[]; /* order table: up to 8 slot indices, sorted by compareDeitySlotRank (sortDeitySlotsByRank) */
extern s32 sDeityUpdateQueue[];
extern void *sMaxStepCount;
extern f32 sFloatNegativeOne;
extern void *sSubtaskManager;
extern u8 sDeityMode;
extern void Abend_Panic(const char *, s32, s32);
extern char lbl_80335BD8[];
extern void fn_801B196C(s32, s32);
extern void Deity_launchPathFollow();
extern void setRacePhase(s32);
extern s32 getRacePhase(void);
extern f32 lbl_805625B8;
extern f32 lbl_80562618;
extern void stampCarGameTime(void);
extern f32 sFrameSeconds;
extern f32 lbl_805625E0;
extern double lbl_805625E8;
M2C_UNK memmove(void *, void *, s32);
#pragma dont_inline wrappedDistanceTo

#pragma cplusplus on
struct Dummy_801B08FC_Child {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(s32);
};
struct Dummy_801B08FC {
    virtual void d0(); virtual void d1();
    virtual void d2(); virtual void d3();
    virtual void *get18();
    virtual void d5();
    virtual Dummy_801B08FC_Child *get20();
    virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10(); virtual void d11();
    virtual void call34();
};
struct Dummy_801B30E0 {
    virtual void d0(); virtual void d1(); virtual void d2();
    virtual void d3(); virtual void d4(); virtual void *d5();
    virtual void *d6(); virtual void *d7(); virtual void *d8();
};
struct Dummy_801B0DF0 {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void *d8(void *, void *);
};
/* Interface onto the active deity/AI truck controller (gPrimaryObject):
 * queryNode is the +0xC slot that evaluates one track node and fills a result. */
struct DeityNodeQuery {
    virtual void d0();
    virtual void queryNode(s32, s32, s32, void *, s32 *);
};
/* Interface onto the active deity/AI-truck controller (gPrimaryObject):
 * evaluate is the +0x10 vtable slot (d0/d1 fill +0x8/+0xC). */
struct DeityNodeEvaluator {
    virtual void d0();
    virtual void d1();
    virtual void evaluate(s32, s32, s32, void *, s32 *);
};
struct Dummy_801B3084 {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void func(s32, s32, s32, s32);
};
#define gPrimaryObject sSubtaskManager
#pragma cplusplus off
extern s32 pointInContainer(f32, f32);
extern s32 fn_802B04D4(f32 *, f32, f32, f32);
extern const f32 lbl_805625BC;
extern f32 s_rayStepDist, s_rayMaxDist;
extern f32 lbl_80562600;
extern char lbl_80335AD8[], lbl_80335B04[];
extern f32 s_floatEpsilon;
#pragma push
#pragma processor 750
/* Step a ray from origin along direction, returning 1 at the first collision or enabled-area hit and 0 if the whole distance is clear. */ s32 marchRayUntilHit(void *origin, void *direction, s32 unused) {
    /* Step a ray from origin along direction, returning 1 at the first collision
       or enabled-area hit and 0 if the whole distance is clear. */
    volatile f32 sp18, sp14, sp10, spC, sp8;
    register f32 maxDist;
    register f32 stepInc;
    register f32 firstStep;
    register f32 dist;
    dist = lbl_805625BC;
    stepInc = s_rayStepDist;
    firstStep = dist;
    maxDist = s_rayMaxDist;
    while (dist < maxDist) {
        f32 dx = *(f32 *)direction * dist;
        f32 dy = *(f32 *)((u8 *)direction + 4) * dist;
        f32 x = *(f32 *)origin + dx;
        f32 y = *(f32 *)((u8 *)origin + 4) + dy;
        register s32 checkFlag;
        sp14 = firstStep;
        sp8 = x;
        spC = y;
        sp10 = x;
        sp18 = y;
        if (fn_802B04D4((f32 *)&sp10, dy, x, dx)) return 1;
        checkFlag = s_resourceContainer;
        if (checkFlag && ((s32 (*)(s32, f32, f32))pointInContainer)(checkFlag, sp8, spC)) return 1;
        dist += stepInc;
    }
    return 0;
}

extern s32 raycastGroundDown(f32 *, f32 *, s32, s32, s32, f32);
extern void applyPathSampleNoRotation(void *, void *, f32);
extern f32 s_launchSpeedScale, s_groundProbeLift, s_groundSurfaceOffset, s_launchLiftHeight, s_launchFallSpeed;
#pragma scheduling 603
#pragma cplusplus on
/* Finalize a deity request: follow the node chain to the first node whose forward ray is clear, place the truck there, give it launch velocity along its direction, snap it to the ground when inside the resource container, then lift it and set its fall speed. */
extern "C" void Deity_launchRequest(void *requestObj, const void *request) {
    struct RequestTarget {
        void *node;
        f32 weight;
        s32 limit;
    };
    struct Vec3 {
        f32 x, y, z;
    };
    struct TruckObj {
        u8 pad0[0x18];
        struct Vec3 dir;
        struct Vec3 pos;
        struct Vec3 vel;
        s32 unk3C;
    };
    struct RequestTarget target;
    struct TruckObj *truck;
    f32 x, scale, finalPos;
    s32 container;

    target = *(const struct RequestTarget *)request;
    truck = (struct TruckObj *)requestObj;
    while (((s32 (*)(void *, void *))marchRayUntilHit)(target.node, (u8 *)target.node + 8)) {
        target.node = *(void **)((u8 *)target.node + 0x14);
    }
    applyPathSampleNoRotation(truck, &target, lbl_805625BC);
    x = truck->dir.x;
    scale = s_launchSpeedScale;
    truck->vel.x = x * scale;
    truck->vel.y = truck->dir.y * scale;
    truck->vel.z = truck->dir.z * scale;
    truck->unk3C = 0;
    struct Vec3 pos = truck->pos;
    f32 hitY;
    container = s_secondaryResourceContainer;
    if (container != 0 && ((s32 (*)(s32, f32, f32))pointInContainer)(container, pos.x, pos.z)) {
        pos.y += s_groundProbeLift;
        if (((s32 (*)(struct Vec3 *, f32 *, s32, s32, s32))raycastGroundDown)(&pos, &hitY, 0, 0, 0)) {
            truck->pos.y = s_groundSurfaceOffset + hitY;
        }
    }
    finalPos = truck->pos.y + s_launchLiftHeight;
    truck->vel.y = s_launchFallSpeed;
    truck->pos.y = finalPos;
}
#pragma cplusplus off
/* Forward distance from a base position to a target on a wrapped coordinate:
 * add the wrap span when the target lies behind the base, then subtract the base. */
/* Forward distance from basePos to targetPos on a coordinate that wraps at wrapSpan. */ u32 wrappedDistanceTo(u32 basePos, u32 targetPos, s32 wrapSpan) {
    u32 wrapped;
    wrapped = targetPos;
    if (wrapped < basePos) wrapped += wrapSpan;
    return wrapped - basePos;
}
#pragma dont_inline reset

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline on
extern "C" void fn_801B08FC(void *arg0, void *arg1)
{
  typedef struct 
  {
    s32 id;
    f32 key;
  } Ent;
  Dummy_801B08FC *self = (Dummy_801B08FC *) arg0;
  s32 cur;
  s32 t0;
  s32 t1;
  u8 *a;
  s32 v1;
  u8 *stop;
  u8 *n;
  u8 *b;
  
  a = *((u8 **) (((u8 *) self->get18()) + 4));
  self->get20()->d19((s32) arg1);
  self->get20();
  stampCarGameTime();
  b = *((u8 **) (((u8 *) self->get18()) + 4));
  cur = *((s32 *) (((u8 *) self) + 0x60));
  t0 = *((s32 *) ((*((u8 **) (((u8 *) self->get18()) + 0x2c))) + 0x18));
  t1 = *((s32 *) ((*((u8 **) (((u8 *) self->get18()) + 0x2c))) + 0x18));
  t0 = wrappedDistanceTo(*((s32 *) (b + 0x10)), *((s32 *) (a + 0x10)), t0);
  v1 = wrappedDistanceTo(*((s32 *) (a + 0x10)), *((s32 *) (b + 0x10)), t1);
  if ((((u32) (v1 << __cntlzw(v1 ^ t0))) >> 31) != 0)
  {
    n = *((u8 **) (b + 0x14));
    stop = *((u8 **) (a + 0x14));
    for (; n != stop; n = *((u8 **) (n + 0x14)))
    {
      if ((*((s32 *) (n + 0x10))) == 0)
      {
        s32 c = (*((s32 *) (((u8 *) self) + 0x14))) - 1;
        *((s32 *) (((u8 *) self) + 0x14)) = (c > 0) ? (c) : (0);
        break;
      }
    }

  }
  else
  {
    n = *((u8 **) (a + 0x14));
    for (; n != (stop = *((u8 **) (b + 0x14))); n = *((u8 **) (n + 0x14)))
    {
      if ((*((s32 *) (n + 0x10))) == 0)
      {
        Ent *tbl = (Ent *) sDeityUpdateQueue;
        s32 cnt = sDeityUpdateQueue[0x10];
        f32 key = ((float) sCurrentGameTime) - ((sFrameSeconds * ((f32) (cur + 1))) / 16.0f);
        if ((u32) cnt < 8)
        {
          Ent tmp;
          tmp.id = cur;
          tmp.key = key;
          for (cur = 0; cur < cnt; cur++)
          {
            if (tbl[cur].key > key)
            {
              break;
            }
          }

          {
            Ent *p = (0, &((Ent *) sDeityUpdateQueue)[cur]);
            memmove(p + 1, p, (cnt - cur) * 8);
            p->id = tmp.id;
            p->key = tmp.key;
          }
          sDeityUpdateQueue[0x10]++;
        }
        break;
      }
    }

  }
  if (((*((s32 *) (((u8 *) getRaceStateBlock()) + 4))) & 0x4000) == 0)
  {
    resetCarToDefaultAppearance(self->get20());
    self->d11();
  }
  *((s32 *) (((u8 *) self) + 0x64)) = 0;
  *((s32 *) (((u8 *) self) + 4)) &= ~4;
}
#pragma pop

/* Reset a deity request object: clear its flag at +0x2C and restore its +0x30 field to the -1.0 default. */ void resetDeityRequestState(void *obj) {
    /* Reset this object's +0x2C flag to 0 and its +0x30 value to the -1.0 default. */
    register f32 defaultValue = sFloatNegativeOne;
    *(u8 *)((u8 *)obj + 0x2C) = 0;
    *(f32 *)((u8 *)obj + 0x30) = defaultValue;
}

/* Return the deity request slot's entity metadata pointer at +0x5C. */ s32 getDeityRequestEntity(void *slot) {
    /* Return the 32-bit field at offset 0x5C of the given deity/AI-truck request object. */
    return *(s32 *)((u8 *)slot + 0x5C);
}

/* Return a deity slot's +0x58 center-line sampler object (the one initDeitySlot builds with initLineSampler). */ s32 getDeitySlotCenterLine(void *slot) {
    /* Return the 32-bit field at offset 0x58 of the given deity/AI-truck request object. */
    return *(s32 *)((u8 *)slot + 0x58);
}

extern f32 lbl_805625F4;
extern char lbl_80335A58[];
extern void Abend_Log(const char *, ...);
#pragma push
#pragma processor 750
/* Copy a PCAR payload's node/weight/limit into a request, rewinding the node along the track chain when the deity would teleport too close to the start/finish line. */ void resolvePcarRequestNode(void *request, void *pcarPayload) {
    /* Fill result from a PCAR payload (node, weight, limit). If the payload's current
       node lies within 100 units past the tracked course progress (too close to the
       start/finish line), log a warning and rewind the result node to the last course
       node behind progress-100, searching at most 3000 nodes. */
    f32 rewindMargin = 100.0f;
    void *currentNode;
    void *courseNode;
    void *foundNode;
    s32 iterations;
    f32 trackPos;
    f32 cutoff;
    currentNode = *(void **)((u8 *)pcarPayload + 4);
    *(void **)request = currentNode;
    *(f32 *)((u8 *)request + 4) = *(f32 *)((u8 *)pcarPayload + 8);
    *(s32 *)((u8 *)request + 8) = *(s32 *)((u8 *)pcarPayload + 0xC);
    trackPos = *(f32 *)((u8 *)*(void **)((u8 *)pcarPayload + 0x2C) + 8);
    cutoff = trackPos - rewindMargin;
    if (*(f32 *)((u8 *)currentNode + 0x1C) > cutoff) {
        Abend_Log(lbl_80335A58);
        courseNode = *(void **)((u8 *)*(void **)((u8 *)pcarPayload + 0x2C) + 0x1C);
        foundNode = 0;
        iterations = 0;
        while (*(f32 *)((u8 *)courseNode + 0x1C) < cutoff) {
            foundNode = courseNode;
            if (iterations++ > 0xBB8) {
                foundNode = 0;
                break;
            }
            courseNode = *(void **)((u8 *)courseNode + 0x14);
        }
        if (foundNode != 0) *(void **)request = foundNode;
    }
}

extern void Deity_setupPcarSlot(s32);
extern void Deity_startPathFollow(s32);
extern s32 forwardSlotRequest(s32, void *, s32);
extern void resolvePcarRequestNode(void *, void *);
extern void fn_801B08FC(void *, void *);
#pragma cplusplus on
/* Build and dispatch a request for the deity (AI-truck) slot at slotIndex: for PCAR-tagged metadata run slot setup and take node/weight/limit from the payload, otherwise from inline slot fields; optionally reject via the arena master's validator, then process the request and finalize it. */ extern "C" void Deity_submitSlotRequest(s32 slotIndex) {
    struct SlotObject {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void *getPayload(); virtual void *getMetadata();
    };
    struct RequestValidator {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual s32 validate(void *request, s32 slotIndex, s32 tableParam, s32 flags);
    };
    struct RequestScratch {
        u32 raw[3]; s32 value; f32 weight; s32 limit;
        u8 request[0x20]; u8 pad[0x20]; s16 marker;
    } scratch;
    void *slotTable = sDeitySlotTable;
    SlotObject *slot = (SlotObject *)((u8 *)slotTable + (slotIndex << 7));
    void *metadata;
    bool isPcarResource;

    scratch.marker = -1;
    metadata = slot->getMetadata();
    isPcarResource = *(u32 *)((u8 *)metadata + 0x10) == 0x50434152;
    if (isPcarResource) {
        Deity_setupPcarSlot(slotIndex);
        Deity_startPathFollow(slotIndex);
    }
    if (forwardSlotRequest(slotIndex, scratch.request, 0) != 0) goto done;
    if (sSubtaskManager != 0 &&
        ((RequestValidator *)sSubtaskManager)->validate(scratch.request, slotIndex,
            *(s32 *)((u8 *)*(void * volatile *)&sDeitySlotTable + 0x7C), 0) != 0) goto done;
    scratch.value = 0;
    scratch.limit = 0x2710;
    scratch.weight = lbl_805625BC;
    if (isPcarResource) {
        resolvePcarRequestNode(scratch.raw, slot->getPayload());
        scratch.value = scratch.raw[0];
        scratch.weight = *(f32 *)&scratch.raw[1];
        scratch.limit = scratch.raw[2];
    } else {
        scratch.value = *(s32 *)((u8 *)slot + 0x4C);
        scratch.weight = *(f32 *)((u8 *)slot + 0x50);
        scratch.limit = *(s32 *)((u8 *)slot + 0x54);
    }
    Deity_launchRequest(scratch.request, &scratch.value);
done:
    fn_801B08FC(slot, scratch.request);
}
#pragma cplusplus off
/* Getter for the s32 field at offset 0x3C of the given object (the deity slot's racing-line handle in this unit). */
s32 getFieldAt3C(void *obj) {
    return *(s32 *)((u8 *)obj + 0x3C);
}

/* Address helper: return the address of the 4-byte field at +0x4 of ptr. */
s32 ptrPlus4(s32 ptr) { return ptr + 4; }

#pragma cplusplus on
extern "C" s32 isDeitySlotPcarRecord(s32 slotIndex) {
    /* Returns nonzero if the deity/AI-truck slot's resource is a PCAR record (magic 0x50434152 at +0x10). */
    struct Dummy {
        virtual void *d0(void *);
        virtual void *d1(void *);
        virtual void *d2(void *);
        virtual void *d3(void *);
        virtual void *d4(void *);
        virtual void *d5(void *);
        virtual void *d6(void *);
    };
    Dummy *slot = (Dummy *)((u8 *)sDeitySlotTable + (slotIndex << 7));
    void *resource = slot->d6(sDeitySlotTable);
    return *(u32 *)((u8 *)resource + 0x10) == 0x50434152;
}
#pragma cplusplus reset
extern s32 getDeitySlotForRank(s32);
extern s32 isDeitySlotPcarRecord(s32);
#pragma cplusplus on
/* Reserve a deity slot's rank: fail if a player car blocks from this rank up, otherwise lower the request rank past the first player-car slot and succeed. */ extern "C" s32 reserveDeityRank(s32 slotIndex, s32 *minRank) {
    struct DeitySlot {
        virtual void d0();
        virtual void d1();
        virtual void *getRankNode();
    };
    s32 rank;
    s32 forwardRank;
    s32 backRank;
    s32 floorRank;
    s32 requestedRank;
    /* Guard for one deity (AI truck) slot in the ranked order table: from this
     * slot's own rank up to the last entry, fail (0) if any slot holds a 'PCAR'
     * (player car) object. Otherwise walk down from the rank below to *minRank
     * and, at the first player-car slot, push *minRank just past it; succeed
     * with 1. getDeitySlotForRank(rank - 1) reads the order table (sDeitySlotOrderTable) and its
     * result stays in r3 as isDeitySlotPcarRecord's slot index -- the cast-call keeps that
     * (a normal call would let the compiler inline the test). */
    void *slotTable = sDeitySlotTable;
    DeitySlot *slot = (DeitySlot *)((u8 *)slotTable + (slotIndex << 7));
    void *rankNode;

    rankNode = slot->getRankNode();
    rank = *(s32 *)((u8 *)rankNode + 4);
    forwardRank = rank;
    while (forwardRank <= (s32)sDeitySlotCount) {
        getDeitySlotForRank(forwardRank - 1);
        if (((s32 (*)(void))isDeitySlotPcarRecord)() != 0) return 0;
        forwardRank++;
    }
    requestedRank = *minRank;
    backRank = rank - 1;
    floorRank = 1;
    if (requestedRank > 1)
        floorRank = requestedRank;
    while (backRank >= floorRank) {
        getDeitySlotForRank(backRank - 1);
        if (((s32 (*)(void))isDeitySlotPcarRecord)() != 0) {
            *minRank = backRank + 1;
            break;
        }
        backRank--;
    }
    return 1;
}
#pragma cplusplus reset
/* Return the request value (+0x4C) of the deity (AI-truck) slot owned by the player's vehicle, found via getVehicleSlotIndex() in the 0x80-byte slot table. */ s32 getPlayerDeityRequestValue(void) {
    /* Return the +0x4C value field of the deity/AI-truck slot selected by
     * getVehicleSlotIndex() out of the 0x80-byte-slot table sDeitySlotTable. */
    return *(s32 *)((u8 *)sDeitySlotTable + (getVehicleSlotIndex() << 7) + 0x4C);
}

#pragma dont_inline on
/* Return 1 when the two fixed-point values differ by less than 0x20000, else 0. */
/* Return 1 when two fixed-point values differ by less than 0x20000, else 0. */ u32 isFixedWithinEpsilon(u32 x, u32 y) {
    u32 absDiff = y - x;
    if (x > y) absDiff = x - y;
    return (0x20000U << __cntlzw(absDiff ^ 0x20000)) >> 31;
}
#pragma dont_inline reset

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Build and submit a request for the deity (AI-truck) item at itemIndex: gather its state, reject a conflicting raycast hit, otherwise dispatch the request. */ /* Build and submit a request for the deity (AI-truck) item at itemIndex with the given value: gather its state (from the resource or the slot), reject it if a raycast finds a conflicting node, otherwise fill in and dispatch the request. */ extern "C" void Deity_submitItemRequest(s32 itemIndex, s32 value) {
    struct Item {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual void *getState();
        virtual void *getMetadata();
    };
    struct State {
        void *head;
        f32 weight;
        s32 limit;
    };
    struct Request {
        u8 data[0x40];
        s16 marker;
    };

    State state;
    u32 scratch[3];
    Request request;
    Item *item = (Item *)((u8 *)sDeitySlotTable + (itemIndex << 7));
    void *result = item->getMetadata();
    bool isResource = *(u32 *)((u8 *)result + 0x10) == 0x50434152;

    state.head = 0;
    state.weight = lbl_805625BC;
    state.limit = 0x2710;
    if (isResource != 0) {
        Deity_setupPcarSlot(itemIndex);
        Deity_startPathFollow(itemIndex);
        resolvePcarRequestNode(scratch, item->getState());
        state.head = (void *)scratch[0];
        state.weight = *(f32 *)&scratch[1];
        state.limit = scratch[2];
    } else {
        state.head = *(void **)((u8 *)item + 0x4C);
        state.weight = *(f32 *)((u8 *)item + 0x50);
        state.limit = *(s32 *)((u8 *)item + 0x54);
    }
    bool failed = false;
    if (isResource == 0) {
        if (reserveDeityRank(itemIndex, &value) != 0) {
            s32 found = 0;
            void *thresholdObject = (void *)((s32 (*)(s32))getPlayerDeityRequestValue)(0);
            s32 threshold = *(s32 *)((u8 *)thresholdObject + 0x10);
            void *node = state.head;
            for (; ((s32 (*)(void *, void *))marchRayUntilHit)(node, (u8 *)node + 8) != 0; node = *(void **)((u8 *)node + 0x14)) {
                if (isFixedWithinEpsilon(*(u32 *)((u8 *)node + 0x10), (u32)threshold) != 0) {
                    found = 1;
                    break;
                }
            }
            state.head = node;
            if (found != 0) {
                Abend_Log(lbl_80335A94, itemIndex, gFrameCount);
                failed = 1;
            }
        } else {
            failed = 1;
        }
    }
    if (failed != 0) {
        resetCarToDefaultAppearance(result);
        return;
    }
    request.marker = -1;
    Deity_launchRequest(&request, &state);
    fn_801B08FC(item, &request);
}
#pragma cplusplus reset
#pragma pop

extern f32 sFloatNegativeOne;
extern void *sSubtaskManager;
extern u8 sDeityMode;
#pragma cplusplus on
#pragma dont_inline on
/* Query the subtask manager's slot-acceptance method (virtual +0x14) with the
 * deity slot's entry value at +0x7C: nonzero when the slot may be used. With no
 * manager, the mode flag sDeityMode allows the slot instead. */
extern "C" s32 isDeitySlotAllowed(s32 slotIndex) {
    struct SlotQuery {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual s32 acceptsSlot(s32 slotIndex, s32 entry); /* machine vtable slot 0x14 */
    };
    s32 result;
    s32 matched;
    s32 modeFallback;

    result = 1;
    matched = 0;
    if (sSubtaskManager != 0) {
        SlotQuery *query = (SlotQuery *)sSubtaskManager;
        if (query->acceptsSlot(slotIndex, *(s32 *)((u8 *)sDeitySlotTable + (slotIndex << 7) + 0x7C)) != 0)
            matched = 1;
    }
    if (matched == 0) {
        modeFallback = 0;
        if (sSubtaskManager == 0 && sDeityMode != 0)
            modeFallback = 1;
        if (modeFallback == 0)
            result = 0;
    }
    return result;
}
#pragma dont_inline reset
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
__declspec(section ".data") extern float s_floatEpsilon;
/* qsort comparator ranking deity/AI-truck slots: slots whose +0x68 matches the
   active cutoff sort by their +0x70 score (within a 52.0 tolerance) and come
   first; the remaining slots sort by resource sort key, then scheduled time. */
extern "C" s32 compareDeitySlotRank(const void *aSlotIndex, const void *bSlotIndex) {
    extern int __cntlzw(unsigned int);
    struct DeitySlot {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void *getRankData();
    };
    u32 slotIndexA = *(const u32 *)aSlotIndex;
    u32 cutoff = *(u32 *)&sDeitySlotCutoff;
    u32 slotOffsetA = slotIndexA << 7;
    void *base = *(void **)&sDeitySlotTable;
    u32 slotIndexB = *(const u32 *)bSlotIndex;
    u32 slotOffsetB = slotIndexB << 7;
    DeitySlot *slotA = (DeitySlot *)((u8 *)base + slotOffsetA);
    DeitySlot *slotB = (DeitySlot *)((u8 *)base + slotOffsetB);
    u32 pastCutoffA;
    u32 pastCutoffB;
    s32 scheduledTimeA;
    s32 scheduledTimeB;
    s32 sortKeyA;
    s32 sortKeyB;
    cutoff += 1;
    pastCutoffA = (u32)__cntlzw(*(u32 *)((u8 *)slotA + 0x68) - cutoff) >> 5;
    pastCutoffB = (u32)__cntlzw(*(u32 *)((u8 *)slotB + 0x68) - cutoff) >> 5;
    sortKeyA = *(s32 *)((u8 *)slotA->getRankData() + 0x10);
    sortKeyB = *(s32 *)((u8 *)slotB->getRankData() + 0x10);
    scheduledTimeA = *(s32 *)((u8 *)slotA + 0x74);
    scheduledTimeB = *(s32 *)((u8 *)slotB + 0x74);
    if (pastCutoffA == 0) goto fallback;
    if (pastCutoffB == 0) goto fallback;
    {
        f32 scoreA = *(f32 *)((u8 *)slotA + 0x70);
        f32 scoreB = *(f32 *)((u8 *)slotB + 0x70);
        f32 scoreDelta = (f32)(double)__fabsf(scoreA - scoreB);
        if (scoreDelta <= s_floatEpsilon) return 0;
        if (scoreB < scoreA) return 1;
        return -1;
    }
fallback:
    if (pastCutoffA == 0 && pastCutoffB == 0) goto compare_keys;
    return pastCutoffA ? -1 : 1;
compare_keys:
    return sortKeyA == sortKeyB ? scheduledTimeB - scheduledTimeA : sortKeyB - sortKeyA;
}
#pragma pop
#pragma scheduling on
#pragma cplusplus off
/* Address helper: returns a pointer to the field at offset +4 of `obj`. */
/* Return the address of the sub-object embedded at +4 of the given object. */ s32 getSubObjectAt4(s32 obj) { return obj + 4; }

extern s32 compareDeitySlotRank(const void *, const void *);
extern void qsort(void *, unsigned long, unsigned long, s32 (*)(const void *, const void *));
#pragma dont_inline on
/* Sort the deity slot order table by rank, then write each slot's new 1-based position into its table entry (+0x8). */
void sortDeitySlotsByRank(void) {
    s32 *p;
    s32 i;
    qsort(sDeitySlotOrderTable, (unsigned long)sDeitySlotCount, 4, compareDeitySlotRank);
    p = sDeitySlotOrderTable;
    for (i = 0; i < (s32)sDeitySlotCount; i++) {
        s32 value = *p;
        *(s32 *)((u8 *)sDeitySlotTable + (value << 7) + 8) = i + 1;
        p++;
    }
}
#pragma dont_inline reset

extern s32 isReplayMode(void);
extern s32 getCameraSubject(void);
extern void cameraSetWantedSubject(s32, s32);
extern s32 takePendingTrackDelta(s32);
#pragma cplusplus on
#pragma scheduling 603
/* Sets camera cameraIndex's wanted subject to the deity slot `offset` positions away
 * in rank order; in replay mode the current subject index is cycled directly,
 * otherwise it is mapped through the slot's rank node first. */
extern "C" void applyTrackSelectionDelta(s32 trackIndex, s32 offset) {
    struct Dummy {
        virtual void d0();
        virtual void d1();
        virtual void *d2();
    };
    s32 currentSubject = getCameraSubject();
    if (isReplayMode() != 0) {
        s32 cycledSubject = ((s32)sDeitySlotCount + offset + currentSubject) % (s32)sDeitySlotCount;
        cameraSetWantedSubject(cycledSubject, trackIndex);
    } else {
        s32 slotRank = 0;
        if (currentSubject >= 0 && currentSubject < (s32)sDeitySlotCount) {
            Dummy *entry = (Dummy *)((u8 *)sDeitySlotTable + (currentSubject << 7));
            void *result = entry->d2();
            slotRank = *(s32 *)((u8 *)result + 4) - 1;
        }
        slotRank = ((s32)sDeitySlotCount + offset + slotRank) % (s32)sDeitySlotCount;
        cameraSetWantedSubject(sDeitySlotOrderTable[slotRank], trackIndex);
    }
}

#pragma scheduling on
#pragma cplusplus off
#pragma dont_inline on
/* Applies any pending track-selection delta for each of the four player slots. */
void applyTrackSelectionDeltas(void) {
    s32 playerSlot = 0;
    do {
        s32 pending = takePendingTrackDelta(playerSlot);
        if (pending != 0) {
            applyTrackSelectionDelta(playerSlot, pending);
        }
        playerSlot++;
    } while (playerSlot < 4);
}
#pragma dont_inline reset
// Sets the bits in mask in a flags word when enable is true, else clears them.
/* Set the bits in mask within a flags word when enable is true, otherwise clear them. */ void setFlagBits(s32 *flags, s32 mask, s32 enable) {
    if (enable) {
        *flags |= mask;
        return;
    }
    *flags &= ~mask;
}

extern const f32 sWrongWayBackAmount;
extern double lbl_805625E8;
extern f32 sWrongWayFrameLimit;
extern s32 vecPointsBackwardsAlongPath(s32,s32,f32);
extern void setFlagBits(s32*,s32,s32);
extern s32 takePendingTrackDelta(s32);
extern void applyTrackSelectionDelta(s32, s32);
#pragma scheduling on
#pragma dont_inline on
/* Set the vehicle's "wrong way" flag after roughly 30 consecutive frames of being driven
 * backwards along the path; any other frame resets the counter and clears the flag. */
void updateWrongWayFlag(void *vehicle) {
    struct VehiclePathState {
        u8 unk0[0x58];
        s32 pathFollower;     /* index of the followed path node */
        s32 pathVecBase;      /* base pointer of the path vector data */
        u8 unk60[4];
        s32 wrongWayFrames;   /* consecutive backwards-driving frame count */
    } *veh = (struct VehiclePathState *)vehicle;
    s32 vecBase = veh->pathVecBase;
    s32 follower = *(s32 *)((u8 *)vehicle + 0x58);
    s32 wrongWay;

    if (vecPointsBackwardsAlongPath(follower, vecBase + 0x118, sWrongWayBackAmount)) {
        veh->wrongWayFrames += 1;
    } else {
        veh->wrongWayFrames = 0;
    }
    wrongWay = (f32)veh->wrongWayFrames > sWrongWayFrameLimit;
    /* Flag bit 4 of the word at vehicle+0x04 marks "driving the wrong way". */
    setFlagBits((s32 *)((u8 *)veh + 4), 4, wrongWay);
}
#pragma scheduling invalid_target
/* Reset a progress entry (mark it active, restart its timer at the current game time) and, when deity mode is on, notify the event/award gate with its id. */ void resetProgressEntry(void *state, s32 eventId) {
    struct Progress {
        u8 unk0[0x2C];
        u8 active;
        u8 pad0[3];
        f32 timer;
        u8 pad1[0x60 - 0x34];
        s32 id;
    } *p = (struct Progress *)state;

    /* Reset a progress entry (mark it active, restart its timer at the default value),
       and, when event dispatch is enabled, notify the event system with its id. */
    p->active = 1;
    p->timer = sCurrentGameTime;
    if (sDeityMode) checkAwardGate(p->id, eventId, 2);
}

extern void noopStartupHookThird(s32, f32);
extern void setObjectGameState(s32, s32);
extern void queuePlayerAward(s32, s32);
extern void refreshParticipantFlag(s32);
#pragma cplusplus off
#pragma cplusplus on
#pragma push
#pragma processor 750
extern "C" void updateDeitySlotProgress(s32 arg0, f32 farg0) {
    struct Progress {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void update();
    };
    struct Manager {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(); virtual void v34();
        virtual void complete(s32, s32);
    };
    u8 *state = (u8 *)arg0;
    register s32 copied;
    s32 one;
    s32 resource;
    s32 count;

    if (*(state + 0x78) == 0 && *(state + 0x79) == 0) {
        count = *(s32 *)(state + 0x14);
        if (count == *(s32 *)(state + 0x68)) {
            if (count > 0) {
                register f32 threshold;
                f32 oldTime = *(f32 *)(state + 0x70);
                f32 current = *(f32 *)(state + 0x1C);
                threshold = lbl_80562600;
                f32 delta = farg0 - oldTime;

                *(f32 *)(state + 0x20) = delta;
                if (current > threshold) {
                    *(f32 *)(state + 0x1C) = current < delta ? current : delta;
                } else {
                    *(f32 *)(state + 0x1C) = delta;
                }
                *(f32 *)(state + 0x70) = farg0;

                ((Progress *)*(void **)(state + 0x5C))->update();
                noopStartupHookThird(*(s32 *)(state + 0x60), delta);
            }
            count = *(s32 *)(state + 0x14) + 1;
            *(s32 *)(state + 0x14) = count;
            if (count > *(s32 *)&sMaxStepCount) {
                *(s32 *)&sMaxStepCount = count;
                if (count == (s32)sDeitySlotCutoff + 1)
                    lbl_8055E698 = 1;
            }
            copied = *(s32 *)(state + 0x14);
            *(s32 *)(state + 0x68) = copied;
            if (copied == (s32)sDeitySlotCutoff + 1) {
                Abend_Log(lbl_80335AD8, *(s32 *)(state + 0x60), farg0);
                one = 1;
                resource = *(s32 *)(state + 0x5C);
                *(state + 0x79) = one;
                *(s32 *)(state + 0x28) = 3;
                setObjectGameState(resource, 3);

                ((Manager *)getArenaMaster())->complete(
                    *(s32 *)(state + 0x5C), *(s32 *)(state + 8));

                queuePlayerAward(*(s32 *)(state + 0x60), *(s32 *)(state + 8));
                refreshParticipantFlag(*(s32 *)(state + 0x60));

                if (*(s32 *)((u8 *)*(void **)(state + 0x5C) + 0x10) == 0x50434152) {
                    lbl_8055E69C += 1;
                    if (lbl_8055E69C == sPcarSlotCount) {
                        s32 offset, i;
                        Abend_Log(lbl_80335B04);
                        for (i = 0, offset = 0; i < (s32)sDeitySlotCount; i++, offset += 0x80) {
                            u8 *base = (u8 *)sDeitySlotTable;
                            *(base + offset + 0x78) = one;
                        }
                    }
                }
            }
        } else {
            *(s32 *)(state + 0x14) = count + 1;
        }
    }
}
#pragma scheduling on
#pragma pop
#pragma cplusplus off

#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" void initDeitySlot(void *slot, s32 index, s32 metadata) {
    /* Initialize one 0x80-byte deity (AI truck) slot of sDeitySlotTable: record
     * the slot index (+0x60/+0x6C) and the entity's metadata (+0x5C), store the
     * slot number (index+1) at +8, then build the slot's two request objects with
     * the resource manager singleton (getSceneCallbackSingleton): a 0x68-byte center-line
     * object ("Deity:center_line") initialized by initLineSampler with the manager's
     * helper id for this index, and a 0x34-byte racing-line object
     * ("Deity:racing_line") built by constructPathFollower and linked to the center-line
     * object at +0x30.  The manager's picked object for this index goes into the
     * racing-line object (+0x3C).  Metadata tagged "PCAR" at +0x10 increments
     * sPcarSlotCount. */
    struct Manager {
        virtual void v0();
        virtual void v1();
        virtual void *getHelperId(s32 index); /* +0x10: the manager's helper id */
        virtual void *pickObject(s32 index);  /* +0x14: object picked for index */
    };
    struct RequestObject {
        virtual void v0();
        virtual void setRequest(void *id);    /* +0xC: store the id */
    };
    void *centerLine;
    void *manager;
    void *racingLine;
    void *lineId;
    s32 slotNumber = index + 1;
    *(s32*)((u8*)slot + 0x60) = index;
    *(s32*)((u8*)slot + 0x5C) = metadata;
    *(s32*)((u8*)slot + 0x6C) = index;
    *(s32*)((u8*)slot + 8) = slotNumber;
    manager = getSceneCallbackSingleton();
    centerLine = operatorNew(0x68, sDeityCenterLineName);
    if (centerLine != 0) {
        lineId = ((Manager *)manager)->getHelperId(index);
        centerLine = initLineSampler(centerLine, 1, lineId);
    }
    *(void**)((u8*)slot + 0x58) = centerLine;
    racingLine = operatorNew(0x34, sDeityRacingLineName);
    if (racingLine != 0) racingLine = constructPathFollower();
    *(void**)((u8*)slot + 0x3C) = racingLine;
    *(void**)((u8*)racingLine + 0x30) = *(void**)((u8*)slot + 0x58);
    lineId = ((Manager *)manager)->pickObject(index);
    ((RequestObject *)*(void**)((u8*)slot + 0x3C))->setRequest(lineId);
    if (*(u32*)((u8*)metadata + 0x10) == 0x50434152U) {
        sPcarSlotCount += 1;
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset
extern void updatePathFollower(s32, f32 *, f32 *, s32, s32, void *, f32, f32, f32, f32, f32);
extern void initPathFollower(s32, f32 *, f32 *, s32);
/* Build position/offset arrays from the source transform at slot+0x5C (scaled
 * local axis offsets plus the base world position) and start path following on
 * the slot's handlers at +0x58 (updatePathFollower) and +0x3C (initPathFollower). */
void Deity_launchPathFollow(void *slot, s32 stampNodes, s32 startNode) {
    f32 positionData[5];
    f32 offsetData[2];
    f32 baseZ;
    f32 scale;
    f32 axisZ;
    f32 z;
    f32 baseX;
    void *source;
    f32 axisY;
    f32 baseY;
    f32 y;
    f32 axisX;
    f32 x;

    source = *(void **)((u8 *)slot + 0x5C);
    scale = *(f32 *)((u8 *)source + 0x5BC);
    x = *(f32 *)((u8 *)source + 0x54) * scale;
    z = *(f32 *)((u8 *)source + 0x5C) * scale;
    baseX = *(f32 *)((u8 *)source + 0x94);
    baseZ = *(f32 *)((u8 *)source + 0x9C);
    axisY = *(f32 *)((u8 *)source + 0x58);
    x = baseX + x;
    baseY = *(f32 *)((u8 *)source + 0x98);
    z = baseZ + z;
    y = axisY * scale;
    positionData[0] = x;
    positionData[1] = z;
    y = baseY + y;
    source = *(void **)((u8 *)slot + 0x5C);
    positionData[2] = x;
    axisX = *(f32 *)((u8 *)source + 0x54);
    positionData[3] = y;
    offsetData[0] = axisX;
    axisZ = *(f32 *)((u8 *)source + 0x5C);
    positionData[4] = z;
    offsetData[1] = axisZ;
    updatePathFollower(*(s32 *)((u8 *)slot + 0x58), positionData, offsetData, stampNodes, startNode, source, z, y, axisY, x, scale);
    initPathFollower(*(s32 *)((u8 *)slot + 0x3C), positionData, offsetData, 0);
}

#pragma cplusplus on
extern "C" void fn_801B196C(s32 arg0, s32 arg1) {
char *__repair_addr;

    struct Manager {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void *d3(s32);
        virtual void d4(s32, void *);
    };
    struct Object {
        virtual void d0();
        virtual void d1();
        virtual void d2(void *, f32 *, s32);
    };
    void *self = (void *)arg0;
    register void *entity = *(void **)((u8 *)self + 0x5C);
    register Manager *manager;
    register f32 scale;
    f32 *data;
    Object *object;
    f32 dx;
    f32 bx58;
    f32 bx98;
    register f32 bx54;
    f32 dy;
    f32 bx94;
    register f32 bx5c;
    f32 x;
    f32 bx9c;
    f32 dz;
    f32 y;
    f32 z;
    f32 points[5];
    void *result;
    manager = (Manager *)getSceneCallbackSingleton();
__repair_addr = (char *)((u8 *)entity + 0x1EC);

    manager->d4(*(s32 *)(__repair_addr), (u8 *)entity + 0x60);
    data = *(f32 **)((u8 *)self + 0x5C);
    scale = *(f32 *)((u8 *)data + 0x5BC);
    bx54 = *(f32 *)((u8 *)data + 0x54);
    bx58 = *(f32 *)((u8 *)data + 0x58);
    bx5c = *(f32 *)((u8 *)data + 0x5C);
    dx = bx54 * scale;
    bx94 = *(f32 *)((u8 *)data + 0x94);
    dy = scale * bx58;
    bx98 = *(f32 *)((u8 *)data + 0x98);
    x = bx94 + dx;
    dz = bx5c * scale;
    y = ((bx98)) + ((dy));
    bx9c = *(f32 *)((u8 *)data + 0x9C);
    z = bx9c + dz;
    points[2] = x;
    points[4] = z;
    points[3] = y;
    points[0] = x;
    points[1] = z;
    manager = (Manager *)getSceneCallbackSingleton();
    result = manager->d3(*(s32 *)((u8 *)self + 0x60));
    object = *(Object **)((u8 *)self + 0x3C);
    object->d2(result, points, 0);
    object = *(Object **)((u8 *)self + 0x3C);
    *(s32 *)((u8 *)self + 0x4C) = *(s32 *)((u8 *)object + 4);
    *(f32 *)((u8 *)self + 0x50) = *(f32 *)((u8 *)object + 8);
    *(s32 *)((u8 *)self + 0x54) = *(s32 *)((u8 *)object + 0xC);
}
#pragma cplusplus reset

#pragma dont_inline reset

extern void *getSceneCallbackSingleton(void);
extern void *operatorNew(s32, const char *);
extern void *initLineSampler(void *, s32, void *);
extern void *constructPathFollower(void);
extern char sDeityCenterLineName[], sDeityRacingLineName[];
extern void updatePathFollowerRange(void *);
#pragma push
#pragma cplusplus on
extern "C" void updateDeitySlot(void *slotData) {
    /* One pass over a 0x80-byte slot of the AI-truck slot table (sDeitySlotTable).
     * The resource manager singleton (getSceneCallbackSingleton) answers for the slot's index
     * (slot+0x60): its +0x10 method returns the id held by the manager's helper
     * object and its +0x14 method picks one of the configured objects for that
     * index.  Each answer is handed to one of the slot's request objects
     * (slot+0x58 for the helper id, slot+0x3C for the picked object); their +0xC
     * method stores the id at +0x2C and resets the object when it changes.
     * updatePathFollowerRange then re-evaluates the helper-side object, and the
     * (value, weight, limit) triple each object settled on at +0x4/+0x8/+0xC is
     * copied back into the slot at +0x40..+0x48 and +0x4C..+0x54. */
    struct ResourceManager {
        virtual void v0();
        virtual void v1();
        virtual s32 getHelperId(s32 index); /* +0x10: id of the manager's helper */
        virtual s32 pickObject(s32 index);  /* +0x14: object chosen for index */
    };
    struct RequestObject {
        virtual void v0();
        virtual s32 setRequest(s32 id);     /* +0xC: store the id, reset on change */
        s32 value;                          /* +0x4 */
        f32 weight;                         /* +0x8 */
        s32 limit;                          /* +0xC */
    };
    struct Slot {
        u8 pad0[0x3C];
        RequestObject *configEntry;         /* +0x3C: fed with the picked object */
        s32 helperValue;                    /* +0x40 */
        f32 helperWeight;                   /* +0x44 */
        s32 helperLimit;                    /* +0x48 */
        s32 configValue;                    /* +0x4C */
        f32 configWeight;                   /* +0x50 */
        s32 configLimit;                    /* +0x54 */
        RequestObject *helperEntry;         /* +0x58: fed with the helper's id */
        u8 pad5c[4];                        /* +0x5C: entity this slot belongs to */
        s32 index;                          /* +0x60: passed to the manager */
    };
    Slot *slot = (Slot *)slotData;
    ResourceManager *manager = (ResourceManager *)getSceneCallbackSingleton();
    s32 helperId = manager->getHelperId(slot->index);
    RequestObject *helperEntry = slot->helperEntry;
    helperEntry->setRequest(helperId);
    s32 objectId = manager->pickObject(slot->index);
    RequestObject *configEntry = slot->configEntry;
    configEntry->setRequest(objectId);

    updatePathFollowerRange(slot->helperEntry);
    slot->helperValue = slot->helperEntry->value;
    slot->helperWeight = slot->helperEntry->weight;
    slot->helperLimit = slot->helperEntry->limit;
    slot->configValue = slot->configEntry->value;
    slot->configWeight = slot->configEntry->weight;
    slot->configLimit = slot->configEntry->limit;
}
#pragma cplusplus off
#pragma pop
M2C_UNK pathFollowerStepThunk(void *, f32 *);                 /* extern */
s32 fn_80136068(void *, f32 *, f32 *);              /* extern */
s32 samplePathNodeValue(void *);                            /* extern */
s32 isDeitySlotAllowed(s32);                               /* extern */
f32 getDeitySlotRankGap(s32, s32);                          /* extern */
M2C_UNK memmove(void *, void *, s32);               /* extern */
extern s32 gFrameCount;
extern f32 lbl_80562608;
extern f32 lbl_8056260C;
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void fn_801B1B30(void *arg0) {
    struct E {
        virtual void d0(); virtual void d1();
        virtual void *f4(s32); virtual void *f5(s32);
    };
    struct F {
        virtual void d0(); virtual void d1();
        virtual void f4(void *, f32 *, s32);
    };
    struct G {
        virtual void d0(); virtual void d1();
        virtual void *f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void *f8();
    };
    struct Slot : G {
        u8 pad4[0x10];
        s32 m14;       /* +0x14 */
        f32 m18;       /* +0x18 */
        u8 pad1C[0x20];
        void *m3C;     /* +0x3C */
        s32 m40;       /* +0x40 */
        f32 m44;       /* +0x44 */
        s32 m48;       /* +0x48 */
        s32 m4C;       /* +0x4C */
        f32 m50;       /* +0x50 */
        s32 m54;       /* +0x54 */
        void *m58;     /* +0x58 */
        void *m5C;     /* +0x5C */
        s32 m60;       /* +0x60 */
        u8 pad64[0xC];
        f32 m70;       /* +0x70 */
        s32 m74;       /* +0x74 */
        u8 m78;        /* +0x78 */
        inline void setM74(s32 val) {
            if (m78) {
                return;
            }
            m74 = val;
        }
    };
    struct H {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
        virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
        virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
        virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
        virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
        virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35();
        virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
        virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43();
        virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47();
        virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51();
        virtual void d52(); virtual s32 f55();
    };
    struct QueueEntry {
        s32 id;
        f32 time;
    };
    struct Queue {
        QueueEntry entries[8];
        s32 count;
    };
    struct Stack {
        f32 sp8;
        s32 pad;
        QueueEntry entry;
        f32 points[5];
    } stack;
    u8 *var_r4_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f2;
    f32 var_f31;
    s32 temp_r31;
    s32 temp_r3_4;
    s32 temp_r3_7;
    s32 temp_r3_8;
    s32 var_r29;
    long var_r31;
    s32 var_r3;
    s32 var_r4;
    s32 var_ctr;
    QueueEntry *temp_r27;
    void **temp_r3;
    void *temp_r3_2;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_9;
    void *temp_r4;
    void *temp_r4_2;
    s32 var_r27;
    void *object;
    s32 var_r29_2;

    temp_f31 = sCurrentGameTime;
    temp_r4 = ((Slot *)arg0)->m5C;
    ((Slot *)arg0)->m18 = (f32)(temp_f31 - ((Slot *)arg0)->m70);
    temp_f6 = (*(f32 *)((char *)(temp_r4) + 0x5BC));
    temp_f2 = (*(f32 *)((char *)(temp_r4) + 0x54));
    temp_f0 = (*(f32 *)((char *)(temp_r4) + 0x58));
    temp_f1 = (*(f32 *)((char *)(temp_r4) + 0x5C));
    temp_f5 = temp_f2 * temp_f6;
    temp_f3 = temp_f0 * temp_f6;
    temp_f4 = (*(f32 *)((char *)(temp_r4) + 0x94));
    temp_f2 = (*(f32 *)((char *)(temp_r4) + 0x98));
    temp_f4 = temp_f4 + temp_f5;
    temp_f0 = (*(f32 *)((char *)(temp_r4) + 0x9C));
    temp_f1 = temp_f1 * temp_f6;
    temp_f2 = temp_f2 + temp_f3;
    temp_f0 = temp_f0 + temp_f1;
    stack.points[2] = temp_f4;
    stack.points[0] = temp_f4;
    stack.points[3] = temp_f2;
    stack.points[4] = temp_f0;
    stack.points[1] = temp_f0;

    temp_r3 = (void **)((void *(*)(void *, f32, f32, f32, f32, f32, f32))getSceneCallbackSingleton)(arg0, temp_f1, temp_f2, temp_f3, temp_f4, temp_f5, temp_f6);
    temp_r3_2 = ((E *)temp_r3)->f4(((Slot *)arg0)->m60);
    ((F *)((Slot *)arg0)->m58)->f4(temp_r3_2, stack.points, 0);
    temp_r3_2 = ((E *)temp_r3)->f5(((Slot *)arg0)->m60);
    ((F *)((Slot *)arg0)->m3C)->f4(temp_r3_2, stack.points, 0);

    var_r29 = 0;
    if ((isDeitySlotAllowed(((Slot *)arg0)->m60) != 0) && ((s32)lbl_8055E692 == 0)) {
        var_r29 = 1;
    }
    stack.sp8 = lbl_805625BC;
    temp_r3_4 = fn_80136068(((Slot *)arg0)->m58, stack.points, &stack.sp8);
    var_r31 = temp_r3_4;
    if ((var_r29 == 0) || ((s32)lbl_8055E692 != 0)) {
        if (temp_r3_4 == 0) {
            var_r31 = 2;
        } else if (temp_r3_4 == 1) {
            var_r31 = 3;
        }
    }
    if ((var_r31 == 2) || (var_r31 == 0)) {
        temp_r4_2 = ((Slot *)arg0)->m58;
        temp_r3_5 = ((Slot *)arg0)->m3C;
        ((Slot *)arg0)->m40 = (*(s32 *)((char *)(temp_r4_2) + 4));
        ((Slot *)arg0)->m44 = (*(f32 *)((char *)(temp_r4_2) + 8));
        ((Slot *)arg0)->m48 = (*(s32 *)((char *)(temp_r4_2) + 0xC));
        ((Slot *)arg0)->m4C = (*(s32 *)((char *)(temp_r3_5) + 4));
        ((Slot *)arg0)->m50 = (*(f32 *)((char *)(temp_r3_5) + 8));
        ((Slot *)arg0)->m54 = (*(s32 *)((char *)(temp_r3_5) + 0xC));
    }
    pathFollowerStepThunk(((Slot *)arg0)->m3C, stack.points);
    temp_r3_6 = ((Slot *)arg0)->m58;
    if ((s32)(*(u8 *)((char *)(temp_r3_6) + 0x64)) != 0) {
        ((Slot *)arg0)->setM74(((Slot *)arg0)->m60);
    } else {
        temp_r3_7 = ((s32 (*)(void *, void *))samplePathNodeValue)(temp_r3_6, (u8 *)temp_r3_6 + 4);
        ((Slot *)arg0)->setM74(temp_r3_7);
    }
    var_r4 = var_r31 == 0;
    if (((s32)lbl_8055E674 != 0) && ((u32)((*(s32 *)((char *)(((Slot *)arg0)->m5C) + 0x10)) + 0xAFBD0000) == 0x4152U) && ((s32)sRaceActiveFlag == 0) && !(gFrameCount & 0x3F)) {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        s32 slotIdx = ((Slot *)arg0)->m60;
        var_r4_2 = (u8 *)sDeityUpdateQueue;
        temp_f1_2 = temp_f31 - stack.sp8;
        var_ctr = sDeityUpdateQueue[16];
        if ((u32)var_ctr < 8U) {
            stack.entry.id = slotIdx;
            var_r3 = 0;
            stack.entry.time = temp_f1_2;
            for (; var_r3 < var_ctr; var_r3++) {
                if ((*(f32 *)((char *)(var_r4_2) + 4)) > temp_f1_2) {
                    break;
                }
                var_r4_2 += 8;
            }
            temp_r27 = &((Queue *)sDeityUpdateQueue)->entries[var_r3];
            memmove(temp_r27 + 1, temp_r27, (var_ctr - var_r3) * sizeof(QueueEntry));
            *temp_r27 = stack.entry;
            ((Queue *)sDeityUpdateQueue)->count++;
        }
        ((Slot *)arg0)->setM74(sDeityScheduleBaseTime);
    }
    if (var_r31 == 1) {
        temp_r3_8 = ((Slot *)arg0)->m14 - 1;
        ((Slot *)arg0)->m14 = (s32)(temp_r3_8 & ((s32)(-temp_r3_8 & ~temp_r3_8) >> 0x1F));
    }
    object = (void *)getArenaMaster();
    if (((H *)object)->f55() != 0) {
        updateWrongWayFlag(arg0);
    }
    if (((s32)sPcarSlotCount > 1) && ((u32)((*(s32 *)((char *)(((Slot *)arg0)->f8()) + 0x10)) + 0xAFBD0000) == 0x4152U)) {
        var_f31 = lbl_805625BC;
        var_r27 = 0;
        var_r29_2 = 0;
        for (; var_r27 < (s32)sDeitySlotCount; var_r29_2 += 0x80, var_r27++) {
            G *item = (G *)((u8 *)sDeitySlotTable + var_r29_2);
            temp_r3_9 = item->f8();
            if ((var_r27 != ((Slot *)arg0)->m60) && ((u32)((*(s32 *)((char *)(temp_r3_9) + 0x10)) + 0xAFBD0000) == 0x4152U)) {
                temp_r31 = (*(s32 *)((char *)(item->f4()) + 4));
                if ((s32)(*(s32 *)((char *)(((Slot *)arg0)->f4()) + 4)) > temp_r31) {
                    temp_f1_3 = getDeitySlotRankGap(var_r27, ((Slot *)arg0)->m60);
                    var_f31 = (var_f31 > temp_f1_3) ? var_f31 : temp_f1_3;
                }
            }
        }
        var_f2 = lbl_80562604;
        temp_f0_2 = (var_f31 - lbl_80562608) / 8.0f;
        var_f2 = var_f2 < temp_f0_2 ? var_f2 : temp_f0_2;
        var_f2 = var_f2 > lbl_805625BC ? var_f2 : lbl_805625BC;
        temp_f1_4 = var_f2 * lbl_80562604;
        temp_f31_2 = lbl_805625BC + temp_f1_4;
        (*(f32 *)((char *)(((Slot *)arg0)->f8()) + 0x5EC)) = temp_f31_2;
    }
}
#pragma cplusplus on
extern "C" void queryActiveDeityNode(void *node, s32 paramA, s32 paramB, s32 *outResult) {
    /* Clear the result, then — when the active deity/AI-truck controller exists — ask it
     * (virtual slot +0xC) to evaluate the track node: node id at +0x60, scratch area at
     * +0x7C, outcome written to *outResult. */
    *outResult = 0;
    if (gPrimaryObject == 0) {
        return;
    }
    ((DeityNodeQuery *)gPrimaryObject)->queryNode(paramA, paramB, *(s32 *)((u8 *)node + 0x60), (u8 *)node + 0x7C, outResult);
}
#pragma cplusplus on
extern "C" void evaluateActiveDeityNode(void *deitySlot, s32 nodeIndex, s32 value, s32 *result) {
    /* Clear the result, then — when the active deity/AI-truck controller exists — ask it
     * (vtable slot +0x10) to evaluate a track node for the given 0x80-byte deity slot:
     * node id at +0x60, scratch area at +0x7C, outcome written to *result. */
    *result = 0;
    if (sSubtaskManager == 0) {
        return;
    }
    ((DeityNodeEvaluator *)sSubtaskManager)->evaluate(nodeIndex, value, *(s32 *)((u8 *)deitySlot + 0x60), (u8 *)deitySlot + 0x7C, result);
}
#pragma cplusplus off

extern s32 buildBoundSetList(const char *);
extern void addToggleRow(const char *, u8 *);
extern s32 *getConfiguredCarCount(u8);
extern s32 operatorNewArray(s32, void *);
extern void *constructNewArray(void *, void *, s32, s32);
extern void *getContestLapCount(void);
extern void *getArenaMaster(void);
extern void *constructSubtaskTmgr(s32);
#pragma cplusplus on
#pragma scheduling invalid_target
/* Initialize the deity (AI truck) slot subsystem: load the named resources, derive the mode and arena flags from `config`, allocate and construct the 0x80-byte slot pool for the configured car count, set up the cutoff tables, then obtain the subtask manager (vtable slot 0xE8) with a fallback allocation. */ extern "C" void initDeitySlots(void *config) {
    /* Initialize this subsystem: load named resources/config, derive mode flags
     * from arg0, allocate and set up the object pool, then obtain the primary
     * object (vtable slot 0xE8 initialize) with a fallback. */
    class InitObject {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
        virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
        virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
        virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
        virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
        virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
        virtual void *initialize();
    };
    register char *resourceBase = lbl_80335A58;
    u32 flags;
    u8 mode;
    s32 slotCount;
    s32 pool;
    void *manager;
    s_resourceContainer = buildBoundSetList(resourceBase + 0xF8);
    s_secondaryResourceContainer = buildBoundSetList(resourceBase + 0x10C);
    addToggleRow(resourceBase + 0x120, &lbl_8055E692);
    flags = *(u32 *)((u8 *)config + 4);
    mode = (flags >> 8) & 1;
    sDeityMode = mode;
    sArenaEventEnabled = (flags >> 9) & 1;
    slotCount = *getConfiguredCarCount(mode);
    sDeitySlotCount = (void *)slotCount;
    sPcarSlotCount = 0;
    pool = operatorNewArray((slotCount << 7) + 0x10, resourceBase + 0x130);
    sDeitySlotTable =
        ((void *(*)(s32, void *(*)(void *), void (*)(void), s32, s32))constructNewArray)(
            pool, constructDeitySlot, (void (*)(void))destroyDeitySlot, 0x80, slotCount);
    getRaceStateBlock();
    sDeitySlotCutoff = getContestLapCount();
    manager = ((InitObject *)getArenaMaster())->initialize();
    sSubtaskManager = manager;
    if (manager == 0) {
        manager = constructSubtaskTmgr(0);
        sSubtaskManager = manager;
    }
    lbl_8055E674 = 0;
}

#pragma cplusplus on
extern "C" void *destroyDeitySlot(void *slot, s32 deleteFlag) {
    /* Deity (AI truck) slot destructor: restore the slot's vtable, destroy the slot's
     * center-line object (+0x58) and racing-line object (+0x3C) through their virtual
     * slot-2 method (arg 1), then free the slot when deleteFlag > 0. */
    struct LineObject {
        virtual void destroy(s32);
    };
    void *centerLine;
    void *racingLine;
    if (slot != 0) {
        centerLine = *(void **)((u8 *)slot + 0x58);
        *(void **)slot = (void *)sDeitySlotVtable;
        if (centerLine != 0) {
            ((struct LineObject *)centerLine)->destroy(1);
        }
        racingLine = *(void **)((u8 *)slot + 0x3C);
        if (racingLine != 0) {
            ((struct LineObject *)racingLine)->destroy(1);
        }
        if (deleteFlag > 0) {
            ((s32 (*)(void *))fn_80128668)(slot);
        }
    }
    return slot;
}
#pragma cplusplus off

/* destroyDeitySlot stub removed for prototype fix */

#pragma scheduling on
/* Constructor for the sDeitySlotVtable-vtable object: install its vtable, zero its
 * +4..+0x3B state bytes and its owned child pointers (+0x3C, +0x58), initialize two
 * 0..10000 float counters (+0x40..+0x54), and set the -1 sentinels (+0x60, +0x6C)
 * and trailing float (+0x70). */
/* Constructor for the sDeitySlotVtable object: install the vtable, zero its state bytes and child pointers, init two 0..10000 float counters, and set the -1 sentinels and trailing float. */ void *constructDeitySlot(void *obj) {
    register float defaultCounter = lbl_805625BC;
    register int zeroValue = 0;
    *(void **)obj = sDeitySlotVtable;
    *(s32 *)((u8 *)obj + 0x40) = zeroValue;
    *(s32 *)((u8 *)obj + 0x48) = 0x2710;
    *(float *)((u8 *)obj + 0x44) = defaultCounter;
    *(s32 *)((u8 *)obj + 0x4C) = zeroValue;
    *(s32 *)((u8 *)obj + 0x54) = 0x2710;
    *(float *)((u8 *)obj + 0x50) = defaultCounter;
    memset((u8 *)obj + 4, zeroValue, 0x38);
    *(float *)((u8 *)obj + 0x70) = lbl_805625BC;
    *(s32 *)((u8 *)obj + 0x5C) = zeroValue;
    *(s32 *)((u8 *)obj + 0x60) = -1;
    *(s32 *)((u8 *)obj + 0x6C) = -1;
    *(s32 *)((u8 *)obj + 0x58) = zeroValue;
    *(s32 *)((u8 *)obj + 0x3C) = zeroValue;
    return obj;
}
/* CodeWarrior deleting-destructor helper: free the object with MemFree when deleteFlag > 0, then return it. */ s32 freeObjectIfDeleteFlag(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma cplusplus on
struct VTable68C {
    virtual void d0();
    virtual void d1();
    virtual void d2(s32);
};
struct VSingle {
    virtual void m(s32);
};
#pragma cplusplus on
extern "C" void freeArrayWithCallback(void *, void (*)(void));
extern "C" void destroyResourceContainer(void *);
#pragma cplusplus on
/* Shut down the deity/AI truck subsystem: free the slot pool, destroy the subtask manager, release the two resource containers. */ extern "C" void Deity_shutdown(void) {
    /* Shut down the deity/AI truck subsystem: destroy the 0x80-byte slot pool
     * (sDeitySlotTable) with destroyDeitySlot, clear the slot base/count, destroy the
     * primary init object (sSubtaskManager) via its deleting virtual method, then
     * release the two loaded resource containers (s_resourceContainer, s_secondaryResourceContainer). */
    freeArrayWithCallback(sDeitySlotTable, (void (*)(void))destroyDeitySlot);
    sDeitySlotTable = 0;
    sDeitySlotCount = 0;
    if (sSubtaskManager != 0) {
        if (sSubtaskManager != 0) {
            ((VSingle *)sSubtaskManager)->m(1);
        }
        sSubtaskManager = 0;
    }
    if (s_resourceContainer != 0) {
        destroyResourceContainer((void *)s_resourceContainer);
        s_resourceContainer = 0;
    }
    if (s_secondaryResourceContainer != 0) {
        destroyResourceContainer((void *)s_secondaryResourceContainer);
        s_secondaryResourceContainer = 0;
    }
}
#pragma cplusplus off
/* Copy the session Owner's clock tick into the global AI-spawn scheduling base time. */ void Deity_snapshotScheduleBaseTime(void) {
    /* Snapshot the current scene's clock into the global scheduling base time:
       the root object returned by getSessionOwner holds a container at +0x2C whose
       +0x18 field is the tick used to schedule AI truck spawns. */
    sDeityScheduleBaseTime = *(s32 *)((u8 *)*(void **)((u8 *)getSessionOwner() + 0x2C) + 0x18);
}

/* Arm the race-start deadline: record the game time at which the countdown expires (green flag) and mark the deadline active. */ void armRaceStartDeadline(f32 when) {
    /* Arm the scheduled race-start deadline: record the time at which the
     * scheduled event fires and mark the deadline as active. */
    sDeadline = when;
    sDeadlineArmed = 1;
}

/* Switch the race into its finishing phase (3); called once the pending scene change has completed. */ void enterRaceFinishingPhase(void) {
    /* Set the global race/game phase to 3 (finishing). */
    setRacePhase(3);
}

extern s32 sRaceActiveFlag;
extern f32 sFrameSeconds;
extern char sDeityGreenFlagMsg[];
#pragma dont_inline applyTrackSelectionDeltas
#pragma push
#pragma processor 750
/* Per-frame green-flag update: applies track-selection deltas; once the armed deadline passes it starts the race (phase 1) and kicks off every AI slot, extends the deadline while the tips overlay shows, and on expiry logs "deity: green flag!", deactivates, clears each slot's flag at +0x28, and starts the arena-event master when enabled. */ void updateGreenFlag(void) {
    f32 currentTime;
    void *slot;
    s32 entryOffset;
    s32 entryIndex;
    s32 racePhase;
    s32 resetOffset;
    s32 resetIndex;

    /* Per-frame update: advance state and, after timeout, activate/dispatch entries and finish. */
    applyTrackSelectionDeltas();
    if (isPhysicsReady() != 0) {
        return;
    }
    racePhase = getRacePhase();
    currentTime = sCurrentGameTime;
    if (sDeadlineArmed && currentTime >= sDeadline) {
        if (racePhase == 0) {
            setRacePhase(1);
            for (entryIndex = 0, entryOffset = 0; entryIndex < (s32)sDeitySlotCount; entryOffset += 0x80, entryIndex++) {
                slot = (u8 *)sDeitySlotTable + entryOffset;
                setObjectGameState(*(s32 *)((u8 *)slot + 0x5C), 2);
                clearRacerFlagIfAllowed(*(s32 *)((u8 *)slot + 0x60));
            }
        }
        if (sRaceActiveFlag == 1 && isTipsOverlayShown() != 0) {
            sGreenFlagDeadline += sFrameSeconds;
        }
        if (sRaceActiveFlag == 1 && currentTime > sGreenFlagDeadline) {
            Abend_Log(sDeityGreenFlagMsg);
            sRaceActiveFlag = 0;
            resetIndex = 0;
            resetOffset = 0;
            while (resetIndex < (s32)sDeitySlotCount) {
                *(s32 *)((u8 *)sDeitySlotTable + resetOffset + 0x28) = sRaceActiveFlag;
                resetOffset += 0x80;
                resetIndex++;
            }
            if (sArenaEventEnabled) {
                activateArenaEventMaster();
            }
        }
    }
}
#pragma pop
extern void updateDeitySlotProgress(s32, f32);
/* Apply the queued deity-slot updates: stagger each queued slot's scheduled
   time (+0x74) from the scene clock base, re-sort the slots by rank, feed each
   queued progress amount to its slot, then clear the queue and notify the
   sub-task manager that the wave finished. */
void applyPendingDeityUpdates(void) {
    struct UpdateQueue {
        s32 entries[16];
        volatile s32 count;
    };
    register struct UpdateQueue *queue;
    register s32 clockBase;
    register void *slot;
    register s32 *queueEntry;
    register s32 entryIndex;
    register s32 slotTime;
    register s32 slotIndex;
    register s32 *queueBase;
    register s32 applyIndex;

    if (isPhysicsReady() != 0)
        return;
    queueEntry = (s32 *)&sDeityUpdateQueue;
    queue = (struct UpdateQueue *)queueEntry;
    entryIndex = 0;
    goto check_first;
first_loop:
    slotIndex = queueEntry[0];
    clockBase = *(volatile s32 *)&sDeityScheduleBaseTime;
    slot = (u8 *)sDeitySlotTable + (slotIndex << 7);
    slotTime = clockBase - entryIndex + 9;
    if (*(u8 *)((u8 *)slot + 0x78) == 0)
        *(s32 *)((u8 *)slot + 0x74) = slotTime;
    queueEntry = (s32 *)((u8 *)queueEntry + 8);
    entryIndex++;
check_first:
    if (entryIndex < queue->count)
        goto first_loop;

    sortDeitySlotsByRank();

    queueBase = (s32 *)&sDeityUpdateQueue;
    applyIndex = 0;
    goto check_second;
second_loop:
    {
        s32 queuedIndex = queue->entries[0];
        f32 amount = *(f32 *)((u8 *)queue + 4);
        slot = (u8 *)sDeitySlotTable + (queuedIndex << 7);
        updateDeitySlotProgress((s32)slot, amount);
    }
    queue = (struct UpdateQueue *)((u8 *)queue + 8);
    applyIndex++;
check_second:
    if (applyIndex < *(volatile s32 *)((u8 *)queueBase + 0x40))
        goto second_loop;

    *(volatile s32 *)((u8 *)queueBase + 0x40) = 0;
    slot = sSubtaskManager;
    if (slot != 0) {
#pragma cplusplus on
        struct Dummy {
            virtual void d0();
            virtual void d1();
            virtual void d2();
            virtual void d3();
            virtual void d4();
            virtual void d5();
            virtual void call();
        };
        ((Dummy *)slot)->call();
#pragma cplusplus reset
    }
}

#pragma processor 750
#pragma scheduling on
#pragma cplusplus on
/* qsort comparator: orders two deity (AI truck) slots by the rank float at +0x20 of each slot's resource; values below 1.0 become the 100000.0 unranked sentinel so they sort last. */ extern "C" s32 compareDeitySlotsByRank(const s32 *entryA, const s32 *entryB) {
    struct First {
        virtual void v0();
        virtual void v1();
        virtual void *get(s32, void *);
    };
    struct Second {
        virtual void v0();
        virtual void v1();
        virtual void *get();
    };
    register s32 index1 = *entryB;
    register s32 index0 = *entryA;
    void *base = sDeitySlotTable;
    First *obj0 = (First *)((u8 *)base + (index0 << 7));
    Second *obj1 = (Second *)((u8 *)base + (index1 << 7));
    void *result0 = obj0->get(index1, base);
    register f32 rankA = *(f32 *)((u8 *)result0 + 0x20);
    void *result1 = obj1->get();
    f32 rankB = *(f32 *)((u8 *)result1 + 0x20);

    if (rankA < lbl_80562604) rankA = s_unrankedSentinel;
    if (rankB < lbl_80562604) rankB = s_unrankedSentinel;
    if (rankA < rankB) return -1;
    return rankA > rankB;
}
#pragma cplusplus off
extern void *getRaceStateBlock(void);
extern int isDirectToTrackOptionSet(void);
extern f32 getAiQualifyTime(int);
extern void updateDeitySlot(void *);
extern f32 getGreenFlagDelay(void);
extern u8 lbl_8055E698;
extern s32 lbl_8055E69C;
extern u8 lbl_8055E6B0;
extern char lbl_80335BA8[];
extern char lbl_8055A8C0;
extern f32 lbl_80562614;
#pragma push
#pragma processor 750
#pragma dont_inline on
#pragma cplusplus on
extern "C" void fn_801B265C(void) {
char *__repair_addr;

    struct Mgr {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
    };
    s32 order[8];
    s32 j, i;
    register f32 temp_f31;

    sRaceActiveFlag = 1;
    if ((*(s32 *)((u8 *)getRaceStateBlock() + 0x10) & 1) || isDirectToTrackOptionSet() != 0) {
        if (lbl_8055E6B0 == 0) {
            lbl_8055E6B0 = 1;
            Abend_Log((const char *)&lbl_8055A8C0, lbl_80335BA8);
        }
        {
            f32 t = sCurrentGameTime;
            sGreenFlagDeadline = lbl_80562614 + t;
        }
    } else {
        temp_f31 = sCurrentGameTime;
        sGreenFlagDeadline = temp_f31 + getGreenFlagDelay();
    }
    lbl_8055E698 = 0;
    sMaxStepCount = 0;
    sDeadline = lbl_805625BC;
    lbl_8055E69C = 0;
    sDeadlineArmed = 0;
    memset(sDeitySlotOrderTable, -1, 0x20);
    ((Mgr *)getSceneCallbackSingleton())->v6();
    for (i = 0, j = 0; i < (s32)sDeitySlotCount; j += 0x80, i++) {
        updateDeitySlot((u8 *)sDeitySlotTable + j);
    }
    {
        u8 *obj;
        s32 off, n;
        for (n = 0, off = 0; n < (s32)sDeitySlotCount; off += 0x80, n++) {
            obj = (u8 *)sDeitySlotTable + off;
            {
                f32 value = sFloatNegativeOne;
                f32 other;
                f32 mag;
__repair_addr = (char *)(*(u8 **)(obj + 0x5C) + 0x1F0);

                if (*(s32 *)(__repair_addr) == 0x51) {
                    value = getAiQualifyTime(*(s32 *)(obj + 0x60));
                }
                other = *(f32 *)(*(u8 **)(obj + 0x5C) + 0x254);
                mag = (f32)(double)__fabsf(other);
                if (!(mag <= s_floatEpsilon)) {
                    value = other;
                }
                *(f32 *)(obj + 0x24) = value;
            }
        }
    }
    for (i = 0; i < (s32)sDeitySlotCount; i++) {
        order[i] = i;
    }
    qsort(order, (unsigned long)sDeitySlotCount, 4, (s32 (*)(const void *, const void *))compareDeitySlotsByRank);
    for (i = 0; i < (s32)sDeitySlotCount; i++) {
        *(s32 *)((u8 *)sDeitySlotTable + (order[i] << 7) + 0x6C) = i;
    }
}
#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void fn_801B2910(void) {
    struct Obj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual s32 v6();
        virtual void v7();
    };
    s32 i, j;
    s32 a, b, one;
    f32 f31, f30;
    s32 *p;
    s32 *temp;

    sDeadlineArmed = 0;
    setRacePhase(0);
    temp = (s32 *)((u8 *)&sDeityUpdateQueue + 0x40);
    *temp = 0;
    for (i = 0, j = 0; i < (s32)sDeitySlotCount; j += 0x80, i++) {
        ((Obj *)((u8 *)sDeitySlotTable + j))->v0();
    }
    for (i = 0; i < (s32)sDeitySlotCount; i++) {
        u32 idx = *(s32 *)((u8 *)sDeitySlotTable + (i << 7) + 8) - 1;
        sDeitySlotOrderTable[idx] = i;
    }
    if (sSubtaskManager != 0) {
        ((Obj *)sSubtaskManager)->v7();
    }
    armRaceStartDeadline(sCurrentGameTime + lbl_80562618);
    one = (s32)sDeitySlotCount == 1;
    if (one) {
        f31 = lbl_805625BC;
    } else {
        f31 = -lbl_805625B8;
    }
    if (one) {
        f30 = lbl_805625BC;
    } else {
        f30 = lbl_805625B8;
    }
    p = sDeitySlotOrderTable;
    a = 0;
    b = 0;
    for (i = 0; i < (s32)sDeitySlotCount; i++, p++) {
        u8 *o = (u8 *)sDeitySlotTable + (*p << 7);
        if ((i & 1) || one) {
            *(s32 *)(o + 0x34) = a;
            *(f32 *)(o + 0x38) = f30;
            a = ((Obj *)o)->v6();
        } else {
            *(s32 *)(o + 0x34) = b;
            *(f32 *)(o + 0x38) = f31;
            b = ((Obj *)o)->v6();
        }
    }
    ((Obj *)getSceneCallbackSingleton())->v7();
}
#pragma cplusplus off
#pragma use_lmw_stmw reset
#pragma dont_inline reset
/* Resets this object state block and notifies its resource/owner handlers. */
/* Reset a deity slot for reuse: clear its state block, renumber it from its slot index, restore the default counter, clear its resource/participant handlers and mark it ready. */ void resetDeitySlot(void *slot) {
    s32 slotIndex;
    f32 defaultCounter;
    s32 resource;

    memset((char *)slot + 4, 0, 0x38);
    slotIndex = *(s32 *)((char *)slot + 0x6C);
    defaultCounter = lbl_805625BC;
    *(s32 *)((char *)slot + 8) = slotIndex + 1;
    resource = *(s32 *)((char *)slot + 0x5C);
    *(s32 *)((char *)slot + 0x68) = 0;
    *(f32 *)((char *)slot + 0x70) = defaultCounter;
    *(s32 *)((char *)slot + 0x74) = 0;
    *(u8 *)((char *)slot + 0x78) = 0;
    *(u8 *)((char *)slot + 0x79) = 0;
    *(s32 *)((char *)slot + 0x7C) = 0;
    *(s32 *)((char *)slot + 0x64) = 0;
    setObjectGameState(resource, 0);
    refreshParticipantFlag(*(s32 *)((char *)slot + 0x60));
    *(s32 *)((char *)slot + 0x28) = 1;
}
#pragma scheduling on
/* No operation. */
/* No-op step hook called at the start of startRaceStepSequence. */ void noopRaceStepHook(void) {

}

#pragma opt_propagation off
s32 buildCompetitorResultTable(void *outTable) {
    /* Build the competitor-result table: zero it, copy the deity-slot count and key
       scalars into the header, derive the sign byte of (lbl_8055E69C - sPcarSlotCount)
       with an XOR/borrow trick, then fill one 0x14-byte entry per deity slot from
       the 0x80-byte slot table. */
    s32 countXor;
    unsigned int shiftedSign;
    unsigned int carSlots;
    s32 borrow;
    s32 zero;
    struct CompetitorEntry {
        s32 unknown0;
        s32 value;
        s32 unknown8;
        u8 unknownC[4];
        u8 flag;
        u8 unknown11[3];
    } *entry;
    s32 slotOffset;
    s32 i;
    memset(outTable, 0, 0xB0);
    *(s32 *)outTable = (s32)sDeitySlotCount;
    *(s32 *)((u8 *)outTable + 4) = sPcarSlotCount;
    zero = 0;
    *(u8 *)((u8 *)outTable + 0xC) = zero;
    *(u8 *)((u8 *)outTable + 0xD) = lbl_8055E698;
    countXor = (unsigned)lbl_8055E69C;
    carSlots = sPcarSlotCount;
    countXor = carSlots ^ countXor;
    shiftedSign = countXor >> 1;
    borrow = countXor & carSlots;
    shiftedSign = shiftedSign - borrow;
    *(u8 *)((u8 *)outTable + 0xE) = (u32)shiftedSign >> 31;
    entry = (struct CompetitorEntry *)((u8 *)outTable + 0x10);
    i = 0;
    slotOffset = 0;
    while (i < (s32)sDeitySlotCount) {
        i = i + 1;
        entry->value = *(s32 *)((u8 *)sDeitySlotTable + slotOffset + 8);
        slotOffset = slotOffset + 0x80;
        entry->unknown8 = zero;
        entry->flag = zero;
        entry++;
    }
    return 1;
}
#pragma opt_propagation reset
typedef struct { u32 a, b; } WordPair_801B2D28;
#pragma cplusplus on
extern "C" s32 getDeitySlotForRank(s32);
extern "C" f32 getGreenFlagTimeRemaining(void);
extern "C" void *getMaxStepCount(void);
/* Fill the global race-state buffer (gameStateBlock) with a snapshot of the race:
 * clear the 0x1C-byte info block at +0x560 and store the progress snapshot,
 * lead deity slot, contest lap count, scheduled deadline and finishing flags;
 * copy one 0x38-byte per-racer record from each deity's state block into the
 * standings table at +0x3A0; and set +0x39C to the whole seconds left until the
 * finish (0 when there is no countdown, -1 when the deadline is disarmed). */
extern "C" void fillRaceStateSnapshot(void *raceState) {
    struct Item {
        virtual void d0();
        virtual void d1();
        virtual void *getState();
    };
    struct Header {
        u8 padding[0x560];
        void *progressSnapshot;
    };
    s32 deitySlotOffset;
    u8 *standingsRecord;
    s32 deityIndex;
    s32 raceActiveFlag;

    memset((u8 *)raceState + 0x560, 0, 0x1C);
    ((Header *)raceState)->progressSnapshot = getMaxStepCount();
    *(s32 *)((u8 *)raceState + 0x564) = getDeitySlotForRank(0);
    raceActiveFlag = sRaceActiveFlag;
    if (sArenaEventEnabled)
        raceActiveFlag = 0;
    *(s32 *)((u8 *)raceState + 0x574) = raceActiveFlag;
    *(s32 *)((u8 *)raceState + 0x578) = raceActiveFlag;
    *(f32 *)((u8 *)raceState + 0x56C) = sDeadline;
    *(f32 *)((u8 *)raceState + 0x570) = getGreenFlagTimeRemaining();

    standingsRecord = (u8 *)raceState;
    deityIndex = 0;
    *(void **)((u8 *)raceState + 0x568) = sDeitySlotCutoff;
    deitySlotOffset = 0;
    while (deityIndex < (s32)sDeitySlotCount) {
        Item *deity = (Item *)((u8 *)sDeitySlotTable + deitySlotOffset);
        void *deityState = deity->getState();

        *(u32 *)(standingsRecord + 0x3A0) = *(u32 *)((u8 *)deityState + 0x00);
        *(u32 *)(standingsRecord + 0x3A4) = *(u32 *)((u8 *)deityState + 0x04);
        *(u32 *)(standingsRecord + 0x3A8) = *(u32 *)((u8 *)deityState + 0x08);
        *(f32 *)(standingsRecord + 0x3AC) = *(f32 *)((u8 *)deityState + 0x0C);
        *(u32 *)(standingsRecord + 0x3B0) = *(u32 *)((u8 *)deityState + 0x10);
        *(f32 *)(standingsRecord + 0x3B4) = *(f32 *)((u8 *)deityState + 0x14);
        *(f32 *)(standingsRecord + 0x3B8) = *(f32 *)((u8 *)deityState + 0x18);
        *(f32 *)(standingsRecord + 0x3BC) = *(f32 *)((u8 *)deityState + 0x1C);
        *(f32 *)(standingsRecord + 0x3C0) = *(f32 *)((u8 *)deityState + 0x20);
        *(u32 *)(standingsRecord + 0x3C4) = *(u32 *)((u8 *)deityState + 0x24);
        *(u8 *)(standingsRecord + 0x3C8) = *(u8 *)((u8 *)deityState + 0x28);
        *(f32 *)(standingsRecord + 0x3CC) = *(f32 *)((u8 *)deityState + 0x2C);
        *(WordPair_801B2D28 *)(standingsRecord + 0x3D0) = *(WordPair_801B2D28 *)((u8 *)deityState + 0x30);
        standingsRecord += 0x38;
        deitySlotOffset += 0x80;
        ++deityIndex;
    }

    if (getRacePhase() == 0) {
        if (sDeadlineArmed != 0) {
            f32 end;
            f32 start;
            start = sCurrentGameTime;
            end = sDeadline;
            *(s32 *)((u8 *)raceState + 0x39C) = (s32)(end - start) + 1;
        } else {
            *(s32 *)((u8 *)raceState + 0x39C) = -1;
        }
    } else {
        *(s32 *)((u8 *)raceState + 0x39C) = 0;
    }
}
#pragma cplusplus reset

#pragma scheduling on
/* Return the 0x80-byte deity (AI truck) slot at slotIndex from the slot table. */
/* Return the 0x80-byte deity (AI truck) slot at slotIndex from the slot table. */ void *getDeitySlot(s32 slotIndex) {
#define sDeitySlotBase sDeitySlotTable
    return (void *)((u8 *)sDeitySlotBase + (slotIndex << 7));
#undef sDeitySlotBase
}
#pragma dont_inline reset

#pragma dont_inline on
/* Tail-call wrapper that returns the deity slot for the given slot index. */
/* Tail-call wrapper returning the 0x80-byte deity (AI truck) slot at slotIndex from the slot table. */ void *getDeitySlotThunk(s32 slotIndex) {
    return getDeitySlot(slotIndex);
}
#pragma dont_inline reset

/* Return the cached contest lap-count target in sDeitySlotCutoff, used as the completion cutoff for deity (AI truck) slots. */
/* Return the cached contest lap-count target (sDeitySlotCutoff), the completion cutoff the deity slots are compared against. */ void* getContestLapTarget(void) {
    return sDeitySlotCutoff;
}

/* Compute the 0x80-byte deity slot for `index` in sDeitySlotTable, initialize it with
 * initDeitySlot, and return the slot pointer. */
s32 initDeitySlotAtIndex(s32 index, s32 metadata) {
    void *slot = (void *)((u8 *)sDeitySlotTable + (index << 7));
    initDeitySlot(slot, index, metadata);
    return (s32)slot;
}

void* getDeitySlotCount(void) {
#define deitySlotCount sDeitySlotCount
    /* Number of deity slot indices currently held in the order table sDeitySlotOrderTable. */
    return deitySlotCount;
#undef deitySlotCount
}

/* Return the +0x79 completion flag of the given AI-truck (deity) slot in the 0x80-byte-per-slot table. */ u8 isDeitySlotFinished(s32 slotIndex) {
    /* Return the +0x79 completion flag of the given AI-truck (deity) slot. */
#define sDeitySlotBase sDeitySlotTable
    return ((u8 *)sDeitySlotBase)[(slotIndex << 7) + 0x79];
#undef sDeitySlotBase
}

/* Returns the deity (AI truck) slot index stored at the given 0-based rank in the rank-sorted order table; callers pass rank - 1. */ s32 getDeitySlotForRank(s32 rankIndex) {
    /* Return the deity (AI truck) slot index stored at the given 0-based rank
       in the rank-sorted order table; callers pass rank - 1. */
#define deitySlotOrderTable sDeitySlotOrderTable
    return deitySlotOrderTable[rankIndex];
#undef deitySlotOrderTable
}

typedef void (*VFnPtr)(void *);
 #define sDeitySlotBase sDeitySlotTable /* base of the 0x80-byte deity (AI truck) slot table */
 #define DEITY_SLOT_RANK 0x6C /* +0x6C: qualifying rank/placement, assigned by the compareDeitySlotsByRank sort */

#pragma cplusplus on
/* Return the magic/tag at +0x10 of the resource held by a deity (AI truck) slot (0x50434152 = "PCAR"). */
extern "C" s32 deitySlotGetResourceType(s32 slotIndex) {
    struct Dummy {
        virtual void *d0(void *);
        virtual void *d1(void *);
        virtual void *d2(void *);
    };
    Dummy *slot = (Dummy *)((u8 *)sDeitySlotTable + (slotIndex << 7));
    void *resource = slot->d2(sDeitySlotTable);
    return *(s32 *)((u8 *)resource + 0x10);
}
#pragma cplusplus reset
extern f32 lbl_8056261C;
extern f32 fn_801365C4(void *, void *);
extern double __fabs(double);
#pragma scheduling on
f32 getDeitySlotRankGap(s32 arg0, s32 arg1) {
    void *base = sDeitySlotTable;
    void *obj0 = (u8 *)base + (arg0 << 7);
    void *obj1 = (u8 *)base + (arg1 << 7);
    void *first;
    void *second;
    s32 difference;

    if (*(s32 *)((u8 *)obj0 + 8) - 1 < *(s32 *)((u8 *)obj1 + 8) - 1) {
        first = obj0;
        second = obj1;
    } else {
        first = obj1;
        second = obj0;
    }
    difference = (*(u32 *)((u8 *)first + 0x14) -
                  *(u32 *)((u8 *)second + 0x14)) -
                 ((u32)*(u32 *)((u8 *)first + 0x74) <
                  (u32)*(u32 *)((u8 *)second + 0x74));
    if (difference != 0)
        return lbl_8056261C * (f32)difference;
    {
        double magnitude = __fabs((f64)fn_801365C4(*(void **)((u8 *)second + 0x58),
                                                  *(void **)((u8 *)first + 0x58)));
        return (f32)magnitude;
    }
}
/* Return the qualifying rank/placement (slot +0x6C) of deity/AI-truck slot slotIndex. */
/* Returns the qualifying rank/placement int (slot +0x6C) of deity/AI-truck slot slotIndex. */ s32 getDeitySlotPlacement(s32 slotIndex) {
    return *(s32 *)((u8 *)sDeitySlotBase + (slotIndex << 7) + DEITY_SLOT_RANK);
}

extern f32 getEventDeadline(void);
/* Getter for the global event deadline: the time at which the currently armed scheduled event fires. */
/* Returns the deadline time of the currently armed scheduled event. */ f32 getEventDeadline(void) {
    return sDeadline;
}

extern f32 sCurrentGameTime;
extern f32 sGreenFlagDeadline;
/* Time left until the green-flag deadline: sGreenFlagDeadline - sCurrentGameTime (negative once the race has started). */ f32 getGreenFlagTimeRemaining(void) {
    register f32 currentTime = sCurrentGameTime;
    /* Time remaining until the active event's deadline (deadline - now). */
    return sGreenFlagDeadline - currentTime;
}

/* Returns the highest step counter reached so far (progress snapshot; reset by resetDeityRequestState). */ void* getMaxStepCount(void) {
    /* Returns the highest step counter reached so far (a running maximum reset
     * by resetDeityRequestState, used as a progress snapshot). */
    return sMaxStepCount;
}

#pragma cplusplus on
/* Contact-event forwarder: if the primary object exists, pass both entities' ids (+0x1EC) and the contact position/vector to its virtual handler. */ extern "C" void dispatchEntityContact(void *entityA, void *entityB, s32 pos, s32 vec) {
    /* Contact-event forwarder: if the primary object exists, read each entity's id
       (+0x1EC) and pass both ids plus the contact position/vector to its virtual
       handler. */
    Dummy_801B3084 *manager = (Dummy_801B3084 *)gPrimaryObject;
    if (manager != 0) {
        manager->func(*(s32 *)((u8 *)entityA + 0x1EC), *(s32 *)((u8 *)entityB + 0x1EC), pos, vec);
    }
}
#pragma cplusplus off
extern void Abend_Panic(const char *, s32, s32);
extern char lbl_80335BD8[];
extern void fn_801B196C(s32, s32);
#pragma dont_inline on
/* Update the deity (AI truck) in the 0x80-byte slot at slotIndex, forwarding arg1/arg2 to its position renderer. */
/* Launch path following on the deity (AI truck) slot slotIndex, forwarding stampNodes/startNode to Deity_launchPathFollow. */ void Deity_launchPathFollowByIndex(s32 slotIndex, s32 stampNodes, s32 startNode) {
    Deity_launchPathFollow((void *)((u8 *)sDeitySlotTable + (slotIndex << 7)), stampNodes, startNode);
}
#pragma dont_inline reset
/* Run one processing pass over the 0x80-byte AI-truck (deity) slot at
   `slotIndex` in the slot table based at sDeitySlotTable. */
/* Run the PCAR slot-setup pass (fn_801B196C) on the 0x80-byte deity (AI truck) slot slotIndex of sDeitySlotTable. */ void Deity_setupPcarSlot(s32 slotIndex) {
    fn_801B196C((s32)((u8 *)sDeitySlotTable + (slotIndex << 7)), (s32)sDeitySlotTable);
}

#pragma cplusplus on
extern "C" void Deity_startPathFollow(s32 recordIndex) {
    /* Start the AI truck in slot recordIndex following its route: from the route's
       circular node list pick the node whose +0x10 key (the route distance) is
       closest to the reference node's, then hand the truck's scaled position and
       that node to initPathFollower.  The trailing floats on the call are dead
       arguments of the 4-parameter callee, kept for the call's original shape. */
    void *record = (u8 *)sDeitySlotTable + (recordIndex << 7);
    void *follower = ((Dummy_801B30E0 *)record)->d5();
    void *referenceNode = *(void **)((u8 *)record + 0x40);
    void *closestNode;
    if (referenceNode != 0) {
        void *parent = *(void **)((u8 *)follower + 0x2C);
        void *firstNode;
        s32 referenceValue = *(s32 *)((u8 *)referenceNode + 0x10);
        void *currentNode = *(void **)((u8 *)parent + 0x1C);
        s32 bestDiff = 0x7FFFFFFF;
        firstNode = currentNode;
        closestNode = 0;
        do {
            s32 difference = *(s32 *)((u8 *)currentNode + 0x10) - referenceValue;
            s32 absDiff = difference < 0 ? -difference : difference;
            if (absDiff < bestDiff) {
                bestDiff = absDiff;
                closestNode = currentNode;
            }
            currentNode = *(void **)((u8 *)currentNode + 0x14);
        } while (currentNode != firstNode);
    } else {
        closestNode = 0;
    }
    {
        /* The truck's pose: scale at +0x5BC, right/up axes at +0x54/+0x58/+0x5C and
           world position at +0x94/+0x98/+0x9C. */
        void *pose = ((Dummy_801B30E0 *)record)->d6();
        f32 scale = *(f32 *)((u8 *)pose + 0x5BC);
        f32 rightX = *(f32 *)((u8 *)pose + 0x54) * scale;
        f32 rightZ = *(f32 *)((u8 *)pose + 0x5C) * scale;
        f32 upY = *(f32 *)((u8 *)pose + 0x58) * scale;
        f32 x = *(f32 *)((u8 *)pose + 0x94) + rightX;
        f32 y = *(f32 *)((u8 *)pose + 0x98) + upY;
        f32 z = *(f32 *)((u8 *)pose + 0x9C) + rightZ;
        f32 scratch[5];
        scratch[2] = x;
        scratch[3] = y;
        scratch[4] = z;
        scratch[0] = x;
        scratch[1] = z;
        ((void (*)(void *, f32 *, s32, void *, f32, f32, f32, f32, f32, f32))initPathFollower)(
            follower, scratch, 0, closestNode, rightZ, y, upY, x, rightX, scale);
    }
}
#pragma cplusplus off

#pragma push
#pragma processor 750
/* Log deity-stuff qualify info for entryIndex and store id/float into the entry table at sDeitySlotTable. */
/* Log deity-stuff qualify info for entryIndex, then record id/qualifyValue into that 0x80-byte slot of sDeitySlotTable. */ void logDeityStuffQualifyInfo(s32 slotIndex, s32 stuffId, f32 qualify) {
    ((void (*)(const char *, ...))Abend_Panic)(lbl_80335BD8, slotIndex, stuffId, qualify);
    *(s32 *)((u8 *)sDeitySlotTable + (slotIndex << 7) + 0x6C) = stuffId;
    *(f32 *)((u8 *)sDeitySlotTable + (slotIndex << 7) + 0x24) = qualify;
}
#pragma pop
/* Constant-false predicate stub of the deity unit; reached through a dispatch table. */
s32 alwaysFalseDeityStub(void) { return 0; }

/* No operation. */
/* Unreferenced empty stub (single blr) in the deity unit, between alwaysFalseDeityStub and getDeityRequestFlagAt2C; a reserved dispatch-table slot with no callers. */ void noopStub801B3284(void) {

}

/* Return the deity request object's flag byte at +0x2C (cleared by resetDeityRequestState). */
u8 getDeityRequestFlagAt2C(void *object) { return *(u8 *)((u8 *)object + 0x2C); }

u32 alwaysTrueStubG(void) {
    /* Constant predicate stub that always reports true (1), reached through a dispatch table. */
    return 1;
}

/* No operation. */
/* Empty placeholder in the Deity request module; no callers found. */ void noopDeityStub(void) {

}
#pragma cplusplus on
struct D801B0C78 { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); virtual void g(); virtual void *h(); virtual void *i(); };
#pragma cplusplus off
