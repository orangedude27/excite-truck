// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int fn_8000D838(void *);
extern int sSpectrumStateNode;
extern int sSpectrumFixedMask;
extern float sSpectrumBinScale;
extern int sSpectrumBinCount;
extern float sSpectrumWidth;
extern float sOneOverSpectrumBins;
extern float sSpectrumMaxSpread;
extern float sSpectrumBinTotal;
void initSpectrumEffectState(void) {
    /* .ctors constructor: register the module's static-destructor node, set the
     * fixed-point mask, and precompute the spectrum bin scale (18 * 1/64) and
     * bin count ((int)(64 * (3.289/18)) + 1) from configuration floats. */
    fn_8000D838(&sSpectrumStateNode);
    sSpectrumFixedMask = 0xFFFF0000;
    sSpectrumBinScale = sSpectrumWidth * sOneOverSpectrumBins;
    sSpectrumBinCount = (int)(sSpectrumBinTotal * (sSpectrumMaxSpread / sSpectrumWidth)) + 1;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801606BC_0)(void) = initSpectrumEffectState;
#pragma force_active reset
