#include "Render/Text/FontCache.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Render/Text/TextContext.h"
#include "UI/Items/UIIngredientInfoWnd.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Lists/ScrollBarState.h"
#include "UI/Lists/UIScrollBar.h"

#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Shop/ItemDrawing.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <timeapi.h>

// OFFSET: 0x005FF7D0
// FUNCTION: fn_51953
void UILapineBox_IngredientListWnd::Create(int width, int height) {
  this->UIWindow::Resize(width, height);
  this->OnCreate(width, height);
}

// OFFSET: 0x005FF800
// FUNCTION: fn_04148
void UILapineScrollBarNoop() {}

// OFFSET: 0x005FF810
// FUNCTION: fn_04149
void UIIngredientInfoWnd::DragAndDrop(int argument1, int argument2, std::intptr_t argument3) {
  this->parent->DragAndDrop(argument1, argument2, argument3);
}

// OFFSET: 0x005FF910
// FUNCTION: fn_04152
void UIIngredientInfoWnd::Move(int x, int y) {
  UIWindow::Move(x, y);
}

// OFFSET: 0x00600270
// FUNCTION: fn_04158
void UILapineScrollBar::Paint() {
  const auto load = [](const char* name) {
    return static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(name)));
  };
  this->ClearSurface(0xFFFF00FF);
  if (this->maximum == 0) {
    return;
  }

  switch (this->vertical) {
  case SCROLLBAR_VERTICAL: {
    CBitmapRes* top = load("유저인터페이스\\lapine\\scrollbar_bg_top.bmp");
    CBitmapRes* bottom = load("유저인터페이스\\lapine\\scrollbar_bg_btm.bmp");
    CBitmapRes* middle = load("유저인터페이스\\lapine\\scrollbar_bg_mid.bmp");
    this->DrawBitmap(0, 0, top, true);

    const int interior = this->geometry.height - bottom->image.height - top->image.height;
    const int count = interior / middle->image.height + (interior % middle->image.height != 0);
    for (int index = 0; index < count; ++index) {
      this->DrawBitmap(0, middle->image.height * index + top->image.height, middle, true);
    }
    this->DrawBitmap(0, this->geometry.height - bottom->image.height, bottom, true);

    const int travel = this->geometry.height - bottom->image.height - top->image.height;
    const int thumbLength = this->visible * travel / this->total;
    const int thumbOffset = this->position * travel / this->total;

    switch (this->state) {
    case SCROLLBAR_STATE_NORMAL: {
      CBitmapRes* capTop = load("유저인터페이스\\lapine\\scrollbar_thumb_out_top.bmp");
      CBitmapRes* capBottom = load("유저인터페이스\\lapine\\scrollbar_thumb_out_btm.bmp");
      CBitmapRes* fill = load("유저인터페이스\\lapine\\scrollbar_thumb_out_mid.bmp");
      const int span = thumbLength - capBottom->image.height - capTop->image.height;
      const int pieces = span / fill->image.height + (span % fill->image.height != 0);
      for (int index = 0; index < pieces; ++index) {
        this->DrawBitmap(0, fill->image.height * index + thumbOffset + capTop->image.height + top->image.height, fill, true);
      }
      this->DrawBitmap(0, top->image.height + thumbOffset, capTop, true);
      this->DrawBitmap(0, thumbOffset - capBottom->image.height + thumbLength + top->image.height, capBottom, true);
      break;
    }
    case SCROLLBAR_STATE_THUMB_HOVER: {
      CBitmapRes* capTop = load("유저인터페이스\\lapine\\scrollbar_thumb_over_top.bmp");
      CBitmapRes* capBottom = load("유저인터페이스\\lapine\\scrollbar_thumb_over_btm.bmp");
      CBitmapRes* fill = load("유저인터페이스\\lapine\\scrollbar_thumb_over_mid.bmp");
      const int span = thumbLength - capBottom->image.height - capTop->image.height;
      const int pieces = span / fill->image.height + (span % fill->image.height != 0);
      for (int index = 0; index < pieces; ++index) {
        this->DrawBitmap(0, fill->image.height * index + thumbOffset + capTop->image.height + top->image.height, fill, true);
      }
      this->DrawBitmap(0, top->image.height + thumbOffset, capTop, true);
      this->DrawBitmap(0, thumbOffset - capBottom->image.height + thumbLength + top->image.height, capBottom, true);
      break;
    }
    case SCROLLBAR_STATE_THUMB_PRESSED: {
      CBitmapRes* capTop = load("유저인터페이스\\lapine\\scrollbar_thumb_press_top.bmp");
      CBitmapRes* capBottom = load("유저인터페이스\\lapine\\scrollbar_thumb_press_btm.bmp");
      CBitmapRes* fill = load("유저인터페이스\\lapine\\scrollbar_thumb_press_mid.bmp");
      const int span = thumbLength - capBottom->image.height - capTop->image.height;
      const int pieces = span / fill->image.height + (span % fill->image.height != 0);
      for (int index = 0; index < pieces; ++index) {
        this->DrawBitmap(0, fill->image.height * index + thumbOffset + capTop->image.height + top->image.height, fill, true);
      }
      this->DrawBitmap(0, top->image.height + thumbOffset, capTop, true);
      this->DrawBitmap(0, thumbOffset - capBottom->image.height + thumbLength + top->image.height, capBottom, true);
      break;
    }
    }
    break;
  }
  }

  this->minimumThumb = 0;
  this->parent->Invalidate();
}

