// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int FileLookupSecondary(void);
extern int readFileExact(int, void *, int);
extern void closeFileHandle(int *);
extern void freeRingAllocBlock(void *);
extern int checkTgaFile(void *, int *, int *);
extern void *allocSimpleTgaBuffer(int, int);
extern int readTgaPixelData(int, int, int);
extern void *fn_801284E8(void *, int);

/* The image files this module reads and writes carry the 18-byte header of an
 * uncompressed true-color TGA (Targa):
 *
 *   0x00  id length            0x08  x origin
 *   0x01  colour-map type      0x0A  y origin
 *   0x02  image type           0x0C  width  (u16)
 *   0x03  colour-map spec      0x0E  height (u16)
 *   0x10  bits per pixel       0x11  image descriptor
 *
 * Only type 2 (true-color, uncompressed) at 24 or 32 bits per pixel is
 * supported; the pixel data follows the header. */
#define TGA_HEADER_SIZE 0x12
#define TGA_IMAGE_TYPE 2   /* only TGA_TYPE_TRUECOLOR is read */
#define TGA_TYPE_TRUECOLOR 2
#define TGA_WIDTH 0xC
#define TGA_HEIGHT 0xE
#define TGA_DEPTH 0x10     /* TGA_DEPTH_24 or TGA_DEPTH_32 */
#define TGA_DEPTH_24 0x18
#define TGA_DEPTH_32 0x20
/* Return 1 if a TGA header's bits-per-pixel field is a supported depth
 * (32-bit or 24-bit), otherwise 0. */
/* Return 1 if a TGA header's bits-per-pixel field is a supported depth (32- or 24-bit), otherwise 0. */ int isSupportedTgaDepth(unsigned char bitsPerPixel) {
    int supported = 0;
    if (bitsPerPixel == TGA_DEPTH_32 || bitsPerPixel == TGA_DEPTH_24) {
        supported = 1;
    }
    return supported;
}

#pragma dont_inline on
int checkTgaFile(void *path, int *width, int *height) {
    /* Open the TGA file at `path` (its name rides in r3 into FileLookupSecondary),
     * read its 18-byte header, and report success plus the image's dimensions when
     * the header describes an uncompressed true-color image of a supported depth. */
    int result = 0;
    int handle;
    char header[TGA_HEADER_SIZE];

    handle = FileLookupSecondary();
    if (handle != -1) {
        if (readFileExact(handle, header, TGA_HEADER_SIZE) != 0 &&
            (unsigned char)header[TGA_IMAGE_TYPE] == TGA_TYPE_TRUECOLOR &&
            isSupportedTgaDepth((unsigned char)header[TGA_DEPTH]) != 0) {
            result = 1;
            *width = *(unsigned short *)(header + TGA_WIDTH);
            *height = *(unsigned short *)(header + TGA_HEIGHT);
        }
        closeFileHandle(&handle);
    }
    return result;
}
#pragma dont_inline reset
/* Allocation tag "SimpleTGA" used for the image buffers this module allocates. */
extern char lbl_8034A4E0[];
#define sSimpleTga lbl_8034A4E0

#pragma dont_inline on
#pragma scheduling invalid_target
#pragma scheduling on
/* CheckTgaHeader: is `header` an uncompressed true-color TGA that can be read
 * as `pixelCount` pixels?  Its image type must be true-color, its bits-per-
 * pixel one of the supported depths, and its width * height must be exactly
 * `pixelCount`. */
