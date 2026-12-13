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
  const SpriteRleImage* rle = image;
  const SpriteFrameCell* frame = cell;

  const int cellX = frame->x;
  const int cellY = frame->y;
  record.u0 = record.v0 = 0.0f;
  float left = static_cast<float>(cellX) * scale * frame->scaleX;
  float right = static_cast<float>((static_cast<std::int16_t>(rle->doubleWidth) + 1) * rle->width + (cellX - 1)) * scale * frame->scaleX * extentScale;
  float bottom = static_cast<float>((static_cast<std::int16_t>(rle->doubleHeight) + 1) * rle->height - 1 + cellY) * scale * frame->scaleY * extentScale;
  float top = static_cast<float>(cellY) * scale * frame->scaleY;
  CTexture* texture;
  if (frame->imageType == 0) {
    texture = g_renderer->atlas.Find(rle, palette, record);
    if (!texture) {
      texture = g_renderer->atlas.Insert(rle, palette, record);
    }
  } else {
    texture = static_cast<CTexture*>(const_cast<void*>(rle->surface));
    record.u1 = static_cast<float>(rle->width) / static_cast<float>(texture->TextureWidth());
    record.v1 = static_cast<float>(rle->height) / static_cast<float>(texture->TextureHeight());
  }
  primitive->texture = texture;

  float xs[4];
  float ys[4];
  if (angle != 0.0f) {
    const float cosine = ClientCosine(static_cast<int>(angle));
    const float sine = ClientSine(static_cast<int>(angle));
    const float upper = static_cast<float>(frame->y) * scale + static_cast<float>(y);
    const float lower = static_cast<float>((static_cast<std::int16_t>(rle->doubleHeight) + 1) * rle->height + frame->y) * scale + static_cast<float>(y);
    float startX;
    float endX;
    if (frame->mirrored & 1) {
      startX = static_cast<float>((static_cast<std::int16_t>(rle->doubleWidth) + 1) * rle->width + frame->x) * scale + static_cast<float>(x);
      endX = static_cast<float>(frame->x) * scale + static_cast<float>(x);
    } else {
      startX = static_cast<float>(frame->x) * scale + static_cast<float>(x);
      endX = static_cast<float>((static_cast<std::int16_t>(rle->doubleWidth) + 1) * rle->width + frame->x) * scale + static_cast<float>(x);
    }
    const float halfHeight = (lower + 1.0f - upper) * 0.5f;
    const float halfWidth = (endX + 1.0f - startX) * 0.5f;
    const float centerX = startX + halfWidth;
    const float centerY = upper + halfHeight;
    const float rightSin = halfWidth * sine;
    const float leftCos = -halfWidth * cosine;
    const float bottomCos = halfHeight * cosine;
    const float topSin = -halfHeight * sine;
    const float topCos = -halfHeight * cosine;
    const float rightCos = halfWidth * cosine;
    const float bottomSin = halfHeight * sine;

    xs[0] = leftCos - topSin + centerX;
    ys[0] = topCos - rightSin + centerY;
    xs[1] = rightCos - topSin + centerX;
    ys[1] = rightSin - bottomCos + centerY;
    xs[2] = leftCos - bottomSin + centerX;
    ys[2] = bottomCos - rightSin + centerY;
    xs[3] = rightCos - bottomSin + centerX;
    ys[3] = bottomCos + rightSin + centerY;
  } else {
    if (!(frame->mirrored & 1)) {
      xs[0] = left;
      xs[1] = right;
    } else {
      xs[0] = right;
      xs[1] = left;
    }
    xs[0] += static_cast<float>(x);
    ys[0] = static_cast<float>(y) + top;
    xs[1] += static_cast<float>(x);
    ys[1] = ys[0];
    xs[2] = xs[0];
    ys[2] = static_cast<float>(y) + bottom;
    xs[3] = xs[1];
    ys[3] = ys[2];
  }

  RenderVertex* vertices = primitive->quad;
  const float halfPixel = 0.5f;
  vertices[0].x = xs[0] + halfPixel;
  vertices[0].y = ys[0] + halfPixel;
  vertices[1].x = xs[1] + halfPixel;
  vertices[1].y = ys[1] + halfPixel;
  vertices[2].x = xs[2] + halfPixel;
  vertices[2].y = ys[2] + halfPixel;
  vertices[3].x = xs[3] + halfPixel;
  vertices[3].y = ys[3] + halfPixel;

  vertices[0].z = 0.000001f;
  vertices[0].rhw = 0.999999f;
  vertices[0].u = record.u0;
  vertices[0].diffuse = color;
  vertices[0].v = record.v0;
  vertices[1].z = 0.000001f;
  vertices[1].rhw = 0.999999f;
  vertices[1].u = record.u1;
  vertices[1].diffuse = color;
  vertices[1].v = record.v0;
  vertices[2].z = 0.000001f;
  vertices[2].rhw = 0.999999f;
  vertices[2].u = record.u0;
  vertices[2].diffuse = color;
  vertices[2].v = record.v1;
  vertices[3].z = 0.000001f;
  vertices[3].rhw = 0.999999f;
  vertices[3].u = record.u1;
  vertices[3].diffuse = color;
  vertices[3].v = record.v1;

  PushOverlay(this->m_overlayPrimitives, primitive);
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

  const float corners[4][2] = {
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
  for (unsigned int i = 0; i < 4; ++i) {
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
