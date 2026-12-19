// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char s_guardDtorRecord[4];
extern int fn_8000D838(void*);
extern unsigned int lbl_8055FC10;
/* Static initializer: registers a static-destructor record, then sets its associated word. */
void initStaticRecordSentinel(void)
{
#define s_initRecord s_guardDtorRecord
#define s_value      lbl_8055FC10
    fn_8000D838(&s_initRecord);
    s_value = 0x7f000000;
#undef s_value
#undef s_initRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802C5364_0)(void) = initStaticRecordSentinel;
#pragma force_active reset
