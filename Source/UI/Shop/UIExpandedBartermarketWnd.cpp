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
#include "UI/Buttons/ButtonState.h"
#include "UI/Lists/UIScrollBar.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <fmt/core.h>
#include <format>
#include <map>
#include <new>
#include <string>

// OFFSET: 0x00844BE0
// FUNCTION: fn_10567
UIExpandedBarterItemPurchaseWnd::UIExpandedBarterItemPurchaseWnd()
    : UIFrameWnd(0) {
  this->resizer = nullptr;
  this->scrollBar = nullptr;
  this->firstRow = 0;
  this->rowCount = 0;
  this->hoveredRow = 0;
  this->scrollEnabled = 0;
}

// OFFSET: 0x00844D00
// FUNCTION: fn_10569
UIExpandedBartermarketWnd::UIExpandedBartermarketWnd()
    : UIFrameWnd(0) {
  this->resizer = nullptr;
  this->scrollBar = nullptr;
  this->firstRow = 0;
  this->rowCount = 0;
  this->hoveredRow = 0;
  this->scrollEnabled = 0;
}

// OFFSET: 0x00845940
// FUNCTION: fn_10576
void UIExpandedBarterItemPurchaseWnd::DragAndDrop(int x, int y, std::intptr_t value) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  if (drag->source == DRAG_BARTER_MARKET) {
    if (g_session.IsEquipItemType(drag->type) == true || g_session.IsShadowItemType(drag->type) == true) {
      this->SendMsg(0, UM_DROP, 0, 0, 0, 0);
      return;
    }
    g_windowMgr.ShowWindowById(WID_ITEMDROPCNTWND, 1);
    g_windowMgr.LookupWindow(WID_ITEMDROPCNTWND)->SendMsg(0, UM_SETSTATE, ITEM_DROP_COUNT_EXPANDED_BARTER_PURCHASE, 0, 0, 0);
  } else {
    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
  }
}

// OFFSET: 0x008459F0
// FUNCTION: fn_10577
void UIExpandedBartermarketWnd::DragAndDrop(int x, int y, std::intptr_t value) {
  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  if (drag->source != DRAG_EXPANDED_BARTER) {
    g_modeMgr.GetGameMode()->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    return;
  }
  if (drag->quantity == 1) {
    this->SendMsg(0, UM_DROP, 0, 0, 0, 0);
    return;
  }
  g_windowMgr.ShowWindowById(WID_ITEMDROPCNTWND, 1);
  g_windowMgr.LookupWindow(WID_ITEMDROPCNTWND)->SendMsg(0, UM_SETSTATE, ITEM_DROP_COUNT_EXPANDED_BARTER_MARKET, 0, 0, 0);
}

// OFFSET: 0x00845A70
// FUNCTION: fn_50848
void UIExpandedBarterItemPurchaseWnd::DrawBackground() {
  const int leftTiles = (this->geometry.height - 46) / 8 + ((this->geometry.height - 46) % 8 != 0);
  for (int tile = 0; tile < leftTiles; ++tile) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_left.bmp")));
    this->DrawBitmap(0, tile * 8 + 17, bitmap, false);
  }
  const int rightTiles = (this->geometry.height - 46) / 8 + ((this->geometry.height - 46) % 8 != 0);
  for (int tile = 0; tile < rightTiles; ++tile) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_right.bmp")));
    this->DrawBitmap(this->geometry.width - bitmap->image.width, tile * 8 + 17, bitmap, false);
  }

  this->DrawButtonBar(2, 0, 1);
  unsigned red;
  unsigned green;
  unsigned blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  this->FillRegion(20, 17, this->geometry.width - 40, this->geometry.height - 46, RGB(red, green, blue));
}

// OFFSET: 0x00845BC0
// FUNCTION: fn_50849
void UIExpandedBartermarketWnd::DrawBackground() {
  const int leftTiles = (this->geometry.height - 46) / 8 + ((this->geometry.height - 46) % 8 != 0);
  for (int tile = 0; tile < leftTiles; ++tile) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_left.bmp")));
    this->DrawBitmap(0, tile * 8 + 17, bitmap, false);
  }
  const int rightTiles = (this->geometry.height - 46) / 8 + ((this->geometry.height - 46) % 8 != 0);
  for (int tile = 0; tile < rightTiles; ++tile) {
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_right.bmp")));
    this->DrawBitmap(this->geometry.width - bitmap->image.width, tile * 8 + 17, bitmap, false);
  }

  unsigned red;
  unsigned green;
  unsigned blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  this->FillRegion(20, 17, this->geometry.width - 40, this->geometry.height - 46, RGB(red, green, blue));
}

// OFFSET: 0x00845D00
// FUNCTION: fn_50861
void UIExpandedBarterItemPurchaseWnd::DrawEntryFrames(const BarterMarketEntry& entry, int row) {
  this->DrawItemSlotFrame(40, row * 64 + 17);
  for (unsigned slot = 0; slot < entry.chunks.size(); ++slot) {
    this->DrawItemSlotFrame(72 + slot * 42, row * 64 + 49);
  }
}

// OFFSET: 0x00845D60
// FUNCTION: fn_50862
void UIExpandedBartermarketWnd::DrawEntryFrames(const BarterMarketEntry& entry, int row) {
  this->DrawItemSlotFrame(40, row * 64 + 17);
  for (unsigned slot = 0; slot < entry.chunks.size(); ++slot) {
    this->DrawItemSlotFrame(72 + slot * 42, row * 64 + 49);
  }
}

