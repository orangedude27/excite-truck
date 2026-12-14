// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void*);
extern void fn_8002F53C(void*, void*, int, int, int);
extern unsigned char vehicleWorkElemCtor[];
extern int vehicleWorkBuf[4];
extern int vehicleWorkDtorNode;
extern int vehicleWorkState;
#pragma scheduling invalid_target
/* Static ctor (.ctors): registers a static-dtor node for the vehicle work pool,
 * sets its state word to 0xFFFF0000, and builds the static 256-element x 16-byte
 * array (the scratch area carPostUpdate uses as workBuf) with the runtime array
 * builder and an empty element ctor. */
void initVehicleWorkPool(void) {
    fn_8000D838(&vehicleWorkDtorNode);
    vehicleWorkState = 0xFFFF0000;
    fn_8002F53C(vehicleWorkBuf, vehicleWorkElemCtor, 0, 0x10, 0x100);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801BF1C4_0)(void) = initVehicleWorkPool;
#pragma force_active reset
