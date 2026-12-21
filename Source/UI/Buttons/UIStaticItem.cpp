#include "UI/Buttons/UIStaticItem.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"

// OFFSET: 0x0086E970
// FUNCTION: fn_11079
UIStaticItem::UIStaticItem()
    : UIWindow(0), m_item() {
}

// OFFSET: 0x0086E9E0
// FUNCTION: fn_46581
UIStaticItem_Illust::UIStaticItem_Illust() {
}

// OFFSET: 0x00871A00
// FUNCTION: fn_11109
__forceinline UIStaticItem::~UIStaticItem() {
}

// OFFSET: 0x00871A80
// FUNCTION: fn_46582
__declspec(noinline) UIStaticItem_Illust::~UIStaticItem_Illust() {
}

// OFFSET: 0x0087BFF0
// FUNCTION: fn_48925
void UIStaticItem::SetItem(int itemId, bool identified) {
  this->m_item.SetItemId(itemId);
  this->m_item.identified = identified;
  std::string path = this->m_item.ResourcePath();
  path.insert(0, "유저인터페이스\\collection\\", 26);
  path.append(".bmp", 4);
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path.c_str())));
  if (!bitmap) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\collection\\사과.bmp")));
  }
  this->SetSize(bitmap->image.width, bitmap->image.height);
}
