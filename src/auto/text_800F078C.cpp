// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

namespace nw4hbm { namespace snd { namespace detail {

/* nw4hbm::ut::LinkListNode: intrusive list node; it lives inside the object
 * on the list, so a sound is reached from its node at node - 0xB8. */
struct LinkNode {
    struct LinkNode *next; /* 0x00 */
    void *data;            /* 0x04 */
};

/* nw4hbm::ut::detail::LinkListImpl: list walked until the cursor equals
 * &tail, so an empty list is the one with head == NULL. */
struct LinkList {
    struct LinkNode *head; /* 0x00 */
    struct LinkNode *tail; /* 0x04 */
};

/* nw4hbm::snd::detail::SoundInstanceManager (SoundInstanceManager.h): the
 * fixed pool of sounds one player can play at a time. */
struct SoundInstanceManager {
    void *freeList;             /* 0x00 shut-down sounds, ready to be reused */
    struct LinkList activeList; /* 0x04 sounds now playing, best priority first */
};

/* nw4hbm::snd::detail::AsyncCallbackFunc: what an asynchronous load calls once
 * the data is there (success 1) or could not be read (success 0). */
typedef void (*AsyncCallbackFunc)(int success, const void *data,
                                  unsigned long size, void *arg);

/* Virtual interface carried by every sound object; the two leading
 * destructor slots put the first method at 0x08. */
struct SoundInterface {
    virtual void v0() = 0;                                /* 0x08 */
    virtual void DetachFromPlayer(int playerIndex) = 0;   /* 0x0C */
};

/* nw4hbm::snd::detail::SeqSound: a sequence (BGM) sound playing through a
 * SeqPlayer (at 0xD8); only the fields this file touches are named. */
struct SeqSound {
    /* nw4hbm::snd::detail::SeqSound::SeqLoadCallback: the SoundArchivePlayer's
     * hook that finishes an asynchronous sequence-data load.  Prepare() hands it
     * the sound and the completion function; a sound that goes away first uses
     * the 0x10 slot to drop its pending request. */
    struct SeqLoadCallback {
        virtual void v0() = 0;                         /* 0x08 */
        virtual void PrepareSeq(AsyncCallbackFunc func, void *sound,
                                unsigned long id) = 0; /* 0x0C */
        virtual void Cancel(unsigned long id) = 0;     /* 0x10 */
    };

    void *vtable;                                   /* 0x000 */
    u8 pad_004[0x0B8 - 0x004];
    struct LinkNode link;                           /* 0x0B8 node in activeList */
    u8 pad_0C0[0x1E4 - 0x0C0];
    struct SoundInstanceManager *instanceManager;   /* 0x1E4 owner's sound pool */
    u8 isAsyncLoading;                              /* 0x1E8 sequence data still being read */
    struct SeqLoadCallback *asyncCallback;          /* 0x1EC */
    unsigned long asyncCallbackArg;                 /* 0x1F0 argument for that callback */
    void Shutdown();
    void SetPlayerPriority(int);
    void Prepare(const struct SeqLoadCallback *callback, unsigned long id);
};

}}}
namespace nw4hbm { namespace ut { struct LinkListNode; }}
namespace nw4hbm { namespace ut { namespace detail {
struct LinkListImpl { void Erase(nw4hbm::ut::LinkListNode*); };
}}}
extern "C" void __ct__Q44nw4r3snd6detail10BasicSoundFv(void);
extern "C" void constructSeqPlayer(void *, const void *);
extern "C" char sSeqSoundVtable[];
extern "C" void *__dt__Q46nw4hbm2ut6detail12LinkListImplFv(void*, unsigned int);
extern "C" void fn_80128668(void*);

extern "C" void __dt__Q46nw4hbm3snd6detail9SeqPlayerFv(s32 arg0 = 0);


extern "C" void clearSoundBackref(s32);
extern "C" u32 gpSndLibraryPointer;

