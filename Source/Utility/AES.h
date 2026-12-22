#ifndef RAGNAROK_SOURCE_UTILITY_AES_H
#define RAGNAROK_SOURCE_UTILITY_AES_H

#include <windows.h>
#include <bcrypt.h>
#include <VersionHelpers.h>
#include <span>
#include <vector>

class AES {
public:
  enum Mode : int { ECB = 0, CBC = 1, CFB = 2 };

private:
  /* 0000 */ BCRYPT_ALG_HANDLE m_algorithm = nullptr;
  /* 0004 */ BCRYPT_KEY_HANDLE m_key = nullptr;
  /* 0008 */ std::vector<UCHAR> m_keyObject;
  /* 0014 */ std::vector<UCHAR> m_iv;
  /* 0020 */ int m_mode = CBC;

public:
  ~AES();
  void Cleanup();
  void Close();
  ULONG Decrypt(std::span<const UCHAR> input, std::span<UCHAR> output);
  ULONG Encrypt(std::span<const UCHAR> input, std::span<UCHAR> output);
  ULONG Encrypt(std::span<const UCHAR> input, std::span<UCHAR> output, UCHAR flags);
  ULONG Decrypt(std::span<const UCHAR> input, std::span<UCHAR> output, UCHAR flags);
  static bool DeriveKey(std::span<const UCHAR> password, std::span<const UCHAR> salt, std::span<UCHAR> derivedKey, ULONG iterations);
  bool Initialize(std::span<UCHAR> secret, std::span<const UCHAR> iv, int mode);
  bool Initialize(std::span<UCHAR> secret, int mode);
  bool SetIV(std::span<const UCHAR> iv);
  bool SetMode(int mode);
};

class RC4 {
private:
  /* 0000 */ BCRYPT_ALG_HANDLE m_algorithm = nullptr;
  /* 0004 */ BCRYPT_KEY_HANDLE m_key = nullptr;
  /* 0008 */ std::vector<UCHAR> m_keyObject;

public:
  ~RC4();
  bool Initialize(std::span<UCHAR> secret);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(std::vector<UCHAR>) == 12);
static_assert(sizeof(AES) == 36);
static_assert(sizeof(RC4) == 20);
#endif

#endif
