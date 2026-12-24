#include "Render/Projection/RenderProjection.h"
#include "Render/Renderer.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/Vector3d.h"

#include <cstring>

// OFFSET: 0x0055A090
// FUNCTION: fn_02076
void CRenderer::Ray(int x, int y, const float* origin, const float* invViewMatrix, float* output) const {
  matrix inverseView;
  std::memcpy(&inverseView, invViewMatrix, sizeof(inverseView));
  const float horizontal = static_cast<float>(x) / static_cast<float>(this->viewport.centerX);
  const float vertical = static_cast<float>(y) / static_cast<float>(this->viewport.centerY);
  const float centeredHorizontal = horizontal - 1.0f;
  const float centeredVertical = 1.0f - vertical;
  output[0] = origin[0];
  output[1] = origin[1];
  output[2] = origin[2];
  inverseView.v41 = 0.0f;
  inverseView.v42 = 0.0f;
  inverseView.v43 = 0.0f;
  vector3d viewDirection;
  viewDirection.x = centeredHorizontal * static_cast<float>(this->viewport.centerX) / this->viewport.scaleX;
  viewDirection.y = -centeredVertical * static_cast<float>(this->viewport.centerY) / this->viewport.scaleY;
  viewDirection.z = 1.0f;
  float directionX = viewDirection.y * inverseView.v21;
  directionX += viewDirection.x * inverseView.v11;
  directionX += inverseView.v31;
  directionX += inverseView.v41;
  output[3] = directionX;
  const float directionY = ((viewDirection.x * inverseView.v12 + viewDirection.y * inverseView.v22) + inverseView.v32) + inverseView.v42;
  output[4] = directionY;
  float directionZ = inverseView.v23 * viewDirection.y;
  directionZ += viewDirection.x * inverseView.v13;
  directionZ += inverseView.v33;
  directionZ += inverseView.v43;
  output[5] = directionZ;
  float lengthSquared = output[4] * output[4];
  lengthSquared += output[3] * output[3];
  lengthSquared += output[5] * output[5];
  const float inverseLength = 1.0f / SquareRoot(lengthSquared);
  output[3] *= inverseLength;
  output[4] *= inverseLength;
  output[5] *= inverseLength;
}
