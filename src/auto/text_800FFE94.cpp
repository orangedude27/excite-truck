// Code of main that had no source file yet: decomp.wtf gave it this one.
 // split_file divides it into the game's real files (file_status shows its range).
 
 extern "C" char lbl_80327C88[];
 extern "C" char lbl_80327CAC[];
 extern "C" char lbl_8041D4C4[];
 extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void*, void**, void*);
 extern "C" void* GetInstance__Q46nw4hbm3snd6detail9AxManagerFv(void);

extern "C" float lbl_80561124;
extern "C" char lbl_80327930[];
extern "C" char lbl_80327994[];
extern "C" char lbl_8032796C[];
extern "C" char lbl_80327944[];
extern "C" int OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(int);
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
extern "C" int storeWaveParamRefAddress(void*, const void*);
extern "C" int ReadWaveParam__Q46nw4hbm3snd6detail14WaveFileReaderCFPQ46nw4hbm3snd6detail8WaveDataPCv(void*, void*, const void*);
extern "C" char lbl_80327AF4[];
extern "C" void initSoundParamBlock(void*);
extern "C" float lbl_80561120;
namespace nw4hbm { namespace snd { namespace detail {
struct WaveData;
struct WaveFileReader;
// The header of a WSD sound file: "WSD" magic, then the format version at +0x06.
struct WsdFileHeader {
    char pad[6];
    unsigned short version;
};
struct WsdFileReader { int ReadWaveParam(int, WaveData*, const void*) const; };
}}}
/* Detaches a sound handle from its owner: clears the owner's back-reference at +0x1AC if it points at this handle, then clears the handle. */ extern "C" void detachWsdPlayerHandle(void* soundHandle) {
    void* sound = *(void**)soundHandle;
    /* Clear the sound's back-reference (if it still points here), then the handle. */
    if (sound && *(void**)((char*)sound + 0x1AC) == soundHandle)
        *(void**)((char*)sound + 0x1AC) = 0;
    if (*(void**)soundHandle)
        *(void**)soundHandle = 0;
}

