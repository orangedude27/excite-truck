// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

unsigned int lbl_80498F58[5] = {0};
static unsigned int sDtorLink_80498F6C[3] = {0};
static unsigned int sGlobalObj_80498F78[3 + 50] = {0};
extern unsigned int lbl_8055F438;
extern unsigned int lbl_8055F440;
extern void fn_8000D838(void *);
extern void *cleanupGlobalObject(void *, int);
extern void __register_global_object(void *, void *(*)(void *, int), void *);

void fn_80265C5C(void) {
    unsigned char *const base = (unsigned char *)lbl_80498F58;
    unsigned char *object;

    fn_8000D838(&lbl_8055F438);
    *(unsigned int *)(base + 0x0) = 0;
    *(unsigned int *)(base + 0x4) = 0x7B;
    *(unsigned int *)(base + 0x8) = 0;
    *(unsigned int *)(base + 0xC) = 0;
    *(unsigned int *)(base + 0x10) = 0;
    lbl_8055F440 = 0x7F000000;
    object = base + 0x20;
    *(unsigned int *)(object + 0x0) = (unsigned int)(object + 0xC);
    *(unsigned int *)(object + 0x4) = 0;
    *(unsigned int *)(object + 0x8) = 0x32;
    __register_global_object(object, cleanupGlobalObject, base + 0x14);
}
