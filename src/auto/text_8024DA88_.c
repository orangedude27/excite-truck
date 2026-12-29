// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void *sDtorRecord_8055F2B8;
extern s32 sModuleStateFlag_8055F2C0;
extern s32 sModuleStateBlock_804989E8[];
void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static constructor (.ctors): give the event-path menu's descriptor state block its boot
 * defaults and register a destructor record so the subsystem tears it down at shutdown. */
void initEventPathMenuState(void) {
#define sInitArg sDtorRecord_8055F2B8
#define sStateBlock sModuleStateBlock_804989E8
#define sStateWord sModuleStateFlag_8055F2C0
    s32 value;
    s32 *cursor;

    fn_8000D838(&sInitArg);
    cursor = sStateBlock + 1;  /* dead: kept to mirror the original's register use */
    sStateBlock[0] = 0;
    value = 0x7B;
    sStateBlock[1] = value;
    sStateBlock[2] = 0;
    sStateBlock[3] = 0;
    sStateBlock[4] = 0;
    sStateWord = 0x7F000000;
#undef sInitArg
#undef sStateBlock
#undef sStateWord
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8024DA88_0)(void) = initEventPathMenuState;
#pragma force_active reset
