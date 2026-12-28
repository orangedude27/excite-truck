#include "revolution/GX/GXTypes.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void OSDisableInterrupts(void);
extern void OSDisableScheduler(void);
extern void OSClearContext(void *);
extern void OSSetCurrentContext(void *);
extern void __OSStopAudioSystem(void);
extern void initializeVI(void);
extern void __OSUnmaskInterrupts(int);
extern void VISetBlack(int);
extern void VIFlush(void);
extern void viSetPreRetraceCallback(int);
extern void AIRegisterDMACallback_800591F0(void *);
extern void OSEnableInterrupts(void);
extern int getVIRetraceCount(void);
extern unsigned long long OSGetTime(void);
extern int __OSCallShutdownFunctions(int,int);
extern void EXISetExiCallback(int,void *);
extern int EXILock(int,int,void *);
extern void EXISync(int);
extern void EXIDeselect(int);
extern void EXIUnlock(int);
extern void __OSSetExceptionHandler(int,void *);
extern void GXGetVtxAttrFmtv(void);
extern void OSSetArenaLo(void *);
extern void OSSetArenaHi(void *);
extern void *OSGetArenaHi(void);
extern void OSSwitchFiber(void *,void *,void *);
extern void Halt(void);
extern char OSDefaultExceptionHandler[], lbl_8038E060[], lbl_8038E328[];
// OSFatal()'s three parameters, parked in .sdata and read back by the Halt fiber.
typedef struct OSFatalParam {
    GXColor textColor;   // at 0x0
    GXColor bgColor;     // at 0x4
    const char *msg;     // at 0x8
} OSFatalParam;

// The fatal-message screen: 640x480, two bytes per pixel written as
// brightness/chroma pairs (YUY2), so one frame is W*H*2 bytes.
#define FATAL_FB_W 640
#define FATAL_FB_H 480
#define FATAL_FB_SIZE (FATAL_FB_W * FATAL_FB_H * 2)
#define FATAL_FONT_SIZE 0xA1004  // OSFontHeader plus its glyph sheet
#define FATAL_ALIGN 32           // MEM1 arena allocations must be 32-byte aligned

// The OS font draws into a 24x24 cell. OSGetFontTexel() packs its 4-bit texels
// in tiles of 8 rows x 8 columns, so one band of 8 rows of a 24 px wide cell is
// 24 words (96 bytes) and one band of 8 columns is 8 words (32 bytes).
#define FATAL_CELL_W 24
#define FATAL_CELL_H 24
#define FATAL_TEXEL_BAND 24
#define FATAL_TEXEL_COL 8
#define FATAL_MARGIN 48     // wrap before this far from the right edge
#define TEXEL_NIBBLE 0x0F   // one 4-bit texel
#define YUV_MIN_LUMA 16     // black in the video-range Y channel
extern unsigned short fontEncode; // OSGetFontEncode()'s cached encoding; 0xFFFF until the font code is read
extern void *FontParseString;          // the string parser the font functions call: ParseStringS or ParseStringW
extern int *fontDataSjis;           // the SJIS font OSInitFont() loaded
extern int *fontDataAnsi;           // the ANSI font OSInitFont() loaded
extern unsigned short ansiGlyphTable[];
extern unsigned short sjisGlyphTable[];
extern int ReadFont();
extern char *ParseStringS(int, char *, int **, int *);
extern void *ParseStringW(int, void *, int *, int *, int);
extern int IOS_IoctlvReboot(int, int, int, int, void *);
int IOS_Ioctlv(int, int, int, int, void *, int);
#pragma opt_propagation off
// Retrieve ticket views for a title via IOS ES; if views is NULL, query the required view count.
int _ES_GetTicketViews(int *fd, int unused, int titleIdHi, int titleIdLo, void *views, int *viewCount) {
    struct IoctlvFrame {
        int vec[6];
        char pad0[8];
        int titleId[2];
        char pad1[0x18];
        int count;
        char pad2[0xDC];
    } __attribute__((aligned(32))) frame;
    int zero;
    int *vec = &frame.vec[0];
    int *titleId = &frame.titleId[0];
    int *countPtr = &frame.count;
    int result;
    if (*fd < 0 || (zero = 0, viewCount == (int *)zero)) return -0x3F9;
    if (((unsigned int)views & 0x1F) != 0) return -0x3F9;
    frame.titleId[1] = titleIdLo;
    frame.titleId[0] = titleIdHi;
    if (views == (void *)zero) {
        vec[0] = (int)titleId;
        vec[1] = 8;
        vec[2] = (int)countPtr;
        vec[3] = 4;
        result = ((int (*)(int, int, int, int, void *))IOS_Ioctlv)(*fd, 0x12, 1, 1, vec);
        if (result == 0) *viewCount = frame.count;
        return result;
    }
    if (*viewCount == 0) return -0x3F9;
    frame.count = *viewCount;
    vec[0] = (int)titleId;
    vec[1] = 8;
    vec[2] = (int)countPtr;
    vec[3] = 4;
    vec[4] = (int)views;
    vec[5] = *viewCount * 0xD8;
    return ((int (*)(int, int, int, int, void *))IOS_Ioctlv)(*fd, 0x13, 2, 1, vec);
}
#pragma opt_propagation reset
/* Launches a title via ES ioctlv: validates fd/views alignment, packs title ID, and reboots into IOS ioctlv 8. */
int _ES_LaunchTitle(int *fd, int unused, int titleIdHigh, int titleIdLow, void *ticketViews)
{
    struct IoctlvVector {
        void *base;
        unsigned int length;
    } vectors[2];
    unsigned char titleIdWork[0x100] __attribute__((aligned(32)));
    struct IoctlvVector *ioVectors = vectors;
    unsigned int *titleIdWords = (unsigned int *)titleIdWork;

    if (*fd < 0)
        return -0x3F9;
    if (((unsigned int)ticketViews & 31) != 0)
        return -0x3F9;

    titleIdWords[1] = titleIdLow;
    titleIdWords[0] = titleIdHigh;
    ioVectors[0].base = titleIdWords;
    ioVectors[0].length = 8;
    ioVectors[1].base = ticketViews;
    ioVectors[1].length = 0xD8;
    return IOS_IoctlvReboot(*fd, 8, 2, 0, ioVectors);
}

