#include "UI/Window/WindowId.h"
#include "Contents/Skin/SkinMgr.h"
#include "Render/Text/FontCache.h"
#include "UI/Window/UIEnums.h"
#include "Render/Text/TextContext.h"
#include "UI/Items/MergeItemWnd.h"

#include "Client/Input/InputCharset.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Window/UIResizer.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include <cstdlib>
#include <string>
#include <windows.h>

struct MergeItemPacketHeader {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::uint16_t length;
};

struct MergeItemCancelPacket {
  /* 0000 */ std::int16_t id;
};


// OFFSET: 0x007DEC20
// FUNCTION: fn_09659
CMergeItemWnd::CMergeItemWnd()
    : UIFrameWnd(0), m_cellSize(35), m_gridTop(20), m_gridLeft(10),
      m_marginRight(10), m_marginBottom(30), m_slotOffsetX(5), m_slotOffsetY(2), m_checkOffsetX(0), m_checkOffsetY(20), m_slotRadius(10), m_minSelection(2),
      m_mergeButton(nullptr), m_cancelButton(nullptr), m_closeButton(nullptr), m_items(), m_resizer(nullptr), m_scrollBar(nullptr), m_itemCount(0), m_columns(0),
      m_rows(0), m_visibleCount(0), m_scrollRow(0), m_scrollable(0) {}

// OFFSET: 0x007DEF80
// FUNCTION: fn_09662
void CMergeItemWnd::SelectSameItems(int id) {
  if (HIBYTE(GetAsyncKeyState(VK_CONTROL)) == 0) {
    return;
  }

  const int itemId = this->ItemIdOf(id);
  int checked = CHECKBOX_UNCHECKED;
  auto& items = this->m_items;
  for (auto it = items.begin(); it != items.end(); ++it) {
    if (itemId == this->ItemIdOf((*it)->m_message)) {
      const std::uint32_t state = (*it)->geometry.state;
      if ((*it)->m_message == id) {
        if (state != CHECKBOX_UNCHECKED) {
          checked = CHECKBOX_CHECKED;
          break;
        }
      } else if (state == CHECKBOX_UNCHECKED) {
        checked = CHECKBOX_CHECKED;
        break;
      }
    }
  }

  for (auto it = this->m_items.begin(); it != this->m_items.end(); ++it) {
    if (itemId == this->ItemIdOf((*it)->m_message)) {
      (*it)->SetChecked(checked);
    } else {
      (*it)->SetChecked(CHECKBOX_UNCHECKED);
    }
  }
}

// OFFSET: 0x007DEEA0
// FUNCTION: fn_46370
CMergeItemWnd::~CMergeItemWnd() {
}


// OFFSET: 0x007DF350
// FUNCTION: fn_50836
void CMergeItemWnd::DrawSlotFrames() {
  for (int index = 0; index < this->m_visibleCount; ++index) {
    const int columns = (this->geometry.width - this->m_marginRight - this->m_gridLeft) / this->m_cellSize;
    this->DrawItemSlotFrame(this->m_cellSize * (index % columns) + this->m_gridLeft, this->m_cellSize * (index / columns) + this->m_gridTop);
  }
}

// OFFSET: 0x007DF3D0
// FUNCTION: fn_09663
int CMergeItemWnd::ItemIdOf(int id) {
  ITEM_INFO item = g_session.LookupClientItemByIdentity(id);
  return std::atoi(item.itemId.c_str());
}

// OFFSET: 0x007DF530
// FUNCTION: fn_52180
void CMergeItemWnd::HideItems() {
  for (auto it = this->m_items.begin(); it != this->m_items.end(); ++it) {
    (*it)->SetHidden(true);
  }
}

// OFFSET: 0x007DF560
// FUNCTION: fn_52184
void CMergeItemWnd::Create() {
  this->CreateControls();
  this->FitToGrid(this->geometry.width, this->geometry.height);
}

