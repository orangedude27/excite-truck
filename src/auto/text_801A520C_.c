void fn_8018956C(void);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct D_801A520C {
    void **vtable;
    void *pad0; void *pad1; void *pad2; void *pad3; void *pad4; void *pad5; void *pad7; void *pad8; void *pad9;
    int (*d5)(struct D_801A520C *);
} D_801A520C;

void fn_8018B0D8(void *, int, int, int *, int *, float);
int fn_8018BA54();
void fn_80189CB4(void);
void noopCarPreUpdateHook(void);
void syncCarStateEntry(void);
void resetCarToSavedPose(void);
extern float sZeroValue, sClosingSpeedMax, sImpulseSpeedScale, sContactFrameLag, sNegOneFloat, sClosingSpeedMin;
extern int gFrameCount;
extern char sSpringWallOutOfWallsMsg[];
extern int gControllerConfig[];
extern void claimWallContact(void *, unsigned int, void *, void *);
extern void Abend_Log(const char *, ...);
int probeGroundSurface(void *, int *, int *);
void *getArenaMaster(void);
void truckEmptyTeardownHook(void *);
void destroyCarObject(void *, int);
void fn_80128668(void *); /* operator delete: MemFreeRing(ptr, 3) on a new'd object */
void constructCarBase(void);
void initVehicleFromSetup(void);
void stampCarPhysicsTime(void);
int truckEmptyResetHook(void *, int);
extern char gLocalCarVTable[];
extern float PSVECDotProduct(float *, float *);
#pragma scheduling invalid_target
/* Constructor for the object whose vtable is gLocalCarVTable: run the base constructor,
 * bind the subobject at +0x270C, then install the derived vtable and return self. */
void *constructLocalCar(void *car, void *driverObject) {
    constructCarBase();
    *(void **)((char *)car + 0x270C) = driverObject;
    *(void **)car = gLocalCarVTable;
    return (void *)((char *)car + 0);
}

#pragma cplusplus on
struct Dummy_801A5258_v2 {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2(void *, void *) {}
    virtual void d3() {}
    virtual void d4() {}
    virtual void d5() {}
    virtual void d6() {}
    virtual void d7() {}
    virtual void d8() {}
    virtual void d9() {}
};
struct Dummy_801A5660 {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual void d5() {}
    virtual void d6() {}
    virtual void d7() {}
    virtual void d8() {}
    virtual void d9() {}
    virtual void d10() {}
    virtual void d11() {}
};
struct Dummy_801A5258 {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2(void *, void *, void *) {}
    virtual void d3() {}
    virtual void d4() {}
    virtual void d5() {}
    virtual void d6() {}
    virtual void d7() {}
    virtual void d8() {}
    virtual void d9() {}
    virtual void d10(void *) {}
};
#pragma cplusplus on
extern "C" void resetTruckFromSetup(void *self, void *initData) {
    /* Reset this object's runtime state, bind/init its subobject, and clear transient timers. */
    class SubobjectVTable {
    public:
        virtual void f0();
        virtual void attach(void *owner, void *data);
        virtual void f1();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void notify();
    };
    SubobjectVTable *subobj;
    float zeroState;

    initVehicleFromSetup();
    truckEmptyResetHook(self, *(int *)((char *)self + 0x1EC));

    subobj = (SubobjectVTable *)*(void **)((char *)self + 0x270C);
    *(int *)((char *)self + 0x2708) = 0;
    *(unsigned char *)((char *)self + 0x2704) = 0;
    *(int *)((char *)self + 0x2700) = 0;
    subobj->attach(self, initData);

    subobj = (SubobjectVTable *)*(void **)((char *)self + 0x270C);
    subobj->notify();

    zeroState = sZeroValue;
    *(int *)((char *)self + 0x2714) = 1;
    *(int *)((char *)self + 0x2720) = 0;
    *(float *)((char *)self + 0x271C) = zeroState;
    *(float *)((char *)self + 0x2718) = zeroState;
    *(unsigned char *)((char *)self + 0x2710) = 0;
}
/* Replace the subobject at +0x270C: detach the old one, attach the new one
 * to this truck, and notify it. */
