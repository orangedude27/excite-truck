// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern u8 sPadStateRecords[0x200];
extern u8 sDefaultPadConfigTemplate[0x20];
void updatePadState(void *arg0, s32 arg1, void *arg2);
s32 RjoyIsPadConnected(s32);

void *copyPadStateRecord(void *arg0, int arg1);
extern u8 gPadFieldOffsets[];
extern u8 sJoyUpdateLabel[];
extern u8 sAnalogInputEnabled;
extern f32 sStickAxisNegativeThreshold;
extern f32 sStickAxisPositiveThreshold;
extern void pollControllerSnapshots(void);
void RjoyInit(void);
void addBgCallback(void *, void *);
void initPadConfigDefaults(void);
void rjoyInitFieldOffsets(void *);
void removeBgCallback(void *);
void RjoyShutdown(void);

extern u8 gPadConfig[0x20];
extern void *gActiveController;
#pragma scheduling invalid_target
/* Refresh controller input, then copy each of the 4 controllers' state into its 0x80-byte snapshot slot in sPadStateRecords (input snapshot at slot +0x1C). */ void pollControllerSnapshots(void) {
    /* Refresh controller input and copy each controller's state into its 0x80-byte snapshot slot (state stored at +0x1C). */
    u8 *slot;
    s32 chan;

    rjoyPollControllers();
    slot = sPadStateRecords;
    chan = 0;
    do {
        copyControllerInputSnapshot(slot + 0x1C, chan);
        chan += 1;
        slot += 0x80;
    } while (chan < 4);
}
#pragma push
#pragma scheduling 603
/* Fill the two 0x20-byte pad config tables (gPadConfig, sDefaultPadConfigTemplate) with their default entries; initPadSystem calls it once. */ void initPadConfigDefaults(void) {
    u16 *temp;
    gPadConfig[0] = 1;
    gPadConfig[2] = 0;
    temp = (u16 *)(gPadConfig + 6);
    *temp = 0x58;
    *(u16 *)(gPadConfig + 4) = 0x54;
    *(u16 *)(gPadConfig + 12) = 0x1B;
    *(u16 *)(gPadConfig + 8) = 0x43;
    *(u16 *)(gPadConfig + 10) = 0x53;
    sDefaultPadConfigTemplate[0] = 1;
    sDefaultPadConfigTemplate[2] = 1;
    sDefaultPadConfigTemplate[1] = 0;
    *(u16 *)(sDefaultPadConfigTemplate + 6) = 0xD;
    *(u16 *)(sDefaultPadConfigTemplate + 12) = 0x113;
    *(u16 *)(sDefaultPadConfigTemplate + 4) = 0x20;
    *(u16 *)(sDefaultPadConfigTemplate + 8) = 0x6F;
    *(u16 *)(sDefaultPadConfigTemplate + 10) = 0x1B;
    *(u16 *)(sDefaultPadConfigTemplate + 0x1C) = 0x121;
    *(u16 *)(sDefaultPadConfigTemplate + 0xE) = 0;
    *(u16 *)(sDefaultPadConfigTemplate + 0x12) = 0;
    *(u16 *)(sDefaultPadConfigTemplate + 0x10) = 0;
    *(u16 *)(sDefaultPadConfigTemplate + 0x14) = 0;
}
#pragma pop
void recordInputAction(s32 arg0, s32 arg1);
#pragma dont_inline recordInputAction
/* Enqueue an input shot: low 12 bits carry the action/trigger id, upper 4 bits the controller index. */
void recordInputAction(s32 action, s32 controllerIndex) {
    recordInputHistory(action | ((controllerIndex << 12) & 0xF000));
}

