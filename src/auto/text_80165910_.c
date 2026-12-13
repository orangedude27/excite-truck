// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern int sItemRegistryDtorNode;
extern int lbl_8055E2D8;
extern int sItemRegistry[];
extern int gItemRegistryDtorLink[];
extern void destroyItemRegistryObject(void);
#pragma push
#pragma scheduling invalid_target
void initItemRegistry(void) {
    /* Initialize a global object (setting its storage pointer, capacity, and count) and register its destructor. */
    fn_8000D838(&sItemRegistryDtorNode);
    lbl_8055E2D8 = 0x7F000000;
    *(void **)&sItemRegistry = (char *)&sItemRegistry + 12;
    *(int *)((char *)&sItemRegistry + 8) = 0x10;
    *(int *)((char *)&sItemRegistry + 4) = 0;
    __register_global_object(&sItemRegistry, &destroyItemRegistryObject, &gItemRegistryDtorLink);
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80165910_0)(void) = initItemRegistry;
#pragma force_active reset
