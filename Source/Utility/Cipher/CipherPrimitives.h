#ifndef RAGNAROK_SOURCE_UTILITY_CIPHER_CIPHERPRIMITIVES_H
#define RAGNAROK_SOURCE_UTILITY_CIPHER_CIPHERPRIMITIVES_H

void CryptonEncryptBlock(const unsigned int* input, unsigned int* output);
unsigned int* CryptonSetKey(const unsigned int* input, unsigned int keyBits);

#endif
