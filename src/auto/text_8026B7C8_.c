// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *); /* tag a record 0x31 and push it on the global static-destructor chain */
#define registerArray fn_8002F53C /* runtime/array: register a fixed-size object array (base, ctor, dtor, elemSize, count) */
extern void jumpCamCircleSlotCtor(void);
extern unsigned char lbl_8049A010[];
extern unsigned char jumpCamCircles[];
extern unsigned char jumpCamStaticDtorRecord;
extern unsigned int lbl_8055F4C0;
extern int lbl_8055F4C4;
#pragma push
#pragma scheduling 603
void initJumpCamCircles(void) {
    fn_8000D838(&jumpCamStaticDtorRecord);
    lbl_8055F4C0 = 0xFFFF0000;
    *(int *)(lbl_8049A010 + 4) = 0x7B;
    *(int *)(lbl_8049A010 + 0) = 0;
    *(int *)(lbl_8049A010 + 8) = 0;
    *(int *)(lbl_8049A010 + 0xC) = 0;
    *(int *)(lbl_8049A010 + 0x10) = 0;
    lbl_8055F4C4 = 0x7F000000;
    fn_8002F53C(jumpCamCircles, jumpCamCircleSlotCtor, 0, 0xC, 0x10);
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8026B7C8_0)(void) = initJumpCamCircles;
#pragma force_active reset
