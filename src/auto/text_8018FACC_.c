// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern unsigned char sBodyPartShutdownRecord;
extern unsigned char gBodyPartDefs[];
extern float kHoodHingeAngle, kDecklidHingeAngle, kBodyPartAnglePlus70, kBodyPartAngleMinus70;
void initBodyPartJoints(void) {
    /* Initialize state sBodyPartShutdownRecord and set four angle limits in table gBodyPartDefs
       (offsets 0x0C/0x4C/0x210/0x250: -40deg, +40deg, +70deg, -70deg in radians). */
    fn_8000D838(&sBodyPartShutdownRecord);
    *(float *)(gBodyPartDefs + 0xC) = kHoodHingeAngle;
    *(float *)(gBodyPartDefs + 0x4C) = kDecklidHingeAngle;
    *(float *)(gBodyPartDefs + 0x210) = kBodyPartAnglePlus70;
    *(float *)(gBodyPartDefs + 0x250) = kBodyPartAngleMinus70;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8018FACC_0)(void) = initBodyPartJoints;
#pragma force_active reset
