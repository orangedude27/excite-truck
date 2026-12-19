// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern void fn_8000D838(void *);
extern void destroyStringObject(void *, s32);
extern void __register_global_object(void *, void *, void *);
extern char lbl_8032D2C8[];
extern char lbl_8032D2E4[];
extern char lbl_8032D300[];
extern char lbl_8032D31C[];
extern char lbl_8032D338[];
s32 lbl_8042FBA0[5] = {0};
static s32 sDtorLink_8042FBB4[3] = {0};
static s32 sGlobalObj_8042FBC0[3 + 40] = {0};
extern s32 sUnitDtorRecord;
extern s32 sFieldColorRed;
extern s32 sFieldColorBlack50;
extern s32 lbl_8055E20C;
extern s32 lbl_8055E210;
extern s32 lbl_8055E214;
extern s32 lbl_8055E218[2];
extern s32 lbl_8055E220[2];

#pragma push
#pragma scheduling 603
#pragma opt_propagation off
void initParamFieldStaticState(void) {
    fn_8000D838(&sUnitDtorRecord);
    sFieldColorRed = 0xFFFF0000;
    lbl_8042FBA0[1] = 0x7B;
    lbl_8042FBA0[0] = 0;
    sFieldColorBlack50 = 0x7F000000;
    lbl_8042FBA0[2] = 0;
    lbl_8042FBA0[3] = 0;
    lbl_8042FBA0[4] = 0;
    lbl_8055E20C = (s32)lbl_8032D338;
    lbl_8055E210 = (s32)lbl_8032D31C;
    lbl_8055E214 = (s32)lbl_8032D300;
    lbl_8055E218[0] = (s32)lbl_8032D2E4;
    lbl_8055E218[1] = 0;
    lbl_8055E220[0] = (s32)lbl_8032D2C8;
    lbl_8055E220[1] = 0;
    sGlobalObj_8042FBC0[0] = (s32)&sGlobalObj_8042FBC0[3];
    sGlobalObj_8042FBC0[2] = 0x28;
    sGlobalObj_8042FBC0[1] = 0;
    __register_global_object(sGlobalObj_8042FBC0, destroyStringObject, sDtorLink_8042FBB4);
}
#pragma pop
