extern void *gPendingTrackMusicSong;
extern void *memcpy(void *, const void *, unsigned long);
extern char lbl_80560060;
extern char gScannedSongTable[0x610];
extern int spuChannelSlots;
extern char gSoundEnabled;
extern char gSoundStartPending;
extern float lbl_805651C4;
extern float masterSoundVolume;
extern int spuSetVoiceRate(int, float);
extern int spuSetVoiceVolume(int, float);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_805600C8;
extern void *gMusicDashSongCount;
extern int waitForMp3ThreadExit(void);
long gMp3Stream[16] = {0};
static char sMp3TrackTitle[0x60] = {0};
static long sMp3MemStreams[6] = {0};
typedef struct {
    long unk0;
    void *cacheConfig;
    signed char driveLetter;
    unsigned char flags;
    unsigned short unkA;
} Mp3VfDriveState;

typedef struct {
    void *cachePages;
    void *cacheBuffers;
    unsigned short fatPages;
    unsigned short dataPages;
    unsigned long mode;
    long unk10;
} Mp3VfCacheConfig;

static Mp3VfDriveState sMp3VfDriveState = {0};
static Mp3VfCacheConfig sMp3VfCacheConfig = {0};
static char sMp3VfCachePages[0x140] = {0};
static char sMp3VfCacheBuffers[0x1000] = {0};
static char sMp3SongTable[100 * 0x610] = {0};
extern char mp3MemoryStreamVtable[];
__declspec(section ".rodata") extern long lbl_8034E9B0;
__declspec(section ".data") extern char gSongTableMutex;
extern long vfCloseFile(long);
/* The game's MP3 stream source, the one object at gMp3Stream.  It plays
 * either from a VF file (openMp3StreamFile installs vtable lbl_8034E9B0) or from a
 * block of memory (openMp3StreamMemory installs mp3MemoryStreamVtable); the four virtual slots
 * are close/destroy, seek, size and read(dst, size). */
typedef struct {
    long *vtable; /* 0x00 lbl_8034E9B0 (file) or mp3MemoryStreamVtable (memory) */
    long file;    /* 0x04 VFFile handle, or the buffer to play from */
    long size;    /* 0x08 file size; the buffer's read position */
    long length;  /* 0x0C the buffer's size */
} Mp3Stream;
#define mp3StreamFile_vtable lbl_8034E9B0 /* the file-backed stream's vtable */
#define mp3StreamOpen        lbl_80560060 /* 1 while a stream is set up */
#define gMp3AbortRequested   lbl_805600C8 /* 1 until the current track has aborted */
#define VFCloseFile          vfCloseFile  /* VF close; 0 on success */
extern char lbl_8055D278;
extern char lbl_8055D280;
__declspec(section ".rodata") extern long lbl_8034E260;
extern long jumptable_8034E2F8[];
extern int OSReport(const char *, ...);
extern char sMp3SdInsertedFmt[];
extern char gSdCardPresent;
extern int gSdInsertCount;
extern int pcmSampleBuffer;
extern int pcmBufferSize;
extern int pcmWritePos;
extern char gMp3ThreadRunning;
extern char gMp3ThreadExited;
extern char mp3AbortBlockingMsg[];
extern char mp3AbortTimedOutMsg[];
extern int KERNEL_GetTimeMs(void);
extern long Abend_Log(char *, long);
/* One song of the table lbl_80508818 (and of its playlist copy gScannedSongTable):
 * the directory it was found in (0x200), its file name (0x208) and that name
 * with every non-ASCII byte replaced by '?' (0x208).  See scanSongDirectory. */
typedef struct {
    char bytes[0x200]; /* 0x000 */
} SongDirPath;         /* 0x200 */
typedef struct {
    char bytes[0x208]; /* 0x000 */
} SongName;            /* 0x208 */
typedef struct {
    SongDirPath dirPath; /* 0x000 */
    SongName fileName;   /* 0x200 */
    SongName safeName;   /* 0x408 */
} SongEntry;             /* 0x610 */
#pragma push
#pragma scheduling invalid_target
/* Install the memory-backed MP3 stream vtable and buffer, mark the stream open, and return it. */
/* Point the global MP3 stream at a memory buffer (installing the memory-source vtable), mark it open and return it. */ long *openMp3StreamMemory(long buffer, long bufferSize) {
    Mp3Stream *stream = (Mp3Stream *)gMp3Stream;
    mp3StreamOpen = 1;
    if (stream != 0) {
        stream->file = buffer;
        stream->vtable = (long *)&mp3MemoryStreamVtable;
        stream->length = bufferSize;
    }
    return (long *)stream;
}
#pragma scheduling on
#pragma pop
extern char lbl_8055D258; /* "r": the read-only mode VFFileOpen gets */
extern long vfOpenFile(long, void *);
extern long vfGetFileInfo(long, long *);
#define VFFileOpen      vfOpenFile /* open a VF file (VFipf2_fopen thunk): handle or 0 */
#define VFFileInfo      vfGetFileInfo /* fill a file-info buffer (VFiPFFILE_GetFileInfo): 0/1 mask */
#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* Open an MP3 stream handle by id/path, populate info, or log and clean up on failure. */
extern "C" long *openMp3StreamFile(long path) {
    extern long Abend_Log(char *, long);
    class Obj {
    public:
        virtual void f(int);
    };
    long info[8];
    register Mp3Stream *obj;

    obj = (Mp3Stream *)gMp3Stream;
    mp3StreamOpen = 1;
    if (obj != 0) {
        obj->vtable = (long *)&mp3StreamFile_vtable;
        obj->file = VFFileOpen(path, &lbl_8055D258);
        obj->size = 0;
        if (obj->file != 0) {
            if (VFFileInfo(obj->file, info) == 0) obj->size = info[0];
            else {
                ((long (*)(char *, ...))Abend_Log)((char *)&lbl_8034E260, path);
                VFCloseFile(obj->file);
                obj->file = 0;
            }
        }
    }
    if (obj->file != 0) return (long *)obj;
    if (obj != 0) ((Obj *)obj)->f(1);
    return 0;
}
#pragma cplusplus reset
#pragma pop
/* Deleting destructor of the file-backed MP3 stream -- slot 0x8 of vtable
 * lbl_8034E9B0, which deleteObjectIfPresent calls as destroy(1) when the stream is torn
 * down.  It installs the destructor's vtable, closes the VF file the stream
 * plays from, and clears the "stream open" flag when the delete flag is set;
 * the stream is the static object at gMp3Stream, so there is nothing to
 * free here. */
/* Deleting destructor of the file-backed MP3 stream: installs the destructor vtable, closes the VF file, and clears the stream-open flag when deleting. */ void *destroyMp3StreamFile(Mp3Stream *stream, long deleteFlag) {
    long fileHandle;
    if (stream != 0) {
        fileHandle = stream->file;
        stream->vtable = &mp3StreamFile_vtable;
        if (fileHandle != 0) {
            VFCloseFile(fileHandle);
            stream->file = 0;
        }
        if (deleteFlag > 0) mp3StreamOpen = 0;
    }
    return stream;
}

#pragma push
#pragma cplusplus on
// Calls the deleting destructor (vtable slot 0x8, delete flag 1) on a polymorphic object, if non-null.
/* Call the object's deleting destructor (vtable slot 0x8, delete flag 1) if it is non-null. */ extern "C" void deleteObjectIfPresent(void *obj) {
    class Destroyable {
    public:
        virtual void destroy(int);
    };
    if (obj == 0) return;
    ((Destroyable *)obj)->destroy(1);
}
#pragma cplusplus reset
#pragma pop
#pragma push
#pragma scheduling invalid_target
/* Returns the name of an MP3 decoder error code, for log messages
 * ("NO_ERR", "SYNC_ERR", ... or "???" for codes it doesn't know). */
