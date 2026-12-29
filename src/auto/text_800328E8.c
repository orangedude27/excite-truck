// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <revolution/AX/AXVPB.h>

extern void *lbl_8055D7E0;
extern unsigned char lbl_80363C60[];
extern unsigned char lbl_80368460[];
extern unsigned char lbl_8036C460[];
extern unsigned char lbl_8036D460[];
extern unsigned int lbl_802FED20[];
extern int lbl_8055D7E4;
extern unsigned int lbl_8055D7E8;
extern void DCInvalidateRange(void *, unsigned int);
extern void DCFlushRange(void *, unsigned int);
extern int getCCMessageItemCount(void);
extern void *TRKReadBuffer_ui8(int);
extern void __AXDepopVoice(void *);
extern void *memcpy(void *, const void *, unsigned int);
typedef struct { unsigned char b[0x120]; } Block120;
typedef struct { unsigned char b[0x30]; } Block30;
typedef struct { int w[0x48]; } Words120;
typedef struct { int w[0xC]; } Words30;
extern void fn_800328F0(void *);
extern void TRKAppendBuffer(void *);

/* This stretch of main is the game's AX voice-parameter-block sync, the SDK's
 * AXVPB.c: the DSP reads the AXPB array below, the game stages each voice's
 * settings in its AXVPB, and __AXSyncPBs() copies them across once per audio
 * frame.  The names the map gave these globals and helpers come from
 * MetroTRK, not from what they do, so they are given their AX names here. */
#define __AXPBs               ((AXPB *)lbl_80363C60) /* AXPB[AX_NUM_VOICES] */
#define __AXItdBuffers        lbl_8036C460     /* AX_ITD_BUFFER_SIZE per voice */
#define __AXAuxBuffers        lbl_80368460     /* AX_AUX_BUFFER_SIZE per voice */
#define __AXMixerCtrlCycles   lbl_802FED20     /* cycles per mixer-control group */
#define __AXNumVoices         lbl_8055D7E0     /* PBs copied: AXPROFILE.numVoices */
#define __AXDspCycles         lbl_8055D7E4     /* cycles the last frame will need */
#define __AXMaxDspCycles      lbl_8055D7E8     /* budget: SI clock / 667 */
#define __AXGetStackHead      TRKReadBuffer_ui8 /* head of a priority's voice stack */
#define __AXPushCallbackStack TRKAppendBuffer  /* queue a voice for its callback */
#define __AXUpdatePB          fn_800328F0      /* vpb->pb -> DSP PB, per vpb->sync */
#define __AXGetMixCycles      getCCMessageItemCount      /* mixer command list's cycles */

/* Return __AXNumVoices: the number of AX voice parameter blocks copied this frame. */
/* Return the number of AX voice parameter blocks synced into the DSP this audio frame (__AXNumVoices). */ void* AXGetNumVoices(void) {
    return __AXNumVoices;
}

