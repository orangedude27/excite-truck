#include <stdarg.h>

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int vsprintf(char *str, const char *format, va_list ap);
extern void Abend_Panic(void *arg0, ...);
extern char sBufferOverflowMsg[];
#pragma push
#pragma scheduling invalid_target
/* vsprintf into `buffer`; if the formatted text does not fit (written >= bufferSize) panic with "strfunc: buffer overflow (%d > %d)", otherwise NUL-terminate the last byte. */ void boundedSprintf(char *buffer, int bufferSize, const char *fmt, ...) {
    va_list args;
    int writtenChars;
    /* Format into buffer and report fatal overflow if the result does not fit;
     * always force a terminator at the end of the destination buffer. */
    va_start(args, fmt);
    writtenChars = vsprintf(buffer, fmt, args);
    va_end(args);
    if (writtenChars >= bufferSize) {
        Abend_Panic(sBufferOverflowMsg, writtenChars + 1, bufferSize);
    }
    buffer[bufferSize - 1] = 0;
}
#pragma pop
void copyLookupName(char *dst, int len, const char *src)
{
  char *out = dst;
  signed char c;
  int i = 0;
  while ((i < len) && (0 != (c = *src)))
  {
    *out = ((c & 0xFFFF) == ' ') ? ('_') : (c);
    ++i;
    ++src;
    ++out;
  }

  if ((len - 1) < i)
  {
    i = len - 1;
  }
  dst[i] = 0;
}