/* Name of an MP3 decoder error code for log messages ("NO_ERR", "SYNC_ERR", ... or "???" when unknown). */ void *mp3ErrorName(long errorCode) {
#define mp3Strings   lbl_8034E260 /* the mp3 module's string block */
#define strNoError   lbl_8055D278 /* "NO_ERR" */
#define strUnknown   lbl_8055D280 /* "???" */
    char *strings = (char *)&mp3Strings;
    switch (errorCode) {
    case 0: return &strNoError;
    case 8: return strings + 0x2C;   /* "SYNC_ERR" */
    case 14: return strings + 0x38;  /* "LAYER_ERR" */
    case 15: return strings + 0x44;  /* "BITRATE_ERR" */
    case 16: return strings + 0x50;  /* "SFREQ_ERR" */
    case 17: return strings + 0x5C;  /* "BLOCKTYPE_ERR" */
    case 18: return strings + 0x6C;  /* "TABLE_SEL_ERR" */
    case 19: return strings + 0x7C;  /* "LENGTH_ERR" */
    case -10: return strings + 0x88; /* "BYTES_DISC_ERR" */
    default: return &strUnknown;
    }
#undef strUnknown
#undef strNoError
#undef mp3Strings
}
#pragma scheduling on
#pragma pop

#pragma push
#pragma scheduling invalid_target
void mp3SdInsertedCallback(long slotChar) {
    /* SD card insert callback: log insertion and flag the card present. */
    OSReport((const char *)&sMp3SdInsertedFmt, slotChar);
    *(volatile char *)&gSdCardPresent = 1;
    ++*(volatile int *)&gSdInsertCount;
}
#pragma scheduling on
#pragma pop
extern char lbl_8034E390[];
extern char lbl_8034E3E0[];
extern char lbl_8034E3F0[];
extern char lbl_805076B8[];
extern int lbl_8056007C;
extern void *lbl_8055D274;
extern char lbl_8055D2A4;
extern int checkCardUnmountFail(signed char, int);
extern int detachDriveSlot(signed char);
extern int scanSongDirectory(void *, int);
#pragma push
#pragma scheduling invalid_target
/* RealName: Mp3SdCardRemovedCallback_802E9CAC */
/* MP3 SD-card-removed handler: logs the event char, clears the SD-present flag and bumps the SD insert count. */ void Mp3SdCardRemovedCallback(int eventChar) {
    /* Log SD card removal, clear the ready flag, and bump the callback counter. */
    OSReport((const char *)&lbl_8034E390, eventChar);
    *(volatile char *)&gSdCardPresent = 0;
    ++*(volatile int *)&gSdInsertCount;
}
#pragma scheduling on
#pragma pop
extern long initVfSystem(long, void *, void *);
extern long registerStatusCallbacks(long, void (*)(long), void (*)(int));
extern long dispatchVfDriveRequest(long, long, long, void *);
extern void Abend_Panic(const char *, ...);
#pragma push
#pragma scheduling invalid_target
void fn_802E9CF0(void) {
    char *strings = (char *)&lbl_8034E260;
    char *base = (char *)gMp3Stream;
    char *config = base + 0xC4;
    char *state;
    *(void *volatile *)(base + 0xC4) = base + 0xD8;
    *(void *volatile *)(config + 4) = base + 0x218;
    *(volatile short *)(config + 8) = 4;
    *(volatile short *)(config + 10) = 4;
    *(volatile long *)(config + 12) = 1;
    *(void *volatile *)(state + 4) = config;
    state = base + 0xB8;
    if (initVfSystem(0x20000, state, config) != 0)
        Abend_Panic(strings + 0x14C);
    if (registerStatusCallbacks(0, mp3SdInsertedCallback, Mp3SdCardRemovedCallback) != 0)
        Abend_Panic(strings + 0x15C);
    if (dispatchVfDriveRequest(0, 0, 0, base + 0xB8) != 0)
        Abend_Panic(strings + 0x170);
    gSdCardPresent = ((unsigned char *)(base + 0xB8))[9] >> 4 & 1;
}

#pragma dont_inline on
/* Report SD card unmount/detach check failures for the active card slot after shutting down the MP3 stream. */
void reportCardCheckFailures(void) {
    #define sFAUnmountFailMsg lbl_8034E3E0
    #define sFADetachFailMsg lbl_8034E3F0
    #define gCardStatus lbl_805076B8
    #define CardCheckUnmountError checkCardUnmountFail
    #define CardCheckDetachError detachDriveSlot
    #define AbendReport Abend_Log
    #define PanicAbort Abend_Panic
    if (CardCheckUnmountError((signed char)gCardStatus[8], 1) != 0) {
        ((long (*)(char *, ...))AbendReport)((char *)&sFAUnmountFailMsg);
    }
    if (CardCheckDetachError((signed char)*(gCardStatus + 8)) != 0) {
        PanicAbort((const char *)&sFADetachFailMsg);
    }
    #undef sFAUnmountFailMsg
    #undef sFADetachFailMsg
    #undef gCardStatus
    #undef CardCheckUnmountError
    #undef CardCheckDetachError
    #undef AbendReport
    #undef PanicAbort
}
#pragma dont_inline reset

#pragma pop
extern char gSdCardPresent, lbl_8055D2A4;
#pragma push
#pragma scheduling invalid_target
/* Copy a song file name into a display buffer, keeping ASCII bytes and writing one '?' for each multi-byte (Shift-JIS) character, stopping one short of capacity to keep the result terminated. */ void copyAsciiSongName(unsigned char *dest, const unsigned char *src, int capacity) {
    while (capacity > 1 && (signed char)*src != 0) {
        if (*src < 0x80) {
            *dest++ = *src++;
            capacity--;
        } else {
            *dest++ = '?';
            src++;
            capacity--;
            if ((signed char)*src != 0) {
                src++;
            }
        }
    }
    *dest = 0;
}

