

#include <types.h>

extern f32 PSVECDotProduct(const void *, const void *);
extern f32 lbl_805620C0, lbl_805620C4, lbl_805620C8, lbl_805620CC;
extern int __cntlzw(unsigned int);

typedef s32 M2C_UNK;
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))
#endif
#ifndef M2C_BITWISE
#define M2C_BITWISE(type, expr) ((type)(expr))
#endif

extern void LoadBoolOptionValue(void *, void *, void *);
extern s32 getCarIndex(void *);
extern void *memset(void *, int, u32);
extern void *memcpy(void *, const void *, u32);
extern char lbl_80332E70[];
extern s32 s_optionFlags;
typedef struct VObj318 { void **vtbl; } VObj318;
/* "Hybrid" object (0x3C bytes, name lbl_8055A470, built by createHybrid): owns two
 * driver objects and keeps one of them active at +0x10 (see setHybridActiveDriver). */
typedef struct Hybrid {
    /* 0x00 */ void *vtable;
    /* 0x04 */ void *field4;
    /* 0x08 */ void *gameDriver;  /* AI / park driver made by allocAIDriver & co. */
    /* 0x0C */ void *inputDriver; /* player input driver (constructPlayerDriver) */
    /* 0x10 */ void *activeDriver;
    /* 0x14 */ char pad14[0x0C];
    /* 0x20 */ void *racerObject;    /* racer this hybrid drives (see initCarParameters) */
    /* 0x24 */ char pad24[0x04];
    /* 0x28 */ s32 carIndex;         /* index into sCarTable (gCarRecordTable); 0x10000 when created */
    /* 0x2C */ char pad2C[0x0C];
    /* 0x38 */ u8 carRecordDirty;    /* set by createHybrid; cleared by rebindHybridToInputDriver */
    /* 0x39 */ char pad39[0x03];
} Hybrid;
#define VCALL0(o, off, ret) ((ret (*)(void *))((VObj318 *)(o))->vtbl[(off) / 4])(o)
extern void noopRacerRebindHook(int);
extern void resetCarTableRecord(int);

extern int getHybridInputDriver(void *);

extern float gConstFloatZero;
extern float gConstFloatOne;
extern float gByteMax;
extern float gConstFloatHalf;
extern int gFrameCount;
extern int gReplayFrameCount;
extern f32 sCurrentGameTime;
extern f32 gSteeringMin;
extern f32 lbl_80562088;
extern f32 lbl_80562094;
extern f32 lbl_80562098;
extern f32 lbl_8056209C;
extern f32 lbl_805620A0;
extern f32 gSteeringSpan;
extern f32 lbl_805620A8;
extern u8 lbl_8055E529;
extern f32 getFramePlayerSpeed(void *);
extern s32 forwardObjectToArenaMaster(s32);
extern s32 isJumpCamSlotActive(s32);
extern s32 isPaHintOptionSet(void);
extern s32 setGameFrameCount(s32);
extern void __AXDSPInitCallback_801769E0(void);
extern s32 isReplayPlayback(void);
extern int quantizeToHalfwordLevel(float, float, float);
extern void DBPrintf_801797A8(const char *, ...);
extern int quantizeTo4BitLevel(float, float, float);
extern int quantizeToByteLevel(float, float, float);
extern int getDriverRecord(void *);
extern void *getArenaMaster(void);
extern s32 isBooleanFlagValue(s32);
extern s32 isTileClearAtPosition(void *);
extern s32 getMenuHoldsGamePrevFrame(void);
extern void notifyArenaMasterOfTruck(s32);
extern u8 lbl_8055E522;
__declspec(section ".data") extern f32 s_floatEpsilon;
extern char lbl_80332EC4[];
extern double fabs(double);
extern double __fabs(double);
void setHybridActiveDriver(int, int);
int isIntroOver(void);
extern s32 isReplayModeActive(void);
extern void noopHybridResetHook(void);
extern f32 lbl_805620BC;
extern char lbl_804349B0[];
extern char lbl_80332F40[];
extern s32 lbl_8055A478;
extern u8 lbl_8055E528;
extern void *operatorNew(s32, const void *);
extern void *getOrCreateDriverInterface(s32);
extern void *getDeitySlot(s32);
extern s32 isProfileOptionSet(void);
#pragma scheduling invalid_target
extern s32 operatorNewArray(s32, void *);
extern s32 getPlayerEntryCount(void);
extern void Abend_Log(const char *, ...);
extern char lbl_80332E94[], lbl_80332EA0[];
#define sReplayPktAllocName lbl_80332E94 /* "replaypkt": allocation name for the replay buffers */
#define sReplayAllocLog     lbl_80332EA0 /* "playcar: allocating %dK for replay" */
#define sReplayPktBuffers   lbl_804349B0 /* one replay-packet buffer per player */
#pragma use_lmw_stmw off
#pragma inline off(allocReplayBuffers)
#pragma cplusplus on
extern "C" void *getRaceStateBlock(void);
extern "C" void *getArenaMaster(void);
extern "C" unsigned char lbl_8055E522;
extern "C" void *operatorNew(s32, const void *);
extern "C" void constructPlayerDriver(void *);
extern "C" void *createHybrid(void *, s32, s32);
extern "C" void *allocAIDriver(void);
extern "C" void *getAiDriver(int);
extern "C" void *createParkDriver(void);
extern "C" void *constructLocalCar(void *, void *);
extern "C" char lbl_80332E70[];
extern "C" char lbl_80332E80[];
extern "C" char lbl_8055A470[7];
/* Builds the local player's car for a race.
 * The current game mode's master object (getArenaMaster, one of the masters chosen by
 * createArenaMaster from the mode id in the session settings record) says which driver
 * object drives the car; when it has none, one is made here: an AI driver
 * ("AIDriver", allocAIDriver) for modes flagged 0x100 or for the 0x180201 mode,
 * otherwise a park driver ("ParkDriver", createParkDriver).
 * Then, in order: the player's input driver ("PlayerDriver", constructPlayerDriver), the
 * "Hybrid" that ties the driver to that input driver (createHybrid) and finally the
 * car itself ("LocalCar (player)", constructLocalCar) built on top of the hybrid.
 * Also latches bit 8 of the mode word into lbl_8055E522, which the 0x180304 mode
 * always clears. */
extern "C" void createLocalPlayerCar(void) {
    class ModeMaster {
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
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void f21();
        virtual void f22();
        virtual void f23();
        virtual void f24();
        virtual void f25();
        virtual void f26();
        virtual void f27();
        virtual void f28();
        virtual void f29();
        virtual void f30();
        virtual void f31();
        virtual void f32();
        virtual void f33();
        virtual void f34();
        virtual void f35();
        virtual void f36();
        virtual void f37();
        virtual void f38();
        virtual void f39();
        virtual void f40();
        virtual void f41();
        virtual void f42();
        virtual void f43();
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
        virtual int getDriver();
    };
    /* Session settings record: [0] = manager id, [1] = game mode id/flags.
     * session is reused for the PlayerDriver once the record has been read. */
    void *session = getRaceStateBlock();
    void *hybrid;
    void *driver;
    driver = (void *)((ModeMaster *)getArenaMaster())->getDriver();
    lbl_8055E522 = (unsigned char)((((unsigned int *)session)[1] >> 8) & 1);
    if (((unsigned int *)session)[1] == 0x180304) lbl_8055E522 = 0;
    if (driver == 0) {
        unsigned int mode = ((unsigned int *)session)[1];
        if ((mode & 0x100) != 0) driver = allocAIDriver();
        else if (mode == 0x180201) driver = getAiDriver(mode);
        else driver = createParkDriver();
    }
    session = operatorNew(0x44, lbl_80332E70);
    if (session != 0) session = ((void *(*)(void *))constructPlayerDriver)(session);
    hybrid = operatorNew(0x3C, lbl_8055A470);
    if (hybrid != 0) hybrid = createHybrid(hybrid, (s32)driver, (s32)session);
    {
        void *car = operatorNew(0x2844, lbl_80332E80);
        if (car != 0) constructLocalCar(car, hybrid);
    }
}
#pragma cplusplus reset

/* Allocate a 0x46500-byte replay-packet buffer for every player and log the total KB allocated. */
void allocReplayBuffers(void) {
    s32 playerCount = getPlayerEntryCount();
    s32 *bufferSlot = (s32 *)sReplayPktBuffers;
    s32 player = 0;
    while (player < playerCount) {
        *bufferSlot = operatorNewArray(0x46500, sReplayPktAllocName);
        bufferSlot++;
        player++;
    }
    Abend_Log(sReplayAllocLog, ((u32)(playerCount * 0x8CA0) >> 7) & 0x3FFFFF);
}
#pragma use_lmw_stmw reset
/* Free and clear every tracked hybrid object slot (count from getPlayerEntryCount). */ void releaseHybridResources(void) {
    /* Release each tracked object slot (count from getPlayerEntryCount) and clear the slot table. */
    s32 count = getPlayerEntryCount();
    register s32 *slot = (s32 *)lbl_804349B0;
    register s32 index;
    for (index = 0; index < count; slot++, index++) {
        freeNewArrayBlock(*slot);
        *slot = 0;
    }
}
#pragma scheduling on
/* Non-zero once the live frame counter has run past the recorded replay length, or the intro timer has elapsed. */
int isFrameLimitReached(void) {
    int result = 0;
    if (gFrameCount + 1 >= gReplayFrameCount || isIntroOver() != 0) result = 1;
    return result;
}

extern s32 getHybridTimingBaseMs(void);
#pragma dont_inline allocReplayBuffers
extern void allocReplayBuffers(void);
extern void noopHybridDisabledHook(void);
extern s32 isHybridFeatureEnabled();
extern u8 hybridVtable[];
extern void* hybridInstances[];
extern f32 lbl_8055A468, lbl_8055A46C;
extern s32 hybridCount;
extern u8 hybridWarnIssued, hybridWarnEnabled;
extern f64 lbl_80562070;
extern f32 sMsToSecFactor, sFiveSeconds, gConstFloatHalf;
#pragma dont_inline allocReplayBuffers
#pragma scheduling invalid_target
/* Initialize an object instance (vtable/registry/state), ensure related subsystems are ready, and seed timing/limit globals from a random value. */
/* Initializes a Hybrid instance: installs its vtable, registers it in hybridInstances (allocating replay buffers on the first one), stores the driver and session records, and seeds the timing/limit globals from a scaled random value. */ void* createHybrid(void* hybrid, s32 driver, s32 session) {
    f32 randScaled;
    f32 adjusted;
    f32 minLimit;
    s32 zeroInit = 0;

    *(void**)hybrid = hybridVtable;
    if (hybridCount == 0) ((void (*)(void))allocReplayBuffers)();
    hybridInstances[hybridCount++] = hybrid;
    ((u8*)hybrid)[0x38] = 1;
    hybridWarnIssued = (u8)zeroInit;
    hybridWarnEnabled = (u8)zeroInit;
    *(s32*)((u8*)hybrid + 8) = driver;
    *(s32*)((u8*)hybrid + 0xC) = session;
    *(s32*)((u8*)hybrid + 0x10) = zeroInit;
    *(s32*)((u8*)hybrid + 4) = zeroInit;
    *(s32*)((u8*)hybrid + 0x28) = 0x10000;
    if (isHybridFeatureEnabled() == 0) noopHybridDisabledHook();
    randScaled = sMsToSecFactor * (f32)getHybridTimingBaseMs();
    adjusted = randScaled - sFiveSeconds;
    minLimit = gConstFloatHalf;
    lbl_8055A46C = randScaled;
    minLimit = (minLimit > adjusted) ? minLimit : adjusted;
    lbl_8055A468 = minLimit;
    return hybrid;
}
#pragma scheduling on
extern void noopHybridTeardownHook();
extern int fn_80128668();

