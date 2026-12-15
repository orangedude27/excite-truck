// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void fn_80236914(void);
extern int runDescriptorUiFlow(void *, int, int, int);
extern int lbl_804987E0[5];
extern unsigned char lbl_8055BAC0, lbl_8055BABC, lbl_8055BAB8, lbl_8055BC98, lbl_8055BCA0;
extern unsigned char lbl_802FA280[];
extern unsigned char lbl_80341CE4[];
typedef unsigned char u8;
typedef signed int s32;
extern s32 gTimedActionEndMs;
extern s32 gTimedActionStartMs;
extern u8 gTimedActionComplete;
extern s32 gTickCallback;
extern u8 gNandWasIdle;
extern void *gTimedActionTarget;
extern s32 fn_802E8D84(void);
extern u8 lbl_80341CC8[];
extern u8 gMemoryUiGroupFlags[3];
extern s32 lbl_8055F1C8;
extern s32 hideActiveWindowGroup(s32);
extern s32 showActiveWindowGroup(s32);
extern s32 KERNEL_GetTimeMs(void);

// Returns the base of the global table of UI layout names and menu messages (starts with "mem3line.lyt").
#pragma dont_inline on
void *fn_8023E5A8(void) {
    return lbl_80341CC8;
}
#pragma dont_inline off

extern void *operatorNew(int, const char *);
extern int stringListInit(int, int);
extern void stringListAppend(int, void *, int);
extern void stringListDestroy(int, int);
extern int strlen(const char *);
extern void fn_8023F870(void);
extern void fn_8023F874(void);
extern int gTimedActionEndMs, gTimedActionStartMs;
extern unsigned char gTimedActionComplete;
extern unsigned char lbl_80341CE4[], lbl_80341CF0[];
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" void startTimedAction(void *arg0, int arg1) {
    class Obj {
    public:
        virtual void f0();
        virtual char *f1();
    };
    int values[36];
    int now;
    int handle;
    int i;
    int length;
    int *base;
    int *e;
    register int t0, t2, t3, t4;
    int e0, e1, e2, e3, e4;
    void *second;
    Obj *object;
    int p_cf0, c10, p_bab8, p_6914, c2;

    now = KERNEL_GetTimeMs();
    gTimedActionTarget = arg0;
    gTimedActionEndMs = now + 0x5dc;
    gTimedActionComplete = 0;
    gTimedActionStartMs = now + 0x3e8;
    handle = (int)operatorNew(0x14, (const char *)lbl_80341CE4);
    if (handle != 0)
        handle = ((int (*)(int, int, int))stringListInit)(handle, 14, 0x20);
    for (i = 0; i < 14; i++)
        stringListAppend(handle, &lbl_8055BC98, 0);

    values[7] = 8;
    values[9] = 0;
    values[8] = (int)fn_8023F874;
    values[6] = (int)&lbl_8055BAC0;
    values[10] = 0;
    values[12] = 8;
    values[11] = (int)&lbl_8055BABC;
    values[13] = (int)fn_8023F870;
    values[14] = 1;
    values[15] = 0;

    object = (Obj *)arg0;
    length = strlen(object->f1());
    second = object->f1();

    base = (int *)lbl_802FA280;
    t0 = *base++;
    values[18] = (int)second;
    e = lbl_804987E0;
    e0 = e[0];
    e1 = e[1];
    e2 = e[2];
    e3 = e[3];
    e4 = e[4];
    t2 = base[0];
    t3 = base[1];
    t4 = base[2];

    p_cf0 = (int)&lbl_80341CF0;
    c10 = 10;
    p_bab8 = (int)&lbl_8055BAB8;
    p_6914 = (int)fn_80236914;
    c2 = 2;

    values[16] = (int)&lbl_8055BCA0;
    values[17] = 3;
    values[19] = length;
    values[20] = 0;
    values[21] = p_cf0;
    values[22] = c10;
    values[23] = handle;
    values[24] = 0;
    values[25] = 0;
    values[26] = p_bab8;
    values[27] = 8;
    values[28] = p_6914;
    values[29] = c2;
    values[30] = 0;
    values[31] = e0;
    values[32] = e1;
    values[33] = e2;
    values[34] = e3;
    values[35] = e4;
    values[0] = t0;
    values[2] = t2;
    values[3] = t3;
    values[4] = t4;
    values[1] = (int)&values[6];
    runDescriptorUiFlow(values, -999, -999, 1);
    stringListDestroy(handle, 1);
}
#pragma use_lmw_stmw on
#pragma cplusplus reset