#pragma processor 750
#pragma use_lmw_stmw off
void mp3BgCallback(void) {
    extern int OSTryLockMutex(void *);
    extern void OSUnlockMutex(void *);
    extern int gSongTableChangeCount;
    extern int lbl_8056007C;
    extern int lbl_805600CC;
    extern int pcmReadPos;
    extern int pcmWritePos;
    extern int lbl_805600BC;
    extern char lbl_805600C9;
    extern char lbl_805600D2;
    extern char gSoundStartPending;
    extern char gSongTableMutex;
    extern char lbl_80508818[];
    extern int gMusicSampleRate;
    extern int gAppliedSampleRate;
    extern float lbl_805651B8;
    extern float lbl_805651BC, lbl_805651C0, lbl_805651C8, lbl_805651CC, lbl_805651D0;
    extern void spuChannelStartLoop(int);
    extern void spuSetVoiceSurroundPan(int, float);
    extern void spuChannelStop(int);
    char *strings = (char *)&lbl_8034E260;

    if ((unsigned char)lbl_805600D2 != 0) {
        int i;
        ((long (*)(char *, ...))Abend_Log)(strings + 0x1A0);
        for (i = 0; i < 2; i++)
            spuChannelStartLoop((&spuChannelSlots)[i]);
        lbl_805600D2 = 0;
    }

    if (OSTryLockMutex(&gSongTableMutex) != 0) {
        int *changeCounter = (int *)&gSongTableChangeCount;
        int changed;
        if (changeCounter[0] != changeCounter[1]) {
            changeCounter[1] = changeCounter[0];
            changed = 1;
        } else {
            changed = 0;
        }
        if (changed != 0) {
            int count;
            SongEntry *entry;
            int i;
            count = lbl_8056007C;
            *(int *)&gMusicDashSongCount = count;
            for (i = 0; i < lbl_8056007C; i++) {
                SongEntry *src = (SongEntry *)lbl_80508818 + i;
                SongEntry *dst = (SongEntry *)gScannedSongTable + i;
                dst->dirPath = src->dirPath;
                dst->fileName = src->fileName;
                dst->safeName = src->safeName;
            }
            ((long (*)(char *, ...))Abend_Log)(strings + 0x1CC);
            for (entry = (SongEntry *)gScannedSongTable, i = 0; i < *(int *)&gMusicDashSongCount; entry++, i++)
                ((long (*)(char *, ...))Abend_Log)(strings + 0x1DC, i, entry->safeName.bytes);
        }
        OSUnlockMutex(&gSongTableMutex);
    }

    if (*(volatile unsigned char *)&gSoundStartPending != 0 || gMusicSampleRate != gAppliedSampleRate) {
        if (lbl_805600BC >= 0x23FE0 || *(volatile unsigned char *)&gSoundStartPending == 0) {
            int song;
            int i;
            ((long (*)(char *, ...))Abend_Log)(strings + 0x1E8, pcmWritePos, (&pcmReadPos)[0], (&pcmReadPos)[1]);
            if ((&pcmReadPos)[0] != (&pcmReadPos)[1])
                ((long (*)(char *, ...))Abend_Log)(strings + 0x208);
            song = (&pcmReadPos)[0];
            for (i = 0; i < 2; i++) {
                spuChannelStop((&spuChannelSlots)[i]);
                (&pcmReadPos)[i] = song;
                lbl_805600D2 = 1;
            }
            gSoundStartPending = 0;
            {
                int j;
                for (j = 0; j < 2; j++)
                    spuSetVoiceRate((&spuChannelSlots)[j], (float)gMusicSampleRate / 44100.0f);
            }
            gAppliedSampleRate = gMusicSampleRate;
        }
    }

    {
        float f;
        int i;
        if ((unsigned char)lbl_805600C9 != 0) {
            int delta = KERNEL_GetTimeMs() - lbl_805600CC;
            float t = (lbl_805651BC * (float)delta - lbl_805651C4) / lbl_805651C8;
            float temp;
            f = lbl_805651C0;
            {
                float chosen;
                if (f < t) {
                    chosen = f;
                } else {
                    chosen = t;
                }
                f = chosen;
            }
            f = f > lbl_805651C4 ? f : lbl_805651C4;
            temp = lbl_805651C0 + f * lbl_805651CC;
            f = temp;
        } else {
            f = lbl_805651C0;
        }
        {
            for (i = 0; i < 2; i++) {
                float vol;
                int en = 0;
                if ((unsigned char)gSoundEnabled != 0 && (unsigned char)gSoundStartPending == 0) en = 1;
                vol = en ? masterSoundVolume * f : lbl_805651C4;
                spuSetVoiceVolume((&spuChannelSlots)[i], vol);
                spuSetVoiceSurroundPan((&spuChannelSlots)[i], lbl_805651D0);
            }
        }
    }
}
// Scans a directory (and up to maxDepth-1 levels below it) for .mp3 files,
// appending each one to the song table lbl_80508818 -- 100 entries of 0x610:
// the directory it was found in (0x200), its file name (0x208) and that name
// with every non-ASCII byte replaced by '?' (0x208). lbl_8056007C counts them.
#pragma push
#pragma dont_inline on
int scanSongDirectory(void *dirPath, int maxDepth) {
    /* Recursively scan a directory for .mp3 files and append each one to the
       100-entry song table: directory, file name, and an ASCII-safe name copy. */
    #define songCount      lbl_8056007C
    #define songTable      lbl_80508818
    #define findPatternFmt lbl_8055D284 /* "%s/*" */
    #define curDirName     lbl_8055D28C /* "." */
    #define parentDirName  lbl_8055D290 /* ".." */
    #define childPathFmt   lbl_8055D294 /* "%s/%s" */
    #define mp3Extension   lbl_8055D29C /* ".mp3" */
    extern void boundedSprintf(char *, long, const char *, ...);
    extern int vfFindFirstFile(char *, int, char *);
    extern int vfFindNextFile(char *);
    extern char *gameStrrchr(char *, int);
    extern int strcmp(const char *, const char *);
    extern int stricmp(const char *, const char *);
    extern unsigned long strlen(const char *);
    extern char *strncpy(char *, const char *, unsigned long);
    extern char findPatternFmt, curDirName, parentDirName, childPathFmt, mp3Extension;
    extern char songTable[];
    char pattern[0x100];
    char childPath[0x200];
    char findData[0x448];
    char *strings = (char *)&lbl_8034E260;
    char *baseName;
    char *entryName;
    char *ext;
    char *destEntry;
    int result;

    boundedSprintf(pattern, 0x100, &findPatternFmt, (char *)dirPath);
    result = vfFindFirstFile(pattern, 0x71, findData);
    if (result == 0) {
        baseName = findData + 0x22D;
        do {
            if (songCount < 100) {
                entryName = findData + 0x22D;
                if (findData[0x23A] != 0) entryName = findData + 0x23A;
                if ((findData[0x22C] & 0x10) && maxDepth > 0) {
                    if (*entryName != 0 && strcmp(entryName, &curDirName) != 0 && strcmp(entryName, &parentDirName) != 0) {
                        if (strlen(baseName) + strlen((char *)dirPath) + 1 < 0x200) {
                            boundedSprintf(childPath, 0x200, &childPathFmt, (char *)dirPath, baseName);
                            scanSongDirectory(childPath, maxDepth - 1);
                        } else {
                            ((long (*)(char *, ...))Abend_Log)(strings + 0x230);
                        }
                    }
                } else if ((ext = gameStrrchr(entryName, 0x2E)) != 0 && stricmp(ext, &mp3Extension) == 0) {
                    destEntry = songTable + songCount * 0x610;
                    if (strlen(findData + 0x22D) < 0x208 && strlen((char *)dirPath) < 0x200) {
                        strncpy(destEntry + 0x200, findData + 0x22D, 0x207);
                        destEntry[0x407] = 0;
                        copyAsciiSongName((unsigned char *)(destEntry + 0x408), (unsigned char *)entryName, 0x208);
                        strncpy(destEntry, (char *)dirPath, 0x1FF);
                        destEntry[0x1FF] = 0;
                        songCount++;
                    } else {
                        ((long (*)(char *, ...))Abend_Log)(strings + 0x250);
                    }
                }
            } else {
                return OSReport(strings + 0x268);
            }
        } while ((result = vfFindNextFile(findData)) == 0);
    }
    return result;
}
#pragma pop
/* Rebuild the list of playable songs: empty the song table's count and, while an
 * SD card is in, scan the directory the game was pointed at (no recursion).  If
 * that holds no .mp3 at all, search the default music folder 8 levels deep. */
/* Rebuilds the playable-song table: clears its count, then scans the SD card's music directory (and the default folder if empty) for .mp3 files. */ void rebuildSongList(void) {
    #define songCount         lbl_8056007C /* songs in the table lbl_80508818 */
    #define sdCardPresent     gSdCardPresent /* set by the SD mount/attach callbacks */
    #define musicDirPath      lbl_8055D274 /* directory to look in first */
    #define defaultMusicDir   lbl_8055D2A4 /* 0x20-byte path, searched recursively */
    #define ScanSongDirectory scanSongDirectory

    songCount = 0;
    if ((unsigned char)sdCardPresent != 0) {
        ScanSongDirectory(musicDirPath, 0);
        if (songCount == 0) ScanSongDirectory(&defaultMusicDir, 8);
    }

    #undef songCount
    #undef sdCardPresent
    #undef musicDirPath
    #undef defaultMusicDir
    #undef ScanSongDirectory
}

