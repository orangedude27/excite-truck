// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *gObjectChainLeaf;
/* Clear the leaf global gObjectChainLeaf of the registered-object pointer chain
   (whose address getObjectChainLeafAddress returns) back to null. */
void clearObjectChainLeaf(void) {
    gObjectChainLeaf = 0;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801076C4_0)(void) = clearObjectChainLeaf;
#pragma force_active reset
