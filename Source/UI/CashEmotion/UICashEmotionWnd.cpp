#include "Contents/Skin/SkinMgr.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Window/UIEnums.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Skills/SkillId.h"
#include "Network/Connection/Connection.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIBmpRadioBtn.h"
#include "UI/CashEmotion/UICashEmotionSprBtn.h"
#include "UI/CashEmotion/UICashEmotionPack.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Dialogs/UINormalMB.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Schedule/EmotionSchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Network/Packets/PacketId.h"
#include "Resource/MSGSTRINGID.h"
#include "Contents/CashEmotion/CashEmotionActions.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Contents/Skills/SkillInfo.h"
#include "Render/Renderer.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UISpriteButton.h"
#include "UI/CashEmotion/UICashEmotionPiece.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Lists/ScrollBarState.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Emotion/UIEmotionWnd.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <fmt/core.h>
#include <format>
#include <list>
#include <map>
#include <new>
#include <string>
#include <utility>
#include <vector>

namespace {
enum CashEmotionSearchPackKind : char {
  CASH_EMOTION_SEARCH_PACK_BASIC = 1,
  CASH_EMOTION_SEARCH_PACK_OWNED = 2,
  CASH_EMOTION_SEARCH_PACK_UNOWNED = 3,
};

enum CashEmotionSaleBadgeKind : char {
  CASH_EMOTION_SALE_BADGE_NONE = 0,
  CASH_EMOTION_SALE_BADGE_ACCOUNT = 1,
  CASH_EMOTION_SALE_BADGE_CHARACTER = 2,
};

enum CashEmotionTab : char {
  CASH_EMOTION_TAB_NONE = 0,
  CASH_EMOTION_TAB_BASIC = 1,
  CASH_EMOTION_TAB_PURCHASED = 2,
  CASH_EMOTION_TAB_UNPURCHASED = 3,
  CASH_EMOTION_TAB_SEARCH = 4,
};
}

extern "C" long long _Xtime_get_ticks();

class UICashEmotionPack_Purchase : public UICashEmotionPack {
public:
  explicit __declspec(noinline) UICashEmotionPack_Purchase();
  ~UICashEmotionPack_Purchase() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  void UpdateExpiry(Timestamp* expiry) override;
  void ShowExpiry(__time32_t expiry) override;
  int SetPack(int packId, bool showTooltip, bool hoverable) override;

protected:
  /* 00E0 */ ICashEmotionAction* m_selectAction;
  /* 00E4 */ ICashEmotionAction* m_purchaseAction;
};

class UICashEmotionPack_Search : public UICashEmotionPack {
public:
  // INLINED
  explicit UICashEmotionPack_Search() : UICashEmotionPack() {
  }
  ~UICashEmotionPack_Search() override;
  void Paint() override;

  int SetResults(const char* title, const std::vector<std::pair<int, int>>& results);
};

class UICashEmotionPack_Search_Normal : public UICashEmotionPack_Search {
public:
  UICashEmotionPack_Search_Normal();
  ~UICashEmotionPack_Search_Normal() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

protected:
  /* 00E0 */ ICashEmotionAction* m_action;
};

class UICashEmotionPack_Search_UnPurchased : public UICashEmotionPack_Search {
public:
  explicit __declspec(noinline) UICashEmotionPack_Search_UnPurchased();
  ~UICashEmotionPack_Search_UnPurchased() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

protected:
  /* 00E0 */ ICashEmotionAction* m_action;
};

class UICashEmotionPack_Unpurchase : public UICashEmotionPack {
  friend class UICashEmotionListChildWnd_UnPurchased;

public:
  explicit __declspec(noinline) UICashEmotionPack_Unpurchase();
  ~UICashEmotionPack_Unpurchase() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnDblClk(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  int SetPack(int packId, bool showTooltip, bool hoverable) override;

  void Select();
  __declspec(noinline) void SetPressed(bool pressed, bool force);

protected:
  /* 00E0 */ bool m_pressed;
  /* 00E4 */ std::string priceText;
};

class UICashEmotionScrollBar : public UIScrollBar {
public:
  __declspec(noinline) explicit UICashEmotionScrollBar();
  ~UICashEmotionScrollBar() override;

  void Paint() override;

  void SetDisabled(bool disabled);

protected:
  /* 00B4 */ bool m_disabled;
};

class UICashEmotionScrollWnd : public UIScrollWnd {
public:
  __declspec(noinline) UICashEmotionScrollWnd(int width, int height, unsigned char cached);
  ~UICashEmotionScrollWnd() override;
  void OnCreate(int width, int height) override;
  void UpdateScrollRange() override;

  void Create(int width, int height);
  void AddChild(UIWindow* child);
  void UpdateScrollBars();
};

class UICashEmotionListChildWnd_Abstract : public UICashEmotionScrollWnd {
public:
  __declspec(noinline) UICashEmotionListChildWnd_Abstract(int width, int height, unsigned char cached);
  // OFFSET: 0x007C3800
  // FUNCTION: fn_52466
  ~UICashEmotionListChildWnd_Abstract() override {
  }
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  virtual void Refresh(const char* filter) = 0;
  virtual const char* Filter() = 0;
};

class UICashEmotionListChildWnd_Basic : public UICashEmotionListChildWnd_Abstract {
public:
  __declspec(noinline) UICashEmotionListChildWnd_Basic(int width, int height, unsigned char cached);
  ~UICashEmotionListChildWnd_Basic() override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void Refresh(const char* filter) override;
  const char* Filter() override;

  void Create(int width, int height);

protected:
  /* 00B0 */ std::vector<UICashEmotionPiece*> m_items;
  /* 00BC */ ICashEmotionAction* m_selectAction;
  /* 00C0 */ ICashEmotionAction* m_playAction;
};

class UICashEmotionListChildWnd_Purchase : public UICashEmotionListChildWnd_Abstract {
public:
  __declspec(noinline) UICashEmotionListChildWnd_Purchase(int width, int height);
  ~UICashEmotionListChildWnd_Purchase() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void Refresh(const char* filter) override;
  const char* Filter() override;

  void Create(int width, int height);
  UICashEmotionPack* FindPack(std::list<UICashEmotionPack*>& packs, int packId);
  __declspec(noinline) void UpdateExpiry(int packId, Timestamp* expiry);

protected:
  /* 00B0 */ std::vector<UICashEmotionPack*> m_items;
  /* 00BC */ ICashEmotionAction* playAction;
  /* 00C0 */ std::string m_filter;
};

class UICashEmotionListChildWnd_Search : public UICashEmotionListChildWnd_Abstract {
public:
  __declspec(noinline) UICashEmotionListChildWnd_Search(int width, int height);
  ~UICashEmotionListChildWnd_Search() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void Refresh(const char* filter) override;
  const char* Filter() override;

  void Create(int width, int height);
  void AddResults(char type, const std::vector<std::pair<int, int>>& results, int& y);

protected:
  /* 00B0 */ std::vector<UICashEmotionPack_Search*> m_items;
  /* 00BC */ ICashEmotionAction* m_action;
  /* 00C0 */ std::string m_filter;
};

class UICashEmotionListChildWnd_UnPurchased : public UICashEmotionListChildWnd_Abstract {
public:
  __declspec(noinline) UICashEmotionListChildWnd_UnPurchased(int width, int height);
  ~UICashEmotionListChildWnd_UnPurchased() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void Refresh(const char* filter) override;
  const char* Filter() override;

  void Create(int width, int height);
  UICashEmotionPack_Unpurchase* FindPack(std::list<UICashEmotionPack_Unpurchase*>& packs, int packId);
  __declspec(noinline) void UpdateExpiry(int packId, Timestamp* expiry);
  void SelectPack(int packId);

protected:
  /* 00B0 */ std::vector<UICashEmotionPack_Unpurchase*> m_items;
  /* 00BC */ std::string m_filter;
};

#pragma pack(push, 1)
struct CashEmotionPurchasePacket {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::uint16_t packId;
  /* 0004 */ std::uint16_t itemId;
  /* 0006 */ std::uint8_t price;
};
#pragma pack(pop)

static_assert(sizeof(CashEmotionPurchasePacket) == 7);

class UICashEmotionListWnd : public UIFrameWnd {
public:
  UICashEmotionListWnd();
  ~UICashEmotionListWnd() override;
  void StoreInfo() override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  UIBitmapButton* CreateButton(int x, int y, int width, int height, int id, const char* format, bool hasDisabled);
  void RefreshCurrentList();
  __declspec(noinline) void ShowPack(int packId);
  int SendPurchaseRequest();
  void RefreshPackLists();
  __declspec(noinline) void ResetLists();
  int SetPeriod(int packId);
  void SetTab(char tab);
  // OFFSET: 0x007C87A0
  // FUNCTION: fn_46535
  void SelectTab(char tab) {
    auto found = this->m_tabs.find(tab);
    if (this->m_tabs.end() != found) {
      this->SendMsg(found->second, UM_COMMAND, ID_RADIOBTN, 0, 0, 0);
    }
  }
  void StartExpirySchedule();
  __declspec(noinline) void UpdateExpiry(int packId, Timestamp* expiry);
  __declspec(noinline) void RefreshSelection();
  __declspec(noinline) void RestartExpirySchedule();

  void SetSearchDisabled(bool disabled);
  const char* SearchText();
  void SetSearchText(const char* text);
  void EnableBuyButton(int enabled);
  void StopExpirySchedule();
  void UpdateSaleExpiry(int packId, Timestamp* expiry);

protected:
  /* 00B4 */ CashEmotionListWndInfo* m_placement;
  /* 00B8 */ UICashEmotionListChildWnd_Basic* m_basicList;
  /* 00BC */ UICashEmotionListChildWnd_Purchase* m_purchaseList;
  /* 00C0 */ UICashEmotionListChildWnd_UnPurchased* m_unpurchasedList;
  /* 00C4 */ UICashEmotionListChildWnd_Search* m_searchList;
  /* 00C8 */ std::map<char, UIWindow*> m_tabs;
  /* 00D0 */ char m_tab;
  /* 00D4 */ UIBitmapButton* m_backButton;
  /* 00D8 */ UIEditCtrl* m_searchEdit;
  /* 00DC */ UIBitmapButton* m_searchButton;
  /* 00E0 */ UIBitmapButton* m_shortcutButton;
  /* 00E4 */ UIBitmapButton* m_buyButton;
  /* 00E8 */ UICashEmotionListChildWnd_Abstract* m_currentList;
  /* 00EC */ UIStaticText* m_period;
};

class UICashEmotionMiniWnd : public UIWindow {
public:
  UICashEmotionMiniWnd();
  ~UICashEmotionMiniWnd() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  __declspec(noinline) void Select(CashEmotionCommand* command);
  void Previous();
  void Refresh(int first);
  void Next();
  void SetIndex(int index);
  __forceinline void Activate(CashEmotionData* data);
  __forceinline void SetPiece(UICashEmotionPiece* piece, int index);

  CashEmotionData* GetSelectedEmotion();
  void EnablePrevious(int enabled);
  void EnableNext(int enabled);

protected:
  /* 007C */ CashEmotionCommand* m_selected;
  /* 0080 */ std::array<UICashEmotionPiece*, 3> m_pieces;
  /* 008C */ UIBitmapButton* m_previous;
  /* 0090 */ UIBitmapButton* m_next;
  /* 0094 */ ICashEmotionAction* m_action;
  /* 0098 */ int m_page;
  /* 009C */ int m_selectedIndex;
};

// OFFSET: 0x007C37A0
// FUNCTION: fn_09340
UICashEmotionListChildWnd_Abstract::UICashEmotionListChildWnd_Abstract(int width, int height, unsigned char cached)
    : UICashEmotionScrollWnd(width, height, cached) {
}

// OFFSET: 0x007C3990
// FUNCTION: fn_09343
__declspec(noinline) void UICashEmotionScrollWnd::UpdateScrollBars() {
  const int width = this->geometry.width;
  const int height = this->geometry.height;

  if (this->horizontalBar) {
    this->RemoveChild(this->horizontalBar, 0);
    UIWindow::AddChild(this->horizontalBar);
  } else {
    this->horizontalBar = new (std::nothrow) UICashEmotionScrollBar();
    if (this->horizontalBar) {
      this->horizontalBar->Configure(0, height - this->scrollBarHeight - 2, 0, width);
      UIWindow::AddChild(this->horizontalBar);
    }
  }

  if (this->scrollBar) {
    this->RemoveChild(this->scrollBar, 0);
    UIWindow::AddChild(this->scrollBar);
  } else {
    this->scrollBar = new (std::nothrow) UICashEmotionScrollBar();
    if (this->scrollBar) {
      this->scrollBar->Configure(width - this->scrollBarWidth - 2, 0, 1, height);
      UIWindow::AddChild(this->scrollBar);
    }
  }

  this->UpdateScrollRange();
  this->Invalidate();
}

// OFFSET: 0x007C3AD0
// FUNCTION: fn_09344
void UICashEmotionListChildWnd_Abstract::OnWheel(int delta) {
  if (this->wheelScroll == 1) {
    UIWindow* scrollBar = this->scrollBar;
    if (delta < 0) {
      this->SendMsg(scrollBar, UM_SCROLLVERT, 15, 0, 0, 0);
      return;
    }
    this->SendMsg(scrollBar, UM_SCROLLVERT, -15, 0, 0, 0);
  }
}

// OFFSET: 0x007C3B10
// FUNCTION: fn_09345
int UICashEmotionListChildWnd_Abstract::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_SCROLLVERT:
    this->scrollPosition += argument1;
    if (this->scrollPosition < 0) {
      this->scrollPosition = 0;
    }
    if (this->scrollPosition > this->contentHeight - this->viewHeight) {
      this->scrollPosition = this->contentHeight - this->viewHeight;
    }
    this->scrollBar->SetPosition(this->scrollPosition);
    this->scrollBar->Invalidate();
    this->SendMsg(sender, UM_REFRESH, 0, 0, 0, 0);
    break;
  case UM_REFRESH:
    this->Invalidate();
    if (this->parent) {
      this->parent->SendMsg(sender, UM_REFRESH, 0, 0, 0, 0);
    }
    break;
  default:
    return UIScrollWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
  return 0;
}

