// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern u32 lbl_8055DEA0;
extern u32 lbl_8055DE98;
/* Static constructor (installed in .ctors$00): point the global sentinel
 * pointer lbl_8055DE98 at lbl_8055DEA0, the next node in the chain. */
void initObjectChainHead(void) {
#define gpSentinelPointer lbl_8055DE98
#define gpNextChainNode lbl_8055DEA0
    gpSentinelPointer = (u32)&gpNextChainNode;
#undef gpNextChainNode
#undef gpSentinelPointer
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80107180_0)(void) = initObjectChainHead;
#pragma force_active reset