extern "C" void setTruckSubobject(void *truck, void **newSubobject) {
    class TruckSubobject {
    public:
        virtual void f0();
        virtual void f1();
        virtual void setOwner(void *truck);  /* vtable slot 0x10 */
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void notify();               /* vtable slot 0x24 */
        virtual void detach();               /* vtable slot 0x28 */
    };
    TruckSubobject *oldSubobject = *(TruckSubobject **)((char *)truck + 0x270C);
    if (oldSubobject != 0) {
        oldSubobject->detach();
    }
    *(void **)((char *)truck + 0x270C) = (void *)newSubobject;
    if (newSubobject != 0) {
        ((TruckSubobject *)newSubobject)->setOwner(truck);
        ((TruckSubobject *)*(void **)((char *)truck + 0x270C))->notify();
    }
}
#pragma push
#pragma scheduling invalid_target
/* Destructor for the truck object: reset its vtable, destroy the subobject at +0x270C, chain to the car-object destructor, and optionally delete this object. */ extern "C" void *destroyTruckObject(void *truck, int shouldDelete) {
    /* Destructor for the object owning the subobject at +0x270C: reset its vtable,
       detach and destroy the subobject, clear the pointer, chain to the base
       destructor, and optionally delete this object. */
    class Obj {
    public:
        virtual void f0(int);
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
    };
    void *sub;
    if (truck != 0) {
        *(void **)truck = &gLocalCarVTable;
        truckEmptyTeardownHook(truck);
        sub = *(void **)((char *)truck + 0x270C);
        ((Obj *)sub)->f8();
        sub = *(void **)((char *)truck + 0x270C);
        if (sub != 0)
            ((Obj *)sub)->f0(1);
        *(void **)((char *)truck + 0x270C) = 0;
        destroyCarObject(truck, 0);
        if (shouldDelete > 0)
            fn_80128668(truck);
    }
    return truck;
}
#pragma scheduling on
#pragma pop
extern "C" void checkTruckGroundContact(void *truck) {
    /* Ground-contact probe for the truck: every 32nd frame (staggered by the car's
     * element index at +0x1EC, and always while the miss counter is nonzero) it
     * resolves the ground under the truck's world position at +0x60 -- the resolved
     * surface is written back there and the ground-tile index lands at +0x6C.
     * Consecutive failed probes count at +0x2700; above 10 in a row the arena-event
     * master is told this truck's element index through vtable slot 0xAC and the
     * counter resets. */
    class ArenaMasterVTable {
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
        virtual void reportTruckWithoutGround(int); /* vtable slot 0xAC */
    };
    int missCount;
    int position[3];
    int posX;
    int posY;
    void *master;
    missCount = *(int *)((char *)truck + 0x2700);
    if (missCount == 0 &&
        ((gFrameCount + *(int *)((char *)truck + 0x1EC)) & 0x1F) != 0)
        return;
    posX = *(int *)((char *)truck + 0x60);
    posY = *(int *)((char *)truck + 0x64);
    position[0] = posX;
    position[1] = posY;
    position[2] = *(int *)((char *)truck + 0x68);
    if (((int (*)(void *, int *, int))probeGroundSurface)((char *)truck + 0x6C, position, posX) == 0) {
        *(int *)((char *)truck + 0x2700) = *(int *)((char *)truck + 0x2700) + 1;
    } else {
        *(int *)((char *)truck + 0x2700) = 0;
    }
    if (*(int *)((char *)truck + 0x2700) > 10) {
        master = getArenaMaster();
        ((ArenaMasterVTable *)master)->reportTruckWithoutGround(*(int *)((char *)truck + 0x1EC));
        *(int *)((char *)truck + 0x2700) = 0;
    }
}
extern "C" void applyWaveAnimationOffsetsAlias(void);
extern "C" void checkTruckGroundContact(void *);
extern "C" void applyWallContactImpulse(void *, void *, float *);
extern "C" void updateTruckHop(void *, void *, float);
extern unsigned char lbl_8055A518;
#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void truckUpdate(void *carPtr) {
    /* Per-frame truck update: applyWaveAnimationOffsetsAlias is a tail-call wrapper for
     * applyWaveAnimationOffsets and checkTruckGroundContact is the stuck check, then the
     * subobject at +0x270C is notified (vtable slot 0x2C).  When the truck's
     * +0x2710 flag and the global lbl_8055A518 are both set, the +0x270 record
     * object is asked for its info (vtable slot 0x1C) and the hop state machine
     * at +0x2714 (updateTruckHop) runs against a reference speed taken from the
     * returned record's +0x20 float.  Finally each of the truck's eight
     * WallContact slots (+0x2724, 0x24 apart, see claimWallContact) gets an
     * impulse frame with a zero point velocity (sZeroValue is 0.0f). */
    struct SubobjectVTable {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
        virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    };
    struct RecordSource {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
        virtual void *getInfo();
    };
    void *slot;
    void *info;
    float zeroVelocity[3];
    unsigned int i;
    char *car = (char *)carPtr;
    applyWaveAnimationOffsetsAlias();
    checkTruckGroundContact(carPtr);
    ((SubobjectVTable *)*(void **)(car + 0x270C))->f9();
    if (*(unsigned char *)(car + 0x2710) != 0 && lbl_8055A518 != 0) {
        info = ((RecordSource *)*(void **)(car + 0x270))->getInfo();
        updateTruckHop(car + 0x2714, carPtr, *(float *)((char *)*(void **)((char *)info + 4) + 0x20));
    }
    zeroVelocity[0] = sZeroValue;
    zeroVelocity[1] = sZeroValue;
    zeroVelocity[2] = sZeroValue;
    i = 0;
    slot = car + 0x2724;
    do {
        applyWallContactImpulse(slot, carPtr, zeroVelocity);
        i++;
        slot = (char *)slot + 0x24;
    } while (i < 8);
}
#pragma push
#pragma scheduling on
/* Reset one car's dynamic state: resetCarToSavedPose, clear field +0x20 of each of the car's
   eight WallContact slots (+0x2744..+0x2840, 0x24 apart), re-arm the hop (+0x2714 request = 1,
   +0x2718/+0x271C floats and +0x2720 int cleared), tell the +0x270C subobject (slot 8 with 0,
   then slot 7), and clear the +0x2700 record flag and +0x2704 byte. */
