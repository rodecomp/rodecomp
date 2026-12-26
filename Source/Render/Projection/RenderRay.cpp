#include "Render/Projection/RenderProjection.h"
#include "Render/Renderer.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/RayTriangle.h"
#include "Utility/Math/Vector3d.h"

// OFFSET: 0x0055A090
// FUNCTION: fn_02076
void CRenderer::Ray(int x, int y, const float* origin, const float* invViewMatrix, float* output) const {
  ray3d& ray = *reinterpret_cast<ray3d*>(output);
  matrix inverseView = *reinterpret_cast<const matrix*>(invViewMatrix);
  vector3d viewDirection;
  const float horizontal = static_cast<float>(x) / static_cast<float>(this->viewport.centerX);
  const float vertical = static_cast<float>(y) / static_cast<float>(this->viewport.centerY);
  const float centeredHorizontal = horizontal - 1.0f;
  const float centeredVertical = 1.0f - vertical;
  ray.origin = *reinterpret_cast<const vector3d*>(origin);
  inverseView.m[3][0] = 0.0f;
  inverseView.m[3][1] = 0.0f;
  inverseView.m[3][2] = 0.0f;
  viewDirection.Set(
    centeredHorizontal * this->viewport.centerX / this->viewport.scaleX, -centeredVertical * this->viewport.centerY / this->viewport.scaleY, 1.0f
  );
  ray.direction.MatrixMult(viewDirection, inverseView);
  ray.direction.Normalize();
}