extern unsigned char lbl_80341CC8[];
extern unsigned char lbl_8055BCA8, lbl_8055BCB0, lbl_8055BCB8;
extern int lbl_8055F1C8;
extern unsigned char lbl_8055BAC0, lbl_8055BCA0, lbl_8055BCC0, lbl_8055BCC8, lbl_8055BCD0, lbl_8055BCD8, lbl_8055BCE0, lbl_8055BCE8, lbl_8055BCF0, lbl_8055BCF8, lbl_8055BD00, lbl_8055BD08;
extern int lbl_804987E0[5];
extern unsigned char lbl_802FA294[];
extern unsigned char lbl_80341CF0[];
extern int KERNEL_GetTimeMs(void);
extern void Abend_Log(const char *, ...);
extern int runDescriptorUiFlow(void *, int, int, int);
extern void refreshMemoryUiWindowGroups(void);
extern void fn_80236914(void);
void startMemoryUiFlow(int mode) {
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
    register char *base = (char *)lbl_80341CC8;
    char name[32] = {0};
    int hdr[8];
    char a[128] = {0}, b[128] = {0}, c[128] = {0};
    int table[65];
    switch (mode) {
    case 0: strcpy(name, base + 0x34); break;
    case 1: strcpy(name, base + 0x40); break;
    case 2: strcpy(name, base + 0x4c); break;
    case 3: strcpy(name, (char *)&lbl_8055BCA8); break;
    case 4: strcpy(name, (char *)&lbl_8055BCB0); break;
    case 5: strcpy(name, base + 0x58); break;
    case 6: strcpy(name, base + 0x68); break;
    case 7:
        strcpy(name, base + 0x74);
        strcpy(a, base + 0x84);
        strcpy(b, base + 0xa0);
        strcpy(c, base + 0xb8);
        break;
    case 8:
        strcpy(name, base + 0xc4);
        strcpy(a, base + 0xd4);
        strcpy(b, base + 0xf4);
        strcpy(c, (char *)&lbl_8055BCB8);
        break;
    case 9:
        strcpy(name, base + 0xc4);
        strcpy(a, base + 0x114);
        strcpy(b, base + 0x138);
        strcpy(c, base + 0x14c);
        break;
    case 10:
        strcpy(name, base + 0x160);
        strcpy(a, base + 0x174);
        strcpy(b, base + 0x198);
        strcpy(c, (char *)&lbl_8055BCB8);
        break;
    default:
        Abend_Log(base + 0x1ac);
        strcpy(name, base + 0x1e8);
        strcpy(a, base + 0x1f8);
        strcpy(b, base + 0x21c);
        strcpy(c, base + 0x238);
        break;
    }
    ((u8 *)&gMemoryUiGroupFlags)[0] = 0;
    ((u8 *)&gMemoryUiGroupFlags)[2] = 0;
    ((u8 *)&gMemoryUiGroupFlags)[1] = 0;
    hdr[2] = 1; hdr[1] = 0; hdr[0] = 0;
    switch (mode) {
    case 2:
        hdr[0] = 1;
    case 0:
    case 1:
        hdr[1] = 1;
    case 10:
        ((u8 *)&gMemoryUiGroupFlags)[0] = 1;
        ((u8 *)&gMemoryUiGroupFlags)[2] = 1;
        ((u8 *)&gMemoryUiGroupFlags)[1] = 1;
        break;
    case 5:
        hdr[0] = 1;
    case 3:
    case 4:
    case 6:
        hdr[1] = 1;
        hdr[2] = 0;
        ((u8 *)&gMemoryUiGroupFlags)[2] = 1;
        ((u8 *)&gMemoryUiGroupFlags)[1] = 1;
        break;
    case 9:
        hdr[1] = 1;
    case 7:
    case 8:
        ((u8 *)&gMemoryUiGroupFlags)[0] = 1;
        lbl_8055F1C8 = KERNEL_GetTimeMs() + 100;
        break;
    }
    table[0] = (int)&lbl_8055BAC0; table[1] = 8; table[2] = (int)refreshMemoryUiWindowGroups;
    table[3] = 0; table[4] = 0;
    table[5] = (int)&lbl_8055BCC0; table[6] = 2;
    table[7] = (int)&hdr[2]; table[8] = 0; table[9] = 0;
    table[10] = (int)&lbl_8055BCC8; table[11] = 2; table[12] = (int)&hdr[1];
    table[13] = 0; table[14] = 0;
    table[15] = (int)&lbl_8055BCD0; table[16] = 2; table[17] = (int)&hdr[0];
    table[18] = 0; table[19] = 0;
    table[20] = (int)&lbl_8055BCA0; table[21] = 3; table[22] = (int)name;
    table[23] = 32; table[24] = 0;
    table[25] = (int)&lbl_8055BCD8; table[26] = 3; table[27] = (int)a;
    table[28] = 128; table[29] = 0;
    table[30] = (int)&lbl_8055BCE0; table[31] = 3; table[32] = (int)b;
    table[33] = 128; table[34] = 0;
    table[35] = (int)&lbl_8055BCE8; table[36] = 3; table[37] = (int)c;
    table[38] = 128; table[39] = 0;
    table[40] = (int)&lbl_8055BCF0; table[41] = 3; table[42] = (int)&lbl_8055BCB8;
    table[43] = 4; table[44] = 0;
    table[45] = (int)&lbl_8055BCF8; table[46] = 3; table[47] = (int)&lbl_8055BCB8;
    table[48] = 4; table[49] = 0;
    table[50] = (int)&lbl_8055BD00; table[51] = 3; table[52] = (int)&lbl_8055BCB8;
    table[53] = 4; table[54] = 0;
    table[55] = (int)&lbl_8055BD08; table[56] = 3; table[57] = (int)&lbl_8055BCB8;
    table[58] = 4; table[59] = 0;
    table[60] = lbl_804987E0[0]; table[61] = lbl_804987E0[1];
    table[62] = lbl_804987E0[2]; table[63] = lbl_804987E0[3];
    table[64] = lbl_804987E0[4];
    hdr[3] = *(int *)lbl_802FA294;
    hdr[4] = *(int *)(lbl_802FA294 + 4);
    hdr[5] = *(int *)(lbl_802FA294 + 8);
    hdr[6] = *(int *)(lbl_802FA294 + 12);
    hdr[7] = *(int *)(lbl_802FA294 + 16);
    hdr[4] = (int)table;
    if (mode == 3 && hdr[0] == 0) runDescriptorUiFlow(&hdr[3], -999, -999, 1);
}

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void refreshMemoryUiWindowGroups(void) {
    /* Show or hide each of the three UI groups based on its visibility flag. */
    u8 *flags;
    s32 i;
    flags = (u8 *)&gMemoryUiGroupFlags;
    i = 0;
    do {
        if (*flags != 0) {
            showActiveWindowGroup(i + 1);
        } else {
            hideActiveWindowGroup(i + 1);
        }
        i++;
        flags++;
    } while (i < 3);
}
#pragma scheduling on
s32 fn_8023ECF8(void) {
    /* Timeout check: true once the milliseconds-since-boot clock (KERNEL_GetTimeMs)
       has passed the deadline in lbl_8055F1C8, set earlier to now + 100 ms. */
    return lbl_8055F1C8 < KERNEL_GetTimeMs();
}

