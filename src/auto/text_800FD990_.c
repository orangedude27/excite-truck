// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void __register_global_object(void* p, void* dtor, void* allocator);
extern void* __dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800FD9C8(void*, s32);
#pragma push
#pragma small_data off
extern u8 lbl_80415060[];
extern u8 gStrmPlayerList[];
#pragma pop
void constructMemorySoundArchive(void) {
    void* sentinel = &gStrmPlayerList[4];
    /* Compiler-generated constructor for the static nw4hbm::snd::MemorySoundArchive:
     * clear its LinkListImpl size/count word, self-link the sentinel so the list is
     * empty, then register the archive's destructor with the C++ runtime. */
    *(void**)&gStrmPlayerList[4] = 0;
    *(void**)&gStrmPlayerList[8] = 0;
    *(void**)&gStrmPlayerList[0] = 0;
    *(void**)&gStrmPlayerList[4] = sentinel;
    *(void**)&gStrmPlayerList[8] = sentinel;
    __register_global_object(&gStrmPlayerList,
                             (void*)&__dt__Q36nw4hbm3snd18MemorySoundArchiveFv_800FD9C8,
                             &lbl_80415060);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800FD990_0)(void) = constructMemorySoundArchive;
#pragma force_active reset
