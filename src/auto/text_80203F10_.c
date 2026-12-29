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
extern short sRequestedBlendMode;
extern short sBlendModeNormal;
extern short sBlendModeAdditive;
extern int sDefaultTintColor;
  extern void __register_global_object(void *, void *, void *, int, int);

#pragma push
#pragma scheduling invalid_target
/* Static constructor of the texture-resource module: push this module's static
 * destructor record, seed the render defaults, and point the numbered-texture list at
 * its 64-entry inline buffer, registering destroyTextureResourceList for module exit. */
void initTextureResourceDefaults(void) {
    fn_8000D838(&gTextureModuleStaticDtor);  /* register static destructor record */
    sRequestedBlendMode = 0x100;
    sBlendModeNormal = 0x405;
    sBlendModeAdditive = 0x401;
    sDefaultTintColor = (int)0xFFFF0000;
    *(void **)&gNumberedTextureList = (char *)&gNumberedTextureList + 12;  /* header points just past itself */
    gNumberedTextureList[2] = 0x40;  /* capacity */
    gNumberedTextureList[1] = 0;     /* count */
    ((void (*)(void *, void *, void *))__register_global_object)(&gNumberedTextureList, &destroyTextureResourceList, &gNumberedTextureListAtexitSlot);
}
#pragma pop
#include <types.h>
#include <macros.h>
DECL_SECTION(".ctors") funcptr_t D_802ED364 = initTextureResourceDefaults;
