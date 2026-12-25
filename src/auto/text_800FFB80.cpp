// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

namespace nw4hbm { namespace snd { namespace detail {
struct WsdTrack { struct WsdCallback; };
class WaveSound {
public:
    virtual void unk_00() = 0;
    virtual void unk_04() = 0;
    virtual void unk_08() = 0;
    virtual void unk_0c() = 0;
    virtual void unk_10() = 0;
    virtual void unk_14() = 0;
    virtual void unk_18() = 0;
    virtual void unk_1c() = 0;
    virtual void unk_20() = 0;
    virtual void unk_24() = 0;
    virtual void unk_28() = 0;
    virtual void unk_2c() = 0;
    virtual void unk_30() = 0;
    virtual void unk_34() = 0;
    virtual void unk_38() = 0;
    virtual void unk_3c() = 0;
    virtual void unk_40() = 0;
    virtual void unk_44() = 0;
    virtual void unk_48() = 0;
    virtual void unk_4c() = 0;
    virtual void unk_0x58() = 0;
    void Prepare(const void *, long, int, const WsdTrack::WsdCallback *, unsigned long);
};
}}}

typedef unsigned int u32;
extern "C" u32 gpSndPointerDefault;
extern "C" void detachWsdPlayerHandle(int);
extern "C" void *__dt__Q46nw4hbm2ut6detail12LinkListImplFv(void *, unsigned int);
extern "C" void *fn_80128668(void *);
extern "C" void __ct__Q44nw4r3snd6detail10BasicSoundFv(void *);
extern "C" void __ct__Q46nw4hbm3snd6detail9WsdPlayerFv(void *, void *);
extern "C" char waveSoundVtable[];
extern "C" void *__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800FF9B8(void *self, int shouldDelete) {
    /* Scalar deleting destructor: destroy the base link-list impl, then free this object when requested. */
    if (self != 0) {
        __dt__Q46nw4hbm2ut6detail12LinkListImplFv(self, 0);
        if (shouldDelete > 0) fn_80128668(self);
    }
    return self;
}

/* Construct a WaveSound: initialize its BasicSound base, set vtable waveSoundVtable,
 * construct the embedded WsdPlayer at +0xD8, store the owner/player pointer at +0x1B0,
 * and clear the field at +0x1AC. */
extern "C" void *constructWaveSound(void *sound, int owner) {
    __ct__Q44nw4r3snd6detail10BasicSoundFv(sound);
    *(void **)sound = waveSoundVtable;
    __ct__Q46nw4hbm3snd6detail9WsdPlayerFv((char *)sound + 0xD8, waveSoundVtable);
    *(int *)((char *)sound + 0x1B0) = owner;
    *(int *)((char *)sound + 0x1AC) = 0;
    return sound;
}

extern "C" int deleteObjectIfDeleting25(int ptr, int count) {
    extern void fn_80128668(void);
    /* Free ptr via the mode-3 pool allocator when it is non-null and count is positive; return ptr unchanged. */
    if (ptr != 0 && count > 0) fn_80128668();
    return ptr;
}

