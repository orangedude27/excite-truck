#include <types.h>

static struct { u32 a; char b[0xAC - 4]; } sLinePool0_s = { 1 };
static struct { u32 a; char b[0x10 - 4]; } sLinePoolAC_s = { 1 };
static struct { u32 a; char b[0x1C - 4]; } sLinePoolBC_s = { 1 };
static struct { u32 a; char b[0x10 - 4]; } sLinePoolD8_s = { 1 };
static struct { u32 a; char b[0x40 - 4]; } sLinePoolE8_s = { 1 };
static struct { u32 a; char b[0x1C - 4]; } sLinePool128_s = { 1 };
static struct { u32 a; char b[0x10 - 4]; } sLinePool144_s = { 1 };
static struct { u32 a; char b[0x14 - 4]; } sLinePool154_s = { 1 };
static struct { u32 a; char b[0x38 - 4]; } sLinePool168_s = { 1 };
static struct { u32 a; char b[0x14 - 4]; } sLinePool1A0_s = { 1 };
static struct { u32 a; char b[0x10 - 4]; } sLinePool1B4_s = { 1 };
#define sLinePool0 ((char *)&sLinePool0_s)
#define sLinePoolAC ((char *)&sLinePoolAC_s)
#define sLinePoolBC ((char *)&sLinePoolBC_s)
#define sLinePoolD8 ((char *)&sLinePoolD8_s)
#define sLinePoolE8 ((char *)&sLinePoolE8_s)
#define sLinePool128 ((char *)&sLinePool128_s)
#define sLinePool144 ((char *)&sLinePool144_s)
#define sLinePool154 ((char *)&sLinePool154_s)
#define sLinePool168 ((char *)&sLinePool168_s)
#define sLinePool1A0 ((char *)&sLinePool1A0_s)
#define sLinePool1B4 ((char *)&sLinePool1B4_s)

extern "C" void doNothingStubC(s32 arg0 = 0);

extern "C" void doNothingStubB(s32 arg0 = 0);

extern "C" void fn_8015536C(s32 arg0 = 0);


// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void noOpHandlerC(void);
extern s32 fn_80128668(void);
extern void fn_80128668(void*);
extern void releaseCachedObjectRef(void* this_, u32 a);
extern u8 lbl_8032E46C[];
extern u8 lbl_8032E448[];

namespace fn_c_linkage {
    extern "C" void releaseCachedObjectRef(void *);
    extern "C" void freeRingAllocBlock(void *);
    extern "C" void fn_80128668(void *);
}

extern void **sSceneCallbackSingleton;

namespace ebi {
namespace title {
  class TPlaneSub {
  public:
      virtual void v0();
      virtual void v1();
      virtual void v2();
      virtual void v3();
      virtual void v4();
      virtual void v5();
      virtual void v6();
      virtual void update(); // 0x20
  };

class TPlaneSubShort {
public:
    virtual void v0();
    virtual void v1();
};

class TBlackPlane {
public:
    TBlackPlane() {}
    void* m_pad; // 0x0
    TPlaneSub* m_a; // 0x4
    TPlaneSub* m_b; // 0x8
    void updateAfterCamera();
};
} // namespace title
} // namespace ebi

