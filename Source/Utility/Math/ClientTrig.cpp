#include "Utility/Math/AffineMatrix.h"

#include <cmath>

// OFFSET: 0x00556E50
// FUNCTION: fn_02039
__declspec(noinline) float ClientSin(volatile float angle) {
  angle = sinf(angle);
  return angle;
}

// OFFSET: 0x00556E40
// FUNCTION: fn_02038
__declspec(noinline) float ClientCos(volatile float angle) {
  angle = cosf(angle);
  return angle;
}

// OFFSET: 0x00556E60
// FUNCTION: fn_02040
float SquareRoot(volatile float value) {
  value = sqrtf(value);
  return value;
}
