// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

int isResourceRegistered(void);
int RegisterTextureByName(int, int);
/* Destroys/resets a 12-byte object, zeroing its three fields, and frees it when deleting > 0. */
/* Global-object destructor for the render entry: zeroes its three 32-bit fields and frees it (ring id 3) when shouldDelete > 0. */ void *destroyGlobalRenderEntry(void *entry, int shouldDelete) {
    if (entry != 0) {
        if (entry != 0) {
            *(int *)entry = 0;
            *((int *)entry + 1) = 0;
            *((int *)entry + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(entry);
    }
    return entry;
}

/* Global-object destructor: zero the 3-word list header and free the 16-slot list when shouldDelete is set. */ void *destroyGlobalRenderEntryList(void *object, int shouldDelete) {
    /* Reset the object's three 32-bit fields to 0, then free it when shouldDelete > 0 (deleting-destructor helper). */
    if (object != 0) {
        if (object != 0) {
            *(int *)object = 0;
            *((int *)object + 1) = 0;
            *((int *)object + 2) = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(object);
    }
    return object;
}

#pragma push
#pragma dont_inline on
/* Load a texture slot by name (used by loadMatMapLayers): register the texture by name (type 0) when the path is valid and its resource resolves, else return -2. */ int loadTextureByPath(int texturePath) {
    int isReady = 0;
    if (texturePath != 0 && isResourceRegistered() != 0) isReady = 1;
    if (isReady != 0) return RegisterTextureByName(texturePath, 0);
    return -2;
}
#pragma pop

/* Releases the texture handle stored at handlePtr, then invalidates the slot with -2. */ void releaseTrackedTexture(int *handlePtr) {
    /* Releases the handle if set, then marks it as invalid (-2). */
    int handle = *handlePtr;
    if (handle != -2) {
        releaseTextureRef(handle);
        *handlePtr = -2;
    }
}

/* Maps a signed world X coordinate to a rounded 9-bit grid texel index: (worldX + 0x200) / 2. */ int worldXToTexelX(int worldX) {
    /* Map a signed world X coordinate to a rounded 9-bit grid index (0..0x1FF):
     * round (worldX + 0x200)/2.  The Y counterpart is worldYToTexelY. */
    return (worldX + 0x200) / 2;
}

/* World Y to flipped 9-bit texel index: round (Y+0x200)/2, mirror about 0x1FF. */
short worldYToTexelY(int worldY) {
    unsigned int biased = (unsigned int)worldY + 0x200;
    unsigned int sign = biased >> 31;
    int rounded = (int)sign + (int)biased;
    return (short)(0x1FF - (rounded >> 1));
}

extern int releaseTextureRef(int);
extern int sMatMapLayerTextures[];
extern int writeTexelNibble(short, short, unsigned int);
#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* For each of the six material-map layer textures, if its byte at (worldX, worldY)
 * changes between oldValues and newValues, write the new byte (replicated to all
 * four nibbles) into that layer's texture. */
/* For each of the six material-map layers whose weight byte at (worldX, worldY) changed between oldValues and newValues, write the new weight (replicated to all four nibbles) into that layer's texture. */ void updateMatMapLayerTexels(short worldX, int worldY, unsigned char *newValues, unsigned char *oldValues) {
    int *layer;
    short texX;
    int texY;
    int i;
    texX = worldXToTexelX(worldX);
    texY = worldYToTexelY(worldY);
    layer = sMatMapLayerTextures;
    i = 0;
    do {
        int texture = *layer;
        if (texture != 0) {
            unsigned char newValue = *newValues;
            if (newValue != *oldValues) {
                unsigned int packedValue = ((unsigned int)newValue << 24) | ((unsigned int)newValue << 16) |
                                      ((unsigned int)newValue << 8) | newValue;
                ((void (*)(void *, int, int, unsigned int))writeTexelNibble)(
                    (void *)texture, texX, texY, packedValue);
            }
        }
        i += 1;
        layer += 1;
        oldValues++;
        newValues++;
    } while (i < 6);
}

extern void *allocSimpleTgaBuffer(int, int);
extern void freeSimpleTgaBuffer(void *);
extern int saveSimpleTga(int, void *);
extern char *strchr(const char *, int);
extern char sTgaExtension;
#pragma push
#pragma scheduling off
int dumpMatMapLayers(void *namePath, int layerSetIndex) {
#pragma scheduling on
    /* Render one material-map layer set into a 0x200x0x200 TGA: each texel composites the
       low bytes of the three layer textures in sMatMapLayerTextures[layerSetIndex] (one per
       byte, X flipped), then saves it beside namePath with its extension replaced by
       ".tga" (sTgaExtension). */
    struct Image {
        unsigned int width;
        int height;
        unsigned int *pixels;
    };
    struct Image *image;
    int *layers;
    int *layerPtr;
    int y, x, pixel, shift, layerCount;
    char filename[0x80];
    int nameSpaceLeft;
    char *dst;
    char *src;
    int suffixSpaceLeft;
    char *dst2;
    char *dot;
    char *name;

    name = (char *)namePath;
    image = (struct Image *)allocSimpleTgaBuffer(0x200, 0x200);
    if (image != 0) {
        layers = &sMatMapLayerTextures[layerSetIndex];
        for (y = 0; y < 0x200; y++) {
            for (x = 0; x < 0x200; x++) {
                pixel = 0;
                layerPtr = layers;
                for (layerCount = 0, shift = 0; layerCount < 3; layerCount++, layerPtr++, shift += 8) {
                    if (*layerPtr != 0) {
                        pixel |= ((drSampleTexture((void *)*layerPtr, y, x) >> 8) & 0xFF) << shift;
                    }
                }
                {
                    int row = image->height - 1 - x;
                    image->pixels[row * image->width + y] = pixel;
                }
            }
        }
        dst = filename;
        nameSpaceLeft = 0x80;
        goto body1;
        for (;;) {
            if (--nameSpaceLeft <= 0) {
                *--dst = 0;
                break;
            }
body1:
            *dst++ = *name++;
            if (dst[-1] == 0) break;
        }
        if (strchr(filename, '.') != 0) {
            dot = strchr(filename, '.');
            *dot = 0;
        }
        dst2 = filename;
        suffixSpaceLeft = 0x80;
        src = (char *)&sTgaExtension;
        goto scan;
        for (;;) {
            suffixSpaceLeft--;
            dst2++;
scan:
            if (*dst2 == 0) break;
        }
        if (suffixSpaceLeft > 0) {
            goto body2;
            for (;;) {
                if (--suffixSpaceLeft <= 0) {
                    *--dst2 = 0;
                    break;
                }
body2:
                *dst2++ = *src++;
                if (dst2[-1] == 0) break;
            }
        }
        saveSimpleTga((int)filename, image);
        freeSimpleTgaBuffer(image);
    }
}
#pragma pop
void loadMatMapLayers(void) {
    /* Loads the six material-map layers (matmap/matmap2 times b/g/r), saving each
     * layer's file handle and the texture index it maps to, panicking when a layer
     * texture is missing; finally caches the soft-water-map present flag. */
    extern int sMatMapNamePrefix;
    extern int sMatMap2NamePrefix;
    extern int sMatMapLayerHandles[];
    extern int sMatMapLayerTextures[];
    extern signed char sMatMapChannelSuffixes;
    extern signed char sSoftWaterPresentFlag;
    extern char sMatMapPathFormat[];
    extern char sNoMatMapTexturePanicMsg[];
    extern void boundedSprintf(char *, int, char *, ...);
    extern void Abend_Panic(char *, ...);
    extern int getTextureSlotTexObj(int);
    extern signed char isSoftWaterMapPresent(void);
    char path[0x20];
    int prefixes[2];
    register int *handleOut;
    register int *textureOut;
    register int layer;
    register signed char *suffix;
    int handle;
    int texture;

    prefixes[0] = sMatMapNamePrefix;
    handleOut = sMatMapLayerHandles;
    textureOut = sMatMapLayerTextures;
    prefixes[1] = sMatMap2NamePrefix;
    layer = 0;
    suffix = &sMatMapChannelSuffixes;
    for (; layer < 6;) {
        boundedSprintf(path, 0x20, sMatMapPathFormat, prefixes[layer / 3], suffix[layer % 3]);
        handle = loadTextureByPath((int)path);
        *handleOut = handle;
        if (handle == -2) {
            Abend_Panic(sNoMatMapTexturePanicMsg, layer);
        }
        handle = *handleOut;
        if (handle == -2) {
            texture = 0;
        } else {
            texture = getTextureSlotTexObj(handle);
        }
        layer += 1;
        *textureOut = texture;
        handleOut++;
        textureOut++;
    }
    sSoftWaterPresentFlag = isSoftWaterMapPresent();
}
#pragma pop
#pragma push
#pragma scheduling invalid_target
#pragma inline_depth(0)
/* Release up to 6 tracked material-map layer texture handles and clear their flags in sMatMapLayerTextures. */ void releaseMatMapLayerTextures(void) {
    /* Release up to 6 tracked resource handles in sMatMapLayerHandles and clear their corresponding flags in sMatMapLayerTextures. */
    extern int sMatMapLayerHandles[];
    extern int sMatMapLayerTextures[];
    int *handle = sMatMapLayerHandles;
    int *flag = sMatMapLayerTextures;
    int i = 0;
    do {
        releaseTrackedTexture(handle);
        i += 1;
        *flag = 0;
        handle++;
        flag++;
    } while (i < 6);
}

#pragma use_lmw_stmw off
unsigned char fn_802BBD38(int arg0, int arg1, int arg2) {
    extern signed char sSoftWaterPresentFlag;
    extern int drSampleTexture(void *, int, int);
    int *slot;
    int value;
    int x;
    short y;
    int x2;
    int y2;
    register int result;

    if ((unsigned char)sSoftWaterPresentFlag != 0)
        return (unsigned char)(~((arg2 - 1) | (1 - arg2)) >> 31);

    result = 0;
    slot = sMatMapLayerTextures + arg2;
    value = *slot;
    if (value != 0) {
        unsigned char invalid;
        x = worldXToTexelX(arg0);
        y = worldYToTexelY(arg1);
        invalid = 0;
        if ((short)x < 0 || (short)x >= 0x200 || y < 0 || y >= 0x200)
            invalid = 1;

        if (invalid == 0) {
            y2 = (short)worldYToTexelY(arg1);
            x2 = (short)worldXToTexelX(arg0);
            value = *slot;
            return (unsigned char)(((unsigned int)((int (*)(void *, int, int))drSampleTexture)(
                (void *)value, x2, y2)) >> 8);
        } else {
            result = ~((arg2 - 2) | (2 - arg2)) >> 31;
        }
    }
    return (unsigned char)result;
}
  extern int sMatMapLayerHandles[];
extern void releaseTrackedTexture(int*);
extern int drSampleTexture(void *, int, int);
extern int Abend_Log(const char*, ...);
extern char kFmtAtCoordSum[];
#pragma scheduling invalid_target
#pragma push
#pragma use_lmw_stmw off
/* Verify the matmap layer weights: scan every pixel of the 0x200x0x200 map, sum the 8-bit samples of the six sMatMapLayerTextures, and log any pixel whose sum is not 0xFF. */ void verifyMatMapLayerWeights(void) {
    #define sBadWeightFmt kFmtAtCoordSum
    #define sLayerTextures sMatMapLayerTextures
    #define sampleTexture drSampleTexture
    #define logMessage Abend_Log
    int *layerTex;
    int px;
    int py;
    unsigned int weightSum;
    int layerIdx;
    /* Scans every point of the 0x200 x 0x200 lightweight colormap and logs any
     * pixel whose six matmap layers do not add up to 0xFF. */
    for (px = 0; px < 0x200; px++) {
        for (py = 0; py < 0x200; py++) {
            weightSum = 0;
            for (layerIdx = 0, layerTex = sLayerTextures; layerIdx < 6; layerIdx++, layerTex++) {
                if (*layerTex != 0) {
                    weightSum += ((unsigned int)((int (*)(void *, int, int))sampleTexture)(
                        (void *)*layerTex, px, py) >> 8) & 0xFF;
                }
            }
            if (weightSum != 0xFF) {
                logMessage(sBadWeightFmt, px, py, weightSum);
            }
        }
    }
    #undef logMessage
    #undef sampleTexture
    #undef sLayerTextures
    #undef sBadWeightFmt
}
#pragma pop
extern int isSaveStateClear(void);
extern void clearHeapVerboseFlag(void);
extern void setHeapVerboseFlag(void);
extern int dumpMatMapLayers(void *, int);
extern int sMatMapFileName;
extern int sMatMap2FileName;
#pragma push
#pragma scheduling invalid_target
void setupMaterialMapImages(void) {
    /* Debug "Material-Map" view setup: check that the six matmap layer weights add
     * up to 0xFF everywhere, then save the two composite images -- "matmap" from
     * layers 0-2 and "matmap2" from layers 3-5. The heap-check flag is cleared
     * around the dump and put back the way it was afterwards. */
    register int checksOffBefore;
    register unsigned char checksOff;

    verifyMatMapLayerWeights();
    checksOffBefore = isSaveStateClear(); /* nonzero when the heap checks are already off */
    checksOff = (unsigned char)checksOffBefore;
    if (checksOff == 0)
        clearHeapVerboseFlag(); /* turn the heap checks off while dumping */
    dumpMatMapLayers(&sMatMapFileName, 0);
    dumpMatMapLayers(&sMatMap2FileName, 3);
    checksOff = (unsigned char)checksOffBefore;
    if (checksOff == 0)
        setHeapVerboseFlag(); /* turn them back on */
}
#pragma pop
extern const char sInvalidChecksumMessage[];
#pragma push
#pragma scheduling invalid_target
/* Logs the six channel bytes and the index when their checksum is not 0xFF. */
void logInvalidChannelChecksum(unsigned char *bytes, int channelIndex) {
    register unsigned int byte5;
    register unsigned int byte4;
    register unsigned int byte3;
    register unsigned int byte2;
    register unsigned int byte1;
    register unsigned int byte0;
    unsigned int sum;

    byte0 = bytes[0];
    byte1 = bytes[1];
    byte2 = bytes[2];
    byte3 = bytes[3];
    byte4 = bytes[4];
    byte5 = bytes[5];
    sum = byte0 + byte1;
    sum += byte2;
    sum += byte3;
    sum += byte4;
    sum += byte5;
    if (sum != 0xFF) {
        Abend_Log(sInvalidChecksumMessage, byte0, byte1, byte2,
                    byte3, byte4, byte5, channelIndex);
    }
}
#pragma pop
/* Expands the high 4-bit nibble of a packed material-map byte into the two equal nibbles of a texel weight (used by normalizeLayerWeights). */ int expandPackedNibble(unsigned char packedNibble) {
    int highNibble = (packedNibble >> 4) & 0xF;
    /* Expand the high 4-bit nibble into a byte whose two nibbles are equal. */
    return __rlwimi(highNibble, packedNibble, 0, 24, 27);
}

#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
#pragma use_lmw_stmw off
/* Normalize the six material-layer weights in place: expand each packed
   nibble, then trim the total down to 0xFF by taking the excess from the
   changed layer if it can spare it, otherwise spreading it over the others. */
void normalizeLayerWeights(unsigned char *weights, int changedIndex, int skipIndex) {
    register unsigned char *base = weights;
    register int index = changedIndex;
    register int skip = skipIndex;
    register int i = 0;
    register int weight0;
    register int weight1;
    register int weight2;
    register int weight3;
    register int weight4;
    register int weight5;
    register int sum;
    register int j;
    int excess;
    int take;

    do {
        weights[i] = (unsigned char)expandPackedNibble(weights[i]);
        i++;
    } while (i < 6);

    weight0 = base[0];
    weight1 = base[1];
    weight2 = base[2];
    weight3 = base[3];
    weight4 = base[4];
    weight5 = base[5];
    sum = weight0 + weight1;
    sum += weight2;
    sum += weight3;
    sum += weight4;
    sum += weight5;
    if (sum != 0xFF) {
        take = base[index];
        excess = sum - 0xFF;
        if (take >= excess) {
            base[index] = take - excess;
            return;
        }
        j = 0;
        while (sum != 0xFF && j < 6) {
            if (j != skip) {
                take = *base;
                excess = sum - 0xFF;
                if (excess < take) {
                    take = excess;
                }
                sum -= take;
                *base -= take;
            }
            j++;
            base++;
        }
    }
}
#pragma pop
extern int getWaterLayerMode(void);
extern void *memset(void *, int, unsigned long);
extern float lbl_80564D00;
extern float lbl_80564D04;
extern double lbl_80564D08;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
int paintWaterLayer(short arg0, int arg1, int arg2, signed char arg3, float farg0) {
    unsigned char sp10[6];
    unsigned char sp8[6];
    int x;
    int cur;
    short y;
    int bad;
    unsigned char base, old;
    int i, k;
    unsigned char *w;
    int result;
    result = 0;
    cur = getWaterLayerMode();
    if (arg2 != cur) {
        x = worldXToTexelX(arg0);
        y = worldYToTexelY(arg1);
        bad = 0;
        if ((short)x < 0 || (short)x >= 0x200 || y < 0 || y >= 0x200) bad = 1;
        if (bad == 0) {
            w = sp10;
            for (i = 0; i < 6; i++) { *w = fn_802BBD38(arg0, arg1, i); w++; }
            if (cur == -1 || sp10[cur] < 0x80) {
                if (cur == -1) base = 0;
                else base = sp10[cur];
                memset(sp8, 0, 6);
                sp8[arg2] = arg3;
                for (k = 0; k < 6; ++k) {
                    float b = (float)sp8[k];
                    float a = (float)sp10[k];
                    float f = a + farg0 * (b - a);
                    if (f < 0.0f) f = f - 0.5f;
                    else f = 0.5f + f;
                    sp8[k] = (int)f & 0xFF;
                }
                if (cur != -1) {
                    old = sp8[cur];
                    sp8[cur] = base;
                    if (old > base) sp8[arg2] = sp8[arg2] - (old - base);
                    else sp8[arg2] = sp8[arg2] - (base - old);
                }
                normalizeLayerWeights(sp8, arg2, cur);
                logInvalidChannelChecksum(sp8, arg2);
                updateMatMapLayerTexels(arg0, arg1, sp8, sp10);
                result = 1;
            }
        }
    }
    return result;
}
#pragma pop
extern int sMatMapLayerHandles[4];
/* Return the stored file handle of material-map layer index from the sLayerHandles table (sMatMapLayerHandles). */
int __AXGetStackHead_802BC30C(int index) { return sMatMapLayerHandles[index]; }
extern int releaseTextureRef(int);
extern int sMatMapLayerTextures[6];
extern int writeTexelNibble(short, short, unsigned int);
