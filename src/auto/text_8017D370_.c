// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sStaticDtorRecord_8017D370[4];
extern void fn_8000D838(void *queue);
/* Push the static-destructor record (sStaticDtorRecord_8017D370) onto the global destructor list. */ void registerStaticDtorListRecord(void) {
#define gStaticDtorRecord sStaticDtorRecord_8017D370
    /* Push the static-destructor record onto the global destructor list. */
    fn_8000D838(gStaticDtorRecord);
#undef gStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8017D370_0)(void) = registerStaticDtorListRecord;
#pragma force_active reset
