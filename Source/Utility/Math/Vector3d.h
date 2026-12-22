#ifndef RAGNAROK_SOURCE_UTILITY_MATH_VECTOR3D_H
#define RAGNAROK_SOURCE_UTILITY_MATH_VECTOR3D_H

#include <cstddef>

struct matrix;

struct vector3d {
  /* 0000 */ float x;
  /* 0004 */ float y;
  /* 0008 */ float z;

  vector3d& operator=(const vector3d& rhs);
  vector3d& operator+=(const vector3d& rhs);
  vector3d& operator-=(const vector3d& rhs);
  vector3d& operator*=(const float& f);
  vector3d operator*(const float& f);
  void SetThirdColumn(const matrix& source);
};

// INLINED
inline vector3d& vector3d::operator=(const vector3d& rhs) {
  x = rhs.x;
  y = rhs.y;
  z = rhs.z;
  return *this;
}

// INLINED
inline vector3d& vector3d::operator+=(const vector3d& rhs) {
  x += rhs.x;
  y += rhs.y;
  z += rhs.z;
  return *this;
}

// INLINED
inline vector3d& vector3d::operator-=(const vector3d& rhs) {
  x -= rhs.x;
  y -= rhs.y;
  z -= rhs.z;
  return *this;
}

// INLINED
inline vector3d& vector3d::operator*=(const float& f) {
  x *= f;
  y *= f;
  z *= f;
  return *this;
}

// INLINED
inline vector3d vector3d::operator*(const float& f) {
  return vector3d{x * f, y * f, z * f};
}

struct ZeroVector3d : vector3d {
  // INLINED
  ZeroVector3d() {
    this->x = 0.0f;
    this->y = 0.0f;
    this->z = 0.0f;
  }

  // INLINED
  ZeroVector3d(const vector3d& position) : vector3d(position) {
  }

  using vector3d::operator=;

  // INLINED
  void Set(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
  }
};

static_assert(sizeof(vector3d) == 12);
#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(vector3d, z) == 0x8);
#endif

#endif