extern "C" void resetCarContactsAndHop(void *arg0) {
    class Obj {
    public:
        virtual void f4(); virtual void f5(); virtual void f6();
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f7();
        virtual void f8(int);
    };
    register Obj *obj;
    int *temp;
    resetCarToSavedPose();
    temp = (int *)((char *)arg0 + 0x2744);
    *temp = 0;
    *(int *)((char *)arg0 + 0x2768) = 0;
    *(int *)((char *)arg0 + 0x278C) = 0;
    *(int *)((char *)arg0 + 0x27B0) = 0;
    *(int *)((char *)arg0 + 0x27D4) = 0;
    *(int *)((char *)arg0 + 0x27F8) = 0;
    *(int *)((char *)arg0 + 0x281C) = 0;
    *(int *)((char *)arg0 + 0x2840) = 0;
    obj = (Obj *)*(void **)((char *)arg0 + 0x270C);
    *(float *)((char *)arg0 + 0x271C) = sZeroValue;
    *(int *)((char *)arg0 + 0x2714) = 1;
    *(int *)((char *)arg0 + 0x2720) = 0;
    *(float *)((char *)arg0 + 0x2718) = sZeroValue;
    obj->f8(0);
    obj = (Obj *)*(void **)((char *)arg0 + 0x270C);
    obj->f7();
    *(int *)((char *)arg0 + 0x2700) = 0;
    *(unsigned char *)((char *)arg0 + 0x2704) = 0;
}
#pragma pop
extern "C" void syncCarStateAndUpdateDriver(void *car) {
    /* Sync the shared car/replay state (syncCarStateEntry), then forward
       virtual slot 11 to the driver subobject bound at +0x270C by
       constructLocalCar. */
    syncCarStateEntry();
    ((Dummy_801A5660 *)*(void **)((char *)car + 0x270C))->d11();
}

