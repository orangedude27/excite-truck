// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

__declspec(section ".sdata") extern char sUnitStaticDtorRecord_8024512C_[];
int sModuleStateBlock_8024512C_[5] = {0};
static int sDtorLink_804988A4[3] = {0};
static struct SaveInterface {
    char *f0;
    char *f4;
    int f8;
    int fC;
    int f10;
    int f14;
    float f18;
    char f1C;
    char f1D;
    int f20;
} sSaveInterface_804988B0 = {0};
extern char sDialogLayoutVTable[];
extern char sMenuTextVTable[];
extern float menuTextZero;
extern unsigned int sModuleStateFlag_8024512C_;
extern void *gSaveInterface;
extern void fn_8000D838(void *);
extern void destroySaveInterface(void);
extern void __register_global_object(void *, void *, void *);

#pragma push
#pragma scheduling 603
#pragma opt_propagation off
/* Static initializer (__sinit) of the global save interface: reset the save-config flags, store the interface's callbacks, defaults and menu text scale 0, then register its destructor. */ void initSaveInterface(void) {
    fn_8000D838(sUnitStaticDtorRecord_8024512C_);
    sModuleStateBlock_8024512C_[0] = 0;
    sModuleStateBlock_8024512C_[2] = 0;
    sModuleStateBlock_8024512C_[1] = 0x7B;
    sModuleStateBlock_8024512C_[3] = 0;
    sModuleStateBlock_8024512C_[4] = 0;
    sModuleStateFlag_8024512C_ = 0x7F000000;
    sSaveInterface_804988B0.f0 = sDialogLayoutVTable;
    sSaveInterface_804988B0.f4 = sMenuTextVTable;
    sSaveInterface_804988B0.f8 = 0;
    sSaveInterface_804988B0.fC = 0;
    sSaveInterface_804988B0.f10 = 0;
    sSaveInterface_804988B0.f14 = 0;
    sSaveInterface_804988B0.f18 = menuTextZero;
    gSaveInterface = &sSaveInterface_804988B0;
    sSaveInterface_804988B0.f1C = 0;
    sSaveInterface_804988B0.f1D = 0;
    sSaveInterface_804988B0.f20 = 0;
    __register_global_object(&sSaveInterface_804988B0, destroySaveInterface, sDtorLink_804988A4);
}
#pragma pop
