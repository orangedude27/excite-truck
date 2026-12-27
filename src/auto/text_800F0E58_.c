// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern u32 sndDummyValue; /* nw4r sound library's shared dummy value (getter getSndDummyAddress) */
extern u32 gpSndLibraryPointer; /* global nw4r sound-library pointer (getter getSndPointerAddr) */

/* Static constructor: point the global nw4r sound-library pointer (gpSndLibraryPointer,
   getter getSndPointerAddr) at the shared sound dummy value sndDummyValue (getter getSndDummyAddress). */
void initSndLibraryPointer(void) {
    gpSndLibraryPointer = (unsigned int)&sndDummyValue;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800F0E58_0)(void) = initSndLibraryPointer;
#pragma force_active reset
