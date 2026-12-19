// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sUnitDtorListNode;
extern int sUnitDtorStateWord;
extern void fn_8000D838(void*);
/* Register the static-destructor record at sUnitDtorListNode and set its trailing word to 0xffff0000. */
void initUnitDtorRecord(void)
{
    fn_8000D838(&sUnitDtorListNode);
    sUnitDtorStateWord = 0xffff0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801B8B58_0)(void) = initUnitDtorRecord;
#pragma force_active reset
