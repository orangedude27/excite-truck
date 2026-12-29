// Code of main that had no source file yet: decomp.wtf gave it this one.
extern void getInputBindingName(char *, int, const char *);
extern void findInputBindingByName(void *, const char *);
// split_file divides it into the game's real files (file_status shows its range).
extern const char *gControlBindingTable[];
struct Entry_801A75B4 { const char *name; char pad[20]; };
/* A control binding's name text in the options code's int-sized buffer:
 * 8 words = 0x20 bytes, enough for any InputBinding display name. */
typedef struct InputBindingName {
    int words[8];
} InputBindingName;
extern float getInputValue();
extern float lbl_80562458;
extern const float lbl_80562468;
extern float lbl_8056246C;
extern int isKeyPressed(unsigned char);
extern float inputPressThreshold;
extern char lbl_8055A850;
extern void *findInputBinding(const char *);
extern int gControllerConfig[]; /* 4 controller configs of 0x64 bytes, reset by the caller's flag */
/* One controller's stored input state, 0x64 bytes with the tail padding: 8 floats,
 * 0x20 bytes, 8 words and 1 flag byte.  This unit only copies these records around
 * (the device snapshot fills them), so the field views stay raw.  Four of them per
 * array means sCurrControllerRows + sPrevControllerRows form a 0x320-byte block,
 * with the pointer copies directly behind it. */
typedef struct ControllerInputState { float f[8]; unsigned char b[0x20]; int w[8]; unsigned char c; } ControllerInputState;
/* The pointer half of the input snapshot: screen-normalized x/y plus the three
 * pointer buttons.  Two of them are kept (current and previous). */
typedef struct PointerStateCopy { float x, y; unsigned char a, b, c; } PointerStateCopy;
static ControllerInputState sCurrControllerRows[4] = {0};
static ControllerInputState sPrevControllerRows[4] = {0};
static PointerStateCopy sCurrPointerCopy = {0};
static PointerStateCopy sPrevPointerCopy = {0};
extern unsigned char sPointerState[]; /* pointer state: f32 x @0, f32 y @4, button bits @8..10 */
extern int sScreenWidth; /* screen width (640) */
extern int sScreenHeight; /* screen height (480) */
extern double lbl_80562450;
extern void getPointerPosition(int *, int *, unsigned int *); /* read pointer x/y and button mask */
extern int copyPointerStateRecord(void *, int); /* copy controller config at index into a 0x64-byte dst */
extern void *memset(void *, int, unsigned int);
extern int isControlValuePressed();

/* Input binding table (built by initInputBindings): 0x18-byte entries mapping a
 * control's display name to the key/action bound to it. */
typedef struct InputBinding {
    const char *name;      /* +0x00 display name, e.g. "Joy AX+" */
    const char *id;        /* +0x04 internal id, e.g. "JoyAXPlus" */
    int type;              /* +0x08 binding type (1..6) */
    int value;             /* +0x0C bound key code */
    unsigned char keyFlag; /* +0x10 per-key byte filled in by initInputBindings; never read back */
    char pad11[3];         /* +0x11 */
    unsigned char enabled; /* +0x14 enabled flag (0 = active) */
    char pad15[3];         /* +0x15 */
} InputBinding;
#define NUM_INPUT_BINDINGS 122        /* entries of the table at lbl_803342D0 */
#define gInputBindingTable lbl_8055E5CC /* InputBinding*: table base */
#define gInputBindingCount lbl_8055E5D0 /* int: number of entries (0x7A) */
#define gInputBindingsReady lbl_8055E5D4 /* char: the table has been filled in */

/* Keyboard key codes (InputBinding::value, and the argument of the key-state
 * helper getKeyHistorySlotStub) are HID keyboard usage IDs. */
enum HidKey {
    HID_KEY_A = 0x04, HID_KEY_B = 0x05, HID_KEY_C = 0x06, HID_KEY_D = 0x07,
    HID_KEY_E = 0x08, HID_KEY_F = 0x09, HID_KEY_G = 0x0A, HID_KEY_H = 0x0B,
    HID_KEY_I = 0x0C, HID_KEY_J = 0x0D, HID_KEY_K = 0x0E, HID_KEY_L = 0x0F,
    HID_KEY_M = 0x10, HID_KEY_N = 0x11, HID_KEY_O = 0x12, HID_KEY_P = 0x13,
    HID_KEY_Q = 0x14, HID_KEY_R = 0x15, HID_KEY_S = 0x16, HID_KEY_T = 0x17,
    HID_KEY_U = 0x18, HID_KEY_V = 0x19, HID_KEY_W = 0x1A, HID_KEY_X = 0x1B,
    HID_KEY_Y = 0x1C, HID_KEY_Z = 0x1D,
    HID_KEY_1 = 0x1E, HID_KEY_2 = 0x1F, HID_KEY_3 = 0x20, HID_KEY_4 = 0x21,
    HID_KEY_5 = 0x22, HID_KEY_6 = 0x23, HID_KEY_7 = 0x24, HID_KEY_8 = 0x25,
    HID_KEY_9 = 0x26, HID_KEY_0 = 0x27,
    HID_KEY_ENTER = 0x28, HID_KEY_ESCAPE = 0x29, HID_KEY_BACKSPACE = 0x2A,
    HID_KEY_TAB = 0x2B, HID_KEY_SPACE = 0x2C, HID_KEY_MINUS = 0x2D,
    HID_KEY_EQUALS = 0x2E, HID_KEY_LBRACKET = 0x2F, HID_KEY_RBRACKET = 0x30,
    HID_KEY_BACKSLASH = 0x31, HID_KEY_HASH = 0x32, HID_KEY_SEMICOLON = 0x33,
    HID_KEY_QUOTE = 0x34, HID_KEY_BACKTICK = 0x35
};

/* A control's binding the way the options code keeps it: the kind of input and
 * the key/axis within it.  findInputBindingByName builds one from a binding's display
 * name, findInputBinding finds the table entry one describes, and getInputBindingName turns
 * one back into the name written to the options file. */
typedef struct InputKeySpec {
    int type;  /* +0x00 binding type (1..6, 0 = unbound) */
    int unk4;  /* +0x04 zeroed by the callers; findInputBinding never compares it */
    int value; /* +0x08 key code, compared as a byte for type 1 */
} InputKeySpec;

extern char gKeyboardInputDisabledFlag;
#pragma push
#pragma scheduling invalid_target
/* Case-insensitively find a control-binding entry in gControlBindingTable
 * (0x15 entries of 8 bytes); returns the matching entry or 0. */
const char **findControlBindingByName(const char *name) {
    const char **entry = (const char **)gControlBindingTable;
    int index = 0;

    do {
        if (stricmp(*entry, name) == 0)
            return entry;
        index++;
        entry = (const char **)((char *)entry + 8);
    } while (index < 0x15);
    return 0;
}
#pragma pop
extern signed char getKeyHistorySlotStub(int);
extern char lbl_803342D0[];
extern char lbl_8055E5D4;
/* Lazy initializer of the static input-binding table at lbl_803342D0
 * (NUM_INPUT_BINDINGS entries of InputBinding, filled in at link time with the
 * control names, ids, types and key codes).  The first time it is called it
 * also gives the 38 keyboard bindings (entries 73..110) their keyFlag, asking
 * the screenshot-subsystem helper getKeyHistorySlotStub about the entry's HID key code --
 * that helper is a stub returning 0 in this build, so every flag ends up clear.
 * Either way it then publishes the table through gInputBindingTable /
 * gInputBindingCount; callers use it as "make sure the table is ready". */
