// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitDtorRecord8055DFE0[4];
extern void fn_8000D838(void *record);
/* .ctors thunk: chain this module's static-destructor record onto the global list so it runs at program exit. */
void chainModuleStaticDtor(void) {
#define sDtorRecord sUnitDtorRecord8055DFE0
    fn_8000D838(sDtorRecord);
#undef sDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8012A134_0)(void) = chainModuleStaticDtor;
#pragma force_active reset
