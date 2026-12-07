#include "UI/Shop/UIBartermarketWnd.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Edit/ItemDropCountMode.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Items/ItemDescriptionCopy.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemType.h"
#include "Contents/Tables/MessageTable.h"
#include "Render/Text/FontCache.h"
#include "Render/Text/TextContext.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Text/ColoredText.h"
#include "UI/Window/UIResizer.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <fmt/core.h>
#include <format>
#include <map>
#include <new>
#include <string>

// OFFSET: 0x00840B30
// FUNCTION: fn_10545
void UIBarterItemPurchaseWnd::DragAndDrop(int x, int y, std::intptr_t value) {
  if (g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    UIWindow::DragAndDrop(x, y, value);
    return;
  }

  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  if (drag->source == DRAG_BARTER_MARKET) {
    if (g_session.IsEquipItemType(drag->type) == true || g_session.IsShadowItemType(drag->type) == true) {
      this->SendMsg(nullptr, UM_DROP, 0, 0, 0, 0);
      return;
    }

    g_windowMgr.ShowWindowById(WID_ITEMDROPCNTWND, 1);
    if (UIWindow* window = g_windowMgr.LookupWindow(WID_ITEMDROPCNTWND)) {
      window->SendMsg(nullptr, UM_SETSTATE, ITEM_DROP_COUNT_BARTER_PURCHASE, 0, 0, 0);
    }
  } else {
    g_modeMgr.GetGameMode()->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00840C00
// FUNCTION: fn_10546
void UIBartermarketWnd::DragAndDrop(int x, int y, std::intptr_t value) {
  if (g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    UIWindow::DragAndDrop(x, y, value);
    return;
  }

  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  if (drag->source != DRAG_ITEM_PURCHASE_CART) {
    if (CGameMode* mode = g_modeMgr.GetGameMode()) {
      mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    }
    return;
  }

  if (drag->quantity == 1) {
    this->SendMsg(nullptr, UM_DROP, 0, 0, 0, 0);
    return;
  }

  g_windowMgr.ShowWindowById(WID_ITEMDROPCNTWND, 1);
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_ITEMDROPCNTWND)) {
    window->SendMsg(nullptr, UM_SETSTATE, ITEM_DROP_COUNT_BARTER_MARKET, 0, 0, 0);
  }
}

// OFFSET: 0x00840CC0
// FUNCTION: fn_10547
std::pair<bool, BarterMarketItem> UIBartermarketWnd::GetBarterItemAt(int x, int y) {
  if (x < 40 || x >= this->geometry.width - 20 || y < 17 || this->visibleRows * 32 + 17 <= y) {
    return std::make_pair(false, BarterMarketItem());
  }

  int visible = 0;
  int index = 0;
  const int row = (y - 17) / 32;
  std::list<BarterMarketItem> items = *g_barterMarketItemMgr->GetItems();
  for (std::list<BarterMarketItem>::iterator it = items.begin(); it != items.end(); ++it, ++index) {
    if (index >= this->scroll * this->columns) {
      if (visible == this->columns * row) {
        return std::make_pair(true, *it);
      }
      ++visible;
    }
  }
  return std::make_pair(false, BarterMarketItem());
}

// OFFSET: 0x00840FF0
// FUNCTION: fn_10548
std::pair<bool, BarterMarketItem> UIBarterItemPurchaseWnd::GetBarterItemOrPriceAt(int x, int y) {
  if (x < 40 || x >= this->geometry.width - 20 || y < 17 || this->visibleRows * 32 + 17 <= y) {
    return std::make_pair(false, BarterMarketItem());
  }

  int visible = 0;
  int index = 0;
  const int column = (x - 40) / 32;
  const int row = (y - 17) / 32;
  std::list<BarterMarketItem> items = *g_barterMarketItemMgr->GetAllItems();
  for (std::list<BarterMarketItem>::iterator it = items.begin(); it != items.end(); ++it, ++index) {
    if (index >= this->scroll * this->columns) {
      if (visible == this->columns * row) {
        if (column == 0) {
          return std::make_pair(true, *it);
        }
        BarterMarketItem price;
        char buffer[100];
        std::memset(buffer, 0, sizeof(buffer));
        _itoa(it->currencyItemId, buffer, 10);
        price.name = buffer;
        price.itemType = TYPE_BARTER_CURRENCY;
        return std::make_pair(true, price);
      }
      ++visible;
    }
  }
  return std::make_pair(false, BarterMarketItem());
}