/* Destroys a nw4hbm::snd::MemorySoundArchive (base LinkListImpl subobject) and,
 * if shouldDelete > 0, frees the storage. */
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800F078C(void *self, int shouldDelete) {
    if (self != 0) {
        __dt__Q46nw4hbm2ut6detail12LinkListImplFv(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

/* Destructor thunk: the SeqPlayer base subobject lies 8 bytes below the incoming
   `this` pointer, so shift it back by 8 before delegating to SeqPlayer's destructor. */
/* SeqPlayer deleting-destructor thunk: shifts this back 8 bytes to the base subobject and tail-calls SeqPlayer's destructor. */ extern "C" void seqPlayerDtorThunk(s32 derivedThis) {
    __dt__Q46nw4hbm3snd6detail9SeqPlayerFv(derivedThis - 8);
}

/* Construct a nw4hbm::snd::detail::SeqSound: initialize the base BasicSound,
 * install the SeqSound vtable, initialize the embedded SeqPlayer at +0xD8,
 * and set up the initial instance-manager/state fields. */
extern "C" void *constructSeqSound(void *sound, s32 instanceManager) {
    nw4hbm::snd::detail::SeqSound *seq = (nw4hbm::snd::detail::SeqSound *)sound;
    __ct__Q44nw4r3snd6detail10BasicSoundFv();
    seq->vtable = sSeqSoundVtable;
    constructSeqPlayer((u8 *)sound + 0xD8, sSeqSoundVtable);
    seq->instanceManager = (nw4hbm::snd::detail::SoundInstanceManager *)instanceManager;
    *(s32 *)((u8 *)sound + 0x1E0) = 0;
    seq->isAsyncLoading = 0;
    seq->asyncCallback = 0;
    return sound;
}

extern "C" void InitParam__Q44nw4r3snd6detail10BasicSoundFv(void);
extern "C" void constructSeqPlayer(void*, const void*);
extern "C" void __ct__Q44nw4r3snd6detail10BasicSoundFv(void);
extern "C" void *__dt__Q46nw4hbm2ut6detail12LinkListImplFv(void*, unsigned int);
extern "C" void fn_80128668(void*);
#pragma push
#pragma small_data off
extern "C" u8 roSeqSoundCppFile[];
extern "C" u8 roSeqBaseNullPtrMsg[];
#pragma pop
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char*, int, const char*, ...);
extern "C" void Setup__Q46nw4hbm3snd6detail9SeqPlayerFPQ46nw4hbm3snd6detail17SeqTrackAllocatorUliPQ46nw4hbm3snd6detail14NoteOnCallback(void*, unsigned long, int, int, void*);
/* Re-initializes a SeqSound's base BasicSound parameters, then clears its
 * pending asynchronous sequence-load callback (+0x1EC) and argument (+0x1F0). */
/* Re-initialize a SeqSound's BasicSound parameters and clear its pending async sequence-load callback. */ extern "C" void initSeqSound(void *sound) {
    InitParam__Q44nw4r3snd6detail10BasicSoundFv();
    ((nw4hbm::snd::detail::SeqSound *)sound)->asyncCallback = 0;
    ((nw4hbm::snd::detail::SeqSound *)sound)->asyncCallbackArg = 0;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void Setup__Q46nw4hbm3snd6detail8SeqSoundFPQ46nw4hbm3snd6detail17SeqTrackAllocatorUliPQ46nw4hbm3snd6detail14NoteOnCallback(void *arg0, void *arg1, unsigned long arg2, int arg3, void *arg4) {
    struct VtableProxy {
        virtual void slot0() = 0;
        virtual void slot1() = 0;
        virtual void slot2() = 0;
        virtual void slot3() = 0;
        virtual void slot4() = 0;
        virtual void slot5() = 0;
        virtual void slot6() = 0;
        virtual void slot7() = 0;
        virtual void slot8() = 0;
        virtual void slot9() = 0;
        virtual void slot10() = 0;
        virtual void slot11() = 0;
        virtual void slot12() = 0;
        virtual void slot13() = 0;
        virtual void slot14() = 0;
        virtual void slot15() = 0;
        virtual void slot16() = 0;
        virtual void slot17() = 0;
        virtual void slot18() = 0;
        virtual void slot19() = 0;
        virtual void method() = 0;
    };
    char (*panicBase)[0x40] = (char (*)[0x40])roSeqSoundCppFile;
    if (arg4 == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)&(*panicBase)[0], 0x57, (const char *)&(*panicBase)[0x14]);
    if (*(s32 *)((u8 *)arg0 + 0x10) == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)&(*panicBase)[0], 0x58, (const char *)&(*panicBase)[0x40]);
    ((VtableProxy *)arg0)->method();
    Setup__Q46nw4hbm3snd6detail9SeqPlayerFPQ46nw4hbm3snd6detail17SeqTrackAllocatorUliPQ46nw4hbm3snd6detail14NoteOnCallback((u8 *)arg0 + 0xD8, (unsigned long)arg1, (int)arg2, arg3, arg4);
}
#pragma pop
extern "C" void SetSeqData__Q46nw4hbm3snd6detail9SeqPlayerFPCvl(void*, const void*, long);
#pragma small_data off
extern "C" u8 roSeqBaseNullPtrMsg[];
extern "C" void SetSeqData__Q46nw4hbm3snd6detail9SeqPlayerFPCvl(void*, const void*, s32);
extern "C" void Prepare__Q46nw4hbm3snd6detail8SeqSoundFPCvl(void* this_, const void* seqBase, s32 seqSize) {
    /* nw4hbm::snd::detail::SeqSound::Prepare: validate sequence base pointer, then set sequence data on the embedded SeqPlayer at +0xD8. */
    if (seqBase == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char*)roSeqSoundCppFile, 0x70, (const char*)roSeqBaseNullPtrMsg);
    SetSeqData__Q46nw4hbm3snd6detail9SeqPlayerFPCvl((u8*)this_ + 0xD8, seqBase, seqSize);
}

