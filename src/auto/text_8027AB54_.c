// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct Obj8027AB54 {
    unsigned char unk_00[0x30];
    unsigned int unk_30;
} Obj8027AB54;

extern void fn_8000D838(void *);
extern void resetEventContext(void *);
extern void __register_global_object(void *, void *, void *);
extern void deleteObjectIfFlagged(void);
extern unsigned char lbl_804A21E8[];
__declspec(section ".sdata") extern unsigned char lbl_8055F628[];
extern int sModuleStateFlag_8055F630;

typedef struct Last8027AB54 {
    unsigned char unk_00[0x0C];
    unsigned int unk_0C;
} Last8027AB54;

unsigned int sState_804A21E8[5] = { 0 };
unsigned char sPad1_804A21FC[0x598 - 0x14] = { 0 };
unsigned int sDtor1_804A2780[3] = { 0 };
Obj8027AB54 sObj1_804A278C = { { 0 }, 0 };
unsigned int sDtor2_804A27C0[3] = { 0 };
Obj8027AB54 sObj2_804A27CC = { { 0 }, 0 };
unsigned char sPad2_804A2800[0x1CF8 - 0x618] = { 0 };
Last8027AB54 sLast_804A3EE0 = { { 0 }, 0 };

static inline void initState_8027AB54(unsigned int *p) {
    p[2] = 0;
    p[1] = 0x7B;
    p[3] = 0;
    p[4] = 0;
}

static inline void initObj_8027AB54(Obj8027AB54 *obj) {
    obj->unk_30 = 0;
}

static inline void initLast_8027AB54(Last8027AB54 *last) {
    resetEventContext(&last->unk_0C);
}
#pragma push
#pragma scheduling 603
#pragma opt_propagation off
/* Module static initializer (.ctors): chains the static-destructor record, resets the shared 5-word state block and global word, then initializes and registers two global objects for deletion at exit and resets a trailing event context. */ void initGlobalObjectStatics(void) {
    fn_8000D838(lbl_8055F628);
    sState_804A21E8[0] = 0;
    sState_804A21E8[1] = 0x7B;
    sState_804A21E8[2] = 0;
    sState_804A21E8[3] = 0;
    sState_804A21E8[4] = 0;
    sModuleStateFlag_8055F630 = 0x7F000000;
    initObj_8027AB54(&sObj1_804A278C);
    __register_global_object(&sObj1_804A278C, deleteObjectIfFlagged, sDtor1_804A2780);
    initObj_8027AB54(&sObj2_804A27CC);
    __register_global_object(&sObj2_804A27CC, deleteObjectIfFlagged, sDtor2_804A27C0);
    initLast_8027AB54(&sLast_804A3EE0);
}
#pragma pop
