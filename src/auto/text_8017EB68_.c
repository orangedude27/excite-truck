// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#define FC48 (*(const float *)&gConstOne)
#define FC4C (*(const float *)&gConstZero)
#define FC7C (*(const float *)&lbl_80561C7C)
#define FC80 (*(const float *)&lbl_80561C80)
#define FC84 (*(const float *)&lbl_80561C84)
#define FC88 (*(const float *)&lbl_80561C88)
#define FC8C (*(const float *)&lbl_80561C8C)
#define FC90 (*(const float *)&lbl_80561C90)
#define FC94 (*(const float *)&lbl_80561C94)
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((char *)(expr) + (offset)))

extern float gConstOne;
extern float gConstZero;
extern float lbl_80561C7C;
extern float lbl_80561C80;
extern float lbl_80561C84;
extern float lbl_80561C88;
extern float lbl_80561C8C;
extern float lbl_80561C90;
extern float lbl_80561C94;
extern float lbl_8055A330;
extern float lbl_8055A334;
extern float lbl_8055A338;
extern float lbl_8055A33C;
extern float lbl_8055A340;
extern float lbl_8055A344;
extern int lbl_802F9530[];
extern int lbl_802F9540[];
extern char lbl_80331F80[];
extern char lbl_80331F90[];
extern char lbl_80331F9C[];
extern char lbl_80331FA8[];
extern char lbl_80331FB4[];
extern char lbl_80331FC0[];
extern char lbl_80331FCC[];
extern char lbl_80331FD8[];
extern char lbl_80331FE4[];
extern char lbl_80331FF0[];
extern char lbl_80331FFC[];
extern char lbl_80332008[];
extern char lbl_80332020[];
extern char lbl_80332030[];
extern char lbl_8033203C[];
extern char lbl_80332050[];
extern char lbl_80332064[];
extern char lbl_80332078[];
extern char lbl_8033208C[];
extern char lbl_8033209C[];
extern char lbl_803320B0[];
extern char lbl_803320BC[];
extern char lbl_803320C8[];
extern char lbl_803320D4[];
extern char lbl_803320E0[];
extern char lbl_803320EC[];
extern char lbl_803320F8[];
extern char lbl_80332104[];
extern char lbl_80332110[];
extern char lbl_8033211C[];
extern char lbl_8033212C[];
extern char lbl_80332138[];
extern char lbl_80332144[];
extern char lbl_80332150[];
extern char lbl_8033215C[];
extern char lbl_80332168[];
extern char lbl_80332178[];
extern char lbl_80332184[];
extern char lbl_80332194[];
extern char lbl_803321A0[];
extern char lbl_803321AC[];
extern char lbl_803321B8[];
extern char lbl_803321C4[];
extern char lbl_803321D0[];
extern char lbl_803321E4[];
extern char lbl_803321F0[];
extern char lbl_80332200[];
extern char lbl_80332210[];
extern char lbl_80332220[];
extern char lbl_80332238[];
extern char lbl_80332248[];
extern char lbl_80332258[];
extern char lbl_80332270[];
__declspec(section ".sdata") extern const char lbl_8055A350[];
__declspec(section ".sdata") extern const char lbl_8055A358[];
__declspec(section ".sdata") extern const char lbl_8055A360[];
__declspec(section ".sdata") extern const char lbl_8055A368[];
__declspec(section ".sdata") extern const char lbl_8055A370[];
__declspec(section ".sdata") extern const char lbl_8055A378[];
__declspec(section ".sdata") extern const char lbl_8055A380[];
__declspec(section ".sdata") extern const char lbl_8055A388[];
__declspec(section ".sdata") extern const char lbl_8055A390[];
__declspec(section ".sdata") extern const char lbl_8055A398[];
extern void LoadFloatOption(int, const char *, void *);
extern void LoadBoolOptionValue(int, const char *, void *);
extern void loadControlBinding(void *, const char *, int);
extern void saveControlBindingByName(int, int, int);
extern void findInputBindingByName(void *, const char *);
extern int sprintf(char *, const char *, ...);
/* One of a driver's 42 input bindings (object +0x6C).  resetDriverBindings fills one
 * from the player's options by control name ("steer_left", "throttle", ...);
 * the input layer (getInputValue and friends) reads it back: `type` says how the
 * value is produced, `value` selects a 0x64-byte control record and `axis` the
 * axis, key code or bit mask within it. */
struct Di718Slot {
    s32 type;   /* 0x00 1 key, 2 analog axis, 3 button byte, 4 button mask,
                 *      5 special axis, 6 special button (0 = unbound) */
    s32 value;  /* 0x04 control record holding the device's state */
    s32 axis;   /* 0x08 axis / key code / bit mask within that record */
    u8 inUse;   /* 0x0C rising-edge latch (inputPressedOnce); cleared when rebound */
    u8 pad0D[3];
};

/* The control values the bindings drive (object +0x0C), written every frame by
 * PhysDriverUpdate (updateDriverControls) and read by the physics driver. */
enum DriverControl {
    CTRL_STEER,      /* 0 steering, -1..1 */
    CTRL_STEER2,     /* 1 the second steering axis (steer2_*) */
    CTRL_BRAKE,      /* 2 */
    CTRL_BRAKE2,     /* 3 the second brake pedal */
    CTRL_CLUTCH,     /* 4 ramps up while the clutch is held */
    CTRL_THROTTLE,   /* 5 */
    CTRL_THROTTLE2,  /* 6 the second throttle */
    CTRL_E_BRAKE     /* 7 the hand brake axis */
};

/* The response levels resetDriverBindings registers with the level system (object
 * +0x02C) under those names, so the options can tune them per driver. */
enum DriverLevel {
    LEVEL_STEER_DEAD_SPOT,    /* "steer_dead_spot" */
    LEVEL_STEER_OVERSHOOT,    /* "steer_overshoot" */
    LEVEL_STEER_SPEED,        /* "steer_speed" */
    LEVEL_THROTTLE_DEAD_SPOT, /* "throttle_dead_spot" */
    LEVEL_THROTTLE_OVERSHOOT, /* "throttle_overshoot" */
    LEVEL_THROTTLE_SPEED,     /* "throttle_speed" */
    LEVEL_BRAKE_DEAD_SPOT,    /* "brake_dead_spot" */
    LEVEL_BRAKE_OVERSHOOT,    /* "brake_overshoot" */
    LEVEL_BRAKE_SPEED         /* "brake_speed" */
};

/* The slot[] bindings, in the order resetDriverBindings resolves them from the
 * options.  The gaps are the bindings this file's update does not read. */
enum DriverBinding {
    BIND_STEER_LEFT,        /* "steer_left" */
    BIND_STEER_RIGHT,       /* "steer_right" */
    BIND_THROTTLE,          /* "throttle" */
    BIND_BRAKING,           /* "braking" */
    BIND_E_BRAKE,           /* "e_brake" */
    BIND_DIG_THROTTLE,      /* "dig_throttle": the throttle button */
    BIND_DIG_BRAKING,       /* "dig_braking": the brake button */
    BIND_THROTTLE2,         /* "throttle2" */
    BIND_BRAKING2,          /* "braking2" */
    BIND_REVERSE,           /* "reverse" */
    BIND_ALT_REVERSE,       /* "alt_reverse" */
    BIND_HORN,              /* "horn" */
    BIND_HORN2,             /* "horn2" */
    BIND_UPSHIFT,           /* "upshift" */
    BIND_DOWNSHIFT,         /* "downshift" */
    BIND_CLUTCH,            /* "clutch" */
    BIND_HELP,              /* "help" */
    BIND_AIRLIFT,           /* "airlift" */
    BIND_STEER2_LEFT,       /* "steer2_left" */
    BIND_STEER2_RIGHT,      /* "steer2_right" */
    BIND_LOOK_LEFT,         /* "look_left" */
    BIND_LOOK_RIGHT,        /* "look_right" */
    BIND_LOOK_BACK,         /* "look_back" */
    BIND_FREE_G1 = 23,      /* "free_g1".."free_g6": the gear buttons */
    BIND_FREE_REVERSE = 29, /* "free_reverse" */
    BIND_MIRROR_CONTROL = 33, /* "mirror_control" */
    BIND_PITCH_UP = 34,     /* "pitch_up" */
    BIND_PITCH_DOWN = 35,   /* "pitch_down" */
    BIND_ROLL_LEFT = 36,    /* "roll_left" */
    BIND_ROLL_RIGHT = 37    /* "roll_right" */
};

/* The per-player "DriverInterface" object (the name it is heap-allocated
 * under, lbl_80331E68): one per driver index, created on demand by
 * getOrCreateDriverInterface and kept in driverInterfaces[].  Its vtable is lbl_80331E78
 * (setDriverInterfaceBaseVtable is the base constructor).  resetDriverBindings fills one from the
 * player's options - the bindings, the response levels and the option bytes
 * below - and PhysDriverUpdate (updateDriverControls) turns those bindings into the
 * control values each frame.  Only the fields this file's code touches are
 * named; struct DriverInterface further down is an alias for this tag. */
struct Di718 {
    void *vtable;
    s32 index;
    s32 axStackHead;              /* 0x008 __AXGetStackHead_80137CFC(index) */
    f32 pad0C[8];                 /* 0x00C control values, see DriverControl */
    f32 level2C[9];               /* 0x02C response levels, see DriverLevel */
    s32 pad50[2];                 /* 0x050 [0] gear (-1 = reverse), [1] gear count */
    u8 flag58;                    /* 0x058 horn */
    u8 flag59;                    /* 0x059 a shift button is held (one step per press) */
    u8 flag5A;                    /* 0x05A reverse */
    u8 flag5B;                    /* 0x05B help */
    u8 flag5C;                    /* 0x05C sound parameters are being driven */
    u8 flag5D;                    /* 0x05D throttle pressed (rising edge) */
    u8 flag5E;                    /* 0x05E */
    u8 pad5F;
    f32 pad60;                    /* 0x060 steering curve expansion, pass 1 */
    f32 pad64;                    /* 0x064 steering curve expansion, pass 2 */
    u8 flag68;                    /* 0x068 airlift */
    u8 pad69[3];
    struct Di718Slot slot[42];    /* 0x06C input bindings, see DriverBinding */
    f32 pad30C[9];                /* 0x30C [8] camera look, slew-limited */
    u8 pad330[8];                 /* 0x330 [0] pitch, [4] roll (both f32) */
    u8 flag338;                   /* 0x338 look back / mirror control */
    u8 pad339[3];
    f32 pad33C;                   /* 0x33C */
    u8 flag340;                   /* 0x340 option "game_pad": ramp every axis */
    u8 flag341;                   /* 0x341 option "free_shift": gear buttons */
    u8 flag342;                   /* 0x342 controller status flag & 8 */
    u8 flag343;                   /* 0x343 digital steering (status flag & 2) */
    u8 flag344;                   /* 0x344 controller status flag & 0x10 */
    u8 pad345[3];                 /* 0x345 options "digital_throttle" and
                                   *       "digital_braking" */
    s32 mode348;                  /* 0x348 0x10, or the index + 0xC */
    s32 soundId;                  /* 0x34C axStackHead + 8 */
    u8 flag350;                   /* 0x350 control flag: gates rumble drive (updateRumbleParameters);
                                 clearing it recenters steering (setControlFlagAndCenterSteering) */
    u8 pad351[3];
};
extern void getBallHorizontalMotion(void *);
extern s32 __AXGetStackHead_80137CFC(s32);
extern s32 copyPadStateRecord(void *, s32);
extern f32 floatMax(f32, f32);
extern f32 floatMin(f32, f32);
extern f32 lerpFloat(f32, f32, f32);
extern f32 clampFloat(f32, f32, f32);
extern s32 getSceneFrameCount(void);
extern void updateRumbleParameters(void *);
float absFloat(float);
extern void resetDriverBindings(void *);
extern void updatePointerState(s32);
extern f32 getInputValue(void *);
extern int isControlValuePressed(void *);
extern int inputPressedOnce(void *);
extern s32 controlExists(void *);
extern void Abend_Log(const char *, ...);
extern void Abend_Panic(const char *, ...);
extern s32 RjoyGetControllerType(s32);
extern const char gUnexpectedUseMsg[];
extern const char sControllerChangedMsg[];
extern f32 gSteerRampGain;
extern f32 gSteerRampBase;
extern f32 gPedalReleaseRate;
extern f32 gSteerSmoothing;
extern f32 gThrottleRampRate;
extern f32 gBrakeRampRate;
extern f32 gClutchRampRate;
extern f32 gClutchReleaseRate;
extern f32 gLookDeadSpot;
extern f32 gLookRate;
extern int isSupportedBindingType(void *);
extern int fn_80128668(void);
extern double fabs(double);
extern float gConstOne;
extern float gConstMinusOne;
extern float gConstZero;
extern float lbl_80561C98;
extern float lbl_80561C9C;
extern void centerControllerSteering(void);
typedef struct Unk8017Object Unk8017Object;
typedef struct Unk8017VTable {
    void (*unk_0x0[32])(void);
    void (*unk_0x80)(Unk8017Object *, int);
} Unk8017VTable;
struct Unk8017Object {
    Unk8017VTable *vtable;
};
extern Unk8017Object *driverInterfaces[4];
extern signed char driverUpdateSuspended;
extern signed char driverSmoothing;
extern signed char driverSystemActive;
extern void applyDriverOptions();
extern void rjoyDriverNotifyHook(int, int);