#pragma push
#pragma cplusplus on
#pragma dont_inline on
extern "C" void *destroyHybrid(void *self, s32 deleteFlag) {
    /* Hybrid scalar deleting destructor: reset the vtable, run the optional
       notification hook, destroy the three owned subobjects and clear their
       slots, then drop the live-object count (releasing all replay buffers
       when it reaches zero) and free this object when deleteFlag > 0. */
    struct V {
        virtual void v0(int); virtual void v1(int); virtual void v2(int); virtual void v3(int);
        virtual void v4(int); virtual void v5(int); virtual void v6(int); virtual void v7(int);
        virtual void v8(int); virtual void v9(int); virtual void v10(int); virtual void v11(int);
        virtual void v12(int); virtual void v13(int); virtual void v14(int); virtual void v15(int);
        virtual void v16(int); virtual void v17(int); virtual void v18(int); virtual void v19(int);
        virtual void v20(int); virtual void v21(int); virtual void v22(int); virtual void v23(int);
        virtual void v24(int); virtual void v25(int); virtual void v26(int); virtual void v27(int);
        virtual void v28(int); virtual void v29(int); virtual void v30(int);
    };
    s32 liveCount;
    V *subobject;
    if (self != 0) {
        *(void **)self = hybridVtable;
        if (isHybridFeatureEnabled() != 0) noopHybridTeardownHook();
        subobject = *(V **)((char *)self + 4);
        if (subobject != 0) subobject->v30(1);
        subobject = *(V **)((char *)self + 8);
        *(void **)((char *)self + 4) = 0;
        if (subobject != 0) subobject->v0(1);
        subobject = *(V **)((char *)self + 0xC);
        *(void **)((char *)self + 8) = 0;
        if (subobject != 0) subobject->v0(1);
        *(void **)((char *)self + 0xC) = 0;
        liveCount = hybridCount - 1;
        hybridCount = liveCount;
        if (liveCount == 0) releaseHybridResources();
        if (deleteFlag > 0) fn_80128668(self);
    }
    return self;
}
#pragma pop
/* CodeWarrior scalar deleting-destructor helper: free `object` via operator delete when `deleteFlag` is positive, then return the pointer. */
int deleteObjectOnFlag(int object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void createReplayDriver(void *self, void *car, void *options) {
    /* Build the 0x24-byte replay-driver wrapper on self: allocate the inner
     * "repl_di" object, wire it to the mode's DriverInterface and replay-packet
     * buffer and cache four of its flags, then record the racer's deity slot,
     * the owning car and the mode. options+0x5C supplies the sign/zero pair
     * stored at +0x25/+0x26. */
    class DriverInterface {
    public:
        virtual u8 f0();
        virtual u8 f1();
        virtual u8 f2();
        virtual u8 f3();
        virtual u8 f4();
        virtual u8 f5();
        virtual u8 f6();
        virtual u8 f7();
        virtual u8 f8();
        virtual u8 f9();
        virtual u8 f10();
        virtual u8 f11();
        virtual u8 f12();
        virtual u8 f13();
        virtual u8 f14();
        virtual u8 f15();
        virtual u8 f16();
        virtual u8 f17();
        virtual u8 f18();
        virtual u8 f19();
        virtual u8 f20();
        virtual u8 get5c();
        virtual u8 get60();
        virtual u8 get64();
        virtual u8 get68();
    };
    class DeitySlot {
    public:
        virtual s32 f0();
        virtual s32 f1();
        virtual s32 f2();
        virtual s32 f3();
        virtual s32 get18();
    };
    class Callback8 {
    public:
        virtual void f0();
        virtual void call(void *, void *);
    };
    class CallbackC {
    public:
        virtual void f0();
        virtual void call(void *, void *);
    };
    s32 replayPkt;
    s32 mode;
    s32 racerSlot;
    void *replDi;
    DriverInterface *driver;
    DeitySlot *deity;
    Callback8 *callback8;
    CallbackC *callbackC;

    *(s32 *)((u8 *)self + 0x28) = *(u8 *)((u8 *)car + 0x260) & 3;
    replDi = operatorNew(0x24, &lbl_8055A478);
    if (replDi != 0) {
        mode = *(s32 *)((u8 *)self + 0x28);
        *(void **)replDi = lbl_80332F40;
        *(s32 *)((u8 *)replDi + 0x20) = mode;
        getPlayerEntryCount();
        *(s32 *)((u8 *)replDi + 0x1C) = 0x8CA0;
        replayPkt = ((s32 *)lbl_804349B0)[mode];
        *(s32 *)((u8 *)replDi + 0x18) = replayPkt;
        *(s32 *)((u8 *)replDi + 8) = replayPkt;
        *(void **)((u8 *)replDi + 4) = getOrCreateDriverInterface(mode);
        *(s32 *)((u8 *)replDi + 0xC) = 0;
        gReplayFrameCount = 0;
        if (isReplayModeActive() != 0) {
            driver = *(DriverInterface **)((u8 *)replDi + 4);
            *(u8 *)((u8 *)replDi + 0x11) = driver->get5c();
            driver = *(DriverInterface **)((u8 *)replDi + 4);
            *(u8 *)((u8 *)replDi + 0x12) = driver->get64();
            driver = *(DriverInterface **)((u8 *)replDi + 4);
            *(u8 *)((u8 *)replDi + 0x13) = driver->get60();
            driver = *(DriverInterface **)((u8 *)replDi + 4);
            *(u8 *)((u8 *)replDi + 0x14) = driver->get68();
        }
    }
    *(void **)((u8 *)self + 4) = replDi;
    *(void **)((u8 *)*(void **)((u8 *)self + 0xC) + 0x38) = replDi;
    *(bool *)((u8 *)self + 0x25) = *(s32 *)((u8 *)options + 0x5C) == 0;
    {
        s32 value = *(s32 *)((u8 *)options + 0x5C);
        s32 negative = -value;
        *(void **)((u8 *)self + 0x20) = car;
        *(u8 *)((u8 *)self + 0x26) = (u32)(negative | value) >> 31;
    }
    racerSlot = *(s32 *)((u8 *)car + 0x1EC);
    *(s32 *)((u8 *)self + 0x1C) = racerSlot;
    deity = (DeitySlot *)getDeitySlot(racerSlot);
    *(void **)((u8 *)self + 0x14) = deity;
    *(s32 *)((u8 *)self + 0x18) = deity->get18();
    callback8 = *(Callback8 **)((u8 *)self + 8);
    callback8->call(car, options);
    callbackC = *(CallbackC **)((u8 *)self + 0xC);
    callbackC->call(car, options);
    if (isProfileOptionSet() != 0) {
        lbl_8055E528 = 1;
    }
}
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma cplusplus on
/* Store a source object on the Hybrid at +0x20, copy the source's cached word at +0x1EC, then notify the driver (+8) and session (+0xC) through vtable slot 0x10. */ extern "C" void setHybridSource(void *hybrid, void *source) {
    struct Dummy0 {
        virtual void v0();
        virtual void v1();
        virtual void v2();
    };
    struct Dummy1 {
        virtual void v0();
        virtual void v1();
        virtual void v2(void *);
    };
    Dummy0 *childA;
    Dummy1 *childB;

    /* Stores the source on the target, copies its cached value, and notifies both children. */
    *(void **)((char *)hybrid + 0x20) = source;
    *(s32 *)((char *)hybrid + 0x1C) = *(s32 *)((char *)source + 0x1EC);
    childA = *(Dummy0 **)((char *)hybrid + 8);
    childA->v2();
    childB = *(Dummy1 **)((char *)hybrid + 0xC);
    childB->v2(source);
}

extern "C" int isReplayMode(void);
extern "C" int isPhysicsReady(void);
extern "C" unsigned char lbl_8055E521;
#pragma cplusplus on
/* Returns the hybrid's status: the active sub-driver's status word, plus 0x10 while
 * the hybrid is still warming up (+0x34 flag clear) and 0x100 when the global
 * lbl_8055E521 is set; 4 when no driver is active, 0 in replay mode. */
extern "C" int queryHybridStatus(void *hybrid) {
    /* Vtable of the replay-driver interface at +4; d28 sits at slot 0x78. */
    class ReplayDriverVTable {
    public:
        virtual int d0(void );
        virtual int d1(void );
        virtual int d2(void );
        virtual int d3(void );
        virtual int d4(void );
        virtual int d5(void );
        virtual int d6(void );
        virtual int d7(void );
        virtual int d8(void );
        virtual int d9(void );
        virtual int d10(void );
        virtual int d11(void );
        virtual int d12(void );
        virtual int d13(void );
        virtual int d14(void );
        virtual int d15(void );
        virtual int d16(void );
        virtual int d17(void );
        virtual int d18(void );
        virtual int d19(void );
        virtual int d20(void );
        virtual int d21(void );
        virtual int d22(void );
        virtual int d23(void );
        virtual int d24(void );
        virtual int d25(void );
        virtual int d26(void );
        virtual int d27(void );
        virtual int d28(int arg);
    };
    /* Vtable of the active driver at +0x10; e3 sits at slot 0x14. */
    class ActiveDriverVTable {
    public:
        virtual int e0();
        virtual int e1();
        virtual int e2();
        virtual int e3();
        virtual int e4();
        virtual int e5();
    };
    int status;
    if (isReplayMode() == 0) {
        if (*(void **)((char *)hybrid + 4) != 0 && isPhysicsReady() != 0) {
            ReplayDriverVTable *replayDriver = *(ReplayDriverVTable **)((char *)hybrid + 4);
            replayDriver->d28(0);
        }
        if (*(void **)((char *)hybrid + 0x10) != 0) {
            ActiveDriverVTable *activeDriver = *(ActiveDriverVTable **)((char *)hybrid + 0x10);
            status = activeDriver->e3();
            if (*(unsigned char *)((char *)hybrid + 0x34) == 0)
                status |= 0x10;
            if (lbl_8055E521 != 0)
                status |= 0x100;
        } else {
            status = 4;
        }
    } else {
        status = 0;
    }
    return status;
}

#pragma push
#pragma cplusplus on
extern "C" void forwardToReplayDriver(void *hybrid) {
    /* Notify the driver sub-object held at offset 4 of self through its virtual slot 0x78. */
    class DriverVTable {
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
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void f21();
        virtual void f22();
        virtual void f23();
        virtual void f24();
        virtual void f25();
        virtual void f26();
        virtual void f27();
        virtual void f28();
    };
    DriverVTable *driver = *(DriverVTable **)((char *)hybrid + 4);
    driver->f28();
}
#pragma pop

extern void noopRacerRebindHook(int);
extern void resetCarTableRecord(int);
#pragma cplusplus on
extern "C" void noopRacerRebindHook(int);
extern "C" void resetCarTableRecord(int);
#pragma cplusplus on
extern "C" void setHybridActiveDriver(int, int);
extern "C" int getHybridInputDriver(void *);
#pragma cplusplus on
extern "C" void rebindHybridActiveDriver(void *hybrid) {
    /* Deactivate the Hybrid's active driver, hand control back to the player
     * input driver (routed briefly through the game/AI driver when the two
     * differ), reset this car's sCarTable record when the +0x38 dirty flag is
     * set, then notify the object through virtual slot 0x30 (f10). */
    class VTable {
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
        virtual void f10(); /* machine slot 0x30: two hidden vtable entries precede f0 */
    };
    unsigned int inputDriver;
    unsigned int gameDriver;
    VTable *obj;
    int (*getInputDriver)(void *);

    setHybridActiveDriver((int)hybrid, 0);
    noopRacerRebindHook((int)((Hybrid *)hybrid)->racerObject);
    getInputDriver = (int (*)(void *))getHybridInputDriver;
    inputDriver = getInputDriver(hybrid);
    gameDriver = *(unsigned int *)((char *)hybrid + 8);
    if (inputDriver != gameDriver) {
        setHybridActiveDriver((int)hybrid, gameDriver);
    } else {
        setHybridActiveDriver((int)hybrid, *(unsigned int *)((char *)hybrid + 0xC));
    }
    setHybridActiveDriver((int)hybrid, inputDriver);
    if (((Hybrid *)hybrid)->carRecordDirty != 0) {
        ((Hybrid *)hybrid)->carRecordDirty = 0;
        resetCarTableRecord(((Hybrid *)hybrid)->carIndex);
    }
    obj = (VTable *)hybrid;
    obj->f10();
}
#pragma cplusplus off
/* Deactivate the Hybrid's active driver: swaps it to null through
   setHybridActiveDriver, which calls the outgoing driver's onDeactivate hook. */
void deactivateHybridDriver(int hybrid) {
    setHybridActiveDriver(hybrid, 0);
}

/* Return 1 when value is 0 or 1 (a valid boolean-flag value), else 0. */
/* Return 1 when value is 0 or 1 (a valid boolean-flag value), else 0. */ s32 isBooleanFlagValue(s32 value) {
    return value == 1 || value == 0;
}

 #pragma push
  #pragma processor 750
 #pragma use_lmw_stmw off
 #pragma cplusplus on
extern "C" void fn_80190388(void *arg0)
{
    /* The car object this Hybrid drives (only slot 0x10 is used here). */
    class Car {
    public:
        virtual void c08(); virtual void c0C(); virtual void *c10();
    };
    /* The sub-object at +0x270 of the race object (+0x20). */
    class RaceSub {
    public:
        virtual void s08(); virtual void s0C(); virtual void *s10();
        virtual void s14(); virtual void *s18();
    };
    /* The PlayerDriver kept at +4: the record writer at +4, the exported status
       record pointer at +8, its entry table at +0x18. */
    class Driver {
    public:
        virtual void d08();
        virtual float d0C(float value);
        virtual float d10();
        virtual float d14();
        virtual float d18();
        virtual float d1C();
        virtual int d20();
        virtual void d24(); virtual void d28();
        virtual int d2C();
        virtual int d30();
        virtual int d34();
        virtual int d38();
        virtual int d3C();
        virtual void d40();
        virtual float d44();
        virtual float d48();
        virtual void d4C(); virtual void d50(); virtual void d54(); virtual void d58();
        virtual void d5C(); virtual void d60(); virtual void d64(); virtual void d68();
        virtual void d6C(); virtual void d70();
        virtual void d74();
        virtual void d78(int value);
        virtual void d7C();
        /* 0x04 */ Driver *sub4;
        /* 0x08 */ void *record;
        /* 0x0C */ int count;
        /* 0x10 */ int pad10;
        /* 0x14 */ int pad14;
        /* 0x18 */ void *entries;
        /* 0x1C */ int entryLimit;
    };
    /* Game-mode master object; slot 0xE0 is the per-driver option lookup. */
    class ModeMaster {
    public:
        virtual void m00(); virtual void m01(); virtual void m02(); virtual void m03();
        virtual void m04(); virtual void m05(); virtual void m06(); virtual void m07();
        virtual void m08(); virtual void m09(); virtual void m10(); virtual void m11();
        virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
        virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
        virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23();
        virtual void m24(); virtual void m25(); virtual void m26(); virtual void m27();
        virtual void m28(); virtual void m29(); virtual void m30(); virtual void m31();
        virtual void m32(); virtual void m33(); virtual void m34(); virtual void m35();
        virtual void m36(); virtual void m37(); virtual void m38(); virtual void m39();
        virtual void m40(); virtual void m41(); virtual void m42(); virtual void m43();
        virtual void m44(); virtual void m45(); virtual void m46(); virtual void m47();
        virtual void m48(); virtual void m49(); virtual void m50(); virtual void m51();
        virtual void m52(); virtual void m53();
        virtual int lookup(int driverId, unsigned char *out);
    };
    struct Nibbles { unsigned char high : 4; unsigned char low : 4; };
    struct Flags {
        unsigned char carType : 3;
        unsigned char flag27 : 1;
        unsigned char flag28 : 1;
        unsigned char flag29 : 1;
        unsigned char flag30 : 1;
        unsigned char flag31 : 1;
    };
    /* The driver status record handed out by getDriverRecord. */
    struct StatusRecord {
        /* 0x0 */ unsigned short value;
        /* 0x2 */ unsigned char b2;
        /* 0x3 */ unsigned char b3;
        /* 0x4 */ unsigned char b4;
        /* 0x5 */ unsigned char b5;
        /* 0x6 */ Nibbles nib;
        /* 0x7 */ Flags flags;
    };
    unsigned char *self = (unsigned char *)arg0;
    Driver *driver;
    Driver *active;
    void *unit;
    RaceSub *raceSub;
    void *res;
    void *mgr;
    void *sub18;
    void *ptr;
    f32 limit;
    f32 f30;
    f32 f29;
    f32 newF30;
    f32 diff;
    int idx;
    int lim;
    int saved;
    int isLess;
    int ret;
    int c2;
    int bit29;
    int off;
    int any;
    int i;
    int v;
    unsigned char sp8;

    unit = ((Car *)*(void **)(self + 0x14))->c10();
    limit = sCurrentGameTime;
    driver = *(Driver **)(self + 4);
    f30 = getFramePlayerSpeed(*(void **)(self + 0x20));
    idx = gFrameCount;
    lim = driver->entryLimit;
    if (idx >= lim) {
        idx = lim - 1;
    }
    driver->record = (char *)driver->entries + idx * 8;
    if (isReplayModeActive() != 0) {
        if (idx >= driver->count) {
            int nw = idx + 1;
            driver->count = nw;
            gReplayFrameCount = nw;
        }
        ((StatusRecord *)getDriverRecord(driver))->value =
            ((unsigned short (*)(float, float, float))quantizeToHalfwordLevel)(
                driver->sub4->d0C(f30), gSteeringMin, lbl_80562088);
        ((StatusRecord *)getDriverRecord(driver))->b3 =
            ((unsigned char (*)(float, float, float))quantizeToByteLevel)(
                driver->sub4->d14(), gConstFloatZero, gConstFloatOne);
        ((StatusRecord *)getDriverRecord(driver))->b2 =
            ((unsigned char (*)(float, float, float))quantizeToByteLevel)(
                driver->sub4->d10(), gConstFloatZero, gConstFloatOne);
        ((StatusRecord *)getDriverRecord(driver))->nib.high =
            ((unsigned char (*)(float, float, float))quantizeTo4BitLevel)(
                driver->sub4->d18(), gConstFloatZero, gConstFloatOne);
        ((StatusRecord *)getDriverRecord(driver))->nib.low =
            ((unsigned char (*)(float, float, float))quantizeTo4BitLevel)(
                driver->sub4->d1C(), gConstFloatZero, gConstFloatOne);
        ((StatusRecord *)getDriverRecord(driver))->flags.carType =
            (unsigned char)(driver->sub4->d20() + 1);
        ((StatusRecord *)getDriverRecord(driver))->flags.flag27 =
            (unsigned char)driver->sub4->d34();
        ((StatusRecord *)getDriverRecord(driver))->flags.flag28 =
            (unsigned char)driver->sub4->d38();
        ((StatusRecord *)getDriverRecord(driver))->flags.flag29 =
            (unsigned char)driver->sub4->d3C();
        ((StatusRecord *)getDriverRecord(driver))->flags.flag30 =
            (unsigned char)driver->sub4->d2C();
        ((StatusRecord *)getDriverRecord(driver))->flags.flag31 =
            (unsigned char)driver->sub4->d30();
        ((StatusRecord *)getDriverRecord(driver))->b4 =
            ((unsigned char (*)(float, float, float))quantizeToByteLevel)(
                driver->sub4->d44(), lbl_80562094, gConstFloatOne);
        ((StatusRecord *)getDriverRecord(driver))->b5 =
            ((unsigned char (*)(float, float, float))quantizeToByteLevel)(
                driver->sub4->d48(), lbl_80562094, gConstFloatOne);
    }
    if (isReplayPlayback() != 0 && idx >= driver->count - 1) {
        __AXDSPInitCallback_801769E0();
        setGameFrameCount(gFrameCount);
    }
    (*(Driver **)(self + 4))->d74();
    if (*(int *)((char *)*(void **)(self + 0x20) + 0x2620) != 0) {
        (*(Driver **)(self + 4))->d7C();
    }
    if (lbl_8055E529 == 0) {
        diff = sCurrentGameTime - *(f32 *)((char *)*(void **)(self + 0x20) + 0x26D8);
        isLess = (diff < lbl_80562098) ? 1 : 0;
        if (*(int *)((char *)unit + 0x24) == 3 || lbl_8055E528 != 0 ||
            isPaHintOptionSet() != 0 || isLess != 0) {
            setHybridActiveDriver((int)arg0, *(int *)(self + 8));
        } else if (self[0x25] != 0) {
            if (self[0x26] == 0) {
                setHybridActiveDriver((int)arg0, *(int *)(self + 0xC));
            } else {
                setHybridActiveDriver((int)arg0, *(int *)(self + 8));
            }
        } else if (*(int *)((char *)unit + 0x24) == 1) {
            setHybridActiveDriver((int)arg0, *(int *)(self + 8));
        } else if (forwardObjectToArenaMaster(*(int *)(self + 0x1C)) != 0 &&
                   isJumpCamSlotActive(*(int *)(self + 0x1C)) != 0) {
            setHybridActiveDriver((int)arg0, *(int *)(self + 8));
        } else {
            setHybridActiveDriver((int)arg0, *(int *)(self + 0xC));
        }
    } else {
        setHybridActiveDriver((int)arg0, *(int *)(self + 0xC));
    }
    active = *(Driver **)(self + 0xC);
    if (*(void **)(self + 0x10) == (void *)active) {
        active->d48();
    } else {
        (*(Driver **)(self + 4))->d78(0);
    }
    saved = 0;
    if ((*(Driver **)(self + 4))->d38() != 0 && self[0x24] == 0) {
        saved = 1;
        self[0x24] = 1;
    } else {
        self[0x24] = 0;
    }
    sp8 = 0;
    mgr = getArenaMaster();
    ret = ((ModeMaster *)mgr)->lookup(*(int *)(self + 0x1C), &sp8);
    if (ret != 0) {
        int flag = (sp8 == 0);
        self[0x34] = flag;
        if (flag != 0) {
            *(f32 *)(self + 0x2C) = (*(f32 *)(self + 0x2C) > limit) ? limit : *(f32 *)(self + 0x2C);
        }
    } else {
        res = ((RaceSub *)*(void **)((char *)*(void **)(self + 0x20) + 0x270))->s18();
        newF30 = *(f32 *)((char *)res + 0x48);
        f30 = newF30;
        f29 = newF30 - *(f32 *)(self + 0x30);
        c2 = (*(int *)((RaceSub *)*(void **)((char *)*(void **)(self + 0x20) + 0x270))->s10() >> 2); bit29 = c2 & 1;
        c2 = ((f32)__fabs((double)*(f32 *)((char *)*(void **)(self + 0x20) + 0x2690)) <= s_floatEpsilon);
        if (c2 != 0) {
            c2 = ((limit - *(f32 *)((char *)*(void **)(self + 0x20) + 0x26D8)) >= sFiveSeconds);
        }
        if (bit29 != 0 && c2 != 0) {
            self[0x34] = 0;
        } else if (f29 > lbl_8056209C || f29 < lbl_805620A0 || c2 == 0 ||
                   isTileClearAtPosition((char *)*(void **)(self + 0x20) + 0x60) == 0) {
            *(f32 *)(self + 0x30) = newF30;
            *(f32 *)(self + 0x2C) = (*(f32 *)(self + 0x2C) > limit) ? limit : *(f32 *)(self + 0x2C);
            self[0x34] = 1;
        } else if ((limit - *(f32 *)(self + 0x2C)) > gSteeringSpan) {
            f32 v2c = gConstFloatOne + (limit - gSteeringSpan);
            f32 v30 = lbl_805620A8 + (newF30 - lbl_8056209C);
            self[0x34] = 0;
            *(f32 *)(self + 0x2C) = v2c;
            *(f32 *)(self + 0x30) = v30;
        }
    }
    if (getMenuHoldsGamePrevFrame() != 0 || lbl_8055E522 == 0) {
        *(f32 *)(self + 0x2C) = limit;
        self[0x34] = 1;
    }
    if (self[0x34] == 0 && saved != 0) {
        self[0x34] = 1;
        *(f32 *)(self + 0x2C) = (*(f32 *)(self + 0x2C) > limit) ? limit : *(f32 *)(self + 0x2C);
        notifyArenaMasterOfTruck(*(int *)(self + 0x1C));
    }
    if (self[0x26] == 0) {
        sub18 = *(void **)(self + 0x18);
        ptr = *(void **)((char *)sub18 + 4);
        v = (ptr != 0) ? *(unsigned char *)((char *)ptr + 0x34) : 3;
        if (v == 0) {
            self[0x26] = 1;
            *(int *)(*(unsigned char **)(self + 0x18) + 0xC) = 0;
        }
    }
    if (*(void **)(self + 0x10) == *(void **)(self + 0xC) && hybridWarnEnabled != 0 &&
        hybridWarnIssued == 0) {
        any = 0;
        i = 0;
        off = 0;
        do {
            if (((s32 (*)(s32))isBooleanFlagValue)(
                    *(int *)((char *)*(void **)(self + 0x20) + off + 0x2410)) == 0) {
                any = 1;
            }
            i++;
            off += 0x74;
        } while (i < 4);
        if (any != 0) {
            hybridWarnIssued = 1;
            DBPrintf_801797A8(*(const char **)(self + 0x28), lbl_80332EC4);
        }
    }
}
 #pragma cplusplus off
 #pragma use_lmw_stmw reset
 #pragma pop
/* Return 1 if bit 4 of the packed flags byte at +7 of the child object (container+8) is set, else 0. */ s32 isChildFlagsBit4Set(void *container) {
    /* Return bit 4 of the packed flags byte at +7 of the child object referenced by obj+8, normalized to 0/1. */
    s32 bit = (*(u8 *)((char *)*(void **)((char *)container + 8) + 7) >> 4) & 1;
    return (s32)((u32)(-bit | bit) >> 31);
}

#pragma scheduling invalid_target
/* Read the byte at offset 2 of the buffer pointed to by arg0+8, normalize it from [0,255] to [0,1], and clamp to that range. */
/* Normalize byte 2 of the object referenced at offset 8 to [0,1] and clamp. */ f32 getByte2AsUnit(void *container) {
    u8 rawByte = *(u8 *)((u8 *)*(void **)((u8 *)container + 8) + 2);
    f32 normalized = ((f32)rawByte - gConstFloatZero) / gByteMax;
    f32 clampedValue;
    if (gConstFloatOne < normalized) {
        clampedValue = gConstFloatOne;
    } else {
        clampedValue = ((f32)rawByte - gConstFloatZero) / gByteMax;
    }
    clampedValue = clampedValue > gConstFloatZero ? clampedValue : gConstFloatZero;
    return gConstFloatZero + clampedValue * gConstFloatOne;
}

#pragma scheduling invalid_target
/* Read the byte at offset 3 of the buffer pointed to by arg0+8, normalize it from [0,255] to [0,1], and clamp to that range. */
/* Read the byte at offset 3 of the buffer owned by `container`, normalize it from 0..255 to 0..1 and clamp to that range. */ f32 readNormalizedByte(void *container) {
    u8 rawByte = *(u8 *)((u8 *)*(void **)((u8 *)container + 8) + 3);
    f32 normalized = ((f32)rawByte - gConstFloatZero) / gByteMax;
    f32 clampedValue;
    if (gConstFloatOne < normalized) {
        clampedValue = gConstFloatOne;
    } else {
        clampedValue = ((f32)rawByte - gConstFloatZero) / gByteMax;
    }
    clampedValue = clampedValue > gConstFloatZero ? clampedValue : gConstFloatZero;
    return gConstFloatZero + clampedValue * gConstFloatOne;
}
#pragma scheduling on

#pragma scheduling on

/* Return 1 if bit 3 of the packed flags byte at +7 of the child object (container+8) is set, else 0. */ s32 isChildFlagsBit3Set(void *container) {
    /* Return bit 3 of the packed flags byte at +7 of the child object referenced by obj+8, normalized to 0/1. */
    s32 bit = (*(u8 *)((char *)*(void **)((char *)container + 8) + 7) >> 3) & 1;
    return (s32)((u32)(-bit | bit) >> 31);
}

#pragma push
#pragma cplusplus on
/* Invoke virtual method f29 (vtable slot 0x7c) on the object stored at container+4. */
/* Forwards to vtable slot 0x7C on the child object stored at container+4. */ extern "C" void invokeChildVirtual7C(void *container) {
    class VTable {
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
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void f21();
        virtual void f22();
        virtual void f23();
        virtual void f24();
        virtual void f25();
        virtual void f26();
        virtual void f27();
        virtual void f28();
        virtual void f29();
    };
    VTable *child = *(VTable **)((char *)container + 4);
    child->f29();
}

#pragma push
#pragma cplusplus on
/* Invoke virtual method f27 (vtable slot 0x74) on the object stored at container+4. */
/* Forwards to vtable slot 0x74 on the child object stored at container+4. */ extern "C" void invokeChildVirtual74(void *container) {
    class VTable {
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
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void f21();
        virtual void f22();
        virtual void f23();
        virtual void f24();
        virtual void f25();
        virtual void f26();
        virtual void f27();
    };
    VTable *child = *(VTable **)((char *)container + 4);
    child->f27();
}
#pragma pop

#pragma pop

#pragma scheduling invalid_target
/* Returns a 4-bit quantized level (0-15) for value interpolated between min and max. */
/* Normalize value between min and max to [0,1], then return the 4-bit level (int)(gConstFloatHalf + t * gByteMax) >> 4 & 0xF. */ int quantizeTo4BitLevel(float value, float min, float max) {
    float clamped = 1.0f;
    float t = (value - min) / (max - min);
    if (clamped < t) { clamped = clamped; } else { clamped = t; }
    if (clamped > gConstFloatZero) { clamped = clamped; } else { clamped = gConstFloatZero; }
    return (((int)(gConstFloatHalf + (gConstFloatZero + (clamped * gByteMax)))) >> 4) & 0xF;
}
#pragma scheduling on
/* Map `value` from [rangeMin, rangeMax] onto 0..255: normalize it, clamp the
 * result to [0, 1], scale by 255 and round.  Same shape as quantizeTo4BitLevel
 * but a whole byte; fills the replay driver status bytes. */
int quantizeToByteLevel(float value, float rangeMin, float rangeMax) {
    float upper = 1.0f;
    float ratio = (value - rangeMin) / (rangeMax - rangeMin);
    if (upper < ratio) { upper = upper; } else { upper = ratio; }
    if (upper > gConstFloatZero) { upper = upper; } else { upper = gConstFloatZero; }
    return (int)(gConstFloatHalf + (gConstFloatZero + (upper * gByteMax)));
}

extern float gHalfwordMax;
#pragma scheduling reset
/* Map a value within [start, end] to a 0-65535 range, clamped to [0, 1]. */
int quantizeToHalfwordLevel(float value, float rangeMin, float rangeMax) {
    /* Map value within [rangeMin, rangeMax] to a 0-65535 halfword level,
       clamped to [0, 1]; the 16-bit twin of quantizeToByteLevel. */
    float upper = 1.0f;
    float ratio = (value - rangeMin) / (rangeMax - rangeMin);
    if (upper < ratio) { upper = upper; } else { upper = ratio; }
    if (upper > gConstFloatZero) { upper = upper; } else { upper = gConstFloatZero; }
    return (int)(gConstFloatHalf + (gConstFloatZero + (upper * gHalfwordMax)));
}
/* Return the driver's current 8-byte replay status record pointer (Driver field +0x8,
   aimed at entries + frameIndex * 8 by the record writer; callers treat it as StatusRecord). */
int getDriverRecord(void *obj) { return ((int *)obj)[2]; }

#pragma dont_inline on
#pragma cplusplus on
extern "C" void notifyAllHybrids(void) {
    /* Run virtual slot 0x48 on every hybrid registered in hybridInstances. */
    class Dummy_80190E08 {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
        virtual void m5();
        virtual void m6();
        virtual void m7();
        virtual void m8();
        virtual void m9();
        virtual void m10();
        virtual void m11();
        virtual void m12();
        virtual void m13();
        virtual void m14();
        virtual void m15();
        virtual void m16();
    };
    int hybridIndex;
    for (hybridIndex = 0; hybridIndex < hybridCount; hybridIndex++) {
        Dummy_80190E08 *hybrid = (Dummy_80190E08 *)hybridInstances[hybridIndex];
        hybrid->m16();
    }
}
#pragma cplusplus reset
#pragma dont_inline reset

/* Thunk: forwards to notifyAllHybrids, which calls virtual method m16 on every
 * object registered in the listener list at hybridInstances. */
/* Tail-call thunk to notifyAllHybrids (virtual slot 0x48 on every hybrid in hybridInstances); called at the head of updateVehiclePhysics. */ void notifyAllHybridsThunk(void) {
    notifyAllHybrids();
}

#pragma cplusplus on
extern "C" void noopChildNotifiedHook(void);
/* If the owner's sub-object at +0x10 exists, invoke its ninth virtual method (vtable +0x2C), then call the no-op hook noopChildNotifiedHook. */
extern "C" void notifyChild(void *owner) {
    class VTable {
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
    };
    void *child = *(void **)((char *)owner + 0x10);
    if (child != 0) {
        ((VTable *)child)->f9();
    }
    noopChildNotifiedHook();
}
#pragma cplusplus reset

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma opt_propagation off
/* Resets a Hybrid driver object's runtime flags and sub-objects, rebinds its active driver to the player input driver, then seeds its timer/limit fields with defaults. */ extern "C" void resetHybridDriver(void *hybrid) {
    /* Reset a controller's runtime flags and sub-objects, rebind its active
       driver, then seed its timer/limit fields with their default values. */
    class VTable {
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
    };
    s32 zero = 0;
    s32 one = 1;
    void *subObject;
    s8 clearFlag;
    f32 f0;
    f32 f1;
    *(s8 *)((s8 *)hybrid + 0x25) = (s8)zero;
    *(s8 *)((s8 *)hybrid + 0x26) = (zero == 0);
    *(s8 *)((s8 *)hybrid + 0x24) = (s8)one;
    hybridWarnIssued = (u8)zero;
    subObject = *(void **)((s8 *)hybrid + 4);
    if (isReplayModeActive() != 0) {
        *(s32 *)((s8 *)subObject + 0xC) = zero;
        gReplayFrameCount = zero;
    }
    *(s32 *)((s8 *)subObject + 8) = *(s32 *)((s8 *)subObject + 0x18);
    (*(VTable **)((s8 *)hybrid + 8))->f10();
    (*(VTable **)((s8 *)hybrid + 0xC))->f10();
    setHybridActiveDriver((int)hybrid, zero);
    setHybridActiveDriver((int)hybrid, getHybridInputDriver(hybrid));
    noopHybridResetHook();
    clearFlag = 0;
    f1 = 0.0f;
    f0 = 10.0f;
    *(volatile s8 *)((s8 *)hybrid + 0x34) = clearFlag;
    *(f32 *)((s8 *)hybrid + 0x30) = f1;
    *(s8 *)((s8 *)hybrid + 0x34) = 1;
    *(f32 *)((s8 *)hybrid + 0x2C) = f0;
}
#pragma opt_propagation reset
#pragma dont_inline reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma pop

/* Thunk: initialize the car-table entry for this car via initCarParameters, which
 * copies its name into the table and seeds the default tuning values. */
/* Thunk: initialize the car-table entry for this racer via initCarParameters. */ void initCarTableEntryThunk(void *racer) {
    initCarParameters(racer);
}

#pragma cplusplus on
/* Thunk: dispatch virtual method f12 on the child object referenced at +0x10
 * of holder. The two leading CodeWarrior vtable slots put f12 at offset 0x38. */
/* Forwards to vtable slot 0x38 on the child object stored at holder+0x10. */ extern "C" void invokeChildVirtual38(void *holder) {
    class VTable {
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
    };
    VTable *child = *(VTable **)((char *)holder + 0x10);
    child->f12();
}

#pragma cplusplus on
extern "C" void DBPrintf_801797A8(const char *, ...);
extern "C" char lbl_80332EDC[];
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" void dispatchHybridEvent(void *hybrid, s32 value1, s32 value2, s32 eventType, s32 value4) {
    /* Virtual method 13 (byte offset 0x3C) of the target object, with four int arguments. */
    class Target {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13(s32, s32, s32, s32);
    };
    /* Dispatches a Hybrid's event (virtual method 13) to its current target object at
       +0x10. If that target is the session object at +0xC, warnings are enabled and
       not yet issued, and the event type is not 1, prints the one-shot "Hit object!"
       debug warning with the object's name string from +0x28. */
    void *currentTarget = *(void **)((u8 *)hybrid + 0x10);

    if (currentTarget != 0) {
        if (currentTarget == *(void **)((u8 *)hybrid + 0xC) &&
            hybridWarnEnabled != 0 &&
            hybridWarnIssued == 0 &&
            eventType != 1) {
            hybridWarnIssued = 1;
            DBPrintf_801797A8((const char *)*(void **)((u8 *)hybrid + 0x28), lbl_80332EDC); /* "Hit object!" */
        }
        ((Target *)*(void **)((u8 *)hybrid + 0x10))->v13(value1, value2, eventType, value4);
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus off

/* Tail-call alias: forwards straight to the empty stub noopHybridSlot40Hook (compiles to a bare b), so it has no effect. */ void noopHybridSlot40Alias(void) {
    noopHybridSlot40Hook();
}

#pragma cplusplus on
extern "C" void resetHybridSoundTiming(void *hybrid) {
    /* Hybrid vtable slot 0x44: reset the active sub-driver's sound timing
     * (driver-interface virtual 0x44, AIDriver impl zeroes its accumulators and
     * stamps the start time); no-op when no sub-driver is active. */
    class Object {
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
        virtual void f14();
        virtual void resetSoundTiming();
    };
    Object *activeDriver = (Object *)((Hybrid *)hybrid)->activeDriver;
    if (activeDriver == 0) return;
    activeDriver->resetSoundTiming();
}

#pragma cplusplus on
/* Switches the Hybrid driver's active sub-driver at +0x10, notifying the previous driver (virtual slot 8) before detaching and the new driver (virtual slot 7) after attaching. */
/* Switch the Hybrid's active sub-driver at +0x10: deactivate the old driver, attach the new one, then activate it. */ extern "C" void setHybridActiveDriver(int hybrid, int newDriver) {
    class Driver {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void onActivate();
        virtual void onDeactivate(int);
    };
    void *oldDriver;
    oldDriver = *(void **)((char *)hybrid + 0x10);
    if ((unsigned int)newDriver != (unsigned int)oldDriver) {
        if (oldDriver != 0) {
            ((Driver *)oldDriver)->onDeactivate(newDriver);
        }
        *(void **)((char *)hybrid + 0x10) = (void *)newDriver;
        if (newDriver != 0) {
            ((Driver *)(void *)newDriver)->onActivate();
        }
    }
}
#pragma cplusplus off

#pragma cplusplus off
/* Hybrid getter: returns the Hybrid's player input driver, the driver object its
 * constructor (createHybrid) stores at +0xC; the AI/game driver sits at +8.
 * rebindHybridActiveDriver and resetHybridDriver use it to hand the active driver (+0x10) back to
 * the input driver. */
/* Return the Hybrid's player input driver (its constructor stores it at +0xC; the AI/game driver sits at +8), which rebindHybridActiveDriver/resetHybridDriver hand back to the active driver slot +0x10. */ int getHybridInputDriver(void *hybrid) { return (int)((Hybrid *)hybrid)->inputDriver; }

#pragma cplusplus on
/* Query two child objects (at +0xC and +0x8) via virtual slot 0x18: add the first result to offset for the second call, and return the sum of both results. */ extern "C" s32 queryChildrenCombinedSize(void *container, s32 offset) {
    /* Query two child objects (at +0xC and +0x8) via virtual slot 4: add the first
     * result to offset for the second call, and return the sum of both results. */
    class ChildAt0C {
    public:
        virtual s32 f0();
        virtual s32 f1();
        virtual s32 f2();
        virtual s32 f3();
        virtual s32 queryValue();
    };
    class ChildAt8 {
    public:
        virtual s32 f0();
        virtual s32 f1();
        virtual s32 f2();
        virtual s32 f3();
        virtual s32 queryValue(s32);
    };

    ChildAt0C *childAt0C = *(ChildAt0C **)((u8 *)container + 0xC);
    s32 result = childAt0C->queryValue();
    ChildAt8 *childAt8 = *(ChildAt8 **)((u8 *)container + 8);
    return result + childAt8->queryValue(offset + result);
}

#pragma cplusplus on
extern "C" void noopHybridOffsetQueryHook(void);
#pragma use_lmw_stmw off
/* Sum the scaled offsets reported by the hybrid's two child drivers into outX/outY, then clear a flag byte on the object held at +0x20. */ extern "C" void queryHybridOffset(void *hybrid, s32 inX, s32 inY, s32 *outX, s32 *outY, f32 scale) {
    /* Query a base offset and a child object's offset via two virtual calls,
     * returning their sums in outX/outY, then clear a flag byte on the object
     * held at +0x20. */
    class OffsetSource {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void getOffset(s32, s32, s32 *, s32 *, f32);
    };
    s32 baseX;
    s32 baseY;
    s32 childX;
    s32 childY;
    register f32 scaleValue = scale;

    ((OffsetSource *)*(void **)((u8 *)hybrid + 0xC))->getOffset(inX, inY, &baseX, &baseY, scaleValue);
    ((OffsetSource *)*(void **)((u8 *)hybrid + 8))->getOffset(inX + baseX, inY + baseY, &childX, &childY, scaleValue);
    *outX = baseX + childX;
    *outY = baseY + childY;
    noopHybridOffsetQueryHook();
    *(u8 *)((u8 *)*(void **)((u8 *)hybrid + 0x20) + 0x260C) = 0;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

/* Accumulate both children's slot-0x20 size queries (the second gets the running total), minus the original baseOffset. */ extern "C" s32 queryChildrenTotalSize(void *owner, s32 baseOffset) {
    /* Query two child objects (at +0xC and +0x8) via virtual slot +0x20 to accumulate a size/offset; the second receives the running total, and the original base offset is removed from the final result. */
#define childAt0C ownerField0C
#define childAt8  ownerField8
    class ChildAt0C {
    public:
        virtual s32 f0();
        virtual s32 f1();
        virtual s32 f2();
        virtual s32 f3();
        virtual s32 f4();
        virtual s32 f5();
        virtual s32 getSize();
    };
    class ChildAt8 {
    public:
        virtual s32 f0();
        virtual s32 f1();
        virtual s32 f2();
        virtual s32 f3();
        virtual s32 f4();
        virtual s32 f5();
        virtual s32 getSize(s32);
    };
    ChildAt0C *childAt0C = *(ChildAt0C **)((u8 *)owner + 0xC);
    s32 totalSize = baseOffset + childAt0C->getSize();
    ChildAt8 *childAt8 = *(ChildAt8 **)((u8 *)owner + 8);
    totalSize += childAt8->getSize(totalSize);
    return totalSize - baseOffset;
#undef childAt8
#undef childAt0C
}

#pragma cplusplus reset
extern u8 PlayerDriverVtbl[];
/* Construct a PlayerDriver object: install its vtable, clear the two state
   words at +0x34/+0x38 and set the input-source id at +8 to -1. */
/* PlayerDriver constructor: install the vtable, zero the two state words at +0x34/+0x38, and set the input-source id at +8 to -1. */ void constructPlayerDriver(void *self) {
    *(void **)self = PlayerDriverVtbl;
    *(s32 *)((u8 *)self + 0x34) = 0;
    *(s32 *)((u8 *)self + 0x38) = 0;
    *(s32 *)((u8 *)self + 8) = -1;
}

#pragma cplusplus on
/* PlayerDriver start-up: read this driver's boolean options out of the option
 * table (registering their defaults) and hand the driver object at +0x38 its
 * initial settings. */
/* PlayerDriver start-up: publish the driver's flag into the car, read its boolean options from the option table (registering defaults), apply game-state overrides, then hand the driver its car index and car. */ extern "C" void initPlayerDriver(void *arg0) {
    /* The driver object this PlayerDriver holds at +0x38.  Only the four slots
     * used here are declared; getKey() is the object's id in the option table. */
    class Driver {
    public:
        virtual void m08(); virtual void m0C(); virtual void m10(); virtual void m14();
        virtual void m18(); virtual void m1C(); virtual void m20();
        virtual void setCarIndex(int);
        virtual void setCar(void *, float);
        virtual void m2C(); virtual void m30(); virtual void m34(); virtual void m38(); virtual void m3C();
        virtual void m40(); virtual void m44(); virtual void m48(); virtual void m4C(); virtual void m50();
        virtual void m54(); virtual void m58(); virtual void m5C(); virtual void m60(); virtual void m64();
        virtual unsigned char getFlag();
        virtual void *getKey();
    };
    unsigned char *self = (unsigned char *)arg0;
    char *optionNames = lbl_80332E70; /* "PlayerDriver": start of this driver's option-name block */
    int enabled;
    int forced;
    unsigned int stateFlags;
    unsigned char opt98, optAC, optC0;

    /* Publish the driver's state in the car object this driver drives (+0x34). */
    *(unsigned char *)(*(unsigned char **)(self + 0x34) + 0x2680) = (*(Driver **)(self + 0x38))->getFlag();
    *(int *)(*(unsigned char **)(self + 0x34) + 0x267C) = 0;
    *(float *)(*(unsigned char **)(self + 0x34) + 0x5F0) = 1.0f;

    /* Read the two enable options, defaulting to on: LoadBoolOptionValue stores the
     * default back into the table when the save file has no such option yet. */
    enabled = 1;
    self[4] = 1;
    LoadBoolOptionValue((*(Driver **)(self + 0x38))->getKey(), optionNames + 0x7C, self + 4);
    self[5] = 1;
    LoadBoolOptionValue((*(Driver **)(self + 0x38))->getKey(), optionNames + 0x8C, self + 5);
    if (self[4] != 0) {
        self[5] = 1;
    }
    if (self[4] == 0) {
        enabled = 0;
    }
    {
        int mode = 0;
        if (enabled != 0) {
            mode = 4;
        }
        *(int *)(self + 0x30) = mode;
    }
    /* Three more options.  The game-state flags can force the last one on, and
     * that one overrides the first two. */
    opt98 = 1;
    optAC = 1;
    optC0 = 0;
    LoadBoolOptionValue((*(Driver **)(self + 0x38))->getKey(), optionNames + 0x98, &opt98);
    LoadBoolOptionValue((*(Driver **)(self + 0x38))->getKey(), optionNames + 0xAC, &optAC);
    LoadBoolOptionValue((*(Driver **)(self + 0x38))->getKey(), optionNames + 0xC0, &optC0);
    forced = 0;
    stateFlags = s_optionFlags;
    if ((stateFlags & 1) && (stateFlags & 4)) {
        forced = 1;
    }
    if (forced != 0) {
        optC0 = 1;
    }
    if (optC0 != 0) {
        opt98 = 0;
        optAC = 0;
    }
    /* Hand the driver its car: the car's index in the race, then the car itself
     * and the float the car carries at +0x25F4. */
    (*(Driver **)(self + 0x38))->setCarIndex(getCarIndex(*(void **)(self + 0x34)));
    (*(Driver **)(self + 0x38))->setCar(*(void **)(self + 0x34), *(float *)(*(unsigned char **)(self + 0x34) + 0x25F4));
    {
        float zero = gConstFloatZero;
        *(int *)(self + 8) = *(int *)(*(unsigned char **)(self + 0x38) + 0x20);
        *(float *)(self + 0x10) = zero;
        *(float *)(self + 0x14) = zero;
        *(float *)(self + 0x18) = zero;
    }
    memset(self + 0x20, 0, 0x10);
}
/* Forwards to vtable slot 0x28 on the sub-object stored at wrapper+4. */ extern "C" void invokeSubVirtual28(void *wrapper) {
    /* Forward virtual f8 (vtable slot 0x28) to the sub-object held at +0x4 of the wrapper. */
    class VTable {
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
    };
    VTable *sub = *(VTable **)((char *)wrapper + 4);
    sub->f8();
}

/* Replay-driver hook: apply the car type to the live driver interface held at
 * +4, then tag the replay frame at +8 with it (3-bit field, stored as
 * carType + 1 so that 0 means "no car type"). */
extern "C" void setReplayCarType(void *self, int carType) {
    class DriverInterface {
    public:
        virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3();
        virtual void i4(); virtual void i5(); virtual void i6();
        virtual void setCarType(int carType);
    };
    struct FrameFlags { unsigned char carType : 3; unsigned char unused : 5; };
    DriverInterface *driverInterface;
    unsigned char *frame;

    driverInterface = *(DriverInterface **)((char *)self + 4);
    driverInterface->setCarType(carType);
    frame = *(unsigned char **)((char *)self + 8);
    ((FrameFlags *)&frame[7])->carType = (unsigned char)(carType + 1);
}

#pragma push
#pragma cplusplus on
/* Forward virtual f25 (vtable slot 0x6C) to the driver sub-object held at +0x4 of the wrapper. */ extern "C" void forwardToDriverF25(void *wrapper) {
    /* Forward virtual f25 (vtable slot 0x6C) to the sub-object held at +0x4 of the wrapper. */
    class VTable {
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
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void f21();
        virtual void f22();
        virtual void f23();
        virtual void f24();
        virtual void f25();
    };
    VTable *sub = *(VTable **)((char *)wrapper + 4);
    sub->f25();
}
#pragma pop

#pragma cplusplus off
/* Return the byte flag at offset 0x14 of the object.  Trivial getter with no direct C
   callers (reached only indirectly); the object's type is unconfirmed, so the name
   stays neutral. */
u8 getByteFlag14(void *obj) { return *((u8 *)obj + 0x14); }

#pragma cplusplus on
extern "C" void shutdownPlayerDriver(void *driverState) {
    /* Clear the driven car's state flags (0x2680/0x260D/0x260E/0x260C), reset the driver
     * object at +0x38 via virtual slot 28, and mark this driver state inactive (+8 = -1). */
    class DriverVTable {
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
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void f21();
        virtual void f22();
        virtual void f23();
        virtual void f24();
        virtual void f25();
        virtual void f26();
        virtual void f27();
        virtual void f28(s32);
    };
    extern void setTruckStateFlag260D(void *, s32);
    register int zero = 0;
    void *car;
    DriverVTable *driver;

    car = *(void **)((char *)driverState + 0x34);
    *(unsigned char *)((char *)car + 0x2680) = (unsigned char)zero;
    setTruckStateFlag260D(*(void **)((char *)driverState + 0x34), zero);

    car = *(void **)((char *)driverState + 0x34);
    *(unsigned char *)((char *)car + 0x260E) = (unsigned char)zero;

    driver = *(DriverVTable **)((char *)driverState + 0x38);
    driver->f28(zero);

    car = *(void **)((char *)driverState + 0x34);
    *(unsigned char *)((char *)car + 0x260C) = (unsigned char)zero;
    *(int *)((char *)driverState + 8) = -1;
}
#pragma cplusplus off

#pragma cplusplus on
extern "C" void LoadFloatOption(s32, void *, f32 *);
extern char lbl_8055A480;
extern "C" void *memset(void *, int, u32);
#pragma cplusplus on
/* Initialize this object from source: copy references/ids, reset transform/state fields, then compute/init field at +0x1C via source interface. */ extern "C" void initObjectFromState(void *self, void *source) {
    /* Initialize this object from source: copy references/ids, reset transform/state fields, then compute/init field at +0x1C via source interface. */
    class FirstVTable {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
    };
    class SecondVTable {
    public:
        virtual void g0();
        virtual void g1();
        virtual void g2();
        virtual void g3();
        virtual void g4();
        virtual void g5();
        virtual void g6();
        virtual void g7();
        virtual void g8();
        virtual void g9();
        virtual void g10();
        virtual void g11();
        virtual void g12();
        virtual void g13();
        virtual void g14();
        virtual void g15();
        virtual void g16();
        virtual void g17();
        virtual void g18();
        virtual void g19();
        virtual void g20();
        virtual void g21();
        virtual void g22();
        virtual void g23();
        virtual void g24();
        virtual void g25();
        virtual int g26();
    };
    register u8 *selfBytes = (u8 *)self;
    SecondVTable *sourceInterface;
    s32 initValue;
    f32 defaultScale;
    *(void **)(selfBytes + 0x34) = source;
    *(s32 *)(selfBytes + 0x3C) = *(s32 *)((u8 *)source + 0x1EC);
    ((FirstVTable *)selfBytes)->f7();
    defaultScale = gConstFloatZero;
    *(f32 *)(selfBytes + 0x10) = defaultScale;
    *(f32 *)(selfBytes + 0x14) = defaultScale;
    *(f32 *)(selfBytes + 0x18) = defaultScale;
    memset(selfBytes + 0x20, 0, 0x10);
    *(f32 *)(selfBytes + 0x1C) = gConstFloatOne;
    sourceInterface = *(SecondVTable **)(selfBytes + 0x38);
    initValue = sourceInterface->g26();
    LoadFloatOption(initValue, &lbl_8055A480, (f32 *)(selfBytes + 0x1C));
}

#pragma cplusplus on
/* Thunk: dispatch virtual method f26 on the child object referenced at +4 of
 * holder. The two leading CodeWarrior vtable slots put f26 at byte offset 0x70. */
/* Thunk: calls vtable slot +0x70 (the 26th method, f26) on the child object referenced at +4 of holder. */ extern "C" void invokeChildVirtual70(void *holder) {
    class Inner {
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
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void f21();
        virtual void f22();
        virtual void f23();
        virtual void f24();
        virtual void f25();
        virtual void f26();
    };
    struct Holder {
        int pad;
        Inner *child;
    };
    ((Holder *)holder)->child->f26();
}
#pragma cplusplus off

/* Bind a source object: store its pointer at +0x34 and copy its element index (+0x1EC) into +0x3C. */ void bindSourceObject(void *self, void *source) {
    /* Bind a source object: store its pointer at +0x34 and copy its element index (+0x1EC) into +0x3C. */
    *(void **)((char *)self + 0x34) = source;
    *(int *)((char *)self + 0x3C) = *(int *)((char *)source + 0x1EC);
}

/* Clear the source-interface pointer at +0x38; when freeObject > 0, also free the object itself. */ void *clearSourceInterfaceAndFree(void *object, int freeObject) {
    /* Clear a word at +0x38; if doDestroy > 0 also run cleanup via fn_80128668(obj). */
    if (object != 0) {
        *(int *)((char *)object + 0x38) = 0;
        if (freeObject > 0) {
            fn_80128668(object);
        }
    }
    return object;
}

#pragma cplusplus on
#pragma scheduling off
extern "C" void fn_801916F4(void *arg0) {
    struct Obj {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7(int);
    };
    Obj *obj = *(Obj **)((u8 *)arg0 + 0x38);
    obj->f7(0);
    if (*(s32 *)((u8 *)arg0 + 0x30) != 0) {
        s32 *temp;
        temp = (s32 *)((u8 *)arg0 + 0x30);
        *temp = 4;
        f32 value = gConstFloatZero;
        s32 invalid = -1;
        *(s32 *)((u8 *)arg0 + 0x0C) = invalid;
        *(f32 *)((u8 *)arg0 + 0x40) = value;
    }
}
#pragma cplusplus off
extern char *strcpy(char *, const char *);
extern unsigned char gCarRecordTable[];
/* Global table of 0xA0-byte car records this function fills from a car. */
#define sCarTable gCarRecordTable
#define kInitZero gConstFloatZero  /* 0.0f */
#define kInitOne  gConstFloatOne  /* 1.0f */
#pragma scheduling invalid_target
/* Fill this car's 0xA0-byte record in the global car table: copy its name from
 * the racer object, then initialise the four groups of float parameters to
 * 0/1 defaults.  Returns the destination record pointer. */
/* Fills this car's 0xA0-byte record in the global car table: copies its name from the racer object and initialises four groups of float parameters to 0/1 defaults; returns the record pointer. */ int initCarParameters(void *racer) {
    unsigned char *record;
    record = sCarTable + *(int *)((char *)racer + 0x28) * 0xA0;
    strcpy((char *)record, *(char **)((char *)racer + 0x20) + 0x234);
    record = sCarTable + *(int *)((char *)racer + 0x28) * 0xA0;
    *(float *)(record + 0x28) = kInitZero;
    *(float *)(record + 0x24) = kInitZero;
    *(float *)(record + 0x20) = kInitZero;
    *(float *)(record + 0x34) = kInitOne;
    *(float *)(record + 0x30) = kInitOne;
    *(float *)(record + 0x2C) = kInitOne;
    *(float *)(record + 0x38) = kInitOne;
    *(float *)(record + 0x3C) = kInitOne;
    record = sCarTable + *(int *)((char *)racer + 0x28) * 0xA0;
    *(float *)(record + 0x48) = kInitZero;
    *(float *)(record + 0x44) = kInitZero;
    *(float *)(record + 0x40) = kInitZero;
    *(float *)(record + 0x54) = kInitOne;
    *(float *)(record + 0x50) = kInitOne;
    *(float *)(record + 0x4C) = kInitOne;
    *(float *)(record + 0x58) = kInitOne;
    *(float *)(record + 0x5C) = kInitOne;
    record = sCarTable + *(int *)((char *)racer + 0x28) * 0xA0;
    *(float *)(record + 0x68) = kInitZero;
    *(float *)(record + 0x64) = kInitZero;
    *(float *)(record + 0x60) = kInitZero;
    *(float *)(record + 0x74) = kInitOne;
    *(float *)(record + 0x70) = kInitOne;
    *(float *)(record + 0x6C) = kInitOne;
    *(float *)(record + 0x78) = kInitOne;
    *(float *)(record + 0x7C) = kInitOne;
    record = sCarTable + *(int *)((char *)racer + 0x28) * 0xA0;
    *(float *)(record + 0x88) = kInitZero;
    *(float *)(record + 0x84) = kInitZero;
    *(float *)(record + 0x80) = kInitZero;
    *(float *)(record + 0x94) = kInitOne;
    *(float *)(record + 0x90) = kInitOne;
    *(float *)(record + 0x8C) = kInitOne;
    *(float *)(record + 0x98) = kInitOne;
    *(float *)(record + 0x9C) = kInitOne;
    return (int)record;
}

#pragma cplusplus on
/* Publish the auto-shifting and auto-clutch flags (+4/+5) as a checkbox-style 3-entry list ("auto_shifting", "auto_clutch", terminator) for the menu object at menu, and send the current car record value (getCarIndex of +0x34) to the setup's value interface at +0x38. */ extern "C" void setDriveAssistMenuEntries(void *self, void *menu) {
    struct Entry {
        void *ptr;
        int flag;
        const char *name;
    };
    class ObjA {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7(int);
    };
    class ObjB {
    public:
        virtual void f0(Entry *);
    };
    extern char lbl_80332EEC[];
    extern char lbl_80332EFC[];
    Entry buf[3] = {
        { (char *)self + 4, 1, lbl_80332EEC },
        { (char *)self + 5, 1, lbl_80332EFC },
        { 0, 0, 0 },
    };
    ((ObjA *)*(void **)((char *)self + 0x38))->f7(((int (*)(int))getCarIndex)(*(int *)((char *)self + 0x34)));
    ((ObjB *)menu)->f0(buf);
}
#pragma cplusplus off

#pragma push
#pragma processor 750
#pragma cplusplus on
/* Per-frame state machine for the controller at ctrl: state at +0x30 (0 = off,
   4 = ready, 5.. = counting, 3 = loop), actor pointer at +0x34, and a
   speed()/result() interface at +0x38. Returns while off. If the actor's
   +0x2618 timer exceeds 1.0 it drops back to state 4. Otherwise it samples the
   interface's speed() and result() and the dot product of the actor's +0x54 and
   +0x118 vectors; when moving fast enough (speed > 0.1) and that dot is under
   the per-state threshold (0.888889 in state 4, else 2.66667) and result() == 0,
   it advances 4 -> 5 and then counts up each frame, wrapping to 3 after 0x1D
   frames or as soon as the dot falls under -1.33333. Any other failure -> 4. */
/* Per-frame tracking-controller state machine: when the actor's timer is under 1.0 and its speed()/result() interface and the dot of its +0x54/+0x118 vectors say it is aligned, advance the controller state (4 ready -> 5 counting -> 3 loop) and reset to 4 on failure. */ extern "C" void updateTrackingController(void *ctrl) {
    class Interface {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual f32 speed();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual s32 result();
    };
    s32 aligned;
    s32 state;
    bool fast;
    s32 result;
    s32 next;
    f32 speed;
    f32 dot;
    if (*(s32 *)((u8 *)ctrl + 0x30) == 0)
        return;
    if (*(f32 *)((u8 *)*(void **)((u8 *)ctrl + 0x34) + 0x2618) > gConstFloatOne) {
        *(s32 *)((u8 *)ctrl + 0x30) = 4;
        return;
    }
    speed = ((Interface *)*(void **)((u8 *)ctrl + 0x38))->speed();
    result = ((Interface *)*(void **)((u8 *)ctrl + 0x38))->result();
    fast = speed > lbl_805620C0;
    dot = PSVECDotProduct((u8 *)*(void **)((u8 *)ctrl + 0x34) + 0x54,
                          (u8 *)*(void **)((u8 *)ctrl + 0x34) + 0x118);
    state = *(s32 *)((u8 *)ctrl + 0x30);
    if (state == 4) {
        aligned = 0;
        if (fast && dot < lbl_805620C4)
            aligned = 1;
    } else {
        aligned = 0;
        if (fast && dot < lbl_805620C8)
            aligned = 1;
    }
    if ((aligned == 0) || (result != 0)) {
        *(s32 *)((u8 *)ctrl + 0x30) = 4;
        return;
    }
    if (state == 4) {
        *(s32 *)((u8 *)ctrl + 0x30) = 5;
        return;
    }
    if (state >= 5) {
        next = *(volatile s32 *)((u8 *)ctrl + 0x30) + 1;
        *(s32 *)((u8 *)ctrl + 0x30) = next;
        if (next - 5 == 0x1D)
            *(s32 *)((u8 *)ctrl + 0x30) = 3;
        if (dot < lbl_805620CC)
            *(s32 *)((u8 *)ctrl + 0x30) = 3;
    }
}
#pragma cplusplus off
#pragma pop

#pragma scheduling on
/* Return 1 if bit 1 of the packed flags byte at +7 of the child object (container+8) is set, else 0. */ int isChildFlagsBit1Set(void *obj) {
    /* Return bit 1 of the flags byte at +7 of the child object referenced by obj+8, normalized to 0/1. */
    int bit = (*(unsigned char *)((char *)*(void **)((char *)obj + 8) + 7) >> 1) & 1;
    return (int)((unsigned int)(-bit | bit) >> 31);
}

extern void updateTrackingController(void *);
extern char *getSharedDefaultVector(void);
extern f32 PSVECMag(const void *);
extern f32 PSVECDotProduct(const void *, const void *);
extern void *getRaceStateBlock(void);
extern int getCarEngineSoundMax(void *);
extern void sortProxerRowIndices(int, int);
extern void setTruckFloat25DC(void *, f32);
extern void setTruckSteeringField25E0(void *, f32);
extern void setTruckBrakeValue(void *, f32);
extern volatile f32 lbl_8055E51C;
extern int defaultProxer;
extern f32 gConstFloatZero, gConstFloatOne, lbl_80562094, lbl_805620D0;
extern f32 lbl_805620D4, lbl_805620D8;
extern u8 lbl_8055E52A;
extern void applyForceAtPoint(void *, f32 *, f32 *);
extern f64 cos(f32);
extern f64 sin(f32, f32, f32);
extern M2C_UNK fmodThunk(f32, f64);
extern s32 getGlobalModeFlagPrevFrame(void);
extern s32 getMenuHoldsGamePrevFrame(void);
extern void setTruckFloat25E8(void *, f32);
extern void setTruckFloat25EC(void *);
extern void setCarGearDir(void *, s32);
extern void resetCarGearDir(void *);
extern void setTruckStateFlag260D(void *, s32);
extern void setCarFloat2600(void *);
extern void setCarFloat2604(void *, f32);
extern f32 getDefaultOffsetZ(void *, f32);
extern void getZeroFloatParam(void *, f32);
extern s32 getCarIndex();
extern void notifyArenaMasterOfTruck(s32);
extern s32 isReplayModeActive(void);
extern void **findEntryValue(s32, M2C_UNK);
extern s32 s_optionFlags;
extern f32 sCurrentGameTime;
extern u8 lbl_8055E52B, lbl_8055E52C;
extern f32 lbl_80562098, lbl_805620A8, lbl_805620BC, lbl_805620C0;
extern f32 lbl_805620DC, lbl_805620E0, lbl_805620E4, lbl_805620E8;
extern f32 lbl_805620EC, lbl_805620F0, lbl_805620F4, lbl_805620F8;
extern f32 lbl_805620FC, lbl_80562100, lbl_80562104, lbl_80562108;
extern f32 lbl_8056210C, lbl_80562110, lbl_80562114, lbl_80562118;
extern f64 lbl_80562120;
extern f32 lbl_80562128, lbl_8056212C, lbl_80562130, lbl_80562134;
#pragma scheduling invalid_target
extern f32 s_floatEpsilon, lbl_80562098, lbl_805620A8, lbl_805620BC, lbl_805620C0;
extern f32 __fabsf(f32);
#pragma scheduling invalid_target
void fn_80191AB4(void *arg0) {
    f32 sp70;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp88;
    f32 sp6C;
    f32 sp68;
    f32 sp20[3];
    f32 sp18[2];
    struct { f32 pad[4]; f32 vecE[3], vecD[3], vecC[3], vecB[3], vecA[3]; } vectors;
    f32 sp10;
    s32 spC;
    s32 sp8;                                        /* compiler-managed */
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f24_4;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f5_5;
    f32 temp_f5_6;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f24;
    f32 var_f24_2;
    f32 var_f28;
    f32 var_f29;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f3_3;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f5;
    f32 var_f8;
    s32 temp_r29;
    
    s32 var_r3;
    u32 temp_r0;
    u32 temp_r3_30;
    void **temp_r3;
    void **temp_r3_10;
    void **temp_r3_11;
    void **temp_r3_12;
    void **temp_r3_13;
    void **temp_r3_14;
    void **temp_r3_15;
    void **temp_r3_16;
    void **temp_r3_17;
    void **temp_r3_18;
    void **temp_r3_19;
    void **temp_r3_20;
    void **temp_r3_21;
    void **temp_r3_22;
    void **temp_r3_23;
    void **temp_r3_24;
    void **temp_r3_25;
    void **temp_r3_26;
    void **temp_r3_27;
    void **temp_r3_28;
    void **temp_r3_29;
    void **temp_r3_2;
    void **temp_r3_31;
    void **temp_r3_36;
    void **temp_r3_37;
    void **temp_r3_38;
    void **temp_r3_39;
    void **temp_r3_3;
    void **temp_r3_40;
    void **temp_r3_41;
    void **temp_r3_42;
    void **temp_r3_4;
    void **temp_r3_5;
    void **temp_r3_6;
    void **temp_r3_8;
    void **temp_r3_9;
    void *temp_r30;
    void *temp_r30_3;
    void *temp_r30_4;
    void *temp_r3_32;
    void *temp_r3_33;
    void *temp_r3_34;
    void *temp_r3_35;
    void *temp_r3_7;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_6;

    updateTrackingController(arg0);
    lbl_8055E51C = PSVECMag(((char *(*)(void *))getSharedDefaultVector)((*(void **)((char *)(arg0) + 0x34))));
    temp_r4 = (*(void **)((char *)(arg0) + 0x34));
    temp_r3 = (*(void ***)((char *)(arg0) + 0x38));
    temp_f31 = PSVECDotProduct(((u8 *)temp_r4 + 0x118), ((u8 *)temp_r4 + 0x54));
    (*(s32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x64))((*(void ***)((char *)(arg0) + 0x38)));
    if ((*(s32 *)((char *)(getRaceStateBlock()) + 0x10)) & 2) {
        var_f29 = lbl_80562094;
    } else {
        var_f29 = gConstFloatOne;
    }
    temp_r3_2 = (*(void ***)((char *)(arg0) + 0x38));
    (*(s32 (**)(void **, s32))((char *)(*temp_r3_2) + 8))(temp_r3_2, getCarEngineSoundMax((*(void **)((char *)(arg0) + 0x34))));
    sortProxerRowIndices(defaultProxer, (*(s32 *)((char *)(arg0) + 0x3C)));
    temp_r4_2 = (*(void **)((char *)(arg0) + 0x34));
    temp_r3_3 = (*(void ***)((char *)(arg0) + 0x38));
    setTruckFloat25DC((*(void **)((char *)(arg0) + 0x34)), var_f29 * ((temp_f24 = gConstFloatZero) + (*(f32 (**)(void **, f32))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0xC))((*(void ***)((char *)(arg0) + 0x38)), (f32) __fabsf(PSVECDotProduct(((u8 *)temp_r4_2 + 0x118), ((u8 *)temp_r4_2 + 0x54))))));
    temp_r3_4 = (*(void ***)((char *)(arg0) + 0x38));
    if ((*(f32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x1C))((*(void ***)((char *)(arg0) + 0x38))) < lbl_805620D0) {
        temp_r3_5 = (*(void ***)((char *)(arg0) + 0x38));
        (*(s32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x10))((*(void ***)((char *)(arg0) + 0x38)));
        ((void (*)(void *))setTruckSteeringField25E0)((*(void **)((char *)(arg0) + 0x34)));
    } else {
        setTruckSteeringField25E0((*(void **)((char *)(arg0) + 0x34)), gConstFloatZero);
    }
    temp_r3_6 = (*(void ***)((char *)(arg0) + 0x38));
    temp_r4_3 = (*(void **)((char *)(arg0) + 0x34));
    (*(s8 *)((char *)(temp_r4_3) + 0x260E)) = (*(s8 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x30))((*(void ***)((char *)(arg0) + 0x38)));
    if ((*(s32 *)((char *)(getRaceStateBlock()) + 4)) & 0x20000) {
        var_f28 = gConstFloatOne;
    } else {
        var_f28 = gConstFloatHalf;
    }
    if ((s32) (gFrameCount - (*(s32 *)((char *)(arg0) + 0xC))) > 0xA) {
        temp_r4_4 = (*(void **)((char *)(arg0) + 0x34));
        if (((*(f32 *)((char *)(temp_r4_4) + 0x25F4)) > lbl_805620D4) && (temp_f31 < lbl_805620D8) && ((s32) (*(s32 *)((char *)(temp_r4_4) + 0x2620)) >= 3) && ((s32) lbl_8055E52A == 0)) {
            var_f0 = gConstFloatOne;
            vectors.vecA[0] = (*(f32 *)((char *)(temp_r4_4) + 0x54)) + ((*(f32 *)((char *)(temp_r4_4) + 0x48)) * gConstFloatZero);
            vectors.vecA[1] = (*(f32 *)((char *)(temp_r4_4) + 0x58)) + ((*(f32 *)((char *)(temp_r4_4) + 0x4C)) * gConstFloatZero);
            vectors.vecA[2] = (*(f32 *)((char *)(temp_r4_4) + 0x5C)) + ((*(f32 *)((char *)(temp_r4_4) + 0x50)) * gConstFloatZero);
            temp_r3_7 = (*(void **)((char *)(arg0) + 0x34));
            temp_f1 = (*(f32 *)((char *)(temp_r3_7) + 0x25F0));
            if (var_f0 >= temp_f1) var_f0 = temp_f1;
            if (var_f0 <= lbl_80562094) var_f0 = lbl_80562094;
            if (gConstFloatOne < (((*(f32 *)((char *)(temp_r3_7) + 0x25D4)) - lbl_805620DC) / lbl_805620E0)) {

            }
            var_f4 = gConstFloatOne;
            temp_f2 = var_f4 - gConstFloatZero;
            temp_f1_2 = lbl_805620E4 * (var_f0 * -(*(f32 *)((char *)(temp_r3_7) + 0x128)));
            if (var_f4 >= temp_f1_2) var_f4 = temp_f1_2;
            if (var_f4 <= gConstFloatZero) var_f4 = gConstFloatZero;
            var_f8 = gConstFloatOne;
            temp_f5 = var_f8 - (temp_f2 * var_f4 * (var_f0 * var_f0));
            vectors.vecA[0] *= temp_f5;
            vectors.vecA[1] *= temp_f5;
            vectors.vecA[2] *= temp_f5;
            temp_f1_3 = var_f8 - ((*(f32 *)((char *)((*(void **)((char *)(arg0) + 0x34))) + 0x25D4)) / lbl_805620A8);
            if (var_f8 >= temp_f1_3) var_f8 = temp_f1_3;
            if (var_f8 <= gConstFloatZero) var_f8 = gConstFloatZero;
            temp_f7 = var_f8 * (lbl_805620E8 * (var_f0 * (f32) __fabsf(var_f0)));
            temp_f5_2 = vectors.vecA[0] + ((*(f32 *)((char *)(temp_r4_4) + 0x3C)) * temp_f7);
            vectors.vecA[0] = temp_f5_2;
            temp_f4 = vectors.vecA[1] + ((*(f32 *)((char *)(temp_r4_4) + 0x40)) * temp_f7);
            vectors.vecA[1] = temp_f4;
            temp_f0 = vectors.vecA[2] + ((*(f32 *)((char *)(temp_r4_4) + 0x44)) * temp_f7);
            vectors.vecA[2] = temp_f0;
            temp_f6 = lbl_805620EC * var_f28 * (*(f32 *)((char *)((*(void **)((char *)(arg0) + 0x34))) + 0x25F8));
            temp_f3 = temp_f5_2 * temp_f6;
            vectors.vecA[0] = temp_f3;
            vectors.vecA[1] = temp_f4 * temp_f6;
            vectors.vecA[2] = temp_f0 * temp_f6;
            vectors.vecB[0] = (*(f32 *)((char *)(temp_r4_4) + 0x60)) + ((*(f32 *)((char *)(temp_r4_4) + 0x54)) * lbl_805620F0);
            vectors.vecB[1] = (*(f32 *)((char *)(temp_r4_4) + 0x64)) + ((*(f32 *)((char *)(temp_r4_4) + 0x58)) * lbl_805620F0);
            temp_f1_4 = (*(f32 *)((char *)(temp_r4_4) + 0x5C)) * lbl_805620F0;
            vectors.vecB[2] = (*(f32 *)((char *)(temp_r4_4) + 0x68)) + temp_f1_4;
            if (getCarIndex((*(void **)((char *)(arg0) + 0x34)), temp_f1_4, lbl_805620F0, temp_f3, temp_f4, temp_f5_2, temp_f6, temp_f7) < 0) {
                if ((f32) __fabsf(temp_f31) < lbl_805620D8) {
                    vectors.vecA[0] *= lbl_80562094;
                    vectors.vecA[1] *= lbl_80562094;
                    vectors.vecA[2] *= lbl_80562094;
                } else {
                    vectors.vecA[0] *= gConstFloatZero;
                    vectors.vecA[1] *= gConstFloatZero;
                    vectors.vecA[2] *= gConstFloatZero;
                }
            }
            applyForceAtPoint((*(void **)((char *)(arg0) + 0x34)), &vectors.vecA[0], &vectors.vecB[0]);
        }
    }
    if ((s32) (*(s32 *)((char *)((*(void **)((char *)(arg0) + 0x34))) + 0x2620)) >= 3) {
        temp_r3_8 = (*(void ***)((char *)(arg0) + 0x38));
        if ((*(f32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x14))((*(void ***)((char *)(arg0) + 0x38))) > lbl_805620C0) {
            temp_r30 = (*(void **)((char *)(arg0) + 0x34));
            temp_f2_2 = lbl_805620F4 * var_f28;
            temp_f30 = (*(f32 *)((char *)(temp_r30) + 0x25F0));
            temp_f0_2 = (*(f32 *)((char *)(temp_r30) + 0x54)) + ((*(f32 *)((char *)(temp_r30) + 0x48)) * gConstFloatZero);
            vectors.vecC[0] = temp_f0_2;
            temp_f0_3 = (*(f32 *)((char *)(temp_r30) + 0x58)) + ((*(f32 *)((char *)(temp_r30) + 0x4C)) * gConstFloatZero);
            vectors.vecC[1] = temp_f0_3;
            temp_f3_2 = (*(f32 *)((char *)(temp_r30) + 0x5C));
            temp_f4_2 = (*(f32 *)((char *)(temp_r30) + 0x50)) * gConstFloatZero;
            vectors.vecC[0] = temp_f0_2 * temp_f2_2;
            temp_f1_5 = temp_f3_2 + temp_f4_2;
            vectors.vecC[1] = temp_f0_3 * temp_f2_2;
            temp_f0_4 = temp_f1_5 * temp_f2_2;
            vectors.vecC[2] = temp_f0_4;
            temp_r3_9 = (*(void ***)((char *)(arg0) + 0x38));
            temp_f1_6 = (*(f32 (**)(void **, f32, f32, f32, f32, f32))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x14))((*(void ***)((char *)(arg0) + 0x38)), temp_f1_5, temp_f2_2, temp_f3_2, temp_f4_2, gConstFloatZero);
            temp_f7_2 = gConstFloatOne - (temp_f30 * temp_f30);
            vectors.vecC[0] = vectors.vecC[0] * temp_f1_6 * temp_f7_2;
            vectors.vecC[1] = vectors.vecC[1] * temp_f1_6 * temp_f7_2;
            vectors.vecC[2] = temp_f0_4 * temp_f1_6 * temp_f7_2;
            vectors.vecD[0] = (*(f32 *)((char *)(temp_r30) + 0x60)) + ((*(f32 *)((char *)(temp_r30) + 0x54)) * lbl_805620F0);
            vectors.vecD[1] = (*(f32 *)((char *)(temp_r30) + 0x64)) + ((*(f32 *)((char *)(temp_r30) + 0x58)) * lbl_805620F0);
            vectors.vecD[2] = (*(f32 *)((char *)(temp_r30) + 0x68)) + ((*(f32 *)((char *)(temp_r30) + 0x5C)) * lbl_805620F0);
            if (temp_f31 > lbl_805620F8) {
                applyForceAtPoint((*(void **)((char *)(arg0) + 0x34)), &vectors.vecC[0], &vectors.vecD[0]);
            }
        }
    }
    if ((s32) (*(s32 *)((char *)(arg0) + 0x30)) != 3) {
        temp_r3_10 = (*(void ***)((char *)(arg0) + 0x38));
        (*(s32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x14))((*(void ***)((char *)(arg0) + 0x38)));
        ((void (*)(void *))setTruckBrakeValue)((*(void **)((char *)(arg0) + 0x34)));
    } else {
        setTruckBrakeValue((*(void **)((char *)(arg0) + 0x34)), gConstFloatZero);
    }
    temp_r3_11 = (*(void ***)((char *)(arg0) + 0x38));
    (*(s32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x1C))((*(void ***)((char *)(arg0) + 0x38)));
    setTruckFloat25EC((*(void **)((char *)(arg0) + 0x34)));
    temp_r3_12 = (*(void ***)((char *)(arg0) + 0x38));
    (*(s32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x44))((*(void ***)((char *)(arg0) + 0x38)));
    setCarFloat2600((*(void **)((char *)(arg0) + 0x34)));
    temp_r3_13 = (*(void ***)((char *)(arg0) + 0x38));
    setCarFloat2604((*(void **)((char *)(arg0) + 0x34)), var_f29 * (*(f32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x48))((*(void ***)((char *)(arg0) + 0x38))));
    temp_r3_14 = (*(void ***)((char *)(arg0) + 0x38));
    temp_r3_15 = (*(void ***)((char *)(arg0) + 0x38));
    var_f24 = (*(f32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x18))((*(void ***)((char *)(arg0) + 0x38)));
    if (((*(s32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x34))((*(void ***)((char *)(arg0) + 0x38))) != 0) || ((s32) (*(s32 *)((char *)(arg0) + 0x30)) == 3)) {
        setCarGearDir((*(void **)((char *)(arg0) + 0x34)), -1);
        temp_r4_5 = (*(void **)((char *)(arg0) + 0x34));
        if ((PSVECDotProduct(((u8 *)temp_r4_5 + 0x118), ((u8 *)temp_r4_5 + 0x54)) < lbl_805620FC) || (temp_r3_16 = (*(void ***)((char *)(arg0) + 0x38)), (((*(f32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x10))((*(void ***)((char *)(arg0) + 0x38))) > lbl_80562100) != 0))) {
            temp_r3_17 = (*(void ***)((char *)(arg0) + 0x38));
            temp_f1_7 = (*(f32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x10))((*(void ***)((char *)(arg0) + 0x38)));
            var_f0_2 = gConstFloatOne;
            if (var_f0_2 <= temp_f1_7) var_f0_2 = temp_f1_7;
            setTruckSteeringField25E0((*(void **)((char *)(arg0) + 0x34)), var_f0_2);
        } else {
            setTruckBrakeValue((*(void **)((char *)(arg0) + 0x34)), gConstFloatOne);
            var_f24 = gConstFloatZero;
            if ((*(f32 *)((char *)((*(void **)((char *)(arg0) + 0x34))) + 0x25D0)) < lbl_80562104) {
                temp_r3_18 = (*(void ***)((char *)(arg0) + 0x38));
                temp_f1_8 = (*(f32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x10))((*(void ***)((char *)(arg0) + 0x38)));
                var_f0_3 = gConstFloatOne;
                if (var_f0_3 <= temp_f1_8) var_f0_3 = temp_f1_8;
                setTruckSteeringField25E0((*(void **)((char *)(arg0) + 0x34)), var_f0_3);
            }
        }
    } else if ((s32) (*(u8 *)((char *)(arg0) + 4)) != 0) {
        if (((*(f32 *)((char *)((*(void **)((char *)(arg0) + 0x34))) + 0x25CC)) > gConstFloatZero) || (getCarIndex() > 0) || (temp_r3_19 = (*(void ***)((char *)(arg0) + 0x38)), (((*(f32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x10))((*(void ***)((char *)(arg0) + 0x38))) > gConstFloatHalf) != 0))) {
            resetCarGearDir((*(void **)((char *)(arg0) + 0x34)));
        }
    } else {
        temp_r3_20 = (*(void ***)((char *)(arg0) + 0x38));
        setCarGearDir((*(void **)((char *)(arg0) + 0x34)), (*(s32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x20))((*(void ***)((char *)(arg0) + 0x38))));
        temp_r3_21 = (*(void ***)((char *)(arg0) + 0x38));
        (*(s32 (**)(void **, s32))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x24))((*(void ***)((char *)(arg0) + 0x38)), getCarIndex((*(void **)((char *)(arg0) + 0x34))));
    }
    temp_r3_22 = (*(void ***)((char *)(arg0) + 0x38));
    temp_f0_5 = gConstFloatOne - (*(f32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x1C))((*(void ***)((char *)(arg0) + 0x38)));
    if (var_f24 <= temp_f0_5) var_f24 = temp_f0_5;
    setTruckFloat25E8((*(void **)((char *)(arg0) + 0x34)), var_f24);
    if (((s32) lbl_8055E52B != 0) && (temp_r3_23 = (*(void ***)((char *)(arg0) + 0x38)), (((*(s32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x3C))((*(void ***)((char *)(arg0) + 0x38))) == 0) == 0))) {
        0;
        if (((s32) lbl_8055E52C == 0) && (((s32) lbl_8055E52B != 0) || ((s32) (((u32) 0 >> 0x1DU) & 1) != 0))) {
            notifyArenaMasterOfTruck((*(s32 *)((char *)(arg0) + 0x3C)));
        }
        lbl_8055E52C = 1;
    } else {
        lbl_8055E52C = 0;
    }
    temp_r3_24 = (*(void ***)((char *)(arg0) + 0x38));
    temp_r29 = (*(s32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x2C))((*(void ***)((char *)(arg0) + 0x38)));
    if ((getGlobalModeFlagPrevFrame() != 0) || (getMenuHoldsGamePrevFrame() != 0)) {
        setTruckBrakeValue((*(void **)((char *)(arg0) + 0x34)), gConstFloatOne);
        setTruckSteeringField25E0((*(void **)((char *)(arg0) + 0x34)), gConstFloatZero);
        setTruckFloat25DC((*(void **)((char *)(arg0) + 0x34)), gConstFloatZero);
        if ((s32) (*(u8 *)((char *)(arg0) + 4)) == 0) {
            setCarGearDir((*(void **)((char *)(arg0) + 0x34)), 0);
            temp_r3_25 = (*(void ***)((char *)(arg0) + 0x38));
            (*(s32 (**)(void **, s32))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x24))((*(void ***)((char *)(arg0) + 0x38)), 0);
        }
        setTruckStateFlag260D((*(void **)((char *)(arg0) + 0x34)), 0);
    } else {
        setTruckStateFlag260D((*(void **)((char *)(arg0) + 0x34)), temp_r29);
        var_r3 = 0;
        if ((s_optionFlags & 1) && (s_optionFlags & 8)) {
            var_r3 = 1;
        }
        if (var_r3 != 0) {
            temp_r3_26 = findEntryValue((*(s32 *)((char *)(arg0) + 0x3C)), 0);
            if (temp_r3_26 != NULL) {
                sp8 = 0;
                temp_r3_27 = (*(void ***)((char *)(arg0) + 0x38));
                sp8 = (*(s8 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x2C))((*(void ***)((char *)(arg0) + 0x38)));
                temp_r3_28 = (*(void ***)((char *)((*(void **)((char *)(arg0) + 0x34))) + 0x270));
                if ((s32) (*(u8 *)((char *)((*(void *(**)(void **))((char *)(*temp_r3_28) + 0x10))(temp_r3_28)) + 0x28)) == 0) {
                    (*(s32 (**)(void **, void *, s8 *))((char *)(*temp_r3_26) + 8))(temp_r3_26, (*(void **)((char *)(arg0) + 0x34)), (s8 *)&sp8);
                }
            }
        }
    }
    temp_r3_29 = (*(void ***)((char *)((*(void **)((char *)(arg0) + 0x34))) + 0x270));
    if ((s32) (*(u8 *)((char *)((*(void *(**)(void **))((char *)(*temp_r3_29) + 0x10))(temp_r3_29)) + 0x28)) != 0) {
        setTruckBrakeValue((*(void **)((char *)(arg0) + 0x34)), gConstFloatOne);
        setTruckSteeringField25E0((*(void **)((char *)(arg0) + 0x34)), gConstFloatZero);
        setTruckFloat25DC((*(void **)((char *)(arg0) + 0x34)), gConstFloatZero);
    }
    temp_f24_2 = -PSVECDotProduct(((u8 *)arg0 + 0x10), ((u8 *)(*(void **)((char *)(arg0) + 0x34)) + 0x3C));
    temp_f1_9 = (f32) __fabsf(PSVECDotProduct(((u8 *)arg0 + 0x10), ((u8 *)(*(void **)((char *)(arg0) + 0x34)) + 0x54)));
    if (temp_f24_2 >= gConstFloatZero) {
        var_f2 = gConstFloatOne;
    } else {
        var_f2 = lbl_80562094;
    }
    temp_r3_30 = (u32) gFrameCount >> 0x1FU;
    sp8 = (gFrameCount << 0x1E); temp_r0 = sp8 - temp_r3_30;
    (*(f32 *)((char *)(((u8 *)arg0 + ((((temp_r0 << 2) | (temp_r0 >> 0x1EU)) + temp_r3_30) * 4))) + 0x20)) = (f32) (lbl_805620C0 * (temp_f24_2 + (var_f2 * (lbl_80562098 * temp_f1_9))));
    temp_f5_3 = (*(f32 *)((char *)(arg0) + 0x20));
    temp_f5_4 = (*(f32 *)((char *)(arg0) + 0x24));
    temp_f5_5 = (*(f32 *)((char *)(arg0) + 0x28));
    temp_f5_6 = (*(f32 *)((char *)(arg0) + 0x2C));
    temp_f4_3 = gConstFloatZero + (f32) __fabsf(temp_f5_3) + (f32) __fabsf(temp_f5_4) + (f32) __fabsf(temp_f5_5) + (f32) __fabsf(temp_f5_6);
    if ((gConstFloatZero + temp_f5_3 + temp_f5_4 + temp_f5_5 + temp_f5_6) > gConstFloatZero) {
        var_f0_4 = gConstFloatOne;
    } else {
        var_f0_4 = lbl_80562094;
    }
    temp_r4_6 = (*(void **)((char *)(arg0) + 0x34));
    temp_f2_3 = (*(f32 *)((char *)(temp_r4_6) + 0x24FC));
    temp_f1_10 = (*(f32 *)((char *)(temp_r4_6) + 0x2570));
    temp_f28 = temp_f4_3 * var_f0_4 * (*(f32 *)((char *)(arg0) + 0x1C)) * lbl_80562108;
    temp_f24_3 = temp_f2_3 + temp_f1_10;
    temp_f1_11 = ((f32 (*)(void *, void *, f32, f32))PSVECMag)((u8 *)((u8 *)temp_r4_6 + 0x26B4), temp_r4_6, temp_f1_10, temp_f2_3);
    var_f5 = gConstFloatOne;
    temp_f0_6 = lbl_805620BC * (*(f32 *)((char *)((*(void **)((char *)(arg0) + 0x34))) + 0x264C));
    if (var_f5 >= temp_f0_6) var_f5 = temp_f0_6;
    var_f3 = gConstFloatOne;
    temp_f27 = (lbl_8056210C * temp_f1_11) + var_f5;
    (*(f32 *)((char *)(arg0) + 0x40)) = (f32) ((lbl_80562110 * (*(f32 *)((char *)(arg0) + 0x40))) + (lbl_80562114 * temp_f1_11));
    if (var_f3 >= temp_f24_3) var_f3 = temp_f24_3;
    if (var_f3 <= gConstFloatZero) var_f3 = gConstFloatZero;
    temp_f1_12 = lbl_80562118 * var_f3;
    temp_f26 = (*(f32 *)((char *)(arg0) + 0x40)) + temp_f1_12;
    getZeroFloatParam((*(void **)((char *)(arg0) + 0x34)), temp_f1_12);
    temp_r29 = ((u32) gFrameCount >> 1U) & 1;
    if ((getGlobalModeFlagPrevFrame() == 0) && (isReplayModeActive() != 0) && (getMenuHoldsGamePrevFrame() == 0) && (temp_r30_3 = (*(void **)((char *)(arg0) + 0x34)), __fabsf((*(f32 *)((char *)(temp_r30_3) + 0x2690))) <= s_floatEpsilon)) {
        fmodThunk(sCurrentGameTime, lbl_80562120);
        if (temp_r29 != 0) {
            var_f2_2 = lbl_80562094;
        } else {
            var_f2_2 = gConstFloatOne;
        }
        temp_f1_13 = lbl_805620D0 * temp_f27;
        temp_f24_4 = (temp_f1_13 + (lbl_805620D0 * temp_f26)) * var_f2_2;
        temp_r3_31 = (*(void ***)((char *)(arg0) + 0x38));
        (*(s32 (**)(void **, f32, f32, f32))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x50))((*(void ***)((char *)(arg0) + 0x38)), gConstFloatZero, lbl_805620D0 * getDefaultOffsetZ(temp_r30_3, temp_f1_13), temp_f28 + temp_f24_4);
        temp_r30_4 = (*(void **)((char *)(arg0) + 0x34));
        var_f1 = (*(f32 *)((char *)(temp_r30_4) + 0x25D4)) / lbl_805620D8;
        if (gConstFloatOne < var_f1) {
            var_f1 = gConstFloatOne;
        }
        if (var_f1 <= gConstFloatZero) var_f1 = gConstFloatZero;
        temp_f25 = gConstFloatOne * var_f1;
        vectors.vecE[0] = (*(f32 *)((char *)(temp_r30_4) + 0x124)) * lbl_80562128;
        vectors.vecE[1] = (*(f32 *)((char *)(temp_r30_4) + 0x128)) * lbl_80562128;
        vectors.vecE[2] = (*(f32 *)((char *)(temp_r30_4) + 0x12C)) * lbl_80562128;
        temp_f1_14 = PSVECMag(&vectors.vecE[0]);
        if (temp_f1_14 > lbl_8056212C) {
            temp_f4_4 = gConstFloatOne / temp_f1_14;
            temp_f30_2 = temp_f4_4 * vectors.vecE[1];
            temp_f29 = temp_f4_4 * vectors.vecE[0];
            temp_f31_2 = temp_f4_4 * vectors.vecE[2];
            temp_f28_2 = (f32) sin(vectors.vecE[1], vectors.vecE[0], temp_f4_4);
            temp_f9 = (f32) cos(temp_f1_14);
            temp_f0_7 = gConstFloatOne - temp_f9;
            temp_f3_3 = temp_f28_2 * temp_f31_2;
            temp_f6_2 = temp_f0_7 * temp_f29;
            temp_f4_5 = temp_f30_2 * temp_f6_2;
            sp68 = temp_f9 + (temp_f0_7 * (temp_f29 * temp_f29));
            temp_f6_3 = temp_f31_2 * temp_f6_2;
            temp_f2_4 = temp_f28_2 * temp_f30_2;
            sp6C = temp_f4_5 + temp_f3_3;
            temp_f3_4 = temp_f31_2 * (temp_f0_7 * temp_f30_2);
            temp_f0_8 = temp_f28_2 * temp_f29;
            sp74 = temp_f4_5 - temp_f3_3;
            sp70 = temp_f6_3 - temp_f2_4;
            sp78 = temp_f9 + (temp_f0_7 * (temp_f30_2 * temp_f30_2));
            sp7C = temp_f3_4 + temp_f0_8;
            sp80 = temp_f6_3 + temp_f2_4;
            sp84 = temp_f3_4 - temp_f0_8;
            sp88 = temp_f9 + (temp_f0_7 * (temp_f31_2 * temp_f31_2));
        } else {
            sp6C = gConstFloatZero;
            sp68 = gConstFloatOne;
            sp70 = gConstFloatZero;
            sp74 = gConstFloatZero;
            sp78 = gConstFloatOne;
            sp7C = gConstFloatZero;
            sp80 = gConstFloatZero;
            sp84 = gConstFloatZero;
            sp88 = gConstFloatOne;
        }
        temp_r3_32 = (*(void **)((char *)(arg0) + 0x34));
        temp_r3_33 = ((u8 *)temp_r3_32 + 0x3C);
        if (sp20 == temp_r3_33) {
            temp_f6_4 = (*(f32 *)((char *)(temp_r3_33) + 4));
            temp_f0_9 = (*(f32 *)((char *)(temp_r3_32) + 0x3C));
            temp_f7_3 = (*(f32 *)((char *)(temp_r3_33) + 8));
            sp20[0] = (temp_f7_3 * sp80) + ((temp_f0_9 * sp68) + (temp_f6_4 * sp74));
            sp20[1] = (temp_f7_3 * sp84) + ((temp_f0_9 * sp6C) + (temp_f6_4 * sp78));
            sp20[2] = (temp_f7_3 * sp88) + ((temp_f0_9 * sp70) + (temp_f6_4 * sp7C));
        } else {
            sp20[0] = ((*(f32 *)((char *)(temp_r3_33) + 8)) * sp80) + (((*(f32 *)((char *)(temp_r3_32) + 0x3C)) * sp68) + ((*(f32 *)((char *)(temp_r3_33) + 4)) * sp74));
            sp20[1] = ((*(f32 *)((char *)(temp_r3_33) + 8)) * sp84) + (((*(f32 *)((char *)(temp_r3_32) + 0x3C)) * sp6C) + ((*(f32 *)((char *)(temp_r3_33) + 4)) * sp78));
            sp20[2] = ((*(f32 *)((char *)(temp_r3_33) + 8)) * sp88) + (((*(f32 *)((char *)(temp_r3_32) + 0x3C)) * sp70) + ((*(f32 *)((char *)(temp_r3_33) + 4)) * sp7C));
        }
        var_f3_2 = gConstFloatZero;
        temp_f0_10 = gConstFloatOne - (gConstFloatHalf * ((*(f32 *)((char *)(temp_r30_4) + 0x2414)) + (*(f32 *)((char *)(temp_r30_4) + 0x2488))));
        if (var_f3_2 <= temp_f0_10) var_f3_2 = temp_f0_10;
        temp_r3_34 = (*(void **)((char *)(arg0) + 0x34));
        var_f24_2 = lbl_805620C0;
        temp_f0_11 = (*(f32 *)((char *)(temp_r3_34) + 0x25D4));
        if (var_f24_2 <= temp_f0_11) var_f24_2 = temp_f0_11;
        var_f2_3 = lbl_805620D4;
        temp_f0_12 = lbl_805620BC * (PSVECDotProduct(((u8 *)temp_r3_34 + 0x118), sp20) / var_f24_2);
        if (var_f2_3 >= temp_f0_12) var_f2_3 = temp_f0_12;
        if (var_f2_3 <= lbl_80562130) var_f2_3 = lbl_80562130;
        temp_r3_35 = (*(void **)((char *)(arg0) + 0x34));
        var_f3_3 = gConstFloatOne;
        temp_f0_13 = (f32) __fabsf((*(f32 *)((char *)(temp_r3_35) + 0x25F0))) / lbl_805620D0;
        if (var_f3_3 >= temp_f0_13) var_f3_3 = temp_f0_13;
        if (var_f3_3 <= gConstFloatZero) var_f3_3 = gConstFloatZero;
        var_f1_2 = (*(f32 *)((char *)(temp_r3_35) + 0x242C));
        if (var_f1_2 <= gConstFloatZero) var_f1_2 = gConstFloatZero;
        var_f4_2 = (*(f32 *)((char *)(temp_r3_35) + 0x23B8));
        if (var_f4_2 <= gConstFloatZero) var_f4_2 = gConstFloatZero;
        var_f1_3 = lbl_80562134 * (var_f4_2 + var_f1_2);
        if (var_f1_3 >= gConstFloatOne) var_f1_3 = gConstFloatOne;
        temp_r3_36 = (*(void ***)((char *)(arg0) + 0x38));
        (*(s32 (**)(void **, f32, f32, f32))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x54))((*(void ***)((char *)(arg0) + 0x38)), temp_f25 * var_f3_2 * var_f1_3, var_f2_3 * var_f3_3, lbl_805620D4);
        temp_r3_37 = (*(void ***)((char *)(arg0) + 0x38));
        (*(s32 (**)(void **, f32, f32))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x58))((*(void ***)((char *)(arg0) + 0x38)), temp_f27, temp_f26);
        temp_r3_38 = (*(void ***)((char *)(arg0) + 0x38));
        (*(s32 (**)(void **, s32))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x78))((*(void ***)((char *)(arg0) + 0x38)), 1);
    } else {
        temp_r3_39 = (*(void ***)((char *)(arg0) + 0x38));
        (*(s32 (**)(void **, s32))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x78))((*(void ***)((char *)(arg0) + 0x38)), 0);
    }
    temp_r3_40 = (*(void ***)((char *)(arg0) + 0x38));
    (*(s32 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x40))((*(void ***)((char *)(arg0) + 0x38)));
    temp_r3_41 = (*(void ***)((char *)(arg0) + 0x38));
    (*(s8 *)((char *)((*(void **)((char *)(arg0) + 0x34))) + 0x260C)) = (*(s8 (**)(void **))((char *)(*(*(void ***)((char *)(arg0) + 0x38))) + 0x4C))((*(void ***)((char *)(arg0) + 0x38)));
    (*(f32 *)((char *)(arg0) + 0x10)) = (f32) gConstFloatZero;
    (*(f32 *)((char *)(arg0) + 0x14)) = (f32) gConstFloatZero;
    (*(f32 *)((char *)(arg0) + 0x18)) = (f32) gConstFloatZero;
    sp18[0] = gConstFloatZero;
    sp18[1] = gConstFloatZero;
    sp10 = gConstFloatZero;
    temp_r3_42 = (*(void ***)((char *)((*(void **)((char *)(arg0) + 0x34))) + 0x270));
    (*(s32 (**)(void **, f32 *, f32 *, s32 *))((char *)(*temp_r3_42) + 0x28))(temp_r3_42, sp18, &sp10, &spC);
}
#pragma scheduling on
/* No-op stub: an empty hook in this audio/sound module, sitting between a
 * large audio-object setup routine and the f17() forwarding method invokeChildVirtual4C;
 * does nothing in this build. */
