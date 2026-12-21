// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma scheduling invalid_target
void relocateCarMesh(void *arg0, long arg1)
{
  unsigned int *fields = (unsigned int *) arg0;
  int offset;
  int __repair_offset_1;
  volatile unsigned char *record;
  int i;
  int __repair_i_2;
  unsigned char *relocRecord;
  unsigned char a;
  unsigned char b;
  unsigned int value;
  register unsigned char *base asm("r0");
  if (fields[0] != 0)
  {
    ((unsigned int *) arg0)[0] = arg1 + fields[0];
  }
  else
  {
    fields[0] = 0;
  }
  if (fields[1] != 0)
  {
    fields[1] = arg1 + fields[1];
  }
  else
  {
    fields[1] = 0;
  }
  if (fields[2] != 0)
  {
    fields[2] = arg1 + fields[2];
  }
  else
  {
    fields[2] = 0;
  }
  if (fields[3] != 0)
  {
    fields[3 & 0xFFFFFFFFFFFFFFFFu] = arg1 + fields[3];
  }
  else
  {
    fields[3] = 0;
  }
  i = 0;
  offset = 0;
  goto check20;
  loop20:
  base = (unsigned char *) fields[0];

  i++;
  record = base + offset;
  a = base[offset];
  b = record[3]; offset += 0x14; record[0] = b;
  record[3] = a;
  a = record[1];
  b = record[2];
  record[1] = b;
  record[2] = a;
  a = record[4];
  b = record[7];
  record[4] = b;
  record[7] = a;
  a = record[5];
  b = record[6];
  record[5] = b;
  record[6] = a;
  a = record[8];
  b = record[11];
  record[8] = b;
  record[11] = a;
  a = record[9];
  b = record[10];
  record[9] = b;
  record[10] = a;
  a = record[12];
  b = record[15];
  record[12] = b;
  record[15] = a;
  a = record[13];
  b = record[14];
  record[13] = b;
  record[14] = a;
  a = record[16];
  b = record[19];
  record[16] = b;
  record[19] = a;
  a = record[17];
  b = record[18];
  record[17] = b;
  record[18] = a;
  check20:
  if (i < ((int *) arg0)[4])
  {
    goto loop20;
  }

  __repair_offset_1 = 0; i = 0;
  goto check16;
  loop16:
  base = (unsigned char *) fields[1];

  i++;
  record = base + __repair_offset_1;
  a = base[__repair_offset_1];
  b = record[3];
  __repair_offset_1 += 0x10;
  record[0] = b;
  record[3] = a;
  a = record[1];
  b = record[2];
  record[1] = b;
  record[2] = a;
  a = record[4];
  b = record[7];
  record[4] = b;
  record[7] = a;
  a = record[5];
  b = record[6];
  record[5] = b;
  record[6] = a;
  a = record[8];
  b = record[11];
  record[8] = b;
  record[11] = a;
  a = record[9];
  b = record[10];
  record[9] = b;
  record[10] = a;
  a = record[12];
  b = record[15];
  record[12] = b;
  record[15] = a;
  a = record[13];
  b = record[14];
  record[13] = b;
  record[14] = a;
  check16:
  if (i < ((int *) arg0)[5])
  {
    goto loop16;
  }

  __repair_i_2 = 0;
  offset = 0;
  goto check12;
  loop12:
  base = (unsigned char *) fields[2];

  __repair_i_2++;
  record = base + offset;
  a = base[offset];
  b = record[3];
  record[0] = b;
  record[3] = a;
  a = record[1];
  b = record[2];
  record[1] = b;
  record[2] = a;
  a = record[4];
  b = record[7];
  record[4] = b;
  record[7] = a;
  a = record[5];
  b = record[6];
  record[5] = b;
  record[6] = a;
  a = record[8];
  b = record[11];
  record[8] = b;
  record[11] = a;
  a = record[9];
  b = record[10];
  record[9] = b;
  record[10] = a;
  relocRecord = ((unsigned char *) fields[2]) + offset;
  value = *((unsigned int *) (relocRecord + 8));
  offset += 0xC;
  *((unsigned int *) (relocRecord + 8)) = fields[0] + (value * 0x14);
  check12:
  if (__repair_i_2 < ((int *) arg0)[6])
  {
    goto loop12;
  }

  i = 0;
  offset = 0;
  goto check28;
  loop28:
  base = (unsigned char *) fields[3];

  i++;
  record = base + offset;
  a = base[offset];
  b = record[3];
  offset += 0x1c;
  record[0] = b;
  record[3] = a;
  a = record[1];
  b = record[2];
  record[1] = b;
  record[2] = a;
  a = record[4];
  b = record[7];
  record[4] = b;
  record[7] = a;
  a = record[5];
  b = record[6];
  record[5] = b;
  record[6] = a;
  a = record[8];
  b = record[11];
  record[8] = b;
  record[11] = a;
  a = record[9];
  b = record[10];
  record[9] = b;
  record[10] = a;
  a = record[12];
  b = record[15];
  record[12] = b;
  record[15] = a;
  a = record[13];
  b = record[14];
  record[13] = b;
  record[14] = a;
  a = record[16];
  b = record[19];
  record[16] = b;
  record[19] = a;
  a = record[17];
  b = record[18];
  record[17] = b;
  record[18] = a;
  a = record[20];
  b = record[23];
  record[20] = b;
  record[23] = a;
  a = record[21];
  b = record[22];
  record[21] = b;
  record[22] = a;
  a = record[24];
  b = record[27];
  record[24] = b;
  record[27] = a;
  a = record[25];
  b = record[26];
  record[25] = b;
  record[26] = a;
  check28:
  if (i < ((int *) arg0)[7])
  {
    goto loop28;
  }
}
void *getResourceData(unsigned int, int *, int, int, unsigned char *);
void Abend_Panic(const char *, ...);
extern char STR_CAR_MESH_LOAD_FAILED[];
extern char STR_CAR_MESH_VERSION_MISMATCH[];
#pragma scheduling invalid_target
/* Load the car mesh resource ('CMSh') named by path.  If the archive holding it
   is stored the other way round, byte-swap the mesh's leading table of eight
   0x1C-byte records, then relocate its four sub-arrays against the block base.
   A failed load or a version mismatch aborts. */
