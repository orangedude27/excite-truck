// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* The current arena-event master object ("amaster"): initArenaEvent installs the one
 * createArenaMaster built for the arena event, or the "null_amaster" null object.  The
 * wrappers in this file forward to its vtable (see struct ArenaMaster); it is 0
 * between shutdownArenaMaster (shut down) and the next event. */
extern void *gArenaMaster;
extern void *operatorNew(int, const char *);
extern void *getContestSlotEntry(int);
extern int createArenaMaster(void *);
extern void initContestEntryList(void);
extern char sNullAmaster[];
extern char sDamageFactor[];
extern char nullAmasterVtable[];
extern float damageFactor;
extern char arenaEventActive;
extern int arenaEventId;
extern float modeTimer;
extern float defaultDamageFactor;
extern float zeroF32;
#pragma cplusplus on
struct Dummy_801B8318 {
    virtual void f0(int);
    virtual void f1();
    virtual void f2();
    virtual void f3(void *);
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual int f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
          virtual void f13(void *);
    virtual void f14();
    virtual void f15();
    virtual void f16();
          virtual int f17(void *);
    virtual void f18(void *);
    virtual void f19(void *);
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
          virtual void f29(void *);
    virtual int f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36(void *, void *);
    virtual void f37();
    virtual void f38(void *, void *);
    virtual void f39();
    virtual void f40();
          virtual void f41(void *);
          virtual void f42(void *, void *, void *);
          virtual void f43(int, void *);
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
    virtual void f49();
    virtual void f50();
    virtual void f51();
    virtual void f52();
    virtual void f53();
    virtual void f54();
    virtual void f55();
    virtual void f56();
    virtual void f57();
    virtual void f58();
    virtual void f59();
};
              /* The arena-event "master" object gArenaMaster points at.  initArenaEvent picks it
 * by the arena event id at +0x3E8: createArenaMaster builds a ZoneMaster (0x180201) or
 * one of the other event masters, and an event that needs none gets the
 * "null_amaster" null object with the empty vtable nullAmasterVtable.  MWCC keeps two
 * empty words (offset-to-top, type info) ahead of the first method, so d0 is the
 * slot at vtable+0x08 (the destructor) and d8 the one at vtable+0x28. */
typedef struct ArenaMaster Dummy_801B851C; /* the old placeholder name */
struct ArenaMaster {
          virtual void d0();
          virtual void d1();
          virtual void d2();
          virtual void d3();
          virtual void d4();
          virtual void d5();
          virtual void d6();
          virtual void d7();
          virtual int d8(void *);
      };
                struct Dummy_801B8570 {
            virtual void d0();
            virtual void d1();
            virtual void d2();
            virtual void d3();
            virtual void d4();
            virtual void d5();
            virtual void d6();
            virtual void d7();
            virtual void d8();
            virtual int d9(int);
        };
        struct Dummy_801B8874 {
          virtual void d0();
          virtual void d1();
          virtual void d2();
          virtual void d3();
          virtual void d4();
          virtual void d5();
          virtual void d6();
          virtual void d7();
          virtual void d8();
          virtual void d9();
          virtual void d10();
          virtual void d11();
          virtual void d12();
          virtual void d13();
          virtual void d14();
          virtual void d15();
          virtual void d16();
          virtual void d17();
          virtual void d18();
          virtual void d19();
          virtual void d20();
          virtual void d21();
          virtual void d22();
          virtual void d23();
          virtual void d24();
          virtual void d25();
          virtual void d26();
          virtual void d27();
          virtual void d28();
          virtual void d29();
          virtual void d30();
          virtual void d31();
                      virtual int d32();
          virtual void d33();
                      virtual void d34(void *, void *, void *, void *);
      };
#pragma cplusplus off
#pragma push
#pragma scheduling 603
#pragma dont_inline createArenaMaster
/* Create the master object for an arena event: dispatch on the event id at sceneData+0x3E8
 * (0x180201 zone, 0x180302 excite, 0x180303 free-style, 0x180304 crush). The factories take
 * the scene pointer that is still in r3, and any other id panics with the id in the message. */
int createArenaMaster(void *__restrict sceneData) {
    extern int createZoneMaster(void);
    extern int createBetamaster(void);
    extern int createRingChallengeMaster(void);
    extern int createCrushMaster(void);
    extern void Abend_Panic(const char *, ...);
    extern char sArenaMasterCreateErrorFormat[];
    int eventId = *(int *)((char *)sceneData + 0x3E8);
    switch (eventId) {
    case 0x180201:
        return createZoneMaster();
    case 0x180303:
        return createRingChallengeMaster();
    case 0x180302:
        return createBetamaster();
    case 0x180304:
        return createCrushMaster();
    default:
        Abend_Panic(sArenaMasterCreateErrorFormat, eventId);
        return 0;
    }
}
#pragma pop

