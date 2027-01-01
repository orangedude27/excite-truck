#include <revolution/GX.h>
#include <revolution/OS.h>
#include <revolution/SC.h>
#include <revolution/VI.h>
#include <revolution/VI/vi.h>
#include <revolution/VI/vihardware.h>
#include <revolution/IPC/ipcHardware.h>

#define __VIRegs VI_HW_REGS

extern u32 OS_BUS_CLOCK_SPEED;

// --- .sdata (0x80558F98 - 0x80558FD8) ---
static const char *lbl_80558F98 = "<< RVL_SDK - VI 	release build: Sep 26 2006 17:27:57 (0x4200_60422) >>";
static u32 lbl_80558F9C = 999;
static u32 lbl_80558FA0 = 999;
static u32 lbl_80558FA4 = 1;
static u32 lbl_80558FA8 = 1;
char lbl_80558FAC[] = "vi.c";
static u32 lbl_80558FB8[2] __attribute__((aligned(8))) = { 1, 0 };
static u8 lbl_80558FC0 = 0xFF;
static u8 lbl_80558FC1 = 0xFF;
static u8 lbl_80558FC2 = 0xFF;
static u8 lbl_80558FC3 = 0xFF;
static u8 lbl_80558FC4 = 0xFF;
static u8 lbl_80558FC5 = 0xFF;
static u8 lbl_80558FC6 = 0xFF;
static u8 lbl_80558FC7 = 0xFF;
static u8 lbl_80558FC8 = 0xFF;
static u8 lbl_80558FC9 = 0xFF;
static u8 lbl_80558FCA = 0xFF;
static u32 lbl_80558FCC = 0xFF;
static u8 lbl_80558FD0[8] = { 0xFF };

// VBI signalling bytes the SDK keeps a copy of, and pushes to the GPU over I2C
// (slave 0xE0) from the retrace interrupt when their bit in the pending-write
// mask lbl_8055DBE0 is set: CGMS (packet 5), WSS (packet 8), closed caption
// (packet 0x7A).
#define CGMS_W lbl_80558FC0 // CGMS widescreen system, 2 bits
#define CGMS_B lbl_80558FC1 // CGMS broadcast flag, 4 bits
#define CGMS_O lbl_80558FC2 // CGMS content source/type, 8 bits
#define WSS_P lbl_80558FC3  // WSS picture format
#define WSS_A lbl_80558FC4  // WSS active format
#define WSS_S lbl_80558FC5  // WSS 35mm letterbox
#define WSS_C lbl_80558FC6  // WSS colour format
#define CC0 lbl_80558FC7    // closed caption bytes 0-3, 7 bits each
#define CC1 lbl_80558FC8
#define CC2 lbl_80558FC9
#define CC3 lbl_80558FCA

#define viI2cSdaNonInverted (lbl_80558FB8[0])

// Size of one gamma-correction table in lbl_80311B50; lbl_8055DBE8 selects which table.
#define GAMMA_TABLE_STRIDE 0x22

// Forward declarations
typedef struct VITiming VITiming;
typedef struct SomeVIStruct SomeVIStruct;
s32 viShutdownCallback(s32 final, s32 event);
extern u8 lbl_80311B50[];

// --- .sbss (0x8055DB38 - 0x8055DBF8) ---
BOOL lbl_8055DB38;
u32 lbl_8055DB3C;
u32 lbl_8055DB40;
volatile u32 lbl_8055DB44;
u32 lbl_8055DB48;
u32 lbl_8055DB4C;
volatile u32 lbl_8055DB50;
volatile u32 lbl_8055DB54;
VIPositionCallback lbl_8055DB58;
s16 lbl_8055DB5C;
s16 lbl_8055DB5E;
u32 lbl_8055DB60;
u32 lbl_8055DB64;
volatile u64 lbl_8055DB68;
u32 lbl_8055DB70;
u32 lbl_8055DB74;
volatile u64 lbl_8055DB78;
u32 lbl_8055DB80;
u32 lbl_8055DB84;
u32 lbl_8055DB88;
u32 lbl_8055DB8C;
u32 lbl_8055DB90;
u32 curFrameBuffer;
u32 flushedFrameBuffer;
static u32 CurrTvMode;
VITiming *CurrTiming;
u32 lbl_8055DBA4;
VIRetraceCallback lbl_8055DBA8;
VIRetraceCallback sVIPreRetraceCallback;
OSThreadQueue lbl_8055DBB0;
u32 sRetraceValidFlag;
u32 lbl_8055DBBC;
volatile u32 lbl_8055DBC0;
volatile u32 lbl_8055DBC4;
volatile u32 lbl_8055DBC8;
u32 lbl_8055DBCC;
volatile u32 lbl_8055DBD0;
u32 lbl_8055DBD4;
u32 lbl_8055DBD8;
u32 lbl_8055DBDC;
volatile u32 lbl_8055DBE0;
u32 lbl_8055DBE4;
s32 lbl_8055DBE8;
u32 lbl_8055DBEC;
u32 viEncoderSignalMode;
u32 gap_10_8055DBF4_sbss;

#define changed lbl_8055DB68
#define shdwChanged lbl_8055DB78
#define displayOffsetH lbl_8055DB5C
#define displayOffsetV lbl_8055DB5E
#define PreCB sVIPreRetraceCallback
#define PostCB lbl_8055DBA8
#define retraceQueue lbl_8055DBB0
#define retraceCount lbl_8055DBD0
#define FBSet lbl_8055DB80

typedef struct {
    u8 bytes[2];
} __attribute__((packed)) u16_bytes;

struct VITiming {
    u8 equ;
    u16 acv;
    u16 prbOdd;
    u16 prbEven;
    u16 psbOdd;
    u16 psbEven;
    u8 bs1;
    u8 bs2;
    u8 bs3;
    u8 bs4;
    u16 be1;
    u16 be2;
    u16 be3;
    u16 be4;
    u16 nhlines;
    u16 hlw;
    u8 hbe640;
    u8 hce;
    u8 hcs;
    u8 hsy;
    u16 hbs640;
    u8 hbeCCIR656;
    u8 pad;
    u16 hbsCCIR656;
};

struct SomeVIStruct {
    u16 DispPosX;
    u16 DispPosY;
    u16 DispSizeX;
    u16 DispSizeY;
    u16 AdjustedDispPosX;
    u16 AdjustedDispPosY;
    u16 AdjustedDispSizeY;
    u16 AdjustedPanPosY;
    u16 AdjustedPanSizeY;
    u16 FBSizeX;
    u16 FBSizeY;
    u16 PanPosX;
    u16 PanPosY;
    u16 PanSizeX;
    u16 PanSizeY;
    VIXFBMode FBMode;
    u32 nonInter;
    u32 tv;
    u8 wordPerLine;
    u8 std;
    u8 wpl;
    u32 bufAddr;
    u32 tfbb;
    u32 bfbb;
    u8 xof;
    BOOL black;
    BOOL threeD;
    u32 rbufAddr;
    u32 rtfbb;
    u32 rbfbb;
    VITiming *timing;
};

// --- .bss (0x8038F320 - 0x8038F4C0) ---
static u16 regs[60];
static SomeVIStruct lbl_8038F398;
#define HorVer lbl_8038F398
static s32 lbl_8038F3F0[10];
static u16 shdwRegs[60];
static u8 lbl_8038F490[0x30];

#define MARK_CHANGED(index) (changed |= (u64)1 << (63 - (index)))