/* Unreferenced empty stub at 0x80192BE4; does nothing in this build. */ void noopStub80192BE4(void) {
}

#pragma push
#pragma cplusplus on
/* Forward the vtable slot 0x4C virtual call to the child object held at +4 of the container. */ extern "C" void invokeChildVirtual4C(void *self) {
    /* Forward the f17() virtual call to the child object held at +4 of the container. */
    class VTable {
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
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
    };
    VTable *child = *(VTable **)((char *)self + 4);
    child->f17();
}

#pragma cplusplus on
/* Forward the vtable slot 0x40 virtual call to the child object held at +4 of the container. */ extern "C" void invokeChildVirtual40(void *self) {
    /* Forward the f14() virtual call to the child object held at +4 of the container. */
    class VTable {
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
        virtual void f14();
    };
    VTable *child = *(VTable **)((char *)self + 4);
    child->f14();
}
#pragma cplusplus off

#pragma pop

#pragma cplusplus on
/* Forward the vtable slot 0x58 virtual call to the child object held at +4 of the container. */ extern "C" void invokeChildVirtual58(void *self) {
    /* Forward the f20() virtual call to the child object held at +4 of the container. */
    class VTable {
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
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
    };
    VTable *child = *(VTable **)((char *)self + 4);
    child->f20();
}

