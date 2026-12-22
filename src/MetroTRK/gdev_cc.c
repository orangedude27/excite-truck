#include <types.h>
/* Review-source carve for the REXE01 MetroTRK gdev serial port cluster
 * (auto_03_800301FC_text, unattributed SDK-unknown region):
 *
 *   usr_puts_serial@80030D00      -> clears 3 sbss words
 *   gdev_cc_initialize@80031250   -> picks the next 0x300-byte CC buffer
 *   CircleBufferWriteBytes@80031C30 -> initializes the CC ring-buffer state
 *
 * Shared state: ring buffer at gCCBuffers (0x300 stride), sbss
 * lbl_8055D720..gCCBufferIndex (write/timing/count words).
 * TU stays unconfigured/review only.
 */

extern u8 gCCBuffers[];

extern u32 lbl_8055D720;
extern u32 lbl_8055D724;
extern u32 lbl_8055D728;
extern u16 lbl_8055D730;
extern u16 gCCMask2;
extern u16 gCCMask1;
extern u32 lbl_8055D738;
extern u32 lbl_8055D740;
extern u32 gCCWritePtr;
extern u32 gCCBufferIndex;

void usr_puts_serial(void) {
    lbl_8055D728 = 0;
    lbl_8055D724 = 0;
    lbl_8055D720 = 0;
}

void* gdev_cc_initialize(void) {
    u32 old = gCCBufferIndex;
    u32 next = (old + 1) & 1;

    gCCBufferIndex = next;
    gCCWritePtr = (u32)gCCBuffers + next * 0x300;

    return &gCCBuffers[old * 0x300];
}

void CircleBufferWriteBytes(void) {
    u16 mask = 0x8000;

    lbl_8055D740 = 0;
    gCCBufferIndex = 0;
    gCCWritePtr = (u32)gCCBuffers;
    lbl_8055D738 = 1;
    gCCMask1 = mask;
    gCCMask2 = mask;
    lbl_8055D730 = mask;
}