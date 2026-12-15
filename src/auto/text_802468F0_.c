// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <static_dtor.h>

extern StaticDtorRecord moduleStaticDtorNode;
extern int moduleStateBlock[5];
extern void fn_8000D838(void *record);
#pragma scheduling invalid_target
#pragma opt_propagation off
/* .ctors static initializer: register this module's static-destructor record
   and set its five-word state block to {0, 123, 0, 0, 0}. */
void initModuleStateRecord(void) {
    int initialValue;
    fn_8000D838(&moduleStaticDtorNode);
    moduleStateBlock[0] = 0;
    initialValue = 123;
    moduleStateBlock[1] = initialValue;
    moduleStateBlock[2] = 0;
    moduleStateBlock[3] = 0;
    moduleStateBlock[4] = 0;
}
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED42C = initModuleStateRecord;
