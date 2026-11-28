#ifndef RAGNAROK_SOURCE_UTILITY_HASH_MD5_H
#define RAGNAROK_SOURCE_UTILITY_HASH_MD5_H

class MD5 {
public:
  MD5();
  ~MD5();

  int Initialize();
  void Update(const unsigned char* input, unsigned int length);
  unsigned char* Finalize();
  unsigned char* DigestBuffer(const unsigned char* input, unsigned int length, unsigned char* digest);
  unsigned int HashBuffer(const unsigned char* input, unsigned int length);
  unsigned int HashString(const char* text);
  unsigned int HashString(const wchar_t* text);
  unsigned int HashFile(const wchar_t* filename);
  unsigned int HashStringLower(const char* text);
  unsigned int HashStringLower(const wchar_t* text);
  unsigned int HashFile(const char* filename);

private:
  __declspec(noinline) const unsigned char* Decode(unsigned int* output, const unsigned char* input, unsigned int count);
  unsigned int* Transform(unsigned int* state, const unsigned int* input);

  union {
    /* 0000 */ unsigned char m_buffer[64];
    /* 0000 */ unsigned int m_words[16];
  };
  /* 0040 */ unsigned int m_state[4];
  /* 0050 */ unsigned int m_byteCount[2];
};

typedef char MD5LayoutCheck[(sizeof(MD5) == 0x58) ? 1 : -1];

#endif
