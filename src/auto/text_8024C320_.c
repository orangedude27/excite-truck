#include <types.h>

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sModuleStaticDtorRecord;
extern s32 gModuleInitFlag;
extern s32 gUiStateWords[];
void fn_8000D838(void *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
void initModuleStatics(void) {
    s32 value;
    s32 *slotPtr;

    /* Register sModuleStaticDtorRecord on the static-destructor list, reset the
       5-word gUiStateWords block (word 1 = 0x7B) and set gModuleInitFlag. */
    fn_8000D838(&sModuleStaticDtorRecord);
    slotPtr = gUiStateWords + 1;
    gUiStateWords[0] = 0;
    value = 0x7B;
    gUiStateWords[1] = value;
    gUiStateWords[2] = 0;
    gUiStateWords[3] = 0;
    gUiStateWords[4] = 0;
    gModuleInitFlag = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on
