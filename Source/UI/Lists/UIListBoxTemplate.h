#ifndef RAGNAROK_SOURCE_UI_LISTS_UILISTBOXTEMPLATE_H
#define RAGNAROK_SOURCE_UI_LISTS_UILISTBOXTEMPLATE_H

#include "Contents/AdventureGuide/AdventureGuideMgr.h"
#include "UI/Lists/UIVScrollBar.h"
#include "UI/Window/UIControl.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <optional>
#include <string>
#include <vector>

class CUIListItem : public CUIControl {
public:
  __declspec(noinline) CUIListItem();
  ~CUIListItem() override;

  void OnLBtnDown(int x, int y) override;
  void OnMouseMove(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void OnMouseEnter() override;
  void Paint() override;
  virtual void SetSelected(bool selected);
  virtual void SetHighlighted(bool highlighted);
  virtual void SetFrozen(bool frozen);
  void ChangeState(int state);
  __declspec(noinline) void SetImageResources(CBitmapRes* normal, CBitmapRes* hover, CBitmapRes* pressed, CBitmapRes* disabled);
  // INLINED
  void SetOnHover(std::function<void(CUIListItem*)> callback) { this->onHover = callback; }
  // INLINED
  void SetOnPress(std::function<void(CUIListItem*)> callback) { this->onPress = callback; }

  /* 0080 */ std::map<int, CBitmapRes*> images;
  /* 0088 */ int selected;
  /* 008C */ CBitmapRes* disabledImage;
  /* 0090 */ unsigned char frozen;
  /* 0094 */ int index;
  /* 0098 */ std::function<void(CUIListItem*)> onHover;
  /* 00C0 */ std::function<void(CUIListItem*)> onPress;
};

class CUIStaticText;
class CUITextViewer;
class CSprRes;
class CActRes;

template <class T> class CUIListBox;

namespace AdventureGuide {
class CUIPage;

class CUISubTab : public CUIListItem {
public:
  CUISubTab();
  ~CUISubTab() override;
  void OnCreate(int width, int height) override;
  void OnInit() override;

  /* 00E8 */ CUIStaticText* labelText;
  /* 00EC */ CUIStaticImage* stampImage;
  /* 00F0 */ int id;
  /* 00F4 */ unsigned int questId;
};

class CUITab : public CUIListItem {
public:
  CUITab();
  ~CUITab() override;
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void SetSelected(bool selected) override;

  void OnSelectSubTab(CUISubTab* subTab);
  CUIListBox<CUISubTab>* CreateSubTabList();

  /* 00E8 */ CUIStaticText* labelText;
  /* 00EC */ CUIListBox<CUISubTab>* subTabs;
  /* 00F0 */ std::string title;
  /* 0108 */ int type;
  /* 010C */ CUIPage* page;
  /* 0110 */ int collapsedHeight;
};

class CUIItemInfo : public CUIListItem {
public:
  CUIItemInfo();
  ~CUIItemInfo() override;
  int GetEquipLocation();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void OnRBtnDown(int x, int y) override;

  void SetDescription(int type, const std::vector<const char*>& description);
  void SetSourceLines(const std::vector<std::string>& lines);
  void SetStatusLines(unsigned char first, unsigned char second, unsigned char third);

  /* 00E8 */ CUIStaticImage* image;
  /* 00EC */ CUIStaticText* nameText;
  /* 00F0 */ CUITextViewer* descriptionViewer;
  /* 00F4 */ CUITextViewer* optionsViewer;
  /* 00F8 */ CUITextViewer* sourcesViewer;
  /* 00FC */ int itemId;
  /* 0100 */ int type;
  /* 0104 */ int location;
  /* 0108 */ std::string description;
};

class CUIMonsterInfo : public CUIListItem {
public:
  __declspec(noinline) CUIMonsterInfo();
  ~CUIMonsterInfo() override;
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Paint() override;
  void SetMonster(const std::string& title);

  /* 00E8 */ CUIStaticText* nameText;
  /* 00EC */ CUITextViewer* detailsViewer;
  /* 00F0 */ CUITextViewer* valuesViewer;
  /* 00F4 */ CSprRes* sprite;
  /* 00F8 */ CActRes* action;
};

class CUIQuestInfo : public CUIListItem {
public:
  CUIQuestInfo();
  ~CUIQuestInfo() override;
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void SetTitle(int id);
  void SetTip(int id);
  void SetStatusLine(const std::string& line);
  void SetViewerLines(const std::vector<std::string>& lines);

