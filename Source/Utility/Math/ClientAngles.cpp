#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ClientAngles.h"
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
const float g_identityMatrix[12] = {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0};

namespace {
  // INLINED
  __forceinline void Rotate(float* values, const matrix& transform) {
    const float* rotation = transform.values;
    float x[4];
    float y[4];
    float z[4];
    for (unsigned row = 0; row < 4; ++row) {
      x[row] = values[row * 3];
      y[row] = values[row * 3 + 1];
      z[row] = values[row * 3 + 2];
    }

    for (unsigned row = 0; row < 4; ++row) {
      values[row * 3] = (x[row] * rotation[0] + y[row] * rotation[3]) + z[row] * rotation[6];
      values[row * 3 + 1] = (x[row] * rotation[1] + y[row] * rotation[4]) + z[row] * rotation[7];
      values[row * 3 + 2] = (x[row] * rotation[2] + y[row] * rotation[5]) + z[row] * rotation[8];
    }

    values[9] += rotation[9];
    values[10] += rotation[10];
    values[11] += rotation[11];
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
  matrix rotation;
  rotation.MakeYRotation(radians);
  Rotate(this->values, rotation);
}

// OFFSET: 0x00553570
// FUNCTION: fn_02018
void matrix::AppendZRotation(float radians) {
  matrix rotation;
  rotation.MakeZRotation(radians);
  Rotate(this->values, rotation);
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

// OFFSET: 0x005529C0
// FUNCTION: fn_02014
void matrix::AppendScale(float x, float y, float z) {
  matrix scale;
  scale.SetScale(x, y, z);
  float* v = this->values;
  const float* r = scale.values;
  float ax[4], ay[4], az[4];
  for (unsigned row = 0; row < 4; ++row) {
    ax[row] = v[row * 3];
    ay[row] = v[row * 3 + 1];
    az[row] = v[row * 3 + 2];
  }
  for (unsigned row = 0; row < 4; ++row) {
    v[row * 3 + 0] = (az[row] * r[6] + ax[row] * r[0]) + ay[row] * r[3];
    v[row * 3 + 1] = (az[row] * r[7] + ax[row] * r[1]) + ay[row] * r[4];
    v[row * 3 + 2] = (az[row] * r[8] + ax[row] * r[2]) + ay[row] * r[5];
  }
  v[9] += r[9];
  v[10] += r[10];
  v[11] += r[11];
}

// OFFSET: 0x00552CA0
// FUNCTION: fn_02015
void matrix::AppendTranslate(const float* position) {
  matrix translation;
  translation.MakeTranslate(position[0], position[1], position[2]);
  Rotate(this->values, translation);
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
  const float determinant = ((source.values[4] * source.values[8] - source.values[5] * source.values[7]) * source.values[0] - (source.values[3] * source.values[8] - source.values[6] * source.values[5]) * source.values[1]) + (source.values[3] * source.values[7] - source.values[6] * source.values[4]) * source.values[2];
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
  if (std::fabs(this->values[0] - 1.0f) > tolerance || std::fabs(this->values[4] - 1.0f) > tolerance ||
      std::fabs(this->values[8] - 1.0f) > tolerance || std::fabs(this->values[1]) > tolerance ||
      std::fabs(this->values[2]) > tolerance || std::fabs(this->values[3]) > tolerance ||
      std::fabs(this->values[5]) > tolerance || std::fabs(this->values[6]) > tolerance ||
      std::fabs(this->values[7]) > tolerance || std::fabs(this->values[9]) > tolerance ||
      std::fabs(this->values[10]) > tolerance || std::fabs(this->values[11]) > tolerance) {
    return 0;
  }
  return 1;
}

// OFFSET: 0x00554E10
// FUNCTION: fn_45850
void matrix::MakeTransform(const float* position, const float* rotaxis, float rotangle) {
  const float omega = rotangle * g_depthAverageHalf;
  const float s = ClientSin(omega);
  const float qx = rotaxis[0] * s;
  const float qy = rotaxis[1] * s;
  const float qz = rotaxis[2] * s;
  const float qw = ClientCos(omega);

  const float y2 = qy + qy;
  const float x2 = qx + qx;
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

  const float projectionDepthNumerator = g_projectionDepthNumerator;
  this->values[0] = projectionDepthNumerator - (yy + zz);
  this->values[1] = xy + wz;
  this->values[3] = xy - wz;
  this->values[2] = xz - wy;
  this->values[6] = xz + wy;
  this->values[4] = projectionDepthNumerator - (xx + zz);
  this->values[5] = yz + wx;
  this->values[7] = yz - wx;
  this->values[8] = projectionDepthNumerator - (xx + yy);
  this->values[9] = position[0];
  this->values[10] = position[1];
  this->values[11] = position[2];
}

// OFFSET: 0x00554F70
// FUNCTION: fn_02031
void matrix::MakeTransform(const float* rotaxis, float rotangle) {
  const float omega = rotangle * g_depthAverageHalf;
  const float s = ClientSin(omega);
  const float qx = s * rotaxis[0];
  const float qy = s * rotaxis[1];
  const float qz = s * rotaxis[2];
  const float qw = ClientCos(omega);

  const float y2 = qy + qy;
  const float x2 = qx + qx;
  const float z2 = qz + qz;
  const float wx = qw * x2;
  const float wy = qw * y2;
  const float wz = qw * z2;
  const float xx = qx * x2;
  const float xz = qx * z2;
  const float xy = qx * y2;
  const float yy = qy * y2;
  const float yz = qy * z2;
  const float zz = qz * z2;

  this->values[9] = 0.0f;
  this->values[10] = 0.0f;
  this->values[11] = 0.0f;
  const float projectionDepthNumerator = g_projectionDepthNumerator;
  this->values[0] = projectionDepthNumerator - (yy + zz);
  this->values[1] = xy + wz;
  this->values[3] = xy - wz;
  this->values[2] = xz - wy;
  this->values[6] = xz + wy;
  this->values[4] = projectionDepthNumerator - (xx + zz);
  this->values[5] = yz + wx;
  this->values[7] = yz - wx;
  this->values[8] = projectionDepthNumerator - (xx + yy);
}

// OFFSET: 0x005544C0
// FUNCTION: fn_46340
void SlerpQuaternion(RotationQuaternion& result, double amount, const RotationQuaternion& first, const RotationQuaternion& second) {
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

  double firstWeight;
  double secondWeight;
  if (1.0 - dot > 0.00001f) {
    const double angle = std::acos(dot);
    const double sine = ClientSin(static_cast<float>(angle));
    firstWeight = ClientSin(static_cast<float>((1.0 - amount) * angle)) / sine;
    secondWeight = ClientSin(static_cast<float>(amount * angle)) / sine;
  } else {
    firstWeight = 1.0 - amount;
    secondWeight = amount;
  }

  const float secondScale = static_cast<float>(secondWeight);
  const float firstScale = static_cast<float>(firstWeight);
  float start[4];
  float finish[4];
  std::memcpy(start, &first, sizeof(start));
  std::memcpy(finish, &end, sizeof(finish));
  for (int component = 0; component < 4; ++component) {
    start[component] = firstScale * start[component] + secondScale * finish[component];
  }
  std::memcpy(&result, start, sizeof(result));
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
  const float divisor = SquareRoot(largest) * g_effectIconOuterRadius;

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
  result.rotation[3] = w;
  const float divisor = w * g_effectIconRadius;
  result.rotation[0] = (this->values[7] - this->values[5]) / divisor;
  result.rotation[1] = (this->values[2] - this->values[6]) / divisor;
  result.rotation[2] = (this->values[3] - this->values[1]) / divisor;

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
  const float x = quaternion.x;
  const float y = quaternion.y;
  const float xx = x * x;
  const float xy = x * y;
  const float yy = y * y;
  const float z = quaternion.z;
  const float xz = x * z;
  const float zz = z * z;
  const float yz = y * z;
  const float w = quaternion.w;
  const float wx = w * x;
  const float wz = w * z;
  const float wy = w * y;

  const float projectionDepthNumerator = g_projectionDepthNumerator;
  result.values[9] = 0.0f;
  result.values[10] = 0.0f;
  result.values[11] = 0.0f;
  result.values[0] = projectionDepthNumerator - 2.0f * (yy + zz);
  result.values[1] = 2.0f * (xy - wz);
  result.values[3] = 2.0f * (xy + wz);
  result.values[2] = 2.0f * (xz + wy);
  result.values[4] = projectionDepthNumerator - 2.0f * (xx + zz);
  result.values[5] = 2.0f * (yz - wx);
  result.values[7] = 2.0f * (yz + wx);
  result.values[6] = 2.0f * (xz - wy);
  result.values[8] = projectionDepthNumerator - 2.0f * (xx + yy);
}

// OFFSET: 0x005560D0
// FUNCTION: fn_48537
void matrix::MakeInverseScaled(const matrix& source) {
  const float firstScale = g_projectionDepthNumerator / (source.values[0] * source.values[0] + source.values[1] * source.values[1] + source.values[2] * source.values[2]);
  const float secondScale = g_projectionDepthNumerator / (source.values[3] * source.values[3] + source.values[4] * source.values[4] + source.values[5] * source.values[5]);
  const float thirdScale = g_projectionDepthNumerator / (source.values[6] * source.values[6] + source.values[7] * source.values[7] + source.values[8] * source.values[8]);

  const float firstX = source.values[0];
  const float firstY = source.values[1];
  const float firstZ = source.values[2];
  const float secondX = source.values[3];
  const float secondY = source.values[4];
  const float secondZ = source.values[5];
  const float thirdX = source.values[6];
  const float thirdY = source.values[7];
  const float thirdZ = source.values[8];

  values[0] = firstX;
  values[3] = firstY;
  values[6] = firstZ;
  values[1] = secondX;
  values[4] = secondY;
  values[7] = secondZ;
  values[2] = thirdX;
  values[5] = thirdY;
  values[8] = thirdZ;

  values[9] = -(firstX * source.values[9] + firstY * source.values[10] + firstZ * source.values[11]);
  values[10] = -(secondX * source.values[9] + secondY * source.values[10] + secondZ * source.values[11]);
  values[11] = -(thirdX * source.values[9] + thirdY * source.values[10] + thirdZ * source.values[11]);

  values[0] = firstX * firstScale;
  values[3] = firstY * firstScale;
  values[6] = firstZ * firstScale;
  values[1] = secondX * secondScale;
  values[4] = secondY * secondScale;
  values[7] = secondZ * secondScale;
  values[2] = thirdX * thirdScale;
  values[5] = thirdY * thirdScale;
  values[8] = thirdZ * thirdScale;
  values[9] = values[9] * firstScale;
  values[10] = values[10] * secondScale;
  values[11] = values[11] * thirdScale;
}

// OFFSET: 0x00556A70
// FUNCTION: fn_48538
void matrix::MakeView(const vector3d& from, const vector3d& viewDir, const vector3d& up, const vector3d& right) {
  values[0] = right.x;
  values[3] = right.y;
  values[6] = right.z;
  values[1] = up.x;
  values[4] = up.y;
  values[7] = up.z;
  values[2] = viewDir.x;
  values[5] = viewDir.y;
  values[8] = viewDir.z;
  values[9] = -DotProduct(right, from);
  values[10] = -DotProduct(up, from);
  values[11] = -DotProduct(viewDir, from);
}
