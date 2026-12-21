#include "types.h"
#include "string.h"

/* Debug-heap wrappers from text_801281A0_.c (tagged allocations): allocate an
   object ("new"), allocate an array ("new[]"), delete an object, delete an
   array. */
extern void fn_80128668(void);                    /* delete   */
extern void freeNewArrayBlock(s32 block);               /* delete[] */
extern void *operatorNew(s32 size, void *tag);    /* new      */
extern s32 operatorNewArray(s32 size, s32 *tag);       /* new[]    */

/* Heap tag strings: cursors are tagged "MemStreamPtr"; stream objects and
   their backing buffers are both tagged "MemStream". */
extern char memStreamPtrTag[]; /* "MemStreamPtr" */
extern char memStreamTagName[]; /* "MemStream"    */
extern char memStreamHeapTag[]; /* "MemStream"    */

/* A byte buffer of the given size allocated off the heap (heap tag
   "MemStream"); it is the storage a MemStreamPtr cursor reads and writes. */
typedef struct MemStream {
    u8 *buffer; /* 0x00 backing buffer, size bytes */
    s32 size;   /* 0x04 bytes the buffer holds */
} MemStream;

/* A read/write cursor over a MemStream (heap tag "MemStreamPtr"): the Read,
   Write and Seek helpers below work on pos, which they advance by what they
   moved. */
typedef struct MemStreamPtr {
    MemStream *stream; /* 0x00 buffer this cursor reads and writes */
    s32 pos;           /* 0x04 byte offset of the next access */
} MemStreamPtr;

/* MemStream_Create: allocate an 8-byte MemStream object tagged "MemStream":
   store the requested buffer size at +4 and allocate the backing buffer at +0.
        Returns NULL on allocation failure. */
void *MemStream_create(s32 bufferSize) {
    MemStream *stream = operatorNew(8, memStreamTagName);
    if (stream != 0) {
        stream->size = bufferSize;
        stream->buffer = (u8 *)operatorNewArray(bufferSize, (s32 *)memStreamHeapTag);
    }
    return stream;
}

#pragma scheduling invalid_target
/* MemStream_Destroy: free a stream's backing buffer (delete[]), clear its
   stored size, then delete the MemStream object itself. */
/* MemStream_Destroy: free a stream's backing buffer (delete[]), clear its stored size, then delete the MemStream object itself. */ void MemStream_destroy(MemStream *stream) {
    if (stream != 0) {
        freeNewArrayBlock((s32)stream->buffer);
        stream->size = 0;
        ((void (*)(void *))fn_80128668)(stream);
    }
}
#pragma scheduling on
/* MemStreamPtr_Create: allocate an 8-byte cursor tagged "MemStreamPtr" for the
   given stream, with its byte position set to 0. */
/* Allocates an 8-byte MemStreamPtr cursor tagged "MemStreamPtr" over stream, position 0. */ void MemStreamPtr_create(MemStream *stream) {
    MemStreamPtr *cursor = operatorNew(8, memStreamPtrTag);
    if (cursor != 0) { cursor->stream = stream; cursor->pos = 0; }
}
/* MemStreamPtr_Destroy: release a cursor block -- clear its stream pointer,
   stamp the position word with the 0x2bad2bad freed-memory poison, then free
   the block. */
/* MemStreamPtr_Destroy: release a cursor block -- clear its stream pointer, stamp the position word with the 0x2bad2bad freed-memory poison, then free the block. */ void MemStreamPtr_destroy(MemStreamPtr *cursor) {
    if (cursor == 0) return;
    cursor->stream = 0;
    cursor->pos = 0x2bad2bad;
    fn_80128668();
}

/* MemStreamPtr_Rewind: move a cursor back to byte 0 of its stream. */
void MemStreamPtr_rewind(MemStreamPtr *cursor) {
    cursor->pos = 0;
}

/* Set the byte position that the cursor's next read or write will use. */
void MemStreamPtr_seek(MemStreamPtr *cursor, s32 pos) {
    cursor->pos = pos;
}

/* MemStreamPtr_Tell: return the cursor's current byte position within its stream. */
s32 MemStreamPtr_tell(MemStreamPtr *cursor) {
    return cursor->pos;
}

/* MemStreamPtr_WriteWord: append one 32-bit word at the cursor and advance it. */
void MemStreamPtr_writeWord(MemStreamPtr *cursor, s32 value) {
    s32 data = value;
    memcpy(cursor->stream->buffer + cursor->pos, &data, 4);
    cursor->pos += 4;
}

/* MemStreamPtr_Write: copy size bytes from src into the stream at the cursor
   and advance it -- the block-write twin of the word write above. */
void MemStreamPtr_write(MemStreamPtr *cursor, const void *src, s32 size) {
    memcpy(cursor->stream->buffer + cursor->pos, src, size);
    cursor->pos += size;
}

/* MemStreamPtr_ReadWord: copy 4 bytes from the cursor's current position into
   dest, then advance the cursor past them. */
void MemStreamPtr_readWord(MemStreamPtr *cursor, void *destWord) {
    MemStream *stream = cursor->stream;
    memcpy(destWord, stream->buffer + cursor->pos, 4);
    cursor->pos += 4;
}

/* MemStreamPtr_GetPointer: return in *outPtr the address of the cursor's
   current position, then advance the cursor by advance bytes. */
/* MemStreamPtr_GetPointer: hand back (via outPtr) the address of the cursor's current byte, then move the cursor forward by advanceBy bytes. */ void MemStreamPtr_getPointer(MemStreamPtr *cursor, u8 **outPtr, s32 advanceBy) {
    *outPtr = cursor->stream->buffer + cursor->pos;
    cursor->pos += advanceBy;
}