#pragma push
#pragma cplusplus on
#pragma scheduling 603
#pragma dont_inline on
/* The arena-event fields at the end of the scene definition that WorldBeginCommon
 * (beginWorldCommon) receives. */
struct ArenaEventScene {
    char pad[0x3E4];
    int contestIndex; /* +0x3E4: index into contestEntryTable */
    int arenaEventId; /* +0x3E8: event id; bit 0x200 means the event has a real master */
};
/* Save the arena event id, install the event's master object (the one createArenaMaster
 * builds when the id has bit 0x200, otherwise the "null_amaster" placeholder), read the
      * event's damage factor from its contest's stage-props object, and reset the arena state. */
extern "C" void initArenaEvent(const ArenaEventScene *sceneData)
{
    /* Vtable of the contest parameter-table object (ContestEntry+0x20): MWCC keeps two
     * hidden entries ahead of the first virtual, so getFloat is the slot at vtable+0x28. */
    struct ContestParamTable {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual void d5();
        virtual void d6();
        virtual void d7();
        virtual float getFloat(const char *, float);
    };
    int eventId = sceneData->arenaEventId;
    arenaEventId = eventId;
    if (eventId & 0x200) {
        gArenaMaster = (void *)createArenaMaster((void *)sceneData);
    } else {
        void *nullMaster = operatorNew(4, sNullAmaster);
        if (nullMaster != 0) {
            *((char **)nullMaster) = nullAmasterVtable;
        }
        gArenaMaster = nullMaster;
    }
    void *contestEntry = getContestSlotEntry(sceneData->contestIndex);
    void *paramTable = *(void **)((char *)contestEntry + 0x20);
    damageFactor = ((ContestParamTable *)paramTable)->getFloat(sDamageFactor, defaultDamageFactor);
    arenaEventActive = 0;
    initContestEntryList();
    modeTimer = zeroF32;
}
#pragma dont_inline reset
#pragma pop

#pragma cplusplus on
/* Forward to the arena-event master (gArenaMaster) via its f59 vtable slot. */
/* Call the arena-event master's (gArenaMaster) last vtable slot (0xF4, f59); invoked once from the mode-init routine fn_80178DD4. */ extern "C" void invokeArenaMasterVirtualF4(void) {
    ((Dummy_801B8318 *)gArenaMaster)->f59();
}
#pragma cplusplus on
/* Shut down the current object: notify the system, invoke its vfunc (slot f0)
 * with 1 if present, then clear the global pointer and reset the float array at
 * sArenaSharedFloats to zeroF32. */
/* Shut down the arena-event master: clear the contest entries, invoke the master's vtable slot f0(1) if one exists, then drop the global pointer and zero the shared float block. */ extern "C" void shutdownArenaMaster(void) {
    extern void clearContestEntries(void);
    extern float sArenaSharedFloats[];
    extern float zeroF32;
    clearContestEntries();
    if (gArenaMaster != 0)
        ((Dummy_801B8318 *)gArenaMaster)->f0(1);
    sArenaSharedFloats[0] = zeroF32;
    gArenaMaster = 0;
    sArenaSharedFloats[1] = zeroF32;
    sArenaSharedFloats[2] = zeroF32;
    sArenaSharedFloats[3] = zeroF32;
    sArenaSharedFloats[4] = zeroF32;
    sArenaSharedFloats[5] = zeroF32;
    sArenaSharedFloats[6] = zeroF32;
    sArenaSharedFloats[7] = zeroF32;
}
#pragma cplusplus off
void* getArenaMaster(void) {
    /* Return the arena-event master object gArenaMaster (the one createArenaMaster built for the current event, or the "null_amaster" null object; 0 between shutdownArenaMaster and the next event). */
    #define gGlobalObject gArenaMaster
    return gGlobalObject;
    #undef gGlobalObject
}

#pragma cplusplus on
extern "C" void resetArenaEventState(void) {
    /* Reset the arena-event master (vtable slot f2), clear the shared float block and the
       event-active flag, refresh the selected contest entry, then restart the mode timer. */
    extern float sArenaSharedFloats[];
    extern char arenaEventActive;
    extern float modeTimer;
    extern float zeroF32;
    extern void updateSelectedContestEntry(void);

    ((Dummy_801B8318 *)gArenaMaster)->f2();
    sArenaSharedFloats[0] = zeroF32;
    arenaEventActive = 0;
    sArenaSharedFloats[1] = zeroF32;
    sArenaSharedFloats[2] = zeroF32;
    sArenaSharedFloats[3] = zeroF32;
    sArenaSharedFloats[4] = zeroF32;
    sArenaSharedFloats[5] = zeroF32;
    sArenaSharedFloats[6] = zeroF32;
    sArenaSharedFloats[7] = zeroF32;
    updateSelectedContestEntry();
    modeTimer = zeroF32;
}
#pragma cplusplus off
/* No operation. */
/* Empty placeholder in the ArenaMaster module; no callers found. */ void noopArenaMasterStub(void) {

}

