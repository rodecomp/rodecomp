#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Projection/RenderProjection.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Textures/Texture.h"
#include "Resource/ResourceMgr.h"
#include "UI/Window/UIWindow.h"
#include "Utility/Math/AffineMatrix.h"

// INLINED
static void PushOverlay(std::vector<RenderPrimitive*>& overlays, RenderPrimitive* primitive)
{
  overlays.push_back(primitive);
}

// OFFSET: 0x00A7A0C0
// FUNCTION: fn_16922
void UIWindow::AddSpriteCellOverlay(
  int x, int y, int, int, const SpriteRleImage* image, const SpriteFrameCell* cell, float scale, float angle, std::uint32_t color,
  const std::uint32_t* palette, float extentScale
) {
  x += this->geometry.x;
  y += this->geometry.y;

  SpriteAtlasRecord record{};
  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();

  const int cellX = cell->x;
  const int cellY = cell->y;
  record.u0 = record.v0 = 0.0f;
  float left = static_cast<float>(cellX) * scale * cell->scaleX;
  float right = static_cast<float>((static_cast<std::int16_t>(image->doubleWidth) + 1) * image->width + (cellX - 1)) * scale * cell->scaleX * extentScale;
  float top = static_cast<float>(cellY) * scale * cell->scaleY;
  float bottom = static_cast<float>((static_cast<std::int16_t>(image->doubleHeight) + 1) * image->height - 1 + cellY) * scale * cell->scaleY * extentScale;
  CTexture* texture;
  if (cell->imageType == 0) {
    texture = g_renderer->atlas.Find(image, palette, record);
    if (!texture) {
      texture = g_renderer->atlas.Insert(image, palette, record);
    }
  } else {
    texture = static_cast<CTexture*>(const_cast<void*>(image->surface));
    record.u1 = static_cast<float>(image->width) / static_cast<float>(texture->TextureWidth());
    record.v1 = static_cast<float>(image->height) / static_cast<float>(texture->TextureHeight());
  }
  primitive->texture = texture;

  RenderVertex* vertices = primitive->quad;
  if (angle != 0.0f) {
    const float cosine = ClientCosine(static_cast<int>(angle));
    const float sine = ClientSine(static_cast<int>(angle));
    const float upper = static_cast<float>(cell->y) * scale + static_cast<float>(y);
    const float lower = static_cast<float>((static_cast<std::int16_t>(image->doubleHeight) + 1) * image->height + cell->y) * scale + static_cast<float>(y) + 1.0f;
    float startX;
    float endX;
    if (cell->mirrored & 1) {
      startX = static_cast<float>((static_cast<std::int16_t>(image->doubleWidth) + 1) * image->width + cell->x) * scale + static_cast<float>(x);
      endX = static_cast<float>(cell->x) * scale + static_cast<float>(x) + 1.0f;
    } else {
      startX = static_cast<float>(cell->x) * scale + static_cast<float>(x);
      endX = static_cast<float>((static_cast<std::int16_t>(image->doubleWidth) + 1) * image->width + cell->x) * scale + static_cast<float>(x) + 1.0f;
    }
    const float halfWidth = (endX - startX) * 0.5f;
    const float halfHeight = (lower - upper) * 0.5f;
    const float centerX = startX + halfWidth;
    const float centerY = halfHeight + upper;
    const float x1cos = -halfWidth * cosine;
    const float y1sin = -halfHeight * sine;
    const float x2sin = halfWidth * sine;
    const float x2cos = halfWidth * cosine;
    const float y1cos = -halfHeight * cosine;
    const float y2cos = halfHeight * cosine;
    const float y2sin = halfHeight * sine;
    vertices[0].x = centerX + (x1cos - y1sin) + 0.5f;
    vertices[0].y = centerY + (y1cos - x2sin) + 0.5f;
    vertices[1].x = centerX + (x2cos - y1sin) + 0.5f;
    vertices[1].y = centerY + (x2sin - y2cos) + 0.5f;
    vertices[2].x = centerX + (x1cos - y2sin) + 0.5f;
    vertices[2].y = centerY + (y2cos - x2sin) + 0.5f;
    vertices[3].x = centerX + (x2cos - y2sin) + 0.5f;
    vertices[3].y = centerY + (y2cos + x2sin) + 0.5f;
  } else {
    float first;
    float second;
    if (!(cell->mirrored & 1)) {
      first = left;
      second = right;
    } else {
      first = right;
      second = left;
    }
    vertices[0].x = first + static_cast<float>(x) + 0.5f;
    vertices[0].y = static_cast<float>(y) + top + 0.5f;
    vertices[1].x = second + static_cast<float>(x) + 0.5f;
    vertices[1].y = static_cast<float>(y) + top + 0.5f;
    vertices[2].x = first + static_cast<float>(x) + 0.5f;
    vertices[2].y = static_cast<float>(y) + bottom + 0.5f;
    vertices[3].x = second + static_cast<float>(x) + 0.5f;
    vertices[3].y = static_cast<float>(y) + bottom + 0.5f;
  }

  vertices[0].z = 0.000001f;
  vertices[0].rhw = 0.999999f;
  vertices[0].u = record.u0;
  vertices[0].v = record.v0;
  vertices[0].diffuse = color;
  vertices[1].z = 0.000001f;
  vertices[1].rhw = 0.999999f;
  vertices[1].u = record.u1;
  vertices[1].v = record.v0;
  vertices[1].diffuse = color;
  vertices[2].z = 0.000001f;
  vertices[2].rhw = 0.999999f;
  vertices[2].u = record.u0;
  vertices[2].v = record.v1;
  vertices[2].diffuse = color;
  vertices[3].z = 0.000001f;
  vertices[3].rhw = 0.999999f;
  vertices[3].u = record.u1;
  vertices[3].v = record.v1;
  vertices[3].diffuse = color;

  auto push = [this](RenderPrimitive* overlay) { this->m_overlayPrimitives.emplace_back(overlay); };
  push(primitive);
}

