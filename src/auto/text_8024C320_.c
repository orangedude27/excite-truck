#include <types.h>

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sModuleStaticDtorRecord;
extern s32 sModuleStaticFlags;
extern s32 sModuleStaticBlock[];
extern void fn_8000D838(void *);
#define pushStaticDtorRecord fn_8000D838
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* ctor: register the module's static-dtor record, reset the 5-word static block, set the module flags */ void initModuleStatics(void) {
    s32 blockWord1;
    s32 *unusedSlotPtr;

    /* Register sModuleStaticDtorRecord on the static-destructor list, reset the
       5-word sModuleStaticBlock block (word 1 = 0x7B) and set sModuleStaticFlags. */
    pushStaticDtorRecord(&sModuleStaticDtorRecord);
    unusedSlotPtr = sModuleStaticBlock + 1;
    sModuleStaticBlock[0] = 0;
    blockWord1 = 0x7B;
    sModuleStaticBlock[1] = blockWord1;
    sModuleStaticBlock[2] = 0;
    sModuleStaticBlock[3] = 0;
    sModuleStaticBlock[4] = 0;
    sModuleStaticFlags = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED43C = initModuleStatics;
