// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char gStaticDtorRecord[4];
extern void fn_8000D838(void *record);
/* Register gStaticDtorRecord as a static-destructor record (see fn_8000D838) so
 * its destructor runs at shutdown. */
/* .ctors static initializer: registers the 8-byte destructor record at lbl_8055D428 with registerGlobalDtorRecord. */ void registerDtor_8055D428(void) {
    fn_8000D838(gStaticDtorRecord);
}