extern "C" char lbl_803276F0[];
extern "C" void Panic__Q26nw4hbm2dbFPCciPCce(const char *, int, const char *, ...);
#pragma push
#pragma optimization_level 3
#pragma opt_peephole off
/* Construct a BankFileReader over a WSD sound file: assert non-NULL pointer, "WSD" signature and version 0x100..0x102, then resolve the data block (file+0x10 offset) and wave block (file+0x18 offset) members. */ extern "C" void *__ct__Q46nw4hbm3snd6detail14BankFileReaderFPCv_800FFECC(void *reader, const void *wsdData) {
    static char sFile[] = "snd_WsdFile.cpp";
    static char sSig[] = "NW4HBM:Failed assertion fileHeader->signature == WsdFile::SIGNATURE_FILE";
    static char sVer[] = "wsd file is not supported version.\n  please reconvert file using new version tools.\n";
    static char sPtr[] = "NW4HBM:Pointer must not be NULL (wsdData)";
    static char sData[] = "NW4HBM:Failed assertion mDataBlock->blockHeader.kind == WsdFile::SIGNATURE_DATA_BLOCK";
    static char sWave[] = "NW4HBM:Failed assertion mWaveBlock->blockHeader.kind == WsdFile::SIGNATURE_WAVE_BLOCK";
    register void *self = reader;
    register const unsigned char *file = (const unsigned char *)wsdData;
    register unsigned short fileVersion;
    register unsigned int versionOk;
    *(unsigned int *)self = 0;
    *(unsigned int *)((char *)self + 4) = 0;
    *(unsigned int *)((char *)self + 8) = 0;
    if (file == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(sFile, 0x59, sPtr);
    if (*(const unsigned int *)file != 0x52575344)
        Panic__Q26nw4hbm2dbFPCciPCce(sFile, 0x37, sSig);
    if (*(const unsigned int *)file != 0x52575344) {
        versionOk = 0;
    } else {
        if (*(const unsigned short *)(file + 6) < 0x100)
            Panic__Q26nw4hbm2dbFPCciPCce(sFile, 0x3F, sVer);
        fileVersion = *(const unsigned short *)(file + 6);
        if (fileVersion < 0x100) {
            versionOk = 0;
        } else {
            if (fileVersion > 0x102)
                Panic__Q26nw4hbm2dbFPCciPCce(sFile, 0x45, sVer);
            versionOk = (*(const unsigned short *)(file + 6) <= 0x102);
        }
    }
    if ((int)versionOk == 0)
        return self;
    *(const void **)self = (const void *)file;
    *(void **)((char *)self + 4) = (void *)(*(const unsigned int *)(file + 0x10) + (unsigned int)file);
    if (**(const unsigned int **)((char *)self + 4) != 0x44415441)
        Panic__Q26nw4hbm2dbFPCciPCce(sFile, 0x62, sData);
    {
        register const unsigned char *header = (const unsigned char *)*(volatile void **)self;
        *(void **)((char *)self + 8) = (void *)(*(const unsigned int *)(header + 0x18) + (unsigned int)header);
    }
    if (**(const unsigned int **)((char *)self + 8) != 0x57415645)
        Panic__Q26nw4hbm2dbFPCciPCce(sFile, 0x66, sWave);
    return self;
}
#pragma pop
extern "C" void* GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(unsigned char, unsigned int, const void*);
extern "C" float lbl_80561118;
extern "C" char lbl_803278D8[];
extern "C" char lbl_80327904[];
extern "C" char lbl_80559918;
extern "C" char lbl_80559920;
#pragma use_lmw_stmw on
extern "C" int ReadWaveSoundInfo__Q46nw4hbm3snd6detail13WsdFileReaderCFPQ46nw4hbm3snd6detail13WaveSoundInfoi(void* __restrict reader, void* outInfo, int soundIndex) {
    /* Resolve the indexed WSD wave-sound entry's wave data and fill *outInfo
       (10 bytes) from it: v1.02 copies all of it, v1.01 zero-fills the newer
       fields, anything older gets the defaults (1.0f, 0x40). */
    register unsigned char* base = (unsigned char*)*(void**)((char*)reader + 4);
    register unsigned char* data = base + 8;
    unsigned char* soundEntry = base + soundIndex * 8;
    unsigned char* soundRef;
    unsigned char* wave;
    if (soundEntry[0xD] != 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)&lbl_80559918, 0x6F, lbl_803278D8);
    soundRef = (unsigned char*)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(soundEntry[0xC], *(unsigned int*)(soundEntry + 0x10), data);
    data = (unsigned char*)*(void**)((char*)reader + 4) + 8;
    if (soundRef[1] != 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)&lbl_80559920, 0x6F, lbl_80327904);
    wave = (unsigned char*)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(soundRef[0], *(unsigned int*)(soundRef + 4), data);
    if (*(unsigned short*)((char*)*(void**)reader + 6) == 0x102) {
        *(float*)outInfo = *(float*)wave;
        ((unsigned char*)outInfo)[4] = wave[4]; ((unsigned char*)outInfo)[5] = wave[5];
        ((unsigned char*)outInfo)[6] = wave[6]; ((unsigned char*)outInfo)[7] = wave[7];
        ((unsigned char*)outInfo)[8] = wave[8]; ((unsigned char*)outInfo)[9] = wave[9];
    } else if (*(unsigned short*)((char*)*(void**)reader + 6) == 0x101) {
        *(float*)outInfo = *(float*)wave;
        ((unsigned char*)outInfo)[4] = wave[4]; ((unsigned char*)outInfo)[5] = wave[5];
        ((unsigned char*)outInfo)[6] = 0; ((unsigned char*)outInfo)[7] = 0;
        ((unsigned char*)outInfo)[8] = 0; ((unsigned char*)outInfo)[9] = 0x7F;
    } else {
        *(float*)outInfo = lbl_80561118;
        ((unsigned char*)outInfo)[4] = 0x40; ((unsigned char*)outInfo)[5] = 0;
        ((unsigned char*)outInfo)[6] = 0; ((unsigned char*)outInfo)[7] = 0;
        ((unsigned char*)outInfo)[8] = 0; ((unsigned char*)outInfo)[9] = 0x7F;
    }
    return 1;
}
extern "C" char lbl_80327880[], lbl_803278AC[], lbl_803278D8[];
extern "C" char lbl_80559908, lbl_80559910;
extern "C" int ReadWaveSoundNoteInfo__Q46nw4hbm3snd6detail13WsdFileReaderCFPQ46nw4hbm3snd6detail17WaveSoundNoteInfoii(void* readerPtr, void* outNoteInfo, int soundIndex, int noteIndex) {
    /* Reads the indexed wave-sound note from WSD data, resolves its wave data,
       and fills the output WaveSoundNoteInfo (with v1.01+ fields when present). */
    register unsigned char* reader = (unsigned char*)readerPtr;
    register unsigned char* base = (unsigned char*)*(void**)(reader + 4);
    register unsigned char* data = base + 8;
    register unsigned char* soundEntry = base + soundIndex * 8;
    unsigned char* waveData;
    unsigned char* noteTable;
    unsigned char* soundRef;
    unsigned char* voiceEntry;
    long noteOffset = noteIndex;
    unsigned waveWord;
    unsigned char* fileHeader;
    unsigned short fileVersion;

    if (soundEntry[0xD] != 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)&lbl_80559918, 0x6F, lbl_803278D8);
    soundRef = (unsigned char*)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(soundEntry[0xC], *(unsigned int*)(soundEntry + 0x10), data);

    data = (unsigned char*)*(void**)(reader + 4) + 8;
    if (soundRef[0x11] != 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)&lbl_80559908, 0x6F, lbl_80327880);
    noteTable = (unsigned char*)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(soundRef[0x10], *(unsigned int*)(soundRef + 0x14), data);

    noteOffset *= 8;
    data = (unsigned char*)*(void**)(reader + 4) + 8;
    if (noteTable[noteOffset + 5] != 0)
        Panic__Q26nw4hbm2dbFPCciPCce((const char *)&lbl_80559910, 0x6F, lbl_803278AC);
    voiceEntry = noteOffset + noteTable;
    waveData = (unsigned char*)GetDataRefAddressImpl__Q46nw4hbm3snd6detail4UtilFQ56nw4hbm3snd6detail4Util7RefTypeUlPCv(voiceEntry[4], *(unsigned int*)(voiceEntry + 8), data);

    waveWord = *(volatile unsigned int*)waveData;
    fileHeader = (unsigned char*)*(volatile void**)reader;
    *(unsigned int*)outNoteInfo = waveWord;
    ((unsigned char*)outNoteInfo)[4] = waveData[4];
    ((unsigned char*)outNoteInfo)[5] = waveData[5];
    ((unsigned char*)outNoteInfo)[6] = waveData[6];
    ((unsigned char*)outNoteInfo)[7] = waveData[7];
    ((unsigned char*)outNoteInfo)[8] = waveData[0xC];
    ((unsigned char*)outNoteInfo)[0xB] = waveData[0xD];

    fileVersion = *(unsigned short*)(fileHeader + 6);
    if (fileVersion >= 0x101) {
        ((unsigned char*)outNoteInfo)[9] = waveData[0xE];
        ((unsigned char*)outNoteInfo)[0xA] = waveData[0xF];
        *(float*)((char*)outNoteInfo + 0xC) = *(float*)(waveData + 0x10);
    } else {
        float defaultValue = lbl_80561118;
        ((unsigned char*)outNoteInfo)[9] = 0x40;
        ((unsigned char*)outNoteInfo)[0xA] = 0;
        *(float*)((char*)outNoteInfo + 0xC) = defaultValue;
    }
    return 1;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
