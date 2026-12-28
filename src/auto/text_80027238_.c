// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int __fwrite(void *, unsigned int, unsigned int, void *);
#pragma optimization_level 2

/* fwrite wrapper: write size bytes of buffer to file.
 * Returns 0 when the whole buffer was written, or the file handle, which is
 * cleared to 0 on a short write. */
int __FileWrite(void *file, void *buffer, unsigned int size)
{
  unsigned int bytesWritten = ((unsigned int (*)(void *, unsigned int, unsigned int, void *)) __fwrite)(buffer, 1, size, file);
  if (size == bytesWritten)
  {
    if (size)
    {
      bytesWritten = 0;
    }
  }
  else
  {
    file = 0;
  }
  return (int) file;
}
#pragma optimization_level reset