#pragma cplusplus on
/* Per-frame arena event tick: run the master's update (vtable slot 0x0C), advance the
 * screen's contest sub-task, then step modeTimer by frameTimeStep while the master's
 * slot-0x24 timing check says timing is on, and hold modeTimer at zero otherwise. */
extern "C" void updateArenaEventMode(void) {
    extern void advanceContestSubTask(void);
    extern float modeTimer;
    extern float zeroF32;
    extern float frameTimeStep;
    /* Arena-master slots used here; MWCC keeps two hidden vtable entries, so update
     * sits at vtable+0x0C and the timing check at vtable+0x24. */
    struct ArenaMasterTick {
        virtual void d0();
        virtual void update();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual void d5();
        virtual void d6();
        virtual int isTimingOn();
    };

    ((ArenaMasterTick *)gArenaMaster)->update();
    advanceContestSubTask();
    if (((ArenaMasterTick *)gArenaMaster)->isTimingOn() != 0)
        modeTimer += frameTimeStep;
    else
        modeTimer = zeroF32;
}
#pragma cplusplus off
/* No-op stub in the arena-event unit: nothing references it and the body is
 * empty in this build. */
void noopStub801B8488(void) {
}

#pragma cplusplus on
/* Hand the race state to the arena-event master (gArenaMaster) via its vtable slot 0x14. */ extern "C" void sendRaceStateToArenaMaster(void *raceState) {
    /* Forward obj to the arena-event master (gArenaMaster) via its f3 vtable slot. */
    ((Dummy_801B8318 *)gArenaMaster)->f3(raceState);
}
#pragma cplusplus on
/* Forwards the current player index to the arena-event master (gArenaMaster) via its f17 vtable slot; called from updateHudForCurrentPlayer. */ extern "C" void notifyArenaMasterOfPlayer(void *playerIndex) {
    /* Forward the player index to the arena-event master (gArenaMaster) via its f17 vtable slot. */
    ((Dummy_801B8318 *)gArenaMaster)->f17(playerIndex);
}
#pragma cplusplus off
/* No operation. */
/* Empty placeholder in the ArenaMaster module; no callers found. */ void noopArenaMasterStub2(void) {

}

#pragma cplusplus on
/* Hand the current player to the arena-event master (gArenaMaster) via its vtable
 * slot 0x50 (f18): sendArenaEventForCurrentPlayer passes session->currentPlayer. */
extern "C" void sendPlayerToArenaMaster(void *playerIndex) {
    ((Dummy_801B8318 *)gArenaMaster)->f18(playerIndex);
}
#pragma cplusplus on
/* Forwards the player index to the arena-event master (gArenaMaster) via its f19 vtable slot; selectPlayerSession stores the result as the session player-flags word. */ extern "C" void queryArenaPlayerFlags(void *playerIndex) {
    /* Forward obj to the arena-event master (gArenaMaster) via its f19 vtable slot. */
    ((Dummy_801B8318 *)gArenaMaster)->f19(playerIndex);
}
#pragma cplusplus off
/* No-arg stub among the arena-event master wrappers: always reports 0 (false)
 * when there is no master state to supply a value. */
/* Arena-event master wrapper stub: always reports 0 (no master state to query). */ int isArenaMasterActive(void) {
    return 0;
}

#pragma cplusplus on
extern "C" void activateArenaEventMaster(void) {
    /* Mark the arena-event master active (arenaEventActive = 1) and invoke its activate
     * method (vtable slot 0x28, f4) on the global master object (gArenaMaster). */
    arenaEventActive = 1;
    ((Dummy_801B8318 *)gArenaMaster)->f4();
}
#pragma cplusplus off
extern char arenaEventActive;
/* Returns the arena-event master's active flag (gArenaEventActive). */
char isArenaEventActive(void) {
    return arenaEventActive;
}

#pragma cplusplus on
/* Hand obj on to the arena-event master (gArenaMaster) through its vtable slot
 * 0x28: ZoneMaster's callSlot1CIfArenaEventActive runs obj's own slot 0x1C while the master is
 * active (arenaEventActive), and the "null_amaster" answer is a plain 1.  Nothing is
 * handed on, and 0 comes back, while the screen's challenge sub-task reports
 * itself finished (isSubTaskChallengeOver, that object's vtable slot 0x24). */
