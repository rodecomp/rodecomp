#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ClientAngles.h"
#include "Utility/Math/RayTriangle.h"
#include "Utility/Math/Vector3d.h"

#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Render/Projection/RenderProjection.h"
#include "Resource/Models/GrannyModelResource.h"
#include "Resource/Models/ModelResource.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>

// STATIC: 0x01312438
// GLOBAL: gl_21913
float g_identityMatrix[12] = {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0};

// GLOBAL: gl_30407
vector3d g_worldUp = {0.0f, 1.0f, 0.0f};

namespace {
  // INLINED
  __forceinline void Rotate(float* values, const matrix& transform) {
    const float* rotation = transform.values;
    float x[4];
    float y[4];
    float z[4];
    for (unsigned row = 0, index = 0; row < 4; ++row, index += 3) {
      float vref = *(values + index);
      float yValue = *(values + index + 1);
      y[row] = yValue;
      float xValue = vref;
      x[row] = xValue;
      float zValue = *(values + index + 2);
      z[row] = zValue;
    }

    for (unsigned row = 0, index = 0; row < 4; ++row, index += 3) {
      float sum0 = x[row] * *(rotation + 0);
      sum0 += y[row] * *(rotation + 3);
      sum0 += z[row] * *(rotation + 6);
      *(values + index) = sum0;
      float sum1 = x[row] * *(rotation + 1);
      sum1 += y[row] * *(rotation + 4);
      sum1 += z[row] * *(rotation + 7);
      *(values + index + 1) = sum1;
      float sum2 = x[row] * *(rotation + 2);
      sum2 += y[row] * *(rotation + 5);
      sum2 += z[row] * *(rotation + 8);
      *(values + index + 2) = sum2;
    }

    values[9] += rotation[9];
    values[10] += rotation[10];
    values[11] += rotation[11];
  }

  // INLINED
  __forceinline matrix Multiply(const matrix& a, const matrix& b) {
    matrix result;
    result.v11 = a.v11*b.v11 + a.v12*b.v21 + a.v13*b.v31;
    result.v21 = a.v21*b.v11 + a.v22*b.v21 + a.v23*b.v31;
    result.v31 = a.v31*b.v11 + a.v32*b.v21 + a.v33*b.v31;
    result.v41 = a.v41*b.v11 + a.v42*b.v21 + a.v43*b.v31 + b.v41;
    result.v12 = a.v11*b.v12 + a.v12*b.v22 + a.v13*b.v32;
    result.v22 = a.v21*b.v12 + a.v22*b.v22 + a.v23*b.v32;
    result.v32 = a.v31*b.v12 + a.v32*b.v22 + a.v33*b.v32;
    result.v42 = a.v41*b.v12 + a.v42*b.v22 + a.v43*b.v32 + b.v42;
    result.v13 = a.v11*b.v13 + a.v12*b.v23 + a.v13*b.v33;
    result.v23 = a.v21*b.v13 + a.v22*b.v23 + a.v23*b.v33;
    result.v33 = a.v31*b.v13 + a.v32*b.v23 + a.v33*b.v33;
    result.v43 = a.v41*b.v13 + a.v42*b.v23 + a.v43*b.v33 + b.v43;
    return result;
  }
}

// OFFSET: 0x00555360
// FUNCTION: fn_02034
void matrix::MakeXRotation(float radians) {
  this->Identity();

  const float sine = ClientSin(radians);
  const float cosine = ClientCos(radians);
  this->v22 = cosine;
  this->v33 = cosine;
  this->v23 = sine;
  this->v32 = -sine;
}

// OFFSET: 0x005553D0
// FUNCTION: fn_02035
void matrix::MakeYRotation(float radians) {
  this->Identity();

  const float sine = ClientSin(radians);
  const float cosine = ClientCos(radians);
  this->v11 = cosine;
  this->v33 = cosine;
  this->v13 = -sine;
  this->v31 = sine;
}

// OFFSET: 0x00555440
// FUNCTION: fn_02036
void matrix::MakeZRotation(float radians) {
  this->Identity();

  const float sine = ClientSin(radians);
  const float cosine = ClientCos(radians);
  this->v11 = cosine;
  this->v22 = cosine;
  this->v21 = -sine;
  this->v12 = sine;
}

// OFFSET: 0x00552F70
// FUNCTION: fn_02016
void matrix::AppendXRotation(float radians) {
  matrix rotation;
  rotation.MakeXRotation(radians);
  Rotate(this->values, rotation);
}

