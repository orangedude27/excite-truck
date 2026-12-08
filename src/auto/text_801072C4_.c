// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern u32 lbl_8055DEA8; /* leaf of the registered-object pointer chain (getter fn_801076BC) */
extern u32 lbl_8055DEA0; /* chain node that links to the leaf, after the sentinel at lbl_8055DE98 */
void fn_801072C4(void);

#pragma section ".ctors$00"
DECL_SECTION(".ctors$00") funcptr_t D_802ED110 = fn_801072C4;

/* Static initializer (installed in .ctors$00): link the registered-object chain
 * node (lbl_8055DEA0) to the chain's leaf object (lbl_8055DEA8). */
void fn_801072C4(void) {
#define sLeafObject lbl_8055DEA8
#define gpObjectChainNode lbl_8055DEA0
    gpObjectChainNode = (u32)&sLeafObject;
#undef gpObjectChainNode
#undef sLeafObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801072C4_0)(void) = fn_801072C4;
#pragma force_active reset
