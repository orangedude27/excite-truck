#include <types.h>
#include <macros.h>
#include "revolution/OS/OSExec.h"
typedef struct IPCIOVector {
    void *base;
    u32 length;
} IPCIOVector;
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void * volatile lbl_8055DA2C;
#pragma small_data on
extern const char lbl_80558F40;
#pragma small_data off
extern int lbl_8055DA44;
extern unsigned int lbl_800030F0;
extern void *memcpy(void *, const void *, unsigned int);
extern void ICFlashInvalidate(void);
extern int lbl_8055DA44;
extern unsigned int lbl_800030F0;
extern void *memcpy(void *, const void *, unsigned int);
extern void ICFlashInvalidate(void);
extern void* memset(void*, int, unsigned int);
extern unsigned int strlen(const char*);
extern char* strcpy(char*, const char*);
#pragma push
#pragma use_lmw_stmw off
int PackArgs(void* buf, int argCount, char** argList, int unused) {
    /* Pack an argv-style argument block into a 0x2000 buffer: strings are copied back-to-front
     * (rewritten to buffer-relative offsets) and a pointer table of argCount+1 entries plus the
     * count is laid out before them; *(&buf[8]) receives the table's offset (0 when argCount==0). */
    char** argp;
    char* str;
    char* strings;
    char* table;
    int original;
    unsigned int copied;
    char* b = (char*)buf;
    memset(b, 0, 0x2000);
    if (argCount == 0) {
        *(int*)(b + 8) = 0;
    } else {
        original = argCount;
        strings = b + 0x2000;
        argp = argList + argCount;
        while (argp--, --argCount >= 0) {
            str = *argp;
            strings -= strlen(str) + 1;
            strcpy(strings, str);
            *argp = (char*)((char*)strings - b);
        }
        copied = 0;
        table = b + ((strings - b) & ~3);
        table -= (unsigned int)(original + 1) * 4;
        for (; copied < (unsigned int)(original + 1); copied++) {
            ((unsigned int*)table)[copied] = ((unsigned int*)argList)[copied];
        }
        ((int*)table)[-1] = original;
        *(int*)(b + 8) = (int)(table - 4 - b);
    }
    return 1;
}
#pragma pop
#pragma dont_inline on
void fn_8004DD88(void (*target)(void)) {
    ICFlashInvalidate();
    __sync();
    __isync();
    target();
}
#pragma dont_inline reset

/* AX DSP init callback: flag DSP initialization as complete so the boot code waiting on it can continue. */
void __AXDSPInitCallback_8004DDC4(void) {
#define s_dspInitDone lbl_8055DA44 /* set to 1 once the DSP finishes initializing */
    s_dspInitDone = 1;
#undef s_dspInitDone
}

// Copies the exec parameters saved at the DOL exec-params address into out,
// or clears out when no valid saved parameters exist.
void __OSGetExecParams(OSExecParams *out) {
    unsigned int execParamsAddr = *(volatile unsigned int *)0x800030F0;
    if (execParamsAddr >= 0x80000000u) {
        memcpy(out, (void *)execParamsAddr, 0x1C);
        return;
    }
    out->WORD_0x0 = 0;
}

/* Async I/O completion callback: publish the operation's result code into the volatile word
 * lbl_8055DA2C polled by fn_8004DDFC. */
void asyncLaunchResultCallback(void* result) {
    /* Store the result code where the polling loop picks it up. */
    lbl_8055DA2C = result;
}

