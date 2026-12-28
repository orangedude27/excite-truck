#include <types.h>
#include <revolution/OS/OSHardware.h>
#include <revolution/OS/OSMemory.h>
#include <revolution/BASE/PPCArch.h>
#include <revolution/OS/OSContext.h>

void __OSDBJUMPSTART(void);
void __OSDBJUMPDEST(void);
void __OSDBJUMPEND(void);
void __OSEVStart(void);
void __DBVECTOR(void);
void __OSEVSetNumber(void);
void __OSEVEnd(void);

unsigned int __OSRebootParams[8];
char DriveInfo[0x20];
static u8 DriveBlock[0x30];

extern BOOL __OSInIPL;
extern const char lbl_80558F0C[4];

extern void *memcpy(void *, const void *, unsigned int);
extern void **OSExceptionTable_8055D9D0;
extern void OSReport(const char *, ...);
extern u32 OSGetConsoleType(void);
extern u32 OSGetConsoleSimulatedMem1Size(void);
extern u32 OSGetConsoleSimulatedMem2Size(void);
extern void *OSGetMEM1ArenaLo(void);
extern void *OSGetMEM1ArenaHi(void);
extern void *OSGetMEM2ArenaLo(void);
extern void *OSGetMEM2ArenaHi(void);

#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
const char *__OSVersion = "<< RVL_SDK - OS \trelease build: Sep 21 2006 14:32:13 (0x4200_60422) >>";
#pragma pop

// Copy of <revolution/OS/OS.h>'s OSConsoleType.  This unit keeps its own
// because OS.h also declares __OSGetIOSRev(OSIOSRev*), which this file
// declares as taking a void*.  Top nibble of the type picks the kind of
// hardware: 0 = retail RVL board, 1 = emulator/dev (OS_CONSOLE_MASK_EMU),
// 2 = TDEV; the low byte is the board revision (0x1x = "1", 0x2x = "2").
typedef enum {
    OS_CONSOLE_MASK = 0xF0000000,
    OS_CONSOLE_MASK_RVL = 0x00000000,
    OS_CONSOLE_MASK_EMU = 0x10000000,
    OS_CONSOLE_MASK_TDEV = 0x20000000,

    OS_CONSOLE_RVL_PP_1 = 0x00000011,
    OS_CONSOLE_RVL_PP_2_1 = 0x00000012,
    OS_CONSOLE_RVL_PP_2_2 = 0x00000020,

    OS_CONSOLE_RVL_EMU = 0x10000008,
    OS_CONSOLE_NDEV_1_0 = 0x10000010,
    OS_CONSOLE_NDEV_1_1 = 0x10000011,
    OS_CONSOLE_NDEV_1_2 = 0x10000012,
    OS_CONSOLE_NDEV_2_0 = 0x10000020,
    OS_CONSOLE_NDEV_2_1 = 0x10000021
} OSConsoleType_Report;

// Copy of <revolution/OS/OS.h>'s OSIOSRev, for the same reason as the enum
// above.  The Starlet's firmware version reaches the game as four bytes, one
// per field: an id (idHi.idLo), then a major and a minor number.
typedef struct {
    u8 idHi;      // at 0x0
    u8 idLo;      // at 0x1
    u8 verMajor;  // at 0x2
    u8 verMinor;  // at 0x3
    u8 buildMon;  // at 0x4
    u8 buildDay;  // at 0x5
    u16 buildYear;  // at 0x6
} OSIOSRev_Report;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/*
 * __OSGetIOSRev - ask the Starlet which firmware it is running.
 *
 * The boot program left the running IOS's version in MEM1 at
 * OS_IOS_VERSION, one byte per field (idHi.idLo.verMajor.verMinor), and the
 * date that firmware was built at OS_IOS_BUILD_DATE: month, day and year,
 * the day in BCD and the year counted from 2000.  Both are read through the
 * uncached mirror of MEM1, so no stale cache line can hide what the boot
 * program wrote.  Callers use the answer to refuse to run on firmware that
 * is too old for them (NWC24 wants 0.7.6 or newer).
 */
