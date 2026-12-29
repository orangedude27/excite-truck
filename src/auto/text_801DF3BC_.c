// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern int __register_global_object(void *, void *, void *);
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, void *, int, int);
extern void destroyRegisteredContainer(void);
extern void initPopupElem(void);
struct Elem {
    s8 f0;
    void *f4;
    void *f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
};

struct Container {
    struct Elem *elems;
    s32 count;
    s32 capacity;
    struct Elem buf[8];
};

struct BigObj {
    struct Elem arr[9];
    char pad[0xC];
    struct Container container;
};

struct Glob {
    char f0[0xFC];
    char fFC[0xC];
    struct Container container;
};

struct Root {
    char pad[0xFC];
    char mid[0xC];
    struct Container c;
};

extern struct Root gPopupTable;
extern unsigned char gEmptyPopupValue;
extern unsigned char lbl_8055E9D0;
extern int lbl_8055E9D8;

static inline void initContainer(struct Container *c) {
    struct Elem *p;
    c->elems = c->buf;
    c->count = 0;
    c->capacity = 8;

    p = c->buf;
    do {
        p->f4 = &gEmptyPopupValue;
        p->f8 = &gEmptyPopupValue;
        p->f18 = 0;
        p->f0 = 0;
        p->fC = 0;
        p->f10 = 0;
        p->f14 = -1;
        p++;
    } while (p < c->buf + 8);
}

void fn_801DF3BC(void) {
    char *base = (char *)&gPopupTable;
    struct Container *c = (struct Container *)(base + 0x108);
    struct Elem *p;

    fn_8000D838(&lbl_8055E9D0);
    lbl_8055E9D8 = 0x7F000000;
    fn_8002F53C(base, &initPopupElem, 0, 0x1C, 9);

    c->elems = c->buf;
    c->capacity = 8;
    c->count = 0;

    p = c->buf;
    do {
        p->f4 = &gEmptyPopupValue;
        p->f8 = &gEmptyPopupValue;
        p->f18 = 0;
        p->f0 = 0;
        p->fC = 0;
        p->f10 = 0;
        p->f14 = -1;
        p++;
    } while (p < c->buf + 8);

    __register_global_object(base + 0x108, (void *)&destroyRegisteredContainer, base + 0xFC);
}