/* Derives directional press flags from the analog stick axes of params (when enabled), detects newly pressed directions, stores the flags in the input state, and queues a direction action (0x125-0x128) for a fresh press. */ void updateAnalogStickDirections(void *state, s32 controllerIndex, void *params) {
    u8* inputState = (u8*)state;
    u8* inputSource = (u8*)params;
    s32 action = 0;
    s32 directionFlags;
    s32 newDirectionPress;
    f32 axisValue;

    /* From analog axes in inputSource, derive directional press flags when enabled, detect newly-pressed directions, store flags/active marker, and emit an action if a new direction was pressed. */
    if (inputSource[0] != 0) {
        directionFlags = *(s32*)(inputState + 0x5C);
        if (directionFlags == 0 && inputSource[1] != 0 && sAnalogInputEnabled != 0) {
            axisValue = *(f32*)(inputState + 0x1C);
            if (axisValue < sStickAxisNegativeThreshold) {
                directionFlags |= 8;
            } else if (axisValue > sStickAxisPositiveThreshold) {
                directionFlags |= 2;
            }
            axisValue = *(f32*)(inputState + 0x20);
            if (axisValue < sStickAxisNegativeThreshold) {
                directionFlags |= 1;
            } else if (axisValue > sStickAxisPositiveThreshold) {
                directionFlags |= 4;
            }
        }
        newDirectionPress = (directionFlags ^ *(s32*)(inputState + 0x18)) & directionFlags;
        switch (newDirectionPress) {
        case 1:
            action = 0x126;
            break;
        case 4:
            action = 0x128;
            break;
        case 8:
            action = 0x125;
            break;
        case 2:
            action = 0x127;
            break;
        }
        *(s32*)(inputState + 0x18) = directionFlags;
        if (directionFlags != 0) {
            inputState[8] = 1;
        }
    }
    if (action != 0) {
        ((void (*)(s32, s32))recordInputAction)(action, controllerIndex);
    }
}

/* Update an input state's auto-repeat timer and repeat count. */
/* Advance an input state's auto-repeat: after the initial 250 ms delay (then every 125 ms while held), re-arm the timer and bump the repeat count; reset the timer when the input is inactive. */ void updateAutoRepeat(void *state) {
    u8 *bytes = (u8 *)state;
    s32 nowMs = KERNEL_GetTimeMs();
    s32 repeatCount;
    s32 lastTimeMs;
    s32 elapsedMs;
    if (bytes[8] != 0) {
        repeatCount = *(s32 *)(bytes + 4);
        lastTimeMs = *(s32 *)bytes;
        elapsedMs = nowMs - lastTimeMs;
        if (elapsedMs > (repeatCount != 0 ? 125 : 250)) {
            *(s32 *)bytes = nowMs;
            *(s32 *)(bytes + 0x18) = 0;
            *(s32 *)(bytes + 4) = *(s32 *)(bytes + 4) + 1;
        }
    } else {
        *(s32 *)bytes = nowMs;
        *(s32 *)(bytes + 4) = 0;
    }
}

extern void updateAnalogStickDirections(void *, s32, void *);
#pragma use_lmw_stmw off
void updatePadState(void *state, s32 controllerIndex, void *config)
{
  u16 actionId;
  u8 pressed;
  s32 isActive;
  s32 fieldOffset;
  s32 *fieldOffsets;
  s32 fieldIndex;
  u8 *actionIds;
  u8 *pad;
  /* Per-frame pad update for one controller: rebuild its input state from its
   * config table - refresh analog-stick directions, latch each button's press
   * flag, queue an action (recordInputAction) for every fresh press, and then
   * advance the auto-repeat timer. */
  pad = (u8 *) state;
  actionIds = (u8 *) config;
  isActive = 0;
  if (((actionIds[2] == 0) || (((s32) gActiveController) == (-1))) || (((s32) gActiveController) == controllerIndex))
  {
    isActive = 1;
  }
  pad[8] = 0;
  if (isActive)
  {
    updateAnalogStickDirections(pad, controllerIndex, actionIds);
  }
  fieldOffsets = (s32 *) gPadFieldOffsets;
  fieldIndex = 0;
  do
  {
    fieldOffset = *fieldOffsets;
    if (((fieldOffset >= 0) && ((actionId = *((u16 *) (actionIds + 4))) != 0)) && (isActive != 0))
    {
      pressed = pad[fieldOffset + 0x3C];
      if (pressed != 0)
      {
        pad[8] = 1;
        if (pad[fieldIndex + 9] == 0)
        {
          ((void (*)(s32, s32)) recordInputAction)(actionId, controllerIndex);
        }
      }
      pad[fieldIndex + 9] = pressed;
    }
    fieldIndex++;
    fieldOffsets++;
    actionIds += 2;
  }
  while (fieldIndex < 0xE);
  ((void (*)(void *)) updateAutoRepeat)((u8 *) state);
}
/* Initializes audio/session state, registers pollControllerSnapshots, resets the 0x38-byte
 * buffer at gPadFieldOffsets to -1, and passes it to rjoyInitFieldOffsets. */
