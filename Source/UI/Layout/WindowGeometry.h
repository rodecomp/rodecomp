#ifndef RAGNAROK_SOURCE_UI_LAYOUT_WINDOWGEOMETRY_H
#define RAGNAROK_SOURCE_UI_LAYOUT_WINDOWGEOMETRY_H

#include "Render/DeviceContext/DCBitmap.h"

#include <cstdint>

struct WindowGeometry {
  /* 0014 */ int width;
  /* 0018 */ int height;
  /* 001C */ int x;
  /* 0020 */ int y;
  /* 0024 */ CDCBitmap* surface;
  /* 0028 */ int visible;
  /* 002C */ int id;
  /* 0030 */ std::uint32_t state;
  /* 0034 */ std::uint32_t animationFrame;
  /* 0038 */ std::uint32_t targetAlpha;
  /* 003C */ std::uint32_t alphaStart;
  /* 0040 */ std::uint32_t currentAlpha;

  WindowGeometry();
  void Move(int x, int y);
  void Show(int visible);
  void SetId(int id);
  std::uint32_t Color();
};

// INLINED
inline void WindowGeometry::Move(int newX, int newY) {
  this->x = newX;
  this->y = newY;
}

// INLINED
inline void WindowGeometry::Show(int state) {
  this->visible = state;
}

// INLINED
inline void WindowGeometry::SetId(int value) {
  this->id = value;
}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(WindowGeometry) == 48);
#endif

#endif
