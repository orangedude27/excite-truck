// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <static_dtor.h>

extern StaticDtorRecord moduleStaticDtorNode;
extern int moduleStateBlock[5];
extern void fn_8000D838(void *record);
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initialize this module's state and global init flag (constructor). */
void initModuleStateRecord(void) {
#define moduleInitFlag moduleStaticDtorNode
#define moduleState    moduleStateBlock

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

DECL_SECTION(".ctors") funcptr_t D_802ED42C = initModuleStateRecord;