#pragma cplusplus off
void fn_800328F0(void *arg0) {
    unsigned char *p = (unsigned char *)arg0;
    unsigned char *src;
    unsigned char *dst;
    unsigned int flags;
    unsigned int n;
    unsigned int *cs;
    unsigned int *cd;
    int *z;

    dst = p + 0x138;
    lbl_8055D7E0 = (void *)((unsigned int)lbl_8055D7E0 + 1);
    flags = *(unsigned int *)(p + 0x1C);
    src = lbl_80363C60 + *(int *)(p + 0x18) * 0x120;
    if (flags == 0) {
        *(unsigned short *)(dst + 0x10) = *(unsigned short *)(src + 0x10);
        *(unsigned short *)(dst + 0x74) = *(unsigned short *)(src + 0x74);
        *(unsigned short *)(dst + 0x84) = *(unsigned short *)(src + 0x84);
        *(unsigned short *)(dst + 0x86) = *(unsigned short *)(src + 0x86);
        return;
    }
    if (flags & 0x80000000) {
        memcpy(src, dst, 0x120);
        n = *(unsigned int *)(p + 0x28);
        if (n != 0) {
            cs = (unsigned int *)(p + 0x34);
            cd = (unsigned int *)(lbl_80368460 + (*(int *)(p + 0x18) << 8));
            while (n != 0) {
                *cd++ = *cs++;
                n--;
            }
        }
    } else {
        if (flags & 1) {
            *(unsigned short *)(src + 0x08) = *(unsigned short *)(dst + 0x08);
            *(unsigned short *)(src + 0x0A) = *(unsigned short *)(dst + 0x0A);
        }
        if (flags & 2) {
            *(int *)(src + 0x0C) = *(int *)(dst + 0x0C);
        }
        if (flags & 4) {
            *(unsigned short *)(src + 0x10) = *(unsigned short *)(dst + 0x10);
        } else {
            *(unsigned short *)(dst + 0x10) = *(unsigned short *)(src + 0x10);
        }
        if (flags & 8) {
            *(unsigned short *)(src + 0x12) = *(unsigned short *)(dst + 0x12);
        }
        if (flags & 0x10) {
            memcpy(src + 0x14, dst + 0x14, 0x30);
        }
        if (flags & 0x40) {
            *(unsigned short *)(src + 0x4E) = *(unsigned short *)(dst + 0x4E);
            *(unsigned short *)(src + 0x50) = *(unsigned short *)(dst + 0x50);
        } else if (flags & 0x20) {
            *(unsigned short *)(src + 0x44) = *(unsigned short *)(dst + 0x44);
            *(unsigned short *)(src + 0x46) = *(unsigned short *)(dst + 0x46);
            *(unsigned short *)(src + 0x48) = *(unsigned short *)(dst + 0x48);
            *(unsigned short *)(src + 0x4A) = *(unsigned short *)(dst + 0x4A);
            *(unsigned short *)(src + 0x4C) = *(unsigned short *)(dst + 0x4C);
            *(unsigned short *)(src + 0x4E) = *(unsigned short *)(dst + 0x4E);
            *(unsigned short *)(src + 0x50) = *(unsigned short *)(dst + 0x50);
            z = *(int **)(p + 0x134);
            z[0x00] = 0; z[0x01] = 0; z[0x02] = 0; z[0x03] = 0;
            z[0x04] = 0; z[0x05] = 0; z[0x06] = 0; z[0x07] = 0;
            z[0x08] = 0; z[0x09] = 0; z[0x0A] = 0; z[0x0B] = 0;
            z[0x0C] = 0; z[0x0D] = 0; z[0x0E] = 0; z[0x0F] = 0;
        }
        if (flags & 0x80) {
            memcpy(src + 0x52, dst + 0x52, 0xA);
            n = *(unsigned int *)(p + 0x28);
            if (n != 0) {
                cs = (unsigned int *)(p + 0x34);
                cd = (unsigned int *)(lbl_80368460 + (*(int *)(p + 0x18) << 8));
                while (n != 0) {
                    *cd++ = *cs++;
                    n--;
                }
            }
        }
        if (flags & 0x100) {
            memcpy(src + 0x5C, dst + 0x5C, 0x18);
        }
        if (flags & 0x400) {
            *(unsigned short *)(dst + 0x74) = *(unsigned short *)(src + 0x74);
            *(short *)(src + 0x76) = *(short *)(dst + 0x76);
        } else if (flags & 0x200) {
            *(unsigned short *)(src + 0x74) = *(unsigned short *)(dst + 0x74);
            *(short *)(src + 0x76) = *(short *)(dst + 0x76);
        }
        if (flags & 0xF000) {
            if (flags & 0x1000) {
                *(unsigned short *)(src + 0x78) = *(unsigned short *)(dst + 0x78);
            }
            if (flags & 0x2000) {
                *(int *)(src + 0x7C) = *(int *)(dst + 0x7C);
            }
            if (flags & 0x4000) {
                *(int *)(src + 0x80) = *(int *)(dst + 0x80);
            }
            if (flags & 0x8000) {
                *(int *)(src + 0x84) = *(int *)(dst + 0x84);
            } else {
                *(int *)(dst + 0x84) = *(int *)(src + 0x84);
            }
        } else if (flags & 0x800) {
            *(int *)(src + 0x78) = *(int *)(dst + 0x78);
            *(int *)(src + 0x7C) = *(int *)(dst + 0x7C);
            *(int *)(src + 0x80) = *(int *)(dst + 0x80);
            *(int *)(src + 0x84) = *(int *)(dst + 0x84);
        } else {
            *(unsigned short *)(dst + 0x84) = *(unsigned short *)(src + 0x84);
            *(unsigned short *)(dst + 0x86) = *(unsigned short *)(src + 0x86);
        }
        if (flags & 0x10000) {
            *(int *)(src + 0x88) = *(int *)(dst + 0x88);
            *(int *)(src + 0x8C) = *(int *)(dst + 0x8C);
            *(int *)(src + 0x90) = *(int *)(dst + 0x90);
            *(int *)(src + 0x94) = *(int *)(dst + 0x94);
            *(int *)(src + 0x98) = *(int *)(dst + 0x98);
            *(int *)(src + 0x9C) = *(int *)(dst + 0x9C);
            *(int *)(src + 0xA0) = *(int *)(dst + 0xA0);
            *(int *)(src + 0xA4) = *(int *)(dst + 0xA4);
            *(int *)(src + 0xA8) = *(int *)(dst + 0xA8);
            *(int *)(src + 0xAC) = *(int *)(dst + 0xAC);
        }
        if (flags & 0x40000) {
            *(unsigned short *)(src + 0xB0) = *(unsigned short *)(dst + 0xB0);
            *(unsigned short *)(src + 0xB2) = *(unsigned short *)(dst + 0xB2);
        } else if (flags & 0x20000) {
            *(unsigned short *)(src + 0xB0) = *(unsigned short *)(dst + 0xB0);
            *(unsigned short *)(src + 0xB2) = *(unsigned short *)(dst + 0xB2);
            *(unsigned short *)(src + 0xB4) = *(unsigned short *)(dst + 0xB4);
            *(unsigned short *)(src + 0xB6) = *(unsigned short *)(dst + 0xB6);
            *(unsigned short *)(src + 0xB8) = *(unsigned short *)(dst + 0xB8);
            *(unsigned short *)(src + 0xBA) = *(unsigned short *)(dst + 0xBA);
            *(unsigned short *)(src + 0xBC) = *(unsigned short *)(dst + 0xBC);
        }
        if (flags & 0x80000) {
            *(unsigned short *)(src + 0xBE) = *(unsigned short *)(dst + 0xBE);
            *(unsigned short *)(src + 0xC0) = *(unsigned short *)(dst + 0xC0);
            *(unsigned short *)(src + 0xC2) = *(unsigned short *)(dst + 0xC2);
        }
        if (flags & 0x200000) {
            *(unsigned short *)(src + 0xC8) = *(unsigned short *)(dst + 0xC8);
            *(unsigned short *)(src + 0xCA) = *(unsigned short *)(dst + 0xCA);
        } else if (flags & 0x100000) {
            *(unsigned short *)(src + 0xC4) = *(unsigned short *)(dst + 0xC4);
            *(unsigned short *)(src + 0xC6) = *(unsigned short *)(dst + 0xC6);
            *(unsigned short *)(src + 0xC8) = *(unsigned short *)(dst + 0xC8);
            *(unsigned short *)(src + 0xCA) = *(unsigned short *)(dst + 0xCA);
        }
        if (flags & 0x800000) {
            *(unsigned short *)(src + 0xD0) = *(unsigned short *)(dst + 0xD0);
            *(unsigned short *)(src + 0xD2) = *(unsigned short *)(dst + 0xD2);
        } else if (flags & 0x400000) {
            *(unsigned short *)(src + 0xCC) = *(unsigned short *)(dst + 0xCC);
            *(unsigned short *)(src + 0xCE) = *(unsigned short *)(dst + 0xCE);
            *(unsigned short *)(src + 0xD0) = *(unsigned short *)(dst + 0xD0);
            *(unsigned short *)(src + 0xD2) = *(unsigned short *)(dst + 0xD2);
        }
        if (flags & 0x01000000) {
            *(unsigned short *)(src + 0xD4) = *(unsigned short *)(dst + 0xD4);
        }
        if (flags & 0x02000000) {
            *(unsigned short *)(src + 0xD6) = *(unsigned short *)(dst + 0xD6);
        }
        if (flags & 0x04000000) {
            memcpy(src + 0xD8, dst + 0xD8, 0x20);
        }
        if (flags & 0x08000000) {
            memcpy(src + 0xF8, dst + 0xF8, 0x10);
        }
        if (flags & 0x10000000) {
            memcpy(src + 0x108, dst + 0x108, 0xA);
        }
    }
}

