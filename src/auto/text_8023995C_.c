// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed int s32;
typedef unsigned int u32;
extern void fn_8000D838(void *);
extern s32 lbl_804986E0[];
extern s32 lbl_8055F0F0;
extern s32 lbl_8055F0F8;

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
void initStateBlockDefaults(void) {
    /* Initialize global UI/state block: reset slots, set default value 0x7B, set color 0x7F000000. */
    s32 value;
    s32 *state;
    fn_8000D838(&lbl_8055F0F0);
    state = lbl_804986E0 + 1;
    lbl_804986E0[0] = 0;
    value = 0x7B;
    lbl_804986E0[1] = value;
    lbl_804986E0[2] = 0;
    lbl_804986E0[3] = 0;
    lbl_804986E0[4] = 0;
    lbl_8055F0F8 = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8023995C_0)(void) = initStateBlockDefaults;
#pragma force_active reset
