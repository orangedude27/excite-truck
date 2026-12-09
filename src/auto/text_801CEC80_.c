// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int lbl_8055E890;
int fn_80128670(int);
int operatorNewArray(int, const void *);
void resetDamageCarInfoTable(void);
extern const char lbl_80338050[];
#pragma scheduling invalid_target
void fn_801CEC80(void) {
#define gDamageCarInfo lbl_8055E890
#define kDamageCarInfoTag lbl_80338050
    /* Allocate the "dmg_car_info" table (eight 0x30-byte records) and reset it to the inactive state. */
    gDamageCarInfo = operatorNewArray(0x180, kDamageCarInfoTag);
    resetDamageCarInfoTable();
#undef kDamageCarInfoTag
#undef gDamageCarInfo
}
#pragma scheduling on
void fn_801CECB4(void) {
#define gDamageCarInfo lbl_8055E890
    /* Free the "dmg_car_info" table and clear the global pointer. */
    fn_80128670(gDamageCarInfo);
    gDamageCarInfo = 0;
#undef gDamageCarInfo
}

/* Reset 8 entries of 0x30 bytes (4 sub-slots of 0xC: id, f4, f8) in lbl_8055E890 to inactive/default values. */
void resetDamageCarInfoTable(void) {
    extern int lbl_8055E890;
    extern float lbl_80562A20;
    register float zeroValue = lbl_80562A20;
    register char *entryPtr;
    register int entryOffset = 0;
    register int inactiveId = -1;
    register int entryIndex;
    for (entryIndex = 0; entryIndex < 8; entryIndex++) {
        entryPtr = (char *)lbl_8055E890;
        entryPtr += entryOffset;
        *(int *)entryPtr = inactiveId;
        entryOffset += 0x30;
        *(float *)(entryPtr + 8) = zeroValue;
        *(float *)(entryPtr + 4) = zeroValue;
        *(int *)(entryPtr + 0xC) = inactiveId;
        *(float *)(entryPtr + 0x14) = zeroValue;
        *(float *)(entryPtr + 0x10) = zeroValue;
        *(int *)(entryPtr + 0x18) = inactiveId;
        *(float *)(entryPtr + 0x20) = zeroValue;
        *(float *)(entryPtr + 0x1C) = zeroValue;
        *(int *)(entryPtr + 0x24) = inactiveId;
        *(float *)(entryPtr + 0x2C) = zeroValue;
        *(float *)(entryPtr + 0x28) = zeroValue;
    }
}

#pragma push
#pragma scheduling 603
void fn_801CEDDC(void)
{
  extern int lbl_8055E890;
  extern float lbl_80562A20;
  extern float lbl_80562A24;
  extern float lbl_80562A28;
  extern float lbl_80562A2C;
  extern float lbl_80562A30;
  struct FW
  {
    float v;
  };
  register struct FW minw;
  register struct FW decayw;
  register float threshold;
  register float max;
  register float step;
  register char *p;
  register int i;
  register int j;
  step = lbl_80562A24;
  max = lbl_80562A28;
  minw.v = lbl_80562A20;
  decayw.v = lbl_80562A30;
  threshold = lbl_80562A2C;
  for (i = 0; i < 8; i++)
  {
    p = ((char *) lbl_8055E890) + (i * 0x30);
    for (j = 0; j < 4; j++)
    {
      if ((*((int *) p)) >= 0)
      {
        register float v = (*((float *) (p + 4))) + step;
        *((float *) (p + 4)) = v;
        if (((double) v) > max)
        {
          *((int *) p) = -1;
        }
        else
          if ((*((float *) (p + 4))) > threshold)
        {
          register float speed = (0, (*((float *) (p + 8))) - decayw.v);
          if (minw.v > speed)
          {
            speed = minw.v;
          }
          *((float *) (p + 8)) = speed;
        }
      }
      p += 0xc;
    }

  }

}
#pragma pop
extern float lbl_80562A20;
extern void *getRegisteredObject(void);
extern void refreshDamageCarSlots(void *);
extern void *getRegisteredObject();
extern void refreshDamageCarSlots();
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Populate the 4 damage-car slots (+0x74, stride 0x18) of each 0xE0-byte record in manager
 * from the dmg_car_info table (lbl_8055E890) and the referenced car object (getRegisteredObject),
 * then invoke refreshDamageCarSlots. */
void fn_801CEEC8(void *manager) {
    register float zeroFloat;
    register char *record;
    register int zeroInt;
    register char *srcSlot;
    register char *dstSlot;
    register int recordIndex;
    register int slotIndex;
    zeroFloat = lbl_80562A20;
    record = (char *)manager + 4;
    recordIndex = 0;
    zeroInt = 0;
    goto outer_check;
outer_body:
    dstSlot = record + 0x74;
    slotIndex = 0;
    srcSlot = (char *)lbl_8055E890 + *(int *)(record + 0x60) * 0x30;
    do {
        register int carOrObj;
        carOrObj = *(int *)srcSlot;
        *(int *)dstSlot = carOrObj;
        *(float *)(dstSlot + 4) = *(float *)(srcSlot + 4);
        *(float *)(dstSlot + 0x10) = *(float *)(srcSlot + 8);
        if (carOrObj >= 0) {
            carOrObj = (int)getRegisteredObject(carOrObj);
            *(float *)(dstSlot + 8) = *(float *)((char *)carOrObj + 0x2690);
            *(float *)(dstSlot + 0xc) = *(float *)((char *)carOrObj + 0x2694);
            *(int *)(dstSlot + 0x14) = *(int *)((char *)carOrObj + 0x268c);
        } else {
            *(float *)(dstSlot + 8) = zeroFloat;
            *(int *)(dstSlot + 0x14) = zeroInt;
        }
        slotIndex++;
        srcSlot += 0xc;
        dstSlot += 0x18;
    } while (slotIndex < 4);
    record += 0xe0;
    recordIndex++;
outer_check:
    if (recordIndex < *(int *)((char *)manager + 0x394))
        goto outer_body;
    refreshDamageCarSlots(manager);
}
#pragma pop
