// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sDtorRecordListEndBlob;
extern int sDtorRecordStateWord_8055F830;
void fn_8000D838(void *);
/* Static initializer: register the destructor record at sDtorRecordListEndBlob, then seed its associated state word with the 0xFFFF0000 sentinel. */
void initDtorRecordAndStateSentinel(void) {
    fn_8000D838(&sDtorRecordListEndBlob);
    sDtorRecordStateWord_8055F830 = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802A0D34_0)(void) = initDtorRecordAndStateSentinel;
#pragma force_active reset
