// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

__declspec(section ".sdata") extern char sUnitStaticDtorRecord_8024512C_[];
int sModuleStateBlock_8024512C_[5] = {0};
static int sDtorLink_804988A4[3] = {0};
static struct SaveInterface {
    char *dialogVTable;    /* +0x00 vtable with initDialogLayout/closeDialogLayout */
    char *menuTextVTable;  /* +0x04 vtable with initMenuTextContext/releaseMenuTextContext */
    int reserved0;         /* +0x08 */
    int reserved1;         /* +0x0C */
    int reserved2;         /* +0x10 */
    int reserved3;         /* +0x14 */
    float textScale;       /* +0x18 menu-text scale, initialized from menuTextZero (0) */
    char activeFlag;       /* +0x1C dialog active flag (see text_802451DC_) */
    char layoutLoadedFlag; /* +0x1D layout resource present flag */
    int vtable;            /* +0x20 installed vtable pointer (see text_80245080_) */
} sSaveInterface_804988B0 = {0};
extern char sDialogLayoutVTable[];
extern char sMenuTextVTable[];
extern float menuTextZero;
extern unsigned int sModuleStateFlag_8024512C_;
extern void *gSaveInterface;
#define registerStaticDtorRecord fn_8000D838 /* push a static-destructor record onto the global dtor chain */
extern void registerStaticDtorRecord(void *);
extern void destroySaveInterface(void);
extern void __register_global_object(void *, void *, void *);

#pragma push
#pragma scheduling 603
#pragma opt_propagation off
/* Static initializer (__sinit) of the global save interface: reset the save-config flags, store the interface's callbacks, defaults and menu text scale 0, then register its destructor. */ void initSaveInterface(void) {
    registerStaticDtorRecord(sUnitStaticDtorRecord_8024512C_);
    sModuleStateBlock_8024512C_[0] = 0;
    sModuleStateBlock_8024512C_[2] = 0;
    sModuleStateBlock_8024512C_[1] = 0x7B;
    sModuleStateBlock_8024512C_[3] = 0;
    sModuleStateBlock_8024512C_[4] = 0;
    sModuleStateFlag_8024512C_ = 0x7F000000;
    sSaveInterface_804988B0.dialogVTable = sDialogLayoutVTable;
    sSaveInterface_804988B0.menuTextVTable = sMenuTextVTable;
    sSaveInterface_804988B0.reserved0 = 0;
    sSaveInterface_804988B0.reserved1 = 0;
    sSaveInterface_804988B0.reserved2 = 0;
    sSaveInterface_804988B0.reserved3 = 0;
    sSaveInterface_804988B0.textScale = menuTextZero;
    gSaveInterface = &sSaveInterface_804988B0;
    sSaveInterface_804988B0.activeFlag = 0;
    sSaveInterface_804988B0.layoutLoadedFlag = 0;
    sSaveInterface_804988B0.vtable = 0;
    __register_global_object(&sSaveInterface_804988B0, destroySaveInterface, sDtorLink_804988A4);
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8024512C_0)(void) = initSaveInterface;
#pragma force_active reset
