// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern void fn_8000D838(void *);
extern void destroyStringObject(void *, s32);
extern void __register_global_object(void *, void *, void *);
extern char sVtblFieldColorA[];
extern char sVtblFieldColorB[];
extern char sVtblFieldScale[];
extern char sVtblFieldResize[];
extern char sVtblFieldMove[];
s32 lbl_8042FBA0[5] = {0};
static s32 sDtorLink_8042FBB4[3] = {0};
static s32 sGlobalObj_8042FBC0[3 + 40] = {0};
extern s32 sUnitDtorRecord;
extern s32 sFieldColorRed;
extern s32 sFieldColorBlack50;
extern s32 sFieldMove;
extern s32 sFieldResize;
extern s32 sFieldScale;
extern s32 sFieldColorB[2];
extern s32 sFieldColorA[2];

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
    sFieldMove = (s32)sVtblFieldMove;
    sFieldResize = (s32)sVtblFieldResize;
    sFieldScale = (s32)sVtblFieldScale;
    sFieldColorB[0] = (s32)sVtblFieldColorB;
    sFieldColorB[1] = 0;
    sFieldColorA[0] = (s32)sVtblFieldColorA;
    sFieldColorA[1] = 0;
    sGlobalObj_8042FBC0[0] = (s32)&sGlobalObj_8042FBC0[3];
    sGlobalObj_8042FBC0[2] = 0x28;
    sGlobalObj_8042FBC0[1] = 0;
    __register_global_object(sGlobalObj_8042FBC0, destroyStringObject, sDtorLink_8042FBB4);
}
#pragma pop