/* Forward obj to the arena master's vtable slot 0x28, or return 0 if the challenge sub-task is finished. */ extern "C" int forwardObjectToArenaMaster(void *obj) {
    extern int isSubTaskChallengeOver(void);
    if (isSubTaskChallengeOver() != 0) return 0;
    return ((ArenaMaster *)gArenaMaster)->d8(obj);
}
/* Return 1 if the global object accepts arg0 and isChallengeSubTaskClear reports clear. */
/* Return 1 when the arena master accepts carIndex (vtable slot 0x24) and the challenge sub-task is clear (isChallengeSubTaskClear == 0). */ extern "C" int isArenaSlotAvailable(int carIndex) {
    extern int isChallengeSubTaskClear(void);
    int accepted = 0;
    if (((Dummy_801B8570 *)gArenaMaster)->d9(carIndex) != 0 && isChallengeSubTaskClear() == 0) accepted = 1;
    return accepted;
}

#pragma cplusplus on
/* Forward f7 to the current arena-event master via its vtable slot. */
extern "C" int isArenaEventOver(void) {
    /* Query the current arena-event master's "event over" slot (vtable +0x24):
     * the zone master answers with allActiveZoneEntriesExpired, the ring-challenge
     * master with isRingChallengeRoundOver, the crush master with isCrushRoundTimeSet,
     * the betamaster with isArenaActiveWithNoRacerMatch, and the null master with 0. */
    return ((Dummy_801B8318 *)gArenaMaster)->f7();
}
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void forwardContactToArenaMaster(void *arg0, void *arg1, void *arg2, void *arg3) {
    /* Forward four arguments to slot d34 of the current arena master object. */
    ((Dummy_801B8874 *)gArenaMaster)->d34(arg0, arg1, arg2, arg3);
}
#pragma scheduling on
/* Forward two arguments to the current arena master's vtable slot f36. */ extern "C" void forwardTwoArgsToArenaMaster(void *arg0, void *arg1) {
    /* Forward two arguments to the current arena master's vtable slot f36. */
    ((Dummy_801B8318 *)gArenaMaster)->f36(arg0, arg1);
}
#pragma cplusplus on
/* If the active contest entry handles the request, report blocked (1); otherwise forward
 * the placement args to arena-master vtable slot 0xa0 and return its result. */
