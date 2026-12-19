// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void fn_8000D838(void *);
void initLocalizedMessage();
extern unsigned char lbl_802FB6E0[];
extern unsigned char lbl_8034EF20[];
extern unsigned int lbl_8055D358;
struct Init {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
};
struct Hdr {
    struct Init init;
    char pad[0x1F0];
};
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
void fn_8000829C(void) {
    register int *src = (int *)lbl_802FB6E0;
    register int *dst = (int *)lbl_8034EF20;
    fn_8000D838(&lbl_8055D358);
    dst[1] = 0x7b;
    dst[0] = 0;
    dst[2] = 0;
    dst[3] = 0;
    dst[4] = 0;
    initLocalizedMessage(dst + 0x80, ((int *)lbl_802FB6E0) + 0x44, dst);
    initLocalizedMessage(dst + 0x83, src + 0x49);
    initLocalizedMessage(dst + 0x86, src + 0x4E);
    initLocalizedMessage(dst + 0x89, src + 0x53);
    initLocalizedMessage(dst + 0x8C, src + 0x58);
    initLocalizedMessage(dst + 0x8F, src + 0x5E);
    initLocalizedMessage(dst + 0x92, src + 0x63);
    initLocalizedMessage(dst + 0x95, src + 0x69);
    initLocalizedMessage(dst + 0x98, src + 0x6F);
    initLocalizedMessage(dst + 0x9B, src + 0x75);
    initLocalizedMessage(dst + 0x9E, src + 0x7A);
    initLocalizedMessage(dst + 0xA1, src + 0x7F);
}
#pragma scheduling reset
