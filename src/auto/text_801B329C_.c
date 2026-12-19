// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sInfinityUnitDtorRecord[4];
extern int fn_8000D838(void*);
extern unsigned int sInfinitySentinel;
void initInfinitySentinelUnit(void)
{
    /* Static initializer: register sInfinityUnitDtorRecord as a static-destructor record,
       then set the adjacent large-float sentinel (sInfinitySentinel) to 0x7f000000. */
    fn_8000D838(&sInfinityUnitDtorRecord);
    sInfinitySentinel = 0x7f000000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801B329C_0)(void) = initInfinitySentinelUnit;
#pragma force_active reset
