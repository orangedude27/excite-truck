// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern "C" void __dt__Q46nw4hbm3snd6detail9SeqPlayerFv(void);
extern "C" void fn_80128668(void *);
extern "C" void clearSoundBackref(s32);
extern "C" u32 gpSndLibraryPointer;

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
extern "C" u8 roSeqSoundCppFile[]; /* "snd_SeqSound.cpp" */
extern "C" u8 roPriorityOutOfBoundsMsg[]; /* "priority is out of bounds(%d)\n%d" */
#pragma pop
#define sSeqSoundFile roSeqSoundCppFile
#define sPriorityOutOfBoundsMsg roPriorityOutOfBoundsMsg
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
extern "C" void SetChannelPriority__Q46nw4hbm3snd6detail9SeqPlayerFi(void *, int);
extern "C" void SetChannelPriority__Q46nw4hbm3snd6detail8SeqSoundFi(void *seqSound, int priority) {
    /* Set the sequence sound's channel priority (0-127), panicking if out of range, then forward to its SeqPlayer. */
    int isValid = 0;
    if (priority >= 0 && priority <= 0x7F) isValid = 1;
    if (isValid == 0) Panic__Q26nw4hbm2dbFPCciPCce((const char *)sSeqSoundFile, 0xE9, (const char *)sPriorityOutOfBoundsMsg, priority, 0, 0x7F);
    SetChannelPriority__Q46nw4hbm3snd6detail9SeqPlayerFi((u8 *)seqSound + 0xD8, priority);
}
extern "C" void SetPlayerPriority__Q46nw4hbm3snd6detail10BasicSoundFi(void *, int);
extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void *, void *);
extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void *, void **, void *);
#pragma push
#pragma small_data off
extern "C" const char roLinkListFile[]; /* "LinkList.h" copy used by the 0x233 checks */
extern "C" const char roNullPtrMsg[]; /* "NW4HBM:Pointer must not be NULL" copy, 0x233 */
extern "C" const char roLinkListFile23D[]; /* second "LinkList.h" copy, 0x23d check */
extern "C" const char roNullPtrMsg23D[]; /* second NULL-message copy, 0x23d */
#pragma pop
#define sLinkListFile roLinkListFile
#define sNullPtrMsg roNullPtrMsg
#define sLinkListFile23D roLinkListFile23D
#define sNullPtrMsg23D roNullPtrMsg23D
#pragma push
#pragma use_lmw_stmw off

/* Set this sequence sound's player priority and re-sort it into its player's
 * active-sound list: unlink it, walk to the first sound with a lower effective
 * priority (base +0x40 plus offset +0x74, clamped to 0..127) and insert there. */
extern "C" void SetPlayerPriority__Q46nw4hbm3snd6detail8SeqSoundFi(void* seqSound, int playerPriority) {
    #pragma opt_common_subs off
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
    if (seqSound == 0) Panic__Q26nw4hbm2dbFPCciPCce(sLinkListFile, 0x233, sNullPtrMsg);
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
        if (cursor == 0) Panic__Q26nw4hbm2dbFPCciPCce(sLinkListFile23D, 0x23d, sNullPtrMsg23D);
        int rawNodePriority = *(unsigned char*)(cursor - 0x44) + *(int*)(cursor - 0x78);
        if (rawNodePriority > 0x7F) {
            otherPriority = 0x7F;
        } else {
            otherPriority = rawNodePriority < 0 ? 0 : rawNodePriority;
        }
        if (ourPriority < otherPriority) break;
        cursor = *(u32 *)cursor;
    }
    if (seqSound == 0) Panic__Q26nw4hbm2dbFPCciPCce(sLinkListFile, 0x233, sNullPtrMsg);
    void* insertPoint = (void*)cursor;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode((unsigned char*)priorityList + 4, &insertPoint, linkNode);
}
#pragma pop
/* Return true when the SeqSound has a temp special handle attached (mTempSpecialHandle at +0x1E0). */
extern "C" s32 isSeqSoundTempSpecialHandleAttached(void* p_sound) {
    return *(s32*)((u8*)p_sound + 0x1E0) != 0;
}

/* SeqSound: clear the back-reference of the SoundHandle slot stored at +0x1E0. */
extern "C" void clearSeqSoundHandleBackref(void* sound) {
    clearSoundBackref(*(s32*)((u8*)sound + 0x1E0));
}

/* Address adjuster: return the pointer to the member/subobject at offset 0xD8 of the sound object. */
extern "C" s32 getSeqSoundSubobjectAtD8(s32 base) {
    return base + 0xD8;
}

/* Return the address of the sub-object stored at byte +0xD8 of this SeqSound object. */
extern "C" s32 getSeqSoundSubobject0xD8(s32 object) {
    return object + 0xD8;
}

extern "C" u32* getSndPointerAddr(void) {
#define gpSndPointer gpSndLibraryPointer
    /* Address of the global nw4r sound-library pointer (gpSndPointer), which
       initSndLibraryPointer aims at the shared sndDummyValue. */
    return &gpSndPointer;
#undef gpSndPointer
}