extern "C" int amasterQueryPlacement(void *placement, int slot, int startType) {
    struct ArenaMasterPlacement {
        virtual void d0();  virtual void d1();   virtual void d2();  virtual void d3();
        virtual void d4();  virtual void d5();   virtual void d6();  virtual void d7();
        virtual void d8();  virtual void d9();   virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13();  virtual void d14(); virtual void d15();
        virtual void d16(); virtual void d17();  virtual void d18(); virtual void d19();
        virtual void d20(); virtual void d21();  virtual void d22(); virtual void d23();
        virtual void d24(); virtual void d25();  virtual void d26(); virtual void d27();
        virtual void d28(); virtual void d29();  virtual void d30(); virtual void d31();
        virtual void d32(); virtual void d33();  virtual void d34(); virtual void d35();
        virtual void d36(); virtual void d37();
        virtual int call(int, int, int);
    };
    extern int queryContestEntryHandle(void);
    if (queryContestEntryHandle() != 0) return 1;
    return ((ArenaMasterPlacement *)gArenaMaster)->call((int)placement, slot, startType);
}
/* Forwards an object to virtual slot f41 of the current arena-event master object. */
/* Notifies the arena-event master (gArenaMaster) about a truck/driver via its f41 vtable slot (per-truck reset hook). */ extern "C" void notifyArenaMasterOfTruck(void *truck) {
    ((Dummy_801B8318 *)gArenaMaster)->f41(truck);
}
#pragma cplusplus on
/* Forward to a virtual handler, scale the float at +0x50 by damageFactor, then call noopForwardAndScaleTuning with the original value. */
/* Forward (driverId, tuning) to arena-master vtable slot 0xB4, scale tuning coefficient float[20] (+0x50) by damageFactor, then call the empty stub noopForwardAndScaleTuning with the pre-scale value. */ extern "C" void amasterForwardAndScaleTuning(int driverId, void *tuning) {
    extern float damageFactor;
    extern void noopForwardAndScaleTuning(int, void *, float);
    register float value;
    ((Dummy_801B8318 *)gArenaMaster)->f43(driverId, tuning);
    value = *(float *)((char *)tuning + 0x50);
    *(float *)((char *)tuning + 0x50) = value * damageFactor;
    noopForwardAndScaleTuning(driverId, tuning, value);
}
#pragma cplusplus on
extern "C" int queryArenaMasterState(int request) {
    /* Sends arg0 to the arena-event master (vtable slot 0xB8 / call1) and returns
       nonzero when its follow-up query (slot 0xE4 / call2) returns 0. */
    struct Dummy_801B8728 {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual void d5();
        virtual void d6();
        virtual void d7();
        virtual void d8();
        virtual void d9();
        virtual void d10();
        virtual void d11();
        virtual void d12();
        virtual void d13();
        virtual void d14();
        virtual void d15();
        virtual void d16();
        virtual void d17();
        virtual void d18();
        virtual void d19();
        virtual void d20();
        virtual void d21();
        virtual void d22();
        virtual void d23();
        virtual void d24();
        virtual void d25();
        virtual void d26();
        virtual void d27();
        virtual void d28();
        virtual void d29();
        virtual void d30();
        virtual void d31();
        virtual void d32();
        virtual void d33();
        virtual void d34();
        virtual void d35();
        virtual void d36();
        virtual void d37();
        virtual void d38();
        virtual void d39();
        virtual void d40();
        virtual void d41();
        virtual void d42();
        virtual void d43();
        virtual void call1(int);
        virtual void d45();
        virtual void d46();
        virtual void d47();
        virtual void d48();
        virtual void d49();
        virtual void d50();
        virtual void d51();
        virtual void d52();
        virtual void d53();
        virtual void d54();
        virtual int call2();
    };
    ((Dummy_801B8728 *)gArenaMaster)->call1(request);
    return ((Dummy_801B8728 *)gArenaMaster)->call2() == 0;
}
/* Notify the arena-event master (gArenaMaster) that the arena event was enabled, via its f46 vtable slot (called by setArenaEventReplayFlag). */ extern "C" void notifyArenaMasterEventEnabled(void) {
    /* Forward the f46() virtual call to the arena-event master object (gArenaMaster). */
    ((Dummy_801B8318 *)gArenaMaster)->f46();
}
#pragma cplusplus on
/* Forward the arena-event master's stop handler (its f47 vtable slot); disableArenaEvent calls this to end the event. */ extern "C" void stopArenaEventMaster(void) {
    /* Forward the f47() virtual call to the arena-event master object (gArenaMaster). */
    ((Dummy_801B8318 *)gArenaMaster)->f47();
}
#pragma cplusplus on
/* Return 1 when the contest sub-task is finished (checkContestSubTaskFinished), else forward (playerIndex, param) to the arena master's vtable slot 0x8C. */ extern "C" int sendUiEventToArenaMaster(int playerIndex, int param) {
    /* Forward the call to the global UI object's vtable method at offset 0x8C, or return 1 if input is blocked. */
    struct UiObjectVTable_801B87A0 {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual void d5();
        virtual void d6();
        virtual void d7();
        virtual void d8();
        virtual void d9();
        virtual void d10();
        virtual void d11();
        virtual void d12();
        virtual void d13();
        virtual void d14();
        virtual void d15();
        virtual void d16();
        virtual void d17();
        virtual void d18();
        virtual void d19();
        virtual void d20();
        virtual void d21();
        virtual void d22();
        virtual void d23();
        virtual void d24();
        virtual void d25();
        virtual void d26();
        virtual void d27();
        virtual void d28();
        virtual void d29();
        virtual void d30();
        virtual void d31();
        virtual void d32();
        virtual int method(int, int);
    };
    extern int checkContestSubTaskFinished(void);
    if (checkContestSubTaskFinished() != 0) {
        return 1;
    }
    return ((UiObjectVTable_801B87A0 *)gArenaMaster)->method(playerIndex, param);
}
#pragma cplusplus off
/* No-arg stub among the arena-event master wrappers: always reports 0 (false)
 * where a master or system state would otherwise supply a result. */
/* Stub arena-event master query wrapper: always reports 0. */ int isArenaMasterQueryStub(void) { return 0; }