// OFFSET: 0x007C3D60
// FUNCTION: fn_09347
UICashEmotionListChildWnd_Basic::UICashEmotionListChildWnd_Basic(int width, int height, unsigned char cached)
    : UICashEmotionListChildWnd_Abstract(width, height, cached) {
  this->m_selectAction = new (std::nothrow) CCashEmotionAction_Play();
  this->m_playAction = new (std::nothrow) CCashEmotionAction_Register();
  static_cast<UIWindow*>(this)->OnCreate(width, height);
}

// INLINED
template <class T>
static void SafeDelete(T*& pointer) {
  delete pointer;
  pointer = nullptr;
}

// OFFSET: 0x007C3EE0
// FUNCTION: fn_51114
UICashEmotionListChildWnd_Basic::~UICashEmotionListChildWnd_Basic() {
  this->m_items.clear();
  SafeDelete(this->m_selectAction);
  SafeDelete(this->m_playAction);
}

// OFFSET: 0x007C40F0
// FUNCTION: fn_52087
void UICashEmotionListChildWnd_Basic::Create(int width, int height) {
  this->OnCreate(width, height);
}

// OFFSET: 0x007C4100
// FUNCTION: fn_09351
const char* UICashEmotionListChildWnd_Basic::Filter() {
  return nullptr;
}

// OFFSET: 0x007C4110
// FUNCTION: fn_09352
__declspec(noinline) void UICashEmotionListChildWnd_Basic::Refresh(const char* filter) {
  for (UICashEmotionPiece* item : this->m_items) {
    this->RemoveChild(item, 0);
  }
  this->scrollPosition = 0;
  this->horizontalScrollPosition = 0;

  const int packId = g_cashEmotionMgr->BasePackId();
  std::vector<int> emotions = g_cashEmotionMgr->FindBaseEmotions(filter);
  int x = 15;
  int y = 4;
  std::vector<UICashEmotionPiece*> recycled(this->m_items);
  this->m_items.clear();

  CashEmotionTable* table = g_cashEmotionMgr->GetBasePackEmotions();
  int index = 0;
  for (int emotionId : emotions) {
    auto it = table->find(emotionId);
    if (table->end() == it) {
      continue;
    }

    UICashEmotionPiece* piece;
    if (!recycled.empty()) {
      piece = recycled.back();
      recycled.pop_back();
    } else {
      piece = new (std::nothrow) UICashEmotionPiece();
      if (!piece) {
        continue;
      }
      piece->SetSize(40, 40);
    }

    piece->Set(packId, emotionId, false, true, false);
    piece->Move(x, y);
    this->AddChild(piece);
    if (index % 5 == 4) {
      x = 15;
      y += 47;
    } else {
      x += 47;
    }
    ++index;
    this->m_items.push_back(piece);
  }

  for (UICashEmotionPiece* item : recycled) {
    delete item;
  }
  recycled.clear();
  this->UpdateScrollBars();
}

// OFFSET: 0x007C4440
// FUNCTION: fn_09353
void UICashEmotionListChildWnd_Basic::OnCreate(int, int) {
  this->Refresh(nullptr);
}

// OFFSET: 0x007C4450
// FUNCTION: fn_09354
void UICashEmotionListChildWnd_Basic::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x007C4460
// FUNCTION: fn_09355
void UICashEmotionListChildWnd_Basic::OnProcess() {
  for (UICashEmotionPiece* item : this->m_items) {
    if (item->geometry.visible) {
      item->OnProcess();
    }
  }
}

// OFFSET: 0x007C4490
// FUNCTION: fn_09356
int UICashEmotionListChildWnd_Basic::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  ICashEmotionAction* action;
  switch (message) {
  case UM_CASH_EMOTION_ACTIVATE:
    action = this->m_playAction;
    break;
  case UM_CASH_EMOTION_SELECT:
    action = this->m_selectAction;
    break;
  default:
    return UICashEmotionListChildWnd_Abstract::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
  if (action) {
    action->Execute(argument1, argument2);
  }
  return 0;
}

// OFFSET: 0x007C4810
// FUNCTION: fn_09362
UICashEmotionListChildWnd_Purchase::UICashEmotionListChildWnd_Purchase(int width, int height)
    : UICashEmotionListChildWnd_Abstract(width, height, 0) {
  this->playAction = new (std::nothrow) CCashEmotionAction_Play();
  static_cast<UIWindow*>(this)->OnCreate(width, height);
}

// OFFSET: 0x007C4AD0
// FUNCTION: fn_09364
__declspec(noinline) UICashEmotionListChildWnd_Purchase::~UICashEmotionListChildWnd_Purchase() {
  delete this->playAction;
  this->playAction = nullptr;
  this->m_items.clear();
}

// OFFSET: 0x007C4CC0
// FUNCTION: fn_52093
void UICashEmotionListChildWnd_Purchase::Create(int width, int height) {
  this->OnCreate(width, height);
}

// OFFSET: 0x007C4CD0
// FUNCTION: fn_52096
UICashEmotionPack* UICashEmotionListChildWnd_Purchase::FindPack(std::list<UICashEmotionPack*>& packs, int packId) {
  auto it = std::find_if(packs.begin(), packs.end(), [packId](UICashEmotionPack* item) { return packId == item->packId; });
  return it != packs.end() ? *it : nullptr;
}

// OFFSET: 0x007C4D10
// FUNCTION: fn_09366
const char* UICashEmotionListChildWnd_Purchase::Filter() {
  return this->m_filter.c_str();
}

// OFFSET: 0x007C4D30
// FUNCTION: fn_09367
__declspec(noinline) void UICashEmotionListChildWnd_Purchase::Refresh(const char* filter) {
  if (!filter) {
    this->m_filter = "";
  } else {
    this->m_filter = filter;
  }
  for (UICashEmotionPack* item : this->m_items) {
    this->RemoveChild(item, 0);
  }
  int y = 0;
  this->scrollPosition = 0;
  this->horizontalScrollPosition = 0;

  std::list<UICashEmotionPack*> unused(this->m_items.begin(), this->m_items.end());
  this->m_items.clear();

  std::vector<int> packs = g_cashEmotionMgr->SortOwnedPacks(filter);
  std::string expiryFormat = g_simpleStringMgr->GetString("EMSG_EMOTION_USEABLE_EXPIRE_TIME");
  for (int packId : packs) {
    CashEmotionPack* info = g_cashEmotionMgr->GetPack(packId);
    if (!info || !g_cashEmotionMgr->GetPackEmotionTable(packId)) {
      continue;
    }

    int height;
    UICashEmotionPack* pack = this->FindPack(unused, packId);
    if (pack) {
      unused.remove(pack);
      height = pack->geometry.height;
    } else {
      pack = new (std::nothrow) UICashEmotionPack_Purchase();
      if (!pack) {
        continue;
      }
      pack->SetSize(243, 159);
      height = pack->SetPack(packId, true, true);
    }

    pack->SetSaleBadge(info->saleBadge);
    Timestamp* expiry = g_cashEmotionMgr->FindExpiry(packId);
    if (expiry) {
      pack->SetTitle(expiryFormat.c_str());
      pack->UpdateExpiry(expiry);
    } else {
      pack->SetTitle(nullptr);
    }
    pack->m_limited = g_cashEmotionMgr->GetPackPeriod(packId) > 0;
    pack->Move(9, y);
    y += height;
    this->AddChild(pack);
    this->m_items.push_back(pack);
  }

  for (UICashEmotionPack* item : unused) {
    delete item;
  }
  unused.clear();
  this->UpdateScrollBars();
}

// OFFSET: 0x007C5290
// FUNCTION: fn_09368
void UICashEmotionListChildWnd_Purchase::OnCreate(int, int) {
  this->Refresh(nullptr);
}

// OFFSET: 0x007C52A0
// FUNCTION: fn_09369
void UICashEmotionListChildWnd_Purchase::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x007C52B0
// FUNCTION: fn_09370
int UICashEmotionListChildWnd_Purchase::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (message != UM_CASH_EMOTION_ACTIVATE) {
    return UICashEmotionListChildWnd_Abstract::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
  if (this->playAction) {
    this->playAction->Execute(argument1, argument2);
  }
  return 0;
}

// OFFSET: 0x007C52F0
// FUNCTION: fn_09371
void UICashEmotionListChildWnd_Purchase::UpdateExpiry(int packId, Timestamp* expiry) {
  auto it = this->m_items.begin();
  for (; it != this->m_items.end(); ++it) {
    if (packId == (*it)->packId) {
      break;
    }
  }

  if (this->m_items.end() != it) {
    (*it)->UpdateExpiry(expiry);
  }
}

// OFFSET: 0x007C5590
// FUNCTION: fn_09375
UICashEmotionListChildWnd_Search::UICashEmotionListChildWnd_Search(int width, int height)
    : UICashEmotionListChildWnd_Abstract(width, height, 0) {
  this->m_action = new (std::nothrow) CCashEmotionAction_Play();
  static_cast<UIWindow*>(this)->OnCreate(width, height);
}

// OFFSET: 0x007C5720
// FUNCTION: fn_09377
__declspec(noinline) UICashEmotionListChildWnd_Search::~UICashEmotionListChildWnd_Search() {
  delete this->m_action;
  this->m_action = nullptr;
  this->m_items.clear();
}

// OFFSET: 0x007C5970
// FUNCTION: fn_52100
void UICashEmotionListChildWnd_Search::Create(int width, int height) {
  this->OnCreate(width, height);
}

// OFFSET: 0x007C5980
// FUNCTION: fn_09380
const char* UICashEmotionListChildWnd_Search::Filter() {
  return this->m_filter.c_str();
}

// OFFSET: 0x007C59A0
// FUNCTION: fn_09381
__declspec(noinline) void UICashEmotionListChildWnd_Search::AddResults(char type, const std::vector<std::pair<int, int>>& results, int& y) {
  UICashEmotionPack_Search* pack;
  if (type == CASH_EMOTION_SEARCH_PACK_UNOWNED) {
    pack = new (std::nothrow) UICashEmotionPack_Search_UnPurchased();
  } else {
    pack = new (std::nothrow) UICashEmotionPack_Search();
  }
  if (!pack) {
    return;
  }

  pack->SetSize(243, 135);
  const char* title = nullptr;
  if (type == CASH_EMOTION_SEARCH_PACK_BASIC) {
    title = g_simpleStringMgr->GetString("EMSG_SEARCH_WND_BASIC_TITLE");
  } else if (type == CASH_EMOTION_SEARCH_PACK_OWNED) {
    title = g_simpleStringMgr->GetString("EMSG_SEARCH_WND_PURCHASE_TITLE");
  } else if (type == CASH_EMOTION_SEARCH_PACK_UNOWNED) {
    title = g_simpleStringMgr->GetString("EMSG_SEARCH_WND_UNPURCHASED_TITLE");
  }
  const int height = pack->SetResults(title, results);
  pack->Resize(243, height);
  pack->Move(9, y);
  y += height;

  this->AddChild(pack);
  this->m_items.push_back(pack);
}

