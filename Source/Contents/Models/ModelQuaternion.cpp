#include "Contents/Models/ModelAnimation.h"

#include <bit>
#include <cmath>

// OFFSET: 0x00554CD0
// FUNCTION: fn_02030
// OFFSET: 0x00554B90
// FUNCTION: fn_02029
void matrix::MakeRotation(const ModelRotationKey& key) {
  const float x2 = key.x + key.x;
  const float y2 = key.y + key.y;
  const float z2 = key.z + key.z;
  const float wx = key.w * x2;
  const float wy = key.w * y2;
  const float wz = key.w * z2;
  const float xx = key.x * x2;
  const float xy = key.x * y2;
  const float xz = key.x * z2;
  const float yy = key.y * y2;
  const float yz = key.y * z2;
  const float zz = key.z * z2;

  this->values[0] = 1.0f - (yy + zz);
  this->values[1] = xy + wz;
  this->values[2] = xz - wy;
  this->values[3] = xy - wz;
  this->values[4] = 1.0f - (xx + zz);
  this->values[5] = yz + wx;
  this->values[6] = xz + wy;
  this->values[7] = yz - wx;
  this->values[8] = 1.0f - (xx + yy);
  this->values[9] = 0.0f;
  this->values[10] = 0.0f;
  this->values[11] = 0.0f;
}

// OFFSET: 0x00541B30
// FUNCTION: fn_01736
void ModelRotationKey::Interpolate(float amount, const ModelRotationKey& first, const ModelRotationKey& second, int spins) {
  float dotProduct = first.y * second.y;
  dotProduct += first.x * second.x;
  dotProduct += first.z * second.z;
  dotProduct += first.w * second.w;
  bool flip = false;
  if (dotProduct < 0.0f) {
    dotProduct = -dotProduct;
    flip = true;
  }
  constexpr float epsilon = 0.000001f;
  float firstWeight;
  float secondWeight;

  if (epsilon > 1.0 - static_cast<double>(dotProduct)) {
    secondWeight = amount;
    firstWeight = static_cast<float>(1.0 - static_cast<double>(amount));
  } else {
    const float angle = static_cast<float>(std::acos(static_cast<double>(dotProduct)));
    const float denominator = ClientSin(angle);
    const float phase = (static_cast<float>(spins) * 3.141592f + angle) * amount;

    firstWeight = ClientSin(angle - phase) / denominator;
    secondWeight = ClientSin(phase) / denominator;
  }

  if (flip) {
    secondWeight = -secondWeight;
  }

  this->x = first.x * firstWeight + second.x * secondWeight;
  this->y = secondWeight * second.y + firstWeight * first.y;
  this->z = firstWeight * first.z + secondWeight * second.z;
  this->w = firstWeight * first.w + secondWeight * second.w;
}

// OFFSET: 0x00541CD0
// FUNCTION: fn_51916
void ModelScaleKey::Interpolate(float amount, const ModelScaleKey& first, const ModelScaleKey& second, int spins) {
  this->scaleX = static_cast<float>(1.0 - amount) * first.scaleX + amount * second.scaleX;
  this->scaleY = static_cast<float>(1.0 - amount) * first.scaleY + amount * second.scaleY;
  this->scaleZ = static_cast<float>(1.0 - amount) * first.scaleZ + amount * second.scaleZ;

  float magnitude = first.y * second.y;
  magnitude += first.x * second.x;
  magnitude += first.z * second.z;
  magnitude += first.w * second.w;
  bool flip = false;
  if (magnitude < 0.0f) {
    magnitude = -magnitude;
    flip = true;
  }
  constexpr float epsilon = 0.000001f;
  float firstWeight;
  float secondWeight;

  if (epsilon > 1.0 - static_cast<double>(magnitude)) {
    secondWeight = amount;
    firstWeight = static_cast<float>(1.0 - static_cast<double>(amount));
  } else {
    const float angle = static_cast<float>(std::acos(static_cast<double>(magnitude)));
    const float denominator = ClientSin(angle);
    constexpr float pi = 3.141592f;
    const float phase = (static_cast<float>(spins) * pi + angle) * amount;

    firstWeight = ClientSin(angle - phase) / denominator;
    secondWeight = ClientSin(phase) / denominator;
  }

  if (flip) {
    secondWeight = -secondWeight;
  }

  this->x = first.x * firstWeight + second.x * secondWeight;
  this->y = secondWeight * second.y + firstWeight * first.y;
  this->z = firstWeight * first.z + secondWeight * second.z;
  this->w = firstWeight * first.w + secondWeight * second.w;
}
