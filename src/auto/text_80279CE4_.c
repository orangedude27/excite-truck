#include "types.h"
extern const f32 lbl_8056411C;
extern const f32 lbl_80564198;
extern const f32 lbl_8056419C;
extern const f32 lbl_805641A0;
extern const f32 lbl_805641A4;
extern const f32 lbl_805641A8;
extern const f32 lbl_805641AC;
extern const f32 lbl_805641B0;
extern const f32 lbl_805641B4;
extern const f32 lbl_805641B8;
extern const f32 lbl_805641BC;
extern const f32 lbl_805641C0;
extern const f32 lbl_805641C4;
extern const f32 lbl_805641C8;
extern const f32 lbl_805641CC;
extern const f32 lbl_805641D0;
extern const f32 lbl_805641D4;
extern const f32 lbl_805641D8;
extern const f32 lbl_805641DC;
extern const f32 lbl_805641E0;
extern const f32 lbl_805641E4;
extern const f32 lbl_805641E8;
__declspec(section ".sdata") extern const char lbl_8055C6E8[];
__declspec(section ".sdata") extern const char lbl_8055C6F0[];
__declspec(section ".sdata") extern const char lbl_8055C6F8[];
__declspec(section ".sdata") extern const char lbl_8055C6FC[];
__declspec(section ".sdata") extern const char lbl_8055C700[];
__declspec(section ".sdata") extern const char lbl_8055C704[];
__declspec(section ".sdata") extern const char lbl_8055C70C[];
__declspec(section ".sdata") extern const char lbl_8055C714[];
__declspec(section ".sdata") extern const char lbl_8055C718[];
__declspec(section ".sdata") extern const char lbl_8055C720[];
__declspec(section ".sdata") extern const char lbl_8055C728[];
__declspec(section ".sdata") extern const char lbl_8055C730[];
__declspec(section ".sdata") extern const char lbl_8055C738[];
__declspec(section ".sdata") extern const char lbl_8055C740[];
__declspec(section ".sdata") extern const char lbl_8055C748[];
__declspec(section ".sdata") extern const char lbl_8055C750[];
extern char lbl_80347848[];
typedef struct Vec3_80279F58 { f32 x, y, z; } Vec3_80279F58;
#pragma cplusplus on
struct Res_80279F58 {
    virtual const char *getName();
    virtual int slot3(const char *, f32, f32, f32, f32, f32);
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual int getInt(const char *);
    virtual void slot8();
    virtual f32 getFloat(const char *);
    virtual f32 getFloatDefault(const char *, f32);
    virtual void slot11();
    virtual u8 getByte(const char *, s32);
    virtual Vec3_80279F58 getVec(const char *);
};
struct File_80279F58 {
    virtual Res_80279F58 *getRes(const char *);
    virtual void slot1();
    virtual void slot2();
};
#pragma cplusplus reset


extern unsigned char sCarSetupTweakTable[];
extern void *memset(void *, int, unsigned int);
extern int getValueFile(const char *);
extern void releaseValueFile(void *);
extern void fn_80279F58(void *, void *);
extern void Abend_Panic(const char *, const char *);
extern int sprintf(char *, const char *, ...);
extern const char carPhysicsPathFormat[];
extern const char carSetupMissingMsg[];
extern const float lbl_80564120;
/* Clear the 32-entry race-event name/data table (sCarSetupTweakTable, 0x44 bytes per entry). */
void fn_80279CE4(void) {
    #pragma scheduling invalid_target
    unsigned char *entry = sCarSetupTweakTable;
    int index = 0;
    do {
        memset(entry, 0, 0x44);
        index++;
        entry += 0x44;
    } while (index < 0x20);
}

/* No-op first-stage alarm handler: the alarm callback fn_80279488 forwards its
 * result to fn_802793AC; both stages are empty in this build. */
void fn_80279D3C(void) {
}