#pragma use_lmw_stmw off
/* __AXSyncPBs(baseCycles): once per audio frame, walk the voice stacks of the
 * live priorities (31 down to 1) and add up the DSP cycles the playing voices
 * will need -- sample-rate conversion, LPF, biquad and the mixer controls each
 * one touches -- on top of the mixer command list's cycles and this frame's
 * allowance.  A voice whose settings still fit under __AXMaxDspCycles has its
 * parameter block copied into the DSP's AXPB array; one that would go over is
 * depopulated, silenced, stopped and queued for its callback instead.  The
 * stack of voices that are not playing (priority 0) is only depopulated and
 * silenced. */
/* Once per audio frame, total the DSP cycles of all live voices by priority, copying each voice's parameter block into the DSP AXPB array while it fits the budget and stopping/queuing callbacks for those that would exceed it. */ void __AXSyncPBs_80032EAC(int baseCycles) {
    unsigned int cycles;
    int priority;
    AXVPB *vpb;

    __AXNumVoices = 0;
    DCInvalidateRange(__AXPBs, sizeof(AXPB) * AX_NUM_VOICES);
    DCInvalidateRange(__AXItdBuffers, AX_ITD_BUFFER_SIZE * AX_NUM_VOICES);
    cycles = (__AXGetMixCycles() + 0x10000 + baseCycles) - 0x55F0;
    priority = AX_MAX_PRIORITY;

    do {
        vpb = (AXVPB *)__AXGetStackHead(priority);
        while (vpb != 0) {
            if (vpb->depop != 0) {
                __AXDepopVoice(&__AXPBs[vpb->index]);
            }
            if (vpb->pb.state == AX_VOICE_RUN || vpb->auxDataWords != 0) {
                if (vpb->pb.srcSelect != 2) {
                    unsigned int ratioHi;
                    unsigned int ratioLo;
                    unsigned int ratio;
                    ratioHi = *(volatile unsigned short *)&vpb->pb.src.ratioHi;
                    ratioLo = *(volatile unsigned short *)&vpb->pb.src.ratioLo;
                    ratio = (ratioHi << 16) | ratioLo;
                    cycles += ((((ratio * 0x84) + 0x8000) >> 16) + 0x2D8) * 6;
                }
                if (vpb->pb.lpf.on != 0) {
                    cycles += AX_SYNC_LPF_CYCLES;
                }
                if (vpb->pb.biquad.on != 0) {
                    cycles += AX_SYNC_BIQUAD_CYCLES;
                }
                {
                    unsigned int ctrl = vpb->pb.mixerCtrl;
                    unsigned int sum = __AXMixerCtrlCycles[(ctrl >> 21) & 0x1F] +
                                       __AXMixerCtrlCycles[ctrl & 0x1F];
                    cycles = sum + __AXMixerCtrlCycles[(ctrl >> 16) & 0x1F] +
                             (__AXMixerCtrlCycles[(ctrl >> 26) & 0x1F] + cycles) +
                             AX_SYNC_MIXER_CYCLES;
                }
                if (__AXMaxDspCycles > cycles) {
                    fn_800328F0(vpb);
                } else {
                    AXPB *pb = &__AXPBs[vpb->index];
                    if (pb->state == AX_VOICE_RUN) {
                        __AXDepopVoice(pb);
                    }
                    pb->itd.current[2] = 0;
                    pb->itd.current[1] = 0;
                    pb->itd.current[0] = 0;
                    pb->state = AX_VOICE_STOP;
                    vpb->pb.state = AX_VOICE_STOP;
                    __AXPushCallbackStack(vpb);
                }
            } else {
                __AXUpdatePB(vpb);
            }
            vpb->sync = 0;
            vpb->depop = 0;
            vpb->auxDataWords = 0;
            vpb->unk24 = 0;
            vpb->auxData = vpb->auxDataBuffer;
            vpb = (AXVPB *)vpb->next;
        }
    } while (--priority != 0);

    __AXDspCycles = cycles;
    {
        AXVPB *idle = (AXVPB *)__AXGetStackHead(0);
        while (idle != 0) {
            if (idle->depop != 0) {
                __AXDepopVoice(&__AXPBs[idle->index]);
            }
            idle->depop = 0;
            __AXPBs[idle->index].itd.current[2] = 0;
            __AXPBs[idle->index].itd.current[1] = 0;
            __AXPBs[idle->index].itd.current[0] = 0;
            __AXPBs[idle->index].state = AX_VOICE_STOP;
            idle = (AXVPB *)idle->next;
        }
    }

    DCFlushRange(__AXPBs, sizeof(AXPB) * AX_NUM_VOICES);
    DCFlushRange(__AXItdBuffers, AX_ITD_BUFFER_SIZE * AX_NUM_VOICES);
    DCFlushRange(__AXAuxBuffers, AX_AUX_BUFFER_SIZE * AX_NUM_VOICES);
}
#pragma use_lmw_stmw reset
/* Return the base of lbl_80363C60, handed to the DSP as the LFO sine-table
 * pointer in the command list; this AX build uses the same buffer as the AXPB array. */
