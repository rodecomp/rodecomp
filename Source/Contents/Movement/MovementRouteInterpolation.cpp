#include "Contents/Movement/MovementRouteInterpolation.h"

// OFFSET: 0x00AD92C0
// FUNCTION: fn_17876
int MovementRouteInterpolation::Sample(std::uint32_t tick, float* x, float* y, int* metadata) {
  if (this->points.empty()) {
    return -1;
  }
  if (this->points[0].tick > tick) {
    *x = static_cast<float>(this->points[0].x);
    *y = static_cast<float>(this->points[0].y);
    *metadata = this->points[1].metadata;
    return 0;
  }

  std::uint32_t index;
  for (index = this->segment; index < this->points.size() - 1; ++index) {
    if (this->points[index].tick <= tick && tick < this->points[index + 1].tick) {
      const int elapsed = tick - this->points[index].tick;
      float deltaX;
      float deltaY;
      if (index == 0) {
        deltaX = this->points[1].x - this->startX;
        deltaY = this->points[1].y - this->startY;
      } else {
        deltaX = static_cast<float>(this->points[index + 1].x - this->points[index].x);
        deltaY = static_cast<float>(this->points[index + 1].y - this->points[index].y);
      }

      const float moveX = deltaX * static_cast<float>(elapsed) / static_cast<float>(this->points[index + 1].tick - this->points[index].tick);
      if (index == 0) {
        *x = this->startX + moveX;
      } else {
        *x = this->points[index].x + moveX;
      }

      const float moveY = deltaY * static_cast<float>(elapsed) / static_cast<float>(this->points[index + 1].tick - this->points[index].tick);
      if (index == 0) {
        *y = this->startY + moveY;
      } else {
        *y = this->points[index].y + moveY;
      }

      if (tick < this->points[index].tick + (this->points[index + 1].tick - this->points[index].tick) / 2) {
        *metadata = this->points[index].metadata;
      } else {
        *metadata = this->points[index + 1].metadata;
      }
      this->segment = index;
      return static_cast<int>(index);
    }
  }

  *metadata = this->points[index].metadata;
  *x = static_cast<float>(this->points[index].x);
  *y = static_cast<float>(this->points[index].y);
  return -1;
}

// OFFSET: 0x00AD9500
// FUNCTION: fn_17877
std::uint32_t MovementRouteInterpolation::Segment() const {
  return this->segment;
}

// OFFSET: 0x00AD9510
// FUNCTION: fn_45898
float MovementRouteInterpolation::StartX() const {
  return this->startX;
}

// OFFSET: 0x00AD9520
// FUNCTION: fn_45899
float MovementRouteInterpolation::StartY() const {
  return this->startY;
}

// OFFSET: 0x00AD9900
// FUNCTION: fn_17886
void MovementRouteInterpolation::Clear() {
  if (!this->points.empty()) {
    this->points.clear();
  }
}

// OFFSET: 0x00AD9910
// FUNCTION: fn_17887
void MovementRouteInterpolation::ResetSegment() {
  this->segment = 0;
}

// OFFSET: 0x00AD9930
// FUNCTION: fn_45900
void MovementRouteInterpolation::SetSegment(std::uint32_t segment) {
  this->segment = segment;
}

// OFFSET: 0x00AD9940
// FUNCTION: fn_45901
void MovementRouteInterpolation::SetStartX(float startX) {
  this->startX = startX;
}

// OFFSET: 0x00AD9960
// FUNCTION: fn_45902
void MovementRouteInterpolation::SetStartY(float startY) {
  this->startY = startY;
}
