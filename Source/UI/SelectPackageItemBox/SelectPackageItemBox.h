#ifndef RAGNAROK_SOURCE_UI_SELECTPACKAGEITEMBOX_SELECTPACKAGEITEMBOX_H
#define RAGNAROK_SOURCE_UI_SELECTPACKAGEITEMBOX_SELECTPACKAGEITEMBOX_H

#include "Contents/Items/ItemInfo.h"
#include "UI/Window/FrameSkin.h"
#include "UI/Lists/UIListBoxTemplate.h"

#include <cstddef>
#include <string>

class CUIBasicButton;
class CUIGameItem;
class CUIStaticImage;
class CUIStaticText;

namespace SelectPackageItemBox {
class CTabInfoData {
public:
  // INLINED
  CTabInfoData(int packageId, int tabIndex, const std::string& name) : packageId(packageId), tabIndex(tabIndex), name(name) {
  }

  // OFFSET: 0x00A6F6B0
  // FUNCTION: fn_48625
  ~CTabInfoData() = default;
  CTabInfoData(const CTabInfoData&) = default;
  CTabInfoData(CTabInfoData&&) = default;
  CTabInfoData& operator=(const CTabInfoData&) = default;
  CTabInfoData& operator=(CTabInfoData&&) = default;

  /* 0000 */ int packageId;
  /* 0004 */ int tabIndex;
  /* 0008 */ std::string name;
};

class CUIItemInfo : public CUIListItem {
public:
  __declspec(noinline) CUIItemInfo();
  ~CUIItemInfo() override;
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Paint() override;

  /* 00E8 */ CUIStaticImage* image;
  /* 00EC */ CUIGameItem* gameItem;
  /* 00F0 */ CUIStaticText* nameText;
};

class CUITabInfo : public CUIListItem {
public:
  __declspec(noinline) CUITabInfo();
  ~CUITabInfo() override;
  void OnCreate(int width, int height) override;
  void OnInit() override;

  /* 00E8 */ CUIStaticText* nameText;
};
}

template <>
// OFFSET: 0x00A68B20
// FUNCTION: fn_49461
inline std::_Func_class<void, SelectPackageItemBox::CUIItemInfo*, const ITEM_INFO&>::~_Func_class() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00A68B50
// FUNCTION: fn_49462
inline std::_Func_class<void, SelectPackageItemBox::CUITabInfo*, const SelectPackageItemBox::CTabInfoData&>::~_Func_class() noexcept {
  this->_Tidy();
}

class CUISelectPackageItemBox : public CUIFrameWnd {
public:
  __declspec(noinline) CUISelectPackageItemBox();
  ~CUISelectPackageItemBox() override;
  void OnCreate(int width, int height) override;
  void OnInit() override;
  virtual void Initialize();

  void OnCancel();
  void OnClickClose();
  void OnClose();
  void OnOk();
  void OnSelectItem(SelectPackageItemBox::CUIItemInfo* item, const ITEM_INFO& data);
  void OnSelectTab(SelectPackageItemBox::CUITabInfo* tab, const SelectPackageItemBox::CTabInfoData& data);
  void BindItem(SelectPackageItemBox::CUIItemInfo* item, const ITEM_INFO& data);
  void BindTab(SelectPackageItemBox::CUITabInfo* tab, const SelectPackageItemBox::CTabInfoData& data);
  void Open(int sourceIndex);

  /* 00D8 */ CUITitleBar* title;
  /* 00DC */ CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>* tabList;
  /* 00E0 */ CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>* itemList;
  /* 00E4 */ CUIBasicButton* okButton;
  /* 00E8 */ CUIBasicButton* cancelButton;
  /* 00EC */ int sourceIndex;
  /* 00F0 */ int packageId;
};

template <>
void CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::AddNewItem();
template <>
void CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::AddNewItem();
template <>
void CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::LoadSkin(bool resolveSkin);
template <>
void CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::LoadSkin(bool resolveSkin);
template <>
void CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::Resize(int width, int height);
template <>
void CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::Resize(int width, int height);

template <>
void CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::OnScroll(int position);
template <>
void CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::OnScroll(int position);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(SelectPackageItemBox::CTabInfoData) == 0x20);
#endif

#endif
