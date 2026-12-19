// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sExitDtorRecord;
extern int sMaxSentinel;
void fn_8000D838(void *);
/* Static initializer: registers a static-destructor record, then sets its associated word. */
void initDtorRecordAndMaxSentinel(void) {
#define s_initRecord sExitDtorRecord
#define s_value      sMaxSentinel
    fn_8000D838(&s_initRecord);
    s_value = 0xFFFF0000;
#undef s_value
#undef s_initRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80167848_0)(void) = initDtorRecordAndMaxSentinel;
#pragma force_active reset