extern unsigned char lbl_8037D900[];
extern char lbl_803049C0[];
extern unsigned char lbl_80560C70, lbl_80560C71, lbl_80560C72, lbl_80560C73;
extern void *lbl_8055DA34;
extern unsigned int *lbl_8055DA38, *lbl_8055DA3C, *lbl_8055DA40;
extern int fn_8003AC24(void *callback, ...);
extern int DVDLowClosePartition(void *callback, ...);
extern int DVDLowUnencryptedRead(void *buffer, int length, int offset, void *callback);
extern int DVDLowReadDiskID(void *buffer, void *callback);
extern int DVDLowUnencryptedReadAsync(void *buffer, int length, int input, void *callback);
extern int DVDLowAsyncIoctl(void *buffer, void *callback);
extern void DVDLowOpenPartition(unsigned int partition, int arg1, int arg2, int arg3, void *buffer, void *callback);
extern void DVDLowInit(void);
extern int IOS_Open(const char *path, int mode);
extern int IOS_Close();
extern int _ES_GetTicketViews(int *fd, unsigned int title_hi, unsigned int title_lo, void *views, unsigned int *count);
extern int _ES_LaunchTitle(int *fd, unsigned int title_hi, unsigned int title_lo, void *views);
extern void OSReport(const char *format, ...);
extern void __OSLaunchMenu(void);
#pragma push
#pragma pool_data on
#pragma use_lmw_stmw off
void fn_8004DDFC(void)
{
  unsigned char *base;
  unsigned char *mem;
  register unsigned int *selected;
  register unsigned int *entry;
  unsigned char *partition;
  struct local_state
  {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    int fd;
    unsigned int count;
  } state;
  int error;
  unsigned int i;
  unsigned long long title;
  int result;
  state.count = 1;
  state.fd = -1;
  state.b0 = lbl_80560C70;
  state.b1 = lbl_80560C71;
  state.b2 = lbl_80560C72;
  state.b3 = lbl_80560C73;
  lbl_8055DA2C = 0;
  base = lbl_8037D900 + 0x10000;
  mem = lbl_8037D900;
  ((int (*)(void *, int, int, int, int, int, int, void *)) DVDLowClosePartition)((void *) asyncLaunchResultCallback, state.b2, state.b1, state.b0, 0, -1, 1, mem);
  if (lbl_8055DA2C != 0)
  {
    if (lbl_8055DA2C != ((void *) 1))
    {
      const char *format = lbl_803049C0;
      unsigned int status = *((volatile unsigned int *) (&lbl_8055DA2C));
      OSReport(format, status);
      __OSLaunchMenu();
    }
  }
  entry = (unsigned int *) (base - 0x4300);
  lbl_8055DA40 = (unsigned int *) entry;
  lbl_8055DA2C = 0;
  DVDLowUnencryptedRead((unsigned int *) (base - 0x4300), 0x20, 0x10000, (void *) asyncLaunchResultCallback);
  if (lbl_8055DA2C != 0)
  {
    if (lbl_8055DA2C != ((void *) 1))
    {
      const char *format = lbl_803049C0;
      unsigned int status = *((volatile unsigned int *) (&lbl_8055DA2C));
      OSReport(format, status);
      __OSLaunchMenu();
    }
  }
  entry = (unsigned int *) (base - 0x42E0);
  lbl_8055DA3C = (unsigned int *) entry;
  lbl_8055DA2C = 0;
  DVDLowUnencryptedRead((unsigned int *) (base - 0x42E0), 0x20, *((int *) (((unsigned char *) lbl_8055DA40) + 4)), (void *) asyncLaunchResultCallback);
  if (lbl_8055DA2C != 0)
  {
    if (lbl_8055DA2C != ((void *) 1))
    {
      const char *format = lbl_803049C0;
      unsigned int status = *((volatile unsigned int *) (&lbl_8055DA2C));
      OSReport(format, status);
      __OSLaunchMenu();
    }
  }
  selected = 0;
  entry = (unsigned int *) lbl_8055DA3C;
  lbl_8055DA38 = 0;
  for (i = 0; ((unsigned char) i) < (*((unsigned int *) lbl_8055DA40)); i++)
  {
    if (entry[1] == 0)
    {
      selected = entry;
      lbl_8055DA38 = (unsigned int *) entry;
    }
    entry += 2;
    lbl_8055DA3C = (unsigned int *) entry;
  }

  lbl_8055DA2C = 0;
  partition = base - 0x42C0;
  DVDLowOpenPartition(*((unsigned int *) selected), 0, 0, 0, partition, (void *) asyncLaunchResultCallback);
  if (lbl_8055DA2C != 0)
  {
    if (lbl_8055DA2C != ((void *) 1))
    {
      const char *format = lbl_803049C0;
      unsigned int status = *((volatile unsigned int *) (&lbl_8055DA2C));
      OSReport(format, status);
      __OSLaunchMenu();
    }
  }
  lbl_8055DA2C = 0;
  ((int (*)(void *)) DVDLowClosePartition)((void *) asyncLaunchResultCallback);
  if (lbl_8055DA2C != 0)
  {
    if (lbl_8055DA2C != ((void *) 1))
    {
      const char *format = lbl_803049C0;
      unsigned int status = *((volatile unsigned int *) (&lbl_8055DA2C));
      OSReport(format, status);
      __OSLaunchMenu();
    }
  }
  partition = base - 0x42C0;
  lbl_8055DA34 = partition;
  error = 0;
  title = *((unsigned long long *) (partition + 0x184));
  result = IOS_Open(&lbl_80558F40, 0);
  state.fd = result;
  if (result < 0)
  {
    error = result;
  }
  if (error != 0)
  {
    OSReport(lbl_803049C0, error);
    __OSLaunchMenu();
  }
  result = ((int (*)(int *, unsigned long long, void *, unsigned int *)) _ES_GetTicketViews)(&state.fd, title, 0, &state.count);
  if ((state.count != 1) || (result != 0))
  {
    OSReport(lbl_803049C0, result);
    __OSLaunchMenu();
  }
  result = ((int (*)(int *, unsigned long long, void *, unsigned int *)) _ES_GetTicketViews)(&state.fd, title, mem, &state.count);
  if (result != 0)
  {
    OSReport(lbl_803049C0, result);
    __OSLaunchMenu();
  }
  result = ((int (*)(int *, unsigned long long, void *)) _ES_LaunchTitle)(&state.fd, title, mem);
  if (result != 0)
  {
    OSReport(lbl_803049C0, result);
    __OSLaunchMenu();
  }
  if ((state.fd >= 0) && (IOS_Close() == 0))
  {
    state.fd = -1;
  }
  DVDLowInit();
  lbl_8055DA2C = 0;
  DVDLowReadDiskID(base + 0x740, (void *) asyncLaunchResultCallback);
  if (lbl_8055DA2C != 0)
  {
    if (lbl_8055DA2C != ((void *) 1))
    {
      const char *format = lbl_803049C0;
      unsigned int status = *((volatile unsigned int *) (&lbl_8055DA2C));
      OSReport(format, status);
      __OSLaunchMenu();
    }
  }
  entry = (unsigned int *) (base - 0x4300);
  lbl_8055DA40 = (unsigned int *) entry;
  lbl_8055DA2C = 0;
  DVDLowUnencryptedRead(entry, 0x20, 0x10000, (void *) asyncLaunchResultCallback);
  if (lbl_8055DA2C != 0)
  {
    if (lbl_8055DA2C != ((void *) 1))
    {
      const char *format = lbl_803049C0;
      unsigned int status = *((volatile unsigned int *) (&lbl_8055DA2C));
      OSReport(format, status);
      __OSLaunchMenu();
    }
  }
  entry = (unsigned int *) (base - 0x42E0);
  lbl_8055DA3C = (unsigned int *) entry;
  lbl_8055DA2C = 0;
  DVDLowUnencryptedRead(entry, 0x20, *((int *) (((unsigned char *) lbl_8055DA40) + 4)), (void *) asyncLaunchResultCallback);
  if (lbl_8055DA2C != 0)
  {
    if (lbl_8055DA2C != ((void *) 1))
    {
      const char *format = lbl_803049C0;
      unsigned int status = *((volatile unsigned int *) (&lbl_8055DA2C));
      OSReport(format, status);
      __OSLaunchMenu();
    }
  }
  selected = 0;
  entry = (unsigned int *) lbl_8055DA3C;
  lbl_8055DA38 = 0;
  for (i = 0; ((unsigned char) i) < (*((unsigned int *) lbl_8055DA40)); i++)
  {
    if (entry[1] == 0)
    {
      selected = entry;
      lbl_8055DA38 = (unsigned int *) entry;
    }
    entry += 2;
    lbl_8055DA3C = (unsigned int *) entry;
  }

  lbl_8055DA2C = 0;
  DVDLowOpenPartition(*((unsigned int *) selected), 0, 0, 0, base - 0x42C0, (void *) asyncLaunchResultCallback);
  if ((lbl_8055DA2C != 0) && (lbl_8055DA2C != ((void *) 1)))
  {
    const char *format = lbl_803049C0;
    unsigned int status = *((volatile unsigned int *) (&lbl_8055DA2C));
    OSReport(format, status);
    __OSLaunchMenu();
  }
}
extern unsigned char lbl_80560C74, lbl_80560C75, lbl_80560C76, lbl_80560C77;
#pragma opt_common_subs on
void __OSLaunchMenu(void)
{
  struct LocalState
  {
    volatile unsigned char b0;
    volatile unsigned char b1;
    volatile unsigned char b2;
    volatile unsigned char b3;
    volatile int fd;
    volatile unsigned int count;
  } state;
  register int fd = -1;
  register unsigned int count = 1;
  int error;
  int result;
  unsigned long long title;
  register unsigned char *titlePtr;
  register unsigned char b0;
  register unsigned char b1;
  register unsigned char b2;
  register unsigned char b3;
  error = 0;
  title = 0x0000000100000002ULL;
  titlePtr = lbl_8037D900;
  b0 = *((volatile unsigned char *) (&lbl_80560C74));
  b1 = *((volatile unsigned char *) (&lbl_80560C75));
  b2 = *((volatile unsigned char *) (&lbl_80560C76));
  b3 = *((volatile unsigned char *) (&lbl_80560C77));
  state.count = count;
  state.fd = fd;
  state.b0 = b0;
  state.b1 = b1;
  state.b2 = b2;
  state.b3 = b3;
  result = ((int (*)(const char *, int, unsigned char, unsigned char, unsigned char)) IOS_Open)(&lbl_80558F40, error, b2, b1, b0);
  state.fd = result;
  if (result < 0)
  {
    error = result;
  }
  if (error != 0)
  {
    return;
  }
  result = ((int (*)(int *, unsigned long long, void *, unsigned int *)) _ES_GetTicketViews)((int *) (&state.fd), title, 0, (unsigned int *) (&state.count));
  if (state.count != 1)
  {
    return;
  }
  switch (result)
  {
    case 0:
      break;

    default:
      return;

  }

  result = ((int (*)(int *, unsigned long long, void *, unsigned int *)) _ES_GetTicketViews)((int *) (&state.fd), title, titlePtr, (unsigned int *) (&state.count));
  if (result != 0)
  {
    return;
  }
  result = ((int (*)(int *, unsigned long long, void *)) _ES_LaunchTitle)((int *) (&state.fd), title, titlePtr);
  if (result != 0)
  {
    return;
  }
  while (1)
  {
  }

}
typedef struct BootCmdBlock { u8 pad[0x30]; } BootCmdBlock;
extern s32 DVDGetCommandBlockStatus(BootCmdBlock *);
extern int DVDReadAbsAsyncPrio(BootCmdBlock *, void *, s32, s32, s32, s32);
extern void DVDInit(void);
extern void ICInvalidateRange(void *, u32);
extern void *OSAllocFromMEM1ArenaLo(u32, u32);
extern int OSDisableInterrupts(void);
extern int OSEnableInterrupts(void);
extern void OSSetArenaLo(void *);
extern void __OSMaskInterrupts(u32);
extern void __OSUnmaskInterrupts(u32);
extern void fn_800393C4(s32);
extern void fn_800393D4(void);
extern void fn_80039A5C(void *);
extern int strncmp(const char *, const char *, unsigned int);
extern s32 lbl_8055DA28;
extern s32 __DVDLayoutFormat;
extern char lbl_803049E4[];

