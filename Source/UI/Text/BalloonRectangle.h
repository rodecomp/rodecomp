#ifndef RAGNAROK_SOURCE_UI_TEXT_BALLOONRECTANGLE_H
#define RAGNAROK_SOURCE_UI_TEXT_BALLOONRECTANGLE_H

#include <cstdint>

struct BalloonRectangle {
  /* 0000 */ int x;
  /* 0004 */ int y;
  /* 0008 */ int width;
  /* 000C */ int height;
  /* 0010 */ std::uint32_t borderStyle;
  /* 0014 */ std::uint32_t color;
  /* 0018 */ std::uint32_t flags;
};

static_assert(sizeof(BalloonRectangle) == 0x1C);

#endif
