// nandsave — NAND saves/banner ("NANDWriteAsync", banner.bin).
// Recovered TU window 0x802E86D4..0x802E988C (see docs/attribution_analysis.md).
// Static-init thunk constructRmemcardModule (+ .ctors slot 0x802ED61C) remains in
// auto/text_802E988C_.c pending a promotion pass.
extern int KERNEL_GetTimeMs(void);
__declspec(section ".data") extern int gRmemcardAsyncStateArray;
extern int NANDCheck(unsigned int, unsigned int, unsigned int *);
extern char rmemcardLogStrings[];
// split_file divides it into the game's real files (file_status shows its range).
extern int rmemcardWaitAsync(void *, void (*)(void), int);
extern void rmemcardPumpAsync(void);
extern int NANDInit(void);
extern void Abend_Panic(const char *, ...);
extern void selectHeapRing(void);
extern void setHeapPendingSize(int);
extern int operatorNewArray(int, const char *);
extern void resetMemCardChunks(void);
extern void addBgCallback(void *, void *);
extern void KERNEL_AddResetCallback(void *, void *);
extern int resetNandSaveCallback(int);
extern char strNandInitFailed[];
extern char sMemcardAsyncAllocName[];
extern char strMemcardTaskName;
extern char strNandResetCallbackName;
extern char strNandResetOpName[];
extern char lbl_8034DF00[];
extern int gMemcardAsyncBuffer;
extern void MemCardShutdown(void);
extern void removeBgCallback(void *);
extern void freeNewArrayBlock(int);

extern int lbl_8056002C;
extern char lbl_8034E108[];
extern void rmemcardWriteStep(void *);
extern unsigned int rmemcardWriteStopped(int *);
extern int rmemcardWriteIsIdle(int *);
extern void NandBeginWrite(void *, const char *, int, int);
extern void nandSaveAbort(void *);
extern void nandSaveFinish(void *);
extern char lbl_80560028;
extern int lbl_80560030;
extern void *gActiveNandSaveInterface;
extern char gNandSaveCorrupt;
extern char lbl_8034DD78[];
extern char lbl_8034DE94[];
extern void Abend_Log(const char *, ...);
extern void rmemcardDeleteFile(const char *);
extern int dispatchNandRequest(int);
extern char nandRequestTable[];
extern void startNandSaveManager(void);
extern void nandSaveDeinit(void);
extern int processNandRequestEntry(void *);
extern void PumpSystemTasks(void);
extern int NANDDelete(const char *);
extern char sRmemcardDeletingMsg[];
extern char sRmemcardDeleteFailedMsg[];

#pragma dont_inline on
#pragma cplusplus on
/* Start the NAND-save manager through its interface's start virtual (slot 0x8) and mark the subsystem active; nandSaveDeinit is the matching shutdown. */ extern "C" void startNandSaveManager(void) {
#define gNandSaveInterface gActiveNandSaveInterface
#define gNandSaveActive lbl_80560028
    /* Start the NAND-save manager (virtual slot 0x8) and mark it initialized;
     * nandSaveDeinit is the matching shutdown that clears the flag. */
    struct NandSaveManager { virtual void start(); };
    ((NandSaveManager *)gNandSaveInterface)->start();
    gNandSaveActive = 1;
#undef gNandSaveActive
#undef gNandSaveInterface
}
#pragma cplusplus on
/* Leave the NAND-save subsystem: call the interface's shutdown virtual (slot 0xC) and clear the active flag; paired with the startup call in startNandSaveManager. */ /* NandSave_Deinit: leave the NAND-save subsystem by calling the interface's shutdown virtual (slot 0xC) and clearing the active flag; paired with startNandSaveManager's startup. */ extern "C" void nandSaveDeinit(void) {
#define gNandSaveInterface gActiveNandSaveInterface
#define gNandSaveActive lbl_80560028
    /* Leave the NAND-save subsystem: call the interface's shutdown callback and clear its active flag. */
    struct NandSaveInterface {
        virtual void startup();
        virtual void shutdown();
    };
    ((NandSaveInterface *)gNandSaveInterface)->shutdown();
    gNandSaveActive = 0;
#undef gNandSaveActive
#undef gNandSaveInterface
}
#pragma cplusplus off
extern int getLocalizedText(int, int, int, int, int, int, int, int);
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
extern "C" int processNandRequestEntry(void *request) {
    struct NandSaveInterface {
        virtual void startup();
        virtual void shutdown();
        virtual int dispatch(int *);
    };
    volatile int *p = (volatile int *)request;
    int v13, v12, v11, v10, v9, v8, v7, v6, v5, v4, v3, v2, v1, v0;
    int normalizedRequest[14];
    int *dest;
    int wordIndex;

    /* Copy one 0x38-byte NAND-save request entry out of the volatile request block,
       localize its message fields through getLocalizedText, then dispatch it to the
       NAND-save interface. */
    v0 = p[0]; v1 = p[1]; v2 = p[2]; v3 = p[3];
    v4 = p[4]; v5 = p[5]; v6 = p[6]; v7 = p[7];
    v8 = p[8]; v9 = p[9]; v10 = p[10]; v11 = p[11];
    v12 = p[12]; v13 = p[13];
    normalizedRequest[0] = v0; normalizedRequest[1] = v1; normalizedRequest[2] = v2; normalizedRequest[3] = v3;
    normalizedRequest[4] = v4; normalizedRequest[5] = v5; normalizedRequest[6] = v6; normalizedRequest[7] = v7;
    normalizedRequest[8] = v8; normalizedRequest[9] = v9; normalizedRequest[10] = v10; normalizedRequest[11] = v11;
    normalizedRequest[12] = v12; normalizedRequest[13] = v13;
    normalizedRequest[1] = getLocalizedText(v1, v12, v11, v10, v9, v8, v7, v6);
    dest = normalizedRequest;
    p = (volatile int *)request;
    for (wordIndex = 0; wordIndex < 4; wordIndex++) {
        int stringKey = p[6];
        if (stringKey != 0) dest[6] = ((int (*)(int))getLocalizedText)(stringKey);
        p += 2;
        dest += 2;
    }
    return ((NandSaveInterface *)gActiveNandSaveInterface)->dispatch(normalizedRequest);
}
#pragma cplusplus off
/* rmemcard yield callback (rmemcard_yield): the NAND async wait calls this to
 * keep the system responsive, forwarding to the periodic task pump that drains
 * home-button work and dispatches background tasks. */
