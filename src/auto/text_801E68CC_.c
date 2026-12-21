// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055EAB8[4];
extern void fn_8000D838(void *queue);
/* Ctor-section initializer: register this unit's tagged static object with the runtime's static-destructor list (tag 0x31). */
void registerModuleStaticObject(void) {
#define gStaticObject lbl_8055EAB8
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801E68CC_0)(void) = registerModuleStaticObject;
#pragma force_active reset
