#include "Render/Projection/ScreenRectangle.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"

// OFFSET: 0x0054E590
// FUNCTION: fn_01953
void DrawBlendedRectangle(int x, int y, int width, int height, std::uint32_t color) {
  constexpr std::uint32_t alphaChannelMask = 0xFF000000u;
  if ((color & alphaChannelMask) == 0) {
    return;
  }

  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  primitive->texture = g_texMgr.Default();
  const int right = x + width;
  const int bottom = y + height;
  primitive->quad[0].x = static_cast<float>(x);
  primitive->quad[0].y = static_cast<float>(y);
  primitive->quad[0].z = 0.000001f;
  primitive->quad[0].rhw = 0.000001f;
  primitive->quad[0].u = 0.0f;
  primitive->quad[0].v = 0.0f;
  primitive->quad[0].diffuse = color;
  primitive->quad[1].x = static_cast<float>(right);
  primitive->quad[1].y = static_cast<float>(y);
  primitive->quad[1].z = 0.000001f;
  primitive->quad[1].rhw = 0.000001f;
  primitive->quad[1].u = 0.0f;
  primitive->quad[1].v = 0.0f;
  primitive->quad[1].diffuse = color;
  primitive->quad[2].x = static_cast<float>(x);
  primitive->quad[2].y = static_cast<float>(bottom);
  primitive->quad[2].z = 0.000001f;
  primitive->quad[2].rhw = 0.000001f;
  primitive->quad[2].u = 0.0f;
  primitive->quad[2].v = 0.0f;
  primitive->quad[2].diffuse = color;
  primitive->quad[3].x = static_cast<float>(right);
  primitive->quad[3].y = static_cast<float>(bottom);
  primitive->quad[3].z = 0.000001f;
  primitive->quad[3].rhw = 0.000001f;
  primitive->quad[3].u = 0.0f;
  primitive->quad[3].v = 0.0f;
  primitive->quad[3].diffuse = color;
  primitive->sourceBlend = 5;
  primitive->destinationBlend = 6;
  g_renderer->Submit(primitive, RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_NO_DEPTH);
}

// OFFSET: 0x0054ED40
// FUNCTION: fn_01954
void DrawTexturedRectangle(int x, int y, int width, int height, std::uint32_t color, CTexture* texture) {
  constexpr std::uint32_t alphaChannelMask = 0xFF000000u;
  if ((color & alphaChannelMask) == 0) {
    return;
  }

  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  if (texture) {
    primitive->texture = texture;
  } else {
    primitive->texture = g_texMgr.Default();
  }

  const int right = x + width;
  const int bottom = y + height;
  primitive->quad[0].x = static_cast<float>(x);
  primitive->quad[0].y = static_cast<float>(y);
  primitive->quad[0].z = 0.000001f;
  primitive->quad[0].rhw = 0.999999f;
  primitive->quad[0].u = 0.0f;
  primitive->quad[0].v = 0.0f;
  primitive->quad[0].diffuse = color;
  primitive->quad[1].x = static_cast<float>(right);
  primitive->quad[1].y = static_cast<float>(y);
  primitive->quad[1].z = 0.000001f;
  primitive->quad[1].rhw = 0.999999f;
  primitive->quad[1].u = 1.0f;
  primitive->quad[1].v = 0.0f;
  primitive->quad[1].diffuse = color;
  primitive->quad[2].x = static_cast<float>(x);
  primitive->quad[2].y = static_cast<float>(bottom);
  primitive->quad[2].z = 0.000001f;
  primitive->quad[2].rhw = 0.999999f;
  primitive->quad[2].u = 0.0f;
  primitive->quad[2].v = 1.0f;
  primitive->quad[2].diffuse = color;
  primitive->quad[3].x = static_cast<float>(right);
  primitive->quad[3].y = static_cast<float>(bottom);
  primitive->quad[3].z = 0.000001f;
  primitive->quad[3].rhw = 0.999999f;
  primitive->quad[3].u = 1.0f;
  primitive->quad[3].v = 1.0f;
  primitive->quad[3].diffuse = color;
  g_renderer->Submit(primitive, RSF_ALPHA | RSF_NO_DEPTH);
}