static inline void BootReadAbs(void *buf, s32 len, s32 off) {
    BootCmdBlock cb;
    DVDReadAbsAsyncPrio(&cb, buf, len, off, 0, 0);
    while (DVDGetCommandBlockStatus(&cb) != 0) {
        if (DVDGetCommandBlockStatus(&cb) > 2 || DVDGetCommandBlockStatus(&cb) < 0) {
            __OSLaunchMenu();
        }
    }
}

static inline s32 BootGetPartOffset(void) {
    s32 v = lbl_8055DA28;
    if (v != 0) {
        return v;
    } else if (*(s32 *)0x800030F4 != 0) {
        u8 *buf = OSAllocFromMEM1ArenaLo(0x40, 0x20);
        BootCmdBlock cb;
        DVDReadAbsAsyncPrio(&cb, buf, 0x40, *(s32 *)0x800030F4 >> 2, 0, 0);
        while (DVDGetCommandBlockStatus(&cb) != 0) {
            if (DVDGetCommandBlockStatus(&cb) > 2 || DVDGetCommandBlockStatus(&cb) < 0) {
                __OSLaunchMenu();
            }
        }
        v = (*(s32 *)0x800030F4 + *(s32 *)(buf + 0x38)) >> 2;
        lbl_8055DA28 = v;
    } else {
        v = 0x910;
        lbl_8055DA28 = 0x910;
    }
    return v;
}

