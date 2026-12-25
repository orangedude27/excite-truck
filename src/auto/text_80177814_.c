#include <types.h>
#include <string.h>
#pragma ppc_psq_save off
extern void *sRecordPlayerCount;
extern char gGlobalModeFlagPrevFrame;
extern char menuHoldsGamePrevFrame;
extern int gameStateBlock;
extern int activeCarCount;
#include <revolution/MTX/vec.h>
extern int gRotationSweepIndex;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern unsigned char menuHoldsGameFlag;
extern int lbl_80430870[];
extern int sRacerObjectTable[];
extern int lbl_804305A0[];
extern int registeredObjects[];

extern long getCountdownWholeUnits(long *);
extern float animLerpScale;
void fn_80179EE8(void*, unsigned int);
void fn_80128668(void*);
extern unsigned char fourCCScratch;
extern long operatorNew(long, void *);
extern long constructNetCar(void);
extern unsigned char netCarClassName;
void setTerrainWeight(int arg0, float arg1);
void setTerrainWeightAlt(int arg0, float arg1);
extern float lbl_804305D4[];
extern float lbl_80430700[];
extern float lbl_80561B48;
void centerControllerSteering(int arg0);
extern int gSoundInitState;
extern unsigned char physicsReadyFlag;
int isReplayPlayback(void);
extern int cameraSetWantedSubject(int, int);
int isFrameLimitReached(void);
extern void *activeObjectList[];
extern void **registeredElements;
extern int registeredElementCount;
extern int activeObjectCount;
extern int raceStepCount;
extern unsigned char gPendingTuningReset;
__declspec(section ".data") extern long lbl_80331938;
__declspec(section ".data") extern long phobStaticClassName;
extern void constructWheelPhob(void *);
extern void MemorySoundArchiveCtor(void);
extern void applyVehicleTuning(void);
int KERNEL_GetTimeMs(void);
extern int lbl_8055E464;
#pragma push
#pragma scheduling 603
void fn_80177814(int * __restrict arg0)
{
  arg0[0] = (KERNEL_GetTimeMs() + lbl_8055E464) % 30000;
  lbl_8055E464 += 0x9947;
  arg0[1] = (lbl_8055E464 + KERNEL_GetTimeMs()) % 30000;
  lbl_8055E464 += 0x2F1CD;
}
#pragma pop
void rebuildActiveObjectList(void);

#pragma dont_inline on
#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void rebuildActiveObjectList(void) {
    /* Rebuild the compact array of active objects: scan the global object list,
       keeping an entry only when both of its virtual enable checks pass, and
       store survivors in activeObjectList with their count in activeObjectCount. */
    activeObjectCount = 0;
    struct Obj {
        virtual int v0();
        virtual int v1();
        virtual int v2();
        virtual int v3();
        virtual int v4();
        virtual int v5();
        virtual int v6();
        virtual int v7();
        virtual int v8();
        virtual int v9();
        virtual int v10();
        virtual int v11();
        virtual int v12();
        virtual int v13();
        virtual int isValid(); /* vtable slot 0x40: object has work to do this frame */
        virtual int v15();     /* vtable slot 0x44: enable check, run before isValid */
        virtual int v16();
        virtual int v17();
    };
    void **activeList = &activeObjectList[0];
    int slotOffset = 0;
    int listIndex = 0;
    Obj *obj;
    for (; listIndex < registeredElementCount; slotOffset += 4, listIndex++) {
        obj = (Obj *)*(void **)((char *)registeredElements + slotOffset);
        if (obj->v15() != 0 && obj->isValid() != 0) {
            activeList[activeObjectCount++] = (void *)obj;
        }
    }
}
#pragma dont_inline off
#pragma cplusplus off
/* Constant "return false" predicate, paired with alwaysTrueBoolStub (always true);
 * serves as a default boolean callback. */
/* Default boolean callback stub that always returns false (paired with alwaysTrueBoolStub). */ long alwaysFalseBoolStub(void) {
    return 0;
}

/* Constant "return true" predicate, paired with alwaysFalseBoolStub (always false);
 * serves as a default boolean callback. */
/* Default boolean callback stub that always returns true (paired with the always-false stub alwaysFalseBoolStub). */ long alwaysTrueBoolStub(void) {
    return 1;
}

#pragma push
#pragma scheduling invalid_target
#pragma processor 750
#pragma use_lmw_stmw off
/* Zero-initialize the four parallel 75-entry weight tables: lbl_80430700 and
   lbl_804305D4 directly, terrainWeights / terrainWeightsAlt via the setters. */
/* Zeroes all four 75-entry terrain weight tables: the two weight arrays directly and the ground/height layer tables through their setters. */ void resetTerrainWeights(void) {
    float zeroWeight = 0.0f;
    float *groundWeights = &lbl_80430700[0];
    float *heightWeights = &lbl_804305D4[0];
    int i;
    for (i = 0; i < 0x4b; i++) {
        *groundWeights = zeroWeight;
        *heightWeights = zeroWeight;
        setTerrainWeight(i, zeroWeight);
        setTerrainWeightAlt(i, lbl_80561B48);
        groundWeights++;
        heightWeights++;
    }
}
#pragma pop

#pragma dont_inline on
void centerAllControllerSteering(void) {
    int controller;

    /* Center the steering value of each of the four controllers. */
    controller = 0;
    do {
        centerControllerSteering(controller);
        controller += 1;
    } while (controller < 4);
}

/* Consume one pending sound-init request: drop state 2 while replay playback is active, on state 1 center the controller steering once and mark the module ready, on state 2 clear the ready flag, then return to idle. */
void updateSoundInitState(void) {
    if (gSoundInitState == 2 && isReplayPlayback() != 0 && isFrameLimitReached() != 0) {
        gSoundInitState = 0;
    }
    switch (gSoundInitState) {
    case 1:
        if (physicsReadyFlag == 0) {
            centerAllControllerSteering();
        }
        physicsReadyFlag = 1;
        break;
    case 2:
        physicsReadyFlag = 0;
        break;
    default:
        break;
    }
    gSoundInitState = 0;
}

void expireReplayHistory(int forceShift, int mode) {
    /* Drop the oldest record of the 8-slot timed replay history when it has
     * aged out, is timestamped in the future, or a forced shift is requested
     * while the last slot is still occupied. */
    typedef struct { unsigned char b[0x100]; } Bytes;
    typedef struct { Bytes data; float time; int value; } Entry;
    extern Entry lbl_80433880[8];
    extern float lbl_80561B4C;
    extern float sCurrentGameTime;
    int slot;

    if ((signed char)lbl_80433880[0].data.b[0] == 0) return;
    if (sCurrentGameTime > lbl_80561B4C + lbl_80433880[0].time || sCurrentGameTime < lbl_80433880[0].time
        || (forceShift != 0 && (signed char)lbl_80433880[7].data.b[0] != 0)) {
        for (slot = 0; slot < 7; slot++) {
            lbl_80433880[slot].data = lbl_80433880[slot + 1].data;
            lbl_80433880[slot].time = lbl_80433880[slot + 1].time;
            lbl_80433880[slot].value = lbl_80433880[slot + 1].value;
        }
        memset(&lbl_80433880[7], 0, sizeof(Entry));
    }
}

#pragma dont_inline off

#pragma cplusplus on
extern "C" void refreshNextObjectBasis(void) {
    /* Per-frame sweep step: take the next registered object and re-orthonormalize
       its basis -- forward (+0x3C) and right (+0x54) are crossed into up (+0x48),
       forward and up are normalized, and right is rebuilt from forward x up. */
    class RotationObject {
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
        virtual int isValid();
    };
    int sweepIndex = gRotationSweepIndex;
    RotationObject *object;
    Vec right;
    Vec up;
    Vec forward;
    float forwardX, forwardY, forwardZ, rightX, rightY, rightZ;
    if (sweepIndex >= registeredElementCount) { sweepIndex = 0; gRotationSweepIndex = 0; }
    object = (RotationObject *)registeredElements[sweepIndex];
    if (object != 0 && object->isValid() != 0) {
        forwardZ = *(float *)((char *)object + 0x44);
        forwardY = *(float *)((char *)object + 0x40);
        forwardX = *(float *)((char *)object + 0x3C);
        forward.x = forwardX; forward.y = forwardY; forward.z = forwardZ;
        rightZ = *(float *)((char *)object + 0x5C);
        rightY = *(float *)((char *)object + 0x58);
        rightX = *(float *)((char *)object + 0x54);
        right.x = rightX; right.y = rightY; right.z = rightZ;
        PSVECCrossProduct(&right, &forward, &up);
        PSVECNormalize(&forward, &forward);
        PSVECNormalize(&up, &up);
        PSVECCrossProduct(&forward, &up, &right);
        *(float *)((char *)object + 0x3C) = forward.x;
        *(float *)((char *)object + 0x40) = forward.y;
        *(float *)((char *)object + 0x44) = forward.z;
        *(float *)((char *)object + 0x48) = up.x;
        *(float *)((char *)object + 0x4C) = up.y;
        *(float *)((char *)object + 0x50) = up.z;
        *(float *)((char *)object + 0x54) = right.x;
        *(float *)((char *)object + 0x58) = right.y;
        *(float *)((char *)object + 0x5C) = right.z;
    }
    gRotationSweepIndex++;
}