extern const char *OSGetFontTexel(const char *, void *, s32, s32, u32 *);
extern float lbl_80560C78, lbl_80560C7C, lbl_80560C80, lbl_80560C84, lbl_80560C88, lbl_80560C8C, lbl_80560C90, lbl_80560C94, lbl_80560C98, lbl_80560C9C, lbl_80560CA0, lbl_80560CA4, lbl_80560CA8;
static inline float ClampYUV_8004(float v, float hi) {
    return (v > hi) ? hi : ((v < lbl_80560C7C) ? lbl_80560C7C : v);
}
static inline GXColor RGBToYUV_8004(GXColor c) {
    GXColor o;
    float y = lbl_80560C78 + (lbl_80560C7C + (lbl_80560C80 * (float)c.b + (lbl_80560C84 * (float)c.r + lbl_80560C88 * (float)c.g)));
    float u = lbl_80560C78 + (lbl_80560C8C + (lbl_80560C90 * (float)c.b + (lbl_80560C94 * (float)c.r - lbl_80560C98 * (float)c.g)));
    float v = lbl_80560C78 + (lbl_80560C8C + ((lbl_80560C90 * (float)c.r - lbl_80560C9C * (float)c.g) - lbl_80560CA0 * (float)c.b));
    o.r = (u8)ClampYUV_8004(y, lbl_80560CA4);
    o.g = (u8)ClampYUV_8004(u, lbl_80560CA8);
    o.b = (u8)ClampYUV_8004(v, lbl_80560CA8);
    o.a = 0;
    return o;
}
#pragma push
#pragma use_lmw_stmw off
/**
 * Write the fatal message onto the framebuffer, one character at a time.
 *
 * The frame holds two bytes per pixel, laid out Y0 U Y1 V, so each pixel
 * written takes its chroma from the pixel pair it lands in: an even pixel is
 * followed by U and preceded by V, an odd one the other way round. Every
 * character is rendered by OSGetFontTexel() into a 24x24 cell of 4-bit texels;
 * a lit texel becomes the text colour's Y scaled by the texel's brightness,
 * while an empty one leaves the background alone. A newline, or a character
 * that would pass the right margin, starts a new line leading pixels lower.
 */
void ScreenReport(void* fb, u16 width, u16 height, GXColor msgYUV, s32 x,
                  s32 y, u32 leading, const char* msg) {
    u32 texel[70];
    u32 charWidth;
    u8* px;
    u8 bright;
    s32 xPos;
    u32 rowOfs;
    u32 texelOfs;
    u32 pxOfs;
    u32 row;
    u32 col;
new_line:
    if (height - FATAL_CELL_H < y) return;  // no room left for another line
    px = (u8*)fb + ((x + (y * width)) * 2);
    xPos = x;
    while (*msg != '\0') {
        if (*msg == '\n') {
            msg++;
            y += leading;
            goto new_line;
        } else if (width - FATAL_MARGIN < xPos) {
            y += leading;
            goto new_line;
        }
        for (row = 0; row < FATAL_CELL_H; row++) {  // clear the glyph cell
            rowOfs = (row & 7) + ((row / 8) * FATAL_TEXEL_BAND);
            texel[rowOfs] = 0;
            texel[rowOfs + FATAL_TEXEL_COL] = 0;
            texel[rowOfs + FATAL_TEXEL_COL * 2] = 0;
        }
        msg = ((const char *(*)(const char *, u32 *, s32, s32, u32 *))OSGetFontTexel)(
            msg, texel, 0, 6 /* texel width in 4-pixel units */, &charWidth);
        for (row = 0; row < FATAL_CELL_H; row++) {
            rowOfs = (row & 7) + ((row / 8) * FATAL_TEXEL_BAND);
            for (col = 0; col < FATAL_CELL_W; col++) {
                texelOfs = rowOfs + ((col / 8) * FATAL_TEXEL_COL);
                bright = (texel[texelOfs] >> ((7 - (col & 7)) * 4)) & TEXEL_NIBBLE;
                if (bright != 0) {
                    // scale the text luma by the texel's brightness (0-15)
                    bright = (((msgYUV.r * (bright * 0xEF)) / 255) / 15) + YUV_MIN_LUMA;
                    pxOfs = (col + (width * row));
                    px[pxOfs * 2] = bright;
                    if ((xPos + col) % 2 != 0) {
                        px[(pxOfs * 2) - 1] = msgYUV.g;
                        px[(pxOfs * 2) + 1] = msgYUV.b;
                    } else {
                        px[(pxOfs * 2) - 1] = msgYUV.b;
                        px[(pxOfs * 2) + 1] = msgYUV.g;
                    }
                }
            }
        }
        px += charWidth * 2;
        xPos += charWidth;
    }
}
#pragma pop
extern int VIGetTvFormat(short, short);
extern int VIConfigure(void *);
extern int VIConfigurePan(int, int, int, int);
void ConfigureVideo(short width, short height) {
    /* Configure VI render mode from size/TV format and set display pan. */
    struct VideoConfig { int mode; volatile short a,b,c,d,e,f,g; int last; volatile int padding[12]; } renderMode;
    int tvFormat;
    renderMode.a=width; renderMode.b=0x1E0; renderMode.c=height;
    renderMode.d=0x28; renderMode.f=0x280; renderMode.g=height;
    tvFormat=VIGetTvFormat(width,height);
    switch(tvFormat) {
    case 0: case 2:
        if (*(volatile unsigned short *)0xCC00206C & 1) {
            renderMode.mode=2; renderMode.e=0; renderMode.last=0;
        } else { renderMode.mode=0; renderMode.e=0; renderMode.last=1; }
        break;
    case 5: renderMode.mode=0x14; renderMode.e=0; renderMode.last=1; break;
    case 1: renderMode.mode=4; renderMode.e=0x2F; renderMode.last=1; break;
    }
    VIConfigure(&renderMode);
    VIConfigurePan(0,0,0x280,0x1E0);
}

