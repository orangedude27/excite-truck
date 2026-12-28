// Code of main that had no source file yet: decomp.wtf gave it this one.
extern "C" const char sWsdTrackCpp[];
extern "C" const char sPtrNotNullMsg[];
extern "C" void clampChannelFrameCounter(void *, int);
extern "C" int Parse__Q46nw4hbm3snd6detail8WsdTrackFPCQ56nw4hbm3snd6detail8WsdTrack11WsdCallbackUlb(void *, const void *, unsigned long, bool);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
extern "C" void Release__Q46nw4hbm3snd6detail7ChannelFv(void *);
extern "C" const char sRemoteIndexBoundsMsg[];
extern "C" const char sChannelHCpp[];
extern "C" const char sRemoteIndexBoundsMsg2[];
extern "C" const char sChannelHCpp2[];
extern "C" const char sRemoteIndexBoundsMsg3[];
extern "C" const char sChannelHCpp3[];
extern "C" float lbl_8056112C, sConstFloat63, sConstFloatOne64th, sConstFloat127;
// WsdPlayer-like interface: only the virtual slots UpdateChannel calls (first slot at 0x8).
struct WsdPlayerIface {
    virtual void s08(); virtual void s0C(); virtual void s10(); virtual void s14(); virtual void s18();
    virtual void s1C(); virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2C();
    virtual void s30(); virtual void s34(); virtual void s38(); virtual void s3C(); virtual void s40();
    virtual float m44(); virtual float m48(); virtual float m4C(); virtual float m50(); virtual float m54();
    virtual float m58(); virtual float m5C(); virtual void s60(); virtual void s64(); virtual void s68();
    virtual void s6C(); virtual void s70(); virtual void s74(); virtual void s78();
    virtual int m7C(); virtual float m80(); virtual float m84(); virtual float m88(int);
    virtual float m8C(int); virtual float m90(int); virtual float m94(int);
};
extern "C" const char sUtCharStrmReaderCpp[];
struct CharStrmReaderMsgs {
    char file[0x18];
    char msgThis[0x38];
    char msgStrm[0xAC];
    char msgAlign[0x50];
};
extern "C" const char sUtBinaryFileFormatCpp[];
extern "C" void Warning__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
// split_file divides it into the game's real files (file_status shows its range).

extern int fn_80128668(void);
extern "C" void Pause__Q46nw4hbm3snd6detail7AxVoiceFb(int, unsigned char);
extern int ReleaseAllChannel__Q46nw4hbm3snd6detail8WsdTrackFi_801016C0(int);
extern "C" void ReleaseAllChannel__Q46nw4hbm3snd6detail8WsdTrackFi_801016C0(void *, int);
extern "C" int clearChannelCallback(void *);
extern "C" const char sUtCharWriterCpp[];
extern "C" const char sInvalidPtrMsg[];
extern "C" unsigned char sCharWriterTexCache[];
// Panic strings of the second nw4hbm "ut" library copy (built from ut_CharWriter.cpp).
#define UT_CHARWRITER_CPP sUtCharWriterCpp /* "ut_CharWriter.cpp" */
#define UT_PTR_ERROR_MSG sInvalidPtrMsg  /* "NW4HBM:Pointer Error\nthis(=%p) is not valid pointer." */
// NW4HBM_ASSERT_VALID_PTR(this) as expanded in CharWriter.cpp: nw4hbm::db::Panic unless
// the pointer lies in one of the Wii's mapped windows (MEM1, MEM2, IO, ...).
#define CW_CHECK_THIS(self, line) \
    { \
        unsigned int cw_addr = (unsigned int)(self); \
        int cw_r4 = 1, cw_r5 = 1, cw_r6 = 1, cw_r7 = 1, cw_r8 = 1, cw_r9 = 1; \
        unsigned int cw_top = cw_addr & 0xFF000000U; \
        if (cw_top != 0x80000000U && (cw_addr & 0xFF800000U) != 0x81000000U) cw_r9 = 0; \
        if (cw_r9 == 0 && (cw_addr & 0xF8000000U) != 0x90000000U) cw_r8 = 0; \
        if (cw_r8 == 0 && cw_top != 0xC0000000U) cw_r7 = 0; \
        if (cw_r7 == 0 && (cw_addr & 0xFF800000U) != 0xC1000000U) cw_r6 = 0; \
        if (cw_r6 == 0 && (cw_addr & 0xF8000000U) != 0xD0000000U) cw_r5 = 0; \
        if (cw_r5 == 0 && (cw_addr & 0xFFFFC000U) != 0xE0000000U) cw_r4 = 0; \
        if (cw_r4 == 0) Panic__Q26nw4hbm2dbFPCciPCce(UT_CHARWRITER_CPP, line, UT_PTR_ERROR_MSG, self); \
    }