#pragma cplusplus on
extern "C" int isReplayMode(void);
extern "C" void emitFenceRopeMeshEventsThunk(void);
extern "C" void updateVehiclePhysics(void);
extern "C" void notifyCallbackObjects(void);
extern "C" void noopAudioUpdate(void**, int);
extern "C" void updateReplayAudio(void**, int);
#pragma scheduling invalid_target
extern "C" void updateSoundAndEffects(void) {
    /* Per-frame sound/effect update: in normal mode run the EFX/vehicle/callback helpers
       (emitFenceRopeMeshEventsThunk/updateVehiclePhysics/notifyCallbackObjects), call each active object's pre-audio hook
       (vtable+0x1c), run the audio update (empty noopAudioUpdate normally, updateReplayAudio
       during replay), then call each active object's post-audio hook (vtable+0x20). */
    class ActiveObject {
    public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void preAudio(); virtual void postAudio();
    };
    int index;
    ActiveObject **object;
    if (isReplayMode() == 0) {
        emitFenceRopeMeshEventsThunk();
        updateVehiclePhysics();
        notifyCallbackObjects();
        object = (ActiveObject **)activeObjectList;
        for (index = 0; index < activeObjectCount; object++, index++) {
            (*object)->preAudio();
        }
        noopAudioUpdate(registeredElements, registeredElementCount);
    } else {
        updateReplayAudio(registeredElements, registeredElementCount);
    }
    object = (ActiveObject **)activeObjectList;
    for (index = 0; index < activeObjectCount; object++, index++) {
        (*object)->postAudio();
    }
}
#pragma scheduling on

#pragma cplusplus off
#pragma dont_inline on
/* If the pending player reset flag is set, run reset handling for each active player slot (0-7) and clear the flag. */
/* If a tuning reset is pending (gPendingTuningReset), re-apply vehicle tuning for every active player slot 0-7 and clear the flag. */ void applyPendingTuningReset(void) {
    int carIndex;
    if (gPendingTuningReset != 0) {
        for (carIndex = 0; carIndex < 8; carIndex++) {
            if (getRegisteredObject(carIndex) != 0) {
                applyVehicleTuning();
            }
        }
        gPendingTuningReset = 0;
    }
}
#pragma dont_inline off

void stepPhysicsFade(void);
void setGameFrameCount(int);
void fn_8026C014(int);
void expireReplayHistory(int, int);
void updateAllPhysicsListeners(void);
int isTileCaptureActive(void);
void stepEmptySubsystemHook(void);
void noopPostDeityUpdateHook(void);
void updateGreenFlag(void);
void updateAllJumpCamSlots(void);
void updateDamageCarInfoTable(void);
void reportSoeventSpawns(void);
void musicPreRaceUpdate(void);
void updatePopupSoundState(void);
void flushPendingGroundEntriesThunk(void);
int isReplayMode(void);
void DispatchAlarmEvents(void);
int isDebugModeEnabled(void);
void updateArenaEventMode(void);
void fn_801C4CE8(void);
void onActionSequenceAlarm(void);
void updateAIProximity(void);
void updateProxer(void);
void refreshNextObjectBasis(void);
void applyPendingTuningReset(void);
void physDriverUpdate(float);
void rebuildActiveObjectList(void);
void fn_801E22D0(void *, int);
void updateSoundAndEffects(void);
void advanceWeatherSounds(void);
void applyPendingDeityUpdates(void);
void tickSoundFrameCounter(void);
void setMorphAudioWeight(int, float);
double sin(double);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_80177F40(void)
{
  extern void *lbl_8055E458;
  extern unsigned char gGlobalModeFlag;
  extern int lbl_8055A300;
  extern long gFrameCount;
  extern float sCurrentGameTime;
  extern int gExtImpTabCount;
  extern float lbl_80561B50;
  extern float lbl_80561B54;
  extern float lbl_80561B58;
  extern float lbl_80561B5C;
  int other;
  unsigned char saved;
  char *base = (char *) sRacerObjectTable;
  float *dst;
  unsigned active;
  unsigned char flag;
  float *src;
  int i;
  int __repair_phase_i;
  stepPhysicsFade();
  updateSoundInitState();
  {
    int f = physicsReadyFlag;
    f = (-f | f) >> 31;
    lbl_8055E458 = (void *) ((((int) lbl_8055E458) + 1) & ~f);
  }
  fn_8026C014(1);
  gGlobalModeFlagPrevFrame = gGlobalModeFlag;
  menuHoldsGamePrevFrame = menuHoldsGameFlag;
  expireReplayHistory(0, gGlobalModeFlag);
  saved = physicsReadyFlag;
  active = isTileCaptureActive();
  if (active != 0)
  {
    physicsReadyFlag = 1;
  }
  flag = physicsReadyFlag;
  *((int *) (base + 0x2E0)) = 0;
  stepEmptySubsystemHook();
  updateGreenFlag();
  updateAllJumpCamSlots();
  updateDamageCarInfoTable();
  reportSoeventSpawns();
  musicPreRaceUpdate();
  updatePopupSoundState();
  if (flag)
  {
    flushPendingGroundEntriesThunk();
  }
  other = isReplayMode();
  if ((other != 0) || (flag == 0))
  {
    int off;
    int zero;
    int cur;
    float *dst;
    float *src;
    int i;
    int __repair_phase_i;
    float scale = 59.94f;
    dst = (float *) (base + 0x170);
    src = (float *) (base + 0x44);
    for (i = 0; i < 0x4B; i++)
    {
      setTerrainWeightAlt(i, scale * ((*src) - (*dst)));
      *dst = *src;
      dst++;
      src++;
    }

    cur = lbl_8055A300;
    if ((cur >= 0) && (cur < 0x4B))
    {
      float s = (float) sin((sCurrentGameTime * lbl_80561B58) * lbl_80561B54);
      setMorphAudioWeight(cur, lbl_80561B5C + (lbl_80561B5C * s));
    }
    DispatchAlarmEvents();
    if (isDebugModeEnabled() == 0)
    {
      updateArenaEventMode();
    }
    fn_801C4CE8();
    onActionSequenceAlarm();
    flushPendingGroundEntriesThunk();
    if (other == 0)
    {
      if (isDebugModeEnabled() == 0)
      {
        updateAIProximity();
      }
    }
    else
    {
      updateProxer();
    }
    refreshNextObjectBasis();
    *((int *) (base + 0x22E8)) = 0;
    applyPendingTuningReset();
    physDriverUpdate(animLerpScale);
    rebuildActiveObjectList();
    if (!other)
    {
      fn_801E22D0(base + 0x3B30, activeObjectCount);
    }
    updateSoundAndEffects();
    __repair_phase_i = 0;
    off = 0;
    zero = 0;
    while (registeredElementCount > __repair_phase_i)
    {
      void **obj = *((void ***) (((char *) registeredElements) + off));
      char *r = ((char *(*)(void **)) (*((char ***) obj))[0x3C / 4])(obj);
      if (r != 0)
      {
        *((int *) (r + 0x1E4)) = zero;
      }
      off += 4;
      __repair_phase_i++;
    }

    gExtImpTabCount = 0;
    advanceWeatherSounds();
  }
  else
  {
    physDriverUpdate(animLerpScale);
  }
  applyPendingDeityUpdates();
  noopPostDeityUpdateHook();
  if (flag == 0)
  {
    updateAllPhysicsListeners();
    setGameFrameCount(gFrameCount + 1);
  }
  tickSoundFrameCounter();
  if (active != 0)
  {
    physicsReadyFlag = saved;
  }
}
#pragma pop
extern char sMessagePool[];
#pragma dont_inline off
/* Constant getter in the game/mode code: always returns 0. */
/* Constant-0 getter stub, the zero-returning counterpart of alwaysTrueBoolStub. */ long alwaysZeroBoolStub(void) { return 0; }

#pragma scheduling invalid_target
int isSpecialGameMode(int modeId) {
    /* True when the game/mode id is one of the special modes 19, 21, 24, 26 or 31. */
    switch (modeId - 19) {
    case 0:  /* mode 19 */
    case 2:  /* mode 21 */
    case 5:  /* mode 24 */
    case 7:  /* mode 26 */
    case 12: /* mode 31 */
        return 1;
    default:
        return 0;
    }
}
#pragma scheduling on
/* Stores a 32-bit four-character code in the shared fourCCScratch buffer, byte-swaps it in place so it reads in order as a C string, and returns the buffer. */ unsigned char *fourCCToString(long code) {
    /* Store a 32-bit four-character code in the static scratch buffer and
     * reverse its four bytes in place so it reads in order as a string. */
    volatile unsigned char *buf = &fourCCScratch;
    int b2, b0, b1, b3;
    *(volatile long *)buf = code;
    b0 = buf[0];
    b3 = buf[3];
    b1 = buf[1];
    b2 = buf[2];
    buf[0] = b3;
    buf[3] = b0;
    buf[1] = b2;
    buf[2] = b1;
    return (unsigned char *)buf;
}
#pragma dont_inline off

/* Allocate the 0x2780-byte NetCar object from the "NetCar" heap; the fresh allocation reaches constructNetCar in r3. */ void createNetCar(void) {
    /* Log a "NetCar" debug event (id 0x2780) via the ring buffer; if accepted, construct the NetCar task object. */
    if (operatorNew(0x2780, &netCarClassName) != 0)
        constructNetCar();
}

#pragma scheduling on
/* Allocate the 0xD0-byte "PhobStatic" MemorySoundArchive and construct it.
   The freshly allocated object reaches the MemorySoundArchiveCtor constructor in r3. */
