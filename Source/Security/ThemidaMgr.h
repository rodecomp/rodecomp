#ifndef RAGNAROK_SOURCE_SECURITY_THEMIDAMGR_H
#define RAGNAROK_SOURCE_SECURITY_THEMIDAMGR_H

#include <array>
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
    output[3] = static_cast<unsigned char>(head >> 24) ^ static_cast<unsigned char>(tail) ^ this->m_data[3];
    return value;
  }

  // INLINED
  static unsigned char MaskedByte(const unsigned char* bytes, const std::array<unsigned char, 5>& mask, std::size_t i) {
    const std::size_t index = i % 4;
    return static_cast<unsigned char>(mask[index] ^ mask[index + 1] ^ bytes[i]);
  }

  // INLINED
  unsigned int DecodeBytes() const {
    unsigned int value;
    unsigned char* output = reinterpret_cast<unsigned char*>(&value);
    for (int i = 0; i < 4; ++i) {
      output[i] = MaskedByte(this->m_data, this->m_key, i);
    }

    return value;
  }

  /* 0000 */ std::array<unsigned char, 5> m_key;
  /* 0005 */ unsigned char m_data[4];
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
    output[3] = static_cast<unsigned char>(head >> 24) ^ static_cast<unsigned char>(tail) ^ this->m_data[3];
    return value;
  }

  // INLINED
  static unsigned char MaskedByte(const unsigned char* bytes, const std::array<unsigned char, 5>& mask, std::size_t i) {
    const std::size_t index = i % 4;
    return static_cast<unsigned char>(mask[index] ^ mask[index + 1] ^ bytes[i]);
  }

  // OFFSET: 0x0076ED60
  // FUNCTION: fn_49779
  unsigned int DecodeBytes() const {
    unsigned int value;
    unsigned char* output = reinterpret_cast<unsigned char*>(&value);
    for (int i = 0; i < 4; ++i) {
      output[i] = MaskedByte(this->m_data, this->m_key, i);
    }

    return value;
  }

  /* 0000 */ std::array<unsigned char, 5> m_key;
  /* 0005 */ unsigned char m_data[4];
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
