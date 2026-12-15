// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern int module4InitFlagNode;
extern int module4State[5];
extern void fn_8000D838(int *);
void initModuleState4(void);

DECL_SECTION(".ctors") static funcptr_t D_802ED3C8 = initModuleState4;
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initialize this module's state and global init flag (constructor). */
void initModuleState4(void) {
#define moduleInitFlag module4InitFlagNode
#define moduleState    module4State

    int initialValue;
    fn_8000D838(&moduleInitFlag);
    moduleState[0] = 0;
    initialValue = 123;
    moduleState[1] = initialValue;
    moduleState[2] = 0;
    moduleState[3] = 0;
    moduleState[4] = 0;

#undef moduleInitFlag
#undef moduleState
}
#pragma opt_propagation reset
#pragma scheduling on