// OFFSET: 0x007C5B10
// FUNCTION: fn_09382
__declspec(noinline) void UICashEmotionListChildWnd_Search::Refresh(const char* filter) {
  g_windowMgr.ClearPreviousMouseWnd();
  this->m_items.clear();
  this->Clear();
  this->horizontalBar = nullptr;
  this->scrollBar = nullptr;
  if (filter && std::strlen(filter) >= 1) {
    this->m_filter = filter;
  } else {
    this->m_filter.assign("", 0);
  }

  int y = 0;
  std::vector<std::pair<int, int>> basePack;
  std::vector<std::pair<int, int>> ownedPacks;
  std::vector<std::pair<int, int>> otherPacks;
  g_cashEmotionMgr->Search(filter, basePack, ownedPacks, otherPacks);
  if (!basePack.empty() || !ownedPacks.empty() || !otherPacks.empty()) {
    this->AddResults(CASH_EMOTION_SEARCH_PACK_BASIC, basePack, y);
    this->AddResults(CASH_EMOTION_SEARCH_PACK_OWNED, ownedPacks, y);
    this->AddResults(CASH_EMOTION_SEARCH_PACK_UNOWNED, otherPacks, y);
  }
  this->UpdateScrollBars();
}

// OFFSET: 0x007C5D80
// FUNCTION: fn_09383
void UICashEmotionListChildWnd_Search::OnCreate(int, int) {
  this->Refresh(nullptr);
}

// OFFSET: 0x007C5D90
// FUNCTION: fn_09384
void UICashEmotionListChildWnd_Search::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x007C5DA0
// FUNCTION: fn_09385
int UICashEmotionListChildWnd_Search::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (message != UM_CASH_EMOTION_ACTIVATE) {
    return UICashEmotionListChildWnd_Abstract::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
  if (this->m_action) {
    this->m_action->Execute(argument1, argument2);
  }
  return 0;
}

// OFFSET: 0x007C62C0
// FUNCTION: fn_49331
__declspec(noinline) UICashEmotionListChildWnd_UnPurchased::~UICashEmotionListChildWnd_UnPurchased() {
  this->m_items.clear();
}

// OFFSET: 0x007C6030
// FUNCTION: fn_09389
UICashEmotionListChildWnd_UnPurchased::UICashEmotionListChildWnd_UnPurchased(int width, int height)
    : UICashEmotionListChildWnd_Abstract(width, height, 0) {
  static_cast<UIWindow*>(this)->OnCreate(width, height);
}

// OFFSET: 0x007C64D0
// FUNCTION: fn_52307
void UICashEmotionListChildWnd_UnPurchased::Create(int width, int height) {
  this->OnCreate(width, height);
}

// OFFSET: 0x007C64E0
// FUNCTION: fn_52308
UICashEmotionPack_Unpurchase* UICashEmotionListChildWnd_UnPurchased::FindPack(std::list<UICashEmotionPack_Unpurchase*>& packs, int packId) {
  auto it = std::find_if(packs.begin(), packs.end(), [packId](UICashEmotionPack_Unpurchase* item) { return item->packId == packId; });
  return it != packs.end() ? *it : nullptr;
}

// OFFSET: 0x007C6520
// FUNCTION: fn_09392
const char* UICashEmotionListChildWnd_UnPurchased::Filter() {
  return this->m_filter.c_str();
}

// OFFSET: 0x007C6540
// FUNCTION: fn_09393
__declspec(noinline) void UICashEmotionListChildWnd_UnPurchased::Refresh(const char* filter) {
  if (!filter) {
    this->m_filter = "";
  } else {
    this->m_filter = filter;
  }
  for (UICashEmotionPack_Unpurchase* item : this->m_items) {
    this->RemoveChild(item, 0);
  }
  int y = 0;
  this->scrollPosition = 0;
  this->horizontalScrollPosition = 0;

  std::list<UICashEmotionPack_Unpurchase*> unused(this->m_items.begin(), this->m_items.end());
  this->m_items.clear();

  std::string endFormat = g_simpleStringMgr->GetString("EMSG_EMOTION_SALE_END_TIME");
  std::vector<int> packs = g_cashEmotionMgr->SortUnownedPacks(filter);
  for (int packId : packs) {
    CashEmotionPack* info = g_cashEmotionMgr->GetPack(packId);
    if (!info || !g_cashEmotionMgr->GetPackEmotionTable(packId)) {
      continue;
    }

    int height;
    UICashEmotionPack_Unpurchase* pack = this->FindPack(unused, packId);
    if (pack) {
      unused.remove(pack);
      height = pack->geometry.height;
    } else {
      pack = new (std::nothrow) UICashEmotionPack_Unpurchase();
      if (!pack) {
        continue;
      }
      pack->SetSize(243, 159);
      height = pack->SetPack(packId, false, false);
    }

    pack->SetSaleBadge(info->saleBadge);
    const unsigned int endTime = g_cashEmotionMgr->GetPackEndTime(packId);
    if (endTime) {
      pack->SetTitle(endFormat.c_str());
      pack->ShowExpiry(endTime);
    } else {
      pack->SetTitle(nullptr);
    }
    pack->m_limited = g_cashEmotionMgr->GetPackPeriod(packId) > 0;
    pack->Move(9, y);
    y += height;
    this->AddChild(pack);
    this->m_items.push_back(pack);
  }

  for (UICashEmotionPack_Unpurchase* item : unused) {
    delete item;
  }
  unused.clear();
  this->UpdateScrollBars();
}

// OFFSET: 0x007C6AA0
// FUNCTION: fn_09394
void UICashEmotionListChildWnd_UnPurchased::OnCreate(int, int) {
  this->Refresh(nullptr);
}

// OFFSET: 0x007C6AB0
// FUNCTION: fn_09395
void UICashEmotionListChildWnd_UnPurchased::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x007C6480
// FUNCTION: fn_46583
void UICashEmotionListChildWnd_UnPurchased::SelectPack(int packId) {
  for (UICashEmotionPack_Unpurchase* pack : this->m_items) {
    pack->SetPressed(pack->packId == packId, false);
  }
}

// OFFSET: 0x007C6AC0
// FUNCTION: fn_09396
int UICashEmotionListChildWnd_UnPurchased::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (message != UM_CASH_EMOTION_SELECT_PACK) {
    return UICashEmotionListChildWnd_Abstract::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
  if (this->parent) {
    this->parent->SendMsg(sender, UM_TOGGLEPUSH, argument1, 0, 0, 0);
    this->SelectPack(argument1);
  }
  return 0;
}

// OFFSET: 0x007C6B50
// FUNCTION: fn_52366
void UICashEmotionListChildWnd_UnPurchased::UpdateExpiry(int packId, Timestamp* expiry) {
  auto it = this->m_items.begin();
  for (; it != this->m_items.end(); ++it) {
    if (packId == (*it)->packId) {
      break;
    }
  }

  if (this->m_items.end() != it) {
    (*it)->UpdateExpiry(expiry);
  }
}

// OFFSET: 0x007C6CB0
// FUNCTION: fn_09401
UICashEmotionListWnd::UICashEmotionListWnd()
    : UIFrameWnd(0), m_placement(nullptr), m_basicList(nullptr), m_purchaseList(nullptr), m_unpurchasedList(nullptr), m_searchList(nullptr),
      m_tab(0), m_backButton(nullptr), m_searchEdit(nullptr), m_searchButton(nullptr), m_shortcutButton(nullptr), m_buyButton(nullptr), m_currentList(nullptr),
      m_period(nullptr) {
}

// OFFSET: 0x007C6FD0
// FUNCTION: fn_49330
// OFFSET: 0x007C70D0
// FUNCTION: fn_09404
UICashEmotionListWnd::~UICashEmotionListWnd() {
  g_cashEmotionMgr->selectedPackId = -1;
  g_timeScheduler->RemoveSchedulesByKey(7);
}

// OFFSET: 0x007C7170
// FUNCTION: fn_46584
void UICashEmotionListWnd::SetSearchDisabled(bool disabled) {
  if (this->m_searchEdit) {
    if (g_windowMgr.GetHoverWindow() == this->m_searchEdit) {
      g_windowMgr.SetFocus(nullptr);
    }

    this->m_searchEdit->OnFinishEdit(0);
    UIEditCtrl* edit = this->m_searchEdit;
    edit->disabled = disabled;
    edit->Invalidate();
    if (disabled) {
      this->m_searchEdit->SetText("");
    }
  }

  if (UIBitmapButton* backButton = this->m_backButton) {
    backButton->SetDisabled(disabled);
    backButton->Invalidate();
  }

  if (UIBitmapButton* searchButton = this->m_searchButton) {
    searchButton->SetDisabled(disabled);
    searchButton->Invalidate();
  }
}

// OFFSET: 0x007C7220
// FUNCTION: fn_52408
const char* UICashEmotionListWnd::SearchText() {
  if (!this->m_searchEdit) {
    return nullptr;
  }

  return this->m_searchEdit->Text();
}

// OFFSET: 0x007C7240
// FUNCTION: fn_09405
UIBitmapButton* UICashEmotionListWnd::CreateButton(int x, int y, int width, int height, int id, const char* format, bool hasDisabled) {
  UIBitmapButton* button = new (std::nothrow) UIBitmapButton();
  if (!button) {
    return nullptr;
  }
  button->SetBitmap(FormatOwnedString(format, "normal").c_str(), 0, 0);
  button->SetBitmap(FormatOwnedString(format, "over").c_str(), 1, 0);
  button->SetBitmap(FormatOwnedString(format, "press").c_str(), 2, 0);
  if (hasDisabled == true) {
    std::string name = Resolve(FormatOwnedString(format, "disable").c_str());
    if (ResourceMgr::Instance().Load(name)) {
      button->SetBitmap(name.c_str(), 3, 0);
    }
  }
  button->SetSize(width, height);
  button->Move(x, y);
  button->SetId(id);
  this->AddChild(button);
  return button;
}

// OFFSET: 0x007C74D0
// FUNCTION: fn_09406
void UICashEmotionListWnd::OnCreate(int width, int height) {
  this->AddCloseButton("Alt+L", 0);
  if (UIBitmapButton* base = this->AddBaseButton()) {
    base->Move(32, 3);
  }

  const char* const tabs[] = {
    "유저인터페이스\\cashemotion\\tap_basic_%s.bmp",
    "유저인터페이스\\cashemotion\\tap_bought_%s.bmp",
    "유저인터페이스\\cashemotion\\tap_unbought_%s.bmp",
    "유저인터페이스\\cashemotion\\tap_search_%s.bmp",
  };
  int x = 46;
  for (int index = 0; index < 4; ++index) {
    UIBmpRadioBtn2* tab = new (std::nothrow) UIBmpRadioBtn2();
    if (!tab) {
      continue;
    }

    const char* format = tabs[index];
    std::string normal = FormatOwnedString(format, "normal");
    tab->SetBitmap(normal.c_str(), 0);
    tab->SetBitmap(FormatOwnedString(format, "normal").c_str(), 1);
    tab->SetBitmap(FormatOwnedString(format, "press").c_str(), 2);
    tab->SetBitmap(FormatOwnedString(format, "disable").c_str(), 3);
    tab->Move(0, x);

    const char id = static_cast<char>(index + 1);
    tab->SendMsg(this, UM_SETSTATE, id == 1, 0, 0, 0);
    this->AddChild(tab);
    this->m_tabs.insert(std::make_pair(id, tab));

    if (CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(normal.c_str())))) {
      x += bitmap->image.height;
    }
  }

  this->m_backButton = this->CreateButton(36, 22, 20, 18, ID_BUTTON1, "유저인터페이스\\cashemotion\\btn_arrowback_%s.bmp", false);
  this->m_searchButton = this->CreateButton(221, 22, 26, 18, ID_BUTTON2, "유저인터페이스\\cashemotion\\btn_search_%s.bmp", true);
  this->m_shortcutButton = this->CreateButton(252, 22, 37, 18, ID_CASHEMOTION_SHORTCUT, "유저인터페이스\\cashemotion\\btn_shortui_%s.bmp", false);
  this->m_buyButton = this->CreateButton(247, 355, 42, 20, ID_CASHEMOTION_BUY, "유저인터페이스\\cashemotion\\btn_buy_%s.bmp", true);

  this->m_searchEdit = new (std::nothrow) UIEditCtrl2();
  if (this->m_searchEdit) {
    this->m_searchEdit->SetSize(160, 16);
    this->m_searchEdit->Move(61, 23);
    this->m_searchEdit->maximum = 20;
    this->AddChild(this->m_searchEdit);
  }

  this->m_basicList = new (std::nothrow) UICashEmotionListChildWnd_Basic(271, 303, 0);
  if (this->m_basicList) {
    this->m_basicList->Move(28, 47);
    this->AddChild(this->m_basicList);
  }

  this->m_purchaseList = new (std::nothrow) UICashEmotionListChildWnd_Purchase(271, 303);
  if (this->m_purchaseList) {
    this->m_purchaseList->Move(28, 47);
    this->AddChild(this->m_purchaseList);
  }

  this->m_unpurchasedList = new (std::nothrow) UICashEmotionListChildWnd_UnPurchased(271, 303);
  if (this->m_unpurchasedList) {
    this->m_unpurchasedList->Move(28, 47);
    this->AddChild(this->m_unpurchasedList);
  }

  this->m_searchList = new (std::nothrow) UICashEmotionListChildWnd_Search(271, 303);
  if (this->m_searchList) {
    this->m_searchList->Move(28, 47);
    this->AddChild(this->m_searchList);
  }

  this->SelectTab(CASH_EMOTION_TAB_BASIC);

  this->m_period = new UIStaticText();
  this->m_period->SetSize(200, 14);
  this->m_period->Move(39, 359);
  this->m_period->SetColor(214, 24, 16);
  this->m_period->Show(WINDOW_HIDDEN);
  this->AddChild(this->m_period);

  g_timeScheduler->RemoveSchedulesByKey(7);
  this->StartExpirySchedule();
}

