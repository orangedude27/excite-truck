// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned int lbl_8055D7F0;
extern unsigned int lbl_8055D7F4;
extern unsigned int lbl_8055D7F8;
extern unsigned char *lbl_8055D7FC;
extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int);
extern int OSDisableInterrupts(void);
extern double cos(double);
extern double mslSqrt(float);
extern float lbl_80560AEC;
extern float lbl_80560AF0;
extern float lbl_80560AF4;
extern float lbl_80560AF8;
extern float lbl_80560AFC;
/* Set an SPU voice's type word (+0x14A) and raise the parameter-block update flag (sync bit 0x8), with interrupts masked. */ void spuSetVoiceType(void *voice, short type) {
    /* Set the voice's type/field at 0x14A and flag the parameter block for update (bit 0x8),
       with interrupts disabled. */
    int irqState;
    irqState = OSDisableInterrupts();
    *(short *)((char *)voice + 0x14A) = type;
    *(unsigned int *)((char *)voice + 0x1C) |= 8;
    OSRestoreInterrupts(irqState);
}

#pragma opt_strength_reduction on
void fn_80033584(void *arg0, void *arg1)
{
  short state;
  unsigned int flags = 0;
  unsigned short *out = (unsigned short *) (((char *) arg0) + 0x14C);
  unsigned short *in = (unsigned short *) arg1;
  unsigned short v;
  state = OSDisableInterrupts();
  v = in[0]; out[0] = v;
  if (v)
  {
    flags |= 0x1;
  }
  {
    unsigned short *d = out + 1;
    unsigned short *s = in + 2;
    v = in[1]; d[0] = v;
    if (v)
    {
      flags |= 0x5;
    }
    v = s[0]; d[1] = v;
    if (v)
    {
      flags |= 0x2;
    }
    v = s[1]; d[2] = v;
    if (v)
    {
      flags |= 0x6;
    }
    v = s[2]; d[3] = v;
    if (v)
    {
      flags |= 0x10000;
    }
    v = s[3]; d[4] = v;
    if (v)
    {
      flags |= 0x50000;
    }
    v = s[4]; d[5] = v;
    if (v)
    {
      flags |= 0x20000;
    }
    v = s[5]; d[6] = v;
    if (v)
    {
      flags |= 0x60000;
    }
    v = s[6]; d[7] = v;
    if (v)
    {
      flags |= 0x200000;
    }
    v = s[7]; d[8] = v;
    if (v)
    {
      flags |= 0xA00000;
    }
    v = s[8]; d[9] = v;
    if (v)
    {
      flags |= 0x400000;
    }
    v = s[9]; d[10] = v;
    if (v)
    {
      flags |= 0xC00000;
    }
    v = s[10]; d[11] = v;
    if (v)
    {
      flags |= 0x04000000;
    }
    v = s[11]; d[12] = v;
    if (v)
    {
      flags |= 0x14000000;
    }
    v = s[12]; d[13] = v;
    if (v)
    {
      flags |= 0x08000000;
    }
    v = s[13]; d[14] = v;
    if (v)
    {
      flags |= 0x18000000;
    }
    v = s[14]; d[15] = v;
    if (v)
    {
      flags |= 0x8;
    }
    v = s[15]; d[16] = v;
    if (v)
    {
      flags |= 0x18;
    }
    v = s[16]; d[17] = v;
    if (v)
    {
      flags |= 0x80000;
    }
    v = s[17]; d[18] = v;
    if (v)
    {
      flags |= 0x180000;
    }
    v = s[18]; d[19] = v;
    if (v)
    {
      flags |= 0x01000000;
    }
    v = s[19]; d[20] = v;
    if (v)
    {
      flags |= 0x03000000;
    }
    v = s[20]; d[21] = v;
    if (v)
    {
      flags |= 0x20000000;
    }
    v = s[21]; d[22] = v;
    if (v)
    {
      flags |= 0x60000000;
    }
  }
  *((unsigned int *) (((char *) arg0) + 0x144)) = flags;
  *((unsigned int *) (((char *) arg0) + 0x1C)) |= 0x12;
  OSRestoreInterrupts(state);
}
/* Sets a voice's volume delta (u16) and pitch delta (s16 at +0x1AE) and marks the voice for update, with interrupts masked. */ void AXSetVoiceVolumeDelta(void *voice, void *delta) {
    int savedIrq;
    /* Copies a 4-byte value into object fields 0x1AC/0x1AE and sets the update flag, with interrupts disabled. */
    savedIrq = OSDisableInterrupts();
    *(unsigned short *)((char *)voice + 0x1AC) = *(unsigned short *)delta;
    *(short *)((char *)voice + 0x1AE) = *(short *)((char *)delta + 2);
    *(unsigned int *)((char *)voice + 0x1C) |= 0x200;
    OSRestoreInterrupts(savedIrq);
}