// OFFSET: 0x00A7A5C0
// FUNCTION: fn_16923
void UIWindow::AddRotatedSpriteCellOverlay(
  int x, int y, int width, int height, const SpriteRleImage* image, const SpriteFrameCell* cell, const std::uint32_t* palette
) {
  if (!width || !height || !image || !cell || !palette) {
    return;
  }

  int screenX = x;
  int screenY = y;
  for (const UIWindow* window = this; window; window = window->parent) {
    screenX += window->geometry.x;
    screenY += window->geometry.y;
  }

  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  SpriteAtlasRecord record{};

  CTexture* texture = static_cast<CTexture*>(const_cast<void*>(image->surface));
  if (!texture) {
    texture = g_renderer->atlas.Find(image, palette, record);
    if (!texture) {
      texture = g_renderer->atlas.Insert(image, palette, record);
    }
  } else {
    record.u0 = 0.0f;
    record.v0 = 0.0f;
    record.u1 = static_cast<float>(texture->ImageWidth()) / static_cast<float>(texture->TextureWidth());
    record.v1 = static_cast<float>(texture->ImageHeight()) / static_cast<float>(texture->TextureHeight());
  }
  primitive->texture = texture;

  const int left = static_cast<int>(cell->x * static_cast<double>(cell->scaleX) + 1.0);
  const int right = static_cast<int>(((static_cast<std::int16_t>(image->doubleWidth) + 1) * image->width + cell->x) * static_cast<double>(cell->scaleX));
  const int top = static_cast<int>(cell->y * static_cast<double>(cell->scaleY));
  const int startX = !(cell->mirrored & 1) ? left : right;
  const int endX = !(cell->mirrored & 1) ? right : left;
  const float halfWidth = static_cast<float>(endX - startX) * 0.5f;
  const int bottom =
    static_cast<int>(((static_cast<std::int16_t>(image->doubleHeight) + 1) * image->height + cell->y) * static_cast<double>(cell->scaleY) + 1.0);
  const float halfHeight = static_cast<float>(bottom - top) * 0.5f;

  constexpr unsigned int quadVertexCount = 4;
  const float corners[quadVertexCount][2] = {
    {-halfWidth, -halfHeight},
    {halfWidth, -halfHeight},
    {-halfWidth, halfHeight},
    {halfWidth, halfHeight},
  };
  const float centerX = static_cast<float>(screenX + startX) + halfWidth;
  const float centerY = static_cast<float>(screenY + top) + halfHeight;
  const float angle = static_cast<float>(cell->rotation) / 180.0f * 3.141592f;

  const SpriteCellColor& rgba = cell->colorChannels;
  RenderVertex* vertices = primitive->quad;
  for (unsigned int i = 0; i < quadVertexCount; ++i) {
    vertices[i].x = ClientCos(angle) * corners[i][0] - ClientSin(angle) * corners[i][1] + centerX + 0.5f;
    vertices[i].y = ClientCos(angle) * corners[i][1] + ClientSin(angle) * corners[i][0] + centerY + 0.5f;
    vertices[i].z = 0.000001f;
    vertices[i].rhw = 0.999999f;
    vertices[i].diffuse = (((((rgba.alpha << 8) | rgba.red) << 8) | rgba.green) << 8) | rgba.blue;
  }
  vertices[0].u = record.u0;
  vertices[0].v = record.v0;
  vertices[1].u = record.u1;
  vertices[1].v = record.v0;
  vertices[2].u = record.u0;
  vertices[2].v = record.v1;
  vertices[3].u = record.u1;
  vertices[3].v = record.v1;

  for (UIWindow* window = this->parent; window; window = window->parent) {
    if (!window->parent) {
      RenderPrimitive* const overlay = primitive;
      window->m_overlayPrimitives.push_back(overlay);
    }
  }
}
