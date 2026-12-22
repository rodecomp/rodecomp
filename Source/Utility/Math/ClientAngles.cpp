#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ClientAngles.h"
#include "Utility/Math/RayTriangle.h"
#include "Utility/Math/Vector3d.h"

#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Render/Projection/RenderProjection.h"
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
      float tmp0 = *(values + index + 1);
      y[row] = tmp0;
      float tmp1 = vref;
      x[row] = tmp1;
      float tmp2 = *(values + index + 2);
      z[row] = tmp2;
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
  __forceinline void Prepend(float* values, const matrix& transform) {
    const float* rotation = transform.values;
    float x[3];
    float y[3];
    float z[3];
    for (unsigned column = 0; column < 3; ++column) {
      x[column] = values[column];
      y[column] = values[column + 3];
      z[column] = values[column + 6];
    }

    for (unsigned row = 0, index = 0; row < 3; ++row, index += 3) {
      float sum0 = x[0] * rotation[index];
      sum0 += y[0] * rotation[index + 1];
      sum0 += z[0] * rotation[index + 2];
      values[index] = sum0;
      float sum1 = x[1] * rotation[index];
      sum1 += y[1] * rotation[index + 1];
      sum1 += z[1] * rotation[index + 2];
      values[index + 1] = sum1;
      float sum2 = x[2] * rotation[index];
      sum2 += y[2] * rotation[index + 1];
      sum2 += z[2] * rotation[index + 2];
      values[index + 2] = sum2;
    }

    float translation0 = x[0] * rotation[9];
    translation0 += y[0] * rotation[10];
    translation0 += z[0] * rotation[11];
    values[9] += translation0;

    float translation1 = x[1] * rotation[9];
    translation1 += y[1] * rotation[10];
    translation1 += z[1] * rotation[11];
    values[10] += translation1;

    float translation2 = x[2] * rotation[9];
    translation2 += y[2] * rotation[10];
    translation2 += z[2] * rotation[11];
    values[11] += translation2;
  }
}

// OFFSET: 0x00555360
// FUNCTION: fn_02034
void matrix::MakeXRotation(float radians) {
  this->Identity();

  const float sine = ClientSin(radians);
  const float cosine = ClientCos(radians);
  this->values[4] = cosine;
  this->values[8] = cosine;
  this->values[5] = sine;
  this->values[7] = -sine;
}

// OFFSET: 0x005553D0
// FUNCTION: fn_02035
void matrix::MakeYRotation(float radians) {
  this->Identity();

  const float sine = ClientSin(radians);
  const float cosine = ClientCos(radians);
  this->values[0] = cosine;
  this->values[8] = cosine;
  this->values[2] = -sine;
  this->values[6] = sine;
}

// OFFSET: 0x00555440
// FUNCTION: fn_02036
void matrix::MakeZRotation(float radians) {
  this->Identity();

  const float sine = ClientSin(radians);
  const float cosine = ClientCos(radians);
  this->values[0] = cosine;
  this->values[4] = cosine;
  this->values[3] = -sine;
  this->values[1] = sine;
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
  matrix temp;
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
  compose(temp, *this, rotation);
  *this = temp;
}

// OFFSET: 0x00553570
// FUNCTION: fn_02018
void matrix::AppendZRotation(float radians) {
  matrix temp;
  matrix rotation;
  rotation.MakeZRotation(radians);
  temp.Compose(*this, rotation);
  *this = temp;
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
  const float sinYaw = ClientSin(yaw * 0.5f);
  const float sinPitch = ClientSin(pitch * 0.5f);
  const float sinRoll = ClientSin(roll * 0.5f);
  const float cosYaw = ClientCos(yaw * 0.5f);
  const float cosPitch = ClientCos(pitch * 0.5f);
  const float cosRoll = ClientCos(roll * 0.5f);

  result.x = sinRoll * cosPitch * cosYaw - cosRoll * sinPitch * sinYaw;
  result.y = cosRoll * sinPitch * cosYaw + sinRoll * cosPitch * sinYaw;
  result.z = cosRoll * cosPitch * sinYaw - sinRoll * sinPitch * cosYaw;
  result.w = cosRoll * cosPitch * cosYaw + sinRoll * sinPitch * sinYaw;
}

