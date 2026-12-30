#include "UI/Buttons/UIStaticItem.h"
#include "Client/Session/Session.h"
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
UIStaticItem::~UIStaticItem() {
}

// OFFSET: 0x00871A80
// FUNCTION: fn_46582
UIStaticItem_Illust::~UIStaticItem_Illust() {
}

// OFFSET: 0x0087BBA0
// FUNCTION: fn_51825
void UIStaticItem::Configure(const ITEM_INFO& item) {
  this->m_item = item;
  char path[260] = {};
  g_session.IconPath(this->m_item.itemId.c_str(), path, this->m_item.identified);
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(path)));
  if (!bitmap) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\item\\사과.bmp")));
  }
  this->CreateWithSize(bitmap->image.width, bitmap->image.height);
}

// OFFSET: 0x0087BC70
// FUNCTION: fn_51828
void UIStaticItem::Configure(int itemId, bool identified) {
  this->m_item.SetItemId(itemId);
  this->m_item.identified = identified;
  char path[260] = {};
  g_session.IconPath(this->m_item.itemId.c_str(), path, this->m_item.identified);
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(path)));
  if (!bitmap) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\item\\사과.bmp")));
  }
  this->CreateWithSize(bitmap->image.width, bitmap->image.height);
}

// OFFSET: 0x0087BD40
// FUNCTION: fn_51829
void UIStaticItem_Illust::Configure(const ITEM_INFO& item) {
  this->m_item = item;
  std::string path = "유저인터페이스\\collection\\" + std::string(this->m_item.ResourceName()) + ".bmp";
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(path.c_str())));
  if (!bitmap) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\collection\\사과.bmp")));
  }
  this->CreateWithSize(bitmap->image.width, bitmap->image.height);
}

// OFFSET: 0x0087BFF0
// FUNCTION: fn_48925
void UIStaticItem::SetItem(int itemId, bool identified) {
  this->m_item.SetItemId(itemId);
  this->m_item.identified = identified;
  std::string path = "유저인터페이스\\collection\\" + std::string(this->m_item.ResourceName()) + ".bmp";
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(path.c_str())));
  if (!bitmap) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\collection\\사과.bmp")));
  }
  this->CreateWithSize(bitmap->image.width, bitmap->image.height);
}
