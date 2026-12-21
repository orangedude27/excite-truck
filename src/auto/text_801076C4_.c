// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *lbl_8055DEA8;
/* Clear the leaf global lbl_8055DEA8 of the registered-object pointer chain
   (whose address getObjectChainLeafAddress returns) back to null. */
void clearObjectChainLeaf(void) {
    lbl_8055DEA8 = 0;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801076C4_0)(void) = clearObjectChainLeaf;
#pragma force_active reset