#define SET_REG_FIELD(line, reg, size, shift, val) \
    ((reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | ((u32)(val) << (shift)))

static inline VITVFormat VIGetTvFormatInline(void)
{
    BOOL enabled;
    u32 format;

    enabled = OSDisableInterrupts();
    format = CurrTvMode;
    switch (format) {
    case 0:
    case 3:
    case 6:
    case 7:
        format = 0;
        break;
    case 1:
    case 4:
        format = 1;
        break;
    case 2:
    case 5:
        break;
    }

    OSRestoreInterrupts(enabled);
    return (VITVFormat)format;
}

static VITiming timing[11] =
{
    { 6, 240, 24, 25, 3, 2, 12, 13, 12, 13, 520, 519, 520, 519, 525, 429, 64, 71, 105, 162, 373, 122, 0, 412 },
    { 6, 240, 24, 24, 4, 4, 12, 12, 12, 12, 520, 520, 520, 520, 526, 429, 64, 71, 105, 162, 373, 122, 0, 412 },
    { 5, 287, 35, 36, 1, 0, 13, 12, 11, 10, 619, 618, 617, 620, 625, 432, 64, 75, 106, 172, 380, 133, 0, 420 },
    { 5, 287, 33, 33, 2, 2, 13, 11, 13, 11, 619, 621, 619, 621, 624, 432, 64, 75, 106, 172, 380, 133, 0, 420 },
    { 6, 240, 24, 25, 3, 2, 16, 15, 14, 13, 518, 517, 516, 519, 525, 429, 64, 78, 112, 162, 373, 122, 0, 412 },
    { 6, 240, 24, 24, 4, 4, 16, 14, 16, 14, 518, 520, 518, 520, 526, 429, 64, 78, 112, 162, 373, 122, 0, 412 },
    { 12, 480, 48, 48, 6, 6, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 162, 373, 122, 0, 412 },
    { 12, 480, 44, 44, 10, 10, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 168, 379, 122, 0, 412 },
    { 6, 241, 24, 25, 1, 0, 12, 13, 12, 13, 520, 519, 520, 519, 525, 429, 64, 71, 105, 159, 370, 122, 0, 412 },
    { 12, 480, 48, 48, 6, 6, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 180, 391, 122, 0, 412 },
    { 10, 576, 62, 62, 6, 6, 20, 20, 20, 20, 1240, 1240, 1240, 1240, 1250, 432, 64, 75, 106, 172, 380, 122, 0, 412 },
};
#define lbl_80311738 timing
static u16 taps[25] = {
    0x01F0, 0x01DC,
    0x01AE, 0x0174,
    0x0129, 0x00DB,
    0x008E, 0x0046,
    0x000C, 0x00E2,
    0x00CB, 0x00C0,
    0x00C4, 0x00CF,
    0x00DE, 0x00EC,
    0x00FC, 0x0008,
    0x000F, 0x0013,
    0x0013, 0x000F,
    0x000C, 0x0008,
    0x0001
};

static u32 getCurrentFieldEvenOdd(void);
void viSetEncoderMode3(void);

static inline u32 getEncoderType(void)
{
    return 1;
}

static inline s32 cntlzd(u64 bit)
{
    u32 hi;
    u32 lo;
    s32 value;

    hi = bit >> 32;
    lo = bit & 0xFFFFFFFF;
    value = __cntlzw(hi);
    if (value < 32) {
        return value;
    }
    return __cntlzw(lo) + 32;
}

static inline VITiming *getTiming(VITVMode mode)
{
    switch (mode) {
    case VI_TVMODE_NTSC_INT:  return &timing[0];
    case VI_TVMODE_NTSC_DS:   return &timing[1];
    case VI_TVMODE_PAL_INT:   return &timing[2];
    case VI_TVMODE_PAL_DS:    return &timing[3];
    case VI_TVMODE_MPAL_INT:  return &timing[4];
    case VI_TVMODE_MPAL_DS:   return &timing[5];
    case VI_TVMODE_NTSC_PROG: return &timing[6];
    default: return NULL;
    }
}

/* VI shutdown callback: handle shutdown/power-off events, resetting VI state for reset transitions. */
/* VI shutdown callback (priority 127): on reset-type events 1-3 it reprograms the AVE encoder to signal mode 3; acknowledges every event and returns final otherwise. */ /* OSShutdown callback: for non-final events 1-3 reprograms the AVE encoder to signal mode 3, otherwise just acknowledges (unknown events return 0) */ s32 viShutdownCallback(s32 final, s32 event)
{
    if (final == 0) {
        switch (event) {
        case 1:
        case 2:
        case 3:
            viSetEncoderMode3();
            return 1;
        case 0:
        case 4:
        case 5:
        case 6:
            return 1;
        }
    } else {
        return 1;
    }
    return final;
}

static OSShutdownFunctionInfo lbl_80311910 = {
    (OSShutdownFunction)viShutdownCallback,
    127,
    NULL,
    NULL
};

void OSClearContext(OSContext* ctx);
void OSSetCurrentContext(OSContext* ctx);
void OSWakeupThread(OSThreadQueue*);
void SIRefreshSamplingRate(void);
s32 __OSSetVIForceDimming(u32, u32, u32);
void __VIDisplayPositionToXY(s32, s32, s16*, s16*);
void __VISetCGMS(void);
void __VISetClosedCaption(void);
void __VISetMacrovision(void);
void __VISetRGBOverDrive(void);
void __VISetTrapFilter(void);
void __VISetWSS(void);
void __VISetYUVSEL(u8);
u64 shiftLeft64(u32, u32, s32, void*);
void fn_80039CD8(void*, u32);
void fn_80039CE0(void);
void fn_8005BAEC(u8);
void fn_8005CB70(void);

extern u8 lbl_8037B5B0[0x30];

static inline void __getCurrentDisplayPosition(u32 *hct, u32 *vct)
{
    u32 hcount;
    u32 vcount0;
    u32 vcount;

    vcount = __VIRegs[22] & 0x7FF;
    do {
        vcount0 = vcount;
        hcount = __VIRegs[23] & 0x7FF;
        vcount = __VIRegs[22] & 0x7FF;
    } while (vcount0 != vcount);
    *hct = hcount;
    *vct = vcount;
}

static inline u32 __getCurrentHalfLine(void)
{
    u32 hcount;
    u32 vcount;
    __getCurrentDisplayPosition(&hcount, &vcount);
    return ((vcount - 1) * 2) + ((hcount - 1) / CurrTiming->hlw);
}

static inline u32 __getCurrentFieldEvenOdd(void)
{
    u32 halfLine = __getCurrentHalfLine();
    u32 nhlines = CurrTiming->nhlines;
    u32 field = (halfLine < nhlines);
    return field;
}

static inline BOOL __setRegs(void)
{
    s32 regIndex;
    u64 mask;

    if (lbl_8055DB70 != 1U) {
        goto apply;
    }
    {
        u32 field = __getCurrentFieldEvenOdd();
        if (field != 0) {
        apply:
            while (lbl_8055DB78 != 0) {
                regIndex = cntlzd(lbl_8055DB78);
                __VIRegs[regIndex] = regs[regIndex];
                mask = (u64)1 << (63 - regIndex);
                lbl_8055DB78 &= ~mask;
            }

            lbl_8055DB70 = 0U;
            CurrTiming = HorVer.timing;
            CurrTvMode = HorVer.tv;
            curFrameBuffer = flushedFrameBuffer;
            return TRUE;
        }
    }

    return FALSE;
}

void __VIRetraceHandler(s16 intr, OSContext *context)
{
  // VI retrace interrupt: runs pre-retrace callback, wakes the retrace thread, re-applies pending VI signal settings and manages idle dimming / DVD spin-down.
  OSContext exceptionContext;
  BOOL intrState;
  s16 posX;
  s16 posY;
  s32 *pCounters;
  s32 signalBit;
  s32 temp_r4;
  s32 i;
  s32 var_r4_3;
  s32 var_r6;
  s32 var_r6_2;
  u16 readVal;
  u16 temp_r3_2;
  u16 temp_r3_3;
  u16 temp_r3_4;
  u16 temp_r3_5;
  u32 temp_r26_2;
  u32 temp_r5;
  u32 temp_r6;
  u32 temp_r6_2;
  u32 var_r29;
  u32 var_r4;
  u32 var_r4_2;
  u32 var_r7;
  var_r6 = 0;
  readVal = __VIRegs[24];
  if (readVal & 0x8000)
  {
    __VIRegs[24] = readVal & 0x7FFF;
    var_r6 |= 1;
  }
  temp_r3_2 = __VIRegs[26];
  if (temp_r3_2 & 0x8000)
  {
    __VIRegs[26] = temp_r3_2 & 0x7FFF;
    var_r6 |= 2;
  }
  temp_r3_3 = __VIRegs[28];
  if (temp_r3_3 & 0x8000)
  {
    __VIRegs[28] = temp_r3_3 & 0x7FFF;
    var_r6 |= 4;
  }
  temp_r3_4 = __VIRegs[30];
  if (temp_r3_4 & 0x8000)
  {
    __VIRegs[30] = temp_r3_4 & 0x7FFF;
    var_r6 |= 8;
  }
  (void)__VIRegs[30];
  if ((var_r6 & 4) || (var_r6 & 8))
  {
    // Pan/size changed: report the new display position to the position callback.
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (lbl_8055DB58 != NULL)
    {
      var_r4 = (*((volatile u16 *) 0xCC00202C)) & 0x7FF;
      do
      {
        readVal = (*((volatile u16 *) 0xCC00202E)) & 0x7FF;
        temp_r6 = var_r4;
        var_r4 = (*((volatile u16 *) 0xCC00202C)) & 0x7FF;
      }
      while (temp_r6 != var_r4);
      __VIDisplayPositionToXY(readVal, var_r4, &posX, &posY);
      lbl_8055DB58(posX, posY);
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
    return;
  }
  temp_r4 = lbl_8055DBD0;
  lbl_8055DBD0 = temp_r4 + 1;
  OSClearContext(&exceptionContext);
  OSSetCurrentContext(&exceptionContext);
  if (sVIPreRetraceCallback != NULL)
  {
    sVIPreRetraceCallback(lbl_8055DBD0);
  }
  if (((s32) lbl_8055DB40) != 0)
  {
    var_r4_2 = (*((volatile u16 *) 0xCC00202C)) & 0x7FF;
    do
    {
      (void)*((volatile u16 *) 0xCC00202E);
      var_r7 = var_r4_2;
      var_r4_2 = (*((volatile u16 *) 0xCC00202C)) & 0x7FF;
    }
    while (var_r7 != var_r4_2);
    if ((var_r4_2 != 1) && (var_r4_2 != (((u32) CurrTiming->nhlines >> 1) + 1)))
    {
      lbl_8055DB3C += 1;
    }
  }
  if (((s32) lbl_8055DBCC) != 0)
  {
    if (__setRegs() != 0)
    {
      lbl_8055DBCC = 0;
      SIRefreshSamplingRate();
    }
  }
  intrState = OSDisableInterrupts();
  temp_r26_2 = *((volatile u16 *) 0xCC00206E) & 3;
  OSRestoreInterrupts(intrState);
  temp_r26_2 = temp_r26_2 & 1;
  if (temp_r26_2 != ((u32) lbl_80558F9C))
  {
    ((void (*)(u8))__VISetYUVSEL)(temp_r26_2);
  }
  lbl_80558F9C = temp_r26_2;
  intrState = OSDisableInterrupts();
  switch (CurrTvMode)
  {
    case 0:
    case 3:
    case 6:
    case 7:
      var_r29 = 0;
      break;
    case 1:
    case 4:
      var_r29 = 1;
      break;
    case 2:
    case 5:
      var_r29 = CurrTvMode;
      break;
  }
  OSRestoreInterrupts(intrState);
  if (var_r29 != ((u32) lbl_80558FA0))
  {
    if (var_r29 == 5)
    {
      __VISetFilter4EURGB60(1);
    }
    else
    {
      __VISetFilter4EURGB60(0);
    }
    switch ((s32) var_r29)
    {
      case 1:
        lbl_8055DB48 = 0x3A98U;
        lbl_8055DB4C = 0x15F90U;
        break;
      default:
        lbl_8055DB48 = 0x4650U;
        lbl_8055DB4C = 0x1A5E0U;
        break;
    }
    lbl_8055DB50 = 0U;
    lbl_8055DB54 = 0U;
  }
  lbl_80558FA0 = var_r29;
  if (((s32) lbl_8055DBC8) != 0)
  {
    while (((s32) lbl_8055DBE0) != 0)
    {
      signalBit = 1 << (0x1F - __cntlzw(lbl_8055DBE0));
      switch (signalBit)
      {
        case 0x1:
          ((void (*)(void))__VISetCGMS)();
          break;
        case 0x2:
          ((void (*)(void))__VISetWSS)();
          break;
        case 0x4:
          ((void (*)(void))__VISetClosedCaption)();
          break;
        case 0x8:
          ((void (*)(void))__VISetMacrovision)();
          break;
        case 0x10:
          __VISetGamma();
          break;
        case 0x20:
          ((void (*)(void))__VISetTrapFilter)();
          break;
        case 0x40:
          ((void (*)(void))__VISetRGBOverDrive)();
          break;
      }
      lbl_8055DBE0 &= ~signalBit;
    }
    lbl_8055DBC8 = 0;
  }
  if (lbl_8055DBA8 != NULL)
  {
    OSClearContext(&exceptionContext);
    lbl_8055DBA8(lbl_8055DBD0);
  }
  OSWakeupThread(&lbl_8055DBB0);
  OSClearContext(&exceptionContext);
  OSSetCurrentContext(context);
  if ((((s32) lbl_8055DB44) == 1) && (__OSSetVIForceDimming(0, 0, 0) == 1))
  {
    lbl_8055DB44 = 0;
    lbl_8055DB50 = 0U;
  }
  pCounters = lbl_8038F3F0;
  for (i = 0xA; i != 0; i--)
  {
    if (((s32) (*pCounters)) == 0)
    {
      lbl_8038F3F0[0] = 0;
      break;
    }
    pCounters += 1;
  }
  if (((((s32) lbl_8055DBBC) != 0) && (((s32) sRetraceValidFlag) != 0)) && (lbl_8038F3F0[0] != 0))
  {
    if ((((s32) lbl_8055DBC4) == 1) && (((u32) lbl_8055DB50) < 0xFFFFFFFFU))
    {
      lbl_8055DB50 += 1;
    }
    if ((((s32) lbl_8055DBC0) == 1) && (((u32) lbl_8055DB54) < 0xFFFFFFFFU))
    {
      lbl_8055DB54 += 1;
    }
  }
  else
  {
    if (((u32) lbl_8055DB50) >= ((u32) lbl_8055DB48))
    {
      lbl_8055DB8C = 1;
    }
    if (((u32) lbl_8055DB54) >= ((u32) lbl_8055DB4C))
    {
      __DVDRestartMotor();
    }
    lbl_8055DB50 = 0U;
    lbl_8055DB54 = 0U;
  }
  if (((s32) lbl_8055DBC4) != ((s32) lbl_80558FA4))
  {
    if ((((s32) lbl_8055DBC4) == 0) && (((u32) lbl_8055DB50) >= ((u32) lbl_8055DB48)))
    {
      lbl_8055DB8C = 1;
    }
    lbl_8055DB50 = 0U;
  }
  if (((u32) lbl_8055DB50) == ((u32) lbl_8055DB48))
  {
    lbl_8055DB88 = 1;
  }
  if ((((s32) lbl_8055DB8C) != 0) && (__OSSetVIForceDimming(0, 2, 2) == 1))
  {
    lbl_8055DB8C = 0;
  }
  if ((((s32) lbl_8055DB88) != 0) && (__OSSetVIForceDimming(1, 2, 2) == 1))
  {
    lbl_8055DB88 = 0;
  }
  if (((s32) lbl_80558FA8) != ((s32) lbl_8055DBC0))
  {
    if ((((s32) lbl_8055DBC0) == 0) && (((u32) lbl_8055DB54) >= ((u32) lbl_8055DB4C)))
    {
      __DVDRestartMotor();
    }
    lbl_8055DB54 = 0U;
  }
  if (((u32) lbl_8055DB54) == ((u32) lbl_8055DB4C))
  {
    __DVDStopMotorAsync((void *)&lbl_8037B5B0, 0);
  }
  lbl_8055DBBC = 1;
  sRetraceValidFlag = 1;
  for (i = 0; i < 10; i++)
  {
    lbl_8038F3F0[i] = 1;
  }
  lbl_80558FA4 = lbl_8055DBC4;
  lbl_80558FA8 = lbl_8055DBC0;
}
#pragma dont_inline reset

/* Set the pre-retrace (pre-vertical-blank) callback, returning the previous one. */
/* Set the VI pre-retrace callback, returning the previous one (interrupts disabled). */ VIRetraceCallback viSetPreRetraceCallback(VIRetraceCallback cb)
{
    BOOL enabled;
    VIRetraceCallback oldcb;

    oldcb = sVIPreRetraceCallback;
    enabled = OSDisableInterrupts();
    sVIPreRetraceCallback = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}

/* Registers the post-retrace (AI DMA) callback and returns the previous one. */
VIRetraceCallback AIRegisterDMACallback_800591F0(VIRetraceCallback callback)
{
#define s_postRetraceCallback lbl_8055DBA8
    BOOL interrupts;
    VIRetraceCallback oldCallback;

    oldCallback = s_postRetraceCallback;
    interrupts = OSDisableInterrupts();
    s_postRetraceCallback = callback;
    OSRestoreInterrupts(interrupts);
    return oldCallback;
#undef s_postRetraceCallback
}

// Return a pointer/offset into lbl_80311738 based on the given index.
/* Map a VI TV mode index ((format << 2) | scan) to its VITiming entry in the static timing[] table; mode 0xE uses a custom pointer, unknown modes give NULL. */ u32 getVITiming(u32 mode)
{
    switch (mode) {
    case 0x0:
    case 0x14:
        return (u32)lbl_80311738;
    case 0x1:
    case 0x15:
        return (u32)lbl_80311738 + 0x26;
    case 0x2:
        return (u32)lbl_80311738 + 0x4C;
    case 0x3:
        return (u32)lbl_80311738 + 0x72;
    case 0x4:
        return (u32)lbl_80311738;
    case 0x5:
        return (u32)lbl_80311738 + 0x26;
    case 0x6:
        return (u32)lbl_80311738 + 0x98;
    case 0x7:
        return (u32)lbl_80311738 + 0xBE;
    case 0x8:
    case 0x16:
        return (u32)lbl_80311738 + 0xE4;
    case 0x9:
        return (u32)lbl_80311738 + 0x10A;
    case 0xA:
    case 0x10:
        return (u32)lbl_80311738 + 0x4C;
    case 0xB:
    case 0x11:
        return (u32)lbl_80311738 + 0x72;
    case 0xC:
        return (u32)lbl_80311738 + 0x130;
    case 0xD:
        return (u32)lbl_80311738 + 0x156;
    case 0xE:
        return lbl_8055DB84;
    case 0x1E:
    default:
        return 0;
    }
}

void __VIInit(VITVMode mode)
{
    /* Program the VI hardware timing registers for the given TV mode. */
    VITiming *timing;
    u32 scanMode;
    s32 tvFormat;
    s32 formatForReg;
    volatile u32 i;
    u32 diCount;

    scanMode = mode & 3;
    tvFormat = (u32)mode >> 2;
    *(u32 *)0x800000CC = tvFormat;
    timing = (VITiming *)getVITiming(mode);
    __VIRegs[1] = 2;
    for (i = 0; i < 1000; i++) {
    }
    __VIRegs[1] = 0;
    __VIRegs[3] = timing->hlw;
    __VIRegs[2] = (timing->hce << 8) | timing->hcs;
    __VIRegs[5] = timing->hbe640 | (timing->hsy << 7);
    __VIRegs[4] = (u16)(timing->hbs640 << 1);
    if (lbl_8055DBA4 == 0) {
        __VIRegs[0x39] = timing->hbeCCIR656 | 0x8000;
        __VIRegs[0x3A] = timing->hbsCCIR656;
    }
    __VIRegs[0] = timing->equ;
    __VIRegs[7] = timing->prbOdd + timing->acv * 2 - 2;
    __VIRegs[6] = timing->psbOdd + 2;
    __VIRegs[9] = timing->prbEven + timing->acv * 2 - 2;
    __VIRegs[8] = timing->psbEven + 2;
    __VIRegs[11] = timing->bs1 | (timing->be1 << 5);
    __VIRegs[10] = timing->bs3 | (timing->be3 << 5);
    __VIRegs[13] = timing->bs2 | (timing->be2 << 5);
    __VIRegs[12] = timing->bs4 | (timing->be4 << 5);
    __VIRegs[36] = 0x2828;
    __VIRegs[27] = 1;
    __VIRegs[26] = 0x1001;
    diCount = (u16)(((u32)timing->nhlines >> 1) + 1);
    __VIRegs[25] = timing->hlw + 1;
    __VIRegs[24] = diCount | 0x1000;
    switch (tvFormat) {
    case 1:
    case 2:
    case 3:
        formatForReg = tvFormat;
        break;
    default:
        formatForReg = 0;
        break;
    }
    if (scanMode <= 1) {
        __VIRegs[1] = (formatForReg << 8) | ((scanMode & 1) << 2) | 1;
        __VIRegs[54] = 0;
    } else {
        __VIRegs[1] = (formatForReg << 8) | 5;
        __VIRegs[54] = 1;
    }
}

static inline void AdjustPosition(u16 acv);

static inline u32 VIGetScanModeInline(void)
{
    BOOL enabled;
    u32 scanMode;
    u16 scanBit;

    enabled = OSDisableInterrupts();
    if ((((u32) __VIRegs[54]) & 1) == 1) {
        scanMode = 2;
    } else {
        scanBit = (__VIRegs[1] >> 2) & 1;
        scanMode = (scanBit != 0);
    }
    OSRestoreInterrupts(enabled);
    return scanMode;
}

static inline BOOL VIEnableDimmingInline(BOOL enable)
{
    BOOL prev = lbl_8055DBC4;
    if (SCGetScreenSaverMode() == 0) {
        enable = FALSE;
    }
    lbl_8055DBC4 = enable;
    return prev;
}

/* Initialize the VI library: set up the video registers and display geometry,
   install the retrace handler and shutdown hook, then switch the VI into
   Revolution display mode. */
/* Initialize the VI library once: program the video registers from the timing table, install the retrace handler and shutdown hook, then switch the VI into Revolution display mode. */ void initializeVI(void)
{
  extern u16 lbl_803118DC[];
  extern SomeVIStruct lbl_8038F398;
  extern u16 lbl_8038F418[];
  u32 bootTv;
  s32 tv;
  VITiming *tm;
  u32 value;
  u16 dspCfg;
  s32 prog;
  BOOL enabled;
  u16 scanBit;
  if (lbl_8055DB38 != 0)
  {
    return;
  }
  OSRegisterVersion(lbl_80558F98);
  lbl_8055DB38 = TRUE;
  if ((__VIRegs[1] & 1) == 0)
  {
    __VIInit(VI_TVMODE_NTSC_INT);
  }
  lbl_8055DBD0 = 0;
  lbl_8055DB68 = 0;
  lbl_8055DB78 = 0;
  lbl_8055DB60 = 0;
  lbl_8055DB70 = 0;
  lbl_8055DBCC = 0;
  lbl_8055DBC8 = 0;
  __VIRegs[39] = lbl_803118DC[0] | ((lbl_803118DC[1] & 0x3F) << 10);
  __VIRegs[38] = (lbl_803118DC[1] >> 6) | (lbl_803118DC[2] << 4);
  __VIRegs[41] = lbl_803118DC[3] | ((lbl_803118DC[4] & 0x3F) << 10);
  __VIRegs[40] = (lbl_803118DC[4] >> 6) | (lbl_803118DC[5] << 4);
  __VIRegs[43] = lbl_803118DC[6] | ((lbl_803118DC[7] & 0x3F) << 10);
  __VIRegs[42] = (lbl_803118DC[7] >> 6) | (lbl_803118DC[8] << 4);
  __VIRegs[45] = lbl_803118DC[9] | (lbl_803118DC[10] << 8);
  __VIRegs[44] = lbl_803118DC[11] | (lbl_803118DC[12] << 8);
  __VIRegs[47] = lbl_803118DC[13] | (lbl_803118DC[14] << 8);
  __VIRegs[46] = lbl_803118DC[15] | (lbl_803118DC[16] << 8);
  __VIRegs[49] = lbl_803118DC[17] | (lbl_803118DC[18] << 8);
  __VIRegs[48] = lbl_803118DC[19] | (lbl_803118DC[20] << 8);
  __VIRegs[51] = lbl_803118DC[21] | (lbl_803118DC[22] << 8);
  __VIRegs[50] = lbl_803118DC[23] | (lbl_803118DC[24] << 8);
  __VIRegs[56] = 0x280;
  lbl_8055DB5C = SCGetDisplayOffsetH();
  lbl_8055DB5E = 0;
  bootTv = *((u32 *) 0x800000CC);
  dspCfg = __VIRegs[1];
  lbl_8038F398.nonInter = VIGetScanModeInline();
  lbl_8038F398.tv = (dspCfg >> 8) & 3;
  if ((bootTv == 5) || ((bootTv == 1) && (lbl_8038F398.tv == 0)))
  {
    lbl_8038F398.tv = 5;
  }
  tv = (lbl_8038F398.tv == 3) ? (0) : (lbl_8038F398.tv);
  tm = (VITiming *) getVITiming((tv << 2) + lbl_8038F398.nonInter);
  lbl_8038F398.timing = tm;
  lbl_8038F418[1] = dspCfg;
  CurrTiming = tm;
  CurrTvMode = lbl_8038F398.tv;
  lbl_8038F398.DispSizeX = 640;
  lbl_8038F398.DispSizeY = tm->acv * 2;
  lbl_8038F398.DispPosX = (720 - lbl_8038F398.DispSizeX) / 2;
  lbl_8038F398.DispPosY = 0;
  AdjustPosition(tm->acv);
  lbl_8038F398.FBSizeX = 640;
  lbl_8038F398.FBSizeY = tm->acv * 2;
  lbl_8038F398.PanPosX = 0;
  lbl_8038F398.PanPosY = 0;
  lbl_8038F398.PanSizeX = 640;
  lbl_8038F398.PanSizeY = tm->acv * 2;
  lbl_8038F398.FBMode = 0;
  lbl_8038F398.wordPerLine = 40;
  lbl_8038F398.std = 40;
  lbl_8038F398.wpl = 40;
  lbl_8038F398.xof = 0;
  lbl_8038F398.black = 1;
  lbl_8038F398.threeD = 0;
  OSInitThreadQueue(&lbl_8055DBB0);
  value = __VIRegs[24];
  __VIRegs[24] = value & (~0x8000);
  value = __VIRegs[26];
  __VIRegs[26] = value & (~0x8000);
  sVIPreRetraceCallback = NULL;
  lbl_8055DBA8 = NULL;
  __OSSetInterruptHandler(0x18, __VIRetraceHandler);
  __OSUnmaskInterrupts(0x80);
  OSRegisterShutdownFunction(&lbl_80311910);
  enabled = OSDisableInterrupts();
  tv = CurrTvMode;
  switch (tv)
  {
    case 0:

    case 3:

    case 6:

    case 7:
      prog = 0;
      break;

    case 1:

    case 4:
      prog = 1;
      break;

    case 2:

    case 5:
      prog = tv;
      break;

  }

  OSRestoreInterrupts(enabled);
  switch (prog)
  {
    case 1:
      lbl_8055DB48 = 15000;
      lbl_8055DB4C = 90000;
      break;

    default:
      lbl_8055DB48 = 18000;
      lbl_8055DB4C = 108000;
      break;

  }

  lbl_8055DB50 = 0;
  lbl_8055DB54 = 0;
  lbl_8055DB44 = 1;
  VIEnableDimmingInline(TRUE);
  (void) lbl_8055DBC0;
  lbl_8055DBC0 = 0;
  __VISetRevolutionModeSimple();
}

/* Blocks the calling thread until the next video retrace (vertical blank).

 * The VI retrace interrupt raises retraceCount and wakes every thread asleep on
 * retraceQueue. Keeping interrupts off from reading the count to going to sleep
 * is what makes that safe: no retrace can slip in between and be missed, so the
 * sleep is always ended by a retrace that happened after the count was taken.
 */
void VIWaitForRetrace(void)
{
    BOOL enabled;
    u32 count;

    enabled = OSDisableInterrupts();
    count = retraceCount;
    do {
        OSSleepThread(&retraceQueue);
    } while (count == retraceCount); /* woken by a retrace: the count moved on */
    OSRestoreInterrupts(enabled);
}

static void calcFbbs(u32 bufAddr, u16 panPosX, u16 panPosY, u8 wordPerLine, VIXFBMode xfbMode, u16 dispPosY, u32 *tfbb, u32 *bfbb);
/* The SDK's setNextFrameBuffer: works out where the top and bottom blanking
   intervals of the frame buffer (and, in 3D, of the right-eye buffer) start, and
   writes the four base addresses into the shadow registers 14-21. */
void writeNextFrameBufferRegs(SomeVIStruct *HorVer, u32 *tfbb, u32 *bfbb, u32 *rtfbb, u32 *rbfbb)
{
  u32 shifted;
  calcFbbs(HorVer->bufAddr, HorVer->PanPosX, HorVer->AdjustedPanPosY, HorVer->wordPerLine, HorVer->FBMode, HorVer->AdjustedDispPosY, tfbb, bfbb);
  if (HorVer->threeD)
  {
    calcFbbs(HorVer->rbufAddr, HorVer->PanPosX, HorVer->AdjustedPanPosY, HorVer->wordPerLine, HorVer->FBMode, HorVer->AdjustedDispPosY, rtfbb, rbfbb);
  }
  if (((((*tfbb) < 0x01000000U) && ((*bfbb) < 0x01000000U)) && ((*rtfbb) < 0x01000000U)) && (((*rbfbb) + 1) <= ((((0x01000000U & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF)))
  {
    shifted = 0;
  }
  else
  {
    shifted = 1;
  }
  if (shifted)
  {
    *tfbb >>= 5;
    *bfbb >>= 5;
    *rtfbb >>= 5;
    *rbfbb >>= 5;
  }
  regs[15] = ((u16) (*tfbb)) & 0xFFFF;
  MARK_CHANGED(15);
  regs[14] = (shifted << 12) | (((*tfbb) >> 16) | (HorVer->xof << 8));
  MARK_CHANGED(14);
  regs[19] = ((u16) (*bfbb)) & 0xFFFF;
  MARK_CHANGED(19);
  regs[18] = (*bfbb) >> 16;
  MARK_CHANGED(18);
  if (HorVer->threeD)
  {
    regs[17] = ((u16) (*rtfbb)) & 0xFFFF;
    MARK_CHANGED(17);
    regs[16] = (*rtfbb) >> 16;
    MARK_CHANGED(16);
    regs[21] = ((u16) (*rbfbb)) & 0xFFFF;
    MARK_CHANGED(21);
    regs[20] = (*rbfbb) >> 16;
    MARK_CHANGED(20);
  }
}

/* Recomputes the vertical porch/blanking shadow registers (0 and 6-9) for the
   picture window at dispPosY with dispSizeY active lines, from the current
   timing's odd/even porch values (equ: equalizing pulses, acv: total active
   lines). With black set the picture window is collapsed to zero height, so the
   display shows black while keeping the same TV timing. */
void writeVerticalBlankRegs(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, int black)
{
    u16 actualPrbOdd;
    u16 actualPrbEven;
    u16 actualPsbOdd;
    u16 actualPsbEven;
    u16 actualAcv;
    u16 c;
    u16 d;
    u16 reg0;

    if ((regs[54] & 1) != 0) {
        c = 1;
        d = 2;
    } else {
        c = 2;
        d = 1;
    }

    if ((dispPosY % 2) == 0) {
        actualPrbOdd = prbOdd + (d * dispPosY);
        actualPsbOdd = psbOdd + (d * (((c * acv) - dispSizeY) - dispPosY));
        actualPsbEven = psbEven + (d * (((c * acv) - dispSizeY) - dispPosY));
        actualPrbEven = prbEven + (d * dispPosY);
    } else {
        actualPrbOdd = prbEven + (d * dispPosY);
        actualPsbOdd = psbEven + (d * (((c * acv) - dispSizeY) - dispPosY));
        actualPrbEven = prbOdd + (d * dispPosY);
        actualPsbEven = psbOdd + (d * (((c * acv) - dispSizeY) - dispPosY));
    }

    actualAcv = dispSizeY / c;

    if (black) {
        actualPsbOdd += 2;
        actualPsbEven += 2;
        actualPrbOdd += (actualAcv * 2) - 2;
        actualPrbEven += (actualAcv * 2) - 2;
        actualAcv = 0;
    }

    regs[0] = (u16)((u32)equ | ((u32)actualAcv << 4));
    regs[7] = actualPrbOdd;
    MARK_CHANGED(0);
    MARK_CHANGED(7);
    MARK_CHANGED(6);
    regs[6] = actualPsbOdd;
    MARK_CHANGED(9);
    regs[9] = actualPrbEven;
    regs[8] = actualPsbEven;
    MARK_CHANGED(8);
}
static void setInterruptRegs(VITiming *tm)
{
#if DEBUG
    u16 vct, hct;
#else
    u16 hct, vct;
#endif
    u16 borrow;

    vct = tm->nhlines / 2;
    borrow = tm->nhlines % 2;
    if (borrow != 0) {
        hct = tm->hlw;
    } else {
        hct = 0;
    }
    vct++;
    hct++;
    shdwRegs[25] = (u16)(u32)hct;
    MARK_CHANGED(25);
    shdwRegs[24] = vct | 0x1000;
    MARK_CHANGED(24);
}

static inline void AdjustPosition(u16 acv)
{
    s32 coeff;
    s32 frac;

    HorVer.AdjustedDispPosX = (s16)HorVer.DispPosX + displayOffsetH > 720 - HorVer.DispSizeX
        ? 720 - HorVer.DispSizeX : (s16)HorVer.DispPosX + displayOffsetH < 0
        ? 0 : (s16)HorVer.DispPosX + displayOffsetH;
    coeff = HorVer.FBMode == VI_XFBMODE_SF ? 2 : 1;
    frac = HorVer.DispPosY & 1;
    HorVer.AdjustedDispPosY = MAX((s16)HorVer.DispPosY + displayOffsetV, frac);
    HorVer.AdjustedDispSizeY = HorVer.DispSizeY
        + MIN((s16)HorVer.DispPosY + displayOffsetV - frac, 0)
        - MAX((s16)HorVer.DispPosY + (s16)HorVer.DispSizeY + displayOffsetV - (((s16)acv * 2) - frac), 0);
    HorVer.AdjustedPanPosY = HorVer.PanPosY
        - MIN((s16)HorVer.DispPosY + displayOffsetV - frac, 0) / coeff;
    HorVer.AdjustedPanSizeY = HorVer.PanSizeY
        + MIN((s16)HorVer.DispPosY + displayOffsetV - frac, 0) / coeff
        - MAX((s16)HorVer.DispPosY + (s16)HorVer.DispSizeY + displayOffsetV - (((s16)acv * 2) - frac), 0) / coeff;
}

static void setPicConfig(u16 fbSizeX, VIXFBMode xfbMode, u16 panPosX, u16 panSizeX, u8 *wordPerLine, u8 *std, u8 *wpl, u8 *xof)
{
    *wordPerLine = (fbSizeX + 15) / 16;
    *std = (xfbMode == VI_XFBMODE_SF) ? *wordPerLine : (u8)(*wordPerLine * 2);
    *xof = panPosX % 16;
    *wpl = (*xof + panSizeX + 15) / 16;
    shdwRegs[36] = (*wpl << 8) | *std;
    MARK_CHANGED(36);
}

static void setBBIntervalRegs(VITiming *tm)
{
    u16 val;

    val = tm->bs1 | (tm->be1 << 5);
    shdwRegs[11] = val;
    MARK_CHANGED(11);

    val = tm->bs3 | (tm->be3 << 5);
    shdwRegs[10] = val;
    MARK_CHANGED(10);

    val = tm->bs2 | (tm->be2 << 5);
    shdwRegs[13] = val;
    MARK_CHANGED(13);

    val = tm->bs4 | (tm->be4 << 5);
    shdwRegs[12] = val;
    MARK_CHANGED(12);
}

static void setScalingRegs(u16 panSizeX, u16 dispSizeX, BOOL threeD)
{
    u32 scale;

    panSizeX = threeD ? (panSizeX << 1) : panSizeX;
    if (panSizeX < dispSizeX) {
        scale = (u32)(dispSizeX + (panSizeX << 8) - 1) / dispSizeX;
        shdwRegs[37] = scale | 0x1000;
        MARK_CHANGED(37);
        shdwRegs[56] = (u32)panSizeX;
        MARK_CHANGED(56);
    } else {
        shdwRegs[37] = 0x100;
        MARK_CHANGED(37);
    }
}

static void calcFbbs(u32 bufAddr, u16 panPosX, u16 panPosY, u8 wordPerLine, VIXFBMode xfbMode, u16 dispPosY, u32 *tfbb, u32 *bfbb)
{
    u32 bytesPerLine;
    u32 xoffInWords;
    u32 tmp;

    xoffInWords = (panPosX & ~0xF) >> 4;
    bytesPerLine = (wordPerLine & 0xFF) << 5;
    *tfbb = bufAddr + (xoffInWords << 5) + (bytesPerLine * panPosY);
    *bfbb = (xfbMode == VI_XFBMODE_SF) ? *tfbb : *tfbb + bytesPerLine;
    if (dispPosY % 2 == 1) {
        tmp = *tfbb;
        *tfbb = *bfbb;
        *bfbb = tmp;
    }
    *tfbb &= 0x3FFFFFFF;
    *bfbb &= 0x3FFFFFFF;
}

static void setHorizontalRegs(VITiming *tm, u16 dispPosX, u16 dispSizeX)
{
    u32 hbe;
    u32 hbs;
    u32 hbeLo;
    u32 hbeHi;

    shdwRegs[3] = (u16)(u32)tm->hlw;
    MARK_CHANGED(3);
    shdwRegs[2] = tm->hce | (tm->hcs << 8);
    MARK_CHANGED(2);
    hbe = tm->hbe640 - 40 + dispPosX;
    hbs = tm->hbs640 + 40 + dispPosX - (720 - dispSizeX);
    hbeLo = hbe & 0x1FF;
    hbeHi = hbe >> 9;
    shdwRegs[5] = tm->hsy | (hbeLo << 7);
    MARK_CHANGED(5);
    shdwRegs[4] = hbeHi | (hbs * 2);
    MARK_CHANGED(4);
}

extern char lbl_803116F0[];
void VIConfigure(const GXRenderModeObj *rm)
{
  u32 var_r10 = shdwRegs[54];
  VITiming *tm;
  u32 reg;
  volatile unsigned char enabled;
  u32 newNonInter;
  s32 tvInBootrom;
  u16 dispSizeY;
  struct MsgPtr
  {
    char *p;
  } mb;
  mb.p = lbl_803116F0;
  enabled = OSDisableInterrupts();
  tvInBootrom = rm->tvInfo & 3;
  if (HorVer.nonInter != tvInBootrom)
  {
    HorVer.nonInter = tvInBootrom;
    lbl_8055DB60 = 1;
  }
  tvInBootrom = *((s32 *) 0x800000CC);
  newNonInter = ((u32) rm->tvInfo) >> 2;
  if ((newNonInter == 4) && (lbl_8055DB90 == 0))
  {
    lbl_8055DB90 = 1;
    OSReport(mb.p + 0x2ec);
    OSReport(mb.p + 0x318);
    OSReport(mb.p + 0x344);
    OSReport(mb.p + 0x370);
    OSReport(mb.p + 0x39c);
    OSReport(mb.p + 0x3c8);
    OSReport(mb.p + 0x2ec);
  }
  switch (tvInBootrom)
  {
    case 0:

    case 2:

    case 6:

    case 7:
      if ((((newNonInter != 0) && (newNonInter != 2)) && (newNonInter != 6)) && (newNonInter != 7))
    {
      goto panic;
    }
      break;

    case 1:

    case 5:
      if ((newNonInter != 1) && (newNonInter != 5))
    {
      goto panic;
    }
      break;

    default:
      panic:
    OSPanic(lbl_80558FAC, 0x9A1, mb.p + 0x3f4, tvInBootrom, newNonInter);

      break;

  }

  if ((newNonInter == 0) || (newNonInter == 2))
  {
    HorVer.tv = tvInBootrom;
  }
  else
  {
    HorVer.tv = newNonInter;
  }
  HorVer.DispPosX = rm->viXOrigin;
  HorVer.DispPosY = (HorVer.nonInter == 1) ? ((u16) (rm->viYOrigin * 2)) : (rm->viYOrigin);
  HorVer.DispSizeX = rm->viWidth;
  HorVer.FBSizeX = rm->fbWidth;
  HorVer.FBSizeY = rm->xfbHeight;
  HorVer.FBMode = rm->xfbMode;
  HorVer.PanSizeX = rm->fbWidth;
  HorVer.PanSizeY = rm->xfbHeight;
  HorVer.PanPosX = 0;
  HorVer.PanPosY = 0;
  dispSizeY = HorVer.PanSizeY;
  if (HorVer.nonInter == 2)
  {
    dispSizeY = HorVer.PanSizeY;
  }
  else
    if (HorVer.nonInter == 3)
  {
    dispSizeY = HorVer.PanSizeY;
  }
  else
    if (HorVer.FBMode == VI_XFBMODE_SF)
  {
    dispSizeY = (u16) (HorVer.PanSizeY * 2);
  }
  HorVer.DispSizeY = dispSizeY;
  HorVer.threeD = HorVer.nonInter == 3;
  tm = (VITiming *) getVITiming((HorVer.tv * 4) + HorVer.nonInter);
  HorVer.timing = tm;
  AdjustPosition(tm->acv);
  setInterruptRegs(tm);
  {
    u32 var_r5_2 = shdwRegs[1];
    u32 var_r9;
    if ((HorVer.nonInter == 2) || (HorVer.nonInter == 3))
    {
      var_r5_2 = (var_r5_2 & (~4)) | 4;
      var_r10 = (var_r10 & (~1)) | 1;
    }
    else
    {
      var_r10 = var_r10 & (~1);
      var_r5_2 = (var_r5_2 & (~4)) | ((HorVer.nonInter << 2) & 4);
    }
    var_r9 = ((var_r5_2 & (~8)) | (HorVer.threeD * 8)) & (~0x300);
    if (((HorVer.tv == 1) || (HorVer.tv == 2)) || (HorVer.tv == 3))
    {
      var_r9 |= HorVer.tv << 8;
    }
    MARK_CHANGED(1);
    shdwRegs[1] = var_r9;
    shdwRegs[54] = var_r10;
    MARK_CHANGED(54);
  }
  setScalingRegs(HorVer.PanSizeX, HorVer.DispSizeX, HorVer.threeD);
  setHorizontalRegs(tm, HorVer.AdjustedDispPosX, HorVer.DispSizeX);
  setBBIntervalRegs(tm);
  setPicConfig(HorVer.FBSizeX, HorVer.FBMode, HorVer.PanPosX, HorVer.PanSizeX, &HorVer.wordPerLine, &HorVer.std, &HorVer.wpl, &HorVer.xof);
  if (FBSet != 0)
  {
    writeNextFrameBufferRegs(&HorVer, &HorVer.tfbb, &HorVer.bfbb, &HorVer.rtfbb, &HorVer.rbfbb);
  }
  writeVerticalBlankRegs(HorVer.AdjustedDispPosY, HorVer.AdjustedDispSizeY, tm->equ, tm->acv, tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven, HorVer.black);
  OSRestoreInterrupts(enabled);
}

/* Points the display at a sub-rectangle of the frame buffer (the pan-and-scan
   window): (xOrg,yOrg) is its top-left corner in the buffer and width/height its
   size.  That window is what the VI scales onto the TV, so its scaling, picture
   and vertical-blanking registers are recomputed here, along with the frame
   buffer base addresses once a buffer has been set. */
void VIConfigurePan(u16 xOrg, u16 yOrg, u16 width, u16 height)
{
    BOOL enabled;
    VITiming *tm;
#if DEBUG
    ASSERTMSGLINEV(0x69C, (xOrg & 1) == 0, "VIConfigurePan(): Odd number(%d) is specified to xOrg\n", xOrg);
    if (HorVer.FBMode == VI_XFBMODE_DF) {
        ASSERTMSGLINEV(0x6A1, (height & 1) == 0, "VIConfigurePan(): Odd number(%d) is specified to height when DF XFB mode\n", height);
    }
#endif
    enabled = OSDisableInterrupts();
    HorVer.PanPosX = xOrg;
    HorVer.PanPosY = yOrg;
    HorVer.PanSizeX = width;
    HorVer.PanSizeY = height;
    /* scan modes 2 and 3 put one field per frame on the screen, so the window is
       as tall as the display; a single-field frame buffer in interlace takes two */
    height = (HorVer.nonInter == 2) ? height :
             (HorVer.nonInter == 3) ? height :
             (HorVer.FBMode == VI_XFBMODE_SF) ? (u16)(height << 1) : height;
    HorVer.DispSizeY = height;
    tm = HorVer.timing;
    AdjustPosition(tm->acv);
    setScalingRegs(HorVer.PanSizeX, HorVer.DispSizeX, HorVer.threeD);
    setPicConfig(HorVer.FBSizeX, HorVer.FBMode, HorVer.PanPosX, HorVer.PanSizeX, &HorVer.wordPerLine, &HorVer.std, &HorVer.wpl, &HorVer.xof);
    if (FBSet != 0) writeNextFrameBufferRegs(&HorVer, &HorVer.tfbb, &HorVer.bfbb, &HorVer.rtfbb, &HorVer.rbfbb); /* the SDK's setNextFrameBuffer */
    writeVerticalBlankRegs(HorVer.AdjustedDispPosY, HorVer.DispSizeY, tm->equ, tm->acv, tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven, HorVer.black); /* the SDK's setVerticalBlank */
    OSRestoreInterrupts(enabled);
}

/* Commits pending VI register and framebuffer state changes (shadow -> hardware view) under disabled interrupts. */
void VIFlush(void)
{
    BOOL interrupts;
    s32 regIndex;
    u32 mode;
    interrupts = OSDisableInterrupts();
    mode = lbl_8055DB60;
    *(volatile u32 *)&lbl_8055DB70 |= mode;
    *(volatile u32 *)&lbl_8055DB60 = 0;
    shdwChanged |= changed;
    while (changed != 0) {
        regIndex = cntlzd(changed);
        regs[regIndex] = shdwRegs[regIndex];
        changed &= ~((u64)1 << (63 - regIndex));
    }
    lbl_8055DBCC = 1;
    lbl_8055DBC8 = 1;
    flushedFrameBuffer = HorVer.bufAddr;
    OSRestoreInterrupts(interrupts);
}

void VISetNextFrameBuffer(void *fb)
{
    /* Set the framebuffer to display next and recompute the top/bottom field buffer addresses. */
    BOOL enabled;

    enabled = OSDisableInterrupts();
    HorVer.bufAddr = (u32)fb;
    FBSet = 1;
    writeNextFrameBufferRegs(&HorVer, &HorVer.tfbb, &HorVer.bfbb, &HorVer.rtfbb, &HorVer.rbfbb);
    OSRestoreInterrupts(enabled);
}

/* Return the framebuffer base address VI is scanning out now (0 until one has been flushed). */
void *getCurrentFrameBuffer(void) {
    return (void *)curFrameBuffer;
}

/* Shows black on the screen (black TRUE) or the picture again (FALSE): records
   the flag in the VI state and recomputes the vertical registers, which collapse
   the active picture window to zero height so the display goes black without
   changing the TV timing. */
void VISetBlack(BOOL black)
{
    BOOL enabled;
    VITiming *tm;

    enabled = OSDisableInterrupts();
    HorVer.black = black;
    tm = HorVer.timing;
    // setVerticalRegs(): rebuild the vertical porch/blanking registers for the new black state.
    writeVerticalBlankRegs(HorVer.AdjustedDispPosY, HorVer.DispSizeY, tm->equ, tm->acv, tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven, HorVer.black);
    OSRestoreInterrupts(enabled);
}

extern volatile u32 lbl_8055DBD0;
/* Returns the current VI retrace count (the SDK's VIGetRetraceCount). */
s32 getVIRetraceCount(void) {
    return lbl_8055DBD0;
}

static u32 getCurrentHalfLine(void)
{
    u32 vcount;
    u32 hcount;
    u32 vcount0;
    VITiming *tm;

    vcount = __VIRegs[22] & 0x7FF;
    do {
        vcount0 = vcount;
        hcount = __VIRegs[23] & 0x7FF;
        vcount = __VIRegs[22] & 0x7FF;
    } while (vcount0 != vcount);
    tm = CurrTiming;
    return ((vcount - 1) * 2) + ((hcount - 1) / tm->hlw);
}

static u32 getCurrentFieldEvenOdd(void)
{
    u16 value;
    u32 nin;
    u32 fmt;
    VITVMode tvMode;
    u32 nhlines;
    VITiming *tm;

    if (__VIRegs[54] & 1) {
        tm = getTiming(VI_TVMODE_NTSC_PROG);
    } else {
        value = __VIRegs[1];
        nin = ((value >> 2U) & 1);
        fmt = ((value >> 8U) & 3);
        tvMode = (fmt << 2) + nin;
        tm = getTiming(tvMode);
    }
    nhlines = tm->nhlines;
    if (getCurrentHalfLine() < nhlines) {
        return 1U;
    }
    return 0U;
}

/* Read VI regs to determine the next field and combine with adjusted display Y parity. */
u32 VIGetNextField(void)
{
    u32 vcount;
    u32 hcount;
    u32 prevVCount;
    VITiming *timing;
    u32 halfLineIndex;
    u32 isNextFieldFirst;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    vcount = __VIRegs[22] & 0x7FF;
    do {
        prevVCount = vcount;
        hcount = __VIRegs[23] & 0x7FF;
        vcount = __VIRegs[22] & 0x7FF;
    } while (prevVCount != vcount);
    timing = CurrTiming;
    halfLineIndex = ((vcount - 1) * 2) + ((hcount - 1) / timing->hlw);
    isNextFieldFirst = halfLineIndex < timing->nhlines;
    OSRestoreInterrupts(enabled);
    return (isNextFieldFirst ^ 1) ^ (HorVer.AdjustedDispPosY & 1);
}

u32 VIGetCurrentLine(void)
{
    /* Read current half-line under interrupt disable, wrap by timing nhlines, and return the line number. */
    u32 halfLine;
    VITiming *tm;
    BOOL enabled;

    tm = CurrTiming;
    enabled = OSDisableInterrupts();
    halfLine = getCurrentHalfLine();
    OSRestoreInterrupts(enabled);
    if (halfLine >= tm->nhlines) {
        halfLine -= tm->nhlines;
    }
    return halfLine >> 1U;
}

/* Return the current TV video format by querying the VI state under interrupt lock. */
VITVFormat VIGetTvFormat(void)
{
    return VIGetTvFormatInline();
}

/* Return the component-cable status from the VI's DTV status register VISEL:
 * bit 0 (VI_VISEL_COMPONENT) is set when a component cable is connected.  The
 * register is sampled with interrupts disabled; the low two bits are latched
 * first, then bit 0 is extracted.  Used to pick the YUV output source. */
/* Reads VISEL with interrupts disabled and returns the component-cable-connected bit; used to pick the YUV output source. */ u32 getComponentCableStatus(void)
{
    BOOL intEnabled;
    u32 viStatus;

    intEnabled = OSDisableInterrupts();
    viStatus = __VIRegs[VI_VISEL] & 3;
    OSRestoreInterrupts(intEnabled);
    return viStatus & VI_VISEL_COMPONENT;
}

void __VIDisplayPositionToXY(s32 hpos, s32 vpos, s16 *px, s16 *py)
{
    /* Convert a display (hpos,vpos) to XY using current timing/interlace state, or -1 if in blanking. */
    u32 index = (u32)(vpos - 1) * 2 + (u32)(hpos - 1) / CurrTiming->hlw;

    if (HorVer.nonInter == 0) {
        if (index < CurrTiming->nhlines) {
            if (index < CurrTiming->equ * 3 + CurrTiming->prbOdd) {
                *py = -1;
            } else if (index >= CurrTiming->nhlines - CurrTiming->psbOdd) {
                *py = -1;
            } else {
                *py = ((index - CurrTiming->equ * 3) - CurrTiming->prbOdd) & ~1;
            }
        } else {
            index -= CurrTiming->nhlines;
            if (index < CurrTiming->equ * 3 + CurrTiming->prbEven) {
                *py = -1;
            } else if (index >= CurrTiming->nhlines - CurrTiming->psbEven) {
                *py = -1;
            } else {
                *py = (((index - CurrTiming->equ * 3) - CurrTiming->prbEven) & ~1) + 1;
            }
        }
    } else if (HorVer.nonInter == 1) {
        if (index >= CurrTiming->nhlines) {
            index -= CurrTiming->nhlines;
        }
        if (index < CurrTiming->equ * 3 + CurrTiming->prbOdd) {
            *py = -1;
        } else if (index >= CurrTiming->nhlines - CurrTiming->psbOdd) {
            *py = -1;
        } else {
            *py = ((index - CurrTiming->equ * 3) - CurrTiming->prbOdd) & ~1;
        }
    } else if (HorVer.nonInter == 2) {
        if (index < CurrTiming->nhlines) {
            if (index < CurrTiming->equ * 3 + CurrTiming->prbOdd) {
                *py = -1;
            } else if (index >= CurrTiming->nhlines - CurrTiming->psbOdd) {
                *py = -1;
            } else {
                *py = (index - CurrTiming->equ * 3) - CurrTiming->prbOdd;
            }
        } else {
            index -= CurrTiming->nhlines;
            if (index < CurrTiming->equ * 3 + CurrTiming->prbEven) {
                *py = -1;
            } else if (index >= CurrTiming->nhlines - CurrTiming->psbEven) {
                *py = -1;
            } else {
                *py = ((index - CurrTiming->equ * 3) - CurrTiming->prbEven) & ~1;
            }
        }
    }
    *px = hpos - 1;
}

/* VI screen burn-in reduction: clear the WPAD (Wii Remote) idle flag that the retrace handler sets every field; called when a Wii Remote connects to cancel or reset the screen-dimming idle count. Returns success (1). */
/* Clear the VI screen-dimming idle flag that the retrace handler sets each field; called when a Wii Remote connects. Returns 1. */ s32 clearWpadIdleFlag(void) {
    lbl_8055DBBC = 0;
    return 1;
}

/* Clear one of the VI retrace-state valid flags. External state changes (e.g.
 * an SI/WUD device event) reset it so the next retrace re-arms the cached
 * display/dimming counters; return 1 to signal success. */
/* Clear the VI retrace-state valid flag so the next retrace re-arms the dimming counters; returns 1. */ s32 clearRetraceValidFlag(void) {
    sRetraceValidFlag = 0;
    return 1;
}

/* Busy-wait until at least `microseconds` have elapsed, measured from OS system time. */
void WaitMicroTime(s32 microseconds) DECOMP_DONT_INLINE
{
    OSTime start = __OSGetSystemTime();
    while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < microseconds) {
    }
}

// Bit-bangs one I2C address byte to the AVE video encoder on the GPIO1B pins
// and reads the slave's acknowledge: addr is the whole address byte (7 bit
// address with the read/write bit in it), sent most significant bit first, one
// bit per pulse of GPIO_AVE_SCL.  Returns 1 when the slave pulled SDA low to
// acknowledge, 0 when it kept the line high.  Every level is timed by polling
// the time base, so the caller (__VISendI2CData) has interrupts disabled.
u32 sendSlaveAddr(u32 addr)
{
    u32 gpio_out;
    OSTime start;
    s32 i;

    // start: SDA to its idle level for this board, then SCL low
    if (viI2cSdaNonInverted == 0) {
        gpio_out = IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SDA;
        IPC_HW_REGS[IPC_GPIO1BOUT] = gpio_out | GPIO_AVE_SDA;
    } else {
        IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SDA;
    }
    start = __OSGetSystemTime();
    while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {} // WaitMicroTime(2), inlined
    IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SCL;

    for (i = 0; i < 8; i++) {
        // the bit to send, complemented when the SDA line is inverted
        if (addr & 0x80) {
            if (viI2cSdaNonInverted == 0)
                IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SDA;
            else
                IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SDA) | GPIO_AVE_SDA;
        } else {
            if (viI2cSdaNonInverted == 0)
                IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SDA) | GPIO_AVE_SDA;
            else
                IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SDA;
        }
        start = __OSGetSystemTime();
        while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {} // data set up, ...
        IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SCL) | GPIO_AVE_SCL;
        start = __OSGetSystemTime();
        while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {} // ... clocked, ...
        IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SCL;                 // ... and clock low
        addr = (u8)(addr << 1);                                      // next bit, MSB first
    }

    // ninth clock: hand SDA over to the slave and see whether it answers
    IPC_HW_REGS[IPC_GPIO1BDIR] = (IPC_HW_REGS[IPC_GPIO1BDIR] & ~GPIO_AVE_SDA) | GPIO_AVE_SCL;
    start = __OSGetSystemTime();
    while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {}
    IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SCL) | GPIO_AVE_SCL;
    start = __OSGetSystemTime();
    while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {}
    if (viI2cSdaNonInverted == 1 && ((IPC_HW_REGS[IPC_GPIO1BIN] >> 15) & 1))
        return 0; // SDA still high: no acknowledge

    // release SDA back at its idle level, both lines outputs again, clock low
    if (*(volatile u32 *)&viI2cSdaNonInverted == 0)
        IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SDA) | GPIO_AVE_SDA;
    else
        IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SDA;
    IPC_HW_REGS[IPC_GPIO1BDIR] = (IPC_HW_REGS[IPC_GPIO1BDIR] & ~GPIO_AVE_SDA) | (GPIO_AVE_SDA | GPIO_AVE_SCL);
    IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SCL;
    return 1;
}

