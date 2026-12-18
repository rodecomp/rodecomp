#include "Render/Projection/RenderProjection.h"
#include "Render/Renderer.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/Vector3d.h"

#include <cstring>

// OFFSET: 0x0055A090
// FUNCTION: fn_02076
void CRenderer::Ray(int x, int y, const float* origin, const float* invViewMatrix, float* output) const {
  matrix ivtm;
  std::memcpy(&ivtm, invViewMatrix, sizeof(ivtm));
  const float horizontal = static_cast<float>(x) / static_cast<float>(this->viewport.centerX);
  const float vertical = static_cast<float>(y) / static_cast<float>(this->viewport.centerY);
  const float xv = horizontal - 1.0f;
  const float yv = 1.0f - vertical;
  output[0] = origin[0];
  output[1] = origin[1];
  output[2] = origin[2];
  ivtm.v41 = 0.0f;
  ivtm.v42 = 0.0f;
  ivtm.v43 = 0.0f;
  vector3d dirView;
  dirView.x = xv * static_cast<float>(this->viewport.centerX) / this->viewport.scaleX;
  dirView.y = -yv * static_cast<float>(this->viewport.centerY) / this->viewport.scaleY;
  dirView.z = 1.0f;
  float directionX = dirView.y * ivtm.v21;
  directionX += dirView.x * ivtm.v11;
  directionX += ivtm.v31;
  directionX += ivtm.v41;
  output[3] = directionX;
  const float directionY = ((dirView.x * ivtm.v12 + dirView.y * ivtm.v22) + ivtm.v32) + ivtm.v42;
  output[4] = directionY;
  float directionZ = ivtm.v23 * dirView.y;
  directionZ += dirView.x * ivtm.v13;
  directionZ += ivtm.v33;
  directionZ += ivtm.v43;
  output[5] = directionZ;
  float lengthSquared = output[4] * output[4];
  lengthSquared += output[3] * output[3];
  lengthSquared += output[5] * output[5];
  const float inverseLength = 1.0f / SquareRoot(lengthSquared);
  output[3] *= inverseLength;
  output[4] *= inverseLength;
  output[5] *= inverseLength;
}