// OFFSET: 0x00845DC0
// FUNCTION: fn_50863
void UIExpandedBarterItemPurchaseWnd::DrawHoverRegion(int x, int y) {
  unsigned hoverRed;
  unsigned hoverGreen;
  unsigned hoverBlue;
  g_skinInfo.PaletteChannels(6, 2, hoverRed, hoverGreen, hoverBlue);
  this->FillRegion(x + 32, y + 2, this->geometry.width - 90, 60, RGB(hoverRed, hoverGreen, hoverBlue));
}

// OFFSET: 0x00845E20
// FUNCTION: fn_50864
void UIExpandedBartermarketWnd::DrawHoverRegion(int x, int y) {
  unsigned hoverRed;
  unsigned hoverGreen;
  unsigned hoverBlue;
  g_skinInfo.PaletteChannels(6, 2, hoverRed, hoverGreen, hoverBlue);
  this->FillRegion(x + 32, y + 2, this->geometry.width - 90, 60, RGB(hoverRed, hoverGreen, hoverBlue));
}

// OFFSET: 0x008468A0
// FUNCTION: fn_51581
bool UIExpandedBarterItemPurchaseWnd::IsInEntryArea(int x, int y) {
  return x >= 40 && x < this->geometry.width - 20 && y >= 17 && this->rowCount * 64 + 17 > y;
}

// OFFSET: 0x008468E0
// FUNCTION: fn_51587
bool UIExpandedBartermarketWnd::IsInEntryArea(int x, int y) {
  return x >= 40 && x < this->geometry.width - 20 && y >= 17 && this->rowCount * 64 + 17 > y;
}

// OFFSET: 0x00846920
// FUNCTION: fn_51589
bool UIExpandedBarterItemPurchaseWnd::ExceedsItemLimit(int count, int added) {
  return count + added > 30000;
}

// OFFSET: 0x00845F60
// FUNCTION: fn_10578
std::pair<bool, BarterMarketEntry> UIExpandedBarterItemPurchaseWnd::GetEntryAt(int x, int y) {
  if (!this->IsInEntryArea(x, y)) {
    return std::make_pair(false, BarterMarketEntry());
  }

  const int row = (y - 17) / 64;
  int visible = 0;
  int index = 0;
  for (std::list<BarterMarketEntry>::const_iterator it = this->entries.begin(); it != this->entries.end(); ++it, ++index) {
    if (index >= this->firstRow) {
      if (visible == row) {
        return std::make_pair(true, *it);
      }
      ++visible;
    }
  }
  return std::make_pair(false, BarterMarketEntry());
}

// OFFSET: 0x00846110
// FUNCTION: fn_10579
std::pair<bool, BarterMarketEntry> UIExpandedBartermarketWnd::GetEntryAt(int x, int y) {
  if (!this->IsInEntryArea(x, y)) {
    return std::make_pair(false, BarterMarketEntry());
  }

  int visible = 0;
  int index = 0;
  for (std::list<BarterMarketEntry>::iterator it = this->entries.begin(); it != this->entries.end(); ++it, ++index) {
    if (index >= this->firstRow) {
      if (visible == (y - 17) / 64) {
        return std::make_pair(true, *it);
      }
      ++visible;
    }
  }
  return std::make_pair(false, BarterMarketEntry());
}

// OFFSET: 0x008462C0
// FUNCTION: fn_10580
std::pair<bool, BarterMarketEntry> UIExpandedBarterItemPurchaseWnd::GetEntryOrChunkAt(int x, int y) {
  if (!this->IsInEntryArea(x, y)) {
    return std::make_pair(false, BarterMarketEntry());
  }

  const int offsetY = y - 17;
  const int row = offsetY / 64;
  int visible = 0;
  int index = 0;
  for (std::list<BarterMarketEntry>::iterator it = this->entries.begin(); it != this->entries.end(); ++it, ++index) {
    if (index >= this->firstRow) {
      if (visible == row) {
        BarterMarketEntry entry;
        if ((offsetY / 32) & 1) {
          int column = 0;
          for (std::vector<BarterChunk16>::iterator chunk = it->chunks.begin(); chunk != it->chunks.end(); ++chunk, ++column) {
            if (x > column * 42 + 72 && x < column * 42 + 114) {
              entry.itemType = chunk->itemType;
              entry.refine = chunk->refine;
              char buffer[16] = {};
              entry.name = _itoa(chunk->itemId, buffer, 10);
              return std::make_pair(true, entry);
            }
          }
        }
        if (x > 40 && x < 72) {
          entry = *it;
          return std::make_pair(true, entry);
        }
      }
      ++visible;
    }
  }
  return std::make_pair(false, BarterMarketEntry());
}

// OFFSET: 0x00846590
// FUNCTION: fn_10581
std::pair<bool, BarterMarketEntry> UIExpandedBartermarketWnd::GetEntryOrChunkAt(int x, int y) {
  if (!this->IsInEntryArea(x, y)) {
    return std::make_pair(false, BarterMarketEntry());
  }

  const int offsetY = y - 17;
  int visible = 0;
  int index = 0;
  const int row = offsetY / 64;
  for (std::list<BarterMarketEntry>::iterator it = this->entries.begin(); it != this->entries.end(); ++it, ++index) {
    if (index >= this->firstRow) {
      if (visible == row) {
        BarterMarketEntry entry;
        if ((offsetY / 32) & 1) {
          int column = 0;
          for (std::vector<BarterChunk16>::iterator chunk = it->chunks.begin(); chunk != it->chunks.end(); ++chunk, ++column) {
            if (x > column * 42 + 72 && x < column * 42 + 114) {
              entry.refine = chunk->refine;
              char buffer[16] = {};
              entry.name = _itoa(chunk->itemId, buffer, 10);
              entry.itemType = chunk->itemType;
              return std::make_pair(true, entry);
            }
          }
        }
        if (x > 40 && x < 72) {
          entry = *it;
          return std::make_pair(true, entry);
        }
      }
      ++visible;
    }
  }
  return std::make_pair(false, BarterMarketEntry());
}