#pragma cplusplus on
/* Forward the vtable slot 0x54 virtual call to the child object held at +4 of the container. */ extern "C" void invokeChildVirtual54(void *self) {
    /* Forward the f19() virtual call to the child object held at +4 of the container. */
    class VTable {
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
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
    };
    VTable *child = *(VTable **)((char *)self + 4);
    child->f19();
}
#pragma cplusplus off

#pragma cplusplus off

#pragma cplusplus on
/* Thunk: dispatch virtual method f18 on the child object whose pointer is
 * stored at +4 of holder. CodeWarrior vtables carry two leading slots, so the
 * 19th virtual (f18) is reached at byte offset 0x50. */
/* Thunk: dispatch virtual f18 (slot 0x50, two leading vtable slots) on the child object stored at +4 of holder. */ extern "C" void forwardToChildF18(void *holder) {
    class VTable {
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
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
    };
    VTable *child = *(VTable **)((char *)holder + 4);
    child->f18();
}
#pragma cplusplus reset

/* Return bit 2 of the packed flags byte at +7 of the linked child object (obj+8), normalized to 0/1. */ s32 isChildFlagBit2Set(void *obj) {
    /* Return bit 2 of the packed flags byte at +7 of the child object referenced by obj+8, normalized to 0/1. */
    s32 bit = (*(u8 *)((char *)*(void **)((char *)obj + 8) + 7) >> 2) & 1;
    return (s32)((u32)(-bit | bit) >> 31);
}