extern "C" {
extern "C" void noOpHandlerC(s32);
/* This-adjusting thunk: subtracts the 4-byte multiple-inheritance offset to recover the base subobject's `this`, then forwards to the empty no-op handler noOpHandlerC. */ void adjustThisMinus4CallEmptyHandler(s32 subobjectThis) {
    /* This-adjusting thunk: subtract the 4-byte multiple-inheritance offset to
     * recover the base subobject's `this`, then forward to the no-op method
     * noOpHandlerC. */
    noOpHandlerC(subobjectThis - 4);
}

extern "C" void noOpHandlerD(s32);
extern "C" void fn_80154754(s32);
extern "C" void fn_80154D30(s32);
extern "C" void noopTextEntryHandler(s32);
/* This-adjusting thunk: subtract the 4-byte multiple-inheritance offset to
 * recover the base subobject's `this`, then forward to the no-op virtual method
 * noOpHandlerD. */
/* This-adjusting thunk: subtracts the 4-byte multiple-inheritance offset to recover the base subobject's `this`, then forwards to the empty default handler noOpHandlerD. */ void adjustThisMinus4CallNoOp(s32 subobjectThis) { noOpHandlerD(subobjectThis - 4); }

/* This-adjusting thunk: subtracts the 4-byte multiple-inheritance offset to recover the base subobject's `this`, then forwards to the fn_80154754 per-slot reset routine. */
void adjustThisMinus4CallReset(s32 subobjectThis) { fn_80154754(subobjectThis - 4); }

/* This-adjusting thunk: subtract the 4-byte multiple-inheritance offset to
 * recover the base subobject's `this`, then forward to the fn_80154D30 object
 * initialization routine. */
/* This-adjusting thunk: subtracts the 4-byte multiple-inheritance offset to recover the base subobject's `this`, then forwards to the fn_80154D30 object initialization routine. */ void adjustThisMinus4CallObjectInit(s32 subobjectThis) { fn_80154D30(subobjectThis - 4); }

/* This-adjusting thunk: subtract the 4-byte multiple-inheritance offset to
 * recover the base subobject's `this`, then forward to the no-op noopTextEntryHandler
 * method. */
/* This-adjusting thunk: subtract the 4-byte multiple-inheritance offset, then forward to noopTextEntryHandler. */ void adjustThisMinus4CallNoOpB(s32 subobjectThis) { noopTextEntryHandler(subobjectThis - 4); }

/* This-adjusting thunk: subtract the 8-byte multiple-inheritance offset to recover the base subobject's `this`, then forward to fn_8015536C. */
/* This-adjusting thunk: subtracts the 8-byte multiple-inheritance offset to recover the base subobject's `this`, then forwards to the fn_8015536C per-car update routine. */ extern "C" void adjustThisMinus8CallPerCarUpdate(s32 subobjectThis) {
    fn_8015536C(subobjectThis - 8);
}

/* This-adjusting thunk: subtract the 8-byte multiple-inheritance offset to recover the base subobject's `this`, then forward to the no-op virtual method doNothingStubB. */
extern "C" void adjustThisMinus8CallNoOp(s32 derivedThis) {
    doNothingStubB(derivedThis - 8);
}

/* This-adjusting thunk: subtract the 8-byte multiple-inheritance offset to recover the base subobject's `this`, then forward to the no-op virtual method doNothingStubC. */
/* This-adjusting thunk: subtract the 8-byte multiple-inheritance offset, then forward to doNothingStubC. */ extern "C" void adjustThisMinus8CallNoOpB(s32 subobjectThis) {
    doNothingStubC(subobjectThis - 8);
}

extern "C" s32 doNothingStubD(s32);
/* This-adjusting thunk: subtracts the 0xC multiple-inheritance offset to recover the base subobject's `this`, then forwards to the empty no-op stub doNothingStubD. */ extern "C" void adjustThisMinus12CallNoOp(s32 thisAtOffsetC) {
    /* This-adjusting thunk: subtract the 0xC multiple-inheritance offset to recover the base subobject's `this`, then forward to the no-op virtual method doNothingStubD. */
    doNothingStubD(thisAtOffsetC - 0xC);
}

extern "C" s32 fn_80155700(s32);
/* This-adjusting thunk: subtract the 0xC subobject offset to recover `this`, then forward to fn_80155700. */
extern "C" void adjustThisMinusCForward(s32 derivedThis) {
    fn_80155700(derivedThis - 0xC);
}

extern "C" s32 emptyVirtualHandlerStub(s32);
/* Adjustor thunk: recover the owning object from a sub-object pointer (subtract 0xC) and call its emptyVirtualHandlerStub method. */
/* Adjustor thunk: recovers the owning object from a sub-object pointer at +0xC and forwards to the empty handler emptyVirtualHandlerStub. */ extern "C" void adjustThisMinus12CallEmptyHandler(s32 subObject) {
    emptyVirtualHandlerStub(subObject - 0xC);
}

extern "C" s32 registerTargetEntry(s32);
/* This-adjusting thunk: subtract the 0xC subobject offset to recover `this`, then forward to registerTargetEntry. */
/* This-adjusting thunk: subtracts the 0xC subobject offset to recover `this`, then forwards to registerTargetEntry. */ extern "C" void adjustThisMinus12CallRegisterTargetEntry(s32 subobjectThis) {
    registerTargetEntry(subobjectThis - 0xC);
}

extern "C" u8 *gameStrrchr(void *, s32);
#pragma dont_inline stripFileExtension
/* Strip a file extension by replacing the last '.' in the path with a null terminator. */ extern "C" void stripFileExtension(u8 *path) {
    /* Strip a file extension by replacing the last '.' in the string with a null terminator. */
    u8 *dot = gameStrrchr(path, '.');
    if (dot != 0) {
        *dot = 0;
    }
}

extern "C" u8 sLineBasenameKey[];
extern "C" char sTrackIldPathFmt[];
extern "C" char sEmptyStr;
extern "C" s32 boundedSprintf(s32, s32, const char *, ...);
extern "C" s32* getSceneState();
extern "C" void* getContestSlotEntry(s32);
#pragma dont_inline getContestParamTable
/* Return the manager object (offset 0x20) of the current contest entry record, indexed by *getSceneState() through getContestSlotEntry. */ s32 getContestParamTable(void) {
    // Returns the current manager object (used as a text manager, config reader, etc.): reads a slot index
    // from the global pointed to by getSceneState, indexes the table of 0x28-byte records at contestEntryTable
    // through getContestSlotEntry, and returns the object pointer stored at offset 0x20 of that record.
    return *(s32*)((char*)getContestSlotEntry(*getSceneState()) + 0x20);
}

#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
/* Format the track data file path ("%strack.ild") for the current line base
 * name into the output buffer and return the buffer. */
s32 formatTrackDataPath(void *outBuffer, s32 bufferSize) {
    struct Obj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual char *getParamString(const char *key, const char *fallback);
    };
    Obj *paramTable = (Obj *)getContestParamTable();
    char *lineBaseName = paramTable->getParamString((const char *)sLineBasenameKey, (const char *)&sEmptyStr);
    boundedSprintf((s32)outBuffer, bufferSize, sTrackIldPathFmt, lineBaseName);
    return (s32)outBuffer;
}
#pragma dont_inline off
#pragma pop