// OFFSET: 0x00553270
// FUNCTION: fn_02017
void matrix::AppendYRotation(float radians) {
  matrix composed;
  matrix rotation;
  rotation.MakeYRotation(radians);
  auto compose = [](matrix& result, const matrix& first, const matrix& second) {
      result.values[2] = first.values[0] * second.values[2] + first.values[1] * second.values[5] + first.values[2] * second.values[8];
      result.values[5] = first.values[3] * second.values[2] + first.values[4] * second.values[5] + first.values[5] * second.values[8];
      result.values[8] = first.values[6] * second.values[2] + first.values[7] * second.values[5] + first.values[8] * second.values[8];
      result.values[11] = first.values[9] * second.values[2] + first.values[10] * second.values[5] + first.values[11] * second.values[8] + second.values[11];
      result.values[1] = first.values[0] * second.values[1] + first.values[1] * second.values[4] + first.values[2] * second.values[7];
      result.values[4] = first.values[3] * second.values[1] + first.values[4] * second.values[4] + first.values[5] * second.values[7];
      result.values[7] = first.values[6] * second.values[1] + first.values[7] * second.values[4] + first.values[8] * second.values[7];
      result.values[10] = first.values[9] * second.values[1] + first.values[10] * second.values[4] + first.values[11] * second.values[7] + second.values[10];
      result.values[0] = first.values[0] * second.values[0] + first.values[1] * second.values[3] + first.values[2] * second.values[6];
      result.values[3] = first.values[3] * second.values[0] + first.values[4] * second.values[3] + first.values[5] * second.values[6];
      result.values[6] = first.values[6] * second.values[0] + first.values[7] * second.values[3] + first.values[8] * second.values[6];
      result.values[9] = first.values[9] * second.values[0] + first.values[10] * second.values[3] + first.values[11] * second.values[6] + second.values[9];
  };
  compose(composed, *this, rotation);
  *this = composed;
}

// OFFSET: 0x00553570
// FUNCTION: fn_02018
void matrix::AppendZRotation(float radians) {
  matrix composed;
  matrix rotation;
  rotation.MakeZRotation(radians);
  composed.Compose(*this, rotation);
  *this = composed;
}

// OFFSET: 0x005550C0
// FUNCTION: fn_02032
void matrix::MakeTranslate(float x, float y, float z) {
  std::memcpy(this->values, g_identityMatrix, sizeof(g_identityMatrix));
  this->values[9] = x;
  this->values[10] = y;
  this->values[11] = z;
}

// OFFSET: 0x00554B40
// FUNCTION: fn_02028
void matrix::SetScale(float x, float y, float z) {
  std::memcpy(this->values, g_identityMatrix, sizeof(g_identityMatrix));
  this->values[0] = x;
  this->values[4] = y;
  this->values[8] = z;
}

// OFFSET: 0x005528C0
// FUNCTION: fn_51721
void EulerToQuaternion(RotationQuaternion& result, float yaw, float pitch, float roll) {
  const float halfYaw = yaw * 0.5f;
  const float sinYaw = ClientSin(halfYaw);
  const float halfPitch = pitch * 0.5f;
  const float sinPitch = ClientSin(halfPitch);
  const float halfRoll = roll * 0.5f;
  const float sinRoll = ClientSin(halfRoll);
  const float cosYaw = ClientCos(halfYaw);
  const float cosPitch = ClientCos(halfPitch);
  const float cosRoll = ClientCos(halfRoll);

  result.x = sinRoll * cosPitch * cosYaw - cosRoll * sinPitch * sinYaw;
  result.y = cosRoll * sinPitch * cosYaw + sinRoll * cosPitch * sinYaw;
  result.z = cosRoll * cosPitch * sinYaw - sinRoll * sinPitch * cosYaw;
  result.w = cosRoll * cosPitch * cosYaw + sinRoll * sinPitch * sinYaw;
}

// OFFSET: 0x005529C0
// FUNCTION: fn_02014
void matrix::AppendScale(float x, float y, float z) {
  matrix composed;
  matrix scale;
  scale.SetScale(x, y, z);
  auto compose = [](matrix& result, const matrix& first, const matrix& second) {
      result.v12 = first.v11 * second.v12 + first.v12 * second.v22 + first.v13 * second.v32;
      result.v22 = first.v21 * second.v12 + first.v22 * second.v22 + first.v23 * second.v32;
      result.v32 = first.v31 * second.v12 + first.v32 * second.v22 + first.v33 * second.v32;
      result.v42 = first.v41 * second.v12 + first.v42 * second.v22 + first.v43 * second.v32 + second.v42;
      result.v11 = first.v11 * second.v11 + first.v12 * second.v21 + first.v13 * second.v31;
      result.v21 = first.v21 * second.v11 + first.v22 * second.v21 + first.v23 * second.v31;
      result.v31 = first.v31 * second.v11 + first.v32 * second.v21 + first.v33 * second.v31;
      result.v41 = first.v41 * second.v11 + first.v42 * second.v21 + first.v43 * second.v31 + second.v41;
      result.v13 = first.v11 * second.v13 + first.v12 * second.v23 + first.v13 * second.v33;
      result.v23 = first.v21 * second.v13 + first.v22 * second.v23 + first.v23 * second.v33;
      result.v33 = first.v31 * second.v13 + first.v32 * second.v23 + first.v33 * second.v33;
      result.v43 = first.v41 * second.v13 + first.v42 * second.v23 + first.v43 * second.v33 + second.v43;
  };
  compose(composed, *this, scale);
  *this = composed;
}

