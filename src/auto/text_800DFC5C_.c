// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned int lbl_8055DDF8;
extern unsigned int lbl_8055DE08;
/* Static initializer: point the global sentinel pointer at the shared storage
 * word that several globals alias. */
#define initSharedPointer fn_800DFC5C
void initSharedPointer(void) {
#define gSharedStorageWord lbl_8055DDF8
#define gpSharedPointer lbl_8055DE08
    gpSharedPointer = (unsigned int)&gSharedStorageWord;
#undef gpSharedPointer
#undef gSharedStorageWord
}