// OFFSET: 0x007C7C20
// FUNCTION: fn_09407
void UICashEmotionListWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  const int width = this->geometry.width - 30;
  const int top = this->DrawTitleBarAt(29, width, false, LookupMessage(MSI_EMOTION_LIST));
  this->DrawPanelBackgroundAt(29, top, width, nullptr);
  this->DrawRectOutline(60, 22, 161, 18, 0xB5B5B5);
  this->FillRegion(29, 46, width, 1, 0xCECECE);
  this->DrawButtonBarAt(2, 29, width, 1);
}

// OFFSET: 0x007C7CC0
// FUNCTION: fn_09410
void UICashEmotionListWnd::OnProcess() {
  if (this->m_currentList) {
    this->m_currentList->OnProcess();
  }
}

// OFFSET: 0x007C7CD0
// FUNCTION: fn_09411
void UICashEmotionListWnd::RefreshCurrentList() {
  if (this->m_currentList) {
    this->m_currentList->Refresh(!this->m_searchEdit ? nullptr : this->m_searchEdit->Text());
  }
}

// OFFSET: 0x007C7D10
// FUNCTION: fn_09412
void UICashEmotionListWnd::ShowPack(int packId) {
  const char* title = g_cashEmotionMgr->GetPackTitle(packId);
  if (!title) {
    return;
  }

  this->SelectTab(CASH_EMOTION_TAB_UNPURCHASED);

  if (this->m_searchEdit) {
    this->m_searchEdit->SetText(title);
  }

  this->RefreshCurrentList();

  if (this->m_searchEdit) {
    this->m_searchEdit->SetText("");
  }

  if (this->m_currentList) {
    this->m_currentList->SendMsg(this, UM_CASH_EMOTION_SELECT_PACK, packId, 0, 0, 0);
  }
}

// OFFSET: 0x007C7E00
// FUNCTION: fn_48883
int UICashEmotionListWnd::SendPurchaseRequest() {
  CashEmotionPurchasePacket packet;
  packet.id = ID_CZ_REQ_BUY_EMOTION_EXPANSION;
  packet.packId = g_cashEmotionMgr->selectedPackId;
  packet.itemId = g_cashEmotionMgr->purchaseItemId;
  packet.price = g_cashEmotionMgr->GetPackPrice(packet.packId);
  GetRagConnection().Send(sizeof(packet), &packet);
  return 0;
}

// OFFSET: 0x007C7E50
// FUNCTION: fn_09413
void UICashEmotionListWnd::RefreshPackLists() {
  if (this->m_purchaseList) {
    this->m_purchaseList->Refresh(this->m_tab == CASH_EMOTION_TAB_PURCHASED && this->m_searchEdit ? this->m_searchEdit->Text() : nullptr);
  }

  if (this->m_unpurchasedList) {
    this->m_unpurchasedList->Refresh(this->m_tab == CASH_EMOTION_TAB_UNPURCHASED && this->m_searchEdit ? this->m_searchEdit->Text() : nullptr);
  }

  if (this->m_searchList) {
    this->m_searchList->Refresh(this->m_tab == CASH_EMOTION_TAB_SEARCH && this->m_searchEdit ? this->m_searchEdit->Text() : nullptr);
  }
}

// OFFSET: 0x007C7F00
// FUNCTION: fn_09414
void UICashEmotionListWnd::ResetLists() {
  if (this->m_searchEdit) {
    this->m_searchEdit->SetText("");
  }

  if (this->m_purchaseList) {
    this->m_purchaseList->Refresh(nullptr);
  }

  if (this->m_unpurchasedList) {
    this->m_unpurchasedList->Refresh(nullptr);
  }

  if (this->m_searchList) {
    this->m_searchList->Refresh(nullptr);
  }
}

// OFFSET: 0x007C7F60
// FUNCTION: fn_09415
int UICashEmotionListWnd::SetPeriod(int packId) {
  if (!this->m_period) {
    return 0;
  }

  const int period = g_cashEmotionMgr->GetPackPeriod(packId);
  if (period > 0) {
    int days = period / 24;
    const std::string text = fmt::format(g_simpleStringMgr->GetString("EMSG_PERIOD_OF_USE"), days);
    this->m_period->SetTextFitted(text.c_str());
    this->m_period->Show(WINDOW_VISIBLE);
  } else {
    this->m_period->Show(WINDOW_HIDDEN);
  }

  return this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
}

// OFFSET: 0x007C80C0
// FUNCTION: fn_09416
void UICashEmotionListWnd::RestartExpirySchedule() {
  g_timeScheduler->RemoveSchedulesByKey(7);
  if (g_cashEmotionMgr->m_expiry.size() != 0) {
    const std::uint64_t now = _Xtime_get_ticks();
    g_timeScheduler->AddSchedule(new CEmotionPurchaseUseableTimeUISchedule(now, 30000, 1));
  }
}

// OFFSET: 0x007C8170
// FUNCTION: fn_09417
int UICashEmotionListWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_DEFPUSH:
    this->RefreshCurrentList();
    break;

  case UM_SETINFO:
    this->m_placement = reinterpret_cast<CashEmotionListWndInfo*>(argument1);
    if (this->m_placement) {
      if (!this->m_placement->IsValid()) {
        this->m_placement->Reset();
      }
      this->Move(this->m_placement->x, this->m_placement->y);
    }
    break;

  case UM_COMMAND:
    switch (argument1) {
    case ID_BUTTON1:
      if (this->m_searchEdit) {
        this->m_searchEdit->SetText("");
      }
      if (this->m_currentList) {
        this->m_currentList->Refresh(nullptr);
      }
      break;

    case ID_BUTTON2:
      this->RefreshCurrentList();
      break;

    case ID_CASHEMOTION_SHORTCUT:
      if (!g_windowMgr.LookupWindow(WID_EMOTIONWND)) {
        g_windowMgr.EnsureWindow(WID_EMOTIONWND);
      } else {
        g_windowMgr.CloseWindow(WID_EMOTIONWND);
      }
      break;

    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_CASHEMOTIONLISTWND);
      break;

    case ID_RADIOBTN: {
      std::map<char, UIWindow*>::iterator current;
      const char tab = this->m_tab;
      if (tab != CASH_EMOTION_TAB_NONE) {
        current = this->m_tabs.find(tab);
        if (current == this->m_tabs.end() || sender == current->second) {
          break;
        }
      }

      char selected = 0;
      for (auto it = this->m_tabs.begin(), end = this->m_tabs.end(); it != end; ++it) {
        const auto tab = *it;
        if (sender == tab.second) {
          tab.second->SendMsg(nullptr, UM_SETSTATE, 1, 0, 0, 0);
          selected = tab.first;
        } else {
          tab.second->SendMsg(nullptr, UM_SETSTATE, 0, 0, 0, 0);
        }
      }
      this->SetTab(selected);
      break;
    }

    case ID_CASHEMOTION_BUY: {
      const int packId = g_cashEmotionMgr->selectedPackId;
      if (packId <= 0) {
        break;
      }

      bool enough;
      if (g_session.IsDoramJob(g_session.GetDisplayJob())) {
        CSkillInfo* skill = g_session.m_skillBundle.Find(SU_BASIC_SKILL);
        enough = skill && skill->level > 0;
      } else {
        CSkillInfo* skill = g_session.m_skillBundle.Find(NV_BASIC);
        enough = skill && skill->level > 1;
      }
      if (enough) {
        const int price = g_cashEmotionMgr->GetPackPrice(packId);
        if (price < 0) {
          break;
        }

        const bool free = price == 0;
        if (!free && g_session.GetInventoryItemCount(g_cashEmotionMgr->purchaseItemId) < price) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_EMOTION_EXPANTION_NOT_ENOUGH_NYANGVINE")), 255, 0, 0, 0);
          break;
        }

        const char* title = g_cashEmotionMgr->GetPackTitle(packId);
        if (!title) {
          break;
        }

        CSimpleStringMgr* strings = g_simpleStringMgr;
        const char* format = strings->GetString(free ? "EMSG_CASH_EMOTION_FREE_PURCHASE_QUESTION" : "EMSG_CASH_EMOTION_PURCHASE_QUESTION");
        if (!format || std::strlen(format) == 0) {
          break;
        }

        std::string text;
        if (free) {
          text = fmt::format(format, title);
        } else {
          text = fmt::format(format, title, price);
        }

        UINormalMB* box = new UINormalMB();
        box->Create(nullptr, text.c_str(), 2, true, nullptr, 280, 128, nullptr);
        box->m_keepOpen = 1;
        g_windowMgr.AddRendered(box);
        if (g_windowMgr.RunModal(box) == ID_YES) {
          CashEmotionPurchasePacket packet;
          packet.id = ID_CZ_REQ_BUY_EMOTION_EXPANSION;
          packet.packId = g_cashEmotionMgr->selectedPackId;
          packet.itemId = g_cashEmotionMgr->purchaseItemId;
          packet.price = g_cashEmotionMgr->GetPackPrice(packet.packId);
          GetRagConnection().Send(sizeof(packet), &packet);
        }
        break;
      }

      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_EMOTION_EXPANTION_NOT_ENOUGH_BASICSKILL_LEVEL")), 255, 0, 0, 0);
      break;
    }
    }
    break;

  case UM_TOGGLEPUSH:
    if (this->m_buyButton) {
      this->m_buyButton->Enable(1);
    }
    g_cashEmotionMgr->selectedPackId = argument1;
    return this->SetPeriod(argument1);

  case UM_REFRESH:
    this->Invalidate();
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x007C8800
// FUNCTION: fn_09418
void UICashEmotionListWnd::SetTab(char tab) {
  if (tab == this->m_tab || tab == CASH_EMOTION_TAB_NONE) {
    return;
  }

  if (tab == CASH_EMOTION_TAB_BASIC) {
    this->m_currentList = this->m_basicList;
  } else if (tab == CASH_EMOTION_TAB_PURCHASED) {
    this->m_currentList = this->m_purchaseList;
  } else if (tab == CASH_EMOTION_TAB_UNPURCHASED) {
    this->m_currentList = this->m_unpurchasedList;
  } else if (tab == CASH_EMOTION_TAB_SEARCH) {
    this->m_currentList = this->m_searchList;
  } else {
    this->m_currentList = nullptr;
  }

  if (this->m_basicList) {
    this->m_basicList->Show(tab == CASH_EMOTION_TAB_BASIC);
  }
  if (this->m_purchaseList) {
    this->m_purchaseList->Show(tab == CASH_EMOTION_TAB_PURCHASED);
  }
  if (this->m_unpurchasedList) {
    this->m_unpurchasedList->Show(tab == CASH_EMOTION_TAB_UNPURCHASED);
  }
  if (this->m_searchList) {
    this->m_searchList->Show(tab == CASH_EMOTION_TAB_SEARCH);
  }

  this->m_tab = tab;
  if (this->m_tab == CASH_EMOTION_TAB_UNPURCHASED) {
    const int packId = g_cashEmotionMgr->selectedPackId;
    if (this->m_buyButton) {
      this->m_buyButton->Enable(packId > 0);
    }
    this->SetPeriod(packId);
  } else {
    if (this->m_buyButton) {
      this->m_buyButton->Enable(0);
    }
    this->SetPeriod(0);
  }

  this->SetSearchDisabled(this->m_currentList == this->m_basicList);

  if (this->m_currentList) {
    const char* filter = this->m_currentList->Filter();
    if (this->m_searchEdit) {
      const char* text = "";
      if (filter) {
        text = filter;
      }
      this->m_searchEdit->SetText(text);
    }
  }
}

// OFFSET: 0x007C89F0
// FUNCTION: fn_52409
void UICashEmotionListWnd::SetSearchText(const char* text) {
  if (this->m_searchEdit) {
    this->m_searchEdit->SetText(text ? text : "");
  }
}

// OFFSET: 0x007C8A20
// FUNCTION: fn_52410
void UICashEmotionListWnd::EnableBuyButton(int enabled) {
  if (this->m_buyButton) {
    this->m_buyButton->Enable(enabled);
  }
}

