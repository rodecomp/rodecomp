#ifndef RAGNAROK_SOURCE_CLIENT_INPUT_MOUSE_H
#define RAGNAROK_SOURCE_CLIENT_INPUT_MOUSE_H

#include <cstdint>
#include <windows.h>

enum MouseButtonState : int {
  MOUSE_BUTTON_IDLE = 0,
  MOUSE_BUTTON_PRESSED = 1,
  MOUSE_BUTTON_HELD = 2,
  MOUSE_BUTTON_RELEASED = 3,
  MOUSE_BUTTON_DOUBLE_CLICKED = 4,
};

class CMouse {
public:
  // INLINED
  CMouse() {}
  virtual ~CMouse();
  void Update();
  void Reset();
  int Center();
  void SetX(int value);
  void SetY(int value);

  void Message(HWND source, UINT message, WPARAM keys, LPARAM unused);

  /* 0004 */ int x = 0;
  /* 0008 */ int y = 0;
  /* 000C */ int deltaX = 0;
  /* 0010 */ int deltaY = 0;
  /* 0014 */ int buttons[2] = {};
  /* 001C */ int wheel = 0;
  /* 0020 */ int pendingX = 0;
  /* 0024 */ int pendingY = 0;
  /* 0028 */ int pendingWheel = 0;
  /* 002C */ std::uint8_t previousButtons[2] = {};
  /* 002E */ std::uint8_t pendingButtons[2] = {};
  /* 0030 */ std::uint32_t pressTicks[2] = {};
  /* 0038 */ std::uint32_t doubleClickTime = 500;
  /* 003C */ std::uint8_t active = 1;
  /* 003D */ std::uint8_t padding_003D[3] = {};
};

extern CMouse g_mouse;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CMouse) == 64);
#endif

#endif
