#include "Render/Projection/ScreenGeometry.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Utility/Math/AffineMatrix.h"

#include <cmath>

// INLINED
static void SetScreenQuadVertex(RenderVertex& vertex, float x, float y, std::uint32_t color, float u, float v) {
  vertex.x = x;
  vertex.y = y;
  vertex.z = 0.8f;
  vertex.rhw = 1.0f;
  vertex.diffuse = color;
  vertex.u = u;
  vertex.v = v;
}

// OFFSET: 0x0054DB40
// FUNCTION: fn_01944
static __declspec(noinline) void DrawLineQuad(ScreenPoint p0, ScreenPoint p1, ScreenPoint p2, ScreenPoint p3, CTexture* texture, std::uint32_t color) {
  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  RenderVertex* vertices = primitive->vertices;
  SetScreenQuadVertex(vertices[0], p0.x, p0.y, color, 0.0f, 0.0f);
  SetScreenQuadVertex(vertices[1], p1.x, p1.y, color, 1.0f, 0.0f);
  SetScreenQuadVertex(vertices[2], p2.x, p2.y, color, 0.0f, 1.0f);
  SetScreenQuadVertex(vertices[3], p3.x, p3.y, color, 1.0f, 1.0f);
  primitive->texture = texture;
  primitive->sourceBlend = 2;
  primitive->destinationBlend = 4;
  g_renderer->Submit(primitive, 513);
}

// INLINED
static float PerpendicularAngle(ScreenPoint direction) {
  float angle = static_cast<float>(std::acos(static_cast<double>(direction.x)));
  if (direction.y < 0.0f) {
    angle = 6.283184f - angle;
  }
  return angle + 1.570796f;
}

// OFFSET: 0x0054E2B0
// FUNCTION: fn_01951
void DrawScreenLine(ScreenPoint start, ScreenPoint end, int thickness, CTexture* texture, std::uint32_t color) {
  if (0.0f == PointDistance(start, end)) {
    return;
  }

  ScreenPoint direction = {end.x - start.x, end.y - start.y};
  NormalizePoint(direction);
  const float angle = PerpendicularAngle(direction);
  const float width = static_cast<float>(thickness);
  const float offsetY = ClientSin(angle) * width;
  const float offsetX = ClientCos(angle) * width;
  const ScreenPoint p0 = {start.x - offsetX, start.y - offsetY};
  const ScreenPoint p1 = {start.x + offsetX, start.y + offsetY};
  const ScreenPoint p2 = {end.x - offsetX, end.y - offsetY};
  const ScreenPoint p3 = {end.x + offsetX, end.y + offsetY};
  DrawLineQuad(p0, p1, p2, p3, texture, color);
}

// OFFSET: 0x0054E6D0
// FUNCTION: fn_45915
void DrawDashedScreenLine(
  ScreenPoint start, ScreenPoint end, int dashLength, int thickness, CTexture* texture, std::uint32_t color
) {
  const float length = PointDistance(start, end);
  if (0.0f == length) {
    return;
  }

  float dx = end.x - start.x;
  float dy = end.y - start.y;
  const float inverse = 1.0f / SquareRoot(dx * dx + dy * dy);
  dx = inverse * dx;
  dy = inverse * dy;
  const float angle = PerpendicularAngle(ScreenPoint(dx, dy));
  const float width = static_cast<float>(thickness);
  ScreenPoint side(ClientCos(angle) * width, ClientSin(angle) * width);
  const float dash = static_cast<float>(dashLength);
  float currentX = start.x;
  float currentY = start.y;
  const ScreenPoint dashStep = {dash * dx, dash * dy};
  float nextY = dashStep.y + currentY;
  float nextX = dashStep.x + currentX;
  const float distX = nextX - start.x;
  const float distY = nextY - start.y;
  float distance = SquareRoot(distX * distX + distY * distY);
  if (!(length > distance)) {
    return;
  }

  const ScreenPoint halfDash = {dashStep.x * g_depthAverageHalf, dashStep.y * g_depthAverageHalf};
  ScreenPoint p0;
  ScreenPoint p1;
  ScreenPoint p2;
  ScreenPoint p3;
  do {
    p0 = {currentX, currentY};
    p1 = {currentX + side.x, currentY + side.y};
    p2 = {nextX, nextY};
    p3 = {nextX + side.x, nextY + side.y};
    DrawLineQuad(p0, p1, p2, p3, texture, color);
    currentX = halfDash.x + nextX;
    currentY = halfDash.y + nextY;
    nextX = dashStep.x + currentX;
    nextY = dashStep.y + currentY;
    const float distX = nextX - start.x;
    const float distY = nextY - start.y;
    distance = SquareRoot(distX * distX + distY * distY);
  } while (length > distance);
}

// OFFSET: 0x00915F60
// FUNCTION: fn_12581
__declspec(noinline) void DrawScreenQuad(ScreenPoint p0, ScreenPoint p1, ScreenPoint p2, ScreenPoint p3, CTexture* texture, std::uint32_t color) {
  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  RenderVertex* vertices = primitive->vertices;
  SetScreenQuadVertex(vertices[0], p0.x, p0.y, color, 0.0f, 0.0f);
  SetScreenQuadVertex(vertices[1], p1.x, p1.y, color, 1.0f, 0.0f);
  SetScreenQuadVertex(vertices[2], p2.x, p2.y, color, 0.0f, 1.0f);
  SetScreenQuadVertex(vertices[3], p3.x, p3.y, color, 1.0f, 1.0f);
  primitive->texture = texture;
  primitive->sourceBlend = 2;
  primitive->destinationBlend = 4;
  g_renderer->Submit(primitive, 513);
}
