// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern unsigned char sBodyPartShutdownRecord;
extern unsigned char gBodyPartDefs[];
extern float kHoodHingeAngle, kDecklidHingeAngle, kBodyPartAnglePlus70, kBodyPartAngleMinus70;
void initBodyPartJoints(void) {
    /* Static constructor for the body-part module: chain its shutdown record onto the
       global static-destructor list, then set the hood (-40 deg) and decklid (+40 deg)
       hinge limits plus the ±70 deg travel limits of two further body parts. */
#define registerStaticDtorRecord fn_8000D838  /* tag the record 0x31 and push it on gStaticDtorListHead */
    registerStaticDtorRecord(&sBodyPartShutdownRecord);
    *(float *)(gBodyPartDefs + 0xC) = kHoodHingeAngle;
    *(float *)(gBodyPartDefs + 0x4C) = kDecklidHingeAngle;
    *(float *)(gBodyPartDefs + 0x210) = kBodyPartAnglePlus70;
    *(float *)(gBodyPartDefs + 0x250) = kBodyPartAngleMinus70;
#undef registerStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8018FACC_0)(void) = initBodyPartJoints;
#pragma force_active reset
