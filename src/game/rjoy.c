// rjoy — WPAD joystick layer ("rjoy: waiting for WPAD to shut down").
// Recovered TU window 0x802E77B8..0x802E86CC (see docs/attribution_analysis.md).
// Static-init thunk registerStaticDtorRecord80560000 (+ .ctors slot 0x802ED618) remains in
// auto/text_802E86CC_.c pending a promotion pass.
extern void SpuSpeakerConnectThunk(int, int);
extern int lbl_80507268[];
extern unsigned char lbl_80505978[];
/* rjoy globals, named in comments because this project cannot rename game symbols:
 * lbl_80507268 - WPAD sampling callbacks saved per controller channel on init
 *                (restored on shutdown), chained to by our own callback.
 * lbl_80505978 - Wiimote/controller state table, 0x638 bytes per controller. */
#define gPrevSamplingCallbacks lbl_80507268
#define gWiimoteStateTable     lbl_80505978
#define gControllerDevices     lbl_80507278 /* WPAD device type per channel (WPADProbe out) */
#define gLastLoggedStatus      lbl_8055D230 /* last status byte logged per channel */
#define gHomeMenuWasActive     lbl_80560009 /* HomeMenu_active at the previous poll */
#define gLastPollTime          lbl_80560010 /* timestamp of the previous poll, ms */
#define gPollCount             lbl_80560014 /* number of polls completed */
#define gStatusStrings         lbl_8034D898 /* rodata string base for rjoy status logs */
#define gMsgWaitShutdown       lbl_8034D908 /* "rjoy: waiting for WPAD to shut down" */
#define gMsgShutdownDone       lbl_8034D8E8 /* "rjoy: WPAD has shut itself down" */
#define WPAD_ERR_NONE          0
#define WPAD_ERR_NO_CONTROLLER (-1)
// split_file divides it into the game's real files (file_status shows its range).

extern float lbl_80565160, lbl_80565164, lbl_80565168, lbl_8056516C;
extern float lbl_80565170, lbl_80565174, lbl_80565178;
extern int lbl_8055D208, lbl_8055D210, lbl_8055D218, lbl_8055D220;
__declspec(section ".rodata") extern int lbl_8034D898;
__declspec(section ".rodata") extern int lbl_8034D8A8;
extern int setHeapPendingSize(int);
extern int selectHeapRing(void);
extern int taggedMemAlloc(void *, int);
extern int gWpadAllocHandles[];
extern int wpadAllocTag;
extern int gWpadAllocCount;
extern unsigned char gRjoyMotorEnabled;
extern char ConfigGetWpadMotorMode(void);
  void RjoySetRumbleLevel(int, float, float);
/* Stub for the rjoy input-filter predicate (called with a controller channel):
   always returns 0, so this filter path never marks input as filtered. */
/* Input-filter predicate (called with a controller channel): always returns 0 in this build, so no input is ever treated as filtered. */ int rjoyIsInputFiltered(void) { return 0; }

#pragma push
#pragma dont_inline on
/* Map a controller/WPAD status code to its human-readable label for the rjoy status-change debug log. */
/* Return the human-readable label for a controller/WPAD status code, used by the rjoy status-change debug log. */ void *RjoyStatusName(int statusCode) {
    switch (statusCode) {
    case 0:
        return &lbl_8055D208; /* "NONE" */
    case -1:
        return &lbl_8034D898; /* "NO_CONTROLLER" */
    case -2:
        return &lbl_8055D210; /* "BUSY" */
    case -3:
        return &lbl_8034D8A8; /* "TRANSFER" */
    case -4:
        return &lbl_8055D218; /* "INVALID" */
    default:
        return &lbl_8055D220; /* "???" */
    }
}
#pragma pop

  #pragma push
 #pragma scheduling invalid_target
/* Dead-zone response: rescale an axis value past its dead zone into +/-1.5,
 * saturating a non-negative value to [0.0, 1.5] and a negative one to [-1.5, 0.0]. */
