// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int isResourceHandleValid(int);
extern int releaseTextureRef(int);
extern int RegisterTextureByName(const char *, int);
extern int Abend_Log(const char *, ...);
extern int sLineTextureHandle;
extern char sLineTextureName[];
extern char sLineTextureError[];
#pragma scheduling invalid_target
/* Load the line-effect texture handle; log an error if the handle is invalid. */ void loadLineTexture(void) {
    /* Load the line-effect texture handle; log an error if the handle is invalid. */
    sLineTextureHandle = RegisterTextureByName(sLineTextureName, 0);
    if (isResourceHandleValid(sLineTextureHandle) == 0) {
        Abend_Log(sLineTextureError);
    }
}
#pragma scheduling on

void releaseLineTexture(void) {
    /* Release the line-effect texture, if its handle is still valid. */
    if (isResourceHandleValid(sLineTextureHandle) != 0) {
        releaseTextureRef(sLineTextureHandle);
    }
}

/* True unless the resource handle is one of the invalid sentinels -1 (load failed) or -2 (not found). */ int isResourceHandleValid(int handle) {
    /* Return 0 for the invalid resource-handle sentinels -1/-2, 1 otherwise. */
    if (handle == -1)
        goto invalid;
    if (handle != -2)
        goto valid;
invalid:
    return 0;
valid:
    return 1;
}