/* Return the 3-bit state field (bits 5-7) of the flag byte at +7 of the object at container+8, minus one. */ int getChildStateMinusOne(void *container) {
    /* Return the 3-bit field at bits 5-7 of the packed flags byte at +7 of the child object referenced by obj+8, minus one. */
    return (((unsigned char)*(unsigned char *)((char *)*(void **)((char *)container + 8) + 7) >> 5) & 7) - 1;
}

#pragma scheduling invalid_target
extern f32 gConstFloatZero, gConstFloatOne, gByteMax;
#pragma scheduling invalid_target
/* Reads a packed byte at +6 in the object's linked data (+8), normalizes it to [0,1], and returns the scaled value. */
f32 getNormalizedPackedByte(void *arg0) {
    #define FLOAT_ZERO gConstFloatZero /* 0.0f: floor of the normalization */
    #define FLOAT_ONE  gConstFloatOne /* 1.0f: ceiling of the normalization */
    #define FLOAT_255  gByteMax /* 255.0f: 8-bit range divisor */
    u8 packed = *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 8) + 6);
    u8 raw;
    f32 normalized;
    f32 value;
    raw = (packed & 0xF0) | ((packed >> 4) & 0xF); /* swap the nibbles */
    normalized = ((f32)raw - FLOAT_ZERO) / FLOAT_255;
    if (FLOAT_ONE < normalized) {
        value = FLOAT_ONE;
    } else {
        value = ((f32)raw - FLOAT_ZERO) / FLOAT_255;
    }
    value = value > FLOAT_ZERO ? value : FLOAT_ZERO;
    return FLOAT_ZERO + value * FLOAT_ONE;
    #undef FLOAT_ZERO
    #undef FLOAT_ONE
    #undef FLOAT_255
}
#pragma scheduling on

