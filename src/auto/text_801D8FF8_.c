// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct Obj801D8FF8 {
    void *link;
    int unk_04;
    int unk_08;
} Obj801D8FF8;

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void destroyGlobalObject(void);
unsigned int gObjectListBlock[5] = {0};
static unsigned int sPad_804422EC[9] = {0};
static float sValues_80442310[34] = {0};
static unsigned int sDtorLink_80442398[3] = {0};
static unsigned int sGlobalObj_804423A4[3 + 0x40] = {0};
extern int gStaticDtorNode;
extern int lbl_8055E950;
extern float f32Minus999;
extern float f32Zero;
#pragma push
#pragma scheduling 603
void initObjectListGlobals(void)
{
    fn_8000D838(&gStaticDtorNode);
    gObjectListBlock[0] = 0;
    gObjectListBlock[1] = 0x7B;
    gObjectListBlock[2] = 0;
    gObjectListBlock[3] = 0;
    gObjectListBlock[4] = 0;
    lbl_8055E950 = 0x7F000000;
    sValues_80442310[0] = f32Minus999;
    sValues_80442310[1] = f32Zero;
    sGlobalObj_804423A4[0] = (unsigned int)&sGlobalObj_804423A4[3];
    sGlobalObj_804423A4[2] = 0x40;
    sGlobalObj_804423A4[1] = 0;
    __register_global_object(sGlobalObj_804423A4, destroyGlobalObject, sDtorLink_80442398);
}
#pragma pop