#pragma cplusplus on
/* Forward the f31() virtual call to the arena-event master object (gArenaMaster). */
/* Query the arena-event master (gArenaMaster) via its vtable slot 0x84 (f31); the caller treats a zero return as "set the overlay's ready flag". */ extern "C" void queryArenaMasterVirtual84(void) {
    ((Dummy_801B8318 *)gArenaMaster)->f31();
}
#pragma cplusplus on
/* Forward to the arena-event master (gArenaMaster) via its f14 vtable slot. */
/* Draw pass for the arena-event master (gArenaMaster): forwards to its vtable slot 0x40 (f14); called from drawWorldGeometryPass. */ extern "C" void drawArenaMaster(void) {
    ((Dummy_801B8318 *)gArenaMaster)->f14();
}
#pragma cplusplus on
/* Run the arena-event master's torch-fire effect pass (vtable slot 0x44, f15); called per view from drawPlayerEffects. */ extern "C" void drawTorchEffects(void) {
    /* Forward to the arena-event master (gArenaMaster) via its f15 vtable slot. */
    ((Dummy_801B8318 *)gArenaMaster)->f15();
}
#pragma cplusplus on
/* Query the arena-event master (gArenaMaster) via its vtable slot 0x34 (f11); callers treat a zero return as "set the overlay's ready flag". */ extern "C" void queryArenaMasterVirtual34(void) {
    /* Forward to the arena-event master (gArenaMaster) via its f11 vtable slot. */
    ((Dummy_801B8318 *)gArenaMaster)->f11();
}
#pragma cplusplus on
/* Forwards the timer-state word to the arena-event master (gArenaMaster) via its f13 vtable slot, passing its result through (checkCountdownTimerTrigger reads it). */ extern "C" void forwardTimerStateToArenaMaster(void *timerState) {
    /* Forward obj to the arena-event master (gArenaMaster) via its f13 vtable slot. */
    ((Dummy_801B8318 *)gArenaMaster)->f13(timerState);
}
/* Awards-list draw step: if the challenge task is active, drawCurrentContestSubTask and report handled; otherwise forward to the arena master's slot 0x88 and return its result. */ extern "C" int drawAwardsStep(void) {
    /* If a certain system state is active, run its handler and report handled; otherwise forward to slot 0x88 of gArenaMaster. */
    extern int isChallengeTaskActive(void);
    extern void drawCurrentContestSubTask(void);
    if (isChallengeTaskActive() != 0) {
        drawCurrentContestSubTask();
        return 1;
    }
    return ((Dummy_801B8874 *)gArenaMaster)->d32();
}
#pragma cplusplus on
/* If a specific state is active, run its handler; otherwise forward to the arena master vtable slot f12. */
extern "C" void getGreenFlagDelay(void) {
    extern int isChallengeTaskActive(void);
    extern void getChallengeGreenFlagDelay(void);
    if (isChallengeTaskActive() != 0) {
        getChallengeGreenFlagDelay();
        return;
    }
    ((Dummy_801B8318 *)gArenaMaster)->f12();
}
extern "C" int queryArenaMasterPostRaceOverlay(void) {
    /* Query the arena-event master (gArenaMaster) via its f30 vtable slot; the HUD
     * overlay setup builds the PostRaceOverlay on a nonzero answer. */
    return ((Dummy_801B8318 *)gArenaMaster)->f30();
}
#pragma cplusplus on
/* Ask the arena-event master (gArenaMaster, vtable slot 0x30 / f10) whether the pre-race overlay should be shown; the overlay setup creates "PreRaceOverlay" when it returns nonzero. */ extern "C" void shouldShowPreRaceOverlay(void) {
    /* Forward to the arena-event master (gArenaMaster) via its f10 vtable slot. */
    ((Dummy_801B8318 *)gArenaMaster)->f10();
}
#pragma cplusplus on
#pragma scheduling invalid_target
/* Forward a per-slot request to the arena master's f42 vtable method, which
 * validates it (the tail call returns its status: nonzero rejects the request). */
/* Forward a per-slot request to the arena master's f42 vtable method; it validates and returns the status (nonzero rejects). */ extern "C" void forwardSlotRequest(void *slot, void *req, void *reqFlags) {
    ((Dummy_801B8318 *)gArenaMaster)->f42(slot, req, reqFlags);
}
#pragma scheduling on
#pragma cplusplus off
/* Returns element @p index of the shared float array at sArenaSharedFloats. */
/* Read one of the eight arena-event shared floats (sArenaSharedFloats) by index; zeroed by shutdownArenaMaster/resetArenaEventState. */ float getArenaSharedFloat(int index) {
    extern float sArenaSharedFloats[];
    return sArenaSharedFloats[index];
}

extern float sArenaSharedFloats[];
/* Sets element @p index of the shared float array at sArenaSharedFloats to @p value. */
/* Store a float into the arena shared float block (sArenaSharedFloats) at the given index. */ void setArenaSharedFloat(int index, float value) {
    sArenaSharedFloats[index] = value;
}

