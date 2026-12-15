// One static constructor of the nw4hbm sound library: it builds the module's
// global MemorySoundArchive and hands it to the C++ runtime's exit-time
// destructor chain.
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

/* MSL C++ runtime: link `obj` into the destructor chain at `chain` so that
 * `dtor` runs for it when the program exits. */
extern void __register_global_object(void* obj, void* dtor, void* chain);
extern void* __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80101474(void*, s32);

#pragma push
#pragma small_data off
extern u8 lbl_8041D4B8[];
extern u8 lbl_8041D4C4[];
#pragma pop

/* The static nw4hbm::snd::MemorySoundArchive this module defines, and the node
 * the PowerPC C++ runtime chains it into its global-destructor list with
 * (__register_global_object), so its destructor runs at exit. */
#define gSoundArchive        lbl_8041D4C4
#define gSoundArchiveRegNode lbl_8041D4B8

/* Byte offsets of the LinkListImpl at the head of the archive. mNext and mPrev
 * are self-links into the (initially empty) doubly linked list. */
#define ARCHIVE_HEAD 0
#define ARCHIVE_NEXT 4
#define ARCHIVE_PREV 8

void initMemorySoundArchive(void);

/* This module's static constructor runs at startup through this .ctors entry. */
DECL_SECTION(".ctors") funcptr_t D_802ED108 = initMemorySoundArchive;

/* Static constructor for this module's global MemorySoundArchive: build its
 * empty link list (size cleared, sentinel self-linked) and register the
 * archive's destructor with the C++ runtime. */
/* Static constructor for the global MemorySoundArchive: self-links its empty list and registers its destructor. */ void initMemorySoundArchive(void) {
    void* selfNode = &gSoundArchive[ARCHIVE_NEXT];
    *(void**)&gSoundArchive[ARCHIVE_NEXT] = 0;
    *(void**)&gSoundArchive[ARCHIVE_PREV] = 0;
    *(void**)&gSoundArchive[ARCHIVE_HEAD] = 0;
    *(void**)&gSoundArchive[ARCHIVE_NEXT] = selfNode;
    *(void**)&gSoundArchive[ARCHIVE_PREV] = selfNode;
    __register_global_object(&gSoundArchive,
                             (void*)&__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_80101474,
                             &gSoundArchiveRegNode);
}
