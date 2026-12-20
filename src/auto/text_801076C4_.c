// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *lbl_8055DEA8;
/* Clear the leaf global of the registered-object pointer chain (returned by fn_801076BC) back to null. */
void clearObjectChainLeaf(void) {
#define sLeafObject lbl_8055DEA8
    sLeafObject = 0;
#undef sLeafObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801076C4_0)(void) = clearObjectChainLeaf;
#pragma force_active reset