  /* 00E8 */ CUIStaticImage* stampImage;
  /* 00EC */ CUITextViewer* titleViewer;
  /* 00F0 */ CUITextViewer* linesViewer;
  /* 00F4 */ CUITextViewer* statusViewer;
  /* 00F8 */ std::string title;
  /* 0110 */ int questId;
};

class CUITabInfo : public CUIListItem {
public:
  __declspec(noinline) CUITabInfo();
  ~CUITabInfo() override;
  void OnCreate(int width, int height) override;
  void OnInit() override;

  /* 00E8 */ CUIStaticText* titleText;
  /* 00EC */ CUIStaticText* descriptionText;
};
class CItemData {
public:
  // OFFSET: 0x009D9FF0
  // FUNCTION: fn_48631
  ~CItemData() = default;
  CItemData() = default;
  // OFFSET: 0x009D8CD0
  // FUNCTION: fn_14270
  CItemData(const CItemData&) = default;
  CItemData(CItemData&&) = default;
  CItemData& operator=(const CItemData&) = default;
  CItemData& operator=(CItemData&&) = default;

  /* 0000 */ int id = 0;
  /* 0004 */ AdventureGuideEntry entry;
  /* 0034 */ int type;
};

class CMonsterData {
public:
  /* 0000 */ std::string name;
  /* 0018 */ std::vector<std::string> values;
};
class CQuestInfo {
public:
  CQuestInfo() = default;
  // OFFSET: 0x009D8D80
  // FUNCTION: fn_14271
  CQuestInfo(const CQuestInfo&) = default;
  CQuestInfo(CQuestInfo&&) = default;
  CQuestInfo& operator=(const CQuestInfo&) = default;
  CQuestInfo& operator=(CQuestInfo&&) = default;