// OFFSET: 0x005529C0
// FUNCTION: fn_02014
void matrix::AppendScale(float x, float y, float z) {
  matrix temp;
  matrix scale;
  scale.SetScale(x, y, z);
  auto compose = [](matrix& result, const matrix& first, const matrix& second) {
      result.values[1] = first.values[0] * second.values[1] + first.values[1] * second.values[4] + first.values[2] * second.values[7];
      result.values[4] = first.values[3] * second.values[1] + first.values[4] * second.values[4] + first.values[5] * second.values[7];
      result.values[7] = first.values[6] * second.values[1] + first.values[7] * second.values[4] + first.values[8] * second.values[7];
      result.values[10] = first.values[9] * second.values[1] + first.values[10] * second.values[4] + first.values[11] * second.values[7] + second.values[10];
      result.values[0] = first.values[0] * second.values[0] + first.values[1] * second.values[3] + first.values[2] * second.values[6];
      result.values[3] = first.values[3] * second.values[0] + first.values[4] * second.values[3] + first.values[5] * second.values[6];
      result.values[6] = first.values[6] * second.values[0] + first.values[7] * second.values[3] + first.values[8] * second.values[6];
      result.values[9] = first.values[9] * second.values[0] + first.values[10] * second.values[3] + first.values[11] * second.values[6] + second.values[9];
      result.values[2] = first.values[0] * second.values[2] + first.values[1] * second.values[5] + first.values[2] * second.values[8];
      result.values[5] = first.values[3] * second.values[2] + first.values[4] * second.values[5] + first.values[5] * second.values[8];
      result.values[8] = first.values[6] * second.values[2] + first.values[7] * second.values[5] + first.values[8] * second.values[8];
      result.values[11] = first.values[9] * second.values[2] + first.values[10] * second.values[5] + first.values[11] * second.values[8] + second.values[11];
  };
  compose(temp, *this, scale);
  *this = temp;
}

// OFFSET: 0x00552CA0
// FUNCTION: fn_02015
void matrix::AppendTranslate(const float* position) {
  matrix& self = *this;
  float x[4], y[4], z[4];
  float* vref12 = this->values;
  float* values = self.values;
  float (&yref)[4] = y;
  float (&xref)[4] = x;
  float* xp = x;
  float (&zref)[4] = z;
  float* yp = y;
  float* zp = z;
  float pos1 = position[1];
  float pos0 = position[0];
  float pos2 = position[2];
  matrix translation;
  matrix& tp = translation;
  std::memcpy(tp.values, g_identityMatrix, sizeof(tp.values));
  float pos[3]{pos0, pos1, pos2};
  const float& posRef = pos[0];
  float* tv2 = tp.values;
  *(tv2 + 9) = posRef;
  const float& posRef1 = pos[1];
  *(tv2 + 10) = posRef1;
  *(tv2 + 11) = pos[2];
  const float* rotation = translation.values;
  const float* rref12 = translation.values;
  float r4 = rref12[4];
  const float& r3 = rref12[3];
  const float& r7 = rotation[7];
  const float& r5 = rref12[5];
  const float& r6 = rotation[6];
  const float& r1 = rotation[1];
  const float& r8 = rotation[8];
  const float& r0 = rotation[0];
  unsigned index = 0;
  const float& r2 = rotation[2];
  for (int row = 0; row <= 3; row++, index += 3) {
    float vref = *(values + index);
    float tmp0 = *(values + index + 1);
    yref[row] = tmp0;
    float tmp1 = vref;
    xp[row] = tmp1;
    float tmp2 = *(values + index + 2);
    zref[row] = tmp2;
  }
  index = 0;
  for (int row = 0; row <= 3; ++row, index += 3) {
    float xr2 = xref[row];
    float yr2 = yp[row];
    float zr2 = zref[row];
    float tmp0 = xr2 * r0 + yr2 * r3;
    tmp0 += zr2 * r6;
    values[index] = (tmp0);
    float xr = xref[row];
    float yr = yp[row];
    float zr = zref[row];
    float tmp = xr * r1 + yr * r4;
    tmp += zr * r7;
    *(values + index + 1) = (tmp);
    float tmp2 = xr2 * r2 + yr2 * r5;
    tmp2 += zr2 * r8;
    vref12[index + 2] = (tmp2);
  }
  const float& r9 = rref12[9];
  const float& r10 = rref12[10];
  const float& r11 = rref12[11];
  float& t9 = values[9];
  float& t10 = values[10];
  float& t11 = values[11];
  vref12[9] = (r9 + t9);
  vref12[10] = (r10 + t10);
  vref12[11] = (r11 + t11);
}