// OFFSET: 0x00600260
// FUNCTION: fn_04157
void UILapineBox_IngredientListWnd::Paint() {
  this->ClearSurface(0xFFF7F7);
}

// OFFSET: 0x005FF130
// FUNCTION: fn_45447
UILapineBox_IngredientListWnd::UILapineBox_IngredientListWnd(int width, int height)
    : UIScrollWnd(width, height, 0), minRefine(0), maxRefine(20) {
  this->Create(width, height);
}

// OFFSET: 0x005FF820
// FUNCTION: fn_04150
void UILapineBoxWnd::DragAndDrop(int, int, std::intptr_t value) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  if (this->items.size() >= static_cast<unsigned>(this->maxItems) || drag->source != DRAG_LAPINE_INGREDIENT) {
    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    return;
  }

  if (this->ingredientList->SendMsg(this, UM_DECITEM, drag->id, 0, 0, 0) >= 0) {
    this->AddIngredient(drag->id, drag->quantity);
  }
  mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x005FF8B0
// FUNCTION: fn_04151
void UILapineBox_IngredientListWnd::DragAndDrop(int, int, std::intptr_t value) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  if (drag->source == DRAG_LAPINE_BOX) {
    if (this->AddIngredient(drag->id) == 1) {
      this->parent->SendMsg(this, UM_DECITEM, drag->id, 0, 0, 0);
    }
  }
  mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x005FF920