extern "C" const char sndWaveSoundFile[];
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
extern "C" void Prepare__Q46nw4hbm3snd6detail9WsdPlayerFPCviiPCQ56nw4hbm3snd6detail8WsdTrack11WsdCallbackUl(void *, const void *, long, int, const nw4hbm::snd::detail::WsdTrack::WsdCallback *, unsigned long);
#pragma use_lmw_stmw off
void nw4hbm::snd::detail::WaveSound::Prepare(const void *arg1, long arg2, int arg3, const nw4hbm::snd::detail::WsdTrack::WsdCallback *arg4, unsigned long arg5) {
    const char *base = sndWaveSoundFile;
    if (arg1 == 0) Panic__Q26nw4hbm2dbFPCciPCce(sndWaveSoundFile, 0x43, base + 0x18);
    if (arg4 == 0) Panic__Q26nw4hbm2dbFPCciPCce(sndWaveSoundFile, 0x44, base + 0x48);
    if (*(int *)((char *)this + 0x10) == 0) Panic__Q26nw4hbm2dbFPCciPCce(sndWaveSoundFile, 0x45, base + 0x74);
    this->unk_0x58();
    Prepare__Q46nw4hbm3snd6detail9WsdPlayerFPCviiPCQ56nw4hbm3snd6detail8WsdTrack11WsdCallbackUl((char *)this + 0xD8, arg1, arg2, arg3, arg4, arg5);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void Shutdown__Q46nw4hbm3snd6detail9WaveSoundFv_800FFB80(void *self) {
    extern void Shutdown__Q46nw4hbm3snd6detail10BasicSoundFv(void*);
    extern int OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(int);
    extern void pushNodeOntoListAtomic(void*, void*);
    extern const char soundInstanceManagerFile[];
    extern const char nullPointerMsgA[];
    extern const char linkListFileA[];
    extern const char nullPointerMsgB[];
    extern void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void*, void*);

    struct SoundList { void *head; void *tail; };
    struct WaveSoundPlayer { int unk0; struct SoundList activeList; };
    struct LinkNode { char pad[0]; };
    struct WaveSoundVTable {
        virtual void m0();
        virtual void DetachFromPlayer(int playerIndex);
    };
    struct WaveSoundObj { void *vtable; char pad[0xB8 - 4]; struct LinkNode link; };

    struct WaveSoundObj *sound = (struct WaveSoundObj *)self;
    int interrupts;
    struct WaveSoundPlayer *player;

    /* Shut down this wave sound and remove it from its owning player's active sound list. */
    Shutdown__Q46nw4hbm3snd6detail10BasicSoundFv(self);
    player = *(struct WaveSoundPlayer **)((char *)self + 0x1B0);
    if (self == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(soundInstanceManagerFile, 0x86, nullPointerMsgA);
    interrupts = OSDisableInterrupts();
    if (player->activeList.head == 0) {
        OSRestoreInterrupts(interrupts);
        return;
    }
    if (self == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(linkListFileA, 0x233, nullPointerMsgB);
    Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(&player->activeList, &sound->link);
    ((struct WaveSoundVTable *)self)->DetachFromPlayer(-1);
    pushNodeOntoListAtomic(player, self);
    OSRestoreInterrupts(interrupts);
}
#pragma pop

#pragma use_lmw_stmw reset
/* Deleting destructor for a memory-ring source-3 object: free it via the C++ deallocator when the delete flag is positive, then return the pointer. */ extern "C" int freeRing3ObjectIfDeleting(int obj, int flag) {
    extern void fn_80128668(void);
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (obj != 0 && flag > 0) fn_80128668();
    return obj;
}

/* Set the channel priority on this wave sound (0..127) and forward to its sequence player. */
extern "C" void SetChannelPriority__Q46nw4hbm3snd6detail9WaveSoundFi_800FFC9C(int self, int priority) {
    extern const char sndWaveSoundFile[];
    extern const char priorityBoundsMsg[];
    extern void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
    extern void SetChannelPriority__Q46nw4hbm3snd6detail9SeqPlayerFi_80100FA8(int, int);
    int isValid = 0;
    if (priority >= 0 && priority <= 0x7F) isValid = 1;
    if (isValid == 0) Panic__Q26nw4hbm2dbFPCciPCce(sndWaveSoundFile, 0x85, priorityBoundsMsg, priority, 0, 0x7F);
    SetChannelPriority__Q46nw4hbm3snd6detail9SeqPlayerFi_80100FA8(self + 0xD8, priority);
}

extern "C" void SetPlayerPriority__Q46nw4hbm3snd6detail10BasicSoundFi(void *, int);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void *, void *);
extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void *, void **, void *);
extern "C" const char linkListFileA[];
extern "C" const char nullPointerMsgB[];
extern "C" const char linkListFileB[];
extern "C" const char nullPointerMsgC[];
#pragma opt_propagation off
extern "C" void SetPlayerPriority__Q46nw4hbm3snd6detail9WaveSoundFi_800FFD24(void* sound, int requestedPriority) {
    /* WaveSound::SetPlayerPriority: forward the request to BasicSound, then remove
     * this sound from the player's priority-sorted list and reinsert it at the slot
     * matching its own priority clamped to 0..0x7F. */
    #pragma opt_common_subs off
    void* node;
    void* sentinel;
    void* priorityList;
    int soundPriority;
    void* listNode;

    SetPlayerPriority__Q46nw4hbm3snd6detail10BasicSoundFi(sound, requestedPriority);
    int rawPriority = *(unsigned char*)((unsigned char*)sound + 0x74) + *(int*)((unsigned char*)sound + 0x40);
    if (rawPriority > 0x7F) {
        soundPriority = 0x7F;
    } else {
        soundPriority = rawPriority < 0 ? 0 : rawPriority;
    }
    priorityList = *(void**)((unsigned char*)sound + 0x1b0);
    if (sound == 0) Panic__Q26nw4hbm2dbFPCciPCce(linkListFileA, 0x233, nullPointerMsgB);
    listNode = (unsigned char*)sound + 0xb8;
    Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode((unsigned char*)priorityList + 4, listNode);
    struct { u32 v; } nodeHolder;
    struct { u32 v; } sentinelHolder;
    nodeHolder.v = *(u32 *)((char *)priorityList + 8);
    sentinelHolder.v = (u32)((char *)priorityList + 8);
    u32 &cursor = nodeHolder.v;
    u32 &listEnd = sentinelHolder.v;
    while (cursor != listEnd) {
        int nodePriority;
        if (cursor == 0) Panic__Q26nw4hbm2dbFPCciPCce(linkListFileB, 0x23d, nullPointerMsgC);
        int rawNodePriority = *(unsigned char*)(cursor - 0x44) + *(int*)(cursor - 0x78);
        if (rawNodePriority > 0x7F) {
            nodePriority = 0x7F;
        } else {
            nodePriority = rawNodePriority < 0 ? 0 : rawNodePriority;
        }
        if (soundPriority < nodePriority) break;
        cursor = *(u32 *)cursor;
    }
    if (sound == 0) Panic__Q26nw4hbm2dbFPCciPCce(linkListFileA, 0x233, nullPointerMsgB);
    void* insertPos = (void*)cursor;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode((unsigned char*)priorityList + 4, &insertPos, listNode);
}
#pragma opt_propagation reset
/* Return non-zero when this WaveSound's +0x1AC field is set (the value passed
 * to waveSoundDetachHandle, cleared by the constructor constructWaveSound). */