extern "C" u8 *getGhostState(void);
extern "C" void stripFileExtension(u8 *);
extern "C" s32 boundedSprintf(s32, s32, const char *, ...);
extern "C" char sGhostcarResPathFmt[];
extern "C" char sEmptyStr;
extern "C" char sUnderscoreStr;
extern "C" char sIliPathFmt;
#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
/* Format a ghostcar resource path string: copy up to 0x20 bytes from the current
 * name source into a local buffer, normalize it, then append either .il0 (with an
 * optional '_' infix when a name is provided) or .ili depending on the flag. */
/* Format a ghostcar/racing-line resource path: copy the ghost name from state into a buffer, strip its extension, then append .il0 (with optional '_' infix) or .ili. */ s32 formatGhostcarResPath(void *out, s32 outSize, s32 nameArg, s32 useIl0Path) {
    u8 buffer[0x20];
    u8 *src = getGhostState();
    s32 count = 0x20;
    u8 *dst = buffer;
    u8 *name = (u8 *)nameArg;

    goto copy;
check:
    if (--count > 0)
        goto copy;
    dst[-1] = 0;
    goto done;
copy:
    if ((s8)(*dst++ = *src++) != 0)
        goto check;
done:
    stripFileExtension(buffer);
    if (useIl0Path != 0) {
        const char *infix;
        if ((s8)*name != 0)
            infix = (const char *)&sUnderscoreStr;
        else
            infix = (const char *)&sEmptyStr;
        boundedSprintf((s32)out, outSize, sGhostcarResPathFmt, name, infix, buffer);
    } else {
        const char *text;
        if ((s8)*name != 0)
            text = (const char *)name;
        else
            text = (const char *)buffer;
        boundedSprintf((s32)out, outSize, (const char *)&sIliPathFmt, text);
    }
    return (s32)out;
}
#pragma dont_inline off
#pragma pop
extern s32 formatGhostcarResPath(void*, s32, s32, s32);
extern s32 formatTrackDataPath(void*, s32);
extern s32 loadIdealLineResource(void*);
extern void Abend_Log(const char*, ...);
extern s32 recomputeLineLayoutIfChanged(s32, s32);
extern char sGhostcarFallbackMsg[];
extern char sCenterlineFallbackMsg[];
#pragma push
#pragma scheduling invalid_target
/* Load the racing line (ideal line) resource for a track name: try the .ili
 * path, then the .il0 ghostcar path, then the centerline (.ild) path. On
 * success, refresh the line layout if the helper's line id changed; return
 * the resource id (0 if all loads failed). */