static inline void BootReadPart(void *buf, s32 len, s32 add) {
    s32 off = BootGetPartOffset();
    BootReadAbs(buf, len, off + add);
}

static inline void BootReadAbsC(BootCmdBlock *cb, void *buf, s32 len, s32 off) {
    DVDReadAbsAsyncPrio(cb, buf, len, off, 0, 0);
    while (DVDGetCommandBlockStatus(cb) != 0) {
        if (DVDGetCommandBlockStatus(cb) > 2 || DVDGetCommandBlockStatus(cb) < 0) {
            __OSLaunchMenu();
        }
    }
}

static inline s32 BootGetPartOffsetC(BootCmdBlock *cb) {
    s32 v = lbl_8055DA28;
    if (v != 0) {
        return v;
    } else if (*(s32 *)0x800030F4 != 0) {
        u8 *buf = OSAllocFromMEM1ArenaLo(0x40, 0x20);
        DVDReadAbsAsyncPrio(cb, buf, 0x40, *(s32 *)0x800030F4 >> 2, 0, 0);
        while (DVDGetCommandBlockStatus(cb) != 0) {
            if (DVDGetCommandBlockStatus(cb) > 2 || DVDGetCommandBlockStatus(cb) < 0) {
                __OSLaunchMenu();
            }
        }
        v = (*(s32 *)0x800030F4 + *(s32 *)(buf + 0x38)) >> 2;
        lbl_8055DA28 = v;
    } else {
        v = 0x910;
        lbl_8055DA28 = 0x910;
    }
    return v;
}