int nw4hbm::snd::detail::WsdFileReader::ReadWaveParam(int index, nw4hbm::snd::detail::WaveData* data, const void* arg) const {
    /* Look up the indexed entry in the WSD wave table (whose layout depends on the
     * file version), then let WaveFileReader fill *data from that wave entry. */
    void* fileBase = (void*)arg;
    void* waveData = (void*)data;
    void* reader = (void*)this;
    unsigned int waveIndex = (unsigned int)index;
    const WsdFileHeader* fileHeader = (const WsdFileHeader*)*(void**)reader;
    unsigned char waveEntryRef[8];
    char* waveTable;
    void* waveEntry;
    if (fileHeader->version == 0x100) {
        waveTable = (char*)*(void**)((char*)reader + 8);
        unsigned int entryOffset = *(unsigned int*)(waveTable + waveIndex * 4 + 8);
        waveEntry = (void*)((unsigned int)entryOffset + (unsigned int)waveTable);
    } else {
        waveTable = (char*)*(void**)((char*)reader + 8);
        if (waveIndex >= *(unsigned int*)(waveTable + 8))
            return 0;
        unsigned int entryOffset = *(unsigned int*)(waveTable + waveIndex * 4 + 0xC);
        waveEntry = (void*)((unsigned int)entryOffset + (unsigned int)waveTable);
    }
    storeWaveParamRefAddress(waveEntryRef, waveEntry);
    return ReadWaveParam__Q46nw4hbm3snd6detail14WaveFileReaderCFPQ46nw4hbm3snd6detail8WaveDataPCv(waveEntryRef, waveData, fileBase);
}
#pragma pop
extern "C" void* __ct__Q46nw4hbm3snd6detail9WsdPlayerFv(void* this_) {
    /* nw4hbm::snd::detail::WsdPlayer constructor: initializes player state,
       installs the primary and secondary vtables, and sets up the subobject at +0xA8. */
    *(int*)((char*)this_ + 4) = -1;
    *(int*)((char*)this_ + 8) = 0;
    *(int*)((char*)this_ + 0xC) = 0;
    *(void**)this_ = lbl_80327AF4;
    *(void**)((char*)this_ + 0x10) = lbl_80327AF4 + 0x98;
    *(int*)((char*)this_ + 0x14) = 0;
    *(int*)((char*)this_ + 0x18) = 0;
    *((char*)this_ + 0x1D) = 0;
    initSoundParamBlock((char*)this_ + 0xA8);
    *(int*)((char*)this_ + 0xC8) = 0;
    return this_;
}

extern "C" void InitParam__Q46nw4hbm3snd6detail9WsdPlayerFiPCQ56nw4hbm3snd6detail8WsdTrack11WsdCallbackUl(void* player, int trackCount, const void* callback, unsigned long userData) {
    /* Initialize WSD player runtime parameters/tracks/callback state to defaults. */
    float zero = lbl_80561124;
    float one = lbl_80561120;
    *((char*)player + 0x1E) = 0;
    *((char*)player + 0x1F) = 0;
    *((char*)player + 0x20) = 0;
    *((char*)player + 0x21) = 0;
    *((char*)player + 0x1C) = 0;
    *(float*)((char*)player + 0x24) = one;
    *(float*)((char*)player + 0x3C) = one;
    *(float*)((char*)player + 0x28) = zero;
    *(float*)((char*)player + 0x2C) = zero;
    *(float*)((char*)player + 0x34) = zero;
    *(float*)((char*)player + 0x38) = zero;
    *(float*)((char*)player + 0x30) = one;
    *(float*)((char*)player + 0x40) = zero;
    *(int*)((char*)player + 0x44) = 1;
    *(float*)((char*)player + 0x48) = one;
    *(float*)((char*)player + 0x4C) = zero;
    *(float*)((char*)player + 0x50) = zero;
    *(float*)((char*)player + 0x54) = zero;
    *(float*)((char*)player + 0x58) = zero;
    *(float*)((char*)player + 0x6C) = zero;
    *(float*)((char*)player + 0x7C) = zero;
    *(float*)((char*)player + 0x70) = zero;
    *(float*)((char*)player + 0x80) = zero;
    *(float*)((char*)player + 0x74) = zero;
    *(float*)((char*)player + 0x84) = zero;
    *(float*)((char*)player + 0x78) = zero;
    *(float*)((char*)player + 0x88) = zero;
    *(int*)((char*)player + 0xD0) = 0;
    *(int*)((char*)player + 0x8C) = trackCount;
    *((char*)player + 0x90) = 0x40;
    *(const void**)((char*)player + 0x94) = callback;
    *(unsigned long*)((char*)player + 0x98) = userData;
}