#pragma push
#pragma scheduling invalid_target
/* Fill the input-binding table's per-key flags from the HID key codes once, then publish the table base pointer and entry count. */ void initInputBindings(void) {
    extern const char **gInputBindingTable;
    extern int gInputBindingCount;
#define gBindings ((InputBinding *)lbl_803342D0)
    if ((signed char)gInputBindingsReady == 0) {
        gBindings[73].keyFlag = getKeyHistorySlotStub(HID_KEY_1);
        gBindings[74].keyFlag = getKeyHistorySlotStub(HID_KEY_RBRACKET);
        gBindings[75].keyFlag = getKeyHistorySlotStub(HID_KEY_EQUALS);
        gBindings[76].keyFlag = getKeyHistorySlotStub(HID_KEY_3);
        gBindings[77].keyFlag = getKeyHistorySlotStub(HID_KEY_O);
        gBindings[78].keyFlag = getKeyHistorySlotStub(HID_KEY_4);
        gBindings[79].keyFlag = getKeyHistorySlotStub(HID_KEY_5);
        gBindings[80].keyFlag = getKeyHistorySlotStub(HID_KEY_6);
        gBindings[81].keyFlag = getKeyHistorySlotStub(HID_KEY_T);
        gBindings[82].keyFlag = getKeyHistorySlotStub(HID_KEY_7);
        gBindings[83].keyFlag = getKeyHistorySlotStub(HID_KEY_8);
        gBindings[84].keyFlag = getKeyHistorySlotStub(HID_KEY_9);
        gBindings[85].keyFlag = getKeyHistorySlotStub(HID_KEY_HASH);
        gBindings[86].keyFlag = getKeyHistorySlotStub(HID_KEY_BACKSLASH);
        gBindings[87].keyFlag = getKeyHistorySlotStub(HID_KEY_U);
        gBindings[88].keyFlag = getKeyHistorySlotStub(HID_KEY_M);
        gBindings[89].keyFlag = getKeyHistorySlotStub(HID_KEY_P);
        gBindings[90].keyFlag = getKeyHistorySlotStub(HID_KEY_2);
        gBindings[91].keyFlag = getKeyHistorySlotStub(HID_KEY_S);
        gBindings[92].keyFlag = getKeyHistorySlotStub(HID_KEY_LBRACKET);
        gBindings[93].keyFlag = getKeyHistorySlotStub(HID_KEY_N);
        gBindings[94].keyFlag = getKeyHistorySlotStub(HID_KEY_MINUS);
        gBindings[95].keyFlag = getKeyHistorySlotStub(HID_KEY_R);
        gBindings[96].keyFlag = getKeyHistorySlotStub(HID_KEY_SPACE);
        gBindings[97].keyFlag = getKeyHistorySlotStub(HID_KEY_D);
        gBindings[98].keyFlag = getKeyHistorySlotStub(HID_KEY_E);
        gBindings[99].keyFlag = getKeyHistorySlotStub(HID_KEY_F);
        gBindings[100].keyFlag = getKeyHistorySlotStub(HID_KEY_G);
        gBindings[101].keyFlag = getKeyHistorySlotStub(HID_KEY_H);
        gBindings[102].keyFlag = getKeyHistorySlotStub(HID_KEY_W);
        gBindings[103].keyFlag = getKeyHistorySlotStub(HID_KEY_X);
        gBindings[104].keyFlag = getKeyHistorySlotStub(HID_KEY_0);
        gBindings[105].keyFlag = getKeyHistorySlotStub(HID_KEY_ENTER);
        gBindings[106].keyFlag = getKeyHistorySlotStub(HID_KEY_SEMICOLON);
        gBindings[107].keyFlag = getKeyHistorySlotStub(HID_KEY_QUOTE);
        gBindings[108].keyFlag = getKeyHistorySlotStub(HID_KEY_BACKTICK);
        gBindings[109].keyFlag = getKeyHistorySlotStub(HID_KEY_I);
        gBindings[110].keyFlag = getKeyHistorySlotStub(HID_KEY_J);
        gInputBindingsReady = 1;
    }
    gInputBindingTable = (const char **)lbl_803342D0;
    gInputBindingCount = NUM_INPUT_BINDINGS;
#undef gBindings
}
#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
/* Refresh the pointer state: optionally reload all four controller configs, then
 * read the pointer and store its x/y as screen-normalized floats plus its 3 button bits. */
/* Refreshes the pointer state: optionally reloads the four controller configs, then reads the pointer and stores its x/y as screen-normalized floats plus its three button bits. */ void updatePointerState(int reloadControllers) {
    char *controllerConfig;
    int controller;
    int screenX;
    int screenY;
    unsigned int buttonMask;

    if (reloadControllers != 0) {
        controllerConfig = (char *)gControllerConfig;
        controller = 0;
        do {
            memset(controllerConfig, 0, 0x64);
            copyPointerStateRecord(controllerConfig, controller);
            controller++;
            controllerConfig += 0x64;
        } while (controller < 4);
    }
    getPointerPosition(&screenX, &screenY, &buttonMask);
    *(float *)&sPointerState[0] = (float)(screenX - (int)sScreenWidth / 2) / (float)((int)sScreenWidth / 2);
    *(float *)&sPointerState[4] = (float)(screenY - (int)sScreenHeight / 2) / (float)((int)sScreenHeight / 2);
    sPointerState[8] = buttonMask & 1;
    sPointerState[9] = (buttonMask >> 1) & 1;
    sPointerState[10] = (buttonMask >> 2) & 1;
}
#pragma pop
extern void LoadStringOption(int, int, int *, int);
#pragma push
#pragma scheduling invalid_target
/* Resolve an input-binding name via config lookup and copy the matching binding record to outBinding. */
/* Fill the option entry for (optionSection, optionKey) with the display name of the input binding described by keySpec, then resolve that name back into keySpec. */ void loadControlBinding(const char *keySpec, int optionKey, int optionSection) {
    InputBindingName bindingName;

    bindingName.words[0] = 0;
    bindingName.words[1] = 0;
    bindingName.words[2] = 0;
    bindingName.words[3] = 0;
    bindingName.words[4] = 0;
    bindingName.words[5] = 0;
    bindingName.words[6] = 0;
    bindingName.words[7] = 0;
    getInputBindingName((char *)&bindingName, 0x20, keySpec);
    LoadStringOption(optionSection, optionKey, bindingName.words, 0x20);
    findInputBindingByName((void *)keySpec, (const char *)&bindingName);
}
#pragma scheduling on
#pragma pop
extern void getInputBindingName(char *, int, const char *);
extern int setStringOption(int, int, char *);
#pragma push
#pragma scheduling invalid_target
/* Save a control's binding in the options: resolve the input binding the key
 * spec (an InputKeySpec, see findInputBinding) describes to its display name, then
 * write that name as the string value of option (groupId, valueId). */
/* Store a key spec's display name into the string option (groupId, valueId). */ void saveControlBindingOption(const char *keySpec, int valueId, int groupId) {
    char bindingName[0x20];

    getInputBindingName(bindingName, 0x20, keySpec);
    setStringOption(groupId, valueId, bindingName);
}
#pragma pop
extern float lbl_80562458;
/* The input module's record copy: the four controller rows from src to dst and,
 * through base, the pointer copy at base+0x320 to the one at base+0x32C.  It is
 * kept in its source form, but the compiler inlined it at every call site, so the
 * matched functions in this unit carry expanded copies of this body and nothing
 * calls this helper. */
