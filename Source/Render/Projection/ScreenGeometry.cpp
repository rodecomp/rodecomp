#include "Render/Projection/ScreenGeometry.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/World/World.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Utility/Math/AffineMatrix.h"

#include <cmath>
#include <vector>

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

// INLINED
static ScreenPoint operator+(const ScreenPoint& a, const ScreenPoint& b) {
  return ScreenPoint(a.x + b.x, a.y + b.y);
}

// INLINED
static ScreenPoint operator*(const ScreenPoint& a, float s) {
  return ScreenPoint(a.x * s, a.y * s);
}

// OFFSET: 0x0054E6D0
// FUNCTION: fn_45915
void DrawDashedScreenLine(
  ScreenPoint start, ScreenPoint end, int dashLength, int thickness, CTexture* texture, std::uint32_t color
) {
  const ScreenPoint delta(end.x - start.x, end.y - start.y);
  const float length = SquareRoot(delta.x * delta.x + delta.y * delta.y);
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
  ScreenPoint current = start;
  const ScreenPoint dashStep = ScreenPoint(dx, dy) * dash;
  ScreenPoint next = current + dashStep;
  float distance = PointDistance(start, next);
  if (!(length > distance)) {
    return;
  }

  const ScreenPoint halfDash = dashStep * g_depthAverageHalf;
  ScreenPoint p0;
  ScreenPoint p1;
  ScreenPoint p2;
  ScreenPoint p3;
  do {
    p0 = {current.x, current.y};
    p1 = p0 + side;
    p2 = next;
    p3 = p2 + side;
    DrawLineQuad(p0, p1, p2, p3, texture, color);
    current.x = halfDash.x + next.x;
    current.y = halfDash.y + next.y;
    next = current + dashStep;
    distance = PointDistance(start, next);
  } while (length > distance);
}

// OFFSET: 0x0054E990
// FUNCTION: fn_51707
void DrawGroundGrid(vector3d center, int width, int height, std::uint32_t color) {
  std::vector<ScreenPoint> points;
  const vector3d origin = center;
  const int left = static_cast<int>(static_cast<float>(width) * 0.5f);
  const int right = (width & 1) + left;
  const int top = static_cast<int>(static_cast<float>(height) * 0.5f);
  const int bottom = (height & 1) + top;

  for (int row = -top; row <= bottom; ++row) {
    for (int column = -left; column <= right; ++column) {
      const float x = static_cast<float>(column * 5) + origin.x;
      const float z = static_cast<float>(row * 5) + origin.z;
      const float y = g_modeMgr.GetGameMode()->scene->terrain->Height(x, z);
      const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
      const vector3d position = {x - 2.5f, y, z - 2.5f};
      float screenX;
      float screenY;
      float reciprocalDepth;
      g_renderer->ProjectViewport(&position.x, view.values, &screenX, &screenY, &reciprocalDepth);
      points.push_back(ScreenPoint(screenX, screenY));
    }
  }

  for (int column = 0; column <= width; ++column) {
    const std::size_t first = column;
    const std::size_t last = column + (width + 1) * height;
    if (first <= points.size() - 1 && last <= points.size() - 1) {
      DrawScreenLine(points[first], points[last], 2, nullptr, color);
    }
  }

  for (int row = 0; row <= height; ++row) {
    const std::size_t first = row * (width + 1);
    const std::size_t last = first + width;
    if (first <= points.size() - 1 && last <= points.size() - 1) {
      DrawScreenLine(points[first], points[last], 2, nullptr, color);
    }
  }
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