// OFFSET: 0x00841320
// FUNCTION: fn_10549
std::pair<bool, BarterMarketItem> UIBartermarketWnd::GetBarterItemOrPriceAt(int x, int y) {
  if (x < 40 || x >= this->geometry.width - 20 || y < 17 || this->visibleRows * 32 + 17 <= y) {
    return std::make_pair(false, BarterMarketItem());
  }

  int visible = 0;
  int index = 0;
  const int column = (x - 40) / 32;
  const int row = (y - 17) / 32;
  std::list<BarterMarketItem> items = *g_barterMarketItemMgr->GetItems();
  for (std::list<BarterMarketItem>::iterator it = items.begin(); it != items.end(); ++it, ++index) {
    if (index >= this->scroll * this->columns) {
      if (visible == this->columns * row) {
        if (column == 0) {
          return std::make_pair(true, *it);
        }
        BarterMarketItem price;
        char buffer[100];
        std::memset(buffer, 0, sizeof(buffer));
        _itoa(it->currencyItemId, buffer, 10);
        price.name = buffer;
        price.itemType = TYPE_BARTER_CURRENCY;
        return std::make_pair(true, price);
      }
      ++visible;
    }
  }
  return std::make_pair(false, BarterMarketItem());
}

// OFFSET: 0x00841650
// FUNCTION: fn_10550
std::pair<bool, BarterMarketItem> UIBarterItemPurchaseWnd::GetBarterItemAt(int x, int y) {
  if (x < 40 || x >= this->geometry.width - 20 || y < 17 || this->visibleRows * 32 + 17 <= y) {
    return std::make_pair(false, BarterMarketItem());
  }

  int visible = 0;
  int index = 0;
  const int row = (y - 17) / 32;
  std::list<BarterMarketItem> items = *g_barterMarketItemMgr->GetAllItems();
  for (std::list<BarterMarketItem>::const_iterator it = items.begin(); it != items.end(); ++it, ++index) {
    if (index >= this->scroll * this->columns) {
      if (visible == this->columns * row) {
        return std::make_pair(true, *it);
      }
      ++visible;
    }
  }
  return std::make_pair(false, BarterMarketItem());
}


// OFFSET: 0x00841910
// FUNCTION: fn_10551
int UIBarterItemPurchaseWnd::GetInventoryItemCount(int itemId) {
  const int count = g_session.GetNumInventoryItems();
  for (int i = 0; i < count; ++i) {
    ITEM_INFO item = g_session.GetInventoryItemAt(i);
    if (std::atoi(item.itemId.c_str()) == itemId) {
      return item.quantity;
    }
  }
  return 0;
}

// OFFSET: 0x00AE75C0
// FUNCTION: fn_18076
__declspec(noinline) ITEM_INFO BarterMarketItem::ToItemInfo() const {
  ITEM_INFO item;
  item.identity[0] = this->itemType;
  item.quantity = this->value;
  item.prices[0] = this->price;
  item.itemId = this->name;
  item.identified = 1;
  item.identity[2] = this->location;
  item.sprite = this->viewSprite;
  return item;
}

// OFFSET: 0x00AE7660
// FUNCTION: fn_18077
__declspec(noinline) ITEM_INFO BarterMarketEntry::ToItemInfo() const {
  ITEM_INFO item;
  item.identity[0] = this->field_0;
  item.quantity = this->value;
  item.prices[0] = this->field_8;
  item.itemId = this->name;
  item.refiningLevel = this->refine;
  item.identified = 1;
  item.priceFactor = static_cast<std::uint16_t>(this->factor);
  item.identity[2] = this->location;
  item.sprite = this->viewSprite;
  return item;
}

// OFFSET: 0x00843190
// FUNCTION: fn_10556
void UIBarterItemPurchaseWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
  }

  const int previous = this->hovered;
  this->hovered = this->GetItemIndexAt(x, y);
  if (previous != this->hovered) {
    this->Invalidate();
  }

  std::pair<bool, BarterMarketItem> found = this->GetBarterItemAt(x, y);
  if (found.first == true) {
    if (CGameMode* mode = g_modeMgr.GetGameMode()) {
      mode->BeginDragBarterItem(DRAG_ITEM_PURCHASE_CART, found.second, found.second.value, -1);
    }
  }
}

// OFFSET: 0x00840EC0
// FUNCTION: fn_46511
__forceinline int UIBartermarketWnd::GetBarterItemIndexAt(int x, int y) {
  if (x < 40 || x >= this->geometry.width - 20 || y < 17 || this->visibleRows * 32 + 17 <= y) {
    return -1;
  }

  int column = (x - 40) / 32;
  const int row = (y - 17) / 32;
  if (column > this->columns - 1) {
    column = this->columns - 1;
  }
  int visible = 0;
  int index = 0;
  std::list<BarterMarketItem> items = *g_barterMarketItemMgr->GetItems();
  for (std::list<BarterMarketItem>::iterator it = items.begin(); it != items.end(); ++it, ++index) {
    if (index >= this->scroll * this->columns) {
      if (visible == this->columns * row + column) {
        return index;
      }
      ++visible;
    }
  }
  return -1;
}