extern unsigned char lbl_8055B860;
extern int lbl_802FA2A8[5];
#pragma use_lmw_stmw off
#pragma dont_inline on
void fn_8023ED30(void)
{
#pragma opt_propagation off
  int c0 = lbl_804987E0[0];
  int c1 = lbl_804987E0[1];
  int c2 = lbl_804987E0[2];
  int c3 = lbl_804987E0[3];
  int c4 = lbl_804987E0[4];
  int *source = (int *) lbl_802FA2A8;
  int a0 = *source;
  int three = 3;
  int four = 4;
  int six = 6;
  int thirteen = 13;
  int minus2 = -2;
  int zero = 0;
  int pB860 = (int) (&lbl_8055B860);
  int pBCA0 = (int) (&lbl_8055BCA0);
  int pBCD8 = (int) (&lbl_8055BCD8);
  int pBCE0 = (int) (&lbl_8055BCE0);
  int pBCE8 = (int) (&lbl_8055BCE8);
  int pBCF0 = (int) (&lbl_8055BCF0);
  int pBCF8 = (int) (&lbl_8055BCF8);
  int pBD00 = (int) (&lbl_8055BD00);
  int pBD08 = (int) (&lbl_8055BD08);
  int a1 = source[1];
  int a2 = source[2];
  int a3 = source[3];
  int a4 = source[4];
  int values[50];
  int args[5];
  {
  int base = (int) lbl_80341CC8;
  values[1] = six;
  values[7] = base + 0x2A8;
  values[3] = minus2;
  values[0] = pB860;
  values[5] = pBCA0;
  values[2] = zero;
  values[6] = three;
  values[9] = zero;
  values[8] = four;
  values[4] = thirteen;
  values[11] = three;
  values[10] = pBCD8;
  values[13] = four;
  values[12] = base + 0x2C0;
  values[14] = zero;
  values[16] = three;
  values[15] = pBCE0;
  values[17] = base + 0x2DC;
  values[18] = four;
  values[19] = zero;
  values[21] = three;
  values[20] = pBCE8;
  values[22] = (int) (&lbl_8055BCB8);
  values[23] = four;
  values[25] = pBCF0;
  values[26] = three;
  values[24] = zero;
  values[27] = (int) (&lbl_8055BCB8);
  values[28] = four;
  values[29] = zero;
  values[31] = three;
  values[30] = pBCF8;
  values[32] = (int) (&lbl_8055BCB8);
  values[33] = four;
  values[34] = zero;
  values[37] = base + 0x2F4;
  }
  values[35] = pBD08;
  values[36] = three;
  values[38] = four;
  values[39] = zero;
  values[40] = pBD00;
  values[41] = three;
  values[42] = (int) (&lbl_8055BCB8);
  values[43] = four;
  values[44] = zero;
  values[45] = c0;
  values[46] = c1;
  values[47] = c2;
  values[48] = c3;
  values[49] = c4;
  gNandWasIdle = 0;
  args[0] = a0;
  args[1] = a1;
  args[2] = a2;
  args[3] = a3;
  args[4] = a4;
  args[0] = (int) fn_8023E5A8();
  args[1] = (int) values;
  fn_802146BC(args, -999, -999, 1);
}
#pragma dont_inline off
#pragma opt_propagation on
extern int lbl_802FA2BC[5];
#pragma cplusplus on
extern "C" int fn_8023EEF8(void)
{
  int *source = (int *) lbl_802FA2BC;
  int values[55];
  int args[5];
  int a0, a1, a2, a3, a4;

  values[1] = 6;
  values[0] = (int) (&lbl_8055B860);
  values[5] = (int) (&lbl_8055B860);
  values[6] = 6;
  values[3] = -2;
  values[4] = 0xD;
  values[2] = 0;
  values[7] = 0;
  values[8] = -1;
  values[9] = 0x1B;
  values[11] = 3;
  values[10] = (int) (&lbl_8055BCA0);
  values[13] = 4;
  values[12] = ((int) lbl_80341CC8) + 0x304;
  values[14] = 0;
  values[15] = (int) (&lbl_8055BCD8);
  values[16] = 3;
  values[17] = ((int) lbl_80341CC8) + 0x310;
  values[18] = 4;
  values[19] = 0;
  values[22] = ((int) lbl_80341CC8) + 0x330;
  values[20] = (int) (&lbl_8055BCE0);
  values[21] = 3;
  values[23] = 4;
  values[24] = 0;
  values[25] = (int) (&lbl_8055BCE8);
  values[27] = ((int) lbl_80341CC8) + 0x350;
  values[26] = 3;
  values[28] = 4;
  values[29] = 0;
  values[30] = (int) (&lbl_8055BCF0);
  values[31] = 3;
  values[32] = ((int) lbl_80341CC8) + 0x374;
  values[33] = 4;
  values[34] = 0;
  values[35] = (int) (&lbl_8055BCF8);
  values[36] = 3;
  values[37] = (int) (&lbl_8055BCB8);
  values[38] = 4;
  values[39] = 0;
  values[40] = (int) (&lbl_8055BD08);
  values[41] = 3;
  values[42] = ((int) lbl_80341CC8) + 0x2F4;
  values[43] = 4;
  values[44] = 0;
  values[45] = (int) (&lbl_8055BD00);
  values[46] = 3;
  values[47] = ((int) lbl_80341CC8) + 0x390;
  values[48] = 4;
  values[49] = 0;
  values[50] = lbl_804987E0[0];
  values[51] = lbl_804987E0[1];
  values[52] = lbl_804987E0[2];
  values[53] = lbl_804987E0[3];
  values[54] = lbl_804987E0[4];
  a0 = *source++;
  a1 = *source++;
  a2 = *source++;
  a3 = *source++;
  a4 = *source++;
  args[0] = a0;
  args[1] = a1;
  gNandWasIdle = 0;
  args[2] = a2;
  args[3] = a3;
  args[4] = a4;
  args[0] = (int) fn_8023E5A8();
  args[1] = (int) values;
  return (((int (*)(void *, int, int, int)) runDescriptorUiFlow)((void *) args, -999, -999, 1) + 2) == 0;
}
#pragma cplusplus reset