// OFFSET: 0x00849030
// FUNCTION: fn_10594
void UIExpandedBarterItemPurchaseWnd::OnWheel(int delta) {
  if (this->scrollEnabled == 1) {
    int step = this->rowCount - 1;
    if (step > 3) {
      step = 3;
    }
    this->SendMsg(this->scrollBar, UM_SCROLLVERT, delta > 0 ? -step : step, 0, 0, 0);
  }
}

// OFFSET: 0x00849080
// FUNCTION: fn_10595
void UIExpandedBartermarketWnd::OnWheel(int delta) {
  if (this->scrollEnabled == 1) {
    int step = this->rowCount - 1;
    if (step > 3) {
      step = 3;
    }
    this->SendMsg(this->scrollBar, UM_SCROLLVERT, delta > 0 ? -step : step, 0, 0, 0);
  }
}

// OFFSET: 0x008490D0
// FUNCTION: fn_10596
void UIExpandedBarterItemPurchaseWnd::UpdateScrollBar() {
  if (!this->scrollBar) {
    return;
  }

  const int rows = this->rowCount;
  const int count = static_cast<int>(this->entries.size());
  int overflow = count - rows;
  if (overflow < 0) {
    overflow = 0;
  }

  if (overflow != 0) {
    this->scrollEnabled = 1;
    this->scrollBar->SetRange(overflow, rows, count);

    int position = this->firstRow;
    if (position < 0) {
      this->firstRow = 0;
      position = 0;
    }

    const int limit = count - this->rowCount;
    if (position > limit) {
      this->firstRow = limit;
      position = limit;
    }

    this->scrollBar->SetPosition(position);
  } else {
    this->scrollEnabled = 0;
    this->firstRow = 0;
    this->scrollBar->SetRange(0, rows, count);
  }

  this->scrollBar->Invalidate();
}

// OFFSET: 0x00849170
// FUNCTION: fn_10597
void UIExpandedBartermarketWnd::UpdateScrollBar() {
  if (!this->scrollBar) {
    return;
  }

  const int rows = this->rowCount;
  const int count = static_cast<int>(this->entries.size());
  int overflow = count - rows;
  if (overflow < 0) {
    overflow = 0;
  }

  if (overflow != 0) {
    this->scrollEnabled = 1;
    this->scrollBar->SetRange(overflow, rows, count);

    int position = this->firstRow;
    if (position < 0) {
      this->firstRow = 0;
      position = 0;
    }

    const int limit = count - this->rowCount;
    if (position > limit) {
      this->firstRow = limit;
      position = limit;
    }

    this->scrollBar->SetPosition(position);
  } else {
    this->scrollEnabled = 0;
    this->firstRow = 0;
    this->scrollBar->SetRange(0, rows, count);
  }

  this->scrollBar->Invalidate();
}