extern float sOneValue, sOneFrameTime, sHalfValue;
extern int s_floatEpsilon[]; /* MSL __float_epsilon: FLT_EPSILON */
extern double __fabs(double);
#pragma push
#pragma processor 750
#pragma cplusplus on
extern "C" void applyForceAtPoint(void *, float *, float *);
extern "C" float contactPlaneDistance(void *, float *, float *);
#pragma opt_dead_assignments off
extern "C" void applyWallContactImpulse(void *contactPtr, void *carPtr, float *pointVelocity) {
    /* Apply one frame of a spring-wall contact impulse.  contactPtr is one of the
       car's eight WallContact slots (filled by claimWallContact), carPtr is the car and
       pointVelocity its velocity at the contact point; the slot's wall normal
       drives a separation/restitution impulse added to pointVelocity and sent as
       a force at a point to applyForceAtPoint.  The contact timer is advanced and the
       slot freed once the eased-in speed passes its target. */
    typedef struct { float v[3]; } Vec3;
#define kZero            0.0f
#define kOne             1.0f
#define kFrameTime       sOneFrameTime      /* one frame, shared constant */
#define kSecondsPerFrame 0.016683366f      /* the same constant as a literal */
#define kHalf            0.5f
#define kRestitution     6.6666665f
#define kMaxVertForce    0.44444445f
#define kVertScale       0.1f
#define kMaxForce        17.777779f
#define kForceScale      0.8f
#define kReleaseDelay    0.2f
#define kHalfPi          1.5707964f
#define kEpsilon         (*(float *)s_floatEpsilon)
    float relativeVel[3], futurePoint[3], force[3], impulse[3], forcePoint[3];
    Vec3 direction;
    float normalSpeed, blend, movement, temp, push, limit, bounce, impulseScale, mass;
    double absPush;
    float signedDistance;
    int isEngaged, beyondPlane;
    char *slot = (char *)contactPtr;
    char *car = (char *)carPtr;
    if (*(void **)(slot + 0x20) != 0) {
        relativeVel[0] = pointVelocity[0] + *(float *)(car + 0x118);
        relativeVel[1] = pointVelocity[1] + *(float *)(car + 0x11c);
        relativeVel[2] = pointVelocity[2] + *(float *)(car + 0x120);
        normalSpeed = PSVECDotProduct(relativeVel, (float *)contactPtr);
        blend = *(float *)(slot + 0x18) / *(float *)(slot + 0x1c);
        blend = kOne < blend ? kOne : blend;
        blend = blend > kZero ? blend : kZero;
        movement = *(float *)(slot + 0xc) + blend * (*(float *)(slot + 0x10) - *(float *)(slot + 0xc));
        futurePoint[0] = *(float *)(car + 0x60) + relativeVel[0] * kFrameTime;
        futurePoint[1] = *(float *)(car + 0x64) + relativeVel[1] * kFrameTime;
        futurePoint[2] = *(float *)(car + 0x68) + relativeVel[2] * kFrameTime;
        temp = contactPlaneDistance(contactPtr, futurePoint, (float *)((char *)*(void **)((char *)*(void **)(slot + 0x20) + 0xc) + 0x24));
        signedDistance = *(float *)(slot + 0x14);
        beyondPlane = 0;
        if (kZero < signedDistance) {
            beyondPlane = 1;
        }
        isEngaged = *(float *)(slot + 0x18) < *(float *)(slot + 0x1c);
        if (isEngaged) {
            push = movement - normalSpeed;
            push = kZero > push ? kZero : push;
            bounce = kZero;
            if (normalSpeed < kZero) {
                blend = (temp - kHalf) / -kHalf;
                blend = kOne < blend ? kOne : blend;
                blend = blend > kZero ? blend : kZero;
                push = kZero;
                bounce = push + blend * ((kRestitution + -normalSpeed) - push);
            }
            impulseScale = bounce + push;
            impulse[0] = *(float *)(slot + 0) * impulseScale;
            impulse[1] = *(float *)(slot + 4) * impulseScale;
            impulse[2] = *(float *)(slot + 8) * impulseScale;
            pointVelocity[0] += impulse[0]; pointVelocity[1] += impulse[1]; pointVelocity[2] += impulse[2];
            blend = *(float *)(car + 0xd4) / kSecondsPerFrame;
            force[0] = impulse[0] * blend; force[1] = impulse[1] * blend; force[2] = impulse[2] * blend;
            limit = kMaxVertForce;
            if (relativeVel[1] > limit && *(int *)(car + 0x2620) == 0) {
                temp = kVertScale * relativeVel[1];
                mass = *(float *)(car + 0xd4);
                limit = limit < temp ? limit : temp;
                force[1] = -limit * (mass / kFrameTime);
            }
            push += bounce;
            absPush = __fabs(push);
            temp = (float)absPush;
            direction = *(Vec3 *)(car + 0x54);
            direction.v[1] = kZero;
            if (!(temp <= kEpsilon) && PSVECDotProduct(direction.v, (float *)contactPtr) < kZero && (float)__fabs(*(float *)(car + 0x128)) < kHalfPi) {
                blend = kMaxForce / push;
                blend = kOne < blend ? kOne : blend;
                blend = kForceScale * blend;
                forcePoint[0] = *(float *)(car + 0x60) + direction.v[0] * blend;
                forcePoint[1] = *(float *)(car + 0x64) + direction.v[1] * blend;
                forcePoint[2] = *(float *)(car + 0x68) + direction.v[2] * blend;
            } else {
                forcePoint[0] = *(float *)(car + 0x60);
                forcePoint[1] = *(float *)(car + 0x64);
                forcePoint[2] = *(float *)(car + 0x68);
            }
            applyForceAtPoint(carPtr, force, forcePoint);
            *(float *)(car + 0x26b4) = kZero;
            *(float *)(car + 0x26b8) = kZero;
            *(float *)(car + 0x26bc) = kZero;
        }
        movement = *(float *)(slot + 0x18) + kFrameTime;
        *(float *)(slot + 0x18) = movement;
        if (movement > kReleaseDelay + *(float *)(slot + 0x1c) && !isEngaged)
            *(void **)(slot + 0x20) = 0;
    }
#undef kZero
#undef kOne
#undef kFrameTime
#undef kSecondsPerFrame
#undef kHalf
#undef kRestitution
#undef kMaxVertForce
#undef kVertScale
#undef kMaxForce
#undef kForceScale
#undef kReleaseDelay
#undef kHalfPi
#undef kEpsilon
}
#pragma opt_dead_assignments reset
#pragma pop

/* Signed distance of a world point from a contact plane: dot(normal, point - origin).
   `contactNormal` points at the first three floats of a contact record, its
   world-space normal (see claimWallContact, which fills it at +0x00 and stores
   this result in WallContact.planeDistance at +0x14). */
extern "C" float contactPlaneDistance(void * __restrict contactNormal, float * __restrict point, float * __restrict origin) {
    float offset[3];
    offset[0] = point[0] - origin[0];
    offset[1] = point[1] - origin[1];
    offset[2] = point[2] - origin[2];
    return PSVECDotProduct((float *)contactNormal, offset);
}

/* One of the eight spring-wall contacts a car carries from +0x2724, 0x24 apart.
 * checkTruckWallContact() picks the slot a wall may use, claimWallContact() fills it in and
 * applyWallContactImpulse() turns it into an impulse every frame until it is released. */
