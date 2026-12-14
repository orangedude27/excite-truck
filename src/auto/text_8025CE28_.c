// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
#include <macros.h>

extern void fn_8000D838(void *);
extern int gMenuDtorNode;
extern int gMenuSavedValues[];
extern int gMenuStatusWord;

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static constructor: register the menu module's dtor record and reset the five saved menu values and the status word. */
void initMenuState(void) {
    int defaultValue;
    int *stateEnd;
    fn_8000D838(&gMenuDtorNode);
    stateEnd = gMenuSavedValues + 1;
    gMenuSavedValues[0] = 0;
    defaultValue = 0x7B;
    gMenuSavedValues[1] = defaultValue;
    gMenuSavedValues[2] = 0;
    gMenuSavedValues[3] = 0;
    gMenuSavedValues[4] = 0;
    gMenuStatusWord = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED464 = initMenuState;
