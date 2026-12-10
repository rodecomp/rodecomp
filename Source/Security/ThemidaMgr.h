#ifndef RAGNAROK_SOURCE_SECURITY_THEMIDAMGR_H
#define RAGNAROK_SOURCE_SECURITY_THEMIDAMGR_H

#include <atomic>
#include <cstddef>
#include <unordered_set>
#include <windows.h>

struct ThemidaKeyEncoderA {
  // INLINED
  ThemidaKeyEncoderA() {
    const unsigned int zero = 0;
    this->Generate(reinterpret_cast<const unsigned char*>(&zero));
  }

  unsigned char* Generate(const unsigned char* input);

  // INLINED
  unsigned int Decode() const {
    unsigned int value;
    unsigned char* output = reinterpret_cast<unsigned char*>(&value);
    const unsigned int head = *reinterpret_cast<const unsigned int*>(&this->m_key[0]);
    const unsigned int tail = *reinterpret_cast<const unsigned int*>(&this->m_key[4]);
    output[0] = static_cast<unsigned char>(head >> 8) ^ static_cast<unsigned char>(tail >> 8) ^ static_cast<unsigned char>(head);
    output[1] = static_cast<unsigned char>(head >> 8) ^ static_cast<unsigned char>(head >> 16) ^ static_cast<unsigned char>(tail >> 16);
    output[2] = static_cast<unsigned char>(head >> 16) ^ static_cast<unsigned char>(head >> 24) ^ static_cast<unsigned char>(tail >> 24);
    output[3] = static_cast<unsigned char>(head >> 24) ^ static_cast<unsigned char>(tail) ^ this->m_key[8];
    return value;
  }

  // INLINED
  unsigned int DecodeBytes() const {
    unsigned int value;
    unsigned char* output = reinterpret_cast<unsigned char*>(&value);
    const unsigned char* key = this->m_key;

    output[0] = static_cast<unsigned char>(key[1] ^ key[5] ^ key[0]);
    output[1] = static_cast<unsigned char>(key[1] ^ key[2] ^ key[6]);
    output[2] = static_cast<unsigned char>(key[2] ^ key[3] ^ key[7]);
    output[3] = static_cast<unsigned char>(key[3] ^ key[4] ^ key[8]);
    return value;
  }

  /* 0000 */ unsigned char m_key[9];
};

struct ThemidaKeyEncoderB {
  // INLINED
  ThemidaKeyEncoderB() {
    const unsigned int zero = 0;
    this->Generate(reinterpret_cast<const unsigned char*>(&zero));
  }

  unsigned char* Generate(const unsigned char* input);

  // INLINED
  unsigned int Decode() const {
    unsigned int value;
    unsigned char* output = reinterpret_cast<unsigned char*>(&value);
    const unsigned int head = *reinterpret_cast<const unsigned int*>(&this->m_key[0]);
    const unsigned int tail = *reinterpret_cast<const unsigned int*>(&this->m_key[4]);
    output[0] = static_cast<unsigned char>(head >> 8) ^ static_cast<unsigned char>(tail >> 8) ^ static_cast<unsigned char>(head);
    output[1] = static_cast<unsigned char>(head >> 8) ^ static_cast<unsigned char>(head >> 16) ^ static_cast<unsigned char>(tail >> 16);
    output[2] = static_cast<unsigned char>(head >> 16) ^ static_cast<unsigned char>(head >> 24) ^ static_cast<unsigned char>(tail >> 24);
    output[3] = static_cast<unsigned char>(head >> 24) ^ static_cast<unsigned char>(tail) ^ this->m_key[8];
    return value;
  }

  // INLINED
  unsigned int DecodeBytes() const {
    unsigned int value;
    unsigned char* output = reinterpret_cast<unsigned char*>(&value);
    const unsigned char* key = this->m_key;

    unsigned char bytes[4];
    bytes[1] = static_cast<unsigned char>(key[1] ^ key[2] ^ key[6]);
    bytes[2] = static_cast<unsigned char>(key[2] ^ key[3] ^ key[7]);
    bytes[0] = static_cast<unsigned char>(key[1] ^ key[5] ^ key[0]);
    bytes[3] = static_cast<unsigned char>(key[3] ^ key[4] ^ key[8]);
    output[0] = bytes[0];
    output[1] = bytes[1];
    output[2] = bytes[2];
    output[3] = bytes[3];
    return value;
  }

  /* 0000 */ unsigned char m_key[9];
};

inline constexpr unsigned int ThemidaKeyMagic = 0x50525443;

extern std::atomic<bool> s_themidaThreadStop;
extern std::atomic<bool> s_themidaThreadStarted;
extern ThemidaKeyEncoderA s_themidaKeyA;
extern ThemidaKeyEncoderB s_themidaThreadHandle;
extern std::unordered_set<DWORD> s_threadIds;

// VTABLE: vt_00507
class CThemidaMgr {
public:
  CThemidaMgr();
  virtual ~CThemidaMgr();

  static bool Create();
  static void Destroy();
  static void Check();
  static void StopThread();

  // INLINED
  static bool IsProtected() {
    if (s_themidaKeyA.Decode() != ThemidaKeyMagic) {
      return false;
    }

    HANDLE thread = reinterpret_cast<HANDLE>(s_themidaThreadHandle.Decode());
    if (WaitForSingleObject(thread, 0) != WAIT_TIMEOUT) {
      return false;
    }

    return ResumeThread(thread) == 0;
  }

  // INLINED
  static bool IsProtectedThread() {
    return s_threadIds.find(GetCurrentThreadId()) != s_threadIds.end();
  }

  /* 0004 */ bool m_valid;
};

extern CThemidaMgr* g_themidaMgr;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CThemidaMgr) == 8);
static_assert(offsetof(CThemidaMgr, m_valid) == 4);
#endif

#endif