/* Return 1 when this wave sound has a temp special handle attached (WaveSound::mTempSpecialHandle at +0x1AC, non-null), else 0. */ extern "C" int isWaveSoundTempSpecialHandleAttached(void *waveSound) {
    return *(int *)((char *)waveSound + 0x1AC) != 0;
}

/* Detaches this wave sound from its SoundHandle: passes the handle stored at +0x1AC to
 * SoundHandle::DetachSound (detachWsdPlayerHandle), which clears the handle and the sound's back-reference. */
extern "C" void waveSoundDetachHandle(void *sound) {
    detachWsdPlayerHandle(*(int *)((char *)sound + 0x1AC));
}

/* Return the address of the embedded WsdPlayer (at +0xD8 of the WaveSound object). */
/* Returns the address of the WsdPlayer embedded at +0xD8 of a WaveSound. */ extern "C" int getWaveSoundPlayer(int waveSound) {
    return waveSound + 0xD8;
}

/* Returns the address of the WsdPlayer embedded in this WaveSound, at +0xD8. */
extern "C" int waveSoundGetPlayerAddress(int sound) { return sound + 0xD8; }

/* Return the address of gpSndPointerDefault, the sound-library pointer global that initSndPointerDefault defaults to &sndDummyValue. */ extern "C" u32 *getSndPointerDefaultAddr(void) {
    /* Return the address of the sound-library pointer global initialized to the shared nw4r sound dummy value. */
    return &gpSndPointerDefault;
}
#pragma use_lmw_stmw off
