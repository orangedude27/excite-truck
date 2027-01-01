#include <types.h>
struct E7FC { char pad[0x28]; int v28; unsigned int v30; };

/* Bits in a resource entry's flag word (struct ResEntry +0x34). */
#define RES_ENTRY_REQUESTED 1 /* ResourceGet asked to report a first request */
#define RES_ENTRY_IN_USE 2    /* a reference is held (set by ResourceGet) */
#define RES_ENTRY_ALLOCATED 4 /* LoadEntryData allocated the object for it */
#define RES_ENTRY_LOADED 8    /* the entry's data is loaded and CRC-checked */
/* Bits tested together when two entries share a name (checkResEntryNameClash). */
#define RES_ENTRY_NAME_PRIMARY   0x20 /* set on the entry found first for a name */
#define RES_ENTRY_NAME_DUPLICATE 0x10 /* set on a later entry with the same name */

/* One entry of a resource manager's table (stride 0x44); the name is at +0x00
 * (findResourceEntry compares it with stricmp). The five words at +0x20 are stored
 * byte-reversed and swapped by byteSwapResEntry when the table is read in. */
struct ResEntry {
    /* 0x00 */ char name[0x20];
    /* 0x20 */ u32 dataTag; /* fourcc the caller must ask for, e.g. 'SFX0', 'ETOC' */
    /* 0x24 */ u32 id;      /* 16-bit id (byteSwapResEntry keeps only its low half) */
    /* 0x28 */ s32 size;    /* data size; the object is allocated with 0x80 bytes more */
    /* 0x2C */ s32 offset;  /* offset in the manager's archive (+ manager+0x80) */
    /* 0x30 */ u32 crc;     /* CRC the extracted data has to match */
    /* 0x34 */ u32 flags;   /* RES_ENTRY_* bits */
    /* 0x38 */ s32 useCount; /* references taken by ResourceGet, dropped by releaseResourceRef */
    /* 0x3C */ u8 *header;  /* 0x80-byte block header ('MGI!' at +4); payload is +8 */
    /* 0x40 */ void *object; /* the allocation freePhysBlock frees */
};

/* One resource manager ("resource set") in the global list gResourceSetList: the
 * 0xB0-byte node loadResourceNode builds from one resource file. Its directory name
 * is the string at +0x00 (findResourceEntry matches a path's directory against it)
 * and the list link is +0xA8. */
struct ResManager {
    /* 0x00 */ char dirName[0x20]; /* directory this set's entries answer to */
    /* 0x20 */ char fileName[0x40]; /* the archive FileLookup opens for the set */
    /* 0x60 */ u8 *entries; /* struct ResEntry[entryCount], stride 0x44 */
    /* 0x64 */ void *toc;   /* the set's directory table, released with releaseResource */
    char pad68[0x18];
    /* 0x80 */ s32 dataOffset; /* where the set's data starts in the archive */
    char pad84[4];
    /* 0x88 */ s32 entryCount;
    char pad8C[8];
    /* 0x94 */ s32 tocCrc;   /* expected CRC of the entry array, checked by validateResToc */
    char pad98[4];
    /* 0x9C */ s32 useCount; /* live references held on this set */
    /* 0xA0 */ void *data;     /* the set's data block, freed with freePhysBlock */
    /* 0xA4 */ s32 streamBase; /* stream start sector for this set's file (findStreamStartSector) */
    /* 0xA8 */ struct ResManager *next;
    /* 0xAC */ s32 loaded;     /* 1 while the set's data is live; destroyResourceSet clears it */
};

/* The 0x18-byte async read request popped from the "AsyncResource" pool
 * (STR_ASYNC_RESOURCE_POOL) and returned by openResourceStream. The code accesses it as a flat
 * volatile s32 array; this enum names the slots it writes. */
enum AsyncRequestField {
    ASYNC_REQ_MAGIC = 0,   /* 0x00: signature stamp */
    ASYNC_REQ_ENTRY = 1,   /* 0x04: struct ResEntry being streamed */
    ASYNC_REQ_MANAGER = 2, /* 0x08: owning struct ResManager */
    ASYNC_REQ_HANDLE = 3,  /* 0x0C: async read handle, -1 while idle */
    ASYNC_REQ_DATA = 4,    /* 0x10: loaded data pointer */
    ASYNC_REQ_UNUSED = 5   /* 0x14 */
};
#define ASYNC_RESOURCE_MAGIC 0x19AFEE2A
/* Offsets in the pair of intrusive singly-linked node lists a loader/manager keeps:
 * the active (in-use) list head and the recycled (free) list head. */
enum NodeListSlot {
    LIST_IN_USE_HEAD = 0x8,
    LIST_FREE_HEAD = 0xC
};
extern "C" int sprintf(char *, const char *, ...);
extern "C" s32 sPathPrefix;
extern "C" char sConcatFormat[];
extern "C" void selectHeapRing(void);
extern "C" void AllocPhysHeap(void *, void *);
extern "C" s32 FileLookup(void);
extern "C" void fileStreamSeek(s32, s32);
extern "C" s32 readFileOrPanic(s32, void *, s32);
extern "C" void closeFileHandle(s32 *);
extern "C" s8 gResourceSystemActive;
extern "C" u8 sTocLibName;
extern "C" const char sTocResFileName[];
extern "C" void queueAndWaitForResourceSet(s32);
extern "C" void initResTocManager(void);
extern "C" s32 gTocLibObject;
extern "C" const char sBadTocVersionMsg[];
extern "C" const char lbl_8032A8E8[];
extern "C" void releaseResource(void *);
extern "C" s32 fn_80128668(void *);
struct Fn8012AFE0Ent { u8 pad[0x34]; u32 flags; u8 pad2[0xC]; };
/* 13-word resource block header copied into a load request at +0x6C. */
struct ResBlockHeader { s32 words[13]; };
extern "C" const char lbl_8032ADF4[];
extern "C" const char sExtractedResNotFreedMsg[];
extern "C" void freePhysBlock(s32);
extern "C" s32 StreamRead(s32, s32, void *);
extern "C" s32 KERNEL_GetTimeMs(void);
extern "C" void mapStringCharTable(char *);
extern "C" char *gameStrrchr(char *, int);
extern "C" s32 getResourceData(s32, s32, s32, s32, s32, s32);
class Unk8012A570 { public: virtual ~Unk8012A570(); };

extern "C" s32 sAsyncResourcePoolRefCount;
extern "C" void **sAsyncResourcePool;
extern "C" u32 sAsyncResourceBaz;
extern "C" u8 sAsyncResourcePoolName[];
extern "C" s32 gAsyncResourceSetUseCount;
extern "C" void **gAsyncResourceSetPool;
extern "C" u8 sAsyncResourceSetPoolName[];
extern "C" u8 sAsyncSetQName[];
extern "C" u8 sAsyncSetQueueName[];
extern "C" u8 sEffectVTable[];
namespace nw4r { namespace ef { class Effect; } }
extern "C" nw4r::ef::Effect *gResTocManager;
extern "C" void addBgObject(s32, s32);
extern "C" void *operatorNew(u32, void *);
extern "C" void **objectPoolConstruct(void *, void *, u32, u32);
extern "C" void *objectPoolAlloc(void **);
extern "C" void objectPoolFree(void **, void *);
extern "C" void *allocAsyncResource(u32, void *);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern "C" s32 stricmp(const char *, const char *);
extern "C" s32 ResourceGetEntry(s32, s32, s32, s32, s32, s32);
extern "C" const char lbl_805599A4[1];
extern "C" void *findResourceEntry(char *arg0, s32 *arg1, u32 arg2);
extern "C" void PumpSystemTasks(void);
extern "C" void Abend_Log(const char *, ...);
extern "C" void Abend_Panic(const char *, ...);
extern "C" const char sBadReadMsg[];
extern "C" u8 gLoadRetryFlag;
extern "C" void *gResourceSetList;
extern "C" s32 releaseResourceRef(void *, void *, s32);
extern "C" s32 findResourceOwningMount(s32, s32);
extern "C" const char lbl_8032AD88[];
extern "C" const char lbl_8032AD6C[];
extern "C" const char lbl_8032AD2C[];
extern "C" const char lbl_8032ADA0[];
extern "C" const char lbl_8032ADDC[];

extern "C" void *destroyResourceSet(void *, s32);
extern "C" void releaseAsyncResourceSet(void *);
extern "C" void waitForResourceLoad(s32, s32);
extern "C" void removeNodeToFreeList(void *, void *);
extern "C" void destroyMountRequest(void *);
extern "C" s32 getInUseListHead(void *);
extern "C" void releaseStreamObject(s32);
extern "C" void destroyResourceHandle(s32);
extern "C" void *setHeapPendingSize(u32);
extern "C" void *operatorNewArray(u32, void *);
extern "C" void *memset(void *, s32, u32);
extern "C" u8 lbl_805599C8;
extern "C" u8 lbl_805599D0;
extern "C" u8 sTocExtSuffixB;

extern "C" void releaseResourceSet(void *);
extern void advanceResourceSetLoad(void);
extern "C" u32 isResourceSetLoadReady(void);
/* advanceResourceSetLoad: two args (object*, char* path list), returns s32. */
extern "C" void copyRst0Header(u32 *, u32 *);
extern "C" void teardownResourceSet(s32 arg0);
extern "C" s32 loadResourceFromNameList(void *, s32, s32);

#pragma use_lmw_stmw off
/* Byte-swap the five little-endian u32 fields of a resource-table entry in place
 * (dataTag, id, size, offset, crc at +0x20..+0x33), clear its flags and useCount,
 * and mask id down to 16 bits. Returns the entry pointer. */
/* Byte-swap the five little-endian u32 fields (dataTag, id, size, offset, crc) of one struct ResEntry in place, clear flags/useCount, and mask id to 16 bits; returns the entry. */ extern "C" s32 byteSwapResEntry(void *entry) {
    u8 idByte0, tagByte0, sizeByte0, offsetByte0, crcByte0;
    u8 idByte1, tagByte1, sizeByte1, offsetByte1, crcByte1;
    idByte0 = *(u8 *)((u8 *)entry + 0x24);
    idByte1 = *(u8 *)((u8 *)entry + 0x25);
    tagByte0 = *(u8 *)((u8 *)entry + 0x20);
    tagByte1 = *(u8 *)((u8 *)entry + 0x21);
    sizeByte0 = *(u8 *)((u8 *)entry + 0x28);
    sizeByte1 = *(u8 *)((u8 *)entry + 0x29);
    offsetByte0 = *(u8 *)((u8 *)entry + 0x2c);
    offsetByte1 = *(u8 *)((u8 *)entry + 0x2d);
    crcByte0 = *(u8 *)((u8 *)entry + 0x30);
    crcByte1 = *(u8 *)((u8 *)entry + 0x31);
    *(u8 *)((u8 *)entry + 0x24) = *(u8 *)((u8 *)entry + 0x27);
    *(u8 *)((u8 *)entry + 0x27) = idByte0;
    *(u8 *)((u8 *)entry + 0x25) = *(u8 *)((u8 *)entry + 0x26);
    *(u8 *)((u8 *)entry + 0x26) = idByte1;
    *(u8 *)((u8 *)entry + 0x20) = *(u8 *)((u8 *)entry + 0x23);
    *(u8 *)((u8 *)entry + 0x23) = tagByte0;
    *(u8 *)((u8 *)entry + 0x21) = *(u8 *)((u8 *)entry + 0x22);
    *(u8 *)((u8 *)entry + 0x22) = tagByte1;
    *(u8 *)((u8 *)entry + 0x28) = *(u8 *)((u8 *)entry + 0x2b);
    *(u8 *)((u8 *)entry + 0x2b) = sizeByte0;
    *(u8 *)((u8 *)entry + 0x29) = *(u8 *)((u8 *)entry + 0x2a);
    *(u8 *)((u8 *)entry + 0x2a) = sizeByte1;
    *(u8 *)((u8 *)entry + 0x2c) = *(u8 *)((u8 *)entry + 0x2f);
    *(u8 *)((u8 *)entry + 0x2f) = offsetByte0;
    *(u8 *)((u8 *)entry + 0x2d) = *(u8 *)((u8 *)entry + 0x2e);
    *(u8 *)((u8 *)entry + 0x2e) = offsetByte1;
    *(u8 *)((u8 *)entry + 0x30) = *(u8 *)((u8 *)entry + 0x33);
    *(u8 *)((u8 *)entry + 0x33) = crcByte0;
    *(u8 *)((u8 *)entry + 0x31) = *(u8 *)((u8 *)entry + 0x32);
    *(u8 *)((u8 *)entry + 0x32) = crcByte1;
    *(u32 *)((u8 *)entry + 0x38) = 0;
    *(u32 *)((u8 *)entry + 0x34) = 0;
    *(u32 *)((u8 *)entry + 0x24) &= 0xFFFF;
    return (s32)entry;
}
#pragma use_lmw_stmw reset
extern "C" const char lbl_8032A630[];
extern "C" void debugReportLoadedResource(void *, const char *);
extern "C" s32 computeCRC32(void *, s32);
/* Debug hook that reports a loaded resource (its data pointer and a label);
 * the release build compiles it away, leaving an empty body. */
/* Debug hook reporting a loaded resource (data pointer + label); empty in release builds. */ extern "C" void debugReportLoadedResource(void *data, const char *label) {

}

#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma push
#pragma scheduling 603
#pragma pool_strings off
#pragma readonly_strings off
#pragma pool_data on
/* CRC-check one TOC entry's extracted data: point its header at base+offset-8 ("toc fixup"), return 1 on a match (set RES_ENTRY_LOADED, or panic if already loaded) and log a crc failure otherwise. */ extern "C" s32 verifyResEntryCrc(void *name, s32 index, void *entryObj, void *base) {
    register char *buffer;
    s32 result;

    buffer = (char *)base + *(s32 *)((char *)entryObj + 0x2C) - 8;
    *(void **)((char *)entryObj + 0x3C) = buffer;
    debugReportLoadedResource(buffer + 8, "toc fixup");
    result = (u32)__cntlzw((u32)*(s32 *)((char *)entryObj + 0x30) -
                           (u32)computeCRC32((char *)*(void **)((char *)entryObj + 0x3C) + 8,
                                            *(s32 *)((char *)entryObj + 0x28))) >> 5;
    if (result) {
        if (*(u32 *)((char *)entryObj + 0x34) & 8) {
            Abend_Log("*************************************");
            Abend_Log("** DID YOU KNOW? Only non-resident **");
            Abend_Log("**   resources may be extracted!   **");
            Abend_Log("*************************************");
            Abend_Panic("%s[%d]/%s was already resident!", name, index, entryObj);
        }
        *(u32 *)((char *)entryObj + 0x34) |= 8;
    } else {
        Abend_Log("res: crc failure on %s[%d]/%s", name, index, entryObj);
    }
    return result;
}
#pragma pop
#pragma push
#pragma scheduling 603
/* Lazily create the shared AsyncResource block pool, pop one element from it and bump the live-user count on success (size/name are ignored; the layout is fixed). */
extern "C" void *allocAsyncResource(u32 size, void *name) {
    if (sAsyncResourcePoolRefCount == 0) {
        void *value = operatorNew(0x20, sAsyncResourcePoolName);
        if (value != 0)
            value = objectPoolConstruct(value, sAsyncResourcePoolName, 0x20, 0x18);
        sAsyncResourcePool = (void **)value;
    }
    void *element = objectPoolAlloc(sAsyncResourcePool);
    if (element != 0)
        sAsyncResourcePoolRefCount += 1;
    return element;
}
#pragma pop
/* Release one element: poolFreeElement pushes it back onto the shared async-resource pool, and when the last user releases (refcount hits 0) the pool itself is deleted and cleared. */ extern "C" void releaseAsyncResource(void *element) {
    /* Return an element to the shared pool and destroy the pool when the last user releases it. */
    objectPoolFree(sAsyncResourcePool, element);
    if (--sAsyncResourcePoolRefCount == 0) {
        delete (Unk8012A570 *)sAsyncResourcePool;
        sAsyncResourcePool = 0;
    }
}

#pragma push
#pragma scheduling invalid_target
/* Prime the shared fixed-size pool: grab one 0x18-byte "baz" element (creating the pool if needed) and push it back onto its free list. */ extern "C" void primeAsyncResourcePool(void) {
    /* Prime the shared fixed-size pool: grab one 0x18-byte element (creating the pool if needed) and push it back onto its free list. */
    void *element = allocAsyncResource(0x18, &sAsyncResourceBaz);
    objectPoolFree(sAsyncResourcePool, element);
}
#pragma pop
#pragma dont_inline reset
#pragma scheduling reset
#pragma dont_inline on
/* Release the shared async-resource pool: zero its refcount, delete the object, clear the pointer. */ extern "C" void destroySharedPool(void) {
#define poolRefCount sAsyncResourcePoolRefCount
#define poolObject sAsyncResourcePool
    /* Clear the shared pool's reference count and destroy/release its object. */
    poolRefCount = 0;
    delete (Unk8012A570 *)poolObject;
    poolObject = 0;
#undef poolRefCount
#undef poolObject
}

#pragma push
#pragma scheduling invalid_target
/* Validate an RST0 resource header: CRC/init its first 0x30 bytes, then check the 'RST0' magic, header size 8, version 0x34 and, when expectedTag is nonzero, the tag word; log mismatches via Abend_Log and return 0 on failure, 1 on success. */ extern "C" s32 validateRst0Header(s32 headerPtr, s32 resourceName, s32 expectedTag) {
    /* Validates an RSTM/"RST0" header (magic, header size, version, and optional expected field) after running its 0x30-byte checksum/init; logs a mismatch and returns 0 on failure, 1 on success. */
    const char *messages = lbl_8032A630;
    u32 *header = (u32 *)headerPtr;
    volatile u8 magicText[5];
    u32 firstByte;
    u8 fourthByte;
    u32 secondByte;
    u8 thirdByte;
    u32 value;

    computeCRC32((void *)headerPtr, 0x30);
    value = header[0];
    if (value != 0x52535430) {
        *(volatile u32 *)magicText = 0x52535430;
        firstByte = magicText[0];
        fourthByte = magicText[3];
        secondByte = magicText[1];
        thirdByte = magicText[2];
        magicText[0] = fourthByte;
        magicText[3] = firstByte;
        magicText[1] = thirdByte;
        magicText[2] = secondByte;
        magicText[4] = 0;
        Abend_Log(messages + 0xDC, (const char *)resourceName, value, (const char *)magicText);
        goto failed;
    }
    value = header[2];
    if (value != 8) {
        Abend_Log(messages + 0x114, (const char *)resourceName, value, 8);
        goto failed;
    }
    value = header[1];
    if (value != 0x34) {
        Abend_Log(messages + 0x148, (const char *)resourceName, value, 0x34);
        goto failed;
    }
    value = header[4];
    if (value != (u32)expectedTag && expectedTag != 0) {
        Abend_Log(messages + 0x180, (const char *)resourceName, value, expectedTag);
        goto failed;
    }
    return 1;
failed:
    return 0;
}
#pragma pop
#pragma scheduling reset

extern "C" s32 KERNEL_WaitMilliseconds(s32);
extern "C" s32 readFileExact(s32, s32);
extern "C" void byteSwapRst0Header(s32);
extern "C" s32 validateRst0Header(s32, s32, s32);
extern "C" s32 readAndValidateRst0Header(s32, s32, s32, s32);
extern "C" s32 FileLookup(void);
extern "C" s32 getFileSize(void);
extern "C" void closeFileHandle(s32 *);
extern "C" s32 boundedStringCopy(void *, s32, s32);
extern "C" s32 findOrAddStreamEntry(void *);
extern "C" s32 getStreamEntryInfo(s32, s32 *, s32 *);
#pragma scheduling off
/* Raise the load-retry flag and busy-wait 50 ms on the millisecond timer. */ extern "C" void markLoadRetryAndWait(void) {
    /* Raise the load-retry flag and busy-wait 50 ms (0x32) on the millisecond timer. */
    gLoadRetryFlag = 1;
    KERNEL_WaitMilliseconds(0x32);
}

static inline void Swap4(u8 *q) {
    u8 t = q[0]; q[0] = q[3]; q[3] = t;
    t = q[1]; q[1] = q[2]; q[2] = t;
}