// Cleared at boot; set by the first __VISendI2CData, which uses it to pick the
// SDA polarity (viI2cSdaNonInverted, above) once and for all before touching
// the bus. Nothing else in the game writes either of the two.
#define viI2cBusUsed lbl_8055DBD8

// Writes size bytes to an I2C slave - always the AVE video encoder, whose
// address 0xE0 the callers pass - by bit-banging the GPIO1B clock and data
// lines, with interrupts off so nothing stretches a pulse. The transfer is a
// start condition and the address byte (sendSlaveAddr), then one byte at a
// time, most significant bit first, each followed by a ninth clock whose SDA
// level is the slave's acknowledge, and finally a stop condition: SDA released
// while the clock is high. Returns 1 when every byte was acknowledged, and 0
// as soon as one acknowledge is missing.
s32 __VISendI2CData(u8 addr, u8 *data, s32 size)
{
    OSTime start;
    s32 i;
    u8 byte;
    BOOL enabled;

    // first transfer on this bus: settle on the non-inverted SDA polarity
    if (!viI2cBusUsed) {
        viI2cSdaNonInverted = 1;
        viI2cBusUsed = 1;
    }
    enabled = OSDisableInterrupts();
    // both lines driven, clock idle high, ...
    IPC_HW_REGS[IPC_GPIO1BDIR] = (IPC_HW_REGS[IPC_GPIO1BDIR] & ~GPIO_AVE_SDA) | (GPIO_AVE_SCL | GPIO_AVE_SDA);
    IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SCL) | GPIO_AVE_SCL;
    // ... and SDA at its idle level
    if (viI2cSdaNonInverted == 0) {
        IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SDA;
    } else {
        IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SDA) | GPIO_AVE_SDA;
    }
    start = __OSGetSystemTime();
    while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {}
    start = __OSGetSystemTime();
    while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {}

    // start condition + address byte; give up when the slave stays silent
    if (!sendSlaveAddr(addr)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    IPC_HW_REGS[IPC_GPIO1BDIR] = (IPC_HW_REGS[IPC_GPIO1BDIR] & ~GPIO_AVE_SDA) | (GPIO_AVE_SCL | GPIO_AVE_SDA);

    while (size != 0) {
        byte = *data++;
        for (i = 0; i < 8; i++) {
            // the bit to send, complemented when the SDA line is inverted
            if (byte & 0x80) {
                if (viI2cSdaNonInverted == 0) {
                    IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SDA;
                } else {
                    IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SDA) | GPIO_AVE_SDA;
                }
            } else {
                if (viI2cSdaNonInverted == 0) {
                    IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SDA) | GPIO_AVE_SDA;
                } else {
                    IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SDA;
                }
            }
            start = __OSGetSystemTime();
            while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {} // data set up, ...
            IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SCL) | GPIO_AVE_SCL;
            start = __OSGetSystemTime();
            while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {} // ... clocked, ...
            byte = (u8)(byte << 1);
            IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SCL;                 // ... and clock low
        }

        // ninth clock: hand SDA over to the slave and see whether it answers
        IPC_HW_REGS[IPC_GPIO1BDIR] = (IPC_HW_REGS[IPC_GPIO1BDIR] & ~GPIO_AVE_SDA) | GPIO_AVE_SCL;
        start = __OSGetSystemTime();
        while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {}
        IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SCL) | GPIO_AVE_SCL;
        start = __OSGetSystemTime();
        while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {}

        if (viI2cSdaNonInverted == 1 && ((IPC_HW_REGS[IPC_GPIO1BIN] >> 15) & 1)) {
            // GPIO_AVE_SDA still high: the slave did not acknowledge
            OSRestoreInterrupts(enabled);
            return 0;
        }

        // SDA back to its idle level, driven again, clock low for the next byte
        if (viI2cSdaNonInverted == 0) {
            IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SDA) | GPIO_AVE_SDA;
        } else {
            IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SDA;
        }
        size--;
        IPC_HW_REGS[IPC_GPIO1BDIR] = (IPC_HW_REGS[IPC_GPIO1BDIR] & ~GPIO_AVE_SDA) | (GPIO_AVE_SCL | GPIO_AVE_SDA);
        IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SCL;
    }

    // stop: SDA to its other level, clock high, then release SDA while it stays high
    IPC_HW_REGS[IPC_GPIO1BDIR] = (IPC_HW_REGS[IPC_GPIO1BDIR] & ~GPIO_AVE_SDA) | (GPIO_AVE_SCL | GPIO_AVE_SDA);
    if (viI2cSdaNonInverted == 0) {
        IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SDA) | GPIO_AVE_SDA;
    } else {
        IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SDA;
    }
    start = __OSGetSystemTime();
    while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {}
    IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SCL) | GPIO_AVE_SCL;
    start = __OSGetSystemTime();
    while (OS_TICKS_TO_USEC(__OSGetSystemTime() - start) < 2) {}
    if (viI2cSdaNonInverted == 0) {
        IPC_HW_REGS[IPC_GPIO1BOUT] &= ~GPIO_AVE_SDA;
    } else {
        IPC_HW_REGS[IPC_GPIO1BOUT] = (IPC_HW_REGS[IPC_GPIO1BOUT] & ~GPIO_AVE_SDA) | GPIO_AVE_SDA;
    }
    OSRestoreInterrupts(enabled);
    return 1;
}

