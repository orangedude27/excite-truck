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
/* Initialize this module's state and register its static-destructor node (constructor). */
void initModuleState4(void) {
    int initialValue;
    fn_8000D838(&module4InitFlagNode); /* register static-destructor node */
    module4State[0] = 0;
    initialValue = 123;
    module4State[1] = initialValue;
    module4State[2] = 0;
    module4State[3] = 0;
    module4State[4] = 0;
}
#pragma opt_propagation reset
#pragma scheduling on