// nw4hbm::ut::CharWriter's drawing cursor -- where the next glyph is printed.  This copy
// of the library keeps it at +0x2C X, +0x30 Y, +0x34 Z (its other copy in this unit,
// e.g. SetCursorX__Q36nw4hbm2ut10CharWriterFf_801062CC, starts one word later).
struct CharWriterCursor {
    unsigned char pad[0x2C];
    float x, y, z;
};
// ...and the same cursor in the unit's other copy of the class, one word later.
struct CharWriterCursor2 {
    unsigned char pad[0x30];
    float x, y, z;
};
// Fixed-width text fields of this copy of nw4hbm::ut::CharWriter: +0x43 (IsWidthFixed)
// says whether every glyph advances by the width at +0x44 -- Print() centers the glyph
// inside it -- instead of by the glyph's own width.  The constructor clears the flag and
// puts 0.0f in the width.
struct CharWriterFixedWidth {
    unsigned char pad[0x43];
    unsigned char widthFixed;
    float fixedWidth;
};
extern "C" void __register_global_object(void *, void *, void *);
extern "C" void deleteCppObjectElement(void);
extern "C" unsigned char lbl_8055DE90;
extern "C" unsigned char sFogColorR, sFogColorG, sFogColorB, sFogColorA;
extern "C" float sConstFloatZero;
extern "C" unsigned char sFogColorRegKey[];
extern "C" void SetupGXWithColorMapping__Q36nw4hbm2ut10CharWriterFQ36nw4hbm2ut5ColorQ36nw4hbm2ut5Color(unsigned int, unsigned int);
extern "C" void GXSetFog(int, void *, unsigned char, unsigned char, float, float, float, float);
extern "C" void GXSetTevSwapModeTable(int, int, int, int, int);
extern "C" void GXSetZTexture(int, int, int);
extern "C" void GXSetNumChans(int);
extern "C" void GXSetChanCtrl(int, int, int, int, int, int, int);
extern "C" void GXSetNumTexGens(int);
extern "C" void GXSetTexCoordGen2(int, int, int, int, int, int);
extern "C" void GXSetNumIndStages(int);
extern "C" void GXSetBlendMode(int, int, int, int);
extern "C" void GXSetNumTevStages(int);
extern "C" void GXSetTevDirect(int);
extern "C" void GXSetTevSwapMode(int, int, int);
extern "C" void GXSetTevOrder(int, int, int, int);
extern "C" void GXSetTevColor(int, void *, int, int, int);
extern "C" void GXSetTevColorIn(int, int, int, int, int);
extern "C" void GXSetTevAlphaIn(int, int, int, int, int);
extern "C" void GXSetTevColorOp(int, int, int, int, int, int);
extern "C" void GXSetTevAlphaOp(int, int, int, int, int, int);
extern "C" void GXSetVtxAttrFmt(int, int, int, int, int);
extern "C" void GXClearVtxDesc(void);
extern "C" void GXSetVtxDesc(int, int);
extern "C" void GXSetTevOp(int, int);
typedef int s32;
struct Color4 { unsigned char r, g, b, a; };
#pragma cplusplus on
struct FontForWidth { virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); };
struct SetupGXFontType { virtual int f0(); virtual int f1(); virtual int f2(); virtual int f3(); virtual int f4(); virtual int f5(); virtual int f6(); virtual int f7(); virtual int f8(); virtual int f9(); virtual int GetType(); };
namespace nw4hbm { namespace ut { struct Color { unsigned char r, g, b, a; }; struct Glyph; struct PrintFont { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void GetGlyph(void*, unsigned short); }; class CharWriter { public: CharWriter(); enum GradationMode { GRADATION_SOLID, GRADATION_VERTICAL, GRADATION_HORIZONTAL }; void PrintGlyph(float, float, float, const Glyph&); void SetTextColor(Color); void SetTextColor(Color, Color); float Print(unsigned short); void SetGradationMode(GradationMode); void SetFontSize(float, float); void SetupGX(); }; }}
#pragma cplusplus reset
namespace nw4hbm { namespace snd { namespace detail {
class Channel { public: enum ChannelCallbackStatus { Status }; };
class WsdTrack { public: struct WsdCallback { virtual int f0() const; virtual int GetWave(void *, void *, void *, int, int, int, unsigned long) const; }; static void ChannelCallbackFunc(Channel *, Channel::ChannelCallbackStatus, unsigned long); void Close(); int ParseNextTick(const WsdCallback *, unsigned long, bool); int Parse(const WsdCallback *, unsigned long, bool); };
}}}
extern int wsdPlayerNoopOverride(int);
extern int InvalidateData__Q46nw4hbm3snd6detail9WsdPlayerFPCvPCv(int);
extern int deleteObjectIfDeleting25(int);
extern int initSoundParamBlock(void *, int, int, int);
extern float sConstFloatOne;
extern "C" void *__dt__Q46nw4hbm2ut6detail12LinkListImplFv(void *, unsigned int);
extern "C" void *fn_80128668(void *);

extern int initSoundParamBlock(void *, void *, int, int, int);
#pragma scheduling on
extern void initSoundParamBlock(void *);

#pragma scheduling on

void nw4hbm::snd::detail::WsdTrack::Close() {
    /* nw4hbm::snd::detail::WsdTrack::Close: release all channels (-1), then walk the
     * linked list at +0x30 (next at +0xE4) clearing each node via clearChannelCallback and clear the head. */
    void *var_r31;
    ReleaseAllChannel__Q46nw4hbm3snd6detail8WsdTrackFi_801016C0(this, -1);
    var_r31 = *(void **)((char *)this + 0x30);
    goto check;
loop:
    clearChannelCallback(var_r31);
    var_r31 = *(void **)((char *)var_r31 + 0xE4);
check:
    if (var_r31 != 0) goto loop;
    *(void **)((char *)this + 0x30) = 0;
}

