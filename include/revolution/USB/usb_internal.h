/* Internal types shared by the game's USB unit (src/revolution/USB/usb.c)
   and the SDK-style donor reconstruction (src/revolution/USB/usb_donor.c).
   Not part of the public SDK API; the R4QK01 variants match that game's
   wider command block. */
#ifndef RVL_USB_INTERNAL_H
#define RVL_USB_INTERNAL_H

#include <revolution/FS.h>
#include <revolution/IPC.h>
#include <types.h>

typedef enum {
    // Async message kinds; the value doubles as the number of block->clean[]
    // entries the callback frees (BULKMSG frees 3, CTRLMSG frees 7, ...).
    USB_NCLEAN_CLOSEDEVICE = 0,
#if defined(VERSION_R4QK01)
    USB_NCLEAN_MSG2 = 2,
#endif
    USB_NCLEAN_BULKMSG = 3,
#if defined(VERSION_R4QK01)
    USB_NCLEAN_MSG4 = 4,
#endif
    USB_NCLEAN_CTRLMSG = 7,
    USB_NCLEAN_MAX = 8
} USBNClean;

typedef enum {
    USB_IOCTLV_CTRLMSG,
    USB_IOCTLV_BLKMSG,
    USB_IOCTLV_INTRMSG,
#if defined(VERSION_R4QK01)
    USB_IOCTLV_LONGBLKMSG = 10
#endif
} USBIoctl;

typedef struct USBMsg {
    void* buffer; // at 0x0
    u16 length;   // at 0x4
} USBMsg;

typedef struct USBCommandBlock {
    USBCallback callback; // at 0x0
#if defined(VERSION_R4QK01)
    USBISOCallback isoCallback; // at 0x4
    void* callbackArg; // at 0x8
    void* isoCallbackArg; // at 0xC
    char UNK_0x10[0x4];
    void* clean[USB_NCLEAN_MAX]; // at 0x14
    u32 nclean; // at 0x34
    char UNK_0x38[0x40 - 0x38];
#else
    void* callbackArg;    // at 0x4
    char UNK_0x8[0x4];
    void* clean[USB_NCLEAN_MAX]; // at 0xC
    u32 nclean;                  // at 0x2C
    char UNK_0x30[0x40 - 0x30];
#endif
    union {
        char path[FS_MAX_PATH];
        USBMsg msg;
    }; // at 0x40
} USBCommandBlock;

#endif /* RVL_USB_INTERNAL_H */