static inline void copyInputState(ControllerInputState *src, ControllerInputState *dst, char *base) {
    int i;
    float fa, fb;
    unsigned char ba, bb;
    int wa, wb;
    for (i = 0; i < 4; i++) {
        fa = src->f[0];
        fb = src->f[1];
        dst->f[0] = fa;
        fa = src->f[2];
        dst->f[1] = fb;
        fb = src->f[3];
        dst->f[2] = fa;
        fa = src->f[4];
        dst->f[3] = fb;
        fb = src->f[5];
        dst->f[4] = fa;
        fa = src->f[6];
        dst->f[5] = fb;
        fb = src->f[7];
        dst->f[6] = fa;
        dst->f[7] = fb;
        ba = src->b[0];
        bb = src->b[1];
        dst->b[0] = ba;
        ba = src->b[2];
        dst->b[1] = bb;
        bb = src->b[3];
        dst->b[2] = ba;
        ba = src->b[4];
        dst->b[3] = bb;
        bb = src->b[5];
        dst->b[4] = ba;
        ba = src->b[6];
        dst->b[5] = bb;
        bb = src->b[7];
        dst->b[6] = ba;
        dst->b[7] = bb;
        ba = src->b[8];
        bb = src->b[9];
        dst->b[8] = ba;
        ba = src->b[10];
        dst->b[9] = bb;
        bb = src->b[11];
        dst->b[10] = ba;
        ba = src->b[12];
        dst->b[11] = bb;
        bb = src->b[13];
        dst->b[12] = ba;
        ba = src->b[14];
        dst->b[13] = bb;
        bb = src->b[15];
        dst->b[14] = ba;
        dst->b[15] = bb;
        ba = src->b[16];
        bb = src->b[17];
        dst->b[16] = ba;
        ba = src->b[18];
        dst->b[17] = bb;
        bb = src->b[19];
        dst->b[18] = ba;
        ba = src->b[20];
        dst->b[19] = bb;
        bb = src->b[21];
        dst->b[20] = ba;
        ba = src->b[22];
        dst->b[21] = bb;
        bb = src->b[23];
        dst->b[22] = ba;
        dst->b[23] = bb;
        ba = src->b[24];
        bb = src->b[25];
        dst->b[24] = ba;
        ba = src->b[26];
        dst->b[25] = bb;
        bb = src->b[27];
        dst->b[26] = ba;
        ba = src->b[28];
        dst->b[27] = bb;
        bb = src->b[29];
        dst->b[28] = ba;
        ba = src->b[30];
        dst->b[29] = bb;
        bb = src->b[31];
        dst->b[30] = ba;
        dst->b[31] = bb;
        wa = src->w[0];
        wb = src->w[1];
        dst->w[0] = wa;
        wa = src->w[2];
        dst->w[1] = wb;
        wb = src->w[3];
        dst->w[2] = wa;
        wa = src->w[4];
        dst->w[3] = wb;
        wb = src->w[5];
        dst->w[4] = wa;
        wa = src->w[6];
        dst->w[5] = wb;
        wb = src->w[7];
        dst->w[6] = wa;
        dst->w[7] = wb;
        ba = src->c;
        dst->c = ba;
        src++;
        dst++;
    }
    {
        PointerStateCopy *u = (PointerStateCopy *)(base + 0x320);
        PointerStateCopy *vv = (PointerStateCopy *)(base + 0x32C);
        vv->x = u->x;
        vv->y = u->y;
        vv->a = u->a;
        vv->b = u->b;
        vv->c = u->c;
    }
}
/** Reset the input snapshot before a dialog opens: clears the pointer copy, reloads
 *  the four controller configs and the pointer state (the original calls
 *  updatePointerState twice), then copies the current controller rows and the
 *  current pointer copy over the previous ones so the next poll sees no stale edge.
 *  The ping-pong temporaries are what the original source's inline copy expanded to. */
void resetInputState(void)
{
  float zero = 0.0f;
  ControllerInputState *currRows;
  ControllerInputState *prevRows;
  int controller;
  float nextValue;
  unsigned char byteValue;
  float value;
  unsigned char nextByte;
  int wordValue;
  int nextWord;
  sCurrPointerCopy.x = zero;
  sCurrPointerCopy.y = zero;
  sCurrPointerCopy.c = 0;
  sCurrPointerCopy.b = 0;
  sCurrPointerCopy.a = 0;
  updatePointerState(1); /* 1 = reload the four controller configs first */
  updatePointerState(1);
  currRows = sCurrControllerRows;
  prevRows = sPrevControllerRows;
  for (controller = 0; controller < 4; controller++)
  {
    float firstValue;
    firstValue = currRows->f[0];
    nextValue = currRows->f[1];
    value = firstValue;
    prevRows->f[0] = value;
    value = currRows->f[2];
    prevRows->f[1] = nextValue;
    nextValue = currRows->f[3];
    prevRows->f[2] = value;
    value = currRows->f[4];
    prevRows->f[3] = nextValue;
    nextValue = currRows->f[5];
    prevRows->f[4] = value;
    value = currRows->f[6];
    prevRows->f[5] = nextValue;
    nextValue = currRows->f[7];
    prevRows->f[6] = value;
    byteValue = currRows->b[0];
    prevRows->f[7] = nextValue;
    nextByte = currRows->b[1];
    prevRows->b[0] = byteValue;
    byteValue = currRows->b[2];
    prevRows->b[1] = nextByte;
    nextByte = currRows->b[3];
    prevRows->b[2] = byteValue;
    byteValue = currRows->b[4];
    prevRows->b[3] = nextByte;
    nextByte = currRows->b[5];
    prevRows->b[4] = byteValue;
    byteValue = currRows->b[6];
    prevRows->b[5] = nextByte;
    nextByte = currRows->b[7];
    prevRows->b[6] = byteValue;
    byteValue = currRows->b[8];
    prevRows->b[7] = nextByte;
    nextByte = currRows->b[9];
    prevRows->b[8] = byteValue;
    byteValue = currRows->b[10];
    prevRows->b[9] = nextByte;
    nextByte = currRows->b[11];
    prevRows->b[10] = byteValue;
    byteValue = currRows->b[12];
    prevRows->b[11] = nextByte;
    nextByte = currRows->b[13];
    prevRows->b[12] = byteValue;
    byteValue = currRows->b[14];
    prevRows->b[13] = nextByte;
    nextByte = currRows->b[15];
    prevRows->b[14] = byteValue;
    byteValue = currRows->b[16];
    prevRows->b[15] = nextByte;
    nextByte = currRows->b[17];
    prevRows->b[16] = byteValue;
    byteValue = currRows->b[18];
    prevRows->b[17] = nextByte;
    nextByte = currRows->b[19];
    prevRows->b[18] = byteValue;
    byteValue = currRows->b[20];
    prevRows->b[19] = nextByte;
    nextByte = currRows->b[21];
    prevRows->b[20] = byteValue;
    byteValue = currRows->b[22];
    prevRows->b[21] = nextByte;
    nextByte = currRows->b[23];
    prevRows->b[22] = byteValue;
    byteValue = currRows->b[24];
    prevRows->b[23] = nextByte;
    nextByte = currRows->b[25];
    prevRows->b[24] = byteValue;
    byteValue = currRows->b[26];
    prevRows->b[25] = nextByte;
    nextByte = currRows->b[27];
    prevRows->b[26] = byteValue;
    byteValue = currRows->b[28];
    prevRows->b[27] = nextByte;
    nextByte = currRows->b[29];
    prevRows->b[28] = byteValue;
    byteValue = currRows->b[30];
    prevRows->b[29] = nextByte;
    nextByte = currRows->b[31];
    prevRows->b[30] = byteValue;
    wordValue = currRows->w[0];
    prevRows->b[31] = nextByte;
    nextWord = currRows->w[1];
    prevRows->w[0] = wordValue;
    wordValue = currRows->w[2];
    prevRows->w[1] = nextWord;
    nextWord = currRows->w[3];
    prevRows->w[2] = wordValue;
    wordValue = currRows->w[4];
    prevRows->w[3] = nextWord;
    nextWord = currRows->w[5];
    prevRows->w[4] = wordValue;
    wordValue = currRows->w[6];
    prevRows->w[5] = nextWord;
    nextWord = currRows->w[7];
    prevRows->w[6] = wordValue;
    byteValue = currRows->c;
    currRows++;
    prevRows->w[7] = nextWord;
    prevRows->c = byteValue;
    prevRows++;
  }

  {
    unsigned char buttonC;
    unsigned char buttonB;
    unsigned char buttonA;
    float pointerY;
    float pointerX;
    pointerX = sCurrPointerCopy.x;
    pointerY = sCurrPointerCopy.y;
    buttonA = sCurrPointerCopy.a;
    buttonB = sCurrPointerCopy.b;
    buttonC = sCurrPointerCopy.c;
    sPrevPointerCopy.x = pointerX;
    sPrevPointerCopy.y = pointerY;
    sPrevPointerCopy.a = buttonA;
    sPrevPointerCopy.b = buttonB;
    sPrevPointerCopy.c = buttonC;
  }
}

