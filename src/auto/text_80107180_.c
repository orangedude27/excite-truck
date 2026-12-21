// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern u32 lbl_8055DEA0;
extern u32 lbl_8055DE98;
/* Static constructor (installed in .ctors$00): point the head sentinel
   lbl_8055DE98 of the registered-object pointer chain at its first node
   lbl_8055DEA0, which ctorLinkObjectChainTail links on to the chain leaf gObjectChainLeaf. */
void initObjectChainHead(void) {
    lbl_8055DE98 = (u32)&lbl_8055DEA0;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80107180_0)(void) = initObjectChainHead;
#pragma force_active reset
