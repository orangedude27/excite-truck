// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#define registerStaticDtor fn_8000D838 /* tag the record 0x31 and chain it onto the global static-dtor list head */
#define __construct_array fn_8002F53C /* MSL runtime (see include/rvl_sdk/Runtime/NMWException.h): construct `count` elements of `elemSize` bytes at `base`, calling initFn for each element */

extern void registerStaticDtor(void *);
extern void __construct_array(void *, void *, void *, unsigned int, unsigned int);
extern void __register_global_object(void *, void *, void *);
/* Growable byte buffer: pointer to the active storage, current length and capacity,
   plus inline storage used until the buffer has to grow. Its first three words are
   also the object header that resetAndFreeGlobalObject clears at shutdown. */
struct TrackEffectBuffer {
    unsigned char *data;
    int length;
    int capacity;
    unsigned char inlineBuffer[0x100];
};
unsigned char gTrackEffectTable[0x4B00] = {0}; /* 0x160 records of 0x78 bytes */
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
/* .ctors initializer for the track-effect module: chains this unit's static-dtor record,
   constructs the first 0x40 of the 0x160 gTrackEffectTable records (0x78 bytes each; the
   per-entry reset hook is a no-op), points sTrackEffectBuffer at its own inline 0x100-byte
   storage, and registers that buffer as a global object so shutdown resets and frees it. */
void initTrackEffectGlobals(void) {
    registerStaticDtor(&sTrackEffectInitDtorRecord);
    __construct_array(gTrackEffectTable, &noopTrackEffectTableReset, 0, 0x78, 0x40);
    sTrackEffectBuffer.data = sTrackEffectBuffer.inlineBuffer;
    sTrackEffectBuffer.capacity = 0x100;
    sTrackEffectBuffer.length = 0;
    __register_global_object(&sTrackEffectBuffer, &resetAndFreeGlobalObject, sTrackEffectDtorLink);
}
#pragma pop

/* .ctors entry: run initTrackEffectGlobals at startup. */
__declspec(section ".ctors") void (* const _ctor_fn_802A086C_0)(void) = initTrackEffectGlobals;