void *__AXFXGetLfoSinTable_8003313C(void) { return lbl_80363C60; }

void AXSetPBDefault(void *voice) {
    /* Reset a voice's AXVPB to the SDK's default state: default sync mask 0x115000A4,
     * auxData back to the inline auxDataBuffer, and the state/aux fields cleared. */
    unsigned char *vpb = (unsigned char *)voice;

    *(short *)(vpb + 0x148) = 0;
    *(short *)(vpb + 0x17C) = 0;
    *(int *)(vpb + 0x1C) = 0x115000A4;
    *(int *)(vpb + 0x28) = 0;
    *(int *)(vpb + 0x24) = 0;
    *(int *)(vpb + 0x30) = (int)(vpb + 0x34);
    *(short *)(vpb + 0x18E) = 0;
    *(short *)(vpb + 0x18C) = 0;
    *(short *)(vpb + 0x18A) = 0;
    *(short *)(vpb + 0x1FC) = 0;
    *(short *)(vpb + 0x204) = 0;
    *(short *)(vpb + 0x20C) = 0;
    *(short *)(vpb + 0x240) = 0;
    *(short *)(vpb + 0x242) = 0;
    *(short *)(vpb + 0x244) = 0;
    *(short *)(vpb + 0x246) = 0;
    *(short *)(vpb + 0x248) = 0;
}