#pragma push
#pragma small_data off
extern "C" u8 roCallbackNullPtrMsg[];
#pragma pop
extern "C" void NotifyLoadAsyncEndSeqData__Q46nw4hbm3snd6detail8SeqSoundFbPCvlPv(int, const void *, unsigned long, void *);
#pragma push
#pragma small_data off
#pragma pop
#pragma push
#pragma scheduling on
extern "C" void Prepare__Q46nw4hbm3snd6detail8SeqSoundFPCQ56nw4hbm3snd6detail8SeqSound15SeqLoadCallbackUl(void *seqSound, const void *callback, unsigned long id) {
    /* SeqSound::Prepare: hand the async-load callback and id to the archive player, then cache them on the sound with the loading flag set. */
    struct SeqLoadCallback {
        virtual void v0();
        virtual void Invoke(void (*)(int, const void *, unsigned long, void *), void *, unsigned long) const;
    };
    if (callback == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)roSeqSoundCppFile, 0x80, (const char *)roCallbackNullPtrMsg);
    if (callback != 0) {
        ((const SeqLoadCallback *)callback)->Invoke(
            NotifyLoadAsyncEndSeqData__Q46nw4hbm3snd6detail8SeqSoundFbPCvlPv, seqSound, id);
    *(void **)((u8 *)seqSound + 0x1EC) = (void *)callback;
    *(unsigned long *)((u8 *)seqSound + 0x1F0) = id;
    *(volatile u8 *)((u8 *)seqSound + 0x1E8) = 1;
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void NotifyLoadAsyncEndSeqData__Q46nw4hbm3snd6detail8SeqSoundFbPCvlPv(int arg0, const void *arg1, unsigned long arg2, void *arg3) {
    struct Vt {
        virtual void s0();
        virtual void s1();
        virtual void s2();
        virtual void s3();
        virtual void s4(int);
    };
    const char *f = (const char *)roSeqSoundCppFile;
    if (arg3 == 0) Panic__Q26nw4hbm2dbFPCciPCce(f + 0, 0x9A, f + 0xA0);
    *(u8 *)((u8 *)arg3 + 0x1E8) = 0;
    if (arg0 == 0) {
        ((Vt *)arg3)->s4(0);
        return;
    }
    if (arg1 == 0) Panic__Q26nw4hbm2dbFPCciPCce(f + 0, 0x70, f + 0x74);
    SetSeqData__Q46nw4hbm3snd6detail9SeqPlayerFPCvl((u8 *)arg3 + 0xD8, arg1, (s32)arg2);
}
#pragma pop
extern "C" void Shutdown__Q46nw4hbm3snd6detail10BasicSoundFv(void *);
extern "C" s32 OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(s32);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void *, void *);
extern "C" void pushNodeOntoListAtomic(void *, void *);
extern "C" const char roSoundInstanceManagerFile[];
extern "C" const char roSoundNullPtrMsg[];
extern "C" const char roLinkListFile[]; /* "LinkList.h" - panic file in list inserts */
extern "C" const char roNullPtrMsg[]; /* "NW4HBM:Pointer must not be NULL (p)" */
void nw4hbm::snd::detail::SeqSound::Shutdown() {
    int interrupts;
    struct SoundInstanceManager *manager;

    /* Shut this sequence sound down: drop a sequence-data load that is still
     * being read in, shut the base sound down, take the sound off its
     * player's active list, detach it from the sequence player and hand it
     * back to the player's sound pool. */
    if (isAsyncLoading != 0) {
        struct SeqLoadCallback *callback = asyncCallback;
        if (callback != 0) {
            callback->Cancel(asyncCallbackArg);
        }
    }
    Shutdown__Q46nw4hbm3snd6detail10BasicSoundFv(this);
    manager = instanceManager;
    if (this == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(roSoundInstanceManagerFile, 0x86, roSoundNullPtrMsg);
    interrupts = OSDisableInterrupts();
    if (manager->activeList.head == 0) {
        OSRestoreInterrupts(interrupts);
        return;
    }
    if (this == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(roLinkListFile, 0x233, roNullPtrMsg);
    Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(&manager->activeList, &link);
    ((struct SoundInterface *)this)->DetachFromPlayer(-1);
    pushNodeOntoListAtomic(manager, this);
    OSRestoreInterrupts(interrupts);
}

/* Destroys a shdStateMachine: destructs the embedded nw4hbm::snd::detail::SeqPlayer
 * subobject at offset 0xD8, then optionally deletes the object. */
extern "C" s32 __dt__15shdStateMachineFv(s32 object, s32 shouldDelete) {
    if (object != 0) {
        ((void (*)(s32, s32))__dt__Q46nw4hbm3snd6detail9SeqPlayerFv)(object + 0xD8, -1);
        if (shouldDelete > 0) {
            fn_80128668((void *)object);
        }
    }
    return object;
}

#pragma push
#pragma small_data off
extern "C" u8 roPriorityOutOfBoundsMsg[];
#pragma pop
extern "C" void SetChannelPriority__Q46nw4hbm3snd6detail9SeqPlayerFi(void *, int);
#pragma push
#pragma small_data off
#pragma pop
extern "C" void SetChannelPriority__Q46nw4hbm3snd6detail8SeqSoundFi(void *seqSound, int priority) {
    /* Set the sequence sound's channel priority (0-127), panicking if out of range, then forward to its SeqPlayer. */
    int isValid = 0;
    if (priority >= 0 && priority <= 0x7F) isValid = 1;
    if (isValid == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)roSeqSoundCppFile, 0xE9, (const char *)roPriorityOutOfBoundsMsg, priority, 0, 0x7F);
    SetChannelPriority__Q46nw4hbm3snd6detail9SeqPlayerFi((u8 *)seqSound + 0xD8, priority);
}
extern "C" void SetPlayerPriority__Q46nw4hbm3snd6detail10BasicSoundFi(void *, int);
extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void *, void **, void *);
extern "C" const char roLinkListFile23D[];
extern "C" const char roNullPtrMsg23D[];
#pragma push
#pragma use_lmw_stmw off
struct SeqSoundPrio {
    u8 pad0[0x40];
    s32 basePriority;
    u8 pad1[0x34];
    u8 priorityOffset;
    u8 pad2[0x43];
    u8 soundNode[4];
    u8 pad3[0x12C];
    void *list;
};
struct SeqListLink {
    void *next;
    u8 pad[0x30];
    s32 basePriority;
    u8 pad2[0x34];
    u8 priorityOffset;
};

