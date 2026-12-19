// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void *sTitleModuleDtorRecord;
extern s32 sStaticStateSentinel;
void fn_8000D838(void *);
/* Register the static record at sTitleModuleDtorRecord with fn_8000D838 (tag it and push it onto the global destructor chain), then set the adjacent word sStaticStateSentinel to 0xFFFF0000. */
void initTitleModuleStaticState(void) {
    fn_8000D838(&sTitleModuleDtorRecord);
    sStaticStateSentinel = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8015724C_0)(void) = initTitleModuleStaticState;
#pragma force_active reset
