// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#define M2C_FIELD(expr, type, offset) (*(type)((unsigned char *)(expr) + (offset)))

typedef struct { float x, y, z; } Vec3;

#include <math.h>
extern float PSVECDotProduct(const Vec3 *, const Vec3 *);
extern void PSVECNormalize(const Vec3 *, Vec3 *);
extern float GetPlayerSpeed(int);
extern void *GetCarSnapshot(int);
extern void drawTruckLightBillboard(const Vec3 *, const Vec3 *, const Vec3 *, unsigned int, int, float, float);
extern const unsigned short billboardTexAttrs[];
extern void DrawList_SubmitTriangles(void *, int, void *, int);
extern void *DrawList_getCurrentMatrix(void);
extern float DrawList_squaredDistanceToCamera(void *);
extern void DrawList_ResetAndBeginMode2(int);
extern void DrawList_RestoreNormalMode(void);
extern char truckLightQueue[];
extern float uvWholeStep, uvHalfStep, lightCullBudget, minLightDotThreshold, lightFadeScale;
extern char propLightTypeName[];
extern char propColorName[8], propRadName[4], propWidthName[8], propHeightName[4];
extern float minLightExtent, floatNegOne, float255;
extern int queryCarEffectItemValue(int, int, int *);
extern int sceneObjectMatchesName(int, int);
extern void *getSceneObjectByName(int, int);
int getTrackCount(void);
int releaseTextureRef(int);
extern int truckLightsTextureRef;
extern int truckGlowTextureRef;
#pragma scheduling off
/* Trivial constructor registered for the RotationAxis object pool (see
 * text_80294918_.c): the pooled type needs no initialization, so this does
 * nothing. */ void noopRotationAxisPoolCtor(void) {

}

#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma use_lmw_stmw off
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/** Resets the light count of every truck in the truck light queue, registers the
 * truck-effect textures (lights.tex and glowz.tex), and when the weather is wet
 * queues headlights, taillights and eight accent lights onto each truck. */
void initTruckLights(void)
{
  extern int getNoteTrack(int);
  extern int RegisterTextureByName(void *, int);
  extern void *getWeatherState();
  extern void boundedSprintf(char *, int, const char *, ...);
  extern void addTruckLightByName(void *truck, int effectEntry, const char *lightName, Vec3 color, int unusedLightType, Vec3 pos, float size);
  char *truckBlock = truckLightQueue;  /* one 0x184-byte block per truck, light count at +0x180 */
  int truckIndex;

  /* Empty every truck's light queue before this frame's lights are queued. */
  for (truckIndex = 0; truckIndex < getTrackCount(); truckIndex++)
  {
    *((int *)(truckBlock + 0x180)) = 0;
    truckBlock += 0x184;
  }

  truckLightsTextureRef = RegisterTextureByName("lights.tex", 0);
  truckGlowTextureRef = RegisterTextureByName("glowz.tex", 0);
  /* The lamps are only queued in the wet: a rain flag at +4 of the weather block, or the
     alternate weather id 1. */
  if ((*((unsigned char *)getWeatherState() + 4) != 0) || (*((int *)getWeatherState()) == 1))
  {
      int trackIndex;
      int effectEntry;
      int effectKey;
      char *truck = truckLightQueue;
      const char *accentNameFormat;
      /* Queue the lamps of every truck: white headlights, red taillights and eight white
         accent lights, each offset from the truck's origin. */
      for (trackIndex = 0; trackIndex < getTrackCount(); trackIndex++)
      {
        char lightName[64];
        Vec3 headColor;
        Vec3 tailColor;
        Vec3 accentColor;
        Vec3 headPos;
        Vec3 tailPos;
        Vec3 accentPos;
        int accentIndex;

        headColor.x = 1.0f;
        headColor.y = 1.0f;
        headColor.z = 1.0f;
        tailColor.x = 1.0f;
        tailColor.y = 0.0f;
        tailColor.z = 0.0f;
        accentColor.x = 1.0f;
        accentColor.y = 1.0f;
        accentColor.z = 1.0f;
        headPos.x = 0.0f;
        headPos.y = 0.0f;
        headPos.z = 1.0f;
        tailPos.x = 0.0f;
        tailPos.y = 0.0f;
        tailPos.z = -1.0f;
        accentPos.x = 0.0f;
        accentPos.y = 0.0f;
        accentPos.z = 1.0f;

        /* The car-effect table entry for this truck; the light sizes below (0.35 for the
           headlights, 0.15 otherwise) are only fallbacks, replaced by the "rad" property
           when the entry owns a scene object of that name. */
        effectEntry = getNoteTrack(trackIndex);
        effectKey = effectEntry;
        do { addTruckLightByName(truck, effectKey, "left headlight", headColor, 0, headPos, 0.35f); } while (0);
        addTruckLightByName(truck, effectKey, "right headlight", headColor, 0, headPos, 0.35f);
        addTruckLightByName(truck, effectKey, "left taillight", tailColor, 0, tailPos, 0.15f);
        addTruckLightByName(truck, effectKey, "right taillight", tailColor, 0, tailPos, 0.15f);
        accentNameFormat = "acc light %d";
        for (accentIndex = 0; accentIndex < 8; accentIndex++)
        {
          boundedSprintf(lightName, 0x40, accentNameFormat, accentIndex + 1);
          addTruckLightByName(truck, effectKey, lightName, accentColor, 0, accentPos, 0.15f);
        }

        truck += 0x184;
      }
  }
}
#pragma pop