typedef struct WallContact {
    float normal[3];           /* 0x00 wall normal; the impulse pushes along it */
    float startSpeed;          /* 0x0C speed closing on the normal when claimed */
    float targetSpeed;         /* 0x10 speed the impulse eases up to */
    float planeDistance;       /* 0x14 last frame's contact point, from the plane */
    float elapsed;             /* 0x18 time the contact has been held */
    float duration;            /* 0x1C how long it is eased in (0.2) */
    volatile unsigned int wall;/* 0x20 wall holding the slot; 0 when it is free */
} WallContact;

/* A wall the car can hit; only the plane record behind +0x0C is read here. */
typedef struct WallRecord {
    char pad0[0xC];
    struct WallPlane *plane;   /* 0x0C the wall's plane */
} WallRecord;

typedef struct WallPlane {
    float normal[3];           /* 0x00 outward normal */
    char pad0C[0x18];
    float origin[3];           /* 0x24 one point on the wall */
} WallPlane;

/* The part of the car (or any 'PCAR'/'ACAR' vehicle) a contact looks at. */
typedef struct VehicleState {
    char pad0[0x60];
    float position[3];         /* 0x60 world position */
    char pad6C[0x118 - 0x6C];
    float velocity[3];         /* 0x118 world velocity */
} VehicleState;

#pragma push
#pragma dont_inline on
/* Claim a spring-wall contact slot for the wall in `wallKey`, or restart the one
 * that wall already holds.  checkTruckWallContact() picks the slot out of the car's eight
 * at +0x2724 and hands it over with the wall a collision was reported for, the
 * car itself and `heldContact`, a contact the car already has (0 when it has none).
 *
 * A free slot takes the wall's normal -- flipped when it points away from the
 * normal of `heldContact`, so two contacts on one car cannot push against each
 * other -- records how far the car's contact point stood outside the wall plane
 * one frame ago, and turns the speed the car is closing on the normal into the
 * impulse speed the contact eases up to over WallContact.duration.  A slot the
 * same wall already owns only has its contact timer restarted; a slot held by
 * another wall is left alone. */
extern "C" void claimWallContact(void *contactPtr, unsigned int wallKey, void *carPtr, void *heldPtr) {
#define slot        ((WallContact *)contactPtr)
#define wallRec     ((WallRecord *)wallKey)
#define heldContact ((WallContact *)heldPtr)
#define signedPlaneDistance contactPlaneDistance
#define kZero       sZeroValue /* 0.0f */
#define kSpeedMax   sClosingSpeedMax /* 17.7778: most of a closing speed that counts */
#define kSpeedMin   sClosingSpeedMin /* 0.888889: least of it that counts */
#define kSpeedScale sImpulseSpeedScale /* 0.2: impulse speed per unit of closing speed, and the ease-in time */
#define kFrameLag   sContactFrameLag /* -0.0166834: one frame back, to where the car was */
#define kFlip       sNegOneFloat /* -1.0f */
    float lagPoint[3];
    float *planeNormal;
    float speedScale;
    float closingSpeed;
    float frameLag;
    float speed;
    float dot;
    VehicleState *car = (VehicleState *)carPtr;

    if (slot->wall == 0) {
        planeNormal = wallRec->plane->normal;
        frameLag = kFrameLag;
        slot->normal[0] = planeNormal[0];
        slot->normal[1] = planeNormal[1];
        slot->normal[2] = planeNormal[2];

        lagPoint[0] = car->position[0] + car->velocity[0] * frameLag;
        lagPoint[1] = car->position[1] + car->velocity[1] * frameLag;
        lagPoint[2] = car->position[2] + car->velocity[2] * frameLag;

        if (heldContact) {
            dot = PSVECDotProduct(heldContact->normal, (float *)contactPtr);
            if (dot < kZero) {
                float normalX = slot->normal[0];
                float flip = kFlip;
                slot->normal[0] = normalX * flip;
                slot->normal[1] *= flip;
                slot->normal[2] *= flip;
            }
        }

        slot->planeDistance = signedPlaneDistance(contactPtr, lagPoint, wallRec->plane->origin);

        dot = PSVECDotProduct(car->velocity, (float *)contactPtr);
        speed = kSpeedMax;
        closingSpeed = -(float)(double)dot;
        slot->startSpeed = dot;
        speed = (speed < closingSpeed) ? speed : closingSpeed;
        speed = (speed > kSpeedMin) ? speed : kSpeedMin;

        speedScale = kSpeedScale;
        frameLag = kZero;
        speed = speedScale * speed;
        slot->duration = speedScale;
        slot->elapsed = frameLag;
        slot->targetSpeed = speed;
        slot->wall = wallKey;
    } else if (slot->wall == wallKey) {
        slot->elapsed = kZero;
    }
#undef slot
#undef wallRec
#undef heldContact
#undef signedPlaneDistance
#undef kZero
#undef kSpeedMax
#undef kSpeedMin
#undef kSpeedScale
#undef kFrameLag
#undef kFlip
}
/* The truck object as checkTruckWallContact sees it: the subobject it forwards
 * actions to at +0x270C, and the eight spring-wall contacts from +0x2724. */
