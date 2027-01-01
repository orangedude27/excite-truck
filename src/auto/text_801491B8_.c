// Code of main that had no source file yet: decomp.wtf gave it this one.

#include <types.h>
#include <stdarg.h>
typedef int M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((char *)(expr) + (offset)))
typedef struct { void *pad[6]; void (*call)(void *, f32); } Vtbl18_80149F2C;
extern f32 lbl_80561654, lbl_80561658, sOnePointTwoFive, lbl_80561660, lbl_80561664;
extern f32 lbl_80561668, lbl_8056166C, lbl_80561670, lbl_80561674, lbl_80561678, lbl_8056167C;
extern f32 lbl_80561648, sOneScale, sTimerStep;
extern f32 lbl_80559EB8;
extern void fn_801683F4(void *, s32);
extern f32 floorFloat(f32);
extern s32 roundHalfAwayFromZero(f32);
extern void invalidateWidget(void *);
extern void MRModel_SetInstanceTransform(s32, f32 *);
extern s32 iterGetCurrentNodeB(void *);
extern s32 advanceListIterator(void *);
extern void appendNodeToList(void *, void *);
extern void stampNodeTimestamp(void *);
extern void removeNodeFromList(void *);
extern s32 iterGetCurrentNode(void *);
extern s32 getEventType(void *);
extern f32 getSlipAngle(void *);
extern f32 getEventCount(void *);
extern u8 isNodeFlag5Set(void *);
extern u8 getNodeActiveFlag(void *);
extern void advanceActiveTimer(void *);
extern s32 iterGetCurrentNodeC(void *);
extern void initChildListIterator(void *, void *, s32);
extern s32 getEventField108(void *);
extern f32 getScaledTimerValue(void *);
extern void advanceScaledTimer(void *);
extern s32 isNearlyZero(f32);
extern int drawEntryText();
extern u8 *__AXGetStackHead();
extern void formatGroupedInt(void *, s32, s32);
extern void formatScoreText(void *, s32, s32);
extern u8 *getOrdinalText(s32);
extern u8 *getLocalizedText(void *);
extern void startArtAnim(s32, s32);
extern void pauseArtAnim(s32, s32);
extern void resumeArtAnim(s32, s32);
extern void advanceAnimPlayer(s32);
extern s32 getGradeRank(s32);
extern s32 boundedSprintf(void *, s32, ...);
extern void Abend_Log(void *, ...);
extern void resetAnimPlayer(void *);
extern s32 getRecordPlayerCount(void);
extern u8 hiScoreTargetStrings[];
extern u8 lbl_8032E1E4[];
extern u8 lbl_8032E1D8[];
extern u8 lbl_8032E1CC[];
extern u8 lbl_80559FB8[];
extern s32 gFrameCount;
extern f32 sCurrentGameTime, lbl_8056163C, sOneScale;
extern u8 sFmtInt;
extern u8 sDashText;
extern u8 sEmptyText;
#define sFmtInt (&sFmtInt)
#define sDashText (&sDashText)
#define sEmptyText (&sEmptyText)
/* copy at most n chars, always terminated; macro keeps source-first evaluation order */
#define strCopyNTerminated(d, s, cnt) do { \
    const u8 *sp_ = (s); \
    int n_; \
    u8 *dp_ = (d); \
    n_ = (cnt); \
    while ((s8)(*dp_++ = *sp_++) != 0) { \
        if (--n_ <= 0) { \
            dp_[-1] = 0; \
            break; \
        } \
    } \
} while (0)
#include "revolution/MTX/mtxtypes.h"
typedef struct { void *pad[3]; void *(*get)(void *, int); } IterFC;
typedef struct { void *pad[3]; int (*has)(void *, void *); void *(*next)(void *, void *); } IterFD;
typedef struct { void *pad[15]; int (*has)(void *, void *); void *(*value)(void *, void *); } IterFE;
typedef struct { void *pad[14]; void *(*begin)(void *, void *, void *); } ObjFA;
typedef struct { float x,y,z,w; u8 flag; } EntryFC;
extern f32 dotProduct3(f32,f32,f32,f32,f32,f32);
static inline void MatrixMul80151E60(f32 *dst, const f32 *left, const f32 *right) {
 if (dst == right || dst == left) {
 f32 t0 = dotProduct3(left[0],right[0],left[3],right[1],left[6],right[2]);
 f32 t3 = dotProduct3(left[0],right[3],left[3],right[4],left[6],right[5]);
 f32 t6 = dotProduct3(left[0],right[6],left[3],right[7],left[6],right[8]);
 f32 t1 = dotProduct3(left[1],right[0],left[4],right[1],left[7],right[2]);
 f32 t4 = dotProduct3(left[1],right[3],left[4],right[4],left[7],right[5]);
 f32 t7 = dotProduct3(left[1],right[6],left[4],right[7],left[7],right[8]);
 f32 t2 = dotProduct3(left[2],right[0],left[5],right[1],left[8],right[2]);
 f32 t5 = dotProduct3(left[2],right[3],left[5],right[4],left[8],right[5]);
 f32 t8 = dotProduct3(left[2],right[6],left[5],right[7],left[8],right[8]);
 dst[0]=t0;
 dst[3]=t3;
 dst[6]=t6;
 dst[1]=t1;
 dst[4]=t4;
 dst[7]=t7;
 dst[2]=t2;
 dst[5]=t5;
 dst[8]=t8;
 } else {
 dst[0]=dotProduct3(left[0],right[0],left[3],right[1],left[6],right[2]);
 dst[3]=dotProduct3(left[0],right[3],left[3],right[4],left[6],right[5]);
 dst[6]=dotProduct3(left[0],right[6],left[3],right[7],left[6],right[8]);
 dst[1]=dotProduct3(left[1],right[0],left[4],right[1],left[7],right[2]);
 dst[4]=dotProduct3(left[1],right[3],left[4],right[4],left[7],right[5]);
 dst[7]=dotProduct3(left[1],right[6],left[4],right[7],left[7],right[8]);
 dst[2]=dotProduct3(left[2],right[0],left[5],right[1],left[8],right[2]);
 dst[5]=dotProduct3(left[2],right[3],left[5],right[4],left[8],right[5]);
 dst[8]=dotProduct3(left[2],right[6],left[5],right[7],left[8],right[8]);
 }
}


typedef struct { s32 a, b, c, d; f32 e, f; s32 g; } Copy8014C6F0;
/* One line of the game's on-screen text, as the printers of text_80144F40.cpp
 * draw it: the TextEntry80145C08 block drawTextEntry reads (see the comment there
 * for the fields) plus the string pointer at +0x1C that drawEntryText hands to
 * it.  x, y and scale are floats, but a copy of an entry moves them as raw
 * words - it never converts them. */
typedef struct {
    s32 id;            /* +0x00 "name" */
    u32 x;             /* +0x04 f32 screen x */
    u32 y;             /* +0x08 f32 screen y */
    s32 justification; /* +0x0C "elem_just" */
    f32 scale;         /* +0x10 scale (the drawer of drawTextEntry reads it as alpha) */
    s32 fontId;        /* +0x14 font the drawer picks */
    u32 color;         /* +0x18 colour, packed by packRGBAColor */
    const char *text;  /* +0x1C string to draw */
} TextEntry8014C920;
typedef struct { f32 m[12]; } Matrix801533E8;
typedef struct { f32 pos[3]; f32 velocity[3]; s16 angle; s32 value; } Event80155700;
extern u8 lbl_80559FB8[1];
extern f32 lbl_8056172C, lbl_80561730;
extern s32 isSceneActive(void);
extern void appendObjectEventRecord(s32, void *, s32);
extern void requestTruckInvulnerableSound(void *);
extern void dispatchChallengeSubTask(s32, s32, s32);
extern void Sound3D_setAuxGroup(void *, s32, s32);
static inline void Transform801533E8(f32 *dst, const f32 *src, const f32 *m) {
    if (dst == src) {
        f32 x = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
        f32 y = src[2] * m[7] + (src[0] * m[1] + src[1] * m[4]);
        f32 z = src[2] * m[8] + (src[0] * m[2] + src[1] * m[5]);
        dst[0] = x; dst[1] = y; dst[2] = z;
    } else {
        dst[0] = src[2] * m[6] + (src[0] * m[0] + src[1] * m[3]);
        dst[1] = src[2] * m[7] + (src[0] * m[1] + src[1] * m[4]);
        dst[2] = src[2] * m[8] + (src[0] * m[2] + src[1] * m[5]);
    }
}

extern s32 lbl_8032E1A0[];
extern f32 lbl_80561648;
extern f32 lbl_8056171C;
extern f32 lbl_805616CC;
extern s32 lbl_8055E244;
extern s32 lbl_8055E248;
extern s32 betamasterFontTexture;
extern void *betamasterInstance;
extern u8 betamasterVTable[];
typedef struct { void *pad[2]; void (*destroy)(void *, int); } VTable8014E9C4;
typedef struct { VTable8014E9C4 *vtable; } Object8014E9C4;

extern s32 raceLayout1P;
extern s32 raceLayout2P;
extern s32 getRecordPlayerCount(void);
extern s32 GetRacerCount(void);
extern s32 getPlayerConfigLong(s32);
extern s32 GetPlayerCarIndex(s32);
extern s32 fn_8014CA48(s32, s32, s32);
extern s32 fn_8014AFD4(void *, void *, s32);
extern s32 updateAwardEntryDisplay(s32);
extern void *destroyEntrySetHolder(void **, int);
// split_file divides it into the game's real files (file_status shows its range).

extern void *getDeitySlotThunk(s32);
typedef struct {
    void *pad[4];
    s32 (*fn)(void);
} VTable8014ACD8;
typedef struct {
    VTable8014ACD8 *vtable;
    u8 pad[0x20];
    s32 state;
    u8 flags;
} Obj8014ACD8;

extern s32 createChallengeSubTaskManager(void);
extern void constructDefaultSubtaskTmgr(s32);
extern s32 getDeitySlotCount(void);
extern s32 isArenaEventActive(void);
extern s32 gCarTable[];
#define CAR_TYPE_RACER 0x50 /* racer/player vehicle type carried at +0x1F0 of a car */
extern void competitorResultTableThunk(void);
extern s32 strBetaRaceFillResults[];
extern s32 strCarScored[];
extern s32 gCarCount;
typedef struct {
    s32 pad[8];
    s32 (*fn)(void *, s32);
} VTable80154618;
#pragma cplusplus on
class TObj80154618 {
public:
    virtual void d0(); virtual void d1(); virtual void d2();
    virtual void d3(); virtual void d4(); virtual void d5();
    virtual int f6(int);
    virtual void d7();
    virtual int f8(int);
};
class Dummy_8015180C {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
      virtual void d4(); virtual void d5();
      virtual void call(s32, f32);
};
class Cleanup8014E9C4 {
public:
    virtual void destroy(int);
};
class Dummy_80149274 {
public:
    virtual void d0();
    virtual void d1();
    virtual s32 d2();
};

class Iter_8014E1D0 {
public:
    virtual void *open(char *);
    virtual int has(char *);
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void *next(char *);
    virtual s32 get(char *, s32);
};
class Layout_8014CA48 {
public:
    virtual void d0();
    virtual void *text(void *);
    virtual void *rect(void *);
    virtual void load(void *);
};
#pragma cplusplus off
extern u8 hiScoreTargetStrings[];
extern void *getValueFile(void *);
extern void releaseValueFile(void *);
extern void *operatorNewArray(s32, void *);
extern f32 lbl_8056163C, sOneScale, lbl_80561670, lbl_805616C8;
extern f64 sOneDouble;
extern f64 fmodThunk(f64, f64);
extern s32 hudDrawWidgetArt(void *, void *, void *, s32);
extern s32 lerpPackedColor(s32, s32, f32, f32, f32, f32);
typedef struct { s32 v[4]; } S4_80149234;
typedef struct { s32 v[4]; } ColorQuad;
extern s32 sColorPalette[];
extern f32 sZeroDepth;
extern f64 lbl_805615D8;
extern f32 sByteClampMax;
extern f32 lbl_8056162C;
extern f32 lbl_80561630;
extern f32 lbl_80561634;
extern f32 sCurrentGameTime;
typedef struct { void *pad[14]; s32 (*fn7)(void); } VTableE708;
typedef struct { VTableE708 *vtable; } ObjE708;