#pragma push
#pragma use_lmw_stmw off
// OSFatal: tear the game down before showing the fatal-error screen.
// Disables interrupts/scheduler, stops audio and video, then runs the
// shutdown callbacks for up to a second. It releases the EXI channels,
// re-points the MEM1 arena at the top of the boot image, stashes the
// text/background colours and message in the shared FatalParam block, and
// switches to the Halt fiber (which draws the message and halts the CPU).
void OSFatal(GXColor textColor, GXColor bgColor, const char *msg) {
    int retraceCount;
    unsigned long long startTime;
    OSDisableInterrupts();
    OSDisableScheduler();
    OSClearContext(lbl_8038E060);
    OSSetCurrentContext(lbl_8038E060);
    __OSStopAudioSystem();
    initializeVI();
    __OSUnmaskInterrupts(0x80);
    VISetBlack(1);
    VIFlush();
    viSetPreRetraceCallback(0);
    AIRegisterDMACallback_800591F0(0);
    OSEnableInterrupts();
    retraceCount = getVIRetraceCount();
    while (getVIRetraceCount() - retraceCount < 1) {
    }
    startTime = OSGetTime();
    do {
        if (__OSCallShutdownFunctions(0, 0) != 0)
            break;
    } while ((long long)(OSGetTime() - startTime) < (long long)((*(unsigned int *)0x800000F8 / 4 / 1000) * 1000));
    OSDisableInterrupts();
    __OSCallShutdownFunctions(1, 0);
    EXISetExiCallback(0, 0);
    EXISetExiCallback(2, 0);
    while (EXILock(0, 1, 0) == 0) {
        EXISync(0);
        EXIDeselect(0);
        EXIUnlock(0);
    }
    EXIUnlock(0);
    while ((*(volatile unsigned int *)0xCD00680C & 1) == 1) {
    }
    __OSSetExceptionHandler(8, OSDefaultExceptionHandler);
    GXGetVtxAttrFmtv();
    OSSetArenaLo((void *)0x81400000);
    OSSetArenaHi(*(void **)0x80000038);
    ((OSFatalParam *)lbl_8038E328)->textColor = textColor;
    ((OSFatalParam *)lbl_8038E328)->bgColor = bgColor;
    *(const char **)((char *)lbl_8038E328 + 8) = msg;
    ((void (*)(void *, void *))OSSwitchFiber)(Halt, OSGetArenaHi());
}

extern int strlen(const char *);
extern void *OSAllocFromMEM1ArenaLo(unsigned long, int);
extern void *memmove(void *, const void *, unsigned long);
extern void *OSGetArenaLo(void);
extern void VISetNextFrameBuffer(void *);
extern void DCFlushRange(void *, unsigned long);
extern void OSReport(const char *, ...);
extern void PPCHalt(void);
extern char sFmtStringNewline;
// Fiber entry that OSFatal() switches to once the game has been torn down:
// allocates a font and its own 640x480 framebuffer from the bottom of the MEM1
// arena, clears the screen to the background colour, writes the fatal message
// on top of it, then reports it over the debug link and halts the CPU.
void Halt(void) {
    void *font;
    unsigned char *fb;
    unsigned char *px;
    const char *msg;
    int msgLen;
    OSFatalParam *params;
    GXColor yuv;
    int retraceCount, x, y;

    OSEnableInterrupts();
    params = (OSFatalParam *)lbl_8038E328;
    msg = params->msg;
    msgLen = strlen(msg) + 1;
    // The caller's frame is gone by the time this fiber runs, so keep our own
    // copy of the message.
    params->msg = memmove(OSAllocFromMEM1ArenaLo(msgLen, FATAL_ALIGN), msg, msgLen);
    font = OSAllocFromMEM1ArenaLo(FATAL_FONT_SIZE, FATAL_ALIGN);
    OSLoadFont((int)font, (int)OSGetArenaLo());
    fb = OSAllocFromMEM1ArenaLo(FATAL_FB_SIZE, FATAL_ALIGN);
    // ScreenClear(): flood the frame with the background colour, two pixels at
    // a time as Y0/U/Y1/V.
    yuv = RGBToYUV_8004(params->bgColor);
    px = fb;
    y = 0;
    {
        unsigned char u = yuv.g;
        unsigned char v = yuv.b;
        unsigned char bright = yuv.r;
        for (; y < FATAL_FB_H; y++) {
            for (x = 0; x < FATAL_FB_W; x += 2) {
                px[0] = bright;
                px[1] = u;
                px[2] = bright;
                px[3] = v;
                px += 4;
            }
        }
    }
    VISetNextFrameBuffer(fb);
    ConfigureVideo(FATAL_FB_W, FATAL_FB_H);
    VIFlush();
    retraceCount = getVIRetraceCount(); // VIGetRetraceCount()
    while (getVIRetraceCount() - retraceCount < 2) {
    }
    // ScreenReport(): 0xE is OSFontHeader::leading, the line spacing in pixels.
    ScreenReport(fb, FATAL_FB_W, FATAL_FB_H, RGBToYUV_8004(params->textColor), 48, 100, *(unsigned short *)((char *)font + 0xE), params->msg);
    DCFlushRange(fb, FATAL_FB_SIZE);
    VISetBlack(0);
    VIFlush();
    retraceCount = getVIRetraceCount(); // VIGetRetraceCount()
    while (getVIRetraceCount() - retraceCount < 1) {
    }
    OSDisableInterrupts();
    OSReport(&sFmtStringNewline, params->msg); // "%s\n"
    PPCHalt();
}