/* Allocate the 0xD0-byte MemorySoundArchive tagged "PhobStatic" and run its constructor on the fresh object (the allocation result reaches MemorySoundArchiveCtor in r3). */ void createPhobStaticSoundArchive(void) {
    if (operatorNew(0xD0, &phobStaticClassName) != 0) {
        MemorySoundArchiveCtor();
    }
}
#pragma scheduling on
/* Allocate the 0x1FC-byte "WheelPhob" DisposeCallbackManager and construct it
   through constructWheelPhob (the new object stays in r3 for the constructor call). */
/* Allocate a 0x1FC-byte WheelPhob and construct it (does nothing if allocation fails). */ void WheelPhob_create(void) {
    void *wheelPhob = (void *)operatorNew(0x1FC, &lbl_80331938);
    if (wheelPhob != 0) {
        constructWheelPhob(wheelPhob);
    }
}
extern char mutablePhobClassName[];
extern char mutablePhobVtable[];
void *constructPhob(void *);
#pragma scheduling invalid_target
/* Creates a new MutablePhob (a movable phob physics body): allocates its 0x29C
 * bytes from the heap under the tag "MutablePhob", runs the Phob constructor
 * over the storage and installs the MutablePhob vtable. Returns the new object,
 * or 0 if the allocation failed. */
void *createMutablePhob(void) {
    struct MutablePhob {
        void *vtable;
    };
    struct MutablePhob *object =
        (struct MutablePhob *)operatorNew(0x29C, (void *)&mutablePhobClassName[0]);
    if (object != 0) {
        constructPhob((void *)object);   /* Phob constructor: base state and vtable */
        object->vtable = &mutablePhobVtable[0];
    }
    return (void *)object;
}
#pragma scheduling on

#pragma scheduling on
/* nw4hbm::snd::MemorySoundArchive scalar-deleting destructor: runs the base
 * destructor (fn_80179EE8 with shouldFree=0) and, if deleteFlags > 0, frees
 * the object storage (fn_80128668). Returns this. */
long __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_8017831C(long this_, long deleteFlags) {
    if (this_ != 0) {
        fn_80179EE8((void*)this_, 0);
        if (deleteFlags > 0) {
            fn_80128668((void*)this_);
        }
    }
    return this_;
}

extern char objectProviderTable[];
#pragma dont_inline on
/* Look up a provider by its four-character id in the table at objectProviderTable,
   an array of 0xC-byte records (id, reserved, create callback) terminated by a
   zero id.  Returns the matching record, or NULL when none matches. */
/* Look up an object-provider record by four-character id (e.g. "CAR ", "PCAR") in the zero-terminated objectProviderTable of 0xC-byte records (id, reserved, create callback); returns the record or NULL. */ char *findObjectProvider(long fourcc) {
    char *entry = objectProviderTable;
    int entryId;

    while ((entryId = *(int *)entry) != 0) {
        if ((unsigned long)entryId == (unsigned long)fourcc) {
            return entry;
        }
        entry += 0xC;
    }
    return NULL;
}

#pragma cplusplus on
extern "C" void *currentModeObject;
extern "C" void setObjectBlockSize(void *, int);
extern "C" long Abend_Panic(const char *, long, ...);
#pragma cplusplus on
#pragma cplusplus on
/* Create a stream-loaded game object from a serialized data block: look up the
 * provider registered for the four-character id at the head of the block, call
 * its factory, record the block size on the new object and invoke its
 * block-reading virtual method; panic with a formatted error if no provider or
 * factory exists, or creation fails. */
extern "C" void **createStreamObject(int *dataBlock, int blockSize) {
    struct Provider {
        int id;                    /* four-character code this provider handles */
        int reserved;
        void **(*create)(void);   /* factory for the new object, or 0 */
    };
    struct Handler {
        virtual void run(int *);  /* reads the object's data block */
    };
    struct Provider *provider;
    char *errorMessages;
    void **object;
    object = 0;
    errorMessages = sMessagePool;
    currentModeObject = dataBlock;
    provider = (struct Provider *)findObjectProvider(*dataBlock);
    if (provider != 0) {
        if (provider->create != 0) {
            object = provider->create();
            if (object != 0) {
                setObjectBlockSize(object, blockSize);
                ((struct Handler *)object)->run(dataBlock);
            } else {
                Abend_Panic(errorMessages + 0xF4, (long)fourCCToString(*dataBlock));
            }
        } else {
            Abend_Panic(errorMessages + 0x110, (long)fourCCToString(*dataBlock));
        }
    } else {
        Abend_Panic(errorMessages + 0x134, (long)fourCCToString(*dataBlock));
    }
    currentModeObject = 0;
    return object;
}
#pragma cplusplus off

#pragma dont_inline off

extern int raycastCollisionWorld(void *, void *, void *, int, void *, void *, void *, int, int);
/* Raycast from rayStart toward rayEnd through the collision world: hitPosition receives the
   hit point, *surfaceValue the surface value and *hitObject the object that was hit; shapeContext
   is handed to each shape's ray test (callers pass their normal output buffer), filter is an
   optional value filter. The active object list is used as the fallback collidable set. */
int collisionRaycast(void *rayStart, void *rayEnd, void *hitPosition, int shapeContext, void *surfaceValue, void *hitObject, int filter) {
    return raycastCollisionWorld(rayStart, rayEnd, hitPosition, shapeContext, surfaceValue, hitObject, &activeObjectList[0], activeObjectCount, filter);
}

extern float lbl_80561B64;
#pragma scheduling invalid_target
/* Cast a ray straight down from a world position to the ground 1000 units below; on a hit return the ground height and optionally copy the surface normal and value. */ s32 raycastGroundDown(const Vec *position, f32 *outHeight, Vec *outNormal, s32 *outValue, s32 filter) {
    /* Cast a ray straight down from a world position to the ground 1000 units below;
       on a hit, return the ground height and optionally the surface normal and value. */
    Vec rayEnd;
    Vec hitPos;
    Vec hitNormal;
    s32 surfaceValue;
    s32 hitObject;
    f32 endY = position->y - 1000.0f;
    f32 endZ = position->z;
    rayEnd.z = endZ;
    rayEnd.x = position->x;
    rayEnd.y = endY;
    if (((s32 (*)(Vec *, Vec *, Vec *, Vec *, s32 *, s32 *, s32))collisionRaycast)((Vec *)position, &rayEnd, &hitPos, &hitNormal, &surfaceValue, &hitObject, filter)) {
        *outHeight = hitPos.y;
        if ((u32)outNormal != 0) {
            outNormal->x = hitNormal.x;
            outNormal->y = hitNormal.y;
            outNormal->z = hitNormal.z;
        }
        if (outValue != 0) {
            *outValue = surfaceValue;
        }
        return 1;
    }
    return 0;
}
#pragma push
#pragma cplusplus on
extern "C" void noopPostRegisterHook(void *);
/* Appends the object to registeredElements/registeredElementCount, then runs the empty post-register hook noopPostRegisterHook if its slot-0x40 isValid() reports true */ extern "C" void addRegisteredObject(void *object) {
    /* Append the object to the global registered-object list (registeredElements / registeredElementCount),
     * then, if its slot-0x40 isValid() virtual reports true, run its post-register hook. */
    struct RegisteredObject {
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
        virtual int isValid();
    };
    registeredElements[registeredElementCount++] = object;
    if (((RegisteredObject *)object)->isValid() != 0) {
        noopPostRegisterHook(object);
    }
}
#pragma pop
#define FOURCC_CAR  0x43415220 /* 'CAR ' */
#define FOURCC_PCAR 0x50434152 /* 'PCAR' */
#define FOURCC_ACAR 0x41434152 /* 'ACAR' */
#define FOURCC_NCAR 0x4e434152 /* 'NCAR' */
#define FOURCC_OBST 0x4f425354 /* 'OBST' */
/* Classifies a sound archive/header buffer: returns 0 for known archive magics
 * (CAR, PCAR, ACAR, NCAR), 2 for an OBST header with field 0x50 == 0x14, else 1. */