void *loadCarMesh(void *path) {
    int errorCode = 0;
    unsigned char swapFlag = 1;
    unsigned char *mesh;
    register unsigned char *p;
    unsigned char tmp;
    int i;
    unsigned char tmp0;
    unsigned char tmp1;

    mesh = (unsigned char *)((void *(*)(void *, unsigned int, int *, int, int, unsigned char *))getResourceData)(path, 0x434D7368, &errorCode, 0, 0, &swapFlag);
    if (mesh == 0) {
        Abend_Panic(STR_CAR_MESH_LOAD_FAILED, path);
    }
    if (errorCode != 0) {
        Abend_Panic(STR_CAR_MESH_VERSION_MISMATCH, errorCode, 0);
    }
    if (swapFlag != 0) {
        p = mesh;
        /* Byte-swap every 32-bit word of the eight leading records. */
        for (i = 0; i < 8; i++) {
            tmp0 = p[0];
            tmp = tmp0; p[0] = p[3]; p[3] = tmp;
            tmp1 = p[1];
            tmp = tmp1; p[1] = p[2]; p[2] = tmp;
            tmp = p[4]; p[4] = p[7]; p[7] = tmp;
            tmp = p[5]; p[5] = p[6]; p[6] = tmp;
            tmp = p[8]; p[8] = p[11]; p[11] = tmp;
            tmp = p[9]; p[9] = p[10]; p[10] = tmp;
            tmp = p[12]; p[12] = p[15]; p[15] = tmp;
            tmp = p[13]; p[13] = p[14]; p[14] = tmp;
            tmp = p[16]; p[16] = p[19]; p[19] = tmp;
            tmp = p[17]; p[17] = p[18]; p[18] = tmp;
            tmp = p[20]; p[20] = p[23]; p[23] = tmp;
            tmp = p[21]; p[21] = p[22]; p[22] = tmp;
            tmp = p[24]; p[24] = p[27]; p[27] = tmp;
            tmp = p[25]; p[25] = p[26]; p[26] = tmp;
            p += 0x1c;
        }
        relocateCarMesh(mesh, (int)mesh);
    }
    return mesh;
}
/* Tail-call trampoline into releaseResource. */
/* Tail-call trampoline dropping one reference to the car mesh resource via releaseResource. */ void releaseCarMeshResource(void) {
    releaseResource();
}