void __VISetYUVSEL(u8 value)
{
    /* Program the VI encoder YUV select over I2C, choosing mode based on the current TV format. */
    u8 data[2];

    switch ((s32)OS_TV_FORMAT) {
    case 1:
    case 5:
        viEncoderSignalMode = 2;
        break;
    case 2:
        viEncoderSignalMode = 1;
        break;
    case 0:
        viEncoderSignalMode = 0;
        break;
    default:
        viEncoderSignalMode = 0;
        break;
    }
    data[0] = 1;
    data[1] = (value << 5) | viEncoderSignalMode;
    __VISendI2CData(0xE0, data, 2);
    WaitMicroTime(2);
}

void fn_8005BAEC(u8 value)
{
    /* Sends value to VI encoder register 0x6E over I2C. */
    u8 data[2];

    data[0] = 0x6E;
    data[1] = value;
    __VISendI2CData(0xE0, data, 2);
    WaitMicroTime(2);
}

void __VISetCGMS(void)
{
    /* Send the CGMS (copy generation management system) VBI packet to the GPU encoder over I2C. */
    u8 data[3];

    data[0] = 5;
    data[1] = ((CGMS_B & 0xF) << 2) | (CGMS_W & 3);
    data[2] = CGMS_O;
    __VISendI2CData(0xE0, data, 3);
    WaitMicroTime(2);
}