#pragma use_lmw_stmw off
extern unsigned char lbl_8055BD10;
extern unsigned char lbl_8055BD18;
extern unsigned char lbl_8055BCF0;
extern unsigned char lbl_8055BCF8;
extern unsigned char lbl_8055BD08;
extern unsigned char lbl_8055BD00;
extern void fn_8023F9E8(void);
#pragma cplusplus on
struct DialogEntry {
    const void *label;
    int type;
    const void *value;
    int flags;
    int id;
    DialogEntry(const void *l, int t, const void *v, int f, int i) {
        type = t;
        label = l;
        value = v;
        flags = f;
        id = i;
    }
    DialogEntry(const int *src) {
        label = (const void *)src[0];
        type = src[1];
        value = (const void *)src[2];
        flags = src[3];
        id = src[4];
    }
};
struct DialogHeader {
    const void *v[5];
};
static inline int runTwoButtonDialog(
    const void *title,
    const void *l1,
    const void *l2,
    const void *l3,
    const void *l4,
    const void *l5,
    const void *ok,
    const void *cancel)
{
    DialogEntry data[11] = {
        DialogEntry(&lbl_8055B860, 6, 0, -2, 0xD),
        DialogEntry(&lbl_8055B860, 6, (const void *)fn_8023F9E8, -1, 0x1B),
        DialogEntry(&lbl_8055BCA0, 3, title, 4, 0),
        DialogEntry(&lbl_8055BCD8, 3, l1, 4, 0),
        DialogEntry(&lbl_8055BCE0, 3, l2, 4, 0),
        DialogEntry(&lbl_8055BCE8, 3, l3, 4, 0),
        DialogEntry(&lbl_8055BCF0, 3, l4, 4, 0),
        DialogEntry(&lbl_8055BCF8, 3, l5, 4, 0),
        DialogEntry(&lbl_8055BD08, 3, ok, 4, 0),
        DialogEntry(&lbl_8055BD00, 3, cancel, 4, 0),
        DialogEntry(lbl_804987E0)
    };
    DialogHeader args = { fn_8023E5A8(), data };
    return (runDescriptorUiFlow(&args, -999, -999, 1) + 2) == 0;
}
#pragma cplusplus reset
int fn_8023F0E8(void) {
    register int r31_val = (int)lbl_80341CC8 + 0x3A8;
    register int r30_val = (int)&lbl_8055BCB8;
    register int r29_val = (int)lbl_80341CC8 + 0x3C8;
    register int r28_val = (int)&lbl_8055BCB8;
    register int r27_val = (int)&lbl_8055BCB8;
    register int r26_val = (int)&lbl_8055BD18;
    register int r25_val = (int)lbl_80341CC8 + 0x3E8;
    int args[5];
    int values[55];

    values[7] = (int)fn_8023F9E8;
    values[1] = 6;
    values[5] = (int)&lbl_8055B860;
    values[0] = (int)&lbl_8055B860;
    values[8] = -1;
    values[25] = (int)&lbl_8055BCE8;
    values[3] = -2;
    values[6] = 6;
    values[9] = 0x1B;
    values[4] = 0xD;
    values[12] = (int)&lbl_8055BD10;
    values[30] = (int)&lbl_8055BCF0;
    values[10] = (int)&lbl_8055BCA0;
    values[2] = 0;
    values[20] = (int)&lbl_8055BCE0;
    values[11] = 3;
    values[35] = (int)&lbl_8055BCF8;
    values[15] = (int)&lbl_8055BCD8;
    values[21] = 3;
    values[19] = 0;
    values[18] = 4;
    values[17] = r31_val;
    values[16] = 3;
    values[14] = 0;
    values[13] = 4;
    values[22] = r30_val;
    values[23] = 4;
    values[24] = 0;
    values[26] = 3;
    values[27] = r29_val;
    values[28] = 4;
    values[29] = 0;
    values[31] = 3;
    values[32] = r28_val;
    values[33] = 4;
    values[34] = 0;
    values[36] = 3;
    values[37] = r27_val;
    values[38] = 4;
    values[39] = 0;
    values[41] = 3;
    values[40] = (int)&lbl_8055BD08;
    values[42] = r26_val;
    values[43] = 4;
    values[44] = 0;
    values[46] = 3;
    values[45] = (int)&lbl_8055BD00;
    values[48] = 4;
    values[49] = 0;
    values[50] = lbl_804987E0[0];
    values[52] = lbl_804987E0[2];
    values[47] = r25_val;
    values[51] = lbl_804987E0[1];
    values[53] = lbl_804987E0[3];
    values[54] = lbl_804987E0[4];

    args[0] = 0;
    args[1] = 0;
    args[2] = 0;
    args[3] = 0;
    args[4] = 0;
    args[0] = (int)fn_8023E5A8();
    args[1] = (int)values;
    return (runDescriptorUiFlow(args, -999, -999, 1) + 2) == 0;
}

