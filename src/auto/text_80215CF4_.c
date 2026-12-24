// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <macros.h>

extern void __register_global_object(void *, void *, void *);
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, void *, int, int);
extern void initLocalizedMessage(void *, void *);
extern void initFloatGauge(void *, void *, float, float, float, float, float);
extern void deletePooledUiObjectArray(void), deletePooledUiObjectWhenDeleting(void), initPooledUiRect(void), freeGlobalCppObjectOnDeleteFlag(void), destroyFloatGauge(void);
extern char lbl_8033D678[], lbl_8033D684[], lbl_8033D6F0[], lbl_80490510[];
extern int lbl_8055B840, lbl_8055B848, lbl_8055B850, lbl_8055B858, lbl_8055EEF8;
extern int lbl_8055EF00, lbl_8055EF04;
DECL_SECTION(".sdata") extern char lbl_8055EF50[];
extern float lbl_80563434, lbl_80563450, lbl_80563454;
typedef struct Obj80215CF4 { char pad[0x400]; } Obj80215CF4;
#pragma cplusplus on
extern "C" void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));
#pragma push
#pragma peephole on
#pragma pool_data on
#pragma scheduling 750
extern "C" void fn_80215CF4(void) {
    struct S0 {
        unsigned int f0;
        unsigned int f4;
        unsigned int f8;
        unsigned int fc;
        unsigned int f10;
        char pad[0x108 - 0x14];
    };
    struct S18C {
        char f0;
        char pad1[3];
        int f4;
        char f8;
        char pad9[3];
        void *fc;
        int f10;
        char pad14[0x54 - 0x14];
        void init(void *v) {
            f0 = 0;
            f4 = -1;
            f8 = 0;
            f10 = 0;
            fc = v;
        }
    };
    struct S1E0 {
        int f0;
        int f4;
        int f8;
        char fc;
        char pad[3];
    };
    struct S380 {
        int f0;
        int f4;
        int f8;
    };
    static S0 bss_000;
    static char bss_108[0x0C];
    static char bss_114[0x0C];
    static char bss_120[0x0C];
    static char bss_12C[0x0C];
    static char bss_138[0x0C];
    static char bss_144[0x0C];
    static char bss_150[0x10];
    static char bss_160[0x20];
    static char bss_180[0x0C];
    static S18C bss_18C;
    static S1E0 bss_1E0;
    static char bss_1F0[0x10];
    static char bss_200[0x180];
    static S380 bss_380;

    fn_8000D838(&lbl_8055EEF8);
    lbl_8055EF00 = 0xFFFF0000;
    bss_000.f0 = 0;
    bss_000.f4 = 0x7B;
    bss_000.f8 = 0;
    bss_000.fc = 0;
    bss_000.f10 = 0;
    lbl_8055EF04 = 0x7F000000;
    initLocalizedMessage(bss_108, &lbl_8055B840);
    initLocalizedMessage(bss_114, lbl_8033D678);
    initLocalizedMessage(bss_120, &lbl_8055B848);
    initLocalizedMessage(bss_12C, &lbl_8055B850);
    initLocalizedMessage(bss_138, &lbl_8055B858);
    initLocalizedMessage(bss_144, lbl_8033D684);
    initFloatGauge(bss_160, lbl_8055EF50, lbl_80563434, lbl_80563454, lbl_80563450, lbl_80563434, lbl_80563450);
    __register_global_object(bss_160, &destroyFloatGauge, bss_150);
    bss_18C.init(lbl_8033D6F0);
    __register_global_object(&bss_18C, &freeGlobalCppObjectOnDeleteFlag, bss_180);
    bss_1E0.f4 = 0;
    bss_1E0.fc = 0;
    fn_8002F53C(bss_200, &initPooledUiRect, &deletePooledUiObjectWhenDeleting, 0x18, 0x10);
    __register_global_object(0, &deletePooledUiObjectArray, bss_1F0);
    bss_380.f0 = 0;
    bss_380.f4 = 0;
    bss_380.f8 = 0;
}
#pragma pop
