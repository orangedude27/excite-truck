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
extern int lbl_8055D360;
extern int lbl_8055D368;

void fn_80009CEC(void) {
    int *const base = lbl_8034F3B0;
    int *sub;
    fn_8000D838(&lbl_8055D360);
    base[0] = 0;
    base[1] = 123;
    base[2] = 0;
    base[3] = 0;
    base[4] = 0;
    lbl_8055D368 = 0x7F000000;
    sub = base + 8;
    sub[0] = (int)(sub + 3);
    sub[1] = 0;
    sub[2] = 28;
    __register_global_object(sub, destroyRegisteredGlobalObject, base + 5);
}