/* AXPBADDR.format values that select the ADPCM coefficient block of a voice. */
#define AX_SAMPLE_FORMAT_ADPCM 10
#define AX_SAMPLE_FORMAT_PCM_S16 25

/* Point an AX voice at a new sample: latch the 16-byte address block of `addr`
 * into the voice's address buffer, reset its ADPCM coefficient history and, when
 * the sample is ADPCM or 16-bit PCM, clear the coefficient block (seeding the
 * matching predictor/history word), then flag the voice for a format update.
 * Runs with interrupts disabled because the DSP reads these blocks. */
void AXSetVoiceSampleAddress(void *voice, void *addr) {
    int level;
    unsigned short format;
    level = OSDisableInterrupts();
    *(unsigned int *)((unsigned char *)voice + 0x1B0) = *(unsigned int *)((unsigned char *)addr + 0x0);
    *(unsigned int *)((unsigned char *)voice + 0x1B4) = *(unsigned int *)((unsigned char *)addr + 0x4);
    *(unsigned int *)((unsigned char *)voice + 0x1B8) = *(unsigned int *)((unsigned char *)addr + 0x8);
    *(unsigned int *)((unsigned char *)voice + 0x1BC) = *(unsigned int *)((unsigned char *)addr + 0xC);
    format = *(unsigned short *)((unsigned char *)addr + 2);
    switch (format) {
    case 0:
        break;
    case AX_SAMPLE_FORMAT_ADPCM:
        *(unsigned int *)((unsigned char *)voice + 0x1C0) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1C4) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1C8) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1CC) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1D0) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1D4) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1D8) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1DC) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1E0) = 0x08000000;
        *(unsigned int *)((unsigned char *)voice + 0x1E4) = 0;
        break;
    case AX_SAMPLE_FORMAT_PCM_S16:
        *(unsigned int *)((unsigned char *)voice + 0x1C0) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1C4) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1C8) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1CC) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1D0) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1D4) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1D8) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1DC) = 0;
        *(unsigned int *)((unsigned char *)voice + 0x1E0) = 0x01000000;
        *(unsigned int *)((unsigned char *)voice + 0x1E4) = 0;
        break;
    }
    *(unsigned int *)((unsigned char *)voice + 0x1C) = (*(unsigned int *)((unsigned char *)voice + 0x1C) & 0xFFFF0FFF) | 0x10000 | 0x800;
    OSRestoreInterrupts(level);
}

/* Copy a 40-byte AXPBADPCM block (coefficients, gain, pred_scale, yn1/yn2) into the voice's parameter block at +0x1C0 and set AX_PBSYNC_ADPCM (0x10000); interrupts are disabled because the DSP reads the block. */
void AXSetVoiceAdpcmParams(void *vpb, void *adpcm) {
    int state;
    state = OSDisableInterrupts();
    *(unsigned int *)((char *)vpb + 0x1C0) = *(unsigned int *)adpcm;
    *(unsigned int *)((char *)vpb + 0x1C4) = *(unsigned int *)((char *)adpcm + 4);
    *(unsigned int *)((char *)vpb + 0x1C8) = *(unsigned int *)((char *)adpcm + 8);
    *(unsigned int *)((char *)vpb + 0x1CC) = *(unsigned int *)((char *)adpcm + 0xC);
    *(unsigned int *)((char *)vpb + 0x1D0) = *(unsigned int *)((char *)adpcm + 0x10);
    *(unsigned int *)((char *)vpb + 0x1D4) = *(unsigned int *)((char *)adpcm + 0x14);
    *(unsigned int *)((char *)vpb + 0x1D8) = *(unsigned int *)((char *)adpcm + 0x18);
    *(unsigned int *)((char *)vpb + 0x1DC) = *(unsigned int *)((char *)adpcm + 0x1C);
    *(unsigned int *)((char *)vpb + 0x1E0) = *(unsigned int *)((char *)adpcm + 0x20);
    *(unsigned int *)((char *)vpb + 0x1E4) = *(unsigned int *)((char *)adpcm + 0x24);
    *(unsigned int *)((char *)vpb + 0x1C) |= 0x10000;
    OSRestoreInterrupts(state);
}