// OFFSET: 0x00849210
// FUNCTION: fn_10598
int UIExpandedBarterItemPurchaseWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_DROP: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    std::pair<bool, BarterMarketEntry> found = g_expandedBarterMarketItemMgr->FindItem(mode->drag.barterId);
    if (!found.first) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EXCHANGED_FAILED)), 255, 0, 0, 0);
      mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      break;
    }

    found.second.value = mode->drag.quantity;
    for (std::vector<BarterChunk16>::iterator chunk = found.second.chunks.begin(); chunk != found.second.chunks.end(); ++chunk) {
      ITEM_INFO owned = g_session.LookupClientItemByIdentity(chunk->itemId);
      if (owned.itemIndex > 0) {
        mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_EXCHANGE_ITEMS)), 255, 0, 0, 0);
        return 0;
      }

      if (g_session.HasItemCount(chunk->itemId, chunk->refine) == true) {
        if (this->GetInventoryItemCount(chunk->itemId, chunk->refine) <= 0) {
          mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
          g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_EXCHANGE_ITEMS)), 255, 0, 0, 0);
          return 0;
        }
      }
    }

    if (g_session.IsEquipItemType(mode->drag.type) == true) {
      CExpandedBarterMarketItemMgr* itemMgr = g_expandedBarterMarketItemMgr;
      if (itemMgr->HasEntryByName(mode->drag.name) == true) {
        mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EQUIPITEM_OLNY_ONE)), 255, 0, 0, 0);
        return 0;
      }
    } else if (g_session.IsShadowItemType(mode->drag.type) == true) {
      CExpandedBarterMarketItemMgr* itemMgr = g_expandedBarterMarketItemMgr;
      if (itemMgr->HasEntryByName(mode->drag.name) == true) {
        mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BUY_ONE_AT_A_TIME)), 255, 0, 0, 0);
        return 0;
      }
    }

    const int value = g_expandedBarterMarketItemMgr->GetValueById(mode->drag.barterId);
    if (this->ExceedsItemLimit(mode->drag.quantity, value)) {
      char buffer[200];
      std::memset(buffer, 0, sizeof(buffer));
      StringFormat(buffer, sizeof(buffer), static_cast<std::size_t>(-1), LookupMessage(MSI_EXCHANGE_ITEM_CNT), 30000);
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 255, 0, 0, 0);
      return 0;
    }

    const int factor = static_cast<int>(g_expandedBarterMarketItemMgr->GetItemFactorById(mode->drag.barterId));
    if (factor < 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EXCHANGED_FAILED)), 255, 0, 0, 0);
      mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      break;
    }

    if (factor > 0) {
      const int available = g_session.m_maxWeight - g_session.m_weight;
      const float remaining = static_cast<float>(available) - g_expandedBarterMarketItemMgr->GetWeightedTotal();
      if (static_cast<int>(remaining) / factor < mode->drag.quantity) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OVER_WEIGHT)), 255, 0, 0, 0);
        mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        break;
      }
    }

    if (static_cast<__int64>(mode->drag.quantity * found.second.price) + g_expandedBarterMarketItemMgr->total > g_session.m_zeny) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INSUFFICIENT_MONEY)), 255, 0, 0, 0);
      mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      break;
    }

    g_expandedBarterMarketItemMgr->AddEntry(found.second);
    this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    g_windowMgr.LookupWindow(WID_EXPANDEDBARTERMARKETWND)->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
  } break;

  case UM_COMMAND: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    switch (a) {
    case ID_OK:
      if (this->Purchase()) {
        mode->SendMsg(MM_NPC_EXPANDED_BARTER_MARKET_PURCHASE, 0, 0, 0, 0);
        mode->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
        g_expandedBarterMarketItemMgr->Clear();
        return 0;
      }
      break;
    case ID_CANCEL:
      mode->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
      g_expandedBarterMarketItemMgr->Clear();
      return 0;
    }
    break;
  }

  case UM_RESIZE: {
    if (a != 3) {
      break;
    }

    int height = c;
    if (height < 366) {
      height = 366;
    } else if (height > 549.0f) {
      height = 549;
    }
    height = height / 64 * 64;

    if (height != this->geometry.height) {
      this->Resize(this->geometry.width, height);
      this->rowCount = (height - 46) / 64;
      this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
      this->scrollBar->Move(this->geometry.width - 15, 14);
      this->scrollBar->Resize(this->scrollBar->geometry.width, this->geometry.height - 46);
      this->UpdateScrollBar();
    }

    this->buyButton->Move(this->geometry.width - 105, this->geometry.height - 24);
    this->cancelButton->Move(this->geometry.width - 60, this->geometry.height - 24);
    g_windowMgr.StoreSnapRectangle(this);
    break;
  }

  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->firstRow;
    if (message == UM_SCROLLVERTPAGEUP) {
      this->firstRow = previous - this->rowCount + 1;
    } else {
      if (message == UM_SCROLLVERTPAGEDOWN) {
        a = this->rowCount - 1;
      }
      this->firstRow = a + previous;
    }

    if (previous != this->firstRow) {
      this->UpdateScrollBar();
      this->Invalidate();
    }
    return this->firstRow - previous;
  }

  case UM_REFRESHITEM: {
    this->entries.erase(this->entries.begin(), this->entries.end());
    std::vector<BarterMarketEntry>* entries = g_expandedBarterMarketItemMgr->GetEntries();
    for (std::vector<BarterMarketEntry>::iterator it = entries->begin(); it != entries->end(); ++it) {
      this->entries.push_back(*it);
    }
    this->Invalidate();
    this->UpdateScrollBar();
    break;
  }

  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x00849B30
// FUNCTION: fn_10599
int UIExpandedBartermarketWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_DROP: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    std::pair<bool, BarterMarketEntry> found = g_expandedBarterMarketItemMgr->FindEntry(mode->drag.barterId);
    if (!found.first) {
      mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      break;
    }

    found.second.value = mode->drag.quantity;
    g_expandedBarterMarketItemMgr->RemoveEntry(found.second);
    g_windowMgr.LookupWindow(WID_EXPANDEDBARTERITEMPURCHASEWND)->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
  } break;

  case UM_RESIZE: {
    if (a != 7) {
      break;
    }

    int width = b;
    int height = c;
    if (width < 366) {
      width = 366;
    } else if (width > 439.2f) {
      width = 439;
    }
    if (height < 366) {
      height = 366;
    } else if (height > 549.0f) {
      height = 549;
    }
    height = height / 64 * 64;

    if (width != this->geometry.width || height != this->geometry.height) {
      this->Resize(width, height);
      this->rowCount = (height - 46) / 64;
      this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
      this->scrollBar->Move(this->geometry.width - 15, 14);
      this->scrollBar->Resize(this->scrollBar->geometry.width, this->geometry.height - 46);
      this->UpdateScrollBar();
    }
    g_windowMgr.StoreSnapRectangle(this);
    break;
  }

  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->firstRow;
    if (message == UM_SCROLLVERTPAGEUP) {
      this->firstRow = previous - this->rowCount + 1;
    } else {
      if (message == UM_SCROLLVERTPAGEDOWN) {
        a = this->rowCount - 1;
      }
      this->firstRow = a + previous;
    }

    if (previous != this->firstRow) {
      this->UpdateScrollBar();
      this->Invalidate();
    }
    return this->firstRow - previous;
  }

  case UM_REFRESHITEM: {
    this->entries.clear();
    std::vector<BarterMarketEntry>* items = g_expandedBarterMarketItemMgr->GetItems();
    for (std::vector<BarterMarketEntry>::iterator it = items->begin(); it != items->end(); ++it) {
      this->entries.push_back(*it);
    }
    this->Invalidate();
    this->UpdateScrollBar();
    break;
  }

  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x00845E80
