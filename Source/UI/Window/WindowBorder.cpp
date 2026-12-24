#include "Render/DeviceContext/DeviceContext.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/WindowBorder.h"

#include <algorithm>
#include <cstdio>

namespace {
  constexpr int roundedStrokeWidth = 1;
  constexpr int roundedCornerStep = 2;
  constexpr int roundedCornerInset = 3;
}

// OFFSET: 0x00A7BD60
// FUNCTION: fn_16938
void UIWindow::FillRegion(int x, int y, int width, int height, std::uint32_t color) {
  RECT rectangle = {std::max(x, 0), std::max(y, 0), std::min((x + width), this->geometry.width), std::min((y + height), this->geometry.height)};
  this->geometry.surface->Fill(&rectangle, color);
}

// OFFSET: 0x00A7C060
// FUNCTION: fn_16942
__declspec(noinline) void UIWindow::DrawRoundedOutline(int x, int y, int width, int height, std::uint32_t color) {
  this->FillRegion((x + roundedCornerInset), y, (width - 2 * roundedCornerInset), roundedStrokeWidth, color);
  this->FillRegion((x + roundedCornerInset), ((y + height) - roundedStrokeWidth), (width - 2 * roundedCornerInset), roundedStrokeWidth, color);
  this->FillRegion(x, (y + roundedCornerInset), roundedStrokeWidth, (height - 2 * roundedCornerInset), color);
  this->FillRegion(((x + width) - roundedStrokeWidth), (y + roundedCornerInset), roundedStrokeWidth, (height - 2 * roundedCornerInset), color);

  this->FillRegion((x + roundedStrokeWidth), (y + roundedStrokeWidth), roundedCornerStep, roundedStrokeWidth, color);
  this->FillRegion((x + roundedStrokeWidth), ((y + height) - roundedCornerStep), roundedCornerStep, roundedStrokeWidth, color);
  this->FillRegion(((x + width) - roundedCornerInset), (y + roundedStrokeWidth), roundedCornerStep, roundedStrokeWidth, color);
  this->FillRegion(((x + width) - roundedCornerInset), ((y + height) - roundedCornerStep), roundedCornerStep, roundedStrokeWidth, color);

  this->FillRegion((x + roundedStrokeWidth), (y + roundedCornerStep), roundedStrokeWidth, roundedStrokeWidth, color);
  this->FillRegion((x + roundedStrokeWidth), ((y + height) - roundedCornerInset), roundedStrokeWidth, roundedStrokeWidth, color);
  this->FillRegion(((x + width) - roundedCornerStep), (y + roundedCornerStep), roundedStrokeWidth, roundedStrokeWidth, color);
  this->FillRegion(((x + width) - roundedCornerStep), ((y + height) - roundedCornerInset), roundedStrokeWidth, roundedStrokeWidth, color);
}

// OFFSET: 0x00A7BC30
// FUNCTION: fn_16937
void UIWindow::DrawRectOutline(int x, int y, int width, int height, std::uint32_t color) {
  constexpr int strokeWidth = 1;
  this->FillRegion(x, y, width, strokeWidth, color);
  this->FillRegion(x, y, strokeWidth, height, color);
  this->FillRegion(((x + width) - strokeWidth), y, strokeWidth, height, color);
  this->FillRegion(x, ((y + height) - strokeWidth), width, strokeWidth, color);
}

// OFFSET: 0x00A7C3E0
// FUNCTION: fn_16943
void UIWindow::DrawFilledRoundedOutline(int x, int y, int width, int height, std::uint32_t color) {
  this->FillRegion((x + roundedStrokeWidth), (y + roundedStrokeWidth), (width - 2 * roundedStrokeWidth), (height - 2 * roundedStrokeWidth), color);
  this->DrawRoundedOutline(x, y, width, height, color);
}

// OFFSET: 0x00A7C4E0
// FUNCTION: fn_16946
void UIWindow::FillTriangleRegion(int x0, int y0, int x1, int y1, int x2, int y2, std::uint32_t color) {
  HDC dc;
  const POINT points[3] = {{x0, y0}, {x1, y1}, {x2, y2}};
  if (this->geometry.surface->GetDC(&dc)) {
    HRGN region = CreatePolygonRgn(points, 3, WINDING);
    HBRUSH brush = CreateSolidBrush(color);
    FillRgn(dc, region, brush);
    DeleteObject(region);
    DeleteObject(brush);
    this->geometry.surface->ReleaseDC(dc);
  }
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
  char buffer[260];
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
    const auto remaining = [&]() { return width - rightWidth - leftWidth; };
    width = remaining();
    const int middleWidth = middle->image.width;
    const int count = (width % middleWidth != 0) + width / middle->image.width;

    for (int row = 1; row <= rows; ++row) {
      for (int column = 0; column < count; ++column) {
        this->DrawBitmap(leftWidth + column * middleWidth, this->geometry.height - row * barHeight, middle, false);
      }
    }

    return middle->image.height;
  }

  return 0;
}

// INLINED
void DrawRoundedBorder(UIWindow& window, int x, int y, int width, int height, std::uint32_t color) {
  window.DrawRoundedOutline(x, y, width, height, color);
}

// INLINED
void DrawFilledRoundedBorder(UIWindow& window, int x, int y, int width, int height, std::uint32_t color) {
  window.DrawFilledRoundedOutline(x, y, width, height, color);
}

// INLINED
void FillTriangle(UIWindow& window, int x0, int y0, int x1, int y1, int x2, int y2, std::uint32_t color) {
  window.FillTriangleRegion(x0, y0, x1, y1, x2, y2, color);
}
