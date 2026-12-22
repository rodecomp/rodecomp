#ifndef RAGNAROK_SOURCE_UTILITY_CIPHER_RC4_H
#define RAGNAROK_SOURCE_UTILITY_CIPHER_RC4_H

#include <cstddef>

struct RC4_KEY {
  /* 0000 */ unsigned int x;
  /* 0004 */ unsigned int y;
  /* 0008 */ unsigned int data[256];
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RC4_KEY) == 0x408);
#endif

void RC4(RC4_KEY* key, std::size_t length, const unsigned char* input, unsigned char* output);
void RC4_set_key(RC4_KEY* key, int length, const unsigned char* data);

#endif
