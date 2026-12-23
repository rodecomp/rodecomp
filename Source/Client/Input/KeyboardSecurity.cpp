#include "Client/Input/KeyboardSecurity.h"

// GLOBAL: gl_30458
CKeyboardSecurity* CKeyboardSecurity::s_instance;

enum { SERVICE_KEYBOARD_SECURITY = 15 };

// OFFSET: 0x00AFAF00
// FUNCTION: fn_52005
CKeyboardSecurity::CKeyboardSecurity(int serviceType) {
  if (s_instance == nullptr && serviceType == SERVICE_KEYBOARD_SECURITY) {
    if (this->Load(serviceType)) {
      s_instance = this;
    }
  }
}

// OFFSET: 0x00AFB0C0
// FUNCTION: fn_52006
bool CKeyboardSecurity::Load(int serviceType) {
  if (serviceType != SERVICE_KEYBOARD_SECURITY) {
    return false;
  }

  bool result;
  this->m_loaded = 0;
  this->m_started = 0;
  this->m_module = nullptr;
  this->m_load = nullptr;
  this->m_start = nullptr;
  this->m_stop = nullptr;
  this->m_getRealAscii = nullptr;
  this->m_serviceType = SERVICE_KEYBOARD_SECURITY;

  this->m_module = LoadLibraryA("SCSKAppLink.dll");
  if (this->m_module) {
    this->m_load = reinterpret_cast<decltype(this->m_load)>(GetProcAddress(this->m_module, "LoadSCSK"));
    this->m_start = reinterpret_cast<decltype(this->m_start)>(GetProcAddress(this->m_module, "StartSCSK"));
    this->m_stop = reinterpret_cast<decltype(this->m_stop)>(GetProcAddress(this->m_module, "StopSCSK"));
    this->m_getRealAscii = reinterpret_cast<decltype(this->m_getRealAscii)>(GetProcAddress(this->m_module, "GetRealAscii"));

    this->m_loaded = this->m_load();
    if (this->m_loaded) {
      OutputDebugStringA("키보드 보안 DLL을 을 성공적으로 Load 하였습니다.\n");
      result = true;
    } else {
      result = false;
      OutputDebugStringA("키보드 보안을 Load하는데 실패하였습니다.\n");
    }
  } else {
    result = false;
    OutputDebugStringA("키보드 보안 DLL을 로드하는데 실패하였습니다.\n");
  }

  return result;
}

// OFFSET: 0x00AFB1B0
// FUNCTION: fn_52007
int CKeyboardSecurity::Start(HWND window) {
  if (this->m_serviceType != SERVICE_KEYBOARD_SECURITY) {
    return 0;
  }

  int result = 0;
  if (!this->m_started && this->m_loaded) {
    result = this->m_start(window);
    if (result) {
      OutputDebugStringA("키보드 보안 스타트");
      this->m_started = 1;
    } else {
      OutputDebugStringA("키보드 보안 스타트 실패");
      this->m_started = 0;
    }
  }

  return result;
}

// OFFSET: 0x00AFB220
// FUNCTION: fn_52008
int CKeyboardSecurity::Stop() {
  if (this->m_serviceType != SERVICE_KEYBOARD_SECURITY) {
    return 0;
  }

  int result = 0;
  if (this->m_started && this->m_loaded) {
    result = this->m_stop();
    if (result) {
      OutputDebugStringA("키보드 보안 정지");
      this->m_started = 0;
    } else {
      OutputDebugStringA("키보드 보안 정지 실패");
      this->m_started = 1;
    }
  }

  return result;
}

// OFFSET: 0x00AFAFF0
// FUNCTION: fn_52710
CKeyboardSecurity::~CKeyboardSecurity() {
  this->Stop();
}

// OFFSET: 0x00AFB080
// FUNCTION: fn_52009
bool CKeyboardSecurity::TranslateKey(int* key) {
  if (this->m_serviceType != SERVICE_KEYBOARD_SECURITY) {
    return false;
  }

  bool translated = false;
  if (this->m_started && *key == '*') {
    const int ascii = this->m_getRealAscii();
    if (ascii) {
      *key = ascii;
      translated = true;
    }
  }

  return translated;
}
