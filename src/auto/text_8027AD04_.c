// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <macros.h>
#include <types.h>
#include <macros.h>
#include <types.h>
#include <macros.h>
extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern int gTeamRegistryDtorNode;
extern int gTeamRegistryBlock[];
extern int gTeamRegistryDtorLink[];
extern void deleteObjectIfFlagged(void);
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initialize the global object at gTeamRegistryBlock and register its destructor. */
void initTeamRegistry(void) {
    /* Hang this module's static-dtor node on the runtime's static-destructor chain,
     * clear the team registry's entry count (gTeamRegistry +0x30), then push the
     * registry onto the global destructor chain so deleteObjectIfFlagged frees it. */
    #define gTeamRegistry gTeamRegistryBlock
    fn_8000D838(&gTeamRegistryDtorNode);
    gTeamRegistry[12] = 0;
    __register_global_object((void *)gTeamRegistry, (void *)deleteObjectIfFlagged, (void *)&gTeamRegistryDtorLink[0]);
    #undef gTeamRegistry
}
#pragma opt_propagation reset
#pragma scheduling reset
DECL_SECTION(".ctors") funcptr_t D_802ED4CC = initTeamRegistry;