#pragma push
#pragma scheduling invalid_target
#pragma processor 750
/* Scan the enabled input bindings for the first triggered control and write its descriptor (type, device, value, flag) into binding, returning 1; returns 0 when none is active. */ int getNextTriggeredInput(void *binding) {
    /* Scans the initialized table (0x18-byte entries) for the first enabled
     * entry whose input/state passes the type-specific checks, copies its id
     * and fields into arg0, and returns 1; returns 0 if none qualify. */
    extern const char **lbl_8055E5CC;
    extern int lbl_8055E5D0;
    extern const double lbl_80562460;
    extern const float lbl_80562468;
    extern void initInputBindings(void);
    extern void copyInputBinding(void *, const void *);
    extern int isSupportedBindingType(unsigned int *);
    extern int fn_801A8A10(void *);
    extern float fn_801A85E8(void *);
    extern double __fabs(double);
    struct {
        int unk0;
        int unk4;
        int unk8;
        unsigned char unkC;
    } local;
    int offset;
    int i;
    float value;

    initInputBindings();
    for (i = 0, offset = 0; i < lbl_8055E5D0; offset += 0x18, i++) {
        if (*(unsigned char *)((char *)lbl_8055E5CC + offset + 0x14) == 0) {
            local.unk4 = 0;
            local.unkC = 0;
            copyInputBinding(&local, (char *)lbl_8055E5CC + offset);
            if (local.unk0 != 5 && local.unk0 != 6) {
                if (isSupportedBindingType((unsigned int *)&local) != 0) {
                    if (((int (*)(void *))isControlValuePressed)(&local) != 0 && fn_801A8A10(&local) == 0) {
                        *(int *)binding = local.unk0;
                        *((int *)binding + 1) = local.unk4;
                        *((int *)binding + 2) = local.unk8;
                        *((unsigned char *)binding + 0xC) = local.unkC;
                        return 1;
                    }
                } else {
                    value = ((float (*)(void *))getInputValue)(&local);
                    if ((float)__fabs(fn_801A85E8(&local)) < lbl_80562460 && value > lbl_80562468) {
                        *(int *)binding = local.unk0;
                        *((int *)binding + 1) = local.unk4;
                        *((int *)binding + 2) = local.unk8;
                        *((unsigned char *)binding + 0xC) = local.unkC;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#pragma pop
void findInputBindingByName(void *, const char *);
#pragma dont_inline on
/* Look up the input binding named by bindingName and store it in the given
 * config slot (groupId, valueId). */
void saveControlBindingByName(int valueId, const char *bindingName, int groupId) {
    /* Look up the input binding whose display name is bindingName, then store
       the resolved key spec into the options entry (groupId, valueId). */
    struct {
        int type;    /* binding type, cleared to 0 when no entry matches */
        int unk4;    /* zeroed; findInputBinding never compares it */
        int value;   /* bound key code */
        char unk12;  /* trailing byte kept zeroed */
    } binding;

    binding.unk4 = 0;
    binding.unk12 = 0;
    findInputBindingByName(&binding, bindingName);
    saveControlBindingOption((const char *)&binding, valueId, groupId);
}
#pragma dont_inline reset

#pragma dont_inline on
#pragma cplusplus on
extern "C" void writeControlBindingText(char *dst, int len, const char *keySpec) {
    /* Copy a control's display text into dst (truncated to len-1, always NUL-terminated):
       the mapping-table text for its binding name, else the binding's id string,
       else "Unknown" when the key is not bound. */
    void *binding = findInputBinding(keySpec);

    if (binding != 0) {
        const char **mapping = findControlBindingByName(*(const char **)binding);
        if (mapping != 0) {
            const char *str = mapping[1];
            int remaining;
            char *out;
            out = dst;
            remaining = len;
            while ((signed char)(*out++ = *str++) != 0) {
                if (--remaining <= 0) {
                    out[-1] = 0;
                    break;
                }
            }
        } else {
            int remaining;
            char *out;
            const char *str;
            str = *(const char **)((char *)binding + 4);
            switch ((int)str) {
            case 0:
                str = (const char *)binding + 0x10;
                break;
            }
            out = dst;
            remaining = len;
            while ((signed char)(*out++ = *str++) != 0) {
                if (--remaining <= 0) {
                    out[-1] = 0;
                    break;
                }
            }
        }
    } else {
        const char *str = &lbl_8055A850;
        int remaining;
        char *out;
        out = dst;
        remaining = len;
        while ((signed char)(*out++ = *str++) != 0) {
            if (--remaining <= 0) {
                out[-1] = 0;
                break;
            }
        }
    }
    dst[len - 1] = 0;
}
#pragma cplusplus off
#pragma dont_inline reset

/* Re-enable keyboard input: clears gKeyboardInputDisabledFlag, the flag that makes
 * getInputValue ignore keyboard scan codes. Called when a session starts and ends. */
void reenableKeyboardInput(void) {
    extern char gKeyboardInputDisabledFlag;
    gKeyboardInputDisabledFlag = 0;
}

#pragma push
#pragma scheduling invalid_target
/* Return the normalized (0..1) value of an input binding: input[0] is the binding type, input[1] selects a 0x64-byte control record in gControllerConfig, input[2] the axis/key/bit within it. */ float getInputValue(input)
int *input;
{
    /* Return the normalized (0..1) value of an input binding. input[0] is the
     * binding type, input[1] selects a 0x64-byte control record in gControllerConfig
     * and input[2] is the axis/key/bit within it. Analog types read the record's
     * eight floats (clamped to zero or remapped as 0.5*(1 +/- value)); digital
     * types return the 1.0/0.0 constants lbl_8056246C / lbl_80562458. */
    unsigned char *configEntry;
    float *axisValues;
    float value;
    if (controlExists(input) == 0)
        return lbl_80562458;
    configEntry = (unsigned char *)gControllerConfig + input[1] * 0x64;
    axisValues = (float *)configEntry;
    switch (input[0]) {
    case 2: /* analog axis: the record's eight floats, selected by input[2] */
        switch (input[2]) {
        case 0: value = -axisValues[0]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 1: value = axisValues[0]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 2: value = -axisValues[1]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 3: value = axisValues[1]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 4: value = -axisValues[3]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 5: value = axisValues[3]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 6: value = -axisValues[2]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 7: value = axisValues[2]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 8: value = -axisValues[4]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 9: value = axisValues[4]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 10: value = -axisValues[5]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 11: value = axisValues[5]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 12: value = -axisValues[6]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 13: value = axisValues[6]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 14: value = -axisValues[7]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 15: value = axisValues[7]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 16: return lbl_80562468 * (lbl_8056246C - axisValues[0]);
        case 17: return lbl_80562468 * (lbl_8056246C - axisValues[1]);
        case 18: return lbl_80562468 * (lbl_8056246C - axisValues[3]);
        case 19: return lbl_80562468 * (lbl_8056246C - axisValues[2]);
        case 20: return lbl_80562468 * (lbl_8056246C - axisValues[4]);
        case 21: return lbl_80562468 * (lbl_8056246C - axisValues[5]);
        case 22: return lbl_80562468 * (lbl_8056246C - axisValues[6]);
        case 23: return lbl_80562468 * (lbl_8056246C - axisValues[7]);
        case 24: return lbl_80562468 * (lbl_8056246C + axisValues[0]);
        case 25: return lbl_80562468 * (lbl_8056246C + axisValues[1]);
        case 26: return lbl_80562468 * (lbl_8056246C + axisValues[3]);
        case 27: return lbl_80562468 * (lbl_8056246C + axisValues[2]);
        case 28: return lbl_80562468 * (lbl_8056246C + axisValues[4]);
        case 29: return lbl_80562468 * (lbl_8056246C + axisValues[5]);
        case 30: return lbl_80562468 * (lbl_8056246C + axisValues[6]);
        case 31: return lbl_80562468 * (lbl_8056246C + axisValues[7]);
        }
        break;
    case 3: /* per-axis button flag bytes at +0x20 */
        if (input[2] >= 0 && (unsigned int)input[2] < 0x20) {
            if ((configEntry + input[2])[0x20] != 0)
                return lbl_8056246C;
            return lbl_80562458;
        }
        break;
    case 4: /* button bitmask word at +0x40 */
        if (*(int *)(configEntry + 0x40) & input[2])
            return lbl_8056246C;
        return lbl_80562458;
    case 5: /* two special analog values held in sPointerState */
        switch (input[2]) {
        case 0: value = -*(float *)&sPointerState[0]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 1: value = *(float *)&sPointerState[0]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 2: value = -*(float *)&sPointerState[4]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 3: value = *(float *)&sPointerState[4]; if (lbl_80562458 > value) return lbl_80562458; return value;
        case 4: return lbl_80562468 * (lbl_8056246C - *(float *)&sPointerState[0]);
        case 5: return lbl_80562468 * (lbl_8056246C - *(float *)&sPointerState[4]);
        case 6: return lbl_80562468 * (lbl_8056246C + *(float *)&sPointerState[0]);
        case 7: return lbl_80562468 * (lbl_8056246C + *(float *)&sPointerState[4]);
        }
        break;
    case 6: /* three special digital flags held in sPointerState */
        switch (input[2]) {
        case 0:
            if (sPointerState[8] != 0) return lbl_8056246C;
            return lbl_80562458;
        case 2:
            if (sPointerState[9] != 0) return lbl_8056246C;
            return lbl_80562458;
        case 1:
            if (sPointerState[10] != 0) return lbl_8056246C;
            return lbl_80562458;
        }
        break;
    case 1: /* keyboard/action key, looked up in isKeyPressed's table */
        if (*(unsigned char *)&gKeyboardInputDisabledFlag == 0) {
            if (isKeyPressed(*(unsigned char *)(input + 2)) != 0)
                return lbl_8056246C;
            return lbl_80562458;
        }
        break;
    }
    return lbl_80562458;
}
#pragma scheduling 603
float fn_801A85E8(void *arg0)
{
  struct Row
  {
    float floats[8];
    unsigned char bytes[32];
    unsigned int words[8];
    unsigned char last;
  };
  struct Config
  {
    float value0;
    float value1;
    unsigned char flags[3];
  };
  struct Row *output;
  struct Config *config;
  struct Row *row;
  struct Row *source;
  volatile char *sourceBase;
  char *base;
  struct Config *active;
  struct Row snapshot;
  union 
  {
    unsigned int words[3];
    float values[2];
    unsigned char bytes[12];
  } saved;
  char index;
  float result;
  float copyF0;
  float copyF1;
  unsigned char copyB0;
  unsigned char copyB1;
  unsigned int copyW0_1;
  unsigned int copyW0_2;
  unsigned int copyW0_3;
  unsigned int copyW0_4;
  unsigned int copyW0_5;
  unsigned int copyW0_6;
  unsigned int copyW0_7;
  unsigned int copyW0_8;
  unsigned int copyW0_9;
  unsigned int copyW1;
  base = (char *) gControllerConfig;
  copyW0_1 = 1;
  if ((*((int *) arg0)) == copyW0_1)
  {
    return lbl_80562458;
  }
  index = *((int *) (((char *) arg0) + (4 & 0xFFFFFFFF)));
  row = (struct Row *) (base - (-(index * 0x64)));
  snapshot = *row;
  output = (struct Row *) (((char *) gControllerConfig) + (index * 0x64));
  sourceBase = ((volatile char *) base) + 0x190;
  source = (struct Row *) (sourceBase + (2 * ((index * 25) * 2)));
  row->floats[0] = *((volatile float *) (sourceBase + (index * 0x64)));
  copyF0 = source->floats[1];
  copyF1 = source->floats[2];
  output->floats[1] = copyF0;
  copyF0 = source->floats[3];
  output->floats[2] = copyF1;
  copyF1 = source->floats[4];
  output->floats[3] = copyF0;
  copyF0 = source->floats[5];
  output->floats[4] = copyF1;
  copyF1 = source->floats[6];
  output->floats[5] = copyF0;
  copyF0 = source->floats[7];
  output->floats[6] = copyF1;
  output->floats[7] = copyF0;
  copyB0 = source->bytes[0];
  copyB1 = source->bytes[1];
  output->bytes[0] = copyB0;
  copyB0 = source->bytes[2];
  output->bytes[1] = copyB1;
  copyB1 = (char) source->bytes[3];
  output->bytes[2] = copyB0; copyB0 = source->bytes[4]; output->bytes[3] = copyB1; copyB1 = source->bytes[5]; output->bytes[4] = copyB0; copyB0 = source->bytes[6]; output->bytes[5] = copyB1;
  copyB1 = source->bytes[7] & 0xFFFFFFFFu;
  output->bytes[6] = copyB0;
  copyB0 = source->bytes[8];
  output->bytes[7] = copyB1;
  copyB1 = source->bytes[9];
  output->bytes[8] = copyB0;
  copyB0 = source->bytes[10];
  output->bytes[9] = copyB1;
  copyB1 = source->bytes[11];
  output->bytes[10] = copyB0;
  copyB0 = source->bytes[12];
  output->bytes[11] = copyB1;
  copyB1 = (0, source->bytes[13]);
  output->bytes[12] = copyB0;
  copyB0 = source->bytes[14];
  output->bytes[13] = copyB1;
  copyB1 = source->bytes[15];
  output->bytes[14] = copyB0;
  copyB0 = source->bytes[16];
  output->bytes[15] = copyB1;
  copyB1 = source->bytes[17];
  output->bytes[16] = copyB0;
  copyB0 = source->bytes[18];
  output->bytes[17] = copyB1;
  copyB1 = (0, source->bytes[19]);
  output->bytes[18] = copyB0;
  copyB0 = source->bytes[20];
  output->bytes[19] = copyB1;
  copyB1 = source->bytes[21];
  output->bytes[20] = copyB0;
  copyB0 = source->bytes[22];
  output->bytes[21] = copyB1;
  copyB1 = source->bytes[23];
  output->bytes[22] = copyB0;
  copyB0 = source->bytes[24];
  output->bytes[23] = copyB1;
  copyB1 = source->bytes[25];
  output->bytes[24] = copyB0;
  copyB0 = source->bytes[26];
  output->bytes[25] = copyB1;
  copyB1 = source->bytes[27];
  output->bytes[26] = copyB0;
  copyB0 = source->bytes[28];
  output->bytes[27] = copyB1;
  copyB1 = source->bytes[29] & 0xFFFFFFFF;
  output->bytes[28] = copyB0;
  copyB0 = source->bytes[30];
  output->bytes[29] = copyB1;
  copyB1 = source->bytes[31] ^ 0;
  output->bytes[30] = copyB0;
  output->bytes[31] = copyB1;
  copyW0_2 = (0, source->words[0]);
  copyW1 = source->words[1];
  output->words[0] = copyW0_2;
  copyW0_3 = source->words[2];
  output->words[1] = copyW1;
  copyW1 = source->words[3];
  output->words[2] = copyW0_3;
  copyW0_4 = source->words[4];
  output->words[3] = copyW1;
  copyW1 = (0, source->words[5]);
  output->words[4] = copyW0_4;
  copyW0_5 = source->words[6];
  output->words[5] = copyW1;
  copyW1 = source->words[7];
  output->words[6] = copyW0_5;
  output->words[7] = copyW1;
  output->last = source->last;
  ;
  active = (struct Config *) (base + 0x32C);
  *((struct Config *) (&saved)) = *((struct Config *) (base + 0x320));
  ((struct Config *) (base + 0x320))->value0 = active->value0;
  ((struct Config *) (base + 0x320))->value1 = active->value1;
  ((struct Config *) (base + 0x320))->flags[0] = active->flags[0];
  ((struct Config *) (base + 0x320))->flags[1] = active->flags[1];
  ((struct Config *) (base + 0x320))->flags[2] = active->flags[2];
  result = getInputValue(arg0);
  row->floats[0] = snapshot.floats[0];
  copyF0 = snapshot.floats[1];
  copyF1 = snapshot.floats[2];
  output->floats[1] = copyF0;
  copyF0 = snapshot.floats[3];
  output->floats[2] = copyF1;
  copyF1 = snapshot.floats[4];
  output->floats[3] = copyF0;
  copyF0 = snapshot.floats[5];
  output->floats[4] = copyF1;
  copyF1 = snapshot.floats[6];
  output->floats[5] = copyF0;
  copyF0 = snapshot.floats[7];
  output->floats[6] = copyF1;
  output->floats[7] = copyF0;
  copyB0 = snapshot.bytes[0];
  copyB1 = snapshot.bytes[1];
  output->bytes[0] = copyB0;
  copyB0 = snapshot.bytes[2];
  output->bytes[1] = copyB1;
  copyB1 = snapshot.bytes[3];
  output->bytes[2] = copyB0;
  copyB0 = snapshot.bytes[4];
  output->bytes[3] = copyB1;
  copyB1 = snapshot.bytes[5];
  output->bytes[4] = copyB0;
  copyB0 = snapshot.bytes[6];
  output->bytes[5] = copyB1;
  copyB1 = snapshot.bytes[7];
  output->bytes[6] = copyB0;
  copyB0 = ((0, snapshot.bytes))[8];
  output->bytes[7] = copyB1;
  copyB1 = snapshot.bytes[9];
  output->bytes[8] = copyB0;
  copyB0 = snapshot.bytes[10];
  output->bytes[9] = copyB1;
  copyB1 = snapshot.bytes[11];
  output->bytes[10] = copyB0;
  copyB0 = snapshot.bytes[12];
  output->bytes[11] = copyB1;
  copyB1 = snapshot.bytes[13];
  output->bytes[12] = copyB0;
  copyB0 = snapshot.bytes[14];
  output->bytes[13] = copyB1;
  copyB1 = snapshot.bytes[15];
  output->bytes[14] = copyB0;
  copyB0 = snapshot.bytes[16];
  output->bytes[15] = copyB1;
  copyB1 = snapshot.bytes[17];
  output->bytes[16] = copyB0;
  copyB0 = snapshot.bytes[18];
  output->bytes[17] = copyB1;
  copyB1 = snapshot.bytes[19];
  output->bytes[18] = copyB0;
  copyB0 = snapshot.bytes[20];
  output->bytes[19] = copyB1;
  copyB1 = snapshot.bytes[21];
  output->bytes[20] = copyB0;
  copyB0 = snapshot.bytes[22];
  output->bytes[21] = copyB1;
  copyB1 = snapshot.bytes[23];
  output->bytes[22] = copyB0;
  copyB0 = snapshot.bytes[24];
  output->bytes[23] = copyB1;
  copyB1 = snapshot.bytes[25];
  output->bytes[24] = copyB0;
  copyB0 = snapshot.bytes[26];
  output->bytes[25] = copyB1;
  copyB1 = snapshot.bytes[27];
  output->bytes[26] = copyB0;
  copyB0 = snapshot.bytes[28];
  output->bytes[27] = copyB1;
  copyB1 = snapshot.bytes[29];
  output->bytes[28] = copyB0;
  copyB0 = snapshot.bytes[30];
  output->bytes[29] = copyB1;
  copyB1 = snapshot.bytes[31];
  output->bytes[30] = copyB0;
  output->bytes[31] = copyB1;
  copyW0_6 = snapshot.words[0];
  copyW1 = snapshot.words[1];
  output->words[0] = copyW0_6;
  copyW0_7 = snapshot.words[2];
  output->words[1] = copyW1;
  copyW1 = snapshot.words[3];
  output->words[2] = copyW0_7;
  copyW0_8 = snapshot.words[4];
  output->words[3] = copyW1;
  copyW1 = snapshot.words[5];
  output->words[4] = copyW0_8;
  copyW0_9 = snapshot.words[6];
  output->words[5] = copyW1;
  copyW1 = snapshot.words[7];
  output->words[6] = copyW0_9;
  output->words[7] = copyW1;
  output->last = snapshot.last;
  ((struct Config *) (base + 0x320))->value0 = saved.values[0];
  ((struct Config *) (base + 0x320))->value1 = saved.values[1];
  ((struct Config *) (base + 0x320))->flags[0] = saved.bytes[8];
  ((struct Config *) (base + 0x320))->flags[1] = saved.bytes[9];
  ((struct Config *) (base + 0x320))->flags[2] = saved.bytes[10];
  return result;
}
#pragma push
#pragma scheduling reset
int fn_801A8A10(void *arg0) {
    ControllerInputState snapshot;
    PointerStateCopy saved;
    int idx;
    int result;

    if (*(int *)arg0 == 1) {
        return 0;
    }

    idx = ((int *)arg0)[1];
    snapshot = sCurrControllerRows[idx];
    sCurrControllerRows[idx].f[0] = sPrevControllerRows[idx].f[0];
    saved = sCurrPointerCopy;
    sCurrControllerRows[idx].f[1] = sPrevControllerRows[idx].f[1];
    sCurrControllerRows[idx].f[2] = sPrevControllerRows[idx].f[2];
    sCurrControllerRows[idx].f[3] = sPrevControllerRows[idx].f[3];
    sCurrControllerRows[idx].f[4] = sPrevControllerRows[idx].f[4];
    sCurrControllerRows[idx].f[5] = sPrevControllerRows[idx].f[5];
    sCurrControllerRows[idx].f[6] = sPrevControllerRows[idx].f[6];
    sCurrControllerRows[idx].f[7] = sPrevControllerRows[idx].f[7];
    sCurrControllerRows[idx].b[0] = sPrevControllerRows[idx].b[0];
    sCurrControllerRows[idx].b[1] = sPrevControllerRows[idx].b[1];
    sCurrControllerRows[idx].b[2] = sPrevControllerRows[idx].b[2];
    sCurrControllerRows[idx].b[3] = sPrevControllerRows[idx].b[3];
    sCurrControllerRows[idx].b[4] = sPrevControllerRows[idx].b[4];
    sCurrControllerRows[idx].b[5] = sPrevControllerRows[idx].b[5];
    sCurrControllerRows[idx].b[6] = sPrevControllerRows[idx].b[6];
    sCurrControllerRows[idx].b[7] = sPrevControllerRows[idx].b[7];
    sCurrControllerRows[idx].b[8] = sPrevControllerRows[idx].b[8];
    sCurrControllerRows[idx].b[9] = sPrevControllerRows[idx].b[9];
    sCurrControllerRows[idx].b[10] = sPrevControllerRows[idx].b[10];
    sCurrControllerRows[idx].b[11] = sPrevControllerRows[idx].b[11];
    sCurrControllerRows[idx].b[12] = sPrevControllerRows[idx].b[12];
    sCurrControllerRows[idx].b[13] = sPrevControllerRows[idx].b[13];
    sCurrControllerRows[idx].b[14] = sPrevControllerRows[idx].b[14];
    sCurrControllerRows[idx].b[15] = sPrevControllerRows[idx].b[15];
    sCurrControllerRows[idx].b[16] = sPrevControllerRows[idx].b[16];
    sCurrControllerRows[idx].b[17] = sPrevControllerRows[idx].b[17];
    sCurrControllerRows[idx].b[18] = sPrevControllerRows[idx].b[18];
    sCurrControllerRows[idx].b[19] = sPrevControllerRows[idx].b[19];
    sCurrControllerRows[idx].b[20] = sPrevControllerRows[idx].b[20];
    sCurrControllerRows[idx].b[21] = sPrevControllerRows[idx].b[21];
    sCurrControllerRows[idx].b[22] = sPrevControllerRows[idx].b[22];
    sCurrControllerRows[idx].b[23] = sPrevControllerRows[idx].b[23];
    sCurrControllerRows[idx].b[24] = sPrevControllerRows[idx].b[24];
    sCurrControllerRows[idx].b[25] = sPrevControllerRows[idx].b[25];
    sCurrControllerRows[idx].b[26] = sPrevControllerRows[idx].b[26];
    sCurrControllerRows[idx].b[27] = sPrevControllerRows[idx].b[27];
    sCurrControllerRows[idx].b[28] = sPrevControllerRows[idx].b[28];
    sCurrControllerRows[idx].b[29] = sPrevControllerRows[idx].b[29];
    sCurrControllerRows[idx].b[30] = sPrevControllerRows[idx].b[30];
    sCurrControllerRows[idx].b[31] = sPrevControllerRows[idx].b[31];
    sCurrControllerRows[idx].w[0] = sPrevControllerRows[idx].w[0];
    sCurrControllerRows[idx].w[1] = sPrevControllerRows[idx].w[1];
    sCurrControllerRows[idx].w[2] = sPrevControllerRows[idx].w[2];
    sCurrControllerRows[idx].w[3] = sPrevControllerRows[idx].w[3];
    sCurrControllerRows[idx].w[4] = sPrevControllerRows[idx].w[4];
    sCurrControllerRows[idx].w[5] = sPrevControllerRows[idx].w[5];
    sCurrControllerRows[idx].w[6] = sPrevControllerRows[idx].w[6];
    sCurrControllerRows[idx].w[7] = sPrevControllerRows[idx].w[7];
    sCurrControllerRows[idx].c = sPrevControllerRows[idx].c;

    sCurrPointerCopy.x = sPrevPointerCopy.x;
    sCurrPointerCopy.y = sPrevPointerCopy.y;
    sCurrPointerCopy.a = sPrevPointerCopy.a;
    sCurrPointerCopy.b = sPrevPointerCopy.b;
    sCurrPointerCopy.c = sPrevPointerCopy.c;

    result = ((int (*)(void *))isControlValuePressed)(arg0);

    sCurrControllerRows[idx].f[0] = snapshot.f[0];
    sCurrControllerRows[idx].f[1] = snapshot.f[1];
    sCurrControllerRows[idx].f[2] = snapshot.f[2];
    sCurrControllerRows[idx].f[3] = snapshot.f[3];
    sCurrControllerRows[idx].f[4] = snapshot.f[4];
    sCurrControllerRows[idx].f[5] = snapshot.f[5];
    sCurrControllerRows[idx].f[6] = snapshot.f[6];
    sCurrControllerRows[idx].f[7] = snapshot.f[7];
    sCurrControllerRows[idx].b[0] = snapshot.b[0];
    sCurrControllerRows[idx].b[1] = snapshot.b[1];
    sCurrControllerRows[idx].b[2] = snapshot.b[2];
    sCurrControllerRows[idx].b[3] = snapshot.b[3];
    sCurrControllerRows[idx].b[4] = snapshot.b[4];
    sCurrControllerRows[idx].b[5] = snapshot.b[5];
    sCurrControllerRows[idx].b[6] = snapshot.b[6];
    sCurrControllerRows[idx].b[7] = snapshot.b[7];
    sCurrControllerRows[idx].b[8] = snapshot.b[8];
    sCurrControllerRows[idx].b[9] = snapshot.b[9];
    sCurrControllerRows[idx].b[10] = snapshot.b[10];
    sCurrControllerRows[idx].b[11] = snapshot.b[11];
    sCurrControllerRows[idx].b[12] = snapshot.b[12];
    sCurrControllerRows[idx].b[13] = snapshot.b[13];
    sCurrControllerRows[idx].b[14] = snapshot.b[14];
    sCurrControllerRows[idx].b[15] = snapshot.b[15];
    sCurrControllerRows[idx].b[16] = snapshot.b[16];
    sCurrControllerRows[idx].b[17] = snapshot.b[17];
    sCurrControllerRows[idx].b[18] = snapshot.b[18];
    sCurrControllerRows[idx].b[19] = snapshot.b[19];
    sCurrControllerRows[idx].b[20] = snapshot.b[20];
    sCurrControllerRows[idx].b[21] = snapshot.b[21];
    sCurrControllerRows[idx].b[22] = snapshot.b[22];
    sCurrControllerRows[idx].b[23] = snapshot.b[23];
    sCurrControllerRows[idx].b[24] = snapshot.b[24];
    sCurrControllerRows[idx].b[25] = snapshot.b[25];
    sCurrControllerRows[idx].b[26] = snapshot.b[26];
    sCurrControllerRows[idx].b[27] = snapshot.b[27];
    sCurrControllerRows[idx].b[28] = snapshot.b[28];
    sCurrControllerRows[idx].b[29] = snapshot.b[29];
    sCurrControllerRows[idx].b[30] = snapshot.b[30];
    sCurrControllerRows[idx].b[31] = snapshot.b[31];
    sCurrControllerRows[idx].w[0] = snapshot.w[0];
    sCurrControllerRows[idx].w[1] = snapshot.w[1];
    sCurrControllerRows[idx].w[2] = snapshot.w[2];
    sCurrControllerRows[idx].w[3] = snapshot.w[3];
    sCurrControllerRows[idx].w[4] = snapshot.w[4];
    sCurrControllerRows[idx].w[5] = snapshot.w[5];
    sCurrControllerRows[idx].w[6] = snapshot.w[6];
    sCurrControllerRows[idx].w[7] = snapshot.w[7];
    sCurrControllerRows[idx].c = snapshot.c;

    sCurrPointerCopy.x = saved.x;
    sCurrPointerCopy.y = saved.y;
    sCurrPointerCopy.a = saved.a;
    sCurrPointerCopy.b = saved.b;
    sCurrPointerCopy.c = saved.c;

    return result;
}
#pragma pop
/* Reports whether the control this call is watching is held past the 0.2 travel
 * threshold: getInputValue (handed the input spec in r3) gives the control's
 * 0..1 value, so anything above the threshold counts as a press. */
int isControlValuePressed(void) {
    return getInputValue() > inputPressThreshold;
}

#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
/* Rising-edge detector: for analog input types 1-6, report 1 once when the control crosses its press threshold, latching until the input drops back. */ int inputPressedOnce(void *trigger) {
    /* Rising-edge detector: for input types 1-6, report 1 once when the monitored analog input
     * crosses its threshold (isControlValuePressed), latching the +0xC flag until the input drops back. */
    int inputType = *(int *)trigger;
    unsigned char *latched = (unsigned char *)((char *)trigger + 0xC);
    switch (inputType) {
    case 1: case 2: case 3: case 4: case 5: case 6:
        if (isControlValuePressed() != 0) {
            if (*latched == 0) {
                *latched = 1;
                return 1;
            }
            break;
        }
        *latched = 0;
        return 0;
    default:
        break;
    }
    return 0;
}
#pragma dont_inline reset
#pragma pop
#define SUPPORTED_TYPE_MASK 0x2D /* bit (type-1) set for each supported binding/subobject type: 1, 3, 4, 6 */
/* Return 1 if the 1-based input/subobject type at `type` is one of the supported types selected by SUPPORTED_TYPE_MASK; 0 otherwise. */ int isSupportedBindingType(unsigned int *type) {
    /* Return 1 if the 1-based input/subobject type at `type` is one of the
     * supported types selected by SUPPORTED_TYPE_MASK; 0 otherwise. */
    unsigned int typeIndex = *type - 1;
    int isValid = 0;
    if (typeIndex > 5)
        goto done;
    if (!((1U << typeIndex) & SUPPORTED_TYPE_MASK))
        goto done;
    isValid = 1;
done:
    return isValid;
}
#pragma push
#pragma scheduling invalid_target
/* ControlExists: report whether the control described by `control` (input type,
 * device index, axis/button code) exists on that device, using the per-device
 * axis and button presence masks held in the control-state table. */
int controlExists(int *__restrict control) {
#define Panic Abend_Panic
    struct ControlFlags {
        unsigned int axisMask;   /* +0x00 one bit per analog axis/direction */
        unsigned int buttonMask; /* +0x04 one bit per digital button */
        unsigned int unk08;
        unsigned int unk0C;
    };
    struct ControlState {
        unsigned char pad[0x44];
        struct ControlFlags flags;
        unsigned char pad2[0x64 - 0x54];
    };
    extern char sUnhandledAxisMsg[];
    extern void Panic(const char *, ...);

    /* control[0]: binding type, control[1]: controller index, control[2]: axis/button code. */
    int inputType = control[0];
    int deviceIndex = control[1];
    struct ControlState *deviceEntry = &((struct ControlState *)gControllerConfig)[deviceIndex];
    struct ControlFlags flags = deviceEntry->flags;

    if (inputType == 4) {
        return (flags.axisMask >> 15) & 1;
    }
    if (inputType == 3) {
        unsigned int button = flags.buttonMask & (1 << control[2]);
        return (unsigned int)(-button | button) >> 31;
    }
    if (inputType == 2) {
        unsigned int axis = control[2];
        switch (axis) {
        case 0:
        case 1:
        case 16:
        case 24:
            return flags.axisMask & 1;
        case 2:
        case 3:
        case 17:
        case 25:
            return (flags.axisMask >> 1) & 1;
        case 4:
        case 5:
        case 18:
        case 26:
            return (flags.axisMask >> 3) & 1;
        case 6:
        case 7:
        case 19:
        case 27:
            return (flags.axisMask >> 2) & 1;
        case 8:
        case 9:
        case 20:
        case 28:
            return (flags.axisMask >> 4) & 1;
        case 10:
        case 11:
        case 21:
        case 29:
            return (flags.axisMask >> 5) & 1;
        case 12:
        case 13:
        case 22:
        case 30:
            return (flags.axisMask >> 6) & 1;
        case 14:
        case 15:
        case 23:
        case 31:
            return (flags.axisMask >> 7) & 1;
        default:
            Panic(sUnhandledAxisMsg, control[2]);
            return 0;
        }
    }
    return (unsigned int)(-inputType | inputType) >> 31;
#undef Panic
}
extern void initInputBindings(void);
extern void findInputBindingByName(void *, const char *);
extern void *findInputBinding(const char *);
extern void copyInputBinding(void *, const void *);
extern int stricmp(const char *, const char *);
extern const char *gControlBindingTable[];
extern const char **lbl_8055E5CC;
extern int lbl_8055E5D0;
extern char *strncpy(char *, const char *, unsigned int);
#define INPUT_BINDING_MAX_INDEX 0x15 /* highest valid index into the 22-entry input binding name table */

/* Lazily build the input-binding name table, then return the highest valid binding index (0x15). */
int getMaxControlBindingIndex(void) {
    initInputBindings();
    return INPUT_BINDING_MAX_INDEX;
}

void fn_801A9050(void *arg0, int arg1) {
    struct Zeros {
        int a, b, c, d, e, f, g, h;
    };
    volatile struct Zeros z;
    int zero;
    zero = 0;
    z.a = zero; z.b = zero; z.c = zero; z.d = zero;
    z.e = zero; z.f = zero; z.g = zero; z.h = zero;
    findInputBindingByName(arg0, gControlBindingTable[arg1 * 2]);
}
/* Copies the display name of the input binding matching keySpec into outName, truncating to maxLen and always NUL-terminating. */
/* Copies the display name of the input binding matching keySpec into outName, truncating to maxLen and always NUL-terminating. */ void getInputBindingName(char *outName, int maxLen, const char *keySpec) {
    const InputBinding *entry = (const InputBinding *)findInputBinding(keySpec);
    if (entry != 0)
        strncpy(outName, entry->name, maxLen);
    else
        outName[0] = 0;
    outName[maxLen - 1] = 0;
}

#pragma push
#pragma scheduling invalid_target
/* Finds the input binding whose display name matches `name` in the table built
 * by initInputBindings and copies its type/value into `out` (via copyInputBinding); if no
 * entry matches, clears out's type field to 0. */
void findInputBindingByName(void *outBinding, const char *name) {
    int bindingOffset;
    int index;

    initInputBindings();
    index = 0;
    bindingOffset = 0;
    for (; index < gInputBindingCount; index++) {
        if (stricmp(((const InputBinding *)((const char *)gInputBindingTable + bindingOffset))->name, name) == 0) {
            copyInputBinding(outBinding, (const char *)gInputBindingTable + index * 0x18);
            return;
        }
        bindingOffset += 0x18;
    }
    *(int *)outBinding = 0;
}
#pragma pop
/* Copy an input binding (type at +8, payload at +0xC) from src into dst; type 1 stores payload as a byte, other handled types store it as an int. */
/* Copies an InputBinding's type (+0x8) and bound value (+0xC) from entry into outEntry; type 1 (key) stores the value as a byte, the other handled types (2..6) as a word. Used to snapshot a table entry into a local. */ void copyInputBinding(void *outEntry, const void *entry) {
    int type = *(const int *)((const char *)entry + 8);
    *(int *)outEntry = type;
    switch (type) {
    case 2:
        *(int *)((char *)outEntry + 8) = *(const int *)((const char *)entry + 0xC);
        return;
    case 3:
        *(int *)((char *)outEntry + 8) = *(const int *)((const char *)entry + 0xC);
        return;
    case 5:
        *(int *)((char *)outEntry + 8) = *(const int *)((const char *)entry + 0xC);
        return;
    case 6:
        *(int *)((char *)outEntry + 8) = *(const int *)((const char *)entry + 0xC);
        return;
    case 4:
        *(int *)((char *)outEntry + 8) = *(const int *)((const char *)entry + 0xC);
        return;
    case 1:
        *(unsigned char *)((char *)outEntry + 8) = *(const int *)((const char *)entry + 0xC);
        return;
    }
}

#pragma push
#pragma scheduling invalid_target
void *findInputBinding(const char *arg0) {
    /* Find the input-binding table entry matching `keySpec` (same binding type and
     * key/axis code); returns a pointer to that InputBinding, or 0 if the key is not bound. */
    extern int lbl_8055E5D0;
    extern const char **lbl_8055E5CC;
    const InputKeySpec *keySpec = (const InputKeySpec *)arg0;
    const char *entry;
    const char **tableBase;
    int index;
    int count;
    int type;

    initInputBindings();
    count = *(volatile int *)&lbl_8055E5D0;
    index = 0;
    entry = (const char *)(tableBase = *(const char **volatile *)&lbl_8055E5CC);
    for (; index < count; index++) {
        type = keySpec->type;
        if (type == *(int *)(entry + 8)) {
            switch (type) {
            case 4: goto check_word_b;
            case 2: goto check_word_a;
            case 3: goto check_word_c;
            case 5: goto check_word_d;
            case 6: goto check_word_e;
            case 1: goto check_byte;
            default: goto next;
            }
check_word_a:
            if (keySpec->value == *(int *)(entry + 0xC))
                return (char *)tableBase + index * 0x18;
            goto next;
check_word_b:
            if (keySpec->value == *(int *)(entry + 0xC))
                return (char *)tableBase + index * 0x18;
            goto next;
check_word_c:
            if (keySpec->value == *(int *)(entry + 0xC))
                return (char *)tableBase + index * 0x18;
            goto next;
check_word_d:
            if (keySpec->value == *(int *)(entry + 0xC))
                return (char *)tableBase + index * 0x18;
            goto next;
check_word_e:
            if (keySpec->value == *(int *)(entry + 0xC))
                return (char *)tableBase + index * 0x18;
            goto next;
check_byte:
            if (*(const unsigned char *)&keySpec->value == (unsigned char)*(int *)(entry + 0xC))
                return (char *)tableBase + index * 0x18;
        }
next:
        entry += 0x18;
    }
    return 0;
}
#pragma pop