s32 loadRacingLineRes(s32 trackName, void *lineHelper) {
    struct LineHelper {
        virtual void v0();
        virtual s32 getLineId(s32);
    };
    char path[0x40];
    s32 resId;

    formatGhostcarResPath(path, 0x40, trackName, 0);
    resId = loadIdealLineResource(path);
    if (resId == 0) {
        Abend_Log(sGhostcarFallbackMsg, path);
        formatGhostcarResPath(path, 0x40, trackName, 1);
        resId = loadIdealLineResource(path);
    }
    if (resId == 0) {
        Abend_Log(sCenterlineFallbackMsg, path);
        resId = loadIdealLineResource((void *)formatTrackDataPath(path, 0x40));
    } else {
        s32 helperId = ((LineHelper *)lineHelper)->getLineId(0);
        recomputeLineLayoutIfChanged(resId, helperId);
    }
    return resId;
}
#pragma pop
extern "C" void *operatorNew(s32, const char *);
extern "C" void WaitForNamedResource(void *);
extern "C" void Abend_Panic(const char *, ...);
extern "C" void *readNumberedIntPairs(void *);
extern "C" u8 sLineBasenameKey[];
extern "C" u8 lbl_8032E424[];
extern "C" u8 lbl_8032E3F8[];
extern "C" char lbl_80559FD0;
extern "C" char lbl_80559FD4;
extern "C" char lbl_80559FD8;
extern "C" char lbl_80559FE0;
extern "C" char lbl_80559FE8;
extern "C" char lbl_80559FF0;
extern "C" const f32 lbl_80561738;
extern "C" const f32 lbl_8056173C;
#pragma dont_inline on
#pragma scheduling invalid_target
extern "C" void fn_801564B0(void) {
    struct Entry { s32 id; s32 kind; };
    struct Config {
        void *vtable; Entry *entries; volatile s32 count; s32 capacity;
        u8 pad10[0x80]; void **objects; s32 objectCount; s32 objectCapacity;
        u8 pad9c[0x40]; f32 value0; f32 value1;
    };
    struct Helper { void *vtable; s32 id; };
    struct Reader {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual char *read(char *, const char *);
        virtual void v5(); virtual void v6(); virtual void v7();
        virtual f32 value(const char *, f32);
        virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
        virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
        virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
        virtual Reader *open(const char *);
    };
    struct IndexReader {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21();
        virtual void *get(s32);
    };
    struct TextManager {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual char *get(const char *, const char *);
    };
    struct ConfigVtable {
        virtual void v0(); virtual void v1(); virtual void v2();
        virtual void dispose();
    };

    u8 path[0x40];
    char input[0x10], text[0x20];
    register const char *format;
    register s32 line;
    register const char *suffix;
    register Entry *entry;
    register void *helper;
    register Config *resource;
    register Reader *reader;
    void *wrapper;

    /* Uses unsized static char[] .data pool for 4-byte aligned offsets */
    WaitForNamedResource(sLinePoolAC);
    helper = operatorNew(8, (const char *)&lbl_80559FD0);
    if (helper != 0) {
        *(void **)helper = lbl_8032E46C;
        s32 helperId = loadIdealLineResource((void *)formatTrackDataPath(path, 0x40));
        *(s32 *)((u8 *)helper + 4) = helperId;
        if (helperId == 0)
            Abend_Panic(sLinePoolBC, path);
    }

    reader = ((Reader *)(long)getContestParamTable())->open(sLinePoolD8);
    if (reader != 0) {
        resource = (Config *)operatorNew(0x124, (const char *)&lbl_80559FD4);
        if (resource != 0) {
            resource->vtable = lbl_8032E424;
            resource->entries = (Entry *)((u8 *)resource + 0x10);
            resource->capacity = 0x10;
            resource->count = 0;
            resource->objects = (void **)((u8 *)resource + 0x9C);
            resource->objectCapacity = 0x10;
            resource->objectCount = 0;
            format = (const char *)&lbl_80559FD8;
            line = 1;
            suffix = (const char *)&lbl_80559FE8;
            for (;; ++line) {
                boundedSprintf((s32)input, 0x10, (const char *)&lbl_80559FE0, format, line);
                char *result = reader->read(input, 0);
                if (result == 0)
                    break;
                if (resource->count + 1 > resource->capacity)
                    break;
                entry = &resource->entries[resource->count++];
                entry->id = loadRacingLineRes((s32)result, helper);

                char *src = input;
                s32 remaining = 0x20;
                char *dst = text;
                {
                    u8 c;
                    goto copy_body;
                copy_count:
                    if (--remaining > 0) goto copy_body;
                    dst[-1] = 0;
                    goto copy_done;
                copy_body:
                    c = *src++;
                    *dst++ = c;
                    if ((s8)c != 0) goto copy_count;
                copy_done:
                    ;
                }

                dst = text;
                remaining = 0x20;
                while ((s8)*dst != 0) { remaining--; dst++; }
                if (remaining > 0) {
                    src = (char *)suffix;
                    {
                        u8 c;
                        goto suffix_body;
                    suffix_count:
                        if (--remaining > 0) goto suffix_body;
                        dst[-1] = 0;
                        goto suffix_done;
                    suffix_body:
                        c = *src++;
                        *dst++ = c;
                        if ((s8)c != 0) goto suffix_count;
                    suffix_done:
                        ;
                    }
                }

                s8 kindChar = (s8)*reader->read(text, (const char *)&sEmptyStr);
                s32 category;
                switch (kindChar) {
                case 0x72: category = 1; break;
                case 0x6C: category = 0; break;
                default: category = 2; break;
                }
                entry->kind = category;
            }
            if (resource->count == 0)
                Abend_Panic(sLinePoolE8);

            IndexReader *list = (IndexReader *)reader->open(sLinePool128);
            if (list != 0) {
                s32 index = 0;
                void *item;
                while ((item = list->get(index)) != 0 &&
                       resource->objectCount + 1 <= resource->objectCapacity) {
                    resource->objects[resource->objectCount++] =
                        ((void *(*)(void *))readNumberedIntPairs)(item);
                    index++;
                }
            }

            {
                f32 v0 = reader->value(sLinePool144, lbl_80561738);
                resource->value0 = v0;
                f32 v1 = reader->value(sLinePool154, lbl_8056173C);
                resource->value1 = v1;
            }
            {
                s32 oc = resource->objectCount;
                const char *ocs = oc == 1 ? (const char *)&sEmptyStr : (const char *)&lbl_80559FF0;
                s32 cnt = resource->count;
                const char *cs = cnt == 1 ? (const char *)&sEmptyStr : (const char *)&lbl_80559FF0;
                Abend_Log(sLinePool168, cnt, cs, oc, ocs,
                            resource->value0, resource->value1);
            }
            ((ConfigVtable *)resource)->dispose();
        }
    } else {
        resource = (Config *)operatorNew(8, (const char *)&lbl_80559FD4);
        if (resource != 0) {
            resource->vtable = lbl_8032E448;
            TextManager *textManager = (TextManager *)getContestParamTable();
            char *value = textManager->get(sLinePool0, (const char *)&sEmptyStr);
            value = textManager->get(sLinePool1A0, value);
            ((Helper *)resource)->id = loadRacingLineRes((s32)value, helper);
        }
    }

    wrapper = operatorNew(0xC, sLinePool1B4);
    if (wrapper != 0) {
        *(void **)wrapper = lbl_8032E3F8;
        *(void **)((u8 *)wrapper + 8) = helper;
        *(void **)((u8 *)wrapper + 4) = resource;
    }
    sSceneCallbackSingleton = (void **)wrapper;
}
#pragma scheduling on
#pragma dont_inline reset
#define freeCppObject fn_80128668 /* C++ "new" deallocator: MemFreeRing(object, 3) */
/* Free the object through the C++ deallocator when deleteFlag is positive, then return it. */ s32 deleteTrivialObjectIfDeleting6(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object through the
     * deallocator when deleteFlag is positive, then return the object pointer. */
    if (object != 0 && deleteFlag > 0) {
        freeCppObject();
    }
    return object;
}
#undef freeCppObject