extern unsigned char lbl_80368460[];
extern unsigned char lbl_8036C460[];
extern unsigned char lbl_8036D460[];
extern int lbl_8055D7E4;
extern unsigned int lbl_8055D7E8;
extern void TRKReadBuffer(void);
extern void DCFlushRange(void *, unsigned int);
#pragma push
#pragma optimize_for_size on
#pragma use_lmw_stmw off
extern unsigned int __mulhwu(unsigned int, unsigned int);
void fn_800331A0(void)
{
  unsigned int i;
  int j;
  s32 *p;
  s32 ctr;
  unsigned int hw = *((unsigned int *) 0x800000F8);
  unsigned int hi = __mulhwu(0x8904FD51u, hw);
  lbl_8055D7E8 = (s32)(((((hw - hi) >> 1u) + hi) >> 9u));
  lbl_8055D7E4 = 0;
  p = (s32 *) lbl_80363C60;
  for (ctr = 0; ctr < 0x200; ctr++)
  {
    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0;
    p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0;
    p += 9;
  }
  p = (s32 *) lbl_8036C460;
  for (ctr = 0; ctr < 0x80; ctr++)
  {
    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0;
    p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0;
    p += 8;
  }
  p = (s32 *) lbl_8036D460;
  for (ctr = 0; ctr < 0x3c0; ctr++)
  {
    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0;
    p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0; p[9] = 0;
    p += 10;
  }
  for (i = 0; i < 0x40; i++)
  {
    unsigned char *buf = lbl_80363C60 + (i * 0x120);
    unsigned char *b2 = lbl_8036C460 + (i * 0x40);
    unsigned char *b3 = lbl_80368460 + (i * 0x100);
    unsigned char *vpb = lbl_8036D460 + (i * 0x258);
    *((unsigned int *) (vpb + 0x18)) = i;
    *((void **) (vpb + 0x134)) = b2;
    *((short *) (vpb + 0x148)) = 0;
    *((short *) (vpb + 0x17C)) = 0;
    *((int *) (vpb + 0x1C)) = 0x115000A4;
    *((int *) (vpb + 0x28)) = 0;
    *((int *) (vpb + 0x24)) = 0;
    *((int *) (vpb + 0x30)) = (int) (vpb + 0x34);
    *((short *) (vpb + 0x18E)) = 0;
    *((short *) (vpb + 0x18C)) = 0;
    *((short *) (vpb + 0x18A)) = 0;
    *((short *) (vpb + 0x1FC)) = 0;
    *((short *) (vpb + 0x204)) = 0;
    *((short *) (vpb + 0x20C)) = 0;
    *((short *) (vpb + 0x240)) = 0;
    *((short *) (vpb + 0x242)) = 0;
    *((short *) (vpb + 0x244)) = 0;
    *((short *) (vpb + 0x246)) = 0;
    *((short *) (vpb + 0x248)) = 0;
    if (i == 0x3F)
    {
      *((unsigned short *) (buf + 2)) = 0;
      *((unsigned short *) (vpb + 0x13A)) = 0;
      *((unsigned short *) (buf + 0)) = 0;
      *((unsigned short *) (vpb + 0x138)) = 0;
    }
    else
    {
      unsigned int next = (unsigned int) (buf + 0x120);
      *((unsigned short *) (vpb + 0x138)) = next >> 16;
      *((unsigned short *) (buf + 0)) = next >> 16;
      *((unsigned short *) (vpb + 0x13A)) = next;
      *((unsigned short *) (buf + 2)) = next;
    }
    *((unsigned short *) (vpb + 0x13C)) = ((unsigned int) buf) >> 16;
    *((unsigned short *) (vpb + 0x13E)) = (unsigned int) buf;
    *((unsigned short *) (buf + 4)) = ((unsigned int) buf) >> 16;
    *((unsigned short *) (buf + 6)) = (unsigned int) buf;
    *((unsigned short *) (vpb + 0x17E)) = ((unsigned int) b2) >> 16;
    *((unsigned short *) (vpb + 0x180)) = (unsigned int) b2;
    *((unsigned short *) (buf + 0x46)) = ((unsigned int) b2) >> 16;
    *((unsigned short *) (buf + 0x48)) = (unsigned int) b2;
    *((unsigned short *) (vpb + 0x190)) = ((unsigned int) b3) >> 16;
    *((unsigned short *) (vpb + 0x192)) = (unsigned int) b3;
    *((unsigned short *) (buf + 0x58)) = ((unsigned int) b3) >> 16;
    *((unsigned short *) (buf + 0x5A)) = (unsigned int) b3;
    *((int *) (vpb + 0xC)) = 1;
    ((void (*)(void *))TRKReadBuffer)(vpb);
  }

  DCFlushRange(lbl_80363C60, 0x4800);
}
#pragma pop

