#ifndef RAGNAROK_SOURCE_CLIENT_INPUT_IMEHELPER_H
#define RAGNAROK_SOURCE_CLIENT_INPUT_IMEHELPER_H

#include <cstdint>

enum SgpResultCode : int {
  SGP_CODE_ALREADY_RUNNING = static_cast<int>(0x8000E001),
  SGP_CODE_DETECTED_MACRO = static_cast<int>(0x8000E003),
  SGP_CODE_DETECTED_SPEEDHACK = static_cast<int>(0x8000E004),
  SGP_CODE_DETECTED_APIHOOK = static_cast<int>(0x8000E005),
  SGP_CODE_DETECTED_MSGHOOK = static_cast<int>(0x8000E006),
};

struct HWND__;
class CVietnameseInput;

class CVietnameseIme {
public:
  CVietnameseIme();
  CVietnameseIme(HWND__* window);

  int ChangeMode(int type);
  void ReplaceCharacter(int character);
  void ReplaceComposed(int character);
  void Release();
  std::uint16_t ComposeKey(char key, int argument);
  int Initialize(HWND__* window, int language, int type);
  int ProcessKey(char key);
  void OutputCharacter(int character);
  void OnKeyDown(int key);
  void OnKeyUp(int key);
  void Reset();

  /* 0000 */ HWND__* m_window;
  /* 0004 */ CVietnameseInput* m_input;
  /* 0008 */ std::uint16_t m_result;
  /* 000C */ int m_enabled;
  union {
    /* 0010 */ std::uint16_t m_lastCharacter;
    /* 0010 */ unsigned char m_lastBytes[2];
  };
  /* 0014 */ int m_controlDown;
  /* 0018 */ int m_altDown;
};

class ImeHelper {
public:
  static ImeHelper* s_instance;

  ImeHelper();
  // OFFSET: 0x00AFB2A0
  // FUNCTION: fn_18303
  ~ImeHelper() {
    this->Stop();
  }

  static void DestroyInstance();

  bool Start();
  void Stop();
  void Notify();
};

void HandleImeError(const int* error);

#endif