void __OSGetIOSRev(OSIOSRev_Report *rev) {
    u32 version = *(u32 *)OSPhysicalToUncached(OS_PHYS_IOS_VERSION);
    u32 builddate = *(u32 *)OSPhysicalToUncached(OS_PHYS_IOS_BUILD_DATE);

    rev->idHi = version >> 24;
    rev->idLo = (version >> 16) & 0xFF;
    rev->verMajor = (version >> 8) & 0xFF;
    rev->buildMon = (builddate >> 16) & 0xFF;
    rev->buildDay = ((builddate >> 12) & 0xF) * 10 + ((builddate >> 8) & 0xF);
    rev->buildYear = (builddate & 0xFF) + 2000;
    rev->verMinor = version;
}

/*
 * OSGetConsoleType - what kind of hardware is this running on?
 *
 * Returns an OSConsoleType.  Normally that is just the value the boot info
 * left in its consoleType field (OSInit points BootInfo_8055D9F8 at
 * OS_BOOT_INFO, i.e. the boot ROM's info block in MEM1).  When there is no
 * boot info to ask, the type is worked out here instead: the DVD drive's
 * device code says whether a real drive is fitted (its "read" bit set means
 * a retail drive, so the answer carries no OS_CONSOLE_MASK_EMU bit), and the
 * Hollywood revision picks the board revision - 0-2 are the "1" boards,
 * 0x10-0x11 the "2" boards, and anything newer counts as the newest one.
 * With no usable drive either, 64MB of MEM2 means a retail board and less
 * means an emulator/dev board.
 */
u32 OSGetConsoleType(void) {
    extern void *BootInfo_8055D9F8;
    u32 hollywood;
    u32 mem2size;
    u32 deviceCode;

    if (BootInfo_8055D9F8 == 0 ||
        ((OSBootInfo*)BootInfo_8055D9F8)->consoleType == 0) {
        return 0x10000002;  // no boot info: dev board
    }

    deviceCode = OS_DVD_DEVICE_CODE;
    hollywood = OS_HOLLYWOOD_REV;

    if (deviceCode & DVD_DEVICE_CODE_READ) {
        // Re-read the code: only a drive that answers tells us anything.
        switch (OS_DVD_DEVICE_CODE & ~DVD_DEVICE_CODE_READ) {
        case 0x0002:
        case 0x0003:
        case 0x0203:
            // Retail drive: retail (RVL) board types.
            switch (hollywood) {
            case 0x00000000:
                return 0x00000010;
            case 0x00000001:
                return OS_CONSOLE_RVL_PP_1;
            case 0x00000002:
                return OS_CONSOLE_RVL_PP_2_1;
            case 0x00000010:
                return OS_CONSOLE_RVL_PP_2_2;
            case 0x00000011:
                return 0x00000021;
            }

            if (hollywood > 0x00000011) {
                return 0x00000021;
            }

        case 0x0202:
        case 0x0201:
            // Dev drive: same boards, flagged as emulator/dev hardware.
            switch (hollywood) {
            case 0x00000000:
                return OS_CONSOLE_NDEV_1_0;
            case 0x00000001:
                return OS_CONSOLE_NDEV_1_1;
            case 0x00000002:
                return OS_CONSOLE_NDEV_1_2;
            case 0x00000010:
                return OS_CONSOLE_NDEV_2_0;
            case 0x00000011:
                return OS_CONSOLE_NDEV_2_1;
            }

            if (hollywood > 0x00000011) {
                return OS_CONSOLE_NDEV_2_1;
            }
        }
    }

    // No drive to ask: the MEM2 size tells retail from emulator.
    mem2size = OSGetPhysicalMem2Size();

    switch (hollywood) {
    case 0x00000000:
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return 0x00000010;
        }
        return OS_CONSOLE_NDEV_1_0;
    case 0x00000001:
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return OS_CONSOLE_RVL_PP_1;
        }
        return OS_CONSOLE_NDEV_1_1;
    case 0x00000002:
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return OS_CONSOLE_RVL_PP_2_1;
        }
        return OS_CONSOLE_NDEV_1_2;
    case 0x00000010:
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return OS_CONSOLE_RVL_PP_2_2;
        }
        return OS_CONSOLE_NDEV_2_0;
    case 0x00000011:
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return 0x00000021;
        }
        return OS_CONSOLE_NDEV_2_1;
    }

    if (hollywood > 0x00000011) {
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return 0x00000021;
        }
        return OS_CONSOLE_NDEV_2_1;
    }

    return ((OSBootInfo*)BootInfo_8055D9F8)->consoleType;
}