#pragma push
#pragma scheduling 603
/* Releases the cached truck effect textures (lights and glow) and invalidates their
 * handles, then walks the track list (the per-track cleanup loop is a no-op). */
void shutdownTruckEffectTextures(void) {
    int i;
    releaseTextureRef(truckLightsTextureRef);
    releaseTextureRef(truckGlowTextureRef);
    truckLightsTextureRef = -1;
    i = 0;
    truckGlowTextureRef = -1;
    while (i < getTrackCount()) {
        i++;
    }
}
#pragma pop
/* Empty truck-effects init hook called from resetAllEffectSystems; the truck-effects
   setup it stands in for runs in initTruckLights. */
void noopTruckEffectsInitHook(void) {
}

/* No-op subsystem-init hook called from the secondary startup sequence
 * (startupGameSubsystems). */ void noopSubsystemInitHook(void) {

}

void drawTruckLights(void);
/* Per-mode update thunk: always runs the truck-effects update pass in
    * drawTruckLights, regardless of the mode its caller (drawPlayerEffects) selects. */ void updateTruckEffectsModeThunk(void) { drawTruckLights(); }

#pragma push
#pragma scheduling 603
#pragma processor 750
void drawTruckLightBillboard(const Vec3 *arg0, const Vec3 *arg1, const Vec3 *arg2, unsigned int arg3, int arg4, float farg0, float farg1)
{
  unsigned short sp8[6];
  float sp18[4][6];
  float t30;
  float t4;
  float t3;
  float t11;
  float t10;
  float t7;
  float t27;
  float t28;
  float t4_2;
  float t5;
  float t6;
  float t13;
  float t12;
  float t11_2;
  float t29;
  float f0;
  float t2;
  float t7_2;
  float s31;
  float t5_2;
  float t8;
  float u0;
  float t9;
  float __repair_u0_1;
  float u1;
  float v0;
  float v1;
  float s00;
  float s01;
  float s02;
  float s10;
  float s11;
  float s12;
  float s20;
  float s21;
  float s22;
  float t3_2;
  float s30;
  float s32;
  t30 = -farg0;
  t4 = arg1->x;
  if (1)
  {
    t3 = arg1->y;
    t11 = arg1->z;
    t10 = (*arg0).x;
    t9 = arg0->y;
    t4_2 = arg0->z;
    t27 = t10 + (t4 * t30);
    t28 = t9 + (t3 * t30);
    t13 = t10 + (t4 * farg0);
    t3_2 = t4_2 + (t11 * t30);
    t7 = arg2->x;
    t5 = arg2->y;
    t6 = arg2->z;
    t12 = t9 + (t3 * farg0);
    t11_2 = t4_2 + (t11 * farg0);
  }
  t29 = t7 * farg1;
  f0 = -farg1;
  t8 = t5 * farg1;
  t2 = t6 * farg1;
  t7_2 = t7 * f0;
  t5_2 = t5 * f0;
  s00 = t27 + t29;
  s01 = t8 + t28;
  s02 = t2 + t3_2;
  s10 = t13 + t29;
  s11 = t12 + t8;
  s12 = t11_2 + t2;
  s20 = t27 + t7_2;
  s21 = t5_2 + t28;
  s30 = t13 + t7_2;
  s31 = t12 + t5_2;
  s32 = (t6 * f0) + t11_2;
  s22 = t3_2 + (t6 * f0);
  sp8[1] = billboardTexAttrs[1];
  sp8[0] = billboardTexAttrs[0];
  sp8[2] = billboardTexAttrs[2];
  sp8[3] = billboardTexAttrs[3];
  sp8[4] = billboardTexAttrs[4];
  sp8[5] = billboardTexAttrs[5];
  sp18[0][0] = s00;
  sp18[0][1] = s01;
  sp18[0][2] = s02;
  sp18[1][0] = s10;
  sp18[1][1] = s11;
  sp18[1][2] = s12;
  sp18[2][0] = s20;
  sp18[2][1] = s21;
  sp18[2][2] = s22;
  sp18[3][0] = s30;
  sp18[3][1] = s31;
  sp18[3][2] = s32;
  *((unsigned int *) (&sp18[3][3])) = arg3;
  *((unsigned int *) (&sp18[2][3])) = arg3;
  *((unsigned int *) (&sp18[1][3])) = arg3 & 0xFFFF;
  *((unsigned int *) (&sp18[0][3])) = arg3;
  if (((arg4 - 1) + 1) >= ((0 - 1) + 1))
  {
    u0 = ((float) (arg4 % 2)) * uvHalfStep;
    u1 = uvHalfStep + u0;
    v0 = (float) (arg4 / 2);
    v1 = uvWholeStep + v0;
    sp18[2][4] = u0;
    sp18[0][4] = u0;
    sp18[3][4] = u1;
    sp18[1][4] = u1;
    sp18[1][5] = v0;
    sp18[0][5] = v0;
    sp18[3][5] = v1;
    sp18[2][5] = v1;
  }
  else
  {
    __repair_u0_1 = minLightExtent;
    u1 = uvWholeStep;
    v0 = minLightExtent;
    v1 = uvWholeStep;
    sp18[2][4] = __repair_u0_1;
    sp18[0][4] = __repair_u0_1;
    sp18[3][4] = u1;
    sp18[1][4] = u1;
    sp18[1][5] = v0;
    sp18[0][5] = v0;
    sp18[3][5] = v1;
    sp18[2][5] = v1;
  }
  DrawList_SubmitTriangles(sp18, 4, sp8, 6);
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void drawTruckLights(void)
{
      Vec3 sp8;
    Vec3 sp14;
    Vec3 sp20;
    Vec3 sp2C;
    Vec3 sp38;
    Vec3 sp44;
    Vec3 sp50;
    Vec3 sp5C;
    Vec3 sp68;
    Vec3 sp74;
    Vec3 sp80;
    Vec3 sp8C;
    Vec3 sp98;
    Vec3 spA4;
    Vec3 spB0;
    Vec3 spBC;
    Vec3 spC8;
    Vec3 spD4;
    Vec3 *ptr_sp74;
    Vec3 *ptr_sp14;
    Vec3 *ptr_sp68;
    Vec3 *ptr_sp20;
    Vec3 *ptr_sp80;
    Vec3 *ptr_sp2C;
    Vec3 *ptr_sp8C;
    Vec3 *ptr_sp38;
    Vec3 *ptr_sp98;
    Vec3 *ptr_spA4;
    Vec3 *ptr_spBC;
  int spF0;
  unsigned char *var_r14;
  unsigned char *var_r17;
  unsigned char *var_r18;
  unsigned char *var_r21;
  float temp_f31;
  float temp_f30;
  float temp_f29;
  float temp_f28;
  float temp_f27;
  float temp_f26;
  float temp_f25;
  float temp_f31_2;
  float temp_f30_2;
  float temp_f29_2;
  float temp_f28_2;
  float temp_f26_3;
  float temp_f0;
  float temp_f0_2;
  float temp_f0_3;
  float temp_f0_4;
  float temp_f0_5;
  float temp_f1;
  float temp_f1_2;
  float temp_f1_3;
  float temp_f1_4;
  float temp_f1_5;
  float temp_f26_2;
  float temp_f2;
  float temp_f2_2;
  float temp_f2_3;
  float temp_f2_4;
  float temp_f3;
  float temp_f3_2;
  float temp_f3_3;
  float temp_f3_4;
  float temp_f3_5;
  float temp_f4;
  float temp_f4_2;
  float temp_f5;
  float temp_f5_2;
  float temp_f6;
  float temp_f6_2;
  float temp_f6_3;
  float temp_f6_4;
  float temp_f7;
  float temp_f7_2;
  float temp_f7_3;
  float temp_f7_4;
  float var_f1;
  float var_f1_2;
  int temp_r0;
  int temp_r0_2;
  int temp_r3_4;
  int temp_r3_5;
  int var_r15;
  int var_r15_2;
  int var_r17_2;
  int var_r27;
  int var_r4;
  unsigned char temp_r0_3;
  unsigned char temp_r5;
  unsigned char temp_r7;
  void *temp_r16;
  void *temp_r16_2;
  void *temp_r3;
  void *temp_r3_2;
  void *temp_r3_3;
  void *temp_r3_6;
  void *temp_r3_7;
  temp_f27 = lightCullBudget;
  temp_r3 = DrawList_getCurrentMatrix();
      spD4 = *((Vec3 *) temp_r3);
    spC8 = *((Vec3 *) (((unsigned char *) temp_r3) + 0xC));
  DrawList_ResetAndBeginMode2(truckLightsTextureRef);
  temp_f29 = uvWholeStep;
  temp_f30 = minLightExtent;
  temp_f31 = lightFadeScale;
  var_r18 = (unsigned char *) truckLightQueue;
  temp_f25 = uvHalfStep;
  temp_f28 = minLightDotThreshold;
  ptr_sp74 = &sp74;
  ptr_sp14 = &sp14;
  ptr_sp68 = &sp68;
  ptr_sp20 = &sp20;
  ptr_sp80 = &sp80;
  ptr_sp2C = &sp2C;
  ptr_sp8C = &sp8C;
  ptr_sp38 = &sp38;
  ptr_sp98 = &sp98;
  ptr_spA4 = &spA4;
  ptr_spBC = &spBC;
  spF0 = 0;
  do
  {
    temp_r16 = GetCarSnapshot(spF0);
    temp_f26 = GetPlayerSpeed(-1);
    if ((!((DrawList_squaredDistanceToCamera(((unsigned char *) temp_r16) + 0x24) * temp_f26) > temp_f27)) && (!((*((int *) (((char *) temp_r16) + 0x68))) & 8)))
    {
      var_r15 = 0;
      if (((int) (*((int *) (((char *) var_r18) + 0x180)))) > 0)
      {
        var_r17 = var_r18;
        do
        {
          temp_r3_2 = *((void **) (((char *) var_r17) + 0));
          temp_r3_3 = ((unsigned char *) temp_r3_2) + 0x24;
          if (ptr_spBC == temp_r3_3)
          {
            temp_f6 = *((float *) (((char *) temp_r3_3) + 4));
            temp_f0 = *((float *) (((char *) temp_r3_2) + 0x24));
            temp_f7 = *((float *) (((char *) temp_r3_3) + 8));
            spBC.x = (temp_f7 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f0 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f6 * (*((float *) (((char *) temp_r16) + 0xC)))));
            spBC.y = (temp_f7 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f0 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f6 * (*((float *) (((char *) temp_r16) + 0x10)))));
            spBC.z = (temp_f7 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f0 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f6 * (*((float *) (((char *) temp_r16) + 0x14)))));
          }
          else
          {
            spBC.x = ((*((float *) (((char *) temp_r3_3) + 8))) * (*((float *) (((char *) temp_r16) + 0x18)))) + (((*((float *) (((char *) temp_r3_2) + 0x24))) * (*((float *) (((char *) temp_r16) + 0)))) + ((*((float *) (((char *) temp_r3_3) + 4))) * (*((float *) (((char *) temp_r16) + 0xC)))));
            spBC.y = ((*((float *) (((char *) temp_r3_3) + 8))) * (*((float *) (((char *) temp_r16) + 0x1C)))) + (((*((float *) (((char *) temp_r3_2) + 0x24))) * (*((float *) (((char *) temp_r16) + 4)))) + ((*((float *) (((char *) temp_r3_3) + 4))) * (*((float *) (((char *) temp_r16) + 0x10)))));
            spBC.z = ((*((float *) (((char *) temp_r3_3) + 8))) * (*((float *) (((char *) temp_r16) + 0x20)))) + (((*((float *) (((char *) temp_r3_2) + 0x24))) * (*((float *) (((char *) temp_r16) + 8)))) + ((*((float *) (((char *) temp_r3_3) + 4))) * (*((float *) (((char *) temp_r16) + 0x14)))));
          }
          temp_f3 = spBC.x + (*((float *) (((char *) temp_r16) + 0x24)));
          spBC.x = temp_f3;
          temp_f2 = spBC.y + (*((float *) (((char *) temp_r16) + 0x28)));
          spBC.y = temp_f2;
          temp_f1 = spBC.z + (*((float *) (((char *) temp_r16) + 0x2C)));
          spBC.z = temp_f1;
          spB0.x = temp_f3 - (*((float *) (((char *) temp_r3) + 0x24)));
          spB0.y = temp_f2 - (*((float *) (((char *) temp_r3) + 0x28)));
          spB0.z = temp_f1 - (*((float *) (((char *) temp_r3) + 0x2C)));
          if (PSVECDotProduct(&spB0, &spB0) > temp_f28)
          {
            PSVECNormalize(&spB0, &spB0);
            if (ptr_spA4 == ((void *) (var_r17 + 4)))
            {
              temp_f6_2 = *((float *) (((char *) var_r17) + 8));
              temp_f0_2 = *((float *) (((char *) var_r17) + 4));
              temp_f7_2 = *((float *) (((char *) var_r17) + 0xC));
              spA4.x = (temp_f7_2 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f0_2 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f6_2 * (*((float *) (((char *) temp_r16) + 0xC)))));
              spA4.y = (temp_f7_2 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f0_2 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f6_2 * (*((float *) (((char *) temp_r16) + 0x10)))));
              spA4.z = (temp_f7_2 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f0_2 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f6_2 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            else
            {
              temp_f4 = *((float *) (((char *) var_r17) + 8));
              temp_f3_2 = *((float *) (((char *) var_r17) + 4));
              temp_f5 = *((float *) (((char *) var_r17) + 0xC));
              spA4.x = (temp_f5 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f3_2 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f4 * (*((float *) (((char *) temp_r16) + 0xC)))));
              spA4.y = (temp_f5 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f3_2 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f4 * (*((float *) (((char *) temp_r16) + 0x10)))));
              spA4.z = (temp_f5 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f3_2 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f4 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            var_f1 = PSVECDotProduct(&spB0, ptr_spA4);
            if (temp_f29 < var_f1)
            {
              var_f1 = temp_f29;
            }
            if (var_f1 > temp_f30)
            {
            }
            else
            {
              var_f1 = temp_f30;
            }
            temp_f26_2 = temp_f29 - var_f1;
            sp38.x = temp_f30;
            sp38.y = temp_f30;
            sp38.z = temp_f29;
            if (ptr_sp98 == ptr_sp38)
            {
              sp98.x = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0xC)))));
              sp98.y = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x10)))));
              sp98.z = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            else
            {
              sp98.x = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0xC)))));
              sp98.y = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x10)))));
              sp98.z = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            sp2C.x = temp_f29;
            sp2C.y = temp_f30;
            sp2C.z = temp_f30;
            if (ptr_sp8C == ptr_sp2C)
            {
              sp8C.x = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0xC)))));
              sp8C.y = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x10)))));
              sp8C.z = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            else
            {
              sp8C.x = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0xC)))));
              sp8C.y = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x10)))));
              sp8C.z = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            var_r27 = 0xFF;
            temp_r3_4 = (int) (temp_f31 * ((float) fabs(PSVECDotProduct(&spB0, ptr_sp98))));
            temp_r0 = temp_r3_4 & (((int) ((-temp_r3_4) & (~temp_r3_4))) >> 0x1F);
            if (temp_r0 < 0xFF)
            {
              var_r27 = temp_r0;
            }
            var_r4 = 0xFF;
            temp_r3_5 = (int) (temp_f31 * ((float) fabs(PSVECDotProduct(&spB0, ptr_sp8C))));
            temp_r0_2 = temp_r3_5 & (((int) ((-temp_r3_5) & (~temp_r3_5))) >> 0x1F);
            if (temp_r0_2 < 0xFF)
            {
              var_r4 = temp_r0_2;
            }
            temp_r5 = *((unsigned char *) (((char *) var_r17) + 0x18));
            temp_r0_3 = *((unsigned char *) (((char *) var_r17) + 0x19));
            temp_r7 = *((unsigned char *) (((char *) var_r17) + 0x1A));
            sp20.x = temp_f29;
            sp20.y = temp_f30;
            sp20.z = temp_f30;
            if (ptr_sp20 == ptr_sp80)
            {
              sp80.x = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0xC)))));
              sp80.y = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x10)))));
              sp80.z = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            else
            {
              sp80.x = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0xC)))));
              sp80.y = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x10)))));
              sp80.z = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f29 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            sp14.x = temp_f30;
            sp14.y = temp_f30;
            sp14.z = temp_f29;
            if (ptr_sp68 == ptr_sp14)
            {
              sp68.x = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0xC)))));
              sp68.y = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x10)))));
              sp68.z = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            else
            {
              sp68.x = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0xC)))));
              sp68.y = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x10)))));
              sp68.z = (temp_f29 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f30 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            sp8.x = temp_f30;
            sp8.y = temp_f29;
            sp8.z = temp_f30;
            if (ptr_sp74 == (&sp8))
            {
              sp74.x = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f29 * (*((float *) (((char *) temp_r16) + 0xC)))));
              sp74.y = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f29 * (*((float *) (((char *) temp_r16) + 0x10)))));
              sp74.z = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f29 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            else
            {
              sp74.x = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x18)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 0)))) + (temp_f29 * (*((float *) (((char *) temp_r16) + 0xC)))));
              sp74.y = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x1C)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 4)))) + (temp_f29 * (*((float *) (((char *) temp_r16) + 0x10)))));
              sp74.z = (temp_f30 * (*((float *) (((char *) temp_r16) + 0x20)))) + ((temp_f30 * (*((float *) (((char *) temp_r16) + 8)))) + (temp_f29 * (*((float *) (((char *) temp_r16) + 0x14)))));
            }
            temp_f1_2 = *((float *) (((char *) var_r17) + 0x14));
            temp_f2_2 = temp_f26_2 * temp_f1_2;
            drawTruckLightBillboard(ptr_spBC, ptr_sp80, ptr_sp74, ((temp_r7 | (((temp_r5 << 0x10) & (~0xFF00)) | ((temp_r0_3 << 8) & 0xFF00))) & (~0xFF000000)) | (var_r27 << 0x18), *((int *) (((char *) var_r17) + 0x1C)), (temp_f1_2 + temp_f2_2) * temp_f25, ((*((float *) (((char *) var_r17) + 0x10))) + temp_f2_2) * temp_f25);
            temp_f1_3 = *((float *) (((char *) var_r17) + 0x14));
            temp_f2_3 = temp_f26_2 * temp_f1_3;
            drawTruckLightBillboard(ptr_spBC, ptr_sp68, ptr_sp74, ((temp_r7 | (((temp_r0_3 << 8) & (~0xFF0000)) | ((temp_r5 << 0x10) & 0xFF0000))) & (~0xFF000000)) | (var_r4 << 0x18), *((int *) (((char *) var_r17) + 0x1C)), (temp_f1_3 + temp_f2_3) * temp_f25, ((*((float *) (((char *) var_r17) + 0x10))) + temp_f2_3) * temp_f25);
          }
          var_r17 += 0x20;
          var_r15 += 1;
        }
        while (var_r15 < ((int) (*((int *) (((char *) var_r18) + 0x180)))));
      }
    }
    var_r18 += 0x184;
    spF0 += 1;
  }
  while (spF0 < getTrackCount());
  DrawList_RestoreNormalMode();
  DrawList_ResetAndBeginMode2(truckGlowTextureRef);
  temp_f29_2 = uvWholeStep;
  temp_f28_2 = minLightExtent;
  var_r14 = (unsigned char *) truckLightQueue;
  temp_f26_3 = uvHalfStep;
  temp_f31_2 = minLightDotThreshold;
  var_r15_2 = 0;
  do
  {
    temp_r16_2 = GetCarSnapshot(var_r15_2);
    temp_f30_2 = GetPlayerSpeed(-1);
    if ((!((DrawList_squaredDistanceToCamera(((unsigned char *) temp_r16_2) + 0x24) * temp_f30_2) > temp_f27)) && (!((*((int *) (((char *) temp_r16_2) + 0x68))) & 8)))
    {
      var_r17_2 = 0;
      if (((int) (*((int *) (((char *) var_r14) + 0x180)))) > 0)
      {
        var_r21 = var_r14;
        do
        {
          temp_r3_6 = *((void **) (((char *) var_r21) + 0));
          temp_r3_7 = ((unsigned char *) temp_r3_6) + 0x24;
          if ((&sp5C.x) == temp_r3_7)
          {
            temp_f6_3 = *((float *) (((char *) temp_r3_7) + 4));
            temp_f0_3 = *((float *) (((char *) temp_r3_6) + 0x24));
            temp_f7_3 = *((float *) (((char *) temp_r3_7) + 8));
            sp5C.x = (temp_f7_3 * (*((float *) (((char *) temp_r16_2) + 0x18)))) + ((temp_f0_3 * (*((float *) (((char *) temp_r16_2) + 0)))) + (temp_f6_3 * (*((float *) (((char *) temp_r16_2) + 0xC)))));
            sp5C.y = (temp_f7_3 * (*((float *) (((char *) temp_r16_2) + 0x1C)))) + ((temp_f0_3 * (*((float *) (((char *) temp_r16_2) + 4)))) + (temp_f6_3 * (*((float *) (((char *) temp_r16_2) + 0x10)))));
            sp5C.z = (temp_f7_3 * (*((float *) (((char *) temp_r16_2) + 0x20)))) + ((temp_f0_3 * (*((float *) (((char *) temp_r16_2) + 8)))) + (temp_f6_3 * (*((float *) (((char *) temp_r16_2) + 0x14)))));
          }
          else
          {
            sp5C.x = ((*((float *) (((char *) temp_r3_7) + 8))) * (*((float *) (((char *) temp_r16_2) + 0x18)))) + (((*((float *) (((char *) temp_r3_6) + 0x24))) * (*((float *) (((char *) temp_r16_2) + 0)))) + ((*((float *) (((char *) temp_r3_7) + 4))) * (*((float *) (((char *) temp_r16_2) + 0xC)))));
            sp5C.y = ((*((float *) (((char *) temp_r3_7) + 8))) * (*((float *) (((char *) temp_r16_2) + 0x1C)))) + (((*((float *) (((char *) temp_r3_6) + 0x24))) * (*((float *) (((char *) temp_r16_2) + 4)))) + ((*((float *) (((char *) temp_r3_7) + 4))) * (*((float *) (((char *) temp_r16_2) + 0x10)))));
            sp5C.z = ((*((float *) (((char *) temp_r3_7) + 8))) * (*((float *) (((char *) temp_r16_2) + 0x20)))) + (((*((float *) (((char *) temp_r3_6) + 0x24))) * (*((float *) (((char *) temp_r16_2) + 8)))) + ((*((float *) (((char *) temp_r3_7) + 4))) * (*((float *) (((char *) temp_r16_2) + 0x14)))));
          }
          temp_f3_3 = sp5C.x + (*((float *) (((char *) temp_r16_2) + 0x24)));
          sp5C.x = temp_f3_3;
          temp_f2_4 = sp5C.y + (*((float *) (((char *) temp_r16_2) + 0x28)));
          sp5C.y = temp_f2_4;
          temp_f1_4 = sp5C.z + (*((float *) (((char *) temp_r16_2) + 0x2C)));
          sp5C.z = temp_f1_4;
          sp50.x = temp_f3_3 - (*((float *) (((char *) temp_r3) + 0x24)));
          sp50.y = temp_f2_4 - (*((float *) (((char *) temp_r3) + 0x28)));
          sp50.z = temp_f1_4 - (*((float *) (((char *) temp_r3) + 0x2C)));
          if (PSVECDotProduct(&sp50, &sp50) > temp_f31_2)
          {
            PSVECNormalize(&sp50, &sp50);
            if ((&sp44.x) == ((void *) (var_r21 + 4)))
            {
              temp_f6_4 = *((float *) (((char *) var_r21) + 8));
              temp_f0_4 = *((float *) (((char *) var_r21) + 4));
              temp_f7_4 = *((float *) (((char *) var_r21) + 0xC));
              sp44.x = (temp_f7_4 * (*((float *) (((char *) temp_r16_2) + 0x18)))) + ((temp_f0_4 * (*((float *) (((char *) temp_r16_2) + 0)))) + (temp_f6_4 * (*((float *) (((char *) temp_r16_2) + 0xC)))));
              sp44.y = (temp_f7_4 * (*((float *) (((char *) temp_r16_2) + 0x1C)))) + ((temp_f0_4 * (*((float *) (((char *) temp_r16_2) + 4)))) + (temp_f6_4 * (*((float *) (((char *) temp_r16_2) + 0x10)))));
              sp44.z = (temp_f7_4 * (*((float *) (((char *) temp_r16_2) + 0x20)))) + ((temp_f0_4 * (*((float *) (((char *) temp_r16_2) + 8)))) + (temp_f6_4 * (*((float *) (((char *) temp_r16_2) + 0x14)))));
            }
            else
            {
              temp_f4_2 = *((float *) (((char *) var_r21) + 8));
              temp_f3_4 = *((float *) (((char *) var_r21) + 4));
              temp_f5_2 = *((float *) (((char *) var_r21) + 0xC));
              sp44.x = (temp_f5_2 * (*((float *) (((char *) temp_r16_2) + 0x18)))) + ((temp_f3_4 * (*((float *) (((char *) temp_r16_2) + 0)))) + (temp_f4_2 * (*((float *) (((char *) temp_r16_2) + 0xC)))));
              sp44.y = (temp_f5_2 * (*((float *) (((char *) temp_r16_2) + 0x1C)))) + ((temp_f3_4 * (*((float *) (((char *) temp_r16_2) + 4)))) + (temp_f4_2 * (*((float *) (((char *) temp_r16_2) + 0x10)))));
              sp44.z = (temp_f5_2 * (*((float *) (((char *) temp_r16_2) + 0x20)))) + ((temp_f3_4 * (*((float *) (((char *) temp_r16_2) + 8)))) + (temp_f4_2 * (*((float *) (((char *) temp_r16_2) + 0x14)))));
            }
            var_f1_2 = PSVECDotProduct(&sp50, &sp44);
            if (temp_f29_2 < var_f1_2)
            {
              var_f1_2 = temp_f29_2;
            }
            if (var_f1_2 > temp_f28_2)
            {
            }
            else
            {
              var_f1_2 = temp_f28_2;
            }
            temp_f0_5 = temp_f29_2 - var_f1_2;
            temp_f3_5 = *((float *) (((char *) var_r21) + 0x14));
            temp_f1_5 = *((float *) (((char *) var_r21) + 0x10));
            drawTruckLightBillboard(&sp5C, &spD4, &spC8, (*((unsigned char *) (((char *) var_r21) + 0x1A))) | (((((*((unsigned char *) (((char *) var_r21) + 0x18))) << 0x10) | 0x80000000) & (~0xFF00)) | (((*((unsigned char *) (((char *) var_r21) + 0x19))) << 8) & 0xFF00)), -1, (temp_f3_5 + (temp_f0_5 * temp_f3_5)) * temp_f26_3, (temp_f1_5 + (temp_f0_5 * temp_f1_5)) * temp_f26_3);
          }
          var_r21 += 0x20;
          var_r17_2 += 1;
        }
        while (var_r17_2 < ((int) (*((int *) (((char *) var_r14) + 0x180)))));
      }
    }
    var_r14 += 0x184;
    var_r15_2 += 1;
  }
  while (var_r15_2 < getTrackCount());
  DrawList_RestoreNormalMode();
}
#pragma push
#pragma processor gekko
#pragma optimization_level 4
#pragma scheduling invalid_target
/* AddTruckLight: appends one light to a truck's light queue -- the 0x184-byte
 * per-truck block of truckLightQueue, twelve entries followed by their count at
    * +0x180.  addTruckLightByName fills the fields in from the light's "color", "width",
 * "height" and "light_type" properties (the lights are looked up by name:
 * "left headlight", "right taillight", "acc light %d", ...), and drawTruckLights
 * walks the queue to draw each one as a billboard in the lights.tex/glowz.tex
 * page.  The colour arrives packed as RGBA and is split into its bytes. */
