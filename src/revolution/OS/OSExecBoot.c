#include <revolution/OS.h>

extern void __OSBootDol(u32 dolOffset, u32 restartCode, const char** argv);

/* Saved MEM1 region bounds, recorded at boot from the exec params. */
static u32 SavedRegionEnd;
static u32 SavedRegionStart;

/* Disable interrupts, pin the MEM1 arena to the reserved 0x81280000-0x812F0000
 * range, and hand restartCode (flagged with 0x80000000) and a DOL at dolOffset
 * to __OSBootDol. argvDummy supplies an empty argv list. */
/* Disables interrupts, pins the MEM1 arena to 0x81280000-0x812F0000, and boots the DOL at dolOffset via __OSBootDol with restartCode | 0x80000000 and empty argv. */ void bootDolFromOffset(u32 restartCode, u32 dolOffset) {
    u32 argvDummy;

    OSDisableInterrupts();
    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812F0000);
    argvDummy = 0;
    __OSBootDol(dolOffset, restartCode | 0x80000000, (const char**)&argvDummy);
}

/* Copies the saved MEM1 region bounds, recorded at boot from the exec params,
 * into @p saveStart and @p saveEnd. __OSBootDol forwards them to the reboot
 * call so that this region survives the DOL launch. */
/* Copies the boot-recorded saved MEM1 region bounds into saveStart/saveEnd for the DOL reboot call. */ void getSavedMem1Region(u32* saveStart, u32* saveEnd) {
    *saveStart = SavedRegionStart;
    *saveEnd = SavedRegionEnd;
}
