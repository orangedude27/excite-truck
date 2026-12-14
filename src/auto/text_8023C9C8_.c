// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern s32 gSettingsDtorNode;
extern s32 gSettingsSavedValues[];
extern s32 lbl_8055F140;
extern void fn_8000D838(void *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Initializes a control block and its associated state buffer. */
void initSettingsState(void) {
    s32 initValue;
    s32 *state;
    fn_8000D838(&gSettingsDtorNode);
    state = gSettingsSavedValues + 1;
    gSettingsSavedValues[0] = 0;
    initValue = 0x7B;
    gSettingsSavedValues[1] = initValue;
    gSettingsSavedValues[2] = 0;
    gSettingsSavedValues[3] = 0;
    gSettingsSavedValues[4] = 0;
    lbl_8055F140 = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED404 = initSettingsState;
