// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int gStateDtorNode;
extern int gStateParams[5];
extern int lbl_8055EFA8;
extern int fn_8000D838(int *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Initializes a state record and resets its associated parameter block. */
void initStaticStateRecord(void) {
    int initialValue;
    int *parameterBase;
    fn_8000D838(&gStateDtorNode);
    parameterBase = gStateParams + 1;
    gStateParams[0] = 0;
    initialValue = 0x7b;
    gStateParams[1] = initialValue;
    gStateParams[2] = 0;
    gStateParams[3] = 0;
    gStateParams[4] = 0;
    lbl_8055EFA8 = 0x7f000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on
#include <types.h>
DECL_SECTION(".ctors") funcptr_t D_802ED3B4 = initStaticStateRecord;
