// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void*);
extern void fn_8002F53C(void*, void*, int, int, int);
extern unsigned char vehicleWorkElemCtor[];
extern int vehicleWorkBuf[4];
extern int vehicleWorkDtorNode;
extern int vehicleWorkState;
#pragma scheduling invalid_target
void initVehicleWorkPool(void) {
    /* Initialize the object pool at vehicleWorkBuf (0x100 entries of 0x10 bytes,
       constructed by vehicleWorkElemCtor) and its lock/state globals vehicleWorkDtorNode/
       vehicleWorkState. */
    fn_8000D838(&vehicleWorkDtorNode);
    vehicleWorkState = 0xFFFF0000;
    fn_8002F53C(vehicleWorkBuf, vehicleWorkElemCtor, 0, 0x10, 0x100);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801BF1C4_0)(void) = initVehicleWorkPool;
#pragma force_active reset