extern int IOS_Open(const char *, int);
extern int IOS_Ioctlv(int, int, int, int, void *);
extern int _ES_GetTicketViews(int *, unsigned int, unsigned int, void *, unsigned int *);
extern int _ES_LaunchTitle(int *, unsigned int, unsigned int, void *);
extern const char lbl_80558F40;
static inline s32 _ES_InitLib(s32 *fd) {
    s32 result = 0;
    *fd = IOS_Open(&lbl_80558F40, 0);
    if (*fd < 0) {
        result = *fd;
    }
    return result;
}

static inline s32 _ES_GetTitleId(s32 *fd, u64 *tidOut) {
    u8 tidWork[256] ALIGN(32);
    u8 vectorWork[32] ALIGN(32);
    IPCIOVector *pVectors = (IPCIOVector *)vectorWork;
    u64 *pTid = (u64 *)tidWork;
    s32 result;

    if (*fd < 0 || tidOut == ((void *)NULL)) {
        return -0x3F9;
    }

    pVectors[0].base = pTid;
    pVectors[0].length = sizeof(u64);

    result = IOS_Ioctlv(*fd, 0x20, 0, 1, pVectors);
    if (result == 0) {
        *tidOut = *pTid;
    }
    return result;
}

void __ESRelaunchTitle(void) {
    /* Restart the current title through ES: query its single ticket view,
       relaunch via _ES_LaunchTitle, then spin forever on success. */
    typedef s32 (*GetViewsFn)(s32 *, u64, void *, u32 *);
    typedef s32 (*LaunchFn)(s32 *, u64, void *);
    u8 ticketViews[0xD8] ALIGN(32);
    u64 titleId ALIGN(32);
    u32 viewCount = 1;
    s32 fd = -1;
    s32 result;

    if (_ES_InitLib(&fd) != 0) {
        return;
    }

    if (_ES_GetTitleId(&fd, &titleId) != 0) {
        return;
    }

    result = ((GetViewsFn)_ES_GetTicketViews)(&fd, titleId, NULL, &viewCount);
    if (viewCount != 1 || result != 0) {
        return;
    }

    if (((GetViewsFn)_ES_GetTicketViews)(&fd, titleId, ticketViews, &viewCount) != 0) {
        return;
    }

    if (((LaunchFn)_ES_LaunchTitle)(&fd, titleId, ticketViews) != 0) {
        return;
    }

    while (1) {
    }
}

