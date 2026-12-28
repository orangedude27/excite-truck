// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void __register_global_object(void* p, void* dtor, void* allocator);
#include <types.h>
extern void* __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800FF9B8(void*, s32);
extern u8 lbl_8041D4A0[];
extern u8 sWavePlayerList[];

/* The static nw4hbm::snd::MemorySoundArchive and the node the PowerPC C++ runtime
 * uses to chain it into its global-destructor list (__register_global_object). */
#define gSoundArchive       sWavePlayerList
#define gSoundArchiveRegNode lbl_8041D4A0

/* Byte offsets of the LinkListImpl sentinel at the head of the archive. mNext
 * and mPrev are self-links into the (initially empty) doubly linked list. */
#define ARCHIVE_HEAD 0
#define ARCHIVE_NEXT 4
#define ARCHIVE_PREV 8
/* Compiler-generated global constructor: initialise the static
 * nw4hbm::snd::MemorySoundArchive's LinkListImpl sentinel to point at itself,
 * then register the archive's destructor with the C++ runtime. */
void constructMemorySoundArchive2(void) {
    void* selfNode = &gSoundArchive[ARCHIVE_NEXT];
    *(void**)&gSoundArchive[ARCHIVE_NEXT] = 0;
    *(void**)&gSoundArchive[ARCHIVE_PREV] = 0;
    *(void**)&gSoundArchive[ARCHIVE_HEAD] = 0;
    *(void**)&gSoundArchive[ARCHIVE_NEXT] = selfNode;
    *(void**)&gSoundArchive[ARCHIVE_PREV] = selfNode;
    __register_global_object(&gSoundArchive,
                             (void*)&__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800FF9B8,
                             &gSoundArchiveRegNode);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800FF980_0)(void) = constructMemorySoundArchive2;
#pragma force_active reset
