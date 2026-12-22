#include "Client/Input/Mouse.h"

// OFFSET: 0x00637050
// FUNCTION: fn_51927
CMouse::CMouse() : x(0), y(0), deltaX(0), deltaY(0), wheel(0), pendingX(0), pendingY(0), pendingWheel(0), active(1) {
  this->buttons[0] = this->buttons[1] = 0;
  this->previousButtons[0] = this->previousButtons[1] = 0;
  this->pendingButtons[0] = this->pendingButtons[1] = 0;
  this->pressTicks[0] = this->pressTicks[1] = 0;
  this->doubleClickTime = 500;
}

// OFFSET: 0x006370C0
// FUNCTION: fn_04724
CMouse::~CMouse() = default;

// OFFSET: 0x004222A0
// FUNCTION: fn_49561
// GLOBAL: gl_24570
CMouse g_mouse;