/* Empty no-op AX helper: TRKReadBuffer_ui32() calls it in a diagnostic sequence of audio routines, but it does nothing and just returns. */
void noopAxHelper(void) {
}

extern unsigned char lbl_80363C60[];
extern unsigned long OSDisableInterrupts(void);
extern void OSRestoreInterrupts(unsigned long);
/* Sets the voice mix mode fields at offsets 0x140/0x142 and flags bit 0 of the status word at 0x1C under disabled interrupts. */
/* Set a voice's mix-rate class fields (0x140/0x142) and flag its status word, with interrupts disabled. */ void SetVoiceMixMode(void *voice, int mode) {
    unsigned char *p = (unsigned char *)voice;
    unsigned long saved = OSDisableInterrupts();
    switch (mode) {
    case 0: *(short *)(p + 0x140) = 2; break;
    case 1: *(short *)(p + 0x140) = 1; break;
    case 2: *(short *)(p + 0x140) = 0; *(short *)(p + 0x142) = 0; break;
    case 3: *(short *)(p + 0x140) = 0; *(short *)(p + 0x142) = 1; break;
    case 4: *(short *)(p + 0x140) = 0; *(short *)(p + 0x142) = 2; break;
    }
    *(unsigned int *)(p + 0x1C) |= 1;
    OSRestoreInterrupts(saved);
}