// OFFSET: 0x00552CA0
// FUNCTION: fn_02015
void matrix::AppendTranslate(const float* position) {
  matrix& self = *this;
  float x[4], y[4], z[4];
  float* resultValues = this->values;
  float* values = self.values;
  float (&yValues)[4] = y;
  float (&xValues)[4] = x;
  float* xPtr = x;
  float (&zValues)[4] = z;
  float* yPtr = y;
  float* zPtr = z;
  float positionY = position[1];
  float positionX = position[0];
  float positionZ = position[2];
  matrix translation;
  matrix& translationRef = translation;
  std::memcpy(translationRef.values, g_identityMatrix, sizeof(translationRef.values));
  float pos[3]{positionX, positionY, positionZ};
  const float& posX = pos[0];
  float* translationWritable = translationRef.values;
  *(translationWritable + 9) = posX;
  const float& posY = pos[1];
  *(translationWritable + 10) = posY;
  *(translationWritable + 11) = pos[2];
  const float* translationConst = translation.values;
  const float* translationValues = translation.values;
  float v22 = translationValues[4];
  const float& v21 = translationValues[3];
  const float& v32 = translationConst[7];
  const float& v23 = translationValues[5];
  const float& v31 = translationConst[6];
  const float& v12 = translationConst[1];
  const float& v33 = translationConst[8];
  const float& v11 = translationConst[0];
  unsigned index = 0;
  const float& v13 = translationConst[2];
  for (int row = 0; row <= 3; row++, index += 3) {
    float rowX = *(values + index);
    float yValue = *(values + index + 1);
    yValues[row] = yValue;
    float xValue = rowX;
    xPtr[row] = xValue;
    float zValue = *(values + index + 2);
    zValues[row] = zValue;
  }
  index = 0;
  for (int row = 0; row <= 3; ++row, index += 3) {
    float xr2 = xValues[row];
    float yr2 = yPtr[row];
    float zr2 = zValues[row];
    const float newX = (xr2 * v11 + yr2 * v21) + zr2 * v31;
    values[index] = (newX);
    const float newY = (xr2 * v12 + yr2 * v22) + zr2 * v32;
    *(values + index + 1) = (newY);
    const float newZ = (xr2 * v13 + yr2 * v23) + zr2 * v33;
    resultValues[index + 2] = (newZ);
  }
  const float& v41 = translationValues[9];
  const float& v42 = translationValues[10];
  const float& v43 = translationValues[11];
  float& resultV41 = values[9];
  float& resultV42 = values[10];
  float& resultV43 = values[11];
  resultValues[9] = (v41 + resultV41);
  resultValues[10] = (v42 + resultV42);
  resultValues[11] = (v43 + resultV43);
}

// OFFSET: 0x005554B0
// FUNCTION: fn_02037
void matrix::Compose(const matrix& first, const matrix& second) {
  v11 = first.v11 * second.v11 + first.v12 * second.v21 + first.v13 * second.v31;
  v21 = first.v21 * second.v11 + first.v22 * second.v21 + first.v23 * second.v31;
  v31 = first.v31 * second.v11 + first.v32 * second.v21 + first.v33 * second.v31;
  v41 = first.v41 * second.v11 + first.v42 * second.v21 + first.v43 * second.v31 + second.v41;
  v12 = first.v11 * second.v12 + first.v12 * second.v22 + first.v13 * second.v32;
  v22 = first.v21 * second.v12 + first.v22 * second.v22 + first.v23 * second.v32;
  v32 = first.v31 * second.v12 + first.v32 * second.v22 + first.v33 * second.v32;
  v42 = first.v41 * second.v12 + first.v42 * second.v22 + first.v43 * second.v32 + second.v42;
  v13 = first.v11 * second.v13 + first.v12 * second.v23 + first.v13 * second.v33;
  v23 = first.v21 * second.v13 + first.v22 * second.v23 + first.v23 * second.v33;
  v33 = first.v31 * second.v13 + first.v32 * second.v23 + first.v33 * second.v33;
  v43 = first.v41 * second.v13 + first.v42 * second.v23 + first.v43 * second.v33 + second.v43;
}

