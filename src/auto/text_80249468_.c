// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

/* Menu footer object: flag byte at +0x14, index at +0x18 (boot value -1),
 * flag byte at +0x1C, the option-query hook table pointer at +0x20 and a
 * self pointer at +0x24. */
struct MenuFooterObj {
    unsigned char pad[0x14];
    unsigned char f14;
    int f18;
    unsigned char f1c;
    void *queryTable;
    void *self;
};

unsigned int gMenuFooter[5] = {0};
static unsigned char sPad_80498904[0x44] = {0};
static unsigned int sDtorLink_80498948[3] = {0};
static unsigned int sPad_80498954 = 0;
static struct MenuFooterObj sMenuFooterObj = {0};

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void safeDeleteObject7(void);
extern unsigned char sMenuFooterQueryTable[];
extern int sMenuFooterStateHandle;
extern int sMenuFooterStateStatus;

#pragma push
#pragma scheduling 603
#pragma opt_propagation off
/* Initialize the menu footer color state (count 0x7B) and register the footer object for global cleanup. */ void constructMenuFooterObj(void) {
    fn_8000D838(&sMenuFooterStateHandle);
    gMenuFooter[1] = 0x7B;
    gMenuFooter[0] = 0;
    gMenuFooter[2] = 0;
    gMenuFooter[3] = 0;
    gMenuFooter[4] = 0;
    sMenuFooterStateStatus = 0x7F000000;
    sMenuFooterObj.f14 = 0;
    sMenuFooterObj.f18 = -1;
    sMenuFooterObj.f1c = 0;
    sMenuFooterObj.queryTable = sMenuFooterQueryTable;
    sMenuFooterObj.self = &sMenuFooterObj;
    __register_global_object(&sMenuFooterObj, safeDeleteObject7, sDtorLink_80498948);
}
#pragma pop

DECL_SECTION(".ctors") funcptr_t D_802ED430 = constructMenuFooterObj;