/* rmemcard_yield callback: the NAND async wait calls this to stay responsive, forwarding to the periodic task pump (PumpSystemTasks). */ void rmemcardYield(void) {
    PumpSystemTasks();
}

#define nandSaveRefCount lbl_8056002C
#define nandSaveInit startNandSaveManager
/* Enter the NAND-save subsystem: on first use (refcount 0) start it lazily, then
 * increment the user count. Paired with nandSaveLeave (leave), which decrements and
 * shuts the subsystem down when the count reaches zero. */
void nandSaveEnter(void) {
    if (nandSaveRefCount == 0) {
        nandSaveInit();
    }
    nandSaveRefCount += 1;
}
#undef nandSaveInit
#undef nandSaveRefCount

#define nandSaveRefCount lbl_8056002C
#define nandSaveShutdown nandSaveDeinit
/* Leave the NAND-save subsystem: decrement the user count (count reaches 0 on the last user's exit) and shut it down then. */
void nandSaveLeave(void) {
    nandSaveRefCount -= 1;
    if (nandSaveRefCount == 0) {
        nandSaveShutdown();
    }
}
#undef nandSaveShutdown
#undef nandSaveRefCount

/* Enter the NAND-save subsystem, dispatch the 0x38-byte request-table entry at requestIndex, then leave the subsystem and return the result. */
/* Enter the NAND-save subsystem, dispatch the 0x38-byte nandRequestTable entry at requestIndex, leave the subsystem and return the result. */ int dispatchNandRequest(int requestIndex) {
    int result;
    ((void (*)(void))nandSaveEnter)();
    result = processNandRequestEntry(nandRequestTable + requestIndex * 0x38);
    ((void (*)(void))nandSaveLeave)();
    return result;
}

#pragma scheduling invalid_target
/* Poll NAND request 0 during space recovery: when the request completes, mark
 * the current save corrupt and report ready (1); otherwise report 0. */
int pollNandSpaceReady(void) {
    if (dispatchNandRequest(0) != 0) {
        gNandSaveCorrupt = 1;
        return 1;
    }
    return 0;
}
#pragma scheduling on
/* Request a kernel reset into the Wii home menu (reset mode 1); used on fatal NAND errors. */
/* Request a kernel reset (mode 1) into the Wii home menu; used on fatal NAND errors. */ void resetToHomeMenu(void) {
    KERNEL_Reset(1);
}

#pragma scheduling invalid_target
void recoverNandSpace(int requestedFreeBytes) {
    /* Recover free NAND space: check how far the title is over its NAND block/file
     * limits, log a warning for each exceeded limit, then keep dispatching recovery
     * requests until the check comes back clean; a fatal NANDCheck error is logged
     * instead. */
    unsigned int nandCheckFlags = 0;
    char *logStrings = rmemcardLogStrings;
    int nandCheckResult = NANDCheck((requestedFreeBytes + 0x3FFF) / 0x4000 + 4, 2, &nandCheckFlags);
    if (nandCheckResult == 0) {
        for (;;) {
        loop:
            if (nandCheckFlags & 1) { /* NAND_CHECK_TOO_MANY_APP_BLOCKS */
                Abend_Log(logStrings + 0x328); /* "rmemcard: exceeded maximum file size in home dir" */
            }
            if (nandCheckFlags & 2) { /* NAND_CHECK_TOO_MANY_APP_FILES */
                Abend_Log(logStrings + 0x35C); /* "rmemcard: exceeded maximum files/directories in home dir" */
            }
            if (nandCheckFlags & 0xF) { /* any block/file limit exceeded */
                int requestIndex = 3;
                if (nandCheckFlags & 5) { /* app or user blocks over their limit */
                    requestIndex = 2;
                }
                if (dispatchNandRequest(requestIndex) != 0) {
                    resetToHomeMenu();
                    break;
                }
                if (pollNandSpaceReady() == 0) goto loop;
                break;
            } else {
                if (dispatchNandRequest(7) != 0) {
                    break;
                }
                if (pollNandSpaceReady() == 0) goto loop;
                break;
            }
        }
    } else {
        Abend_Log(logStrings + 0x398, nandCheckResult); /* "rmemcard: NANDCheck returns %d" */
    }
}

/* Returns 1 when the title's banner.bin exists on NAND with the expected 0xF0A0-byte size, logging the failure reason otherwise. */ /* Check that the title's banner.bin exists and is exactly 0xF0A0 bytes. */ int rmemcardTestBannerOk(void) {
    char fileInfo[0x8C];
    unsigned int fileLength;
    int openResult;
    int bannerValid = 0;
    openResult = NANDOpen(rmemcardLogStrings + 0x3B8, fileInfo, 1);
    if (openResult == 0) {
        fileLength = 0;
        if (NANDGetLength(fileInfo, &fileLength) == 0) {
            if (fileLength == 0xF0A0) {
                Abend_Log(rmemcardLogStrings + 0x3C4);
                bannerValid = 1;
            } else {
                Abend_Log(rmemcardLogStrings + 0x3EC, fileLength, 0xF0A0);
            }
        } else {
            Abend_Log(rmemcardLogStrings + 0x428);
        }
        NANDClose(fileInfo);
    } else {
        Abend_Log(rmemcardLogStrings + 0x460, openResult);
    }
    return bannerValid;
}

#pragma scheduling on
/* Return 1 if the NAND file at path can be opened for reading, else 0. */ int rmemcardFileExists(const char *path) {
    /* Return 1 if the NAND file at `path` can be opened for reading, else 0. */
    unsigned char fileInfo[0x88];
    int exists = 0;
    if (NANDOpen((void *)path, fileInfo, 1) == 0) {
        exists = 1;
        NANDClose(fileInfo);
    }
    return exists;
}