#pragma pop
static inline BOOL IsSjisTrailByte(u8 ch) {
    return (0x40 <= ch && ch <= 0xFC) && (ch != 0x7F);
}

/* Converts a character code in the given encoding to the OS font glyph index. */
u32 GetFontCode(u16 encode, u16 code) {
    u32 tmp;
    s32 trail;

    if (encode == 1) {
        if (code >= 0x20 && code <= 0xDF) {
            return ansiGlyphTable[code - 0x20];
        } else if (code > 0x889E && code <= 0x9872) {
            tmp = ((code >> 8) - 0x88) * 0xBC;
            trail = code & 0xFF;

            if (!IsSjisTrailByte(trail)) {
                return 0;
            }

            trail -= 0x40;
            if (trail >= 0x40) {
                trail--;
            }

            return tmp + trail + 0x2BE;
        } else if (code >= 0x8140 && code < 0x879E) {
            tmp = ((code >> 8) - 0x81) * 0xBC;
            trail = code & 0xFF;

            if (!IsSjisTrailByte(trail)) {
                return 0;
            }

            trail -= 0x40;
            if (trail >= 0x40) {
                trail--;
            }

            return sjisGlyphTable[tmp + trail];
        }
    } else if (code > 0x20 && code <= 0xFF) {
        return code - 0x20;
    }

    return 0;
}

#pragma push
#pragma use_lmw_stmw off
/* 'Yay0' decompression (see YAGCD sections 16.1.1 and 16.1.2), as OSLoadFont
 * unpacks the shared font.  The stream's header holds the decompressed size at
 * +4, the offset of the 16-bit link table at +8 and the offset of the literal
 * chunk data at +0xC; from +0x10 come 32-bit mask words whose bits, high bit
 * first, say whether the next item is one literal byte or a back-reference.
 * A link's low 12 bits are how far back to copy from and its top 4 bits the
 * length minus 2 -- 0 meaning the real length follows in a chunk byte, +0x12. */
void Decode(u8 *src, u8 *dst) {
    int j;
    s32 linkOfs;
    s32 chunkPos;
    int i;
    s32 chunksOfs;
    u32 maskTblPos;
    s32 expandSize;
    s32 linkTblOfs;
    s32 count;
    u32 maskBits;
    u32 mask;

    expandSize = *(s32 *)(src + 0x4);
    linkTblOfs = *(s32 *)(src + 0x8);
    chunksOfs = *(s32 *)(src + 0xC);

    i = 0;
    maskBits = 0;
    maskTblPos = 16;

    do {
        /* get the next mask word, most significant bit first */
        if (maskBits == 0) {
            mask = *(u32 *)(src + maskTblPos);
            maskTblPos += sizeof(u32);
            maskBits = sizeof(u32) * 8;
        }

        if (mask & 0x80000000) {
            /* non-linked chunk: one literal byte */
            dst[i++] = src[chunksOfs++];
        } else {
            /* linked chunk: a (length, distance) pair from the link table */
            linkOfs = src[linkTblOfs] << 8 | src[linkTblOfs + 1];
            linkTblOfs += sizeof(u16);
            chunkPos = i - (linkOfs & 0x0FFF);
            count = linkOfs >> 12;
            if (count == 0) {
                count = src[chunksOfs++] + 0x12;
            } else {
                count += 2;
            }
            /* copy it back, one byte at a time: runs may overlap themselves */
            for (j = 0; j < count; j++, i++, chunkPos++) {
                dst[i] = dst[chunkPos - 1];
            }
        }

        /* prepare the next mask bit */
        mask <<= 1;
        maskBits--;
    } while (i < expandSize);
}
#pragma pop

#pragma opt_propagation off
/* The character encoding the OS font routines use (0 = ANSI, 1 = SJIS; the
 * wider encodings 3-5 can only be asked for with OSSetFontEncode()), worked
 * out from the console the first time it is wanted and cached after that.
 *
 * While the cache still holds its "not worked out yet" mark 0xFFFF: the boot
 * ROM left the console's TV format (a VITVFormat, see include/revolution/VI/vi.h)
 * at OS_TV_FORMAT.  Only an NTSC console may use the SJIS font, and even then
 * only when bit 1 of the VI's region strap register VI_VISEL says so; every
 * other TV format (PAL, MPAL, the two debug modes, EURGB60) falls back to the
 * ANSI font.  Either way the single-byte walker ParseStringS becomes the string
 * parser the font functions call through __FontParseString. */
