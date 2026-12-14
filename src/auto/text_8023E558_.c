// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern int sParameterDtorRecord;
extern int sParameterBlock[];
extern int sParameterFlags;
extern void fn_8000D838(void *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Initialize a small state block and reset its 5-word parameter array to {0, 0x7B, 0, 0, 0}. */
void initParameterDefaults(void) {
    int initialValue;
    int *paramArray;
    fn_8000D838(&sParameterDtorRecord);
    paramArray = sParameterBlock + 1;
    sParameterBlock[0] = 0;
    initialValue = 0x7B;
    sParameterBlock[1] = initialValue;
    sParameterBlock[2] = 0;
    sParameterBlock[3] = 0;
    sParameterBlock[4] = 0;
    sParameterFlags = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED40C = initParameterDefaults;