/* Sends the WSS (wide screen signalling) I2C packet built from the stored WSS
 * bytes; run from the retrace interrupt when the WSS bit of the pending-write
 * mask is set. */
void __VISetWSS(void)
{
    u8 data[3];

    data[0] = 8;                                    // WSS packet
    data[1] = ((WSS_A & 0xF) << 4) | (WSS_P & 0xF); // active format | picture format
    data[2] = ((WSS_C & 7) << 3) | (WSS_S & 7);     // colour format | 35mm letterbox
    __VISendI2CData(0xE0, data, 3);                 // GPU I2C slave
    WaitMicroTime(2);
}

/* Sends the closed-caption I2C packet from the stored caption data bytes. */
void __VISetClosedCaption(void)
{
    u8 data[5];

    data[0] = 0x7A;
    data[1] = lbl_80558FC7 & 0x7F;
    data[2] = lbl_80558FC8 & 0x7F;
    data[3] = lbl_80558FC9 & 0x7F;
    data[4] = lbl_80558FCA & 0x7F;
    __VISendI2CData(0xE0, data, 5);
    WaitMicroTime(2);
}

void __VISetMacrovision(void) {
    u8 *base = (u8*)lbl_80311B50;
    volatile u8 payload0[0x1B], payload1[0x1B], payload2[0x1B], payload3[0x1B];
    volatile u8 payload4[0x1B], payload5[0x1B], payload6[0x1B], payload7[0x1B];
    volatile u8 payload8[0x1B], payload9[0x1B], payload10[0x1B], payload11[0x1B];
    volatile u8 payload12[0x1B];
#define COPY(PAY, SRC) { \
    register volatile u8 *src = (SRC); \
    u32 t7, t6, t5, t4, t3, t2, t1, t0; \
    u8 t8, t9; \
    t0 = src[0]; t1 = src[1]; t2 = src[2]; t3 = src[3]; \
    t4 = src[4]; t5 = src[5]; t6 = src[6]; t7 = src[7]; \
    PAY[1] = t0; t0 = src[8]; PAY[2] = t1; t1 = src[9]; \
    PAY[3] = t2; t2 = src[10]; PAY[4] = t3; t3 = src[11]; \
    PAY[5] = t4; t4 = src[12]; PAY[6] = t5; t5 = src[13]; \
    PAY[7] = t6; t6 = src[14]; PAY[8] = t7; t7 = src[15]; \
    PAY[9] = t0; t0 = src[16]; PAY[10] = t1; t1 = src[17]; \
    PAY[11] = t2; t2 = src[18]; PAY[12] = t3; t3 = src[19]; \
    PAY[13] = t4; t4 = src[20]; PAY[14] = t5; t5 = src[21]; \
    PAY[15] = t6; t6 = src[22]; PAY[16] = t7; t7 = src[23]; \
    t8 = src[24]; t9 = src[25]; \
    PAY[0] = 0x40; \
    PAY[17] = t0; PAY[18] = t1; PAY[19] = t2; PAY[20] = t3; \
    PAY[21] = t4; PAY[22] = t5; PAY[23] = t6; PAY[24] = t7; \
    PAY[25] = t8; PAY[26] = t9; \
    __VISendI2CData(0xE0, (u8*)PAY, 0x1B); \
    WaitMicroTime(2); \
    return; \
}
    switch ((s32)lbl_8055DBEC) {
    case 2:
        switch ((s32)lbl_80558FCC) {
        case 0: COPY(payload0, (volatile u8 *)(base + 0x420));
        case 1: COPY(payload1, (volatile u8 *)(base + 0x474));
        case 2: COPY(payload2, (volatile u8 *)(base + 0x51C));
        case 5: COPY(payload3, (volatile u8 *)(base + 0x4C8));
        default: return;
        }
    case 3:
        switch ((s32)lbl_80558FCC) {
        case 0: COPY(payload4, (volatile u8 *)(base + 0x3CC));
        case 1: COPY(payload5, (volatile u8 *)(base + 0x490));
        case 2: COPY(payload6, (volatile u8 *)(base + 0x538));
        case 5: COPY(payload7, (volatile u8 *)(base + 0x4C8));
        default: return;
        }
    case 4:
        switch ((s32)lbl_80558FCC) {
        case 0: COPY(payload8, (volatile u8 *)(base + 0x420));
        case 1: COPY(payload9, (volatile u8 *)(base + 0x4AC));
        case 2: COPY(payload10, (volatile u8 *)(base + 0x554));
        case 5: COPY(payload11, (volatile u8 *)(base + 0x500));
        default: return;
        }
    case 1: COPY(payload12, (volatile u8 *)lbl_8038F490);
    default: return;
    }
}