void addTruckLight(void *queue, int light, const float *pos, unsigned int rgba, int lightType, float width, float height) {
    /* One queued light: the light object, the point it hangs at on the truck,
       its height and width, its colour and type. */
    struct Light { void *object; float x, y, z; float height, width; unsigned char rgb[3]; int type; };
    /* A truck's lights and how many of the twelve slots are in use. */
    struct LightQueue { struct Light lights[12]; int count; };
    struct LightQueue *q = (struct LightQueue *)queue;
    float z, y, x;
    unsigned char red = rgba >> 16;
    unsigned char green = rgba >> 8;
    struct Light *entry;
    entry = &q->lights[q->count];
    entry->object = (void *)light;
    x = pos[0];
    y = pos[1];
    z = pos[2];
    entry->x = x;
    entry->y = y;
    entry->z = z;
    entry->height = height;
    entry->width = width;
    entry->rgb[0] = red;
    entry->rgb[1] = green;
    entry->rgb[2] = rgba;
    entry->type = lightType;
    q->count++;
}
#pragma push
#pragma processor 750
#pragma scheduling on
#pragma cplusplus on
/* Looks one of a truck's lights up by name and queues it.  queryCarEffectItemValue
 * resolves the light id from the car-effect table entry; if that entry owns a scene
 * object of the light's name, the light's "color", "rad", "width", "height" and
 * "light_type" properties are read off the object, otherwise the passed-in colour and
 * a uniform size are used.  The colour is packed RGBA and appended via addTruckLight. */