extern int lbl_802FA2D0[5];
extern unsigned char lbl_8055BD20;
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
#pragma dont_inline fn_8023E5A8
int fn_8023F2C4(void)
{
  volatile int args[5];
  volatile int values[55];
  int pC = (int) (lbl_80341CC8 + 0x3E8);
  volatile int *config = (volatile int *) lbl_804987E0;
  volatile int *input = (volatile int *) lbl_802FA2D0;
  int config0;
  int config1;
  int config2;
  int config3;
  int config4;
  int arg0;
  int arg1;
  int arg2;
  int arg3;
  int arg4;
  values[0] = (int) (&lbl_8055B860);
  values[3] = -2;
  values[7] = (int) fn_8023F9E8;
  values[6] = 6;
  values[4] = 0xD;
  values[1] = 6;
  values[5] = (int) (&lbl_8055B860);
  values[2] = 0;
  values[11] = 3;
  values[8] = -1;
  values[9] = 0x1B;
  values[10] = (int) (&lbl_8055BCA0);
  values[12] = (int) (lbl_80341CC8 + 0x3F4);
  values[13] = 4;
  values[16] = 3;
  values[15] = (int) (&lbl_8055BCD8);
  values[14] = 0;
  values[17] = (int) (lbl_80341CC8 + 0x40C);
  values[18] = 4;
  values[19] = 0;
  values[21] = 3;
  values[20] = (int) (&lbl_8055BCE0);
  values[22] = (int) (lbl_80341CC8 + 0x428);
  values[23] = 4;
  values[24] = 0;
  values[26] = 3;
  values[25] = (int) (&lbl_8055BCE8);
  values[27] = (int) (lbl_80341CC8 + 0x238);
  values[28] = 4;
  values[29] = 0;
  values[31] = 3;
  values[30] = (int) (&lbl_8055BCF0);
  values[32] = (int) (&lbl_8055BCB8);
  values[33] = 4;
  values[34] = 0;
  values[36] = 3;
  values[35] = (int) (&lbl_8055BCF8);
  values[37] = (int) (&lbl_8055BCB8);
  values[38] = 4;
  values[39] = 0;
  values[41] = 3;
  config0 = (*((volatile int *) lbl_804987E0)) & 0xFFFFFFFFFFFFFFFF;
  config4 = config[4];
  arg0 = input[0];
  config1 = config[1];
  config2 = config[2];
  config3 = config[3];
  arg2 = input[2];
  arg1 = input[1];
  arg3 = input[3];
  arg4 = input[4];
  values[40] = (int) (&lbl_8055BD08);
  values[42] = (int) (&lbl_8055BD20);
  values[43] = 4;
  values[44] = 0;
  values[46] = 3;
  values[45] = (int) (&lbl_8055BD00);
  values[47] = (int) (lbl_80341CC8 + 0x3E8);
  values[48] = 4;
  values[49] = 0;
  values[50] = config0;
  values[51] = config1;
  values[52] = config2;
  values[53] = config3;
  values[54] = config4;
  args[0] = arg0;
  args[1] = arg1;
  args[2] = arg2;
  args[3] = arg3;
  args[4] = arg4;
  args[0] = (int) ((void *(*)(void *, int, int, int, int, int, int, int)) fn_8023E5A8)((void *) pC, arg4, arg3, arg2, arg1, arg0, config4, config3);
  args[1] = (int) values;
  return (((int (*)(void *, int, int, int)) runDescriptorUiFlow)((void *) args, -999, -999, 1) + 2) == 0;
}