// OFFSET: 0x00843270
// FUNCTION: fn_10557
void UIBartermarketWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
  }

  const int previous = this->hovered;
  this->hovered = this->GetBarterItemIndexAt(x, y);
  if (previous != this->hovered) {
    this->Invalidate();
  }

  std::pair<bool, BarterMarketItem> found = this->GetBarterItemAt(x, y);
  if (!found.first) {
    return;
  }

  if (CGameMode* mode = g_modeMgr.GetGameMode()) {
    mode->BeginDragBarterItem(DRAG_BARTER_MARKET, found.second, 1, -1);
  }
}

// OFFSET: 0x00843DE0
// FUNCTION: fn_10561
void UIBarterItemPurchaseWnd::OnRBtnDown(int x, int y) {
  std::pair<bool, BarterMarketItem> found = this->GetBarterItemOrPriceAt(x, y);
  if (found.first == true) {
    UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
    ITEM_INFO item = found.second.ToItemInfo();
    if (window) {
      window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
    }
  }
}

// OFFSET: 0x00843EC0
// FUNCTION: fn_10562
void UIBartermarketWnd::OnRBtnDown(int x, int y) {
  std::pair<bool, BarterMarketItem> found = this->GetBarterItemOrPriceAt(x, y);
  if (!found.first) {
    return;
  }
  UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
  ITEM_INFO item = found.second.ToItemInfo();
  if (window) {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// INLINED
__forceinline int UIExpandedBarterItemPurchaseWnd::GetEntryIndexAt(int x, int y) {
  if (x < 40 || x >= this->geometry.width - 20 || y < 17 || this->rowCount * 64 + 17 <= y) {
    return -1;
  }

  const int row = (y - 17) / 64;
  int index = 0;
  int visible = 0;
  for (std::list<BarterMarketEntry>::iterator it = this->entries.begin(); it != this->entries.end(); ++it, ++index) {
    if (index >= this->firstRow) {
      if (visible == row) {
        return index;
      }
      ++visible;
    }
  }
  return -1;
}

// INLINED
__forceinline int UIExpandedBartermarketWnd::GetEntryIndexAt(int x, int y) {
  if (x < 40 || x >= this->geometry.width - 20 || y < 17 || this->rowCount * 64 + 17 <= y) {
    return -1;
  }

  const int row = (y - 17) / 64;
  int index = 0;
  int visible = 0;
  for (std::list<BarterMarketEntry>::iterator it = this->entries.begin(); it != this->entries.end(); ++it, ++index) {
    if (index >= this->firstRow) {
      if (visible == row) {
        return index;
      }
      ++visible;
    }
  }
  return -1;
}

// OFFSET: 0x00843420
// FUNCTION: fn_10558
void UIBarterItemPurchaseWnd::OnMouseHover(int x, int y) {
  std::pair<bool, BarterMarketItem> found = this->GetBarterItemAt(x, y);
  if (!found.first) {
    return;
  }
  const int column = (x - 40) / 32;
  const int row = (y - 17) / 32;
  int tooltipX = column * 32 + 40;
  int tooltipY = row * 32 + 1;
  this->ToScreen(tooltipX, tooltipY);
  std::string text;
  BarterMarketItem item = found.second;
  ITEM_DESC description = FindItemDescription(item.currencyItemId);
  text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_BARTERITEM_NAME_COUNT), description.identifiedName, item.value * item.currencyAmount));
  CMode* tooltip = g_modeMgr.currentMode;
  ITEM_INFO info = item.ToItemInfo();
  if (tooltip) {
    tooltip->ShowTooltip(text.c_str(), tooltipX, tooltipY, g_session.GetItemNameColor(info), 0, 1);
  }
}

// OFFSET: 0x008436B0
// FUNCTION: fn_10559
void UIBartermarketWnd::OnMouseHover(int x, int y) {
  std::pair<bool, BarterMarketItem> found = this->GetBarterItemAt(x, y);
  if (!found.first) {
    return;
  }
  const int column = (x - 40) / 32;
  const int row = (y - 17) / 32;
  int tooltipX = column * 32 + 40;
  int tooltipY = row * 32 + 1;
  this->ToScreen(tooltipX, tooltipY);
  std::string text;
  ITEM_DESC description = FindItemDescription(found.second.currencyItemId);
  text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_BARTERITEM_NAME_COUNT), description.identifiedName, found.second.currencyAmount));
  CMode* tooltip = g_modeMgr.currentMode;
  ITEM_INFO info = found.second.ToItemInfo();
  if (tooltip) {
    tooltip->ShowTooltip(text.c_str(), tooltipX, tooltipY, g_session.GetItemNameColor(info), 0, 1);
  }
}

