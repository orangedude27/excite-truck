// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
struct Obj_80009CEC {
    void *ptr;
    int f4;
    int f8;
    unsigned char buf[28];
};

static int sState_8034F3B0[5] = {0};
static int sDtorLink_8034F3C4[3] = {0};
static struct Obj_80009CEC sObj_8034F3D0 = {0};

extern void fn_8000D838(void *);
extern void destroyRegisteredGlobalObject(void);
extern void __register_global_object(void *, void *, void *);
extern int lbl_8034F3B0[];
extern int sBufferStaticDtorRecord;
extern int sBufferListEnd;

#pragma push
#pragma scheduling 603
#pragma opt_propagation off
void initGlobalBufferStatic(void) {
    fn_8000D838(&sBufferStaticDtorRecord);
    sState_8034F3B0[0] = 0;
    sState_8034F3B0[2] = 0;
    sState_8034F3B0[1] = 0x7B;
    sState_8034F3B0[3] = 0;
    sState_8034F3B0[4] = 0;
    sBufferListEnd = 0x7F000000;
    sObj_8034F3D0.ptr = sObj_8034F3D0.buf;
    sObj_8034F3D0.f8 = 28;
    sObj_8034F3D0.f4 = 0;
    __register_global_object(&sObj_8034F3D0, destroyRegisteredGlobalObject, sDtorLink_8034F3C4);
}
#pragma pop