extern float lbl_80564108,lbl_8056410C,lbl_80564110,lbl_80564114,lbl_80564118,lbl_80564124,lbl_80564128,lbl_8056412C,lbl_80564130,lbl_80564134,lbl_80564138,lbl_8056413C,lbl_80564140,lbl_80564144,lbl_80564148,lbl_8056414C,lbl_80564150,lbl_80564154,lbl_80564158,lbl_8056415C,lbl_80564160,lbl_80564164,lbl_80564168,lbl_8056416C,lbl_80564170,lbl_80564174,lbl_80564178,lbl_8056417C,lbl_80564180,lbl_80564184,lbl_80564188,lbl_8056418C,lbl_80564190,lbl_80564194;
#pragma push
#pragma processor 750
void fn_80279D40(void *arg0, int arg1)
{
  float *f = (float *) arg0;
  int *w = (int *) arg0;
  float c10;
  float c08;
  float c60;
  float c5C;
  float c1C;
  float c18;
  float c14;
  float c0C;
  float c58;
  float c54;
  float c50;
  float c4C;
  float c48;
  float c44;
  float c40;
  float c3C;
  float c38;
  float c34;
  float c30;
  float c2C;
  float c28;
  float c24;
  float c20;
  float c64;
  float c70;
  float c88;
  float c78;
  float c68;
  float c84;
  float c7C;
  float c74;
  float c80;
  float c6C;
  float c8C;
  float c94;
  float c90;
  memset(arg0, 0, 0x138);
  c20 = lbl_80564120;
  c10 = lbl_80564110;
  c0C = lbl_8056410C;
  c14 = lbl_80564114;
  c38 = lbl_80564138;
  c08 = lbl_80564108;
  c24 = lbl_80564124;
  c18 = lbl_80564118;
  c1C = lbl_8056411C;
  c44 = lbl_80564144;
  c28 = lbl_80564128;
  c2C = lbl_8056412C;
  c30 = lbl_80564130;
  c34 = lbl_80564134;
  c3C = lbl_8056413C;
  c40 = lbl_80564140;
  c50 = lbl_80564150;
  c48 = lbl_80564148;
  c4C = lbl_8056414C;
  c58 = lbl_80564158;
  c54 = lbl_80564154;
  c60 = lbl_80564160;
  c5C = lbl_8056415C;
  f[0] = c08; c64 = lbl_80564164;
  f[3] = c10; c70 = lbl_80564170;
  f[6] = c18; c74 = lbl_80564174;
  f[7] = c1C; c78 = lbl_80564178;
  f[24] = c60; c84 = lbl_80564184;
  f[1] = c0C; c88 = lbl_80564188;
  f[2] = c0C; c7C = lbl_8056417C;
  f[4] = c14; c68 = lbl_80564168;
  f[5] = c14; c80 = lbl_80564180;
  f[11] = c20; f[12] = c24; w[13] = 4; f[14] = c28; f[15] = c2C; f[16] = c30; f[17] = c34;
  f[8] = c38; f[9] = c38; f[10] = c3C;
  f[30] = c40; f[31] = c44; f[20] = c48; f[21] = c4C; f[22] = c50; f[23] = c54; f[25] = c58; f[26] = c5C;
  f[27] = c20; f[28] = c20; f[29] = c20;
  f[32] = c64; f[33] = c68; c68 = lbl_80564168;
  f[34] = c70; f[35] = c74; f[36] = c78; f[37] = c7C; f[39] = c80; f[40] = c84; f[38] = c88;
  f[41] = c64; f[42] = c68; f[43] = c70; f[44] = c74; f[45] = c78; f[46] = c7C; f[48] = c80; f[49] = c84; f[47] = c88; f[50] = c64;
  c68 = lbl_8056416C;
  f[51] = c68; f[52] = c70; f[53] = c74; f[54] = c78; f[55] = c7C; f[57] = c80; f[58] = c84; f[56] = c88; f[59] = c64;
  c68 = lbl_8056416C;
  f[60] = c68; c8C = lbl_8056418C;
  f[61] = c70; c90 = lbl_80564190;
  f[62] = c74; c94 = lbl_80564194;
  f[63] = c78; f[64] = c7C; f[66] = c80; f[67] = c84; f[65] = c88;
  c20 = *((float *) (&lbl_80564120));
  f[68] = c20; f[69] = c20; f[70] = c20;
  f[71] = c8C; f[72] = c90; f[73] = c20; f[74] = c94;
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
void fn_80279F58(void *arg0, void *arg1)
{
  float *f = (float *)arg0;
  int *w = (int *)arg0;
  Vec3_80279F58 tmpVec;
  char name[24];
  char *base = lbl_80347848;
  float *dest;
  File_80279F58 *file = (File_80279F58 *) arg1;
  Res_80279F58 *res;
  int i;
  int useAlt;
  Res_80279F58 *res2;
  Res_80279F58 *res3;
  f32 v;
  f32 v2;
  f32 t;
  f32 d;
  register f32 c;
  register f32 b;
  register f32 a;
  register f32 v31;
  fn_80279D40(arg0, (int) arg1);
  res = file->getRes(lbl_8055C6E8);
  f[0] = lbl_80564198 * res->getFloat(lbl_8055C6F0);
  f[1] = lbl_8056419C * (lbl_8056419C * (lbl_80564198 * res->getFloat(lbl_8055C6F8)));
  f[2] = lbl_8056419C * (lbl_8056419C * (lbl_80564198 * res->getFloat(lbl_8055C6FC)));
  f[3] = lbl_8056419C * (lbl_8056419C * (lbl_80564198 * res->getFloat(lbl_8055C700)));
  f[6] = lbl_805641A0 * res->getFloat(lbl_80347848);
  f[4] = lbl_805641A0 * res->getFloat(lbl_8055C704);
  {
    f32 tmp5 = lbl_805641A0 * res->getFloat(lbl_8055C70C);
    f[7] = lbl_8056411C;
    f[5] = tmp5;
  }
  f[9] = lbl_805641A0 * res->getFloat(base + 0xC);
  f[8] = lbl_805641A0 * res->getFloatDefault(base + 0x18, lbl_805641A4);
  f[10] = lbl_805641AC * res->getFloatDefault(base + 0x2C, lbl_805641A8);
  res2 = file->getRes(base + 0x38);
  f[11] = res2->getFloat(base + 0x48);
  w[13] = res2->getInt(base + 0x58);
  dest = f;
  for (useAlt = 0; useAlt < w[13]; useAlt++)
  {
    sprintf(name, lbl_8055C714, useAlt + 1);
    dest[14] = res2->getFloat(name);
    dest++;
  }

  res3 = file->getRes(base + 0x64);
  v = lbl_805641B0 * res3->getFloat(base + 0x74);
  f[20] = lbl_8056419C * v;
  f[22] = res3->getFloat(base + 0x80);
  f[21] = lbl_805641B4 * res3->getFloat(base + 0x8C);
  f[23] = res3->getFloat(base + 0x98);
  v = lbl_805641B0 * res3->getFloat(lbl_8055C718);
  f[24] = lbl_8056419C * v;
  f[26] = res3->getFloat(base + 0xA4);
  f[25] = res3->getFloat(lbl_8055C720);
  f[27] = res3->getFloatDefault(base + 0xB0, lbl_80564120);
  f[28] = res3->getFloatDefault(base + 0xC0, lbl_80564120);
  f[29] = res3->getFloatDefault(base + 0xD4, lbl_80564120);
  v2 = res->getFloatDefault(lbl_8055C728, lbl_805641B8);
  v2 = (lbl_805641BC < v2) ? (lbl_805641BC) : (v2);
  v2 = (v2 > lbl_805641C0) ? (v2) : (lbl_805641C0);
  f[68] = lbl_805641C4 * v2;
  f[69] = lbl_805641C8 * res->getFloatDefault(lbl_8055C730, lbl_80564120);
  f[70] = res->getFloatDefault(base + 0xE4, lbl_80564120);
  f[72] = f[72] * res->getFloatDefault(base + 0xF0, lbl_80564120);
  v = lbl_805641B0 * res->getFloatDefault(lbl_8055C738, lbl_805641CC);
  f[30] = v / lbl_805641A0;
  v = lbl_805641B0 * res->getFloatDefault(lbl_8055C740, lbl_805641D0);
  f[31] = v / lbl_805641A0;
  v = res->getFloatDefault(base + 0x100, lbl_805641D4);
  v31 = lbl_805641A0 * v;
  f32 negZ = -f[8];
  f32 negY = -(f[7] - lbl_8056411C);
  f[75] = lbl_805641D8;
  f[76] = negZ;
  f[77] = negY * f[6];
  if (res->slot3(base + 0x10C, v, f[6], negY, lbl_805641A0, negZ) != 0)
  {
    tmpVec = res->getVec(base + 0x10C);
    f[75] += tmpVec.x * lbl_805641A0;
    f[76] += tmpVec.y * lbl_805641A0;
    f[77] += tmpVec.z * lbl_805641A0;
  }
  file->getRes(lbl_8055C748);
  ((File_80279F58 *) arg1)->getRes(lbl_8055C750);
  dest = f + 32;
  for (i = 0; i < 4; i++)
  {
    useAlt = ((i != 0) && (i != 1)) ? 0 : 1;
    a = res->getFloatDefault(base + 0x11C, lbl_80564120);
    b = res->getFloatDefault(base + 0x12C, a);
    c = res->getFloatDefault(base + 0x13C, b);
    t = res->getFloatDefault(base + 0x148, b);
    const char *dName = base + 0x168;
    if (useAlt)
    {
      dName = base + 0x158;
    }
    d = res->getFloatDefault(dName, t);
    dest[6] = lbl_805641C8;
    dest[1] = dest[1] * a;
    dest[2] = dest[2] * c;
    dest[3] = dest[3] * d;
    dest[0] = v31;
    dest[4] = lbl_805641A0 * res->getFloatDefault(base + 0x178, lbl_805641DC);
    dest[5] = (lbl_805641B0 * res->getFloatDefault(base + 0x188, lbl_805641D8)) / lbl_805641A0;
    dest += 9;
  }

  f[73] = res->getFloatDefault(base + 0x198, lbl_805641E0);
  f[74] = lbl_805641E8 * res->getFloatDefault(base + 0x1B4, lbl_805641E4);
}
#pragma pop

#pragma scheduling invalid_target
/* Load a car's physics.val resource by name and initialize the car setup with it. */
void loadCarPhysics(void *carSetup, const char *carName) {
    char path[0x100];
    void *physics;

    sprintf(path, carPhysicsPathFormat, carName);
    physics = (void *)getValueFile(path);
    if (physics == 0) {
        ((void (*)(const char *, ...))Abend_Panic)(carSetupMissingMsg, path);
    }
    fn_80279F58(carSetup, physics);
    releaseValueFile(physics);
}

extern int strcmp(const char *, const char *);
extern const char sCarSetupOutOfTweaksMsg[];
extern void setMatrix3ToIdentity(float *);
#pragma scheduling invalid_target
/* Find a car-setup tweak by name in the 32-entry sCarSetupTweakTable and return
 * its 3x3 matrix; a new name claims the first empty slot with its matrix set to
 * the identity.  Panics "carsetup: out of tweaks!" if the table is full. */
char *getCarSetupTweakMatrix(char *tweakName) {
    char *slot;
    char *src;
    int i;
    char c;
    int remaining;
    char *dst;

    src = tweakName;
    slot = (char *)sCarSetupTweakTable;
    i = 0;
    /* Search the fixed 32-entry name table for an existing match; if found,
       return the pointer to its associated data (entry + 0x20). */
    while (i < 0x20) {
        if (strcmp(slot, src) == 0) {
            return slot + 0x20;
        }
        i++;
        slot += 0x44;
    }

    /* Otherwise claim the first empty slot, copy the name (up to 0x20 bytes),
       initialize its data, and return it; log and fail if the table is full. */
    slot = (char *)sCarSetupTweakTable;
    for (i = 0; i < 0x20; i++) {
        if (*slot == 0) {
            dst = slot;
            remaining = 0x20;
            goto copy_start;
        dec:
            if (--remaining <= 0) {
                dst[-1] = 0;
                goto done;
            }
        copy_start:
            c = *src++;
            *dst++ = c;
            if (c != 0) {
                goto dec;
            }
        done:
            setMatrix3ToIdentity((float *)(slot + 0x20));
            return slot + 0x20;
        }
        slot += 0x44;
    }
    ((void (*)(const char *, ...))Abend_Panic)(sCarSetupOutOfTweaksMsg);
    return 0;
}
#pragma scheduling on

/* Initialize a 3x3 matrix (nine floats) to all 1.0. */
void setMatrix3ToIdentity(float *matrix) {
    float one = lbl_80564120;
    matrix[0] = one;
    matrix[1] = one;
    matrix[2] = one;
    matrix[3] = one;
    matrix[4] = one;
    matrix[5] = one;
    matrix[6] = one;
    matrix[7] = one;
    matrix[8] = one;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void fn_8027A8B4(float *arg0, const float *arg1) {
    float pF8, pD4, pF4, pF0, pD0, pAC, pCC, pB0, pA8, p8C, p88, p84;
    float p114, p30, p50, p54, p8, p4, p0, p110;

    p0 = arg0[0] * arg1[0];
    p4 = arg1[1] * arg0[1];
    p8 = arg0[2] * arg1[1];
    p50 = arg0[0x50/4] * arg1[2];
    p54 = arg0[0x54/4] * arg1[2];
    p30 = arg0[0x30/4] * arg1[3];
    p114 = arg0[0x114/4] * arg1[8];
    p110 = arg0[0x110/4] * arg1[7];
    pAC = arg0[0xAC/4] * arg1[4];
    pA8 = arg0[0xA8/4] * arg1[6];
    p84 = arg0[0x84/4] * arg1[6];
    pCC = arg0[0xCC/4] * arg1[6];
    p88 = arg0[0x88/4] * arg1[4];
    pD0 = arg0[0xD0/4] * arg1[4];
    pF0 = arg0[0xF0/4] * arg1[6];
    pF4 = arg0[0xF4/4] * arg1[4];
    p8C = arg0[0x8C/4] * arg1[5];
    pB0 = arg0[0xB0/4] * arg1[5];
    pD4 = arg0[0xD4/4] * arg1[5];
    pF8 = arg0[0xF8/4] * arg1[5];
    arg0[3] = (arg0[3] * arg1[1]);
    arg0[2] = p8;
    arg0[0] = p0;
    arg0[1] = p4;
    arg0[0x50/4] = p50;
    arg0[0x54/4] = p54;
    arg0[0x30/4] = p30;
    arg0[0x110/4] = p110;
    arg0[0x114/4] = p114;
    arg0[0x84/4] = p84;
    arg0[0x88/4] = p88;
    arg0[0x8C/4] = p8C;
    arg0[0xA8/4] = pA8;
    arg0[0xAC/4] = pAC;
    arg0[0xB0/4] = pB0;
    arg0[0xCC/4] = pCC;
    arg0[0xD0/4] = pD0;
    arg0[0xD4/4] = pD4;
    arg0[0xF0/4] = pF0;
    arg0[0xF4/4] = pF4;
    arg0[0xF8/4] = pF8;
}
#pragma scheduling on
#pragma pop