#pragma scheduling invalid_target
extern f32 gConstFloatZero, gConstFloatOne, gByteMax, lbl_80562094, lbl_80562138;
#pragma scheduling invalid_target
f32 getByte5AsSignedUnit(void *object) {
    /* Map unsigned byte +5 of the object referenced at object+8 from 0..255 to the signed range -1..+1, clamped. */
    #define FLOAT_ZERO gConstFloatZero /* 0.0f: floor of the normalization */
    #define FLOAT_ONE  gConstFloatOne /* 1.0f: ceiling of the normalization */
    #define FLOAT_255  gByteMax /* 255.0f: 8-bit range divisor */
    #define NEG_ONE    lbl_80562094 /* -1.0f: floor of the signed range */
    #define RANGE_TWO  lbl_80562138 /* 2.0f: width of the signed range */
    u8 raw = *(u8 *)((u8 *)*(void **)((u8 *)object + 8) + 5);
    f32 normalized = ((f32)raw - FLOAT_ZERO) / FLOAT_255;
    f32 clamped;
    if (FLOAT_ONE < normalized) {
        clamped = FLOAT_ONE;
    } else {
        clamped = ((f32)raw - FLOAT_ZERO) / FLOAT_255;
    }
    clamped = clamped > FLOAT_ZERO ? clamped : FLOAT_ZERO;
    return NEG_ONE + clamped * RANGE_TWO;
    #undef FLOAT_ZERO
    #undef FLOAT_ONE
    #undef FLOAT_255
    #undef NEG_ONE
    #undef RANGE_TWO
}
#pragma scheduling on
extern f32 gConstFloatZero, gConstFloatOne, lbl_80562094, gByteMax, lbl_80562138;
#pragma scheduling invalid_target
/* Reads byte +4 from the object referenced at arg0+8, normalizes it to [0,1], and maps it to [-1,1] via lbl_80562094 + value*lbl_80562138. */
/* Map byte +4 of the linked data object (state+8) from [0,255] to [-1,1]: normalize by 255.0f, clamp to [0,1], then return -1.0f + 2.0f * value. */ f32 getByte4AsSignedUnit(void *object) {
    u8 rawByte = *(u8 *)((u8 *)*(void **)((u8 *)object + 8) + 4);
    f32 normalized = ((f32)rawByte - gConstFloatZero) / gByteMax;
    f32 clamped;
    if (gConstFloatOne < normalized) {
        clamped = gConstFloatOne;
    } else {
        clamped = ((f32)rawByte - gConstFloatZero) / gByteMax;
    }
    clamped = clamped > gConstFloatZero ? clamped : gConstFloatZero;
    return lbl_80562094 + clamped * lbl_80562138;
}
#pragma scheduling on