// OFFSET: 0x00554920
// FUNCTION: fn_02027
void matrix::MakeInverse(const matrix& source) {
  const float determinant = ((source.values[4] * source.values[8] - source.values[5] * source.values[7]) * source.values[0] -
                             (source.values[3] * source.values[8] - source.values[6] * source.values[5]) * source.values[1]) +
                            (source.values[3] * source.values[7] - source.values[6] * source.values[4]) * source.values[2];
  const float inverse = g_projectionDepthNumerator / determinant;
  const float negative = -inverse;
  const float firstX = (source.values[4] * source.values[8] - source.values[5] * source.values[7]) * inverse;
  values[0] = firstX;
  const float firstY = (source.values[1] * source.values[8] - source.values[7] * source.values[2]) * negative;
  values[1] = firstY;
  const float firstZ = (source.values[1] * source.values[5] - source.values[2] * source.values[4]) * inverse;
  values[2] = firstZ;
  const float secondX = (source.values[3] * source.values[8] - source.values[6] * source.values[5]) * negative;
  values[3] = secondX;
  const float secondY = (source.values[0] * source.values[8] - source.values[2] * source.values[6]) * inverse;
  values[4] = secondY;
  const float secondZ = (source.values[0] * source.values[5] - source.values[2] * source.values[3]) * negative;
  values[5] = secondZ;
  const float thirdX = (source.values[7] * source.values[3] - source.values[6] * source.values[4]) * inverse;
  values[6] = thirdX;
  const float thirdY = (source.values[7] * source.values[0] - source.values[1] * source.values[6]) * negative;
  values[7] = thirdY;
  const float thirdZ = (source.values[4] * source.values[0] - source.values[1] * source.values[3]) * inverse;
  values[8] = thirdZ;

  values[9] = -(firstX * source.values[9] + secondX * source.values[10] + thirdX * source.values[11]);
  float y = firstY * source.values[9];
  y += secondY * source.values[10];
  y += thirdY * source.values[11];
  values[10] = -y;
  values[11] = -((secondZ * source.values[10] + firstZ * source.values[9]) + thirdZ * source.values[11]);
}

// OFFSET: 0x00554620
// FUNCTION: fn_02026
int matrix::IsIdentity() const {
  const float tolerance = 1.0e-5f;
  if (std::fabs(this->values[0] - 1.0f) > tolerance || std::fabs(this->values[4] - 1.0f) > tolerance || std::fabs(this->values[8] - 1.0f) > tolerance ||
      std::fabs(this->values[1]) > tolerance || std::fabs(this->values[2]) > tolerance || std::fabs(this->values[3]) > tolerance ||
      std::fabs(this->values[5]) > tolerance || std::fabs(this->values[6]) > tolerance || std::fabs(this->values[7]) > tolerance ||
      std::fabs(this->values[9]) > tolerance || std::fabs(this->values[10]) > tolerance || std::fabs(this->values[11]) > tolerance) {
    return 0;
  }
  return 1;
}

// OFFSET: 0x00554E10
// FUNCTION: fn_45850
void matrix::MakeTransform(const float* position, const float* rotaxis, float rotangle) {
  const float omega = rotangle / 2.0f;
  const float s = ClientSin(omega);
  const float qx = rotaxis[0] * s;
  const float qy = rotaxis[1] * s;
  const float qz = rotaxis[2] * s;
  const float qw = ClientCos(omega);

  const float x2 = qx + qx;
  const float y2 = qy + qy;
  const float z2 = qz + qz;
  const float wx = qw * x2;
  const float wy = qw * y2;
  const float wz = qw * z2;
  const float xx = qx * x2;
  const float xy = qx * y2;
  const float xz = qx * z2;
  const float yy = qy * y2;
  const float yz = qy * z2;
  const float zz = qz * z2;

  this->values[0] = 1.0f - (yy + zz);
  this->values[1] = xy + wz;
  this->values[2] = xz - wy;
  this->values[3] = xy - wz;
  this->values[4] = 1.0f - (xx + zz);
  this->values[5] = yz + wx;
  this->values[6] = xz + wy;
  this->values[7] = yz - wx;
  this->values[8] = 1.0f - (xx + yy);
  for (int i = 0; i < 3; ++i) {
    this->values[i + 9] = position[i];
  }
}

// OFFSET: 0x00554F70
// FUNCTION: fn_02031
void matrix::MakeTransform(const float* rotaxis, float rotangle) {
  const float omega = rotangle / 2.0f;
  const float s = ClientSin(omega);
  const float qx = rotaxis[0] * s;
  const float qy = rotaxis[1] * s;
  const float qz = rotaxis[2] * s;
  const float qw = ClientCos(omega);

  const float x2 = qx + qx;
  const float y2 = qy + qy;
  const float z2 = qz + qz;
  const float wx = qw * x2;
  const float wy = qw * y2;
  const float wz = qw * z2;
  const float xx = qx * x2;
  const float xy = qx * y2;
  const float xz = qx * z2;
  const float yy = qy * y2;
  const float yz = qy * z2;
  const float zz = qz * z2;

  this->values[0] = 1.0f - (yy + zz);
  this->values[1] = xy + wz;
  this->values[2] = xz - wy;
  this->values[3] = xy - wz;
  this->values[4] = 1.0f - (xx + zz);
  this->values[5] = yz + wx;
  this->values[6] = xz + wy;
  this->values[7] = yz - wx;
  this->values[8] = 1.0f - (xx + yy);
  this->values[9] = 0;
  this->values[10] = 0;
  this->values[11] = 0;
}

