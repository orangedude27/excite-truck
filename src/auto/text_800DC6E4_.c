#include <types.h>

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern s32 lbl_8055DDF8;

void resetSharedStorageWord(void);

/* This module's static constructor: the .ctors entry D_802ED0D8 runs it at startup. */
DECL_SECTION(".ctors") funcptr_t D_802ED0D8 = resetSharedStorageWord;

/* Clear the shared storage word (lbl_8055DDF8) that several pointer globals
 * alias: other modules' static constructors point their sentinel pointers at it. */
void resetSharedStorageWord(void) {
    lbl_8055DDF8 = 0;
}
