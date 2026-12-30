#ifndef RAGNAROK_SOURCE_UTILITY_MATH_VECTOR3D_H
#define RAGNAROK_SOURCE_UTILITY_MATH_VECTOR3D_H

#include <cstddef>

struct matrix;

struct vector3d {
  /* 0000 */ float x;
  /* 0004 */ float y;
  /* 0008 */ float z;

  // INLINED
  vector3d() : x(0), y(0), z(0) {
  }

  // INLINED
  vector3d(float px, float py, float pz) : x(px), y(py), z(pz) {
  }

  // INLINED
  void Set(float px, float py, float pz) {
    x = px;
    y = py;
    z = pz;
  }

  vector3d& operator=(const vector3d& rhs);
  vector3d& operator+=(const vector3d& rhs);
  vector3d& operator-=(const vector3d& rhs);
  vector3d& operator*=(const float& f);
  vector3d operator*(const float& f);
  void SetViewDirection(const matrix& source);
  void MatrixMult(const vector3d& point, const matrix& transform);
  void CrossProduct(const vector3d& a, const vector3d& b);
  float DotProduct(const vector3d& b) const;
  float Magnitude() const;
  void Normalize();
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

// INLINED
inline vector3d operator+(const vector3d& a, const vector3d& b) {
  return vector3d(a.x + b.x, a.y + b.y, a.z + b.z);
}

// INLINED
inline vector3d operator-(const vector3d& a, const vector3d& b) {
  return vector3d(a.x - b.x, a.y - b.y, a.z - b.z);
}

// INLINED
inline void vector3d::CrossProduct(const vector3d& a, const vector3d& b) {
  x = a.y * b.z - a.z * b.y;
  y = a.z * b.x - a.x * b.z;
  z = a.x * b.y - a.y * b.x;
}

// INLINED
inline float vector3d::DotProduct(const vector3d& b) const {
  return x * b.x + y * b.y + z * b.z;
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
};

static_assert(sizeof(vector3d) == 12);
#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(vector3d, z) == 0x8);
#endif

#endif
