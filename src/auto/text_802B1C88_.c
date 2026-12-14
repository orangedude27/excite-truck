// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#pragma small_data off
extern void fn_8000D838(void *);
#define RegisterStaticDtor fn_8000D838
extern void __register_global_object(void *, void (*)(void), void *);
extern int sMaterialEntryListDtorRecord;
/* The material-entry pool header: items points just past this 12-byte header. */
typedef struct { void **items; int count; int capacity; } MaterialEntryList;
extern MaterialEntryList gMaterialEntryList;
extern int sMaterialEntryListDtorLink[];
extern void resetAndFreeMaterialObject(void);
void initMaterialEntryList(void);

#include <macros.h>

DECL_SECTION(".ctors") funcptr_t _ctor_initMaterialEntryList = initMaterialEntryList;
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static initializer (.ctors) for the global material-entry pool: register the static
 * destructor record, point the pool at the slots just past its 12-byte header
 * (capacity 0x20, count 0), and register resetAndFreeMaterialObject as its
 * global destructor. */
/* Static initializer (.ctors): register the static-destructor record, point the pool past its 12-byte header (capacity 0x20, count 0), and register resetAndFreeMaterialObject as its global destructor. */ void initMaterialEntryList(void) {
    RegisterStaticDtor(&sMaterialEntryListDtorRecord);
    gMaterialEntryList.items = (void **)((char *)&gMaterialEntryList + 12);
    gMaterialEntryList.capacity = 0x20;
    gMaterialEntryList.count = 0;
    __register_global_object(&gMaterialEntryList, resetAndFreeMaterialObject, &sMaterialEntryListDtorLink);
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling reset
