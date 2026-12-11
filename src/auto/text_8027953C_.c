// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern float gFloatOneForTuning;
extern float gFloatZeroForTuning;
#pragma push
#pragma scheduling invalid_target
/* Initialize the default vehicle "Drvr" record: clear the 0x64-byte block, set the
 * leading enabled byte, then fill its 24 tuning floats with 0.0/1.0 defaults. */
/* Fill a driver's vehicle-tuning record (enabled byte + 24 floats) with factory defaults. */ void initDefaultVehicleTuning(void *tuning) {
    float one, zero;
    memset(tuning, 0, 0x64);
    one = gFloatOneForTuning;
    zero = gFloatZeroForTuning;
    *(unsigned char *)tuning = 1;
    ((float *)tuning)[1] = zero;
    ((float *)tuning)[2] = one;
    ((float *)tuning)[3] = zero;
    ((float *)tuning)[4] = one;
    ((float *)tuning)[5] = one;
    ((float *)tuning)[6] = one;
    ((float *)tuning)[7] = one;
    ((float *)tuning)[8] = one;
    ((float *)tuning)[9] = one;
    ((float *)tuning)[10] = one;
    ((float *)tuning)[11] = one;
    ((float *)tuning)[12] = one;
    ((float *)tuning)[13] = one;
    ((float *)tuning)[14] = one;
    ((float *)tuning)[15] = zero;
    ((float *)tuning)[16] = zero;
    ((float *)tuning)[17] = zero;
    ((float *)tuning)[18] = zero;
    ((float *)tuning)[19] = one;
    ((float *)tuning)[20] = one;
    ((float *)tuning)[21] = one;
    ((float *)tuning)[22] = one;
    ((float *)tuning)[23] = one;
    ((float *)tuning)[24] = one;
}
#pragma scheduling on
#pragma pop