#pragma use_lmw_stmw off
#pragma scheduling on
int nw4hbm::snd::detail::WsdTrack::ParseNextTick(const WsdCallback *callback, unsigned long parseArg, bool parseFlag) {
    /* Advance a WSD track one tick: assert the owning player is set, walk the
       active-channel list decrementing each channel's remaining note time (+0xD4),
       advancing its frame counter via clampChannelFrameCounter and releasing it when the time
       runs out; then parse the next track event.  Return -1 if the channel count
       (+8) disagrees with an empty active list (+0x30). */
    int player = *(int *)((char *)this + 0x2C);
    void *channel;
    if (player == 0) {
        Panic__Q26nw4hbm2dbFPCciPCce(sWsdTrackCpp, 0x6F, sPtrNotNullMsg);
    }
    channel = *(void **)((char *)this + 0x30);
    goto check;
loop:
    if (*(int *)((char *)channel + 0xD4) > 0) {
        *(int *)((char *)channel + 0xD4) -= 1;
        if (*(unsigned char *)((char *)channel + 0x3C) == 0) {
            clampChannelFrameCounter(channel, 1);
        }
        if (*(int *)((char *)channel + 0xD4) == 0) {
            Release__Q46nw4hbm3snd6detail7ChannelFv(channel);
        }
    }
    channel = *(void **)((char *)channel + 0xE4);
check:
    if (channel != 0) goto loop;
    if (*(int *)((char *)this + 8) != 0 && *(void **)((char *)this + 0x30) == 0) {
        return -1;
    }
    return Parse__Q46nw4hbm3snd6detail8WsdTrackFPCQ56nw4hbm3snd6detail8WsdTrack11WsdCallbackUlb(this, callback, parseArg, parseFlag);
}
#pragma scheduling reset
#pragma use_lmw_stmw on
extern "C" void UpdateChannel__Q46nw4hbm3snd6detail8WsdTrackFv(void *);
extern "C" int OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(int);
extern "C" void *GetInstance__Q46nw4hbm3snd6detail9AxManagerFv(void);
extern "C" void UnlockUpdateVoicePriority__Q46nw4hbm3snd6detail9AxManagerFv(void *);
extern "C" void LockUpdateVoicePriority__Q46nw4hbm3snd6detail9AxManagerFv(void *);
extern "C" void SetRelease__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *, int);
extern "C" void Release__Q46nw4hbm3snd6detail7ChannelFv(void *);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
#pragma use_lmw_stmw off
extern "C" const char sReleaseBoundsMsg[];
#pragma use_lmw_stmw off

#pragma processor gekko