// OFFSET: 0x0054EE80
// FUNCTION: fn_51711
void DrawAtlasRectangle(int x, int y, int width, int height, std::uint32_t color, SpriteAtlasRecord record, CTexture* texture) {
  constexpr std::uint32_t alphaChannelMask = 0xFF000000u;
  if ((color & alphaChannelMask) == 0) {
    return;
  }

  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  if (texture) {
    primitive->texture = texture;
  } else {
    primitive->texture = g_texMgr.Default();
  }

  const int right = x + width;
  const int bottom = y + height;
  primitive->quad[0].x = static_cast<float>(x);
  primitive->quad[0].y = static_cast<float>(y);
  primitive->quad[0].z = 0.000001f;
  primitive->quad[0].rhw = 0.999999f;
  primitive->quad[0].u = record.u0;
  primitive->quad[0].v = record.v0;
  primitive->quad[0].diffuse = color;
  primitive->quad[1].x = static_cast<float>(right);
  primitive->quad[1].y = static_cast<float>(y);
  primitive->quad[1].z = 0.000001f;
  primitive->quad[1].rhw = 0.999999f;
  primitive->quad[1].u = record.u1;
  primitive->quad[1].v = record.v0;
  primitive->quad[1].diffuse = color;
  primitive->quad[2].x = static_cast<float>(x);
  primitive->quad[2].y = static_cast<float>(bottom);
  primitive->quad[2].z = 0.000001f;
  primitive->quad[2].rhw = 0.999999f;
  primitive->quad[2].u = record.u0;
  primitive->quad[2].v = record.v1;
  primitive->quad[2].diffuse = color;
  primitive->quad[3].x = static_cast<float>(right);
  primitive->quad[3].y = static_cast<float>(bottom);
  primitive->quad[3].z = 0.000001f;
  primitive->quad[3].rhw = 0.999999f;
  primitive->quad[3].u = record.u1;
  primitive->quad[3].v = record.v1;
  primitive->quad[3].diffuse = color;
  g_renderer->Submit(primitive, RSF_ALPHA | RSF_NO_DEPTH);
}

// OFFSET: 0x0054EFD0
// FUNCTION: fn_01955
void DrawTextureRegion(float x, float y, float width, float height, std::uint32_t color, CTexture* texture) {
  if ((color & 0xFF000000u) == 0) {
    return;
  }

  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  primitive->texture = texture == nullptr ? g_texMgr.Default() : texture;
  primitive->quad[0].x = x;
  primitive->quad[0].y = y;
  primitive->quad[0].u = g_textureOffsetX / static_cast<float>(texture->TextureWidth());
  primitive->quad[0].v = g_textureOffsetY / static_cast<float>(texture->TextureHeight());
  primitive->quad[1].x = x + width;
  primitive->quad[1].y = y;
  primitive->quad[1].u = (static_cast<float>(texture->Width()) + g_textureOffsetX) / static_cast<float>(texture->TextureWidth());
  primitive->quad[1].v = g_textureOffsetY / static_cast<float>(texture->TextureHeight());
  primitive->quad[2].x = x;
  primitive->quad[2].y = y + height;
  primitive->quad[2].u = g_textureOffsetX / static_cast<float>(texture->TextureWidth());
  primitive->quad[2].v = (static_cast<float>(texture->Height()) + g_textureOffsetY) / static_cast<float>(texture->TextureHeight());
  primitive->quad[3].x = x + width;
  primitive->quad[3].y = y + height;
  primitive->quad[3].u = (static_cast<float>(texture->Width()) + g_textureOffsetX) / static_cast<float>(texture->TextureWidth());
  primitive->quad[3].v = (static_cast<float>(texture->Height()) + g_textureOffsetY) / static_cast<float>(texture->TextureHeight());
  for (int index = 0; index < 4; ++index) {
    primitive->quad[index].z = 0.000001f;
    primitive->quad[index].rhw = 0.999999f;
    primitive->quad[index].diffuse = color;
  }
  g_renderer->Submit(primitive, RSF_ALPHA | RSF_NO_DEPTH);
}
