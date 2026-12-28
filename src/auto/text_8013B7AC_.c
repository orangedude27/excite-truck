// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord8055E158[4];
extern void fn_8000D838(void *queue);
/* Register this unit's static-destructor record (sDtorRecord8055E158) on the global destructor chain. */
/* .ctors thunk: chain this unit's static-destructor record (sDtorRecord8055E158) onto the global chain via fn_8000D838. */ void registerDtor_8055E158(void) {
    fn_8000D838(sDtorRecord8055E158);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8013B7AC_0)(void) = registerDtor_8055E158;
#pragma force_active reset
