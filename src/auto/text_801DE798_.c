// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int fooStateDtorRecord;
extern int fooStateWords[5];
extern int fooStateStatus;
extern void fn_8000D838(void *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* RealName: InitFooState (static constructor): initializes a 5-word global state block
 * and a companion status word, then registers the state with the subsystem initializer. */
void initFooState(void) {
    int stateValue;
    int *p; /* dead pointer kept only for codegen (opt_dead_assignments off) */
    fn_8000D838(&fooStateDtorRecord); /* static-destructor record registrar */
    p = fooStateWords + 1;
    fooStateWords[0] = 0;
    stateValue = 0x7B;
    fooStateWords[1] = stateValue;
    fooStateWords[2] = 0;
    fooStateWords[3] = 0;
    fooStateWords[4] = 0;
    fooStateStatus = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on
#include <types.h>
DECL_SECTION(".ctors") funcptr_t D_802ED2E0 = initFooState;