// OFFSET: 0x005554B0
// FUNCTION: fn_02037
void matrix::Compose(const matrix& first, const matrix& second) {
  values[0] = first.values[0] * second.values[0] + first.values[1] * second.values[3] + first.values[2] * second.values[6];
  values[3] = first.values[3] * second.values[0] + first.values[4] * second.values[3] + first.values[5] * second.values[6];
  values[6] = first.values[6] * second.values[0] + first.values[7] * second.values[3] + first.values[8] * second.values[6];
  values[9] = first.values[9] * second.values[0] + first.values[10] * second.values[3] + first.values[11] * second.values[6] + second.values[9];
  values[1] = first.values[0] * second.values[1] + first.values[1] * second.values[4] + first.values[2] * second.values[7];
  values[4] = first.values[3] * second.values[1] + first.values[4] * second.values[4] + first.values[5] * second.values[7];
  values[7] = first.values[6] * second.values[1] + first.values[7] * second.values[4] + first.values[8] * second.values[7];
  values[10] = first.values[9] * second.values[1] + first.values[10] * second.values[4] + first.values[11] * second.values[7] + second.values[10];
  values[2] = first.values[0] * second.values[2] + first.values[1] * second.values[5] + first.values[2] * second.values[8];
  values[5] = first.values[3] * second.values[2] + first.values[4] * second.values[5] + first.values[5] * second.values[8];
  values[8] = first.values[6] * second.values[2] + first.values[7] * second.values[5] + first.values[8] * second.values[8];
  values[11] = first.values[9] * second.values[2] + first.values[10] * second.values[5] + first.values[11] * second.values[8] + second.values[11];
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
  this->values[9] = position[0];
  this->values[10] = position[1];
  this->values[11] = position[2];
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

  RotationQuaternion result;
  result.w = firstWeight * first.w + secondWeight * end.w;
  result.x = firstWeight * first.x + secondWeight * end.x;
  result.y = firstWeight * first.y + secondWeight * end.y;
  result.z = firstWeight * first.z + secondWeight * end.z;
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

  result.values[0] = 1.0f - 2.0f * (yy + zz);
  result.values[1] = 2.0f * (xy - wz);
  result.values[2] = 2.0f * (xz + wy);

  result.values[3] = 2.0f * (xy + wz);
  result.values[4] = 1.0f - 2.0f * (xx + zz);
  result.values[5] = 2.0f * (yz - wx);

  result.values[6] = 2.0f * (xz - wy);
  result.values[7] = 2.0f * (yz + wx);
  result.values[8] = 1.0f - 2.0f * (xx + yy);

  result.values[9] = result.values[10] = result.values[11] = 0.0f;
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
  m[0][0] = right.x;
  m[1][0] = right.y;
  m[2][0] = right.z;
  m[0][1] = up.x;
  m[1][1] = up.y;
  m[2][1] = up.z;
  m[0][2] = viewDir.x;
  m[1][2] = viewDir.y;
  m[2][2] = viewDir.z;
  m[3][0] = DotProduct(right, from);
  m[3][1] = DotProduct(up, from);
  m[3][2] = DotProduct(viewDir, from);

  m[3][0] = -m[3][0];
  m[3][1] = -m[3][1];
  m[3][2] = -m[3][2];
}

