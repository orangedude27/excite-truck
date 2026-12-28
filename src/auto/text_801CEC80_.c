// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int gDamageCarInfo;
int freeNewArrayBlock(int);
int operatorNewArray(int, const void *);
void resetDamageCarInfoTable(void);
extern const char sDamageCarTableName[];
#pragma scheduling invalid_target
/* Allocate the dmg_car_info table (eight 0x30-byte records) and reset it to inactive. */ void initDamageCarInfoTable(void) {
    /* Allocate the "dmg_car_info" table (eight 0x30-byte records) and reset it to the inactive state. */
    gDamageCarInfo = operatorNewArray(0x180, sDamageCarTableName);
    resetDamageCarInfoTable();
}
#pragma scheduling on
/* Free the dmg_car_info table and clear the global pointer. */ void freeDamageCarInfoTable(void) {
    /* Free the "dmg_car_info" table and clear the global pointer. */
    freeNewArrayBlock(gDamageCarInfo);
    gDamageCarInfo = 0;
}

/* Reset the eight "dmg_car_info" records to the inactive state.  Each record is 0x30 bytes and
 * holds four 0xC-byte slots {int carId; float t4; float t8}: carId becomes -1, the floats 0.0f. */
/* Reset the eight 0x30-byte dmg_car_info records to inactive: each of the four 0xC-byte slots gets carId -1 and 0.0f floats. */ void resetDamageCarInfoTable(void) {
    extern float sDamageCarZero;
    register float zeroValue = sDamageCarZero;
    register char *entryPtr;
    register int entryOffset = 0;
    register int inactiveId = -1;
    register int entryIndex;
    for (entryIndex = 0; entryIndex < 8; entryIndex++) {
        entryPtr = (char *)gDamageCarInfo;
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
/* Update the damage-car info table: for each of the eight records' four slots, advance
 * the elapsed time, deactivate slots that expired, and decay the offset of slots that
 * are past the decay start. */
void updateDamageCarInfoTable(void)
{
  extern int gDamageCarInfo;
  extern float sDamageCarZero;
  extern float sDamageCarElapsedStep;
  extern float sDamageCarMaxElapsed;
  extern float sDamageCarDecayStart;
  extern float sDamageCarDecayStep;
  struct FW
  {
    float v;
  };
  register struct FW minOffset;
  register struct FW decayRate;
  register float decayStart;
  register float maxElapsed;
  register float elapsedStep;
  register char *slotPtr;
  register int entryIndex;
  register int slotIndex;
  elapsedStep = sDamageCarElapsedStep;
  maxElapsed = sDamageCarMaxElapsed;
  {
    register float t = sDamageCarDecayStep;
    minOffset.v = sDamageCarZero;
    decayRate.v = t;
  }
  decayStart = sDamageCarDecayStart;
  for (entryIndex = 0; entryIndex < 8; entryIndex++)
  {
    slotPtr = ((char *) gDamageCarInfo) + (entryIndex * 0x30);
    for (slotIndex = 0; slotIndex < 4; slotIndex++)
    {
      if ((*((int *) slotPtr)) >= 0)
      {
        register float elapsed = (*((float *) (slotPtr + 4))) + elapsedStep;
        *((float *) (slotPtr + 4)) = elapsed;
        if (((double) elapsed) > maxElapsed)
        {
          *((int *) slotPtr) = -1;
        }
        else
          if ((*((float *) (slotPtr + 4))) > decayStart)
        {
          register float offset = (0, (*((float *) (slotPtr + 8))) - decayRate.v);
          if (minOffset.v > offset)
          {
            offset = minOffset.v;
          }
          *((float *) (slotPtr + 8)) = offset;
        }
      }
      slotPtr += 0xc;
    }

  }

}
#pragma pop
extern float sDamageCarZero;
extern void *getRegisteredObject(void);
extern void refreshDamageCarSlots(void *);
extern void *getRegisteredObject();
extern void refreshDamageCarSlots();
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Populates each manager record's four damage-car slots (+0x74, stride 0x18) from the
 * dmg_car_info table entry named at record+0x60, resolving active car ids through
 * getRegisteredObject, then refreshes the slots. */
void populateDamageCarSlots(void *manager) {
    register float zeroValue;
    register char *record;
    register int zeroInt;
    register char *srcSlot;
    register char *dstSlot;
    register int recordIndex;
    register int slotIndex;
    zeroValue = sDamageCarZero;
    record = (char *)manager + 4;
    recordIndex = 0;
    zeroInt = 0;
    goto outer_check;
outer_body:
    dstSlot = record + 0x74;
    slotIndex = 0;
    srcSlot = (char *)gDamageCarInfo + *(int *)(record + 0x60) * 0x30;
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
            *(float *)(dstSlot + 8) = zeroValue;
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
