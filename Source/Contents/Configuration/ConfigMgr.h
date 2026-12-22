#ifndef RAGNAROK_SOURCE_CONTENTS_CONFIGURATION_CONFIGMGR_H
#define RAGNAROK_SOURCE_CONTENTS_CONFIGURATION_CONFIGMGR_H

#include <windows.h>

// VTABLE: vt_00751
class CConfigMgr {
public:
  // OFFSET: 0x007A6F80
  // FUNCTION: fn_47487
  CConfigMgr() : m_initialized(false), m_hasPerformanceCounter(true) {
    if (!QueryPerformanceFrequency(&this->m_frequency)) {
      this->m_hasPerformanceCounter = false;
      this->m_frequency.QuadPart = 1000000;
    }

    this->m_ticksPerFrame = this->m_frequency.QuadPart / 60;
    this->m_initialized = true;
  }
  virtual ~CConfigMgr();

  bool InitializeTimer();

  static bool Create();
  static void Update();
  static void Destroy();

  /* 0008 */ bool m_initialized;
  /* 0009 */ bool m_hasPerformanceCounter;
  /* 0010 */ LARGE_INTEGER m_frequency;
  /* 0018 */ LONGLONG m_ticksPerFrame;
};

extern CConfigMgr* g_configMgr;

BOOL ReadPerformanceCounter(LARGE_INTEGER* counter);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CConfigMgr) == 0x20);
#endif

#endif
