// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern int gStateDtorRecord3;
extern unsigned int gStateWords3[];
extern unsigned int lbl_8055F0E8;
extern int fn_8000D838(int *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
// Initializes the global state block and resets its associated counter array.
void initStaticStateBlock3(void) {
    int count;
    unsigned int *nextEntry;
    fn_8000D838(&gStateDtorRecord3);
    nextEntry = gStateWords3 + 1;
    gStateWords3[0] = 0;
    count = 0x7B;
    gStateWords3[1] = count;
    gStateWords3[2] = 0;
    gStateWords3[3] = 0;
    gStateWords3[4] = 0;
    lbl_8055F0E8 = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED3EC = initStaticStateBlock3;
