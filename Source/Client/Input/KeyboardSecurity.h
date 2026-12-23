#ifndef RAGNAROK_SOURCE_CLIENT_INPUT_KEYBOARDSECURITY_H
#define RAGNAROK_SOURCE_CLIENT_INPUT_KEYBOARDSECURITY_H

#include <windows.h>

class CKeyboardSecurity {
public:
  static CKeyboardSecurity* s_instance;

  /* 0000 */ int m_loaded;
  /* 0004 */ int m_started;
  /* 0008 */ HMODULE m_module;
  /* 000C */ int(__cdecl* m_load)();
  /* 0010 */ int(__cdecl* m_start)(HWND window);
  /* 0014 */ int(__cdecl* m_stop)();
  /* 0018 */ int(__cdecl* m_getRealAscii)();
  /* 001C */ int m_serviceType;

  CKeyboardSecurity(int serviceType);
  ~CKeyboardSecurity();

  bool Load(int serviceType);
  int Start(HWND window);
  int Stop();
  bool TranslateKey(int* key);
};

static_assert(sizeof(CKeyboardSecurity) == 0x20);

#endif