// OFFSET: 0x00843910
// FUNCTION: fn_10560
void UIPurchaseButton::OnMouseHover(int x, int y) {
  std::string text;
  std::map<int, int> totals = *g_barterMarketItemMgr->GetTotals();
  int count = 0;
  std::map<int, int>::iterator it = totals.begin();
  while (it != totals.end()) {
    const int amount = it->second;
    ITEM_DESC description(ITEM_DESC::InlineCopy, FindItemDescription(it->first));
    const char* name = description.identifiedName;
    ++it;
    ++count;
    if (count == 30) {
      text += "...";
      break;
    }
    if (it == totals.end()) {
      text += FormatOwnedString(LookupMessage(MSI_BARTERITEM_NAME_COUNT), name, amount);
    } else {
      text += static_cast<const std::string&>(
        FormatOwnedString(LookupMessage(MSI_BARTERITEM_NAME_COUNT), name, amount)) + "\n";
    }
  }
  int tooltipX = 0;
  int tooltipY = -4 - count * 16;
  this->ToScreen(tooltipX, tooltipY);
  CMode* tooltip = g_modeMgr.currentMode;
  if (tooltip) {
    tooltip->ShowTooltip(text.c_str(), tooltipX, tooltipY, 0xFFFFFFFF, 0, 1);
  }
}

// OFFSET: 0x00840530
// FUNCTION: fn_10544
bool UIBarterItemPurchaseWnd::Purchase() {
  std::map<std::string, int> totals;
  std::list<BarterMarketItem> items = *g_barterMarketItemMgr->GetAllItems();

  int count = g_session.GetNumInventoryItems() + g_session.CountDistinctEquippedItems() + g_session.CountDistinctCostumeItems();

  for (std::list<BarterMarketItem>::iterator it = items.begin(); it != items.end(); ++it) {
    std::map<std::string, int>::iterator total = totals.find(it->name);
    if (total != totals.end()) {
      total->second += it->value;
    } else {
      totals.insert(std::make_pair(it->name, it->value));
    }

    const unsigned char type = static_cast<unsigned char>(it->itemType);
    if (g_session.IsEquipItemType(type) == true || g_session.IsShadowItemType(type) == true ||
        this->GetInventoryItemCount(std::atoi(it->name.c_str())) == 0) {
      ++count;
    }
  }

  if (count > g_session.extraInventorySlots + 100) {
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EXCEED_LIMITED_ITEMNUM)), 255, 0, 0, 0);
    this->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
    return false;
  }

  std::map<int, int> required = *g_barterMarketItemMgr->GetTotals();
  for (std::map<int, int>::iterator it = required.begin(); it != required.end(); ++it) {
    const int amount = it->second;
    if (amount > this->GetInventoryItemCount(it->first)) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NO_ITEM_FOR_EXCHANGE)), 255, 0, 0, 0);
      this->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
      return false;
    }
  }

  for (std::map<std::string, int>::iterator it = totals.begin(); it != totals.end(); ++it) {
    const int owned = this->GetInventoryItemCount(std::atoi(it->first.c_str()));
    if (it->second + owned > 30000) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      const std::string text = FormatOwnedString(LookupMessage(MSI_LIMIT_BUY_ITEM3), 30000);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), 255, 0, 0, 0);
      this->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
      return false;
    }
  }

  return true;
}