// OFFSET: 0x005544C0
// FUNCTION: fn_46340
RotationQuaternion SlerpQuaternion(double amount, const RotationQuaternion& first, const RotationQuaternion& second) {
  double dot = second.w * first.w + second.x * first.x + second.y * first.y + second.z * first.z;
  RotationQuaternion end;
  if (0.0 > dot) {
    dot = -dot;
    end.x = -second.x;
    end.y = -second.y;
    end.z = -second.z;
    end.w = -second.w;
  } else {
    end = second;
  }

  float firstWeight;
  float secondWeight;
  if (1.0 - dot > 0.00001f) {
    const double angle = std::acos(dot);
    const double sine = ClientSin(static_cast<float>(angle));
    const float firstSine = ClientSin(static_cast<float>((1.0 - amount) * angle));
    const float secondSine = ClientSin(static_cast<float>(amount * angle));
    firstWeight = static_cast<float>(firstSine / sine);
    secondWeight = static_cast<float>(secondSine / sine);
  } else {
    firstWeight = static_cast<float>(1.0 - amount);
    secondWeight = static_cast<float>(amount);
  }

  RotationQuaternion result{
    firstWeight * first.w + secondWeight * end.w,
    firstWeight * first.x + secondWeight * end.x,
    firstWeight * first.y + secondWeight * end.y,
    firstWeight * first.z + secondWeight * end.z,
  };
  return result;
}

// OFFSET: 0x005546F0
// FUNCTION: fn_46341
void MatrixToQuaternion(RotationQuaternion& result, const matrix& rotation) {
  const float* m = rotation.values;
  const float z = -m[0] - m[4] + m[8] + g_projectionDepthNumerator;
  const float x = m[0] - m[4] - m[8] + g_projectionDepthNumerator;
  const float y = m[4] - m[0] - m[8] + g_projectionDepthNumerator;
  const float w = m[4] + m[0] + m[8] + g_projectionDepthNumerator;
  const float wz = z > w ? z : w;
  const float wyz = y > wz ? y : wz;
  const float largest = x > wyz ? x : wyz;
  const float divisor = SquareRoot(largest) * 2.0f;

  if (x == largest) {
    result.x = largest / divisor;
    result.y = (m[3] + m[1]) / divisor;
    result.z = (m[6] + m[2]) / divisor;
    result.w = (m[7] - m[5]) / divisor;
  } else if (y == largest) {
    const float xValue = (m[3] + m[1]) / divisor;
    result.y = largest / divisor;
    result.x = xValue;
    result.z = (m[7] + m[5]) / divisor;
    result.w = (m[2] - m[6]) / divisor;
  } else if (z == largest) {
    result.x = (m[6] + m[2]) / divisor;
    const float yValue = m[7] + m[5];
    result.z = largest / divisor;
    result.y = yValue / divisor;
    result.w = (m[3] - m[1]) / divisor;
  } else if (w == largest) {
    result.x = (m[7] - m[5]) / divisor;
    result.y = (m[2] - m[6]) / divisor;
    const float zValue = m[3] - m[1];
    result.w = largest / divisor;
    result.z = zValue / divisor;
  }

  if (result.w < 0.0f) {
    result = {-result.w, -result.x, -result.y, -result.z};
  }
}

// GLOBAL: gl_24568
float g_radTable[722];

// GLOBAL: gl_24572
float g_sinTable[722];

// GLOBAL: gl_24574
float g_cosTable[722];

// INLINED
static void Wrap(int& degrees) {
  if (degrees > 360 || degrees < -360) {
    degrees %= 360;
  }
}

// OFFSET: 0x00554280
// FUNCTION: fn_02021
void CreateTrigonometricTable() {
  for (int index = 0; index <= 360; ++index) {
    g_radTable[index] = static_cast<float>(index) / 180.0f * 3.141592f;
    g_sinTable[index] = ClientSin(g_radTable[index]);
    g_cosTable[index] = ClientCos(g_radTable[index]);
    g_radTable[index + 361] = -g_radTable[index];
    g_sinTable[index + 361] = -g_sinTable[index];
    g_cosTable[index + 361] = -g_cosTable[index];
  }
}

// OFFSET: 0x00554340
// FUNCTION: fn_02022
ModelQuaternionKey matrix::GetRotation() const {
  ModelQuaternionKey result;
  const float trace = ((this->values[0] + g_projectionDepthNumerator) + this->values[4]) + this->values[8];
  const float root = SquareRoot(trace);
  const float w = root * g_depthAverageHalf;
  result.w = w;
  const float divisor = w * g_effectIconRadius;
  result.x = (this->values[7] - this->values[5]) / divisor;
  result.y = (this->values[2] - this->values[6]) / divisor;
  result.z = (this->values[3] - this->values[1]) / divisor;

  return result;
}

// OFFSET: 0x00554420
// FUNCTION: fn_02024
float GetRadian(int degrees) {
  Wrap(degrees);
  if (degrees < 0) {
    return g_radTable[361 + degrees];
  }
  return g_radTable[degrees];
}