// OFFSET: 0x007C8A40
// FUNCTION: fn_09419
void UICashEmotionListWnd::StartExpirySchedule() {
  if (g_cashEmotionMgr->m_expiry.size() != 0) {
    const std::uint64_t now = _Xtime_get_ticks();
    g_timeScheduler->AddSchedule(new CEmotionPurchaseUseableTimeUISchedule(now, 30000, 1));
  }
}

// OFFSET: 0x007C8AE0
// FUNCTION: fn_52411
void UICashEmotionListWnd::StopExpirySchedule() {
  g_timeScheduler->RemoveSchedulesByKey(7);
}

// OFFSET: 0x007C8AF0
// FUNCTION: fn_09420
void UICashEmotionListWnd::StoreInfo() {
  if (this->m_placement) {
    this->m_placement->x = this->geometry.x;
    this->m_placement->y = this->geometry.y;
    this->m_placement->width = this->geometry.width;
    this->m_placement->height = this->geometry.height;
  }
}

// OFFSET: 0x007C8B30
// FUNCTION: fn_09421
void UICashEmotionListWnd::UpdateExpiry(int packId, Timestamp* expiry) {
  if (this->m_purchaseList) {
    this->m_purchaseList->UpdateExpiry(packId, expiry);
  }
}

// OFFSET: 0x007C8B50
// FUNCTION: fn_09422
void UICashEmotionListWnd::RefreshSelection() {
  if (this->m_tab == CASH_EMOTION_TAB_UNPURCHASED) {
    const int packId = g_cashEmotionMgr->selectedPackId;
    if (this->m_buyButton) {
      this->m_buyButton->Enable(packId > 0);
    }
    this->SetPeriod(packId);
  } else {
    if (this->m_buyButton) {
      this->m_buyButton->Enable(0);
    }
    this->SetPeriod(0);
  }
}

// OFFSET: 0x007C8BB0
// FUNCTION: fn_52368
void UICashEmotionListWnd::UpdateSaleExpiry(int packId, Timestamp* expiry) {
  if (this->m_unpurchasedList) {
    this->m_unpurchasedList->UpdateExpiry(packId, expiry);
  }
}

// OFFSET: 0x007C8E70
// FUNCTION: fn_09425
UICashEmotionMiniWnd::UICashEmotionMiniWnd()
    : UIWindow(0), m_selected(nullptr), m_previous(nullptr), m_next(nullptr), m_page(0), m_selectedIndex(0) {
  this->m_pieces.fill(nullptr);
  this->m_action = new (std::nothrow) CCashEmotionAction_SelectedUnPurchasedPack;
}

// OFFSET: 0x007C8FD0
// FUNCTION: fn_47485
// OFFSET: 0x007C90B0
// FUNCTION: fn_09427
UICashEmotionMiniWnd::~UICashEmotionMiniWnd() {
  delete this->m_action;
  this->m_action = nullptr;
}

// OFFSET: 0x007C91C0
// FUNCTION: fn_46585
CashEmotionData* UICashEmotionMiniWnd::GetSelectedEmotion() {
  if (!this->m_selected) {
    return nullptr;
  }

  CashEmotionEntry entry = this->m_selected->Get(this->m_selectedIndex);
  return g_cashEmotionMgr->GetEmotionData(entry.packId, entry.emotionId);
}

// OFFSET: 0x007C9140
// FUNCTION: fn_50845
void UICashEmotionMiniWnd::Activate(CashEmotionData* data) {
  if (!data) {
    return;
  }

  int id = data->id;
  if (g_cashEmotionMgr->BasePackId() == id || g_cashEmotionMgr->IsOwnedPack(id)) {
    if (UINewChatWnd* chat = ChatWindow()) {
      if (chat->m_chatEdit) {
        chat->m_chatEdit->SetText(data->name.c_str());
      }
      chat->ShowSuggestions(0);
    }
  } else if (this->m_action) {
    this->m_action->Execute(id, 0);
  }
}

// OFFSET: 0x007C9200
// FUNCTION: fn_09428
void UICashEmotionMiniWnd::Select(CashEmotionCommand* command) {
  this->m_selected = command;
  this->m_page = 0;
  this->m_selectedIndex = 0;
  this->Refresh(0);

  this->EnablePrevious(0);

  if (this->m_selected && this->m_selected->Count() > 3) {
    this->EnableNext(1);
  } else {
    this->EnableNext(0);
  }
}

// OFFSET: 0x007C9290
// FUNCTION: fn_09429
void UICashEmotionMiniWnd::Previous() {
  if (this->m_selectedIndex != 0) {
    this->SetIndex(this->m_selectedIndex - 1);
  }
}

// OFFSET: 0x007C92B0
// FUNCTION: fn_09430
void UICashEmotionMiniWnd::Refresh(int first) {
  this->SetPiece(this->m_pieces[0], first);
  this->SetPiece(this->m_pieces[1], first + 1);
  this->SetPiece(this->m_pieces[2], first + 2);
  this->Invalidate();
}

// OFFSET: 0x007C9410
// FUNCTION: fn_50846
void UICashEmotionMiniWnd::SetPiece(UICashEmotionPiece* piece, int index) {
  if (piece) {
    if (this->m_selected) {
      CashEmotionEntry entry = this->m_selected->Get(index);
      const bool owned = g_cashEmotionMgr->BasePackId() == entry.packId ? true : g_cashEmotionMgr->IsOwnedPack(entry.packId);
      piece->Set(entry.packId, entry.emotionId, false, false, !owned);
    } else {
      piece->Set(-1, -1, false, false, false);
    }
  }
}

// OFFSET: 0x007C94A0
// FUNCTION: fn_09431
void UICashEmotionMiniWnd::OnCreate(int width, int height) {
  int x = 24;
  for (UICashEmotionPiece*& slot : this->m_pieces) {
    UICashEmotionPiece* piece = new (std::nothrow) UICashEmotionPiece();
    slot = piece;
    if (piece) {
      piece->SetSize(42, 42);
      piece->Move(x, 1);
      this->AddChild(piece);
      x += 49;
    }
  }

  this->m_previous = new (std::nothrow) UIBitmapButton();
  if (this->m_previous) {
    this->m_previous->SetBitmap("유저인터페이스\\cashemotion\\btn_arrow_l_normal.bmp", 0, 0);
    this->m_previous->SetBitmap("유저인터페이스\\cashemotion\\btn_arrow_l_over.bmp", 1, 0);
    this->m_previous->SetBitmap("유저인터페이스\\cashemotion\\btn_arrow_l_press.bmp", 2, 0);
    this->m_previous->SetSize(this->m_previous->BitmapWidth(), this->m_previous->BitmapHeight());
    this->m_previous->Move(0, 0);
    this->m_previous->SetId(CASH_EMOTION_MINI_PREVIOUS);
    this->AddChild(this->m_previous);
  }

  this->m_next = new (std::nothrow) UIBitmapButton();
  if (this->m_next) {
    this->m_next->SetBitmap("유저인터페이스\\cashemotion\\bth_arrow_r_normal.bmp", 0, 0);
    this->m_next->SetBitmap("유저인터페이스\\cashemotion\\bth_arrow_r_over.bmp", 1, 0);
    this->m_next->SetBitmap("유저인터페이스\\cashemotion\\bth_arrow_r_press.bmp", 2, 0);
    int buttonWidth = this->m_next->BitmapWidth();
    this->m_next->SetSize(buttonWidth, this->m_next->BitmapHeight());
    this->m_next->Move(this->geometry.width - buttonWidth, 0);
    this->m_next->SetId(CASH_EMOTION_MINI_NEXT);
    this->AddChild(this->m_next);
  }
}

// OFFSET: 0x007C96E0
// FUNCTION: fn_09432
void UICashEmotionMiniWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);

  auto* background = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\cashemotion\\bg_preview.bmp")));
  if (background) {
    this->DrawBitmap(0, 0, background, false);
  }

  if (this->m_selectedIndex == -1) {
    return;
  }

  int slot = this->m_selectedIndex - this->m_page;
  if (slot <= -1) {
    return;
  }

  UICashEmotionPiece* piece = this->m_pieces.at(slot);
  if (!piece) {
    return;
  }

  auto* highlight = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\cashemotion\\bg_preview_select.bmp")));
  if (highlight) {
    this->DrawBitmap(piece->geometry.x - 3, 0, highlight, false);
  }
}

// OFFSET: 0x007C9790
// FUNCTION: fn_09433
void UICashEmotionMiniWnd::Next() {
  if (this->m_selected && this->m_selected->Count() > this->m_selectedIndex + 1) {
    this->SetIndex(this->m_selectedIndex + 1);
  }
}

// OFFSET: 0x007C97C0
// FUNCTION: fn_09434
void UICashEmotionMiniWnd::SetIndex(int index) {
  if (index == this->m_selectedIndex) {
    return;
  }

  this->m_selectedIndex = index;
  if (this->m_selected) {
    bool enable = index > 0 && this->m_selected->Count() > 1;
    this->EnablePrevious(enable);

    enable = this->m_selectedIndex + 1 < this->m_selected->Count() && this->m_selected->Count() > 1;
    this->EnableNext(enable);
  }

  if (this->m_selectedIndex >= this->m_page + 3) {
    this->m_page = this->m_selectedIndex - 2;
    this->Refresh(this->m_page);
  } else if (this->m_selectedIndex < this->m_page) {
    this->m_page = this->m_selectedIndex;
    this->Refresh(this->m_page);
  }

  this->Invalidate();
}

// OFFSET: 0x007C98A0
// FUNCTION: fn_09435
int UICashEmotionMiniWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_REFRESH:
    this->Invalidate();
    break;

  case UM_CASH_EMOTION_ACTIVATE:
    this->Activate(g_cashEmotionMgr->GetEmotionData(argument1, argument2));
    break;

  case UM_COMMAND:
    switch (argument1) {
    case CASH_EMOTION_MINI_PREVIOUS:
      this->Previous();
      return 0;
    case CASH_EMOTION_MINI_NEXT:
      this->Next();
      break;
    }
    break;

  case UM_CASH_EMOTION_KEY:
    switch (argument1) {
    case VK_RETURN:
      if (this->m_selected) {
        CashEmotionEntry selected = this->m_selected->Get(this->m_selectedIndex);
        this->Activate(g_cashEmotionMgr->GetEmotionData(selected.packId, selected.emotionId));
      }
      break;
    case VK_LEFT:
      this->Previous();
      break;
    case VK_RIGHT:
      this->Next();
      break;
    default:
      break;
    }
    break;

  default:
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x007C9AF0
// FUNCTION: fn_46586
void UICashEmotionMiniWnd::EnablePrevious(int enabled) {
  if (this->m_previous) {
    this->m_previous->Enable(enabled);
  }
}

// OFFSET: 0x007C9B10
// FUNCTION: fn_46587
void UICashEmotionMiniWnd::EnableNext(int enabled) {
  if (this->m_next) {
    this->m_next->Enable(enabled);
  }
}

// OFFSET: 0x007C9C40
// FUNCTION: fn_09438
UICashEmotionPack::UICashEmotionPack()
    : UIWindow(0), packTitleText(nullptr), m_titleText(nullptr), packId(-1), m_limited(false) {
}

// OFFSET: 0x007C9D60
// FUNCTION: fn_09439
UICashEmotionPack::~UICashEmotionPack() {
  this->m_pieces.clear();
}

// OFFSET: 0x007C9EB0
// FUNCTION: fn_09441
void UICashEmotionPack::ShowExpiry(__time32_t value) {
  if (!this->m_titleText || this->m_title.empty()) {
    return;
  }

  Timestamp expiry(value);
  int minute = expiry.Minute();
  int hour = expiry.Hour();
  int day = expiry.Day();
  int month = expiry.Month();
  int year = expiry.Year();
  std::string text = fmt::format(this->m_title, year, month, day, hour, minute);
  this->m_titleText->SetTextFitted(text.c_str());
}

// OFFSET: 0x007C9FE0
// FUNCTION: fn_09442
void UICashEmotionPack::UpdateExpiry(Timestamp* expiry) {
  if (!expiry || !this->m_titleText || this->m_title.empty()) {
    return;
  }

  int minute = expiry->Minute();
  int hour = expiry->Hour();
  int day = expiry->Day();
  int month = expiry->Month();
  int year = expiry->Year();
  std::string text = fmt::format(this->m_title, year, month, day, hour, minute);
  this->m_titleText->SetTextFitted(text.c_str());
}

// OFFSET: 0x007CA100
// FUNCTION: fn_09443
__declspec(noinline) std::string UICashEmotionPack::GetPriceText(int packId) {
  const int price = g_cashEmotionMgr->GetPackPrice(packId);
  if (price > 0) {
    const char* format = g_simpleStringMgr->GetString("EMSG_PURCHASE_PRICE");
    if (format) {
      return fmt::format(format, price);
    }

    return std::to_string(price);
  }

  if (price == 0) {
    const char* text = g_simpleStringMgr->GetString("EMSG_PURCHASE_FREE_PRICE");
    if (text) {
      return text;
    }
  }

  return "";
}

