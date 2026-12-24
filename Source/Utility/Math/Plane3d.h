#ifndef RAGNAROK_SOURCE_UTILITY_MATH_PLANE3D_H
#define RAGNAROK_SOURCE_UTILITY_MATH_PLANE3D_H

struct plane3d {
  // INLINED
  plane3d() {}
  // INLINED
  void Set(float nx, float ny, float nz, float nw) {
    this->x = nx;
    this->y = ny;
    this->z = nz;
    this->w = nw;
  }

  /* 0000 */ float x;
  /* 0004 */ float y;
  /* 0008 */ float z;
  /* 000C */ float w;
};

#endif