#pragma cplusplus on
#pragma cplusplus on
/* Forward the f25() virtual call (vtable slot 0x6C) to the arena-event master object gArenaMaster; no direct source callers found. */ extern "C" void invokeArenaMasterVirtualF25(void) {
    /* Forward the f25() virtual call to the arena-event master object (gArenaMaster). */
    ((Dummy_801B8318 *)gArenaMaster)->f25();
}
#pragma cplusplus on
/* Forward the f26() virtual call to the arena-event master object gArenaMaster. */ extern "C" void invokeArenaMasterVirtualF26(void) {
    /* Forward the f26() virtual call to the arena-event master object gArenaMaster. */
    ((Dummy_801B8318 *)gArenaMaster)->f26();
}
#pragma cplusplus off
extern int fn_80128668(void);
extern void* gArenaMaster;
#pragma cplusplus on
/* Forward the f27() virtual call (vtable slot 0x74) to the arena-event master object gArenaMaster; no direct source callers found. */ extern "C" void invokeArenaMasterVirtualF27(void) {
    /* Forward the f27() virtual call to the arena-event master object gArenaMaster. */
    ((Dummy_801B8318 *)gArenaMaster)->f27();
}
#pragma cplusplus on
/* Forward the f28() virtual call (vtable slot 0x78) to the arena-event master object gArenaMaster; no direct source callers found. */ extern "C" void invokeArenaMasterVirtualF28(void) {
    /* Forward the f28() virtual call to the arena-event master object gArenaMaster. */
    ((Dummy_801B8318 *)gArenaMaster)->f28();
}
#pragma cplusplus on
/* Forwards obj to the arena-event master (gArenaMaster) via its f29 (slot 0x74) vtable slot; no direct callers found in matched code. */ extern "C" void forwardObjectToArenaMasterSlot29(void *obj) {
    /* Forward obj to the arena-event master (gArenaMaster) via its f29 vtable slot. */
    ((Dummy_801B8318 *)gArenaMaster)->f29(obj);
}
#pragma cplusplus off
/* True once the mode timer has passed the 4.0f intro-end threshold (twin of modeTimerPastIntro). */ int isIntroOver(void) {
    /* True once the mode timer has passed the intro-end threshold. */
    extern float modeTimer;
    extern float sIntroEndThreshold;
    return modeTimer > sIntroEndThreshold;
}

/* True once the mode timer has passed the intro-end threshold (4.0f). */ int modeTimerPastIntro(void) {
    /* True once the mode timer (modeTimer) has passed the intro-end
     * threshold (sIntroEndThreshold). */
    extern float modeTimer;
    extern float sIntroEndThreshold;
    return modeTimer > sIntroEndThreshold;
}

extern float modeTimer;
extern float sIntroEndThreshold;
extern void checkAwardGate(int, int, int);
/* Callback adapter: ignores its user-data pointer and forwards the id and event id to the event gate with event category 2. */
/* Event-dispatcher adapter: ignore user data and pass (progressId, eventId) to the award gate as category 2. */ void forwardEventToAwardGate(void* context, int progressId, int eventId) {
    checkAwardGate(progressId, eventId, 2);
}

#pragma cplusplus on
/* While the arena event is active (arenaEventActive), call obj's virtual slot 0x1C and return its result; otherwise return 0. */ extern "C" int callSlot1CIfArenaEventActive(void *obj) {
    /* While the arena-event master is active (arenaEventActive), forward to obj's
       virtual slot 0x1C and return its answer; otherwise return 0. */
    struct ZoneTarget {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual int slot1C();
    };
    if (*(unsigned char *)&arenaEventActive != 0) {
        return ((ZoneTarget *)obj)->slot1C();
    }
    return 0;
}
/* While an arena event is active (arenaEventActive), ask obj through virtual slot 0x20
 * and return its answer; when no event is running, return 0. */
/* While the arena event is active (arenaEventActive), call obj's virtual slot 0x20 and return its result; otherwise return 0. */ extern "C" int callSlot20IfArenaEventActive(void *obj) {
    struct ForwardTarget {
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual void d5();
        virtual int slot20();
    };
    if (*(unsigned char *)&arenaEventActive != 0) {
        return ((ForwardTarget *)obj)->slot20();
    }
    return 0;
}
#pragma cplusplus off
extern void Deity_submitSlotRequest(void *);
/* Callback adapter: ignores the owner/context pointer and forwards the slot index
 * to Deity_submitSlotRequest, which builds and submits the request for that slot. */
/* Callback adapter: ignores the owner pointer and forwards the slot index to Deity_submitSlotRequest. */ void submitDeitySlotByIndex(void *self, int slotIndex) {
    Deity_submitSlotRequest((void *)slotIndex);
}

/* Callback adapter: ignores the context pointer and forwards (item index, payload)
 * to Deity_submitItemRequest, which builds and submits a request for that item. */
/* Callback adapter: ignores the context pointer and forwards (item index, payload) to Deity_submitItemRequest. */ void submitItemRequestCallback(void *ctx, int itemIndex, int payload) {
    extern void Deity_submitItemRequest(int, int);
    Deity_submitItemRequest(itemIndex, payload);
}

/* Callback adapter: ignores the context pointer and forwards the summary-buffer
 * pointer to buildCompetitorResultTable, which fills a competitor result table there. */