// FUNCTION: fn_04153
void UILapineBoxWnd::OnCreate(int, int) {
  this->AddBaseButton();
  this->AddCloseButton("", 0);

  this->ingredientList = new UILapineBox_IngredientListWnd(150, 204);
  this->ingredientList->Move(241, 17);
  this->AddChild(this->ingredientList);

  this->cancelButton = new UIBitmapButton();
  this->cancelButton->SetBitmap("유저인터페이스\\lapine\\btn_cancel_out.bmp", BUTTON_STATE_NORMAL, 0);
  this->cancelButton->SetBitmap("유저인터페이스\\lapine\\btn_cancel_over.bmp", BUTTON_STATE_HOVER, 0);
  this->cancelButton->SetBitmap("유저인터페이스\\lapine\\btn_cancel_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->cancelButton->SetBitmap("유저인터페이스\\lapine\\btn_cancel_dis.bmp", BUTTON_STATE_DISABLED, 0);
  this->cancelButton->SetSize(this->cancelButton->BitmapWidth(), this->cancelButton->BitmapHeight());
  this->cancelButton->Move(280, 226);
  this->cancelButton->SetId(ID_CLOSE);
  this->AddChild(this->cancelButton);

  this->makeButton = new UIBitmapButton();
  this->makeButton->SetBitmap("유저인터페이스\\lapine\\btn_make_out.bmp", BUTTON_STATE_NORMAL, 0);
  this->makeButton->SetBitmap("유저인터페이스\\lapine\\btn_make_over.bmp", BUTTON_STATE_HOVER, 0);
  this->makeButton->SetBitmap("유저인터페이스\\lapine\\btn_make_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->makeButton->SetBitmap("유저인터페이스\\lapine\\btn_make_dis.bmp", BUTTON_STATE_DISABLED, 0);
  this->makeButton->SetSize(this->makeButton->BitmapWidth(), this->makeButton->BitmapHeight());
  this->makeButton->Move(340, 226);
  this->makeButton->SetId(ID_LAPINE_COMBINE_ITEMS);
  this->AddChild(this->makeButton);

  this->moveButton = new UIBitmapButton();
  this->moveButton->SetBitmap("유저인터페이스\\lapine\\btn_moveitem_out.bmp", BUTTON_STATE_NORMAL, 0);
  this->moveButton->SetBitmap("유저인터페이스\\lapine\\btn_moveitem_over.bmp", BUTTON_STATE_HOVER, 0);
  this->moveButton->SetBitmap("유저인터페이스\\lapine\\btn_moveitem_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->moveButton->SetBitmap("유저인터페이스\\lapine\\btn_moveitem_dis.bmp", BUTTON_STATE_DISABLED, 0);
  this->moveButton->SetSize(this->moveButton->BitmapWidth(), this->moveButton->BitmapHeight());
  this->moveButton->Move(213, 110);
  this->moveButton->SetId(ID_LAPINE_ADD_INGREDIENT);
  this->AddChild(this->moveButton);
}

// OFFSET: 0x005FFCD0
// FUNCTION: fn_04154
void UILapineBox_IngredientListWnd::OnCreate(int width, int height) {
  this->scrollBarWidth = 9;
  if (this->scrollBar != nullptr) {
    this->RemoveChild(this->scrollBar, 0);
    if (this->scrollBar != nullptr) {
      delete this->scrollBar;
    }
    this->scrollBar = nullptr;
  }

  UILapineScrollBar* bar = new UILapineScrollBar();
  this->scrollBar = bar;
  bar->Configure(width - this->scrollBarWidth, 0, SCROLLBAR_VERTICAL, height - this->scrollBarHeight);
  this->AddChild(this->scrollBar);
}

// OFFSET: 0x005FFDC0
// FUNCTION: fn_04155
void UIIngredientInfoWnd::Paint() {
  this->ClearSurface(0xFFF7F7);
  if (this->selected == 1) {
    this->DrawBitmap(32, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\lapine\\list_selected_item.bmp"))), false);
  }

  std::string name;
  name = this->FitDisplayText(100, this->item.displayName.c_str(), 0, 12, 0).c_str();

  if (this->insufficient == 0) {
    this->DrawItemAndQuantity(4, 3, this->item, 0, 0);
    this->DrawShadowedText(36, 9, name.c_str(), 0, 0, 0xE0E0E0, 0, 12, 0);
  } else {
    this->DrawItemAndQuantityAuxiliary(2, 4, 3, this->item, this->item.identified, 0);
    this->DrawShadowedText(36, 9, name.c_str(), 0, 0x969696, 0xE0E0E0, 0, 12, 0);
  }
}

// OFFSET: 0x005FFF90
// FUNCTION: fn_04156
void UILapineBoxWnd::Paint() {
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\lapine\\bg_lapine.bmp"))), true);

  if (this->title.size() > 0) {
    this->DrawTitleBar(false, this->title.c_str(), 0);
  }

  this->DrawCenteredText(33, 47, LookupMessage(MSI_LAPINE_INGREDIENT_TO_COMBINE), 160, 0, 11, 0xCD7A51, 0);
  this->DrawCenteredText(33, 63, this->description.c_str(), 160, 0, 11, 0x844A42, 0);

  this->DrawCenteredText(98, 76, FormatOwnedString("%d", static_cast<int>(this->items.size())).c_str(), 14, 0, 11, 0xFFFFFF, 0);
  this->DrawCenteredText(115, 76, FormatOwnedString("%d", this->maxItems).c_str(), 14, 0, 11, 0xFFFFFF, 0);

  for (unsigned index = 0; index < this->items.size(); ++index) {
    int x;
    int y;
    {
      const auto position = this->MaterialPosition(index);
      x = position.first;
      y = position.second;
    }
    this->DrawBitmap(x - 4, y + 11, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\lapine\\shadow_item_off.bmp"))), true);
    this->DrawItemAndQuantity(x, y, this->items[index], 0, 0);
  }

  if (this->noticeTick + this->noticeDuration > timeGetTime()) {
    this->DrawBitmap(6, 229, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\lapine\\icon_notify.bmp"))), true);
    this->DrawTextAt(25, 230, this->notice.c_str(), 0, 0, 12, 0xFF0000, 0, 0);
  }
}

// OFFSET: 0x00601D20
// FUNCTION: fn_04177
bool UILapineBoxWnd::AddIngredient(std::uint32_t id, int quantity) {
  if (this->items.size() < 10) {
    if (std::find_if(this->items.begin(), this->items.end(), [id](ITEM_INFO entry) { return id == entry.itemIndex; }) != this->items.end()) {
      return false;
    }
    ITEM_INFO item = g_session.LookupClientItemByIdentity(id);
    item.quantity = quantity;
    {
      std::vector<const char*> breaks;
      char name[260];
      std::memset(name, 0, sizeof(name));
      char* highlight = nullptr;
      int remaining = sizeof(name);
      char* cursor = name;
      int highlightColor;
      this->BuildItemName(&item, &highlightColor, &breaks, &cursor, &remaining, &highlight, 1, 0);
      if (item.identified == 1 && item.optionCount != 0) {
        sprintf_s(name, sizeof(name), LookupMessage(MSI_EA6), name, item.optionCount);
      }
      item.SetName(name);
    }
    this->items.push_back(item);
    if (this->maxItems == static_cast<int>(this->items.size())) {
      {
        auto* moveButton = this->moveButton;
        moveButton->SetDisabled(1);
        moveButton->Invalidate();
      }
    }
    this->Invalidate();
    return true;
  }
  return false;
}

// OFFSET: 0x00602030
// FUNCTION: fn_04178
unsigned char UILapineBox_IngredientListWnd::AddIngredient(std::uint32_t id) {
  ITEM_INFO owned = g_session.LookupClientItemByIdentity(id);
  if (owned.itemIndex <= 0) {
    return 0;
  }

  const int itemId = std::atoi(owned.itemId.c_str());
  if (g_session.IsPetEgg(itemId) == 1 && owned.damaged == 1) {
    return 0;
  }

  if (g_session.HasSwapEquipmentItem(owned.itemIndex) == 1) {
    return 0;
  }

  auto it = std::find_if(this->materials.begin(), this->materials.end(), [owned](ITEM_INFO mat) {
    const int ownedId = std::atoi(owned.itemId.c_str());
    return ownedId == std::atoi(mat.itemId.c_str());
  });

  if (it == this->materials.end()) {
    return 0;
  }

  auto entry = std::find_if(this->items.begin(), this->items.end(), [id](UIIngredientInfoWnd* info) { return id == info->item.itemIndex; });
  if (entry != this->items.end()) {
    (*entry)->item.quantity += it->quantity;
    (*entry)->insufficient = 0;
    (*entry)->Show(WINDOW_VISIBLE);
    (*entry)->Invalidate();
    this->Invalidate();
    return 1;
  }

  UILapineBoxWnd* owner = static_cast<UILapineBoxWnd*>(this->parent);
  UIIngredientInfoWnd* info = new UIIngredientInfoWnd();
  info->SetSize(136, 30);
  info->SetIngredientItem(id);
  info->quantity = it->quantity;
  this->AddScrollChild(info);

  if (owned.quantity < it->quantity) {
    info->insufficient = 1;
  }

  if (this->minRefine > owned.refiningLevel || this->maxRefine < owned.refiningLevel) {
    info->insufficient = 1;
  }

  info->Invalidate();
  this->items.push_back(info);
  this->SendMsg(this, UM_SETPOS, 0, 0, 0, 0);
  return 1;
}


// OFFSET: 0x005FF210
// FUNCTION: fn_04141
UILapineScrollBar::UILapineScrollBar() : UIScrollBar() {
  this->arrowLength = 0;
}

// OFFSET: 0x005FF370
// FUNCTION: fn_04143
UIIngredientInfoWnd::~UIIngredientInfoWnd() = default;

struct LapineCombineClosePacket {
  /* 0000 */ short id;
};

// OFFSET: 0x005FF400
// FUNCTION: fn_48999
UILapineBoxWnd::~UILapineBoxWnd() {
  this->items.clear();

  LapineCombineClosePacket packet;
  packet.id = ID_CZ_RANDOM_COMBINE_ITEM_UI_CLOSE;
  CRagConnection& connection = GetRagConnection();
  const int packetSize = GetRagConnection().GetPacketSize(packet.id);
  connection.Send(packetSize, &packet);
}

// OFFSET: 0x005FF4E0
// FUNCTION: fn_49000
UILapineBox_IngredientListWnd::~UILapineBox_IngredientListWnd() = default;
