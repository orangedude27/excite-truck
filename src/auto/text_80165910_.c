// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern int sItemRegistryDtorNode;
extern int sItemRegistrySentinel;
/* Global item-list object: three-word header (entries pointer, count, capacity in bytes)
   followed by its inline entry storage. */
typedef struct { void *entries; int count; int capacity; } ItemListHeader;
extern ItemListHeader sItemRegistry;
extern int gItemRegistryDtorLink[];
extern void destroyItemRegistryObject(void);
#pragma push
#pragma scheduling invalid_target
void initItemRegistry(void) {
    /* ctor: link the static-destructor node, then initialize the global item-list object
       (entries -> inline storage at +12, capacity 0x10 bytes, count 0) and register
       destroyItemRegistryObject for global teardown. */
    fn_8000D838(&sItemRegistryDtorNode);
    sItemRegistrySentinel = 0x7F000000;
    sItemRegistry.entries = (char *)&sItemRegistry + 12;
    sItemRegistry.capacity = 0x10;
    sItemRegistry.count = 0;
    __register_global_object(&sItemRegistry, &destroyItemRegistryObject, &gItemRegistryDtorLink);
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80165910_0)(void) = initItemRegistry;
#pragma force_active reset
