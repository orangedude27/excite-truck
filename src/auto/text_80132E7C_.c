// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned int gCRC32Table[];
#pragma scheduling invalid_target
/* Table-driven CRC-32 (poly 0x04C11DB7, MSB-first) over length bytes of data; short buffers seed from table entry 0x80. */ int computeCRC32(unsigned char *data, int length)
{
  unsigned int crc;
  unsigned char *ptr = data;
  int remaining = length;
  int i;

  if (remaining >= 4)
  {
    crc = (ptr[0] << 24) | (ptr[1] << 16);
    crc |= (ptr[2] << 8);
    crc |= ptr[3];
    crc = ~crc;
    ptr += 4;
    remaining -= 4;
  }
  else
  {
    crc = gCRC32Table[0x80];
  }

  for (i = 0; i < remaining; i++)
  {
    crc = ((crc << 8) | *ptr++) ^ gCRC32Table[(crc >> 24) & 0xff];
  }

  return ~crc;
}
#pragma scheduling on