extern "C" void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void *, void *);
extern "C" void *GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv(void);
extern "C" void UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(void *, void *);
extern "C" void RegisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(void *, void *);
extern "C" void Close__Q46nw4hbm3snd6detail8WsdTrackFv(void *);
extern "C" void Init__Q46nw4hbm3snd6detail8WsdTrackFPQ46nw4hbm3snd6detail9WsdPlayer(void *, void *);
extern "C" void NWC24Data_SetDataP(void *, const void *, unsigned long);
#pragma push
#pragma use_lmw_stmw off
extern "C" int Prepare__Q46nw4hbm3snd6detail9WsdPlayerFPCviiPCQ56nw4hbm3snd6detail8WsdTrack11WsdCallbackUl(void *player, const void *data, int dataSize, int param, const void *callback, unsigned long userData) {
    /* Prepare the WSD player for playback: if already active, detach/close current track, then initialize params/track with new data and register for dispose callbacks. */
    int savedIrq;
    int nestedIrq;
    savedIrq = OSDisableInterrupts();

    if (*(unsigned char *)((char *)player + 0x1D) != 0) {
        nestedIrq = OSDisableInterrupts();
        if (*(unsigned char *)((char *)player + 0x1F) != 0) {
            if (player == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327CAC, 0x233, lbl_80327C88);
            Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(lbl_8041D4C4, (char *)player + 0x14);
        }
        if (*(unsigned char *)((char *)player + 0x1D) != 0) {
            void *disposeNode = player;
            if (player != 0)
                disposeNode = (char *)player + 8;
            UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(
                GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv(), disposeNode);
        }
        OSRestoreInterrupts(nestedIrq);
        Close__Q46nw4hbm3snd6detail8WsdTrackFv((char *)player + 0x9C);
        *(unsigned char *)((char *)player + 0x1D) = 0;
    }

    InitParam__Q46nw4hbm3snd6detail9WsdPlayerFiPCQ56nw4hbm3snd6detail8WsdTrack11WsdCallbackUl(player, param, callback, userData);
    Init__Q46nw4hbm3snd6detail8WsdTrackFPQ46nw4hbm3snd6detail9WsdPlayer((char *)player + 0x9C, player);
    NWC24Data_SetDataP((void *)((unsigned int)player + 0x9C), data, dataSize);

    void *disposeNode = player;
    if (player != 0)
        disposeNode = (char *)player + 8;
    RegisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(
        GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv(), disposeNode);
    *(unsigned char *)((char *)player + 0x1D) = 1;
    *(unsigned char *)((char *)player + 0x1E) = 1;
    OSRestoreInterrupts(savedIrq);
    return 1;
}
#pragma pop
extern "C" int Start__Q46nw4hbm3snd6detail9WsdPlayerFv(void* player) {
    /* Start the WSD player if prepared (+0x1E): insert its list node (+0x14) at
     * the front of the WSD player list (lbl_8041D4C4), snapshot the
     * EmissionManager tick (+0x6C32) to +0x1C, and mark the player started
     * (+0x1F). Returns 1 on success, 0 if not prepared. */
    if (*((unsigned char*)player + 0x1E) == 0)
        return 0;

    register char* iterator = lbl_8041D4C4 + 4;
    if (player == 0)
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327CAC, 0x233, lbl_80327C88);

    char* slot = iterator;
    Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(
        lbl_8041D4C4, (void**)&slot, (char*)player + 0x14);
    *((unsigned char*)player + 0x1C) =
        *((unsigned char*)GetInstance__Q46nw4hbm3snd6detail9AxManagerFv() + 0x6C32);
    *((unsigned char*)player + 0x1F) = 1;
    return 1;
}

/* Stop the WSD player: if active (+0x1D), remove it from the player list
 * (lbl_8041D4C4, LinkList node at +0x14) when linked (+0x1F), unregister its
 * dispose callback (+8), close its track at +0x9C, and clear the active flag. */
extern "C" void Stop__Q46nw4hbm3snd6detail9WsdPlayerFv(void* player) {
    extern char lbl_80327C88[];
    extern char lbl_80327CAC[];
    extern char lbl_8041D4C4[];
    extern void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void*, void*);
    extern void* GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv(void);
    extern void UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(void*, void*);
    extern void Close__Q46nw4hbm3snd6detail8WsdTrackFv(void*);
    int savedIrq;
    void* disposeNode;
    void* manager;
    if (*((unsigned char*)player + 0x1D) == 0)
        return;
    savedIrq = OSDisableInterrupts();
    if (*((unsigned char*)player + 0x1F) != 0) {
        if (player == 0)
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327CAC, 0x233, lbl_80327C88);
        Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(lbl_8041D4C4, (char*)player + 0x14);
    }
    if (*((unsigned char*)player + 0x1D) != 0) {
        disposeNode = player;
        if (player != 0)
            disposeNode = (char*)player + 8;
        manager = GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv();
        UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(manager, disposeNode);
    }
    OSRestoreInterrupts(savedIrq);
    Close__Q46nw4hbm3snd6detail8WsdTrackFv((char*)player + 0x9C);
    *((unsigned char*)player + 0x1D) = 0;
}

extern "C" void PauseAllChannel__Q46nw4hbm3snd6detail8WsdTrackFb(void *, unsigned char);
// Pause or resume all tracks owned by this WsdPlayer.
extern "C" void Pause__Q46nw4hbm3snd6detail9WsdPlayerFb(void *player, unsigned char pause) {
    int irqState;
    irqState = OSDisableInterrupts();
    *(unsigned char *)((char *)player + 0x20) = pause;
    PauseAllChannel__Q46nw4hbm3snd6detail8WsdTrackFb((char *)player + 0x9C, pause);
    OSRestoreInterrupts(irqState);
}

extern "C" void SetVolume__Q46nw4hbm3snd6detail9SeqPlayerFf_80100820(void *self, float volume) {
    /* Set the WSD player's volume (offset 0x24), asserting it is non-negative. */
    if (!(volume >= 0.0f)) Panic__Q26nw4hbm2dbFPCciPCce((const char *)lbl_80327930, 0xFA, (const char *)lbl_80327944);
    unsigned int interruptLevel = OSDisableInterrupts();
    *(float *)((unsigned char *)self + 0x24) = volume;
    OSRestoreInterrupts(interruptLevel);
}

extern "C" void SetVolume__Q46nw4hbm3snd6detail9SeqPlayerFf_80100894(void *self, float volume) {
    /* Set the WSD player's pitch (offset 0x3C), asserting it is non-negative. */
    if (!(volume >= 0.0f))
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x101, lbl_8032796C);
    int interruptState = OSDisableInterrupts();
    *(float *)((char *)self + 0x3C) = volume;
    OSRestoreInterrupts(interruptState);
}

