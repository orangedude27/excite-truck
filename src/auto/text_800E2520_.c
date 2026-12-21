// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned int gSharedStorageWord;
extern unsigned int lytSharedObjectSentinel;
/* Static constructor (.ctors): points the layout shared-object sentinel lytSharedObjectSentinel
 * at the shared storage word gSharedStorageWord so callers can detect the empty list. */
void initLytSharedObjectSentinel(void) {
    lytSharedObjectSentinel = (unsigned int)&gSharedStorageWord;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800E2520_0)(void) = initLytSharedObjectSentinel;
#pragma force_active reset
