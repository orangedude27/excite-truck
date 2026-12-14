// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <macros.h>
#pragma small_data off
extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern int gBoatModelDtorNode;
extern int boatModelList[];
extern int gBoatModelModuleName[];
extern void destroyBoatModelList(void);
void registerBoatModelList(void);

DECL_SECTION(".ctors") funcptr_t D_802ED58C = registerBoatModelList;

#pragma small_data off
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Register static/global initialization record for this module. */
/* Constructor: register this unit's static-destructor node, point boatModelList past its 12-byte header (capacity 0x20, count 0), and register destroyBoatModelList as its global destructor. */ void registerBoatModelList(void) {
    fn_8000D838(&gBoatModelDtorNode);
    boatModelList[0] = (int)((char *)boatModelList + 12);
    boatModelList[2] = 0x20;
    boatModelList[1] = 0;
    __register_global_object((void *)boatModelList, (void *)destroyBoatModelList, (void *)&gBoatModelModuleName[0]);
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling reset