unsigned short OSGetFontEncode(void) {
    #define __FontEncode fontEncode        /* the cached encoding */
    #define __FontParseString FontParseString   /* ParseStringS or ParseStringW */
    #define OS_TV_FORMAT (*(int *)0x800000CC)                 /* boot ROM's VITVFormat */
    #define VI_VISEL (*(volatile unsigned short *)0xCC00206E) /* region strap; bit 1 = SJIS */
    #define FONT_ENCODE_UNKNOWN 0xFFFF       /* nothing worked out yet */
    #define FONT_ENCODE_ANSI 0
    #define VISEL_SJIS_BIT 1
    /* VITVFormat values the boot ROM can leave behind. */
    enum { TV_NTSC, TV_PAL, TV_MPAL, TV_DEBUG, TV_DEBUG_PAL, TV_EURGB60 };

    if (__FontEncode != FONT_ENCODE_UNKNOWN) {
        return __FontEncode;
    }

    switch (OS_TV_FORMAT) {
    case TV_NTSC:
        __FontEncode = (VI_VISEL >> VISEL_SJIS_BIT) & 1;
        break;
    case TV_PAL:
    case TV_MPAL:
    case TV_DEBUG:
    case TV_DEBUG_PAL:
    case TV_EURGB60:
    default:
        __FontEncode = FONT_ENCODE_ANSI;
        break;
    }

    __FontParseString = (void *)ParseStringS;
    return __FontEncode;

    #undef __FontEncode
    #undef __FontParseString
    #undef OS_TV_FORMAT
    #undef VI_VISEL
    #undef FONT_ENCODE_UNKNOWN
    #undef FONT_ENCODE_ANSI
    #undef VISEL_SJIS_BIT
}
#pragma opt_propagation reset
/* Set the OS font encoding (0-5). Updates fontEncode when valid and, for
 * encodings 3-5, selects ParseStringW as the string parser. Returns previous. */
unsigned short OSSetFontEncode(unsigned short encode) {
    u16 old = OSGetFontEncode();

    if (encode <= 5) {
        fontEncode = encode;
        if (encode >= 3 && encode <= 5) {
            FontParseString = (void *)ParseStringW;
        }
    }

    return old;
}

typedef struct OSFontHeader {
    u16 type;
    u16 firstChar;
    u16 lastChar;
    u16 invalidChar;
    u16 ascent;
    u16 descent;
    u16 width;
    u16 leading;
    u16 cellWidth;
    u16 cellHeight;
    u32 sheetSize;
    u16 sheetFormat;
    u16 sheetNumCol;
    u16 sheetNumRow;
    u16 sheetWidth;
    u16 sheetHeight;
    u16 widthTableOfs;
    u32 sheetImageOfs;
    u32 sheetFullSize;
    u8 c0; // 0x2C: 4-byte glyph palette (c0..c3); OSGetFontTexel looks texel
    u8 c1; // values up through &font->c0
    u8 c2;
    u8 c3;
} OSFontHeader;

int __OSReadROM(void *, int, const void *);

static inline void ReadROM(void* dst, s32 size, const void* src) {
    s32 blockSize;

    while (size > 0) {
        blockSize = (size <= 256) ? size : 256;
        size -= blockSize;

        while (!__OSReadROM(dst, blockSize, src)) {
            ;
        }

        src = (u8*)src + blockSize;
        dst = (u8*)dst + blockSize;
    }
}

static inline u32 GetFontSize(const u8* font) {
    if (font[0] == 'Y' && font[1] == 'a' && font[2] == 'y') {
        return *(u32*)(font + 0x4);
    }

    return 0;
}
extern u16 lbl_80560CB8;
extern u16 lbl_80560CBA;
extern u16 lbl_80560CBC;
extern u16 lbl_80560CBE;
#pragma use_lmw_stmw off
/* Copy the compressed font from ROM into a scratch buffer, verify its Yay0 header, decompress it into the output font header, and for Shift-JIS patch the 'T' glyph tile in the decompressed sheet with a fixed pattern; return the uncompressed font size (0 on a bad header). */ int ReadFont(int dst, int encode, int font) {
    u8* tex;
    int i;
    u32 code;
    u32 size;
    s32 sheet;
    s32 numRestTex;
    s32 row;
    s32 col;
    u8* tmp;
    OSFontHeader* f = (OSFontHeader*)font;

    if ((u32)encode == 1) {
        ReadROM((void*)dst, 0x0004D000, (void*)0x001AFF00);
    } else {
        ReadROM((void*)dst, 0x00003000, (void*)0x001FCF00);
    }

    size = GetFontSize((const u8*)dst);
    if (size == 0) {
        return 0;
    }

    Decode((void*)dst, (void*)font);

    if ((u32)encode == 1) {
        u16 sp28[] = {0x2ABE, 0x003D, 0x003D, 0x003D};

        code = ((u32 (*)(int, u16))GetFontCode)(encode, 'T');
        sheet = (s32)code / (f->sheetNumCol * f->sheetNumRow);
        numRestTex = (s32)code - (sheet * (f->sheetNumCol * f->sheetNumRow));
        row = numRestTex / f->sheetNumCol;
        col = numRestTex - row * f->sheetNumCol;
        row *= f->cellHeight;
        col *= f->cellWidth;
        tex = (u8*)font + f->sheetImageOfs;
        tex += sheet * f->sheetSize / 2;

        for (i = 4; i < 8; i++) {
            tmp = tex + (((f->sheetWidth / 8) * 32) / 2) * ((row + i) / 8);
            tmp += (col / 8) * 16;
            tmp += ((row + i) % 8) * 2;
            tmp += (col % 8) / 4;
            *(u16*)tmp = sp28[i - 4];
        }
    }

    return size;
}
#pragma use_lmw_stmw reset
/* Load OS font image data into the provided buffer based on the current font encoding. */
int OSLoadFont(int fontBuffer, int fontInfo) {
    int result;

    switch (OSGetFontEncode()) {
    case 0:
        fontDataAnsi = (int *)fontBuffer;
        result = ReadFont(fontInfo, 0, fontBuffer);
        break;
    case 1:
        fontDataSjis = (int *)fontBuffer;
        result = ReadFont(fontInfo, 1, fontBuffer);
        break;
    case 3:
    case 4:
    case 5:
        fontDataAnsi = (int *)fontBuffer;
        result = ReadFont(fontInfo, 0, fontBuffer);
        if (result != 0) {
            fontDataSjis = (int *)((char *)fontDataAnsi + result);
            result += ReadFont(fontInfo, 1, (int)fontDataSjis);
        }
        break;
    case 2:
    default:
        result = 0;
        break;
    }
    return result;
}