// OFFSET: 0x00841A10
// FUNCTION: fn_10552
void UIBarterItemPurchaseWnd::OnCreate(int width, int height) {
  this->resizer = new UIResizer();
  this->resizer->SetSize(16, 16);
  this->resizer->SetDirection(3);
  this->resizer->SetBitmapName("유저인터페이스\\btn_resize.bmp");
  this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
  this->resizer->SetColors(0xFFFF00FF, 0xFFFF00FF);
  this->AddChild(this->resizer);

  this->scrollBar = new UIScrollBar();
  this->scrollBar->Configure(this->geometry.width - 15, 14, 1, this->geometry.height - 38);
  this->AddChild(this->scrollBar);

  const std::string prefix("유저인터페이스\\");
  const char* names[2][3] = {
    {"btn_buy", "btn_buy_a", "btn_buy_b"},
    {"btn_cancel", "btn_cancel_a", "btn_cancel_b"},
  };
  int ids[2] = {ID_OK, ID_CANCEL};
  int positions[2][2] = {{this->geometry.width - 106, this->geometry.height - 24}, {this->geometry.width - 61, this->geometry.height - 24}};

  for (int index = 0; index < 2; ++index) {
    if (index == 0) {
      this->buttons[index] = new UIPurchaseButton;
    } else {
      this->buttons[index] = new UIBitmapButton();
    }
    this->buttons[index]->SetBitmap((prefix + names[index][0] + ".bmp").c_str(), 0, 0);
    this->buttons[index]->SetBitmap((prefix + names[index][1] + ".bmp").c_str(), 1, 0);
    this->buttons[index]->SetBitmap((prefix + names[index][2] + ".bmp").c_str(), 2, 0);
    this->buttons[index]->SetSize(this->buttons[index]->BitmapWidth(), this->buttons[index]->BitmapHeight());
    this->buttons[index]->Move(positions[index][0], positions[index][1]);
    this->buttons[index]->SetId(ids[index]);
    this->AddChild(this->buttons[index]);
  }

  this->columns = 1;
  this->visibleRows = (height - 38) / 32;

  this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
}

// INLINED
__forceinline static void PushItem(std::list<ITEM_INFO>& items, const ITEM_INFO& item) {
  items.push_back(item);
}

// OFFSET: 0x00843FA0
// FUNCTION: fn_10563
int UIBarterItemPurchaseWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETINFO: {
    this->saved = reinterpret_cast<ItemPurchaseWndInfo*>(a);
    if (!this->saved) {
      break;
    }
    if (!this->saved->IsValid()) {
      this->saved->Reset();
    }
    this->SendMsg(nullptr, UM_RESIZE, RESIZE_BOTTOM_RIGHT, this->saved->width, this->saved->height, 0);
    this->Move(this->saved->x, this->saved->y);
    break;
  }

  case UM_DROP: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (!mode) {
      break;
    }

    std::pair<bool, BarterMarketItem> found = g_barterMarketItemMgr->FindItem(mode->drag.barterId);
    if (found.first == false) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EXCHANGED_FAILED)), 255, 0, 0, 0);
      mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      break;
    }

    found.second.value = mode->drag.quantity;
    if (g_session.HasItemId(found.second.currencyItemId) == true) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_EXCHANGE_ITEMS)), 255, 0, 0, 0);
      mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      break;
    }

    const char* message;
    char buffer[200];
    CBarterMarketItemMgr* itemMgr = g_barterMarketItemMgr;
    if (itemMgr->HasItemByName(mode->drag.name) == true) {
      int messageId = 0;
      if (g_session.IsEquipItemType(mode->drag.type) == true) {
        mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        messageId = MSI_EQUIPITEM_OLNY_ONE;
      } else if (g_session.IsShadowItemType(mode->drag.type) == true) {
        mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        messageId = MSI_BUY_ONE_AT_A_TIME;
      }
      if (messageId != 0) {
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        message = LookupMessage(messageId);
        goto notice;
      }
    }

    itemMgr = g_barterMarketItemMgr;
    if (mode->drag.quantity + itemMgr->GetAllItemValueByName(mode->drag.name) > 30000) {
      std::memset(buffer, 0, sizeof(buffer));
      StringFormat(buffer, 200, static_cast<std::size_t>(-1), LookupMessage(MSI_LIMIT_BUY_ITEM2), 30000);
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      message = buffer;
    notice:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 255, 0, 0, 0);
      break;
    }

    const int amountById = g_barterMarketItemMgr->GetAmountById(mode->drag.barterId);
    if (amountById < 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EXCHANGED_FAILED)), 255, 0, 0, 0);
      mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      break;
    }

    if (amountById > 0) {
      const int available = g_session.m_maxWeight - g_session.m_weight;
      const float remaining = static_cast<float>(available) - g_barterMarketItemMgr->GetTotalAmount();
      if (static_cast<int>(remaining) / amountById < mode->drag.quantity) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OVER_WEIGHT)), 255, 0, 0, 0);
        mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        break;
      }
    }

    g_barterMarketItemMgr->AddItem(found.second);
    this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    if (UIWindow* window = g_windowMgr.LookupWindow(WID_BARTERMARKETWND)) {
      window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    }
    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
  } break;

  case UM_COMMAND: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (!mode) {
      break;
    }

    switch (a) {
    case ID_OK:
      if (!this->Purchase()) {
        return 0;
      }
      mode->SendMsg(MM_NPC_BARTER_MARKET_PURCHASE, 0, 0, 0, 0);
      mode->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
      g_barterMarketItemMgr->Clear();
      break;
    case ID_CANCEL:
      mode->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
      g_barterMarketItemMgr->Clear();
    }
    break;
  }

  case UM_RESIZE: {
    if (a != 3) {
      break;
    }

    int width = b <= 320 ? static_cast<int>(b) : 320;
    int height = c <= 336 ? static_cast<int>(c) : 336;
    if (width < 232) {
      width = 232;
    }
    if (height < 120) {
      height = 120;
    }
    height = (height - 120) / 32 * 32 + 120;
    width = (width - 280) / 32 * 32 + 280;

    if (width != this->geometry.width || height != this->geometry.height) {
      this->Resize(width, height);
      this->columns = 1;
      const int rowsHeight = this->geometry.height - 38;
      this->visibleRows = rowsHeight / 32;
      this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
      this->scrollBar->Move(this->geometry.width - 15, 14);
      this->scrollBar->Resize(this->scrollBar->geometry.width, rowsHeight);
      this->UpdateScrollBar();
    }

    const int positions[2][2] = {
      {this->geometry.width - 106, this->geometry.height - 24},
      {this->geometry.width - 61, this->geometry.height - 24},
    };
    for (int index = 0; index < 2; ++index) {
      this->buttons[index]->Move(positions[index][0], positions[index][1]);
    }

    g_windowMgr.StoreSnapRectangle(this);
    break;
  }

  case UM_REFRESHITEM: {
    this->items.erase(this->items.begin(), this->items.end());
    std::list<BarterMarketItem>* items = g_barterMarketItemMgr->GetAllItems();
    for (std::list<BarterMarketItem>::iterator it = items->begin(); it != items->end(); ++it) {
      PushItem(this->items, it->ToItemInfo());
    }
    this->Invalidate();
    this->UpdateScrollBar();
    break;
  }

  default:
    return UIItemBaseWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x008446D0