extern "C" void *AllocChannel__Q46nw4hbm3snd6detail7ChannelFiiiPFPQ46nw4hbm3snd6detail7ChannelQ56nw4hbm3snd6detail7Channel21ChannelCallbackStatusUl_vUl(int, int, int, void (*)(void *, int, unsigned long), void *);
extern "C" void ChannelCallbackFunc__Q46nw4hbm3snd6detail8WsdTrackFPQ46nw4hbm3snd6detail7ChannelQ56nw4hbm3snd6detail7Channel21ChannelCallbackStatusUl(void *, int, unsigned long);
extern "C" void SetAttack__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *, int);
extern "C" void SetDecay__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *, int);
extern "C" void SetSustain__Q46nw4hbm3snd6detail12EnvGeneratorFi(void *, int);
extern "C" void Start__Q46nw4hbm3snd6detail7ChannelFRCQ46nw4hbm3snd6detail8WaveDatal(void *, const void *, int);
#pragma optimization_level 3
int nw4hbm::snd::detail::WsdTrack::Parse(const nw4hbm::snd::detail::WsdTrack::WsdCallback *callback, unsigned long arg2, bool arg3) {
    /* Fire the first note on a WSD track: ask the callback for the wave data,
       allocate a channel (pitch = track base + player detune, up to 2 voices),
       set the ADSR envelope from the fetched envelope bytes, start the wave and
       link the channel into the track's active list.  Subsequent calls just
       check that a live channel still exists. */
    unsigned char sp8[0x10];
    unsigned char sp18[0x90];
    if (*(void **)((char *)this + 0x2C) == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(sWsdTrackCpp, 0x189, sPtrNotNullMsg);
    if (*(int *)((char *)this + 8) == 0) {
        int pitch = *((unsigned char *)this + 0x1D) + *(unsigned char *)(*(char **)((char *)this + 0x2C) + 0x90);
        if (!callback->GetWave((char *)this + 0x20, sp8, sp18,
                         *(int *)this, *(int *)((char *)this + 4), 0, arg2))
            return -1;
        void *owner = *(void **)((char *)this + 0x2C);
        int maxVoices = *(int *)((char *)owner + 0x8C);
        int count = (int)sp18[2];
        int voices = count > 2 ? 2 : count;
        void *channel = AllocChannel__Q46nw4hbm3snd6detail7ChannelFiiiPFPQ46nw4hbm3snd6detail7ChannelQ56nw4hbm3snd6detail7Channel21ChannelCallbackStatusUl_vUl(
            voices, maxVoices, pitch,
            ChannelCallbackFunc__Q46nw4hbm3snd6detail8WsdTrackFPQ46nw4hbm3snd6detail7ChannelQ56nw4hbm3snd6detail7Channel21ChannelCallbackStatusUl,
            this);
        if (channel == 0) return -1;
        SetAttack__Q46nw4hbm3snd6detail12EnvGeneratorFi((char *)channel + 8, sp8[4]);
        SetDecay__Q46nw4hbm3snd6detail12EnvGeneratorFi((char *)((unsigned long)channel + 8), sp8[5]);
        SetSustain__Q46nw4hbm3snd6detail12EnvGeneratorFi((char *)((unsigned long)channel) + 8, sp8[6]);
        SetRelease__Q46nw4hbm3snd6detail12EnvGeneratorFi(&((char *)channel)[8], sp8[7]);
        Start__Q46nw4hbm3snd6detail7ChannelFRCQ46nw4hbm3snd6detail8WaveDatal(channel, sp18, -1);
        *(void **)((char *)channel + 0xE4) = *(void **)((char *)this + 0x30);
        *(void **)((char *)this + 0x30) = channel;
        *(int *)((char *)this + 8) += 1;
    } else if (*(void **)((char *)this + 0x30) == 0) return -1;
    return 0;
}
#pragma optimization_level reset
extern "C" const char sWsdTrackCpp[];
void nw4hbm::snd::detail::WsdTrack::ChannelCallbackFunc(nw4hbm::snd::detail::Channel *arg0, nw4hbm::snd::detail::Channel::ChannelCallbackStatus arg1, unsigned long arg2) {
    const char *base = sWsdTrackCpp;
    void *track = (void *)arg2;
    void *channel;
    void *next;
    if (arg0 == 0) Panic__Q26nw4hbm2dbFPCciPCce(base, 0x1cf, base + 0x88);
    if (track == 0) Panic__Q26nw4hbm2dbFPCciPCce(base, 0x1d0, base + 0xb8);
    if ((int)arg1 == 2) clearChannelCallback(arg0);
    channel = *(void **)((char *)track + 0x30);
    if (channel == arg0) {
        *(void **)((char *)track + 0x30) = *(void **)((char *)arg0 + 0xe4);
        return;
    }
    if (channel == 0) Panic__Q26nw4hbm2dbFPCciPCce(base, 0x1dd, base + 0xe0);
    while ((next = *(void **)((char *)channel + 0xe4)) != 0) {
        if (next == arg0) {
            *(void **)((char *)channel + 0xe4) = *(void **)((char *)arg0 + 0xe4);
            return;
        }
        channel = next;
    }
    Panic__Q26nw4hbm2dbFPCciPCce(base, 0x1e7, base + 0x10c);
}

#pragma push
#pragma opt_peephole reset

#pragma pop

extern "C" const char sUtCharStrmReaderCpp[];
#pragma push
#pragma use_lmw_stmw off

#pragma pop
static inline bool IsSJISLeadByte(unsigned char c) {
    return (c >= 0x81 && c < 0xA0) || c >= 0xE0;
}

extern "C" float lbl_80561154;
extern "C" void SetColorMapping__Q36nw4hbm2ut10CharWriterFQ36nw4hbm2ut5ColorQ36nw4hbm2ut5Color(void *arg0, void *arg1, void *arg2);
// CharWriter::ResetColorMapping(): SetColorMapping(Color(0x00000000), Color(0xFFFFFFFF)).
static inline void CW_ResetColorMapping(void *writer) {
    nw4hbm::ut::Color min, max;
    *(int *)&min = 0;
    *(int *)&max = -1;
    SetColorMapping__Q36nw4hbm2ut10CharWriterFQ36nw4hbm2ut5ColorQ36nw4hbm2ut5Color(writer, &min, &max);
}
/* Initialize a CharWriter with default font/colors, cursor, scale, and line-feed settings. */
nw4hbm::ut::CharWriter::CharWriter() {
    unsigned char *self = (unsigned char *)this;
    unsigned char *gradSrc1, *gradSrc2, *gradSrc3;
    nw4hbm::ut::Color white;
    unsigned int addr = (unsigned int)this;
    int validE000 = 1, validD000 = 1, validC100 = 1, validC000 = 1, valid9000 = 1, valid8100 = 1;
    unsigned int addrHi = addr & 0xFF000000U;
    *(int *)(self + 0) = -1;
    *(int *)(self + 4) = -1;
    *(int *)(self + 8) = -1;
    *(int *)(self + 0xC) = -1;
    *(int *)(self + 0x10) = -1;
    *(int *)(self + 0x14) = -1;
    *(int *)(self + 0x18) = -1;
    *(int *)(self + 0x1C) = -1;
    *(self + 0x42) = 0xFF;
    *(self + 0x43) = 0;
    *(float *)(self + 0x44) = 0.0f;
    *(int *)(self + 0x48) = 0;
    (*(int *)((signed char *)(&sCharWriterTexCache) + (0))) = 0xFF;
    (*(int *)((signed char *)(&sCharWriterTexCache) + (4))) = 0;
    if (addrHi != 0x80000000U && (addr & 0xFF800000U) != 0x81000000U) valid8100 = 0;
    if (valid8100 == 0 && (addr & 0xF8000000U) != 0x90000000U) valid9000 = 0;
    if (valid9000 == 0 && addrHi != 0xC0000000U) validC000 = 0;
    if (validC000 == 0 && (addr & 0xFF800000U) != 0xC1000000U) validC100 = 0;
    if (validC100 == 0 && (addr & 0xF8000000U) != 0xD0000000U) validD000 = 0;
    if (validD000 == 0 && (addr & 0xFFFFC000U) != 0xE0000000U) validE000 = 0;
    if (validE000 == 0) Panic__Q26nw4hbm2dbFPCciPCce(sUtCharWriterCpp, 0x11C, sInvalidPtrMsg, this);
    CW_ResetColorMapping(this);
    CW_CHECK_THIS(this, 0x163);
    *(int *)(self + 0x20) = 0;
    CW_CHECK_THIS(this, 0x4DA);
    self[8] = self[0x18]; self[9] = self[0x19]; self[0xA] = self[0x1A]; self[0xB] = self[0x1B];
    if (*(int *)(self + 0x20) != 1) gradSrc1 = self + 0x18; else gradSrc1 = self + 0x1C;
    self[0xC] = gradSrc1[0]; self[0xD] = gradSrc1[1]; self[0xE] = gradSrc1[2]; self[0xF] = gradSrc1[3];
    if (*(int *)(self + 0x20) != 2) gradSrc2 = self + 0x18; else gradSrc2 = self + 0x1C;
    self[0x10] = gradSrc2[0]; self[0x11] = gradSrc2[1]; self[0x12] = gradSrc2[2]; self[0x13] = gradSrc2[3];
    if (*(int *)(self + 0x20) == 0) gradSrc3 = self + 0x18; else gradSrc3 = self + 0x1C;
    self[0x14] = gradSrc3[0]; self[0x15] = gradSrc3[1]; self[0x16] = gradSrc3[2]; self[0x17] = gradSrc3[3];
    self[0xB] = self[0xB] * self[0x42] / 255;
    self[0xF] = self[0xF] * self[0x42] / 255;
    self[0x13] = self[0x13] * self[0x42] / 255;
    self[0x17] = self[0x17] * self[0x42] / 255;
    *(int *)&white = -1;
    SetTextColor(white);
    CW_CHECK_THIS(this, 0x1E7);
    *(float *)(self + 0x24) = 1.0f;
    *(float *)(self + 0x28) = 1.0f;
    CW_CHECK_THIS(this, 0x386);
    *(float *)(self + 0x2C) = 0.0f;
    *(float *)(self + 0x30) = 0.0f;
    *(float *)(self + 0x34) = 0.0f;
    CW_CHECK_THIS(this, 0x2A9);
    *(int *)(self + 0x38) = 1;
    *(int *)(self + 0x3C) = 1;
}

/* ut::Color -> GXColor conversion of the static fog colour (sFogColorR..97). */
static inline Color4 GetFogColor_80101474() {
    Color4 c;
    c.r = sFogColorR;
    c.g = sFogColorG;
    c.b = sFogColorB;
    c.a = sFogColorA;
    return c;
}

#pragma push
#pragma opt_propagation off

#pragma pop
void nw4hbm::ut::CharWriter::SetGradationMode(GradationMode mode)
{
  int new_var2;
  const char *base = sUtCharWriterCpp;
  unsigned int top = ((unsigned int) this) & 0xFF000000U;
  unsigned char *self = (unsigned char *) this;
  int a = 1;
  int b = 1;
  int c = 1;
  unsigned char *new_var;
  int d = 1;
  int e = 1;
  int f = 1;
  if ((top != 0x80000000U) && ((((unsigned int) this) & 0xFF800000U) != 0x81000000U))
  {
    f = 0;
  }
  if ((f == 0) && ((((unsigned int) this) & 0xF8000000U) != 0x90000000U))
  {
    e = 0;
  }
  if ((e == 0) && (top != 0xC0000000U))
  {
    d = 0;
  }
  if ((d == 0) && ((((unsigned int) this) & 0xFF800000U) != 0xC1000000U))
  {
    c = 0;
  }
  if ((c == 0) && ((((unsigned int) this) & 0xF8000000U) != 0xD0000000U))
  {
    b = 0;
  }
  new_var2 = ((unsigned int) this) & 0xFFFFC000U;
  if ((b == 0) && (new_var2 != 0xE0000000U))
  {
    a = 0;
  }
  if (a == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(base, 0x163, base + 0x14, self);
  }
  int v = 0;
  new_var = self;
  if ((((int) mode) >= 0) && (((int) mode) <= 2))
  {
    v = 1;
  }
  if (v == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(base, 0x164, base + 0xb8, (int) mode, 0, 2);
  }
  *((int *) (self + 0x20)) = (int) mode;
  int valid = 0;
  if (((((((top == 0x80000000U) || ((((unsigned int) self) & 0xFF800000U) == 0x81000000U)) || ((((unsigned int) self) & 0xF8000000U) == 0x90000000U)) || (top == 0xC0000000U)) || ((((unsigned int) new_var) & 0xFF800000U) == 0xC1000000U)) || ((((unsigned int) new_var) & 0xF8000000U) == 0xD0000000U)) || ((((unsigned int) new_var) & 0xFFFFC000U) == 0xE0000000U))
  {
    valid = 1;
  }
  if (valid == 0)
  {
    Panic__Q26nw4hbm2dbFPCciPCce(base, 0x4DA, base + 0x14, self);
  }
  self[8] = new_var[0x18];
  self[9] = self[0x19];
  self[0xA] = self[0x1A];
  self[0xB] = new_var[0x1B];
  unsigned char *source1;
  unsigned char *source2;
  unsigned char *source3;
  if ((*((int *) (new_var + 0x20))) != 1)
  {
    source1 = new_var + 0x18;
  }
  else
  {
    source1 = self + 0x1C;
  }
  self[0xC] = source1[0];
  self[0xD] = source1[1];
  self[0xE] = source1[2];
  self[0xF] = source1[3];
  if ((*((int *) (new_var + 0x20))) != 2)
  {
    source2 = new_var + 0x18;
  }
  else
  {
    source2 = new_var + 0x1C;
  }
  self[0x10] = source2[0];
  self[0x11] = source2[1];
  self[0x12] = source2[2];
  self[0x13] = source2[3];
  if ((*((int *) (new_var + 0x20))) == 0)
  {
    source3 = self + 0x18;
  }
  else
  {
    source3 = new_var + 0x1C;
  }
  self[0x14] = source3[0];
  self[0x15] = source3[1];
  self[0x16] = source3[2];
  unsigned char bv = new_var[0x0B];
  unsigned char fv = self[0x0F];
  unsigned char v13 = self[0x13];
  unsigned char v17 = source3[3];
  int alpha = *((volatile unsigned char *) (new_var + 0x42));
  self[0x0B] = (bv * alpha) / 255;
  self[0x0F] = (fv * alpha) / 255;
  self[0x13] = (v13 * alpha) / 255;
  self[0x17] = (v17 * alpha) / 255;
}

void nw4hbm::ut::CharWriter::SetTextColor(nw4hbm::ut::Color color) {
    /* Validate this, store the new text color at +0x18, then rebuild the main text
     * color (+0x8) and the three gradation colors (+0xC, +0x10, +0x14) from the two
     * CharWriter colors according to the gradation mode at +0x20, scaling every
     * gradation alpha by the byte at +0x42. */
    unsigned int address = (unsigned int)this;
    unsigned int top = address & 0xFF000000U;
    int validE000 = 1, validD000 = 1, validC100 = 1, validC000 = 1, valid9000 = 1, valid8000 = 1;
    unsigned char *self = (unsigned char *)this;
    unsigned char *gradSrc1, *gradSrc2, *gradSrc3;
    unsigned int regionHigh;
    unsigned int masked9000;
    unsigned int masked8100;
    int validRegion;
    unsigned char a, b, g, r;
    if (top != 0x80000000U && (address & 0xFF800000U) != 0x81000000U)
        valid8000 = 0;
    if (valid8000 == 0 && (address & 0xF8000000U) != 0x90000000U)
        valid9000 = 0;
    if (valid9000 == 0 && top != 0xC0000000U)
        validC000 = 0;
    if (validC000 == 0 && (address & 0xFF800000U) != 0xC1000000U)
        validC100 = 0;
    if (validC100 == 0 && (address & 0xF8000000U) != 0xD0000000U)
        validD000 = 0;
    if (validD000 == 0 && (address & 0xFFFFC000U) != 0xE0000000U)
        validE000 = 0;
    if (validE000 == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(UT_CHARWRITER_CPP, 0x185, UT_PTR_ERROR_MSG, this);
    r = color.r;
    g = color.g;
    b = color.b;
    a = color.a;
    self[0x18] = r;
    self[0x19] = g;
    self[0x1A] = b;
    self[0x1B] = a;
    regionHigh = top;
    validRegion = 0;
    if (regionHigh == 0x80000000U ||
        (masked8100 = address & 0xFF800000U) == 0x81000000U ||
        (masked9000 = address & 0xF8000000U) == 0x90000000U ||
        regionHigh == 0xC0000000U ||
        masked8100 == 0xC1000000U ||
        masked9000 == 0xD0000000U ||
        (address & 0xFFFFC000U) == 0xE0000000U) {
        validRegion = 1;
    }
    if (validRegion == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(UT_CHARWRITER_CPP, 0x4DA, UT_PTR_ERROR_MSG, this);
    self[8] = self[0x18];
    self[9] = self[0x19];
    self[0xA] = self[0x1A];
    self[0xB] = self[0x1B];
    if (*(int *)(self + 0x20) != 1)
        gradSrc1 = self + 0x18;
    else
        gradSrc1 = self + 0x1C;
    self[0xC] = gradSrc1[0];
    self[0xD] = gradSrc1[1];
    self[0xE] = gradSrc1[2];
    self[0xF] = gradSrc1[3];
    if (*(int *)(self + 0x20) != 2)
        gradSrc2 = self + 0x18;
    else
        gradSrc2 = self + 0x1C;
    self[0x10] = gradSrc2[0];
    self[0x11] = gradSrc2[1];
    self[0x12] = gradSrc2[2];
    self[0x13] = gradSrc2[3];
    if (*(int *)(self + 0x20) == 0)
        gradSrc3 = self + 0x18;
    else
        gradSrc3 = self + 0x1C;
    self[0x14] = gradSrc3[0];
    self[0x15] = gradSrc3[1];
    self[0x16] = gradSrc3[2];
    self[0x17] = gradSrc3[3];
    self[0xB] = (self[0xB] * self[0x42]) / 255;
    self[0xF] = (self[0xF] * self[0x42]) / 255;
    self[0x13] = (self[0x13] * self[0x42]) / 255;
    self[0x17] = (self[0x17] * self[0x42]) / 255;
}

extern const char sUtCharWriterCpp[0x400];
#pragma opt_peephole off

#pragma opt_peephole off

#pragma opt_peephole reset

#pragma push
#pragma processor 750
#pragma paired_single off

#pragma pop

extern "C" double lbl_80561158;
extern "C" float sConstFloatHalf;
float nw4hbm::ut::CharWriter::Print(unsigned short character) {
    const char *base = sUtCharWriterCpp;
    unsigned int thisVal = (unsigned int)this;
    int r5 = 1, r6 = 1, r7 = 1, r8 = 1, r9 = 1, r10 = 1;
    unsigned int top = thisVal & 0xFF000000U;
    unsigned char glyph[0x18];
    float advance;
    float xOffset;
    if (top != 0x80000000U && (thisVal & 0xFF800000U) != 0x81000000U) r10 = 0;
    if (r10 == 0 && (thisVal & 0xF8000000U) != 0x90000000U) r9 = 0;
    if (r9 == 0 && top != 0xC0000000U) r8 = 0;
    if (r8 == 0 && (thisVal & 0xFF800000U) != 0xC1000000U) r7 = 0;
    if (r7 == 0 && (thisVal & 0xF8000000U) != 0xD0000000U) r6 = 0;
    if (r6 == 0 && (thisVal & 0xFFFFC000U) != 0xE0000000U) r5 = 0;
    if (r5 == 0) Panic__Q26nw4hbm2dbFPCciPCce(UT_CHARWRITER_CPP, 0x328, base + 0x14, this);
    {
        int r4 = 1, r5b = 1;
        unsigned int fontAddress = *(unsigned int *)((unsigned char *)this + 0x48);
        int r7b = 1, r8b = 1, r9b = 1, r10b = 1;
        unsigned int top2 = fontAddress & 0xFF000000U;
        if (top2 != 0x80000000U && (fontAddress & 0xFF800000U) != 0x81000000U) r10b = 0;
        if (r10b == 0 && (fontAddress & 0xF8000000U) != 0x90000000U) r9b = 0;
        if (r9b == 0 && top2 != 0xC0000000U) r8b = 0;
        if (r8b == 0 && (fontAddress & 0xFF800000U) != 0xC1000000U) r7b = 0;
        if (r7b == 0 && (fontAddress & 0xF8000000U) != 0xD0000000U) r5b = 0;
        if (r5b == 0 && (fontAddress & 0xFFFFC000U) != 0xE0000000U) r4 = 0;
        if (r4 == 0) Panic__Q26nw4hbm2dbFPCciPCce(UT_CHARWRITER_CPP, 0x329, base + 0xF4);
    }
    if (character == 0xFFFF) Panic__Q26nw4hbm2dbFPCciPCce(UT_CHARWRITER_CPP, 0x32A, base + 0x1D0);
    ((PrintFont *)*(void **)((unsigned char *)this + 0x48))->GetGlyph(glyph, character);
    if (*(unsigned char *)((unsigned char *)this + 0x43) != 0) {
        float scale = *(float *)((unsigned char *)this + 0x24);
        advance = *(float *)((unsigned char *)this + 0x44);
        xOffset = ((advance - (float)(signed char)glyph[6] * scale) * sConstFloatHalf) +
                  (float)(signed char)glyph[4] * scale;
    } else {
        float scale = *(float *)((unsigned char *)this + 0x24);
        advance = (float)(signed char)glyph[6] * scale;
        xOffset = (float)(signed char)glyph[4] * scale;
    }
    PrintGlyph(*(float *)((unsigned char *)this + 0x2C) + xOffset,
               *(float *)((unsigned char *)this + 0x30),
               *(float *)((unsigned char *)this + 0x34),
               *(const Glyph *)glyph);
    *(float *)((unsigned char *)this + 0x2C) += advance;
    return advance;
}

/* nw4hbm::ut::CharWriter::SetCursorX(f32). This is the game's second copy of nw4hbm's
   text writer (the one built from ut_CharWriter.cpp), whose cursor sits one word later
   than the other copy's: +0x30 is the X the next glyph is drawn at. */
extern "C" void SetCursorX__Q36nw4hbm2ut10CharWriterFf_801062CC(void *writer, float x) {
    CW_CHECK_THIS(writer, 0x3D5); // NW4HBM_ASSERT_VALID_PTR(this)
    *(float *)((char *)writer + 0x30) = x;
}

/* nw4hbm::ut::CharWriter::MoveCursorX(f32): advances the print cursor's X by dx, after
   asserting that this is a valid pointer. */
extern "C" void MoveCursorX__Q36nw4hbm2ut10CharWriterFf(CharWriterCursor *writer, float dx) {
    CW_CHECK_THIS(writer, 0x3F5); // NW4HBM_ASSERT_VALID_PTR(this)
    writer->x += dx;
}

/* nw4hbm::ut::CharWriter::MoveCursorX(f32) -- the unit's other build of ut_CharWriter.cpp,
   whose cursor sits one word later.  Advances the print cursor's X by dx, after asserting
   that this is a valid pointer. */
extern "C" void MoveCursorX__Q36nw4hbm2ut10CharWriterFf_80106524(CharWriterCursor2 *writer, float dx) {
    CW_CHECK_THIS(writer, 0x405); // NW4HBM_ASSERT_VALID_PTR(this)
    writer->x += dx;
}

/* nw4hbm::ut::CharWriter's cursor-X getter -- the symbol table names every one of this
   class's float getters GetScaleH.  Despite the name it hands back the absolute X the
   next glyph is drawn at (+0x2C, what SetCursor/SetCursorX/MoveCursorX write), after
   NW4HBM_ASSERT_VALID_PTR(this).  The real scale floats are +0x24/+0x28. */
extern "C" float GetScaleH__Q36nw4hbm2ut10CharWriterCFv_80106658(CharWriterCursor *writer) {
    CW_CHECK_THIS(writer, 0x425); // NW4HBM_ASSERT_VALID_PTR(this)
    return writer->x;
}

/* nw4hbm::ut::CharWriter's cursor-Y getter -- like its siblings the symbol table names
   every float getter of this class GetScaleH.  Despite the name it hands back the
   absolute Y the next glyph is drawn at (+0x30, what SetCursor writes), after
   NW4HBM_ASSERT_VALID_PTR(this).  The real scale floats are +0x24/+0x28. */
extern "C" float GetScaleH__Q36nw4hbm2ut10CharWriterCFv_80106770(CharWriterCursor *writer) {
    CW_CHECK_THIS(writer, 0x435); // NW4HBM_ASSERT_VALID_PTR(this)
    return writer->y;
}

extern "C" void GXBegin(int, int, int);
extern "C" void GXInitTexObj(void *, void *, unsigned short, unsigned short, int, int, int, int);
extern "C" void GXInitTexObjLOD(void *, int, int, float, float, float, int, int, int);
extern "C" void GXLoadTexObj(void *, int);
#pragma processor gekko
void nw4hbm::ut::CharWriter::PrintGlyph(float x, float y, float z, const Glyph &glyph) {
    struct TexCache { int a; unsigned int b; int c, d; };
    const char *base = sUtCharWriterCpp;
    unsigned int top0 = (unsigned int)this & 0xFF000000U;
    int r5 = 1, r6 = 1, r7 = 1, r8 = 1, r9 = 1, r10 = 1;
    if (top0 != 0x80000000U && ((unsigned int)this & 0xFF800000U) != 0x81000000U) r10 = 0;
    if (r10 == 0 && ((unsigned int)this & 0xF8000000U) != 0x90000000U) r9 = 0;
    if (r9 == 0 && top0 != 0xC0000000U) r8 = 0;
    if (r8 == 0 && ((unsigned int)this & 0xFF800000U) != 0xC1000000U) r7 = 0;
    if (r7 == 0 && ((unsigned int)this & 0xF8000000U) != 0xD0000000U) r6 = 0;
    if (r6 == 0 && ((unsigned int)this & 0xFFFFC000U) != 0xE0000000U) r5 = 0;
    if (r5 == 0) Panic__Q26nw4hbm2dbFPCciPCce(base, 0x467, base + 0x14, this);
    unsigned int top1 = (unsigned int)&glyph & 0xFF000000U;
    int s4 = 1, s5 = 1, s6 = 1, s7 = 1, s8 = 1, s9 = 1;
    if (top1 != 0x80000000U && ((unsigned int)&glyph & 0xFF800000U) != 0x81000000U) s9 = 0;
    if (s9 == 0 && ((unsigned int)&glyph & 0xF8000000U) != 0x90000000U) s8 = 0;
    if (s8 == 0 && top1 != 0xC0000000U) s7 = 0;
    if (s7 == 0 && ((unsigned int)&glyph & 0xFF800000U) != 0xC1000000U) s6 = 0;
    if (s6 == 0 && ((unsigned int)&glyph & 0xF8000000U) != 0xD0000000U) s5 = 0;
    if (s5 == 0 && ((unsigned int)&glyph & 0xFFFFC000U) != 0xE0000000U) s4 = 0;
    if (s4 == 0) Panic__Q26nw4hbm2dbFPCciPCce(base, 0x468, base + 0x210, &glyph);
    unsigned char *g = (unsigned char *)&glyph;
    unsigned char *self = (unsigned char *)this;
    if (*(unsigned short *)(g + 0xC) < 1) Panic__Q26nw4hbm2dbFPCciPCce(base, 0x469, base + 0x248, *(unsigned short *)(g + 0xC), 1);
    if (*(unsigned short *)(g + 0xE) < 1) Panic__Q26nw4hbm2dbFPCciPCce(base, 0x46A, base + 0x290, *(unsigned short *)(g + 0xE), 1);
    unsigned char gu = g[5];
    unsigned int gx = *(unsigned short *)(g + 0x10);
    unsigned char gv = g[7];
    unsigned int gy = *(unsigned short *)(g + 0x12);
    unsigned int gw = *(unsigned short *)(g + 0xC);
    unsigned int gh = *(unsigned short *)(g + 0xE);
    unsigned short u0 = (gx << 15) / gw;
    unsigned short v0 = (gy << 15) / gh;
    float x1 = x + (float)gu * *(float *)(self + 0x24);
    unsigned short u1 = ((gx + gu) << 15) / gw;
    float y1 = y + (float)gv * *(float *)(self + 0x28);
    unsigned short v1 = ((gy + gv) << 15) / gh;
    int ok0 = 0;
    if (top0 == 0x80000000U || ((unsigned int)self & 0xFF800000U) == 0x81000000U || ((unsigned int)self & 0xF8000000U) == 0x90000000U || top0 == 0xC0000000U || ((unsigned int)self & 0xFF800000U) == 0xC1000000U || ((unsigned int)self & 0xF8000000U) == 0xD0000000U || ((unsigned int)self & 0xFFFFC000U) == 0xE0000000U) ok0 = 1;
    if (ok0 == 0) Panic__Q26nw4hbm2dbFPCciPCce(base, 0x4A8, base + 0x14, self);
    int ok1 = 0;
    if (top1 == 0x80000000U || ((unsigned int)g & 0xFF800000U) == 0x81000000U || ((unsigned int)g & 0xF8000000U) == 0x90000000U || top1 == 0xC0000000U || ((unsigned int)g & 0xFF800000U) == 0xC1000000U || ((unsigned int)g & 0xF8000000U) == 0xD0000000U || ((unsigned int)g & 0xFFFFC000U) == 0xE0000000U) ok1 = 1;
    if (ok1 == 0) Panic__Q26nw4hbm2dbFPCciPCce(base, 0x4A9, base + 0x210, g);
    TexCache tex;
    TexCache *cache = (TexCache *)sCharWriterTexCache;
    int diff = 0;
    tex.a = 0; tex.b = *(unsigned int *)g; tex.c = *(int *)(self + 0x38); tex.d = *(int *)(self + 0x3C);
    if (tex.a != cache->a || tex.b != cache->b || tex.c != cache->c || tex.d != cache->d) diff = 1;
    if (diff != 0) {
        unsigned char obj[0x20];
        GXInitTexObj(obj, *(void **)(g + 8), *(unsigned short *)(g + 0xC), *(unsigned short *)(g + 0xE), 0, 0, 0, 0);
        GXInitTexObjLOD(obj, *(int *)(self + 0x38), *(int *)(self + 0x3C), sConstFloatZero, sConstFloatZero, sConstFloatZero, 0, 0, 0);
        GXLoadTexObj(obj, 0);
        volatile TexCache *vt = &tex;
        cache->a = vt->a; cache->b = vt->b; cache->c = vt->c; cache->d = vt->d;
    }
    GXBegin(0x80, 0, 4);
    volatile float *fifo = (volatile float *)0xCC008000;
    volatile int *fifoi = (volatile int *)0xCC008000;
    volatile unsigned short *fifos = (volatile unsigned short *)0xCC008000;
    *fifo = x; *fifo = y; *fifo = z; *fifoi = *(int *)(self + 8); *fifos = u0; *fifos = v0;
    *fifo = x1; *fifo = y; *fifo = z; *fifoi = *(int *)(self + 0xC); *fifos = u1; *fifos = v0;
    *fifo = x1; *fifo = y1; *fifo = z; *fifoi = *(int *)(self + 0x14); *fifos = u1; *fifos = v1;
    *fifo = x; *fifo = y1; *fifo = z; *fifoi = *(int *)(self + 0x10); *fifos = u0; *fifos = v1;
}
extern "C" void GXSetFog(int, void *, unsigned char, unsigned char, float, float, float, float);
extern "C" void GXSetTevSwapModeTable(int, int, int, int, int);
extern "C" void GXSetZTexture(int, int, int);
extern "C" void GXSetNumChans(int);
extern "C" void GXSetChanCtrl(int, int, int, int, int, int, int);
extern "C" void GXSetNumTexGens(int);
extern "C" void GXSetTexCoordGen2(int, int, int, int, int, int);
extern "C" void GXSetNumIndStages(int);
extern "C" void GXSetBlendMode(int, int, int, int);
extern "C" void GXSetNumTevStages(int);
extern "C" void GXSetTevDirect(int);
extern "C" void GXSetTevSwapMode(int, int, int);
extern "C" void GXSetTevOrder(int, int, int, int);
extern "C" void GXSetTevColor(int, void *, int, int, int);
extern "C" void GXSetTevColorIn(int, int, int, int, int);
extern "C" void GXSetTevAlphaIn(int, int, int, int, int);
extern "C" void GXSetTevColorOp(int, int, int, int, int, int);
extern "C" void GXSetTevAlphaOp(int, int, int, int, int, int);
extern "C" void GXSetVtxAttrFmt(int, int, int, int, int);
extern "C" void GXClearVtxDesc(void);
extern "C" void GXSetVtxDesc(int, int);
extern "C" void __register_global_object(void *, void *, void *);
extern "C" void deleteCppObjectElement(void);
extern "C" unsigned char lbl_8055DE90;
extern "C" unsigned char sFogColorR, sFogColorG, sFogColorB, sFogColorA;
extern "C" float sConstFloatZero;
extern "C" unsigned char sFogColorRegKey[];
#pragma opt_propagation reset

namespace nw4hbm { namespace ut { struct Glyph { unsigned char pad[0x14]; unsigned short x; unsigned char pad16[2]; unsigned char y; unsigned char pad19[7]; unsigned short width; unsigned short height; unsigned char pad20[0x20]; }; }}