#pragma push
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma cplusplus on
extern "C" long *fn_802EA834(long arg0, long *arg1) {
    extern char lbl_8055D294;
    extern char lbl_8055D2A4;
    extern void boundedSprintf(char *, long, const char *, ...);
    extern void OSSleepTicks(unsigned long long);
    extern char *strncpy(char *, const char *, unsigned long);
    class Obj {
    public:
        virtual void d0();
        virtual void d1();
        virtual long callback();
    };
    char buffer[0x410];
    char *messageBase;
    long *result;
    long selector = arg0;
    long index;
    char *base;
    char *copy;

    result = 0;
    messageBase = (char *)&lbl_8034E260;
    if (selector <= -2) {
        index = -2 - selector;
        if ((index >= 0) && (index < 3)) {
            if (sMp3MemStreams[index * 2] != 0) {
                result = openMp3StreamMemory(sMp3MemStreams[index * 2],
                                             sMp3MemStreams[index * 2 + 1]);
            }
        }
        if (result != 0) {
            strncpy(sMp3TrackTitle, &lbl_8055D2A4, 0x1F);
            sMp3TrackTitle[0x1F] = 0;
        }
    } else {
        SongEntry *entry = &((SongEntry *)sMp3SongTable)[arg0];
        base = entry->dirPath.bytes;
        copy = entry->fileName.bytes;
        boundedSprintf(buffer, 0x40A, &lbl_8055D294, base, copy);
        ((long (*)(char *, ...))Abend_Log)(messageBase + 0x280, buffer);
        result = openMp3StreamFile((long)buffer);
        ((long (*)(char *, ...))Abend_Log)(messageBase + 0x290, buffer, result);
        if (result != 0) {
            ((long (*)(char *, ...))Abend_Log)(messageBase + 0x2A0, buffer, ((Obj *)result)->callback());
            strncpy(sMp3TrackTitle, copy, 0x1F);
            sMp3TrackTitle[0x1F] = 0;
        } else {
            ((long (*)(char *, ...))Abend_Log)(messageBase + 0x2BC, buffer);
        }
    }
    if (result != 0) {
        *arg1 = ((Obj *)result)->callback();
    } else {
        ((long (*)(char *, ...))Abend_Log)(messageBase + 0x2D8, selector);
        if ((unsigned char)gMp3ThreadRunning != 0) {
            ((void (*)(int, int))OSSleepTicks)(0,
                (((*(volatile unsigned int *)0x800000F8) >> 2) / 1000) * 1000);
        }
    }
    return result;
}
#pragma cplusplus reset
#pragma dont_inline reset
#pragma scheduling on
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Stream-buffer compaction: once the write cursor (pcmWritePos) reaches the
 * high-water mark (pcmBufferSize), slide the unconsumed tail -- from the mark to
 * the end of the buffer -- down to the front of pcmSampleBuffer and rewind the
 * cursor by that mark.  The volatile read forces a fresh cursor load for the
 * byte count. */
void compactPcmWriteBuffer(void) {
    if (pcmWritePos >= pcmBufferSize) {
        int tailBytes = *(volatile int *)&pcmWritePos - pcmBufferSize;
        memcpy((void *)pcmSampleBuffer, (void *)(pcmSampleBuffer + pcmBufferSize), (unsigned int)tailBytes);
        pcmWritePos -= pcmBufferSize;
    }
}
#pragma scheduling on
#pragma pop
/* MP3 stream info block: info[1] = sample rate (Hz), info[2] = channel count,
   info[4] = frame size. When isRetry is set the rate must be one of the standard
   CD rates (11025/22050/44100); otherwise any rate in 8000..60000 is accepted.
   Also requires 1 or 2 channels and a frame size of 1..0x1200. Returns non-zero
   when the stream looks decodable. */
int validateMp3StreamInfo(int *info, int isRetry) {
    if (isRetry != 0) {
        switch (info[1]) {
        case 11025: case 22050: case 44100: break;
        default: return 0;
        }
    }
    return ((info[2] == 1 || info[2] == 2) && (info[1] >= 8000 && info[1] <= 60000)) && (info[4] != 0 && (unsigned int)info[4] <= 0x1200);
}