/* Initialize controller input: RjoyInit, register the per-frame JoyUpdate bg callback, load default pad state, set the analog-input-enabled flag, and fill the pad field-offset table. */ void initPadSystem(void) {
    RjoyInit();
    addBgCallback(pollControllerSnapshots, sJoyUpdateLabel);
    initPadConfigDefaults();
    sAnalogInputEnabled = 1;
    memset(gPadFieldOffsets, -1, 0x38);
    rjoyInitFieldOffsets(gPadFieldOffsets);
}

// Returns a pointer to the global 14-entry s32 offset table used by the audio/session
// field lookups (reset to -1 by initPadSystem).
void *__AXFXGetLfoSinTable_801297F4(void) { return gPadFieldOffsets; }

/* Load a 0x70-byte record for the given id and return the byte at fieldOffset[fieldIndex] within its payload, or 0 when unavailable. */
/* Load a 0x70-byte record for the given pad and return the byte at fieldOffset[fieldIndex] within its payload, or 0 when unavailable. */ u8 readPadField(void *padIndex, int fieldIndex) {
    u8 buffer[0x70];
    s32 offset;
    if (copyPadStateRecord(buffer, (int)padIndex) != 0) {
        offset = ((s32 *)gPadFieldOffsets)[fieldIndex];
        if (offset >= 0) return buffer[offset + 0x20];
    }
    return 0;
}

/* Shut down controller input during kernel teardown: unregister the per-frame controller-snapshot callback (pollControllerSnapshots), then reset/close the WPAD controllers (RjoyShutdown). */
/* Shut controller input down at kernel teardown: unregister the per-frame controller-snapshot callback, then shut the WPAD controllers down. */ void shutdownPadInput(void) {
    removeBgCallback(pollControllerSnapshots);
    RjoyShutdown();
}

/* Count how many of the 4 controller ports report connected/ready. */
/* Count how many of the 4 controller ports report connected/ready. */ s32 countConnectedPads(void) {
    s32 count = 0;
    s32 port = 0;
    do {
        if (RjoyIsPadConnected(port) != 0) {
            count++;
        }
        port++;
    } while (port < 4);
    return count;
}