// OFFSET: 0x00555830
// FUNCTION: fn_51457
void matrix::PrependScale(float x, float y, float z) {
  matrix scale;
  scale.SetScale(x, y, z);
  Prepend(this->values, scale);
}

// OFFSET: 0x00555AF0
// FUNCTION: fn_51460
void matrix::PrependTranslate(const float* position) {
  matrix translation;
  translation.MakeTranslate(position[0], position[1], position[2]);
  Prepend(this->values, translation);
}

// OFFSET: 0x00554900
// FUNCTION: fn_51451
void vector3d::SetThirdColumn(const matrix& source) {
  this->x = source.values[2];
  this->y = source.values[5];
  this->z = source.values[8];
}

// OFFSET: 0x005556D0
// FUNCTION: fn_51456
void matrix::MakeNormalized(const matrix& source) {
  const float firstScale = SquareRoot(source.values[0] * source.values[0] + source.values[1] * source.values[1] + source.values[2] * source.values[2]);
  const float secondScale = SquareRoot(source.values[3] * source.values[3] + source.values[4] * source.values[4] + source.values[5] * source.values[5]);
  const float thirdScale = SquareRoot(source.values[6] * source.values[6] + source.values[7] * source.values[7] + source.values[8] * source.values[8]);

  values[0] = source.values[0] / firstScale;
  values[1] = source.values[1] / secondScale;
  values[2] = source.values[2] / thirdScale;
  values[3] = source.values[3] / firstScale;
  values[4] = source.values[4] / secondScale;
  values[5] = source.values[5] / thirdScale;
  values[6] = source.values[6] / firstScale;
  values[7] = source.values[7] / secondScale;
  values[8] = source.values[8] / thirdScale;
  values[9] = source.values[9] / firstScale;
  values[10] = source.values[10] / secondScale;
  values[11] = source.values[11] / thirdScale;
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
  vector3d offset{point.x - ray.origin.x, point.y - ray.origin.y, point.z - ray.origin.z};
  const float along = DotProduct(ray.direction, offset);
  offset.x -= ray.direction.x * along;
  offset.y -= ray.direction.y * along;
  offset.z -= ray.direction.z * along;
  return DotProduct(offset, offset);
}

// OFFSET: 0x00556A10
// FUNCTION: fn_51473
void matrix::MakeWorld(const vector3d& from, const vector3d& viewDir, const vector3d& up, const vector3d& right) {
  m[0][0] = right.x;
  m[0][1] = right.y;
  m[0][2] = right.z;
  m[1][0] = up.x;
  m[1][1] = up.y;
  m[1][2] = up.z;
  m[2][0] = viewDir.x;
  m[2][1] = viewDir.y;
  m[2][2] = viewDir.z;
  m[3][0] = from.x;
  m[3][1] = from.y;
  m[3][2] = from.z;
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

  m[0][0] = right.x;
  m[1][0] = right.y;
  m[2][0] = right.z;
  m[0][1] = up.x;
  m[1][1] = up.y;
  m[2][1] = up.z;
  m[0][2] = viewDir.x;
  m[1][2] = viewDir.y;
  m[2][2] = viewDir.z;
  m[3][0] = 0.0f;
  m[3][1] = 0.0f;
  m[3][2] = 0.0f;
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

  m[0][0] = right.x;
  m[0][1] = right.y;
  m[0][2] = right.z;
  m[1][0] = direction.x;
  m[1][1] = direction.y;
  m[1][2] = direction.z;
  m[2][0] = viewDir.x;
  m[2][1] = viewDir.y;
  m[2][2] = viewDir.z;
  m[3][0] = 0.0f;
  m[3][1] = 0.0f;
  m[3][2] = 0.0f;
}
