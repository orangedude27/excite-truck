// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

__declspec(section ".sdata") extern char lbl_8055F238[];
extern char lbl_80498890[];
extern char lbl_80342FD0[];
extern char lbl_80342FEC[];
extern float menuTextZero;
extern unsigned int lbl_8055F240;
extern void *gSaveInterface;
extern void fn_8000D838(void *);
extern void destroySaveInterface(void);
extern void __register_global_object(void *, void *, void *);
void fn_8024512C(void) {
    char *base;
    char *obj;
    base = lbl_80498890;
    fn_8000D838(lbl_8055F238);
    obj = base + 0x20;
    *(float *)(obj + 0x18) = menuTextZero;
    *(int *)(base + 0x0) = 0;
    *(int *)(base + 0x8) = 0;
    *(int *)(base + 0x4) = 0x7B;
    *(int *)(base + 0xC) = 0;
    *(int *)(base + 0x10) = 0;
    lbl_8055F240 = 0x7F000000;
    *(char **)(base + 0x20) = lbl_80342FD0;
    *(char **)(obj + 4) = lbl_80342FEC;
    *(int *)(obj + 8) = 0;
    *(int *)(obj + 0xC) = 0;
    *(int *)(obj + 0x10) = 0;
    *(int *)(obj + 0x14) = 0;
    gSaveInterface = obj;
    *(char *)(obj + 0x1C) = 0;
    *(char *)(obj + 0x1D) = 0;
    *(int *)(obj + 0x20) = 0;
    __register_global_object(obj, destroySaveInterface, base + 0x14);
}