/* WsdPlayer::SetPan: store mExtPan (+0x28) atomically with interrupts disabled. */ extern "C" void setWsdPlayerPanAtomic(void* wsdPlayer, float pan) {
    /* Set the float field at offset 0x28 of object with interrupts disabled. */
    int level = OSDisableInterrupts();
    *(float*)((char*)wsdPlayer + 0x28) = pan;
    OSRestoreInterrupts(level);
}

/* WsdPlayer::SetSurroundPan: store mExtSurroundPan (+0x2C) atomically with interrupts disabled. */ extern "C" void setWsdPlayerSurroundPanAtomic(void* wsdPlayer, float surroundPan) {
    /* Set the SeqPlayer float parameter at offset 0x2C with interrupts disabled. */
    OSDisableInterrupts();
    *(float*)((char*)wsdPlayer + 0x2C) = surroundPan;
    ((void (*)(void))OSRestoreInterrupts)();
}

/* WsdPlayer::SetPan2: store mExtPan2 (+0x34) atomically with interrupts disabled. */ extern "C" void setWsdPlayerPan2Atomic(void* obj, float value) {
    /* Set the float field at offset 0x34 under interrupt disable. */
    int interruptLevel = OSDisableInterrupts();
    *(float*)((char*)obj + 0x34) = value;
    OSRestoreInterrupts(interruptLevel);
}

/* WsdPlayer::SetSurroundPan2: store mExtSurroundPan2 (+0x38) atomically with interrupts disabled. */
extern "C" void setWsdPlayerSurroundPan2Atomic(void* wsdPlayer, float surroundPan2) {
    int level = OSDisableInterrupts();
    *(float*)((char*)wsdPlayer + 0x38) = surroundPan2;
    OSRestoreInterrupts(level);
}

/* nw4hbm::snd::detail::WsdPlayer::SetLpfFreq: set mExtLpfFreq (+0x40) with interrupts disabled. */ extern "C" void setWsdPlayerLpfFreqAtomic(void* wsdPlayer, float lpfFreq) {
    /* Set the float field at offset 0x40 on this player with interrupts disabled. */
    int level = OSDisableInterrupts();
    *(float*)((char*)wsdPlayer + 0x40) = lpfFreq;
    OSRestoreInterrupts(level);
}

/* nw4hbm::snd::detail::WsdPlayer::SetMainSend: store the main-out send level
 * (mMainSend, +0x4C) atomically with interrupts disabled. */
extern "C" void SetMainSend__Q46nw4hbm3snd6detail9WsdPlayerFf(void* wsdPlayer, float send) {
    int level = OSDisableInterrupts();
    *(float*)((char*)wsdPlayer + 0x4C) = send;
    OSRestoreInterrupts(level);
}

/* nw4hbm::snd::detail::WsdPlayer::GetMainSend: read back the main-out send
 * level (mMainSend, +0x4C). */
extern "C" float GetMainSend__Q46nw4hbm3snd6detail9WsdPlayerCFv(void* wsdPlayer) {
    return *(float*)((char*)wsdPlayer + 0x4C);
}

extern "C" void SetFxSend__Q46nw4hbm3snd6detail9WsdPlayerFQ36nw4hbm3snd6AuxBusf(void *arg0, int arg1, float arg2) {
    /* Set FX send for the given aux bus (0..2) or panic if out of range. */
    extern char lbl_80327930[];
    extern char lbl_80327994[];
    int isValidBus = arg1 >= 0 && arg1 < 3;

    if (!isValidBus) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x13F, lbl_80327994, arg1, 0, 3);
    }
    *(float *)((char *)arg0 + arg1 * 4 + 0x50) = arg2;
}

extern "C" float GetFxSend__Q46nw4hbm3snd6detail9SeqPlayerCFQ36nw4hbm3snd6AuxBus_80100B24(void* self, int auxBus) {
    /* Returns the FX send level for the given auxiliary bus on this sequence player. */
    int isValidBus = auxBus >= 0 && auxBus < 3;
    if (!isValidBus)
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x145, lbl_80327994, auxBus, 0, 3);
    return *(float*)((char*)self + auxBus * 4 + 0x50);
}

/* WsdPlayer: store the integer field at +0x44 (between mExtLpfFreq +0x40 and mMainSend +0x4C) atomically with interrupts disabled. */
extern "C" void setWsdPlayerField44Atomic(void* wsdPlayer, int value) {
    int irqState = OSDisableInterrupts();
    *(int*)((char*)wsdPlayer + 0x44) = value;
    OSRestoreInterrupts(irqState);
}

/* Return the integer field at offset 0x44 of this WsdPlayer (set by setWsdPlayerField44Atomic). */
/* WsdPlayer vtable slot 0x7C GetOutputLine: returns mOutputLineFlag (+0x44). */ extern "C" int getWsdPlayerOutputLine(void* wsdPlayer) {
    return *(int*)((char*)wsdPlayer + 0x44);
}

extern "C" char lbl_80327930[];
extern "C" char lbl_80327944[];
extern "C" char lbl_8032796C[];
extern "C" float lbl_80561124;
extern "C" char lbl_80327994[];
extern "C" char lbl_803279CC[];
extern "C" void SetFxSend__Q46nw4hbm3snd6detail9SeqPlayerFQ36nw4hbm3snd6AuxBusf_80100BF4(void* arg0, int arg1, float arg2) {
    /* Set this sequence player's FX send level for an aux bus, with interrupt-safe update. */
    int valid = arg1 >= 0 && arg1 < 4;
    if (!valid) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x157, lbl_803279CC, arg1, 0, 4);
    }
    int level = OSDisableInterrupts();
    *(float*)((char*)arg0 + (arg1 * 4) + 0x5C) = arg2;
    OSRestoreInterrupts(level);
}

