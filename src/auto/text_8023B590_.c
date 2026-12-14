// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *gStateDtorRecord4;
extern int lbl_8055F108;
extern int lbl_804986F8[];
void fn_8000D838(void *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
void initStaticStateBlock4(void) {
    int value;
    int *slotPtr;

    /* Initialize/reset this module's state and its parameter block. */
    fn_8000D838(&gStateDtorRecord4);
    slotPtr = lbl_804986F8 + 1;
    lbl_804986F8[0] = 0;
    value = 0x7B;
    lbl_804986F8[1] = value;
    lbl_804986F8[2] = 0;
    lbl_804986F8[3] = 0;
    lbl_804986F8[4] = 0;
    lbl_8055F108 = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8023B590_0)(void) = initStaticStateBlock4;
#pragma force_active reset