extern unsigned char lbl_8055BD28;
#pragma scheduling on
int fn_8023F4B8(void)
{
  struct Desc
  {
    void *p0;
    int n1;
    int n2;
    int n3;
    int n4;
    void *p5;
    int n6;
    void (*callback)(void);
    int n8;
    int n9;
    void *p10;
    int n11;
    void *p12;
    int n13;
    int n14;
    void *p15;
    int n16;
    void *p17;
    int n18;
    int n19;
    void *p20;
    int n21;
    void *p22;
    int n23;
    int n24;
    void *p25;
    int n26;
    void *p27;
    int n28;
    int n29;
    void *p30;
    int n31;
    void *p32;
    int n33;
    int n34;
    void *p35;
    int n36;
    void *p37;
    int n38;
    int n39;
    void *p40;
    int n41;
    void *p42;
    int n43;
    int n44;
    void *p45;
    int n46;
    void *p47;
    int n48;
    int n49;
    int n50;
    int n51;
    int n52;
    int n53;
    int n54;
  };
  long long v52;
  struct Data
  {
    void *first;
    void *second;
    int zero[3];
    volatile struct Desc values;
  };
  struct Data data;
  register int pC = (int) (lbl_80341CC8 + 0x3E8);
  register int firstVal;
  char v51;
  int v53;
  int v54;
  data.values.callback = fn_8023F9E8;
  data.values.p0 = &lbl_8055B860;
  data.values.p5 = &lbl_8055B860;
  data.values.n8 = -1;
  data.values.n1 = 6;
  data.values.n6 = 6;
  data.values.n3 = -2;
  data.values.p25 = &lbl_8055BCE8;
  data.values.n4 = 0xD;
  data.values.n9 = 0x1B;
  data.values.p12 = (void *) (lbl_80341CC8 + 0x44c);
  data.values.p30 = &lbl_8055BCF0;
  data.values.p10 = &lbl_8055BCA0;
  data.values.p15 = &lbl_8055BCD8;
  data.values.p20 = &lbl_8055BCE0;
  data.values.p35 = &lbl_8055BCF8;
  v51 = *((int *) (lbl_804987E0 + 4));
  v52 = *((int *) (lbl_804987E0 + 8));
  v53 = *((int *) (lbl_804987E0 + 12));
  v54 = *((int *) (lbl_804987E0 + 16));
  data.values.n2 = 0;
  data.values.n11 = 3;
  data.values.n13 = 4;
  data.values.n14 = 0;
  data.values.n16 = 3;
  data.values.p17 = (void *) (lbl_80341CC8 + 0x458);
  data.values.n18 = 4;
  data.values.n19 = 0;
  data.values.n21 = 3;
  data.values.p22 = (void *) (lbl_80341CC8 + 0x478);
  data.values.n23 = 4;
  data.values.n24 = 0;
  data.values.n26 = 3;
  data.values.p27 = (void *) (lbl_80341CC8 + 0x490);
  data.values.n28 = 4;
  data.values.n29 = 0;
  data.values.n31 = 3;
  data.values.p32 = &lbl_8055BCB8;
  data.values.n33 = 4;
  data.values.n34 = 0;
  data.values.n36 = 3;
  data.values.p37 = &lbl_8055BCB8;
  data.values.n38 = 4;
  data.values.n39 = 0;
  data.values.n41 = 3;
  data.values.p40 = &lbl_8055BD08;
  data.values.p42 = &lbl_8055BD28;
  data.values.n43 = 4;
  data.values.n44 = 0;
  data.values.n46 = 3;
  data.values.p45 = &lbl_8055BD00;
  data.values.p47 = (void *) pC;
  data.values.n48 = 4;
  data.values.n49 = 0;
  firstVal = *((int *) (lbl_804987E0 + 0));
  data.values.n50 = firstVal;
  data.values.n51 = v51;
  data.values.n52 = v52;
  data.values.n53 = v53;
  data.values.n54 = v54;
  data.first = 0;
  data.second = 0;
  data.zero[0] = 0;
  data.zero[1] = 0;
  data.zero[2] = 0;
  data.first = fn_8023E5A8();
  data.second = (void *) (&data.values);
  return (((int (*)(void *, int, int, int, int, int, int, int)) runDescriptorUiFlow)((void *) (&data), -0x3E7, -0x3E7, 1, firstVal, 3, 4, 0) + 2) == 0;
}
extern unsigned char lbl_8055BD2C;
#pragma use_lmw_stmw off
extern int __cntlzw(unsigned int);
#pragma optimization off
int fn_8023F694(void) {
    int data[55];
    int args[5];

    data[0] = (int)&lbl_8055B860;
    data[5] = (int)&lbl_8055B860;
    data[7] = (int)&fn_8023F9E8;
    data[8] = -1;
    data[9] = 0x1B;
    data[6] = 6;
    data[3] = -2;
    data[4] = 0xD;
    data[1] = 6;
    data[25] = (int)&lbl_8055BCE8;
    data[30] = (int)&lbl_8055BCF0;
    data[10] = (int)&lbl_8055BCA0;
    data[15] = (int)&lbl_8055BCD8;
    data[20] = (int)&lbl_8055BCE0;
    data[2] = 0;
    data[35] = (int)&lbl_8055BCF8;
    data[12] = (int)(lbl_80341CC8 + 0x4A4);
    data[11] = 3;
    data[13] = 4;
    data[14] = 0;
    data[16] = 3;
    data[17] = (int)(lbl_80341CC8 + 0x4B8);
    data[18] = 4;
    data[23] = 4;
    data[19] = 0;
    data[21] = 3;
    data[22] = (int)(lbl_80341CC8 + 0x4E0);
    data[24] = 0;
    data[26] = 3;
    data[27] = (int)(lbl_80341CC8 + 0x500);
    data[28] = 4;
    data[29] = 0;
    data[31] = 3;
    data[32] = (int)&lbl_8055BCB8;
    data[33] = 4;
    data[34] = 0;
    data[36] = 3;
    data[37] = (int)&lbl_8055BCB8;
    data[38] = 4;
    data[39] = 0;
    data[41] = 3;
    data[40] = (int)&lbl_8055BD08;
    data[42] = (int)&lbl_8055BD2C;
    data[43] = 4;
    data[44] = 0;
    data[46] = 3;
    data[45] = (int)&lbl_8055BD00;
    data[47] = (int)(lbl_80341CC8 + 0x3E8);
    data[48] = 4;
    data[49] = 0;
    data[50] = lbl_804987E0[0];
    data[51] = lbl_804987E0[1];
    data[52] = lbl_804987E0[2];
    data[53] = lbl_804987E0[3];
    data[54] = lbl_804987E0[4];

    args[0] = 0;
    args[1] = 0;
    args[2] = 0;
    args[3] = 0;
    args[4] = 0;
    args[0] = (int)((int (*)(int, int, int, int, int, int, int, int))fn_8023E5A8)(
        lbl_804987E0[3], lbl_804987E0[2], lbl_804987E0[1],
        (int)lbl_804987E0, lbl_804987E0[0], 3, 4, 0);
    args[1] = (int)data;
    return (runDescriptorUiFlow(args, -999, -999, 1) + 2) == 0;
}

