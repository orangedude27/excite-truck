#include <types.h>

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern s32 gSharedStorageWord;

void resetSharedStorageWord(void);

/* This module's static constructor: the .ctors entry D_802ED0D8 runs it at startup. */
DECL_SECTION(".ctors") funcptr_t D_802ED0D8 = resetSharedStorageWord;

/* Static ctor (.ctors entry D_802ED0D8): zero the shared storage word that
 * other modules' sentinel pointer globals alias. */
void resetSharedStorageWord(void) {
    gSharedStorageWord = 0;
}