extern "C" float GetFxSend__Q46nw4hbm3snd6detail9SeqPlayerCFQ36nw4hbm3snd6AuxBus_80100C90(void* self, int auxBus) {
    /* Get this sequence player's FX send level for an aux bus (0..3). */
    int isValidBus = auxBus >= 0 && auxBus < 4;
    if (!isValidBus) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x15E, lbl_803279CC, auxBus, 0, 4);
    }
    return *(float*)((char*)self + (auxBus * 4) + 0x5C);
}

extern "C" char lbl_80327994[];
/* Set the second FX send value for an aux bus on the sequence player (index 0-3). */
extern "C" void SetFxSend__Q46nw4hbm3snd6detail9SeqPlayerFQ36nw4hbm3snd6AuxBusf_80100D18(void* seqPlayer, int auxBus, float send) {
    int isValidBus = auxBus >= 0 && auxBus < 4;
    if (!isValidBus) Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x164, lbl_803279CC, auxBus, 0, 4);
    int interruptLevel = OSDisableInterrupts();
    *(float*)((char*)seqPlayer + auxBus * 4 + 0x6C) = send;
    OSRestoreInterrupts(interruptLevel);
}

/* Get the second FX send level for an aux bus (0..3) on this sequence player. */
extern "C" float GetFxSend__Q46nw4hbm3snd6detail9SeqPlayerCFQ36nw4hbm3snd6AuxBus_80100DB4(void* self, int auxBus) {
    int isValidBus = auxBus >= 0 && auxBus < 4;
    if (!isValidBus) Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x16B, lbl_803279CC, auxBus, 0, 4);
    return *(float*)((char*)self + auxBus * 4 + 0x6C);
}

/* Set the third FX send value for an aux bus on the sequence player (index 0-3). */
extern "C" void SetFxSend__Q46nw4hbm3snd6detail9SeqPlayerFQ36nw4hbm3snd6AuxBusf_80100E3C(void* seqPlayer, int auxBus, float send) {
    int isValidBus = auxBus >= 0 && auxBus < 4;
    if (!isValidBus) Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x171, lbl_803279CC, auxBus, 0, 4);
    int interruptLevel = OSDisableInterrupts();
    *(float*)((char*)seqPlayer + auxBus * 4 + 0x7C) = send;
    OSRestoreInterrupts(interruptLevel);
}

/* Get the third FX send level for an aux bus (0..3) on this sequence player. */
extern "C" float GetFxSend__Q46nw4hbm3snd6detail9SeqPlayerCFQ36nw4hbm3snd6AuxBus_80100ED8(void* self, int auxBus) {
    int isValidBus = auxBus >= 0 && auxBus < 4;
    if (!isValidBus) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x178, lbl_803279CC, auxBus, 0, 4);
    }
    return *(float*)((char*)self + (auxBus * 4) + 0x7C);
}

/* nw4hbm::snd::detail::WsdPlayer::SetMainOutVolume: set mMainOutVolume (+0x48) with interrupts disabled. */ extern "C" void setWsdPlayerMainOutVolumeAtomic(void* wsdPlayer, float volume) {
    /* Set the float field at offset 0x48 of object with interrupts disabled. */
    int level = OSDisableInterrupts();
    *(float*)((char*)wsdPlayer + 0x48) = volume;
    OSRestoreInterrupts(level);
}

/* Return the float field at offset 0x48 of this WsdPlayer (set by setWsdPlayerMainOutVolumeAtomic). */
/* Returns this WsdPlayer's main-output volume (float at +0x48; set by setWsdPlayerMainOutVolumeAtomic). */ extern "C" float getWsdPlayerMainOutVolume(void* wsdPlayer) {
    return *(float*)((char*)wsdPlayer + 0x48);
}

/* Set the channel priority on this sequence player (0..127). */
extern "C" void SetChannelPriority__Q46nw4hbm3snd6detail9SeqPlayerFi_80100FA8(void* self, int priority) {
    int isValid = priority >= 0 && priority <= 0x7F;
    if (!isValid) {
        Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x18A, "channel priority %d out of range [%d, %d]", priority, 0, 0x7F);
    }
    int interrupts = OSDisableInterrupts();
    *((char*)self + 0x90) = priority;
    OSRestoreInterrupts(interrupts);
}

#pragma push
#pragma use_lmw_stmw off
/* Invalidates this WSD player if its data range falls within [start, end). */
extern "C" void InvalidateData__Q46nw4hbm3snd6detail9WsdPlayerFPCvPCv(void* arg0, const void* arg1, const void* arg2) {
    extern char lbl_80327C88[];
    extern char lbl_80327CAC[];
    extern char lbl_8041D4C4[];
    extern void Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(void*, void*);
    extern void* GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv(void);
    extern void UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(void*, void*);
    extern void Close__Q46nw4hbm3snd6detail8WsdTrackFv(void*);
    int outerIrq;
    int innerIrq;
    void* callbackNode;
    void* manager;
    outerIrq = OSDisableInterrupts();
    if (*((unsigned char*)arg0 + 0x1D) != 0 &&
        (unsigned int)arg1 <= *(unsigned int*)((char*)arg0 + 0x9C) &&
        *(unsigned int*)((char*)arg0 + 0x9C) <= (unsigned int)arg2) {
        innerIrq = OSDisableInterrupts();
        if (*((unsigned char*)arg0 + 0x1F) != 0) {
            if (arg0 == 0)
                Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327CAC, 0x233, lbl_80327C88);
            Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(lbl_8041D4C4, (char*)arg0 + 0x14);
        }
        if (*((unsigned char*)arg0 + 0x1D) != 0) {
            callbackNode = arg0;
            if (arg0 != 0)
                callbackNode = (char*)arg0 + 8;
            manager = GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv();
            UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(manager, callbackNode);
        }
        OSRestoreInterrupts(innerIrq);
        Close__Q46nw4hbm3snd6detail8WsdTrackFv((void*)((unsigned int)arg0 + 0x9C));
        *((unsigned char*)arg0 + 0x1D) = 0;
    }
    OSRestoreInterrupts(outerIrq);
}