// OFFSET: 0x007DF580
// FUNCTION: fn_09664
void CMergeItemWnd::CreateControls() {
  this->m_mergeButton = new UIBitmapButton();
  this->m_mergeButton->SetBitmap("유저인터페이스\\btn_ok.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_mergeButton->SetBitmap("유저인터페이스\\btn_ok_a.bmp", BUTTON_STATE_HOVER, 0);
  this->m_mergeButton->SetBitmap("유저인터페이스\\btn_ok_b.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_mergeButton->SetSize(this->m_mergeButton->BitmapWidth(), this->m_mergeButton->BitmapHeight());
  this->m_mergeButton->SetId(ID_OK);
  this->AddChild(this->m_mergeButton);

  this->m_cancelButton = new UIBitmapButton();
  this->m_cancelButton->SetBitmap("유저인터페이스\\btn_cancel.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_cancelButton->SetBitmap("유저인터페이스\\btn_cancel_a.bmp", BUTTON_STATE_HOVER, 0);
  this->m_cancelButton->SetBitmap("유저인터페이스\\btn_cancel_b.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_cancelButton->SetSize(this->m_cancelButton->BitmapWidth(), this->m_cancelButton->BitmapHeight());
  this->m_cancelButton->SetId(ID_CANCEL);
  this->AddChild(this->m_cancelButton);

  this->m_closeButton = this->AddCloseButton("", 240);

  this->m_resizer = new UIResizer();
  this->m_resizer->SetSize(16, 16);
  this->m_resizer->SetDirection(7);
  this->m_resizer->SetBitmapName("유저인터페이스\\btn_resize.bmp");
  this->m_resizer->SetColors(0xFFFF00FF, 0xFFFF00FF);
  this->AddChild(this->m_resizer);

  this->m_scrollBar = new UIScrollBar();
  this->m_scrollBar->Configure(1, 1, SCROLLBAR_VERTICAL, 1);
  this->AddChild(this->m_scrollBar);
}

// OFFSET: 0x007DF7E0
// FUNCTION: fn_52187
void CMergeItemWnd::BuildPacket(const std::vector<std::uint16_t>& ids, std::vector<char>& packet) {
  MergeItemPacketHeader header{0x096E, 0};
  packet.insert(packet.end(), reinterpret_cast<char*>(&header), reinterpret_cast<char*>(&header + 1));
  packet.insert(packet.end(), reinterpret_cast<char*>(const_cast<std::uint16_t*>(ids.data())), reinterpret_cast<char*>(const_cast<std::uint16_t*>(ids.data() + ids.size())));
}

// OFFSET: 0x007DF830
// FUNCTION: fn_09665
void CMergeItemWnd::OnCreate(int, int) {
  this->CreateControls();
  this->FitToGrid(this->geometry.width, this->geometry.height);
}

// OFFSET: 0x007DF850
// FUNCTION: fn_09666
void CMergeItemWnd::Paint() {
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  this->DrawTitleBar(true, LookupMessage(MSI_MERGE_ITEM), 0);
  this->FillRegion(0, 17, this->geometry.width, this->geometry.height, RGB(red, green, blue));

  this->DrawSlotFrames();

  const int first = this->m_scrollRow * this->m_columns;
  for (auto it = this->m_items.begin(); it != this->m_items.end(); ++it) {
    (*it)->SetHidden(true);
  }

  for (int index = 0; index < this->m_visibleCount; ++index) {
    if (first + index >= this->m_itemCount) {
      break;
    }

    const int columns = (this->geometry.width - this->m_marginRight - this->m_gridLeft) / this->m_cellSize;
    const int x = this->m_cellSize * (index % columns) + this->m_gridLeft;
    const int y = this->m_cellSize * (index / columns) + this->m_gridTop;
    UICheckBox* box = this->m_items[first + index];
    if (box != nullptr) {
      ITEM_INFO item = g_session.LookupClientItemByIdentity(box->m_message);
      if (item.itemIndex > 0) {
        box->SetHidden(false);
        box->Move(this->m_checkOffsetX + x, this->m_checkOffsetY + y);
        this->DrawItemAndQuantity(this->m_slotOffsetX + x, this->m_slotOffsetY + y, item, 0, 0
        );
      }
    }
  }

  this->DrawButtonBar(2, 0, 1);
}

// OFFSET: 0x007DF160
// FUNCTION: fn_50839
void CMergeItemWnd::DrawItems() {
  const int first = this->m_scrollRow * this->m_columns;
  for (auto it = this->m_items.begin(); it != this->m_items.end(); ++it) {
    (*it)->SetHidden(true);
  }

  for (int index = 0; index < this->m_visibleCount; ++index) {
    if (first + index >= this->m_itemCount) {
      break;
    }

    const int columns = (this->geometry.width - this->m_marginRight - this->m_gridLeft) / this->m_cellSize;
    const int x = this->m_cellSize * (index % columns) + this->m_gridLeft;
    const int y = this->m_cellSize * (index / columns) + this->m_gridTop;
    UICheckBox* box = this->m_items[first + index];
    if (box != nullptr) {
      ITEM_INFO item = g_session.LookupClientItemByIdentity(box->m_message);
      if (item.itemIndex > 0) {
        box->SetHidden(false);
        box->Move(this->m_checkOffsetX + x, this->m_checkOffsetY + y);
        this->DrawItemAndQuantity(this->m_slotOffsetX + x, this->m_slotOffsetY + y, item, 0, 0);
      }
    }
  }
}

// OFFSET: 0x007DFB20
// FUNCTION: fn_09667
void CMergeItemWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
    return;
  }

  const int id = this->ItemAt(x, y);
  for (auto it = this->m_items.begin(); it != this->m_items.end(); ++it) {
    if (id == (*it)->m_message) {
      (*it)->SetChecked((*it)->geometry.state == CHECKBOX_UNCHECKED);
      break;
    }
  }
  this->SelectSameItems(id);
}

// OFFSET: 0x007DFBA0
// FUNCTION: fn_09668
void CMergeItemWnd::OnMouseHover(int x, int y) {
  this->ShowItemTooltip(x, y, this->ItemAt(x, y));
}

// OFFSET: 0x007DFD00
// FUNCTION: fn_09669
void CMergeItemWnd::OnProcess() {
}

// OFFSET: 0x007DFD10
// FUNCTION: fn_09670
void CMergeItemWnd::OnWheel(int delta) {
  if (this->m_scrollable != 0) {
    int step = this->m_rows - 1;
    if (step > 3) {
      step = 3;
    }
    if (delta < 0) {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, step, 0, 0, 0);
    } else {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, -step, 0, 0, 0);
    }
  }
}