/* Copy an AXPBSRC parameter block into the voice's SRC fields (0x1E8) with interrupts disabled, then flag the voice's SRC for re-sync (bit 0x20000). */ void AXSetVoiceSrcParams(void *vpb, void *src) {
    /* Copy AXPBSRC parameters into the voice's parameter block and mark SRC sync. */
    int savedInterruptState;
    savedInterruptState = OSDisableInterrupts();
    *(unsigned short *)((char *)vpb + 0x1E8) = *(unsigned short *)src;
    *(unsigned short *)((char *)vpb + 0x1EA) = *(unsigned short *)((char *)src + 2);
    *(unsigned short *)((char *)vpb + 0x1EC) = *(unsigned short *)((char *)src + 4);
    *(unsigned short *)((char *)vpb + 0x1EE) = *(unsigned short *)((char *)src + 6);
    *(unsigned short *)((char *)vpb + 0x1F0) = *(unsigned short *)((char *)src + 8);
    *(unsigned short *)((char *)vpb + 0x1F2) = *(unsigned short *)((char *)src + 0xA);
    *(unsigned short *)((char *)vpb + 0x1F4) = *(unsigned short *)((char *)src + 0xC);
    *(unsigned int *)((char *)vpb + 0x1C) = (*(unsigned int *)((char *)vpb + 0x1C) & 0xFFFBFFFF) | 0x20000;
    OSRestoreInterrupts(savedInterruptState);
}

extern float sFloat65536;
extern unsigned int __cvt_fp2unsigned(float);
/* AXSetVoiceTempo: store the voice's playback ratio (tempo) as 16.16 fixed point
   in its parameter block's SRC ratio halves, and flag the tempo so the mixer
   re-applies it; the block is shared with the audio thread, so interrupts are
   disabled for the whole update. */
void AXSetVoiceTempo(void *paramBlock, float tempo) {
    struct AXPB {
        char header[0x1C];      /* voice state, sample address, ... */
        unsigned int reinit;    /* 0x1C: which parameters to re-apply */
        char blocks[0x1C8];     /* mixer, depop, address and ADPCM blocks */
        unsigned short ratioHi; /* 0x1E8: SRC ratio, whole-number part */
        unsigned short ratioLo; /* 0x1EA: SRC ratio, fraction part */
    };
    #define pb ((struct AXPB *)paramBlock)

    int state;
    unsigned int ratio;
    state = OSDisableInterrupts();
    ratio = __cvt_fp2unsigned(sFloat65536 * tempo);
    pb->ratioLo = ratio;
    pb->ratioHi = ratio >> 16;
    pb->reinit |= 0x40000;
    OSRestoreInterrupts(state);
    #undef pb
}

/* axSetVoiceAdpcmLoop: copy the ADPCM loop restart state (loop_pred_scale,
 * loop_yn1, loop_yn2 - the AXPBADPCMLOOP block at +0x1F6) into the voice's
 * parameter block and flag that block for re-sync (0x80000). Interrupts are
 * disabled because the DSP reads the block. */
void axSetVoiceAdpcmLoop(void *paramBlock, void *loopState) {
    int savedInterruptState;
    unsigned short *loop = (unsigned short *)loopState;

    savedInterruptState = OSDisableInterrupts();
    *(unsigned short *)((char *)paramBlock + 0x1F6) = loop[0];
    *(unsigned short *)((char *)paramBlock + 0x1F8) = loop[1];
    *(unsigned short *)((char *)paramBlock + 0x1FA) = loop[2];
    *(unsigned int *)((char *)paramBlock + 0x1C) |= 0x80000;
    OSRestoreInterrupts(savedInterruptState);
}

/* Copy four filter coefficient halfwords into the AX voice parameter block and
 * mark the filter coefficients for re-sync, with interrupts disabled. */
/* Copy four LPF coefficient halfwords into the AX voice parameter block and set its re-sync flag, with interrupts disabled. */ void axUpdateLpfCoefficients(void *paramBlock, void *coeffs) {
    int state = OSDisableInterrupts();
    *(unsigned short *)((char *)paramBlock + 0x1FC) = *(unsigned short *)coeffs;
    *(unsigned short *)((char *)paramBlock + 0x1FE) = *(unsigned short *)((char *)coeffs + 2);
    *(unsigned short *)((char *)paramBlock + 0x200) = *(unsigned short *)((char *)coeffs + 4);
    *(unsigned short *)((char *)paramBlock + 0x202) = *(unsigned short *)((char *)coeffs + 6);
    *(unsigned int *)((char *)paramBlock + 0x1C) |= 0x100000;
    OSRestoreInterrupts(state);
}

