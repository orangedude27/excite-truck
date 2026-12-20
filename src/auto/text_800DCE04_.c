// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern u32 lbl_8055DDF8; /* shared storage word that several pointer globals alias */
extern u32 lbl_8055DE00; /* sentinel that ends a layout's pane list */

/* Static initializer: point the layout list-end sentinel at the shared storage word. */
void initLayoutListEndSentinel(void) {
#define gSharedStorageWord lbl_8055DDF8
#define gLayoutListEnd lbl_8055DE00
    gLayoutListEnd = (unsigned int)&gSharedStorageWord;
#undef gLayoutListEnd
#undef gSharedStorageWord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800DCE04_0)(void) = initLayoutListEndSentinel;
#pragma force_active reset
