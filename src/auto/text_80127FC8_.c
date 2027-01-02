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
    BgTaskEntry list[10];
    BgTaskTable() {
        flag = 0;
        field4 = 0;
    }
};

inline void *operator new(unsigned long, void *p) {
    return p;
}
#pragma push
#pragma scheduling 603
#pragma cplusplus on
extern "C" void initBgTaskTable(void) {
    fn_8000D838(&lbl_8055DF68);
    register BgTaskEntry *p = (BgTaskEntry *)(gBgTaskTable + 8);
    do {
        p->c = 0;
        p->a = 0;
        p->b = 0;
        p->d = 0;
        p++;
    } while (p < (BgTaskEntry *)(gBgTaskTable + 0xA8));
    gBgTaskTable[0] = 0;
    *(int *)(gBgTaskTable + 4) = 0;
}