extern "C" void byteSwapRst0Header(s32 arg0)
{
  volatile u8 *p = (volatile u8 *)arg0;
  volatile s32 s48, s44, s40, s3C, s38, s34, s30, s2C, s28, s24, s20, s1C, s18, s14, s10, sC, s8;
  u8 k29, k28, k25, k24, k21, k20, k1D, k1C, k19, k18, k15, k14, k11, k10, kD, kC, k9;
  u8 b0, b1, b2, b3, b4, b5, b6, b7, b8, bB;
  u8 t_2;
  u8 t_3;
  u8 t_4;
  u8 t_5;
  u8 t_6;
  u8 t_7;
  u8 t_8;
  u8 t_9;
  u8 t_10;
  u8 t_11;
  u8 t_12;
  u8 t_13;
  u8 t_14;
  u8 t_15;
  u8 t_16;
  u8 t_17;
  u8 t_18;
  u8 t_19;
  u8 t_20;
  u8 t_21;
  u8 t_22;
  u8 t_23;
  u8 t_24;
  u8 t_25;
  u8 t_26;
  u8 t_27;
  u8 t_28;
  u8 t_29;
  u8 t_30;
  u8 t_31;
  u8 t_32;
  u8 t_33;
  u8 t_34;
  u8 temp;
  temp = p[0x9];
  k9 = temp;
  s48 = (p[0xA]);
  t_2 = p[0xF];
  kC = p[0xC];
  s8 = t_2;
  t_3 = p[0xE];
  kD = p[0xD];
  sC = t_3;
  t_4 = p[0x13];
  k10 = p[0x10];
  s10 = t_4;
  t_5 = p[0x12];
  k11 = p[0x11];
  s14 = t_5;
  t_6 = p[0x17];
  k14 = p[0x14];
  s18 = t_6;
  t_7 = p[0x16];
  k15 = p[0x15];
  s1C = t_7;
  t_8 = p[0x1B];
  k18 = p[0x18];
  s20 = t_8;
  t_9 = p[0x1A];
  k19 = p[0x19];
  s24 = t_9;
  t_10 = p[0x1F];
  k1C = p[0x1C];
  s28 = t_10;
  t_11 = p[0x1E];
  k1D = p[0x1D];
  s2C = t_11;
  t_12 = p[0x23];
  k20 = p[0x20];
  s30 = t_12;
  t_13 = p[0x22];
  k21 = p[0x21];
  s34 = t_13;
  t_14 = p[0x27];
  k24 = p[0x24];
  s38 = t_14;
  t_15 = p[0x26];
  k25 = p[0x25];
  s3C = t_15;
  t_16 = p[0x2B];
  k28 = p[0x28];
  s40 = t_16;
  t_17 = p[0x2A];
  k29 = p[0x29];
  s44 = t_17;
  t_18 = (u8)s48;
  b0 = p[0x0];
  p[0x9] = t_18;
  t_19 = (u8)s8;
  b3 = p[0x3];
  p[0xC] = t_19;
  t_20 = (u8)sC;
  b1 = p[0x1];
  p[0xD] = t_20;
  t_21 = (u8)s10;
  b2 = p[0x2];
  p[0x10] = t_21;
  t_22 = (u8)s14;
  b4 = p[0x4];
  p[0x11] = t_22;
  b7 = p[0x7];
  t_23 = (u8)s18;
  b5 = p[0x5];
  b6 = p[0x6];
  p[0x14] = t_23;
  t_24 = (u8)s1C;
  b8 = p[0x8];
  bB = p[0xB];
  p[0x15] = t_24;
  t_25 = (u8)s20;
  p[0x0] = b3;
  p[0x18] = t_25;
  t_26 = (u8)s24;
  p[0x3] = b0;
  p[0x19] = t_26;
  t_27 = (u8)s28;
  p[0x1] = b2;
  p[0x1C] = t_27;
  t_28 = (u8)s2C;
  p[0x2] = b1;
  p[0x1D] = t_28;
  t_29 = (u8)s30;
  p[0x4] = b7;
  p[0x20] = t_29;
  t_30 = (u8)s34;
  p[0x7] = b4;
  p[0x21] = t_30;
  t_31 = (u8)s38;
  p[0x5] = b6;
  p[0x24] = t_31;
  t_32 = (u8)s3C;
  p[0x6] = b5;
  p[0x25] = t_32;
  t_33 = (u8)s40;
  p[0x8] = bB;
  p[0x28] = t_33;
  t_34 = (u8)s44;
  p[0xB] = b8;
  p[0xA] = k9;
  p[0xF] = kC;
  p[0xE] = kD;
  p[0x13] = k10;
  p[0x12] = k11;
  p[0x17] = k14;
  p[0x16] = k15;
  p[0x1B] = k18;
  p[0x1A] = k19;
  p[0x1F] = k1C;
  p[0x1E] = k1D;
  p[0x23] = k20;
  p[0x22] = k21;
  p[0x27] = k24;
  p[0x26] = k25;
  p[0x2B] = k28;
  p[0x29] = t_34;
  p[0x2A] = k29;
  {
    u8 c = p[0x2C];
    u8 e = p[0x2F];
    u8 d = p[0x2D];
    u8 f = p[0x2E];
    u8 g = p[0x30];
    u8 h = p[0x33];
    u8 i = p[0x31];
    u8 j = p[0x32];
    p[0x2C] = e;
    p[0x2F] = c;
    p[0x2D] = f;
    p[0x2E] = d;
    p[0x30] = h;
    p[0x33] = g;
    p[0x31] = j;
    p[0x32] = i;
  }
}