#pragma push
#pragma dont_inline on
void mp3WorkerThread(void) {
    struct NodeVT { void *a, *b, *c; long (*seek)(void *, long); long (*size)(void *); long (*read)(void *, char *, long); };
    struct NodeObj { struct NodeVT *vt; };
    extern int OSReport(const char *, ...);
    extern void OSSleepTicks(unsigned long long);
    extern void OSLockMutex(void *);
    extern void OSUnlockMutex(void *);
    extern void rebuildSongList(void);
    extern int KERNEL_GetTimeMs(void);
    extern void deleteObjectIfPresent(void *);
    extern void *mp3ErrorName(long);
    extern void compactPcmWriteBuffer(void);
    extern int validateMp3StreamInfo(int *, int);
    extern void resetArenaCursor(long);
    extern long Abend_Log(char *, long);
    extern long *fn_802EA834(long, long *);
    extern long initAudioStream(void *, long, long, long);
    extern void getCardAudioInfo(long, void *);
    extern long fn_800BDF4C(long, long, void *, long, long, long *, long);
    extern int strncmp(const char *, const char *, unsigned long);
    extern char *strncpy(char *, const char *, unsigned long);
    extern void *memset(void *, int, int);
    extern char lbl_80507640[];
    extern char lbl_805587E0[];
    extern char gSongTableMutex;
    extern char lbl_8055D2A8[], lbl_8055D2AC[], lbl_8055D2B0[], lbl_8055D2B4[], lbl_8055D2B8[], lbl_8055D2BC[], lbl_8055D2C4[], lbl_8055D2CC[];
    extern int gCardSampleRate, gAppliedSampleRate, gMusicSampleRate, lbl_8055D268, pcmChannelCount;
    extern int gSongTableChangeCount, lbl_80560098, mp3DecodeBuffer, mp3ChunkBuffer, mp3ChunkSize, pcmReadPos, lbl_805600BC, pcmUnderrunCount, lbl_805600CC;
    extern char lbl_805600C9;
    long zero = 0;
    char *base;
    char *msgBuf, *cmdBuf;
    unsigned int *tb;
    void *curNode;
    long consumed, retries, off, sp8;
    int info[5];
    unsigned char flag;
    base = (char *)&lbl_8034E260;
    OSReport(base + 0x2f4);
    msgBuf = lbl_80507640;
    cmdBuf = lbl_805587E0;
    tb = (unsigned int *)0x80000000;
    curNode = 0;
    consumed = 0;
    off = 0;
    retries = 0;
    sp8 = 0;
    flag = 0;
    for (;;) {
        long taken, r15, r21, r22, r24, r25, r26, r27, r28;
        if (flag) {
            ((void (*)(int, int))OSSleepTicks)(0, (*tb >> 2) / 1000 + (((*tb >> 2) / 250) & 0x0FFFFFFC));
            flag = 0;
        } else {
            ((void (*)(int, int))OSSleepTicks)(0, (*tb >> 2) / 1000 * 50);
        }
        OSLockMutex(&gSongTableMutex);
        if (gSdInsertCount != *(int *)((char *)&gSdInsertCount + 4)) {
            *(int *)((char *)&gSdInsertCount + 4) = gSdInsertCount;
            taken = 1;
        } else taken = 0;
        if (taken != 0) {
            if (lbl_80560098 != 0) { resetArenaCursor(lbl_80560098); lbl_80560098 = zero; }
            if (curNode != 0) { deleteObjectIfPresent(curNode); curNode = 0; }
            rebuildSongList();
            gSongTableChangeCount++;
            lbl_805600C9 = zero;
        }
        if (curNode == 0 && *(int *)&gPendingTrackMusicSong != -1 && *(int *)&gPendingTrackMusicSong < lbl_8056007C) {
            void *node;
            consumed = 0;
            node = fn_802EA834(0, &consumed);
            curNode = node;
            retries = 0;
            if (node != 0) {
                struct NodeObj *n = (struct NodeObj *)node;
                long sz = n->vt->size(n);
                if (n->vt->seek(n, sz - 0x80) != 0) {
                    if (n->vt->read(n, cmdBuf, 0x80) != 0) {
                        if (strncmp(cmdBuf, lbl_8055D2A8, 3) == 0) {
                            strncpy(msgBuf, cmdBuf + 3, 0x1e);
                            msgBuf[0x1e] = zero;
                            strncpy(msgBuf + 0x20, cmdBuf + 0x21, 0x1e);
                            msgBuf[0x3e] = zero;
                            strncpy(msgBuf + 0x40, cmdBuf + 0x3f, 0x1e);
                            msgBuf[0x5e] = zero;
                        }
                    }
                }
            }
            gPendingTrackMusicSong = (void *)-1;
        }
        if ((unsigned char)lbl_805600C8 != 0) {
            if ((unsigned char)lbl_805600C9 == 0) {
                lbl_805600CC = KERNEL_GetTimeMs();
                lbl_805600C9 = 1;
            }
            if (curNode != 0) off = consumed;
            ((long (*)(char *, ...))Abend_Log)(base + 0x310);
            if (curNode == 0) {
                lbl_805600C8 = zero;
                ((long (*)(char *, ...))Abend_Log)(base + 0x330);
            }
        }
        if (curNode != 0) {
            unsigned char *buf = (unsigned char *)mp3ChunkBuffer;
            long chunk = consumed - off;
            if (chunk < 0x780) ((long (*)(char *, ...))Abend_Log)(base + 0x360);
            r28 = mp3ChunkSize;
            if (r28 > chunk) { } else r28 = chunk;
            r27 = 1;
            if (off >= consumed) {
                r27 = 1;
                ((long (*)(char *, ...))Abend_Log)(base + 0x384);
            } else {
                struct NodeObj *n = (struct NodeObj *)curNode;
                if (n->vt->seek(curNode, off) != 0) {
                    if (n->vt->read(curNode, (char *)buf, r28) != 0) {
                        r27 = 0;
                        r21 = 0;
                        r15 = 0;
                        if (lbl_80560098 == 0 && strncmp((char *)buf, lbl_8055D2AC, 3) == 0) {
                            unsigned short field;
                            r26 = (buf[8] << 7) + (buf[7] << 14) + buf[9] + (buf[6] << 21) + 0xa;
                            field = (buf[4] & ~0xFF00) | ((buf[3] << 8) & 0xFF00);
                            if (r26 < r28) {
                                r25 = 0xa;
                                if (field >= 0x200 && field <= 0x2ff) {
                                    for (;;) {
                                        unsigned char *fr;
                                        long len;
                                        if (r25 + 6 >= r28) break;
                                        if (buf[r25] == 0) break;
                                        fr = buf + r25;
                                        len = fr[5] + (fr[4] << 7) + (fr[3] << 14) + 6;
                                        if ((signed char)buf[r25] == 0x54) {
                                            char *v = (char *)fr + 7;
                                            if (strncmp((char *)fr, lbl_8055D2B0, 3) == 0) {
                                                strncpy(msgBuf, v, 0x1f); msgBuf[0x1f] = zero;
                                            } else if (strncmp((char *)fr, lbl_8055D2B4, 3) == 0) {
                                                strncpy(msgBuf + 0x20, v, 0x1f); msgBuf[0x3f] = zero;
                                            } else if (strncmp((char *)fr, lbl_8055D2B8, 3) == 0) {
                                                strncpy(msgBuf + 0x40, v, 0x1f); msgBuf[0x5f] = zero;
                                            }
                                        }
                                        r25 += len;
                                        if (len == 0) break;
                                    }
                                } else if (field >= 0x300 && field <= 0x3ff) {
                                    for (;;) {
                                        unsigned char *fr;
                                        long len, szf, max;
                                        if (r25 + 0xa >= r28) break;
                                        if (buf[r25] == 0) break;
                                        fr = buf + r25;
                                        szf = (fr[6] << 7) + (fr[5] << 14) + fr[7] + (fr[4] << 21);
                                        len = szf + 0xa;
                                        if ((signed char)fr[0] == 0x54 && szf - 1 > 0) {
                                            char *v = (char *)fr + 0xb;
                                            max = szf - 1;
                                            if (max >= 0x20) max = 0x1f;
                                            if (strncmp((char *)fr, lbl_8055D2BC, 4) == 0) {
                                                strncpy(msgBuf, v, max); msgBuf[max] = zero;
                                            }
                                            if (strncmp((char *)fr, lbl_8055D2C4, 4) == 0) {
                                                strncpy(msgBuf + 0x20, v, max); msgBuf[0x20 + max] = zero;
                                            }
                                            if (strncmp((char *)fr, lbl_8055D2CC, 4) == 0) {
                                                strncpy(msgBuf + 0x40, v, max); msgBuf[0x40 + max] = zero;
                                            }
                                        }
                                        r25 += len;
                                        if (len == 0) break;
                                    }
                                } else {
                                    ((long (*)(char *, ...))Abend_Log)(base + 0x398, (unsigned short)field);
                                }
                                r21 = r26;
                            } else {
                                ((long (*)(char *, ...))Abend_Log)(base + 0x3b4, (unsigned short)r26, r28);
                            }
                            off += r26;
                            r15 = 1;
                        }
                        if (r15 == 0) {
                            long found = 0, i = 0;
                            unsigned char *p = buf;
                            for (;;) {
                                long bound = r28 > 0x400 ? 0x400 : r28;
                                if (i >= bound) break;
                                if (p[0] == 0xff && (p[1] & 0xe0) == 0xe0) {
                                    if (i != 0) ((long (*)(char *, ...))Abend_Log)(base + 0x3e0, (unsigned short)i);
                                    r21 = i;
                                    off += i;
                                    found = 1;
                                    break;
                                }
                                i++;
                                p++;
                            }
                            if (found == 0) ((long (*)(char *, ...))Abend_Log)(base + 0x408);
                        }
                        if (lbl_80560098 == 0) {
                            if (r15 == 0) {
                                lbl_80560098 = initAudioStream(buf + r21, r28 - r21, mp3DecodeBuffer, 0xED80);
                                if (lbl_80560098 == 0) {
                                    ((long (*)(char *, ...))Abend_Log)(base + 0x420);
                                    r27 = 1;
                                }
                            }
                            if (lbl_80560098 != 0) {
                                memset(info, 0, 0x14);
                                getCardAudioInfo(lbl_80560098, info);
                                ((long (*)(char *, ...))Abend_Log)(base + 0x438, info[0]);
                                ((long (*)(char *, ...))Abend_Log)(base + 0x450, info[1]);
                                ((long (*)(char *, ...))Abend_Log)(base + 0x460, info[2]);
                                ((long (*)(char *, ...))Abend_Log)(base + 0x474, info[3]);
                                ((long (*)(char *, ...))Abend_Log)(base + 0x484, info[4]);
                                ((long (*)(char *, ...))Abend_Log)(base + 0x494, 4);
                                if (validateMp3StreamInfo(info, retries > 0) == 0) {
                                    resetArenaCursor(lbl_80560098);
                                    retries++;
                                    lbl_80560098 = zero;
                                    if (retries > 0x10) {
                                        ((long (*)(char *, ...))Abend_Log)(base + 0x4a8);
                                        r27 = 1;
                                        ((void (*)(int, int))OSSleepTicks)(0, (*tb >> 2) / 1000 * 100);
                                    } else {
                                        ((long (*)(char *, ...))Abend_Log)(base + 0x4d0, retries);
                                        off += 0x780;
                                        ((void (*)(int, int))OSSleepTicks)(0, (*tb >> 2) / 1000 * 30);
                                    }
                                }
                            }
                        }
                        if (lbl_80560098 != 0) {
                            gCardSampleRate = info[1];
                            lbl_8055D268 = info[2];
                            if (gCardSampleRate != gAppliedSampleRate || lbl_8055D268 != pcmChannelCount || (unsigned char)lbl_805600C9 != 0) {
                                ((long (*)(char *, ...))Abend_Log)(base + 0x504);
                                while (*(int *)((char *)&pcmUnderrunCount + 4) < 4 && (unsigned char)gSoundStartPending == 0 && (unsigned char)gSoundEnabled != 0) {
                                    ((void (*)(int, int))OSSleepTicks)(0, (*tb >> 2) / 1000 + (((*tb >> 2) / 250) & 0x0FFFFFFC));
                                }
                                pcmChannelCount = lbl_8055D268;
                                gMusicSampleRate = gCardSampleRate;
                                ((long (*)(char *, ...))Abend_Log)(base + 0x528);
                                while (gAppliedSampleRate != gMusicSampleRate && (unsigned char)gSoundStartPending == 0 && (unsigned char)gSoundEnabled != 0) {
                                    ((void (*)(int, int))OSSleepTicks)(0, (*tb >> 2) / 1000 + (((*tb >> 2) / 250) & 0x0FFFFFFC));
                                }
                                ((long (*)(char *, ...))Abend_Log)(base + 0x54c);
                                ((void (*)(int, int))OSSleepTicks)(0, (*tb >> 2) / 1000 * 50);
                                lbl_805600C9 = zero;
                            }
                            sp8 = 0;
                            r22 = pcmReadPos;
                            while (r21 + 1 <= r28) {
                                long avail, sync2, j;
                                if (pcmWritePos < r22) avail = r22 - pcmWritePos;
                                else avail = pcmBufferSize - (pcmWritePos - r22);
                                if (avail >= info[4] * 2) {
                                    sync2 = -1;
                                    j = 0;
                                    for (;;) {
                                        unsigned char *pp;
                                        long bound = r28 > 0x400 ? 0x400 : r28;
                                        if (j >= bound) break;
                                        pp = buf + r21 + j;
                                        if (pp[0] == 0xff && (pp[1] & 0xe0) == 0xe0) {
                                            if (j != 0) ((long (*)(char *, ...))Abend_Log)(base + 0x570, j, buf[r21], buf[r21 + 1], buf[r21 + 2], buf[r21 + 3]);
                                            sync2 = j;
                                            r21 += j;
                                            off += j;
                                            break;
                                        }
                                        j++;
                                    }
                                    if (sync2 < 0) ((long (*)(char *, ...))Abend_Log)(base + 0x408);
                                    if (sync2 <= 0) {
                                        long res = fn_800BDF4C(lbl_80560098, pcmSampleBuffer + pcmWritePos, buf + r21, 0x780, info[4], &sp8, 0);
                                        if (res == 0) {
                                            pcmWritePos += info[4];
                                            off += sp8;
                                            r21 += sp8;
                                            flag = 1;
                                            compactPcmWriteBuffer();
                                            continue;
                                        }
                                        retries++;
                                        ((long (*)(char *, ...))Abend_Log)(base + 0x5a0, res, mp3ErrorName(res), sp8);
                                        if (sp8 == 0 || retries > 0x1e) {
                                            r27 = 1;
                                        } else {
                                            off += sp8;
                                            r21 += sp8;
                                            pcmWritePos += info[4];
                                            flag = 1;
                                            compactPcmWriteBuffer();
                                            continue;
                                        }
                                    } else {
                                        continue;
                                    }
                                }
                                break;
                            }
                            if (pcmWritePos <= r22) lbl_805600BC = pcmBufferSize - (r22 - pcmWritePos);
                            else lbl_805600BC = pcmWritePos - r22;
                        } else {
                            lbl_805600BC = zero;
                        }
                    }
                }
            }
            if (off >= consumed) {
                ((long (*)(char *, ...))Abend_Log)(base + 0x5f0);
                r27 = 1;
            }
            if (r27 != 0) {
                ((long (*)(char *, ...))Abend_Log)(base + 0x610);
                if (lbl_80560098 != 0) { resetArenaCursor(lbl_80560098); lbl_80560098 = zero; }
                if (curNode != 0) {
                    deleteObjectIfPresent(curNode);
                    ((long (*)(char *, ...))Abend_Log)(base + 0x624);
                    curNode = 0;
                }
                memset(msgBuf, 0, 0x60);
            }
            if ((unsigned char)lbl_805600C8 != 0 && curNode == 0 && lbl_80560098 == 0) {
                ((long (*)(char *, ...))Abend_Log)(base + 0x634);
                lbl_805600C8 = zero;
            }
        }
        OSUnlockMutex(&gSongTableMutex);
        if ((unsigned char)gMp3ThreadRunning == 0) break;
    }
    if (curNode != 0) deleteObjectIfPresent(curNode);
    gMp3ThreadExited = 1;
}
#pragma pop
extern int pcmReadPos;
extern int pcmUnderrunCount;
extern int pcmChannelCount;
extern void *memset(void *, int, int);
#pragma use_lmw_stmw off
/* SPU sample-stream read callback: copies 16-bit PCM for `stream` out of the
 * decoder's ring buffer (pcmSampleBuffer) into dstBuf.  When the stream is
 * stereo (channels == 2) it deinterleaves channel `stream`; when the decoder
 * has not caught up it zero-fills dstBuf and bumps the per-stream underrun
 * counter.  On a full wrap-around it recurses for the leftover bytes. */
