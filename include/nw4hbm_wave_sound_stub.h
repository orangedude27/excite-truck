#ifndef NW4HBM_WAVE_SOUND_STUB_H
#define NW4HBM_WAVE_SOUND_STUB_H

/* Minimal stub of nw4hbm::snd::detail::WaveSound: the vtable slots the recovered
 * auto-units call through (Prepare, unk_0x58) and the WsdTrack::WsdCallback
 * forward declarations their mangled signatures need. */
namespace nw4hbm { namespace snd { namespace detail {
struct WsdTrack { struct WsdCallback; };
class WaveSound {
public:
    virtual void unk_00() = 0;
    virtual void unk_04() = 0;
    virtual void unk_08() = 0;
    virtual void unk_0c() = 0;
    virtual void unk_10() = 0;
    virtual void unk_14() = 0;
    virtual void unk_18() = 0;
    virtual void unk_1c() = 0;
    virtual void unk_20() = 0;
    virtual void unk_24() = 0;
    virtual void unk_28() = 0;
    virtual void unk_2c() = 0;
    virtual void unk_30() = 0;
    virtual void unk_34() = 0;
    virtual void unk_38() = 0;
    virtual void unk_3c() = 0;
    virtual void unk_40() = 0;
    virtual void unk_44() = 0;
    virtual void unk_48() = 0;
    virtual void unk_4c() = 0;
    virtual void unk_0x58() = 0;
    void Prepare(const void *, long, int, const WsdTrack::WsdCallback *, unsigned long);
};
}}}

#endif