// OFFSET: 0x007DFD60
// FUNCTION: fn_09671
int CMergeItemWnd::ItemAt(int x, int y) {
  const int column = (x - this->m_gridLeft) / this->m_cellSize;
  const int row = (y - this->m_gridTop) / this->m_cellSize;
  const int index = (this->m_scrollRow + row) * this->m_columns + column;
  if (index < this->m_itemCount) {
    const int dx = x - this->m_cellSize * column - this->m_slotOffsetX - this->m_slotRadius - this->m_gridLeft;
    const int dy = y - this->m_cellSize * row - this->m_slotOffsetY - this->m_slotRadius - this->m_gridTop;
    if (SquareRoot(static_cast<float>(dy * dy + dx * dx)) < static_cast<float>(this->m_slotRadius)) {
      UICheckBox* item = this->m_items[index];
      if (item != nullptr) {
        return item->m_message;
      }
    }
  }
  return -1;
}

// OFFSET: 0x007DFE50
// FUNCTION: fn_50837
void CMergeItemWnd::UpdateItemQuantity(int id, int quantity) {
  ITEM_INFO item = g_session.LookupClientItemByIdentity(id);
  g_session.RemoveInventoryItem(item.itemIndex, item.quantity);
  item.quantity = quantity;
  g_session.AddInventoryItem(item, 1);
}

