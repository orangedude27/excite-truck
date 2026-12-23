#ifndef RVL_SDK_REVOLUTION_DVD_DISK_LAYOUT_H
#define RVL_SDK_REVOLUTION_DVD_DISK_LAYOUT_H

#include <revolution/dvd.h>

/* On-disk layouts shared by the DVD driver and its donor variants. */

typedef struct DVDBB2 {
    u32 dolOffset; // at 0x0
    u32 fstOffset; // at 0x4
    u32 fstSize;   // at 0x8
    u32 fstLimit;  // at 0xC
    char UNK_0x30[0x40 - 0x30];
} DVDBB2;

typedef struct DVDDiskHeader {
    DVDDiskID diskID;           // at 0x0
    char name[64];              // at 0x20
    u8 disableVerifyHash;       // at 0x60
    u8 disableDiscEncrypt;      // at 0x61
    char padding[0x400 - 0x62]; // at 0x62
    char UNK_0x400[0x20];
    DVDBB2 bb2; // at 0x420
} DVDDiskHeader;

typedef struct DVDPartInfo {
    u32 offset; // at 0x0
    u32 type;   // at 0x4
} DVDPartInfo;

typedef struct DVDGameToc {
    u32 numPartition; // at 0x0
    u8 UNK_0x4[0x20 - 0x4];
} DVDGameToc;

#endif
