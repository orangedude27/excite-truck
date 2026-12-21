// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

/* The nw4r sound library's shared dummy value: several sound-library pointer
 * globals default to pointing at it, so their getters never hand back NULL.
 * Its address is returned by getSndDummyAddress. */
#define s_sndDummy sndDummyValue
extern u32 s_sndDummy;

/* Sound-library pointer global handed out by getSndPointerDefaultAddr; this module's
 * static constructor gives it its default target. */
#define gpSndPointer gpSndPointerDefault
extern u32 gpSndPointer;

void initSndPointerDefault(void);

/* Static ctor (.ctors entry): default the sound-library pointer global to the
 * nw4r sound library's shared dummy value so its getter never returns NULL. */
void initSndPointerDefault(void) {
    gpSndPointer = (unsigned int)&s_sndDummy;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800FFE88_0)(void) = initSndPointerDefault;
#pragma force_active reset
