#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ClientAngles.h"
#include "Utility/Math/Vector3d.h"

#include <bit>
#include <cmath>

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