#pragma scheduling reset
enum { RST0_HEADER_SIZE = 0x34 };
#define File_readExact      readFileExact
#define Rst0Header_byteSwap byteSwapRst0Header
#define Rst0Header_validate validateRst0Header
extern "C" s32 byteSwapResEntry(void *);
extern "C" s32 streamCloseThunk(s32);
extern "C" void closeStreamHandle(s32);
extern "C" const char lbl_8032AC68[];
extern "C" s32 verifyResEntryCrc(void *, s32, void *, void *);
extern "C" s32 computeCRC32(void *, s32);
extern "C" const char sBadTocCrcMsg[];
extern int __cntlzw(unsigned int);
#pragma push
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Validate a resource set's table of contents: CRC the entry array and compare it
 * with the stored checksum, then for each ResEntry byte-swap it in place and check
 * that its data lies within avail and that its own CRC passes (verifyResEntryCrc).
 * A bad table checksum is logged (sBadTocCrcMsg) and 0 returned; a fully valid table
 * returns 1.  unusedOffset (the TOC block's offset) is not used here. */
extern "C" s32 validateResToc(void *resource, s32 avail, s32 unusedOffset) {
    void *entry;
    s32 entryCount;
    void *tableBase;
    s32 expectedCrc;
    s32 valid;
    s32 entryIndex;

    entryCount = *(s32 *)((char *)resource + 0x88);
    entry = *(void **)((char *)resource + 0x60);
    expectedCrc = *(s32 *)((char *)resource + 0x94);
    tableBase = entry;
    valid = (u32)__cntlzw((u32)(computeCRC32(entry, entryCount * 0x44) - expectedCrc)) >> 5;
    if (valid != 0) {
        for (entryIndex = 0; entryIndex < entryCount; entryIndex++) {
            byteSwapResEntry(entry);
            if (((struct ResEntry *)entry)->offset + ((struct ResEntry *)entry)->size <= avail) {
                if (verifyResEntryCrc(resource, entryIndex, entry, tableBase) == 0) {
                    valid = 0;
                    break;
                }
            }
            entry = (char *)entry + 0x44;
        }
    } else {
        Abend_Log(sBadTocCrcMsg, resource);
    }
    return valid;
}
#pragma pop
/* Read a 0x34-byte RST0 header from fileHandle into headerBuffer, byte-swap
 * its fields in place, and validate the header against fileName and expectedField. */
/* Read a 0x34-byte RST0 resource header from fileHandle into headerBuffer, byte-swap it in place, then validate it against fileName and expectedField; 1 when the header is valid. */ extern "C" s32 readAndValidateRst0Header(s32 fileHandle, s32 headerBuffer, s32 resourceName, s32 expectedTag) {
    s32 isValid = 0;
    if (((s32 (*)(s32, s32, s32))File_readExact)(fileHandle, headerBuffer, RST0_HEADER_SIZE) != 0) {
        Rst0Header_byteSwap(headerBuffer);
        isValid = Rst0Header_validate(headerBuffer, resourceName, expectedTag);
    }
    return isValid;
}

/* Open `name` through the engine file API and make sure the file behind that name is
 * really the one it claims to be: read its 0x34-byte RST0 header into headerBuffer,
 * byte-swap it and check it against the name and the size the file API reports for the
 * open file.  A file whose header does not check out is closed again and handed back
 * as -1; otherwise the handle comes back still open with its header in hand. */
extern "C" s32 openCheckedRst0File(const char *name, void *headerBuffer) {
    s32 handle = ((s32 (*)(const char *))FileLookup)(name);
    if (handle != -1 && readAndValidateRst0Header(handle, (s32)headerBuffer, (s32)name, ((s32 (*)(s32))getFileSize)(handle)) == 0) {
        closeFileHandle(&handle);
        handle = -1;
    }
    return handle;
}

#pragma push
#pragma scheduling invalid_target
extern "C" s32 getStreamStartSector(s32 parser, s32 outSize) {
    /* Copy the stream name out of `parser`, resolve (or register) its stream entry, and
     * return that stream's start sector in 2048-byte units, or -1 when the file is
     * missing; outSize, when non-null, receives the stream's byte size. */
    u8 streamName[0x104];
    s32 startSector;
    s32 byteSize;
    s32 entryIndex;
    startSector = -1;
    boundedStringCopy(&streamName[0], parser, 0x104);
    entryIndex = findOrAddStreamEntry(&streamName[0]);
    if (entryIndex != -1) {
        getStreamEntryInfo(entryIndex, &startSector, &byteSize);
        if (outSize != 0) *(s32 *)outSize = byteSize;
    }
    return startSector;
}
#pragma pop

extern "C" void findStreamStartSector(s32 nameParser) {
    /* Tail-call getStreamStartSector with no output-size pointer: return a stream's
     * start sector from its name, without also fetching the byte size. */
    getStreamStartSector(nameParser, 0);
}

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling 603
/* Load the 'ETOC' table for the set rooted at manager, byte-swap its entries, verify the set's id/count/offset against the TOC, then CRC-check entries whose size+offset fits maxSize. */
extern "C" s32 checkResTocEntries(void *manager, void *data, s32 maxSize) {
    char tocName[128];
    s32 spC;
    u8 tocFlag;
    u8 *messages = (u8 *)lbl_8032A630;
    char *src;
    s32 srcCount;
    char *dst;
    char *suffixSrc;
    s32 suffixCount;
    char *suffixDst;
    register u8 *entry;
    register u8 *entries;
    u32 entryCount;
    u8 *swapEntry;
    s32 found;
    u32 entryIndex;
    u8 ch, suffixCh;
    u8 b0, b1, b2, b3, b4, b5, b6, b7, b8, b9;
    u32 firstWord;
    u8 *toc;
    char *dot;
    if (gTocLibObject == 0) Abend_Panic((const char *)(messages + 0x1D0), manager);
    src = (char *)manager; dst = tocName; srcCount = 0x80;
    goto copyName_copy;
copyName_limit:
    srcCount -= 1;
    if (srcCount > 0) goto copyName_copy;
    dst[-1] = 0;
    goto copyName_done;
copyName_copy:
    ch = *src++;
    *dst++ = ch;
    if ((s8)ch != 0) goto copyName_limit;
copyName_done:
    dot = gameStrrchr(tocName, 0x2E);
    if ((s8)*dot != 0) {
        dot = gameStrrchr(tocName, 0x2E);
        *dot = 0;
    }
    suffixDst = tocName; suffixCount = 0x80;
    goto findSuffix_test;
findSuffix_step:
    suffixCount -= 1;
    suffixDst += 1;
findSuffix_test:
    if ((s8)*suffixDst != 0) goto findSuffix_step;
    if (suffixCount <= 0) goto suffixDone;
    suffixSrc = (char *)&sTocExtSuffixB;
    goto copySuffix_copy;
copySuffix_limit:
    suffixCount -= 1;
    if (suffixCount > 0) goto copySuffix_copy;
    suffixDst[-1] = 0;
    goto suffixDone;
copySuffix_copy:
    suffixCh = *suffixSrc++;
    *suffixDst++ = suffixCh;
    if ((s8)suffixCh != 0) goto copySuffix_limit;
suffixDone:
    mapStringCharTable(tocName);
    toc = (u8 *)getResourceData((s32)tocName, 0x45544F43, (s32)&spC, 0, 0, (s32)&tocFlag);
    if (toc != 0 && tocFlag != 0) {
        b0 = toc[0]; toc[0] = toc[3]; toc[3] = b0;
        b1 = toc[1]; toc[1] = toc[2]; toc[2] = b1;
        b2 = toc[4]; toc[4] = toc[7]; toc[7] = b2;
        b3 = toc[5]; toc[5] = toc[6]; toc[6] = b3;
        b4 = toc[8]; toc[8] = toc[0xB]; toc[0xB] = b4;
        b5 = toc[9]; toc[9] = toc[0xA]; toc[0xA] = b5;
        b6 = toc[0xC]; toc[0xC] = toc[0xF]; toc[0xF] = b6;
        b7 = toc[0xD]; toc[0xD] = toc[0xE]; toc[0xE] = b7;
        b8 = toc[0x10]; toc[0x10] = toc[0x13]; toc[0x13] = b8;
        b9 = toc[0x11]; toc[0x11] = toc[0x12]; toc[0x12] = b9;
        firstWord = *(u32 *)toc;
        if (firstWord != 0 || *(u32 *)(toc + 4) != 0x14)
            Abend_Panic(sBadTocVersionMsg, firstWord, 0, *(u32 *)(toc + 4), 0x14);
        swapEntry = toc;
        swapEntry += 0x14; entryCount = 0;
        goto swap_test;
swap:
        byteSwapResEntry(swapEntry);
        swapEntry += 0x44; entryCount += 1;
swap_test:
        if (entryCount < *(u32 *)(toc + 0xC)) goto swap;
    }
    if (toc == 0) Abend_Panic((const char *)(messages + 0x200), manager);
    if (*(u32 *)((u8 *)manager + 0x7C) != *(u32 *)(toc + 8))
        Abend_Panic((const char *)(messages + 0x228), manager, *(u32 *)((u8 *)manager + 0x7C), *(u32 *)(toc + 8));
    if (*(u32 *)((u8 *)manager + 0x88) != *(u32 *)(toc + 0xC))
        Abend_Panic((const char *)(messages + 0x258), manager, *(u32 *)((u8 *)manager + 0x88), *(u32 *)(toc + 0xC));
    if (*(u32 *)((u8 *)manager + 0x8C) != *(u32 *)(toc + 0x10))
        Abend_Panic((const char *)(messages + 0x288), manager, *(u32 *)((u8 *)manager + 0x8C), *(u32 *)(toc + 0x10));
    entries = toc + 0x14; entry = entries; found = 1; entryIndex = 0;
    goto check_test;
check:
    if (*(s32 *)(entry + 0x2C) + *(s32 *)(entry + 0x28) <= maxSize) {
        if (verifyResEntryCrc(manager, entryIndex, entry, data) == 0) { found = 0; goto check_done; }
    }
    entry += 0x44; entryIndex += 1;
check_test:
    if (entryIndex < *(u32 *)(toc + 0xC)) goto check;
check_done:
    *(void **)((u8 *)manager + 0x60) = entries;
    *(void **)((u8 *)manager + 0x64) = toc;
    return found;
}

#pragma push
#pragma processor 750
extern "C" void *loadResourceNode(void *arg0, void *arg1) {
    /* Load a resource file into a 0xB0-byte node: open/validate it, allocate the
       node, copy the name strings and header, read the data, parse it, and on
       failure tear the node down; returns the node, or 0 on failure. */
    u32 header[13];
    s32 handle;
    u8 *node = 0;
    u8 *fileName = (u8 *)arg0;
    u8 c;
    u8 *src;
    s32 n;
    u8 *dst;
    u8 c2;
    s32 n2;
    u8 *dst2;
    s32 size;
    s32 data;
    s32 var_r31;
    s32 parseResult;

    handle = ((s32 (*)(void *, void *))openCheckedRst0File)(arg0, header);
    if (handle != -1) {
        node = (u8 *)operatorNew(0xB0, (void *)lbl_8032A8E8);
        if (node != 0) {
            var_r31 = ((s32 (*)(void *))findStreamStartSector)(fileName);
            node[0xAC] = 0;
            src = (u8 *)arg1; dst = node; n = 0x20;
            goto copy1;
limit1:
            n -= 1;
            if (n > 0) goto copy1;
            dst[-1] = 0;
            goto done1;
copy1:
            c = *src++; *dst++ = c;
            if ((s8)c != 0) goto limit1;
done1:
            dst2 = node + 0x20; n2 = 0x40;
            goto copy2;
limit2:
            n2 -= 1;
            if (n2 > 0) goto copy2;
            dst2[-1] = 0;
            goto done2;
copy2:
            c2 = *fileName++; *dst2++ = c2;
            if ((s8)c2 != 0) goto limit2;
done2:
            *(s32 *)(node + 0xA8) = 0;
            *(s32 *)(node + 0x60) = 0;
            if (header != 0) {
                *(u32 *)(node + 0x68) = header[0];
                *(u32 *)(node + 0x6C) = header[1];
                *(u32 *)(node + 0x70) = header[2];
                *(u32 *)(node + 0x74) = header[3];
                *(u32 *)(node + 0x78) = header[4];
                *(u32 *)(node + 0x7C) = header[5];
                *(u32 *)(node + 0x80) = header[6];
                *(u32 *)(node + 0x84) = header[7];
                *(u32 *)(node + 0x88) = header[8];
                *(u32 *)(node + 0x8C) = header[9];
                *(u32 *)(node + 0x90) = header[10];
                *(u32 *)(node + 0x94) = header[11];
                *(u32 *)(node + 0x98) = header[12];
            } else {
                memset(node + 0x68, 0, 0x34);
            }
            *(s32 *)(node + 0x9C) = 1;
            *(s32 *)(node + 0xA0) = 0;
            *(s32 *)(node + 0xA4) = var_r31;
            node[0xAC] = 1;
            *(s32 *)(node + 0x64) = 0;
            node[0xAD] = 0;
        }
        size = header[9];
        selectHeapRing();
        setHeapPendingSize(0x80);
        data = (s32)((void *(*)(void *, s32))AllocPhysHeap)(arg1, size);
        fileStreamSeek(handle, *(s32 *)(node + 0x80));
        readFileOrPanic(handle, (void *)data, size);
        *(s32 *)(node + 0xA0) = data;
        if (header[3] & 1) {
            *(s32 *)(node + 0x60) = 0;
            parseResult = checkResTocEntries(node, (void *)data, size);
        } else {
            *(s32 *)(node + 0x60) = *(s32 *)(node + 0xA0);
            parseResult = ((s32 (*)(void *, s32))validateResToc)(node, size);
        }
        if (parseResult == 0) {
            markLoadRetryAndWait();
            if (node != 0) {
                if (node[0xAC] != 0) {
                    var_r31 = 0;
                    n = 0;
                    while (var_r31 < *(s32 *)(node + 0x88)) {
                        u8 *e = (u8 *)*(void **)(node + 0x60) + n;
                        if (*(u32 *)(e + 0x34) & 4) Abend_Panic(sExtractedResNotFreedMsg, e);
                        var_r31 += 1;
                        e = (u8 *)*(void **)(node + 0x60) + n;
                        u32 fl = *(u32 *)(e + 0x34);
                        n += 0x44;
                        *(u32 *)(e + 0x34) = fl & ~0xF;
                    }
                    if (*(s32 *)(node + 0x64) != 0) releaseResource(*(void **)(node + 0x64));
                    if (*(s32 *)(node + 0xA0) != 0) freePhysBlock(*(s32 *)(node + 0xA0));
                    node[0xAC] = 0;
                }
                fn_80128668(node);
            }
            node = 0;
        }
        closeFileHandle(&handle);
    }
    return node;
}

__declspec(section ".sdata") extern char sConcatFormat[];
/* If flag is zero, write the fixed prefix followed by str into buffer and return buffer; otherwise return 0. */
extern "C" s32 sprintfPrefixedPath(s32 buffer, s32 path, s32 flag) {
    s32 out = 0;
    if (flag == 0) {
        sprintf((char *)buffer, sConcatFormat, sPathPrefix, path);
        out = buffer;
    }
    return out;
}

#pragma pop
extern "C" int sprintf(char *, const char *, ...);
extern "C" s32 sPathPrefix;
extern "C" char sConcatFormat[];
extern "C" s32 sprintfPrefixedPath(s32, s32, s32);
/* Argument-swapping shim: calls sprintfPrefixedPath(buffer, value, flag) -- which formats value into
 * buffer when flag is zero -- and returns the resulting buffer pointer. */
/* Argument-swapping shim around sprintfPrefixedPath: returns buffer when flag is zero, else 0. */ extern "C" void *buildPrefixedPath(s32 path, s32 buffer, s32 flag) {
    return (void *)sprintfPrefixedPath(buffer, path, flag);
}

/* No-op resource-load failure hook: invoked with the rejected node when loadResourceNode
 * cannot resolve a resource (paired with the success hook resourceLoadSuccessHook); does nothing. */
/* No-op resource-load success hook invoked when a resource node is resolved (paired with resourceLoadFailHook); does nothing. */ extern "C" void resourceLoadFailHook(void) {

}

/* No-op resource-load success hook: invoked when a resource node is resolved
 * (paired with the failure hook resourceLoadFailHook); does nothing. */
/* No-op resource-load success hook invoked when a resource node is resolved (paired with resourceLoadFailHook); does nothing. */ extern "C" void resourceLoadSuccessHook(void) {

}

extern "C" void *loadResourceNode(void *, void *);
extern char sResLoadingMsg[];
#pragma scheduling invalid_target
/* Look up a named resource by iterating candidate nodes until loadResourceNode resolves one (logs "res: loading %s"). */
/* Load a resource set by name: log it, build the backslash-prefixed path, and resolve it with loadResourceNode, invoking the success/failure hooks; returns the set node or 0. */ extern "C" void *loadResourceSetByName(const char *name) {
    u8 pathBuf[0x48];
    void *set = 0;
    s32 index;
    void *node;

    Abend_Log(sResLoadingMsg, name);
    index = 0;
    for (;;) {
        node = ((void *(*)(void *, void *, s32))buildPrefixedPath)((void *)name, pathBuf, index);
        if (node == 0)
            break;
        set = loadResourceNode(node, (void *)name);
        if (set != 0) {
            ((void (*)(void))resourceLoadSuccessHook)();
            break;
        }
        ((void (*)(void *))resourceLoadFailHook)(node);
        index += 1;
    }
    return set;
}
#pragma scheduling on

extern "C" char *gameStrrchr(char *, int);
#pragma push
#pragma scheduling invalid_target
/* Copies path into dirOut (up to dirSize), then splits at the last '/': the directory part stays in dirOut and the filename is copied to nameOut (up to nameSize); no slash means dirOut empty and nameOut the whole path. */ extern "C" void splitResourcePath(char *dirOut, int dirSize, char *nameOut, int nameSize, char *path) {
    /* Splits path in arg4 at the last '/': copies directory part to arg0 (arg1 bytes max)
       and filename part to arg2 (arg3 bytes max). If no '/', arg0 becomes empty and arg2 gets the whole path. */
    char *src;
    char *dst;
    char *slash;
    int count;

    src = path;
    dst = dirOut;
    count = dirSize;
    while ((signed char)(*dst++ = *src++) != 0) {
        if (--count <= 0) {
            dst[-1] = 0;
            break;
        }
    }

    slash = gameStrrchr(dirOut, 0x2F);
    if (slash != 0) {
        *slash = 0;
        src = slash + 1;
        dst = nameOut;
        count = nameSize;
        while ((signed char)(*dst++ = *src++) != 0) {
            if (--count <= 0) {
                dst[-1] = 0;
                break;
            }
        }
    } else {
        *dirOut = 0;
        src = path;
        dst = nameOut;
        count = nameSize;
        while ((signed char)(*dst++ = *src++) != 0) {
            if (--count <= 0) {
                dst[-1] = 0;
                break;
            }
        }
    }
}
#pragma pop

#pragma scheduling invalid_target
/* Detect a leading '*' wildcard in a resource path: report it through hasWildcard and skip the character when present. */ extern "C" u8 *skipResWildcard(u8 *path, s8 *hasWildcard) {
    /* Detect a leading '*' wildcard in a resource path: report it through
       hasWildcard and skip the character when present. */
    s8 ch = (s8)*path;
    *hasWildcard = (s8)(ch - 0x2A == 0);
    if (ch == 0x2A)
        return path + 1;
    return path;
}
#pragma scheduling on
/* Name-clash check for findResourceEntry: true when the first entry for a name is flagged primary (0x20) and the later same-named entry is flagged duplicate (0x10). */ extern "C" s32 checkResEntryNameClash(void *existingEntry, void *duplicateEntry) {
    /* Name-clash check: true when the entry found first for a name is flagged
       as the primary and a later, duplicate-named entry is flagged as a
       duplicate. Used by findResourceEntry while resolving resources by path. */
    if ((((struct ResEntry *)existingEntry)->flags & RES_ENTRY_NAME_PRIMARY) &&
        (((struct ResEntry *)duplicateEntry)->flags & RES_ENTRY_NAME_DUPLICATE)) return 1;
    return 0;
}

extern "C" const char lbl_8032A970[];
extern "C" const char lbl_8032A99C[];
extern "C" u8 lbl_805599B4;
extern "C" void reportGetBeforeWaitError(s32);
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma scheduling invalid_target
/* Resolves a resource path (optionally '*'-wildcarded) to its manager and entry index,
 * warning on duplicate names and honoring flags for not-ready and missing-resource reporting. */
extern "C" void *findResourceEntry(char *path, s32 *entryIndexOut, u32 flags) {
    u8 hasWildcard;
    char name[0x100];
    char dir[0x100];
    s32 allowNotReady;
    s32 suppressErrors;
    u8 *foundManager;
    s32 entryOffset;
    u8 *manager;
    s32 index;

    allowNotReady = flags & 1;
    suppressErrors = (flags >> 1) & 1;
    path = (char *)skipResWildcard((u8 *)path, (s8 *)&hasWildcard);
    splitResourcePath(dir, 0x100, name, 0x100, path);
    if (hasWildcard != 0 && (s8)dir[0] == 0) {
        Abend_Log(lbl_8032A970, path);
    }
    *entryIndexOut = -1;
    foundManager = 0;
    for (manager = (u8 *)gResourceSetList; manager != 0; manager = *(u8 **)(manager + 0xA8)) {
        if ((s8)dir[0] == 0 || stricmp((char *)manager, dir) == 0) {
            for (index = 0, entryOffset = 0; index < *(s32 *)(manager + 0x88); entryOffset += 0x44, index++) {
                if (stricmp((char *)(*(u8 **)(manager + 0x60) + entryOffset), name) == 0) {
                    if (*entryIndexOut != -1) {
                        checkResEntryNameClash((char *)*(u8 **)(foundManager + 0x60) + *entryIndexOut * 0x44,
                                    (char *)*(u8 **)(manager + 0x60) + entryOffset);
                    } else {
                        foundManager = manager;
                        *entryIndexOut = index;
                    }
                }
            }
        }
    }
    if (foundManager != 0 && *(u8 *)(foundManager + 0xAD) != 0 && suppressErrors == 0) {
        Abend_Panic(lbl_8032A99C, foundManager != 0 ? (char *)foundManager : (char *)&lbl_805599B4, path);
    }
    if (allowNotReady == 0 && foundManager != 0 && hasWildcard == 0 &&
        (*(u32 *)(*(u8 **)(foundManager + 0x60) + *entryIndexOut * 0x44 + 0x34) & 8) == 0) {
        foundManager = 0;
    }
    if (foundManager == 0 && suppressErrors == 0) {
        reportGetBeforeWaitError((s32)path);
    }
    return foundManager;
}

/* Base of this file's pooled string literals. */
static inline const char *GetStringBase(void) {
    return lbl_8032A630;
}

/* Entry `index` of the 0x44-byte table at +0x60. */
static inline u8 *GetEntry(void *self, s32 index) {
    return (u8 *)*(void **)((u8 *)self + 0x60) + index * 0x44;
}

/* Allocate `size` bytes for `owner`, aligned to 0x80. */
static inline void *AllocAligned80(void *owner, s32 size) {
    selectHeapRing();
    setHeapPendingSize(0x80);
    return ((void *(*)(void *, s32))AllocPhysHeap)(owner, size);
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
#pragma scheduling on
/* LoadResourceEntryData's body; the pragmas below inline it into that function only. */
static inline s32 LoadEntryDataBody(struct ResManager *manager, s32 entryIndex) {
    struct ResEntry *entry;
    u8 *header;
    void *object;
    s32 handle;
    s32 startTime;
    u32 flags;
    const char *strings;

    entry = (struct ResEntry *)manager->entries + entryIndex;
    flags = entry->flags;
    strings = lbl_8032A630;
    if (!(flags & RES_ENTRY_LOADED)) {
        /* The object holds the entry's data behind an 0x80-byte block header. */
        object = AllocAligned80(entry, entry->size + 0x80);
        if (object != 0) {
            startTime = KERNEL_GetTimeMs();
            handle = ((s32 (*)(void *))FileLookup)(manager->fileName);
            if (handle != -1) {
                /* The block header sits in front of the data: back-pointer to the
                 * entry, then its 'MGI!' tag. */
                *(struct ResEntry **)((u8 *)object + 0x78) = entry;
                *(u32 *)((u8 *)object + 0x7C) = 0x4D474921; /* 'MGI!' */
                header = (u8 *)object + 0x78;
                fileStreamSeek(handle, entry->offset + manager->dataOffset);
                readFileOrPanic(handle, header + 8, entry->size);
                if (entry->crc == (u32)computeCRC32(header + 8, entry->size)) {
                    flags = entry->flags | RES_ENTRY_ALLOCATED | RES_ENTRY_LOADED;
                    entry->flags = flags;
                    entry->header = header;
                    entry->object = object;
                    ((void (*)(void *, const char *))debugReportLoadedResource)(header + 8,
                                                                  strings + 0x3B0); /* "extracted res" */
                    Abend_Log(strings + 0x3C0, manager, entry,
                                KERNEL_GetTimeMs() - startTime); /* "EXTRACTION: LOADED %s/%s %d msec" */
                } else {
                    Abend_Log(strings + 0x3E4, entry); /* "res: crc failure on extraction: %s" */
                    markLoadRetryAndWait();
                }
                closeFileHandle(&handle);
            }
            flags = entry->flags;
            if (!(flags & RES_ENTRY_LOADED)) {
                freePhysBlock((s32)object); /* nothing loaded: give the allocation back */
            }
        }
    }
    flags = entry->flags;
    return (flags >> 3) & 1; /* RES_ENTRY_LOADED */
}

/* The inline helpers above must be inlined into LoadResourceEntryData only. */
#pragma push
#pragma dont_inline off
#pragma auto_inline off
/* LoadResourceEntryData: make entry `entryIndex` of the resource set `manager`
 * resident. Unless it is loaded already, allocate the entry's data behind an
 * 0x80-byte block header, open the set's archive, seek to the entry's place in
 * it, read the data and check it against the entry's CRC: on success the entry
 * keeps the header and the allocation, gains RES_ENTRY_ALLOCATED|RES_ENTRY_LOADED
 * and the load is logged with the time it took; on failure the CRC message is
 * logged and the allocation handed back. Returns the entry's RES_ENTRY_LOADED
 * bit, which tells ResourceGet (ResourceGetEntry) whether it can hand out the
 * entry's data. The real work is inlined from LoadEntryDataBody. */
extern "C" s32 LoadResourceEntryData(struct ResManager *manager, s32 entryIndex) {
    return LoadEntryDataBody(manager, entryIndex);
}
#pragma pop
#pragma scheduling invalid_target
/* ResourceGet: look the resource `path` up in the resource-manager list, make
 * sure its data is loaded (LoadEntryData) and, if the entry carries the fourcc
 * type tag the caller asked for, take a reference on it and hand back the
 * loaded data (the payload of the entry's 0x80-byte block header).
 * `path` is a char*, `dataTag` a fourcc such as 'ETOC', and the last four
 * arguments are out pointers:
 *   outId        - the entry's id
 *   outSize      - the size of its data
 *   outFirstUse  - whether this reference is the entry's first one
 *   outNewRequest- whether the entry was not marked "requested" until now
 * Returns 0 when the resource is unknown, could not be made resident, or has
 * another type tag than asked for (each reported on the "res:" log). */
/* Look up a resource by path and fourcc tag, make it resident, take a reference and return its loaded data. */ extern "C" s32 ResourceGetEntry(s32 path, s32 dataTag, s32 outId, s32 outSize, s32 outFirstUse, s32 outNewRequest) {
    /* The entry's flag word at +0x34, seen as bitfields. */
    struct EntryFlags {
        u32 rest : 31;
        u32 requested : 1;
    };
    s32 index;
    u8 wantedTagText[5];
    u8 entryTagText[5];
    struct ResManager *manager;
    const char *strings = lbl_8032A630;
    u8 *result = 0;
    manager = (struct ResManager *)((struct ResManager *(*)(s32, s32 *, s32))findResourceEntry)(path, &index, 0);
    if (manager != 0) {
        if (LoadResourceEntryData(manager, index) != 0) {
            struct ResEntry *entry = (struct ResEntry *)(manager->entries + index * 0x44);
            if ((u32)dataTag == entry->dataTag) {
                s32 count;
                entry->flags |= RES_ENTRY_IN_USE;
                if ((s8 *)outNewRequest != 0) {
                    s32 requested = ((EntryFlags *)&entry->flags)->requested;
                    ((EntryFlags *)&entry->flags)->requested = 1;
                    *(s8 *)outNewRequest = !requested;
                }
                if ((s32 *)outSize != 0) *(s32 *)outSize = entry->size;
                if ((s8 *)outFirstUse != 0) *(s8 *)outFirstUse = entry->useCount == 0;
                count = entry->useCount;
                entry->useCount = count + 1;
                if (count == 0) {
                    /* (Re)stamp the block header of a freshly loaded entry. */
                    *(u32 *)(entry->header + 4) = 0x4D474921; /* 'MGI!' */
                    *(struct ResEntry **)entry->header = entry;
                }
                *(s32 *)outId = entry->id;
                result = entry->header + 8;
                ((void (*)(void *, const char *))debugReportLoadedResource)(result, strings + 0x408);
            } else {
                /* Both four-character type tags, byte-reversed into strings for the message. */
                u8 swap0;
                u8 swap1;
                *(u32 *)wantedTagText = dataTag;
                swap0 = wantedTagText[0];
                wantedTagText[0] = wantedTagText[3];
                wantedTagText[3] = swap0;
                swap1 = wantedTagText[1];
                wantedTagText[1] = wantedTagText[2];
                wantedTagText[2] = swap1;
                wantedTagText[4] = 0;
                *(u32 *)entryTagText = entry->dataTag;
                swap0 = entryTagText[0];
                entryTagText[0] = entryTagText[3];
                entryTagText[3] = swap0;
                swap1 = entryTagText[1];
                entryTagText[1] = entryTagText[2];
                entryTagText[2] = swap1;
                entryTagText[4] = 0;
                Abend_Log(strings + 0x414, path, (const char *)wantedTagText, (const char *)entryTagText);
            }
        } else {
            Abend_Log(strings + 0x450, path);
        }
    }
    return (s32)result;
}
#pragma dont_inline reset
#pragma scheduling reset
#pragma pop

extern "C" const char lbl_8032A630[];
extern "C" const char lbl_805599A4[1];
extern "C" s32 strstr(const char *, const char *);
#pragma push
#pragma scheduling invalid_target
#pragma dont_inline off
static inline s32 res_entry_use_count(s32 a, s32 b, struct ResEntry *entry) { return entry->useCount; }
static inline u32 res_entry_flags(s32 a, s32 b, struct ResEntry *entry) { return entry->flags; }

extern "C" void logResourceUsageWarnings(void *resource) {
    /* Log usage warnings for a resource set: every entry that still has
     * references held, and, for ".trk" archives other than the named
     * exception, every entry that is loaded but not in use. */
    const char *messages = lbl_8032A630;
    s32 entryOffset, entryIndex;
    s32 secondIndex, secondOffset;
    struct ResEntry *entry;
    s32 useCount;

    entryIndex = 0;
    entryOffset = 0;
    while (entryIndex < ((struct ResManager *)resource)->entryCount) {
        entry = (struct ResEntry *)(((struct ResManager *)resource)->entries + entryOffset);
        useCount = entry->useCount;
        if (useCount > 0) Abend_Log(messages + 0x470, resource, entry->name, useCount);
        entryOffset += 0x44;
        entryIndex++;
    }
    if (strstr((const char *)resource, &lbl_805599A4[0]) != 0 &&
        stricmp((const char *)resource, messages + 0x4A0) != 0) {
        secondIndex = 0;
        secondOffset = 0;
        while (secondIndex < ((struct ResManager *)resource)->entryCount) {
            entry = (struct ResEntry *)(((struct ResManager *)resource)->entries + secondOffset);
            if ((entry->flags & (RES_ENTRY_LOADED | RES_ENTRY_IN_USE)) == RES_ENTRY_LOADED) Abend_Log(messages + 0x4AC, resource, entry->name);
            secondOffset += 0x44;
            secondIndex++;
        }
    }
}
#pragma pop
extern "C" void unlinkListNode(void **, void *);
extern "C" void releaseResource(void *);
extern "C" s32 fn_80128668(void *);
/* Gate called by freeResourceSetNode via a u32(void*) pointer: it takes a resource-set
 * pointer, ignores it, and always returns 1 so cleanup is never vetoed. */
extern "C" u32 canFreeResourceSet(void) { return 1; }

#pragma scheduling invalid_target
/* Frees a resource-set node: logs usage warnings, unlinks it from the set list,
 * releases its still-allocated entry data (panicking if extracted resource memory
 * was never freed), drops the node's backing blocks, and frees the node itself. */
extern "C" void freeResourceSetNode(s32 listHeadPtr, void *node) {
    u8 *setNode = (u8 *)node;
    u8 *entry;
    s32 entryIndex;
    s32 entryOffset;
    u32 entryFlags;

    if (((u32 (*)(void *))canFreeResourceSet)(node) == 0) return;
    logResourceUsageWarnings(node);
    unlinkListNode((void **)listHeadPtr, node);
    if (node == 0) return;
    if (*(u8 *)(setNode + 0xAC) != 0) {
        entryIndex = 0;
        entryOffset = 0;
        while (entryIndex < *(s32 *)(setNode + 0x88)) {
            entry = *(u8 **)(setNode + 0x60) + entryOffset;
            entryFlags = *(u32 *)(entry + 0x34);
            if ((entryFlags & 4) != 0) {
                Abend_Panic(sExtractedResNotFreedMsg, entry);
            }
            entryIndex++;
            entry = *(u8 **)(setNode + 0x60) + entryOffset;
            entryFlags = *(u32 *)(entry + 0x34);
            entryOffset += 0x44;
            *(u32 *)(entry + 0x34) = entryFlags & 0xFFFFFFF0;
        }
        if (*(s32 *)(setNode + 0x64) != 0) {
            releaseResource(*(void **)(setNode + 0x64));
        }
        if (*(s32 *)(setNode + 0xA0) != 0) {
            freePhysBlock(*(s32 *)(setNode + 0xA0));
        }
        *(u8 *)(setNode + 0xAC) = 0;
    }
    fn_80128668(node);
}
/* Unlink node from the singly-linked list whose head pointer is *headPtr, chaining through each node's next pointer at +0xA8. */ extern "C" void unlinkListNode(void **headPtr, void *node) {
    // Unlink `node` from the singly-linked list whose head pointer is *headPtr;
    // consecutive nodes are chained through the pointer at offset 0xA8 of each node.
    void **link = headPtr;
    while (*link != 0) {
        if (*link == node) {
            *link = *(void **)((char *)node + 0xA8);
            return;
        }
        link = (void **)((char *)*link + 0xA8);
    }
}

extern "C" const char sForgetTooManyMsg[];
#pragma scheduling reset
/* Drop one reference to a loaded resource: decrement the entry's use count (logging
 * an over-release if it was already zero), and on the last reference run the caller's
 * release callback and, for an extracted entry, free its physical block and reset the
 * entry's load state. Returns 1 when the entry is now fully released. */
extern "C" s32 releaseResourceRef(void *ownerPtr, void *onRelease, s32 releaseArg) {
    /* The owning struct ResEntry, with the flag word at +0x34 named bit by bit
     * (MWCC allocates bitfields from the most-significant bit down). */
    struct ReleasedEntry {
        u8 pad[0x34];
        u32 otherFlags : 28;     /* bits 4-31, left alone */
        u32 allocatedLoaded : 2; /* bits 2-3: RES_ENTRY_ALLOCATED | RES_ENTRY_LOADED */
        u32 inUse : 1;           /* bit 1: RES_ENTRY_IN_USE */
        u32 requested : 1;       /* bit 0: RES_ENTRY_REQUESTED */
        s32 useCount;            /* 0x38 */
        u8 *header;              /* 0x3C: 0x80-byte block header */
        void *object;            /* 0x40: allocation freePhysBlock frees */
    };
    struct ReleasedEntry *entry = *(struct ReleasedEntry **)((u8 *)ownerPtr - 8);
    if (entry == NULL) {
        return 0;
    }
    if (entry->useCount != 0) {
        entry->useCount -= 1;
    } else {
        Abend_Log(sForgetTooManyMsg, entry);
    }
    if (entry->useCount == 0) {
        if (onRelease != NULL) {
            ((void (*)(void *, s32))onRelease)(ownerPtr, releaseArg);
        }
        if (*(u32 *)((u8 *)entry + 0x34) & RES_ENTRY_ALLOCATED) {
            register struct ReleasedEntry *releaseState = entry;
            freePhysBlock((s32)releaseState->object);
            releaseState->allocatedLoaded = 0;
            releaseState->object = 0;
            releaseState->header = 0;
            releaseState->requested = 0;
        }
    }
    return entry->useCount == 0;
}
/* Search the resource-set list for the first entry whose name matches `name`
 * case-insensitively, and return that entry, or NULL when the list ends. */
extern "C" void *findResourceSetByName(void *listHead, const char *name) {
    /* A resource-set node: name string at offset 0, intrusive next link at +0xA8. */
    struct ResourceSetNode {
        u8 nameAndBody[0xA8];
        struct ResourceSetNode *next; /* 0xA8 */
    };
    struct ResourceSetNode *entry = (struct ResourceSetNode *)listHead;
    goto test;
body:
    if (stricmp(name, (const char *)entry) == 0) goto done;
    entry = entry->next;
test:
    if (entry != 0) goto body;
done:
    return entry;
}

extern "C" void *loadResourceSetByName(const char *);
extern "C" void platExitProcess(s32);
extern "C" const char lbl_8032AB2C[];
extern "C" const char lbl_8032AB58[];
#pragma push
#pragma scheduling 603
/* Look up a resource set by name; when it is not linked at *listHead, load it
 * (retries while gLoadRetryFlag asks for task pumping) and prepend it to the
 * list. An already-linked set gets its useCount bumped. A load that keeps
 * failing logs the set name and exits the process. */
extern "C" struct ResManager *getOrLoadResourceSet(const char *name, struct ResManager **listHead) {
    struct ResManager *set;
    s32 tries;
    set = (struct ResManager *)findResourceSetByName(*listHead, name);
    if (set == 0) {
        for (tries = 0; tries < 10; ++tries) {
            gLoadRetryFlag = 0;
            set = (struct ResManager *)loadResourceSetByName(name);
            if (set != 0) {
                set->next = *listHead;
                *listHead = set;
            } else if (gLoadRetryFlag != 0) {
                Abend_Log(lbl_8032AB2C, name);
                PumpSystemTasks();
            }
            if (gLoadRetryFlag == 0 || set != 0) break;
        }
        if (set == 0) {
            Abend_Log(lbl_8032AB58, name);
            platExitProcess(2);
        }
    } else ++set->useCount;
    return set;
}
#pragma pop
extern "C" s32 initTocLibSubsystem(void) {
    /* Initialize the TOC library subsystem: prime the async resource pool, allocate the
       1-byte "toclib" object, asynchronously load "tocres.res" for it, then init the
       TOC manager. Returns 1. */
    primeAsyncResourcePool();
    gResourceSystemActive = 1;
    void *tocLibObject = operatorNew(1, &sTocLibName);
    if (tocLibObject)
        queueAndWaitForResourceSet((s32)sTocResFileName);
    gTocLibObject = (s32)tocLibObject;
    initResTocManager();
    return 1;
}
#pragma scheduling on

#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma scheduling reset
extern "C" void queueResourceSetTocLoad(s32);
extern "C" void WaitForNamedResource(s32);
/* Queue the named resource for loading, then wait until it has finished. */
/* Queue the named resource set for loading and wait until it finishes. */ extern "C" void queueAndWaitForResourceSet(s32 setName) {
    queueResourceSetTocLoad(setName);
    WaitForNamedResource(setName);
}

extern "C" void releaseResourceSet(void *);
/* Thunk: forwards a resource name to releaseResourceSet, which releases the named
 * resource (decrementing its refcount and unlinking it from the effect lists). */
/* Thunk: forwards a resource-set name to releaseResourceSet, which drops that set's references (and, at the last reference, releases the set and its effect entries). */ extern "C" void releaseResourceSetStub(void *resName) {
    releaseResourceSet(resName);
}

extern "C" s32 FileFindFirst(s32, char *, s32);
extern "C" void fileStreamSeek(s32, s32);
extern "C" s32 readFileOrPanic(s32, void *, s32);
extern "C" s32 fileFindNext(s32, char *, s32);
extern "C" void FileFind_Close(s32);
extern "C" void releaseResource(void *);
extern "C" s32 gResSetFilePatterns[3];
extern "C" const char sReloadingTocMsg[];
extern "C" const char sTocCountMismatchMsg[];
extern "C" const char sReloadNoEthMsg[];
extern "C" const char sReloadNotASetMsg[];
extern "C" const char sReloadOpenFailMsg[];
extern "C" u8 sTocExtSuffixA;
#define RES_TOC_FOURCC 0x45544F43  // 'ETOC': fourcc of a resource set's external TOC block
#pragma push
#pragma scheduling on
/* Dev-time TOC reload (no-op until the TOC library object gTocLibObject exists): for each wildcard in gResSetFilePatterns (*.res/*.trk/*.car) find the files on disk, strip the extension, append the ".toc" suffix constant (sTocExtSuffixA/B are both the literal ".toc"), and refresh the set's loaded 'ETOC' resource from that external TOC file — byte-swapping the fresh table, panicking unless its version word is 0/0x14, and re-reading the entry array when the entry counts match. */
extern "C" void reloadResourceTocs(void) {
    s32 wildcards[3], tocFileHeader[5], tocHandle, tocSize;
    s32 searchHandle;
    s32 *wildcardSrc;
    u32 i;
    char filename[128], name[128];
    char *suffixSrc;
    s32 suffixCount;
    char *suffixDst;
    char *nameSrc;
    s32 nameCount;
    char *nameDst;
    char *suffix2Src;
    s32 suffix2Count;
    char *suffix2Dst;
    u8 suffixCh, copyCh;
    u8 tocFound;
    u8 *toc;
    s32 *pattern;
    if (gTocLibObject == 0) return;
    wildcardSrc = gResSetFilePatterns;
    wildcards[0] = *wildcardSrc++; wildcards[1] = *wildcardSrc++; wildcards[2] = *wildcardSrc;
    pattern = wildcards; i = 0;
    do {
        searchHandle = FileFindFirst(*pattern, filename, 0x80);
        if ((u32)(searchHandle + 0x10000) != 0xFFFF) {
            do {
                *gameStrrchr(filename, '.') = 0;
                suffixDst = filename; suffixCount = 0x80; goto scan_test_1;
scan_step_1:
                --suffixCount; ++suffixDst;
scan_test_1:
                if ((s8)*suffixDst != 0) goto scan_step_1;
                if (suffixCount <= 0) goto suffix_done_1;
                suffixSrc = (char *)&sTocExtSuffixA; goto append_1;
limit_1:
                --suffixCount; if (suffixCount > 0) goto append_1; suffixDst[-1] = 0; goto suffix_done_1;
append_1:
                suffixCh = *suffixSrc++; *suffixDst++ = suffixCh; if ((s8)suffixCh != 0) goto limit_1;
suffix_done_1:
                tocHandle = ((s32 (*)(char *))FileLookup)(filename);
                if (tocHandle != -1) {
                    fileStreamSeek(tocHandle, 0x14); readFileOrPanic(tocHandle, tocFileHeader, 0x14);
                    if (tocFileHeader[0] == 0) {
                        nameSrc = filename; nameDst = name; nameCount = 0x80; goto copy_name_body;
copy_name_limit:
                        --nameCount; if (nameCount > 0) goto copy_name_body; nameDst[-1] = 0; goto copy_name_done;
copy_name_body:
                        copyCh = *nameSrc++; *nameDst++ = copyCh; if ((s8)copyCh != 0) goto copy_name_limit;
copy_name_done:
                        ;
                        if ((s8)*gameStrrchr(name, '.') != 0) *gameStrrchr(name, '.') = 0;
                        suffix2Dst = name; suffix2Count = 0x80; goto scan_test_2;
scan_step_2:
                        --suffix2Count; ++suffix2Dst;
scan_test_2:
                        if ((s8)*suffix2Dst != 0) goto scan_step_2;
                        if (suffix2Count <= 0) goto suffix_done_2;
                        suffix2Src = (char *)&sTocExtSuffixB; goto append_2;
limit_2:
                        --suffix2Count; if (suffix2Count > 0) goto append_2; suffix2Dst[-1] = 0; goto suffix_done_2;
append_2:
                        suffixCh = *suffix2Src++; *suffix2Dst++ = suffixCh; if ((s8)suffixCh != 0) goto limit_2;
suffix_done_2:
                        mapStringCharTable(name);
                        toc = (u8 *)getResourceData((s32)name, RES_TOC_FOURCC, (s32)&tocSize, 0, 0, (s32)&tocFound);
                        if (toc != 0 && tocFound != 0) {
                            u8 tmpByte; u32 entryCount; u8 *entryPtr;
                            tmpByte=toc[0]; toc[0]=toc[3]; toc[3]=tmpByte; tmpByte=toc[1]; toc[1]=toc[2]; toc[2]=tmpByte;
                            tmpByte=toc[4]; toc[4]=toc[7]; toc[7]=tmpByte; tmpByte=toc[5]; toc[5]=toc[6]; toc[6]=tmpByte;
                            tmpByte=toc[8]; toc[8]=toc[0xB]; toc[0xB]=tmpByte; tmpByte=toc[9]; toc[9]=toc[0xA]; toc[0xA]=tmpByte;
                            tmpByte=toc[0xC]; toc[0xC]=toc[0xF]; toc[0xF]=tmpByte; tmpByte=toc[0xD]; toc[0xD]=toc[0xE]; toc[0xE]=tmpByte;
                            tmpByte=toc[0x10]; toc[0x10]=toc[0x13]; toc[0x13]=tmpByte; tmpByte=toc[0x11]; toc[0x11]=toc[0x12]; toc[0x12]=tmpByte;
                            u32 tocVersion = *(u32 *)toc; if (tocVersion != 0 || *(u32 *)(toc+4) != 0x14)
                                Abend_Panic(sBadTocVersionMsg, tocVersion, 0, *(u32 *)(toc+4), 0x14);
                            entryPtr = toc+0x14; entryCount=0; while (entryCount < *(u32 *)(toc+0xC)) { byteSwapResEntry(entryPtr); entryPtr += 0x44; ++entryCount; }
                        }
                        if (toc != 0) {
                            if ((u32)tocFileHeader[2] != *(u32 *)(toc+8)) {
                                if (*(u32 *)(toc+0xC) == (u32)tocFileHeader[3]) {
                                    Abend_Log(sReloadingTocMsg, filename);
                                    *(u32 *)(toc+8)=tocFileHeader[2]; *(u32 *)(toc+0x10)=tocFileHeader[4];
                                    readFileOrPanic(tocHandle, toc+0x14, tocFileHeader[3]*0x44);
                                } else Abend_Log(sTocCountMismatchMsg, filename, tocFileHeader[3], *(u32 *)(toc+0xC));
                            }
                            releaseResource(toc);
                        } else Abend_Log(sReloadNoEthMsg, filename);
                    } else {
                        Abend_Log(sReloadNotASetMsg, filename);
                    }
                    closeFileHandle(&tocHandle);
                } else Abend_Log(sReloadOpenFailMsg, filename);
            } while (fileFindNext(searchHandle, filename, 0x80) != 0);
            FileFind_Close(searchHandle);
        }
        ++pattern; ++i;
    } while (i < 3);
}
#pragma pop
/* Return nonzero if the given resource path resolves to a registered entry;
   the index of the found entry is written to a throwaway local and ignored. */
/* Report whether a resource path resolves to a registered entry (the entry index is not needed). */ extern "C" s32 isResourceRegistered(char *resPath) {
    s32 entryIndex;
    return findResourceEntry(resPath, &entryIndex, 0) != 0;
}

#pragma use_lmw_stmw off
/* ResourceGet: the public resource lookup, a retrying wrapper around the
 * entry lookup of ResourceGetEntry.  Every attempt clears the load-retry flag
 * (raised by markLoadRetryAndWait when a read of the archive had to wait), asks for
 * `path`'s data carrying the type tag `dataTag` (a fourcc such as 'ETOC') and
 * stops as soon as no read error happened or the data is in hand; a failed
 * read is logged and the background-task pump (PumpSystemTasks) is run so the
 * pending load can finish - up to 10 attempts.  The last lookup result is
 * returned: the entry's data, or 0.  The four arguments after dataTag are the
 * out pointers ResourceGetEntry fills: entry id, data size, first reference and
 * newly-requested flag. */
/* ResourceGet: retrying wrapper around ResourceGetEntry - clears gLoadRetryFlag, up to 10 attempts, logging bad reads and pumping system tasks between them. */ extern "C" s32 getResourceData(s32 path, s32 dataTag, s32 outId, s32 outSize, s32 outFirstUse, s32 outNewRequest) {
    s32 result;
    s32 attempt;
    for (attempt = 0; attempt < 10; attempt++) {
        gLoadRetryFlag = 0;
        result = ResourceGetEntry(path, dataTag, outId, outSize, outFirstUse, outNewRequest);
        if (gLoadRetryFlag == 0 || result != 0)
            break;
        Abend_Log(sBadReadMsg, path);
        PumpSystemTasks();
    }
    return result;
}
#pragma push
#pragma use_lmw_stmw off
/* Walks the global resource-manager list (gResourceSetList) and calls
 * callback(entry, entry->data, manager, userData) for every loaded entry
 * (RES_ENTRY_LOADED) of every manager whose directory matches dirName --
 * every manager when dirName is NULL. Stops at the first callback returning 0. */
/* Calls callback(entry, dataTag, manager, userData) for every loaded entry of every resource set whose directory matches dirName (NULL matches all); stops when the callback returns 0. */ extern "C" void forEachResourceEntry(s32 (*callback)(void *, void *, void *, s32), s32 userData, const char *dirName) {
    s32 off;
    struct ResManager *manager;
    s32 i;
    for (manager = (struct ResManager *)gResourceSetList; manager != NULL; manager = manager->next) {
        if (dirName == 0 || stricmp((const char *)manager, dirName) == 0) {
            i = 0;
            off = 0;
            while (i < manager->entryCount) {
                struct ResEntry *entry = (struct ResEntry *)(manager->entries + off);
                if (entry->flags & RES_ENTRY_LOADED) {
                    volatile void *param = (void *)entry->dataTag;
                    if (callback(entry, (void *)param, manager, userData) == 0) return;
                }
                off += 0x44;
                i++;
            }
        }
    }
}
#pragma pop
// Drop one reference to a loaded resource object, with no release callback.
extern "C" void releaseResource(void *resource) {
    releaseResourceRef(resource, 0, 0);
}

/* Tail-call thunk: jump straight to the resource-set load request handler advanceResourceSetLoad,
   leaving its incoming r3/r4 arguments (a request and a name) in place. */
extern "C" void advanceResourceSetLoadThunk(void) {
    advanceResourceSetLoad();
}

#pragma dont_inline on
extern "C" s32 advanceResourceSetLoad(void *arg0, void *arg1) {
char *__repair_addr;

    u8 *self = (u8 *)arg0;
    s32 sum, count, value, result, temp, handle, size, done;
    s32 *record;
    void *parser;
    u8 parseBuffer[0x40];
    s32 *temp2;
__repair_addr = (char *)(self + 0xB8);


    if (*(s32 *)(__repair_addr) == 2 && streamCloseThunk(*(s32 *)(self + 0xB4)) != 0 &&
        ((u32 (*)(void *))isResourceSetLoadReady)(arg0) != 0) {
        temp2 = (s32 *)(self + 0xB4);
        closeStreamHandle(*temp2);
        *(s32 *)(self + 0xB4) = -1;
        copyRst0Header((u32 *)(self + 0x6C), (u32 *)*(void **)(self + 0xC8));
        byteSwapRst0Header((s32)(self + 0x6C));
        sum = *(s32 *)(self + 0x90) + *(s32 *)(self + 0x84);
        *(s32 *)(self + 0xA4) = 0;
        if (sum > *(s32 *)(self + 0xCC))
            Abend_Panic(lbl_8032ADF4);
        if (*(s32 *)(self + 0x78) & 1) {
            *(s32 *)(self + 0x64) = 0;
            result = ((s32 (*)(void *, void *, s32, s32))checkResTocEntries)(
                self + 4, (u8 *)*(void **)(self + 0xC8) + *(s32 *)(self + 0x84),
                *(s32 *)(self + 0xC0) - *(s32 *)(self + 0x84), *(s32 *)(self + 0x84));
        } else {
            *(s32 *)(self + 0x64) = (s32)((u8 *)*(void **)(self + 0xC8) + *(s32 *)(self + 0x84));
            result = validateResToc(self + 4, *(s32 *)(self + 0xC0) - *(s32 *)(self + 0x84),
                                 *(s32 *)(self + 0x84));
        }
        if (result != 0) {
            ((void (*)(void *))resourceLoadSuccessHook)(self + 4);
            *(s32 *)(self + 0xAC) = (s32)gResourceSetList;
            gResourceSetList = self + 4;
            *(s32 *)(self + 0xB8) = 3;
        } else {
            teardownResourceSet((s32)arg0);
            ((void (*)(void *))resourceLoadFailHook)(self + 0x24);
            value = *(s32 *)(self + 0xBC);
            *(s32 *)(self + 0xBC) = value + 1;
            loadResourceFromNameList(arg0, (s32)(self + 4), value);
        }
    }
    switch (*(s32 *)(self + 0xB8)) {
    case 2:
    {
        s32 index;

        if (*(s32 *)(self + 0xB4) != -1) {
            closeStreamHandle(*(s32 *)(self + 0xB4));
            *(s32 *)(self + 0xB4) = -1;
        }
        count = 0;
        index = 0;
        goto record_check_two;
    record_body_two:
        record = (s32 *)(*(s32 *)(self + 0x64) + index);
        if (record[0x34 / 4] & 4)
            Abend_Panic(sExtractedResNotFreedMsg, record);
        count++;
        record = (s32 *)(*(s32 *)(self + 0x64) + index);
        index += 0x44;
        record[0x34 / 4] &= ~0xF;
    record_check_two:
        if (count < *(s32 *)(self + 0x8C))
            goto record_body_two;
        if (*(s32 *)(self + 0x68) != 0)
            releaseResource((void *)*(s32 *)(self + 0x68));
        if (*(s32 *)(self + 0xA4) != 0)
            freePhysBlock(*(s32 *)(self + 0xA4));
        *(u8 *)(self + 0xB0) = 0;
        break;
    }
    case 3:
    {
        s32 index;

        logResourceUsageWarnings(self + 4);
        unlinkListNode((void **)&gResourceSetList, self + 4);
        count = 0;
        index = 0;
        goto record_check_three;
    record_body_three:
        record = (s32 *)(*(s32 *)(self + 0x64) + index);
        if (record[0x34 / 4] & 4)
            Abend_Panic(sExtractedResNotFreedMsg, record);
        count++;
        record = (s32 *)(*(s32 *)(self + 0x64) + index);
        index += 0x44;
        record[0x34 / 4] &= ~0xF;
    record_check_three:
        if (count < *(s32 *)(self + 0x8C))
            goto record_body_three;
        if (*(s32 *)(self + 0x68) != 0)
            releaseResource((void *)*(s32 *)(self + 0x68));
        if (*(s32 *)(self + 0xA4) != 0)
            freePhysBlock(*(s32 *)(self + 0xA4));
        *(u8 *)(self + 0xB0) = 0;
        break;
    }
    default:
        break;
    }
    *(s32 *)(self + 0xB8) = 1;
    *(s32 *)(self + 0xBC) = 0;
    done = 0;
    do {
        parser = ((void *(*)(void *, void *, s32))buildPrefixedPath)(arg1, parseBuffer,
                                                               *(s32 *)(self + 0xBC));
        if (!parser)
            goto func_exit;
        done = 0;
        temp = ((s32 (*)(void *, s32 *))getStreamStartSector)(parser, &size);
        if (temp != -1) {
            value = *(s32 *)(self + 0xCC);
            *(s32 *)(self + 0xC0) = value;
            if (value > *(s32 *)(self + 0xC0))
                goto parse_next;
            handle = ((s32 (*)(s32, void *, s32))StreamRead)(temp, *(void **)(self + 0xC8), value);
            *(s32 *)(self + 0xB4) = handle;
            if (handle != -1) {
                *(s32 *)(self + 0xB8) = 2;
                {
                    u8 byte;
                    u8 *source = (u8 *)arg1;
                    s32 limit = 32;
                    u8 *destination = self + 4;
                    goto copy_name_body;
                copy_name_limit:
                    limit--;
                    if (limit > 0)
                        goto copy_name_body;
                    destination[-1] = 0;
                    goto copy_name_done;
                copy_name_body:
                    byte = *source++;
                    *destination++ = byte;
                    if ((s8)byte != 0)
                        goto copy_name_limit;
                }
            copy_name_done:
                {
                    u8 byte2;
                    u8 *source2 = (u8 *)parser;
                    s32 limit2 = 64;
                    u8 *destination2 = self + 0x24;
                    goto copy_path_body;
                copy_path_limit:
                    limit2--;
                    if (limit2 > 0)
                        goto copy_path_body;
                    destination2[-1] = 0;
                    goto copy_path_done;
                copy_path_body:
                    byte2 = *source2++;
                    *destination2++ = byte2;
                    if ((s8)byte2 != 0)
                        goto copy_path_limit;
                }
            copy_path_done:
                *(s32 *)(self + 0xAC) = 0;
                *(s32 *)(self + 0x64) = 0;
                memset(self + 0x6C, 0, 0x34);
                *(s32 *)(self + 0xA0) = 1;
                done = 1;
                *(s32 *)(self + 0xA4) = 0;
                *(s32 *)(self + 0xA8) = temp;
                *(u8 *)(self + 0xB0) = 1;
                *(s32 *)(self + 0x68) = 0;
                *(u8 *)(self + 0xB1) = 0;
                *(s32 *)self = KERNEL_GetTimeMs()  + 0x1F4 + *(s32 *)(self + 0xC0) / 3000;
            }
        }
    parse_next:
        *(s32 *)(self + 0xBC) = *(s32 *)(self + 0xBC) + 1;
    } while (!done);
func_exit:
    return done;
}

/* Resource request fields used by loadResourceFromNameList (offsets into the request). */
#define LOAD_REQ_NAME_INDEX 0xBC
#define LOAD_REQ_STATUS 0xB8
#define LOAD_REQ_HANDLE 0xB4
#define LOAD_REQ_LOADED_VALUE 0xC0
#define LOAD_REQ_DIRECTORY 0xC8
#define LOAD_REQ_TIMESTAMP 0xCC
#define LOAD_REQ_NAME 0x4
#define LOAD_REQ_PATH 0x24

extern "C" s32 loadResourceFromNameList(void *request, s32 nameList, s32 arg2) {
    /* Walk the candidate-name list until one name resolves to a stream, then open it
     * and fill in the resource request (name, path, handle, status, expiry).  Returns
     * 1 once a stream has been opened and 0 if the list is exhausted; arg2 is unused. */
    s32 loaded = 0;
    s32 startSector;
    u8 *req = (u8 *)request;
    u8 ch;
    u8 *src;
    s32 remaining;
    u8 *dst;
    u8 ch2;
    s32 pathRemaining;
    u8 *pathDst;
    u8 parseBuffer[0x40];
    s32 size;
    u8 *parser;
    do {
        parser = ((u8 *(*)(void *, void *, s32))buildPrefixedPath)((void *)nameList, parseBuffer,
                                                              *(s32 *)(req + LOAD_REQ_NAME_INDEX));
        if (!parser)
            goto func_exit;
        loaded = 0;
        startSector = ((s32 (*)(void *, s32 *))getStreamStartSector)(parser, &size);
        if (startSector != -1) {
            s32 timestamp = *(s32 *)(req + LOAD_REQ_TIMESTAMP);
            *(s32 *)(req + LOAD_REQ_LOADED_VALUE) = timestamp;
            if (timestamp > *(s32 *)(req + LOAD_REQ_LOADED_VALUE))
                goto parse_next;
            s32 handle = ((s32 (*)(s32, void *, s32))StreamRead)(startSector, *(void **)(req + LOAD_REQ_DIRECTORY), timestamp);
            *(s32 *)(req + LOAD_REQ_HANDLE) = handle;
            if (handle != -1) {
                *(s32 *)(req + LOAD_REQ_STATUS) = 2;
                src = (u8 *)nameList;
                dst = req + LOAD_REQ_NAME;
                remaining = 32;
                goto copy_name_body;
            copy_name_limit:
                remaining--;
                if (remaining > 0)
                    goto copy_name_body;
                dst[-1] = 0;
                goto copy_name_done;
            copy_name_body:
                ch = *src++;
                *dst++ = ch;
                if ((s8)ch != 0)
                    goto copy_name_limit;
            copy_name_done:
                src = (u8 *)parser;
                pathDst = req + LOAD_REQ_PATH;
                pathRemaining = 64;
                goto copy_path_body;
            copy_path_limit:
                pathRemaining--;
                if (pathRemaining > 0)
                    goto copy_path_body;
                pathDst[-1] = 0;
                goto copy_path_done;
            copy_path_body:
                ch2 = *src++;
                *pathDst++ = ch2;
                if ((s8)ch2 != 0)
                    goto copy_path_limit;
            copy_path_done:
                *(s32 *)(req + 0xAC) = 0;
                *(s32 *)(req + 0x64) = 0;
                memset(req + 0x6C, 0, 0x34);
                *(s32 *)(req + 0xA0) = 1;
                loaded = 1;
                *(s32 *)(req + 0xA4) = 0;
                *(s32 *)(req + 0xA8) = startSector;
                *(u8 *)(req + 0xB0) = 1;
                *(s32 *)(req + 0x68) = 0;
                *(u8 *)(req + 0xB1) = 0;
                s32 now = KERNEL_GetTimeMs();
                *(s32 *)req = now + *(s32 *)(req + LOAD_REQ_LOADED_VALUE) / 3000 + 0x1F4;
            }
        }
    parse_next:
        *(s32 *)(req + LOAD_REQ_NAME_INDEX) = *(s32 *)(req + LOAD_REQ_NAME_INDEX) + 1;
    } while (!loaded);
func_exit:
    return loaded;
}

extern "C" s32 StreamRead(s32 arg0, s32 arg1, void *arg2);
#pragma push
#pragma scheduling invalid_target
extern "C" void fn_8012D024_old(void *arg0, s32 arg1, s32 arg2) {
    u8 sp80[0x80];
    void *parser;
    u8 sp8[8];
    u8 *path;
    s32 timestamp;
    s32 value;
    s32 result;
    u8 *source;
    u8 *destination;
    s32 limit;
    u8 byte;

    // Call buildPrefixedPath to get parser
    parser = buildPrefixedPath(arg1, (s32)sp80, *(s32 *)((u8 *)arg0 + 0xBC));

    if (parser == NULL) {
        return;
    }

    // Call getStreamStartSector to parse the record
    getStreamStartSector((s32)parser, (s32)sp8);
    result = *(s32 *)sp8;
    if (result == -1) {
        return;
    }

    // Load and store timestamp value
    value = *(s32 *)((u8 *)arg0 + 0xCC);
    *(s32 *)((u8 *)arg0 + 0xC0) = value;

    // Load handle from StreamRead
    result = StreamRead(result, *(s32 *)((u8 *)arg0 + 0xC8), NULL);
    *(s32 *)((u8 *)arg0 + 0xB4) = result;

    if (result != -1) {
        // Copy name from arg1 (pointer) to arg0+4
        source = (u8 *)arg1;
        destination = (u8 *)arg0 + 4;
        limit = 32;
        do {
            limit--;
            if (limit > 0) {
                byte = *source++;
                *destination++ = byte;
                if ((s8)byte == 0) {
                    break;
                }
            } else {
                destination[-1] = 0;
                break;
            }
        } while (1);

        // Copy path from parser to arg0+0x24
        path = (u8 *)parser;
        destination = (u8 *)arg0 + 0x24;
        limit = 64;
        do {
            limit--;
            if (limit > 0) {
                byte = *path++;
                *destination++ = byte;
                if ((s8)byte == 0) {
                    break;
                }
            } else {
                destination[-1] = 0;
                break;
            }
        } while (1);

        // Clear memory with memset
        memset((u8 *)arg0 + 0x6C, 0, 0x34);

        // Calculate timestamp
        timestamp = KERNEL_GetTimeMs();
        // timestamp += (0x57619f1 * value) >> 38 + sign correction
        s32 scaled = ((s64)0x57619f1 * (s64)value) >> 38;
        if (scaled < 0) {
            scaled++;
        }
        timestamp += (s32)scaled;
        timestamp += 0x1F4;

        *(s32 *)((u8 *)arg0 + 0) = timestamp;

        // Set some flags
        *(s32 *)((u8 *)arg0 + 0xBC) = *(s32 *)((u8 *)arg0 + 0xBC) + 1;
        *(s32 *)((u8 *)arg0 + 0xA0) = 1;
        *(s32 *)((u8 *)arg0 + 0xA4) = 0;
        *(s32 *)((u8 *)arg0 + 0xA8) = result;
        *(u8 *)((u8 *)arg0 + 0xB0) = 1;
        *(s32 *)((u8 *)arg0 + 0x68) = 0;
        *(u8 *)((u8 *)arg0 + 0xB1) = 0;
    }
}

#pragma scheduling 603
extern "C" void teardownResourceSet(s32 arg0) {
    u8 *self = (u8 *)arg0;
    s32 off;
    s32 i;
    switch (*(s32 *)(self + 0xB8)) {
    case 2:
        if (*(s32 *)(self + 0xB4) != -1) {
            closeStreamHandle(*(s32 *)(self + 0xB4));
            *(s32 *)(self + 0xB4) = -1;
        }
        for (i = 0, off = 0; i < *(s32 *)(self + 0x8C); i++, off += 0x44) {
            u32 *r = (u32 *)(*(s32 *)(self + 0x64) + off);
            if (r[0x34 / 4] & 4) {
                Abend_Panic(sExtractedResNotFreedMsg, r);
            }
            r = (u32 *)(*(s32 *)(self + 0x64) + off);
            r[0x34 / 4] &= ~0xF;
        }
        if (*(s32 *)(self + 0x68) != 0) {
            releaseResource((void *)*(s32 *)(self + 0x68));
        }
        if (*(s32 *)(self + 0xA4) != 0) {
            freePhysBlock(*(s32 *)(self + 0xA4));
        }
        *(u8 *)(self + 0xB0) = 0;
        break;
    case 3:
        logResourceUsageWarnings(self + 4);
        unlinkListNode((void **)&gResourceSetList, self + 4);
        for (i = 0, off = 0; i < *(s32 *)(self + 0x8C); i++, off += 0x44) {
            u32 *r = (u32 *)(*(s32 *)(self + 0x64) + off);
            if (r[0x34 / 4] & 4) {
                Abend_Panic(sExtractedResNotFreedMsg, r);
            }
            r = (u32 *)(*(s32 *)(self + 0x64) + off);
            r[0x34 / 4] &= ~0xF;
        }
        if (*(s32 *)(self + 0x68) != 0) {
            releaseResource((void *)*(s32 *)(self + 0x68));
        }
        if (*(s32 *)(self + 0xA4) != 0) {
            freePhysBlock(*(s32 *)(self + 0xA4));
        }
        *(u8 *)(self + 0xB0) = 0;
        *(s32 *)(self + 0xB8) = 1;
        break;
    }
}
/* Copy a load request's cached 0x34-byte RST0 header (dst) from the just-read stream
   buffer (src), 12 words at a time plus the trailing word; the caller byte-swaps dst
   in place afterwards. Used when an async set-load request finishes its stream read. */
void copyRst0Header(u32 * __restrict dst, u32 * __restrict src) {
    struct HeaderWords { s32 m[12]; };
    *(struct HeaderWords *)dst = *(const struct HeaderWords *)src;
    dst[12] = src[12];
}
#pragma pop
/* Readiness gate tested by advanceResourceSetLoad for a load request in state 2
   (LOAD_REQ_STATUS) whose stream handle (LOAD_REQ_HANDLE) reports data, before the stream is
   closed and the 13-word block header and entry table consumed. It ignores the request and
   always reports ready, so the shipped game never blocks at this gate. */
extern "C" u32 isResourceSetLoadReady(void) { return 1; }

extern "C" void pumpResourceSetLoad(s32);
extern "C" void teardownResourceSet(s32 arg0);
/* Pump the resource set's load state machine, then tear down whatever it holds. */ extern "C" void releaseStreamObject(s32 resourceSet) {
    /* Advance the object: process pending data, then clean up finished state. */
    pumpResourceSetLoad(resourceSet);
    teardownResourceSet(resourceSet);
}

#pragma push
#pragma scheduling reset
extern "C" void pumpResourceSetLoad(s32 arg0) {
    u8 *self = (u8 *)arg0;
    s32 *object = (s32 *)self;
    s32 state, value, result, index, count, limit, done;
    s32 temp, handle, size;
    s32 *record;
    u8 *data, *source, *destination, byte;
    u8 *parser;
    u8 parseBuffer[0x40];
    state = object[0xB8 / 4];
    if (state == 2 && streamCloseThunk(object[0xB4 / 4]) != 0) {
        closeStreamHandle(object[0xB4 / 4]);
        object[0xB4 / 4] = -1;
        data = *(u8 **)(self + 0xC8);
        *(s32 *)(self + 0x6C) = *(s32 *)(data + 0);
        *(s32 *)(self + 0x70) = *(s32 *)(data + 4);
        *(s32 *)(self + 0x74) = *(s32 *)(data + 8);
        *(s32 *)(self + 0x78) = *(s32 *)(data + 12);
        *(s32 *)(self + 0x7C) = *(s32 *)(data + 16);
        *(s32 *)(self + 0x80) = *(s32 *)(data + 20);
        *(s32 *)(self + 0x84) = *(s32 *)(data + 24);
        *(s32 *)(self + 0x88) = *(s32 *)(data + 28);
        *(s32 *)(self + 0x8C) = *(s32 *)(data + 32);
        *(s32 *)(self + 0x90) = *(s32 *)(data + 36);
        *(s32 *)(self + 0x94) = *(s32 *)(data + 40);
        *(s32 *)(self + 0x98) = *(s32 *)(data + 44);
        *(s32 *)(self + 0x9C) = *(s32 *)(data + 48);
        byteSwapRst0Header((s32)(self + 0x6C));
        {
            s32 sum = object[0x90 / 4] + object[0x84 / 4];
            object[0xA4 / 4] = 0;
            if (sum > object[0xCC / 4])
                Abend_Panic(lbl_8032ADF4);
        }
        if (object[0x78 / 4] & 1) {
            s32 off = object[0x84 / 4];
            u8 *base = *(u8 **)(self + 0xC8);
            s32 avail = object[0xC0 / 4] - off;
            u8 *ptr = base + off;
            object[0x64 / 4] = 0;
            result = checkResTocEntries(self + 4, ptr, avail);
        } else {
            s32 off = object[0x84 / 4];
            u8 *base = *(u8 **)(self + 0xC8);
            s32 avail = object[0xC0 / 4] - off;
            object[0x64 / 4] = (s32)(base + off);
            result = validateResToc(self + 4, avail, off);
        }
        if (result != 0) {
            ((void (*)(void *))resourceLoadSuccessHook)(self + 4);
            object[0xAC / 4] = (s32)gResourceSetList;
            gResourceSetList = self + 4;
            object[0xB8 / 4] = 3;
            return;
        }
    }
    state = object[0xB8 / 4];
    switch (state) {
    case 2:
        if (object[0xB4 / 4] != -1) {
            closeStreamHandle(object[0xB4 / 4]);
            object[0xB4 / 4] = -1;
        }
        count = 0;
        index = 0;
        goto record_check_two;
    record_body_two:
        record = (s32 *)(object[0x64 / 4] + index);
        if (record[0x34 / 4] & 4)
            Abend_Panic(sExtractedResNotFreedMsg, record);
        count++;
        record = (s32 *)(object[0x64 / 4] + index);
        value = record[0x34 / 4];
        index += 0x44;
        record[0x34 / 4] = value & ~0xF;
    record_check_two:
        if (count < object[0x8C / 4])
            goto record_body_two;
        if (object[0x68 / 4] != 0)
            releaseResource((void *)object[0x68 / 4]);
        if (object[0xA4 / 4] != 0)
            freePhysBlock(object[0xA4 / 4]);
        *(u8 *)(self + 0xB0) = 0;
        break;
    case 3:
        logResourceUsageWarnings(self + 4);
        unlinkListNode((void **)&gResourceSetList, self + 4);
        count = 0;
        index = 0;
        goto record_check_three;
    record_body_three:
        record = (s32 *)(object[0x64 / 4] + index);
        if (record[0x34 / 4] & 4)
            Abend_Panic(sExtractedResNotFreedMsg, record);
        count++;
        record = (s32 *)(object[0x64 / 4] + index);
        value = record[0x34 / 4];
        index += 0x44;
        record[0x34 / 4] = value & ~0xF;
    record_check_three:
        if (count < object[0x8C / 4])
            goto record_body_three;
        if (object[0x68 / 4] != 0)
            releaseResource((void *)object[0x68 / 4]);
        if (object[0xA4 / 4] != 0)
            freePhysBlock(object[0xA4 / 4]);
        *(u8 *)(self + 0xB0) = 0;
        break;
    }
    object[0xB8 / 4] = 1;
    ((void (*)(void *))resourceLoadFailHook)(self + 0x24);
    object[0xBC / 4]++;
    do {
        parser = ((u8 *(*)(void *, void *, s32))buildPrefixedPath)(self + 4, parseBuffer, object[0xBC / 4]);
        if (!parser)
            return;
        done = 0;
        temp = ((s32 (*)(void *, s32 *))getStreamStartSector)(parser, &size);
        if (temp != -1) {
            value = object[0xCC / 4];
            object[0xC0 / 4] = value;
            if (value > object[0xC0 / 4])
                goto parse_next;
            handle = ((s32 (*)(s32, void *, s32))StreamRead)(temp, *(void **)(self + 0xC8), value);
            object[0xB4 / 4] = handle;
            if (handle != -1) {
                source = self + 4;
                destination = source;
                object[0xB8 / 4] = 2;
                limit = 32;
                goto copy_name_body;
            copy_name_limit:
                limit--;
                if (limit > 0)
                    goto copy_name_body;
                destination[-1] = 0;
                goto copy_name_done;
            copy_name_body:
                byte = *source++;
                *destination++ = byte;
                if ((s8)byte != 0)
                    goto copy_name_limit;
            copy_name_done:
                source = parser;
                destination = self + 0x24;
                limit = 64;
                goto copy_path_body;
            copy_path_limit:
                limit--;
                if (limit > 0)
                    goto copy_path_body;
                destination[-1] = 0;
                goto copy_path_done;
            copy_path_body:
                byte = *source++;
                *destination++ = byte;
                if ((s8)byte != 0)
                    goto copy_path_limit;
            copy_path_done:
                object[0xAC / 4] = 0;
                object[0x64 / 4] = 0;
                memset(self + 0x6C, 0, 0x34);
                object[0xA0 / 4] = 1;
                done = 1;
                object[0xA4 / 4] = 0;
                object[0xA8 / 4] = temp;
                *(u8 *)(self + 0xB0) = 1;
                object[0x68 / 4] = 0;
                *(u8 *)(self + 0xB1) = 0;
                object[0] = KERNEL_GetTimeMs() + 0x1F4 + object[0xC0 / 4] / 3000;
            }
        }
    parse_next:
        object[0xBC / 4]++;
    } while (!done);
}
#pragma pop
/* Pump the resource-set load request, then map its state word (+0xB8) to a status code: 1=idle/failed->0, 2=open->1, 3=loaded->2. */ extern "C" s32 getLoadState(s32 request) {
    /* Refresh state if needed, then map the object's state (+0xB8) to a simple status code. */
    s32 state;
    pumpResourceSetLoad(request);
    state = *(s32 *)((u8 *)request + 0xB8);
    switch (state) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    default:
        return 0;
    }
}

/* Destroys the resource/object handle: refreshes and tears down its state, frees its data buffer, clears state, resets parser linkage, and releases the handle. */
/* Destroy a resource handle: pump pending set loads, tear down its state (teardownResourceSet), free the +0xC8 data block, clear +0xB8, destroy the resource-set node embedded at +4, and return the handle to the async pool. */ extern "C" void destroyResourceHandle(s32 handle) {
    if (handle != 0) {
        pumpResourceSetLoad(handle);
        teardownResourceSet(handle);
        freePhysBlock(*(s32 *)((char *)handle + 0xC8));
        *(s32 *)((char *)handle + 0xB8) = 0;
        destroyResourceSet((void *)(handle + 4), -1);
        releaseAsyncResourceSet((void *)handle);
    }
}

// --- res: mounted resource sets and their on-disc "ETOC" tables -------------
//
// gResTocManager is the external-TOC manager built by initResTocManager (0xA24 bytes):
// a pool of 0x20 mount nodes at +0x8 and the list of mounted sets at +0xA18.
// Every mounted set has a "<set>.toc" resource whose data is an ETOC block: a
// ResTocHeader followed by entryCount ResTocEntry records (byteSwapResEntry knows an
// entry's fields).  The block is written little-endian, so its words are
// byte-reversed in place the first time it is read in.

#define RES_TOC_MANAGER ((ResTocManager *)gResTocManager)
#define RES_TOC_FOURCC 0x45544F43            // 'ETOC'
#define RES_TOC_HEADER_SIZE 0x14             // ResTocHeader must be this size
#define RES_TOC_ENTRY_SIZE 0x44              // one ETOC entry
#define RES_TOC_EXT_PATH ((char *)&sTocExtSuffixB)  // ".toc"

struct ResTocMount {  // one resource set whose load is in flight, 0x50 bytes
    void *poolNext;   // 0x00: next node of the pool list it is on, free or in use (allocResTocMountNode)
    ResTocMount *next;
    s32 uses;         // 0x08: times this set has been asked for (queueResourceSetTocLoad)
    char name[0x40];  // 0x0C: resource set name, e.g. "tracks"
    void *request;    // 0x4C: createStreamBuffer request reading the set (initResTocMount)
};

struct ResTocMountList {
    ResTocMount *head;
    ResTocMount **tail;
};

struct ResTocNodePool {  // the manager's fixed pool of mount nodes, at +0x8
    ResTocMount *nodes;    // +0x00: the node array (the manager's own storage)
    s32 capacity;          // +0x04: how many nodes it holds (0x20)
    ResTocMount *inUse;    // +0x08: nodes handed out, chained at poolNext (allocResTocMountNode)
    ResTocMount *freeList; // +0x0C: nodes up for grabs, chained at poolNext
};

struct ResTocManager {
    void *vtable;              // 0x00: sEffectVTable
    u8 unk_0x4[0x4];
    ResTocNodePool pool;       // 0x08: where mount nodes come from
    u8 nodes[0xA00];           // 0x18: the 0x20 pool nodes, 0x50 bytes each
    ResTocMountList mounts;    // 0xA18: the sets being loaded, in queue order
    u8 pumping;                // 0xA20: processResLoadQueue is working the queue
};

// findResourceEntry could not find NAME (arg0) in any loaded resource table.  Ask
// every mounted set's on-disc ETOC table whether it lists NAME; if one does,
// the set is mounted but its resources have not been set yet, which is the
// "Get-Before-Wait" error the res-CRIP() message reports with the set's name.
extern "C" void reportGetBeforeWaitError(s32 resName) {
    char tocPath[128];
    s32 tocOffset;
    u8 startedLoad;
    char *nameSrc;
    s32 nameLeft;
    char *pathDst;
    char *extSrc;
    s32 extLeft;
    char *extDst;
    u8 c, c2;
    u8 swap0, swap1, swap2, swap3, swap4;
    u8 swap5, swap6, swap7, swap8, swap9;
    u32 tocVersion;
    ResTocMount *mount;
    ResTocMount *matched;
    u8 *toc;
    u32 nameIndex;
    u32 hasName;
    u32 entryIndex;
    u8 *nameEntry;
    u8 *entry;

    if (gResTocManager == 0) return;  // no external-TOC manager yet
    mount = RES_TOC_MANAGER->mounts.head;
    matched = 0;
    goto mount_test;
mount_loop:
    // tocPath = "<set name>.toc", the resource holding this set's ETOC block
    nameSrc = mount->name; pathDst = tocPath; nameLeft = sizeof(tocPath);
    goto name_copy;
name_limit:
    nameLeft -= 1;
    if (nameLeft > 0) goto name_copy;
    pathDst[-1] = 0;
    goto name_done;
name_copy:
    c = *nameSrc++; *pathDst++ = c;
    if ((s8)c != 0) goto name_limit;
name_done:
    if ((s8)*gameStrrchr(tocPath, '.') != 0) *gameStrrchr(tocPath, '.') = 0;  // cut the set name's own extension
    extDst = tocPath; extLeft = sizeof(tocPath);
    goto ext_scan_test;
ext_scan_step:
    extLeft -= 1; extDst += 1;
ext_scan_test:
    if ((s8)*extDst != 0) goto ext_scan_step;  // walk to the end of the name
    if (extLeft <= 0) goto path_ready;
    extSrc = RES_TOC_EXT_PATH;
    goto ext_copy;
ext_limit:
    extLeft -= 1;
    if (extLeft > 0) goto ext_copy;
    extDst[-1] = 0;
    goto path_ready;
ext_copy:
    c2 = *extSrc++; *extDst++ = c2;
    if ((s8)c2 != 0) goto ext_limit;
path_ready:
    mapStringCharTable(tocPath);  // map the path through the current character table
    // Read the set's ETOC resource; startedLoad is set when this call had to
    // start the read, so the block that came in is still little-endian.
    toc = (u8 *)getResourceData((s32)tocPath, RES_TOC_FOURCC, (s32)&tocOffset, 0, 0, (s32)&startedLoad);
    if (toc != 0 && startedLoad != 0) {
        // byte-reverse the ETOC header's five words
        swap0 = toc[0]; toc[0] = toc[3]; toc[3] = swap0;
        swap1 = toc[1]; toc[1] = toc[2]; toc[2] = swap1;
        swap2 = toc[4]; toc[4] = toc[7]; toc[7] = swap2;
        swap3 = toc[5]; toc[5] = toc[6]; toc[6] = swap3;
        swap4 = toc[8]; toc[8] = toc[0xB]; toc[0xB] = swap4;
        swap5 = toc[9]; toc[9] = toc[0xA]; toc[0xA] = swap5;
        swap6 = toc[0xC]; toc[0xC] = toc[0xF]; toc[0xF] = swap6;
        swap7 = toc[0xD]; toc[0xD] = toc[0xE]; toc[0xE] = swap7;
        swap8 = toc[0x10]; toc[0x10] = toc[0x13]; toc[0x13] = swap8;
        swap9 = toc[0x11]; toc[0x11] = toc[0x12]; toc[0x12] = swap9;
        tocVersion = *(u32 *)toc;
        if (tocVersion != 0 || *(u32 *)(toc + 4) != RES_TOC_HEADER_SIZE)
            Abend_Panic(sBadTocVersionMsg, tocVersion, 0, *(u32 *)(toc + 4), RES_TOC_HEADER_SIZE);

        entry = toc + RES_TOC_HEADER_SIZE; entryIndex = 0;
        goto entry_test;
entry_loop:
        byteSwapResEntry(entry);  // byte-reverse one entry
        entry += RES_TOC_ENTRY_SIZE; entryIndex += 1;
entry_test:
        if (entryIndex < *(u32 *)(toc + 0xC)) goto entry_loop;  // entryCount
    }
    nameEntry = toc + RES_TOC_HEADER_SIZE; hasName = 0; nameIndex = 0;
    goto name_test;
name_loop:
    if (stricmp((const char *)nameEntry, (const char *)resName) == 0) {
        hasName = 1; goto name_found;
    }
    nameEntry += RES_TOC_ENTRY_SIZE; nameIndex += 1;
name_test:
    if (nameIndex < *(u32 *)(toc + 0xC)) goto name_loop;
name_found:
    if (hasName != 0) matched = mount;
    releaseResource(toc);  // release the ETOC resource again
    mount = mount->next;
mount_test:
    if (mount != 0 && matched == 0) goto mount_loop;
    if (matched != 0) Abend_Panic(lbl_8032ADA0, matched->name, (const char *)resName);
}

#pragma push
#pragma scheduling invalid_target
/* Allocate and initialize the external TOC manager ("AsyncSetQ", 0xA24 bytes)
 * when the toclib object exists: give it the Effect vtable, build the free
 * chain through its 0x20 mount nodes at +0x8, reset the mount list at +0xA18,
 * register it as the "AsyncSetQueue" bg object and store it in gResTocManager. */
extern "C" void initResTocManager(void) {
    void *manager;
    s32 index;
    u32 nodeOffset;
    s32 lastIndex;
    u32 *nodes;
    u32 mountListAddr;

    if (gTocLibObject != 0) {
        manager = operatorNew(0xA24, sAsyncSetQName);
        if (manager != 0) {
            *(void **)manager = sEffectVTable;   // nw4r::ef::Effect vtable
            *(s32 *)((char *)manager + 0xC) = 0x20;   // pool.capacity: 0x20 mount nodes
            *(void ***)((char *)manager + 8) = (void **)((char *)manager + 0x18);  // pool.nodes
            *(void **)((char *)manager + 0x14) = 0;  // pool.freeList
            *(s32 *)((char *)manager + 0x10) = 0;    // pool.inUse
            index = 0;
            nodeOffset = 0;
            goto loop_test;
        loop_body:
            /* chain node[i].poolNext to node[i+1] through the pool's node array */
            nodes = *(u32 * volatile *)((char *)manager + 8);
            *(u32 *)((char *)nodes + nodeOffset) = (u32)((char *)nodes + (u32)(index + 1) * 0x50);
            nodeOffset += 0x50;
            index += 1;
        loop_test:
            lastIndex = *(s32 *)((char *)manager + 0xC) - 1;
            if (index < lastIndex) goto loop_body;
            nodes = *(u32 * volatile *)((char *)manager + 8);
            *(u32 *)((char *)nodes + (u32)lastIndex * 0x50) = 0;   // end of the free chain
            mountListAddr = (u32)manager + 0xA18;
            nodes = *(u32 * volatile *)((char *)manager + 8);
            *(u32 *)((char *)manager + 0x14) = (u32)nodes;         // pool.freeList = first node
            *(s32 *)((char *)manager + 0xA18) = 0;                 // mounts.head: nothing mounted
            *(u32 *)((char *)manager + 0xA1C) = mountListAddr;     // mounts.tail = &mounts.head
            addBgObject((s32)manager, (s32)sAsyncSetQueueName);
            *(u8 *)((char *)manager + 0xA20) = 0;                  // pumping: idle
        }
        gResTocManager = (nw4r::ef::Effect *)manager;
    }
}
#pragma pop

extern "C" s32 fn_80128668(void *);
/* Deleting destructor of a class whose destructor body is empty: free the
 * storage through operator delete when the hidden delete flag is positive (a
 * plain destructor call passes 0), then return the object pointer. */
extern "C" s32 deleteEmptyDtorObjectIfDeleting(s32 self, s32 deleteFlag) {
    if (self != 0 && deleteFlag > 0) {
        fn_80128668((void *)self);
    }
    return self;
}

extern "C" void removeBgObject(void *);
extern "C" void freePhysBlock(s32);
extern "C" void freeNewArrayBlock(s32);
extern "C" void cancelAsyncRequestStream(void *);
extern "C" void loadPoolReleaseObject(void *);
extern "C" void *memcpy(void *, const void *, u32);
extern "C" u8 sEffectVTable[];
namespace nw4r { namespace ef {
// Effect: the game's effect object.  Its vtable is sEffectVTable (+0x8 the
// deleting destructor __dt__Q34nw4r2ef6EffectFv, +0xC pumpResLoadQueue,
// +0x18 deleteEmptyDtorObjectIfDeleting); the one instance, gResTocManager, is the 0xA24-byte
// "AsyncSetQ" queue initResTocManager allocates and destroyResTocManager deletes.
class Effect {
public:
    virtual ~Effect();
};
} }
extern "C" nw4r::ef::Effect *gResTocManager;

struct Unk8012DFCCNode {
    void *unk_0x0;
    Unk8012DFCCNode *next;
    s32 unk_0x8;
    char unk_0xC[0x40];
};
struct Unk8012DFCCList {
    Unk8012DFCCNode *head;
    Unk8012DFCCNode **tail;
};


extern "C" s32 createStreamBuffer(s32, void * = 0);
#pragma dont_inline on
/* Destroy the singleton AsyncSetQ/external-TOC manager instance (gResTocManager) if present. */ extern "C" void destroyResTocManager(void) {
    /* Destroy the singleton AsyncSetQ/external-TOC manager instance (gResTocManager) if present. */
    if (gResTocManager) {
        delete gResTocManager;
        gResTocManager = 0;
    }
}

extern "C" void *__dt__Q34nw4r2ef6EffectFv(nw4r::ef::Effect *effect, s32 deleteFlag) {
    /* nw4r::ef::Effect::~Effect(): the deleting destructor CodeWarrior emits for
     * the class declared above (the "AsyncSetQ" effect object initResTocManager builds).
     * Restores the vtable pointer, drops the object's record from the effect
     * registry and frees it when the hidden delete flag is set. */
    if (effect) {
        *(void **)effect = sEffectVTable; // nw4r::ef::Effect's vtable
        removeBgObject(effect);
        if (deleteFlag > 0) fn_80128668(effect); // operator delete
    }
    return effect;
}

extern "C" void initResTocMount(void *, const char *, s32);
extern "C" void processResLoadQueue(void *);
extern "C" void appendAsyncListTail(Unk8012DFCCList *, Unk8012DFCCNode *);
extern "C" void *loadTocFile(void *, const char *);
extern "C" s32 getLoadState(s32);
extern "C" void *popQueueFront(void *);
extern "C" void restartQueuedResourceLoad(void *, s32);
extern "C" void waitForResLoadQueue(void *);
extern "C" void *allocResTocMountNode(void *);
extern "C" s32 readListSlot(s32 *);
extern "C" const char lbl_8032ACE0[];
#pragma use_lmw_stmw off
extern "C" void queueResourceSetTocLoad(s32 setName) {
    /* Queue the named resource set's external TOC ("<set>.toc") for loading:
     * reuse an existing mount and bump its use count, or allocate a fresh node
     * from the manager's pool and enqueue it. On failure fall back to the
     * ordinary resource lookup, which reports the set as not found. */
    s32 alreadyMounted;
    ResTocManager *tocManager;
    ResTocMount *mountNode;
    if (findResourceSetByName(gResourceSetList, (const char *)setName) != 0) goto not_found;
    tocManager = (ResTocManager *)gResTocManager;
    if (tocManager == 0) goto not_found;
    alreadyMounted = 0;
    mountNode = (ResTocMount *)readListSlot((s32 *)&tocManager->mounts);
    while (mountNode != 0) {
        if (stricmp(mountNode->name, (const char *)setName) == 0) {
            alreadyMounted = 1;
            mountNode->uses += 1;
            break;
        }
        mountNode = mountNode->next;
    }
    if (alreadyMounted != 0) goto check;
    Abend_Log(lbl_8032ACE0, (const char *)setName);
    mountNode = (ResTocMount *)allocResTocMountNode((ResTocNodePool *)&tocManager->pool);
    if (mountNode == 0) {
        waitForResLoadQueue(tocManager);
        mountNode = (ResTocMount *)allocResTocMountNode((ResTocNodePool *)&tocManager->pool);
    }
    if (mountNode == 0) goto check;
    initResTocMount(mountNode, (const char *)setName, (s32)loadTocFile(&tocManager->unk_0x4, (const char *)setName));
    appendAsyncListTail((Unk8012DFCCList *)&tocManager->mounts, (Unk8012DFCCNode *)mountNode);
    processResLoadQueue(tocManager);
    alreadyMounted = 1;
check:
    if (alreadyMounted == 0) {
not_found:
        ((void *(*)(const char *, void **))getOrLoadResourceSet)((const char *)setName, &gResourceSetList);
    }
}

extern "C" s32 advanceResourceSetLoad(void *, void *);
#pragma push
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Work the manager's load queue (queueResourceSetTocLoad queues a set and calls this): while
 * the set at the head has no read in flight, start one with advanceResourceSetLoad; once
 * its request has the set in memory, give the loaded resource the use count the
 * queue collected, mark it ready and retire the queue node.  Stops as soon as
 * the head stops making progress; the manager's pumping byte keeps a set that
 * finishes inside advanceResourceSetLoad from re-entering this. */
/* Work the manager's load queue: start a read for the head set when none is in flight, and retire the node once its set is in memory. */ extern "C" void processResLoadQueue(void *arg0) {
    ResTocManager *manager = (ResTocManager *)arg0;
    s32 one = 1;
    s32 zero = 0;
    ResTocMount *entry;
    s32 progress;
    s32 state;

    if (manager->pumping != 0) return;
    manager->pumping = (u8)one;
    do {
        progress = 0;
        entry = manager->mounts.head;
        if (entry != 0) {
            state = getLoadState((s32)entry->request);
            switch (state) {
            case 0:  // idle: have the request read on with this set's path list
                advanceResourceSetLoad(entry->request, entry->name);
                break;
            case 2: {  // the set is in memory: hand it the queue's use count
                void *node = findResourceSetByName(gResourceSetList, entry->name);
                *(s32 *)((u8 *)node + 0x9C) = entry->uses;  // resource use count
                *(u8 *)((u8 *)node + 0xAD) = (u8)one;       // resource is ready
                entry = manager->mounts.head;
                if (entry != 0) {
                    ResTocMount *next = entry->next;
                    manager->mounts.head = next;
                    if (next == 0) manager->mounts.tail = &manager->mounts.head;
                    entry->next = (ResTocMount *)zero;
                }
                progress = 1;
                break;
            }
            default:  // a read is still in flight: nothing more to do for now
                break;
            }
        }
    } while (progress != 0);
    manager->pumping = 0;
}
#pragma pop

/* Append a node to the tail of the async resource TOC node list. */ extern "C" void appendAsyncListTail(Unk8012DFCCList *list, Unk8012DFCCNode *node) {
    /* Append a node to the tail of an AsyncSetQ external-TOC node list. */
    *list->tail = node;
    list->tail = &node->next;
    node->next = 0;
}

/* Fill in a mount node for the resource set called `path`: copy the name into the node
   (up to 0x40 characters, terminated), start a stream read of the set of `size` bytes
   with createStreamBuffer and record it as the node's request, and mark the node in use. */
extern "C" void initResTocMount(void *obj, const char *path, s32 size) {
    ResTocMount *mount = (ResTocMount *)obj;
    const unsigned char *src = (const unsigned char *)path;
    int count = 0x40;
    char *dst = mount->name;
    unsigned char c;
    goto copy;
count_check:
    if (--count > 0)
        goto copy;
    dst[-1] = 0;
    goto done;
copy:
    c = *src++;
    *dst++ = c;
    if ((signed char)c != 0)
        goto count_check;
done:
    mount->request = (void *)createStreamBuffer(size, (void *)path);
    mount->uses = 1;
}

extern "C" void *loadTocFile(void *unused, const char *path) {
    /* Build "<path-without-ext>.toc", load that resource, byte-swap its header
     * and each entry, and return the data pointer offset by 0x80. */
    const char *originalPath = path;
    char tocPath[0x80];
    s32 dataSize;
    u8 needsByteSwap;
    s32 pathRemaining;
    char *pathDst;
    char *suffixSource;
    s32 suffixRemaining;
    char *scan;
    u8 pathChar;
    u8 suffixChar;
    void *tocData;
    u8 swapByte;
    u8 unusedByte;
    u32 entryIndex;
    u8 *tocEntry;
    void *tocEntries;
    char *dot;

    pathDst = tocPath; pathRemaining = 0x80;
    goto path_copy;
path_limit:
    pathRemaining -= 1;
    if (pathRemaining > 0) goto path_copy;
    pathDst[-1] = 0;
    goto path_done;
path_copy:
    pathChar = *path++; *pathDst++ = pathChar;
    if ((s8)pathChar != 0) goto path_limit;
path_done:
    dot = gameStrrchr(tocPath, 0x2E);
    if ((s8)*dot != 0) {
        dot = gameStrrchr(tocPath, 0x2E);
        *dot = 0;
    }
    scan = tocPath; suffixRemaining = 0x80;
    goto scan_test;
scan_step:
    suffixRemaining -= 1; scan += 1;
scan_test:
    if ((s8)*scan != 0) goto scan_step;
    if (suffixRemaining <= 0) goto path_all_done;
    suffixSource = (char *)&sTocExtSuffixB;
    goto suffix_copy;
suffix_limit:
    suffixRemaining -= 1;
    if (suffixRemaining > 0) goto suffix_copy;
    scan[-1] = 0;
    goto path_all_done;
suffix_copy:
    suffixChar = *suffixSource++; *scan++ = suffixChar;
    if ((s8)suffixChar != 0) goto suffix_limit;
path_all_done:
    mapStringCharTable(tocPath);
    tocData = (void *)getResourceData((s32)tocPath, 0x45544F43, (s32)&dataSize, 0, 0, (s32)&needsByteSwap);
    if (tocData != 0 && needsByteSwap != 0) {
        u8 *bytes = (u8 *)tocData;
        swapByte = bytes[0]; bytes[0] = bytes[3]; bytes[3] = swapByte;
        swapByte = bytes[1]; bytes[1] = bytes[2]; bytes[2] = swapByte;
        swapByte = bytes[4]; bytes[4] = bytes[7]; bytes[7] = swapByte;
        swapByte = bytes[5]; bytes[5] = bytes[6]; bytes[6] = swapByte;
        swapByte = bytes[8]; bytes[8] = bytes[0xB]; bytes[0xB] = swapByte;
        swapByte = bytes[9]; bytes[9] = bytes[0xA]; bytes[0xA] = swapByte;
        swapByte = bytes[0xC]; bytes[0xC] = bytes[0xF]; bytes[0xF] = swapByte;
        swapByte = bytes[0xD]; bytes[0xD] = bytes[0xE]; bytes[0xE] = swapByte;
        swapByte = bytes[0x10]; bytes[0x10] = bytes[0x13]; bytes[0x13] = swapByte;
        swapByte = bytes[0x11]; bytes[0x11] = bytes[0x12]; bytes[0x12] = swapByte;
        if (*(u32 *)bytes != 0 || *(u32 *)(bytes + 4) != 0x14)
            Abend_Panic(sBadTocVersionMsg, *(u32 *)bytes, 0, *(u32 *)(bytes + 4), 0x14);
        tocEntry = bytes + 0x14; entryIndex = 0;
        goto entries_test;
entries_loop:
        byteSwapResEntry(tocEntry); tocEntry += 0x44; entryIndex += 1;
entries_test:
        if (entryIndex < *(u32 *)(bytes + 0xC)) goto entries_loop;
    }
    if (tocData == 0) Abend_Panic(lbl_8032ADDC, originalPath);
    tocEntries = (void *)(*(s32 *)((char *)tocData + 0x10) + 0x80);
    releaseResource(tocData);
    return tocEntries;
}

#pragma push
#pragma scheduling invalid_target
/* Blocking drain of the external-TOC load queue: waits until the mount at the head has finished reading in, then starts the read for an idle head mount and retires completed mounts, handing each one's use count to its resource set. The pumping flag at +0xA20 keeps it from re-entering. */ extern "C" void waitForResLoadQueue(void *tocManager) {
    /* Process pending resource-load requests queued at +0xA18: wait until the current
     * request's handle is ready, then for each queued entry start loads (status 0),
     * attach completed resources (status 2) into gResourceSetList by name, or ignore others,
     * guarding re-entry with the busy flag at +0xA20. */
    u8 *manager = (u8 *)tocManager;
    void *headMount;
    void *mount;
    void *resourceSet;
    s32 state;

    headMount = *(void **)(manager + 0xA18);
    if (headMount == 0) return;
    goto check_status;
retry_status:
    PumpSystemTasks();
    KERNEL_WaitMilliseconds(0xA);
check_status:
    if (getLoadState(*(s32 *)((u8 *)headMount + 0x4C)) != 2) goto retry_status;
    if (manager[0xA20] != 0) return;
    manager[0xA20] = 1;
    do {
        headMount = 0;
        mount = (void *)readListSlot((s32 *)(manager + 0xA18));
        if (mount != 0) {
            state = getLoadState(*(s32 *)((u8 *)mount + 0x4C));
            switch (state) {
            case 0:
                restartQueuedResourceLoad((void *)*(s32 *)((u8 *)mount + 0x4C), (s32)((u8 *)mount + 0xC));
                break;
            case 2:
                resourceSet = findResourceSetByName(gResourceSetList, (const char *)((u8 *)mount + 0xC));
                *(s32 *)((u8 *)resourceSet + 0x9C) = *(s32 *)((u8 *)mount + 8);
                *(u8 *)((u8 *)resourceSet + 0xAD) = 1;
                popQueueFront(manager + 0xA18);
                headMount = (void *)1;
                break;
            default:
                break;
            }
        }
    } while (headMount != 0);
    manager[0xA20] = 0;
}
#pragma pop

/* Intrusive FIFO queue at arg0: head at +0, and tail at +4 is a pointer to the
 * last node's next field (or to the queue itself while empty). Nodes link at +4. */
#define QUEUE_TAIL    4
#define QUEUE_NODE_NEXT 4

/* Pop the front node off a queue: advance the head, reset the tail when empty, unlink the node, return it (or 0). */ extern "C" void *popQueueFront(void *head) {
    void *nextNode;
    void *front;
    void *popped;
    /* Pop the front node: advance the head, reset the tail when the queue empties,
     * clear the removed node's link, and return that node (or 0 if empty). */
    front = *(void **)head;
    popped = 0;
    if (front != 0) {
        nextNode = *(void **)((u8 *)front + QUEUE_NODE_NEXT);
        popped = front;
        *(void **)head = nextNode;
        if (nextNode == 0) {
            *(void **)((u8 *)head + QUEUE_TAIL) = head;
        }
        *(void **)((u8 *)front + QUEUE_NODE_NEXT) = 0;
    }
    return popped;
}

/* (Re)starts a queued resource request -- the handle a loader's queue node keeps
 * at +0x4C.  Runs the request's state machine once (pumpResourceSetLoad), releases
 * whatever it holds right now (teardownResourceSet), rewinds its cursor into the
 * candidate-name list (+0xBC) and starts loading from nameList again
 * (loadResourceFromNameList), which opens the first candidate that resolves.  The loader
 * calls this for a request whose status (getLoadState) is 0, i.e. one that never
 * got going. */
/* Restarts a never-started queued resource request: pumps its state machine, releases what it holds, and loads from the first candidate name again. */ extern "C" void restartQueuedResourceLoad(void *handle, s32 nameList) {
#define REQ_NAME_INDEX 0xBC /* which candidate of the name list the request is on */
    void *request = handle;
    pumpResourceSetLoad((s32)request);
    teardownResourceSet((s32)request);
    *(s32 *)((u8 *)request + REQ_NAME_INDEX) = 0;
    /* loadResourceFromNameList is prototyped with a third, unused argument; called with the
     * two it uses. */
    ((void (*)(void *, s32))loadResourceFromNameList)(request, nameList);
#undef REQ_NAME_INDEX
}

/* Take a node from the manager's mount-node pool: unlink the free-list head and push it on the in-use list, or return 0 when the pool is empty. */ extern "C" void *allocResTocMountNode(void *poolHeader) {
    ResTocNodePool *pool = (ResTocNodePool *)poolHeader;
    ResTocMount *node = pool->freeList;
    ResTocMount *result = 0;
    /* Take a mount node from the manager's node pool (its header is the pool
     * field at +0x8): unlink the head of the free list and chain it onto the
     * in-use list through the nodes' poolNext link.  Returns 0 when the pool
     * is empty; the caller then runs the load queue and asks again. */
    if (node != 0) {
        result = node;
        pool->freeList = (ResTocMount *)node->poolNext;
        node->poolNext = pool->inUse;
        pool->inUse = node;
    }
    return result;
}

/* Return the word stored at `slot` (callers read an effect's +0xA18 linked-list head with it). */
extern "C" s32 readListSlot(s32 *slot) {
    return *slot;
}

extern "C" const char sResNodeStillInFifoMsg[];
#pragma push
#pragma scheduling invalid_target
/* Releases a named resource: decrements its refcount, and when it reaches zero
 * finalizes pending/active effect entries for that name or removes the resource. */
/* Releases a named resource set: waits for it, drops its refcount, and at zero finalizes/removes its mount in the resource-TOC manager before freeing the set node. */ extern "C" void releaseResourceSet(void *resourceName) {
    s32 removed;
    s32 mount;
    s32 manager;
    s32 resourceSet;
    WaitForNamedResource((s32)resourceName);
    resourceSet = (s32)findResourceSetByName(gResourceSetList, (const char *)resourceName);
    if (resourceSet != 0 && --*(s32 *)(resourceSet + 0x9C) == 0) {
        manager = (s32)gResTocManager;
        if (manager != 0) {
            removed = 0;
            mount = readListSlot((s32 *)(manager + 0xA18));
            while (mount != 0) {
                if (stricmp((const char *)(mount + 0xC), (const char *)resourceName) == 0) {
                    waitForResourceLoad(manager, (s32)resourceName);
                    break;
                }
                mount = *(s32 *)(mount + 4);
            }
            mount = readListSlot((s32 *)(manager + 0xA18));
            while (mount != 0) {
                if (stricmp((const char *)(mount + 0xC), (const char *)resourceName) == 0) {
                    Abend_Panic(sResNodeStillInFifoMsg);
                }
                mount = *(s32 *)(mount + 4);
            }
            mount = getInUseListHead((void *)(manager + 8));
            while (mount != 0) {
                if (stricmp((const char *)(mount + 0xC), (const char *)resourceName) == 0) {
                    destroyMountRequest((void *)mount);
                    removeNodeToFreeList((void *)(manager + 8), (void *)mount);
                    removed = 1;
                    break;
                }
                mount = *(s32 *)mount;
            }
            if (removed != 0) return;
        }
        freeResourceSetNode((s32)&gResourceSetList, (void *)resourceSet);
    }
}
#pragma pop
#pragma scheduling reset

/* Unlink targetNode from the in-use list whose head sits at list+0x8 and push it
 * onto the free-list head at list+0xC; does nothing when the node is not linked. */
extern "C" void removeNodeToFreeList(void *list, void *targetNode) {
    void *node;
    s32 found;
    void **link;
    link = (void **)((u8 *)list + LIST_IN_USE_HEAD);
    found = 0;
    while ((node = *link) != 0) {
        if (node == targetNode) {
            *link = *(void **)node;
            found = 1;
            break;
        }
        link = (void **)node;
    }
    if (found == 0) return;
    *(void **)targetNode = *(void **)((u8 *)list + LIST_FREE_HEAD);
    *(void **)((u8 *)list + LIST_FREE_HEAD) = targetNode;
}

/* Tear down the resource handle at +0x4C and clear the node's handle/state fields. */
/* Release and destroy the stream resource handle at node+0x4C, then clear the handle and the node's state byte. */ extern "C" void destroyMountRequest(void *node) {
    releaseStreamObject(*(s32 *)((u8 *)node + 0x4C));
    destroyResourceHandle(*(s32 *)((u8 *)node + 0x4C));
    *(s32 *)((u8 *)node + 0x4C) = 0;
    *((u8 *)node + 0xC) = 0;
}

/* Returns the first node of the in-use list whose head pointer lives at list+0x8;
 * nodes link forward through the word at node+0 (used by releaseResourceSet). */
extern "C" s32 getInUseListHead(void *list) {
    return *(s32 *)((u8 *)list + 8);
}

  #pragma push
  #pragma scheduling invalid_target
/* Waits for the pending resource request named `name` on loader `loader` to
 * finish loading (state 2), draining the loader's request queue meanwhile, then
 * clears the resource entry's "pending" flag (+0xAD). */
/* Waits for a named pending resource request to finish loading, draining the loader's request queue as completions arrive, then clears the resource entry's pending flag. */ extern "C" void waitForResourceLoad(s32 loader, s32 name) {
    u8 *self = (u8 *)loader;
    s32 start, deadline, now, done;
    void *entry;
    void *resEntry;
    u8 *req;
    for (req = *(u8 **)(self + 0xA18); req != 0; req = *(u8 **)(req + 4)) {
        if (stricmp((const char *)name, (const char *)(req + 0xC)) == 0) {
            start = KERNEL_GetTimeMs();
            deadline = start + 0x7D0;
            while (getLoadState(*(s32 *)(req + 0x4C)) != 2) {
                PumpSystemTasks();
                KERNEL_WaitMilliseconds(0xA);
                now = KERNEL_GetTimeMs();
                if (now > deadline) {
                    Abend_Log(lbl_8032AD88, (const char *)(req + 0xC));
                    deadline = now + 0x7D0;
                }
            }
            if (self[0xA20] == 0) {
                self[0xA20] = 1;
                do {
                    done = 0;
                    entry = (void *)readListSlot((s32 *)(self + 0xA18));
                    if (entry != 0) {
                        switch (getLoadState(*(s32 *)((u8 *)entry + 0x4C))) {
                        case 0:
                            restartQueuedResourceLoad((void *)*(s32 *)((u8 *)entry + 0x4C), (s32)((u8 *)entry + 0xC));
                            break;
                        case 2:
                            resEntry = findResourceSetByName(gResourceSetList, (const char *)((u8 *)entry + 0xC));
                            *(s32 *)((u8 *)resEntry + 0x9C) = *(s32 *)((u8 *)entry + 8);
                            *(u8 *)((u8 *)resEntry + 0xAD) = 1;
                            popQueueFront(self + 0xA18);
                            done = 1;
                            break;
                        }
                    }
                } while (done != 0);
                self[0xA20] = 0;
            }
            Abend_Log(lbl_8032AD6C, (const char *)(req + 0xC), KERNEL_GetTimeMs() - start);
            break;
        }
    }
    resEntry = findResourceSetByName(gResourceSetList, (const char *)name);
    if (resEntry != 0) {
        *(u8 *)((u8 *)resEntry + 0xAD) = 0;
    } else {
        Abend_Log(lbl_8032AD2C, (const char *)name);
    }
}
  #pragma pop

extern "C" const char lbl_8032AD2C[];
extern "C" const char lbl_8032AD6C[];
extern "C" const char lbl_8032AD88[];
#pragma push
#pragma scheduling invalid_target
/* Wait for the named resource to finish loading (pumping system tasks, 2s
 * timeout), then clear its resource set's pending flag. */
extern "C" void WaitForNamedResource(s32 resName) {
    #pragma opt_common_subs off
    #pragma opt_strength_reduction off
    s32 deadline;
    void *node;
    nw4r::ef::Effect *effect;
    s32 startMs;
    s32 nowMs;

    effect = gResTocManager;

    if (effect == 0) return;
    node = (void *)readListSlot((s32 *)((u8 *)effect + 0xA18));
    while (node != 0) {
        if (stricmp((const char *)resName,
                    (const char *)((u8 *)node + 0xC)) == 0) {
            startMs = KERNEL_GetTimeMs();
            deadline = startMs + 0x7D0;
            while (getLoadState(*(s32 *)((u8 *)node + 0x4C)) != 2) {
                PumpSystemTasks();
                KERNEL_WaitMilliseconds(0xA);
                nowMs = KERNEL_GetTimeMs();
                if (nowMs > deadline) {
                    Abend_Log(lbl_8032AD88, (const char *)((u8 *)node + 0xC));
                    deadline = nowMs + 0x7D0;
                }
            }
            processResLoadQueue(effect);
            Abend_Log(lbl_8032AD6C,
                      (const char *)((u8 *)node + 0xC),
                      KERNEL_GetTimeMs() - startMs);
            break;
        }
        node = *(void **)((u8 *)node + 4);
    }
    {
        void *found = findResourceSetByName(gResourceSetList, (const char *)resName);
        if (found != 0) {
            *(u8 *)((u8 *)found + 0xAD) = 0;
            return;
        }
    }
    Abend_Log(lbl_8032AD2C, (const char *)resName);
}
#pragma pop

extern "C" s32 isResourceSetRegistered(s32 dirName) {
    /* Return nonzero if a resource set with this directory name is already
       registered in the global resource-manager list (gResourceSetList). */
    return findResourceSetByName(gResourceSetList, (const char *)dirName) != 0;
}

/* Ensures the resource named by arg0 is loaded via the external-TOC manager: locates its owning set/mount, then waits for that resource to become ready. */
/* Ensures the resource named by resourcePath is loaded through the external-TOC manager: looks its entry up, finds its owning set/mount on a miss, then waits until the resource is ready. */ extern "C" void ensureResourceLoaded(s32 resourcePath) {
    s32 entryIndex;
    s32 foundEntry;
    s32 arg = resourcePath;
    nw4r::ef::Effect *entry = gResTocManager;
    if (entry != 0) {
        foundEntry = ((s32 (*)(s32, s32 *, s32))findResourceEntry)(resourcePath, &entryIndex, 3);
        if (foundEntry == 0) {
            foundEntry = findResourceOwningMount((s32)entry, arg);
            if (foundEntry != 0)
                waitForResourceLoad((s32)entry, foundEntry + 0xC);
        } else {
            waitForResourceLoad((s32)entry, foundEntry);
        }
    }
}

// Which mounted resource set owns the resource name arg1?  Walks arg0's mount
// list the way reportGetBeforeWaitError does - "<set>.toc" read as an ETOC block, its header
// and entries byte-reversed if the read just brought it in - and returns the
// mount whose table lists arg1 (ensureResourceLoaded reports the set by its name at
// +0xC), or 0 when no mounted set has it.
/* Find which mounted external-TOC set owns a named resource: build each set's .toc path, load and byte-swap its ETOC table when freshly read, then search the entries for the name and return the owning mount (or 0). */ extern "C" s32 findResourceOwningMount(s32 manager, s32 resName) {
    char tocPath[128];
    s32 tocOffset;
    u8 startedLoad;
    char *nameSrc;
    s32 nameLeft;
    char *pathDst;
    char *extSrc;
    s32 extLeft;
    char *extDst;
    u8 c, c2;
    u8 swap0, swap1, swap2, swap3, swap4;
    u8 swap5, swap6, swap7, swap8, swap9;
    u32 tocVersion;
    u8 *toc;
    ResTocMount *matched;
    ResTocMount *mount;
    u32 nameIndex;
    u32 hasName;
    u32 entryIndex;
    u8 *nameEntry;
    u8 *entry;

    mount = ((ResTocManager *)manager)->mounts.head;
    matched = 0;
    goto mount_test;
mount_loop:
    // tocPath = "<set name>.toc", the resource holding this set's ETOC block
    nameSrc = mount->name; pathDst = tocPath; nameLeft = sizeof(tocPath);
    goto name_copy;
name_limit:
    nameLeft -= 1;
    if (nameLeft > 0) goto name_copy;
    pathDst[-1] = 0;
    goto name_done;
name_copy:
    c = *nameSrc++; *pathDst++ = c;
    if ((s8)c != 0) goto name_limit;
name_done:
    if ((s8)*gameStrrchr(tocPath, '.') != 0) *gameStrrchr(tocPath, '.') = 0;  // cut the set name's own extension
    extDst = tocPath; extLeft = sizeof(tocPath);
    goto ext_scan_test;
ext_scan_step:
    extLeft -= 1; extDst += 1;
ext_scan_test:
    if ((s8)*extDst != 0) goto ext_scan_step;  // walk to the end of the name
    if (extLeft <= 0) goto path_ready;
    extSrc = RES_TOC_EXT_PATH;
    goto ext_copy;
ext_limit:
    extLeft -= 1;
    if (extLeft > 0) goto ext_copy;
    extDst[-1] = 0;
    goto path_ready;
ext_copy:
    c2 = *extSrc++; *extDst++ = c2;
    if ((s8)c2 != 0) goto ext_limit;
path_ready:
    mapStringCharTable(tocPath);  // map the path through the current character table
    // Read the set's ETOC resource; startedLoad is set when this call had to
    // start the read, so the block that came in is still little-endian.
    toc = (u8 *)getResourceData((s32)tocPath, RES_TOC_FOURCC, (s32)&tocOffset, 0, 0, (s32)&startedLoad);
    if (toc != 0 && startedLoad != 0) {
        // byte-reverse the ETOC header's five words
        swap0 = toc[0]; toc[0] = toc[3]; toc[3] = swap0;
        swap1 = toc[1]; toc[1] = toc[2]; toc[2] = swap1;
        swap2 = toc[4]; toc[4] = toc[7]; toc[7] = swap2;
        swap3 = toc[5]; toc[5] = toc[6]; toc[6] = swap3;
        swap4 = toc[8]; toc[8] = toc[0xB]; toc[0xB] = swap4;
        swap5 = toc[9]; toc[9] = toc[0xA]; toc[0xA] = swap5;
        swap6 = toc[0xC]; toc[0xC] = toc[0xF]; toc[0xF] = swap6;
        swap7 = toc[0xD]; toc[0xD] = toc[0xE]; toc[0xE] = swap7;
        swap8 = toc[0x10]; toc[0x10] = toc[0x13]; toc[0x13] = swap8;
        swap9 = toc[0x11]; toc[0x11] = toc[0x12]; toc[0x12] = swap9;
        tocVersion = *(u32 *)toc;
        if (tocVersion != 0 || *(u32 *)(toc + 4) != RES_TOC_HEADER_SIZE)
            Abend_Panic(sBadTocVersionMsg, tocVersion, 0, *(u32 *)(toc + 4), RES_TOC_HEADER_SIZE);

        entry = toc + RES_TOC_HEADER_SIZE; entryIndex = 0;
        goto entry_test;
entry_loop:
        byteSwapResEntry(entry);  // byte-reverse one entry
        entry += RES_TOC_ENTRY_SIZE; entryIndex += 1;
entry_test:
        if (entryIndex < *(u32 *)(toc + 0xC)) goto entry_loop;  // entryCount
    }
    // does this set's table have an entry named arg1?
    nameEntry = toc + RES_TOC_HEADER_SIZE; hasName = 0; nameIndex = 0;
    goto name_test;
name_loop:
    if (stricmp((const char *)nameEntry, (const char *)resName) == 0) {
        hasName = 1; goto name_found;
    }
    nameEntry += RES_TOC_ENTRY_SIZE; nameIndex += 1;
name_test:
    if (nameIndex < *(u32 *)(toc + 0xC)) goto name_loop;
name_found:
    if (hasName != 0) matched = mount;
    releaseResource(toc);  // release the ETOC resource again
    mount = mount->next;
mount_test:
    if (mount != 0 && matched == 0) goto mount_loop;
    return (s32)matched;
}

// One prefetch slot of a ResourceStream, 0x10 bytes.
struct ResourceStreamEntry {
    s32 buffer;              // +0x00 where the chunk lands in the stream's buffer
    void *request;           // +0x04 async read of the chunk (startStreamTransfer/completeStreamRead)
    s32 position;            // +0x08 file offset the chunk was read from
    s32 state;               // +0x0C StreamSlotState
};

// What a prefetch slot is doing.
enum StreamSlotState {
    STREAM_SLOT_FREE = 0,    // holds nothing
    STREAM_SLOT_READING = 1, // the disc read of the chunk is running
    STREAM_SLOT_READY = 2    // the chunk is in memory and can be read from
};

#define STREAM_SLOT_COUNT 2  // prefetch slots in a ResourceStream

// Double-buffered streaming reader over a resource file ("ResourceStream"), 0x2C
// bytes. The slots read the file ahead in chunks of `size` bytes into the buffer
// of 2 * size bytes made by createResourceStream; runResourceStreamPrefetch runs the machine each frame
// and readResourceStream takes bytes out of a ready chunk at `boundary`.
struct ResourceStream {
    s32 size;                                  // +0x00 bytes of the file one slot holds
    ResourceStreamEntry entries[STREAM_SLOT_COUNT];  // +0x04 the prefetch slots
    s32 limit;                                 // +0x24 size of the streamed file
    s32 boundary;                              // +0x28 offset the reader has reached
};

// Heap-name tags operatorNew/operatorNewArray record with an allocation (strings in .sdata).
#define RES_STREAM_HEAP      ((void *)&lbl_805599C8)  // "resbuf": the stream object
#define RES_STREAM_DATA_HEAP ((void *)&lbl_805599D0)  // "resbufb": its read-ahead buffer

/* Create a ResourceStream whose read-ahead buffer holds two `chunkSize` chunks, one per prefetch slot, and zero its bookkeeping. */ extern "C" ResourceStream *createResourceStream(s32 chunkSize) {
    /* Allocate and clear a ResourceStream that reads a resource file ahead in
       chunks of `chunkSize`: the object comes from the "resbuf" heap and its
       double buffer (2 * chunkSize bytes, 0x80-aligned) from "resbufb", with
       slot 1's buffer starting where slot 0's chunk lands. */
    s32 chunkBytes = chunkSize;
    ResourceStream *stream = (ResourceStream *)operatorNew(sizeof(ResourceStream), RES_STREAM_HEAP);
    memset(stream, 0, sizeof(ResourceStream));
    stream->size = chunkBytes;
    setHeapPendingSize(0x80);  // align the next allocation to 0x80
    s32 bufferBase = (s32)operatorNewArray(chunkBytes << 1, RES_STREAM_DATA_HEAP);
    stream->entries[0].request = 0;
    stream->entries[0].buffer = bufferBase;
    stream->entries[0].state = 0;
    stream->entries[1].request = 0;
    stream->entries[1].buffer = bufferBase + chunkBytes;
    stream->entries[1].state = 0;
    stream->boundary = 0;
    stream->limit = 0;
    return stream;
}

extern "C" void destroyResourceStream(void *object) {
    /* Delete a ResourceStream: cancel and release the async read of each of the
       two prefetch slots, free the shared read-ahead buffer, then free the object. */
    ResourceStream *stream = (ResourceStream *)object;
    s32 index;
    for (index = 0; index < STREAM_SLOT_COUNT; index++) {
        ResourceStreamEntry *entry = &stream->entries[index];
        if (entry->request) {
            cancelAsyncRequestStream(entry->request);
            loadPoolReleaseObject(entry->request);
            entry->request = 0;
        }
    }
    freeNewArrayBlock(stream->entries[0].buffer);
    fn_80128668(object);
}

extern "C" s32 openResourceStream(s32, s32, s32);
extern "C" s32 getResourceSizeAligned(void *);
extern "C" void runResourceStreamPrefetch(void *);
/* (Re)start a ResourceStream on a resource file: reset both prefetch slots (cancel and release any active request), reset the read boundary, open the resource (path, typeTag) into both slots recording its id and 0x800-aligned size, then kick the prefetch machine; returns 0 if the resource cannot be opened, otherwise 1. */
extern "C" s32 startResourceStream(void *arg0, s32 path, s32 typeTag, s32 *idOut, s32 unusedArg) {
    s32 *slot;
    s32 *slots = (s32 *)((char *)arg0 + 4);
    s32 slotIndex;
    s32 initIndex;
    s32 handle;
    for (slot = slots, initIndex = 0; initIndex < 2; initIndex++, slot += 4) {
        if (slot[1]) {
            cancelAsyncRequestStream((void *)slot[1]);
            loadPoolReleaseObject((void *)slot[1]);
            slot[1] = 0;
            slot[3] = 0;
        }
    }
    *(s32 *)((char *)arg0 + 0x28) = 0;
    for (slotIndex = 0; slotIndex < 2; slotIndex++, slots += 4) {
        handle = openResourceStream(path, typeTag, (s32)idOut);
        slots[1] = handle;
        if (!handle) return 0;
        *(s32 *)((char *)arg0 + 0x24) = getResourceSizeAligned((void *)handle);
    }
    runResourceStreamPrefetch(arg0);
    return 1;
}

/* Return the stream's boundary: the file offset the read-ahead reader has reached. */
extern "C" s32 getResourceStreamBoundary(ResourceStream *stream) {
    return stream->boundary;
}

extern "C" s32 completeStreamRead(void *, s32 *);
extern "C" void startStreamTransfer(void *, s32, s32, s32);
#pragma push
#pragma scheduling invalid_target
extern "C" void runResourceStreamPrefetch(void *streamObj) {
    // Run the ResourceStream prefetch machine once: retire the reads that have
    // finished, then give every free or already-read-past slot the next chunk of
    // the file, reading it into that slot's half of the stream buffer.
    ResourceStream *stream = (ResourceStream *)streamObj;
    ResourceStreamEntry *slot = stream->entries;
    ResourceStreamEntry *scan = slot;
    s32 i;
    s32 j;
    s32 end = stream->boundary;  // file offset just past the chunks held in memory
    s32 state;
    s32 pos;
    s32 len;
    s32 request;

    // a slot whose disc read finished is now readable; find the end of the held range
    for (i = 0; i < STREAM_SLOT_COUNT; i++, scan++) {
        state = scan->state;
        if (state != STREAM_SLOT_FREE) {
            if (state == STREAM_SLOT_READING && completeStreamRead(scan->request, 0))
                scan->state = STREAM_SLOT_READY;
            pos = scan->position + stream->size;
            if (pos > end)
                end = pos;
        }
    }

    j = 0;
    scan = 0;  // null, stored as the FREE state below
    for (; j < STREAM_SLOT_COUNT; j++, slot++) {
        state = slot->state;
        if (state != STREAM_SLOT_FREE)
            goto check_state;
        if (slot->request != 0)  // a slot the file was just opened into
            goto fill_slot;
check_state:
        if (state != STREAM_SLOT_READY)
            goto next_slot;  // still reading
        pos = slot->position + stream->size;
        if (pos >= stream->boundary)
            goto next_slot;  // the reader has not passed this chunk yet
fill_slot:
        slot->position = end;
        pos = end;
        len = stream->size;
        end += len;
        request = len;
        if (pos + len > stream->limit)
            request = stream->limit - pos;  // the last chunk is short
        if (request > 0) {
            startStreamTransfer(slot->request, slot->buffer, request, pos);
            slot->state = STREAM_SLOT_READING;
        } else {
            slot->state = (s32)scan;  // nothing left to read: the slot goes free
        }
next_slot:
        ;
    }
}
#pragma pop

/* Reads `length` bytes from a ResourceStream if a READY slot's chunk covers the
   boundary: 0 when the read would reach the file's limit or no ready chunk holds
   the boundary; otherwise copies out of that slot's buffer, advances the boundary
   and returns 1. */
extern "C" s32 readResourceStream(ResourceStream *stream, void *dst, s32 length) {
    s32 pos = stream->boundary;
    ResourceStreamEntry *slot;
    s32 i;
    if (pos + length >= stream->limit) return 0;
    for (i = 0, slot = stream->entries; i < STREAM_SLOT_COUNT; i++, slot++) {
        s32 start;
        if (slot->state != STREAM_SLOT_READY) continue;
        start = slot->position;
        if (pos >= start && pos < start + stream->size) {
            memcpy(dst, (u8 *)slot->buffer + (pos - start), length);
            stream->boundary += length;
            return 1;
        }
    }
    return 0;
}

extern "C" s32 getLoadState(s32);
#pragma scheduling invalid_target
/* Pumps queued resource requests on this manager: starts idle requests, attaches
 * completed resource sets into the global list with the uses the queue collected,
 * and pops the finished mounts, guarded by the pumping byte at +0xA20. */
extern "C" void pumpResLoadQueue(void *arg0) {
    ResTocManager *manager = (ResTocManager *)arg0;
    if (manager->pumping == 0) {
        s32 one = 1;
        s32 done;
        manager->pumping = (u8)one;
        do {
            done = 0;
            ResTocMount *mount = (ResTocMount *)readListSlot((s32 *)&manager->mounts);
            if (mount != 0) {
                s32 state = getLoadState((s32)mount->request);
                switch (state) {
                case 0:  // idle: have the request read on with this set's path list
                    restartQueuedResourceLoad(mount->request, (s32)mount->name);
                    break;
                case 2: {  // the set is in memory: hand it the queue's use count
                    void *resourceSet = findResourceSetByName(gResourceSetList, mount->name);
                    *(s32 *)((u8 *)resourceSet + 0x9C) = mount->uses;
                    *(u8 *)((u8 *)resourceSet + 0xAD) = (u8)one;
                    popQueueFront(&manager->mounts);
                    done = 1;
                    break;
                }
                default:  // a read is still in flight: nothing more to do for now
                    break;
                }
            }
        } while (done != 0);
        manager->pumping = 0;
    }
}
#pragma scheduling on
extern "C" void Abend_Log(const char *, ...);
extern "C" void Abend_Panic(const char *, ...);
extern "C" s32 releaseResourceRef(void *arg0, void *arg1, s32 arg2);
extern "C" void releaseResourceSetStub(void *);
extern "C" s32 fn_80128668(void *);
extern "C" const char sTocResName[];
extern "C" const char sSetNeverUnloadedMsg[];
extern "C" const char sSetsRemainLoadedMsg[];
extern "C" const char sUnknownResourceName[];
extern "C" s32 gTocLibObject;
extern "C" s8 gResourceSystemActive;
extern "C" void *gResourceSetList;

extern "C" s32 releaseResourceRef(void *arg0, void *arg1, s32 arg2);

/* Thin C-linkage alias forwarding to the refcounted resource release releaseResourceRef. */
/* C-linkage alias that forwards to releaseResourceRef, dropping one reference on a loaded resource entry. */ extern "C" s32 releaseResourceEntry(void *ownerPtr, void *onRelease, s32 releaseArg) {
    return releaseResourceRef(ownerPtr, onRelease, releaseArg);
}

#pragma scheduling invalid_target
extern "C" void shutdownResourceSystem(void) {
    /* Resource subsystem shutdown: destroy the TOC/async managers, release the
     * TOC resource, then report any resource sets still loaded as fatal. */
    ResManager *remainingSet;
    s32 tocLibObject;

    destroyResTocManager();
    destroySharedPool();
    tocLibObject = gTocLibObject;
    if (tocLibObject != 0) {
        releaseResourceSetStub((void *)sTocResName);
        fn_80128668((void *)tocLibObject);
    }
    remainingSet = (ResManager *)gResourceSetList;
    gTocLibObject = 0;
    gResourceSystemActive = 0;
    if (remainingSet != NULL) {
        while (remainingSet != NULL) {
            Abend_Log(sSetNeverUnloadedMsg, (void *)remainingSet, remainingSet->useCount);
            remainingSet = remainingSet->next;
        }
        Abend_Panic(sSetsRemainLoadedMsg);
    }
}
/* Return the resource name recorded in the node header of a resource pointer (name at -8, resource tag 0x4D474921 at -4), or "res:unknown" when the tag does not match. */ extern "C" void *getResourceNodeName(void *resource) {
    /* Resource name for the diagnostic dump: the name recorded in the node header
     * at -8, or "res:unknown" when the tag at -4 is not the resource tag 0x4D474921. */
    void *name = (void *)&sUnknownResourceName;

    if (resource != NULL &&
        (u32)(*(u32 *)((u8 *)resource - 4) - 0x4D470000) == 0x4921U) {
        name = *(void **)((u8 *)resource - 8);
    }
    return name;
}

extern "C" const char STR_ASYNC_RESOURCE_POOL[];
extern "C" const char STR_RESOURCE_TYPE_MISMATCH[];
#pragma scheduling reset
/* Open an async resource stream: find path's entry with the requested type tag,
 * write its id to *outId and return an "AsyncResource" request holding the entry
 * and its manager; on a tag mismatch log "ResourceGetStream" and return 0. */
/* Open an async resource stream for path with the expected type tag: write the entry's id to *idOut and return an 0x18-byte "AsyncResource" request bound to the entry and its manager; a type mismatch logs "ResourceGetStream: type mismatch" and returns 0. */ extern "C" s32 openResourceStream(s32 path, s32 typeTag, s32 idOut) {
    long entryIndex;
    long request = 0;
    struct ResManager *manager;
    struct ResEntry *entry;

    manager = (struct ResManager *)((struct ResManager *(*)(s32, s32 *, s32))findResourceEntry)(path, &entryIndex, 1);
    if (manager != 0) {
        entry = (struct ResEntry *)(manager->entries + entryIndex * 0x44);
        if (entry->dataTag == (u32)typeTag) {
            *(s32 *)idOut = entry->id;
            register void *newRequest = allocAsyncResource(0x18, (void *)STR_ASYNC_RESOURCE_POOL);
            volatile s32 *fields = (volatile s32 *)newRequest;
            if (newRequest != 0) {
                fields[ASYNC_REQ_HANDLE] = -1;
                fields[ASYNC_REQ_DATA] = 0;
                fields[ASYNC_REQ_ENTRY] = 0;
                fields[ASYNC_REQ_MANAGER] = 0;
                fields[ASYNC_REQ_UNUSED] = 0;
                fields[ASYNC_REQ_MAGIC] = ASYNC_RESOURCE_MAGIC;
            }
            fields[ASYNC_REQ_ENTRY] = (s32)entry;
            request = (s32)newRequest;
            fields[ASYNC_REQ_MANAGER] = (s32)manager;
        } else {
            u8 wantedTag[5];
            u8 entryTag[5];
            u8 tagByte0;
            u8 tagByte1;
            *(u32 *)wantedTag = (u32)typeTag;
            tagByte0 = wantedTag[0];
            wantedTag[0] = wantedTag[3];
            wantedTag[3] = tagByte0;
            tagByte1 = wantedTag[1];
            wantedTag[1] = wantedTag[2];
            wantedTag[2] = tagByte1;
            wantedTag[4] = 0;
            *(u32 *)entryTag = entry->dataTag;
            tagByte0 = entryTag[0];
            entryTag[0] = entryTag[3];
            entryTag[3] = tagByte0;
            tagByte1 = entryTag[1];
            entryTag[1] = entryTag[2];
            entryTag[2] = tagByte1;
            entryTag[4] = 0;
            Abend_Log(STR_RESOURCE_TYPE_MISMATCH, wantedTag, entryTag);
        }
    }
    return request;
}
/* Return the 0x800-aligned size of an open resource: round_up(base + size) - round_down(base). */
/* Return the 0x800-aligned size of an open resource request: its entry's archive offset plus the manager data offset and entry size, rounded up, minus the rounded-down base. */ extern "C" s32 getResourceSizeAligned(void *request) {
#define ALIGN_UP 0x7FF        /* round-up addend */
#define ALIGN_MASK 0xFFFFF800 /* ~0x7FF */
    s32 base;
    void *entry;
    entry = *(void **)((u8 *)request + 4);
    base = *(s32 *)((u8 *)entry + 0x2C) +
           *(s32 *)((u8 *)*(void **)((u8 *)request + 8) + 0x80);
    return ((base + *(s32 *)((u8 *)entry + 0x28) + ALIGN_UP) & ALIGN_MASK) -
           (base & ALIGN_MASK);
#undef ALIGN_MASK
#undef ALIGN_UP
}

extern "C" s32 StreamRead(s32, s32, void *);
extern "C" const char sAlreadyResidentMsg[];
/* Start an async stream read of the entry's chunk (sector = manager stream base + absolute offset / 2048), or, if the entry is already loaded, log it, memcpy the resident data into dst and finish the request with handle -1. */ extern "C" void startStreamTransfer(void *request, s32 dst, s32 maxBytes, s32 fileOffset) {
    void *manager;
    void *entry = *(void * volatile *)((u8 *)request + 4);
    void *entryReload;
    s32 absoluteOffset;
    s32 archiveOffset;
    if ((*(volatile u32 *)((u8 *)entry + 0x34) & 8) == 0) {
        entryReload = *(void * volatile *)((u8 *)request + 4);
        manager = *(void * volatile *)((u8 *)request + 8);
        archiveOffset = fileOffset + *(volatile s32 *)((u8 *)entryReload + 0x2C);
        manager = (void *)*(volatile s32 *)((u8 *)manager + 0x80);
        absoluteOffset = (s32)manager + archiveOffset;
        manager = *(void * volatile *)((u8 *)request + 8);
        *(s32 *)((u8 *)request + 0xC) = ((s32 (*)(s32, s32, s32, s32))StreamRead)(
            *(volatile s32 *)((u8 *)manager + 0xA4) + absoluteOffset / 2048, dst, maxBytes, fileOffset);
        *(s32 *)((u8 *)request + 0x10) = dst + (absoluteOffset & 0x7FF);
        *(s32 *)((u8 *)request + 0x14) = maxBytes;
    } else {
        Abend_Log(sAlreadyResidentMsg, entry);
        entry = *(void * volatile *)((u8 *)request + 4);
        memcpy((void *)dst, (void *)(*(u32 *)((u8 *)entry + 0x3C) + 8), *(u32 *)((u8 *)entry + 0x28));
        *(s32 *)((u8 *)request + 0x10) = dst;
        *(s32 *)((u8 *)request + 0xC) = -1;
        *(s32 *)((u8 *)request + 0x14) = maxBytes;
    }
}

#pragma push
#pragma use_lmw_stmw off
/* Finish an async resource read: close any live stream handle, then if data was loaded, check it against the entry's recorded size/CRC and return the data (optionally writing the size to outValue); on CRC mismatch, log an error and restart the transfer for that block. */ extern "C" s32 completeStreamRead(void *request, s32 *outValue) {
    /* Fetch an async resource: drop any live handle, then if loaded data exists compare its CRC
       against the value recorded in the resource entry; return the data on success (optionally
       writing the entry's +0x28 value to outValue), or log a CRC error and reset the request. */
    void *resource;
    s32 result = 0;
    s32 streamHandle;
    void *loadedData;
    streamHandle = *(s32 *)((char *)request + 0xC);
    if (streamHandle != -1 && streamCloseThunk(streamHandle)) {
        closeStreamHandle(*(s32 *)((char *)request + 0xC));
        *(s32 *)((char *)request + 0xC) = -1;
    }
    streamHandle = *(s32 *)((char *)request + 0xC);
    if (streamHandle == -1 && (loadedData = *(void **)((char *)request + 0x10)) != 0) {
        resource = *(void **)((char *)request + 4);
        if (*(s32 *)((char *)request + 0x14) < *(s32 *)((char *)resource + 0x28) ||
            *(u32 *)((char *)resource + 0x30) == ((u32 (*)(void *, s32))computeCRC32)(loadedData, *(s32 *)((char *)resource + 0x28))) {
            result = *(s32 *)((char *)request + 0x10);
            if (outValue) *outValue = *(s32 *)((char *)resource + 0x28);
        } else {
            Abend_Log(lbl_8032AC68, resource);
            startStreamTransfer(request, *(s32 *)((char *)request + 0x10) -
                ((*(s32 *)((char *)*(void **)((char *)request + 4) + 0x2C) +
                  *(s32 *)((char *)*(void **)((char *)request + 8) + 0x80)) & 0x7FF),
                *(s32 *)((char *)request + 0x14), 0);
        }
    }
    return result;
}
#pragma pop
extern "C" void closeStreamHandle(s32);
extern "C" u8 sAsyncResourceSetPoolName[];
/* Cancels the active stream read on an async request, if any, and clears its handle and data pointer. */
extern "C" void cancelAsyncRequestStream(void *request) {
    s32 handle = *(s32 *)((u8 *)request + ASYNC_REQ_HANDLE * 4);
    if (handle != -1) {
        closeStreamHandle(handle);
        *(s32 *)((u8 *)request + ASYNC_REQ_HANDLE * 4) = -1;
        *(s32 *)((u8 *)request + ASYNC_REQ_DATA * 4) = 0;
    }
}

/* Releases an active load if present, resets the load request fields, and tags it as freed. */
extern "C" void loadPoolReleaseObject(void *object) {
    /* Free an async resource request: cancel the stream read it still owns, then clear its
     * entry/manager/handle/data fields, re-stamp the free signature and hand the block back
     * to the shared async-resource pool; a NULL request is ignored. */
    s32 *fields = (s32 *)object;
    if (fields[ASYNC_REQ_HANDLE] != -1) {
        cancelAsyncRequestStream(object);
    }
    if (object != NULL) {
        fields[ASYNC_REQ_DATA] = 0;
        fields[ASYNC_REQ_HANDLE] = -1;
        fields[ASYNC_REQ_ENTRY] = 0;
        fields[ASYNC_REQ_MANAGER] = 0;
        fields[ASYNC_REQ_UNUSED] = 0;
        fields[ASYNC_REQ_MAGIC] = ASYNC_RESOURCE_MAGIC;
        releaseAsyncResource(object);
    }
}

/* Lazily create the shared "AsyncResourceSet::pool" block pool, then pop one 0x20-byte block from it and bump the active-use count on success. */ extern "C" void *acquireAsyncResourceSet(void) {
    /* Lazily create the shared AsyncResourceSet pool, then pop a block from it and bump the active-use count on success. */
    if (gAsyncResourceSetUseCount == 0) {
        void *pool = operatorNew(0x20, sAsyncResourceSetPoolName);
        if (pool != 0)
            pool = objectPoolConstruct(pool, sAsyncResourceSetPoolName, 0x20, 0xD0);
        gAsyncResourceSetPool = (void **)pool;
    }
    void *item = objectPoolAlloc(gAsyncResourceSetPool);
    if (item != 0)
        gAsyncResourceSetUseCount += 1;
    return item;
}
  
  extern "C" void PumpSystemTasks(void);
  extern "C" const char sBadReadMsg[];
  extern "C" u8 gLoadRetryFlag;
  extern "C" s32 gAsyncResourceSetUseCount;
  extern "C" void **gAsyncResourceSetPool;
/* Counterpart of acquireAsyncResourceSet: return one block to the shared
 * AsyncResourceSet pool and destroy the pool once the last block is released. */
extern "C" void releaseAsyncResourceSet(void *block) {
    objectPoolFree(gAsyncResourceSetPool, block);
    if (--gAsyncResourceSetUseCount == 0) {
        delete (Unk8012A570 *)gAsyncResourceSetPool;
        gAsyncResourceSetPool = 0;
    }
}

extern "C" u32 lbl_805599C0;
extern "C" void selectHeapRing(void);
extern "C" void AllocPhysHeap(void *, void *);
/* Allocates and initializes a 0xD0-byte object, computing an aligned size and fetching its buffer. */
/* Create a stream buffer: pop a 0xD0-byte header from the shared pool, round the size up to 2KB, and ring-allocate the data buffer named by bufferName. */ extern "C" s32 createStreamBuffer(s32 requestedSize, void *bufferName) {
    void *header = ((void *(*)(s32, void *))acquireAsyncResourceSet)(0xD0, &lbl_805599C0);
    if (header != 0) {
        s32 zero = 0;
        *(u8 *)((u8 *)header + 0xB0) = zero;
        *(s32 *)((u8 *)header + 0xB8) = 1;
        *(s32 *)((u8 *)header + 0xB4) = -1;
        *(s32 *)((u8 *)header + 0xCC) = (requestedSize + 0x7FF) & ~0x7FF;
        selectHeapRing();
        setHeapPendingSize(0x80);
        *(s32 *)((u8 *)header + 0xC8) =
            ((s32 (*)(void *, s32))AllocPhysHeap)(bufferName, *(s32 *)((u8 *)header + 0xCC));
        *(s32 *)((u8 *)header + 0xC0) = zero;
    }
    return (s32)header;
}

extern "C" const char sExtractedResNotFreedMsg[];
#pragma scheduling invalid_target
/* Tear down a resource-set node: panic on entries still marked RES_ENTRY_ALLOCATED, clear each entry's low flag nibble, release the TOC (+0x64), free the data block (+0xA0), clear the loaded flag (+0xAC), and optionally free the node. */ extern "C" void *destroyResourceSet(void *resourceSet, s32 shouldFree) {
    s32 entryIndex, entryOffset;
    u32 flags;
    void *ptr, *entry;
    /* Tear down a resource-set object: warn about entries still marked
     * allocated (flag 4), clear each entry's low flag nibble, release the
     * loaded header/data buffers at +0x64 and +0xA0, mark it unloaded, and
     * optionally free the object. */
    if (resourceSet != 0) {
        if (*(u8 *)((char *)resourceSet + 0xAC) != 0) {
            for (entryIndex = 0, entryOffset = 0; entryIndex < *(s32 *)((char *)resourceSet + 0x88); entryIndex++, entryOffset += 0x44) {
                ptr = *(void **)((char *)resourceSet + 0x60);
                entry = (char *)ptr + entryOffset;
                flags = *(u32 *)((char *)entry + 0x34);
                if ((flags & RES_ENTRY_ALLOCATED) != 0) Abend_Panic(sExtractedResNotFreedMsg, entry);
                ptr = *(void **)((char *)resourceSet + 0x60);
                entry = (char *)ptr + entryOffset;
                flags = *(u32 *)((char *)entry + 0x34);
                *(u32 *)((char *)entry + 0x34) = flags & 0xFFFFFFF0;
            }
            ptr = *(void **)((char *)resourceSet + 0x64);
            if (ptr != 0) releaseResource(ptr);
            ptr = *(void **)((char *)resourceSet + 0xA0);
            if (ptr != 0) freePhysBlock((s32)ptr);
            *(u8 *)((char *)resourceSet + 0xAC) = 0;
        }
        if (shouldFree > 0) fn_80128668(resourceSet);
    }
    return resourceSet;
}