/* Return 1 if bit 0 of the packed flags byte at +7 of the child object (container+8) is set, else 0. */ s32 isChildFlagsBit0Set(void *container) {
    /* Return bit 0 of the packed flags byte at +7 of the child object referenced by obj+8, normalized to 0/1. */
    s32 bit = *(u8 *)((char *)*(void **)((char *)container + 8) + 7) & 1;
    return (s32)((u32)(-bit | bit) >> 31);
}

#pragma scheduling invalid_target
/* Return a normalized [0..1] value from the swapped low/high nibbles of the byte at state->data[6]. */
/* Return a normalized [0..1] value from the swapped low/high nibbles of the byte at state->data[6]. */ f32 getSwappedNibbleNormalized(void *state) {
    register u32 swappedNibbleByte;
    register u32 packedByte;
    f32 scaled;
    f32 value;
    packedByte = *(u8 *)((u8 *)*(void **)((u8 *)state + 8) + 6);
    swappedNibbleByte = packedByte & 0x0F;
    swappedNibbleByte = __rlwimi(swappedNibbleByte, packedByte, 4, 24, 27);
    scaled = ((f32)swappedNibbleByte - gConstFloatZero) / gByteMax;
    if (gConstFloatOne < scaled) {
        value = gConstFloatOne;
    } else {
        value = ((f32)(u8)swappedNibbleByte - gConstFloatZero) / gByteMax;
    }
    value = value > gConstFloatZero ? value : gConstFloatZero;
    return gConstFloatZero + value * gConstFloatOne;
}
#pragma scheduling on

