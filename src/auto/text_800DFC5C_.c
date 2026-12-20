// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned int gSharedStorageWord;
extern unsigned int gSentinelStateNode;
/* Static initializer: point the global sentinel pointer at the shared storage
 * word that several globals alias. */
/* Static initializer (.ctors): points the sentinel state node gSentinelStateNode at the shared storage word. */ void initSharedPointer(void) {
    gSentinelStateNode = (unsigned int)&gSharedStorageWord;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_initSharedPointer_0)(void) = initSharedPointer;
#pragma force_active reset
