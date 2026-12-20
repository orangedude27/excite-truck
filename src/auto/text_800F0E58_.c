// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern u32 lbl_8055DE20; /* nw4r sound library's shared dummy value (getter fn_800E9C24) */
extern u32 lbl_8055DE48; /* global nw4r sound-library pointer (getter fn_800F0E50) */

/* Static initializer: point the global sound-library pointer at the shared nw4r sound dummy value. */
void initSndLibraryPointer(void) {
#define s_sndDummy lbl_8055DE20
#define gpSndPointer lbl_8055DE48
    gpSndPointer = (unsigned int)&s_sndDummy;
#undef gpSndPointer
#undef s_sndDummy
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800F0E58_0)(void) = initSndLibraryPointer;
#pragma force_active reset
