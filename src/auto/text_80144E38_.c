#include <types.h>

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char gCountsHudFlag;
extern char *lbl_8055E1EC;
#pragma push
#pragma dont_inline on
#pragma scheduling 603
s32 readCountAndBestFlag(s32 arg0, s32 arg1, s8 *arg2) {
    s32 i;
    char *base = lbl_8055E1EC;
    if (arg2 != 0) {
        *arg2 = 1;
    }
    if (arg2 != 0) {
        char *e1 = base + (arg1 << 5);
        char *e2 = e1 + (arg0 << 2);
        s32 i;
        *arg2 = 1;
        for (i = 0; i < 8; i++) {
            if (*(s32 *)(e1 + i * 4 + 0x1514) > *(s32 *)(e2 + 0x1514)) {
                *arg2 = 0;
            }
        }
    }
    return ((s32 *)(base + (arg1 << 5) + 0x1514))[arg0];
}
#pragma pop
/* Returns the flag byte gating the race HUD's counts element. */ char countsHudEnabled(void) {
    /* Return the flag byte that gates drawing of the HUD's counts element. */
    return gCountsHudFlag;
}

/* Tail-call wrapper for readCountAndBestFlag(): returns the count held at
 * lbl_8055E1EC + 0x1514 + (group * 8 + entry) * 4 and, through `flag` (NULL
 * allowed), whether that count is the best of its group's eight entries --
 * readCountAndBestFlag stores 1 and clears it as soon as one of the eight exceeds the
 * entry.  drawCountsHud prints groups 0 and 1 for the record id at race-state
 * +0x24 as the HUD's two "%d" strings. */
/* Entry-point wrapper for readCountAndBestFlag: the count for one group entry, with the best-of-group flag written through `flag` when non-NULL. */ s32 queryGroupCount(void *entry, s32 group, s8 *flag) {
    return readCountAndBestFlag((s32)entry, group, flag);
}
