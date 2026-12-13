// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <macros.h>

void initWeatherParticleStatics(void);
DECL_SECTION(".ctors") funcptr_t D_802ED528 = initWeatherParticleStatics;

extern unsigned char gWeatherParticleDtorRecord;
extern unsigned char particleEffectEntryPool[];
extern void unusedParticleEntryCtor(void);
extern void fn_8000D838(void *);
extern double mslLog2(double);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern float particleLog2Ten, particleLog2Two;
extern double lbl_805648E0, lbl_805648E8;
#pragma scheduling invalid_target
void initWeatherParticleStatics(void) {
    /* Initialize module state, cache converted float constants, and register the callback table. */
    fn_8000D838(&gWeatherParticleDtorRecord);
    particleLog2Ten = (float) mslLog2(lbl_805648E0);
    particleLog2Two = (float) mslLog2(lbl_805648E8);
    fn_8002F53C(particleEffectEntryPool, unusedParticleEntryCtor, 0, 0xC4, 8);
}
#pragma scheduling on