void __VISetGammaImm(u8* dataIn)
{
    /* Pack gamma table/coefficients into I2C payload (cmd 0x10) and send to AVE. */
    u8 data[0x22];

    data[0] = 0x10;
    data[1] = ((u32)*(u16*)(dataIn + 0)) >> 8;
    data[2] = *(u16*)(dataIn + 0);
    data[3] = ((u32)*(u16*)(dataIn + 2)) >> 8;
    data[4] = *(u16*)(dataIn + 2);
    data[5] = ((u32)*(u16*)(dataIn + 4)) >> 8;
    data[6] = *(u16*)(dataIn + 4);
    data[7] = ((u32)*(u16*)(dataIn + 6)) >> 8;
    data[8] = *(u16*)(dataIn + 6);
    data[9] = ((u32)*(u16*)(dataIn + 8)) >> 8;
    data[10] = *(u16*)(dataIn + 8);
    data[11] = ((u32)*(u16*)(dataIn + 0xA)) >> 8;
    data[12] = *(u16*)(dataIn + 0xA);
    data[13] = dataIn[0xC];
    data[14] = dataIn[0xD];
    data[15] = dataIn[0xE];
    data[16] = dataIn[0xF];
    data[17] = dataIn[0x10];
    data[18] = dataIn[0x11];
    data[19] = dataIn[0x12];
    data[20] = ((u32)*(u16*)(dataIn + 0x14)) >> 8;
    data[21] = *(u16*)(dataIn + 0x14) & 0xC0;
    data[22] = ((u32)*(u16*)(dataIn + 0x16)) >> 8;
    data[23] = *(u16*)(dataIn + 0x16) & 0xC0;
    data[24] = ((u32)*(u16*)(dataIn + 0x18)) >> 8;
    data[25] = *(u16*)(dataIn + 0x18) & 0xC0;
    data[26] = ((u32)*(u16*)(dataIn + 0x1A)) >> 8;
    data[27] = *(u16*)(dataIn + 0x1A) & 0xC0;
    data[28] = ((u32)*(u16*)(dataIn + 0x1C)) >> 8;
    data[29] = *(u16*)(dataIn + 0x1C) & 0xC0;
    data[30] = ((u32)*(u16*)(dataIn + 0x1E)) >> 8;
    data[31] = *(u16*)(dataIn + 0x1E) & 0xC0;
    data[32] = ((u32)*(u16*)(dataIn + 0x20)) >> 8;
    data[33] = *(u16*)(dataIn + 0x20) & 0xC0;
    __VISendI2CData(0xE0, data, 0x22);
    WaitMicroTime(2);
}