extern f64 lbl_805620B0;
extern f32 gHalfwordMax, gSteeringMin, gSteeringSpan;
#pragma scheduling invalid_target
/* Reads the u16 at offset 0 of the object referenced at arg0+8, normalizes it to [0,1], and maps it to [-3,3] via gSteeringMin + value*gSteeringSpan. */
/* Normalize the u16 at offset 0 of the input block at +8 to [0,1] and map it to the [-3,3] steering range. */ /* Steering input decode: take the u16 raw angle at offset 0 of the linked input state (state+8), normalize it by gHalfwordMax to [0,1], clamp it, and map it to the steering range as gSteeringMin + value * gSteeringSpan. */ f32 getHalfword0AsSteering(void *object) {
    u16 rawAngle = *(u16 *)*(void **)((u8 *)object + 8);
    f32 normalized = ((f32)rawAngle - gConstFloatZero) / gHalfwordMax;
    f32 clamped;
    if (gConstFloatOne < normalized) {
        clamped = gConstFloatOne;
    } else {
        clamped = ((f32)rawAngle - gConstFloatZero) / gHalfwordMax;
    }
    clamped = clamped > gConstFloatZero ? clamped : gConstFloatZero;
    return gSteeringMin + clamped * gSteeringSpan;
}

#pragma cplusplus on
/* Forwards to vtable slot 0x8 on the child object stored at container+4 and returns its int result. */ extern "C" int invokeChildVirtual8(void *container) {
    /* Forward the first virtual call to the child object held at +4 of the container and return its int result. */
    class VTable {
    public:
        virtual int f0();
    };
    VTable *child = *(VTable **)((char *)container + 4);
    return child->f0();
}
#pragma cplusplus off

#pragma scheduling on
/* Virtual getter: return the byte-sized field at offset 0x12 of the object. */
unsigned char getObjectByte12(void *object) {
    return *((unsigned char *)object + 0x12);
}

/* Stamps the current frame counter (gFrameCount) into the object's +0xC timestamp field. */
void setObjectFrameStamp(void *object) {
    *(int *)((char *)object + 0xC) = gFrameCount;
}

extern void *__AXGetStudio_80178C90(void);
extern s32 deitySlotGetResourceType(s32);
extern f32 getDefaultOffsetX(void *);
#pragma push
#pragma processor 750
/* Fill the global 20-byte AX parameter block (__AXGetStudio_80178C90) from a source car record: 0, the resource type of the source's deity slot (+0x3C), the truck's +0x25CC float, and two 0.0 defaults. */ void writeAxParamsFromSource(void *source) {
    /* Populate AX studio/state fields from source object data. */
    s32 resourceType;
    f32 paramValue;
    *(s32 *)__AXGetStudio_80178C90() = 0;
    resourceType = deitySlotGetResourceType(*(s32 *)((u8 *)source + 0x3C));
    *(s32 *)((u8 *)__AXGetStudio_80178C90() + 4) = resourceType;
    paramValue = *(f32 *)((u8 *)*(void **)((u8 *)source + 0x34) + 0x25CC);
    *(f32 *)((u8 *)__AXGetStudio_80178C90() + 8) = paramValue;
    paramValue = getDefaultOffsetX(*(void **)((u8 *)source + 0x34));
    *(f32 *)((u8 *)__AXGetStudio_80178C90() + 0xC) = paramValue;
    paramValue = ((f32 (*)(void *))getDefaultOffsetZ)(*(void **)((u8 *)source + 0x34));
    *(f32 *)((u8 *)__AXGetStudio_80178C90() + 0x10) = paramValue;
}
#pragma pop
/* Return the fixed size (0x20 bytes) of this object type. */
int getObjectTypeSize(void) { return 0x20; }

void translatePositionBy(float * __restrict dst, float * __restrict src) {
    /* Add the delta vector src[0..2] in place to the position vec3 at offset 0x10 of dst (its x/y/z at dst[4..6]). */
    float x = dst[4] + src[0];
    float y = dst[5] + src[1];
    float z = dst[6] + src[2];
    dst[4] = x;
    dst[5] = y;
    dst[6] = z;
}

/* Virtual-method-style helper: zero the float field at offset 0x40 of the object. */
void zeroFloatField40(void *object) {
    *(float *)((char *)object + 0x40) = gConstFloatZero;
}

/* Intentionally empty no-op method (a placeholder/default handler with no side effects). */
/* Empty no-op placeholder method; no callers found in source. */ void noopDefaultHandler(void) {
}

/* Returns the byte-sized flag at offset 0x11 of the object. */
/* Return the replay driver's byte flag at +0x11, captured at construction (createReplayDriver) from the live input driver's get5c() virtual; the +0x13 sibling holds get60(). */ unsigned char getReplayFlag11(void *object) {
    return *((unsigned char *)object + 0x11);
}

/* Returns the replay driver's byte flag at +0x13, captured at construction (createReplayDriver) from the live input driver's get60() virtual. */
unsigned char getReplayFlag13(void *object) {
    return *((unsigned char *)object + 0x13);
}