/* Ball-body vtable method: `child` points 0x1EC into the owning object, so recover
 * the BallBody base and forward to getBallHorizontalMotion (out params pass through in r4/r5),
 * which reports the placed ball's x/z position and velocity. */
/* BallBody vtable thunk: recover the BallBody base (child − 0x1EC) and forward to getBallHorizontalMotion. */ void getBallHorizontalMotionThunk(void *child) {
    getBallHorizontalMotion((char *)child - 0x1EC);
}

extern void getBallStatusText(void *);
/* Ball-body vtable method: `child` points 0x1EC into the owning object, so recover
 * the BallBody base and forward to getBallStatusText (out params pass through in r4/r5),
 * which reports a status string and flag derived from the ball's state. */
/* Ball-body vtable method: `child` points 0x1EC into the owning object, so recover the BallBody base and forward to getBallStatusText (out params pass through in r4/r5), which reports the ball's status label and prompt flag from its state. */ void getBallBodyStatusText(void *child) {
    getBallStatusText((char *)child - 0x1EC);
}

extern void updateTriggerState(void *);
/* Ball-body vtable thunk: `child` sits 0x1EC into the owning object, so recover the BallBody base
 * and forward to updateTriggerState (r4/r5 pass through), which advances the ball's state machine
 * and plays its trigger sound. */
void updateBallBodyTriggerThunk(void *child) {
    updateTriggerState((char *)child - 0x1EC);
}

/* Shapes a signed analog axis into a [-1,1] response: clamp (1+deadSpot+overshoot)*|input| - deadSpot to [0,1], then reapply the sign. */ float shapeAnalogAxis(float input, float deadSpot, float overshoot) {
    /* Shape a signed analog input into a signed [-1,1] response: clamp
     * (1 + deadSpot + overshoot)*|input| - deadSpot into [0,1]
     * (gConstOne = 1.0f, gConstZero = 0.0f), then reapply the sign. */
    float absInput = (float)__fabs(input);
    float response = gConstOne;
    float scaled = response + deadSpot;
    scaled = scaled + overshoot;
    scaled = scaled * absInput;
    scaled = scaled - deadSpot;
    response = response < scaled ? response : scaled;
    response = response > gConstZero ? response : gConstZero;
    if (input >= gConstZero) return response;
    return -response;
}

