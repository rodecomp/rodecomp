#include "Utility/Cipher/Feal.h"

unsigned char FealRotate2(unsigned char value);

// OFFSET: 0x00B0C4A0
// FUNCTION: fn_18402
unsigned char FealS0(unsigned char a, unsigned char b) {
  return FealRotate2(static_cast<unsigned char>(a + b));
}

// OFFSET: 0x00B0C4C0
// FUNCTION: fn_18403
unsigned char FealS1(unsigned char a, unsigned char b) {
  return FealRotate2(static_cast<unsigned char>(a + 1 + b));
}

// OFFSET: 0x00B0BDD0
// FUNCTION: fn_18399
void StoreLittleEndian32(unsigned int value, unsigned char* bytes) {
  union {
    unsigned int all;
    unsigned char bytes[4];
  } half;
  half.all = value;
  *bytes++ = half.bytes[0];
  *bytes++ = half.bytes[1];
  *bytes++ = half.bytes[2];
  *bytes = half.bytes[3];
}

// OFFSET: 0x00B11170
// FUNCTION: fn_51996
void FealEncryptBlock(const unsigned char* plain, unsigned char* cipher) {
  unsigned int l, r, next;
  int round;

  l = LoadLittleEndian32(plain);
  r = LoadLittleEndian32(plain + 4);
  l ^= g_fealWhiteningKey0;
  r ^= g_fealWhiteningKey1;
  r ^= l;

  for (round = 0; round < 8; ++round) {
    next = l ^ FealF(r, g_fealKeySchedule[round]);
    l = r;
    r = next;
  }

  l ^= r;
  r ^= g_fealWhiteningKey2;
  l ^= g_fealWhiteningKey3;

  StoreLittleEndian32(r, cipher);
  StoreLittleEndian32(l, cipher + 4);
}