// OFFSET: 0x00554470
// FUNCTION: fn_02025
float ClientSine(int degrees) {
  Wrap(degrees);
  if (degrees < 0) {
    return g_sinTable[361 + degrees];
  }
  return g_sinTable[degrees];
}

// OFFSET: 0x005543D0
// FUNCTION: fn_02023
float ClientCosine(int degrees) {
  Wrap(degrees);
  if (degrees < 0) {
    return g_cosTable[361 + degrees];
  }
  return g_cosTable[degrees];
}

// OFFSET: 0x00556E40
// FUNCTION: fn_02038
float ClientCos(float radians) {
  __asm {
    fld radians
    fcos
    fstp radians
  }
  return radians;
}

// OFFSET: 0x00556E50
// FUNCTION: fn_02039
float ClientSin(float radians) {
  __asm {
    fld radians
    fsin
    fstp radians
  }
  return radians;
}

// INLINED
static void Normalize(vector3d& vector) {
  float oomag = 1.0f / SquareRoot(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
  vector.x *= oomag;
  vector.y *= oomag;
  vector.z *= oomag;
}

// INLINED
static void CrossProduct(vector3d& result, const vector3d& a, const vector3d& b) {
  result.x = a.y * b.z - a.z * b.y;
  result.y = a.z * b.x - a.x * b.z;
  result.z = a.x * b.y - a.y * b.x;
}

// INLINED
static float DotProduct(const vector3d& a, const vector3d& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

// OFFSET: 0x00555110
// FUNCTION: fn_02033
void matrix::LookAt(const vector3d& from, const vector3d& at, const vector3d& worldUp) {
  this->Identity();

  vector3d upDir, right, viewDir;
  viewDir = vector3d{at.x - from.x, at.y - from.y, at.z - from.z};
  Normalize(viewDir);
  CrossProduct(right, worldUp, viewDir);
  Normalize(right);
  CrossProduct(upDir, viewDir, right);
  Normalize(upDir);

  this->values[0] = right.x;
  this->values[3] = right.y;
  this->values[6] = right.z;
  this->values[1] = upDir.x;
  this->values[4] = upDir.y;
  this->values[7] = upDir.z;
  this->values[2] = viewDir.x;
  this->values[5] = viewDir.y;
  this->values[8] = viewDir.z;
  this->values[9] = -DotProduct(right, from);
  this->values[10] = -DotProduct(upDir, from);
  this->values[11] = -DotProduct(viewDir, from);
}

// OFFSET: 0x00556E60
// FUNCTION: fn_02040
float SquareRoot(float value) {
  __asm {
    fld value
    fsqrt
    fstp value
  }
  return value;
}

// OFFSET: 0x00555ED0
// FUNCTION: fn_48536
void QuaternionToMatrix(matrix& result, const RotationQuaternion& quaternion) {
  const float xx = quaternion.x * quaternion.x;
  const float yy = quaternion.y * quaternion.y;
  const float zz = quaternion.z * quaternion.z;
  const float xy = quaternion.x * quaternion.y;
  const float xz = quaternion.x * quaternion.z;
  const float yz = quaternion.y * quaternion.z;
  const float wx = quaternion.w * quaternion.x;
  const float wy = quaternion.w * quaternion.y;
  const float wz = quaternion.w * quaternion.z;

  result.v11 = 1.0f - 2.0f * (yy + zz);
  result.v12 = 2.0f * (xy - wz);
  result.v13 = 2.0f * (xz + wy);

  result.v21 = 2.0f * (xy + wz);
  result.v22 = 1.0f - 2.0f * (xx + zz);
  result.v23 = 2.0f * (yz - wx);

  result.v31 = 2.0f * (xz - wy);
  result.v32 = 2.0f * (yz + wx);
  result.v33 = 1.0f - 2.0f * (xx + yy);

  result.v41 = result.v42 = result.v43 = 0.0f;
}

// OFFSET: 0x005560D0
// FUNCTION: fn_48537
void matrix::MakeInverseScaled(const matrix& source) {
  const float firstScale =
    g_projectionDepthNumerator / (source.values[0] * source.values[0] + source.values[1] * source.values[1] + source.values[2] * source.values[2]);
  const float secondScale =
    g_projectionDepthNumerator / (source.values[3] * source.values[3] + source.values[4] * source.values[4] + source.values[5] * source.values[5]);
  const float thirdScale =
    g_projectionDepthNumerator / (source.values[6] * source.values[6] + source.values[7] * source.values[7] + source.values[8] * source.values[8]);

  values[0] = source.values[0];
  values[3] = source.values[1];
  values[6] = source.values[2];
  values[1] = source.values[3];
  values[4] = source.values[4];
  values[7] = source.values[5];
  values[2] = source.values[6];
  values[5] = source.values[7];
  values[8] = source.values[8];

  values[9] = -(values[0] * source.values[9] + values[3] * source.values[10] + values[6] * source.values[11]);
  values[10] = -(values[1] * source.values[9] + values[4] * source.values[10] + values[7] * source.values[11]);
  values[11] = -(values[2] * source.values[9] + values[5] * source.values[10] + values[8] * source.values[11]);

  values[0] *= firstScale;
  values[1] *= secondScale;
  values[2] *= thirdScale;
  values[3] *= firstScale;
  values[4] *= secondScale;
  values[5] *= thirdScale;
  values[6] *= firstScale;
  values[7] *= secondScale;
  values[8] *= thirdScale;
  values[9] *= firstScale;
  values[10] *= secondScale;
  values[11] *= thirdScale;
}

// OFFSET: 0x00556A70
// FUNCTION: fn_48538
void matrix::MakeView(const vector3d& from, const vector3d& viewDir, const vector3d& up, const vector3d& right) {
  v11 = right.x;
  v21 = right.y;
  v31 = right.z;
  v12 = up.x;
  v22 = up.y;
  v32 = up.z;
  v13 = viewDir.x;
  v23 = viewDir.y;
  v33 = viewDir.z;
  v41 = DotProduct(right, from);
  v42 = DotProduct(up, from);
  v43 = DotProduct(viewDir, from);

  v41 = -v41;
  v42 = -v42;
  v43 = -v43;
}

// OFFSET: 0x00555830
// FUNCTION: fn_51457
void matrix::PrependScale(float x, float y, float z) {
  matrix scale;
  scale.SetScale(x, y, z);
  *this = Multiply(scale, *this);
}

// OFFSET: 0x00555AF0
// FUNCTION: fn_51460
void matrix::PrependTranslate(const float* position) {
  matrix translation;
  translation.MakeTranslate(position[0], position[1], position[2]);
  *this = Multiply(translation, *this);
}

// OFFSET: 0x00554900
// FUNCTION: fn_51451
void vector3d::SetThirdColumn(const matrix& source) {
  this->x = source.v13;
  this->y = source.v23;
  this->z = source.v33;
}

// OFFSET: 0x005556D0
// FUNCTION: fn_51456
void matrix::MakeNormalized(const matrix& source) {
  const float firstScale = SquareRoot(source.v11 * source.v11 + source.v12 * source.v12 + source.v13 * source.v13);
  const float secondScale = SquareRoot(source.v21 * source.v21 + source.v22 * source.v22 + source.v23 * source.v23);
  const float thirdScale = SquareRoot(source.v31 * source.v31 + source.v32 * source.v32 + source.v33 * source.v33);

  constexpr int rowCount = static_cast<int>(sizeof(m) / sizeof(m[0]));
  for (int i = 0; i < rowCount; ++i) {
    m[i][0] = source.m[i][0] / firstScale;
    m[i][1] = source.m[i][1] / secondScale;
    m[i][2] = source.m[i][2] / thirdScale;
  }
}

// OFFSET: 0x00555D90
// FUNCTION: fn_51462
float QuaternionDot(const RotationQuaternion& first, const RotationQuaternion& second) {
  return first.w * second.w + first.x * second.x + first.y * second.y + first.z * second.z;
}

// OFFSET: 0x00555DE0
// FUNCTION: fn_51464
void QuaternionMultiply(RotationQuaternion& result, const RotationQuaternion& first, const RotationQuaternion& second) {
  result.x = first.x * second.w + first.y * second.z - first.z * second.y + first.w * second.x;
  result.y = first.y * second.w - first.x * second.z + first.z * second.x + first.w * second.y;
  result.z = first.x * second.y - first.y * second.x + first.z * second.w + first.w * second.z;
  result.w = -first.x * second.x - first.y * second.y - first.z * second.z + first.w * second.w;
}

// OFFSET: 0x00556010
// FUNCTION: fn_51467
void QuaternionToAxisAngle(vector3d& axis, float& angle, const RotationQuaternion& quaternion) {
  angle = std::acos(quaternion.w) * 2.0f;
  if (angle == 0.0f) {
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 0.0f;
  } else {
    axis.x = quaternion.x / ClientSin(angle / 2.0f);
    axis.y = quaternion.y / ClientSin(angle / 2.0f);
    axis.z = quaternion.z / ClientSin(angle / 2.0f);
  }
}

// OFFSET: 0x00556540
// FUNCTION: fn_51469
void AxisAngleToQuaternion(RotationQuaternion& result, const vector3d& axis, const float& angle) {
  if (angle == 0.0f) {
    result.x = 0.0f;
    result.y = 0.0f;
    result.z = 0.0f;
    result.w = 1.0f;
  } else {
    result.x = ClientSin(angle / 2.0f) * axis.x;
    result.y = ClientSin(angle / 2.0f) * axis.y;
    result.z = ClientSin(angle / 2.0f) * axis.z;
    result.w = ClientCos(angle / 2.0f);
  }
}

// OFFSET: 0x00556610
// FUNCTION: fn_51470
float SquaredDistanceToLine(const ray3d& ray, const vector3d& point) {
  vector3d pointOffset{point.x - ray.origin.x, point.y - ray.origin.y, point.z - ray.origin.z};
  const float directionProjection = DotProduct(ray.direction, pointOffset);
  pointOffset.x -= ray.direction.x * directionProjection;
  pointOffset.y -= ray.direction.y * directionProjection;
  pointOffset.z -= ray.direction.z * directionProjection;
  return DotProduct(pointOffset, pointOffset);
}

// OFFSET: 0x00556A10
// FUNCTION: fn_51473
void matrix::MakeWorld(const vector3d& from, const vector3d& viewDir, const vector3d& up, const vector3d& right) {
  v11 = right.x;
  v12 = right.y;
  v13 = right.z;
  v21 = up.x;
  v22 = up.y;
  v23 = up.z;
  v31 = viewDir.x;
  v32 = viewDir.y;
  v33 = viewDir.z;
  v41 = from.x;
  v42 = from.y;
  v43 = from.z;
}

// OFFSET: 0x00556320
// FUNCTION: fn_51468
void matrix::MakeWorld(const vector3d& from, const vector3d& at, int roll) {
  vector3d up, right, viewDir;
  viewDir = vector3d{at.x - from.x, at.y - from.y, at.z - from.z};
  Normalize(viewDir);

  if (viewDir.x == 0.0f && viewDir.z == 0.0f) {
    right.x = 1.0f;
    right.y = 0.0f;
    right.z = 0.0f;
  } else {
    CrossProduct(right, g_worldUp, viewDir);
  }
  Normalize(right);

  CrossProduct(up, viewDir, right);
  Normalize(up);

  this->MakeWorld(from, viewDir, up, right);
  this->AppendZRotation(static_cast<float>(roll));
}

// OFFSET: 0x00556B80
// FUNCTION: fn_51474
void matrix::MakeView(const vector3d& from, const vector3d& at, int roll) {
  vector3d up, right, viewDir;
  viewDir = vector3d{at.x - from.x, at.y - from.y, at.z - from.z};
  Normalize(viewDir);

  if (viewDir.x == 0.0f && viewDir.z == 0.0f) {
    right.x = 1.0f;
    right.y = 0.0f;
    right.z = 0.0f;
  } else {
    CrossProduct(right, g_worldUp, viewDir);
  }

  CrossProduct(up, viewDir, right);
  Normalize(right);
  Normalize(up);

  this->MakeView(from, viewDir, up, right);
  this->AppendZRotation(static_cast<float>(roll));
}

// OFFSET: 0x00556850
// FUNCTION: fn_51472
void matrix::MakeViewRotation(const vector3d& viewDir) {
  vector3d up, right;
  if (viewDir.x == 0.0f && viewDir.z == 0.0f) {
    right.x = 1.0f;
    right.y = 0.0f;
    right.z = 0.0f;
  } else {
    CrossProduct(right, g_worldUp, viewDir);
  }

  CrossProduct(up, viewDir, right);
  Normalize(right);
  Normalize(up);

  v11 = right.x;
  v21 = right.y;
  v31 = right.z;
  v41 = 0.0f;
  v12 = up.x;
  v22 = up.y;
  v32 = up.z;
  v42 = 0.0f;
  v13 = viewDir.x;
  v23 = viewDir.y;
  v33 = viewDir.z;
  v43 = 0.0f;
}

// OFFSET: 0x005566A0
// FUNCTION: fn_51471
void matrix::MakeYAxisBasis(vector3d direction) {
  const float scale = 1.0f / SquareRoot(direction.y * direction.y + direction.x * direction.x + direction.z * direction.z);
  direction.x *= scale;
  direction.y *= scale;
  direction.z *= scale;

  const vector3d forward{0.0f, 0.0f, 1.0f};
  vector3d right;
  CrossProduct(right, direction, forward);
  Normalize(right);

  vector3d viewDir;
  CrossProduct(viewDir, right, direction);
  Normalize(viewDir);

  v11 = right.x;
  v12 = right.y;
  v13 = right.z;
  v21 = direction.x;
  v22 = direction.y;
  v23 = direction.z;
  v31 = viewDir.x;
  v32 = viewDir.y;
  v33 = viewDir.z;
  v41 = 0.0f;
  v42 = 0.0f;
  v43 = 0.0f;
}

// OFFSET: 0x007594B0
// FUNCTION: fn_08013
void GrannyAnimationLibrary::FreeInstance() {
  if (GrannyModelInstance* instance = this->instance) {
    for (int index = 0; index < instance->meshCount; ++index) {
      GrannyMeshEntry& entry = instance->meshes[index];
      GrannyFreeMeshBinding(entry.binding);
      GrannyFreeMeshDeformer(entry.deformer);
      delete entry.indices;
    }

    GrannyFreeModelInstance(instance->instance);
    GrannyFreeWorldPose(instance->worldPose);
    delete[] instance->meshes;
  }

  delete this->instance;
  this->instance = nullptr;
}