/* Dead-zone response: rescale an axis past its dead zone into +/-1.5, saturating positive values to [0, 1.5] and negative ones to [-1.5, 0]. */ float RjoyDeadZoneResponse(float value, float deadZone) {
#define RJOY_ZERO       lbl_80565164 /* 0.0f: clamp midpoint and input threshold */
#define RJOY_ONE        lbl_80565160 /* 1.0f: scale numerator */
#define RJOY_MAX        lbl_80565168 /* 1.5f: positive output ceiling */
#define RJOY_MIN        lbl_8056516C /* -1.5f: negative output floor */
    float threshold = RJOY_ZERO;
    float scale = RJOY_ONE / (RJOY_ONE - deadZone);
    if (value >= threshold) {
        float result = RJOY_MAX;
        float scaled = scale * (value - deadZone);
        if (result < scaled) { result = result; } else { result = scaled; }
        if (result > RJOY_ZERO) { result = result; } else { result = RJOY_ZERO; }
        return result;
    } else {
        float scaled = scale * (value + deadZone);
        if (threshold < scaled) { threshold = threshold; } else { threshold = scaled; }
        if (threshold > RJOY_MIN) { threshold = threshold; } else { threshold = RJOY_MIN; }
        threshold = threshold;
        return threshold;
    }
#undef RJOY_MIN
#undef RJOY_MAX
#undef RJOY_ONE
#undef RJOY_ZERO
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
#pragma processor 750
/* Shapes one Wii Remote tilt/stick axis into the steering value convertControllerInput stores
 * in its input record: the dead-zone response RjoyDeadZoneResponse() is sampled twice, with
 * the axis pushed RJOY_KNEE toward and away from zero, and the two samples averaged,
 * which rounds that response's hard dead-zone corner into a soft knee. The result is
 * then blended toward the squared response v*|v| by RJOY_CURVE_AMOUNT, which is
 * 0.0f, so the output stays linear. */
/* Shapes a Wii Remote tilt axis into rjoy's steering angle: averages two dead-zone samples at axis +/- knee to soften the dead-zone corner, then blends toward a squared response by a curve-amount factor that is currently 0 (linear output). */ float RjoyShapeSteeringAxis(float axis) {
#define RJOY_KNEE         lbl_80565174 /* 0.05f: how far each sample is shifted */
#define RJOY_DEAD_ZONE    lbl_80565178 /* 0.1f: dead zone RjoyDeadZoneResponse rescales past */
#define RJOY_HALF         lbl_80565170 /* 0.5f: weight of the two samples */
#define RJOY_CURVE_AMOUNT lbl_80565164 /* 0.0f: 0 = linear, 1 = v*|v| */
    float highSample = RjoyDeadZoneResponse(RJOY_KNEE + axis, RJOY_DEAD_ZONE);
    float lowSample = RjoyDeadZoneResponse(axis - RJOY_KNEE, RJOY_DEAD_ZONE);
    float shapedAxis = RJOY_HALF * (lowSample + highSample);
    float curveDelta = shapedAxis * (float)__fabs(shapedAxis) - shapedAxis;
    return shapedAxis + RJOY_CURVE_AMOUNT * curveDelta;
#undef RJOY_KNEE
#undef RJOY_DEAD_ZONE
#undef RJOY_HALF
#undef RJOY_CURVE_AMOUNT
}
#pragma scheduling invalid_target
void RjoyUpdateRumble(int arg0) {
    extern int WPADControlMotor(int, int);
    extern int isDvdDriveActive(void);
    extern int KERNEL_GetTimeMs(void);
    extern unsigned char lbl_80505978[];
    extern unsigned char gRjoyMotorEnabled;
    unsigned char *p;
    int player = arg0;
    int time;
    int motor;
    int value;
    int cmd;
    p = lbl_80505978 + player * 0x638;
    time = KERNEL_GetTimeMs();
    motor = isDvdDriveActive();
    if (*(unsigned short *)(p + 0xB0) < 0x5000) {
        if (time - *(int *)(p + 0xBC) > 0x3E8)
            *(int *)(p + 0xB8) = time;
    } else {
        *(int *)(p + 0xBC) = time;
        if (time - *(int *)(p + 0xB8) > 0x1388)
            motor = 1;
    }
    if (gRjoyMotorEnabled == 0)
        motor = 1;
    if (motor == 0) {
        value = *(int *)(p + 0xB4) + *(unsigned short *)(p + 0xB0);
        *(int *)(p + 0xB4) = value;
        cmd = (value >= 0x8000);
        if (cmd != 0)
            *(int *)(p + 0xB4) = *(int *)(p + 0xB4) - 0x10000;
    } else {
        *(int *)(p + 0xB4) = cmd = 0;
    }
    WPADControlMotor(player, cmd);
}
extern int setHeapPendingSize(int);
extern int selectHeapRing(void);
extern int taggedMemAlloc(void *, int);
extern int gWpadAllocHandles[];
extern int wpadAllocTag;
extern int gWpadAllocCount;
#pragma scheduling invalid_target
/* WPAD/WUD allocator callback: request 0x80-byte alignment, select the heap
 * ring, then allocate a `size`-byte block tagged "wpad" and append its handle
 * to gWpadAllocHandles (the block is also left in r3 as the callback result). */
void wpadAlloc(int size) {
    int block;
    setHeapPendingSize(0x80);
    selectHeapRing();
    block = taggedMemAlloc(&wpadAllocTag, size);
    gWpadAllocHandles[gWpadAllocCount++] = block;
}
#pragma scheduling on
extern float lbl_805651A0, lbl_805651A4;
extern int WPADTeardown(void), wpadStopOnce(void), wudGetStatusThunk(void);
extern int clearHeapVerboseFlag(void);
extern int Abend_Log(const char *, ...);
__declspec(section ".rodata") extern int lbl_8034D8B4, lbl_8034D8E8;
extern int gWpadAllocHandles[], gWpadAllocCount;
extern int freeRingAllocBlock(int, int *);
#pragma push
#pragma scheduling invalid_target
/* Callback on Wpad device disconnect: swap-removes `handle` from the
 * connected-device array (last element fills the gap), frees it via
 * freeRingAllocBlock, and always returns 1. */
int wpadFree(unsigned int handle) {
    int matchIndex;
    int *cursor;
    int index;
    int lastValue;
    for (matchIndex = -1, cursor = gWpadAllocHandles, index = 0; index < gWpadAllocCount; cursor++, index++)
        if ((unsigned int)*cursor == handle) matchIndex = index;
    gWpadAllocCount--;
    lastValue = gWpadAllocHandles[gWpadAllocCount];
    gWpadAllocHandles[matchIndex] = lastValue;
    ((void (*)(unsigned int, int))freeRingAllocBlock)(handle, lastValue);
    return 1;
}
#pragma pop
/* Reset callback: on a reset event, clear the save-state flag, shut WPAD down, and wait for the shutdown to complete. */ int handleResetEvent(int eventType, int shutdownMode) {
    /* On event type 1, trigger a WPAD shutdown/reconnect sequence and wait until the shutdown completes. */
    if (eventType == 1) {
        clearHeapVerboseFlag();
        if (shutdownMode != 2) {
            wpadStopOnce();
        } else {
            WPADTeardown();
        }
        ((void (*)(const char *, ...))Abend_Log)((const char *)&lbl_8034D8B4);
        while (wudGetStatusThunk() == 4)
            ;
        ((void (*)(const char *, ...))Abend_Log)((const char *)&lbl_8034D8E8);
    }
    return 0;
}

/* WPAD sampling callback: forward the sample to the previously installed callback,
 * set the channel's sample-ready flag, then notify the sound connect callback. */
/* rjoy's WPAD sampling callback: chain to the channel's previous sampling callback, set the controller's sample-ready flag (+0xC4) from the status, then notify the SPU speaker connect thunk. */ void rjoySamplingCallback(int chan, int status) {
    register int channel = chan;
    int result = status;
    unsigned char *record;

    if (0 > channel) {
        goto done;
    }
    if (channel < 4) {
        goto dispatch;
    }
done:
    return;
dispatch:
    if (gPrevSamplingCallbacks[channel] != 0) {
        ((void (*)(int, int))gPrevSamplingCallbacks[channel])(channel, result);
    }
    record = gWiimoteStateTable + channel * 0x638;
    if (result == WPAD_ERR_NO_CONTROLLER) {
        record[0xC4] = 0;
    } else if (result == WPAD_ERR_NONE) {
        record[0xC4] = 1;
    }
    SpuSpeakerConnectThunk(channel, result);
}

#pragma push
#pragma scheduling invalid_target
/* Completion callback for the WPAD command queued by WPADiRequestStatusAsync: clear the controller's pending-command flag at state record +0x631 once the command finishes. */ void rjoyWpadCommandDone(int channel) {
    extern unsigned char lbl_80505978[];

    /* Clear the per-channel flag at +0x631 of this rjoy player record. */
    if (channel < 0)
        return;
    if (channel >= 4)
        return;
    *((unsigned char *)&lbl_80505978 + channel * 0x638 + 0x631) = channel - channel;
}
#pragma pop
void RjoyUpdateMotorEnabled(void) {
    /* Cache the WPAD rumble-motor setting from config into rjoy's motor-enabled flag. */
    gRjoyMotorEnabled = ConfigGetWpadMotorMode();
}

extern void wpadInstallMemCallbacks();
extern int fn_800569D0(void);
extern void KPADInit(void);
extern int KERNEL_AddResetCallback(int, int);
extern int sJoyResetName;
#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
/* Initialize rjoy's WPAD/KPAD input: install the wpad heap allocator callbacks,
 * init KPAD and wait until WPAD reports ready (status 3), save each channel's prior
 * sampling callback in gPrevSamplingCallbacks while installing rjoy's own, register
 * the "Joy" reset handler, cache the rumble setting, and set the home-menu-active flag. */
void RjoyInit(void) {
    extern unsigned char lbl_80560009;
    int *callbackSlot;
    int previousCallback;
    int controllerIndex;

    wpadInstallMemCallbacks(&wpadAlloc, &wpadFree);
    fn_800569D0();
    KPADInit();
    do {
    } while (wudGetStatusThunk() != 3);
    callbackSlot = gPrevSamplingCallbacks;
    controllerIndex = 0;
    do {
        previousCallback = WPADSetSamplingCallback(controllerIndex, (int)rjoySamplingCallback);
        controllerIndex += 1;
        *callbackSlot = previousCallback;
        callbackSlot += 1;
    } while (controllerIndex < 4);
    KERNEL_AddResetCallback((int)handleResetEvent, (int)&sJoyResetName);
    RjoyUpdateMotorEnabled();
    gHomeMenuWasActive = 1;
}
#pragma pop
extern int WPADSetSamplingCallback(int, int);
extern int WPADiCloseChannel(int);
extern int WPADTeardown(void);
extern int wudGetStatusThunk(void);
extern char lbl_8034D908[];
extern int lbl_8034D8E8;
extern int lbl_80507268[], gWpadAllocHandles[], gWpadAllocCount;
#pragma scheduling invalid_target
/* Shut WPAD down: restore the per-channel sampling callbacks saved at init, close
   all four channels, tear the driver down, wait for the shutdown to finish, then
   free every WPAD heap block still outstanding. */
void RjoyShutdown(void) {
    int *samplingCallbacks;
    int controllerIndex;
    int closeChannel;
    int handleCount;
    int *controllerHandles;

    samplingCallbacks = gPrevSamplingCallbacks;
    controllerIndex = 0;
    do {
        WPADSetSamplingCallback(controllerIndex, *samplingCallbacks);
        controllerIndex++;
        samplingCallbacks++;
    } while (controllerIndex < 4);

    closeChannel = 0;
    do {
        WPADiCloseChannel(closeChannel);
        closeChannel++;
    } while (closeChannel < 4);

    WPADTeardown();
    Abend_Log((const char *)gMsgWaitShutdown);
    while (wudGetStatusThunk() == 4) {
    }
    Abend_Log((const char *)&gMsgShutdownDone);

    controllerHandles = gWpadAllocHandles;
    handleCount = 0;
    while (handleCount < gWpadAllocCount) {
        ((int (*)(int))freeRingAllocBlock)(*controllerHandles);
        controllerHandles++;
        handleCount++;
    }
    gWpadAllocCount = 0;
}
extern double atan2Thunk(float, float);
extern float RjoyShapeSteeringAxis(float);
extern float lbl_80565160, lbl_8056517C, lbl_80565180, lbl_80565184, lbl_80565188;
extern float lbl_8056518C, lbl_80565190, lbl_80565194, lbl_80565198;
#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma dont_inline on
#pragma paired off
#pragma paired_single off
/* Converts one controller's raw sample (held buttons and accelerometer at record + 0xC8)
 * into the record's derived driving fields: a compass heading from atan2 of the
 * accelerometer wrapped to +/-pi, the dead-zone-shaped steering angle and tilt clamped
 * to [-1, 1], the remapped button mask and button bytes, and the accelerometer's
 * scaled direction vector. */
void convertControllerInput(void *recordPtr, void * __restrict rawInput)
{
  typedef struct 
  {
    float x;
    float y;
    float z;
  } Vec;
  typedef struct 
  {
    unsigned int hold;
    unsigned int trig;
    unsigned int release;
    Vec acc;
    float accValue;
  } Input;
  typedef struct 
  {
    unsigned char pad0[4];
    float angle;
    float tilt;
    unsigned char pad0C[0x18];
    signed char buttons[8];
    unsigned char pad2C[0x18];
    int buttonMask;
    int config0;
    int config1;
    unsigned char pad50[4];
    int flags;
    float x;
    float y;
    float z;
    signed char valid;
    unsigned char pad65[7];
    float heading;
    unsigned char pad70[0x5B4];
    int sound;
  } Record;
  float tiltClamp;
  Record *record = (Record *) recordPtr;
  Input *input = (Input *) rawInput;
  register unsigned int heldButtons = input->hold;
  float calc;
  float tiltCalc;
  float steeringInput;
  float wrappedHeading;
  float ax;
  float ay;
  float vectorX;
  float vectorY;
  float vectorZ;
  double headingDouble;
  int mask;
  record->valid = record->sound != 0;
  record->config0 = 0x800F;
  record->config1 = 0xFF;
  mask = 0;
  record->flags |= 0x10;
  if (heldButtons & 2)
  {
    mask |= 1;
  }
  if (heldButtons & 1)
  {
    mask |= 4;
  }
  if (heldButtons & 8)
  {
    mask |= 8;
  }
  if (heldButtons & 4)
  {
    mask |= 2;
  }
  ay = *((volatile float *) (&input->acc.y));
  ax = *((volatile float *) (&input->acc.x));
  record->buttonMask = mask;
  calc = -((float) atan2Thunk(ax, -ay));
  record->heading = calc;
  headingDouble = calc;
  wrappedHeading = (float) headingDouble;
  if (wrappedHeading > 3.1415927f)
  {
    wrappedHeading -= 6.2831855f;
  }
  else if (wrappedHeading < -3.1415927f)
  {
    wrappedHeading += 6.2831855f;
  }
  steeringInput = 1.0f;
  calc = -2.0f * input->acc.z;
  if (steeringInput < calc) { steeringInput = steeringInput; } else { steeringInput = calc; }
  if (steeringInput > -1.0f) { steeringInput = steeringInput; } else { steeringInput = -1.0f; }
  record->angle = RjoyShapeSteeringAxis(steeringInput);
  tiltCalc = 0.16666667f * ((-8.0f * wrappedHeading) / 3.1415927f);
  tiltClamp = 1.0f;
  if (tiltClamp < tiltCalc) { tiltClamp = tiltClamp; } else { tiltClamp = tiltCalc; }
  if (tiltClamp > -1.0f) { tiltClamp = tiltClamp; } else { tiltClamp = -1.0f; }
  {
    float scale = lbl_80565198;
    vectorX = scale * (-input->acc.z);
    vectorY = scale * input->acc.y;
    vectorZ = scale * (-input->acc.x);
  }
  record->tilt = tiltClamp;
  record->buttons[1] = (heldButtons >> 9) & 1;
  record->buttons[0] = (heldButtons >> 8) & 1;
  record->buttons[4] = (heldButtons >> 11) & 1;
  record->buttons[2] = (heldButtons >> 10) & 1;
  record->buttons[7] = (heldButtons >> 4) & 1;
  record->buttons[3] = (heldButtons >> 12) & 1;
  record->buttons[5] = (heldButtons >> 15) & 1;
  record->flags |= 0x20;
  record->x = vectorX;
  record->y = vectorY;
  record->z = vectorZ;
}

extern int KPADRead(int, void *, int);
extern int WPADProbe(int, int *);
extern void WPADiClearQueue(int);
extern void WPADiDisableRecalibration(int);
extern unsigned char WPADGetDeviceHandle(int);
extern int WPADiRequestStatusAsync(int, int, void *);
extern int HomeMenu_isActive(void);
extern void HomeMenu_processRequest(void);
extern void HomeMenu_request(void);
extern void KERNEL_Reset(int);
extern void rjoyWpadCommandDone(int);
extern void *memset(void *, int, unsigned int);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void rjoyPollControllers(void) {
    extern int lbl_8034D898;
    extern unsigned char lbl_80505978[];
    extern int lbl_80507278[];
    extern unsigned char lbl_8055D230;
    extern unsigned char lbl_80560009;
    extern int lbl_80560010;
    extern int lbl_80560014;

    int now;
    int previous;
    int elapsed;
    int count;
    char *formatBase;
    unsigned char *record;
    int *devices;
    unsigned char *lastState;
    unsigned char *base;
    int channel;
    int probe;
    int readCount;
    register int queueIndex;
    register int changed;
    int current;
    int old;
    int active;
    int result;
    int filtered;
    int timeNow;

    /* Polls all four controller channels (throttled to one poll per 15 ms):
     * re-requests async WPAD status for channels that look dead, probes and
     * reads each pad, logs status changes, refreshes rumble, and converts
     * fresh samples into the gWiimoteStateTable records. A channel whose
     * input stays "filtered" for over a second resets the console. */
    formatBase = (char *)&gStatusStrings;
    now = KERNEL_GetTimeMs();
    previous = gLastPollTime;
    if (previous < now) {
        elapsed = now - previous;
        if (elapsed < 0xF)
            return;
    }
    count = gPollCount;
    gLastPollTime = now;
    gPollCount = count + 1;
    changed = HomeMenu_isActive();
    if ((unsigned int)changed != (unsigned int)gHomeMenuWasActive) {
        gHomeMenuWasActive = changed;
        queueIndex = 0;
        do {
            if (changed != 0)
                WPADiClearQueue(queueIndex);
            else
                WPADiDisableRecalibration(queueIndex);
            queueIndex += 1;
        } while (queueIndex < 4);
    }

    record = gWiimoteStateTable;
    devices = gControllerDevices;
    base = record;
    channel = 0;
    lastState = &gLastLoggedStatus;
    do {
        memset(record + 0xC8, 0, 0x550);
        active = 0;
        if (base[0x631] != 0)
            active = 1;
        if (base[0xC69] != 0)
            active = 1;
        if (base[0x12A1] != 0)
            active = 1;
        if (base[0x18D9] != 0)
            active = 1;
        if (active == 0 && now - *(int *)(record + 0x634) > 0x2710) {
            *(int *)(record + 0x634) = now;
            record[0x631] = 1;
            result = WPADiRequestStatusAsync(channel, (int)(record + 0x618), rjoyWpadCommandDone);
            if (result != 0) {
                record[0x631] = 0;
                if (result == -1)
                    memset(record + 0x618, 0, 0x18);
            }
        }

        probe = WPADProbe(channel, devices);
        result = KPADRead(channel, record + 0xC8, 1);
        if (result >= 1 && probe == 0 && record[0xC4] != 0) {
            current = *(signed char *)(record + 0x14D);
            old = *(signed char *)lastState;
            if (current != old) {
                result = (int)RjoyStatusName((signed char)current);
                probe = (int)RjoyStatusName(*(signed char *)lastState);
                ((void (*)(const char *, ...))Abend_Log)(
                    formatBase + 0x94, channel, probe, result);
                *lastState = (unsigned char)current;
            }
            if ((signed char)current == 0) {
                if (record[0] == 0) {
                    record[0] = 1;
                    *(int *)(record + 0xB4) = 0;
                    record[0xC5] = 1;
                    ((void (*)(const char *, ...))Abend_Log)(
                        formatBase + 0xA8, channel);
                }
                record[0x630] = WPADGetDeviceHandle(channel);
                if (HomeMenu_isActive() == 0)
                    ((void (*)(int, int))RjoyUpdateRumble)(channel, 0x3091);
                convertControllerInput(record, record + 0xC8);
            }
        } else if (record[0xC4] == 0 && record[0] != 0) {
            record[0] = 0;
            ((void (*)(const char *, ...))Abend_Log)(
                formatBase + 0xC0, channel);
        }

        if (record[0x29] != 0) {
            if (record[0xC5] == 0) {
                record[0xC5] = 1;
                HomeMenu_request();
            }
        } else {
            record[0xC5] = 0;
        }

        filtered = (((int (*)(int))rjoyIsInputFiltered)(channel) != 0 &&
            record[0x2B] != 0 && record[0x29] != 0 &&
            record[0x27] != 0) ? 1 : 0;
        timeNow = KERNEL_GetTimeMs();
        if (filtered == 0)
            *(int *)(record + 0xC0) = timeNow;
        else if (timeNow - *(int *)(record + 0xC0) > 0x3E8)
            KERNEL_Reset(0);

        channel += 1;
        record += 0x638;
        devices += 1;
        lastState += 1;
    } while (channel < 4);
    HomeMenu_processRequest();
}
#pragma scheduling invalid_target
/* Initializes the 14-entry field-offset/state table with its default index map. */
/* Initialize the 14-entry controller field-offset table with its default index map; entries left at -1 are unavailable fields. */ void rjoyInitFieldOffsets(int *fieldOffsets) {
    fieldOffsets[0] = 3;
    fieldOffsets[1] = 0;
    fieldOffsets[2] = 2;
    fieldOffsets[3] = 1;
    fieldOffsets[4] = 7;
    fieldOffsets[9] = -1;
    fieldOffsets[12] = 4;
    fieldOffsets[13] = -1;
    fieldOffsets[10] = -1;
    fieldOffsets[11] = -1;
    fieldOffsets[5] = 5;
    fieldOffsets[6] = 6;
}
#pragma scheduling on
/* Take one controller's input snapshot: copy the 0x62 bytes at +0x04 of the
 * channel's 0x638-byte record in the Wiimote/controller state table into `out`
 * (+0x00..0x1C are the eight analog readings, +0x20..0x3B the button bytes,
 * +0x40..0x61 the words and error byte), and return the record's status byte at
 * +0x00.  pollControllerSnapshots stores the result into its caller's snapshot at +0x1C. */
/* Copies one controller's 0x62-byte input snapshot (analog values, buttons, words and error byte) from the Wiimote state table into out and returns the record's status byte. */ unsigned char copyControllerInputSnapshot(void *out, int controllerIndex) {
#define gWiimoteStateTable lbl_80505978
    extern unsigned char gWiimoteStateTable[];
    unsigned char *record = gWiimoteStateTable + controllerIndex * 0x638;
    unsigned char *snapshot = (unsigned char *)out;
    unsigned char byte0, byte1;
    unsigned int word0, word1;

    /* the eight analog values, copied as floats */
    *(float *)(snapshot + 0) = *(float *)(record + 4);
    *(float *)(snapshot + 4) = *(float *)(record + 8);
    *(float *)(snapshot + 8) = *(float *)(record + 12);
    *(float *)(snapshot + 12) = *(float *)(record + 16);
    *(float *)(snapshot + 16) = *(float *)(record + 20);
    *(float *)(snapshot + 20) = *(float *)(record + 24);
    *(float *)(snapshot + 24) = *(float *)(record + 28);
    *(float *)(snapshot + 28) = *(float *)(record + 32);
    /* the button bytes, two at a time */
    byte1 = record[36]; byte0 = record[37]; snapshot[32] = byte1; snapshot[33] = byte0;
    byte0 = record[38]; byte1 = record[39]; snapshot[34] = byte0; snapshot[35] = byte1;
    byte0 = record[40]; byte1 = record[41]; snapshot[36] = byte0; snapshot[37] = byte1;
    byte0 = record[42]; byte1 = record[43]; snapshot[38] = byte0; snapshot[39] = byte1;
    byte0 = record[44]; byte1 = record[45]; snapshot[40] = byte0; snapshot[41] = byte1;
    byte0 = record[46]; byte1 = record[47]; snapshot[42] = byte0; snapshot[43] = byte1;
    byte0 = record[48]; byte1 = record[49]; snapshot[44] = byte0; snapshot[45] = byte1;
    byte0 = record[50]; byte1 = record[51]; snapshot[46] = byte0; snapshot[47] = byte1;
    byte0 = record[52]; byte1 = record[53]; snapshot[48] = byte0; snapshot[49] = byte1;
    byte0 = record[54]; byte1 = record[55]; snapshot[50] = byte0; snapshot[51] = byte1;
    byte0 = record[56]; byte1 = record[57]; snapshot[52] = byte0; snapshot[53] = byte1;
    byte0 = record[58]; byte1 = record[59]; snapshot[54] = byte0; snapshot[55] = byte1;
    byte0 = record[60]; byte1 = record[61]; snapshot[56] = byte0; snapshot[57] = byte1;
    byte0 = record[62]; byte1 = record[63]; snapshot[58] = byte0; snapshot[59] = byte1;
    byte1 = *(volatile unsigned char *)(record + 64);
    byte0 = *(volatile unsigned char *)(record + 65);
    snapshot[60] = byte1; snapshot[61] = byte0;
    byte1 = *(volatile unsigned char *)(record + 66);
    byte0 = *(volatile unsigned char *)(record + 67);
    snapshot[62] = byte1; snapshot[63] = byte0;
    /* the words that follow */
    *(unsigned int *)(snapshot + 0x40) = *(unsigned int *)(record + 0x44);
    word1 = *(unsigned int *)(record + 0x48);
    word0 = *(unsigned int *)(record + 0x4c);
    *(unsigned int *)(snapshot + 0x44) = word1;
    *(unsigned int *)(snapshot + 0x48) = word0;
    word0 = *(volatile unsigned int *)(record + 0x50);
    word1 = *(volatile unsigned int *)(record + 0x54);
    *(unsigned int *)(snapshot + 0x4c) = word0;
    *(unsigned int *)(snapshot + 0x50) = word1;
    word0 = *(volatile unsigned int *)(record + 0x58);
    word1 = *(volatile unsigned int *)(record + 0x5c);
    *(unsigned int *)(snapshot + 0x54) = word0;
    *(unsigned int *)(snapshot + 0x58) = word1;
    *(unsigned int *)(snapshot + 0x5c) = *(unsigned int *)(record + 0x60);
    snapshot[0x60] = record[0x64];
    return record[0];
#undef gWiimoteStateTable
}

/* Return byte 0 (the connected flag) of the given controller's record in the
 * Wiimote/controller state table (0x638 bytes per controller). */
unsigned char RjoyIsPadConnected(int controller) {
#define gWiimoteStateTable lbl_80505978
    extern unsigned char gWiimoteStateTable[];
    return gWiimoteStateTable[controller * 0x638];
#undef gWiimoteStateTable
}

/* Center a controller's steering: feed a zero input to the rumble-level converter
 * so it stores the small centering level in that controller's state record. */
/* Center a controller's steering: feed a zero rumble input so the converter stores the small centering level in that controller's state record. */ void centerControllerSteering(int controllerIndex) {
#define RJOY_ZERO lbl_80565164 /* 0.0f */
    RjoySetRumbleLevel(controllerIndex, RJOY_ZERO, RJOY_ZERO);
#undef RJOY_ZERO
}

extern float lbl_80565164, lbl_80565170, lbl_80565198, lbl_8056519C;
extern unsigned char lbl_80505978[];
/* No-op rjoy hook: called at driver shutdown (with 0 and a driver index) and before
   sound/key setup (with a flag and the AX stack head); empty in this build. */
/* No-op rjoy hook from control-scheme setup (passed 1 for schemes 0/2, 0 for 1/3), presumably toggling rumble; empty in this build. */ void rjoyDriverNotifyHook(void) {}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
void RjoySetRumbleLevel(int controllerIndex, float level, float unused) {
#define gWiimoteStateTable lbl_80505978
    /* Sets a controller's rumble force: scale the 0..1 level to 16 bits, clamp
     * to 0..0xFFFF and store at +0xB0 of its Wiimote state record (arg 3 unused). */
    extern unsigned char gWiimoteStateTable[];
    float scaled;
    float rounded;
    int value;
    int trunc;
    int clamped;

    scaled = (level - 0.01f) * 65535.0f;
    if (scaled < 0.0f)
        rounded = scaled - 0.5f;
    else
        rounded = 0.5f + scaled;
    trunc = (int)rounded;
    clamped = trunc & ((-trunc & ~trunc) >> 31);
    value = 0xFFFF;
    if (clamped < value)
        value = clamped;
    *(unsigned short *)(gWiimoteStateTable + controllerIndex * 0x638 + 0xB0) = value;
#undef gWiimoteStateTable
}
#pragma pop
/* No-op rjoy stub: would apply the second set of rumble/audio parameters
 * (controller id, two scaled levels and a base level) sent from updateRumbleParameters;
 * this build leaves it empty. */
/* No-op rjoy stub for the second rumble-parameter set from updateRumbleParameters (controller id, two scaled levels, base level); empty in this build. */ void rjoySetRumbleParamsNoop(int controllerId, float scaledLevelA, float scaledLevelB, float baseLevel) {}

/* No-op rjoy stub: would apply rumble/audio parameters (controller id, two
 * scaled levels and a base level) sent from updateRumbleParameters; this build leaves it empty. */
/* No-op rjoy stub for the audio-parameter set from updateRumbleParameters (controller id, two scaled levels, base level); empty in this build. */ void rjoySetAudioParamsNoop(int controllerId, float scaledLevelA, float scaledLevelB, float baseLevel) {
}

/* rjoy stub: reports a fixed controller-type id of 3 regardless of input.
 * Callers compare it against 4 to detect a type-4 controller, which never matches here. */
/* rjoy stub: reports a fixed controller-type id of 3; callers compare it against 4 to detect a type-4 controller. */ int RjoyGetControllerType(void) { return 3; }

extern int lbl_802FAE80[4];
/* Return the "Controller Socket N" display string (N = socketIndex 1-4) from the four-entry name table. */ /* Map a controller socket index (0-3) to its display string ("Controller Socket 1" through "Controller Socket 4") from a four-entry pointer table. */ int getControllerSocketName(int socketIndex) {
#define gControllerSocketNames lbl_802FAE80
    int names[4];
    int *cursor = gControllerSocketNames;
    /* Return the "Controller Socket N" string for the given socket index. */
    names[0] = *cursor++;
    names[1] = *cursor++;
    names[2] = *cursor++;
    names[3] = *cursor;
    return names[socketIndex];
#undef gControllerSocketNames
}

#pragma push
#pragma scheduling invalid_target
/* Clamp the controller's latest tilt value into [-0.523599, 0.261799], append it
   to the 16-entry circular history buffer at +0x70, and advance the write index. */
void RjoyUpdateTiltHistory(int padIndex) {
#define gWiimoteStateTable lbl_80505978
#define kTiltHistoryMin lbl_805651A0
#define kTiltHistoryMax lbl_805651A4
    unsigned char *padState;
    float currentTilt;
    float minTilt;
    float clampedTilt;
    int historyIndex;

    clampedTilt = kTiltHistoryMax;
    minTilt = kTiltHistoryMin;
    padState = gWiimoteStateTable + padIndex * 0x638;
    currentTilt = *(float *)(padState + 0x6C);
    clampedTilt = clampedTilt < currentTilt ? clampedTilt : currentTilt;
    clampedTilt = clampedTilt > minTilt ? clampedTilt : minTilt;
    *(float *)(padState + *(int *)(padState + 0x68) * 4 + 0x70) = clampedTilt;
    historyIndex = *(int *)(padState + 0x68);
    historyIndex++;
    *(int *)(padState + 0x68) = historyIndex % 16;
#undef gWiimoteStateTable
#undef kTiltHistoryMin
#undef kTiltHistoryMax
}
#pragma pop
/* No-op rjoy hook from control-scheme setup (passed 1 for schemes 0/2, 0 for 1/3),
   presumably to toggle rumble; empty in this build. */
/* No-op rjoy hook from control-scheme setup (passed 1 for schemes 0/2, 0 for 1/3), presumably toggling rumble; empty in this build. */ void rjoySchemeRumbleToggleNoop(void) {}

/* lbl_80505978 is the table of 0x638-byte Wiimote/controller state records;
 * byte 0 of a record is its connected flag. */
#define gWiimoteStateTable lbl_80505978
/* Return a pointer to the connected Wiimote's KPAD status block (state record + 0xC8),
 * or NULL when byte 0 of the record says the controller is disconnected. */
void *RjoyGetKpadStatus(int controllerIndex) {
    unsigned char isConnected = gWiimoteStateTable[controllerIndex * 0x638];
    if (isConnected != 0)
        return gWiimoteStateTable + controllerIndex * 0x638 + 0xC8;
    return 0;
}
#undef gWiimoteStateTable

/* lbl_80505978 is the table of 0x638-byte Wiimote/controller state records. */
#define gWiimoteStateTable lbl_80505978
/* Return whether the given controller's ready flag (state record + 0x124) equals 1,
 * used by the countdown UI as a start/readiness gate. */
/* Return whether the controller's ready flag (state record +0x124) equals 1, used by the countdown UI as a start/readiness gate. */ int RjoyIsReady(int controllerIndex) {
    return *(unsigned int *)(gWiimoteStateTable + controllerIndex * 0x638 + 0x124) == 1;
}
#undef gWiimoteStateTable

/* Return the cached WPAD device handle (state record + 0x630) of a controller. */
/* Return the cached WPAD device handle (devHandle, state record +0x630) for a controller. */ unsigned char RjoyGetWpadDeviceHandle(int controllerIndex) {
    unsigned char *stateTable = lbl_80505978;
    return *(stateTable + controllerIndex * 0x638 + 0x630);
}

extern int lbl_802FAE80[4];
extern float lbl_805651A0, lbl_805651A4;
extern unsigned char lbl_80505978[];
extern int WPADTeardown(void), wpadStopOnce(void), wudGetStatusThunk(void);
extern int clearHeapVerboseFlag(void);
extern int lbl_8034D8B4, lbl_8034D8E8;
extern int freeRingAllocBlock(int, int *);