/* Log a NAND delete attempt for path, then report an error if NANDDelete fails. */
/* Log a NAND delete attempt for path, then report an error if NANDDelete fails. */ /* Log a NAND delete attempt for path, then report an error if NANDDelete fails. */ void rmemcardDeleteFile(const char *path) {
    Abend_Log(sRmemcardDeletingMsg, path);
    {
        int nandResult = NANDDelete(path);
        if (nandResult != 0) {
            Abend_Log(sRmemcardDeleteFailedMsg, nandResult, path);
        }
    }
}

void rmemcardDeleteSelectedFile(void) {
#define sSelectedNandFile lbl_80560030
#define kBannerBinPath lbl_8034DD78
#define sNoFileSelectedMsg lbl_8034DE94
    /* Delete the selected NAND save file and its banner.bin; log an error if no file is selected. */
    if (sSelectedNandFile != 0) {
        rmemcardDeleteFile((const char *)sSelectedNandFile);
        rmemcardDeleteFile(kBannerBinPath);
    } else {
        Abend_Log(sNoFileSelectedMsg);
    }
#undef sNoFileSelectedMsg
#undef kBannerBinPath
#undef sSelectedNandFile
}

/* Poll NAND request 1 until it completes; on success delete the selected save
 * file and banner and return 1, or return 0 if request 0 signals a fatal
 * condition first. */
int rmemcardRecover(void) {
    for (;;) {
        if (((int (*)(int))dispatchNandRequest)(1) != 0) {
            rmemcardDeleteSelectedFile();
            return 1;
        }
        if (pollNandSpaceReady() != 0)
            return 0;
    }
}

#pragma dont_inline reset

extern int releaseResource(int);
extern int pollNandSpaceReady(void);
/* After a corrupt NAND read, poll request 4 until it completes and reset the
 * console to the home menu; bail out if request 0 completes first. */
void rmemcardCorruptReset(void) {
    for (;;) {
        if (((int (*)(int))dispatchNandRequest)(4) != 0) {
            ((void (*)(void))resetToHomeMenu)();
            return;
        }
        if (pollNandSpaceReady() != 0)
            return;
    }
}

int resetNandSaveCallback(int request) {
    /* Kernel reset callback: on a reset notification, block until the async
     * NAND-save machine goes idle (pumping it once per pass); strNandResetOpName
     * ("reset hander") is the op-name logged if the wait times out. */
    if (request == 1 /* kernel reset notify */) {
        ((int (*)(const char *, void (*)(void)))rmemcardWaitAsync)(strNandResetOpName, rmemcardPumpAsync);
    }
    return 0;
}

/* Initialize NAND/save subsystem: NAND init, allocator setup, async buffer, callbacks, and handlers. */
/* Initialize the NAND-save subsystem: bring up NAND (panic on failure), set up the allocator and async buffer, then register the save-pump and reset callbacks. */ /* Initialize the NAND-save subsystem: bring up NAND (panic on failure), set up the allocator and async buffer, then register the save-pump and reset callbacks. */ void initNandSaveSubsystem(void) {
    int nandInitResult = NANDInit();
    if (nandInitResult != 0) {
        Abend_Panic(strNandInitFailed, nandInitResult);
    }
    selectHeapRing();
    setHeapPendingSize(0x80);
    gMemcardAsyncBuffer = operatorNewArray(0x55730, sMemcardAsyncAllocName);
    resetMemCardChunks();
    addBgCallback((void *)rmemcardPumpAsync, &strMemcardTaskName);
    KERNEL_AddResetCallback((void *)resetNandSaveCallback, &strNandResetCallbackName);
}

/* Shut down NAND save: wait for the async machine to go idle, unregister the
 * rmemcard save-pump callback, shut down the memory card, then free and clear
 * the shared async staging buffer. */
void NandSaveShutdown(void) {
#define sMemCardEndOpName lbl_8034DF00
#define sNandSaveAsyncBuffer gMemcardAsyncBuffer
#define removeAsyncCallback removeBgCallback
#define memFree freeNewArrayBlock
    ((int (*)(void *, void (*)(void)))rmemcardWaitAsync)(sMemCardEndOpName, rmemcardYield);
    removeAsyncCallback((void *)rmemcardPumpAsync);
    MemCardShutdown();
    memFree(sNandSaveAsyncBuffer);
    sNandSaveAsyncBuffer = 0;
#undef sMemCardEndOpName
#undef sNandSaveAsyncBuffer
#undef removeAsyncCallback
#undef memFree
}

extern void *gActiveNandSaveInterface;
/* Set the active NAND-save interface object pointer (gNandSaveInterface); 0 clears it. */
/* Set the active NAND-save interface object pointer (gActiveNandSaveInterface); 0 clears it. */ void setActiveSaveInterface(void* saveInterface) {
    gActiveNandSaveInterface = saveInterface;
}

typedef unsigned int u32;
extern int releaseResource(int);
extern int pollNandSpaceReady(void);
extern int NANDDelete(const char *);
extern char sRmemcardDeletingMsg[];
extern char sRmemcardDeleteFailedMsg[];
  extern int NANDOpen(const char *, void *, int);
  extern int NANDGetLength(void *, unsigned int *);
  extern int NANDClose(void *);
