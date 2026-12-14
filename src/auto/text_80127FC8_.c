// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern unsigned char gBgTaskTable[];
extern unsigned char lbl_8055DF68;

#pragma cplusplus on
extern "C" void fn_8000D838(void *);

struct BgTaskEntry {
    int a;
    int b;
    int c;
    unsigned char d;
    BgTaskEntry() {
        c = 0;
        a = 0;
        b = 0;
        d = 0;
    }
};

struct BgTaskTable {
    unsigned char flag;
    int field4;
    BgTaskEntry first;
    BgTaskEntry list[9];
    BgTaskTable() {
        flag = 0;
        field4 = 0;
    }
};

inline void *operator new(unsigned long, void *p) {
    return p;
}
#pragma cplusplus reset
void fn_80127FC8(void) {
    unsigned char *end;
    unsigned char *p;
    unsigned char *start;
    unsigned char *bulkEnd;
    unsigned char *tailEnd;
    int length;
    int rounded;
    int countPlusOne;
    int bulkOK;
    int rangeOK;
    int signedOK;
    int signLength;
    int signRounded;
    int bulkCount;
    int tailCount;

    fn_8000D838(&lbl_8055DF68);
    end = gBgTaskTable + 0xA8;
    p = gBgTaskTable + 0x18;
    *(int *)(gBgTaskTable + 0x10) = 0;
    *(int *)(gBgTaskTable + 8) = 0;
    *(int *)(gBgTaskTable + 0xC) = 0;
    gBgTaskTable[0x14] = 0;

    if (p < end) {
        start = gBgTaskTable + 0x18;
        length = (int)(end - start);
        rounded = (length + 0xF) / 16;
        countPlusOne = rounded + 1;
        bulkEnd = gBgTaskTable + 0x28;
        if (countPlusOne > 8) {
            bulkOK = 0;
            rangeOK = 0;
            if (start <= end) {
                signLength = 1;
                if (!(length & (int)0x80000000) && ((length + 0xF) & (int)0x80000000)) {
                    signLength = 0;
                }
                if (signLength != 0) {
                    rangeOK = 1;
                }
            }
            if (rangeOK != 0) {
                signRounded = rounded & (int)0x80000000;
                signedOK = 1;
                if ((signRounded == 0) && (signRounded != (countPlusOne & (int)0x80000000))) {
                    signedOK = 0;
                }
                if (signedOK != 0) {
                    bulkOK = 1;
                }
            }
            if (bulkOK != 0) {
                bulkCount = (unsigned int)((bulkEnd + 0x7F) - p) >> 7;
                if (p < bulkEnd) {
                    do {
                        *(int *)(p + 8) = 0;
                        *(int *)(p + 0) = 0;
                        *(int *)(p + 4) = 0;
                        p[0xC] = 0;
                        *(int *)(p + 0x18) = 0;
                        *(int *)(p + 0x10) = 0;
                        *(int *)(p + 0x14) = 0;
                        p[0x1C] = 0;
                        *(int *)(p + 0x28) = 0;
                        *(int *)(p + 0x20) = 0;
                        *(int *)(p + 0x24) = 0;
                        p[0x2C] = 0;
                        *(int *)(p + 0x38) = 0;
                        *(int *)(p + 0x30) = 0;
                        *(int *)(p + 0x34) = 0;
                        p[0x3C] = 0;
                        *(int *)(p + 0x48) = 0;
                        *(int *)(p + 0x40) = 0;
                        *(int *)(p + 0x44) = 0;
                        p[0x4C] = 0;
                        *(int *)(p + 0x58) = 0;
                        *(int *)(p + 0x50) = 0;
                        *(int *)(p + 0x54) = 0;
                        p[0x5C] = 0;
                        *(int *)(p + 0x68) = 0;
                        *(int *)(p + 0x60) = 0;
                        *(int *)(p + 0x64) = 0;
                        p[0x6C] = 0;
                        *(int *)(p + 0x78) = 0;
                        *(int *)(p + 0x70) = 0;
                        *(int *)(p + 0x74) = 0;
                        p[0x7C] = 0;
                        p += 0x80;
                        bulkCount--;
                    } while (bulkCount != 0);
                }
            }
        }
        tailEnd = gBgTaskTable + 0xA8;
        tailCount = (unsigned int)((tailEnd + 0xF) - p) >> 4;
        if (p < tailEnd) {
            do {
                *(int *)(p + 8) = 0;
                *(int *)(p + 0) = 0;
                *(int *)(p + 4) = 0;
                p[0xC] = 0;
                p += 0x10;
                tailCount--;
            } while (tailCount != 0);
        }
    }
    gBgTaskTable[0] = 0;
    *(int *)(gBgTaskTable + 4) = 0;
}