extern unsigned short ansiGlyphTable[];
extern unsigned short sjisGlyphTable[];
extern int *fontDataSjis;
extern int *fontDataAnsi;

/* How a string is encoded: the SDK's OSFontEncode from revolution/OS/OSFont.h,
 * spelled out here because this file keeps its own OSFontHeader and
 * OSGetFontTexel declaration and can't include that header. */
enum OSFontEncode {
    OS_FONT_ENCODE_ANSI,  /* one byte per character */
    OS_FONT_ENCODE_SJIS,  /* lead byte 0x81-0x9F or 0xE0-0xFC, then a trail byte */
    OS_FONT_ENCODE_2,
    OS_FONT_ENCODE_UTF8,
    OS_FONT_ENCODE_UTF16,
    OS_FONT_ENCODE_UTF32
};

// Advance past one encoded character, selecting the font data and returning its glyph code.
char *ParseStringS(int format, char *text, int **outWidths, int *outCode) {
    int *widths = outCode;
    unsigned short code = 0;
    int isValid;
    unsigned char trail;
    switch (format) {
    case 0:
        code = *(unsigned char *)text;
        widths = fontDataAnsi;
        if (code != 0) text = text + 1;
        break;
    case 1:
        code = *(unsigned char *)text;
        widths = fontDataSjis;
        if (code != 0) {
            text = text + 1;
            isValid = 0;
            if ((code >= 0x81 && code <= 0x9F) || (code >= 0xE0 && code <= 0xFC))
                isValid = 1;
            if (isValid != 0) {
                trail = *(unsigned char *)text;
                isValid = 0;
                if (trail >= 0x40 && trail <= 0xFC && trail != 0x7F) isValid = 1;
                if (isValid != 0) {
                    code = (code << 8) | *(volatile unsigned char *)text;
                    text = text + 1;
                }
            }
        }
        break;
    }
    *outWidths = widths;
    *outCode = ((u32 (*)(int, unsigned short))GetFontCode)(format, code);
    return text;
}

/* UTF-32 is the font code's currency: these convert to and from it. */
extern void *OSUTF8to32(void *, int *);
extern void *OSUTF16to32(void *, int *);
extern int OSUTF32toANSI(void);
extern unsigned short OSUTF32toSJIS(int);
extern int sFontFixedPitch; // FixedPitch: the loaded font is fixed-pitch
#pragma push
#pragma use_lmw_stmw off
/* Read the one character of a string the wide-encoding font parser handles.
 *
 * `encode` says how the character at `str` is encoded: ANSI and Shift-JIS are
 * read straight off the string (a SJIS lead byte pulls in its trail byte),
 * UTF-8/16/32 are decoded to UTF-32 and then converted back down to a code the
 * font actually has - ANSI first, and SJIS when there is no ANSI equivalent or
 * when a fixed-pitch font draws the ASCII range better.  `codeOut` gets that
 * code and `fontOut` the OSFontHeader* (FontDataAnsi/FontDataSjis) holding its
 * glyph.  Returns the cursor just past the character; the NUL that ends the
 * string is returned unread, so the cursor stops there. */