extern unsigned int OSGetResetCode(void);
extern unsigned int OSGetArenaHi(void);
extern unsigned int OSGetArenaLo(void);
extern void DCZeroRange(const void *, unsigned int);
extern void DCFlushRange(unsigned int, unsigned int);
extern unsigned int __OSRebootParams[];
static inline unsigned int AddBaseOffset(unsigned int base, unsigned int offset);

static inline void ClearMEM2Range(void *mem, u32 size) {
    void *flush = (0x40000 < size) ? (u8 *)((u32)mem + (size - 0x40000)) : mem;
    DCZeroRange(mem, size);
    DCFlushRange((u32)flush, 0x40000);
}
#pragma push
#pragma scheduling invalid_target
void ClearArena(void) {
#define regionStart __OSRebootParams[3] /* void*: start of the region to keep */
#define regionEnd   __OSRebootParams[4] /* void*: end of the region to keep */
    /* Zero the MEM1 arena the title is about to run in.  A reboot can hand a
     * region over to the next title (the channel menu sets it in the exec
     * parameters): the arena before regionStart and after regionEnd is cleared
     * and that region is left alone.  On a cold reset, or when no region was
     * handed over (or it is not in MEM1), the whole arena is cleared. */
    void *keepEnd;

    if ((OSGetResetCode() >> 31) == 0) {
        ClearMEM2Range((void *)OSGetArenaLo(), OSGetArenaHi() - OSGetArenaLo());
        return;
    }

    if (regionStart == 0 || !OSIsMEM1Region(regionStart)) {
        ClearMEM2Range((void *)OSGetArenaLo(), OSGetArenaHi() - OSGetArenaLo());
        return;
    }

    if (OSGetArenaLo() >= regionStart)
        return;

    if (OSGetArenaHi() <= regionStart) {
        ClearMEM2Range((void *)OSGetArenaLo(), OSGetArenaHi() - OSGetArenaLo());
        return;
    }

    ClearMEM2Range((void *)OSGetArenaLo(), regionStart - OSGetArenaLo());

    keepEnd = (void *)regionEnd;
    if (OSGetArenaHi() > (u32)keepEnd) {
        ClearMEM2Range(keepEnd, OSGetArenaHi() - (u32)keepEnd);
    }
#undef regionStart
#undef regionEnd
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
void ClearMEM2Arena(void) {
#define regionStart __OSRebootParams[3] /* void*: start of the region to keep */
#define regionEnd   __OSRebootParams[4] /* void*: end of the region to keep */
    /* Zero the MEM2 arena the title is about to run in.  A reboot can hand a
     * region over to the next title (the exec parameters): the arena before
     * regionStart and after regionEnd is cleared and that region is left alone.
     * On a cold reset, or when no region was handed over (or it is not in MEM2),
     * the whole arena is cleared. */
    void *keepEnd;

    if ((OSGetResetCode() >> 31) == 0) {
        ClearMEM2Range(OSGetMEM2ArenaLo(), (u32)OSGetMEM2ArenaHi() - (u32)OSGetMEM2ArenaLo());
        return;
    }

    if (regionStart == 0 || (regionStart & 0x30000000) != 0x10000000) {
        ClearMEM2Range(OSGetMEM2ArenaLo(), (u32)OSGetMEM2ArenaHi() - (u32)OSGetMEM2ArenaLo());
        return;
    }

    if ((u32)OSGetMEM2ArenaLo() >= regionStart)
        return;

    if ((u32)OSGetMEM2ArenaHi() <= regionStart) {
        ClearMEM2Range(OSGetMEM2ArenaLo(), (u32)OSGetMEM2ArenaHi() - (u32)OSGetMEM2ArenaLo());
        return;
    }

    ClearMEM2Range(OSGetMEM2ArenaLo(), regionStart - (u32)OSGetMEM2ArenaLo());

    keepEnd = (void *)regionEnd;
    if ((u32)OSGetMEM2ArenaHi() > (u32)keepEnd) {
        ClearMEM2Range(keepEnd, (u32)OSGetMEM2ArenaHi() - (u32)keepEnd);
    }
#undef regionStart
#undef regionEnd
}
#pragma pop
void InquiryCallback(s32 result, struct DVDCommandBlock* block) {
    /* DVD inquiry completion: on a successful (idle) transfer publish the drive's
       device code from DriveInfo with the "code read" flag (0x8000) set; for any
       other state publish the fallback device code 0x0001 instead. */
    switch (*(u32*)((u8*)block + 0xC)) {
    case 0:
        *(u16*)0x800030E6 = *(u16*)(DriveInfo + 2) | 0x8000;
        break;
    default:
        *(u16*)0x800030E6 = 1;
        break;
    }
}
#pragma small_data on
extern const char lbl_80558F04[];
#pragma small_data on
extern const char lbl_80558F04[6];
#pragma small_data on

#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
void ReportOSInfo_8004AA40(void) {
    extern char lbl_80303E08[];
    u32 type;
    u32 tdev;
    u32 version;
    register u32 builddate;
    char *base;

    base = lbl_80303E08;
    OSReport(base + 0x48);
    OSReport(base + 0x58, base + 0x70, base + 0x7C);
    OSReport(base + 0x88);
    type = OSGetConsoleType();
    switch (type & OS_CONSOLE_MASK) {
    case OS_CONSOLE_MASK_RVL:
        switch (type) {
        case OS_CONSOLE_RVL_PP_1:
            OSReport(base + 0x98);
            break;
        case OS_CONSOLE_RVL_PP_2_1:
            OSReport(base + 0xB0);
            break;
        case OS_CONSOLE_RVL_PP_2_2:
            OSReport(base + 0xCC);
            break;
        default:
            OSReport(base + 0xE8, type);
            break;
        }
        break;
    case OS_CONSOLE_MASK_EMU:
        switch (type) {
        case OS_CONSOLE_NDEV_2_1:
            OSReport(base + 0xF4);
            break;
        case OS_CONSOLE_NDEV_2_0:
            OSReport(base + 0x100);
            break;
        case OS_CONSOLE_NDEV_1_2:
            OSReport(base + 0x10C);
            break;
        case OS_CONSOLE_NDEV_1_1:
            OSReport(base + 0x118);
            break;
        case OS_CONSOLE_NDEV_1_0:
            OSReport(base + 0x124);
            break;
        case OS_CONSOLE_RVL_EMU:
            OSReport(base + 0x130);
            break;
        default:
            OSReport(base + 0x148, type);
            break;
        }
        break;
    case OS_CONSOLE_MASK_TDEV:
        tdev = type & 0x0FFFFFFF;
        OSReport(base + 0x164, tdev - 3);
        break;
    default:
        OSReport(lbl_80558F04, type);
        break;
    }

    version = *(u32 *)0xC0003140;
    builddate = *(u32 *)0xC0003144;
    OSReport(base + 0x180, (version >> 16) & 0xFF, (version >> 8) & 0xFF, version & 0xFF);
    {
        u32 day_hi = (builddate >> 12) & 0xF;
        u32 year_lo = builddate & 0xFF;
        u32 day_hi_10 = day_hi * 10;
        u32 day_lo = (builddate >> 8) & 0xF;
        u16 year = year_lo + 2000;
        u8 day = day_lo + day_hi_10;
        u8 mon = (builddate >> 16) & 0xFF;
        OSReport(base + 0x19C, mon, day, year);
    }

    OSReport(base + 0x1A8, (OSGetConsoleSimulatedMem1Size() + OSGetConsoleSimulatedMem2Size()) >> 20);
    OSReport(base + 0x1B8, OSGetMEM1ArenaLo(), OSGetMEM1ArenaHi());
    OSReport(base + 0x1D4, OSGetMEM2ArenaLo(), OSGetMEM2ArenaHi());
}
#pragma pool_strings on
extern BOOL AreWeInitialized_8055D9CC;
extern u32 BI2DebugFlagHolder_8055D9F0;
extern u32* BI2DebugFlag_8055D9F4;
extern void* BootInfo_8055D9F8;
extern u32 __PADSpec;
extern u64 __OSStartTime;
extern u64 __OSGetSystemTime(void);
extern u8 __ArenaLo[];
extern u8 __ArenaHi[];
extern u8 _stack_addr[];
extern BOOL __OSInNandBoot;
extern BOOL __OSIsGcam;
extern BOOL __OSInReboot;
extern BOOL __DVDLongFileNameFlag;
extern void OSExceptionInit(void);
extern void ClearMEM2Arena(void);
extern void __OSInitIPCBuffer(void);
extern void __OSInitSystemCall(void);
extern void __OSInitAlarm(void);
extern void __OSModuleInit(void);
extern void __OSInterruptInit(void);
extern void __OSContextInit(void);
extern void __OSCacheInit(void);
extern void EXIInit(void);
extern void SIInit(void);
extern void __OSInitSram(void);
extern void __OSThreadInit(void);
extern void __OSInitAudioSystem(void);
extern void PPCMtmmcr0(u32);
extern void PPCMtmmcr1(u32);
extern void PPCMtpmc1(u32);
extern void PPCMtpmc2(u32);
extern void PPCMtpmc3(u32);
extern void PPCMtpmc4(u32);
extern void PPCMthid4(u32);
extern void PPCDisableSpeculation(void);
extern u32 PPCMfhid2(void);
extern void PPCMthid2(u32);
extern void PPCSetFpNonIEEEMode(void);
extern void __OSInitMemoryProtection(void);
extern void EnableMetroTRKInterrupts(void);
extern void OSEnableInterrupts(void);
extern void IPCCltInit(void);
extern void __OSInitSTM(void);
extern void SCInit(void);
extern u32 SCCheckStatus(void);
extern void DVDInit(void);
extern void DCInvalidateRange(void*, u32);
struct DVDCommandBlock;
struct DVDDriveInfo;
extern BOOL DVDInquiryAsync(struct DVDCommandBlock*, struct DVDDriveInfo*, void (*)(s32, struct DVDCommandBlock*));
extern void InquiryCallback(s32, struct DVDCommandBlock*);
extern void __OSStartPlayRecord(void);
extern void OSSetMEM1ArenaLo(void*);
extern void OSSetMEM1ArenaHi(void*);
extern void OSSetMEM2ArenaLo(void*);
extern void OSSetMEM2ArenaHi(void*);
extern void OSPanic(const char*, s32, const char*, ...);
extern char lbl_80303E08[];
extern char lbl_80558F10[8];
void OSInit(void) {
    char* msg = lbl_80303E08;
    OSBI2* bi2;
    void* mem1lo;
    void* mem1hi;
    void* mem2lo;
    void* mem2hi;

    if (AreWeInitialized_8055D9CC == 0) {
        AreWeInitialized_8055D9CC = 1;
        __OSStartTime = __OSGetSystemTime();
        OSDisableInterrupts();
        __OSGetExecParams(__OSRebootParams);
        PPCMtmmcr0(0);
        PPCMtmmcr1(0);
        PPCMtpmc1(0);
        PPCMtpmc2(0);
        PPCMtpmc3(0);
        PPCMtpmc4(0);
        PPCMthid4(0x83900000);
        PPCDisableSpeculation();
        PPCSetFpNonIEEEMode();
        BootInfo_8055D9F8 = (OSBootInfo*)0x80000000;
        BI2DebugFlag_8055D9F4 = NULL;
        __DVDLongFileNameFlag = 0;
        bi2 = *(OSBI2**)OSPhysicalToCached(OS_PHYS_DVD_BI2);
        if (bi2 != NULL) {
            BI2DebugFlag_8055D9F4 = &bi2->debugFlag;
            __PADSpec = bi2->padSpec;
            *(u8*)OSPhysicalToCached(OS_PHYS_BI2_DEBUG_FLAG) = *BI2DebugFlag_8055D9F4;
            *(u8*)OSPhysicalToCached(OS_PHYS_PAD_SPEC) = __PADSpec;
        } else if (((OSBootInfo*)BootInfo_8055D9F8)->arenaHi != NULL) {
            BI2DebugFlagHolder_8055D9F0 = *(u8*)0x800030E8;
            BI2DebugFlag_8055D9F4 = &BI2DebugFlagHolder_8055D9F0;
            __PADSpec = *(u8*)0x800030E9;
        }
        __DVDLongFileNameFlag = 1;
        mem1lo = *(void**)OSPhysicalToCached(OS_PHYS_USABLE_MEM1_START);
        if (mem1lo == NULL) {
            if (((u32)__ArenaLo & 0x30000000) == 0) {
                mem1lo = ((OSBootInfo*)BootInfo_8055D9F8)->arenaLo == NULL
                            ? __ArenaLo
                            : *(void**)((u8*)BootInfo_8055D9F8 + 0x30);
                if (*(void**)((u8*)*(void * volatile *)&BootInfo_8055D9F8 + 0x30) == NULL &&
                    BI2DebugFlag_8055D9F4 != NULL && *BI2DebugFlag_8055D9F4 < 2) {
                    mem1lo = (void*)(((u32)_stack_addr + 0x1F) & 0xFFFFFFE0);
                }
            } else {
                mem1lo = (void*)0x80004000;
            }
        }
        OSSetMEM1ArenaLo(mem1lo);
        mem1hi = *(void**)OSPhysicalToCached(OS_PHYS_USABLE_MEM1_END);
        if (mem1hi == NULL) {
            mem1hi = ((OSBootInfo*)BootInfo_8055D9F8)->arenaHi;
            if (mem1hi == NULL) {
                mem1hi = __ArenaHi;
            }
        }
        OSSetMEM1ArenaHi(mem1hi);
        mem2lo = *(void**)0x80003124;
        if (mem2lo != NULL) {
            if (((u32)__ArenaLo & 0x30000000) == 0x10000000) {
                mem2lo = __ArenaLo;
                if (BI2DebugFlag_8055D9F4 != NULL && *BI2DebugFlag_8055D9F4 < 2) {
                    mem2lo = (void*)(((u32)_stack_addr + 0x1F) & 0xFFFFFFE0);
                }
            } else if ((u32)mem2lo >= 0x90000000 && (u32)mem2lo < 0x90000800) {
                mem2lo = (void*)0x90000800;
            }
            OSSetMEM2ArenaLo(mem2lo);
        }
        mem2hi = *(void**)0x80003128;
        if (mem2hi != NULL) {
            OSSetMEM2ArenaHi(mem2hi);
        }
        __OSInitIPCBuffer();
        OSExceptionInit();
        __OSInitSystemCall();
        __OSInitAlarm();
        __OSModuleInit();
        __OSInterruptInit();
        __OSContextInit();
        __OSCacheInit();
        EXIInit();
        SIInit();
        __OSInitSram();
        __OSThreadInit();
        __OSInitAudioSystem();
        PPCMthid2(PPCMfhid2() & 0xBFFFFFFF);
        if (__OSInIPL == 0) {
            __OSInitMemoryProtection();
        }
        ReportOSInfo_8004AA40();
        OSReport(lbl_80558F0C, __OSVersion);
        if (BI2DebugFlag_8055D9F4 != NULL && *BI2DebugFlag_8055D9F4 >= 2) {
            EnableMetroTRKInterrupts();
        }
        ClearArena();
        ClearMEM2Arena();
        OSEnableInterrupts();
        IPCCltInit();
        if (__OSInNandBoot == 0 && __OSInReboot == 0) {
            __OSInitSTM();
            SCInit();
            while (SCCheckStatus() == 1) {
            }
        }
        if (__OSInIPL == 0) {
            switch (*(u8*)0x8000315C) {
            case 0x81:
                OSReport(msg + 0x258);
                OSPanic(lbl_80558F10, 0x44E, msg + 0x2A8);
                break;
            case 0x80:
            default:
                break;
            }
            switch (*(u8*)0x8000315D) {
            case 0x81:
                OSReport(msg + 0x2C0);
                OSPanic(lbl_80558F10, 0x460, msg + 0x2A8);
                break;
            case 0x80:
            default:
                break;
            }
            DVDInit();
            if (__OSIsGcam != 0) {
                *(volatile u16*)0x800030E6 = 0x9000;
            } else if (*(volatile u16*)0x800030E6 == 0) {
                DCInvalidateRange(DriveInfo, 0x20);
                DVDInquiryAsync((void*)DriveBlock, (void*)DriveInfo, InquiryCallback);
            }
        }
        if (__OSInIPL == 0 && __OSInNandBoot == 0 && __OSInReboot == 0) {
            __OSStartPlayRecord();
        }
    }
}

extern void DBPrintf(const char *, ...);
extern u32 __DBIsExceptionMarked(u8);
extern void *memcpy(void *, const void *, unsigned int);
extern void DCFlushRangeNoSync(const void *, u32);
extern void ICInvalidateRange(const void *, u32);
extern void __OSDBINTSTART(void);
extern void __OSDBINTEND(void);
extern void *__OSSetExceptionHandler(u8, void *);
extern void OSDefaultExceptionHandler(u8, void *);
static const u32 __OSExceptionLocations[15] = {
    0x0100, 0x0200, 0x0300, 0x0400, 0x0500, 0x0600, 0x0700, 0x0800,
    0x0900, 0x0C00, 0x0D00, 0x0F00, 0x1300, 0x1400, 0x1700};
#pragma use_lmw_stmw off
// Install the OS exception vectors and the debugger (TRK) integrator hook.
// Patches the "set exception number" instruction per vector, points each of the
// 15 exception slots at the debugger or a nop-filled stub, and seeds the
// exception handler table with OSDefaultExceptionHandler.
void OSExceptionInit(void) {
    char *msgBase;
    u8 i;
    register u32 *pInst;
    u32 inst;
    void *vectorCode;
    u32 vectorSize;
    u32 *exceptionLocations;
    u32 *dst;
    long j;
    register u32 *code;
    pInst = (u32 *)__OSEVSetNumber;
    inst = *pInst;
    vectorCode = (void *)__OSEVStart;
    msgBase = lbl_80303E08;
    vectorSize = (u32)__OSEVEnd - (u32)__OSEVStart;
    dst = (u32 *)0x80000060;
    if (*dst == 0) {
        DBPrintf(msgBase + 0x354);
        memcpy(dst, (void *)__OSDBINTSTART, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        DCFlushRangeNoSync(dst, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        __sync();
        ICInvalidateRange(dst, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
    }
    exceptionLocations = (u32 *)(msgBase + 0x318);
    for (i = 0; i < 15; i++) {
        if (BI2DebugFlag_8055D9F4 != 0 && *BI2DebugFlag_8055D9F4 >= 2 && __DBIsExceptionMarked(i)) {
            DBPrintf(msgBase + 0x370, (u8)i);
        } else {
            *pInst = inst | i;
            if (__DBIsExceptionMarked(i)) {
                DBPrintf(msgBase + 0x3a0, (u8)i);
                memcpy((void *)__DBVECTOR, (void *)__OSDBINTEND, (u32)__OSDBJUMPEND - (u32)__OSDBINTEND);
            } else {
                code = (u32 *)__DBVECTOR;
                for (j = 0; j < (u32)__OSDBJUMPEND - (u32)__OSDBINTEND; j += 4, code++) {
                    *code = 0x60000000;
                }
            }
            dst = (u32 *)(0x80000000 + exceptionLocations[i]);
            memcpy(dst, vectorCode, vectorSize);
            DCFlushRangeNoSync(dst, vectorSize);
            __sync();
            ICInvalidateRange(dst, vectorSize);
        }
    }
    OSExceptionTable_8055D9D0 = (void **)0x80003000;
    for (i = 0; i < 15; i++) {
        OSExceptionTable_8055D9D0[i] = (void *)OSDefaultExceptionHandler;
    }
    *pInst = inst;
    DBPrintf(msgBase + 0x3d0);
}
void __OSDBIntegrator(void) {
    register volatile unsigned int *base = (volatile unsigned int *)0x40;
    base[3] = 0;
    base[2] |= 0x80000000;
    PPCMtmsr(0x30);
}

asm void __OSDBJump(void) {
    nofralloc
    entry __OSDBJUMPSTART
    bl __OSDBJUMPDEST
    entry __OSDBJUMPEND
}

#pragma small_data on
void *__OSSetExceptionHandler(u8 type, void *handler) {
    /* Install 'handler' for exception 'type' in the OS exception table and return the previous handler. */
    void *old = OSExceptionTable_8055D9D0[type];
    OSExceptionTable_8055D9D0[type] = handler;
    return old;
}

extern void **OSExceptionTable_8055D9D0;
#pragma small_data on
/* Return the exception handler installed for exception 'type'. */
void *__OSGetExceptionHandler(u8 type) {
    return OSExceptionTable_8055D9D0[type];
}

void OSDefaultExceptionHandler(u8 exception, void *context);
asm void OSExceptionVector(void) {
    nofralloc
    entry __OSEVStart
    mtsprg0 r4
    lwz r4, 0x000000C0(0)
    stw r3, OSContext.gprs[3](r4)
    mfsprg0 r3
    stw r3, OSContext.gprs[4](r4)
    stw r5, OSContext.gprs[5](r4)
    lhz r3, OSContext.state(r4)
    ori r3, r3, 0x2
    sth r3, OSContext.state(r4)
    mfcr r3
    stw r3, OSContext.cr(r4)
    mflr r3
    stw r3, OSContext.lr(r4)
    mfctr r3

    entry __OSDBJUMPDEST

    stw r3, OSContext.ctr(r4)
    mfxer r3
    stw r3, OSContext.xer(r4)
    mfsrr0 r3
    stw r3, OSContext.srr0(r4)
    mfsrr1 r3
    stw r3, OSContext.srr1(r4)
    mr r5, r3

    entry __DBVECTOR

    nop
    mfmsr r3
    ori r3, r3, (MSR_IR | MSR_DR)
    mtsrr1 r3

    entry __OSEVSetNumber

    li r3, 0
    lwz r4, 0x000000D4(r0)
    rlwinm. r5, r5, 0, 30, 30
    bne lbl_800ECF70
    lis r5, OSDefaultExceptionHandler@ha;
    addi r5, r5, OSDefaultExceptionHandler@l;
    mtsrr0 r5
    rfi

lbl_800ECF70:
    rlwinm r5, r3, 2, 22, 29
    lwz r5, 0x3000(r5)
    mtsrr0 r5
    rfi

    entry __OSEVEnd

    nop
}

extern void __OSUnhandledException(u8, void *, u32, u32);

/* Default exception handler for the OS exception vector table: save the GPRs,
   graphics quantisation registers (GQR1-7) and DSI/DAR into the context block,
   then tail-call __OSUnhandledException to report and handle the fault. */

asm void OSDefaultExceptionHandler(u8 exception, void *context) {
    nofralloc
    stw r0, OSContext.gprs[0](r4)
    stw r1, OSContext.gprs[1](r4)
    stw r2, OSContext.gprs[2](r4)
    stmw r6, OSContext.gprs[6](r4)
    mfspr r0, GQR1
    stw r0, OSContext.gqrs[1](r4)
    mfspr r0, GQR2
    stw r0, OSContext.gqrs[2](r4)
    mfspr r0, GQR3
    stw r0, OSContext.gqrs[3](r4)
    mfspr r0, GQR4
    stw r0, OSContext.gqrs[4](r4)
    mfspr r0, GQR5
    stw r0, OSContext.gqrs[5](r4)
    mfspr r0, GQR6
    stw r0, OSContext.gqrs[6](r4)
    mfspr r0, GQR7
    stw r0, OSContext.gqrs[7](r4)
    mfdsisr r5
    mfdar r6
    stwu r1, -0x8(r1)
    b __OSUnhandledException
}

void __OSPSInit(void) {
    PPCMthid2(PPCMfhid2() | 0xA0000000);
    ICFlashInvalidate();
    __sync();
    OSInitFastCast();
}

/* Read the low byte of the DI hardware config register (DI_CONFIG, 0xCD006024): the connected disc drive type, 0xFF when none. */
u32 __OSGetDIConfig(void) {
    return *(volatile u32 *)0xCD006024 & 0xFF;
}

extern void OSReport(const char *, ...);
extern const char lbl_80558F0C[];
extern const char lbl_80558F0C[4];
/* Log the registered version string with the shared "%s\n" format. */
void OSRegisterVersion(const char *ver) {
    OSReport(lbl_80558F0C, ver);
}

/* Return the 4-character application game name, using the IPL's game name when running in IPL mode. */
const char *OSGetAppGamename(void) {
    extern const char *AppGameNameForSysMenu;
    extern char GameNameBuffer[5];
    const char *gameName = (const char *)0x80003180;
    if (__OSInIPL) {
        gameName = AppGameNameForSysMenu;
    }
    GameNameBuffer[0] = gameName[0];
    GameNameBuffer[1] = gameName[1];
    GameNameBuffer[2] = gameName[2];
    GameNameBuffer[3] = gameName[3];
    GameNameBuffer[4] = 0;
    return GameNameBuffer;
}

extern BOOL __OSInIPL;
extern const char *AppGameNameForSysMenu;
extern char GameNameBuffer[5];
u8 OSGetAppType(void) {
    /* Return OS_APP_TYPE_IPL when running under the IPL; otherwise read the
     * current-app-type byte from the hardware global at 0x80003184. */
    if (__OSInIPL) return 0x40;
    return *(u8 *)0x80003184;
}
static inline unsigned int AddBaseOffset(unsigned int base, unsigned int offset) {
    return base + offset;
}
