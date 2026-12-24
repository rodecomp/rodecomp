#include "Render/Drawing/BitmapDrawing.h"
#include "Render/DeviceContext/DCBitmap.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "UI/Window/UIWindowMgr.h"

// OFFSET: 0x00A8FC30
// FUNCTION: fn_17148
void UIWindowMgr::DrawBitmapResource(int x, int y, const CBitmapRes* bitmap) {
  if (!bitmap) {
    return;
  }

  constexpr std::uint32_t opaqueWhite = 0xFFFFFFFFu;
  CDCBitmap* surface = CreateBitmapDC(bitmap->image.width, bitmap->image.height, true);
  surface->Copy(0, 0, bitmap->image.width, bitmap->image.height, bitmap->image.pixels, true);
  surface->Draw(x, y, bitmap->image.width, bitmap->image.height, opaqueWhite);
  delete surface;
}