// FUNCTION: fn_51568
__forceinline int UIExpandedBarterItemPurchaseWnd::GetEntryIndexAt(int x, int y) {
  if (!this->IsInEntryArea(x, y)) {
    return -1;
  }

  const int row = (y - 17) / 64;
  int visible = 0;
  int index = 0;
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

// OFFSET: 0x008481E0
// FUNCTION: fn_10587
void UIExpandedBarterItemPurchaseWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
  }

  const int previous = this->hoveredRow;
  this->hoveredRow = this->GetEntryIndexAt(x, y);
  if (previous != this->hoveredRow) {
    this->Invalidate();
  }

  std::pair<bool, BarterMarketEntry> found = this->GetEntryAt(x, y);
  if (found.first == true) {
    if (CGameMode* mode = g_modeMgr.GetGameMode()) {
      mode->BeginDragBarterEntry(DRAG_EXPANDED_BARTER, found.second, found.second.value, -1);
    }
  }
}

// OFFSET: 0x00845EF0
// FUNCTION: fn_51575
__forceinline int UIExpandedBartermarketWnd::GetEntryIndexAt(int x, int y) {
  if (!this->IsInEntryArea(x, y)) {
    return -1;
  }

  const int row = (y - 17) / 64;
  int visible = 0;
  int index = 0;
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

// OFFSET: 0x00848320
// FUNCTION: fn_10588
void UIExpandedBartermarketWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
  }

  const int previous = this->hoveredRow;
  this->hoveredRow = this->GetEntryIndexAt(x, y);
  if (previous != this->hoveredRow) {
    this->Invalidate();
  }

  std::pair<bool, BarterMarketEntry> found = this->GetEntryAt(x, y);
  if (found.first == true) {
    if (found.second.value == 0) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_OUT_OF_STOCK)), 255, 0, 0, 0);
      return;
    }

    if (CGameMode* mode = g_modeMgr.GetGameMode()) {
      mode->BeginDragBarterEntry(DRAG_BARTER_MARKET, found.second, 1, -1);
    }
  }
}

// OFFSET: 0x00848E70
// FUNCTION: fn_10592
void UIExpandedBarterItemPurchaseWnd::OnRBtnDown(int x, int y) {
  std::pair<bool, BarterMarketEntry> found = this->GetEntryOrChunkAt(x, y);
  if (found.first == true) {
    UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
    ITEM_INFO item = found.second.ToItemInfo();
    if (window) {
      window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
    }
  }
}

// OFFSET: 0x00848F50
// FUNCTION: fn_10593
void UIExpandedBartermarketWnd::OnRBtnDown(int x, int y) {
  std::pair<bool, BarterMarketEntry> found = this->GetEntryOrChunkAt(x, y);
  if (found.first == true) {
    UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
    if (window) {
      ITEM_INFO item = found.second.ToItemInfo();
      window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
    }
  }
}

// OFFSET: 0x008484A0
// FUNCTION: fn_10589
void UIExpandedBarterItemPurchaseWnd::OnMouseHover(int x, int y) {
  std::pair<bool, BarterMarketEntry> found = this->GetEntryAt(x, y);
  if (!found.first || x <= 40 || x >= 72) {
    return;
  }
  int tooltipX = x;
  int tooltipY = (y - 17) / 64 * 64 + 1;
  this->ToScreen(tooltipX, tooltipY);
  std::string text;
  int index = 1;
  for (std::vector<BarterChunk16>::iterator chunk = found.second.chunks.begin(); chunk != found.second.chunks.end(); ++chunk, ++index) {
    ITEM_DESC description = FindItemDescription(chunk->itemId);
    const char* name = description.identifiedName;
    if (chunk->refine > 0) {
      text += "+";
      char buffer[12];
      _itoa(chunk->refine, buffer, 10);
      text += buffer;
      text += " ";
    }
    text += FormatOwnedString(LookupMessage(MSI_BARTERITEM_NAME_COUNT), name, chunk->amount * found.second.value);
    if (index != static_cast<int>(found.second.chunks.size())) {
      text += "\n";
    }
  }
  CGameMode* tooltip = g_modeMgr.GetGameMode();
  ITEM_INFO info = found.second.ToItemInfo();
  if (tooltip) {
    tooltip->ShowTooltip(text.c_str(), tooltipX, tooltipY, g_session.GetItemNameColor(info), 0, 1);
  }
}

// OFFSET: 0x00848B80
// FUNCTION: fn_10591
void UIExpandedBartermarketWnd::OnMouseHover(int x, int y) {
  std::pair<bool, BarterMarketEntry> found = this->GetEntryAt(x, y);
  if (!found.first || x <= 40 || x >= 72) {
    return;
  }
  int tooltipX = x;
  int tooltipY = (y - 17) / 64 * 64 + 1;
  this->ToScreen(tooltipX, tooltipY);
  std::string text;
  int index = 1;
  for (std::vector<BarterChunk16>::iterator chunk = found.second.chunks.begin(); chunk != found.second.chunks.end(); ++chunk, ++index) {
    ITEM_DESC description = FindItemDescription(chunk->itemId);
    const char* name = description.identifiedName;
    if (chunk->refine > 0) {
      text += "+";
      char buffer[12];
      _itoa(chunk->refine, buffer, 10);
      text += buffer;
      text += " ";
    }
    text += FormatOwnedString(LookupMessage(MSI_BARTERITEM_NAME_COUNT), name, chunk->amount);
    if (index != static_cast<int>(found.second.chunks.size())) {
      text += "\n";
    }
  }
  CGameMode* tooltip = g_modeMgr.GetGameMode();
  ITEM_INFO info = found.second.ToItemInfo();
  if (tooltip) {
    tooltip->ShowTooltip(text.c_str(), tooltipX, tooltipY, g_session.GetItemNameColor(info), 0, 1);
  }
}