void fn_8023F870(void) {
    /* Intentionally empty no-op callback; occupies a UI menu entry's function-pointer slot when no action is needed. */
}

/* Intentionally empty no-op callback; occupies a UI menu entry's function-pointer slot when no action is needed. */
void fn_8023F874(void) {}

#pragma cplusplus on
extern "C" int updateTimedAction(void) {
    /* One frame of the timed action startTimedAction set up: run the tick
     * callback, and once gTimedActionStartMs has passed ask the target object
     * whether it is complete (slot 2) or to step itself (slot 3). After the
     * object reports completion, report the action finished (1) once
     * gTimedActionEndMs passes; return 0 while it is still running. */
    class TimedActionTarget {
    public:
        virtual void reset();
        virtual void begin();
        virtual int isComplete();
        virtual void step();
    };
    int timeMs;
    if (gTickCallback != 0) ((void (*)(void))gTickCallback)();
    timeMs = KERNEL_GetTimeMs();
    if (gTimedActionComplete == 0) {
        if (timeMs > gTimedActionStartMs) {
            if (((TimedActionTarget *)gTimedActionTarget)->isComplete() != 0)
                gTimedActionComplete = 1;
            else
                ((TimedActionTarget *)gTimedActionTarget)->step();
        }
    } else {
        if (timeMs > gTimedActionEndMs) return 1;
    }
    return 0;
}
#pragma cplusplus off
/* If NAND is busy/unavailable, sets -2 and returns 1; otherwise returns 0. */
/* NAND busy check: store -2 in *outStatus and return 1 when the NAND availability check reports busy/unavailable, else return 0. */ int checkNandBusy(int *outStatus) {
    if (fn_802E8D84() != 0) {
        *outStatus = -2;
        return 1;
    }
    return 0;
}