struct LocalCar {
    char pad0[0x270C];
    void *subobj;               /* 0x270C truck subobject (vtable slot 12) */
    char pad1[0x2724 - 0x2710];
    WallContact contacts[8];    /* 0x2724 spring-wall contact slots */
};
/* The truck subobject's vtable; slot 12 takes (float *, float *, int, int). */
class SubobjectVTable {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(float *, float *, int, int);
};
#pragma opt_dead_assignments off
/** Scan the truck's eight spring-wall contact slots for the reported wall: a free
 * slot, or one the wall already holds, becomes the candidate, while any slot held
 * by another wall is passed along as the held contact so claimWallContact can flip
 * the new normal away from it. With no slot available, log "springwall: Out of
 * walls!". Afterwards tell the truck subobject (vtable slot 12) about the zero
 * vector action 0x3EA. */
extern "C" void checkTruckWallContact(void *truck, unsigned int wallKey) {
    struct LocalCar {
        char pad0[0x270C];
        void *subobj;
        char pad1[0x2724 - 0x2710];
        WallContact contacts[8];
    };
    LocalCar *car = (LocalCar *)truck;
    float zeroVec[3];
    WallContact *candidate = 0;
    WallContact *other = 0;
    unsigned int wall;
    int i;

    for (i = 0; i < 8; i++) {
        wall = car->contacts[i].wall;
        if (wall != 0 && wall != wallKey) {
            other = &car->contacts[i];
        }
        if (candidate == 0 || candidate->wall != wallKey) {
            if (wall == wallKey || wall == 0) {
                candidate = &car->contacts[i];
            }
        }
    }

    if (candidate != 0) {
        claimWallContact(candidate, wallKey, truck, other);
    } else {
        Abend_Log(sSpringWallOutOfWallsMsg, gFrameCount);
    }

    zeroVec[0] = sZeroValue;
    zeroVec[1] = sZeroValue;
    zeroVec[2] = sZeroValue;
    {
        class Obj {
        public:
            virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
            virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
            virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
            virtual void f12(float *, float *, int, int);
        };
        Obj *obj = (Obj *)car->subobj;
        obj->f12(zeroVec, zeroVec, 0x3EA, 0);
    }
}
#pragma opt_dead_assignments reset
/* Forward an action to the subobject at +0x270C (vtable slot 12); on mode 0x6D reset the local timer/state fields. */
extern "C" void forwardSubobjectAction12(void *self, int param1, int param2, int mode, int param4) {
    class Obj {
    public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
        virtual void f12(int, int, int, int);
    };
    float zero;
    Obj *subobj;
    stampCarPhysicsTime();
    subobj = (Obj *)*(void **)((char *)self + 0x270C);
    subobj->f12(param1, param2, mode, param4);
    if (mode == 0x6D) {
        zero = sZeroValue;
        *(int *)((char *)self + 0x2714) = 1;
        *(int *)((char *)self + 0x2720) = 0;
        *(float *)((char *)self + 0x271C) = zero;
        *(float *)((char *)self + 0x2718) = zero;
    }
}

#pragma cplusplus on
extern "C" void forwardSubobjectAction13(void *vehicle, int param1, int param2, int mode, int param4) {
    /* Forward action to the subobject at +0x270C (vslot 13); on mode 0x6D reset timer/state. */
    class Subobject {
    public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
        virtual void f12();
        virtual void f13(int, int, int, int);
    };
    float zero;
    Subobject *subobj;
    fn_8018956C();
    subobj = (Subobject *)*(void **)((char *)vehicle + 0x270C);
    subobj->f13(param1, param2, mode, param4);
    if (mode == 0x6D) {
        zero = sZeroValue;
        *(int *)((char *)vehicle + 0x2714) = 1;
        *(int *)((char *)vehicle + 0x2720) = 0;
        *(float *)((char *)vehicle + 0x271C) = zero;
        *(float *)((char *)vehicle + 0x2718) = zero;
    }
}
struct Dummy_801A5E98 {
    virtual void h0() {}
    virtual void h1() {}
    virtual void h2() {}
    virtual void h3() {}
    virtual void h4() {}
    virtual void h5() {}
    virtual void h6() {}
    virtual void h7() {}
    virtual void h8() {}
    virtual void h9() {}
    virtual void h10() {}
    virtual void h11() {}
    virtual void h12() {}
    virtual void h13() {}
    virtual void h14() {}
};
#pragma cplusplus on
extern "C" void preUpdateAndUpdateDriver(void *car) {
    /* Run the shared pre-update hook (noopCarPreUpdateHook, an empty stub), then
       forward virtual slot 14 to the driver subobject bound at +0x270C
       by constructLocalCar. */
    noopCarPreUpdateHook();
    ((Dummy_801A5E98 *)*(void **)((char *)car + 0x270C))->h14();
}
#pragma cplusplus off