/* Free the object through the C++ deallocator when deleteFlag is positive, then return it. */ s32 deleteTrivialObjectIfDeleting7(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

extern f32 randFloatInRange(s32, s32, s32, f32, f32);
extern f32 sCurrentGameTime;

#pragma push
#pragma processor 750
/* Fill the object's 8-entry schedule at +0xE4 ({float time, int value} pairs) with random times between its min/max interval (+0xDC/+0xE0) and the values of its keyed table (+0x04, count at +0x08) taken round-robin. */ void fillRandomEventSchedule(void *scheduler) {
    /* Sample 8 values into the output buffer using modulo-indexed data and a base plus interpolated offset. */
    s32 sampleValue;
    void *out = scheduler;
    s32 slot = 0;
    register f32 startTime = sCurrentGameTime;
    do {
        s32 entryCount = ((s32 *)scheduler)[2];
        s32 *samples = (s32 *)((s32 *)scheduler)[1];
        s32 sampleIndex = slot % entryCount;
        f32 minDelay = ((f32 *)scheduler)[0xDC / 4];
        f32 maxDelay = ((f32 *)scheduler)[0xE0 / 4];
        sampleValue = samples[sampleIndex * 2];
        ((f32 *)out)[0xE4 / 4] = startTime + randFloatInRange(4, entryCount, (s32)(long)samples, minDelay, maxDelay);
        *(s32 *)((u8 *)out + 0xE8) = sampleValue;
        out = (u8 *)out + 8;
        slot++;
    } while ((u32)slot < 8);
}
#pragma pop
/* Destroys the global scene-callback singleton (sSceneCallbackSingleton) via its deleting-destructor vtable slot and clears the pointer. */ void deleteSceneCallbackSingleton(void) {
    /* Destroy the global singleton instance via vtable slot f8 (deleting) and clear its pointer. */
    struct Callback {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(int);
    };
    extern void **sSceneCallbackSingleton;
    Callback *instance = (Callback *)sSceneCallbackSingleton;
    if (instance != 0)
        instance->f8(1);
    sSceneCallbackSingleton = 0;
}

/* Return the global PSSystem callback singleton pointer (sSceneCallbackSingleton) as an integer. */
/* Return the global PSSystem scene-callback singleton pointer (sSceneCallbackSingleton). */ s32 getSceneCallbackSingleton(void) {
    return (s32)sSceneCallbackSingleton;
}

/* Empty no-op hook in the PSSystem code region; returns immediately without doing anything. */
/* Empty no-op hook in the PSSystem code region; returns immediately, runs only via a pointer table. */ extern "C" void pssysNoopStub(void) {
}

extern void fn_80128668(void*);
extern void **sSceneCallbackSingleton;
extern u8 lbl_8032E46C[];
extern void releaseCachedObjectRef(void* this_, u32 a);
/* Destructor for PSSystem::SeqHeap (address-suffixed variant): restore vtable, destroy base subobject, and conditionally delete storage. */
void* __dt__Q28PSSystem7SeqHeapFv_80156A4C(void* seqHeap, s32 shouldDelete) {
    if (seqHeap) {
        *(u32*)seqHeap = (u32)lbl_8032E46C;
        releaseCachedObjectRef((u8*)seqHeap + 4, (u32)lbl_8032E46C);
        if (shouldDelete > 0) {
            fn_80128668(seqHeap);
        }
    }
    return seqHeap;
}

/* Return the offset-4 field of a PSSystem object. */
/* PSSystem::SeqHeap virtual (vtable lbl_8032E46C slot 0x10): return the cached-object reference stored at +4 of the heap object. */ s32 getSeqHeapCachedRefC(void *seqHeap) {
    return ((s32 *)seqHeap)[1];
}

/* Return the offset-4 field of a PSSystem object. */
/* PSSystem::SeqHeap virtual (vtable lbl_8032E46C slot 0xC): return the cached-object reference stored at +4 of the heap object. */ s32 getSeqHeapCachedRef(void *object) {
    return ((s32 *)object)[1];
}

extern u8 lbl_8032E448[];
extern void releaseCachedObjectRef(void* this_, u32 a);
/* PSSystem::SeqHeap scalar-deleting destructor variant: install this variant's vtable, destroy the base subobject at +4, then delete the object when requested. */
void* __dt__Q28PSSystem7SeqHeapFv_80156AC4(void* this_, s32 shouldDelete) {
    if (this_) {
        *(u32*)this_ = (u32)lbl_8032E448;
        releaseCachedObjectRef((u8*)this_ + 4, (u32)lbl_8032E448);
        if (shouldDelete > 0) {
            fn_80128668(this_);
        }
    }
    return this_;
}

/* Return the offset-4 field of a PSSystem object. */
/* PSSystem::SeqHeap virtual (vtable lbl_8032E448 slot 0x10): return the cached-object reference stored at +4 of the heap object. */ s32 getSeqHeapCachedRefB(void *object) { return ((s32 *)object)[1]; }

/* Return the offset-4 field of a PSSystem object only in mode 0, otherwise 0. */
/* SeqHeap virtual (vtable lbl_8032E448 slot 0xC): return the +4 cached-object reference only when mode==0, otherwise 0. */ s32 getSeqHeapCachedRefIfMode0(void *object, s32 mode) {
    if (mode == 0) return ((s32 *)object)[1];
    return 0;
}

}

/* No-op virtual method occupying slot +0x14 of the PSSystem::SeqHeap vtable
 * lbl_8032E46C; it has an empty body and simply returns when called. */