// OFFSET: 0x00846940
// FUNCTION: fn_10582
std::string UIExpandedBarterPurchaseButton::FormatChunkText(int refine, std::string name, int amount) {
  std::string text("");
  if (refine > 0) {
    char buffer[5] = {};
    _itoa(refine, buffer, 10);
    text += "+" + std::string(buffer) + " ";
  }
  char line[1024];
  std::memset(line, 0, sizeof(line));
  StringFormat(line, sizeof(line), static_cast<std::size_t>(-1), LookupMessage(MSI_BARTERITEM_NAME_COUNT), name.c_str(), amount);
  text += std::string(line);
  return text;
}

// OFFSET: 0x00848790
// FUNCTION: fn_10590
void UIExpandedBarterPurchaseButton::OnMouseHover(int x, int y) {
  int tooltipX;
  int tooltipY;
  std::string text;
  std::vector<BarterChunk16> chunks = *g_expandedBarterMarketItemMgr->GetChunks();
  int index = 0;
  for (std::vector<BarterChunk16>::iterator chunk = chunks.begin(); chunk != chunks.end();) {
    ITEM_DESC description(ITEM_DESC::InlineCopy, FindItemDescription(chunk->itemId));
    if (index == 30) {
      text += "...";
      break;
    }
    text += this->FormatChunkText(chunk->refine, description.identifiedName, chunk->amount);
    if (index != static_cast<int>(chunks.size()) - 1) {
      text += "\n";
    }
    ++chunk;
    ++index;
  }
  const auto total = g_expandedBarterMarketItemMgr->total;
  if (total > 0) {
    text += "\n" + static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_TOTAL_NEED_MONEY), total));
  }
  if (!text.empty()) {
    tooltipX = 0;
    tooltipY = -4 - index * 16;
    this->ToScreen(tooltipX, tooltipY);
    CMode* tooltip = g_modeMgr.currentMode;
    if (tooltip) {
      tooltip->ShowTooltip(text.c_str(), tooltipX, tooltipY, 0xFFFFFFFF, 0, 1);
    }
  }
}


// OFFSET: 0x00846DB0
// FUNCTION: fn_50865
int UIExpandedBarterItemPurchaseWnd::GetInventoryItemCount(int itemId) {
  const int count = g_session.GetNumInventoryItems();
  for (int i = 0; i < count; ++i) {
    ITEM_INFO item = g_session.GetInventoryItemAt(i);
    if (std::atoi(item.itemId.c_str()) == itemId) {
      return item.quantity;
    }
  }
  return 0;
}

// OFFSET: 0x00846EB0
// FUNCTION: fn_50866
int UIExpandedBarterItemPurchaseWnd::GetInventoryItemCount(int itemId, int refine) {
  const int count = g_session.GetNumInventoryItems();
  for (int i = 0; i < count; ++i) {
    ITEM_INFO item = g_session.GetInventoryItemAt(i);
    if (std::atoi(item.itemId.c_str()) == itemId && item.refiningLevel >= refine) {
      return item.quantity;
    }
  }
  return 0;
}

// INLINED
__forceinline static void PushItem(std::list<ITEM_INFO>& items, const ITEM_INFO& item) {
  items.push_back(item);
}

// OFFSET: 0x00846FB0
// FUNCTION: fn_10583
void UIExpandedBarterItemPurchaseWnd::OnCreate(int width, int height) {
  this->resizer = new UIResizer();
  this->resizer->SetSize(16, 16);
  this->resizer->SetDirection(3);
  this->resizer->SetBitmapName("유저인터페이스\\btn_resize.bmp");
  this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
  this->resizer->SetColors(0xFFFF00FF, 0xFFFF00FF);
  this->AddChild(this->resizer);

  this->scrollBar = new UIScrollBar();
  this->scrollBar->Configure(this->geometry.width - 15, 14, SCROLLBAR_VERTICAL, this->geometry.height - 46);
  this->AddChild(this->scrollBar);

  this->buyButton = new UIExpandedBarterPurchaseButton;
  this->buyButton->SetBitmap("유저인터페이스\\btn_buy.bmp", BUTTON_STATE_NORMAL, 0);
  this->buyButton->SetBitmap("유저인터페이스\\btn_buy_a.bmp", BUTTON_STATE_HOVER, 0);
  this->buyButton->SetBitmap("유저인터페이스\\btn_buy_b.bmp", BUTTON_STATE_PRESSED, 0);
  this->buyButton->SetSize(this->buyButton->BitmapWidth(), this->buyButton->BitmapHeight());
  this->buyButton->Move(this->geometry.width - 105, this->geometry.height - 24);
  this->buyButton->SetId(ID_OK);
  this->AddChild(this->buyButton);

  this->cancelButton = new UIBitmapButton();
  this->cancelButton->SetBitmap("유저인터페이스\\btn_cancel.bmp", BUTTON_STATE_NORMAL, 0);
  this->cancelButton->SetBitmap("유저인터페이스\\btn_cancel_a.bmp", BUTTON_STATE_HOVER, 0);
  this->cancelButton->SetBitmap("유저인터페이스\\btn_cancel_b.bmp", BUTTON_STATE_PRESSED, 0);
  this->cancelButton->SetSize(this->cancelButton->BitmapWidth(), this->cancelButton->BitmapHeight());
  this->cancelButton->Move(this->geometry.width - 60, this->geometry.height - 24);
  this->cancelButton->SetId(ID_CANCEL);
  this->AddChild(this->cancelButton);

  this->rowCount = (height - 46) / 64;

  this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
}