/* Return 1 if header is an uncompressed true-color TGA whose width*height equals pixelCount. */ int checkTgaHeader(const void *header, int pixelCount) {
    int ok = 0;
    if (*(const unsigned char *)((const char *)header + TGA_IMAGE_TYPE) != TGA_TYPE_TRUECOLOR) goto out;
    if (isSupportedTgaDepth(*(const unsigned char *)((const char *)header + TGA_DEPTH)) == 0) goto out;
    if (pixelCount != *(const unsigned short *)((const char *)header + TGA_WIDTH) * *(const unsigned short *)((const char *)header + TGA_HEIGHT)) goto out;
    ok = 1;
out:
    return ok;
}
/* Reads a count of values from an open file into output, using 32-bit or 24-bit entries based on the header. */
/* Read a TGA file's pixel data into a buffer, using one 32-bit read for 32-bit images or 24-bit entries expanded to 32 bits otherwise. */ int readTgaPixelData(int unused, int pixels, int pixelCount) {
    int ok = 0;
    int file;
    char header[0x12];
    int pixel;
    int i;

    file = FileLookupSecondary();
    if (file != -1) {
        if (readFileExact(file, header, 0x12) != 0 &&
            checkTgaHeader(header, pixelCount) != 0) {
            if ((unsigned char)header[0x10] == 0x20) {
                ok = readFileExact(file, (void *)pixels, pixelCount * 4);
            } else {
                ok = 1;
                i = 0;
                while (ok != 0 && i < pixelCount) {
                    if (readFileExact(file, &pixel, 3) != 0) {
                        *(int *)(pixels + i * 4) = pixel;
                    } else {
                        ok = 0;
                    }
                    i++;
                }
            }
        }
        closeFileHandle(&file);
    }
    return ok;
}

#pragma dont_inline on
/* Allocate a simple 2D buffer (e.g. TGA/image grid) with header: width, height, and pointer to data after header. */
/* Allocate a 32-bit TGA image buffer: a 12-byte header (width, height, data pointer) followed by width*height RGBA pixels. */ void *allocSimpleTgaBuffer(int width, int height) {
    int pixelBytes = width * height * 4;
    char *image = fn_801284E8(lbl_8034A4E0, pixelBytes + 0xC);

    *(int *)image = width;
    *(int *)(image + 4) = height;
    *(void **)(image + 8) = image + 0xC;
    return image;
}
/* Load the TGA at `path` into a simple image buffer (width/height header + pixel data), or NULL on failure. */ void *loadSimpleTga(void *path) {
    /* Open a 2D image (TGA-like) at path, allocate a width/height/pixels buffer,
       read its pixel data into it, and return the buffer (or NULL on failure). */
    int width;
    int height;
    void *image = 0;
    if (checkTgaFile(path, &width, &height) != 0) {
        image = allocSimpleTgaBuffer(width, height);
        readTgaPixelData((int)path, *(int *)((char *)image + 8),
                    *(int *)image * *(int *)((char *)image + 4));
    }
    return image;
}
#pragma scheduling on
void freeSimpleTgaBuffer(void *image) {
    /* Destroy a 2D image buffer: clear its pixel-data pointer field at +8,
       then release the buffer itself via freeRingAllocBlock. */
    *(int *)((char *)image + 8) = 0;
    freeRingAllocBlock(image);
}

extern void *memset(void *, int, unsigned int);
extern int FileOpenSecondary(int, int, int);
extern int File_writeExact(int, void *, int);
extern void Abend_Log(char *, int);
extern char sSaveSimpleTgaError[]; /* "save_simple_tga: Can't create \"%s\"" error format */
#define sSaveTgaErr sSaveSimpleTgaError
#pragma push
#pragma scheduling on
/* Saves an image buffer (width/height at +0/+4, pixels at +8) as a 32-bit TGA file with an 18-byte header. */ int saveSimpleTga(int filePath, const void *image) {
    int result = 0;
    int width;
    int height;
    int fileHandle;
    unsigned char header[0x12];

    /* Save an image as a simple 32-bit TGA file: build an 18-byte header from
     * the width/height in image, write it and the pixel data, and report
     * success (1) or log an error and return 0 on failure. */
    memset(header, 0, 0x12);
    width = *(const int *)image;
    header[2] = 2;
    height = *(const int *)((const char *)image + 4);
    *(short *)(header + 0xC) = (short)width;
    *(short *)(header + 0xE) = (short)height;
    header[0x10] = 0x20;
    fileHandle = FileOpenSecondary(filePath, height, width);
    if (fileHandle != -1) {
        File_writeExact(fileHandle, header, 0x12);
        File_writeExact(fileHandle, *(void * const *)((const char *)image + 8),
                    *(const int *)((const char *)image + 4) * (*(const int *)image * 4));
        closeFileHandle(&fileHandle);
        result = 1;
    } else {
        ((void (*)(char *, ...))Abend_Log)(sSaveSimpleTgaError, filePath);
    }
    return result;
}
#pragma pop