int readPcmStreamSamples(void *dstBuf, int reqBytes, int stream) {
    int channels = *(volatile int *)&pcmChannelCount;
    int writePos = *(volatile int *)&pcmWritePos;
    int wantBytes;
    int roomBytes;
    int avail;
    if (((volatile int *)&pcmReadPos)[stream] == writePos) {
        memset(dstBuf, 0, reqBytes);
        ((volatile int *)&pcmUnderrunCount)[stream] = ((volatile int *)&pcmUnderrunCount)[stream] + 1;
        goto done;
    }
    if (((volatile int *)&pcmReadPos)[stream] < writePos) {
        wantBytes = reqBytes * channels;
        roomBytes = writePos - ((volatile int *)&pcmReadPos)[stream];
        avail = wantBytes < roomBytes ? wantBytes : roomBytes;
        if (avail < wantBytes && ((volatile int *)&pcmUnderrunCount)[stream] != 0) {
            memset(dstBuf, 0, reqBytes);
            ((volatile int *)&pcmUnderrunCount)[stream] = ((volatile int *)&pcmUnderrunCount)[stream] + 1;
            return reqBytes;
        }
        {
            unsigned short *dst = (unsigned short *)dstBuf;
            unsigned short *src;
            int count = avail / (channels * 2);
            ((volatile int *)&pcmUnderrunCount)[stream] = 0;
            src = (unsigned short *)(pcmSampleBuffer + ((volatile int *)&pcmReadPos)[stream]);
            if (channels == 2) {
                int i;
                for (i = 0; i < count; i++) {
                    dst[i] = src[i * 2 + stream];
                }
            } else {
                int i;
                for (i = 0; i < count; i++) {
                    dst[i] = src[i];
                }
            }
            ((volatile int *)&pcmReadPos)[stream] += avail;
            if (((volatile int *)&pcmReadPos)[stream] >= pcmBufferSize) {
                ((volatile int *)&pcmReadPos)[stream] = 0;
            }
            goto done;
        }
    } else {
        int remTotal;
        remTotal = pcmBufferSize - (((volatile int *)&pcmReadPos)[stream] - writePos);
        roomBytes = pcmBufferSize - ((volatile int *)&pcmReadPos)[stream];
        avail = (reqBytes * channels) < roomBytes ? (reqBytes * channels) : roomBytes;
        if (remTotal < (reqBytes * channels) && ((volatile int *)&pcmUnderrunCount)[stream] != 0) {
            memset(dstBuf, 0, reqBytes);
            ((volatile int *)&pcmUnderrunCount)[stream] = ((volatile int *)&pcmUnderrunCount)[stream] + 1;
            return reqBytes;
        }
        {
            unsigned short *dst = (unsigned short *)dstBuf;
            int countBytes;
            unsigned short *src;
            int count;
            countBytes = avail / channels;
            count = avail / (channels * 2);
            ((volatile int *)&pcmUnderrunCount)[stream] = 0;
            src = (unsigned short *)(pcmSampleBuffer + ((volatile int *)&pcmReadPos)[stream]);
            if (channels == 2) {
                int i;
                for (i = 0; i < count; i++) {
                    dst[i] = src[i * 2 + stream];
                }
            } else {
                int i;
                for (i = 0; i < count; i++) {
                    dst[i] = src[i];
                }
            }
            ((volatile int *)&pcmReadPos)[stream] += avail;
            if (((volatile int *)&pcmReadPos)[stream] >= pcmBufferSize) {
                ((volatile int *)&pcmReadPos)[stream] = 0;
                if (reqBytes > countBytes) {
                    readPcmStreamSamples((char *)dstBuf + countBytes, reqBytes - countBytes, stream);
                }
            }
            goto done;
        }
    }
done:
    return reqBytes;
}
/* Ask the MP3 worker thread to stop (gMp3ThreadRunning = 0) and wait up to a second for it to report that it exited (gMp3ThreadExited), logging each step. */ int waitForMp3ThreadExit(void) {
    extern void OSSleepTicks(unsigned long long);
    char *msgBase = (char *)&lbl_8034E260;
    register unsigned int *regBase;
    register unsigned int divMagic;
    register int waitedMs;
    gMp3ThreadRunning = 0;
    ((void (*)(char *, ...))Abend_Log)(msgBase + 0x65C);
    waitedMs = 0;
    divMagic = 0x10624DD3;
    regBase = (unsigned int *)0x80000000;
    while ((unsigned char)gMp3ThreadExited == 0) {
        OSSleepTicks((unsigned int)(5 * ((*(unsigned int *)0x800000F8 >> 2) / 1000)));
        waitedMs += 5;
        if (waitedMs > 0x3E8) {
            ((void (*)(char *, ...))Abend_Log)(msgBase + 0x67C);
            break;
        }
    }
    ((void (*)(char *, ...))Abend_Log)(msgBase + 0x6A8);
}
#pragma dont_inline reset
#pragma scheduling on

