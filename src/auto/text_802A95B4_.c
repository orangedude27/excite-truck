#include <types.h>
// Code of main that had no source file yet: decomp.wtf gave it this one.
extern void fn_8000D838(void*);
extern void destroyModelRefObject(void*, s32);
extern void __register_global_object(void*, void*, void*);
extern s32 sZoneLiteTextureName;
extern s32 gZoneLiteDisplay;
extern s32 lbl_8055F8E0;
extern s32 lbl_8055F8E8;
extern s32 lbl_8055F8EC;
// split_file divides it into the game's real files (file_status shows its range).

__declspec(section ".data") extern s32 sZoneLiteTextureName;
__declspec(section ".data") extern s32 gZoneLiteDisplay;
#pragma push
#pragma scheduling 603
#pragma use_lmw_stmw off
void fn_802A95B4(void) {
    struct Rec { s32 ptr; s32 id; };
    register u8 *base = (u8 *)&sZoneLiteTextureName;
    register u8 *objbase = (u8 *)&gZoneLiteDisplay;
    register struct Rec *rec;
    s32 p;

    fn_8000D838(&lbl_8055F8E0);
    lbl_8055F8E8 = 0xFFFF0000;
    *(s32 *)(objbase + 0x48) = (s32)(base + 0x10);
    rec = (struct Rec *)(objbase + 0x48);
    lbl_8055F8EC = 0xFFFF0000;
    rec[0].id = -1;
    __register_global_object(&rec[0], (void *)destroyModelRefObject, objbase + 0x18);

    p = (s32)(base + 0x1C);
    rec[1].id = -1;
    rec[1].ptr = p;
    __register_global_object(&rec[1], (void *)destroyModelRefObject, objbase + 0x24);

    p = (s32)(base + 0x28);
    rec[2].id = -1;
    rec[2].ptr = p;
    __register_global_object(&rec[2], (void *)destroyModelRefObject, objbase + 0x30);

    p = (s32)(base + 0x34);
    rec[3].id = -1;
    rec[3].ptr = p;
    __register_global_object(&rec[3], (void *)destroyModelRefObject, objbase + 0x3C);
}
#pragma pop