// FUNCTION: fn_10564
int UIBartermarketWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETINFO: {
    this->saved = reinterpret_cast<ItemShopWndInfo*>(a);
    if (a == 0) {
      break;
    }
    if (!this->saved->IsValid()) {
      this->saved->Reset();
    }
    this->SendMsg(nullptr, UM_RESIZE, RESIZE_BOTTOM_RIGHT, this->saved->width, this->saved->height, 0);
    this->Move(this->saved->x, this->saved->y);
    break;
  }

  case UM_DROP: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (!mode) {
      break;
    }

    std::pair<bool, BarterMarketItem> found = g_barterMarketItemMgr->FindAllItem(mode->drag.barterId);
    if (found.first == false) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EXCHANGED_FAILED)), 255, 0, 0, 0);
      mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      break;
    }

    found.second.value = mode->drag.quantity;
    g_barterMarketItemMgr->RemoveItem(found.second);
    if (UIWindow* window = g_windowMgr.LookupWindow(WID_BARTERITEMPURCHASEWND)) {
      window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    }
    this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
  } break;

  case UM_RESIZE: {
    if (a == 7) {
      int width = b <= 320 ? static_cast<int>(b) : 320;
      int height = c <= 336 ? static_cast<int>(c) : 336;
      if (width < 232) {
        width = 232;
      }
      if (height < 120) {
        height = 120;
      }
      width = (width - 280) / 32 * 32 + 280;
      height = (height - 120) / 32 * 32 + 120;

      if (width != this->geometry.width || height != this->geometry.height) {
        this->Resize(width, height);
        this->columns = 1;
        this->visibleRows = (height - this->footerHeight - this->bottomPadding - 17) / 32;
        this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
        this->scrollBar->Move(this->geometry.width - 15, 14);
        this->scrollBar->Resize(this->scrollBar->geometry.width, this->geometry.height - this->footerHeight - this->bottomPadding - 17);
        this->UpdateScrollBar();
      }

      g_windowMgr.StoreSnapRectangle(this);
    }
    break;
  }

  case UM_REFRESHITEM: {
    this->items.erase(this->items.begin(), this->items.end());
    std::list<BarterMarketItem>* items = g_barterMarketItemMgr->GetItems();
    for (std::list<BarterMarketItem>::iterator it = items->begin(); it != items->end(); ++it) {
      PushItem(this->items, it->ToItemInfo());
    }
    this->Invalidate();
    this->UpdateScrollBar();
    break;
  }

  default:
    return UIItemBaseWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x00842570