#pragma push
#pragma dont_inline on
/* Reset callback (registered by initMp3Music through KERNEL_AddResetCallback):
 * when the reset of type 1 (the "notify" step) is under way, have the MP3 worker
 * thread stop and wait for its acknowledgement before the machine goes down. */
int notifyMp3KernelReset(int resetType) {
    if (resetType == 1) {
        waitForMp3ThreadExit();
    }
    return 0;
}

#pragma push
#pragma opt_strength_reduction off
/* Initialize the MP3 music subsystem: allocate the decode/PCM/chunk buffers, create two silent SPU stream channels panned hard left/right, and start the MP3 worker thread with its reset and bg callbacks. */
void initMp3Music(void)
{
  extern int gCardSampleRate;
  extern int gAppliedSampleRate;
  extern int gMusicSampleRate;
  extern int spuStreamSlots;
  extern int mp3DecodeBuffer;
  extern int mp3ChunkBuffer;
  extern int mp3ChunkSize;
  extern int pcmReadPos;
  extern char gPcmBufName;
  extern char gMp3BufName;
  extern char gMp3SlotName;
  extern char gSongTableMutex;
  extern char gMp3Thread[0x400];
  extern char gMp3ThreadStack[0x4000];
  extern float lbl_805651C0; /* 1.0f: right pan (and the fade ceiling elsewhere) */
  extern float lbl_805651CC; /* -1.0f: left pan */
  extern void *operatorNewArray(int, void *);
  extern int Spu_createStreamSample();
  extern int spuChannelAllocate();
  extern void spuSetVoicePan(int, float);
  extern void spuChannelStartLoop(int);
  extern void OSInitMutex(void *);
  extern void InitSDFileSystemHandle();
  extern int OSCreateThread();
  extern void KERNEL_AddResetCallback();
  extern void OSResumeThread(void *);
  extern void addBgCallback();
  extern int readPcmStreamSamples();
  extern void mp3WorkerThread(void);
  extern void mp3BgCallback(void);
  int slot;
  float pan;
  char *strings = (char *)&lbl_8034E260;

  *(volatile int *)&gAppliedSampleRate = -1;
  *(volatile int *)&gMusicSampleRate = 44100;
  gCardSampleRate = *(volatile int *)&gMusicSampleRate;
  gPendingTrackMusicSong = (void *) (-1);
  mp3DecodeBuffer = (int) operatorNewArray(0xED80, strings + 0x6BC);
  pcmBufferSize = 0x47FC0;
  ((long (*)(char *, ...)) Abend_Log)(strings + 0x6C8, (*(volatile int *)&pcmBufferSize) / 1024);
  pcmSampleBuffer = (int) operatorNewArray(((pcmBufferSize + 0x1200) * 2) - (pcmBufferSize + 0x1200), &gPcmBufName);
  mp3ChunkSize = 0x1E000;
  mp3ChunkBuffer = (int) operatorNewArray(((*(volatile int *)&mp3ChunkSize) * 2) - (*(volatile int *)&mp3ChunkSize), &gMp3BufName);
  pcmWritePos = 0x2400;
  for (slot = 0; slot < 2; slot++)
  {
    (&pcmReadPos)[slot] = 0;
    (&spuStreamSlots)[slot] = Spu_createStreamSample(&gMp3SlotName, 0x7FF8, 0, readPcmStreamSamples, slot);
    ((volatile int *)&spuChannelSlots)[slot] = spuChannelAllocate();
    if (slot == 0)
    {
      pan = lbl_805651CC;
    }
    else
    {
      pan = lbl_805651C0;
    }
    spuSetVoicePan(((volatile int *)&spuChannelSlots)[slot], pan);
  }
  {
    int j;
    for (j = 0; j < 2; j++)
    {
      spuSetVoiceVolume((&spuChannelSlots)[j], lbl_805651C4);
      spuSetVoiceRate((&spuChannelSlots)[j], lbl_805651C4);
      spuChannelStartLoop((&spuChannelSlots)[j]);
    }
  }
  gSoundEnabled = 0;
  OSInitMutex(&gSongTableMutex);
  fn_802E9CF0();
  InitSDFileSystemHandle();
  *(volatile char *)&gMp3ThreadRunning = 1;
  *(volatile char *)&gMp3ThreadExited = 0;
  if (OSCreateThread(gMp3Thread, mp3WorkerThread, 0, gMp3ThreadStack + 0x3FE0, 0x3FE0, 14, 1) == 0)
  {
    Abend_Panic(strings + 0x6E0);
  }
  KERNEL_AddResetCallback(notifyMp3KernelReset, &gMp3SlotName);
  OSResumeThread(gMp3Thread);
  addBgCallback(mp3BgCallback, &gMp3SlotName);
}
#pragma pop
extern int spuStreamSlots, mp3DecodeBuffer, mp3ChunkBuffer;
extern void spuChannelStop(int);
extern void spuChannelRelease(int);
extern void Spu_freeStreamBuffer(int);
extern void mp3BgCallback(void);
extern void removeBgCallback(void (*)(void));
extern void reportCardCheckFailures(void);
extern void freeNewArrayBlock(int);
/* Shut down the MP3 music subsystem (counterpart of initMp3Music): stop and
 * release the two SPU stream channels, free their stream buffers, drop the bg
 * callback, check SD-card state, and free the three global MP3 buffers. */
void shutdownMp3Music(void) {
    int *slotHandle;
    int *slotState;
    int i;

    slotHandle = &spuChannelSlots;
    slotState = &spuStreamSlots;
    i = 0;
    do {
        if (*slotHandle != 0) {
            spuChannelStop(*slotHandle);
            spuChannelRelease(*slotHandle);
        }
        *slotHandle = 0;
        Spu_freeStreamBuffer(*slotState);
        i++;
        *slotState = 0;
        slotHandle++;
        slotState++;
    } while (i < 2);
    removeBgCallback(mp3BgCallback);
    waitForMp3ThreadExit();
    reportCardCheckFailures();
    freeNewArrayBlock(mp3DecodeBuffer);
    mp3DecodeBuffer = 0;
    freeNewArrayBlock(pcmSampleBuffer);
    pcmSampleBuffer = 0;
    freeNewArrayBlock(mp3ChunkBuffer);
    mp3ChunkBuffer = 0;
}
#pragma pop

/* Get the number of music tracks found by the last music dash (gMusicDashSongCount). */
void* getTrackMusicSongCount(void) {
    return (void *)gMusicDashSongCount;
}

/* Returns the music-file path stored at +0x408 of scanned music entry
 * `index` (each entry of gScannedSongTable is 0x610 bytes). */
char *getScannedSongPath(int songIndex) {
    return gScannedSongTable + songIndex * 0x610 + 0x408;
}

/* Request a track-music song: publish its index to the global the audio thread
 * picks up (gPendingTrackMusicSong, -1 = no pending request). */
/* Publish a track-music song index to gPendingTrackMusicSong for the audio thread (-1 = no pending request). */ void requestTrackMusicSong(void *songIndex) {
    #define gPendingSong gPendingTrackMusicSong
    gPendingSong = songIndex;
    #undef gPendingSong
}

extern void *gPendingTrackMusicSong;
/* Get the pending track-music song index (gPendingTrackMusicSong) the audio
 * thread picks up (-1 = no pending song). */
void* getPendingTrackMusicSong(void) {
    return gPendingTrackMusicSong;
}