// OFFSET: 0x007DFF10
// FUNCTION: fn_09672
void CMergeItemWnd::UpdateScroll() {
  if (this->m_scrollBar == nullptr) {
    return;
  }

  const int columns = (this->geometry.width - this->m_marginRight - this->m_gridLeft) / this->m_cellSize;
  const int rows = this->m_itemCount / columns;
  const int total = rows > 0 ? rows + 1 : rows;
  int maximum = total - this->m_rows;
  if (maximum > 0) {
    if (this->m_scrollRow >= 0) {
      if (this->m_scrollRow > maximum) {
        this->m_scrollRow = maximum;
      }
    } else {
      this->m_scrollRow = 0;
    }
  } else {
    this->m_scrollRow = 0;
    maximum = 0;
  }
  this->m_scrollable = maximum;
  this->m_scrollBar->SetRange(maximum, this->m_rows, total);
  this->m_scrollBar->SetPosition(this->m_scrollRow);
  this->m_scrollBar->Invalidate();
}

// OFFSET: 0x007DFFC0
// FUNCTION: fn_09673
void CMergeItemWnd::Resize(int width, int height) {
  UIWindow::Resize(width, height);
  this->m_mergeButton->Move(width - 110, height - 25);
  this->m_cancelButton->Move(width - 60, height - 25);
  this->m_closeButton->Move(width - 14, 3);
  this->m_resizer->Move(width - 15, height - 15);
  this->m_scrollBar->Move(width - 15, 17);
  this->m_scrollBar->Resize(this->m_scrollBar->geometry.width, this->geometry.height - 38);
  this->UpdateScroll();
}

// OFFSET: 0x007E0060
// FUNCTION: fn_09674
void CMergeItemWnd::FitToGrid(int width, int height) {
  if (height <= 0) {
    return;
  }

  SIZE minSize, maxSize;
  minSize.cx = this->m_cellSize * 5;
  minSize.cy = this->m_cellSize * 3;
  maxSize.cx = this->m_cellSize * 10;
  maxSize.cy = this->m_cellSize * 6;

  const int left = this->m_gridLeft;
  const int top = this->m_gridTop;
  minSize.cx += left;
  minSize.cy += top;
  maxSize.cx += left;
  maxSize.cy += top;

  const int gridWidth = width - this->m_marginRight - left;
  int right = gridWidth - gridWidth % this->m_cellSize + left;
  if (right < minSize.cx) {
    right = minSize.cx;
  }
  if (right > maxSize.cx) {
    right = maxSize.cx;
  }

  const int gridHeight = height - this->m_marginBottom - top;
  int bottom = gridHeight - gridHeight % this->m_cellSize + top;
  if (bottom < minSize.cy) {
    bottom = minSize.cy;
  }
  if (bottom > maxSize.cy) {
    bottom = maxSize.cy;
  }

  if (right != this->geometry.width || bottom != this->geometry.height) {
    this->Resize(this->m_marginRight + right, this->m_marginBottom + bottom);
    this->m_columns = (this->geometry.width - this->m_marginRight - this->m_gridLeft) / this->m_cellSize;
    this->m_rows = (this->geometry.height - this->m_marginBottom - this->m_gridTop) / this->m_cellSize;
    this->m_visibleCount = this->m_rows * this->m_columns;
  }

  g_windowMgr.StoreSnapRectangle(this);
}

// OFFSET: 0x007E0190
// FUNCTION: fn_50838
void CMergeItemWnd::CancelMerge() {
  MergeItemCancelPacket packet;
  packet.id = ID_CZ_CANCEL_MERGE_ITEM;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
  g_windowMgr.CloseWindow(WID_MERGEITEMWND);
}