/* Empty no-op virtual method at slot +0x14 of the PSSystem::SeqHeap vtable lbl_8032E46C; compiles to a bare blr. */ extern "C" void seqHeapSlot14Noop(void) {
}

/* PSSystem::SeqHeap vtable (lbl_8032E448) slot +0x14: an empty virtual
 * stub, so calling it does nothing; kept to keep the vtable layout whole. */
extern "C" void seqHeapNoopSlot0x14(void) {
}

/* PSSystem::SeqHeap vtables (lbl_8032E448 slot +0x18, lbl_8032E46C slots
 * +0x18 and +0x3C): empty virtual stubs, so calling them does nothing;
 * kept to keep the vtable layouts whole. */
extern "C" void seqHeapNoopSlot0x18(void) {
}

/* PSSystem::SeqHeap vtable family, slot +0x1C (right after
 * seqHeapNoopSlot0x18): empty virtual stub, so calling it does nothing;
 * kept to keep the vtable layouts whole. */
extern "C" void seqHeapNoopSlot0x1C(void) {
}

/* No-op virtual method: an empty slot shared by the PSSystem::SeqHeap vtables
 * (lbl_8032E448 at +0x20, lbl_8032E46C at +0x20/+0x44).  Calling it does nothing. */
/* Empty no-op virtual shared by the PSSystem::SeqHeap vtables lbl_8032E448 (+0x20) and lbl_8032E46C (+0x20 and +0x44); reached only through those tables. */ extern "C" void seqHeapNoopSlot0x20(void) {
}

extern "C" void freeRingAllocBlock(void*);
extern u8 lbl_8032E424[];
/* Deleting destructor for the config container: releases entries and objects, clears the arrays, and frees the container when deleteFlag is positive. */ extern "C" void* deleteConfigContainer(void* config, s32 deleteFlag) {
    /* Deleting destructor for the config container: install the final vtable,
       free every entry and owned object, clear both arrays, then free the
       container itself when the delete flag is positive. */
    struct ConfigObj {
        void *vtable;
        void * volatile entries;
        volatile s32 entryCount;
        u8 pad[0x84];
        void ** volatile objects;
        volatile s32 objectCount;
        volatile s32 objectCapacity;
    };
    s32 entryIndex;
    s32 entryOffset;
    s32 objectIndex;
    s32 objectOffset;
    s32 zero = 0;
    if (config != 0) {
        ConfigObj *self = (ConfigObj *)config;
        self->vtable = lbl_8032E424;
        entryIndex = 0;
        entryOffset = 0;
        while (entryIndex < self->entryCount) {
            fn_c_linkage::releaseCachedObjectRef((char *)self->entries + entryOffset);
            entryOffset += 8;
            entryIndex++;
        }
        self->entryCount = 0;
        objectIndex = 0;
        objectOffset = 0;
        while (objectIndex < self->objectCount) {
            fn_c_linkage::freeRingAllocBlock(*(void **)((char *)self->objects + objectOffset));
            objectOffset += 4;
            objectIndex++;
        }
        self->objectCount = zero;
        if (&self->objects != 0) {
            if (&self->objects != 0) {
                self->objects = 0;
                self->objectCount = zero;
                self->objectCapacity = zero;
            }
        }
        if (&self->entries != 0) {
            if (&self->entries != 0) {
                self->entries = 0;
                self->entryCount = zero;
                *(s32 *)((char *)self + 0xC) = zero;
            }
        }
        if (deleteFlag > 0)
            fn_c_linkage::fn_80128668(self);
    }
    return config;
}

/* Return the first word (name pointer) of the indexed 8-byte entry in the config's entry array, or 0 if index is out of range. */ extern "C" s32 getConfigEntryName(void *config, s32 index) {
    /* Return the first word (name pointer) of the indexed 8-byte entry in the
     * config's entry array, or 0 if index is out of range. */
    struct ConfigObj { void *vtable; s32 *entries; s32 entryCount; };
    ConfigObj *self = (ConfigObj *)config;
    if (index < self->entryCount)
        return *(s32 *)((u8 *)self->entries + (index * 8));
    return 0;
}

extern "C" void* getRegisteredObject(s32);
extern "C" s32 pointInPolygon(s32, f32, f32);
extern "C" s32 randomIntInRange(s32, s32, s32);
extern "C" f32 randFloatInRange(s32, s32, s32, f32, f32);
extern "C" f32 getGreenFlagTimeRemaining(void);
extern "C" f32 lbl_80561740;
extern "C" f32 lbl_80561744;
#pragma push
#pragma opt_lifetimes off
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" s32 fn_80156C84(void *arg0, s32 arg1) {
    u8 *self = (u8 *)arg0;
    s32 off = arg1 * 8;
    f32 f31 = sCurrentGameTime;
    u8 *element = self + off;

    if (f31 >= *(f32 *)(element + 0xE4)) {
        void *r29 = getRegisteredObject(arg1);
        s32 found;
        s32 i;
        s32 offset;
        for (i = 0, offset = 0; i < *(s32 *)((u8 *)self + 0x94); offset += 4, i++) {
            f32 a = *(f32 *)((u8 *)r29 + 0x60);
            f32 b = *(f32 *)((u8 *)r29 + 0x68);
            s32 elem = *(s32 *)(*(u8 **)((u8 *)self + 0x90) + offset);
            if (pointInPolygon(elem, a, b)) {
                found = 1;
                goto check;
            }
        }
        found = !*(s32 *)((u8 *)self + 0x94);
    check:
        if (found) {
            s32 idx = randomIntInRange(4, 0, *(s32 *)((u8 *)self + 8));
            u32 *table = *(u32 **)((u8 *)self + 4);
            i = *(s32 *)((u8 *)table + idx * 8);
            if (i == 0) {
                s32 next = idx + 1;
                s32 divisor = *(s32 *)((u8 *)self + 8);
                idx = next % divisor;
                i = *(s32 *)((u8 *)table + idx * 8);
            }
            *(f32 *)(element + 0xE4) = f31 +
                ((f32 (*)(s32, f32, f32))randFloatInRange)(
                    4, *(f32 *)((u8 *)self + 0xDC), *(f32 *)((u8 *)self + 0xE0));
            *(s32 *)((u8 *)self + off + 0xE8) = i;
        } else {
            *(f32 *)(element + 0xE4) += lbl_80561740;
        }
    }

    if (getGreenFlagTimeRemaining() > lbl_80561744) { goto __repair_guard_body; }