// OFFSET: 0x007CA2C0
// FUNCTION: fn_09444
int UICashEmotionPack::SetPack(int packId, bool showTooltip, bool hoverable) {
  this->packId = packId;
  if (this->packTitleText) {
    this->packTitleText->SetTextFitted(g_cashEmotionMgr->GetPackTitle(packId));
  }

  for (UICashEmotionPiece* piece : this->m_pieces) {
    this->RemoveChild(piece, 1);
  }
  this->m_pieces.clear();

  std::vector<int> emotions = g_cashEmotionMgr->GetPackEmotions(packId);
  if (!emotions.empty()) {
    CashEmotionTable* table = g_cashEmotionMgr->GetPackEmotionTable(packId);
    if (table) {
      this->m_pieces.reserve(table->size());
      int x = 8;
      int y = 63;
      int index = 0;
      for (int emotion : emotions) {
        auto it = table->find(emotion);
        if (it == table->end()) {
          continue;
        }

        UICashEmotionPiece* piece = new (std::nothrow) UICashEmotionPiece();
        if (!piece) {
          continue;
        }

        piece->SetSize(40, 40);
        piece->Set(it->second.id, it->second.subId, showTooltip, hoverable, false);
        piece->Move(x, y);
        this->AddChild(piece);
        this->m_pieces.push_back(piece);
        if (index % 5 == 4) {
          x = 8;
          y += 47;
        } else {
          x += 47;
        }
        ++index;
      }
    }
  }

  this->Invalidate();
  return 159;
}

// OFFSET: 0x007CA550
// FUNCTION: fn_09445
void UICashEmotionPack::OnCreate(int, int) {
  this->packTitleText = new (std::nothrow) UIStaticText();
  if (this->packTitleText) {
    this->packTitleText->SetSize(145, 14);
    this->packTitleText->Move(33, 14);
    this->packTitleText->shadow = 1;
    this->AddChild(this->packTitleText);
  }

  this->m_titleText = new UIStaticText();
  this->m_titleText->SetSize(145, 14);
  this->m_titleText->Move(10, 42);
  this->m_titleText->SetColor(214, 24, 16);
  this->m_titleText->SetFont(0, 11, 0, 0);
  this->AddChild(this->m_titleText);
}

// OFFSET: 0x007CA690
// FUNCTION: fn_09446
void UICashEmotionPack::Paint() {
  this->ClearSurface(0xFFFF00FF);

  if (!this->m_background.empty()) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(this->m_background.c_str()));
    if (bitmap) {
      this->DrawBitmapScaled(0, 0, this->geometry.width, this->geometry.height, bitmap, 0);
    }
  }

  if (!this->m_saleBadge.empty()) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(this->m_saleBadge.c_str()));
    if (bitmap) {
      this->DrawBitmap(171, 12, bitmap, true);
    }
  }

  if (this->m_limited) {
    auto* bitmap =
      static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\cashemotion\\icon_limitemotion.bmp")));
    if (bitmap) {
      this->DrawBitmap(0, 0, bitmap, true);
    }
  }
}

// OFFSET: 0x007CA760
// FUNCTION: fn_09447
void UICashEmotionPack::OnLBtnDblClk(int, int) {
}

// OFFSET: 0x007CA770
// FUNCTION: fn_09448
void UICashEmotionPack::OnLBtnDown(int, int) {
}

// OFFSET: 0x007CA780
// FUNCTION: fn_09449
void UICashEmotionPack::OnMouseMove(int, int) {
}

// OFFSET: 0x007CA790
// FUNCTION: fn_09450
void UICashEmotionPack::OnProcess() {
  for (UICashEmotionPiece* piece : this->m_pieces) {
    if (piece) {
      piece->OnProcess();
    }
  }
}

// OFFSET: 0x007CA7C0
// FUNCTION: fn_09451
void UICashEmotionPack::OnWheel(int argument) {
  if (this->parent) {
    this->parent->OnWheel(argument);
  }
}

// OFFSET: 0x007CA7E0
// FUNCTION: fn_09452
int UICashEmotionPack::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_REFRESH:
    this->Invalidate();
    if (this->parent) {
      this->parent->SendMsg(sender, UM_REFRESH, 0, 0, 0, 0);
    }
    return 0;
  case UM_CASH_EMOTION_ACTIVATE:
    if (this->parent) {
      this->parent->SendMsg(sender, UM_CASH_EMOTION_ACTIVATE, argument1, argument2, argument3, argument4);
    }
    return 0;
  default:
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}

// OFFSET: 0x007CA870
// FUNCTION: fn_09453
void UICashEmotionPack::SetSaleBadge(char type) {
  if (type == CASH_EMOTION_SALE_BADGE_ACCOUNT) {
    this->m_saleBadge = Resolve("유저인터페이스\\cashemotion\\sale_account.bmp");
  } else if (type == CASH_EMOTION_SALE_BADGE_CHARACTER) {
    this->m_saleBadge = Resolve("유저인터페이스\\cashemotion\\sale_char.bmp");
  } else {
    this->m_saleBadge = "";
  }
}

// OFFSET: 0x007CA8F0
// FUNCTION: fn_09454
__declspec(noinline) void UICashEmotionPack::SetTitle(const char* title) {
  if (title) {
    this->m_title = title;
  } else {
    this->m_title.clear();
  }

  if (this->m_titleText) {
    this->m_titleText->Show(!this->m_title.empty());
  }
}

// OFFSET: 0x007CAAC0
// FUNCTION: fn_09457
UICashEmotionPack_Purchase::UICashEmotionPack_Purchase() : UICashEmotionPack() {
  this->m_selectAction = new (std::nothrow) CCashEmotionAction_Play;
  this->m_purchaseAction = new (std::nothrow) CCashEmotionAction_Register;
  this->m_background = Resolve("유저인터페이스\\cashemotion\\bg_list_bought.bmp");
}

// OFFSET: 0x007CABB0
// FUNCTION: fn_47486
// OFFSET: 0x007CAC40
// FUNCTION: fn_09458
UICashEmotionPack_Purchase::~UICashEmotionPack_Purchase() {
  ICashEmotionAction*& select = this->m_selectAction;
  delete select;
  select = nullptr;
  ICashEmotionAction*& purchase = this->m_purchaseAction;
  delete purchase;
  purchase = nullptr;
}

// OFFSET: 0x007CACE0
// FUNCTION: fn_09459
void UICashEmotionPack_Purchase::ShowExpiry(__time32_t expiry) {
  if (!this->m_titleText || this->m_title.empty()) {
    return;
  }

  unsigned int remaining = static_cast<unsigned int>(expiry) - g_cashEmotionMgr->GetServerTime();
  if (remaining > 60) {
    unsigned int days = remaining / 86400;
    remaining -= days * 86400;
    unsigned int hours = remaining / 3600;
    remaining -= hours * 3600;
    unsigned int minutes = remaining / 60;
    std::string text = fmt::format(this->m_title, days, hours, minutes);
    this->m_titleText->SetTextFitted(text.c_str());
  } else {
    const char* text = g_simpleStringMgr->GetString("EMSG_PERIOD_OF_LAST_TIME");
    this->m_titleText->SetTextFitted(text);
  }

  this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
}

// OFFSET: 0x007CAE70
// FUNCTION: fn_09460
void UICashEmotionPack_Purchase::UpdateExpiry(Timestamp* expiry) {
  if (expiry && this->m_titleText && !this->m_title.empty()) {
    this->ShowExpiry(expiry->seconds);
  }
}

// OFFSET: 0x007CAEA0
// FUNCTION: fn_09461
int UICashEmotionPack_Purchase::SetPack(int packId, bool showTooltip, bool hoverable) {
  return UICashEmotionPack::SetPack(packId, showTooltip, hoverable);
}

// OFFSET: 0x007CAEB0
// FUNCTION: fn_09462
void UICashEmotionPack_Purchase::Paint() {
  UICashEmotionPack::Paint();
}

// OFFSET: 0x007CAEC0
// FUNCTION: fn_09463
int UICashEmotionPack_Purchase::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_REFRESH:
    this->Invalidate();
    if (this->parent) {
      this->parent->SendMsg(sender, UM_REFRESH, 0, 0, 0, 0);
    }
    return 0;
  case UM_CASH_EMOTION_ACTIVATE:
    this->m_purchaseAction->Execute(argument1, argument2);
    return 0;
  case UM_CASH_EMOTION_SELECT:
    this->m_selectAction->Execute(argument1, argument2);
    return 0;
  default:
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}

// OFFSET: 0x007CAF60
// FUNCTION: fn_09464
int UICashEmotionPack_Search::SetResults(const char* title, const std::vector<std::pair<int, int>>& results) {
  if (this->packTitleText) {
    if (title) {
      this->packTitleText->SetTextFitted(title);
    } else {
      this->packTitleText->SetText("", 0);
    }
  }

  for (UICashEmotionPiece* piece : this->m_pieces) {
    this->RemoveChild(piece, 1);
  }
  this->m_pieces.clear();

  const int count = static_cast<int>(results.size());
  this->m_pieces.reserve(results.size());
  int y = 39;
  int x = 8;
  int index = 0;
  for (const std::pair<int, int>& result : results) {
    UICashEmotionPiece* piece = new (std::nothrow) UICashEmotionPiece();
    if (!piece) {
      continue;
    }

    piece->SetSize(40, 40);
    piece->Set(result.first, result.second, false, true, false);
    piece->Move(x, y);
    this->AddChild(piece);
    this->m_pieces.push_back(piece);
    if (index % 5 == 4 && index + 1 < count) {
      y += 47;
      x = 8;
    } else {
      x += 47;
    }
    ++index;
  }

  int height = y;
  if (count > 0) {
    height += 50;
  } else {
    height += 10;
  }
  this->Invalidate();
  return height;
}

// OFFSET: 0x007CB160
// FUNCTION: fn_09465
void UICashEmotionPack_Search::Paint() {
  this->ClearSurface(0xFFFF00FF);

  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\cashemotion\\bg_list_search.bmp")));
  if (bitmap) {
    this->DrawBitmap(0, 0, bitmap, false);
  }
}

// OFFSET: 0x007CB1A0
// FUNCTION: fn_46544
UICashEmotionPack_Search_Normal::UICashEmotionPack_Search_Normal() {
  this->m_action = new (std::nothrow) CCashEmotionAction_Play();
}

// OFFSET: 0x007C3860
// FUNCTION: fn_49015
UICashEmotionScrollWnd::~UICashEmotionScrollWnd() {
}

// OFFSET: 0x007C57E0
// FUNCTION: fn_49017
UICashEmotionPack_Search::~UICashEmotionPack_Search() {
}

// OFFSET: 0x007CB2C0
// FUNCTION: fn_09466
UICashEmotionPack_Search_Normal::~UICashEmotionPack_Search_Normal() {
  delete this->m_action;
  this->m_action = nullptr;
}

// OFFSET: 0x007CB360
// FUNCTION: fn_09467
int UICashEmotionPack_Search_Normal::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_CASH_EMOTION_SELECT) {
    return UICashEmotionPack::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  if (this->m_action) {
    this->m_action->Execute(argument1, argument2);
  }

  return 0;
}

// OFFSET: 0x007CB3A0
// FUNCTION: fn_09468
UICashEmotionPack_Search_UnPurchased::UICashEmotionPack_Search_UnPurchased() : UICashEmotionPack_Search() {
  this->m_action = new (std::nothrow) CCashEmotionAction_SelectedUnPurchasedPack;
}

// OFFSET: 0x007CB4C0
// FUNCTION: fn_09469
UICashEmotionPack_Search_UnPurchased::~UICashEmotionPack_Search_UnPurchased() {
  delete this->m_action;
  this->m_action = nullptr;
}

// OFFSET: 0x007CB560
// FUNCTION: fn_09470
int UICashEmotionPack_Search_UnPurchased::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_REFRESH:
    this->Invalidate();
    if (this->parent) {
      this->parent->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
    }
    return 0;
  case UM_CASH_EMOTION_ACTIVATE:
    if (this->m_action) {
      this->m_action->Execute(argument1, argument2);
      return 0;
    }
    return 0;
  default:
    return UICashEmotionPack::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}

// OFFSET: 0x007CB5E0
// FUNCTION: fn_09471
UICashEmotionPack_Unpurchase::UICashEmotionPack_Unpurchase() : UICashEmotionPack(), m_pressed(false) {
  this->m_background = Resolve("유저인터페이스\\cashemotion\\bg_list_normal.bmp");
  this->m_pressed = false;
  static_cast<UIWindow*>(this)->Invalidate();
}

// OFFSET: 0x007CB790
// FUNCTION: fn_09473
int UICashEmotionPack_Unpurchase::SetPack(int packId, bool showTooltip, bool hoverable) {
  const int height = UICashEmotionPack::SetPack(packId, showTooltip, hoverable);
  this->priceText = this->GetPriceText(packId);
  return height;
}