#pragma scheduling on
extern "C" char lbl_80327C7C[], lbl_80327C58[];
extern "C" int ParseNextTick__Q46nw4hbm3snd6detail8WsdTrackFPCQ56nw4hbm3snd6detail8WsdTrack11WsdCallbackUlb(void *, int, int, int);
extern "C" void UpdateChannel__Q46nw4hbm3snd6detail8WsdTrackFv(void *);
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
extern "C" void fn_80101130(void)
{
  char *node;
  void *callback;
  char *end;
  register char *strings;
  strings = lbl_80327930;
  node = *((char **) (lbl_8041D4C4 + 4));
  end = lbl_8041D4C4 + 4;
  while (node != end)
  {
    unsigned char *entry;
    entry = (unsigned char *) node;
    node = *((char **) node);
    if (entry == 0)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327C7C, 0x23D, lbl_80327C58);
    }
    unsigned char *track = (0, entry - 0x14);
    if (entry[9] == 0)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x216, strings + 0x148);
    }
    if (track[0x1F] == 0)
    {
      Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327930, 0x217, strings + 0x16C);
    }
    if ((track[0x1D] == 0) || (track[0x1F] == 0))
    {
      goto next;
    }
    if (((track[0x20] != 0) || (track[0x21] != 0)) || ((track[0x1C] == 0) && (((unsigned char *) GetInstance__Q46nw4hbm3snd6detail9AxManagerFv())[0x6C32] != 0)))
    {
      goto update;
    }
    {
      int completed = 0;
      if (ParseNextTick__Q46nw4hbm3snd6detail8WsdTrackFPCQ56nw4hbm3snd6detail8WsdTrack11WsdCallbackUlb(track + 0x9C, *((int *) (track + 0x94)), *((int *) (track + 0x98)), 1) >= 0)
      {
        completed = 1;
      }
      else
      {
        Close__Q46nw4hbm3snd6detail8WsdTrackFv(track + 0x9C);
      }
      if (completed == 0)
      {
        int interruptState;
        interruptState = OSDisableInterrupts();
        if (track[0x1F] != 0)
        {
          if (track == 0)
          {
            Panic__Q26nw4hbm2dbFPCciPCce(lbl_80327CAC, 0x233, lbl_80327C88);
          }
          Erase__Q46nw4hbm2ut6detail12LinkListImplFPQ36nw4hbm2ut12LinkListNode(lbl_8041D4C4, 0x14 + track);
        }
        if (track[0x1D] != 0)
        {
          callback = track;
          if (track != 0)
          {
            callback = track + 8;
          }
          UnregisterDisposeCallback__Q46nw4hbm3snd6detail22DisposeCallbackManagerFPQ46nw4hbm3snd6detail19DisposeCallbackBase(GetInstance__Q46nw4hbm3snd6detail22DisposeCallbackManagerFv(), callback);
        }
        OSRestoreInterrupts(interruptState);
        Close__Q46nw4hbm3snd6detail8WsdTrackFv(track + 0x9C);
        track[0x1D] = 0;
        goto next;
      }
    }
  update:
    UpdateChannel__Q46nw4hbm3snd6detail8WsdTrackFv(track + 0x9C);
  next:
    ;
  }
}
#pragma pop
extern "C" char lbl_80327C58[];
extern "C" char lbl_80327C7C[];
extern "C" char lbl_80327AC4[];
extern "C" char lbl_80327CAC[];
extern "C" char lbl_80327C88[];
extern "C" void* GetInstance__Q46nw4hbm3snd6detail9AxManagerFv(void);
extern "C" void Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(void*, void**, void*);
extern "C" void PauseAllChannel__Q46nw4hbm3snd6detail8WsdTrackFb(void*, unsigned char);
extern "C" char lbl_8041D4C4[];
#pragma push
#pragma use_lmw_stmw off
#pragma opt_lifetimes off
/* Stop every WsdPlayer in the global sPlayerList, then assert the list is empty.
 * Each list node sits at +0x14 inside its player, so the player is 0x14 bytes
 * before the node; the list's own node ends the walk. */
extern "C" void StopAllPlayers__Q46nw4hbm3snd6detail9SeqPlayerFv_80101300(void) {
    #define wsdPlayerList lbl_8041D4C4       /* nw4hbm::ut::LinkList sPlayerList */
    #define linkListH lbl_80327C7C           /* "LinkList.h" */
    #define nullPointerMsg lbl_80327C58      /* "NW4HBM:Pointer must not be NULL (p)" */
    #define wsdPlayerCpp lbl_80327930        /* "snd_WsdPlayer.cpp" */
    #define listNotEmptyMsg lbl_80327AC4     /* "NW4HBM:Failed assertion sPlayerList.IsEmpty()" */
    class PlayerVTable {
    public:
        virtual void Dummy0();
        virtual void Dummy1();
        virtual void Stop();
    };
    struct Iter { void* node; };
    Iter begin;                                  /* LinkList::GetBeginIter() */
    begin.node = *(void**)&wsdPlayerList[0x04];  /* the list's first node */
    Iter it = begin;
    /* Holding the end node through a reference keeps the list base out of a
     * callee-saved register across the loop. */
    struct EndWrap { void* e; } sentinel;
    sentinel.e = (void*)&wsdPlayerList[0x04];
    void*& end = sentinel.e;
    while (it.node != end) {
        void* node = it.node;
        it.node = *(void**)it.node;              /* ++it */
        if (node == 0)                           /* *it */
            Panic__Q26nw4hbm2dbFPCciPCce((const char*)linkListH, 0x23D, (const char*)nullPointerMsg);
        ((PlayerVTable*)((char*)node - 0x14))->Stop(); /* player at +0x14 */
    }
    if (*(int*)&wsdPlayerList[0] != 0)           /* !sPlayerList.IsEmpty() */
        Panic__Q26nw4hbm2dbFPCciPCce((const char*)wsdPlayerCpp, 0x24D, (const char*)listNotEmptyMsg);
    #undef wsdPlayerList
    #undef linkListH
    #undef nullPointerMsg
    #undef wsdPlayerCpp
    #undef listNotEmptyMsg
}
#pragma pop
/* No-op virtual method in the sound player subsystem. Reached through a
 * this-adjusting thunk (soundNoopVirtualThunk); it has an empty body and just returns. */