/* Clear the pending track-music song request: reset the song index the audio
 * thread picks up (gPendingTrackMusicSong, -1 = no request) back to -1. */
void clearTrackMusicRequest(void) {
#define gPendingSong gPendingTrackMusicSong
    gPendingSong = (void*)-1;
#undef gPendingSong
}

#pragma dont_inline enableSound
/* Mark the sound/music state as enabled (gSoundEnabled). On the first enable,
   while that flag was still clear, also set gSoundStartPending — the pending-start
   flag the mixer uses to hold the volume at its default until it is cleared. */
/* Enables sound output: sets gSoundEnabled and marks gSoundStartPending on first enable. */ void enableSound(void) {
    if ((unsigned char)gSoundEnabled == 0) {
        gSoundStartPending = 1;
    }
    gSoundEnabled = 1;
}

/* Clear the sound/music state flags and reset each of the two sound handles to
   the default volume. */
/* Mute the track music: clear the sound-enabled and start-pending flags, then silence both SPU voice channels (rate and volume 0). */ void muteTrackMusic(void) {
    int *voice;
    int i;

    gSoundEnabled = 0;
    gSoundStartPending = 0;
    voice = &spuChannelSlots;
    i = 0;
    do {
        spuSetVoiceRate(*voice, lbl_805651C4);
        spuSetVoiceVolume(*voice, lbl_805651C4);
        i++;
        voice++;
    } while (i < 2);
}

#pragma push
#pragma dont_inline on
void setMasterSoundVolume(float newVolume) {
    /* Store the master sound volume in masterSoundVolume. If sound/music is already
       enabled (gSoundEnabled), re-run the enable helper so the new volume takes effect. */
    masterSoundVolume = newVolume;
    if ((unsigned char)gSoundEnabled != 0) {
        enableSound();
    }
}
#pragma dont_inline reset
#pragma pop
/* Request an abort of the current MP3 track: set when the song changes, then polled
 * by waitForMp3Abort until the stream thread clears it. */
void requestMp3Abort(void) {
    gMp3AbortRequested = 1;
}

extern void OSSleepTicks(unsigned long long);
#pragma push
#pragma dont_inline on
/* Request an abort of the current MP3 track and block until the stream thread clears the flag, logging "timed out" if it takes more than 3 seconds. */ void waitForMp3Abort(void) {
    register unsigned int *osGlobals;
    register int startMs;
    register unsigned int divMagic;
    unsigned int busClock;
    int currentMs;
    requestMp3Abort();
    ((long (*)(char *, ...))Abend_Log)((char *)&mp3AbortBlockingMsg);
    startMs = KERNEL_GetTimeMs();
    divMagic = 0x10624DD3;
    osGlobals = (unsigned int *)0x80000000;
    while ((unsigned char)lbl_805600C8 != 0) {
        currentMs = KERNEL_GetTimeMs();
        if (currentMs - startMs > 0xBB8) {
            ((long (*)(char *, ...))Abend_Log)((char *)&mp3AbortTimedOutMsg);
            break;
        }
        OSSleepTicks((unsigned int)(5 * ((*(unsigned int *)0x800000F8 >> 2) / 1000)));
    }
}
#pragma pop
extern long vfSeekFileMasked(long, long);
extern long vfFreadThunk(long, long, long, long);
extern long gMp3StreamTable[];
extern char lbl_8034E990[];
extern long getResourceData(long, long, long *, long *, long, long);
extern long Abend_Log(char *, long);
#pragma push
#pragma scheduling invalid_target
/* Open MP3 resource by id and store handle in table slot. */
/* Open the MP3 resource `resourceId` and store its handle plus stream info in slot `index` of gMp3StreamTable; log the id when the open fails. */ void openMp3Resource(int index, int resourceId) {
    register long zero;
    register int slotOffset;
    long dataHandle;
    long streamInfo;
    long resource;
    long *tableBase = gMp3StreamTable;
    long *entry;

    zero = 0;
    slotOffset = index << 3;
    entry = (long *)((char *)tableBase + slotOffset);
    dataHandle = zero;
    streamInfo = zero;
    resource = getResourceData(resourceId, 0x4D4D5033, &dataHandle, &streamInfo, 0, 0);
    if (resource != 0) {
        entry[0] = resource;
        entry[1] = streamInfo;
    } else {
        ((long (*)(char *, ...))Abend_Log)(lbl_8034E990, resourceId);
    }
}
#pragma pop
/* Deleting-destructor tail of the memory-backed MP3 stream: clear the stream-open flag when the stream is present and deleting. */ void destroyMp3StreamMemory(long streamObj, long deleteFlag) {
    /* A stream's deleting-destructor tail: clear the "stream open" flag when a stream is present and the delete flag is set. */
    if (streamObj != 0 && deleteFlag > 0) {
        mp3StreamOpen = 0;
    }
}

/* Set the stream's current position (+8) to pos when it lies in [0, size) (size at +C);
 * return 1 on success, 0 when out of range. */
/* Set the MP3 stream's current position (+8) to pos when it lies in [0, size); return 1 on success, 0 when out of range. */ long seekMp3Stream(void *stream, long pos) {
    if (pos < 0)
        goto fail;
    if (pos >= *(long *)((char *)stream + 0xC))
        goto fail;
    *(long *)((char *)stream + 8) = pos;
    return 1;
fail:
    return 0;
}

/* Memory-backed MP3 stream "size" virtual (vtable slot 0x10 of mp3MemoryStreamVtable): return the buffer's total length. */
/* Memory-backed MP3 stream "size" virtual (vtable slot 0x10 of mp3MemoryStreamVtable): return the buffer's total length. */ long mp3MemoryStreamSize(Mp3Stream *stream) { return stream->length; }

/* Reads count bytes from the stream's buffer at its current position (+8) into
   dst and advances the position, if the read fits within the buffer limit (+C). */
/* Buffered MP3-stream read: copy count bytes from the stream's data buffer at its cursor (+8) into dst and advance the cursor, if the read fits within the buffer limit (+C). */ int readMp3StreamBuffer(void *stream, void *dst, int count) {
    int pos = *(int *)((char *)stream + 8);
    if (pos >= 0 && pos + count <= *(int *)((char *)stream + 0xC)) {
        memcpy(dst, (char *)*(char **)((char *)stream + 4) + pos, count);
        *(int *)((char *)stream + 8) = *(int *)((char *)stream + 8) + count;
        return 1;
    }
    return 0;
}

#pragma push
#pragma scheduling invalid_target
#define Mp3FileStream_Read mp3FileStreamRead /* file-backed MP3 stream vtable read(dst, size) */
/* File-backed MP3 stream's read(): read size bytes into dst from its VF file, returning 1 on success. */ long mp3FileStreamRead(void *stream, long dst, long size) {
    /* File-backed MP3 stream's read(): read `size` bytes into `dst` from its VF file. */
    long handle = ((Mp3Stream *)stream)->file;
    return vfFreadThunk(dst, size, 1, handle) == 1;
}
#pragma scheduling on
#pragma pop
/* File-backed MP3 stream vtable method (slot +0xC): passes the stream's VFFile
   handle (offset 4) to vfSeekFileMasked and returns whether it succeeded (result == 0). */
/* File-stream seek virtual (vtable +0xC): forward the stream's VF handle to the seek status helper (which runs vfSeekFile on it) and return nonzero when the seek succeeded. */ long mp3FileStreamSeek(void *stream) {
    long seekOffset;
    return ((long (*)(long, long, long))vfSeekFileMasked)(((long *)stream)[1], seekOffset, 0) == 0;
}

/* Virtual size() of the file-backed MP3 stream: return its file size (offset +8). */
/* File-backed MP3 stream's size(): return the VF file's size cached at offset +8. */ long mp3FileStreamSize(Mp3Stream *stream) { return stream->size; }

typedef signed long s32;
extern long vfSeekFileMasked(long, long);
extern long vfFreadThunk(long, long, long, long);
extern long gMp3StreamTable[];
extern long getResourceData(long, long, long *, long *, long, long);
extern long Abend_Log(char *, long);
extern char lbl_80560060;