/* Callback adapter: drop the context pointer and fill the competitor result table that buildCompetitorResultTable builds from `buffer`. */ void competitorResultTableThunk(void *unusedContext, int summaryBuffer) {
    extern void buildCompetitorResultTable(void *);
    buildCompetitorResultTable((void *)summaryBuffer);
}

/* Callback: construct the default "csubtasktmgr" challenge sub-task manager;
 * the zero argument selects constructSubtaskTmgr's default-construction path. */
void constructDefaultSubtaskTmgr(void) {
    extern void constructSubtaskTmgr(int);
    constructSubtaskTmgr(0);
}

int deleteObjectIfHeapFlagged(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Default boolean method for the arena-event master: reports true (1). */
/* Default arena-event master boolean method: always reports true (1). */ int defaultArenaEventEnabledFlag(void) { return 1; }

/* Null arena-event master ("null_amaster", vtable nullAmasterVtable slot +0x10):
 * no-op virtual method. */
/* No-op virtual method (nullAmasterVtable slot +0x10) of the null arena-event master. */ void nullAmasterNoopMethod(void) {

}

/* Null arena-event master ("null_amaster", vtable nullAmasterVtable slot +0x0C):
 * no-op virtual method. */
void nullAmasterSlot0CNoop(void) {
}

/* Null arena-event master virtual method (nullAmasterVtable slot +0x20): reports true (1). */
/* Null arena-event master virtual method (nullAmasterVtable slot +0x20): always reports true. */ int nullAmasterAlwaysTrue(void) { return 1; }

/* "null_amaster" body for the arena-master vtable slot +0x24 (the isArenaEventOver
 * query): the null object never owns an event, so it always answers 0. */
int nullAmasterEventNeverOver(void) { return 0; }

/* Null arena-event master virtual method (vtable nullAmasterVtable): no-op. */
/* Null arena-event master virtual method (vtable nullAmasterVtable): no-op. */ void noopAmasterVirtual(void) {

}

/* No-op stub. */
/* Unreferenced no-op stub in the arena-master unit's run of empty blr stubs. */ void noopStub801B8AF0(void) {

}

/* No-op stub in the arena-event unit: no vtable or caller references it and the
 * body is empty in this build. */
void noopStub801B8AF4(void) {
}

/* No-op stub in the arena-event unit: no vtable or caller references it and the
 * body is empty in this build. */
void noopStub801B8AF8(void) {
}

/* No-op stub. */
/* Empty placeholder in the ArenaMaster module; no callers found. */ void noopArenaMasterStub3(void) {

}

/* Returns the arena event's intro-end threshold (4.0), the fixed value the mode
 * timer modeTimer is compared against to decide when its intro phase is over. */
float getArenaIntroEndThreshold(void) {
    return sIntroEndThreshold;
}

extern int getRecordEntryCount(void);
/* Returns a status flag word: 0x160B when the stored record count exceeds one,
 * otherwise 0x564B. */
int getDriverCountStatusWord(void) {
    int recordCount = getRecordEntryCount();
    int statusFlags;
    if (recordCount > 1) {
        statusFlags = 0x160B;
    } else {
        statusFlags = 0x564B;
    }
    return statusFlags;
}

/* Default "yes" method of the arena-event master ("amaster") classes: reports 1
 * without reading the object.  The "null_amaster" (vtable nullAmasterVtable) uses
 * the same one-instruction shape for its slots +0x28 / +0x2C (nullAmasterAlwaysTrueAt28 and
 * nullAmasterDefaultAlwaysTrue), where the real event masters answer with callSlot1CIfArenaEventActive and
 * callSlot20IfArenaEventActive. */
/* Default arena-event master "yes" virtual method: always reports true without reading the object. */ int amasterDefaultAlwaysTrue(void) { return 1; }

/* Null arena-event master virtual method ("null_amaster" vtable nullAmasterVtable,
 * slot +0x28): reports true (1) as its default boolean result. */
/* Null arena-event master virtual method (nullAmasterVtable slot +0x28): always returns true. */ int nullAmasterAlwaysTrueAt28(void) { return 1; }

/* Null arena-event master virtual method ("null_amaster" vtable nullAmasterVtable,
 * slot +0x2C): reports true (1) as its default boolean result. */
/* Null arena-event master virtual (nullAmasterVtable slot +0x2C): always reports true. */ int nullAmasterDefaultAlwaysTrue(void) { return 1; }

/* Constant "return false" stub, alongside the always-true stubs amasterDefaultAlwaysTrue,
 * nullAmasterAlwaysTrueAt28 and nullAmasterDefaultAlwaysTrue; a default boolean method result. */
/* Constant false-returning stub: default boolean method of the arena-master interface. */ int amasterDefaultAlwaysFalse(void) { return 0; }

