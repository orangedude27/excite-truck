// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitDtorRecord8055E068[4];
void fn_8000D838(void *arg0);

/* C++ static initializer (.ctors entry): chain this module's static-destructor record onto
 * the global dtor list so its destructor runs at shutdown. */
void initModuleStaticDtorRecord3(void) {
    fn_8000D838(sUnitDtorRecord8055E068);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80133008_0)(void) = initModuleStaticDtorRecord3;
#pragma force_active reset