extern char gNandSaveCorrupt;
extern int rmemcardWaitAsync(void *, void (*)(void), int);
extern int KERNEL_GetTimeMs(void);
extern char lbl_8034E024[];
__declspec(section ".data") extern int gRmemcardAsyncStateArray;
extern unsigned char lbl_80560035;
extern char lbl_8034E0BC[];
extern int HomeMenu_isActive(void);
extern char lbl_8034E130[];
extern void Abend_Panic(const char *, ...);
extern void MemCardShutdown(void);
extern void resetMemCardChunks(void);
extern void removeBgCallback(void *);
extern void freeNewArrayBlock(int);
extern void selectHeapRing(void);
extern void setHeapPendingSize(int);
extern int operatorNewArray(int, const char *);
extern void addBgCallback(void *, void *);
extern void KERNEL_AddResetCallback(void *, void *);
extern int NANDInit(void);
extern void rmemcardYield(void);
extern void rmemcardPumpAsync(void);
extern int resetNandSaveCallback(int);
extern char lbl_8034DF00[];
extern char strNandInitFailed[];
extern char sMemcardAsyncAllocName[];
extern int gMemcardAsyncBuffer;
extern char strMemcardTaskName;
extern char strNandResetCallbackName;
extern char strNandResetOpName[];
extern unsigned char lbl_8055D255;
extern int NANDRead(void *, void *, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern int rmemcardTestBannerOk(void);
extern int rmemcardFileExists(const char *);
extern int rmemcardRecover(void);
extern void rmemcardCorruptReset(void);
extern void recoverNandSpace(int);
/* NAND device availability check: hardwired to 1 (device present) in this build, gating save/menu paths that call it. */
/* NAND device availability check: hardwired to 1 (device present) in this build; gates the NAND save/menu paths that call it. */ u32 nandDeviceIsPresent(void) { return 1; }

/* Names for the state and helpers of this "rmemcard" NAND module (the debug
 * strings it logs are all prefixed "rmemcard: ").  The project cannot rename
 * the game's symbols yet, so these stand in for them; they are token-identical
 * to the symbols they name.
 *
 * rmemcard_current_path - path of the file the module is working on, NULL when
 *                         idle; the error handlers delete it when it is set.
 * rmemcard_out_of_space - flag set when a NAND operation ran out of free
 *                         blocks; the read below consumes (clears) it.
 * rmemcard_async_buffer - the shared staging buffer initNandSaveSubsystem allocates
 *                         RMEMCARD_ASYNC_BUFFER_SIZE bytes of under the name
 *                         "mc_async", and NandSaveShutdown frees; NULL once freed.
 * rmemcard_log_strings  - this module's log strings (offsets into the block).
 * rmemcard_yield        - resumes the thread the NAND wait put to sleep, i.e.
 *                         gives the async machine a turn.
 * rmemcard_wait_async   - runs a pump callback until the async NAND machine
 *                         (rmemcardPumpAsync) leaves the busy states, giving up
 *                         after 0xFA0 ticks; 1 = idle, 0 = timed out.
 * rmemcard_test_banner_ok - 1 when the title's banner.bin exists and has the
 *                         size the game expects (0xF0A0 bytes).
 * rmemcard_file_exists  - 1 when NANDOpen can open the path at all.
 * rmemcard_recover_space - asks for len bytes of free NAND space and keeps
 *                         running the module's recovery requests until it has
 *                         them.
 * rmemcard_async_state - the async NAND machine's state word; >= 2 means it is
 *                         still busy, which is what rmemcard_wait_async pumps.
 * rmemcard_timeout_msg - "rmemcard: (%s) timeout while blocking (%d ms)", the
 *                         line rmemcard_wait_async logs when a pump exceeds the
 *                         0xFA0 ms budget.
 */
#define rmemcard_current_path   lbl_80560030
#define rmemcard_out_of_space   lbl_8055D255
#define rmemcard_async_buffer   gMemcardAsyncBuffer
#define rmemcard_log_strings    rmemcardLogStrings
#define rmemcard_yield          rmemcardYield
#define rmemcard_wait_async     rmemcardWaitAsync
#define rmemcard_test_banner_ok rmemcardTestBannerOk
#define rmemcard_file_exists    rmemcardFileExists
#define rmemcard_recover_space  recoverNandSpace
#define rmemcard_async_state    gRmemcardAsyncStateArray
#define rmemcard_timeout_msg    lbl_8034E024
#define RMEMCARD_ASYNC_BUFFER_SIZE 0x55730

#pragma use_lmw_stmw off

/* rmemcardReadFile - read a whole NAND file into the caller's buffer.
 * Returns 1 when all len bytes are in buf, 0 on any failure.
 *
 * The path is published in rmemcard_current_path for the whole read so the
 * module's error handlers know which file was in use, and every exit clears
 * it again (the compiler turns the test on the local's address into the
 * frame-address test it emits before each clear).
 *
 * The game first waits for the async NAND machine to go idle, then insists
 * that the title's banner.bin is intact and that the file itself exists;
 * without both it treats the saved data as broken and hands the case to the
 * recovery handlers instead of reading it.  The read goes through the shared
 * staging buffer when one is allocated, and a short read closes the file and
 * runs the recovery handler for that error (-4 = NAND_RESULT_CORRUPT has its
 * own).  rmemcard_out_of_space is consumed here: only the first failure after
 * the module ran out of blocks asks for free space.
 */
/* Read a whole NAND file into buf: wait for the async machine to idle, require a valid banner and an existing file, read through the shared staging buffer when one is allocated, and run the module's recovery handlers on any failure. Returns 1 on success, 0 otherwise. */ int rmemcardReadFile(const char *path, void *buf, int len) {
    /* NANDFileInfo for the file (0x8C bytes, see revolution/NAND/nand.h);
     * the word in front of it is the one the exits test. */
    struct { int self; char info[0x8C]; } file;
    int banner_ok, was_out_of_space;
    char *logStrings;
    int bytes_read;
    int file_exists, result;

    logStrings = rmemcard_log_strings;
    rmemcard_current_path = (int)path;
    if (((int (*)(void *, void (*)(void)))rmemcard_wait_async)(logStrings + 0x550, rmemcard_yield) == 0) {
        if (&file.self != 0) rmemcard_current_path = 0; /* timed out waiting */
        return 0;
    }
    was_out_of_space = rmemcard_out_of_space;
    rmemcard_out_of_space = 0;
    banner_ok = rmemcard_test_banner_ok();
    file_exists = rmemcard_file_exists(path);
    if (banner_ok == 0 && file_exists == 0) {
        Abend_Log(logStrings + 0x560); /* no banner and no file to read */
        if (was_out_of_space != 0) rmemcard_recover_space(len);
        if (&file.self != 0) rmemcard_current_path = 0;
        return 0;
    }
    if (banner_ok == 0 || file_exists == 0) {
        Abend_Log(logStrings + 0x594); /* one of the two is missing */
        if (((int (*)(void))rmemcardRecover)() != 0) rmemcard_recover_space(len);
        if (&file.self != 0) rmemcard_current_path = 0;
        return 0;
    }
    result = NANDOpen(path, file.info, 1 /* NAND_ACCESS_READ */);
    if (result != 0) {
        Abend_Log(logStrings + 0x5CC, result);
        if (was_out_of_space != 0) rmemcard_recover_space(len);
        if (&file.self != 0) rmemcard_current_path = 0;
        return 0;
    }
    if (rmemcard_async_buffer != 0) {
        /* read into the shared staging buffer and copy out of it */
        if (len > RMEMCARD_ASYNC_BUFFER_SIZE) {
            Abend_Panic(logStrings + 0x5F0, len, RMEMCARD_ASYNC_BUFFER_SIZE);
        }
        bytes_read = NANDRead(file.info, (void *)rmemcard_async_buffer, len);
        if (bytes_read == len) {
            memcpy(buf, (void *)rmemcard_async_buffer, len);
        }
    } else {
        bytes_read = NANDRead(file.info, buf, len);
    }
    if (bytes_read != len) {
        Abend_Log(logStrings + 0x624, bytes_read);
        NANDClose(file.info);
        if (bytes_read == -4 /* NAND_RESULT_CORRUPT */) {
            ((void (*)(void))rmemcardCorruptReset)();
        } else if (((int (*)(void))rmemcardRecover)() != 0) {
            rmemcard_recover_space(len);
        }
        if (&file.self != 0) rmemcard_current_path = 0;
        return 0;
    }
    result = NANDClose(file.info);
    if (result != 0) {
        Abend_Log(logStrings + 0x644, result);
        if (&file.self != 0) rmemcard_current_path = 0;
        return 0;
    }
    if (&file.self != 0) rmemcard_current_path = 0;
    return 1;
}

#pragma push
#pragma optimization_level 3
void rmemcardPumpAsync(void) {
#define rmemcardSave    gRmemcardAsyncStateArray
#define bannerPath      lbl_8034E108
#define beginWrite      NandBeginWrite
#define writeIdle       rmemcardWriteStopped
#define writeDone       rmemcardWriteIsIdle
#define finishSave      nandSaveFinish
#define abortSave       nandSaveAbort
    char *saveState;

    /* Pump the rmemcard save once per call: step the low-level async NAND
     * write, then advance the outer save state: 2 starts the banner.bin write,
     * 3 starts the main file write once the banner write goes idle, and 4
     * finishes (or aborts on error) once that write goes idle. */
    rmemcardWriteStep((char *)&rmemcardSave + 4);
    saveState = (char *)&rmemcardSave;
    switch (rmemcardSave) {
    case 2:
        beginWrite(saveState + 4, bannerPath, *(int *)(saveState + 0x260), *(int *)(saveState + 0x264));
        rmemcardSave = 3;
        break;
    case 3:
        if (writeIdle((int *)(saveState + 4)) != 0) {
            if (writeDone((int *)(saveState + 4)) == 0) {
                beginWrite(saveState + 4, saveState + 0x270, *(int *)(saveState + 0x268), *(int *)(saveState + 0x26C));
                rmemcardSave = 4;
            } else abortSave(saveState);
        }
        break;
    case 4:
        if (writeIdle((int *)(saveState + 4)) != 0) {
            if (writeDone((int *)(saveState + 4)) == 0) finishSave(saveState);
            else abortSave(saveState);
        }
        break;
    }
#undef abortSave
#undef finishSave
#undef writeDone
#undef writeIdle
#undef beginWrite
#undef bannerPath
#undef rmemcardSave
}
#pragma pop
/* Finish the async NAND save: release the buffer handle (+0x260), clear the request fields (+0x264..+0x26C), and reset the state word (+0) to 0 (done). */
void nandSaveFinish(void *saveState) {
    releaseResource(*(int *)((char *)saveState + 0x260));
    *(int *)((char *)saveState + 0x260) = 0;
    *(int *)((char *)saveState + 0x264) = 0;
    *(int *)((char *)saveState + 0x268) = 0;
    *(int *)((char *)saveState + 0x26c) = 0;
    *(int *)saveState = 0;
}

/* Abort the async NAND save: release the buffer handle (+0x260), clear the request fields (+0x264..+0x26C), and set the state word (+0) to 1 (idle). */ void nandSaveAbort(void *state) {
    releaseResource(*(int*)((char*)state+0x260));
    *(int*)((char*)state+0x260)=0;
    *(int*)((char*)state+0x264)=0;
    *(int*)((char*)state+0x268)=0;
    *(int*)((char*)state+0x26c)=0;
    *(int*)state=1;
}

/* True when the rmemcard async NAND write state word is exactly IDLE (0);
   DONE (1) reports false. */
int rmemcardWriteIsIdle(int *writeState) { return *writeState == 0; }

#pragma push
#pragma opt_propagation off
/* True once the rmemcard async write machine whose context block is ctx has
 * stopped: its state word (RMEMCARD_WRITE_*) is below CREATE (2), i.e. IDLE (0)
 * or DONE (1).  False while it is still running (states 2..6). */
/* True when the async write machine is idle or done (state below CREATE). */ /* True when the async write machine is idle or done (state below CREATE). */ /* True when the async write machine is idle or done (state below CREATE). */ unsigned int rmemcardWriteStopped(int *state) {
    return *state < 2;
}
#pragma pop
extern int KERNEL_GetTimeMs(void);
extern char lbl_8034E024[];
extern int gRmemcardAsyncStateArray;
extern unsigned char lbl_80560035;
extern char lbl_8034E0BC[];
extern int HomeMenu_isActive(void);
extern int dispatchNandRequest(int);
extern char lbl_8034E130[];
extern char lbl_8034E108[];

#define nandLogPrintf   Abend_Log
#define sWriteStartFmt  lbl_8034E130

#pragma scheduling invalid_target
/* Begin an async NAND write: store the source buffer and byte count in ctx, copy the path into its filename field, reset the callback context and completion flags, set the step to CREATE, and log the start. */ void NandBeginWrite(void *ctx, const char *path, int buffer, int length) {
    unsigned char c;
    const char *origPath;
    const char *pathPtr;
    int charsLeft;
    char *filenameDst;

    /* Prepare an async NAND write in ctx: record the source buffer address and
     * byte count, copy the NAND path into the context's filename field, point
     * the async callback context back at this block, clear its completion flags
     * and set the state to CREATE (2) before logging the start of the write. */
    origPath = path;
    *(int *)((char *)ctx + 8) = buffer;
    pathPtr = origPath;
    *(int *)((char *)ctx + 4) = length;
    filenameDst = (char *)ctx + 0xC;
    charsLeft = 0x100;
    goto copy;
decrement:
    charsLeft--;
    if (charsLeft > 0) goto copy;
    filenameDst[-1] = 0;
    goto done;
copy:
    c = *pathPtr++;
    *filenameDst++ = c;
    if ((signed char)c != 0) goto decrement;
done:
    *(void **)((char *)ctx + 0x198) = ctx;
    *(int *)((char *)ctx + 0x258) = 0;
    *(char *)((char *)ctx + 0x250) = 0;
    *(int *)((char *)ctx + 0x254) = 0;
    *(int *)ctx = 2;
    nandLogPrintf(sWriteStartFmt, length, origPath);
}
#pragma scheduling on
extern void rmemcardWriteAsyncCallback(int, void **);
extern int NANDCreateAsync(const char *, unsigned char, unsigned char, void (*)(int, void **), void *);
extern int NANDOpenAsync(const char *, void *, unsigned char, void (*)(int, void **), void *);
extern int NANDWriteAsync(void *, const void *, unsigned int, void (*)(int, void **), void *);
extern int NANDCloseAsync(void *, void (*)(int, void **), void *);
extern char lbl_8034E114[];
extern char lbl_8034E158[];
extern char lbl_8034E168[];
extern char lbl_8034E184[];
extern char lbl_8034E194[];
extern char lbl_8034E1B4[];
extern char lbl_8034E1C4[];
extern char lbl_8034E1E8[];
extern char lbl_8034E1F8[];
extern char lbl_8034E218[];
#pragma scheduling invalid_target
extern char lbl_8034E114[], lbl_8034E158[], lbl_8034E168[], lbl_8034E184[];
extern char lbl_8034E194[], lbl_8034E1B4[], lbl_8034E1C4[], lbl_8034E1E8[];
extern char lbl_8034E1F8[], lbl_8034E218[], gNandSaveCorrupt;

/* Steps of the async NAND file-write machine in rmemcardWriteStep.  The context block
 * it walks (arg0) holds, at these offsets:
 *   0x000 state        - current step (values below)
 *   0x004 length       - byte count to write
 *   0x008 buffer       - source data
 *   0x00C filename     - NAND path (e.g. "banner.bin"), set by NandBeginWrite
 *   0x10C nand_info    - NANDInfo handle of the open file
 *   0x198 cb_ctx       - points back to this block; handed to the async calls
 *   0x250 async_done   - set to 1 by the completion callback rmemcardWriteAsyncCallback
 *   0x254 async_result - result the callback left behind
 *   0x258 error        - result reported back to the caller
 */
enum {
    RMEMCARD_WRITE_IDLE     = 0,   /* stopped / failed */
    RMEMCARD_WRITE_DONE     = 1,   /* finished */
    RMEMCARD_WRITE_CREATE   = 2,   /* NANDCreateAsync */
    RMEMCARD_WRITE_OPEN     = 3,   /* NANDOpenAsync   */
    RMEMCARD_WRITE_WRITE    = 4,   /* NANDWriteAsync  */
    RMEMCARD_WRITE_CLOSE    = 5,   /* NANDCloseAsync  */
    RMEMCARD_WRITE_FINISHED = 6    /* report success  */
};

#pragma scheduling invalid_target
/* rmemcardWriteStep - one step of the removable-memory-card ("rmemcard") async
 * NAND file write.  Called repeatedly (from rmemcardPumpAsync); each call advances
 * the machine in ctx by one NAND operation.  The async calls all complete
 * through rmemcardWriteAsyncCallback, which sets ctx's async_done flag (0x250) and stores the
 * operation's result in async_result (0x254); the machine polls that flag,
 * checks the result, and either moves to the next step or bails out to IDLE
 * recording the error in ctx+0x258.  Steps: create -> open -> write -> close.
 */
/* One step of the removable-memory-card async NAND file-write state machine: advances the create -> open -> write -> close -> finished sequence when the pending async operation completes, recording any error in the context. */ void rmemcardWriteStep(void *ctx) {
    char *ctxBytes = (char *)ctx;
    unsigned char *ctxFlags = (unsigned char *)ctx;
    int step = *(int *)ctxBytes;
    int opStatus = 0;
    int nandResult;

    switch (step) {
    case RMEMCARD_WRITE_CREATE:
        ctxFlags[0x250] = opStatus;
        *(int *)(ctxBytes + 0x254) = opStatus;
        nandResult = NANDCreateAsync(ctxBytes + 0xC, 0x30, 0, rmemcardWriteAsyncCallback, ctxBytes + 0x198);
        if (nandResult != 0) {
            Abend_Log(lbl_8034E114, lbl_8034E218, nandResult); /* "rmemcard: %s failed (%d)", "NANDCreateAsync" */
            *(int *)ctxBytes = opStatus;
            *(int *)(ctxBytes + 0x258) = nandResult;
        } else *(int *)ctxBytes = RMEMCARD_WRITE_OPEN;
        break;
    case RMEMCARD_WRITE_OPEN:
        if (ctxFlags[0x250] != opStatus) {          /* create has finished */
            opStatus = *(int *)(ctxBytes + 0x254);
            if (opStatus == 0 || opStatus == -6) { /* created OK, or already existed */
                ctxFlags[0x250] = 0;
                *(int *)(ctxBytes + 0x254) = 0;
                nandResult = NANDOpenAsync(ctxBytes + 0xC, ctxBytes + 0x10C, 2, rmemcardWriteAsyncCallback, ctxBytes + 0x198);
                if (nandResult != 0) {
                    Abend_Log(lbl_8034E114, lbl_8034E1F8, nandResult); /* "NANDOpenAsync" */
                    *(int *)ctxBytes = RMEMCARD_WRITE_IDLE;
                    *(int *)(ctxBytes + 0x258) = nandResult;
                } else *(int *)ctxBytes = RMEMCARD_WRITE_WRITE;
            } else {
                if (opStatus == -11) {           /* title not found: needs a create */
                    gNandSaveCorrupt = 1;
                    dispatchNandRequest(5);
                }
                opStatus = *(int *)(ctxBytes + 0x254);
                Abend_Log(lbl_8034E114, lbl_8034E1E8, opStatus); /* "NANDCreateAsync" */
                *(int *)(ctxBytes + 0x258) = opStatus;
                *(int *)ctxBytes = RMEMCARD_WRITE_IDLE;
            }
        }
        break;
    case RMEMCARD_WRITE_WRITE:
        if (ctxFlags[0x250] != 0) {               /* open has finished */
            opStatus = *(int *)(ctxBytes + 0x254);
            if (opStatus == 0) {
                ctxFlags[0x250] = 0;
                *(int *)(ctxBytes + 0x254) = 0;
                nandResult = NANDWriteAsync(ctxBytes + 0x10C, (const void *)*(int *)(ctxBytes + 8),
                                        *(unsigned int *)(ctxBytes + 4), rmemcardWriteAsyncCallback, ctxBytes + 0x198);
                if (nandResult != 0) {
                    Abend_Log(lbl_8034E114, lbl_8034E1C4, nandResult); /* "NANDWriteAsync" */
                    *(int *)ctxBytes = RMEMCARD_WRITE_IDLE;
                    *(int *)(ctxBytes + 0x258) = nandResult;
                    NANDClose(ctxBytes + 0x10C);
                } else *(int *)ctxBytes = RMEMCARD_WRITE_CLOSE;
            } else {
                Abend_Log(lbl_8034E114, lbl_8034E1B4, opStatus); /* "NANDOpenAsync" */
                *(int *)(ctxBytes + 0x258) = opStatus;
                *(int *)ctxBytes = RMEMCARD_WRITE_IDLE;
            }
        }
        break;
    case RMEMCARD_WRITE_CLOSE:
        if (ctxFlags[0x250] != 0) {               /* write has finished */
            opStatus = *(int *)(ctxBytes + 0x254);
            if (opStatus == *(int *)(ctxBytes + 4)) { /* wrote the whole buffer */
                ctxFlags[0x250] = 0;
                *(int *)(ctxBytes + 0x254) = 0;
                nandResult = NANDCloseAsync(ctxBytes + 0x10C, rmemcardWriteAsyncCallback, ctxBytes + 0x198);
                if (nandResult != 0) {
                    Abend_Log(lbl_8034E114, lbl_8034E194, nandResult); /* "NANDCloseAsync" */
                    *(int *)ctxBytes = RMEMCARD_WRITE_IDLE;
                    *(int *)(ctxBytes + 0x258) = nandResult;
                    NANDClose(ctxBytes + 0x10C);
                } else *(int *)ctxBytes = RMEMCARD_WRITE_FINISHED;
            } else {
                Abend_Log(lbl_8034E114, lbl_8034E184, opStatus); /* "NANDWriteAsync" */
                *(int *)(ctxBytes + 0x258) = opStatus;
                *(int *)ctxBytes = RMEMCARD_WRITE_IDLE;
                NANDClose(ctxBytes + 0x10C);
            }
        }
        break;
    case RMEMCARD_WRITE_FINISHED:
        if (ctxFlags[0x250] != 0) {               /* close has finished */
            opStatus = *(int *)(ctxBytes + 0x254);
            if (opStatus == 0) {
                *(int *)ctxBytes = RMEMCARD_WRITE_DONE;
                Abend_Log(lbl_8034E168, *(int *)(ctxBytes + 4), ctxBytes + 0xC); /* "rmemcard: Wrote %db to %s" */
            } else {
                Abend_Log(lbl_8034E114, lbl_8034E158, opStatus); /* "NANDCloseAsync" */
                *(int *)(ctxBytes + 0x258) = opStatus;
                *(int *)ctxBytes = RMEMCARD_WRITE_IDLE;
                NANDClose(ctxBytes + 0x10C);
            }
        }
        break;
    }
}
#pragma scheduling on
/* NAND completion callback for the rmemcard write machine: record @p result in
   the context's async_result (+0x254) and raise its async_done flag (+0x250). */
void rmemcardWriteAsyncCallback(int result, void **cb_ctx) {
    void *ctx = *cb_ctx;
    *(int *)((char *)ctx + 0x254) = result;
    *(char *)((char *)ctx + 0x250) = 1;
}

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
int rmemcardWaitAsync(void *opName, void (*pump)(void), int unused) {
    /* Wait for the NAND/memcard async machine to go idle (rmemcard_async_state < 2),
       pumping once per pass; log a timeout and return 0 past 4000 ms or on clock
       rollback, otherwise return 1. */
    int startMs;
    void *name;
    void (*pump_cb)(void);
    name = opName;
    pump_cb = pump;
    startMs = KERNEL_GetTimeMs();
    goto check;
loop:
    {
        int nowMs = KERNEL_GetTimeMs();
        if (nowMs < startMs || nowMs > startMs + 0xFA0) {
            Abend_Log(rmemcard_timeout_msg, name, nowMs - startMs);
            return 0;
        }
        pump_cb();
    }
check:
    if (rmemcard_async_state >= 2)
        goto loop;
    return 1;
}
#pragma scheduling on
extern int getResourceData(const char *, int, void *, void *, int, int);
extern void WaitForNamedResource(const char *);
extern char rmemcardLogStrings[];
extern char lbl_8034E0E8[];
extern char lbl_8034E0F8[];
extern void *memcpy(void *, const void *, unsigned int);
/* nandBeginWrite - begin an asynchronous NAND save of `size` bytes from `src` to
 * the file named `path`: wait for the async save machine to go idle, stage the
 * payload in the shared buffer, release the old banner resource and arm the
 * banner + data write, then copy the target name into the save context.
 * Returns 1 once armed, 0 on a timeout or if the save was flagged invalid. */
/* Begin an async NAND save: wait for the write machine to idle, stage src into the shared buffer, arm RMEMCARD_WRITE_CREATE with the banner resource and a 0x100-truncated copy of path; returns 1 when armed, 0 on timeout or invalid save flag. */ /* Stage a NAND create/write: copy src into the async buffer, build the RMEMCARD_WRITE_CREATE request with the banner resource and truncated destination path, and return 0 if the async machine is busy or NAND is invalid. */ int nandBeginWrite(char *path, void *src, int size) {
#define rmemcard_wait_async   rmemcardWaitAsync
#define rmemcard_yield        rmemcardYield
#define rmemcard_log_strings  rmemcardLogStrings
#define nandLogPrintf         Abend_Log
#define gNandSaveInvalid      gNandSaveCorrupt
#define rmemcard_async_buffer gMemcardAsyncBuffer
#define rmemcard_async_state  gRmemcardAsyncStateArray
#define BANNER_RES_TAG        0x5256424E
#define MAX_NAME_LEN          0x100
    char *ctx;
    int buffer;
    int charsLeft;
    char *nameDst;
    int dummy;

    if (((int (*)(void *, void (*)(void)))rmemcard_wait_async)(rmemcard_log_strings + 0x694, rmemcard_yield) == 0) {
        nandLogPrintf(rmemcard_log_strings + 0x6A8);
        return 0;
    }
    if ((unsigned char)gNandSaveInvalid != 0) {
        nandLogPrintf(rmemcard_log_strings + 0x6D8);
        return 0;
    }
    memcpy((void *)rmemcard_async_buffer, src, size);
    buffer = rmemcard_async_buffer;
    *(int *)&rmemcard_async_state = RMEMCARD_WRITE_CREATE;
    WaitForNamedResource(lbl_8034E0F8);
    ctx = (char *)&rmemcard_async_state;
    *(int *)(ctx + 0x260) = getResourceData(lbl_8034E0E8, BANNER_RES_TAG, &dummy, ctx + 0x264, 0, 0);
    nameDst = ctx + 0x270;
    charsLeft = MAX_NAME_LEN;
    *(int *)(ctx + 0x268) = buffer;
    *(int *)(ctx + 0x26C) = size;
    while ((*nameDst++ = *path++) != 0) {
        if (--charsLeft <= 0) {
            nameDst[-1] = 0;
            break;
        }
    }
    return 1;
#undef MAX_NAME_LEN
#undef BANNER_RES_TAG
#undef rmemcard_async_state
#undef rmemcard_async_buffer
#undef gNandSaveInvalid
#undef nandLogPrintf
#undef rmemcard_log_strings
#undef rmemcard_yield
#undef rmemcard_wait_async
}

__declspec(section ".data") extern int gRmemcardAsyncStateArray;
struct NandSaveState {
    int state;
    char pad[0x258];
    int field;
};
#pragma push
#pragma scheduling 603
/* Poll the async NAND save's recorded result once per UI frame: guarded by the busy flag
 * lbl_80560035 and skipped while the home menu is active, it checks the idle save state
 * machine (gRmemcardAsyncStateArray) for a finished async write whose result at +0x25C failed with
 * -9 (dispatch recovery request 6) or -11 (title not found; dispatch create request 5),
 * logging anything else, then clears the recorded result and the busy flag. */
void pollNandSaveResult(void) {
    if (lbl_80560035 == 0) {
        switch (HomeMenu_isActive()) {
        case 0:
            break;
        default:
            return;
        }
        lbl_80560035 = 1;
        if (gRmemcardAsyncStateArray == 1) {
            switch (*(int *)((char *)&gRmemcardAsyncStateArray + 0x25C)) {
            case 0:
                break;
            case -9:
                dispatchNandRequest(6);
                break;
            case -11:
                dispatchNandRequest(5);
                break;
            default:
                Abend_Log(lbl_8034E0BC);
                break;
            }
        }
        *(int *)((char *)&gRmemcardAsyncStateArray + 0x25C) = 0;
        lbl_80560035 = 0;
    }
}
#pragma pop
/* No-op NAND-save hook: game-menu init passes this a callback pointer (startMemoryUiFlow), but this build discards it. */
/* No-op NAND-save hook: game-menu init passes this a callback pointer (startMemoryUiFlow), but this build discards it. */ void nandSaveNoopHook(void) {}

/* No-op callback-registration hook: startup passes it a menu-handler function
 * pointer (startTimedAction), but this build ignores the registration. */
/* No-op callback-registration hook: startup passes it a menu-handler function pointer (startTimedAction), but this build ignores the registration. */ void ignoreMenuHandlerRegistrationNoop(void) {}

/* No-op NAND-save hook: game-menu init passes this a callback pointer (fn_8023F0E8), but this build discards it. */
/* No-op hook; InitGameMenuSubsystems passes it the save-confirm UI callback (fn_8023F0E8), shutdown passes 0; this build discards both. */ void ignoreSaveConfirmCallbackNoop(void) {}

/* No-op NAND-save hook: game-menu init passes this a callback pointer (fn_8023F4B8), but this build discards it. */
/* No-op NAND-save hook: game-menu init/shutdown pass this a callback pointer (fn_8023F4B8), but this build discards it. */ void ignoreNandSaveCallbackNoop(void) {}

/* No-op NAND-save hook: game-menu init passes this a callback pointer (fn_8023F694), but this build discards it. */
/* No-op NAND-save hook: second callback pointer passed by InitGameMenuSubsystems, discarded by this build. */ void nandSaveNoopHook2(void) {}

/* No-op callback-registration hook: startup passes it a menu-handler function
 * pointer (fn_8023F2C4), but this build ignores the registration. */
/* No-op callback-registration hook: menu init/shutdown pass it a menu-handler function pointer (fn_8023F2C4), but this build ignores the registration. */ void ignoreMenuHandlerRegistrationNoop2(void) {}

/* No-op NAND-save hook: game-menu init passes this a callback pointer (fn_8023EEF8), but this build discards it. */
/* No-op NAND-save hook: callback pointer passed by Init/ShutdownGameMenuSubsystems, discarded by this build. */ void nandSaveNoopHook3(void) {}

/* No-op NAND-save hook: game-menu init passes this a callback pointer (fn_8023ED30), but this build discards it. */
/* No-op NAND-save hook: game-menu init passes this a callback pointer (fn_8023ED30), but this build discards it. */ void ignoreNandSaveCallbackNoop2(void) {}

