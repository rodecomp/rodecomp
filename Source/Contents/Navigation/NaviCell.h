#ifndef RAGNAROK_SOURCE_CONTENTS_NAVIGATION_NAVICELL_H
#define RAGNAROK_SOURCE_CONTENTS_NAVIGATION_NAVICELL_H

struct NaviCell {
  // INLINED
  NaviCell() {}
  // INLINED
  NaviCell(int x, int y) : x(x), y(y) {}

  /* 0000 */ int x;
  /* 0004 */ int y;

  int GetY() const;
};

static_assert(sizeof(NaviCell) == 0x08);

#endif
