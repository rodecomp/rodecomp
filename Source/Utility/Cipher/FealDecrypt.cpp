#include "Utility/Cipher/Feal.h"

// OFFSET: 0x00B110F0
// FUNCTION: fn_51997
void FealDecryptBlock(const unsigned char* cipher, unsigned char* plain) {
  unsigned int right = LoadLittleEndian32(cipher);
  unsigned int left = LoadLittleEndian32(cipher + 4);
  right ^= g_fealWhiteningKey2;
  left ^= g_fealWhiteningKey3;
  left ^= right;
  for (int round = 7; round >= 0; --round) {
    unsigned int next = right ^ FealF(left, g_fealKeySchedule[round]);
    right = left;
    left = next;
  }
  right ^= left;
  right ^= g_fealWhiteningKey1;
  left ^= g_fealWhiteningKey0;
  StoreLittleEndian32(left, plain);
  StoreLittleEndian32(right, plain + 4);
}
