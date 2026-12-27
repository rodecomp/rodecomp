#ifndef RAGNAROK_SOURCE_UTILITY_CIPHER_FEAL_H
#define RAGNAROK_SOURCE_UTILITY_CIPHER_FEAL_H

extern unsigned int g_fealKeySchedule[16];
extern unsigned int g_fealWhiteningKey0;
extern unsigned int g_fealWhiteningKey1;
extern unsigned int g_fealWhiteningKey2;
extern unsigned int g_fealWhiteningKey3;

void StoreLittleEndian32(unsigned int value, unsigned char* bytes);
unsigned int LoadLittleEndian32(const unsigned char* bytes);
unsigned char FealRotate2(unsigned char value);
unsigned char FealS0(unsigned char a, unsigned char b);
unsigned char FealS1(unsigned char a, unsigned char b);
unsigned int FealF(unsigned int alpha, unsigned int beta);
void FealSetKey(const unsigned char* key);
void FealEncryptBlock(const unsigned char* plain, unsigned char* cipher);
void FealDecryptBlock(const unsigned char* cipher, unsigned char* plain);

#endif