/* Calls optional hook, tracks NAND availability, and returns whether NAND became unavailable (-2 result). */
/* Runs the optional tick callback, then tracks NAND state: when the device is idle it records that and returns 0, and if it turns busy after having been idle it stores -2 in outStatus and returns 1. */ int updateNandBusyState(int *outStatus) {
    if (gTickCallback != 0) ((void (*)(void))gTickCallback)();
    if (fn_802E8D84() == 0) {
        gNandWasIdle = 1;
        return 0;
    }
    if (gNandWasIdle != 0 && fn_802E8D84() != 0) {
        *outStatus = -2;
        return 1;
    }
    return 0;
}

extern unsigned char lbl_80342238[];
extern unsigned char lbl_80342248[];
extern void showConfirmBox(void *, void *, int);
#pragma scheduling invalid_target
/* Opens the "Are you sure?" confirmation dialog for the "Don't Ever Save" option. */
void fn_8023F9E8(void) {
    void *choiceLabel = lbl_80342238;
    void *prompt = lbl_80342248;
    showConfirmBox(choiceLabel, prompt, 0);
}
#pragma scheduling on
extern s32 gTimedActionEndMs;
extern s32 gTimedActionStartMs;
extern u8 gTimedActionComplete;
extern s32 gTickCallback;
extern u8 gNandWasIdle;
extern void *gTimedActionTarget;
extern s32 fn_802E8D84(void);
