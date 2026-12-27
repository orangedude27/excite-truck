#include <revolution/vf.h>

/* Excite Truck symbol-name aliases */
#define VFiPFCODE_CP932_OEMCharWidth cp932OemCharWidth
#define VFiPFCODE_CP932_UnicodeCharWidth cp932UnicodeCharWidth
#define VFiPFCODE_CP932_isUnicodeMBchar cp932IsUnicodeMBchar

s32 VFiPFCODE_CP932_OEM2Unicode(const s8* cp932_src, u16* uc_dst) {
    u8 cp932_lead;
    u8 cp932_trail;
    s32 lead_index;
    s32 trail_index;

    cp932_lead = (u8)cp932_src[0];
    cp932_trail = (u8)cp932_src[1];

    if (cp932_lead < 0x80) {
        *uc_dst = cp932_lead;
        return VFiPFCODE_Combine_Width(1, 2);
    }

#if defined(VERSION_R4QK01)
    if (0xA1 <= cp932_lead && cp932_lead <= 0xDF) {
#else
    if (cp932_lead >= 0xA1 && cp932_lead <= 0xDF) {
#endif
        *uc_dst = cp932_lead + 0xFEC0;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    if (cp932_lead == 0x80 || cp932_lead == 0x85 || cp932_lead == 0x86 || cp932_lead == 0xA0 || cp932_lead == 0xEB || cp932_lead == 0xEC || (cp932_lead >= 0xEF && cp932_lead <= 0xF9) || (cp932_lead >= 0xFD && cp932_lead == 0xFF)) {
        *uc_dst = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    if (cp932_trail >= 0xFD) {
        *uc_dst = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    if ((cp932_lead >= 0x81) && (cp932_lead <= 0x84)) {
        lead_index = cp932_lead - 0x81;
    } else if ((cp932_lead >= 0x87) && (cp932_lead <= 0x9F)) {
        lead_index = cp932_lead - 0x83;
    } else if ((cp932_lead >= 0xE0) && (cp932_lead <= 0xEA)) {
        lead_index = cp932_lead - 0xC3;
    } else if ((cp932_lead >= 0xED) && (cp932_lead <= 0xEE)) {
        lead_index = cp932_lead - 0xC5;
    } else if ((cp932_lead >= 0xFA) && (cp932_lead <= 0xFC)) {
        lead_index = cp932_lead - 0xD0;
    } else {
        *uc_dst = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    trail_index = cp932_trail - 0x40;
    if (trail_index < 0 || trail_index >= 189) {
        *uc_dst = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    *uc_dst = cp932_to_unicode[lead_index][trail_index];
    if (*uc_dst == 0) {
        *uc_dst = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    return VFiPFCODE_Combine_Width(2, 2);
}

/* Convert a Unicode code point (read little-endian from *uc_src) to CP932 OEM
 * bytes in cp932_dst; returns the combined character widths, writing '_' when the
 * code point has no CP932 mapping. */
s32 VFiPFCODE_CP932_Unicode2OEM(const u16* uc_src, s8* cp932_dst) {
    s32 i;
    s32 j;
    u16* p_table;
    u8 uc_lead;
    u8 uc_trail;
    u16 uc;
    u16 cp932;

    u16 temp;  // Extra variable. Not in DWARF.

    uc_lead = *uc_src & 0xFF;
    uc_trail = *uc_src >> 8;

    if ((uc_lead < 0x80) && (uc_trail == 0)) {
        cp932_dst[0] = (u8)uc_lead;
        cp932_dst[1] = 0;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    uc = (u16)((uc_trail << 8) + uc_lead);
    if ((0xFF61 <= uc) && (uc <= 0xFF9F)) {
        temp = (u16)(uc - 0xFEC0);
        cp932_dst[0] = (u8)(temp);
        cp932_dst[1] = 0;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    if (uc == 0x5F) {
        cp932_dst[0] = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    i = 0;
    while (i < 45) {
        p_table = (u16*)cp932_to_unicode[i];
        j = 0;
        while (j < 189) {
            if (*p_table == uc) {
                break;
            }
            j++;
            p_table++;
        }
        if (j < 189) {
            break;
        }
        i++;
    }

    if (j == 189) {
        cp932_dst[0] = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    if ((i >= 0) && (i <= 3)) {
        cp932 = ((i + 0x81) << 8) | (j + 0x40);
    } else if ((i >= 4) && (i <= 0x1C)) {
        cp932 = ((i + 0x83) << 8) | (j + 0x40);
    } else if ((i >= 0x1D) && (i <= 0x27)) {
        cp932 = ((i + 0xC3) << 8) | (j + 0x40);
    } else if ((i >= 0x28) && (i <= 0x29)) {
        cp932 = ((i + 0xC5) << 8) | (j + 0x40);
    } else if ((i >= 0x2A) && (i <= 0x2C)) {
        cp932 = ((i + 0xD0) << 8) | (j + 0x40);
    } else {
        cp932_dst[0] = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

#if defined(VERSION_R4QK01)
    cp932_dst[0] = (cp932 >> 8) & 0xFF;
    cp932_dst[1] = (u8)(cp932 & 0xFF);
#else
    cp932_dst[1] = (u8)(cp932 & 0xFF);
    cp932_dst[0] = (cp932 >> 8) & 0xFF;
#endif
    return VFiPFCODE_Combine_Width(2, 2);
}

/* CP932 OEM character-width callback of the VF codec table: convert one OEM
 * character to Unicode and return the OEM (source) side of the packed
 * character-width result, i.e. how many OEM bytes the character occupies. */
/* CP932 OEM character width: convert one OEM character to Unicode and return its OEM byte count. */ s32 cp932OemCharWidth(const s8* oemBytes) {
    u16 ucScratch;
    s32 width;
    s16 oemWidth;
    s16 uniWidth;

    width = VFiPFCODE_CP932_OEM2Unicode(oemBytes, &ucScratch);
    VFiPFCODE_Divide_Width(width, &oemWidth, &uniWidth);
    return oemWidth;
}

u32 VFiPFCODE_CP932_isOEMMBchar(s8 cp932, u32 num) {
    /* CP932 OEM lead-byte check: num picks which multi-byte lead ranges to test. */
#if defined(VERSION_R4QK01)
    u32 leadByte;
#else
    u8 leadByte;
#endif
    u32 isMultiByte;

    leadByte = (u8)cp932;
    isMultiByte = 0;

    switch (num) {
        case 1:
            isMultiByte = 0;
#if defined(VERSION_R4QK01)
            if ((0x81 <= leadByte && leadByte <= 0x9F) || (0xE0 <= leadByte && leadByte <= 0xFC)) {
#else
            if ((leadByte >= 0x81 && leadByte <= 0x9F) || (leadByte >= 0xE0 && leadByte <= 0xFC)) {
#endif
                isMultiByte = 1;
            }
            return isMultiByte;

        case 2:
            isMultiByte = 0;
#if defined(VERSION_R4QK01)
            if ((0x40 <= leadByte && leadByte <= 0x7E) || (0x80 <= leadByte && leadByte <= 0xFC)) {
#else
            if ((leadByte >= 0x40 && leadByte <= 0x7E) || (leadByte >= 0x80 && leadByte <= 0xFC)) {
#endif
                isMultiByte = 1;
            }
            return isMultiByte;
    }
    return isMultiByte;
}

s32 VFiPFCODE_CP932_UnicodeCharWidth(const u16* buf) {
    /* Unicode character width in CP932 OEM units (the game's build reports 1). */
#if defined(VERSION_R4QK01)
    return 2;
#else
    s8 tmp[2];
    s32 width;
    s16 oem_width;
    s16 uni_width;

    width = VFiPFCODE_CP932_Unicode2OEM(buf, tmp);
    VFiPFCODE_Divide_Width(width, &oem_width, &uni_width);

    return uni_width;
#endif
}

u32 VFiPFCODE_CP932_isUnicodeMBchar(u16 uc_src, u32 num) {
    /* CP932 never needs a multi-byte Unicode check: always reports single-byte.
     * Codec-table slot 0x5C of the VF manager block; see docs page
     * "VF CP932 character-encoding codec". */
    return 0;
}
