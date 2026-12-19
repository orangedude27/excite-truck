// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sDtorRecordGuardBlob;
extern int sDtorRecordGuardWord;
void fn_8000D838(void *);
/* Register the static-destructor record at sDtorRecordGuardBlob and set its trailing word to 0xFFFF0000. */
void initStaticDtorRecordGuard(void) {
    fn_8000D838(&sDtorRecordGuardBlob);
    sDtorRecordGuardWord = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801B6620_0)(void) = initStaticDtorRecordGuard;
#pragma force_active reset