// OFFSET: 0x007CB850
// FUNCTION: fn_09474
void UICashEmotionPack_Unpurchase::Paint() {
  UICashEmotionPack::Paint();
  if (!this->priceText.empty()) {
    this->DrawRightAlignedText(233, 42, this->priceText.c_str(), 0, 0, 12, 0xE68C5A, 1);
  }
}

// OFFSET: 0x007CB890
// FUNCTION: fn_09475
void UICashEmotionPack_Unpurchase::OnLBtnDblClk(int, int) {
  this->Select();
}

// OFFSET: 0x007CB8C0
// FUNCTION: fn_09476
void UICashEmotionPack_Unpurchase::OnLBtnDown(int, int) {
  this->Select();
}

// OFFSET: 0x007CB8F0
// FUNCTION: fn_09477
void UICashEmotionPack_Unpurchase::SetPressed(bool pressed, bool force) {
  if (force || pressed != this->m_pressed) {
    if (pressed) {
      this->m_background = Resolve("유저인터페이스\\cashemotion\\bg_list_press.bmp");
    } else {
      this->m_background = Resolve("유저인터페이스\\cashemotion\\bg_list_normal.bmp");
    }

    this->m_pressed = pressed;
    this->Invalidate();
  }
}

// OFFSET: 0x007CB970
// FUNCTION: fn_09478
int UICashEmotionPack_Unpurchase::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_CASH_EMOTION_ACTIVATE) {
    return UICashEmotionPack::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  this->Select();

  return 0;
}

// OFFSET: 0x007CB9C0
// FUNCTION: fn_52370
void UICashEmotionPack_Unpurchase::Select() {
  if (!this->m_pressed && this->parent) {
    this->parent->SendMsg(this, UM_CASH_EMOTION_SELECT_PACK, this->packId, 0, 0, 0);
  }
}

// OFFSET: 0x007CB9F0
// FUNCTION: fn_09479
UICashEmotionPiece::UICashEmotionPiece()
    : UIWindow(0), m_packId(0), m_emotionId(0), m_button(nullptr), m_hoverable(false), m_hovered(false) {
}

// OFFSET: 0x007CBA70
// FUNCTION: fn_51236
UICashEmotionPiece::~UICashEmotionPiece() = default;

// OFFSET: 0x007CBB30
// FUNCTION: fn_09481
void UICashEmotionPiece::Set(int packId, int emotionId, bool showTooltip, bool hoverable, bool locked) {
  this->m_packId = packId;
  this->m_emotionId = emotionId;
  this->m_hoverable = hoverable;

  CashEmotionData* data = g_cashEmotionMgr->GetEmotionData(packId, emotionId);
  if (!data) {
    if (this->m_button) {
      this->m_button->Enable(0);
    }
    this->Invalidate();
    return;
  }

  if (this->m_button) {
    const char* sprite = g_cashEmotionMgr->GetSprFileName(data->actId);
    this->m_button->SetSprite(sprite);
    const char* action = g_cashEmotionMgr->GetPackName(data->sprId);
    this->m_button->SetActName(action);
    this->m_button->frameIndex = data->frameIndex >= 0 ? data->frameIndex : 0;
    this->m_button->animationIndex = data->actionIndex >= 0 ? data->actionIndex : 0;
    if (showTooltip) {
      this->m_button->SetTooltip(data->name.c_str());
    } else {
      this->m_button->m_tooltip.clear();
    }
    this->m_button->Enable(1);
    this->m_button->SetSelected(locked);
    this->m_button->Invalidate();
  }

  this->Invalidate();
}

// OFFSET: 0x007CBC70
// FUNCTION: fn_09482
void UICashEmotionPiece::OnCreate(int width, int height) {
  this->m_button = new (std::nothrow) UICashEmotionSprBtn(this);
  if (this->m_button) {
    this->m_button->SetSize(width, height);
    this->m_button->Move(0, 0);
    this->m_button->SetId(ID_BUTTON1);
    this->AddChild(this->m_button);
  }
}

// OFFSET: 0x007CBD30
// FUNCTION: fn_09483
void UICashEmotionPiece::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (this->m_hoverable && this->m_hovered) {
    unsigned red;
    unsigned green;
    unsigned blue;
    g_skinInfo.PaletteChannels(14, 6, red, green, blue);
    this->DrawRoundedOutline(0, 0, this->geometry.width, this->geometry.height, RGB(red, green, blue));
  }
}

// OFFSET: 0x007CBDA0
// FUNCTION: fn_09484
void UICashEmotionPiece::OnLBtnDblClk(int, int) {
  if (this->parent) {
    this->parent->SendMsg(this, UM_CASH_EMOTION_SELECT, this->m_packId, this->m_emotionId, 0, 0);
  }
}

// OFFSET: 0x007CBDD0
// FUNCTION: fn_09485
void UICashEmotionPiece::OnMouseEnter() {
  this->m_hovered = true;
  if (this->m_hoverable) {
    this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x007CBE00
// FUNCTION: fn_09486
void UICashEmotionPiece::OnMouseLeave() {
  this->m_hovered = false;
  if (this->m_hoverable) {
    this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x007CBE30
// FUNCTION: fn_09487
void UICashEmotionPiece::OnProcess() {
  if (this->m_button && this->m_button->animate != 0) {
    this->m_button->Invalidate();
  }
}

// OFFSET: 0x007CBE50
// FUNCTION: fn_09488
void UICashEmotionPiece::OnWheel(int argument) {
  if (this->parent) {
    this->parent->OnWheel(argument);
  }
}

// OFFSET: 0x007CBE70
// FUNCTION: fn_09489
int UICashEmotionPiece::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_COMMAND:
    if (argument1 == ID_BUTTON1 && this->parent) {
      this->parent->SendMsg(this, UM_CASH_EMOTION_ACTIVATE, this->m_packId, this->m_emotionId, 0, 0);
    }
    return 0;
  case UM_REFRESH:
    this->Invalidate();
    if (this->parent) {
      this->parent->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
    }
    return 0;
  default:
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}

// OFFSET: 0x007CBF00
// FUNCTION: fn_52372
void UICashEmotionPiece::SetSelected(bool selected) {
  if (this->m_button) {
    this->m_button->SetSelected(selected);
  }
}

// OFFSET: 0x007CBF20
// FUNCTION: fn_09490
UICashEmotionScrollBar::UICashEmotionScrollBar() : UIScrollBar() {
  this->m_disabled = false;
  this->horizontalStep = 135;
  this->verticalStep = 135;
  this->thickness = 11;
}

// OFFSET: 0x007CC060
// FUNCTION: fn_09492
void UICashEmotionScrollBar::Paint() {
  this->ClearSurface(0xFFFF00FF);
  const int height = this->geometry.height;
  this->DrawRectOutline(0, 0, this->geometry.width, height, 0xDECEBD);

  bool disabled;
  const char* name;
  if (!this->m_disabled && this->maximum != 0) {
    disabled = false;
    if (this->state == SCROLLBAR_STATE_UP_HOVER) {
      name = "유저인터페이스\\cashemotion\\scroll_btn_up_over.bmp";
    } else {
      name = this->state == SCROLLBAR_STATE_UP_PRESSED ? "유저인터페이스\\cashemotion\\scroll_btn_up_press.bmp"
                                                      : "유저인터페이스\\cashemotion\\scroll_btn_up_normal.bmp";
    }
  } else {
    disabled = true;
    name = "유저인터페이스\\cashemotion\\scroll_btn_up_diasble.bmp";
  }

  auto* up = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(name)));
  if (up) {
    this->DrawBitmap(0, -1, up, false);
  }

  if (disabled) {
    name = "유저인터페이스\\cashemotion\\scroll_btn_down_disable.bmp";
  } else if (this->state == SCROLLBAR_STATE_DOWN_HOVER) {
    name = "유저인터페이스\\cashemotion\\scroll_btn_down_over.bmp";
  } else {
    name = this->state == SCROLLBAR_STATE_DOWN_PRESSED ? "유저인터페이스\\cashemotion\\scroll_btn_down_press.bmp"
                                                      : "유저인터페이스\\cashemotion\\scroll_btn_down_normal.bmp";
  }

  auto* down = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(name)));
  if (down) {
    this->DrawBitmap(0, height - this->arrowLength + 1, down, false);
  }

  if (disabled) {
    return;
  }

  const int offset = this->ThumbOffset() + this->arrowLength;
  const int length = this->ThumbLength();
  int topHeight = 0;
  const int top = offset - 2;
  auto* topBar = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\cashemotion\\scrollbar_top.bmp")));
  if (topBar) {
    topHeight = topBar->image.height;
    this->DrawBitmap(0, top, topBar, true);
  }

  auto* middle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\cashemotion\\scrollbar_mid.bmp")));
  auto* bottom = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\cashemotion\\scrollbar_bottom.bmp")));
  const int bottomHeight = bottom ? bottom->image.height : 0;

  int end = top + (length + 4);
  if (middle) {
    const int step = middle->image.height;
    end = top - bottomHeight;
    end += length + 4;
    for (int y = top + topHeight; y < end; y += step) {
      this->DrawBitmap(0, y, middle, true);
    }
  }

  if (bottom) {
    this->DrawBitmap(0, end, bottom, true);
  }
}

// OFFSET: 0x007CC290
// FUNCTION: fn_09493
__declspec(noinline) void UICashEmotionScrollBar::SetDisabled(bool disabled) {
  if (disabled != this->m_disabled) {
    this->m_disabled = disabled;
    this->Invalidate();
  }
}

// OFFSET: 0x007CC2B0
// FUNCTION: fn_09494
UICashEmotionScrollWnd::UICashEmotionScrollWnd(int width, int height, unsigned char cached)
    : UIScrollWnd(width, height, cached) {
  this->RemoveChild(this->horizontalBar, 1);
  this->RemoveChild(this->scrollBar, 1);
  this->horizontalBar = nullptr;
  this->scrollBar = nullptr;
  this->scrollBarWidth = 11;
}

// OFFSET: 0x007CC440
// FUNCTION: fn_09495
void UICashEmotionScrollWnd::AddChild(UIWindow* child) {
  UIWindow::AddChild(child);

  for (UIWindow* window : this->m_children) {
    if (window == this->horizontalBar || window == this->scrollBar) {
      continue;
    }

    const POINT origin = {window->geometry.x, window->geometry.y};
    this->childOrigins[window] = origin;
  }
}

// OFFSET: 0x007CC5C0
// FUNCTION: fn_52309
void UICashEmotionScrollWnd::Create(int width, int height) {
  this->OnCreate(width, height);
}

// OFFSET: 0x007CC5D0
// FUNCTION: fn_09496
void UICashEmotionScrollWnd::OnCreate(int, int) {
  this->RemoveChild(this->horizontalBar, 1);
  this->RemoveChild(this->scrollBar, 1);
  this->horizontalBar = nullptr;
  this->scrollBar = nullptr;
  this->scrollBarWidth = 11;
}

// OFFSET: 0x007CC620
// FUNCTION: fn_09497
void UICashEmotionScrollWnd::UpdateScrollRange() {
  UIScrollWnd::UpdateScrollRange();
  UIScrollBar* bar = this->scrollBar;
  if (bar) {
    bar->Show(WINDOW_VISIBLE);
    static_cast<UICashEmotionScrollBar*>(bar)->SetDisabled(this->wheelScroll == 0);
  }
}

// OFFSET: 0x007CC870
// FUNCTION: fn_09499
__declspec(noinline) UICashEmotionSprBtn::UICashEmotionSprBtn(UIWindow* target)
    : UISpriteButton2(target), m_selected(false) {
}

// OFFSET: 0x007CC990
// FUNCTION: fn_09501
void UICashEmotionSprBtn::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (this->m_selected) {
    this->PaintSelected();
    return;
  }

  UISpriteButton::Paint();
}

