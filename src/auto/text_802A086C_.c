// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, void *, unsigned int, unsigned int);
extern void __register_global_object(void *, void *, void *);
struct TrackEffectBuffer {
    unsigned char *data;
    int length;
    int capacity;
    unsigned char inlineBuffer[0x100];
};
unsigned char gTrackEffectTable[0x4B00] = {0};
static int sTrackEffectDtorLink[3] = {0};
static struct TrackEffectBuffer sTrackEffectBuffer = {0};
extern void resetAndFreeGlobalObject(void);
extern void noopTrackEffectTableReset(void);
__declspec(section ".sdata") extern int sTrackEffectInitDtorRecord;
#pragma push
#pragma pool_data on
#pragma scheduling 603
#pragma opt_propagation off
#pragma opt_common_subs off
void initTrackEffectGlobals(void) {
    fn_8000D838(&sTrackEffectInitDtorRecord);
    fn_8002F53C(gTrackEffectTable, &noopTrackEffectTableReset, 0, 0x78, 0x40);
    sTrackEffectBuffer.data = sTrackEffectBuffer.inlineBuffer;
    sTrackEffectBuffer.capacity = 0x100;
    sTrackEffectBuffer.length = 0;
    __register_global_object(&sTrackEffectBuffer, &resetAndFreeGlobalObject, sTrackEffectDtorLink);
}
#pragma pop