#pragma scheduling 604
void fn_8004E538(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 *hdr;
    s32 *params;
    s32 off;
    u32 sp1C;
    s32 sp18;
    void *sp14;
    s32 (*sp10)(void);
    s32 (*spC)(void **, s32 *, u32 *);
    void (*sp8)(void *);
    s32 target;
    void *copy1, *copy2;
    s32 cmp;
    BootCmdBlock cbBig, cbGetpart2, cbHdr, cbGetpart1, cbGetpartMinus1, cbLoop, cbGetpartFinal, cbFinalRead;

    OSDisableInterrupts();
    params = OSAllocFromMEM1ArenaLo(0x1C, 1);
    params[0] = 1;
    params[1] = arg1;
    params[3] = arg2;
    params[4] = arg3;
    params[5] = arg4;
    if (arg4 == 0) {
        params[6] = (s32)OSAllocFromMEM1ArenaLo(0x2000, 1);
        ((void (*)(void *, s32, s32))PackArgs)((void *)params[6], arg5, arg6);
    }
    DVDInit();
    DVDSetAutoInvalidation(1);
    DVDResume();
    lbl_8055DA44 = 0;
    __DVDPrepareResetAsync((void *)__AXDSPInitCallback_8004DDC4);
    __OSMaskInterrupts(-0x10);
    __OSUnmaskInterrupts(0x10);
    OSEnableInterrupts();
    while (lbl_8055DA44 != 1) {
    }
    fn_8004DDFC();
    hdr = OSAllocFromMEM1ArenaLo(0x20, 0x20);
    off = BootGetPartOffsetC(&cbGetpart1);
    BootReadAbsC(&cbHdr, hdr, 0x20, off);
    off = BootGetPartOffsetC(&cbGetpart2);
    BootReadAbsC(&cbBig, (void *)0x81200000, (hdr[5] + 0x1F) & ~0x1F, off + 8);
    ICInvalidateRange((void *)0x81200000, (hdr[5] + 0x1F) & ~0x1F);
    cmp = strncmp((char *)hdr, lbl_803049E4, 10) > 0;
    if (cmp != 0) {
        if ((u32)(arg0 + 0x10000) == 0xFFFF) {
            arg0 = ((u32)(hdr[5] + 0x20) >> 2) + BootGetPartOffsetC(&cbGetpartMinus1);
        }
        params[2] = arg0;
        ((void (*)(void *, void *, void *))hdr[4])(&sp8, &spC, &sp10);
        copy1 = OSAllocFromMEM1ArenaLo(0x1C, 1);
        memcpy(copy1, params, 0x1C);
        *(void **)0x800030F0 = copy1;
        sp8((void *)OSReport);
        OSSetArenaLo(copy1);
        while (spC(&sp14, &sp18, &sp1C) != 0) {
            BootReadAbsC(&cbLoop, sp14, sp18, sp1C >> __DVDLayoutFormat);
        }
        target = sp10();
        copy2 = OSAllocFromMEM1ArenaLo(0x1C, 1);
        memcpy(copy2, params, 0x1C);
        *(void **)0x800030F0 = copy2;
        *(volatile s32 *)0xCC003024 = 7;
        OSDisableInterrupts();
        fn_8004DD88((void (*)(void))target);
        return;
    }
    *(s32 *)0x812FDFF0 = arg2;
    *(s32 *)0x812FDFEC = arg3;
    *(u8 *)0x800030E2 = 1;
    off = BootGetPartOffsetC(&cbGetpartFinal);
    BootReadAbsC(&cbFinalRead, (void *)0x81330000, (hdr[6] + 0x1F) & ~0x1F, ((u32)(hdr[5] + 0x20) >> 2) + off);
    ICInvalidateRange((void *)0x81330000, (hdr[6] + 0x1F) & ~0x1F);
    OSDisableInterrupts();
    ICFlashInvalidate();
    fn_8004DD88((void (*)(void))0x81330000);
}
