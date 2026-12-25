// strm — streaming ("StrmEnd: used %d of %d entries").
// Recovered TU window 0x802E72B8..0x802E7570 (see docs/attribution_analysis.md).
// Static-init thunk registerStaticDtorRecord8055FFD0 (+ .ctors slot 0x802ED60C) remains in
// auto/text_802E7570_.c pending a promotion pass.
  typedef struct {
      int startSector;
      int endSector;
      int size;
      char name[0x80];
  } StreamEntry;
  extern void fileStreamClose(void);
extern int closeFileHandle(int *);
extern int findStreamEntryBySector(int);
extern int FileLookup(void *);
extern void fileStreamSeek(int);
extern void File_read(int, void *, int);
extern unsigned char sStreamEntries[];
extern int sStreamEntryCount;
extern int sStreamNextSector;
extern signed char sStreamActive;
extern const char sStrmEndLogFormat[];
extern int Abend_Log(const char *, ...);
#pragma dont_inline on
/* Convert a byte count to the number of 2048-byte sectors needed to hold it,
   rounding up to the next whole sector. */
int bytesToSectors(int byteCount) {
    return (byteCount + 0x7ff) / 2048;
}

#pragma push
#pragma scheduling 603
/* Find the stream entry whose sector range [startSector, endSector) contains
 * `sector`; return its index in the entry table, or -1 if none matches. */
int findStreamEntryBySector(int sector) {
    unsigned char *streamEntry = sStreamEntries;
    int entryIndex = 0;
    int entriesLeft;
    for (entriesLeft = sStreamEntryCount; entriesLeft > 0; entriesLeft--) {
        if (sector >= *(int *)streamEntry && sector < *(int *)(streamEntry + 4))
            return entryIndex;
        streamEntry += 0x90;
        entryIndex++;
    }
    return -1;
}
#pragma pop

/* Begin a streaming session: reset the next-sector cursor and entry count, and mark streaming active. */ /* Begin a streaming session: reset the next-sector cursor and entry count, and mark streaming active. */ void StreamBegin(void) {
    sStreamNextSector = 0;
    sStreamEntryCount = 0;
    sStreamActive = 1;
}

#pragma push
#pragma scheduling 603
/* End streaming: clear sStreamActive and log how many of the 0x100 stream entries are in use and how many sectors were consumed. */ void StreamEnd(void) {
    sStreamActive = 0;
    Abend_Log(sStrmEndLogFormat, sStreamEntryCount, 0x100, sStreamNextSector);
}
#pragma pop
extern int stricmp(const char *, const char *);
extern int getFileSize(int); /* byte size of the open file */
#pragma push
#pragma scheduling 603
/* Find the stream entry for a file name, registering a new entry (name, sector
 * range and byte size) when the file is not loaded yet; returns the entry index
 * or -1 when the file is missing. */
int findOrAddStreamEntry(const char *name) {
    int fileIndex;
    int index;
    int remaining;
    char *dst;
    unsigned char ch;
    unsigned char *entry;
    int size;
    int sectorCount;
    entry = sStreamEntries;
    index = 0;
    goto search_test;
search_body:
    if (stricmp(name, (char *)(entry + 0x10)) == 0)
        return index;
    entry += 0x90;
    index++;
search_test:
    if (index < sStreamEntryCount)
        goto search_body;
    fileIndex = FileLookup((void *)name);
    if (fileIndex == -1)
        goto fail;
    index = sStreamEntryCount++;
    entry = sStreamEntries + index * 0x90;
    dst = (char *)(entry + 0x10);
    remaining = 0x80;
    goto copy_start;
dec:
    if (--remaining <= 0) {
        dst[-1] = 0;
        goto done;
    }
copy_start:
    ch = (unsigned char)*name++;
    *dst++ = (char)ch;
    if ((signed char)ch != 0)
        goto dec;
done:
    size = getFileSize(fileIndex);
    sectorCount = bytesToSectors(size);
    *(int *)entry = sStreamNextSector;
    sStreamNextSector += sectorCount;
    *(int *)(entry + 4) = sStreamNextSector;
    *(int *)(entry + 8) = size;
    closeFileHandle(&fileIndex);
    return index;
fail:
    return -1;
}
#pragma pop
/* Report the start sector (in 2048-byte units) and byte size of stream entry `index`. */ void getStreamEntryInfo(int index, int *outStartSector, int *outSize) {
    StreamEntry *entry = (StreamEntry *)(sStreamEntries + index * 0x90);
    *outStartSector = entry->startSector;
    *outSize = entry->size;
}

#pragma push
#pragma use_lmw_stmw off
/* Read from the stream: find the stream entry covering this sector, open its file, seek to the byte offset within it and read up to maxBytes into dst; return the file handle (or -1 on failure). */
/* Read from the stream: find the stream entry covering this sector, look up its file, seek to the byte offset within it and read up to maxBytes into dst; return the file handle (or -1 on failure). The caller's fileOffset is not used here. */ int StreamRead(int sector, void *dst, int maxBytes, int fileOffset) {
    unsigned char *entry;
    int bytesToRead;
    int entryIndex;
    int fileId;
    int byteOffset;
    entryIndex = findStreamEntryBySector(sector);
    if (entryIndex < 0) return -1;
    entry = sStreamEntries + entryIndex * 0x90;
    fileId = FileLookup(entry + 0x10);
    if (fileId == -1) return -1;
    byteOffset = (sector - *(int *)entry) << 11;
    ((void (*)(int, int))fileStreamSeek)(fileId, byteOffset);
    bytesToRead = (*(int *)(entry + 8) - byteOffset + 0x1f) & ~0x1f;
    if (bytesToRead > maxBytes) bytesToRead = maxBytes;
    File_read(fileId, dst, bytesToRead);
    return fileId;
}
#pragma pop
/* Stream-end callback thunk: tail-calls fileStreamClose to end the file stream for
 * the handle in r3 (the branch keeps the argument register intact). */
/* Stream-end callback thunk: tail-calls fileStreamClose for the handle in r3, keeping the argument register intact. */ void streamCloseThunk(void) { fileStreamClose(); }

/* Close a file/stream handle passed by value: forward its address so closeFileHandle invalidates the local copy. */
void closeStreamHandle(int handle) { closeFileHandle(&handle); }

