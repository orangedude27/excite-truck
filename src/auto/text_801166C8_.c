// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
typedef struct { f32 x, y; } V2_80121848;
extern void fn_8012440C(void *, void *);
extern void fftSplitSwapKernel(void *, void *);
extern f64 cos(f64);
extern f64 sin(f64);
extern f32 lbl_80561210;
extern f32 lbl_80561214;
extern f32 lbl_80561218;
extern f32 lbl_8056121C;
extern f32 lbl_80561220;
extern f32 lbl_80561224;
extern f64 lbl_80561228;
extern f32 lbl_80329BC8[];
extern s32 sStreamPcmAlloc;
extern s32 sStreamPlayerCount;
typedef struct { s32 first, second; } Pair8011A168;
extern void TRKGetFreeBuffer(void *);
extern void BinkMgr_RefillStreams(void*);
/* Pointer to the stream entry at byte offset `off` in the manager's entry table
 * (base+0x2F0, stride 0x17C). Each entry holds callbacks at +0/+4/+8, a circular
 * source buffer (+0x2C start, +0x30 end, +0x38 cursor), a byte counter (+0x40),
 * a 16->8-bit sample flag (+0x44) and thresholds (+0x48/+0x54/+0x58). */
#define STREAM_AT(m, off) ((u8 *)((off) + *(s32 *)((m) + 0x2F0)))
extern s32 lbl_8055DED4;
extern u32 binkTickTryLock(s32, void *);
extern void *memcpy(void *, const void *, u32);

extern void decodeRunLengthCoefficients(f32 *, s32, void *, f32 *, s32);
extern void fftReal(s32, s32, f32 *, s32, s32);
/* Ooura's real-sequence DCT; the linked symbol stays fftDct. */
#define oouraDct fftDct
extern void oouraDct(s32, s32, f32 *, s32, s32);
typedef struct {
    u32 value;
    u32 *next;
    u32 count;
    u32 *start;
} BitReader8011;

#include <revolution/ARC/arc.h>
#include <ctype.h>
#include <revolution/OS/OSAlarm.h>
#include <revolution/OS/OSContext.h>
#include <revolution/DVD/dvd.h>
#include "revolution/OS/OSCache.h"
void releaseTickObject();
extern s32 clearVoicePcmRange(void *, s32, s32);
void binkTickLock(s32, void *);
void binkTickUnlock(s32, void *);
void feedStreamVoices();
#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))

extern void* HomeMenu_drainHandover(void*);
extern void *axfxAllocBlock(s32);
extern f32 gPackedFloatScales[];
extern const f64 lbl_805611D8;
extern void dvdStreamCancel(void *);
void axfxSetMemoryHooks();
void axfxFreeBlock();
extern void *gAxfxAllocHook;
extern void *gAxfxFreeHook;
extern void dispatchBgTasksOnAlarm(void*);
extern void dispatchBgTasksIfDue(void*);
extern s32 dvdStreamPoll(DVDFileInfo *);
extern s32 OSDisableInterrupts(void);
void pumpSystemTasksImpl(void*);
extern void runExitCallbackGroup(s32);
extern void KERNEL_PlatExitProcess(s32);
extern void* exitCallbackGroups[];
extern u8 lbl_802F6A40[];
extern u8 binkLastError[];
extern u32 lbl_80559950;
extern void *gAxfxPendingSize;
extern u32 gAxfxBufferCount;
extern void **gAxfxBufferPtrs;
extern u32 *gAxfxBufferSizes;
extern u32 lbl_80329DA8[];
extern u8 lbl_802F6990[];

extern char lbl_80559930;
extern char lbl_80329B28[];
extern void OSPanic(const char *, s32, const char *, ...);
/* The archive image ARCInitHandle sets a handle on: a header that points at
 * the node table (the "FST") and at the file data behind it.  A node is a
 * file's offset and size, or a folder's parent and next sibling; the top byte
 * of its first word says which and the low 24 bits are the offset of its name
 * in the string table that follows the last node. */
#define ARC_FILE_MAGIC 0x55AA382D  /* every archive image starts with this */

typedef struct ARCNode {
    union {
        struct {
            u32 is_folder : 8;
            u32 name : 24;
        };
        u32 packed_type_name;
    }; // at 0x0

    union {
        struct {
            u32 offset;
            u32 size;
        } file;

        struct {
            u32 parent;
            u32 sibling_next;
        } folder;
    }; // at 0x4
} ARCNode;

typedef struct ARCHeader {
    u32 magic; // at 0x0

    struct {
        s32 offset; // at 0x4
        s32 size;   // at 0x8
    } nodes;

    struct {
        s32 offset; // at 0xC
    } files;

    char UNK_0x10[0x10];
} ARCHeader;

/* Sets handle up for the archive image at bin: checks its magic, then records
 * where the image, its node table, its file data and its string table are, and
 * starts it at the root directory.  Only a bad magic can make it fail. */
BOOL ARCInitHandle(void *bin, ARCHandle *handle) {
    ARCHeader *header = (ARCHeader *)bin;
    u8 *base = (u8 *)bin;
    u32 entries;
    ARCNode *nodes;

    if (header->magic != ARC_FILE_MAGIC) {
        /* OS_ASSERT in arc.c, line 0x47: "ARCInitHandle: bad archive format" */
        OSPanic((const char *)&lbl_80559930, 0x47, lbl_80329B28);
    }
    handle->archiveStartAddr = header;
    nodes = (ARCNode *)(base + header->nodes.offset);
    handle->FSTStart = nodes;
    handle->fileStart = base + header->files.offset;
    /* The right bound of the root node is the number of nodes */
    entries = nodes[0].folder.sibling_next;
    handle->entryNum = entries;
    /* Strings exist directly after the last node. */
    handle->FSTStringStart = (char *)(nodes + entries);
    handle->FSTLength = header->nodes.size;
    handle->currDir = 0;
    return TRUE;
}

BOOL ARCFastOpen(ARCHandle *handle, s32 entrynum, ARCFileInfo *info) {
    /* Open an ARC file by FST entry number and fill its file info. */
    u32 *fstNodes = (u32 *)handle->FSTStart;
    s32 nodeOffset;

    if (entrynum < 0 || (u32)entrynum >= handle->entryNum || (fstNodes[entrynum * 3] & 0xFF000000) != 0) {
        return FALSE;
    }

    info->handle = handle;
    nodeOffset = (entrynum * 0xC) + (s32)fstNodes;
    info->startOffset = *(u32 *)(nodeOffset + 4);
    info->length = *(u32 *)(nodeOffset + 8);
    return TRUE;
}

extern u8 __current_locale[];

/* ARC path comparison helper */
static inline BOOL isSame(const char *lhs, const char *rhs, u8 *locale) {
    while (rhs[0] != '\0') {
        int c = *rhs++;
        int lc = (c < 0 || c >= 256) ? c : (*(u8 **)(locale + 0x10))[c];
        int d = *lhs++;
        int rd = (d < 0 || d >= 256) ? d : (*(u8 **)(locale + 0x10))[d];
        if (rd != lc) return FALSE;
    }
    if (lhs[0] == '/' || lhs[0] == '\0') return TRUE;
    return FALSE;
}

/* Resolve an archive path to a file-system entry number: handle '/', '.' and '..' components relative to handle->currDir, then walk the FST sibling chain for each name using locale-aware comparison. Returns -1 if any component is not found. */ /* Resolve an archive path to a file-system entry number: handle '/', '.' and '..' components relative to handle->currDir, then walk the FST sibling chain for each name using locale-aware comparison. Returns -1 if any component is not found. */ s32 ARCConvertPathToEntrynum(ARCHandle *handle, const char *path) {
    u8 *locale = *(u8 **)(__current_locale + 0x38);
    const char *name_end;
    BOOL name_delimited_by_slash;
    s32 name_length;
    u32 dirEntry;
    u32 entrynum = handle->currDir;
    ARCNode *nodes = handle->FSTStart;

    while (TRUE) {
        if (path[0] == '\0') return entrynum;
        if (path[0] == '/') { entrynum = 0; ++path; continue; }
        if (path[0] == '.') {
            if (path[1] == '.') {
                if (path[2] == '/') {
                    entrynum = nodes[entrynum].folder.parent;
                    path += 3;
                    continue;
                }
                if (path[2] == '\0') return nodes[entrynum].folder.parent;
                goto compare;
            }
            if (path[1] == '/') { path += 2; continue; }
            if (path[1] == '\0') return entrynum;
        }
    compare:
        name_end = path;
        while (name_end[0] != '\0' && name_end[0] != '/') ++name_end;
        name_delimited_by_slash = (name_end[0] != '\0') ? 1 : 0;
        name_length = name_end - path;
        dirEntry = entrynum;
        ++entrynum;
        while (entrynum < nodes[dirEntry].folder.sibling_next) {
            while (TRUE) {
                if ((nodes[entrynum].packed_type_name & 0xFF000000) ||
                    name_delimited_by_slash != TRUE) {
                    char *name_of_it = ((char *)handle->FSTStringStart) +
                        (nodes[entrynum].packed_type_name & 0x00FFFFFF);
                    if (name_of_it[0] == '.' && name_of_it[1] == '\0') {
                        ++entrynum;
                        continue;
                    }
                    if (isSame(path, name_of_it, locale) == TRUE) goto descend;
                }
                if (nodes[entrynum].packed_type_name & 0xFF000000) {
                    entrynum = nodes[entrynum].folder.sibling_next;
                    break;
                }
                ++entrynum;
                break;
            }
        }
        return -1;
    descend:
        if (!name_delimited_by_slash) return entrynum;
        path += name_length + 1;
    }
}

/* Returns the in-memory address of a file's data: the archive's base address plus the file's start offset. */
void* ARCGetStartAddrInMem(ARCFileInfo* info) {
    return (void*)((s32)info->handle->archiveStartAddr + info->startOffset);
}

/* Return the byte length of a file in the archive (ARCFileInfo::length, +0x8). */
s32 ARCGetFileLength(ARCFileInfo* fileInfo) {
    return fileInfo->length;
}

/* ARC stub: always reports success (nonzero); callers ignore the return value. */
s32 ARCCloseFile(void) {
    return 1;
}

/* Changes the handle's current directory to the given path if it resolves to a directory entry. */
BOOL ARCChangeDir(ARCHandle *handle, const char *path) {
    s32 entryNum = ARCConvertPathToEntrynum(handle, path);
    u32 *fst = (u32 *)handle->FSTStart;
    if (entryNum < 0 || !(fst[entryNum * 3] & 0xFF000000)) {
        return FALSE;
    }
    handle->currDir = entryNum;
    return TRUE;
}

/* Opens the directory `path` inside the archive `handle` was initialised for:
 * resolves the path to a node of the FST, refuses it unless that node is a
 * folder, and records in `dir` the run of nodes ARCReadDir will walk. */
BOOL ARCOpenDir(ARCHandle *handle, const char *path, ARCDir *dir) {
    register s32 entrynum = ARCConvertPathToEntrynum(handle, path);
    ARCNode *fst = (ARCNode *)handle->FSTStart;

    if (entrynum < 0 ||
        !(((ARCNode *)((u8 *)fst + entrynum * 0xC))->packed_type_name & 0xFF000000)) {
        return FALSE;
    }

    dir->handle = handle;
    dir->location = entrynum + 1;
    dir->entryNum = entrynum;
    dir->next = ((ARCNode *)((u8 *)fst + entrynum * (unsigned)0xC))->folder.sibling_next;
    return TRUE;
}

BOOL ARCReadDir(ARCDir *dir, ARCDirEntry *entry) {
    u32 it;
    ARCNode *nodes;
    ARCHandle *handle = dir->handle;
    u32 next;

    nodes = (ARCNode *)handle->FSTStart;
    it = dir->location;
    while (1) {
        /* Iterate entries in this directory's range, filling entry and
           advancing location past it (or to a folder's sibling). Returns FALSE
           when no more entries remain; "." entries are skipped. */
        if (it <= dir->entryNum || dir->next <= it) {
            return FALSE;
        }
        entry->handle = handle;
        entry->entryNum = it;
        entry->isDir = (nodes[it].packed_type_name & 0xFF000000) ? TRUE : FALSE;
        entry->name = handle->FSTStringStart + (nodes[it].packed_type_name & 0x00FFFFFF);
        if (entry->name[0] == '.' && entry->name[1] == '\0') {
            ++it;
            continue;
        }
        if (nodes[it].packed_type_name & 0xFF000000) {
            next = nodes[it].folder.sibling_next;
        } else {
            next = it + 1;
        }
        dir->location = next;
        return TRUE;
    }
}

/* Game ARC library stub of SDK ARCCloseDir(ARCDir*): always reports success (TRUE); callers assert it after the ARCReadDir loop. */
u32 arcCloseDir(void) {
    return 1;
}

u32 multiplyDivide(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_r3;
    s32 temp_r4_2;
    u32 temp_r8;
    u32 temp_r10;
    u32 temp_r9_2;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r6;
    u32 temp_r8_2;
    u32 temp_r8_3;
    u32 temp_r9;
    u32 var_r3;
    u32 var_r4;
    u32 var_r7;
    u32 sep_var_r7;

    u64 prod = (u64)(u32)arg0 * (u32)arg1;
    temp_r8 = (u32)(prod >> 32);
    temp_r9 = (u32)prod;
    if ((((u32)arg2 & ((u32)arg2 - 1)) == 0)) {
        temp_r3 = __cntlzw((u32)arg2);
        return ((u32)temp_r8 << (temp_r3 + 1)) | (temp_r9 >> (0x1F - temp_r3));
    }
    if (temp_r8 == 0) {
        return temp_r9 / (u32)arg2;
    }
    temp_r4_2 = __cntlzw((u32)arg2);
    temp_r10 = (u32)arg2 << temp_r4_2;
    temp_r3 = temp_r8 << temp_r4_2;
    temp_r9_2 = temp_r9 << temp_r4_2;
    temp_r8 = temp_r3 + (temp_r0 = temp_r9 >> (0x20 - temp_r4_2));
    temp_r5 = temp_r10 >> 16;
    var_r4 = temp_r10 & 0xFFFF;
    temp_r6 = var_r4;
    var_r4 = (u32)temp_r8 / temp_r5;
    var_r7 = temp_r9_2 >> 16;
    temp_r0_2 = var_r4 * temp_r5;
    temp_r0 = var_r4 * temp_r6;
    var_r7 = (var_r7 & 0xFFFF) | (((u32)temp_r8 - temp_r0_2) << 16);
    if (var_r7 < temp_r0) {
        sep_var_r7 = (var_r7) + (temp_r10); var_r7 = sep_var_r7;
        var_r4 -= 1;
        if ((var_r7 >= temp_r10) && (var_r7 < temp_r0)) {
            var_r7 += temp_r10;
            var_r4 -= 1;
        }
    }
    temp_r0_2 = var_r7 - temp_r0;
    var_r3 = temp_r0_2 / temp_r5;
    temp_r8_2 = temp_r0_2 - var_r3 * temp_r5;
    temp_r5_2 = var_r3 * temp_r6;
    temp_r8_3 = (temp_r9_2 & 0xFFFF) | ((temp_r8_2 & 0xFFFF) << 16);
    if (temp_r8_3 < temp_r5_2) {
        temp_r8_3 += temp_r10;
        var_r3 -= 1;
        if ((temp_r8_3 >= temp_r10) && (temp_r8_3 < temp_r5_2)) {
            var_r3 -= 1;
        }
    }
    return (var_r4 << 16) | var_r3;
}

/* Fill `count` 16-bit samples at `dst` with `value`: two samples are written per word
 * (the pattern replicated into both halves), and an odd last sample with a halfword store.
 * The band decoder calls it to repeat one decoded sample (decodeBandBlock). */
/* Fills `count` 16-bit samples at `dst` with `value`: two replicated samples per word, halfword store for an odd last sample. */ void fillSampleBuffer(s32 *dst, u16 value, u32 count) {
    u32 words;
    u32 fill;
    words = count >> 1;
    fill = (value << 16) | value;
    while (words != 0) {
        *dst = fill;
        dst++;
        words--;
    }
    if (count & 1) {
        *(u16 *)dst = value;
    }
}

extern s64 OSGetTime(void);
extern s32 lbl_8055DEC0;
extern u32 lbl_8055DEC4;
#pragma dont_inline on
s32 binkGetTimeMs(void) {
    u64 time = (u64)OSGetTime();
    u32 saved_low;
    u32 saved_high;
    u64 delta;
    u64 quotient;
    u64 remainder;
    if (((s64)lbl_8055DEC0 * 0x100000000LL + (u32)lbl_8055DEC4) == 0) {
        lbl_8055DEC4 = (u32)time;
        lbl_8055DEC0 = (s32)(time >> 32);
    }
    saved_low = *(volatile u32 *)&lbl_8055DEC4;
    saved_high = *(volatile u32 *)&lbl_8055DEC0;
    delta = time - (((u64)saved_high << 32) | saved_low);
    quotient = (u32)(delta >> 32) * 70699U;
    remainder = delta - (quotient * 60750ULL);
    return (s32)((u32)((remainder * 0x8A15866BULL) >> 47) + quotient);
}

extern void* axfxGetPendingSize(void);
extern void *axfxAllocBufferBlock(s32);
/* Add (size + current pending allocation base) to the state's pending-size field and commit a block of `size`. */
void *BinkMgr_AllocMem(void *bink, s32 size) {
    /* Allocate a `size`-byte sub-buffer from the movie's pending AX allocation pool:
       the byte count (plus the pool's current pending base) is added to the movie's
       total-allocated field +0x290, then the pool is committed and the new sub-buffer
       pointer returned (NULL on failure). */
    s32 *movieWords = (s32 *)bink;
    s32 pendingBase = (s32)axfxGetPendingSize();
    s32 totalAllocated = movieWords[0x290 / 4];
    movieWords[0x290 / 4] = size + pendingBase + totalAllocated;
    return axfxAllocBufferBlock(size);
}

// Copies a null-terminated error message into the global last-error buffer.
/* Copy a NUL-terminated error message into the 256-byte global binkLastError buffer, byte by byte, stopping after the terminator. */ void BinkMgr_SetError(const u8 *message) {
    const u8 *src = message;
    u8 *dst = binkLastError;
    u8 c;
    do {
        c = *src;
        *dst = c;
        if ((s8)c == 0)
            return;
        dst++;
        src++;
    } while (1);
}

extern u8 binkLastError[];
extern s32 (*sVideoInitCallback)(s32);
extern s32 sVideoInitResult;
extern s32 sActiveStreamVoices;
/* Install a new video/init callback (unless the current one is locked) and run it
   once with `arg`, remembering any non-zero result it returns. */
s32 registerInitCallback(s32 (*callback)(s32), s32 arg) {
    s32 (*installed)(s32);
    s32 initResult;
    if (callback == 0)
        return 0;
    installed = sVideoInitCallback;
    if (installed == 0) {
        installed = callback;
        sVideoInitCallback = callback;
    }
    if ((u32)installed != (u32)callback) {
        if (sActiveStreamVoices == 0) {
            sVideoInitCallback = callback;
        } else {
            return 0;
        }
    }
    initResult = sVideoInitCallback(arg);
    if (initResult != 0)
        sVideoInitResult = initResult;
    return sVideoInitResult != 0;
}

/* Convert 16-bit PCM samples to 8-bit by keeping each sample's high byte.
 * `byteCount` is the source size in bytes (two per sample); returns the
 * advanced destination pointer. */
/* Convert 16-bit PCM samples to 8-bit by keeping each sample's high byte; returns the advanced destination pointer. */ s8 *convertPcm16To8(s8 *out, s16 *in, u32 byteCount) {
    s32 i;
    u32 n = byteCount >> 1U;
    s16 *src = in;
    s8 *dst = out;
    for (i = n; i != 0; i--) {
        *dst = (s8)(*src >> 8);
        src++;
        dst++;
    }
    return dst;
}

#pragma push
#pragma use_lmw_stmw off
extern void memset(void *, int, unsigned int);
#pragma push
#pragma use_lmw_stmw off
/* Drain `end - cur` bytes from the player's source ring (read cursor +0x38 back toward start +0x2C, wrapping by ring size +0x28, zeroing consumed bytes, growing free counter +0x40) and return the elapsed milliseconds at the stream's format rates (+0x70/+0x74/+0x78). */ u32 drainStreamPlayer(void *player) {
    s32 delta;
    u32 elapsedMs;
    s32 wrapAmt;
    u32 cur;
    u32 end;
    u32 temp_r6;
    u32 temp_r9;
    u32 *data = (u32 *)player;
    end = data[0x4C / 4];
    cur = data[0x40 / 4];
    if (cur < end) {
        delta = end - cur;
        elapsedMs = (u32)(delta * 0x3E8) / (u32)((data[0x78 / 4] * (data[0x70 / 4] * data[0x74 / 4])) >> 3);
        data[0x38 / 4] -= delta;
        if (data[0x38 / 4] < data[0x2C / 4]) {
            wrapAmt = data[0x2C / 4] - data[0x38 / 4];
            data[0x38 / 4] += data[0x28 / 4];
            memset((void *)data[0x2C / 4], 0, delta - wrapAmt);
            memset((void *)data[0x38 / 4], 0, wrapAmt);
        } else {
            memset((void *)data[0x38 / 4], 0, delta);
        }
        data[0x40 / 4] = data[0x40 / 4] + delta;
        return elapsedMs;
    }
    return 0;
}
#pragma pop
// Refills the output buffer of every active stream in the manager. Runs only
// when the stream table is initialized (last entry has a handler) and the
// manager lock (+0x340) can be acquired. For each stream it asks the stream
// (callback at +4) for a destination pointer and a transfer size, then copies
// that many bytes out of the stream's circular source buffer, wrapping at its
// end; when the stream's format flag (+0x44) is set the 16-bit source samples
// are narrowed to 8-bit with convertPcm16To8, otherwise they are copied verbatim.
/* Refill each active Bink stream's output buffer from its circular source buffer, narrowing 16-bit samples to 8-bit when the stream's format flag is set. */ void BinkMgr_RefillStreams(void *bink) {
    u8 *base = (u8 *)bink;
    s32 entryOff;
    u32 i;
    s32 dstPtr;
    u32 size;
    if (*(s32 *)(*(u8 **)(base + 0x2F0) + (*(u32 *)(base + 0x2E8) - 1) * 0x17C) != 0 &&
        binkTickTryLock(lbl_8055DED4, base + 0x340) != 0) {
        for (i = 0, entryOff = 0; i < *(u32 *)(base + 0x2E8); entryOff += 0x17C, i++) {
            while (((s32 (*)(void *))*(u32 *)(*(u8 **)(base + 0x2F0) + entryOff))(*(u8 **)(base + 0x2F0) + entryOff) != 0 &&
                   (*(u32 *)(STREAM_AT(base, entryOff) + 0x40) > *(u32 *)(STREAM_AT(base, entryOff) + 0x54) ||
                    (*(s32 *)(base + 0xC) > *(s32 *)(STREAM_AT(base, entryOff) + 0x48) && *(s32 *)(STREAM_AT(base, entryOff) + 0x40) != 0))) {
                u32 rem;
                if (((s32 (*)(void *, s32 *, u32 *))*(u32 *)(STREAM_AT(base, entryOff) + 4))(STREAM_AT(base, entryOff), &dstPtr, &size) == 0)
                    break;
                if (*(s32 *)(STREAM_AT(base, entryOff) + 0x44) != 0)
                    size *= 2;
                if (size > *(u32 *)(STREAM_AT(base, entryOff) + 0x40))
                    size = *(u32 *)(STREAM_AT(base, entryOff) + 0x40);
                if (*(s32 *)(base + 0xC) <= *(s32 *)(STREAM_AT(base, entryOff) + 0x48))
                    size &= *(s32 *)(STREAM_AT(base, entryOff) + 0x58) << *(s32 *)(STREAM_AT(base, entryOff) + 0x44);
                *(u32 *)(STREAM_AT(base, entryOff) + 0x40) -= size;
                rem = *(u32 *)(STREAM_AT(base, entryOff) + 0x30) - *(u32 *)(STREAM_AT(base, entryOff) + 0x38);
                if (rem < size) {
                    if (rem != 0) {
                        if (*(s32 *)(STREAM_AT(base, entryOff) + 0x44) != 0) {
                            dstPtr = (s32)convertPcm16To8((s8 *)dstPtr, *(s16 **)(STREAM_AT(base, entryOff) + 0x38), rem);
                        } else {
                            memcpy((void *)dstPtr, *(void **)(STREAM_AT(base, entryOff) + 0x38), rem);
                            dstPtr += rem;
                        }
                    }
                    if (*(s32 *)(STREAM_AT(base, entryOff) + 0x44) != 0)
                        convertPcm16To8((s8 *)dstPtr, *(s16 **)(STREAM_AT(base, entryOff) + 0x2C), size - rem);
                    else
                        memcpy((void *)dstPtr, *(void **)(STREAM_AT(base, entryOff) + 0x2C), size - rem);
                    *(u32 *)(STREAM_AT(base, entryOff) + 0x38) = *(u32 *)(STREAM_AT(base, entryOff) + 0x2C) + (size - rem);
                } else {
                    if (*(s32 *)(STREAM_AT(base, entryOff) + 0x44) != 0)
                        convertPcm16To8((s8 *)dstPtr, *(s16 **)(STREAM_AT(base, entryOff) + 0x38), size);
                    else
                        memcpy((void *)dstPtr, *(void **)(STREAM_AT(base, entryOff) + 0x38), size);
                    *(u32 *)(STREAM_AT(base, entryOff) + 0x38) += size;
                }
                if (*(s32 *)(STREAM_AT(base, entryOff) + 0x44) != 0)
                    size >>= 1;
                ((void (*)(void *, u32))*(u32 *)(STREAM_AT(base, entryOff) + 8))(*(u8 **)(base + 0x2F0) + entryOff, size);
            }
        }
        binkTickUnlock(lbl_8055DED4, base + 0x340);
    }
}

#pragma pop
extern s32 binkGetTimeMs(void);
/* Start a movie's decode clock when it is not running yet: anchor the time base
 * on the current tick, remember the decode block it starts at and drop any
 * play time collected before the clock was stopped. */
void binkStartDecodeClock(void *movie) {
    struct MovieClock {
        u8 pad00[0x258];
        s32 decodedBlocks; /* +0x258: decode blocks produced so far */
        u8 pad25C[0xC];
        s32 timeBase;      /* +0x268: tick the clock was anchored on, 0 when stopped */
        s32 baseBlock;     /* +0x26C: decodedBlocks-1 when the clock was anchored */
        u8 pad270[0xC0];
        s32 savedElapsed;  /* +0x330: play time kept while the clock was stopped */
    } *clock = (struct MovieClock *)movie;

    if (clock->timeBase == 0) {
        s32 startTick = binkGetTimeMs();
        s32 decodedBlocks = clock->decodedBlocks;

        clock->timeBase = startTick;
        clock->baseBlock = decodedBlocks - 1;
        clock->savedElapsed = 0;
    }
}

void BinkMgr_SeekToFrame(void *bink, s32 frame) {
    /* Seek the movie to frame `frame` (1-based; 0 also means the first frame):
     * clear the in-callback flag at +0x2F8, refill the streams, and when going to
     * the first frame stamp the restart watchdog (+0x2D8/+0x2DC: a restart more
     * than 300000 ms after the previous one sets the +0x2DC flag).  The play
     * offset at +0xE4 then moves to that frame's file position - taken from the
     * per-frame offset table at +0xEC against the in-memory base at +0xE8 when
     * the movie sits in a buffer, else through the +0xF4 seek callback - the
     * streams refill once more and +0xC records the new frame. */
    s32 index;
    s32 now;
    s32 *entryOffsets;
    s32 bufferBase;
    u32 startOffsetField;
    u32 endOffsetField;
    s32 startOffset;
    s32 endOffset;
    s32 (*seekCallback)(void *, s32, s32, s32, s32);

    index = frame;
    if (frame != 0) index = frame - 1;

    *(s32 *)((u8 *)bink + 0x2F8) = 0;
    if (*(s32 *)((u8 *)bink + 0x2E8) != 0) BinkMgr_RefillStreams(bink);

    *(s32 *)((u8 *)bink + 0x10) = *(s32 *)((u8 *)bink + 0xC);

    if (index == 0) {
        now = binkGetTimeMs();
        if (*(s32 *)((u8 *)bink + 0x2D8) == 0) *(s32 *)((u8 *)bink + 0x2D8) = now;
        if ((u32)(now - *(u32 *)((u8 *)bink + 0x2D8)) > 0x493E0U) {
            *(s32 *)((u8 *)bink + 0x2D8) = now;
            *(s32 *)((u8 *)bink + 0x2DC) = 1;
        }
    }

    bufferBase = *(s32 *)((u8 *)bink + 0xE8);
    if (bufferBase != 0) {
        entryOffsets = *(s32 **)((u8 *)bink + 0xEC);
        *(s32 *)((u8 *)bink + 0xE4) = bufferBase + ((entryOffsets[index] & ~1) - (entryOffsets[0] & ~1));
    } else {
        entryOffsets = *(s32 **)((u8 *)bink + 0xEC);
        startOffsetField = index << 2;
        endOffsetField = (index + 1) << 2;
        startOffset = *(s32 *)((u8 *)entryOffsets + startOffsetField) & ~1;
        endOffset = *(s32 *)((u8 *)entryOffsets + endOffsetField) & ~1;
        seekCallback = *(s32 (**)(void *, s32, s32, s32, s32))((u8 *)bink + 0xF4);
        seekCallback((u8 *)bink + 0xF0, index, startOffset, *(s32 *)((u8 *)bink + 0xE4), endOffset - startOffset);
    }

    if (*(s32 *)((u8 *)bink + 0x2E8) != 0) BinkMgr_RefillStreams(bink);
    *(s32 *)((u8 *)bink + 0xC) = index + 1;
}

u32 multiplyDivide(s32, s32, s32);
/* Pick the block size out of a table of stream positions.  The table holds
 * count + 1 values; every value is compared with the one `offset` places after
 * it, and the largest difference - together with where it starts - is the
 * answer: an evenly spaced table has no such difference, and then the average
 * spacing, (values[count] - values[0]) * offset / count, is returned instead.
 * *outFlag reports whether every one of the count values is odd, which is how
 * the caller tells a table of packed entries from one of plain positions. */
/* Picks the stream block size from a table of block offsets: the largest gap between entries `offset` apart, or the average spacing when none stands out; *outFlag says whether every entry is odd (packed table). */ u32 computeBlockSize(s32 count, u32 *values, s32 offset, s32 *outIndex, s32 *outFlag) {
    u32 *from;          /* values[i] */
    u32 *to;            /* values[offset + i] */
    s32 remaining;
    s32 byteOffset;
    s32 i;
    u32 diff;
    u32 maxDiff;
    s32 index;
    s32 allOdd;

    maxDiff = 0;
    index = 0;
    allOdd = 1;
    from = values;
    to = values + offset;
    remaining = count - offset;
    byteOffset = 0;
    /* The largest jump between two values `offset` apart. */
    for (i = 0; i < remaining; i++) {
        diff = to[byteOffset / 4] - *from;
        if (diff > maxDiff) {
            maxDiff = diff;
            index = i;
        }
        from++;
        byteOffset += 4;
    }
    if (maxDiff == 0) {
        /* Nothing stands out: the average distance between two values. */
        maxDiff = multiplyDivide(values[count] - values[0], offset, count);
    }
    for (i = 0; i < count; i++) {
        if ((values[i] & 1) == 0) {
            allOdd = 0;
            break;
        }
    }
    *outFlag = allOdd;
    *outIndex = index;
    return maxDiff;
}

#pragma opt_propagation off
/* Check callback for the audio stream manager (paired with binkTickRefill): recover the
 * manager base from the node pointer (mgr = node - 0x340), read the last tick stored at
 * mgr+0x33C, and return ~lastTick when it differs from the current tick, else 0. The
 * offset/base temporaries keep the compiler's addi/subf/subf base-recovery idiom. */
/* Tick-listener check callback for the Bink manager: returns ~lastTick (its reschedule priority) when the tick count differs from the one stored at mgr+0x33C, else 0. */ s32 binkTickCheck(s32 tickNode, s32 currentTick) {
    register s32 offset;
    register s32 mgr;
    s32 lastTick;
    s32 notLastTick;
    s32 changedMask;
    s32 tickDelta;
    offset = tickNode + 0x340;
    offset -= tickNode;
    mgr = tickNode - offset;
    lastTick = *(s32*)(mgr + 0x33C);
    tickDelta = (lastTick - currentTick) | (currentTick - lastTick);
    changedMask = tickDelta >> 31;
    notLastTick = -1 - lastTick;
    return notLastTick & changedMask;
}
#pragma opt_propagation reset
/* Tick-list "finish" callback for the audio stream manager, registered by
 * registerTickListener at the manager's node (mgr+0x340) alongside the check callback
 * binkTickCheck. The periodic tick driver (tickWorkManager) calls it once per alarm
 * with the running tick count. Recovers the manager base from the node pointer
 * (mgr = node - 0x340), refills the active output streams via BinkMgr_RefillStreams when
 * any are open (mgr+0x2E8 entry count), then records the tick count at mgr+0x33C.
 * The offset/mgr temporaries reproduce the compiler's addi/subf/subf idiom for
 * the base recovery; folding them into one subtraction would not match. */
/* Tick-listener finish callback for the Bink manager: refills active streams when open, then stores the tick count at mgr+0x33C. */ void binkTickRefill(s32 tickNode, s32 ticks) {
    register s32 offset;
    register s32 mgr;
    offset = tickNode + 0x340;
    offset -= tickNode;
    mgr = tickNode - offset;
    if (*(s32 *)(mgr + 0x2E8) != 0) {
        BinkMgr_RefillStreams((void *)mgr);
    }
    *(s32 *)(mgr + 0x33C) = ticks;
}

/* Compute render/texture buffer layout parameters (sizes, strides, and flags) from
 * a video/source object into the output descriptor. Stores base mode 1 if the
 * source has a non-zero flag at +0x380, otherwise fills the extended layout and
 * sets mode 2. */
/* Fill a video object's layout descriptor from a Bink stream: dims at +0x23C/+0x240 rounded up to multiples of 8, half-res strides, flag bit 11 of +0x20, and mode 1/2 chosen by the flag at +0x380 (mode 2 adds the extended layout). */ void binkGetVideoLayout(void *stream, void *out) {
    volatile s32 *layout = (volatile s32 *)out;
    s32 val;
    u32 halfDim;

    layout[5] = 0;
    layout[1] = (*(s32 *)((u8 *)stream + 0x23C) + 7) & ~7;
    layout[2] = (*(s32 *)((u8 *)stream + 0x240) + 7) & ~7;
    halfDim = (u32)(*(s32 *)((u8 *)stream + 0x23C) + 1);
    layout[3] = ((halfDim >> 1) + 7) & ~7;
    halfDim = (u32)(*(s32 *)((u8 *)stream + 0x240) + 1);
    layout[6] = 1;
    val = ((halfDim >> 1) + 7) & ~7;
    layout[9] = 1;
    layout[4] = val;
    layout[12] = 1;
    val = (*(u32 *)((u8 *)stream + 0x20) >> 20) & 1;
    layout[7] = 0;
    layout[15] = val;
    layout[10] = 0;
    layout[13] = 0;
    layout[16] = 0;
    layout[8] = 0;
    layout[11] = 0;
    layout[14] = 0;
    layout[17] = 0;
    if (*(s32 *)((u8 *)stream + 0x380) != 0) { layout[0] = 1; return; }
    layout[18] = 1; layout[0] = 2;
    layout[19] = 0; layout[20] = 0; layout[21] = 1; layout[22] = 0;
    layout[23] = 0; layout[24] = 1; layout[25] = 0; layout[26] = 0;
    layout[27] = val; layout[28] = 0; layout[29] = 0;
}

/* Record the address of the video's layout descriptor in the Bink handle, if it is open. */
/* Record the video's layout descriptor address in the Bink handle at 0xb8, if it is open. */ void binkSetLayoutDesc(void* handle, s32 layoutDesc){if(handle)*(s32*)((u8*)handle+0xb8)=layoutDesc;}

extern u32 lbl_80559944;
extern u32 lbl_8041D608[0x100];
#define lbl_8041D608 lbl_8041D608[0]
extern u32 lbl_8055DED8;
extern u8 lbl_802F6528[];
extern void fn_8011FE20(u32 **, u32);
extern void binkInitPlaneSizes(void *, u32);
extern void memset(void *, int, unsigned int);
extern s32 fn_8011ACC4(void *, void *, s32);
extern s32 lbl_80559938;
extern s32 lbl_8055993C;
extern s32 lbl_80559940;
extern u32 lbl_8055DEDC;
extern s32 lbl_8055DED4;
extern void *fn_8011B584(u32, s32, s32);
extern void *createTickObject(s32);
extern void registerTickListener(void *, void *, s32, s32);
s32 *fn_8011770C(void *arg0, s32 arg1) {
    struct BinkObj {
        u8 pad00[0x8];
        s32 field_08;
        s32 field_0C;
        u8 pad10[0x4];
        s32 field_14;
        s32 field_18;
        u8 pad1C[0x4];
        u32 flags;
        u8 pad24[0x4];
        u32 field_28;
        u8 pad2C[0x8C];
        void *field_B8;
        u32 *field_BC;
        u8 padC0[0x4];
        u32 field_C4;
        u32 field_C8;
        u32 field_CC;
        u32 field_D0;
        u32 field_D4;
        s32 field_D8;
        u8 padDC[0x8];
        u32 *field_E4;
        void *field_E8;
        u32 *field_EC;
        void *file0;
        void *file1;
        void *file2;
        void *file3;
        void *file4;
        void *file5;
        void *file6;
        void *field_10C;
        s32 field_110;
        u8 pad114[0x10];
        u32 field_124;
        u8 pad128[0x10C];
        void *field_234;
        u32 field_238;
        u8 pad23C[0x8];
        u32 *field_244;
        u32 *field_248;
        u32 *field_24C;
        s32 *field_250;
        u8 pad254[0x1C];
        s32 field_270;
        u8 pad274[0x14];
        s32 field_288;
        s32 field_28C;
        u8 pad290[0x10];
        s32 field_2A0;
        s32 field_2A4;
        s32 field_2A8;
        s32 field_2AC;
        u8 pad2B0[0x8];
        u32 *field_2B8;
        u32 *field_2BC;
        u32 *field_2C0;
        u32 *field_2C4;
        u32 *field_2C8;
        u32 *field_2CC;
        u8 pad2D0[0x18];
        u32 field_2E8;
        u8 pad2EC[0x4];
        u8 *field_2F0;
        u8 pad2F4[0x4C];
        u8 field_340[0x40];
        s32 field_380;
        void *field_384;
    };
    struct {
        u8 header[0x2C];
        u8 headPad[4];
        u8 metadata[0x78];
        u8 state[0x388];
    } local;
    u32 __repair_phase_magic;
    u32 magic;
    int width;
    u32 height;
    u32 roundedHeight_1;
    u32 roundedHeight_2;
    u32 blockBytes;
    struct BinkObj *allocated;
    u32 id;
    u32 activeFlags;
    s32 *result;
    register s32 (*openStream)(void *, void *, s32) = fn_8011ACC4;

    if (!(arg1 & 0x4000)) {
        lbl_80559944 = 1;
        *(u32 *)&lbl_8041D608 = 0;
        memset(local.state, 0, 0x388);
        *(s32 *)(local.state + 0x2A0) = binkGetTimeMs();
    }
    binkLastError[0] = 0;
    if (arg1 & 0x04000000) {
        memcpy(local.header, arg0, 0x2C);
    } else {
        if ((arg1 & 0x02000000) && lbl_8055DED8 != 0)
            openStream = (s32 (*)(void *, void *, s32))lbl_8055DED8;
        lbl_8055DED8 = 0;
        if (openStream(local.state + 0xF0, arg0, arg1) == 0) {
            if ((s8)binkLastError[0] == 0)
                BinkMgr_SetError(lbl_802F6528);
            return 0;
        }
        ((s32 (*)(void *, s32, void *, s32))*(void **)(local.state + 0xF0))(
            local.state + 0xF0, 0, local.header, 0x2C);
    }
    magic = *(u32 *)local.header;
    if ((magic != 0x664B4942 && magic != 0x674B4942 && magic != 0x684B4942 && magic != 0x694B4942) ||
        *(s32 *)(local.state + 0x110) != 0) {
        BinkMgr_SetError((const u8 *)(lbl_802F6528 + 0x14));
err_close:
        if ((arg1 & 0x04000000) == 0) {
            ((void (*)(void *))*(void **)(local.state + 0x104))(local.state + 0xF0);
        }
        return 0;
    }
    if (*(s32 *)(local.header + 8) == 0) {
        BinkMgr_SetError((const u8 *)(lbl_802F6528 + 0x25));
        goto err_close;
    }
    height = *(u32 *)(local.header + 0x18);
    *(u32 *)(local.state + 0) = (width = *(u32 *)(local.header + 0x14));
    *(u32 *)(local.state + 4) = height;
    *(u32 *)(local.state + 0x23C) = width;
    *(u32 *)(local.state + 0x240) = height;
    __repair_phase_magic = *(u32 *)(local.header + 0x24);
    *(u32 *)(local.state + 0x24) = __repair_phase_magic;
    height = (width + 15); *(u32 *)(local.state + 0xC0) = height >> 4;
    *(u32 *)(local.state + 0x20) = (__repair_phase_magic & 0x20000) | (arg1 & 0x8FFFFFFF);
    if ((__repair_phase_magic & 0x100000) == 0)
        *(u32 *)(local.state + 0x20) &= ~0x100000;
    height = arg1 & 0x70000000;
    if (height != 0x70000000) {
        if (height != 0)
            *(u32 *)(local.state + 0x20) |= height;
        else
            *(u32 *)(local.state + 0x20) |= __repair_phase_magic & 0x70000000;
        switch (*(u32 *)(local.state + 0x20) & 0x70000000) {
        case 0x20000000:
        case 0x10000000:
            *(u32 *)(local.state + 4) <<= 1;
            break;
        case 0x30000000:
            *(u32 *)(local.state + 0) <<= 1;
            break;
        case 0x50000000:
        case 0x40000000:
            *(u32 *)(local.state + 0) <<= 1;
            *(u32 *)(local.state + 4) <<= 1;
            break;
        }
    }
    if (magic == 0x664B4942 || magic == 0x674B4942) *(u32 *)(local.state + 0x20) |= 0x18000;
    else if (magic == 0x684B4942) *(u32 *)(local.state + 0x20) |= 0x8000;
    *(u32 *)(local.state + 0xCC) = *(u32 *)(local.header + 0x10);
    *(u32 *)(local.state + 0x8) = 0;
    if ((arg1 & 0x1000) && (s32)lbl_80559938 != -1) {
        *(u32 *)(local.state + 0x14) = lbl_80559938;
        *(u32 *)(local.state + 0x18) = lbl_8055DEDC;
        lbl_80559938 = -1;
    } else {
        *(u32 *)(local.state + 0x14) = *(u32 *)(local.header + 0x1C);
        *(u32 *)(local.state + 0x18) = *(u32 *)(local.header + 0x20);
    }

    __repair_phase_magic = (*(u32 *)(local.header + 0x1C) +
              (*(u32 *)(local.header + 0x20) >> 1)) /
             *(u32 *)(local.header + 0x20);
    *(u32 *)(local.state + 0x2A4) = *(u32 *)(local.header + 0x1C);
    *(u32 *)(local.state + 0x2A8) = *(u32 *)(local.header + 0x20);
    *(u32 *)(local.state + 0x28) = *(u32 *)(local.header + 4);
    *(u32 *)(local.state + 0xD0) = *(u32 *)(local.header + 0x28);
    *(u32 *)(local.state + 0xC8) = *(u32 *)(local.header + 0xC);
    activeFlags = ((*(u32 *)(local.state + 4) + 15) >> 4); roundedHeight_2 = activeFlags * *(u32 *)(local.state + 0xC0);
    *(u32 *)(local.state + 0xC4) = roundedHeight_2;
    *(u32 *)(local.state + 0x2E4) = roundedHeight_2 >> 2;
    *(u32 *)(local.state + 0x2AC) = __repair_phase_magic;
    if (!__repair_phase_magic) *(u32 *)(local.state + 0x2AC) = 1;
    fn_8011FE20((u32 **)(local.state + 0xBC), *(u32 *)(local.state + 0xC4) + 0x10);
    fn_8011FE20((u32 **)(local.state + 0x2B4), (*(u32 *)(local.state + 0x2AC)) * 4);
    fn_8011FE20((u32 **)(local.state + 0x2B8), (*(u32 *)(local.state + 0x2AC)) * 4);
    fn_8011FE20((u32 **)(local.state + 0x2BC), (*(u32 *)(local.state + 0x2AC)) * 4);
    fn_8011FE20((u32 **)(local.state + 0x2C0), (*(u32 *)(local.state + 0x2AC)) * 4);
    fn_8011FE20((u32 **)(local.state + 0x2C4), (*(u32 *)(local.state + 0x2AC)) * 4);
    fn_8011FE20((u32 **)(local.state + 0x2C8), (*(u32 *)(local.state + 0x2AC)) * 4);
    fn_8011FE20((u32 **)(local.state + 0x2CC), (*(u32 *)(local.state + 0x2AC)) * 4);
    fn_8011FE20((u32 **)(local.state + 0x2F0), (lbl_80559944 ? lbl_80559944 : 1) * 0x17C);
    fn_8011FE20((u32 **)(local.state + 0x244), lbl_80559944 * 4);
    binkInitPlaneSizes(local.state + 0x300, (*(u32 *)(local.state + 0) + 15) & ~15);
    fn_8011FE20((u32 **)(local.state + 0x300), *(u32 *)(local.state + 0x300));
    fn_8011FE20((u32 **)(local.state + 0x304), *(u32 *)(local.state + 0x304));
    fn_8011FE20((u32 **)(local.state + 0x308), *(u32 *)(local.state + 0x308));
    fn_8011FE20((u32 **)(local.state + 0x30C), *(u32 *)(local.state + 0x30C));
    fn_8011FE20((u32 **)(local.state + 0x310), *(u32 *)(local.state + 0x310));
    fn_8011FE20((u32 **)(local.state + 0x314), *(u32 *)(local.state + 0x314));
    fn_8011FE20((u32 **)(local.state + 0x318), *(u32 *)(local.state + 0x318));
    fn_8011FE20((u32 **)(local.state + 0x31C), *(u32 *)(local.state + 0x31C));
    fn_8011FE20((u32 **)(local.state + 0x320), *(u32 *)(local.state + 0x320));
    if ((arg1 & 0x04000000) == 0) {
        fn_8011FE20((u32 **)(local.state + 0xEC), (*(u32 *)(local.state + 0xCC) + 1) * 4);
        fn_8011FE20((u32 **)(local.state + 0x248), *(u32 *)(local.state + 0xD0) * 4);
        fn_8011FE20((u32 **)(local.state + 0x24C), *(u32 *)(local.state + 0xD0) * 4);
        fn_8011FE20((u32 **)(local.state + 0x250), *(u32 *)(local.state + 0xD0) * 4);
    }
    {
        allocated = ((struct BinkObj *(*)(void *, s32))BinkMgr_AllocMem)(local.state, 0x388);
        if (allocated == 0) {
err_oom:
            BinkMgr_SetError((const u8 *)(lbl_802F6528 + 0x59));
            goto err_close;
        }
        memcpy(allocated, local.state, 0x388);
        allocated->field_10C = allocated;
        *allocated->field_2B8 = 0;
        *allocated->field_2BC = 0;
        *allocated->field_2C0 = 0;
        *allocated->field_2C4 = 0;
        *allocated->field_2C8 = 0;
        *allocated->field_2CC = 0;
        if (arg1 & 0x04000000) {
            allocated->field_248 = (u32 *)((u8 *)arg0 + 0x2C);
            allocated->field_24C = (u32 *)((u8 *)arg0 + (allocated->field_D0 << 2) + 0x2C);
            allocated->field_250 = (s32 *)((u8 *)arg0 + (allocated->field_D0 << 3) + 0x2C);
            allocated->field_EC = (u32 *)((u8 *)arg0 + (allocated->field_D0 * 12) + 0x2C);
        } else {
            ((void (*)(void *, s32, void *, s32))allocated->file0)(
                &allocated->file0, -1,
                allocated->field_248, allocated->field_D0 << 2);
            ((void (*)(void *, s32, void *, s32))allocated->file0)(
                &allocated->file0, -1,
                allocated->field_24C, allocated->field_D0 << 2);
            ((void (*)(void *, s32, void *, s32))allocated->file0)(
                &allocated->file0, -1,
                allocated->field_250, allocated->field_D0 << 2);
            ((void (*)(void *, s32, void *, s32))allocated->file0)(
                &allocated->file0, -1,
                allocated->field_EC,
                (allocated->field_CC + 1) << 2);
            if (allocated->field_110 != 0) {
                BinkMgr_SetError((const u8 *)(lbl_802F6528 + 0x68));
                goto err_close;
            }
        }
        allocated->field_D4 = computeBlockSize(
            allocated->field_08,
            allocated->field_EC,
            allocated->field_2AC,
            &allocated->field_D8,
            &allocated->field_380);
        if ((arg1 & 0x400) == 0) {
            u8 *record, *outA, *outB, *outC, *outD;
            void *copiedMetadata;
            s32 metadataIndex;
            u32 alignedRows;
            s32 needsCopy;
            binkGetVideoLayout(allocated, local.metadata);
            record = local.metadata;
            outA = local.metadata + 0x1C;
            outB = local.metadata + 0x28;
            outC = local.metadata + 0x34;
            outD = local.metadata + 0x40;
            needsCopy = 0;
            for (metadataIndex = 0; metadataIndex < *(s32 *)local.metadata; metadataIndex++) {
                alignedRows = (*(u32 *)(local.metadata + 0x0C) + 15) & ~15;
                if (*(u32 *)(record + 0x18) != 0) {
                    fn_8011FE20((u32 **)outA, *(u32 *)(local.metadata + 0x04) *
                                                *(u32 *)(local.metadata + 0x08));
                    *(u32 *)(record + 0x20) = *(u32 *)(local.metadata + 0x04);
                    needsCopy = 1;
                }
                if (*(u32 *)(record + 0x24) != 0) {
                    fn_8011FE20((u32 **)outB, alignedRows * *(u32 *)(local.metadata + 0x10));
                    *(u32 *)(record + 0x2C) = alignedRows;
                    needsCopy = 1;
                }
                if (*(u32 *)(record + 0x30) != 0) {
                    fn_8011FE20((u32 **)outC, alignedRows * *(u32 *)(local.metadata + 0x10));
                    *(u32 *)(record + 0x38) = alignedRows;
                    needsCopy = 1;
                }
                if (*(u32 *)(record + 0x3C) != 0) {
                    fn_8011FE20((u32 **)outD, *(u32 *)(local.metadata + 0x04) *
                                                *(u32 *)(local.metadata + 0x08));
                    *(u32 *)(record + 0x44) = *(u32 *)(local.metadata + 0x04);
                    needsCopy = 1;
                }
                outA += 0x30;
                outB += 0x30;
                outC += 0x30;
                outD += 0x30;
                record += 0x30;
            }
            for (; metadataIndex < 2; metadataIndex++) {
                record = local.metadata + metadataIndex * 0x30;
                *(u32 *)(record + 0x28) = 0;
                *(u32 *)(record + 0x34) = 0;
                *(u32 *)(record + 0x1C) = 0;
            }
            if (needsCopy) {
                copiedMetadata = ((void *(*)(void *, s32))BinkMgr_AllocMem)(allocated, 0x78);
                allocated->field_384 = copiedMetadata;
                if (copiedMetadata == 0) {
err_free_alloc:
                    ((void (*)(void *))axfxFreeBlock)(allocated);
                    goto err_oom;
                }
                allocated->field_B8 = copiedMetadata;
                memcpy(copiedMetadata, local.metadata, 0x78);
            }
        }
        {
            u8 *entry;
            void *buffer, *oldBuffer, *texture;
            u32 filePosition, begin, i, kept, dstOffset, tableOffset;
            s32 j;
            u32 scanIndex, listCount, entryIndex, flags2, size, inputFlags, n;
            u32 *inputA, *indices;
            s32 *table;
            s32 room, textureMode;
            u32 lastFlag;
            u32 stride;
            s32 (*getPosition)(void *, s32);
        if ((arg1 & 0x01000000) && (s32)lbl_8055993C != -1) {
            allocated->field_238 = lbl_8055993C;
            lbl_8055993C = -1;
        } else {
            allocated->field_238 = allocated->field_D4;
        }
        if ((arg1 & 0x00400000) && (s32)lbl_80559940 != -1) {
            activeFlags = lbl_80559940;
            lbl_80559940 = -1;
        } else {
            activeFlags = 0;
        }
        if (arg1 & 0x04000000) {
            allocated->field_E8 =
                (u8 *)arg0 + (allocated->field_EC[0] & ~1);
        } else {
            getPosition = (s32 (*)(void *, s32))allocated->file2;
            filePosition = (u32)getPosition(&allocated->file0,
                                             allocated->field_238);
            allocated->field_238 = filePosition;
            if (filePosition >= ((allocated->field_28 * 9) / 10)) {
                arg1 |= 0x2000;
                allocated->flags |= 0x2000;
            }
            if (arg1 & 0x2000) {
                begin = (allocated->field_28 + 8) - (allocated->field_EC[0] & ~1);
                buffer = ((void *(*)(void *, s32))BinkMgr_AllocMem)(allocated, begin);
                allocated->field_E8 = buffer;
                if (buffer == 0) {
                    oldBuffer = allocated->field_B8;
                    if (oldBuffer != 0)
                        ((void (*)(void *))axfxFreeBlock)(oldBuffer);
                    goto err_free_alloc;
                }
                ((void (*)(void *, void *, s32, s32, s32))allocated->file3)(
                    &allocated->file0, 0, 0,
                    allocated->field_28 + 8, activeFlags);
                ((void (*)(void *, s32, u32, void *, s32))allocated->file1)(
                    &allocated->file0, 0, allocated->field_EC[0] & ~1, allocated->field_E8, begin);
                ((void (*)(void *))allocated->file5)(&allocated->file0);
                allocated->field_124 = 0;
            } else {
                fn_8011FE20(&allocated->field_E4,
                            allocated->field_C8);
                buffer = ((void *(*)(void *, s32))BinkMgr_AllocMem)(
                    allocated, allocated->field_238);
                allocated->field_234 = buffer;
                if (buffer == 0)
                    allocated->field_238 = 0;
                ((void (*)(void *, void *, s32, s32, s32))allocated->file3)(
                    &allocated->file0, allocated->field_234,
                    allocated->field_238,
                    allocated->field_28 + 8, activeFlags);
            }
        }
        ((u8 *)allocated->field_BC)[allocated->field_C4] = 0;
        allocated->field_0C = -1;
        if (allocated->field_14 != 0) {
            allocated->field_270 =
                multiplyDivide(0x7D0, allocated->field_18, allocated->field_14);
        } else {
            allocated->field_270 = 0x7D0;
        }
        allocated->field_28C = 1;
        BinkMgr_SeekToFrame(allocated, 1);
        allocated->field_2A0 =
            binkGetTimeMs() - allocated->field_2A0;
        *(u32 *)((u32 *)allocated->field_2F0 + 0x6C / 4) = 0x10000;
        allocated->field_2E8 = 0;
        if (allocated->field_D0 != 0 && lbl_80559944 != 0) {
            for (i = 0; i < lbl_80559944; i++) {
                for (j = 0; j < (s32)allocated->field_D0; j++) {
                    if (allocated->field_250[j] == ((s32 *)&lbl_8041D608)[i]) {
                        n = allocated->field_2E8;
                        allocated->field_244[n] = j;
                        allocated->field_2E8 = n + 1;
                        break;
                    }
                }
            }
        }
        lbl_80559944 = 1;
        *(u32 *)&lbl_8041D608 = 0;
        dstOffset = 0;
        tableOffset = 0;
        scanIndex = 0;
        kept = 0;
        while (scanIndex < allocated->field_2E8) {
            *(u32 *)((allocated->field_2F0 + dstOffset) + 0x2C) = 0;
            entryIndex = *(u32 *)((u8 *)allocated->field_244 + tableOffset);
            flags2 = allocated->field_24C[entryIndex];
            if (((flags2 >> 31) || ((flags2 >> 28) & 1)) && sVideoInitResult != 0) {
                id = flags2 & 0xFFFF;
                if (*(s32 *)(local.state + 0x14) != 0 &&
                    *(s32 *)(local.state + 0x18) != 0) {
                    id = (s32)((f64)*(s32 *)(local.state + 0x2A8) *
                        ((f64)(s32)id * (f64)*(s32 *)(local.state + 0x14)) /
                        ((f64)*(s32 *)(local.state + 0x18) *
                         (f64)*(s32 *)(local.state + 0x2A4)));
                }
                if (((s32 (*)(void *, s32, s32, s32, s32, void *))sVideoInitResult)(
                    (allocated->field_2F0 + dstOffset), id, ((flags2 >> 27) & 8) + 8,
                    ((flags2 >> 29) & 1) + 1,
                    allocated->flags, allocated) != 0) {
                    if (*(s32 *)((allocated->field_2F0 + dstOffset) + 0x58) == 0)
                        *(s32 *)((allocated->field_2F0 + dstOffset) + 0x58) = -1;
                    inputA = allocated->field_248;
                    size = allocated->field_248[
                        *(u32 *)((u8 *)allocated->field_244 + tableOffset)];
                    *(u32 *)((allocated->field_2F0 + dstOffset) + 0x28) = (size + 0xFF) & ~0xFF;
                    *(void **)((allocated->field_2F0 + dstOffset) + 0x2C) =
                        ((void *(*)(void *, s32))BinkMgr_AllocMem)(
                            allocated, *(s32 *)((allocated->field_2F0 + dstOffset) + 0x28));
                    if (*(u32 *)((allocated->field_2F0 + dstOffset) + 0x2C) == 0) {
                        ((void (*)(void *))*(void **)((allocated->field_2F0 + dstOffset) + 0x1C))((allocated->field_2F0 + dstOffset));
                    } else {
                        room = 0x2EE - *(s32 *)((allocated->field_2F0 + dstOffset) + 0x68);
                        if (room < 0) room = 0;
                        inputFlags = allocated->field_24C[
                            *(u32 *)((u8 *)allocated->field_244 + tableOffset)];
                        *(s32 *)((allocated->field_2F0 + dstOffset) + 0x44) = ((u32)__cntlzw((inputFlags >> 27) & 8) >> 5);
                        *(u32 *)((allocated->field_2F0 + dstOffset) + 0x30) =
                            *(u32 *)((allocated->field_2F0 + dstOffset) + 0x2C) + *(u32 *)((allocated->field_2F0 + dstOffset) + 0x28);
                        *(u32 *)((allocated->field_2F0 + dstOffset) + 0x34) = *(u32 *)((allocated->field_2F0 + dstOffset) + 0x2C);
                        *(u32 *)((allocated->field_2F0 + dstOffset) + 0x38) = *(u32 *)((allocated->field_2F0 + dstOffset) + 0x2C);
                        inputFlags = allocated->field_24C[
                            *(u32 *)((u8 *)allocated->field_244 + tableOffset)];
                        *(u32 *)((allocated->field_2F0 + dstOffset) + 0x4C) =
                            multiplyDivide((id * (((inputFlags >> 29) & 1) + 1)) * 2,
                                        room, 0x3E8) & ~3;
                        if (*(u32 *)((allocated->field_2F0 + dstOffset) + 0x4C) > *(u32 *)((allocated->field_2F0 + dstOffset) + 0x28))
                            *(u32 *)((allocated->field_2F0 + dstOffset) + 0x4C) = *(u32 *)((allocated->field_2F0 + dstOffset) + 0x28);
                        lastFlag = allocated->field_24C[
                            *(u32 *)((u8 *)allocated->field_244 + tableOffset)];
                        textureMode = 0;
                        if (!(lastFlag >> 31) && ((lastFlag >> 28) & 1)) {
                            textureMode = 1;
                        }
                        __repair_phase_magic = (u16)lastFlag;
    texture = fn_8011B584(__repair_phase_magic,
                                              ((lastFlag >> 29) & 1) + 1,
                                              textureMode);
                        *(void **)((allocated->field_2F0 + dstOffset) + 0x3C) = texture;
                        if (*(u32 *)((allocated->field_2F0 + dstOffset) + 0x3C) == 0) {
                            ((void (*)(void *))*(void **)((allocated->field_2F0 + dstOffset) + 0x1C))((allocated->field_2F0 + dstOffset));
                            *(u32 *)((allocated->field_2F0 + dstOffset) + 0x2C) = 0;
                        }
                        sActiveStreamVoices += 1;
                        stride = allocated->field_2A4;
                        *(s32 *)((allocated->field_2F0 + dstOffset) + 0x48) =
                            allocated->field_08 -
                            ((stride * 3) / (allocated->field_2A8 * 4));
                        *(s32 *)((allocated->field_2F0 + dstOffset) + 0x40) = 0;
                    }
                }
            }
            if (*(s32 *)((allocated->field_2F0 + dstOffset) + 0x6C) == 0)
                *(s32 *)((allocated->field_2F0 + dstOffset) + 0x6C) = 0x10000;
            if (*(u32 *)((allocated->field_2F0 + dstOffset) + 0x2C) == 0) {
                n = allocated->field_2E8 - 1;
                allocated->field_2E8 = n;
                indices = allocated->field_244;
                memcpy((u8 *)indices + tableOffset,
                       &indices[scanIndex + 1], (n - scanIndex) * 4);
            } else {
                dstOffset += 0x17C;
                tableOffset += 4;
                scanIndex++;
            }
            kept = scanIndex;
        }
        if (allocated->field_2E8 != 0) {
            allocated->field_288 = 1;
            if (*(s32 *)(allocated->field_2F0 + 0x60) == 0) {
                if (lbl_8055DED4 == 0) {
                    lbl_8055DED4 = (s32)createTickObject(-0xD);
                    if (lbl_8055DED4 != 0)
                        releaseTickObject();
                }
                if (lbl_8055DED4 != 0)
                    registerTickListener((void *)(u32)lbl_8055DED4, allocated->field_340,
                                (s32)binkTickCheck, (s32)binkTickRefill);
            }
        }
        if (allocated->field_E8 == 0 && !(arg1 & 0x200000)) {
            while (((s32 (*)(void *))allocated->file4)(
                       &allocated->file0) != 0) {
            }
        }
        }
        
    }
    return (s32 *)allocated;
}

extern signed long BinkMgr_SetStreamsPlaying(void*, signed long);
extern signed long binkGetTimeMs(void);
extern unsigned long multiplyDivide(signed long, signed long, signed long);
extern void binkStartDecodeClock(void*);
extern void decodeBinkStreamFrame(void*, signed long*, signed long*, signed long, signed long*, signed long, unsigned long*, unsigned long, float, signed long);
extern unsigned long decodeCompressedFrameBands(void*, signed long, signed long, signed long*, signed long, signed long, signed long, signed long);
extern void binkTickLock(signed long, void*);
extern void binkTickUnlock(signed long, void*);
extern signed long OSDisableInterrupts(void);
extern void OSRestoreInterrupts(signed long);
extern void* memcpy(void*, const void*, unsigned long);
extern void memset(void*, int, unsigned int);
extern signed long lbl_8055DED4;
#pragma use_lmw_stmw on
signed long fn_801186B8(void* arg0) {
    signed long n;
    unsigned char* list;
    signed long needClose;
    signed long first;
    signed long amount;
    unsigned char* m;
    signed long tmp;
    signed long tmp2;
    signed long curTick;
    m = (unsigned char*)arg0;
    needClose = 0;
    if (m == 0) return 0;
    if (*(unsigned long*)(m + 0x2D4) == *(unsigned long*)(m + 0xC)) return 0;
    if (*(signed long*)(m + 0x2DC) != 0) {
        *(signed long*)(m + 0x2DC) = 0;
        if (*(signed long*)(m + 0x288) != 0) {
            fn_801190B0(m, 0);
            fn_801190B0(m, 1);
        }
        *(signed long*)(m + 0x268) = 0;
        *(signed long*)(m + 0x330) = 0;
        *(signed long*)(m + 0x328) = 0;
    }
    if (*(signed long*)(m + 0xDC) != 0) {
        *(signed long*)(m + 0x268) = 0;
        *(signed long*)(m + 0x330) = 0;
        *(signed long*)(m + 0x328) = 0;
    }
    *(signed long*)(m + 0x2F8) = 0;
    *(signed long*)(m + 0x11C) = 1;
    {
        curTick = binkGetTimeMs();
        n = *(signed long*)(m + 0x2B0);
        *(signed long*)(m + 0x260) = curTick;
        tmp = n - 1;
        *(signed long*)(m + 0x2B0) = tmp;
        if (tmp < 0) *(signed long*)(m + 0x2B0) = *(signed long*)(m + 0x2AC) - 1;
        *(signed long*)(*(signed long*)(m + 0x2B4) + *(signed long*)(m + 0x2B0) * 4) = *(signed long*)(m + 0x260);
        *(signed long*)(*(signed long*)(m + 0x2BC) + *(signed long*)(m + 0x2B0) * 4) = *(signed long*)(m + 0x294);
        *(signed long*)(*(signed long*)(m + 0x2B8) + *(signed long*)(m + 0x2B0) * 4) = *(signed long*)(m + 0x298);
        *(signed long*)(*(signed long*)(m + 0x2C0) + *(signed long*)(m + 0x2B0) * 4) = *(signed long*)(m + 0x29C);
        *(signed long*)(*(signed long*)(m + 0x2C4) + *(signed long*)(m + 0x2B0) * 4) = *(signed long*)(m + 0x124);
        *(signed long*)(*(signed long*)(m + 0x2C8) + *(signed long*)(m + 0x2B0) * 4) = *(signed long*)(m + 0x128);
        *(signed long*)(*(signed long*)(m + 0x2CC) + *(signed long*)(m + 0x2B0) * 4) = *(signed long*)(m + 0x12C);
        if (*(signed long*)(m + 0x25C) == 0) {
            signed long d = multiplyDivide(0x3E8, *(signed long*)(m + 0x2A8), *(signed long*)(m + 0x2A4));
            *(signed long*)(*(signed long*)(m + 0x2B4) + n * 4) = *(signed long*)(m + 0x260) - d;
            *(signed long*)(m + 0x12C) = 0;
            *(signed long*)(m + 0x25C) = *(signed long*)(m + 0x260);
            *(signed long*)(m + 0x128) = 0;
        } else if (*(signed long*)(m + 0x2E8) != 0) {
            fn_80117074(m);
        }
        *(signed long*)(m + 0x274) = *(signed long*)(m + 0x260);
        if (*(signed long*)(m + 0x110) != 0) *(signed long*)(m + 0x1C) = 1;
        if (*(signed long*)(m + 0x1C) != 0) return 1;
        {
            list = *(unsigned char**)(m + 0xE4);
            for (n = 0; n < *(signed long*)(m + 0xD0); n++) {
                signed long found = -1;
                signed long j;
                signed long c = *(signed long*)(m + 0x2E8);
                signed long w = 0;
                unsigned char* p = list + 4;
                first = *(signed long*)list;
                for (j = 0; j < c; j++) {
                    signed long vv = *(signed long*)(*(signed long*)(m + 0x244) + w);
                    if (n == vv) break;
                    w += 4;
                }
                if (j < c) found = j;
                else found = -1;
                if (found != -1 && first != 0) {
                    void* dst = p + 4;
                    
                    if (needClose == 0) { needClose = 1; binkTickLock(lbl_8055DED4, m + 0x340); }
                    amount = *(signed long*)p;
                    while (amount != 0) {
                        signed long spC;
                        signed long sp8;
                        signed long irq;
                        signed long space = *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x28) - *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x40);
                        signed long size;
                        signed long over;
                        signed long rem;
                        ((void (*)(void*, signed long*, signed long*, signed long, signed long*, signed long))decodeBinkStreamFrame)((void*)*(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x3C), &spC, &sp8, (signed long)dst, (signed long*)&dst, *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x40));
                        size = sp8;
                        if ((unsigned long)size > (unsigned long)amount) { size = amount; sp8 = amount; }
                        amount -= size;
                        if ((unsigned long)size > (unsigned long)space) {
                            over = size - space;
                            *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x38) = *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x38) + over;
                            irq = OSDisableInterrupts();
                            *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x40) = *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x40) - over;
                            OSRestoreInterrupts(irq);
                            if ((unsigned long)*(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x38) >= (unsigned long)*(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x30))
                                *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x38) = *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x38) - *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x28);
                        }
                        irq = OSDisableInterrupts();
                        *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x40) = *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x40) + sp8;
                        OSRestoreInterrupts(irq);
                        rem = *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x30) - *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x34);
                        if ((unsigned long)rem < (unsigned long)sp8) {
                            if (rem != 0) {
                                memcpy((void*)*(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x34), (void*)spC, rem);
                                sp8 -= rem;
                                spC += rem;
                            }
                            memcpy((void*)*(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x2C), (void*)spC, sp8);
                            tmp2 = *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x2C); *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x34) = tmp2 + sp8;
                        } else {
                            memcpy((void*)*(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x34), (void*)spC, sp8);
                            *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x34) = *(signed long*)(*(signed long*)(m + 0x2F0) + (found * 0x17C) + 0x34) + sp8;
                        }
                    }
                }
                list = list + 4 + first;
            }
            if (needClose != 0) binkTickUnlock(lbl_8055DED4, m + 0x340);
        }
        {
            signed long t;
            t = binkGetTimeMs();
            if (*(signed long*)(m + 0x28C) != 0 && *(signed long*)(m + 0xB8) != 0) {
                if (*(signed long*)(m + 0x2F4) == 0) memset((void*)(*(signed long*)(m + 0xBC)), 0, *(unsigned long*)(m + 0xC4));
                if (*(signed long*)(m + 0xE8) == 0 && *(signed long*)(m + 0x114) == 0) {
                    unsigned long a = *(unsigned long*)(m + 0xD4);
                    unsigned long use = (a < *(unsigned long*)(m + 0x138)) ? a : *(unsigned long*)(m + 0x138);
                    if (*(unsigned long*)(m + 0x13C) < (unsigned long)(((use * 4) - use) >> 2)) {
                        ((void (*)(void*))*(void**)(m + 0x100))(m + 0xF0);
                    }
                }
                *(signed long*)(m + 0x2E0) = fn_8011FC2C((void*)(*(signed long*)(m + 0xB8)), *(signed long*)(m + 0xBC), *(signed long*)(m + 0xC0), (signed long*)list, *(signed long*)(*(signed long*)(m + 0xEC) + (*(signed long*)(m + 0xC) - 1) * 4) & 1, (signed long)(m + 0x300), *(signed long*)(m + 0x20), *(signed long*)(m + 0x24));
            }
            if (*(signed long*)(m + 0x2E8) != 0) fn_80117074(m);
            tmp2 = *(signed long*)(m + 0x258);
            *(signed long*)(m + 0xB4) = -1;
            *(signed long*)(m + 0x258) = tmp2 + 1;
            binkStartDecodeClock(m);
            {
                signed long t2;
                signed long c;
                t2 = binkGetTimeMs();
                c = *(signed long*)(m + 0xC);
                *(signed long*)(m + 0x264) = t2;
                *(signed long*)(m + 0x298) = *(signed long*)(m + 0x298) + (t - *(signed long*)(m + 0x260));
                *(signed long*)(m + 0x294) = *(signed long*)(m + 0x294) + (t2 - t);
                *(signed long*)(m + 0x2D4) = c;
                *(signed long*)(m + 0x10) = c;
                *(signed long*)(m + 0x11C) = 0;
            }
        }
    }
    return 0;
}
#pragma use_lmw_stmw on
#undef lbl_8041D608

/* Accumulate an elapsed-time interval for an object: when a start tick at +0x264
 * is set, add (endTick - startTick) to the running total at +0x29c and clear the start. */
/* Add (endTick - startTick) to the object's play-time total at +0x29c when its start tick at +0x264 is set, then clear the start. */ void binkAddPlayTime(void *object, s32 endTick) {
    s32 startTick = *(s32 *)((u8 *)object + 0x264);
    if (startTick != 0) {
        s32 accumulated = *(s32 *)((u8 *)object + 0x29c);
        *(s32 *)((u8 *)object + 0x29c) = accumulated + (endTick - startTick);
        *(s32 *)((u8 *)object + 0x264) = 0;
    }
}

extern s32 BinkMgr_SetStreamsPlaying(void*, s32);
#pragma push
#pragma opt_loop_invariants off
#pragma opt_common_subs off
/* Advance a Bink movie by one frame, on the player's 20 ms tick.
 *
 * Each sound stream that asked to be flushed (stream +0x5C) is cleared, and one
 * whose start frame (stream +0x48) the movie has already passed forces a
 * resync: the movie's streams are paused, the decoder is pumped through the
 * file interface's fill hook until its buffered frames (bink +0x13C) reach
 * 29/32ths of a full buffer (bink +0x138), the decode timing is cleared and the
 * streams are unpaused again - all with the shared Bink tick locked so the
 * tick's own callback cannot run.  The sound buffers are then refilled, this
 * frame's decode time is folded into the running total and the movie is sent to
 * its next frame, wrapping back to the first at the end.  bink +0x11C is the
 * guard that keeps the tick callback out while this runs. */
/* Advance a Bink movie one frame on the 20 ms tick: clear pending stream flushes, resync streams that started too late, refill audio buffers, fold in elapsed decode time, and step to the next frame (wrapping at the end), with the shared tick lock held. */ void BinkMgr_AdvanceFrame(void* bink) {
    s32 value;
    s32 var_r4;
    s32 entryOff;
    u32 bufferedFrames;
    u32 frameOrTarget;
    s32 needsResync;
    u32 index;
    void* stream;
    volatile s32 *inCallback;
    volatile u32 *streamCount;

    inCallback = (volatile s32 *)((u8*)bink + 0x11C);
    streamCount = (volatile u32 *)((u8*)bink + 0x2E8);
    needsResync = 0;
    if (bink != 0) {
        *inCallback = 1;
        value = 0;
        *(s32*)((u8*)bink + 0x2F8) = value;
        *inCallback = value;
        index = 0;
        entryOff = 0;
        while (index < *streamCount) {
            stream = (u8*)*(void**)((u8*)bink + 0x2F0) + entryOff;
            if (*(s32*)((u8*)stream + 0x5C) != 0) {   /* the stream wants a flush */
                *(s32*)((u8*)stream + 0x5C) = 0;
                frameOrTarget = *(u32*)((u8*)bink + 0x0C);   /* the movie's frame */
                if (frameOrTarget > 1) {
                    stream = (u8*)*(void**)((u8*)bink + 0x2F0) + entryOff;
                    if ((s32)frameOrTarget <= *(s32*)((u8*)stream + 0x48))
                        needsResync = 1;                      /* it starts at/after us */
                }
            }
            entryOff += 0x17C;
            index += 1;
        }
        if (needsResync != 0) {
            value = *(s32*)((u8*)bink + 0x2EC);
            *(s32*)((u8*)bink + 0x2EC) = value + 1;    /* resyncs done so far */
            binkTickLock(lbl_8055DED4, (u8*)bink + 0x340);   /* lock the Bink tick */
            BinkMgr_SetStreamsPlaying(bink, 0);                          /* pause its streams */
            for (;;) {
                frameOrTarget = *(u32*)((u8*)bink + 0x138);
                bufferedFrames = *(u32*)((u8*)bink + 0x13C);
                frameOrTarget = (frameOrTarget * 0x1D) >> 5; /* 29/32ths of a buffer */
                if (bufferedFrames < frameOrTarget) {
                    /* not enough decoded yet: ask the file interface for more */
                    bufferedFrames = ((s32 (*)(void*))(*(void**)((u8*)bink + 0x100)))((u8*)bink + 0xF0);
                    if (bufferedFrames != 0) continue;
                }
                *(s32*)((u8*)bink + 0x268) = 0;        /* decode timing, restarts */
                *(s32*)((u8*)bink + 0x328) = 0;
                *(s32*)((u8*)bink + 0x330) = 0;
                BinkMgr_SetStreamsPlaying(bink, 1);                      /* streams running again */
                binkTickUnlock(lbl_8055DED4, (u8*)bink + 0x340);
                break;
            }
        }
        *inCallback = 1;
        if (*(s32*)((u8*)bink + 0x2E8) != 0)
            BinkMgr_RefillStreams(bink);              /* refill every stream's output buffer */
        binkAddPlayTime(bink, binkGetTimeMs());   /* fold this frame's time into the total */
        bufferedFrames = *(u32*)((u8*)bink + 0x0C);
        BinkMgr_SeekToFrame(bink, (bufferedFrames < *(u32*)((u8*)bink + 0x08)) ? (s32)(bufferedFrames + 1) : 1);
        *inCallback = 0;
    }
}
#pragma pop
/* --- RAD Bink movie player (this unit is the Bink library itself) -------- */

/* The file interface a movie reads through; fn_8011770C (BinkOpen) installs
 * the hooks and every slot is then called through a cast. */
typedef struct BinkFile {
    /* +0x00 */ void *hooks[5];
} BinkFile;

/* A listener on the shared Bink tick: registerTickListener links it into the tick's
 * list at tick+0x30, unregisterTickListener unlinks it. */
typedef struct BinkTickNode {
    /* +0x00 */ struct BinkTickNode *next;
    /* +0x04 */ u8 pad04[0x8];
    /* +0x0C */ s32 registered;
    /* +0x10 */ s32 unknown_10;
    /* +0x14 */ s32 (*Check)(s32 node, s32 time);
    /* +0x18 */ void (*Tick)(s32 node, s32 time);
} BinkTickNode;

/* One frame of a movie in Bink.frames[]; 0x17C bytes each. */
typedef struct BinkFrame {
    /* +0x00 */ u8 pad00[0x14];
    /* +0x14 */ void (*SetPaused)(struct BinkFrame *frame, s32 paused);
    /* +0x18 */ u8 pad18[0x4];
    /* +0x1C */ void (*Close)(struct BinkFrame *frame);
    /* +0x20 */ u8 pad20[0x8];
    /* +0x28 */ s32 dataSize;
    /* +0x2C */ void *data;
    /* +0x30 */ u8 pad30[0xC];
    /* +0x3C */ void *texture;
} BinkFrame;

/* The movie object fn_8011770C (BinkOpen) returns; 0x388 bytes. */
typedef struct Bink {
    /* +0x00 */ u8 pad00[0xC];
    /* +0x0C */ s32 frame;                /* frame the movie is showing */
    /* +0x10 */ u8 pad10[0x10];
    /* +0x20 */ u32 flags;
    /* +0x24 */ u8 pad24[0xC4];
    /* +0xE8 */ void *fileBuffer;
    /* +0xEC */ u8 padEC[0x4];
    /* +0xF0 */ BinkFile file;
    /* +0x104 */ s32 (*fileClose)(void *file);
    /* +0x108 */ u8 pad108[0xEC];
    /* +0x1F4 */ BinkTickNode localNode;
    /* +0x210 */ u8 pad210[0x24];
    /* +0x234 */ void *fileData;
    /* +0x238 */ u8 pad238[0x3C];
    /* +0x274 */ s32 frameIntervalStart;      /* tick interval tracking starts at */
    /* +0x278 */ u32 longestFrameTicks;       /* longest frame interval seen */
    /* +0x27C */ s32 longestFrameTicksAt;     /* frame that interval belonged to */
    /* +0x280 */ u32 secondLongestFrameTicks;
    /* +0x284 */ s32 secondLongestFrameTicksAt;
    /* +0x288 */ u8 pad288[0x60];
    /* +0x2E8 */ u32 frameCount;
    /* +0x2EC */ u8 pad2EC[0x4];
    /* +0x2F0 */ BinkFrame *frames;
    /* +0x2F4 */ u8 pad2F4[0x4C];
    /* +0x340 */ BinkTickNode tickNode;
    /* +0x35C */ u8 pad35C[0x28];
    /* +0x384 */ void *textureLayout;
} Bink;

extern s32 binkChangePause(void*, s32);
extern s32 binkUnregisterTickListeners(s32, s32, s32, s32, s32);
extern void binkFreeFrameTexture();
void fn_80118DC0(Bink *bink) {
    s32 offset;
    s32 i;
    s32 tick;
    s32 status;
    register s32 zero = 0;
    s32 localNode;

    /* BinkClose: shut a movie down. */
    if (bink == 0) return;
    binkChangePause(bink, 1); /* BinkChangePause(bink, TRUE) */
    localNode = (s32)&bink->localNode;
    if (bink->frameCount != zero)
        tick = *(s32*)&lbl_8055DED4; /* the shared Bink tick object */
    else
        tick = 0;
    /* Unlink both tick nodes; bit 1 is set when the shared tick, having no
     * listener left, cancelled its alarm and freed itself. */
    status = binkUnregisterTickListeners(zero, localNode, tick, (s32)&bink->tickNode, 1);
    switch (status) {
    case 2:
        goto status2;
    case 3:
        goto status3;
    default:
        break;
    }
    goto status_done;
status2:
    lbl_8055DED4 = 0;
    goto status_done;
status3:
    lbl_8055DED4 = 0;
status_done:
    i = 0;
    offset = 0;
    while ((u32)i < bink->frameCount) {
        BinkFrame *frame = (BinkFrame *)((u8 *)bink->frames + offset);
        frame->Close(frame);
        /* the calls above may move the frame list: walk it from the top again */
        binkFreeFrameTexture(((BinkFrame *)((u8 *)bink->frames + offset))->texture);
        {
            void *data = ((BinkFrame *)((u8 *)bink->frames + offset))->data;
            if (data != 0) axfxFreeBlock(data);
        }
        offset += 0x17C;
        i += 1;
    }
    {
        void *fileBuffer = bink->fileBuffer;
        if (fileBuffer != 0) {
            if ((bink->flags & 0x04000000) == 0) /* not opened from memory */
                axfxFreeBlock(fileBuffer);
        } else {
            bink->fileClose(&bink->file);
            axfxFreeBlock(bink->fileData);
        }
    }
    {
        void *textureLayout = bink->textureLayout;
        if (textureLayout != 0) axfxFreeBlock(textureLayout);
    }
    memset(bink, zero, sizeof(Bink));
    axfxFreeBlock(bink);
}

/* Track how long a movie frame took: when a frame interval is open, take the
 * elapsed ticks, close the interval and keep the two longest intervals seen
 * together with the frame each one ended on. */
void binkTrackFrameInterval(Bink *bink, s32 endTick) {
    s32 intervalStart = bink->frameIntervalStart;
    if (intervalStart != 0) {
        u32 longest = bink->longestFrameTicks;
        u32 elapsed = endTick - intervalStart;
        bink->frameIntervalStart = 0;
        if (elapsed > longest) {
            bink->secondLongestFrameTicks = longest;
            bink->secondLongestFrameTicksAt = bink->longestFrameTicksAt;
            bink->longestFrameTicks = elapsed;
            bink->longestFrameTicksAt = bink->frame;
        } else if (elapsed > bink->secondLongestFrameTicks) {
            bink->secondLongestFrameTicks = elapsed;
            bink->secondLongestFrameTicksAt = bink->frame;
        }
    }
}

/* BinkChangePause: set a movie's paused state. Pausing stores how long the
 * movie played since its clock was anchored, resuming re-anchors the clock so
 * the paused span is skipped, and every frame is told the new state. */
s32 binkChangePause(void *bink, s32 paused) {
    struct Movie {
        char pad0[0xDC];
        s32 paused;
        char pad1[0x268 - 0xE0];
        s32 timeBase;
        char pad2[0x2E8 - 0x26C];
        s32 frameCount;
        char pad3[0x2F0 - 0x2EC];
        void *frames;
        char pad4[0x330 - 0x2F4];
        s32 savedElapsed;
        char pad5[0x340 - 0x334];
        BinkTickNode tickNode;
    } *movie = (struct Movie *)bink;
    s32 stamp;
    s32 now;
    s32 frameOffset;
    u32 frameIndex;
    s32 resuming;

    resuming = 0;
    if (bink == 0) {
        return 0;
    }

    now = binkGetTimeMs();
    binkAddPlayTime(bink, now);
    binkTrackFrameInterval(bink, now);

    if (paused == 0) {
        if (movie->paused != 0) {
            resuming = 1;
        }
    } else if (movie->paused == 0) {
        stamp = movie->timeBase;
        if (stamp != 0) {
            movie->savedElapsed = now - stamp;
        } else {
            movie->savedElapsed = 0;
        }
    }

    movie->paused = paused;
    binkTickLock(lbl_8055DED4, &movie->tickNode);

    frameIndex = 0;
    frameOffset = 0;
    while (frameIndex < (u32)movie->frameCount) {
        BinkFrame *frame = (BinkFrame *)((u8 *)movie->frames + frameOffset);
        frame->SetPaused(frame, paused);
        frameOffset += 0x17C;
        frameIndex++;
    }

    binkTickUnlock(lbl_8055DED4, &movie->tickNode);
    if (*(s32 *)((u8 *)bink + 0x258) != 0 &&
        movie->frameCount != 0) {
        BinkMgr_RefillStreams(bink);
    }

    if (resuming != 0) {
        stamp = binkGetTimeMs();
        movie->timeBase = stamp - movie->savedElapsed;
    }

    return movie->paused;
}

#pragma push
#pragma opt_loop_invariants off
/* Start (start != 0) or stop every StreamPlayer of a movie and report whether
 * any of them ended up playing.  Each player's setPlay callback (+0x18 of the
 * 0x17C-byte entry in the movie's player table, setStreamPlay) takes the flag
 * and returns the player's new `playing` state.  The movie keeps a "a stream
 * is playing" flag: when a stream stops while that flag is up its source ring
 * is rewound to its start (cursor +0x34 and read cursor +0x38 back to +0x2C,
 * free-byte counter +0x40 cleared) and drained by drainStreamPlayer -- skipped on
 * the movie's first frame when the last tick did not end there -- and when one
 * starts while the flag is down the movie's timing is restarted (timeBase,
 * +0x328 and savedElapsed).  The pass runs under the shared Bink tick lock,
 * taken on the first player that has a callback and released at the end. */
s32 BinkMgr_SetStreamsPlaying(void *mgr, s32 start) {
    /* The movie object's fields this touches (see Bink). */
    #define MOVIE_FRAME        (*(u32 *)((u8 *)mgr + 0x0C))  /* frame being shown */
    #define MOVIE_TIME_BASE    (*(s32 *)((u8 *)mgr + 0x268)) /* tick play started on */
    #define MOVIE_STREAMS_ON   (*(s32 *)((u8 *)mgr + 0x288)) /* a stream is playing */
    #define MOVIE_TICK_FRAME   (*(u32 *)((u8 *)mgr + 0x2D4)) /* frame at the last tick */
    #define MOVIE_PLAYER_COUNT (*(u32 *)((u8 *)mgr + 0x2E8))
    #define MOVIE_PLAYERS      (*(u8 **)((u8 *)mgr + 0x2F0)) /* 0x17C-byte StreamPlayers */
    #define MOVIE_TIMING_328   (*(s32 *)((u8 *)mgr + 0x328))
    #define MOVIE_SAVED_MS     (*(s32 *)((u8 *)mgr + 0x330)) /* elapsed before a pause */
    #define PLAYER_AT(i)       (MOVIE_PLAYERS + (i))         /* player at byte i */
    #define PLAYER_SETPLAY(i)  (*(s32 *)(PLAYER_AT(i) + 0x18)) /* setStreamPlay */

    s32 playerOffset;
    s32 anyPlaying;
    s32 lockHeld;
    u32 frame;
    s32 playing;
    u32 playerIndex;
    s32 zero;
    s32 one;

    anyPlaying = 0;
    if (mgr != 0) {
        lockHeld = 0;
        playerIndex = 0;
        playerOffset = 0;
        zero = 0;
        one = 1;
        goto loop_check;
    loop_body:
        if (PLAYER_SETPLAY(playerOffset) != 0) {
            if (lockHeld == 0) {
                lockHeld = 1;
                binkTickLock(lbl_8055DED4,
                    (void *)((s32)mgr + 0x340));
            }
            playing = (*(s32 (**)(void *, s32))(
                PLAYER_AT(playerOffset) + 0x18))(
                    PLAYER_AT(playerOffset),
                    start ? 1 : 0);
            if (playing) {
                anyPlaying = 1;
            }
            if (playing == 0 && MOVIE_STREAMS_ON != 0) {
                /* the stream went idle: rewind its source ring */
                *(s32 *)(PLAYER_AT(playerOffset) + 0x34) =
                    *(s32 *)(PLAYER_AT(playerOffset) + 0x2C);
                *(s32 *)(PLAYER_AT(playerOffset) + 0x38) =
                    *(s32 *)(PLAYER_AT(playerOffset) + 0x2C);
                *(s32 *)(PLAYER_AT(playerOffset) + 0x40) =
                    zero;
                frame = MOVIE_FRAME;
                if (frame == 1 &&
                    MOVIE_TICK_FRAME != frame) {
                    /* first frame of a seeked movie: nothing to drain */
                } else {
                    drainStreamPlayer(PLAYER_AT(playerOffset));
                }
                MOVIE_STREAMS_ON = zero;
            } else if (playing != 0 &&
                       MOVIE_STREAMS_ON == 0) {
                /* the first stream to start: restart the movie's timing */
                MOVIE_STREAMS_ON = one;
                MOVIE_TIME_BASE = zero;
                MOVIE_TIMING_328 = zero;
                MOVIE_SAVED_MS = zero;
            }
        }
        playerOffset += 0x17C;
        playerIndex++;
    loop_check:
        if (playerIndex < MOVIE_PLAYER_COUNT) {
            goto loop_body;
        }
        if (lockHeld != 0) {
            binkTickUnlock(lbl_8055DED4, (u8 *)mgr + 0x340);
        }
    }
    return anyPlaying;
    #undef MOVIE_FRAME
    #undef MOVIE_TIME_BASE
    #undef MOVIE_STREAMS_ON
    #undef MOVIE_TICK_FRAME
    #undef MOVIE_PLAYER_COUNT
    #undef MOVIE_PLAYERS
    #undef MOVIE_TIMING_328
    #undef MOVIE_SAVED_MS
    #undef PLAYER_AT
    #undef PLAYER_SETPLAY
}
#pragma pop
/* Tail-call thunk installing the caller-provided AXFX memory alloc/free hooks via axfxSetMemoryHooks (initSimpleHeap passes simpleHeapAlloc/simpleHeapFree). */ void installAxfxMemoryHooks(void) {
    /* Tail-call thunk: install the AXFX memory alloc/free hooks passed by the caller. */
    axfxSetMemoryHooks();
}

/* Initializes the object's 0x30-byte parameter/state block at +0x14C: clears it,
 * stores arg2/arg3 as 16-bit values at +0x14C/+0x150, sets +0x1AC/+0x1AE and
 * mode/state at +0x144 to 3, and sets flags 0x212 in the bitfield at +0x1C. */
/* Initialize a sub-object's 0x30-byte mix parameter block at +0x14C: clear it, store mixValue0/mixValue1 as 16-bit values at +0x14C/+0x150, store presetId at +0x1AC (with +0x1AE cleared), set mode/state at +0x144 to 3, and set flags 0x212 in the bitfield at +0x1C. */ void applyMixParams(void *object, s16 presetId, s16 mixValue0, s16 mixValue1) {
    void *stateBlock = (u8*)object + 0x14C;
    memset(stateBlock, 0, 0x30);
    *(s16*)stateBlock = mixValue0;
    *(s16*)((u8*)stateBlock + 4) = mixValue1;
    *(s16*)((u8*)object + 0x1AC) = presetId;
    *(s16*)((u8*)object + 0x1AE) = 0;
    *(s32*)((u8*)object + 0x144) = 3;
    *(s32*)((u8*)object + 0x1C) |= 0x212;
}

#pragma push
#pragma scheduling invalid_target
void applyVoiceMix(void *player, f32 volume) {
    /* Apply configured output parameters to the primary and secondary sub-objects, if present. */
    void *object = player;
    void *sub = *(void **)((u8 *)object + 0x7C);

    if (sub != 0) {
        s32 mode = *(s32 *)((u8 *)object + 0x78);
        ((void (*)(void *, s32, s32, s32))applyMixParams)(
            sub,
            *(s32 *)((u8 *)object + 0xA4),
            *(s32 *)((u8 *)object + 0xA8),
            (mode == 1) ? *(s32 *)((u8 *)object + 0xAC) : 0);
    }

    sub = *(void **)((u8 *)object + 0x80);
    if (sub != 0) {
        ((void (*)(void *, s32, s32, s32))applyMixParams)(
            sub,
            *(s32 *)((u8 *)object + 0xA4),
            0,
            *(s32 *)((u8 *)object + 0xAC));
    }
}
#pragma pop
/* Clear `count` bytes starting at `offset` in a ring buffer, flushing the data
 * cache after each memset.  If +4 is set the buffer is split into two channel
 * halves (+8, +0xC), so offsets and sizes are halved; a range that runs past
 * the buffer size (+0x18) is clamped and the remainder is cleared from 0. */
/* Zero a byte range of a stream's PCM ring buffer and flush it from the data cache; when the pair has a right voice (stereo) the two channel buffers are cleared in halves, and a range past the ring end wraps back to its start. */ s32 clearVoicePcmRange(void *voices, s32 byteOffset, s32 byteCount) {
    s32 clearLen;
    s32 halfLen;
    u32 ringSize;
    clearLen = byteCount;
    ringSize = *(u32 *)((u8 *)voices + 0x18);
    if ((u32)(byteCount + byteOffset) > ringSize) clearLen = (s32)(ringSize - (u32)byteOffset);
    if (*(s32 *)((u8 *)voices + 4) != 0) {
        byteOffset = (s32)((u32)byteOffset >> 1);
        halfLen = (s32)((u32)clearLen >> 1);
        memset((u8 *)*(void **)((u8 *)voices + 8) + byteOffset, 0, (u32)halfLen);
        DCFlushRange((u8 *)*(void **)((u8 *)voices + 8) + byteOffset, (u32)halfLen);
        memset((u8 *)*(void **)((u8 *)voices + 0xC) + byteOffset, 0, (u32)halfLen);
        DCFlushRange((u8 *)*(void **)((u8 *)voices + 0xC) + byteOffset, (u32)halfLen);
        if ((u32)clearLen < (u32)byteCount) {
            clearLen = (s32)((u32)(byteCount - clearLen) >> 1);
            memset(*(void **)((u8 *)voices + 8), 0, (u32)clearLen);
            DCFlushRange(*(void **)((u8 *)voices + 8), (u32)clearLen);
            memset(*(void **)((u8 *)voices + 0xC), 0, (u32)clearLen);
            DCFlushRange(*(void **)((u8 *)voices + 0xC), (u32)clearLen);
        }
    } else {
        memset((u8 *)*(void **)((u8 *)voices + 8) + byteOffset, 0, (u32)clearLen);
        DCFlushRange((u8 *)*(void **)((u8 *)voices + 8) + byteOffset, (u32)clearLen);
        if ((u32)clearLen < (u32)byteCount) {
            clearLen = byteCount - clearLen;
            memset(*(void **)((u8 *)voices + 8), 0, (u32)clearLen);
            DCFlushRange(*(void **)((u8 *)voices + 8), (u32)clearLen);
        }
    }
}
extern void AXSetVoiceState(void *, s32);
/* Apply one AX voice state to both voices of a StreamPlayer's voice pair (the
 * handles at +0x00 and +0x04), skipping any voice that is not open. */
void setVoicePairState(void *voices, s32 state) {
    void *leftVoice;
    void *rightVoice;
    leftVoice = *(void **)voices;
    if (leftVoice != 0) {
        AXSetVoiceState(leftVoice, state);
    }
    if ((rightVoice = *(void **)((u8 *)voices + 4)) != 0) {
        AXSetVoiceState(rightVoice, state);
    }
}

/* Resume a StreamPlayer's voice pair: set both AX voices to state 1 and clear the paused flag at +0x38. */ void resumeVoicePair(void *streamPlayer) {
#define SetVoicePairState setVoicePairState
    /* Start the voice pair: set both AX voices to state 1 (running) and clear
     * the owning StreamPlayer's paused flag (+0x38 into the voice block). */
    SetVoicePairState(streamPlayer, 1);
    *(s32 *)((u8 *)streamPlayer + 0x38) = 0;
#undef SetVoicePairState
}

/* Combines the voice's split 16-bit read position (+0x1BC high, +0x1BE low)
   into one 32-bit sample offset. */
/* Combines the voice's split 16-bit read position (+0x1BC high, +0x1BE low) into one 32-bit sample offset. */ s32 getVoiceReadPosition(void *voice) {
    return *(u16 *)((u8 *)voice + 0x1BE) + (*(u16 *)((u8 *)voice + 0x1BC) << 16);
}

s32 getVoicePairReadPos(void *voiceState) {
    /* Sample the voice read position until two samples are within 0x400, then derive the adjusted byte offset. */
    s32 sampleA;
    s32 offset;
    s32 sampleC;
    do {
        sampleA = getVoiceReadPosition(*(void **)voiceState);
        getVoiceReadPosition(*(void **)voiceState);
        sampleC = getVoiceReadPosition(*(void **)voiceState);
    } while ((u32)(sampleC - sampleA) >= 0x400);
    offset = sampleC * 2 - *(s32 *)((u8 *)voiceState + 0x10);
    if (*(s32 *)((u8 *)voiceState + 4) != 0)
        offset *= 2;
    return offset;
}

/* Start the voice pair and record the initial read position/time in its owning
 * StreamPlayer (voices is &StreamPlayer.voices; +0x34/+0x38/+0x48/+0x50 alias
 * the player's looping, paused, readPos and readPosTime). */
/* Start the voice pair and record its initial read position/time in the owning StreamPlayer. */ void startVoicePair(void *voices) {
    *(s32 *)((u8 *)voices + 0x34) = 1;
    resumeVoicePair(voices);
    *(s32 *)((u8 *)voices + 0x48) = getVoicePairReadPos(voices);
    *(s32 *)((u8 *)voices + 0x50) = binkGetTimeMs();
}

/* Pause a StreamPlayer's voice pair: set both AX voices to state 0 and set the paused flag at +0x38. */ void pauseVoicePair(void *streamPlayer) {
#define SetVoicePairState setVoicePairState
    /* Stop the voice pair: set both AX voices to state 0 (stopped) and set the
     * owning StreamPlayer's paused flag (+0x38 into the voice block). */
    SetVoicePairState(streamPlayer, 0);
    *(s32 *)((u8 *)streamPlayer + 0x38) = 1;
#undef SetVoicePairState
}

/* Feeds decoded PCM into the stream voices' ring buffers while there is room, then advances the cursors and restarts the voices when the stream drains. */ void feedStreamVoices(void *stream) {
    /* Feed the stream voices: while the ring has more than the fill threshold
     * free, copy the remaining decoded source bytes into the ring (deinterleave
     * stereo 16-bit samples into the two channel buffers, or plain bytes for
     * mono), flush the caches and advance the source cursor, ring position and
     * counters under interrupts; restart the voices once the stream drains. */
    #define SRC_BEGIN  (*(u8 **)(player + 0x2C))          /* decoded-source wrap pointer */
    #define SRC_END    (*(u8 **)(player + 0x30))          /* decoded-source end */
    #define SRC_CURSOR (*(u8 **)(player + 0x38))          /* decoded-source read cursor */
    #define BYTES_FREE (*(u32 *)(player + 0x40))          /* free bytes in the voice ring */
    #define LOW_WATER  (*(u32 *)(player + 0x54))          /* stop feeding at/below this */
    #define CHANNELS   (*(s32 *)(player + 0x78))          /* 1 = mono, 2 = stereo */
    #define LEFT_BUF   (*(u8 **)(player + 0x84))          /* left / mono ring buffer */
    #define RIGHT_BUF  (*(u8 **)(player + 0x88))          /* right ring buffer */
    #define RING_BYTES (*(u32 *)(player + 0x94))          /* ring capacity in bytes */
    #define LOOPING    (*(s32 *)(player + 0xB0))
    #define PAUSED     (*(s32 *)(player + 0xB4))
    #define WRITE_POS       (*(u32 *)(player + 0xB8))
    #define WRITE_POS_RELOAD (*(volatile u32 *)(player + 0xB8))
    #define TO_PLAY    (*(u32 *)(player + 0xBC))          /* bytes still to be played */

    u8 *player = (u8 *)stream;
    u32 freeBytes = BYTES_FREE;
    u8 *src;
    u32 count, pos, ringBytes, irq;

    if (freeBytes > LOW_WATER) {
        count = TO_PLAY;
        if (count > freeBytes) count = freeBytes;
        pos = WRITE_POS;
        ringBytes = RING_BYTES;
        if (count + pos > ringBytes) count = ringBytes - pos;
        src = SRC_CURSOR;
        if (src + count > SRC_END) count = SRC_END - src;
        if (CHANNELS != 1) {
            u32 p = WRITE_POS_RELOAD;
            u16 *left = (u16 *)(LEFT_BUF + (p >> 1));
            u16 *r, *right;
            u16 *l = left;
            u32 i;
            right = (u16 *)(RIGHT_BUF + (p >> 1));
            r = right;
            for (i = count >> 2; i != 0; --i) {
                *l++ = *(u16 *)src; src += 2;
                *r++ = *(u16 *)src; src += 2;
            }
            DCFlushRange(left, (l - left) * 2);
            DCFlushRange(right, (r - right) * 2);
        } else {
            u8 *dst = LEFT_BUF + pos;
            memcpy(dst, src, count);
            DCFlushRange(dst, count);
            src += count & ~1;
        }
        irq = OSDisableInterrupts();
        BYTES_FREE -= count;
        OSRestoreInterrupts(irq);
        if (src >= SRC_END) src = SRC_BEGIN;
        SRC_CURSOR = src;
        pos = WRITE_POS + count;
        ringBytes = RING_BYTES;
        WRITE_POS = pos;
        if (pos >= ringBytes) WRITE_POS = pos - ringBytes;
        count = TO_PLAY - count;
        TO_PLAY = count;
        if (LOOPING == 0 && count == 0 && PAUSED == 0)
            startVoicePair(player + 0x7c);
    }
    #undef SRC_BEGIN
    #undef SRC_END
    #undef SRC_CURSOR
    #undef BYTES_FREE
    #undef LOW_WATER
    #undef CHANNELS
    #undef LEFT_BUF
    #undef RIGHT_BUF
    #undef RING_BYTES
    #undef LOOPING
    #undef PAUSED
    #undef WRITE_POS
    #undef WRITE_POS_RELOAD
    #undef TO_PLAY
}

/* The pair of AX voices a stream is played through, plus the PCM ring buffers
   they read. setVoicePairState sets both voices' AX state, clearVoicePcmRange clears a range
   of the buffers and applyVoiceSampleRange re-applies their sample-range parameters.
   The start/stop helpers (resumeVoicePair, startVoicePair, pauseVoicePair) reach further
   into this block, to +0x34, +0x38, +0x48 and +0x50: those are the owning
   StreamPlayer's looping, paused, readPos and readPosTime, which the player
   fields below alias. */
typedef struct VoicePair {
    s32 voice0;   /* 0x00 AX voice handle, left or mono */
    s32 voice1;   /* 0x04 AX voice handle, right */
    void *buf0;   /* 0x08 PCM buffer the voices read, left or mono */
    void *buf1;   /* 0x0C PCM buffer, right */
    char pad_10[8];
    s32 length;   /* 0x18 ring size in bytes */
} VoicePair;

/* Streaming PCM player: fn_80119DD0 opens it and installs the callbacks below,
   feedStreamVoices copies decoded samples into the voice buffers as a ring of
   voices.length bytes, and bytesToPlay counts what is left to hand over. */
typedef struct StreamPlayer {
    void *tick;         /* 0x00 updateStreamPlayer, called every frame while playing */
    void *field_04;     /* 0x04 */
    void *field_08;     /* 0x08 */
    void *setVolume;    /* 0x0C setStreamVolume */
    void *setPan;       /* 0x10 setStreamPan */
    void *setPause;     /* 0x14 setStreamPause */
    void *setPlay;      /* 0x18 setStreamPlay */
    void *release;      /* 0x1C releaseStreamPlayer */
    /* 0x20..0x5B: decoded-source ring (start 0x2C, end 0x30, read cursor 0x38),
     * free-byte counter at 0x40, 16->8-bit sample flag at 0x44 and fill
     * thresholds at 0x48/0x54/0x58 (see STREAM_AT above).  feedStreamVoices feeds
     * the voice ring from this source ring while free bytes exceed 0x54. */
    char pad_20[0x3C];
    s32 resynced;       /* 0x5C the ring ran dry and was skipped over with silence */
    char pad_60[4];
    s32 playing;        /* 0x64 */
    char pad_68[8];
    s32 sampleRate;     /* 0x70 */
    s32 field_74;       /* 0x74 */
    s32 channels;       /* 0x78 1 = mono, 2 = stereo */
    VoicePair voices;   /* 0x7C */
    s32 channelBytes;   /* 0x98 one channel's share of the ring */
    s32 blockBytes;     /* 0x9C 50 ms of audio, rounded up to 256 bytes */
    s32 field_A0;       /* 0xA0 sample rate again */
    s32 volume;         /* 0xA4 */
    s32 pan0;           /* 0xA8 */
    s32 pan1;           /* 0xAC */
    s32 looping;        /* 0xB0 keep the voices running when the buffer runs dry */
    s32 paused;         /* 0xB4 */
    s32 writePos;       /* 0xB8 where the next decoded byte goes in the ring */
    s32 bytesToPlay;    /* 0xBC bytes still to play before the stream ends */
    s32 preFill;        /* 0xC0 bytesToPlay to arm the ring with on start */
    s32 readPos;        /* 0xC4 voices' read position, as last sampled */
    s32 resyncLimit;    /* 0xC8 90% of the ring: this much free skips ahead */
    s32 readPosTime;    /* 0xCC ms at which readPos was last sampled */
    s32 resyncInterval; /* 0xD0 ms between two silence-filling resyncs */
} StreamPlayer;

/* Keep the stream's PCM ring ahead of the AX voices: re-sample how far they
 * have read, and while the ring has room either hand them the next block of
 * decoded samples (feedStreamVoices) or, once they are so far ahead that the
 * decoder can never catch up, skip writePos forward over silence and mark the
 * player as resynced.  Always returns 0. */
/* Keep the stream's PCM ring ahead of the AX voices: re-sample how far they have read, then either hand over the next decoded block (feedStreamVoices) or skip writePos forward over silence and mark the player resynced when the ring is hopelessly behind. */ s32 updateStreamPlayer(void *arg0) {
    StreamPlayer *player = (StreamPlayer *)arg0;
    s32 now;
    s32 sinceSample;
    u32 readPos, writePos, ringSize, freeBytes, block;
    if (player->paused != 0 || player->playing == 0) {
        return 0;
    }
    if (player->looping == 0) {
        ((void (*)(void))feedStreamVoices)();
        return 0;
    }
    readPos = player->readPos;
    if ((u32)(binkGetTimeMs() - player->readPosTime) > 0xC) {
    resample:
        readPos = getVoicePairReadPos(&player->voices);
        now = binkGetTimeMs();
        sinceSample = now - player->readPosTime;
        player->readPos = readPos;
        if ((u32)sinceSample < (u32)player->resyncInterval) {
            goto stamp;
        }
        player->readPosTime = now;
        goto skipAhead;
    stamp:
        player->readPosTime = now;
    }
    writePos = player->writePos;
    if (readPos < writePos) {
        freeBytes = readPos + player->voices.length - writePos;
    } else {
        freeBytes = readPos - writePos;
    }
    /* what fits before the read position, keeping a 1 kB safety margin */
    block = (freeBytes < 0x400) ? 0 : ((freeBytes - 0x400) & 0xFFFFFFFC);
    if (block >= (u32)player->blockBytes) {
        goto enough;
    }
    if (player->bytesToPlay == 0) {
        goto done;
    }
    if (block == 0) {
        goto done;
    }
enough:
    if (block < (u32)player->resyncLimit) {
        goto handOver;
    }
skipAhead:
    player->resynced = 1;
    clearVoicePcmRange(&player->voices, player->writePos, player->blockBytes * 2);
    ringSize = player->voices.length;
    writePos = player->writePos + player->blockBytes * 2;
    player->writePos = writePos;
    if (writePos >= ringSize) {
        player->writePos = writePos - ringSize;
    }
    goto resample;
handOver:
    player->bytesToPlay = block;
    feedStreamVoices(player);
done:
    return 0;
}

extern f64 volumeCurveExponent;
extern f64 lbl_805611A8;
extern f32 volumeCurveScale;
extern f64 powThunk(f32, f64);
extern void applyVoiceMix(void *, f32);
extern s32 clearVoicePcmRange(void *, s32, s32);
extern s32 applyVoiceSampleRange(void *, s32);

/* Default no-op for callback slot 0x04 of the AX streaming PCM player
 * (StreamPlayer.field_04): takes no arguments and reports 0. */
s32 streamPlayerDefaultCallback04(void) { return 0; }

/* No-op callback in the stream player dispatch table (slot +0x08): always reports 0. */
s32 streamPlayerNoopCallback(void) { return 0; }

/* Point the stream's AX voice pair at the sample window inside the PCM ring. Each
 * voice gets a 16-byte sample-range block with the window's start, its end and the
 * address to continue from: with useMidpoint that address is the start of the
 * window (where a parked voice restarts), otherwise it stays wherever the voice is
 * reading now.  The right voice is skipped when the stream is mono. */
s32 applyVoiceSampleRange(void *voices, s32 useMidpoint) {
    extern void AXSetVoiceSampleAddress(void *, s16 *);
    /* {u16 1, u16 10 (also reset the voice's loop state), u32 start, u32 end,
       u32 currentAddress}; the 32-bit values are split into halfwords. */
    s16 sampleRange[8];
    u32 current;
    u32 start0;
    u32 end0;
    u32 length0;
    u32 length1;
    u32 start1;
    u32 end1;
    sampleRange[0] = 1;
    sampleRange[1] = 10;
    length0 = *(u32 *)((u8 *)voices + 0x10);
    start0 = length0 >> 1;
    end0 = ((length0 + *(u32 *)((u8 *)voices + 0x1C)) >> 1) - 1;
    if (useMidpoint != 0)
        current = start0;
    else
        current = *(u32 *)(*(u32 *)voices + 0x1BC);
    sampleRange[2] = start0 >> 16;
    sampleRange[3] = start0;
    sampleRange[4] = end0 >> 16;
    sampleRange[5] = end0;
    sampleRange[6] = current >> 16;
    sampleRange[7] = current;
    AXSetVoiceSampleAddress(*(void **)voices, sampleRange);
    if (*(void **)((u8 *)voices + 4) != 0) {
        length1 = *(u32 *)((u8 *)voices + 0x14);
        start1 = length1 >> 1;
        end1 = ((length1 + *(u32 *)((u8 *)voices + 0x1C)) >> 1) - 1;
        if (useMidpoint != 0)
            current = start1;
        else
            current = *(u32 *)(*(u32 *)((u8 *)voices + 4) + 0x1BC);
        sampleRange[2] = start1 >> 16;
        sampleRange[3] = start1;
        sampleRange[4] = end1 >> 16;
        sampleRange[5] = end1;
        sampleRange[6] = current >> 16;
        sampleRange[7] = current;
        AXSetVoiceSampleAddress(*(void **)((u8 *)voices + 4), sampleRange);
    }
}

/* StreamPlayer setVolume callback: clamp the volume to 0..0x7FFF, map it through the
 * pow(v, 5/3) curve scaled by volumeCurveScale into the player's volume field (+0xA4),
 * and apply the resulting voice mix. */
void setStreamVolume(void *player, s32 volume) {
    s32 value = volume;
    f32 scaled;
    if (value < 0) value = 0;
    if (value > 0x7fff) value = 0x7fff;
    scaled = (f32) powThunk((f32)value, volumeCurveExponent);
    *(s32 *)((u8 *)player + 0xa4) = (s32)(volumeCurveScale * scaled);
    applyVoiceMix(player, scaled);
}

extern f32 lbl_805611B0;
extern f32 lbl_805611B4;
extern f64 lbl_805611B8;
extern f32 lbl_805611C0;
/* StreamPlayer setPan callback: clamp pan to [0,0x10000], normalize by 65536, take complementary 0.3-gamma channel weights scaled by 32768 into the player's pan fields, then apply the volume/pan mix to the voices. */ void setStreamPan(void *player, s32 pan) {
    /* Clamp input to [0, 0x10000], compute complementary 0.3-power weights, store results, and apply. */
    s32 value = pan;
    f32 panT;
    f32 leftGain;
    f32 rightGain;

    if (value < 0) value = 0;
    if (value > 0x10000) value = 0x10000;

    panT = (f32)value / lbl_805611B0;
    leftGain = (f32)powThunk(lbl_805611B4 - panT, (double)0.3f);
    *(s32*)((u8*)player + 0xa8) = (s32)(lbl_805611C0 * leftGain);

    rightGain = (f32)powThunk(panT, (double)0.3f);
    *(s32*)((u8*)player + 0xac) = (s32)(lbl_805611C0 * rightGain);

    applyVoiceMix(player, rightGain);
}

extern f64 volumeCurveExponent;
extern f64 lbl_805611A8;
extern f32 volumeCurveScale;
extern f64 powThunk(f32, f64);
extern void applyVoiceMix(void *, f32);
extern s32 clearVoicePcmRange(void *, s32, s32);
extern s32 applyVoiceSampleRange(void *, s32);

/* The pair of AX voices a stream is played through, plus the PCM ring buffers
   they read. setVoicePairState sets both voices' AX state, clearVoicePcmRange clears a range
   of the buffers and applyVoiceSampleRange re-applies their sample-range parameters.
   The start/stop helpers (resumeVoicePair, startVoicePair, pauseVoicePair) reach further
   into this block, to +0x34, +0x38, +0x48 and +0x50: those are the owning
   StreamPlayer's looping, paused, readPos and readPosTime, which the player
   fields below alias. */
/* The pair of AX voices and the StreamPlayer are described above updateStreamPlayer. */

#pragma optimization_level 4
/* Start (start != 0) or stop the stream player and return the new playing flag.
   Starting re-arms the ring with its pre-fill and drops the loop flag; stopping
   parks both AX voices, re-applies their centred range parameters and zeroes the
   whole output buffer. */
s32 setStreamPlay(StreamPlayer *self, s32 start) {
    if (start != 0) {
        if (self->playing == 0) {
            self->looping = 0;
            self->playing = 1;
            self->writePos = 0;
            self->bytesToPlay = self->preFill;
            goto exit;
        }
    }
    if (start == 0 && self->playing != 0) {
        VoicePair *voices = &self->voices;
        setVoicePairState(voices, 0);
        applyVoiceSampleRange(&self->voices, 1);
        clearVoicePcmRange(&self->voices, 0, self->voices.length);
        self->playing = 0;
    }
exit:
    return self->playing;
}
/* StreamPlayer pause callback (player->setPause): pause the stream when
   pause != 0, resume it otherwise, and return the new paused flag.  Only a
   free-running (looping) ring has its AX voices stopped and restarted;
   resuming a stream whose data has all been handed to the ring re-arms the
   voices at their current read position instead. */
s32 setStreamPause(StreamPlayer *player, s32 pause) {
    s32 *paused;
    if (pause != 0) {
        if (player->looping != 0) {
            pauseVoicePair(&player->voices);
        }
        paused = &player->paused;
        player->paused = 1;
    } else {
        if (player->looping == 0) {
            if (player->bytesToPlay == 0) {
                startVoicePair(&player->voices);
            }
        } else {
            resumeVoicePair(&player->voices);
        }
        paused = &player->paused;
        player->paused = 0;
    }
    return *paused;
}

/* Close a stream player: silence its AX voice pair, free both message buffers, hand the PCM buffer at +0x84 back to the allocator's release function (sStreamPcmAlloc), decrement the open-player count and mark the player inactive. */ void releaseStreamPlayer(void *arg0) {
    /* Release stream player voice handles/buffers, invoke allocator release callback, and mark inactive. */
    struct CallbackTable {
        s32 first;
        void (*callback)(s32, struct CallbackTable *);
    };
    struct Context {
        u8 pad[0x7C];
        s32 buffer0;
        s32 buffer1;
        s32 buffer2;
        s32 buffer3;
        u8 pad2[0x28];
        s32 flag;
    };
    struct Context *player = (struct Context *)arg0;
    struct CallbackTable *callbackTable;
    void (*releaseCallback)(s32, struct CallbackTable *);

    if (player->buffer0 != 0) {
        player->flag = 1;
        setVoicePairState(&player->buffer0, 0);
        if (player->buffer0 != 0)
            TRKGetFreeBuffer((void *)player->buffer0);
        if (player->buffer1 != 0)
            TRKGetFreeBuffer((void *)player->buffer1);
        callbackTable = (struct CallbackTable *)&sStreamPcmAlloc;
        releaseCallback = callbackTable->callback;
        releaseCallback(player->buffer2, callbackTable);
        sStreamPlayerCount -= 1;
        player->buffer0 = 0;
    }
}

extern s32 TRKInitializeMessageBuffers(s32, s32, s32); /* AX message buffers */
extern void SetVoiceMixMode(s32, s32);
extern void AXSetVoiceSrcParams(s32, void *);
extern void AXSetVoiceTempo(s32, f32);
extern void AXSetVoiceAdpcmParams(s32, void *);
extern const f64 lbl_805611C8;
extern const f64 lbl_805611D0;
s32 fn_80119DD0(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5) {
    extern s32 sStreamPcmAlloc;
    extern s32 sStreamPlayerCount;
    extern void TRKGetFreeBuffer(void *);
    extern s32 updateStreamPlayer(void *);
    extern void releaseStreamPlayer();
     u8 *ctx = (u8 *)arg0;
    register u32 sampleRate = arg1;
    u32 count, rate, frames, i, loopSample, loopBuffer;
    u32 *buffer;
    struct { s16 config[7]; u8 pad[2]; u8 work[0x28]; volatile u8 reserve[8]; } scratch;

    if (!sStreamPcmAlloc) return 0;
    memset(arg0, 0, 0x17C);
    *(u32 *)(ctx + 0x5C) = 0;
    *(u32 *)(ctx + 0x70) = sampleRate;
    *(u32 *)(ctx + 0x74) = 0x10;
    *(s32 *)(ctx + 0x78) = arg3;
    *(u32 *)(ctx + 0x7C) = TRKInitializeMessageBuffers(0x1F, 0, 0);
    if (*(u32 *)(ctx + 0x7C) == 0) return 0;
    if (*(s32 *)(ctx + 0x78) != 1) {
        *(u32 *)(ctx + 0x80) = TRKInitializeMessageBuffers(0x1F, 0, 0);
        if (*(u32 *)(ctx + 0x80) == 0) {
            TRKGetFreeBuffer((void *)*(u32 *)(ctx + 0x7C));
            return 0;
        }
    }
    *(volatile u32 *)(ctx + 0xD0) = 0x21C;
    count = *(u32 *)(ctx + 0x78) * (*(u32 *)(ctx + 0x70) * 2);
    *(volatile u32 *)(ctx + 0xA0) = sampleRate;
    *(volatile u32 *)(ctx + 0x68) = 0;
    frames = ((count * 0x258) / 1000 + 0x3FF) & ~0x3FF;
    *(u32 *)(ctx + 0x94) = frames;
    *(u32 *)(ctx + 0xC8) = (frames * 0x5A) / 100;
    *(u32 *)(ctx + 0x9C) = ((count * 0x32) / 1000 + 0xFF) & ~0xFF;
    if (*(u32 *)((u8 *)arg5 + 0x14) != 0 && *(u32 *)((u8 *)arg5 + 0x18) != 0) {
        int divisor = *(u32 *)((u8 *)arg5 + 0x14);
        u64 numerator = (u64)count * *(u32 *)((u8 *)arg5 + 8) * *(u32 *)((u8 *)arg5 + 0x18);
        rate = (u32)(numerator / divisor);
    } else {
        rate = *(u32 *)(ctx + 0x9C);
    }
    if (arg3 != 1) {
        *(u32 *)(ctx + 0x98) = *(u32 *)(ctx + 0x94) >> 1;
        buffer = (u32 *)(ctx + 0x98);
    } else {
        *(u32 *)(ctx + 0x98) = *(u32 *)(ctx + 0x94);
        buffer = (u32 *)(ctx + 0x98);
    }
    *(u32 *)(ctx + 0x84) = ((u32 (*)(u32))sStreamPcmAlloc)(*(u32 *)(ctx + 0x94));
    *(u32 *)(ctx + 0x88) = *(u32 *)(ctx + 0x84) + *buffer;
    *(u32 *)(ctx + 0x8C) = *(u32 *)(ctx + 0x84) + 0x80000000;
    *(u32 *)(ctx + 0x90) = *(u32 *)(ctx + (unsigned)0x8C) + *buffer;
    *(u32 *)(ctx + 0x54) = *(u32 *)(ctx + 0x9C);
    *(u32 *)(ctx + 0xA4) = 0x7FFF;
    *(u32 *)(ctx + 0xA8) = 0x67F8;
    *(u32 *)(ctx + 0xAC) = 0x67F8;
    ((void (*)(void *))applyVoiceMix)(arg0);
    applyVoiceSampleRange(ctx + 0x7C, 1);
    buffer = (u32 *)(ctx + 0x7C);
    for (i = 0; i < *(u32 *)(ctx + 0x78); i++) {
        memset(scratch.work, 0, 0x28);
        *(u16 *)(scratch.work + 0x20) = 0x800;
        scratch.config[0] = 1;
        scratch.config[1] = 0;
        scratch.config[2] = 0;
        scratch.config[3] = 0;
        scratch.config[4] = 0;
        scratch.config[5] = 0;
        scratch.config[6] = 0;
        SetVoiceMixMode(*buffer, 1);
        AXSetVoiceSrcParams(*buffer, scratch.config);
        loopSample = *(u32 *)(ctx + 0x70);
        *(volatile u32 *)(scratch.work + 0x28) = 0x43300000;
        loopBuffer = *buffer;
        *(volatile u32 *)(scratch.work + 0x2C) = loopSample;
        AXSetVoiceTempo(loopBuffer, (f32)((*(volatile f64 *)(scratch.work + 0x28) - lbl_805611D0) / lbl_805611C8));
        AXSetVoiceAdpcmParams(*buffer, scratch.work);
        ++buffer;
    }
    clearVoicePcmRange(ctx + 0x7C, 0, *(u32 *)(ctx + 0x94));
    *(u32 *)(ctx + 0xB8) = 0;
    frames = *(u32 *)(ctx + 0x94);
    *(u32 *)(ctx + 0xB0) = 0;
    if (rate < frames) frames = rate;
    *(u32 *)(ctx + 0xC0) = frames;
    *(u32 *)(ctx + 0xBC) = frames;
    *(u32 *)(ctx + 0xB4) = 0;
    *(u32 *)(ctx + 0x64) = 1;
    *(void **)(ctx + 0x00) = updateStreamPlayer;
    *(void **)(ctx + 0x04) = streamPlayerDefaultCallback04;
    *(void **)(ctx + 0x08) = streamPlayerNoopCallback;
    *(void **)(ctx + 0x0C) = setStreamVolume;
    *(void **)(ctx + 0x10) = setStreamPan;
    *(void **)(ctx + 0x14) = setStreamPause;
    *(void **)(ctx + 0x18) = setStreamPlay;
    *(void **)(ctx + 0x1C) = releaseStreamPlayer;
    ++sStreamPlayerCount;
    return 1;
}

extern s32 sStreamPcmAlloc;
extern s32 lbl_8055DEE4;
extern s32 sStreamPlayerCount;
extern s32 fn_80119DD0(void *, u32, s32, s32, s32, void *);
extern void dvdStreamQueueRead(void *);
extern void TRKGetFreeBuffer(void *);
/* Install the streaming-player callback table (or clear it when table is NULL), then return the PCM player's open routine. */
/* Install the stream PCM allocator callback pair (alloc + release) from hooks, or clear it when hooks is NULL; returns the stream player open routine. */ void *setStreamPcmHooks(void *hooks) {
    if (hooks == 0) {
        sStreamPcmAlloc = 0;
        *((s32 *)&sStreamPcmAlloc + 1) = 0;
    } else {
        *(Pair8011A168 *)&sStreamPcmAlloc = *(Pair8011A168 *)hooks;
    }
    return &fn_80119DD0;
}

void fn_8011A1A0(u32 *data, u32 size) {
    #pragma scheduling off
    union { u32 *p; u32 i; } u;
    u32 count;
    u32 groups;
    u.p = data;
    count = (size + 3) >> 2;
    if (count == 0) return;
    groups = count >> 3;
    while (groups--) {
        *(u32 *)u.i = __lwbrx(0, u.i); u.i += 4;
        *(u32 *)u.i = __lwbrx(0, u.i); u.i += 4;
        *(u32 *)u.i = __lwbrx(0, u.i); u.i += 4;
        *(u32 *)u.i = __lwbrx(0, u.i); u.i += 4;
        *(u32 *)u.i = __lwbrx(0, u.i); u.i += 4;
        *(u32 *)u.i = __lwbrx(0, u.i); u.i += 4;
        *(u32 *)u.i = __lwbrx(0, u.i); u.i += 4;
        *(u32 *)u.i = __lwbrx(0, u.i); u.i += 4;
    }
    count %= 8;
    while (count--) {
        *(u32 *)u.i = __lwbrx(0, u.i); u.i += 4;
    }
}
#pragma scheduling on
u32 dvdReadSync(void *file, u32 offset, s32 dst, u32 count) {
    /* Synchronously read count bytes from the DVD file at offset into dst
       through an aligned stack buffer; returns bytes read, 0 on drive error. */
    u8 buffer[0x41F];
    register void *block = file;
    register u32 bufferAddr;
    register u32 bufCapacity;
    register s32 totalRead = 0;
    register u32 chunkSize;
    register s32 bytesLeft = (s32)count;
    register s32 dstPtr = dst;
    register s32 readOffset = (s32)offset;

    bufferAddr = (u32)(buffer + 0x1F) & 0xFFFFFFE0;
    bufCapacity = ((u32)(buffer + 0x41F) - bufferAddr) & 0xFFFFFFE0;
    while (bytesLeft != 0) {
        chunkSize = ((u32)bytesLeft + 0x1F) & 0xFFFFFFE0;
        if ((u32)bytesLeft >= bufCapacity) chunkSize = bufCapacity;
        DVDReadAsyncPrio(block, (void *)bufferAddr, chunkSize, readOffset, 0, 0);
poll_drive:
        switch (DVDGetDriveStatus()) {
        case 0:
            break;
        case -1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            return 0;
        default:
            goto poll_drive;
        }
        if (chunkSize > (u32)bytesLeft) chunkSize = (u32)bytesLeft;
        memcpy((void *)dstPtr, (void *)bufferAddr, chunkSize);
        dstPtr += chunkSize;
        totalRead += chunkSize;
        bytesLeft -= chunkSize;
        readOffset += chunkSize;
    }
    return totalRead;
}

/* Ring-buffered DVD file stream.  fn_8011ACC4 opens the file (or takes the caller's
   already-open DVDFileInfo, which it copies in at +0x54), dvdStreamSetBuffer hands it the
   ring buffer to fill, dvdStreamQueueRead keeps queueing 32 KiB async reads into the ring
   and fn_8011A8FC drains it.  A read is padded backwards to a 32-byte boundary, so
   its data lands padSize bytes past the write pointer and the read callback (
   dvdStreamReadCallback) slides it into place. */
typedef struct DvdStream {
    void *readAt;          /* 0x00 fn_8011A388: read at an absolute file offset */
    void *read;            /* 0x04 fn_8011A8FC: read the next bytes of the stream */
    void *roundSize;       /* 0x08 dvdStreamRoundSize: round a read size up to a 32 KiB block */
    void *setBuffer;       /* 0x0C dvdStreamSetBuffer: give the stream its ring buffer */
    void *poll;            /* 0x10 dvdStreamPoll: pump the drive and report the stream state */
    void *close;           /* 0x14 dvdStreamClose */
    void *setPause;        /* 0x18 dvdStreamSetPause */
    char pad_1C[4];
    s32 error;             /* 0x20 set when a read came up short */
    s32 reading;           /* 0x24 an async read is in flight */
    s32 totalRead;         /* 0x28 bytes the drive has moved into the ring */
    s32 timeMode;          /* 0x2C which of the two read-time counters a read counts into */
    s32 readTime;          /* 0x30 time spent waiting on reads */
    s32 totalTime;         /* 0x34 time spent inside the read calls */
    s32 readTimeSync;      /* 0x38 readTime with timeMode 0 */
    s32 readTimeStream;    /* 0x3C readTime with timeMode set */
    u32 capacity;          /* 0x40 ring size in bytes */
    volatile u32 peakFill; /* 0x44 most data the ring has ever held */
    u32 available;         /* 0x48 bytes a reader can take without waiting */
    volatile u32 fill;     /* 0x4C data the ring holds right now */
    s32 paused;            /* 0x50 stop queueing reads */
    DVDFileInfo fileInfo;  /* 0x54 the file being streamed */
    s32 readOffset;        /* 0x90 file offset the next read starts at */
    s32 padSize;           /* 0x94 bytes read before readOffset to reach a 32-byte boundary */
    u32 consumerOffset;    /* 0x98 file offset of the next byte the reader wants */
    u32 consumerPtr;       /* 0x9C where that byte sits in the ring */
    u32 freeSpace;         /* 0xA0 room left in the ring */
    u32 bufferStart;       /* 0xA4 */
    u32 bufferEnd;         /* 0xA8 */
    u32 writePtr;          /* 0xAC where the next read's data goes */
    s32 keepOpen;          /* 0xB0 the caller's file info: close() must not DVDClose it */
    u32 discOffset;        /* 0xB4 base offset the reads are relative to */
    s32 endOffset;         /* 0xB8 offset the stream ends at */
    s32 rate;              /* 0xBC bytes/second to pace the reads at, 0 = no pacing */
    s32 waitTicks;         /* 0xC0 pacing debt still to sleep off (dvdStreamPaceRead) */
    s32 cancelling;        /* 0xC4 a DVDCancel is in progress */
    s32 timeModeUsed;      /* 0xC8 timeMode as it was when the current read was queued */
    s32 readStart;         /* 0xCC tick the current read was queued at, then its duration */
    struct DvdStream *self; /* 0xD0 the stream itself, so the read callback, which only
                                gets the +0x54 file info, can find its owner */
} DvdStream;

#pragma scheduling on
#pragma dont_inline on
/* Abort the stream's in-flight DVD read: flag the read callback to drop the result, DVDCancel the transfer, wait out the drive's BUSY/WAITING states, then clear the cancelling and reading flags. */ void dvdStreamCancel(void *streamPtr) {
    /* DvdStream_Cancel: abort a stream's in-flight DVD read.  Flag the read callback to
       ignore the result, DVDCancel the transfer, wait out the BUSY/WAITING drive states,
       then clear the cancelling and reading flags. */
    DvdStream *stream = (DvdStream *)streamPtr;
    s32 driveState;
    *(volatile s32 *)&stream->cancelling = 1;
    DVDCancel((DVDCommandBlock *)&stream->fileInfo);
    do {
        driveState = DVDGetDriveStatus();
    } while (driveState == DVD_STATE_WAITING || driveState == DVD_STATE_BUSY);
    *(volatile s32 *)&stream->cancelling = 0;
    *(volatile s32 *)&stream->reading = 0;
}
#pragma dont_inline reset

#pragma push
#pragma opt_dead_code off
u32 fn_8011A388(void *arg0, s32 arg1, s32 arg2, u32 arg3) {
    extern u32 dvdReadSync(void *, u32, s32, u32);
    extern void dvdStreamCancel(void *);
    volatile u32 *offset = (volatile u32 *)((u8 *)arg0 + 0x90);
    volatile u32 *base = (volatile u32 *)((u8 *)arg0 + 0xB4);
    volatile u32 *capacityPtr = (volatile u32 *)((u8 *)arg0 + 0x40);
    u32 result = arg3;
    u32 current;
    u32 end;
    u32 newPosition;
    
    u32 remaining;
    if (arg1 != -1 && *offset != (u32)arg1) {
        *offset = (u32)arg1;
        current = *offset;
        result = dvdReadSync((u8 *)arg0 + 0x54, current + *base, arg2, result);
        if (result != arg3) {
            *(s32 *)((u8 *)arg0 + 0x20) = 1;
            dvdStreamCancel(arg0);
        }
        current = *offset;
        newPosition = current + result;
        *offset = newPosition;
        end = *(u32 *)((u8 *)arg0 + 0xB8);
        current = *offset;
        
        remaining = end - current;
        *(u32 *)((u8 *)arg0 + 0x98) = current;
        remaining = remaining < *capacityPtr ? remaining : *capacityPtr;
        *(u32 *)((u8 *)arg0 + 0x48) = remaining;
        fn_8011A1A0((u32 *)arg2, result);
    }
    return result;
}
/* Paces a stream read: converts byteCount at the stream's rate into milliseconds, adds the debt left over since startTick, then busy-waits until that pacing debt is slept off. */ void dvdStreamPaceRead(void *stream, s32 byteCount, s32 startTick) {
    /* Accumulate pacing debt from the requested work and sleep until the elapsed time catches up. */
    s32 debt;
    s32 scaledTicks;
    s32 now;
    s32 now2;
    s32 elapsed;
    s32 lastTime;
    volatile s32 *waitTicks = (volatile s32 *)((u8 *)stream + 0xC0);

    scaledTicks = multiplyDivide(byteCount, 0x3E8, *(s32 *)((u8 *)stream + 0xBC));
    now = binkGetTimeMs();
    lastTime = now;
    *waitTicks = *waitTicks + (scaledTicks - (now - startTick));
    while (*waitTicks > 0) {
        do {
            now2 = binkGetTimeMs();
            debt = *waitTicks;
            elapsed = now2 - lastTime;
        } while (elapsed < debt);
        lastTime = now2;
        *waitTicks = debt - elapsed;
    }
}

/* DvdStreamReadCallback: completion callback of the 32 KiB read dvdStreamQueueRead queued
   for a stream.  transferSize bytes landed at the write pointer, padSize of them
   ahead of the wanted data, so slide the chunk into the ring, update the stream's
   counters, wait off the pacing rate and queue the next read unless the stream is
   paused.  @p fileInfo is the +0x54 file info the read was started with. */
/* Completion callback for a queued 32 KiB DVD read: slides any leading pad bytes out of the chunk, advances the ring pointers and stream counters, accounts for read timing, and queues the next read unless the stream is paused. */ void dvdStreamReadCallback(s32 transferSize, DVDFileInfo *fileInfo) {
    s32 padMoved, elapsed, padSize;
    u32 writePos, newWritePos, size;
    DvdStream *stream;
    s32 remaining;

    size = transferSize;
    stream = *(DvdStream **)((u8 *)fileInfo + 0x7C); /* stream->self, see dvdStreamSetBuffer */
    if (stream->cancelling == 0) {
        if (transferSize != 0x8000) {
            remaining = stream->endOffset - stream->readOffset;
            if (transferSize != (u32)(remaining + stream->padSize)) {
                stream->reading = 0;
                stream->error = 1;
                return;
            }
        }
        padSize = stream->padSize;
        if (padSize != 0) {
            writePos = stream->writePtr;
            memmove((void *)writePos, (void *)(writePos + padSize), stream->endOffset - stream->readOffset);
            padMoved = stream->padSize;
            stream->padSize = 0;
            size -= padMoved;
        }
        stream->totalRead += size;
        stream->readOffset += size;
        newWritePos = stream->writePtr + size;
        stream->writePtr = newWritePos;
        if (newWritePos >= stream->bufferEnd)
            stream->writePtr = stream->bufferStart;
        stream->freeSpace -= size;
        stream->fill += size;
        if (stream->fill > stream->peakFill)
            stream->peakFill = stream->fill;
        if (stream->rate != 0)
            dvdStreamPaceRead(stream, size, stream->readStart);
        elapsed = binkGetTimeMs() - stream->readStart;
        stream->readStart = elapsed;
        stream->readTime += elapsed;
        if (stream->timeModeUsed != 0 || stream->timeMode != 0)
            stream->readTimeStream += stream->readStart;
        else
            stream->readTimeSync += stream->readStart;
        stream->reading = 0;
        if (stream->paused == 0)
            dvdStreamQueueRead(stream);
    }
}

void dvdStreamQueueRead(void* arg0) {
    /* Keeps a disc stream's ring buffer full: if the drive reports an error or
       cancel status the stream is flagged as failed; otherwise, when no cancel is
       pending and the drive is idle or between commands, queue the next 32 KiB
       async read (padded back to a 32-byte boundary) at the ring's write pointer,
       recording the active time mode and start tick; when the ring has less than
       32 KiB free, just publish the current fill as available to the reader. */
    DvdStream *stream = (DvdStream *)arg0;
    s32 driveStatus = DVDGetDriveStatus();
    s32 bytesRemaining = stream->endOffset - stream->readOffset;
    if (driveStatus == 10)
        goto check_read;
    if (driveStatus >= 10)
        goto status_high;
    if (driveStatus == -1)
        goto set_flag;
    if (driveStatus < -1)
        goto check_read;
    if (driveStatus < 3)
        goto check_read;
    goto set_flag;
status_high:
    if (driveStatus >= 12)
        goto check_read;
set_flag:
    stream->error = 1;
    goto done;
check_read:
    if (stream->cancelling != 0)
        goto done;
    if (driveStatus == 0)
        goto read_valid;
    if (driveStatus == 10)
        goto read_valid;
    goto done;
done:
    return;
read_valid:
    if (stream->freeSpace >= 0x8000 && bytesRemaining != 0) {
        stream->timeModeUsed = stream->timeMode;
        stream->readStart = binkGetTimeMs();
        stream->reading = 1;
        if ((u32)bytesRemaining > 0x8000)
            bytesRemaining = 0x8000;
        else if (bytesRemaining & 0x1F) {
            s32 pad = (-bytesRemaining) & 0x1F;
            stream->padSize = pad;
            bytesRemaining += pad;
        }
        DVDReadAsyncPrio(&stream->fileInfo, (void *)stream->writePtr, bytesRemaining,
            (s32)stream->discOffset + (stream->readOffset - stream->padSize),
            dvdStreamReadCallback, 0);
        goto done;
    }
    stream->available = stream->fill;
    goto done;
}

s32 dvdStreamPoll(DVDFileInfo *fileInfo) {
    /* DvdStream poll (vtable slot 0x10): pump the drive and report the stream
     * state.  Returns 0 right away when the stream has an error (+0x20) or is
     * paused (+0x50).  Otherwise DVDGetDriveStatus decides: IDLE (0) queues the
     * next 32 KiB async read via dvdStreamQueueRead; FATAL (-1), COVER_CLOSED
     * through DVD_STATE_9 (3..9) and DISK_ERROR (11) set the error flag;
     * BUSY/WAITING (1,2), CANCELED (10) and MOTOR_STOPPED (12) are transient
     * and just fall through.  Returns the stream's reading flag (+0x24). */
    DvdStream *stream = (DvdStream *)fileInfo;
    s32 status;

    if (stream->error != 0) return 0;
    if (stream->paused != 0) return 0;
    status = DVDGetDriveStatus();
    if (status < 3) {
        if (status == 0) goto call_callback;   /* DVD_STATE_IDLE */
        if (status >= 0) goto done;            /* BUSY, WAITING */
        if (status < -1) goto done;
        goto set_error;                        /* DVD_STATE_FATAL */
    }
    if (status == 11) goto set_error;          /* DVD_STATE_DISK_ERROR */
    if (status >= 11) goto done;               /* DVD_STATE_MOTOR_STOPPED */
    if (status < 10) goto set_error;           /* COVER_CLOSED .. DVD_STATE_9 */
    goto done;                                 /* DVD_STATE_CANCELED */

call_callback:
    dvdStreamQueueRead(stream);
    goto done;
set_error:
    stream->error = 1;
done:
    return stream->reading;
}

#pragma push
#pragma dont_inline on
/* Set or clear the stream pause state, optionally waiting for or pumping pending reads. */
/* Set or clear the stream's pause flag (+0x50): bit 0 pauses, bit 2 unpauses, and bit 31 also waits for (pause) or pumps (unpause) the pending async read. Returns the pause flag. */ s32 dvdStreamSetPause(void *stream, s32 flags) {
    register volatile s32 *streamWords = (volatile s32 *)stream;
    register volatile s32 *readingFlag = (volatile s32 *)((u8 *)stream + 0x24);
    register s32 pauseState;
    if (flags & 1) {
        if (streamWords[0x50 / 4] == 0)
            streamWords[0x50 / 4] = 1;
        if (flags & 0x80000000) {
            do {
            } while (*readingFlag != 0);
        }
    } else if (flags & 2) {
        if ((u32)streamWords[0x50 / 4] == 1U)
            streamWords[0x50 / 4] = 0;
        if (flags & 0x80000000)
            dvdStreamPoll(stream);
    }
    pauseState = streamWords[0x50 / 4];
    return pauseState;
}
#pragma pop
extern u32 dvdReadSync(void *, u32, s32, u32);
extern void dvdStreamPaceRead(void *, s32, s32);
extern void fn_8011A1A0(u32 *, u32);
u32 fn_8011A8FC(void *arg0, s32 arg1, s32 arg2, void *arg3, u32 arg4) {
    DvdStream *stream = (DvdStream *)arg0;
    u32 seek = (u32)arg2;
    volatile u32 *rd;
    u32 work;
    u32 total = 0;
    u8 *buf0 = (u8 *)arg3;
    u32 t0;
    u32 first;
    if (stream->error != 0)
        return 0;
    t0 = binkGetTimeMs();
    if ((s32)seek != -1 && stream->consumerOffset != (u32)seek) {
        if ((u32)seek > stream->consumerOffset && (u32)seek <= (u32)stream->readOffset) {
            BOOL en = OSDisableInterrupts();
            volatile DvdStream *locked = stream;
            u32 offset = locked->consumerOffset;
            u32 freeSpace = locked->freeSpace;
            u32 d = seek - offset;
            u32 p = locked->consumerPtr + d;
            u32 end = locked->bufferEnd;
            locked->freeSpace = freeSpace + d;
            stream->consumerOffset = (u32)seek;
            stream->fill -= d;
            stream->consumerPtr = p;
            if (p > end)
                stream->consumerPtr = p - stream->capacity;
            OSRestoreInterrupts(en);
        } else {
            BOOL en;
            dvdStreamCancel(arg0);
            en = OSDisableInterrupts();
            {
                volatile DvdStream *locked = stream;
                u32 start = locked->bufferStart;
                u32 capacity;
                locked->readOffset = seek;
                capacity = locked->capacity;
                locked->consumerOffset = seek;
                locked->freeSpace = capacity;
                locked->writePtr = start;
                locked->consumerPtr = start;
                locked->fill = 0;
            }
            OSRestoreInterrupts(en);
        }
    }
    if (stream->bufferStart == 0) {
        u32 work;
        work = binkGetTimeMs();
        total = dvdReadSync(&stream->fileInfo, (u32)stream->readOffset, (s32)arg3, arg4);
        if (total < arg4) {
            stream->error = 1;
            dvdStreamCancel(arg0);
        }
        rd = &stream->consumerOffset;
        {
            volatile DvdStream *direct = stream;
            u32 read = direct->readOffset + total;
            u32 offset = direct->consumerOffset + total;
            u32 rate = direct->rate;
            direct->readOffset = read;
            {
                u32 bytesRead = direct->totalRead;
                direct->consumerOffset = offset;
                direct->totalRead = bytesRead + total;
            }
            if (rate != 0)
                dvdStreamPaceRead(arg0, total, work);
        }
        {
            u32 now = binkGetTimeMs();
            volatile DvdStream *timing = stream;
            timing->readTime += now - work;
            timing->totalTime += now - t0;
        }
    } else {
        u32 first;
        rd = &stream->consumerOffset;
        while (arg4 != 0 && stream->error == 0) {
            dvdStreamQueueRead(arg0);
            work = stream->fill;
            if (work != 0) {
                if ((u32)work > arg4)
                    work = arg4;
                arg4 -= work;
                total += work;
                *rd += work;
                first = stream->bufferEnd - stream->consumerPtr;
                if (first <= (u32)work) {
                    memcpy(arg3, (void *)stream->consumerPtr, first);
                    arg3 = (u8 *)arg3 + first;
                    work = (u32)work - first;
                    stream->consumerPtr = stream->bufferStart;
                    {
                        BOOL en = OSDisableInterrupts();
                        ((volatile DvdStream *)stream)->fill -= first;
                        ((volatile DvdStream *)stream)->freeSpace += first;
                        OSRestoreInterrupts(en);
                    }
                }
                if (work != 0) {
                    memcpy(arg3, (void *)stream->consumerPtr, work);
                    arg3 = (u8 *)arg3 + work;
                    stream->consumerPtr += work;
                    {
                        BOOL en = OSDisableInterrupts();
                        ((volatile DvdStream *)stream)->fill -= work;
                        ((volatile DvdStream *)stream)->freeSpace += work;
                        OSRestoreInterrupts(en);
                    }
                }
            }
        }
        stream->totalTime += binkGetTimeMs() - t0;
    }
    {
        u32 rem = (u32)stream->endOffset - *rd;
        rem = rem < stream->capacity ? rem : ((volatile DvdStream *)stream)->capacity;
        ((volatile DvdStream *)stream)->available = rem;
    }
    if (stream->fill + 0x8000 > ((volatile DvdStream *)stream)->available)
        stream->available = stream->fill;
    fn_8011A1A0((u32 *)buf0, total);
    return total;
}

#pragma dont_inline reset
/* DVD stream callback: round the requested read size up to a 32 KiB block
 * boundary (the stream argument is unused). */
/* DvdStream roundSize callback: round a requested read size up to a 32 KiB block boundary (stream unused). */ s32 dvdStreamRoundSize(s32 stream, s32 size) {
#define DVD_BLOCK_ROUND 0x7FFF     /* added before masking to round up */
#define DVD_BLOCK_MASK 0xFFFF8000  /* keeps only 32 KiB-aligned bits */
    return (size + DVD_BLOCK_ROUND) & DVD_BLOCK_MASK;
#undef DVD_BLOCK_MASK
#undef DVD_BLOCK_ROUND
}

/* Configure a DVD stream with its ring buffer, end offset, and read pacing rate. */
/* DvdStream setBuffer slot: give the stream its ring buffer (start/size), end offset and read pacing rate, with interrupts disabled. */ void dvdStreamSetBuffer(void *arg0, s32 bufferStart, s32 bufferSize, s32 endOffset, s32 rate) {
    s32 interruptState = OSDisableInterrupts();
    s32 bufferEnd;
    DvdStream *stream = (DvdStream *)arg0;
    bufferSize &= 0xFFFF8000;
    bufferEnd = bufferStart + bufferSize;
    stream->freeSpace = (u32)bufferSize;
    stream->capacity = (u32)bufferSize;
    stream->bufferStart = (u32)bufferStart;
    stream->consumerPtr = (u32)bufferStart;
    stream->writePtr = (u32)bufferStart;
    stream->bufferEnd = (u32)bufferEnd;
    stream->fill = 0;
    stream->endOffset = endOffset;
    stream->rate = rate;
    stream->self = (struct DvdStream *)stream;
    OSRestoreInterrupts(interruptState);
}

extern f32 gPackedFloatScales[];
extern void dvdStreamCancel(void *);
/* Close a DVD stream: cancel any in-flight read, then DVDClose the file unless the caller supplied it (keepOpen). */
/* Close a DVD stream: cancel any in-flight read, then DVDClose the file unless the caller supplied it (keepOpen). */ void dvdStreamClose(void *streamPtr) {
    DvdStream *stream = (DvdStream *)streamPtr;
    dvdStreamCancel(stream);
    if (stream->keepOpen == 0) {
        DVDClose(&stream->fileInfo);
    }
}

extern u32 fn_8011A388(void*, s32, s32, u32);
extern u32 fn_8011A8FC(void *, s32, s32, void *, u32);
extern s32 dvdStreamRoundSize(s32, s32);
extern void dvdStreamSetBuffer(void*, s32, s32, s32, s32);
extern s32 dvdStreamPoll(DVDFileInfo*);
extern void dvdStreamClose(void*);
extern s32 dvdStreamSetPause(void*, s32);
s32 fn_8011ACC4(void* arg0, void* arg1, s32 arg2) {
    s32 entry;
    memset(arg0, 0, 0x144);
    if (arg2 & 0x800000) {
        u32 v13 = *(u32*)((u8*)arg1 + 0x34);
        u32 v12 = *(u32*)((u8*)arg1 + 0x30);
        u32 size = *(volatile u32*)((u8*)arg1 + 0x2C);
        u32 v10 = *(volatile u32*)((u8*)arg1 + 0x28);
        u32 v9 = *(u32*)((u8*)arg1 + 0x24);
        u32 v8 = *(u32*)((u8*)arg1 + 0x20);
        u32 v7 = *(u32*)((u8*)arg1 + 0x1C);
        u32 v6 = *(u32*)((u8*)arg1 + 0x18);
        u32 v5 = *(u32*)((u8*)arg1 + 0x14);
        u32 v4 = *(u32*)((u8*)arg1 + 0x10);
        u32 v3 = *(u32*)((u8*)arg1 + 0x0C);
        u32 v2 = *(u32*)((u8*)arg1 + 0x08);
        u32 v1 = *(u32*)((u8*)arg1 + 0x04);
        u32 v0 = *(u32*)((u8*)arg1 + 0x00);
        u32 v14 = *(volatile u32*)((u8*)arg1 + 0x38);
        *(u32*)((u8*)arg0 + 0x54) = v0;
        *(u32*)((u8*)arg0 + 0x58) = v1;
        *(u32*)((u8*)arg0 + 0x5C) = v2;
        *(u32*)((u8*)arg0 + 0x60) = v3;
        *(u32*)((u8*)arg0 + 0x64) = v4;
        *(u32*)((u8*)arg0 + 0x68) = v5;
        *(u32*)((u8*)arg0 + 0x6C) = v6;
        *(u32*)((u8*)arg0 + 0x70) = v7;
        *(u32*)((u8*)arg0 + 0x74) = v8;
        *(u32*)((u8*)arg0 + 0x78) = v9;
        *(u32*)((u8*)arg0 + 0x7C) = v10;
        *(u32*)((u8*)arg0 + 0x80) = size;
        *(u32*)((u8*)arg0 + 0x84) = v12;
        *(u32*)((u8*)arg0 + 0x88) = v13;
        *(u32*)((u8*)arg0 + 0x8C) = v14;
        *(u32*)((u8*)arg0 + 0xB0) = 1;
        *(u32*)((u8*)arg0 + 0xB4) = size;
    } else {
        entry = DVDConvertPathToEntrynum(arg1);
        if (entry == -1) return 0;
        if (DVDFastOpen(entry, (u8*)arg0 + 0x54) == 0) return 0;
    }
    ((void**)arg0)[0] = fn_8011A388;
    ((void**)arg0)[1] = fn_8011A8FC;
    ((void**)arg0)[2] = dvdStreamRoundSize;
    ((void**)arg0)[3] = dvdStreamSetBuffer;
    ((void**)arg0)[4] = dvdStreamPoll;
    ((void**)arg0)[5] = dvdStreamClose;
    ((void**)arg0)[6] = dvdStreamSetPause;
    return 1;
}

f32 decodePackedFloat(s32 packed) {
    /* Decode a 29-bit packed float: bit 28 is the sign, bits 27..5 are a 23-bit
     * mantissa, and bits 4..0 index gPackedFloatScales (2^(e-23)) for the scale;
     * returns ±mantissa * scale. */
    s32 mantissa;
    f32 result;
    mantissa = (s32)(((u32)packed & ~0x10000000) >> 5);
    result = (f32)mantissa * gPackedFloatScales[(u32)packed & 0x1F];
    if (packed & 0x10000000) {
        result = -result;
    }
    return result;
}

unsigned char fn_8011AE68(volatile unsigned int out, f32 *in, u32 count, f32 scale)
{
  u16 *dest = (u16 *) (out - 2);
 do { while (count != 0) { s32 value = (s32) ((*in) * scale); value = (value < (-0x8000)) ? (-0x8000) : (value); value = (value > 0x7FFF) ? (0x7FFF) : (value); *(++dest) = (u16) (value + 0x7FFF); in++; count--; } } while (0);
}

#pragma push
#pragma scheduling invalid_target
volatile unsigned long long fn_8011AED8(s32 outArg, f32 *in, u32 count, f32 scale)
{
  s16 *dest;
  f32 *second;
  s32 i;
  f32 temp;
  dest = (s16 *) (outArg - 2);
  do { do { second = in + count; } while (0); } while (0);
  for (i = 0; i < ((s32) count); i++)
  {
    s32 left;
    s32 right;
    temp = in[i];
    left = (s32) (temp * scale);
    right = (s32) (scale * second[i]);
    left = (left < (-0x8000)) ? (-0x8000) : (left);
    left = (left > 0x7FFF) ? (0x7FFF) : (left);
    right = (right < (-0x8000)) ? (-(0x8000 & 0xFFFFFFFFFFFFFFFF)) : (right);
    right = (right > 0x7FFF) ? (0x7FFF) : (right);
    dest[1] = (s16) left;
    dest[2] = (s16) right;
    dest += 2;
  }

}
#pragma pop
extern u8 lbl_80329B50[];
extern f32 lbl_805611E0;
/* Bink audio's run-length coefficient block decoder.  Each run of the block
 * starts with a length bit (8 coefficients, or a count taken from
 * lbl_80329B50) and then a bits-per-value width: a zero width clears the run to
 * silence, otherwise every coefficient of the run reads a magnitude and, when
 * non-zero, its sign, and is written scaled by the gain of the band it falls in
 * (bandPositions holds each band's start as half a coefficient index, bandGains
 * the band's magnitude).  The bit-reader state is handed back for the next
 * block. */
void decodeRunLengthCoefficients(f32 *dst, s32 coefCount, void *reader, f32 *bandGains, s32 bandPositions) {
    u32 runEnd;
    s32 bandIndex;
    f32 *out;
    u32 *in;
    u32 value;
    u32 bitCount;
    f32 *gainScan;
    f32 *gainScanSkipped;
    u32 *bandPosPtr;
    s32 magnitude;
    f32 signedGain;
    f32 bandGain;
    f32 negBandGain;
    u32 *posScan;
    u32 *posScanSkipped;
    f32 *bandGainPtr;
    s32 shiftCount;
    s32 runLength;
    s32 shiftedBits;
    s32 mergedBits;
    s32 unusedTemp;
    s32 bandByteOffset;
    s32 mergedBits2;
    s32 unusedCounter;
    s32 runIndex;
    s32 valueBits;
    f32 zeroScale;
    u32 bitMask;
    u32 nextWord;
    u32 nextWord2;
    u32 nextWord3;
    u32 bitWord;
    u32 unusedValue;
    u32 signWord;
    u32 index;

    bandGain = lbl_805611E0;
    negBandGain = bandGain;
    in = ((BitReader8011 *)reader)->next;
    value = ((BitReader8011 *)reader)->value;
    bitCount = ((BitReader8011 *)reader)->count;
    gainScan = bandGains;
    posScan = (u32 *)bandPositions;
    bandIndex = 0;
    goto init_test;
init_body:
    /* The stream opens with the bands that start at coefficient zero. */
    bandGain = *gainScan;
    gainScan++;
    posScan++;
    bandIndex++;
    negBandGain = -bandGain;
init_test:
    bitWord = (u32)*posScan << 1;
    if (bitWord < 2U) goto init_body;

    zeroScale = lbl_805611E0;
    out = (f32 *)((u8 *)dst + 8);
    index = 2U;
    goto outer_test;

decode:
    /* One length bit: clear = eight coefficients, set = the 4-bit table entry. */
    if (bitCount == 0) {
        bitWord = *in;
        bitCount = 0x1F;
        in++;
        value = bitWord >> 1U;
    } else {
        bitWord = value;
        value = value >> 1U;
        bitCount--;
    }
    if (bitWord & 1) {
        if (bitCount < 4U) {
            nextWord = *in;
            shiftCount = 4 - bitCount;
            in++;
            shiftedBits = nextWord << bitCount;
            bitCount += 0x1C;
            mergedBits = value | shiftedBits;
            value = nextWord >> shiftCount;
            runIndex = mergedBits & 0xF;
        } else {
            runIndex = value & 0xF;
            value = value >> 4U;
            bitCount -= 4;
        }
        runEnd = index + (lbl_80329B50[runIndex] * 8U);
    } else {
        runEnd = index + 8U;
    }
    if (runEnd > (u32)coefCount) runEnd = coefCount;

    /* Bits per coefficient in this run; zero means the run is all zeros. */
    if (bitCount < 4U) {
        nextWord2 = *in;
        shiftCount = 4 - bitCount;
        in++;
        shiftedBits = nextWord2 << bitCount;
        bitCount += 0x1C;
        mergedBits = value | shiftedBits;
        value = nextWord2 >> shiftCount;
        valueBits = mergedBits & 0xF;
    } else {
        valueBits = value & 0xF;
        value = value >> 4U;
        bitCount -= 4;
    }

    if (!valueBits) {
        register s32 runLength = runEnd - index;
        memset(out, 0, runLength << 2);
        {
            s32 off = bandIndex << 2;
            gainScanSkipped = (f32 *)((u8 *)bandGains + off);
            index = runEnd;
            out += runLength;
            posScanSkipped = (u32 *)((u8 *)bandPositions + off);
            /* Walk past the bands this zero run swallowed. */
            while (runEnd > (u32)(*posScanSkipped * 2)) {
                bandGain = *gainScanSkipped;
                gainScanSkipped++;
                posScanSkipped++;
                bandIndex++;
                negBandGain = -bandGain;
            }
        }
    } else {
        bandByteOffset = bandIndex * 4;
        bandPosPtr = (u32 *)bandPositions + bandIndex;
        bandGainPtr = bandGains + bandIndex;
        bitMask = -1U >> (0x20 - valueBits);
        for (; index < runEnd; ) {
                /* Take the next band's gain when this coefficient starts it. */
                if (index == (u32)(*bandPosPtr * 2)) {
                    bandGain = *bandGainPtr;
                    bandPosPtr++;
                    bandGainPtr++;
                    bandIndex++;
                    negBandGain = -bandGain;
                }
                if ((u32)bitCount < valueBits) {
                    nextWord3 = *in;
                    mergedBits2 = value | (nextWord3 << bitCount);
                    in++;
                    value = nextWord3 >> (valueBits - bitCount);
                    magnitude = bitMask & mergedBits2;
                    bitCount = bitCount + 0x20 - valueBits;
                } else {
                    magnitude = value & bitMask;
                    value = value >> valueBits;
                    bitCount -= valueBits;
                }
                if (magnitude != 0) {
                    /* A non-zero coefficient carries its sign in the next bit. */
                    if (bitCount == 0) {
                        signWord = *in;
                        bitCount = 0x1F;
                        in++;
                        value = signWord >> 1U;
                    } else {
                        signWord = value;
                        value = value >> 1U;
                        bitCount--;
                    }
                    if (signWord & 1) signedGain = negBandGain;
                    else signedGain = bandGain;
                    *out = (f32)magnitude * signedGain;
                    out++;
                } else {
                    *out = 0.0f;
                    out++;
                }
                index++;
            }
    }
    goto outer_test;

outer_test:
    if (index < (u32)coefCount) goto decode;
    ((BitReader8011 *)reader)->next = in;
    ((BitReader8011 *)reader)->value = value;
    ((BitReader8011 *)reader)->count = bitCount;
}

#pragma push
#pragma opt_dead_assignments off
s32 fn_8011B2AC(s32 size, u32 channels, s32 flags, s32 arg3, s32 arg4, s32 output, u32 *input, u32 bands, f32 gain_in, s32 arg8) {
int __repair_literal;

  f32 gain;
    f32 buffer[4096];
    f32 factors[26];
    BitReader8011 bits;
    s32 mode;
    u32 i, j, index;
    f32 *p;
  gain = gain_in;
  gain_in = 0;
    mode = flags & 1;
    bits.start = input;
    bits.next = input;
    bits.count = 0;
    bits.value = 0;
    if (mode) {
__repair_literal = 2;

        if (bits.count < __repair_literal) {
            bits.value = *bits.next >> (2 - bits.count);
            bits.count += 30;
            bits.next++;
        } else {
            bits.value = (s32)bits.value >> 2;
            bits.count -= 2;
        }
    }
    p = buffer;
    for (i = 0; i < channels; i++) {
        {
            u32 value;
            if (bits.count < 29) {
                u32 word = *bits.next;
                value = bits.value | (word << bits.count);
                bits.value = word >> (29 - bits.count);
                index = value & 0x1fffffff;
                bits.count += 3;
                bits.next++;
            } else {
                bits.count -= 29;
                value = bits.value;
                index = value & 0x1fffffff;
                bits.value >>= 29;
            }
        }
        p[0] = decodePackedFloat(index);
        {
            u32 value;
            if (bits.count < 29) {
                u32 word = *bits.next;
                value = bits.value | (word << bits.count);
                bits.value = word >> (29 - bits.count);
                index = value & 0x1fffffff;
                bits.count += 3;
                bits.next++;
            } else {
                bits.count -= 29;
                value = bits.value;
                index = value & 0x1fffffff;
                bits.value >>= 29;
            }
        }
        p[1] = decodePackedFloat(index);
        for (j = 0; j < bands; j++) {
            {
            u32 value;
            if (bits.count < 8) {
                u32 word = *bits.next;
                value = bits.value | (word << bits.count);
                bits.value = word >> (8 - bits.count);
                index = value & 0xff;
                bits.count += 24;
                bits.next++;
            } else {
                bits.count -= 8;
                value = bits.value;
                index = value & 0xff;
                bits.value >>= 8;
            }
        }
            if (index > 95) index = 95;
            factors[j] = lbl_80329BC8[index];
        }
        decodeRunLengthCoefficients(p, size, &bits, factors, arg8);
        if (mode) fftDct(size, 1, p, arg3, arg4);
        else fftReal(size, -1, p, arg3, arg4);
        p += size;
    }
    if (channels == 1) fn_8011AE68(output, buffer, size, gain);
    else fn_8011AED8(output, buffer, size, gain);
    bits.count = 0;
    return ((u32)bits.next - (u32)bits.start) & 0x1fffffff;
}
#pragma pop
extern u32 lbl_80329B60[25];
extern f64 lbl_805611E8;
extern f64 lbl_805611F0;
extern f32 lbl_805611F8;
extern f64 lbl_80561200;
void *fn_8011B584(u32 arg0, s32 arg1, s32 arg2) {
    u32 *sp18;
    u32 *sp14;
    u32 *sp10;
    u32 *spC;
    u32 *sp8;
    f32 var_f0;
    f32 var_f1;
    f64 temp_f4;
    f64 temp_f4_2;
    f64 temp_f4_3;
    f64 temp_f4_4;
    f64 temp_f3;
    u32 var_r31;
    u32 var_r30;
    u32 temp_r29;
    u32 temp_r28;
    u32 temp_r27;
    s32 temp_r26;
    u32 *var_r5;
    s32 var_r6;
    s32 var_r7;
    u32 *var_r4;
    s32 var_r24;
    u32 var_r3;
    u32 *temp_r4;
    void *temp_r3;
    s32 var_ctr;
    u32 var_ctr_2;

    var_r3 = arg0;
    var_r24 = arg1;
    if (var_r3 >= 0xAC44U) {
        var_r30 = 0x800;
    } else {
        var_r30 = 0x200;
        if (var_r3 >= 0x5622U) {
            var_r30 = 0x400;
        }
    }
    temp_r26 = arg2 & 1;
    temp_r28 = var_r30 * arg1 * 2;
    if (temp_r26 == 0) {
        var_r3 *= arg1;
        var_r24 = 1;
        var_r30 *= arg1;
    }
    temp_r29 = var_r30 >> 1U;
    temp_r27 = (u32) (var_r3 + 1) >> 1U;
    var_r4 = lbl_80329B60;
    var_r31 = 0U;
    for (var_ctr = 0; var_ctr < 5; var_ctr++) {
        if (var_r4[0] >= temp_r27) break;
        var_r31++;
        if (var_r4[1] >= temp_r27) break;
        var_r31++;
        if (var_r4[2] >= temp_r27) break;
        var_r31++;
        if (var_r4[3] >= temp_r27) break;
        var_r31++;
        if (var_r4[4] >= temp_r27) break;
        var_r4 += 5;
        var_r31++;
    }
    fn_8011FE20(&sp18, (var_r31 + 1) * 4);
    if ((f32) temp_r29 > lbl_805611E0) {
        temp_f4 = __frsqrte((f32) temp_r29);
        temp_f3 = (f64) (f32) temp_r29;
        temp_f4_3 = (temp_f4 * temp_f4) * temp_f3;
        temp_f4_4 = lbl_805611F0 - temp_f4_3;
        temp_f4_2 = (temp_f4 * lbl_805611E8) * temp_f4_4;
        temp_f3 = (f64) (f32) temp_r29;
        temp_f4_3 = temp_f4_2 * lbl_805611E8;
        temp_f4_4 = temp_f3 * (temp_f4_2 * temp_f4_2);
        temp_f3 = lbl_805611F0 - temp_f4_4;
        temp_f4_2 = temp_f4_3 * temp_f3;
        temp_f4 = (f64) (f32) temp_r29;
        temp_f3 = temp_f4_2 * temp_f4_2;
        temp_f4_3 = temp_f4_2 * lbl_805611E8;
        temp_f4_4 = temp_f3 * temp_f4;
        temp_f4 = lbl_805611F0 - temp_f4_4;
        temp_f3 = temp_f4_3 * temp_f4;
        var_f0 = (f32) (temp_f3 * (f64) (f32) temp_r29);
    } else {
        var_f0 = (f32) temp_r29;
    }
    fn_8011FE20(&sp14, ((s32) var_f0 + 2) * 4);
    if (temp_r26 != 0) {
        fn_8011FE20(&sp10, (u32) (var_r30 * 0x14) >> 2U);
    } else {
        fn_8011FE20(&sp10, (temp_r29 * 4) - 1);
    }
    fn_8011FE20(&spC, temp_r28 >> 1U);
    fn_8011FE20(&sp8, temp_r28);
    temp_r3 = axfxAllocBufferBlock(0x34);
    if (temp_r3 == NULL) {
        return NULL;
    }
    memset(temp_r3, 0, 0x34);
    M2C_FIELD(temp_r3, u32 **, 0x20) = sp18;
    M2C_FIELD(temp_r3, u32 **, 0x24) = sp14;
    M2C_FIELD(temp_r3, u32 **, 0x28) = sp10;
    M2C_FIELD(temp_r3, u32 **, 0x2C) = spC;
    M2C_FIELD(temp_r3, u32 **, 0x14) = sp8;
    M2C_FIELD(temp_r3, s32 *, 0x10) = var_r24;
    M2C_FIELD(temp_r3, s32 *, 0x30) = arg2;
    M2C_FIELD(temp_r3, u32 *, 0x1C) = var_r31;
    M2C_FIELD(temp_r3, u32 *, 0) = var_r30;
    M2C_FIELD(temp_r3, u32 *, 8) = temp_r28;
    M2C_FIELD(temp_r3, u32 *, 0xC) = (u32) (temp_r28 >> 4U);
    if ((f32) var_r30 > lbl_805611E0) {
        temp_f4 = __frsqrte((f32) var_r30);
        temp_f3 = (f64) (f32) var_r30;
        temp_f4_3 = (temp_f4 * temp_f4) * temp_f3;
        temp_f4_4 = lbl_805611F0 - temp_f4_3;
        temp_f4_2 = (temp_f4 * lbl_805611E8) * temp_f4_4;
        temp_f3 = (f64) (f32) var_r30;
        temp_f4_3 = temp_f4_2 * lbl_805611E8;
        temp_f4_4 = temp_f3 * (temp_f4_2 * temp_f4_2);
        temp_f3 = lbl_805611F0 - temp_f4_4;
        temp_f4_2 = temp_f4_3 * temp_f3;
        temp_f4 = (f64) (f32) var_r30;
        temp_f3 = temp_f4_2 * temp_f4_2;
        temp_f4_3 = temp_f4_2 * lbl_805611E8;
        temp_f4_4 = temp_f3 * temp_f4;
        temp_f4 = lbl_805611F0 - temp_f4_4;
        temp_f3 = temp_f4_3 * temp_f4;
        var_f1 = (f32) (temp_f3 * (f64) (f32) var_r30);
    } else {
        var_f1 = (f32) var_r30;
    }
    var_r5 = lbl_80329B60;
    var_r7 = 0;
    var_r6 = 0;
    M2C_FIELD(temp_r3, f32 *, 4) = (f32) (lbl_805611F8 / var_f1);
    for (var_ctr_2 = 0; var_ctr_2 < var_r31; var_ctr_2++) {
        *(u32 *)((u8 *)M2C_FIELD(temp_r3, u32 **, 0x20) + var_r6) = (u32) (temp_r29 * *var_r5) / temp_r27;
        temp_r4 = M2C_FIELD(temp_r3, u32 **, 0x20);
        if (*(u32 *)((u8 *)temp_r4 + var_r6) == 0) {
            *(u32 *)((u8 *)temp_r4 + var_r6) = 1;
        }
        var_r5++;
        var_r6 += 4;
        var_r7++;
    }
    M2C_FIELD(temp_r3, u32 **, 0x20)[var_r7] = temp_r29;
    *M2C_FIELD(temp_r3, u32 **, 0x24) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x18) = 1;
    return temp_r3;
}

#pragma push
#pragma scheduling 750
/* Decode one Bink stream frame: run fn_8011B2AC on the descriptor, crossfade the two s16 sample buffers when no fade is pending, copy the fresh samples to the scratch buffer, and report the buffer, valid size and advanced write position. */ void decodeBinkStreamFrame(void *stream, s32 *outBuf, s32 *outSize, s32 dstPos, s32 *outDst, s32 arg5, u32 *arg6, u32 arg7, f32 arg8, s32 arg9) {
    u8 *p = (u8 *)stream;
    u32 i, count;
    s32 result = ((s32 (*)(s32, f32, u32, s32, s32, s32, s32, u32 *, u32, u32))fn_8011B2AC)(*(s32 *)p, *(f32 *)(p + 4), *(u32 *)(p + 0x10), *(s32 *)(p + 0x30), *(s32 *)(p + 0x24), *(s32 *)(p + 0x28), *(s32 *)(p + 0x14), (u32 *)dstPos, *(u32 *)(p + 0x1C), *(u32 *)(p + 0x20));
    if (*(s32 *)(p + 0x18)) *(s32 *)(p + 0x18) = 0;
    else {
        i = 0;
        count = *(u32 *)(p + 0xC) >> 1;
        for (; i < count; i++) {
            (*(s16 **)(p + 0x14))[i] = (s16)(((u32)i * (*(s16 **)(p + 0x14))[i] + (*(s16 **)(p + 0x2C))[i] * (u32)(count - i)) / count);
        }
    }
    memcpy(*(void **)(p + 0x2C), (u8 *)*(void **)(p + 0x14) + (*(u32 *)(p + 8) - *(u32 *)(p + 0xC)), *(u32 *)(p + 0xC));
    if (outSize) *outSize = *(u32 *)(p + 8) - *(u32 *)(p + 0xC);
    if (outBuf) *outBuf = (s32)*(void **)(p + 0x14);
    if (outDst) *outDst = dstPos + result;
}
#pragma pop
/* Free one memory block: forwards to the shared deallocator axfxFreeBlock, which
 * calls the registered free hook for mode-3 blocks and free() otherwise.
 * BinkClose uses it to release each frame's texture. */
/* Free one frame texture through the shared allocator's deallocator. */ void binkFreeFrameTexture(void *texture) {
    axfxFreeBlock(texture);
}

s32 unlinkTickNode(void *list, void *node) {
    /* Remove a node from a Bink tick's singly-linked listener list (head at list+0x30, next at node+0);
     * returns 1 if the node was found and removed, 0 otherwise. */
    void *current;
    void *next;

    if (list == NULL) return 0;

    current = *(void **)((u8 *)list + 0x30);
    if (current == node) {
        *(void **)((u8 *)list + 0x30) = *(void **)current;
        return 1;
    }

    while ((next = *(void **)current) != NULL) {
        if (next == node) {
            *(void **)current = *(void **)node;
            return 1;
        }
        current = next;
    }

    return 0;
}

/* Inserts `node` into a singly-linked list at *head sorted by descending key at offset 8 (next pointer at offset 4). */
/* Inserts newNode into the singly-linked list at *listHead, ordered by descending priority (node layout: +4 next, +8 priority key). */ void insertNodeSortedByPriority(void **listHead, void *newNode) {
    u32 key;
    void *cursor = *listHead;
    if (cursor == 0) {
        *(void **)((u8 *)newNode + 4) = 0;
        *listHead = newNode;
        return;
    }
    key = *(u32 *)((u8 *)newNode + 8);
    if (key >= *(u32 *)((u8 *)cursor + 8)) {
        *(void **)((u8 *)newNode + 4) = cursor;
        *listHead = newNode;
        return;
    }
    while (*(void **)((u8 *)cursor + 4) != 0) {
        void *next = *(void **)((u8 *)cursor + 4);
        if (key >= *(u32 *)((u8 *)next + 8)) {
            *(void **)((u8 *)newNode + 4) = next;
            *(void **)((u8 *)cursor + 4) = newNode;
            return;
        }
        cursor = next;
    }
    *(void **)((u8 *)newNode + 4) = 0;
    *(void **)((u8 *)cursor + 4) = newNode;
}

/* Periodic tick driver for the work-manager object: bump the tick counter at
 * +0x34, and while the manager's state at +0x0 is 1, run every enabled listener
 * in the +0x30 list.  Listeners that return nonzero are collected into a pending
 * list sorted by their result, and their finish callbacks are then invoked in
 * that order with the new tick count.  A mid-pass state change aborts the run. */
#pragma push
#pragma opt_propagation off
/* Advances the manager's tick counter and, while the manager is running (state 1), calls run() on each enabled TickListener, collecting nonzero results into a pending list ordered by priority, then calls finish() on each of those listeners. */ void tickWorkManager(s32 manager) {
    struct TickListener {
        struct TickListener *next;
        struct TickListener *orderedNext;
        s32 result;
        s32 enabled;
        s32 unk_0x10;
        s32 (*run)(struct TickListener *, s32);
        void (*finish)(struct TickListener *, s32);
    };
    struct TickListener *listener;
    struct TickListener *pending;
    volatile s32 *tickCount;
    volatile s32 *state;
    register s32 nextTickCount;
    s32 stateValue;

    tickCount = (volatile s32 *)(manager + 0x34);
    state = (volatile s32 *)manager;
    nextTickCount = *tickCount;
    stateValue = *state;
    nextTickCount = nextTickCount + 1;
    *tickCount = nextTickCount;
    if (stateValue == 1) {
        listener = *(struct TickListener **)(manager + 0x30);
        pending = 0;
        while (listener != 0) {
            if (*(s32 *)manager != 1) {
                return;
            }
            if (listener->enabled == 1) {
                listener->result = listener->run(listener, *tickCount);
                if (listener->result != 0) {
                    insertNodeSortedByPriority((void **)&pending, listener);
                }
            }
            listener = listener->next;
        }
        listener = pending;
        while (listener != 0) {
            listener->finish(listener, *tickCount);
            listener = listener->orderedNext;
        }
    }
}
#pragma pop
/* OS alarm handler: recovers the owner object (alarm at +8), and if it has an
 * active work flag at +0x30, runs tickWorkManager on it with interrupts disabled. */
/* Bink tick alarm handler: recovers the tick object from its embedded OSAlarm (+8) and, when the tick is running its listener list (+0x30 non-NULL), advances it via tickWorkManager with interrupts enabled. */ void workManagerAlarmHandler(s32 alarm) {
    s32 tick;
    s32 savedInterrupts;
    tick = alarm - 8;
    if (tick != 0 && *(s32 *)(tick + 0x30) != 0) {
        savedInterrupts = OSEnableInterrupts();
        tickWorkManager(tick);
        OSRestoreInterrupts(savedInterrupts);
    }
}

/* Creates the shared Bink "tick" object: a 0x40-byte zeroed block whose alarm
 * state/ref count (+0x00/+0x04) are reset, whose TickListener list is emptied,
 * and whose periodic OS alarm is set to run every |periodMs| milliseconds.
 * Returns the object, or NULL when the allocation fails. */
void *createTickObject(s32 periodMs) {
    struct TickObject {
        s32 state;          /* +0x00: 0 = idle, 1 = alarm armed */
        s32 refCount;       /* +0x04 */
        u8 alarm[0x28];     /* +0x08: OSAlarm driven by OSSetPeriodicAlarm */
        void *listeners;    /* +0x30: head of the TickListener list */
        s32 tickCount;      /* +0x34 */
        s32 listenerCount;  /* +0x38 */
        u32 periodMs;       /* +0x3C: alarm period in milliseconds */
    };
    struct TickObject *tick;

    tick = axfxAllocBlock(0x40);
    if (tick != NULL) {
        memset(tick, 0, 0x40);
        tick->state = 0;
        tick->refCount = 1;
        tick->listeners = NULL;
        tick->tickCount = 1;
        tick->listenerCount = 0;
        if (periodMs < 0) periodMs = -periodMs;
        tick->periodMs = periodMs;
    }
    return tick;
}

/* Register a tick-listener node on a Bink tick object with interrupts disabled:
   fill in the node's active flag (+0xC), its check and tick handlers (+0x14/+0x18),
   link it at the head of the tick's list (+0x30) and bump the list count (+0x38). */
void registerTickListener(void *tick, void *node, s32 checkFn, s32 tickFn) {
    s32 interruptState = OSDisableInterrupts();
    s32 one = 1;
    s32 old;
    *(s32 *)((u8 *)node + 0xC) = one;
    *(s32 *)((u8 *)node + 0x14) = checkFn;
    *(s32 *)((u8 *)node + 0x18) = tickFn;
    *(s32 *)((u8 *)node + 0x10) = 0;
    *(void **)node = *(void **)((u8 *)tick + 0x30);
    old = *(s32 *)((u8 *)tick + 0x38);
    *(void **)((u8 *)tick + 0x30) = node;
    *(s32 *)((u8 *)tick + 0x38) = old + 1;
    OSRestoreInterrupts(interruptState);
}

void binkTickFree(s32);
#pragma opt_propagation on
/* Unlink a Bink tick-listener node from the tick's list; when destroyFlag is set and the list becomes empty, free the tick object (binkTickFree) and return 1. */ s32 unregisterTickListener(s32 tick, s32 listener, s32 destroyFlag) {
    s32 removed = 0;
    void *node = (void *)listener;
    s32 interruptState;
    if (tick != 0 && node != 0 && *(s32 *)((u8 *)node + 0x18) != 0 && *(s32 *)((u8 *)node + 0x14) != 0) {
        interruptState = OSDisableInterrupts();
        if (unlinkTickNode((void *)tick, node) != 0) {
            *(s32 *)(tick + 0x38) -= 1;
            if ((destroyFlag & 1) != 0 && *(s32 *)(tick + 0x30) == 0) {
                binkTickFree(tick);
                removed = 1;
            }
        }
        OSRestoreInterrupts(interruptState);
    }
    return removed;
}
/* Unregister two tick-listener nodes and pack the results into a 2-bit status: bit 0 from (tick1, listener1), bit 1 from (tick2, listener2); both use destroyFlag. */ s32 binkUnregisterTickListeners(s32 tick1, s32 listener1, s32 tick2, s32 listener2, s32 destroyFlag) {
    /* Combines two unregisterTickListener results into a 2-bit status: bit 0 from
       (arg0, arg1, arg4) and bit 1 from (arg2, arg3, arg4). */
    s32 temp = unregisterTickListener(tick2, listener2, destroyFlag) << 1;
    s32 result = unregisterTickListener(tick1, listener1, destroyFlag);
    return result | temp;
}

/* Increments a refcounted object's use count under disabled interrupts.
 * If state is 1 (idle), transitions it to 2 (in-use). Returns 1 when state is 1, else 0.
 * Returns 1 for a NULL object. */
/* Try to acquire a sync object: transition idle (1) to in-use (2), bump its use count under interrupts-off; returns 1 when acquired (state was idle or object is NULL), else 0. */ u32 tryAcquireSyncObject(void *obj) {
    s32 oldInterrupts;
    s32 state;
    if (obj != NULL) {
        oldInterrupts = OSDisableInterrupts();
        if (*(s32 *)obj == 1)
            *(s32 *)obj = 2;
        state = *(s32 *)((char *)obj + 4);
        *(s32 *)((char *)obj + 4) = state + 1;
        OSRestoreInterrupts(oldInterrupts);
        state = *(s32 *)obj;
        return (u32)((1 - state) | (state - 1)) >> 31;
    }
    return 1;
}

/* Yield the thread until the Bink tick's refcounted sync object can be acquired. */ s32 acquireTickLock(s32 syncObj) {
    /* Yield the thread until the refcounted state object at syncObj can be acquired (tryAcquireSyncObject succeeds). */
    goto check;
yield:
    OSYieldThread();
check:
    if (tryAcquireSyncObject((void*)syncObj) == 0)
        goto yield;
}

void releaseTickObject(void *tick) {
    /* Release a reference to a tick object: decrement its use count, and when it
     * reaches zero while idle (state 0), arm its periodic alarm (period in ms at
     * +0x3C) and mark it idle/armed (state 1). Interrupts stay disabled across
     * the update. */
    if (tick != 0) {
        BOOL interruptState = OSDisableInterrupts();
        s32 refCount = *(volatile s32 *)((u8 *)tick + 4);
        *(volatile s32 *)((u8 *)tick + 4) = refCount - 1;
        if (*(volatile s32 *)((u8 *)tick + 4) == 0) {
            if (*(volatile s32 *)tick == 0) {
                u64 startTime = (u64)OSGetTime();
                u32 alarmPeriod = (0x3E8U / *(u32 *)((u8 *)tick + 0x3C)) *
                                  (*(volatile u32 *)0x800000F8 / 4U / 1000U);
                ((void (*)(void *, u64, u64, void (*)(s32)))OSSetPeriodicAlarm)(
                    (u8 *)tick + 8, startTime, (u64)alarmPeriod, workManagerAlarmHandler);
            }
            *(s32 *)tick = 1;
        }
        OSRestoreInterrupts(interruptState);
    }
}

#pragma dont_inline on
/* Try to acquire the Bink tick lock: with a valid tick, lock object and guards,
 * mark it busy (state 1->2) and bump its ref count under disabled interrupts;
 * return 1 when the lock is now held by this caller. */
u32 binkTickTryLock(s32 lockTick, void *lockObj) {
    BOOL interruptState;
    s32 refCount;
    s32 lockState;

    if (lockTick != 0 && lockObj != 0 &&
        *(s32 *)((u8 *)lockObj + 0x18) != 0 &&
        *(s32 *)((u8 *)lockObj + 0x14) != 0) {
        interruptState = OSDisableInterrupts();
        if (*(s32 *)((u8 *)lockObj + 0xC) == 1)
            *(s32 *)((u8 *)lockObj + 0xC) = 2;
        refCount = *(s32 *)((u8 *)lockObj + 0x10);
        *(s32 *)((u8 *)lockObj + 0x10) = refCount + 1;
        OSRestoreInterrupts(interruptState);
        lockState = *(s32 *)((u8 *)lockObj + 0xC);
        return (u32)((1 - lockState) | (lockState - 1)) >> 31;
    }
    return 1;
}
#pragma dont_inline reset

/* Spins until the lock at lockObj (+0xC state, +0x10 count, +0x14/+0x18 guards)
   can be acquired via binkTickTryLock, yielding the thread between attempts. */
/* Spins until the Bink tick lock (lockObj) can be acquired via binkTickTryLock, yielding the thread between attempts. */ void binkTickLock(s32 lockTick, void *lockObj) {
    if (lockTick != 0 && lockObj != 0 &&
        *(s32 *)((u8 *)lockObj + 0x18) != 0 &&
        *(s32 *)((u8 *)lockObj + 0x14) != 0) {
        while (binkTickTryLock(lockTick, lockObj) == 0) {
            OSYieldThread();
        }
    }
}

/* Release the manager lock at lockObj: decrement its ref count (+0x10) and clear the busy state (+0x0C -> 1/unlocked) when the count reaches zero. */
void binkTickUnlock(s32 lockTick, void *lockObj) {
    if (lockTick != 0 && lockObj != 0 &&
        *(s32 *)((u8 *)lockObj + 0x18) != 0 &&
        *(s32 *)((u8 *)lockObj + 0x14) != 0) {
        BOOL enabled;
        volatile s32 *refCount = (volatile s32 *)((u8 *)lockObj + 0x10);
        enabled = OSDisableInterrupts();
        *refCount = *refCount - 1;
        if (*refCount == 0)
            *(s32 *)((u8 *)lockObj + 0xC) = 1;
        OSRestoreInterrupts(enabled);
    }
}

extern s32 acquireTickLock();
/* Cancels the OSAlarm embedded at +8 of the given object, then frees the object. */
/* Tear down a Bink tick listener: take the tick lock, cancel its embedded OSAlarm at +8, then free the block. */ void binkTickFree(s32 tickObj) {
    if (tickObj != 0) {
        acquireTickLock();
        OSCancelAlarm((OSAlarm *)(tickObj + 8));
        axfxFreeBlock(tickObj);
    }
}

/* Initialize a compressed-stream band/state: store the buffer, clear the
 * cursor/count, set the element bit-width and optional initial mask, and
 * compute the index bit-width from the band size (arg3>>3)*arg5 elements. */
/* Initialize one compressed-stream band (BandState8011): store the decode output pointer, clear the published sample range, set the sample bit width and sign mask, and derive the block sample-count bit width from baseCount + (width/8)*scale samples. */ void initBandState(s32 output, void *band, s32 baseCount, u32 blockWidth, s32 sampleBits, s32 scale, s32 hasSignBit) {
    *(s32 *)((u8 *)band + 0x28) = 0x20 - __cntlzw((u16)(baseCount + ((blockWidth >> 3) * scale) - 1));
    *(s32 *)((u8 *)band + 0) = 0;
    *(s32 *)((u8 *)band + 4) = 0;
    *(s32 *)((u8 *)band + 8) = sampleBits;
    if (hasSignBit)
        *(s32 *)((u8 *)band + 0xC) = 1 << (sampleBits - 1);
    else
        *(s32 *)((u8 *)band + 0xC) = 0;
    *(s32 *)((u8 *)band + 0x2C) = output;
}

/* Merge the two halves of a permutation chunk into the output.
 *
 * run0 and run1 hold the same number of bytes; the next output byte comes
 * from run1 while the low bit of mask is set and from run0 when it is clear,
 * the mask shifting along with every byte written.  Once one run is used up
 * the choice no longer matters, so the rest of the other run is copied
 * without reading the mask at all - which is why the number of mask bits the
 * merge needed is returned: decodePermutation16 only has to skip that many bits of
 * the stream it is decoding, not one per output byte. */
/* Interleave two equal-length byte runs into dst using the low bits of mask; returns the number of mask bits consumed. */ s32 mergePermutationRuns(u32 mask, u8 *dst, u8 *run0, u8 *run1, s32 count) {
    s32 left0;
    s32 left1;
    s32 bitsUsed;
    u32 bits;
    u8 *out;
    u8 *src0;
    u8 *src1;
    u8 from1;
    u8 from0;
    u8 rest0;
    u8 rest1;

    bits = mask;
    out = dst;
    src0 = run0;
    src1 = run1;
    left0 = count;
    left1 = left0;
    bitsUsed = 0;
merge:
    bitsUsed += 1;
    if (bits & 1) {
        from1 = *src1;
        left1 -= 1;
        src1 += 1;
        *out = from1;
        out += 1;
    } else {
        from0 = *src0;
        left0 -= 1;
        src0 += 1;
        *out = from0;
        out += 1;
    }
    bits = bits >> 1U;
    if ((left0 != 0) && (left1 != 0)) {
        goto merge;
    }
    if (left0 != 0) {
        do {
            rest0 = *src0;
            left0 -= 1;
            src0 += 1;
            *out = rest0;
            out += 1;
        } while (left0 != 0);
    } else if (left1 != 0) {
        do {
            rest1 = *src1;
            left1 -= 1;
            src1 += 1;
            *out = rest1;
            out += 1;
        } while (left1 != 0);
    }
    return bitsUsed;
}

#pragma push
#pragma scheduling on
/* Huffman decoder over a BitReader8011 stream. Reads a 4-bit selector code, writes the two
   table values lbl_80329DA8[code] / lbl_802F6990[code] to *arg1 / *arg2, then decodes a
   16-byte permutation into arg3 (using mergePermutationRuns to merge run pairs). arg0 is the reader,
   whose next/value/count are updated on exit. */
void decodePermutation16(s32 readerRaw, s32 outA, s32 outB, s32 permRaw) {
    u8 buffers[0x20];
    const u8 *streamPtr;
    u32 bitBuf;
    u32 bitCount;
    u32 var_r28;
    s32 temp_r0;
    s32 temp_r5_14;
    s32 temp_r5_15;
    s32 var_ctr;
    s32 var_ctr_2;
    u32 var_ctr_3;
    u32 selector;
    u8 *var_r3;
    s32 temp_r4_2;
    s32 temp_r4_3;
    u32 var_r0_6;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r4_3;
    u32 temp_r7;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r4;
    u32 temp_r5;
    u32 var_r0;
    u32 var_r7;
    u32 mask;
    u32 var_r8_inner;
    u32 temp_r9;

    void *arg0 = (void *)readerRaw;
    s32 *arg1 = (s32 *)outA;
    s32 *arg2 = (s32 *)outB;
    u8 *arg3 = (u8 *)permRaw;

    bitCount = ((BitReader8011 *)arg0)->count;
    streamPtr = (const u8 *)((BitReader8011 *)arg0)->next;
    bitBuf = ((BitReader8011 *)arg0)->value;
    if (bitCount < 4U) {
        var_r0 = (*(u32 *)streamPtr);
        temp_r7 = 4 - bitCount;
        streamPtr += 4;
        temp_r3 = var_r0 << bitCount;
        bitCount += 0x1C;
        temp_r3_2 = bitBuf | temp_r3;
        bitBuf = var_r0 >> temp_r7;
        selector = temp_r3_2 & 0xF;
    } else {
        selector = bitBuf & 0xF;
        bitBuf = bitBuf >> 4U;
        bitCount -= 4;
    }
    var_r7 = ((volatile u32 *)lbl_80329DA8)[selector];
    temp_r0 = ((volatile u8 *)lbl_802F6990)[selector];
    *(volatile s32 *)arg1 = var_r7;
    *(volatile s32 *)arg2 = temp_r0;
    if (selector == 0) {
        for (var_ctr = 0; var_ctr < 16; var_ctr++)
            arg3[var_ctr] = (s8)var_ctr;
    } else {
        if (bitCount == 0) {
            var_r0 = (*(u32 *)streamPtr);
            bitCount = 0x1F;
            streamPtr += 4;
            bitBuf = var_r0 >> 1U;
        } else {
            var_r0 = bitBuf;
            bitBuf = bitBuf >> 1U;
            bitCount = bitCount - 1;
        }
        if (!(var_r0 & 1)) {
            if (bitCount < 2U) {
                temp_r4 = (*(u32 *)streamPtr);
                streamPtr += 4;
                var_r28 = (bitBuf | (temp_r4 << bitCount)) & 3;
                bitBuf = temp_r4 >> (2 - bitCount);
                bitCount = bitCount + 0x1E;
            } else {
                var_r28 = bitBuf & 3;
                bitBuf = bitBuf >> 2U;
                bitCount = bitCount - 2;
            }
            if (var_r28 == 0) {
                var_r4 = 0;
                for (var_ctr = 0; var_ctr < 4; var_ctr++) {
                    if (bitCount == 0) {
                        var_r0 = (*(u32 *)streamPtr);
                        bitCount = 0x1F;
                        streamPtr += 4;
                        bitBuf = var_r0 >> 1U;
                    } else {
                        var_r0 = bitBuf;
                        bitBuf = bitBuf >> 1U;
                        bitCount = bitCount - 1;
                    }
                    if (var_r0 & 1) {
                        *(arg3 + var_r4) = var_r4 + 1;
                        (*(s8 *)((s8 *)((arg3 + var_r4)) + (1))) = var_r4;
                    } else {
                        *(arg3 + var_r4) = var_r4;
                        (*(s8 *)((s8 *)((arg3 + var_r4)) + (1))) = (s8) (var_r4 + 1);
                    }
                    temp_r4_2 = var_r4 + 2;
                    if (bitCount == 0) {
                        var_r0 = (*(u32 *)streamPtr);
                        bitCount = 0x1F;
                        streamPtr += 4;
                        bitBuf = var_r0 >> 1U;
                    } else {
                        var_r0 = bitBuf;
                        bitBuf = bitBuf >> 1U;
                        bitCount = bitCount - 1;
                    }
                    if (var_r0 & 1) {
                        *(arg3 + temp_r4_2) = temp_r4_2 + 1;
                        (*(s8 *)((s8 *)((arg3 + temp_r4_2)) + (1))) = temp_r4_2;
                    } else {
                        *(arg3 + temp_r4_2) = temp_r4_2;
                        (*(s8 *)((s8 *)((arg3 + temp_r4_2)) + (1))) = (s8) (temp_r4_2 + 1);
                    }
                    var_r4 = temp_r4_2 + 2;
                }
            } else {
                var_r3 = (u8 *)buffers;
                var_r4_2 = 0;
                for (var_ctr_2 = 0; var_ctr_2 < 4; var_ctr_2++) {
                    if (bitCount == 0) {
                        var_r0 = (*(u32 *)streamPtr);
                        bitCount = 0x1F;
                        streamPtr += 4;
                        bitBuf = var_r0 >> 1U;
                    } else {
                        var_r0 = bitBuf;
                        bitBuf = bitBuf >> 1U;
                        bitCount = bitCount - 1;
                    }
                    if (var_r0 & 1) {
                        (*(s8 *)((s8 *)(var_r3) + (0))) = var_r4_2 + 1;
                        (*(s8 *)((s8 *)(var_r3) + (1))) = var_r4_2;
                    } else {
                        (*(s8 *)((s8 *)(var_r3) + (0))) = var_r4_2;
                        (*(s8 *)((s8 *)(var_r3) + (1))) = (s8) (var_r4_2 + 1);
                    }
                    temp_r4_3 = var_r4_2 + 2;
                    if (bitCount == 0) {
                        var_r0 = (*(u32 *)streamPtr);
                        bitCount = 0x1F;
                        streamPtr += 4;
                        bitBuf = var_r0 >> 1U;
                    } else {
                        var_r0 = bitBuf;
                        bitBuf = bitBuf >> 1U;
                        bitCount = bitCount - 1;
                    }
                    if (var_r0 & 1) {
                        (*(s8 *)((s8 *)(var_r3) + (2))) = (s8) (temp_r4_3 + 1);
                        (*(s8 *)((s8 *)(var_r3) + (3))) = temp_r4_3;
                    } else {
                        (*(s8 *)((s8 *)(var_r3) + (2))) = temp_r4_3;
                        (*(s8 *)((s8 *)(var_r3) + (3))) = (s8) (temp_r4_3 + 1);
                    }
                    var_r3 += 4;
                    var_r4_2 = temp_r4_3 + 2;
                }
                if (var_r28 == 1U) {
                    if (bitCount < 3U) {
                        temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 7;
                    } else {
                        temp_r3 = bitBuf & 7;
                    }
                    temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(arg3), (u8 *)(buffers + 0), (u8 *)(buffers + 2), 2);
                    if (bitCount < temp_r3) {
                        temp_r5 = (*(u32 *)streamPtr);
                        streamPtr += 4;
                        bitBuf = temp_r5 >> (temp_r3 - bitCount);
                        bitCount = (bitCount + 0x20) - temp_r3;
                    } else {
                        bitBuf = bitBuf >> temp_r3;
                        bitCount = bitCount - temp_r3;
                    }
                    if (bitCount < 3U) {
                        temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 7;
                    } else {
                        temp_r3 = bitBuf & 7;
                    }
                    temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(arg3 + 4), (u8 *)(buffers + 4), (u8 *)(buffers + 6), 2);
                    if (bitCount < temp_r3) {
                        temp_r5 = (*(u32 *)streamPtr);
                        streamPtr += 4;
                        bitBuf = temp_r5 >> (temp_r3 - bitCount);
                        bitCount = (bitCount + 0x20) - temp_r3;
                    } else {
                        bitBuf = bitBuf >> temp_r3;
                        bitCount = bitCount - temp_r3;
                    }
                    if (bitCount < 3U) {
                        temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 7;
                    } else {
                        temp_r3 = bitBuf & 7;
                    }
                    temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(arg3 + 8), (u8 *)(buffers + 8), (u8 *)(buffers + 10), 2);
                    if (bitCount < temp_r3) {
                        temp_r5 = (*(u32 *)streamPtr);
                        streamPtr += 4;
                        bitBuf = temp_r5 >> (temp_r3 - bitCount);
                        bitCount = (bitCount + 0x20) - temp_r3;
                    } else {
                        bitBuf = bitBuf >> temp_r3;
                        bitCount = bitCount - temp_r3;
                    }
                    if (bitCount < 3U) {
                        temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 7;
                    } else {
                        temp_r3 = bitBuf & 7;
                    }
                    temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(arg3 + 0xC), (u8 *)(buffers + 12), (u8 *)(buffers + 14), 2);
                    if (bitCount < temp_r3) {
                        temp_r5 = (*(u32 *)streamPtr);
                        streamPtr += 4;
                        bitBuf = temp_r5 >> (temp_r3 - bitCount);
                        bitCount = (bitCount + 0x20) - temp_r3;
                    } else {
                        bitBuf = bitBuf >> temp_r3;
                        bitCount = bitCount - temp_r3;
                    }
                } else {
                    if (bitCount < 3U) {
                        temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 7;
                    } else {
                        temp_r3 = bitBuf & 7;
                    }
                    temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(buffers + 16), (u8 *)(buffers + 0), (u8 *)(buffers + 2), 2);
                    if (bitCount < temp_r3) {
                        temp_r5 = (*(u32 *)streamPtr);
                        streamPtr += 4;
                        bitBuf = temp_r5 >> (temp_r3 - bitCount);
                        bitCount = (bitCount + 0x20) - temp_r3;
                    } else {
                        bitBuf = bitBuf >> temp_r3;
                        bitCount = bitCount - temp_r3;
                    }
                    if (bitCount < 3U) {
                        temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 7;
                    } else {
                        temp_r3 = bitBuf & 7;
                    }
                    temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(buffers + 20), (u8 *)(buffers + 4), (u8 *)(buffers + 6), 2);
                    if (bitCount < temp_r3) {
                        temp_r5 = (*(u32 *)streamPtr);
                        streamPtr += 4;
                        bitBuf = temp_r5 >> (temp_r3 - bitCount);
                        bitCount = (bitCount + 0x20) - temp_r3;
                    } else {
                        bitBuf = bitBuf >> temp_r3;
                        bitCount = bitCount - temp_r3;
                    }
                    if (bitCount < 3U) {
                        temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 7;
                    } else {
                        temp_r3 = bitBuf & 7;
                    }
                    temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(buffers + 24), (u8 *)(buffers + 8), (u8 *)(buffers + 10), 2);
                    if (bitCount < temp_r3) {
                        temp_r5 = (*(u32 *)streamPtr);
                        streamPtr += 4;
                        bitBuf = temp_r5 >> (temp_r3 - bitCount);
                        bitCount = (bitCount + 0x20) - temp_r3;
                    } else {
                        bitBuf = bitBuf >> temp_r3;
                        bitCount = bitCount - temp_r3;
                    }
                    if (bitCount < 3U) {
                        temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 7;
                    } else {
                        temp_r3 = bitBuf & 7;
                    }
                    temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(buffers + 28), (u8 *)(buffers + 12), (u8 *)(buffers + 14), 2);
                    if (bitCount < temp_r3) {
                        temp_r5 = (*(u32 *)streamPtr);
                        streamPtr += 4;
                        bitBuf = temp_r5 >> (temp_r3 - bitCount);
                        bitCount = (bitCount + 0x20) - temp_r3;
                    } else {
                        bitBuf = bitBuf >> temp_r3;
                        bitCount = bitCount - temp_r3;
                    }
                    if (var_r28 == 2U) {
                        if (bitCount < 7U) {
                            temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 0x7F;
                        } else {
                            temp_r3 = bitBuf & 0x7F;
                        }
                        temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(arg3), (u8 *)(buffers + 16), (u8 *)(buffers + 20), 4);
                        if (bitCount < temp_r3) {
                            temp_r5 = (*(u32 *)streamPtr);
                            streamPtr += 4;
                            bitBuf = temp_r5 >> (temp_r3 - bitCount);
                            bitCount = (bitCount + 0x20) - temp_r3;
                        } else {
                            bitBuf = bitBuf >> temp_r3;
                            bitCount = bitCount - temp_r3;
                        }
                        if (bitCount < 7U) {
                            temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 0x7F;
                        } else {
                            temp_r3 = bitBuf & 0x7F;
                        }
                        temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(arg3 + 8), (u8 *)(buffers + 24), (u8 *)(buffers + 28), 4);
                        if (bitCount < temp_r3) {
                            temp_r5 = (*(u32 *)streamPtr);
                            streamPtr += 4;
                            bitBuf = temp_r5 >> (temp_r3 - bitCount);
                            bitCount = (bitCount + 0x20) - temp_r3;
                        } else {
                            bitBuf = bitBuf >> temp_r3;
                            bitCount = bitCount - temp_r3;
                        }
                    } else {
                        if (bitCount < 7U) {
                            temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 0x7F;
                        } else {
                            temp_r3 = bitBuf & 0x7F;
                        }
                        temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(buffers + 0), (u8 *)(buffers + 16), (u8 *)(buffers + 20), 4);
                        if (bitCount < temp_r3) {
                            temp_r5 = (*(u32 *)streamPtr);
                            streamPtr += 4;
                            bitBuf = temp_r5 >> (temp_r3 - bitCount);
                            bitCount = (bitCount + 0x20) - temp_r3;
                        } else {
                            bitBuf = bitBuf >> temp_r3;
                            bitCount = bitCount - temp_r3;
                        }
                        if (bitCount < 7U) {
                            temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 0x7F;
                        } else {
                            temp_r3 = bitBuf & 0x7F;
                        }
                        temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(buffers + 8), (u8 *)(buffers + 24), (u8 *)(buffers + 28), 4);
                        if (bitCount < temp_r3) {
                            temp_r5 = (*(u32 *)streamPtr);
                            streamPtr += 4;
                            bitBuf = temp_r5 >> (temp_r3 - bitCount);
                            bitCount = (bitCount + 0x20) - temp_r3;
                        } else {
                            bitBuf = bitBuf >> temp_r3;
                            bitCount = bitCount - temp_r3;
                        }
                        if (bitCount < 0xFU) {
                            temp_r3 = (bitBuf | ((*(u32 *)streamPtr) << bitCount)) & 0x7FFF;
                        } else {
                            temp_r3 = bitBuf & 0x7FFF;
                        }
                        temp_r3 = mergePermutationRuns(temp_r3, (u8 *)(arg3), (u8 *)(buffers + 0), (u8 *)(buffers + 8), 8);
                        if (bitCount < temp_r3) {
                            temp_r5 = (*(u32 *)streamPtr);
                            streamPtr += 4;
                            bitBuf = temp_r5 >> (temp_r3 - bitCount);
                            bitCount = (bitCount + 0x20) - temp_r3;
                        } else {
                            bitBuf = bitBuf >> temp_r3;
                            bitCount = bitCount - temp_r3;
                        }
                    }
                }
            }
        } else {
            if (bitCount < 3U) {
                temp_r4 = (*(u32 *)streamPtr);
                streamPtr += 4;
                var_r8_inner = (bitBuf | (temp_r4 << bitCount)) & 7;
                bitBuf = temp_r4 >> (3 - bitCount);
                bitCount = bitCount + 0x1D;
            } else {
                var_r8_inner = bitBuf & 7;
                bitBuf = bitBuf >> 3U;
                bitCount = bitCount - 3;
            }
            mask = 0xFFFF;
            for (var_ctr_3 = 0; var_ctr_3 <= var_r8_inner; var_ctr_3++) {
                if (bitCount < 4U) {
                    temp_r9 = (*(u32 *)streamPtr);
                    temp_r0 = 4 - bitCount;
                    streamPtr += 4;
                    temp_r5_14 = temp_r9 << bitCount;
                    bitCount += 0x1C;
                    temp_r5_15 = bitBuf | temp_r5_14;
                    bitBuf = temp_r9 >> temp_r0;
                    var_r0_6 = temp_r5_15 & 0xF;
                } else {
                    var_r0_6 = bitBuf & 0xF;
                    bitBuf = bitBuf >> 4U;
                    bitCount -= 4;
                }
                arg3[var_ctr_3] = var_r0_6;
                mask &= ~(1 << var_r0_6);
            }
            var_r3 = arg3 + var_r8_inner;
            var_r4_3 = 0;
            do {
                if (mask & 1) {
                    *++var_r3 = var_r4_3;
                }
                mask >>= 1;
                var_r4_3++;
            } while (mask != 0);
        }
    }
    ((BitReader8011 *)arg0)->next = (u32 *)streamPtr;
    ((BitReader8011 *)arg0)->value = bitBuf;
    ((BitReader8011 *)arg0)->count = (u32)bitCount;
}
/* Decode one Bink band pattern from the shared bitstream into `band`: pattern pointer at +0x24, extra bit count at +0x20, 16-byte permutation at +0x10. */ void binkDecodeBandPattern(void* band, void* reader) {
    /* Decode one pattern from the shared bitstream into this table: pattern pointer
     * at +0x24, extra bit count at +0x20, 16-byte permutation at +0x10. */
    decodePermutation16((s32)reader, (s32)((u8*)band + 0x24), (s32)((u8*)band + 0x20), (s32)((u8*)band + 0x10));
}

#pragma pop
/* Decodes 16 entries into workBuffer slices via decodePermutation16, decodes one final entry into objectBase fields, and clears the work-buffer flag at +0x180. */
/* Decode 16 permutation entries from the bit stream into consecutive 0x10-byte slices of the work buffer, then one final entry into the object's fields, and clear the work-buffer flag at +0x180. */ void binkDecodePermTables(s32 objectBase, s32 bitReader, s32 workBuffer) {
    s32 outputPtr = workBuffer;
    register s32 secondTablePtr = workBuffer + 0x100;
    s32 firstTablePtr = workBuffer + 0x140;
    u32 i;
    for (i = 0; i < 0x10; i++) {
        decodePermutation16(bitReader, firstTablePtr, secondTablePtr, outputPtr);
        outputPtr += 0x10;
        secondTablePtr += 4;
        firstTablePtr += 4;
    }
    decodePermutation16(bitReader, objectBase + 0x24, objectBase + 0x20, objectBase + 0x10);
    *(s32 *)(workBuffer + 0x180) = 0;
}

const u8 bandRunLengths[] = {0x04, 0x08, 0x0C, 0x20};
/* Decodes one block of a band (see the BandState8011 layout above decodeBandBlock),
 * publishing the decoded range and advancing the bit reader.  Nothing happens while
 * the previous block is still published ([start, end)).  The block opens with its
 * byte count (countBits wide); a zero count only marks the band empty.  Then one
 * selector bit: 0 decodes Huffman-coded bytes - symbols 0-11 emit a literal byte
 * (symbol[] at band+0x10) and become the run fill value, symbols 12-15 repeat that
 * fill for bandRunLengths[sym - 12] bytes (4/8/12/32), filled a word at a time once
 * aligned; 1 fills the whole block with one 4-bit value via memset. */
void decodeRunLengthBandBlock(void *band, void *reader) {
    u32 *bits;                                   /* next input word */
    u32 value, bitCount, countBits, count;      /* bit-reader state; bytes this block holds */
    u32 code, len, entry, word;                 /* decode temporaries */
    u32 indexBits;                              /* bits of a lookup index */
    struct { u32 value; } maskStorage;          /* (32 - indexBits)-bit symbol-index mask */
    u8 *out;                                    /* where the block is decoded to */
    u32 fill;                                   /* last literal byte, spread to 0xMM MMMMMM for word fills */
    u8 *lookup;                                 /* index -> coded entry (band+0x24) */
    u8 *symbol;                                 /* value of each 4-bit symbol (band+0x10) */
    u8 run;                                     /* bytes a fill symbol repeats */
    u32 sym;                                    /* the decoded symbol byte */
    if (*(u32 *)band != *(u32 *)((u8 *)band + 4)) return;
    bitCount = *(u32 *)((u8 *)reader + 8);
    countBits = *(u32 *)((u8 *)band + 0x28);
    bits = *(u32 **)((u8 *)reader + 4);
    value = *(u32 *)reader;
    /* How many bytes this block holds, refilling the word buffer when short. */
    if (bitCount < countBits) {
        u32 next = *bits++;
        count = (value | (next << bitCount)) & (0xFFFFFFFFU >> (32 - countBits));
        value = next >> (countBits - bitCount);
        bitCount = bitCount + 32 - countBits;
    } else {
        count = value & (0xFFFFFFFFU >> (32 - countBits));
        value >>= countBits;
        bitCount -= countBits;
    }
    if (count != 0) {
        out = *(u8 **)((u8 *)band + 0x2C);
        *(u8 **)band = out;
        *(u8 **)((u8 *)band + 4) = out + count;
        /* The selector bit, refilling the buffer when it ran dry. */
        if (bitCount == 0) { word = *bits++; bitCount = 31; value = word >> 1; }
        else { word = value; value >>= 1; bitCount--; }
        if ((word & 1) == 0) {
            out = *(u8 **)((u8 *)band + 0x2C);
            symbol = (u8 *)band + 0x10;
            lookup = *(u8 **)((u8 *)band + 0x24);
            indexBits = *(u32 *)((u8 *)band + 0x20);
            fill = 0;
            maskStorage.value = 0xFFFFFFFFU >> (32 - indexBits);
            while (count != 0) {
                /* One Huffman symbol: indexBits of table index, then the code length. */
                if (bitCount >= indexBits) {
                    code = value & maskStorage.value;
                    entry = lookup[code];
                    len = entry >> 4;
                    code = entry & 15;
                    sym = symbol[code];
                    value >>= len;
                    bitCount -= len;
                } else {
                    u32 next = *bits;
                    code = (value | (next << bitCount)) & maskStorage.value;
                    entry = lookup[code];
                    sym = symbol[entry & 15];
                    entry >>= 4;
                    if (bitCount >= entry) { value >>= entry; bitCount -= entry; }
                    else { value = next >> (entry - bitCount); bits++; bitCount = bitCount + 32 - entry; }
                }
                if (sym >= 12) {
                    /* Repeat the last literal byte for a coded run. */
                    run = bandRunLengths[sym - 12];
                    sym = fill | (fill << 8);
                    sym |= sym << 16;
                    count -= run;
                    if ((u32)out & 3) {
                        do {
                            *out++ = sym;
                            run--;
                        } while (run != 0);
                        while (run >= 4) {
                            *(u32 *)out = sym;
                            out += 4;
                            run -= 4;
                        }
                        while (run != 0) {
                            *out++ = sym;
                            run--;
                        }
                    } else {
                        do {
                            *(u32 *)out = sym;
                            out += 4;
                            run -= 4;
                        } while (run != 0);
                    }
                } else {
                    *out++ = sym;
                    fill = sym;
                    count--;
                }
            }
        } else {
            /* One 4-bit value repeated over the whole block. */
            if (bitCount < 4) {
                u32 next = *bits++;
                code = (value | (next << bitCount)) & 15;
                value = next >> (4 - bitCount);
                bitCount += 28;
            } else {
                code = value & 15; value >>= 4; bitCount -= 4;
            }
            memset(*(void **)((u8 *)band + 0x2C), code, count);
        }
    } else {
        /* An empty block: publish nothing, but leave the band out of step so the
         * next call knows there is nothing to keep. */
        out = *(u8 **)((u8 *)band + 0x2C);
        *(u8 **)((u8 *)band + 4) = out; *(u8 **)band = out + 4;
    }
    *(u32 **)((u8 *)reader + 4) = bits;
    *(u32 *)reader = value; *(u32 *)((u8 *)reader + 8) = bitCount;
}

/* Decode one band block whose values come from a Huffman tree (node index widths
 * at tree+0x100, child tables at tree+0x140, current node at tree+0x180): each
 * value is a 7-bit magnitude with a sign bit, stored biased by 128.  Nothing is
 * done while the previous block is still published; a negative count memsets the
 * block's first byte over the leftover bytes. */
void decodeSignedTreeBandBlock(void *band, void *reader, void *tree) {
    u32 *in;                                        /* next input word */
    u32 value, bitCount, countBits, node, bit, mask;
    s32 count;                                     /* values this block holds (negative: fill mode) */
    u32 indexBits;                                /* bits of a lookup index */
    u8 *dst, *lookup, *symbol;
    if (*(u32 *)band != *(u32 *)((u8 *)band + 4)) return;
    bitCount = *(u32 *)((u8 *)reader + 8);
    countBits = *(u32 *)((u8 *)band + 0x28);
    in = *(u32 **)((u8 *)reader + 4);
    value = *(u32 *)reader;
    /* How many values this block holds, refilling the word buffer when short. */
    if (bitCount < countBits) {
        u32 next = *in++;
        count = (value | (next << bitCount)) & (0xffffffffU >> (32 - countBits));
        value = next >> (countBits - bitCount);
        bitCount = bitCount + 32 - countBits;
    } else {
        count = value & (0xffffffffU >> (32 - countBits));
        value >>= countBits;
        bitCount -= countBits;
    }
    if (count != 0) {
        dst = *(u8 **)((u8 *)band + 0x2c);
        indexBits = *(u32 *)((u8 *)band + 0x20);
        symbol = (u8 *)band + 0x10;
        lookup = *(u8 **)((u8 *)band + 0x24);
        *(u8 **)band = dst;
        *(u8 **)((u8 *)band + 4) = dst + count;
        node = *(u32 *)((u8 *)tree + 0x180);
        /* The sign bit, refilling the word buffer when it ran dry. */
        if (bitCount == 0) { bit = *in++; value = bit >> 1; bitCount = 31; }
        else { bit = value; value >>= 1; bitCount--; }
        if (bit & 1) count = -20 - count;
        mask = 0xffffffffU >> (32 - indexBits);
        do {
            u32 n = *(u32 *)((u8 *)tree + node * 4 + 0x100);
            u32 tmp;
            count--;
            /* One tree step: n bits of index into this node's child table. */
            if (bitCount >= n) {
                u32 entry = (*(u8 **)((u8 *)tree + node * 4 + 0x140))[value & (0xffffffffU >> (32 - n))];
                node = *((u8 *)tree + node * 16 + (entry & 15));
                entry >>= 4;
                value >>= entry; bitCount -= entry;
            } else {
                u32 next = *in;
                u32 bits = value | (next << bitCount);
                u32 entry = (*(u8 **)((u8 *)tree + node * 4 + 0x140))[bits & (0xffffffffU >> (32 - n))];
                node = *((u8 *)tree + node * 16 + (entry & 15));
                entry >>= 4;
                if (bitCount >= entry) { value >>= entry; bitCount -= entry; }
                else { value = next >> (entry - bitCount); in++; bitCount = bitCount + 32 - entry; }
            }
            /* The band's own lookup: indexBits of index select a 4-bit value. */
            {
                u32 next, entry;
                if (bitCount >= indexBits) {
                    entry = lookup[value & mask];
                    tmp = symbol[entry & 15];
                    entry >>= 4;
                    value >>= entry; bitCount -= entry;
                } else {
                    next = *in;
                    entry = lookup[(value | (next << bitCount)) & mask];
                    tmp = symbol[entry & 15];
                    entry >>= 4;
                    if (bitCount >= entry) { value >>= entry; bitCount -= entry; }
                    else { value = next >> (entry - bitCount); in++; bitCount = bitCount + 32 - entry; }
                }
            }
            /* Tree child and band value join into a signed 7-bit magnitude, stored biased. */
            {
                u32 c = tmp | (node << 4);
                u32 v = c & 127;
                if (c & 128) v = (u8)(-v);
                *dst++ = v + 128;
            }
        } while (count > 0);
        if (count < -22) memset(*(u8 **)((u8 *)band + 0x2c), **(u8 **)((u8 *)band + 0x2c), -(count + 21));
        *(u32 *)((u8 *)tree + 0x180) = node;
    } else {
        dst = *(u8 **)((u8 *)band + 0x2c);
        *(u8 **)((u8 *)band + 4) = dst; *(u8 **)band = dst + 4;
    }
    *(u32 **)((u8 *)reader + 4) = in;
    *(u32 *)reader = value; *(u32 *)((u8 *)reader + 8) = bitCount;
}

#pragma push
#pragma opt_propagation on
/* Decode one band block (group-coded variant): each output byte is the Huffman lookup's symbol nibble ORed with the tree node's nibble; the selector bit negates the count for a negative run. */
void decodeGroupCodedBandBlock(void *band, void *reader, void *workBuffer) {
    u32 *in;
    u32 value, bitCount, countBits, node, bit, mask;
    s32 count;
    u32 width;
    u8 *out, *lookup, *symbol;
    if (*(u32 *)band != *(u32 *)((u8 *)band + 4)) return;
    bitCount = *(u32 *)((u8 *)reader + 8);
    countBits = *(u32 *)((u8 *)band + 0x28);
    in = *(u32 **)((u8 *)reader + 4);
    value = *(u32 *)reader;
    if (bitCount < countBits) {
        u32 next = *in++;
        count = (value | (next << bitCount)) & (0xffffffffU >> (32 - countBits));
        value = next >> (countBits - bitCount);
        bitCount = bitCount + 32 - countBits;
    } else {
        count = value & (0xffffffffU >> (32 - countBits));
        value >>= countBits;
        bitCount -= countBits;
    }
    if (count != 0) {
        out = *(u8 **)((u8 *)band + 0x2c);
        width = *(u32 *)((u8 *)band + 0x20);
        symbol = (u8 *)band + 0x10;
        lookup = *(u8 **)((u8 *)band + 0x24);
        *(u8 **)band = out;
        *(u8 **)((u8 *)band + 4) = out + count;
        node = *(u32 *)((u8 *)workBuffer + 0x180);
        if (bitCount == 0) { bit = *in++; value = bit >> 1; bitCount = 31; }
        else { bit = value; value >>= 1; bitCount--; }
        if (bit & 1) count = -20 - count;
        mask = 0xffffffffU >> (32 - width);
        do {
            u32 n = *(u32 *)((u8 *)workBuffer + node * 4 + 0x100);
            u32 tmp;
            count--;
            if (bitCount >= n) {
                u32 entry = (*(u8 **)((u8 *)workBuffer + node * 4 + 0x140))[value & (0xffffffffU >> (32 - n))];
                node = *((u8 *)workBuffer + node * 16 + (entry & 15));
                entry >>= 4;
                value >>= entry; bitCount -= entry;
            } else {
                u32 next = *in;
                u32 bits = value | (next << bitCount);
                u32 entry = (*(u8 **)((u8 *)workBuffer + node * 4 + 0x140))[bits & (0xffffffffU >> (32 - n))];
                node = *((u8 *)workBuffer + node * 16 + (entry & 15));
                entry >>= 4;
                if (bitCount >= entry) { value >>= entry; bitCount -= entry; }
                else { value = next >> (entry - bitCount); in++; bitCount = bitCount + 32 - entry; }
            }
            {
                u32 next, entry;
                if (bitCount >= width) {
                    entry = lookup[value & mask];
                    tmp = symbol[entry & 15];
                    entry >>= 4;
                    value >>= entry; bitCount -= entry;
                } else {
                    next = *in;
                    entry = lookup[(value | (next << bitCount)) & mask];
                    tmp = symbol[entry & 15];
                    entry >>= 4;
                    if (bitCount >= entry) { value >>= entry; bitCount -= entry; }
                    else { value = next >> (entry - bitCount); in++; bitCount = bitCount + 32 - entry; }
                }
            }
            *out++ = tmp | (node << 4);
        } while (count > 0);
        if (count < -22) memset(*(u8 **)((u8 *)band + 0x2c), **(u8 **)((u8 *)band + 0x2c), -(count + 21));
        *(u32 *)((u8 *)workBuffer + 0x180) = node;
    } else {
        out = *(u8 **)((u8 *)band + 0x2c);
        *(u8 **)((u8 *)band + 4) = out; *(u8 **)band = out + 4;
    }
    *(u32 **)((u8 *)reader + 4) = in;
    *(u32 *)reader = value; *(u32 *)((u8 *)reader + 8) = bitCount;
}
#pragma pop
/* Decode one block of a band whose samples come from a Huffman lookup table,
 * publishing the decoded range and advancing the bit reader. */
void decodeHuffmanBandBlock(void* state, BitReader8011 *reader) {
    /* One band of the stream; see the BandState8011 layout above decodeBandBlock. */
    struct Band {
        u8 *start;      /* 0x00 first value of the published block */
        u8 *end;        /* 0x04 one past its last value */
        u32 valueBits;  /* 0x08 */
        u32 signMask;   /* 0x0C */
        u8 symbol[16];  /* 0x10 value of each 4-bit symbol */
        u32 indexBits;  /* 0x20 bits of a lookup index */
        u8 *lookup;     /* 0x24 index -> coded entry */
        u32 countBits;  /* 0x28 bits of a block's value count */
        u8 *output;     /* 0x2C where the next block is decoded to */
    };
    struct Band *band = (struct Band *)state;
    u32 *in;
    u32 value;
    u32 bitCount;
    u32 countBits;
    u32 count;
    if (band->start == band->end) {
        bitCount = reader->count;
        countBits = band->countBits;
        in = reader->next;
        value = reader->value;
        /* How many values this block holds. */
        if (bitCount < countBits) {
            u32 next = *in;
            count = (0xFFFFFFFFU >> (0x20 - countBits)) & (value | (next << bitCount));
            value = next >> (countBits - bitCount);
            bitCount = bitCount + 0x20 - countBits;
            in++;
        } else {
            bitCount = bitCount - countBits;
            count = value & (0xFFFFFFFFU >> (0x20 - countBits));
            value = value >> countBits;
        }
        if (count != 0) {
            u32 runFlag;
            band->start = band->output;
            band->end = band->output + count;
            /* The coding bit, refilling the buffer when it ran dry. */
            if (bitCount == 0) {
                runFlag = *in;
                bitCount = 0x1F;
                in++;
                value = runFlag >> 1;
            } else {
                runFlag = value;
                value = value >> 1;
                bitCount--;
            }
            if ((runFlag & 1) == 0) {
                struct { u32 value; } maskStorage;
                u32 indexBits = band->indexBits;
                u8 *out = band->output;
                u8 *lookup = band->lookup;
                u8 *symbol = band->symbol;
                maskStorage.value = 0xFFFFFFFFU >> (0x20 - indexBits);
                do {
                    u32 entry;
                    count--;
                    if (bitCount >= indexBits) {
                        entry = lookup[value & maskStorage.value];
                        *out = symbol[entry & 0xF];
                        entry >>= 4;
                        out++;
                        value = value >> entry;
                        bitCount -= entry;
                    } else {
                        u32 next = *in;
                        entry = lookup[maskStorage.value & (value | (next << bitCount))];
                        *out = symbol[entry & 0xF];
                        entry >>= 4;
                        out++;
                        if (bitCount >= entry) {
                            value = value >> entry;
                            bitCount -= entry;
                        } else {
                            value = next >> (entry - bitCount);
                            in++;
                            bitCount = bitCount + 0x20 - entry;
                        }
                    }
                } while (count != 0);
            } else {
                u32 sample;
                /* A 4-bit value, repeated over the whole block. */
                if (bitCount < 4) {
                    u32 next = *in;
                    in++;
                    sample = (value | (next << bitCount)) & 0xF;
                    value = next >> (4 - bitCount);
                    bitCount += 0x1C;
                } else {
                    sample = value & 0xF;
                    value = value >> 4;
                    bitCount -= 4;
                }
                memset(band->output, sample, count);
            }
        } else {
            u8 *out = band->output;
            band->end = out;
            band->start = out + 4;
        }
        reader->next = in;
        reader->value = value;
        reader->count = bitCount;
    }
}

/* Decodes one block of a band of the compressed stream from the bit reader.  As
 * in the sibling band decoders, nothing is done while the previous block is still
 * published ([start, end)).  The block opens with its pair count (countBits wide);
 * a count of zero only marks the band as empty.  Every value is then decoded from
 * TWO back-to-back Huffman codes: each code indexes the band's lookup table, whose
 * entry's low nibble picks a slot of its 16-slot symbol table and whose high nibble
 * is the code width; the two 4-bit results are packed into one byte (first in the
 * low nibble, second in the high). */
/* Decodes one band block from the bit reader: reads the value count, then packs two back-to-back Huffman-decoded 4-bit symbols (low and high nibble) into each output byte, publishing the decoded range. */ void decodePackedHuffmanBandBlock(void *state, void *reader)
{
  u32 outCount;
  u32 value;
  u32 *src;
  u32 fieldMask;
  u32 bitCount;
  u32 indexBits;
  s8 *dst;
  u32 symbolIndex;
  u32 lowNibble;
  u32 entry;
  u32 highNibble;
  u32 firstEntry;
  void *lookup;
  void *symbolTable;
  u32 nextWord;
  u32 nextWord2;
  if ((*((s8 **) (((u8 *) state) + 0))) == (*((s8 **) (((u8 *) state) + 4))))
  {
    bitCount = *((u32 *) (((u8 *) reader) + 8));
    fieldMask = *((u32 *) (((u8 *) state) + 0x28));
    src = *((u32 **) (((u8 *) reader) + 4));
    value = *((u32 *) (((u8 *) reader) + 0));
    if (bitCount < fieldMask)
    {
      u32 word = *src;
      outCount = ((-1U) >> (0x20 - fieldMask)) & (value | (word << bitCount));
      src++;
      value = word >> (fieldMask - bitCount);
      bitCount = (bitCount + 0x20) - fieldMask;
    }
    else
    {
      bitCount = bitCount - fieldMask;
      outCount = value & ((-1U) >> (0x20 - fieldMask));
      value = value >> fieldMask;
    }
    if (outCount != 0)
    {
      dst = *((s8 **) (((u8 *) state) + 0x2C));
      *((s8 **) (((u8 *) state) + 0)) = dst;
      *((s8 **) (((u8 *) state) + 4)) = (s8 *) (dst + outCount);
      lookup = *((void **) (((u8 *) state) + 0x24));
      symbolTable = ((u8 *) state) + 0x10;
      indexBits = *((u32 *) (((u8 *) state) + 0x20));
      fieldMask = (-1U) >> (0x20 - indexBits);
      do
      {
        outCount -= 1;
        if (bitCount >= indexBits)
        {
          firstEntry = *((u8 *) (((u8 *) lookup) + (value & fieldMask)));
          symbolIndex = firstEntry & 0xF;
          firstEntry >>= 4U;
          lowNibble = *((u8 *) (((u8 *) symbolTable) + symbolIndex));
          value = value >> firstEntry;
          bitCount = bitCount - firstEntry;
        }
        else
        {
          nextWord = *src;
          entry = *((u8 *) (((u8 *) lookup) + (fieldMask & (value | (nextWord << bitCount)))));
          symbolIndex = entry & 0xF;
          entry >>= 4U;
          lowNibble = *((u8 *) (((u8 *) symbolTable) + symbolIndex));
          if (bitCount >= entry)
          {
            value = value >> entry;
            bitCount = bitCount - entry;
          }
          else
          {
            value = nextWord >> (entry - bitCount);
            src++;
            bitCount = (bitCount + 0x20) - entry;
          }
        }
        if (bitCount >= indexBits)
        {
          entry = *((u8 *) (((u8 *) lookup) + (value & fieldMask)));
          symbolIndex = entry & 0xF;
          entry >>= 4U;
          highNibble = *((u8 *) (((u8 *) symbolTable) + symbolIndex));
          value = value >> entry;
          bitCount = bitCount - entry;
        }
        else
        {
          nextWord2 = *src;
          entry = *((u8 *) (((u8 *) lookup) + (fieldMask & (value | (nextWord2 << bitCount)))));
          symbolIndex = entry & 0xF;
          entry >>= 4U;
          highNibble = *((u8 *) (((u8 *) symbolTable) + symbolIndex));
          if (bitCount >= entry)
          {
            value = value >> entry;
            bitCount = bitCount - entry;
          }
          else
          {
            value = nextWord2 >> (entry - bitCount);
            src++;
            bitCount = (bitCount + 0x20) - entry;
          }
        }
        *dst = lowNibble | (highNibble * 0x10);
        dst += 1;
      }
      while (outCount != 0);
    }
    else
    {
      dst = *((s8 **) (((u8 *) state) + 0x2C));
      *((s8 **) (((u8 *) state) + 4)) = dst;
      *((s8 **) (((u8 *) state) + 0)) = dst + 4;
    }
    *((u32 **) (((u8 *) reader) + 4)) = src;
    *((u32 *) (((u8 *) reader) + 0)) = value;
    *((u32 *) (((u8 *) reader) + 8)) = bitCount;
  }
}

/* Decodes one block of signed 8-bit values of a band from the bit stream.  As
 * in the other band decoders, nothing is done while the block of the previous
 * call is still published ([start, end)).  The block opens with its value count
 * (countBits wide); a count of zero only marks the band as empty.  One bit then
 * says how the values are stored: cleared, each value is a lookup-table index
 * whose low nibble selects the band's symbol table and whose high nibble is the
 * index' width, and every non-zero symbol is followed by its sign bit; set, a
 * single 4-bit value (again signed) is repeated over the whole block. */
/* Decode one block of signed 8-bit band samples from the bit stream, publishing the decoded range and advancing the reader; handles empty blocks and the repeated-symbol coding mode. */ void decodeSignedBandBlock(void *arg0, BitReader8011 *reader) {
    /* One band of the stream; see the BandState8011 layout above decodeBandBlock. */
    struct Band {
        u8 *start;      /* 0x00 first value of the published block */
        u8 *end;        /* 0x04 one past its last value */
        u32 valueBits;  /* 0x08 */
        u32 signMask;   /* 0x0C */
        u8 symbol[16];  /* 0x10 magnitude of each 4-bit symbol */
        u32 indexBits;  /* 0x20 bits of a lookup index */
        u8 *lookup;     /* 0x24 index -> coded entry */
        u32 countBits;  /* 0x28 bits of a block's value count */
        u8 *output;     /* 0x2C where the next block is decoded to */
    };
    struct Band *band = (struct Band *)arg0;
    u32 *in;
    u32 value, bitCount, fieldBits, count, code, entry = 0, bit;
    u8 *lookup, *table, *dst;
    s32 symbol;
    if (band->start != band->end) return;
    bitCount = reader->count;
    fieldBits = band->countBits;
    in = reader->next;
    value = reader->value;
    /* How many values this block holds. */
    if (bitCount < fieldBits) {
        u32 next = *in++;
        count = (value | (next << bitCount)) & (0xFFFFFFFFU >> (32 - fieldBits));
        value = next >> (fieldBits - bitCount);
        bitCount = bitCount + 32 - fieldBits;
    } else {
        count = value & (0xFFFFFFFFU >> (32 - fieldBits));
        value >>= fieldBits;
        bitCount -= fieldBits;
    }
    if (count != 0) {
        dst = band->output;
        band->start = dst;
        band->end = dst + count;
        /* The coding bit, refilling the buffer when it ran dry. */
        if (bitCount == 0) { bit = *in++; value = bit >> 1; bitCount = 31; }
        else { bit = value; bitCount--; value >>= 1; }
        if ((bit & 1) == 0) {
            /* One value at a time, straight out of the band's symbol table. */
            dst = *(u8 * volatile *)&band->output;
            table = band->symbol;
            lookup = band->lookup;
            fieldBits = band->indexBits;
            do {
                count--;
                if (bitCount >= fieldBits) {
                    code = value & (0xFFFFFFFFU >> (32 - fieldBits)); code = lookup[code]; entry = code >> 4; symbol = code;
                    symbol = table[symbol & 15]; value >>= entry; bitCount -= entry;
                } else {
                    u32 next = *in;
                    code = (value | (next << bitCount)) & (0xFFFFFFFFU >> (32 - fieldBits));
                    entry = lookup[code];
                    symbol = table[entry & 15];
                    entry >>= 4;
                    if (bitCount >= entry) { value >>= entry; bitCount -= entry; }
                    else { value = next >> (entry - bitCount); in++; bitCount = bitCount + 32 - entry; }
                }
                /* A non-zero magnitude is followed by its sign bit. */
                if (symbol != 0) {
                    if (bitCount == 0) { bit = *in++; value = bit >> 1; bitCount = 31; }
                    else { bit = value; bitCount--; value >>= 1; }
                    if (bit & 1) symbol = -symbol;
                }
                *dst++ = symbol;
            } while (count != 0);
        } else {
            /* A 4-bit value, signed, repeated over the whole block. */
            if (bitCount < 4) {
                u32 next = *in++;
                code = (value | (next << bitCount)) & 15;
                value = next >> (4 - bitCount); bitCount += 28;
            } else { code = value & 15; value >>= 4; bitCount -= 4; }
            if (code != 0) {
                if (bitCount == 0) { bit = *in++; value = bit >> 1; bitCount = 31; }
                else { bit = value; bitCount--; value >>= 1; }
                if (bit & 1) code = -code;
            }
            memset(band->output, code, count);
        }
    } else {
        /* An empty block: publish nothing, but leave the band out of step so
         * the next call knows there is nothing to keep. */
        dst = band->output;
        band->end = dst; band->start = dst + 4;
    }
    reader->next = in;
    reader->value = value; reader->count = bitCount;
}

/* One band of the compressed stream that initBandState sets up (see the table of
   bands fn_8011E0B4 builds): [start, end) is the range of samples the last call
   published, output is where the next block is decoded to, and the tables at
   0x10..0x27 turn coded symbols back into values.  0x30 bytes. */
typedef struct {
    /* 0x00 */ s16 *start;         /* first sample of the decoded block */
             s16 *end;             /* one past its last sample */
             u32 sampleBits;       /* 0x08: bits of one sample */
             u32 signMask;         /* 0x0C: 1 << (sampleBits - 1) when the samples carry a sign bit, else 0 */
    /* 0x10 */ u8 symbol[16];      /* value of each 4-bit symbol */
             u32 indexBits;        /* 0x20: bits of a table index */
             u8 *lookup;           /* 0x24: index -> symbol table entry */
             u32 countBits;        /* 0x28: bits of a block's sample count */
    /* 0x2C */ s16 *output;        /* where the next block is decoded to */
} BandState8011;

/* Decodes one block of 16-bit samples of a band from the bit stream.  Nothing is
   done while the block of the previous call is still published ([start, end)).
   The block opens with its sample count (countBits wide); a count of zero only
   marks the band as empty.  The first sample is absolute: sampleBits bits, or
   one bit less plus a sign bit for the signed bands.  The rest comes in groups
   of up to eight samples, each group preceded by its 4-bit delta width: deltas
   of that many bits (again with a sign bit when non-zero) accumulate into the
   previous sample, while a width of zero repeats the current sample for the
   whole group. */
void decodeBandBlock(BandState8011 *band, BitReader8011 *reader) {
    s32 groupSize;
    u32 count;
    u32 *in;
    u32 value;
    u32 bitCount;
    s16 *out;
    s32 sample;
    u32 width, mask, delta, deltaBits, sampleSign, deltaSign;
    s32 remaining;

    if (band->start != band->end) return;
    bitCount = reader->count;
    width = band->countBits;
    in = reader->next;
    value = reader->value;
    /* How many samples this block holds. */
    if (bitCount < width) {
        u32 next = *in++;
        count = (value | (next << bitCount)) & (0xFFFFFFFFU >> (32 - width));
        value = next >> (width - bitCount);
        bitCount = bitCount + 32 - width;
    } else {
        count = value & (0xFFFFFFFFU >> (32 - width));
        value >>= width;
        bitCount -= width;
    }
    if (count != 0) {
        out = band->output;
        /* The first sample, absolute; signed bands store its magnitude one bit
           narrower and follow it with the sign. */
        if (band->signMask != 0) {
            width = band->sampleBits - 1;
            if (bitCount < width) {
                u32 next = *in++;
                sample = (value | (next << bitCount)) & (0xFFFFFFFFU >> (32 - width));
                value = next >> (width - bitCount);
                bitCount = bitCount + 32 - width;
            } else {
                sample = value & (0xFFFFFFFFU >> (32 - width));
                value >>= width;
                bitCount -= width;
            }
            if (sample != 0) {
                if (bitCount == 0) { sampleSign = *in++; bitCount = 31; value = sampleSign >> 1; }
                else { sampleSign = value; value >>= 1; bitCount--; }
                if (sampleSign & 1) sample = -sample;
            }
        } else {
            width = band->sampleBits;
            if (bitCount < width) {
                u32 next = *in++;
                sample = (value | (next << bitCount)) & (0xFFFFFFFFU >> (32 - width));
                value = next >> (width - bitCount);
                bitCount = bitCount + 32 - width;
            } else {
                sample = value & (0xFFFFFFFFU >> (32 - width));
                value >>= width;
                bitCount -= width;
            }
        }
        *out = sample;
        band->start = band->output;
        band->end = band->output + count;
        count--;
        out++;
        /* The remaining samples, in groups of at most eight. */
        while (count != 0) {
            groupSize = 8;
            if (count <= 8) groupSize = (s32)count;
            /* Bits per delta in this group; zero means "repeat this sample". */
            if (bitCount < 4) {
                u32 next = *in++;
                deltaBits = (value | (next << bitCount)) & 15;
                value = next >> (4 - bitCount);
                bitCount = bitCount + 32 - 4;
            } else {
                deltaBits = value & 15;
                value >>= 4;
                bitCount -= 4;
            }
            if (deltaBits != 0) {
                mask = 0xFFFFFFFFU >> (32 - deltaBits);
                remaining = groupSize;
                while (remaining != 0) {
                    remaining--;
                    if (bitCount < deltaBits) {
                        u32 next = *in++;
                        delta = (value | (next << bitCount)) & mask;
                        value = next >> (deltaBits - bitCount);
                        bitCount = bitCount + 32 - deltaBits;
                    } else {
                        delta = value & mask;
                        value >>= deltaBits;
                        bitCount -= deltaBits;
                    }
                    /* A non-zero delta carries its sign in the next bit. */
                    if (delta != 0) {
                        if (bitCount == 0) { u32 w = *in++; bitCount = 31; value = w >> 1; deltaSign = w; }
                        else { deltaSign = value; value >>= 1; bitCount--; }
                        if (deltaSign & 1) delta = -delta;
                    }
                    sample += delta;
                    *out = sample;
                    out++;
                }
            } else {
                /* n samples of the unchanged value. */
                fillSampleBuffer((s32 *)out, (u16)sample, (groupSize + groupSize));
                out = (s16 *)((u8 *)out + (groupSize << 1));
            }
            count -= groupSize;
        }
    } else {
        /* Empty block: nothing for the consumer to take. */
        out = band->output;
        band->end = out;
        band->start = out + 2;
    }
    reader->next = in;
    reader->value = value;
    reader->count = bitCount;
}

/* Plane byte size for a Bink frame buffer: pitch (basePitch*depth/8) plus scaled row data ((depth*scale)*(pixels/8)/8), depth clamped to 8..16, rounded up to 4 bytes. */ s32 binkPlaneByteSize(s32 basePitch, u32 pixelCount, u32 bitDepth, u32 scale) {
    /* Compute an aligned byte size from width/count/bit-depth-like parameters. */
    u32 depth = bitDepth;
    u32 scaledDepth;
    if (depth <= 8U) depth = 8;
    else if (depth < 0x10U) depth = 0x10;
    scaledDepth = depth * scale;
    return (((u32)(basePitch * depth) >> 3) + ((scaledDepth * (pixelCount >> 3)) >> 3) + 3) & 0xFFFFFFFC;
}

/* Compute the nine Bink frame-buffer sizes the decoder keeps at state+0x300..0x320
 * for a frame `width` pixels wide: a full-width and a half-width (chroma) plane at
 * the 4-bit depth, the two 8-bit planes, the two 5-bit planes, the two 16-bit
 * (0xB) planes and the 4-bit masked plane.  Each size is a plane's pitch plus its
 * scaled row data, rounded up to 4 bytes. */
void binkInitPlaneSizes(void *planeSizes, u32 width) {
    s32 *sizes = (s32 *)planeSizes;
    sizes[0] = binkPlaneByteSize(0x200, width, 4, 1);
    sizes[1] = binkPlaneByteSize(0x200, width >> 1, 4, 1);
    sizes[2] = binkPlaneByteSize(0x200, width, 8, 0x40);
    sizes[3] = binkPlaneByteSize(0x200, width, 8, 8);
    sizes[4] = binkPlaneByteSize(0x200, width, 5, 1);
    sizes[5] = binkPlaneByteSize(0x200, width, 5, 1);
    sizes[6] = binkPlaneByteSize(0x200, width, 0xB, 1);
    sizes[7] = binkPlaneByteSize(0x200, width, 0xB, 1);
    sizes[8] = binkPlaneByteSize(0x200, width, 4, 0x30);
}

extern void binkDecodeBandPattern(void *, void *);
extern void decodeSignedTreeBandBlock(void *, void *, void *);
extern void decodeGroupCodedBandBlock(void *, void *, void *);
s32 *fn_8011E0B4(s32 arg0, s32 arg1, s32 width, s32 height, s32 format, s32 *buffers, s32 offset, s32 flags) {
    u8 work[0x450];
    u8 *base = work + 8;
    void (*decode)(void *, void *, void *);
    s32 rowBytes = (format << 3) - width;
    s32 zero = 0;
    ((s32 *)base)[-2] = width;
    ((s32 *)base)[-1] = height;
    *(s32 *)(base + 4) = offset;
    *(s32 *)(base + 0) = zero;
    *(s32 *)(base + 8) = zero;
    *(s32 *)(base + 0x414) = rowBytes;
    decode = (format & 0x8000) ? decodeSignedTreeBandBlock : decodeGroupCodedBandBlock;
    *(void **)(base + 0x408) = (void *)decode;
    initBandState(buffers[0], base + 0x1D0, 0x200, width, 4, 1, 0);
    initBandState(buffers[1], base + 0x1A0, 0x200, (u32)width >> 1, 4, 1, 0);
    initBandState(buffers[2], base + 0x170, 0x200, width, 8, 0x40, 0);
    initBandState(buffers[3], base + 0x140, 0x200, width, 8, 8, 0);
    initBandState(buffers[4], base + 0x110, 0x200, width, 5, 1, 1);
    initBandState(buffers[5], base + 0xE0, 0x200, width, 5, 1, 1);
    initBandState(buffers[6], base + 0xB0, 0x200, width, 0xB, 1, 0);
    initBandState(buffers[7], base + 0x80, 0x200, width, 0xB, 1, 1);
    initBandState(buffers[8], base + 0x50, 0x200, width, 4, 0x30, 0);
    binkDecodeBandPattern(base + 0x1D0, base);
    binkDecodeBandPattern(base + 0x1A0, base);
    binkDecodePermTables((s32)(base + 0x170), (s32)base, (s32)(base + 0x280));
    binkDecodeBandPattern(base + 0x140, base);
    binkDecodeBandPattern(base + 0x110, base);
    binkDecodeBandPattern(base + 0xE0, base);
    binkDecodeBandPattern(base + 0x50, base);
    decode(base + 0x180, base + 0x10, base + 0x290);
    return buffers;
}

extern s32* fn_8011E0B4(s32, s32, s32, s32, s32, s32*, s32, s32);
typedef struct { u32 old; u32 cur; } Idx8011FC2C;
/* Decode the next block of every band group of one frame of the compressed
   sample stream.  `bands` is the decoder's band table: a header holding the
   width and height of the two sample groups (+4/+8 and +0xC/+0x10) and the
   index of the set being filled (+0x14), followed by two 0x30-byte sets.  Each
   set holds, per group, the block that group was last decoded to and that
   block's format: +0x1C/+0x20 for the group written to `blocks`, +0x28/+0x2C
   and +0x34/+0x38 for the two groups of the second size and +0x40/+0x44 for the
   optional group at the head of `blocks`.  The set moves to the other one as
   soon as that one has a block of its own, so fn_8011E0B4 always sees the
   current and the previous value of a group.
   Every block is prefixed by its size in bytes, which is how `block` steps from
   one group to the next; `streams` is the array of nine bit streams a group is
   decoded from.  0x8000 in `flags` keeps the main group's block published
   instead of moving on to the next one, 0x20000 skips the two groups of the
   second size and 0x100000 set in both `flags` and `flags2` adds the optional
   group.  Returns what the last group decoded reported: the main group's byte
   count in words when the two extra groups are skipped. */
/* Decode the next block of each band group in one frame of the compressed sample stream, rotating the band set and writing the decoded blocks into `outBlocks`. */ u32 decodeCompressedFrameBands(void *bandTable, s32 arg1, s32 arg2, s32 *outBlocks, s32 arg4, s32 bitStreams, s32 flags, s32 flags2) {
    extern s32 *fn_8011E0B4();
    u32 result;
    Idx8011FC2C idx;
    u32 next;
    s32 *block;
    s32 *out;
    u32 (*ents)[12] = (u32 (*)[12])bandTable;
    idx.old = ents[0][5];
    next = idx.old ^ 1;
    if ((s32)ents[next][7] != 0) {
        ents[0][5] = next;
    }
    idx.cur = ents[0][5];
    result = 0;
    block = outBlocks;
    if ((flags2 & 0x100000) != 0) {
        if ((flags & 0x100000) != 0) {
            fn_8011E0B4((s32)ents[idx.cur][16], (s32)ents[idx.old][16],
                        (s32)ents[0][1], (s32)ents[0][2],
                        (s32)ents[idx.old][17],
                        outBlocks + 1, arg4, arg1, arg2, 1, bitStreams, flags, &result);
        }
        block = (s32 *)((u8 *)block + *block);
    }
    result = 0;
    if ((flags & 0x8000) == 0) block++;
    out = fn_8011E0B4((s32)ents[idx.cur][7], (s32)ents[idx.old][7],
                      (s32)ents[0][1], (s32)ents[0][2],
                      (s32)ents[idx.old][8],
                      block, arg4, arg1, arg2, 1, bitStreams, flags, &result);
    if ((flags & 0x8000) == 0) {
        out = (s32 *)((u8 *)block + *(volatile s32 *)((u8 *)block - 4) - 4);
    }
    result >>= 2;
    if ((flags & 0x20000) == 0) {
        out = fn_8011E0B4((s32)ents[idx.cur][10], (s32)ents[idx.old][10],
                          (s32)ents[0][3], (s32)ents[0][4],
                          (s32)ents[idx.old][11],
                          out, arg4, arg1, arg2, 2, bitStreams, flags, &result);
        result = 0;
        fn_8011E0B4((s32)ents[idx.cur][13], (s32)ents[idx.old][13],
                    (s32)ents[0][3], (s32)ents[0][4],
                    (s32)ents[idx.old][14],
                    out, arg4, arg1, arg2, 2, bitStreams, flags, &result);
    }
    return result;
}

void fn_8011FE20(u32 **arg0, u32 arg1) {
    void *newBuffer;
    void *newSizes;
    u32 rounded;
    u32 base;
    u32 extra;
    u32 baseRem;
    u32 rem;
    if (lbl_80559950 == gAxfxBufferCount) {
        newBuffer = axfxAllocBlock(lbl_80559950 << 4);
        newSizes = (u8 *)newBuffer + (lbl_80559950 << 3);
        memcpy(newBuffer, gAxfxBufferPtrs, lbl_80559950 << 2);
        memcpy(newSizes, gAxfxBufferSizes, lbl_80559950 << 2);
        lbl_80559950 <<= 1;
        if (lbl_80559950 != 0x40) {
            axfxFreeBlock(gAxfxBufferPtrs);
        }
        gAxfxBufferPtrs = (void **)newBuffer;
        gAxfxBufferSizes = (u32 *)newSizes;
    }
    base = (u32)gAxfxPendingSize;
    rounded = arg1 + 0x1F;
    baseRem = (base >> 5) & 0x1F;
    rem = (rounded >> 5) & 0x1F;
    extra = (baseRem + 0x21 - rem) & 0x1F;
    arg1 = rounded & ~0x1F;
    arg1 += extra << 5;
    gAxfxPendingSize = (void *)(base + arg1);
    gAxfxBufferSizes[gAxfxBufferCount] = arg1;
    gAxfxBufferPtrs[gAxfxBufferCount++] = arg0;
}

extern void *gAxfxPendingSize;
extern void *gAxfxAllocHook;
extern void *gAxfxFreeHook;
extern u32 gAxfxBufferCount;
extern void **gAxfxBufferPtrs;
extern u32 *gAxfxBufferSizes;
void *axfxGetPendingSize(void) {
    /* Pending AXFX sub-allocation base: where the next registered sub-buffer will start. */
    return gAxfxPendingSize;
}

/* Allocate one AX block large enough for a 32-byte-aligned caller region of baseSize
   bytes plus every AXFX sub-buffer request registered since the last call, then publish
   each request's start pointer and clear the request list. */
void *axfxAllocBufferBlock(s32 baseSize) {
    u32 alignedSize = (baseSize + 0x1F) & ~0x1F;
    void *block = axfxAllocBlock((s32)gAxfxPendingSize + alignedSize);
    gAxfxPendingSize = 0;
    if (block != NULL) {
        u32 i;
        u8 *subBuffer = (u8 *)block + alignedSize;
        for (i = 0; i < gAxfxBufferCount; i++) {
            *(void **)gAxfxBufferPtrs[i] = subBuffer;
            subBuffer += gAxfxBufferSizes[i];
        }
    }
    gAxfxBufferCount = 0;
    return block;
}

/* Install the custom allocator and free hooks used by the 32-byte-aligned
   AXFX allocator (axfxAllocBlock) and deallocator (axfxFreeBlock). */
void axfxSetMemoryHooks(void *allocHook, void *freeHook) {
    gAxfxAllocHook = allocHook;
    gAxfxFreeHook = freeHook;
}

extern void *malloc(u32);
extern void free(void *);
/* Allocates a 32-byte-aligned block of size+0x40 bytes via the custom alloc hook (mode 3) or malloc (mode 0), storing the alignment pad, mode and free hook below the pointer it returns. */ void *axfxAllocBlock(s32 size) {
    s32 rawBlock;
    u8 alignPad;
    u32 allocMode;
    s32 block;

    /* Allocate arg0+0x40 bytes via custom allocator hook (mode 3) or malloc (mode 0),
       return a 32-byte-aligned pointer with metadata stored before it. */
    if (size == 0 || (u32)(size + 0x10000) == 0xFFFF) return 0;
    if (gAxfxAllocHook != 0) {
        block = ((s32 (*)(s32))gAxfxAllocHook)(size + 0x40);
        if (block != 0) {
            if (block == -1) return 0;
            allocMode = 3;
            goto got_memory;
        }
    }
    block = (s32)malloc(size + 0x40);
    if (block == 0) return 0;
    allocMode = 0;
got_memory:
    rawBlock = block;
    alignPad = 0x40 - (rawBlock & 0x1F);
    block += alignPad;
    *((u8 *)block - 1) = alignPad;
    *((u8 *)block - 2) = allocMode;
    if (allocMode == 3) *(void **)(block - 8) = gAxfxFreeHook;
    return (void *)block;
}

/* Free hook installed by axfxSetMemoryHooks alongside the alloc hook
   gAxfxAllocHook; axfxAllocBlock records it in the header of every block it takes
   from that hook so it can still be released after the hook is replaced. */
typedef void (*FreeHook)(void *block);

/* Release a block handed out by the 32-byte aligned allocator axfxAllocBlock.
 * That allocator leaves a small header just below the pointer it returns:
 *   -1 : bytes it added to the raw block to reach the alignment
 *   -2 : allocation mode -- 3 = custom allocator hook gAxfxAllocHook, 0 = malloc
 *   -8 : the free hook (gAxfxFreeHook) that was installed when the block was
 *        allocated, stored there only for mode 3
 * Subtracting the first of those gets back to the raw block, which goes back to
 * whichever allocator owns it. */
/* Frees a block from axfxAllocBlock using the header just below the returned pointer (alignment padding, mode, free hook). */ void axfxFreeBlock(void *block) {
    u8 *data = block;
    if (data == 0) return;
    if (data[-2] == 3) {
        ((FreeHook)*(void **)(data - 8))(data - data[-1]);
    } else {
        free(data - data[-1]);
    }
}

void fn_80120834(s32, s32 *, f32 *);
void buildFFTTrigTable(s32, s32 *, f32 *);
void fftForwardTransform(s32, void *, s32, s32, void *);
void fftInverseRadix4Core(s32, void *, s32, s32, void *);
void fftRealForwardFold(s32, s32, s32, s32);
void fftFinalCombine(s32, f32 *, s32, f32 *);
/* Ooura in-place real FFT: sizes twiddle/work tables as needed, runs the forward or inverse stage passes by length, then applies the final two-point combine. */ void fftReal(s32 length, s32 direction, f32 *data, s32 table, s32 work) {
    /* Dispatch FFT-like forward/inverse passes: ensure twiddle/work sizes, run stage routines by length/direction, and apply final 2-point combine. */
    s32 size1;
    s32 size2;
    f32 temp_f1;
    f32 temp_f2;

    size1 = *(s32 *)table;
    if (length > size1 * 4) {
        size1 = length >> 2;
        fn_80120834(size1, (s32 *)table, (f32 *)work);
    }
    size2 = *(s32 *)(table + 4);
    if (length > size2 * 4) {
        size2 = length >> 2;
        buildFFTTrigTable(size2, (s32 *)table, (f32 *)((u8 *)work + size1 * 4));
    }
    if (direction >= 0) {
        if (length > 4) {
            fftForwardTransform(length, data, table + 8, size1, (void *)work);
            fftRealForwardFold(length, (s32)data, size2, (s32)((u8 *)work + size1 * 4));
        } else if (length == 4) {
            fftForwardTransform(length, data, table + 8, size1, (void *)work);
        }
        {
            f32 second;
            f32 first;
            f32 difference;
            first = data[0];
            second = data[1];
            difference = first - second;
            data[1] = difference;
            data[0] = first + second;
        }
        return;
    }
    temp_f2 = data[0];
    temp_f1 = lbl_80561210 * (temp_f2 - data[1]);
    data[1] = temp_f1;
    data[0] = temp_f2 - temp_f1;
    if (length > 4) {
        fftFinalCombine(length, data, size2, (f32 *)((u8 *)work + size1 * 4));
        fftInverseRadix4Core(length, data, table + 8, size1, (void *)work);
    } else if (length == 4) {
        fftInverseRadix4Core(length, data, table + 8, size1, (void *)work);
    }
}

void fftRealPairFold(s32, f32 *, s32, f32 *);
/* Ooura in-place real FFT/DCT of count floats in data: sign >= 0 is forward,
 * sign < 0 is inverse.  info holds the twiddle/cosine table sizes and a
 * bit-reversal map; work holds the tables.  fn_80120834/buildFFTTrigTable build them,
 * fftForwardTransform/fftInverseRadix4Core are the complex-FFT stages, and fftRealForwardFold/
 * fftFinalCombine/fftRealPairFold are the real-FFT folds; the two-point passes apply
 * the DCT symmetry. */
/* Ooura in-place real FFT/DCT: size twiddle/cosine tables in info/work, then apply sign-selected DCT symmetry passes over data. */ void fftDct(s32 count, s32 sign, f32 *samples, s32 params, s32 tables) {
    s32 twiddleLen;
    s32 cosLen;
    s32 i;
    f32 endValue;
    f32 first;

    twiddleLen = *(s32 *)params;
    if (count > twiddleLen * 4) {
        twiddleLen = count >> 2;
        fn_80120834(twiddleLen, (s32 *)params, (f32 *)tables);
    }
    cosLen = *(s32 *)(params + 4);
    if (count > cosLen) {
        cosLen = count;
        buildFFTTrigTable(count, (s32 *)params, (f32 *)tables + twiddleLen);
    }
    if (sign < 0) {
        endValue = *(f32 *)((u8 *)samples + (count - 1) * 4);
        for (i = count - 2; i >= 2; i -= 2) {
            samples[i + 1] = samples[i] - samples[i - 1];
            samples[i] = samples[i] + samples[i - 1];
        }
        first = samples[0];
        samples[1] = first - endValue;
        samples[0] = first + endValue;
        if (count > 4) {
            fftFinalCombine(count, samples, cosLen, (f32 *)tables + twiddleLen);
            fftInverseRadix4Core(count, samples, params + 8, twiddleLen, (void *)tables);
        } else if (count == 4) {
            fftInverseRadix4Core(count, samples, params + 8, twiddleLen, (void *)tables);
        }
    }
    fftRealPairFold(count, samples, cosLen, (f32 *)tables + twiddleLen);
    if (sign >= 0) {
        if (count > 4) {
            fftForwardTransform(count, samples, params + 8, twiddleLen, (void *)tables);
            fftRealForwardFold(count, (s32)samples, cosLen, (s32)((f32 *)tables + twiddleLen));
        } else if (count == 4) {
            fftForwardTransform(count, samples, params + 8, twiddleLen, (void *)tables);
        }
        endValue = samples[0] - samples[1];
        samples[0] = samples[0] + samples[1];
        for (i = 2; i < count; i += 2) {
            samples[i - 1] = samples[i] - samples[i + 1];
            samples[i] = samples[i] + samples[i + 1];
        }
        *(f32 *)((u8 *)samples + (count - 1) * 4) = endValue;
    }
}

void fn_80120834(s32 n, s32 *info, f32 *table)
{
  register s32 i;
  register s32 stage;
  s32 half;
  s32 j;
  f32 endpoint;
  f32 angle;
  f32 angle2;
  f32 stage_scale;
  f32 stage_zero;
  info[0] = n;
  info[1] = 1;
  if (n <= 2)
  {
    return;
  }
  half = n >> 1;
  angle = lbl_80561214 / ((f32) half);
  endpoint = (f32) cos((f64) (angle * ((f32) half)));
  table[0] = lbl_80561218;
  table[1] = endpoint;
  if (half >= 4)
  {
    f32 first = (f32) cos((f64) (lbl_8056121C * angle));
    f32 second_angle = lbl_80561220 * angle;
    table[2] = lbl_80561210 / first;
    table[3] = lbl_80561210 / ((f32) cos((f64) second_angle));
  }
  angle2 = lbl_80561224 * angle;
  for (i = 4; i < half; i += 4)
  {
    table[i + 0] = (f32) cos((f64) (angle * ((f32) i)));
    table[i + 1] = (f32) sin((f64) (angle * ((f32) i)));
    table[i + 2] = (f32) cos((f64) (angle2 * ((f32) i)));
    table[i + 3] = (f32) sin((f64) (angle2 * ((f32) i)));
  }

  stage_scale = lbl_80561210;
  stage_zero = lbl_80561218;
  i = 0;
  while (half > 2)
  {
    f32 *stagep;
    stage = i + half;
    half >>= 1;
    stagep = table + stage;
    stagep[0] = stage_zero;
    (table + stage)[1] = endpoint;
    if (half >= 4)
    {
      f32 source_a = table[i + 4];
      f32 source_b = table[i + 6];
      stagep[2] = stage_scale / source_a;
      stagep[3] = stage_scale / source_b;
    }
    if (half > 4)
    {
      u8 *src = (u8 *) (table + i);
      s32 offset = 0x20;
      u8 *dst = (u8 *) (stagep + 4);
      for (j = 0; j < ((half - 1) >> 2); j++)
      {
        f32 t1 = *((f32 *) ((src + offset) + 4));
        f32 t2 = *((f32 *) (((u8 *) (table + i)) + (offset + 8)));
        f32 t0 = *((f32 *) (src + offset));
        f32 t3 = *((f32 *) ((src + offset) + 12));
        *((f32 *) (dst + 4)) = t1;
        *((f32 *) (dst + 0)) = t0;
        *((f32 *) (dst + 8)) = t2;
        *((f32 *) (dst + 12)) = t3;
        offset += 0x20;
        dst += 0x10;
      }

    }
    i = stage;
  }

}

extern f64 cos(f64);
extern f64 sin(f64);
extern f32 lbl_80561210;
extern f32 lbl_80561214;
extern f64 lbl_80561228;
/* Builds the FFT's sine/cosine lookup table for n samples: header[1]=n, table[0]=cos(pi/4), table[half]=0.5*cos(pi/4), and for 1<=i<half stores 0.5*cos(angle*i) in table[i] and 0.5*sin(angle*i) in table[n-i], where angle=(pi/4)/half. */ void buildFFTTrigTable(s32 n, s32 *header, f32 *table) {
    /* Builds a trig lookup table for length arg0: stores cos(π/2*i/half)*0.5
       in arg2[i] and sin(π/2*i/half)*0.5 in arg2[arg0-i] for i in [1,half). */
    s32 i;
    s32 half;
    f32 scale;
    f32 angleStep;
    f32 cosHalf;

    header[1] = n;
    if (n <= 1) return;
    half = n >> 1;
    angleStep = lbl_80561214 / (f32)half;
    cosHalf = (f32)cos((f64)(angleStep * (f32)half));
    scale = lbl_80561210;
    table[0] = cosHalf;
    table[half] = scale * cosHalf;
    for (i = 1; i < half; i++) {
        table[i] = scale * (f32)cos((f64)(angleStep * (f32)i));
        table[n - i] = scale * (f32)sin((f64)(angleStep * (f32)i));
    }
}

extern void fn_80121C68(s32, void *, void *);
extern void fftSplitRecursive(s32, void *, s32, void *);
extern void fftSplitRecursiveMirror(s32, void *, s32, void *);
extern void fftSplitFlatLoops(s32, void *, s32, void *);
extern void fftSplitCore(s32, void *, s32, void *);
extern void fftBitReverse(s32, s32, void *);
extern void fn_80123E98(void *, void *);
extern void bitReverseFFTBuffer(void *);
extern void fftSplitDirectKernel(void *, void *);
extern void reorderFFT16ResultFwd(void *);
extern void fftFixed8(void *);
extern void fftRadix2Butterfly(void *);
/* Run the forward radix-4 complex FFT over `length` floats in `samples` (in place): prepare twiddles, pick a bulk or fixed-size stage path by length, then bit-reverse the result through scratch table `ip`. */ void fftForwardTransform(register s32 length, register void *samples, register s32 ip, register s32 nw, register void *w) {
    /* Dispatches to size-specific transform/copy helpers based on element count:
     * for large counts (>0x20) computes a quarter-size, prepares data, runs one
     * of several bulk paths, then finalizes; for medium/small counts uses the
     * corresponding fixed-size helpers. */
    register s32 quarter;
    if (length > 0x20) {
        quarter = length >> 2;
        fn_80121C68(length, samples, (u8 *)w + (nw - quarter) * 4);
        if (length > 0x200) {
            fftSplitRecursive(quarter, samples, nw, w);
            fftSplitRecursiveMirror(quarter, (u8 *)samples + quarter * 4, nw, w);
            fftSplitRecursive(quarter, (u8 *)samples + quarter * 8, nw, w);
            fftSplitRecursive(quarter, (u8 *)samples + ((quarter * 3) << 2), nw, w);
        } else if (quarter > 0x20) {
            fftSplitFlatLoops(length, samples, nw, w);
        } else {
            fftSplitCore(length, samples, nw, w);
        }
        fftBitReverse(length, ip, samples);
    } else if (length > 8) {
        if (length == 0x20) {
            fn_80123E98(samples, (u8 *)w + (nw - 8) * 4);
            bitReverseFFTBuffer(samples);
        } else {
            fftSplitDirectKernel(samples, w);
            reorderFFT16ResultFwd(samples);
        }
    } else {
        if (length == 8) {
            fftFixed8(samples);
        } else if (length == 4) {
            fftRadix2Butterfly(samples);
        }
    }
}

/* fn_80121400(n, s32 *map, f32 *data) reads its 3rd argument from r4 only:
 * the slot above it (sp+0x10) is never loaded, so callers may pass any type
 * there -- fftInverseRadix4Core hands it the int `mode` and still matches. */
extern void fn_80121400(s32, s32 *, f32 *);
extern void reorderFFT32Result(void *);
extern void reorderFFT16Result(void *);
extern void fftInverseFixed8(void *);
extern void fn_80122518(s32, u8 *, void *);
/* Run one inverse radix-4 complex FFT stage over count floats, recursing or using fixed-size butterflies, then permute into natural order. */ void fftInverseRadix4Core(register s32 count, register void *data, register s32 bitReverseTable, register s32 twiddleLen, register void *twiddles) {
    /* Inverse-direction half of the recursive radix-4 complex FFT (Ooura-style)
     * that ddct/dcdft run on n floats in `a`, i.e. n/2 re/im samples.  `w` is the
     * twiddle table, `nw` its length in floats, `ip` the caller's bit-reversal
     * scratch table (ip + 2 of the caller's int array).  fftForwardTransform is the
     * forward twin; each helper used here has the forward-sign partner that one
     * calls instead.
     *
     * n > 32: one twiddled butterfly stage over the whole array (fn_80122518,
     * taking its twiddles from w + nw - n/4), then the four quarters of n/4
     * floats transformed -- recursively through fftSplitRecursive/fftSplitRecursiveMirror while
     * n > 512, by the flat loops fftSplitFlatLoops once n/4 > 32 and fftSplitCore below
     * that -- and last the bit-reversal permutation with conjugation
     * (fn_80121400, bitrv2conj), which puts the decimation-in-frequency result
     * back in natural order.
     * n == 32 and n == 16: their fixed butterfly (fn_80123E98, fftSplitDirectKernel)
     * followed by the fixed permutation that orders it.
     * n == 8 and n == 4: a single stage of four (fftInverseFixed8) or two
     * (fftRadix2Butterfly) samples. */
    register s32 m;
    if (count > 0x20) {
        m = count >> 2;
        fn_80122518(count, (u8 *)data, (u8 *)twiddles + (twiddleLen - m) * 4);
        if (count > 0x200) {
            fftSplitRecursive(m, data, twiddleLen, twiddles);
            fftSplitRecursiveMirror(m, (u8 *)data + m * 4, twiddleLen, twiddles);
            fftSplitRecursive(m, (u8 *)data + m * 8, twiddleLen, twiddles);
            fftSplitRecursive(m, (u8 *)data + ((m * 3) << 2), twiddleLen, twiddles);
        } else if (m > 0x20) {
            fftSplitFlatLoops(count, data, twiddleLen, twiddles);
        } else {
            fftSplitCore(count, data, twiddleLen, twiddles);
        }
        fn_80121400(count, (s32 *)bitReverseTable, (f32 *)data);
    } else if (count > 8) {
        if (count == 0x20) {
            fn_80123E98(data, (u8 *)twiddles + (twiddleLen - 8) * 4);
            reorderFFT32Result(data);
        } else {
            fftSplitDirectKernel(data, twiddles);
            reorderFFT16Result(data);
        }
    } else {
        if (count == 8) {
            fftInverseFixed8(data);
        } else if (count == 4) {
            fftRadix2Butterfly(data);
        }
    }
}

/*
 * fftBitReverse - put the complex samples of a in bit-reversed order, the
 * in-place reordering the radix-4/split-radix FFT stages around it expect.
 *
 * `n` is the number of floats in `a` (so n/2 complex samples, stored as
 * re/im pairs), and `ip` is the caller's scratch table of at least n/2
 * entries: this fills it with the bit-reversal offsets (ip[0] = 0, then each
 * level copies the level above with the current half-width added) and then
 * swaps a[j] with a[bitrev(j)] through it.  The two loops are the two shapes
 * of n: n == 4^k leaves four blocks of samples per index, so a swap at index j
 * has three partners (j + m2, j + 2*m2, j + 3*m2), while n == 2 * 4^k leaves
 * only two blocks and one partner.  Samples at 2*k and 2*k+m2 are swapped with
 * their own partner and need no ip lookup.
 */
void fftBitReverse(s32 n, s32 ip_arg, void *a_arg) {
    s32 *ip = (s32 *)ip_arg; /* bit-reversal offsets, one per complex sample */
    float *a = (float *)a_arg; /* the samples, as re/im pairs */
    int j, j1, k, k1, l, m, m2;
    float xr, xi, yr, yi; /* the sample at j1 and the one at k1 */

    /* Bit-reversal table: level m holds the offsets of the samples whose
       reversed index has log2(m) bits, each level adding the next half width. */
    ip[0] = 0;
    l = n;
    m = 1;
    while ((m << 3) < l) {
        l >>= 1;
        for (j = 0; j < m; j++) {
            ip[m + j] = ip[j] + l;
        }
        m <<= 1;
    }
    m2 = 2 * m; /* stride between the blocks of samples, in floats */
    if ((m << 3) == l) {
        /* n is a power of four: four blocks of samples per index. */
        for (k = 0; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1 = 2 * j + ip[k];
                k1 = 2 * k + ip[j];
                xr = a[j1]; xi = a[j1 + 1]; yr = a[k1]; yi = a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
                j1 += m2;
                k1 += 2 * m2;
                xr = a[j1]; xi = a[j1 + 1]; yr = a[k1]; yi = a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
                j1 += m2;
                k1 -= m2;
                xr = a[j1]; xi = a[j1 + 1]; yr = a[k1]; yi = a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
                j1 += m2;
                k1 += 2 * m2;
                xr = a[j1]; xi = a[j1 + 1]; yr = a[k1]; yi = a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
            }
            /* The diagonal sample and the one a block over are each other's. */
            j1 = 2 * k + m2 + ip[k];
            k1 = j1 + m2;
            xr = a[j1]; xi = a[j1 + 1]; yr = a[k1]; yi = a[k1 + 1];
            a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
        }
    } else {
        /* n is twice a power of four: two blocks of samples per index. */
        for (k = 1; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1 = 2 * j + ip[k];
                k1 = 2 * k + ip[j];
                xr = a[j1]; xi = a[j1 + 1]; yr = a[k1]; yi = a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
                j1 += m2;
                k1 += m2;
                xr = a[j1]; xi = a[j1 + 1]; yr = a[k1]; yi = a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
            }
        }
    }
}

#pragma push
#pragma use_lmw_stmw off
void fn_80121400(s32 n, s32 *map, f32 *data) {
    s32 *ip = map;
    f32 *a = data;
    int j, j1, j2, k, k1, l, m, m2;
    float xr, xi, yr, yi;
    int temp;
    ip[0] = 0;
    l = n;
    m = 1;
    while ((m << 3) < l) {
        l >>= 1;
        for (j = 0; j < m; j++) {
            temp = m + j;
            ip[temp] = ip[j] + l;
        }
        m <<= 1;
    }
    m2 = 2 * m;
    if ((m << 3) == l) {
        for (k = 0; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1 = 2 * j + ip[k];
                k1 = 2 * k + ip[j];
                xr = a[j1]; xi = -a[j1 + 1];
                yr = a[k1]; yi = -a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
                j1 += m2;
                k1 += 2 * m2;
                xr = a[j1]; xi = -a[j1 + 1];
                yr = a[k1]; yi = -a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
                j1 += m2;
                k1 -= m2;
                xr = a[j1]; xi = -a[j1 + 1];
                yr = a[k1]; yi = -a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
                j1 += m2;
                k1 += 2 * m2;
                xr = a[j1]; xi = -a[j1 + 1];
                yr = a[k1]; yi = -a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
            }
            j1 = 2 * k + ip[k];
            j2 = j1 + m2;
            l = j2 + m2;
            l += m2;
            a[j1 + 1] = -a[j1 + 1];
            xr = a[j2]; xi = -a[j2 + 1];
            yr = a[l - m2]; yi = -a[l - m2 + 1];
            a[j2] = yr; a[j2 + 1] = yi;
            a[l - m2] = xr; a[l - m2 + 1] = xi;
            a[l + 1] = -a[l + 1];
        }
    } else {
        a[1] = -a[1];
        a[m2 + 1] = -a[m2 + 1];
        for (k = 1; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1 = 2 * j + ip[k];
                k1 = 2 * k + ip[j];
                xr = a[j1]; xi = -a[j1 + 1];
                yr = a[k1]; yi = -a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
                j1 += m2;
                k1 += m2;
                xr = a[j1]; xi = -a[j1 + 1];
                yr = a[k1]; yi = -a[k1 + 1];
                a[j1] = yr; a[j1 + 1] = yi; a[k1] = xr; a[k1 + 1] = xi;
            }
            j1 = 2 * k + ip[k];
            a[j1 + 1] = -a[j1 + 1];
            a[j1 + m2 + 1] = -a[j1 + m2 + 1];
        }
    }
}
#pragma pop
/* In-place bit-reversal of the 16 complex values in a 32-point FFT buffer;
 * each value is a real/imaginary float pair. */
void bitReverseFFTBuffer(void *buffer) {
    f32 *buf = (f32 *)buffer;
    f32 c1re = buf[2], c1im = buf[3], c2re = buf[4], c2im = buf[5];
    f32 c3re = buf[6], c3im = buf[7], c4re = buf[8], c4im = buf[9];
    f32 c5re = buf[10], c5im = buf[11], c7re = buf[14], c7im = buf[15];
    f32 c8re = buf[16], c8im = buf[17], c10re = buf[20], c10im = buf[21];
    f32 c11re = buf[22], c11im = buf[23], c12re = buf[24], c12im = buf[25];
    f32 c13re = buf[26], c13im = buf[27], c14re = buf[28], c14im = buf[29];
    buf[2] = c8re; buf[3] = c8im;
    buf[4] = c4re; buf[5] = c4im;
    buf[6] = c12re; buf[7] = c12im;
    buf[8] = c2re; buf[9] = c2im;
    buf[10] = c10re; buf[11] = c10im;
    buf[14] = c14re; buf[15] = c14im;
    buf[16] = c1re; buf[17] = c1im;
    buf[20] = c5re; buf[21] = c5im;
    buf[22] = c13re; buf[23] = c13im;
    buf[24] = c3re; buf[25] = c3im;
    buf[26] = c11re; buf[27] = c11im;
    buf[28] = c7re; buf[29] = c7im;
}

// Fixed output-ordering permutation for the n == 32 inverse-FFT butterfly
// (fn_80123E98).  `a` holds 16 complex samples as re/im float pairs; the
// butterfly leaves them in an internal order, so this shuffles the 15 samples
// after sample 0 (offsets 0x08..0x7C) into natural order.  Sample 0 (offsets
// 0x00/0x04) is already correct and is left alone.  Each aXX temporary holds
// the value read from a + 0xXX so the in-place move can be done from registers.
/* Reorder the 15 trailing complex samples of a 32-point inverse FFT result from butterfly order into natural order in place; sample 0 is already correct. */ void reorderFFT32Result(void *samples) {
    f32 a08, a0C, a10, a14, a18, a1C, a20, a24, a28, a2C;
    f32 a30, a34, a38, a3C, a40, a44, a48, a4C, a50, a54;
    f32 a58, a5C, a60, a64, a68, a6C, a70, a74, a78, a7C;
    a08 = *(f32 *)((unsigned char *)samples + 8);
    a40 = *(f32 *)((unsigned char *)samples + 0x40);
    a78 = *(f32 *)((unsigned char *)samples + 0x78);
    a0C = *(f32 *)((unsigned char *)samples + 0xC);
    a44 = *(f32 *)((unsigned char *)samples + 0x44);
    a7C = *(f32 *)((unsigned char *)samples + 0x7C);
    a10 = *(f32 *)((unsigned char *)samples + 0x10);
    a38 = *(f32 *)((unsigned char *)samples + 0x38);
    a48 = *(f32 *)((unsigned char *)samples + 0x48);
    a60 = *(f32 *)((unsigned char *)samples + 0x60);
    a68 = *(f32 *)((unsigned char *)samples + 0x68);
    a28 = *(f32 *)((unsigned char *)samples + 0x28);
    a30 = *(f32 *)((unsigned char *)samples + 0x30);
    a50 = *(f32 *)((unsigned char *)samples + 0x50);
    a58 = *(f32 *)((unsigned char *)samples + 0x58);
    a18 = *(f32 *)((unsigned char *)samples + 0x18);
    a20 = *(f32 *)((unsigned char *)samples + 0x20);
    a70 = *(f32 *)((unsigned char *)samples + 0x70);
    a14 = *(f32 *)((unsigned char *)samples + 0x14);
    a3C = *(f32 *)((unsigned char *)samples + 0x3C);
    a4C = *(f32 *)((unsigned char *)samples + 0x4C);
    a64 = *(f32 *)((unsigned char *)samples + 0x64);
    a6C = *(f32 *)((unsigned char *)samples + 0x6C);
    a2C = *(f32 *)((unsigned char *)samples + 0x2C);
    a34 = *(f32 *)((unsigned char *)samples + 0x34);
    a54 = *(f32 *)((unsigned char *)samples + 0x54);
    a5C = *(f32 *)((unsigned char *)samples + 0x5C);
    a1C = *(f32 *)((unsigned char *)samples + 0x1C);
    a24 = *(f32 *)((unsigned char *)samples + 0x24);
    a74 = *(f32 *)((unsigned char *)samples + 0x74);
    *(f32 *)((unsigned char *)samples + 8) = a78;
    *(f32 *)((unsigned char *)samples + 0xC) = a7C;
    *(f32 *)((unsigned char *)samples + 0x10) = a38;
    *(f32 *)((unsigned char *)samples + 0x14) = a3C;
    *(f32 *)((unsigned char *)samples + 0x18) = a58;
    *(f32 *)((unsigned char *)samples + 0x1C) = a5C;
    *(f32 *)((unsigned char *)samples + 0x20) = a18;
    *(f32 *)((unsigned char *)samples + 0x24) = a1C;
    *(f32 *)((unsigned char *)samples + 0x28) = a68;
    *(f32 *)((unsigned char *)samples + 0x2C) = a6C;
    *(f32 *)((unsigned char *)samples + 0x30) = a28;
    *(f32 *)((unsigned char *)samples + 0x34) = a2C;
    *(f32 *)((unsigned char *)samples + 0x38) = a48;
    *(f32 *)((unsigned char *)samples + 0x3C) = a4C;
    *(f32 *)((unsigned char *)samples + 0x40) = a08;
    *(f32 *)((unsigned char *)samples + 0x44) = a0C;
    *(f32 *)((unsigned char *)samples + 0x48) = a70;
    *(f32 *)((unsigned char *)samples + 0x4C) = a74;
    *(f32 *)((unsigned char *)samples + 0x50) = a30;
    *(f32 *)((unsigned char *)samples + 0x54) = a34;
    *(f32 *)((unsigned char *)samples + 0x58) = a50;
    *(f32 *)((unsigned char *)samples + 0x5C) = a54;
    *(f32 *)((unsigned char *)samples + 0x60) = a10;
    *(f32 *)((unsigned char *)samples + 0x64) = a14;
    *(f32 *)((unsigned char *)samples + 0x68) = a60;
    *(f32 *)((unsigned char *)samples + 0x6C) = a64;
    *(f32 *)((unsigned char *)samples + 0x70) = a20;
    *(f32 *)((unsigned char *)samples + 0x74) = a24;
    *(f32 *)((unsigned char *)samples + 0x78) = a40;
    *(f32 *)((unsigned char *)samples + 0x7C) = a44;
}

/* Forward-FFT fixed 16-point permutation: swaps float pairs 2,3<->8,9 and 6,7<->12,13 in place. */ void reorderFFT16ResultFwd(void *data) {
    /* Swap pairs of floats within a 16-float block (indices 2,3<->8,9 and 6,7<->12,13). */
    f32 *p = (f32 *)data;
    f32 a, c, e, g, b, d, f, h;
    a = p[2]; c = p[3]; e = p[6]; g = p[7];
    b = p[8]; d = p[9]; f = p[12]; h = p[13];
    p[2] = b; p[3] = d; p[6] = f; p[7] = h;
    p[8] = a; p[9] = c; p[12] = e; p[13] = g;
}

/* Reorder 16 floats at arg0+0x08..0x3C: permute the 8 (re,im) pairs by index 6,2,4,0,5,1,3. */
void reorderFFT16Result(void *data) {
    f32 p0a, p0b, p1a, p1b, p2a, p2b, p3a, p3b;
    f32 p4a, p4b, p5a, p5b, p6a, p6b;

    p0a = *(f32 *)((u8 *)data + 8);
    p0b = *(f32 *)((u8 *)data + 0xc);
    p1a = *(f32 *)((u8 *)data + 0x10);
    p1b = *(f32 *)((u8 *)data + 0x14);
    p2a = *(f32 *)((u8 *)data + 0x18);
    p2b = *(f32 *)((u8 *)data + 0x1c);
    p3a = *(f32 *)((u8 *)data + 0x20);
    p3b = *(f32 *)((u8 *)data + 0x24);
    p4a = *(f32 *)((u8 *)data + 0x28);
    p4b = *(f32 *)((u8 *)data + 0x2c);
    p5a = *(f32 *)((u8 *)data + 0x30);
    p5b = *(f32 *)((u8 *)data + 0x34);
    p6a = *(f32 *)((u8 *)data + 0x38);
    p6b = *(f32 *)((u8 *)data + 0x3c);

    *(f32 *)((u8 *)data + 8) = p6a;
    *(f32 *)((u8 *)data + 0xc) = p6b;
    *(f32 *)((u8 *)data + 0x10) = p2a;
    *(f32 *)((u8 *)data + 0x14) = p2b;
    *(f32 *)((u8 *)data + 0x18) = p4a;
    *(f32 *)((u8 *)data + 0x1c) = p4b;
    *(f32 *)((u8 *)data + 0x20) = p0a;
    *(f32 *)((u8 *)data + 0x24) = p0b;
    *(f32 *)((u8 *)data + 0x28) = p5a;
    *(f32 *)((u8 *)data + 0x2c) = p5b;
    *(f32 *)((u8 *)data + 0x30) = p1a;
    *(f32 *)((u8 *)data + 0x34) = p1b;
    *(f32 *)((u8 *)data + 0x38) = p3a;
    *(f32 *)((u8 *)data + 0x3c) = p3b;
}

extern float lbl_80561218;
extern float lbl_80561230;
void fn_80121C68(s32 arg0, void *arg1, void *arg2)
{
  f64 sp20;
  f64 sp18;
  f32 sp14;
  f32 sp10;
  f32 spC;
  f32 sp8;
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f10;
  f32 temp_f10_10;
  f32 temp_f10_11;
  f32 temp_f10_12;
  f32 temp_f10_13;
  f32 temp_f10_14;
  f32 temp_f10_2;
  f32 temp_f10_3;
  f32 temp_f10_4;
  f32 temp_f10_5;
  f32 temp_f10_6;
  f32 temp_f10_7;
  f32 temp_f10_8;
  f32 temp_f10_9;
  f32 temp_f11;
  f32 temp_f11_2;
  f32 temp_f11_3;
  f32 temp_f11_4;
  f32 temp_f11_5;
  f32 temp_f11_6;
  f32 temp_f11_7;
  f32 temp_f11_8;
  f32 temp_f12;
  f32 temp_f12_2;
  f32 temp_f12_3;
  f32 temp_f12_4;
  f32 temp_f12_5;
  f32 temp_f12_6;
  f32 temp_f13;
  f32 temp_f13_2;
  f32 temp_f13_3;
  f32 temp_f13_4;
  f32 temp_f13_5;
  f32 temp_f13_6;
  f32 temp_f14;
  f32 temp_f14_2;
  f32 temp_f14_3;
  f32 temp_f14_4;
  f32 temp_f14_5;
  f32 temp_f14_6;
  f32 temp_f14_7;
  f32 temp_f15;
  f32 temp_f15_2;
  f32 temp_f15_3;
  f32 temp_f15_4;
  f32 temp_f15_5;
  f32 temp_f15_6;
  f32 temp_f15_7;
  f32 temp_f15_8;
  f32 temp_f16;
  f32 temp_f16_2;
  f32 temp_f16_3;
  f32 temp_f16_4;
  f32 temp_f16_5;
  f32 temp_f16_6;
  f32 temp_f17;
  f32 temp_f17_2;
  f32 temp_f17_3;
  f32 temp_f17_4;
  f32 temp_f17_5;
  f32 temp_f18;
  f32 temp_f18_2;
  f32 temp_f18_3;
  f32 temp_f18_4;
  f32 temp_f19;
  f32 temp_f19_2;
  f32 temp_f19_3;
  f32 temp_f19_4;
  f32 temp_f1;
  f32 temp_f1_2;
  f32 temp_f1_3;
  f32 temp_f1_4;
  f32 temp_f20;
  f32 temp_f20_2;
  f32 temp_f20_3;
  f32 temp_f21;
  f32 temp_f21_2;
  f32 temp_f22;
  f32 temp_f23;
  f32 temp_f24;
  f32 temp_f25;
  f32 temp_f25_2;
  f32 temp_f25_3;
  f32 temp_f26;
  f32 temp_f26_2;
  f32 temp_f27;
  f32 temp_f27_2;
  f32 temp_f28;
  f32 temp_f28_2;
  f32 temp_f28_3;
  f32 temp_f29;
  f32 temp_f29_2;
  f32 temp_f2;
  f32 temp_f2_2;
  f32 temp_f2_3;
  f32 temp_f2_4;
  f32 temp_f2_5;
  f32 temp_f30;
  f32 temp_f30_2;
  f32 temp_f31;
  f32 temp_f31_2;
  f32 temp_f3;
  f32 temp_f3_2;
  f32 temp_f3_3;
  f32 temp_f3_4;
  f32 temp_f3_5;
  f32 temp_f4;
  f32 temp_f4_2;
  f32 temp_f4_3;
  f32 temp_f4_4;
  f32 temp_f4_5;
  f32 temp_f4_6;
  f32 temp_f4_7;
  f32 temp_f5;
  f32 temp_f5_2;
  f32 temp_f5_3;
  f32 temp_f5_4;
  f32 temp_f5_5;
  f32 temp_f5_6;
  f32 temp_f5_7;
  f32 temp_f5_8;
  f32 temp_f6;
  f32 temp_f6_2;
  f32 temp_f6_3;
  f32 temp_f6_4;
  f32 temp_f6_5;
  f32 temp_f6_6;
  f32 temp_f7;
  f32 temp_f7_10;
  f32 temp_f7_11;
  f32 temp_f7_12;
  f32 temp_f7_13;
  f32 temp_f7_14;
  f32 temp_f7_2;
  f32 temp_f7_3;
  f32 temp_f7_4;
  f32 temp_f7_5;
  f32 temp_f7_6;
  f32 temp_f7_7;
  f32 temp_f7_8;
  f32 temp_f7_9;
  f32 temp_f8;
  f32 temp_f8_10;
  f32 temp_f8_11;
  f32 temp_f8_12;
  f32 temp_f8_13;
  f32 temp_f8_14;
  f32 temp_f8_15;
  f32 temp_f8_16;
  f32 temp_f8_2;
  f32 temp_f8_3;
  f32 temp_f8_4;
  f32 temp_f8_5;
  f32 temp_f8_6;
  f32 temp_f8_7;
  f32 temp_f8_8;
  f32 temp_f8_9;
  f32 temp_f9;
  f32 temp_f9_10;
  f32 temp_f9_11;
  f32 temp_f9_12;
  f32 temp_f9_13;
  f32 temp_f9_2;
  f32 temp_f9_3;
  f32 temp_f9_4;
  f32 temp_f9_5;
  f32 temp_f9_6;
  f32 temp_f9_7;
  f32 temp_f9_8;
  f32 temp_f9_9;
  f32 var_f6;
  s32 temp_r0;
  s32 temp_r0_2;
  
  s32 temp_r0_4;
  s32 temp_r10;
  s32 temp_r10_2;
  s32 temp_r10_3;
  s32 temp_r10_5;
  s32 temp_r10_6;
  s32 temp_r11;
  s32 temp_r11_2;
  s32 temp_r11_3;
  s32 temp_r11_5;
  s32 temp_r11_6;
  s32 temp_r12;
  s32 temp_r12_2;
  s32 temp_r12_4;
  s32 temp_r12_5;
  s32 temp_r25;
  s32 temp_r25_3;
  s32 temp_r25_4;
  s32 temp_r26;
  s32 temp_r26_2;
  s32 temp_r26_4;
  s32 temp_r27;
  s32 temp_r27_2;
  s32 temp_r28;
  s32 temp_r28_2;
  s32 temp_r29;
  
  s32 temp_r30;
  s32 temp_r30_2;
  s32 temp_r31;
  s32 temp_r3;
  s32 temp_r5;
  s32 temp_r5_2;
  s32 temp_r6;
  s32 temp_r6_3;
  s32 temp_r6_4;
  s32 temp_r6_6;
  s32 temp_r7;
  s32 temp_r7_2;
  s32 temp_r7_3;
  s32 temp_r8;
  s32 temp_r8_2;
  s32 temp_r8_3;
  s32 temp_r9;
  s32 var_r3;
  u32 var_ctr;
  void *temp_r10_4;
  void *temp_r11_4;
  void *temp_r12_3;
  void *temp_r25_2;
  void *temp_r26_3;
  void *temp_r6_2;
  void *temp_r6_5;
  u8 *var_r27;
  u8 *var_r5;
  var_r5 = arg2;
  temp_r9 = arg0 >> 3;
  temp_r26 = (arg0 * 2) & 0xFFFFFFF0;
  temp_r8 = temp_r9 * 2;
  temp_r11 = arg0 & 0xFFFFFFF8;
  temp_r7 = temp_r9 - 2;
  temp_r25 = ((temp_r9 * 4) + 1) * 4;
  temp_r12_2 = (temp_r9 * 6) * 4;
  temp_r6 = (temp_r8 + 1) * 4;
  temp_f2 = *((f32 *) (((char *) arg1) + 0));
  temp_f1 = *((f32 *) (((char *) arg1) + temp_r26));
  temp_r10 = ((temp_r9 * 6) + 1) * 4;
  temp_f5 = *((f32 *) (((char *) arg1) + 4));
  temp_f0 = *((f32 *) (((char *) arg1) + temp_r25));
  temp_f6 = temp_f2 + temp_f1;
  temp_f8 = temp_f2 - temp_f1;
  temp_f4 = *((f32 *) (((char *) arg1) + temp_r11));
  temp_f3 = *((f32 *) (((char *) arg1) + temp_r12_2));
  temp_f7 = temp_f5 + temp_f0;
  temp_f5_2 = temp_f5 - temp_f0;
  temp_f2_2 = *((f32 *) (((char *) arg1) + temp_r6));
  temp_f9 = temp_f4 + temp_f3;
  temp_f1_2 = *((f32 *) (((char *) arg1) + temp_r10));
  temp_f11 = temp_f4 - temp_f3;
  sp10 = lbl_80561218;
  temp_f12 = temp_f2_2 - temp_f1_2;
  var_r27 = ((u8 *) arg1) + 8;
  temp_f10 = temp_f2_2 + temp_f1_2;
  spC = lbl_80561230;
  var_r3 = 2;
  *((f32 *) (((char *) arg1) + 0)) = (f32) (temp_f6 + temp_f9);
  var_f6 = spC;
  spC = var_f6;
  *((f32 *) (((char *) arg1) + 4)) = (f32) (temp_f7 + temp_f10);
  *((f32 *) (((char *) arg1) + temp_r11)) = temp_f6 - temp_f9;
  *((f32 *) (((char *) arg1) + temp_r6)) = temp_f7 - temp_f10;
  *((f32 *) (((char *) arg1) + temp_r26)) = temp_f8 - temp_f12;
  *((f32 *) (((char *) arg1) + temp_r25)) = temp_f5_2 + temp_f11;
  *((f32 *) (((char *) arg1) + temp_r12_2)) = temp_f8 + temp_f12;
  *((f32 *) (((char *) arg1) + temp_r10)) = temp_f5_2 - temp_f11;
  sp8 = lbl_80561218;
  temp_f1_3 = *((f32 *) (((char *) var_r5) + 0xC));
  sp14 = *((f32 *) (((char *) var_r5) + 4));
  temp_f0_2 = *((f32 *) (((char *) var_r5) + 8));
  var_ctr = ((u32) (temp_r7 + 1)) >> 2U;
  if ((temp_r7 > 2) != 0U)
  {
    do
    {
      temp_r11_2 = var_r3 + temp_r8;
      temp_f5_3 = *((f32 *) (((char *) var_r27) + 0));
      temp_r0 = temp_r11_2 + temp_r8;
      temp_f24 = *((f32 *) (((char *) var_r5) + 0x18));
      temp_f26 = *((f32 *) (((char *) var_r5) + 0x1C));
      temp_r12_3 = ((u8 *) arg1) + (temp_r0 * 4);
      temp_r0_2 = temp_r11_2 * 4;
      temp_r25_2 = ((u8 *) arg1) + ((temp_r0 + temp_r8) * 4);
      temp_f4_2 = *((f32 *) (((char *) temp_r12_3) + 0));
      temp_f12_2 = *((f32 *) (((char *) arg1) + temp_r0_2));
      temp_r6_2 = ((u8 *) arg1) + temp_r0_2;
      temp_f11_2 = *((f32 *) (((char *) temp_r25_2) + 0));
      temp_f9_2 = temp_f5_3 + temp_f4_2;
      temp_f21 = temp_f5_3 - temp_f4_2;
      temp_f10_2 = temp_f12_2 + temp_f11_2;
      temp_f29 = *((f32 *) (((char *) var_r27) + 8));
      temp_f25 = sp8 + temp_f24;
      temp_f30 = *((f32 *) (((char *) temp_r12_3) + 8));
      temp_f10_3 = *((f32 *) (((char *) temp_r6_2) + 8));
      temp_f9_3 = *((f32 *) (((char *) temp_r25_2) + 8));
      sp20 = (f64) (temp_f9_2 - temp_f10_2);
      temp_f27 = *((f32 *) (((char *) var_r27) + 4));
      temp_f6_2 = temp_f29 + temp_f30;
      temp_f28 = *((f32 *) (((char *) temp_r12_3) + 4));
      temp_f18 = temp_f10_3 + temp_f9_3;
      temp_f8_2 = *((f32 *) (((char *) temp_r6_2) + 4));
      temp_f5_4 = temp_f1_3 * (var_f6 - temp_f26);
      temp_f7_2 = *((f32 *) (((char *) temp_r25_2) + 4));
      temp_f22 = *((f32 *) (((char *) var_r5) + 0x10));
      temp_f23 = *((f32 *) (((char *) var_r5) + 0x14));
      temp_f15 = temp_f27 + temp_f28;
      temp_f14 = temp_f8_2 + temp_f7_2;
      temp_f31 = *((f32 *) (((char *) var_r27) + 0xC));
      temp_f20 = temp_f8_2 - temp_f7_2;
      temp_f13 = *((f32 *) (((char *) temp_r12_3) + 0xC));
      temp_f8_3 = *((f32 *) (((char *) temp_r6_2) + 0xC));
      temp_f7_3 = *((f32 *) (((char *) temp_r25_2) + 0xC));
      temp_f19 = temp_f31 + temp_f13;
      *((f32 *) (((char *) var_r27) + 0)) = (f32) (temp_f9_2 + temp_f10_2);
      sp18 = (f64) (temp_f6_2 + temp_f18);
      temp_f17 = temp_f8_3 + temp_f7_3;
      *((f32 *) (((char *) var_r27) + 4)) = (f32) (temp_f15 + temp_f14);
      temp_f2_3 = sp10 + temp_f22;
      sp10 = temp_f22;
      *((f32 *) (((char *) var_r27) + 8)) = (f32) sp18;
      temp_f2_4 = temp_f0_2 * temp_f2_3;
      *((f32 *) (((char *) var_r27) + 0xC)) = (f32) (temp_f19 + temp_f17);
      temp_f3_2 = temp_f0_2 * (spC + temp_f23);
      temp_f15_2 = temp_f27 - temp_f28;
      var_r5 += 0x10;
      *((f32 *) (((char *) arg1) + temp_r0_2)) = (f32) sp20;
      temp_f14_2 = temp_f29 - temp_f30;
      temp_f13_2 = temp_f31 - temp_f13;
      *((f32 *) (((char *) temp_r6_2) + 4)) = (f32) (temp_f15 - temp_f14);
      temp_f4_3 = temp_f1_3 * temp_f25;
      *((f32 *) (((char *) temp_r6_2) + 8)) = (f32) (temp_f6_2 - temp_f18);
      temp_f25_2 = temp_f8_3 - temp_f7_3;
      var_f6 = -temp_f26;
      temp_f11_3 = temp_f12_2 - temp_f11_2;
      spC = temp_f23;
      temp_f19_2 = temp_f10_3 - temp_f9_3;
      temp_f7_4 = temp_f21 - temp_f20;
      sp8 = temp_f24;
      *((f32 *) (((char *) temp_r6_2) + 0xC)) = (f32) (temp_f19 - temp_f17);
      temp_f8_4 = temp_f15_2 + temp_f11_3;
      temp_r10_2 = temp_r8 - var_r3;
      temp_r26_2 = temp_r10_2 + temp_r8;
      temp_f15_3 = temp_f15_2 - temp_f11_3;
      temp_r6_3 = temp_r26_2 + temp_r8;
      temp_r11_3 = temp_r6_3 * 4;
      temp_r6_4 = (temp_r6_3 + temp_r8) * 4;
      temp_f17_2 = temp_f14_2 - temp_f25_2;
      temp_r0 = temp_r26_2 * 4;
      temp_f7_5 = temp_f14_2 + temp_f25_2;
      temp_r10_3 = temp_r10_2 * 4;
      temp_r26_3 = ((u8 *) arg1) + temp_r0;
      temp_f18_2 = temp_f13_2 + temp_f19_2;
      temp_f8_5 = temp_f13_2 - temp_f19_2;
      *((f32 *) (((char *) temp_r12_3) + 0)) = (f32) ((temp_f2_4 * temp_f7_4) - (temp_f3_2 * temp_f8_4));
      temp_f16 = temp_f21 + temp_f20;
      *((f32 *) (((char *) temp_r12_3) + 4)) = (f32) ((temp_f2_4 * temp_f8_4) + (temp_f3_2 * temp_f7_4));
      *((f32 *) (((char *) temp_r12_3) + 8)) = (f32) ((temp_f22 * temp_f17_2) - (temp_f23 * temp_f18_2));
      *((f32 *) (((char *) temp_r12_3) + 0xC)) = (f32) ((temp_f22 * temp_f18_2) + (temp_f23 * temp_f17_2));
      *((f32 *) (((char *) temp_r25_2) + 0)) = (f32) ((temp_f4_3 * temp_f16) + (temp_f5_4 * temp_f15_3));
      *((f32 *) (((char *) temp_r25_2) + 4)) = (f32) ((temp_f4_3 * temp_f15_3) - (temp_f5_4 * temp_f16));
      *((f32 *) (((char *) temp_r25_2) + 8)) = (f32) ((temp_f24 * temp_f7_5) + (var_f6 * temp_f8_5));
      *((f32 *) (((char *) temp_r25_2) + 0xC)) = (f32) ((temp_f24 * temp_f8_5) - (var_f6 * temp_f7_5));
      temp_f10_4 = *((f32 *) (((char *) arg1) + temp_r10_3));
      temp_r10_4 = ((u8 *) arg1) + temp_r10_3;
      temp_f9_4 = *((f32 *) (((char *) arg1) + temp_r11_3));
      temp_r11_4 = ((u8 *) arg1) + temp_r11_3;
      temp_f11_4 = *((f32 *) (((char *) arg1) + temp_r6_4));
      temp_r6_5 = ((u8 *) arg1) + temp_r6_4;
      temp_f16_2 = temp_f10_4 + temp_f9_4;
      temp_f8_6 = *((f32 *) (((char *) temp_r10_4) + 4));
      temp_f7_6 = *((f32 *) (((char *) temp_r11_4) + 4));
      temp_f9_5 = temp_f10_4 - temp_f9_4;
      temp_f19_3 = *((f32 *) (((char *) temp_r10_4) + (-8)));
      temp_f18_3 = *((f32 *) (((char *) temp_r11_4) + (-8)));
      temp_f17_3 = temp_f8_6 + temp_f7_6;
      temp_f15_4 = *((f32 *) (((char *) temp_r10_4) + (-4)));
      temp_f14_3 = *((f32 *) (((char *) temp_r11_4) + (-4)));
      temp_f10_5 = temp_f8_6 - temp_f7_6;
      temp_f12_3 = *((f32 *) (((char *) arg1) + temp_r0));
      temp_f13_3 = temp_f19_3 + temp_f18_3;
      temp_f8_7 = *((f32 *) (((char *) temp_r26_3) + 4));
      temp_f20_2 = temp_f15_4 + temp_f14_3;
      temp_f25_3 = temp_f15_4 - temp_f14_3;
      temp_f7_7 = *((f32 *) (((char *) temp_r6_5) + 4));
      temp_f15_5 = temp_f12_3 + temp_f11_4;
      temp_f31_2 = *((f32 *) (((char *) temp_r26_3) + (-8)));
      temp_f28_2 = *((f32 *) (((char *) temp_r6_5) + (-8)));
      temp_f11_5 = temp_f12_3 - temp_f11_4;
      temp_f21_2 = temp_f19_3 - temp_f18_3;
      temp_f14_4 = temp_f8_7 + temp_f7_7;
      temp_f12_4 = temp_f8_7 - temp_f7_7;
      temp_f26_2 = temp_f31_2 + temp_f28_2;
      temp_f30_2 = *((f32 *) (((char *) temp_r26_3) + (-4)));
      temp_f29_2 = *((f32 *) (((char *) temp_r6_5) + (-4)));
      temp_f7_8 = temp_f9_5 - temp_f12_4;
      var_r27 += 0x10;
      *((f32 *) (((char *) temp_r10_4) + 0)) = (f32) (temp_f16_2 + temp_f15_5);
      temp_f27_2 = temp_f30_2 + temp_f29_2;
      var_r3 += 4;
      *((f32 *) (((char *) temp_r10_4) + 4)) = (f32) (temp_f17_3 + temp_f14_4);
      temp_f8_8 = temp_f10_5 + temp_f11_5;
      *((f32 *) (((char *) temp_r10_4) + (-8))) = (f32) (temp_f13_3 + temp_f26_2);
      *((f32 *) (((char *) temp_r10_4) + (-4))) = (f32) (temp_f20_2 + temp_f27_2);
      temp_f28_3 = temp_f31_2 - temp_f28_2;
      *((f32 *) (((char *) temp_r26_3) + 0)) = (f32) (temp_f16_2 - temp_f15_5);
      temp_f14_5 = temp_f30_2 - temp_f29_2;
      *((f32 *) (((char *) temp_r26_3) + 4)) = (f32) (temp_f17_3 - temp_f14_4);
      temp_f10_6 = temp_f10_5 - temp_f11_5;
      *((f32 *) (((char *) temp_r26_3) + (-8))) = (f32) (temp_f13_3 - temp_f26_2);
      temp_f9_6 = temp_f9_5 + temp_f12_4;
      temp_f16_3 = temp_f25_3 + temp_f28_3;
      *((f32 *) (((char *) temp_r26_3) + (-4))) = (f32) (temp_f20_2 - temp_f27_2);
      temp_f13_4 = temp_f21_2 - temp_f14_5;
      temp_f3_3 = temp_f21_2 + temp_f14_5;
      *((f32 *) (((char *) temp_r11_4) + 0)) = (f32) ((temp_f3_2 * temp_f7_8) - (temp_f2_4 * temp_f8_8));
      *((f32 *) (((char *) temp_r11_4) + 4)) = (f32) ((temp_f3_2 * temp_f8_8) + (temp_f2_4 * temp_f7_8));
      *((f32 *) (((char *) temp_r11_4) + (-8))) = (f32) ((temp_f23 * temp_f13_4) - (temp_f22 * temp_f16_3));
      *((f32 *) (((char *) temp_r11_4) + (-4))) = (f32) ((temp_f23 * temp_f16_3) + (temp_f22 * temp_f13_4));
      temp_f8_9 = temp_f25_3 - temp_f28_3;
      *((f32 *) (((char *) temp_r6_5) + 0)) = (f32) ((temp_f5_4 * temp_f9_6) + (temp_f4_3 * temp_f10_6));
      *((f32 *) (((char *) temp_r6_5) + 4)) = (f32) ((temp_f5_4 * temp_f10_6) - (temp_f4_3 * temp_f9_6));
      *((f32 *) (((char *) temp_r6_5) + (-8))) = (f32) ((var_f6 * temp_f3_3) + (temp_f24 * temp_f8_9));
      *((f32 *) (((char *) temp_r6_5) + (-4))) = (f32) ((var_f6 * temp_f8_9) - (temp_f24 * temp_f3_3));
      var_ctr -= 1;
    }
    while (var_ctr != 0);
  }
  temp_r6_6 = temp_r9 * 3;
  temp_r25_3 = temp_r7 * 4;
  temp_r7_2 = temp_r9 * 5;
  temp_r8_2 = temp_r9 * 7;
  temp_r12_4 = (temp_r6_6 - 2) * 4;
  temp_r30 = (temp_r7_2 - 2) * 4;
  temp_r27 = (temp_r8_2 - 2) * 4;
  temp_r28 = (temp_r9 - 1) * 4;
  temp_f10_7 = *((f32 *) (((char *) arg1) + temp_r25_3));
  temp_r10_5 = (temp_r6_6 - 1) * 4;
  temp_f9_7 = *((f32 *) (((char *) arg1) + temp_r30));
  temp_r29 = (temp_r7_2 - 1) * 4;
  temp_r11_5 = (temp_r8_2 - 1) * 4;
  temp_f15_6 = temp_f10_7 + temp_f9_7;
  temp_f7_9 = *((f32 *) (((char *) arg1) + temp_r12_4));
  temp_f5_5 = *((f32 *) (((char *) arg1) + temp_r27));
  temp_f8_10 = *((f32 *) (((char *) arg1) + temp_r28));
  temp_f9_8 = temp_f10_7 - temp_f9_7;
  temp_f6_3 = *((f32 *) (((char *) arg1) + temp_r29));
  temp_f17_4 = temp_f7_9 + temp_f5_5;
  temp_f4_4 = *((f32 *) (((char *) arg1) + temp_r10_5));
  temp_f3_4 = *((f32 *) (((char *) arg1) + temp_r11_5));
  temp_f16_4 = temp_f8_10 + temp_f6_3;
  temp_f10_8 = temp_f8_10 - temp_f6_3;
  temp_f18_4 = temp_f4_4 + temp_f3_4;
  temp_r5 = temp_r9 * 0x14;
  temp_f20_3 = temp_f4_4 - temp_f3_4;
  temp_r3 = (temp_r7_2 + 1) * 4;
  *((f32 *) (((char *) arg1) + temp_r25_3)) = temp_f15_6 + temp_f17_4;
  temp_f19_4 = temp_f7_9 - temp_f5_5;
  temp_r25_4 = temp_r9 * 4;
  temp_f7_10 = temp_f9_8 - temp_f20_3;
  temp_r26_4 = (temp_r9 + 1) * 4;
  temp_f8_11 = temp_f10_8 + temp_f19_4;
  *((f32 *) (((char *) arg1) + temp_r28)) = temp_f16_4 + temp_f18_4;
  temp_f2_5 = temp_f0_2 * (sp10 + sp14);
  temp_f0_3 = temp_f0_2 * (spC + sp14);
  *((f32 *) (((char *) arg1) + temp_r12_4)) = temp_f15_6 - temp_f17_4;
  temp_f3_5 = temp_f1_3 * (sp8 - sp14);
  *((f32 *) (((char *) arg1) + temp_r10_5)) = temp_f16_4 - temp_f18_4;
  temp_f9_9 = temp_f9_8 + temp_f20_3;
  temp_f1_4 = temp_f1_3 * (var_f6 - sp14);
  temp_f10_9 = temp_f10_8 - temp_f19_4;
  *((f32 *) (((char *) arg1) + temp_r30)) = (temp_f2_5 * temp_f7_10) - (temp_f0_3 * temp_f8_11);
  *((f32 *) (((char *) arg1) + temp_r29)) = (temp_f2_5 * temp_f8_11) + (temp_f0_3 * temp_f7_10);
  *((f32 *) (((char *) arg1) + temp_r27)) = (temp_f3_5 * temp_f9_9) + (temp_f1_4 * temp_f10_9);
  *((f32 *) (((char *) arg1) + temp_r11_5)) = (temp_f3_5 * temp_f10_9) - (temp_f1_4 * temp_f9_9);
  temp_f11_6 = *((f32 *) (((char *) arg1) + temp_r25_4));
  temp_f10_10 = *((f32 *) (((char *) arg1) + temp_r5));
  temp_f9_10 = *((f32 *) (((char *) arg1) + temp_r26_4));
  temp_f8_12 = *((f32 *) (((char *) arg1) + temp_r3));
  temp_f12_5 = temp_f11_6 + temp_f10_10;
  temp_f13_5 = temp_f9_10 + temp_f8_12;
  temp_r0_4 = temp_r9 * 0x1C;
  temp_r27_2 = temp_r9 * 0xC;
  temp_f7_11 = *((f32 *) (((char *) arg1) + temp_r27_2));
  temp_f6_4 = *((f32 *) (((char *) arg1) + temp_r0_4));
  temp_r28_2 = (temp_r8_2 + 1) * 4;
  temp_f10_11 = temp_f11_6 - temp_f10_10;
  temp_r29 = (temp_r6_6 + 1) * 4;
  temp_f14_6 = temp_f7_11 + temp_f6_4;
  temp_f5_6 = *((f32 *) (((char *) arg1) + temp_r29));
  temp_f16_5 = temp_f7_11 - temp_f6_4;
  temp_f4_5 = *((f32 *) (((char *) arg1) + temp_r28_2));
  temp_f11_7 = temp_f9_10 - temp_f8_12;
  temp_f17_5 = temp_f5_6 - temp_f4_5;
  temp_f15_7 = temp_f5_6 + temp_f4_5;
  temp_f7_12 = temp_f10_11 - temp_f17_5;
  *((f32 *) (((char *) arg1) + temp_r25_4)) = temp_f12_5 + temp_f14_6;
  temp_f8_13 = temp_f11_7 + temp_f16_5;
  temp_f9_11 = temp_f10_11 + temp_f17_5;
  temp_r30_2 = (temp_r7_2 + 2) * 4;
  *((f32 *) (((char *) arg1) + temp_r26_4)) = temp_f13_5 + temp_f15_7;
  *((f32 *) (((char *) arg1) + temp_r27_2)) = temp_f12_5 - temp_f14_6;
  temp_f10_12 = temp_f11_7 - temp_f16_5;
  temp_r31 = (temp_r9 + 2) * 4;
  *((f32 *) (((char *) arg1) + temp_r29)) = temp_f13_5 - temp_f15_7;
  temp_r12_5 = (temp_r7_2 + 3) * 4;
  temp_r11_6 = (temp_r9 + 3) * 4;
  temp_r10_6 = (temp_r8_2 + 2) * 4;
  temp_f6_5 = -sp14;
  temp_r8_3 = (temp_r6_6 + 2) * 4;
  temp_r7_3 = (temp_r8_2 + 3) * 4;
  *((f32 *) (((char *) arg1) + temp_r5)) = sp14 * (temp_f7_12 - temp_f8_13);
  temp_r5_2 = (temp_r6_6 + 3) * 4;
  *((f32 *) (((char *) arg1) + temp_r3)) = sp14 * (temp_f8_13 + temp_f7_12);
  *((f32 *) (((char *) arg1) + temp_r0_4)) = temp_f6_5 * (temp_f9_11 + temp_f10_12);
  *((f32 *) (((char *) arg1) + temp_r28_2)) = temp_f6_5 * (temp_f10_12 - temp_f9_11);
  temp_f5_7 = *((f32 *) (((char *) arg1) + temp_r31));
  temp_f4_6 = *((f32 *) (((char *) arg1) + temp_r30_2));
  temp_f9_12 = *((f32 *) (((char *) arg1) + temp_r11_6));
  temp_f8_14 = *((f32 *) (((char *) arg1) + temp_r12_5));
  temp_f10_13 = temp_f5_7 + temp_f4_6;
  temp_f13_6 = temp_f5_7 - temp_f4_6;
  temp_f7_13 = *((f32 *) (((char *) arg1) + temp_r8_3));
  temp_f6_6 = *((f32 *) (((char *) arg1) + temp_r10_6));
  temp_f12_6 = temp_f9_12 + temp_f8_14;
  temp_f14_7 = temp_f9_12 - temp_f8_14;
  temp_f8_15 = temp_f7_13 + temp_f6_6;
  temp_f5_8 = *((f32 *) (((char *) arg1) + temp_r5_2));
  temp_f7_14 = temp_f7_13 - temp_f6_6;
  temp_f4_7 = *((f32 *) (((char *) arg1) + temp_r7_3));
  temp_f15_8 = temp_f5_8 + temp_f4_7;
  temp_f16_6 = temp_f5_8 - temp_f4_7;
  temp_f9_13 = temp_f13_6 - temp_f16_6;
  temp_f11_8 = temp_f14_7 + temp_f7_14;
  *((f32 *) (((char *) arg1) + temp_r31)) = temp_f10_13 + temp_f8_15;
  *((f32 *) (((char *) arg1) + temp_r11_6)) = temp_f12_6 + temp_f15_8;
  temp_f10_14 = temp_f14_7 - temp_f7_14;
  *((f32 *) (((char *) arg1) + temp_r8_3)) = temp_f10_13 - temp_f8_15;
  temp_f8_16 = temp_f13_6 + temp_f16_6;
  *((f32 *) (((char *) arg1) + temp_r5_2)) = temp_f12_6 - temp_f15_8;
  *((f32 *) (((char *) arg1) + temp_r30_2)) = (temp_f0_3 * temp_f9_13) - (temp_f2_5 * temp_f11_8);
  *((f32 *) (((char *) arg1) + temp_r12_5)) = (temp_f0_3 * temp_f11_8) + (temp_f2_5 * temp_f9_13);
  *((f32 *) (((char *) arg1) + temp_r10_6)) = (temp_f1_4 * temp_f8_16) + (temp_f3_5 * temp_f10_14);
  *((f32 *) (((char *) arg1) + temp_r7_3)) = (temp_f1_4 * temp_f10_14) - (temp_f3_5 * temp_f8_16);
}

extern f32 lbl_80561218;
extern f32 lbl_80561230;
void fn_80122518(s32 arg0, u8 *arg1, void *arg2) {
    f64 sp38; f64 sp30; f64 sp28; f64 sp20; f64 sp18;
    f32 sp14, sp10, spC;
    f32 temp_f0,temp_f0_2,temp_f0_3,temp_f0_4,temp_f0_5,temp_f0_6,temp_f0_7,temp_f0_8,temp_f0_9;
    f32 temp_f1,temp_f1_2,temp_f1_3,temp_f1_4,temp_f1_5,temp_f1_6,temp_f1_7,temp_f1_8;
    f32 temp_f2,temp_f2_2,temp_f2_3,temp_f2_4,temp_f2_5,temp_f2_6,temp_f2_7;
    f32 temp_f3,temp_f3_2,temp_f3_3,temp_f3_4,temp_f3_5,temp_f3_6,temp_f3_7,temp_f3_8,temp_f3_9;
    f32 temp_f4,temp_f4_2,temp_f4_3,temp_f4_4,temp_f4_5;
    f32 temp_f5,temp_f5_2,temp_f5_3,temp_f5_4,temp_f5_5,temp_f5_6,temp_f5_7,temp_f5_8,temp_f5_9,temp_f5_10;
    f32 temp_f6,temp_f6_2,temp_f6_3,temp_f6_4,temp_f6_5,temp_f6_6,temp_f6_7,temp_f6_8,temp_f6_9,temp_f6_10,temp_f6_11;
    f32 temp_f7,temp_f7_2,temp_f7_3,temp_f7_4,temp_f7_5,temp_f7_6,temp_f7_7,temp_f7_8,temp_f7_9,temp_f7_10,temp_f7_11,temp_f7_12;
    f32 temp_f8,temp_f8_2,temp_f8_3,temp_f8_4,temp_f8_5,temp_f8_6,temp_f8_7,temp_f8_8,temp_f8_9,temp_f8_10,temp_f8_11;
    f32 temp_f9, temp_f9_2, temp_f9_3, temp_f9_4, temp_f9_5, temp_f9_6, temp_f9_7, temp_f9_8, temp_f9_9, temp_f9_11, temp_f9_12, temp_f9_13;
    f32 temp_f10,temp_f10_2,temp_f10_3,temp_f10_4,temp_f10_5,temp_f10_6,temp_f10_7,temp_f10_8,temp_f10_9,temp_f10_10;
    f32 temp_f11, temp_f11_2, temp_f11_3, temp_f11_4, temp_f11_5, temp_f11_6, temp_f11_7, temp_f11_8, temp_f11_9, temp_f11_10, temp_f11_11;
    f32 temp_f12,temp_f12_2,temp_f12_3,temp_f12_4,temp_f12_5,temp_f12_6,temp_f12_7,temp_f12_8;
    f32 temp_f13,temp_f13_2,temp_f13_3,temp_f13_4,temp_f13_5,temp_f13_6,temp_f13_7;
    f32 temp_f14,temp_f14_2,temp_f14_3,temp_f15,temp_f15_2,temp_f15_3;
    f32 temp_f16,temp_f16_2,temp_f16_3,temp_f16_4;
    f32 temp_f17,temp_f17_2,temp_f17_3,temp_f18,temp_f18_2;
    f32 temp_f19,temp_f19_2,temp_f19_3,temp_f19_4;
    f32 temp_f20,temp_f20_2,temp_f21,temp_f21_2,temp_f21_3,temp_f22;
    f32 temp_f23,temp_f23_2,temp_f23_3,temp_f24;
    f32 temp_f25,temp_f25_2,temp_f26,temp_f26_2,temp_f26_3;
    f32 temp_f27,temp_f27_2,temp_f28,temp_f28_2,temp_f29,temp_f29_2;
    f32 temp_f30,temp_f30_2,temp_f31,temp_f31_2;
    f32 var_f24;
    s32 temp_r0,temp_r0_2,temp_r0_3,temp_r0_4,temp_r0_5;
    s32 temp_r3,temp_r3_2,temp_r3_3,temp_r5,temp_r6,temp_r6_2,temp_r6_3,temp_r7,temp_r8,temp_r8_2;
    s32 temp_r9, temp_r9_2, temp_r9_3, temp_r9_5, temp_r9_7, temp_r9_8;
    s32 temp_r10,temp_r10_3,temp_r10_4,temp_r10_5;
    s32 temp_r11,temp_r11_2,temp_r11_4,temp_r11_5,temp_r11_6;
    s32 temp_r12,temp_r12_3,temp_r12_4;
    s32 temp_r26,temp_r26_3,temp_r27,temp_r28,temp_r28_3,temp_r29,temp_r29_2,temp_r30,temp_r30_2,temp_r31,temp_r31_2;
    s32 var_r3; u32 var_ctr;
    void *temp_r9_4,*temp_r9_6,*temp_r10_2,*temp_r11_3,*temp_r12_2,*temp_r26_2,*temp_r28_2;
    u8 *var_r27,*var_r5;
    s32 temp;
    var_r5 = arg2;
    temp = arg0 >> 3;
    temp_r7 = temp; temp_r6 = temp_r7 * 2;
    temp_r10 = arg0 & 0xFFFFFFF8; temp_r26 = (arg0 * 2) & 0xFFFFFFF0;
    temp_r9 = (temp_r6) + ((temp_r7 << 2));
    temp_f6 = -M2C_FIELD(arg1, f32 *, 4);
    temp_r12 = ((temp_r7 * 4) + 1) * 4;
    temp_r11 = temp_r9 * 4; temp_r3 = (temp_r6 + 1) * 4;
    temp_r9_2 = (temp_r9 + 1) * 4;
    temp_f5 = M2C_FIELD(arg1, f32 *, temp_r12);
    temp_r8 = temp_r7 - 2;
    temp_f7 = M2C_FIELD(arg1, f32 *, 0);
    temp_f0 = M2C_FIELD(arg1, f32 *, temp_r26);
    temp_f9 = temp_f6 - temp_f5;
    temp_f4 = M2C_FIELD(arg1, f32 *, temp_r10);
    temp_f3 = M2C_FIELD(arg1, f32 *, temp_r11);
    temp_f8 = temp_f7 + temp_f0; temp_f7_2 = temp_f7 - temp_f0;
    temp_f10 = temp_f4 + temp_f3;
    temp_f2 = M2C_FIELD(arg1, f32 *, temp_r3);
    temp_f3_2 = temp_f4 - temp_f3;
    temp_f1 = M2C_FIELD(arg1, f32 *, temp_r9_2);
    sp10 = lbl_80561218;
    temp_f11 = temp_f2 + temp_f1; temp_f12 = temp_f2 - temp_f1;
    var_r27 = arg1 + 8; spC = lbl_80561230;
    M2C_FIELD(arg1, f32 *, 0) = (f32)(temp_f8 + temp_f10);
    var_f24 = spC;
    M2C_FIELD(arg1, f32 *, 4) = (f32)(temp_f9 - temp_f11);
    temp_f2_2 = temp_f6 + temp_f5;
    M2C_FIELD(arg1, f32 *, temp_r10) = temp_f8 - temp_f10;
    M2C_FIELD(arg1, f32 *, temp_r3) = temp_f9 + temp_f11;
    var_r3 = 2;
    M2C_FIELD(arg1, f32 *, temp_r26) = temp_f7_2 + temp_f12;
    M2C_FIELD(arg1, f32 *, temp_r12) = temp_f2_2 + temp_f3_2;
    M2C_FIELD(arg1, f32 *, temp_r11) = temp_f7_2 - temp_f12;
    M2C_FIELD(arg1, f32 *, temp_r9_2) = temp_f2_2 - temp_f3_2;
    temp_f3_2 = lbl_80561218;
    temp_f15 = M2C_FIELD(var_r5, f32 *, 8);
    sp14 = M2C_FIELD(var_r5, f32 *, 4);
    temp_f14 = M2C_FIELD(var_r5, f32 *, 0xC);
    var_ctr = (u32)(temp_r8 + 1) >> 2U;
    if (temp_r8 > 2) {
      do {
        temp_r0 = var_r3 + temp_r6; temp_r9_3 = temp_r0 + temp_r6;
        temp_f27 = -M2C_FIELD(var_r27, f32 *, 4);
        temp_r12_2 = arg1 + (temp_r9_3 * 4);
        temp_f25 = M2C_FIELD(var_r27, f32 *, 0);
        temp_r0_2 = (temp_r9_3 + temp_r6) * 4;
        temp_r26_2 = arg1 + temp_r0_2;
        temp_f26 = M2C_FIELD(temp_r12_2, f32 *, 0);
        temp_f31 = -M2C_FIELD(var_r27, f32 *, 0xC);
        temp_f28 = M2C_FIELD(temp_r12_2, f32 *, 4);
        temp_r9_4 = arg1 + (temp_r0 * 4);
        temp_f12_2 = M2C_FIELD(temp_r9_4, f32 *, 0);
        temp_f2_3 = temp_f25 + temp_f26;
        temp_f11_2 = M2C_FIELD(arg1, f32 *, temp_r0_2);
        temp_f17 = temp_f27 - temp_f28;
        temp_f23 = M2C_FIELD(var_r5, f32 *, 0x1C);
        temp_f3_3 = temp_f12_2 + temp_f11_2;
        temp_f13 = M2C_FIELD(temp_r12_2, f32 *, 0xC);
        temp_f18 = M2C_FIELD(var_r5, f32 *, 0x10);
        temp_f24 = var_f24 - temp_f23;
        temp_f1_2 = temp_f31 - temp_f13;
        temp_f19 = sp10 + temp_f18;
        temp_f20 = M2C_FIELD(var_r5, f32 *, 0x14);
        temp_f22 = M2C_FIELD(var_r5, f32 *, 0x18);
        temp_f13_2 = temp_f31 + temp_f13;
        temp_f21 = spC + temp_f20;
        temp_f10_2 = M2C_FIELD(temp_r9_4, f32 *, 4);
        temp_f9_2 = M2C_FIELD(temp_r26_2, f32 *, 4);
        temp_f11_3 = temp_f12_2 - temp_f11_2;
        temp_f16 = temp_f10_2 + temp_f9_2;
        temp_f29 = M2C_FIELD(var_r27, f32 *, 8);
        temp_f3_4 = temp_f3_2 + temp_f22;
        temp_f30 = M2C_FIELD(temp_r12_2, f32 *, 8);
        sp30 = (f64)(temp_f2_3 - temp_f3_3);
        temp_f9_3 = temp_f10_2 - temp_f9_2;
        temp_f8_2 = M2C_FIELD(temp_r9_4, f32 *, 8);
        temp_f0_2 = temp_f29 + temp_f30;
        temp_f7_3 = M2C_FIELD(temp_r26_2, f32 *, 8);
        var_r5 += 0x10;
        temp_f6_2 = M2C_FIELD(temp_r9_4, f32 *, 0xC);
        temp_f5_2 = M2C_FIELD(temp_r26_2, f32 *, 0xC);
        temp_f2_4 = temp_f8_2 + temp_f7_3;
        sp18 = (f64)temp_f3_4;
        temp_f3_5 = temp_f6_2 + temp_f5_2;
        M2C_FIELD(var_r27, f32 *, 0) = (f32)(temp_f2_3 + temp_f3_3);
        temp_f4_2 = temp_f17 - temp_f16;
        sp10 = temp_f18; sp38 = (f64)temp_f4_2;
        spC = temp_f20; sp20 = (f64)(temp_f0_2 + temp_f2_4);
        sp28 = (f64)(temp_f1_2 - temp_f3_5); temp_f3_2 = temp_f22;
        M2C_FIELD(var_r27, f32 *, 4) = temp_f4_2;
        M2C_FIELD(var_r27, f32 *, 8) = (f32)sp20;
        temp_f17_2 = temp_f14 * (f32)sp18;
        M2C_FIELD(var_r27, f32 *, 0xC) = (f32)sp28;
        temp_f2_5 = temp_f15 * temp_f19;
        temp_f19_2 = temp_f25 - temp_f26;
        M2C_FIELD(temp_r9_4, f32 *, 0) = (f32)sp30;
        temp_f16_2 = temp_f15 * temp_f21;
        temp_f21_2 = temp_f29 - temp_f30;
        M2C_FIELD(temp_r9_4, f32 *, 4) = (f32)(temp_f17 + temp_f16);
        temp_f4_3 = temp_f14 * temp_f24;
        var_f24 = -temp_f23;
        M2C_FIELD(temp_r9_4, f32 *, 8) = (f32)(temp_f0_2 - temp_f2_4);
        temp_f0_3 = temp_f27 + temp_f28;
        temp_f23_2 = temp_f8_2 - temp_f7_3;
        temp_f25_2 = temp_f6_2 - temp_f5_2;
        temp_r0_3 = temp_r6 - var_r3;
        temp_f7_4 = temp_f0_3 + temp_f11_3;
        temp_f6_3 = temp_f19_2 + temp_f9_3;
        temp_r28 = temp_r0_3 + temp_r6;
        temp_r11_2 = temp_r28 + temp_r6;
        M2C_FIELD(temp_r9_4, f32 *, 0xC) = (f32)(temp_f1_2 + temp_f3_5);
        temp_f8_3 = temp_f21_2 + temp_f25_2;
        temp_r9_5 = (temp_r11_2 + temp_r6) * 4;
        temp_f12_3 = temp_f13_2 + temp_f23_2;
        temp_r0_4 = temp_r28 * 4;
        temp_f11_4 = temp_f0_3 - temp_f11_3;
        temp_r28_2 = arg1 + (temp_r0_3 * 4);
        M2C_FIELD(temp_r12_2, f32 *, 0) = (f32)((temp_f2_5 * temp_f6_3) - (temp_f16_2 * temp_f7_4));
        temp_f10_3 = temp_f19_2 - temp_f9_3;
        temp_r10_2 = arg1 + (temp_r11_2 * 4);
        temp_r11_3 = arg1 + temp_r0_4;
        M2C_FIELD(temp_r12_2, f32 *, 4) = (f32)((temp_f2_5 * temp_f7_4) + (temp_f16_2 * temp_f6_3));
        M2C_FIELD(temp_r12_2, f32 *, 8) = (f32)((temp_f18 * temp_f8_3) - (temp_f20 * temp_f12_3));
        temp_f0_4 = temp_f21_2 - temp_f25_2;
        temp_f1_3 = temp_f13_2 - temp_f23_2;
        M2C_FIELD(temp_r12_2, f32 *, 0xC) = (f32)((temp_f18 * temp_f12_3) + (temp_f20 * temp_f8_3));
        M2C_FIELD(temp_r26_2, f32 *, 0) = (f32)((temp_f17_2 * temp_f10_3) + (temp_f4_3 * temp_f11_4));
        M2C_FIELD(temp_r26_2, f32 *, 4) = (f32)((temp_f17_2 * temp_f11_4) - (temp_f4_3 * temp_f10_3));
        M2C_FIELD(temp_r26_2, f32 *, 8) = (f32)((temp_f22 * temp_f0_4) + (var_f24 * temp_f1_3));
        M2C_FIELD(temp_r26_2, f32 *, 0xC) = (f32)((temp_f22 * temp_f1_3) - (var_f24 * temp_f0_4));
        temp_f9_4 = -M2C_FIELD(temp_r28_2, f32 *, 4);
        temp_f5_3 = M2C_FIELD(temp_r10_2, f32 *, 4);
        temp_f12_4 = -M2C_FIELD(temp_r28_2, f32 *, -4);
        temp_f6_4 = M2C_FIELD(temp_r10_2, f32 *, -4);
        temp_f1_4 = M2C_FIELD(temp_r28_2, f32 *, 0);
        temp_f0_5 = M2C_FIELD(temp_r10_2, f32 *, 0);
        temp_f30_2 = temp_f9_4 - temp_f5_3;
        temp_f7_5 = M2C_FIELD(arg1, f32 *, temp_r9_5);
        temp_r9_6 = temp_r9_5 + arg1;
        temp_f8_4 = M2C_FIELD(arg1, f32 *, temp_r0_4);
        temp_f10_4 = temp_f12_4 - temp_f6_4;
        temp_f13_3 = M2C_FIELD(temp_r28_2, f32 *, -8);
        temp_f23_3 = temp_f1_4 + temp_f0_5;
        temp_f3_6 = temp_f1_4 - temp_f0_5;
        temp_f11_5 = M2C_FIELD(temp_r10_2, f32 *, -8);
        temp_f5_4 = temp_f9_4 + temp_f5_3;
        temp_f1_5 = M2C_FIELD(temp_r11_3, f32 *, 4);
        temp_f9_5 = temp_f13_3 + temp_f11_5;
        temp_f0_6 = M2C_FIELD(temp_r9_6, f32 *, 4);
        temp_f12_5 = temp_f12_4 + temp_f6_4;
        temp_f31_2 = temp_f8_4 + temp_f7_5;
        temp_f7_6 = temp_f8_4 - temp_f7_5;
        temp_f11_6 = temp_f13_3 - temp_f11_5;
        temp_f6_5 = temp_f1_5 + temp_f0_6;
        temp_f8_5 = temp_f1_5 - temp_f0_6;
        temp_f29_2 = M2C_FIELD(temp_r11_3, f32 *, -8);
        temp_f28_2 = M2C_FIELD(temp_r9_6, f32 *, -8);
        temp_f0_7 = temp_f3_6 + temp_f8_5;
        temp_f27_2 = M2C_FIELD(temp_r11_3, f32 *, -4);
        temp_f1_6 = temp_f5_4 + temp_f7_6;
        temp_f26_2 = M2C_FIELD(temp_r9_6, f32 *, -4);
        temp_f13_4 = temp_f29_2 + temp_f28_2;
        var_r27 += 0x10;
        temp_f19_3 = temp_f27_2 + temp_f26_2;
        M2C_FIELD(temp_r28_2, f32 *, 0) = (f32)(temp_f23_3 + temp_f31_2);
        var_r3 += 4;
        M2C_FIELD(temp_r28_2, f32 *, 4) = (f32)(temp_f30_2 - temp_f6_5);
        M2C_FIELD(temp_r28_2, f32 *, -8) = (f32)(temp_f9_5 + temp_f13_4);
        temp_f6_6 = temp_f29_2 - temp_f28_2;
        M2C_FIELD(temp_r28_2, f32 *, -4) = (f32)(temp_f10_4 - temp_f19_3);
        temp_f26_3 = temp_f27_2 - temp_f26_2;
        M2C_FIELD(temp_r11_3, f32 *, 0) = (f32)(temp_f23_3 - temp_f31_2);
        temp_f3_7 = temp_f3_6 - temp_f8_5;
        M2C_FIELD(temp_r11_3, f32 *, 4) = (f32)(temp_f30_2 + temp_f6_5);
        temp_f7_7 = temp_f5_4 - temp_f7_6;
        M2C_FIELD(temp_r11_3, f32 *, -8) = (f32)(temp_f9_5 - temp_f13_4);
        M2C_FIELD(temp_r11_3, f32 *, -4) = (f32)(temp_f10_4 + temp_f19_3);
        temp_f9_6 = temp_f11_6 + temp_f26_3;
        temp_f1_7 = temp_f11_6 - temp_f26_3;
        M2C_FIELD(temp_r10_2, f32 *, 0) = (f32)((temp_f16_2 * temp_f0_7) - (temp_f2_5 * temp_f1_6));
        temp_f13_5 = temp_f12_5 + temp_f6_6;
        temp_f5_5 = temp_f12_5 - temp_f6_6;
        M2C_FIELD(temp_r10_2, f32 *, 4) = (f32)((temp_f16_2 * temp_f1_6) + (temp_f2_5 * temp_f0_7));
        M2C_FIELD(temp_r10_2, f32 *, -8) = (f32)((temp_f20 * temp_f9_6) - (temp_f18 * temp_f13_5));
        M2C_FIELD(temp_r10_2, f32 *, -4) = (f32)((temp_f20 * temp_f13_5) + (temp_f18 * temp_f9_6));
        M2C_FIELD(temp_r9_6, f32 *, 0) = (f32)((temp_f4_3 * temp_f3_7) + (temp_f17_2 * temp_f7_7));
        M2C_FIELD(temp_r9_6, f32 *, 4) = (f32)((temp_f4_3 * temp_f7_7) - (temp_f17_2 * temp_f3_7));
        M2C_FIELD(temp_r9_6, f32 *, -8) = (f32)((var_f24 * temp_f1_7) + (temp_f22 * temp_f5_5));
        M2C_FIELD(temp_r9_6, f32 *, -4) = (f32)((var_f24 * temp_f5_5) - (temp_f22 * temp_f1_7));
        var_ctr -= 1;
      } while (var_ctr != 0);
    }
    temp_r3_2 = temp_r7 * 3; temp_r5 = temp_r7 * 5;
    temp_r11_4 = temp_r8 * 4; temp_r6_2 = temp_r7 * 7;
    temp_r10_3 = (temp_r7 - 1) * 4;
    temp_r26_3 = (temp_r5 - 2) * 4;
    temp_r29 = (temp_r3_2 - 2) * 4;
    temp_r30 = (temp_r6_2 - 2) * 4;
    temp_r31 = (temp_r5 - 1) * 4;
    temp_r12_3 = (temp_r6_2 - 1) * 4;
    temp_r9_7 = (temp_r3_2 - 1) * 4;
    temp_f7_8 = -M2C_FIELD(arg1, f32 *, temp_r10_3);
    temp_f6_7 = M2C_FIELD(arg1, f32 *, temp_r31);
    temp_f9_7 = M2C_FIELD(arg1, f32 *, temp_r11_4);
    temp_f8_6 = M2C_FIELD(arg1, f32 *, temp_r26_3);
    temp_f5_6 = M2C_FIELD(arg1, f32 *, temp_r29);
    temp_f17_3 = temp_f7_8 - temp_f6_7;
    temp_f4_4 = M2C_FIELD(arg1, f32 *, temp_r30);
    temp_f16_3 = temp_f9_7 + temp_f8_6;
    temp_f3_8 = M2C_FIELD(arg1, f32 *, temp_r9_7);
    temp_f2_6 = M2C_FIELD(arg1, f32 *, temp_r12_3);
    temp_f19_4 = temp_f5_6 + temp_f4_4;
    temp_f20_2 = temp_f5_6 - temp_f4_4;
    temp_f0_8 = temp_f3_8 + temp_f2_6;
    temp_r27 = temp_r7 * 0x14;
    temp_f21_3 = temp_f3_8 - temp_f2_6;
    temp_f8_7 = temp_f9_7 - temp_f8_6;
    temp_f18_2 = temp_f7_8 + temp_f6_7;
    temp_r28_3 = (temp_r5 + 1) * 4;
    M2C_FIELD(arg1, f32 *, temp_r11_4) = temp_f16_3 + temp_f19_4;
    temp_f2_7 = temp_f15 * (spC + sp14);
    temp_r11_5 = temp_r7 * 4;
    temp_f12_6 = temp_f18_2 + temp_f20_2;
    M2C_FIELD(arg1, f32 *, temp_r10_3) = temp_f17_3 - temp_f0_8;
    temp_f3_9 = temp_f14 * (temp_f3_2 - sp14);
    temp_f4_5 = temp_f14 * (var_f24 - sp14);
    temp_r10_4 = (temp_r7 + 1) * 4;
    temp_f1_8 = temp_f15 * (sp10 + sp14);
    M2C_FIELD(arg1, f32 *, temp_r29) = temp_f16_3 - temp_f19_4;
    temp_f9_8 = temp_f8_7 + temp_f21_3;
    temp_f11_7 = temp_f8_7 - temp_f21_3;
    M2C_FIELD(arg1, f32 *, temp_r9_7) = temp_f17_3 + temp_f0_8;
    temp_f10_5 = temp_f18_2 - temp_f20_2;
    M2C_FIELD(arg1, f32 *, temp_r26_3) = (temp_f1_8 * temp_f9_8) - (temp_f2_7 * temp_f12_6);
    M2C_FIELD(arg1, f32 *, temp_r31) = (temp_f1_8 * temp_f12_6) + (temp_f2_7 * temp_f9_8);
    M2C_FIELD(arg1, f32 *, temp_r30) = (temp_f3_9 * temp_f11_7) + (temp_f4_5 * temp_f10_5);
    M2C_FIELD(arg1, f32 *, temp_r12_3) = (temp_f3_9 * temp_f10_5) - (temp_f4_5 * temp_f11_7);
    temp_f11_8 = M2C_FIELD(arg1, f32 *, temp_r11_5);
    temp_f5_7 = M2C_FIELD(arg1, f32 *, temp_r27);
    temp_f12_7 = temp_f11_8 + temp_f5_7;
    temp_r29_2 = temp_r7 * 0x1C; temp_r30_2 = temp_r7 * 0xC;
    temp_f8_8 = M2C_FIELD(arg1, f32 *, temp_r30_2);
    temp_f7_9 = M2C_FIELD(arg1, f32 *, temp_r29_2);
    temp_r9_8 = (temp_r3_2 + 1) * 4;
    temp_r31_2 = (temp_r6_2 + 1) * 4;
    temp_f13_6 = temp_f11_8 - temp_f5_7;
    temp_f10_6 = -M2C_FIELD(arg1, f32 *, temp_r10_4);
    temp_f9_9 = M2C_FIELD(arg1, f32 *, temp_r28_3);
    temp_f14_2 = temp_f8_8 + temp_f7_9;
    temp_f6_8 = M2C_FIELD(arg1, f32 *, temp_r9_8);
    temp_f5_8 = M2C_FIELD(arg1, f32 *, temp_r31_2);
    temp_f11_9 = temp_f10_6 - temp_f9_9;
    temp_f16_4 = temp_f6_8 - temp_f5_8;
    temp_f5_9 = temp_f6_8 + temp_f5_8;
    M2C_FIELD(arg1, f32 *, temp_r11_5) = temp_f12_7 + temp_f14_2;
    temp_f10_7 = temp_f10_6 + temp_f9_9;
    temp_f15_2 = temp_f8_8 - temp_f7_9;
    temp_f8_9 = temp_f10_7 + temp_f15_2;
    temp_r12_4 = (temp_r5 + 2) * 4;
    M2C_FIELD(arg1, f32 *, temp_r10_4) = temp_f11_9 - temp_f5_9;
    temp_f7_10 = temp_f13_6 + temp_f16_4;
    M2C_FIELD(arg1, f32 *, temp_r30_2) = temp_f12_7 - temp_f14_2;
    temp_f14_2 = temp_f13_6 - temp_f16_4;
    temp_r11_6 = (temp_r7 + 2) * 4;
    M2C_FIELD(arg1, f32 *, temp_r9_8) = temp_f11_9 + temp_f5_9;
    temp_f10_8 = temp_f10_7 - temp_f15_2;
    temp_r9_8 = (temp_r7 + 3) * 4;
    temp_f6_9 = -sp14;
    temp_r10_5 = (temp_r5 + 3) * 4;
    temp_r8_2 = (temp_r6_2 + 2) * 4;
    M2C_FIELD(arg1, f32 *, temp_r27) = sp14 * (temp_f7_10 - temp_f8_9);
    temp_r6_3 = (temp_r3_2 + 2) * 4;
    M2C_FIELD(arg1, f32 *, temp_r28_3) = sp14 * (temp_f8_9 + temp_f7_10);
    temp_r3_3 = (temp_r6_2 + 3) * 4;
    temp_r0_5 = (temp_r3_2 + 3) * 4;
    M2C_FIELD(arg1, f32 *, temp_r29_2) = temp_f6_9 * (temp_f14_2 + temp_f10_8);
    M2C_FIELD(arg1, f32 *, temp_r31_2) = temp_f6_9 * (temp_f10_8 - temp_f14_2);
    temp_f11_10 = M2C_FIELD(arg1, f32 *, temp_r11_6);
    temp_f9_11 = -M2C_FIELD(arg1, f32 *, temp_r9_8);
    temp_f10_9 = M2C_FIELD(arg1, f32 *, temp_r12_4);
    temp_f8_10 = M2C_FIELD(arg1, f32 *, temp_r10_5);
    temp_f12_8 = temp_f11_10 + temp_f10_9;
    temp_f7_11 = M2C_FIELD(arg1, f32 *, temp_r6_3);
    temp_f13_7 = temp_f9_11 - temp_f8_10;
    temp_f6_10 = M2C_FIELD(arg1, f32 *, temp_r8_2);
    temp_f8_11 = temp_f9_11 + temp_f8_10;
    temp_f5_10 = M2C_FIELD(arg1, f32 *, temp_r0_5);
    temp_f0_9 = M2C_FIELD(arg1, f32 *, temp_r3_3);
    temp_f11_11 = temp_f11_10 - temp_f10_9;
    temp_f9_12 = temp_f7_11 + temp_f6_10;
    temp_f14_3 = temp_f5_10 + temp_f0_9;
    temp_f15_3 = temp_f5_10 - temp_f0_9;
    temp_f7_12 = temp_f7_11 - temp_f6_10;
    temp_f10_10 = temp_f11_11 + temp_f15_3;
    temp_f6_11 = temp_f8_11 + temp_f7_12;
    M2C_FIELD(arg1, f32 *, temp_r11_6) = temp_f12_8 + temp_f9_12;
    temp_f9_13 = temp_f11_11 - temp_f15_3;
    temp_f15_3 = temp_f8_11 - temp_f7_12;
    M2C_FIELD(arg1, f32 *, temp_r9_8) = temp_f13_7 - temp_f14_3;
    M2C_FIELD(arg1, f32 *, temp_r6_3) = temp_f12_8 - temp_f9_12;
    M2C_FIELD(arg1, f32 *, temp_r0_5) = temp_f13_7 + temp_f14_3;
    M2C_FIELD(arg1, f32 *, temp_r12_4) = (temp_f2_7 * temp_f10_10) - (temp_f1_8 * temp_f6_11);
    M2C_FIELD(arg1, f32 *, temp_r10_5) = (temp_f2_7 * temp_f6_11) + (temp_f1_8 * temp_f10_10);
    M2C_FIELD(arg1, f32 *, temp_r8_2) = (temp_f4_5 * temp_f9_13) + (temp_f3_9 * temp_f15_3);
    M2C_FIELD(arg1, f32 *, temp_r3_3) = (temp_f4_5 * temp_f15_3) - (temp_f3_9 * temp_f9_13);
}

extern void fftApplyTwiddles(s32, volatile f32 *, f32 *);
/* Recursively splits a complex FFT block into four quarters, applying stage twiddles, falling back to the flat leaf transform for blocks of 0x200 or less. */ void fftSplitRecursive(s32 length, void *data, s32 twiddleOffset, void *twiddleBase) {
    s32 halfLength;
    s32 quarterLength = length >> 2;
    /* Recursively split a complex FFT block into four quarters, applying the
       stage twiddles and falling back to the leaf transform for small blocks. */
    halfLength = quarterLength * 2;
    fftApplyTwiddles(length, (volatile f32 *)data, (f32 *)((u8 *)twiddleBase + (twiddleOffset - halfLength) * 4));
    if (length > 0x200) {
        fftSplitRecursive(quarterLength, data, twiddleOffset, twiddleBase);
        fftSplitRecursiveMirror(quarterLength, (u8 *)data + quarterLength * 4, twiddleOffset, twiddleBase);
        fftSplitRecursive(quarterLength, (u8 *)data + (halfLength * 4), twiddleOffset, twiddleBase);
        fftSplitRecursive(quarterLength, (u8 *)data + ((quarterLength * 3) << 2), twiddleOffset, twiddleBase);
        return;
    }
    fftSplitFlatLoops(length, data, twiddleOffset, twiddleBase);
}

#pragma scheduling invalid_target
extern void fftApplyConjTwiddles(s32, void *, void *);
extern void fftSplitLeafMirror(s32, void *, s32, void *);
extern void fftSplitCoreMirror(s32, void *, s32, void *);
#pragma scheduling 604
void fftSplitRecursiveMirror(s32 length, void *data, s32 twiddleOffset, void *twiddleBase) {
    /* Mirror of fftSplitRecursive: recursively split a complex FFT block into four
       quarters with stage twiddles, falling back to the leaf transform when small. */
    s32 quarterLength = length >> 2;
    fftApplyConjTwiddles(length, data, (u8 *)twiddleBase + (twiddleOffset - length) * 4);
    if (length > 0x200) {
        fftSplitRecursive(quarterLength, data, twiddleOffset, twiddleBase);
        fftSplitRecursiveMirror(quarterLength, (u8 *)data + quarterLength * 4, twiddleOffset, twiddleBase);
        fftSplitRecursive(quarterLength, (u8 *)data + quarterLength * 8, twiddleOffset, twiddleBase);
        fftSplitRecursiveMirror(quarterLength, (u8 *)data + ((quarterLength * 3) << 2), twiddleOffset, twiddleBase);
        return;
    }
    fftSplitLeafMirror(length, data, twiddleOffset, twiddleBase);
}
#pragma scheduling 750
void fftSplitFlatLoops(s32 length, void *data, s32 twiddleOffset, void *twiddleBase)
{
  /* Flat (loop-based) FFT leaf: apply the remaining radix-4 stage twiddles in nested
     loops while the quarter block is larger than 0x80 complex points, then finish each
     quarter with the butterfly cores fftSplitCore / fftSplitCoreMirror. */
  s32 n = length >> 2;
  f32 *a = (f32 *) data;
  f32 *w = (f32 *) twiddleBase;
  s32 k;
  s32 span;

  while (n > 0x80)
  {
    for (span = n; span < length; span *= 4)
    {
      for (k = span - n; k < length; k += (span * 4))
      {
        fftApplyTwiddles(n, (volatile f32 *)&a[k], &w[twiddleOffset - (n >> 1)]);
        fftApplyConjTwiddles(n, &a[span + k], &w[twiddleOffset - n]);
        fftApplyTwiddles(n, (volatile f32 *)&a[k + span * 2], &w[twiddleOffset - (n >> 1)]);
      }
    }
    fftApplyTwiddles(n, (volatile f32 *)&a[length - n], &w[twiddleOffset - (n >> 1)]);
    n >>= 2;
  }

  for (span = n; span < length; span *= 4)
  {
    for (k = span - n; k < length; k += (span * 4))
    {
      fftApplyTwiddles(n, (volatile f32 *)&a[k], &w[twiddleOffset - (n >> 1)]);
      fftSplitCore(n, &a[k], twiddleOffset, w);
      fftApplyConjTwiddles(n, &a[span + k], &w[twiddleOffset - n]);
      fftSplitCoreMirror(n, &a[span + k], twiddleOffset, w);
      fftApplyTwiddles(n, (volatile f32 *)&a[k + span * 2], &w[twiddleOffset - (n >> 1)]);
      fftSplitCore(n, &a[k + span * 2], twiddleOffset, w);
    }
  }
  fftApplyTwiddles(n, (volatile f32 *)&a[length - n], &w[twiddleOffset - (n >> 1)]);
  fftSplitCore(n, &a[length - n], twiddleOffset, w);
}
#pragma scheduling reset
/* Leaf FFT for the mirror split branch: apply the remaining radix-4 stage twiddles over the two halves of the block (twiddles first, conjugate twiddles second), then finish each quarter with the butterfly cores fftSplitCore / fftSplitCoreMirror. */ void fftSplitLeafMirror(s32 length, void *samples, s32 twiddleOffset, void *twiddleTable) {
    s32 quarterLength;
    s32 halfLength;
    f32 *re = (f32 *)samples;
    f32 *twiddle = (f32 *)twiddleTable;
    s32 k;
    s32 span;

    halfLength = length >> 1;
    quarterLength = length >> 2;

    while (quarterLength > 0x80) {
        for (span = quarterLength; span < halfLength; span *= 4) {
            for (k = span - quarterLength; k < halfLength; k += span * 2) {
                fftApplyTwiddles(quarterLength, (volatile f32 *)&re[k], &twiddle[twiddleOffset - (quarterLength >> 1)]);
                fftApplyTwiddles(quarterLength, (volatile f32 *)&re[halfLength + k], &twiddle[twiddleOffset - (quarterLength >> 1)]);
            }
            for (k = span * 2 - quarterLength; k < halfLength; k += span * 4) {
                fftApplyConjTwiddles(quarterLength, &re[k], &twiddle[twiddleOffset - quarterLength]);
                fftApplyConjTwiddles(quarterLength, &re[halfLength + k], &twiddle[twiddleOffset - quarterLength]);
            }
        }
        quarterLength >>= 2;
    }

    for (span = quarterLength; span < halfLength; span *= 4) {
        for (k = span - quarterLength; k < halfLength; k += span * 2) {
            fftApplyTwiddles(quarterLength, (volatile f32 *)&re[k], &twiddle[twiddleOffset - (quarterLength >> 1)]);
            fftSplitCore(quarterLength, &re[k], twiddleOffset, twiddle);
            fftApplyTwiddles(quarterLength, (volatile f32 *)&re[halfLength + k], &twiddle[twiddleOffset - (quarterLength >> 1)]);
            fftSplitCore(quarterLength, &re[halfLength + k], twiddleOffset, twiddle);
        }
        for (k = span * 2 - quarterLength; k < halfLength; k += span * 4) {
            fftApplyConjTwiddles(quarterLength, &re[k], &twiddle[twiddleOffset - quarterLength]);
            fftSplitCoreMirror(quarterLength, &re[k], twiddleOffset, twiddle);
            fftApplyConjTwiddles(quarterLength, &re[halfLength + k], &twiddle[twiddleOffset - quarterLength]);
            fftSplitCoreMirror(quarterLength, &re[halfLength + k], twiddleOffset, twiddle);
        }
    }
}

#pragma scheduling off
void fftApplyTwiddles(s32 arg0, volatile f32 *input, f32 *arg2)
{
  f32 *arg1 = (f32 *) input;
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f1;
  f32 temp_f1_2;
  f32 temp_f1_3;
  f32 temp_f1_4;
  f32 temp_f1_5;
  f32 temp_f1_6;
  f32 temp_f2;
  f32 temp_f2_2;
  f32 temp_f2_3;
  f32 temp_f2_4;
  f32 temp_f3;
  f32 temp_f3_2;
  f32 temp_f3_3;
  f32 temp_f3_4;
  f32 temp_f3_5;
  f32 temp_f3_6;
  f32 temp_f4;
  f32 temp_f4_2;
  f32 temp_f4_3;
  f32 temp_f4_4;
  f32 temp_f4_5;
  f32 temp_f4_6;
  f32 temp_f5;
  f32 temp_f5_2;
  f32 temp_f5_3;
  f32 temp_f5_4;
  f32 temp_f5_5;
  f32 temp_f5_6;
  f32 temp_f5_7;
  f32 temp_f5_8;
  f32 temp_f6;
  f32 temp_f6_2;
  f32 temp_f6_3;
  f32 temp_f6_4;
  f32 temp_f6_5;
  f32 temp_f6_6;
  f32 temp_f6_7;
  f32 temp_f6_8;
  f32 temp_f7;
  f32 temp_f7_2;
  f32 temp_f7_3;
  f32 temp_f7_4;
  f32 temp_f7_5;
  f32 temp_f8;
  f32 temp_f8_2;
  f32 temp_f8_3;
  f32 temp_f8_4;
  f32 temp_f8_5;
  f32 temp_f8_6;
  f32 temp_f8_7;
  f32 temp_f8_8;
  f32 temp_f9;
  f32 temp_f9_2;
  f32 temp_f9_3;
  f32 temp_f9_4;
  f32 temp_f9_5;
  f32 temp_f9_6;
  f32 temp_f10;
  f32 temp_f10_2;
  f32 temp_f10_3;
  f32 temp_f10_4;
  f32 temp_f10_5;
  f32 temp_f10_6;
  f32 temp_f11;
  f32 temp_f11_2;
  f32 temp_f11_3;
  f32 temp_f11_4;
  f32 temp_f11_5;
  f32 temp_f12;
  f32 temp_f12_2;
  f32 temp_f12_3;
  f32 temp_f12_4;
  f32 temp_f13;
  f32 temp_f13_2;
  f32 temp_f13_3;
  f32 temp_f30;
  f32 temp_f30_2;
  f32 temp_f30_3;
  f32 temp_f31;
  f32 temp_f31_2;
  s32 temp_r0;
  s32 temp_r0_2;
  s32 temp_r0_3;
  s32 temp_r3;
  s32 temp_r4;
  s32 temp_r5;
  s32 temp_r6;
  s32 temp_r7;
  s32 temp_r8;
  s32 temp_r8_2;
  s32 temp_r8_3;
  s32 temp_r8_5;
  s32 temp_r9;
  u8 temp_r9_2;
  s32 temp_r9_4;
  s32 temp_r10;
  s32 temp_r10_2;
  s32 temp_r10_3;
  s32 temp_r10_5;
  s32 temp_r11;
  s32 temp_r11_2;
  s32 temp_r28;
  s32 temp_r29;
  register s32 var_r3;
  register u32 var_ctr;
  u8 *var_r30;
  u8 *var_r5;
  s32 temp_r8_4;
  s32 temp_r9_3;
  s32 temp_r10_4;
  s32 temp_r11_3;
  s32 temp_r12_2;
  s32 temp_r29_2;
  s32 temp_r31_2;
  s32 temp_r0_4;
  s32 temp_r11f;
  s32 temp_r3f;
  s32 temp_r7p;
  s32 temp;
  temp_r0_4 = (temp_r7 = arg0 >> 3) - 1;
  temp_r10 = arg0 & 0xFFFFFFF8;
  temp_r4 = temp_r7 * 2;
  temp_r6 = temp_r4;
  temp_r4 = temp_r7 * 4;
  temp = (arg0 * 2) & 0xFFFFFFF0;
  temp_r0_2 = temp_r4 + temp_r6;
  temp_r9 = temp_r0_2 + 1;
  temp_r0 = temp_r4 + 1;
  temp_r3 = temp_r6 + 1;
  temp_r4 = temp_r0 * 4;
  temp_r0_2 = temp_r0_2 * 4;
  temp_r0 = temp_r3 * 4;
  temp_r9 = temp_r9 * 4;
  var_ctr = ((u32) temp_r0_4) >> 1;
  temp_f1 = arg1[0];
  var_r30 = ((u8 *) arg1) + 8;
  temp_f0 = *((f32 *) (((u8 *) ((f32 *) input)) + temp));
  var_r3 = 2;
  temp_f5 = arg1[1];
  temp_f4 = *((f32 *) (((u8 *) arg1) + temp_r4));
  temp_f6 = temp_f1 + temp_f0;
  temp_f8 = temp_f1 - temp_f0;
  temp_f3 = *((f32 *) (((u8 *) ((f32 *) input)) + temp_r10));
  temp_f2 = *((f32 *) (((u8 *) ((f32 *) input)) + temp_r0_2));
  temp_f7 = temp_f5 + temp_f4;
  temp_f1_2 = *((f32 *) (((u8 *) ((f32 *) input)) + temp_r0));
  temp_f0_2 = *((f32 *) (((u8 *) ((f32 *) input)) + temp_r9));
  temp_f5_2 = temp_f5 - temp_f4;
  temp_f9 = temp_f3 + temp_f2;
  temp_f10 = temp_f3 - temp_f2;
  temp_f11 = temp_f1_2 - temp_f0_2;
  temp_f4_2 = temp_f1_2 + temp_f0_2;
  temp_f2_2 = temp_f6 + temp_f9;
  temp_f0_3 = temp_f6 - temp_f9;
  temp_f1_3 = temp_f7 + temp_f4_2;
  arg1[0] = temp_f2_2;
  temp_f3_2 = temp_f8 - temp_f11;
  temp_f4_3 = temp_f7 - temp_f4_2;
  arg1[1] = temp_f1_3;
  temp_f2_3 = temp_f5_2 + temp_f10;
  temp_f1_4 = temp_f8 + temp_f11;
  *((f32 *) (((u8 *) arg1) + temp_r10)) = temp_f0_3;
  temp_f0_2 = temp_f5_2 - temp_f10;
  *((f32 *) (((u8 *) arg1) + temp_r0)) = temp_f4_3;
  *((f32 *) (((u8 *) arg1) + temp)) = temp_f3_2;
  *((f32 *) (((u8 *) arg1) + temp_r4)) = temp_f2_3;
  *((f32 *) (((u8 *) arg1) + temp_r0_2)) = temp_f1_4;
  *((f32 *) (((u8 *) arg1) + temp_r9)) = temp_f0_2;
  temp_f0 = arg2[1];
  var_r5 = (u8 *) arg2;
  if (temp_r7 > 2)
  {
    f32 temp_f6_6_a1;
    f32 temp_f5_6_a1;
    f32 temp_f4_6_a1;
    f32 temp_f3_2_a1;
    f32 temp_f2_3_a1;
    f32 temp_f2_2_a1;
    f32 temp_f1_6_a1;
    f32 temp_f1_3_a1;
    do
    {
      temp_r10_2 = var_r3 + temp_r6;
      temp_r28 = temp_r6 - var_r3;
      temp_r0 = temp_r10_2 + temp_r6;
      temp_f3_2_a1 = *((f32 *) var_r30);
      temp_f6_2 = *((f32 *) (var_r30 + 4));
      temp_r11_3 = temp_r0 * 4;
      temp_r31_2 = temp_r10_2 * 4;
      temp_r0_3 = temp_r0 + temp_r6;
      temp_r12_2 = temp_r0_3 * 4;
      temp_f1_5 = *((f32 *) (((u8 *) arg1) + temp_r11_3));
      temp_f5_3 = *((f32 *) (((u8 *) arg1) + temp_r31_2));
      temp_r29 = temp_r28 + temp_r6;
      temp_f2_2_a1 = *((f32 *) (((u8 *) arg1) + temp_r12_2));
      temp_f8_2 = temp_f3_2_a1 + temp_f1_5;
      temp_f11_2 = temp_f3_2_a1 - temp_f1_5;
      temp_f1_6_a1 = *((f32 *) ((((u8 *) arg1) + temp_r11_3) + 4));
      temp_f31 = temp_f5_3 + temp_f2_2_a1;
      temp_f4_4 = *((f32 *) ((((u8 *) arg1) + temp_r31_2) + 4));
      temp_f12 = temp_f5_3 - temp_f2_2_a1;
      temp_f3_3 = *((f32 *) ((((u8 *) arg1) + temp_r12_2) + 4));
      temp_f9_2 = temp_f6_2 + temp_f1_6_a1;
      temp_f2_3_a1 = *((f32 *) (var_r5 + 0x14));
      temp_f6_3 = temp_f6_2 - temp_f1_6_a1;
      temp_f1_3_a1 = *((f32 *) (var_r5 + 0x10));
      temp_f30 = temp_f4_4 + temp_f3_3;
      temp_r8_2 = temp_r29 + temp_r6;
      temp_f4_5 = temp_f4_4 - temp_f3_3;
      temp_f3_4 = *((f32 *) (var_r5 + 0x18));
      temp_f5_4 = temp_f8_2 + temp_f31;
      temp_r0_2 = temp_r8_2 + temp_r6;
      temp_f13 = temp_f6_3 + temp_f12;
      temp_r10_3 = temp_r8_2 * 4;
      temp_f10_2 = temp_f11_2 - temp_f4_5;
      *((f32 *) var_r30) = temp_f5_4;
      temp_f12_2 = temp_f6_3 - temp_f12;
      temp_r8_3 = temp_r0_2 * 4;
      temp_r0_3 = temp_r29 * 4;
      temp_r9_2 = (temp_r28 * 4) & 0xFFu;
      temp_f6_4 = temp_f9_2 + temp_f30;
      *((f32 *) (var_r30 + 4)) = temp_f6_4;
      temp_f11_3 = temp_f11_2 + temp_f4_5;
      temp_f4_6_a1 = -(*((f32 *) (var_r5 + 0x1C)));
      temp_r29_2 = temp_r0_3;
      *((f32 *) (((u8 *) arg1) + temp_r31_2)) = temp_f8_2 - temp_f31;
      temp_f8_3 = temp_f1_3_a1 * temp_f10_2;
      var_r5 += 0x10;
      *((f32 *) ((((u8 *) arg1) + temp_r31_2) + 4)) = temp_f9_2 - temp_f30;
      *((f32 *) (((u8 *) arg1) + temp_r11_3)) = temp_f8_3 - (temp_f2_3_a1 * temp_f13);
      *((f32 *) ((((u8 *) arg1) + temp_r11_3) + 4)) = (temp_f1_3_a1 * temp_f13) + (temp_f2_3_a1 * temp_f10_2);
      *((f32 *) (((u8 *) arg1) + temp_r12_2)) = (temp_f3_4 * temp_f11_3) + (temp_f4_6_a1 * temp_f12_2);
      *((f32 *) ((((u8 *) arg1) + temp_r12_2) + 4)) = (temp_f3_4 * temp_f12_2) - (temp_f4_6_a1 * temp_f11_3);
      temp_f9_3 = *((f32 *) (((u8 *) arg1) + temp_r9_2));
      temp_r9_3 = temp_r9_2;
      temp_f5_5 = *((f32 *) (((u8 *) arg1) + temp_r10_3));
      temp_r10_4 = temp_r10_3;
      temp_f8_4 = *((f32 *) ((((u8 *) arg1) + temp_r9_3) + 4));
      temp_f7_2 = *((f32 *) ((((u8 *) arg1) + temp_r10_4) + 4));
      temp_f10_3 = temp_f9_3 + temp_f5_5;
      temp_f9_4 = temp_f9_3 - temp_f5_5;
      temp_f6_5 = *((f32 *) (((u8 *) arg1) + temp_r0_3));
      temp_f5_6_a1 = *((f32 *) (((u8 *) arg1) + temp_r8_3));
      temp_r8_4 = temp_r8_3;
      temp_f12_3 = temp_f8_4 + temp_f7_2;
      temp_f13_2 = temp_f8_4 - temp_f7_2;
      temp_f7_3 = temp_f6_5 + temp_f5_6_a1;
      temp_f30_2 = temp_f6_5 - temp_f5_6_a1;
      temp_f8_5 = *((f32 *) ((((u8 *) arg1) + temp_r29_2) + 4));
      temp_f6_6_a1 = *((f32 *) ((((u8 *) arg1) + temp_r8_4) + 4));
      var_r30 += 8;
      temp_f31_2 = temp_f8_5 + temp_f6_6_a1;
      *((f32 *) (((u8 *) arg1) + temp_r9_3)) = temp_f10_3 + temp_f7_3;
      temp_f10_4 = temp_f8_5 - temp_f6_6_a1;
      var_r3 += 2;
      temp_f11_4 = (0, temp_f13_2 + temp_f30_2);
      temp_f8_6 = temp_f9_4 - temp_f10_4;
      *((f32 *) ((((u8 *) arg1) + temp_r9_3) + 4)) = temp_f12_3 + temp_f31_2;
      temp_f9_5 = temp_f9_4 + temp_f10_4;
      *((f32 *) (((u8 *) arg1) + temp_r29_2)) = temp_f10_3 - temp_f7_3;
      temp_f10_5 = temp_f13_2 - temp_f30_2;
      *((f32 *) ((((u8 *) arg1) + temp_r29_2) + 4)) = temp_f12_3 - temp_f31_2;
      *((f32 *) (((u8 *) arg1) + temp_r10_4)) = (temp_f2_3_a1 * temp_f8_6) - (temp_f1_3_a1 * temp_f11_4);
      *((f32 *) ((((u8 *) arg1) + temp_r10_4) + 4)) = (temp_f2_3_a1 * temp_f11_4) + (temp_f1_3_a1 * temp_f8_6);
      *((f32 *) (((u8 *) arg1) + temp_r8_4)) = (temp_f4_6_a1 * temp_f9_5) + (temp_f3_4 * temp_f10_5);
      *((f32 *) ((((u8 *) arg1) + temp_r8_4) + 4)) = (temp_f4_6_a1 * temp_f10_5) - (temp_f3_4 * temp_f9_5);
    }
    while ((--var_ctr) != 0);
  }
  temp_r11f = temp_r7 + temp_r6;
  temp_r9_4 = temp_r7 * 4;
  temp_r3f = temp_r11f + temp_r6;
  temp_r7p = temp_r7 + 1;
  temp_r7 = temp_r3f + temp_r6;
  temp_r5 = temp_r11f * 4;
  temp_r10_5 = temp_r3f * 4;
  temp_r8_5 = (temp_r3f + 1) * 4;
  temp_r3f = temp_r7 * 4;
  temp_r3 = (temp_r7 + 1) * 4;
  ;
  temp_r7 = temp_r7p * 4;
  temp_f3_5 = *((f32 *) (((u8 *) arg1) + temp_r9_4));
  temp_f1_6 = *((f32 *) (((u8 *) arg1) + temp_r10_5));
  temp_f6_6 = *((f32 *) (((u8 *) arg1) + temp_r5));
  temp_f5_6 = *((f32 *) (((u8 *) arg1) + temp_r3f));
  temp_f9_6 = temp_f3_5 + temp_f1_6;
  temp_f11_5 = temp_f3_5 - temp_f1_6;
  temp_f8_7 = *((f32 *) (((u8 *) arg1) + temp_r7));
  temp_f12_4 = temp_f6_6 + temp_f5_6;
  temp_f7_4 = *((f32 *) (((u8 *) arg1) + temp_r8_5));
  temp_f4_6 = *((f32 *) (((u8 *) arg1) + temp_r0_3));
  temp_f3_6 = *((f32 *) (((u8 *) arg1) + temp_r3));
  temp_f10_6 = temp_f8_7 + temp_f7_4;
  temp_f7_5 = temp_f8_7 - temp_f7_4;
  temp_f8_8 = temp_f6_6 - temp_f5_6;
  temp_f30_3 = temp_f4_6 - temp_f3_6;
  *((f32 *) (((u8 *) arg1) + temp_r9_4)) = temp_f9_6 + temp_f12_4;
  temp_f13_3 = temp_f4_6 + temp_f3_6;
  temp_f6_7 = temp_f7_5 + temp_f8_8;
  temp_f5_7 = temp_f11_5 - temp_f30_3;
  *((f32 *) (((u8 *) arg1) + temp_r7)) = temp_f10_6 + temp_f13_3;
  temp_f2_4 = -temp_f0;
  *((f32 *) (((u8 *) arg1) + temp_r5)) = temp_f9_6 - temp_f12_4;
  temp_f5_8 = temp_f11_5 + temp_f30_3;
  *((f32 *) (((u8 *) arg1) + ((temp_r11f + 1) * 4))) = temp_f10_6 - temp_f13_3;
  temp_f6_8 = temp_f7_5 - temp_f8_8;
  *((f32 *) (((u8 *) arg1) + temp_r10_5)) = temp_f0 * (temp_f5_7 - temp_f6_7);
  *((f32 *) (((u8 *) arg1) + temp_r8_5)) = temp_f0 * (temp_f6_7 + temp_f5_7);
  *((f32 *) (((u8 *) arg1) + temp_r3f)) = temp_f2_4 * (temp_f5_8 + temp_f6_8);
  *((f32 *) (((u8 *) arg1) + temp_r3)) = temp_f2_4 * (temp_f6_8 - temp_f5_8);
}

#pragma scheduling reset
void fftApplyConjTwiddles(s32 n, void *arg1, void *arg2) {
    u8 *a = (u8 *)arg1;
    u8 *w = (u8 *)arg2;
    s32 l, m, m2, m3;
    s32 j, j1, j2, j3, k, k1, k2, k3;
    s32 off_m, off_m1, off_m2, off_m2_1, off_m3, off_m3_1;
    f32 wn4r, wk1r, wk1i, wk2r, wk2i, wk3r, wk3i, wk4r, wk4i;
    f32 x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i;
    f32 y0r, y0i, y1r, y1i, y2r, y2i, y3r, y3i;
    u8 *p, *pw1, *pw2;
    u32 ctr;

    l = n >> 3;
    off_m2 = (n * 2) & 0xFFFFFFF0;
    off_m = n & 0xFFFFFFF8;
    m = l << 1;
    m2 = l << 2;
    m3 = m2 + m;
    off_m3 = m3 << 2;
    off_m3_1 = (m3 + 1) << 2;
    off_m1 = (m + 1) << 2;
    off_m2_1 = (m2 + 1) << 2;

    x1r = *(f32 *)(a + off_m) - *(f32 *)(a + off_m3_1);
    x2r = *(f32 *)(a + off_m) + *(f32 *)(a + off_m3_1);
    wn4r = *(f32 *)(w + 4);
    x1i = *(f32 *)(a + off_m1) + *(f32 *)(a + off_m3);
    x2i = *(f32 *)(a + off_m1) - *(f32 *)(a + off_m3);
    x0r = *(f32 *)a - *(f32 *)(a + off_m2_1);
    x0i = *(f32 *)(a + 4) + *(f32 *)(a + off_m2);
    x3r = *(f32 *)a + *(f32 *)(a + off_m2_1);
    x3i = *(f32 *)(a + 4) - *(f32 *)(a + off_m2);
    y0r = wn4r * (x1r - x1i);
    y0i = wn4r * (x1i + x1r);
    *(f32 *)a = x0r + y0r;
    *(f32 *)(a + 4) = x0i + y0i;
    *(f32 *)(a + off_m) = x0r - y0r;
    *(f32 *)(a + off_m1) = x0i - y0i;
    y2r = wn4r * (x2r - x2i);
    y2i = wn4r * (x2i + x2r);
    *(f32 *)(a + off_m2) = x3r - y2i;
    *(f32 *)(a + off_m2_1) = x3i + y2r;
    *(f32 *)(a + off_m3) = x3r + y2i;
    *(f32 *)(a + off_m3_1) = x3i - y2r;

    pw1 = w;
    pw2 = w + off_m2;
    p = a + 8;
    j = 2;
    ctr = (u32)(l - 1) >> 1;
    if (l > 2) {
        do {
            u8 *pj1, *pj2, *pj3, *pk, *pk1, *pk2, *pk3;
            s32 off_j2, off_j3, off_k, off_k1, off_k2, off_k3;

            j1 = j + m;
            k = m - j;
            j2 = j1 + m;
            j3 = j2 + m;
            pj1 = a + (j1 << 2);
            off_j2 = j2 << 2;
            off_j3 = j3 << 2;
            pj2 = a + off_j2;
            pj3 = a + off_j3;

            k1 = k + m;
            k2 = k1 + m;
            off_k2 = k2 << 2;
            off_k = k << 2;
            pk2 = a + off_k2;
            pk = a + off_k;

            x0r = *(f32 *)p + *(f32 *)(pj2 + 4);
            x0i = *(f32 *)(p + 4) - *(f32 *)(a + off_j2);
            x1r = *(f32 *)p - *(f32 *)(pj2 + 4);
            x1i = *(f32 *)(p + 4) + *(f32 *)(a + off_j2);
            x2r = *(f32 *)pj1 - *(f32 *)(pj3 + 4);
            x2i = *(f32 *)(pj1 + 4) + *(f32 *)(a + off_j3);
            x3r = *(f32 *)pj1 + *(f32 *)(pj3 + 4);
            x3i = *(f32 *)(pj1 + 4) - *(f32 *)(a + off_j3);

            wk1r = *(f32 *)(pw1 + 0x10);
            wk1i = *(f32 *)(pw1 + 0x14);
            wk2r = *(f32 *)(pw1 + 0x18);
            wk2i = -*(f32 *)(pw1 + 0x1C);
            wk3r = *(f32 *)(pw2 - 0x10);
            wk3i = *(f32 *)(pw2 - 0xC);
            wk4r = *(f32 *)(pw2 - 8);
            wk4i = -*(f32 *)(pw2 - 4);
            pw1 += 0x10;
            pw2 -= 0x10;

            y0r = wk1r * x1r - wk1i * x1i;
            y0i = wk1r * x1i + wk1i * x1r;
            y2r = wk3r * x2r - wk3i * x2i;
            y2i = wk3r * x2i + wk3i * x2r;
            *(f32 *)p = y0r + y2r;
            *(f32 *)(p + 4) = y0i + y2i;
            *(f32 *)pj1 = y0r - y2r;
            *(f32 *)(pj1 + 4) = y0i - y2i;
            y1r = wk2r * x0r + wk2i * x0i;
            y1i = wk2r * x0i - wk2i * x0r;
            y3r = wk4i * x3r + wk4r * x3i;
            y3i = wk4i * x3i - wk4r * x3r;
            *(f32 *)pj2 = y1r + y3r;
            *(f32 *)(pj2 + 4) = y1i + y3i;
            *(f32 *)pj3 = y1r - y3r;
            *(f32 *)(pj3 + 4) = y1i - y3i;

            off_k3 = (k2 + m) << 2;
            pk3 = a + off_k3;
            off_k1 = k1 << 2;
            pk1 = a + off_k1;

            x0r = *(f32 *)(a + off_k) + *(f32 *)(pk2 + 4);
            x0i = *(f32 *)(pk + 4) - *(f32 *)(a + off_k2);
            x1r = *(f32 *)(a + off_k) - *(f32 *)(pk2 + 4);
            x1i = *(f32 *)(pk + 4) + *(f32 *)(a + off_k2);
            x2r = *(f32 *)(a + off_k1) - *(f32 *)(pk3 + 4);
            x2i = *(f32 *)(pk1 + 4) + *(f32 *)pk3;
            x3r = *(f32 *)(a + off_k1) + *(f32 *)(pk3 + 4);
            x3i = *(f32 *)(pk1 + 4) - *(f32 *)pk3;

            y0r = wk3i * x1r - wk3r * x1i;
            y0i = wk3i * x1i + wk3r * x1r;
            y2r = wk1i * x2r - wk1r * x2i;
            y2i = wk1i * x2i + wk1r * x2r;
            *(f32 *)pk = y0r + y2r;
            *(f32 *)(pk + 4) = y0i + y2i;
            *(f32 *)pk1 = y0r - y2r;
            *(f32 *)(pk1 + 4) = y0i - y2i;
            y1r = wk4r * x0r + wk4i * x0i;
            y1i = wk4r * x0i - wk4i * x0r;
            y3r = wk2i * x3r + wk2r * x3i;
            y3i = wk2i * x3i - wk2r * x3r;
            *(f32 *)pk2 = y1r + y3r;
            *(f32 *)(pk2 + 4) = y1i + y3i;
            *(f32 *)pk3 = y1r - y3r;
            *(f32 *)(pk3 + 4) = y1i - y3i;

            p += 8;
            j += 2;
            ctr -= 1;
        } while (ctr != 0);
    }

    j1 = l + m;
    j2 = j1 + m;
    j3 = j2 + m;
    {
        s32 off_l = l << 2;
        s32 off_l1 = (l + 1) << 2;
        s32 off_j1 = j1 << 2;
        s32 off_j1_1 = (j1 + 1) << 2;
        s32 off_j2 = j2 << 2;
        s32 off_j2_1 = (j2 + 1) << 2;
        s32 off_j3 = j3 << 2;
        s32 off_j3_1 = (j3 + 1) << 2;

        x0r = *(f32 *)(a + off_l) + *(f32 *)(a + off_j2_1);
        x0i = *(f32 *)(a + off_l1) - *(f32 *)(a + off_j2);
        x1r = *(f32 *)(a + off_l) - *(f32 *)(a + off_j2_1);
        x1i = *(f32 *)(a + off_l1) + *(f32 *)(a + off_j2);
        x2r = *(f32 *)(a + off_j1) - *(f32 *)(a + off_j3_1);
        x2i = *(f32 *)(a + off_j1_1) + *(f32 *)(a + off_j3);
        x3r = *(f32 *)(a + off_j1) + *(f32 *)(a + off_j3_1);
        x3i = *(f32 *)(a + off_j1_1) - *(f32 *)(a + off_j3);

        wk1r = *(f32 *)(w + off_m);
        wk1i = *(f32 *)(w + off_m1);

        y0r = wk1r * x1r - wk1i * x1i;
        y0i = wk1r * x1i + wk1i * x1r;
        y2r = wk1i * x2r - wk1r * x2i;
        y2i = wk1i * x2i + wk1r * x2r;
        *(f32 *)(a + off_l) = y0r + y2r;
        *(f32 *)(a + off_l1) = y0i + y2i;
        *(f32 *)(a + off_j1) = y0r - y2r;
        *(f32 *)(a + off_j1_1) = y0i - y2i;
        y1r = wk1i * x0r - wk1r * x0i;
        y1i = wk1i * x0i + wk1r * x0r;
        y3r = wk1r * x3r - wk1i * x3i;
        y3i = wk1r * x3i + wk1i * x3r;
        *(f32 *)(a + off_j2) = y1r - y3r;
        *(f32 *)(a + off_j2_1) = y1i - y3i;
        *(f32 *)(a + off_j3) = y1r + y3r;
        *(f32 *)(a + off_j3_1) = y1i + y3i;
    }
}

#pragma opt_lifetimes off
#pragma scheduling reset
void fftSplitCore(s32 count, void *out, s32 twiddleBaseIndex, void *twiddleBase) {
    /* Forward FFT core: run the four quarter-size butterfly kernels over dst (count 0x40 or 0x80), taking twiddle factors from src at indices derived from srcIndex. */
    void *twiddleTable = twiddleBase;
    void *twiddlesA;
    void *twiddlesB;
    if (count == 0x80) {
        twiddlesA = (u8 *)twiddleTable + ((twiddleBaseIndex - 8) * 4);
        fn_80123E98(out, twiddlesA);
        twiddlesB = (u8 *)twiddleTable + ((twiddleBaseIndex - 0x20) * 4);
        fn_8012440C((u8 *)out + 0x80, twiddlesB);
        fn_80123E98((u8 *)out + 0x100, twiddlesA);
        fn_80123E98((u8 *)out + 0x180, twiddlesA);
        return;
    } else {
        void *twiddles = (u8 *)twiddleTable + ((twiddleBaseIndex - 0x10) * 4);
        fftSplitDirectKernel(out, twiddles);
        fftSplitSwapKernel((u8 *)out + 0x40, twiddles);
        fftSplitDirectKernel((u8 *)out + 0x80, twiddles);
        fftSplitDirectKernel((u8 *)out + 0xC0, twiddles);
    }
}
extern void fn_8012440C(void *, void *);
extern void fftSplitSwapKernel(void *, void *);
/* Mirror-branch twin of fftSplitCore: run the four quarter-size butterfly kernels over dst (count 0x40 or 0x80) with the mirrored twiddle branch on quarters 1 and 3. */ void fftSplitCoreMirror(s32 count, void *dst, s32 srcIndex, void *src) {
    /* Apply one of two DCT/transform kernels to dst based on count, using src at the given index offsets. */
    void *twiddleTable = src;
    void *twiddlesA;
    void *twiddlesB;
    if (count == 0x80) {
        twiddlesA = (u8 *)twiddleTable + ((srcIndex - 8) * 4);
        fn_80123E98(dst, twiddlesA);
        twiddlesB = (u8 *)twiddleTable + ((srcIndex - 0x20) * 4);
        fn_8012440C((u8 *)dst + 0x80, twiddlesB);
        fn_80123E98((u8 *)dst + 0x100, twiddlesA);
        fn_8012440C((u8 *)dst + 0x180, twiddlesB);
        return;
    } else {
        void *twiddles = (u8 *)twiddleTable + ((srcIndex - 0x10) * 4);
        fftSplitDirectKernel(dst, twiddles);
        fftSplitSwapKernel((u8 *)dst + 0x40, twiddles);
        fftSplitDirectKernel((u8 *)dst + 0x80, twiddles);
        fftSplitSwapKernel((u8 *)dst + 0xC0, twiddles);
    }
}

void fn_80123E98(void *arg0, void *arg1) {
    f32 sp58;
    f64 sp50;
    f64 sp48;
    f64 sp40;
    f64 sp38;
    f64 sp30;
    f64 sp28;
    f64 sp20;
    f64 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f10_3;
    f32 temp_f10_4;
    f32 temp_f10_5;
    f32 temp_f10_6;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f11_4;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f12_4;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f13_4;
    f32 temp_f13_5;
    f32 temp_f13_6;
    f32 temp_f13_7;
    f32 temp_f13_8;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f14_3;
    f32 temp_f15;
    f32 temp_f15_2;
    f32 temp_f15_3;
    f32 temp_f16;
    f32 temp_f16_2;
    f32 temp_f16_3;
    f32 temp_f16_4;
    f32 temp_f17;
    f32 temp_f17_2;
    f32 temp_f17_3;
    f32 temp_f17_4;
    f32 temp_f17_5;
    f32 temp_f17_6;
    f32 temp_f18;
    f32 temp_f19;
    f32 temp_f19_2;
    f32 temp_f19_3;
    f32 temp_f19_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f21_4;
    f32 temp_f21_5;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f23_4;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f25_4;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f26_3;
    f32 temp_f26_4;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f28_3;
    f32 temp_f28_4;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f5_5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f6_5;
    f32 temp_f6_6;
    f32 temp_f6_7;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f8;
    f32 temp_f8_10;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 temp_f8_5;
    f32 temp_f8_6;
    f32 temp_f8_7;
    f32 temp_f8_8;
    f32 temp_f8_9;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 temp_f9_5;
    f32 temp_f9_6;
    f32 temp_f9_7;
    f32 temp_f9_8;

    temp_f18 = M2C_FIELD(arg1, f32 *, 4);
    temp_f1 = M2C_FIELD(arg1, f32 *, 8);
    temp_f3 = M2C_FIELD(arg0, f32 *, 8);
    temp_f16 = temp_f18 * temp_f1;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x48);
    temp_f21 = M2C_FIELD(arg0, f32 *, 0xC);
    temp_f10 = M2C_FIELD(arg0, f32 *, 0x4C);
    temp_f4 = temp_f3 - temp_f0;
    temp_f17 = temp_f16 + temp_f1;
    temp_f5 = temp_f21 - temp_f10;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x28);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x68);
    temp_f22 = temp_f3 + temp_f0;
    temp_f19 = M2C_FIELD(arg0, f32 *, 0x2C);
    temp_f6 = temp_f2 - temp_f1_2;
    temp_f9 = M2C_FIELD(arg0, f32 *, 0x6C);
    temp_f21_2 = temp_f21 + temp_f10;
    temp_f14 = M2C_FIELD(arg0, f32 *, 0);
    temp_f20 = temp_f2 + temp_f1_2;
    temp_f0_2 = temp_f19 - temp_f9;
    temp_f8 = temp_f5 + temp_f6;
    temp_f13 = M2C_FIELD(arg0, f32 *, 0x40);
    temp_f29 = temp_f5 - temp_f6;
    temp_f23 = M2C_FIELD(arg0, f32 *, 4);
    temp_f7 = temp_f4 - temp_f0_2;
    temp_f0_3 = temp_f4 + temp_f0_2;
    temp_f15 = M2C_FIELD(arg0, f32 *, 0x44);
    temp_f1_3 = temp_f14 + temp_f13;
    temp_f14_2 = temp_f14 - temp_f13;
    temp_f12 = M2C_FIELD(arg0, f32 *, 0x20);
    temp_f11 = M2C_FIELD(arg0, f32 *, 0x60);
    temp_f19_2 = temp_f19 + temp_f9;
    temp_f6_2 = M2C_FIELD(arg0, f32 *, 0x24);
    temp_f5_2 = M2C_FIELD(arg0, f32 *, 0x64);
    temp_f31 = M2C_FIELD(arg0, f32 *, 0x10);
    temp_f2_2 = temp_f6_2 + temp_f5_2;
    temp_f5_3 = temp_f6_2 - temp_f5_2;
    temp_f13_2 = M2C_FIELD(arg0, f32 *, 0x50);
    temp_f3_2 = temp_f23 + temp_f15;
    temp_f6_3 = temp_f23 - temp_f15;
    temp_f10_2 = M2C_FIELD(arg0, f32 *, 0x30);
    temp_f4_2 = temp_f12 + temp_f11;
    temp_f15_2 = temp_f12 - temp_f11;
    temp_f12_2 = M2C_FIELD(arg0, f32 *, 0x14);
    temp_f11_2 = M2C_FIELD(arg0, f32 *, 0x54);
    temp_f9_2 = M2C_FIELD(arg0, f32 *, 0x70);
    temp_f8_2 = M2C_FIELD(arg0, f32 *, 0x34);
    temp_f1_4 = temp_f1_3 - temp_f4_2;
    temp_f7_2 = M2C_FIELD(arg0, f32 *, 0x74);
    temp_f4_3 = temp_f6_3 + temp_f15_2;
    temp_f6_4 = temp_f6_3 - temp_f15_2;
    sp8 = temp_f1_3 + temp_f4_2;
    temp_f15_3 = temp_f22 + temp_f20;
    temp_f20_2 = temp_f22 - temp_f20;
    temp_f22_2 = (temp_f17 * temp_f8) + (temp_f16 * temp_f7);
    temp_f0_4 = temp_f3_2 + temp_f2_2;
    temp_f2_3 = temp_f3_2 - temp_f2_2;
    sp10 = temp_f31 + temp_f13_2;
    temp_f3_3 = temp_f14_2 - temp_f5_3;
    temp_f5_4 = temp_f14_2 + temp_f5_3;
    temp_f14_3 = temp_f21_2 + temp_f19_2;
    spC = temp_f12_2 + temp_f11_2;
    temp_f25 = temp_f12_2 - temp_f11_2;
    temp_f19_3 = temp_f21_2 - temp_f19_2;
    temp_f21_3 = (temp_f17 * temp_f7) - (temp_f16 * temp_f8);
    temp_f23_2 = (temp_f16 * temp_f0_3) - (temp_f17 * temp_f29);
    temp_f13_3 = temp_f31 - temp_f13_2;
    temp_f24 = (temp_f16 * temp_f29) + (temp_f17 * temp_f0_3);
    temp_f11_3 = temp_f10_2 + temp_f9_2;
    temp_f12_3 = temp_f8_2 + temp_f7_2;
    temp_f30 = temp_f8_2 - temp_f7_2;
    temp_f8_3 = M2C_FIELD(arg0, f32 *, 0x5C);
    temp_f9_3 = temp_f10_2 - temp_f9_2;
    temp_f26 = M2C_FIELD(arg0, f32 *, 0x18);
    sp20 = (f64) M2C_FIELD(arg0, f32 *, 0x58);
    sp30 = (f64) temp_f8_3;
    sp28 = (f64) M2C_FIELD(arg0, f32 *, 0x1C);
    sp38 = (f64) M2C_FIELD(arg0, f32 *, 0x38);
    temp_f7_3 = sp10 + temp_f11_3;
    sp18 = (f64) temp_f26;
    temp_f26_2 = temp_f26 - (f32) sp20;
    temp_f8_4 = M2C_FIELD(arg0, f32 *, 0x78);
    sp40 = (f64) temp_f8_4;
    temp_f28 = (f32) sp28 - temp_f8_3;
    sp48 = (f64) M2C_FIELD(arg0, f32 *, 0x3C);
    temp_f13_4 = temp_f13_3 + temp_f30;
    temp_f30_2 = temp_f25 - temp_f9_3;
    sp58 = temp_f13_3 - temp_f30;
    temp_f8_5 = M2C_FIELD(arg0, f32 *, 0x7C);
    sp50 = (f64) temp_f8_5;
    temp_f29_2 = (f32) sp38 - temp_f8_4;
    temp_f31_2 = (f32) sp48 - temp_f8_5;
    temp_f8_6 = temp_f25 + temp_f9_3;
    temp_f10_3 = temp_f28 + temp_f29_2;
    temp_f28_2 = temp_f28 - temp_f29_2;
    sp14 = temp_f26_2 - temp_f31_2;
    temp_f27 = temp_f26_2 + temp_f31_2;
    temp_f25_2 = temp_f18 * (temp_f13_4 + temp_f30_2);
    temp_f8_7 = temp_f18 * (sp58 - temp_f8_6);
    temp_f9_4 = temp_f18 * (temp_f8_6 + sp58);
    temp_f26_3 = temp_f18 * (temp_f30_2 - temp_f13_4);
    temp_f10_4 = (temp_f16 * sp14) - (temp_f17 * temp_f10_3);
    temp_f13_5 = (temp_f16 * temp_f10_3) + (temp_f17 * sp14);
    temp_f16_2 = temp_f5_4 - temp_f25_2;
    temp_f30_3 = (temp_f17 * temp_f27) - (temp_f16 * temp_f28_2);
    temp_f31_3 = (temp_f17 * temp_f28_2) + (temp_f16 * temp_f27);
    temp_f28_3 = temp_f6_4 - temp_f26_3;
    temp_f17_2 = temp_f23_2 - temp_f30_3;
    temp_f29_3 = temp_f24 - temp_f31_3;
    temp_f25_3 = temp_f5_4 + temp_f25_2;
    temp_f24_2 = temp_f24 + temp_f31_3;
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) (temp_f16_2 + temp_f17_2);
    M2C_FIELD(arg0, f32 *, 0x64) = (f32) (temp_f28_3 + temp_f29_3);
    temp_f17_3 = temp_f6_4 + temp_f26_3;
    M2C_FIELD(arg0, f32 *, 0x68) = (f32) (temp_f16_2 - temp_f17_2);
    temp_f23_3 = temp_f23_2 + temp_f30_3;
    M2C_FIELD(arg0, f32 *, 0x6C) = (f32) (temp_f28_3 - temp_f29_3);
    temp_f25_4 = temp_f22_2 + temp_f13_5;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) (temp_f25_3 - temp_f24_2);
    temp_f5_5 = temp_f3_3 + temp_f8_7;
    M2C_FIELD(arg0, f32 *, 0x78) = (f32) (temp_f25_3 + temp_f24_2);
    temp_f23_4 = temp_f21_3 + temp_f10_4;
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) (temp_f17_3 + temp_f23_3);
    temp_f16_3 = temp_f4_3 + temp_f9_4;
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (temp_f17_3 - temp_f23_3);
    temp_f6_5 = (f32) sp18 + (f32) sp20;
    temp_f24_3 = (f32) sp38 + (f32) sp40;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (temp_f5_5 + temp_f23_4);
    temp_f3_4 = temp_f3_3 - temp_f8_7;
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) (temp_f16_3 + temp_f25_4);
    temp_f17_4 = (f32) sp28 + (f32) sp30;
    temp_f4_4 = temp_f4_3 - temp_f9_4;
    temp_f26_4 = (f32) sp48 + (f32) sp50;
    temp_f28_4 = sp10 - temp_f11_3;
    temp_f27_2 = spC + temp_f12_3;
    temp_f29_4 = spC - temp_f12_3;
    temp_f11_4 = temp_f6_5 + temp_f24_3;
    temp_f12_4 = temp_f17_4 + temp_f26_4;
    temp_f6_6 = temp_f6_5 - temp_f24_3;
    temp_f17_5 = temp_f17_4 - temp_f26_4;
    temp_f8_8 = temp_f21_3 - temp_f10_4;
    temp_f9_5 = temp_f22_2 - temp_f13_5;
    temp_f21_4 = temp_f19_3 + temp_f6_6;
    temp_f13_6 = temp_f20_2 - temp_f17_5;
    temp_f10_5 = temp_f20_2 + temp_f17_5;
    temp_f19_4 = temp_f19_3 - temp_f6_6;
    temp_f21_5 = temp_f18 * (temp_f13_6 - temp_f21_4);
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (temp_f16_3 - temp_f25_4);
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (temp_f5_5 - temp_f23_4);
    temp_f20_3 = temp_f1_4 - temp_f29_4;
    M2C_FIELD(arg0, f32 *, 0x50) = (f32) (temp_f3_4 - temp_f9_5);
    temp_f17_6 = temp_f18 * (temp_f21_4 + temp_f13_6);
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) (temp_f4_4 + temp_f8_8);
    temp_f9_6 = temp_f2_3 + temp_f28_4;
    temp_f16_4 = temp_f18 * (temp_f10_5 - temp_f19_4);
    temp_f13_7 = temp_f2_3 - temp_f28_4;
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) (temp_f3_4 + temp_f9_5);
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (temp_f4_4 - temp_f8_8);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (temp_f20_3 + temp_f21_5);
    temp_f13_8 = temp_f18 * (temp_f19_4 + temp_f10_5);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (temp_f9_6 + temp_f17_6);
    temp_f9_7 = temp_f1_4 + temp_f29_4;
    temp_f10_6 = temp_f15_3 + temp_f11_4;
    temp_f8_9 = sp8 + temp_f7_3;
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (temp_f9_6 - temp_f17_6);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (temp_f20_3 - temp_f21_5);
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (temp_f9_7 - temp_f13_8);
    temp_f8_10 = temp_f0_4 + temp_f27_2;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f8_9 + temp_f10_6);
    temp_f1_5 = sp8 - temp_f7_3;
    temp_f9_8 = temp_f14_3 + temp_f12_4;
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (temp_f13_7 + temp_f16_4);
    temp_f7_4 = temp_f14_3 - temp_f12_4;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (temp_f9_7 + temp_f13_8);
    temp_f0_5 = temp_f0_4 - temp_f27_2;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (temp_f13_7 - temp_f16_4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f8_9 - temp_f10_6);
    temp_f6_7 = temp_f15_3 - temp_f11_4;
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f8_10 + temp_f9_8);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (temp_f8_10 - temp_f9_8);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f1_5 - temp_f7_4);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_f0_5 + temp_f6_7);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (temp_f1_5 + temp_f7_4);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (temp_f0_5 - temp_f6_7);
}

#pragma push
#pragma opt_common_subs off
void fn_8012440C(void *arg0, void *arg1) {
    f32 *a = (f32 *)arg0;
    f32 *w = (f32 *)arg1;

    f32 wn4r, wk2r, wk2i, wk3r, wk3i, wk4r, wk4i;
    f32 x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i;
    f32 y0r, y0i, y1r, y1i, y2r, y2i, y3r, y3i;
    f32 t0, t1, t2, t3, t4, t5, t6, t7;
    f32 z0r, z0i, z1r, z1i, z2r, z2i, z3r, z3i;
    f32 u0, u1, u2, u3, u4, u5, u6, u7;
    f32 v0, v1, v2, v3, v4, v5, v6, v7;
    f32 p0, p1, p2, p3, p4, p5, p6, p7;
    f32 q0, q1, q2, q3, q4, q5, q6, q7;
    f32 r0, r1, r2, r3, r4, r5;

    f32 a8_25_sub, a8_25_add, a2, a9_24_add, a19, a9_24_sub, a3, a18;
    f32 a2_19_sub, a3_18_add, a3_18_sub, a10_27_add, a11_26_sub;
    f32 a10_27_sub, a11_26_add, a0, a2_19_add, a17, m0, a1, a16, m1, m2, m3;
    f32 temp;

    temp = a[8] - a[25];
    a8_25_sub = temp;
    a8_25_add = a[25] + a[8];
    a2 = a[2];
    a9_24_add = a[9] + a[24];
    a19 = a[19];
    a9_24_sub = a[9] - a[24];
    a3 = a[3];
    a18 = a[18];
    a2_19_sub = a2 - a19;
    wk2r = w[4];
    a3_18_add = a3 + a18;
    wk2i = w[5];
    a3_18_sub = a3 - a18;
    wn4r = w[1];
    a10_27_add = a[10] + a[27];
    a11_26_sub = a[11] - a[26];
    wk3r = w[6];
    a10_27_sub = a[10] - a[27];
    wk3i = w[7];
    a11_26_add = a[11] + a[26];
    a0 = a[0];
    a2_19_add = a2 + a19;
    a17 = a[17];
    m0 = wn4r * (a9_24_add + a8_25_sub);
    a1 = a[1];
    a16 = a[16];
    m1 = wn4r * (a9_24_sub + a8_25_add);
    wk4r = w[8];
    wk4i = w[9];
    m2 = wn4r * (a8_25_sub - a9_24_add);
    m3 = wn4r * (a8_25_add - a9_24_sub);

    x0r = a0 - a17;
    x0i = a1 + a16;
    x1r = a0 + a17;
    x1i = a1 - a16;

    t0 = x0r + m2;
    t1 = x0i + m0;
    t2 = x0r - m2;
    t3 = x0i - m0;
    t4 = x1r + m1;
    t5 = x1r - m1;
    t6 = x1i - m3;
    t7 = x1i + m3;

    y0r = (wk2r * a3_18_add) + (wk2i * a2_19_sub);
    y0i = (wk2r * a2_19_sub) - (wk2i * a3_18_add);
    y1r = (wk3i * a10_27_sub) - (wk3r * a11_26_add);
    y1i = (wk3i * a11_26_add) + (wk3r * a10_27_sub);
    y2r = (wk2r * a11_26_sub) - (wk2i * a10_27_add);
    y2i = (wk2r * a10_27_add) + (wk2i * a11_26_sub);
    y3r = (wk3r * a3_18_sub) + (wk3i * a2_19_add);
    y3i = (wk3r * a2_19_add) - (wk3i * a3_18_sub);

    u0 = y0r - y1i;
    u1 = y0i + y1r;
    u2 = y0r + y1i;
    u3 = y0i - y1r;
    u4 = y3i - y2i;
    u5 = y3i + y2i;
    u6 = y3r - y2r;
    u7 = y3r + y2r;

    {
        f32 a4_21_sub = a[4] - a[21];
        f32 a4_21_add = a[4] + a[21];
        f32 a5_20_add = a[5] + a[20];
        f32 a5_20_sub = a[5] - a[20];
        f32 a12_29_sub = a[12] - a[29];
        f32 a12_29_add = a[12] + a[29];
        f32 a13_28_add = a[13] + a[28];
        f32 a13_28_sub = a[13] - a[28];
        f32 a6_23_sub = a[6] - a[23];
        f32 a6_23_add = a[6] + a[23];
        f32 a7_22_add = a[7] + a[22];
        f32 a7_22_sub = a[7] - a[22];
        f32 a14 = a[14];
        f32 a31 = a[31];
        f32 a15 = a[15];
        f32 a30 = a[30];
        f32 a14_31_sub = a14 - a31;
        f32 a15_30_add = a15 + a30;
        f32 a14_31_add = a14 + a31;
        f32 a15_30_sub = a15 - a30;

        z0r = (wk4r * a4_21_sub) - (wk4i * a5_20_add);
        z0i = (wk4r * a5_20_add) + (wk4i * a4_21_sub);
        z1r = (wk4i * a12_29_sub) - (wk4r * a13_28_add);
        z1i = (wk4i * a13_28_add) + (wk4r * a12_29_sub);
        z2r = (wk4i * a4_21_add) - (wk4r * a5_20_sub);
        z2i = (wk4i * a5_20_sub) + (wk4r * a4_21_add);
        z3r = (wk4r * a12_29_add) - (wk4i * a13_28_sub);
        z3i = (wk4r * a13_28_sub) + (wk4i * a12_29_add);

        v0 = (wk3r * a6_23_sub) - (wk3i * a7_22_add);
        v1 = (wk3r * a7_22_add) + (wk3i * a6_23_sub);
        v2 = (wk2i * a14_31_sub) - (wk2r * a15_30_add);
        v3 = (wk2i * a15_30_add) + (wk2r * a14_31_sub);
        v4 = (wk2i * a7_22_sub) - (wk2r * a6_23_add);
        v5 = (wk2i * a6_23_add) + (wk2r * a7_22_sub);
        v6 = (wk3i * a14_31_add) - (wk3r * a15_30_sub);
        v7 = (wk3i * a15_30_sub) + (wk3r * a14_31_add);
    }

    p0 = z0r + z1r;
    p1 = z0i + z1i;
    p2 = z0r - z1r;
    p3 = z0i - z1i;
    p4 = z2r - z3r;
    p5 = z2i - z3i;
    p6 = z2r + z3r;
    p7 = z2i + z3i;

    q0 = v0 + v2;
    q1 = v1 + v3;
    q2 = v1 - v3;
    q3 = v0 - v2;
    q4 = v5 - v7;
    q5 = v4 - v6;
    q6 = v4 + v6;
    q7 = v5 + v7;

    r0 = u3 - q2;
    r1 = u0 + q3;
    r2 = u3 + q2;
    r3 = u0 - q3;
    r4 = u5 + q5;
    r5 = u7 - q4;

    {
        f32 s0 = t0 + p0;
        f32 s1 = t1 + p1;
        f32 s2 = t0 - p0;
        f32 s3 = t1 - p1;
        f32 s4 = u1 + q1;
        f32 s5 = u2 + q0;
        f32 s6 = u2 - q0;
        f32 s7 = u1 - q1;

        a[0] = s0 + s4;
        a[1] = s1 + s5;
        a[2] = s0 - s4;
        a[3] = s1 - s5;
        a[4] = s2 - s6;
        a[6] = s2 + s6;
        a[5] = s3 + s7;
        a[7] = s3 - s7;
    }
    {
        f32 s0 = t2 - p2;
        f32 s1 = t3 + p3;
        f32 s2 = t2 + p2;
        f32 s3 = t3 - p3;
        f32 w0 = wn4r * (r0 - r1);
        f32 w1 = wn4r * (r1 + r0);
        f32 w2 = wn4r * (r2 - r3);
        f32 w3 = wn4r * (r3 + r2);
        a[8] = s0 + w0;
        a[9] = s1 + w1;
        a[10] = s0 - w0;
        a[11] = s1 - w1;
        a[12] = s2 - w3;
        a[14] = s2 + w3;
        a[13] = s3 + w2;
        a[15] = s3 - w2;
    }
    {
        f32 s0 = t5 + p4;
        f32 s1 = t7 + p5;
        f32 s2 = t5 - p4;
        f32 s3 = t7 - p5;
        f32 s4 = u4 - q7;
        f32 s5 = u6 - q6;
        f32 s6 = u6 + q6;
        f32 s7 = u4 + q7;
        a[16] = s0 + s4;
        a[17] = s1 + s5;
        a[18] = s0 - s4;
        a[19] = s1 - s5;
        a[20] = s2 - s6;
        a[21] = s3 + s7;
        a[22] = s2 + s6;
        a[23] = s3 - s7;
    }
    {
        f32 s0 = t4 - p6;
        f32 s1 = t6 + p7;
        f32 s2 = t4 + p6;
        f32 s3 = t6 - p7;
        f32 c0 = u5 - q5;
        f32 c1 = u7 + q4;
        f32 w0 = wn4r * (r4 - r5);
        f32 w1 = wn4r * (r5 + r4);
        f32 w2 = wn4r * (c0 - c1);
        f32 w3 = wn4r * (c1 + c0);
        a[24] = s0 + w0;
        a[25] = s1 + w1;
        a[26] = s0 - w0;
        a[27] = s1 - w1;
        a[28] = s2 - w3;
        a[29] = s3 + w2;
        a[30] = s2 + w3;
        a[31] = s3 - w2;
    }
}
void fftSplitDirectKernel(void *arg0, void *arg1)
{
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f10;
  f32 temp_f10_2;
  f32 temp_f11;
  f32 temp_f11_2;
  f32 temp_f11_3;
  f32 temp_f12;
  f32 temp_f12_2;
  f32 temp_f12_3;
  f32 temp_f13;
  f32 temp_f1;
  f32 temp_f1_2;
  f32 temp_f1_3;
  f32 temp_f22;
  f32 temp_f22_2;
  f32 temp_f22_3;
  f32 temp_f23;
  f32 temp_f23_2;
  f32 temp_f24_2;
  f32 temp_f25;
  f32 temp_f26;
  f32 temp_f27;
  f32 temp_f28;
  f32 temp_f29;
  f32 temp_f2;
  f32 temp_f2_2;
  f32 temp_f2_3;
  f32 temp_f30;
  f32 temp_f31;
  f32 temp_f3;
  f32 temp_f3_2;
  f32 temp_f3_3;
  f32 temp_f4;
  f32 temp_f4_2;
  f32 temp_f4_3;
  f32 temp_f5;
  f32 temp_f5_2;
  f32 temp_f5_3;
  f32 temp_f6;
  f32 temp_f6_2;
  f32 temp_f9_2;
  f32 temp_f6_3;
  f32 temp_f6_4;
  f32 temp_f7;
  f32 temp_f7_2;
  f32 temp_f9;
  f32 temp_f7_3;
  f32 temp_f7_4;
  f32 temp_f8;
  f32 temp_f8_2;
  f32 temp;
  f32 temp2;
  f32 *temp3;
  f32 temp4;
  temp3 = (f32 *) arg0;
  temp_f1 = temp3[2];
  temp_f0 = ((f32 *) arg0)[10];
  temp4 = ((f32 *) arg0)[3];
  temp_f31 = temp4;
  temp_f3 = temp_f1 - temp_f0;
  temp_f0_2 = temp_f1 + temp_f0;
  temp_f2 = ((f32 *) arg0)[6];
  temp_f1_2 = ((f32 *) arg0)[14];
  temp_f4 = temp_f31 - ((f32 *) arg0)[11];
  temp_f12 = ((f32 *) arg0)[7];
  temp_f6 = temp_f2 - temp_f1_2;
  temp = ((f32 *) arg0)[15];
  temp_f11 = temp;
  temp_f1_3 = temp_f2 + temp_f1_2;
  temp_f2_2 = temp_f12 - temp_f11;
  temp_f10 = ((f32 *) arg0)[0];
  temp_f5 = ((f32 *) arg0)[8];
  temp_f29 = temp_f4 + temp_f6;
  temp_f23 = ((f32 *) arg0)[1];
  temp_f22 = temp_f4 - temp_f6;
  temp_f6 = ((f32 *) arg0)[9];
  temp_f28 = temp_f3 - temp_f2_2;
  temp_f25 = ((f32 *) arg0)[4];
  temp_f30 = temp_f3 + temp_f2_2;
  temp_f26 = ((f32 *) arg0)[12];
  temp_f3_2 = temp_f10 + temp_f5;
  temp_f9 = ((f32 *) arg0)[5];
  temp_f6_2 = ((f32 *) arg0)[13];
  temp_f2_3 = ((f32 *) arg1)[1];
  temp_f27 = temp_f28 - temp_f29;
  temp_f28 = temp_f29 + temp_f28;
  temp_f5_2 = temp_f10 - temp_f5;
  temp_f22_2 = temp_f12 + temp_f11;
  temp_f7 = temp_f25 + temp_f26;
  ;
  temp_f4_2 = temp_f23 + temp_f6;
  temp_f11_2 = temp_f3_2 + temp_f7;
  temp_f8 = temp_f6_2 + temp_f9;
  temp_f10_2 = temp_f9 - temp_f6_2;
  temp_f6_3 = temp_f23 - temp_f6;
  temp_f23_2 = temp_f31 + ((f32 *) arg0)[11];
  temp_f9_2 = temp_f25 - temp_f26;
  temp_f26 = temp_f23_2 + temp_f22_2;
  temp_f24_2 = temp_f4_2 + temp_f8;
  ((f32 *) arg0)[0] = (f32) (temp_f11_2 + (temp_f0_2 + temp_f1_3));
  temp_f3_3 = temp_f3_2 - temp_f7;
  temp_f7_2 = temp_f4_2 - temp_f8;
  ((f32 *) arg0)[2] = (f32) (temp_f11_2 - (temp_f0_2 + temp_f1_3));
  temp_f22_3 = temp_f23_2 - temp_f22_2;
  temp_f0_3 = temp_f0_2 - temp_f1_3;
  ((f32 *) arg0)[1] = (f32) (temp_f24_2 + temp_f26);
  ((f32 *) arg0)[3] = (f32) (temp_f24_2 - temp_f26);
  temp_f7_3 = temp_f5_2 - temp_f10_2;
  ((f32 *) arg0)[4] = (f32) (temp_f3_3 - temp_f22_3);
  temp_f11_3 = temp_f2_3 * temp_f27;
  ((f32 *) arg0)[6] = (f32) (temp_f3_3 + temp_f22_3);
  temp_f8_2 = temp_f6_3 + temp_f9_2;
  temp_f12_3 = temp_f2_3 * temp_f28;
  ((f32 *) arg0)[7] = (f32) (temp_f7_2 - temp_f0_3);
  ((f32 *) arg0)[5] = (f32) (temp_f7_2 + temp_f0_3);
  ((f32 *) arg0)[8] = (f32) (temp_f7_3 + temp_f11_3);
  temp_f4_3 = temp_f5_2 + temp_f10_2;
  temp_f5_3 = temp_f6_3 - temp_f9_2;
  temp_f7_4 = temp_f2_3 * (temp_f30 + temp_f22);
  ((f32 *) arg0)[9] = (f32) ((temp_f6_3 + temp_f9_2) + temp_f12_3);
  temp_f6_4 = temp_f2_3 * (temp_f30 - temp_f22);
  ((f32 *) arg0)[10] = (f32) (temp_f7_3 - temp_f11_3);
  ((f32 *) arg0)[11] = (f32) (temp_f8_2 - temp_f12_3);
  ((f32 *) arg0)[13] = (f32) (temp_f5_3 + temp_f6_4);
  ((f32 *) arg0)[12] = (f32) (temp_f4_3 - temp_f7_4);
  ((f32 *) arg0)[14] = (f32) (temp_f4_3 + temp_f7_4);
  ((f32 *) arg0)[15] = (f32) (temp_f5_3 - temp_f6_4);
}

#pragma push
#pragma scheduling off
/* Butterfly kernel for one FFT quarter (quarter 1 in fftSplitCore, also quarter 3 in fftSplitCoreMirror): pairs the 16 samples as complex c0-c4, c1-c5, c2-c6, c3-c7 with re/im swapped and scales the cross terms by the three twiddle scalars at +0x4, +0x10 and +0x14. */ void fftSplitSwapKernel(void *data, void *twiddles) {
    f32 v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v31, v30, v29, v28, v27, v26, v25, v24, v23, v22, v21, v20, v19;
    f32 temp;
    temp = ((f32 *)data)[4];
    v1 = temp;
    v0 = ((f32 *)data)[13];
    v5 = ((f32 *)data)[5];
    v4 = ((f32 *)data)[12];
    v9 = v1 - v0;
    v7 = v1 + v0;
    v3 = ((f32 *)data)[2];
    v10 = v5 + v4;
    v2 = ((f32 *)data)[11];
    v8 = v5 - v4;
    v6 = v3 - v2;
    v28 = ((f32 *)twiddles)[4];
    v2 = v3 + v2;
    v1 = ((f32 *)data)[3];
    v22 = v9 - v10;
    v0 = ((f32 *)data)[10];
    v21 = v10 + v9;
    v5 = ((f32 *)data)[6];
    v4 = ((f32 *)data)[15];
    v9 = v7 - v8;
    v29 = ((f32 *)twiddles)[1];
    v8 = v8 + v7;
    v25 = v1 + v0;
    v27 = ((f32 *)twiddles)[5];
    v3 = v1 - v0;
    v1 = ((f32 *)data)[7];
    v0 = ((f32 *)data)[14];
    v20 = v28 * v6;
    v23 = v5 - v4;
    v13 = ((f32 *)data)[0];
    v31 = v5 + v4;
    v12 = ((f32 *)data)[9];
    v24 = v1 + v0;
    v11 = ((f32 *)data)[1];
    v30 = v1 - v0;
    v10 = ((f32 *)data)[8];
    v26 = v13 - v12;
    v19 = v27 * v25;
    v7 = v28 * v25;
    v25 = v11 + v10;
    v6 = v27 * v6;
    v5 = v27 * v23;
    v0 = v28 * v24;
    v4 = v27 * v24;
    v1 = v28 * v23;
    v24 = v29 * v22;
    v23 = v29 * v21;
    v21 = v7 + v6;
    v1 = v4 + v1;
    v22 = v20 - v19;
    v0 = v5 - v0;
    v20 = v21 + v1;
    v10 = v11 - v10;
    v7 = v22 + v0;
    v4 = v26 + v24;
    v6 = v25 + v23;
    v12 = v13 + v12;
    v5 = v4 + v7;
    v19 = v4 - v7;
    v4 = v6 + v20;
    v20 = v6 - v20;
    ((f32 *)data)[0] = v5;
    v7 = v27 * v2;
    v6 = v28 * v3;
    ((f32 *)data)[1] = v4;
    v5 = v27 * v3;
    v4 = v28 * v2;
    ((f32 *)data)[2] = v19;
    v3 = v28 * v31;
    v2 = v27 * v30;
    ((f32 *)data)[3] = v20;
    v20 = v28 * v30;
    v19 = v27 * v31;
    v2 = v3 - v2;
    v9 = v29 * v9;
    v3 = v20 + v19;
    v8 = v29 * v8;
    v6 = v7 - v6;
    v4 = v5 + v4;
    v11 = v26 - v24;
    v20 = v25 - v23;
    v22 = v22 - v0;
    v1 = v21 - v1;
    v7 = v12 - v8;
    v21 = v6 - v2;
    v0 = v11 - v1;
    v13 = v11 + v1;
    v1 = v7 + v21;
    v5 = v20 + v22;
    ((f32 *)data)[4] = v0;
    v8 = v12 + v8;
    v11 = v20 - v22;
    ((f32 *)data)[8] = v1;
    v12 = v4 + v3;
    v23 = v4 - v3;
    ((f32 *)data)[5] = v5;
    v19 = v10 + v9;
    v7 = v7 - v21;
    ((f32 *)data)[6] = v13;
    v3 = v8 - v12;
    v0 = v19 + v23;
    ((f32 *)data)[7] = v11;
    v5 = v19 - v23;
    v1 = v8 + v12;
    ((f32 *)data)[10] = v7;
    v4 = v10 - v9;
    v6 = v6 + v2;
    ((f32 *)data)[9] = v0;
    ((f32 *)data)[11] = v5;
    v2 = v4 + v6;
    v0 = v4 - v6;
    ((f32 *)data)[12] = v3;
    ((f32 *)data)[13] = v2;
    ((f32 *)data)[14] = v1;
    ((f32 *)data)[15] = v0;
}
#pragma pop
/* Fixed-size (n == 8) forward FFT, called by fftForwardTransform: combine the four
 * +/-0x10 pairs into sums and differences, then fold those across +/-8 with a sign
 * swap on the second half to write the eight in-place complex outputs (re/im pairs).
 * Locals are reused on purpose to keep the compiler's float-register mapping. */
void fftFixed8(void *data) {
    f32 evenHi;
    f32 evenLo;
    f32 quadHi;
    f32 quadLo;
    f32 pairHi;
    f32 pairLo;
    f32 sum0;
    f32 sum1;
    f32 diff0;
    f32 diff1;
    f32 sum2;
    f32 diff2;
    f32 diff3;

    evenLo = *(f32 *)((u8 *)data + 0);
    evenHi = *(f32 *)((u8 *)data + 0x10);
    pairLo = *(f32 *)((u8 *)data + 4);
    pairHi = *(f32 *)((u8 *)data + 0x14);
    sum0 = evenLo + evenHi;
    diff0 = evenLo - evenHi;
    quadLo = *(f32 *)((u8 *)data + 8);
    quadHi = *(f32 *)((u8 *)data + 0x18);
    sum1 = pairLo + pairHi;
    evenLo = *(f32 *)((u8 *)data + 0xC);
    evenHi = *(f32 *)((u8 *)data + 0x1C);
    diff1 = pairLo - pairHi;
    diff3 = evenLo - evenHi;
    pairHi = evenLo + evenHi;
    sum2 = quadLo + quadHi;
    diff2 = quadLo - quadHi;
    *(f32 *)((u8 *)data + 0) = sum0 + sum2;
    *(f32 *)((u8 *)data + 4) = sum1 + pairHi;
    *(f32 *)((u8 *)data + 0x10) = sum0 - sum2;
    *(f32 *)((u8 *)data + 0x14) = sum1 - pairHi;
    *(f32 *)((u8 *)data + 8) = diff0 - diff3;
    *(f32 *)((u8 *)data + 0xC) = diff1 + diff2;
    *(f32 *)((u8 *)data + 0x18) = diff0 + diff3;
    *(f32 *)((u8 *)data + 0x1C) = diff1 - diff2;
}
#pragma opt_propagation reset
/* Radix-2 DIF FFT butterfly (the n==8 base case of the inverse transform): four complex samples (re/im float pairs) in `data` are replaced in place by the two-stage butterfly result. */
/* Inverse-direction twin of fftFixed8: the n==8 radix-2 DIF base case of the inverse FFT, replacing four complex samples in place. Locals reuse the pairs fftFixed8 uses, and are reused to keep the compiler's float-register mapping. */ /* Radix-2 DIF FFT butterfly, n==8 base case of the inverse transform: replaces four complex samples in place with the two-stage butterfly result. */ /* Radix-2 DIF FFT butterfly (n==8 base case of the inverse transform): four complex samples (re/im float pairs) are replaced in place by the two-stage butterfly result. */ /* Radix-2 DIF FFT butterfly (n==8 base case of the inverse transform): four complex samples (re/im float pairs) in arg0 are replaced in place by the two-stage butterfly result. */ /* Radix-2 DIF FFT butterfly (n==8 base case of the inverse transform): four complex samples (re/im float pairs) in arg0 are replaced in place by the two-stage butterfly result. */ void fftInverseFixed8(void *data) {
    f32 evenHi;
    f32 evenLo;
    f32 quadHi;
    f32 quadLo;
    f32 pairHi;
    f32 pairLo;
    f32 sum0;
    f32 sum1;
    f32 diff0;
    f32 diff1;
    f32 sum2;
    f32 diff2;
    f32 diff3;

    evenLo = *(f32 *)((u8 *)data + 0);
    evenHi = *(f32 *)((u8 *)data + 0x10);
    pairLo = *(f32 *)((u8 *)data + 4);
    pairHi = *(f32 *)((u8 *)data + 0x14);
    sum0 = evenLo + evenHi;
    diff0 = evenLo - evenHi;
    quadLo = *(f32 *)((u8 *)data + 8);
    quadHi = *(f32 *)((u8 *)data + 0x18);
    sum1 = pairLo + pairHi;
    evenLo = *(f32 *)((u8 *)data + 0xC);
    evenHi = *(f32 *)((u8 *)data + 0x1C);
    diff1 = pairLo - pairHi;
    diff3 = evenLo - evenHi;
    pairHi = evenLo + evenHi;
    sum2 = quadLo + quadHi;
    diff2 = quadLo - quadHi;
    *(f32 *)((u8 *)data + 0) = sum0 + sum2;
    *(f32 *)((u8 *)data + 4) = sum1 + pairHi;
    *(f32 *)((u8 *)data + 0x10) = sum0 - sum2;
    *(f32 *)((u8 *)data + 0x14) = sum1 - pairHi;
    *(f32 *)((u8 *)data + 8) = diff0 + diff3;
    *(f32 *)((u8 *)data + 0xC) = diff1 - diff2;
    *(f32 *)((u8 *)data + 0x18) = diff0 - diff3;
    *(f32 *)((u8 *)data + 0x1C) = diff1 + diff2;
}

/* Radix-2 DIF FFT butterfly (the n==4 base case): `data` holds two complex
 * samples as re/im float pairs; replace them in place with their sum (first
 * pair) and difference (second pair). */
/* Radix-2 DIF FFT butterfly (n==4): replace the two complex pairs in place with sum and difference. */ void fftRadix2Butterfly(void *samples) {
    f32 im1, re1, im0, re0;
    f32 reDiff, reSum, imDiff, imSum;
    re0 = *(f32 *)((u8 *)samples + 0);
    re1 = *(f32 *)((u8 *)samples + 8);
    im0 = *(f32 *)((u8 *)samples + 4);
    im1 = *(f32 *)((u8 *)samples + 12);
    reDiff = re0 - re1;
    reSum = re0 + re1;
    imDiff = im0 - im1;
    imSum = im0 + im1;
    *(f32 *)((u8 *)samples + 8) = reDiff;
    *(f32 *)((u8 *)samples + 0) = reSum;
    *(f32 *)((u8 *)samples + 4) = imSum;
    *(f32 *)((u8 *)samples + 12) = imDiff;
}

#pragma push
#pragma processor gekko
#pragma scheduling on
#pragma opt_common_subs on
#pragma opt_lifetimes on
#pragma use_lmw_stmw off
void fftRealForwardFold(s32 length, s32 samples, s32 cosLen, s32 cosTable) {
    /* Real-FFT forward fold: pair each sample j with its mirror length-j, scale the
       pair by the cosine-table twiddle (0.5 - cos[cosLen-kk]) + i*cos[kk] and write the
       combined real/imaginary halves back into the two slots. */
    s32 j, k, kk, ks, m;
    f32 wkr, wki, xr, xi, yr, yi;
    f32 *a = (f32 *)samples;
    f32 *c = (f32 *)cosTable;
    m = length >> 1;
    ks = (cosLen * 2) / m;
    kk = 0;
    for (j = 2; j < m; j += 2) {
        k = length - j;
        kk += ks;
        wkr = 0.5f - c[cosLen - kk];
        wki = c[kk];
        xr = a[j] - a[k];
        xi = a[j + 1] + a[k + 1];
        yr = wkr * xr - wki * xi;
        yi = wkr * xi + wki * xr;
        a[j] -= yr;
        a[j + 1] -= yi;
        a[k] += yr;
        a[k + 1] -= yi;
    }
}
#pragma push
#pragma processor gekko
#pragma scheduling on
#pragma opt_common_subs on
#pragma opt_lifetimes on
#pragma use_lmw_stmw off
/* Final stage of the packed real FFT: for each pair (j, n-j) rotate the difference a[j]-a[n-j] by the twiddle (0.5 - tw[m-kk], tw[kk]) and add it back to both halves, turning the half-size transform into the full complex spectrum. */ void fftFinalCombine(s32 n, f32 *a, s32 m, f32 *w) {
    s32 j, k, kk, ks, half;
    f32 wkr, wki, xr, xi, yr, yi;
    half = n >> 1;
    ks = (m * 2) / half;
    kk = 0;
    for (j = 2; j < half; j += 2) {
        k = n - j;
        kk += ks;
        wkr = 0.5f - w[m - kk];
        wki = w[kk];
        xr = a[j] - a[k];
        xi = a[j + 1] + a[k + 1];
        yr = wkr * xr + wki * xi;
        yi = wkr * xi - wki * xr;
        a[j] -= yr;
        a[j + 1] -= yi;
        a[k] += yr;
        a[k + 1] -= yi;
    }
}
#pragma pop
void fftRealPairFold(s32 arg0, f32 *arg1, s32 arg2, f32 *arg3)
{
  f32 *tw = arg3;
  f32 *out = arg1 + 1;
  s32 i;
  s32 j = 0;
  s32 step = arg2 / arg0;
  s32 half = arg0 >> 1;
  f32 temp;
  f32 temp2;
  f32 temp3;
  for (i = 1; i < half; i++)
  {
    f32 b;
    f32 a;
    f32 e;
    f32 f;
    f32 c;
    f32 d;
    j += step;
    b = *(tw += step);
    temp3 = arg3[arg2 - j];
    temp = temp3;
    a = temp;
    e = b - a;
    f = b + a;
    c = *out;
    d = arg1[arg0 - i];
    *(out++) = ((b + a) * d) + (e * c);
    temp2 = f * c;
    arg1[arg0 - i] = temp2 - (e * d);
  }

  arg1[half] *= *arg3;
}
#pragma pop
void fn_80125664(void *outp, void *stridep, void *inp, void *quantp) {
    u8 *out = outp;
    s32 stride = (s32)stridep;
    s16 *in = inp;
    s32 *quant = quantp;
    s32 tmp[64];
    s32 *t_1;
    s32 *t_2;
    s32 i;

    t_1 = tmp;
    for (i = 0; i < 8; i++) {
        if (((in[8] | in[24] | in[16] | in[32]) | (in[48] | in[40] | in[56])) == 0) {
            s32 dc = (in[0] * quant[0]) >> 11;
            in++;
            quant++;
            t_1[0] = dc;
            t_1[8] = dc;
            t_1[16] = dc;
            t_1[24] = dc;
            t_1[32] = dc;
            t_1[40] = dc;
            t_1[48] = dc;
            t_1[56] = dc;
            t_1++;
        } else {
            s32 v0 = (in[0] * quant[0]) >> 11;
            s32 v2 = (in[16] * quant[16]) >> 11;
            s32 v4 = (in[32] * quant[32]) >> 11;
            s32 v6 = (in[48] * quant[48]) >> 11;
            s32 e0 = v0 + v4;
            s32 e1 = v0 - v4;
            s32 e2 = v2 + v6;
            s32 e3 = (((v2 - v6) * 0xB50) >> 11) - e2;
            s32 f0 = e0 + e2;
            s32 f1 = e0 - e2;
            s32 f2 = e1 + e3;
            s32 f3 = e1 - e3;
            s32 v1 = (in[8] * quant[8]) >> 11;
            s32 v3 = (in[24] * quant[24]) >> 11;
            s32 v5 = (in[40] * quant[40]) >> 11;
            s32 v7 = (in[56] * quant[56]) >> 11;
            s32 o0 = v5 - v3;
            s32 o1 = v5 + v3;
            s32 o2 = v1 - v7;
            s32 o3 = v1 + v7;
            s32 g0 = o3 + o1;
            s32 g1 = o3 - o1;
            s32 h0 = ((o0 + o2) * 0xEC8) >> 11;
            s32 h1 = h0 + ((o0 * -0x14E8) >> 11);
            s32 h2 = (g1 * 0xB50) >> 11;
            s32 h3 = ((o2 * 0x8A9) >> 11) - h0;
            h1 -= g0;
            h2 -= h1;
            h3 += h2;
            in++;
            quant++;
            t_1[0] = f0 + g0;
            t_1[56] = f0 - g0;
            t_1[8] = f2 + h1;
            t_1[48] = f2 - h1;
            t_1[16] = f3 + h2;
            t_1[40] = f3 - h2;
            t_1[32] = f1 + h3;
            t_1[24] = f1 - h3;
            t_1++;
        }
    }
    t_2 = tmp;
    for (i = 0; i < 8; i++) {
        s32 r28 = (((t_2[2] - t_2[6]) * 0xB50) >> 11);
        s32 r27 = t_2[2] + t_2[6];
        s32 r30 = t_2[5] - t_2[3];
        s32 r25 = t_2[5] + t_2[3];
        s32 r6 = t_2[1] - t_2[7];
        s32 r24 = t_2[1] + t_2[7];
        s32 r26 = t_2[0] + t_2[4];
        s32 r25b = t_2[0] - t_2[4];
        s32 r29 = r24 + r25;
        s32 r11 = r26 + r27;
        s32 r7 = ((r30 + r6) * 0xEC8) >> 11;
        s32 r24b;
        s32 r9;
        s32 r0;
        s32 r25c;
        s32 r26b;
        s32 r24c;
        r28 -= r27;
        r24b = r25b + r28;
        r9 = (r7 + ((r30 * -0x14E8) >> 11)) - r29;
        r0 = r26 - r27;
        r25c = r25b - r28;
        r26b = (((r24 - r25) * 0xB50) >> 11) - r9;
        r24c = (((r6 * 0x8A9) >> 11) - r7) + r26b;
        out[0] = (r11 + r29 + 0x7F) >> 8;
        out[7] = ((r11 - r29) + 0x7F) >> 8;
        out[1] = (r24b + r9 + 0x7F) >> 8;
        out[6] = ((r24b - r9) + 0x7F) >> 8;
        out[2] = (r25c + r26b + 0x7F) >> 8;
        out[5] = ((r25c - r26b) + 0x7F) >> 8;
        out[4] = (r0 + r24c + 0x7F) >> 8;
        out[3] = ((r0 - r24c) + 0x7F) >> 8;
        t_2 += 8;
        out += stride;
    }
}

#pragma push
#pragma use_lmw_stmw on
void fn_80125960(void *arg0, s32 arg1, void *arg2, void *arg3) {
    s32 sp8[64];
    s32 *var_r12;
    s32 *var_r4;
    s16 temp_r0;
    s16 temp_r10;
    s16 temp_r23;
    s16 temp_r25;
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r7;
    s16 temp_r8;
    s16 temp_r9;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r10_2;
    s32 temp_r10_3;
    s32 temp_r10_4;
    s32 temp_r10_5;
    s32 temp_r10_6;
    s32 temp_r11;
s32 __repair_phase_temp_r11;
    s32 temp_r11_2;
    s32 temp_r11_3;
    
    s32 temp_r11_5;
    s32 temp_r12;
    s32 temp_r12_2;
    s32 temp_r12_3;
    s32 temp_r12_4;
    s32 temp_r12_5;
    s32 temp_r23_2;
    s32 temp_r23_3;
    s32 temp_r23_4;
    s32 temp_r23_5;
    s32 temp_r23_6;
    s32 temp_r23_7;
    s32 temp_r23_8;
    s32 temp_r23_9;
    s32 temp_r23_10;
    s32 temp_r23_11;
    s32 temp_r24;
s32 __repair_phase_temp_r24;
    s32 temp_r24_2;
    s32 temp_r24_3;
    s32 temp_r24_4;
    s32 temp_r24_5;
    s32 temp_r24_6;
    s32 temp_r24_7;
    s32 temp_r24_8;
    s32 temp_r25_2;
    s32 temp_r25_3;
    s32 temp_r25_4;
    s32 temp_r25_5;
    s32 temp_r25_6;
    s32 temp_r26;
    s32 temp_r26_2;
    s32 temp_r26_3;
    s32 temp_r27;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r7_4;
    s32 temp_r7_5;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_4;
    s32 temp_r8_5;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 temp_r9_4;
    s32 temp_r9_5;
    s32 temp_r9_6;
    s32 temp_r9_7;
    s32 temp_r9_8;
    s32 var_ctr;
    s32 var_ctr_2;
    u32 temp_r11_6;
    u8 *var_r31;
    u8 *var_r3;
    s16 *var_r5;
    s32 *var_r6;
    var_r3 = (u8 *)arg0;
    var_r5 = (s16 *)arg2;
    var_r6 = (s32 *)arg3;
    var_r31 = var_r3 + arg1;
    temp_r30 = arg1 * 2;
    var_r12 = sp8;
    for (var_ctr = 0; var_ctr < 8; var_ctr++) {
        temp_r7 = var_r5[8];
        temp_r8 = var_r5[24];
        temp_r23 = var_r5[16];
        temp_r0 = var_r5[32];
        temp_r24 = temp_r8 | temp_r7;
        temp_r4 = var_r5[48];
        temp_r9 = var_r5[40];
        temp_r11 = temp_r0 | temp_r23;
        temp_r10 = var_r5[56];
        temp_r24 = temp_r4 | temp_r24;
        temp_r11 = temp_r9 | temp_r11;
        temp_r24 = temp_r10 | temp_r24;
        if ((temp_r24 | temp_r11) == 0) {
            temp_r4_2 = var_r5[0];
            var_r5++;
            temp_r0_2 = var_r6[0];
            temp_r0_3 = (s32)(temp_r4_2 * temp_r0_2) >> 11;
            var_r6++;
            var_r12[0] = temp_r0_3;
            var_r12[8] = temp_r0_3;
            var_r12[16] = temp_r0_3;
            var_r12[24] = temp_r0_3;
            var_r12[32] = temp_r0_3;
            var_r12[40] = temp_r0_3;
            var_r12[48] = temp_r0_3;
            var_r12[56] = temp_r0_3;
            var_r12++;
        } else {
            s32 temp_r10_2;
            temp_r25 = var_r5[0];
            var_r5++;
            temp_r25_2 = var_r6[32];
            temp_r26 = var_r6[8];
            temp_r27 = var_r6[24];
            __repair_phase_temp_r11 = var_r6[48];
            temp_r28 = var_r6[40];
            __repair_phase_temp_r24 = temp_r23 * var_r6[16];
            temp_r23_2 = temp_r25 * var_r6[0] >> 11;
            temp_r29 = var_r6[56];
            var_r6++;
            temp_r24_2 = __repair_phase_temp_r24 >> 11;
            temp_r25_3 = temp_r0 * temp_r25_2 >> 11;
            temp_r11_2 = temp_r23_2 + temp_r25_3;
            temp_r23_3 = temp_r23_2 - temp_r25_3;
            temp_r0_4 = temp_r4 * __repair_phase_temp_r11 >> 11;
            temp_r25_4 = temp_r24_2 + temp_r0_4;
            temp_r0_5 = temp_r11_2 + temp_r25_4;
            temp_r11_3 = temp_r11_2 - temp_r25_4;
            temp_r24_3 = ((temp_r24_2 - temp_r0_4) * 0xB50 >> 11) - temp_r25_4;
            temp_r4_3 = temp_r23_3 + temp_r24_3;
            temp_r7_2 = temp_r23_3 - temp_r24_3;
            temp_r23_4 = temp_r7 * temp_r26 >> 11;
            temp_r9_2 = temp_r8 * temp_r27 >> 11;
            temp_r24_4 = temp_r9 * temp_r28 >> 11;
            temp_r25_5 = temp_r24_4 - temp_r9_2;
            temp_r24_5 = temp_r24_4 + temp_r9_2;
            temp_r9_3 = temp_r10 * temp_r29 >> 11;
            temp_r8_2 = temp_r23_4 - temp_r9_3;
            temp_r10_2 = temp_r23_4 + temp_r9_3;
            temp_r23_5 = (temp_r23_4 + temp_r9_3) + temp_r24_5;
            var_r12[0] = temp_r0_5 + temp_r23_5;
            temp_r24_6 = (temp_r25_5 + temp_r8_2) * 0xEC8 >> 11;
            var_r12[56] = temp_r0_5 - temp_r23_5;
            temp_r23_6 = temp_r24_6 + (temp_r25_5 * -0x14E8 >> 11) - temp_r23_5;
            var_r12[8] = temp_r4_3 + temp_r23_6;
            var_r12[48] = temp_r4_3 - temp_r23_6;
            temp_r9_4 = ((temp_r10_2 - temp_r24_5) * 0xB50 >> 11) - temp_r23_6;
            var_r12[16] = temp_r7_2 + temp_r9_4;
            var_r12[40] = temp_r7_2 - temp_r9_4;
            temp_r4_4 = ((temp_r8_2 * 0x8A9) >> 11) - temp_r24_6;
            temp_r4_4 += temp_r9_4;
            var_r12[32] = temp_r11_3 + temp_r4_4;
            var_r12[24] = temp_r11_3 - temp_r4_4;
            var_r12++;
        }
    }
    var_r4 = sp8;
    for (var_ctr_2 = 0; var_ctr_2 < 8; var_ctr_2++) {
        temp_r9_5 = M2C_FIELD(var_r4, s32 *, 0x18);
        temp_r11 = M2C_FIELD(var_r4, s32 *, 8);
        temp_r5 = M2C_FIELD(var_r4, s32 *, 0xC);
        temp_r7_3 = M2C_FIELD(var_r4, s32 *, 0x14);
        temp_r12 = M2C_FIELD(var_r4, s32 *, 0x1C);
        temp_r23_7 = M2C_FIELD(var_r4, s32 *, 4);
        temp_r0_6 = temp_r7_3 - temp_r5;
        temp_r26_2 = temp_r7_3 + temp_r5;
        temp_r8_3 = M2C_FIELD(var_r4, s32 *, 0x10);
        temp_r5_2 = temp_r23_7 - temp_r12;
        temp_r10_3 = M2C_FIELD(var_r4, s32 *, 0);
        temp_r24_7 = temp_r11 + temp_r9_5;
        temp_r12_2 = temp_r23_7 + temp_r12;
        temp_r23_8 = temp_r10_3 + temp_r8_3;
        temp_r25_6 = ((temp_r11 - temp_r9_5) * 0xB50 >> 11) - temp_r24_7;
        temp_r11_5 = temp_r10_3 - temp_r8_3;
        temp_r7_4 = temp_r23_8 + temp_r24_7;
        temp_r26_3 = temp_r12_2 + temp_r26_2;
        temp_r6 = (temp_r0_6 + temp_r5_2) * 0xEC8 >> 11;
        temp_r12_3 = temp_r11_5 + temp_r25_6;
        temp_r0_7 = temp_r11_5 - temp_r25_6;
        temp_r8_4 = temp_r7_4 + temp_r26_3 + 0x7F;
        temp_r11_6 = (temp_r7_4 - temp_r26_3) + 0x7F;
        temp_r7_5 = (temp_r12_2 - temp_r26_2) * 0xB50;
        temp_r23_9 = temp_r23_8 - temp_r24_7;
        temp_r9_6 = temp_r6 + (temp_r0_6 * -0x14E8 >> 11);
        var_r4 += 8;
        temp_r10_4 = temp_r9_6 - temp_r26_3;
        temp_r24_8 = (temp_r7_5 >> 11) - temp_r10_4;
        temp_r8_5 = ((temp_r5_2 * 0x8A9 >> 11) - temp_r6) + temp_r24_8;
        temp_r12_4 = ((u8)((temp_r12_3 + temp_r10_4 + 0x7F) >> 8) & ~0xFF0000) | (((temp_r8_4 >> 8) << 16) & 0xFF0000);
        temp_r12_5 = temp_r12_4 | (temp_r12_4 << 8);
        temp_r23_10 = ((((temp_r12_3 - temp_r10_4) + 0x7F) << 8) & 0xFF0000 & ~0xFF) | ((temp_r11_6 >> 8) & 0xFF);
        temp_r9_7 = ((u8)((temp_r23_9 - temp_r8_5 + 0x7F) >> 8) & ~0xFF0000) | ((((temp_r0_7 + temp_r24_8 + 0x7F) >> 8) << 16) & 0xFF0000);
        M2C_FIELD(var_r3, s32 *, 0) = temp_r12_5;
        temp_r9_8 = temp_r9_7 | (temp_r9_7 << 8);
        temp_r10_2 = (((temp_r0_7 - temp_r24_8 + 0x7F) >> 8) & 0xFF); temp_r10_5 = (((temp_r23_9 + temp_r8_5 + 0x7F) << 8) & 0xFF0000 & ~0xFF) | temp_r10_2;
        M2C_FIELD(var_r3, s32 *, 4) = temp_r9_8;
        temp_r23_11 = temp_r23_10 | (temp_r23_10 << 8);
        temp_r10_6 = temp_r10_5 | (temp_r10_5 << 8);
        M2C_FIELD(var_r3, s32 *, 8) = temp_r10_6;
        M2C_FIELD(var_r3, s32 *, 0xC) = temp_r23_11;
        var_r3 += temp_r30;
        M2C_FIELD(var_r31, s32 *, 0) = temp_r12_5;
        M2C_FIELD(var_r31, s32 *, 4) = temp_r9_8;
        M2C_FIELD(var_r31, s32 *, 8) = temp_r10_6;
        M2C_FIELD(var_r31, s32 *, 0xC) = temp_r23_11;
        var_r31 += temp_r30;
    }
}
#pragma pop

extern void fn_80125664(void *p0, void *p1, void *p2, void *p3);
/* Run the inverse DCT (fn_80125664) on the coefficients into dst, selecting a
 * 256-byte quantization table from lbl_802F6A40 by index. */
/* Dequantized 8x8 inverse-DCT of `coefficients` into `pixels` (rows `rowStride` bytes apart), using quant table `tableIndex` (0x100-byte slice of the table bank at lbl_802F6A40). */ void runIdct8x8WithQuantTable(void *pixels, void *rowStride, void *coefficients, s32 tableIndex) {
    fn_80125664(pixels, rowStride, coefficients, (u8 *)&lbl_802F6A40 + (tableIndex << 8));
}

extern void fn_80125960(void *p0, s32 p1, void *p2, void *p3);
/* IDCT block decode: dequantize the 8x8 coefficients in `coeffs` with the
   quantization table indexed by `quantTable` (each 0x100-byte slice of
   lbl_802F6A40 is one table) and write rows `stride` bytes apart to `dst`. */
/* Tail-calls the IDCT block decoder (fn_80125960) with the quantization table selected by index from lbl_802F6A40 (0x100-byte slices). */ void decodeIdctBlock(void *dst, void *stride, void *coeffs, s32 quantTable) {
    fn_80125960(dst, (s32)stride, coeffs, (u8 *)&lbl_802F6A40 + (quantTable << 8));
}

extern u8 lbl_802F7A40[];
void fn_80125CC8(void *arg0, s32 arg1, void *arg2, s32 arg3, void *arg4, s32 arg5)
{
  s32 sp8[64];
  u8 *var_r6;
  u8 *var_r6_2;
  s16 temp_r0;
  s16 temp_r10;
  s16 temp_r11;
  s16 temp_r12;
  s32 temp_r22;
  s16 temp_r26;
  s32 temp_r0_4;
  s16 temp_r30;
  s16 temp_r31;
  s32 temp_r0_10;
  s32 temp_r0_2;
  s32 temp_r0_3;
  s32 temp_r0_5;
  s32 temp_r0_6;
  s32 temp_r0_7;
  s32 temp_r0_9;
  s32 temp_r10_10;
  s32 temp_r10_2;
  s32 temp_r10_4;
  s32 temp_r10_5;
  s32 temp_r10_6;
  s32 temp_r10_7;
  s32 temp_r10_8;
  s32 temp_r10_9;
  s32 temp_r11_2;
  s32 temp_r11_3;
  s32 temp_r11_4;
  s32 temp_r12_2;
  s32 temp_r12_3;
  s32 temp_r20;
  s32 temp_r20_2;
  s32 temp_r20_3;
  s32 temp_r20_4;
  s32 temp_r20_5;
  s32 temp_r20_6;
  s32 temp_r21;
  s32 temp_r21_2;
  s32 temp_r22_2;
  s32 temp_r22_3;
  s32 temp_r23;
  s32 temp_r23_2;
  s32 temp_r23_3;
  int temp_r24;
  s32 temp_r24_2;
  s32 temp_r24_3;
  s32 temp_r25;
  s32 temp_r25_2;
  s32 temp_r25_3;
  s32 temp_r25_4;
  s32 temp_r26_2;
  s32 temp_r26_3;
  s32 temp_r26_4;
  s32 temp_r26_5;
  s32 temp_r27;
  s32 temp_r27_2;
  s32 temp_r28;
  s32 temp_r28_2;
  s32 temp_r28_3;
  s32 temp_r29;
  s32 temp_r29_2;
  s32 temp_r29_3;
  s32 temp_r30_2;
  s32 temp_r30_3;
  s32 temp_r31_2;
  s32 temp_r31_3;
  s32 temp_r31_4;
  s32 temp_r5;
  s32 temp_r5_2;
  s32 temp_r9;
  s32 temp_r9_2;
  s32 var_ctr;
  s32 var_ctr_2;
  u8 temp_r5_3;
  s32 t0;
  s32 t40;
  register u8 *var_r3;
  register u8 *var_r5;
  register u8 *var_r7;
  register u8 *var_r9;
  s16 temp;
  var_r3 = arg0;
  var_r5 = arg2;
  var_r7 = arg4;
  var_r9 = lbl_802F7A40 + (arg3 << 8);
  var_r6 = (u8 *) (&sp8);
  for (var_ctr = 0; var_ctr < 8; var_ctr++)
  {
    temp = *((s16 *) (var_r5 + 0x50));
    temp_r12 = temp;
    temp_r11 = *((s16 *) (var_r5 + 0x40));
    temp_r10 = *((s16 *) (var_r5 + 0x30));
    temp_r30 = *((s16 *) (var_r5 + 0x70));
    temp_r0 = *((s16 *) (var_r5 + 0x10));
    temp_r26 = *((s16 *) (var_r5 + 0x20));
    if (((temp_r30 | ((temp_r31 = *((s16 *) (var_r5 + 0x60))) | temp_r12)) | ((temp_r11 | temp_r10) | (temp_r0 | temp_r26))) == 0)
    {
      temp_r10_2 = *((s16 *) var_r5);
      var_r5 += 2;
      temp_r0_2 = *((s32 *) var_r9);
      var_r9 += 4;
      temp_r0_3 = ((s32) (temp_r10_2 * temp_r0_2)) >> 0xB;
      *((s32 *) (var_r6 + 0)) = temp_r0_3;
      *((s32 *) (var_r6 + 0x20)) = temp_r0_3;
      *((s32 *) (var_r6 + 0x40)) = temp_r0_3;
      *((s32 *) (var_r6 + 0x60)) = temp_r0_3;
      *((s32 *) (var_r6 + 0x80)) = temp_r0_3;
      *((s32 *) (var_r6 + 0xA0)) = temp_r0_3;
      *((s32 *) (var_r6 + 0xC0)) = temp_r0_3;
      *((s32 *) (var_r6 + 0xE0)) = temp_r0_3;
      var_r6 += 4;
    }
    else
    {
      temp_r22 = *((s16 *) var_r5);
      var_r5 += 2;
      t0 = *((s32 *) (var_r9 + 0));
      t40 = *((s32 *) (var_r9 + 0x40));
      temp_r25 = *((s32 *) (var_r9 + 0x80));
      temp_r24 = *((s32 *) (var_r9 + 0xC0));
      temp_r20 = *((s32 *) (var_r9 + 0x20));
      temp_r23 = *((s32 *) (var_r9 + 0x60));
      temp_r22_2 = *((s32 *) (var_r9 + 0xA0));
      temp_r21 = *((s32 *) (var_r9 + 0xE0));
      temp_r26_2 = temp_r26 * t40;
      temp_r29 = ((s32) (temp_r22 * t0)) >> 0xB;
      var_r9 += 4;
      temp_r26_2 = temp_r26_2 >> 0xB;
      temp_r28 = ((s32) (temp_r11 * temp_r25)) >> 0xB;
      temp_r27 = temp_r29 + temp_r28;
      temp_r26_3 = temp_r29 - temp_r28;
      temp_r31_2 = ((s32) (temp_r31 * temp_r24)) >> 0xB;
      temp_r24_2 = temp_r26_2 + temp_r31_2;
      temp_r29_2 = temp_r27 + temp_r24_2;
      temp_r31_3 = temp_r27 - temp_r24_2;
      temp_r25_2 = (((s32) ((temp_r26_2 - temp_r31_2) * 0xB50)) >> 0xB) - temp_r24_2;
      temp_r11_3 = temp_r26_3 + temp_r25_2;
      temp_r28_2 = temp_r26_3 - temp_r25_2;
      temp_r0_4 = ((s32) (temp_r0 * temp_r20)) >> 0xB;
      temp_r20_2 = ((s32) (temp_r12 * temp_r22_2)) >> 0xB;
      temp_r12_2 = temp_r20_2 - (((s32) (temp_r10 * temp_r23)) >> 0xB);
      temp_r23_2 = temp_r20_2 + (((s32) (temp_r10 * temp_r23)) >> 0xB);
      temp_r10_4 = ((s32) (temp_r30 * temp_r21)) >> 0xB;
      temp_r30_2 = temp_r0_4 - temp_r10_4;
      temp_r0_5 = temp_r0_4 + temp_r10_4;
      temp_r10_5 = temp_r0_5 + temp_r23_2;
      *((s32 *) (var_r6 + 0)) = temp_r29_2 + temp_r10_5;
      *((s32 *) (var_r6 + 0xE0)) = temp_r29_2 - temp_r10_5;
      temp_r20_3 = ((s32) ((temp_r12_2 + temp_r30_2) * 0xEC8)) >> 0xB;
      temp_r20_4 = (temp_r20_3 + (((s32) (temp_r12_2 * (-0x14E8))) >> 0xB)) - temp_r10_5;
      temp_r10_6 = (((s32) ((temp_r0_5 - temp_r23_2) * 0xB50)) >> 0xB) - temp_r20_4;
      *((s32 *) (var_r6 + 0x20)) = temp_r11_3 + temp_r20_4;
      *((s32 *) (var_r6 + 0xC0)) = temp_r11_3 - temp_r20_4;
      temp_r5_2 = (((((s32) (temp_r30_2 * 0x8A9)) & 0xFFu) >> 0xB) - temp_r20_3); temp_r0_6 = temp_r5_2 + temp_r10_6;
      *((s32 *) (var_r6 + 0x40)) = temp_r28_2 + temp_r10_6;
      *((s32 *) (var_r6 + 0xA0)) = temp_r28_2 - temp_r10_6;
      *((s32 *) (var_r6 + 0x80)) = temp_r31_3 + temp_r0_6;
      *((s32 *) (var_r6 + 0x60)) = temp_r31_3 - temp_r0_6;
      var_r6 += 4;
    }
  }

  var_r6_2 = (u8 *) (&sp8);
  for (var_ctr_2 = 0; var_ctr_2 < 8; var_ctr_2++)
  {
    temp_r22_3 = *((s32 *) (var_r6_2 + 8));
    temp_r21_2 = *((s32 *) (var_r6_2 + 0x18));
    temp_r10_7 = *((s32 *) (var_r6_2 + 0x14));
    temp_r0_7 = *((s32 *) (var_r6_2 + 0xC));
    temp_r9 = *((s32 *) (var_r6_2 + 4));
    temp_r5 = *((s32 *) (var_r6_2 + 0x1C));
    temp_r12_3 = temp_r10_7 - temp_r0_7;
    temp_r23_3 = temp_r10_7 + temp_r0_7;
    temp_r25_3 = *((s32 *) (var_r6_2 + 0));
    temp_r10_8 = *((s32 *) (var_r6_2 + 0x10));
    temp_r30_3 = temp_r9 - temp_r5;
    temp_r0_4 = temp_r9 + temp_r5;
    temp_r24_3 = temp_r22_3 + temp_r21_2;
    temp_r27_2 = temp_r25_3 + temp_r10_8;
    temp_r26_4 = temp_r25_3 - temp_r10_8;
    temp_r25_4 = (((s32) ((temp_r22_3 - temp_r21_2) * 0xB50)) >> 0xB) - temp_r24_3;
    temp_r10_9 = temp_r0_4 + temp_r23_3;
    temp_r29_3 = temp_r27_2 + temp_r24_3;
    temp_r11_4 = temp_r26_4 + temp_r25_4;
    temp_r28_3 = temp_r26_4 - temp_r25_4;
    temp_r0_9 = (temp_r29_3 - temp_r10_9) + 0x7F;
    temp_r26_5 = ((s32) ((temp_r0_4 - temp_r23_3) * 0xB50)) >> 0xB;
    temp_r31_4 = temp_r27_2 - temp_r24_3;
    temp_r5_2 = temp_r30_3 * 0x8A9;
    temp_r20_5 = ((s32) ((temp_r12_3 + temp_r30_3) * 0xEC8)) >> 0xB;
    temp_r9_2 = (temp_r29_3 + temp_r10_9) + 0x7F;
    var_r6_2 += 0x20;
    *((s8 *) (var_r3 + 0)) = (s8) ((*((u8 *) (var_r7 + 0))) + (temp_r9_2 >> 8));
    temp_r20_6 = (temp_r20_5 + (((s32) (temp_r12_3 * (-0x14E8))) >> 0xB)) - temp_r10_9;
    temp_r10_10 = temp_r26_5 - temp_r20_6;
    *((s8 *) (var_r3 + 7)) = (s8) ((*((u8 *) (var_r7 + 7))) + (temp_r0_9 >> 8));
    temp_r0_10 = ((temp_r5_2 >> 0xB) - temp_r20_5) + temp_r10_10;
    *((s8 *) (var_r3 + 1)) = (s8) ((*((u8 *) (var_r7 + 1))) + (((s32) ((temp_r11_4 + temp_r20_6) + 0x7F)) >> 8));
    *((s8 *) (var_r3 + 6)) = (s8) ((*((u8 *) (var_r7 + 6))) + (((s32) ((temp_r11_4 - temp_r20_6) + 0x7F)) >> 8));
    *((s8 *) (var_r3 + 2)) = (s8) ((*((u8 *) (var_r7 + 2))) + (((s32) ((temp_r28_3 + temp_r10_10) + 0x7F)) >> 8));
    *((s8 *) (var_r3 + 5)) = (s8) ((*((u8 *) (var_r7 + 5))) + (((s32) ((temp_r28_3 - temp_r10_10) + 0x7F)) >> 8));
    *((s8 *) (var_r3 + 3)) = (s8) ((*((u8 *) (var_r7 + 3))) + (((s32) ((temp_r31_4 - temp_r0_10) + 0x7F)) >> 8));
    temp_r5_3 = *((u8 *) (var_r7 + 4));
    var_r7 += arg5;
    *((s8 *) (var_r3 + 4)) = (s8) (temp_r5_3 + (((s32) ((temp_r31_4 + temp_r0_10) + 0x7F)) >> 8));
    var_r3 += arg1;
  }

}

void fn_80126018(void *arg0, BitReader8011 *arg1) {
    s16 coef[64] = {0};
    u8 pad[0x44];
    u8 huff[6];
    u32 count = arg1->count;
    u32 *next = arg1->next;
    u32 value = arg1->value;
    s32 bits, lv, n;
    u32 bit, top, mask, hmask;
    u8 *outp = huff, *p, *end;
    u32 sym, w, r22, sg, cv, bb;

#define RDBIT(b) do { if (count == 0) { b = *next++; count = 31; value = b >> 1; } else { b = value; value >>= 1; count--; } } while (0)
#define RDCOEF(off) do { \
    if (count == 0) { \
        w = *next++; \
        if (!(w & 1)) { sg = 0; r22 = w >> 1; count = 0x1F - n; value = w >> (n + 1); } \
        else { sg = 1; value = w >> 1; count = 0x1F; } \
    } else { \
        if (!(value & 1)) { \
            count--; \
            if (count < (u32)n) { w = *next++; r22 = (value >> 1) | (w << count); value = w >> (n - count); count = (count + 0x20) - n; } \
            else { r22 = value >> 1; value = value >> (n + 1); count -= n; } \
            sg = 0; \
        } else { value >>= 1; sg = 1; } \
    } \
    if (sg) { *--outp = (u8)(((sym + (off)) * 4) + 3); } \
    else { cv = bit | (r22 & mask); if (r22 & top) cv = (u32)-(s32)cv; coef[sym + (off)] = (s16)cv; } \
} while (0)
#define RDSIGN(off) do { \
    RDBIT(bb); \
    if (bb & 1) { *--outp = (u8)(((sym + (off)) * 4) + 3); } \
    else { RDBIT(bb); coef[sym + (off)] = (s16)(-(bb & 1) | 1); } \
} while (0)

    if (count < 4) {
        w = *next++;
        bits = (s32)((value | (w << count)) & 0xF);
        value = w >> (4 - count);
        count += 28;
    } else {
        bits = (s32)(value & 0xF);
        value >>= 4;
        count -= 4;
    }

    outp[0] = 0x10; outp[1] = 0x60; outp[2] = 0xB0;
    outp[3] = 0x07; outp[4] = 0x0B; outp[5] = 0x0F;

    end = outp + 6;
    lv = bits - 1;
    n = bits;
    bit = 1U << lv;

    if (bits > 1) {
      do {
        top = 1U << (n - 1);
        mask = top - 1;
        hmask = 0xFFFFFFFFU >> (32 - n);
        p = outp;
        while (p < end) {
          u32 h = *p;
          if (h == 0) { p++; continue; }
          RDBIT(bb);
          if (!(bb & 1)) { p++; continue; }
          switch (h & 3) {
          case 0:
            sym = h >> 2;
            *p = (u8)(((sym + 4) * 4) + 1);
            RDCOEF(0); RDCOEF(1); RDCOEF(2); RDCOEF(3);
            p++;
            break;
          case 1:
            sym = h >> 2;
            *p = (u8)((sym * 4) + 2);
            end[0] = (u8)(((sym + 4) * 4) + 2);
            end[1] = (u8)(((sym + 8) * 4) + 2);
            end[2] = (u8)(((sym + 0xC) * 4) + 2);
            end += 3;
            p++;
            break;
          case 2:
            *p = 0;
            sym = h >> 2;
            p++;
            RDCOEF(0); RDCOEF(1); RDCOEF(2); RDCOEF(3);
            break;
          case 3:
            sym = h >> 2;
            if (count < (u32)n) {
                w = *next++;
                r22 = hmask & (value | (w << count));
                value = w >> (n - count);
                count = (count + 0x20) - n;
            } else {
                r22 = hmask & value;
                value >>= n;
                count -= n;
            }
            cv = bit | (r22 & mask);
            if (r22 & top) cv = (u32)-(s32)cv;
            *p = 0;
            coef[(sym >> 1) & 0x7FFFFFFE] = (s16)cv;
            p++;
            break;
          }
        }
        bit >>= 1;
        n--;
        lv--;
      } while (lv != 0);
    }

    if (bits != 0) {
        p = outp;
        while (p < end) {
          u32 h = *p;
          if (h == 0) { p++; continue; }
          RDBIT(bb);
          if (!(bb & 1)) { p++; continue; }
          switch (h & 3) {
          case 0:
            sym = h >> 2;
            *p = (u8)(((sym + 4) * 4) + 1);
            RDSIGN(0); RDSIGN(1); RDSIGN(2); RDSIGN(3);
            p++;
            break;
          case 1:
            sym = h >> 2;
            *p = (u8)((sym * 4) + 2);
            end[0] = (u8)(((sym + 4) * 4) + 2);
            end[1] = (u8)(((sym + 8) * 4) + 2);
            end[2] = (u8)(((sym + 0xC) * 4) + 2);
            end += 3;
            p++;
            break;
          case 2:
            *p = 0;
            sym = h >> 2;
            p++;
            RDSIGN(0); RDSIGN(1); RDSIGN(2); RDSIGN(3);
            break;
          case 3:
            sym = h >> 2;
            RDBIT(bb);
            *p = 0;
            coef[(sym >> 1) & 0x7FFFFFFE] = (s16)(-(bb & 1) | 1);
            p++;
            break;
          }
        }
    }

    arg1->next = next;
    arg1->value = value;
    arg1->count = count;
    *(s16 *)((u8 *)arg0 + 0x2) = coef[1];
    *(s32 *)((u8 *)arg0 + 0x4) = *(s32 *)&coef[4];
    *(s32 *)((u8 *)arg0 + 0x8) = *(s32 *)&coef[8];
    *(s32 *)((u8 *)arg0 + 0xC) = *(s32 *)&coef[12];
    *(s32 *)((u8 *)arg0 + 0x10) = *(s32 *)&coef[2];
    *(s32 *)((u8 *)arg0 + 0x14) = *(s32 *)&coef[6];
    *(s32 *)((u8 *)arg0 + 0x18) = *(s32 *)&coef[10];
    *(s32 *)((u8 *)arg0 + 0x1C) = *(s32 *)&coef[14];
    *(s32 *)((u8 *)arg0 + 0x20) = *(s32 *)&coef[24];
    *(s32 *)((u8 *)arg0 + 0x24) = *(s32 *)&coef[44];
    *(s32 *)((u8 *)arg0 + 0x28) = *(s32 *)&coef[16];
    *(s32 *)((u8 *)arg0 + 0x2C) = *(s32 *)&coef[20];
    *(s32 *)((u8 *)arg0 + 0x30) = *(s32 *)&coef[26];
    *(s32 *)((u8 *)arg0 + 0x34) = *(s32 *)&coef[46];
    *(s32 *)((u8 *)arg0 + 0x38) = *(s32 *)&coef[18];
    *(s32 *)((u8 *)arg0 + 0x3C) = *(s32 *)&coef[22];
    *(s32 *)((u8 *)arg0 + 0x40) = *(s32 *)&coef[28];
    *(s32 *)((u8 *)arg0 + 0x44) = *(s32 *)&coef[32];
    *(s32 *)((u8 *)arg0 + 0x48) = *(s32 *)&coef[48];
    *(s32 *)((u8 *)arg0 + 0x4C) = *(s32 *)&coef[52];
    *(s32 *)((u8 *)arg0 + 0x50) = *(s32 *)&coef[30];
    *(s32 *)((u8 *)arg0 + 0x54) = *(s32 *)&coef[34];
    *(s32 *)((u8 *)arg0 + 0x58) = *(s32 *)&coef[50];
    *(s32 *)((u8 *)arg0 + 0x5C) = *(s32 *)&coef[54];
    *(s32 *)((u8 *)arg0 + 0x60) = *(s32 *)&coef[36];
    *(s32 *)((u8 *)arg0 + 0x64) = *(s32 *)&coef[40];
    *(s32 *)((u8 *)arg0 + 0x68) = *(s32 *)&coef[56];
    *(s32 *)((u8 *)arg0 + 0x6C) = *(s32 *)&coef[60];
    *(s32 *)((u8 *)arg0 + 0x70) = *(s32 *)&coef[38];
    *(s32 *)((u8 *)arg0 + 0x74) = *(s32 *)&coef[42];
    *(s32 *)((u8 *)arg0 + 0x78) = *(s32 *)&coef[58];
    *(s32 *)((u8 *)arg0 + 0x7C) = *(s32 *)&coef[62];
}

/* RB8011(out): pull one bit off the BitReader8011 stream into (out). */
#define RB8011(out) do { \
    if (var_r27 == 0) { \
        (out) = *(const u32 *)var_r29; \
        var_r27 = 0x1F; \
        var_r29 += 4; \
        var_r28 = (out) >> 1U; \
    } else { \
        (out) = var_r28; \
        var_r28 = var_r28 >> 1U; \
        var_r27 = var_r27 - 1; \
    } \
} while (0)
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_common_subs on
#pragma opt_lifetimes on
#pragma scheduling 750
void fn_80126A10(s8 *arg0, void *arg1, u32 arg2) {
    u8 buf[0xC0];
    s32 temp_r7_2;
    s32 var_r8;
    u8 *var_r9;
    u8 *var_r10;
    u8 *var_r11_2;
    s32 var_r12;
    s32 var_r31;
    u32 var_r30;
    const u8 *var_r29;
    u32 var_r28;
    u32 var_r27;
    u32 temp_r26;
    u8 *var_r26;
    u8 temp_r25;
    u32 var_r24;
    u32 var_r11;
    u32 temp_r7, temp_shift;
    s32 var_ctr;

    var_r30 = 0;
    var_r27 = ((BitReader8011 *)arg1)->count;
    var_r29 = (const u8 *)((BitReader8011 *)arg1)->next;
    var_r28 = ((BitReader8011 *)arg1)->value;
    if (var_r27 < 3U) {
        temp_r7 = *(const u32 *)var_r29;
        temp_shift = 3 - var_r27;
        var_r29 += 4;
        var_r24 = (var_r28 | (temp_r7 << var_r27)) & 7;
        var_r28 = temp_r7 >> temp_shift;
        var_r27 += 0x1D;
    } else {
        var_r24 = var_r28 & 7;
        var_r28 = var_r28 >> 3U;
        var_r27 = var_r27 - 3;
    }
    var_r9 = &buf[0x84];
    buf[0x84] = 0x10;
    buf[0x85] = 0x60;
    buf[0x86] = 0xb0;
    buf[0x87] = 2;
    var_r12 = 1 << var_r24;
    var_r10 = var_r9 + 4;
    var_r8 = var_r24 + 1;
    var_r31 = 0;
    while (var_r8 != 0) {
        temp_r7_2 = -var_r12;
        var_r26 = buf;
        for (var_ctr = 0; var_ctr < var_r31; var_ctr++) {
            RB8011(var_r11);
            if (var_r11 & 1) {
                temp_r25 = *var_r26;
                arg0[temp_r25] += (arg0[temp_r25] < 0) ? temp_r7_2 : var_r12;
                if (var_r30++ == arg2) goto done;
            }
            var_r26 += 1;
        }
        var_r11_2 = var_r9;
        while (var_r11_2 < var_r10) {
            temp_r26 = *var_r11_2;
            if ((s32)temp_r26 != 0) {
                RB8011(var_r24);
                if (var_r24 & 1) {
                    switch (temp_r26 & 3) {
                    case 0:
                        temp_r26 >>= 2U;
                        *var_r11_2 = ((temp_r26 + 4) * 4) + 1;
                        goto block_29;
                    case 1:
                        temp_r26 >>= 2U;
                        *var_r11_2 = (temp_r26 * 4) + 2;
                        *(var_r10 + 0) = ((temp_r26 + 4) * 4) + 2;
                        *(var_r10 + 1) = ((temp_r26 + 8) * 4) + 2;
                        *(var_r10 + 2) = ((temp_r26 + 0xC) * 4) + 2;
                        var_r10 += 3;
                        continue;
                    case 2:
                        *var_r11_2 = 0;
                        temp_r26 >>= 2U;
                        var_r11_2 += 1;
                    block_29:
                        RB8011(var_r24);
                        if (var_r24 & 1) {
                            var_r9--;
                            *var_r9 = (temp_r26 * 4) + 3;
                        } else {
                            buf[var_r31] = temp_r26;
                            var_r31 += 1;
                            RB8011(var_r24);
                            arg0[temp_r26] = (var_r24 & 1) ? temp_r7_2 : var_r12;
                            if (var_r30++ == arg2) goto done;
                        }
                        RB8011(var_r24);
                        if (var_r24 & 1) {
                            var_r9--;
                            *var_r9 = ((temp_r26 + 1) * 4) + 3;
                        } else {
                            buf[var_r31] = temp_r26 + 1;
                            var_r31 += 1;
                            RB8011(var_r24);
                            arg0[temp_r26 + 1] = (var_r24 & 1) ? temp_r7_2 : var_r12;
                            if (var_r30++ == arg2) goto done;
                        }
                        RB8011(var_r24);
                        if (var_r24 & 1) {
                            var_r9--;
                            *var_r9 = ((temp_r26 + 2) * 4) + 3;
                        } else {
                            buf[var_r31] = temp_r26 + 2;
                            var_r31 += 1;
                            RB8011(var_r24);
                            arg0[temp_r26 + 2] = (var_r24 & 1) ? temp_r7_2 : var_r12;
                            if (var_r30++ == arg2) goto done;
                        }
                        RB8011(var_r24);
                        if (var_r24 & 1) {
                            var_r9--;
                            *var_r9 = ((temp_r26 + 3) * 4) + 3;
                        } else {
                            buf[var_r31] = temp_r26 + 3;
                            var_r31 += 1;
                            RB8011(var_r24);
                            arg0[temp_r26 + 3] = (var_r24 & 1) ? temp_r7_2 : var_r12;
                            if (var_r30++ != arg2) continue;
                            goto done;
                        }
                        continue;
                    case 3:
                        temp_r26 >>= 2U;
                        buf[var_r31] = temp_r26;
                        var_r31 += 1;
                        RB8011(var_r24);
                        arg0[temp_r26] = (var_r24 & 1) ? temp_r7_2 : var_r12;
                        if (var_r30++ == arg2) goto done;
                        *var_r11_2 = 0;
                        break;
                    }
                }
            }
            var_r11_2 += 1;
        }
        var_r12 = var_r12 >> 1;
        var_r8 -= 1;
    }
done:
    ((BitReader8011 *)arg1)->next = (u32 *)var_r29;
    ((BitReader8011 *)arg1)->value = var_r28;
    ((BitReader8011 *)arg1)->count = var_r27;
}
#pragma pop
extern void fn_80126A10(s8 *, void *, u32);
void addDecodedResidualBlock8x8(u8 *dstBlock, s32 dstPitch, s32 bitReader, s32 maxCoeffs, u8 *srcBlock, s32 srcPitch) {
    // Decodes one 8x8 block of signed 8-bit residuals from the bit stream at
    // `reader` (fn_80126A10, at most `maxCoeffs` coefficients) into `coeffs`,
    // then adds them to the 8x8 block at `srcBlock` and writes the result to
    // `dstBlock`; both blocks are 8 bytes per row with the given pitch.
    // The decoder fills the coefficient buffer four bytes at a time, and each
    // 4-byte run becomes a 2x2 block of the output, so the rows below read the
    // buffer back in that interleaved order.
    u32 residuals[16] = {0};
    u8 *dst = dstBlock;
    u8 *src = srcBlock;

    fn_80126A10((s8 *)residuals, (void *)bitReader, (u32)maxCoeffs);
    // output rows 0-1 <- coefficient runs 0, 1, 2, 3
    dst[0] = ((u8 *)residuals)[0] + src[0];
    dst[1] = ((u8 *)residuals)[1] + src[1];
    dst[2] = ((u8 *)residuals)[4] + src[2];
    dst[3] = ((u8 *)residuals)[5] + src[3];
    dst[4] = ((u8 *)residuals)[8] + src[4];
    dst[5] = ((u8 *)residuals)[9] + src[5];
    dst[6] = ((u8 *)residuals)[12] + src[6];
    dst[7] = ((u8 *)residuals)[13] + src[7];
    dst += dstPitch;
    src += srcPitch;
    dst[0] = ((u8 *)residuals)[2] + src[0];
    dst[1] = ((u8 *)residuals)[3] + src[1];
    dst[2] = ((u8 *)residuals)[6] + src[2];
    dst[3] = ((u8 *)residuals)[7] + src[3];
    dst[4] = ((u8 *)residuals)[10] + src[4];
    dst[5] = ((u8 *)residuals)[11] + src[5];
    dst[6] = ((u8 *)residuals)[14] + src[6];
    dst[7] = ((u8 *)residuals)[15] + src[7];
    dst += dstPitch;
    src += srcPitch;
    // output rows 2-3 <- coefficient runs 6, 11, 4, 5
    dst[0] = ((u8 *)residuals)[24] + src[0];
    dst[1] = ((u8 *)residuals)[25] + src[1];
    dst[2] = ((u8 *)residuals)[44] + src[2];
    dst[3] = ((u8 *)residuals)[45] + src[3];
    dst[4] = ((u8 *)residuals)[16] + src[4];
    dst[5] = ((u8 *)residuals)[17] + src[5];
    dst[6] = ((u8 *)residuals)[20] + src[6];
    dst[7] = ((u8 *)residuals)[21] + src[7];
    dst += dstPitch;
    src += srcPitch;
    dst[0] = ((u8 *)residuals)[26] + src[0];
    dst[1] = ((u8 *)residuals)[27] + src[1];
    dst[2] = ((u8 *)residuals)[46] + src[2];
    dst[3] = ((u8 *)residuals)[47] + src[3];
    dst[4] = ((u8 *)residuals)[18] + src[4];
    dst[5] = ((u8 *)residuals)[19] + src[5];
    dst[6] = ((u8 *)residuals)[22] + src[6];
    dst[7] = ((u8 *)residuals)[23] + src[7];
    dst += dstPitch;
    src += srcPitch;
    // output rows 4-5 <- coefficient runs 7, 8, 12, 13
    dst[0] = ((u8 *)residuals)[28] + src[0];
    dst[1] = ((u8 *)residuals)[29] + src[1];
    dst[2] = ((u8 *)residuals)[32] + src[2];
    dst[3] = ((u8 *)residuals)[33] + src[3];
    dst[4] = ((u8 *)residuals)[48] + src[4];
    dst[5] = ((u8 *)residuals)[49] + src[5];
    dst[6] = ((u8 *)residuals)[52] + src[6];
    dst[7] = ((u8 *)residuals)[53] + src[7];
    dst += dstPitch;
    src += srcPitch;
    dst[0] = ((u8 *)residuals)[30] + src[0];
    dst[1] = ((u8 *)residuals)[31] + src[1];
    dst[2] = ((u8 *)residuals)[34] + src[2];
    dst[3] = ((u8 *)residuals)[35] + src[3];
    dst[4] = ((u8 *)residuals)[50] + src[4];
    dst[5] = ((u8 *)residuals)[51] + src[5];
    dst[6] = ((u8 *)residuals)[54] + src[6];
    dst[7] = ((u8 *)residuals)[55] + src[7];
    dst += dstPitch;
    src += srcPitch;
    // output rows 6-7 <- coefficient runs 9, 10, 14, 15
    dst[0] = ((u8 *)residuals)[36] + src[0];
    dst[1] = ((u8 *)residuals)[37] + src[1];
    dst[2] = ((u8 *)residuals)[40] + src[2];
    dst[3] = ((u8 *)residuals)[41] + src[3];
    dst[4] = ((u8 *)residuals)[56] + src[4];
    dst[5] = ((u8 *)residuals)[57] + src[5];
    dst[6] = ((u8 *)residuals)[60] + src[6];
    dst[7] = ((u8 *)residuals)[61] + src[7];
    dst += dstPitch;
    src += srcPitch;
    dst[0] = ((u8 *)residuals)[38] + src[0];
    dst[1] = ((u8 *)residuals)[39] + src[1];
    dst[2] = ((u8 *)residuals)[42] + src[2];
    dst[3] = ((u8 *)residuals)[43] + src[3];
    dst[4] = ((u8 *)residuals)[58] + src[4];
    dst[5] = ((u8 *)residuals)[59] + src[5];
    dst[6] = ((u8 *)residuals)[62] + src[6];
    dst[7] = ((u8 *)residuals)[63] + src[7];
}

#pragma scheduling invalid_target
#pragma opt_propagation off
/* Invoke every callback in the selected platform-exit callback group (exitCallbackGroups[groupIndex + 1]), if the group index is valid. */ void runExitCallbackGroup(s32 groupIndex) {
    /* Invoke all callbacks in the selected callback group, if the group index is valid. */
    void *groupRecord;
    void *callbackSlot;
    s32 i;

    if (groupIndex >= -1 && groupIndex < 4) {
        groupRecord = (u8 *)exitCallbackGroups + groupIndex * 0x14 + 0x14;
    } else {
        groupRecord = 0;
    }
    if (groupRecord != 0) {
        callbackSlot = groupRecord;
        for (i = 0; i < *(s32 *)groupRecord; i++) {
            ((void (*)(void))*(void **) ((u8 *)callbackSlot + 4))();
            callbackSlot = (void *)((u32)callbackSlot + 4);
        }
    }
}

/* Return the global mode-exit request flag; mode loops poll it to break out and tear down. */ char getModeExitRequest(void) {
    extern char gModeExitRequest;
    return gModeExitRequest;
}

#pragma opt_propagation on
#pragma scheduling on
extern char gModeExitRequest;

/* Clear the global mode-exit request flag gModeExitRequest that the getter above
   reads; mode loops poll it to break out and tear down, so this resets it before
   starting a new mode. */
void clearModeExitRequest(void) {
    gModeExitRequest = 0;
}

#pragma dont_inline on
/* Periodic alarm callback: drain home-button work (HomeMenu_drainHandover), then dispatch pending background tasks (dispatchBgTasksIfDue). */ void pumpSystemTasksImpl(void* alarm) {
    /* Periodic alarm callback: drain home-button work (HomeMenu_drainHandover), then dispatch pending background tasks (dispatchBgTasksIfDue). */
    dispatchBgTasksIfDue(HomeMenu_drainHandover(alarm));
}
#pragma dont_inline reset

/* Alarm thunk: forward the alarm to pumpSystemTasksImpl. */ void PumpSystemTasks(void *alarm) {
    /* Tail-call thunk: forward the alarm to the periodic callback that drains home-button work and dispatches background tasks. */
    pumpSystemTasksImpl(alarm);
}

void serviceBackgroundTasks(OSAlarm *alarm, OSContext *ctx) {
#pragma unused(ctx)
    /* Home-button alarm: drain pending handover work, then dispatch any due background tasks. */
    dispatchBgTasksOnAlarm(HomeMenu_drainHandover(alarm));
}

/* Platform exit hook: run the registered exit callbacks for this group, then
 * log "PlatExitProcess(%d)" with the same value. */
/* Platform exit hook: run the registered exit callbacks for this group, then log "PlatExitProcess(%d)" with the same value. */ void platExitProcess(s32 exitCode) {
    runExitCallbackGroup(exitCode);
    KERNEL_PlatExitProcess(exitCode);
}
extern f64 volumeCurveExponent;
extern f64 lbl_805611A8;
extern f32 volumeCurveScale;
extern f64 powThunk(f32, f64);
extern void applyVoiceMix(void *, f32);
extern s32 clearVoicePcmRange(void *, s32, s32);
extern s32 applyVoiceSampleRange(void *, s32);
extern void decodePermutation16(s32, s32, s32, s32);
