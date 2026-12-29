// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void destroyTreeVolumeList(void);
#pragma push
#pragma small_data off
extern int sTreeVolumeObjChainHead[];
#pragma pop
extern int sTreeVolumeList[];
extern unsigned char sDtorRecord_8055FAA0;
# pragma scheduling invalid_target
# pragma opt_propagation off
# pragma opt_dead_assignments off
/* Static initializer: constructs sDtorRecord_8055FAA0, initializes the global object
 * record at sTreeVolumeList, and registers its destroying destructor destroyTreeVolumeList
 * with the global destructor chain (sTreeVolumeObjChainHead). */
/* Static initializer for the tree-volume list: constructs the sTreeVolumeList header {items, count, capacity} and registers its destructor destroyTreeVolumeListObject (destroyTreeVolumeList) with the global destructor chain. */ void initTreeVolumeList(void) {
    fn_8000D838(&sDtorRecord_8055FAA0);
    sTreeVolumeList[0] = (int)((char *)sTreeVolumeList + 12);
    sTreeVolumeList[2] = 0x10;
    sTreeVolumeList[1] = 0;
    __register_global_object((void *)sTreeVolumeList, (void *)destroyTreeVolumeList, (void *)&sTreeVolumeObjChainHead[0]);
}
# pragma opt_dead_assignments reset
# pragma opt_propagation reset
# pragma scheduling reset

#include <types.h>
#include <macros.h>
DECL_SECTION(".ctors") funcptr_t D_802ED574 = initTreeVolumeList;
