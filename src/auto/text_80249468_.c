// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

struct MenuFooterObj_80249468 {
    unsigned char pad[0x14];
    unsigned char f14;
    int f18;
    unsigned char f1c;
    void *f20;
    void *f24;
};

unsigned int gMenuFooter[5] = {0};
static unsigned char sPad_80498904[0x44] = {0};
static unsigned int sDtorLink_80498948[3] = {0};
static unsigned int sPad_80498954 = 0;
static struct MenuFooterObj_80249468 sMenuFooterObj = {0};

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void safeDeleteObject7(void);
extern unsigned char lbl_803438C0[];
extern int lbl_8055F250;
extern int lbl_8055F258;

void fn_80249468(void) {
    unsigned char *base = (unsigned char *)gMenuFooter;
    unsigned char *obj;

    fn_8000D838(&lbl_8055F250);
    obj = base + 0x68;
    *(void **)(obj + 0x24) = obj;
    *(int *)(base + 0x00) = 0;
    ((int *)base)[1] = 0x7B;
    ((int *)base)[2] = 0;
    ((int *)base)[3] = 0;
    ((int *)base)[4] = 0;
    lbl_8055F258 = 0x7F000000;
    *(char *)(obj + 0x14) = 0;
    *(int *)(obj + 0x18) = -1;
    *(char *)(obj + 0x1C) = 0;
    *(void **)(obj + 0x20) = lbl_803438C0;
    __register_global_object(obj, safeDeleteObject7, base + 0x58);
}