/* Set this sequence sound's player priority and re-sort it into its player's
 * active-sound list: unlink it, walk to the first sound with a lower effective
 * priority (base +0x40 plus offset +0x74, clamped to 0..127) and insert there. */
extern "C" void SetPlayerPriority__Q46nw4hbm3snd6detail8SeqSoundFi(void* seqSound, int playerPriority) {
    #pragma opt_common_subs off
    void* node;
    void* sentinel;
    void* priorityList;
    int ourPriority;
    void* linkNode;

    SetPlayerPriority__Q46nw4hbm3snd6detail10BasicSoundFi(seqSound, playerPriority);
    int rawPriority = *(unsigned char*)((unsigned char*)seqSound + 0x74) + *(int*)((unsigned char*)seqSound + 0x40);
    if (rawPriority > 0x7F) {
        ourPriority = 0x7F;
    } else {
        ourPriority = rawPriority < 0 ? 0 : rawPriority;
    }
    priorityList = *(void**)((unsigned char*)seqSound + 0x1e4);
    if (seqSound == 0) Panic__Q26nw4hbm2dbFPCciPCce(roLinkListFile, 0x233, roNullPtrMsg);
    linkNode = (unsigned char*)seqSound + 0xb8;
    Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode((unsigned char*)priorityList + 4, linkNode);
    struct { u32 v; } cursorHolder;
    struct { u32 v; } endHolder;
    cursorHolder.v = *(u32 *)((char *)priorityList + 8);
    endHolder.v = (u32)((char *)priorityList + 8);
    u32 &cursor = cursorHolder.v;
    u32 &end = endHolder.v;
    while (cursor != end) {
        int otherPriority;
        if (cursor == 0) Panic__Q26nw4hbm2dbFPCciPCce(roLinkListFile23D, 0x23d, roNullPtrMsg23D);
        int rawNodePriority = *(unsigned char*)(cursor - 0x44) + *(int*)(cursor - 0x78);
        if (rawNodePriority > 0x7F) {
            otherPriority = 0x7F;
        } else {
            otherPriority = rawNodePriority < 0 ? 0 : rawNodePriority;
        }
        if (ourPriority < otherPriority) break;
        cursor = *(u32 *)cursor;
    }
    if (seqSound == 0) Panic__Q26nw4hbm2dbFPCciPCce(roLinkListFile, 0x233, roNullPtrMsg);
    void* insertPoint = (void*)cursor;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode((unsigned char*)priorityList + 4, &insertPoint, linkNode);
}
#pragma pop
// Returns nonzero when the SeqSound has a player/handle assigned (field +0x1E0).
extern "C" s32 isSeqSoundTempSpecialHandleAttached(void* sound) {
    return *(s32*)((u8*)sound + 0x1E0) != 0;
}

/* Detach the SoundHandle assigned to this SeqSound (the pointer at +0x1E0). */
extern "C" void clearSeqSoundHandleBackref(void* sound) {
    clearSoundBackref(*(s32*)((u8*)sound + 0x1E0));
}

extern "C" s32 getSeqSoundSubobjectAtD8(s32 base) {
    /* Return the address of the member/subobject at offset 0xD8 within the sound object `base`. */
    return base + 0xD8;
}

/* Returns a pointer to the field/sub-object held at offset +0xD8 of the given sound object. */
extern "C" s32 getSeqSoundSubobject0xD8(s32 object) {
    return object + 0xD8;
}

extern "C" u32* getSndPointerAddr(void) {
#define gpSndPointer gpSndLibraryPointer
    /* Return the address of the global nw4r sound-library pointer (gpSndPointer). */
    return &gpSndPointer;
#undef gpSndPointer
}