/* Copy the 0x64-byte state record for pad `padIndex` from sPadStateRecords (stride 0x80) into `dst` when the pad is connected; zero `dst` otherwise. Returns nonzero when the pad was connected. */
void *copyPadStateRecord(void *dst, int padIndex) {
    s32 connected;
    volatile u8 *record;
    u8 *out;
    u8 second, first;
    u32 wordA, wordB;
    connected = RjoyIsPadConnected(padIndex);
    if (connected) {
        record = sPadStateRecords + (padIndex << 7);
        out = dst;
        *(f32 *)(out + 0x00) = *(f32 *)(record + 0x1C);
        *(f32 *)(out + 0x04) = *(f32 *)(record + 0x20);
        *(f32 *)(out + 0x08) = *(f32 *)(record + 0x24);
        *(f32 *)(out + 0x0C) = *(f32 *)(record + 0x28);
        *(f32 *)(out + 0x10) = *(f32 *)(record + 0x2C);
        *(f32 *)(out + 0x14) = *(f32 *)(record + 0x30);
        *(f32 *)(out + 0x18) = *(f32 *)(record + 0x34);
        *(f32 *)(out + 0x1C) = *(f32 *)(record + 0x38);
        first = record[0x3C]; second = record[0x3D]; out[0x20] = first; out[0x21] = second;
        first = record[0x3E]; second = record[0x3F]; out[0x22] = first; out[0x23] = second;
        first = record[0x40]; second = record[0x41]; out[0x24] = first; out[0x25] = second;
        first = record[0x42]; second = record[0x43]; out[0x26] = first; out[0x27] = second;
        first = record[0x44]; second = record[0x45]; out[0x28] = first; out[0x29] = second;
        first = record[0x46]; second = record[0x47]; out[0x2A] = first; out[0x2B] = second;
        first = record[0x48]; second = record[0x49]; out[0x2C] = first; out[0x2D] = second;
        first = record[0x4A]; second = record[0x4B]; out[0x2E] = first; out[0x2F] = second;
        first = record[0x4C]; second = record[0x4D]; out[0x30] = first; out[0x31] = second;
        first = record[0x4E]; second = record[0x4F]; out[0x32] = first; out[0x33] = second;
        first = record[0x50]; second = record[0x51]; out[0x34] = first; out[0x35] = second;
        first = record[0x52]; second = record[0x53]; out[0x36] = first; out[0x37] = second;
        first = record[0x54]; second = record[0x55]; out[0x38] = first; out[0x39] = second;
        first = record[0x56]; second = record[0x57]; out[0x3A] = first; out[0x3B] = second;
        first = record[0x58]; second = record[0x59]; out[0x3C] = first; out[0x3D] = second;
        first = record[0x5A]; second = record[0x5B]; out[0x3E] = first; out[0x3F] = second;
        *(u32 *)(out + 0x40) = *(u32 *)(record + 0x5C);
        wordB = *(volatile u32 *)(record + 0x60);
        wordA = *(volatile u32 *)(record + 0x64);
        *(u32 *)(out + 0x44) = wordB;
        *(u32 *)(out + 0x48) = wordA;
        wordA = *(volatile u32 *)(record + 0x68);
        wordB = *(volatile u32 *)(record + 0x6C);
        *(u32 *)(out + 0x4C) = wordA;
        *(u32 *)(out + 0x50) = wordB;
        wordA = *(volatile u32 *)(record + 0x70);
        wordB = *(volatile u32 *)(record + 0x74);
        *(u32 *)(out + 0x54) = wordA;
        *(u32 *)(out + 0x58) = wordB;
        *(u32 *)(out + 0x5C) = *(u32 *)(record + 0x78);
        out[0x60] = record[0x7C];
    } else {
        memset(dst, 0, 0x64);
    }
    return (void *)connected;
}

// Thin wrapper: copies controllerIndex's 0x64-byte config record into dst (see copyPadStateRecord).
/* Wrapper used by updatePointerState: copies the pad's 0x64-byte state record into dst via copyPadStateRecord. */ void *copyPointerStateRecord(void *dst, int controllerIndex) {
#define copyControllerConfig copyPadStateRecord
    return copyControllerConfig(dst, controllerIndex);
#undef copyControllerConfig
}

extern void *gActiveController;
/* Return the active/focused controller index (gActiveController, -1 means none), used to gate per-controller processing. */
void *getActiveControllerIndex(void) {
    return gActiveController;
}
/* Store the index of the active/focused controller (in gActiveController; -1 means none). */
void setActiveController(void *controllerIndex) {
    gActiveController = controllerIndex;
}

/* Initialize the 4 controller state slots (0x80 bytes each) from the default config template at sDefaultPadConfigTemplate. */ void initPadStates(void) {
    /* Initialize 4 controller state entries using the default configuration template. */
    u8 *controllerStates = sPadStateRecords;
    s32 controllerIndex = 0;
    do {
        updatePadState(controllerStates, controllerIndex, sDefaultPadConfigTemplate);
        controllerIndex++;
        controllerStates += 0x80;
    } while (controllerIndex < 4);
}

/* Apply controller config table gPadConfig to all four 0x80-byte input state
 * entries. */
/* Refresh all four controller pad states from the shared pad config table gPadConfig. */ void updateAllPadStates(void) {
    u8 *entry = sPadStateRecords;
    s32 index = 0;
    do {
        updatePadState(entry, index, gPadConfig);
        index++;
        entry += 0x80;
    } while (index < 4);
}

/* Always-on feature flag: control/widget key-to-value registration is always enabled; callers gate inserting an entry into the global name/value table on this nonzero result. */
s32 isWidgetTrackingEnabled(void) {
    return 1;
}
