// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include "static_dtor.h"

extern StaticDtorRecord sModuleDtorRecord8055E028;             /* this module's static-destructor record, in .sbss */
extern void fn_8000D838(StaticDtorRecord *record);             /* tag the record 0x31 and push it on the global dtor chain */

/* .ctors thunk: chain this module's static-destructor record onto the global list so its destructor runs at exit. */
void linkDtor_8055E028(void) {
    fn_8000D838(&sModuleDtorRecord8055E028);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8012F7D8_0)(void) = linkDtor_8055E028;
#pragma force_active reset