// FUNCTION: fn_10553
void UIBartermarketWnd::OnCreate(int width, int height) {
  this->resizer = new UIResizer();
  this->resizer->SetSize(16, 16);
  static_cast<UIResizer*>(this->resizer)->SetDirection(7);
  static_cast<UIResizer*>(this->resizer)->SetBitmapName("유저인터페이스\\btn_resize.bmp");
  this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
  static_cast<UIResizer*>(this->resizer)->SetColors(0xFFFF00FF, 0xFFFF00FF);
  this->AddChild(this->resizer);

  this->scrollBar = new UIScrollBar();
  static_cast<UIScrollBar*>(this->scrollBar)->Configure(this->geometry.width - 15, 14, 1, this->geometry.height - this->bottomPadding - 17);
  this->AddChild(this->scrollBar);

  this->columns = 1;
  this->visibleRows = (height - this->bottomPadding - 17) / 32;

  this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
}

// INLINED
static int CountInventoryItem(int itemId) {
  const int count = g_session.GetNumInventoryItems();
  for (int i = 0; i < count; ++i) {
    ITEM_INFO item = g_session.GetInventoryItemAt(i);
    if (std::atoi(item.itemId.c_str()) == itemId) {
      return item.quantity;
    }
  }
  return 0;
}

// OFFSET: 0x008426E0
// FUNCTION: fn_10554
void UIBarterItemPurchaseWnd::Paint() {
  this->DrawTitleBar(false, LookupMessage(MSI_BARTER_ITEMLIST), 0);
  if (this->geometry.height == 17) {
    return;
  }

  const int leftHeight = this->geometry.height - 38;
  const int leftTiles = leftHeight / 8 + (leftHeight % 8 != 0);
  for (int tile = 0; tile < leftTiles; ++tile) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_left.bmp")));
    this->DrawBitmap(0, tile * 8 + 17, bitmap, false);
  }
  const int rightHeight = this->geometry.height - 38;
  const int rightTiles = rightHeight / 8 + (rightHeight % 8 != 0);
  for (int tile = 0; tile < rightTiles; ++tile) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_right.bmp")));
    this->DrawBitmap(this->geometry.width - bitmap->image.width, tile * 8 + 17, bitmap, false);
  }

  unsigned red;
  unsigned green;
  unsigned blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  const int rightRemainder = (this->geometry.width - 60) % 32;
  this->FillRegion(20, 17, rightRemainder, this->geometry.height - 38, RGB(red, green, blue));
  const int bottomRemainder = (this->geometry.height - 38) % 32;
  const int bottomY = (this->geometry.height - 38) / 32 * 32 + 17;
  this->FillRegion(20, bottomY, this->geometry.width - 24, bottomRemainder, RGB(red, green, blue));
  this->DrawButtonBar(2, 0, 1);

  const int rows = (this->geometry.height - 38) / 32;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  this->FillRegion(40, 17, this->geometry.width - 50, rows * 32, RGB(red, green, blue));

  for (int row = 0; row < rows; ++row) {
    this->DrawItemSlotFrame(40, row * 32 + 17);
  }

  int visible = 0;
  int index = 0;
  std::list<BarterMarketItem>* items = g_barterMarketItemMgr->GetAllItems();
  for (std::list<BarterMarketItem>::iterator it = items->begin(); it != items->end(); ++it, ++index) {
    if (index < this->scroll * this->columns) {
      continue;
    }

    const int row = visible / this->columns;
    const int column = visible % this->columns;
    const int x = column * 32;
    const int y = row * 32;
    if (this->hovered == index) {
      unsigned hoverRed;
      unsigned hoverGreen;
      unsigned hoverBlue;
      g_skinInfo.PaletteChannels(6, 2, hoverRed, hoverGreen, hoverBlue);
      this->FillRegion(x + 72, y + 19, 0xBF, 0x1C, RGB(hoverRed, hoverGreen, hoverBlue));
    }

    const ITEM_INFO item = it->ToItemInfo();
    this->DrawItemAndQuantity(x + 44, y + 21, item, 0, 0);
    this->DrawWrappedItemName(x + 76, y + 29, 100, &item, 0, 0, 12);
    char iconId[64] = {};
    StringFormat(iconId, sizeof(iconId), static_cast<std::size_t>(-1), "%d", it->currencyItemId);
    this->DrawItemIconFromId(this->geometry.width - 70, y + 21, iconId, 1);
    char amount[64] = {};
    if (it->currencyAmount > 0) {
      const int bytes = StringFormat(amount, sizeof(amount), static_cast<std::size_t>(-1), "%d", it->value * it->currencyAmount);
      this->DrawRightAlignedText(this->geometry.width - 25, y + 29, amount, bytes, 0, 12, 0, 0);
    }

    if (++visible == this->visibleRows * this->columns) {
      break;
    }
  }
}

// INLINED
static void DrawEntryItemName(UIFrameWnd* window, int x, int y, int width, const ITEM_INFO& item) {
  window->DrawWrappedItemName(x, y, width, &item, 0, 0, 12);
}

