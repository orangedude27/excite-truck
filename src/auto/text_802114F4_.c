// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

__declspec(section ".sdata") extern unsigned char lbl_8055EEB0[];
extern unsigned int lbl_8055EEB8;
extern unsigned char lbl_80489C88[];
extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void destroyRegisteredObject(void);
extern void destroyUiGlobalObject(void);
struct Object_802114F4 { void *next; unsigned int zero; unsigned int size; };
struct Root_802114F4 {
    unsigned int a, b, c, d, e;
    char pad1[0x6418 - 0x14];
    struct Object_802114F4 reg1;
    struct Object_802114F4 obj1;
    char pad2[0x6630 - 0x6430];
    struct Object_802114F4 reg2;
    struct Object_802114F4 obj2;
};
static void initMod_802114F4(struct Root_802114F4 *r) {
    r->a = 0;
    r->b = 123;
    r->c = 0;
    r->d = 0;
    r->e = 0;
}
static void initList_802114F4(struct Object_802114F4 *obj) {
    obj->next = (char *)obj + 0xc;
    obj->size = 0x80;
    obj->zero = 0;
}
#pragma push
#pragma scheduling 603
void fn_802114F4(void) {
    struct Root_802114F4 *root = (struct Root_802114F4 *)lbl_80489C88;
    struct Object_802114F4 *obj;
    fn_8000D838(lbl_8055EEB0);
    root->a = 0;
    root->c = 0;
    root->b = 123;
    root->d = 0;
    root->e = 0;
    lbl_8055EEB8 = 0x7f000000;
    obj = &root->obj1;
    root->obj1.next = (char *)obj + 0xc;
    obj->size = 0x80;
    obj->zero = 0;
    __register_global_object(obj, destroyRegisteredObject, &root->reg1);
    obj = &root->obj2;
    root->obj2.next = (char *)obj + 0xc;
    obj->size = 0x80;
    obj->zero = 0;
    __register_global_object(obj, destroyUiGlobalObject, &root->reg2);
}
#pragma pop
