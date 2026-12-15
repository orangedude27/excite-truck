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
extern int lbl_804A433C[];
extern int gTeamRegistryDtorLink[];
extern void deleteObjectIfFlagged(void);
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Initialize the global object at lbl_804A433C and register its destructor. */
void initTeamRegistry(void) {
    fn_8000D838(&gTeamRegistryDtorNode);
    lbl_804A433C[12] = 0;
    __register_global_object((void *)lbl_804A433C, (void *)deleteObjectIfFlagged, (void *)&gTeamRegistryDtorLink[0]);
}
#pragma opt_propagation reset
#pragma scheduling reset
DECL_SECTION(".ctors") funcptr_t D_802ED4CC = initTeamRegistry;