#pragma cplusplus on
struct Dummy_801A5ED8 {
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
  struct Dummy_801A6088 {
      virtual void g0();
      virtual void g1();
      virtual void g2();
      virtual int g3();
      virtual void g4();
  };
  #pragma cplusplus off
  
#pragma cplusplus on
/* Reset the truck's transform/state, reactivate the child subobject at +0x270C, call its reset virtual, and clear eight slot state words. */ extern "C" void resetTruckAndSubobject(void *truck) {
    /* Resets the subobject at +0x270C: marks active, invokes vtable slot f15,
     * and clears the eight per-slot state words from +0x2744 onward. */
    fn_80189CB4();
    void *obj = *(void **)((char *)truck + 0x270C);
    *(unsigned char *)((char *)truck + 0x2704) = 1;
    ((Dummy_801A5ED8 *)obj)->f15();
    *(int *)((char *)truck + 0x2744) = 0;
    *(int *)((char *)truck + 0x2768) = 0;
    *(int *)((char *)truck + 0x278C) = 0;
    *(int *)((char *)truck + 0x27B0) = 0;
    *(int *)((char *)truck + 0x27D4) = 0;
    *(int *)((char *)truck + 0x27F8) = 0;
    *(int *)((char *)truck + 0x281C) = 0;
    *(int *)((char *)truck + 0x2840) = 0;
}
#pragma cplusplus off
  
#pragma cplusplus on
extern "C" int forwardSubobjectAction6(void *truck, int index) {
    /* Call the truck subobject's vtable slot 6 with a 0x44-biased index and return the 0x44-biased result pointer. */
    class VTable {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void *f6(int);
    };
    VTable *subobj = (VTable *)*(void **)((char *)truck + 0x270C);
    return (int)((char *)subobj->f6(index + 0x44) + 0x44);
}
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" void queryTruckOffset(void *truck, int inX, int inY, int *outX, int *outY, float scale) {
    /* Query the truck's base offset and the child subobject at +0x270C's offset,
     * returning their sums in outX/outY. */
    class OffsetSource {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void getOffset(int, int, int *, int *, float);
    };
    int baseX, baseY, childX, childY;
    OffsetSource *child;
    fn_8018B0D8(truck, inX, inY, &baseX, &baseY, scale);
    child = (OffsetSource *)*(void **)((char *)truck + 0x270C);
    child->getOffset(inX + baseX, inY + baseY, &childX, &childY, scale);
    *outX = baseX + childX;
    *outY = baseY + childY;
}
#pragma use_lmw_stmw on
extern "C" int queryTruckSize(void *truck, int baseOffset) {
    class Child {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual int querySize(int);
    };
    /* Size the truck and its subobject at +0x270C add on top of baseOffset:
     * fn_8018BA54 contributes the truck's own size, then the subobject's
     * virtual slot 0x20 is asked for its size given that running total. */
    int total = baseOffset + fn_8018BA54();
    Child *child = (Child *)*(void **)((char *)truck + 0x270C);
    total += child->querySize(total);
    return total - baseOffset;
}
#pragma cplusplus off
  void fn_80188E2C(void);
  int fn_8018BA54(void);
  void fn_8018956C(void);
#pragma cplusplus on
/* Sync truck state, then store the +0x270C child subobject's query result into the truck slot at base+indexOffset+0x2C0. */ extern "C" void storeChildQueryIntoTruckSlot(void *owner, int indexOffset) {
    /* Stores a queried value from the child object at +0x270C into the indexed slot at +0x2C0. */
    void *child;
    int slotBase;

    fn_80188E2C();
    child = *(void **)((char *)owner + 0x270C);
    slotBase = indexOffset + *(int *)((char *)owner + 8);
    *(int *)((char *)slotBase + 0x2C0) = ((Dummy_801A6088 *)child)->g3();
}
#pragma cplusplus off
#pragma scheduling invalid_target
#pragma push
#pragma cplusplus on
extern void applyForceAtPoint(void *, float *, float *);
#pragma scheduling invalid_target
/* Kick the truck straight up: adds a world-+Y force of hopState->force (+4) to the
 * rigid body's force/torque accumulators (applyForceAtPoint).  When the body's +0x124
 * pitch angle is past 15 degrees the force is applied at the body's centre pushed
 * ahead along its +0x54 velocity by max(0, 2*(-0.1 - velocity.y)), never backwards, so
 * a kick lands further ahead the faster the vehicle is falling and pitches it
 * instead of only lifting it. */