  /* 0000 */ int id = 0;
  /* 0004 */ AdventureGuideContents contents;
  /* 0050 */ int type;
};
}

template <class T> class CUIListBox : public CUIControl {
public:
  // INLINED
  explicit CUIListBox()
      : CUIControl(), scrollBar(nullptr), itemWidth(0), rowHeight(0), itemX(0), itemY(0), selected(nullptr), locked(0) {
  }
  ~CUIListBox() override;

  void OnCreate(int width, int height) override;
  // OFFSET: 0x009D23B0
  // FUNCTION: fn_14011
  // OFFSET: 0x009D23C0
  // FUNCTION: fn_14012
  void Paint() override {
    this->ClearSurface(0xFFFF00FF);
  }

  // OFFSET: 0x009D2410
  // FUNCTION: fn_14017
  // OFFSET: 0x009D2450
  // FUNCTION: fn_14018
  void OnWheel(int value) override {
    if (!this->scrollBar->dragging && this->scrollBar->total > this->scrollBar->visible) {
      this->scrollBar->OnWheel(value);
    } else if (this->parent) {
      this->parent->OnWheel(value);
    }
  }

  // OFFSET: 0x009D3FD0
  // FUNCTION: fn_14037
  // OFFSET: 0x009D4040
  // FUNCTION: fn_14038
  void Resize(int width, int height) override {
    UIWindow::Resize(width, height);
    this->scrollBar->Resize(this->scrollBar->geometry.width, height);
    int total = 0;
    for (T* item : this->items) {
      total += item->geometry.height;
    }
    this->scrollBar->SetTotal(total);
    this->scrollBar->SetVisible(this->geometry.height);
    this->scrollBar->SetPosition(this->scrollBar->position);
  }

  // OFFSET: 0x009DD9A0
  // FUNCTION: fn_14345
  // OFFSET: 0x009DD9F0
  // FUNCTION: fn_14346
  void UpdateScrollBar() {
    int total = 0;
    for (T* item : this->items) {
      total += item->geometry.height;
    }
    this->scrollBar->SetTotal(total);
    this->scrollBar->SetVisible(this->geometry.height);
    this->scrollBar->SetPosition(this->scrollBar->position);
  }

  void LoadSkin(bool resolveSkin) override;

  void OnScroll(int position);
  void HighlightItem(CUIListItem* item);
  void SelectItem(CUIListItem* item);
  bool SelectListItem(T* item);
  bool SelectFirstItem();
  T* CreateItem();

  // INLINED
  void SetOnSelect(std::function<void(T*)> handler) {
    this->onSelect = handler;
  }

  // INLINED
  void SetImages(const std::string& normal, const std::string& hover, const std::string& pressed, const std::string& disabled) {
    this->imageNames[0] = normal;
    this->imageNames[1] = hover;
    this->imageNames[2] = pressed;
    this->disabledName = disabled;
    this->LoadSkin(0);
    this->Invalidate();
  }

  // INLINED
  void SetScrollBarButtonImages(const std::string& up, const std::string& down) {
    this->scrollBar->SetButtonImages(up, down);
  }

  // INLINED
  void SetScrollBarThumbImages(const std::string& top, const std::string& middle, const std::string& bottom) {
    this->scrollBar->SetThumbImages(top, middle, bottom);
  }

  // INLINED
  void SetScrollBarThumbImage(const std::string& name) {
    this->scrollBar->SetThumbImage(name);
  }

  // INLINED
  void SetScrollBarBackground(const std::string& name) {
    this->scrollBar->SetBackground(name);
  }

  CResPtr<CBitmapRes>& NormalImage() {
    return this->normalImage;
  }

  /* 0080 */ CResPtr<CBitmapRes> normalImage;
  /* 0084 */ CResPtr<CBitmapRes> hoverImage;
  /* 0088 */ CResPtr<CBitmapRes> pressedImage;
  /* 008C */ CResPtr<CBitmapRes> disabledImage;
  /* 0090 */ std::map<int, std::string> imageNames;
  /* 0098 */ std::string disabledName;
  /* 00B0 */ CUIVScrollBar* scrollBar;
  /* 00B4 */ int itemWidth;
  /* 00B8 */ int rowHeight;
  /* 00BC */ int itemX;
  /* 00C0 */ int itemY;
  /* 00C4 */ std::list<T*> items;
  /* 00CC */ T* selected;
  /* 00D0 */ unsigned char locked;
  /* 00D1 */ unsigned char padding_00D1[0x07];
  /* 00D8 */ std::function<void(T*)> onSelect;
};

template <class T, class D> class CUIListBoxEx : public CUIControl {
public:
  CUIListBoxEx();
  // OFFSET: 0x00A08680
  // FUNCTION: fn_15026
  // OFFSET: 0x00A1A1C0
  // FUNCTION: fn_15348
  // OFFSET: 0x00A1A320
  // FUNCTION: fn_15349
  // OFFSET: 0x00A1A480
  // FUNCTION: fn_15350
  // OFFSET: 0x00A1A5E0
  // FUNCTION: fn_15351
  // OFFSET: 0x00A1A740
  // FUNCTION: fn_15352
  // OFFSET: 0x00A4F7F0
  // FUNCTION: fn_16218
  ~CUIListBoxEx() override {
  }
  void SetListSize(int width, int height, int itemWidth, int rowHeight);
  void OnCreate(int width, int height) override;
  // OFFSET: 0x009D23D0
  // FUNCTION: fn_14013
  // OFFSET: 0x009D23E0
  // FUNCTION: fn_14014
  // OFFSET: 0x009D23F0
  // FUNCTION: fn_14015
  // OFFSET: 0x009D2400
  // FUNCTION: fn_14016
  // OFFSET: 0x00A01E70
  // FUNCTION: fn_14832
  // OFFSET: 0x00A01E80
  // FUNCTION: fn_14833
  // OFFSET: 0x00A0CE60
  // FUNCTION: fn_15037
  // OFFSET: 0x00A34590
  // FUNCTION: fn_15411
  // OFFSET: 0x00A345A0
  // FUNCTION: fn_15412
  // OFFSET: 0x00A345B0
  // FUNCTION: fn_15413
  // OFFSET: 0x00A345C0
  // FUNCTION: fn_15414
  // OFFSET: 0x00A345D0
  // FUNCTION: fn_15415
  // OFFSET: 0x00A539F0
  // FUNCTION: fn_16231
  // OFFSET: 0x00A63890
  // FUNCTION: fn_16437
  // OFFSET: 0x00A6D060
  // FUNCTION: fn_16666
  // OFFSET: 0x00A6D070
  // FUNCTION: fn_16667
  // OFFSET: 0x00A75C80
  // FUNCTION: fn_16812
  void Paint() override {
    this->ClearSurface(0xFFFF00FF);
  }

  // OFFSET: 0x009D2490
  // FUNCTION: fn_14019
  // OFFSET: 0x009D24D0
  // FUNCTION: fn_14020
  // OFFSET: 0x009D2510
  // FUNCTION: fn_14021
  // OFFSET: 0x009D2550
  // FUNCTION: fn_14022
  // OFFSET: 0x00A01E90
  // FUNCTION: fn_14834
  // OFFSET: 0x00A01ED0
  // FUNCTION: fn_14835
  // OFFSET: 0x00A0CE70
  // FUNCTION: fn_15038
  // OFFSET: 0x00A345E0
  // FUNCTION: fn_15416
  // OFFSET: 0x00A34620
  // FUNCTION: fn_15417
  // OFFSET: 0x00A34660
  // FUNCTION: fn_15418
  // OFFSET: 0x00A346A0
  // FUNCTION: fn_15419
  // OFFSET: 0x00A346E0
  // FUNCTION: fn_15420
  // OFFSET: 0x00A53A00
  // FUNCTION: fn_16232
  // OFFSET: 0x00A638A0
  // FUNCTION: fn_16438
  // OFFSET: 0x00A6D080
  // FUNCTION: fn_16668
  // OFFSET: 0x00A6D0C0
  // FUNCTION: fn_16669
  // OFFSET: 0x00A75C90
  // FUNCTION: fn_16813
  void OnWheel(int value) override {
    if (!this->scrollBar->dragging && this->scrollBar->total > this->scrollBar->visible) {
      this->scrollBar->OnWheel(value);
    } else if (this->parent) {
      this->parent->OnWheel(value);
    }
  }

  // OFFSET: 0x009C12B0
  // FUNCTION: fn_13987
  // OFFSET: 0x009C1310
  // FUNCTION: fn_13988
  // OFFSET: 0x009C1370
  // FUNCTION: fn_13989
  // OFFSET: 0x009C13D0
  // FUNCTION: fn_13990
  // OFFSET: 0x009F9890
  // FUNCTION: fn_14810
  // OFFSET: 0x009F98F0
  // FUNCTION: fn_14811
  // OFFSET: 0x00A08DE0
  // FUNCTION: fn_15032
  // OFFSET: 0x00A1BFD0
  // FUNCTION: fn_15374
  // OFFSET: 0x00A1C030
  // FUNCTION: fn_15375
  // OFFSET: 0x00A1C090
  // FUNCTION: fn_15376
  // OFFSET: 0x00A1C0F0
  // FUNCTION: fn_15377
  // OFFSET: 0x00A1C150
  // FUNCTION: fn_15378
  // OFFSET: 0x00A4FDE0
  // FUNCTION: fn_16223
  // OFFSET: 0x00A5C170
  // FUNCTION: fn_16431
  // OFFSET: 0x00A693D0
  // FUNCTION: fn_16659
  // OFFSET: 0x00A69430
  // FUNCTION: fn_16660
  // OFFSET: 0x00A71950
  // FUNCTION: fn_16806
  void ClearItems() {
    for (T* item : this->items) {
      this->RemoveChild(item, 1);
    }
    this->items.clear();
    this->selected = static_cast<unsigned int>(-1);
  }
  bool RebindIndex(int index);
  std::optional<D*> SelectedData();
  void HighlightItem(CUIListItem* item);
  int EmplaceData(D&& value, bool refresh);
  std::optional<D*> DataAt(int index);
  // OFFSET: 0x00A36CF0
  // FUNCTION: fn_15442
  // OFFSET: 0x00A36DD0
  // FUNCTION: fn_15443
  // OFFSET: 0x00A36EB0
  // FUNCTION: fn_15444
  // OFFSET: 0x00A36F90
  // FUNCTION: fn_15445
  // OFFSET: 0x00A64160
  // FUNCTION: fn_16445
  void SelectItem(CUIListItem* item) {
    if (this->layoutFlag) {
      return;
    }
    for (T* other : this->items) {
      if (item != other) {
        other->SetSelected(0);
      }
    }
    item->SetSelected(1);
    if (item->index == static_cast<int>(this->selected) && this->selectionFlag) {
      return;
    }
    T* selectedItem = dynamic_cast<T*>(item);
    if (!selectedItem) {
      return;
    }
    this->selected = selectedItem->index;
    if (this->onSelect && static_cast<int>(this->selected) >= 0 && this->selected < this->data.size()) {
      auto node = this->data.begin();
      for (int count = static_cast<int>(this->selected); count > 0; --count) {
        ++node;
      }
      this->onSelect(selectedItem, *node);
    }
  }
  // OFFSET: 0x00A43320
  // FUNCTION: fn_51119
  // OFFSET: 0x00A432C0
  // FUNCTION: fn_51116
  // OFFSET: 0x00A43260
  // FUNCTION: fn_51113
  // OFFSET: 0x00A43200
  // FUNCTION: fn_51110
  __forceinline bool SelectIndex(int index) {
    this->scrollBar->SetPosition(this->rowHeight * index);
    auto it = std::find_if(this->items.begin(), this->items.end(), [index](T* item) { return index == item->index; });
    if (it != this->items.end()) {
      this->SelectItem(*it);
      return true;
    }
    return false;
  }
  // OFFSET: 0x009D26D0
  // FUNCTION: fn_14023
  // OFFSET: 0x009D2930
  // FUNCTION: fn_14024
  // OFFSET: 0x009D2B90
  // FUNCTION: fn_14025
  // OFFSET: 0x009D2DF0
  // FUNCTION: fn_14026
  // OFFSET: 0x00A0CF00
  // FUNCTION: fn_15039
  // OFFSET: 0x00A348B0
  // FUNCTION: fn_15421
  // OFFSET: 0x00A34AE0
  // FUNCTION: fn_15422
  // OFFSET: 0x00A34D10
  // FUNCTION: fn_15423
  // OFFSET: 0x00A34F40
  // FUNCTION: fn_15424
  // OFFSET: 0x00A35170
  // FUNCTION: fn_15425
  // OFFSET: 0x00A53A90
  // FUNCTION: fn_16233
  // OFFSET: 0x00A63930
  // FUNCTION: fn_16439
  // OFFSET: 0x00A6D1A0
  // FUNCTION: fn_16670
  // OFFSET: 0x00A6D400
  // FUNCTION: fn_16671
  // OFFSET: 0x00A75D20
  // FUNCTION: fn_16814
  void AddNewItem() {
    if (this->itemWidth <= 0 || this->rowHeight <= 0) {
      return;
    }
    const auto end = this->items.end();
    for (auto it = this->items.begin(); it != end; ++it) {
      this->RemoveChild(*it, 1);
    }
    this->items.clear();
    this->selected = static_cast<unsigned int>(-1);

    if (this->geometry.height >= this->rowHeight) {
      const unsigned int rows = static_cast<unsigned int>(this->geometry.height / this->rowHeight);
      const unsigned int extra = this->geometry.height % this->rowHeight >= 2 ? 2 : 1;
      this->items.resize(rows + extra);
      for (T*& slot : this->items) {
        slot = this->CreateItem();
      }
    }

    this->scrollBar->SetTotal(this->geometry.height);
    this->scrollBar->SetVisible(this->geometry.height);
  }
  // OFFSET: 0x009C0C70
  // FUNCTION: fn_49091
  // OFFSET: 0x009C0DE0
  // FUNCTION: fn_49092
  // OFFSET: 0x009C0F50
  // FUNCTION: fn_49093
  // OFFSET: 0x009C10C0
  // FUNCTION: fn_49094
  // OFFSET: 0x009F93D0
  // FUNCTION: fn_14806
  // OFFSET: 0x009F9570
  // FUNCTION: fn_14807
  // OFFSET: 0x00A08BF0
  // FUNCTION: fn_49489
  // OFFSET: 0x00A1B820
  // FUNCTION: fn_49490
  // OFFSET: 0x00A1B990
  // FUNCTION: fn_49491
  // OFFSET: 0x00A1BB00
  // FUNCTION: fn_49492
  // OFFSET: 0x00A1BC70
  // FUNCTION: fn_49493
  // OFFSET: 0x00A1BDE0
  // FUNCTION: fn_49494
  // OFFSET: 0x00A4FBF0
  // FUNCTION: fn_49495
  // OFFSET: 0x00A5BF80
  // FUNCTION: fn_49496
  // OFFSET: 0x00A69070
  // FUNCTION: fn_49497
  // OFFSET: 0x00A691E0
  // FUNCTION: fn_49498
  // OFFSET: 0x00A71760
  // FUNCTION: fn_49499
  T* CreateItem() {
    T* item = new T();
    item->SetSize(this->itemWidth, this->rowHeight);
    item->Show(WINDOW_HIDDEN);
    item->SetImageResources(this->normalImage, this->hoverImage, this->pressedImage, this->disabledImage);
    item->SetOnHover([this](CUIListItem* listItem) {
      for (T* other : this->items) {
        other->SetHighlighted(other == listItem);
      }
    });
    item->SetOnPress([this](CUIListItem* listItem) { this->SelectItem(listItem); });
    this->AddChild(item);
    return item;
  }
  // OFFSET: 0x009D40B0
  // FUNCTION: fn_14039
  // OFFSET: 0x009D4130
  // FUNCTION: fn_14040
  // OFFSET: 0x009D41B0
  // FUNCTION: fn_14041
  // OFFSET: 0x009D4230
  // FUNCTION: fn_14042
  // OFFSET: 0x00A026C0
  // FUNCTION: fn_14841
  // OFFSET: 0x00A02740
  // FUNCTION: fn_14842
  // OFFSET: 0x00A0D370
  // FUNCTION: fn_15041
  // OFFSET: 0x00A35EF0
  // FUNCTION: fn_15432
  // OFFSET: 0x00A35F70
  // FUNCTION: fn_15433
  // OFFSET: 0x00A35FF0
  // FUNCTION: fn_15434
  // OFFSET: 0x00A36070
  // FUNCTION: fn_15435
  // OFFSET: 0x00A360F0
  // FUNCTION: fn_15436
  // OFFSET: 0x00A53F00
  // FUNCTION: fn_16235
  // OFFSET: 0x00A63EE0
  // FUNCTION: fn_16443
  // OFFSET: 0x00A6DA80
  // FUNCTION: fn_16674
  // OFFSET: 0x00A6DB00
  // FUNCTION: fn_16675
  // OFFSET: 0x00A76190
  // FUNCTION: fn_16816
  void Resize(int width, int height) override {
    UIWindow::Resize(width, height);
    this->AddNewItem();
    this->scrollBar->Resize(this->scrollBar->geometry.width, height);
    this->scrollBar->SetTotal(static_cast<int>(this->data.size()) * this->rowHeight + this->itemY);
    this->scrollBar->SetVisible(this->geometry.height);
    this->scrollBar->SetPosition(this->scrollBar->position);
    this->rebind = 1;
  }
  // OFFSET: 0x009D3780
  // FUNCTION: fn_14032
  // OFFSET: 0x009D3990
  // FUNCTION: fn_14033
  // OFFSET: 0x009D3BA0
  // FUNCTION: fn_14034
  // OFFSET: 0x009D3DB0
  // FUNCTION: fn_14035
  // OFFSET: 0x00A022A0
  // FUNCTION: fn_14839
  // OFFSET: 0x00A024B0
  // FUNCTION: fn_14840
  // OFFSET: 0x00A0D160
  // FUNCTION: fn_15040
  // OFFSET: 0x00A354A0
  // FUNCTION: fn_15427
  // OFFSET: 0x00A356B0
  // FUNCTION: fn_15428
  // OFFSET: 0x00A358C0
  // FUNCTION: fn_15429
  // OFFSET: 0x00A35AD0
  // FUNCTION: fn_15430
  // OFFSET: 0x00A35CE0
  // FUNCTION: fn_15431
  // OFFSET: 0x00A53CF0
  // FUNCTION: fn_16234
  // OFFSET: 0x00A63CD0
  // FUNCTION: fn_16442
  // OFFSET: 0x00A6D660
  // FUNCTION: fn_16672
  // OFFSET: 0x00A6D870
  // FUNCTION: fn_16673
  // OFFSET: 0x00A75F80
  // FUNCTION: fn_16815
  void LoadSkin(bool resolveSkin) override {
    this->normalImage = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[0], resolveSkin));
    this->hoverImage = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[1], resolveSkin));
    this->pressedImage = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[2], resolveSkin));
    this->disabledImage = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->disabledName, resolveSkin));
    for (T* item : this->items) {
      item->SetImageResources(this->normalImage, this->hoverImage, this->pressedImage, this->disabledImage);
    }
  }

  // OFFSET: 0x00A04B30
  // FUNCTION: fn_14963
  // OFFSET: 0x00A04C50
  // FUNCTION: fn_49616
  // OFFSET: 0x00A3EB60
  // FUNCTION: fn_49604
  // OFFSET: 0x00A3EC70
  // FUNCTION: fn_49605
  // OFFSET: 0x00A3EDA0
  // FUNCTION: fn_49606
  // OFFSET: 0x00A3EED0
  // FUNCTION: fn_49607
  // OFFSET: 0x00A3EFE0
  // FUNCTION: fn_51107
  // OFFSET: 0x00A55530
  // FUNCTION: fn_49611
  // OFFSET: 0x009DB150
  // FUNCTION: fn_52292
  // OFFSET: 0x009DB040
  // FUNCTION: fn_52289
  int AddData(const D& value, bool refresh) {
    this->data.push_back(value);
    if (refresh) {
      this->UpdateScrollBar();
    }
    return this->data.size() - 1;
  }

  // OFFSET: 0x009DBE20
  // FUNCTION: fn_49613
  // OFFSET: 0x009DBEA0
  // FUNCTION: fn_49614
  // OFFSET: 0x00A051E0
  // FUNCTION: fn_14971
  // OFFSET: 0x00A3F7C0
  // FUNCTION: fn_49608
  // OFFSET: 0x00A3F840
  // FUNCTION: fn_49609
  // OFFSET: 0x00A3F8C0
  // FUNCTION: fn_49610
  // OFFSET: 0x00A55670
  // FUNCTION: fn_49612
  // OFFSET: 0x00A662D0
  // FUNCTION: fn_16614
  // OFFSET: 0x00A6FD00
  // FUNCTION: fn_16781
  // OFFSET: 0x00A6FD80
  // FUNCTION: fn_49615
  // OFFSET: 0x00A77A80
  // FUNCTION: fn_46631
  void ClearData() {
    this->data.clear();
    this->selected = static_cast<unsigned int>(-1);
    this->UpdateScrollBar();
  }

  // OFFSET: 0x00A15450
  // FUNCTION: fn_15196
  void SetOnSelect(std::function<void(T*, const D&)> handler) {
    this->onSelect = handler;
  }

  // OFFSET: 0x00A154C0
  // FUNCTION: fn_15197
  void SetBinder(std::function<void(T*, const D&)> handler) {
    this->binder = handler;
  }

  // OFFSET: 0x00A0D6D0
  // FUNCTION: fn_52458
  // OFFSET: 0x00A15AA0
  // FUNCTION: fn_15201
  // OFFSET: 0x00A37650
  // FUNCTION: fn_52459
  // OFFSET: 0x00A4C860
  // FUNCTION: fn_52460
  // OFFSET: 0x00A54260
  // FUNCTION: fn_52461
  // OFFSET: 0x00A64240
  // FUNCTION: fn_52462
  // OFFSET: 0x00A764F0
  // FUNCTION: fn_52463
  void SetImages(const std::string& normal, const std::string& hover, const std::string& pressed, const std::string& disabled) {
    this->imageNames[0] = normal;
    this->imageNames[1] = hover;
    this->imageNames[2] = pressed;
    this->disabledName = disabled;
    this->LoadSkin(0);
    this->Invalidate();
  }

  // OFFSET: 0x009DD950
  // FUNCTION: fn_14344
  // OFFSET: 0x00A06300
  // FUNCTION: fn_15001
  // OFFSET: 0x00A4E360
  // FUNCTION: fn_16205
  void UpdateScrollBar() {
    this->scrollBar->SetTotal(this->data.size() * this->rowHeight + this->itemY);
    this->scrollBar->SetVisible(this->geometry.height);
    this->scrollBar->SetPosition(this->scrollBar->position);
    this->rebind = 1;
  }

  // OFFSET: 0x009D43D0
  // FUNCTION: fn_14043
  // OFFSET: 0x009D45D0
  // FUNCTION: fn_14044
  // OFFSET: 0x009D47D0
  // FUNCTION: fn_14045
  // OFFSET: 0x009D49D0
  // FUNCTION: fn_14046
  // OFFSET: 0x00A027C0
  // FUNCTION: fn_14843
  // OFFSET: 0x00A029C0
  // FUNCTION: fn_14844
  // OFFSET: 0x00A0D3F0
  // FUNCTION: fn_15042
  // OFFSET: 0x00A36170
  // FUNCTION: fn_15437
  // OFFSET: 0x00A36370
  // FUNCTION: fn_15438
  // OFFSET: 0x00A36570
  // FUNCTION: fn_15439
  // OFFSET: 0x00A36770
  // FUNCTION: fn_15440
  // OFFSET: 0x00A36970
  // FUNCTION: fn_15441
  // OFFSET: 0x00A53F80
  // FUNCTION: fn_16236
  // OFFSET: 0x00A63F60
  // FUNCTION: fn_16444
  // OFFSET: 0x00A6DB80
  // FUNCTION: fn_16676
  // OFFSET: 0x00A6DD80
  // FUNCTION: fn_16677
  // OFFSET: 0x00A76210
  // FUNCTION: fn_16817
  void OnScroll(int position) {
    if (this->items.empty()) {
      return;
    }
    if (this->data.size() == 0) {
      for (T* item : this->items) {
        item->index = -1;
        item->Show(WINDOW_HIDDEN);
      }
      return;
    }

    const int first = this->items.front()->index;
    unsigned int row = position / this->rowHeight;
    if (first != -1) {
      if (first < static_cast<int>(row)) {
        if (row - first < static_cast<unsigned int>(this->items.size())) {
          std::rotate(this->items.begin(), this->items.begin() + (row - first), this->items.end());
        }
      } else if (first > static_cast<int>(row)) {
        const unsigned int distance = first - row;
        if (distance < static_cast<unsigned int>(this->items.size())) {
          std::rotate(this->items.begin(), this->items.end() - distance, this->items.end());
        }
      }
    }

    auto it = this->items.begin();
    for (int y = this->itemY - position % this->rowHeight; y < this->geometry.height; y += this->rowHeight, ++it, ++row) {
      if (it == this->items.end() || row >= this->data.size()) {
        break;
      }
      T* item = *it;
      if (item) {
        if (this->rebind || row != static_cast<unsigned int>(item->index)) {
          item->index = row;
          if (this->binder) {
            auto node = this->data.begin();
            std::advance(node, static_cast<int>(row));
            this->binder(item, *node);
          }
        }
        item->SetSelected(row == this->selected);
        item->Move(this->itemX, y);
        item->Show(WINDOW_VISIBLE);
      }
    }

    for (const auto end = this->items.end(); it != end; ++it) {
      T* item = *it;
      item->index = -1;
      item->Show(WINDOW_HIDDEN);
    }
  }

  // INLINED
  void SetScrollBarButtonImages(const std::string& up, const std::string& down) {
    this->scrollBar->SetButtonImages(up, down);
  }

  // INLINED
  void SetScrollBarThumbImages(const std::string& top, const std::string& middle, const std::string& bottom) {
    this->scrollBar->SetThumbImages(top, middle, bottom);
  }

  // INLINED
  void SetScrollBarThumbImage(const std::string& name) {
    this->scrollBar->SetThumbImage(name);
  }

  // INLINED
  void SetScrollBarBackground(const std::string& name) {
    this->scrollBar->SetBackground(name);
  }

  CResPtr<CBitmapRes>& NormalImage() {
    return this->normalImage;
  }

  /* 0080 */ CResPtr<CBitmapRes> normalImage;
  /* 0084 */ CResPtr<CBitmapRes> hoverImage;
  /* 0088 */ CResPtr<CBitmapRes> pressedImage;
  /* 008C */ CResPtr<CBitmapRes> disabledImage;
  /* 0090 */ std::map<int, std::string> imageNames;
  /* 0098 */ std::string disabledName;
  /* 00B0 */ CUIVScrollBar* scrollBar;
  /* 00B4 */ int itemWidth;
  /* 00B8 */ int rowHeight;
  /* 00BC */ int itemX;
  /* 00C0 */ int itemY;
  /* 00C4 */ unsigned char layoutFlag;
  /* 00C5 */ unsigned char padding_00C5[0x03];
  /* 00C8 */ std::vector<T*> items;
  /* 00D4 */ std::list<D> data;
  /* 00DC */ unsigned int selected;
  /* 00E0 */ unsigned char selectionFlag;
  /* 00E1 */ unsigned char rebind;
  /* 00E2 */ unsigned char padding_00E2[0x06];
  /* 00E8 */ std::function<void(T*, const D&)> onSelect;
  /* 0110 */ std::function<void(T*, const D&)> binder;
};

#endif