// OFFSET: 0x007CC9C0
// FUNCTION: fn_45574
void UICashEmotionSprBtn::PaintSelected() {
  CDC* surface = this->geometry.surface;
  if (!surface) {
    return;
  }

  CActRes* action = static_cast<CActRes*>(ResourceMgr::Instance().Load(this->actionName.c_str()));
  CSprRes* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(this->spriteName.c_str()));
  if (!action || !sprite) {
    return;
  }

  CPaletteRes* paletteRes = nullptr;
  if (this->paletteName.size() != 0) {
    paletteRes = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(this->paletteName.c_str()));
  }

  const ActionFrame* frame = &action->Frame(this->animationIndex, this->frameIndex);
  if (!frame) {
    return;
  }

  const int width = this->geometry.width;
  const int height = this->geometry.height;
  SpriteAtlasRecord record{};
  int halfWidth = 0;
  int halfHeight = 0;
  int baseX = 0;
  int baseY = 0;
  for (unsigned index = 0; index < frame->cells.size(); ++index) {
    record = SpriteAtlasRecord{};
    const std::uint32_t* palette = paletteRes ? paletteRes->palette : sprite->palette;
    const SpriteFrameCell* cell = &frame->Cell(index);
    if (!cell || cell->image == -1) {
      continue;
    }

    const SpriteRleImage* image = sprite->images[cell->imageType][cell->image];
    if (!image) {
      continue;
    }

    CTexture* texture;
    if (cell->imageType == 0) {
      texture = g_renderer->atlas.Find(image, palette, record);
      if (!texture) {
        texture = g_renderer->atlas.Insert(image, palette, record);
      }
    } else {
      texture = static_cast<CTexture*>(const_cast<void*>(image->surface));
    }

    if (!texture) {
      continue;
    }

    int x = width / 2;
    int y = height / 2;
    if (index == 0) {
      halfWidth = image->width / 2;
      x -= halfWidth;
      halfHeight = image->height / 2;
      y -= halfHeight;
      baseX = cell->x;
      baseY = cell->y;
    } else {
      x += cell->x - baseX - halfWidth;
      y += cell->y - baseY - halfHeight;
    }

    int drawWidth = image->width;
    int drawHeight = image->height;
    int clipX = 0;
    int clipY = 0;
    if (x < 0) {
      clipX = -x;
    }
    if (y < 0) {
      clipY = -y;
    }
    if (width < x + drawWidth) {
      drawWidth += width - image->width - x;
    }
    if (height < y + drawHeight) {
      drawHeight += height - image->height - y;
    }
    drawWidth -= clipX;
    drawHeight -= clipY;
    const int sourceX = static_cast<int>(record.u0 * 256.0f + clipX);
    const int sourceY = static_cast<int>(record.v0 * 256.0f + clipY);

    if (drawWidth < 0) {
      drawWidth = 0;
    }
    if (drawHeight < 0) {
      drawHeight = 0;
    }
    surface->DrawSurface(
      x >= 0 ? x : 0, y >= 0 ? y : 0, texture, sourceX >= 0 ? sourceX : 0, sourceY >= 0 ? sourceY : 0, drawWidth,
      drawHeight, cell->mirrored, image->doubleWidth + 1, image->doubleHeight + 1, 1
    );
  }

  if (this->animate) {
    ++this->frameIndex;
    if (static_cast<int>(action->animations.size()) <= this->animationIndex) {
      this->animationIndex = 0;
      this->frameIndex = 0;
    }

    if (static_cast<int>(action->FrameCount(this->animationIndex)) <= this->frameIndex) {
      this->frameIndex = 0;
    }
  }
}

// OFFSET: 0x007CCE10
// FUNCTION: fn_09503
__declspec(noinline) void UICashEmotionSprBtn::SetSelected(bool selected) {
  if (selected != this->m_selected) {
    this->m_selected = selected;
    this->Invalidate();
  }
}

// OFFSET: 0x007CCD90
// FUNCTION: fn_09502
void UICashEmotionSprBtn::OnMouseHover(int x, int y) {
  if (!this->m_tooltip.empty()) {
    int screenX = 0;
    int screenY = -20;
    this->ToScreen(screenX, screenY);

    if (CMode* mode = g_modeMgr.currentMode) {
      mode->ShowTooltip(this->m_tooltip.c_str(), screenX, screenY, -1, false, false);
    }
  }

  if (!this->m_disabled) {
    this->OnMouseMove(x, y);
  }
}

// OFFSET: 0x008502C0
// FUNCTION: fn_10674
UISpriteButton2::UISpriteButton2(UIWindow* target)
    : UISpriteButton(), m_target(target) {
}

// OFFSET: 0x00850320
// FUNCTION: fn_10675
UISpriteButton::UISpriteButton() : UIButton() {
  this->animationIndex = 0;
  this->frameIndex = 0;
  this->spriteStateA = 0;
  this->spriteStateB = 0;
  this->animate = 0;
  this->spriteMode = 1;
}

// OFFSET: 0x0085CF90
// FUNCTION: fn_10810
void UIHeadsprButton::Paint() {
  if (!this->geometry.surface) {
    return;
  }

  CActRes* action = static_cast<CActRes*>(ResourceMgr::Instance().Load(this->actionName.c_str()));
  if (!action) {
    return;
  }

  CSprRes* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(this->spriteName.c_str()));
  if (!sprite) {
    return;
  }

  const std::uint32_t* palette;
  if (this->paletteName.size() != 0) {
    palette = dynamic_cast<CPaletteRes*>(ResourceMgr::Instance().Load(this->paletteName.c_str()))->palette;
  } else {
    palette = sprite->palette;
  }

  const SpriteFrameCell& cell = action->Frame(this->animationIndex, 0).Cell(1);
  const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
  if (!image) {
    return;
  }

  SpriteAtlasRecord record{};
  CTexture* texture;
  if (cell.imageType == 0) {
    texture = g_renderer->atlas.Find(image, palette, record);
    if (!texture) {
      texture = g_renderer->atlas.Insert(image, palette, record);
    }
  } else {
    texture = static_cast<CTexture*>(const_cast<void*>(image->surface));
  }

  if (!texture) {
    return;
  }

  const int sourceX = static_cast<int>(record.u0 * 256.0f);
  const int sourceY = static_cast<int>(record.v0 * 256.0f);
  this->geometry.surface->DrawSurface(
    0, 0, texture, sourceX >= 0 ? sourceX : 0, sourceY >= 0 ? sourceY : 0, image->width, image->height, cell.mirrored, image->doubleWidth + 1,
    image->doubleHeight + 1, 0
  );
}

// OFFSET: 0x00851960
// FUNCTION: fn_45643
UIHeadsprButton::~UIHeadsprButton() = default;

// OFFSET: 0x0085D6C0
// FUNCTION: fn_10816
void UISpriteButton::Paint() {
  CActRes* action = static_cast<CActRes*>(ResourceMgr::Instance().Load(this->actionName.c_str()));
  CSprRes* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(this->spriteName.c_str()));
  if (!action || !sprite) {
    return;
  }

  CPaletteRes* paletteRes = nullptr;
  if (this->paletteName.size() != 0) {
    paletteRes = dynamic_cast<CPaletteRes*>(ResourceMgr::Instance().Load(this->paletteName.c_str()));
  }

  const ActionFrame& frame = action->Frame(this->animationIndex, this->frameIndex);
  int halfWidth = 0;
  int halfHeight = 0;
  int baseX = 0;
  int baseY = 0;
  for (unsigned index = 0; index < frame.cells.size(); ++index) {
    SpriteAtlasRecord record{};
    const std::uint32_t* palette = paletteRes ? paletteRes->palette : sprite->palette;
    const SpriteFrameCell& cell = frame.Cell(index);
    if (cell.image == -1) {
      continue;
    }

    const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
    CTexture* texture;
    if (cell.imageType == 0) {
      texture = g_renderer->atlas.Find(image, palette, record);
      if (!texture) {
        texture = g_renderer->atlas.Insert(image, palette, record);
      }
    } else {
      texture = static_cast<CTexture*>(const_cast<void*>(image->surface));
    }

    int x;
    int y;
    if (index == 0) {
      x = this->geometry.width / 2 - image->width / 2;
      y = this->geometry.height / 2 - image->height / 2;
      halfWidth = image->width / 2;
      halfHeight = image->height / 2;
      baseX = cell.x;
      baseY = cell.y;
    } else {
      x = this->geometry.width / 2 - baseX - halfWidth + cell.x;
      y = this->geometry.height / 2 - baseY - halfHeight + cell.y;
    }

    int drawWidth = image->width;
    int drawHeight = image->height;
    int clipX = 0;
    int clipY = 0;
    if (x + drawWidth > this->geometry.width) {
      drawWidth += this->geometry.width - image->width - x;
    }
    if (x < 0) {
      clipX = -x;
      x = 0;
    }

    if (y + drawHeight > this->geometry.height) {
      drawHeight += this->geometry.height - image->height - y;
    }
    if (y < 0) {
      clipY = -y;
      y = 0;
    }

    int width = drawWidth - clipX;
    int height = drawHeight - clipY;
    if (drawWidth - clipX < 0) {
      width = 0;
    }
    if (drawHeight - clipY < 0) {
      height = 0;
    }

    int sourceX = static_cast<int>(record.u0 * 256.0f + clipX);
    int sourceY = static_cast<int>(record.v0 * 256.0f + clipY);
    if (sourceX < 0) {
      sourceX = 0;
    }
    if (sourceY < 0) {
      sourceY = 0;
    }

    if (this->geometry.surface) {
      this->geometry.surface->DrawSurface(
        x, y, texture, sourceX, sourceY, width, height, cell.mirrored, image->doubleWidth + 1, image->doubleHeight + 1, 0
      );
    }
  }

  if (this->animate) {
    ++this->frameIndex;
    if (this->animationIndex >= static_cast<int>(action->animations.size())) {
      this->animationIndex = 0;
      this->frameIndex = 0;
    }

    if (this->frameIndex >= static_cast<int>(action->FrameCount(this->animationIndex))) {
      this->frameIndex = 0;
    }
  }
}

// OFFSET: 0x0085E9B0
// FUNCTION: fn_10834
void UISpriteButton2::OnLBtnDblClk(int x, int y) {
  this->OnLBtnDown(x, y);
  if (this->m_target) {
    this->m_target->OnLBtnDblClk(this->geometry.x + x, this->geometry.y + y);
  }
}

// OFFSET: 0x0085E9F0
// FUNCTION: fn_10835
void UISpriteButton::OnLBtnDblClk(int x, int y) {
  this->OnLBtnDown(x, y);
  this->Root()->OnLBtnDblClk(this->geometry.x + x, this->geometry.y + y);
}

// OFFSET: 0x0085F160
// FUNCTION: fn_10857
void UISpriteButton2::OnMouseEnter() {
  if (this->m_target) {
    this->m_target->OnMouseEnter();
  }
}

// OFFSET: 0x0085F480
// FUNCTION: fn_10863
void UISpriteButton2::OnMouseHover(int x, int y) {
  UIButton::OnMouseHover(x, y);
  if (this->m_target) {
    this->m_target->OnMouseHover(this->geometry.x + x, this->geometry.y + y);
  }
}

// OFFSET: 0x0085F4C0
// FUNCTION: fn_10864
void UISpriteButton::OnMouseHover(int x, int y) {
  UIButton::OnMouseHover(x, y);
  this->Root()->OnMouseHover(this->geometry.x + x, this->geometry.y + y);
}

// OFFSET: 0x0085F5E0
// FUNCTION: fn_10867
void UISpriteButton2::OnMouseLeave() {
  if (this->m_target) {
    this->m_target->OnMouseLeave();
  }
}

// OFFSET: 0x0085F870
// FUNCTION: fn_10871
void UISpriteButton::OnMouseMove(int x, int y) {
  this->Root()->OnMouseMove(this->geometry.x + x, this->geometry.y + y);
}

// OFFSET: 0x0085FFF0
// FUNCTION: fn_10895
void UISpriteButton2::OnWheel(int argument) {
  if (this->m_target) {
    this->m_target->OnWheel(argument);
  }
}

// OFFSET: 0x00865380
// FUNCTION: fn_10924
__declspec(noinline) void UISpriteButton::SetActName(const char* name) {
  this->actionName = name;
}

// OFFSET: 0x00867AA0
// FUNCTION: fn_10945
void UISpriteButton::SetPalette(const char* name) {
  this->paletteName = name;
}

// OFFSET: 0x00867AD0
// FUNCTION: fn_10946
void UISpriteButton::SetSprite(const char* name) {
  char baseName[256];
  std::size_t length = std::strlen(name);
  std::strcpy(baseName, name);
  baseName[length - 3] = '\0';
  this->spriteName = baseName;
  this->spriteName += "spr";
  this->actionName = baseName;
  this->actionName += "act";
}

// OFFSET: 0x0084FE00
// FUNCTION: fn_10666
UIHeadsprButton::UIHeadsprButton() : UISpriteButton() {
}

using AllocTreeUiWindowPointNode = std::allocator<std::_Tree_node<std::pair<UIWindow* const, tagPOINT>, void*>>;

struct TreeUiWindowPointNodeAllocDtor : std::_Tree_temp_node_alloc<AllocTreeUiWindowPointNode> {
  ~TreeUiWindowPointNodeAllocDtor();
};

// OFFSET: 0x007CC3F0
// FUNCTION: fn_52560
TreeUiWindowPointNodeAllocDtor::~TreeUiWindowPointNodeAllocDtor() {
}

// OFFSET: 0x007CB6B0
// FUNCTION: fn_52702
UICashEmotionPack_Unpurchase::~UICashEmotionPack_Unpurchase() = default;

// OFFSET: 0x007CBFA0
// FUNCTION: fn_52703
UICashEmotionScrollBar::~UICashEmotionScrollBar() = default;