extern "C" void applyHopForce(void *hopState, void *body) {
    float point[3];
    float force[3];
    float upForce;
    float wanted;
    float ahead;
    char *b = (char *)body;

    if (*(float *)(b + 0x124) > 0.2617994f /* 15 degrees */) {
        wanted = 2.0f * (-0.1f - *(float *)(b + 0x58));
        ahead = 0.0f;
        if (ahead > wanted) {
            ahead = ahead;
        } else {
            ahead = wanted;
        }
        point[0] = *(float *)(b + 0x60) + *(float *)(b + 0x54) * ahead;
        point[1] = *(float *)(b + 0x64) + *(float *)(b + 0x58) * ahead;
        point[2] = *(float *)(b + 0x68) + *(float *)(b + 0x5C) * ahead;
    } else {
        point[0] = *(float *)(b + 0x60);
        point[1] = *(float *)(b + 0x64);
        point[2] = *(float *)(b + 0x68);
    }
    upForce = *(float *)((char *)hopState + 4);
    force[0] = 0.0f;
    force[1] = upForce;
    force[2] = 0.0f;
    applyForceAtPoint(body, force, point);
}
#pragma scheduling on
extern void applyHopForce(void *, void *);
extern float sCurrentGameTime, sZeroValue, sOneValue, sHalfValue, sHopMinSpeedRatio, sGravityConstant;
#pragma cplusplus on
/* One frame of the truck's hop (jump) charge, driven by the hop state (hop: +0 request flag,
   +4 launch impulse, +8 last launch time, +0xC charge frames) and called once per frame from
   truckUpdate.  While a hop is requested it only charges when the truck is grounded
   (+0x23CC/+0x2440 clear, +0x24B4/+0x2528 set), its speed is above sHopMinSpeedRatio (0.6) of
   referenceSpeed and its vertical speed (+0x11C) is small and positive; on the fifth frame it
   stamps the launch time, sets the upward impulse to 9.81 * charge * body->0xD4,
   clears the request and fires applyHopForce for the remaining frames.  With no request it fires
   the hop force directly and re-arms the request one second (sOneValue) after the last launch
   while the drive state (body+0x2620) is set. */
extern "C" void updateTruckHop(void *hop, void *body, float referenceSpeed)
{
  int keepCharging;
  int chargeFrames;
  float verticalSpeed;
  float chargeScale;
  float speedRatio;
  float bodySpeed;
  float hopImpulse;
  float zeroFloat;
  char *h = (char *)hop;    /* hop state: +0 request, +4 impulse, +8 last launch, +0xC charge frames */
  char *b = (char *)body;
  if (*((int *) h))
  {
    keepCharging = 1;
    /* ground gate: both "in air" flags (+0x23CC, +0x2440) clear and both "on wheels" flags (+0x24B4, +0x2528) set */
    if ((((!(*((unsigned char *) (b + 0x23CC)))) && (!(*((unsigned char *) (b + 0x2440))))) && (*((unsigned char *) (b + 0x24B4)))) && (*((unsigned char *) (b + 0x2528))))
    {
      bodySpeed = *((float *) (b + 0x25D4));
      speedRatio = bodySpeed / referenceSpeed;
      if (speedRatio > sHopMinSpeedRatio)
      {
        /* only charge while the truck is barely moving vertically (not already hopping or landing) */
        verticalSpeed = *((float *) (b + 0x11C));
        if ((verticalSpeed > sZeroValue) && (verticalSpeed < (sHalfValue * bodySpeed)))
        {
          chargeFrames = (*((int *) (h + 0xC))) + 1;
          *((int *) (h + 0xC)) = chargeFrames;
          if (chargeFrames > 4)
          {
            chargeScale = 1.0f;
            *((float *) (h + 8)) = sCurrentGameTime;     /* hop+8: time of this launch */
            /* charge ramp: clamp(1 - speedRatio, 0, 1) - a slow truck gets a full kick */
            chargeScale = (chargeScale < (chargeScale - speedRatio)) ? (chargeScale) : (chargeScale - speedRatio);
            chargeScale = (chargeScale > 0.0f) ? (chargeScale) : (0.0f);
            hopImpulse = *((float *) (b + 0xD4));        /* body+0xD4: mass-derived scale */
            hopImpulse = chargeScale * hopImpulse;
            *((int *) h) = 0;                            /* hop+0: request satisfied */
            *((float *) (h + 4)) = 9.81f * hopImpulse;  /* hop+4: upward launch impulse */
            while ((--(*((int *) (h + 0xC)))) != 0)     /* burn the remaining charge frames */
            {
              applyHopForce(hop, body);
            }

          }
          else
          {
            keepCharging = 0;
          }
        }
      }
    }
    if (keepCharging)
    {
      *((int *) (h + 0xC)) = 0;
    }
  }
  else
  {
    applyHopForce(hop, body);
    /* re-arm one second after the last launch, but only while the drive state (body+0x2620) runs */
    if (((*((int *) (b + 0x2620))) > 0) && ((sCurrentGameTime - (*((float *) (h + 8)))) > sOneValue))
    {
      zeroFloat = sZeroValue;
      *((int *) h) = 1;
      *((int *) (h + 0xC)) = 0;
      *((float *) (h + 8)) = zeroFloat;
      *((float *) (h + 4)) = zeroFloat;
    }
  }
}
