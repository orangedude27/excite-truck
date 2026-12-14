// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void *gStateDtorRecord;
extern s32 gStateFlag;
extern s32 gStateBlock[];
void fn_8000D838(void *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Constructor: register the static-dtor record, reset the 5-int state block and set the flag word. */ void initStaticStateBlock(void) {
    s32 paramValue;
    s32 *parameterBase;

    fn_8000D838(&gStateDtorRecord);
    parameterBase = gStateBlock + 1;
    gStateBlock[0] = 0;
    paramValue = 0x7B;
    gStateBlock[1] = paramValue;
    gStateBlock[2] = 0;
    gStateBlock[3] = 0;
    gStateBlock[4] = 0;
    gStateFlag = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED3D0 = initStaticStateBlock;
