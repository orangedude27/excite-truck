// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned int lbl_802F8F08[];
#pragma scheduling invalid_target
int fn_80132E7C(unsigned char *arg0, int arg1)
{
  unsigned int crc;
  unsigned char *p = arg0;
  int len = arg1;
  int i;

  if (len >= 4)
  {
    crc = (p[0] << 24) | (p[1] << 16);
    crc |= (p[2] << 8);
    crc |= p[3];
    crc = ~crc;
    p += 4;
    len -= 4;
  }
  else
  {
    crc = lbl_802F8F08[0x80];
  }

  for (i = 0; i < len; i++)
  {
    crc = ((crc << 8) | *p++) ^ lbl_802F8F08[(crc >> 24) & 0xff];
  }

  return ~crc;
}
#pragma scheduling on