/* No-op virtual override in the nw4hbm WsdPlayer class; reached through soundNoopVirtualThunk, empty body, just returns. */ /* No-op virtual override in the nw4hbm sound library; does nothing. */ /* No-op virtual override in the nw4hbm sound library; does nothing. */ extern "C" void wsdPlayerNoopOverride(void) {
    return;
}

/* WsdPlayer::GetLpfFreq: return the external low-pass-filter frequency at +0x40
 * (the field setWsdPlayerLpfFreqAtomic stores). */
extern "C" float getWsdPlayerLpfFreq(void *wsdPlayer) {
    return *(float *)((char *)wsdPlayer + 0x40);
}

/* Return the WsdPlayer's mExtSurroundPan2 (+0x38), the surround-pan value set
 * by SetSurroundPan2 (setWsdPlayerSurroundPan2Atomic). */
/* WsdPlayer vtable slot 0x58 GetSurroundPan2: returns mExtSurroundPan2 (+0x38). */ extern "C" float getWsdPlayerSurroundPan2(void* wsdPlayer) {
    return *(float*)((char*)wsdPlayer + 0x38);
}

/* Returns this WsdPlayer's pan2 float (+0x34; the field setWsdPlayerPan2Atomic sets). */ extern "C" float getWsdPlayerPan2(void* wsdPlayer) {
    /* Return the sound player's float parameter at +0x34 (the field setWsdPlayerPan2Atomic sets). */
    return *(float*)((char*)wsdPlayer + 0x34);
}

/* Returns this WsdPlayer's surround-pan float (+0x2C; the field setWsdPlayerSurroundPanAtomic sets). */ extern "C" float getWsdPlayerSurroundPan(void* wsdPlayer) {
    /* Return the sound player's float parameter at +0x2C. */
    return *(float*)((char*)wsdPlayer + 0x2C);
}

/* WsdPlayer vtable slot 0x4C GetPan: returns mExtPan (+0x28). */ extern "C" float getWsdPlayerPan(void* wsdPlayer) {
    /* Return the sound player's float parameter at +0x28 (the field setWsdPlayerPanAtomic sets). */
    return *(float*)((char*)wsdPlayer + 0x28);
}

/* Returns this WsdPlayer's volume (float at +0x3C; set by SeqPlayer::SetVolume). */ extern "C" float getWsdPlayerVolume(void* wsdPlayer) {
    /* Return the sound player's volume (float at +0x3C, set by SeqPlayer::SetVolume). */
    return *(float*)((char*)wsdPlayer + 0x3C);
}

/* Returns this WsdPlayer's float field at +0x24 (byte 36; initialized to 1.0 by WsdPlayer::InitParam). */ extern "C" float getWsdPlayerField36(void* wsdPlayer) {
    /* Return the sound player's float parameter at +0x24 (init 1.0 in WsdPlayer::InitParam). */
    return *(float*)((char*)wsdPlayer + 0x24);
}

/* Return the WsdPlayer's pause flag (u8 mPauseFlag at +0x20) as bool. */ extern "C" int isWsdPlayerPaused(void* p_player) {
    /* Return the boolean flag stored at offset 0x20 of the sound player. */
    return *((unsigned char*)p_player + 0x20) != 0;
}

/* Return whether the WSD player is prepared (byte flag at +0x1E). */
/* Return 1 if this WSD player's prepared flag (byte +0x1E, WsdPlayer::mPreparedFlag) is set, else 0. */ extern "C" int isWsdPlayerPrepared(void* wsdPlayer) {
    return *((unsigned char*)wsdPlayer + 0x1E) != 0;
}

/* Return nonzero when this WsdPlayer's started flag (WsdPlayer::mStartedFlag, byte +0x1F) is set. */ extern "C" int isWsdPlayerStarted(void* wsdPlayer) {
    /* Return the boolean flag stored at offset 0x1F of the sound player. */
    return *((unsigned char*)wsdPlayer + 0x1F) != 0;
}

/* Return the WsdPlayer's active flag (u8 mActiveFlag at +0x1D) as bool. */ extern "C" int isWsdPlayerActive(void* p_player) {
    /* Return the boolean flag stored at offset 0x1D of the sound player. */
    return *((unsigned char*)p_player + 0x1D) != 0;
}
extern "C" int storeWaveParamRefAddress(void*, const void*);
extern "C" int ReadWaveParam__Q46nw4hbm3snd6detail14WaveFileReaderCFPQ46nw4hbm3snd6detail8WaveDataPCv(void*, void*, const void*);
extern "C" char lbl_80327AF4[];
extern "C" void initSoundParamBlock(void*);
extern "C" float lbl_80561120;
#pragma push
#pragma use_lmw_stmw off
