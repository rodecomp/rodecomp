#include "Utility/Cipher/Rijndael.h"

// GLOBAL: gl_24465
static const unsigned char s_defaultAesKey[32] = {
  0x06, 0xA9, 0x21, 0x40, 0x36, 0xB8, 0xA1, 0x5B, 0x51, 0x2E, 0x03, 0xD5, 0x34, 0x12, 0x00, 0x06,
  0x06, 0xA9, 0x21, 0x40, 0x36, 0xB8, 0xA1, 0x5B, 0x51, 0x2E, 0x03, 0xD5, 0x34, 0x12, 0x00, 0x06,
};

// GLOBAL: gl_24466
static const unsigned char s_defaultAesChain[32] = {
  0x3D, 0xAF, 0xBA, 0x42, 0x9D, 0x9E, 0xB4, 0x30, 0xB4, 0x22, 0xDA, 0x80, 0x2C, 0x9F, 0xAC, 0x41,
  0x3D, 0xAF, 0xBA, 0x42, 0x9D, 0x9E, 0xB4, 0x30, 0xB4, 0x22, 0xDA, 0x80, 0x2C, 0x9F, 0xAC, 0x41,
};

// OFFSET: 0x00617D60
// FUNCTION: fn_51375
void DecryptRijndael192Pending(const char* input, char* output) {
  CRijndael cipher;
  cipher.MakeKey(reinterpret_cast<const char*>(s_defaultAesKey), reinterpret_cast<const char*>(s_defaultAesChain), 24, 24);
  cipher.DecryptBlockPending(input, output);
}

// OFFSET: 0x00617E00
// FUNCTION: fn_51376
void DecryptRijndael256Pending(const char* input, char* output) {
  CRijndael cipher;
  cipher.MakeKey(reinterpret_cast<const char*>(s_defaultAesKey), reinterpret_cast<const char*>(s_defaultAesChain), 32, 32);
  cipher.DecryptBlockPending(input, output);
}

// OFFSET: 0x00617EA0
// FUNCTION: fn_04399
void EncryptRijndael192Pending(const char* input, char* output) {
  CRijndael cipher;
  cipher.MakeKey(reinterpret_cast<const char*>(s_defaultAesKey), reinterpret_cast<const char*>(s_defaultAesChain), 24, 24);
  cipher.EncryptBlockPending(input, output);
}

// OFFSET: 0x00617F40
// FUNCTION: fn_04400
void EncryptRijndael256Pending(const char* input, char* output) {
  CRijndael cipher;
  cipher.MakeKey(reinterpret_cast<const char*>(s_defaultAesKey), reinterpret_cast<const char*>(s_defaultAesChain), 32, 32);
  cipher.EncryptBlockPending(input, output);
}
