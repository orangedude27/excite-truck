// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#pragma opt_tail_call on
extern char sDtorRecord_80134204[4];
extern int fn_8000D838(void*);

/* .ctors entry generated for this file's static C++ object: pass its
 * destructor record sDtorRecord_80134204 to fn_8000D838 for exit-time cleanup. */
/* Static initializer (.ctors entry): register this unit's static-destructor record (sDtorRecord_80134204) for exit-time cleanup. */ void registerDtorRecord_80134204(void) {
    fn_8000D838(sDtorRecord_80134204);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80134204_0)(void) = registerDtorRecord_80134204;
#pragma force_active reset