/* Push a stored gamma-correction table to the GPU encoder over I2C.
 * lbl_8055DBE8 selects which 0x22-byte table in lbl_80311B50 to use; run from
 * the retrace interrupt when the gamma bit of the pending-write mask is set. */
void fn_8005CB70(void)
{
	__VISetGammaImm((u8*)&lbl_80311B50 + lbl_8055DBE8 * GAMMA_TABLE_STRIDE);
}

/* Configure the VI trap filter via I2C: disable filter when lbl_80558FD0 is 1, else enable. */
void __VISetTrapFilter(void)
{
    u8 data[2];

    data[0] = 3;
    if (lbl_80558FD0[0] == 1) {
        data[1] = 0;
    } else {
        data[1] = 1;
    }
    __VISendI2CData(0xE0, data, 2);
    WaitMicroTime(2);
}

void __VISetRGBOverDrive(void)
{
    /* Configure AVE RGB overdrive via I2C register 0x0A. */
    u8 cmd[2];

    if ((s32)viEncoderSignalMode == 3) {
        cmd[0] = 10;
        cmd[1] = (lbl_8055DBE4 * 2) | 1;
        __VISendI2CData(0xE0, cmd, 2);
        WaitMicroTime(2);
    } else {
        cmd[0] = 10;
        cmd[1] = 0;
        __VISendI2CData(0xE0, cmd, 2);
        WaitMicroTime(2);
    }
}