#pragma push
#pragma scheduling invalid_target
#pragma opt_propagation off
int initDriverSystem(void) {
    int zeroValue;
    int oneValue;

    /* Initialize global player/object state slots and run startup setup. */
    zeroValue = 0;
    oneValue = 1;
    driverUpdateSuspended = zeroValue;
    driverSystemActive = oneValue;
    driverSmoothing = zeroValue;
    driverInterfaces[0] = (Unk8017Object *)zeroValue;
    driverInterfaces[1] = (Unk8017Object *)zeroValue;
    driverInterfaces[2] = (Unk8017Object *)zeroValue;
    driverInterfaces[3] = (Unk8017Object *)zeroValue;
    applyDriverOptions();
    return 1;
}
#pragma scheduling on
void shutdownDriverInterfaces(void) {
    /* Release the four per-player driver interfaces (each object's virtual
     * destructor at vtable +0x80), clear the driver table and drop the
     * driver-system alive flag; the counterpart of initDriverSystem. */
    Unk8017Object **slotPtr = driverInterfaces;
    int driverIndex = 0;
    do {
        Unk8017Object *driver;
        rjoyDriverNotifyHook(0, driverIndex);
        driver = *slotPtr;
        if (driver != 0) {
#pragma push
#pragma cplusplus on
            {
                class DriverInterfaceView {
                public:
                    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
                    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
                    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
                    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
                    virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
                    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23();
                    virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27();
                    virtual void f28(); virtual void f29();
                    virtual void release(int);
                };
                if (driver != 0) ((DriverInterfaceView *)driver)->release(1);
            }
#pragma pop
            *slotPtr = 0;
        }
        driverIndex++;
        slotPtr++;
    } while (driverIndex < 4);
    driverSystemActive = 0;
}
/* CodeWarrior scalar deleting-destructor helper: free `object` via operator delete when `deleteFlag` is positive, then return the pointer. */ int freeObjectIfDeleting2(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
/* PhysDriverUpdate (the name its own debug print uses): read the four drivers'
 * input bindings and turn them into the control values the physics driver
 * consumes; called once per frame with the clamped frame time.  An analog
 * binding is shaped by the driver's dead-spot/overshoot levels, while a digital
 * one - and everything a game-pad player or a controller without an analog
 * wheel produces - is instead ramped toward +-1 at the level's speed.  The
 * buttons the game only needs an edge for (horn, reverse, help, airlift, gear
 * changes) are latched into the object's flag bytes. */
/* Turn the four drivers' input bindings into the physics control values each frame. */ void updateDriverControls(f32 dt) {
#define InputValue        getInputValue   /* a binding's value, 0..1 */
#define InputPressed      isControlValuePressed   /* ... above the press threshold */
#define InputPressedOnce  inputPressedOnce   /* ... on the frame it is pressed */
#define InputIsDigital    isSupportedBindingType   /* the binding is a key/button, not an axis */
#define InputIsBound      controlExists   /* the device really has that axis/button */
#define ShapeResponse     shapeAnalogAxis   /* rescale past the dead spot, keep the sign */
#define AbsFloat          absFloat
#define FloatMax          floatMax
#define FloatMin          floatMin
#define LerpTo            lerpFloat   /* a + t * (b - a) */
#define ClampTo           clampFloat   /* value, low, high */
#define LogPrint          Abend_Log
#define PanicPrint        Abend_Panic
#define PollInput         updatePointerState
#define ControllerType    RjoyGetControllerType   /* rjoy stub: always reports 3 */
#define ReadController    copyPadStateRecord   /* snapshot of one controller's status */
#define SceneFrames       getSceneFrameCount
#define UpdateDriverSound updateRumbleParameters
#define ResetDriverLevels resetDriverBindings
#define GetStackHead      __AXGetStackHead_80137CFC
#define sDrivers          driverInterfaces
#define sUpdateSuspended  driverUpdateSuspended
#define sSmoothing        driverSmoothing  /* option "smoothing" */
#define sUnexpectedUseMsg gUnexpectedUseMsg  /* "I don't expect PhysDriverUpdate (fg) to be used" */
#define sControllerMsg    sControllerChangedMsg  /* "driver: controller changed for player %d" */
#define K_ONE             gConstOne  /* 1.0f */
#define K_ZERO            gConstZero  /* 0.0f */
#define K_RAMP_GAIN       gSteerRampGain  /* 1.9f: extra steering ramp on top of the base */
#define K_RAMP_BASE       gSteerRampBase  /* 2.5f: steering ramp, times steer_speed */
#define K_MINUS_ONE       gConstMinusOne  /* -1.0f */
#define K_RELEASE_RATE    gPedalReleaseRate  /* 1.5f: pedal release, and raw digital steering */
#define K_STEER_SMOOTH    gSteerSmoothing  /* 0.4f: steering smoothing weight / look dead spot */
#define K_THROTTLE_RATE   gThrottleRampRate  /* 6.0f: throttle ramp, times throttle_speed */
#define K_BRAKE_RATE      gBrakeRampRate  /* 12.0f: brake ramp, times brake_speed */
#define K_CLUTCH_RATE     gClutchRampRate  /* 10.0f: clutch ramp per second */
#define K_CLUTCH_RELEASE  gClutchReleaseRate  /* 5.0f: clutch release per second */
#define K_LOOK_DEAD_SPOT  gLookDeadSpot  /* 0.07f: camera look dead spot */
#define K_LOOK_RATE       gLookRate  /* 4.0f: camera look per second */
    struct {
        u8 pad00[0x50];
        u32 flags;      /* +0x50 the controller's status bits */
        u8 pad54[0x1C];
    } ctrlInfo;
    u8 digitalBraking;  /* use the brake button rather than the brake axis */
    u8 digitalThrottle; /* ... the throttle button rather than the throttle axis */
    struct Di718 **driverPtr;
    struct Di718 *driver;
    s32 driverIdx;

    if ((u8)sUpdateSuspended != 0) {
        return;
    }
    {
        f32 lookRate;
        f32 clutchRelease;
        f32 clutchRate;
        f32 throttleRate;
        f32 brakeRate;
        f32 releaseRate;
        f32 minusOne;
        f32 one;
        f32 zero;
        f32 rampGain;
        f32 rampBase;
        PanicPrint(sUnexpectedUseMsg);
        PollInput(1);
        zero = K_ZERO;
        clutchRelease = K_CLUTCH_RELEASE;
        clutchRate = K_CLUTCH_RATE;
        brakeRate = K_BRAKE_RATE;
        throttleRate = K_THROTTLE_RATE;
        releaseRate = K_RELEASE_RATE;
        rampBase = K_RAMP_BASE;
        rampGain = K_RAMP_GAIN;
        one = K_ONE;
        minusOne = K_MINUS_ONE;
        lookRate = K_LOOK_RATE;
        driverPtr = (struct Di718 **)sDrivers;
        for (driverIdx = 0; driverIdx < 4; driverIdx++, driverPtr++) {
            s32 deviceIndex;
            struct Di718Slot *binding;
            struct Di718Slot *gearBinding;
            s32 gear;

            driver = *driverPtr;
            if (driver == NULL) {
                continue;
            }
            /* The sound player this driver drives changed: re-register its
             * bindings, levels and options before reading any input. */
            if (driver->axStackHead != GetStackHead(driver->index)) {
                LogPrint(sControllerMsg, driver->index);
                ResetDriverLevels(driver);
            }
            digitalThrottle = driver->pad345[0];
            digitalBraking = driver->pad345[1];
            driver->flag342 = 0;
            driver->flag343 = 0;
            deviceIndex = driver->slot[BIND_THROTTLE].value;
            if (ControllerType(deviceIndex) == 4) {
                driver->flag343 = 1;
                digitalThrottle = 0;
                digitalBraking = 0;
            }
            if (ReadController(&ctrlInfo, deviceIndex) != 0) {
                if (ctrlInfo.flags & 2) {
                    driver->flag343 = 1;
                    digitalThrottle = 0;
                    digitalBraking = 0;
                }
                if (ctrlInfo.flags & 8) {
                    driver->flag342 = 1;
                    driver->flag343 = 1;
                }
            }

            /* Steering: the two steer axes against each other. */
            if (driver->flag340 || InputIsDigital(&driver->slot[BIND_STEER_LEFT]) || InputIsDigital(&driver->slot[BIND_STEER_RIGHT])) {
                f32 rampStep = rampBase * driver->level2C[LEVEL_STEER_SPEED];
                f32 rampRate = rampGain * rampStep;
                f32 pressedRate = rampRate + rampStep;
                if (driver->pad0C[CTRL_STEER] > zero) {
                    driver->pad0C[CTRL_STEER] = FloatMax(driver->pad0C[CTRL_STEER] - rampRate * dt, zero);
                }
                if (driver->pad0C[CTRL_STEER] < zero) {
                    driver->pad0C[CTRL_STEER] = FloatMin(driver->pad0C[CTRL_STEER] + rampRate * dt, zero);
                }
                if (InputPressed(&driver->slot[BIND_STEER_LEFT])) {
                    driver->pad0C[CTRL_STEER] -= pressedRate * dt;
                }
                if (InputPressed(&driver->slot[BIND_STEER_RIGHT])) {
                    driver->pad0C[CTRL_STEER] += pressedRate * dt;
                }
                if (driver->pad0C[CTRL_STEER] > one) {
                    driver->pad0C[CTRL_STEER] = one;
                }
                if (driver->pad0C[CTRL_STEER] < minusOne) {
                    driver->pad0C[CTRL_STEER] = minusOne;
                }
            } else {
                f32 prevSteer = driver->pad0C[CTRL_STEER];
                f32 rightAxis = InputValue(&driver->slot[BIND_STEER_RIGHT]);
                f32 leftAxis = InputValue(&driver->slot[BIND_STEER_LEFT]);
                f32 steerInput = -leftAxis + rightAxis;
                if (driver->flag344) {
                    driver->pad0C[CTRL_STEER] = ShapeResponse(steerInput, driver->level2C[LEVEL_STEER_DEAD_SPOT], driver->level2C[LEVEL_STEER_OVERSHOOT]);
                } else if (!driver->flag343) {
                    driver->pad0C[CTRL_STEER] = ShapeResponse(steerInput, driver->level2C[LEVEL_STEER_DEAD_SPOT], driver->level2C[LEVEL_STEER_OVERSHOOT]);
                    /* Two passes of (1 + k*|x|) - k: keeps the ends of the range
                     * and pulls the middle of the wheel toward zero. */
                    driver->pad0C[CTRL_STEER] *= (one + driver->pad60 * AbsFloat(driver->pad0C[CTRL_STEER])) - driver->pad60;
                    driver->pad0C[CTRL_STEER] *= (one + driver->pad64 * AbsFloat(driver->pad0C[CTRL_STEER])) - driver->pad64;
                } else {
                    driver->pad0C[CTRL_STEER] = steerInput;
                    if (driver->flag342) {
                        driver->pad0C[CTRL_STEER] *= releaseRate;
                    }
                }
                if ((u8)sSmoothing != 0) {
                    driver->pad0C[CTRL_STEER] = LerpTo(driver->pad0C[CTRL_STEER], prevSteer, K_STEER_SMOOTH);
                }
            }

            /* The second steering axis always decays, and only the steer2
             * buttons push it back. */
            {
                f32 rampStep = rampBase * driver->level2C[LEVEL_STEER_SPEED];
                f32 rampRate = rampGain * rampStep;
                f32 pressedRate = rampRate + rampStep;
                if (driver->pad0C[CTRL_STEER2] > zero) {
                    driver->pad0C[CTRL_STEER2] = FloatMax(driver->pad0C[CTRL_STEER2] - rampRate * dt, zero);
                }
                if (driver->pad0C[CTRL_STEER2] < zero) {
                    driver->pad0C[CTRL_STEER2] = FloatMin(driver->pad0C[CTRL_STEER2] + rampRate * dt, zero);
                }
                if (InputPressed(&driver->slot[BIND_STEER2_LEFT])) {
                    driver->pad0C[CTRL_STEER2] -= pressedRate * dt;
                }
                if (InputPressed(&driver->slot[BIND_STEER2_RIGHT])) {
                    driver->pad0C[CTRL_STEER2] += pressedRate * dt;
                }
                if (driver->pad0C[CTRL_STEER2] > one) {
                    driver->pad0C[CTRL_STEER2] = one;
                }
                if (driver->pad0C[CTRL_STEER2] < minusOne) {
                    driver->pad0C[CTRL_STEER2] = minusOne;
                }
            }

            /* Throttle: the analog pedal, or the button when the options ask
             * for digital throttle (or when the pedal is not bound at all). */
            binding = &driver->slot[BIND_THROTTLE];
            if (!InputIsBound(binding)) {
                binding = &driver->slot[BIND_DIG_THROTTLE];
            } else if (digitalThrottle && InputIsBound(&driver->slot[BIND_DIG_THROTTLE])) {
                binding = &driver->slot[BIND_DIG_THROTTLE];
            }
            if (driver->flag340 || digitalThrottle || InputIsDigital(binding)) {
                f32 down;
                f32 up;
                up = throttleRate * driver->level2C[LEVEL_THROTTLE_SPEED];
                down = releaseRate * up;
                if (InputPressed(binding)) {
                    driver->pad0C[CTRL_THROTTLE] = FloatMin(driver->pad0C[CTRL_THROTTLE] + up * dt, K_ONE);
                } else {
                    driver->pad0C[CTRL_THROTTLE] = FloatMax(driver->pad0C[CTRL_THROTTLE] - down * dt, K_ZERO);
                }
            } else {
                driver->pad0C[CTRL_THROTTLE] = ShapeResponse(InputValue(binding), driver->level2C[LEVEL_THROTTLE_DEAD_SPOT], driver->level2C[LEVEL_THROTTLE_OVERSHOOT]);
            }

            if (driver->flag340 || InputIsDigital(&driver->slot[BIND_THROTTLE2])) {
                f32 down;
                f32 up;
                up = throttleRate * driver->level2C[LEVEL_THROTTLE_SPEED];
                down = releaseRate * up;
                if (InputPressed(&driver->slot[BIND_THROTTLE2])) {
                    driver->pad0C[CTRL_THROTTLE2] = FloatMin(driver->pad0C[CTRL_THROTTLE2] + up * dt, K_ONE);
                } else {
                    driver->pad0C[CTRL_THROTTLE2] = FloatMax(driver->pad0C[CTRL_THROTTLE2] - down * dt, K_ZERO);
                }
            } else {
                driver->pad0C[CTRL_THROTTLE2] = ShapeResponse(InputValue(&driver->slot[BIND_THROTTLE2]), driver->level2C[LEVEL_THROTTLE_DEAD_SPOT], driver->level2C[LEVEL_THROTTLE_OVERSHOOT]);
            }

            /* Brake, same choice between pedal and button. */
            binding = &driver->slot[BIND_BRAKING];
            if (!InputIsBound(binding)) {
                binding = &driver->slot[BIND_DIG_BRAKING];
            } else if (digitalBraking && InputIsBound(&driver->slot[BIND_DIG_BRAKING])) {
                binding = &driver->slot[BIND_DIG_BRAKING];
            }
            if (driver->flag340 || digitalBraking || InputIsDigital(binding)) {
                f32 up = brakeRate * driver->level2C[LEVEL_BRAKE_SPEED];
                f32 down = throttleRate * driver->level2C[LEVEL_BRAKE_SPEED];
                if (driver->pad0C[CTRL_BRAKE] > zero) {
                    driver->pad0C[CTRL_BRAKE] = FloatMax(driver->pad0C[CTRL_BRAKE] - down * dt, zero);
                }
                if (InputPressed(binding)) {
                    driver->pad0C[CTRL_BRAKE] += up * dt;
                }
                if (driver->pad0C[CTRL_BRAKE] > one) {
                    driver->pad0C[CTRL_BRAKE] = one;
                }
            } else {
                driver->pad0C[CTRL_BRAKE] = ShapeResponse(InputValue(binding), driver->level2C[LEVEL_BRAKE_DEAD_SPOT], driver->level2C[LEVEL_BRAKE_OVERSHOOT]);
            }

            if (driver->flag340 || InputIsDigital(&driver->slot[BIND_BRAKING2])) {
                f32 up = brakeRate * driver->level2C[LEVEL_BRAKE_SPEED];
                f32 down = throttleRate * driver->level2C[LEVEL_BRAKE_SPEED];
                if (driver->pad0C[CTRL_BRAKE2] > zero) {
                    driver->pad0C[CTRL_BRAKE2] = FloatMax(driver->pad0C[CTRL_BRAKE2] - down * dt, zero);
                }
                if (InputPressed(&driver->slot[BIND_BRAKING2])) {
                    driver->pad0C[CTRL_BRAKE2] += up * dt;
                }
                if (driver->pad0C[CTRL_BRAKE2] > one) {
                    driver->pad0C[CTRL_BRAKE2] = one;
                }
            } else {
                driver->pad0C[CTRL_BRAKE2] = ShapeResponse(InputValue(&driver->slot[BIND_BRAKING2]), driver->level2C[LEVEL_BRAKE_DEAD_SPOT], driver->level2C[LEVEL_BRAKE_OVERSHOOT]);
            }

            driver->pad0C[CTRL_E_BRAKE] = InputValue(&driver->slot[BIND_E_BRAKE]);
            if (!driver->flag341) {
                driver->flag5A = InputPressed(&driver->slot[BIND_REVERSE]) || InputPressed(&driver->slot[BIND_ALT_REVERSE]);
            }

            /* The clutch builds up while held and falls back on its own. */
            if (InputIsDigital(&driver->slot[BIND_CLUTCH])) {
                if (InputPressed(&driver->slot[BIND_CLUTCH])) {
                    driver->pad0C[CTRL_CLUTCH] += clutchRate * dt;
                } else if (driver->pad0C[CTRL_CLUTCH] > zero) {
                    driver->pad0C[CTRL_CLUTCH] = FloatMax(driver->pad0C[CTRL_CLUTCH] - clutchRelease * dt, zero);
                }
                if (driver->pad0C[CTRL_CLUTCH] > one) {
                    driver->pad0C[CTRL_CLUTCH] = one;
                }
            } else {
                driver->pad0C[CTRL_CLUTCH] = InputValue(&driver->slot[BIND_CLUTCH]);
            }

            driver->flag5B = InputPressed(&driver->slot[BIND_HELP]);
            driver->flag58 = InputPressed(&driver->slot[BIND_HORN]) || InputPressed(&driver->slot[BIND_HORN2]);
            driver->flag5D = InputPressedOnce(&driver->slot[BIND_THROTTLE]);
            if (SceneFrames() < 40) {
                driver->flag58 = 0;
            }
            driver->flag68 = InputPressed(&driver->slot[BIND_AIRLIFT]);

            /* Camera look: slew-limited toward the look buttons' value. */
            {
                f32 lookLeft = InputValue(&driver->slot[BIND_LOOK_LEFT]);
                f32 look = ShapeResponse(-lookLeft + InputValue(&driver->slot[BIND_LOOK_RIGHT]), K_STEER_SMOOTH, K_LOOK_DEAD_SPOT);
                f32 maxStep = lookRate * dt;
                driver->pad30C[8] += ClampTo(look - driver->pad30C[8], -maxStep, maxStep);
            }

            driver->flag338 = InputPressed(&driver->slot[BIND_LOOK_BACK]);
            if (InputPressed(&driver->slot[BIND_MIRROR_CONTROL])) {
                driver->flag338 = 1;
            }
            {
                f32 pitchUp = InputValue(&driver->slot[BIND_PITCH_UP]);
                *(f32 *)&driver->pad330[0] = InputValue(&driver->slot[BIND_PITCH_DOWN]) - pitchUp;
            }
            {
                f32 rollLeft = InputValue(&driver->slot[BIND_ROLL_LEFT]);
                *(f32 *)&driver->pad330[4] = InputValue(&driver->slot[BIND_ROLL_RIGHT]) - rollLeft;
            }

            if (!driver->flag341) {
                /* Sequential shifting: one step per press of the shift buttons. */
                if (InputPressed(&driver->slot[BIND_UPSHIFT])) {
                    if (!driver->flag59) {
                        if (driver->pad50[0] < driver->pad50[1]) {
                            driver->pad50[0]++;
                        }
                        driver->flag59 = 1;
                    }
                } else if (InputPressed(&driver->slot[BIND_DOWNSHIFT])) {
                    if (!driver->flag59) {
                        if (driver->pad50[0] > -1) {
                            driver->pad50[0]--;
                        }
                        driver->flag59 = 1;
                    }
                } else {
                    driver->flag59 = 0;
                }
            } else {
                /* Free shifting: the gear buttons pick the gear directly. */
                driver->flag59 = 0;
                driver->pad50[0] = 0;
                gearBinding = &driver->slot[BIND_FREE_G1];
                for (gear = 0; gear < driver->pad50[1]; gearBinding++, gear++) {
                    if (InputPressed(gearBinding)) {
                        driver->pad50[0] = gear + 1;
                    }
                }
                if (InputPressed(&driver->slot[BIND_FREE_REVERSE])) {
                    driver->pad50[0] = -1;
                }
            }
            UpdateDriverSound(driver);
        }
    }
}
#pragma pop

extern int isPhysicsReady(void);
extern int isReplayMode(void);
extern int isDebugModeEnabled(void);
extern void RjoySetRumbleLevel(int, float, float);
extern void rjoySetRumbleParamsNoop(int, float, float, float);
extern void rjoySetAudioParamsNoop(int, float, float, float);
extern float lbl_8055A334;
extern float gSteerSmoothing;
#pragma push
#pragma processor 750
/* When the object is active (physics not ready, not in blocked modes), scales its stored rumble parameters and sends them to the rjoy layer; otherwise centers/resets that controller's rumble state. */ void updateRumbleParameters(void *obj) {
    /* Updates rumble/audio parameters from the object's state when active; otherwise resets them. */
    float scaleFactor = lbl_8055A334;
    if (isPhysicsReady() == 0 && isReplayMode() == 0 && isDebugModeEnabled() == 0 &&
        *(unsigned char *)((char *)obj + 0x5C) && *(unsigned char *)((char *)obj + 0x350)) {
        float scaledBase = *(float *)((char *)obj + 0x30C) * scaleFactor;
        rjoySetAudioParamsNoop(*(int *)((char *)obj + 8), *(float *)((char *)obj + 0x314) + scaledBase,
                    *(float *)((char *)obj + 0x310) * scaleFactor, scaledBase);
        {
            float scaledParamB = *(float *)((char *)obj + 0x318) * scaleFactor;
            float scaledParamC = *(float *)((char *)obj + 0x320) * scaleFactor;
            float paramD = *(float *)((char *)obj + 0x31C);
            rjoySetRumbleParamsNoop(*(int *)((char *)obj + 8), scaledParamB, paramD, scaledParamC);
        }
        {
            float scaledX = *(float *)((char *)obj + 0x324) * scaleFactor;
            float rawY = *(float *)((char *)obj + 0x328);
            float absY = __fabs(rawY);
            float absScaledX = __fabs(scaledX);
            RjoySetRumbleLevel(*(int *)((char *)obj + 8), gSteerSmoothing * absScaledX, absY);
        }
    } else ((void (*)(int))centerControllerSteering)(*(int *)((char *)obj + 8));
}
#pragma pop
/* Single-precision absolute value (computed in double, then rounded back to float). */
/* Single-precision absolute value: fabs the float as a double and round back. */ float absFloat(float value) { double result = __fabs(value); return result; }

#pragma scheduling invalid_target
void resetDriverBindings(void *arg0) {
    char name[64];
    unsigned char flag;
    int keys1[4];
    int keys2[4];
    int *slot;
    int i;
    int j;
    struct Di718 *v;
    float value;
    float f90;
    float f8C;
    float f88;
    float f84;
    float f48;
    float f80;
    float f7C;
    float value2;
    v = (struct Di718 *)arg0;
    {
        s32 axHead = __AXGetStackHead_80137CFC(v->index);
        f7C = lbl_80561C7C;
        f8C = lbl_80561C8C;
        f80 = lbl_80561C80;
        f48 = gConstOne;
        f84 = lbl_80561C84;
        f88 = lbl_80561C88;
        f90 = lbl_80561C90;
        v->axStackHead = axHead;
    }
    v->level2C[0] = f7C;
    v->level2C[3] = f7C;
    v->level2C[6] = f80;
    v->level2C[2] = f48;
    v->level2C[5] = f84;
    v->level2C[8] = f88;
    v->level2C[1] = f8C;
    v->level2C[4] = f90;
    v->level2C[7] = f8C;
    v->flag340 = 0;
    v->flag341 = 0;
    LoadFloatOption(v->soundId, lbl_80332270, (char *)v + 0x2C);
    LoadFloatOption(v->soundId, lbl_80332258, (char *)v + 0x38);
    LoadFloatOption(v->soundId, lbl_80332248, (char *)v + 0x44);
    LoadFloatOption(v->soundId, lbl_80332238, (char *)v + 0x30);
    LoadFloatOption(v->soundId, lbl_80332220, (char *)v + 0x3C);
    LoadFloatOption(v->soundId, lbl_80332210, (char *)v + 0x48);
    LoadFloatOption(v->soundId, lbl_80332200, (char *)v + 0x34);
    LoadFloatOption(v->soundId, lbl_803321F0, (char *)v + 0x40);
    LoadFloatOption(v->soundId, lbl_803321E4, (char *)v + 0x4C);
    LoadFloatOption(v->soundId, lbl_803321D0, (char *)v + 0x60);
    v->flag5C = 1;
    LoadBoolOptionValue(v->soundId, lbl_803321C4, (char *)v + 0x340);
    LoadBoolOptionValue(v->soundId, lbl_803321B8, &v->flag341);
    v->flag5E = 1;
    value = gConstOne;
    value = value < (v->pad60 - gConstOne) ? value : (v->pad60 - gConstOne);
    value = value > gConstZero ? value : gConstZero;
    value2 = gConstOne;
    v->pad64 = value;
    value2 = value2 < v->pad60 ? value2 : v->pad60;
    value2 = value2 > gConstZero ? value2 : gConstZero;
    value = v->level2C[2];
    value = value > lbl_80561C94 ? value : lbl_80561C94;
    v->pad60 = value2;
    value2 = v->level2C[5];
    v->level2C[2] = value;
    value2 = value2 > lbl_80561C94 ? value2 : lbl_80561C94;
    value = v->level2C[8];
    v->level2C[5] = value2;
    value = value > lbl_80561C94 ? value : lbl_80561C94;
    v->level2C[8] = value;
#pragma push
#pragma cplusplus on
#pragma paired_single off
    {
        class Callback {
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
            virtual int f21();
        };
        if (((Callback *)v)->f21() != 0) {
            v->pad60 = gConstZero;
        }
    }
#pragma pop
    rjoyDriverNotifyHook(v->flag5C, v->axStackHead);
    {
        int *p1 = lbl_802F9530;
        int *p2 = lbl_802F9540;
        keys1[0] = *p1++;
        keys1[1] = *p1++;
        keys1[2] = *p1++;
        keys1[3] = *p1;
        keys2[0] = *p2++;
        keys2[1] = *p2++;
        keys2[2] = *p2++;
        keys2[3] = *p2;
    }
    slot = (int *)((char *)v + 0x2CC);
    for (i = 0; i < 4; i++, slot += 4) {
        saveControlBindingByName(keys1[i], keys2[i], v->soundId);
        loadControlBinding((char *)slot, (const char *)keys1[i], v->soundId);
    }
    loadControlBinding((char *)v + 0x6C, lbl_803321AC, v->soundId);
    loadControlBinding((char *)v + 0x7C, lbl_803321A0, v->soundId);
    loadControlBinding((char *)v + 0x18C, lbl_80332194, v->soundId);
    loadControlBinding((char *)v + 0x19C, lbl_80332184, v->soundId);
    loadControlBinding((char *)v + 0x8C, lbl_80332178, v->soundId);
    loadControlBinding((char *)v + 0x9C, lbl_8055A398, v->soundId);
    loadControlBinding((char *)v + 0xBC, lbl_80332168, v->soundId);
    loadControlBinding((char *)v + 0xCC, lbl_8033215C, v->soundId);
    loadControlBinding((char *)v + 0xDC, lbl_80332150, v->soundId);
    loadControlBinding((char *)v + 0xEC, lbl_80332144, v->soundId);
    loadControlBinding((char *)v + 0x24C, lbl_8055A390, v->soundId);
    loadControlBinding((char *)v + 0x25C, lbl_80332138, v->soundId);
    loadControlBinding((char *)v + 0x26C, lbl_8033212C, v->soundId);
    loadControlBinding((char *)v + 0x27C, lbl_8033211C, v->soundId);
    loadControlBinding((char *)v + 0xAC, lbl_8055A388, v->soundId);
    loadControlBinding((char *)v + 0xFC, lbl_8055A380, v->soundId);
    loadControlBinding((char *)v + 0x10C, lbl_80332110, v->soundId);
    loadControlBinding((char *)v + 0x15C, lbl_8055A378, v->soundId);
    loadControlBinding((char *)v + 0x13C, lbl_8055A370, v->soundId);
    loadControlBinding((char *)v + 0x14C, lbl_80332104, v->soundId);
    loadControlBinding((char *)v + 0x16C, lbl_8055A368, v->soundId);
    loadControlBinding((char *)v + 0x17C, lbl_8055A360, v->soundId);
    loadControlBinding((char *)v + 0x11C, lbl_8055A358, v->soundId);
    loadControlBinding((char *)v + 0x12C, lbl_8055A350, v->soundId);
    loadControlBinding((char *)v + 0x1AC, lbl_803320F8, v->soundId);
    loadControlBinding((char *)v + 0x1BC, lbl_803320EC, v->soundId);
    loadControlBinding((char *)v + 0x1CC, lbl_803320E0, v->soundId);
    loadControlBinding((char *)v + 0x28C, lbl_803320D4, v->soundId);
    loadControlBinding((char *)v + 0x29C, lbl_803320C8, v->soundId);
    loadControlBinding((char *)v + 0x2AC, lbl_803320BC, v->soundId);
    loadControlBinding((char *)v + 0x2BC, lbl_803320B0, v->soundId);
    LoadFloatOption(v->soundId, lbl_8033209C, &lbl_8055A330);
    LoadFloatOption(v->soundId, lbl_8033208C, &lbl_8055A334);
    LoadFloatOption(v->soundId, lbl_80332078, &lbl_8055A338);
    LoadFloatOption(v->soundId, lbl_80332064, &lbl_8055A33C);
    LoadFloatOption(v->soundId, lbl_80332050, &lbl_8055A340);
    LoadFloatOption(v->soundId, lbl_8033203C, &lbl_8055A344);
    v->flag341 = 0;
    LoadBoolOptionValue(v->soundId, lbl_80332030, (char *)v + 0x341);
    v->pad345[1] = 0;
    v->pad345[0] = 1;
    LoadBoolOptionValue(v->soundId, lbl_80332020, (char *)v + 0x346);
    LoadBoolOptionValue(v->soundId, lbl_80332008, (char *)v + 0x345);
    flag = 0;
    LoadBoolOptionValue(v->soundId, lbl_80331FFC, &flag);
    if (flag != 0) {
        Abend_Log(lbl_80331FF0);
        v->pad345[1] = 0;
        v->pad345[0] = 0;
    }
    findInputBindingByName(&v->slot[23], lbl_80331FE4);
    findInputBindingByName(&v->slot[24], lbl_80331FD8);
    findInputBindingByName(&v->slot[25], lbl_80331FCC);
    findInputBindingByName(&v->slot[26], lbl_80331FC0);
    findInputBindingByName(&v->slot[27], lbl_80331FB4);
    findInputBindingByName(&v->slot[28], lbl_80331FA8);
    findInputBindingByName(&v->slot[29], lbl_80331F9C);
    slot = (int *)((char *)v + 0x1DC);
    for (j = 0; j < 6; j++, slot += 4) {
        sprintf(name, lbl_80331F90, j + 1);
        loadControlBinding((char *)slot, name, v->soundId);
    }
    loadControlBinding((char *)v + 0x23C, lbl_80331F80, v->soundId);
    {
        int head = v->axStackHead;
        v->flag344 = 0;
        v->slot[0].value = head;
        v->slot[1].value = head;
        v->slot[18].value = head;
        v->slot[19].value = head;
        v->slot[2].value = head;
        v->slot[3].value = head;
        v->slot[4].value = head;
        v->slot[7].value = head;
        v->slot[8].value = head;
        v->slot[5].value = head;
        v->slot[6].value = head;
        v->slot[9].value = head;
        v->slot[10].value = head;
        v->slot[13].value = head;
        v->slot[14].value = head;
        v->slot[15].value = head;
        v->slot[11].value = head;
        v->slot[12].value = head;
        v->slot[17].value = head;
        v->slot[30].value = head;
        v->slot[31].value = head;
        v->slot[32].value = head;
        v->slot[33].value = head;
        v->slot[16].value = head;
        v->slot[20].value = head;
        v->slot[21].value = head;
        v->slot[22].value = head;
        v->slot[34].value = head;
        v->slot[35].value = head;
        v->slot[36].value = head;
        v->slot[37].value = head;
        v->slot[38].value = head;
        v->slot[39].value = head;
        v->slot[40].value = head;
        v->slot[41].value = head;
        {
            char buf[96];
            if (copyPadStateRecord(buf, head) != 0 && ((*(int *)(buf + 0x50) & 0x10) != 0)) {
                *(volatile unsigned char *)((char *)v + 0x344) = 1;
                *(volatile unsigned char *)((char *)v + 0x344) = 1u;
            }
        }
    }
}
extern int fn_80128668(void);
extern int isSupportedBindingType(void *);
/* Returns 1 if the driver's steering is active: the game_pad ramp option
 * (flag340 at +0x340) is set, or either steering binding (slot[0] at +0x6C,
 * slot[1] at +0x7C) is a supported control type. */
int isSteeringActive(void *object) {
    int isActive = 0;
    if (*(unsigned char *)((char *)object + 0x340) != 0 ||
        isSupportedBindingType((char *)object + 0x6C) != 0 ||
        isSupportedBindingType((char *)object + 0x7C) != 0) {
        isActive = 1;
    }
    return isActive;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
void physDriverUpdate(f32 dt) {
    /* Per-frame input update for all four players: translate each bound slot
     * into a control value (getInputValue), apply analog rates/dead-zones and
     * digital presses, and write the results into the player's pad0C[] controls
     * and flag bytes. When the early-out condition holds, zero the cached
     * pad30C[] history instead. dt is the frame delta time. */
    struct {
        u8 pad00[0x50];
        u32 flags;
        u8 pad54[0x1C];
    } ctrlInfo;
    u8 useAltB;
    u8 useAltA;
    struct Di718 **playerPtr;
    struct Di718 *player;
    s32 playerIdx;

    if ((u8)driverUpdateSuspended == 0) {
        return;
    }
    if (isPhysicsReady() == 0 && isReplayMode() == 0) {
        f32 lookRate;
        f32 clutchRelease;
        f32 clutchRate;
        f32 throttleRate;
        f32 brakeRate;
        f32 releaseRate;
        f32 minusOne;
        f32 one;
        f32 zero;
        f32 rampGain;
        f32 rampBase;
        updatePointerState(1);
        zero = gConstZero;
        clutchRelease = gClutchReleaseRate;
        clutchRate = gClutchRampRate;
        brakeRate = gBrakeRampRate;
        throttleRate = gThrottleRampRate;
        releaseRate = gPedalReleaseRate;
        rampBase = gSteerRampBase;
        rampGain = gSteerRampGain;
        one = gConstOne;
        minusOne = gConstMinusOne;
        lookRate = gLookRate;
        playerPtr = (struct Di718 **)driverInterfaces;
        for (playerIdx = 0; playerIdx < 4; playerIdx++, playerPtr++) {
            s32 slotValue;
            struct Di718Slot *activeSlot;
            struct Di718Slot *gearSlot;
            s32 gear;

            player = *playerPtr;
            if (player == NULL) {
                continue;
            }
            if (player->axStackHead != __AXGetStackHead_80137CFC(player->index)) {
                Abend_Log(sControllerChangedMsg, player->index);
                resetDriverBindings(player);
            }
            useAltA = player->pad345[0];
            useAltB = player->pad345[1];
            player->flag342 = 0;
            player->flag343 = 0;
            slotValue = player->slot[2].value;
            if (RjoyGetControllerType(slotValue) == 4) {
                player->flag343 = 1;
                useAltA = 0;
                useAltB = 0;
            }
            if (copyPadStateRecord(&ctrlInfo, slotValue) != 0) {
                if (ctrlInfo.flags & 2) {
                    player->flag343 = 1;
                    useAltA = 0;
                    useAltB = 0;
                }
                if (ctrlInfo.flags & 8) {
                    player->flag342 = 1;
                    player->flag343 = 1;
                }
            }

            /* Steering: digital left/right or the analog axis difference. */
            if (player->flag340 || isSupportedBindingType(&player->slot[0]) || isSupportedBindingType(&player->slot[1])) {
                f32 base = rampBase * player->level2C[2];
                f32 rate = rampGain * base;
                f32 fast = rate + base;
                if (player->pad0C[0] > zero) {
                    player->pad0C[0] = floatMax(player->pad0C[0] - rate * dt, zero);
                }
                if (player->pad0C[0] < zero) {
                    player->pad0C[0] = floatMin(player->pad0C[0] + rate * dt, zero);
                }
                if (isControlValuePressed(&player->slot[0])) {
                    player->pad0C[0] -= fast * dt;
                }
                if (isControlValuePressed(&player->slot[1])) {
                    player->pad0C[0] += fast * dt;
                }
                if (player->pad0C[0] > one) {
                    player->pad0C[0] = one;
                }
                if (player->pad0C[0] < minusOne) {
                    player->pad0C[0] = minusOne;
                }
            } else {
                f32 prevSteer = player->pad0C[0];
                f32 rightAxis = getInputValue(&player->slot[1]);
                f32 leftAxis = getInputValue(&player->slot[0]);
                f32 steerInput = -leftAxis + rightAxis;
                if (player->flag344) {
                    player->pad0C[0] = shapeAnalogAxis(steerInput, player->level2C[0], player->level2C[1]);
                } else if (!player->flag343) {
                    player->pad0C[0] = shapeAnalogAxis(steerInput, player->level2C[0], player->level2C[1]);
                    player->pad0C[0] *= (one + player->pad60 * absFloat(player->pad0C[0])) - player->pad60;
                    player->pad0C[0] *= (one + player->pad64 * absFloat(player->pad0C[0])) - player->pad64;
                } else {
                    player->pad0C[0] = steerInput;
                    if (player->flag342) {
                        player->pad0C[0] *= releaseRate;
                    }
                }
                if ((u8)driverSmoothing != 0) {
                    player->pad0C[0] = lerpFloat(player->pad0C[0], prevSteer, gSteerSmoothing);
                }
            }

            /* Acceleration/brake axis. */
            {
                f32 base = rampBase * player->level2C[2];
                f32 rate = rampGain * base;
                f32 fast = rate + base;
                if (player->pad0C[1] > zero) {
                    player->pad0C[1] = floatMax(player->pad0C[1] - rate * dt, zero);
                }
                if (player->pad0C[1] < zero) {
                    player->pad0C[1] = floatMin(player->pad0C[1] + rate * dt, zero);
                }
                if (isControlValuePressed(&player->slot[18])) {
                    player->pad0C[1] -= fast * dt;
                }
                if (isControlValuePressed(&player->slot[19])) {
                    player->pad0C[1] += fast * dt;
                }
                if (player->pad0C[1] > one) {
                    player->pad0C[1] = one;
                }
                if (player->pad0C[1] < minusOne) {
                    player->pad0C[1] = minusOne;
                }
            }

            activeSlot = &player->slot[2];
            if (!controlExists(activeSlot)) {
                activeSlot = &player->slot[5];
            } else if (useAltA && controlExists(&player->slot[5])) {
                activeSlot = &player->slot[5];
            }
            if (player->flag340 || useAltA || isSupportedBindingType(activeSlot)) {
                f32 down;
                f32 up;
                up = throttleRate * player->level2C[5];
                down = releaseRate * up;
                if (isControlValuePressed(activeSlot)) {
                    player->pad0C[5] = floatMin(player->pad0C[5] + up * dt, gConstOne);
                } else {
                    player->pad0C[5] = floatMax(player->pad0C[5] - down * dt, gConstZero);
                }
            } else {
                player->pad0C[5] = shapeAnalogAxis(getInputValue(activeSlot), player->level2C[3], player->level2C[4]);
            }

            if (player->flag340 || isSupportedBindingType(&player->slot[7])) {
                f32 down;
                f32 up;
                up = throttleRate * player->level2C[5];
                down = releaseRate * up;
                if (isControlValuePressed(&player->slot[7])) {
                    player->pad0C[6] = floatMin(player->pad0C[6] + up * dt, gConstOne);
                } else {
                    player->pad0C[6] = floatMax(player->pad0C[6] - down * dt, gConstZero);
                }
            } else {
                player->pad0C[6] = shapeAnalogAxis(getInputValue(&player->slot[7]), player->level2C[3], player->level2C[4]);
            }

            activeSlot = &player->slot[3];
            if (!controlExists(activeSlot)) {
                activeSlot = &player->slot[6];
            } else if (useAltB && controlExists(&player->slot[6])) {
                activeSlot = &player->slot[6];
            }
            if (player->flag340 || useAltB || isSupportedBindingType(activeSlot)) {
                f32 up = brakeRate * player->level2C[8];
                f32 down = throttleRate * player->level2C[8];
                if (player->pad0C[2] > zero) {
                    player->pad0C[2] = floatMax(player->pad0C[2] - down * dt, zero);
                }
                if (isControlValuePressed(activeSlot)) {
                    player->pad0C[2] += up * dt;
                }
                if (player->pad0C[2] > one) {
                    player->pad0C[2] = one;
                }
            } else {
                player->pad0C[2] = shapeAnalogAxis(getInputValue(activeSlot), player->level2C[6], player->level2C[7]);
            }

            if (player->flag340 || isSupportedBindingType(&player->slot[8])) {
                f32 up = brakeRate * player->level2C[8];
                f32 down = throttleRate * player->level2C[8];
                if (player->pad0C[3] > zero) {
                    player->pad0C[3] = floatMax(player->pad0C[3] - down * dt, zero);
                }
                if (isControlValuePressed(&player->slot[8])) {
                    player->pad0C[3] += up * dt;
                }
                if (player->pad0C[3] > one) {
                    player->pad0C[3] = one;
                }
            } else {
                player->pad0C[3] = shapeAnalogAxis(getInputValue(&player->slot[8]), player->level2C[6], player->level2C[7]);
            }

            player->pad0C[7] = getInputValue(&player->slot[4]);
            if (!player->flag341) {
                player->flag5A = isControlValuePressed(&player->slot[9]) || isControlValuePressed(&player->slot[10]);
            }

            if (isSupportedBindingType(&player->slot[15])) {
                if (isControlValuePressed(&player->slot[15])) {
                    player->pad0C[4] += clutchRate * dt;
                } else if (player->pad0C[4] > zero) {
                    player->pad0C[4] = floatMax(player->pad0C[4] - clutchRelease * dt, zero);
                }
                if (player->pad0C[4] > one) {
                    player->pad0C[4] = one;
                }
            } else {
                player->pad0C[4] = getInputValue(&player->slot[15]);
            }

            player->flag5B = isControlValuePressed(&player->slot[16]);
            player->flag58 = isControlValuePressed(&player->slot[11]) || isControlValuePressed(&player->slot[12]);
            player->flag5D = inputPressedOnce(&player->slot[2]);
            if (getSceneFrameCount() < 40) {
                player->flag58 = 0;
            }
            player->flag68 = isControlValuePressed(&player->slot[17]);

            /* Camera/look axis is rate-limited towards the raw stick value. */
            {
                f32 leftAxis = getInputValue(&player->slot[20]);
                f32 steerInput = shapeAnalogAxis(-leftAxis + getInputValue(&player->slot[21]), gSteerSmoothing, gLookDeadSpot);
                f32 maxStep = lookRate * dt;
                player->pad30C[8] += clampFloat(steerInput - player->pad30C[8], -maxStep, maxStep);
            }

            player->flag338 = isControlValuePressed(&player->slot[22]);
            if (isControlValuePressed(&player->slot[33])) {
                player->flag338 = 1;
            }
            {
                f32 negAxis = getInputValue(&player->slot[34]);
                *(f32 *)&player->pad330[0] = getInputValue(&player->slot[35]) - negAxis;
            }
            {
                f32 negAxis = getInputValue(&player->slot[36]);
                *(f32 *)&player->pad330[4] = getInputValue(&player->slot[37]) - negAxis;
            }

            /* Gear selection via +/- keys or the sequential gear slots. */
            if (!player->flag341) {
                if (isControlValuePressed(&player->slot[13])) {
                    if (!player->flag59) {
                        if (player->pad50[0] < player->pad50[1]) {
                            player->pad50[0]++;
                        }
                        player->flag59 = 1;
                    }
                } else if (isControlValuePressed(&player->slot[14])) {
                    if (!player->flag59) {
                        if (player->pad50[0] > -1) {
                            player->pad50[0]--;
                        }
                        player->flag59 = 1;
                    }
                } else {
                    player->flag59 = 0;
                }
            } else {
                player->flag59 = 0;
                player->pad50[0] = 0;
                gearSlot = &player->slot[23];
                for (gear = 0; gear < player->pad50[1]; gearSlot++, gear++) {
                    if (isControlValuePressed(gearSlot)) {
                        player->pad50[0] = gear + 1;
                    }
                }
                if (isControlValuePressed(&player->slot[29])) {
                    player->pad50[0] = -1;
                }
            }
            updateRumbleParameters(player);
        }
    } else {
        struct Di718 **playerPtr;
        s32 playerIdx;
        dt = gConstZero;
        playerPtr = (struct Di718 **)driverInterfaces;
        for (playerIdx = 0; playerIdx < 4; playerIdx++, playerPtr++) {
            player = *playerPtr;
            if (player != NULL) {
                player->pad30C[6] = dt;
                player->pad30C[7] = dt;
                player->pad30C[2] = dt;
                player->pad30C[1] = dt;
                player->pad30C[0] = dt;
                player->pad30C[5] = dt;
                player->pad30C[4] = dt;
                player->pad30C[3] = dt;
                if (player->axStackHead >= 0) {
                    ((void (*)(s32))centerControllerSteering)(player->axStackHead);
                }
            }
        }
    }
}
#pragma pop
extern float lbl_80561C7C;
extern float lbl_80561C80;
extern float lbl_80561C84;
extern float lbl_80561C88;
extern float lbl_80561C8C;
extern float lbl_80561C90;
extern float lbl_80561C94;
extern float lbl_8055A330;
extern float lbl_8055A338;
extern float lbl_8055A33C;
extern float lbl_8055A340;
extern float lbl_8055A344;
extern char lbl_80331E58[];
extern char lbl_80331F80[];
extern char lbl_80331F90[];
extern char lbl_80331F9C[];
extern char lbl_80331FA8[];
extern char lbl_80331FB4[];
extern char lbl_80331FC0[];
extern char lbl_80331FCC[];
extern char lbl_80331FD8[];
extern char lbl_80331FE4[];
extern char lbl_80331FF0[];
extern char lbl_80331FFC[];
extern char lbl_80332008[];
extern char lbl_80332020[];
extern char lbl_80332030[];
extern char lbl_8033203C[];
extern char lbl_80332050[];
extern char lbl_80332064[];
extern char lbl_80332078[];
extern char lbl_8033208C[];
extern char lbl_8033209C[];
extern char lbl_803320B0[];
extern char lbl_803320BC[];
extern char lbl_803320C8[];
extern char lbl_803320D4[];
extern char lbl_803320E0[];
extern char lbl_803320EC[];
extern char lbl_803320F8[];
extern char lbl_80332104[];
extern char lbl_80332110[];
extern char lbl_8033211C[];
extern char lbl_8033212C[];
extern char lbl_80332138[];
extern char lbl_80332144[];
extern char lbl_80332150[];
extern char lbl_8033215C[];
extern char lbl_80332168[];
extern char lbl_80332178[];
extern char lbl_80332184[];
extern char lbl_80332194[];
extern char lbl_803321A0[];
extern char lbl_803321AC[];
extern char lbl_803321B8[];
extern char lbl_803321C4[];
extern char lbl_803321D0[];
extern char lbl_803321E4[];
extern char lbl_803321F0[];
extern char lbl_80332200[];
extern char lbl_80332210[];
extern char lbl_80332220[];
extern char lbl_80332238[];
extern char lbl_80332248[];
extern char lbl_80332258[];
extern char lbl_80332270[];
extern int lbl_802F9530[];
extern int lbl_802F9540[];
__declspec(section ".sdata") extern const char lbl_8055A350[];
__declspec(section ".sdata") extern const char lbl_8055A358[];
__declspec(section ".sdata") extern const char lbl_8055A360[];
__declspec(section ".sdata") extern const char lbl_8055A368[];
__declspec(section ".sdata") extern const char lbl_8055A370[];
__declspec(section ".sdata") extern const char lbl_8055A378[];
__declspec(section ".sdata") extern const char lbl_8055A380[];
__declspec(section ".sdata") extern const char lbl_8055A388[];
__declspec(section ".sdata") extern const char lbl_8055A390[];
__declspec(section ".sdata") extern const char lbl_8055A398[];
extern void LoadFloatOption(int, const char *, void *);
extern void LoadBoolOptionValue(int, const char *, void *);
extern void loadControlBinding(void *, const char *, int);
extern void saveControlBindingByName(int, int, int);
extern void findInputBindingByName(void *, const char *);
extern int sprintf(char *, const char *, ...);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void applyDriverOptions(void) {
    char name[64];
    unsigned char flag;
    int keys2[4];
    int keys1[4];
    float f4C;
    float f90;
    float f8C;
    float f88;
    float f84;
    float f48;
    float f80;
    float f7C;
    int *keyBase1;
    int *keyBase2;
    int j;
    int *namedSlot;
    int i;
    Unk8017Object **table;
    const int *readKey2;
    const int *readKey1;
    int *slot;
    struct Di718 *v;
    int count;
    // Applies the saved options to all driver interfaces: response levels, sound params, control bindings and pad state.
    LoadBoolOptionValue(8, lbl_80331E58, &driverSmoothing);
    driverUpdateSuspended = 1;
    f48 = gConstOne;
    f7C = lbl_80561C7C;
    f80 = lbl_80561C80;
    f84 = lbl_80561C84;
    f88 = lbl_80561C88;
    f8C = lbl_80561C8C;
    f90 = lbl_80561C90;
    f4C = gConstZero;
    table = driverInterfaces;
    keyBase1 = lbl_802F9530;
    keyBase2 = lbl_802F9540;
    for (count = 0; count < 4; count++, table++) {
        v = (struct Di718 *)*table;
        if (v == 0) continue;
        v->axStackHead = __AXGetStackHead_80137CFC(v->index);
        v->level2C[0] = f7C;
        v->level2C[3] = f7C;
        v->level2C[6] = f80;
        v->level2C[2] = f48;
        v->level2C[5] = f84;
        v->level2C[8] = f88;
        v->level2C[1] = f8C;
        v->level2C[4] = f90;
        v->level2C[7] = f8C;
        v->flag340 = 0;
        v->flag341 = 0;
        LoadFloatOption(v->soundId, lbl_80332270, (char *)v + 0x2C);
        LoadFloatOption(v->soundId, lbl_80332258, (char *)v + 0x38);
        LoadFloatOption(v->soundId, lbl_80332248, (char *)v + 0x44);
        LoadFloatOption(v->soundId, lbl_80332238, (char *)v + 0x30);
        LoadFloatOption(v->soundId, lbl_80332220, (char *)v + 0x3C);
        LoadFloatOption(v->soundId, lbl_80332210, (char *)v + 0x48);
        LoadFloatOption(v->soundId, lbl_80332200, (char *)v + 0x34);
        LoadFloatOption(v->soundId, lbl_803321F0, (char *)v + 0x40);
        LoadFloatOption(v->soundId, lbl_803321E4, (char *)v + 0x4C);
        LoadFloatOption(v->soundId, lbl_803321D0, (char *)v + 0x60);
        v->flag5C = 1;
        LoadBoolOptionValue(v->soundId, lbl_803321C4, (char *)v + 0x340);
        LoadBoolOptionValue(v->soundId, lbl_803321B8, &v->flag341);
        v->flag5E = 1;
        {
            float limit;
            v->pad64 = clampFloat(v->pad60 - f48, 0.0f, f48);
            limit = gConstZero;
            v->pad60 = clampFloat(v->pad60, limit, gConstOne);
            limit = lbl_80561C94;
            v->level2C[2] = floatMax(v->level2C[2], limit);
            limit = lbl_80561C94;
            v->level2C[5] = floatMax(v->level2C[5], limit);
            limit = lbl_80561C94;
            v->level2C[8] = floatMax(v->level2C[8], limit);
        }
#pragma push
#pragma cplusplus on
#pragma paired_single off
        {
            class Callback {
            public:
                virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
                virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
                virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
                virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
                virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
                virtual void f20(); virtual int f21();
            };
            if (((Callback *)v)->f21() != 0) {
                v->pad60 = f4C;
            }
        }
#pragma pop
        rjoyDriverNotifyHook(v->flag5C, v->axStackHead);
        {
            typedef struct { int a[4]; } Key4;
            *(Key4 *)keys1 = *(const Key4 *)lbl_802F9530;
            *(Key4 *)keys2 = *(const Key4 *)lbl_802F9540;
        }
        readKey2 = keys2;
        readKey1 = keys1;
        slot = (int *)((char *)v + 0x2CC);
        for (i = 0; i < 4; i++, readKey2++, readKey1++, slot += 4) {
            saveControlBindingByName(*readKey1, *readKey2, v->soundId);
            loadControlBinding((char *)slot, (const char *)*readKey1, v->soundId);
        }
        loadControlBinding((char *)v + 0x6C, lbl_803321AC, v->soundId);
        loadControlBinding((char *)v + 0x7C, lbl_803321A0, v->soundId);
        loadControlBinding((char *)v + 0x18C, lbl_80332194, v->soundId);
        loadControlBinding((char *)v + 0x19C, lbl_80332184, v->soundId);
        loadControlBinding((char *)v + 0x8C, lbl_80332178, v->soundId);
        loadControlBinding((char *)v + 0x9C, lbl_8055A398, v->soundId);
        loadControlBinding((char *)v + 0xBC, lbl_80332168, v->soundId);
        loadControlBinding((char *)v + 0xCC, lbl_8033215C, v->soundId);
        loadControlBinding((char *)v + 0xDC, lbl_80332150, v->soundId);
        loadControlBinding((char *)v + 0xEC, lbl_80332144, v->soundId);
        loadControlBinding((char *)v + 0x24C, lbl_8055A390, v->soundId);
        loadControlBinding((char *)v + 0x25C, lbl_80332138, v->soundId);
        loadControlBinding((char *)v + 0x26C, lbl_8033212C, v->soundId);
        loadControlBinding((char *)v + 0x27C, lbl_8033211C, v->soundId);
        loadControlBinding((char *)v + 0xAC, lbl_8055A388, v->soundId);
        loadControlBinding((char *)v + 0xFC, lbl_8055A380, v->soundId);
        loadControlBinding((char *)v + 0x10C, lbl_80332110, v->soundId);
        loadControlBinding((char *)v + 0x15C, lbl_8055A378, v->soundId);
        loadControlBinding((char *)v + 0x13C, lbl_8055A370, v->soundId);
        loadControlBinding((char *)v + 0x14C, lbl_80332104, v->soundId);
        loadControlBinding((char *)v + 0x16C, lbl_8055A368, v->soundId);
        loadControlBinding((char *)v + 0x17C, lbl_8055A360, v->soundId);
        loadControlBinding((char *)v + 0x11C, lbl_8055A358, v->soundId);
        loadControlBinding((char *)v + 0x12C, lbl_8055A350, v->soundId);
        loadControlBinding((char *)v + 0x1AC, lbl_803320F8, v->soundId);
        loadControlBinding((char *)v + 0x1BC, lbl_803320EC, v->soundId);
        loadControlBinding((char *)v + 0x1CC, lbl_803320E0, v->soundId);
        loadControlBinding((char *)v + 0x28C, lbl_803320D4, v->soundId);
        loadControlBinding((char *)v + 0x29C, lbl_803320C8, v->soundId);
        loadControlBinding((char *)v + 0x2AC, lbl_803320BC, v->soundId);
        loadControlBinding((char *)v + 0x2BC, lbl_803320B0, v->soundId);
        LoadFloatOption(v->soundId, lbl_8033209C, &lbl_8055A330);
        LoadFloatOption(v->soundId, lbl_8033208C, &lbl_8055A334);
        LoadFloatOption(v->soundId, lbl_80332078, &lbl_8055A338);
        LoadFloatOption(v->soundId, lbl_80332064, &lbl_8055A33C);
        LoadFloatOption(v->soundId, lbl_80332050, &lbl_8055A340);
        LoadFloatOption(v->soundId, lbl_8033203C, &lbl_8055A344);
        v->flag341 = 0;
        LoadBoolOptionValue(v->soundId, lbl_80332030, (char *)v + 0x341);
        v->pad345[1] = 0;
        v->pad345[0] = 1;
        LoadBoolOptionValue(v->soundId, lbl_80332020, (char *)v + 0x346);
        LoadBoolOptionValue(v->soundId, lbl_80332008, (char *)v + 0x345);
        flag = 0;
        LoadBoolOptionValue(v->soundId, lbl_80331FFC, &flag);
        if (flag != 0) {
            Abend_Log(lbl_80331FF0);
            v->pad345[1] = 0;
            v->pad345[0] = 0;
        }
        findInputBindingByName(&v->slot[23], lbl_80331FE4);
        findInputBindingByName(&v->slot[24], lbl_80331FD8);
        findInputBindingByName(&v->slot[25], lbl_80331FCC);
        findInputBindingByName(&v->slot[26], lbl_80331FC0);
        findInputBindingByName(&v->slot[27], lbl_80331FB4);
        findInputBindingByName(&v->slot[28], lbl_80331FA8);
        findInputBindingByName(&v->slot[29], lbl_80331F9C);
        namedSlot = (int *)((char *)v + 0x1DC);
        for (j = 0; j < 6; j++, namedSlot += 4) {
            sprintf(name, lbl_80331F90, j + 1);
            loadControlBinding((char *)namedSlot, name, v->soundId);
        }
        loadControlBinding((char *)v + 0x23C, lbl_80331F80, v->soundId);
        {
            int head = v->axStackHead;
            v->slot[0].value = head;
            v->slot[1].value = head;
            v->slot[18].value = head;
            v->slot[19].value = head;
            v->slot[2].value = head;
            v->slot[3].value = head;
            v->slot[4].value = head;
            v->slot[7].value = head;
            v->slot[8].value = head;
            v->slot[5].value = head;
            v->slot[6].value = head;
            v->slot[9].value = head;
            v->slot[10].value = head;
            v->slot[13].value = head;
            v->slot[14].value = head;
            v->slot[15].value = head;
            v->slot[11].value = head;
            v->slot[12].value = head;
            v->slot[17].value = head;
            v->slot[30].value = head;
            v->slot[31].value = head;
            v->slot[32].value = head;
            v->slot[33].value = head;
            v->slot[16].value = head;
            v->slot[20].value = head;
            v->slot[21].value = head;
            v->slot[22].value = head;
            v->slot[34].value = head;
            v->slot[35].value = head;
            v->slot[36].value = head;
            v->slot[37].value = head;
            v->slot[38].value = head;
            v->slot[39].value = head;
            v->slot[40].value = head;
            v->slot[41].value = head;
            v->flag344 = 0;
            {
                char buf[96];
                if (copyPadStateRecord(buf, head) != 0 && ((*(int *)(buf + 0x50) & 0x10) != 0)) {
                    v->flag344 = 1;
                }
                v->flag344 = 1;
            }
        }
    }
}
#pragma pop
/* One of the sound-player slots a DriverInterface owns from 0x6C on;
 * clearDriverBinding resets one (its id and its "in use" byte), resetDriverBindings gives
 * each of them a name and the sound it plays. */
/* The same binding as struct Di718Slot at the top of this file: the layout was
 * written twice in this translation unit, so keep one and alias the tag. */
#define DriverInterfaceSlot Di718Slot

/* The same object as struct Di718 at the top of this file, where it is now
 * documented; alias the tag this half of the file was written with. */
#define DriverInterface Di718

/* The object is handled as a void * here; cast it to name its fields. */
#define DRIVER(p) ((struct DriverInterface *)(p))

/* The float at 0x30C on its own.  Reaching it as a member (rather than as an
 * array element of the whole object) is what lets the compiler reuse the
 * address the slot loops leave in a register. */
struct DriverInterface30C { u8 pad[0x30c]; f32 field; };

/* The float literals this unit keeps in .sdata2. */
#define F_ZERO gConstZero  /* 0.0f */
#define F_ONE gConstOne   /* 1.0f */
#define F_TENTH lbl_80561C8C /* 0.1f */

#pragma dont_inline clearDriverBinding
#pragma dont_inline setDriverInterfaceBaseVtable
extern void clearDriverBinding(void *, int);
extern void setDriverInterfaceBaseVtable(void **);
extern void *operatorNew(s32, const char *);
extern s32 isAlternateModeEnabled(void);
extern u8 lbl_80331E68[];
extern u8 lbl_80331E78[];
extern f32 lbl_80561C8C;
#pragma dont_inline clearDriverBinding
#pragma dont_inline setDriverInterfaceBaseVtable
#pragma scheduling invalid_target
/* Create the DriverInterface of driver index arg0 - once; the four of them
 * live in driverInterfaces[] - and return it, or 0 when the heap has no room.
 * The object itself only gets its identity, its sound id and zeroed player
 * slots here; resetDriverBindings is what names the slots and registers the sounds. */
/* Lazily allocate and initialize one driver's DriverInterface (cached in driverInterfaces[]), returning it or 0 if the heap is full. */ s32 getOrCreateDriverInterface(s32 arg0) {
    Unk8017Object **table;
    s32 entry_offset = arg0 * 4;
    void *slot_end;
    void *driver;
    void *slot;
    void *slot2;
    s32 zero;
    f32 zero_f, one_f, tenth_f;

    if ((table = driverInterfaces,
         *(Unk8017Object **)((u8 *)table + entry_offset)) == 0) {
        driver = operatorNew(sizeof(struct DriverInterface), (const char *)lbl_80331E68);
        if (driver != 0) {
            setDriverInterfaceBaseVtable(&DRIVER(driver)->vtable);
            DRIVER(driver)->vtable = lbl_80331E78;
            clearDriverBinding(&DRIVER(driver)->slot[0], 0);
            clearDriverBinding(&DRIVER(driver)->slot[1], 0);
            clearDriverBinding(&DRIVER(driver)->slot[2], 0);
            clearDriverBinding(&DRIVER(driver)->slot[3], 0);
            clearDriverBinding(&DRIVER(driver)->slot[4], 0);
            clearDriverBinding(&DRIVER(driver)->slot[5], 0);
            clearDriverBinding(&DRIVER(driver)->slot[6], 0);
            clearDriverBinding(&DRIVER(driver)->slot[7], 0);
            clearDriverBinding(&DRIVER(driver)->slot[8], 0);
            clearDriverBinding(&DRIVER(driver)->slot[9], 0);
            clearDriverBinding(&DRIVER(driver)->slot[10], 0);
            clearDriverBinding(&DRIVER(driver)->slot[11], 0);
            clearDriverBinding(&DRIVER(driver)->slot[12], 0);
            clearDriverBinding(&DRIVER(driver)->slot[13], 0);
            clearDriverBinding(&DRIVER(driver)->slot[14], 0);
            clearDriverBinding(&DRIVER(driver)->slot[15], 0);
            clearDriverBinding(&DRIVER(driver)->slot[16], 0);
            clearDriverBinding(&DRIVER(driver)->slot[17], 0);
            clearDriverBinding(&DRIVER(driver)->slot[18], 0);
            clearDriverBinding(&DRIVER(driver)->slot[19], 0);
            clearDriverBinding(&DRIVER(driver)->slot[20], 0);
            clearDriverBinding(&DRIVER(driver)->slot[21], 0);
            clearDriverBinding(&DRIVER(driver)->slot[22], 0);
            slot = (u8 *)driver + 0x1DC; /* slot[23] .. slot[28] */
            slot_end = (u8 *)driver + 0x23C;
            do {
                clearDriverBinding(slot, 0);
                slot = (u8 *)slot + 0x10;
            } while (slot < slot_end);
            clearDriverBinding(slot_end, 0);
            clearDriverBinding(&DRIVER(driver)->slot[30], 0);
            clearDriverBinding(&DRIVER(driver)->slot[31], 0);
            clearDriverBinding(&DRIVER(driver)->slot[32], 0);
            clearDriverBinding(&DRIVER(driver)->slot[33], 0);
            clearDriverBinding(&DRIVER(driver)->slot[34], 0);
            clearDriverBinding(&DRIVER(driver)->slot[35], 0);
            clearDriverBinding(&DRIVER(driver)->slot[36], 0);
            clearDriverBinding(&DRIVER(driver)->slot[37], 0);
            slot2 = (u8 *)driver + 0x2CC; /* slot[38] .. slot[41] */
            slot_end = (u8 *)driver + 0x30C;
            do {
                clearDriverBinding(slot2, 0);
                slot2 = (u8 *)slot2 + 0x10;
            } while (slot2 < slot_end);

            DRIVER(driver)->index = arg0;
            DRIVER(driver)->axStackHead = __AXGetStackHead_80137CFC(arg0);
            DRIVER(driver)->flag350 = 0;
            if (isAlternateModeEnabled() != 0)
                DRIVER(driver)->mode348 = 0x10;
            else
                DRIVER(driver)->mode348 = arg0 + 0xC;
            zero = 0;
            zero_f = F_ZERO;
            DRIVER(driver)->soundId =
                DRIVER(driver)->axStackHead + 8;
            one_f = F_ONE;
            {
                DRIVER(driver)->pad33C = zero_f;
                tenth_f = F_TENTH;
                DRIVER(driver)->flag5B = zero;
                DRIVER(driver)->flag5C = zero;
                DRIVER(driver)->flag5E = 1;
                DRIVER(driver)->pad60 = one_f;
                DRIVER(driver)->level2C[0] = zero_f;
                DRIVER(driver)->level2C[2] = one_f;
                DRIVER(driver)->level2C[1] = tenth_f;
                DRIVER(driver)->level2C[3] = tenth_f;
                DRIVER(driver)->level2C[5] = one_f;
                DRIVER(driver)->level2C[4] = tenth_f;
                DRIVER(driver)->level2C[6] = tenth_f;
                DRIVER(driver)->level2C[8] = one_f;
                DRIVER(driver)->level2C[7] = tenth_f;
                DRIVER(driver)->pad50[0] = zero;
                DRIVER(driver)->pad50[1] = zero;
                DRIVER(driver)->pad0C[0] = zero_f;
                DRIVER(driver)->pad0C[1] = zero_f;
                DRIVER(driver)->pad0C[2] = zero_f;
                DRIVER(driver)->pad0C[5] = zero_f;
                DRIVER(driver)->pad0C[3] = zero_f;
                DRIVER(driver)->pad0C[6] = zero_f;
                DRIVER(driver)->pad0C[4] = zero_f;
                DRIVER(driver)->pad0C[7] = zero_f;
                DRIVER(driver)->flag58 = zero;
                DRIVER(driver)->flag5D = zero;
                DRIVER(driver)->flag68 = zero;
                DRIVER(driver)->flag59 = zero;
                DRIVER(driver)->flag5A = zero;
                DRIVER(driver)->pad30C[2] = zero_f;
                DRIVER(driver)->pad30C[1] = zero_f;
                ((struct DriverInterface30C *)driver)->field = zero_f;
                DRIVER(driver)->pad30C[5] = zero_f;
                DRIVER(driver)->pad30C[4] = zero_f;
                DRIVER(driver)->pad30C[3] = zero_f;
                DRIVER(driver)->pad30C[7] = zero_f;
                DRIVER(driver)->pad30C[6] = zero_f;
                DRIVER(driver)->pad30C[8] = zero_f;
                DRIVER(driver)->flag338 = zero;
                DRIVER(driver)->flag340 = zero;
                DRIVER(driver)->flag341 = zero;
                DRIVER(driver)->flag342 = zero;
                DRIVER(driver)->flag343 = zero;
                DRIVER(driver)->flag344 = zero;
                ((void (*)(void *, f32, f32))resetDriverBindings)(driver, one_f, zero_f);
            }
        }
        *(Unk8017Object **)((u8 *)table + entry_offset) = driver;
    }
    return (s32)*(Unk8017Object **)((u8 *)table + entry_offset);
}
/* CodeWarrior scalar deleting-destructor helper: free `object` via operator delete when `deleteFlag` is positive, then return the pointer. */
int deleteObjectWithFlag(int object, int deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Reset a driver-interface sound slot: assign its value/id and clear its in-use flag. */ void clearDriverBinding(void *binding, int id) {
    /* Reset a driver-interface sound slot: assign its value/id and clear its in-use flag. */
    ((struct DriverInterfaceSlot *)binding)->value = id;
    ((struct DriverInterfaceSlot *)binding)->inUse = 0;
}

extern void lbl_80331EFC(void);
#define s_baseDriverVTable lbl_80331EFC
/* Base DriverInterface constructor: store the address of the all-null base vtable
   in *vtableSlot; getOrCreateDriverInterface then overrides it with the live vtable
   lbl_80331E78. */
void setDriverInterfaceBaseVtable(void **vtableSlot) {
    *vtableSlot = (void *)&s_baseDriverVTable;
}
#undef s_baseDriverVTable

/* No-op virtual method of the DriverInterface base class: base vtable
 * lbl_80331EFC slot +0x74, a no-op default like the neighbouring stubs at
 * slots +0x78 (driverInterfaceBaseNoopVirtual) and +0x7C (noopStub80181440), just after the
 * deleting destructor at +0x70. The live vtable lbl_80331E78 has no such
 * slot, so this base implementation is never dispatched on a constructed
 * DriverInterface. */
/* No-op virtual method of the DriverInterface base vtable lbl_80331EFC (slot +0x74); never dispatched on a constructed DriverInterface. */ void noopStub80181438(void) {

}

/* Empty virtual method of the DriverInterface base class: base vtable
 * lbl_80331EFC slot +0x78, a no-op default like the neighbouring stubs at
 * slots +0x74 (noopStub80181438) and +0x7C (noopStub80181440), just before the deleting
 * destructor at +0x80. The live vtable lbl_80331E78 has no such slot, so this
 * base implementation is never dispatched on a constructed DriverInterface. */
/* Empty no-op virtual of the DriverInterface base vtable lbl_80331EFC (slot +0x78); never dispatched on a constructed DriverInterface. */ void driverInterfaceBaseNoopVirtual(void) {

}

/* No-op stub (empty function). */
/* Empty virtual method of the base DriverInterface: slot +0x7C of the all-null base vtable lbl_80331EFC, a no-op default next to the stubs at +0x74 and +0x78 and before the deleting destructor at +0x80. */ void noopStub80181440(void) {
}

/* Return the driver's sound id (soundId at +0x34C), derived from its AX stack head. */
/* Return the driver interface's sound id (soundId at +0x34C, derived from its AX stack head). */ int getDriverSoundId(void *driver) { return DRIVER(driver)->soundId; }

/* Return the driver's mode (mode348 at +0x348): 0x10, or the driver index + 0xC. */
/* Return the driver's mode (mode348 at +0x348): 0x10, or the driver index + 0xC. */ int getDriverMode(void *driver) { return DRIVER(driver)->mode348; }

void GXInitLightAttnA_80181454(void *light, float a, float b, float c) {
    /* Set the three diffuse-attenuation coefficients a/b/c of the light object. */
    *(float *)((char *)light + 0x30C) = a;
    *(float *)((char *)light + 0x310) = b;
    *(float *)((char *)light + 0x314) = c;
}

void GXInitLightAttnK_80181464(void *light, float a, float b, float c) {
    /* Set the three specular-attenuation coefficients a/b/c of the light object. */
    *(float *)((char *)light + 0x318) = a;
    *(float *)((char *)light + 0x31C) = b;
    *(float *)((char *)light + 0x320) = c;
}

/* Store the two rumble floats at obj+0x324/+0x328, later read by updateRumbleParameters. */ void setRumbleAxisValues(void *obj, float x, float y) {
    /* Set the two rumble-parameter floats at +0x324/+0x328 (read by updateRumbleParameters). */
    *(float *)((char *)obj + 0x324) = x;
    *(float *)((char *)obj + 0x328) = y;
}

/* Update the running minimum at +0x50 with value, always recording the latest value at +0x54. */
/* Records value at +0x54 and keeps the running minimum at +0x50 (read back by getRunningMinimum). */ void updateRunningMinimum(void *tracker, int value) {
 int minSoFar=*(int *)((char *)tracker+0x50);
 *(int *)((char *)tracker+0x54)=value;
 if(minSoFar>value) *(int *)((char *)tracker+0x50)=value;
}

#pragma push
#pragma cplusplus on
#pragma processor 750
#pragma paired_single off
#pragma scheduling invalid_target
/** Steering value for the physics driver (DriverInterface vtable slot f1, +0xC of
 *  the live vtable lbl_80331E78): blends CTRL_STEER (driver+0xC) with the decaying
 *  steer2 assist axis CTRL_STEER2 (driver+0x10) - the sum is capped at 1.0 and,
 *  past steer = 1.0, may only pull the value down, with min(steer, -1.0) as the
 *  floor - and returns the raw CTRL_STEER when isSteeringActive() (vtable slot f21,
 *  +0x5C) reports a real steering binding or the game_pad ramp option in use. */
extern "C" float getDriverSteeringValue(void *driver) {
    /* Layout of the DriverInterface vtable (lbl_80331E78): this function only
     * reaches slot 21; slots 0..20 exist so the call indexes +0x5C. */
    class DriverVTable {
    public:
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
        virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
        virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
        virtual void f20(); virtual int isSteeringActive();
    };
    float shaped;
    float lowerBound;
    shaped = *(float *)((char *)driver + 0xC);
    shaped = (shaped > 1.0f) ? shaped : 1.0f;
    lowerBound = *(float *)((char *)driver + 0xC);
    lowerBound = (lowerBound < -1.0f) ? lowerBound : -1.0f;
    shaped = (shaped < (*(float *)((char *)driver + 0xC) + *(float *)((char *)driver + 0x10))) ? shaped : (*(float *)((char *)driver + 0xC) + *(float *)((char *)driver + 0x10));
    shaped = (shaped > lowerBound) ? shaped : lowerBound;
    if (((DriverVTable *)driver)->isSteeringActive() != 0) {
        shaped = *(float *)((char *)driver + 0xC);
    }
    return shaped;
}
#pragma pop
/* Return the sum of the two driver stats at +0x20 and +0x24, capped at 1.0. */
/* Return the sum of the driver stats at +0x20 and +0x24, capped at 1.0. */ float getDriverStatSumCapped(void *driver) {
#define MAX_STAT gConstOne
    float sum = *(float *)((char *)driver + 0x20) + *(float *)((char *)driver + 0x24);
    if (sum < MAX_STAT) return sum;
    return MAX_STAT;
#undef MAX_STAT
}

/* Return the sum of the two driver stats at +0x14 and +0x18, capped at 1.0. */
/* Return the sum of the two driver stats at +0x14 and +0x18, capped at 1.0. */ float getDriverStatSum(void *driver) {
#define MAX_STAT gConstOne
    float sum = *(float *)((char *)driver + 0x14) + *(float *)((char *)driver + 0x18);
    if (sum < MAX_STAT) return sum;
    return MAX_STAT;
#undef MAX_STAT
}

extern void centerControllerSteering(void);
extern float lbl_80561C98;
extern float lbl_80561C9C;
/* Normalize the stat at +0x1C as (1.1 - 1.2 * value), then clamp to [0,1]
 * (gConstZero = 0.0f, gConstOne = 1.0f). */
/* Convert the driver stat at +0x1C to a 0..1 factor as (1.1 - 1.2 * value), clamped (gConstZero = 0.0f, gConstOne = 1.0f). */ float driverStatToUnitFactor(void *driver) {
    float scaled = lbl_80561C98 - lbl_80561C9C * *(float *)((char *)driver + 0x1C);
    float clamped = gConstZero;
    clamped = clamped > scaled ? clamped : scaled;
    if (gConstOne < clamped) return gConstOne;
    return clamped;
}

/* Return the float driver stat stored at offset 0x28 of the driver stat block. */
float getDriverStat28(void *driver) {
    return *(float *)((char *)driver + 0x28);
}

/* Read the running minimum at +0x50 of a min-tracker object (kept by updateRunningMinimum, reset by setRunningMinimum). */
int getRunningMinimum(void *tracker) {
    return *(int *)((char *)tracker + 0x50);
}

/* Store a new running minimum at +0x50 of a min-tracker object (read back by getRunningMinimum). */
void setRunningMinimum(void *tracker, int minValue) {
    typedef struct { char pad[0x50]; int minValue; } MinTracker;
    ((MinTracker *)tracker)->minValue = minValue;
}

/* Clamp a requested level to [0,1] and store it in the driver's field at +0x20. */
void setDriverStatClamped(void *driver, float level) {
    float clamped = gConstOne < level ? gConstOne : level;
    clamped = clamped > gConstZero ? clamped : gConstZero;
    *(float *)((char *)driver + 0x20) = clamped;
}

extern int inputPressedOnce(void *);
extern void queueInputEvent(int, int, int);
/* Poll this input object's four button slots (+0x25C, +0x26C, +0x27C, +0x24C) and its four extra slots (+0x2CC), queueing one event per newly pressed input through queueInputEvent with the object id at +0x4. */ void pollInputEvents(void *input) {
    /* Poll input/state slots on this object and queue events through queueInputEvent
     * (using the id at +0x4) when inputPressedOnce reports a triggered edge. */
    char *slot;
    int slotIndex;
    if (inputPressedOnce((char *)input + 0x25c)) queueInputEvent(*(int *)((char *)input + 4), 2, 0);
    if (inputPressedOnce((char *)input + 0x26c)) queueInputEvent(*(int *)((char *)input + 4), 1, 0);
    if (inputPressedOnce((char *)input + 0x27c)) queueInputEvent(*(int *)((char *)input + 4), 3, 0);
    if (inputPressedOnce((char *)input + 0x24c)) queueInputEvent(*(int *)((char *)input + 4), 0, 0);
    for (slot = (char *)input + 0x2cc, slotIndex = 0; slotIndex < 4; slotIndex++, slot += 0x10) {
        if (inputPressedOnce(slot)) {
            queueInputEvent(*(int *)((char *)input + 4), 4, slotIndex);
            break;
        }
    }
}

/* Store the control flag at +0x350; when it is cleared, recenter the steering
 * of the (non-negative) axis index kept at +0x8. */
/* Store the control flag at +0x350; when it is cleared, recenter the steering of the (non-negative) pad index at +0x8. */ void setControlFlagAndCenterSteering(void *self, int flag) {
    int axStackHead;
    *(unsigned char *)((char *)self + 0x350) = flag;
    if (flag != 0) return;
    axStackHead = *(int *)((char *)self + 8);
    if (axStackHead < 0) return;
    ((void (*)(int))centerControllerSteering)(axStackHead);
}

/* Stop the sound/event on a slot when it is valid and its owner is not type 0x11. */
/* Sample this input's pad tilt history (pad index at +0x8) when the index is valid and the owning camera (index at +0x4) is not in mode 0x11. */ void updateTiltHistoryForPad(void *input) {
    if (*(int *)((char *)input + 8) >= 0 && getCameraMode(*(int *)((char *)input + 4)) != 0x11) {
        RjoyUpdateTiltHistory(*(int *)((char *)input + 8));
    }
}

/* Return the horn flag byte (flag58) of a DriverInterface object. */
int getHornFlag(void *driver) {
    return ((struct Di718 *)driver)->flag58;
}

/* Return the throttle-pressed rising-edge flag at +0x5D of a DriverInterface object. */
int getThrottlePressedFlag(void *driver) {
    return ((struct Di718 *)driver)->flag5D;
}

/* Return the airlift flag byte at +0x68 of a DriverInterface object. */
int getAirliftFlag(void *driver) {
    return ((struct Di718 *)driver)->flag68;
}

/* Return this driver's reverse flag (Di718 offset 0x5A). */
int getDriverReverseFlag(void *driver) {
    return ((struct Di718 *)driver)->flag5A;
}

/* Return the driver interface's "help" control flag (offset 0x5B). */
unsigned char getHelpFlag(void *object) { return ((struct Di718 *)object)->flag5B; }

/* Return the driver's slew-limited camera look axis (pad30C[8] at +0x32C). */
float getDriverCameraLookAxis(void *driver) { return DRIVER(driver)->pad30C[8]; }

/* Return the driver's float value at +0x330, just past the pad30C history block. */
/* Return the driver's camera look pitch at +0x330 (written from the pitch-down binding in updateDriverControls). */ float getDriverLookPitch(void *driver) { return *(float *)((char *)driver + 0x330); }

/* Return the driver's roll axis (pad330[4] at +0x334, set from the roll-right binding). */
float getDriverRollAxis(void *driver) { return *(float *)((char *)driver + 0x334); }

/* Return the driver's look-back flag (+0x338): set while the look-back or
 * mirror-control binding is held (updateDriverControls fills it each frame). */
unsigned char isDriverLookingBack(void *driver) { return DRIVER(driver)->flag338; }

/* Returns 1 if the driver's braking input is active: the game_pad ramp option
 * (flag340 at +0x340) is set, or the braking binding (slot[3] at +0x9C) is a
 * supported control type. */
int isBrakingActive(void *driver) {
    struct Di718 *d = (struct Di718 *)driver;
    int isActive = 0;

    if (d->flag340 || isSupportedBindingType(&d->slot[3]) != 0) {
        isActive = 1;
    }

    return isActive;
}

/* Returns 1 if the driver's throttle is active: the game_pad ramp option
 * (flag340) is set, or the throttle binding (slot[BIND_THROTTLE] at +0x8C)
 * is a supported control type. */
int isThrottleActive(void *driver) {
    struct Di718 *d = (struct Di718 *)driver;
    int isActive = 0;

    if (d->flag340 != 0 || isSupportedBindingType(&d->slot[BIND_THROTTLE]) != 0) {
        isActive = 1;
    }

    return isActive;
}

/* Return the driver interface's analog-steering flag (offset 0x344, controller status bit 0x10):
   when set, steering always uses the analog response curve instead of the digital path. */
unsigned char getAnalogSteeringFlag(void *object) { return ((struct Di718 *)object)->flag344; }
extern int isPhysicsReady(void);
extern int isReplayMode(void);
extern int isDebugModeEnabled(void);
extern void RjoySetRumbleLevel(int, float, float);
extern void rjoySetRumbleParamsNoop(int, float, float, float);
extern void rjoySetAudioParamsNoop(int, float, float, float);
extern float lbl_8055A334;
extern float gSteerSmoothing;
