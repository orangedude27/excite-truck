// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern u32 gSharedStorageWord; /* shared storage word that several pointer globals alias */
extern u32 lbl_8055DE00; /* sentinel that ends a layout's pane list */

/* Static constructor (.ctors): points the layout pane-list end sentinel lbl_8055DE00
 * at the shared storage word gSharedStorageWord so the list terminates on that word. */
void initLayoutListEndSentinel(void) {
    lbl_8055DE00 = (unsigned int)&gSharedStorageWord;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800DCE04_0)(void) = initLayoutListEndSentinel;
#pragma force_active reset