#pragma dont_inline on
void viSetEncoderMode3(void)
{
    /* Set encoder mode 3 and send the corresponding I2C control packet. */
    u8 data[2];

    viEncoderSignalMode = 3;
    data[0] = 1;
    data[1] = 3;
    __VISendI2CData(0xE0, data, 2);
    WaitMicroTime(2);
}

void __VISetRevolutionModeSimple(void)
{
  u8 a[2];
  u8 b[2];
  u8 c[2];
  u8 d[3];
  u8 e[2];
  u8 f[3];
  u8 g[3];
  u8 h[5];
  u8 j[2];
  u8 k[2];
  volatile u8 i[27];
  u8 value;
  value = 1;
  a[0] = 0x6a;
  a[1] = value;
  __VISendI2CData(0xe0, a, 2);
  WaitMicroTime(2);
  b[0] = 0x65;
  b[1] = value;
  __VISendI2CData(0xe0, b, 2);
  WaitMicroTime(2);
  __VISetYUVSEL((u8) getComponentCableStatus());
  value = 0;
  c[0] = value;
  c[1] = value;
  __VISendI2CData(0xe0, c, 2);
  WaitMicroTime(2);
  d[0] = 0x71;
  d[1] = 0x8e;
  d[2] = 0x8e;
  __VISendI2CData(0xe0, d, 3);
  WaitMicroTime(2);
  e[0] = 2;
  e[1] = 7;
  __VISendI2CData(0xe0, e, 2);
  WaitMicroTime(2);
  lbl_80558FC0 = value;
  lbl_80558FC1 = value;
  lbl_80558FC2 = value;
  f[0] = 5;
  f[1] = value;
  f[2] = value;
  __VISendI2CData(0xe0, f, 3);
  WaitMicroTime(2);
  if (((lbl_80558FC3 || lbl_80558FC4) || lbl_80558FC5) || lbl_80558FC6)
  {
    lbl_80558FC3 = 0;
    lbl_80558FC4 = 0;
    lbl_80558FC5 = 0;
    lbl_80558FC6 = 0;
    lbl_8055DBE0 |= 2;
  }
  g[0] = 8;
  g[1] = ((lbl_80558FC4 & 15) << 4) | (lbl_80558FC3 & 15);
  g[2] = ((lbl_80558FC6 & 7) << 3) | (lbl_80558FC5 & 7);
  __VISendI2CData(0xe0, g, 3);
  WaitMicroTime(2);
  if (((lbl_80558FC7 || lbl_80558FC8) || lbl_80558FC9) || lbl_80558FCA)
  {
    lbl_80558FC7 = 0;
    lbl_80558FC8 = 0;
    lbl_80558FC9 = 0;
    lbl_80558FCA = 0;
    lbl_8055DBE0 |= 4;
  }
  h[0] = 0x7a;
  h[1] = lbl_80558FC7 & 127;
  h[2] = lbl_80558FC8 & 127;
  h[3] = lbl_80558FC9 & 127;
  h[4] = lbl_80558FCA & 127;
  __VISendI2CData(0xe0, h, 5);
  WaitMicroTime(2);
  {
    register volatile u8 *src = (volatile u8 *) lbl_8038F490;
    u32 t7, t6, t5, t4, t3, t2, t1, t0;
    u8 t8, t9;
    value = 0x40;
    t0 = src[0]; t1 = src[1]; t2 = src[2]; t3 = src[3];
    t4 = src[4]; t5 = src[5]; t6 = src[6]; t7 = src[7];
    i[1] = t0; t0 = src[8]; i[2] = t1; t1 = src[9];
    i[3] = t2; t2 = src[10]; i[4] = t3; t3 = src[11];
    i[5] = t4; t4 = src[12]; i[6] = t5; t5 = src[13];
    i[7] = t6; t6 = src[14]; i[8] = t7; t7 = src[15];
    i[9] = t0; t0 = src[16]; i[10] = t1; t1 = src[17];
    i[11] = t2; t2 = src[18]; i[12] = t3; t3 = src[19];
    i[13] = t4; t4 = src[20]; i[14] = t5; t5 = src[21];
    i[15] = t6; t6 = src[22]; i[16] = t7; t7 = src[23];
    t8 = src[24]; t9 = src[25];
    i[0] = value;
    i[17] = t0; i[18] = t1; i[19] = t2; i[20] = t3;
    i[21] = t4; i[22] = t5; i[23] = t6; i[24] = t7;
    i[25] = t8; i[26] = t9;
  }
  __VISendI2CData(0xe0, (u8 *) i, 27);
  WaitMicroTime(2);
  if (((s32) lbl_8055DBE4) != 1)
  {
    lbl_8055DBE4 = 1;
    lbl_8055DBE0 |= 0x40;
  }
  if (((s32) viEncoderSignalMode) == 3)
  {
    j[0] = 10;
    j[1] = (lbl_8055DBE4 << 1) | 1;
    __VISendI2CData(0xe0, j, 2);
    WaitMicroTime(2);
  }
  else
  {
    j[0] = 10;
    j[1] = 0;
    __VISendI2CData(0xe0, j, 2);
    WaitMicroTime(2);
  }
  k[0] = 3;
  k[1] = 1;
  __VISendI2CData(0xe0, k, 2);
  WaitMicroTime(2);
  __VISetGammaImm(lbl_80311B50 + 0x154);
}

#pragma dont_inline reset
typedef unsigned short undefined2;

#include <revolution/VI/vi_data_gamma.inc>
