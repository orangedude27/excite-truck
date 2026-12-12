// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef struct GlobalObject {
    void *unk0;
    int unk4;
    int unk8;
} GlobalObject;
extern void fn_8000D838(void *);
extern void destroyTextureResourceList(void);
  extern int gNumberedTextureListAtexitSlot[];
    extern int gNumberedTextureList[];
  extern int gTextureModuleStaticDtor;
extern short lbl_8055ECF0;
extern short lbl_8055ECF2;
extern short lbl_8055ECF4;
extern int lbl_8055ECF8;
  extern void __register_global_object(void *, void *, void *, int, int);

#pragma push
#pragma scheduling invalid_target
/* Static constructor: seeds the shadow-map render-state defaults, points the numbered-texture list at its inline 64-entry buffer (fn_8000D838 registers this module's static destructor) and queues destroyTextureResourceList for exit. */ void initTextureResourceDefaults(void) {
    /* Static initializer (constructor) for the terrain/environment module:
     * register a static destructor for gTextureModuleStaticDtor, initialize the imap resource
     * list gNumberedTextureList (self pointer +12, count 0, capacity 0x40) and register
     * its teardown destructor destroyTextureResourceList. */
    fn_8000D838(&gTextureModuleStaticDtor);
    lbl_8055ECF0 = 0x100;
    lbl_8055ECF2 = 0x405;
    lbl_8055ECF4 = 0x401;
    lbl_8055ECF8 = (int)0xFFFF0000;
    *(void **)&gNumberedTextureList = (char *)&gNumberedTextureList + 12;
    gNumberedTextureList[2] = 0x40;
    gNumberedTextureList[1] = 0;
    ((void (*)(void *, void *, void *))__register_global_object)(&gNumberedTextureList, &destroyTextureResourceList, &gNumberedTextureListAtexitSlot);
}
#pragma pop
#include <types.h>
#include <macros.h>
DECL_SECTION(".ctors") funcptr_t D_802ED364 = initTextureResourceDefaults;