return *(s32 *)((u8 *)self + off + 0xE8);
__repair_guard_body: {
        return *(s32 *)((u8 *)self + 0xE8);
    }
}
#pragma pop
extern s32 randomIntInRange(s32, s32, s32);
#define GAME_TIME sCurrentGameTime /* .sbss: current game time in seconds */
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Pick a new random label id for one element of a sound sequence: draw an index
 * from the sequence's entry table, advance to the next entry when it would repeat
 * the element's current id, schedule the element at game time plus seeded jitter,
 * and store the chosen id back. */
/* Pick a new random label id for one sequence element from the entry table (skipping the element's current id), reschedule it, and store the id back. */ extern "C" void pickRandomSequenceLabel(void *seq, s32 elementIndex) {
    struct Pick { u8 *element; u32 oldId; u32 newId; s32 offset; } p;
    p.offset = elementIndex * 8;
    p.element = (u8 *)seq + p.offset;
    f32 gameTime = GAME_TIME;
    p.oldId = *(u32 *)(p.element + 0xE8);
    s32 entryCount = *(s32 *)((u8 *)seq + 8);
    s32 entryIndex = randomIntInRange(4, 0, entryCount);
    u32 *entryTable = *(u32 **)((u8 *)seq + 4);
    p.newId = *(u32 *)((u8 *)entryTable + entryIndex * 8);
    if (p.newId == p.oldId) {
        s32 next = entryIndex + 1;
        s32 divisor = *(s32 *)((u8 *)seq + 8);
        entryIndex = next % divisor;
        p.newId = *(u32 *)((u8 *)entryTable + entryIndex * 8);
    }
    ((f32 *)seq)[elementIndex * 2 + 0x39] = gameTime +
        ((f32 (*)(s32, f32, f32))randFloatInRange)(
            4, *(f32 *)((u8 *)seq + 0xDC), *(f32 *)((u8 *)seq + 0xE0));
    *(u32 *)(p.element + 0xE8) = p.newId;
}
#pragma pop
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void* findPathStretch(f32*, s32, s32);
extern f32 lbl_80561748;
extern "C" void fn_80156E74(void *arg0, s32 arg1, void *arg2) {
    f32 point[2];
    volatile f32 vs1;
    f32 minimum;
    f32 vs0;
    s32 best = -1;
    s32 offset = 0;
    s32 i = 0;
    register f32 dx;
    f32 dy_1;
    f32 dy_2;
    f32 p1;
    f32 p0;

    p0 = ((f32 *)arg2)[0];
    point[0] = p0;

    point[1] = p1;
    p1 = ((f32 *)arg2)[2];
    minimum = lbl_80561748;
    while (i < *(s32 *)((u8 *)arg0 + 8)) {
        void *entry = *(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + offset);
        void *result = findPathStretch(point, 0, (s32)entry);
        dy_1 = point[1] - *(f32 *)((u8 *)result + 4);
        dx = point[0] - *(f32 *)result;
        {
            f32 distance = dx * dx + dy_1 * dy_1;
            vs1 = dy_1;
            dy_2 = vs1;
            vs0 = dx;
            if (distance < minimum) {
                best = i;
                minimum = distance;
            }
        }
        offset += 8;
        i++;
    }

    {
        void *tbl = *(void **)((u8 *)arg0 + 4);
        f32 base;
        base = sCurrentGameTime;
        offset = *(s32 *)((u8 *)tbl + best * 8);
        ((f32 *)arg0)[arg1 * 2 + 0x39] = base + ((f32 (*)(s32, f32, f32))randFloatInRange)(
            4, *(f32 *)((u8 *)arg0 + 0xDC), *(f32 *)((u8 *)arg0 + 0xE0));
        *(s32 *)((u8 *)arg0 + arg1 * 8 + 0xE8) = offset;
    }
}
#pragma pop

