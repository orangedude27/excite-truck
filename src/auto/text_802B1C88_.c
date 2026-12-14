// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#pragma small_data off
extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern int sMaterialEntryListDtorRecord;
extern int gMaterialEntryList[];
extern int sMaterialEntryListDtorLink[];
extern void resetAndFreeMaterialObject(void);
void initMaterialEntryList(void);

#include <macros.h>

DECL_SECTION(".ctors") funcptr_t D_802ED550 = initMaterialEntryList;
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Initializes this module's global object record and registers its static destructor. */
void initMaterialEntryList(void) {
    fn_8000D838(&sMaterialEntryListDtorRecord);
    gMaterialEntryList[0] = (int)((char *)gMaterialEntryList + 12);
    gMaterialEntryList[2] = 0x20;
    gMaterialEntryList[1] = 0;
    __register_global_object((void *)gMaterialEntryList, (void *)resetAndFreeMaterialObject, (void *)&sMaterialEntryListDtorLink[0]);
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling reset
