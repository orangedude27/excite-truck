// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned int lbl_8055DDF8;
extern unsigned int lbl_8055DE10;
/* Static constructor: point the global sentinel pointer at the shared storage
 * word that several globals alias. */
void initLytSharedObjectSentinel(void) {
#define gSharedStorageWord lbl_8055DDF8
#define gpSharedPointer lbl_8055DE10
    gpSharedPointer = (unsigned int)&gSharedStorageWord;
#undef gpSharedPointer
#undef gSharedStorageWord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800E2520_0)(void) = initLytSharedObjectSentinel;
#pragma force_active reset
