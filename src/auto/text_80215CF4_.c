// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <macros.h>

extern void __register_global_object(void *, void *, void *);
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, void *, int, int);
extern void initLocalizedMessage(void *, void *);
extern void initFloatGauge(void *, void *, float, float, float, float, float);
extern void fn_80215EA8(void), fn_80215EC4(void), fn_80215F04(void), fn_80215F1C(void), fn_80215F5C(void);
extern char lbl_8033D678[], lbl_8033D684[], lbl_8033D6F0[], lbl_80490510[];
extern int lbl_8055B840, lbl_8055B848, lbl_8055B850, lbl_8055B858, lbl_8055EEF8;
extern int lbl_8055EF00, lbl_8055EF04;
DECL_SECTION(".sdata") extern char lbl_8055EF50[];
extern float lbl_80563434, lbl_80563450, lbl_80563454;
typedef struct Obj80215CF4 { char pad[0x400]; } Obj80215CF4;
#pragma cplusplus on
extern "C" void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));
#pragma push
#pragma peephole off
extern "C" void fn_80215CF4(void) {
    register unsigned int zero;
    register char *base = lbl_80490510;
    fn_8000D838(&lbl_8055EEF8);
    lbl_8055EF00 = 0xFFFF0000;
    zero = 0;
    {
        unsigned int *p = (unsigned int *)base;
        ((volatile unsigned int *)base)[0] = zero;
        p[1] = 0x7B;
        p[2] = zero;
        p[3] = zero;
        p[4] = zero;
    }
    lbl_8055EF04 = 0x7F000000;
    initLocalizedMessage(base + 0x108, &lbl_8055B840);
    initLocalizedMessage(base + 0x114, lbl_8033D678);
    initLocalizedMessage(base + 0x120, &lbl_8055B848);
    initLocalizedMessage(base + 0x12C, &lbl_8055B850);
    initLocalizedMessage(base + 0x138, &lbl_8055B858);
    initLocalizedMessage(base + 0x144, lbl_8033D684);
    initFloatGauge(base + 0x160, lbl_8055EF50, lbl_80563434, lbl_80563454, lbl_80563450, lbl_80563434, lbl_80563450);
    __register_global_object(base + 0x160, &fn_80215F5C, base + 0x150);
    {
        char *p = base + 0x18C;
        base[0x18C] = (char)zero;
        p[8] = (char)zero;
        *(int *)(p + 0xC) = (int)lbl_8033D6F0;
        *(int *)(p + 4) = -1;
        *(int *)(p + 0x10) = zero;
        __register_global_object(p, &fn_80215F1C, base + 0x180);
    }
    {
        char *p = base + 0x1E0;
        *(int *)(p + 4) = zero;
        p[0xC] = (char)zero;
    }
    fn_8002F53C(base + 0x200, &fn_80215F04, &fn_80215EC4, 0x18, 0x10);
    __register_global_object(0, &fn_80215EA8, base + 0x1F0);
    {
        unsigned int *p = (unsigned int *)(base + 0x380);
        ((unsigned int *)base)[0xE0] = zero;
        p[1] = zero;
        p[2] = zero;
    }
}
#pragma pop