void *ParseStringW(int encode, void *str, int *fontOut, int *codeOut, int unused) {
    OSFontHeader *font;
    u16 code = 0;
    int utf32 = 0;

    switch (encode) {
    case OS_FONT_ENCODE_ANSI:
        code = *(unsigned char *)str;
        font = (OSFontHeader *)fontDataAnsi; // FontDataAnsi
        if (code != 0)
            str = (char *)str + 1;
        break;
    case OS_FONT_ENCODE_SJIS:
        code = *(unsigned char *)str;
        font = (OSFontHeader *)fontDataSjis; // FontDataSjis
        if (code != 0) {
            int valid = 0;
            unsigned char trail;
            str = (char *)str + 1;
            if ((code >= 0x81 && code <= 0x9F) || (code >= 0xE0 && code <= 0xFC))
                valid = 1;
            if (valid != 0) {
                valid = 0;
                trail = *(unsigned char *)str;
                if (trail >= 0x40 && trail <= 0xFC && trail != 0x7F)
                    valid = 1;
                if (valid != 0) {
                    code = (code << 8) | *(volatile unsigned char *)str;
                    str = (char *)str + 1;
                }
            }
        }
        break;
    case OS_FONT_ENCODE_UTF8:
        str = OSUTF8to32(str, &utf32);
        break;
    case OS_FONT_ENCODE_UTF16:
        str = OSUTF16to32(str, &utf32);
        break;
    case OS_FONT_ENCODE_UTF32:
        utf32 = *(int *)str;
        if (utf32 != 0)
            str = (char *)str + 4;
        break;
    }

    if (utf32 != 0) {
        font = (OSFontHeader *)fontDataAnsi;
        encode = OS_FONT_ENCODE_ANSI;
        code = ((unsigned char (*)(int))OSUTF32toANSI)(utf32);
        if ((code == 0) || (sFontFixedPitch != 0 &&
            (unsigned int)*(volatile int *)&utf32 <= 0x7F)) {
            code = OSUTF32toSJIS(*(volatile int *)&utf32);
            if (code != 0) {
                encode = OS_FONT_ENCODE_SJIS;
                font = (OSFontHeader *)fontDataSjis;
            }
        }
    }
    *fontOut = (int)font;
    *codeOut = ((unsigned int (*)(int, unsigned short))GetFontCode)(encode, code);
    return str;
}
#pragma processor 750
/* Draws the glyph of the character at str into a 4-bit texel image at xOfs: the
   game's font sheets hold packed 2-bit codes, which are looked up in the font
   header's 4-byte palette for the texel value written into the destination.
   Also reports the character's advance width. */
const char *OSGetFontTexel(const char *str, void *dst, s32 xOfs, s32 imageWidth, u32 *widthOut)
{
    OSFontHeader *font;
    s32 indexInSheet;
    u8 *dstPtr;
    s32 sheetY;
    u8 *srcPtr;
    s32 sheetX;
    s32 dstPixel;
    u32 glyphCode;
    int x;
    int y;
    u32 sheetIndex;
    u8 *palette;
    u8 *fontBytes;
    u8 *sheetImage;
    s32 srcPixel;

    // Advance past the character and get its glyph code plus the font holding it.
    str = ((const char *(*)(u16, const char *, OSFontHeader **, u32 *))FontParseString)(OSGetFontEncode(), str, &font, &glyphCode);
    palette = &font->c0;

    // Which sheet holds the glyph, and where the glyph sits on that sheet.
    sheetIndex = (s32)glyphCode / (font->sheetNumCol * font->sheetNumRow);
    indexInSheet = glyphCode - (sheetIndex * (font->sheetNumCol * font->sheetNumRow));
    sheetY = indexInSheet / font->sheetNumCol;
    sheetX = indexInSheet - sheetY * font->sheetNumCol;
    sheetY *= font->cellHeight;
    sheetX *= font->cellWidth;
    sheetImage = (u8 *)font + font->sheetImageOfs;
    sheetImage += sheetIndex * font->sheetSize / 2;

    for (y = 0; y < font->cellHeight; y++) {
        for (x = 0; x < font->cellWidth; x++) {
            // Source byte of the packed sheet holding this code (8x8 tiles, 2 bits per texel).
            srcPtr = sheetImage + (((font->sheetWidth / 8) * 32) / 2) * ((sheetY + y) / 8);
            srcPtr += ((sheetX + x) / 8) * 16;
            srcPtr += ((sheetY + y) % 8) * 2;
            srcPtr += ((sheetX + x) % 8) / 4;

            srcPixel = (sheetX + x) % 4;

            // Destination byte of the 4-bit image, and which nibble of it this texel is.
            dstPtr = (u8 *)dst + ((y / 8) * (((imageWidth * 4) / 8) * 32));
            dstPtr += (((xOfs + x) / 8) * 32);
            dstPtr += ((y % 8) * 4);
            dstPtr += ((xOfs + x) % 8) / 2;

            dstPixel = (xOfs + x) % 2;

            *dstPtr |= (u8)(palette[(*srcPtr >> (6 - (srcPixel * 2))) & 3] & (dstPixel != 0 ? 0x0F : 0xF0));
        }
    }

    if (widthOut != 0) {
        fontBytes = (u8 *)font;
        *widthOut = (fontBytes + font->widthTableOfs)[glyphCode];
    }

    return str;
}
extern void DCStoreRange(void *, unsigned int);
int ExpandFontSheet(void *font0, void *src0, void *dst0) {
    const OSFontHeader *font = (const OSFontHeader *)font0;
    int i;
    u8 *src = (u8 *)src0;
    u8 *dst = (u8 *)dst0;
    // The four bytes after the header map a packed 2-bit code to its texel value.
    const u8 *palette = &font->c0;

    // Unpack the glyph sheet that ReadFont() left at the old sheetImageOfs into
    // the 32-byte-aligned area just past it. Walking backwards keeps the write
    // pointer (which is ahead of the read pointer) from clobbering source bytes.
    if (font->sheetFormat == GX_TF_I4) {
        // 4-bit texels: two codes per source byte become one output byte.
        for (i = (s32)font->sheetFullSize / 2 - 1; i >= 0; i--) {
            dst[i * 2 + 0] = palette[src[i] >> 6 & 3] & 0xF0 | palette[src[i] >> 4 & 3] & 0x0F;
            dst[i * 2 + 1] = palette[src[i] >> 2 & 3] & 0xF0 | palette[src[i] >> 0 & 3] & 0x0F;
        }
    } else if (font->sheetFormat == GX_TF_IA4) {
        // 4-bit intensity + 4-bit alpha: one output byte per source byte.
        for (i = (s32)font->sheetFullSize / 4 - 1; i >= 0; i--) {
            dst[i * 4 + 0] = palette[src[i] >> 6 & 3];
            dst[i * 4 + 1] = palette[src[i] >> 4 & 3];
            dst[i * 4 + 2] = palette[src[i] >> 2 & 3];
            dst[i * 4 + 3] = palette[src[i] >> 0 & 3];
        }
    }

    // Tell the CPU the expanded sheet is written; the font is read by the GX texture cache.
    DCStoreRange(dst, font->sheetFullSize);
}