// OFFSET: 0x00845220
// FUNCTION: fn_10575
bool UIExpandedBarterItemPurchaseWnd::Purchase() {
  std::map<std::string, int> totals;
  std::vector<BarterMarketEntry> entries = *g_expandedBarterMarketItemMgr->GetEntries();

  int count = g_session.GetNumInventoryItems() + g_session.CountDistinctEquippedItems() + g_session.CountDistinctCostumeItems();

  for (std::vector<BarterMarketEntry>::iterator it = entries.begin(); it != entries.end(); ++it) {
    std::map<std::string, int>::iterator total = totals.find(it->name);
    if (total != totals.end()) {
      total->second += it->value;
    } else {
      totals.insert(std::make_pair(it->name, it->value));
    }

    const int type = it->itemType;
    if (g_session.IsEquipItemType(type) == true || g_session.IsShadowItemType(type) == true) {
      ++count;
    } else {
      g_session.FindInventoryIndexByItemId(std::atoi(it->name.c_str()));
    }
  }

  if (count > g_session.extraInventorySlots + 100) {
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EXCEED_LIMITED_ITEMNUM)), 255, 0, 0, 0);
    this->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
    return false;
  }

  if (!g_expandedBarterMarketItemMgr->HasRequiredItems()) {
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NO_ITEM_FOR_EXCHANGE)), 255, 0, 0, 0);
    this->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
    return false;
  }

  for (std::map<std::string, int>::iterator it = totals.begin(); it != totals.end(); ++it) {
    if (this->ExceedsItemLimit(it->second, this->GetInventoryItemCount(std::atoi(it->first.c_str())))) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      const std::string text = FormatOwnedString(LookupMessage(MSI_LIMIT_HAVE_ITEM_CNT), 30000);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), 255, 0, 0, 0);
      this->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
      return false;
    }
  }

  return true;
}

// OFFSET: 0x00847290
// FUNCTION: fn_10584
void UIExpandedBartermarketWnd::OnCreate(int width, int height) {
  this->resizer = new UIResizer();
  this->resizer->SetSize(16, 16);
  this->resizer->SetDirection(7);
  this->resizer->SetBitmapName("유저인터페이스\\btn_resize.bmp");
  this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
  this->resizer->SetColors(0xFFFF00FF, 0xFFFF00FF);
  this->AddChild(this->resizer);

  this->scrollBar = new UIScrollBar();
  this->scrollBar->Configure(this->geometry.width - 15, 14, SCROLLBAR_VERTICAL, this->geometry.height - 46);
  this->AddChild(this->scrollBar);

  this->rowCount = (height - 46) / 64;

  this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
}

// INLINED
static void DrawEntryItemName(UIFrameWnd* window, int x, int y, int width, const ITEM_INFO& item) {
  window->DrawWrappedItemName(x, y, width, &item, 0, 0, 12);
}

// OFFSET: 0x008473F0
// FUNCTION: fn_10585
void UIExpandedBarterItemPurchaseWnd::Paint() {
  this->DrawTitleBar(false, LookupMessage(MSI_BARTER_ITEMLIST), 0);

  this->DrawBackground();
  this->DrawButtonBar(2, 0, 1);

  int visible = 0;
  int index = 0;
  for (std::list<BarterMarketEntry>::iterator it = this->entries.begin(); it != this->entries.end(); ++it, ++index) {
    if (index < this->firstRow) {
      continue;
    }

    const int y = visible * 64;
    this->DrawEntryFrames(*it, visible);
    if (this->hoveredRow == index) {
      this->DrawHoverRegion(40, y + 17);
    }

    this->DrawItemAndQuantity(44, y + 21, it->ToItemInfo(), 0, 0);
    DrawEntryItemName(this, 76, y + 29, 100, it->ToItemInfo());

    if (it->refine > 0) {
      std::uint32_t color = 0xFFFFFF;
      const std::string quantity = fmt::format("+{}", it->refine);
      this->DrawOutlinedColoredText(50, y + 18, quantity.c_str(), quantity.size(), color, 200, 0, 12, 1);
    }

    int chunkIndex = 0;
    for (std::vector<BarterChunk16>::const_iterator chunk = it->chunks.begin(); chunk != it->chunks.end(); ++chunk, ++chunkIndex) {
      ITEM_INFO chunkItem;
      chunkItem.quantity = chunk->amount * it->value;
      char itemId[33];
      _itoa(chunk->itemId, itemId, 10);
      chunkItem.itemId = itemId;
      chunkItem.refiningLevel = chunk->refine;
      const int chunkX = 84 + chunkIndex * 42;
      this->DrawItemAndQuantity(chunkX - 8, y + 49, chunkItem, 1, 0);
      if (chunkItem.refiningLevel > 0) {
        char chunkAmount[16] = {};
        StringFormat(chunkAmount, sizeof(chunkAmount), static_cast<std::size_t>(-1), "+%d", chunkItem.refiningLevel);
        std::uint32_t color = 0xFFFFFF;
        this->DrawOutlinedColoredText(chunkX, y + 49, chunkAmount, std::strlen(chunkAmount), color, 200, 0, 12, 1);
      }
    }

    char amount[23] = {};
    StringFormat(amount, sizeof(amount), static_cast<std::size_t>(-1), "%d z", it->price * it->value);
    this->DrawRightAlignedText(this->geometry.width - 20, y + 60, amount, 0, 0, 12, 0, 0);

    if (visible + 1 == this->rowCount) {
      ++index;
      break;
    }
    ++visible;
  }

  for (int row = index; row < this->rowCount; ++row) {
    this->DrawItemSlotFrame(40, row * 64 + 17);
    for (int x = 72; x < 156; x += 42) {
      this->DrawItemSlotFrame(x, row * 64 + 49);
    }
  }
}