extern s32 getRecordEntryCount(void);
extern f32 getGameTimeSeconds(void);
extern void applyEffectTimeline(void *);
extern void __array_delete(void *, void *, s32, s32);
extern f32 lbl_80561648, lbl_80561688, lbl_805616C0, lbl_805616C4;
extern u8 lbl_8032E190[];
extern s32 freeObjectIfRequested(s32, s32);
extern void fn_80128668(void *);
/* Clearing/deleting destructor-style helper: zeros the first three 32-bit fields of the object, frees it via fn_80128668 when deletingFlag > 0, and returns the object. (renames unavailable: destroyStringObject) */
/* Global-object destructor for the inline-buffer string: zeroes its buf/len/cap header, then operator-deletes it when shouldDelete > 0. */ void *destroyStringObject(void *str, s32 shouldDelete) {
    if (str != 0) {
        if (str != 0) {
            *(s32 *)str = 0;
            *((s32 *)str + 1) = 0;
            *((s32 *)str + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(str);
    }
    return str;
}

/* Advance the object's 4-entry palette color index (0..3) to the next entry, wrapping at 4. */ void advancePaletteColorIndex(int *object) {
    /* Advance the object's 4-entry palette color index (0..3) to the next entry, wrapping at 4. */
    object[1] = (object[1] + 1) % 4;
}

/* Returns the packed color from the 4-entry palette selected by the widget's color index (0-3). */ s32 getPaletteColor(void *widget) {
    /* Returns the color from the 4-entry palette at sColorPalette selected by the object's color-index field. */
    ColorQuad colors;
    colors = *(ColorQuad *)sColorPalette;
    return colors.v[((s32 *)widget)[1]];
}

extern s32 lbl_8055E240;
extern f32 sTwoPlayerLayoutValue, sDefaultLayoutValue;
#pragma cplusplus on
/* Return the color source's packed color with each RGB byte reduced to 7 bits (high bit cleared). */ extern "C" s32 getColor7Bit(Dummy_80149274 *colorSource) {
    /* Return the source's packed color with the high bit cleared on each of the
     * three low (RGB) bytes, converting 8-bit channels to 7-bit. */
    return colorSource->d2() & 0xFF7F7F7F;
}
#pragma cplusplus off
/* Adjusts the byte field at offset 0x18 of an indexed sub-object by a delta and clamps it to [0, 255]. */
/* Add *deltaPtr to the byte field at offset 0x18 of the indexed sub-object and clamp it to [0, 255]. */ void adjustByteFieldClamped(void *widget, f32 *deltaPtr, s32 index) {
    u8 *obj = (u8 *)(index + ((s32 *)widget)[1]);
    f32 clampedValue = sByteClampMax;
    f32 delta = *deltaPtr;
    f32 newValue = delta + (f32)obj[0x18];
    clampedValue = (clampedValue < newValue) ? clampedValue : newValue;
    clampedValue = (clampedValue > sZeroDepth) ? clampedValue : sZeroDepth;
    obj[0x18] = (u8)(s32)clampedValue;
}

extern s32 sColorNameTable[];
/* Returns the indexed entry from a 4-element table selected by the object's index field. */
/* Returns the color-name string ("Blue"/"Green"/"Red"/"Alpha") selected by the widget's color index (0-3). */ s32 getColorName(void *widget) {
    ColorQuad names;
    names = *(ColorQuad *)sColorNameTable;
    return names.v[((s32 *)widget)[1]];
}

/* Step the object's second-palette color index to the next of its 4 entries, wrapping at 4. */ void advancePaletteColorIndexB(int *widget) {
    /* Advance the object's table index (0..3) to the next entry, wrapping at 4. */
    widget[1] = (widget[1] + 1) % 4;
}

extern s32 sColorPaletteB[];
/* Returns the color from the second 4-entry palette (sColorPaletteB) selected by the widget's color-index field. */
/* Return the color from the second 4-entry palette selected by the widget's color-index field. */ s32 getPaletteColorB(void *object) {
    S4_80149234 tableCopy;
    tableCopy = *(S4_80149234 *)sColorPaletteB;
    return tableCopy.v[((s32 *)object)[1]];
}

#pragma cplusplus on
/* Return the color source's packed color with each RGB byte reduced to 7 bits (high bit cleared). */ extern "C" s32 getColor7BitB(Dummy_80149274 *colorSource) {
    /* Return the source's packed color with the high bit cleared on each of the
     * three low (RGB) bytes, converting 8-bit channels to 7-bit. */
    return colorSource->d2() & 0xFF7F7F7F;
}
#pragma cplusplus off
/* Adjusts the byte field at offset 0x18 of an indexed sub-object by a delta and clamps it to [0, 255]. */
/* Add *deltaPtr to the byte field at offset 0x18 of the indexed sub-object and clamp it to [0, 255]. */ /* Adds a float delta to the byte field at +0x18 of an indexed sub-object and clamps the result to [0, 255]. */ void adjustByteFieldClampedB(void *widget, f32 *deltaPtr, s32 index) {
    u8 *obj = (u8 *)(index + ((s32 *)widget)[1]);
    f32 clampedValue = sByteClampMax;
    f32 delta = *deltaPtr;
    f32 newValue = delta + (f32)obj[0x18];
    clampedValue = (clampedValue < newValue) ? clampedValue : newValue;
    clampedValue = (clampedValue > sZeroDepth) ? clampedValue : sZeroDepth;
    obj[0x18] = (u8)(s32)clampedValue;
}

extern s32 sColorNameTableB[];
/* Return a table entry selected by the object's index field. */
/* Returns the color-name string ("Blue"/"Green"/"Red"/"Alpha") selected by the widget's color index (0-3), from a second copy of the name table. */ s32 getColorNameB(void *widget) {
    S4_80149234 names;
    names = *(S4_80149234 *)sColorNameTableB;
    return names.v[((s32 *)widget)[1]];
}

/* Return the packed 0xAARRGGBB constant 0xFF00FF00 (opaque green). */ s32 getOpaqueGreenColor(void) {
    /* Return the packed color 0xFF00FF00 - opaque green in 0xAARRGGBB form. */
    return 0xFF00FF00;
}

/* Add the 2D vector *delta to elements 1 and 2 (y, z) of the 3D vector *vec. */ void addVec2ToVec(void *unused, f32 *delta, f32 *vec) {
    /* Add the 2D vector *delta to elements 1 and 2 of the 3D vector *vec. */
    f32 y = vec[1] + delta[0];
    f32 z = vec[2] + delta[1];
    vec[1] = y;
    vec[2] = z;
}

extern unsigned long sMoveNameString;
// Getter returning a pointer to the "Move" name string (sMoveNameString).
/* Returns the "Move" name string used by the move-selection UI. */ unsigned long *getMoveName(void) { return &sMoveNameString; }

/* Returns the packed opaque blue color 0xFF0000FF (0xAARRGGBB). */ int getBlueColor(void) {
    /* Return the packed color 0xFF0000FF - opaque blue in 0xAARRGGBB form. */
    return 0xFF0000FF;
}

void fn_801494EC(void *arg0, float *arg1, float *arg2)
{
  float f2;
  float f1;
  float f0;
  float f4;
  float f2b;
  float f1b;
  float f3;
  float f0b;
  float f2c;
  float f0c;
  do
  {
    do
    {
      do
      {
        f2 = arg2[1];
      }
      while (0);
    }
    while (0);
  }
  while (0);
  f1 = arg1[0];
  do
  {
    do
    {
      do
      {
        float temp;
        temp = arg2[4]; f0 = temp;
      }
      while (0);
    }
    while (0);
  }
  while (0);
  f4 = f2 + f1;
  f1b = f0 - f1;
  do
  {
    do
    {
      do
      {
        f2b = arg2[2];
      }
      while (0);
    }
    while (0);
  }
  while (0);
  f3 = arg1[1];
  do
  {
    do
    {
      do
      {
        f0b = arg2[5];
      }
      while (0);
    }
    while (0);
  }
  while (0);
  f2c = f2b + f3;
  f0c = f0b - f3;
  do
  {
    do
    {
      do
      {
        arg2[1] = f4;
      }
      while (0);
    }
    while (0);
  }
  while (0);
  arg2[4] = f1b;
  do
  {
    do
    {
      do
      {
        arg2[2] = f2c;
      }
      while (0);
    }
    while (0);
  }
  while (0);
  do
  {
    do
    {
      arg2[5] = f0c;
    }
    while (0);
  }
  while (0);
}

extern unsigned long sMoveNameString;
extern unsigned long sResizeMenuLabel;
extern s32 sScaleMenuLabel;
extern void formatTime(void *arg0, s32 arg1, s32 arg2);
extern void hudSetEntryTextRaw(s32 arg0, s32 *arg1, void *arg2);
extern s32 sTextFormatArg;
extern void *getRegisteredObject(s32 arg0);
extern void updateSoundDebugReadout(void *arg0, void *arg1, s32 arg2);
extern f32 lbl_80561648;
/* Getter for the adapter sub-object's "Resize" label text: returns the address of the static string. */
unsigned long *getResizeMenuLabel(void) { return &sResizeMenuLabel; }

/* Returns the tune-entry packed colour 0xFFC0D9D9 (opaque pale cyan, 0xAARRGGBB). */ int getTuneEntryColor(void) {
    /* Return the packed color 0xFFC0D9D9 - opaque light pink in 0xAARRGGBB form. */
    return 0xFFC0D9D9;
}

/* "Resize" tuning entry adjuster: adds delta[0] scaled by 0.01 to params[4] and clamps the result to [0.05, 5.0]. */
void adjustResizeParamClamped(void *unused, float *delta, float *params) {
    extern f32 lbl_8056162C;
    extern f32 lbl_80561630;
    extern f32 lbl_80561634;
#define RESIZE_STEP lbl_8056162C  /* 0.01f */
#define RESIZE_MAX  lbl_80561630  /* 5.0f */
#define RESIZE_MIN  lbl_80561634  /* 0.05f */
    float scale = RESIZE_STEP;
    float value = params[4] + scale * *delta;
    scale = RESIZE_MAX;
    scale = (scale < value) ? scale : value;
    scale = (scale > RESIZE_MIN) ? scale : RESIZE_MIN;
    params[4] = scale;
#undef RESIZE_MIN
#undef RESIZE_MAX
#undef RESIZE_STEP
}

/* Getter for the adapter sub-object's "Scale" label text: returns the address of the static string. */
s32 *getScaleMenuLabel(void) {
    return &sScaleMenuLabel;
}

#pragma push
#pragma scheduling invalid_target
/* Format the caller's time value (arriving in f1) as a level-3 time string
 * (hours:minutes:seconds.tenths) into a 0x20-byte buffer, then append it to the
 * text object through the printf-style text logger with a "%s" format. */
/* Format the incoming time as hours:minutes:seconds.tenths and append it to a HUD text entry with a "%s" printf pass. */ void appendTimeToTextEntry(s32 textEntry) {
    u8 timeStr[0x20];
    formatTime(timeStr, 0x20, 3);
    ((void (*)(s32, s32 *, void *, ...))hudSetEntryTextRaw)(textEntry, &sTextFormatArg, timeStr);
}
#pragma pop
extern s32 gFrameCount;
extern f32 sTwoPi, lbl_8056163C;
extern f64 lbl_80561640;
extern f64 sin(f64);
#pragma scheduling invalid_target
#pragma dont_inline on
/* Frame-driven sine oscillation: 0.5 + 0.5 * sin(2*pi*(gFrameCount % period)/period) using the sdata constant 0.5. */ f32 getFrameSineWave(s32 period)
{
  return lbl_8056163C + (lbl_8056163C * ((f32) sin((f64) ((6.2831855f * ((f32) (gFrameCount % period))) / ((f32) period)))));
}
#pragma dont_inline off
#pragma scheduling on

/* 0..1 blend that rises and falls once per second (64 frames): the shared
 * frame-counter sine oscillation at period 0x40, tail-called so the f32 result
 * stays in f1.  Drives light/HUD colour pulses. */
void getOneSecondSineBlend(void) { getFrameSineWave(0x40); }

#define sZero lbl_80561648 /* 0.0f, shared sdata2 zero constant */
#define sHalf lbl_8056163C /* 0.5f, shared sdata2 half constant */

u32 updateTargetScorePanel(s32 panel, void *paramRec, void *targetList, s32 unused) {
    /* Refresh the shared "hi score target" HUD panel from the given parameter and
       list data: format the name/score strings, drive the staged reveal through its
       state machine, and return nonzero while the panel is still active. */
    u8 *self = (u8 *)panel;
    u8 *params = (u8 *)paramRec;
    u8 *list = (u8 *)targetList;
    u8 buf[0x32];
    u8 *msgTable = hiScoreTargetStrings;
    s32 id, startValue, endValue, valueDelta;
    f32 ratio, clampedSpan;
    int i;
    u8 *p;
    u8 *srcA; int lenA; u8 *dstA;
    u8 *srcB; int lenB; u8 *dstB;
    u8 *srcC; int lenC; u8 *dstC;
    u8 *srcD; int lenD; u8 *dstD;
    u8 *entrySrc;
    s32 entryOffset;
    u8 *dstFirst, *dstSecond;
    int entryIndex;
    u8 *fillFirst, *fillSecond;
    if (*(s32 *)(self + 8) == 0) return 0;
    id = *(s32 *)(params + 4);
    boundedSprintf(self + 0x2C, 0x14, sFmtInt, id);
    strCopyNTerminated(self + 0x40, getOrdinalText(id), 5);
    if (getRecordPlayerCount() == 1) {
        boundedSprintf(buf, 0x32, msgTable + 0x30, *(s32 *)(params + 4));
        strCopyNTerminated(self + 0x1FD, getLocalizedText(buf), 0x28);
    } else {
        strCopyNTerminated(self + 0x1FD, getLocalizedText(msgTable + 0x50), 0x28);
    }
    startValue = *(s32 *)(params + 0x20);
    i = 0;
    if (startValue != 0 && *(f32 *)(self + 4) > sZero) {
        f32 now = sCurrentGameTime;
        clampedSpan = sOneScale;
        ratio = now - *(f32 *)(self + 4);
        ratio = (ratio - sZero) / clampedSpan;
        clampedSpan = (clampedSpan < ratio) ? clampedSpan : ratio;
        clampedSpan = (clampedSpan > sZero) ? clampedSpan : sZero;
        i = (s32)(sZero + clampedSpan * ((sHalf + (f32)startValue) - sZero));
    }
    formatGroupedInt(self + 0x45, 0x14, i);
    endValue = *(s32 *)(params + 0x24);
    valueDelta = endValue - startValue;
    formatGroupedInt(self + 0x59, 0x14, valueDelta);
    formatScoreText(self + 0x6D, 0x14, endValue);
    {
        s32 value = *(s32 *)(params + 0x1C);
        boundedSprintf(self + 0x225, 0x14, value != 0 ? sFmtInt : sDashText, value);
    }
    {
        s32 value = getGradeRank(valueDelta);
        if (value != -1) strCopyNTerminated(self + 0x81, __AXGetStackHead(value), 10);
        else strCopyNTerminated(self + 0x81, sEmptyText, 10);
    }
    {
        s32 value = *(s32 *)(params + 0x30);
        if (value != -1) strCopyNTerminated(self + 0x8B, __AXGetStackHead(value), 10);
        else strCopyNTerminated(self + 0x8B, sEmptyText, 10);
    }
    dstFirst = self + 0x95;
    dstSecond = self + 0x149;
    entryIndex = 0;
    entryOffset = 0;
    for (; entryIndex < *(s32 *)(list + 8); entryIndex++) {
        entrySrc = *(u8 **)(list + 4) + entryOffset;
        dstA = dstFirst; srcA = entrySrc + 4; lenA = 0x14;
        while ((s8)(*dstA++ = *srcA++) != 0) {
            if (--lenA <= 0) { dstA[-1] = 0; break; }
        }
        dstB = dstSecond; srcB = entrySrc + 0xA4; lenB = 0x14;
        while ((s8)(*dstB++ = *srcB++) != 0) {
            if (--lenB <= 0) { dstB[-1] = 0; break; }
        }
        entryOffset += 0xF8; dstFirst += 0x14; dstSecond += 0x14;
    }
    fillFirst = self + entryIndex * 0x14 + 0x95;
    fillSecond = self + entryIndex * 0x14 + 0x149;
    for (; (u32)entryIndex < 9; entryIndex++) {
        dstC = fillFirst; srcC = sEmptyText; lenC = 0x14;
        while ((s8)(*dstC++ = *srcC++) != 0) {
            if (--lenC <= 0) { dstC[-1] = 0; break; }
        }
        dstD = fillSecond; srcD = sEmptyText; lenD = 0x14;
        while ((s8)(*dstD++ = *srcD++) != 0) {
            if (--lenD <= 0) { dstD[-1] = 0; break; }
        }
        fillFirst += 0x14; fillSecond += 0x14;
    }
    advanceAnimPlayer(*(s32 *)(self + 8));
    switch (*(s32 *)self) {
    case 0:
        Abend_Log(msgTable + 0x70, msgTable + 0xA0, gFrameCount, *(s32 *)(self + 0x20), *(s32 *)(self + 0x24), *(s32 *)(self + 0x28));
        startArtAnim(*(s32 *)(self + 8), *(s32 *)(self + 0x1C));
        if (startValue > 0) {
            p = *(u8 **)(self + 0x10);
            if (p != 0) { p[0x49] = 1; p[0x4B] = 0; p[0x4A] = 0; }
        } else {
            p = *(u8 **)(self + 0x14);
            if (p != 0) { p[0x49] = 1; p[0x4B] = 0; p[0x4A] = 0; }
        }
        *(s32 *)self = 1;
        break;
    case 1:
        if (*(s32 *)(self + 0x20) != 0 && *(f32 *)(self + 4) < sZero) {
            Abend_Log(msgTable + 0x70, msgTable + 0xC4, gFrameCount, *(s32 *)(self + 0x20), *(s32 *)(self + 0x24), *(s32 *)(self + 0x28));
            *(f32 *)(self + 4) = sCurrentGameTime;
        }
        if (*(s32 *)(self + 0x24) != 0) {
            Abend_Log(msgTable + 0x70, msgTable + 0xE8, gFrameCount, *(s32 *)(self + 0x20), *(s32 *)(self + 0x24), *(s32 *)(self + 0x28));
            pauseArtAnim(*(s32 *)(self + 8), *(s32 *)(self + 0x1C));
            *(s32 *)self = 2;
        }
        break;
    case 2:
        if (self[0xC] != 0) {
            Abend_Log(msgTable + 0x70, msgTable + 0x10C, gFrameCount, *(s32 *)(self + 0x20), *(s32 *)(self + 0x24), *(s32 *)(self + 0x28));
            resumeArtAnim(*(s32 *)(self + 8), *(s32 *)(self + 0x1C));
            p = *(u8 **)(self + 0x18);
            if (p != 0) { p[0x49] = 1; p[0x4B] = 0; p[0x4A] = 0; }
            *(s32 *)self = 3;
        }
        break;
    case 3:
        if (*(s32 *)(self + 0x28) != 0) {
            Abend_Log(msgTable + 0x70, msgTable + 0x130, gFrameCount, *(s32 *)(self + 0x20), *(s32 *)(self + 0x24), *(s32 *)(self + 0x28));
            resetAnimPlayer((void *)*(s32 *)(self + 8));
            *(s32 *)self = 4;
        }
        break;
    case 4:
        break;
    }
    return *(s32 *)self != 4;
}

#pragma dont_inline on
#pragma push
#pragma cplusplus on
/* Refresh the betarace owner's sound-debug state: copy the timing base from the owner's race state, cache the current/maximum frame count from the racer's count provider, then update the sound debug readout. */ extern "C" void refreshSoundDebugState(void *debugState, const void *owner) {
    /* Refresh a betarace debug-state sub-object from its owner: copy the timing
     * base from the owner's +0x68 state, obtain a count via a virtual call on the
     * racer's +0x270 manager, cache it as the current/maximum entry, then hand
     * both objects to updateSoundDebugReadout. */
    struct CountProvider {
        virtual void d0();
        virtual void d1();
        virtual void *getCountSource();
    };
    void *countProvider;
    s32 frameCount;
    void *raceState = *(void * const *)((const u8 *)owner + 0x68);
    *(f32 *)((u8 *)debugState + 0x28) = *(const f32 *)((const u8 *)raceState + 0x8D4);
    countProvider = *(void **)((u8 *)getRegisteredObject(*(s32 *)((const u8 *)owner)) + 0x270);
    countProvider = ((CountProvider *)countProvider)->getCountSource();
    frameCount = *(s32 *)((u8 *)countProvider + 4);
    *(s32 *)((u8 *)debugState + 4) = frameCount;
    *(s32 *)((u8 *)debugState + 0x10) = frameCount - 1;
    updateSoundDebugReadout(debugState, (void *)owner, frameCount);
}
#pragma pop
#pragma dont_inline reset
extern f32 getRemainingSoundExtent(void *, void *);
extern s32 getGradeRank(s32);
/* Update a sound-debug readout: derive a phase index from the sound's frame, pick the frame/voice value, flag a voice sub-object on change, and store the extent and its band. */ void updateSoundDebugReadout(void *state, void *sound, s32 arg2) {
    /* Update a sound-debug readout: derive a phase index from the sound's frame, pick the
       frame/voice value (live rate when more than one player, otherwise a table lookup),
       flag a voice sub-object when that value changes, and store the extent and its band. */
    int index;
    f32 rate;
    int value;
    int frameIndex;
    void *obj;
    f32 extent;
    int *words = (int *)state;
    if (*(u8 *)((char *)state + 0x34) != 0) index = 0;
    else {
        f32 frame = *(f32 *)((char *)sound + 0x14);
        index = (int)(frame < lbl_80561648 ? frame - lbl_8056163C : lbl_8056163C + frame);
    }
    words[0] = index;
    if (getRecordPlayerCount() > 1) {
        rate = getRemainingSoundExtent(state, sound);
        value = *(int *)((char *)state + 0x10) == 0
            ? *(int *)((char *)state + 0x14) + (int)((f32)*(int *)((char *)state + 0x18) * rate)
            : 0;
        if (value != words[8]) {
            obj = *(void **)((char *)sound + 8);
            if (obj != 0 && *(void **)((char *)obj + 0x1258) != 0) {
                char *subObj = *(char **)((char *)obj + 0x1258);
                subObj[0x49] = 1;
                subObj[0x4B] = 0;
                subObj[0x4A] = 0;
            }
        }
        words[8] = value;
    } else {
        frameIndex = *(int *)((char *)state + 0x10);
        if (frameIndex < 0) goto no_frame;
        if (frameIndex >= *(int *)((char *)state + 0x0C)) goto no_frame;
        value = *(int *)(*(char **)((char *)state + 8) + frameIndex * 4);
        goto frame_ready;
    no_frame:
        value = 0;
    frame_ready:
        words[8] = value;
    }
    obj = *(void **)((char *)sound + 0x68);
    {
        f32 bottom, top, threshold, difference;
        top = *(f32 *)((char *)obj + 0x8DC);
        bottom = *(f32 *)((char *)obj + 0x8D4);
        threshold = lbl_80561648;
        difference = top - bottom;
        extent = threshold > difference ? threshold : difference;
    }
    *(int *)((char *)state + 0x24) = words[0] + words[8];
    *(int *)((char *)state + 0x1C) = (int)extent;
    *(int *)((char *)state + 0x30) = getGradeRank(*(int *)((char *)state + 0x24));
}

#define SOUND_DBG_ZERO lbl_80561648 /* 0.0f, the shared sound-debug zero constant */
/* Returns a non-negative amount: the sound's lower extent (sub-object at +0x68,
 * float at +0x8D4) minus the state's position at +0x2C, clamped to zero; a
 * negative position also yields zero. */
/* Return how far the sound still is from its lower extent: max(0, sub-object(+0x68)->0x8D4 - state->0x2C), clamped to SOUND_DBG_ZERO. */ f32 getRemainingSoundExtent(void *state, void *sound) {
    f32 position;
    f32 lowerExtent;
    void *soundObj;
    position = *(f32 *)((u8 *)state + 0x2C);
    if (position < SOUND_DBG_ZERO) return SOUND_DBG_ZERO;
    soundObj = *(void **)((u8 *)sound + 0x68);
    lowerExtent = *(f32 *)((u8 *)soundObj + 0x8D4);
    position = lowerExtent - position;
    if (SOUND_DBG_ZERO > position) return SOUND_DBG_ZERO;
    return position;
}

void fn_80149F2C(void *arg0, void *arg1, void *arg2)
{
  u8 *base = (u8 *) arg0;
  void *list1 = arg1;
  void *list2 = arg2;
  double c60 = 0;
  double d68 = 0;
  double d70 = 0;
  double d78 = 0;
  double c50 = 0;
  double c58 = 0;
  int count;
  volatile int r3fill;
  u8 *p68;
  u8 *r20;
  u8 *r30;
  f32 f0;
  p68 = *((u8 **) (base + 0x68));
  r20 = p68 + 0x8F4;
  count = 0;
  r3fill = 0;
  if ((*((u8 *) (p68 + 0x8F4))) != 0)
  {
    u8 *e = r20 + ((*((s32 *) base)) * 0x1C);
    if ((*((u8 *) (e + 4))) != 0)
    {
      r30 = e + 4;
      fn_801683F4(&d68, *((s32 *) base));
      c50 = d68;
      c58 = d70;
      c60 = d78;
      if (lbl_80561648 < (f0 = *((f32 *) (r30 + 8))))
      {
        *((f32 *) (r30 + 8)) = f0 - sTimerStep;
      }
      f0 = *((f32 *) (r30 + 0xC));
      if (lbl_80561648 < f0)
      {
        *((f32 *) (r30 + 0xC)) = f0 - sTimerStep;
      }
      f0 = *((f32 *) (r30 + 0x10));
      if (lbl_80561648 < f0)
      {
        *((f32 *) ((r30 + 8) + 8)) = f0 - sTimerStep;
      }
      f0 = *((f32 *) ((r30 + 8) + 0xC));
      if (lbl_80561648 < f0)
      {
        *((f32 *) ((r30 + 8) + 0xC)) = f0 - sTimerStep;
      }
      count = ((int *) (&c50))[1];
      *((s32 *) (r30 + 4)) += count * (*((s32 *) (r20 + 0xE8)));
      if (count > 0)
      {
        int n = count;
        int idx = ((((((((*((s32 *) (r30 + 0x18))) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF;
        while ((n--) > 0)
        {
          *((f32 *) ((r30 + (idx * 4)) + 8)) = lbl_80561654;
          *((s32 *) (r30 + 0x18)) = (idx + 1) & 3;
          r3fill++;
        }

      }
    }
  }
  {
    u8 it[0x20];
    u8 *r24 = *((u8 **) (base + 8));
    f32 f30 = lbl_80561648;
    initChildListIterator(it, r24 + 0x124C, 0);
    while (iterGetCurrentNodeB(it) != 0)
    {
      iterGetCurrentNodeC(it);
      advanceActiveTimer(it);
      iterGetCurrentNodeC(it);
      if (getNodeActiveFlag(it) == 0)
      {
        iterGetCurrentNodeC(it);
        if (isNodeFlag5Set(it) != 0)
        {
          iterGetCurrentNodeC(it);
          getEventCount(it);
          {
            f32 v = floorFloat(getEventCount(it));
            iterGetCurrentNodeC(it);
            (void) v;
            if ((*((s32 *) (r24 + 0x1254))) == 0)
            {
              getRegisteredObject(*((s32 *) (r24 + 0x1268)));
              getSlipAngle(it);
              if (!isNearlyZero(getSlipAngle(it)))
              {
                iterGetCurrentNodeC(it);
                if (getEventType(it) == 0xD)
                {
                  *((u8 *) (r24 + 0x1260)) = 0;
                  *((s32 *) (r24 + 0x1254)) = iterGetCurrentNode(it);
                  getEventCount(it);
                  if ((roundHalfAwayFromZero(getEventCount(it)) == 5) && ((*((s32 *) (r24 + 0x125C))) != 0))
                  {
                    invalidateWidget((void *) 1);
                  }
                  removeNodeFromList(it);
                  stampNodeTimestamp(*((void **) (r24 + 0x1254)));
                }
              }
            }
          }
        }
        else
        {
          removeNodeFromList(it);
          appendNodeToList(r24 + 0x1244, (void *) iterGetCurrentNode(it));
        }
      }
      advanceListIterator(it);
    }

    if ((*((s32 *) (r24 + 0x1254))) != 0)
    {
      advanceScaledTimer(r24);
      if (((*((u8 *) (r24 + 0x1260))) == 0) && (getScaledTimerValue(r24) > lbl_80561658))
      {
        *((u8 *) (r24 + 0x1260)) = 1;
        if ((*((s32 *) (r24 + 0x1258))) != 0)
        {
          invalidateWidget((void *) 1);
        }
      }
      if (getScaledTimerValue(r24) > sOnePointTwoFive)
      {
        f30 = (f32) getEventField108(r24);
        appendNodeToList(r24 + 0x1244, *((void **) (r24 + 0x1254)));
        *((s32 *) (r24 + 0x1254)) = 0;
      }
    }
    *((f32 *) (base + 0x14)) += f30 + ((f32) count);
  }
  {
    f32 v;
    f32 __repair_v_1;
    v = (*((f32 *) (base + 0x40))) - sTimerStep;
    if (v < lbl_80561648)
    {
      __repair_v_1 = lbl_80561648;
    }
    *((f32 *) (base + 0x40)) = __repair_v_1;
    v = (*((f32 *) (base + 0x44))) - sTimerStep;
    if (v < lbl_80561648)
    {
      v = lbl_80561648;
    }
    *((f32 *) (base + 0x44)) = v;
    v = (*((f32 *) (base + 0x48))) - sTimerStep;
    if (v < lbl_80561648)
    {
      v = lbl_80561648;
    }
    *((f32 *) (base + 0x48)) = v;
    v = (*((f32 *) (base + 0x4C))) - sTimerStep;
    if ((v + 1) < (lbl_80561648 + 1))
    {
      v = lbl_80561648;
    }
    *((f32 *) (base + 0x4C)) = v;
    v = (*((f32 *) (base + 0x50))) - sTimerStep;
    if ((lbl_80561648 - 1) >= v)
    {
      v = lbl_80561648;
    }
    *((f32 *) (base + 0x50)) = v;
  }
  (void) list1;
  (void) list2;
  (void) r3fill;
}

/* First of the five trivial stubs before isRacerStillRacing (paired with
 * alwaysFalseInterfaceStub): always answers 0 (false) when run through the
 * betamasterVTable pointer table; no code calls it by name. */
s32 alwaysFalseInterfaceStubFirst(void) { return 0; }

// Trivial callback stub; always returns 0 (false).
/* Interface callback stub: always answers 0 (false) — second of the five trivial stubs before isRacerStillRacing. */ s32 alwaysFalseInterfaceStub(void) { return 0; }

/* Does nothing: the third of the five trivial callbacks laid out back to back at
 * alwaysFalseInterfaceStubFirst .. noopInterfaceStubThird (two that answer 0, then three empty ones), just
 * before isRacerStillRacing, an entry of this file's big interface table betamasterVTable.
 * Nothing in the game's code calls it by name, so it only ever runs through the
 * pointer table its entry sits in. */
/* Empty no-op callback in the betamasterVTable stub run before isRacerStillRacing; runs only via its pointer-table entry. */ void noopInterfaceStubFirst(void) {

}

/* Does nothing: one of the trivial callbacks in the run alwaysFalseInterfaceStubFirst ..
 * noopInterfaceStubThird (two that answer 0 and three empty ones) that sits just before
 * isRacerStillRacing, an entry of this file's big interface table betamasterVTable.
 * Nothing in the game's code names it, so it runs only through the pointer
 * table its entry sits in. */
/* Empty no-op callback in the betamasterVTable stub run before isRacerStillRacing; runs only via its pointer-table entry. */ void noopInterfaceStubSecond(void) {

}

/* Does nothing: the last of the five trivial callbacks laid out back to back at
 * alwaysFalseInterfaceStubFirst .. noopInterfaceStubThird (two that answer 0, then three empty ones). It sits
 * directly before isRacerStillRacing, slot 8 of this file's big interface table
 * betamasterVTable, but is not itself an entry of that table; nothing calls it by
 * name, so it only ever runs through whichever pointer table holds it. */
/* Third empty no-op in the betamasterVTable stub run before isRacerStillRacing; runs only via its pointer-table entry. */ void noopInterfaceStubThird(void) {

}

#pragma cplusplus on
extern "C" s32 isRacerStillRacing(void *raceState, s32 carIndex) {
    /* Return 1 while the car `carIndex` is still racing: its racer object is
     * active (state != 3 and no flags set) and the race's elapsed time (+0x8D4)
     * has not yet passed its time limit (+0x8DC). */
    class Obj {
    public:
        virtual void *v0();
        virtual void *v1();
        virtual void *getRacer(); /* vtable +0x10: this slot's racer object */
        u8 pad[0x20];
        s32 state;                /* +0x24: 3 = finished/retired */
        u8 flags;                 /* +0x28: 0 = still active */
    };
    Obj *racer = (Obj *)getDeitySlotThunk(carIndex);
    racer = (Obj *)racer->getRacer();
    register s32 result = 0;
    register s32 isActive = 0;
    if (racer->state != 3 && racer->flags == 0)
        isActive = 1;
    if (isActive != 0) {
        s32 hasTimedOut = *(f32 *)((u8 *)raceState + 0x8D4) > *(f32 *)((u8 *)raceState + 0x8DC);
        if (hasTimedOut == 0)
            result = 1;
    }
    return result;
}
#pragma cplusplus reset
/* Returns the 32-bit integer field at offset 0x108 of the given object. */
/* Return the 32-bit field at offset 0x108 of the event object (callers gate HUD labels on it being positive). */ s32 getEventField108(void *event) { return *(s32 *)((u8 *)event + 0x108); }

/* Getter: return the float timer at +0x8 of the object (advanced by advanceScaledTimer). */
/* Getter: return the scaled timer float at +0x8 of the object. */ f32 getScaledTimerValue(void *obj) {
    return *(f32 *)((u8 *)obj + 8);
}

extern s32 getGameFlowState(void);
extern f32 getGlobalTimeScale(void);
extern f32 sOneScale;
extern f32 sTimerStep;
extern void hideOutOfTimeOverlay(void);
extern u32 updateTargetScorePanel(s32, void *, void *, s32);
extern unsigned long sMoveNameString;
/* Advance the object's +0x8 float timer by sTimerStep, scaled by getGlobalTimeScale() when the game-flow state is 2, otherwise by sOneScale. */ void advanceScaledTimer(void *owner) {
    /* Advance the float timer at +0x8 by a fixed rate, scaled by the frame step
     * when getGameFlowState() reports state 2. */
    f32 timeScale;
    s32 flowStateDelta = getGameFlowState() - 2;
    if (((u32)__cntlzw((u32)flowStateDelta) >> 5) != 0) {
        timeScale = getGlobalTimeScale();
    } else {
        timeScale = sOneScale;
    }
    *(f32 *)((u8 *)owner + 8) += sTimerStep * timeScale;
}

/* Iterator accessor: return the current node (the word at +4) of a linked-list
 * iterator, 0 when the walk is finished.  Same code as iterGetCurrentNode. */
s32 iterGetCurrentNodeB(void *iter) {
    return ((s32 *)iter)[1];
}

/* Advance an iterator: promote next to current, load the following node/key, and report if current is valid. */
/* Advance the iterator to its cached next node, re-cache that node's next (+0x11C) and prev (+0x120) links, and return whether the new current is valid. */ s32 advanceListIterator(void *iter) {
    void *next = ((void **)iter)[2];
    ((void **)iter)[1] = next;
    if (next != 0) {
        ((void **)iter)[2] = *(void **)((u8 *)next + 0x11C);
        ((s32 *)iter)[3] = *(s32 *)((u8 *)next + 0x120);
    } else {
        ((s32 *)iter)[3] = 0;
        ((void **)iter)[2] = 0;
    }
    return ((void **)iter)[1] != 0;
}

/* Append newNode to the tail of a doubly-linked list (links at node+0x11C next, +0x120 prev), updating the header's last and, when the list was empty, first pointer. */ void appendNodeToList(void *list, void *newNode) {
    /* Append newNode to the tail of a doubly-linked list: link it after the old
     * last node, then update the header's last (and first when empty) pointers. */
    #define NODE_NEXT  (0x11C / 4)  /* s32 index of a node's next pointer */
    #define NODE_PREV  (0x120 / 4)  /* s32 index of a node's previous pointer */
    #define HEAD_FIRST 0            /* s32 index of the header's first-node pointer */
    #define HEAD_LAST  1            /* s32 index of the header's last-node pointer */
    volatile s32 *header = (volatile s32 *)list;
    volatile s32 *nodeWords = (volatile s32 *)newNode;
    void *tailNode;
    s32 firstNode;
    nodeWords[NODE_NEXT] = 0;
    nodeWords[NODE_PREV] = header[HEAD_LAST];
    tailNode = (void *)header[HEAD_LAST];
    if (tailNode != 0) {
        *(void **)((u8 *)tailNode + 0x11C) = newNode;
    }
    firstNode = header[HEAD_FIRST];
    header[HEAD_LAST] = (s32)newNode;
    if (firstNode == 0) {
        header[HEAD_FIRST] = (s32)newNode;
    }
    #undef HEAD_LAST
    #undef HEAD_FIRST
    #undef NODE_PREV
    #undef NODE_NEXT
}

extern f32 sCurrentGameTime;
/* Stamp the node's timestamp field (+0x10) with the current game time. */
/* Stamp the node's timestamp field (+0x10) with the current game time. */ void stampNodeTimestamp(void *node) {
    *(f32 *)((u8 *)node + 0x10) = sCurrentGameTime;
}

/* Removes a node from the doubly-linked list referenced by the iterator/unlink context. */
/* Unlinks the iterator's current node from its doubly-linked list, splicing it out of first/last as needed and clearing the node's prev/next links. */ void removeNodeFromList(void *iter) {
    struct Node8014AE60 { u8 pad[0x11C]; struct Node8014AE60 *prev; struct Node8014AE60 *next; };
    struct Head8014AE60 { struct Node8014AE60 *first; struct Node8014AE60 *last; };
    struct Head8014AE60 *list;
    struct Node8014AE60 *node;
    struct Node8014AE60 *nextNode;
    struct Node8014AE60 *prevNode;
    list = *(struct Head8014AE60 **)iter;
    node = *((struct Node8014AE60 **)iter + 1);
    nextNode = node->next;
    if (nextNode != 0) nextNode->prev = node->prev;
    else list->first = node->prev;
    prevNode = node->prev;
    if (prevNode != 0) prevNode->next = node->next;
    else list->last = node->next;
    node->next = 0;
    node->prev = 0;
}

/* Return the current node (the s32 word at +4) of this linked-list iterator. */
/* Return the current node (the s32 word at +4) of this linked-list iterator. */ s32 iterGetCurrentNode(void *iter) { return ((s32 *)iter)[1]; }

/* Return the s32 type/id field at offset 0x10C of this event object. */
/* Return the s32 type/id field at offset 0x10C of this event object. */ s32 getEventType(void *evt) { return *(s32 *)((u8 *)evt + 0x10C); }

/* Return the floating-point field at offset 0x2690 of this event object. */
/* Return the vehicle's spin (slip) angle at +0x2690; callers test it against the drift epsilon. */ f32 getSlipAngle(void *vehicle) { return *(f32 *)((u8 *)vehicle + 0x2690); }

/* Set the event's float count at +0x104 (paired with getEventCount). */ void setEventCount(void *evt, f32 count) {
    /* Set the floating-point value at offset 0x104 of the event object (paired getter: getEventCount). */
    ((f32 *)evt)[0x41] = count;
}

/* Return the event's float count at +0x104, which callers compare against a threshold and animate over. */ f32 getEventCount(void *evt) {
    /* Read the floating-point value at offset 0x104 of the event object (paired setter: setEventCount). */
    return ((f32 *)evt)[0x41];
}

/* Returns the boolean flag at byte 5 of this object (initialized to 0 when the node is created). */
/* Return the boolean flag at byte 5 of this node (initialized to 0 when the node is created). */ u8 isNodeFlag5Set(void *node) {
    return ((u8 *)node)[5];
}

/* Read the "active" flag byte at offset +4 of an object/node -- the same field
 * advanceActiveTimer tests before advancing the object's timer. */
u8 getNodeActiveFlag(void *object) {
    return ((u8 *)object)[4];
}

/* If active, advance the timer at offset 0xC by sTimerStep scaled by getGlobalTimeScale() when getGameFlowState() == 2, otherwise by sOneScale. */
/* If the object's active flag (+4) is set, advance its timer at +0xC by sTimerStep, scaled by getGlobalTimeScale() in game-flow state 2, else by 1.0. */ void advanceActiveTimer(void *obj) {
    f32 timeScale;
    if (*((u8 *)obj + 4) != 0) {
        s32 state = getGameFlowState() - 2;
        if (((u32)__cntlzw((u32)state) >> 5) != 0) {
            timeScale = getGlobalTimeScale();
        } else {
            timeScale = sOneScale;
        }
        *(f32 *)((u8 *)obj + 0xC) += sTimerStep * timeScale;
    }
}

/* Return the current node (the word at +4) of this linked-list iterator;
 * a second getter identical to iterGetCurrentNode. */
/* Return the current node (the word at +4) of this linked-list iterator; identical to iterGetCurrentNode. */ s32 iterGetCurrentNodeC(void *iter) {
    return ((s32 *)iter)[1];
}

/* Initialize a child-list iterator: iter[0]=container, iter[1]=first or second child link, iter[2]/iter[3]=cached child->next (0x11C) and child->key (0x120), zeroed when there is no child. */
void initChildListIterator(void *iter, void *container, s32 useSecond) {
    void *child;

    ((void **)iter)[0] = container;
    if (useSecond == 0) {
        child = ((void **)container)[0];
        ((void **)iter)[1] = child;
        if (child != 0) {
            *(s32 *)((u8 *)iter + 8) = *(s32 *)((u8 *)child + 0x11C);
            *(s32 *)((u8 *)iter + 0xC) = *(s32 *)((u8 *)child + 0x120);
            return;
        }
        *(s32 *)((u8 *)iter + 0xC) = 0;
        *(s32 *)((u8 *)iter + 8) = 0;
        return;
    }
    child = ((void **)container)[1];
    ((void **)iter)[1] = child;
    if (child != 0) {
        *(s32 *)((u8 *)iter + 8) = *(s32 *)((u8 *)child + 0x11C);
        *(s32 *)((u8 *)iter + 0xC) = *(s32 *)((u8 *)child + 0x120);
        return;
    }
    *(s32 *)((u8 *)iter + 0xC) = 0;
    *(s32 *)((u8 *)iter + 8) = 0;
}

extern u8 lbl_8042FC70[];
extern s32 isChallengeTaskActive(void);
extern s32 getStatHandlerRank(void);
s32 fn_8014AFD4(void *arg0, void *arg1, s32 arg2) {
    volatile u8 scratch[0x370];
    register u8 *text = lbl_8042FC70;
    register u8 *strings = hiScoreTargetStrings;
    void *manager;
    void *object;
    void *first;
    void *second;
    f32 frame;
    s32 frameIndex;
    s32 value;
    s32 status;
    s32 flag;
    s32 sum;
    manager = getRegisteredObject(*(s32 *)arg0);
    object = *(void **)((u8 *)manager + 0x270);
    first = ((void *(*)(void *))(*(void ***)object)[4])(object);
    object = *(void **)((u8 *)manager + 0x270);
    second = ((void *(*)(void *))(*(void ***)object)[6])(object);
    frame = *(f32 *)((u8 *)arg0 + 0x18);
    flag = (*(u32 *)first >> 2) & 1;
    if (frame >= lbl_80561648) frame = lbl_8056163C + frame;
    else frame = frame - lbl_8056163C;
    frameIndex = (s32)frame;
    value = getGradeRank(frameIndex);
    status = isChallengeTaskActive();
    if (status == 0 && gCarCount > 1 &&
        frameIndex > *(s32 *)((u8 *)arg0 + 0x24) &&
        frameIndex <= getStatHandlerRank() && frameIndex >= 0) {
        value += ((s32 (*)(void *, const char *))(*(void ***)arg1)[3])(arg1, (const char *)strings + 0x150);
    }
    sum = flag + value + status + (first != second) + arg2;
    sum += (manager != NULL);
    sum += text[0] + strings[0] + (s32)*(u8 *)arg0 + (s32)*(u8 *)arg1;
    scratch[0] = (u8)sum;
    return scratch[0];
}

/* Copy a 0x1C-byte source record (four ints, two floats, one int) into dst, reading each source field through a volatile pointer. */
/* Copy a 0x1C-byte track record (four ints, two floats, one int) into dst, reading each source field through a volatile pointer. */ void copyTrackRecord(void *dst, void *srcRecord) {
    s32 word6;
    s32 word3, word2, word1, word0;
    f32 float1, float0;
    volatile s32 *srcWords = (volatile s32 *)srcRecord;
    volatile f32 *srcFloats = (volatile f32 *)((u8 *)srcRecord + 0x10);
    word0 = srcWords[0]; word1 = srcWords[1]; word2 = srcWords[2]; word3 = srcWords[3];
    float0 = srcFloats[0]; float1 = srcFloats[1]; word6 = srcWords[6];
    *(s32 *)dst = word0;
    *((s32 *)dst + 1) = word1;
    *((s32 *)dst + 2) = word2;
    *((s32 *)dst + 3) = word3;
    *(f32 *)((u8 *)dst + 0x10) = float0;
    *(f32 *)((u8 *)dst + 0x14) = float1;
    *((s32 *)dst + 6) = word6;
}

#pragma cplusplus on
/* Point the HUD text pane at the layout's text entry textKey and draw that text
 * line straight away: the pane's third virtual slot is its text setter. */
extern "C" void showPaneText(void *textPane, const char *textKey) {
    struct TextPane {
        virtual void v0();
        virtual void setText(const char *textKey);
    };
    ((TextPane *)textPane)->setText(textKey);
    drawEntryText();
}
#pragma cplusplus reset
/* Copy a 2D point (x, y) from src to dst and return its x component. */ f32 copyPoint2D(f32 *dst, const f32 *src) {
    /* Copy a 2D point (x, y) from src to dst and return its x component. */
    f32 x = src[0];
    f32 y = src[1];
    dst[0] = x;
    dst[1] = y;
    return x;
}

#pragma scheduling invalid_target
/* Linear interpolation between two 2D points: returns start + t * (end - start) as packed (x, y) floats. */
/* Linear interpolation between two 2D points, returned as packed (x, y) floats: start + t * (end - start). */ s64 lerpVec2(const f32 *start, const f32 *end, f32 t) {
    /* Linearly interpolate between two 2D points and return the result as packed x,y floats. */
    f32 dy = end[1] - start[1];
    f32 dx = end[0] - start[0];
    f32 y = start[1] + t * dy;
    f32 x = start[0] + t * dx;
    union { struct { f32 x, y; } f; s64 bits; } out;
    out.f.y = y;
    out.f.x = x;
    return out.bits;
}
#pragma scheduling on
/* Copy a 0x28-byte 2D draw descriptor - the block drawArtPanel draws a rectangle
 * from - field by field: its four leading words and the six floats that follow
 * them.  copyDrawRectDescriptor is the same copy.  Reading the source through a volatile
 * pointer is what keeps the compiler from folding the ten loads into an
 * lmw/stmw pair. */
/* Copy a 0x28-byte 2D draw descriptor field by field (volatile loads keep the ten loads unfolded). */
void copyDrawDesc(void *dst, void *srcObj) {
    typedef struct {
        s32 tag;    /* 0x00 which descriptor this is */
        s32 x;      /* 0x04 */
        s32 y;      /* 0x08 */
        s32 mode;   /* 0x0C how the rectangle is drawn */
        f32 width;  /* 0x10 */
        f32 height; /* 0x14 */
        f32 x0;     /* 0x18 one corner ... */
        f32 y0;     /* 0x1C ... */
        f32 x1;     /* 0x20 ... and the other */
        f32 y1;     /* 0x24 */
    } DrawDesc;

    s32 mode, y, x, tag;
    f32 y1, x1, y0, x0, height, width;
    volatile DrawDesc *src = (volatile DrawDesc *)srcObj;
    DrawDesc *out = (DrawDesc *)dst;

    tag = src->tag; x = src->x; y = src->y; mode = src->mode;
    width = src->width; height = src->height; x0 = src->x0; y0 = src->y0; x1 = src->x1; y1 = src->y1;
    out->tag = tag;
    out->x = x;
    out->y = y;
    out->mode = mode;
    out->width = width;
    out->height = height;
    out->x0 = x0;
    out->y0 = y0;
    out->x1 = x1;
    out->y1 = y1;
}

/* Return the alpha channel (highest byte) of a packed RGBA8888 color. */
/* Return the alpha channel (highest byte) of a packed RGBA8888 color. */ unsigned int getAlphaChannel(unsigned int rgba) { return rgba >> 24; }

/* Return the red channel (lowest byte) of a packed RGBA8888 color. */
unsigned char getRedChannel(unsigned char packedColor) { return packedColor; }

/* Return the green channel (byte at bits 8-15) of a packed RGBA8888 color. */
unsigned char getGreenChannel(unsigned int color) { return (unsigned char)(color >> 8); }

/* Extract the red channel (byte at bits 16-23) of a packed RGBA8888 color. */
unsigned char getRedChannelBits16(unsigned int packedColor) { return (unsigned char)(packedColor >> 16); }

/* Address helper: returns the field at offset +0x64 of `obj`, an alternate
 * HUD label string (sibling of getLabelAddr14, which uses +0x14). */
/* Return the alternate HUD label string address at node+0x64 (sibling of getLabelAddr14, which uses +0x14). */ s32 getLabelAddr64(s32 node) { return node + 0x64; }

/* Address helper: returns a pointer to the field at offset +0x14 of `obj`
 * (e.g. the label string used by the HUD), sibling of getLabelAddr64 (+0x64). */
/* Return the address of the +0x14 label-string field of obj (sibling getLabelAddr64 uses +0x64). */ s32 getLabelAddr14(s32 obj) { return obj + 0x14; }

/* Return the timestamp (f32 at offset 0x10) that stampNodeTimestamp wrote on this node. */
f32 getNodeTimestamp(void *node) { return *(f32 *)((u8 *)node + 0x10); }

/* Return the current node of the linked-node iterator (the pointer at +4,
 * zero when exhausted); read by advanceNodeIterator's loop condition. */
s32 getIteratorCurrentNode(void *it) { return ((s32 *)it)[1]; }

/* Advance the iterator to its next node and return whether a current node remains. */
/* Advance a linked-node iterator to its next node; return whether a current node remains. */ s32 advanceNodeIterator(void *it) {
    void *nextNode = ((void **)it)[2];
    ((void **)it)[1] = nextNode;
    if (nextNode != 0) {
        ((void **)it)[2] = *(void **)((u8 *)nextNode + 0x11C);
        ((s32 *)it)[3] = *(s32 *)((u8 *)nextNode + 0x120);
    } else {
        ((s32 *)it)[3] = 0;
        ((void **)it)[2] = 0;
    }
    return ((void **)it)[1] != 0;
}

extern f32 s_floatEpsilon[];
extern float fabsf(float);
// Returns true when a and b are equal within the floating-point epsilon tolerance.
/* Returns true when a and b are equal within the floating-point epsilon tolerance. */ s32 floatEqualEpsilon(f32 a, f32 b) {
    f32 difference = a - b;
    f64 absDifference = __fabs((f64)difference);
    return (f32)absDifference <= s_floatEpsilon[0];
}

/* Remap value from [inMin,inMax] to [outMin,outMax]: normalize, clamp t to [0,1] (sOneScale/lbl_80561648 = 1.0/0.0), then lerp. */ f32 remapRange(f32 inMin, f32 inMax, f32 outMin, f32 outMax, f32 value) {
    /* Normalize value from [inMin, inMax] into [0, 1], clamp to that range,
     * then linearly interpolate between outMin and outMax. */
    f32 t = (value - inMin) / (inMax - inMin);
    t = (sOneScale < t) ? sOneScale : t;
    t = (t > lbl_80561648) ? t : lbl_80561648;
    return outMin + t * (outMax - outMin);
}

/* Clamp value to the inclusive range [min, max]. */
/* Clamp value to the inclusive range [min, max]. */ float clampFloat(float value, float min, float max) {
    float clamped = max;
    clamped = clamped < value ? clamped : value;
    clamped = clamped > min ? clamped : min;
    return clamped;
}

/* Copy one on-screen text entry (TextEntry8014C920) field by field; floats and the string move as raw words. */ void CopyTextEntry(void *dst, void *srcEntry) {
    /* Copy a 0x20-byte on-screen text entry (TextEntry8014C920) field by field:
     * the name, x, y and justification, the float scale at +0x10, then the
     * font, colour and the string pointer at +0x1C.  x, y and the string are
     * moved as raw words, never converted.  Reading the source through
     * volatile pointers is what keeps the compiler from folding the eight
     * loads into an lmw/stmw pair. */
    volatile s32 *src = (volatile s32 *)srcEntry;
    TextEntry8014C920 *out = (TextEntry8014C920 *)dst;
    const char *text;
    u32 color;
    s32 fontId;
    s32 justification;
    u32 yBits;
    u32 xBits;
    s32 id;
    f32 scale;
    id = src[0];
    xBits = src[1];
    yBits = src[2];
    justification = src[3];
    scale = *(volatile f32 *)((u8 *)srcEntry + 0x10);
    fontId = src[5];
    color = src[6];
    text = (const char *)src[7];
    out->id = id;
    out->x = xBits;
    out->y = yBits;
    out->justification = justification;
    out->scale = scale;
    out->fontId = fontId;
    out->color = color;
    out->text = text;
}

/* Returns nonzero when the id stored at entryId matches id. */
/* Return nonzero when the id stored at entryId matches id. */ int idMatchesEntry(int *entryId, int id) {
    return *entryId == id;
}

/* Copy a 0x28-byte 2D draw descriptor (the block drawArtPanel draws a rectangle
 * from): its four leading words and the six floats that follow them, one by one.
 * Reading the source through volatile pointers is what keeps the compiler from
 * folding the ten loads into an lmw/stmw pair. */
void copyDrawRectDescriptor(void *dst, void *drawDesc) {
    s32 mode, y, x, tag;
    f32 y1, x1, y0, x0, height, width;
    volatile s32 *src = (volatile s32 *)drawDesc;
    volatile f32 *fsrc = (volatile f32 *)((u8 *)drawDesc + 0x10);
    tag = src[0]; x = src[1]; y = src[2]; mode = src[3];
    width = fsrc[0]; height = fsrc[1]; x0 = fsrc[2]; y0 = fsrc[3]; x1 = fsrc[4]; y1 = fsrc[5];
    *(s32 *)dst = tag;
    *((s32 *)dst + 1) = x;
    *((s32 *)dst + 2) = y;
    *((s32 *)dst + 3) = mode;
    *(f32 *)((u8 *)dst + 0x10) = width;
    *(f32 *)((u8 *)dst + 0x14) = height;
    *(f32 *)((u8 *)dst + 0x18) = x0;
    *(f32 *)((u8 *)dst + 0x1c) = y0;
    *(f32 *)((u8 *)dst + 0x20) = x1;
    *(f32 *)((u8 *)dst + 0x24) = y1;
}

/* Return the current node pointer (the word at +4) of a linked-list iterator.
 * The caller uses it as the event object read by getEventCount / getEventType. */
int iterGetCurrentNodeD(void *iter) {
    return ((int *)iter)[1];
}

/* Initialize an iterator over a two-child container: store the container and the
 * selected first child (useSecond == 0) or second child, and cache that node's
 * values at +0x11C/+0x120, or clear the cached pair when there is no child. */
void initTreeIterator(void *dst, void *container, s32 useSecond) {
    void *next;

    ((void **)dst)[0] = container;
    if (useSecond == 0) {
        next = ((void **)container)[0];
        ((void **)dst)[1] = next;
        if (next != 0) {
            *(s32 *)((u8 *)dst + 8) = *(s32 *)((u8 *)next + 0x11C);
            *(s32 *)((u8 *)dst + 0xC) = *(s32 *)((u8 *)next + 0x120);
            return;
        }
        *(s32 *)((u8 *)dst + 0xC) = 0;
        *(s32 *)((u8 *)dst + 8) = 0;
        return;
    }
    next = ((void **)container)[1];
    ((void **)dst)[1] = next;
    if (next != 0) {
        *(s32 *)((u8 *)dst + 8) = *(s32 *)((u8 *)next + 0x11C);
        *(s32 *)((u8 *)dst + 0xC) = *(s32 *)((u8 *)next + 0x120);
        return;
    }
    *(s32 *)((u8 *)dst + 0xC) = 0;
    *(s32 *)((u8 *)dst + 8) = 0;
}

extern f32 lbl_80561648, lbl_8056163C;
extern s32 initLocalizedMessage(void *, void *);
extern s32 isArenaEventSlotInUse(s32);
extern u8 lbl_8042FCB4[], lbl_8042FCC0[], lbl_8042FCCC[], lbl_8042FCD8[], lbl_8042FCE4[], lbl_8042FCF0[], lbl_8042FCFC[];
extern u8 lbl_8055E25C, lbl_8055E25D, lbl_8055E25E, lbl_8055E25F, lbl_8055E260, lbl_8055E261, lbl_8055E262;
extern f32 lbl_80561680, lbl_80561684, lbl_8056168C, lbl_80561690, lbl_80561694, lbl_80561698, lbl_8056169C;
extern f64 lbl_805616B0;
extern u8 lbl_802F9410[];
extern s32 lbl_802F9458[];
typedef struct { s32 a, b, c; } LabelNames_8014CA48;
extern char lbl_80559F10[8];
extern f32 lerpFloat(f32, f32, f32);
extern void drawArtPanel(void *, ...);
extern void scaleRectAboutCenter(void *, f32);
extern s32 packRGBAColor(u8, u8, u8, u8);
extern void hudSetEntryText(void *, void *, ...);
extern void setFontTemplateWord(s32);
extern void resetFontTemplateWord(void);
extern void namedItemNoDestructor(void *);
extern void notifyScoreOverlayUpdate(s32 p1, s32 p2);
extern void hudDrawWidgetPair(s32 p1, void *p2, void *p3, s32 p4);
extern void hudPrintFormatted(void *p1, s32 p2, void *p3, ...);
extern int sprintf(void *p1, void *p2, s32 p3);
#pragma push
#pragma dont_inline on
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" s32 fn_8014CA48(s32 a0, s32 a1, s32 a2) {
    typedef struct { s32 tag; f32 x; f32 y; s32 mode; f32 w; f32 h; f32 x0, y0, x1, y1; } Rect;
    typedef struct { s32 id; s32 x; s32 y; s32 just; f32 scale; s32 font; u32 color; char *text; } Text;
    typedef struct { int id; s32 num; s32 pad; } Slot;
    typedef struct { char s0[4]; } Strings;
    u8 *o = (u8 *)a0;
    Layout_8014CA48 *mgr = (Layout_8014CA48 *)a1;
    u8 *strings = hiScoreTargetStrings;
    f32 f = *(f32 *)(o + 0x18);
    s32 bcVal;
    u8 *p8;
    s32 frameInt;
    s32 result;
    u32 k;
    s32 i;
    s32 count;
    Slot *slot;
    f32 f24, f25, f26, f27, f28, f29, f30;
    Rect r210, r1E8, r1C0, r198, r170, r148, r120;
    char name100[0x20];
    Text tE0, tC0, tA0, t80;
    char name60[0x20], name40[0x20];
    LabelNames_8014CA48 names;
    u8 it[0x10];
    s64 lerp18, lerp10;
    u8 shown[6];

    frameInt = (s32)((f < lbl_80561648) ? f - lbl_8056163C : lbl_8056163C + f);
    bcVal = *(s32 *)(o + 0xbc);
    p8 = *(u8 **)(o + 8);
    mgr->load(strings + 0x164);
    if ((s8)lbl_8055E25C == 0) { initLocalizedMessage(lbl_8042FCB4, strings + 0x178); lbl_8055E25C = 1; }
    if ((s8)lbl_8055E25D == 0) { initLocalizedMessage(lbl_8042FCC0, strings + 0x184); lbl_8055E25D = 1; }
    if ((s8)lbl_8055E25E == 0) { initLocalizedMessage(lbl_8042FCCC, strings + 0x194); lbl_8055E25E = 1; }
    if ((s8)lbl_8055E25F == 0) { initLocalizedMessage(lbl_8042FCD8, strings + 0x1a0); lbl_8055E25F = 1; }
    if ((s8)lbl_8055E260 == 0) { initLocalizedMessage(lbl_8042FCE4, strings + 0x1b0); lbl_8055E260 = 1; }
    if ((s8)lbl_8055E261 == 0) { initLocalizedMessage(lbl_8042FCF0, strings + 0x1c8); lbl_8055E261 = 1; }
    if ((s8)lbl_8055E262 == 0) { initLocalizedMessage(lbl_8042FCFC, strings + 0x1d4); lbl_8055E262 = 1; }
    result = isArenaEventSlotInUse(a2);

    for (k = 0; k < 6; k++) shown[k] = 0;
    initTreeIterator(it, p8 + 0x124C, 0);
    f24 = sOneScale;
    f26 = lbl_8056163C;
    f25 = lbl_80561680;

    while (getIteratorCurrentNode(it) != 0) {
        if (getEventCount((void *)iterGetCurrentNodeD(it)) > f26) {
            slot = (Slot *)lbl_802F9410;
            for (k = 0; k < 6; k++, slot++) {
                Rect *src;
                boundedSprintf(name40, 0x20, lbl_80559F10, slot->num);
                src = (Rect *)mgr->rect(name40);
                if (src != 0) {
                    copyDrawRectDescriptor(&r120, src);
                    r120.x = r120.x - r120.w * f26 - f25 * r120.w * f26;
                    if (idMatchesEntry(&((Slot *)lbl_802F9410)[k].id, getEventType((void *)iterGetCurrentNodeD(it))) != 0 && shown[k] == 0) {
                        Text *t;
                        boundedSprintf(name60, 0x20, strings + 0x1e0, slot->num);
                        t = (Text *)mgr->text(name60);
                        if (t != 0) {
                            CopyTextEntry(&t80, t);
                            t80.color = (result != 0) ? 0x70FFFF00 : 0xFFFFFF00;
                            drawEntryText(&t80);
                        }
                        for (f28 = lbl_80561648; f28 <= getEventCount((void *)iterGetCurrentNodeD(it)); f28 += f24) {
                            f27 = clampFloat(getEventCount((void *)iterGetCurrentNodeD(it)) - f28, lbl_80561648, sOneScale);
                            copyDrawRectDescriptor(&r148, &r120);
                            scaleRectAboutCenter(&r148, remapRange(lbl_80561648, sOneScale, lbl_80561674, sOneScale, f27));
                            r148.mode = 2;
                            ((s32 (*)(s32, s32, f32))lerpPackedColor)(0xFFFFFF, 0x7FFFFFFF, f27);
                            if (floatEqualEpsilon(f27, sOneScale) != 0) {
                                u32 c = ((Text *)mgr->text(strings + 0x1ec))->color;
                                if (result != 0) c = (c & 0xFFFFFF) | 0x70000000;
                                ((void (*)(void *, u32, s32))drawArtPanel)(&r148, c, bcVal);
                                r120.x = r120.x + r120.w;
                            }
                        }
                        shown[k] = 1;
                    }
                }
            }
        }
        advanceNodeIterator(it);
    }

    p8 = *(u8 **)(p8 + 0x1254);
    if (p8 != 0) {
        f25 = getGameTimeSeconds();
        f24 = (getGameFlowState() == 2) ? getGlobalTimeScale() : sOneScale;
        f25 = (f25 - getNodeTimestamp(p8)) * f24;
        f27 = remapRange(lbl_8056163C, lbl_80561684, lbl_80561648, sOneScale, f25);
        f30 = remapRange(lbl_80561684, sOnePointTwoFive, lbl_80561648, sOneScale, f25);
        count = roundHalfAwayFromZero(getEventCount(p8));
        if (getEventField108(p8) > 0) {
            Rect *t;
            f24 = clampFloat(f27, lbl_80561648, sOneScale);
            f28 = remapRange(lbl_80561648, sOneScale, sOneScale, lbl_80561688, f24);
            names = *(LabelNames_8014CA48 *)lbl_802F9458;
            names.c = (count >= 5) ? getLabelAddr14((s32)p8) : getLabelAddr64((s32)p8);
            if (count < 5) {
                Text *ta, *tb;
                ta = (Text *)mgr->text((void *)names.a);
                tb = (Text *)mgr->text((void *)names.b);
                if (ta != 0 && tb != 0)
                    hudPrintFormatted(ta, (s32)tb, &sTextFormatArg, names.c, f24);
            } else {
                s32 col;
                f24 = remapRange(lbl_80561648, lbl_80561684, lbl_80561648, sOneScale, f25);
                col = packRGBAColor(0xFF, 0xC1, 0, 0);
                setFontTemplateWord(packRGBAColor(0xFF, 0xFF, 0xFF, 0xFF));
                if (f24 < lbl_8056168C) {
                    Text *tx;
                    f24 = remapRange(lbl_80561648, lbl_8056168C, lbl_80561648, sOneScale, f24);
                    tx = (Text *)mgr->text(((Strings *)strings)->s0);
                    if (tx != 0) {
                        CopyTextEntry(&tA0, tx);
                        tA0.scale = remapRange(lbl_80561648, sOneScale, lbl_80561674 * tA0.scale, tA0.scale, f24);
                        f24 = lerpFloat(lbl_80561648, sOneScale, f24);
                        tA0.color = packRGBAColor((u8)(lbl_80561690 * f24),
                            ((u8 (*)(s32))getRedChannelBits16)(col), ((u8 (*)(s32))getGreenChannel)(col), ((u8 (*)(s32))getRedChannel)(col));
                        hudSetEntryText(&tA0, &sTextFormatArg, getLabelAddr14((s32)p8));
                    }
                } else {
                    Text *ta, *tb;
                    f24 = remapRange(lbl_80561694, sOneScale, lbl_80561648, sOneScale, f24);
                    ta = (Text *)mgr->text((void *)names.a);
                    tb = (Text *)mgr->text((void *)names.b);
                    if (ta != 0 && tb != 0) {
                        CopyTextEntry(&tC0, ta);
                        CopyTextEntry(&tE0, tb);
                        tC0.color = packRGBAColor(getAlphaChannel(tC0.color),
                            ((u8 (*)(s32))getRedChannelBits16)(col), ((u8 (*)(s32))getGreenChannel)(col), ((u8 (*)(s32))getRedChannel)(col));
                        tE0.color = packRGBAColor(getAlphaChannel(tE0.color),
                            ((u8 (*)(s32))getRedChannelBits16)(col), ((u8 (*)(s32))getGreenChannel)(col), ((u8 (*)(s32))getRedChannel)(col));
                        hudPrintFormatted(&tC0, (s32)&tE0, &sTextFormatArg, names.c, f24);
                    }
                }
                resetFontTemplateWord();
            }
            t = (Rect *)mgr->rect(strings + 0x1fc);
            if (t != 0) {
                namedItemNoDestructor(&r170);
                if (isNearlyZero(f30) != 0) {
                    Rect *found;
                    f24 = remapRange(lbl_80561648, lbl_80561658, lbl_80561648, sOneScale, f25);
                    found = 0;
                    for (k = 0; k < 6; k++) {
                        if (idMatchesEntry(&((Slot *)lbl_802F9410)[k].id, getEventType(p8)) != 0) {
                            ((int (*)(char *, const char *, ...))sprintf)(name100, lbl_80559F10, ((Slot *)lbl_802F9410)[k].num);
                            found = (Rect *)mgr->rect(name100);
                            break;
                        }
                    }
                    copyDrawDesc(&r170, t);
                    if (found != 0) {
                        copyDrawRectDescriptor(&r198, found);
                        r198.x = r198.x - r198.w * lbl_8056163C - lbl_80561680 * r198.w * lbl_8056163C;
                        r170.w = f28 * lerpFloat(r198.w, r170.w, f24);
                        r170.h = f28 * lerpFloat(r198.h, r170.h, f24);
                        r170.y = r170.y - lbl_8056163C * r170.h;
                        r170.x = r170.x - lbl_8056163C * r170.w * (f32)count;
                        lerp10 = lerpVec2(&r198.x, &r170.x, f24);
                        copyPoint2D(&r170.x, (f32 *)&lerp10);
                    } else {
                        r170.w = r170.w * f28;
                        r170.h = r170.h * f28;
                        r170.y = r170.y - lbl_8056163C * r170.h;
                        r170.x = r170.x - lbl_8056163C * r170.w * (f32)count;
                    }
                } else {
                    Rect *found2 = (Rect *)mgr->rect(strings + 0x20c);
                    if (found2 != 0) {
                        f24 = remapRange(lbl_80561648, sOneScale, lbl_80561688, sOneScale, f30);
                        copyDrawRectDescriptor(&r1C0, t);
                        copyDrawDesc(&r170, found2);
                        r170.w = f24 * lerpFloat(r1C0.w, r170.w, f30);
                        r170.h = f24 * lerpFloat(r1C0.h, r170.h, f30);
                        r1C0.y = r1C0.y - lbl_8056163C * r170.h;
                        r1C0.x = r1C0.x - r170.w * (f32)count * lbl_8056163C;
                        lerp18 = lerpVec2(&r1C0.x, &r170.x, f30);
                        copyPoint2D(&r170.x, (f32 *)&lerp18);
                    }
                }
                copyDrawRectDescriptor(&r1E8, &r170);
                {
                    u32 c = ((Text *)mgr->text(strings + 0x1ec))->color;
                    f29 = sOneScale;
                    f26 = f29 - f30;
                    f28 = lbl_8056169C;
                    f25 = lbl_8056163C;
                    for (i = 0; i < count; i++) {
                        ((void (*)(void *, u32, s32))drawArtPanel)(&r1E8, c, bcVal);
                        if (count >= 5) {
                            f32 alpha;
                            s32 col2;
                            f24 = remapRange(lbl_80561648, lbl_80561698, lbl_80561648, sOneScale, f27);
                            copyDrawRectDescriptor(&r210, &r1E8);
                            scaleRectAboutCenter(&r210, f29 + f28 * f24);
                            alpha = (f29 - f24) * (f32)(u8)getAlphaChannel(c);
                            col2 = packRGBAColor((u8)alpha,
                                ((u8 (*)(u32))getRedChannelBits16)(c), ((u8 (*)(u32))getGreenChannel)(c), ((u8 (*)(u32))getRedChannel)(c));
                            r210.x = r210.x + f25 * ((f32)(i - 2) * (r210.w - r1E8.w));
                            ((void (*)(void *, u32, s32))drawArtPanel)(&r210, col2, bcVal);
                        }
                        r1E8.x = r1E8.x + r1E8.w * f26;
                    }
                }
            }
        }
    }

    hudDrawWidgetPair((s32)mgr, strings + 0x21c, strings + 0x228, 6);
    if (((TObj80154618 *)*(void **)(o + 0x68))->f6(*(s32 *)((u8 *)a0)) != 0)
        notifyScoreOverlayUpdate(*(s32 *)o, frameInt);
    else
        notifyScoreOverlayUpdate(*(s32 *)o, *(s32 *)(o + 0x90));
}
#pragma cplusplus reset
#pragma pop
// If the racer's out-of-time flag is set, display the "out of time" HUD overlay.
/* Hide the out-of-time HUD overlay when the racer's +0xA0 flag is set. */ void maybeHideOutOfTimeOverlay(void *racer) {
    if (((u8 *)racer)[0xA0] == 0) {
        return;
    }
    hideOutOfTimeOverlay();
}

#pragma cplusplus on
extern "C" void showTargetScorePanel(void *context, s32 param) {
    /* Show a racer's target-score panel: clear the pending flag of the panel's data object
     * (context+0xC), notify the target-list object (context+0x10) via vcall slot 16, then
     * refresh the HUD panel through updateTargetScorePanel with the per-player value from
     * the 0x1C-stride result table at (context+0x68)+0x8F4, indexed by the racer slot. */
    s32 racerIndex;
    s32 tableValue;
    void *panelData;
    void *targetList;
    struct TargetListVT {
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
        virtual void f16(void *);
    };
    panelData = *(void **)((u8 *)context + 0xC);
    *(s32 *)((u8 *)panelData + 8) = 0;
    targetList = *(void **)((u8 *)context + 0x10);
    ((TargetListVT *)targetList)->f16(*(void **)((u8 *)context + 0xC));

    panelData = *(void **)((u8 *)context + 0x68);
    racerIndex = *(s32 *)context;
    void *resultTable = (u8 *)panelData + 0x8F4;
    if (*(u8 *)resultTable != 0) {
        tableValue = *(s32 *)((u8 *)resultTable + racerIndex * 0x1C + 8);
    } else {
        tableValue = 0;
    }
    updateTargetScorePanel(param, (void *)((u8 *)context + 0x6C), *(void **)((u8 *)context + 0xC), tableValue);
}

#pragma push
/* Race-result overlay: applies mode-specific effect-timeline parameters to the player slot's HUD target while the entry is inactive. */ extern "C" void applyRaceResultSlotEffect(void *state, void *slotState) {
    /* Race-result overlay (from updateRaceResultOverlays): while the racer's HUD entry
     * `state` (the 0xC0-stride record, +0x9E4 node) is inactive (flag +0xA0 clear), run the
     * effect timeline of the slot's target object (the pointer at slotState+8, `slotState`
     * being the player slot's 0x240-stride record at +0x454): with exactly two record
     * entries the timeline gets the parameters {1.5, 8.5, 39.0, 0.0}, otherwise no
     * parameters. state's timer at +0x64 is then compared against 0.0. */
    getGameTimeSeconds();
    if (*(u8 *)((u8 *)state + 0xA0) == 0) {
        if (getRecordEntryCount() == 2) {
            void *target = *(void **)((u8 *)slotState + 8);
            f32 values[4];
            values[0] = lbl_80561688; /* 1.5 */
            values[1] = lbl_805616C0; /* 8.5 */
            values[2] = lbl_805616C4; /* 39.0 */
            values[3] = lbl_80561648; /* 0.0 */
            if (target != 0) {
                ((void (*)(void *, void *))applyEffectTimeline)(target, values);
            }
        } else {
            void *target = *(void **)((u8 *)slotState + 8);
            if (target != 0) {
                ((void (*)(void *, void *))applyEffectTimeline)(target, 0);
            }
        }
        if (*(f32 *)((u8 *)state + 0x64) >= lbl_80561648) {
            return;
        }
    }
}
#pragma pop
extern char *lbl_80559F30;
extern char *lbl_80559F38;
#pragma push
#pragma cplusplus on
extern "C" void fn_8014D840(void *__restrict arg0, void *arg1) {
int __repair_literal;

    struct Dummy {
        virtual void v0();
        virtual void m(const char *);
    };
    u8 *manager;
    s32 i;
    s32 best;
    u8 *entry;
    s32 count;
    manager = *(u8 **)((u8 *)arg0 + 0x68);
    best = -1;
    entry = manager + 0x9E4;
    count = *(s32 *)(manager + 0xFE4);
    i = 0;
    while (count > 0) {
__repair_literal = 0;

        if (best < __repair_literal) {
            best = i;
        } else {
            u8 *current = manager + best * 0xC0;
            s32 value = *(s32 *)(current + 0xA74);
            s32 threshold = *(s32 *)(entry + 0x90);
            if (value < threshold) {
                best = i;
            } else if (value == threshold) {
                s32 tieValue = *(s32 *)(current + 0xA54);
                s32 tieThreshold = *(s32 *)(entry + 0x70);
                if (tieValue > tieThreshold) {
                    best = i;
                }
            }
        }
        entry += 0xC0;
        i++;
        count--;
    }
    if (*(s32 *)arg0 == best) {
        ((Dummy *)arg1)->m((const char *)&lbl_80559F30);
        drawEntryText();
    } else {
        ((Dummy *)arg1)->m((const char *)&lbl_80559F38);
        drawEntryText();
    }
}
#pragma pop

#pragma cplusplus on
extern "C" void fn_8014D918(void *arg0, s32 arg1, s32 arg2) {
    struct Acc {
        virtual void d0(); virtual void d1(); virtual void d2();
        virtual void *get(void *);
    };
    struct Pair { s32 a, b; };
    struct Rec { s32 w0; Pair p; s32 w3; f32 f4, f5; s32 w6; };
    Rec *b, *a;
    void *obj;
    char storage[0x64];
    f32 t, time, rate;
    Rec v;
    char *strs = (char *)hiScoreTargetStrings;
    void *temp;
    temp = *(void **)((u8 *)arg0 + 0x68);
    obj = temp;
    t = lbl_80561648;
    {
        f32 d = *(f32 *)((u8 *)obj + 0x8DC) - *(f32 *)((u8 *)obj + 0x8D4);
        t = (t > d) ? t : d;
    }
    if (t < sOneScale) return;
    ((s32 (*)(char *, s32, char *, ...))boundedSprintf)(storage, 0x64, strs + 0x384, arg2);
    a = (Rec *)((Acc *)arg1)->get(storage);
    ((s32 (*)(char *, s32, char *, ...))boundedSprintf)(storage, 0x64, strs + 0x398, arg2);
    b = (Rec *)((Acc *)arg1)->get(storage);
    rate = ((f32 (*)(void *, void *))getRemainingSoundExtent)((u8 *)arg0 + 0x6C, arg0);
    if (a != 0 && b != 0) {
        time = (f32)fmodThunk(rate, sOneDouble);
        if (time < lbl_8056163C) {
            f32 x = (time - lbl_80561648) / lbl_805616C8;
            v = *a;
            x = (sOneScale < x) ? sOneScale : x;
            x = (x > lbl_80561648) ? x : lbl_80561648;
            v.w6 = ((s32 (*)(s32, s32, f32))lerpPackedColor)(v.w6 & 0xFFFFFF, v.w6, lbl_80561648 + x * sOneScale);
        } else {
            f32 *pa = (f32 *)a, *pb = (f32 *)b, *pv = (f32 *)&v;
            f32 x = lbl_80561670 * time - sOneScale;
            f32 y = sOneScale - x;
            f32 w = x * x;
            f32 h = y * y;
            h = sOneScale - h;
            v = *a;
            pv[1] = pa[1] + h * (pb[1] - pa[1]);
            pv[2] = pa[2] + w * (pb[2] - pa[2]);
            pv[4] = pa[4] + w * (pb[4] - pa[4]);
            pv[5] = pa[5] + w * (pb[5] - pa[5]);
            v.w6 = ((s32 (*)(s32, s32, f32))lerpPackedColor)(a->w6, b->w6, x);
        }
        hudDrawWidgetArt((void *)arg1, &v, strs + 0x27C, 0);
    }
}
#pragma cplusplus off
/* Per-car betarace finish latch: mark the car finished (+0xA0), refresh its
 * sound-debug sub-object (+0x6C) from the race state (+0x68), then push the
 * car's elapsed race time -- the state's end time minus its unclamped length,
 * never negative -- to the awards handler for that player. */
void latchCarFinish(void *car) {
    f32 zero;
    f32 clampedLength;
    void *raceState;
    *(u8 *)((u8 *)car + 0xA0) = 1;
    refreshSoundDebugState((u8 *)car + 0x6C, car);
    raceState = *(void **)((u8 *)car + 0x68);
    zero = lbl_80561648;
    clampedLength = *(f32 *)((u8 *)raceState + 0x8DC) - *(f32 *)((u8 *)raceState + 0x8D4);
    if (zero > clampedLength) clampedLength = zero; else clampedLength = clampedLength;
    pushAwardsRaceTimeIfEnabled(*(void **)car, 0, *(f32 *)((u8 *)raceState + 0x8DC) - clampedLength);
}

extern int pushAwardsRaceTimeIfEnabled();
#pragma cplusplus on
/* Advance a betarace owner's task lists: run its callback, recycle finished
   nodes onto the free tail while summing their durations, then finalize the
   car's finish points and time. */
/* Runs the betarace owner's callback, moves pending and finished task nodes onto the free tail while accumulating their durations, then refreshes debug state and records the car's finish points and time. */ extern "C" void advanceBetaraceOwner(void *owner) {
    struct Node { char pad0[4]; u8 flag; u8 timed; char pad1[0x102]; int duration; char pad2[0x10]; Node *next; Node *prev; };
    struct Lists { char pad[0x1244]; Node *first; Node *last; Node *active; Node *activeLast; Node *pending; };
    struct Callback { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void call(); };
    extern void pushAwardIfEnabled(void *, int, int);
    extern char lbl_8032D704[];
    extern float sCurrentGameTime;
    struct HL { Lists *p; } lh;
    Lists **listp = &lh.p;
    Node *pending, *node, *nextNode, *neighbor;
    float elapsed, timeGap;
    int a, b;
    void *state;
    ((Callback *)*(void **)((char *)owner + 0x10))->call();
    *listp = *(Lists **)((char *)owner + 8);
    elapsed = lbl_80561648;
    pending = (*listp)->pending;
    if (pending) {
        int duration = pending->duration;
        pending->next = 0;
        elapsed += (float)duration;
        pending->prev = (*listp)->last;
        if ((*listp)->last) (*listp)->last->next = pending;
        (*listp)->last = pending;
        if (!(*listp)->first) (*listp)->first = pending;
        (*listp)->pending = 0;
    }
    node = (*listp)->active;
    nextNode = node ? node->next : 0;
    while (node) {
        if (!node->flag) {
            if (node->timed) elapsed += (float)node->duration;
            neighbor = node->prev;
            if (neighbor) neighbor->next = node->next; else (*listp)->active = node->next;
            neighbor = node->next;
            if (neighbor) neighbor->prev = node->prev; else (*listp)->activeLast = node->prev;
            node->prev = 0;
            node->next = 0;
            node->prev = (*listp)->last;
            if ((*listp)->last) (*listp)->last->next = node;
            (*listp)->last = node;
            if (!(*listp)->first) (*listp)->first = node;
        }
        node = nextNode;
        nextNode = nextNode ? nextNode->next : 0;
    }
    *(float *)((char *)owner + 0x14) += elapsed;
    *(float *)((char *)owner + 0x64) = sCurrentGameTime;
    refreshSoundDebugState((char *)owner + 0x6C, owner);
    if (!*(u8 *)((char *)owner + 0xA0)) {
        a = *(int *)((char *)owner + 0x90);
        b = *(int *)((char *)owner + 0x9C);
        ((void (*)(const char *, ...))Abend_Log)(lbl_8032D704, *(void **)owner, a);
        pushAwardIfEnabled(*(void **)owner, a, b);
        state = *(void **)((char *)owner + 0x68);
        elapsed = lbl_80561648;
        timeGap = *(float *)((char *)state + 0x8DC) - *(float *)((char *)state + 0x8D4);
        elapsed = elapsed > timeGap ? elapsed : timeGap;
        ((void (*)(void *, int, float))pushAwardsRaceTimeIfEnabled)(*(void **)owner, 1, *(float *)((char *)state + 0x8DC) - elapsed);
    }
}
#pragma cplusplus reset

/* Empty: the do-nothing destructor that CodeWarrior emits just ahead of
 * createBetamaster, the constructor that installs this file's interface table
 * betamasterVTable (and its three sub-tables at +0x100, +0x11C and +0x130) into a
 * new object. Nothing calls it by name; it runs only as the destroy entry of a
 * table, and freeing the object needs no work of its own. */
/* Empty no-op callback in the betamasterVTable stub run before isRacerStillRacing; runs only via its pointer-table entry. */ void betamasterNoopDestructor(void) {

}
  // test

extern s32 operatorNew(s32, void *);
extern s32 createSaveObject(void *);
extern void *initPlaceBonusEntry(void *, s32);
extern void *destroyGrowcoinArray(void *, s32);
extern void *initGrowcoinArrayEntry(void *);
extern void *destroyRaceEntry(void *, s32);
extern void **getRaceStateBlock(void);
extern void *getContestSlotEntry(void *);
extern void fn_8002F53C(void *, ...);
extern f32 getDifficultySettingFloat(void *);
extern void *createSoundObject(void *, s32);
extern void *getTrackRootObject(void);
extern void initPickupManager(void);
extern void registerPhysicsStateListenerThunk(void *);
extern void addToDispatchList(void *);
extern void addToSecondDispatchList(void *);
extern void noopBetamasterSetupHook(void);
extern void registerSceneObjects(void);
extern s32 isWidescreenMode(void);
extern s32 loadFontTexture(void *);
#pragma cplusplus on
extern "C" void *createBetamaster(void) {
    class LfoObj {
    public:
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual f64 eval(void *, f32);
    };
    class Manager {
    public:
        virtual void d0();
        virtual s32 query(char *);
        virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5();
        virtual s32 get(char *, s32);
    };
    u8 *strings = hiScoreTargetStrings;
    s32 raw = operatorNew(0xFE8, strings + 0x3D4);
    u8 *obj = (u8 *)raw;
    if (obj != 0) {
        register u32 *vtables = (u32 *)betamasterVTable;
        *(u32 **)(obj + 0x0) = vtables;
        u32 *table1 = vtables + 0x40;
        void *initFn = initGrowcoinArrayEntry;
        *(u32 **)(obj + 0x4) = table1;
        u32 *table2 = vtables + 0x47;
        void *cleanupFn = destroyGrowcoinArray;
        *(u32 **)(obj + 0x8) = table2;
        *(u32 **)(obj + 0xC) = vtables + 0x4C;
        *(u8 * *)(obj + 0x14) = obj + 0x20;
        *(s32 *)(obj + 0x1C) = 0x80;
        *(s32 *)(obj + 0x18) = 0;
        s32 cap2 = 0x40;
        *(u8 * *)(obj + 0x220) = obj + 0x22C;
        *(s32 *)(obj + 0x228) = cap2;
        *(s32 *)(obj + 0x224) = 0;
        *(u8 * *)(obj + 0x32C) = obj + 0x338;
        *(s32 *)(obj + 0x334) = 0x20;
        *(s32 *)(obj + 0x330) = 0;
        *(u8 * *)(obj + 0x3B8) = obj + 0x3C4;
        *(s32 *)(obj + 0x3C0) = 0x20;
        *(s32 *)(obj + 0x3BC) = 0;
        ((void (*)(void *, void *, void *, s32, s32))fn_8002F53C)(obj + 0x454, initFn, cleanupFn, 0x240, 2);
        LfoObj *lfo = *(LfoObj **)((u8 *)getContestSlotEntry(*getRaceStateBlock()) + 0x20);
        *(f32 *)(obj + 0x8E0) = *(f32 *)(obj + 0x8DC) = lfo->eval((void *)(strings + 0x344), lbl_805616CC);
        *(f32 *)(obj + 0x8D8) = getDifficultySettingFloat(strings + 0x3E0);
        *(void * *)(obj + 0x8E8) = createSoundObject(strings + 0x3F0, 1);
        *(void * *)(obj + 0x8EC) = createSoundObject(strings + 0x400, 1);
        *(f32 *)(obj + 0x8D4) = lbl_80561648;
        obj[0x8E4] = 0;
        u8 *res = *(u8 * *)(obj + 0x8E8);
        if (res) { res[0x4A] = 1; res[0x4C] = 0; }
        res = *(u8 * *)(obj + 0x8EC);
        if (res != 0) { res[0x4A] = 1; res[0x4C] = 0; }
        obj[0x8F0] = 0;
        *(f32 *)(obj + 0x8DC) = *(f32 *)(obj + 0x8E0);
        obj[0x8F4] = 0;
        Manager *manager = (Manager *)(*(u8 **)((u8 *)getTrackRootObject() + 0x20));
        if (manager->query((char *)strings + 0x40C) != 0) {
            initPickupManager();
            *(s32 *)(obj + 0x9D8) = 0;
            *(s32 *)(obj + 0x9DC) = manager->get((char *)strings + 0x418, 3);
            obj[0x8F4] = 1;
        }
        ((void (*)(void *, void *, void *, s32, s32))fn_8002F53C)(obj + 0x9E4, initPlaceBonusEntry, destroyRaceEntry, 0xC0, 8);
        betamasterInstance = obj;
        raceLayout1P = createSaveObject(strings + 0x424);
        raceLayout2P = createSaveObject(strings + 0x430);
        s32 wide = isWidescreenMode();
        u8 *wideName = strings + 0x458;
        if (wide) wideName = strings + 0x440;
        lbl_8055E240 = createSaveObject(wideName);
        lbl_8055E244 = createSaveObject(strings + 0x46C);
        lbl_8055E248 = createSaveObject(strings + 0x478);
        obj[0x9E0] = 0;
        *(s32 *)(obj + 0xFE4) = 0;
        { u8 *p = obj; if (p != 0) p += 4; registerPhysicsStateListenerThunk(p); }
        { u8 *p = obj; if (p != 0) p += 8; addToDispatchList(p); }
        { u8 *p = obj; if (p != 0) p += 0xC; addToSecondDispatchList(p); }
        *(void * *)(obj + 0x444) = createSoundObject(strings + 0x488, 1);
        *(void * *)(obj + 0x448) = createSoundObject(strings + 0x498, 1);
        *(void * *)(obj + 0x44C) = createSoundObject(strings + 0x4A8, 1);
        obj[0x450] = 0;
        betamasterFontTexture = loadFontTexture(strings + 0x4B4);
        noopBetamasterSetupHook();
        registerSceneObjects();
    }
    return obj;
}
extern void freeNewArrayBlock(long);
#pragma cplusplus on
extern "C" void freeNewArrayBlock(s32);
extern "C" void fn_80128668(void *);
/* Destroy one of the 8 per-car betarace entries: drop its bonus item list,
 * optionally delete the object itself, and return the (dangling) pointer. */
extern "C" void *destroyRaceEntry(void *object, s32 shouldFree) {
    struct RaceEntry {
        char pad[0x6C];
        void *field_6C;
        char pad2[4];
        void **items;
        s32 itemCount;
    };
    struct RaceEntry *entry = (struct RaceEntry *)object;
    if (object != 0) {
        /* Drop the bonus item list the entry owns (the two address tests are
         * the original's; only the pointer at 0x74 decides anything). */
        if (&entry->field_6C != 0 && &entry->items != 0 && entry->items != 0) {
            freeNewArrayBlock((s32)entry->items);
            entry->items = 0;
            entry->itemCount = 0;
        }
        if (shouldFree > 0) {
            fn_80128668(object);
        }
    }
    return object;
}
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw off
/* Initialize one race place-bonus entry: load its item list and config values
 * from the place-bonus data table, or fall back to an empty one-item list. */
/* Load a race entry's place-bonus item list and tuning values from place_bonus.val, falling back to a single empty item when the file or its data is missing. */ extern "C" void *initPlaceBonusEntry(void *entryPtr, s32 unused) {
    struct PlaceBonusEntry {
        char pad[0x74];
        void **items;
        s32 count;
        s32 selectedIndex;
        s32 configValueA;
        s32 configValueB;
    };
    register u8 *strings = hiScoreTargetStrings;
    register PlaceBonusEntry *entry = (PlaceBonusEntry *)entryPtr;
    s32 i;
    s32 lastIndex;
    Iter_8014E1D0 *iter;
    s32 found;
    void *table;
    char name[0x64];
    s32 offset;
    void **items;

    entry->items = 0;
    entry->count = 0;
    entry->selectedIndex = -1;
    entry->configValueA = 1;
    entry->configValueB = 1;
    table = getValueFile(strings + 0x4c8);
    if (table != 0) {
        found = 0;
        iter = (Iter_8014E1D0 *)((Iter_8014E1D0 *)table)->open((char *)(strings + 0x4d8));
        if (iter != 0) {
            found = 1;
            entry->count = 1;
            for (;;) {
                ((s32 (*)(char *, s32, char *, ...))boundedSprintf)(name, 0x64, (char *)(strings + 0x4e4), entry->count);
                if (iter->has(name) == 0)
                    break;
                entry->count++;
            }
            entry->items = (void **)operatorNewArray((entry->count + 1) * 4, strings + 0x4f0);
            for (i = 0, offset = 0; i < (lastIndex = entry->count - 1); i++, offset += 4) {
                ((s32 (*)(char *, s32, char *, ...))boundedSprintf)(name, 0x64, (char *)(strings + 0x4e4), i + 1);
                *(void **)((u8 *)entry->items + offset) = iter->next(name);
            }
            entry->items[lastIndex] = 0;
            entry->configValueA = iter->get((char *)(strings + 0x500), entry->configValueA);
            entry->configValueB = iter->get((char *)(strings + 0x50c), entry->configValueB);
        }
        if (found)
            ((void (*)(char *, ...))Abend_Log)((char *)(strings + 0x518));
        releaseValueFile(table);
    }
    if (entry->items == 0) {
        ((void (*)(char *, ...))Abend_Log)((char *)(strings + 0x54c));
        items = (void **)operatorNewArray(4, strings + 0x4f0);
        entry->items = items;
        *items = 0;
        entry->count = 1;
    }
    return entryPtr;
}
#pragma use_lmw_stmw reset
#pragma cplusplus off

#pragma cplusplus on
extern "C" void *destroyGrowcoinArray(void *object, s32 shouldFree) {
    class GrowcoinSubobject {
    public:
        virtual void destroy(s32);
    };
    /* Destroys owned subobjects at offsets 0x8, 0x10, 0x14, 0x18, then frees the
       object itself when shouldFree > 0. */
    GrowcoinSubobject *subobject;
    if (object != NULL) {
        subobject = *(GrowcoinSubobject **)((char *)object + 8);
        if (subobject != NULL) {
            destroyEntrySetHolder((void **)subobject, 1);
            *(GrowcoinSubobject **)((char *)object + 8) = NULL;
        }
        subobject = *(GrowcoinSubobject **)((char *)object + 0x10);
        if (subobject != NULL) {
            if (subobject != NULL) subobject->destroy(1);
            *(GrowcoinSubobject **)((char *)object + 0x10) = NULL;
        }
        subobject = *(GrowcoinSubobject **)((char *)object + 0x14);
        if (subobject != NULL) {
            if (subobject != NULL) subobject->destroy(1);
            *(GrowcoinSubobject **)((char *)object + 0x14) = NULL;
        }
        subobject = *(GrowcoinSubobject **)((char *)object + 0x18);
        if (subobject != NULL) {
            if (subobject != NULL) subobject->destroy(1);
            *(GrowcoinSubobject **)((char *)object + 0x18) = NULL;
        }
        if (shouldFree > 0) fn_80128668(object);
    }
    return object;
}
#pragma cplusplus off
extern void *memset(void *, s32, s32);
#pragma cplusplus on
extern "C" void *memset(void *, s32, s32);
#pragma cplusplus off
/* Initialize one 0x240-byte growcoin-array entry: clear its four owned-subobject pointers (+0x8/+0x10/+0x14/+0x18) and fill its text slots with the placeholder "zzz" string. */ void *initGrowcoinArrayEntry(void *entry) {
    u8 *base = (u8*)entry;
    u8 *p;
    u8 *end;
    *(u32*)(base + 8) = 0; *(u32*)(base + 0x10) = 0;
    *(u32*)(base + 0x14) = 0; *(u32*)(base + 0x18) = 0;
    memset(base + 0x2C, 0x7A, 3); base[0x2F] = 0;
    memset(base + 0x40, 0x7A, 3); base[0x43] = 0;
    memset(base + 0x45, 0x7A, 3); base[0x48] = 0;
    memset(base + 0x59, 0x7A, 3); base[0x5C] = 0;
    memset(base + 0x6D, 0x7A, 3); base[0x70] = 0;
    memset(base + 0x81, 0x7A, 3); base[0x84] = 0;
    memset(base + 0x8B, 0x7A, 3); base[0x8E] = 0;
    p = base + 0x95; do { memset(p, 0x7A, 3); p[3] = 0; p += 0x14; } while (p < base + 0x149);
    p = base + 0x149; do { memset(p, 0x7A, 3); p[3] = 0; p += 0x14; } while (p < base + 0x1FD);
    memset(base + 0x1FD, 0x7A, 3); base[0x200] = 0;
    memset(base + 0x225, 0x7A, 3); base[0x228] = 0;
    return entry;
}
extern s32 tryShowPopup(s32, s32);
#pragma cplusplus on
#pragma processor 750
/* Forward a per-player race event to its betamaster entry: events 1/6/8 stamp the 1.5s timer field (entry+0x44/0x48/0x4C), event 1 also pops the popup for a player in state 0x50, then the entry's handler Dispatch receives the event. */ extern "C" void dispatchBetaraceEvent(s32 playerIndex, s32 eventType, f32 eventValue) {
    extern void *betamasterInstance;
    extern s32 tryShowPopup(s32, s32);
    struct RaceEntry {
        u8 pad[0xC0];
    };
    struct BetaraceManager {
        u8 pad[0x9E4];
        RaceEntry entries[8];
    };
    class RaceEntryHandler {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8();
        virtual void Dispatch(void *, s32, f32);
    };
    u8 *entry;
    f32 savedValue;
    void *playerObject;
    RaceEntryHandler *handler;
    /* Dispatch a per-player race event to the matching betarace entry: for
     * events 1/6/8 stamp a 1.5s timer field, show popup 1 when event 1 fires
     * for a player in state 0x50, then forward the event to the entry's handler. */
    if (betamasterInstance != 0) {
        entry = (u8 *)&((BetaraceManager *)betamasterInstance)->entries[playerIndex];
        if (entry != 0) {
            savedValue = eventValue;
            switch (eventType) {
            case 8:
                *(f32 *)(entry + 0x4C) = lbl_80561688;
                break;
            case 1:
                *(f32 *)(entry + 0x44) = lbl_80561688;
                if (*(s32 *)((u8 *)getRegisteredObject(playerIndex) + 0x1F0) == 0x50)
                    tryShowPopup(1, 1);
                break;
            case 6:
                *(f32 *)(entry + 0x48) = lbl_80561688;
                break;
            case 0: case 2: case 3: case 4: case 5: case 7: case 9:
                break;
            }
            playerObject = getRegisteredObject(playerIndex);
            handler = *(RaceEntryHandler **)(entry + 0x10);
            handler->Dispatch(playerObject, eventType, savedValue);
        }
    }
}
#pragma cplusplus reset
#pragma processor reset
/* Empty stub callback in the bonus-entry group: does nothing. */
/* Empty no-op callback in the betamasterVTable stub run before isRacerStillRacing; runs only via its pointer-table entry. */ void bonusStubNoop(void) {

}

extern void freeNewArrayBlock(s32);
extern void *betamasterInstance;
extern s32 sPuddleTag;
#pragma cplusplus on
/* Query the betarace entry handler's state word (virtual slot 0x38) for this player; 0 when the betarace manager does not exist. */ extern "C" s32 getBetaraceEntryState(s32 playerIndex) {
    struct BonusEntryObj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual s32 v12();
    };
    u8 *manager = (u8 *)betamasterInstance;
    /* Query the v12() value of the bonus-entry object for this index (0 if no table). */
    if (manager != 0) {
        BonusEntryObj *entryObj = *(BonusEntryObj **)(manager + playerIndex * 0xC0 + 0x9F4);
        return entryObj->v12();
    }
    return 0;
}
#pragma cplusplus reset
/* Trivial stub callback in the bonus-entry group; always returns 0 (false). */
/* Trivial stub callback in the bonus-entry group; always returns 0 (false). */ s32 bonusStubReturnZero(void) { return 0; }

#pragma processor 750
/* Allocate a 'puddle' entry at pos with the given radius (inactive flag 0) and append it to the betamaster manager's puddle list. */ void createPuddleEntry(void *pos, f32 radius) {
    /* Allocate a 0x14-byte puddle entry, copy xyz from arg0 and store arg1, then append it to manager+0x220. */
    void *manager;
    void *puddleEntry;
    s32 count;
    void **entryList;
    f32 posX;
    f32 posY;
    f32 posZ;
    u32 zero;
    manager = betamasterInstance;
    if (manager != 0) {
        puddleEntry = (void *)operatorNew(0x14, &sPuddleTag);
        if (puddleEntry != 0) {
            posX = *(f32 *)((u8 *)pos + 0);
            zero = 0;
            posY = *(f32 *)((u8 *)pos + 4);
            *(f32 *)((u8 *)puddleEntry + 0) = posX;
            posZ = *(f32 *)((u8 *)pos + 8);
            *(f32 *)((u8 *)puddleEntry + 4) = posY;
            *(f32 *)((u8 *)puddleEntry + 8) = posZ;
            *(f32 *)((u8 *)puddleEntry + 0xC) = radius;
            *((u8 *)puddleEntry + 0x10) = zero;
        }
        count = *(s32 *)((u8 *)manager + 0x224);
        entryList = *(void ***)((u8 *)manager + 0x220);
        *(s32 *)((u8 *)manager + 0x224) = count + 1;
        entryList[count] = puddleEntry;
    }
}
/* Trivial stub callback between the puddle-entry adder and the score lookup; does nothing. */
/* Empty popup-id 3 draw stub: drawPopupExtras calls it with the screen-centre x, y and a size, but it does nothing in this build. */ void noopPopupDrawStub(void) {

}

#pragma processor 750
extern void WaitForNamedResource(void *);
extern char *getEveRecord(s32);
extern void *getDifficultyProperty(void *, s32, s32);
extern s32 isResourceRegistered(void *);
extern void *getQuietValueFile(const char *);
extern double ceil(double);
extern f32 lbl_80559EB0;
extern f32 lbl_805616D0;
extern s32 lbl_80559F48;
extern s32 sInfoKey;
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" f32 getDifficultyValue(s32 stageIndex, s32 difficultyType) {
    /* Look up a per-entry score/value: try the file's direct getter, else load a resource by formatted path and compute a rounded rate. */
    class MainInterface {
    public:
        virtual void d0();
        virtual s32 check(void *);
        virtual void d2();
        virtual void d3();
        virtual void *lookup(void *, void *);
        virtual void d5();
        virtual void d6();
        virtual f32 finish(void *);
        virtual f32 evaluate(void *, f32);
    };
    class ResourceInterface {
    public:
        virtual void *next(char *);
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();
        virtual void d5();
        virtual void d6();
        virtual f32 value(char *);
    };

    char pathBuffer[0x104];
    void *file;
    char *fileText;
    void *entryName;
    void *resource;
    void *resourceEntry;
    s32 fileCountInt;
    f32 value;
    f32 fileCount;
    f32 scaled;
    f32 rate;

    WaitForNamedResource(hiScoreTargetStrings + 0x5A4);
    file = getContestSlotEntry((void *)stageIndex);
    fileText = getEveRecord(*(s32 *)((u8 *)file + 4));
    entryName = getDifficultyProperty(hiScoreTargetStrings + 0x5B8, difficultyType, stageIndex);
    register u8 *strings = hiScoreTargetStrings;

    if (((MainInterface *)*(void **)((u8 *)file + 0x20))->check(entryName) == 0) {
        value = ((MainInterface *)*(void **)((u8 *)file + 0x20))->evaluate(
            (char *)(strings + 0x344), lbl_805616CC);
        entryName = ((MainInterface *)*(void **)((u8 *)file + 0x20))->lookup(
            (char *)(strings + 0x5D0), &lbl_80559F48);

        WaitForNamedResource(strings + 0x5A4);
        ((s32 (*)(char *, s32, char *, ...))boundedSprintf)(
            pathBuffer, 0x104, (char *)(strings + 0x5DC), entryName, fileText + 8);
        if (isResourceRegistered(pathBuffer) == 0) {
            ((s32 (*)(char *, s32, char *, ...))boundedSprintf)(
                pathBuffer, 0x104, (char *)(strings + 0x5E8), entryName, fileText + 8);
        }

        resource = getQuietValueFile(pathBuffer);
        if (resource != 0) {
            resourceEntry = ((ResourceInterface *)resource)->next((char *)&sInfoKey);
            value = ((ResourceInterface *)resourceEntry)->value(
                (char *)(strings + 0x5F4));
            releaseValueFile(resource);

            fileCountInt = *(s32 *)((u8 *)file + 0xC);
            fileCount = (f32)fileCountInt;
            scaled = value * fileCount;
            rate = lbl_80559EB0 * scaled;
            rate = rate / lbl_805616D0;
            value = lbl_805616D0 * (f32)ceil((double)rate);
        } else {
            ((void (*)(char *, ...))Abend_Log)(
                (char *)(strings + 0x600), pathBuffer);
        }
        return value;
    }

    return ((MainInterface *)*(void **)((u8 *)file + 0x20))->finish(entryName);
}

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw off
extern "C" void releaseFontBlock(s32 handle);
extern "C" void releaseTextureRef(s32 handle);
extern "C" void MRModel_ReleaseModel(s32 handle);
extern "C" void betamasterNoopTeardown(void);
extern "C" void shutdownModelSubsystem(void);
extern "C" void teardownPickupManager(void);
extern "C" void unregisterPhysicsListener(void *obj);
extern "C" void removeFromDispatchList(void *obj);
extern "C" void removeFromSecondDispatchList(void *obj);
extern "C" s32 lbl_8055E258;
extern "C" s32 lbl_80559ED0;
extern "C" s32 lbl_80559ED4;
extern "C" s32 lbl_80559ED8;
extern "C" s32 targetModelTexture;
extern "C" s32 sTargetSpinModel;
extern "C" s32 targetModelHandle;
extern "C" void *destroyBetaMaster(char *master, s32 shouldFree) {
    /* CodeWarrior's deleting destructor of the "betamaster" object: the 0xFE8-byte
       manager createBetamaster allocates, whose vtable betamasterVTable holds this function
       in slot +8.  It points the object and its three sub-objects back at their
       tables, releases the five save objects and the coin file, the per-car race
       entries at +0x9E4 and the growcoin arrays at +0x454, the four pointer arrays
       at +0x14, +0x220, +0x32C and +0x3B8 and the sounds at +0x444..+0x44C and
       +0x8E8/+0x8EC, clears the singleton pointer betamasterInstance and finally frees
       the object itself when shouldFree is positive. */
    char *entryCursor;    /* walks the race entries; their fields are absolute offsets from master */
    int entryIndex;
    Cleanup8014E9C4 *object;
    char *subObject;
    if (master) {
        /* back to the destructor's tables for the object and its three sub-objects */
        *(void **)(master+0) = betamasterVTable;
        *(void **)(master+4) = betamasterVTable+0x100;
        *(void **)(master+8) = betamasterVTable+0x11c;
        *(void **)(master+12) = betamasterVTable+0x130;
        /* the file of loadFontTexture and the five save objects of createSaveObject */
        releaseFontBlock(betamasterFontTexture);
        betamasterFontTexture = 0;
        object = (Cleanup8014E9C4 *)raceLayout1P;
        if (object) object->destroy(1);
        raceLayout1P = 0;
        object = (Cleanup8014E9C4 *)raceLayout2P;
        if (object) object->destroy(1);
        raceLayout2P = 0;
        object = (Cleanup8014E9C4 *)lbl_8055E240;
        if (object) object->destroy(1);
        lbl_8055E240 = 0;
        object = (Cleanup8014E9C4 *)lbl_8055E244;
        if (object) object->destroy(1);
        lbl_8055E244 = 0;
        object = (Cleanup8014E9C4 *)lbl_8055E248;
        if (object) object->destroy(1);
        lbl_8055E248 = 0;
        /* the race entries built at +0x9E4, 0xC0 bytes each, *count at +0xFE4:
           their bonus objects, their three loaded resources and their item list */
        entryCursor = master;
        for (entryIndex=0; entryIndex<*(s32 *)(master+0xfe4); entryCursor+=0xc0,entryIndex++) {
            object = *(Cleanup8014E9C4 **)(entryCursor+0x9f4);
            if (object) object->destroy(1);
            object = *(Cleanup8014E9C4 **)(entryCursor+0xa90);
            if (object) { if (object) object->destroy(1); }
            object = *(Cleanup8014E9C4 **)(entryCursor+0xa94);
            if (object) { if (object) object->destroy(1); }
            releaseTextureRef(*(s32 *)(entryCursor+0xaa0));
            releaseTextureRef(*(s32 *)(entryCursor+0xa9c));
            releaseTextureRef(*(s32 *)(entryCursor+0xa98));
            object = *(Cleanup8014E9C4 **)(entryCursor+0x9f0);
            if (object) object->destroy(1);
            object = *(Cleanup8014E9C4 **)(entryCursor+0x9ec);
            if (object) object->destroy(1);
            *(void **)(entryCursor+0x9ec) = 0;
        }
        /* the items of the array at +0x14; the last one frees what they share */
        {
            struct ItemDeleter {
                static inline void destroy(char *item) {
                    if (--lbl_8055E258 == 0) {
                        releaseTextureRef(targetModelTexture);
                        targetModelTexture = -1;
                        MRModel_ReleaseModel(lbl_80559ED4);
                        MRModel_ReleaseModel(lbl_80559ED8);
                        MRModel_ReleaseModel(sTargetSpinModel);
                        MRModel_ReleaseModel(lbl_80559ED0);
                        MRModel_ReleaseModel(targetModelHandle);
                        lbl_80559ED0 = -1;
                        sTargetSpinModel = -1;
                        targetModelHandle = -1;
                    }
                    if (item+0x20) releaseTextureRef(*(s32 *)(item+0x20));
                }
                static inline void del(char *item) {
                    if (item) {
                        destroy(item);
                        fn_80128668(item);
                    }
                }
            };
            int i;
            for (i=0; i<*(s32 *)(master+0x18); i++)
                ItemDeleter::del((*(char ***)(master+0x14))[i]);
        }
        /* the three arrays whose elements are plain allocations */
        {
            register int k;
            for (k=0; k<*(s32 *)(master+0x224); k++)
                fn_80128668((*(void ***)(master+0x220))[k]);
        }
        {
            register int k;
            for (k=0; k<*(s32 *)(master+0x330); k++)
                fn_80128668((*(void ***)(master+0x32c))[k]);
        }
        {
            register int k;
            for (k=0; k<*(s32 *)(master+0x3bc); k++)
                fn_80128668((*(void ***)(master+0x3b8))[k]);
        }
        /* the three sounds createSoundObject loaded for the manager */
        object = *(Cleanup8014E9C4 **)(master+0x44c);
        if (object) { if (object) object->destroy(1); }
        object = *(Cleanup8014E9C4 **)(master+0x444);
        if (object) { if (object) object->destroy(1); }
        object = *(Cleanup8014E9C4 **)(master+0x448);
        if (object) { if (object) object->destroy(1); }
        /* the three sub-objects registerPhysicsStateListenerThunk / addToDispatchList / addToSecondDispatchList built */
        subObject = master; if (master) subObject = master+12; removeFromSecondDispatchList(subObject);
        subObject = master; if (master) subObject = master+8; removeFromDispatchList(subObject);
        subObject = master; if (master) subObject = master+4; unregisterPhysicsListener(subObject);
        /* no manager any more, and the systems noopBetamasterSetupHook / registerSceneObjects started */
        betamasterInstance = 0;
        betamasterNoopTeardown();
        shutdownModelSubsystem();
        /* the 8 race entries themselves, through their cleanup destroyRaceEntry */
        __array_delete(master+0x9e4,(void *)destroyRaceEntry,0xc0,8);
        /* the coin file was there: release its object and stop the coin system */
        if (master+0x8f4 && *(u8 *)(master+0x8f4)) {
            object = *(Cleanup8014E9C4 **)(master+0x9d8);
            if (object) { if (object) object->destroy(1); }
            teardownPickupManager();
            *(u8 *)(master+0x8f4)=0;
        }
        /* the two sounds loaded for the pre-race show */
        if (master+0x8d4) {
            object = *(Cleanup8014E9C4 **)(master+0x8e8);
            if (object) { if (object) object->destroy(1); }
            object = *(Cleanup8014E9C4 **)(master+0x8ec);
            if (object) { if (object) object->destroy(1); }
        }
        /* the two growcoin arrays, through their cleanup destroyGrowcoinArray */
        __array_delete(master+0x454,(void *)destroyGrowcoinArray,0x240,2);
        /* the arrays live inside the object, so only their headers are reset */
        if (master+0x3b8) if (master+0x3b8) { *(s32 *)(master+0x3b8)=0; *(s32 *)(master+0x3bc)=0; *(s32 *)(master+0x3c0)=0; }
        if (master+0x32c) if (master+0x32c) { *(s32 *)(master+0x32c)=0; *(s32 *)(master+0x330)=0; *(s32 *)(master+0x334)=0; }
        if (master+0x220) if (master+0x220) { *(s32 *)(master+0x220)=0; *(s32 *)(master+0x224)=0; *(s32 *)(master+0x228)=0; }
        if (master+0x14) if (master+0x14) { *(s32 *)(master+0x14)=0; *(s32 *)(master+0x18)=0; *(s32 *)(master+0x1c)=0; }
        if (shouldFree>0) fn_80128668(master);
    }
    return master;
}
#pragma pop

extern s32 lbl_8055E258, lbl_80559ED0, lbl_80559ED4, lbl_80559ED8, targetModelTexture, sTargetSpinModel, targetModelHandle;
#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw off
extern "C" void releaseFontBlock(s32);
extern "C" void releaseTextureRef(s32);
extern "C" void MRModel_ReleaseModel(s32);
/* destructor body of an item in the 0x14 array; last one releases shared resources */
static inline void DestroyItem8014E9C4(char *item) {
    if (--lbl_8055E258 == 0) {
        releaseTextureRef(targetModelTexture);
        targetModelTexture = -1;
        MRModel_ReleaseModel(lbl_80559ED4);
        MRModel_ReleaseModel(lbl_80559ED8);
        MRModel_ReleaseModel(sTargetSpinModel);
        MRModel_ReleaseModel(lbl_80559ED0);
        MRModel_ReleaseModel(targetModelHandle);
        lbl_80559ED0 = -1;
        sTargetSpinModel = -1;
        targetModelHandle = -1;
    }
    if (item+0x20) releaseTextureRef(*(s32 *)(item+0x20));
}
/* delete of an item: destructor body, then free */
static inline void DeleteItem8014E9C4(char *item) {
    if (item) {
        DestroyItem8014E9C4(item);
        fn_80128668(item);
    }
}
extern "C" void releaseTextureRef(s32);
extern "C" void MRModel_ReleaseModel(s32);
extern "C" void betamasterNoopTeardown(void), shutdownModelSubsystem(void), teardownPickupManager(void);
extern "C" void unregisterPhysicsListener(void *), removeFromDispatchList(void *), removeFromSecondDispatchList(void *);
/* pointer array member (data, count, capacity) */
struct PtrArray8014E9C4 { void **data; s32 count; s32 capacity; };
static inline void FreeAll8014E9C4(PtrArray8014E9C4 *a) {
    int i;
    for (i = 0; i < a->count; i++)
        fn_80128668(a->data[i]);
}
static inline void DeleteAll8014E9C4(PtrArray8014E9C4 *a) {
    int i;
    for (i = 0; i < a->count; i++)
        DeleteItem8014E9C4((char *)a->data[i]);
}
#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw off
#pragma pop
#pragma cplusplus on

#pragma cplusplus off
#pragma processor reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
/* Virtual destructor for the node-pool owner: restore the vtable, release the two owned SoundDash sounds (+0x125C, then +0x1258), delete the 16-node array at +4, and free self when deleteFlag > 0. */
extern "C" void *destroyNodePoolOwner(void *self, s32 deleteFlag) {
    /* Owned sound handle: virtual slot 0 releases the sound (argument 1 = release now). */
    class SoundHandle {
    public:
        virtual void release(s32);
    };
    if (self != 0) {
        SoundHandle *ownedSound2 = *(SoundHandle **)((char *)self + 0x125C);
        *(void **)self = lbl_8032E190;
        if (ownedSound2 != 0) {
            if (ownedSound2 != 0) ownedSound2->release(1);
        }
        SoundHandle *ownedSound1 = *(SoundHandle **)((char *)self + 0x1258);
        if (ownedSound1 != 0) {
            if (ownedSound1 != 0) ownedSound1->release(1);
        }
        __array_delete((char *)self + 4, (void *)freeObjectIfRequested, 0x124, 0x10);
        if (deleteFlag > 0) {
            fn_80128668(self);
        }
    }
    return self;
}
#pragma cplusplus reset

/* Free the ring-heap object through MemFreeRing when the delete flag is set, then return the (possibly freed) pointer; deleting-destructor helper used as an array deleter. */ s32 freeObjectIfRequested(s32 obj, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (obj != 0 && deleteFlag > 0) {
        fn_80128668((void *)obj);
    }
    return obj;
}

extern s32 deleteTextEntryRecord(s32, s32);
void *destroyTextEntryPool(void *object, int deleteFlag) {
    /* Destructor-like cleanup of the text-entry pool owner: destroy the 16
     * inline text-entry records (0xF8 bytes each) that follow the container
     * bookkeeping at +4/+8/+0xC, clear that bookkeeping, and free the owner
     * when deleteFlag > 0. */
    struct Container {
        int unknown_0;
        int entries;
        int entryCount;
        int entryCapacity;
    };
    struct Container *self = (struct Container *)object;
    if (object != 0) {
        if (&self->entries != 0) {
            __array_delete((char *)self + 0x10, (void *)deleteTextEntryRecord, 0xF8, 0x10);
            if (&self->entries != 0) {
                self->entries = 0;
                self->entryCount = 0;
                self->entryCapacity = 0;
            }
        }
        if (deleteFlag > 0) {
            ((void (*)(void *))fn_80128668)(self);
        }
    }
    return self;
}

/* CodeWarrior array-element deleting-destructor helper: free the element via the C++ object free helper (MemFreeRing source 3) when deleting, then return the element. */ s32 deleteTextEntryRecord(s32 object, s32 deleteFlag) {
#define MemFreeObject fn_80128668
    /* CodeWarrior array-element deleting-destructor helper: free the element with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        MemFreeObject((void *)object);
    }
    return object;
#undef MemFreeObject
}

      extern void fn_80128668();
extern void noopBetamasterResetHook(void *arg0);
extern void disablePickupGroup(s32 arg0);
extern void updatePickups(void);
extern void deactivateAllModelEntries(void);
extern void *memset(void *arg0, s32 arg1, s32 arg2);
extern s32 operatorNew(s32 arg0, void *arg1);
extern s32 createAnimList(s32 arg0);
extern void fn_8014F194(void *arg0);
extern s32 createSaveObject(void *arg0);
extern char lbl_8032DB34[];
extern char lbl_8032DB40[];
#pragma push
#pragma optimization_level 3
#pragma opt_pointer_aliasing on
s32 *appendIntValue(void *array, s32 *__restrict value) {
    /* Append *value to the growable s32 array at `array` (data pointer at +0, count at +4):
     * bump the count, store the value, and return the new slot. */
    s32 index = ((s32 *)array)[1];
    s32 *data = *(s32 **)array;
    s32 newIndex = index + 1;
    ((s32 *)array)[1] = newIndex;
    data[index] = *value;
    return &data[index];
}
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void *fn_8015011C(void *arg0, void *arg1) {
    struct Vec2 {
        f32 x;
        f32 y;
        Vec2() {}
        Vec2(f32 x_, f32 y_) : x(x_), y(y_) {}
        Vec2 &operator+=(const Vec2 &rhs) {
            x += rhs.x;
            y += rhs.y;
            return *this;
        }
    };
    class Entry {
    public:
        virtual const char *m8();
        virtual s32 has(const void *);
        virtual void d2();
        virtual const char *m14(const void *);
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual f32 m28(const void *, f32);
        virtual void d9();
        virtual s32 m30(const void *, s32);
        virtual void d11(); virtual void d12();
        virtual Vec2 m3C(const void *);
        virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18();
        virtual s32 m54(const void *, const void *);
    };
    class Vol {
    public:
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13();
        virtual void m40(s32);
    };
    extern s32 RegisterTextureByName(void *, s32);
    extern void *findActionSequenceByName(const char *);
    extern void *MRModel_LoadModel(void *);
    extern u8 *ResourceEntry_GetName(void *);
    extern void mrModelRegisterNameOverrides(void *, s32);
    extern void MRModel_ReleaseResource(void *);
    extern s32 mrModelCreateFromPath(void *, s32, s32);
    extern void snapPointToGround(void *);
    extern void queueGroundInfluenceBool(void *, s32, f32, f32);
    extern void invalidateIndex(void *);
    extern void probeGroundSurface(void *, void *);
    extern void *getSessionOwner(void);
    extern void MRModel_GetBoundingBoxArray(s32, f32 *);
    extern void samplePathAtPoint(void *, void *, const Vec2 &);
    extern f64 mslSqrt(f32);
    extern void PSVECCrossProduct(const f32 *, const f32 *, f32 *);
    extern f64 acosThunk(f32);
    extern s32 scratchArenaAlloc(s32);
    extern s32 createStaticObjectInstance(void *, f32 *, s32);
    extern u8 sBoxShapeVtable[];
    extern void *sBoundKeyFormat;
    extern u8 lbl_80559F98;
    extern u8 lbl_80559FA0;
    extern u8 lbl_80559FA8;
    extern u8 lbl_80559FB0;
    extern s32 lbl_8055E258;
    extern s32 targetModelHandle;
    extern s32 sTargetSpinModel;
    extern s32 lbl_80559ED0;
    extern s32 lbl_80559ED4;
    extern s32 lbl_80559ED8;
    extern s32 targetModelTexture;
    struct Helper {
        static inline void overrideTex(u8 *model, const u8 *tex) {
            void *res = MRModel_LoadModel(model);
            u8 ov[0x2C];
            s32 i;
            memset(ov, 0, 0x2C);
            {
                u8 *dp_ = ov + 0x14;
                s32 n_ = 0x10;
                while ((s8)(*dp_++ = *tex++) != 0) {
                    if (--n_ <= 0) {
                        dp_[-1] = 0;
                        break;
                    }
                }
            }
            *(s32 *)(ov + 0x10) = 1;
            for (i = 0; i < *(s32 *)res; i++) {
                const u8 *sp_ = ResourceEntry_GetName(*(u8 **)((u8 *)res + 4) + i * 0x10);
                u8 *dp_ = ov;
                s32 n_ = 0x10;
                while ((s8)(*dp_++ = *sp_++) != 0) {
                    if (--n_ <= 0) {
                        dp_[-1] = 0;
                        break;
                    }
                }
                mrModelRegisterNameOverrides(ov, 1);
            }
            MRModel_ReleaseResource(res);
        }
    };
    u8 *strings = hiScoreTargetStrings;
    u8 *m3;
    u8 *m2;
    u8 *m1;
    Entry *entry = (Entry *)arg1;
    u8 *self = (u8 *)arg0;
    f32 mtx[12];
    *(s32 *)(self + 0x20) = RegisterTextureByName(strings + 0xB28, 0);
    *(const char **)(self + 0xD0) = entry->m8();
    *(void **)(self + 0xC) = findActionSequenceByName(entry->m8());
    {
        const void *typeKey = &lbl_80559F98;
        const void *typeTable = strings + 0xB38;
        *(s32 *)(self + 0x38) = entry->has(typeKey) ? entry->m54(typeKey, typeTable) : 2;
    }
    *(u8 *)(self + 0xCC) = (u8)entry->m30(&lbl_80559FA0, 1);
    *(s32 *)(self + 0x38) = 3;
    if (*(s32 *)(self + 0x38) == 4) {
        if (entry->has(strings + 0xB54) != 0) {
            *(void **)(self + 0x10) = findActionSequenceByName(entry->m14(strings + 0xB54));
        } else {
            Abend_Log(strings + 0xB64, entry->m8());
            *(void **)(self + 0x10) = *(void **)(self + 0xC);
        }
        *(f32 *)(self + 0x1C) = entry->m28(strings + 0xBC4, 2.0f);
    }
    if (lbl_8055E258++ == 0) {
        m1 = strings + 0xBD0;
        m2 = strings + 0xBE0;
        m3 = strings + 0xBF0;
        {
            const u8 *tex = &lbl_80559FA8;
            void *res = MRModel_LoadModel(m1);
            u8 ov[0x2C];
            s32 i;
            memset(ov, 0, 0x2C);
            {
                s32 n_ = 0x10;
                u8 *dp_ = ov + 0x14;
                while ((s8)(*dp_++ = *tex++) != 0) {
                    if (--n_ <= 0) {
                        dp_[-1] = 0;
                        break;
                    }
                }
            }
            *(s32 *)(ov + 0x10) = 1;
            for (i = 0; i < *(s32 *)res; i++) {
                const u8 *sp_ = ResourceEntry_GetName(*(u8 **)((u8 *)res + 4) + i * 0x10);
                s32 n_ = 0x10;
                u8 *dp_ = ov;
                while ((s8)(*dp_++ = *sp_++) != 0) {
                    if (--n_ <= 0) {
                        dp_[-1] = 0;
                        break;
                    }
                }
                mrModelRegisterNameOverrides(ov, 1);
            }
            MRModel_ReleaseResource(res);
        }
        {
            const u8 *tex = &lbl_80559FA8;
            void *res = MRModel_LoadModel(m2);
            u8 ov[0x2C];
            s32 i;
            memset(ov, 0, 0x2C);
            {
                s32 n_ = 0x10;
                u8 *dp_ = ov + 0x14;
                while ((s8)(*dp_++ = *tex++) != 0) {
                    if (--n_ <= 0) {
                        dp_[-1] = 0;
                        break;
                    }
                }
            }
            *(s32 *)(ov + 0x10) = 1;
            for (i = 0; i < *(s32 *)res; i++) {
                const u8 *sp_ = ResourceEntry_GetName(*(u8 **)((u8 *)res + 4) + i * 0x10);
                s32 n_ = 0x10;
                u8 *dp_ = ov;
                while ((s8)(*dp_++ = *sp_++) != 0) {
                    if (--n_ <= 0) {
                        dp_[-1] = 0;
                        break;
                    }
                }
                mrModelRegisterNameOverrides(ov, 1);
            }
            MRModel_ReleaseResource(res);
        }
        {
            const u8 *tex = &lbl_80559FA8;
            void *res = MRModel_LoadModel(m3);
            u8 ov[0x2C];
            s32 i;
            memset(ov, 0, 0x2C);
            {
                s32 n_ = 0x10;
                u8 *dp_ = ov + 0x14;
                while ((s8)(*dp_++ = *tex++) != 0) {
                    if (--n_ <= 0) {
                        dp_[-1] = 0;
                        break;
                    }
                }
            }
            *(s32 *)(ov + 0x10) = 1;
            for (i = 0; i < *(s32 *)res; i++) {
                const u8 *sp_ = ResourceEntry_GetName(*(u8 **)((u8 *)res + 4) + i * 0x10);
                s32 n_ = 0x10;
                u8 *dp_ = ov;
                while ((s8)(*dp_++ = *sp_++) != 0) {
                    if (--n_ <= 0) {
                        dp_[-1] = 0;
                        break;
                    }
                }
                mrModelRegisterNameOverrides(ov, 1);
            }
            MRModel_ReleaseResource(res);
        }
        targetModelHandle = mrModelCreateFromPath(m2, 1, 0);
        lbl_80559ED0 = mrModelCreateFromPath(m1, 0, 0);
        sTargetSpinModel = mrModelCreateFromPath(m3, 0, 0);
        lbl_80559ED4 = mrModelCreateFromPath(strings + 0xC00, 0, 0);
        lbl_80559ED8 = mrModelCreateFromPath(strings + 0xC18, 0, 0);
        targetModelTexture = RegisterTextureByName(strings + 0xC28, 0);
    }
    {
        Vec2 sum;
        Vec2 dir;
        Vec2 fwd;
        s32 count = 0;
        char buf[0x20];
        sum.x = 0.0f;
        sum.y = 0.0f;
        for (;;) {
            ((s32 (*)(char *, const char *, ...))sprintf)(buf, (const char *)&sBoundKeyFormat, count);
            if (entry->has(buf) == 0) {
                break;
            }
            count++;
            sum += entry->m3C(buf);
        }
        sum.x *= 1.0f / (f32)count;
        sum.y *= 1.0f / (f32)count;
        *(f32 *)(self + 0x0) = sum.x;
        *(f32 *)(self + 0x4) = 0.0f;
        *(f32 *)(self + 0x8) = sum.y;
        snapPointToGround(self);
        queueGroundInfluenceBool(self + 4, 1, *(f32 *)(self + 0x0), *(f32 *)(self + 0x8));
        *(f32 *)(self + 0x24) = sum.x;
        *(f32 *)(self + 0x28) = 0.0f;
        *(f32 *)(self + 0x2C) = sum.y;
        invalidateIndex(self + 0x30);
        probeGroundSurface(self + 0x30, self + 0x24);
        *(f32 *)(self + 0xBC) = 0.0f;
        *(u32 *)(self + 0x3C) = 0xFF00FF00;
        *(u32 *)(self + 0x40) = 0xFF64FF64;
        *(u32 *)(self + 0x44) = 0x6000FF00;
        *(u32 *)(self + 0x48) = 0x6064FF64;
        *(u32 *)(self + 0x4C) = 0xFF00D200;
        *(u32 *)(self + 0x50) = 0xFFFF0000;
        *(u32 *)(self + 0x54) = 0xFFFF6464;
        *(u32 *)(self + 0x58) = 0x60FF0000;
        *(u32 *)(self + 0x5C) = 0x60FF6464;
        *(u32 *)(self + 0x60) = 0xFFD20000;
        *(u32 *)(self + 0x64) = 0xFF0000FF;
        *(u32 *)(self + 0x68) = 0xFF6464FF;
        *(u32 *)(self + 0x6C) = 0x600000FF;
        *(u32 *)(self + 0x70) = 0x606464FF;
        *(u32 *)(self + 0x74) = 0xFF0000D2;
        *(u32 *)(self + 0x8C) = 0xFF4000C4;
        *(u32 *)(self + 0x90) = 0xFF4064C4;
        *(u32 *)(self + 0x94) = 0x604000C4;
        *(u32 *)(self + 0x98) = 0xFF4064C4;
        *(u32 *)(self + 0x9C) = 0xFF4000C4;
        *(u32 *)(self + 0xA0) = 0xFF4000C4;
        *(u32 *)(self + 0xA4) = 0xFF4064C4;
        *(u32 *)(self + 0xA8) = 0x604000C4;
        *(u32 *)(self + 0xAC) = 0xFF4064C4;
        *(u32 *)(self + 0xB0) = 0xFF4000C4;
        *(s32 *)(self + 0xB8) = 0;
        *(s32 *)(self + 0xC0) = 0;
        {
            s32 i;
            for (i = 0; i < 8; i++) {
                self[0xC4 + i] = 0;
            }
        }
        {
            void *track = getSessionOwner();
            if (*(s32 *)(self + 0x38) == 3) {
                f32 bbox[6];
                f32 cross[3];
                struct { u8 *node; f32 t; s32 pad; } trackRes;
                f32 vecA[3];
                f32 vecB[3];
                f32 halfX, halfZ, halfY;
                u8 *vol;

                MRModel_GetBoundingBoxArray(lbl_80559ED4, bbox);
                mtx[0] = 1.0f; mtx[1] = 0.0f; mtx[2] = 0.0f;
                mtx[3] = 0.0f; mtx[4] = 1.0f; mtx[5] = 0.0f;
                mtx[6] = 0.0f; mtx[7] = 0.0f; mtx[8] = 1.0f;
                mtx[9] = 0.0f; mtx[10] = 0.0f; mtx[11] = 0.0f;
                mtx[9] = *(f32 *)(self + 0x0);
                mtx[10] = *(f32 *)(self + 0x4);
                mtx[11] = *(f32 *)(self + 0x8);
                samplePathAtPoint(&trackRes, track, Vec2(*(f32 *)(self + 0x0), *(f32 *)(self + 0x8)));
                {
                    u8 *next = *(u8 **)(trackRes.node + 0x14);
                    u8 *node = trackRes.node;
                    f32 t = trackRes.t;
                    f32 nx = *(f32 *)(node + 8);
                    f32 dx = *(f32 *)(next + 8) - nx;
                    f32 ny = *(f32 *)(node + 0xC);
                    f32 nextY = *(f32 *)(next + 0xC);
                    dir.x = nx + t * dx;
                    dir.y = ny + t * (nextY - ny);
                    f32 invLen = 1.0f / (f32)mslSqrt(dir.x * dir.x + dir.y * dir.y);
                    dir.x *= invLen;
                    dir.y *= invLen;
                    fwd.x = mtx[6];
                    fwd.y = mtx[8];
                    vecB[0] = dir.x; vecB[1] = 0.0f; vecB[2] = dir.y;
                    vecA[0] = fwd.x; vecA[1] = 0.0f; vecA[2] = fwd.y;
                    PSVECCrossProduct(vecA, vecB, cross);
                    bool isPos = cross[1] > 0.0f;
                    if (isPos) {
                        *(f32 *)(self + 0xBC) = (f32)acosThunk(fwd.y * dir.y + fwd.x * dir.x);
                    } else {
                        *(f32 *)(self + 0xBC) = -(f32)acosThunk(fwd.y * dir.y + fwd.x * dir.x);
                    }
                }
                halfX = 1.0f + ((bbox[1] - bbox[0]) * 1.5f) / 2.0f;
                halfZ = 1.0f + ((bbox[5] - bbox[4]) * 1.5f) / 2.0f;
                halfY = 1.0f + (bbox[3] - bbox[2]);
                vol = (u8 *)operatorNew(0x38, &lbl_80559FB0);
                if (vol != 0) {
                    *(s32 *)(vol + 0x0C) = 0;
                    *(s32 *)(vol + 0x04) = 0;
                    *(s32 *)(vol + 0x08) = 0;
                    *(u32 *)(vol + 0x18) = 0x424F5820;
                    *(f32 *)(vol + 0x10) = 0.0f;
                    *(f32 *)(vol + 0x14) = 0.0f;
                    *(s32 *)(vol + 0x20) = 100;
                    *(s32 *)(vol + 0x1C) = 0;
                    *(void **)(vol + 0x00) = sBoxShapeVtable;
                    *(f32 *)(vol + 0x24) = halfX;
                    *(f32 *)(vol + 0x28) = halfY;
                    *(f32 *)(vol + 0x2C) = halfX;
                    *(s32 *)(vol + 0x34) = 0;
                    *(f32 *)(vol + 0x30) = 0.2f + (f32)mslSqrt(halfX * halfX + (halfX * halfX + halfY * halfY));
                }
                *(void **)(self + 0xB4) = vol;
                ((Vol *)vol)->m40(1000);
                *(s32 *)(self + 0xC0) = scratchArenaAlloc(1);
                *(s32 *)(self + 0xB8) = createStaticObjectInstance(*(void **)(self + 0xB4), mtx, *(s32 *)(self + 0xC0));
                {
                    u8 *b = *(u8 **)(self + 0xB4);
                    *(f32 *)(b + 0x24) = halfX;
                    *(f32 *)(b + 0x28) = halfY;
                    *(f32 *)(b + 0x2C) = halfZ;
                }
            }
        }
    }
    return self;
}
#pragma pop

#pragma pop
/* CodeWarrior deleting-destructor helper: free the object via the C++ deallocator (MemFreeRing source 3) when the delete flag is positive, then return it. */ s32 deleteObjectIfDeleting27(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

#define freeCppObject fn_80128668 /* C++ "new" deallocator: MemFreeRing(object, 3) */
/* Free the object through the C++ deallocator when deleteFlag is positive, then return it. */ s32 deleteTrivialObjectIfDeleting4(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object through the
     * deallocator when deleteFlag is positive, then return the object pointer. */
    if (object != 0 && deleteFlag > 0) {
        freeCppObject();
    }
    return object;
}
#undef freeCppObject

/* Setter for the integer field at +0x20 (index 8) of a small engine object. */ void setObjectValueAt0x20(void *obj, s32 value) {
    // Store a value in the s32 field at offset 0x20 of an object.
    ((s32 *)obj)[8] = value;
}

s32 deleteTextEntryRecord(s32 arg0, s32 arg1);
s32 deleteTextEntryRecord(s32, s32);
#pragma push
#pragma scheduling off
#pragma peephole off
/* Betamaster reset (vtable slot +0x10 of the "betamaster" object whose
 * vtable is betamasterVTable, built by createBetamaster): clears the per-car coin
 * records when the coin_file feature is present, resets the growcoin /
 * MechaSimpleArray tables, stops the "prerace.sfx" sound and clears the
 * flag saying that sound has been started. */
/* Betamaster reset: clear the per-car coin records when the coin_file feature is present, reset the pickup tables, stop the "prerace.sfx" sound and clear its started flag. */ void resetBetaMaster(void *object) {
    /* One of the game's Sound objects (created by createSoundObject, pool tag
     * "Sound"); its update Sound3D_update stops the sound when +0x4A is set. */
    struct Sound {
        char pad_0[0x4A];
        u8 stopRequested; /* +0x4A */
        char pad_4B[1];
        u8 stopWhenDone;  /* +0x4C */
    };
    /* The bet/race manager, 0xFE8 bytes allocated as "betamaster". */
    struct BetaMaster {
        char pad_0[0x44C];
        struct Sound *preraceSfx; /* +0x44C: "prerace.sfx" */
        u8 preraceSfxStarted;     /* +0x450 */
        char pad_451[0x8F4 - 0x451];
        u8 coinEnabled;           /* +0x8F4: set when coin_file exists */
        char pad_8F5[3];
        u8 coinRecords[0xE0];     /* +0x8F8: 8 x 0x1C, one record per car */
    };
    struct BetaMaster *master = (struct BetaMaster *)object;
    struct Sound *preraceSfx;

    noopBetamasterResetHook(object);
    if (master->coinEnabled != 0) {
        memset(master->coinRecords, 0, sizeof(master->coinRecords));
        disablePickupGroup(1);
        updatePickups();
    }
    deactivateAllModelEntries();
    preraceSfx = master->preraceSfx;
    if (preraceSfx != 0) {
        preraceSfx->stopRequested = 1;
        preraceSfx->stopWhenDone = 0;
    }
    master->preraceSfxStarted = 0;
}

#pragma pop
#pragma push
extern f32 sTwoPi, lbl_805616E0, lbl_805616E4, lbl_805616E8, lbl_805616B8;
extern f32 lbl_805616F8, lbl_80559EC8;
extern f64 lbl_805616F0;
extern double sin(double), cos(double), floor(double);
extern f32 getGreenFlagTimeRemaining(void);
extern s32 isDeitySlotFinished(s32), getVehicleSlotIndex(s32), activateNearbyRecords(s32);
extern void updatePickupGroups(void), noopSingleRecordFinishHook(void), warnPlayerCannotFinish(f32);
extern void enablePickupGroup(s32);
extern void *getSceneState(void);
typedef void (*SetXf80150BDC)(void *, f32 *, f32 *, f32 *);
typedef s32 (*GetFn80150BDC)(void *);

/* Place an effect object at its stored position with an identity rotation
 * (vtable slot +0x28 of the object's model). */
static inline void fn_80150BDC_PlaceEffect(void *e, f32 one, f32 zero) {
    f32 m[12], scale[3], trans[3];
    m[0]=one; m[1]=zero; m[2]=zero; m[3]=zero; m[4]=one; m[5]=zero; m[6]=zero; m[7]=zero; m[8]=one; m[9]=zero; m[10]=zero; m[11]=zero;
    m[9]=*(f32 *)((char *)e + 8); m[10]=*(f32 *)((char *)e + 0xC); m[11]=*(f32 *)((char *)e + 0x10);
    scale[0]=zero; scale[1]=zero; scale[2]=zero; trans[0]=zero; trans[1]=zero; trans[2]=zero;
    (*(SetXf80150BDC *)(*(char **)*(void **)e + 0x28))(*(void **)e, m, trans, scale);
}
#pragma dont_inline on
void fn_80150BDC(void *arg0) {
    char *b = (char *)arg0;
    f32 f29 = sTimerStep, f30 = sOneScale, f31 = lbl_80561648;
    f32 f28 = lbl_805616E0, f27 = sTwoPi;
    s32 r30, r31, played;
    void *r25, *r23, *r26;
    f32 f0, f1, f2, f26, f25;
    s32 tmp;

    for (r30 = 0, r31 = 0; r30 < *(s32 *)(b + 0x18); r30++, r31 += 4) {
        r25 = *(void **)(*(char **)(b + 0x14) + r31);
        r23 = *(void **)((char *)r25 + 0xB8);
        if (r23 != 0) {
            f2 = (f32)sin(f27 * (f32)fmodThunk(lbl_80559EC8 * sCurrentGameTime, sOneDouble));
            f26 = f2 * f28 + *(f32 *)((char *)r25 + 0xBC);
            *(f32 *)((char *)r23 + 0x24) = *(f32 *)r25;
            *(f32 *)((char *)r23 + 0x28) = *(f32 *)((char *)r25 + 4);
            *(f32 *)((char *)r23 + 0x2C) = *(f32 *)((char *)r25 + 8);
            r26 = *(void **)((char *)r25 + 0xB8);
            f25 = (f32)cos(f26);
            f1 = (f32)sin(f26);
            *(f32 *)((char *)r26 + 0) = f25;
            *(f32 *)((char *)r26 + 4) = f31;
            *(f32 *)((char *)r26 + 8) = -f1;
            *(f32 *)((char *)r26 + 0xC) = f31;
            *(f32 *)((char *)r26 + 0x10) = f30;
            *(f32 *)((char *)r26 + 0x14) = f31;
            *(f32 *)((char *)r26 + 0x18) = f1;
            *(f32 *)((char *)r26 + 0x1C) = f31;
            *(f32 *)((char *)r26 + 0x20) = f25;
        }
        if (getSequenceTriggerResetsThunk(*(s32 *)((char *)r25 + *(s32 *)((char *)r25 + 0x14) * 4 + 0xC)) != 0 ||
            isActionSequenceInLapGap(*(s32 *)((char *)r25 + *(s32 *)((char *)r25 + 0x14) * 4 + 0xC)) != 0) {
            f0 = *(f32 *)((char *)r25 + 0x34) - f29;
            if (f31 > f0) f0 = f31;
            *(f32 *)((char *)r25 + 0x34) = f0;
        }
        if (isActionSequenceIdle(*(s32 *)((char *)r25 + *(s32 *)((char *)r25 + 0x14) * 4 + 0xC)) == 0) {
            f0 = *(f32 *)((char *)r25 + 0x34);
            *(f32 *)((char *)r25 + 0x34) = (f0 > f29) ? f0 : f29;
        }
        if (*(s32 *)((char *)r25 + 0x38) == 4) {
            f0 = *(f32 *)((char *)r25 + 0x18) - f29;
            *(f32 *)((char *)r25 + 0x18) = f0;
            if (f0 < f31) {
                *(s32 *)((char *)r25 + 0x14) = 1 - *(s32 *)((char *)r25 + 0x14);
                *(f32 *)((char *)r25 + 0x18) = *(f32 *)((char *)r25 + 0x1C);
            }
        }
    }

    played = 0;
    f29 = getGreenFlagTimeRemaining();
    if (*(u8 *)(b + 0x450) == 0 && f29 < lbl_805616E4) {
        *(u8 *)(b + 0x450) = 1;
        if (*(void **)(b + 0x44C) != 0 && isChallengeTaskActive() == 0 && getRecordPlayerCount() == 1 && isSceneActive() == 0) {
            void *p = *(void **)(b + 0x44C);
            *(s8 *)((char *)p + 0x49) = 1;
            *(s8 *)((char *)p + 0x4B) = 0;
            *(s8 *)((char *)p + 0x4A) = 0;
        }
    }
    if (*(u8 *)(b + 0x8E4) == 0 && f29 <= lbl_80561648 && isChallengeTaskActive() == 0) {
        void *p = *(void **)(b + 0x8E8);
        *(u8 *)(b + 0x8E4) = 1;
        if (p != 0) {
            *(s8 *)((char *)p + 0x4A) = 1;
            *(s8 *)((char *)p + 0x4C) = 0;
        }
    }
    if (*(u8 *)(b + 0x8F4) != 0) updatePickupGroups();

    {
        char *r28 = b + 0x9E4, *r31p = b;
        s32 r29, r22;
        f32 ff30 = lbl_80561648, ff29 = lbl_8056166C;
        for (r29 = 0; r29 < gCarCount; r29++, r28 += 0xC0, r31p += 0x1C) {
            fn_80149F2C(r28, b + 0x14, b + 0x220);
            if (isDeitySlotFinished(r29) == 0) {
                s32 over = *(f32 *)(b + 0x8D4) > *(f32 *)(b + 0x8DC);
                if (over) {
                    if (*(u8 *)(r28 + 0xA0) == 0) latchCarFinish(r28);
                } else if (*(s32 *)((char *)getRegisteredObject(r29) + 0x1F0) == 0x50) {
                    played = 1;
                    if (getGradeRank((s32)*(f32 *)(r28 + 0x14)) == 0 && *(u8 *)(b + 0x8F4) != 0) {
                        enablePickupGroup(1);
                        *(s8 *)(r31p + 0x8F8) = 1;
                    }
                    if (getRecordEntryCount() == 1) { getRegisteredObject(r29); noopSingleRecordFinishHook(); }
                    tmp = activateNearbyRecords(r29);
                    if (tmp > 0) dispatchBetaraceEvent(r29, 5, (f32)tmp);
                }
            } else if (*(s32 *)((char *)getRegisteredObject(r29) + 0x1F0) == 0x50) {
                char *r24 = b + 0x454, *r23p = b;
                for (r22 = 0; r22 < getRecordPlayerCount(); r22++, r24 += 0x240, r23p += 0x240) {
                    if (r29 == getVehicleSlotIndex(r22)) {
                        if (*(u8 *)(r28 + 0xA0) == 0) showTargetScorePanel(r28, (s32)r24);
                        if (*(s32 *)(r23p + 0x454) == 2 && getRecordPlayerCount() > 1) {
                            s32 flag;
                            s32 lt = *(f32 *)(b + 0x8DC) - *(f32 *)(b + 0x8D4) < *(f32 *)(b + 0x8D8);
                            if (lt) {
                                flag = 0;
                            } else {
                                *(f32 *)(b + 0x8DC) = *(f32 *)(b + 0x8D4) + *(f32 *)(b + 0x8D8);
                                flag = 1;
                            }
                            if (flag != 0) {
                                if (*(f32 *)(r28 + 0x98) < ff30) *(f32 *)(r28 + 0x98) = *(f32 *)(b + 0x8D4);
                            } else {
                                f1 = *(f32 *)(b + 0x8DC) - *(f32 *)(b + 0x8D4);
                                if (ff30 > f1) f1 = ff30;
                                f0 = *(f32 *)(b + 0x8DC) - ((f32)floor(f1) - ff29);
                                if (*(f32 *)(r28 + 0x98) < ff30) *(f32 *)(r28 + 0x98) = f0;
                            }
                        }
                    }
                }
            }
        }
    }

    f31 = sOneScale; f30 = lbl_80561648; f29 = lbl_805616E8;
    {
        s32 r22, r29;
        for (r22 = 0, r29 = 0; r22 < *(s32 *)(b + 0x330); r22++, r29 += 4) {
            void *e = *(void **)(*(char **)(b + 0x32C) + r29);
            if (*(u8 *)((char *)e + 4) != 0) {
                f32 m[12], w[3], q[3];
                m[0]=f31; m[1]=f30; m[2]=f30; m[3]=f30; m[4]=f31; m[5]=f30; m[6]=f30; m[7]=f30; m[8]=f31; m[9]=f30; m[10]=f30; m[11]=f30;
                m[9]=*(f32 *)((char *)e + 8); m[10]=*(f32 *)((char *)e + 0xC); m[11]=*(f32 *)((char *)e + 0x10);
                f25 = (f32)fmodThunk(f29 * sCurrentGameTime, lbl_805616F0);
                f26 = (f32)cos(f25); f1 = (f32)sin(f25);
                m[0]=f26; m[1]=f30; m[3]=f30; m[2]=-f1; m[4]=f31; m[5]=f30; m[6]=f1; m[7]=f30; m[8]=f26;
                if (*(u32 *)((char *)getSceneState() + 0x10) & 2) { m[0]=-m[0]; m[1]=-m[1]; m[2]=-m[2]; }
                q[0]=f30; q[1]=f30; q[2]=f30; w[0]=f30; w[1]=f30; w[2]=f30;
                { void **vp = *(void ***)((char *)e + 0); void *vt = *vp; ((SetXf80150BDC)*(void **)((char *)vt + 0x28))(vp, m, w, q); }
            } else if (((GetFn80150BDC)*(void **)((char *)*(void **)((char *)e + 0x18) + 8))(e) != 0 && sCurrentGameTime > *(f32 *)((char *)e + 0x14)) {
                f32 m[12], w[3], q[3];
                *(u8 *)((char *)e + 4) = 1;
                m[0]=f31; m[1]=f30; m[2]=f30; m[3]=f30; m[4]=f31; m[5]=f30; m[6]=f30; m[7]=f30; m[8]=f31; m[9]=f30; m[10]=f30; m[11]=f30;
                m[9]=*(f32 *)((char *)e + 8); m[10]=*(f32 *)((char *)e + 0xC); m[11]=*(f32 *)((char *)e + 0x10);
                q[0]=f30; q[1]=f30; q[2]=f30; w[0]=f30; w[1]=f30; w[2]=f30;
                { void **vp = *(void ***)((char *)e + 0); void *vt = *vp; ((SetXf80150BDC)*(void **)((char *)vt + 0x28))(vp, m, w, q); }
            }
        }
    }

    f29 = sOneScale; f30 = lbl_80561648; f31 = lbl_805616E8;
    {
        s32 r22, r29;
        for (r22 = 0, r29 = 0; r22 < *(s32 *)(b + 0x3BC); r22++, r29 += 4) {
            void *e = *(void **)(*(char **)(b + 0x3B8) + r29);
            if (*(u8 *)((char *)e + 4) != 0) {
                f32 m[12], w[3], q[3];
                m[0]=f29; m[1]=f30; m[2]=f30; m[3]=f30; m[4]=f29; m[5]=f30; m[6]=f30; m[7]=f30; m[8]=f29; m[9]=f30; m[10]=f30; m[11]=f30;
                m[9]=*(f32 *)((char *)e + 8); m[10]=*(f32 *)((char *)e + 0xC); m[11]=*(f32 *)((char *)e + 0x10);
                f25 = (f32)fmodThunk(f31 * sCurrentGameTime, lbl_805616F0);
                f26 = (f32)cos(f25); f1 = (f32)sin(f25);
                m[0]=f26; m[1]=f30; m[3]=f30; m[2]=-f1; m[4]=f29; m[5]=f30; m[6]=f1; m[7]=f30; m[8]=f26;
                if (*(u32 *)((char *)getSceneState() + 0x10) & 2) { m[0]=-m[0]; m[1]=-m[1]; m[2]=-m[2]; }
                q[0]=f30; q[1]=f30; q[2]=f30; w[0]=f30; w[1]=f30; w[2]=f30;
                { void **vp = *(void ***)((char *)e + 0); void *vt = *vp; ((SetXf80150BDC)*(void **)((char *)vt + 0x28))(vp, m, w, q); }
            } else if (((GetFn80150BDC)*(void **)((char *)*(void **)((char *)e + 0x18) + 8))(e) != 0 && sCurrentGameTime > *(f32 *)((char *)e + 0x14)) {
                f32 m[12], w[3], q[3];
                *(u8 *)((char *)e + 4) = 1;
                m[0]=f29; m[1]=f30; m[2]=f30; m[3]=f30; m[4]=f29; m[5]=f30; m[6]=f30; m[7]=f30; m[8]=f29; m[9]=f30; m[10]=f30; m[11]=f30;
                m[9]=*(f32 *)((char *)e + 8); m[10]=*(f32 *)((char *)e + 0xC); m[11]=*(f32 *)((char *)e + 0x10);
                q[0]=f30; q[1]=f30; q[2]=f30; w[0]=f30; w[1]=f30; w[2]=f30;
                { void **vp = *(void ***)((char *)e + 0); void *vt = *vp; ((SetXf80150BDC)*(void **)((char *)vt + 0x28))(vp, m, w, q); }
            }
        }
    }

    f1 = *(f32 *)(b + 0x10);
    if (f1 > lbl_80561648 && sCurrentGameTime > f1) {
        *(u8 *)(b + 0x8E4) = 1;
        *(f32 *)(b + 0x10) = lbl_805616B8;
        *(f32 *)(b + 0x8D4) = *(f32 *)(b + 0x8DC) - lbl_805616F8;
    }
    if (played == 0) {
        void *p = *(void **)(b + 0x8E8);
        *(u8 *)(b + 0x8E4) = 0;
        if (p != 0) { *(s8 *)((char *)p + 0x4A) = 1; *(s8 *)((char *)p + 0x4C) = 0; }
    }
    if (*(u8 *)(b + 0x8E4) != 0) {
        void *p, *r4;
        s32 done;
        f0 = *(f32 *)(b + 0x8D4) + sTimerStep;
        *(f32 *)(b + 0x8D4) = f0;
        done = f0 > *(f32 *)(b + 0x8DC);
        if (done) {
            p = *(void **)(b + 0x8E8);
            if (p != 0) { *(s8 *)((char *)p + 0x4A) = 1; *(s8 *)((char *)p + 0x4C) = 0; }
            r4 = *(void **)(b + 0x8EC);
            if (r4 != 0 && *(u8 *)(b + 0x8F0) == 0) {
                *(s8 *)((char *)r4 + 0x49) = 1; *(s8 *)((char *)r4 + 0x4B) = 0; *(s8 *)((char *)r4 + 0x4A) = 0;
                *(u8 *)(b + 0x8F0) = 1;
            }
        } else {
            p = *(void **)(b + 0x8E8);
            if (p != 0) {
                s32 near = *(f32 *)(b + 0x8DC) - f0 < *(f32 *)(b + 0x8D8);
                if (near && *(u8 *)((char *)p + 0x19) == 0) {
                    *(s8 *)((char *)p + 0x4A) = 0; *(s8 *)((char *)p + 0x4B) = 1; *(s8 *)((char *)p + 0x49) = 1;
                }
            }
        }
    }
    if (played != 0) {
        f0 = *(f32 *)(b + 0x8DC) - *(f32 *)(b + 0x8D4);
        warnPlayerCannotFinish(lbl_80561648 > f0 ? lbl_80561648 : f0);
    }
}
/* Constant-zero stub: always reports false / no value (likely a registered callback). */
/* Constant-zero stub (li r3,0; blr); no direct C callers, so it is only reachable through a registered callback/table. */ s32 alwaysFalseHook(void) { return 0; }

/* Return a status flag word: 0x5608 when the current race state is active,
   otherwise 0x160B or 0x564B depending on the stored value, with bit 6 masked off. */
/* Race status flag word: 0x5608 while the challenge task is active, otherwise 0x160B for multiple records/players or 0x564B (bit 6 masked off) for one. */ s32 getRaceStatusFlags(void) {
#define raceStateActive isChallengeTaskActive
#define raceStateValue  getRecordPlayerCount
    if (raceStateActive() != 0) {
        return 0x5608;
    }
    return (raceStateValue() > 1 ? 0x160B : 0x564B) & 0xFFFFFFBF;
#undef raceStateActive
#undef raceStateValue
}

#pragma cplusplus on
/* Message 0x3EB handler: indexes the entity pool by the index at msgParam+0x1EC and invokes the v7 callback of the object at record+0x9E4. */ extern "C" void invokeEntityMessageCallback(void *entityPool, void *msgParam, int messageId) {
    struct Obj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
    };
    int index;
    void *obj;
    /* For message 0x3EB only: take the entity index stored at +0x1EC of the message
       parameter, index into the pool of 0xC0-byte records, follow the object pointer
       at +0x9E4, and invoke that object's v7 callback. */
    if (messageId != 0x3EB) return;
    index = *(int *)((char *)msgParam + 0x1EC);
    obj = (char *)entityPool + index * 0xC0;
    obj = (char *)obj + 0x9E4;
    if (obj == 0) return;
    ((Obj *)*(void **)((char *)obj + 0x10))->v7();
}
#pragma cplusplus reset
/* No-op handler in this message-dispatch group (reached through the handler table): does nothing. */
/* Empty no-op callback in the betamasterVTable stub run before isRacerStillRacing; runs only via its pointer-table entry. */ void noopMessageHandlerStub(void) {

}

#pragma cplusplus on
/* Resets a particle/effect entry (indexed by the manager's current index): halves its
 * speed, re-queues all active items in the owner's list to the tail, advances its phase,
 * calls the object's reset method, decrements its life count, and zeroes its position. */
extern "C" void resetParticleEntry(s32 arg0, void *arg1) {
    class VNode {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
    };
    struct Holder { u8 *p; } ownerHolder;
    u8 *particle;
    u8 **owner = &ownerHolder.p;
    u8 *node;
    u8 *nextNode;
    u8 *linkNode;
    u8 *resetObj;
    f32 halfSpeed;
    f32 zeroDelta;
    f32 zero;
    s32 zeroInt;
    s32 lifeCount;
    s32 remainingLife;
    particle = (u8 *)(arg0 + *(s32 *)((u8 *)arg1 + 0x1EC) * 0xC0 + 0x9E4);
    if (particle != 0) {
        zeroDelta = lbl_80561648;
        zeroInt = 0;
        halfSpeed = lbl_8056163C;
        *(volatile f32 *)(particle + 0x3C) = zeroDelta;
        *(f32 *)(particle + 0x1C) = halfSpeed * *(f32 *)(particle + 0x1C);
        *(s32 *)(particle + 0xA4) = zeroInt;
        *owner = *(u8 **)(particle + 8);
        node = *(u8 **)(*owner + 0x124C);
        nextNode = node != 0 ? *(u8 **)(node + 0x11C) : 0;
        while (node != 0) {
            if (*(u8 *)(node + 4) != 0) {
                linkNode = *(u8 **)(node + 0x120);
                if (linkNode != 0)
                    *(u8 **)(linkNode + 0x11C) = *(u8 **)(node + 0x11C);
                else
                    *(u8 **)(*owner + 0x124C) = *(u8 **)(node + 0x11C);
                linkNode = *(u8 **)(node + 0x11C);
                if (linkNode != 0)
                    *(u8 **)(linkNode + 0x120) = *(u8 **)(node + 0x120);
                else
                    *(u8 **)(*owner + 0x1250) = *(u8 **)(node + 0x120);
                *(u8 **)(node + 0x120) = 0;
                *(u8 **)(node + 0x11C) = 0;
                *(u8 **)(node + 0x120) = *(u8 **)(*owner + 0x1248);
                linkNode = *(u8 **)(*owner + 0x1248);
                if (linkNode != 0)
                    *(u8 **)(linkNode + 0x11C) = node;
                *(u8 **)(*owner + 0x1248) = node;
                if (*(u8 **)(*owner + 0x1244) == 0)
                    *(u8 **)(*owner + 0x1244) = node;
            }
            node = nextNode;
            nextNode = node != 0 ? *(u8 **)(node + 0x11C) : 0;
        }
        *(f32 *)(particle + 0x14) += zeroDelta;
        resetObj = *(u8 **)(particle + 0x10);
        ((VNode *)resetObj)->m2();
        if (*(s32 *)(particle + 0x34) > 1)
            *(f32 *)(particle + 0x40) = lbl_80561688;
        lifeCount = *(s32 *)(particle + 0x34) - 1;
        remainingLife = lifeCount > 1 ? lifeCount : 1;
        *(s32 *)(particle + 0x34) = remainingLife;
        zero = lbl_80561648;
        *(f32 *)(particle + 0x50) = zero;
        *(f32 *)(particle + 0x4C) = zero;
        *(f32 *)(particle + 0x48) = zero;
        *(f32 *)(particle + 0x44) = zero;
    }
}
#pragma cplusplus off
extern f32 PSVECMag(void *);
#pragma cplusplus on
extern "C" void resolveCollisionResponse(void *ctx, void *bodyA, void *bodyB, void *unused, void *contactVec) {
    /* Resolves a collision between two objects: computes the contact magnitude
       and, when both are the same type, orders the two response callbacks by
       object priority, then dispatches each through its handler table. */
    f32 contactMag = PSVECMag(contactVec);
    s32 respondA = 1;
    s32 respondB = 1;
    if (*(s32 *)((u8 *)bodyA + 0x1F0) == 0x50 && *(s32 *)((u8 *)bodyB + 0x1F0) == 0x50) {
        f32 priorityB = *(f32 *)((u8 *)bodyB + 0x25D4);
        f32 priorityA = *(f32 *)((u8 *)bodyA + 0x25D4);
        respondA = priorityA > priorityB;
        respondB = !respondA;
    }
    if (respondA) {
        s32 handlerBase = (s32)ctx;
        handlerBase += *(s32 *)((u8 *)bodyA + 0x1EC) * 0xC0;
        void *handlerSlot = (void *)(handlerBase + 0x9E4);
        if (handlerSlot) ((Dummy_8015180C *)*(void **)((u8 *)handlerSlot + 0x10))->call(*(s32 *)((u8 *)bodyB + 0x1EC), contactMag);
    }
    if (respondB) {
        s32 handlerBase = (s32)ctx;
        handlerBase += *(s32 *)((u8 *)bodyB + 0x1EC) * 0xC0;
        void *handlerSlot = (void *)(handlerBase + 0x9E4);
        if (handlerSlot) ((Dummy_8015180C *)*(void **)((u8 *)handlerSlot + 0x10))->call(*(s32 *)((u8 *)bodyA + 0x1EC), contactMag);
    }
}
#pragma cplusplus off

/* No-op callback in the collision/clear handler group (reached through the handler table): does nothing. */
/* No-op callback in the collision/clear handler group (reached through the handler table): does nothing. */ void noopCollisionClearHandler(void) {

}

/* Clears the indexed sub-object (at owner + index*0xC0 + 0x9E4) via advanceBetaraceOwner, and if the owner has the per-index flag table enabled at +0x8F4 clears that entry's byte (owner + index*0x1C + 0x8F8). The index is read from arg1 + 0x1EC. */
/* Advance the indexed betarace sub-owner (owner + index*0xC0 + 0x9E4, index read from racer + 0x1EC) and clear that slot's flag byte (owner + index*0x1C + 0x8F8) when the owner's flag table at +0x8F4 is enabled. */ void advanceBetaraceSlot(void *owner, void *racer) {
    u32 index = *(u32*)((u8*)racer + 0x1EC);
    u32 base = (u32)owner + index * 0xC0;
    u32 address = base + 0x9E4;
    volatile u32 *indexField = (volatile u32*)((u8*)racer + 0x1EC);
    u32 clearIndex;
    if (address != 0) {
        advanceBetaraceOwner((void*)address);
    }
    clearIndex = *indexField;
    if (*(u8*)((u8*)owner + 0x8F4) != 0) {
        *(u8*)((u8*)owner + clearIndex * 0x1C + 0x8F8) = 0;
    }
}

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Betamaster's confirm (0x58) action handler: while the master is active (virtual slot 0x68), each racer's result state (+0x454, 0x240-byte slots) is forced to 4 (finished) when that player's config flag (entry +0xA84) is set or more than one racer races; otherwise a slot still in state 2 gets its pending byte (+0x460) raised. */
extern "C" s32 handleBetamasterConfirmAction(void *master, s32 unused, s32 action) {
    class Betamaster {
    public:
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
        virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
        virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
        virtual s32 active();
    };
    register s32 racerCount;
    register u8 *slotIter;
    register s32 slotIndex;

    if (action == 0x58 && ((Betamaster *)master)->active() != 0) {
        racerCount = GetRacerCount();
        slotIter = (u8 *)master;
        for (slotIndex = 0; slotIndex < racerCount; slotIndex++) {
            if (*((u8 *)master + getPlayerConfigLong(slotIndex) * 0xC0 + 0xA84) != 0 || racerCount > 1) {
                *(s32 *)(slotIter + 0x454) = 4;
            } else if (*(s32 *)(slotIter + 0x454) == 2) {
                *(slotIter + 0x460) = 1;
            }
            slotIter += 0x240;
        }
    }
    return 0;
}

#pragma cplusplus off
/* Draw a vertical beam through every active puddle item on the actor's item list (offsets 0x220/0x224); the beam colour comes from puddleBeamColor. */ void drawPuddleBeams(register void *actor) {
    extern s32 getCurrentPlayerIndex(void);
    extern s32 GetPlayerCarIndex(s32);
    extern void drawSolidBeam(void *, void *, s32, f32);
    extern s32 puddleBeamColor;
    struct Vec3 {
        f32 x, y, z;
    };
    struct Item {
        struct Vec3 pos;
        f32 width;
        u8 active;
    };
    s32 index = GetPlayerCarIndex(getCurrentPlayerIndex());
    s32 *stateEntry = (s32 *)(index * 0xC0 + (s32)actor + 0x9E4);
    s32 color;
    s32 i;
    s32 animateColors;
    if (stateEntry != 0) {
        if (stateEntry[1] == 0) {
            animateColors = 0;
        } else if (stateEntry[1] == 1) {
            animateColors = 1;
        } else {
            animateColors = *(f32 *)(stateEntry + 7) == 1.0f;
        }
    }
    color = puddleBeamColor;
    for (i = 0; i < *(s32 *)((u8 *)actor + 0x224); i++) {
        struct Item *item = (*(struct Item ***)((u8 *)actor + 0x220))[i];
        if (item->active != 0) {
            struct Vec3 to;
            struct Vec3 from;
            from = item->pos;
            to = item->pos;
            from.y -= 0.75f;
            to.y += 0.75f;
            drawSolidBeam(&from, &to, color, item->width);
        }
    }
}

#pragma cplusplus off
#pragma pop
extern s32 isNearlyZero(f32); /* true when a float is effectively zero */
extern void getOneSecondSineBlend(void); /* frame-driven sine oscillation, period 0x40 (result in f1) */
extern void drawHiScoreTargetEntry(void *, s32); /* draw one hi-score target entry's visual in the given packed colour */
extern s32 fn_801537CC(s32, s32, f32); /* blend two packed RGBA colors by factor t */
extern void *getEntryColorRecord(void *); /* address an entry's 0x14-byte colour record */
extern void noopLightUpdateHook(void);
extern void drawFadingRecordEntries(void);
extern s32 getCurrentPlayerIndex(void);
#pragma push
#pragma use_lmw_stmw off
extern f32 getFrameSineWave(s32);
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Walk the manager's entry list and, for each eligible entry, overwrite its packed
 * appearance value with a blend of two stored colours driven by a frame-counter
 * oscillation. Eligibility comes from the per-slot state record (mode at +4, float at
 * +0x1C) plus the entry's own zero/enable flags. */
extern "C" void updatePlayerLightColors(void *managerArg) {
 struct ManagerVTable {
     virtual void slot0();
     virtual void slot1();
     virtual void slot2();
     virtual void slot3();
     virtual void slot4();
     virtual void slot5();
     virtual s32 isSlotActive(s32);  /* virtual index 6: vtable offset 0x20 */
 };
 /* Animate the manager's light entries for the current player's slot: when the
    player's 0xC0-byte state entry (manager + carIndex*0xC0 + 0x9E4) allows it
    (mode word at +4: 0 = never, 1 = always, otherwise the float at +0x1C must
    be within float-epsilon of 1.0), each entry whose blend float (+0x34) is
    still near zero and whose enable byte (+0xCC) is set gets its light colour
    replaced by a blend of the entry's two stored colour records (getEntryColorRecord),
    driven by the shared frame-counter sine oscillation of period 0x40
    (getOneSecondSineBlend) and applied through drawHiScoreTargetEntry. */
 void *manager = managerArg;
 s32 stateEntry;
 s32 animateColors;
 register void *entry;
 void *colorRecordB;
 void *colorRecordA;
 s32 entryOffset;
 s32 carIndex;
 s32 entryIndex;
 f32 blend;

 getCurrentPlayerIndex();  /* leaves CurrentPlayerIndex in r3 for GetPlayerCarIndex */
 carIndex = ((s32 (*)(void))GetPlayerCarIndex)();
 if (((struct ManagerVTable *)manager)->isSlotActive(carIndex) == 0) goto done;
 stateEntry = (s32)manager + carIndex * 0xC0 + 0x9E4;
 if (!stateEntry) goto done;
 if (*(s32 *)(stateEntry + 4) == 0) {
     animateColors = 0;
 } else if (*(s32 *)(stateEntry + 4) == 1) {
     animateColors = 1;
 } else {
     animateColors = (f32)__fabs((f64)(*(f32 *)(stateEntry + 0x1C) - sOneScale)) <= s_floatEpsilon[0];
 }
 entryIndex = 0;
 entryOffset = 0;
 while (entryIndex < *(s32 *)((s32)manager + 0x18)) {
     entry = *(void **)(*(s32 *)((s32)manager + 0x14) + entryOffset);
     blend = *(f32 *)((u8 *)entry + 0x34);
     if (isNearlyZero(blend) != 0 && animateColors != 0 && ((u8 *)entry)[0xCC] != 0) {
         blend = ((f32 (*)(void))getOneSecondSineBlend)();
         colorRecordA = getEntryColorRecord(entry);
         colorRecordB = getEntryColorRecord(entry);
         drawHiScoreTargetEntry(entry, fn_801537CC(*(s32 *)((char *)colorRecordB + 4), *(s32 *)colorRecordA, blend));
     }
     entryOffset += 4;
     entryIndex += 1;
 }
done:
 noopLightUpdateHook();
 drawFadingRecordEntries();
}

#pragma cplusplus off
extern f32 *setLightAttenuation(void *, f32, f32, f32);
extern s32 setDrawListColor(s32);
extern s32 setLightAmbientColor(s32);
extern void orientTargetModelInstances(void *, f32 *);
extern void drawTargetModelInstances(void *, s32, s32);
extern double cos(double);
extern double sin(double);
extern s32 sTargetSpinModel;
extern f32 sOnePointTwoFive;
extern f32 sTwoPi;
extern void noopGXLightInit(s32 *);
/** Draws one hi-score target entry's visual. The entry's first three floats are its
 * position; the mode word at +0x38 selects the style. Mode 3 orients the shared target
 * model instances with the entry's +0xB8 matrix (orientTargetModelInstances) after setting
 * light attenuation at the position. Mode 4 draws the shared spinning model (sTargetSpinModel)
 * at the position raised by 1.25, spinning about Y once every two game seconds, with
 * the entry colour as draw-list colour and ambient light off. Any other mode draws
 * untextured target model instances at the position. Called from updatePlayerLightColors
 * with the entry's animated colour blend. */
void drawHiScoreTargetEntry(void *entry, s32 color) {
    typedef struct { f32 x, y, z; } Vec3_local;
    struct { s32 pad; f32 m[12]; } spinMatrix;
    Vec3_local scratchPos;
    Vec3_local pos;
    Vec3_local lightPos;
    Vec3_local instancePos;
    s32 lightSlot;
    void *entryBytes = entry;
    s32 mode = *(s32 *)((u8 *)entryBytes + 0x38);
    if (mode == 3) {
        lightSlot = color;
        noopGXLightInit(&lightSlot);
        orientTargetModelInstances(setLightAttenuation(&lightPos,
            *(f32 *)entryBytes, *(f32 *)((u8 *)entryBytes + 4), *(f32 *)((u8 *)entryBytes + 8)),
            *(f32 **)((u8 *)entryBytes + 0xB8));
        return;
    }
    if (mode == 4) {
        s32 savedState, savedContext;
        f32 raisedY, angle, rotation, cosine, sine;
        f32 *matrix;
        savedContext = setDrawListColor(color);
        savedState = setLightAmbientColor(0);
        scratchPos.z = *(f32 *)((u8 *)entryBytes + 8);
        raisedY = sOnePointTwoFive + *(f32 *)((u8 *)entryBytes + 4);
        scratchPos.x = *(f32 *)entryBytes;
        scratchPos.y = raisedY;
        pos.x = scratchPos.x;
        pos.y = scratchPos.y;
        pos.z = scratchPos.z;
        angle = (f32)fmodThunk(sHalf * getGameTimeSeconds(), sOneDouble);
        rotation = sTwoPi * angle;
        matrix = spinMatrix.m;
        matrix[9] = pos.x;
        matrix[10] = pos.y;
        matrix[11] = pos.z;
        cosine = (f32)cos(rotation);
        sine = (f32)sin(rotation);
        matrix[0] = cosine;
        matrix[1] = sZero;
        matrix[2] = -sine;
        matrix[3] = sZero;
        matrix[4] = sOneScale;
        matrix[5] = sZero;
        matrix[6] = sine;
        matrix[7] = sZero;
        matrix[8] = cosine;
        MRModel_SetInstanceTransform(sTargetSpinModel, matrix);
        setLightAmbientColor(savedState);
        setDrawListColor(savedContext);
        return;
    }
    {
        s32 savedState, savedContext;
        savedContext = setDrawListColor(color);
        savedState = setLightAmbientColor(0);
        drawTargetModelInstances(setLightAttenuation(&instancePos, *(f32 *)entryBytes,
            sOnePointTwoFive + *(f32 *)((u8 *)entryBytes + 4), *(f32 *)((u8 *)entryBytes + 8)), 0, 0);
        setLightAmbientColor(savedState);
        setDrawListColor(savedContext);
    }
}
#pragma cplusplus reset
extern double cos(double), sin(double), fmodThunk(double,double);
extern f32 dotProduct3(f32,f32,f32,f32,f32,f32);
extern s32 KERNEL_GetTimeMs(void);
extern void MRModel_SetInstanceTransform(s32,f32*), MRModel_SubmitInstanceWithTexture(s32,f32*,s32);
extern s32 targetModelTexture, targetModelHandle;
extern f32 sTwoPi,lbl_8056163C,sOneScale,lbl_805616FC,lbl_80561700;
extern f64 sOneDouble,lbl_80561708;
#pragma push
#pragma dont_inline off
/* Draw several textured instances of the target model at a position, each layer with its own spin angle and a progressively smaller uniform scale. */
void drawTargetModelInstances(void *positionPtr, s32 useTexture, s32 useRealtimeClock) {
    f32 scale[9];
    f32 a[12];
    f32 b[12];
    f32 rotation[9];
    f32 position[3];
    f32 p0, p1, p2;
    f32 *altMatrix;
    s32 *handlePtr;
    f32 time;
    f32 angleFast;
    f32 angleSlow;
    register f32 scaleSize;
    f32 c, s;

    p2 = ((f32 *)positionPtr)[2];
    p1 = ((f32 *)positionPtr)[1];
    p0 = ((f32 *)positionPtr)[0];
    position[1] = p1;
    position[0] = p0;
    position[2] = p2;

    if (useRealtimeClock != 0) {
        time = lbl_80561700 * (f32)KERNEL_GetTimeMs();
    } else {
        time = getGameTimeSeconds();
    }

    angleFast = sTwoPi * (f32)fmodThunk(lbl_80561688 * time, sOneDouble);
    angleSlow = sTwoPi * (f32)fmodThunk(lbl_8056163C * time, sOneDouble);
    scaleSize = lbl_805616FC;

    handlePtr = &targetModelHandle;

    scale[0] = scaleSize;
    scale[1] = lbl_80561648;
    scale[2] = lbl_80561648;
    scale[3] = lbl_80561648;
    scale[4] = scaleSize;
    scale[5] = lbl_80561648;
    scale[6] = lbl_80561648;
    scale[7] = lbl_80561648;
    scale[8] = scaleSize;

    a[9] = position[0];
    a[10] = position[1];
    a[11] = position[2];
    b[9] = position[0];
    b[10] = position[1];
    b[11] = position[2];

    c = (f32)cos(angleFast);
    s = (f32)sin(angleFast);

    altMatrix = b;

    a[0] = c;
    a[1] = lbl_80561648;
    a[3] = lbl_80561648;
    a[2] = -s;
    a[4] = sOneScale;
    a[5] = lbl_80561648;
    a[6] = s;
    a[7] = lbl_80561648;
    a[8] = c;

    c = (f32)cos(angleSlow);
    s = (f32)sin(angleSlow);

    b[0] = c;
    b[1] = lbl_80561648;
    b[3] = lbl_80561648;
    b[2] = -s;
    b[4] = sOneScale;
    b[5] = lbl_80561648;
    b[6] = s;
    b[7] = lbl_80561648;
    b[8] = c;

    if (useTexture != 0) {
        MRModel_SubmitInstanceWithTexture(*handlePtr, altMatrix, targetModelTexture);
    } else {
        MRModel_SetInstanceTransform(*(s32 *)handlePtr, altMatrix);
    }

    {
        const f32 *scaleMatrix = scale;
        f32 *matrix = a;
        MatrixMul80151E60(matrix, scaleMatrix, matrix);
    }

    if (useTexture != 0) {
        MRModel_SubmitInstanceWithTexture(*(s32 *)handlePtr, a, targetModelTexture);
    } else {
        MRModel_SetInstanceTransform(*(s32 *)handlePtr, a);
    }

    c = (f32)cos(angleFast);
    s = (f32)sin(angleFast);

    a[0] = sOneScale;
    a[1] = lbl_80561648;
    a[2] = lbl_80561648;
    a[3] = lbl_80561648;
    a[4] = c;
    a[5] = s;
    a[6] = lbl_80561648;
    a[7] = -s;
    a[8] = c;

    altMatrix = b;
    c = (f32)cos(angleSlow);
    s = (f32)sin(angleSlow);

    scaleSize *= lbl_805616FC;

    altMatrix[0] = sOneScale;
    altMatrix[1] = lbl_80561648;
    altMatrix[2] = lbl_80561648;
    altMatrix[3] = lbl_80561648;
    altMatrix[4] = c;
    altMatrix[5] = s;
    altMatrix[6] = lbl_80561648;
    altMatrix[7] = -s;
    altMatrix[8] = c;

    scale[0] = scaleSize;
    scale[1] = lbl_80561648;
    scale[2] = lbl_80561648;
    scale[3] = lbl_80561648;
    scale[4] = scaleSize;
    scale[5] = lbl_80561648;
    scale[6] = lbl_80561648;
    scale[7] = lbl_80561648;
    scale[8] = scaleSize;

    {
        const f32 *scaleMatrix = scale;
        f32 *matrix = altMatrix;
        MatrixMul80151E60(matrix, scaleMatrix, matrix);
    }

    scaleSize *= lbl_805616FC;

    scale[1] = lbl_80561648;
    scale[0] = scaleSize;
    scale[2] = lbl_80561648;
    scale[3] = lbl_80561648;
    scale[4] = scaleSize;
    scale[5] = lbl_80561648;
    scale[6] = lbl_80561648;
    scale[7] = lbl_80561648;
    scale[8] = scaleSize;

    {
        const f32 *scaleMatrix = scale;
        f32 *matrix = a;
        MatrixMul80151E60(matrix, scaleMatrix, matrix);
    }

    if (useTexture != 0) {
        MRModel_SubmitInstanceWithTexture(*(s32 *)handlePtr, b, targetModelTexture);
    } else {
        MRModel_SetInstanceTransform(*(s32 *)handlePtr, b);
    }

    if (useTexture != 0) {
        MRModel_SubmitInstanceWithTexture(*(s32 *)handlePtr, a, targetModelTexture);
    } else {
        MRModel_SetInstanceTransform(*(s32 *)handlePtr, a);
    }

    altMatrix = rotation;
    c = (f32)cos(lbl_80561708);
    s = (f32)sin(lbl_80561708);

    altMatrix[0] = c;
    altMatrix[1] = lbl_80561648;
    altMatrix[2] = -s;
    altMatrix[3] = lbl_80561648;
    altMatrix[4] = sOneScale;
    altMatrix[5] = lbl_80561648;
    altMatrix[6] = s;
    altMatrix[7] = lbl_80561648;
    altMatrix[8] = c;

    MatrixMul80151E60(a, altMatrix, a);
    {
        const f32 *rotationMatrix = rotation;
        f32 *matrix = b;
        MatrixMul80151E60(matrix, rotationMatrix, matrix);
    }

    scaleSize *= lbl_805616FC;

    scale[1] = lbl_80561648;
    scale[0] = scaleSize;
    scale[2] = lbl_80561648;
    scale[3] = lbl_80561648;
    scale[4] = scaleSize;
    scale[5] = lbl_80561648;
    scale[6] = lbl_80561648;
    scale[7] = lbl_80561648;
    scale[8] = scaleSize;

    {
        const f32 *scaleMatrix = scale;
        f32 *matrix = b;
        MatrixMul80151E60(matrix, scaleMatrix, matrix);
    }

    scaleSize *= lbl_805616FC;

    scale[1] = lbl_80561648;
    scale[0] = scaleSize;
    scale[2] = lbl_80561648;
    scale[3] = lbl_80561648;
    scale[4] = scaleSize;
    scale[5] = lbl_80561648;
    scale[6] = lbl_80561648;
    scale[7] = lbl_80561648;
    scale[8] = scaleSize;

    {
        const f32 *scaleMatrix = scale;
        f32 *matrix = a;
        MatrixMul80151E60(matrix, scaleMatrix, matrix);
    }

    if (useTexture != 0) {
        MRModel_SubmitInstanceWithTexture(*(s32 *)handlePtr, b, targetModelTexture);
    } else {
        MRModel_SetInstanceTransform(*(s32 *)handlePtr, b);
    }

    if (useTexture != 0) {
        MRModel_SubmitInstanceWithTexture(*(s32 *)handlePtr, a, targetModelTexture);
        return;
    }
    MRModel_SetInstanceTransform(*(s32 *)handlePtr, a);
}
#pragma pop
extern "C" void DrawList_getCurrentMatrix(void);
extern "C" void MRModel_GetBoundingBoxArray(void *, f32 *);
extern "C" void MRModel_SetInstanceTransform(s32, f32 *);
extern "C" void *getSceneState(void);
#pragma cplusplus off
extern s32 lbl_80559ED4, lbl_80559ED8;
extern f32 lbl_8056163C, lbl_80561648, sOneScale, lbl_805616B8;
#pragma push
#pragma inline_depth(8)
#pragma dont_inline off
void orientTargetModelInstances(void *arg0, f32 *arg1) {
    Matrix801533E8 values, mat;
    f32 bounds[6], center[3], out[3];
    u32 w1, w2, w3, w4, w5, w6, w7, w8, w9, w10, w11;
    f32 t8, t9, t10, t17, t16, t15, t14, t13, t12, t11, t7, t6, t5, t4, t3, t2, t1, t0;
    u32 temp;
    DrawList_getCurrentMatrix();
    ((u32 *)values.m)[0] = ((u32 *)arg1)[0];
    temp = ((u32 *)arg1)[1];
    w1 = temp;
    w2 = ((u32 *)arg1)[2];
    w3 = ((u32 *)arg1)[3];
    w8 = ((u32 *)arg1)[8];
    w11 = ((u32 *)arg1)[11];
    w4 = ((u32 *)arg1)[4];
    w5 = ((u32 *)arg1)[5];
    w6 = ((u32 *)arg1)[6];
    w7 = ((u32 *)arg1)[7];
    w9 = ((u32 *)arg1)[9];
    w10 = ((u32 *)arg1)[10];
    ((u32 *)values.m)[1] = w1;
    ((u32 *)values.m)[2] = w2;
    ((u32 *)values.m)[3] = w3;
    ((u32 *)values.m)[4] = w4;
    ((u32 *)values.m)[5] = w5;
    ((u32 *)values.m)[6] = w6;
    ((u32 *)values.m)[7] = w7;
    ((u32 *)values.m)[8] = w8;
    ((u32 *)values.m)[9] = w9;
    ((u32 *)values.m)[10] = w10;
    ((u32 *)values.m)[11] = w11;
    ((f64 *)mat.m)[0] = ((f64 *)values.m)[0];
    ((f64 *)mat.m)[1] = ((f64 *)values.m)[1];
    ((f64 *)mat.m)[2] = ((f64 *)values.m)[2];
    ((f64 *)mat.m)[3] = ((f64 *)values.m)[3];
    ((u32 *)mat.m)[8] = w8;
    *(f64 *)&mat.m[9] = *(f64 *)&values.m[9];
    ((u32 *)mat.m)[11] = w11;
    MRModel_GetBoundingBoxArray((void *)lbl_80559ED8, bounds);
    center[2] = bounds[4] + (bounds[5] - bounds[4]) * lbl_8056163C;
    center[1] = bounds[2] + (bounds[3] - bounds[2]) * lbl_8056163C;
    center[0] = bounds[0] + (bounds[1] - bounds[0]) * lbl_8056163C;
    out[2] = lbl_805616B8 * center[2];
    out[1] = lbl_805616B8 * center[1];
    out[0] = lbl_805616B8 * center[0];
    Transform801533E8(out, out, mat.m);
    mat.m[9] = (mat.m[9] + out[0]) + center[0];
    mat.m[11] = (mat.m[11] + out[2]) + center[2];
    mat.m[10] = ((mat.m[10] + out[1]) + center[1]) + lbl_80561648;
    values.m[10] += lbl_80561648;
    t0 = mat.m[0] * (f32)sOneScale;
    t1 = mat.m[1] * (f32)sOneScale;
    t2 = mat.m[2] * (f32)sOneScale;
    t3 = mat.m[3] * (f32)sOneScale;
    t4 = mat.m[4] * (f32)sOneScale;
    t5 = mat.m[5] * (f32)sOneScale;
    t6 = mat.m[6] * (f32)sOneScale;
    t7 = mat.m[7] * (f32)sOneScale;
    t8 = mat.m[8] * (f32)sOneScale;
    t9 = values.m[0] * (f32)sOneScale;
    t10 = values.m[1] * (f32)sOneScale;
    t11 = values.m[2] * (f32)sOneScale;
    t12 = values.m[3] * (f32)sOneScale;
    t13 = values.m[4] * (f32)sOneScale;
    t14 = values.m[5] * (f32)sOneScale;
    t15 = values.m[6] * (f32)sOneScale;
    t16 = values.m[7] * (f32)sOneScale;
    t17 = values.m[8] * (f32)sOneScale;
    mat.m[0] = t0;
    mat.m[1] = t1;
    mat.m[2] = t2;
    mat.m[3] = t3;
    mat.m[4] = t4;
    mat.m[5] = t5;
    mat.m[6] = t6;
    mat.m[7] = t7;
    mat.m[8] = t8;
    values.m[0] = t9;
    values.m[1] = t10;
    values.m[2] = t11;
    values.m[3] = t12;
    values.m[4] = t13;
    values.m[5] = t14;
    values.m[6] = t15;
    values.m[7] = t16;
    values.m[8] = t17;
    if ((*(u32 *)((u8 *)getSceneState() + 0x10) & 2) != 0) {
        values.m[0] = -values.m[0]; values.m[1] = -values.m[1]; values.m[2] = -values.m[2];
        mat.m[0] = -mat.m[0]; mat.m[1] = -mat.m[1]; mat.m[2] = -mat.m[2];
    }
    MRModel_SetInstanceTransform(lbl_80559ED8, mat.m);
    MRModel_SetInstanceTransform(lbl_80559ED4, values.m);
}

#pragma pop
/* Initialises a GX light struct built on the caller's stack.  This build links an
 * empty routine: the light index the caller stores at offset 0 is never used, so
 * the light's remaining fields are taken straight from the caller's scratch buffer. */
/* Empty stub for the stack GX light-struct init before GXInitLightAttnA; does nothing in this build. */ void noopGXLightInit(s32 *lightStruct) {

}

#pragma scheduling on
s32 fn_801537CC(s32 arg0, s32 arg1, f32 t)
{
  u8 *a = (u8 *) (&arg0);
  u8 *b = (u8 *) (&arg1);
  f32 a0;
  f32 a1;
  f32 a2;
  f32 a3;
  f32 b0;
  f32 b1;
  f32 b2;
  f32 b3;
  f32 delta0;
  f32 delta1;
  f32 delta2;
  f32 delta3;
  u8 out[4];
  b0 = (f32) b[0];
  a0 = (f32) a[0];
  b1 = (f32) b[1];
  a1 = (f32) a[1];
  b2 = (f32) b[2];
  a2 = (f32) a[2];
  a3 = (f32) a[3];
  delta0 = b0 - a0;
  ;
  delta2 = b2 - a2;
  delta3 = ((f32) b[3]) - a3;
  out[0] = (u8) ((s32) (a0 + (t * delta0)));
  out[1] = (u8) ((s32) (a1 + (t * (b1 - a1))));
  out[2] = (u8) ((s32) (a2 + (t * delta2)));
  out[3] = (u8) ((s32) (a3 + (t * delta3)));
  return *((s32 *) out);
}
/* Address the 0x14-byte colour record at index (sum of the fields at +0x38 and +0x14) in the record array at entry+0x3C. */ void *getEntryColorRecord(void *entry) {
    s32 index = *(s32 *)((u8 *)entry + 0x38) + *(s32 *)((u8 *)entry + 0x14);
    /* Address the 0x14-byte record at index (sum of the two fields at +0x38 and +0x14) in the table at entry+0x3C. */
    return (void *)((u8 *)entry + (index * 0x14) + 0x3C);
}

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
/* Betamaster virtual: notify via vtable slot 0x88 when the +0x9E0 flag is set, else prepare the racer-count-selected race layout and draw the player's race entry at +0x9E4. */ extern "C" void drawPlayerRaceEntry(void *owner, long playerIndex) {
    struct FlagOwner {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void onFlagSet();
    };
    struct Manager {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void prepare();
    };
    extern long GetRacerCount(void);
    extern long GetPlayerCarIndex(long);
    extern long fn_8014AFD4(void *, void *, long);
    extern long updateAwardEntryDisplay(long);
    void *layout;
    long carBase;
    long entry;
    unsigned char flag;
    /* If owner's flag at +0x9E0 is set, notify it (vtable slot 0x88) and stop;
       otherwise pick one of the two shared managers by game mode, call its
       prepare() hook, then draw the player's 0xC0-byte entry at +0x9E4 via
       fn_8014AFD4 and run a updateAwardEntryDisplay UI action. */
    flag = *(unsigned char *)((char *)owner + 0x9E0);
    if (flag != 0) {
        ((FlagOwner *)owner)->onFlagSet();
        return;
    }
    if (GetRacerCount() == 2)
        layout = (void *)*(volatile long *)&raceLayout2P;
    else
        layout = (void *)*(volatile long *)&raceLayout1P;
    ((Manager *)layout)->prepare();
    carBase = (long)owner + GetPlayerCarIndex(playerIndex) * 0xC0;
    entry = carBase + 0x9E4;
    if (entry != 0) {
        if (GetRacerCount() == 2)
            layout = (void *)*(volatile long *)&raceLayout2P;
        else
            layout = (void *)*(volatile long *)&raceLayout1P;
        fn_8014AFD4((void *)entry, layout, playerIndex);
        updateAwardEntryDisplay(0);
    }
}
#pragma cplusplus reset
#pragma pop
/* Draw the player's score entry at owner + carIndex*0xC0 + 0x9E4 through the racer-count-selected layout manager, if present. */ void drawPlayerScoreEntry(s32 owner, s32 playerIndex) {
    /* Locate the player's 0xC0-byte entry at owner+0x9E4 (indexed by the player's
       car-manager index); if present, pick one of two shared managers by game mode
       and draw the entry via fn_8014CA48. */
    s32 base = owner + GetPlayerCarIndex(playerIndex) * 0xC0;
    s32 entry = base + 0x9E4;
    s32 manager;
    if (entry != 0) {
        if (GetRacerCount() == 2) manager = *(volatile long *)&raceLayout2P;
        else manager = *(volatile long *)&raceLayout1P;
        fn_8014CA48(entry, manager, playerIndex);
    }
}

extern s32 getRecordPlayerCount(void);
extern s32 GetRacerCount(void);
extern s32 getPlayerConfigLong(s32);
extern s32 GetPlayerCarIndex(s32);
extern s32 fn_8014CA48(s32,s32,s32);
extern s32 fn_8014AFD4(void *, void *, s32);
extern s32 updateAwardEntryDisplay(s32);
extern s32 raceLayout1P;
extern s32 raceLayout2P;
/* Constant predicate (returns 0 / false); likely a virtual getter reached through a dispatch table. */
/* Virtual predicate stub that always returns 0 (false), like its vtable neighbor areAllPlayersReady. */ s32 alwaysFalseStub(void) { return 0; }

/* Virtual "all players ready" predicate on the race manager: returns 1 when,
   for every racer i, either the per-player flag at
   base + getPlayerConfigLong(i)*0xC0 + 0xA84 is set or the per-slot state at
   base + i*0x240 + 0x454 is 2.  No direct callers; reached through a vtable. */
s32 areAllPlayersReady(void *base) {
    s32 i;

    getRecordPlayerCount();
    for (i = 0; i < GetRacerCount(); i++) {
        if (*(u8 *)((u8 *)base + getPlayerConfigLong(i) * 0xC0 + 0xA84) == 0 &&
            *(s32 *)((u8 *)base + i * 0x240 + 0x454) != 2) {
            return 0;
        }
    }
    return 1;
}

/* Constant-true predicate of the race-manager vtable stubs (next to
 * areAllPlayersReady); no code calls it by name, so it only runs through a
 * dispatch table. */
u32 alwaysTrueRaceQuery(void) { return 1; }

#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma dont_inline on
/* Update the race-ending HUD overlays for one player slot: show the "out of time" overlay or apply the active racer's HUD parameters, and when results are showing, display the win/lose ranking banner and the continue prompt. Returns 1 if any player slot's state (+0x454) is not 4 (finished). */ extern "C" s32 updateRaceResultOverlays(void *arg0, s32 arg1) {
    /* Update per-slot UI/state for arg1 based on active flags, optionally trigger setup on
     * a virtual condition, and return 1 if any player slot state (+0x454) is not 4. */
    struct Dummy {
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
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void v21();
        virtual void v22();
        virtual void v23();
        virtual s32 method();
    };
    extern void showContinueMenu(void);
    u8 *base = (u8 *)arg0;
    Dummy *obj = (Dummy *)arg0;
    s32 count = getRecordPlayerCount();
    u8 *entry = base + getPlayerConfigLong(arg1) * 0xC0;
    u8 *target = entry + 0x9E4;
    if (entry[0xA84] == 0) {
        u8 *entry2 = base + GetPlayerCarIndex(arg1) * 0xC0;
        u8 *target2 = entry2 + 0x9E4;
        if (target2 != 0 && arg1 >= 0 && (u32)arg1 < 2U) {
            applyRaceResultSlotEffect(target2, base + arg1 * 0x240 + 0x454);
        }
    } else {
        maybeHideOutOfTimeOverlay(target);
    }
    if (obj->method() != 0 && count > 1) {
        s32 scanCount = *(s32 *)(base + 0xFE4);
        u8 *cursor = base + 0x9E4;
        s32 found = 0;
        s32 i;
        for (i = 0; i < scanCount; i++) {
            if (cursor[0xA0] == 0) found = 1;
            cursor += 0xC0;
        }
        if (found != 0) fn_8014D840(target, (void *)lbl_8055E248);
    }
    if (obj->method() != 0 && arg1 == 0) showContinueMenu();
    s32 i;
    s32 result;
    for (i = 0; i < count; i++) {
        if (*(s32 *)(base + 0x454) != 4) {
            result = 0;
            goto finish;
        }
        base += 0x240;
    }
    result = 1;
finish:
    return !result;
}
#pragma dont_inline reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw off
/* If multiple entries exist, OR a vtable query over all and dispatch an action when any is set. */
extern "C" void updateRaceEntryIfRaceActive(void *self, s32 id) {
    /* When more than one racer is present and any of them is still racing
     * (isRacerStillRacing, the vtable slot 0x20 query), update the player's
     * 0xC0-byte race entry at +0x9E4 via fn_8014D918. */
    struct BetaMasterVTable {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual s32 isRacerStillRacing(s32);
    };
    BetaMasterVTable *obj = (BetaMasterVTable *)self;
    s32 racerCount = GetRacerCount();
    if (racerCount > 1) {
        s32 anyActive = 0;
        s32 i;
        for (i = 0; i < racerCount; i++) {
            anyActive = (anyActive | obj->isRacerStillRacing(GetPlayerCarIndex(i))) != 0;
        }
        if (anyActive != 0) {
            fn_8014D918((char *)self + getPlayerConfigLong(id) * 0xC0 + 0x9E4, lbl_8055E240, id);
        }
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

/* Constant-true predicate stub, reached through a dispatch table; returns 1. */ u32 alwaysTrueDispatchStub(void) {
    /* Constant predicate (returns 1 / true); likely a virtual getter reached through a dispatch table. */
    return 1;
}

extern void *getGameStateSub(void);
extern void drawCountdownTimer(void);
extern void notifyScoreOverlayUpdate(s32, s32);
extern s32 getRankStatValue(void);
extern f32 measureStyledTextWidth(void *, void *);
extern void hudPrintFormatted(void *, s32, void *, ...);
extern void interpolateHudEntry(void *, s32, s32, f32);
extern void *findLapBody0Element(s32, f32);
extern s32 findLapNumberElement(s32);
extern void setLapReadout(s32, s32, s32);
extern void writeTextNumber(void *, s32, s32);
extern void *getDifficultySceneType(void);
extern f32 lbl_805616E4, lbl_80561694, lbl_8056168C, lbl_80561710, sOneScale, lbl_80561648, lbl_805616B8, lbl_805616BC, lbl_80561674, lbl_8056163C;
#pragma cplusplus off
extern void hudDrawWidgetPair(s32, void *, void *, s32);
#pragma cplusplus off
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" s32 fn_80153D00(s32 arg0, s32 arg1) {
    struct Dummy { virtual void d0(); virtual s32 method(void *); };
    u8 *strings = hiScoreTargetStrings;
    u8 buf80[0x20];
    u8 buf60[0x20];
    u8 buf40[0x20];
    u8 buf28[0x18];
    u8 buf8[0x20];
    f32 smooth;
    f32 v1;
    f32 x;
    f32 v3;
    f32 v4;
    f32 v5;
    f32 v6;
    f32 v7;
    f32 v9;
    f32 v2;
    f32 clamped;
    f32 u;
    f32 fv;
    f32 maxv;
    f32 diff;
    s32 r28;
    s32 r27;
    void *p = getGameStateSub();
    smooth = lbl_805616E4;
    v1 = smooth - lbl_80561694;
    v2 = v1 - lbl_8056168C;
    v3 = v2 - lbl_80561710;
    v4 = v3 - lbl_80561694;
    v5 = v4 - lbl_8056168C;
    v6 = v5 - lbl_80561710;
    v7 = v6 - lbl_80561694;
    v9 = v7 - lbl_8056168C;
    x = *(f32 *)((u8 *)p + 0x10);
    { s32 obj; if (GetRacerCount() == 2) obj = *(volatile long *)&raceLayout2P; else obj = *(volatile long *)&raceLayout1P; r28 = ((Dummy *)obj)->method(strings + 0xC34); }
    { s32 obj; if (GetRacerCount() == 2) obj = *(volatile long *)&raceLayout2P; else obj = *(volatile long *)&raceLayout1P; r27 = ((Dummy *)obj)->method(strings + 0xC44); }
    if (x < v9) drawCountdownTimer();
    if (isChallengeTaskActive() == 0) {
    if (x < smooth) {
        s32 panel;
        s32 detail;
        clamped = sOneScale;
        u = (x - v1) / (v2 - v1);
        clamped = (clamped < u) ? clamped : u;
        clamped = (clamped > lbl_80561648) ? clamped : lbl_80561648;
        fv = clamped * sOneScale;
        v1 = lbl_80561648 + fv;
        { s32 obj; if (GetRacerCount() == 2) obj = *(volatile long *)&raceLayout2P; else obj = *(volatile long *)&raceLayout1P; panel = ((Dummy *)obj)->method(strings + 0xC54); }
        { s32 obj; if (GetRacerCount() == 2) obj = *(volatile long *)&raceLayout2P; else obj = *(volatile long *)&raceLayout1P; detail = ((Dummy *)obj)->method(strings + 0xC60); }
        notifyScoreOverlayUpdate(GetPlayerCarIndex(arg1), 0);
        if (r28 != 0 && r27 != 0 && panel != 0 && detail != 0) {
            smooth = (v1 < lbl_805616B8) ? lbl_805616B8 : (v1 > sOneScale) ? sOneScale : (v1 > lbl_80561648) ? (v1 * (-2.0f * v1 * v1) + 3.0f * v1 * v1) : (v1 * (-2.0f * v1 * v1) - 3.0f * v1 * v1);
            GetRacerCount();
            hudPrintFormatted((void *)r28, r27, getLocalizedText(strings + 0xC74), smooth);
            formatGroupedInt(buf80, 0x14, getRankStatValue());
            *(s32 *)(buf60 + 0) = *(s32 *)panel;
            { s32 w2; s32 w1; w1 = *(volatile s32 *)(panel + 4); w2 = *(volatile s32 *)(panel + 8); *(s32 *)(buf60 + 4) = w1; *(s32 *)(buf60 + 8) = w2; }
            *(s32 *)(buf60 + 0xC) = *(s32 *)(panel + 0xC);
            *(f32 *)(buf60 + 0x10) = *(f32 *)(panel + 0x10);
            *(s32 *)(buf60 + 0x14) = *(s32 *)(panel + 0x14);
            *(s32 *)(buf60 + 0x18) = *(s32 *)(panel + 0x18);
            *(s32 *)(buf60 + 0x1C) = *(s32 *)(panel + 0x1C);
            GetRacerCount();
            *(f32 *)(buf60 + 4) -= lbl_8056163C * measureStyledTextWidth(buf60, buf80);
            smooth = (v1 < lbl_805616B8) ? lbl_805616B8 : (v1 > sOneScale) ? sOneScale : (v1 > lbl_80561648) ? (v1 * (-2.0f * v1 * v1) + 3.0f * v1 * v1) : (v1 * (-2.0f * v1 * v1) - 3.0f * v1 * v1);
            GetRacerCount();
            hudPrintFormatted(buf60, detail, buf80, smooth);
        }
    }
    if (x < v3) {
        s32 diffType;
        s32 detail;
        s32 v344;
        diffType = (s32)getDifficultySceneType();
        switch (diffType) {
        case 0: diffType = 1; break;
        case 1: diffType = 3; break;
        case 2: diffType = 5; break;
        default: Abend_Log(strings + 0x2F0, diffType); diffType = 1; break;
        }
        { s32 obj; if (GetRacerCount() == 2) obj = *(volatile long *)&raceLayout2P; else obj = *(volatile long *)&raceLayout1P; hudDrawWidgetPair(obj, strings + 0x334, strings + 0x228, diffType); }
        { s32 obj; if (GetRacerCount() == 2) obj = *(volatile long *)&raceLayout2P; else obj = *(volatile long *)&raceLayout1P; hudDrawWidgetPair(obj, strings + 0x350, strings + 0x360, 0); }
        clamped = sOneScale;
        u = (x - v4) / (v5 - v4);
        clamped = (clamped < u) ? clamped : u;
        clamped = (clamped > lbl_80561648) ? clamped : lbl_80561648;
        fv = clamped * sOneScale;
        v1 = lbl_80561648 + fv;
        { s32 obj; if (GetRacerCount() == 2) obj = *(volatile long *)&raceLayout2P; else obj = *(volatile long *)&raceLayout1P; detail = ((Dummy *)obj)->method(strings + 0xC90); }
        { s32 obj; if (GetRacerCount() == 2) obj = *(volatile long *)&raceLayout2P; else obj = *(volatile long *)&raceLayout1P; v344 = ((Dummy *)obj)->method(strings + 0x344); }
        if (r28 != 0 && r27 != 0 && detail != 0 && v344 != 0) {
            diff = *(f32 *)(arg0 + 0x8DC) - *(f32 *)(arg0 + 0x8D4);
            maxv = lbl_80561648;
            maxv = (maxv > diff) ? maxv : diff;
            smooth = (v1 < lbl_805616B8) ? lbl_805616B8 : (v1 > sOneScale) ? sOneScale : (v1 > lbl_80561648) ? (v1 * (-2.0f * v1 * v1) + 3.0f * v1 * v1) : (v1 * (-2.0f * v1 * v1) - 3.0f * v1 * v1);
            interpolateHudEntry(buf40, detail, v344, smooth);
            smooth = (v1 < lbl_805616B8) ? lbl_805616B8 : (v1 > sOneScale) ? sOneScale : (v1 > lbl_80561648) ? (v1 * (-2.0f * v1 * v1) + 3.0f * v1 * v1) : (v1 * (-2.0f * v1 * v1) - 3.0f * v1 * v1);
            GetRacerCount();
            hudPrintFormatted((void *)r28, r27, getLocalizedText(strings + 0xC9C), smooth);
            ((void (*)(void *, f32))appendTimeToTextEntry)(buf40, maxv);
        }
    }
    if (x < v6) {
        s32 panel;
        s32 detail;
        clamped = sOneScale;
        u = (x - v7) / (v9 - v7);
        clamped = (clamped < u) ? clamped : u;
        clamped = (clamped > lbl_80561648) ? clamped : lbl_80561648;
        fv = clamped * sOneScale;
        v1 = lbl_80561648 + fv;
        panel = (s32)findLapBody0Element(arg1, fv);
        detail = findLapNumberElement(arg1);
        if (r27 != 0 && r27 != 0 && panel != 0 && detail != 0) {
            s32 lapCount;
            smooth = (v1 < lbl_805616B8) ? lbl_805616B8 : (v1 > sOneScale) ? sOneScale : (v1 > lbl_80561648) ? (v1 * (-2.0f * v1 * v1) + 3.0f * v1 * v1) : (v1 * (-2.0f * v1 * v1) - 3.0f * v1 * v1);
            GetRacerCount();
            hudPrintFormatted((void *)r28, r27, getLocalizedText(strings + 0xCB8), smooth);
            lapCount = *(s32 *)((u8 *)getGameStateSub() + 8);
            writeTextNumber(buf28, 0x14, lapCount);
            *(s32 *)(buf8 + 0) = *(s32 *)panel;
            { s32 w2; s32 w1; w1 = *(volatile s32 *)(panel + 4); w2 = *(volatile s32 *)(panel + 8); *(s32 *)(buf8 + 4) = w1; *(s32 *)(buf8 + 8) = w2; }
            *(s32 *)(buf8 + 0xC) = *(s32 *)(panel + 0xC);
            *(f32 *)(buf8 + 0x10) = *(f32 *)(panel + 0x10);
            *(s32 *)(buf8 + 0x14) = *(s32 *)(panel + 0x14);
            *(s32 *)(buf8 + 0x18) = *(s32 *)(panel + 0x18);
            *(s32 *)(buf8 + 0x1C) = *(s32 *)(panel + 0x1C);
            GetRacerCount();
            *(f32 *)(buf8 + 4) -= lbl_8056163C * measureStyledTextWidth(buf8, buf28);
            smooth = (v1 < lbl_805616B8) ? lbl_805616B8 : (v1 > sOneScale) ? sOneScale : (v1 > lbl_80561648) ? (v1 * (-2.0f * v1 * v1) + 3.0f * v1 * v1) : (v1 * (-2.0f * v1 * v1) - 3.0f * v1 * v1);
            GetRacerCount();
            hudPrintFormatted(buf8, detail, buf28, smooth);
            setLapReadout(arg1, 0, lapCount);
        }
    }
    }
    return 1;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset
/* Returns a mode-dependent tuning value: 5.0 when the record count is 2, 9.0 otherwise. */
/* Layout constant this mode uses: 5.0 when the base record set holds two entries, 9.0 for every other size. */ f32 getRecordLayoutValue(void) {
    if (getRecordEntryCount() == 2) return sTwoPlayerLayoutValue;
    return sDefaultLayoutValue;
}

/* BetaRace: log each car's race score ("  car %d scored %d") and copy it into the
 * competitor results buffer (car records 0xC0 apart, result rows 0x14 apart). */
/* Logs and copies each car's BetaRace race score into the competitor results buffer. */ void fillBetaRaceResults(s32 raceBase, void *results) {
    s32 *carRec;
    s32 carIdx;
    s32 *resultRec = (s32 *)results;

    competitorResultTableThunk();
    Abend_Log(strBetaRaceFillResults);
    carRec = (s32 *)(raceBase + 0x9E4);
    for (carIdx = 0; carIdx < gCarCount; carIdx++) {
        s32 score = *(s32 *)((u8 *)carRec + 0x90);
        *(s32 *)((u8 *)resultRec + 0x18) = score;
        Abend_Log(strCarScored, carIdx, score);
        carRec = (s32 *)((u8 *)carRec + 0xC0);
        resultRec = (s32 *)((u8 *)resultRec + 0x14);
    }
}

#pragma cplusplus on
extern "C" s32 isArenaActiveWithNoRacerMatch(void *arg0) {
    /* For each racer car (type 0x50 at +0x1F0) in the car table gCarTable, ask arg0
     * through virtual slot 0x20 with the car index. Returns 1 only when no racer car
     * answered nonzero and the arena-event master is active (isArenaEventActive());
     * otherwise returns 0. The iterator register is reused to hold the result. */
    s32 **carIter = (s32 **)&gCarTable;
    s32 anyMatched = 0;
    s32 index = 0;
    while (index < getDeitySlotCount()) {
        if (*(s32 *)((u8 *)*carIter + 0x1F0) == CAR_TYPE_RACER) {
            if (((TObj80154618 *)arg0)->f6(index) != 0) {
                anyMatched = 1;
            }
        }
        carIter++;
        index++;
    }
    carIter = (s32 **)0;
    if (anyMatched == 0) {
        if (isArenaEventActive() != 0) {
            carIter = (s32 **)1;
        }
    }
    return (s32)carIter;
}
#pragma cplusplus off
/* If the contest has no challenge sub-task manager (creation returns 0), construct the default sub-task manager. */ void ensureDefaultSubtaskTmgr(s32 mode) {
    /* When the current contest has no challenge sub-task manager, create the default one. */
    switch (createChallengeSubTaskManager()) {
        case 0:
            constructDefaultSubtaskTmgr(mode);
            break;
    }
}

/* Default predicate: always reports true (1). */
/* Default predicate stub that always reports true (1), sibling of noOpHandler. */ s32 alwaysTrueStub(void) {
    return 1;
}

extern void Deity_submitItemRequest(s32, s32);
extern void fn_80168104(void);
/* Callback adapter: drop the leading context argument and forward the item index and value to Deity_submitItemRequest. */
/* Callback adapter: drop the context argument, forward itemIndex/value to Deity_submitItemRequest. */ void deityItemRequestCallback(s32 context, s32 itemIndex, s32 value) {
    Deity_submitItemRequest(itemIndex, value);
}

/* Runs the coin-record update pass when the bet/race manager (allocated as
 * "betamaster") carries coin_file data, flagged by its +0x8F4 byte. */
/* Run the pickup/coin draw pass when the betamaster's +0x8F4 coin_file flag byte is set. */ void updateCoinPickups(void *betamaster) {
    struct BetaMaster {
        char pad_0[0x8F4];
        u8 coinEnabled; /* +0x8F4: set when coin_file exists */
    };
    struct BetaMaster *master = (struct BetaMaster *)betamaster;

    if (master->coinEnabled != 0) {
        fn_80168104();
    }
}

/* Default no-op status callback of this unit's handler-stub run (sibling of
 * alwaysTrueStub and noOpHandler): always reports zero (success / nothing
 * pending); reached only through a handler pointer. */
s32 alwaysZeroStatusStub(void) { return 0; }

/* Empty default handler: one of a run of do-nothing callbacks this unit hands out
 * where a handler pointer must not be NULL (sibling of alwaysTrueStub / alwaysZeroStatusStub). */
void noOpHandler(void) {

}

/* Second of the four empty default handlers at 0x80154744-0x80154750; reached only
 * through a handler/vtable pointer. */
void noOpHandlerB(void) {

}

/* Third of the four empty default handlers at 0x80154744-0x80154750; called only
 * through the this-adjusting thunk adjustThisMinus4CallEmptyHandler (text_80156188.cpp). */
void noOpHandlerC(void) {}

/* Fourth and last of the empty default handlers at 0x80154744-0x80154750; no-op,
 * reached only through the this-adjusting thunk adjustThisMinus4CallNoOp. */
void noOpHandlerD(void) {

}

#pragma cplusplus on
struct VObj3_80154754 {
    virtual void d0();
    virtual void call();
};
struct VObj10_80154754 {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void call(f32 *, f32 *, f32 *);
};
struct VLfo10_80154754 {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual f32 eval(void *, f32);
};
#pragma cplusplus off

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern void *getCurrentIdentSlot();
extern void *getContestRecordEntry(void *, void *, void *, s32);
extern void resetAnimPlayer(void *);
extern u8 lbl_8032E05C[];
extern f32 lbl_80559EBC;
extern f32 lbl_80561720;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void *getContestRecordEntry(void *, void *, void *, s32);
extern "C" void resetAnimPlayer(void *);
extern "C" u8 lbl_8032E05C[];
extern "C" f32 lbl_80559EBC;
extern "C" f32 lbl_80561720;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void fn_80154754(u8 *self) {
    struct Entry { u8 pad[0xC0]; };
    f32 mat1[12], mat2[12], rot1[3], pos1[3], rot2[3], pos2[3];
    s32 i = 0;
    for (; i < *(s32 *)(self + 0xFE4); i++) {
        u8 *slot = ((Entry *)self)[i].pad;
        *(f32 *)(slot + 0xA48) = -1.0f;
        *(s32 *)(slot + 0xA50) = 0;
        *(s32 *)(slot + 0xA54) = 0;
        *(s32 *)(slot + 0xA60) = -2;
        *(s32 *)(slot + 0xA70) = 0;
        *(s32 *)(slot + 0xA6C) = 0;
        *(s32 *)(slot + 0xA74) = 0;
        *(s32 *)(slot + 0xA80) = -1;
        slot[0xA84] = 0;
        *(f32 *)(slot + 0xA7C) = -1.0f;
        *(s32 *)(slot + 0xA88) = 0;
        *(f32 *)(slot + 0x9FC) = 0.0f;
        *(f32 *)(slot + 0x9F8) = 0.0f;
        slot[0xA0C] = 0;
        *(f32 *)(slot + 0xA10) = 0.0f;
        *(f32 *)(slot + 0xA20) = 0.0f;
        *(f32 *)(slot + 0xA24) = 0.0f;
        *(f32 *)(slot + 0xA28) = 0.0f;
        *(f32 *)(slot + 0xA2C) = 0.0f;
        *(f32 *)(slot + 0xA30) = 0.0f;
        *(f32 *)(slot + 0xA34) = 0.0f;
        *(f32 *)(slot + 0xA38) = 0.0f;
        *(f32 *)(slot + 0xA40) = 0.0f;
        *(f32 *)(slot + 0xA44) = 0.0f;
        void **lfo1 = getRaceStateBlock();
        void **lfo2 = getRaceStateBlock();
        void *res = getContestRecordEntry(getCurrentIdentSlot(), lfo2[0], lfo1[2], 0);
        if (res != 0) {
            *(s32 *)(slot + 0xA08) = *(s32 *)((u8 *)res + 4);
        } else {
            *(s32 *)(slot + 0xA08) = 0;
        }
        *(f32 *)(slot + 0xA04) = 0.0f;
        *(f32 *)(slot + 0xA00) = 0.0f;
        if (*(s32 *)((u8 *)((s32 **)gCarTable)[*(s32 *)(slot + 0x9E4)] + 0x10) == 0x41434152) {
            *(f32 *)(slot + 0xA00) = lbl_80559EBC;
        }
        *(f32 *)(slot + 0xA14) = 0.0f;
        *(s32 *)(slot + 0xA18) = 1;
        *(f32 *)(slot + 0xA3C) = 0.0f;
        *(s32 *)(slot + 0xA1C) = 1;
        (*(VObj3_80154754 **)(slot + 0x9F4))->call();
        u8 *owner = *(u8 **)(slot + 0x9EC);
        u8 *node = *(u8 **)(owner + 0x124C);
        u8 *next = node ? *(u8 **)(node + 0x11C) : 0;
        while (node) {
            *(f32 *)(node + 8) = 99999.0f;
            *(f32 *)(node + 0xC) = 0.0f;
            u8 *prev = *(u8 **)(node + 0x120);
            u8 *nnext = *(u8 **)(node + 0x11C);
            if (prev) *(u8 **)(prev + 0x11C) = nnext;
            else *(u8 **)(owner + 0x124C) = nnext;
            prev = *(u8 **)(node + 0x11C);
            if (prev) *(u8 **)(prev + 0x120) = *(u8 **)(node + 0x120);
            else *(u8 **)(owner + 0x1250) = *(u8 **)(node + 0x120);
            *(u8 **)(node + 0x120) = 0;
            *(u8 **)(node + 0x11C) = 0;
            *(u8 **)(node + 0x120) = *(u8 **)(owner + 0x1248);
            prev = *(u8 **)(owner + 0x1248);
            if (prev) *(u8 **)(prev + 0x11C) = node;
            *(u8 **)(owner + 0x1248) = node;
            if (!*(u8 **)(owner + 0x1244)) *(u8 **)(owner + 0x1244) = node;
            node = next;
            next = next ? *(u8 **)(next + 0x11C) : 0;
        }
        u8 *single = *(u8 **)(owner + 0x1254);
        if (single) {
            *(u8 **)(single + 0x11C) = 0;
            *(u8 **)(single + 0x120) = *(u8 **)(owner + 0x1248);
            u8 *prev = *(u8 **)(owner + 0x1248);
            if (prev) *(u8 **)(prev + 0x11C) = single;
            *(u8 **)(owner + 0x1248) = single;
            if (!*(u8 **)(owner + 0x1244)) *(u8 **)(owner + 0x1244) = single;
            *(u8 **)(owner + 0x1254) = 0;
        }
        s32 tmp = isSceneActive();
        s32 kind = 2;
        if (tmp) kind = 0;
        if (*(void **)(owner + 0x125C)) {
            Sound3D_setAuxGroup(*(void **)(owner + 0x125C), *(s32 *)(owner + 0x1268), kind);
        }
        slot[0xA8C] = 0;
        slot[0xA8D] = 1;
        slot[0xA8E] = 0;
        tmp = isSceneActive();
        kind = 2;
        if (tmp) kind = 0;
        if (*(void **)(slot + 0xA90)) {
            Sound3D_setAuxGroup(*(void **)(slot + 0xA90), *(s32 *)(slot + 0x9E4), kind);
        }
    }
    i = 0;
    for (; i < *(s32 *)(self + 0x18); i++) {
        u8 *elem = (*(u8 ***)(self + 0x14))[i];
        *(f32 *)(elem + 0x34) = 0.0f;
        elem[0xC4] = 0;
        elem[0xC5] = 0;
        elem[0xC6] = 0;
        elem[0xC7] = 0;
        elem[0xC8] = 0;
        elem[0xC9] = 0;
        elem[0xCA] = 0;
        elem[0xCB] = 0;
        *(s32 *)(elem + 0x14) = 0;
        if (*(s32 *)(elem + 0x38) == 4) {
            *(f32 *)(elem + 0x18) = *(f32 *)(elem + 0x1C);
        }
    }
    i = 0;
    if (*(s32 *)(self + 0x330) > 0) {
        for (; i < *(s32 *)(self + 0x330); i++) {
            u8 *entry = (*(u8 ***)(self + 0x32C))[i];
            entry[4] = 1;
            *(f32 *)(entry + 0x14) = -99999.0f;
            mat1[0] = 1.0f; mat1[1] = 0.0f; mat1[2] = 0.0f;
            mat1[3] = 0.0f; mat1[4] = 1.0f; mat1[5] = 0.0f;
            mat1[6] = 0.0f; mat1[7] = 0.0f; mat1[8] = 1.0f;
            mat1[9] = 0.0f; mat1[10] = 0.0f; mat1[11] = 0.0f;
            mat1[9] = *(f32 *)(entry + 8);
            mat1[10] = *(f32 *)(entry + 0xC);
            mat1[11] = *(f32 *)(entry + 0x10);
            rot1[0] = 0.0f; rot1[1] = 0.0f; rot1[2] = 0.0f;
            pos1[0] = 0.0f; pos1[1] = 0.0f; pos1[2] = 0.0f;
            (*(VObj10_80154754 **)entry)->call(mat1, pos1, rot1);
        }
    }
    i = 0;
    if (*(s32 *)(self + 0x3BC) > 0) {
        for (; i < *(s32 *)(self + 0x3BC); i++) {
            u8 *entry = (*(u8 ***)(self + 0x3B8))[i];
            entry[4] = 1;
            *(f32 *)(entry + 0x14) = -99999.0f;
            mat2[0] = 1.0f; mat2[1] = 0.0f; mat2[2] = 0.0f;
            mat2[3] = 0.0f; mat2[4] = 1.0f; mat2[5] = 0.0f;
            mat2[6] = 0.0f; mat2[7] = 0.0f; mat2[8] = 1.0f;
            mat2[9] = 0.0f; mat2[10] = 0.0f; mat2[11] = 0.0f;
            mat2[9] = *(f32 *)(entry + 8);
            mat2[10] = *(f32 *)(entry + 0xC);
            mat2[11] = *(f32 *)(entry + 0x10);
            rot2[0] = 0.0f; rot2[1] = 0.0f; rot2[2] = 0.0f;
            pos2[0] = 0.0f; pos2[1] = 0.0f; pos2[2] = 0.0f;
            (*(VObj10_80154754 **)entry)->call(mat2, pos2, rot2);
        }
    }
    *(f32 *)(self + 0x8D4) = 0.0f;
    self[0x8E4] = 0;
    {
        u8 *p = *(u8 **)(self + 0x8E8);
        if (p) {
            p[0x4A] = 1;
            p[0x4C] = 0;
        }
        p = *(u8 **)(self + 0x8EC);
        if (p) {
            p[0x4A] = 1;
            p[0x4C] = 0;
        }
    }
    self[0x8F0] = 0;
    *(f32 *)(self + 0x8DC) = *(f32 *)(self + 0x8E0);
    {
        VLfo10_80154754 *lfo = *(VLfo10_80154754 **)((u8 *)getContestSlotEntry(*getRaceStateBlock()) + 0x20);
        *(f32 *)(self + 0x10) = lfo->eval(lbl_8032E05C, -1.0f);
    }
    {
        u32 j = 0;
        do {
            if (*(void **)(self + 0x45C)) {
                u8 *sub;
                *(s32 *)(self + 0x454) = 0;
                *(f32 *)(self + 0x458) = -1.0f;
                *(s32 *)(self + 0x474) = 0;
                *(s32 *)(self + 0x478) = 0;
                *(s32 *)(self + 0x47C) = 0;
                self[0x460] = 0;
                resetAnimPlayer(*(void **)(self + 0x45C));
                sub = *(u8 **)(self + 0x464);
                if (sub) {
                    sub[0x4A] = 1;
                    sub[0x4C] = 0;
                }
                sub = *(u8 **)(self + 0x468);
                if (sub) {
                    sub[0x4A] = 1;
                    sub[0x4C] = 0;
                }
                sub = *(u8 **)(self + 0x46C);
                if (sub) {
                    sub[0x4A] = 1;
                    sub[0x4C] = 0;
                }
            }
            j++;
            self += 0x240;
        } while (j < 2U);
    }
}
#pragma cplusplus off
#pragma pop

#pragma cplusplus off
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern u8 lbl_8032E150[];
extern f32 sBonusScoreValue, lbl_80561724, lbl_80561728;
extern void installTextEntryRecordVtable(void **), initTextEntryNode(void *);
extern s32 deleteTextEntryRecord(s32,s32);
extern void *createSoundDash(void *,s32,s32,s32);
extern s32 RegisterTextureByName(void *,s32);
extern s32 BonusGroup_create(void *,s32,void *);
extern void queueGroundInfluenceBool(void *,s32,f32,f32);
extern void *getCurrentIdentSlot(void);
extern void LoadIntOptionValue(void *,void *,s32 *);
extern char *strncpy(char *,const char *,unsigned long);
#pragma cplusplus off
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_80154D30(char *p) {
    s32 iscar,found,j;
    void **table;
    char *entry;
    s32 i;
    char *obj,*node,*prev,*sound,*name,*other;
    char shortname[8], path2[64], path[64];
    f64 value;
    f32 zero;
    u8 *strings = hiScoreTargetStrings;
    u8 *fallback, *sound1, *sound2;
    s32 *temp;
    temp = (s32 *)(p+0xfe4);
    *temp=gCarCount;
    i=0;
    if (*(s32 *)(p+0xfe4) > 0) {
    fallback=strings+0xd14;
    entry=p;
    table=(void **)gCarTable;
    sound1=strings+0xd30; sound2=strings+0xd3c;
    zero=sOneScale;
    for(;i<*(s32 *)(p+0xfe4);table++,entry+=0xc0,i++) {
        iscar=(*(s32 *)((char *)*table+0x10)==0x41434152);
        obj=(char *)operatorNew(0x126c, strings+0xd24);
        if(obj) {
            *(void **)obj=lbl_8032E190;
            ((void (*)(void *,void *,void *,s32,s32))fn_8002F53C)(obj+4,(void *)initTextEntryNode,(void *)freeObjectIfRequested,0x124,16);
            *(void **)(obj+0x1248)=0; *(void **)(obj+0x1244)=0;
            *(s32 *)(obj+0x1250)=0; *(s32 *)(obj+0x124c)=0;
            node=obj+4;
            for(j=0;j<16;node+=0x124,j++) {
                *(void **)(node+0x118)=obj;
                *(s32 *)(node+0x110)=i;
                *(void **)(node+0x120)=0;
                *(void **)(node+0x11c)=*(void **)(obj+0x1244);
                prev=*(char * volatile *)(obj+0x1244);
                if(prev) *(void **)(prev+0x120)=node;
                *(void **)(obj+0x1244)=node;
                if(!*(void **)(obj+0x1248)) *(void **)(obj+0x1248)=node;
            }
            *(s32 *)(obj+0x1254)=0; obj[0x1260]=0; *(s32 *)(obj+0x1268)=i;
            if(iscar) *(void **)(obj+0x1258)=0; else *(void **)(obj+0x1258)=createSoundDash(sound1,1,i,0);
            sound=*(char **)(obj+0x1258);
            if(sound && zero!=*(f32 *)(sound+8)) {sound[0x4d]=1; *(f32 *)(sound+8)=zero;}
            if(iscar) *(void **)(obj+0x125c)=0; else *(void **)(obj+0x125c)=createSoundDash(sound2,1,i,2);
            sound=*(char **)(obj+0x125c);
            if(sound && zero!=*(f32 *)(sound+8)) {sound[0x4d]=1; *(f32 *)(sound+8)=zero;}
        }
        *(void **)(entry+0x9ec)=obj;
        obj=(char *)operatorNew(0xf90,strings+0xd4c);
        if(obj) {
            *(void **)obj=lbl_8032E150; *(void **)(obj+4)=obj+0x10;
            *(s32 *)(obj+0xc)=16; *(s32 *)(obj+8)=0;
            ((void (*)(void *,void *,void *,s32,s32))fn_8002F53C)(obj+0x10,(void *)installTextEntryRecordVtable,(void *)deleteTextEntryRecord,0xf8,16);
        }
        *(void **)(entry+0x9f0)=obj;
        *(void **)(entry+0xa4c)=p;
        *(s32 *)(entry+0x9e4)=i;
        *(s32 *)(entry+0x9e8)=!iscar;
        *(s32 *)(entry+0xa98)=RegisterTextureByName(strings+0xd5c,0);
        *(s32 *)(entry+0xa9c)=RegisterTextureByName(strings+0xd68,0);
        name=getEveRecord(*(s32 *)((char *)getContestSlotEntry(*getRaceStateBlock())+4))+8;
        found=0;
        boundedSprintf(path,0x40,strings+0xd78);
        LoadIntOptionValue((char *)getCurrentIdentSlot()+12,path,&found);
        if(!found) *(s32 *)(entry+0xaa0)=RegisterTextureByName(fallback,0);
        else {
            memset(shortname,0,8); strncpy(shortname,name,3);
            boundedSprintf(path2,0x40,strings+0xd84,shortname,found);
            if(isResourceRegistered(path2)) *(s32 *)(entry+0xaa0)=RegisterTextureByName(path2,0);
            else { Abend_Log(strings+0xd90,path2); *(s32 *)(entry+0xaa0)=RegisterTextureByName(fallback,0); }
        }
        *(s32 *)(entry+0x9f4)=BonusGroup_create(*(void **)(entry+0x9ec),*(s32 *)(entry+0x9e4),&sBonusScoreValue);
        *(void **)(entry+0xa94)=0; *(void **)(entry+0xa90)=0;
        if(!iscar) {
            sound=createSoundDash(strings+0xdb4,1,*(s32 *)(entry+0x9e4),2);
            *(void **)(entry+0xa90)=sound;
            if(sound && zero!=*(f32 *)(sound+8)) {sound[0x4d]=1; *(f32 *)(sound+8)=zero;}
            *(void **)(entry+0xa94)=createSoundDash(strings+0xdc0,7,*(s32 *)(entry+0x9e4),0);
        }
    }
    }
    for(i=0;i<*(s32 *)(p+0x330);i++) {
        other=(*(char ***)(p+0x32c))[i];
        queueGroundInfluenceBool(other+12,1,*(f32 *)(other+8),*(f32 *)(other+0x10));
    }
    for(i=0;i<*(s32 *)(p+0x3bc);i++) {
        other=(*(char ***)(p+0x3b8))[i];
        queueGroundInfluenceBool(other+12,1,*(f32 *)(other+8),*(f32 *)(other+0x10));
    }
    table=getRaceStateBlock();
    value=getDifficultyValue((s32)*getRaceStateBlock(),*(s32 *)((char *)table+8));
    if(*(s32 *)((char *)getRaceStateBlock()+0x10)&1) value=lbl_80561724;
    *(f32 *)(p+0x8e0)=*(f32 *)(p+0x8dc)=value;
    if(getRecordPlayerCount()>1) *(f32 *)(p+0x8d8)=lbl_80561728;
}
#pragma pop

#define freeCppObject fn_80128668 /* C++ "new" deallocator: MemFreeRing(object, 3) */
/* Free the object through the C++ deallocator when deleteFlag is positive, then return it. */ s32 deleteTrivialObjectIfDeleting5(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object through the
     * deallocator when deleteFlag is positive, then return the object pointer. */
    if (object != 0 && deleteFlag > 0) {
        freeCppObject();
    }
    return object;
}
#undef freeCppObject

extern void lbl_8032E160(void);
/* Constructor helper: point the object's vtable slot at the vtable lbl_8032E160. */
/* Constructor callback: point the new record's vtable slot at the text-entry-record vtable lbl_8032E160. */ void installTextEntryRecordVtable(void **node) {
    *node = (void *)&lbl_8032E160;
}

/* CodeWarrior deleting destructor: free the object with operator delete when deleteFlag > 0, then return it. */ s32 destroyObjectOnDelete(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

extern s32 lbl_8032E1A0[];
extern f32 lbl_8056171C;
/* Initialize a race-state object: set its vtable (lbl_8032E1A0), clear
   pointers/flags, set initial time/value fields (1000.0f, 0.0f), and store -1
   in the index/status field at +0x10C. */
void initTextEntryNode(void *node) {
    /* Constructor of a 0x124-byte UI text node (vtable lbl_8032E1A0): install the
     * vtable, clear the flag bytes (+4, +5, +0x64, +0xB4) and the owner/prev/next
     * list links (+0x118, +0x11C, +0x120), set +8 to 1000.0f and +0xC/+0x10 to
     * 0.0f, and mark the +0x10C index field -1 (unassigned). */
    f32 zeroFloat = 0.0f;
    f32 startValue = 1000.0f;
    s32 zeroInt = 0;
    long *vtable = lbl_8032E1A0;
    s32 minusOne = -1;
    *(s32 **)node = (s32 *)vtable;
    *(s32 *)((u8 *)node + 0x120) = zeroInt;
    *(s32 *)((u8 *)node + 0x11C) = zeroInt;
    *((u8 *)node + 4) = (u8)zeroInt;
    *(f32 *)((u8 *)node + 8) = startValue;
    *(f32 *)((u8 *)node + 0xC) = zeroFloat;
    *(f32 *)((u8 *)node + 0x10) = zeroFloat;
    *(s32 *)((u8 *)node + 0x118) = zeroInt;
    *(s32 *)((u8 *)node + 0x10C) = minusOne;
    *((u8 *)node + 5) = (u8)zeroInt;
    *((u8 *)node + 0x14) = (u8)zeroInt;
    *((u8 *)node + 0x64) = (u8)zeroInt;
    *((u8 *)node + 0xB4) = (u8)zeroInt;
}
/* Empty default handler: does nothing.  It follows the node constructor initTextEntryNode and is
 * taken only by function pointer (no source calls it), like the stubs at 0x80154744-0x80154750. */
/* Empty default handler following initTextEntryNode; taken only by function pointer, like the stubs at 0x80154744-0x80154750. */ void noopTextEntryHandler(void) {

}

extern s32 isSubTaskChallengeOver(void);
extern s32 lbl_80559EC0;
#pragma cplusplus on
extern "C" void fn_8015536C(void *arg0, void *arg1, s32 index) {
char *__repair_addr;

    class VArg1 {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5();
        virtual s32 v6();
        virtual s32 v7(void *);
    };
    class VObj {
    public:
        virtual void v0(); virtual void v1();
        virtual void v2();
        virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
        virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
        virtual void v11(s32);
        virtual void v12();
        virtual void v13(s32);
    };
    struct Entry {
        s32 carId;          /* 0x00 (0x9E4) */
        s32 state;          /* 0x04 (0x9E8) */
        u8 *owner;          /* 0x08 (0x9EC) */
        u8 *pad0C;          /* 0x0C (0x9F0) */
        VObj *obj;          /* 0x10 (0x9F4) */
        f32 f14;            /* 0x14 (0x9F8) */
        f32 pad18;          /* 0x18 (0x9FC) */
        f32 f1C;            /* 0x1C (0xA00) */
        u8 pad20[0x14];     /* 0x20..0x33 */
        s32 count;          /* 0x34 (0xA18) */
        f32 pad38;          /* 0x38 (0xA1C) */
        f32 f3C;            /* 0x3C (0xA20) */
        f32 f40;            /* 0x40 (0xA24) */
        f32 f44;            /* 0x44 (0xA28) */
        f32 f48;            /* 0x48 (0xA2C) */
        f32 f4C;            /* 0x4C (0xA30) */
        f32 f50;            /* 0x50 (0xA34) */
        u8 pad54[0x50];     /* 0x54..0xA3 */
        s32 fA4;            /* 0xA4 (0xA88) */
        u8 flags[4];        /* 0xA8 (0xA8C) */
        u8 padAC[0x14];     /* 0xAC..0xBF */
    };
    struct Self {
        u8 pad0[0x14];
        u8 **items;         /* 0x14 */
        s32 itemCount;      /* 0x18 */
        u8 pad1C[0x9C8];
        Entry entries[8];   /* 0x9E4 */
    };
    Self *self = (Self *)arg0;
    VArg1 *varg1 = (VArg1 *)arg1;
    s32 state = self->entries[index].state;
    s32 flag;
    s32 temp;
    temp = self->entries[index].state;
    if (temp == 0) {
        flag = 0;
    } else if (state == 1) {
        flag = 1;
    } else {
        flag = (f32)__fabs(self->entries[index].f1C - sOneScale) <= s_floatEpsilon[0];
    }
    if (flag) {
        for (s32 i = 0; i < self->itemCount; i++) {
            u8 *item = self->items[i];
            s32 id = *(s32 *)(item + 0xC0);
            if (id == varg1->v7(item)) {
                item = self->items[i];
__repair_addr = (char *)(item + 0x34);

                if (s_floatEpsilon[0] >= (f32)__fabs(*(f32 *)(__repair_addr))) {
                    if (s_floatEpsilon[0] >= (f32)__fabs(*(f32 *)((u8 *)gCarTable[index] + 0x2690)) &&
                        isSubTaskChallengeOver() == 0) {
                        item[index + 0xC4] = 1;
                    }
                }
            }
        }
    }
    if (varg1->v6() == 0x73) {
        register u8 *flags = (u8 *)&self->entries[index] + 0xA8; s32 positive = *(f32 *)((u8 *)gCarTable[index] + 0x25BC) > s_floatEpsilon[0];
        if (flags[0]) {
            self->entries[index].obj->v13(gCarTable[self->entries[index].carId]);
        }
        if (flags[1]) {
            f32 zero = 0.0f;
            self->entries[index].f3C = zero;
            self->entries[index].f1C = 0.5f * self->entries[index].f1C;
            self->entries[index].fA4 = 0;
            u8 *owner = self->entries[index].owner;
            u8 *node = *(u8 **)(owner + 0x124C);
            u8 *next = node ? *(u8 **)(node + 0x11C) : 0;
            while (node) {
                if (node[4]) {
                    u8 *prev = *(u8 **)(node + 0x120);
                    if (!(prev)) {
                        *(u8 **)(owner + 0x124C) = *(u8 **)(node + 0x11C);
                    } else {
                        *(u8 **)(prev + 0x11C) = *(u8 **)(node + 0x11C);
                    }
                    prev = *(u8 **)(node + 0x11C);
                    if (!(prev)) {
                        *(u8 **)(owner + 0x1250) = *(u8 **)(node + 0x120);
                    } else {
                        *(u8 **)(prev + 0x120) = *(u8 **)(node + 0x120);
                    }
                    *(u8 **)(node + 0x120) = 0;
                    *(u8 **)(node + 0x11C) = 0;
                    *(u8 **)(node + 0x120) = *(u8 **)(owner + 0x1248);
                    prev = *(u8 **)(owner + 0x1248);
                    if (prev) {
                        *(u8 **)(prev + 0x11C) = node;
                    }
                    *(u8 **)(owner + 0x1248) = node;
                    if (!*(u8 **)(owner + 0x1244)) {
                        *(u8 **)(owner + 0x1244) = node;
                    }
                }
                node = next;
                next = next ? *(u8 **)(next + 0x11C) : 0;
            }
            self->entries[index].f14 += zero;
            self->entries[index].obj->v2();
            if (self->entries[index].count > 1) {
                self->entries[index].f40 = 1.5f;
            }
            s32 count = self->entries[index].count - 1;
            self->entries[index].count = count > 1 ? count : 1;
            self->entries[index].f50 = 0.0f;
            self->entries[index].f4C = 0.0f;
            self->entries[index].f48 = 0.0f;
            self->entries[index].f44 = 0.0f;
        }
        if (positive) {
            if (lbl_80559EC0 == 1) {
                flags[2] = 1;
            }
            if (lbl_80559EC0 == 3) {
                flags[3] = 1;
                flags[1] = 1;
            }
        }
        self->entries[index].obj->v11(gCarTable[self->entries[index].carId]);
    }
}
#pragma cplusplus off

/* Empty stub. */
/* Empty no-op stub, first of the run before doNothingStubC; taken only via function pointer. */ void doNothingStubA(void) {

}

/* Empty stub; does nothing. */
/* Empty no-op stub, middle of the run (doNothingStubA/B/C); taken only via function pointer. */ void doNothingStubB(void) {

}

/* Empty stub. */
/* Empty no-op stub, last of the run (doNothingStubA/B/C); taken only via function pointer. */ void doNothingStubC(void) {

}

/* Empty stub. */
/* Empty no-op virtual; runs only via the 0xC this-adjusting thunk adjustThisMinus12CallNoOp. */ void doNothingStubD(void) {

}

#pragma cplusplus on
extern "C" void fn_80155700(void *arg0, void *arg1, s32 index) {
    class VArg0 {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5();
        virtual s32 v6(s32);
    };
    class VArg1 {
    public:
        virtual void v0(); virtual void v1();
        virtual f32 *v2();
    };
    class VSub {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual f32 v8(void *, f32);
    };
    class VObj {
    public:
        virtual VSub *v0();
        virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
        virtual void v6(s32);
        virtual void v7();
        virtual void v8(f32 *, f32 *, f32 *);
    };
    struct Keep {
        u8 *player;
        u8 *slot;
        s32 index;
        u8 *arg1;
        u8 *self;
    } k;
    register f32 *first, *second;
    u8 *entry, *manager, *player2;
    VObj *obj;
    f32 mat1[12], mat2[12], rot1[3], pos1[3], rot2[3], pos2[3];
    Event80155700 event;
    f32 zero, height, duration, threshold, one, value;
    s32 i, active, kind, tmp;
    f32 *v;
    k.self = (u8 *)arg0;
    k.arg1 = (u8 *)arg1;
    k.index = index;
    k.player = (u8 *)getRegisteredObject(k.index);
    if (k.player && (f32)__fabs(*(f32 *)(k.player+0x2690)) <= s_floatEpsilon[0] &&
        ((VArg0 *)k.self)->v6(k.index) &&
        isSubTaskChallengeOver() == 0 && *(s32 *)(k.player+0x1F0) == 0x50) {
        one=sOneScale; zero=lbl_80561648; height=lbl_8056172C; duration=lbl_80561730; threshold=lbl_8056163C;
        k.slot = k.self + k.index * 0xC0;
        first=mat1;
        for (i = 0; i < *(s32 *)(k.self+0x330); i++) {
            entry = (*(u8 ***)(k.self+0x32C))[i];
            if (k.arg1 == *(void **)entry && entry[4]) {
                entry[4]=0;
                first[0]=one; first[1]=zero; first[2]=zero;
                first[3]=zero; first[4]=one; first[5]=zero;
                first[6]=zero; first[7]=zero; first[8]=one;
                first[9]=zero; first[11]=zero; first[10]=height;
                rot1[0]=zero; rot1[1]=zero; rot1[2]=zero;
                pos1[0]=zero; pos1[1]=zero; pos1[2]=zero;
                obj=*(VObj **)entry;
                obj->v8(first,pos1,rot1);
                obj=*(VObj **)entry;
                obj->v6(0);
                *(f32 *)(entry+0x14)=duration+sCurrentGameTime;
                obj=*(VObj **)entry;
                value=obj->v0()->v8(lbl_80559FB8,lbl_80561730);
            } else value=lbl_80561648;
            if (value > threshold) {
                manager=*(u8 **)(k.self+0x444);
                if (manager) {
                    Sound3D_setAuxGroup(manager,k.index,0);
                    manager=*(u8 **)(k.self+0x444);
                    manager[0x49]=1; manager[0x4B]=0; manager[0x4A]=0;
                }
                *(f32 *)(k.slot+0x9F8) += value;
            }
        }
        {
        f32 one2=sOneScale, zero2=lbl_80561648, height2=lbl_8056172C, duration2=lbl_80561730;
        second=mat2;
        for (i = 0; i < *(s32 *)(k.self+0x3BC); i++) {
            entry=(*(u8 ***)(k.self+0x3B8))[i];
            if (k.arg1 == *(void **)entry && entry[4]) {
                player2=(u8 *)getRegisteredObject(k.index);
                if (player2) {
                    v=((VArg1 *)k.arg1)->v2();
                    event.pos[0]=v[0]; event.pos[1]=v[1]; event.pos[2]=v[2];
                    event.velocity[0]=*(f32 *)(player2+0x118);
                    event.velocity[1]=*(f32 *)(player2+0x11C);
                    event.velocity[2]=*(f32 *)(player2+0x120);
                    event.angle=*(s16 *)(player2+0x6C); event.value=0x96;
                    appendObjectEventRecord(10,&event,0x20);
                }
                entry[4]=0;
                second[0]=one2; second[1]=zero2; second[2]=zero2;
                second[3]=zero2; second[4]=one2; second[5]=zero2;
                second[6]=zero2; second[7]=zero2; second[8]=one2;
                second[9]=zero2; second[11]=zero2; second[10]=height2;
                rot2[0]=zero2; rot2[1]=zero2; rot2[2]=zero2;
                pos2[0]=zero2; pos2[1]=zero2; pos2[2]=zero2;
                obj=*(VObj **)entry;
                obj->v8(second,pos2,rot2);
                obj=*(VObj **)entry;
                obj->v6(0);
                *(f32 *)(entry+0x14)=duration2+sCurrentGameTime;
                active=1;
            } else active=0;
            if (active) {
                manager=*(u8 **)(k.self+0x448);
                if (manager) {
                    tmp=isSceneActive();
                    kind=2;
                    if (tmp) kind=0;
                    Sound3D_setAuxGroup(*(u8 **)(k.self+0x448),k.index,kind);
                    manager=*(u8 **)(k.self+0x448);
                    manager[0x49]=1; manager[0x4B]=0; manager[0x4A]=0;
                }
                requestTruckInvulnerableSound(k.player);
                dispatchChallengeSubTask(3,k.index,0);
            }
        }
        }
    }
}
#pragma cplusplus off

/* Empty stub. */
/* Empty virtual method stub; reached only through the adjustor thunk that subtracts 0xC from this (base sub-object at +0xC). */ void emptyVirtualHandlerStub(void) {

}

#pragma cplusplus on
extern "C" void registerTargetEntry(void *manager, void *object) {
    /* Register an object as a target entry in one of the manager's two arrays:
     * objects whose subtype is named "points" are appended to the first array
     * (count at +0x330, list at +0x32c), others to the second (+0x3bc/+0x3b8).
     * Each 0x1c-byte entry stores the source object, a copy of its world
     * position and a type-specific vtable installed before and after the copy. */
    class VSub {
    public:
        virtual void v0();
        virtual s32 matchesName(void *);
    };
    class VArg1 {
    public:
        virtual VSub *getSubObject();
        virtual void v3();
        virtual f32 *getPosition(void *);
    };
    u8 *stringTable = hiScoreTargetStrings;
    VSub *subObject;
    f32 *position;
    void *entry;
    s32 matches;
    s32 count;
    void **array;
    subObject = ((VArg1 *)object)->getSubObject();
    matches = subObject->matchesName((void *)lbl_80559FB8);
    if (matches != 0) {
        entry = (void *)operatorNew(0x1c, stringTable + 0xdcc);
        if (entry != 0) {
            *(void **)((u8 *)entry + 0x18) = lbl_8032E1E4;
            *(void **)entry = object;
            position = ((VArg1 *)object)->getPosition((void *)lbl_8032E1E4);
            *(float *)((u8 *)entry + 8) = position[0];
            *(float *)((u8 *)entry + 0xc) = position[1];
            *(float *)((u8 *)entry + 0x10) = position[2];
            *(void **)((u8 *)entry + 0x18) = lbl_8032E1D8;
        }
        count = *(s32 *)((u8 *)manager + 0x330);
        array = *(void ***)((u8 *)manager + 0x32c);
        *(s32 *)((u8 *)manager + 0x330) = count + 1;
        array[count] = entry;
        return;
    }
    subObject = ((VArg1 *)object)->getSubObject();
    matches = subObject->matchesName((void *)(stringTable + 0xdd8));
    if (matches != 0) {
        entry = (void *)operatorNew(0x1c, stringTable + 0xde8);
        if (entry != 0) {
            *(void **)((u8 *)entry + 0x18) = lbl_8032E1E4;
            *(void **)entry = object;
            position = ((VArg1 *)object)->getPosition((void *)lbl_8032E1E4);
            *(float *)((u8 *)entry + 8) = position[0];
            *(float *)((u8 *)entry + 0xc) = position[1];
            *(float *)((u8 *)entry + 0x10) = position[2];
            *(void **)((u8 *)entry + 0x18) = lbl_8032E1CC;
        }
        count = *(s32 *)((u8 *)manager + 0x3bc);
        array = *(void ***)((u8 *)manager + 0x3b8);
        *(s32 *)((u8 *)manager + 0x3bc) = count + 1;
        array[count] = entry;
    }
}
#pragma cplusplus off
/* Constant predicate in the UI text-object subsystem: always returns 1 (true). */
/* Constant-one stub (li r3,1; blr) in the UI text-object code; no direct C callers, so it is only reachable through a registered callback/table. */ u32 alwaysTruePredicate(void) { return 1; }

extern int vsprintf(char *, const char *, va_list);
/* Format a string into this object's text buffer at offset 0x14. */
/* Format a printf-style string into the primary text buffer at offset 0x14 of a UI text object. */ void formatPrimaryText(void *obj, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vsprintf((char *)obj + 0x14, fmt, args);
}

/* Format a string into the UI text-object's buffer at offset 0x64. */
void formatTextBuffer64(void *obj, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vsprintf((char *)obj + 0x64, fmt, args);
}

/* Format a string into this object's text buffer at offset 0xB4. */
/* printf-format a string into a text node's third 0x50-byte text line (+0xB4); the other lines live at +0x14 and +0x64. */ void formatNodeText3(void *node, const char *fmt, ...) {
    char *textLine = (char *)node + 0xB4;
    va_list args;
    va_start(args, fmt);
    vsprintf(textLine, fmt, args);
    va_end(args);
}

/* Set a node record's state value (+0x108) and mark it used (+0x114 = 1); the
   layout is the one recycleHeadNode resets when it recycles a node. */
void markNodeUsedWithValue(void *arg0, s32 value) {
    typedef struct {
        u8 pad[0x108];
        s32 stateValue;
        u8 pad2[0x8];
        s32 used;
    } Node;
    Node *node = (Node *)arg0;
    node->stateValue = value;
    node->used = 1;
}

/* Set the s32 event type/id field at +0x10C of the event object. */ void setEventType(void *event, int value) {
    /* Set the s32 type/id field at +0x10C of an event object. */
    *(int *)((char *)event + 0x10C) = value;
}

/* Clear the byte flag at offset +4 of the object. */
/* Clears the byte flag at offset +4 of the UI object. */ void clearByteFlag4(void *object) {
    ((u8 *)object)[4] = 0;
}

/* Set the signed-char flag at byte 5 of the node (counterpart of isNodeFlag5Set). */ void setNodeFlag5(void *object, signed char value) {
    /* Set the signed-char flag at +5 of the object. */
    *((signed char *)object + 5) = value;
}

/* Recycle a betarace owner's active head node: unlink it from the active list,
 * push it onto the owner's free list (making it the first node when that list
 * was empty), reset its state fields to their defaults and return it.  Returns
 * 0 when the owner has no active node. */
/* Recycle the owner's active head node onto its free list and reset its state fields. */ void *recycleHeadNode(void *owner)
{
    typedef struct Node Node;
    struct Node
    {
        unsigned char pad[0x11C];
        Node *prev;
        Node *next;
    };
    typedef struct
    {
        unsigned char pad[0x1244];
        Node *head;
        Node *tail;
        Node *first;
        Node *list;
    } Owner;
    extern float sCurrentGameTime;
    Owner *ownerRec = (Owner *) owner;
    Node *node = ownerRec->head;
    Node *nextNode;
    Node *prevNode;
    Node *freeTail;
    if (node != 0)
    {
        nextNode = node->next;
        if (nextNode != 0)
        {
            nextNode->prev = node->prev;
        }
        else
        {
            ownerRec->head = node->prev;
        }
        prevNode = node->prev;
        if (prevNode != 0)
        {
            prevNode->next = node->next;
        }
        else
        {
            ownerRec->tail = node->next;
        }
        node->next = 0;
        node->prev = 0;
        node->next = ownerRec->list;
        freeTail = ownerRec->list;
        if (freeTail != 0)
        {
            freeTail->prev = node;
        }
        ownerRec->list = node;
        if (ownerRec->first == 0)
        {
            ownerRec->first = node;
        }
        {
            int usedFlag = 1;
            float zeroF;
            float oneF;
            int zeroI;
            int minusOne;
            *(((unsigned char *) node) + 4) = usedFlag;
            zeroF = 0.0f;
            oneF = sCurrentGameTime;
            zeroI = 0;
            minusOne = -1;
            *((float *) (((unsigned char *) node) + 0x10)) = oneF;
            *((float *) (((unsigned char *) node) + 0xC)) = zeroF;
            *((float *) (((unsigned char *) node) + 8)) = zeroF;
            *(((unsigned char *) node) + 0x14) = zeroI;
            *(((unsigned char *) node) + 0x64) = zeroI;
            *(((unsigned char *) node) + 0xB4) = zeroI;
            *(((unsigned char *) node) + 5) = zeroI;
            *((int *) (((unsigned char *) node) + 0x10C)) = minusOne;
            *((float *) (((unsigned char *) node) + 0x104)) = zeroF;
            *((int *) (((unsigned char *) node) + 0x108)) = zeroI;
            *((int *) (((unsigned char *) node) + 0x114)) = usedFlag;
        }
        return node;
    }
    return 0;
}

/* Virtual slot 0xC of the 0xF8-byte layout record: format the record's name
   string in place (the 0x50-byte buffer at record + 4) from printf-style
   arguments. */
void formatNodeText4(char *record, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vsprintf(record + 4, fmt, args);
}

/* Format a string into the buffer at arg0 + 0x54 using printf-style arguments. */
/* printf-style formatting into the text buffer at offset 0x54 of a HUD node. */ void formatNodeText54(void *node, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vsprintf((char *)node + 0x54, fmt, args);
}

/* Format a string into the buffer at arg0 + 0xA4 using printf-style arguments. */
/* Format a printf-style string into the text buffer at offset 0xA4 of the object. */ void formatObjectText(void *object, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vsprintf((char *)object + 0xA4, fmt, args);
}

/* Empty stub. */
/* Empty virtual at slot +0x18 of the text-entry-record vtable lbl_8032E160, between formatObjectText and setRecordTrailingField; reached only through the vtable. */ void textEntryNoopSlot0x18(void) {

}

/* Set the trailing 32-bit field at +0xF4 of a 0xF8-byte text-entry record. */
void setRecordTrailingField(void *rec, s32 value) {
    *(s32 *)((u8 *)rec + 0xF4) = value;
}

/* Empty virtual at slot +0x20 of the text-entry-record vtable lbl_8032E160, after setRecordTrailingField; reached only through the vtable. */
void textEntryNoopSlot0x20(void) {

}

/* Empty no-op callback. */
/* Empty virtual at slot +0x24 of the text-entry-record vtable lbl_8032E160, after textEntryNoopSlot0x20; reached only through the vtable. */ void textEntryNoopSlot0x24(void) {

}

/* Empty no-op callback. */
/* Empty virtual at slot +0x28 of the text-entry-record vtable lbl_8032E160, after textEntryNoopSlot0x24; reached only through the vtable. */ void textEntryNoopSlot0x28(void) {

}

/* Return the address of the next 0xF8-byte text-entry record in the pool (entries pointer at +4), advancing the entry count at +8. */ s32 nextTextEntryRecord(void *cursor) {
    /* Return the address of the next 0xF8-byte record in this pool, using the
     * base pointer at +4 and advancing the cursor index at +8. */
    s32 *base = *(s32 **)((u8 *)cursor + 4);
    s32 index = *(s32 *)((u8 *)cursor + 8);
    *(s32 *)((u8 *)cursor + 8) = index + 1;
    return (s32)base + index * 0xF8;
}

#define freeCppObject fn_80128668 /* C++ "new" deallocator: MemFreeRing(object, 3) */
/* Free `object` via operator delete when `deleteFlag` is positive, then return the object pointer. */
s32 deleteObjectIfRequested(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        freeCppObject();
    }
    return object;
}
#undef freeCppObject

s32 deleteTextEntryRecord(s32 arg0, s32 arg1);
/* Initialize two art-anim manager slots and load the bonanza config. */
void initArtAnimSlots(void *owner) {
    void *base = owner;
    void *entry = base;
    u8 *member = (u8 *)base + 0x454;
    u32 i = 0;
    do {
        s32 result = operatorNew(8, &lbl_8032DB34);
        if (result != 0)
            result = ((s32 (*)(s32, s32))createAnimList)(result, 2);
        *(s32 *)((u8 *)entry + 0x45C) = result;
        fn_8014F194(member);
        i++;
        entry = (u8 *)entry + 0x240;
        member += 0x240;
    } while (i < 2);
    *(s32 *)((u8 *)base + 0x9D8) = createSaveObject(lbl_8032DB40);
}

extern u8 lbl_80559F54;
extern u8 lbl_80559F5C;
extern u8 lbl_80559F64, lbl_80559F68, lbl_80559F6C, lbl_80559F70, lbl_80559F74, lbl_80559F78;
extern s32 lbl_802FAA40[3];
extern void *fn_80131234(void *);
extern s32 fn_80207848(void *, s32);
extern s32 addAnimByName(s32, void *, void *);
void fn_8014F194(void *arg0) {
    s32 sp3BC, sp3B8, sp3B4, sp3B0;
    void *sp3AC;
    s32 sp3A8;
    void *sp3A4, *sp3A0;
    s32 sp39C, sp398;
    void *sp394;
    s32 sp390, sp38C;
    void *sp388;
    s32 sp384, sp380;
    void *sp37C;
    s32 sp378, sp374;
    void *sp370;
    s32 sp36C, sp368;
    void *sp364;
    s32 sp360, sp35C;
    void *sp358;
    s32 sp354, sp350;
    void *sp34C;
    s32 sp348, sp344;
    void *sp340;
    s32 sp33C, sp338;
    void *sp334;
    s32 sp330, sp32C;
    void *sp328;
    s32 sp324, sp320;
    void *sp31C;
    s32 sp318, sp314;
    void *sp310;
    s32 sp30C, sp308;
    void *sp304;
    s32 sp300, sp2FC;
    void *sp2F8;
    s32 sp2F4, sp2F0;
    void *sp2EC;
    s32 sp2E8, sp2E4;
    void *sp2E0;
    s32 sp2DC, sp2D8;
    void *sp2D4;
    s32 sp2D0, sp2CC;
    void *sp2C8;
    s32 sp2C4, sp2C0;
    void *sp2BC;
    s32 sp2B8, sp2B4;
    void *sp2B0;
    s32 sp2AC;
    void *sp2A8, *sp2A4;
    s32 sp2A0;
    void *sp29C, *sp298;
    s32 sp294, sp290;
    void *sp28C;
    s32 sp288, sp284;
    void *sp280;
    s32 sp27C, sp278;
    void *sp274;
    s32 sp270, sp26C;
    void *sp268;
    s32 sp264;
    void *sp260, *sp25C;
    s32 sp258;
    void *sp254, *sp250;
    s32 sp24C;
    void *sp248, *sp244;
    s32 sp240;
    void *sp23C, *sp238;
    s32 sp234;
    void *sp230, *sp22C;
    s32 sp228;
    void *sp224, *sp220;
    s32 sp21C;
    void *sp218, *sp214;
    s32 sp210;
    void *sp20C, *sp208;
    s32 sp204, sp200;
    void *sp1FC;
    s32 sp1F8, sp1F4;
    void *sp1F0;
    s32 sp1EC;
    void *sp1E8, *sp1E4;
    s32 sp1E0, sp1DC;
    void *sp1D8, *sp1D4;
    s32 sp1D0, sp1CC;
    void *sp1C8;
    s32 sp1C4, sp1C0;
    void *sp1BC;
    s32 sp1B8;
    void *sp1B4, *sp1B0;
    s32 sp1AC;
    void *sp1A8, *sp1A4;
    s32 sp1A0;
    void *sp19C, *sp198;
    s32 sp194;
    void *sp190, *sp18C;
    s32 sp188;
    void *sp184, *sp180;
    s32 sp17C;
    void *sp178, *sp174;
    s32 sp170;
    void *sp16C, *sp168;
    s32 sp164;
    void *sp160, *sp15C;
    s32 sp158, sp154;
    void *sp150;
    s32 sp14C, sp148;
    void *sp144;
    s32 sp140, sp13C;
    void *sp138;
    s32 sp134, sp130;
    void *sp12C;
    s32 sp128;
    void *sp124, *sp120;
    s32 sp11C;
    void *sp118, *sp114;
    s32 sp110, sp10C;
    void *sp108;
    s32 sp104, sp100;
    void *spFC;
    s32 spF8, spF4;
    void *spF0;
    s32 spEC, spE8;
    void *spE4;
    s32 spE0, spDC;
    void *spD8;
    s32 spD4, spD0;
    void *spCC;
    s32 spC8, spC4;
    void *spC0;
    s32 spBC, spB8;
    void *spB4;
    s32 spB0, spAC;
    void *spA8;
    s32 spA4, spA0;
    void *sp9C;
    s32 sp98, sp94;
    void *sp90;
    s32 sp8C, sp88;
    void *sp84;
    s32 sp80, sp7C;
    void *sp78;
    s32 sp74, sp70;
    void *sp6C;
    s32 sp68, sp64;
    void *sp60;
    s32 sp5C, sp58;
    void *sp54;
    s32 sp50, sp4C;
    void *sp48;
    s32 sp44, sp40;
    void *sp3C;
    s32 sp38, sp34;
    void *sp30;
    s32 sp2C, sp28;
    void *sp24;
    s32 sp20;
    void *sp1C, *sp18;
    s32 sp14, sp10;
    void *spC;
    s32 sp8;
    s32 temp_r0, temp_r0_2, temp_r0_4, temp_r0_6, temp_r0_7;
    s32 temp_r3, temp_r3_2, temp_r4, temp_r4_2, temp_r5;
    s32 temp_r5_6, temp_r5_7, temp_r5_8, temp_r9_2, temp_r9_3;
    s32 temp_r8_3, temp_r8_4, temp_r7_2, temp_r7_3, temp_r6_4, temp_r6_5;
    s32 temp_r4_3, temp_r4_4, temp_r4_5, temp_r4_6, temp_r3_4, temp_r3_5;
    s32 var_r0, var_r0_2, var_r0_3, var_r0_4, var_r0_5, var_r0_6, var_r0_7;
    s32 var_r11, var_ctr, var_ctr_2, var_r12;
    s32 var_r5_2, var_r5_3, var_r5_4, var_r5_5, var_r5_6, var_r5_7, var_r5_8;
    s32 var_r6_12, var_r6_13;
    u32 temp_r30;
    s32 *var_r4;
    u8 *p = (u8 *)arg0;
    u8 *temp_r8, *temp_r6, *temp_r10, *temp_r10_2, *temp_r10_3, *temp_r11;
    u8 *temp_r12, *temp_r12_2, *temp_r12_3;
    u8 *temp_r23, *temp_r23_2, *temp_r24, *temp_r24_2, *temp_r25, *temp_r25_2;
    u8 *temp_r26, *temp_r26_2, *temp_r27, *temp_r27_2, *temp_r28, *temp_r28_2;
    u8 *temp_r0_3, *temp_r0_5, *temp_r0_8;
    u8 *temp_r5_2, *temp_r5_3, *temp_r5_4, *temp_r5_5;
    u8 *temp_r3_3, *temp_r3_6;
    u8 *temp_r6_2, *temp_r6_3, *temp_r6_6, *temp_r6_7;
    u8 *temp_r7, *temp_r7_4, *temp_r8_2, *temp_r8_5, *temp_r9, *temp_r9_4, *temp_r5_9;
    u8 *var_r11_2, *var_r3, *var_r4_2;
    u8 *var_r6, *var_r6_2, *var_r6_3, *var_r6_4, *var_r7, *var_r7_2, *var_r7_3, *var_r10;
    u8 *var_r23, *var_r5, *var_r4_3, *var_r4_4, *var_r4_5, *var_r4_6, *var_r4_7;
    u8 *var_r6_5, *var_r6_6, *var_r6_7, *var_r6_8, *var_r6_9, *var_r6_10, *var_r6_11;
    u8 *var_r7_4, *var_r7_5, *var_r8, *var_r9, *var_r5_9, *var_r5_10, *var_r3_2, *var_r3_3;

    temp_r3 = getRecordPlayerCount();
    temp_r0 = temp_r3 ^ 1;
    temp_r4 = temp_r0 >> 1;
    temp_r30 = (u32)(temp_r4 - (temp_r0 & temp_r3)) >> 0x1FU;
    temp_r3_2 = isWidescreenMode();
    var_ctr = 0x3C;
    var_r4 = &sp1DC;
    do {
        var_r4[1] = 0;
        var_r4[2] = 0;
        var_r4 += 2;
        var_ctr -= 1;
    } while (var_ctr != 0);
    temp_r8 = hiScoreTargetStrings + 0x4D8;
    sp1D0 = 3;
    temp_r6 = p + 0x20;
    temp_r4_2 = (s32)(p + 0x24);
    sp1D4 = temp_r8;
    temp_r10 = hiScoreTargetStrings + 0x7F4;
    sp1D8 = temp_r6;
    temp_r5 = temp_r30 == 0;
    temp_r0_2 = (s32)(p + 0x28);
    sp1E0 = 3;
    var_r11 = 0;
    sp1E4 = temp_r8;
    sp1E8 = temp_r6;
    sp1C4 = 3;
    sp1C8 = &lbl_80559F54;
    sp1CC = temp_r4_2;
    sp1EC = 3;
    sp1F0 = &lbl_80559F54;
    sp1F4 = temp_r4_2;
    sp1B8 = 3;
    sp1BC = temp_r10;
    sp1C0 = temp_r0_2;
    sp1F8 = 3;
    sp1FC = temp_r10;
    sp200 = temp_r0_2;
    if ((temp_r5 != 0) && (temp_r3_2 == 0)) {
        var_r11 = 1;
    }
    if (var_r11 != 0) {
        var_r7 = p + 0x2C;
    } else {
        var_r7 = sEmptyText;
    }
    sp1B4 = var_r7;
    sp1AC = 1;
    var_r0 = 0;
    sp1B0 = &lbl_80559F5C;
    sp204 = 1;
    sp208 = &lbl_80559F5C;
    sp20C = var_r7;
    if ((temp_r5 != 0) && (temp_r3_2 == 0)) {
        var_r0 = 1;
    }
    if (var_r0 != 0) {
        var_r7_2 = p + 0x40;
    } else {
        var_r7_2 = sEmptyText;
    }
    temp_r6_2 = hiScoreTargetStrings + 0x800;
    sp1A8 = var_r7_2;
    sp1A0 = 1;
    var_r0_2 = 0;
    sp1A4 = temp_r6_2;
    sp210 = 1;
    sp214 = temp_r6_2;
    sp218 = var_r7_2;
    if ((temp_r5 != 0) && (temp_r3_2 != 0)) {
        var_r0_2 = 1;
    }
    if (var_r0_2 != 0) {
        var_r7_3 = p + 0x2C;
    } else {
        var_r7_3 = sEmptyText;
    }
    temp_r6_3 = hiScoreTargetStrings + 0x810;
    sp19C = var_r7_3;
    sp194 = 1;
    var_r0_3 = 0;
    sp198 = temp_r6_3;
    sp21C = 1;
    sp220 = temp_r6_3;
    sp224 = var_r7_3;
    if ((temp_r5 != 0) && (temp_r3_2 != 0)) {
        var_r0_3 = 1;
    }
    if (var_r0_3 != 0) {
        var_r6 = p + 0x40;
    } else {
        var_r6 = sEmptyText;
    }
    temp_r5_2 = hiScoreTargetStrings + 0x820;
    sp190 = var_r6;
    sp188 = 1;
    var_r0_4 = 0;
    sp18C = temp_r5_2;
    sp228 = 1;
    sp22C = temp_r5_2;
    sp230 = var_r6;
    if (((s32)temp_r30 != 0) && (temp_r3_2 == 0)) {
        var_r0_4 = 1;
    }
    if (var_r0_4 != 0) {
        var_r6_2 = p + 0x2C;
    } else {
        var_r6_2 = sEmptyText;
    }
    temp_r5_3 = hiScoreTargetStrings + 0x830;
    sp184 = var_r6_2;
    sp17C = 1;
    var_r0_5 = 0;
    sp180 = temp_r5_3;
    sp234 = 1;
    sp238 = temp_r5_3;
    sp23C = var_r6_2;
    if (((s32)temp_r30 != 0) && (temp_r3_2 == 0)) {
        var_r0_5 = 1;
    }
    if (var_r0_5 != 0) {
        var_r6_3 = p + 0x40;
    } else {
        var_r6_3 = sEmptyText;
    }
    temp_r5_4 = hiScoreTargetStrings + 0x840;
    sp178 = var_r6_3;
    sp170 = 1;
    var_r0_6 = 0;
    sp174 = temp_r5_4;
    sp240 = 1;
    sp244 = temp_r5_4;
    sp248 = var_r6_3;
    if (((s32)temp_r30 != 0) && (temp_r3_2 != 0)) {
        var_r0_6 = 1;
    }
    if (var_r0_6 != 0) {
        var_r6_4 = p + 0x2C;
    } else {
        var_r6_4 = sEmptyText;
    }
    temp_r5_5 = hiScoreTargetStrings + 0x850;
    sp16C = var_r6_4;
    sp164 = 1;
    var_r0_7 = 0;
    sp168 = temp_r5_5;
    sp24C = 1;
    sp250 = temp_r5_5;
    sp254 = var_r6_4;
    if (((s32)temp_r30 != 0) && (temp_r3_2 != 0)) {
        var_r0_7 = 1;
    }
    if (var_r0_7 != 0) {
        var_r11_2 = p + 0x40;
    } else {
        var_r11_2 = sEmptyText;
    }
    temp_r0_3 = hiScoreTargetStrings + 0x85C;
    sp160 = var_r11_2;
    temp_r7 = hiScoreTargetStrings + 0x4D8;
    sp15C = temp_r0_3;
    temp_r5_6 = (s32)(p + 0x45);
    temp_r8_2 = hiScoreTargetStrings + 0x870;
    sp25C = temp_r0_3;
    temp_r4_3 = (s32)(p + 0x59);
    temp_r9 = hiScoreTargetStrings + 0x7F4;
    sp158 = 1;
    temp_r3_3 = p + 0x6D;
    temp_r10_2 = hiScoreTargetStrings + 0x888;
    sp258 = 1;
    temp_r0_4 = (s32)(p + 0x81);
    sp260 = var_r11_2;
    sp14C = 1;
    sp150 = temp_r7;
    sp154 = temp_r5_6;
    sp264 = 1;
    sp268 = temp_r7;
    sp26C = temp_r5_6;
    sp140 = 1;
    sp144 = temp_r8_2;
    sp148 = temp_r4_3;
    sp270 = 1;
    sp274 = temp_r8_2;
    sp278 = temp_r4_3;
    sp134 = 1;
    sp138 = temp_r9;
    sp13C = (s32)temp_r3_3;
    sp27C = 1;
    sp280 = temp_r9;
    sp284 = (s32)temp_r3_3;
    sp128 = 1;
    sp12C = temp_r10_2;
    sp130 = temp_r0_4;
    sp288 = 1;
    sp28C = temp_r10_2;
    sp290 = temp_r0_4;
    if ((s32)temp_r30 != 0) {
        var_r4_2 = sEmptyText;
    } else {
        var_r4_2 = p + 0x8B;
    }
    sp124 = var_r4_2;
    sp11C = 1;
    sp120 = &lbl_80559F54;
    sp294 = 1;
    sp298 = &lbl_80559F54;
    sp29C = var_r4_2;
    if ((s32)temp_r30 != 0) {
        var_r3 = sEmptyText;
    } else {
        var_r3 = getLocalizedText(hiScoreTargetStrings + 0x898);
    }
    temp_r0_5 = hiScoreTargetStrings + 0x8B0;
    sp118 = var_r3;
    temp_r10_3 = hiScoreTargetStrings + 0x8BC;
    sp2A8 = var_r3;
    temp_r9_2 = (s32)(p + 0x95);
    temp_r12 = hiScoreTargetStrings + 0x8CC;
    sp114 = temp_r0_5;
    temp_r8_3 = (s32)(p + 0x149);
    temp_r28 = hiScoreTargetStrings + 0x8DC;
    sp2A4 = temp_r0_5;
    temp_r7_2 = (s32)(p + 0xA9);
    temp_r27 = hiScoreTargetStrings + 0x8EC;
    sp110 = 1;
    temp_r6_4 = (s32)(p + 0x15D);
    temp_r26 = hiScoreTargetStrings + 0x8FC;
    sp2A0 = 1;
    temp_r5_7 = (s32)(p + 0xBD);
    temp_r25 = hiScoreTargetStrings + 0x90C;
    sp104 = 1;
    temp_r4_4 = (s32)(p + 0x171);
    temp_r24 = hiScoreTargetStrings + 0x91C;
    sp108 = temp_r10_3;
    temp_r3_4 = (s32)(p + 0xD1);
    temp_r23 = hiScoreTargetStrings + 0x92C;
    sp10C = temp_r9_2;
    temp_r0_6 = (s32)(p + 0x185);
    sp2AC = 1;
    sp2B0 = temp_r10_3;
    sp2B4 = temp_r9_2;
    spF8 = 1;
    spFC = temp_r12;
    sp100 = temp_r8_3;
    sp2B8 = 1;
    sp2BC = temp_r12;
    sp2C0 = temp_r8_3;
    spEC = 1;
    spF0 = temp_r28;
    spF4 = temp_r7_2;
    sp2C4 = 1;
    sp2C8 = temp_r28;
    sp2CC = temp_r7_2;
    spE0 = 1;
    spE4 = temp_r27;
    spE8 = temp_r6_4;
    sp2D0 = 1;
    sp2D4 = temp_r27;
    sp2D8 = temp_r6_4;
    spD4 = 1;
    spD8 = temp_r26;
    spDC = temp_r5_7;
    sp2DC = 1;
    sp2E0 = temp_r26;
    sp2E4 = temp_r5_7;
    spC8 = 1;
    spCC = temp_r25;
    spD0 = temp_r4_4;
    sp2E8 = 1;
    sp2EC = temp_r25;
    sp2F0 = temp_r4_4;
    spBC = 1;
    spC0 = temp_r24;
    spC4 = temp_r3_4;
    sp2F4 = 1;
    sp2F8 = temp_r24;
    sp2FC = temp_r3_4;
    spB0 = 1;
    spB4 = temp_r23;
    spB8 = temp_r0_6;
    temp_r12_2 = hiScoreTargetStrings + 0x93C;
    sp304 = temp_r23;
    temp_r9_3 = (s32)(p + 0xE5);
    sp308 = temp_r0_6;
    temp_r23_2 = hiScoreTargetStrings + 0x94C;
    temp_r8_4 = (s32)(p + 0x199);
    spA8 = temp_r12_2;
    temp_r24_2 = hiScoreTargetStrings + 0x95C;
    temp_r7_3 = (s32)(p + 0xF9);
    sp310 = temp_r12_2;
    temp_r25_2 = hiScoreTargetStrings + 0x96C;
    temp_r6_5 = (s32)(p + 0x1AD);
    sp300 = 1;
    temp_r26_2 = hiScoreTargetStrings + 0x97C;
    temp_r5_8 = (s32)(p + 0x10D);
    spA4 = 1;
    temp_r27_2 = hiScoreTargetStrings + 0x98C;
    temp_r4_5 = (s32)(p + 0x1C1);
    spAC = temp_r9_3;
    temp_r28_2 = hiScoreTargetStrings + 0x99C;
    temp_r3_5 = (s32)(p + 0x121);
    sp30C = 1;
    temp_r12_3 = hiScoreTargetStrings + 0x9AC;
    temp_r0_7 = (s32)(p + 0x1D5);
    sp314 = temp_r9_3;
    sp98 = 1;
    sp9C = temp_r23_2;
    spA0 = temp_r8_4;
    sp318 = 1;
    sp31C = temp_r23_2;
    sp320 = temp_r8_4;
    sp8C = 1;
    sp90 = temp_r24_2;
    sp94 = temp_r7_3;
    sp324 = 1;
    sp328 = temp_r24_2;
    sp32C = temp_r7_3;
    sp80 = 1;
    sp84 = temp_r25_2;
    sp88 = temp_r6_5;
    sp330 = 1;
    sp334 = temp_r25_2;
    sp338 = temp_r6_5;
    sp74 = 1;
    sp78 = temp_r26_2;
    sp7C = temp_r5_8;
    sp33C = 1;
    sp340 = temp_r26_2;
    sp344 = temp_r5_8;
    sp68 = 1;
    sp6C = temp_r27_2;
    sp70 = temp_r4_5;
    sp348 = 1;
    sp34C = temp_r27_2;
    sp350 = temp_r4_5;
    sp5C = 1;
    sp60 = temp_r28_2;
    sp64 = temp_r3_5;
    sp354 = 1;
    sp358 = temp_r28_2;
    sp35C = temp_r3_5;
    sp50 = 1;
    sp54 = temp_r12_3;
    sp58 = temp_r0_7;
    sp360 = 1;
    sp364 = temp_r12_3;
    sp368 = temp_r0_7;
    temp_r0_8 = hiScoreTargetStrings + 0x9BC;
    sp44 = 1;
    temp_r6_6 = p + 0x135;
    temp_r7_4 = hiScoreTargetStrings + 0x9CC;
    sp48 = temp_r0_8;
    temp_r5_9 = p + 0x1E9;
    temp_r8_5 = hiScoreTargetStrings + 0x9DC;
    sp370 = temp_r0_8;
    temp_r4_6 = (s32)(p + 0x225);
    temp_r9_4 = hiScoreTargetStrings + 0x9F0;
    sp4C = (s32)temp_r6_6;
    temp_r3_6 = p + 0x1FD;
    sp36C = 1;
    sp374 = (s32)temp_r6_6;
    var_r10 = hiScoreTargetStrings + 0xA24;
    sp38 = 1;
    sp3C = temp_r7_4;
    sp40 = (s32)temp_r5_9;
    sp378 = 1;
    sp37C = temp_r7_4;
    sp380 = (s32)temp_r5_9;
    sp2C = 1;
    sp30 = temp_r8_5;
    sp34 = temp_r4_6;
    sp384 = 1;
    sp388 = temp_r8_5;
    sp38C = temp_r4_6;
    sp20 = 1;
    sp24 = temp_r9_4;
    sp28 = (s32)temp_r3_6;
    sp390 = 1;
    sp394 = temp_r9_4;
    sp398 = (s32)temp_r3_6;
    sp14 = 4;
    sp18 = hiScoreTargetStrings + 0xA04;
    if ((s32)temp_r30 != 0) {
        var_r10 = hiScoreTargetStrings + 0xA14;
    }
    temp_r11 = hiScoreTargetStrings + 0xA30;
    temp_r6_7 = p + 0x23C;
    sp1C = var_r10;
    var_r23 = p + 0x2C;
    var_r5 = &lbl_80559F64;
    sp39C = sp14;
    var_r12 = 0x14;
    sp3A0 = sp18;
    sp3A4 = var_r10;
    sp8 = 2;
    spC = temp_r11;
    sp10 = (s32)temp_r6_7;
    sp3A8 = 2;
    sp3AC = temp_r11;
    sp3B0 = (s32)temp_r6_7;
    sp3B4 = lbl_802FAA40[0];
    sp3B8 = lbl_802FAA40[1];
    sp3BC = lbl_802FAA40[2];
    while ((s8)(*var_r23++ = *var_r5++) != 0) {
        if (--var_r12 <= 0) { var_r23[-1] = 0; break; }
    }
    var_r6_5 = p + 0x40;
    var_r4_3 = &lbl_80559F68;
    var_r5_2 = 5;
    while ((s8)(*var_r6_5++ = *var_r4_3++) != 0) {
        if (--var_r5_2 <= 0) { var_r6_5[-1] = 0; break; }
    }
    var_r6_6 = p + 0x45;
    var_r4_4 = &lbl_80559F6C;
    var_r5_3 = 0x14;
    while ((s8)(*var_r6_6++ = *var_r4_4++) != 0) {
        if (--var_r5_3 <= 0) { var_r6_6[-1] = 0; break; }
    }
    var_r6_7 = p + 0x59;
    var_r4_5 = &lbl_80559F70;
    var_r5_4 = 0x14;
    while ((s8)(*var_r6_7++ = *var_r4_5++) != 0) {
        if (--var_r5_4 <= 0) { var_r6_7[-1] = 0; break; }
    }
    var_r6_8 = p + 0x6D;
    var_r4_6 = &lbl_80559F74;
    var_r5_5 = 0x14;
    while ((s8)(*var_r6_8++ = *var_r4_6++) != 0) {
        if (--var_r5_5 <= 0) { var_r6_8[-1] = 0; break; }
    }
    var_r3_2 = __AXGetStackHead(3);
    var_r6_9 = p + 0x81;
    var_r5_6 = 0xA;
    while ((s8)(*var_r6_9++ = *var_r3_2++) != 0) {
        if (--var_r5_6 <= 0) { var_r6_9[-1] = 0; break; }
    }
    var_r3_3 = __AXGetStackHead(2);
    var_r6_10 = p + 0x8B;
    var_r5_7 = 0xA;
    while ((s8)(*var_r6_10++ = *var_r3_3++) != 0) {
        if (--var_r5_7 <= 0) { var_r6_10[-1] = 0; break; }
    }
    var_r4_7 = hiScoreTargetStrings + 0xA44;
    var_r6_11 = p + 0x1FD;
    var_r5_8 = 0x28;
    while ((s8)(*var_r6_11++ = *var_r4_7++) != 0) {
        if (--var_r5_8 <= 0) { var_r6_11[-1] = 0; break; }
    }
    var_ctr_2 = 9;
    var_r8 = p + 0x95;
    var_r9 = p + 0x149;
    do {
        var_r7_4 = var_r8;
        var_r5_9 = hiScoreTargetStrings + 0xA50;
        var_r6_12 = 0x14;
        while ((s8)(*var_r7_4++ = *var_r5_9++) != 0) {
            if (--var_r6_12 <= 0) { var_r7_4[-1] = 0; break; }
        }
        var_r7_5 = var_r9;
        var_r5_10 = &lbl_80559F78;
        var_r6_13 = 0x14;
        while ((s8)(*var_r7_5++ = *var_r5_10++) != 0) {
            if (--var_r6_13 <= 0) { var_r7_5[-1] = 0; break; }
        }
        var_r8 += 0x14;
        var_r9 += 0x14;
        var_ctr_2 -= 1;
    } while (var_ctr_2 != 0);
    *(s32 *)(p + 0x23C) = (s32)getDifficultySceneType() + 1;
    *(s32 *)(p + 0x1C) = addAnimByName(*(s32 *)(p + 8), hiScoreTargetStrings + 0xA60, &sp1E0);
    *(s32 *)(p + 0x10) = (s32)createSoundObject(hiScoreTargetStrings + 0xA74, 1);
    *(s32 *)(p + 0x14) = (s32)createSoundObject(hiScoreTargetStrings + 0xA84, 1);
    *(s32 *)(p + 0x18) = (s32)createSoundObject(hiScoreTargetStrings + 0xA9C, 1);
}

#pragma scheduling 603
#pragma cplusplus on
extern "C" void fn_8014FB7C(void *arg0) {
    class VObj {
    public:
        virtual void d0(s32);
    };
    VObj *p;
    u8 *obj = (u8 *)arg0;
    s32 i;
    p = *(VObj **)(obj + 0x9D8);
    if (p != 0) {
        if (p != 0) p->d0(1);
        *(VObj **)(obj + 0x9D8) = 0;
    }
    for (i = 1; i >= 0; --i, obj -= 0x240) {
        u8 *sub = obj + 0x240;
        if (*(void **)(sub + 0x45C) != 0) {
            destroyEntrySetHolder((void **)*(void **)(sub + 0x45C), 1);
            *(s32 *)(sub + 0x45C) = 0;
        }
        p = *(VObj **)(sub + 0x464);
        if (p != 0) {
            if (p != 0) p->d0(1);
            *(VObj **)(sub + 0x464) = 0;
        }
        p = *(VObj **)(sub + 0x468);
        if (p != 0) {
            if (p != 0) p->d0(1);
            *(VObj **)(sub + 0x468) = 0;
        }
        p = *(VObj **)(sub + 0x46C);
        if (p != 0) {
            if (p != 0) p->d0(1);
            *(VObj **)(sub + 0x46C) = 0;
        }
    }
}
extern "C" f32 sBonusScoreValue;
extern "C" f32 kBonusScoreDefault, kBonusScoreScale, kBonusScoreEvalDefault;
extern "C" s32 sBound0Key;
extern "C" void *sTriggerTag;
extern "C" void *sBoundKeyFormat;
extern "C" f32 sLoggedEvalValue;
extern "C" void getResourceValue(void **, void *, void *);
extern "C" void clearAndFreeObject(void **, s32);
extern "C" void *getDifficultySceneType(void);
extern "C" void *findDifficultyByName(void);
extern "C" f32 queryGroundHeight(f32, f32);
extern "C" f64 mslSqrt(void);
extern "C" int sprintf(void *, void *, s32);
#pragma push
#pragma processor 750
extern "C" void loadTriggerAndPuddleData(s32 course) {
    /* Evaluate the course "info" parameters (bonus score value, logged value), then build
     * "trigger" objects from the scene's value file - entries whose type key matches the
     * current scene type, falling back to the stage props' bound entries - and "puddle"
     * objects (centroid, radius and ground height of bound0..N) into the course struct. */
    class ExprEval { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual f32 eval(void *, f32); };
    class StageProps { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void *lookup(void *, void *); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void *get(s32); };
    class ValueFile { public: virtual void d0(); virtual void *get(s32); };
    class ValueEntry { public: virtual void d0(); virtual s32 has(void *); virtual void d2(); virtual void next(void *); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual Vec2 value(void *); };
    void *infoValue;
    Vec2 boundPoint;
    Vec puddlePos;
    u8 boundKey[32];
    Vec2 boundPts[32];
    s32 boundCount;
    void *triggerFile;
    s32 boundFileIdx;
    void *triggerEntry;
    void *stageProps;
    void *boundEntry;
    s32 triggerIdx;
    void *fallbackEntry;
    void *boundFile;
    s32 currentType;
    s32 fallbackIdx;
    u8 *strings;
    s32 countCopy;
    f32 maxDistSq;
    sBonusScoreValue = kBonusScoreDefault;
    strings = hiScoreTargetStrings;
    getResourceValue(&infoValue, strings + 0xAB0, &sInfoKey);
    {
        ExprEval *eval = (ExprEval *)infoValue;
        if (eval != 0) {
            sBonusScoreValue = kBonusScoreScale * eval->eval(strings + 0xABC, kBonusScoreEvalDefault);
            {
                sLoggedEvalValue = eval->eval(strings + 0xACC, 1.0f);
                Abend_Log(strings + 0xADC, sLoggedEvalValue);
            }
        }
    }
    clearAndFreeObject(&infoValue, -1);
    triggerFile = getQuietValueFile((const char *)((StageProps *)(*(void **)((u8 *)getContestSlotEntry(*getRaceStateBlock()) + 0x20)))->lookup(strings + 0xAFC, strings + 0xB0C));
    bool found;
    if (triggerFile != 0) {
        triggerIdx = 0;
        while ((triggerEntry = ((ValueFile *)triggerFile)->get(triggerIdx)) != 0) {
            currentType = (s32)getDifficultySceneType();
            s32 entryType;
            if (((ValueEntry *)triggerEntry)->has(strings + 0xA30) != 0) {
                ((ValueEntry *)triggerEntry)->next(strings + 0xA30);
                entryType = (s32)findDifficultyByName();
            } else entryType = currentType;
            if (entryType == currentType) {
                s32 triggerVal;
                void *alloc = (void *)operatorNew(0xD4, &sTriggerTag);
                if (alloc != 0) alloc = fn_8015011C(alloc, triggerEntry);
                triggerVal = (s32)alloc;
                appendIntValue((void *)(course + 0x14), &triggerVal);
            }
            triggerIdx++;
        }
        releaseValueFile(triggerFile);
        found = true;
    } else {
        found = false;
    }
    if (!found) {
        stageProps = *(void **)((u8 *)getContestSlotEntry(*getRaceStateBlock()) + 0x20);
        fallbackIdx = 0;
        while ((fallbackEntry = ((StageProps *)stageProps)->get(fallbackIdx)) != 0) {
            if (((ValueEntry *)fallbackEntry)->has(&sBound0Key) != 0) {
                s32 fallbackVal;
                void *alloc = (void *)operatorNew(0xD4, &sTriggerTag);
                if (alloc != 0) alloc = fn_8015011C(alloc, fallbackEntry);
                fallbackVal = (s32)alloc;
                appendIntValue((void *)(course + 0x14), &fallbackVal);
            }
            fallbackIdx++;
        }
    }
    boundFile = getQuietValueFile((const char *)(strings + 0xB1C));
    if (boundFile != 0) {
        boundFileIdx = 0;
        while (((boundEntry = ((ValueFile *)boundFile)->get(boundFileIdx)) != 0)) {
            Vec2 sum;
            sum.x = 0.0f;
            sum.y = 0.0f;
            {
                boundCount = 0;
                Vec2 *dst = boundPts;
                while (1) {
                    ((int (*)(void *, void *, ...))sprintf)(boundKey, &sBoundKeyFormat, boundCount);
                    if (((ValueEntry *)boundEntry)->has(boundKey) == 0) break;
                    boundPoint = ((ValueEntry *)boundEntry)->value(boundKey);
                    dst->x = boundPoint.x;
                    dst->y = boundPoint.y;
                    sum.x += dst->x;
                    sum.y += dst->y;
                    dst++;
                    boundCount++;
                }
                countCopy = boundCount;
                {
                    Vec2 *p = boundPts;
                    sum.x = sum.x * (1.0f / (f32)boundCount);
                    sum.y = sum.y * (1.0f / (f32)boundCount);
                    f32 maxSq = 0.0f;
                    s32 k;
                    for (k = 0; k < boundCount; k++, p++) {
                        Vec2 diff;
                        f32 dy = p->y - sum.y;
                        f32 dx = p->x - sum.x;
                        diff.y = dy;
                        diff.x = dx;
                        f32 dist = diff.x * diff.x + diff.y * diff.y;
                        maxSq = (maxSq > dist) ? maxSq : dist;
                    }
                    maxDistSq = maxSq;
                }
            }
            {
                f32 z;
                f32 rad = (f32)((f64 (*)(f64))mslSqrt)(maxDistSq);
                z = sum.y;
                puddlePos.y = queryGroundHeight(sum.x, z);
                puddlePos.x = sum.x;
                puddlePos.z = z;
                void *alloc = (void *)operatorNew(0x14, &sPuddleTag);
                if (alloc != 0) {
                    ((f32 *)alloc)[0] = puddlePos.x;
                    ((f32 *)alloc)[1] = puddlePos.y;
                    ((f32 *)alloc)[2] = puddlePos.z;
                    *(f32 *)((u8 *)alloc + 12) = rad;
                    *((u8 *)alloc + 16) = 1;
                }
                {
                    s32 cnt = *(s32 *)(course + 0x224);
                    s32 *arr = *(s32 **)(course + 0x220);
                    *(s32 *)(course + 0x224) = cnt + 1;
                    arr[cnt] = (s32)alloc;
                }
            }
            boundFileIdx++;
        }
        releaseValueFile(boundFile);
    }
}

extern unsigned long sMoveNameString;
extern unsigned long sResizeMenuLabel;
extern s32 getGameFlowState(void);
extern f32 getGlobalTimeScale(void);
extern f32 sOneScale;
extern f32 sTimerStep;
extern f32 lbl_80561654, lbl_80561658, sOnePointTwoFive, lbl_80561660, lbl_80561664;
extern f32 lbl_80561668, lbl_8056166C, lbl_80561670, lbl_80561674, lbl_80561678, lbl_8056167C;
extern f32 lbl_80559EB8;
extern void fn_801683F4(void *, s32);
extern f32 floorFloat(f32);
extern s32 roundHalfAwayFromZero(f32);
extern void invalidateWidget(void *);
extern u8 hiScoreTargetStrings[];
extern u8 lbl_8032E1E4[];
extern u8 lbl_8032E1D8[];
extern u8 lbl_8032E1CC[];
extern u8 lbl_80559FB8[];
#pragma cplusplus on
class Obj80155AF0 {
public:
    virtual void d0();
    virtual void *get();
    virtual void d2();
    virtual int check(const void *);
    virtual void *values();
};
#pragma cplusplus off
#pragma cplusplus on
class Dummy_DC08 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); };
#pragma cplusplus off