// OFFSET: 0x007E07C0
// FUNCTION: fn_51373
void CMergeItemWnd::ShowItemTooltip(int x, int y, int id) {
  ITEM_INFO item = g_session.LookupClientItemByIdentity(id);
  if (item.itemIndex > 0) {
    this->ToScreen(x, y);
    const int quantity = item.quantity;
    std::string text = FormatOwnedString(LookupMessage(MSI_EA2), item.DisplayName(0).c_str(), quantity);
    const auto color = g_session.GetItemNameColor(item);
    CMode* mode = g_modeMgr.currentMode;
    mode->ShowTooltip(text.c_str(), x, y, color, 0, 1);
  }
}

// OFFSET: 0x007E0900
// FUNCTION: fn_51374
void CMergeItemWnd::Scroll(int rows) {
  if (rows != 0) {
    this->m_scrollRow += rows;
    this->UpdateScroll();
    this->Invalidate();
  }
}

// OFFSET: 0x007E06B0
// FUNCTION: fn_51037
void CMergeItemWnd::SetItems(const std::int16_t* ids, int count) {
  this->m_itemCount = count;
  for (int index = 0; index < this->m_itemCount; ++index) {
    UICheckBox* box = new UICheckBox();
    box->SetSize(120, 12);
    box->SetBitmaps("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp");
    box->m_message = ids[index];
    box->SetHidden(true);
    box->m_notify = 1;
    this->m_items.push_back(box);
    this->AddChild(box);
  }
  this->FitToGrid(this->geometry.width, this->geometry.height);
}

// OFFSET: 0x007E01E0
// FUNCTION: fn_09675
int CMergeItemWnd::SendMsg(UIWindow*, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t) {
  switch (message) {
  case UM_SETINFO:
    this->SetItems(reinterpret_cast<const std::int16_t*>(argument1), argument2);
    break;
  case UM_REFRESH:
    this->UpdateItemQuantity(argument1, argument2);
    break;
  case UM_COMMAND:
    switch (argument1) {
    case ID_OK:
      this->RequestMerge();
      break;
    case ID_CANCEL:
    case ID_CLOSE:
      this->CancelMerge();
      break;
    }
    break;
  case UM_RESIZE:
    if (argument1 == 7) {
      this->FitToGrid(argument2, argument3);
    }
    break;
  case UM_SCROLLVERT:
    this->Scroll(argument1);
    break;
  case UM_TOGGLEPUSH:
    this->SelectSameItems(argument1);
    break;
  }
  return 0;
}

// OFFSET: 0x007DF480
// FUNCTION: fn_50847
bool CMergeItemWnd::CollectSelected(std::vector<std::uint16_t>& ids) {
  for (auto it = this->m_items.begin(); it != this->m_items.end(); ++it) {
    UICheckBox* item = *it;
    if (item != nullptr && item->geometry.state != CHECKBOX_UNCHECKED) {
      ids.push_back(static_cast<std::uint16_t>(item->m_message));
    }
  }

  if (ids.size() < this->m_minSelection) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SELECT_ITEM_TO_MERGE)), 0xFF, 0, 0, 0);
    return false;
  }
  return true;
}

// OFFSET: 0x007E04B0
// FUNCTION: fn_09676
bool CMergeItemWnd::RequestMerge() {
  std::vector<std::uint16_t> ids;
  if (!this->CollectSelected(ids)) {
    return false;
  }

  {
    std::vector<char> packet;
    MergeItemPacketHeader header{0x096E, 0};
    packet.insert(packet.end(), reinterpret_cast<char*>(&header), reinterpret_cast<char*>(&header + 1));
    packet.insert(packet.end(), reinterpret_cast<char*>(ids.data()), reinterpret_cast<char*>(ids.data() + ids.size()));
    MergeItemPacketHeader* packetHeader = reinterpret_cast<MergeItemPacketHeader*>(packet.data());
    packetHeader->length = static_cast<std::uint16_t>(packet.size());
    GetRagConnection().Send(static_cast<int>(packet.size()), packetHeader);
  }
  return true;
}