// OFFSET: 0x00847AA0
// FUNCTION: fn_10586
void UIExpandedBartermarketWnd::Paint() {
  this->DrawTitleBar(false, LookupMessage(MSI_SHOPITEMS), 0);

  {
    const int leftHeight = this->geometry.height - 46;
    const int leftTiles = leftHeight / 8 + (leftHeight % 8 != 0);
    for (int tile = 0; tile < leftTiles; ++tile) {
      auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_left.bmp")));
      this->DrawBitmap(0, tile * 8 + 17, bitmap, false);
    }
    const int rightHeight = this->geometry.height - 46;
    const int rightTiles = rightHeight / 8 + (rightHeight % 8 != 0);
    for (int tile = 0; tile < rightTiles; ++tile) {
      auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_right.bmp")));
      this->DrawBitmap(this->geometry.width - bitmap->image.width, tile * 8 + 17, bitmap, false);
    }

    unsigned red;
    unsigned green;
    unsigned blue;
    g_skinInfo.PaletteChannels(2, 2, red, green, blue);
    this->FillRegion(20, 17, this->geometry.width - 40, this->geometry.height - 46, RGB(red, green, blue));
  }
  this->DrawButtonBar(2, 0, 1);

  int visible = 0;
  int index = 0;
  for (std::list<BarterMarketEntry>::iterator it = this->entries.begin(); it != this->entries.end(); ++it, ++index) {
    if (index < this->firstRow) {
      continue;
    }

    const int y = visible * 64;
    this->DrawEntryFrames(*it, visible);
    if (this->hoveredRow == index) {
      this->DrawHoverRegion(40, y + 17);
    }

    if (it->unlimited == true) {
      this->DrawItemIcon(44, y + 21, it->ToItemInfo(), 0);
    } else if (it->value == 0) {
      this->DrawItemAndQuantityAuxiliary(1, 44, y + 21, it->ToItemInfo(), 1, 0);
    } else {
      this->DrawItemAndQuantity(44, y + 21, it->ToItemInfo(), 1, 0);
    }
    DrawEntryItemName(this, 76, y + 29, 100, it->ToItemInfo());
    if (it->refine > 0) {
      std::uint32_t color = 0xFFFFFF;
      const std::string quantity = fmt::format("+{}", it->refine);
      this->DrawOutlinedColoredText(50, y + 18, quantity.c_str(), quantity.size(), color, 200, 0, 12, 1);
    }

    int chunkIndex = 0;
    for (std::vector<BarterChunk16>::const_iterator chunk = it->chunks.begin(); chunk != it->chunks.end(); ++chunk, ++chunkIndex) {
      ITEM_INFO chunkItem;
      chunkItem.quantity = chunk->amount;
      char itemId[33];
      _itoa(chunk->itemId, itemId, 10);
      chunkItem.itemId = itemId;
      chunkItem.refiningLevel = chunk->refine;
      const int chunkX = 76 + chunkIndex * 42;
      if (it->value == 0) {
        this->DrawItemAndQuantityAuxiliary(1, chunkX, y + 49, chunkItem, 1, 0);
      } else {
        this->DrawItemAndQuantity(chunkX, y + 49, chunkItem, 1, 0);
      }
      if (chunkItem.refiningLevel != 0) {
        char chunkAmount[16] = {};
        StringFormat(chunkAmount, sizeof(chunkAmount), static_cast<std::size_t>(-1), "+%d", chunkItem.refiningLevel);
        std::uint32_t color = 0xFFFFFF;
        this->DrawOutlinedColoredText(chunkX + 8, y + 49, chunkAmount, std::strlen(chunkAmount), color, 200, 0, 12, 1);
      }
    }

    char amount[23] = {};
    StringFormat(amount, sizeof(amount), static_cast<std::size_t>(-1), "%d z", it->price);
    this->DrawRightAlignedText(this->geometry.width - 20, y + 60, amount, 0, 0, 12, 0, 0);

    if (visible + 1 == this->rowCount) {
      ++index;
      break;
    }
    ++visible;
  }

  for (int row = index; row < this->rowCount; ++row) {
    this->DrawItemSlotFrame(40, row * 64 + 17);
    for (int x = 72; x < 156; x += 42) {
      this->DrawItemSlotFrame(x, row * 64 + 49);
    }
  }
}

// OFFSET: 0x00844F10
// FUNCTION: fn_51296
UIExpandedBarterItemPurchaseWnd::~UIExpandedBarterItemPurchaseWnd() = default;

// OFFSET: 0x00844FC0
// FUNCTION: fn_51297
UIExpandedBartermarketWnd::~UIExpandedBartermarketWnd() = default;