/* Set the AX voice's LPF coefficients (a0, b0 at +0x200/+0x202 of the parameter
 * block) and flag them for re-sync; interrupts are off because the DSP reads it. */
void axSetVoiceLpfCoefs(void *vpb, short a0, short b0) {
    int state = OSDisableInterrupts();
    *(short *)((char *)vpb + 0x200) = a0;
    *(short *)((char *)vpb + 0x202) = b0;
    *(unsigned int *)((char *)vpb + 0x1C) |= 0x00200000;
    OSRestoreInterrupts(state);
}

void AXGetLpfCoefs(unsigned int arg0, short *arg1, short *arg2)
{
  float angle = (lbl_80560AF0 * ((float) arg0)) / lbl_80560AF4;
  float input = (float) arg0;
  float c = (float) cos((double) angle);
  float t = lbl_80560AEC - c;
  float v = (float) mslSqrt((t * t) - lbl_80560AF8);
  short coef = (short) (lbl_80560AFC * (-(v - t)));
  *arg2 = coef;
  *arg1 = 0x7fff - ((unsigned short) coef);
}
void AXSetVoiceRemoteMixEnable(void *voice, short enable) {
    /* Set the voice's remote-mix enable flag at +0x20C and mark remote-mix for reinit (0x01000000), with interrupts disabled. */
    int savedInterruptState = OSDisableInterrupts();
    *(short *)((char *)voice + 0x20C) = enable;
    *(unsigned int *)((char *)voice + 0x1C) |= 0x01000000;
    OSRestoreInterrupts(savedInterruptState);
}

#pragma opt_strength_reduction off
void fn_80033CD8(void *arg0, void *arg1)
{
  int state;
  unsigned short flags = 0;
  unsigned short *in = (unsigned short *) arg1;
  unsigned short *out = (unsigned short *) (((char *) arg0) + 0x210);
  unsigned short v;
  state = (((OSDisableInterrupts() & 0xFF) & 0xFF) & 0xFF) & 0xFF;
  v = in[0]; out[0] = v;
  if (v)
  {
    flags |= 0x1;
  }
  {
    register unsigned short *d = out + 1;
    register unsigned short *s = in + 2;
    v = in[1]; d[0] = v;
    if (v)
    {
      flags |= 0x2;
    }
    v = s[0]; d[1] = v;
    if (v)
    {
      flags |= 0x4;
    }
    v = s[1]; d[2] = v;
    if (v)
    {
      flags |= 0x8;
    }
    v = s[2]; d[3] = v;
    if (v)
    {
      flags |= 0x10;
    }
    v = s[3]; d[4] = v;
    if (v)
    {
      flags |= 0x20;
    }
    v = s[4]; d[5] = v;
    if (v)
    {
      flags |= 0x40;
    }
    v = s[5]; d[6] = v;
    if (v)
    {
      flags |= 0x80;
    }
    v = s[6]; d[7] = v;
    if (v)
    {
      flags |= 0x100;
    }
    v = s[7]; d[8] = v;
    if (v)
    {
      flags |= 0x200;
    }
    v = s[8]; d[9] = v;
    if (v)
    {
      flags |= 0x400;
    }
    v = s[9]; d[10] = v;
    if (v)
    {
      flags |= 0x800;
    }
    v = s[10]; d[11] = v;
    if (v)
    {
      flags |= 0x1000;
    }
    v = s[11]; d[12] = v;
    if (v)
    {
      flags |= 0x2000;
    }
    v = s[12]; d[13] = v;
    if (v)
    {
      flags |= 0x4000;
    }
    v = s[13]; d[14] = v;
    if (v)
    {
      flags |= 0x8000;
    }
  }
  *((unsigned short *) (((char *) arg0) + 0x20e)) = flags;
  *((unsigned int *) (((char *) arg0) + 0x1c)) |= 0x06000000;
  OSRestoreInterrupts(state);
}
void *__AXGetCurrentProfile(void)
{
  /* Round-robin: return the current 0x38-byte AX profile and advance the index; null when profiling is disabled. */
  unsigned char *profile;
  unsigned int index;
  int offset;
  if (lbl_8055D7F0 != 0)
  {
    index = lbl_8055D7F4;
    profile = lbl_8055D7FC;
    offset = index * 0x38;
    profile = profile + offset;
    lbl_8055D7F4 = (index + 1) % lbl_8055D7F8;
    return profile;
  }
  return 0;
}