// OFFSET: 0x00842BF0
// FUNCTION: fn_10555
void UIBartermarketWnd::Paint() {
  this->DrawTitleBar(false, LookupMessage(MSI_SHOPITEMS), 0);
  if (this->geometry.height == 17) {
    return;
  }

  int tiles = (this->geometry.height - this->bottomPadding - 17) / 8 + ((this->geometry.height - this->bottomPadding - 17) % 8 != 0);
  for (int tile = 0; tile < tiles; ++tile) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_left.bmp")));
    this->DrawBitmap(0, tile * 8 + 17, bitmap, false);
  }
  tiles = (this->geometry.height - this->bottomPadding - 17) / 8 + ((this->geometry.height - this->bottomPadding - 17) % 8 != 0);
  for (int tile = 0; tile < tiles; ++tile) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_right.bmp")));
    this->DrawBitmap(this->geometry.width - bitmap->image.width, tile * 8 + 17, bitmap, false);
  }

  {
    unsigned red;
    unsigned green;
    unsigned blue;
    g_skinInfo.PaletteChannels(2, 2, red, green, blue);
    const int rightRemainder = (this->geometry.width - 60) % 32;
    this->FillRegion(20, 17, rightRemainder, this->geometry.height - this->bottomPadding - 17, RGB(red, green, blue));
    const int bottomRemainder = (this->geometry.height - this->bottomPadding - 17) % 32;
    const int bottomY = (this->geometry.height - this->bottomPadding - 17) / 32 * 32 + 17;
    this->FillRegion(20, bottomY, this->geometry.width - 24, bottomRemainder, RGB(red, green, blue));
  }
  this->DrawButtonBar(2, 0, 1);

  const int columns = (this->geometry.width - 40) / 32;
  const int rows = (this->geometry.height - this->footerHeight - this->bottomPadding - 17) / 32;
  for (int row = 0; row < rows; ++row) {
    this->DrawItemSlotFrame(40, row * 32 + 17);
  }
  unsigned red;
  unsigned green;
  unsigned blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  this->FillRegion(72, 17, columns * 32 - 32, rows * 32, RGB(red, green, blue));

  int index = 0;
  std::list<BarterMarketItem> items = *g_barterMarketItemMgr->GetItems();
  int visible = 0;
  for (std::list<BarterMarketItem>::iterator it = items.begin(); it != items.end(); ++it, ++index) {
    if (index < this->scroll * this->columns) {
      continue;
    }

    const int x = visible % this->columns * 32;
    const int y = visible / this->columns * 32;
    if (this->hovered == index) {
      unsigned hoverRed;
      unsigned hoverGreen;
      unsigned hoverBlue;
      g_skinInfo.PaletteChannels(6, 2, hoverRed, hoverGreen, hoverBlue);
      this->FillRegion(x + 72, y + 19, this->geometry.width - 0x58, 0x1C, RGB(hoverRed, hoverGreen, hoverBlue));
    }

    const int iconY = y + 21;
    if (it->flag_38 == true) {
      this->DrawItemIcon(x + 44, iconY, it->ToItemInfo(), 0);
    } else {
      this->DrawItemAndQuantity(x + 44, iconY, it->ToItemInfo(), 0, 0);
    }
    DrawEntryItemName(this, x + 76, y + 29, 120, it->ToItemInfo());
    char iconId[64];
    StringFormat(iconId, sizeof(iconId), static_cast<std::size_t>(-1), "%d", it->currencyItemId);
    this->DrawItemIconFromId(this->geometry.width - 70, iconY, iconId, 1);
    if (it->currencyAmount > 0) {
      char amount[64];
      const int bytes = StringFormat(amount, sizeof(amount), static_cast<std::size_t>(-1), "%d", it->currencyAmount);
      this->DrawRightAlignedText(this->geometry.width - 25, y + 29, amount, bytes, 0, 12, 0, 0);
    }

    if (++visible == this->visibleRows * this->columns) {
      ++index;
      break;
    }
  }
}

// OFFSET: 0x00840100
// FUNCTION: fn_10538
UIBarterItemPurchaseWnd::UIBarterItemPurchaseWnd() : UIItemPurchaseWnd() {
}

// OFFSET: 0x00840160
// FUNCTION: fn_10539
UIBartermarketWnd::UIBartermarketWnd() : UIItemShopWnd() {
}

struct PairStringIntDtor {
  /* 0000 */ std::string first;
  /* 0018 */ int second;

  ~PairStringIntDtor();
};

// OFFSET: 0x008402A0
// FUNCTION: fn_47698
PairStringIntDtor::~PairStringIntDtor() {
}