extern "C" void addTruckLightByName(void *truck, int effectEntry, int lightName, const Vec3 *color, int unusedLightType, float *pos, float size) {
    class Props {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual int getInt(char *name, int def);
        virtual void v7();
        virtual float getFloat(char *name, float def);
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual Vec3 getVec(char *name, Vec3 def);
    };
    Vec3 col = { color->x, color->y, color->z };
    int id;
    unsigned int packed;
    int extra;
    float base, sx, sy;
    Props *obj;
    if (queryCarEffectItemValue(effectEntry, lightName, &id)) {
        if (sceneObjectMatchesName(effectEntry, lightName)) {
            Vec3 result;
            unsigned char r, g, bl;
            int t;
            obj = (Props *)getSceneObjectByName(effectEntry, lightName);
            result = obj->getVec(propColorName, col);
            t = (int)(float255 * result.z); t = t > 0 ? t : 0; bl = (t < 255 ? t : 255);
            t = (int)(float255 * result.y); t = t > 0 ? t : 0; g = (t < 255 ? t : 255);
            t = (int)(float255 * result.x); t = t > 0 ? t : 0; r = (t < 255 ? t : 255);
            packed = bl | ((g << 8) | (0xFF000000U | (r << 16)));
            base = obj->getFloat(propRadName, size);
            sx = obj->getFloat(propWidthName, floatNegOne);
            sy = obj->getFloat(propHeightName, floatNegOne);
            if (sx <= minLightExtent || sy <= minLightExtent) { sy = base; sx = base; }
            extra = obj->getInt(propLightTypeName, 0);
        } else {
            unsigned char r, g, bl;
            int t;
            t = (int)(float255 * col.z); t = t > 0 ? t : 0; bl = (t < 255 ? t : 255);
            t = (int)(float255 * col.y); t = t > 0 ? t : 0; g = (t < 255 ? t : 255);
            t = (int)(float255 * col.x) > 0 ? (int)(float255 * col.x) : 0;
            r = (t < 255 ? t : 255);
            packed = bl | ((g << 8) | (0xFF000000U | (r << 16)));
            sx = size; sy = size; extra = 0;
        }
        addTruckLight(truck, id, pos, packed, extra, sx, sy);
    }
}
#pragma pop

#pragma scheduling on