/* Classify a sound-archive header buffer: 0 for known car-archive magics (CAR/PCAR/ACAR/NCAR), 2 for an OBST header with field +0x50 == 0x14, else 1. */ int classifyHeader(void *header) {
    int isKnownArchive = 0;
    unsigned int magic = *(unsigned int *)header;
    if (magic == FOURCC_CAR || magic == FOURCC_PCAR ||
        magic == FOURCC_ACAR || magic == FOURCC_NCAR) {
        isKnownArchive = 1;
    }
    if (isKnownArchive != 0) return 0;
    if (magic == FOURCC_OBST && *(int *)((char *)header + 0x50) == 0x14) return 2;
    return 1;
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling on
#pragma dont_inline on
int loadStreamObjectOfType(void *stream, void **outObject, int expectedType) {
    /* Reads the next record of a resource stream: the 4-byte size (negative at end
     * of stream, when 0 is returned), then the 8-byte block header and the whole
     * data block.  If the header's class (classifyHeader) equals expectedType, the
     * block becomes a stream object via createStreamObject, else *outObject is 0;
     * returns 1 when a record was consumed. */
    int dataSize;
    void *buffer;
    int savedPos;
    void *loadedObj;

    buffer = 0;
    MemStreamPtr_readWord(stream, &dataSize);
    if (dataSize < 0) {
        return 0;
    }

    savedPos = MemStreamPtr_tell(stream);
    MemStreamPtr_getPointer(stream, &buffer, 8);
    MemStreamPtr_seek(stream, savedPos);
    MemStreamPtr_getPointer(stream, &buffer, ((int *)buffer)[1]);

    if (expectedType == classifyHeader(buffer)) {
        loadedObj = createStreamObject(buffer, dataSize);
    } else {
        loadedObj = 0;
    }

    *outObject = loadedObj;
    return 1;
}
#pragma pop

/* Append a one-byte tag and a payload to an EFX event-log buffer if there is room; returns the record offset, or the buffer pointer when full. */ long appendTaggedRecord(long *eventLog, long tag, long data, long length, long reservedEventType) {
    /* Append a tagged payload to a growable buffer if there is space. */
    if ((unsigned long)(length + *eventLog + 1) < 0x1000) {
        long recordOffset;
        *(unsigned char *)((char *)eventLog + *eventLog + 4) = tag;
        memcpy((char *)eventLog + *eventLog + 5, (void *)data, length);
        recordOffset = length + *eventLog;
        *eventLog = recordOffset + 1;
        return recordOffset;
    }
    return (long)eventLog;
}

#pragma push
#pragma processor 750
int fn_801787B4(void *arg0)
{
    extern int isProfileOptionSet(void);
    extern int checkScriptedMovieGate(void);
    extern int isCscriptMovieActive(void);
    extern int getGameFlowState(void);
    extern float getGlobalTimeScale(void);
    extern void KERNEL_WaitMilliseconds(int);
    extern void Abend_Log(const char *, ...);
    extern int gameLoopWantsRestart(void);
    extern u64 KERNEL_GetTimeUs(void);
    extern s64 getCountdownRemainingUs(s32 *);
    extern s32 gFrameCount;
    extern s32 s_optionFlags;
    extern float lbl_80561B5C;
    extern float lbl_80561B68;
    extern float animLerpBase;
    extern float animLerpFraction;
    extern double lbl_80561B70;
    char *tbl = sMessagePool;
    s32 result;
    s32 *p = (s32 *)arg0;
    s32 r28;
    float f31;
    s64 now;
    s32 delta;
    s32 w;
    float scale;
    float var;
    s32 vi;
    s32 ip;
    s32 flag;
    s32 state;
    s32 c;
    s64 t;
    if (isProfileOptionSet() != 0) {
        return 1;
    }
    if (checkScriptedMovieGate() != 0) {
        return 10;
    }
    if (isCscriptMovieActive() != 0) {
        return 1;
    }
    if (getGameFlowState() == 2) {
        float limit;
        f31 = getGlobalTimeScale();
        now = KERNEL_GetTimeUs();
        delta = (s32)(now - *(s64 *)(p + 6));
        delta = delta > 0 ? delta : 0;
        w = delta < 0xC350 ? delta : 0xC350;
        scale = lbl_80561B68;
        limit = lbl_80561B48;
        scale *= f31;
        p[7] = (s32)now;
        p[6] = (s32)(now >> 32);
        if (scale < limit) {
            var = scale - lbl_80561B5C;
        } else {
            var = lbl_80561B5C + scale;
        }
        vi = (s32)var;
        if (physicsReadyFlag == 0) {
            animLerpFraction += (float)w / (float)(vi < 1 ? 1 : vi);
        }
        ip = (s32)animLerpFraction;
        animLerpFraction -= (float)ip;
        *((u8 *)p + 0x14) = 1;
        return physicsReadyFlag ? 1 : ip;
    }
    animLerpFraction = animLerpBase;
    flag = ((s_optionFlags & 1) != 0 && (s_optionFlags & 0x600) != 0) ? 1 : 0;
    if (flag != 0) {
        *((u8 *)p + 0x14) = 1;
        return 3;
    }
    result = 1;
    state = getGameFlowState();
    r28 = 1;
    if (physicsReadyFlag == 0 && state == 1) {
        r28 = 0;
    }
    if (state == 0) {
        result = 10;
        if ((u8)gFrameCount < 0x80 && (u8)(gFrameCount - 10) > 0x80) {
            KERNEL_WaitMilliseconds(0x14);
        }
    }
    if (r28 == 0) {
        if (*((u8 *)p + 0x14) != 0) {
            p[0] = gFrameCount;
            t = KERNEL_GetTimeUs();
            *((u8 *)p + 0x14) = 0;
            *(s64 *)(p + 2) = (t + 0x2000) & ~(s64)0x3FFF;
        } else {
            result = ((s32)getCountdownRemainingUs(p) + 0x2095) / 16683;
            if (isReplayMode() != 0) {
                if ((result < 0 ? -result : result) > 10) {
                    *((u8 *)p + 0x14) = 1;
                }
                c = result > 0 ? result : 0;
                result = c < 4 ? c : 4;
            } else if (gameLoopWantsRestart() != 0) {
                if (result > 12) {
                    result = 12;
                }
            } else {
                if (result > 8) {
                    *((u8 *)p + 0x14) = 1;
                }
                if (result < -8) {
                    if (result < -16) {
                        s64 t2;
                        s64 t3;
                        Abend_Log(tbl + 0x14C, result);
                        t2 = getCountdownRemainingUs(p);
                        Abend_Log(tbl + 0x178, (s32)t2, (s32)(t2 >> 32), (s32)t2);
                        {
                            u32 diff = gFrameCount - p[0];
                            s64 sum = (s64)(s32)diff * 0x412B + *(s64 *)(p + 2);
                            Abend_Log(tbl + 0x19C, (s32)diff * 0x412B, (s32)(sum >> 32), (s32)sum);
                        }
                        t3 = KERNEL_GetTimeUs();
                        Abend_Log(tbl + 0x1C0, (s32)t3, (s32)(t3 >> 32), (s32)t3);
                    }
                    *((u8 *)p + 0x14) = 1;
                }
                c = result > 0 ? result : 0;
                result = c < 8 ? c : 8;
            }
        }
    } else {
        *((u8 *)p + 0x14) = 1;
    }
    return result;
}
extern void DBPrintf_80179758(const char *fmt, ...);
extern s32 gFrameCount;
extern u64 KERNEL_GetTimeUs(void);
extern s64 __div2i(s64, s64);
extern u8 lbl_804305C0[];
#pragma dont_inline on
/* Compute remaining time (ticks/units) from an entry's base time and offset against the current timer. */
/* Countdown remaining microseconds: now minus the entry's projected time (start us + frames since start * 16683 us/frame). */ s64 getCountdownRemainingUs(s32 *entry) {
    s32 framesSinceStart = gFrameCount - entry[0];
    s64 projectedNowUs = *(s64 *)&entry[2] + (s64)framesSinceStart * 0x412b;
    return KERNEL_GetTimeUs() - projectedNowUs;
}
/* Convert a countdown entry's remaining microseconds (see getCountdownRemainingUs) into whole 16683-us frame units. */ s32 getCountdownWholeUnits(s32 *countdownEntry) {
    /* Convert an entry's remaining tick count into whole time units:
     * getCountdownRemainingUs returns ticks, and 0x412b ticks make one unit. */
    s64 remainingTicks = getCountdownRemainingUs(countdownEntry);
    return (s32)__div2i(remainingTicks, 0x412b);
}

/* Replay command handler for opcode 9: log the command's embedded text (debug builds), then report the 4-byte header plus the u16 length at +0 as the bytes consumed. */ s32 handleReplayTextCommand(void *command) {
    /* Debug callback: print the entry's label string (+4) and return its u16 id (+0) plus four. */
    DBPrintf_80179758((char *)command + 4);
    return *(u16 *)command + 4;
}

#pragma dont_inline off
/* Empty stub. */
/* Unreferenced empty stub (single blr) between the replay command handlers and the audio studio getter; sibling stub at 0x80178C8C. */ void noopStub80178C88(void) {
}

/* Empty stub. */
/* Reserved no-op stub (a bare blr) that closes the module's countdown/sound helper block, right after its twin noopStub80178C88 and before the audio replay-parameter getter __AXGetStudio_80178C90; no decompiled code references it. */ void noopReservedStubB(void) {

}

/* Return a pointer to the static 20-byte audio replay-parameter scratch block
   (two ints followed by three floats) written by audioBlendReplayParams during sound replay. */
void *__AXGetStudio_80178C90(void) {
    return lbl_804305C0;
}

extern void *gSessionOwner;
/* Return the session/scene Owner singleton pointer held in gSessionOwner
 * (destroyed during global teardown). */
/* Returns the session/scene Owner singleton pointer (gSessionOwner), destroyed during global teardown. */ void* getSessionOwner(void) {
    return gSessionOwner;
}

extern void *gActiveRacerCount;
/* Return the cached global active-racer count held in gActiveRacerCount (mirrored from raceCarCount into the session state's +0x394 field). */
void* getActiveRacerCount(void) {
    return gActiveRacerCount;
}

#pragma use_lmw_stmw off
/* Swap two cars: repoint any of the four camera subjects that track either car, then exchange the cars' type (+0x1F0), +0x10 field and attached subobject (+0x270C) and refresh each car's entry in the car manager. */ void swapCarStatePairTmp(void *carA, void *carB)
{
  /* Swap two cars: repoint any of the four camera subjects that track either car,
   * then exchange the two car data objects' fields at +0x1F0, +0x10 and +0x270C
   * and refresh each car's entry in the car manager. */
  int field10A;
  int field10B;
  int carASubobject;
  int carBSubobject;
  int *cameraSubject;
  int cameraIndex;
  void *carAObj;
  void *carAData;
  void *carBObj;
  int carAType;
  int carBType;
  cameraSubject = sRacerObjectTable;
  for (cameraIndex = 0; cameraIndex < 4; cameraIndex++, cameraSubject++)
  {
    if (((int) carA) == (*cameraSubject))
    {
      *cameraSubject = (int) carB;
      cameraSetWantedSubject((int) carB, cameraIndex);
    }
    else
      if (((int) carB) == (*cameraSubject))
    {
      *cameraSubject = (int) carA;
      cameraSetWantedSubject((int) carA, cameraIndex);
    }
  }

  carAData = (void *) getRegisteredObject((int) carA);
  carAObj = carAData;
  carBObj = (void *) getRegisteredObject((int) carB);
  carAType = *((int *) (((char *) carAObj) + 0x1F0));
  carBType = *((int *) (((char *) carBObj) + 0x1F0));
  field10A = *((int *) (((char *) carAObj) + 0x10));
  field10B = *((int *) (((char *) carBObj) + 0x10));
  carBSubobject = *((int *) (((char *) carBObj) + 0x270C));
  carASubobject = *((int *) (((char *) carAObj) + 0x270C));
  setTruckSubobject(carAData, 0);
  setTruckSubobject(carBObj, 0);
  setTruckSubobject(carAObj, carBSubobject);
  setTruckSubobject(carBObj, carASubobject);
  *((int *) (((char *) carAObj) + 0x1F0)) = carBType;
  *((int *) (((char *) carBObj) + 0x1F0)) = carAType;
  *((int *) (((char *) carAData) + 0x10)) = field10B;
  *((int *) (((char *) carBObj) + 0x10)) = field10A;
  setCarRecordType((int) carA, carBType);
  setCarRecordType((int) carB, carAType);
}
/* Stores weight at index in both parallel tables: lbl_804305D4 here and
   terrainWeights through setTerrainWeight. */
/* Stores weight at index in both parallel morph weight tables: lbl_804305D4 here and terrainWeights through setTerrainWeight. */ void setMorphAudioWeight(int index, float weight) {
    lbl_804305D4[index] = weight;
    setTerrainWeight(index, weight);
}

#pragma dont_inline on
/* Tail-call wrapper for external callers of resetTerrainWeights: zero the four parallel
 * 75-entry weight tables (lbl_80430700 / lbl_804305D4 and, through the setters,
 * terrainWeights / terrainWeightsAlt). */
/* Alias entry for external callers of resetTerrainWeights: tail-calls it to zero the four 75-entry terrain weight tables. */ void resetTerrainWeightsAlias(void) {
    resetTerrainWeights();
}

#define STATE_SUB_DEFINED
#pragma push
#pragma cplusplus on
struct StateSub16 {
    int a;
    int b;
    int c;
    int d;
};

struct StateSub20 {
    int a;
    int b;
    float c;
    float d;
    float e;
};

/* Zero-at-boot templates that fn_80178DD4 and updateRaceStateBuffer share
 * (the build places them at the original .bss offsets). */
StateSub16 s_sub384Init;
int s_carEventInit[4][2];
StateSub20 s_sub57cInit;
float s_weightsInit[0x25c / 4];
int s_stateFlags2A0[8];
int s_weatherInit[8];
int s_vec1Init[0x1004 / 4];
int s_vec2Init[0x1004 / 4];
int s_vec3Init[0x1008 / 4];
char s_stateBuf32F0[0x840];
#pragma pop

extern char sMessagePool[];
extern int physicsDebugStreamOffset;
extern int lbl_8055E418;
extern int lbl_8055E420;
extern int lbl_8055E428;
extern int raceCarCount;
extern unsigned char gGlobalModeFlag;
extern void __AXDSPInitCallback_801D0CF0(void);
extern void __AXDSPInitCallback_801D32D0(void);
extern void getRaceStateBlock(void);
extern int *getConfiguredCarCount(void);
extern int PumpSystemTasks(void);
extern int taggedMemAlloc(void *, int);
extern int operatorNewArray(int, void *);
extern void seedRngSlot(int, int, int);
extern int MemStreamPtr_create(int);
extern void MemStreamPtr_rewind(void *);
extern void MemStreamPtr_destroy(void *);
extern int initLineSampler(int, int, int);
extern int getPlayerEntryCount(void);
extern int loadStreamObjectOfType(void *, void **, int);
extern void fn_80179320(void);
extern void initExtImpTabPool(int);
extern void createCarelemgrPair(void);
extern void initVehicleAndAudioState(void);
extern void initTrackMesh(void);
extern void buildFenceRopeThunk(void);
extern void fn_801AE4C4(void);
extern void initTireListTable(void);
extern void noopStartupInitHook(void);
extern void initDeitySlots(void);
extern void Deity_snapshotScheduleBaseTime(void);
extern void initCollisionSoundManager(void);
extern void resetReplayState(void);
extern void initReplayRecording(void);
extern void registerReplayEventHandler(int, void *);
extern void initPhobPools(void);
extern void invokeArenaMasterVirtualF4(void);
extern void InitAlarmEventQueue(void);
extern void noopParticleStartupHook(void);
extern void resetDebugActionTimeline(void);
extern void initDebugTimeline(void);
extern void activateStatManager(void);
extern void initDamageCarInfoTable(void);
extern void enterReplayMode(void);
extern void initAllManagers(void);
extern void loadSoeventValueFiles(void);
extern void initActionSequenceEffect(void);
extern void raceStartResolveAseLinks(void);
extern void initTerrainMorphData(void);
extern void pathmanCreate(void);
extern void initGarageOverlay(void);
extern void fn_801DEC18(void);
extern void fn_801DF6FC(void);
extern void constructBoostMan(void);
extern void loadWeatherSounds(void *, int);
extern void initTrackCollisionGroup(void);
extern void initCollisionSystem(void);
extern void finalizeStaticObjectSystem(void);
extern void beginPreRaceMusic(void);
extern void Camera_Init(void);
extern void loadFeedbackSfx(void);
 #pragma push
 #pragma use_lmw_stmw off
void fn_80178DD4(int arg0)
{
  register char *table = sMessagePool;
  register char *base = (0, (char *) sRacerObjectTable);
  register int var_r28;
  register int var_r27_1;
  register int var_r27_2;
  register int var_r26_1;
  register int var_r26_2;
  register int var_r31;
  register int version;
  int value;
  int __repair_result_value;
  int *field;
  void *object;
  __AXDSPInitCallback_801D0CF0();
  activeCarCount = *getConfiguredCarCount();
  createCarelemgrPair();
  fn_801DF6FC();
  pathmanCreate();
  initAllManagers();
  PumpSystemTasks();
  enterReplayMode();
  fn_80177814(&lbl_8055E418);
  fn_80177814(&lbl_8055E420);
  fn_80177814(&lbl_8055E428);
  __repair_result_value = operatorNew(0x68, table + 0x220);
  if (__repair_result_value != 0)
  {
    value = initLineSampler(value, 0, 0);
  }
  gSessionOwner = (void *) value;
  memset(base + 0x32F0, 0, 0x840);
  field = (int *) (&lbl_8055E418);
  seedRngSlot(4, lbl_8055E418, field[1]);
  field = (int *) (&lbl_8055E420);
  seedRngSlot(3, lbl_8055E420, field[1]);
  field = (int *) (&lbl_8055E428);
  seedRngSlot(5, lbl_8055E428, field[1]);
  var_r28 = (int) (((char *) sRacerObjectTable) + 0);
  var_r26_1 = 0;
  var_r31 = -1;
  do
  {
    *((int *) var_r28) = var_r31;
    memset((void *) (((int) (base + 0x10)) + (var_r26_1 * 8)), 0, 8);
    var_r26_1 += 1;
    var_r28 += 4;
  }
  while (var_r26_1 < 4);
  sRecordPlayerCount = (void *) getPlayerEntryCount();
  var_r31 = 0;
  gRotationSweepIndex = var_r31;
  PumpSystemTasks();
  resetReplayState();
  initPhobPools();
  initCollisionSoundManager();
  initTrackMesh();
  initTireListTable();
  noopStartupInitHook();
  InitAlarmEventQueue();
  initDamageCarInfoTable();
  initVehicleAndAudioState();
  initGarageOverlay();
  getRaceStateBlock();
  initDeitySlots();
  PumpSystemTasks();
  resetDebugActionTimeline();
  beginPreRaceMusic();
  loadFeedbackSfx();
  noopParticleStartupHook();
  loadSoeventValueFiles();
  __AXDSPInitCallback_801D32D0();
  initTerrainMorphData();
  initActionSequenceEffect();
  activateStatManager();
  fn_801DEC18();
  PumpSystemTasks();
  constructBoostMan();
  invokeArenaMasterVirtualF4();
  finalizeStaticObjectSystem();
  registeredElements = (void **) operatorNewArray(0x800, table + 0x230);
  initTrackCollisionGroup();
  field = (int *) (base + 0x2A0);
  *field = var_r31;
  field[1] = var_r31;
  field[2] = var_r31;
  field[3] = var_r31;
  field[4] = var_r31;
  field[5] = var_r31;
  field[6] = var_r31;
  field[7] = var_r31;
  menuHoldsGameFlag = var_r31;
  menuHoldsGamePrevFrame = var_r31;
  gGlobalModeFlag = var_r31;
  gGlobalModeFlagPrevFrame = var_r31;
  registeredElementCount = var_r31;
  *((int *) (base + 0x22E8)) = var_r31;
  *((int *) (base + 0x2E0)) = var_r31;
  *((int *) (base + 0x12E4)) = var_r31;
  var_r26_2 = MemStreamPtr_create(arg0);
  fn_801AE4C4();
  PumpSystemTasks();
  var_r27_2 = 0;
  do
  {
    MemStreamPtr_rewind((void *) var_r26_2);
    while (loadStreamObjectOfType((void *) var_r26_2, &object, var_r27_2) != 0)
    {
      if (object != (4 * 0))
      {
        addRegisteredObject((void **) object);
      }
    }

    var_r27_2 += 1;
  }
  while (var_r27_2 < 3);
  PumpSystemTasks();
  MemStreamPtr_destroy((void *) var_r26_2);
  initReplayRecording();
  initCollisionSystem();
  PumpSystemTasks();
  initExtImpTabPool(0x200);
  raceStepCount = var_r31;
  value = 1;
  version = (int) sRecordPlayerCount;
  if (version > 1)
  {
    value = version;
  }
  raceCarCount = value;
  gActiveRacerCount = (void *) value;
  Camera_Init();
  gameStateBlock = taggedMemAlloc(table + 0x23C, physicsDebugStreamOffset + 0x2EE8);
  buildFenceRopeThunk();
  PumpSystemTasks();
  Deity_snapshotScheduleBaseTime();
  initDebugTimeline();
  field = (int *) (base + 0x2C0);
  *(((unsigned char *) field) + 0x14) = 1;
  field[4] = var_r31;
  field[7] = var_r31;
  field[6] = var_r31;
  loadWeatherSounds(field, 1);
  raceStartResolveAseLinks();
  registerReplayEventHandler(9, (void *) handleReplayTextCommand);
  field = (int *) (&lbl_8055E418);
  seedRngSlot(4, lbl_8055E418, field[1]);
  field = (int *) (&lbl_8055E420);
  seedRngSlot(3, lbl_8055E420, field[1]);
  seedRngSlot(5, lbl_8055E428, *((int *) (((char *) (&lbl_8055E428)) + 4)));
  PumpSystemTasks();
  fn_80179320();
}
#pragma pop
extern void noopRaceStepHook(void);
extern void activateReplayStateMachine(void);
/* Begin a race step: run the step hook, mark the replay state machine active, then advance the global race step counter that AI proximity records and the race snapshot are keyed off. */ void startRaceStepSequence(void) {
#define gStepCount raceStepCount
    /* Advance the audio subsystem one step: run the two update hooks, then
     * increment the global step counter. */
    noopRaceStepHook();
    activateReplayStateMachine();
    gStepCount += 1;
#undef gStepCount
}
extern int setVmemTrackingEnabled(int);
extern int fn_801787B4(void *);
extern void fn_80177F40(void);
extern long sFrameStepTimer[];
#pragma cplusplus on
/* Post-race physics step: run each registered object's vtable+0x14 hook. */ extern "C" void runPostRaceObjectUpdates(void) {
    /* Post-race physics step (flagged by sPostRacePhysicsPending, cleared by stepPhysicsStateMachine):
     * run each registered object's vtable+0x14 hook. */
    class Element {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
    };
    s32 byteOffset = 0;
    s32 objectIndex = 0;
    Element *object;
    while (objectIndex < registeredElementCount) {
        object = (Element *)*(void **)((char *)registeredElements + byteOffset);
        object->f3();
        byteOffset += 4;
        objectIndex += 1;
    }
}
#pragma cplusplus off

/* No-op scene/system-manager hook between runPostRaceObjectUpdates and globalShutdown; bare blr, no named caller in the decomp. */ void noopSceneSystemManagerHook(void) {

}

#pragma cplusplus on
extern "C" void uninstallReplayEventHandler(long (*)(void *));
extern "C" void releaseWeatherSounds(void);
extern "C" void shutdownSoundSystem(void);
extern "C" void destroyExtImpTabPool(void);
extern "C" void freeRingAllocBlock(int);
extern "C" void freeNewArrayBlock(void *);
extern "C" void freeNodeList(void);
extern "C" void destroyCollisionGroups(void);
extern "C" void shutdownBoostMan(void);
extern "C" void shutdownPopups(void);
extern "C" void deactivateStatManager(void);
extern "C" void shutdownActionSequenceEffect(void);
extern "C" void teardownWlModelSystem(void);
extern "C" void noopSoeventShutdownHook(void);
extern "C" void finalizeSoeventSystem(void);
extern "C" void noopParticleShutdownHook(void);
extern "C" void shutdownFeedbackSfx(void);
extern "C" void Deity_shutdown(void);
extern "C" void freeTireListTable(void);
extern "C" void noopShutdownHook(void);
extern "C" void shutdownDebugTimeline(void);
extern "C" void musicPreRaceShutdown(void);
extern "C" void destroyGarageOverlay(void);
extern "C" void teardownAudioAndPhysics(void);
extern "C" void freeDamageCarInfoTable(void);
extern "C" void FreeAlarmEventQueue(void);
extern "C" void releaseTrackMesh(void);
extern "C" void shutdownCollisionSound(void);
extern "C" void freePhobPools(void);
extern "C" void shutdownReplayStateMachine(void);
extern "C" void leaveReplayMode(void);
extern "C" void setSoundManagerFlag8C(int);
extern "C" void exitAllManagers(void);
extern "C" void destroyAllManagers(void);
#pragma cplusplus on
/* Global teardown: shuts down all subsystems, disables registered elements, frees the game state block and clears globals. */ extern "C" void globalShutdown(void) {
    class Element {
    public:
        virtual void f0();
        virtual void disable(int);
    };
    class Owner {
    public:
        virtual void destroy(int);
    };
    int byteOffset;
    int elementIndex;
    Element *element;
    /* Global shutdown/teardown: stops subsystems, frees arrays/objects, and clears related globals. */
    centerAllControllerSteering();
    uninstallReplayEventHandler(handleReplayTextCommand);
    releaseWeatherSounds(); shutdownSoundSystem(); destroyExtImpTabPool();
    freeRingAllocBlock(gameStateBlock);
    gameStateBlock = 0;
    elementIndex = 0;
    byteOffset = 0;
    while (elementIndex < registeredElementCount) {
        element = (Element *)*(void **)((char *)registeredElements + byteOffset);
        if (element != 0) element->disable(1);
        byteOffset += 4;
        elementIndex++;
    }
    freeNewArrayBlock(registeredElements);
    registeredElements = 0;
    freeNodeList(); destroyCollisionGroups(); shutdownBoostMan(); shutdownPopups(); deactivateStatManager();
    shutdownActionSequenceEffect(); teardownWlModelSystem(); noopSoeventShutdownHook(); finalizeSoeventSystem(); noopParticleShutdownHook();
    shutdownFeedbackSfx(); Deity_shutdown(); freeTireListTable(); noopShutdownHook(); shutdownDebugTimeline();
    musicPreRaceShutdown(); destroyGarageOverlay(); teardownAudioAndPhysics(); freeDamageCarInfoTable(); FreeAlarmEventQueue();
    releaseTrackMesh(); shutdownCollisionSound(); freePhobPools(); shutdownReplayStateMachine();
    if (gSessionOwner != 0) ((Owner *)gSessionOwner)->destroy(1);
    gSessionOwner = 0;
    leaveReplayMode(); setSoundManagerFlag8C(1); exitAllManagers();
    activeCarCount = 0;
    destroyAllManagers();
}
#pragma cplusplus off
/* Tail-call thunk for external callers of setSecondaryCollisionGroup, which caches its
 * argument as the active secondary collision group (the primary one is cached
 * by initTrackCollisionGroup): the pointer passes straight through the branch. */
/* Tail-call thunk for external callers of setSecondaryCollisionGroup; the group pointer passes straight through. */ void setSecondaryCollisionGroupThunk(void) {
    setSecondaryCollisionGroup();
}

extern void *currentModeObject;
void* getCurrentModeObject(void) {
    /* Return the current mode/request data object being set up (stored by
     * createStreamObject, then cleared); callers read its mode id and flags at
     * +0x50/+0xD8. */
    return currentModeObject;
}

extern void *lbl_8055E458;
/* Return the frame counter since the last scene reset; callers gate a 40-frame startup grace period on it. */
void* getSceneFrameCount(void) {
    return lbl_8055E458;
}

/* Advance the global race step counter by one; it is read back by getRaceStepCount
   and copied into the race record (step398) when a race is set up. */
void bumpRaceStepCount(void) {
    raceStepCount += 1;
}

void* getRaceStepCount(void) {
    /* Return the current global race step counter (raceStepCount), which the
     * audio update hooks advance; returned as void* for its callers. */
    return (void *)raceStepCount;
}

extern int isReplayModeActive(void);
#pragma cplusplus on
extern "C" void resetMorphGroups(void);
extern "C" void __AXDSPInitCallback_801B8BE8(void);
extern "C" void initPopupState(void);
extern "C" void resetArenaEventState(void);
extern "C" void resetAllCollisionSounds(void);
extern "C" void resetAllJumpCamSlots(void);
extern "C" void updateTreeHits(void);
extern "C" void resetAiSubsystem(void);
extern "C" void fn_801B265C(void);
extern "C" void resetRaceResultTables(void);
extern "C" void enableAllCollisionGroups(void);
extern "C" void fn_801B2910(void);
extern "C" void Camera_ResetSlots(void);
extern "C" int cameraSetWantedSubject(int, int);
extern "C" void mpClientEmptySessionResetStub(void *);
extern "C" void resetDamageCarInfoTable(void);
extern "C" void rearmAiCarProximityRecords(int);
extern "C" void resetAwardsAndRefreshFlags(void);
extern "C" void resetActionSequenceEffect(void);
extern "C" void initDebugActionTimeline(void);
extern "C" void musicPreRaceInit(void);
extern "C" void startWeatherSounds(void);
extern "C" void updateAllManagers(void);
extern "C" void invokeAllPhysicsListenersSlot2(void);
extern "C" void resetTerrainWeights(void);
extern "C" void fn_80177814(int *);
extern "C" void seedRngSlot(int, int, int);
extern "C" void setGameFrameCount(int);
extern "C" int gameLoopWantsRestart(void);
extern "C" int isReplayModeActive(void);
extern "C" void fn_80179320(void)
{
  /* Dispatch virtual slot 0x10 (3rd declared method; MWCC keeps 2 hidden vtable
     entries) for every registered element, then reinitialize the race scene. */
  class Element {
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
  };
  extern float animLerpFraction;
  float initial = 1.0f;
  register int offset;
  register char *base = (char *) sRacerObjectTable;
  register int i_1;
  register int i_2;
  register int i_3;
  Element *object;
  int old;
  int *field;
  char *bytes;
  gRotationSweepIndex = 0;
  animLerpFraction = initial;
  gPendingTuningReset = 0;
  lbl_8055E458 = 0;
  resetTerrainWeights();
  if (isReplayModeActive() != 0)
  {
    fn_80177814(&lbl_8055E418);
    fn_80177814(&lbl_8055E420);
    fn_80177814(&lbl_8055E428);
  }
  seedRngSlot(4, lbl_8055E418, *((int *) (((char *) (&lbl_8055E418)) + 4)));
  seedRngSlot(3, lbl_8055E420, *((int *) (((char *) (&lbl_8055E420)) + 4)));
  seedRngSlot(5, lbl_8055E428, *((int *) (((char *) (&lbl_8055E428)) + 4)));
  setGameFrameCount(0);
  resetMorphGroups();
  __AXDSPInitCallback_801B8BE8();
  initPopupState();
  resetArenaEventState();
  resetAllCollisionSounds();
  resetAllJumpCamSlots();
  updateTreeHits();
  resetAiSubsystem();
  fn_801B265C();
  resetRaceResultTables();
  enableAllCollisionGroups();
  i_1 = 0;
  offset = 0;
  while (offset < registeredElementCount)
  {
    object = (Element *) *((void **) (((char *) registeredElements) + i_1));
    object->f2();
    offset += 1;
    i_1 += 4;
  }

  fn_801B2910();
  Camera_ResetSlots();
  if (isReplayPlayback() == 0)
  {
    i_2 = (int) base;
    offset = 0;
    while (offset < ((int) sRecordPlayerCount))
    {
      old = *((int *) i_2);
      cameraSetWantedSubject(old, offset);
      offset += 1;
      i_2 += 4;
    }

  }
  i_3 = (int) (base + 0x10);
  offset = 0;
  do
  {
    memset((void *) i_3, 0, 8);
    offset += 1;
    i_3 += 8;
  }
  while (offset < 4);
  bytes = base + 0x32F0;
  for (offset = 0; offset < 8; offset++)
  {
    bytes[offset * 0x108] = 0;
  }
  mpClientEmptySessionResetStub(base + 0x32F0);
  resetDamageCarInfoTable();
  if (gameLoopWantsRestart() == 0)
  {
    field = (int *) (base + 0x2C0);
    field[4] = 0;
    *(((char *) field) + 0x14) = 1;
    field[7] = 0;
    field[6] = 0;
  }
  old = raceStepCount;
  raceStepCount = old + 1;
  rearmAiCarProximityRecords(old);
  resetAwardsAndRefreshFlags();
  resetActionSequenceEffect();
  initDebugActionTimeline();
  musicPreRaceInit();
  startWeatherSounds();
  updateAllManagers();
  invokeAllPhysicsListenersSlot2();
}
#pragma cplusplus off
/* Enable a flag via setVmemTrackingEnabled, query iteration count for sFrameStepTimer via fn_801787B4, then run fn_80177F40 that many times. */
/* Enable the vmem hook, ask the frame-step timer for the number of simulation updates that are due, and run the main per-frame update (fn_80177F40) that many times. */ void runCatchUpFrameUpdates(void) {
    long stepCount;
    long step;

    setVmemTrackingEnabled(1);
    stepCount = fn_801787B4(&sFrameStepTimer);
    step = 0;
    while (step < stepCount) {
        fn_80177F40();
        step++;
    }
}

void startReplayPlayback(void);
void setArenaEventReplayFlag(void);
void pauseStatManagerIfAllowed(void);
void startCutsceneReplayPlayback(void) {
    /* Begin cutscene replay playback: post the start message, set the
     * replay-active flag and enter playback, then pause the stat manager. */
    startReplayPlayback();
    setArenaEventReplayFlag();
    pauseStatManagerIfAllowed();
}

void endReplayPlayback(void);
void resumeStatManager(void);
void disableArenaEvent(void);
void stopReplayPlayback(void) {
    /* End cutscene replay playback: post the end message and clear the
     * in-playback flag, resume the stat manager, then disable the arena event. */
    endReplayPlayback();
    resumeStatManager();
    disableArenaEvent();
}

/* Register vehicle in the global object table (registeredObjects) at objIndex. Player/racer
 * vehicles (type 0x50 at +0x1F0) are also indexed by their player slot (+0x260 & 3) in
 * sRacerObjectTable so they can be looked up by split-screen player. */
void registerVehicleInObjectTable(void *vehicle, int objIndex) {
    ((void **)registeredObjects)[objIndex] = vehicle;
    if (*(int *)((char *)vehicle + 0x1F0) == 0x50) {
        sRacerObjectTable[(*(unsigned char *)((char *)vehicle + 0x260) & 3)] = objIndex;
    }
}

/* Look up a registered vehicle/object by index in the 8-entry global object table
 * (registeredObjects); returns NULL for an out-of-range index. */
/* Look up a registered vehicle/object by index in the 8-entry global object table (registeredObjects); returns 0 for an out-of-range index. */ int getRegisteredObject(int objIndex) {
    if (objIndex < 8) return registeredObjects[objIndex];
    return 0;
}

/* Return the object-table index of the vehicle registered for a split-screen
 * player slot (sRacerObjectTable), treating a negative slot as slot 0. */
/* Return the object-table index of the vehicle registered for a split-screen player slot, treating a negative slot as slot 0. */ int getVehicleSlotIndex(int playerSlot) {
    if (playerSlot < 0) playerSlot = 0;
    return sRacerObjectTable[playerSlot];
}

extern void *sRecordPlayerCount;
extern char *findObjectProvider(long);
extern long Abend_Panic(const char *, long, ...);
extern const char sUnknownMessageTypeMsg[];
extern unsigned char *fourCCToString(long);
/* Cached player/record count captured from getPlayerEntryCount at init; callers use it as the race's player count. */
void* getRecordPlayerCount(void) {
    return sRecordPlayerCount;
}

/* Get the message data size for a message type; logs an error and returns -1 if unknown. */
/* Return the byte size (+4 of the provider record) registered for a message fourCC type; unknown types panic with sUnknownMessageTypeMsg and return -1. */ s32 getMessageDataSize(long messageType) {
    char *provider;

    provider = findObjectProvider(messageType);
    if (provider != 0) {
        return *(s32 *)(provider + 4);
    }
    Abend_Panic(sUnknownMessageTypeMsg, (long)fourCCToString(messageType));
    return -1;
}

extern char gGlobalModeFlagPrevFrame;
/* Returns the per-frame snapshot of the global mode flag (gGlobalModeFlagPrevFrame); start-placement and camera-reset code reads it to skip normal behavior. */ char getGlobalModeFlagPrevFrame(void) {
    /* Return the cached global mode flag byte (a per-frame snapshot of gGlobalModeFlag) used to switch controller update mode. */
    return gGlobalModeFlagPrevFrame;
}

/* Set the "a menu holds the game" flag menuHoldsGameFlag.  The frame update
 * (fn_80177F40) copies it to menuHoldsGamePrevFrame, whose previous-frame value
 * getMenuHoldsGamePrevFrame returns; vehicle/camera code reads it to snap positions instead
 * of following normally.  The challenge level-select menu sets it while it is
 * up (initChallengeLevelSelectMenu) and clears it once the player confirms a choice. */
/* Set the menu-holds-game flag; the frame update snapshots it for vehicle/camera code to read. */ void setMenuHoldsGameFlag(unsigned char menuActive) {
    menuHoldsGameFlag = menuActive;
}

extern char menuHoldsGamePrevFrame;
/* Return the previous frame's snapshot of the menu-holds-game flag. */ char getMenuHoldsGamePrevFrame(void) {
    /* Return the second cached global mode flag byte (a per-frame snapshot of menuHoldsGameFlag), paired with getGlobalModeFlagPrevFrame. */
    return menuHoldsGamePrevFrame;
}

#pragma dont_inline on
/* Append a tagged EFX event record (eventType tag, payload of size bytes) to the sEventBuffer event log; returns the record offset. */ long appendEventRecord(long eventType, long payload, long size) {
    /* Append a tagged EFX event record (type + payload) to this event-log buffer; returns the offset used. */
    #define AppendEvent appendTaggedRecord /* appends a tagged payload to a growable event buffer */
    #define sEventBuffer lbl_80430870 /* EFX event-log buffer */
    return AppendEvent((long*)&sEventBuffer, eventType, payload, size, eventType);
    #undef sEventBuffer
    #undef AppendEvent
}

extern int lbl_80431874[];
/* Append a tagged EFX event record (eventType tag, payload of size bytes) to the second event log (lbl_80431874, used by object-interaction events); returns the record offset. */ long appendObjectEventRecord(long eventType, long payload, long size) {
    /* Append a tagged EFX event record (type + payload) to the primary event-log buffer; returns the offset used. */
    #define AppendEvent appendTaggedRecord /* appends a tagged payload to a growable event buffer */
    #define sEventBuffer lbl_80431874 /* second EFX event-log buffer (object interactions) */
    return AppendEvent((long*)&sEventBuffer, eventType, payload, size, eventType);
    #undef sEventBuffer
    #undef AppendEvent
}

float getScaledFrameCountdown(void) {
    /* Return the frame-step-timer's countdown in whole units, scaled by animLerpScale. */
    return animLerpScale * (float)getCountdownWholeUnits((long *)sFrameStepTimer);
}

#pragma dont_inline off
/* Debug printf stub (no-op). */
void DBPrintf_80179758(const char *format, ...) {
#pragma unused(format)
}

/* Debug printf stub (no-op). */
void DBPrintf_801797A8(const char *format, ...) {
#pragma unused(format)
}

extern int lbl_804305A0[];
extern int gameStateBlock;
/* Record an event for a slot id: store the packed (event type << 16 | parameter) word, then return and bump that slot's queued-event count. */
/* Records an input event for a slot: stores the packed (eventType << 16 | param) word and returns the slot's queued-event count before incrementing it. */ /* Records an input event for a slot: stores the packed (eventType << 16 | param) word and returns the slot's pre-increment queued-event count. */ int queueInputEvent(int slotId, int eventType, int param) {
    int (*table)[2];
    (table = (int (*)[2])lbl_804305A0)[slotId][0] = (eventType << 16) | (param & 0xFFFF);
    return table[slotId][1]++;
}

#ifndef STATE_SUB_DEFINED
#pragma push
#pragma cplusplus on
struct StateSub16 {
    int a;
    int b;
    int c;
    int d;
};

struct StateSub20 {
    int a;
    int b;
    float c;
    float d;
    float e;
};

/* Zero-at-boot templates that updateRaceStateBuffer and fn_80178DD4 share
 * (the build places them at the original .bss offsets). */
StateSub16 s_sub384Init;
int s_carEventInit[4][2];
StateSub20 s_sub57cInit;
float s_weightsInit[0x25c / 4];
int s_stateFlags2A0[8];
int s_weatherInit[8];
int s_vec1Init[0x1004 / 4];
int s_vec2Init[0x1004 / 4];
int s_vec3Init[0x1008 / 4];
char s_stateBuf32F0[0x840];
#pragma pop
#endif

#pragma push
extern int isReplayModeActive();
extern int getCameraMode(int);
extern void fn_802678E8(void *, int);
extern void fillRaceStateSnapshot(void *);
extern void populateDamageCarSlots(void *);
extern void sendRaceStateToArenaMaster(void *);
extern void applyWeatherCarFloats(void *);
extern void copyLengthPrefixedVector(void *, void *);
#pragma push
#pragma cplusplus on
/* Rebuild the per-frame race-state buffer (gameStateBlock): publish car count/step,
 * refresh each car slot's camera state and the interpolated race time, notify every
 * registered element, fill the race snapshot, damage slots, weather floats, weights
 * and two length-prefixed vectors; return the buffer. */
extern "C" void *updateRaceStateBuffer(void) {
    extern int raceCarCount;
    extern void *gActiveRacerCount;
    extern float animLerpFraction;
    extern float animLerpBase;
    extern float sCurrentGameTime;
    class Element {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8(void *);
    };
    struct CarSlot {
        char pad0[0x6c];
        int f6c;
        int f70;
        char pad74[0xe0 - 0x74];
    };
    struct GameState {
        float time;
        CarSlot cars[4];
        StateSub16 sub384;
        int count394;
        int step398;
        char pad39c[0x57c - 0x39c];
        StateSub20 sub57c;
        char pad590[0xdb4 - 0x590];
        float weights[75];
        char dataEe0[0x1ee4 - 0xee0];
        char data1ee4[0x2ee8 - 0x1ee4];
        char racerBlock[4];
    };
    GameState *race = (GameState *)gameStateBlock;
    void *elementArg;
    int elementIdx, idx;

    race->step398 = raceStepCount;
    elementArg = race->racerBlock;
    race->count394 = raceCarCount;
    race->sub384 = s_sub384Init;
    if (isReplayModeActive() == 0 || ((int (*)(int))isSpecialGameMode)(getCameraMode(0)) != 0 || isReplayMode() != 0) {
        race->count394 = 1;
    }
    gActiveRacerCount = (void *)race->count394;
    for (idx = 0; idx < raceCarCount; idx++) {
        CarSlot *car = &race->cars[idx];
        fn_802678E8(car, idx);
        car->f70 = s_carEventInit[idx][0];
        car->f6c = s_carEventInit[idx][1];
    }
    setSoundManagerFlag8C((int)gActiveRacerCount);
    {
        float fracScale;
        float fracBase;
        float fracCur;
        float fracDelta;
        float baseTime;
        fracCur = animLerpFraction;
        fracBase = animLerpBase;
        fracScale = animLerpScale;
        fracDelta = fracCur - fracBase;
        baseTime = sCurrentGameTime;
        fracScale *= fracDelta;
        race->time = fracScale + baseTime;
    }
    for (elementIdx = 0; elementIdx < registeredElementCount; elementIdx++) {
        ((Element *)registeredElements[elementIdx])->v8(elementArg);
    }
    fillRaceStateSnapshot(race);
    populateDamageCarSlots(race);
    sendRaceStateToArenaMaster(race);
    race->sub57c = s_sub57cInit;
    applyWeatherCarFloats(race);
    for (idx = 0; idx < 75; idx++) {
        race->weights[idx] = s_weightsInit[idx];
    }
    copyLengthPrefixedVector(race->dataEe0, s_vec1Init);
    copyLengthPrefixedVector(race->data1ee4, s_vec2Init);
    s_vec2Init[0] = 0;
    return race;
}
#pragma pop
extern float animLerpBase;
extern float animLerpFraction;
extern char s_floatEpsilon[];
#pragma push
#pragma opt_common_subs on
void fn_80179AF4(void *arg0, int arg1)
{
  struct WordPair
  {
    unsigned int a;
    unsigned int b;
  };
  struct Block48
  {
    float v[12];
  };
  struct F32x3
  {
    float x, y, z;
  };
  unsigned char *src = (unsigned char *) arg0;
  unsigned char *dst = ((unsigned char *) arg1) + (*((unsigned int *) (src + 8)));
  float base = animLerpBase;
  float top = animLerpFraction;
  float delta = top - base;
  float temp2;
  if (((float) __fabs((double) delta)) <= (*((float *) s_floatEpsilon)))
  {
    __repair_rows: {
      struct WordPair *s = (struct WordPair *) (src + 0x70);
      struct WordPair *d = (struct WordPair *) dst;
      d[0] = s[0];
      d[1] = s[1];
      d[2] = s[2];
      d[3] = s[3];
      ((unsigned int *) dst)[8] = ((unsigned int *) (src + 0x70))[8];
      ((struct WordPair *) (dst + 0x24))[0] = ((struct WordPair *) (src + 0x94))[0];
      ((unsigned int *) dst)[11] = ((unsigned int *) (src + 0x70))[11];
    }
if (0) goto __repair_rows;
  }
  else
  {
    struct Block48 temp;
    float *a;
    float *b;
    float *out;
    int i;
    out = temp.v;
    b = (float *) (src + 0xA0);
    a = (float *) (src + 0x70);
    for (i = 0; i < 2; i++)
    {
      float a0 = a[0];
      float b0 = b[0];
      float a1 = a[1];
      float b1 = b[1];
      float a4 = a[4];
      float b4 = b[4];
      float a3 = a[3];
      float b3 = b[3];
      float b2 = b[2];
      float a2 = a[2];
      float a5 = a[5];
      float b5 = b[5];
      float temp3;
      temp3 = b1 + (top * (a1 - b1));
      temp2 = b0 + (top * (a0 - b0));
      out[0] = temp2;
      out[1] = temp3;
      out[2] = b2 + (top * (a2 - b2));
      out[3] = b3 + (top * (a3 - b3));
      out[4] = b4 + (top * (a4 - b4));
      out[5] = b5 + (top * (a5 - b5));
      a += 6; b += 6; out += 6;
    }

    {
      unsigned int *s = (unsigned int *) temp.v;
      unsigned int *d = (unsigned int *) dst;
      *(struct F32x3 *)&d[0] = *(struct F32x3 *)&s[0];
      d[3] = s[3];
      d[4] = s[4];
      d[5] = s[5];
      d[6] = s[6];
      d[7] = s[7];
      d[8] = s[8];
      d[9] = s[9];
      d[10] = s[10];
      d[11] = s[11];
    }
  }
  *((short *) (dst + 0x30)) = *((short *) (src + 0x6C));
}
#pragma pop
/* Returns a pointer to the per-racer state block at offset 0x2EE8 of the global race-state buffer
   (the same sub-block updateRaceStateBuffer passes to each racer's virtual method). */
int getRacerStateBlock(void) {
#define gRaceBuffer gameStateBlock
    return gRaceBuffer + 0x2EE8;
#undef gRaceBuffer
}

extern unsigned char fourCCScratch;
extern unsigned char netCarClassName;
extern long operatorNew(long, void *);
extern long constructNetCar(void);
extern unsigned char menuHoldsGameFlag;
extern long appendTaggedRecord(long *, long, long, long, long);
extern long sFrameStepTimer[];
extern long getCountdownWholeUnits(long *);
extern float animLerpScale;
extern double lbl_80561B70;
extern char *findObjectProvider(long);
extern long Abend_Panic(const char *, long, ...);
extern const char sUnknownMessageTypeMsg[];
#include <revolution/MTX/vec.h>
extern int gRotationSweepIndex;
