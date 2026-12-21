// One static constructor of the nw4hbm sound library's streaming-sound module:
// it gives a sound-library object pointer its default target, the shared nw4r
// sound dummy value.
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

/* The nw4r sound library's shared dummy value: several sound-library pointer
 * globals default to pointing at it, so their getters never hand back NULL. */
#define s_sndDummy sndDummyValue
extern u32 s_sndDummy;

/* Sound-library object pointer, handed out by getStrmSoundObjectPointerPtr (StrmSound unit);
 * this module's static constructor gives it its default target. */
#define gpSndObject gpStrmSoundObject
extern u32 gpSndObject;

void initSndObjectPointer(void);

/* This module's static constructor runs at startup through this .ctors entry. */
DECL_SECTION(".ctors") funcptr_t D_802ED0FC = initSndObjectPointer;

/* Static constructor: point the sound-library object pointer gpSndObject
   (gpStrmSoundObject) at the nw4r sound library's shared dummy value s_sndDummy (sndDummyValue). */
void initSndObjectPointer(void) {
    gpSndObject = (u32)&s_sndDummy;
}