extern int ExpandFontSheet(void *, void *, void *);
int OSInitFont(void *fontData) {
#define FontDataAnsi fontDataAnsi
#define FontDataSjis fontDataSjis

    void *font;
    int result;
    void *base;

    switch (OSGetFontEncode()) {
    case 0:
        FontDataAnsi = fontData;
        result = ReadFont((int)((char *)fontData + 0x1D120), 0, (int)fontData);
        if (result == 0) return 0;
        base = FontDataAnsi;
        result = *(int *)((char *)base + 0x24);
        *(int *)((char *)base + 0x24) = (result + 0x1F) & ~0x1F;
        ExpandFontSheet(FontDataAnsi, (char *)base + result, (char *)FontDataAnsi + *(int *)((char *)FontDataAnsi + 0x24));
        break;
    case 1:
        FontDataSjis = fontData;
        result = ReadFont((int)((char *)fontData + 0xD3F00), 1, (int)fontData);
        if (result == 0) return 0;
        base = FontDataSjis;
        result = *(int *)((char *)base + 0x24);
        *(int *)((char *)base + 0x24) = (result + 0x1F) & ~0x1F;
        ExpandFontSheet(FontDataSjis, (char *)base + result, (char *)FontDataSjis + *(int *)((char *)FontDataSjis + 0x24));
        break;
    case 3:
    case 4:
    case 5:
        font = (char *)fontData + 0xF4020;
        FontDataAnsi = fontData;
        result = ReadFont((int)font, 0, (int)fontData);
        if (result == 0) return 0;
        base = FontDataAnsi;
        result = *(int *)((char *)base + 0x24);
        *(int *)((char *)base + 0x24) = (result + 0x1F) & ~0x1F;
        ExpandFontSheet(FontDataAnsi, (char *)base + result, (char *)FontDataAnsi + *(int *)((char *)FontDataAnsi + 0x24));
        FontDataSjis = (void *)((char *)FontDataAnsi + 0x20120);
        result = ReadFont((int)font, 1, (int)FontDataSjis);
        if (result == 0) return 0;
        base = FontDataSjis;
        result = *(int *)((char *)base + 0x24);
        *(int *)((char *)base + 0x24) = (result + 0x1F) & ~0x1F;
        ExpandFontSheet(FontDataSjis, (char *)base + result, (char *)FontDataSjis + *(int *)((char *)FontDataSjis + 0x24));
        break;
    }
    return 1;

#undef FontDataAnsi
#undef FontDataSjis
}

/* Looks the first character of `str` up in the loaded font and says where to
 * draw it: *texOut is the start of the 4-bit glyph sheet that holds its cell,
 * *xOut and *yOut that cell's pixel position inside the sheet, *widthOut (when
 * given) the character's advance; the return is the rest of the string. */
char *OSGetFontTexture(char *str, void **texOut, int *xOut, int *yOut, int *widthOut) {
    unsigned short encode;
    volatile OSFontHeader *font;
    int code;
    int sheet;
    int tmp;
    int numRestTex;
    unsigned short tilesWide;
    int row;
    int col;
    char *(*parseString)(int, char *, int **, int *);
    char *next;
    /* The parser (ParseStringS/ParseStringW for the current encoding) hands
     * back the font the character belongs to and its glyph index. */
    encode = OSGetFontEncode();
    parseString = (char *(*)(int, char *, int **, int *))FontParseString;
    next = parseString(encode, str, (int **)&font, &code);
    /* Glyphs lie sheetNumCol by sheetNumRow deep on one sheet image. */
    sheet = code / (font->sheetNumCol * font->sheetNumRow);
    *texOut = (char *)font + font->sheetImageOfs + font->sheetSize * sheet;
    tilesWide = font->sheetNumCol;
    tmp = sheet * tilesWide;
    numRestTex = code - tmp * font->sheetNumRow;
    row = numRestTex / tilesWide;
    col = numRestTex - row * tilesWide;
    *xOut = col * font->cellWidth;
    *yOut = row * font->cellHeight;
    if (widthOut != 0)
        *widthOut = *(unsigned char *)((char *)font + font->widthTableOfs + code);
    return next;
}

/* Returns the rest of `str` after one encoded character and, in *widthOut when
 * given, that character's glyph advance from the loaded font's width table. */
char *OSGetFontWidth(char *str, int *widthOut) {
    #define __FontParseString FontParseString
    OSFontHeader *font;
    int code;
    unsigned short encoding = OSGetFontEncode();
    str = ((char *(*)(int, char *, int **, int *))__FontParseString)((int)encoding, str, (int **)&font, &code);
    if (widthOut) *widthOut = *(unsigned char *)((char *)font + font->widthTableOfs + code);
    return str;
    #undef __FontParseString
}
