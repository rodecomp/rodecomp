#include "Client/Session/Session.h"
#include "Contents/Skin/SkinMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Skills/ClientSkills.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/WindowBorder.h"

#include <cstring>
#include <string>
#include <windows.h>

namespace {
  constexpr int panelOutlinePaletteX = 14;
  constexpr int panelOutlinePaletteY = 6;
  constexpr int panelFillPaletteX = 2;
  constexpr int panelFillPaletteY = 2;
  constexpr int panelTopBandHeight = 5;
}

// OFFSET: 0x008D03E0
// FUNCTION: fn_12085
void UIWindow::DrawPanelBackground(int y, int width, const char* bitmapName) {
  if (std::strlen(bitmapName) != 0) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(bitmapName)));
    if (bitmap) {
      this->DrawBitmap(0, y, bitmap, false);
    }
    return;
  }

  if (width == 0) {
    width = this->geometry.width;
  }

  unsigned red;
  unsigned green;
  unsigned blue;
  g_skinInfo.PaletteChannels(panelOutlinePaletteX, panelOutlinePaletteY, red, green, blue);
  this->DrawRoundedOutline(0, y, width, this->geometry.height - y, RGB(red, green, blue));
  this->FillRegion(0, y, width, panelTopBandHeight, RGB(red, green, blue));

  g_skinInfo.PaletteChannels(panelFillPaletteX, panelFillPaletteY, red, green, blue);
  this->FillRegion(1, y, width - 2, this->geometry.height - y - 2, RGB(red, green, blue));
  this->FillRegion(2, this->geometry.height - 2, width - 4, 1, RGB(red, green, blue));
}

// OFFSET: 0x008D0530
// FUNCTION: fn_12086
void UIWindow::DrawPanelBackgroundAt(int x, int y, int width, const char* bitmapName) {
  if (bitmapName && std::strlen(bitmapName) != 0) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(bitmapName)));
    if (bitmap) {
      this->DrawBitmap(x, y, bitmap, false);
    }
    return;
  }

  if (width == 0) {
    width = this->geometry.width - x;
  }

  const int height = this->geometry.height;
  unsigned red;
  unsigned green;
  unsigned blue;
  g_skinInfo.PaletteChannels(panelOutlinePaletteX, panelOutlinePaletteY, red, green, blue);
  COLORREF color = RGB(red, green, blue);
  this->DrawRoundedOutline(x, y, width, height - y, color);
  this->FillRegion(x, y, width, panelTopBandHeight, color);

  g_skinInfo.PaletteChannels(panelFillPaletteX, panelFillPaletteY, red, green, blue);
  color = RGB(red, green, blue);
  this->FillRegion(x + 1, y, width - 2, height - y - 2, color);
  this->FillRegion(x + 2, height - 2, width - 4, 1, color);
}

// OFFSET: 0x008D0680
// FUNCTION: fn_12087
void UIWindow::DrawRobeSprite(int job, int sex, int robe, int x, int y, bool overlay, int animation, int frame) {
  if (robe <= 0) {
    return;
  }

  std::string sprName = g_session.GetRobeSprName(job, job, sex, robe, false, job);
  if (!ResourceMgr::Instance().Exists(sprName.c_str())) {
    return;
  }

  std::string actName = g_session.GetRobeActName(job, job, sex, robe, false, job);
  if (!ResourceMgr::Instance().Exists(actName.c_str())) {
    return;
  }

  CActRes* action = static_cast<CActRes*>(ResourceMgr::Instance().Load(actName.c_str()));
  CSprRes* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(sprName.c_str()));
  const SpriteFrameCell& cell = action->Frame(animation, frame).Cell(0);
  const int imageIndex = cell.image;
  if (imageIndex == -1) {
    return;
  }

  const int imageType = cell.imageType;
  SpriteAtlasRecord record{};
  record.u0 = 0.0f;
  record.v0 = 0.0f;
  const SpriteRleImage* image = sprite->images[imageType][imageIndex];
  CTexture* texture;
  if (imageType == 0) {
    texture = g_renderer->atlas.Find(image, sprite->palette, record);
    if (!texture) {
      texture = g_renderer->atlas.Insert(image, sprite->palette, record);
    }
  } else {
    texture = image->surface;
  }

  const std::uint32_t color = overlay ? this->Color() : 0;
  const float factor = overlay ? g_session.GetSkillFactor(job) : 1.0f;
  if (overlay) {
    this->AddSpriteCellOverlay(
      x, y, reinterpret_cast<int>(action), reinterpret_cast<int>(sprite), image, &cell, factor, 0.0f, color, sprite->palette, 1.0f
    );
    return;
  }

  this->geometry.surface->DrawSurface(
    x + cell.x, y + cell.y, texture, static_cast<int>(record.u0 * 256.0f), static_cast<int>(record.v0 * 256.0f), image->width, image->height,
    cell.mirrored, image->doubleWidth + 1, image->doubleHeight + 1, 0
  );
}

// OFFSET: 0x008D0920
// FUNCTION: fn_12088
int UIWindow::DrawButtonBar(int style, int width, int rows) {
  if (width == 0) {
    width = this->geometry.width;
  }

  int leftWidth = 0;
  int rightWidth = 0;
  int barHeight = 0;
  char buffer[MAX_PATH];
  const char* name;

  if (style) {
    std::sprintf(buffer, "유저인터페이스\\basic_interface\\btnbar_left%d.bmp", style);
    name = buffer;
  } else {
    name = "유저인터페이스\\basic_interface\\btnbar_left.bmp";
  }

  auto* left = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(name)));
  if (left) {
    leftWidth = left->image.width;
    barHeight = left->image.height;

    for (int row = 1; row <= rows; ++row) {
      this->DrawBitmap(0, this->geometry.height - row * barHeight, left, false);
    }
  }

  if (style) {
    std::sprintf(buffer, "유저인터페이스\\basic_interface\\btnbar_right%d.bmp", style);
    name = buffer;
  } else {
    name = "유저인터페이스\\basic_interface\\btnbar_right.bmp";
  }

  auto* right = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(name)));
  if (right) {
    rightWidth = right->image.width;

    for (int row = 1; row <= rows; ++row) {
      this->DrawBitmap(width - rightWidth, this->geometry.height - row * barHeight, right, false);
    }
  }

  if (style) {
    std::sprintf(buffer, "유저인터페이스\\basic_interface\\btnbar_mid%d.bmp", style);
    name = buffer;
  } else {
    name = "유저인터페이스\\basic_interface\\btnbar_mid.bmp";
  }

  auto* middle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(name)));
  if (middle) {
    const int remaining = width - rightWidth - leftWidth;
    const int middleWidth = middle->image.width;
    const int count = (remaining % middleWidth != 0) + remaining / middle->image.width;

    for (int row = 1; row <= rows; ++row) {
      for (int column = 0; column < count; ++column) {
        this->DrawBitmap(leftWidth + column * middleWidth, this->geometry.height - row * barHeight, middle, false);
      }
    }

    return middle->image.height;
  }

  return 0;
}
