// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void *sTuneDashStaticObject;
extern int sTuneDashControlBlock[];
extern int sTuneDashDefaultValue;
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static constructor of the tune-dash (tunable parameter screen) module: registers
 * the module state with the static-destructor chain, clears its control block with
 * its initial word (0x7B) and stores the default value. */
void initTuneDashStaticState(void) {
    int initialValue;
    int *p;
    fn_8000D838(&sTuneDashStaticObject);
    p = sTuneDashControlBlock + 1;
    sTuneDashControlBlock[0] = 0;
    initialValue = 0x7B;
    sTuneDashControlBlock[1] = initialValue;
    sTuneDashControlBlock[2] = 0;
    sTuneDashControlBlock[3] = 0;
    sTuneDashControlBlock[4] = 0;
    sTuneDashDefaultValue = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on
#include <types.h>
DECL_SECTION(".ctors") funcptr_t D_802ED36C = initTuneDashStaticState;
