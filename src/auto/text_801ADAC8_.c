// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sDtorRecordSentinelBlob;
extern int sDtorRecordSentinelWord;
extern void fn_8000D838(void *);
/* Register the static-destructor record at sDtorRecordSentinelBlob and set its trailing word to 0xFFFF0000. */
void initStaticDtorRecordSentinel(void) {
    fn_8000D838(&sDtorRecordSentinelBlob);
    sDtorRecordSentinelWord = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801ADAC8_0)(void) = initStaticDtorRecordSentinel;
#pragma force_active reset
