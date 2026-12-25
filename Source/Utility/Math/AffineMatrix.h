#ifndef RAGNAROK_SOURCE_UTILITY_MATH_AFFINEMATRIX_H
#define RAGNAROK_SOURCE_UTILITY_MATH_AFFINEMATRIX_H

#include <cstddef>
#include <cstring>

#include "Utility/Math/Vector3d.h"

extern float g_identityMatrix[12];
extern float g_radTable[722];
extern float g_sinTable[];
extern float g_cosTable[];

void CreateTrigonometricTable();

float ClientSin(float radians);
float ClientCos(float radians);
float GetRadian(int degrees);
float ClientSine(int degrees);
float ClientCosine(int degrees);
float SquareRoot(float value);

struct ModelQuaternionKey;
struct ModelRotationKey;

struct matrix {
  union {
    /* 0000 */ float values[12];
    /* 0000 */ float m[4][3];
    struct {
      /* 0000 */ float v11, v12, v13;
      /* 000C */ float v21, v22, v23;
      /* 0018 */ float v31, v32, v33;
      /* 0024 */ float v41, v42, v43;
    };
  };

  void Identity();
  int IsIdentity() const;
  void MakeTransform(const float* position, const float* rotaxis, float rotangle);
  void MakeTransform(const float* rotaxis, float rotangle);
  void MakeXRotation(float radians);
  void MakeYRotation(float radians);
  void MakeZRotation(float radians);
  void AppendXRotation(float radians);
  void AppendYRotation(float radians);
  void AppendZRotation(float radians);
  void MakeTranslate(float x, float y, float z);
  void MakeTranslate(const vector3d& position);
  void SetScale(float x, float y, float z);
  void AppendScale(float x, float y, float z);
  void AppendTranslate(const float* position);
  void PrependScale(float x, float y, float z);
  void PrependTranslate(const float* position);
  void MakeNormalized(const matrix& source);
  void Compose(const matrix& first, const matrix& second);
  void MakeInverse(const matrix& source);
  void MakeInverseScaled(const matrix& source);
  void MakeView(const vector3d& from, const vector3d& viewDir, const vector3d& up, const vector3d& right);
  void MakeView(const vector3d& from, const vector3d& at, int roll);
  void MakeViewRotation(const vector3d& viewDir);
  void MakeWorld(const vector3d& from, const vector3d& viewDir, const vector3d& up, const vector3d& right);
  void MakeWorld(const vector3d& from, const vector3d& at, int roll);
  void MakeYAxisBasis(vector3d direction);
  void MakeRotation(const ModelRotationKey& key);
  ModelQuaternionKey GetRotation() const;
  void LookAt(const vector3d& from, const vector3d& at, const vector3d& worldUp);
};

struct RotationQuaternion {
  /* 0000 */ float w;
  /* 0004 */ float x;
  /* 0008 */ float y;
  /* 000C */ float z;
};

RotationQuaternion SlerpQuaternion(double amount, const RotationQuaternion& first, const RotationQuaternion& second);
void EulerToQuaternion(RotationQuaternion& result, float yaw, float pitch, float roll);
void MatrixToQuaternion(RotationQuaternion& result, const matrix& rotation);
void QuaternionToMatrix(matrix& result, const RotationQuaternion& quaternion);
float QuaternionDot(const RotationQuaternion& first, const RotationQuaternion& second);
void QuaternionMultiply(RotationQuaternion& result, const RotationQuaternion& first, const RotationQuaternion& second);
void QuaternionToAxisAngle(vector3d& axis, float& angle, const RotationQuaternion& quaternion);
void AxisAngleToQuaternion(RotationQuaternion& result, const vector3d& axis, const float& angle);

// INLINED
inline void matrix::Identity() {
  std::memcpy(this->values, g_identityMatrix, sizeof(g_identityMatrix));
}

// INLINED
inline void matrix::MakeTranslate(const vector3d& position) {
  this->MakeTranslate(position.x, position.y, position.z);
}

// INLINED
inline void vector3d::MatrixMult(const vector3d& point, const matrix& transform) {
  x = point.x * transform.v11 + point.y * transform.v21 + point.z * transform.v31 + transform.v41;
  y = point.x * transform.v12 + point.y * transform.v22 + point.z * transform.v32 + transform.v42;
  z = point.x * transform.v13 + point.y * transform.v23 + point.z * transform.v33 + transform.v43;
}

// INLINED
inline float vector3d::Magnitude() const {
  return SquareRoot(x * x + y * y + z * z);
}

// INLINED
inline void vector3d::Normalize() {
  const float length = SquareRoot(x * x + y * y + z * z);
  const float inverse = 1.0f / length;
  x *= inverse;
  y *= inverse;
  z *= inverse;
}

static_assert(sizeof(matrix) == 48);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(matrix, values) == 0x0000);
#endif

#endif