extern "C" s32 getDeitySlotCount(void);
extern "C" void *getDeitySlotThunk(s32);
extern "C" f32 sCurrentGameTime;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void fn_80156F6C(void *arg0) {
    struct Object {
        virtual ~Object();
        virtual void unused();
        virtual Object *call();
    };
                s32 index;
    u8 *out;
    s32 i;
    u8 *base = (u8 *)arg0;
    s32 total = getDeitySlotCount();
    f32 threshold;
    f32 addValue;
    addValue = sCurrentGameTime;
    threshold = lbl_80561744;
    out = base;
    i = 0;
    u32 entries[11];
    volatile s32 max;
    volatile s32 count;
    u32 * volatile values;
    while (i < total) {
        values = entries;
        max = 8;
        count = 0;
        Object *obj = (Object *)getDeitySlotThunk(i);
        obj = obj->call();
        s32 category;
        if (*(f32 *)((u8 *)obj + 0x34) > threshold) {
            category = 1;
        } else if (*(f32 *)((u8 *)obj + 0x34) <= threshold) {
            category = 0;
        } else {
            category = 0;
        }
        s32 offset = 0;
        s32 j = 0;
        while (j < *(s32 *)(base + 8) && count + 1 <= max) {
            u8 *entry;
            entry = *(u8 **)(base + 4) + offset;
            if (category == *(s32 *)(entry + 4)) {
                u32 *array;
                index = count;
                array = values;
                count = index + 1;
                array[index] = *(volatile u32 *)entry;
            }
            offset += 8;
            j++;
        }
        s32 divisor = count;
        if (divisor > 0) {
            s32 index;
            
            index = i % divisor;
            category = values[index];
            f32 result = ((f32 (*)(s32, f32, f32))randFloatInRange)(
                4, *(f32 *)(base + 0xDC), *(f32 *)(base + 0xE0));
            *(f32 *)(out + 0xE4) = addValue + result;
            *(u32 *)(out + 0xE8) = category;
        }
        values = (u32 *)0;
        count = 0;
        max = 0;
        do { out += 8; } while (0);
        i++;
    }
}
#pragma pop
/* Deleting destructor of TBlackPlane: restore vtable, destroy child planes m_b then m_a, then free the object via operator delete when deleteFlag > 0. */ extern "C" void* deleteBlackPlane(ebi::title::TBlackPlane* self, s32 deleteFlag) {
    /* Deleting destructor of ebi::title::TBlackPlane: restore this class's vtable,
     * destroy the two child planes (m_b at 0x8, then m_a at 0x4) through their
     * virtual destructors, then free the object itself when deleteFlag > 0. */
    struct Dtor { virtual void destroy(s32); };  // virtual destructor (vtable slot 0x8)
    if (self != 0) {
        Dtor* child = *(Dtor**)&self->m_b;
        *(u32*)self = (u32)lbl_8032E3F8;  // TBlackPlane's vtable
        if (child != 0) child->destroy((s32)(volatile u8)1);
        child = *(Dtor**)&self->m_a;
        if (child != 0) child->destroy((s32)(volatile u8)1);
        if (deleteFlag > 0) fn_80128668(self);
    }
    return self;
}

/* Forwards the v1() virtual call to the m_b (back-plane) child of the TBlackPlane, viewed as a TPlaneSubShort. */ extern "C" void callBackPlaneV1(void* blackPlane) {
    /* Forward the v1() virtual call to the m_b (back-plane) child of the
     * TBlackPlane, viewed as a TPlaneSubShort. */
    ((ebi::title::TPlaneSubShort*)((ebi::title::TBlackPlane*)blackPlane)->m_b)->v1();
}

/* Forwards the virtual v1() call to the m_a (front-plane) child of the TBlackPlane. */ extern "C" void blackPlaneV1(void* plane) {
    /* Forward the virtual v1() call to the m_a (front-plane) child of the TBlackPlane. */
    ((ebi::title::TBlackPlane*)plane)->m_a->v1();
}

/* Forwards the v2() virtual call (vtable slot 0x10) to the m_b back-plane child of the TBlackPlane. */ extern "C" void forwardV2ToBackPlane(void* plane) {
    /* Forward the virtual v2() call to the m_b (back-plane) child of the TBlackPlane. */
    ((ebi::title::TBlackPlane*)plane)->m_b->v2();
}

/* TBlackPlane vtable thunk: forwards the front plane's second per-layer update method (v2) to m_a. */ extern "C" void forwardFrontPlaneV2(void* blackPlane) {
    // Forwards the virtual v2() call to the TPlaneSub member (m_a) of the given TBlackPlane.
    ((ebi::title::TBlackPlane*)blackPlane)->m_a->v2();
}

void ebi::title::TBlackPlane::updateAfterCamera() {
    /* Updates both black-plane layers after the camera transform (layer B then layer A). */
#define backPlane m_b
#define frontPlane m_a
    backPlane->v3();
    frontPlane->v3();
#undef backPlane
#undef frontPlane
}

// Forwards the virtual v4() call to the TPlaneSub member (m_a) of the given TBlackPlane.
extern "C" void callFrontPlaneV4(void* blackPlane) {
    ((ebi::title::TBlackPlane*)blackPlane)->m_a->v4();
}

/* Forwards the virtual v5() call to the m_a (front-plane) child of the TBlackPlane. */ extern "C" void blackPlaneV5(void* plane) {
    // Forwards the virtual v5() call to the TPlaneSub member (m_a) of the given TBlackPlane.
    ((ebi::title::TBlackPlane*)plane)->m_a->v5();
}

/* Forwards the v6() virtual call to the m_a front-plane child of the TBlackPlane. */ extern "C" void forwardV6ToFrontPlane(void* plane) {
    // Forwards the virtual v6() call to the TPlaneSub member (m_a) of the given TBlackPlane.
    ((ebi::title::TBlackPlane*)plane)->m_a->v6();
}

